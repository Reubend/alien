// [Alien pure view (ts) | 223 fns, 0 structs | 20 effectful]
// effects: xa-jit-call=2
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
function al_div(a: any, b: any): any { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Check whether an S-expression form is a `(defmacro ...)` definition. */
export function xaUmacFormIsDefmacroP(f: unknown): unknown {
  return (pairp(f) && (symbolp(head(f)) && al_equal(stringDowncase(al_str(head(f))), "defmacro")));
}

/** Iteratively scan top-level forms and nested `(module ...)` blocks to detect any `defmacro` definition. */
export function xaUmacHasDefmacroLoop(stk: unknown): unknown {
  if ((pairp(stk) === null)) {
    return null;
  } else {
    const f = head(stk);
    const rem = tail(stk);
    if (al_truthy(xaUmacFormIsDefmacroP(f))) {
      return true;
    } else if ((pairp(f) &&
      symbolp(head(f)) &&
      al_equal(stringDowncase(al_str(head(f))), "module") &&
      pairp(tail(f)) &&
      pairp(tail(tail(f))))) {
      return xaUmacHasDefmacroLoop(xaModPushAny(tail(tail(f)), rem));
    } else {
      return xaUmacHasDefmacroLoop(rem);
    }
  }
}

/**
 * Zero-alloc single-pass macro-free pre-scan combining `defmacro` detection, `(progn ...)` declaration rejection, and
 * forbidden `__xam_*` definition checks while preserving exact error precedence (returns `t` if any `defmacro` exists).
 */
// local
function xaUmacScanMfLoop(stk: unknown, pgErr: unknown, xamErr: unknown): unknown {
  if ((pairp(stk) === null)) {
    if ((!(pgErr === null))) {
      throw new Error(pgErr);
    } else if ((!(xamErr === null))) {
      throw new Error(xamErr);
    } else {
      return null;
    }
  } else {
    const it = head(stk);
    const inPg = head(it);
    const f = tail(it);
    const rem = tail(stk);
    if ((pairp(f) && symbolp(head(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if (al_equal(hn, "defmacro")) {
        if (al_truthy(inPg)) {
          if (pairp(tail(f))) {
            const pe = (
              (pgErr === null)
                ? ("defmacro must be a top-level form, not inside (progn ...): " + formatSexp(nth(1n, f)))
                : pgErr
            );
            return xaUmacScanMfLoop(rem, pe, xamErr);
          } else {
            return xaUmacScanMfLoop(rem, pgErr, xamErr);
          }
        } else {
          return true;
        }
      } else if ((al_truthy(inPg) && pairp(tail(f)) && (al_equal(hn, "trait") || al_equal(hn, "impl")))) {
        const pe = (
          (pgErr === null)
            ? ("Trait error: " + (hn + " must be a top-level form, not inside (progn ...)"))
            : pgErr
        );
        return xaUmacScanMfLoop(rem, pe, xamErr);
      } else if ((pairp(tail(f)) &&
        (al_equal(hn, "def") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun-local")))) {
        const fn = xaDefHdrName(nth(1n, f));
        const xe = (
          ((xamErr === null) && (!(fn === null)) && al_truthy(xaUmacXamPfxP(al_str(fn))))
            ? ("Forbidden internal macro symbol in user code: " + al_str(fn))
            : xamErr
        );
        return xaUmacScanMfLoop(rem, pgErr, xe);
      } else if ((al_equal(hn, "module") && pairp(tail(f)) && pairp(tail(tail(f))))) {
        return xaUmacScanMfLoop(xaUmacTagForms(tail(tail(f)), inPg, rem), pgErr, xamErr);
      } else if ((al_equal(hn, "progn") && pairp(tail(f)))) {
        return xaUmacScanMfLoop(xaUmacTagForms(tail(f), true, rem), pgErr, xamErr);
      } else {
        return xaUmacScanMfLoop(rem, pgErr, xamErr);
      }
    } else {
      return xaUmacScanMfLoop(rem, pgErr, xamErr);
    }
  }
}

/** Top-level zero-alloc spine walk avoiding `(nil . f)` tag consing on plain macro-free programs. */
// local
function xaUmacScanMfTop(forms: unknown, pgErr: unknown, xamErr: unknown): unknown {
  if ((pairp(forms) === null)) {
    if ((!(pgErr === null))) {
      throw new Error(pgErr);
    } else if ((!(xamErr === null))) {
      throw new Error(xamErr);
    } else {
      return null;
    }
  } else {
    const f = head(forms);
    const rem = tail(forms);
    if ((pairp(f) && symbolp(head(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if (al_equal(hn, "defmacro")) {
        return true;
      } else if ((pairp(tail(f)) &&
        (al_equal(hn, "def") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun-local")))) {
        const fn = xaDefHdrName(nth(1n, f));
        const xe = (
          ((xamErr === null) && (!(fn === null)) && al_truthy(xaUmacXamPfxP(al_str(fn))))
            ? ("Forbidden internal macro symbol in user code: " + al_str(fn))
            : xamErr
        );
        return xaUmacScanMfTop(rem, pgErr, xe);
      } else if ((al_equal(hn, "module") && pairp(tail(f)) && pairp(tail(tail(f))))) {
        return xaUmacScanMfLoop(xaUmacTagForms(tail(tail(f)), null, xaUmacTagForms(rem, null, null)), pgErr, xamErr);
      } else if ((al_equal(hn, "progn") && pairp(tail(f)))) {
        return xaUmacScanMfLoop(xaUmacTagForms(tail(f), true, xaUmacTagForms(rem, null, null)), pgErr, xamErr);
      } else {
        return xaUmacScanMfTop(rem, pgErr, xamErr);
      }
    } else {
      return xaUmacScanMfTop(rem, pgErr, xamErr);
    }
  }
}

/** Fast check determining whether a program contains any user `defmacro` requiring native sandbox expansion. */
export function xaUmacHasDefmacroP(forms: unknown): unknown {
  return xaUmacHasDefmacroLoop(forms);
}

/** Push all elements of a vector literal onto a symbol-scanning worklist. */
export function xaUmacPushVec(v: unknown, i: unknown, n: unknown, stk: unknown): unknown {
  if ((i >= n)) {
    return stk;
  } else {
    return xaUmacPushVec(v, (i + 1n), n, cons(al_at(v, i), stk));
  }
}

/** Check whether a symbol name begins with the expander's reserved `__xam_` prefix. */
export function xaUmacXamPfxP(s: unknown): unknown {
  return (
    al_bool((al_len(s) >= 6n)) &&
    (
      al_bool((al_at(s, 0n) === 95n)) &&
      (al_bool((al_at(s, 1n) === 95n)) && al_equal(al_sub(stringDowncase(s), 0n, 6n), "__xam_"))
    )
  );
}

/** Verify the digit-and-underscore suffix of a compiler-generated `__xam_p<digits>_<name>` hygienic macro parameter. */
export function xaUmacXamPreDigitsP(low: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const c = al_at(low, i);
    if (al_equal(c, 95n)) {
      return (al_bool((i > 7n)) && al_bool(((i + 1n) < n)));
    } else if (((c >= 48n) && (c <= 57n))) {
      return xaUmacXamPreDigitsP(low, (i + 1n), n);
    } else {
      return null;
    }
  }
}

/** Recognize a valid compiler-synthesized `__xam_p<N>_<name>` pre-pass hygienic symbol. */
export function xaUmacXamPreP(s: unknown): unknown {
  const low = stringDowncase(s);
  const n = al_len(low);
  return (
    (n >= 10n)
      ? (al_equal(al_sub(low, 0n, 7n), "__xam_p") ? xaUmacXamPreDigitsP(low, 7n, n) : null)
      : null
  );
}

/** Check whether a symbol violates the reserved `__xam_` namespace (optionally allowing `__xam_p*` placeholders). */
export function xaUmacXamBadP(s: unknown, allowPre: unknown): unknown {
  return (
    al_truthy(xaUmacXamPfxP(s))
      ? (al_bool((allowPre === null)) || al_bool((xaUmacXamPreP(s) === null)))
      : null
  );
}

/** Walk user code (lists and vectors) rejecting any forbidden `__xam_*` symbol. */
export function xaUmacChkNoXamIn(stk: unknown, allowPre: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if (symbolp(e)) {
      if (al_truthy(xaUmacXamBadP(al_str(e), allowPre))) {
        throw new Error(("Forbidden internal macro symbol in user code: " + al_str(e)));
      } else {
        return xaUmacChkNoXamIn(rem, allowPre);
      }
    } else if (pairp(e)) {
      return xaUmacChkNoXamIn(cons(head(e), cons(tail(e), rem)), allowPre);
    } else if (vecp(e)) {
      return xaUmacChkNoXamIn(xaUmacPushVec(e, 0n, al_len(e), rem), allowPre);
    } else {
      return xaUmacChkNoXamIn(rem, allowPre);
    }
  }
}

/** Walk user code rejecting any `__xam_p*` placeholder symbol before hygienic rewriting. */
export function xaUmacChkNoXamPreOnly(stk: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if (symbolp(e)) {
      if (al_truthy(xaUmacXamPreP(al_str(e)))) {
        throw new Error(("Forbidden internal macro symbol in user code: " + al_str(e)));
      } else {
        return xaUmacChkNoXamPreOnly(rem);
      }
    } else if (pairp(e)) {
      return xaUmacChkNoXamPreOnly(cons(head(e), cons(tail(e), rem)));
    } else if (vecp(e)) {
      return xaUmacChkNoXamPreOnly(xaUmacPushVec(e, 0n, al_len(e), rem));
    } else {
      return xaUmacChkNoXamPreOnly(rem);
    }
  }
}

/** Recognize a capability annotation symbol starting with `!` (such as `!fs` or `!net`). */
export function xaUmacCapAtomP(x: unknown): unknown {
  return (symbolp(x) && (al_bool((al_len(al_str(x)) > 1n)) && al_equal(al_at(al_str(x), 0n), 33n)));
}

/** Recognize a single `!cap` symbol or parenthesized `(!cap ...)` capability list on a function header. */
export function xaUmacCapSpecP(x: unknown): unknown {
  return al_or(xaUmacCapAtomP(x), () => (pairp(x) ? xaUmacCapAtomP(head(x)) : null));
}

/** Predicate identifying core special forms, keywords, and internal prefixes that a user `defmacro` is forbidden to redefine. */
export function xaUmacReservedP(hn: unknown): unknown {
  return (
    al_equal(hn, "nil") ||
    (
      al_equal(hn, "t") ||
      (
        al_equal(hn, "quote") ||
        (
          al_equal(hn, "quasiquote") ||
          (
            al_equal(hn, "dyn") ||
            (
              al_equal(hn, "pack-dyn") ||
              (
                al_equal(hn, "unquote") ||
                (
                  al_equal(hn, "unquote-splicing") ||
                  (
                    al_equal(hn, "if") ||
                    (
                      al_equal(hn, "cond") ||
                      (
                        al_equal(hn, "case") ||
                        (
                          al_equal(hn, "match") ||
                          (
                            al_equal(hn, "recv-match") ||
                            (
                              al_equal(hn, "let") ||
                              (
                                al_equal(hn, "let*") ||
                                (
                                  al_equal(hn, "par-let") ||
                                  (
                                    al_equal(hn, "mv-let") ||
                                    (
                                      al_equal(hn, "bind") ||
                                      (
                                        al_equal(hn, "lambda") ||
                                        (
                                          al_equal(hn, "progn") ||
                                          (
                                            al_equal(hn, "and") ||
                                            (
                                              al_equal(hn, "or") ||
                                              (
                                                al_equal(hn, "def") ||
                                                (
                                                  al_equal(hn, "defun") ||
                                                  (
                                                    al_equal(hn, "def-") ||
                                                    (
                                                      al_equal(hn, "defun-local") ||
                                                      (
                                                        al_equal(hn, "defmacro") ||
                                                        (
                                                          al_equal(hn, "struct") ||
                                                          (
                                                            al_equal(hn, "defstruct") ||
                                                            (
                                                              al_equal(hn, "data") ||
                                                              (
                                                                al_equal(hn, "type") ||
                                                                (
                                                                  al_equal(hn, "trait") ||
                                                                  (
                                                                    al_equal(hn, "impl") ||
                                                                    (
                                                                      al_equal(hn, "module") ||
                                                                      (
                                                                        al_equal(hn, "import") ||
                                                                        (
                                                                          al_equal(hn, "export") ||
                                                                          (
                                                                            al_equal(hn, "law") ||
                                                                            (
                                                                              al_equal(hn, "bidi-law") ||
                                                                              (
                                                                                al_equal(hn, "verify-theorem") ||
                                                                                (
                                                                                  al_equal(hn, "requires") ||
                                                                                  (
                                                                                    al_equal(hn, "ensures") ||
                                                                                    (
                                                                                      al_equal(hn, "decreases") ||
                                                                                      (
                                                                                        al_equal(hn, "setq") ||
                                                                                        (
                                                                                          al_equal(hn, "defvar") ||
                                                                                          (
                                                                                            al_equal(hn, "while") ||
                                                                                            (
                                                                                              al_equal(hn, "with-arena") ||
                                                                                              (
                                                                                                al_equal(hn, "catch-return") ||
                                                                                                (
                                                                                                  al_equal(hn, "return-val") ||
                                                                                                  (
                                                                                                    al_equal(hn, "values") ||
                                                                                                    (
                                                                                                      al_equal(hn, "future") ||
                                                                                                      (
                                                                                                        al_equal(hn, "map") ||
                                                                                                        (
                                                                                                          al_equal(hn, "->>") ||
                                                                                                          (
                                                                                                            al_equal(hn, "if-some") ||
                                                                                                            (
                                                                                                              al_equal(hn, "when-some") ||
                                                                                                              (
                                                                                                                al_equal(hn, "if-match") ||
                                                                                                                (
                                                                                                                  al_equal(hn, "when-match") ||
                                                                                                                  (
                                                                                                                    al_equal(hn, "newtype") ||
                                                                                                                    (
                                                                                                                      (al_bool((al_len(hn) >= 5n)) && al_equal(al_sub(hn, 0n, 5n), "__xa_")) ||
                                                                                                                      (
                                                                                                                        (al_bool((al_len(hn) >= 6n)) && al_equal(al_sub(hn, 0n, 6n), "__xam_")) ||
                                                                                                                        (
                                                                                                                          (al_bool((al_len(hn) >= 7n)) && al_equal(al_sub(hn, 0n, 7n), "xa-std-")) ||
                                                                                                                          (al_bool((al_len(hn) >= 8n)) && al_equal(al_sub(hn, 0n, 8n), "xa-pvec-"))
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
                )
              )
            )
          )
        )
      )
    )
  );
}

/** Parse and validate a `defmacro` parameter list (fixed params plus optional dotted or `&rest` tail), rejecting duplicates/reserved names. */
export function xaUmacParseParamsLoop(ps: unknown, seen: unknown, fixed: unknown, mname: unknown): unknown {
  if ((ps === null)) {
    return cons(reverse(fixed), null);
  } else if (symbolp(ps)) {
    const pn = stringDowncase(al_str(ps));
    if ((al_equal(pn, "nil") ||
      al_equal(pn, "t") ||
      al_equal(pn, "&rest") ||
      al_truthy(xaUmacXamPfxP(pn)) ||
      al_truthy(xaChkBadBindP(pn, null)))) {
      throw new Error(("Invalid defmacro rest parameter in " + mname));
    } else if ((!(xaAvlGet(pn, seen) === null))) {
      throw new Error(("Duplicate defmacro parameter " + (pn + (" in " + mname))));
    } else {
      return cons(reverse(fixed), ps);
    }
  } else if (pairp(ps)) {
    const p = head(ps);
    const tl = tail(ps);
    if (((symbolp(p) === null) || (p === null) || al_eq(p, true))) {
      throw new Error(("Invalid defmacro parameter in " + mname));
    } else {
      const pn = stringDowncase(al_str(p));
      if (al_equal(pn, "&rest")) {
        if (((pairp(tl) === null) ||
          (!(tail(tl) === null)) ||
          (symbolp(head(tl)) === null) ||
          (head(tl) === null) ||
          al_eq(head(tl), true))) {
          throw new Error(("Malformed &rest parameter in defmacro " + mname));
        } else {
          const rn = stringDowncase(al_str(head(tl)));
          if ((al_equal(rn, "&rest") || al_truthy(xaUmacXamPfxP(rn)) || al_truthy(xaChkBadBindP(rn, null)))) {
            throw new Error(("Invalid &rest parameter name in defmacro " + mname));
          } else if ((!(xaAvlGet(rn, seen) === null))) {
            throw new Error(("Duplicate defmacro parameter " + (rn + (" in " + mname))));
          } else {
            return cons(reverse(fixed), head(tl));
          }
        }
      } else if ((al_truthy(xaUmacXamPfxP(pn)) || al_truthy(xaChkBadBindP(pn, null)))) {
        throw new Error(("Invalid defmacro parameter " + (pn + (" in " + mname))));
      } else if ((!(xaAvlGet(pn, seen) === null))) {
        throw new Error(("Duplicate defmacro parameter " + (pn + (" in " + mname))));
      } else {
        return xaUmacParseParamsLoop(tl, xaAvlPut(pn, true, seen), cons(p, fixed), mname);
      }
    }
  } else {
    throw new Error(("Malformed parameter list in defmacro " + mname));
  }
}

/** Detect an auto-gensym symbol ending with `#` (e.g., `tmp#`) inside a macro quasiquote and return its stem. */
export function xaUmacGsPrefix(s: unknown): unknown {
  if ((symbolp(s) === null)) {
    return null;
  } else {
    const st = al_str(s);
    const n = al_len(st);
    if (((n >= 2n) && al_equal(al_at(st, (n - 1n)), 35n))) {
      return al_sub(st, 0n, (n - 1n));
    } else {
      return null;
    }
  }
}

/** Element-by-element auto-gensym/unquote rewriter for `__xa_vec_lit` inside quasiquote templates. */
export function xaUmacRwGsVec(xs: unknown, depth: unknown, kstk: unknown): unknown {
  if ((pairp(xs) === null)) {
    return xaUmacRwGsCont(xs, kstk);
  } else {
    return xaUmacRwGsEval(head(xs), true, depth, cons([4n, tail(xs), depth], kstk));
  }
}

/** CPS-style rewriter lowering `foo#` auto-gensyms in quasiquotes to `,(__xam_mg __xam_mid 'foo')` and wrapping splices in `__xam_spl`. */
export function xaUmacRwGsEval(expr: unknown, qqmode: unknown, depth: unknown, kstk: unknown): unknown {
  if ((pairp(expr) === null)) {
    if ((al_truthy(qqmode) && al_equal(depth, 0n))) {
      const pfx = xaUmacGsPrefix(expr);
      if ((pfx === null)) {
        return xaUmacRwGsCont(expr, kstk);
      } else {
        return xaUmacRwGsCont([sym("unquote"), [sym("__xam_mg"), sym("__xam_mid"), pfx]], kstk);
      }
    } else {
      return xaUmacRwGsCont(expr, kstk);
    }
  } else if (al_truthy(qqmode)) {
    const hd = head(expr);
    const tl = tail(expr);
    if ((symbolp(hd) && al_equal(stringDowncase(al_str(hd)), "__xa_vec_lit"))) {
      return xaUmacRwGsVec(tl, depth, cons([1n, hd], kstk));
    } else if ((symbolp(hd) &&
      (al_equal(stringDowncase(al_str(hd)), "unquote") ||
        al_equal(stringDowncase(al_str(hd)), "unquote-splicing")) &&
      pairp(tl) &&
      (tail(tl) === null))) {
      if (al_equal(depth, 0n)) {
        return xaUmacRwGsEval(head(tl), null, 0n, cons([(al_equal(stringDowncase(al_str(hd)), "unquote-splicing") ? 3n : 2n), hd], kstk));
      } else {
        return xaUmacRwGsEval(head(tl), true, (depth - 1n), cons([2n, hd], kstk));
      }
    } else if ((symbolp(hd) &&
      al_equal(stringDowncase(al_str(hd)), "quasiquote") &&
      pairp(tl) &&
      (tail(tl) === null))) {
      return xaUmacRwGsEval(head(tl), true, (depth + 1n), cons([2n, hd], kstk));
    } else {
      return xaUmacRwGsEval(hd, true, depth, cons([0n, tl, true, depth], kstk));
    }
  } else {
    const hd = head(expr);
    const tl = tail(expr);
    if ((symbolp(hd) &&
      (al_equal(stringDowncase(al_str(hd)), "quote") ||
        al_equal(stringDowncase(al_str(hd)), "__xa_vec_lit")))) {
      return xaUmacRwGsCont(expr, kstk);
    } else if ((symbolp(hd) &&
      al_equal(stringDowncase(al_str(hd)), "quasiquote") &&
      pairp(tl) &&
      (tail(tl) === null))) {
      return xaUmacRwGsEval(head(tl), true, 0n, cons([2n, hd], kstk));
    } else {
      return xaUmacRwGsEval(hd, null, 0n, cons([0n, tl, null, 0n], kstk));
    }
  }
}

/** Continuation dispatcher for the CPS auto-gensym/unquote-splicing macro body rewriter. */
export function xaUmacRwGsCont(val: unknown, kstk: unknown): unknown {
  if ((kstk === null)) {
    return val;
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const kind = head(fr);
    if (al_equal(kind, 0n)) {
      return xaUmacRwGsEval(nth(1n, fr), nth(2n, fr), nth(3n, fr), cons([1n, val], rem));
    } else if (al_equal(kind, 1n)) {
      return xaUmacRwGsCont(cons(nth(1n, fr), val), rem);
    } else if (al_equal(kind, 3n)) {
      return xaUmacRwGsCont([nth(1n, fr), [sym("__xam_spl"), val]], rem);
    } else if (al_equal(kind, 4n)) {
      return xaUmacRwGsVec(nth(1n, fr), nth(2n, fr), cons([1n, val], rem));
    } else {
      return xaUmacRwGsCont([nth(1n, fr), val], rem);
    }
  }
}

/** Parse the numeric expansion id out of a `__mg_<id>_<pfx>` gensym symbol name (returning `-1` on mismatch). */
export function xaUmacParseMgIdLoop(s: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return -1n;
  } else {
    const c = al_at(s, i);
    if (al_equal(c, 95n)) {
      if ((i > 5n)) {
        return acc;
      } else {
        return -1n;
      }
    } else if (((c >= 48n) && (c <= 57n))) {
      return xaUmacParseMgIdLoop(s, (i + 1n), n, ((acc * 10n) + (c - 48n)));
    } else {
      return -1n;
    }
  }
}

/** Check one symbol atom for a `__mg_<id>_*` id, updating `best` (generic `>` handles bignum ids safely). */
// local
function xaUmacMaxMgSym(x: unknown, best: unknown): unknown {
  const raw = al_str(x);
  const n = al_len(raw);
  if (((n > 6n) && (al_at(raw, 0n) === 95n) && (al_at(raw, 1n) === 95n))) {
    const s = stringDowncase(raw);
    if (al_truthy(stringEqAt(s, 0n, "__mg_"))) {
      const v = xaUmacParseMgIdLoop(s, 5n, n, 0n);
      if ((v > best)) {
        return v;
      } else {
        return best;
      }
    } else {
      return best;
    }
  } else {
    return best;
  }
}

/** Zero-alloc cdr-spine walker finding the highest `__mg_<id>_*` gensym id without consing two stack frames per pair. */
// local
function xaUmacMaxMgSpine(x: unknown, rem: unknown, best: unknown): unknown {
  if (pairp(x)) {
    const a = head(x);
    if (pairp(a)) {
      return xaUmacMaxMgSpine(a, cons(tail(x), rem), best);
    } else if (symbolp(a)) {
      return xaUmacMaxMgSpine(tail(x), rem, xaUmacMaxMgSym(a, best));
    } else if (vecp(a)) {
      return xaUmacMaxMgSpine(tail(x), xaUmacPushVec(a, 0n, al_len(a), rem), best);
    } else {
      return xaUmacMaxMgSpine(tail(x), rem, best);
    }
  } else if (symbolp(x)) {
    return xaUmacMaxMgLoop(rem, xaUmacMaxMgSym(x, best));
  } else if (vecp(x)) {
    return xaUmacMaxMgLoop(xaUmacPushVec(x, 0n, al_len(x), rem), best);
  } else {
    return xaUmacMaxMgLoop(rem, best);
  }
}

/** Find the highest numeric `__mg_<id>_*` gensym id already present in user source so fresh gensyms never collide. */
export function xaUmacMaxMgLoop(stk: unknown, best: unknown): unknown {
  if ((stk === null)) {
    return best;
  } else {
    return xaUmacMaxMgSpine(head(stk), tail(stk), best);
  }
}

/** Collect unique `__mg_<id>_*` symbol names across an AST so cross-wave/batch hygiene checks detect derived collisions. */
export function xaUmacMgUniqLoop(stk: unknown, seen: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (symbolp(x)) {
      const raw = al_str(x);
      const n = al_len(raw);
      if (((n > 6n) && (al_at(raw, 0n) === 95n) && (al_at(raw, 1n) === 95n))) {
        const s = stringDowncase(raw);
        const v = (al_equal(al_sub(s, 0n, 5n), "__mg_") ? xaUmacParseMgIdLoop(s, 5n, n, 0n) : -1n);
        if (((v >= 0n) && (xaSbHasP(s, seen) === null))) {
          return xaUmacMgUniqLoop(rem, xaAvlPut(s, true, seen), cons(s, acc));
        } else {
          return xaUmacMgUniqLoop(rem, seen, acc);
        }
      } else {
        return xaUmacMgUniqLoop(rem, seen, acc);
      }
    } else if (pairp(x)) {
      return xaUmacMgUniqLoop(cons(head(x), cons(tail(x), rem)), seen, acc);
    } else if (vecp(x)) {
      return xaUmacMgUniqLoop(xaUmacPushVec(x, 0n, al_len(x), rem), seen, acc);
    } else {
      return xaUmacMgUniqLoop(rem, seen, acc);
    }
  }
}

/** Insert a list of string keys into an AVL set for deduplicating gensym seed lists across batches. */
export function xaUmacListToAvl(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaUmacListToAvl(tail(xs), xaAvlPut(head(xs), true, acc));
  }
}

/** Collect all literal `__mg_<id>_*` symbol names embedded inside a `defmacro` body so hygiene checks allow them. */
export function xaUmacMgIdsLoop(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (symbolp(x)) {
      const raw = al_str(x);
      const n = al_len(raw);
      if (((n > 6n) && (al_at(raw, 0n) === 95n) && (al_at(raw, 1n) === 95n))) {
        const s = stringDowncase(raw);
        const v = (al_equal(al_sub(s, 0n, 5n), "__mg_") ? xaUmacParseMgIdLoop(s, 5n, n, 0n) : -1n);
        return xaUmacMgIdsLoop(rem, ((v >= 0n) ? cons(s, acc) : acc));
      } else {
        return xaUmacMgIdsLoop(rem, acc);
      }
    } else if (pairp(x)) {
      return xaUmacMgIdsLoop(cons(head(x), cons(tail(x), rem)), acc);
    } else if (vecp(x)) {
      return xaUmacMgIdsLoop(xaUmacPushVec(x, 0n, al_len(x), rem), acc);
    } else {
      return xaUmacMgIdsLoop(rem, acc);
    }
  }
}

/**
 * Index generated `<struct>-<field>` and `<struct>-with-<field>` helper names back to their defining `struct` form (a
 * dotted field list stops the walk; `xa-mac-validate-fields` reports it after expansion).
 */
export function xaUmacAddStructOps(sname: unknown, fields: unknown, f: unknown, hmap: unknown): unknown {
  if ((!pairp(fields))) {
    return hmap;
  } else {
    const fl = head(fields);
    const fn = stringDowncase(al_str((pairp(fl) ? head(fl) : fl)));
    const __th_1 = hmap;
    const __th_2 = xaAvlPut((sname + ("-" + fn)), f, __th_1);
    const __th_3 = xaAvlPut((sname + ("-with-" + fn)), f, __th_2);
    return xaUmacAddStructOps(sname, tail(fields), f, __th_3);
  }
}

/** Index generated ADT constructor variant names back to their defining `data` form. */
export function xaUmacAddDataOps(vars: unknown, f: unknown, hmap: unknown): unknown {
  if ((vars === null)) {
    return hmap;
  } else {
    const v = head(vars);
    const vn = stringDowncase(al_str((pairp(v) ? head(v) : v)));
    const h1 = xaAvlPut(vn, f, hmap);
    return xaUmacAddDataOps(tail(vars), f, h1);
  }
}

/** Record a struct/data generated op name in `harity` as `-1` (idempotent on existing `-1`, nil on helper collision). */
// local
function xaUmacFevPutOp(harity: unknown, nm: unknown): unknown {
  if ((harity === null)) {
    return null;
  } else if (harity.has(nm)) {
    if (al_equal((harity.get(nm) ?? null), -1n)) {
      return harity;
    } else {
      return null;
    }
  } else {
    return mapPut(harity, nm, -1n);
  }
}

/** Collect lowercase symbol names of proper list `xs`, returning `(t . names)` or `nil` on non-symbol or dotted input. */
// local
function xaUmacFevSymList(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(true, reverse(acc));
  } else if ((pairp(xs) && symbolp(head(xs)) && (!(head(xs) === null)))) {
    return xaUmacFevSymList(tail(xs), cons(stringDowncase(al_str(head(xs))), acc));
  } else {
    return null;
  }
}

/** Record generated `<pfx>-<field>` (and `<pfx>-with-<field>` when `with-p`) op names from field list `fs` as `-1`. */
// local
function xaUmacFevAddFops(pfx: unknown, fs: unknown, withP: unknown, harity: unknown): unknown {
  if (((harity === null) || (fs === null))) {
    return harity;
  } else if ((!pairp(fs))) {
    return null;
  } else {
    const fl = head(fs);
    const fsym = (pairp(fl) ? head(fl) : fl);
    if (((!symbolp(fsym)) || (fsym === null))) {
      return null;
    } else {
      const fn = stringDowncase(al_str(fsym));
      const h1 = xaUmacFevPutOp(harity, (pfx + ("-" + fn)));
      return xaUmacFevAddFops(pfx, tail(fs), withP, (al_truthy(withP) ? xaUmacFevPutOp(h1, (pfx + ("-with-" + fn))) : h1));
    }
  }
}

/** Record generated `<variant>`, `<variant>-p`, and `<variant>-<field>` op names for ADT variants `vs` as `-1`. */
// local
function xaUmacFevAddDvars(vs: unknown, harity: unknown): unknown {
  if (((harity === null) || (vs === null))) {
    return harity;
  } else if ((!pairp(vs))) {
    return null;
  } else {
    const v = head(vs);
    const vsym = (pairp(v) ? head(v) : v);
    if (((!symbolp(vsym)) || (vsym === null))) {
      return null;
    } else {
      const vn = stringDowncase(al_str(vsym));
      const h1 = xaUmacFevPutOp(xaUmacFevPutOp(harity, vn), (vn + "-p"));
      return xaUmacFevAddDvars(tail(vs), (pairp(v) ? xaUmacFevAddFops(vn, tail(v), null, h1) : h1));
    }
  }
}

/**
 * Record generated op names of a `struct`/`defstruct`/`data`/`type` helper declaration into `harity` as `-1`,
 * ensuring direct host macro evaluation fails closed to the sandbox whenever a macro calls or shadows them.
 */
export function xaUmacFevAddTdecl(hhd: unknown, hf: unknown, harity: unknown): unknown {
  if (al_equal(hhd, "type")) {
    return harity;
  } else if ((!(pairp(tail(hf)) && al_truthy(xaProperListP(hf))))) {
    return null;
  } else {
    const hdr = nth(1n, hf);
    const tsym = (pairp(hdr) ? head(hdr) : hdr);
    if (((!symbolp(tsym)) || (tsym === null))) {
      return null;
    } else {
      const tn = stringDowncase(al_str(tsym));
      if (al_equal(hhd, "data")) {
        if (pairp(tail(tail(hf)))) {
          return xaUmacFevAddDvars(tail(tail(hf)), xaUmacFevPutOp(harity, (tn + "-p")));
        } else {
          return null;
        }
      } else {
        const tps = (pairp(hdr) ? xaUmacFevSymList(tail(hdr), null) : cons(true, null));
        if ((tps === null)) {
          return null;
        } else {
          const fs = xaMacStructFieldsInWith(hf, null, xaStrListToAvl(tail(tps), null));
          const mp = xaSplitModPrefix(tn);
          const mknm = (head(mp) + ("make-" + tail(mp)));
          const h1 = xaUmacFevPutOp(xaUmacFevPutOp(harity, mknm), (tn + "-p"));
          return xaUmacFevAddFops(tn, fs, true, h1);
        }
      }
    }
  }
}

/** Index pure top-level `def`/`struct`/`data` definitions into value and type maps so macro waves pull only needed helpers. */
export function xaUmacIndexHelpersIn(forms: unknown, vmap: unknown, tmap: unknown, allowPre: unknown): unknown {
  if ((forms === null)) {
    return cons(vmap, tmap);
  } else {
    const f = head(forms);
    if ((pairp(f) && al_truthy(xaProperListP(f)) && symbolp(head(f)) && pairp(tail(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if (((al_equal(hn, "def") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun-local")) &&
        (xaListLen(f) >= 4n) &&
        (!(xaDefHdrName(nth(1n, f)) === null)))) {
        const sig = xaSplitDefunSig(tail(tail(tail(f))));
        const nm = stringDowncase(al_str(xaDefHdrName(nth(1n, f))));
        if ((al_truthy(nth(2n, sig)) || al_truthy(xaUmacXamBadP(nm, allowPre)))) {
          return xaUmacIndexHelpersIn(tail(forms), vmap, tmap, allowPre);
        } else {
          return xaUmacIndexHelpersIn(tail(forms), xaAvlPut(nm, f, vmap), tmap, allowPre);
        }
      } else if ((al_equal(hn, "type") &&
        al_equal(xaListLen(f), 3n) &&
        (symbolp(nth(1n, f)) || (pairp(nth(1n, f)) && symbolp(head(nth(1n, f))))))) {
        const hinfo = xaParseTypeHdr(nth(1n, f), "Type error");
        const tn = nth(0n, hinfo);
        if (al_truthy(xaUmacXamBadP(tn, allowPre))) {
          return xaUmacIndexHelpersIn(tail(forms), vmap, tmap, allowPre);
        } else {
          return xaUmacIndexHelpersIn(tail(forms), vmap, xaAvlPut(tn, f, tmap), allowPre);
        }
      } else if (((al_equal(hn, "struct") || al_equal(hn, "defstruct")) &&
        (symbolp(nth(1n, f)) || (pairp(nth(1n, f)) && symbolp(head(nth(1n, f))))))) {
        const hinfo = xaParseTypeHdr(nth(1n, f), "Struct error");
        const sn = nth(0n, hinfo);
        if (al_truthy(xaUmacXamBadP(sn, allowPre))) {
          return xaUmacIndexHelpersIn(tail(forms), vmap, tmap, allowPre);
        } else {
          const tpset = xaStrListToAvl(nth(2n, hinfo), null);
          const fields = xaMacStructFieldsInWith(f, null, tpset);
          const mp = xaSplitModPrefix(sn);
          const mknm = (head(mp) + ("make-" + tail(mp)));
          const v1 = xaAvlPut(mknm, f, xaAvlPut((sn + "-p"), f, vmap));
          const v2 = xaUmacAddStructOps(sn, fields, f, v1);
          const t1 = xaAvlPut(sn, f, tmap);
          return xaUmacIndexHelpersIn(tail(forms), v2, t1, allowPre);
        }
      } else if ((al_equal(hn, "data") &&
        (xaListLen(f) >= 3n) &&
        (symbolp(nth(1n, f)) || (pairp(nth(1n, f)) && symbolp(head(nth(1n, f))))))) {
        const hinfo = xaParseTypeHdr(nth(1n, f), "Data error");
        const tn = nth(0n, hinfo);
        if (al_truthy(xaUmacXamBadP(tn, allowPre))) {
          return xaUmacIndexHelpersIn(tail(forms), vmap, tmap, allowPre);
        } else {
          const v1 = xaAvlPut((tn + "-p"), f, vmap);
          const v2 = xaUmacAddDataOps(tail(tail(f)), f, v1);
          const t1 = xaAvlPut(tn, f, tmap);
          return xaUmacIndexHelpersIn(tail(forms), v2, t1, allowPre);
        }
      } else {
        return xaUmacIndexHelpersIn(tail(forms), vmap, tmap, allowPre);
      }
    } else {
      return xaUmacIndexHelpersIn(tail(forms), vmap, tmap, allowPre);
    }
  }
}

/** Add one parameter or binding symbol (ignoring `&rest`) into a lexical-shadowing AVL set for macro dependency analysis. */
export function xaUmacBindOneAvl(p: unknown, lex: unknown): unknown {
  const s = (pairp(p) ? head(p) : p);
  if ((symbolp(s) && (!(s === null)))) {
    const sn = stringDowncase(al_str(s));
    if (al_equal(sn, "&rest")) {
      return lex;
    } else {
      return xaAvlPut(sn, true, lex);
    }
  } else {
    return lex;
  }
}

/** Add all parameters from a proper or dotted parameter list into a lexical-shadowing AVL set. */
export function xaUmacBindPsAvl(ps: unknown, lex: unknown): unknown {
  if ((ps === null)) {
    return lex;
  } else if (pairp(ps)) {
    return xaUmacBindPsAvl(tail(ps), xaUmacBindOneAvl(head(ps), lex));
  } else {
    return xaUmacBindOneAvl(ps, lex);
  }
}

/**
 * Extract pattern-bound variable names (excluding `_`/`nil`/`t`, handling `record` puns/defaults and `(: p T)`)
 * from `match`/`recv-match`/`if-match`/`when-match` patterns into a shadowing AVL set.
 */
export function xaUmacPatLexAvl(stk: unknown, lex: unknown): unknown {
  return xaModPatBindLoop(stk, lex);
}

/**
 * Shadowing set of one clause pattern: a bare top-level `else` catch-all binds nothing (matching
 * `xa-mac-norm-top-else`); any other pattern contributes every variable it binds, nested `else` included.
 */
export function xaUmacClausePatLexAvl(pat: unknown, lex: unknown): unknown {
  if ((symbolp(pat) && (!(pat === null)) && al_equal(stringDowncase(al_str(pat)), "else"))) {
    return lex;
  } else {
    return xaUmacPatLexAvl([pat], lex);
  }
}

/** Push a proper or dotted list of expressions paired with a lexical-shadowing set onto the symbol-scanner worklist. */
export function xaUmacPushLexList(xs: unknown, lex: unknown, stk: unknown): unknown {
  if ((xs === null)) {
    return stk;
  } else if (pairp(xs)) {
    return xaUmacPushLexList(tail(xs), lex, cons(cons(head(xs), lex), stk));
  } else {
    return cons(cons(xs, lex), stk);
  }
}

/** Walk a `quasiquote` template tracking nesting depth and queue only evaluated `unquote`/`unquote-splicing` expressions. */
export function xaUmacPushQqUnq(stk: unknown, lex: unknown, out: unknown): unknown {
  if ((stk === null)) {
    return out;
  } else {
    const it = head(stk);
    const rem = tail(stk);
    const e = head(it);
    const d = tail(it);
    if ((pairp(e) === null)) {
      return xaUmacPushQqUnq(rem, lex, out);
    } else {
      const hd = head(e);
      const tl = tail(e);
      if ((symbolp(hd) && al_equal(stringDowncase(al_str(hd)), "__xa_vec_lit"))) {
        return xaUmacPushQqUnq(xaChkPushQqList(tl, d, rem), lex, out);
      } else if ((symbolp(hd) &&
        (al_equal(stringDowncase(al_str(hd)), "unquote") ||
          al_equal(stringDowncase(al_str(hd)), "unquote-splicing")) &&
        pairp(tl) &&
        (tail(tl) === null))) {
        if (al_equal(d, 0n)) {
          return xaUmacPushQqUnq(rem, lex, cons(cons(head(tl), lex), out));
        } else {
          return xaUmacPushQqUnq(cons(cons(head(tl), (d - 1n)), rem), lex, out);
        }
      } else if ((symbolp(hd) &&
        al_equal(stringDowncase(al_str(hd)), "quasiquote") &&
        pairp(tl) &&
        (tail(tl) === null))) {
        return xaUmacPushQqUnq(cons(cons(head(tl), (d + 1n)), rem), lex, out);
      } else {
        return xaUmacPushQqUnq(cons(cons(hd, d), cons(cons(tl, d), rem)), lex, out);
      }
    }
  }
}

/** Queue `let`/`let*`/`par-let` binding RHSs with appropriate shadowing and return the extended body lexical set. */
export function xaUmacScanLetBnds(bnds: unknown, lex: unknown, blex: unknown, isSt: unknown, stk: unknown): unknown {
  if ((pairp(bnds) === null)) {
    return cons(stk, blex);
  } else {
    const b = head(bnds);
    if ((pairp(b) && pairp(tail(b)) && (tail(tail(b)) === null))) {
      const s1 = cons(cons(nth(1n, b), (al_truthy(isSt) ? blex : lex)), stk);
      const nb = xaUmacBindOneAvl(head(b), blex);
      return xaUmacScanLetBnds(tail(bnds), lex, nb, isSt, s1);
    } else {
      const nb = (pairp(b) ? xaUmacBindOneAvl(head(b), blex) : xaUmacBindOneAvl(b, blex));
      return xaUmacScanLetBnds(tail(bnds), lex, nb, isSt, stk);
    }
  }
}

/** Queue all `case` clause bodies (skipping datum heads) for macro-helper reachability scanning. */
export function xaUmacScanCaseCls(cls: unknown, lex: unknown, stk: unknown): unknown {
  if ((pairp(cls) === null)) {
    return stk;
  } else {
    const cl = head(cls);
    if (pairp(cl)) {
      return xaUmacScanCaseCls(tail(cls), lex, xaUmacPushLexList(tail(cl), lex, stk));
    } else {
      return xaUmacScanCaseCls(tail(cls), lex, stk);
    }
  }
}

/** Queue non-builtin constructor heads appearing inside `match` patterns so their defining `data`/`struct` forms are pulled in. */
export function xaUmacPushPatCtors(pstk: unknown, lex: unknown, stk: unknown): unknown {
  if ((pstk === null)) {
    return stk;
  } else {
    const p = head(pstk);
    const rem = tail(pstk);
    if ((pairp(p) === null)) {
      return xaUmacPushPatCtors(rem, lex, stk);
    } else {
      const hd = head(p);
      if ((symbolp(hd) === null)) {
        return xaUmacPushPatCtors(rem, lex, stk);
      } else {
        const hn = stringDowncase(al_str(hd));
        if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
          return xaUmacPushPatCtors(rem, lex, stk);
        } else if ((al_equal(hn, "or") ||
          al_equal(hn, "cons") ||
          al_equal(hn, "list") ||
          al_equal(hn, "vec") ||
          al_equal(hn, "and") ||
          al_equal(hn, "as"))) {
          return xaUmacPushPatCtors(xaModPushAny(tail(p), rem), lex, stk);
        } else {
          return xaUmacPushPatCtors(xaModPushAny(tail(p), rem), lex, cons(cons(hd, lex), stk));
        }
      }
    }
  }
}

/** Queue `match`/`recv-match` clause patterns, `:after` timeouts, and bodies with pattern-bound variables shadowed. */
export function xaUmacScanMatchCls(cls: unknown, isrecv: unknown, lex: unknown, stk: unknown): unknown {
  if ((pairp(cls) === null)) {
    return stk;
  } else {
    const cl = head(cls);
    if ((pairp(cl) === null)) {
      return xaUmacScanMatchCls(tail(cls), isrecv, lex, stk);
    } else {
      const pat = head(cl);
      const crem = tail(cl);
      if ((al_truthy(isrecv) &&
        pairp(pat) &&
        symbolp(head(pat)) &&
        al_equal(stringDowncase(al_str(head(pat))), ":after") &&
        pairp(tail(pat)))) {
        return xaUmacScanMatchCls(tail(cls), isrecv, lex, cons(cons(nth(1n, pat), lex), xaUmacPushLexList(crem, lex, stk)));
      } else {
        const nlex = xaUmacClausePatLexAvl(pat, lex);
        const __th_1 = xaUmacPushLexList(xaMpatDfltExprs(pat), lex, xaUmacPushLexList(crem, nlex, stk));
        const __th_2 = xaUmacPushPatCtors([pat], lex, __th_1);
        return xaUmacScanMatchCls(tail(cls), isrecv, lex, __th_2);
      }
    }
  }
}

/** Queue `if-some`/`when-some` sequential initializers, then/body forms under new binders, and optional else under `lex`. */
// local
function xaUmacScanSome(hn: unknown, args: unknown, lex: unknown, rem: unknown): unknown {
  const spec = head(args);
  const bs = ((pairp(spec) && symbolp(head(spec))) ? [spec] : spec);
  const pr = xaUmacScanLetBnds(bs, lex, lex, true, rem);
  const rest = tail(args);
  if (al_equal(hn, "if-some")) {
    const s1 = ((pairp(rest) && pairp(tail(rest))) ? cons(cons(nth(1n, rest), lex), head(pr)) : head(pr));
    if (pairp(rest)) {
      return cons(cons(head(rest), tail(pr)), s1);
    } else {
      return s1;
    }
  } else {
    return xaUmacPushLexList(rest, tail(pr), head(pr));
  }
}

/** Queue `if-match`/`when-match` scrutinee, record defaults, pattern ctors, then/body under pattern binders, and optional else. */
// local
function xaUmacScanIfmatch(hn: unknown, args: unknown, lex: unknown, rem: unknown): unknown {
  const pat = head(args);
  const scr = nth(1n, args);
  const rest = tail(tail(args));
  const nlex = xaModPatBindLoop([pat], lex);
  const s0 = (
    al_equal(hn, "if-match")
      ? (() => {
        const s1 = ((pairp(rest) && pairp(tail(rest))) ? cons(cons(nth(1n, rest), lex), rem) : rem);
        if (pairp(rest)) {
          return cons(cons(head(rest), nlex), s1);
        } else {
          return s1;
        }
      })()
      : xaUmacPushLexList(rest, nlex, rem)
  );
  return cons(
    cons(scr, lex),
    xaUmacPushPatCtors([pat], lex, xaUmacPushLexList(xaMpatDfltExprs(pat), lex, s0))
  );
}

/** Collect free symbols referenced in evaluated positions (respecting quotes, quasiquotes, `let`, `lambda`, `match`) for helper reachability. */
export function xaUmacScanEvalSyms(stk: unknown, out: unknown): unknown {
  if ((stk === null)) {
    return out;
  } else {
    const it = head(stk);
    const rem = tail(stk);
    const e = head(it);
    const lex = tail(it);
    if (symbolp(e)) {
      const sn = stringDowncase(al_str(e));
      if ((!(xaAvlGet(sn, lex) === null))) {
        return xaUmacScanEvalSyms(rem, out);
      } else {
        return xaUmacScanEvalSyms(rem, cons(sn, out));
      }
    } else if ((pairp(e) === null)) {
      return xaUmacScanEvalSyms(rem, out);
    } else if ((symbolp(head(e)) === null)) {
      return xaUmacScanEvalSyms(xaUmacPushLexList(e, lex, rem), out);
    } else {
      const hd = head(e);
      const args = tail(e);
      const hn = stringDowncase(al_str(head(e)));
      if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
        return xaUmacScanEvalSyms(rem, out);
      } else if ((al_equal(hn, "quasiquote") && pairp(args) && (tail(args) === null))) {
        return xaUmacScanEvalSyms(xaUmacPushQqUnq([cons(head(args), 0n)], lex, rem), out);
      } else if (((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) && pairp(args))) {
        const pr = xaUmacScanLetBnds(head(args), lex, lex, al_equal(hn, "let*"), rem);
        return xaUmacScanEvalSyms(xaUmacPushLexList(tail(args), tail(pr), head(pr)), out);
      } else if (((al_equal(hn, "mv-let") || al_equal(hn, "bind")) && pairp(args) && pairp(tail(args)))) {
        const nlex = xaUmacBindPsAvl(head(args), lex);
        return xaUmacScanEvalSyms(cons(cons(nth(1n, args), lex), xaUmacPushLexList(tail(tail(args)), nlex, rem)), out);
      } else if ((al_equal(hn, "lambda") && pairp(args))) {
        const nlex = xaUmacBindPsAvl(head(args), lex);
        return xaUmacScanEvalSyms(xaUmacPushLexList(tail(args), nlex, rem), out);
      } else if ((al_equal(hn, "case") && pairp(args))) {
        return xaUmacScanEvalSyms(cons(cons(head(args), lex), xaUmacScanCaseCls(tail(args), lex, rem)), out);
      } else if ((al_equal(hn, "match") && pairp(args))) {
        return xaUmacScanEvalSyms(cons(cons(head(args), lex), xaUmacScanMatchCls(tail(args), null, lex, rem)), out);
      } else if (al_equal(hn, "recv-match")) {
        return xaUmacScanEvalSyms(xaUmacScanMatchCls(args, true, lex, rem), out);
      } else if ((al_truthy(xaStrIn(hn, "if-some", "when-some")) && pairp(args))) {
        return xaUmacScanEvalSyms(xaUmacScanSome(hn, args, lex, rem), out);
      } else if ((al_truthy(xaStrIn(hn, "if-match", "when-match")) && pairp(args) && pairp(tail(args)))) {
        return xaUmacScanEvalSyms(xaUmacScanIfmatch(hn, args, lex, rem), out);
      } else {
        return xaUmacScanEvalSyms(cons(cons(hd, lex), xaUmacPushLexList(args, lex, rem)), out);
      }
    }
  }
}

/** Collect all symbols appearing anywhere (including inside quotes/types/vectors) in an AST subtree. */
export function xaUmacAllSymsLoop(stk: unknown, out: unknown): unknown {
  if ((stk === null)) {
    return out;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if (symbolp(e)) {
      return xaUmacAllSymsLoop(rem, cons(stringDowncase(al_str(e)), out));
    } else if (pairp(e)) {
      return xaUmacAllSymsLoop(cons(head(e), cons(tail(e), rem)), out);
    } else if (vecp(e)) {
      return xaUmacAllSymsLoop(xaUmacPushVec(e, 0n, al_len(e), rem), out);
    } else {
      return xaUmacAllSymsLoop(rem, out);
    }
  }
}

/** Tag symbol names with `t` (type-namespace lookup) for the macro helper reachability worklist. */
export function xaUmacTagTypeSyms(syms: unknown, acc: unknown): unknown {
  if ((syms === null)) {
    return acc;
  } else {
    return xaUmacTagTypeSyms(tail(syms), cons(cons(true, head(syms)), acc));
  }
}

/** Tag symbol names with `nil` (value-namespace lookup) for the macro helper reachability worklist. */
export function xaUmacTagValSyms(syms: unknown, acc: unknown): unknown {
  if ((syms === null)) {
    return acc;
  } else {
    return xaUmacTagValSyms(tail(syms), cons(cons(null, head(syms)), acc));
  }
}

/** Collect type-namespace symbols referenced in a `struct` definition's field annotations. */
export function xaUmacStructFieldTypeSyms(fields: unknown, acc: unknown): unknown {
  if ((pairp(fields) === null)) {
    return acc;
  } else {
    const fl = head(fields);
    if ((pairp(fl) && pairp(tail(fl)))) {
      return xaUmacStructFieldTypeSyms(tail(fields), xaUmacTagTypeSyms(xaUmacAllSymsLoop([nth(1n, fl)], null), acc));
    } else {
      return xaUmacStructFieldTypeSyms(tail(fields), acc);
    }
  }
}

/** Collect type-namespace symbols referenced in a `data` ADT's variant field annotations. */
export function xaUmacDataVarTypeSyms(vars: unknown, acc: unknown): unknown {
  if ((pairp(vars) === null)) {
    return acc;
  } else {
    const v = head(vars);
    if ((pairp(v) && pairp(tail(v)))) {
      return xaUmacDataVarTypeSyms(tail(vars), xaUmacStructFieldTypeSyms(tail(v), acc));
    } else {
      return xaUmacDataVarTypeSyms(tail(vars), acc);
    }
  }
}

/** Collect type-namespace symbols referenced in a function's parameter type annotations. */
export function xaUmacParamTypeSyms(ps: unknown, acc: unknown): unknown {
  if ((pairp(ps) === null)) {
    return acc;
  } else {
    const p = head(ps);
    if ((pairp(p) && pairp(tail(p)))) {
      return xaUmacParamTypeSyms(tail(ps), xaUmacTagTypeSyms(xaUmacAllSymsLoop([nth(1n, p)], null), acc));
    } else {
      return xaUmacParamTypeSyms(tail(ps), acc);
    }
  }
}

/** Queue parameter refinement-predicate expressions so helpers they invoke are pulled into the macro sandbox. */
export function xaUmacParamRefEvals(ps: unknown, lex: unknown, stk: unknown): unknown {
  if ((pairp(ps) === null)) {
    return stk;
  } else {
    const p = head(ps);
    if ((pairp(p) && pairp(tail(p)) && pairp(tail(tail(p))))) {
      return xaUmacParamRefEvals(tail(ps), lex, cons(cons(nth(2n, p), lex), stk));
    } else {
      return xaUmacParamRefEvals(tail(ps), lex, stk);
    }
  }
}

/** Check whether a return type annotation carries a refinement predicate. */
export function xaUmacRetRefP(rt: unknown): unknown {
  return al_bool((!(tail(xaSplitRetRefinementIn(rt, null, null)) === null)));
}

/** Collect type-namespace symbols referenced inside a return-type annotation. */
export function xaUmacRetTypeSyms(rt: unknown, acc: unknown): unknown {
  return xaUmacTagTypeSyms(xaUmacAllSymsLoop([rt], null), acc);
}

/** Queue a return-type refinement predicate (with `result` shadowed) for macro helper reachability. */
export function xaUmacRetRefEvals(rt: unknown, lex: unknown, stk: unknown): unknown {
  if (al_truthy(xaUmacRetRefP(rt))) {
    return cons(cons(nth(1n, rt), xaAvlPut("result", true, lex)), stk);
  } else {
    return stk;
  }
}

/** Filter symbols down to ADT constructors so `data` definitions referenced in macro/helper bodies are pulled in. */
export function xaUmacFilterDataSyms(syms: unknown, vmap: unknown, acc: unknown): unknown {
  if ((syms === null)) {
    return acc;
  } else {
    const nm = head(syms);
    const hit = xaAvlGet(nm, vmap);
    if (((!(hit === null)) &&
      pairp(tail(hit)) &&
      symbolp(head(tail(hit))) &&
      al_equal(stringDowncase(al_str(head(tail(hit)))), "data"))) {
      return xaUmacFilterDataSyms(tail(syms), vmap, cons(cons(null, nm), acc));
    } else {
      return xaUmacFilterDataSyms(tail(syms), vmap, acc);
    }
  }
}

/** Gather type-annotation, refinement-predicate, and ADT-constructor dependencies of a reachable macro helper form. */
export function xaUmacHelperExtraSyms(hf: unknown, vmap: unknown): unknown {
  const hhd = stringDowncase(al_str(head(hf)));
  if ((al_equal(hhd, "struct") || al_equal(hhd, "defstruct"))) {
    return xaUmacStructFieldTypeSyms(tail(tail(hf)), null);
  } else if (al_equal(hhd, "data")) {
    return xaUmacDataVarTypeSyms(tail(tail(hf)), null);
  } else if (al_equal(hhd, "type")) {
    return xaUmacTagTypeSyms(xaUmacAllSymsLoop([nth(2n, hf)], null), null);
  } else if ((al_equal(hhd, "def") ||
    al_equal(hhd, "defun") ||
    al_equal(hhd, "def-") ||
    al_equal(hhd, "defun-local"))) {
    const sig = xaSplitDefunSig(tail(tail(tail(hf))));
    const hlex = xaUmacBindPsAvl(nth(2n, hf), null);
    const ts1 = xaUmacParamTypeSyms(nth(2n, hf), null);
    const ts2 = (al_truthy(head(sig)) ? xaUmacRetTypeSyms(nth(1n, sig), ts1) : ts1);
    const rstk0 = xaUmacParamRefEvals(nth(2n, hf), hlex, null);
    const rstk = (al_truthy(head(sig)) ? xaUmacRetRefEvals(nth(1n, sig), hlex, rstk0) : rstk0);
    const rsyms = xaUmacTagValSyms(xaUmacScanEvalSyms(rstk, null), ts2);
    const hbody = nth(4n, sig);
    return xaUmacFilterDataSyms(xaUmacAllSymsLoop([hbody], null), vmap, rsyms);
  } else {
    return null;
  }
}

/** Transitive reachability closure finding all pure `def`/`struct`/`data` helpers needed by a macro (failing if it depends on an unexpanded macro). */
export function xaUmacReachLoop(todo: unknown, vmap: unknown, tmap: unknown, allMset: unknown, vseen: unknown, tseen: unknown, formsAcc: unknown): unknown {
  if ((todo === null)) {
    return cons(true, formsAcc);
  } else {
    const it = head(todo);
    const isTreq = head(it);
    const nm = tail(it);
    const rem = tail(todo);
    if (al_truthy(isTreq)) {
      if ((!(xaAvlGet(nm, tseen) === null))) {
        return xaUmacReachLoop(rem, vmap, tmap, allMset, vseen, tseen, formsAcc);
      } else {
        const hit = xaAvlGet(nm, tmap);
        if ((hit === null)) {
          return xaUmacReachLoop(rem, vmap, tmap, allMset, vseen, xaAvlPut(nm, true, tseen), formsAcc);
        } else {
          const hf = tail(hit);
          const hnm0 = stringDowncase(al_str((pairp(nth(1n, hf)) ? head(nth(1n, hf)) : nth(1n, hf))));
          const already = al_bool((!(xaAvlGet(hnm0, tseen) === null)));
          const tseen1 = xaAvlPut(nm, true, xaAvlPut(hnm0, true, tseen));
          const facc1 = (al_truthy(already) ? formsAcc : cons(hf, formsAcc));
          const hsyms = (al_truthy(already) ? null : xaUmacHelperExtraSyms(hf, vmap));
          return xaUmacReachLoop(xaRevPrepend(hsyms, rem), vmap, tmap, allMset, vseen, tseen1, facc1);
        }
      }
    } else if ((!(xaAvlGet(nm, allMset) === null))) {
      return cons(null, null);
    } else if ((!(xaAvlGet(nm, vseen) === null))) {
      return xaUmacReachLoop(rem, vmap, tmap, allMset, vseen, tseen, formsAcc);
    } else {
      const hit = xaAvlGet(nm, vmap);
      if ((hit === null)) {
        return xaUmacReachLoop(rem, vmap, tmap, allMset, xaAvlPut(nm, true, vseen), tseen, formsAcc);
      } else {
        const hf = tail(hit);
        const hhd = stringDowncase(al_str(head(hf)));
        const isType = (
          al_equal(hhd, "struct") ||
          (al_equal(hhd, "defstruct") || (al_equal(hhd, "data") || al_equal(hhd, "type")))
        );
        const hnm0 = stringDowncase(al_str((pairp(nth(1n, hf)) ? head(nth(1n, hf)) : nth(1n, hf))));
        const vseen1 = (
          al_truthy(isType)
            ? xaAvlPut(nm, true, vseen)
            : xaAvlPut(nm, true, xaAvlPut(hnm0, true, vseen))
        );
        const tseen1 = (al_truthy(isType) ? xaAvlPut(hnm0, true, tseen) : tseen);
        const already = (
          al_truthy(isType)
            ? al_bool((!(xaAvlGet(hnm0, tseen) === null)))
            : al_bool((!(xaAvlGet(hnm0, vseen) === null)))
        );
        const facc1 = (al_truthy(already) ? formsAcc : cons(hf, formsAcc));
        const isDef = (
          al_equal(hhd, "def") ||
          (al_equal(hhd, "defun") || (al_equal(hhd, "def-") || al_equal(hhd, "defun-local")))
        );
        const hbody = (
          (al_truthy(isDef) && (already === null))
            ? nth(4n, xaSplitDefunSig(tail(tail(tail(hf)))))
            : null
        );
        const hlex = ((al_truthy(isDef) && (already === null)) ? xaUmacBindPsAvl(nth(2n, hf), null) : null);
        const hsyms0 = (
          al_truthy(already)
            ? null
            : xaUmacTagValSyms(xaUmacScanEvalSyms(xaUmacPushLexList(hbody, hlex, null), null), null)
        );
        const hsyms1 = (
          (al_truthy(isDef) && (already === null))
            ? xaUmacFilterTypeSyms(xaUmacAllSymsLoop([hbody], null), tmap, hsyms0)
            : hsyms0
        );
        const hsyms = (al_truthy(already) ? null : xaRevPrepend(xaUmacHelperExtraSyms(hf, vmap), hsyms1));
        return xaUmacReachLoop(xaRevPrepend(hsyms, rem), vmap, tmap, allMset, vseen1, tseen1, facc1);
      }
    }
  }
}

/** Deduplicate reachable helper forms across multiple ready macros in the same expansion wave. */
export function xaUmacMergeHelpers(hfs: unknown, hseen: unknown, acc: unknown): unknown {
  if ((hfs === null)) {
    return cons(hseen, acc);
  } else {
    const hf = head(hfs);
    const hhd = stringDowncase(al_str(head(hf)));
    const isType = (
      al_equal(hhd, "struct") ||
      (al_equal(hhd, "defstruct") || (al_equal(hhd, "data") || al_equal(hhd, "type")))
    );
    const hnm0 = stringDowncase(al_str((pairp(nth(1n, hf)) ? head(nth(1n, hf)) : nth(1n, hf))));
    const vs = head(hseen);
    const ts = tail(hseen);
    if (al_truthy(isType)) {
      if ((!(xaAvlGet(hnm0, ts) === null))) {
        return xaUmacMergeHelpers(tail(hfs), hseen, acc);
      } else {
        return xaUmacMergeHelpers(tail(hfs), cons(vs, xaAvlPut(hnm0, true, ts)), cons(hf, acc));
      }
    } else if ((!(xaAvlGet(hnm0, vs) === null))) {
      return xaUmacMergeHelpers(tail(hfs), hseen, acc);
    } else {
      return xaUmacMergeHelpers(tail(hfs), cons(xaAvlPut(hnm0, true, vs), ts), cons(hf, acc));
    }
  }
}

/** Validate and collect all top-level `defmacro` definitions, rejecting reserved names, duplicates, capability annotations, and bad params. */
export function xaUmacCollectMacros(forms: unknown, mset: unknown, macs: unknown): unknown {
  if ((forms === null)) {
    return cons(mset, reverse(macs));
  } else {
    const f = head(forms);
    if (al_truthy(xaUmacFormIsDefmacroP(f))) {
      if (((xaProperListP(f) === null) || (xaListLen(f) < 4n) || (symbolp(nth(1n, f)) === null))) {
        throw new Error("Malformed defmacro: expected (defmacro name (params...) body...)");
      } else {
        const mnm = stringDowncase(al_str(nth(1n, f)));
        const body = tail(tail(tail(f)));
        if (al_truthy(xaUmacReservedP(mnm))) {
          throw new Error(("Cannot define defmacro with reserved name: " + mnm));
        } else if ((!(xaAvlGet(mnm, mset) === null))) {
          throw new Error(("Duplicate defmacro: " + mnm));
        } else if ((pairp(tail(body)) && al_truthy(xaUmacCapSpecP(head(body))))) {
          throw new Error(("defmacro must be pure; capability annotations are not allowed on " + mnm));
        } else {
          const _pchk = xaUmacParseParamsLoop(nth(2n, f), null, null, mnm);
          return xaUmacCollectMacros(tail(forms), xaAvlPut(mnm, true, mset), cons(f, macs));
        }
      }
    } else {
      return xaUmacCollectMacros(tail(forms), mset, macs);
    }
  }
}

/** Filter symbol names against `tmap` so type aliases and structs referenced in `defmacro`/helper `let` bindings are pulled into the sandbox. */
export function xaUmacFilterTypeSyms(syms: unknown, tmap: unknown, acc: unknown): unknown {
  if ((syms === null)) {
    return acc;
  } else {
    const nm = head(syms);
    if ((!(xaAvlGet(nm, tmap) === null))) {
      return xaUmacFilterTypeSyms(tail(syms), tmap, cons(cons(true, nm), acc));
    } else {
      return xaUmacFilterTypeSyms(tail(syms), tmap, acc);
    }
  }
}

/** Partition active macros into those ready to compile now (no dependencies on unexpanded macros) and those deferred to later waves. */
export function xaUmacSplitReady(macs: unknown, allMset: unknown, vmap: unknown, tmap: unknown, ready: unknown, defer: unknown, hseen: unknown, hacc: unknown): unknown {
  if ((macs === null)) {
    return [reverse(ready), reverse(defer), reverse(hacc)];
  } else {
    const mf = head(macs);
    const body = tail(tail(tail(mf)));
    const mlex = xaUmacBindPsAvl(nth(2n, mf), null);
    const allS = xaUmacAllSymsLoop([body], null);
    const bsyms0 = xaUmacTagValSyms(xaUmacScanEvalSyms(xaUmacPushLexList(body, mlex, null), null), null);
    const bsyms1 = xaUmacFilterDataSyms(allS, vmap, bsyms0);
    const bsyms = xaUmacFilterTypeSyms(allS, tmap, bsyms1);
    const rr = xaUmacReachLoop(bsyms, vmap, tmap, allMset, null, null, null);
    if ((head(rr) === null)) {
      return xaUmacSplitReady(tail(macs), allMset, vmap, tmap, ready, cons(mf, defer), hseen, hacc);
    } else {
      const mg = xaUmacMergeHelpers(tail(rr), hseen, hacc);
      return xaUmacSplitReady(tail(macs), allMset, vmap, tmap, cons(mf, ready), defer, head(mg), tail(mg));
    }
  }
}

/** Generate `let` bindings extracting fixed and `&rest` macro arguments from `__xam_args` inside a compiled macro function. */
export function xaUmacBuildBnds(fixed: unknown, restSym: unknown, idx: unknown, acc: unknown): unknown {
  if ((fixed === null)) {
    return reverse(((restSym === null) ? acc : cons([restSym, [sym("__xam_drop"), idx, sym("__xam_args")]], acc)));
  } else {
    return xaUmacBuildBnds(tail(fixed), restSym, (idx + 1n), cons([head(fixed), [sym("nth"), idx, sym("__xam_args")]], acc));
  }
}

/** Lower one `defmacro` form into a sandbox-runnable `(def __xam_m<idx> (__xam_args __xam_mid) ...)` with arity check and gensym rewrite. */
export function xaUmacCompileOne(idx: unknown, mf: unknown): unknown {
  const mname = stringDowncase(al_str(nth(1n, mf)));
  const ps = xaUmacParseParamsLoop(nth(2n, mf), null, null, mname);
  const fixed = head(ps);
  const restSym = tail(ps);
  const nfix = xaListLen(fixed);
  const rawBody = tail(tail(tail(mf)));
  const body0 = ((tail(rawBody) === null) ? head(rawBody) : cons(sym("progn"), rawBody));
  const body1 = xaUmacRwGsEval(body0, null, 0n, null);
  const bnds = xaUmacBuildBnds(fixed, restSym, 0n, null);
  const inner = ((bnds === null) ? body1 : [sym("let"), bnds, body1]);
  const chk = (
    (restSym === null)
      ? [
        sym("if"),
        [sym("not"), [sym("fx="), [sym("__xam_len"), sym("__xam_args"), 0n], nfix]],
        [sym("error"), ("Macro " + (mname + (" expects " + (al_str(nfix) + " arg(s)"))))],
        inner
      ]
      : [
        sym("if"),
        [sym("fx<"), [sym("__xam_len"), sym("__xam_args"), 0n], nfix],
        [sym("error"), ("Macro " + (mname + (" expects at least " + (al_str(nfix) + " arg(s)"))))],
        inner
      ]
  );
  const fnSym = stringToSymbol(("__xam_m" + al_str(idx)));
  return [sym("def"), fnSym, [sym("__xam_args"), sym("__xam_mid")], chk];
}

/** The `(<sym> . <mod>)` pairs of every private module symbol of `privmap`, in key order. */
export function xaUmacPrivPairs(ks: unknown, privmap: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return reverse(acc);
  } else {
    const vh = xaAvlGet(head(ks), privmap);
    return xaUmacPrivPairs(tail(ks), privmap, (((!(vh === null)) && stringp(tail(vh))) ? cons(cons(head(ks), tail(vh)), acc) : acc));
  }
}

/** True when a table key or value fits one `"\n<key>\t<value>"` line (it holds neither a newline nor a tab). */
export function xaUmacLineOkP(s: unknown): unknown {
  return (al_bool((stringFind(s, "\n", 0n) < 0n)) && al_bool((stringFind(s, "\t", 0n) < 0n)));
}

/**
 * Pack lookup pairs into `(lines . fallback)`: one `"\n<key>\t<value>\n..."` string (O(1) sandbox AST size) of the pairs a
 * line can hold and, in order, the exact quoted pairs of the rest (a `|...|` name with a newline or tab), so the maps
 * `__xam_tables` builds are exact for every name and a name can never forge another entry.
 */
export function xaUmacPackTab(pairs: unknown, lines: unknown, fb: unknown): unknown {
  if ((pairs === null)) {
    return cons(((lines === null) ? "" : xaJoinRev(cons("\n", lines))), reverse(fb));
  } else if ((al_truthy(xaUmacLineOkP(head(head(pairs)))) && al_truthy(xaUmacLineOkP(tail(head(pairs)))))) {
    return xaUmacPackTab(tail(pairs), cons(tail(head(pairs)), cons("\t", cons(head(head(pairs)), cons("\n", lines)))), fb);
  } else {
    return xaUmacPackTab(tail(pairs), lines, cons(head(pairs), fb));
  }
}

/** Collect lowercase names of `defmacro` forms appearing before `__xa_xao_unit_sep__` in an XAO prelude-prefixed wave. */
export function xaXaoBeforeSepMacs(forms: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return null;
  } else {
    const f = head(forms);
    if ((pairp(f) && al_equal(head(f), sym("__xa_xao_unit_sep__")))) {
      return acc;
    } else if ((al_truthy(xaUmacFormIsDefmacroP(f)) && pairp(tail(f)) && symbolp(nth(1n, f)))) {
      return xaXaoBeforeSepMacs(tail(forms), xaAvlPut(stringDowncase(al_str(nth(1n, f))), true, acc));
    } else {
      return xaXaoBeforeSepMacs(tail(forms), acc);
    }
  }
}

/** Replace the `authcounts` slot of the first `__xa_mod_priv_meta` record in `forms` after ready macros consume their slots. */
export function xaModUpdatePrivmeta(forms: unknown, authcounts: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return reverse(acc);
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      symbolp(head(f)) &&
      al_equal(stringDowncase(al_str(head(f))), "__xa_mod_priv_meta") &&
      pairp(tail(f)) &&
      pairp(tail(tail(f))))) {
      return xaAppendFast(reverse(cons([sym("__xa_mod_priv_meta"), nth(1n, f), authcounts], acc)), tail(forms));
    } else {
      return xaModUpdatePrivmeta(tail(forms), authcounts, cons(f, acc));
    }
  }
}

/**
 * The walker's lookup dispatchers over the packed tables `ptab` (private symbol -> module) and `mtab` (module macro ->
 * module) of xa-umac-pack-tab and the resolution entries `ral` (xa-umac-mres-table): the table data, `__xam_tables`
 * (three maps each batch builds once into slot 0 of its gensym-owner map via `__xam_gm0`; the third maps each module
 * to its name -> symbol map, which `__xam_mm` pairs with the module) and the O(1) exact, allocation-free
 * `__xam_priv_mod`, `__xam_mac_mod` and `__xam_mres_sym` (first occurrence of a key wins).
 */
export function xaUmacTblFns(ptab: unknown, mtab: unknown, ral: unknown): unknown {
  return [
    [sym("def"), sym("__xam_gm0"), [sym("gm")], [sym("map-put"), sym("gm"), 0n, [sym("__xam_tables")]]],
    [
      sym("def"),
      sym("__xam_mm"),
      [sym("m"), sym("gm")],
      [
        sym("cons"),
        sym("m"),
        [sym("__xam_map_lk"), [sym("nth"), 2n, [sym("map-get"), sym("gm"), 0n]], sym("m")]
      ]
    ],
    [sym("def"), sym("__xam_ptbl"), null, head(ptab)],
    [sym("def"), sym("__xam_pfb"), null, [sym("quote"), tail(ptab)]],
    [sym("def"), sym("__xam_mtbl"), null, head(mtab)],
    [sym("def"), sym("__xam_mfb"), null, [sym("quote"), tail(mtab)]],
    [sym("def"), sym("__xam_ral"), null, [sym("quote"), ral]],
    [
      sym("def"),
      sym("__xam_tables"),
      null,
      [
        sym("list"),
        [
          sym("__xam_al_map"),
          [sym("__xam_pfb")],
          [sym("__xam_tbl_map"), [sym("__xam_ptbl")], 0n, [sym("make-map")]]
        ],
        [
          sym("__xam_al_map"),
          [sym("__xam_mfb")],
          [sym("__xam_tbl_map"), [sym("__xam_mtbl")], 0n, [sym("make-map")]]
        ],
        [sym("__xam_rmap"), [sym("__xam_ral")], [sym("make-map")]]
      ]
    ],
    [
      sym("def"),
      sym("__xam_priv_mod"),
      [sym("s"), sym("gm")],
      (
        (al_equal(al_len(head(ptab)), 0n) && (tail(ptab) === null))
          ? null
          : [sym("__xam_map_lk"), [sym("nth"), 0n, [sym("map-get"), sym("gm"), 0n]], sym("s")]
      )
    ],
    [
      sym("def"),
      sym("__xam_mac_mod"),
      [sym("h"), sym("gm")],
      (
        (al_equal(al_len(head(mtab)), 0n) && (tail(mtab) === null))
          ? null
          : [sym("__xam_map_lk"), [sym("nth"), 1n, [sym("map-get"), sym("gm"), 0n]], sym("h")]
      )
    ],
    [
      sym("def"),
      sym("__xam_mres_sym"),
      [sym("mm"), sym("s")],
      (
        (ral === null)
          ? null
          : [
            sym("if"),
            [sym("null"), [sym("cdr"), sym("mm")]],
            null,
            [sym("__xam_map_lk"), [sym("cdr"), sym("mm")], sym("s")]
          ]
      )
    ]
  ];
}

/**
 * Compile a wave of ready macros plus the generated `__xam_is`, `__xam_call`, `__xam_defids`, `__xam_priv_mod`,
 * `__xam_mac_mod` and `__xam_mres_sym` (over the resolution entries `ral`, see xa-umac-mres-table) dispatchers,
 * consuming `mac:` authcounts and returning `(compiled-fns . updated-authcounts)`. `mmod-acc` collects the reversed
 * `(<macro> . <module>)` pairs of module macros.
 */
export function xaUmacCompileReady(ready: unknown, idx: unknown, fnsAcc: unknown, dispAcc: unknown, isAcc: unknown, idsAcc: unknown, privmap: unknown, hasauth: unknown, authcounts: unknown, preMset: unknown, mmodAcc: unknown, ral: unknown): unknown {
  if ((ready === null)) {
    const isFn = [sym("def"), sym("__xam_is"), [sym("h")], cons(sym("or"), reverse(isAcc))];
    const dispFn = [
      sym("def"),
      sym("__xam_call"),
      [sym("h"), sym("a"), sym("m")],
      cons(
        sym("cond"),
        reverse(cons([true, [sym("error"), [sym("cat"), "Unknown macro: ", sym("h")]]], dispAcc))
      )
    ];
    const idsFn = [
      sym("def"),
      sym("__xam_defids"),
      [sym("h")],
      cons(sym("cond"), reverse(cons([true, null], idsAcc)))
    ];
    const pks = ((privmap === null) ? null : xaAvlKeysStk([privmap], null));
    const ptab = xaUmacPackTab(((pks === null) ? null : xaUmacPrivPairs(pks, privmap, null)), null, null);
    const mtab = xaUmacPackTab(reverse(mmodAcc), null, null);
    const tblFns = xaUmacTblFns(ptab, mtab, ral);
    return cons(xaAppendFast(reverse(fnsAcc), cons(isFn, cons(dispFn, cons(idsFn, tblFns)))), authcounts);
  } else {
    const mf = head(ready);
    const mname = stringDowncase(al_str(nth(1n, mf)));
    const fnSym = stringToSymbol(("__xam_m" + al_str(idx)));
    const fdef = xaUmacCompileOne(idx, mf);
    const dcl = [[sym("equal"), sym("h"), mname], [fnSym, sym("a"), sym("m")]];
    const icl = [sym("equal"), sym("h"), mname];
    const mids = xaUmacMgIdsLoop([tail(tail(tail(mf)))], null);
    const idcl = [[sym("equal"), sym("h"), mname], [sym("quote"), mids]];
    const isPre = (al_bool((!(preMset === null))) && al_bool((!(xaAvlGet(mname, preMset) === null))));
    const isXamp = xaModXamMangledP(mname);
    const ownm0 = ((al_truthy(isPre) || al_truthy(isXamp)) ? null : xaModPrivOfFn(mname));
    const mkey = (((!(ownm0 === null)) && al_truthy(hasauth)) ? ("mac:" + mname) : null);
    const mhit = ((mkey === null) ? null : xaAvlGet(mkey, authcounts));
    const _redef = (
      ((!(mhit === null)) && (tail(mhit) <= 0n))
        ? (() => { throw new Error(("Module error: identifier cannot contain '/': " + al_str(nth(1n, mf)))); })()
        : true
    );
    const ownm = (((!(mhit === null)) && (tail(mhit) > 0n)) ? ownm0 : null);
    const ac2 = ((ownm === null) ? authcounts : xaAvlPut(mkey, (tail(mhit) - 1n), authcounts));
    const nmmod = ((ownm === null) ? mmodAcc : cons(cons(mname, ownm), mmodAcc));
    return xaUmacCompileReady(tail(ready), (idx + 1n), cons(fdef, fnsAcc), cons(dcl, dispAcc), cons(icl, isAcc), cons(idcl, idsAcc), privmap, hasauth, ac2, preMset, nmmod, ral);
  }
}

/**
 * `(module . member)` of a lowercase `<mod>/<name>` definition name; nil for an unqualified name, a name with an empty
 * part or an XAO prelude mangling (`__xam_p<n>_...`).
 */
export function xaMresSplit(nm: unknown): unknown {
  const sl = xaModLastSlash(nm, 0n, -1n);
  if (((sl < 1n) || al_equal((sl + 1n), al_len(nm)) || al_truthy(xaModXamMangledP(nm)))) {
    return null;
  } else {
    return cons(al_sub(nm, 0n, sl), al_sub(nm, (sl + 1n), al_len(nm)));
  }
}

/** Member part of a lowercase, possibly `<mod>/`-qualified, name. */
export function xaMresMember(nm: unknown): unknown {
  const sl = xaModLastSlash(nm, 0n, -1n);
  if ((sl < 0n)) {
    return nm;
  } else {
    return al_sub(nm, (sl + 1n), al_len(nm));
  }
}

/** The accessor and updater names `<s>-<field>` and `<s>-with-<field>` of a struct's fields, onto `acc`. */
export function xaMresFieldNames(s: unknown, fields: unknown, acc: unknown): unknown {
  if ((!pairp(fields))) {
    return acc;
  } else {
    const fs = xaMacFieldName(head(fields));
    return xaMresFieldNames(s, tail(fields), (
      (symbolp(fs) && (!(fs === null)))
        ? (() => {
          const fnm = stringDowncase(al_str(fs));
          return cons((s + ("-" + fnm)), cons((s + ("-with-" + fnm)), acc));
        })()
        : acc
    ));
  }
}

/** The accessor names `<v>-<field>` of a data variant's fields, onto `acc`. */
export function xaMresVfieldNames(v: unknown, fields: unknown, acc: unknown): unknown {
  if ((!pairp(fields))) {
    return acc;
  } else {
    const fs = xaMacFieldName(head(fields));
    return xaMresVfieldNames(v, tail(fields), ((symbolp(fs) && (!(fs === null))) ? cons((v + ("-" + stringDowncase(al_str(fs)))), acc) : acc));
  }
}

/** The constructor, predicate and accessor names of data variants, onto `acc`. */
export function xaMresVariantNames(vars: unknown, acc: unknown): unknown {
  if ((!pairp(vars))) {
    return acc;
  } else {
    const v = head(vars);
    const vs = (pairp(v) ? head(v) : v);
    const vn = ((symbolp(vs) && (!(vs === null))) ? xaMresMember(stringDowncase(al_str(vs))) : null);
    return xaMresVariantNames(tail(vars), ((vn === null) ? acc : (pairp(v) ? xaMresVfieldNames(vn, tail(v), cons(vn, cons((vn + "-p"), acc))) : cons(vn, cons((vn + "-p"), acc)))));
  }
}

/**
 * The function names a module definition form with head `hn` and member name `nm` binds: the name of a definition, or
 * the helpers a struct/defstruct or data declaration generates.
 */
export function xaMresFormNames(hn: unknown, f: unknown, nm: unknown): unknown {
  if ((al_equal(hn, "struct") || al_equal(hn, "defstruct"))) {
    return xaMresFieldNames(nm, tail(tail(f)), [("make-" + nm), (nm + "-p")]);
  } else if (al_equal(hn, "data")) {
    return xaMresVariantNames(tail(tail(f)), [(nm + "-p")]);
  } else {
    return [nm];
  }
}

/** Add each of `names` to the set `acc`, skipping macro-time helper copies (`__xa_mh_*`). */
export function xaMresPutAll(names: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else if (((al_len(head(names)) >= 8n) && al_equal(al_sub(head(names), 0n, 8n), "__xa_mh_"))) {
    return xaMresPutAll(tail(names), acc);
  } else {
    return xaMresPutAll(tail(names), xaAvlPut(head(names), true, acc));
  }
}

/**
 * Index the module function names of the top-level forms: each module maps to the names its own `<mod>/<name>`
 * definitions and struct/data declarations bind. Macro output in a `__xa_mod_top` wrapper defines global names and
 * belongs to no module, so one module's generated definitions never shadow another module's functions.
 */
export function xaMresIndex(stk: unknown, mods: unknown): unknown {
  if ((stk === null)) {
    return mods;
  } else {
    const f = head(stk);
    const rem = tail(stk);
    const hn = (
      (pairp(f) && symbolp(head(f)) && (!(head(f) === null)) && pairp(tail(f)))
        ? stringDowncase(al_str(head(f)))
        : ""
    );
    const decl = (
      al_equal(hn, "def") ||
      (
        al_equal(hn, "defun") ||
        (
          al_equal(hn, "def-") ||
          (
            al_equal(hn, "defun-local") ||
            (al_equal(hn, "struct") || (al_equal(hn, "defstruct") || al_equal(hn, "data")))
          )
        )
      )
    );
    const hd = (al_truthy(decl) ? xaDefHdrName(nth(1n, f)) : null);
    const sp = ((symbolp(hd) && (!(hd === null))) ? xaMresSplit(stringDowncase(al_str(hd))) : null);
    if ((al_equal(hn, "progn") && al_truthy(xaProperListP(f)))) {
      return xaMresIndex(xaModPushAny(tail(f), rem), mods);
    } else if ((sp === null)) {
      return xaMresIndex(rem, mods);
    } else {
      const hit = xaAvlGet(head(sp), mods);
      return xaMresIndex(rem, xaAvlPut(
        head(sp),
        xaMresPutAll(xaMresFormNames(hn, f, tail(sp)), ((hit === null) ? null : tail(hit))),
        mods
      ));
    }
  }
}

/** The set of modules owning a macro of `ready` (by its `<mod>/` name prefix; prelude and XAO-mangled macros have none). */
export function xaMresOwners(ready: unknown, preMset: unknown, acc: unknown): unknown {
  if ((ready === null)) {
    return acc;
  } else {
    const mname = stringDowncase(al_str(nth(1n, head(ready))));
    const own = (
      (((!(preMset === null)) && (!(xaAvlGet(mname, preMset) === null))) ||
        al_truthy(xaModXamMangledP(mname)))
        ? null
        : xaModPrivOfFn(mname)
    );
    return xaMresOwners(tail(ready), preMset, (
      ((own === null) || al_equal(al_len(own), 0n) || al_truthy(xaSbHasP(own, acc)))
        ? acc
        : xaAvlPut(own, true, acc)
    ));
  }
}

/** Prepend the `("<name>" . <mod>/<name>)` entry of each name of `ks` of module `m` onto the entry list `acc`. */
export function xaMresPackNames(m: unknown, ks: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    return xaMresPackNames(m, tail(ks), cons(cons(head(ks), stringToSymbol((m + ("/" + head(ks))))), acc));
  }
}

/** The `(<mod> . entries)` lists of the function names of each module of `ms` (xa-umac-mres-table). */
export function xaMresPack(ms: unknown, mods: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return acc;
  } else {
    const hit = xaAvlGet(head(ms), mods);
    return xaMresPack(tail(ms), mods, (
      (hit === null)
        ? acc
        : cons(cons(head(ms), xaMresPackNames(head(ms), xaAvlKeysStk([tail(hit)], null), null)), acc)
    ));
  }
}

/**
 * The resolution entries `__xam_mres_sym` reads: for each module owning a ready macro, `(<mod> . entries)` with a
 * `("<name>" . <mod>/<name>)` pair per function name (xa-mres-index; the qualified symbol is built here, so no symbol
 * constructor runs in the sandbox), or nil when there is none.
 */
export function xaUmacMresTable(forms: unknown, ready: unknown, preMset: unknown): unknown {
  const owners = xaMresOwners(ready, preMset, null);
  if ((owners === null)) {
    return null;
  } else {
    return xaMresPack(xaAvlKeysStk([owners], null), xaMresIndex(forms, null), null);
  }
}

/**
 * Return the embedded Stage-0 source string of the sandboxed CPS macro-expansion walker (`__xam_ev`, `__xam_co`, hygiene
 * checks) and of the expansion-site resolver of module macro output (`__xam_mres_out`, the work-stack `__xam_mr`, which
 * runs only when the allocation-free `__xam_mrq` scan finds a name of the module in the output). The symbol walks
 * follow list spines in place and stack only nested lists, so they allocate one cell per nested list at most.
 */
export function xaUmacWalkerSrc(): unknown {
  return xaJoinRev(
    (() => {
      const __th_1 = null;
      const __th_2 = cons("(def __xam_mg (mid pfx) (sym (cat \"__mg_\" (str mid) \"_\" pfx)))\n", __th_1);
      const __th_3 = cons(
        "(def __xam_len (xs acc) (if (null xs) acc (if (pairp xs) (__xam_len (cdr xs) (fx+ acc 1)) -1)))\n",
        __th_2
      );
      const __th_4 = cons(
        "(def __xam_spl (x) (if (fx< (__xam_len x 0) 0) (error (cat \"unquote-splicing: expected proper list, got \" (format-sexp x))) x))\n",
        __th_3
      );
      const __th_5 = cons(
        "(def __xam_drop (n xs) (if (or (fx<= n 0) (null xs)) xs (__xam_drop (fx- n 1) (cdr xs))))\n",
        __th_4
      );
      const __th_6 = cons(
        "(def __xam_push_vec (v i n stk) (if (fx>= i n) stk (__xam_push_vec v (fx+ i 1) n (cons (at v i) stk))))\n",
        __th_5
      );
      const __th_7 = cons(
        "(def __xam_mgid_l (s i n acc) (if (fx>= i n) -1 (let ((c (at s i))) (cond ((fx= c 95) (if (fx> i 5) acc -1)) ((and (fx>= c 48) (fx<= c 57)) (__xam_mgid_l s (fx+ i 1) n (+ (* acc 10) (fx- c 48)))) (t -1)))))\n",
        __th_6
      );
      const __th_8 = cons(
        "(def __xam_mg_add (x am) (if (symbolp x) (let ((s (string-downcase (str x)))) (if (and (fx>= (len s) 7) (string-eq-at s 0 \"__mg_\") (>= (__xam_mgid_l s 5 (len s) 0) 0)) (map-put am s t) am)) am))\n",
        __th_7
      );
      const __th_9 = cons(
        "(def __xam_mgc (x rem am) (cond ((pairp x) (let ((a (car x))) (if (or (pairp a) (vecp a)) (__xam_mgc a (cons (cdr x) rem) am) (__xam_mgc (cdr x) rem (__xam_mg_add a am))))) ((vecp x) (let ((r2 (__xam_push_vec x 0 (len x) rem))) (if (null r2) am (__xam_mgc (car r2) (cdr r2) am)))) ((null rem) (__xam_mg_add x am)) (t (__xam_mgc (car rem) (cdr rem) (__xam_mg_add x am)))))\n",
        __th_8
      );
      const __th_10 = cons(
        "(def __xam_mg_collect (stk am) (if (null stk) am (__xam_mgc (car stk) (cdr stk) am)))\n",
        __th_9
      );
      const __th_11 = cons(
        "(def __xam_ids_put (ids am) (if (null ids) am (__xam_ids_put (cdr ids) (map-put am (car ids) t))))\n",
        __th_10
      );
      const __th_12 = cons(
        "(def __xam_derived (s am i n) (cond ((fx>= i n) nil) ((let ((c (at s i))) (not (or (and (fx>= c 48) (fx<= c 57)) (and (fx>= c 97) (fx<= c 122)) (and (fx>= c 65) (fx<= c 90))))) (if (map-has am (sub s 0 i)) t (__xam_derived s am (fx+ i 1) n))) (t (__xam_derived s am (fx+ i 1) n))))\n",
        __th_11
      );
      const __th_13 = cons(
        "(def __xam_ok_bi (sh) (and (fx> (len sh) 7) (string-eq-at sh 0 \"__xa_b_\") (let ((bn (sub sh 7 (len sh)))) (and (fx< (string-find bn \"|\" 0) 0) (fx>= (string-find \"|error|xa-try|read-file|mmap-file|write-file|append-file|bytes-write-file|sys-exec|proc-spawn|proc-write|proc-read-line|proc-wait|print|print-err|write-stdout|read-line|cli-args|sys-argv|sys-time-ns|sys-wall-seconds|sys-stat|sys-readdir|sys-lstat|sys-readlink|sys-getcwd|sys-mkdir|sys-rename|sys-unlink|make-pid|node-listen|node-connect|unix-listen|unix-accept|unix-connect|unix-read-line|unix-read-line-bounded|unix-write|unix-write-bounded|unix-close|shm-ring-attach|shm-ring-call|shm-ring-close|spawn|self|send|recv|recv-timeout|monitor|pmap|xa-write-elf-raw|xa-jit-call|xa-jit-sandbox|xa-jit-sandbox-stats|xa-jit-sandbox-isolated|\" (cat \"|\" (cat bn \"|\")) 0) 0)))))\n",
        __th_12
      );
      const __th_14 = cons(
        "(def __xam_tbl_map (tbl i mp) (let ((e (string-find tbl \"\\n\" (fx+ i 1)))) (if (fx< e 0) mp (let ((tb (string-find tbl \"\\t\" (fx+ i 1)))) (if (or (fx< tb 0) (fx> tb e)) (__xam_tbl_map tbl e mp) (let ((k (sub tbl (fx+ i 1) tb))) (__xam_tbl_map tbl e (if (map-has mp k) mp (map-put mp k (sub tbl (fx+ tb 1) e))))))))))\n",
        __th_13
      );
      const __th_15 = cons(
        "(def __xam_al_map (al mp) (if (null al) mp (__xam_al_map (cdr al) (if (map-has mp (car (car al))) mp (map-put mp (car (car al)) (cdr (car al)))))))\n",
        __th_14
      );
      const __th_16 = cons("(def __xam_map_lk (mp k) (if (map-has mp k) (map-get mp k) nil))\n", __th_15);
      const __th_17 = cons(
        "(def __xam_rmap (rl mp) (if (null rl) mp (__xam_rmap (cdr rl) (if (map-has mp (car (car rl))) mp (map-put mp (car (car rl)) (__xam_al_map (cdr (car rl)) (make-map)))))))\n",
        __th_16
      );
      const __th_18 = cons(
        "(def __xam_sym_in_l (stk target) (if (null stk) nil (let ((x (car stk)) (rem (cdr stk))) (cond ((symbolp x) (if (equal (string-downcase (str x)) target) t (__xam_sym_in_l rem target))) ((pairp x) (__xam_sym_in_l (cons (car x) (cons (cdr x) rem)) target)) ((vecp x) (__xam_sym_in_l (__xam_push_vec x 0 (len x) rem) target)) (t (__xam_sym_in_l rem target))))))\n",
        __th_17
      );
      const __th_19 = cons(
        "(def __xam_chk_out_l (stk args mid am hn gm) (if (null stk) gm (let ((x (car stk)) (rem (cdr stk))) (cond ((symbolp x) (let ((s (string-downcase (str x)))) (cond ((and (fx>= (len s) 5) (or (string-eq-at s 0 \"__xa_\") (and (fx>= (len s) 6) (string-eq-at s 0 \"__xam_\")))) (error (cat \"Macro output cannot emit internal symbol \" (str x)))) ((let ((pm (__xam_priv_mod s gm))) (and (not (null pm)) (not (equal pm (__xam_mac_mod hn gm))) (null (__xam_sym_in_l (list args) s)))) (let ((pm (__xam_priv_mod s gm))) (error (cat \"Module error: symbol \" (cat (sub s (fx+ (len pm) 1) (len s)) (cat \" is not exported by module \" pm)))))) ((and (fx>= (len s) 7) (string-eq-at s 0 \"__mg_\")) (let ((id (__xam_mgid_l s 5 (len s) 0))) (cond ((< id 0) (__xam_chk_out_l rem args mid am hn gm)) ((= id mid) (__xam_chk_out_l rem args mid am hn (map-put gm s mid))) (t (let ((am2 (if (numberp am) (__xam_ids_put (__xam_defids hn) (__xam_mg_collect (list args) (make-map))) am))) (cond ((map-has am2 s) (__xam_chk_out_l rem args mid am2 hn gm)) ((and (__xam_derived s am2 7 (len s)) (let ((ow (map-get gm s))) (or (null ow) (equal ow mid)))) (__xam_chk_out_l rem args mid am2 hn (map-put gm s mid))) (t (error (cat \"Macro output cannot emit reserved gensym symbol \" (str x)))))))))) (t (__xam_chk_out_l rem args mid am hn gm))))) ((pairp x) (if (and (symbolp (car x)) (let ((sh (string-downcase (str (car x))))) (or (equal sh \"__xa_vec_lit\") (__xam_ok_bi sh)))) (__xam_chk_out_l (cons (cdr x) rem) args mid am hn gm) (__xam_chk_out_l (cons (car x) (cons (cdr x) rem)) args mid am hn gm))) ((vecp x) (__xam_chk_out_l (__xam_push_vec x 0 (len x) rem) args mid am hn gm)) ((or (null x) (numberp x) (f64p x) (stringp x)) (__xam_chk_out_l rem args mid am hn gm)) (t (error (cat \"Macro output cannot contain a value with no source syntax: \" (format-sexp x))))))))\n",
        __th_18
      );
      const __th_20 = cons(
        "(def __xam_chk_out (ex args mid hn gm) (cons ex (__xam_chk_out_l (list ex) args mid 0 hn gm)))\n",
        __th_19
      );
      const __th_21 = cons(
        "(def __xam_has_loop (x rem) (cond ((pairp x) (let ((a (car x))) (cond ((pairp a) (__xam_has_loop a (cons (cdr x) rem))) ((and (symbolp a) (__xam_is (string-downcase (str a)))) t) (t (__xam_has_loop (cdr x) rem))))) ((and (symbolp x) (__xam_is (string-downcase (str x)))) t) ((null rem) nil) (t (__xam_has_loop (car rem) (cdr rem)))))\n",
        __th_20
      );
      const __th_22 = cons("(def __xam_has_mac (x) (__xam_has_loop x nil))\n", __th_21);
      const __th_23 = cons(
        "(def __xam_bind_one (p lex) (let ((s (if (pairp p) (car p) p))) (if (and (symbolp s) (not (null s))) (let ((sn (string-downcase (str s)))) (if (equal sn \"&rest\") lex (map-put lex sn t))) lex)))\n",
        __th_22
      );
      const __th_24 = cons(
        "(def __xam_bind_ps (ps lex) (if (null ps) lex (if (pairp ps) (__xam_bind_ps (cdr ps) (__xam_bind_one (car ps) lex)) (__xam_bind_one ps lex))))\n",
        __th_23
      );
      const __th_25 = cons(
        "(def __xam_push_all (xs stk) (cond ((null xs) stk) ((pairp xs) (__xam_push_all (cdr xs) (cons (car xs) stk))) (t (cons xs stk))))\n",
        __th_24
      );
      const __th_26 = cons(
        "(def __xam_pat_lex_l (stk lex) (if (null stk) lex (let ((p (car stk)) (rem (cdr stk))) (cond ((or (null p) (eq p t) (numberp p) (stringp p)) (__xam_pat_lex_l rem lex)) ((symbolp p) (let ((s (string-downcase (str p)))) (if (equal s \"_\") (__xam_pat_lex_l rem lex) (__xam_pat_lex_l rem (map-put lex s t))))) ((pairp p) (let ((hd (car p))) (cond ((and (symbolp hd) (or (equal (string-downcase (str hd)) \"quote\") (equal (string-downcase (str hd)) \"__xa_vec_lit\"))) (__xam_pat_lex_l rem lex)) ((and (symbolp hd) (equal (string-downcase (str hd)) \"record\")) (__xam_pat_lex_l (__xam_pat_rec (cdr p) rem) lex)) ((and (symbolp hd) (equal (str hd) \":\") (fx= (__xam_len p 0) 3)) (__xam_pat_lex_l (cons (nth 1 p) rem) lex)) (t (__xam_pat_lex_l (__xam_push_all (cdr p) rem) lex))))) (t (__xam_pat_lex_l rem lex))))))\n",
        __th_25
      );
      const __th_27 = cons(
        "(def __xam_pat_rec (its rem) (if (null (pairp its)) rem (let* ((it (car its)) (n (if (pairp it) (__xam_len it 0) 0))) (cond ((and (fx= n 1) (symbolp (car it))) (__xam_pat_rec (cdr its) (cons (string-to-symbol (string-downcase (let ((ks (str (car it)))) (if (and (> (len ks) 0) (fx= (at ks 0) 58)) (sub ks 1 (len ks)) ks)))) rem))) ((fx= n 2) (__xam_pat_rec (cdr its) (cons (nth 1 it) rem))) ((or (fx= n 3) (fx= n 4)) (__xam_pat_rec (cdr its) (cons (nth 2 it) rem))) (t (__xam_pat_rec (cdr its) rem))))))\n",
        __th_26
      );
      const __th_28 = cons(
        "(def __xam_ev_bs (bs lex mid tot acc) (if (null (pairp bs)) (list (reverse acc) lex mid tot) (let ((b (car bs))) (if (and (pairp b) (pairp (cdr b))) (let* ((r (__xam_ev (nth 1 b) lex 0 mid tot nil)) (x (if (pairp (car b)) (car (car b)) (car b))) (nlex (if (and (symbolp x) (not (null x))) (map-put lex (string-downcase (str x)) t) lex))) (__xam_ev_bs (cdr bs) nlex (nth 1 r) (nth 2 r) (cons (list (car b) (car r)) acc))) (__xam_ev_bs (cdr bs) lex mid tot (cons b acc))))))\n",
        __th_27
      );
      const __th_29 = cons(
        "(def __xam_ev_bf (hn hd args lex mid tot) (cond ((null (pairp (car args))) (list (cons hd args) mid tot)) ((or (equal hn \"if-some\") (equal hn \"when-some\")) (let* ((spec (car args)) (single (symbolp (car spec))) (r (__xam_ev_bs (if single (list spec) spec) lex mid tot nil)) (nspec (if single (car (car r)) (car r))) (nlex (nth 1 r)) (rest (cdr args))) (if (equal hn \"if-some\") (let* ((tr (if (pairp rest) (__xam_ev (car rest) nlex 0 (nth 2 r) (nth 3 r) nil) (list nil (nth 2 r) (nth 3 r)))) (er (if (pairp rest) (__xam_ev_list (cdr rest) lex (nth 1 tr) (nth 2 tr) nil) (list nil (nth 1 tr) (nth 2 tr))))) (list (cons hd (cons nspec (if (pairp rest) (cons (car tr) (car er)) rest))) (nth 1 er) (nth 2 er))) (let ((br (__xam_ev_list rest nlex (nth 2 r) (nth 3 r) nil))) (list (cons hd (cons nspec (car br))) (nth 1 br) (nth 2 br)))))) ((null (pairp (cdr args))) (list (cons hd args) mid tot)) (t (let* ((pdr (__xam_pd (car args) lex mid tot)) (pat (car pdr)) (nlex (__xam_pat_lex pat lex)) (er (__xam_ev (nth 1 args) lex 0 (nth 1 pdr) (nth 2 pdr) nil)) (rest (cdr (cdr args)))) (if (equal hn \"if-match\") (let* ((tr (if (pairp rest) (__xam_ev (car rest) nlex 0 (nth 1 er) (nth 2 er) nil) (list nil (nth 1 er) (nth 2 er)))) (el (if (pairp rest) (__xam_ev_list (cdr rest) lex (nth 1 tr) (nth 2 tr) nil) (list nil (nth 1 tr) (nth 2 tr))))) (list (cons hd (cons pat (cons (car er) (if (pairp rest) (cons (car tr) (car el)) rest)))) (nth 1 el) (nth 2 el))) (let ((br (__xam_ev_list rest nlex (nth 1 er) (nth 2 er) nil))) (list (cons hd (cons pat (cons (car er) (car br)))) (nth 1 br) (nth 2 br))))))))\n",
        __th_28
      );
      const __th_30 = cons(
        "(def __xam_pat_lex (pat lex) (if (and (symbolp pat) (equal (string-downcase (str pat)) \"else\")) lex (__xam_pat_lex_l (list pat) lex)))\n",
        __th_29
      );
      const __th_31 = cons(
        "(def __xam_pd (p lex mid tot) (cond ((null (pairp p)) (list p mid tot)) ((null (symbolp (car p))) (__xam_pd_l p lex mid tot nil)) ((or (equal (string-downcase (str (car p))) \"quote\") (equal (str (car p)) \"__xa_vec_lit\")) (list p mid tot)) ((equal (string-downcase (str (car p))) \"record\") (__xam_pd_it (cdr p) lex mid tot (list (car p)))) ((and (equal (str (car p)) \":\") (fx= (__xam_len p 0) 3)) (let ((r (__xam_pd (nth 1 p) lex mid tot))) (list (list (car p) (car r) (nth 2 p)) (nth 1 r) (nth 2 r)))) (t (__xam_pd_l p lex mid tot nil))))\n",
        __th_30
      );
      const __th_32 = cons(
        "(def __xam_pd_l (xs lex mid tot acc) (if (null (pairp xs)) (list (append (reverse acc) xs) mid tot) (let ((r (__xam_pd (car xs) lex mid tot))) (__xam_pd_l (cdr xs) lex (nth 1 r) (nth 2 r) (cons (car r) acc)))))\n",
        __th_31
      );
      const __th_33 = cons(
        "(def __xam_pd_it (its lex mid tot acc) (if (null (pairp its)) (list (append (reverse acc) its) mid tot) (let* ((it (car its)) (n (if (pairp it) (__xam_len it 0) 0))) (cond ((fx= n 4) (let ((r (__xam_ev (nth 3 it) lex 0 mid tot nil))) (__xam_pd_it (cdr its) lex (nth 1 r) (nth 2 r) (cons (list (nth 0 it) (nth 1 it) (nth 2 it) (car r)) acc)))) ((fx= n 3) (let ((r (__xam_pd (nth 2 it) lex mid tot))) (__xam_pd_it (cdr its) lex (nth 1 r) (nth 2 r) (cons (list (nth 0 it) (nth 1 it) (car r)) acc)))) ((fx= n 2) (let ((r (__xam_pd (nth 1 it) lex mid tot))) (__xam_pd_it (cdr its) lex (nth 1 r) (nth 2 r) (cons (list (nth 0 it) (car r)) acc)))) (t (__xam_pd_it (cdr its) lex mid tot (cons it acc)))))))\n",
        __th_32
      );
      const __th_34 = cons(
        "(def __xam_cap_p (x) (or (and (symbolp x) (fx> (len (str x)) 1) (fx= (at (str x) 0) 33)) (and (pairp x) (symbolp (car x)) (fx> (len (str (car x))) 1) (fx= (at (str (car x)) 0) 33))))\n",
        __th_33
      );
      const __th_35 = cons(
        "(def __xam_qq_vec (xs depth lex mid tot kstk) (if (null (pairp xs)) (__xam_co xs mid tot kstk) (__xam_qq_ev (car xs) depth lex mid tot (cons (list 17 (cdr xs) depth lex) kstk))))\n",
        __th_34
      );
      const __th_36 = cons(
        "(def __xam_qq_ev (form depth lex mid tot kstk) (if (null (pairp form)) (__xam_co form mid tot kstk) (let ((hd (car form)) (tl (cdr form))) (cond ((and (symbolp hd) (equal (string-downcase (str hd)) \"__xa_vec_lit\")) (__xam_qq_vec tl depth lex mid tot (cons (list 14 hd) kstk))) ((and (symbolp hd) (or (equal (string-downcase (str hd)) \"unquote\") (equal (string-downcase (str hd)) \"unquote-splicing\")) (pairp tl) (null (cdr tl))) (if (fx= depth 0) (__xam_ev (car tl) lex 0 mid tot (cons (list 15 hd) kstk)) (__xam_qq_ev (car tl) (fx- depth 1) lex mid tot (cons (list 15 hd) kstk)))) ((and (symbolp hd) (equal (string-downcase (str hd)) \"quasiquote\") (pairp tl) (null (cdr tl))) (__xam_qq_ev (car tl) (fx+ depth 1) lex mid tot (cons (list 15 hd) kstk))) (t (__xam_qq_ev hd depth lex mid tot (cons (list 13 tl depth lex) kstk)))))))\n",
        __th_35
      );
      const __th_37 = cons(
        "(def __xam_ev_list (xs lex mid tot kstk) (if (null xs) (__xam_co nil mid tot kstk) (__xam_ev (car xs) lex 0 mid tot (cons (list 0 nil (cdr xs) lex) kstk))))\n",
        __th_36
      );
      const __th_38 = cons(
        "(def __xam_ev_let_step (hd nd td body blex is-st olex mid tot kstk) (if (null td) (__xam_ev_list body blex mid tot (cons (list 1 (list hd (reverse nd))) kstk)) (let ((b0 (car td)) (nlex (if is-st blex olex))) (cond ((and (pairp b0) (fx= (__xam_len b0 0) 2)) (__xam_ev (nth 1 b0) nlex 0 mid tot (cons (list 2 hd nd (cdr td) body (car b0) (__xam_bind_one (car b0) blex) is-st olex) kstk))) ((and (pairp b0) (fx= (__xam_len b0 0) 1)) (__xam_ev_let_step hd (cons b0 nd) (cdr td) body (__xam_bind_one (car b0) blex) is-st olex mid tot kstk)) ((symbolp b0) (__xam_ev_let_step hd (cons b0 nd) (cdr td) body (__xam_bind_one b0 blex) is-st olex mid tot kstk)) (t (__xam_ev_list body blex mid tot (cons (list 1 (list hd (append (reverse nd) td))) kstk)))))))\n",
        __th_37
      );
      const __th_39 = cons(
        "(def __xam_ev_let (hd bnds body lex is-star mid tot kstk) (if (or (null bnds) (null (pairp bnds))) (__xam_ev_list body lex mid tot (cons (list 1 (list hd bnds)) kstk)) (__xam_ev_let_step hd nil bnds body lex is-star lex mid tot kstk)))\n",
        __th_38
      );
      const __th_40 = cons(
        "(def __xam_ev_cond (cls lex mid tot kstk) (if (null cls) (__xam_co nil mid tot kstk) (let ((cl (car cls))) (if (and (pairp cl) (fx>= (__xam_len cl 0) 1)) (__xam_ev_list cl lex mid tot (cons (list 5 nil (cdr cls) lex) kstk)) (__xam_co cls mid tot kstk)))))\n",
        __th_39
      );
      const __th_41 = cons(
        "(def __xam_ev_case (cls lex mid tot kstk) (if (null cls) (__xam_co nil mid tot kstk) (let ((cl (car cls))) (if (and (pairp cl) (fx>= (__xam_len cl 0) 1)) (__xam_ev_list (cdr cl) lex mid tot (cons (list 6 nil (cdr cls) (car cl) lex) kstk)) (__xam_co cls mid tot kstk)))))\n",
        __th_40
      );
      const __th_42 = cons(
        "(def __xam_ev_match_cl (cl done rest isrecv lex mid tot kstk) (if (or (null (pairp cl)) (fx< (__xam_len cl 0) 2)) (__xam_co cl mid tot (cons (list 16 done rest isrecv lex) kstk)) (let ((pat (car cl)) (crem (cdr cl))) (cond ((and isrecv (pairp pat) (symbolp (car pat)) (equal (string-downcase (str (car pat))) \":after\") (pairp (cdr pat))) (__xam_ev (nth 1 pat) lex 0 mid tot (cons (list 10 done rest (car pat) crem isrecv lex) kstk))) (t (let* ((pdr (__xam_pd pat lex mid tot)) (pat (car pdr)) (mid (nth 1 pdr)) (tot (nth 2 pdr)) (nlex (__xam_pat_lex pat lex))) (if (and (symbolp (car crem)) (equal (string-downcase (str (car crem))) \":when\") (pairp (cdr crem)) (pairp (cdr (cdr crem)))) (__xam_ev (nth 1 crem) nlex 0 mid tot (cons (list 8 done rest pat (car crem) (cdr (cdr crem)) isrecv lex nlex) kstk)) (__xam_ev_list crem nlex mid tot (cons (list 9 done rest pat nil isrecv lex) kstk)))))))))\n",
        __th_41
      );
      const __th_43 = cons(
        "(def __xam_ev_match (cls isrecv lex mid tot kstk) (if (null cls) (__xam_co nil mid tot kstk) (__xam_ev_match_cl (car cls) nil (cdr cls) isrecv lex mid tot kstk)))\n",
        __th_42
      );
      const __th_44 = cons(
        "(def __xam_ev_tstep (st done rest lex mid tot kstk) (if (and (pairp st) (fx>= (__xam_len st 0) 1)) (if (symbolp (car st)) (__xam_ev_list (cdr st) lex mid tot (cons (list 12 done rest (car st) t lex) kstk)) (__xam_ev_list st lex mid tot (cons (list 12 done rest nil nil lex) kstk))) (__xam_co st mid tot (cons (list 12 done rest nil nil lex) kstk))))\n",
        __th_43
      );
      const __th_45 = cons(
        "(def __xam_ev (expr lex step mid tot kstk) (cond ((null (pairp expr)) (__xam_co expr mid tot kstk)) ((and (fx= step 0) (null (__xam_has_mac expr))) (__xam_co expr mid tot kstk)) ((fx< (__xam_len expr 0) 0) (if (and (symbolp (car expr)) (__xam_is (string-downcase (str (car expr)))) (null (map-has lex (string-downcase (str (car expr)))))) (error (cat \"Malformed macro call: improper argument list in \" (str (car expr)))) (__xam_co expr mid tot kstk))) (t (let ((hd (car expr)) (args (cdr expr))) (if (null (symbolp hd)) (__xam_ev_list expr lex mid tot kstk) (let ((hn (string-downcase (str hd)))) (cond ((or (equal hn \"quote\") (equal hn \"__xa_vec_lit\")) (__xam_co expr mid tot kstk)) ((and (equal hn \"quasiquote\") (pairp args) (null (cdr args))) (__xam_qq_ev (car args) 0 lex mid tot (cons (list 15 hd) kstk))) ((and (__xam_is hn) (null (map-has lex hn))) (cond ((fx>= step 256) (error (cat \"Macro expansion depth limit exceeded in \" hn))) ((fx>= (car tot) 200000) (error \"Macro expansion count limit exceeded\")) (t (let ((cr (__xam_chk_out (__xam_call hn args mid) args mid hn (cdr tot)))) (__xam_ev (__xam_mres_out (car cr) hn lex (cdr cr)) lex (fx+ step 1) (+ mid 1) (cons (fx+ (car tot) 1) (cdr cr)) kstk))))) ((or (equal hn \"let\") (equal hn \"par-let\")) (if (pairp args) (__xam_ev_let hd (car args) (cdr args) lex nil mid tot kstk) (__xam_co expr mid tot kstk))) ((equal hn \"let*\") (if (pairp args) (__xam_ev_let hd (car args) (cdr args) lex t mid tot kstk) (__xam_co expr mid tot kstk))) ((or (equal hn \"bind\") (equal hn \"mv-let\")) (if (and (pairp args) (pairp (cdr args))) (__xam_ev (nth 1 args) lex 0 mid tot (cons (list 3 hd (car args) (cdr (cdr args)) (__xam_bind_ps (car args) lex)) kstk)) (__xam_co expr mid tot kstk))) ((equal hn \"lambda\") (if (pairp args) (let ((aft (cdr args)) (blex (__xam_bind_ps (car args) lex))) (if (and (pairp aft) (symbolp (car aft)) (equal (str (car aft)) \"->\") (pairp (cdr aft))) (__xam_ev_list (cdr (cdr aft)) blex mid tot (cons (list 1 (list hd (car args) (car aft) (nth 1 aft))) kstk)) (__xam_ev_list aft blex mid tot (cons (list 1 (list hd (car args))) kstk)))) (__xam_co expr mid tot kstk))) ((equal hn \"cond\") (__xam_ev_cond args lex mid tot (cons (list 1 (list hd)) kstk))) ((equal hn \"case\") (if (pairp args) (__xam_ev (car args) lex 0 mid tot (cons (list 4 hd (cdr args) lex) kstk)) (__xam_co expr mid tot kstk))) ((equal hn \"match\") (if (pairp args) (__xam_ev (car args) lex 0 mid tot (cons (list 7 hd (cdr args) lex) kstk)) (__xam_co expr mid tot kstk))) ((equal hn \"recv-match\") (__xam_ev_match args t lex mid tot (cons (list 1 (list hd)) kstk))) ((equal hn \"->>\") (if (pairp args) (__xam_ev (car args) lex 0 mid tot (cons (list 11 hd (cdr args) lex) kstk)) (__xam_co expr mid tot kstk))) ((and (pairp args) (or (equal hn \"if-some\") (equal hn \"when-some\") (equal hn \"if-match\") (equal hn \"when-match\"))) (let ((r (__xam_ev_bf hn hd args lex mid tot))) (__xam_co (car r) (nth 1 r) (nth 2 r) kstk))) (t (__xam_ev_list args lex mid tot (cons (list 1 (list hd)) kstk))))))))))\n",
        __th_44
      );
      const __th_46 = cons(
        "(def __xam_co (val mid tot kstk) (if (null kstk) (list val mid tot) (let* ((fr (car kstk)) (rem (cdr kstk)) (k (car fr))) (cond ((fx= k 0) (let ((nd (cons val (nth 1 fr))) (td (nth 2 fr))) (if (null td) (__xam_co (reverse nd) mid tot rem) (__xam_ev (car td) (nth 3 fr) 0 mid tot (cons (list 0 nd (cdr td) (nth 3 fr)) rem))))) ((fx= k 1) (__xam_co (append (nth 1 fr) val) mid tot rem)) ((fx= k 2) (__xam_ev_let_step (nth 1 fr) (cons (list (nth 5 fr) val) (nth 2 fr)) (nth 3 fr) (nth 4 fr) (nth 6 fr) (nth 7 fr) (nth 8 fr) mid tot rem)) ((fx= k 3) (__xam_ev_list (nth 3 fr) (nth 4 fr) mid tot (cons (list 1 (list (nth 1 fr) (nth 2 fr) val)) rem))) ((fx= k 4) (__xam_ev_case (nth 2 fr) (nth 3 fr) mid tot (cons (list 1 (list (nth 1 fr) val)) rem))) ((fx= k 5) (let ((nd (cons val (nth 1 fr))) (td (nth 2 fr))) (if (null td) (__xam_co (reverse nd) mid tot rem) (let ((cl (car td))) (if (and (pairp cl) (fx>= (__xam_len cl 0) 1)) (__xam_ev_list cl (nth 3 fr) mid tot (cons (list 5 nd (cdr td) (nth 3 fr)) rem)) (__xam_co (append (reverse nd) td) mid tot rem)))))) ((fx= k 6) (let ((nd (cons (cons (nth 3 fr) val) (nth 1 fr))) (td (nth 2 fr))) (if (null td) (__xam_co (reverse nd) mid tot rem) (let ((cl (car td))) (if (and (pairp cl) (fx>= (__xam_len cl 0) 1)) (__xam_ev_list (cdr cl) (nth 4 fr) mid tot (cons (list 6 nd (cdr td) (car cl) (nth 4 fr)) rem)) (__xam_co (append (reverse nd) td) mid tot rem)))))) ((fx= k 7) (__xam_ev_match (nth 2 fr) nil (nth 3 fr) mid tot (cons (list 1 (list (nth 1 fr) val)) rem))) ((fx= k 8) (__xam_ev_list (nth 5 fr) (nth 8 fr) mid tot (cons (list 9 (nth 1 fr) (nth 2 fr) (nth 3 fr) (list (nth 4 fr) val) (nth 6 fr) (nth 7 fr)) rem))) ((fx= k 9) (let* ((cl (cons (nth 3 fr) (append (nth 4 fr) val))) (nd (cons cl (nth 1 fr))) (td (nth 2 fr))) (if (null td) (__xam_co (reverse nd) mid tot rem) (__xam_ev_match_cl (car td) nd (cdr td) (nth 5 fr) (nth 6 fr) mid tot rem)))) ((fx= k 10) (__xam_ev_list (nth 4 fr) (nth 6 fr) mid tot (cons (list 9 (nth 1 fr) (nth 2 fr) (list (nth 3 fr) val) nil (nth 5 fr) (nth 6 fr)) rem))) ((fx= k 11) (let ((td (nth 2 fr))) (if (null td) (__xam_co (list (nth 1 fr) val) mid tot rem) (__xam_ev_tstep (car td) nil (cdr td) (nth 3 fr) mid tot (cons (list 1 (list (nth 1 fr) val)) rem))))) ((fx= k 12) (let* ((st (if (nth 4 fr) (cons (nth 3 fr) val) val)) (nd (cons st (nth 1 fr))) (td (nth 2 fr))) (if (null td) (__xam_co (reverse nd) mid tot rem) (__xam_ev_tstep (car td) nd (cdr td) (nth 5 fr) mid tot rem)))) ((fx= k 13) (__xam_qq_ev (nth 1 fr) (nth 2 fr) (nth 3 fr) mid tot (cons (list 14 val) rem))) ((fx= k 14) (__xam_co (cons (nth 1 fr) val) mid tot rem)) ((fx= k 15) (__xam_co (list (nth 1 fr) val) mid tot rem)) ((fx= k 17) (__xam_qq_vec (nth 1 fr) (nth 2 fr) (nth 3 fr) mid tot (cons (list 14 val) rem))) (t (let ((nd (cons val (nth 1 fr))) (td (nth 2 fr))) (if (null td) (__xam_co (reverse nd) mid tot rem) (__xam_ev_match_cl (car td) nd (cdr td) (nth 3 fr) (nth 4 fr) mid tot rem))))))))\n",
        __th_45
      );
      const __th_47 = cons(
        "(def __xam_exp_top_mac (f step mid tot lex) (if (and (pairp f) (symbolp (car f)) (__xam_is (string-downcase (str (car f))))) (cond ((fx< (__xam_len f 0) 0) (error (cat \"Malformed macro call: improper argument list in \" (str (car f))))) ((fx>= step 256) (error (cat \"Macro expansion depth limit exceeded in \" (str (car f))))) ((fx>= (car tot) 200000) (error \"Macro expansion count limit exceeded\")) (t (let* ((hn (string-downcase (str (car f)))) (cr (__xam_chk_out (__xam_call hn (cdr f) mid) (cdr f) mid hn (cdr tot)))) (__xam_exp_top_mac (__xam_mres_out (car cr) hn lex (cdr cr)) (fx+ step 1) (+ mid 1) (cons (fx+ (car tot) 1) (cdr cr)) lex)))) (list f mid tot)))\n",
        __th_46
      );
      const __th_48 = cons(
        "(def __xam_wrap_mtop_onto (own xs acc) (if (null xs) acc (__xam_wrap_mtop_onto own (cdr xs) (cons (list '__xa_mod_top own (car xs)) acc))))\n",
        __th_47
      );
      const __th_49 = cons(
        "(def __xam_exp_ps (ps lex mid tot acc) (if (null ps) (list (reverse acc) mid tot) (let ((p (car ps))) (if (and (pairp p) (fx= (__xam_len p 0) 3)) (let ((r (__xam_ev (nth 2 p) lex 0 mid tot nil))) (__xam_exp_ps (cdr ps) lex (nth 1 r) (nth 2 r) (cons (list (car p) (nth 1 p) (car r)) acc))) (__xam_exp_ps (cdr ps) lex mid tot (cons p acc))))))\n",
        __th_48
      );
      const __th_50 = cons(
        "(def __xam_has_res_l (stk) (if (null stk) nil (let ((x (car stk)) (rem (cdr stk))) (cond ((symbolp x) (if (equal (string-downcase (str x)) \"result\") t (__xam_has_res_l rem))) ((pairp x) (let ((hd (car x))) (if (and (symbolp hd) (or (equal (string-downcase (str hd)) \"quote\") (equal (string-downcase (str hd)) \"__xa_vec_lit\"))) (__xam_has_res_l rem) (__xam_has_res_l (cons (car x) (cons (cdr x) rem)))))) (t (__xam_has_res_l rem))))))\n",
        __th_49
      );
      const __th_51 = cons(
        "(def __xam_pred_head_p (p0) (and (pairp p0) (symbolp (car p0)) (let ((s (string-downcase (str (car p0))))) (or (equal s \"=\") (equal s \"<\") (equal s \">\") (equal s \"<=\") (equal s \">=\") (equal s \"fx=\") (equal s \"fx<\") (equal s \"fx>\") (equal s \"fx<=\") (equal s \"fx>=\") (equal s \"f64=\") (equal s \"f64<\") (equal s \"f64>\") (equal s \"f64<=\") (equal s \"f64>=\") (equal s \"and\") (equal s \"or\") (equal s \"not\") (equal s \"eq\") (equal s \"equal\") (equal s \"null\") (equal s \"pairp\") (equal s \"vecp\") (equal s \"pvecp\") (equal s \"mapp\") (equal s \"numberp\") (equal s \"stringp\") (equal s \"symbolp\") (equal s \"futurep\")))))\n",
        __th_50
      );
      const __th_52 = cons(
        "(def __xam_ret_ref_p (rt) (if (and (pairp rt) (fx= (__xam_len rt 0) 2) (pairp (nth 1 rt))) (let ((t0 (car rt)) (p0 (nth 1 rt))) (if (and (symbolp t0) (not (null t0))) (let ((ts (string-downcase (str t0)))) (cond ((or (equal ts \"values\") (equal ts \"fn\") (equal ts \"function\") (equal ts \"struct\") (equal ts \"?\") (equal ts \"tuple\") (equal ts \"record\") (equal ts \"!record\")) nil) ((or (equal ts \"list\") (equal ts \"vec\") (equal ts \"pvec\") (equal ts \"!vec\") (equal ts \"map\") (equal ts \"!map\") (equal ts \"pair\") (equal ts \"future\")) (or (__xam_has_res_l (list p0)) (__xam_pred_head_p p0))) (t t))) t)) nil))\n",
        __th_51
      );
      const __th_53 = cons(
        "(def __xam_exp_rest (rest lex mid tot) (cond ((and (pairp rest) (symbolp (car rest)) (equal (str (car rest)) \"->\") (pairp (cdr rest)) (pairp (cdr (cdr rest)))) (let* ((rt (nth 1 rest)) (aft (cdr (cdr rest))) (rt2 (if (__xam_ret_ref_p rt) (let ((r0 (__xam_ev (nth 1 rt) (map-put lex \"result\" t) 0 mid tot nil))) (list (list (car rt) (car r0)) (nth 1 r0) (nth 2 r0))) (list rt mid tot))) (rtv (car rt2)) (m1 (nth 1 rt2)) (t1 (nth 2 rt2))) (if (and (pairp aft) (__xam_cap_p (car aft)) (pairp (cdr aft))) (let ((r1 (__xam_ev_list (cdr aft) lex m1 t1 nil))) (list (cons (car rest) (cons rtv (cons (car aft) (car r1)))) (nth 1 r1) (nth 2 r1))) (let ((r1 (__xam_ev_list aft lex m1 t1 nil))) (list (cons (car rest) (cons rtv (car r1))) (nth 1 r1) (nth 2 r1)))))) ((and (pairp rest) (__xam_cap_p (car rest)) (pairp (cdr rest))) (let ((r1 (__xam_ev_list (cdr rest) lex mid tot nil))) (list (cons (car rest) (car r1)) (nth 1 r1) (nth 2 r1)))) (t (__xam_ev_list rest lex mid tot nil))))\n",
        __th_52
      );
      const __th_54 = cons(
        "(def __xam_tl (todo mid tot acc own) (if (null todo) (list (reverse acc) mid tot) (let ((f (car todo)) (rem (cdr todo))) (if (and (pairp f) (symbolp (car f))) (let ((hn (string-downcase (str (car f))))) (cond ((equal hn \"module\") (error \"Macro expansion cannot emit (module ...) declarations\")) ((equal hn \"import\") (error \"Macro expansion cannot emit (import ...) declarations\")) ((equal hn \"defmacro\") (if (and (pairp (cdr f)) (symbolp (nth 1 f)) (__xam_is (string-downcase (str (nth 1 f))))) (__xam_tl rem mid tot acc own) (if (and (__xam_has_mac f) (fx>= (__xam_len f 0) 4)) (let* ((lex (__xam_bind_ps (nth 2 f) (make-map))) (r (__xam_ev_list (cdr (cdr (cdr f))) lex mid tot nil))) (__xam_tl rem (nth 1 r) (nth 2 r) (cons (cons (car f) (cons (nth 1 f) (cons (nth 2 f) (car r)))) acc) own)) (__xam_tl rem mid tot (cons f acc) own)))) ((__xam_is hn) (let* ((r (__xam_exp_top_mac f 0 mid tot (__xam_ctx own))) (ef (car r)) (m1 (nth 1 r)) (t1 (nth 2 r))) (if (and (pairp ef) (symbolp (car ef)) (equal (string-downcase (str (car ef))) \"progn\") (fx>= (__xam_len ef 0) 1)) (__xam_tl (append (cdr ef) rem) m1 t1 acc own) (__xam_tl (cons ef rem) m1 t1 acc own)))) ((and (equal hn \"progn\") (fx>= (__xam_len f 0) 1)) (__xam_tl (append (cdr f) rem) mid tot acc own)) ((or (equal hn \"struct\") (equal hn \"defstruct\") (equal hn \"data\") (equal hn \"type\") (equal hn \"trait\") (equal hn \"export\") (equal hn \"extern-c\") (equal hn \"export-c\") (equal hn \"__xa_struct_meta\") (equal hn \"__xa_data_meta\") (equal hn \"__xa_mod_priv_meta\")) (__xam_tl rem mid tot (cons f acc) own)) ((null (__xam_has_mac f)) (__xam_tl rem mid tot (cons f acc) own)) ((and (equal hn \"impl\") (fx>= (__xam_len f 0) 2)) (let* ((r (__xam_tl (cdr (cdr f)) mid tot nil own))) (__xam_tl rem (nth 1 r) (nth 2 r) (cons (cons (car f) (cons (nth 1 f) (car r))) acc) own))) ((and (or (equal hn \"def\") (equal hn \"defun\") (equal hn \"def-\") (equal hn \"defun-local\")) (fx>= (__xam_len f 0) 4)) (let* ((ps (nth 2 f)) (lex (__xam_bind_ps ps (__xam_ctx (__xam_def_ctx own (nth 1 f))))) (pr (__xam_exp_ps ps lex mid tot nil)) (rr (__xam_exp_rest (cdr (cdr (cdr f))) lex (nth 1 pr) (nth 2 pr)))) (__xam_tl rem (nth 1 rr) (nth 2 rr) (cons (cons (car f) (cons (nth 1 f) (cons (car pr) (car rr)))) acc) own))) ((and (or (equal hn \"law\") (equal hn \"bidi-law\") (equal hn \"verify-theorem\")) (fx= (__xam_len f 0) 5)) (let* ((lex (__xam_bind_ps (nth 2 f) (__xam_ctx own))) (r1 (__xam_ev (nth 3 f) lex 0 mid tot nil)) (r2 (__xam_ev (nth 4 f) lex 0 (nth 1 r1) (nth 2 r1) nil))) (__xam_tl rem (nth 1 r2) (nth 2 r2) (cons (list (car f) (nth 1 f) (nth 2 f) (car r1) (car r2)) acc) own))) ((and (equal hn \"__xa_mod_top\") (fx= (__xam_len f 0) 3)) (let* ((own2 (nth 1 f)) (inn (nth 2 f)) (r (__xam_tl (list inn) mid tot nil own2))) (__xam_tl rem (nth 1 r) (nth 2 r) (__xam_wrap_mtop_onto own2 (car r) acc) own))) (t (let ((r (__xam_ev f (__xam_ctx own) 0 mid tot nil))) (__xam_tl rem (nth 1 r) (nth 2 r) (cons (car r) acc) own))))) (if (null (__xam_has_mac f)) (__xam_tl rem mid tot (cons f acc) own) (let ((r (__xam_ev f (__xam_ctx own) 0 mid tot nil))) (__xam_tl rem (nth 1 r) (nth 2 r) (cons (car r) acc) own)))))))\n",
        __th_53
      );
      const __th_55 = cons("(def __xam_top_loop (todo mid tot acc) (__xam_tl todo mid tot acc nil))\n", __th_54);
      const __th_56 = cons(
        "(def __xam_lsl (s i acc) (let ((j (string-find s \"/\" i))) (if (fx< j 0) acc (__xam_lsl s (fx+ j 1) j))))\n",
        __th_55
      );
      const __th_57 = cons(
        "(def __xam_def_ctx (own hdr) (if (not (null own)) own (let ((s (if (pairp hdr) (car hdr) hdr))) (if (or (null s) (null (symbolp s))) nil (let* ((nm (string-downcase (str s))) (i (__xam_lsl nm 0 -1))) (if (or (fx<= i 0) (fx= (string-find (cat nm \"/\") \"/\" (fx+ i 1)) (fx+ i 1)) (fx= (string-find nm \"__xam_\" 0) 0) (fx= (string-find nm \"__xa_mh_\" (fx+ i 1)) (fx+ i 1))) nil (sub nm 0 i)))))))\n",
        __th_56
      );
      const __th_58 = cons("(def __xam_ctx (m) (if (null m) (make-map) (map-put (make-map) 0 m)))\n", __th_57);
      const __th_59 = cons(
        "(def __xam_mrq (x stk mm) (cond ((pairp x) (let ((a (car x))) (cond ((pairp a) (__xam_mrq a (cons (cdr x) stk) mm)) ((and (symbolp a) (not (null a)) (not (null (__xam_mres_sym mm (string-downcase (str a)))))) t) (t (__xam_mrq (cdr x) stk mm))))) ((and (symbolp x) (not (null x)) (not (null (__xam_mres_sym mm (string-downcase (str x)))))) t) ((null stk) nil) (t (__xam_mrq (car stk) (cdr stk) mm))))\n",
        __th_58
      );
      const __th_60 = cons(
        "(def __xam_mres_out (ex hn lex gm) (let ((m (if (map-has lex 0) (map-get lex 0) nil))) (if (and (not (null m)) (equal m (__xam_mac_mod hn gm))) (let ((mm (__xam_mm m gm))) (if (__xam_mrq ex nil mm) (__xam_mr ex lex mm) ex)) ex)))\n",
        __th_59
      );
      const __th_61 = cons(
        "(def __xam_mr_sym (s sc m) (if (null s) s (let ((nm (string-downcase (str s)))) (if (map-has sc nm) s (let ((q (__xam_mres_sym m nm))) (if (null q) s q))))))\n",
        __th_60
      );
      const __th_62 = cons(
        "(def __xam_mr_opq (hn) (or (equal hn \"quote\") (equal hn \"__xa_vec_lit\") (equal hn \"unquote\") (equal hn \"unquote-splicing\") (equal hn \"struct\") (equal hn \"defstruct\") (equal hn \"data\") (equal hn \"type\") (equal hn \"trait\") (equal hn \"impl\") (equal hn \"defmacro\") (equal hn \"module\") (equal hn \"import\") (equal hn \"export\") (equal hn \"export-c\") (equal hn \"extern-c\") (equal hn \"law\") (equal hn \"bidi-law\") (equal hn \"verify-theorem\") (and (fx= (string-find hn \"__xa_\" 0) 0) (fx>= (string-find hn \"meta\" 0) 0))))\n",
        __th_61
      );
      const __th_63 = cons(
        "(def __xam_mr_spf (hn) (or (equal hn \"if\") (equal hn \"and\") (equal hn \"or\") (equal hn \"progn\") (equal hn \"values\") (equal hn \"with-arena\") (equal hn \"catch-return\") (equal hn \"return-val\") (equal hn \"future\") (equal hn \"->>\") (equal hn \"__xa_while\") (equal hn \"__xa_setq\")))\n",
        __th_62
      );
      const __th_64 = cons(
        "(def __xam_mr_ctr (hn) (or (equal hn \"requires\") (equal hn \"ensures\") (equal hn \"decreases\")))\n",
        __th_63
      );
      const __th_65 = cons(
        "(def __xam_mr_revon (racc tl) (if (null racc) tl (__xam_mr_revon (cdr racc) (cons (car racc) tl))))\n",
        __th_64
      );
      const __th_66 = cons(
        "(def __xam_mr_xr (rxs sc wk) (if (null rxs) wk (__xam_mr_xr (cdr rxs) sc (cons (list 0 (car rxs) sc) wk))))\n",
        __th_65
      );
      const __th_67 = cons("(def __xam_mr_xs (xs sc wk) (__xam_mr_xr (reverse xs) sc wk))\n", __th_66);
      const __th_68 = cons(
        "(def __xam_mr_pop (n vs acc) (if (fx<= n 0) (cons acc vs) (__xam_mr_pop (fx- n 1) (cdr vs) (cons (car vs) acc))))\n",
        __th_67
      );
      const __th_69 = cons(
        "(def __xam_mr_pr (rps psc wk) (if (null rps) wk (let ((p (car rps))) (__xam_mr_pr (cdr rps) psc (if (and (pairp p) (pairp (cdr p)) (pairp (cdr (cdr p)))) (cons (list 1 (car p)) (cons (list 1 (nth 1 p)) (cons (list 0 (nth 2 p) psc) (cons (list 1 (cdr (cdr (cdr p)))) (cons (list 4) (cons (list 4) (cons (list 4) wk))))))) (cons (list 1 p) wk))))))\n",
        __th_68
      );
      const __th_70 = cons(
        "(def __xam_mr_ps (ps psc wk) (if (fx< (__xam_len ps 0) 0) (cons (list 1 ps) wk) (__xam_mr_pr (reverse ps) psc (cons (list 2 (__xam_len ps 0) nil) wk))))\n",
        __th_69
      );
      const __th_71 = cons(
        "(def __xam_mr_rt (rt psc wk) (if (__xam_ret_ref_p rt) (cons (list 1 (car rt)) (cons (list 0 (nth 1 rt) (map-put psc \"result\" t)) (cons (list 2 2 nil) wk))) (cons (list 1 rt) wk)))\n",
        __th_70
      );
      const __th_72 = cons(
        "(def __xam_mr_cb (xs psc racc wk) (if (and (pairp xs) (pairp (cdr xs)) (pairp (car xs)) (symbolp (car (car xs))) (fx>= (__xam_len (car xs) 0) 1) (__xam_mr_ctr (string-downcase (str (car (car xs)))))) (__xam_mr_cb (cdr xs) psc (cons (list 6 (car xs) (if (equal (string-downcase (str (car (car xs)))) \"ensures\") (map-put psc \"result\" t) psc)) racc) wk) (__xam_mr_revon racc (__xam_mr_xs xs psc wk))))\n",
        __th_71
      );
      const __th_73 = cons(
        "(def __xam_mr_def (x sc wk) (if (fx< (__xam_len x 0) 3) (cons (list 1 x) wk) (let* ((ps (nth 2 x)) (psc (__xam_bind_ps ps sc)) (rest (cdr (cdr (cdr x)))) (hasr (and (pairp rest) (symbolp (car rest)) (equal (str (car rest)) \"->\") (pairp (cdr rest)) (pairp (cdr (cdr rest))))) (aft (if hasr (cdr (cdr rest)) rest)) (hasc (and (pairp aft) (__xam_cap_p (car aft)) (pairp (cdr aft)))) (tl (__xam_mr_cb (if hasc (cdr aft) aft) psc nil (cons (list 2 (__xam_len x 0) nil) wk))) (tl2 (if hasc (cons (list 1 (car aft)) tl) tl)) (tl3 (if hasr (cons (list 1 (car rest)) (__xam_mr_rt (nth 1 rest) psc tl2)) tl2))) (cons (list 1 (car x)) (cons (list 1 (nth 1 x)) (__xam_mr_ps ps psc tl3))))))\n",
        __th_72
      );
      const __th_74 = cons(
        "(def __xam_mr_lam (x sc wk) (if (fx< (__xam_len x 0) 2) (cons (list 1 x) wk) (let* ((ps (nth 1 x)) (psc (__xam_bind_ps ps sc)) (aft (cdr (cdr x))) (hasr (and (pairp aft) (symbolp (car aft)) (equal (str (car aft)) \"->\") (pairp (cdr aft)))) (tl (__xam_mr_xs (if hasr (cdr (cdr aft)) aft) psc (cons (list 2 (__xam_len x 0) nil) wk))) (tl2 (if hasr (cons (list 1 (car aft)) (cons (list 1 (nth 1 aft)) tl)) tl))) (cons (list 1 (car x)) (__xam_mr_ps ps psc tl2)))))\n",
        __th_73
      );
      const __th_75 = cons(
        "(def __xam_mr_bn (bs osc isstar nsc racc nb x wk) (if (null bs) (__xam_mr_revon racc (cons (list 2 nb nil) (__xam_mr_xs (cdr (cdr x)) nsc (cons (list 2 (__xam_len x 0) nil) wk)))) (let ((b (car bs))) (if (and (pairp b) (fx= (__xam_len b 0) 2)) (__xam_mr_bn (cdr bs) osc isstar (__xam_bind_one (car b) nsc) (cons (list 2 2 nil) (cons (list 0 (nth 1 b) (if isstar nsc osc)) (cons (list 1 (car b)) racc))) (fx+ nb 1) x wk) (__xam_mr_bn (cdr bs) osc isstar (__xam_bind_one b nsc) (cons (list 1 b) racc) (fx+ nb 1) x wk)))))\n",
        __th_74
      );
      const __th_76 = cons(
        "(def __xam_mr_let (x isstar sc wk) (if (or (fx< (__xam_len x 0) 2) (fx< (__xam_len (nth 1 x) 0) 0)) (cons (list 1 x) wk) (__xam_mr_bn (nth 1 x) sc isstar sc (list (list 1 (car x))) 0 x wk)))\n",
        __th_75
      );
      const __th_77 = cons(
        "(def __xam_mr_aft_p (pat) (and (pairp pat) (symbolp (car pat)) (not (null (car pat))) (equal (string-downcase (str (car pat))) \":after\") (pairp (cdr pat))))\n",
        __th_76
      );
      const __th_78 = cons(
        "(def __xam_mr_cl (cl sc mode wk) (cond ((fx< (__xam_len cl 0) 1) (cons (list 1 cl) wk)) ((fx= mode 0) (cons (list 5 cl sc) wk)) ((fx= mode 1) (cons (list 1 (car cl)) (__xam_mr_xs (cdr cl) sc (cons (list 2 (__xam_len cl 0) nil) wk)))) ((and (fx= mode 3) (__xam_mr_aft_p (car cl))) (cons (list 1 (car (car cl))) (cons (list 0 (nth 1 (car cl)) sc) (cons (list 1 (cdr (cdr (car cl)))) (cons (list 4) (cons (list 4) (__xam_mr_xs (cdr cl) sc (cons (list 2 (__xam_len cl 0) nil) wk)))))))) (t (cons (list 1 (car cl)) (__xam_mr_xs (cdr cl) (__xam_pat_lex (car cl) sc) (cons (list 2 (__xam_len cl 0) nil) wk))))))\n",
        __th_77
      );
      const __th_79 = cons(
        "(def __xam_mr_clr (rcls sc mode wk) (if (null rcls) wk (__xam_mr_clr (cdr rcls) sc mode (__xam_mr_cl (car rcls) sc mode wk))))\n",
        __th_78
      );
      const __th_80 = cons(
        "(def __xam_mr_sbn (bs osc nsc racc nb rest isif lenx wk) (if (null bs) (__xam_mr_revon racc (cons (list 2 nb nil) (if (and isif (pairp rest)) (cons (list 0 (car rest) nsc) (__xam_mr_xs (cdr rest) osc (cons (list 2 lenx nil) wk))) (__xam_mr_xs rest nsc (cons (list 2 lenx nil) wk))))) (let ((b (car bs))) (if (and (pairp b) (fx= (__xam_len b 0) 2)) (__xam_mr_sbn (cdr bs) osc (__xam_bind_one (car b) nsc) (cons (list 2 2 nil) (cons (list 0 (nth 1 b) nsc) (cons (list 1 (car b)) racc))) (fx+ nb 1) rest isif lenx wk) (__xam_mr_sbn (cdr bs) osc (__xam_bind_one b nsc) (cons (list 1 b) racc) (fx+ nb 1) rest isif lenx wk)))))\n",
        __th_79
      );
      const __th_81 = cons(
        "(def __xam_mr_some (x isif sc wk) (let ((lx (__xam_len x 0))) (if (or (fx< lx 3) (null (pairp (nth 1 x)))) (cons (list 1 x) wk) (let ((sp (nth 1 x)) (rest (cdr (cdr x)))) (cond ((and (symbolp (car sp)) (fx= (__xam_len sp 0) 2)) (let ((bsc (__xam_bind_one (car sp) sc))) (cons (list 1 (car x)) (cons (list 1 (car sp)) (cons (list 0 (nth 1 sp) sc) (cons (list 2 2 nil) (if (and isif (pairp rest)) (cons (list 0 (car rest) bsc) (__xam_mr_xs (cdr rest) sc (cons (list 2 lx nil) wk))) (__xam_mr_xs rest bsc (cons (list 2 lx nil) wk))))))))) ((fx>= (__xam_len sp 0) 0) (__xam_mr_sbn sp sc sc (list (list 1 (car x))) 0 rest isif lx wk)) (t (cons (list 1 x) wk)))))))\n",
        __th_80
      );
      const __th_82 = cons(
        "(def __xam_mr_ifm (x isif sc wk) (let ((lx (__xam_len x 0))) (if (fx< lx 4) (cons (list 1 x) wk) (let* ((pat (nth 1 x)) (psc (__xam_pat_lex pat sc)) (rest (cdr (cdr (cdr x))))) (cons (list 1 (car x)) (cons (list 1 pat) (cons (list 0 (nth 2 x) sc) (if (and isif (pairp rest)) (cons (list 0 (car rest) psc) (__xam_mr_xs (cdr rest) sc (cons (list 2 lx nil) wk))) (__xam_mr_xs rest psc (cons (list 2 lx nil) wk))))))))))\n",
        __th_81
      );
      const __th_83 = cons(
        "(def __xam_mr_form (x hn sc wk) (cond ((__xam_mr_opq hn) (cons (list 1 x) wk)) ((equal hn \"quasiquote\") (if (fx= (__xam_len x 0) 2) (cons (list 1 (car x)) (cons (list 3 (nth 1 x) 0 sc) (cons (list 2 2 nil) wk))) (cons (list 1 x) wk))) ((or (equal hn \"let\") (equal hn \"let*\") (equal hn \"par-let\")) (__xam_mr_let x (equal hn \"let*\") sc wk)) ((equal hn \"lambda\") (__xam_mr_lam x sc wk)) ((or (equal hn \"bind\") (equal hn \"mv-let\")) (if (fx>= (__xam_len x 0) 3) (cons (list 1 (car x)) (cons (list 1 (nth 1 x)) (cons (list 0 (nth 2 x) sc) (__xam_mr_xs (cdr (cdr (cdr x))) (__xam_bind_ps (nth 1 x) sc) (cons (list 2 (__xam_len x 0) nil) wk))))) (cons (list 1 x) wk))) ((or (equal hn \"if-some\") (equal hn \"when-some\")) (__xam_mr_some x (equal hn \"if-some\") sc wk)) ((or (equal hn \"if-match\") (equal hn \"when-match\")) (__xam_mr_ifm x (equal hn \"if-match\") sc wk)) ((or (equal hn \"def\") (equal hn \"defun\") (equal hn \"def-\") (equal hn \"defun-local\")) (__xam_mr_def x sc wk)) ((equal hn \"cond\") (cons (list 1 (car x)) (__xam_mr_clr (reverse (cdr x)) sc 0 (cons (list 2 (__xam_len x 0) nil) wk)))) ((or (equal hn \"case\") (equal hn \"match\")) (if (fx>= (__xam_len x 0) 2) (cons (list 1 (car x)) (cons (list 0 (nth 1 x) sc) (__xam_mr_clr (reverse (cdr (cdr x))) sc (if (equal hn \"case\") 1 2) (cons (list 2 (__xam_len x 0) nil) wk)))) (cons (list 1 x) wk))) ((equal hn \"recv-match\") (cons (list 1 (car x)) (__xam_mr_clr (reverse (cdr x)) sc 3 (cons (list 2 (__xam_len x 0) nil) wk)))) ((__xam_mr_spf hn) (cons (list 6 x sc) wk)) (t (cons (list 5 x sc) wk))))\n",
        __th_82
      );
      const __th_84 = cons(
        "(def __xam_mr_ex (x sc m wk) (cond ((symbolp x) (cons (list 1 (__xam_mr_sym x sc m)) wk)) ((or (null (pairp x)) (fx< (__xam_len x 0) 0)) (cons (list 1 x) wk)) ((or (null (car x)) (null (symbolp (car x)))) (cons (list 5 x sc) wk)) (t (__xam_mr_form x (string-downcase (str (car x))) sc wk))))\n",
        __th_83
      );
      const __th_85 = cons(
        "(def __xam_mr_qq (q d sc wk) (if (null (pairp q)) (cons (list 1 q) wk) (let* ((hd (car q)) (hn (if (and (symbolp hd) (not (null hd))) (string-downcase (str hd)) \"\")) (one (and (pairp (cdr q)) (null (cdr (cdr q)))))) (cond ((and one (or (equal hn \"unquote\") (equal hn \"unquote-splicing\"))) (cons (list 1 hd) (cons (if (fx= d 0) (list 0 (nth 1 q) sc) (list 3 (nth 1 q) (fx- d 1) sc)) (cons (list 2 2 nil) wk)))) ((and one (equal hn \"quasiquote\")) (cons (list 1 hd) (cons (list 3 (nth 1 q) (fx+ d 1) sc) (cons (list 2 2 nil) wk)))) (t (cons (list 3 hd d sc) (cons (list 3 (cdr q) d sc) (cons (list 4) wk))))))))\n",
        __th_84
      );
      const __th_86 = cons(
        "(def __xam_mr_run (wk vs m) (if (null wk) (car vs) (let* ((it (car wk)) (rem (cdr wk)) (k (car it))) (cond ((fx= k 0) (__xam_mr_run (__xam_mr_ex (nth 1 it) (nth 2 it) m rem) vs m)) ((fx= k 1) (__xam_mr_run rem (cons (nth 1 it) vs) m)) ((fx= k 2) (__xam_mr_run rem (__xam_mr_pop (nth 1 it) vs (nth 2 it)) m)) ((fx= k 3) (__xam_mr_run (__xam_mr_qq (nth 1 it) (nth 2 it) (nth 3 it) rem) vs m)) ((fx= k 4) (__xam_mr_run rem (cons (cons (car (cdr vs)) (car vs)) (cdr (cdr vs))) m)) ((fx= k 5) (__xam_mr_run (__xam_mr_xs (nth 1 it) (nth 2 it) (cons (list 2 (__xam_len (nth 1 it) 0) nil) rem)) vs m)) (t (__xam_mr_run (cons (list 1 (car (nth 1 it))) (__xam_mr_xs (cdr (nth 1 it)) (nth 2 it) (cons (list 2 (__xam_len (nth 1 it) 0) nil) rem))) vs m))))))\n",
        __th_85
      );
      const __th_87 = cons("(def __xam_mr (x sc m) (__xam_mr_run (list (list 0 x sc)) nil m))\n", __th_86);
      const __th_88 = cons(
        "(def __xam_expand_batch_l (pairs mid tot acc) (if (null pairs) (list (reverse acc) mid (car tot)) (let* ((p (car pairs)) (r (__xam_top_loop (list (cdr p)) mid tot nil))) (__xam_expand_batch_l (cdr pairs) (nth 1 r) (nth 2 r) (cons (cons (car p) (car r)) acc)))))\n",
        __th_87
      );
      const __th_89 = cons(
        "(def __xam_expand_batch (pairs start-id start-tot seed-mgs) (__xam_expand_batch_l pairs start-id (cons start-tot (__xam_gm0 (__xam_ids_put seed-mgs (__xam_mg_collect (list pairs) (make-map))))) nil))\n",
        __th_88
      );
      const __th_90 = cons(
        "(def __xam_flat_l (stk out) (if (null stk) out (let ((x (car stk)) (rem (cdr stk))) (cond ((pairp x) (__xam_flat_l (cons (cdr x) (cons (car x) rem)) (cons 0 out))) ((vecp x) (__xam_flat_l (__xam_push_vec x 0 (len x) rem) (cons (fx+ (len x) 1) out))) (t (__xam_flat_l rem (cons (list x) out)))))))\n",
        __th_89
      );
      return cons(
        "(def __xam_expand_batch_flat (pairs start-id start-tot seed-mgs) (let ((r (__xam_expand_batch pairs start-id start-tot seed-mgs))) (list (__xam_flat_l (list (car r)) nil) (nth 1 r) (nth 2 r))))\n",
        __th_90
      );
    })()
  );
}

/** True when the bytes of `s` from `i` to `n` are all ASCII digits. */
export function xaUmacDigitsP(s: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else if (((al_at(s, i) >= 48n) && (al_at(s, i) <= 57n))) {
    return xaUmacDigitsP(s, al_wrap((i + 1n)), n);
  } else {
    return null;
  }
}

/** True for `__xam_m<digits>`, the name of a compiled user macro (xa-umac-compile-one). */
export function xaUmacMacFnNameP(nm: unknown): unknown {
  return (
    (al_len(nm) > 7n)
      ? (al_equal(al_sub(nm, 0n, 7n), "__xam_m") ? xaUmacDigitsP(nm, 7n, al_len(nm)) : null)
      : null
  );
}

/** True when `x` is a proper list headed by the symbol named `name` (lowercase). */
export function xaUmacShdHeadP(x: unknown, name: unknown): unknown {
  return (
    pairp(x)
      ? (
        symbolp(head(x))
          ? (
            (!(head(x) === null))
              ? (al_truthy(xaProperListP(x)) ? al_equal(stringDowncase(al_str(head(x))), name) : null)
              : null
          )
          : null
      )
      : null
  );
}

/** True when `ps` is a proper list of symbols (a parameter list). */
export function xaUmacShdSymsP(ps: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if ((pairp(ps) && symbolp(head(ps)))) {
    return xaUmacShdSymsP(tail(ps));
  } else {
    return null;
  }
}

/** Add the lowercase names of the symbols of the list `ps` to the set `bnd`. */
export function xaUmacShdBind(ps: unknown, bnd: unknown): unknown {
  if ((pairp(ps) === null)) {
    return bnd;
  } else if ((symbolp(head(ps)) && (!(head(ps) === null)))) {
    return xaUmacShdBind(tail(ps), xaAvlPut(stringDowncase(al_str(head(ps))), true, bnd));
  } else {
    return xaUmacShdBind(tail(ps), bnd);
  }
}

/** Add the lowercase binder names of the `(name init)` bindings `bs` to the set `bnd`. */
export function xaUmacShdBindBs(bs: unknown, bnd: unknown): unknown {
  if ((bs === null)) {
    return bnd;
  } else {
    return xaUmacShdBindBs(tail(bs), xaUmacShdBind([head(head(bs))], bnd));
  }
}

/** True when `bs` is a proper list of `(name init)` bindings. */
export function xaUmacShdBndsOkP(bs: unknown): unknown {
  if ((bs === null)) {
    return true;
  } else if ((pairp(bs) &&
    pairp(head(bs)) &&
    al_truthy(xaProperListP(head(bs))) &&
    (xaListLen(head(bs)) === 2n) &&
    symbolp(head(head(bs))) &&
    (!(head(head(bs)) === null)))) {
    return xaUmacShdBndsOkP(tail(bs));
  } else {
    return null;
  }
}

/** True when every clause of `cls` is a proper list of at least one form. */
export function xaUmacShdClsOkP(cls: unknown): unknown {
  if ((cls === null)) {
    return true;
  } else if ((pairp(cls) && pairp(head(cls)) && al_truthy(xaProperListP(head(cls))))) {
    return xaUmacShdClsOkP(tail(cls));
  } else {
    return null;
  }
}

/** Reverse the list `racc` onto `tl`. */
export function xaUmacShdRevon(racc: unknown, tl: unknown): unknown {
  if ((racc === null)) {
    return tl;
  } else {
    return xaUmacShdRevon(tail(racc), cons(head(racc), tl));
  }
}

/** The `(0 x bnd)` work items of the expressions `xs`, in order, before `tail` (see xa-umac-shd-run). */
export function xaUmacShdSeq(xs: unknown, bnd: unknown, tail_2: unknown): unknown {
  if ((xs === null)) {
    return tail_2;
  } else {
    return xaUmacShdRevon(xaUmacShdSeqRev(xs, bnd, null), tail_2);
  }
}

/** The `(0 x bnd)` work items of `xs` in reverse order. */
export function xaUmacShdSeqRev(xs: unknown, bnd: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaUmacShdSeqRev(tail(xs), bnd, cons([0n, head(xs), bnd], acc));
  }
}

/**
 * Work items rebuilding the `(name init)` bindings `bs` before `tail`: each initializer sees `bnd` plus, when `star`
 * (`let*`), the earlier binders.
 */
export function xaUmacShdBwk(bs: unknown, star: unknown, bnd: unknown, racc: unknown, tail_2: unknown): unknown {
  if ((bs === null)) {
    return xaUmacShdRevon(racc, tail_2);
  } else {
    const b = head(bs);
    return xaUmacShdBwk(tail(bs), star, (al_truthy(star) ? xaUmacShdBind([head(b)], bnd) : bnd), cons([2n, 2n], cons([0n, nth(1n, b), bnd], cons([1n, head(b)], racc))), tail_2);
  }
}

/**
 * Work items rebuilding the clauses `cls` (all proper lists) before `tail`; with `keyed` (`case`) a clause's first
 * element is data.
 */
export function xaUmacShdCls(rcls: unknown, keyed: unknown, bnd: unknown, tail_2: unknown): unknown {
  if ((rcls === null)) {
    return tail_2;
  } else {
    const cl = head(rcls);
    return xaUmacShdCls(tail(rcls), keyed, bnd, (
      al_truthy(keyed)
        ? cons([1n, head(cl)], xaUmacShdSeq(tail(cl), bnd, cons([2n, xaListLen(cl)], tail_2)))
        : xaUmacShdSeq(cl, bnd, cons([2n, xaListLen(cl)], tail_2))
    ));
  }
}

/**
 * Queue the rewrite of expression `x` (local names `bnd` bound) onto `wk`. Calls of builtins, `__xam_` functions and
 * `__xa_b_` aliases and the forms `if`/`and`/`or`/`when`/`unless`/`progn`, `let`/`let*`/`par-let` with `(name init)`
 * bindings, `lambda` with a plain parameter list, `cond` and `case` are rewritten; a shadowed builtin head that no
 * local binds becomes its alias. Every other form is kept as written.
 */
export function xaUmacShdEx(x: unknown, bnd: unknown, snames: unknown, wk: unknown): unknown {
  if (((pairp(x) === null) ||
    (symbolp(head(x)) === null) ||
    (head(x) === null) ||
    (xaProperListP(x) === null))) {
    return cons([1n, x], wk);
  } else {
    const hn = stringDowncase(al_str(head(x)));
    const n = xaListLen(x);
    if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let"))) {
      if (((n >= 2n) && al_truthy(xaUmacShdBndsOkP(nth(1n, x))))) {
        return cons(
          [1n, head(x)],
          xaUmacShdBwk(nth(1n, x), al_equal(hn, "let*"), bnd, null, cons(
            [2n, xaListLen(nth(1n, x))],
            xaUmacShdSeq(tail(tail(x)), xaUmacShdBindBs(nth(1n, x), bnd), cons([2n, n], wk))
          ))
        );
      } else {
        return cons([1n, x], wk);
      }
    } else if (al_equal(hn, "lambda")) {
      if (((n >= 2n) &&
        al_truthy(xaUmacShdSymsP(nth(1n, x))) &&
        (!((n >= 3n) && symbolp(nth(2n, x)) && al_equal(al_str(nth(2n, x)), "->"))))) {
        return cons(
          [1n, head(x)],
          cons(
            [1n, nth(1n, x)],
            xaUmacShdSeq(tail(tail(x)), xaUmacShdBind(nth(1n, x), bnd), cons([2n, n], wk))
          )
        );
      } else {
        return cons([1n, x], wk);
      }
    } else if (al_equal(hn, "cond")) {
      if (al_truthy(xaUmacShdClsOkP(tail(x)))) {
        return cons([1n, head(x)], xaUmacShdCls(reverse(tail(x)), null, bnd, cons([2n, n], wk)));
      } else {
        return cons([1n, x], wk);
      }
    } else if (al_equal(hn, "case")) {
      if (((n >= 2n) && al_truthy(xaUmacShdClsOkP(tail(tail(x)))))) {
        return cons(
          [1n, head(x)],
          cons([0n, nth(1n, x), bnd], xaUmacShdCls(reverse(tail(tail(x))), true, bnd, cons([2n, n], wk)))
        );
      } else {
        return cons([1n, x], wk);
      }
    } else if ((al_equal(hn, "if") ||
      al_equal(hn, "and") ||
      al_equal(hn, "or") ||
      al_equal(hn, "when") ||
      al_equal(hn, "unless") ||
      al_equal(hn, "progn") ||
      al_truthy(xaUmacXamPfxP(hn)) ||
      al_truthy(xaBiAliasP(hn)) ||
      (!(xaBuiltinInfo(hn) === null)))) {
      return cons(
        [
          1n,
          (
            (al_truthy(xaStrInListP(hn, snames)) && (xaAvlGet(hn, bnd) === null))
              ? stringToSymbol(("__xa_b_" + hn))
              : head(x)
          )
        ],
        xaUmacShdSeq(tail(x), bnd, cons([2n, n], wk))
      );
    } else {
      return cons([1n, x], wk);
    }
  }
}

/**
 * Explicit-stack engine of xa-umac-shield-forms: work item `(0 x bnd)` rewrites expression `x`, `(1 v)` pushes `v` and
 * `(2 n)` pops the last `n` values into one list; returns the final value.
 */
export function xaUmacShdRun(wk: unknown, vs: unknown, snames: unknown): unknown {
  if ((wk === null)) {
    return head(vs);
  } else {
    const it = head(wk);
    const k = head(it);
    if ((k === 0n)) {
      return xaUmacShdRun(xaUmacShdEx(nth(1n, it), nth(2n, it), snames, tail(wk)), vs, snames);
    } else if ((k === 1n)) {
      return xaUmacShdRun(tail(wk), cons(nth(1n, it), vs), snames);
    } else {
      const pk = xaUmacUnflatPop(nth(1n, it), vs, null);
      return xaUmacShdRun(tail(wk), cons(head(pk), tail(pk)), snames);
    }
  }
}

/** The shielded expressions `xs` (local names `bnd` bound). */
export function xaUmacShdExprs(xs: unknown, bnd: unknown, snames: unknown): unknown {
  return xaUmacShdRun(xaUmacShdSeq(xs, bnd, [[2n, xaListLen(xs)]]), null, snames);
}

/**
 * True when `bs` are the argument bindings of xa-umac-build-bnds: `(name (nth K __xam_args))` or
 * `(name (__xam_drop K __xam_args))`.
 */
export function xaUmacShdArgbsP(bs: unknown): unknown {
  if ((bs === null)) {
    return true;
  } else if ((pairp(bs) &&
    pairp(head(bs)) &&
    al_truthy(xaProperListP(head(bs))) &&
    (xaListLen(head(bs)) === 2n) &&
    al_truthy((() => {
      const e = nth(1n, head(bs));
      return (
        al_truthy(al_or(xaUmacShdHeadP(e, "nth"), () => xaUmacShdHeadP(e, "__xam_drop")))
          ? (
            al_bool((xaListLen(e) === 3n)) &&
            (
              numberp(nth(1n, e)) &&
              (symbolp(nth(2n, e)) && al_equal(stringDowncase(al_str(nth(2n, e))), "__xam_args"))
            )
          )
          : null
      );
    })()))) {
    return xaUmacShdArgbsP(tail(bs));
  } else {
    return null;
  }
}

/** Shield the argument bindings `bs` (see xa-umac-shd-argbs-p). */
export function xaUmacShdArgbs(bs: unknown, bnd: unknown, snames: unknown, acc: unknown): unknown {
  if ((bs === null)) {
    return reverse(acc);
  } else {
    return xaUmacShdArgbs(tail(bs), bnd, snames, cons([head(head(bs)), head(xaUmacShdExprs(tail(head(bs)), bnd, snames))], acc));
  }
}

/**
 * A compiled macro `(defun __xam_m<N> (__xam_args __xam_mid) (if CHECK ERROR INNER))` (xa-umac-compile-one): shield the
 * argument CHECK, the ERROR call and, when INNER is the argument `let` of xa-umac-build-bnds, its initializers; the macro
 * body (INNER or the body of that `let`) stays as written. Any other shape is returned as is.
 */
export function xaUmacShdMacfn(f: unknown, bnd: unknown, snames: unknown): unknown {
  const e = nth(3n, f);
  if (((!(xaListLen(f) === 4n)) || (xaUmacShdHeadP(e, "if") === null) || (!(xaListLen(e) === 4n)))) {
    return f;
  } else {
    const in_ = nth(3n, e);
    const in2 = (
      (al_truthy(xaUmacShdHeadP(in_, "let")) &&
        (xaListLen(in_) === 3n) &&
        pairp(nth(1n, in_)) &&
        al_truthy(xaUmacShdArgbsP(nth(1n, in_))))
        ? [head(in_), xaUmacShdArgbs(nth(1n, in_), bnd, snames, null), nth(2n, in_)]
        : in_
    );
    const ce = xaUmacShdExprs([nth(1n, e), nth(2n, e)], bnd, snames);
    return [head(f), nth(1n, f), nth(2n, f), [head(e), head(ce), nth(1n, ce), in2]];
  }
}

/**
 * Shield one top-level form: a generated `__xam_` definition gets aliased builtin call heads (a compiled macro only
 * outside its body); every other form is returned as is.
 */
export function xaUmacShdTop(f: unknown, snames: unknown): unknown {
  const hn = (
    (pairp(f) &&
      symbolp(head(f)) &&
      (!(head(f) === null)) &&
      pairp(tail(f)) &&
      pairp(tail(tail(f))) &&
      al_truthy(xaProperListP(f)))
      ? stringDowncase(al_str(head(f)))
      : ""
  );
  const nm = (
    ((al_equal(hn, "defun") || al_equal(hn, "def")) &&
      symbolp(nth(1n, f)) &&
      (!(nth(1n, f) === null)))
      ? stringDowncase(al_str(nth(1n, f)))
      : ""
  );
  const ps = (al_equal(nm, "") ? null : nth(2n, f));
  if (((xaUmacXamPfxP(nm) === null) ||
    al_truthy(xaModXamMangledP(nm)) ||
    (xaUmacShdSymsP(ps) === null))) {
    return f;
  } else if (al_truthy(xaUmacMacFnNameP(nm))) {
    return xaUmacShdMacfn(f, xaUmacShdBind(ps, null), snames);
  } else {
    return cons(
      head(f),
      cons(nth(1n, f), cons(ps, xaUmacShdExprs(tail(tail(tail(f))), xaUmacShdBind(ps, null), snames)))
    );
  }
}

/**
 * Respell the call heads of the builtins `snames` the unit shadows in the generated `__xam_` definitions of the defmacro
 * expander's expanded scratch `forms` to their `__xa_b_` aliases (see the section comment).
 */
export function xaUmacShieldForms(forms: unknown, snames: unknown): unknown {
  return xaUmacShdTopLoop(forms, snames, null);
}

/** Shield each top-level form of `forms` (xa-umac-shd-top). */
export function xaUmacShdTopLoop(forms: unknown, snames: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return reverse(acc);
  } else {
    return xaUmacShdTopLoop(tail(forms), snames, cons(xaUmacShdTop(head(forms), snames), acc));
  }
}

/** Build an AVL set of lowercase macro names ready to expand in the current wave. */
export function xaUmacReadySet(ready: unknown, acc: unknown): unknown {
  if ((ready === null)) {
    return acc;
  } else {
    const mn = stringDowncase(al_str(nth(1n, head(ready))));
    return xaUmacReadySet(tail(ready), xaAvlPut(mn, true, acc));
  }
}

/** Set ASCII first-byte bit `c` in 61-bit-fixnum-safe triple mask `#(m0 m1 m2 hi-p)`. */
// local
function xaUmacMaskAddByte(c: unknown, m0: unknown, m1: unknown, m2: unknown, hi: unknown): unknown {
  if ((c < 60n)) {
    return [(m0 | al_wrap((1n << (c & 63n)))), m1, m2, hi];
  } else if ((c < 120n)) {
    return [m0, (m1 | al_wrap((1n << (al_wrap((c - 60n)) & 63n)))), m2, hi];
  } else if ((c < 128n)) {
    return [m0, m1, (m2 | al_wrap((1n << (al_wrap((c - 120n)) & 63n)))), hi];
  } else {
    return [m0, m1, m2, true];
  }
}

/** Build `#(rset m0 m1 m2 hi lmask lm0 lm1 lm2 lhi)` pre-filter matching length, first byte, and last byte of `ready` macros. */
// local
function xaUmacBuildRmeta(ready: unknown, rset: unknown, m0: unknown, m1: unknown, m2: unknown, hi: unknown): unknown {
  return xaUmacBuildRmetaEx(ready, rset, m0, m1, m2, hi, 0n, 0n, 0n, 0n, null);
}

/** Test whether symbol `s` could match `rmeta`, rejecting non-matching length, first byte, or last byte without hashing `rset`. */
// local
function xaUmacSymInRmetaP(s: unknown, rmeta: unknown): unknown {
  const raw = al_str(s);
  const n = al_len(raw);
  if ((n === 0n)) {
    return xaSbHasP("", al_at(rmeta, 0n));
  } else if (((al_at(rmeta, 5n) & al_wrap((1n << (((n < 60n) ? n : 60n) & 63n)))) === 0n)) {
    return null;
  } else {
    const c = al_at(raw, 0n);
    const cand1 = ((c < 60n) ? al_bool((!((al_at(rmeta, 1n) & al_wrap((1n << (c & 63n)))) === 0n))) : ((c < 120n) ? al_bool((!((al_at(rmeta, 2n) & al_wrap((1n << (al_wrap((c - 60n)) & 63n)))) === 0n))) : ((c < 128n) ? al_bool((!((al_at(rmeta, 3n) & al_wrap((1n << (al_wrap((c - 120n)) & 63n)))) === 0n))) : al_at(rmeta, 4n))));
    if ((!al_truthy(cand1))) {
      return null;
    } else {
      const lc = al_at(raw, al_wrap((n - 1n)));
      const cand2 = ((lc < 60n) ? al_bool((!((al_at(rmeta, 6n) & al_wrap((1n << (lc & 63n)))) === 0n))) : ((lc < 120n) ? al_bool((!((al_at(rmeta, 7n) & al_wrap((1n << (al_wrap((lc - 60n)) & 63n)))) === 0n))) : ((lc < 128n) ? al_bool((!((al_at(rmeta, 8n) & al_wrap((1n << (al_wrap((lc - 120n)) & 63n)))) === 0n))) : al_at(rmeta, 9n))));
      if (al_truthy(cand2)) {
        const rset = al_at(rmeta, 0n);
        return al_or(
          xaSbHasP(raw, rset),
          () => (al_truthy(xaStrHasUpperP(raw, 0n, n)) ? xaSbHasP(stringDowncase(raw), rset) : null)
        );
      } else {
        return null;
      }
    }
  }
}

/** Fast first-byte-filtered cdr-spine scan checking whether `x` mentions any macro in `rmeta`. */
// local
function xaUmacMentionsFastSpine(x: unknown, rem: unknown, rmeta: unknown): unknown {
  if (pairp(x)) {
    const hd = head(x);
    const tl = tail(x);
    if (pairp(hd)) {
      return xaUmacMentionsFastSpine(hd, ((tl === null) ? rem : cons(tl, rem)), rmeta);
    } else if ((symbolp(hd) && al_truthy(xaUmacSymInRmetaP(hd, rmeta)))) {
      return true;
    } else {
      return xaUmacMentionsFastSpine(tl, rem, rmeta);
    }
  } else if ((symbolp(x) && al_truthy(xaUmacSymInRmetaP(x, rmeta)))) {
    return true;
  } else if ((rem === null)) {
    return null;
  } else {
    return xaUmacMentionsFastSpine(head(rem), tail(rem), rmeta);
  }
}

/** Scan one cdr spine for macro name mentions, queuing only nested pairs. */
export function xaUmacMentionsSpine(x: unknown, rem: unknown, rset: unknown): unknown {
  if (pairp(x)) {
    const hd = head(x);
    if (pairp(hd)) {
      return xaUmacMentionsSpine(hd, cons(tail(x), rem), rset);
    } else if ((symbolp(hd) && al_truthy(xaSbHasP(stringDowncase(al_str(hd)), rset)))) {
      return true;
    } else {
      return xaUmacMentionsSpine(tail(x), rem, rset);
    }
  } else if ((symbolp(x) && al_truthy(xaSbHasP(stringDowncase(al_str(x)), rset)))) {
    return true;
  } else {
    return xaUmacMentionsAny(rem, rset);
  }
}

/** Fast pre-filter checking whether a top-level form mentions any macro name in `rset` before shipping it to the sandbox. */
export function xaUmacMentionsAny(stk: unknown, rset: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    return xaUmacMentionsSpine(head(stk), tail(stk), rset);
  }
}

/** First-byte-filtered partition loop avoiding `string-downcase` on 95%+ of AST symbols. */
// local
function xaUmacPartitionFast(forms: unknown, rmeta: unknown, idx: unknown, skel: unknown, work: unknown): unknown {
  if ((forms === null)) {
    return cons(reverse(skel), reverse(work));
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      symbolp(head(f)) &&
      (al_eq(head(f), sym("defmacro")) || al_equal(stringDowncase(al_str(head(f))), "defmacro")) &&
      pairp(tail(f)) &&
      symbolp(nth(1n, f)) &&
      al_truthy(xaUmacSymInRmetaP(nth(1n, f), rmeta)))) {
      return xaUmacPartitionFast(tail(forms), rmeta, idx, skel, work);
    } else if (al_truthy(xaUmacMentionsFastSpine(f, null, rmeta))) {
      return xaUmacPartitionFast(tail(forms), rmeta, al_wrap((idx + 1n)), cons(cons(sym("slot"), idx), skel), cons(cons(idx, f), work));
    } else {
      return xaUmacPartitionFast(tail(forms), rmeta, idx, cons(cons(sym("keep"), f), skel), work);
    }
  }
}

/** Partition program forms into untouched `(keep . form)` entries, dropped ready `defmacro`s, and `(idx . form)` sandbox work items. */
export function xaUmacPartition(forms: unknown, rset: unknown, idx: unknown, skel: unknown, work: unknown): unknown {
  if ((forms === null)) {
    return cons(reverse(skel), reverse(work));
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      symbolp(head(f)) &&
      al_equal(stringDowncase(al_str(head(f))), "defmacro") &&
      pairp(tail(f)) &&
      symbolp(nth(1n, f)) &&
      (!(xaAvlGet(stringDowncase(al_str(nth(1n, f))), rset) === null)))) {
      return xaUmacPartition(tail(forms), rset, idx, skel, work);
    } else if (al_truthy(xaUmacMentionsAny([f], rset))) {
      return xaUmacPartition(tail(forms), rset, (idx + 1n), cons(cons(sym("slot"), idx), skel), cons(cons(idx, f), work));
    } else {
      return xaUmacPartition(tail(forms), rset, idx, cons(cons(sym("keep"), f), skel), work);
    }
  }
}

/** Take up to `n` work items from the front of the macro-expansion queue for one sandbox batch. */
export function xaUmacTakeN(xs: unknown, n: unknown, acc: unknown): unknown {
  if (((xs === null) || (n <= 0n))) {
    return cons(reverse(acc), xs);
  } else {
    return xaUmacTakeN(tail(xs), (n - 1n), cons(head(xs), acc));
  }
}

/** Record expanded `(idx . forms)` results returned by one sandbox batch into the splice lookup AVL map. */
export function xaUmacPutBatch(pairs: unknown, amap: unknown): unknown {
  if ((pairs === null)) {
    return amap;
  } else {
    const p = head(pairs);
    return xaUmacPutBatch(tail(pairs), xaAvlPut(al_str(head(p)), tail(p), amap));
  }
}

/** Reconstruct the full program form list by splicing expanded sandbox results back into the skeleton order. */
export function xaUmacSpliceSkel(skel: unknown, amap: unknown, acc: unknown): unknown {
  if ((skel === null)) {
    return reverse(acc);
  } else {
    const it = head(skel);
    if (al_eq(head(it), sym("keep"))) {
      return xaUmacSpliceSkel(tail(skel), amap, cons(tail(it), acc));
    } else {
      const hit = xaAvlGet(al_str(tail(it)), amap);
      return xaUmacSpliceSkel(tail(skel), amap, xaRevPrepend(((hit === null) ? null : tail(hit)), acc));
    }
  }
}

/** Detect sandbox OOM errors so `xa-umac-exec-batches` can halve the batch size and retry. */
export function xaUmacIsOomErrP(msg: unknown): unknown {
  return (stringp(msg) && al_equal(msg, "Sandbox memory limit exceeded"));
}

/**
 * Compile-time CPU budget for macro expansion. Every sandbox batch (at most 512 top-level forms) gets
 * xa-umac-batch-fuel (5e7, the runaway-expansion guard) plus xa-umac-site-fuel (1e6) per macro CALL (macro name in
 * head position outside quoted data) in the batch, at most xa-umac-pair-fuel (3e4) per code pair of the batch (so the
 * bonus is also bounded by the source size); each batch also credits that same allowance to the per-compilation pool, which starts at
 * xa-umac-total-fuel (2e8) and is capped at xa-umac-fuel-cap (1e9). So the total scales with the number of macro
 * call sites. Compiling src/xa_compiler_all.aln needs 2.4e6 steps in total (5.5e5 in the largest batch).
 */
export function xaUmacBatchFuel(): unknown {
  return 50000000n;
}

/** Return the initial per-compilation macro-expansion CPU step pool (2e8 steps). */
export function xaUmacTotalFuel(): unknown {
  return 200000000n;
}

/** Return the per-macro-call-site fuel allowance (1e6 steps) added to each batch and the total pool. */
export function xaUmacSiteFuel(): unknown {
  return 1000000n;
}

/** Return the hard upper cap (1e9 steps) on the per-compilation macro-expansion fuel pool. */
export function xaUmacFuelCap(): unknown {
  return 1000000000n;
}

/** Return the per-code-pair fuel cap (3e4 steps) bounding the macro-site bonus by batch source size. */
export function xaUmacPairFuel(): unknown {
  return 30000n;
}

/** Detect sandbox fuel exhaustion errors to report a clear macro step-budget message when the total pool runs dry. */
export function xaUmacFuelErrP(msg: unknown): unknown {
  return (stringp(msg) && al_equal(msg, "Sandbox fuel limit exceeded"));
}

/** Strip lexical environments from `(expr . lex)` quasiquote-unquote pairs for macro call-site counting. */
export function xaUmacUnqForms(ents: unknown, acc: unknown): unknown {
  if ((ents === null)) {
    return acc;
  } else {
    return xaUmacUnqForms(tail(ents), cons(head(head(ents)), acc));
  }
}

/**
 * (calls . pairs) of a batch: macro-name occurrences in CALL position outside quote/quasiquote data (the unquote
 * operands of a quasiquote are code), and the number of code pairs (the source size the per-call bonus is bounded by)
 */
export function xaUmacCountSites(stk: unknown, rset: unknown, n: unknown, p: unknown): unknown {
  if ((stk === null)) {
    return cons(n, p);
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if ((pairp(x) === null)) {
      return xaUmacCountSites(rem, rset, n, p);
    } else {
      const hd = head(x);
      if ((symbolp(hd) &&
        (al_equal(stringDowncase(al_str(hd)), "quote") ||
          al_equal(stringDowncase(al_str(hd)), "__xa_vec_lit")))) {
        return xaUmacCountSites(rem, rset, n, (p + 1n));
      } else if ((symbolp(hd) &&
        al_equal(stringDowncase(al_str(hd)), "quasiquote") &&
        pairp(tail(x)) &&
        (tail(tail(x)) === null))) {
        return xaUmacCountSites(xaUmacUnqForms(xaUmacPushQqUnq([cons(nth(1n, x), 0n)], null, null), rem), rset, n, (p + 1n));
      } else {
        return xaUmacCountSites(xaModPushAny(x, rem), rset, ((symbolp(hd) && (!(xaAvlGet(stringDowncase(al_str(hd)), rset) === null))) ? (n + 1n) : n), (p + 1n));
      }
    }
  }
}

/** Compute a batch's dynamic fuel bonus as `min(calls * site_fuel, pairs * pair_fuel)`. */
export function xaUmacAllow(stk: unknown, rset: unknown): unknown {
  const cp = xaUmacCountSites(stk, rset, 0n, 0n);
  const a = (xaUmacSiteFuel() * head(cp));
  const b = (xaUmacPairFuel() * tail(cp));
  if ((a < b)) {
    return a;
  } else {
    return b;
  }
}

/**
 * Cold-bootstrap host probe: the Stage-0 VM's `xa-jit-sandbox-stats` is plain `xa-jit-sandbox` (2-slot `#(tag val)`),
 * while every native result carries stats, even the `#(err msg 0 0 ns)` a NUL in the name returns before any compile.
 */
/** @caps !jit */
export function xaUmacStage0HostP(): unknown {
  return al_bool((al_len(xaJitSandboxStats(null, ("__xam_probe" + bytesByte(0n)), null, "none", 1n, 1n)) === 2n));
}

/**
 * Caps of the expander's scratch sandbox: the non-forgeable `xa-macro-scratch-caps` marker on native hosts, else "none"
 * on the Stage-0 VM, whose interpreted sandbox takes only caps strings and never type-checks (the marker is moot).
 */
/** @caps !jit */
export function xaUmacScratchCaps(): unknown {
  if (al_truthy(xaUmacStage0HostP())) {
    return "none";
  } else {
    return xaMacroScratchCaps();
  }
}

/** One expansion attempt of walker entry `fn` within `min(avail, blim)` steps (a step-budget error when none are left). */
/** @caps !jit */
export function xaUmacRunBatch(bundle: unknown, fn: unknown, args: unknown, avail: unknown, blim: unknown): unknown {
  const cap = ((avail < blim) ? avail : blim);
  if ((cap <= 0n)) {
    return [sym("err"), "Macro expansion step budget exceeded", 0n, 0n];
  } else {
    return xaJitSandboxStats(bundle, fn, args, xaUmacScratchCaps(), 67108864n, cap);
  }
}

/** Steps a sandbox result reports in its stats slot 2 (0 for the Stage-0 VM's plain `#(tag val)` results). */
export function xaUmacResUsed(res: unknown): unknown {
  if ((vecp(res) && (al_len(res) > 2n) && numberp(al_at(res, 2n)))) {
    return al_at(res, 2n);
  } else {
    return 0n;
  }
}

/** The sandbox result copy refuses values nested deeper than 256 levels; the batch is then rerun flat. */
export function xaUmacDepthErrP(msg: unknown): unknown {
  return (
    stringp(msg) &&
    (
      al_equal(msg, "Maximum recursion depth exceeded") ||
      al_equal(msg, "Maximum recursion depth exceeded\n")
    )
  );
}

/** Pop `n` decoder stack values: `(values-in-push-order . rest-of-stack)`. */
export function xaUmacUnflatPop(n: unknown, vs: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return cons(acc, vs);
  } else {
    return xaUmacUnflatPop((n - 1n), tail(vs), cons(head(vs), acc));
  }
}

/**
 * Decode the postfix tokens of `__xam_flat_l` (`(x)` pushes atom x, 0 conses the top two values, n >= 1 packs the
 * top n - 1 into a vector) on an explicit stack, so any nesting depth rebuilds without native recursion.
 */
export function xaUmacUnflatLoop(toks: unknown, vs: unknown): unknown {
  if ((toks === null)) {
    return head(vs);
  } else if (pairp(head(toks))) {
    return xaUmacUnflatLoop(tail(toks), cons(head(head(toks)), vs));
  } else if (al_equal(head(toks), 0n)) {
    return xaUmacUnflatLoop(tail(toks), cons(cons(head(tail(vs)), head(vs)), tail(tail(vs))));
  } else {
    const pk = xaUmacUnflatPop((head(toks) - 1n), vs, null);
    return xaUmacUnflatLoop(tail(toks), cons(vec(...head(pk)), tail(pk)));
  }
}

/**
 * Run macro-expansion batches inside capability-free (`xa-umac-scratch-caps`) `xa-jit-sandbox-stats`, halving batch
 * size on OOM, rerunning too deeply nested results flat (`__xam_expand_batch_flat`), and accounting fuel.
 */
/** @caps !jit */
export function xaUmacExecBatches(bundle: unknown, work: unknown, curId: unknown, curTot: unknown, amap: unknown, firstP: unknown, bsize: unknown, left: unknown, rset: unknown, seedMgs: unknown): unknown {
  if (((work === null) && (firstP === null))) {
    return cons(true, [amap, curId, curTot, left]);
  } else {
    const tk = xaUmacTakeN(work, bsize, null);
    const chunk = head(tk);
    const rem = tail(tk);
    const allow = xaUmacAllow([chunk], rset);
    const avail = (() => {
      const a = (left + allow);
      if ((a < xaUmacFuelCap())) {
        return a;
      } else {
        return xaUmacFuelCap();
      }
    })();
    const blim = (xaUmacBatchFuel() + allow);
    const args = [chunk, curId, curTot, seedMgs];
    const res0 = xaUmacRunBatch(bundle, "__xam_expand_batch", args, avail, blim);
    const used0 = xaUmacResUsed(res0);
    const flatP = ((!(al_equal(al_at(res0, 0n), sym("ok")))) ? xaUmacDepthErrP(al_at(res0, 1n)) : null);
    const avail1 = (al_truthy(flatP) ? (avail - used0) : avail);
    const res1 = (
      al_truthy(flatP)
        ? xaUmacRunBatch(bundle, "__xam_expand_batch_flat", args, avail1, blim)
        : res0
    );
    const res = (
      (al_truthy(flatP) && al_equal(al_at(res1, 0n), sym("ok")))
        ? [sym("ok"), cons(xaUmacUnflatLoop(head(al_at(res1, 1n)), null), tail(al_at(res1, 1n)))]
        : res1
    );
    const used = (al_truthy(flatP) ? (used0 + xaUmacResUsed(res1)) : used0);
    const left2 = (avail - used);
    if ((!(al_equal(al_at(res, 0n), sym("ok"))))) {
      const emsg0 = (stringp(al_at(res, 1n)) ? al_at(res, 1n) : formatSexp(al_at(res, 1n)));
      const emsg = (
        (al_truthy(xaUmacFuelErrP(emsg0)) && (avail1 < blim))
          ? "Macro expansion step budget exceeded"
          : emsg0
      );
      const clen = xaListLen(chunk);
      if (((clen > 1n) && al_truthy(xaUmacIsOomErrP(emsg)))) {
        return xaUmacExecBatches(bundle, work, curId, curTot, amap, firstP, al_div(clen, 2n), left2, rset, seedMgs);
      } else {
        return cons(null, emsg);
      }
    } else {
      const out = al_at(res, 1n);
      const pairs = nth(0n, out);
      const nid = nth(1n, out);
      const ntot = nth(2n, out);
      const amap2 = xaUmacPutBatch(pairs, amap);
      const seed2 = ((rem === null) ? seedMgs : xaUmacMgUniqLoop([pairs], xaUmacListToAvl(seedMgs, null), seedMgs));
      return xaUmacExecBatches(bundle, rem, nid, ntot, amap2, null, bsize, left2, rset, seed2);
    }
  }
}

/** Tail-recursive worklist loop checking top-level, `module`, and `progn` forms for forbidden `__xam_*` definitions. */
export function xaUmacChkNoXamDefsLoop(stk: unknown): unknown {
  if ((pairp(stk) === null)) {
    return true;
  } else {
    const f = head(stk);
    const rem = tail(stk);
    if ((pairp(f) && symbolp(head(f)) && pairp(tail(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if ((al_equal(hn, "def") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun-local"))) {
        const fn = xaDefHdrName(nth(1n, f));
        if (((!(fn === null)) && al_truthy(xaUmacXamPfxP(al_str(fn))))) {
          throw new Error(("Forbidden internal macro symbol in user code: " + al_str(fn)));
        } else {
          return xaUmacChkNoXamDefsLoop(rem);
        }
      } else if ((al_equal(hn, "module") && pairp(tail(tail(f))))) {
        return xaUmacChkNoXamDefsLoop(xaModPushAny(tail(tail(f)), rem));
      } else if (al_equal(hn, "progn")) {
        return xaUmacChkNoXamDefsLoop(xaModPushAny(tail(f), rem));
      } else if ((al_equal(hn, "__xa_mod_top") && pairp(tail(tail(f))))) {
        return xaUmacChkNoXamDefsLoop(cons(nth(2n, f), rem));
      } else {
        return xaUmacChkNoXamDefsLoop(rem);
      }
    } else {
      return xaUmacChkNoXamDefsLoop(rem);
    }
  }
}

/**
 * A user program may not define names in the expander's reserved __xam_ namespace (they would shadow the sandbox
 * walker's helpers) nor hide a `defmacro` in a (progn ...); matches alien-eval's checks and messages.
 */
export function xaUmacChkNoXamDefs(forms: unknown): unknown {
  const _pg = xaUmacChkPrognDefmacroLoop(xaUmacTagForms(forms, null, null));
  return xaUmacChkNoXamDefsLoop(forms);
}

/** Push each form of a proper or dotted list onto `stk` as `(in-progn . form)` for `xa-umac-chk-progn-defmacro-loop`. */
export function xaUmacTagForms(xs: unknown, inPg: unknown, stk: unknown): unknown {
  if (pairp(xs)) {
    return xaUmacTagForms(tail(xs), inPg, cons(cons(inPg, head(xs)), stk));
  } else if ((xs === null)) {
    return stk;
  } else {
    return cons(cons(inPg, xs), stk);
  }
}

/**
 * `defmacro`, `trait`, and `impl` are collected only at top level (or, for `defmacro`, directly in a module body), so
 * one inside a user-written `(progn ...)` would silently be dropped or diverge from `alien-eval`: reject it up front
 * (macro-emitted progns are spliced and collected later).
 */
export function xaUmacChkPrognDefmacroLoop(stk: unknown): unknown {
  if ((pairp(stk) === null)) {
    return true;
  } else {
    const it = head(stk);
    const f = tail(it);
    const rem = tail(stk);
    if ((pairp(f) && symbolp(head(f)) && pairp(tail(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if ((al_truthy(head(it)) && al_equal(hn, "defmacro"))) {
        throw new Error(("defmacro must be a top-level form, not inside (progn ...): " + formatSexp(nth(1n, f))));
      } else if ((al_truthy(head(it)) && (al_equal(hn, "trait") || al_equal(hn, "impl")))) {
        throw new Error(("Trait error: " + (hn + " must be a top-level form, not inside (progn ...)")));
      } else if ((al_equal(hn, "module") && pairp(tail(tail(f))))) {
        return xaUmacChkPrognDefmacroLoop(xaUmacTagForms(tail(tail(f)), head(it), rem));
      } else if (al_equal(hn, "progn")) {
        return xaUmacChkPrognDefmacroLoop(xaUmacTagForms(tail(f), true, rem));
      } else {
        return xaUmacChkPrognDefmacroLoop(rem);
      }
    } else {
      return xaUmacChkPrognDefmacroLoop(rem);
    }
  }
}

/** Pre-validate user forms before macro expansion, reusing fused prescan flags `pf` (`>= 0`) to skip absent passes. */
// local
function xaUmacPrepOptsPf(forms0: unknown, allowStash: unknown, ifm: unknown, pf: bigint): unknown {
  const forms = (((pf >= 0n) && ((pf & 1n) === 0n)) ? forms0 : xaNormVecLits(forms0));
  const _chk = (((pf >= 0n) && ((pf & 2n) === 0n)) ? true : xaCheckNoInternalSymsOnlyOpts(forms, allowStash));
  const _chkx = xaUmacChkNoXamDefs(forms);
  const _nchk = (((pf >= 0n) && ((pf & 4n) === 0n)) ? true : xaModChkNestedModimp(forms));
  const hasm = (((pf >= 0n) && ((pf & 8n) === 0n)) ? null : xaModHasFormsP(forms));
  const mres = (al_truthy(hasm) ? xaExpandModulesIfExt(forms, ifm) : cons(forms, null));
  const mforms = head(mres);
  const impUnqual = tail(mres);
  const _pchk = (al_truthy(hasm) ? xaModEnforcePrivs(mforms) : null);
  const _clash = xaUmacChkFnMacroClash(mforms, xaUmacTopMacroNames(mforms, null));
  const _tmc = xaTrChkMacroCollide(mforms, ifm);
  const maxMg = (
    ((!al_truthy(hasm)) && (pf >= 0n) && ((pf & 32n) === 0n))
      ? -1n
      : xaUmacMaxMgLoop([mforms], -1n)
  );
  const startId = ((maxMg < 0n) ? 1n : (maxMg + 1n));
  const scope = (al_truthy(hasm) ? xaModScopeBindMap(forms, ifm) : null);
  return [hasm, mforms, startId, impUnqual, scope, al_bool((maxMg < 0n))];
}

/**
 * Pre-validate user forms before macro expansion (normalize vec lits, check reserved symbols, expand modules,
 * check fn/macro clashes and trait-method/macro clashes), optionally allowing host stash ops in trusted evaluator
 * builds; returns `(hasm mforms start-id imp-unqual)`.
 */
export function xaUmacPrepOpts(forms0: unknown, allowStash: unknown, ifm: unknown): unknown {
  return xaUmacPrepOptsPf(forms0, allowStash, ifm, -1n);
}

/** Pre-validate user forms before macro expansion (normalize vec lits, check reserved symbols, expand modules, check fn/macro clashes). */
export function xaUmacPrep(forms0: unknown): unknown {
  return xaUmacPrepOpts(forms0, null, null);
}

/** Collect all top-level `defmacro` names into an AVL set for function/macro name-clash checking. */
export function xaUmacTopMacroNames(forms: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return acc;
  } else {
    const f = head(forms);
    if ((al_truthy(xaUmacFormIsDefmacroP(f)) && pairp(tail(f)) && symbolp(nth(1n, f)))) {
      return xaUmacTopMacroNames(tail(forms), xaAvlPut(stringDowncase(al_str(nth(1n, f))), true, acc));
    } else {
      return xaUmacTopMacroNames(tail(forms), acc);
    }
  }
}

/** Reject programs that define the same name as both a function and a macro. */
export function xaUmacChkFnMacroClash(forms: unknown, mset: unknown): unknown {
  if ((forms === null)) {
    return true;
  } else {
    const f = head(forms);
    const fn = ((pairp(f) && symbolp(head(f)) && pairp(tail(f))) ? xaDefHdrName(nth(1n, f)) : null);
    if ((!(fn === null))) {
      const hn = stringDowncase(al_str(head(f)));
      const nm = stringDowncase(al_str(fn));
      if (((al_equal(hn, "def") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun-local")) &&
        (!(xaAvlGet(nm, mset) === null)))) {
        throw new Error(("Name defined as both a function and a macro: " + nm));
      } else {
        return xaUmacChkFnMacroClash(tail(forms), mset);
      }
    } else {
      return xaUmacChkFnMacroClash(tail(forms), mset);
    }
  }
}

/**
 * Prune compile-time-only private macro helpers (`def-` / `defun-local`) that were
 * pulled into a macro expansion wave and are unreferenced by surviving runtime code.
 */
export function xaUmacPrivDefName(f: unknown): unknown {
  if ((pairp(f) &&
    symbolp(head(f)) &&
    pairp(tail(f)) &&
    pairp(tail(tail(f))) &&
    pairp(tail(tail(tail(f)))))) {
    const hd = stringDowncase(al_str(head(f)));
    const fn = xaDefHdrName(nth(1n, f));
    if (((!(fn === null)) && (al_equal(hd, "def-") || al_equal(hd, "defun-local")))) {
      return stringDowncase(al_str(fn));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Extract the lowercase defined name from any top-level `def`/`defun`/`def-`/`defun-local` form. */
export function xaUmacAnyDefName(f: unknown): unknown {
  if ((pairp(f) && symbolp(head(f)) && pairp(tail(f)))) {
    const hd = stringDowncase(al_str(head(f)));
    const fn = xaDefHdrName(nth(1n, f));
    if (((!(fn === null)) &&
      (al_equal(hd, "def") ||
        al_equal(hd, "defun") ||
        al_equal(hd, "def-") ||
        al_equal(hd, "defun-local")))) {
      return stringDowncase(al_str(fn));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * a macro-time helper copy `<mod>/__xa_mh_<name>` stands for the module helper `<mod>/<name>`: when the macro program only reaches
 * the copy, the original may be dead at run time too, so it is a pruning candidate (liveness is still decided by the run-time code)
 */
export function xaUmacMhOrigName(nm: unknown): unknown {
  const i = stringFind(nm, "/__xa_mh_", 0n);
  if ((i < 0n)) {
    return null;
  } else {
    return (al_sub(nm, 0n, (i + 1n)) + al_sub(nm, (i + 9n), al_len(nm)));
  }
}

/** Record private macro helpers (and their un-mangled `<mod>/<name>` originals) as dead-helper pruning candidates. */
export function xaUmacRecordPrivHelpers(helpers: unknown, hset: unknown): unknown {
  if ((helpers === null)) {
    return hset;
  } else {
    const nm = xaUmacPrivDefName(head(helpers));
    if ((nm === null)) {
      return xaUmacRecordPrivHelpers(tail(helpers), hset);
    } else {
      const orig = xaUmacMhOrigName(nm);
      return xaUmacRecordPrivHelpers(tail(helpers), xaAvlPut(nm, true, ((orig === null) ? hset : xaAvlPut(orig, true, hset))));
    }
  }
}

/** Check whether any parameter in a definition carries a refinement predicate. */
export function xaUmacParamsHaveRefP(ps: unknown): unknown {
  if ((pairp(ps) === null)) {
    return null;
  } else {
    const p = head(ps);
    if ((pairp(p) && pairp(tail(p)) && pairp(tail(tail(p))))) {
      return true;
    } else {
      return xaUmacParamsHaveRefP(tail(ps));
    }
  }
}

/** Check whether a function carries refinement types or `requires`/`ensures`/`decreases` contracts (disqualifying silent pruning). */
export function xaUmacDefHasSpecP(f: unknown): unknown {
  if (((pairp(f) === null) ||
    (pairp(tail(f)) === null) ||
    (pairp(tail(tail(f))) === null) ||
    (pairp(tail(tail(tail(f)))) === null))) {
    return null;
  } else {
    const sig = xaSplitDefunSig(tail(tail(tail(f))));
    const cs = xaSplitDefunContracts(nth(4n, sig), null, null, null);
    return al_or(
      xaUmacParamsHaveRefP(nth(2n, f)),
      () => al_or(
        (al_truthy(head(sig)) ? xaUmacRetRefP(nth(1n, sig)) : null),
        () => (
          al_bool((!(nth(0n, cs) === null))) ||
          (al_bool((!(nth(1n, cs) === null))) || al_bool((!(nth(2n, cs) === null))))
        )
      )
    );
  }
}

/** Index uniquely defined, spec-free private macro helpers as pruning candidates while marking duplicates unprunable. */
export function xaUmacIndexPruneCands(forms: unknown, hset: unknown, cmap: unknown, dups: unknown): unknown {
  if ((forms === null)) {
    return cons(cmap, dups);
  } else {
    const f = head(forms);
    const anm = xaUmacAnyDefName(f);
    if (((anm === null) || (xaAvlGet(anm, hset) === null))) {
      return xaUmacIndexPruneCands(tail(forms), hset, cmap, dups);
    } else {
      const pnm = xaUmacPrivDefName(f);
      if (((pnm === null) ||
        al_truthy(xaUmacDefHasSpecP(f)) ||
        (!(xaAvlGet(anm, cmap) === null)) ||
        (!(xaAvlGet(anm, dups) === null)))) {
        return xaUmacIndexPruneCands(tail(forms), hset, cmap, xaAvlPut(anm, true, dups));
      } else {
        return xaUmacIndexPruneCands(tail(forms), hset, xaAvlPut(pnm, f, cmap), dups);
      }
    }
  }
}

/** Check whether a top-level form is a non-duplicate prunable private macro helper. */
export function xaUmacIsPrunableCandP(f: unknown, cmap: unknown, dups: unknown): unknown {
  const nm = xaUmacPrivDefName(f);
  return (
    al_bool((!(nm === null))) &&
    (al_bool((!(xaAvlGet(nm, cmap) === null))) && al_bool((xaAvlGet(nm, dups) === null)))
  );
}

/** Seed liveness pruning with candidate symbols referenced anywhere outside prunable private macro helpers. */
export function xaUmacCollectNoncandSyms(forms: unknown, cmap: unknown, dups: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return acc;
  } else {
    return xaUmacSymsInNext(forms, cmap, dups, xaUmacCmapSyms(mapKeys(cmap), new Map()), acc);
  }
}

/** Compute the transitive set of private macro helpers still referenced by surviving runtime code. */
export function xaUmacLivePrivLoop(todo: unknown, cmap: unknown, dups: unknown, live: unknown): unknown {
  if ((todo === null)) {
    return live;
  } else {
    const nm = head(todo);
    const rem = tail(todo);
    const hit = xaAvlGet(nm, cmap);
    if (((!(hit === null)) && (xaAvlGet(nm, dups) === null) && (xaAvlGet(nm, live) === null))) {
      const f = tail(hit);
      return xaUmacLivePrivLoop(xaUmacAllSymsLoop([tail(tail(f))], rem), cmap, dups, xaAvlPut(nm, true, live));
    } else {
      return xaUmacLivePrivLoop(rem, cmap, dups, live);
    }
  }
}

/** Drop unreferenced compile-time-only private macro helpers from the post-expansion form list. */
export function xaUmacFilterLivePrivs(forms: unknown, cmap: unknown, dups: unknown, live: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return reverse(acc);
  } else {
    const f = head(forms);
    if ((al_truthy(xaUmacIsPrunableCandP(f, cmap, dups)) &&
      (xaAvlGet(xaUmacPrivDefName(f), live) === null))) {
      return xaUmacFilterLivePrivs(tail(forms), cmap, dups, live, acc);
    } else {
      return xaUmacFilterLivePrivs(tail(forms), cmap, dups, live, cons(f, acc));
    }
  }
}

/** Prune compile-time-only private macro helpers that have no surviving runtime references after all macro waves complete. */
export function xaUmacPruneDeadHelpers(forms: unknown, hset: unknown): unknown {
  if ((hset === null)) {
    return forms;
  } else {
    const idx = xaUmacIndexPruneCands(forms, hset, null, null);
    const cmap = head(idx);
    const dups = tail(idx);
    if ((cmap === null)) {
      return forms;
    } else {
      const seeds = xaUmacCollectNoncandSyms(forms, cmap, dups, null);
      const live = xaUmacLivePrivLoop(seeds, cmap, dups, null);
      return xaUmacFilterLivePrivs(forms, cmap, dups, live, null);
    }
  }
}

/** Collect metadata `(mmod-al defids-map updated-authcounts)` for ready macros without building sandbox AST functions. */
// local
function xaUmacReadyMeta(ready: unknown, hasauth: unknown, authcounts: unknown, preMset: unknown, mmodAcc: unknown, defidsMap: unknown): unknown {
  if ((ready === null)) {
    return [reverse(mmodAcc), defidsMap, authcounts];
  } else {
    const mf = head(ready);
    const mname = stringDowncase(al_str(nth(1n, mf)));
    const mids = xaUmacMgIdsLoop([tail(tail(tail(mf)))], null);
    const isPre = (al_bool((!(preMset === null))) && al_bool((!(xaAvlGet(mname, preMset) === null))));
    const isXamp = xaModXamMangledP(mname);
    const ownm0 = ((al_truthy(isPre) || al_truthy(isXamp)) ? null : xaModPrivOfFn(mname));
    const mkey = (((!(ownm0 === null)) && al_truthy(hasauth)) ? ("mac:" + mname) : null);
    const mhit = ((mkey === null) ? null : xaAvlGet(mkey, authcounts));
    const _redef = (
      ((!(mhit === null)) && (tail(mhit) <= 0n))
        ? (() => { throw new Error(("Module error: identifier cannot contain '/': " + al_str(nth(1n, mf)))); })()
        : true
    );
    const ownm = (((!(mhit === null)) && (tail(mhit) > 0n)) ? ownm0 : null);
    const ac2 = ((ownm === null) ? authcounts : xaAvlPut(mkey, (tail(mhit) - 1n), authcounts));
    const nmmod = ((ownm === null) ? mmodAcc : cons(cons(mname, ownm), mmodAcc));
    return xaUmacReadyMeta(tail(ready), hasauth, ac2, preMset, nmmod, mapPut(defidsMap, mname, mids));
  }
}

/** Convert an alist of `(k . v)` pairs into a map (first occurrence wins). */
// local
function xaUmacFwAlMap(al: unknown, mp: unknown): unknown {
  if ((al === null)) {
    return mp;
  } else {
    return xaUmacFwAlMap(tail(al), (mp.has(head(head(al))) ? mp : mapPut(mp, head(head(al)), tail(head(al)))));
  }
}

/** Build `mod -> (bare-name -> qualified-sym)` resolution map from `ral`. */
// local
function xaUmacFwRmap(rl: unknown, mp: unknown): unknown {
  if ((rl === null)) {
    return mp;
  } else {
    return xaUmacFwRmap(tail(rl), (
      mp.has(head(head(rl)))
        ? mp
        : mapPut(mp, head(head(rl)), xaUmacFwAlMap(tail(head(rl)), new Map()))
    ));
  }
}

/** Build `priv-sym -> owning-mod` map from AVL `privmap`. */
// local
function xaUmacFwPrivMap(privmap: unknown): unknown {
  if ((privmap === null)) {
    return new Map();
  } else {
    return xaUmacFwAlMap(xaUmacPrivPairs(xaAvlKeysStk([privmap], null), privmap, null), new Map());
  }
}

/**
 * Expand one macro call `(hn . args)` via the direct host evaluator under strict input node/depth caps, per-call and
 * cumulative allocation byte caps, and bounded hygiene + module resolution; advances `st` (`#(mid tot gm fuel mem)`).
 */
// local
function xaUmacFwInvoke(hn: unknown, args: unknown, lex: unknown, ctx: unknown, st: unknown): unknown {
  const mid = al_at(st, 0n);
  const tot = al_at(st, 1n);
  const gm = al_at(st, 2n);
  const fuel = al_at(st, 3n);
  const wmem = al_at(st, 4n);
  if (((tot >= 200000n) ||
    (wmem <= 0n) ||
    (!(al_truthy(xaUmacFwArgOkP([cons(args, 0n)], 16384n, 256n)))))) {
    return null;
  } else {
    const cmem = ((wmem < 16777216n) ? wmem : 16777216n);
    const ev = xaFevCallMacro(hn, args, mid, al_at(ctx, 0n), fuel, cmem);
    if ((ev === null)) {
      return null;
    } else {
      const ex = nth(1n, ev);
      const remFuel = nth(2n, ev);
      const remWmem = al_wrap((wmem - al_wrap((cmem - nth(3n, ev)))));
      const bud0 = ((remFuel < 65536n) ? remFuel : 65536n);
      const cr = xaUmacFchkOutL([cons(ex, 0n)], args, mid, 0n, hn, ctx, gm, bud0);
      if ((cr === null)) {
        return null;
      } else {
        const mr = xaUmacFmrOut(ex, hn, lex, ctx);
        const f2 = al_wrap((remFuel - al_wrap((bud0 - tail(cr)))));
        if (((mr === null) || (f2 <= 0n) || (remWmem <= 0n))) {
          return null;
        } else {
          return cons(tail(mr), [(mid + 1n), al_wrap((tot + 1n)), head(cr), f2, remWmem]);
        }
      }
    }
  }
}

/**
 * CPS expression-level macro walker helpers mirroring `__xam_qq_ev`, `__xam_ev_let`, `__xam_ev_cond`, `__xam_ev_case`,
 * `__xam_ev_match`, and `__xam_ev_tstep`; returns `(cons val st)` or `nil` on fallback.
 */
// local
function xaUmacFwQqEv(form: unknown, depth: unknown, lex: unknown, ctx: unknown, st: unknown, kstk: unknown): unknown {
  if ((pairp(form) === null)) {
    return xaUmacFwCo(form, ctx, st, kstk);
  } else {
    const hd = head(form);
    const tl = tail(form);
    if ((symbolp(hd) && al_equal(stringDowncase(al_str(hd)), "__xa_vec_lit"))) {
      if ((pairp(tl) === null)) {
        return xaUmacFwCo(form, ctx, st, kstk);
      } else {
        return xaUmacFwQqEv(head(tl), depth, lex, ctx, st, cons([17n, tail(tl), depth, lex], cons([14n, hd], kstk)));
      }
    } else if ((symbolp(hd) &&
      (al_equal(stringDowncase(al_str(hd)), "unquote") ||
        al_equal(stringDowncase(al_str(hd)), "unquote-splicing")) &&
      pairp(tl) &&
      (tail(tl) === null))) {
      if ((depth === 0n)) {
        return xaUmacFwEv(head(tl), lex, 0n, ctx, st, cons([15n, hd], kstk));
      } else {
        return xaUmacFwQqEv(head(tl), al_wrap((depth - 1n)), lex, ctx, st, cons([15n, hd], kstk));
      }
    } else if ((symbolp(hd) &&
      al_equal(stringDowncase(al_str(hd)), "quasiquote") &&
      pairp(tl) &&
      (tail(tl) === null))) {
      return xaUmacFwQqEv(head(tl), al_wrap((depth + 1n)), lex, ctx, st, cons([15n, hd], kstk));
    } else {
      return xaUmacFwQqEv(hd, depth, lex, ctx, st, cons([13n, tl, depth, lex], kstk));
    }
  }
}

/** Queue expression list `xs` onto compiled host walker continuation `kstk`. */
// local
function xaUmacFwEvList(xs: unknown, lex: unknown, ctx: unknown, st: unknown, kstk: unknown): unknown {
  if ((xs === null)) {
    return xaUmacFwCo(null, ctx, st, kstk);
  } else {
    return xaUmacFwEv(head(xs), lex, 0n, ctx, st, cons([0n, null, tail(xs), lex], kstk));
  }
}

/** Step through `let`/`let*`/`par-let` binding initializers in the compiled host walker. */
// local
function xaUmacFwLetStep(hd: unknown, nd: unknown, td: unknown, body: unknown, blex: unknown, isSt: unknown, olex: unknown, ctx: unknown, st: unknown, kstk: unknown): unknown {
  if ((td === null)) {
    return xaUmacFwEvList(body, blex, ctx, st, cons([1n, [hd, reverse(nd)]], kstk));
  } else {
    const b0 = head(td);
    const nlex = (al_truthy(isSt) ? blex : olex);
    if ((pairp(b0) && (xaUmacFwLen(b0, 0n) === 2n))) {
      return xaUmacFwEv(nth(1n, b0), nlex, 0n, ctx, st, cons([2n, hd, nd, tail(td), body, head(b0), xaUmacFwBindOne(head(b0), blex), isSt, olex], kstk));
    } else if ((pairp(b0) && (xaUmacFwLen(b0, 0n) === 1n))) {
      return xaUmacFwLetStep(hd, cons(b0, nd), tail(td), body, xaUmacFwBindOne(head(b0), blex), isSt, olex, ctx, st, kstk);
    } else if (symbolp(b0)) {
      return xaUmacFwLetStep(hd, cons(b0, nd), tail(td), body, xaUmacFwBindOne(b0, blex), isSt, olex, ctx, st, kstk);
    } else {
      return xaUmacFwEvList(body, blex, ctx, st, cons([1n, [hd, xaAppendFast(reverse(nd), td)]], kstk));
    }
  }
}

/** Expand one `match`/`recv-match` clause in the compiled host walker; returns `nil` on `record` pattern (fallback). */
// local
function xaUmacFwMatchCl(cl: unknown, done: unknown, rest: unknown, isrecv: unknown, lex: unknown, ctx: unknown, st: unknown, kstk: unknown): unknown {
  if (((pairp(cl) === null) || (xaUmacFwLen(cl, 0n) < 2n))) {
    return xaUmacFwCo(cl, ctx, st, cons([16n, done, rest, isrecv, lex], kstk));
  } else {
    const pat = head(cl);
    const crem = tail(cl);
    if ((al_truthy(isrecv) &&
      pairp(pat) &&
      symbolp(head(pat)) &&
      al_equal(stringDowncase(al_str(head(pat))), ":after") &&
      pairp(tail(pat)))) {
      return xaUmacFwEv(nth(1n, pat), lex, 0n, ctx, st, cons([10n, done, rest, head(pat), crem, isrecv, lex], kstk));
    } else {
      const nlex = xaUmacFwPatLex(pat, lex);
      if ((nlex === null)) {
        return null;
      } else if ((symbolp(head(crem)) &&
        al_equal(stringDowncase(al_str(head(crem))), ":when") &&
        pairp(tail(crem)) &&
        pairp(tail(tail(crem))))) {
        return xaUmacFwEv(nth(1n, crem), nlex, 0n, ctx, st, cons([8n, done, rest, pat, head(crem), tail(tail(crem)), isrecv, lex, nlex], kstk));
      } else {
        return xaUmacFwEvList(crem, nlex, ctx, st, cons([9n, done, rest, pat, null, isrecv, lex], kstk));
      }
    }
  }
}

/** Expand one `->>` step in the compiled host walker. */
// local
function xaUmacFwTstep(tstep: unknown, done: unknown, rest: unknown, lex: unknown, ctx: unknown, st: unknown, kstk: unknown): unknown {
  if ((pairp(tstep) && (xaUmacFwLen(tstep, 0n) >= 1n))) {
    if (symbolp(head(tstep))) {
      return xaUmacFwEvList(tail(tstep), lex, ctx, st, cons([12n, done, rest, head(tstep), true, lex], kstk));
    } else {
      return xaUmacFwEvList(tstep, lex, ctx, st, cons([12n, done, rest, null, null, lex], kstk));
    }
  } else {
    return xaUmacFwCo(tstep, ctx, st, cons([12n, done, rest, null, null, lex], kstk));
  }
}

/** Compiled host mirror of `__xam_ev`: expands expressions under lexical scope `lex` and returns `(cons val st)` or `nil`. */
// local
function xaUmacFwEv(expr: unknown, lex: unknown, step: unknown, ctx: unknown, st: unknown, kstk: unknown): unknown {
  if ((pairp(expr) === null)) {
    return xaUmacFwCo(expr, ctx, st, kstk);
  } else if (((step === 0n) && (xaUmacMentionsFastSpine(expr, null, al_at(ctx, 6n)) === null))) {
    return xaUmacFwCo(expr, ctx, st, kstk);
  } else if ((xaUmacFwLen(expr, 0n) < 0n)) {
    if ((symbolp(head(expr)) &&
      al_truthy(xaSbHasP(stringDowncase(al_str(head(expr))), al_at(ctx, 1n))) &&
      (!lex.has(stringDowncase(al_str(head(expr))))))) {
      return null;
    } else {
      return xaUmacFwCo(expr, ctx, st, kstk);
    }
  } else {
    const hd = head(expr);
    const args = tail(expr);
    if ((symbolp(hd) === null)) {
      return xaUmacFwEvList(expr, lex, ctx, st, kstk);
    } else {
      const hn = stringDowncase(al_str(hd));
      if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
        return xaUmacFwCo(expr, ctx, st, kstk);
      } else if ((al_equal(hn, "quasiquote") && pairp(args) && (tail(args) === null))) {
        return xaUmacFwQqEv(head(args), 0n, lex, ctx, st, cons([15n, hd], kstk));
      } else if ((al_truthy(xaSbHasP(hn, al_at(ctx, 1n))) && (!lex.has(hn)))) {
        if ((step >= 256n)) {
          return null;
        } else {
          const r = xaUmacFwInvoke(hn, args, lex, ctx, st);
          if ((r === null)) {
            return null;
          } else {
            return xaUmacFwEv(head(r), lex, al_wrap((step + 1n)), ctx, tail(r), kstk);
          }
        }
      } else if ((al_equal(hn, "let") || al_equal(hn, "par-let") || al_equal(hn, "let*"))) {
        if (pairp(args)) {
          if (((head(args) === null) || (pairp(head(args)) === null))) {
            return xaUmacFwEvList(tail(args), lex, ctx, st, cons([1n, [hd, head(args)]], kstk));
          } else {
            return xaUmacFwLetStep(hd, null, head(args), tail(args), lex, al_equal(hn, "let*"), lex, ctx, st, kstk);
          }
        } else {
          return xaUmacFwCo(expr, ctx, st, kstk);
        }
      } else if ((al_equal(hn, "bind") || al_equal(hn, "mv-let"))) {
        if ((pairp(args) && pairp(tail(args)))) {
          return xaUmacFwEv(nth(1n, args), lex, 0n, ctx, st, cons([3n, hd, head(args), tail(tail(args)), xaUmacFwBindPs(head(args), lex)], kstk));
        } else {
          return xaUmacFwCo(expr, ctx, st, kstk);
        }
      } else if (al_equal(hn, "lambda")) {
        if (pairp(args)) {
          const aft = tail(args);
          const blex = xaUmacFwBindPs(head(args), lex);
          if ((pairp(aft) && symbolp(head(aft)) && al_equal(al_str(head(aft)), "->") && pairp(tail(aft)))) {
            return xaUmacFwEvList(tail(tail(aft)), blex, ctx, st, cons([1n, [hd, head(args), head(aft), nth(1n, aft)]], kstk));
          } else {
            return xaUmacFwEvList(aft, blex, ctx, st, cons([1n, [hd, head(args)]], kstk));
          }
        } else {
          return xaUmacFwCo(expr, ctx, st, kstk);
        }
      } else if (al_equal(hn, "cond")) {
        if ((args === null)) {
          return xaUmacFwCo([hd], ctx, st, kstk);
        } else {
          const cl = head(args);
          if ((pairp(cl) && (xaUmacFwLen(cl, 0n) >= 1n))) {
            return xaUmacFwEvList(cl, lex, ctx, st, cons([5n, null, tail(args), lex], cons([1n, [hd]], kstk)));
          } else {
            return xaUmacFwCo(expr, ctx, st, kstk);
          }
        }
      } else if (al_equal(hn, "case")) {
        if (pairp(args)) {
          return xaUmacFwEv(head(args), lex, 0n, ctx, st, cons([4n, hd, tail(args), lex], kstk));
        } else {
          return xaUmacFwCo(expr, ctx, st, kstk);
        }
      } else if (al_equal(hn, "match")) {
        if (pairp(args)) {
          return xaUmacFwEv(head(args), lex, 0n, ctx, st, cons([7n, hd, tail(args), lex], kstk));
        } else {
          return xaUmacFwCo(expr, ctx, st, kstk);
        }
      } else if (al_equal(hn, "recv-match")) {
        if ((args === null)) {
          return xaUmacFwCo([hd], ctx, st, kstk);
        } else {
          return xaUmacFwMatchCl(head(args), null, tail(args), true, lex, ctx, st, cons([1n, [hd]], kstk));
        }
      } else if (al_equal(hn, "->>")) {
        if (pairp(args)) {
          return xaUmacFwEv(head(args), lex, 0n, ctx, st, cons([11n, hd, tail(args), lex], kstk));
        } else {
          return xaUmacFwCo(expr, ctx, st, kstk);
        }
      } else if ((pairp(args) && al_truthy(xaStrIn(hn, "if-some", "when-some", "if-match", "when-match")))) {
        return null;
      } else {
        return xaUmacFwEvList(args, lex, ctx, st, cons([1n, [hd]], kstk));
      }
    }
  }
}

/** Continuation dispatcher mirroring `__xam_co`; returns `(cons val st)` or `nil` on fallback. */
// local
function xaUmacFwCo(val: unknown, ctx: unknown, st: unknown, kstk: unknown): unknown {
  if ((kstk === null)) {
    return cons(val, st);
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const k = head(fr);
    if ((k === 0n)) {
      const nd = cons(val, nth(1n, fr));
      const td = nth(2n, fr);
      if ((td === null)) {
        return xaUmacFwCo(reverse(nd), ctx, st, rem);
      } else {
        return xaUmacFwEv(head(td), nth(3n, fr), 0n, ctx, st, cons([0n, nd, tail(td), nth(3n, fr)], rem));
      }
    } else if ((k === 1n)) {
      return xaUmacFwCo(xaAppendFast(nth(1n, fr), val), ctx, st, rem);
    } else if ((k === 2n)) {
      return xaUmacFwLetStep(nth(1n, fr), cons([nth(5n, fr), val], nth(2n, fr)), nth(3n, fr), nth(4n, fr), nth(6n, fr), nth(7n, fr), nth(8n, fr), ctx, st, rem);
    } else if ((k === 3n)) {
      return xaUmacFwEvList(nth(3n, fr), nth(4n, fr), ctx, st, cons([1n, [nth(1n, fr), nth(2n, fr), val]], rem));
    } else if ((k === 4n)) {
      const cls = nth(2n, fr);
      if ((cls === null)) {
        return xaUmacFwCo([nth(1n, fr), val], ctx, st, rem);
      } else {
        const cl = head(cls);
        if ((pairp(cl) && (xaUmacFwLen(cl, 0n) >= 1n))) {
          return xaUmacFwEvList(tail(cl), nth(3n, fr), ctx, st, cons([6n, null, tail(cls), head(cl), nth(3n, fr)], cons([1n, [nth(1n, fr), val]], rem)));
        } else {
          return xaUmacFwCo(xaAppendFast([nth(1n, fr), val], cls), ctx, st, rem);
        }
      }
    } else if ((k === 5n)) {
      const nd = cons(val, nth(1n, fr));
      const td = nth(2n, fr);
      if ((td === null)) {
        return xaUmacFwCo(reverse(nd), ctx, st, rem);
      } else {
        const cl = head(td);
        if ((pairp(cl) && (xaUmacFwLen(cl, 0n) >= 1n))) {
          return xaUmacFwEvList(cl, nth(3n, fr), ctx, st, cons([5n, nd, tail(td), nth(3n, fr)], rem));
        } else {
          return xaUmacFwCo(xaAppendFast(reverse(nd), td), ctx, st, rem);
        }
      }
    } else if ((k === 6n)) {
      const nd = cons(cons(nth(3n, fr), val), nth(1n, fr));
      const td = nth(2n, fr);
      if ((td === null)) {
        return xaUmacFwCo(reverse(nd), ctx, st, rem);
      } else {
        const cl = head(td);
        if ((pairp(cl) && (xaUmacFwLen(cl, 0n) >= 1n))) {
          return xaUmacFwEvList(tail(cl), nth(4n, fr), ctx, st, cons([6n, nd, tail(td), head(cl), nth(4n, fr)], rem));
        } else {
          return xaUmacFwCo(xaAppendFast(reverse(nd), td), ctx, st, rem);
        }
      }
    } else if ((k === 7n)) {
      const cls = nth(2n, fr);
      if ((cls === null)) {
        return xaUmacFwCo([nth(1n, fr), val], ctx, st, rem);
      } else {
        return xaUmacFwMatchCl(head(cls), null, tail(cls), null, nth(3n, fr), ctx, st, cons([1n, [nth(1n, fr), val]], rem));
      }
    } else if ((k === 8n)) {
      return xaUmacFwEvList(nth(5n, fr), nth(8n, fr), ctx, st, cons([9n, nth(1n, fr), nth(2n, fr), nth(3n, fr), [nth(4n, fr), val], nth(6n, fr), nth(7n, fr)], rem));
    } else if ((k === 9n)) {
      const cl = cons(nth(3n, fr), xaAppendFast(nth(4n, fr), val));
      const nd = cons(cl, nth(1n, fr));
      const td = nth(2n, fr);
      if ((td === null)) {
        return xaUmacFwCo(reverse(nd), ctx, st, rem);
      } else {
        return xaUmacFwMatchCl(head(td), nd, tail(td), nth(5n, fr), nth(6n, fr), ctx, st, rem);
      }
    } else if ((k === 10n)) {
      return xaUmacFwEvList(nth(4n, fr), nth(6n, fr), ctx, st, cons([9n, nth(1n, fr), nth(2n, fr), [nth(3n, fr), val], null, nth(5n, fr), nth(6n, fr)], rem));
    } else if ((k === 11n)) {
      const td = nth(2n, fr);
      if ((td === null)) {
        return xaUmacFwCo([nth(1n, fr), val], ctx, st, rem);
      } else {
        return xaUmacFwTstep(head(td), null, tail(td), nth(3n, fr), ctx, st, cons([1n, [nth(1n, fr), val]], rem));
      }
    } else if ((k === 12n)) {
      const st0 = (al_truthy(nth(4n, fr)) ? cons(nth(3n, fr), val) : val);
      const nd = cons(st0, nth(1n, fr));
      const td = nth(2n, fr);
      if ((td === null)) {
        return xaUmacFwCo(reverse(nd), ctx, st, rem);
      } else {
        return xaUmacFwTstep(head(td), nd, tail(td), nth(5n, fr), ctx, st, rem);
      }
    } else if ((k === 13n)) {
      return xaUmacFwQqEv(nth(1n, fr), nth(2n, fr), nth(3n, fr), ctx, st, cons([14n, val], rem));
    } else if ((k === 14n)) {
      return xaUmacFwCo(cons(nth(1n, fr), val), ctx, st, rem);
    } else if ((k === 15n)) {
      return xaUmacFwCo([nth(1n, fr), val], ctx, st, rem);
    } else if ((k === 17n)) {
      const xs = nth(1n, fr);
      if ((pairp(xs) === null)) {
        return xaUmacFwCo(cons(val, xs), ctx, st, rem);
      } else {
        return xaUmacFwQqEv(head(xs), nth(2n, fr), nth(3n, fr), ctx, st, cons([17n, tail(xs), nth(2n, fr), nth(3n, fr)], cons([14n, val], rem)));
      }
    } else {
      const nd = cons(val, nth(1n, fr));
      const td = nth(2n, fr);
      if ((td === null)) {
        return xaUmacFwCo(reverse(nd), ctx, st, rem);
      } else {
        return xaUmacFwMatchCl(head(td), nd, tail(td), nth(3n, fr), nth(4n, fr), ctx, st, rem);
      }
    }
  }
}

/** Extract module context from a top-level `def` header (mirror of `__xam_def_ctx`). */
// local
function xaUmacFwDefCtx(own: unknown, hdr: unknown): unknown {
  if ((!(own === null))) {
    return own;
  } else {
    const s = (pairp(hdr) ? head(hdr) : hdr);
    if (((s === null) || (symbolp(s) === null))) {
      return null;
    } else {
      const nm = stringDowncase(al_str(s));
      const i = xaModLastSlash(nm, 0n, -1n);
      if (((i <= 0n) ||
        (stringFind((nm + "/"), "/", al_wrap((i + 1n))) === al_wrap((i + 1n))) ||
        (stringFind(nm, "__xam_", 0n) === 0n) ||
        (stringFind(nm, "__xa_mh_", al_wrap((i + 1n))) === al_wrap((i + 1n))))) {
        return null;
      } else {
        return al_sub(nm, 0n, i);
      }
    }
  }
}

/** Build initial lexical map carrying optional module owner under integer key `0`. */
// local
function xaUmacFwCtx(m: unknown): unknown {
  if ((m === null)) {
    return new Map();
  } else {
    return mapPut(new Map(), 0n, m);
  }
}

/** Expand parameter refinement predicates in `ps` under `lex`; returns `(cons ps2 st2)` or `nil`. */
// local
function xaUmacFwExpPs(ps: unknown, lex: unknown, ctx: unknown, st: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return cons(reverse(acc), st);
  } else {
    const p = head(ps);
    if ((pairp(p) && (xaUmacFwLen(p, 0n) === 3n))) {
      const r = xaUmacFwEv(nth(2n, p), lex, 0n, ctx, st, null);
      if ((r === null)) {
        return null;
      } else {
        return xaUmacFwExpPs(tail(ps), lex, ctx, tail(r), cons([head(p), nth(1n, p), head(r)], acc));
      }
    } else {
      return xaUmacFwExpPs(tail(ps), lex, ctx, st, cons(p, acc));
    }
  }
}

/** Exact mirror of `__xam_has_res_l`: true when `result` appears unquoted inside return refinement candidate `stk`. */
// local
function xaUmacFwHasResL(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (symbolp(x)) {
      if (al_equal(stringDowncase(al_str(x)), "result")) {
        return true;
      } else {
        return xaUmacFwHasResL(rem);
      }
    } else if (pairp(x)) {
      const hd = head(x);
      if ((symbolp(hd) &&
        (al_equal(stringDowncase(al_str(hd)), "quote") ||
          al_equal(stringDowncase(al_str(hd)), "__xa_vec_lit")))) {
        return xaUmacFwHasResL(rem);
      } else {
        return xaUmacFwHasResL(cons(head(x), cons(tail(x), rem)));
      }
    } else {
      return xaUmacFwHasResL(rem);
    }
  }
}

/** Exact mirror of `__xam_ret_ref_p`: true when a 2-element return type `(T pred)` carries an expandable refinement. */
// local
function xaUmacFwRetRefP(rt: unknown): unknown {
  if ((pairp(rt) && (xaUmacFwLen(rt, 0n) === 2n) && pairp(nth(1n, rt)))) {
    const t0 = head(rt);
    const p0 = nth(1n, rt);
    if ((symbolp(t0) && (!(t0 === null)))) {
      const ts = stringDowncase(al_str(t0));
      if (al_truthy(xaStrIn(ts, "values", "fn", "function", "struct", "?", "tuple", "record", "!record"))) {
        return null;
      } else if (al_truthy(xaStrIn(ts, "list", "vec", "pvec", "!vec", "map", "!map", "pair", "future"))) {
        return al_or(
          xaUmacFwHasResL([p0]),
          () => (
            pairp(p0)
              ? (
                symbolp(head(p0))
                  ? xaStrIn(
                    stringDowncase(al_str(head(p0))),
                    "=",
                    "<",
                    ">",
                    "<=",
                    ">=",
                    "fx=",
                    "fx<",
                    "fx>",
                    "fx<=",
                    "fx>=",
                    "f64=",
                    "f64<",
                    "f64>",
                    "f64<=",
                    "f64>=",
                    "and",
                    "or",
                    "not",
                    "eq",
                    "equal",
                    "null",
                    "pairp",
                    "vecp",
                    "pvecp",
                    "mapp",
                    "numberp",
                    "stringp",
                    "symbolp",
                    "futurep"
                  )
                  : null
              )
              : null
          )
        );
      } else {
        return true;
      }
    } else {
      return true;
    }
  } else {
    return null;
  }
}

/** Expand return refinement + capability + body tail of a `def` form (mirror of `__xam_exp_rest`); returns `(cons rest2 st2)` or `nil`. */
// local
function xaUmacFwExpRest(rest: unknown, lex: unknown, ctx: unknown, st: unknown): unknown {
  if ((pairp(rest) &&
    symbolp(head(rest)) &&
    al_equal(al_str(head(rest)), "->") &&
    pairp(tail(rest)) &&
    pairp(tail(tail(rest))))) {
    const rt = nth(1n, rest);
    const aft = tail(tail(rest));
    const rt2 = (
      al_truthy(xaUmacFwRetRefP(rt))
        ? (() => {
          const r0 = xaUmacFwEv(nth(1n, rt), mapPut(lex, "result", true), 0n, ctx, st, null);
          if ((r0 === null)) {
            return null;
          } else {
            return cons([head(rt), head(r0)], tail(r0));
          }
        })()
        : cons(rt, st)
    );
    if ((rt2 === null)) {
      return null;
    } else if ((pairp(aft) && al_truthy(xaUmacCapSpecP(head(aft))) && pairp(tail(aft)))) {
      const r1 = xaUmacFwEvList(tail(aft), lex, ctx, tail(rt2), null);
      if ((r1 === null)) {
        return null;
      } else {
        return cons(cons(head(rest), cons(head(rt2), cons(head(aft), head(r1)))), tail(r1));
      }
    } else {
      const r1 = xaUmacFwEvList(aft, lex, ctx, tail(rt2), null);
      if ((r1 === null)) {
        return null;
      } else {
        return cons(cons(head(rest), cons(head(rt2), head(r1))), tail(r1));
      }
    }
  } else if ((pairp(rest) && al_truthy(xaUmacCapSpecP(head(rest))) && pairp(tail(rest)))) {
    const r1 = xaUmacFwEvList(tail(rest), lex, ctx, st, null);
    if ((r1 === null)) {
      return null;
    } else {
      return cons(cons(head(rest), head(r1)), tail(r1));
    }
  } else {
    return xaUmacFwEvList(rest, lex, ctx, st, null);
  }
}

/** Expand a top-level macro call chain (mirror of `__xam_exp_top_mac`); returns `(cons ef st2)` or `nil`. */
// local
function xaUmacFwTopMac(f: unknown, step: unknown, lex: unknown, ctx: unknown, st: unknown): unknown {
  if ((pairp(f) &&
    symbolp(head(f)) &&
    al_truthy(xaSbHasP(stringDowncase(al_str(head(f))), al_at(ctx, 1n))))) {
    if (((xaUmacFwLen(f, 0n) < 0n) || (step >= 256n))) {
      return null;
    } else {
      const r = xaUmacFwInvoke(stringDowncase(al_str(head(f))), tail(f), lex, ctx, st);
      if ((r === null)) {
        return null;
      } else {
        return xaUmacFwTopMac(head(r), al_wrap((step + 1n)), lex, ctx, tail(r));
      }
    }
  } else {
    return cons(f, st);
  }
}

/** Wrap expanded forms `xs` in `(__xa_mod_top own form)` onto `acc`. */
// local
function xaUmacFwWrapMtop(own: unknown, xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaUmacFwWrapMtop(own, tail(xs), cons([sym("__xa_mod_top"), own, head(xs)], acc));
  }
}

/**
 * Tail-recursive top-level walker mirroring `__xam_tl` with explicit `tk` stack for `impl` and `__xa_mod_top`;
 * returns `(cons forms st)` or `nil` on fallback.
 */
// local
function xaUmacFwTl(todo: unknown, acc: unknown, own: unknown, ctx: unknown, st: unknown, tk: unknown): unknown {
  if ((todo === null)) {
    const done = reverse(acc);
    if ((tk === null)) {
      return cons(done, st);
    } else {
      const fr = head(tk);
      const rtk = tail(tk);
      if ((head(fr) === 0n)) {
        return xaUmacFwTl(nth(1n, fr), cons(cons(nth(2n, fr), cons(nth(3n, fr), done)), nth(4n, fr)), nth(5n, fr), ctx, st, rtk);
      } else {
        return xaUmacFwTl(nth(1n, fr), xaUmacFwWrapMtop(nth(2n, fr), done, nth(3n, fr)), nth(4n, fr), ctx, st, rtk);
      }
    }
  } else {
    const f = head(todo);
    const rem = tail(todo);
    if ((pairp(f) && symbolp(head(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if ((al_equal(hn, "module") ||
        al_equal(hn, "import") ||
        al_equal(hn, "defmacro") ||
        al_equal(hn, "law") ||
        al_equal(hn, "bidi-law") ||
        al_equal(hn, "verify-theorem"))) {
        return null;
      } else if (al_truthy(xaSbHasP(hn, al_at(ctx, 1n)))) {
        const r = xaUmacFwTopMac(f, 0n, xaUmacFwCtx(own), ctx, st);
        if ((r === null)) {
          return null;
        } else {
          const ef = head(r);
          const st1 = tail(r);
          if ((pairp(ef) &&
            symbolp(head(ef)) &&
            al_equal(stringDowncase(al_str(head(ef))), "progn") &&
            (xaUmacFwLen(ef, 0n) >= 1n))) {
            return xaUmacFwTl(xaAppendFast(tail(ef), rem), acc, own, ctx, st1, tk);
          } else {
            return xaUmacFwTl(cons(ef, rem), acc, own, ctx, st1, tk);
          }
        }
      } else if ((al_equal(hn, "progn") && (xaUmacFwLen(f, 0n) >= 1n))) {
        return xaUmacFwTl(xaAppendFast(tail(f), rem), acc, own, ctx, st, tk);
      } else if (al_truthy(xaStrIn(
        hn,
        "struct",
        "defstruct",
        "data",
        "type",
        "trait",
        "export",
        "extern-c",
        "export-c",
        "__xa_struct_meta",
        "__xa_data_meta",
        "__xa_mod_priv_meta"
      ))) {
        return xaUmacFwTl(rem, cons(f, acc), own, ctx, st, tk);
      } else if ((xaUmacMentionsFastSpine(f, null, al_at(ctx, 6n)) === null)) {
        return xaUmacFwTl(rem, cons(f, acc), own, ctx, st, tk);
      } else if ((al_equal(hn, "impl") && (xaUmacFwLen(f, 0n) >= 2n))) {
        return xaUmacFwTl(tail(tail(f)), null, own, ctx, st, cons([0n, rem, head(f), nth(1n, f), acc, own], tk));
      } else if (((al_equal(hn, "def") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun-local")) &&
        (xaUmacFwLen(f, 0n) >= 4n))) {
        const ps = nth(2n, f);
        const lex = xaUmacFwBindPs(ps, xaUmacFwCtx(xaUmacFwDefCtx(own, nth(1n, f))));
        const pr = xaUmacFwExpPs(ps, lex, ctx, st, null);
        if ((pr === null)) {
          return null;
        } else {
          const rr = xaUmacFwExpRest(tail(tail(tail(f))), lex, ctx, tail(pr));
          if ((rr === null)) {
            return null;
          } else {
            return xaUmacFwTl(rem, cons(cons(head(f), cons(nth(1n, f), cons(head(pr), head(rr)))), acc), own, ctx, tail(rr), tk);
          }
        }
      } else if ((al_equal(hn, "__xa_mod_top") && (xaUmacFwLen(f, 0n) === 3n))) {
        return xaUmacFwTl([nth(2n, f)], null, nth(1n, f), ctx, st, cons([1n, rem, nth(1n, f), acc, own], tk));
      } else {
        const r = xaUmacFwEv(f, xaUmacFwCtx(own), 0n, ctx, st, null);
        if ((r === null)) {
          return null;
        } else {
          return xaUmacFwTl(rem, cons(head(r), acc), own, ctx, tail(r), tk);
        }
      }
    } else if ((xaUmacMentionsFastSpine(f, null, al_at(ctx, 6n)) === null)) {
      return xaUmacFwTl(rem, cons(f, acc), own, ctx, st, tk);
    } else {
      const r = xaUmacFwEv(f, xaUmacFwCtx(own), 0n, ctx, st, null);
      if ((r === null)) {
        return null;
      } else {
        return xaUmacFwTl(rem, cons(head(r), acc), own, ctx, tail(r), tk);
      }
    }
  }
}

/** Expand every `(idx . form)` item of `work` directly in host code; returns `(list amap mid tot gm rem-fuel)` or `nil`. */
// local
function xaUmacFwWorkLoop(work: unknown, amap: unknown, ctx: unknown, st: unknown): unknown {
  if ((work === null)) {
    return [amap, al_at(st, 0n), al_at(st, 1n), al_at(st, 2n), al_at(st, 3n)];
  } else {
    const p = head(work);
    const r = xaUmacFwTl([tail(p)], null, null, ctx, st, null);
    if ((r === null)) {
      return null;
    } else {
      return xaUmacFwWorkLoop(tail(work), xaAvlPut(al_str(head(p)), head(r), amap), ctx, tail(r));
    }
  }
}

/**
 * Attempt direct pure host macro expansion for one wave under global fuel budget `left`; returns
 * `(list amap nid ntot gm rem-left)` on success, or `nil` to fall back seamlessly to the sandbox JIT.
 */
// local
function xaUmacFastExecWave(ready: unknown, helpers: unknown, work: unknown, forms: unknown, startId: unknown, privmap: unknown, mmodAl: unknown, ral: unknown, rset: unknown, rmeta: unknown, defidsMap: unknown, prevGm: unknown, left: unknown): unknown {
  if ((left <= 0n)) {
    return null;
  } else {
    const fenv = xaFevBuildEnv(ready, helpers, forms);
    if ((fenv === null)) {
      return null;
    } else {
      const wcap = ((left < 20000000n) ? left : 20000000n);
      const ctx = [
        fenv,
        rset,
        xaUmacFwPrivMap(privmap),
        xaUmacFwAlMap(mmodAl, new Map()),
        defidsMap,
        xaUmacFwRmap(ral, new Map()),
        rmeta
      ];
      const gm0 = (
        (!(prevGm === null))
          ? prevGm
          : xaUmacFwIdsPut(xaUmacMgUniqLoop([forms], null, null), xaUmacFwMgc(work, null, new Map()))
      );
      const st0 = [startId, 0n, gm0, wcap, 33554432n];
      const res = xaUmacFwWorkLoop(work, null, ctx, st0);
      if ((res === null)) {
        return null;
      } else {
        const used = (wcap - nth(4n, res));
        const remLeft = ((left > used) ? (left - used) : 0n);
        return [nth(0n, res), nth(1n, res), nth(2n, res), nth(3n, res), remLeft];
      }
    }
  }
}

/**
 * Materialize the sandbox bundle `(helpers + compiled macros + walker)` lazily only when the direct host fast path
 * cannot handle a wave (e.g., complex helpers, shadowed builtins, errors, or fuel/depth fallbacks).
 */
// local
function xaUmacBuildBundle(ready: unknown, helpers: unknown, privmap: unknown, hasauth: unknown, authcounts: unknown, preMset: unknown, ral: unknown): unknown {
  const crMacs = xaUmacCompileReady(ready, 0n, null, null, null, null, privmap, hasauth, authcounts, preMset, null, ral);
  const macFns = head(crMacs);
  const walker = xaStdParseLisp(xaUmacWalkerSrc());
  return xaAppendFast(helpers, xaAppendFast(macFns, walker));
}

/**
 * Plan one macro-expansion wave lazily (without compiling macro ASTs or parsing `xa-umac-walker-src` unless fallback
 * runs); returns `(t . (ready helpers skel work rset privmap hasauth authcounts pre-mset mmod-al ral defids-map forms2 rmeta))`
 * or `(nil . err-msg)`.
 */
// local
function xaUmacPlanPassLazy(forms: unknown, allowPre: unknown, ifm: unknown): unknown {
  const _tmc = (al_truthy(allowPre) ? true : xaTrChkMacroCollide(forms, ifm));
  const col = xaUmacCollectMacros(forms, null, null);
  const allMset = head(col);
  const macs = tail(col);
  const hm = xaUmacIndexHelpersIn(forms, null, null, allowPre);
  const sp = xaUmacSplitReady(macs, allMset, head(hm), tail(hm), null, null, cons(null, null), null);
  const ready = nth(0n, sp);
  const helpers = nth(2n, sp);
  if ((ready === null)) {
    return cons(
      null,
      "Macro dependency cycle: no defmacro can compile without expanding another active defmacro"
    );
  } else {
    const _xchk1 = xaUmacChkNoXamIn(ready, allowPre);
    const _xchk2 = xaUmacChkNoXamIn(helpers, allowPre);
    const pmInfo = xaModFindPrivmeta(forms, null, null, null, null);
    const privmap = nth(1n, pmInfo);
    const hasauth = nth(2n, pmInfo);
    const authcounts = (al_truthy(hasauth) ? nth(3n, pmInfo) : null);
    const preMset = (al_truthy(allowPre) ? xaXaoBeforeSepMacs(forms, null) : null);
    const ral = xaUmacMresTable(forms, ready, preMset);
    const rmeta0 = xaUmacReadyMeta(ready, hasauth, authcounts, preMset, null, new Map());
    const mmodAl = nth(0n, rmeta0);
    const defidsMap = nth(1n, rmeta0);
    const ac2 = nth(2n, rmeta0);
    const forms2 = (al_truthy(hasauth) ? xaModUpdatePrivmeta(forms, ac2, null) : forms);
    const rset = xaUmacReadySet(ready, null);
    const rmeta = xaUmacBuildRmeta(ready, rset, 0n, 0n, 0n, null);
    const part = xaUmacPartitionFast(forms2, rmeta, 0n, null, null);
    return cons(
      true,
      [
        ready,
        helpers,
        head(part),
        tail(part),
        rset,
        privmap,
        hasauth,
        authcounts,
        preMset,
        mmodAl,
        ral,
        defidsMap,
        forms2,
        rmeta
      ]
    );
  }
}

/**
 * Plan one macro-expansion wave: reject any trait-method/macro collision (catching wave-generated macros), split ready
 * macros, compile dispatchers+walker bundle, and partition forms into work batches.
 */
export function xaUmacPlanPassIf(forms: unknown, allowPre: unknown, ifm: unknown): unknown {
  const pl = xaUmacPlanPassLazy(forms, allowPre, ifm);
  if ((head(pl) === null)) {
    return pl;
  } else {
    const pi = tail(pl);
    const bundle = xaUmacBuildBundle(nth(0n, pi), nth(1n, pi), nth(5n, pi), nth(6n, pi), nth(7n, pi), nth(8n, pi), nth(10n, pi));
    return cons(true, [bundle, nth(2n, pi), nth(3n, pi), nth(4n, pi), nth(1n, pi)]);
  }
}

/** Plan a standard macro-expansion wave with `__xam_p*` placeholder names disallowed. */
export function xaUmacPlanPass(forms: unknown): unknown {
  return xaUmacPlanPassIf(forms, null, null);
}

/** Internal wave loop threading optional cached gensym-owner map `prev-gm` across consecutive fast-path waves. */
// local
/** @caps !jit */
function xaUmacRunPassCoreGm(forms: unknown, startId: unknown, passNum: unknown, allowPre: unknown, hset: unknown, left: unknown, ifm: unknown, seenUnit: unknown, impUnqual: unknown, prevGm: unknown): unknown {
  const uforms = (al_truthy(allowPre) ? xaXaoAfterSep(forms) : forms);
  const seenUnit2 = xaTrMacroNames(uforms, seenUnit);
  const _tmc = xaTrChkMacroSet(uforms, ifm, seenUnit2);
  const _tic = xaTrChkUnqualImports(uforms, ifm, impUnqual);
  const _tnc = xaUmacChkTraitNames(uforms, impUnqual);
  if ((xaUmacHasDefmacroP(forms) === null)) {
    return cons(true, [forms, hset, seenUnit2]);
  } else if ((passNum >= 16n)) {
    return cons(null, "Macro expansion meta-pass limit exceeded (max 16)");
  } else {
    const _pchk = (al_equal(passNum, 0n) ? xaModChkPrivsPre(uforms) : true);
    const plan = xaUmacPlanPassLazy(forms, allowPre, ifm);
    if ((head(plan) === null)) {
      return plan;
    } else {
      const pi = tail(plan);
      const ready = nth(0n, pi);
      const helpers = nth(1n, pi);
      const skel = nth(2n, pi);
      const work = nth(3n, pi);
      const rset = nth(4n, pi);
      const hset2 = xaUmacRecordPrivHelpers(helpers, hset);
      const fast = xaUmacFastExecWave(ready, helpers, work, nth(12n, pi), startId, nth(5n, pi), nth(9n, pi), nth(10n, pi), rset, nth(13n, pi), nth(11n, pi), prevGm, left);
      if ((!(fast === null))) {
        const nforms = xaUmacSpliceSkel(skel, nth(0n, fast), null);
        return xaUmacRunPassCoreGm(nforms, nth(1n, fast), (passNum + 1n), allowPre, hset2, nth(4n, fast), ifm, seenUnit2, impUnqual, nth(3n, fast));
      } else {
        const bundle = xaUmacBuildBundle(ready, helpers, nth(5n, pi), nth(6n, pi), nth(7n, pi), nth(8n, pi), nth(10n, pi));
        const smgs = xaUmacMgUniqLoop([forms], null, null);
        const bres = xaUmacExecBatches(bundle, work, startId, 0n, null, true, 512n, left, rset, smgs);
        if ((head(bres) === null)) {
          return bres;
        } else {
          const bo = tail(bres);
          const nforms = xaUmacSpliceSkel(skel, nth(0n, bo), null);
          return xaUmacRunPassCoreGm(nforms, nth(1n, bo), (passNum + 1n), allowPre, hset2, nth(3n, bo), ifm, seenUnit2, impUnqual, null);
        }
      }
    }
  }
}

/**
 * Execute iterative macro-expansion waves (up to 16 passes), preferring the direct pure host fast path when eligible
 * and falling back seamlessly to sandbox batches, tracking every macro name defined in the unit across all waves.
 * Returns `(t final-forms hset seen-unit)` or `(nil . err-msg)`.
 */
/** @caps !jit */
export function xaUmacRunPassCore(forms: unknown, startId: unknown, passNum: unknown, allowPre: unknown, hset: unknown, left: unknown, ifm: unknown, seenUnit: unknown, impUnqual: unknown): unknown {
  return xaUmacRunPassCoreGm(forms, startId, passNum, allowPre, hset, left, ifm, seenUnit, impUnqual, null);
}

/**
 * Execute iterative macro-expansion waves (up to 16 passes) in sandbox batches, checking trait/macro collisions
 * against both `forms` and sibling metadata `ifm` on every wave and accumulating private macro helper candidates.
 */
/** @caps !jit */
export function xaUmacRunPassIf(forms: unknown, startId: unknown, passNum: unknown, allowPre: unknown, hset: unknown, left: unknown, ifm: unknown): unknown {
  const res = xaUmacRunPassCore(forms, startId, passNum, allowPre, hset, left, ifm, null, null);
  if ((head(res) === null)) {
    return res;
  } else {
    return cons(true, cons(nth(0n, tail(res)), nth(1n, tail(res))));
  }
}

/** Execute iterative macro-expansion waves with no sibling interface metadata. */
/** @caps !jit */
export function xaUmacRunPassH(forms: unknown, startId: unknown, passNum: unknown, allowPre: unknown, hset: unknown, left: unknown): unknown {
  return xaUmacRunPassIf(forms, startId, passNum, allowPre, hset, left, null);
}

/**
 * Exception-safe (`xa-try`) iterative wave loop tracking cumulative macros `seen-all` and top-level unqualified
 * imports `imp-unqual` across every wave and on the final post-expansion forms for daemon/JIT builds. When
 * `mpm-allowed` is non-nil (Tier-1 private-module expansion), any Wave >= 1 macro input introducing a new
 * unqualified non-gensym symbol absent from the original source fails closed so dynamic multi-wave synthesis cannot
 * bypass caller ambient-shadow checks.
 */
/** @caps (!try !jit) */
export function xaUmacRunPassTryMpm(forms: unknown, startId: unknown, passNum: unknown, hset: unknown, left: unknown, seenAll: unknown, impUnqual: unknown, mpmAllowed: unknown): unknown {
  const htry = xaTry(
    (() => {
      const seen2 = xaTrMacroNames(forms, seenAll);
      const _tmc = xaTrChkMacroSet(forms, null, seen2);
      const _tic = xaTrChkUnqualImports(forms, null, impUnqual);
      const _tnc = xaUmacChkTraitNames(forms, impUnqual);
      const hasm = xaUmacHasDefmacroP(forms);
      const _symc = (
        (al_truthy(hasm) && (passNum > 0n) && (!(mpmAllowed === null)))
          ? xaMpmChkWaveSymsLoop([forms], mpmAllowed)
          : true
      );
      return cons(hasm, seen2);
    })
  );
  if ((!(al_equal(al_at(htry, 0n), sym("ok"))))) {
    return cons(null, (stringp(al_at(htry, 1n)) ? al_at(htry, 1n) : formatSexp(al_at(htry, 1n))));
  } else if ((head(al_at(htry, 1n)) === null)) {
    return cons(true, cons(forms, hset));
  } else if ((passNum >= 16n)) {
    return cons(null, "Macro expansion meta-pass limit exceeded (max 16)");
  } else {
    const seen2 = tail(al_at(htry, 1n));
    const ptry = xaTry(
      (() => {
        const _pchk = (al_equal(passNum, 0n) ? xaModChkPrivsPre(forms) : true);
        return xaUmacPlanPassLazy(forms, null, null);
      })
    );
    if ((!(al_equal(al_at(ptry, 0n), sym("ok"))))) {
      return cons(null, (stringp(al_at(ptry, 1n)) ? al_at(ptry, 1n) : formatSexp(al_at(ptry, 1n))));
    } else {
      const plan = al_at(ptry, 1n);
      if ((head(plan) === null)) {
        return plan;
      } else {
        const pi = tail(plan);
        const ready = nth(0n, pi);
        const helpers = nth(1n, pi);
        const skel = nth(2n, pi);
        const work = nth(3n, pi);
        const rset = nth(4n, pi);
        const hset2 = xaUmacRecordPrivHelpers(helpers, hset);
        const ftry = xaTry(
          (() => {
            return xaUmacFastExecWave(ready, helpers, work, nth(12n, pi), startId, nth(5n, pi), nth(9n, pi), nth(10n, pi), rset, nth(13n, pi), nth(11n, pi), null, left);
          })
        );
        const fast = (al_equal(al_at(ftry, 0n), sym("ok")) ? al_at(ftry, 1n) : null);
        if ((!(fast === null))) {
          const stry = xaTry(
            (() => {
              return xaUmacSpliceSkel(skel, nth(0n, fast), null);
            })
          );
          if ((!(al_equal(al_at(stry, 0n), sym("ok"))))) {
            return cons(null, (stringp(al_at(stry, 1n)) ? al_at(stry, 1n) : formatSexp(al_at(stry, 1n))));
          } else {
            return xaUmacRunPassTryMpm(al_at(stry, 1n), nth(1n, fast), (passNum + 1n), hset2, nth(4n, fast), seen2, impUnqual, mpmAllowed);
          }
        } else {
          const btry = xaTry(
            (() => {
              return xaUmacBuildBundle(ready, helpers, nth(5n, pi), nth(6n, pi), nth(7n, pi), nth(8n, pi), nth(10n, pi));
            })
          );
          if ((!(al_equal(al_at(btry, 0n), sym("ok"))))) {
            return cons(null, (stringp(al_at(btry, 1n)) ? al_at(btry, 1n) : formatSexp(al_at(btry, 1n))));
          } else {
            const smgs = xaUmacMgUniqLoop([forms], null, null);
            const bres = xaUmacExecBatches(al_at(btry, 1n), work, startId, 0n, null, true, 512n, left, rset, smgs);
            if ((head(bres) === null)) {
              return bres;
            } else {
              const bo = tail(bres);
              const stry = xaTry(
                (() => {
                  return xaUmacSpliceSkel(skel, nth(0n, bo), null);
                })
              );
              if ((!(al_equal(al_at(stry, 0n), sym("ok"))))) {
                return cons(null, (stringp(al_at(stry, 1n)) ? al_at(stry, 1n) : formatSexp(al_at(stry, 1n))));
              } else {
                return xaUmacRunPassTryMpm(al_at(stry, 1n), nth(1n, bo), (passNum + 1n), hset2, nth(3n, bo), seen2, impUnqual, mpmAllowed);
              }
            }
          }
        }
      }
    }
  }
}

/**
 * Exception-safe (`xa-try`) iterative wave loop tracking cumulative macros `seen-all` and top-level unqualified
 * imports `imp-unqual` across every wave and on the final post-expansion forms for daemon/JIT builds.
 */
/** @caps (!try !jit) */
export function xaUmacRunPassTryCore(forms: unknown, startId: unknown, passNum: unknown, hset: unknown, left: unknown, seenAll: unknown, impUnqual: unknown): unknown {
  return xaUmacRunPassTryMpm(forms, startId, passNum, hset, left, seenAll, impUnqual, null);
}

/**
 * macro-time helper copies (`<mod>/__xa_mh_<name>`, see xa-mod-rw-def-copy) only serve the macro program: drop them
 * from the expanded program so the run-time code is exactly the module's own definitions
 */
export function xaMhCopyFormP(f: unknown): unknown {
  const fn = ((pairp(f) && symbolp(head(f)) && pairp(tail(f))) ? xaDefHdrName(nth(1n, f)) : null);
  return (
    (!(fn === null))
      ? (
        al_truthy((() => {
          const hn = stringDowncase(al_str(head(f)));
          return (
            al_equal(hn, "def") ||
            (al_equal(hn, "defun") || (al_equal(hn, "def-") || al_equal(hn, "defun-local")))
          );
        })())
          ? al_bool((stringFind(stringDowncase(al_str(fn)), "/__xa_mh_", 0n) >= 0n))
          : null
      )
      : null
  );
}

/** Filter out `<mod>/__xa_mh_*` macro-time helper copies from an expanded form list. */
export function xaMhStripLoop(forms: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return reverse(acc);
  } else if (al_truthy(xaMhCopyFormP(head(forms)))) {
    return xaMhStripLoop(tail(forms), acc);
  } else {
    return xaMhStripLoop(tail(forms), cons(head(forms), acc));
  }
}

/** Entry point removing module-internal macro-time helper copies after macro expansion finishes. */
export function xaMhStrip(forms: unknown): unknown {
  return xaMhStripLoop(forms, null);
}

/**
 * Privacy map of the `__xa_mod_priv_meta` record that module flattening put in macro-expanded `forms` (nil without
 * modules): enforcement strips the record before struct/data/trait expansion runs, so callers keep the map.
 */
export function xaUmacOutPrivmap(hasm: unknown, forms: unknown): unknown {
  if (al_truthy(hasm)) {
    return nth(1n, xaModFindPrivmeta(forms, null, null, null, null));
  } else {
    return null;
  }
}

/**
 * Give the helpers struct/data/trait expansion generated after a user-macro expansion stripped `__xa_mod_priv_meta`
 * (`make-*`, predicates, accessors, updaters, impl helpers, specializations of a private generic) the module privacy
 * the final enforcement of a macro-free build gives them, so `--no-macro-cache` matches a warm Tier-1 build byte for
 * byte.
 */
export function xaModLocalizeGenPrivs(forms: unknown, pm: unknown): unknown {
  return xaModLocalizePrivDefs(forms, pm, null);
}

/** Body of `xa-expand-user-macros-safe-opts` with fused prescan flags `pf` (`>= 0`) after `defmacro` detection. */
// local
/** @caps !jit */
function xaExpandUserMacrosSafeBodyPf(forms0: unknown, allowStash: unknown, ifm: unknown, pf: bigint): unknown {
  const pr = xaUmacPrepOptsPf(forms0, allowStash, ifm, pf);
  const hasm = nth(0n, pr);
  const mforms = nth(1n, pr);
  const startId = nth(2n, pr);
  const impUnqual = nth(3n, pr);
  const scope = nth(4n, pr);
  const zeroMg = nth(5n, pr);
  const res = xaUmacRunPassCoreGm(mforms, startId, 0n, null, null, xaUmacTotalFuel(), ifm, null, impUnqual, (al_truthy(zeroMg) ? new Map() : null));
  if ((head(res) === null)) {
    return res;
  } else {
    const out0 = nth(0n, tail(res));
    const hset = nth(1n, tail(res));
    const out1 = (al_truthy(hasm) ? xaModEnforcePrivs(xaMhStrip(out0)) : out0);
    const _chk = xaCheckNoInternalOpsOpts(out1, allowStash);
    const _msc = xaUmacChkScopeTraits(out1, scope);
    const out = xaUmacPruneDeadHelpers(out1, hset);
    return cons(true, cons(out, xaUmacOutPrivmap(hasm, out0)));
  }
}

/** Body of `xa-expand-user-macros-safe-opts` after `xa-umac-scan-mf-top` already confirmed a `defmacro` is present. */
// local
/** @caps !jit */
function xaExpandUserMacrosSafeBody(forms0: unknown, allowStash: unknown, ifm: unknown): unknown {
  return xaExpandUserMacrosSafeBodyPf(forms0, allowStash, ifm, -1n);
}

/**
 * Expand all user `defmacro` definitions safely in `--caps none` sandboxes, enforce module privacy, and prune
 * dead private helpers (optionally allowing host stash ops in trusted evaluator builds); returns
 * `(t forms . privmap)` (see `xa-umac-out-privmap`) or `(nil . err-msg)`.
 */
/** @caps !jit */
export function xaExpandUserMacrosSafeOpts(forms0: unknown, allowStash: unknown, ifm: unknown): unknown {
  if ((xaUmacScanMfTop(forms0, null, null) === null)) {
    return cons(true, cons(forms0, null));
  } else {
    return xaExpandUserMacrosSafeBody(forms0, allowStash, ifm);
  }
}

/**
 * Daemon-safe (`xa-try`) newtype desugar around `xa-expand-user-macros-try-core`, returning its `(t forms . privmap)`
 * or `(nil . err-msg)`, with macro-generated newtype declarations desugared too.
 */
/** @caps (!try !jit) */
export function xaExpandUserMacrosTry(forms0: unknown): unknown {
  const dtry = xaTry(
    (() => {
      return xaNtDesugarForms(forms0);
    })
  );
  if ((!(al_equal(al_at(dtry, 0n), sym("ok"))))) {
    return cons(null, (stringp(al_at(dtry, 1n)) ? al_at(dtry, 1n) : formatSexp(al_at(dtry, 1n))));
  } else {
    const r = xaExpandUserMacrosTryCore(al_at(dtry, 1n));
    if ((head(r) === null)) {
      return r;
    } else {
      const etry = xaTry(
        (() => {
          return xaNtDesugarForms(head(tail(r)));
        })
      );
      if (al_equal(al_at(etry, 0n), sym("ok"))) {
        return cons(true, cons(al_at(etry, 1n), tail(tail(r))));
      } else {
        return cons(null, (stringp(al_at(etry, 1n)) ? al_at(etry, 1n) : formatSexp(al_at(etry, 1n))));
      }
    }
  }
}

/** Daemon-safe (`xa-try`) entrypoint expanding user macros and returning `(t forms . privmap)` or `(nil . err-msg)`. */
/** @caps (!try !jit) */
export function xaExpandUserMacrosTryCore(forms0: unknown): unknown {
  const htry = xaTry(
    (() => {
      return xaUmacHasDefmacroP(forms0);
    })
  );
  if ((!(al_equal(al_at(htry, 0n), sym("ok"))))) {
    return cons(null, (stringp(al_at(htry, 1n)) ? al_at(htry, 1n) : formatSexp(al_at(htry, 1n))));
  } else if ((al_at(htry, 1n) === null)) {
    const xtry = xaTry(
      (() => {
        return xaUmacChkNoXamDefs(forms0);
      })
    );
    if (al_equal(al_at(xtry, 0n), sym("ok"))) {
      return cons(true, cons(forms0, null));
    } else {
      return cons(null, (stringp(al_at(xtry, 1n)) ? al_at(xtry, 1n) : formatSexp(al_at(xtry, 1n))));
    }
  } else {
    const ptry = xaTry(
      (() => {
        return xaUmacPrep(forms0);
      })
    );
    if ((!(al_equal(al_at(ptry, 0n), sym("ok"))))) {
      return cons(null, (stringp(al_at(ptry, 1n)) ? al_at(ptry, 1n) : formatSexp(al_at(ptry, 1n))));
    } else {
      const pr = al_at(ptry, 1n);
      const hasm = nth(0n, pr);
      const mforms = nth(1n, pr);
      const startId = nth(2n, pr);
      const impUnqual = nth(3n, pr);
      const scope = nth(4n, pr);
      const res = xaUmacRunPassTryCore(mforms, startId, 0n, null, xaUmacTotalFuel(), null, impUnqual);
      if ((head(res) === null)) {
        return res;
      } else {
        const etry = xaTry(
          (() => {
            const out0 = head(tail(res));
            const hset = tail(tail(res));
            const out1 = (al_truthy(hasm) ? xaModEnforcePrivs(xaMhStrip(out0)) : out0);
            const _chk = xaCheckNoInternalOps(out1);
            const _msc = xaUmacChkScopeTraits(out1, scope);
            return cons(xaUmacPruneDeadHelpers(out1, hset), xaUmacOutPrivmap(hasm, out0));
          })
        );
        if (al_equal(al_at(etry, 0n), sym("ok"))) {
          return cons(true, al_at(etry, 1n));
        } else {
          return cons(null, (stringp(al_at(etry, 1n)) ? al_at(etry, 1n) : formatSexp(al_at(etry, 1n))));
        }
      }
    }
  }
}

/** Top-level user macro expander raising a compile error on expansion failure (optionally allowing host stash ops). */
/** @caps !jit */
export function xaExpandUserMacrosOpts(forms0: unknown, allowStash: unknown): unknown {
  return xaExpandUserMacrosIf(forms0, allowStash, null);
}

/**
 * Expand user macros (field type names of sibling XIF metadata `ifm` recognized), raising a compile error on failure;
 * returns `(forms . privmap)` for `xa-mod-localize-gen-privs`.
 */
/** @caps !jit */
export function xaExpandUserMacrosPm(forms0: unknown, allowStash: unknown, ifm: unknown): unknown {
  const pf0 = xaUmacPrescanTop(forms0, null, 0n);
  const ntClean = al_bool(((pf0 & 20n) === 0n));
  const forms1 = (al_truthy(ntClean) ? forms0 : xaNtDesugarForms(forms0));
  const pf = (al_eq(forms1, forms0) ? pf0 : -1n);
  const spm = null;
  if ((xaUmacScanMfTop(forms1, null, null) === null)) {
    return cons(forms1, spm);
  } else {
    const r = xaExpandUserMacrosSafeBodyPf(forms1, allowStash, ifm, pf);
    if (al_truthy(head(r))) {
      return cons(xaUmacNtDesugarFast(head(tail(r))), ((tail(tail(r)) === null) ? spm : tail(tail(r))));
    } else {
      throw new Error(("Macro expansion error: " + tail(r)));
    }
  }
}

/** Expand user macros after recognizing field type names supplied by sibling XIF metadata. */
/** @caps !jit */
export function xaExpandUserMacrosIf(forms0: unknown, allowStash: unknown, ifm: unknown): unknown {
  return head(xaExpandUserMacrosPm(forms0, allowStash, ifm));
}

/** Top-level user macro expander raising a compile error on expansion failure (fast no-op when no `defmacro` exists). */
/** @caps !jit */
export function xaExpandUserMacros(forms0: unknown): unknown {
  return xaExpandUserMacrosOpts(forms0, null);
}

/** Unified program frontend expansion: runs user macro expansion if `defmacro` is present, else normalizes vec literals and expands modules. */
/** @caps !jit */
export function xaExpandProgram(forms0: unknown): unknown {
  return xaExpandProgramIf(forms0, null);
}

/** Check whether a formatted `f64` string already contains `.`, `e`, or `E` so integer-valued floats get a `.0` suffix. */
export function xaFmtF64HasDotExpP(s: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const cc = al_at(s, i);
    if ((al_equal(cc, 46n) || al_equal(cc, 101n) || al_equal(cc, 69n))) {
      return true;
    } else {
      return xaFmtF64HasDotExpP(s, (i + 1n), n);
    }
  }
}

/**
 * Format an `f64` value as valid readable Alien source (`1e999`, `-1e999`, or decimal with `.0`), failing closed on
 * `NaN` because Alien's reader has no `NaN` literal (emitting `(f64 "nan")` corrupts quoted data and invites capture).
 */
export function xaFmtSrcF64(x: unknown): unknown {
  if ((!(x === x))) {
    throw new Error("Cannot serialize f64 NaN as Alien source (no NaN reader literal)");
  } else {
    const s = f64ToStr(x);
    if (al_equal(s, "inf")) {
      return "1e999";
    } else if (al_equal(s, "-inf")) {
      return "-1e999";
    } else if (al_truthy(xaFmtF64HasDotExpP(s, 0n, al_len(s)))) {
      return s;
    } else {
      return (s + ".0");
    }
  }
}

/** Recognize a proper `(__xa_vec_lit ...)` list form so the source printer renders it back as `#(...)`. */
export function xaFmtSrcIsVeclitP(v: unknown): unknown {
  if ((pairp(v) === null)) {
    return null;
  } else {
    const hd = head(v);
    return (symbolp(hd) ? (al_equal(al_str(hd), "__xa_vec_lit") ? xaStdProperListP(tail(v)) : null) : null);
  }
}

/** Recognize a proper 2-element `(unquote x)`, `(unquote-splicing x)`, or `(quasiquote x)` form for quasiquote depth tracking. */
export function xaFmtSrcIsQqFormP(v: unknown): unknown {
  if ((pairp(v) && symbolp(head(v)) && pairp(tail(v)) && (tail(tail(v)) === null))) {
    const hn = stringDowncase(al_str(head(v)));
    return (al_equal(hn, "unquote") || (al_equal(hn, "unquote-splicing") || al_equal(hn, "quasiquote")));
  } else {
    return null;
  }
}

/** Return the element printer mode for vectors (`mode` inside `case` keys or quasiquote templates, else `4`). */
export function xaFmtSrcVecMode(mode: unknown): unknown {
  if ((al_equal(mode, 6n) || (mode >= 10n))) {
    return mode;
  } else {
    return 4n;
  }
}

/** Push reversed list elements onto the worklist using `(m0 m1 m2)` for indices `0`, `1`, and `>= 2`. */
export function xaFmtSrcPushRevModes(relems: unknown, idx: unknown, m0: unknown, m1: unknown, m2: unknown, stk: unknown): unknown {
  if ((relems === null)) {
    return stk;
  } else {
    const itm = head(relems);
    const nxt = tail(relems);
    const em = (al_equal(idx, 0n) ? m0 : (al_equal(idx, 1n) ? m1 : m2));
    const s1 = cons(cons(1n, cons(em, itm)), stk);
    if ((nxt === null)) {
      return s1;
    } else {
      const s2 = cons(cons(0n, " "), s1);
      return xaFmtSrcPushRevModes(nxt, (idx - 1n), m0, m1, m2, s2);
    }
  }
}

/** Push reversed list elements separated by spaces onto the iterative S-expression source-printer worklist. */
export function xaFmtSrcPushRevElems(relems: unknown, mode: unknown, stk: unknown): unknown {
  if ((relems === null)) {
    return stk;
  } else {
    const itm = head(relems);
    const nxt = tail(relems);
    const s1 = cons(cons(1n, cons(mode, itm)), stk);
    if ((nxt === null)) {
      return s1;
    } else {
      const s2 = cons(cons(0n, " "), s1);
      return xaFmtSrcPushRevElems(nxt, mode, s2);
    }
  }
}

/** Push vector elements separated by spaces onto the iterative source-printer worklist using `vmode`. */
export function xaFmtSrcPushVecElems(v: unknown, i: unknown, vmode: unknown, stk: unknown): unknown {
  if ((i < 0n)) {
    return stk;
  } else {
    const s1 = cons(cons(1n, cons(vmode, al_vec_ref(v, i))), stk);
    const s2 = ((i > 0n) ? cons(cons(0n, " "), s1) : s1);
    return xaFmtSrcPushVecElems(v, (i - 1n), vmode, s2);
  }
}

/** Push an improper dotted-pair tail (` . <tail>`) onto the iterative source-printer worklist. */
export function xaFmtSrcPairTail(tail_2: unknown, mode: unknown, stk: unknown): unknown {
  if ((tail_2 === null)) {
    return stk;
  } else {
    const s1 = cons(cons(1n, cons(mode, tail_2)), stk);
    return cons(cons(0n, " . "), s1);
  }
}

/**
 * Collect a list spine in reverse order with element count and terminating tail, stopping before embedded
 * `__xa_vec_lit` forms (and before dotted `unquote`/`unquote-splicing`/`quasiquote` tails inside quasiquote).
 */
export function xaFmtSrcCollectList(cur: unknown, mode: unknown, acc: unknown, cnt: unknown): unknown {
  if ((pairp(cur) === null)) {
    return [acc, cur, cnt];
  } else if (al_truthy(xaFmtSrcIsVeclitP(cur))) {
    return [acc, cur, cnt];
  } else if (((mode >= 10n) && (cnt > 0n) && al_truthy(xaFmtSrcIsQqFormP(cur)))) {
    return [acc, cur, cnt];
  } else {
    return xaFmtSrcCollectList(tail(cur), mode, cons(head(cur), acc), (cnt + 1n));
  }
}

/**
 * Compute `(m0 m1 m2)` child modes for a list pair, mirroring `xa-nvl-modes` / `xa-nvl-visit-qq-pair` so
 * code-position `(quote <f64>)` unquotes only in true code mode (never inside quotes, quasiquotes, or `case` keys).
 */
export function xaFmtSrcListModes(mode: unknown, item: unknown): unknown {
  const hd = head(item);
  const tl = tail(item);
  const hn = (symbolp(hd) ? stringDowncase(al_str(hd)) : "");
  if ((mode >= 10n)) {
    if (((al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing")) &&
      pairp(tl) &&
      (tail(tl) === null))) {
      const nk = (al_equal(mode, 10n) ? 1n : (mode - 1n));
      return [1n, nk, nk];
    } else if ((al_equal(hn, "quasiquote") && pairp(tl) && (tail(tl) === null))) {
      return [1n, (mode + 1n), (mode + 1n)];
    } else {
      return [mode, mode, mode];
    }
  } else if (al_equal(mode, 4n)) {
    return [4n, 4n, 4n];
  } else if (al_equal(mode, 6n)) {
    return [6n, 6n, 6n];
  } else if (al_equal(mode, 5n)) {
    return [6n, 1n, 1n];
  } else if (al_equal(hn, "quote")) {
    return [1n, 4n, 4n];
  } else if (al_equal(hn, "quasiquote")) {
    return [1n, 10n, 10n];
  } else if (al_equal(hn, "case")) {
    return [1n, 1n, 5n];
  } else {
    return [1n, 1n, 1n];
  }
}

/** Render a pair form as `#(...)`, `'datum` (unquoting f64 only in true code mode), or a proper/dotted list. */
export function xaFmtSrcPair(item: unknown, mode: unknown, stk: unknown, out: unknown, lp: unknown, rp: unknown): unknown {
  if (al_truthy(xaFmtSrcIsVeclitP(item))) {
    const elems = tail(item);
    if ((elems === null)) {
      return xaFmtSrcLoop(stk, cons("#()", out), lp, rp);
    } else {
      const s1 = cons(cons(0n, rp), stk);
      const s2 = xaFmtSrcPushRevElems(reverse(elems), xaFmtSrcVecMode(mode), s1);
      return xaFmtSrcLoop(s2, cons(("#" + lp), out), lp, rp);
    }
  } else if (al_truthy(xaStdIsQuoteForm(item))) {
    const qval = nth(1n, item);
    if ((al_equal(mode, 1n) && f64p(qval))) {
      return xaFmtSrcLoop(stk, cons(xaFmtSrcF64(qval), out), lp, rp);
    } else {
      return xaFmtSrcLoop(cons(cons(1n, cons(4n, qval)), stk), cons("'", out), lp, rp);
    }
  } else {
    const col = xaFmtSrcCollectList(item, mode, null, 0n);
    const relems = nth(0n, col);
    const tail_2 = nth(1n, col);
    const cnt = nth(2n, col);
    const ms = xaFmtSrcListModes(mode, item);
    const m0 = nth(0n, ms);
    const m1 = nth(1n, ms);
    const m2 = nth(2n, ms);
    const s1 = cons(cons(0n, rp), stk);
    const s2 = xaFmtSrcPairTail(tail_2, m2, s1);
    const s3 = xaFmtSrcPushRevModes(relems, (cnt - 1n), m0, m1, m2, s2);
    return xaFmtSrcLoop(s3, cons(lp, out), lp, rp);
  }
}

/** Iterative stack-based S-expression printer turning expanded AST values back into valid Alien source text. */
export function xaFmtSrcLoop(stk: unknown, out: unknown, lp: unknown, rp: unknown): unknown {
  if ((stk === null)) {
    return xaStdJoinRev(out);
  } else {
    const top = head(stk);
    const rem = tail(stk);
    const tag = head(top);
    if (al_equal(tag, 0n)) {
      return xaFmtSrcLoop(rem, cons(tail(top), out), lp, rp);
    } else {
      const payload = tail(top);
      const mode = head(payload);
      const item = tail(payload);
      if ((item === null)) {
        return xaFmtSrcLoop(rem, cons("nil", out), lp, rp);
      } else if (symbolp(item)) {
        return xaFmtSrcLoop(rem, cons(xaStdSymRepr(al_str(item)), out), lp, rp);
      } else if (f64p(item)) {
        return xaFmtSrcLoop(rem, cons(xaFmtSrcF64(item), out), lp, rp);
      } else if (numberp(item)) {
        return xaFmtSrcLoop(rem, cons(al_str(item), out), lp, rp);
      } else if (stringp(item)) {
        return xaFmtSrcLoop(rem, cons(xaStdEscapeStr(item), out), lp, rp);
      } else if (vecp(item)) {
        const n = al_len(item);
        if (al_equal(n, 0n)) {
          return xaFmtSrcLoop(rem, cons("#()", out), lp, rp);
        } else {
          const s1 = cons(cons(0n, rp), rem);
          const s2 = xaFmtSrcPushVecElems(item, (n - 1n), xaFmtSrcVecMode(mode), s1);
          return xaFmtSrcLoop(s2, cons(("#" + lp), out), lp, rp);
        }
      } else if (pairp(item)) {
        return xaFmtSrcPair(item, mode, rem, out, lp, rp);
      } else {
        return xaFmtSrcLoop(rem, cons(formatSexp(item), out), lp, rp);
      }
    }
  }
}

/** Format a sequence of top-level expanded forms separated by blank lines into a source program string. */
export function xaFmtSrcProgLoop(forms: unknown, acc: unknown, lp: unknown, rp: unknown): unknown {
  if ((forms === null)) {
    return xaStdJoinRev(cons("\n", acc));
  } else {
    const job = cons(1n, cons(1n, head(forms)));
    const fstr = xaFmtSrcLoop([job], null, lp, rp);
    const nxt = tail(forms);
    if ((nxt === null)) {
      return xaFmtSrcProgLoop(nxt, cons(fstr, acc), lp, rp);
    } else {
      return xaFmtSrcProgLoop(nxt, cons("\n\n", cons(fstr, acc)), lp, rp);
    }
  }
}

/** Build `#(rset m0 m1 m2 hi lmask lm0 lm1 lm2 lhi)` pre-filter matching length, first byte, and last byte of `ready` macros. */
// local
function xaUmacBuildRmetaEx(ready: unknown, rset: unknown, m0: unknown, m1: unknown, m2: unknown, hi: unknown, lmask: unknown, lm0: unknown, lm1: unknown, lm2: unknown, lhi: unknown): unknown {
  if ((ready === null)) {
    return [rset, m0, m1, m2, hi, lmask, lm0, lm1, lm2, lhi];
  } else {
    const mn = stringDowncase(al_str(nth(1n, head(ready))));
    const n = al_len(mn);
    const c = ((n > 0n) ? al_at(mn, 0n) : 0n);
    const lc = ((n > 0n) ? al_at(mn, al_wrap((n - 1n))) : 0n);
    const nlm = (lmask | al_wrap((1n << (((n < 60n) ? n : 60n) & 63n))));
    const v1 = xaUmacMaskAddByte(c, m0, m1, m2, hi);
    const v2 = (
      ((c >= 97n) && (c <= 122n))
        ? xaUmacMaskAddByte(al_wrap((c - 32n)), al_at(v1, 0n), al_at(v1, 1n), al_at(v1, 2n), al_at(v1, 3n))
        : v1
    );
    const lv1 = xaUmacMaskAddByte(lc, lm0, lm1, lm2, lhi);
    const lv2 = (
      ((lc >= 97n) && (lc <= 122n))
        ? xaUmacMaskAddByte(al_wrap((lc - 32n)), al_at(lv1, 0n), al_at(lv1, 1n), al_at(lv1, 2n), al_at(lv1, 3n))
        : lv1
    );
    return xaUmacBuildRmetaEx(tail(ready), rset, al_at(v2, 0n), al_at(v2, 1n), al_at(v2, 2n), al_at(v2, 3n), nlm, al_at(lv2, 0n), al_at(lv2, 1n), al_at(lv2, 2n), al_at(lv2, 3n));
  }
}

