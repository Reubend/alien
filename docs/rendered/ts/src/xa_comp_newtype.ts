// [Alien pure view (ts) | 179 fns, 0 structs | 0 effectful]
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
function al_vec_ref(v: any, i: any): any { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}

/** Raises a newtype declaration diagnostic with the exact `Macro expansion error:` prefix the old macro produced. */
export function xaNtErr(msg: unknown): unknown {
  throw new Error(("Macro expansion error: newtype: " + msg));
}

/** Lowercased name of a form's head symbol, or nil when the form is not a symbol-headed list. */
export function xaNtHeadName(f: unknown): unknown {
  if ((pairp(f) && symbolp(head(f)) && (!(head(f) === null)))) {
    return stringDowncase(al_str(head(f)));
  } else {
    return null;
  }
}

/** True when `hn` spells the newtype declaration head in a scope whose `macros` aliases are `als`. */
export function xaNtHeadP(hn: unknown, als: unknown): unknown {
  if ((hn === null)) {
    return null;
  } else if (al_equal(hn, "newtype")) {
    return true;
  } else if (al_equal(hn, "macros/newtype")) {
    return true;
  } else if (((al_len(hn) > 8n) && al_truthy(stringEqAt(hn, (al_len(hn) - 8n), "/newtype")))) {
    return al_bool((!(member(al_sub(hn, 0n, (al_len(hn) - 8n)), als) === null)));
  } else {
    return null;
  }
}

/** True when a head name could be a newtype declaration in any scope (the cheap fast-path test). */
export function xaNtHeadAnyP(hn: unknown): unknown {
  return (
    (!(hn === null))
      ? (
        al_equal(hn, "newtype")
          ? true
          : ((al_len(hn) > 8n) ? stringEqAt(hn, (al_len(hn) - 8n), "/newtype") : null)
      )
      : null
  );
}

/** Aliases `m` that `(import macros :as m)` forms in one scope bind. */
export function xaNtImportAliases(forms: unknown, acc: unknown): unknown {
  if ((pairp(forms) === null)) {
    return acc;
  } else {
    const f = head(forms);
    const al = (
      (al_equal(xaNtHeadName(f), "import") &&
        al_equal(xaListLen(f), 4n) &&
        symbolp(nth(1n, f)) &&
        al_equal(stringDowncase(al_str(nth(1n, f))), "macros") &&
        symbolp(nth(2n, f)) &&
        al_equal(stringDowncase(al_str(nth(2n, f))), ":as") &&
        symbolp(nth(3n, f)))
        ? stringDowncase(al_str(nth(3n, f)))
        : null
    );
    return xaNtImportAliases(tail(forms), ((al === null) ? acc : cons(al, acc)));
  }
}

/** True when some form of one scope's list is headed like a newtype declaration. */
export function xaNtAnyTopP(forms: unknown): unknown {
  if ((pairp(forms) === null)) {
    return null;
  } else if (al_truthy(xaNtHeadAnyP(xaNtHeadCand(head(forms))))) {
    return true;
  } else {
    return xaNtAnyTopP(tail(forms));
  }
}

/** True when some form of the list, or of a directly nested module body, is headed like a newtype declaration. */
export function xaNtAnyP(forms: unknown): unknown {
  if ((pairp(forms) === null)) {
    return null;
  } else if (al_truthy(xaNtHeadAnyP(xaNtHeadCand(head(forms))))) {
    return true;
  } else if ((al_equal(xaNtHeadCand(head(forms)), "module") &&
    pairp(tail(head(forms))) &&
    al_truthy(xaNtAnyTopP(tail(tail(head(forms))))))) {
    return true;
  } else {
    return xaNtAnyP(tail(forms));
  }
}

/**
 * Desugars every newtype declaration at top level and in module bodies; returns `forms` itself when none occurs.
 * A declaration nested anywhere else raises message 9.
 */
export function xaNtDesugarForms(forms: unknown): unknown {
  const _n = xaNtChkNested(xaNtNestedRoots(forms, null), null);
  if ((xaNtAnyP(forms) === null)) {
    return forms;
  } else {
    return xaNtDsList(forms, xaNtImportAliases(forms, null), null);
  }
}

/** Sub-forms of the declaration positions (top level and module bodies) that may not hold a newtype declaration. */
export function xaNtNestedRoots(forms: unknown, acc: unknown): unknown {
  if ((pairp(forms) === null)) {
    return acc;
  } else if ((al_equal(xaNtHeadCand(head(forms)), "module") &&
    pairp(tail(head(forms))) &&
    al_truthy(xaAsmProperListP(head(forms))))) {
    return xaNtNestedRoots(xaRevPrepend(tail(tail(head(forms))), tail(forms)), acc);
  } else if (al_truthy(xaNtHeadAnyP(xaNtHeadCand(head(forms))))) {
    return xaNtNestedRoots(tail(forms), acc);
  } else if ((pairp(head(forms)) && al_truthy(xaAsmProperListP(head(forms))))) {
    return xaNtNestedRoots(tail(forms), xaRevPrepend(tail(head(forms)), acc));
  } else {
    return xaNtNestedRoots(tail(forms), acc);
  }
}

/** Pushes the bodies of `case` clauses (never their literal keys) onto `stk`. */
export function xaNtCaseBodies(cls: unknown, stk: unknown): unknown {
  if ((pairp(cls) === null)) {
    return stk;
  } else if ((pairp(head(cls)) && al_truthy(xaAsmProperListP(head(cls))))) {
    return xaNtCaseBodies(tail(cls), xaRevPrepend(tail(head(cls)), stk));
  } else {
    return xaNtCaseBodies(tail(cls), stk);
  }
}

/**
 * Downcased head name of a symbol-headed form when its byte length could spell a head the declaration walks test
 * (`case`, `quote`, `module`, `newtype`, `quasiquote` or `<alias>/newtype`), else nil, so most forms skip the downcase.
 */
export function xaNtHeadCand(f: unknown): unknown {
  if ((pairp(f) && symbolp(head(f)) && (!(head(f) === null)))) {
    const s = al_str(head(f));
    const n = al_len(s);
    if ((((n >= 4n) && (n <= 7n)) ||
      al_equal(n, 10n) ||
      ((n > 8n) && al_equal(al_at(s, (n - 8n)), 47n)))) {
      return stringDowncase(s);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Raises message 9 on a `newtype`-headed form below declaration position (quoted data skipped), walking proper-list
 * tails `cur` with a stack of pending tails so a nested list costs one cons instead of one per element.
 */
export function xaNtChkNested(cur: unknown, stk: unknown): unknown {
  if ((!pairp(cur))) {
    if ((stk === null)) {
      return true;
    } else {
      return xaNtChkNested(head(stk), tail(stk));
    }
  } else if ((!pairp(head(cur)))) {
    return xaNtChkNested(tail(cur), stk);
  } else {
    const e = head(cur);
    const hn = xaNtHeadCand(e);
    const stk2 = ((tail(cur) === null) ? stk : cons(tail(cur), stk));
    if (al_truthy(xaStrIn(hn, "quote", "quasiquote"))) {
      return xaNtChkNested(tail(cur), stk);
    } else if ((al_equal(hn, "case") && pairp(tail(e)) && al_truthy(xaAsmProperListP(e)))) {
      return xaNtChkNested(cons(nth(1n, e), xaNtCaseBodies(tail(tail(e)), null)), stk2);
    } else if ((al_truthy(xaNtHeadAnyP(hn)) && pairp(tail(e)) && pairp(tail(tail(e))))) {
      return xaNtNestedErr();
    } else if (al_truthy(xaAsmProperListP(e))) {
      return xaNtChkNested(e, stk2);
    } else {
      return xaNtChkNested(tail(cur), stk);
    }
  }
}

/** Rewrites one scope's form list, recursing into directly nested module bodies. */
export function xaNtDsList(forms: unknown, als: unknown, acc: unknown): unknown {
  if ((pairp(forms) === null)) {
    return xaRevPrepend(acc, forms);
  } else {
    const f = head(forms);
    const hn = xaNtHeadName(f);
    const nf = (al_truthy(xaNtHeadP(hn, als)) ? xaNtDesugarForm(f) : ((al_equal(hn, "module") && pairp(tail(f)) && al_truthy(xaNtAnyTopP(tail(tail(f))))) ? cons(
      head(f),
      cons(nth(1n, f), xaNtDsBody(tail(tail(f)), xaNtImportAliases(tail(tail(f)), null), null))
    ) : f));
    return xaNtDsList(tail(forms), als, cons(nf, acc));
  }
}

/** Rewrites one module body's form list (modules do not nest). */
export function xaNtDsBody(forms: unknown, als: unknown, acc: unknown): unknown {
  if ((pairp(forms) === null)) {
    return xaRevPrepend(acc, forms);
  } else {
    const f = head(forms);
    return xaNtDsBody(tail(forms), als, cons((al_truthy(xaNtHeadP(xaNtHeadName(f), als)) ? xaNtDesugarForm(f) : f), acc));
  }
}

/** Old macro `valid-sym-p`: a non-nil symbol that is not a keyword, `!`-name, quote head or reserved prefix. */
export function xaNtValidSymP(s: unknown): unknown {
  if (((symbolp(s) === null) || (s === null) || al_eq(s, true))) {
    return null;
  } else {
    const low = stringDowncase(al_str(s));
    const n = al_len(low);
    if (al_equal(n, 0n)) {
      return null;
    } else if (al_truthy(xaStrIn(low, "nil", "t", "&rest", "quote", "quasiquote", "unquote", "unquote-splicing"))) {
      return null;
    } else if (al_equal(al_at(low, 0n), 58n)) {
      return null;
    } else if (al_equal(al_at(low, 0n), 33n)) {
      return null;
    } else if (al_truthy(stringEqAt(low, 0n, "__xa_"))) {
      return null;
    } else if (al_truthy(stringEqAt(low, 0n, "__xam_"))) {
      return null;
    } else if (al_truthy(stringEqAt(low, 0n, "xa-std-"))) {
      return null;
    } else {
      return true;
    }
  }
}

/** Old macro `valid-binder-p`: a valid symbol with no module qualifier. */
export function xaNtValidBinderP(s: unknown): unknown {
  return (al_truthy(xaNtValidSymP(s)) ? al_bool((stringFind(al_str(s), "/", 0n) < 0n)) : null);
}

/** Old macro `valid-type-ident-p`: a binder that is a bar-quoted name or not a builtin type or form name. */
export function xaNtValidTypeIdentP(s: unknown): unknown {
  return (
    al_truthy(xaNtValidBinderP(s))
      ? (() => {
        const low = stringDowncase(al_str(s));
        return (
          al_bool((stringFind(low, "|", 0n) >= 0n)) ||
          al_bool((stringFind(
            "|any|t|nil|_|?|or|tuple|future|i64|int|fixnum|f64|float|bool|boolean|str|string|sym|symbol|slice|f64-vec|i64-vec|f32-vec|i32-vec|u8-vec|vec|vector|pvec|map|pid|pair|list|fn|function|values|struct|data|type|module|import|",
            ("|" + (low + "|")),
            0n
          ) < 0n))
        );
      })()
      : null
  );
}

/** True when `s` (text after a `!`) reads back as a number literal rather than a symbol. */
export function xaNtNumericTextP(s: unknown): unknown {
  const n = al_len(s);
  if (al_equal(n, 0n)) {
    return null;
  } else if (((al_at(s, 0n) >= 48n) && (al_at(s, 0n) <= 57n))) {
    return true;
  } else if (((n > 1n) &&
    (al_equal(al_at(s, 0n), 43n) || al_equal(al_at(s, 0n), 45n) || al_equal(al_at(s, 0n), 46n)) &&
    (al_at(s, 1n) >= 48n) &&
    (al_at(s, 1n) <= 57n))) {
    return true;
  } else {
    return null;
  }
}

/** Old macro `valid-type-sym-p`: base symbols including qualified types and `!`-prefixed linear types, never `_`. */
export function xaNtValidTypeSymP(s: unknown): unknown {
  return (
    symbolp(s)
      ? (
        (!(s === null))
          ? (() => {
            const low = stringDowncase(al_str(s));
            const n = al_len(low);
            return (
              (n > 0n)
                ? (
                  (!(al_equal(low, "_")))
                    ? (
                      (!(al_equal(al_at(low, 0n), 47n)))
                        ? (
                          (!(al_equal(al_at(low, (n - 1n)), 47n)))
                            ? (
                              al_equal(al_at(low, 0n), 33n)
                                ? (() => {
                                  const base = al_sub(low, 1n, n);
                                  return (
                                    (n > 1n)
                                      ? (
                                        (!(al_equal(base, "_")))
                                          ? (
                                            (!(al_equal(al_at(base, 0n), 47n)))
                                              ? ((xaNtNumericTextP(base) === null) ? xaNtValidSymP(stringToSymbol(base)) : null)
                                              : null
                                          )
                                          : null
                                      )
                                      : null
                                  );
                                })()
                                : xaNtValidSymP(s)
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
  );
}

/** Validates header parameters: type identifiers or `!e` effect parameters, unique case-insensitively. */
export function xaNtChkTparams(ps: unknown, seen: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else {
    const tp = head(ps);
    const en = xaEffTokenName(tp);
    const low = (stringp(en) ? ("!" + en) : (al_truthy(xaNtValidTypeIdentP(tp)) ? stringDowncase(al_str(tp)) : xaNtErr(("invalid type parameter " + formatSexp(tp)))));
    if (al_truthy(member(low, seen))) {
      return xaNtErr(("duplicate type parameter " + formatSexp(tp)));
    } else {
      return xaNtChkTparams(tail(ps), cons(low, seen));
    }
  }
}

/** Validates a header as a type identifier or `(Name tp ...)` with at least one unique parameter. */
export function xaNtChkHdr(hdr: unknown): unknown {
  if (symbolp(hdr)) {
    if (al_truthy(xaNtValidTypeIdentP(hdr))) {
      return true;
    } else {
      return xaNtErr(("invalid type name " + formatSexp(hdr)));
    }
  } else if ((pairp(hdr) && al_truthy(xaAsmProperListP(hdr)) && al_truthy(xaNtValidTypeIdentP(head(hdr))))) {
    if (pairp(tail(hdr))) {
      return xaNtChkTparams(tail(hdr), [stringDowncase(al_str(head(hdr)))]);
    } else {
      return xaNtErr(("generic type header expects at least 1 type parameter " + formatSexp(hdr)));
    }
  } else {
    return xaNtErr(("invalid type header " + formatSexp(hdr)));
  }
}

/** Validates a base type with the old macro's rule: a valid type symbol or a proper application of one. */
export function xaNtChkBase(base: unknown): unknown {
  if ((al_truthy(xaNtValidTypeSymP(base)) ||
    (pairp(base) &&
      al_truthy(xaAsmProperListP(base)) &&
      al_truthy(xaNtValidTypeSymP(head(base))) &&
      pairp(tail(base))))) {
    return true;
  } else {
    return xaNtErr(("invalid base type " + formatSexp(base)));
  }
}

/** The field name: `val` by default, else one binder other than `p` and `_`. */
export function xaNtChkField(rest: unknown): unknown {
  if ((rest === null)) {
    return sym("val");
  } else if ((pairp(rest) && (tail(rest) === null))) {
    const f = head(rest);
    if ((al_truthy(xaNtValidBinderP(f)) &&
      (!(al_equal(al_str(f), "_"))) &&
      (!(al_equal(stringDowncase(al_str(f)), "p"))))) {
      return f;
    } else {
      return xaNtErr(("invalid field name " + formatSexp(f)));
    }
  } else {
    return xaNtErr("expected (newtype Name BaseType [field-name])");
  }
}

/** Length slot expression of a vector type application (`(vec T N)`, `(vector T N)` or a packed `(f64-vec N)`), else nil. */
export function xaNtLenSlot(t0: unknown): unknown {
  const hn0 = xaNtHeadName(t0);
  const hn = (
    (stringp(hn0) && (al_len(hn0) > 1n) && al_equal(al_at(hn0, 0n), 33n))
      ? al_sub(hn0, 1n, al_len(hn0))
      : hn0
  );
  if ((hn === null)) {
    return null;
  } else if ((al_truthy(xaStrIn(hn, "vec", "vector")) && al_equal(xaListLen(t0), 3n))) {
    return nth(2n, t0);
  } else if ((al_truthy(xaStrIn(hn, "f64-vec", "i64-vec", "f32-vec", "i32-vec", "u8-vec")) &&
    al_equal(xaListLen(t0), 2n))) {
    return nth(1n, t0);
  } else {
    return null;
  }
}

/** Explicit-stack walk rejecting any symbol inside a vector length expression that names a header parameter (message 17). */
export function xaNtChkLenExpr(stk: unknown, tps: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const e = head(stk);
    if ((symbolp(e) && (!(e === null)) && al_truthy(member(stringDowncase(al_str(e)), tps)))) {
      return xaNtErr(("length parameter " + (formatSexp(e) + " is not supported in a newtype header")));
    } else if (pairp(e)) {
      return xaNtChkLenExpr(cons(head(e), cons(tail(e), tail(stk))), tps);
    } else {
      return xaNtChkLenExpr(tail(stk), tps);
    }
  }
}

/** Explicit-stack walk rejecting a header parameter used as a vector length anywhere in the base (message 17). */
export function xaNtChkNoLenParam(stk: unknown, tps: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const t0 = head(stk);
    const ls = xaNtLenSlot(t0);
    const _l = ((ls === null) ? true : xaNtChkLenExpr([ls], tps));
    if ((pairp(t0) && al_truthy(xaAsmProperListP(t0)))) {
      return xaNtChkNoLenParam(xaRevPrepend(t0, tail(stk)), tps);
    } else {
      return xaNtChkNoLenParam(tail(stk), tps);
    }
  }
}

/** Lowercased names of a header's plain type parameters. */
export function xaNtHdrTparams(hdr: unknown, acc: unknown): unknown {
  if ((pairp(hdr) === null)) {
    return reverse(acc);
  } else if ((symbolp(head(hdr)) && (xaEffTokenName(head(hdr)) === null))) {
    return xaNtHdrTparams(tail(hdr), cons(stringDowncase(al_str(head(hdr))), acc));
  } else {
    return xaNtHdrTparams(tail(hdr), acc);
  }
}

/** Validates one declaration and returns its carrier `(struct Hdr (field (__xa_ntbase Base)))`. */
export function xaNtDesugarForm(f: unknown): unknown {
  if (((al_truthy(xaAsmProperListP(f)) ? (pairp(tail(f)) && pairp(tail(tail(f)))) : null) === null)) {
    return xaNtErr("expected (newtype Name BaseType [field-name])");
  } else {
    const hdr = nth(1n, f);
    const base = nth(2n, f);
    const _h = xaNtChkHdr(hdr);
    const _b = xaNtChkBase(base);
    const field = xaNtChkField(tail(tail(tail(f))));
    const _l = (pairp(hdr) ? xaNtChkNoLenParam([base], xaNtHdrTparams(tail(hdr), null)) : true);
    return [sym("struct"), hdr, [field, [sym("__xa_ntbase"), base]]];
  }
}

/**
 * Declaration arguments the internal-symbol checks read: a carrier's marker is removed, since a carrier is exactly
 * the desugared `newtype` it came from (writing it by hand declares the same newtype).
 */
export function xaNtDeclArgs(hn: unknown, args: unknown): unknown {
  if ((al_truthy(xaStrIn(hn, "struct", "defstruct")) &&
    al_truthy(xaNtCarrierP(cons(sym("struct"), args))))) {
    const sp = nth(1n, args);
    return [head(args), cons(head(sp), cons(nth(1n, nth(1n, sp)), tail(tail(sp))))];
  } else {
    return args;
  }
}

/** A unit's `(forms . privmap)` for the XAO compile paths (`.xme` privacy restored first), newtypes desugared. */
export function xaNtUnit(forms0: unknown, xmeP: unknown): unknown {
  const u = (al_truthy(xmeP) ? xaModXaoPrivmeta(forms0) : cons(forms0, null));
  return cons(xaNtDesugarForms(head(u)), tail(u));
}

/** Raises message 9 for a newtype declaration reached in expression position. */
export function xaNtNestedErr(): unknown {
  return xaNtErr("a newtype declaration is only allowed at top level or directly inside a module");
}

/** True when a field type is the carrier marker `(__xa_ntbase Base)`. */
export function xaNtMarkerP(t0: unknown): unknown {
  return (
    pairp(t0) &&
    (
      symbolp(head(t0)) &&
      (
        al_equal(al_str(head(t0)), "__xa_ntbase") &&
        (pairp(tail(t0)) && al_bool((tail(tail(t0)) === null)))
      )
    )
  );
}

/** A field type with the carrier marker removed (`(__xa_ntbase B)` -> `B`). */
export function xaNtStripMarker(t0: unknown): unknown {
  if (al_truthy(xaNtMarkerP(t0))) {
    return nth(1n, t0);
  } else {
    return t0;
  }
}

/** The single field spec of a carrier struct form, or nil when the form is not a newtype carrier. */
export function xaNtCarrierSpec(f: unknown): unknown {
  if ((pairp(f) &&
    symbolp(head(f)) &&
    al_truthy(xaStrIn(al_str(head(f)), "struct", "defstruct")) &&
    pairp(tail(f)) &&
    pairp(tail(tail(f))) &&
    (tail(tail(tail(f))) === null))) {
    const sp = nth(2n, f);
    if ((pairp(sp) && symbolp(head(sp)) && pairp(tail(sp)) && al_truthy(xaNtMarkerP(nth(1n, sp))))) {
      return sp;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** True when a top-level form is a newtype carrier struct. */
export function xaNtCarrierP(f: unknown): unknown {
  return al_bool((!(xaNtCarrierSpec(f) === null)));
}

/**
 * Validates a carrier's base and field name like the declaration it stands for (its header may be
 * module-qualified by now); returns it.
 */
export function xaNtChkCarrier(f: unknown): unknown {
  const sp = xaNtCarrierSpec(f);
  const _b = xaNtChkBase(nth(1n, nth(1n, sp)));
  const _f = xaNtChkField([head(sp)]);
  return f;
}

/** The canonical seven-element record `(__xa_newtype_meta name ntparams tparams base field preds)` of a carrier. */
export function xaNtMeta(f: unknown): unknown {
  const hdr = nth(1n, f);
  const sp = xaNtCarrierSpec(f);
  const nstr = stringDowncase(al_str((pairp(hdr) ? head(hdr) : hdr)));
  const tps = (pairp(hdr) ? xaNtMetaTparams(tail(hdr), null) : null);
  const pred = (pairp(tail(tail(sp))) ? [nth(2n, sp)] : null);
  return [
    sym("__xa_newtype_meta"),
    nstr,
    xaListLen(tps),
    tps,
    nth(1n, nth(1n, sp)),
    stringDowncase(al_str(head(sp))),
    pred
  ];
}

/** Lowercased parameter names of a header, effect parameters spelled with their `!`. */
export function xaNtMetaTparams(ps: unknown, acc: unknown): unknown {
  if ((pairp(ps) === null)) {
    return reverse(acc);
  } else {
    const en = xaEffTokenName(head(ps));
    return xaNtMetaTparams(tail(ps), cons((stringp(en) ? ("!" + en) : stringDowncase(al_str(head(ps)))), acc));
  }
}

/** True when a form is a well-shaped seven-element newtype record. */
export function xaNtMetaFormP(f: unknown): unknown {
  return (
    pairp(f) &&
    (
      symbolp(head(f)) &&
      (
        al_equal(al_str(head(f)), "__xa_newtype_meta") &&
        (al_equal(xaListLen(f), 7n) && (stringp(nth(1n, f)) && numberp(nth(2n, f))))
      )
    )
  );
}

/** Records every carrier and imported newtype record of `forms` under ` ?ntmeta:<n>` (the record tail). */
export function xaNtCollectMetas(forms: unknown, tbl: unknown): unknown {
  if ((pairp(forms) === null)) {
    return tbl;
  } else {
    const f = head(forms);
    const m = (al_truthy(xaNtCarrierP(f)) ? xaNtMeta(xaNtChkCarrier(f)) : (al_truthy(xaNtMetaFormP(f)) ? f : null));
    return xaNtCollectMetas(tail(forms), ((m === null) ? tbl : xaSbPut((" ?ntmeta:" + nth(1n, m)), tail(m), tbl)));
  }
}

/** Newtype name an erased-base walk steps into from type `t0`, or nil when `t0` names no newtype. */
export function xaNtStepName(t0: unknown, tbl: unknown): unknown {
  const s = ((symbolp(t0) && (!(t0 === null))) ? stringDowncase(al_str(t0)) : ((pairp(t0) && symbolp(head(t0)) && (!(head(t0) === null))) ? stringDowncase(al_str(head(t0))) : null));
  if ((stringp(s) && (!(xaSbGetVal((" ?ntmeta:" + s), tbl) === null)))) {
    return s;
  } else {
    return null;
  }
}

/** True when raw type `t0` mentions one of the header parameter names `tps`. */
export function xaNtMentionsP(stk: unknown, tps: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else if ((symbolp(head(stk)) &&
    (!(head(stk) === null)) &&
    al_truthy(member(stringDowncase(al_str(head(stk))), tps)))) {
    return true;
  } else if ((pairp(head(stk)) && al_truthy(xaAsmProperListP(head(stk))))) {
    return xaNtMentionsP(xaRevPrepend(head(stk), tail(stk)), tps);
  } else {
    return xaNtMentionsP(tail(stk), tps);
  }
}

/** Plain (non-effect) parameter names of a newtype record. */
export function xaNtPlainTps(tps: unknown, acc: unknown): unknown {
  if ((tps === null)) {
    return reverse(acc);
  } else if ((stringp(head(tps)) && (al_len(head(tps)) > 0n) && al_equal(al_at(head(tps), 0n), 33n))) {
    return xaNtPlainTps(tail(tps), acc);
  } else {
    return xaNtPlainTps(tail(tps), cons(head(tps), acc));
  }
}

/** Formats a cycle path `a -> b -> ... -> a` for message 16. */
export function xaNtFmtPath(path: unknown, acc: unknown): unknown {
  if ((path === null)) {
    return acc;
  } else {
    return xaNtFmtPath(tail(path), (al_equal(acc, "") ? head(path) : (head(path) + (" -> " + acc))));
  }
}

/** Follows a newtype chain from `n` to its erased raw base, rejecting cycles; a base naming a parameter is `any`. */
export function xaNtResolveChain(n: unknown, tbl: unknown, seen: unknown): unknown {
  if (al_truthy(member(n, seen))) {
    return xaNtErr(("cyclic newtype definition " + xaNtFmtPath(cons(n, seen), "")));
  } else {
    const m = xaSbGetVal((" ?ntmeta:" + n), tbl);
    const tps = nth(2n, m);
    const base = nth(3n, m);
    const nx = xaNtStepName(base, tbl);
    if ((!(nx === null))) {
      return xaNtResolveChainNext(nx, base, tps, tbl, cons(n, seen));
    } else if (al_truthy(xaNtAffineRawP(base))) {
      return base;
    } else if (((!(tps === null)) && al_truthy(xaNtMentionsP([base], xaNtPlainTps(tps, null))))) {
      return sym("any");
    } else {
      return base;
    }
  }
}

/**
 * Chain step of `xa-nt-resolve-chain`: the next newtype's erased base (cycles detected first); a step through a
 * parameter-mentioning application of a non-affine newtype erases to `any`.
 */
export function xaNtResolveChainNext(nx: unknown, base: unknown, tps: unknown, tbl: unknown, seen: unknown): unknown {
  const r = xaNtResolveChain(nx, tbl, seen);
  if ((al_truthy(xaNtAffineRawP(r)) ||
    (tps === null) ||
    (xaNtMentionsP([base], xaNtPlainTps(tps, null)) === null))) {
    return r;
  } else {
    return sym("any");
  }
}

/** Representation class of an erased raw base: `"f"` for `f64`, `"i"` for `i64`, else `"o"`. */
export function xaNtCodeRk(raw: unknown): unknown {
  const s = ((symbolp(raw) && (!(raw === null))) ? stringDowncase(al_str(raw)) : "");
  if (al_truthy(xaStrIn(s, "f64", "float"))) {
    return "f";
  } else if (al_truthy(xaStrIn(s, "i64", "fixnum"))) {
    return "i";
  } else {
    return "o";
  }
}

/** True when an erased raw base is an FBIP unique form (`!vec`, `(!vec i64)`), making the newtype affine. */
export function xaNtAffineRawP(raw: unknown): unknown {
  const h = (symbolp(raw) ? raw : (pairp(raw) ? head(raw) : null));
  return (
    symbolp(h) &&
    (
      al_bool((!(h === null))) &&
      (al_bool((al_len(al_str(h)) > 1n)) && al_equal(al_at(al_str(h), 0n), 33n))
    )
  );
}

/** Seeds ` ?ntrep:<n>` = `(raw rk affine-p)` for every newtype name in `names`. */
export function xaNtSeedReps(names: unknown, tbl: unknown): unknown {
  if ((names === null)) {
    return tbl;
  } else {
    const raw = xaNtResolveChain(head(names), tbl, null);
    return xaNtSeedReps(tail(names), xaSbPut((" ?ntrep:" + head(names)), [raw, xaNtCodeRk(raw), xaNtAffineRawP(raw)], tbl));
  }
}

/** Newtype names declared or imported by `forms`. */
export function xaNtNames(forms: unknown, acc: unknown): unknown {
  if ((pairp(forms) === null)) {
    return acc;
  } else {
    const f = head(forms);
    return xaNtNames(tail(forms), (al_truthy(xaNtCarrierP(f)) ? cons(nth(1n, xaNtMeta(f)), acc) : (al_truthy(xaNtMetaFormP(f)) ? cons(nth(1n, f), acc) : acc)));
  }
}

/** Collects every local carrier and imported record of `forms` into the newtype tables of `tbl` (fast no-op). */
export function xaNtCollectBases(forms: unknown, tbl: unknown): unknown {
  const names = xaNtNames(forms, null);
  if ((names === null)) {
    return tbl;
  } else {
    const t1 = xaSbPut(" ?nt", true, xaNtCollectMetas(forms, tbl));
    return xaNtSeedReps(names, t1);
  }
}

/** Header, newtype and body collection in one call, the shared entry of the macro and interface front ends. */
export function xaNtCollectAll(forms: unknown, stbl: unknown, alltp: unknown): unknown {
  return xaNtCollectBodies(forms, xaNtCollectBases(forms, xaMacCollectHdrs(forms, stbl, alltp)));
}

/**
 * Struct and ADT body collection over forms whose `!N` / `&N` / affine field types are rewritten first, so a field
 * type naming an affine newtype normalizes like its wrapper (and `!UserId` raises message 14).
 */
export function xaNtCollectBodies(forms: unknown, tbl: unknown): unknown {
  return xaMacCollectBodies(xaNtRwForms(forms, tbl), tbl);
}

/** Unwraps a module-flattened `(__xa_mod_top owner form)` to its form. */
export function xaNtUnwrapTop(f: unknown): unknown {
  if ((pairp(f) &&
    symbolp(head(f)) &&
    al_equal(al_str(head(f)), "__xa_mod_top") &&
    pairp(tail(f)) &&
    pairp(tail(tail(f))))) {
    return nth(2n, f);
  } else {
    return f;
  }
}

/** Newtype record forms of an expanded form list (module wrappers unwrapped). */
export function xaNtMetaForms(forms: unknown, acc: unknown): unknown {
  if ((pairp(forms) === null)) {
    return reverse(acc);
  } else {
    const f = xaNtUnwrapTop(head(forms));
    return xaNtMetaForms(tail(forms), (al_truthy(xaNtMetaFormP(f)) ? cons(f, acc) : acc));
  }
}

/** Registers each record's one-field struct view under ` ?typmeta:<n>` (variance, kinds, effect parameters). */
export function xaNtSeedTypmeta(ms: unknown, st: unknown): unknown {
  if ((ms === null)) {
    return st;
  } else {
    const m = head(ms);
    const ntp = nth(2n, m);
    const tps = nth(3n, m);
    const st1 = xaSbPut((" ?typmeta:" + nth(1n, m)), [ntp, tps, [nth(4n, m)], null], st);
    const st2 = (((ntp > 0n) || (!(nth(6n, m) === null))) ? xaSbPut(" ?has_gen", true, st1) : st1);
    const oldall = xaSbGetVal(" ?all_tparams", st2);
    const st3 = (
      (tps === null)
        ? st2
        : xaSbPut(" ?all_tparams", xaStrListToAvl(xaNtPlainTps(tps, null), oldall), st2)
    );
    return xaNtSeedTypmeta(tail(ms), st3);
  }
}

/**
 * Scan pre-pass seeding of stypes from the expanded forms' newtype records (fast no-op without a record or an imported
 * newtype). A definition sharing its name with a generated helper of a local or imported newtype is rejected first,
 * and the imported names stay in ` ?nt_names`, so erasure rewrites their helper calls in a unit with local newtypes too.
 */
export function xaNtScanSeed(forms: unknown, mod: unknown): unknown {
  const ms = xaNtMetaForms(forms, null);
  const tt = xaCmodTyptbl(mod);
  const st = ((tt === null) ? null : head(tail(tt)));
  const imp = xaNtImportedNames(st, ms);
  if (((ms === null) && (imp === null))) {
    return mod;
  } else if ((ms === null)) {
    const _hr = xaNtChkHelperRedefs(forms, st, null, null, xaNtHelperSeed(imp, st, null), null, null);
    return mod;
  } else {
    const ft = ((tt === null) ? null : head(tt));
    const st1 = xaNtCollectBases(ms, st);
    const _hr = xaNtChkHelperRedefs(forms, st1, null, null, xaNtHelperSeed(imp, st1, null), null, null);
    const st2 = xaSbPut(" ?nt_names", xaAppendFast(xaNtNames(ms, null), imp), xaNtSeedTypmeta(ms, st1));
    return xaCmodSetTyptbl(mod, [ft, st2]);
  }
}

/**
 * Newtype names stypes `st` already records (the sibling and imported newtypes the interface pass of a separately
 * compiled unit seeds) that no record of `ms` declares again, so a re-scan never reserves a local newtype's own helpers.
 */
export function xaNtImportedNames(st: unknown, ms: unknown): unknown {
  const ns = ((st === null) ? null : xaSbGetVal(" ?nt_names", st));
  if ((pairp(ns) === null)) {
    return null;
  } else {
    return xaNtDropNames(ns, xaNtNames(ms, null), null);
  }
}

/** Names of `ns` that are not members of `local`, in order. */
export function xaNtDropNames(ns: unknown, local: unknown, acc: unknown): unknown {
  if ((pairp(ns) === null)) {
    return reverse(acc);
  } else if (al_truthy(member(head(ns), local))) {
    return xaNtDropNames(tail(ns), local, acc);
  } else {
    return xaNtDropNames(tail(ns), local, cons(head(ns), acc));
  }
}

/** Helper map `name -> newtype` of the imported newtypes `ns`: their helpers are as reserved in the unit as local ones. */
export function xaNtHelperSeed(ns: unknown, st: unknown, hm: unknown): unknown {
  if ((ns === null)) {
    return hm;
  } else {
    return xaNtHelperSeed(tail(ns), st, xaAirLSccStoreEff(xaNtHelperNames(head(ns), st), head(ns), hm));
  }
}

/**
 * Generated helper names of newtype `n` in emission order: `make-<n>`, `<n>-p` (not for an affine newtype),
 * `<n>-<field>` and `<n>-with-<field>`, the names `xa-nt-expand-decl` defines and `xa-nte-add-helpers` erases.
 */
export function xaNtHelperNames(n: unknown, st: unknown): unknown {
  const m = xaSbGetVal((" ?ntmeta:" + n), st);
  const rep = xaNtRep(n, st);
  const fld = nth(4n, m);
  const mp = xaSplitModPrefix(n);
  const tl = [(n + ("-" + fld)), (n + ("-with-" + fld))];
  const mk = (head(mp) + ("make-" + tail(mp)));
  if ((pairp(rep) && al_truthy(nth(2n, rep)))) {
    return cons(mk, tl);
  } else {
    return cons(mk, cons((n + "-p"), tl));
  }
}

/** Lowercased name of an expanded top-level `defun` / `defun-local` (module wrapper removed), or nil. */
export function xaNtDefunName(f: unknown): unknown {
  if ((pairp(f) &&
    symbolp(head(f)) &&
    al_truthy(xaStrIn(al_str(head(f)), "defun", "defun-local")) &&
    pairp(tail(f)))) {
    const h = xaDefHdrName(nth(1n, f));
    if ((symbolp(h) && (!(h === null)))) {
      return stringDowncase(al_str(h));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Rejects a unit in which a generated newtype helper shares its name with any other definition (a user `def`, or a
 * struct, ADT or other newtype helper): the checkers would type its calls with that definition while erasure rewrites
 * them to the helper's guard identity. The helpers of a local record directly follow it (`pend`: the names still
 * expected, of newtype `own`); `hm` maps each generated name to its newtype (seeded with the imported newtypes') and
 * `defs` lists every other name, newest first, so the first clashing definition in source order is the one reported
 * (as `alien-eval` reports it). The embedded stdlib block (`instd`) is skipped: a helper may shadow a stdlib name.
 */
export function xaNtChkHelperRedefs(forms: unknown, st: unknown, pend: unknown, own: unknown, hm: unknown, defs: unknown, instd: unknown): unknown {
  if ((pairp(forms) === null)) {
    if ((hm === null)) {
      return true;
    } else {
      return xaNtChkHelperHits(reverse(defs), hm);
    }
  } else {
    const f = xaNtUnwrapTop(head(forms));
    const dn = (al_truthy(instd) ? null : xaNtDefunName(f));
    if ((pairp(f) && al_equal(head(f), sym("__xa_std_begin")))) {
      return xaNtChkHelperRedefs(tail(forms), st, null, null, hm, defs, true);
    } else if ((pairp(f) && al_equal(head(f), sym("__xa_std_end")))) {
      return xaNtChkHelperRedefs(tail(forms), st, null, null, hm, defs, null);
    } else if (al_truthy(instd)) {
      return xaNtChkHelperRedefs(tail(forms), st, null, null, hm, defs, true);
    } else if (al_truthy(xaNtMetaFormP(f))) {
      return xaNtChkHelperRedefs(tail(forms), st, xaNtHelperNames(nth(1n, f), st), nth(1n, f), hm, defs, null);
    } else if ((stringp(dn) && pairp(pend) && al_equal(dn, head(pend)))) {
      if (al_truthy(xaSbHasP(dn, hm))) {
        return xaNtHelperClash(dn, own);
      } else {
        return xaNtChkHelperRedefs(tail(forms), st, tail(pend), own, xaSbPut(dn, own, hm), defs, null);
      }
    } else if (stringp(dn)) {
      return xaNtChkHelperRedefs(tail(forms), st, null, null, hm, cons(dn, defs), null);
    } else {
      return xaNtChkHelperRedefs(tail(forms), st, null, null, hm, defs, null);
    }
  }
}

/** Final step of `xa-nt-chk-helper-redefs`: the first name of `ds` (source order) that is a generated helper raises. */
export function xaNtChkHelperHits(ds: unknown, hm: unknown): unknown {
  if ((ds === null)) {
    return true;
  } else if (al_truthy(xaSbHasP(head(ds), hm))) {
    return xaNtHelperClash(head(ds), xaSbGetVal(head(ds), hm));
  } else {
    return xaNtChkHelperHits(tail(ds), hm);
  }
}

/** Raises the helper collision diagnostic for generated name `h` of newtype `n`. */
export function xaNtHelperClash(h: unknown, n: unknown): unknown {
  return xaNtErr(("helper " + (h + (" of newtype " + (n + (" collides with another definition of " + (h + " in this unit")))))));
}

/** Number of generated helper defuns following a newtype record (three for an affine newtype, which has no `-p`). */
export function xaNtGenfnCount(f: unknown, mod: unknown): unknown {
  const tt = xaCmodTyptbl(mod);
  const rep = xaNtRep(nth(1n, f), ((tt === null) ? null : head(tail(tt))));
  if ((pairp(rep) && al_truthy(nth(2n, rep)))) {
    return 3n;
  } else {
    return 4n;
  }
}

/** ` ?ntrep:<n>` record of a newtype name, or nil. */
export function xaNtRep(n: unknown, tbl: unknown): unknown {
  if (((tbl === null) || (stringp(n) === null))) {
    return null;
  } else {
    return xaSbGetVal((" ?ntrep:" + n), tbl);
  }
}

/**
 * Representation test of the erased base on variable `v`: the AIR entry guard for primitives, the declared
 * predicate for a struct or ADT base, `t` when the base erases to `any`.
 */
export function xaNtRepTest(v: unknown, raw: unknown, tbl: unknown): unknown {
  const code = xaNormTypeIn(raw, null, null, null, null);
  const pg = ((al_equal(code, 1n) || al_equal(code, "i64")) ? [sym("__xa_b_fixnump"), v] : (stringp(code) ? xaAirLCmodPrimGuardExpr(v, code) : null));
  if ((!(pg === null))) {
    return pg;
  } else if ((stringp(code) && al_truthy(xaTypIsStructP(code)))) {
    return [stringToSymbol((al_sub(code, 7n, al_len(code)) + "-p")), v];
  } else {
    return true;
  }
}

/**
 * Raw struct slot read `(refop __xa_sv idx)`, wrapped back into the nominal type when field spec `sp` of a raw
 * struct names a newtype, so accessors, updaters and `match` projections agree with the nominal field type.
 */
export function xaNtRawRead(refop: unknown, idx: unknown, sp: unknown, stbl: unknown): unknown {
  const rd = [refop, sym("__xa_sv"), idx];
  const ft = ((pairp(sp) && pairp(tail(sp))) ? nth(1n, sp) : null);
  if ((symbolp(refop) &&
    al_truthy(xaStrIn(al_str(refop), "__xa_raw_f64_ref", "__xa_raw_i64_ref")) &&
    (!(ft === null)) &&
    (!(xaNtStepName(ft, stbl) === null)))) {
    return [sym("__xa_ntwrap"), [sym("quote"), ft], rd];
  } else {
    return rd;
  }
}

/** Generic header parameters as `(Name a ...)` symbols for helper headers, or nil for a plain header. */
export function xaNtTpsyms(hdr: unknown): unknown {
  if (pairp(hdr)) {
    return tail(hdr);
  } else {
    return null;
  }
}

/** Constructor `make-<n>`: wraps its (possibly refined) parameter into the nominal type with a cast. */
export function xaNtMkFn(nstr: unknown, hdr: unknown, sp: unknown): unknown {
  const mp = xaSplitModPrefix(nstr);
  const mksym = stringToSymbol((head(mp) + ("make-" + tail(mp))));
  const par = xaRefMkParam([head(sp), nth(1n, nth(1n, sp)), xaNthSafe(2n, sp)]);
  return xaMacGenDefun(
    mksym,
    xaNtTpsyms(hdr),
    [xaNtStripNil(par)],
    hdr,
    [sym("__xa_ntwrap"), [sym("quote"), hdr], head(sp)]
  );
}

/** Drops a trailing nil predicate slot from a three-element parameter spec. */
export function xaNtStripNil(par: unknown): unknown {
  if ((pairp(par) && al_equal(xaListLen(par), 3n) && (nth(2n, par) === null))) {
    return [head(par), nth(1n, par)];
  } else {
    return par;
  }
}

/** Accessor `<n>-<field>`: unwraps to the base, ensuring a refinement on `result`. */
export function xaNtAccFn(nstr: unknown, hdr: unknown, sp: unknown): unknown {
  const fstr = stringDowncase(al_str(head(sp)));
  const accsym = stringToSymbol((nstr + ("-" + fstr)));
  const base = nth(1n, nth(1n, sp));
  const fsp = (pairp(tail(tail(sp))) ? [head(sp), base, nth(2n, sp)] : [head(sp), base]);
  return xaMacGenDefunPure(
    accsym,
    xaNtTpsyms(hdr),
    [[sym("__xa_sv"), hdr]],
    xaRefAccRet(fsp),
    [sym("__xa_ntunwrap"), [sym("quote"), base], sym("__xa_sv")]
  );
}

/** Updater `<n>-with-<field>`: rewraps the replacement value, checking its refinement like the constructor. */
export function xaNtWithFn(nstr: unknown, hdr: unknown, sp: unknown): unknown {
  const fstr = stringDowncase(al_str(head(sp)));
  const updsym = stringToSymbol((nstr + ("-with-" + fstr)));
  const base = nth(1n, nth(1n, sp));
  const fsp = (pairp(tail(tail(sp))) ? [head(sp), base, nth(2n, sp)] : [head(sp), base]);
  return xaMacGenDefun(
    updsym,
    xaNtTpsyms(hdr),
    [[sym("__xa_sv"), hdr], xaRefUpdParam(fsp, sym("__xa_snv"))],
    hdr,
    [sym("__xa_ntwrap"), [sym("quote"), hdr], sym("__xa_snv")]
  );
}

/** Predicate `<n>-p`: the representation test of the erased base only, never the refinement. */
export function xaNtPredFn(nstr: unknown, raw: unknown, tbl: unknown): unknown {
  return [
    sym("defun"),
    stringToSymbol((nstr + "-p")),
    [sym("v")],
    sym("->"),
    sym("bool"),
    xaNtRepTest(sym("v"), raw, tbl)
  ];
}

/** Expands one carrier into its record and helpers, consed onto `acc` in expansion order (affine: no `-p`). */
export function xaNtExpandDecl(form: unknown, stbl: unknown, acc: unknown): unknown {
  const hdr = nth(1n, form);
  const sp = xaNtCarrierSpec(form);
  const meta = xaNtMeta(form);
  const nstr = nth(1n, meta);
  const rep = xaNtRep(nstr, stbl);
  const raw = ((rep === null) ? sym("any") : head(rep));
  const a1 = cons(xaNtRwExpr(xaNtMkFn(nstr, hdr, sp), stbl), cons(meta, acc));
  const a2 = ((pairp(rep) && al_truthy(nth(2n, rep))) ? a1 : cons(xaNtPredFn(nstr, raw, stbl), a1));
  return cons(
    xaNtRwExpr(xaNtWithFn(nstr, hdr, sp), stbl),
    cons(xaNtRwExpr(xaNtAccFn(nstr, hdr, sp), stbl), a2)
  );
}

/** Nominal code `"nt:<n>:<rk>"` of a declared newtype name, or nil when `s` names none in `tbl`. */
export function xaNtCode(s: unknown, tbl: unknown): unknown {
  const rep = xaNtRep(s, tbl);
  if ((rep === null)) {
    return null;
  } else {
    return ("nt:" + (s + (":" + nth(1n, rep))));
  }
}

/** Nominal code of a raw type head (symbol or application), or nil. */
export function xaNtCodeOfRaw(typ: unknown, tbl: unknown): unknown {
  if ((tbl === null)) {
    return null;
  } else if ((xaSbHasP(" ?nt", tbl) === null)) {
    return null;
  } else if ((symbolp(typ) && (!(typ === null)))) {
    return xaNtCode(stringDowncase(al_str(typ)), tbl);
  } else if ((pairp(typ) && symbolp(head(typ)) && (!(head(typ) === null)))) {
    return xaNtCode(stringDowncase(al_str(head(typ))), tbl);
  } else {
    return null;
  }
}

/** Code a newtype-headed raw type normalizes to: the nominal code, or the erased base once the module is erased. */
export function xaNtNormCode(typ: unknown, tbl: unknown): unknown {
  if (al_truthy(xaSbHasP(" ?nt_erased", tbl))) {
    return xaNteNameCode(stringDowncase(al_str((pairp(typ) ? head(typ) : typ))), tbl);
  } else {
    return xaNtCodeOfRaw(typ, tbl);
  }
}

/** True for a nominal newtype code string. */
export function xaNtCodeP(c: unknown): unknown {
  return (stringp(c) ? ((al_len(c) > 5n) ? stringEqAt(c, 0n, "nt:") : null) : null);
}

/** Newtype name inside a nominal code. */
export function xaNtCodeName(c: unknown): unknown {
  const e = (al_len(c) - 2n);
  return al_sub(c, 3n, e);
}

/** Representation class letter of a nominal code. */
export function xaNtCodeCls(c: unknown): unknown {
  return al_sub(c, (al_len(c) - 1n), al_len(c));
}

/** True for the two internal casts. */
export function xaNtCastHeadP(hn: unknown): unknown {
  return (al_equal(hn, "__xa_ntwrap") || al_equal(hn, "__xa_ntunwrap"));
}

/** Raw type quoted in a cast's first argument. */
export function xaNtCastType(args: unknown): unknown {
  const a = head(args);
  if ((pairp(a) && symbolp(head(a)) && al_equal(al_str(head(a)), "quote"))) {
    return nth(1n, a);
  } else {
    return a;
  }
}

/**
 * Nominal (or base) code a cast evaluates to, normalized through stypes `st` in the scope of the enclosing generated
 * helper `fn`: its own header parameters erase to `any` even where a declared nullary type shares one's name.
 */
export function xaNtCastCode(args: unknown, st: unknown, fn: unknown): unknown {
  const tps = xaNtFnPlainTps(fn, st);
  return xaNormTypeIn(
    xaNtCastType(args),
    st,
    true,
    ((tps === null) ? null : xaStrListToAvl(tps, null)),
    true
  );
}

/** Plain (non-effect) explicit header parameters of function `fn` (` ?gfntp:<fn>`), or nil. */
export function xaNtFnPlainTps(fn: unknown, st: unknown): unknown {
  if (((st === null) || (stringp(fn) === null))) {
    return null;
  } else {
    return xaNtPlainTps(xaSbGetVal((" ?gfntp:" + fn), st), null);
  }
}

/**
 * Canonical disjointness class of a mono code: `"*"` overlaps every class (a nullable `"opt:..."` code included, as it
 * holds `nil` and its base); the generic checker's `"tuple"` is a `vec`, and a singleton symbol keeps its own class,
 * which `sym` contains (`xa-nt-cls-overlap-p`).
 */
export function xaNtCodeClsOf(c: unknown): unknown {
  if (al_equal(c, 1n)) {
    return "i";
  } else if ((al_equal(c, 0n) || (stringp(c) === null))) {
    return "*";
  } else if (al_equal(c, "f64")) {
    return "f";
  } else if ((al_truthy(xaStrIn(c, "int", "num", "number")) || al_truthy(xaTypIsOptP(c)))) {
    return "*";
  } else if (al_truthy(xaStrIn(c, "sym", "bool"))) {
    return "sym";
  } else if (al_truthy(xaStrIn(c, "list", "pair"))) {
    return "pair";
  } else if ((al_truthy(xaStrIn(c, "vec", "pvec", "tuple")) ||
    al_truthy(xaTypIsStructP(c)) ||
    al_truthy(stringEqAt(c, 0n, "tup:")) ||
    al_truthy(stringEqAt(c, 0n, "vecn:")))) {
    return "vec";
  } else if (al_truthy(xaTypRecCodeP(c))) {
    return "map";
  } else {
    return c;
  }
}

/** Disjointness class of one mono member, reading a nominal code through its erased base. */
export function xaNtMemberCls(c: unknown, st: unknown): unknown {
  if (al_truthy(xaNtCodeP(c))) {
    const rep = xaNtRep(xaNtCodeName(c), st);
    if ((rep === null)) {
      return "*";
    } else {
      return xaNtCodeClsOf(xaNormTypeIn(head(rep), null, null, null, null));
    }
  } else {
    return xaNtCodeClsOf(c);
  }
}

/** Members of a mono code (flattening `(or ...)` and `(opt ...)`, adding `"nil"` for nullable forms). */
export function xaNtMembers(c: unknown): unknown {
  if ((pairp(c) && (al_eq(head(c), sym("or")) || al_eq(head(c), sym("or-inf"))))) {
    return tail(c);
  } else if ((pairp(c) && al_eq(head(c), sym("opt")))) {
    return cons("nil", xaNtMembersInner(tail(c)));
  } else if (al_truthy(xaTypIsOptP(c))) {
    return ["nil", xaTypOptInner(c)];
  } else {
    return [c];
  }
}

/** Members of the inner code of a nullable descriptor. */
export function xaNtMembersInner(c: unknown): unknown {
  if ((pairp(c) && (al_eq(head(c), sym("or")) || al_eq(head(c), sym("or-inf"))))) {
    return tail(c);
  } else {
    return [c];
  }
}

/** First member of `ms` (other than nominal code `self`) whose class overlaps class `cls`, or nil. */
export function xaNtOverlap(ms: unknown, self: unknown, cls: unknown, st: unknown): unknown {
  if ((ms === null)) {
    return null;
  } else if (al_equal(head(ms), self)) {
    return xaNtOverlap(tail(ms), self, cls, st);
  } else if (al_equal(head(ms), "nil")) {
    if (al_truthy(xaStrIn(cls, "sym", "pair", "*"))) {
      return "nil";
    } else {
      return xaNtOverlap(tail(ms), self, cls, st);
    }
  } else {
    const mc = xaNtMemberCls(head(ms), st);
    if (al_truthy(xaNtClsOverlapP(mc, cls))) {
      return head(ms);
    } else {
      return xaNtOverlap(tail(ms), self, cls, st);
    }
  }
}

/** True when disjointness classes `a` and `b` overlap: equal, either `"*"`, or `sym` beside a singleton symbol. */
export function xaNtClsOverlapP(a: unknown, b: unknown): unknown {
  return (
    al_equal(a, "*")
      ? true
      : (
        al_equal(b, "*")
          ? true
          : (
            al_equal(a, b)
              ? true
              : al_or(
                (al_equal(a, "sym") ? xaSymLitP(b) : null),
                () => (al_equal(b, "sym") ? xaSymLitP(a) : null)
              )
          )
      )
  );
}

/**
 * Message 11 check for `(<n>-p e)` given the argument's static code; returns t when admissible. A predicate that is
 * `t` (`xa-mty-nt-test-all-p`: a record, tuple, length-indexed vector, `bool`, nullable, union or parametric base)
 * tells nothing apart, so it overlaps every class and is admitted only against the newtype itself, like `(: x N)`.
 */
export function xaNtChkPredCall(n: unknown, targ: unknown, st: unknown): unknown {
  const self = xaNtCode(n, st);
  const cls = (al_truthy(xaMtyNtTestAllP(xaNteNameCode(n, st))) ? "*" : xaNtMemberCls(self, st));
  const bad = (al_equal(targ, 0n) ? 0n : xaNtOverlap(xaNtMembers(targ), self, cls, st));
  if ((bad === null)) {
    return true;
  } else {
    throw new Error(("Type error: " + (n + ("-p cannot distinguish " + (n + (" from " + (xaTypName(xaNtDisp(bad)) + "; newtypes are erased to their base representation, so test a tagged data type instead")))))));
  }
}

/** Displayable code: a nominal code prints as its newtype name. */
export function xaNtDisp(c: unknown): unknown {
  if (al_truthy(xaNtCodeP(c))) {
    return xaNtCodeName(c);
  } else {
    return c;
  }
}

/** Newtype name when `hn` is a `<n>-p` predicate of a non-affine newtype in `st`, else nil. */
export function xaNtPredName(hn: unknown, st: unknown): unknown {
  if ((stringp(hn) &&
    (al_len(hn) > 2n) &&
    al_truthy(stringEqAt(hn, (al_len(hn) - 2n), "-p")) &&
    al_truthy(xaSbHasP(" ?nt", st)))) {
    const n = al_sub(hn, 0n, (al_len(hn) - 2n));
    const rep = xaNtRep(n, st);
    if ((pairp(rep) && (nth(2n, rep) === null))) {
      return n;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Message 12: a newtype predicate used as a first-class value. */
export function xaNtChkPredValue(hn: unknown, st: unknown): unknown {
  const n = xaNtPredName(hn, st);
  if ((n === null)) {
    return true;
  } else {
    throw new Error(("Type error: newtype predicate " + (hn + " cannot be used as a value; its answer depends on the static type of its argument")));
  }
}

/** True when a mono code mentions a nominal newtype code anywhere. */
export function xaNtCodeHasNtP(c: unknown): unknown {
  if (al_truthy(xaNtCodeP(c))) {
    return true;
  } else if (al_truthy(xaTypIsOptP(c))) {
    return xaNtCodeHasNtP(xaTypOptInner(c));
  } else if (pairp(c)) {
    return xaNtListHasNtP(tail(c));
  } else {
    return null;
  }
}

/** List form of `xa-nt-code-has-nt-p`. */
export function xaNtListHasNtP(xs: unknown): unknown {
  if ((pairp(xs) === null)) {
    return xaNtCodeHasNtP(xs);
  } else if (al_truthy(xaNtCodeHasNtP(head(xs)))) {
    return true;
  } else {
    return xaNtListHasNtP(tail(xs));
  }
}

/** True when every member code is a known identity (no `any`, unknown or error member). */
export function xaNtAllKnownP(ms: unknown): unknown {
  if ((ms === null)) {
    return true;
  } else if ((al_equal(head(ms), "nil") || al_truthy(xaNtKnownP(head(ms))))) {
    return xaNtAllKnownP(tail(ms));
  } else {
    return null;
  }
}

/** True when member code `a` matches any code in `m2` (treating `sym` and singleton `"sym:<name>"` as overlapping). */
export function xaNtMemberInP(a: unknown, m2: unknown): unknown {
  if ((m2 === null)) {
    return null;
  } else if ((al_equal(a, head(m2)) || al_truthy(xaSymMonoCompatP(a, head(m2))))) {
    return true;
  } else {
    return xaNtMemberInP(a, tail(m2));
  }
}

/** True when the member lists share a member. */
export function xaNtCommonP(m1: unknown, m2: unknown): unknown {
  if ((m1 === null)) {
    return null;
  } else if (al_truthy(xaNtMemberInP(head(m1), m2))) {
    return true;
  } else {
    return xaNtCommonP(tail(m1), m2);
  }
}

/** Display name of a mono code for messages 13 and 19: nominal codes print as their newtype name. */
export function xaNtCodeDisp(c: unknown): unknown {
  const n = xaNtIdent(c);
  if (((!(n === null)) && al_equal(n, c))) {
    return xaNtCodeName(n);
  } else if ((pairp(c) && (al_eq(head(c), sym("or")) || al_eq(head(c), sym("or-inf"))))) {
    return ("(or" + (xaNtDispList(tail(c), "") + ")"));
  } else {
    return xaTypName(xaNtDisp(c));
  }
}

/** Space-prefixed display names of member codes. */
export function xaNtDispList(ms: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return acc;
  } else {
    return xaNtDispList(tail(ms), (acc + (" " + xaNtCodeDisp(head(ms)))));
  }
}

/** The one nominal identity of a mono code (a bare `nt:` code or its nullable form), else nil. */
export function xaNtIdent(c: unknown): unknown {
  if (al_truthy(xaNtCodeP(c))) {
    return c;
  } else if ((al_truthy(xaTypIsOptP(c)) && al_truthy(xaNtCodeP(xaTypOptInner(c))))) {
    return xaTypOptInner(c);
  } else if ((pairp(c) && al_eq(head(c), sym("opt")))) {
    return xaNtIdent(tail(c));
  } else {
    return null;
  }
}

/** True when `c` is a known nominal identity (a newtype, struct, ADT or concrete base) other than `any`. */
export function xaNtKnownP(c: unknown): unknown {
  return (
    al_bool((!(al_equal(c, 0n)))) &&
    ((stringp(c) || al_equal(c, 1n)) && al_bool((!(al_truthy(xaStrIn(c, "nil", "__err__"))))))
  );
}

/**
 * Message 13 for an equality builtin between two fully known static types with a newtype among them and no
 * member in common (two different identities, `(or UserId str)` against `OrderId`, a newtype against its base).
 */
export function xaNtChkEqCall(op: unknown, t1: unknown, t2: unknown): unknown {
  const m1 = xaNtMembers(t1);
  const m2 = xaNtMembers(t2);
  if (((al_truthy(xaNtListHasNtP(m1)) || al_truthy(xaNtListHasNtP(m2))) &&
    al_truthy(xaNtAllKnownP(m1)) &&
    al_truthy(xaNtAllKnownP(m2)) &&
    (xaNtCommonP(m1, m2) === null))) {
    return xaNtEqErr(op, xaNtCodeDisp(t1), xaNtCodeDisp(t2));
  } else {
    return true;
  }
}

/** Raises message 13 with display names `d1` and `d2`. */
export function xaNtEqErr(op: unknown, d1: unknown, d2: unknown): unknown {
  throw new Error(("Type error: " + (op + (" compares " + (d1 + (" with " + (d2 + "; newtypes are erased to their base representation, so unwrap both sides or compare values of one type")))))));
}

/**
 * Message 13 for `case` literal keys compared against a newtype scrutinee; returns `v` (the exhaustiveness result
 * the caller threads through) when admissible. A nullable `(? N)` scrutinee may still match `nil`.
 */
export function xaNtChkCaseMono(scrut: unknown, cls: unknown, env: unknown, state: unknown, v: unknown): unknown {
  const st = nth(2n, state);
  if (((st === null) || (xaSbHasP(" ?nt", st) === null))) {
    return v;
  } else {
    const ts = xaTypInferVal(scrut, env, state);
    const n = xaNtIdent(ts);
    const optP = (al_bool((!(n === null))) && al_bool((!(al_equal(n, ts)))));
    const lit = ((n === null) ? null : xaNtCaseLit(cls, optP));
    if ((lit === null)) {
      return v;
    } else {
      return xaNtEqErr("case", xaNtCodeName(n), lit);
    }
  }
}

/** Type name of the first disallowed literal key among `case` clauses, else nil. */
export function xaNtCaseLit(cls: unknown, optP: unknown): unknown {
  if ((pairp(cls) === null)) {
    return null;
  } else if ((pairp(head(cls)) === null)) {
    return xaNtCaseLit(tail(cls), optP);
  } else {
    const k = xaNtLitKind(head(head(cls)), optP);
    if ((k === null)) {
      return xaNtCaseLit(tail(cls), optP);
    } else {
      return k;
    }
  }
}

/** Type name of one key inside a `case` key list `(k1 k2 ...)`: `t` is the literal boolean `t`, not a catch-all. */
export function xaNtLitKindElem(k: unknown, optP: unknown): unknown {
  if ((k === null)) {
    if (al_truthy(optP)) {
      return null;
    } else {
      return "nil";
    }
  } else if (al_eq(k, true)) {
    return "bool";
  } else if (stringp(k)) {
    return "str";
  } else if ((numberp(k) && f64p(k))) {
    return "f64";
  } else if (numberp(k)) {
    return "i64";
  } else if (symbolp(k)) {
    return ("'" + stringDowncase(al_str(k)));
  } else {
    return null;
  }
}

/** Type name of a literal `case` key (or the first disallowed literal of a key list): `i64`, `f64`, `str`, `nil`, `bool`, or `'sym`. */
export function xaNtLitKind(k: unknown, optP: unknown): unknown {
  if ((k === null)) {
    if (al_truthy(optP)) {
      return null;
    } else {
      return "nil";
    }
  } else if (al_eq(k, true)) {
    return null;
  } else if (stringp(k)) {
    return "str";
  } else if ((numberp(k) && f64p(k))) {
    return "f64";
  } else if (numberp(k)) {
    return "i64";
  } else if (symbolp(k)) {
    const low = stringDowncase(al_str(k));
    if (al_truthy(xaStrIn(low, "else", "otherwise", "default", "t"))) {
      return null;
    } else {
      return ("'" + low);
    }
  } else if ((pairp(k) && al_equal(xaNtHeadName(k), "quote") && pairp(tail(k)))) {
    return xaNtLitKindElem(nth(1n, k), optP);
  } else if (pairp(k)) {
    return xaNtLitKindList(k, optP);
  } else {
    return null;
  }
}

/** List form of `xa-nt-lit-kind-elem`. */
export function xaNtLitKindList(ks: unknown, optP: unknown): unknown {
  if ((pairp(ks) === null)) {
    return null;
  } else {
    const d = xaNtLitKindElem(head(ks), optP);
    if ((d === null)) {
      return xaNtLitKindList(tail(ks), optP);
    } else {
      return d;
    }
  }
}

/** Collection builtins that never apply to a newtype implicitly (message 19). */
export function xaNtCollOpP(hn: unknown): unknown {
  return xaStrIn(
    hn,
    "at",
    "len",
    "put",
    "get",
    "has",
    "del",
    "vec-set",
    "vec-ref",
    "vec-len",
    "sub",
    "slice",
    "map-get",
    "map-put",
    "map-has",
    "map-del",
    "string-length",
    "length",
    "first",
    "rest",
    "car",
    "cdr",
    "nth",
    "vec-push",
    "push"
  );
}

/** Message 19: a collection builtin applied to a value of static newtype type. */
export function xaNtChkCollCall(op: unknown, targ: unknown, st: unknown): unknown {
  const n = xaNtIdent(targ);
  if (((!(n === null)) && al_equal(n, targ))) {
    const nm = xaNtCodeName(n);
    const m = xaSbGetVal((" ?ntmeta:" + nm), st);
    throw new Error(("Type error: " + (op + (" cannot take newtype " + (nm + ("; unwrap it with " + (nm + ("-" + ((pairp(m) ? nth(4n, m) : "val") + " first")))))))));
  } else {
    return true;
  }
}

/** True for the equality builtins message 13 covers. */
export function xaNtEqOpP(hn: unknown): unknown {
  return xaStrIn(hn, "equal", "eq", "=", "/=", "__xa_b_equal", "__xa_b_eq", "__xa_b_num_eq");
}

/** True when newtype `n` is refined in `st`: its own record or a newtype it is declared over carries a predicate. */
export function xaNtRefinedNameP(n: unknown, st: unknown, seen: unknown): unknown {
  const m = xaSbGetVal((" ?ntmeta:" + n), st);
  if (((pairp(m) === null) || al_truthy(member(n, seen)))) {
    return null;
  } else if ((!(nth(5n, m) === null))) {
    return true;
  } else {
    const nx = xaNtStepName(nth(3n, m), st);
    if ((nx === null)) {
      return null;
    } else {
      return xaNtRefinedNameP(nx, st, cons(n, seen));
    }
  }
}

/**
 * Positive effect-claim table seed (`name -> t`, or `acc` when none) of the refined newtypes among the
 * `" ?ntmeta:<n>"` records of `keys` in `st0` whose own record carries a predicate (`xa-gtyp-claim-noms`); a newtype
 * declared over a refined one claims through its base in that table's fixpoint.
 */
export function xaNtRefinedClaims(keys: unknown, st0: unknown, acc: unknown): unknown {
  if ((keys === null)) {
    return acc;
  } else {
    const k = head(keys);
    const m = (
      (stringp(k) && (al_len(k) > 9n) && al_truthy(stringEqAt(k, 0n, " ?ntmeta:")))
        ? (st0.get(k) ?? null)
        : null
    );
    return xaNtRefinedClaims(tail(keys), st0, ((pairp(m) && (!(nth(5n, m) === null))) ? xaAvlPut(al_sub(k, 9n, al_len(k)), true, acc) : acc));
  }
}

/**
 * Variance of argument `idx` of a `("g"/"m" name args)` term for the refined-flow walks: the immutable builtin
 * containers and records are covariant (`'cov`), a `pid` protocol is invariant (`'inv`), and a user generic (struct,
 * ADT or newtype) reads its field-use variance from `" ?tvar"` (`'cov`, `'contra`, `'inv`, or `'none` for a phantom
 * parameter); a position the table does not cover is invariant.
 */
export function xaNtGrefVar(name: unknown, idx: unknown, st: unknown): unknown {
  if ((al_truthy(xaGtrecNameP(name)) ||
    al_truthy(xaStrIn(name, "list", "vec", "pvec", "pair", "tuple", "map", "future")))) {
    return sym("cov");
  } else if (al_equal(name, "pid")) {
    return sym("inv");
  } else {
    const tv = xaSbGetVal(" ?tvar", st);
    const vs = ((tv === null) ? null : xaSbGetVal(name, tv));
    const v = xaNthSafe(idx, vs);
    if (al_eq(v, sym("cov"))) {
      return sym("cov");
    } else if (al_eq(v, sym("contra"))) {
      return sym("contra");
    } else if (al_eq(v, sym("none"))) {
      return sym("none");
    } else {
      return sym("inv");
    }
  }
}

/**
 * Pushes the arguments `args` of a `("g"/"m" name args)` term onto a polarity worklist of `(term . positive-p)` items
 * read in polarity `pos`, by each position's variance: an invariant one both ways, a contravariant one flipped, a
 * phantom one not at all.
 */
export function xaNtGrefPushG(name: unknown, args: unknown, idx: unknown, pos: unknown, st: unknown, rem: unknown): unknown {
  if ((pairp(args) === null)) {
    return rem;
  } else {
    const v = xaNtGrefVar(name, idx, st);
    const a = head(args);
    return xaNtGrefPushG(name, tail(args), (idx + 1n), pos, st, (al_eq(v, sym("cov")) ? cons(cons(a, pos), rem) : (al_eq(v, sym("contra")) ? cons(cons(a, al_bool((!al_truthy(pos)))), rem) : (al_eq(v, sym("none")) ? rem : cons(cons(a, true), cons(cons(a, null), rem))))));
  }
}

/** Pushes every term of the list `xs` onto a polarity worklist as an item of polarity `pos`. */
export function xaNtGrefPushPol(xs: unknown, pos: unknown, rem: unknown): unknown {
  if ((pairp(xs) === null)) {
    return rem;
  } else {
    return xaNtGrefPushPol(tail(xs), pos, cons(cons(head(xs), pos), rem));
  }
}

/**
 * Refined newtype met at a positive item of the worklist `stk` of `(term . positive-p)` items, or nil. A positive
 * position is one its holder reads a value from (the term itself, `(? T)`, union and `values` members, container
 * elements and record fields, a function result); a function parameter flips the polarity, since the holder supplies
 * that value, and a generic argument follows its variance (`xa-nt-gref-push-g`). Seeded positive, the walk finds where
 * an unknown value would be read as a refined one; seeded negative, where a function inside the term expects one.
 */
export function xaNtGrefPol(stk: unknown, subst: unknown, st: unknown, n: unknown): unknown {
  if (((stk === null) || (n > xaGtypSizeLim()))) {
    return null;
  } else {
    const d = xaGtypDeref(head(head(stk)), subst);
    const pos = tail(head(stk));
    const rem = tail(stk);
    if ((al_truthy(pos) &&
      al_truthy(xaNtCodeP(d)) &&
      al_truthy(xaNtRefinedNameP(xaNtCodeName(d), st, null)))) {
      return xaNtCodeName(d);
    } else if ((pairp(d) === null)) {
      return xaNtGrefPol(rem, subst, st, (n + 1n));
    } else if ((al_truthy(pos) &&
      al_truthy(xaStrIn(head(d), "g", "m")) &&
      stringp(nth(1n, d)) &&
      al_truthy(xaNtRefinedNameP(nth(1n, d), st, null)))) {
      return nth(1n, d);
    } else if (al_truthy(xaStrIn(head(d), "g", "m"))) {
      return xaNtGrefPol(xaNtGrefPushG(nth(1n, d), xaNthSafe(2n, d), 0n, pos, st, rem), subst, st, (n + 1n));
    } else if (al_equal(head(d), "fn")) {
      return xaNtGrefPol(cons(
        cons(xaNthSafe(2n, d), pos),
        xaNtGrefPushPol(xaNthSafe(1n, d), al_bool((!al_truthy(pos))), rem)
      ), subst, st, (n + 1n));
    } else if (al_truthy(xaStrIn(head(d), "or", "values"))) {
      return xaNtGrefPol(xaNtGrefPushPol(xaNthSafe(1n, d), pos, rem), subst, st, (n + 1n));
    } else if (al_equal(head(d), "h")) {
      return xaNtGrefPol(xaNtGrefPushPol(xaNthSafe(2n, d), pos, rem), subst, st, (n + 1n));
    } else if (al_truthy(xaStrIn(head(d), "?", "u"))) {
      return xaNtGrefPol(xaNtGrefPushPol(tail(d), pos, rem), subst, st, (n + 1n));
    } else if (al_equal(head(d), "vn")) {
      return xaNtGrefPol(cons(cons(xaNthSafe(2n, d), pos), rem), subst, st, (n + 1n));
    } else {
      return xaNtGrefPol(rem, subst, st, (n + 1n));
    }
  }
}

/**
 * Refined newtype read at a positive position of term `t0` (an unknown value flowing into `t0` would be read there as a
 * refined one), or nil.
 */
export function xaNtGrefPos(t0: unknown, subst: unknown, st: unknown): unknown {
  return xaNtGrefPol([cons(t0, true)], subst, st, 0n);
}

/**
 * Refined newtype a function held inside term `t0` expects as an argument (once `t0` is widened to `any`, a bare
 * container or a bare `fn`, any value could be passed there), or nil.
 */
export function xaNtGrefNeg(t0: unknown, subst: unknown, st: unknown): unknown {
  return xaNtGrefPol([cons(t0, null)], subst, st, 0n);
}

/** True for a bare container or `fn` name, a type that stands for every instance of its shape (its positions unknown). */
export function xaNtGrefBareNameP(d: unknown): unknown {
  return (stringp(d) ? xaStrIn(d, "vec", "list", "pvec", "pair", "tuple", "map", "fn", "future") : null);
}

/**
 * True when bare container or `fn` name `da` (an actual standing for every instance, its positions unknown) meets an
 * expected instance `dk` of a shape it may hold: `vec` or `tuple` against `(vec T)`, `(tuple ...)`, `(vec T N)` or a
 * vector literal, a bare `pair` or `list` against `(list T)` or `(pair A B)`, `map` against `(map K V)` or a record,
 * `fn` against a function type.
 */
export function xaNtGrefBareP(da: unknown, dk: unknown): unknown {
  if ((al_truthy(xaStrIn(head(dk), "g", "m")) && al_truthy(xaStrIn(da, "pair", "list")))) {
    return xaStrIn(nth(1n, dk), "pair", "list");
  } else if ((al_truthy(xaStrIn(head(dk), "g", "m")) && al_truthy(xaStrIn(da, "vec", "tuple")))) {
    return xaStrIn(nth(1n, dk), "vec", "tuple");
  } else if ((al_truthy(xaStrIn(head(dk), "g", "m")) && al_equal(da, "map"))) {
    return (al_equal(nth(1n, dk), "map") ? true : xaGtrecNameP(nth(1n, dk)));
  } else if (al_truthy(xaStrIn(head(dk), "g", "m"))) {
    return al_equal(da, nth(1n, dk));
  } else if (al_equal(head(dk), "fn")) {
    return al_equal(da, "fn");
  } else if (al_equal(head(dk), "vn")) {
    return xaStrIn(da, "vec", "tuple");
  } else if (al_equal(head(dk), "h")) {
    return al_equal(da, nth(1n, dk));
  } else {
    return null;
  }
}

/**
 * Refined newtype the flow of actual `da` into expected `dk` exposes at their top, or nil: an unknown actual (`any`,
 * or a bare name standing for every instance of `dk`'s shape) where `dk` reads a refined value, or a known actual
 * widened to `any` or a bare name while a function it holds expects a refined argument.
 */
export function xaNtGrefLeaf(da: unknown, dk: unknown, subst: unknown, st: unknown): unknown {
  if ((da === null)) {
    if ((dk === null)) {
      return null;
    } else {
      return xaNtGrefPos(dk, subst, st);
    }
  } else if ((dk === null)) {
    if (pairp(da)) {
      return xaNtGrefNeg(da, subst, st);
    } else {
      return null;
    }
  } else if ((pairp(da) && al_truthy(xaNtGrefBareNameP(dk)))) {
    return xaNtGrefNeg(da, subst, st);
  } else if ((stringp(da) && pairp(dk) && al_truthy(xaNtGrefBareP(da, dk)))) {
    return xaNtGrefPos(dk, subst, st);
  } else {
    return null;
  }
}

/**
 * Refined newtype the flow of actual term `ta` into expected term `tk` lets an unknown value reach, or nil, checked at
 * the top and at every position the two terms share (`xa-nt-gref-step`), so no unknown value reaches a refined newtype
 * through a container element, record field, union member, option or function result, nor through the parameter of a
 * function once the function is widened. Worklist of `(actual . expected)` pairs.
 */
export function xaNtGrefHole(stk: unknown, subst: unknown, st: unknown, n: unknown): unknown {
  if (((stk === null) || (n > xaGtypSizeLim()))) {
    return null;
  } else {
    const da = xaGtypDeref(head(head(stk)), subst);
    const dk = xaGtypDeref(tail(head(stk)), subst);
    const hit = xaNtGrefLeaf(da, dk, subst, st);
    if ((hit === null)) {
      return xaNtGrefHole(xaNtGrefStep(da, dk, subst, st, tail(stk)), subst, st, (n + 1n));
    } else {
      return hit;
    }
  }
}

/**
 * Worklist step of `xa-nt-gref-hole` for known terms `da` (actual) and `dk` (expected): pushes the `(actual . expected)`
 * pairs of the positions they share in the direction values flow. A function parameter and a contravariant generic
 * argument flow from the expected side into the actual one, so their pairs are swapped; an actual union meets the
 * expected type with every member, and an expected union every member with the actual (the value may be read as any).
 */
export function xaNtGrefStep(da: unknown, dk: unknown, subst: unknown, st: unknown, rem: unknown): unknown {
  if ((pairp(dk) === null)) {
    return rem;
  } else if (al_equal(head(dk), "?")) {
    return cons(cons(((pairp(da) && al_equal(head(da), "?")) ? nth(1n, da) : da), nth(1n, dk)), rem);
  } else if ((pairp(da) && al_equal(head(da), "or"))) {
    return xaNtGrefPushPol(nth(1n, da), dk, rem);
  } else if (al_equal(head(dk), "or")) {
    return xaNtGrefToEach(da, nth(1n, dk), rem);
  } else if ((pairp(da) === null)) {
    return rem;
  } else if (al_equal(head(da), "?")) {
    return cons(cons(nth(1n, da), dk), rem);
  } else if ((al_truthy(xaGtrecTermP(da)) && al_truthy(xaGtrecTermP(dk)))) {
    return xaNtGrefRecPairs(da, dk, subst, rem);
  } else if ((al_truthy(xaStrIn(head(da), "g", "m")) &&
    al_truthy(xaStrIn(head(dk), "g", "m")) &&
    al_equal(nth(1n, da), nth(1n, dk)))) {
    return xaNtGrefZipG(nth(1n, dk), xaNthSafe(2n, da), xaNthSafe(2n, dk), 0n, st, rem);
  } else if ((al_equal(head(da), "fn") && al_equal(head(dk), "fn"))) {
    return cons(
      cons(xaNthSafe(2n, da), xaNthSafe(2n, dk)),
      xaNtGrefZip(xaNthSafe(1n, dk), xaNthSafe(1n, da), rem)
    );
  } else if ((al_equal(head(da), "values") && al_equal(head(dk), "values"))) {
    return xaNtGrefZip(nth(1n, da), nth(1n, dk), rem);
  } else {
    return xaNtGrefElems(da, dk, subst, rem);
  }
}

/**
 * Pushes the argument pairs of two applications of one generic `name` in their flow direction: a covariant argument
 * `(a . k)`, a contravariant one `(k . a)`, an invariant one both ways, a phantom one neither.
 */
export function xaNtGrefZipG(name: unknown, as: unknown, ks: unknown, idx: unknown, st: unknown, rem: unknown): unknown {
  if (((pairp(as) === null) || (pairp(ks) === null))) {
    return rem;
  } else {
    const v = xaNtGrefVar(name, idx, st);
    return xaNtGrefZipG(name, tail(as), tail(ks), (idx + 1n), st, (al_eq(v, sym("cov")) ? cons(cons(head(as), head(ks)), rem) : (al_eq(v, sym("contra")) ? cons(cons(head(ks), head(as)), rem) : (al_eq(v, sym("none")) ? rem : cons(cons(head(as), head(ks)), cons(cons(head(ks), head(as)), rem))))));
  }
}

/**
 * Field pairs of two record terms by key, over their flattened views: a shared key pairs its two field types, and a
 * key only the expected record has meets `any` when the actual record is open (its other fields are unknown).
 */
export function xaNtGrefRecPairs(da: unknown, dk: unknown, subst: unknown, rem: unknown): unknown {
  const fa = xaGtrecFlat(da, subst);
  const fk = xaGtrecFlat(dk, subst);
  const c = xaGtrecCmp(xaGtrecFFields(fa), xaGtrecFFields(fk), true, null, null, null);
  return xaObjWasmBs(
    nth(1n, c),
    (
      (al_truthy(nth(1n, fa)) && (nth(2n, fa) === null))
        ? xaNtGrefUnknownFields(nth(3n, c), rem)
        : rem
    )
  );
}

/** Pushes `(any . T)` for the type `T` of every record field of `fs`. */
export function xaNtGrefUnknownFields(fs: unknown, rem: unknown): unknown {
  if ((fs === null)) {
    return rem;
  } else {
    return xaNtGrefUnknownFields(tail(fs), cons(cons(null, nth(2n, head(fs))), rem));
  }
}

/**
 * Element view of a sequence term: `("hom" T)` for one element type (`(vec T)`, `(list T)`, `(pvec T)`, a
 * length-indexed `("vn" kind T n)`), `("pos" T1 ...)` per position (a tuple, a literal `("h" ctor (T1 ...))`), else nil.
 */
export function xaNtGrefSeq(d: unknown): unknown {
  if (al_equal(head(d), "vn")) {
    return ["hom", xaNthSafe(2n, d)];
  } else if ((al_equal(head(d), "h") && pairp(xaNthSafe(2n, d)))) {
    return cons("pos", nth(2n, d));
  } else if ((al_truthy(xaStrIn(head(d), "g", "m")) &&
    al_truthy(xaStrIn(nth(1n, d), "vec", "list", "pvec")) &&
    pairp(xaNthSafe(2n, d)))) {
    return ["hom", head(nth(2n, d))];
  } else if ((al_truthy(xaStrIn(head(d), "g", "m")) &&
    al_equal(nth(1n, d), "tuple") &&
    pairp(xaNthSafe(2n, d)))) {
    return cons("pos", nth(2n, d));
  } else {
    return null;
  }
}

/**
 * Element pairs of two known terms of different shapes the checker lets meet: a pair's head and tail against a list,
 * a list against a pair, sequence elements against sequence elements (`xa-nt-gref-seq`: one element type feeds every
 * slot, slots of equal count pair by position, any other slot meets the one element type), and record fields against
 * the value type of a map, either way round.
 */
export function xaNtGrefElems(da: unknown, dk: unknown, subst: unknown, rem: unknown): unknown {
  if ((al_truthy(xaNtGrefAppP(da, "pair")) && al_truthy(xaNtGrefAppP(dk, "list")))) {
    return cons(cons(head(nth(2n, da)), head(nth(2n, dk))), cons(cons(xaNthSafe(1n, nth(2n, da)), dk), rem));
  } else if ((al_truthy(xaNtGrefAppP(da, "list")) && al_truthy(xaNtGrefAppP(dk, "pair")))) {
    return cons(cons(head(nth(2n, da)), head(nth(2n, dk))), cons(cons(da, xaNthSafe(1n, nth(2n, dk))), rem));
  } else if ((al_truthy(xaGtrecTermP(da)) && al_truthy(xaNtGrefAppP(dk, "map")))) {
    return xaNtGrefPushPol(xaGtrecFieldTypes(xaGtrecFFields(xaGtrecFlat(da, subst)), null), xaNthSafe(1n, nth(2n, dk)), rem);
  } else if ((al_truthy(xaNtGrefAppP(da, "map")) && al_truthy(xaGtrecTermP(dk)))) {
    return xaNtGrefToEach(xaNthSafe(1n, nth(2n, da)), xaGtrecFieldTypes(xaGtrecFFields(xaGtrecFlat(dk, subst)), null), rem);
  } else {
    return xaNtGrefSeqPairs(xaNtGrefSeq(da), xaNtGrefSeq(dk), rem);
  }
}

/** True for a `("g"/"m" name (args ...))` application of builtin container `name` with at least one argument. */
export function xaNtGrefAppP(d: unknown, name: unknown): unknown {
  return (
    al_truthy(xaStrIn(head(d), "g", "m"))
      ? (al_equal(nth(1n, d), name) && pairp(xaNthSafe(2n, d)))
      : null
  );
}

/** Pairs the element views `sa` (actual) and `sk` (expected) of `xa-nt-gref-elems`. */
export function xaNtGrefSeqPairs(sa: unknown, sk: unknown, rem: unknown): unknown {
  if (((sa === null) || (sk === null))) {
    return rem;
  } else if (al_equal(head(sk), "hom")) {
    return xaNtGrefPushPol(tail(sa), nth(1n, sk), rem);
  } else if (al_equal(head(sa), "hom")) {
    return xaNtGrefToEach(nth(1n, sa), tail(sk), rem);
  } else if (al_equal(xaListLen(tail(sa)), xaListLen(tail(sk)))) {
    return xaNtGrefZip(tail(sa), tail(sk), rem);
  } else {
    return rem;
  }
}

/** Pushes `(a . k)` for actual term `a` against every expected term `k` of `ks` onto `rem`. */
export function xaNtGrefToEach(a: unknown, ks: unknown, rem: unknown): unknown {
  if ((pairp(ks) === null)) {
    return rem;
  } else {
    return xaNtGrefToEach(a, tail(ks), cons(cons(a, head(ks)), rem));
  }
}

/** Pushes the pairs of two term lists, position by position, onto `rem`. */
export function xaNtGrefZip(as: unknown, ks: unknown, rem: unknown): unknown {
  if (((pairp(as) === null) || (pairp(ks) === null))) {
    return rem;
  } else {
    return xaNtGrefZip(tail(as), tail(ks), cons(cons(head(as), head(ks)), rem));
  }
}

/**
 * Message 18 in the generic checker: an actual term `ta` flowing into expected term `tk` lets a value of static type
 * `any` reach a refined newtype (`xa-nt-gref-hole`: directly, at a position the terms share, or through the parameter
 * of a function widened to `any`, a bare `fn` or an `any` parameter); returns t when admissible.
 */
export function xaNtGchkRefined(ta: unknown, tk: unknown, state: unknown, dyn: unknown): unknown {
  return xaNtGchkRefinedIn(ta, tk, al_vec_ref(state, 3n), head(dyn));
}

/** `xa-nt-gchk-refined` over symbol table `st` and substitution `subst` (the typed-match analysis holds no state). */
export function xaNtGchkRefinedIn(ta: unknown, tk: unknown, st: unknown, subst: unknown): unknown {
  if (((st === null) || (xaSbHasP(" ?nt", st) === null))) {
    return true;
  } else {
    const n = xaNtGrefHole([cons(ta, tk)], subst, st, 0n);
    if ((n === null)) {
      return true;
    } else {
      const mp = xaSplitModPrefix(n);
      throw new Error(("Type error: a value of type any cannot flow into refined newtype " + (n + ("; construct it with " + (head(mp) + ("make-" + tail(mp)))))));
    }
  }
}

/** `xa-nt-gchk-refined` over argument and parameter term lists. */
export function xaNtGchkRefinedArgs(args: unknown, exps: unknown, state: unknown, dyn: unknown): unknown {
  if (((pairp(args) === null) || (pairp(exps) === null))) {
    return true;
  } else {
    const _r = xaNtGchkRefined(head(args), head(exps), state, dyn);
    return xaNtGchkRefinedArgs(tail(args), tail(exps), state, dyn);
  }
}

/** `xa-nt-gchk-refined` of every actual term of `args` against an `any` parameter (a call to an all-`any` signature). */
export function xaNtGchkRefinedUnk(args: unknown, state: unknown, dyn: unknown): unknown {
  if ((pairp(args) === null)) {
    return true;
  } else {
    const _r = xaNtGchkRefined(head(args), null, state, dyn);
    return xaNtGchkRefinedUnk(tail(args), state, dyn);
  }
}

/** Message 12 for a newtype predicate read as a value (a bare symbol not bound locally); returns t otherwise. */
export function xaNtChkSymVal(expr: unknown, env: unknown, st: unknown): unknown {
  if ((symbolp(expr) &&
    (!(expr === null)) &&
    al_truthy(xaSbHasP(" ?nt", st)) &&
    (xaSbHasP(al_str(expr), env) === null))) {
    return xaNtChkPredValue(stringDowncase(al_str(expr)), st);
  } else {
    return true;
  }
}

/**
 * Mono-checker newtype rules for one call: `<n>-p` admissibility, nominal equality and refined flow
 * (arguments and the expected result); a module without newtypes returns t at once.
 */
export function xaNtChkMonoCall(hn: unknown, args: unknown, expr: unknown, env: unknown, exp: unknown, state: unknown): unknown {
  const st = nth(2n, state);
  if (((st === null) || (xaSbHasP(" ?nt", st) === null) || al_truthy(xaSbHasP(hn, env)))) {
    return true;
  } else {
    const pn = xaNtPredName(hn, st);
    const fhit = xaSbGetVal(hn, nth(1n, state));
    const _p = (
      ((!(pn === null)) && pairp(args) && (tail(args) === null))
        ? xaNtChkPredCall(pn, xaTypInferVal(head(args), env, state), st)
        : true
    );
    const _e = (
      (al_truthy(xaNtEqOpP(xaBiName(hn))) &&
        pairp(args) &&
        pairp(tail(args)) &&
        (tail(tail(args)) === null))
        ? xaNtChkEqCall(xaBiName(hn), xaTypInferVal(head(args), env, state), xaTypInferVal(nth(1n, args), env, state))
        : true
    );
    if (((fhit === null) && pairp(args) && al_truthy(xaNtCollOpP(xaBiName(hn))))) {
      return xaNtChkCollCall(xaBiName(hn), xaTypInferVal(head(args), env, state), st);
    } else {
      return true;
    }
  }
}

/**
 * Mono view of one dereferenced generic member term: nominal codes, base codes, `"struct:<n>"`, container heads,
 * `0` for unknown, parametric and unification terms.
 */
export function xaNtGmemberCode(t0: unknown, st: unknown): unknown {
  if ((t0 === null)) {
    return 0n;
  } else if (al_equal(t0, "i64")) {
    return 1n;
  } else if (stringp(t0)) {
    return t0;
  } else if ((pairp(t0) && al_equal(head(t0), "g") && stringp(nth(1n, t0)))) {
    const c = xaNtCode(nth(1n, t0), st);
    if ((!(c === null))) {
      return c;
    } else if (al_truthy(xaStrIn(nth(1n, t0), "vec", "list", "pvec", "map", "pair", "tuple"))) {
      return nth(1n, t0);
    } else if (al_truthy(xaGtrecNameP(nth(1n, t0)))) {
      return "map";
    } else {
      return ("struct:" + nth(1n, t0));
    }
  } else if ((pairp(t0) && al_equal(head(t0), "fn"))) {
    return "fn";
  } else {
    return 0n;
  }
}

/** Mono union code of a generic term (members of `("or" ...)` and `("?" x)` flattened, `nil` kept). */
export function xaNtGcode(t0: unknown, dyn: unknown, st: unknown): unknown {
  const d = xaGtypDeref(t0, head(dyn));
  if ((pairp(d) && al_equal(head(d), "?"))) {
    return cons(sym("or"), cons("nil", xaNtGcodeList([nth(1n, d)], dyn, st, null)));
  } else if ((pairp(d) && al_equal(head(d), "or") && pairp(tail(d)))) {
    return cons(sym("or"), xaNtGcodeList(nth(1n, d), dyn, st, null));
  } else {
    return xaNtGmemberCode(d, st);
  }
}

/** Member codes of a list of generic terms, flattening nested unions. */
export function xaNtGcodeList(ts: unknown, dyn: unknown, st: unknown, acc: unknown): unknown {
  if ((pairp(ts) === null)) {
    return reverse(acc);
  } else {
    const c = xaNtGcode(head(ts), dyn, st);
    return xaNtGcodeList(tail(ts), dyn, st, ((pairp(c) && al_eq(head(c), sym("or"))) ? xaRevPrepend(tail(c), acc) : cons(c, acc)));
  }
}

/** Generic-checker newtype rules for one builtin or user call: nominal equality and `<n>-p` admissibility. */
export function xaNtGchkCall(hn: unknown, argc: unknown, arg_vals: unknown, state: unknown, dyn: unknown): unknown {
  const st = al_vec_ref(state, 3n);
  if (((st === null) || (xaSbHasP(" ?nt", st) === null))) {
    return true;
  } else if ((al_equal(argc, 2n) && al_truthy(xaNtEqOpP(hn)))) {
    return xaNtChkEqCall(hn, xaNtGeqCode(head(arg_vals), dyn, st), xaNtGeqCode(nth(1n, arg_vals), dyn, st));
  } else if ((al_equal(argc, 2n) && (al_equal(hn, "apply") || al_equal(hn, "spawn")))) {
    return xaNtGchkApply(head(arg_vals), nth(1n, arg_vals), state, dyn);
  } else if (((argc > 0n) && al_truthy(xaNtCollOpP(hn)) && (xaSbHasP((" ?gfn:" + hn), st) === null))) {
    return xaNtChkCollCall(hn, xaNtGcode(head(arg_vals), dyn, st), st);
  } else if ((al_equal(argc, 1n) && (!(xaNtPredName(hn, st) === null)))) {
    const c = xaNtGcode(head(arg_vals), dyn, st);
    return xaNtChkPredCall(xaNtPredName(hn, st), ((pairp(c) && al_truthy(member(0n, tail(c)))) ? 0n : c), st);
  } else {
    return true;
  }
}

/**
 * Message 18 for `(apply f xs)` and `(spawn f xs)`: an argument list element of unknown type cannot feed a refined
 * newtype parameter of `f`. A heterogeneous list type records its distinct element types, not their positions, so
 * each of them is checked against every parameter; one with no recorded elements holds unknown ones.
 */
export function xaNtGchkApply(ft: unknown, lt: unknown, state: unknown, dyn: unknown): unknown {
  const df = xaGtypDeref(ft, head(dyn));
  const dl = xaGtypDeref(lt, head(dyn));
  const els = ((pairp(dl) && al_equal(head(dl), "g") && pairp(tail(tail(dl))) && pairp(nth(2n, dl))) ? [head(nth(2n, dl))] : ((pairp(dl) && al_equal(head(dl), "h") && pairp(xaNthSafe(2n, dl))) ? nth(2n, dl) : [null]));
  if ((pairp(df) && al_equal(head(df), "fn") && pairp(tail(df)))) {
    return xaNtGchkRefinedEls(els, nth(1n, df), state, dyn);
  } else {
    return true;
  }
}

/** `xa-nt-gchk-refined-all` of every possible element type of `els` against the parameter types `exps`. */
export function xaNtGchkRefinedEls(els: unknown, exps: unknown, state: unknown, dyn: unknown): unknown {
  if ((pairp(els) === null)) {
    return true;
  } else {
    const _r = xaNtGchkRefinedAll(head(els), exps, state, dyn);
    return xaNtGchkRefinedEls(tail(els), exps, state, dyn);
  }
}

/** `xa-nt-gchk-refined` of one actual term against every expected term of a list. */
export function xaNtGchkRefinedAll(ta: unknown, exps: unknown, state: unknown, dyn: unknown): unknown {
  if ((pairp(exps) === null)) {
    return true;
  } else {
    const _r = xaNtGchkRefined(ta, head(exps), state, dyn);
    return xaNtGchkRefinedAll(ta, tail(exps), state, dyn);
  }
}

/**
 * Equality view of a generic term: an applied newtype with ground arguments keeps them (`(id user)` and
 * `(id order)` are different identities), everything else is `xa-nt-gcode`.
 */
export function xaNtGeqCode(t0: unknown, dyn: unknown, st: unknown): unknown {
  const d = xaGtypDeref(t0, head(dyn));
  if ((pairp(d) &&
    al_equal(head(d), "g") &&
    stringp(nth(1n, d)) &&
    pairp(tail(tail(d))) &&
    pairp(nth(2n, d)) &&
    (!(xaNtRep(nth(1n, d), st) === null)))) {
    const f = xaGtypFmtEval(d, head(dyn), null);
    const c = xaNtCode(nth(1n, d), st);
    if (((stringFind(f, "?", 0n) >= 0n) || (stringFind(f, "any", 0n) >= 0n))) {
      return c;
    } else {
      return ("nt:" + (xaNtStripStructPfx(f, "") + al_sub(c, (al_len(c) - 2n), al_len(c))));
    }
  } else {
    return xaNtGcode(t0, dyn, st);
  }
}

/** Display text with every `struct:` prefix removed. */
export function xaNtStripStructPfx(s: unknown, acc: unknown): unknown {
  const i = stringFind(s, "struct:", 0n);
  if ((i < 0n)) {
    return (acc + s);
  } else {
    return xaNtStripStructPfx(al_sub(s, (i + 7n), al_len(s)), (acc + al_sub(s, 0n, i)));
  }
}

/**
 * Generic term of a cast's quoted raw type, in the scope of the enclosing generated helper: its own header
 * parameters read as their rigid skolems even where a declared nullary type shares one's name.
 */
export function xaNtGcastTerm(args: unknown, state: unknown): unknown {
  const st0 = al_vec_ref(state, 3n);
  const tps = xaNtFnPlainTps(al_vec_ref(state, 0n), st0);
  return xaGtypRawEval(xaNtCastType(args), ((tps === null) ? null : xaGtypSkolemTmap(tps, null)), st0, null);
}

/** True for the internal unique wrapper `(__xa_ntu RawNominal BaseBang)`. */
export function xaNtNtuP(t0: unknown): unknown {
  return (
    pairp(t0) &&
    (
      symbolp(head(t0)) &&
      (
        al_bool((!(head(t0) === null))) &&
        (al_equal(al_str(head(t0)), "__xa_ntu") && (pairp(tail(t0)) && pairp(tail(tail(t0)))))
      )
    )
  );
}

/** True for the internal borrow wrapper `(__xa_ntb RawNominal BaseAmp)`. */
export function xaNtNtbP(t0: unknown): unknown {
  return (
    pairp(t0) &&
    (
      symbolp(head(t0)) &&
      (
        al_bool((!(head(t0) === null))) &&
        (al_equal(al_str(head(t0)), "__xa_ntb") && (pairp(tail(t0)) && pairp(tail(tail(t0)))))
      )
    )
  );
}

/** The `&` spelling of an FBIP `!` base (`(!vec i64)` -> `(&vec i64)`, `!strbuf` -> `&strbuf`). */
export function xaNtAmpOf(b: unknown): unknown {
  const h = (pairp(b) ? head(b) : b);
  const a = stringToSymbol(("&" + al_sub(al_str(h), 1n, al_len(al_str(h)))));
  if (pairp(b)) {
    return cons(a, tail(b));
  } else {
    return a;
  }
}

/**
 * Rewrites one newtype reference `raw` (symbol or application of newtype `n`) under prefix `pfx`
 * (`""`, `"!"` or `"&"`), raising messages 14 and 15 for a newtype whose base has no unique form.
 */
export function xaNtRwRef(n: unknown, raw: unknown, pfx: unknown, stbl: unknown): unknown {
  const rep = xaNtRep(n, stbl);
  const aff = (pairp(rep) ? nth(2n, rep) : null);
  if ((al_equal(pfx, "!") && (aff === null))) {
    throw new Error(("Type error: !" + (n + (" is not a unique type: newtype " + (n + (" erases to " + (formatSexp(head(rep)) + ", which has no unique form")))))));
  } else if (al_equal(pfx, "&")) {
    const amp = (pairp(rep) ? xaNtAmpBase(head(rep)) : null);
    if ((amp === null)) {
      throw new Error(("Type error: &" + (n + (" is not a borrow type: newtype " + (n + (" erases to " + (formatSexp(head(rep)) + ", which has no borrowed form")))))));
    } else {
      return [sym("__xa_ntb"), raw, amp];
    }
  } else if ((aff === null)) {
    return raw;
  } else {
    return [sym("__xa_ntu"), raw, head(rep)];
  }
}

/**
 * The `!` spelling of a plain container base (`f64-vec` -> `!f64-vec`, `(vec str)` -> `(!vec str)`), or nil for a
 * base that is not a symbol or a proper application headed by one.
 */
export function xaNtBangOf(b: unknown): unknown {
  if ((symbolp(b) && (!(b === null)))) {
    return stringToSymbol(("!" + al_str(b)));
  } else if ((pairp(b) && al_truthy(xaAsmProperListP(b)) && symbolp(head(b)) && (!(head(b) === null)))) {
    return cons(stringToSymbol(("!" + al_str(head(b)))), tail(b));
  } else {
    return null;
  }
}

/**
 * The `&` base of a borrowable erased base: the `&` spelling of an affine `!B`, or of a plain `B` whose `!B` is a
 * well-formed unique type (`vec`, `map`, `record`, `strbuf`, a packed vector); nil for a scalar or other base.
 */
export function xaNtAmpBase(raw: unknown): unknown {
  if (al_truthy(xaNtAffineRawP(raw))) {
    return xaNtAmpOf(raw);
  } else {
    const bang = xaNtBangOf(raw);
    if (((!(bang === null)) && al_truthy(xaBorValidBangP(bang)))) {
      return xaNtAmpOf(bang);
    } else {
      return null;
    }
  }
}

/** Newtype name and prefix of a type head symbol (`Buf`, `!Buf`, `&Buf`), as `(n . pfx)`, or nil. */
export function xaNtHeadRef(h: unknown, stbl: unknown): unknown {
  if ((symbolp(h) && (!(h === null)))) {
    const s = stringDowncase(al_str(h));
    const c0 = ((al_len(s) > 1n) ? al_at(s, 0n) : 0n);
    const pfx = (al_equal(c0, 33n) ? "!" : (al_equal(c0, 38n) ? "&" : ""));
    const n = (al_equal(pfx, "") ? s : al_sub(s, 1n, al_len(s)));
    if ((xaNtRep(n, stbl) === null)) {
      return null;
    } else {
      return cons(n, pfx);
    }
  } else {
    return null;
  }
}

/**
 * Rewrites one raw type: affine and prefixed newtype references become internal wrappers; other applications
 * are rewritten argument by argument.
 */
export function xaNtRwType(t0: unknown, stbl: unknown): unknown {
  if (al_truthy(xaNtMarkerP(t0))) {
    return t0;
  } else if ((al_truthy(xaNtNtuP(t0)) || al_truthy(xaNtNtbP(t0)))) {
    return t0;
  } else if (symbolp(t0)) {
    const r = xaNtHeadRef(t0, stbl);
    if ((r === null)) {
      return t0;
    } else {
      return xaNtRwRef(head(r), (al_equal(tail(r), "") ? t0 : stringToSymbol(head(r))), tail(r), stbl);
    }
  } else if ((pairp(t0) && al_truthy(xaAsmProperListP(t0)))) {
    const r = xaNtHeadRef(head(t0), stbl);
    if ((r === null)) {
      return xaNtRwTypes(t0, stbl, null);
    } else {
      return xaNtRwRef(head(r), (al_equal(tail(r), "") ? t0 : cons(stringToSymbol(head(r)), tail(t0))), tail(r), stbl);
    }
  } else {
    return t0;
  }
}

/** Type-rewrites each element of a type application. */
export function xaNtRwTypes(ts: unknown, stbl: unknown, acc: unknown): unknown {
  if ((ts === null)) {
    return reverse(acc);
  } else {
    return xaNtRwTypes(tail(ts), stbl, cons(xaNtRwType(head(ts), stbl), acc));
  }
}

/** Rewrites the type slot of each `(name T ...)` parameter or field spec of a list. */
export function xaNtRwParams(ps: unknown, stbl: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else if ((pairp(ps) === null)) {
    return xaRevPrepend(acc, ps);
  } else if ((pairp(head(ps)) && symbolp(head(head(ps))) && pairp(tail(head(ps))))) {
    const p = head(ps);
    return xaNtRwParams(tail(ps), stbl, cons(cons(head(p), cons(xaNtRwType(nth(1n, p), stbl), tail(tail(p)))), acc));
  } else {
    return xaNtRwParams(tail(ps), stbl, cons(head(ps), acc));
  }
}

/** Rewrites a definition tail `[-> T] body...`: the return type, then the body expressions. */
export function xaNtRwTail(rest: unknown, stbl: unknown): unknown {
  if ((pairp(rest) && symbolp(head(rest)) && al_equal(al_str(head(rest)), "->") && pairp(tail(rest)))) {
    return cons(head(rest), cons(xaNtRwType(nth(1n, rest), stbl), xaNtRwList(tail(tail(rest)), stbl, null)));
  } else {
    return xaNtRwList(rest, stbl, null);
  }
}

/**
 * Rewrites the typed bindings `((x T) e)` (and the legacy `(x T e)` spelling) of a `let` / `let*` and the
 * initializers of all bindings, so an affine `((b Buf) e)` binder becomes `(__xa_ntu ...)` and is tracked as unique.
 */
export function xaNtRwBinds(bs: unknown, stbl: unknown, acc: unknown): unknown {
  if ((bs === null)) {
    return reverse(acc);
  } else if ((pairp(bs) === null)) {
    return xaRevPrepend(acc, bs);
  } else if (al_truthy(xaNtTypedBindP(head(bs)))) {
    const b = head(bs);
    const lhs = head(b);
    return xaNtRwBinds(tail(bs), stbl, cons(
      cons(
        cons(head(lhs), cons(xaNtRwType(nth(1n, lhs), stbl), xaNtRwList(tail(tail(lhs)), stbl, null))),
        xaNtRwList(tail(b), stbl, null)
      ),
      acc
    ));
  } else if ((pairp(head(bs)) && al_truthy(xaAsmProperListP(head(bs))) && al_equal(xaListLen(head(bs)), 3n))) {
    const b = head(bs);
    return xaNtRwBinds(tail(bs), stbl, cons([head(b), xaNtRwType(nth(1n, b), stbl), xaNtRwExpr(nth(2n, b), stbl)], acc));
  } else if (pairp(head(bs))) {
    return xaNtRwBinds(tail(bs), stbl, cons(xaNtRwList(head(bs), stbl, null), acc));
  } else {
    return xaNtRwBinds(tail(bs), stbl, cons(head(bs), acc));
  }
}

/** True for a typed `let` / `let*` / `par-let` binding `((name T ...) e)`: a proper 2-element list whose binder is `(symbol T ...)`. */
export function xaNtTypedBindP(b: unknown): unknown {
  return (
    pairp(b)
      ? (
        al_truthy(xaAsmProperListP(b))
          ? (
            al_equal(xaListLen(b), 2n)
              ? (
                pairp(head(b))
                  ? (
                    al_truthy(xaAsmProperListP(head(b)))
                      ? (
                        al_bool((xaListLen(head(b)) >= 2n)) &&
                        (symbolp(head(head(b))) && al_bool((!(head(head(b)) === null))))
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

/** Rewrites one form: definitions, lambdas, typed bindings (`let`/`let*`/`par-let`/`bind`/`mv-let`) and struct/ADT fields get their type slots rewritten. */
export function xaNtRwExpr(e: unknown, stbl: unknown): unknown {
  const hn = xaNtHeadName(e);
  if ((pairp(e) === null)) {
    return e;
  } else if (al_truthy(xaStrIn(hn, "quote", "quasiquote"))) {
    return e;
  } else if ((al_truthy(xaStrIn(hn, "def", "def-", "defun", "defun-local")) &&
    pairp(tail(e)) &&
    pairp(tail(tail(e))))) {
    return cons(
      head(e),
      cons(nth(1n, e), cons(xaNtRwParams(nth(2n, e), stbl, null), xaNtRwTail(tail(tail(tail(e))), stbl)))
    );
  } else if ((al_equal(hn, "lambda") && pairp(tail(e)) && al_truthy(xaAsmProperListP(nth(1n, e))))) {
    return cons(head(e), cons(xaNtRwParams(nth(1n, e), stbl, null), xaNtRwTail(tail(tail(e)), stbl)));
  } else if ((al_truthy(xaStrIn(hn, "let", "let*", "par-let")) && pairp(tail(e)))) {
    return cons(head(e), cons(xaNtRwBinds(nth(1n, e), stbl, null), xaNtRwList(tail(tail(e)), stbl, null)));
  } else if ((al_truthy(xaStrIn(hn, "bind", "mv-let")) && pairp(tail(e)))) {
    return cons(head(e), cons(xaNtRwParams(nth(1n, e), stbl, null), xaNtRwList(tail(tail(e)), stbl, null)));
  } else if ((al_truthy(xaStrIn(hn, "struct", "defstruct")) && pairp(tail(e)) && (xaNtCarrierP(e) === null))) {
    return cons(head(e), cons(nth(1n, e), xaNtRwParams(tail(tail(e)), stbl, null)));
  } else if ((al_truthy(xaStrIn(hn, "data", "defdata")) && pairp(tail(e)) && al_truthy(xaAsmProperListP(e)))) {
    return cons(head(e), cons(nth(1n, e), xaNtRwVariants(tail(tail(e)), stbl, null)));
  } else {
    return xaNtRwList(e, stbl, null);
  }
}

/** Rewrites the field types of ADT variants `(V f (g T) ...)` (bare or typed field specs, like struct fields). */
export function xaNtRwVariants(vs: unknown, stbl: unknown, acc: unknown): unknown {
  if ((vs === null)) {
    return reverse(acc);
  } else if ((pairp(head(vs)) && al_truthy(xaAsmProperListP(head(vs))))) {
    return xaNtRwVariants(tail(vs), stbl, cons(cons(head(head(vs)), xaNtRwVfields(tail(head(vs)), stbl, null)), acc));
  } else {
    return xaNtRwVariants(tail(vs), stbl, cons(head(vs), acc));
  }
}

/** Variant field entries: typed `(f T)` entries like struct fields, and positional `!N` / `&N` type symbols. */
export function xaNtRwVfields(fs: unknown, stbl: unknown, acc: unknown): unknown {
  if ((pairp(fs) === null)) {
    return xaRevPrepend(acc, fs);
  } else if ((symbolp(head(fs)) &&
    (!(head(fs) === null)) &&
    (al_len(al_str(head(fs))) > 1n) &&
    (al_equal(al_at(al_str(head(fs)), 0n), 33n) || al_equal(al_at(al_str(head(fs)), 0n), 38n)))) {
    return xaNtRwVfields(tail(fs), stbl, cons(xaNtRwType(head(fs), stbl), acc));
  } else {
    return xaNtRwVfields(tail(fs), stbl, cons(head(xaNtRwParams([head(fs)], stbl, null)), acc));
  }
}

/** Rewrites each form of a list, keeping an improper tail. */
export function xaNtRwList(xs: unknown, stbl: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((pairp(xs) === null)) {
    return xaRevPrepend(acc, xs);
  } else {
    return xaNtRwList(tail(xs), stbl, cons(xaNtRwExpr(head(xs), stbl), acc));
  }
}

/**
 * Rewrites top-level forms for newtype `!N`/`&N`/affine-`N` wrappers, auto-promoting bare 0-arity type
 * fields on top-level non-carrier `struct`/`defstruct` and `data` declarations before rewriting their types.
 */
export function xaNtRwTopList(forms: unknown, stbl: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return reverse(acc);
  } else if ((pairp(forms) === null)) {
    return xaRevPrepend(acc, forms);
  } else {
    const e = head(forms);
    const hn = xaNtHeadName(e);
    const ne = ((al_truthy(xaStrIn(hn, "struct", "defstruct")) &&
      pairp(tail(e)) &&
      al_truthy(xaAsmProperListP(e)) &&
      (xaNtCarrierP(e) === null)) ? (() => {
      const tpset = xaStrListToAvl(nth(2n, xaParseTypeHdr(nth(1n, e), "Struct error")), null);
      const fs = xaMacRewriteFieldsTypePromote(xaMacStructFieldsInWith(e, stbl, tpset), stbl, tpset, null);
      return cons(head(e), cons(nth(1n, e), xaNtRwParams(fs, stbl, null)));
    })() : ((al_truthy(xaStrIn(hn, "data", "defdata")) && pairp(tail(e)) && al_truthy(xaAsmProperListP(e))) ? (() => {
      const tpset = xaStrListToAvl(nth(2n, xaParseTypeHdr(nth(1n, e), "Data error")), null);
      return cons(head(e), cons(nth(1n, e), xaNtRwTopVariants(tail(tail(e)), stbl, tpset, null)));
    })() : xaNtRwExpr(e, stbl)));
    return xaNtRwTopList(tail(forms), stbl, cons(ne, acc));
  }
}

/** Rewrites top-level ADT variants, auto-promoting bare 0-arity type fields before newtype type rewriting. */
export function xaNtRwTopVariants(vs: unknown, stbl: unknown, tpset: unknown, acc: unknown): unknown {
  if ((vs === null)) {
    return reverse(acc);
  } else if ((pairp(vs) === null)) {
    return xaRevPrepend(acc, vs);
  } else if ((pairp(head(vs)) && al_truthy(xaAsmProperListP(head(vs))))) {
    const fs = xaMacRewriteFieldsTypePromote(tail(head(vs)), stbl, tpset, null);
    return xaNtRwTopVariants(tail(vs), stbl, tpset, cons(cons(head(head(vs)), xaNtRwVfields(fs, stbl, null)), acc));
  } else {
    return xaNtRwTopVariants(tail(vs), stbl, tpset, cons(head(vs), acc));
  }
}

/** Rewrites `!N`, `&N` and bare affine `N` in every type slot after newtype collection (fast no-op without newtypes). */
export function xaNtRwForms(forms: unknown, stbl: unknown): unknown {
  if ((xaSbHasP(" ?nt", stbl) === null)) {
    return forms;
  } else {
    return xaNtRwTopList(forms, stbl, null);
  }
}

/**
 * Newtype name when `hn` is the field accessor of a borrowable newtype (an affine base, or a plain base with a
 * borrowed form) in stypes `st`, else nil.
 */
export function xaNtAffineAccName(hn: unknown, ns: unknown, st: unknown): unknown {
  if ((ns === null)) {
    return null;
  } else if (al_truthy((() => {
    const n = head(ns);
    const m = xaSbGetVal((" ?ntmeta:" + n), st);
    const rep = xaNtRep(n, st);
    return (
      pairp(rep)
        ? (
          pairp(m)
            ? (
              al_equal(hn, (n + ("-" + nth(4n, m))))
                ? al_or(nth(2n, rep), () => al_bool((!(xaNtAmpBase(head(rep)) === null))))
                : null
            )
            : null
        )
        : null
    );
  })())) {
    return head(ns);
  } else {
    return xaNtAffineAccName(hn, tail(ns), st);
  }
}

/**
 * True when `a` is one borrowable newtype field accessor call `(<n>-<field> x)` with exactly one operand and
 * its head is not lexically shadowed in `vars`.
 */
export function xaNtProjStepP(a: unknown, st: unknown, vars: unknown): unknown {
  return (
    pairp(a)
      ? (
        symbolp(head(a))
          ? (
            (!(head(a) === null))
              ? (
                pairp(tail(a))
                  ? (
                    (tail(tail(a)) === null)
                      ? (() => {
                        const s = al_str(head(a));
                        const low = stringDowncase(s);
                        return (
                          al_bool((xaSbHasP(s, vars) === null)) &&
                          (
                            al_bool((xaSbHasP(low, vars) === null)) &&
                            al_bool((!(xaNtAffineAccName(low, xaSbGetVal(" ?nt_names", st), st) === null)))
                          )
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

/**
 * Variable projected by a chain of unshadowed borrowable newtype field accessors (`(names-val (hi-val h))` -> `h`),
 * or nil.
 */
export function xaNtProjRoot(a: unknown, st: unknown, vars: unknown): unknown {
  if ((xaNtProjStepP(a, st, vars) === null)) {
    return null;
  } else if ((symbolp(nth(1n, a)) && (!(nth(1n, a) === null)))) {
    return nth(1n, a);
  } else {
    return xaNtProjRoot(nth(1n, a), st, vars);
  }
}

/**
 * True when `a` is a chain of unshadowed borrowable newtype field accessors over one variable: in a borrow position
 * (a read-only builtin operand) it projects that variable in borrow mode instead of consuming it.
 */
export function xaNtProjCallP(a: unknown, st: unknown, vars: unknown): unknown {
  return al_bool((!(xaNtProjRoot(a, st, vars) === null)));
}

/** Read-only builtin operands with unshadowed borrow-projecting accessor calls replaced by the variable they project. */
export function xaNtUnprojArgs(args: unknown, st: unknown, vars: unknown, acc: unknown): unknown {
  if (((st === null) || (xaSbHasP(" ?nt", st) === null))) {
    return args;
  } else if ((pairp(args) === null)) {
    return xaRevPrepend(acc, args);
  } else if (al_truthy(xaNtProjCallP(head(args), st, vars))) {
    return xaNtUnprojArgs(tail(args), st, vars, cons(xaNtProjRoot(head(args), st, vars), acc));
  } else {
    return xaNtUnprojArgs(tail(args), st, vars, cons(head(args), acc));
  }
}

/**
 * Module qualification of a `!`- or `&`-prefixed type symbol: the name after the prefix is qualified like any type
 * name (`!buf` -> `!bufs/buf` for an imported newtype), while builtin `!vec` / `&vec` forms are kept.
 */
export function xaNtModRwPrefixed(texpr: unknown, tpset: unknown, env: unknown): unknown {
  const s = al_str(texpr);
  const rest = al_sub(s, 1n, al_len(s));
  const q = (
    (al_truthy(xaTypeFbipBaseP(stringDowncase(rest))) || al_equal(stringDowncase(rest), "record"))
      ? null
      : xaModRwSym(stringToSymbol(rest), tpset, true, env)
  );
  if (((q === null) || al_equal(al_str(q), rest))) {
    return texpr;
  } else {
    return stringToSymbol((al_sub(s, 0n, 1n) + al_str(q)));
  }
}

