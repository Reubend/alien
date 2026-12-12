// [Alien pure view (ts) | 214 fns, 0 structs | 0 effectful]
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
function al_vec_get_or(v: any, i: any, d: any): any { // negative i counts from the end; out of range returns default
  if (!Array.isArray(v)) throw new TypeError("vec-get-or: expected vec");
  const idx = al_idx(i);
  const k = idx < 0 ? v.length + idx : idx;
  return (k >= 0 && k < v.length) ? v[k] : d;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * ---- flow analysis: which quasiquote nodes / quoted symbols of a module's macros (and of the helper functions
 * whose result reaches a macro result) can become part of an expansion ----
 * fl is t when the value of the expression may reach the macro result (the default for anything the analysis does
 * not positively know to be consumed as data). The only constructs that stop the flow are listed in
 * xae-mfl-consume-p (comparisons, predicates, arithmetic, string builders), conditions of if/cond, case keys and
 * the key/probe arguments of lookups (assoc/member/map-get/get). acc collects the nodes (pairs) that are
 * templates and, as strings, the names of variables and functions that were seen in a flowing position (fv, the
 * set of those names from the previous pass, makes let-bound variables and helper results flow: fixpoint).
 * Identifies data-consuming primitives (comparisons, predicates, math, string builders) that halt template flow.
 */
export function xaeMflConsumeP(hn: unknown): unknown {
  return (
    al_equal(hn, "equal") ||
    (
      al_equal(hn, "eq") ||
      (
        al_equal(hn, "null") ||
        (
          al_equal(hn, "not") ||
          (
            al_equal(hn, "pairp") ||
            (
              al_equal(hn, "symbolp") ||
              (
                al_equal(hn, "numberp") ||
                (
                  al_equal(hn, "stringp") ||
                  (
                    al_equal(hn, "atom") ||
                    (
                      al_equal(hn, "length") ||
                      (
                        al_equal(hn, "len") ||
                        (
                          al_equal(hn, "has") ||
                          (
                            al_equal(hn, "map-has") ||
                            (
                              al_equal(hn, "str") ||
                              (
                                al_equal(hn, "cat") ||
                                (
                                  al_equal(hn, "format-sexp") ||
                                  (
                                    al_equal(hn, "error") ||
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
                                                al_equal(hn, "+") ||
                                                (
                                                  al_equal(hn, "-") ||
                                                  (
                                                    al_equal(hn, "*") ||
                                                    (
                                                      al_equal(hn, "/") ||
                                                      (
                                                        al_equal(hn, "mod") ||
                                                        (
                                                          al_equal(hn, "fx=") ||
                                                          (
                                                            al_equal(hn, "fx<") ||
                                                            (
                                                              al_equal(hn, "fx>") ||
                                                              (al_equal(hn, "fx<=") || (al_equal(hn, "fx>=") || (al_equal(hn, "fx+") || al_equal(hn, "fx-"))))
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

/** results are (parts of) their arguments: the arguments flow when the call's value does */
export function xaeMflDeriveP(hn: unknown): unknown {
  return (
    al_equal(hn, "car") ||
    (
      al_equal(hn, "cdr") ||
      (
        al_equal(hn, "cadr") ||
        (
          al_equal(hn, "cddr") ||
          (
            al_equal(hn, "caar") ||
            (
              al_equal(hn, "nth") ||
              (
                al_equal(hn, "first") ||
                (
                  al_equal(hn, "second") ||
                  (al_equal(hn, "third") || (al_equal(hn, "rest") || al_equal(hn, "last")))
                )
              )
            )
          )
        )
      )
    )
  );
}

/** Recognizes lookup primitives (assoc, member, map-get, get) whose quoted probe keys are data, not templates. */
export function xaeMflLookupP(hn: unknown): unknown {
  return (
    al_equal(hn, "assoc") ||
    (al_equal(hn, "member") || (al_equal(hn, "map-get") || al_equal(hn, "get")))
  );
}

/** Pointer-identity membership test used to recognize flow-tagged AST template nodes without structural equality. */
export function xaeMflMemq<A>(x: A, xs: readonly A[]): boolean {
  if ((xs === null)) {
    return null;
  } else if (al_eq(x, head(xs))) {
    return true;
  } else {
    return xaeMflMemq(x, tail(xs));
  }
}

/** Checks whether a symbol's lowercase name is in the set of flowing variable/helper names. */
export function xaeMflNameInP(v: unknown, fv: unknown): unknown {
  return (
    symbolp(v) &&
    (al_bool((!(v === null))) && al_bool((!((fv.get(stringDowncase(al_str(v))) ?? null) === null))))
  );
}

/** Checks whether any variable in a bind/mv-let target list (bare or typed pair) is in the flowing-names set. */
export function xaeMflNamesInP(vs: unknown, fv: unknown): unknown {
  if ((pairp(vs) === null)) {
    return null;
  } else if (al_truthy(xaeMflNameInP((pairp(head(vs)) ? head(head(vs)) : head(vs)), fv))) {
    return true;
  } else {
    return xaeMflNamesInP(tail(vs), fv);
  }
}

/** Recognizes (quote ...) AST nodes during macro template flow analysis. */
export function xaeMflQuoteFormP(x: unknown): unknown {
  return (
    pairp(x) &&
    (symbolp(head(x)) && (al_equal(stringDowncase(al_str(head(x))), "quote") && pairp(tail(x))))
  );
}

/** Recognizes quoted def/defun/def-/defun-local/defmacro keywords so emitted definition names stay use-site local. */
export function xaeMflDefinerQuoteP(x: unknown): unknown {
  return (
    al_truthy(xaeMflQuoteFormP(x))
      ? (
        symbolp(nth(1n, x))
          ? (() => {
            const s = stringDowncase(al_str(nth(1n, x)));
            return (
              al_equal(s, "def") ||
              (
                al_equal(s, "defun") ||
                (al_equal(s, "def-") || (al_equal(s, "defun-local") || al_equal(s, "defmacro")))
              )
            );
          })()
          : null
      )
      : null
  );
}

/** Mutual-recursion helper dispatching sub-expression flow analysis to xae-mfl-expr. */
export function xaeMflSub(e: unknown, fl: unknown, fv: unknown, acc: unknown): unknown {
  return xaeMflExpr(e, fl, fv, acc);
}

/** Runs flow analysis across every expression in a list with a uniform flowing flag. */
export function xaeMflList(xs: unknown, fl: unknown, fv: unknown, acc: unknown): unknown {
  if (pairp(xs)) {
    return xaeMflList(tail(xs), fl, fv, xaeMflSub(head(xs), fl, fv, acc));
  } else {
    return acc;
  }
}

/**
 * lookup arguments: quoted probes are only compared, the other arguments (the table) flow with the call
 * a table that is itself computed (a call) and probed with a quoted key is data: its quoted keys must keep matching the
 * plain probe, so it is not a template and the helpers building it keep their run-time values
 * Recognizes non-quote call expressions when detecting computed lookup tables probed by quoted keys.
 */
export function xaeMflCallFormP(x: unknown): unknown {
  return (pairp(x) && (symbolp(head(x)) && al_bool((!al_truthy(xaeMflQuoteFormP(x))))));
}

/** Checks whether any argument to a lookup call is a quoted probe literal. */
export function xaeMflAnyQuoteP(xs: unknown): unknown {
  if ((!pairp(xs))) {
    return null;
  } else if (al_truthy(xaeMflQuoteFormP(head(xs)))) {
    return true;
  } else {
    return xaeMflAnyQuoteP(tail(xs));
  }
}

/** Analyzes lookup arguments so quoted probes and computed tables probed by quoted keys do not flow as templates. */
export function xaeMflLookupArgsIn(xs: unknown, fl: unknown, qp: unknown, fv: unknown, acc: unknown): unknown {
  if (pairp(xs)) {
    return xaeMflLookupArgsIn(tail(xs), fl, qp, fv, xaeMflSub(head(xs), (
      al_truthy(fl)
        ? (
          al_bool((!al_truthy(xaeMflQuoteFormP(head(xs))))) &&
          al_bool((!(al_truthy(qp) && al_truthy(xaeMflCallFormP(head(xs))))))
        )
        : null
    ), fv, acc));
  } else {
    return acc;
  }
}

/** Entry wrapper analyzing assoc/member/map-get/get arguments for data-vs-template flow. */
export function xaeMflLookupArgs(xs: unknown, fl: unknown, fv: unknown, acc: unknown): unknown {
  return xaeMflLookupArgsIn(xs, fl, xaeMflAnyQuoteP(xs), fv, acc);
}

/** (list 'def 'name ...) builds a definition: the quoted name belongs to the use site */
export function xaeMflListArgs(xs: unknown, fv: unknown, acc: unknown): unknown {
  if ((pairp(xs) && al_truthy(xaeMflDefinerQuoteP(head(xs))) && pairp(tail(xs)))) {
    return xaeMflList(tail(tail(xs)), true, fv, xaeMflSub(nth(1n, xs), al_bool((!(al_truthy(xaeMflQuoteFormP(nth(1n, xs)))))), fv, acc));
  } else {
    return xaeMflList(xs, true, fv, acc);
  }
}

/** Pushes elements of a quasiquoted vector onto the macro-hygiene flow worklist at the same nesting depth. */
export function xaeMflPushVec(v: unknown, i: unknown, depth: unknown, stk: unknown): unknown {
  if ((i < 0n)) {
    return stk;
  } else {
    return xaeMflPushVec(v, al_wrap((i - 1n)), depth, cons(cons(al_at(v, i), depth), stk));
  }
}

/** Iterative quasiquote walker that propagates flow into depth-0 unquote holes except under quoted holes ',x. */
export function xaeMflQqLoop(stk: unknown, fl: unknown, fv: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const top = head(stk);
    const q = head(top);
    const depth = tail(top);
    const rem = tail(stk);
    if (vecp(q)) {
      return xaeMflQqLoop(xaeMflPushVec(q, al_wrap((al_len(q) - 1n)), depth, rem), fl, fv, acc);
    } else if ((pairp(q) === null)) {
      return xaeMflQqLoop(rem, fl, fv, acc);
    } else {
      const hd = head(q);
      const tl = tail(q);
      if ((symbolp(hd) &&
        (al_equal(stringDowncase(al_str(hd)), "unquote") ||
          al_equal(stringDowncase(al_str(hd)), "unquote-splicing")) &&
        pairp(tl) &&
        (tail(tl) === null))) {
        if (al_equal(depth, 0n)) {
          return xaeMflQqLoop(rem, fl, fv, xaeMflSub(head(tl), fl, fv, acc));
        } else {
          return xaeMflQqLoop(cons(cons(head(tl), (depth - 1n)), rem), fl, fv, acc);
        }
      } else if ((symbolp(hd) &&
        al_equal(stringDowncase(al_str(hd)), "quasiquote") &&
        pairp(tl) &&
        (tail(tl) === null))) {
        return xaeMflQqLoop(cons(cons(head(tl), (depth + 1n)), rem), fl, fv, acc);
      } else if ((symbolp(hd) &&
        al_equal(stringDowncase(al_str(hd)), "quote") &&
        al_equal(depth, 0n) &&
        pairp(tl) &&
        (tail(tl) === null) &&
        al_truthy(xaeMtpHoleP(head(tl))))) {
        return xaeMflQqLoop(rem, fl, fv, xaeMflSub(nth(1n, head(tl)), null, fv, acc));
      } else {
        return xaeMflQqLoop(cons(cons(hd, depth), cons(cons(tl, depth), rem)), fl, fv, acc);
      }
    }
  }
}

/** Analyzes cond clauses treating tests as non-flowing conditions and trailing bodies as flowing with the cond. */
export function xaeMflClauses(cls: unknown, fl: unknown, fv: unknown, acc: unknown): unknown {
  if ((pairp(cls) === null)) {
    return acc;
  } else {
    const cl = head(cls);
    return xaeMflClauses(tail(cls), fl, fv, ((pairp(cl) === null) ? acc : ((pairp(tail(cl)) === null) ? xaeMflSub(head(cl), fl, fv, acc) : xaeMflList(tail(cl), fl, fv, xaeMflSub(head(cl), null, fv, acc)))));
  }
}

/** Analyzes case/match/recv-match arm bodies while ignoring pattern/key heads. */
export function xaeMflBodyClauses(cls: unknown, fl: unknown, fv: unknown, acc: unknown): unknown {
  if ((pairp(cls) === null)) {
    return acc;
  } else {
    const cl = head(cls);
    return xaeMflBodyClauses(tail(cls), fl, fv, (pairp(cl) ? xaeMflList(tail(cl), fl, fv, acc) : acc));
  }
}

/** Propagates flow to a let binding's initializer only if the bound variable itself is in the flowing-names set. */
export function xaeMflLetBnds(bnds: unknown, fv: unknown, acc: unknown): unknown {
  if ((pairp(bnds) === null)) {
    return acc;
  } else {
    const b = head(bnds);
    return xaeMflLetBnds(tail(bnds), fv, (
      (pairp(b) && pairp(tail(b)))
        ? xaeMflSub(nth(1n, b), xaeMflNameInP((pairp(head(b)) ? head(head(b)) : head(b)), fv), fv, acc)
        : acc
    ));
  }
}

/** Records flowing call nodes/callee names and routes argument flow according to consume/derive/lookup/list rules. */
export function xaeMflCall(e: unknown, hd: unknown, hn: unknown, tl: unknown, fl: unknown, fv: unknown, acc: unknown): unknown {
  const acc1 = ((al_truthy(fl) && (!(hd === null))) ? cons(e, cons(hn, acc)) : acc);
  if (al_truthy(xaeMflConsumeP(hn))) {
    return xaeMflList(tl, null, fv, acc1);
  } else if (al_truthy(xaeMflDeriveP(hn))) {
    return xaeMflList(tl, fl, fv, acc1);
  } else if (al_truthy(xaeMflLookupP(hn))) {
    return xaeMflLookupArgs(tl, fl, fv, acc1);
  } else if ((al_equal(hn, "map-get-or") || al_equal(hn, "get-or"))) {
    if ((pairp(tl) && pairp(tail(tl)))) {
      const acc2 = xaeMflLookupArgs([head(tl), head(tail(tl))], fl, fv, acc1);
      return xaeMflList(tail(tail(tl)), fl, fv, acc2);
    } else {
      return xaeMflList(tl, fl, fv, acc1);
    }
  } else if (al_equal(hn, "list")) {
    return xaeMflListArgs(tl, fv, acc1);
  } else {
    return xaeMflList(tl, true, fv, acc1);
  }
}

/** Core flow-analysis visitor collecting quasiquote/quoted-symbol template nodes and flowing variable/helper names. */
export function xaeMflExpr(e: unknown, fl: unknown, fv: unknown, acc: unknown): unknown {
  if (symbolp(e)) {
    if ((al_truthy(fl) && (!(e === null)))) {
      return cons(stringDowncase(al_str(e)), acc);
    } else {
      return acc;
    }
  } else if ((pairp(e) === null)) {
    return acc;
  } else {
    const hd = head(e);
    const tl = tail(e);
    if ((symbolp(hd) === null)) {
      return xaeMflList(e, true, fv, acc);
    } else {
      const hn = stringDowncase(al_str(hd));
      if (al_equal(hn, "__xa_vec_lit")) {
        return acc;
      } else if (al_equal(hn, "quote")) {
        if ((al_truthy(fl) && pairp(tl) && symbolp(head(tl)) && (!(head(tl) === null)))) {
          return cons(e, acc);
        } else {
          return acc;
        }
      } else if (al_equal(hn, "quasiquote")) {
        if ((pairp(tl) && (tail(tl) === null))) {
          return xaeMflQqLoop([cons(head(tl), 0n)], fl, fv, (al_truthy(fl) ? cons(e, acc) : acc));
        } else {
          return acc;
        }
      } else if (al_equal(hn, "if")) {
        if (pairp(tl)) {
          return xaeMflList(tail(tl), fl, fv, xaeMflSub(head(tl), null, fv, acc));
        } else {
          return acc;
        }
      } else if (al_equal(hn, "cond")) {
        return xaeMflClauses(tl, fl, fv, acc);
      } else if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let"))) {
        if (pairp(tl)) {
          return xaeMflList(tail(tl), fl, fv, xaeMflLetBnds(head(tl), fv, acc));
        } else {
          return acc;
        }
      } else if ((al_equal(hn, "bind") || al_equal(hn, "mv-let"))) {
        if ((pairp(tl) && pairp(tail(tl)))) {
          return xaeMflList(tail(tail(tl)), fl, fv, xaeMflSub(nth(1n, tl), xaeMflNamesInP(head(tl), fv), fv, acc));
        } else {
          return acc;
        }
      } else if (al_equal(hn, "lambda")) {
        if (pairp(tl)) {
          const after = tail(tl);
          const body = (
            (pairp(after) &&
              symbolp(head(after)) &&
              al_equal(stringDowncase(al_str(head(after))), "->") &&
              pairp(tail(after)))
              ? tail(tail(after))
              : after
          );
          return xaeMflList(body, fl, fv, acc);
        } else {
          return acc;
        }
      } else if (al_equal(hn, "case")) {
        if (pairp(tl)) {
          return xaeMflBodyClauses(tail(tl), fl, fv, xaeMflSub(head(tl), null, fv, acc));
        } else {
          return acc;
        }
      } else if (al_equal(hn, "match")) {
        if (pairp(tl)) {
          return xaeMflBodyClauses(tail(tl), fl, fv, xaeMflSub(head(tl), true, fv, acc));
        } else {
          return acc;
        }
      } else if (al_equal(hn, "recv-match")) {
        return xaeMflBodyClauses(tl, fl, fv, acc);
      } else if ((al_equal(hn, "and") ||
        al_equal(hn, "or") ||
        al_equal(hn, "progn") ||
        al_equal(hn, "values") ||
        al_equal(hn, "catch-return") ||
        al_equal(hn, "return-val") ||
        al_equal(hn, "with-arena") ||
        al_equal(hn, "future") ||
        al_equal(hn, "->>"))) {
        return xaeMflList(tl, fl, fv, acc);
      } else {
        return xaeMflCall(e, hd, hn, tl, fl, fv, acc);
      }
    }
  }
}

/** Analyzes a function/macro body so only the final tail expression flows into its return value. */
export function xaeMflBodyLoop(xs: unknown, fv: unknown, acc: unknown): unknown {
  if ((pairp(xs) === null)) {
    return acc;
  } else if ((pairp(tail(xs)) === null)) {
    return xaeMflSub(head(xs), true, fv, acc);
  } else {
    return xaeMflBodyLoop(tail(xs), fv, xaeMflSub(head(xs), null, fv, acc));
  }
}

/** body forms of a (def name params [-> ret] [!caps] body...) form */
export function xaeMflDefBody(f: unknown): unknown {
  const after = tail(tail(tail(f)));
  const hasret = (pairp(after) && (symbolp(head(after)) && al_equal(stringDowncase(al_str(head(after))), "->")));
  const after1 = (al_truthy(hasret) ? tail(tail(after)) : after);
  const hascap = (
    pairp(after1)
      ? (
        pairp(tail(after1))
          ? al_or(
            xaeSymBangP(head(after1)),
            () => (pairp(head(after1)) ? xaeSymBangP(head(head(after1))) : null)
          )
          : null
      )
      : null
  );
  if (al_truthy(hascap)) {
    return tail(after1);
  } else {
    return after1;
  }
}

/**
 * the analysable functions of a module: (macro-p name body-forms); macros always return their body's value,
 * helper functions only when some flowing position names them (name in fv)
 */
export function xaeMflSpecs(forms: unknown, acc: unknown): unknown {
  if ((pairp(forms) === null)) {
    return reverse(acc);
  } else {
    const f = head(forms);
    return xaeMflSpecs(tail(forms), (
      (pairp(f) && symbolp(head(f)) && pairp(tail(f)) && pairp(tail(tail(f))))
        ? (() => {
          const hn = stringDowncase(al_str(head(f)));
          if ((al_equal(hn, "defmacro") && symbolp(nth(1n, f)))) {
            return cons([true, "", tail(tail(tail(f)))], acc);
          } else if (((al_equal(hn, "def") ||
              al_equal(hn, "defun") ||
              al_equal(hn, "def-") ||
              al_equal(hn, "defun-local")) &&
            (!(xaeDefHdrName(nth(1n, f)) === null)))) {
            return cons([null, stringDowncase(al_str(xaeDefHdrName(nth(1n, f)))), xaeMflDefBody(f)], acc);
          } else {
            return acc;
          }
        })()
        : acc
    ));
  }
}

/** Checks whether a module defines at least one defmacro so hygiene flow analysis can be skipped otherwise. */
export function xaeMflHasMacroP(specs: unknown): unknown {
  if ((specs === null)) {
    return null;
  } else if (al_truthy(head(head(specs)))) {
    return true;
  } else {
    return xaeMflHasMacroP(tail(specs));
  }
}

/** Runs one flow-analysis pass over all module macros and any helper functions currently marked flowing. */
export function xaeMflPass(specs: unknown, fv: unknown, acc: unknown): unknown {
  if ((specs === null)) {
    return acc;
  } else {
    const sp = head(specs);
    return xaeMflPass(tail(specs), fv, (
      (al_truthy(nth(0n, sp)) || (!((fv.get(nth(1n, sp)) ?? null) === null)))
        ? xaeMflBodyLoop(nth(2n, sp), fv, acc)
        : acc
    ));
  }
}

/** Adds newly discovered flowing variable and helper names into the fixpoint set fv. */
export function xaeMflGrow(acc: unknown, fv: unknown): unknown {
  if ((acc === null)) {
    return fv;
  } else if ((stringp(head(acc)) && ((fv.get(head(acc)) ?? null) === null))) {
    return xaeMflGrow(tail(acc), mapPut(fv, head(acc), true));
  } else {
    return xaeMflGrow(tail(acc), fv);
  }
}

/** Filters collected flow-analysis entries down to the pair AST nodes representing hygienic templates. */
export function xaeMflNodes(acc: unknown, out: unknown): unknown {
  if ((acc === null)) {
    return out;
  } else if (pairp(head(acc))) {
    return xaeMflNodes(tail(acc), cons(head(acc), out));
  } else {
    return xaeMflNodes(tail(acc), out);
  }
}

/** Iterates flow-analysis passes until the flowing-names set reaches a fixpoint, returning (fv . template-nodes). */
export function xaeMflFix(specs: unknown, fv: unknown): unknown {
  const acc = xaeMflPass(specs, fv, null);
  const nf = xaeMflGrow(acc, fv);
  if (al_eq(nf, fv)) {
    return cons(fv, xaeMflNodes(acc, null));
  } else {
    return xaeMflFix(specs, nf);
  }
}

/** (flowing-names . template-nodes) of a module body (list of forms) */
export function xaeMflModule(forms: unknown): unknown {
  const specs = xaeMflSpecs(forms, null);
  if (al_truthy(xaeMflHasMacroP(specs))) {
    return xaeMflFix(specs, new Map());
  } else {
    return cons(new Map(), null);
  }
}

/**
 * ---- scope-aware template walker ----
 * Recognizes unary (unquote ...) and (unquote-splicing ...) holes inside a quasiquote template.
 */
export function xaeMtpHoleP(x: unknown): unknown {
  return (
    pairp(x)
      ? (
        symbolp(head(x))
          ? (
            pairp(tail(x))
              ? (
                (tail(tail(x)) === null)
                  ? (() => {
                    const hn = stringDowncase(al_str(head(x)));
                    return (al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing"));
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

/** Rewrites the expression inside an unquote/unquote-splicing hole using the macro's own lexical scope. */
export function xaeMtpHole(x: unknown, mlex: unknown, env: unknown): unknown {
  return [head(x), xaeModRwExpr(nth(1n, x), mlex, env)];
}

/** template data / unsupported shapes: nothing is renamed, only unquote holes are processed */
export function xaeMtpOpaque(f: unknown, mlex: unknown, env: unknown): unknown {
  return xaeModRwQq(f, 0n, mlex, env);
}

/** Qualifies a free template symbol in the defining module, leaving unknown-prefix slash symbols untouched. */
export function xaeMtpSym(s: unknown, sc: unknown, env: unknown): unknown {
  const nm = stringDowncase(al_str(s));
  const sl = xaeModLastSlash(nm, 0n, -1n);
  if (((sl >= 0n) && ((sl <= 0n) || (((al_at(env, 5n)).get(al_sub(nm, 0n, sl)) ?? null) === null)))) {
    return s;
  } else {
    return xaeModRwSym(s, sc, null, env);
  }
}

/** Records a template-introduced binder (skipping &rest and unquote holes) into the template lexical scope. */
export function xaeMtpBind(x: unknown, sc: unknown): unknown {
  const s = ((pairp(x) && (xaeMtpHoleP(x) === null)) ? head(x) : x);
  if ((symbolp(s) && (!(s === null)) && (!(al_equal(stringDowncase(al_str(s)), "&rest"))))) {
    return mapPut(sc, stringDowncase(al_str(s)), true);
  } else {
    return sc;
  }
}

/** Reverses accumulated template elements onto a possibly dotted tail without losing improper-list shape. */
export function xaeMtpRevOnto(acc: unknown, tail_2: unknown): unknown {
  if ((acc === null)) {
    return tail_2;
  } else {
    return xaeMtpRevOnto(tail(acc), cons(head(acc), tail_2));
  }
}

/** Mutual-recursion helper dispatching template sub-form rewriting to xae-mtp-expr. */
export function xaeMtpSub(f: unknown, sc: unknown, mlex: unknown, env: unknown): unknown {
  return xaeMtpExpr(f, sc, mlex, env);
}

/** Rewrites a sequence of template expressions while preserving dotted tails and tail unquote holes. */
export function xaeMtpListLoop(xs: unknown, sc: unknown, mlex: unknown, env: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((pairp(xs) === null)) {
    return xaeMtpRevOnto(acc, xs);
  } else if (al_truthy(xaeMtpHoleP(xs))) {
    return xaeMtpRevOnto(acc, xaeMtpHole(xs, mlex, env));
  } else {
    return xaeMtpListLoop(tail(xs), sc, mlex, env, cons(xaeMtpSub(head(xs), sc, mlex, env), acc));
  }
}

/** Rewrites a list of template sub-expressions under the current template and macro lexical scopes. */
export function xaeMtpList(xs: unknown, sc: unknown, mlex: unknown, env: unknown): unknown {
  return xaeMtpListLoop(xs, sc, mlex, env, null);
}

/**
 * names a (proper) parameter / variable list binds; nil when the shape is not a plain list of symbols,
 * typed pairs (name type [default]) whose name may be an unquote hole, and unquote holes
 */
export function xaeMtpParamsOk(ps: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if ((pairp(ps) === null)) {
    return null;
  } else if (al_truthy(xaeMtpHoleP(ps))) {
    return true;
  } else {
    const p = head(ps);
    if ((symbolp(p) ||
      al_truthy(xaeMtpHoleP(p)) ||
      (pairp(p) &&
        (symbolp(head(p)) || al_truthy(xaeMtpHoleP(head(p)))) &&
        pairp(tail(p)) &&
        al_truthy(xaeProperListP(p)) &&
        (xaeProperListLenLoop(p, 0n) <= 3n)))) {
      return xaeMtpParamsOk(tail(ps));
    } else {
      return null;
    }
  }
}

/** Maps xae-mtp-rw-type across compound type arguments inside a hygienic macro template. */
export function xaeMtpRwTypeList(xs: unknown, mlex: unknown, env: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaeMtpRwTypeList(tail(xs), mlex, env, cons(xaeMtpRwType(head(xs), mlex, env), acc));
  }
}

/** Rewrites a type expression inside a macro template, honoring unquote holes, active generic tparams, and fn effect clauses. */
export function xaeMtpRwType(texpr: unknown, mlex: unknown, env: unknown): unknown {
  if ((texpr === null)) {
    return null;
  } else if (al_truthy(xaeMtpHoleP(texpr))) {
    return xaeMtpHole(texpr, mlex, env);
  } else if (symbolp(texpr)) {
    return xaeModRwType(texpr, xaeModEnvTpset(env), env);
  } else if (al_truthy(xaeT12QuoteTypeP(texpr))) {
    return xaeMtpOpaque(texpr, mlex, env);
  } else if ((al_truthy(xaeT12RefineShapeP(texpr)) &&
    al_truthy(xaeT12ModRefineBaseP(head(texpr), xaeModEnvTpset(env), env)))) {
    return cons(xaeMtpRwType(head(texpr), mlex, env), xaeMtpOpaque(tail(texpr), mlex, env));
  } else if ((pairp(texpr) && al_truthy(xaeProperListP(texpr)))) {
    const hd = head(texpr);
    const args = tail(texpr);
    if ((symbolp(hd) &&
      (!(hd === null)) &&
      al_truthy((() => {
        const hs = stringDowncase(al_str(hd));
        return (al_equal(hs, "fn") || al_equal(hs, "function"));
      })()) &&
      pairp(args) &&
      pairp(tail(args)) &&
      ((tail(tail(args)) === null) || (tail(tail(tail(args))) === null)))) {
      const ps = head(args);
      const rps = (al_truthy(xaeMtpHoleP(ps)) ? xaeMtpHole(ps, mlex, env) : ((pairp(ps) && al_truthy(xaeProperListP(ps))) ? xaeMtpRwTypeList(ps, mlex, env, null) : xaeMtpRwType(ps, mlex, env)));
      const rret = xaeMtpRwType(head(tail(args)), mlex, env);
      if ((tail(tail(args)) === null)) {
        return [hd, rps, rret];
      } else {
        return [hd, rps, rret, xaeMtpOpaque(nth(2n, args), mlex, env)];
      }
    } else {
      return xaeMtpRwTypeList(texpr, mlex, env, null);
    }
  } else {
    return xaeMtpOpaque(texpr, mlex, env);
  }
}

/** Checks that every type parameter entry in a template generic def header is a non-nil symbol or unquote hole. */
export function xaeMtpHdrTpsOk(tps: unknown): unknown {
  if ((tps === null)) {
    return true;
  } else if ((pairp(tps) === null)) {
    return null;
  } else if (((symbolp(head(tps)) && (!(head(tps) === null))) || al_truthy(xaeMtpHoleP(head(tps))))) {
    return xaeMtpHdrTpsOk(tail(tps));
  } else {
    return null;
  }
}

/** Checks whether a template def header is a valid plain name, unquote hole, or generic (name tp1 ...) list. */
export function xaeMtpHdrOk(hdr: unknown): unknown {
  return (
    (symbolp(hdr) && (!(hdr === null)))
      ? true
      : al_or(
        xaeMtpHoleP(hdr),
        () => (
          pairp(hdr)
            ? (
              al_truthy(xaeProperListP(hdr))
                ? (
                  pairp(tail(hdr))
                    ? (
                      al_truthy(((symbolp(head(hdr)) && (!(head(hdr) === null))) ? true : xaeMtpHoleP(head(hdr))))
                        ? xaeMtpHdrTpsOk(tail(hdr))
                        : null
                    )
                    : null
                )
                : null
            )
            : null
        )
      )
  );
}

/** Collects literal value type-parameter names (skipping ! effect params) from a template generic def header into a tpset map. */
export function xaeMtpHdrTpset(tps: unknown, acc: XaeStrSet): XaeStrSet {
  if ((pairp(tps) === null)) {
    return acc;
  } else if ((symbolp(head(tps)) && (!(head(tps) === null)) && (!al_truthy(xaeSymBangP(head(tps)))))) {
    return xaeMtpHdrTpset(tail(tps), mapPut(acc, stringDowncase(al_str(head(tps))), true));
  } else {
    return xaeMtpHdrTpset(tail(tps), acc);
  }
}

/** Rewrites unquote holes inside a generic template def header while leaving literal name and tparams intact. */
export function xaeMtpRwHdrList(xs: unknown, mlex: unknown, env: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const x = head(xs);
    return xaeMtpRwHdrList(tail(xs), mlex, env, cons((al_truthy(xaeMtpHoleP(x)) ? xaeMtpHole(x, mlex, env) : x), acc));
  }
}

/** Rewrites a plain or generic template def header, processing only unquote holes. */
export function xaeMtpRwHdr(hdr: unknown, mlex: unknown, env: unknown): unknown {
  if (al_truthy(xaeMtpHoleP(hdr))) {
    return xaeMtpHole(hdr, mlex, env);
  } else if (pairp(hdr)) {
    return xaeMtpRwHdrList(hdr, mlex, env, null);
  } else {
    return hdr;
  }
}

/**
 * Rewrites a template def's -> return type or (T pred) refinement hygienically under the def's tpset and scope. A
 * refinement spec, behind `(? ...)` / `(values ...)` or heading a two-element `(T pred)`, goes through
 * `xae-mtp-rw-rtype` with `result` in scope, as `xae-mod-rw-ret-sig` and the compiler's `xa-mtp-ret` read it: rewritten
 * as a plain type, its module helper stayed bare and called a top-level function of the same name at the use site. A
 * compound head is tested before an unquoted `pred`, so `-> ((i64 p (pos-p p)) ,pred)` qualifies `m/pos-p` too, and it
 * needs a predicate-shaped `pred` (a call form, a hole or `result` that no type parameter or 0-arity type hides, never a
 * quoted datum), as `xae-split-ret-refinement-tp` does. Every predicate sees `result` (`rsc`), also from a `lambda`,
 * whose scope lacks it: a module's `(def- result ...)` turned a lambda's `(Pos (< result 10))` into the private
 * `m/result`. Behind a hole head `(,ty p0)`, a call form `p0` is a predicate only as the compiler's
 * `xa-mtp-ret-refined-p` reads one (`xae-mtp-pred-call-p`), whether or not it mentions `result`, else a type argument
 * read with `xae-mtp-rw-rtype`: rewritten as code, `(Box i64)` met a parameter `Box`, `(list i64)` a private `i64`, and
 * `(Box Result)` or `(i64 result (pos-p result))` crashed. A record is no `(T pred)`. A container return that is no
 * `(T pred)`, including one whose element types reach a spec reading `result` (`xae-t12-mod-ctr-spec-p`), goes through
 * `xae-mtp-rw-rtype` too: read as a plain type, `-> (vec (i64 p (pos-p p)))` left the module helper bare.
 */
export function xaeMtpRwRet(rawret: unknown, sc: unknown, mlex: unknown, env: unknown): unknown {
  if (al_truthy(xaeMtpHoleP(rawret))) {
    return xaeMtpHole(rawret, mlex, env);
  } else {
    const typs = xaeModAllTypesMap(env);
    const aliases = al_at(env, 5n);
    const modmap = al_at(env, 6n);
    const tpset = xaeModEnvTpset(env);
    const rsc = mapPut(sc, "result", true);
    if ((pairp(rawret) && (xaeProperListLenLoop(rawret, 0n) === 2n))) {
      const t0 = head(rawret);
      const p0 = head(tail(rawret));
      const resTp = al_bool(tpset.has("result"));
      const resTy = (() => {
        const ar = xaeModLookupTypeArity("result", typs, aliases, modmap);
        return (al_bool((!(ar === null))) && al_bool((ar === 0n)));
      })();
      const t0NonAtomic = (
        symbolp(t0)
          ? (
            (!(t0 === null))
              ? (() => {
                const ts = stringDowncase(al_str(t0));
                return (
                  al_equal(ts, "values")
                    ? true
                    : (
                      al_equal(ts, "fn")
                        ? true
                        : (
                          al_equal(ts, "function")
                            ? true
                            : (
                              al_equal(ts, "struct")
                                ? true
                                : (al_equal(ts, "?") ? true : (al_equal(ts, "tuple") ? true : xaeT15RecordHeadP(ts)))
                            )
                        )
                    )
                );
              })()
              : null
          )
          : null
      );
      const hasRes = ((!al_truthy(resTp)) ? xaeRetMentionsResultP(p0) : null);
      if ((pairp(t0) &&
        (!al_truthy(xaeMtpHoleP(t0))) &&
        ((pairp(p0) && (!al_truthy(xaeT12QuoteTypeP(p0)))) ||
          (al_eq(p0, sym("result")) && (!al_truthy(resTp)) && (!al_truthy(resTy)))))) {
        return [xaeMtpRwRtype(t0, mlex, env, rsc), xaeMtpSub(p0, rsc, mlex, env)];
      } else if (al_truthy(xaeMtpHoleP(p0))) {
        return xaeMtpRwType(rawret, mlex, env);
      } else if (((!al_truthy(resTp)) &&
        (!al_truthy(resTy)) &&
        (!al_truthy(t0NonAtomic)) &&
        al_eq(p0, sym("result")))) {
        return [xaeMtpRwType(t0, mlex, env), xaeMtpSub(p0, rsc, mlex, env)];
      } else if ((!pairp(p0))) {
        return xaeMtpRwType(rawret, mlex, env);
      } else if (al_truthy(xaeMtpHoleP(t0))) {
        if (al_truthy(xaeMtpPredCallP(p0, typs, aliases, modmap, tpset))) {
          return [xaeMtpHole(t0, mlex, env), xaeMtpSub(p0, rsc, mlex, env)];
        } else {
          return xaeMtpRwRtype(rawret, mlex, env, rsc);
        }
      } else if ((symbolp(t0) && (!(t0 === null)))) {
        const ts = stringDowncase(al_str(t0));
        if ((al_equal(ts, "values") || al_equal(ts, "?") || al_truthy(xaeT15RecordHeadP(ts)))) {
          return xaeMtpRwRtype(rawret, mlex, env, rsc);
        } else if ((al_equal(ts, "fn") ||
          al_equal(ts, "function") ||
          al_equal(ts, "struct") ||
          al_equal(ts, "tuple"))) {
          return xaeMtpRwType(rawret, mlex, env);
        } else if ((al_equal(ts, "list") ||
          al_equal(ts, "vec") ||
          al_equal(ts, "pvec") ||
          al_equal(ts, "!vec") ||
          al_equal(ts, "map") ||
          al_equal(ts, "!map") ||
          al_equal(ts, "pair") ||
          al_equal(ts, "future"))) {
          if (((al_truthy(hasRes) || al_truthy(xaeRetPredHeadP(p0))) &&
            (!(al_truthy(xaeT12ModCtrSpecP(rawret, tpset, env)))))) {
            return [xaeMtpRwType(t0, mlex, env), xaeMtpSub(p0, rsc, mlex, env)];
          } else {
            return xaeMtpRwRtype(rawret, mlex, env, rsc);
          }
        } else {
          const ar = xaeModLookupTypeArity(ts, typs, aliases, modmap);
          if (((!(ar === null)) && (ar > 0n))) {
            if (((ar === 1n) &&
              (!al_truthy(hasRes)) &&
              al_truthy(xaeModTypeExprP(p0, typs, aliases, modmap, tpset)))) {
              return xaeMtpRwType(rawret, mlex, env);
            } else if (al_truthy(hasRes)) {
              return [xaeMtpRwType(t0, mlex, env), xaeMtpSub(p0, rsc, mlex, env)];
            } else {
              return xaeMtpRwType(rawret, mlex, env);
            }
          } else if (al_truthy(xaeModTypeExprP(rawret, typs, aliases, modmap, tpset))) {
            return xaeMtpRwType(rawret, mlex, env);
          } else {
            return [xaeMtpRwType(t0, mlex, env), xaeMtpSub(p0, rsc, mlex, env)];
          }
        }
      } else {
        return [xaeMtpRwType(t0, mlex, env), xaeMtpSub(p0, rsc, mlex, env)];
      }
    } else {
      return xaeMtpRwRtype(rawret, mlex, env, rsc);
    }
  }
}

/**
 * True when the call form `p0` behind a hole return head `(,ty p0)` is a predicate rather than a type argument, as the
 * compiler's `xa-mtp-ret-refined-p` reads it: a predicate-head call other than an `(or ...)` union of types
 * (`xae-mtp-or-type-p`), or a call whose head names no type (`xa-mtp-type-call-p`): it is a symbol, no builtin or `!`
 * type, no `record`, no keyword (a `(:k T)` field item), no `quote` / `opt`, no type parameter and no type the module
 * sees.
 */
export function xaeMtpPredCallP(p0: unknown, typs: unknown, aliases: unknown, modmap: unknown, tpset: unknown): boolean {
  const h = head(p0);
  const s = ((symbolp(h) && (!(h === null))) ? stringDowncase(al_str(h)) : "");
  if (al_truthy(xaeRetPredHeadP(p0))) {
    return al_bool((!(al_truthy(xaeMtpOrTypeP(p0, typs, aliases, modmap)))));
  } else if (al_equal(s, "")) {
    return null;
  } else {
    return al_bool((!(al_truthy(xaeSymBangP(h)) ||
      al_truthy(xaeKnownTypeSymP(h)) ||
      al_truthy(xaeT15RecordHeadP(s)) ||
      al_truthy(xaeT15KwSymP(s)) ||
      al_equal(s, "quote") ||
      al_equal(s, "opt") ||
      al_equal(s, "or") ||
      tpset.has(s) ||
      (!(xaeModLookupTypeArity(s, typs, aliases, modmap) === null)))));
  }
}

/**
 * True for an `(or T1 T2 ...)` union of types: every member `nil`, a symbol, a quoted singleton, a nested union or an
 * application of a builtin or parameterized module type, never a predicate call. Mirrors `xa-ret-or-type-union-p`.
 */
export function xaeMtpOrTypeP(p0: unknown, typs: unknown, aliases: unknown, modmap: unknown): boolean {
  return (
    al_truthy(xaeOrHeadP(p0))
      ? (
        al_truthy(xaeProperListP(p0))
          ? (
            (xaeProperListLenLoop(tail(p0), 0n) >= 2n)
              ? xaeMtpOrArgsP(tail(p0), typs, aliases, modmap)
              : null
          )
          : null
      )
      : null
  );
}

/** Member loop of `xae-mtp-or-type-p`. */
export function xaeMtpOrArgsP(xs: unknown, typs: unknown, aliases: unknown, modmap: unknown): boolean {
  if ((!pairp(xs))) {
    return true;
  } else {
    const a = head(xs);
    return (
      al_truthy((
        (a === null)
          ? true
          : (
            symbolp(a)
              ? true
              : al_or(
                xaeT12QuoteTypeP(a),
                () => al_or(
                  xaeMtpOrTypeP(a, typs, aliases, modmap),
                  () => (
                    pairp(a)
                      ? (
                        symbolp(head(a))
                          ? (
                            (!(head(a) === null))
                              ? (
                                (!al_truthy(xaeRetPredHeadP(a)))
                                  ? al_or(
                                    xaeKnownTypeSymP(head(a)),
                                    () => al_or(
                                      xaeSymBangP(head(a)),
                                      () => (() => {
                                        const ar = xaeModLookupTypeArity(stringDowncase(al_str(head(a))), typs, aliases, modmap);
                                        return (al_bool((!(ar === null))) && al_bool((ar > 0n)));
                                      })()
                                    )
                                  )
                                  : null
                              )
                              : null
                          )
                          : null
                      )
                      : null
                  )
                )
              )
          )
      ))
        ? xaeMtpOrArgsP(tail(xs), typs, aliases, modmap)
        : null
    );
  }
}

/** Collects literal parameter names before rewriting refinements, leaving unquote holes opaque. */
export function xaeMtpParamsScope(ps: unknown, sc: unknown): unknown {
  if (((pairp(ps) === null) || al_truthy(xaeMtpHoleP(ps)))) {
    return sc;
  } else {
    return xaeMtpParamsScope(tail(ps), xaeMtpBind(head(ps), sc));
  }
}

/**
 * Rewrites template parameter types, in-scope refinements, and unquote holes, an unquoted typed name `(,p T)`
 * included (in the macro's lexical environment, as the compiler's `xa-mtp-params-loop` does).
 */
export function xaeMtpParamsLoop(ps: unknown, sc: unknown, mlex: unknown, env: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else if ((pairp(ps) === null)) {
    return xaeMtpRevOnto(acc, ps);
  } else if (al_truthy(xaeMtpHoleP(ps))) {
    return xaeMtpRevOnto(acc, xaeMtpHole(ps, mlex, env));
  } else {
    const p = head(ps);
    return xaeMtpParamsLoop(tail(ps), sc, mlex, env, cons(
      (al_truthy(xaeMtpHoleP(p)) ? xaeMtpHole(p, mlex, env) : (pairp(p) ? (() => {
        const pn = (al_truthy(xaeMtpHoleP(head(p))) ? xaeMtpHole(head(p), mlex, env) : head(p));
        if (pairp(tail(tail(p)))) {
          return [pn, xaeMtpRwRtype(nth(1n, p), mlex, env, sc), xaeMtpSub(nth(2n, p), sc, mlex, env)];
        } else {
          return [pn, xaeMtpRwRtype(nth(1n, p), mlex, env, sc)];
        }
      })() : p)),
      acc
    ));
  }
}

/** Returns rewritten template parameters and their scope for the surrounding body and contracts. */
export function xaeMtpParams(ps: unknown, sc: unknown, mlex: unknown, env: unknown): unknown {
  const psc = xaeMtpParamsScope(ps, sc);
  return cons(xaeMtpParamsLoop(ps, psc, mlex, env, null), psc);
}

/** Scope-aware template rewriter for (lambda params [-> RetType] body...), falling back to opaque on non-standard shapes. */
export function xaeMtpLambda(f: unknown, sc: unknown, mlex: unknown, env: unknown): unknown {
  if ((pairp(tail(f)) && al_truthy(xaeMtpParamsOk(nth(1n, f))))) {
    const pr = xaeMtpParams(nth(1n, f), sc, mlex, env);
    const after = tail(tail(f));
    const hasret = (
      pairp(after) &&
      (
        symbolp(head(after)) &&
        (
          al_equal(stringDowncase(al_str(head(after))), "->") &&
          (pairp(tail(after)) && pairp(tail(tail(after))))
        )
      )
    );
    if (al_truthy(hasret)) {
      return cons(
        head(f),
        cons(
          head(pr),
          cons(
            head(after),
            cons(
              xaeMtpRwRet(head(tail(after)), tail(pr), mlex, env),
              xaeMtpList(tail(tail(after)), tail(pr), mlex, env)
            )
          )
        )
      );
    } else {
      return cons(head(f), cons(head(pr), xaeMtpList(after, tail(pr), mlex, env)));
    }
  } else {
    return xaeMtpOpaque(f, mlex, env);
  }
}

/** Rewrites leading requires/ensures/decreases clauses of a template def body, scoping result only inside ensures. */
export function xaeMtpContractsBody(xs: unknown, sc: unknown, mlex: unknown, env: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((pairp(xs) === null)) {
    return xaeMtpRevOnto(acc, xs);
  } else if (al_truthy(xaeMtpHoleP(xs))) {
    return xaeMtpRevOnto(acc, xaeMtpHole(xs, mlex, env));
  } else {
    const f = head(xs);
    if (al_truthy(xaeMtpHoleP(f))) {
      return xaeMtpContractsBody(tail(xs), sc, mlex, env, cons(xaeMtpHole(f, mlex, env), acc));
    } else if (((!(tail(xs) === null)) && pairp(f) && symbolp(head(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if (al_equal(hn, "ensures")) {
        return xaeMtpContractsBody(tail(xs), sc, mlex, env, cons(cons(head(f), xaeMtpList(tail(f), mapPut(sc, "result", true), mlex, env)), acc));
      } else if ((al_equal(hn, "requires") || al_equal(hn, "decreases"))) {
        return xaeMtpContractsBody(tail(xs), sc, mlex, env, cons(cons(head(f), xaeMtpList(tail(f), sc, mlex, env)), acc));
      } else {
        return xaeMtpListLoop(xs, sc, mlex, env, acc);
      }
    } else {
      return xaeMtpListLoop(xs, sc, mlex, env, acc);
    }
  }
}

/** (def name|(name tp1 ...) params [-> ret] [!caps] body...) emitted by a template: name/tparams belong to use site; params scope contracts/body (`result` only in return refinements and `ensures`). */
export function xaeMtpDef(f: unknown, sc: unknown, mlex: unknown, env: unknown): unknown {
  const hdr = (pairp(tail(f)) ? nth(1n, f) : null);
  const after = ((pairp(tail(f)) && pairp(tail(tail(f)))) ? tail(tail(tail(f))) : null);
  const isdm = al_equal(stringDowncase(al_str(head(f))), "defmacro");
  if ((pairp(tail(f)) &&
    pairp(tail(tail(f))) &&
    al_truthy(xaeMtpHdrOk(hdr)) &&
    (symbolp(hdr) || al_truthy(xaeMtpHoleP(hdr)) || (!al_truthy(isdm))) &&
    al_truthy(xaeMtpParamsOk(nth(2n, f))))) {
    const hasret = (
      al_bool((!al_truthy(isdm))) &&
      (pairp(after) && (symbolp(head(after)) && al_equal(stringDowncase(al_str(head(after))), "->")))
    );
    const retok = (al_bool((!al_truthy(hasret))) || (pairp(tail(after)) && pairp(tail(tail(after)))));
    if ((!al_truthy(retok))) {
      return xaeMtpOpaque(f, mlex, env);
    } else {
      const tpset = (
        (pairp(hdr) && (!al_truthy(xaeMtpHoleP(hdr))))
          ? xaeMtpHdrTpset(tail(hdr), new Map())
          : new Map()
      );
      const env1 = xaeModEnvWithTpset(env, tpset);
      const pr = xaeMtpParams(nth(2n, f), sc, mlex, env1);
      const bsc = tail(pr);
      const nhdr = xaeMtpRwHdr(hdr, mlex, env);
      const nret = (
        al_truthy(hasret)
          ? xaeMtpRwRet(head(tail(after)), mapPut(bsc, "result", true), mlex, env1)
          : null
      );
      const after1 = (al_truthy(hasret) ? tail(tail(after)) : after);
      const hascap = (
        (!al_truthy(isdm))
          ? (
            pairp(after1)
              ? (
                pairp(tail(after1))
                  ? al_or(
                    xaeSymBangP(head(after1)),
                    () => (pairp(head(after1)) ? xaeSymBangP(head(head(after1))) : null)
                  )
                  : null
              )
              : null
          )
          : null
      );
      const rem = (al_truthy(hascap) ? tail(after1) : after1);
      const nbody = (
        al_truthy(isdm)
          ? xaeMtpList(rem, bsc, mlex, env1)
          : xaeMtpContractsBody(rem, bsc, mlex, env1, null)
      );
      const wcap = (al_truthy(hascap) ? cons(head(after1), nbody) : nbody);
      const nrest = (al_truthy(hasret) ? cons(head(after), cons(nret, wcap)) : wcap);
      return cons(head(f), cons(nhdr, cons(head(pr), nrest)));
    }
  } else {
    return xaeMtpOpaque(f, mlex, env);
  }
}

/** Validates that a template let/let* binding list has standard symbol, hole, or (lhs init) entries. */
export function xaeMtpBndsOk(bnds: unknown): unknown {
  if ((bnds === null)) {
    return true;
  } else if ((pairp(bnds) === null)) {
    return null;
  } else {
    const b = head(bnds);
    if (((symbolp(b) && (!(b === null))) ||
      al_truthy(xaeMtpHoleP(b)) ||
      (pairp(b) &&
        al_truthy(xaeProperListP(b)) &&
        pairp(tail(b)) &&
        (tail(tail(b)) === null) &&
        (symbolp(head(b)) ||
          al_truthy(xaeMtpHoleP(head(b))) ||
          (pairp(head(b)) &&
            (symbolp(head(head(b))) || al_truthy(xaeMtpHoleP(head(head(b))))) &&
            pairp(tail(head(b))) &&
            (tail(tail(head(b))) === null)))))) {
      return xaeMtpBndsOk(tail(bnds));
    } else {
      return null;
    }
  }
}

/**
 * rewrite the inits of a let-style binding list; returns (rewritten-bindings . scope-for-body). A typed binder's spec
 * sees the binder itself as well (`xae-mod-rw-bnd-pair`).
 */
export function xaeMtpBndsLoop(bnds: unknown, sc: unknown, isstar: unknown, nsc: unknown, mlex: unknown, env: unknown, acc: unknown): unknown {
  if ((pairp(bnds) === null)) {
    return cons(reverse(acc), nsc);
  } else {
    const b = head(bnds);
    if (al_truthy(xaeMtpHoleP(b))) {
      return xaeMtpBndsLoop(tail(bnds), sc, isstar, nsc, mlex, env, cons(xaeMtpHole(b, mlex, env), acc));
    } else if (pairp(b)) {
      const lhs = head(b);
      const init = xaeMtpSub(nth(1n, b), (al_truthy(isstar) ? nsc : sc), mlex, env);
      const nlhs = (al_truthy(xaeMtpHoleP(lhs)) ? xaeMtpHole(lhs, mlex, env) : (pairp(lhs) ? [
        (al_truthy(xaeMtpHoleP(head(lhs))) ? xaeMtpHole(head(lhs), mlex, env) : head(lhs)),
        xaeMtpRwRtype(nth(1n, lhs), mlex, env, xaeMtpBind(lhs, (al_truthy(isstar) ? nsc : sc)))
      ] : lhs));
      return xaeMtpBndsLoop(tail(bnds), sc, isstar, xaeMtpBind(lhs, nsc), mlex, env, cons([nlhs, init], acc));
    } else {
      return xaeMtpBndsLoop(tail(bnds), sc, isstar, xaeMtpBind(b, nsc), mlex, env, cons(b, acc));
    }
  }
}

/** Scope-aware template rewriter for let/let* /par-let, propagating sequential vs parallel binder scopes. */
export function xaeMtpLet(f: unknown, sc: unknown, mlex: unknown, env: unknown): unknown {
  const bnds = nth(1n, f);
  if ((pairp(tail(f)) === null)) {
    return xaeMtpOpaque(f, mlex, env);
  } else if (al_truthy(xaeMtpHoleP(bnds))) {
    return cons(head(f), cons(xaeMtpHole(bnds, mlex, env), xaeMtpList(tail(tail(f)), sc, mlex, env)));
  } else if (al_truthy(xaeMtpBndsOk(bnds))) {
    const isstar = al_equal(stringDowncase(al_str(head(f))), "let*");
    const br = xaeMtpBndsLoop(bnds, sc, isstar, sc, mlex, env, null);
    return cons(head(f), cons(head(br), xaeMtpList(tail(tail(f)), tail(br), mlex, env)));
  } else {
    return xaeMtpOpaque(f, mlex, env);
  }
}

/** Scope-aware template rewriter for (bind/mv-let vars producer body...), scoping vars only over body. */
export function xaeMtpBindForm(f: unknown, sc: unknown, mlex: unknown, env: unknown): unknown {
  if ((pairp(tail(f)) && pairp(tail(tail(f))) && al_truthy(xaeMtpParamsOk(nth(1n, f))))) {
    const pr = xaeMtpParams(nth(1n, f), sc, mlex, env);
    return cons(
      head(f),
      cons(
        head(pr),
        cons(xaeMtpSub(nth(2n, f), sc, mlex, env), xaeMtpList(tail(tail(tail(f))), tail(pr), mlex, env))
      )
    );
  } else {
    return xaeMtpOpaque(f, mlex, env);
  }
}

/** Rewrites template cond clauses while preserving unquote holes and dotted tails. */
export function xaeMtpCondCls(cls: unknown, sc: unknown, mlex: unknown, env: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return reverse(acc);
  } else if ((pairp(cls) === null)) {
    return xaeMtpRevOnto(acc, cls);
  } else if (al_truthy(xaeMtpHoleP(cls))) {
    return xaeMtpRevOnto(acc, xaeMtpHole(cls, mlex, env));
  } else {
    const cl = head(cls);
    return xaeMtpCondCls(tail(cls), sc, mlex, env, cons((al_truthy(xaeMtpHoleP(cl)) ? xaeMtpHole(cl, mlex, env) : xaeMtpList(cl, sc, mlex, env)), acc));
  }
}

/** Rewrites template case clauses keeping datum keys opaque (holes only) and rewriting arm bodies. */
export function xaeMtpCaseCls(cls: unknown, sc: unknown, mlex: unknown, env: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return reverse(acc);
  } else if ((pairp(cls) === null)) {
    return xaeMtpRevOnto(acc, cls);
  } else if (al_truthy(xaeMtpHoleP(cls))) {
    return xaeMtpRevOnto(acc, xaeMtpHole(cls, mlex, env));
  } else {
    const cl = head(cls);
    return xaeMtpCaseCls(tail(cls), sc, mlex, env, cons(
      (al_truthy(xaeMtpHoleP(cl)) ? xaeMtpHole(cl, mlex, env) : (pairp(cl) ? cons(xaeMtpOpaque(head(cl), mlex, env), xaeMtpList(tail(cl), sc, mlex, env)) : cl)),
      acc
    ));
  }
}

/** Iteratively detects whether a match pattern contains any unquote/unquote-splicing hole. */
export function xaeMtpPatHasHole(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else if (al_truthy(xaeMtpHoleP(head(stk)))) {
    return true;
  } else if (pairp(head(stk))) {
    return xaeMtpPatHasHole(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))));
  } else {
    return xaeMtpPatHasHole(tail(stk));
  }
}

/**
 * Variables an opaque (hole-carrying) pattern may bind: every binder symbol (including record pun `(:k)` and
 * `(: pat T)` / `(:k :opt pat [dflt])`) except list heads, quoted data, `_`, `t`, and `nil`.
 */
export function xaeMtpPatSyms(stk: unknown, sc: unknown): unknown {
  if ((stk === null)) {
    return sc;
  } else if (symbolp(head(stk))) {
    const s = stringDowncase(al_str(head(stk)));
    if (((head(stk) === null) || al_equal(s, "_") || al_equal(s, "t"))) {
      return xaeMtpPatSyms(tail(stk), sc);
    } else {
      return xaeMtpPatSyms(tail(stk), mapPut(sc, s, true));
    }
  } else if (pairp(head(stk))) {
    const p = head(stk);
    const rem = tail(stk);
    if ((symbolp(head(p)) && (!(head(p) === null)))) {
      const hs = stringDowncase(al_str(head(p)));
      if ((al_equal(hs, "quote") || al_equal(hs, "__xa_vec_lit"))) {
        return xaeMtpPatSyms(rem, sc);
      } else if ((al_equal(hs, ":") && pairp(tail(p)))) {
        return xaeMtpPatSyms(cons(head(tail(p)), rem), sc);
      } else if (((al_len(hs) > 1n) && (al_at(hs, 0n) === 58n))) {
        if ((tail(p) === null)) {
          const pun = al_sub(hs, 1n, al_len(hs));
          if ((al_equal(pun, "_") || al_equal(pun, "t") || al_equal(pun, "nil"))) {
            return xaeMtpPatSyms(rem, sc);
          } else {
            return xaeMtpPatSyms(rem, mapPut(sc, pun, true));
          }
        } else if ((pairp(tail(p)) &&
          symbolp(head(tail(p))) &&
          al_equal(stringDowncase(al_str(head(tail(p)))), ":opt") &&
          pairp(tail(tail(p))))) {
          return xaeMtpPatSyms(cons(head(tail(tail(p))), rem), sc);
        } else {
          return xaeMtpPatSyms(cons(tail(p), rem), sc);
        }
      } else {
        return xaeMtpPatSyms(cons(tail(p), rem), sc);
      }
    } else {
      return xaeMtpPatSyms(cons(head(p), cons(tail(p), rem)), sc);
    }
  } else {
    return xaeMtpPatSyms(tail(stk), sc);
  }
}

/** Rewrites template match/recv-match clauses (including :after and hole-carrying patterns) with per-arm scopes. */
export function xaeMtpMatchCls(cls: unknown, isrecv: unknown, sc: unknown, mlex: unknown, env: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return reverse(acc);
  } else if ((pairp(cls) === null)) {
    return xaeMtpRevOnto(acc, cls);
  } else if (al_truthy(xaeMtpHoleP(cls))) {
    return xaeMtpRevOnto(acc, xaeMtpHole(cls, mlex, env));
  } else {
    const cl = head(cls);
    return xaeMtpMatchCls(tail(cls), isrecv, sc, mlex, env, cons(
      (al_truthy(xaeMtpHoleP(cl)) ? xaeMtpHole(cl, mlex, env) : ((pairp(cl) === null) ? cl : ((al_truthy(isrecv) &&
        pairp(head(cl)) &&
        symbolp(head(head(cl))) &&
        al_equal(stringDowncase(al_str(head(head(cl)))), ":after") &&
        pairp(tail(head(cl)))) ? cons(
        [head(head(cl)), xaeMtpSub(nth(1n, head(cl)), sc, mlex, env)],
        xaeMtpList(tail(cl), sc, mlex, env)
      ) : (al_truthy(xaeMtpPatHasHole([head(cl)])) ? cons(
        xaeMtpOpaque(head(cl), mlex, env),
        xaeMtpList(tail(cl), xaeMtpPatSyms([head(cl)], sc), mlex, env)
      ) : (() => {
        const pr = xaeModPatEval(head(cl), null, env, sc);
        return cons(head(pr), xaeMtpList(tail(cl), tail(pr), mlex, env));
      })())))),
      acc
    ));
  }
}

/** Qualifies a macro-template call head, rewriting unshadowed control/effectful builtins to unshadowable __xa_b_* aliases. */
export function xaeMtpCallHead(s: unknown, sc: unknown, env: unknown): unknown {
  const r = xaeMtpSym(s, sc, env);
  if ((symbolp(r) && al_eq(r, s) && (!(s === null)))) {
    const nm = stringDowncase(al_str(s));
    if (((al_bool(sc.has(nm)) === null) && al_truthy(xaeMtpShieldedBiP(nm)))) {
      return stringToSymbol(("__xa_b_" + nm));
    } else {
      return r;
    }
  } else {
    return r;
  }
}

/** Scope-aware template rewriter for (if-some/when-some bnds body...), scoping binders over then/body only. */
export function xaeMtpSomeForm(f: unknown, isIf: unknown, sc: unknown, mlex: unknown, env: unknown): unknown {
  if ((pairp(tail(f)) === null)) {
    return xaeMtpOpaque(f, mlex, env);
  } else {
    const spec = nth(1n, f);
    const rest = tail(tail(f));
    if (al_truthy(xaeMtpHoleP(spec))) {
      return cons(head(f), cons(xaeMtpHole(spec, mlex, env), xaeMtpList(rest, sc, mlex, env)));
    } else if ((pairp(spec) &&
      (symbolp(head(spec)) || al_truthy(xaeMtpHoleP(head(spec)))) &&
      al_truthy(xaeProperListP(spec)) &&
      (xaeProperListLenLoop(spec, 0n) === 2n))) {
      const br = xaeMtpBndsLoop([spec], sc, true, sc, mlex, env, null);
      const nspec = head(head(br));
      const bsc = tail(br);
      if ((al_truthy(isIf) && pairp(rest))) {
        return cons(
          head(f),
          cons(nspec, cons(xaeMtpSub(head(rest), bsc, mlex, env), xaeMtpList(tail(rest), sc, mlex, env)))
        );
      } else {
        return cons(head(f), cons(nspec, xaeMtpList(rest, bsc, mlex, env)));
      }
    } else if ((pairp(spec) && al_truthy(xaeMtpBndsOk(spec)))) {
      const br = xaeMtpBndsLoop(spec, sc, true, sc, mlex, env, null);
      const bsc = tail(br);
      if ((al_truthy(isIf) && pairp(rest))) {
        return cons(
          head(f),
          cons(head(br), cons(xaeMtpSub(head(rest), bsc, mlex, env), xaeMtpList(tail(rest), sc, mlex, env)))
        );
      } else {
        return cons(head(f), cons(head(br), xaeMtpList(rest, bsc, mlex, env)));
      }
    } else {
      return xaeMtpOpaque(f, mlex, env);
    }
  }
}

/** Scope-aware template rewriter for (if-match/when-match pat scrut body...), scoping pattern binders over then/body only. */
export function xaeMtpIfmatchForm(f: unknown, isIf: unknown, sc: unknown, mlex: unknown, env: unknown): unknown {
  if (((pairp(tail(f)) === null) || (pairp(tail(tail(f))) === null))) {
    return xaeMtpOpaque(f, mlex, env);
  } else {
    const pat = nth(1n, f);
    const nscrut = xaeMtpSub(nth(2n, f), sc, mlex, env);
    const rest = tail(tail(tail(f)));
    const pr = (
      al_truthy(xaeMtpPatHasHole([pat]))
        ? cons(xaeMtpOpaque(pat, mlex, env), xaeMtpPatSyms([pat], sc))
        : xaeModPatEval(pat, null, env, sc)
    );
    const npat = head(pr);
    const psc = tail(pr);
    if ((al_truthy(isIf) && pairp(rest))) {
      return cons(
        head(f),
        cons(
          npat,
          cons(nscrut, cons(xaeMtpSub(head(rest), psc, mlex, env), xaeMtpList(tail(rest), sc, mlex, env)))
        )
      );
    } else {
      return cons(head(f), cons(npat, cons(nscrut, xaeMtpList(rest, psc, mlex, env))));
    }
  }
}

/** Main scope-aware quasiquote template rewriter qualifying free module symbols without capturing template binders. */
export function xaeMtpExpr(f: unknown, sc: unknown, mlex: unknown, env: unknown): unknown {
  if (vecp(f)) {
    return xaeMtpOpaque(f, mlex, env);
  } else if ((pairp(f) === null)) {
    if ((symbolp(f) && (!(f === null)))) {
      return xaeMtpSym(f, sc, env);
    } else {
      return f;
    }
  } else if (al_truthy(xaeMtpHoleP(f))) {
    return xaeMtpHole(f, mlex, env);
  } else if ((xaeProperListP(f) === null)) {
    return xaeMtpOpaque(f, mlex, env);
  } else if ((symbolp(head(f)) === null)) {
    return xaeMtpList(f, sc, mlex, env);
  } else {
    const hn = stringDowncase(al_str(head(f)));
    if ((al_equal(hn, "quote") ||
      al_equal(hn, "__xa_vec_lit") ||
      al_equal(hn, "quasiquote") ||
      al_equal(hn, "unquote") ||
      al_equal(hn, "unquote-splicing") ||
      al_equal(hn, "struct") ||
      al_equal(hn, "defstruct") ||
      al_equal(hn, "data") ||
      al_equal(hn, "type") ||
      al_equal(hn, "module") ||
      al_equal(hn, "import") ||
      al_equal(hn, "export"))) {
      return xaeMtpOpaque(f, mlex, env);
    } else if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let"))) {
      return xaeMtpLet(f, sc, mlex, env);
    } else if (al_equal(hn, "lambda")) {
      return xaeMtpLambda(f, sc, mlex, env);
    } else if ((al_equal(hn, "bind") || al_equal(hn, "mv-let"))) {
      return xaeMtpBindForm(f, sc, mlex, env);
    } else if ((al_equal(hn, "if-some") || al_equal(hn, "when-some"))) {
      return xaeMtpSomeForm(f, al_equal(hn, "if-some"), sc, mlex, env);
    } else if ((al_equal(hn, "if-match") || al_equal(hn, "when-match"))) {
      return xaeMtpIfmatchForm(f, al_equal(hn, "if-match"), sc, mlex, env);
    } else if ((al_equal(hn, "def") ||
      al_equal(hn, "defun") ||
      al_equal(hn, "def-") ||
      al_equal(hn, "defun-local") ||
      al_equal(hn, "defmacro"))) {
      return xaeMtpDef(f, sc, mlex, env);
    } else if (al_equal(hn, "cond")) {
      return cons(head(f), xaeMtpCondCls(tail(f), sc, mlex, env, null));
    } else if (al_equal(hn, "case")) {
      if (pairp(tail(f))) {
        return cons(
          head(f),
          cons(xaeMtpSub(nth(1n, f), sc, mlex, env), xaeMtpCaseCls(tail(tail(f)), sc, mlex, env, null))
        );
      } else {
        return f;
      }
    } else if (al_equal(hn, "match")) {
      if (pairp(tail(f))) {
        return cons(
          head(f),
          cons(xaeMtpSub(nth(1n, f), sc, mlex, env), xaeMtpMatchCls(tail(tail(f)), null, sc, mlex, env, null))
        );
      } else {
        return f;
      }
    } else if (al_equal(hn, "recv-match")) {
      return cons(head(f), xaeMtpMatchCls(tail(f), true, sc, mlex, env, null));
    } else if ((al_equal(hn, "if") ||
      al_equal(hn, "and") ||
      al_equal(hn, "or") ||
      al_equal(hn, "progn") ||
      al_equal(hn, "__xa_while") ||
      al_equal(hn, "catch-return") ||
      al_equal(hn, "return-val") ||
      al_equal(hn, "values") ||
      al_equal(hn, "with-arena") ||
      al_equal(hn, "future") ||
      al_equal(hn, "->>"))) {
      return cons(head(f), xaeMtpList(tail(f), sc, mlex, env));
    } else {
      return cons(xaeMtpCallHead(head(f), sc, env), xaeMtpList(tail(f), sc, mlex, env));
    }
  }
}

/** names a template defines itself (def/defun/defmacro heads at any depth): they belong to the use site */
export function xaeMtpDefNames(stk: unknown, sc: unknown): unknown {
  if ((stk === null)) {
    return sc;
  } else if ((pairp(head(stk)) === null)) {
    return xaeMtpDefNames(tail(stk), sc);
  } else {
    const x = head(stk);
    const hd = head(x);
    const hn = (symbolp(hd) ? stringDowncase(al_str(hd)) : "");
    const dnm = (
      ((al_equal(hn, "def") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun-local") ||
          al_equal(hn, "defmacro")) &&
        pairp(tail(x)))
        ? xaeDefHdrName(nth(1n, x))
        : null
    );
    const sc2 = ((!(dnm === null)) ? mapPut(sc, stringDowncase(al_str(dnm)), true) : sc);
    return xaeMtpDefNames(cons(head(x), cons(tail(x), tail(stk))), sc2);
  }
}

/** Entry point for hygienic module template rewriting, pre-seeding scope with use-site def names in the template. */
export function xaeModTplRoot(form: unknown, mlex: unknown, env: unknown): unknown {
  return xaeMtpExpr(form, xaeMtpDefNames([form], new Map()), mlex, env);
}

/** Rewrites expressions inside unquote holes within a quasiquoted vector literal. */
export function xaeModRwQqVec(v: unknown, i: unknown, n: unknown, depth: unknown, lex: unknown, env: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return vec(...reverse(acc));
  } else {
    return xaeModRwQqVec(v, al_wrap((i + 1n)), n, depth, lex, env, cons(xaeModRwQq(al_at(v, i), depth, lex, env), acc));
  }
}

/** Non-template quasiquote rewriter that leaves template data untouched and rewrites only depth-0 unquote holes. */
export function xaeModRwQq(form: unknown, depth: unknown, lex: unknown, env: unknown): unknown {
  if (vecp(form)) {
    return xaeModRwQqVec(form, 0n, al_len(form), depth, lex, env, null);
  } else if ((!pairp(form))) {
    return form;
  } else {
    const hd = head(form);
    const tl = tail(form);
    if ((symbolp(hd) &&
      (al_equal(stringDowncase(al_str(hd)), "unquote") ||
        al_equal(stringDowncase(al_str(hd)), "unquote-splicing")) &&
      pairp(tl) &&
      (tail(tl) === null))) {
      if ((depth === 0n)) {
        return [hd, xaeModRwExpr(head(tl), lex, env)];
      } else {
        return [hd, xaeModRwQq(head(tl), al_wrap((depth - 1n)), lex, env)];
      }
    } else if ((symbolp(hd) &&
      al_equal(stringDowncase(al_str(hd)), "quasiquote") &&
      pairp(tl) &&
      (tail(tl) === null))) {
      return [hd, xaeModRwQq(head(tl), al_wrap((depth + 1n)), lex, env)];
    } else {
      return cons(xaeModRwQq(hd, depth, lex, env), xaeModRwQq(tl, depth, lex, env));
    }
  }
}

/**
 * macro-time code (a defmacro body, a macro-time helper copy) calls a flowing module helper through its
 * macro-time copy `<mod>/__xa_mh_<name>`; the helper's own run-time definition is never altered
 */
export function xaeModRwCsym(s: unknown, lex: unknown, env: unknown, callp: unknown): unknown {
  const r = xaeModRwSym(s, lex, null, env);
  if ((al_truthy(callp) &&
    (al_len(env) > 10n) &&
    (!(al_at(env, 7n) === null)) &&
    (!(al_at(env, 0n) === null)) &&
    symbolp(s) &&
    (!(s === null)))) {
    const nm = stringDowncase(al_str(s));
    if (((!lex.has(nm)) &&
      (al_at(env, 10n)).has(nm) &&
      al_equal(stringDowncase(al_str(r)), (al_at(env, 0n) + "/" + nm)))) {
      return stringToSymbol((al_at(env, 0n) + "/__xa_mh_" + nm));
    } else {
      return r;
    }
  } else {
    return r;
  }
}

/** A let-shaped datum is rewritten as a binding form only if every entry is (lhs rhs). */
export function xaeModBndsPairListP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((!pairp(xs))) {
    return null;
  } else {
    const b = head(xs);
    return (
      pairp(b)
        ? (pairp(tail(b)) ? ((tail(tail(b)) === null) ? xaeModBndsPairListP(tail(xs)) : null) : null)
        : null
    );
  }
}

/** Clause walkers require a proper list of nonempty proper clauses, not raw macro data. */
export function xaeModAllProperPairsP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((!pairp(xs))) {
    return null;
  } else if ((pairp(head(xs)) && al_truthy(xaeProperListP(head(xs))))) {
    return xaeModAllProperPairsP(tail(xs));
  } else {
    return null;
  }
}

/** Rewrites module expressions without applying special-form walkers to opaque macro arguments. */
export function xaeModRwExpr(expr: unknown, lex: unknown, env: unknown): unknown {
  if ((!pairp(expr))) {
    if (symbolp(expr)) {
      return xaeModRwCsym(expr, lex, env, true);
    } else {
      return expr;
    }
  } else if ((!al_truthy(xaeProperListP(tail(expr))))) {
    return expr;
  } else {
    const hd = head(expr);
    const args = tail(expr);
    if ((!symbolp(hd))) {
      return xaeModRwExprs(expr, lex, env);
    } else {
      const hn = stringDowncase(al_str(hd));
      if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
        if ((al_equal(hn, "quote") &&
          (al_len(env) > 7n) &&
          (!(al_at(env, 7n) === null)) &&
          pairp(args) &&
          al_truthy(xaeMflMemq(expr, al_at(env, 8n))))) {
          return [hd, xaeMtpSym(head(args), new Map(), env)];
        } else {
          return expr;
        }
      } else if (al_equal(hn, "quasiquote")) {
        if ((!(pairp(args) && (tail(args) === null)))) {
          return xaeRaise("Malformed quasiquote: expects 1 argument");
        } else {
          return [
            hd,
            (
              ((al_len(env) > 7n) &&
                (!(al_at(env, 7n) === null)) &&
                al_truthy(xaeMflMemq(expr, al_at(env, 8n))))
                ? xaeModTplRoot(head(args), lex, env)
                : xaeModRwQq(head(args), 0n, lex, env)
            )
          ];
        }
      } else if (al_equal(hn, "module")) {
        return xaeRaise("Module error: module must be at top level");
      } else if (al_equal(hn, "import")) {
        return xaeRaise("Module error: (import ...) is only allowed at top level or inside (module ...)");
      } else if (((al_equal(hn, "let") || al_equal(hn, "par-let") || al_equal(hn, "let*")) &&
        pairp(args) &&
        al_truthy(xaeModBndsPairListP(head(args))))) {
        const br = xaeModRwLetBnds(head(args), lex, lex, al_equal(hn, "let*"), env, null);
        const rbnds = head(br);
        const blex = tail(br);
        return cons(hd, cons(rbnds, xaeModRwExprs(tail(args), blex, env)));
      } else if (((al_equal(hn, "mv-let") || al_equal(hn, "bind")) &&
        pairp(args) &&
        pairp(tail(args)) &&
        al_truthy(xaeProperListP(head(args))))) {
        const pr = xaeModRwParams(head(args), lex, env);
        const nbnds = head(pr);
        const nlex = tail(pr);
        return cons(
          hd,
          cons(
            nbnds,
            cons(xaeModRwExpr(head(tail(args)), lex, env), xaeModRwExprs(tail(tail(args)), nlex, env))
          )
        );
      } else if ((al_equal(hn, "lambda") && pairp(args) && al_truthy(xaeProperListP(head(args))))) {
        const pr = xaeModRwParams(head(args), lex, env);
        const nparams = head(pr);
        const nlex = tail(pr);
        const after = tail(args);
        const hasret = (
          pairp(after) &&
          (
            symbolp(head(after)) &&
            (al_equal(stringDowncase(al_str(head(after))), "->") && pairp(tail(after)))
          )
        );
        if (al_truthy(hasret)) {
          const nret = xaeModRwRetSig(head(tail(after)), nlex, env);
          return cons(hd, cons(nparams, cons(head(after), cons(nret, xaeModRwExprs(tail(tail(after)), nlex, env)))));
        } else {
          return cons(hd, cons(nparams, xaeModRwExprs(after, nlex, env)));
        }
      } else if ((al_equal(hn, "case") && pairp(args) && al_truthy(xaeModAllProperPairsP(tail(args))))) {
        return cons(hd, cons(xaeModRwExpr(head(args), lex, env), xaeModRwCaseCls(tail(args), lex, env, null)));
      } else if ((al_equal(hn, "cond") && al_truthy(xaeModAllProperPairsP(args)))) {
        return cons(hd, xaeModRwCondCls(args, lex, env, null));
      } else if ((al_equal(hn, "match") && pairp(args) && al_truthy(xaeModAllProperPairsP(tail(args))))) {
        return cons(
          hd,
          cons(xaeModRwExpr(head(args), lex, env), xaeModRwMatchCls(tail(args), null, lex, env, null))
        );
      } else if ((al_equal(hn, "recv-match") && al_truthy(xaeModAllProperPairsP(args)))) {
        return cons(hd, xaeModRwMatchCls(args, true, lex, env, null));
      } else if (((al_equal(hn, "if-some") || al_equal(hn, "when-some")) && pairp(args) && pairp(tail(args)))) {
        return xaeT18ModRwSome(hd, hn, args, lex, env);
      } else if (((al_equal(hn, "if-match") || al_equal(hn, "when-match")) &&
        pairp(args) &&
        pairp(tail(args)) &&
        pairp(tail(tail(args))))) {
        return xaeT18ModRwIfmatch(hd, hn, args, lex, env);
      } else if (al_equal(hn, "pack-dyn")) {
        return xaeT18bModRwPackDyn(hd, args, lex, env);
      } else if ((al_equal(hn, "if") ||
        al_equal(hn, "and") ||
        al_equal(hn, "or") ||
        al_equal(hn, "progn") ||
        al_equal(hn, "catch-return") ||
        al_equal(hn, "return-val") ||
        al_equal(hn, "values") ||
        al_equal(hn, "with-arena") ||
        al_equal(hn, "future") ||
        al_equal(hn, "->>") ||
        al_equal(hn, "let") ||
        al_equal(hn, "let*") ||
        al_equal(hn, "par-let") ||
        al_equal(hn, "mv-let") ||
        al_equal(hn, "bind") ||
        al_equal(hn, "lambda") ||
        al_equal(hn, "case") ||
        al_equal(hn, "cond") ||
        al_equal(hn, "match") ||
        al_equal(hn, "recv-match") ||
        al_equal(hn, "if-some") ||
        al_equal(hn, "when-some") ||
        al_equal(hn, "if-match") ||
        al_equal(hn, "when-match"))) {
        return cons(hd, xaeModRwExprs(args, lex, env));
      } else if ((al_equal(hn, "setq") || al_equal(hn, "defvar") || al_equal(hn, "while"))) {
        return xaeRaise(("Pure error: Alien is strictly pure; " + hn + " is not supported"));
      } else {
        const nhd = xaeModRwCsym(hd, lex, env, xaeMflMemq(expr, al_at(env, 8n)));
        return cons(nhd, xaeModRwExprs(args, lex, env));
      }
    }
  }
}

/** Tail-recursively applies xae-mod-rw-expr across a list of expressions. */
export function xaeModRwExprsLoop(xs: unknown, lex: unknown, env: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaeModRwExprsLoop(tail(xs), lex, env, cons(xaeModRwExpr(head(xs), lex, env), acc));
  }
}

/** Rewrites a list of module expressions under the current lexical shadowing map. */
export function xaeModRwExprs(xs: unknown, lex: unknown, env: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    return xaeModRwExprsLoop(xs, lex, env, null);
  }
}

/** Merges local module type arities with exported types brought in via unqualified imports. */
export function xaeModAllTypesMap(env: readonly unknown[]): XaeStrIntMap {
  const typmap = al_at(env, 2n);
  const unqual = al_at(env, 4n);
  const modmap = al_at(env, 6n);
  return xaeModCollectTypsUnqual(mapKeys(unqual), unqual, modmap, typmap);
}

/** Populates a type-arity map with every unqualified-imported symbol that names an exported struct or data type. */
export function xaeModCollectTypsUnqual(ks: XaeStrList, unqual: ReadonlyMap<string, XaeStrPair>, modmap: ReadonlyMap<string, readonly unknown[]>, acc: XaeStrIntMap): XaeStrIntMap {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    const tmod = head((unqual.get(k) ?? null));
    if (al_truthy(xaeModIsExportedTypeP(tmod, k, modmap))) {
      const mrec = (modmap.get(tmod) ?? null);
      const ar0 = ((mrec === null) ? 0n : ((al_at(mrec, 2n)).get(k) ?? null));
      const ar = (numberp(ar0) ? ar0 : 0n);
      return xaeModCollectTypsUnqual(tail(ks), unqual, modmap, mapPut(acc, k, ar));
    } else {
      return xaeModCollectTypsUnqual(tail(ks), unqual, modmap, acc);
    }
  }
}

/** Resolves the generic parameter arity of a local or alias/module-qualified type name. */
export function xaeModLookupTypeArity(hs: unknown, typs: unknown, aliases: unknown, modmap: unknown): unknown {
  const sl = xaeModLastSlash(hs, 0n, -1n);
  if (((sl > 0n) && (al_wrap((sl + 1n)) < al_len(hs)))) {
    const pfx = al_sub(hs, 0n, sl);
    const mem = al_sub(hs, al_wrap((sl + 1n)), al_len(hs));
    const ah = ((aliases === null) ? null : (aliases.get(pfx) ?? null));
    const tm = ((ah === null) ? pfx : al_at(ah, 0n));
    const mrec = ((modmap === null) ? null : (modmap.get(tm) ?? null));
    if ((mrec === null)) {
      return null;
    } else {
      return ((al_at(mrec, 2n)).get(mem) ?? null);
    }
  } else {
    return (typs.get(hs) ?? null);
  }
}

/** Checks that every argument in a module-level compound type expression is a valid type expression. */
export function xaeModTypeExprListP(xs: unknown, typs: unknown, aliases: unknown, modmap: unknown, tpset: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((pairp(xs) && al_truthy(xaeModTypeExprP(head(xs), typs, aliases, modmap, tpset)))) {
    return xaeModTypeExprListP(tail(xs), typs, aliases, modmap, tpset);
  } else {
    return null;
  }
}

/** Module-pass predicate distinguishing valid type expressions from return-type refinement pairs (T pred). */
export function xaeModTypeExprP(expr: unknown, typs: unknown, aliases: unknown, modmap: unknown, tpset: unknown): unknown {
  if (symbolp(expr)) {
    const ls = (
      al_truthy(xaeT21aSymAmpP(expr))
        ? al_sub(stringDowncase(al_str(expr)), 1n, al_len(al_str(expr)))
        : xaeUnbangTypeStr(expr)
    );
    return al_or(
      xaeAtomicTypeSymP(expr),
      () => al_or(
        (al_truthy(xaeSymBangP(expr)) ? xaeTypeFbipBaseP(ls) : null),
        () => (
          tpset.has(stringDowncase(al_str(expr)))
            ? true
            : (() => {
              const ar = xaeModLookupTypeArity(ls, typs, aliases, modmap);
              return (al_bool((!(ar === null))) && al_bool((ar === 0n)));
            })()
        )
      )
    );
  } else if (al_truthy(xaeT12QuoteTypeP(expr))) {
    return al_bool((!(xaeT12SingletonName(expr) === null)));
  } else if ((al_truthy(xaeT12RefineShapeP(expr)) &&
    al_truthy(xaeT12ModRefineBaseArityP(head(expr), typs, aliases, modmap, tpset)))) {
    return true;
  } else if ((pairp(expr) &&
    (xaeProperListLenLoop(expr, 0n) >= 0n) &&
    symbolp(head(expr)) &&
    (!(head(expr) === null)) &&
    (!(al_eq(head(expr), true))))) {
    const hd = head(expr);
    const args = tail(expr);
    const rawS = stringDowncase(al_str(hd));
    const isBang = xaeSymBangP(hd);
    const s = xaeUnbangTypeStr(hd);
    const n = xaeProperListLenLoop(args, 0n);
    if (al_truthy(xaeT15RecordHeadP(s))) {
      return true;
    } else if (al_equal(s, "dyn")) {
      return al_bool((n === 1n));
    } else if ((al_truthy(isBang) && al_equal(s, "vec"))) {
      return (
        al_truthy(((n === 1n) ? true : ((n === 2n) ? xaeVecLenOkP(head(tail(args))) : null)))
          ? xaeModTypeExprP(head(args), typs, aliases, modmap, tpset)
          : null
      );
    } else if ((al_truthy(isBang) && al_equal(s, "map"))) {
      return ((n === 2n) ? xaeModTypeExprListP(args, typs, aliases, modmap, tpset) : null);
    } else if ((al_truthy(isBang) && al_truthy(xaeTypedVecHeadP(s)))) {
      return ((n === 1n) ? xaeVecLenOkP(head(args)) : null);
    } else if (((al_truthy(isBang) || al_truthy(xaeT21aSymAmpP(hd))) &&
      al_truthy((() => {
        const ar = xaeModLookupTypeArity(al_sub(rawS, 1n, al_len(rawS)), typs, aliases, modmap);
        return (al_bool((!(ar === null))) && (al_bool((ar > 0n)) && al_bool((n === ar))));
      })()))) {
      return xaeModTypeExprListP(args, typs, aliases, modmap, tpset);
    } else if (al_truthy(isBang)) {
      return null;
    } else if (al_equal(s, "vec")) {
      return (
        al_truthy(((n === 1n) ? true : ((n === 2n) ? xaeVecLenOkP(head(tail(args))) : null)))
          ? xaeModTypeExprP(head(args), typs, aliases, modmap, tpset)
          : null
      );
    } else if (al_truthy(xaeTypedVecHeadP(s))) {
      return ((n === 1n) ? xaeVecLenOkP(head(args)) : null);
    } else if ((al_equal(s, "list") || al_equal(s, "pvec") || al_equal(s, "?") || al_equal(s, "future"))) {
      return ((n === 1n) ? xaeModTypeExprP(head(args), typs, aliases, modmap, tpset) : null);
    } else if ((al_equal(s, "map") || al_equal(s, "pair"))) {
      return ((n === 2n) ? xaeModTypeExprListP(args, typs, aliases, modmap, tpset) : null);
    } else if ((al_equal(s, "values") || al_equal(s, "tuple"))) {
      return ((n >= 1n) ? xaeModTypeExprListP(args, typs, aliases, modmap, tpset) : null);
    } else if (al_equal(s, "struct")) {
      return ((n === 1n) ? xaeModTypeExprP(head(args), typs, aliases, modmap, tpset) : null);
    } else if ((al_equal(s, "fn") || al_equal(s, "function"))) {
      return (
        al_truthy(((n === 2n) ? true : ((n === 3n) ? xaeFnEffShapeP(nth(2n, args)) : null)))
          ? (
            (xaeProperListLenLoop(head(args), 0n) >= 0n)
              ? (
                al_truthy(xaeModTypeExprListP(head(args), typs, aliases, modmap, tpset))
                  ? xaeModTypeExprP(head(tail(args)), typs, aliases, modmap, tpset)
                  : null
              )
              : null
          )
          : null
      );
    } else {
      const ar = xaeModLookupTypeArity(rawS, typs, aliases, modmap);
      return (
        (!(ar === null))
          ? (
            (ar > 0n)
              ? ((n === ar) ? xaeModTypeExprListP(args, typs, aliases, modmap, tpset) : null)
              : null
          )
          : null
      );
    }
  } else {
    return null;
  }
}

/**
 * Rewrites a function's -> return type and optional refinement predicate (binding result in scope). A compound head
 * (an inline spec, `(? spec)`) heads no type application, so `(T pred)` with one and a predicate-shaped `pred` (a call
 * form, never a quoted datum, or a `result` that no type parameter or 0-arity type hides) is a refinement whose head
 * keeps the parameters and `result` in scope too, as the compiler's `xa-mod-rw-ret-sig` reads it: qualified with an
 * empty scope, a parameter `lim` read by `-> ((i64 p (funcall lim p)) (< result 10))` became the module helper `m/lim`.
 * A record return keeps that scope for its field specs (`xae-mod-rw-type-lex`), and so does a container return, whose
 * element specs read `lim` in `-> (vec (i64 p (funcall lim p)))`; a container whose element types reach a spec
 * (`xae-t12-mod-ctr-spec-p`) is that type even when the spec reads `result`: as a predicate, `(i64 p (> p (len result)))`
 * had its binder `p` qualified like a module helper.
 */
export function xaeModRwRetSig(rawret: unknown, lex: unknown, env: unknown): unknown {
  const typs = xaeModAllTypesMap(env);
  const aliases = al_at(env, 5n);
  const modmap = al_at(env, 6n);
  const tpset = xaeModEnvTpset(env);
  if ((pairp(rawret) && (xaeProperListLenLoop(rawret, 0n) === 2n))) {
    const t0 = head(rawret);
    const p0 = head(tail(rawret));
    const resTp = al_bool(tpset.has("result"));
    const resTy = (() => {
      const ar = xaeModLookupTypeArity("result", typs, aliases, modmap);
      return (al_bool((!(ar === null))) && al_bool((ar === 0n)));
    })();
    const t0NonAtomic = (
      symbolp(t0)
        ? (
          (!(t0 === null))
            ? (() => {
              const ts = stringDowncase(al_str(t0));
              return (
                al_equal(ts, "values")
                  ? true
                  : (
                    al_equal(ts, "fn")
                      ? true
                      : (
                        al_equal(ts, "function")
                          ? true
                          : (
                            al_equal(ts, "struct")
                              ? true
                              : (
                                al_equal(ts, "dyn")
                                  ? true
                                  : (al_equal(ts, "?") ? true : (al_equal(ts, "tuple") ? true : xaeT15RecordHeadP(ts)))
                              )
                          )
                      )
                  )
              );
            })()
            : null
        )
        : null
    );
    const hasRes = ((!al_truthy(resTp)) ? xaeRetMentionsResultP(p0) : null);
    if ((pairp(t0) &&
      ((pairp(p0) && (!al_truthy(xaeT12QuoteTypeP(p0)))) ||
        (al_eq(p0, sym("result")) && (!al_truthy(resTp)) && (!al_truthy(resTy)))))) {
      return [
        xaeModRwTypeLex(t0, tpset, env, mapPut(lex, "result", true)),
        xaeModRwExpr(p0, mapPut(lex, "result", true), env)
      ];
    } else if (((!al_truthy(resTp)) &&
      (!al_truthy(resTy)) &&
      (!al_truthy(t0NonAtomic)) &&
      al_eq(p0, sym("result")))) {
      return [xaeModRwType(t0, tpset, env), xaeModRwExpr(p0, mapPut(lex, "result", true), env)];
    } else if ((!pairp(p0))) {
      return xaeModRwType(rawret, tpset, env);
    } else if ((symbolp(t0) && (!(t0 === null)))) {
      const ts = stringDowncase(al_str(t0));
      if ((al_equal(ts, "values") || al_equal(ts, "?") || al_truthy(xaeT15RecordHeadP(ts)))) {
        return xaeModRwTypeLex(rawret, tpset, env, mapPut(lex, "result", true));
      } else if ((al_equal(ts, "fn") ||
        al_equal(ts, "function") ||
        al_equal(ts, "struct") ||
        al_equal(ts, "dyn") ||
        al_equal(ts, "tuple"))) {
        return xaeModRwType(rawret, tpset, env);
      } else if ((al_equal(ts, "list") ||
        al_equal(ts, "vec") ||
        al_equal(ts, "pvec") ||
        al_equal(ts, "!vec") ||
        al_equal(ts, "map") ||
        al_equal(ts, "!map") ||
        al_equal(ts, "pair") ||
        al_equal(ts, "future"))) {
        if (((al_truthy(hasRes) || al_truthy(xaeRetPredHeadP(p0))) &&
          (!(al_truthy(xaeT12ModCtrSpecP(rawret, tpset, env)))))) {
          return [xaeModRwType(t0, tpset, env), xaeModRwExpr(p0, mapPut(lex, "result", true), env)];
        } else {
          return xaeModRwTypeLex(rawret, tpset, env, mapPut(lex, "result", true));
        }
      } else {
        const ar = xaeModLookupTypeArity(ts, typs, aliases, modmap);
        if (((!(ar === null)) && (ar > 0n))) {
          if (((ar === 1n) &&
            (!al_truthy(hasRes)) &&
            al_truthy(xaeModTypeExprP(p0, typs, aliases, modmap, tpset)))) {
            return xaeModRwType(rawret, tpset, env);
          } else if (al_truthy(hasRes)) {
            return [xaeModRwType(t0, tpset, env), xaeModRwExpr(p0, mapPut(lex, "result", true), env)];
          } else {
            return xaeModRwType(rawret, tpset, env);
          }
        } else if (al_truthy(xaeModTypeExprP(rawret, typs, aliases, modmap, tpset))) {
          return xaeModRwType(rawret, tpset, env);
        } else {
          return [xaeModRwType(t0, tpset, env), xaeModRwExpr(p0, mapPut(lex, "result", true), env)];
        }
      }
    } else {
      return [xaeModRwType(t0, tpset, env), xaeModRwExpr(p0, mapPut(lex, "result", true), env)];
    }
  } else {
    return xaeModRwTypeLex(rawret, tpset, env, mapPut(lex, "result", true));
  }
}

/** Rewrites leading requires/decreases/ensures contract clauses (binding result in ensures) followed by body forms. */
export function xaeModRwContractsBody(xs: unknown, lex: unknown, env: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const f = head(xs);
    if ((pairp(f) && symbolp(head(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if (al_equal(hn, "ensures")) {
        return xaeModRwContractsBody(tail(xs), lex, env, cons(cons(head(f), xaeModRwExprs(tail(f), mapPut(lex, "result", true), env)), acc));
      } else if ((al_equal(hn, "requires") || al_equal(hn, "decreases"))) {
        return xaeModRwContractsBody(tail(xs), lex, env, cons(cons(head(f), xaeModRwExprs(tail(f), lex, env)), acc));
      } else {
        return append(reverse(acc), xaeModRwExprs(xs, lex, env));
      }
    } else {
      return append(reverse(acc), xaeModRwExprs(xs, lex, env));
    }
  }
}

/** the same environment in macro-time mode: templates are qualified and flowing helpers are called through their copies */
export function xaeModEnvMt(env: unknown): unknown {
  return [
    al_at(env, 0n),
    al_at(env, 1n),
    al_at(env, 2n),
    al_at(env, 3n),
    al_at(env, 4n),
    al_at(env, 5n),
    al_at(env, 6n),
    true,
    al_at(env, 8n),
    al_at(env, 9n),
    al_at(env, 10n),
    xaeModEnvTpset(env),
    al_vec_get_or(env, 12n, new Map())
  ];
}

/** names of the module's function definitions that some flowing position names (they get a macro-time copy) */
export function xaeMflCopyset(forms: unknown, fv: unknown, acc: unknown): unknown {
  if ((!pairp(forms))) {
    return acc;
  } else {
    const f = head(forms);
    return xaeMflCopyset(tail(forms), fv, (() => {
      const dnm = (
        (pairp(f) &&
          symbolp(head(f)) &&
          pairp(tail(f)) &&
          pairp(tail(tail(f))) &&
          al_truthy((() => {
            const hn = stringDowncase(al_str(head(f)));
            return (
              al_equal(hn, "def") ||
              (al_equal(hn, "defun") || (al_equal(hn, "def-") || al_equal(hn, "defun-local")))
            );
          })()))
          ? xaeDefHdrName(head(tail(f)))
          : null
      );
      if (((!(dnm === null)) && fv.has(stringDowncase(al_str(dnm))))) {
        return mapPut(acc, stringDowncase(al_str(dnm)), true);
      } else {
        return acc;
      }
    })());
  }
}

/** Rewrites a def/defun/def-/defun-local definition, qualifying its name, params, return sig, contracts, and body. */
export function xaeModRwDefForm(f: unknown, env: unknown): unknown {
  const curmod = al_at(env, 0n);
  const hdr = head(tail(f));
  const hinfo = xaeParseFnHdr(hdr);
  const fnm = al_at(hinfo, 0n);
  const tpset = al_at(hinfo, 2n);
  const nfnm = ((curmod === null) ? fnm : stringToSymbol((curmod + "/" + stringDowncase(al_str(fnm)))));
  const nhdr = (pairp(hdr) ? cons(nfnm, tail(xaeModRwDefHdrCons(hdr, env))) : nfnm);
  const env1 = xaeModEnvWithTpset(env, tpset);
  const pr = xaeModRwParams(nth(2n, f), new Map(), env1);
  const nparams = head(pr);
  const lex0 = tail(pr);
  const after = tail(tail(tail(f)));
  const hasret = (pairp(after) && (symbolp(head(after)) && al_equal(stringDowncase(al_str(head(after))), "->")));
  const nret = (al_truthy(hasret) ? xaeModRwRetSig(head(tail(after)), lex0, env1) : null);
  const after1 = (al_truthy(hasret) ? tail(tail(after)) : after);
  const hascap = (
    pairp(after1)
      ? (
        pairp(tail(after1))
          ? al_or(
            xaeSymBangP(head(after1)),
            () => (pairp(head(after1)) ? xaeSymBangP(head(head(after1))) : null)
          )
          : null
      )
      : null
  );
  const rawcap = (al_truthy(hascap) ? head(after1) : null);
  const rem = (al_truthy(hascap) ? tail(after1) : after1);
  const nbody = xaeModRwContractsBody(rem, lex0, env1, null);
  const withcap = (al_truthy(hascap) ? cons(rawcap, nbody) : nbody);
  const nrest = (al_truthy(hasret) ? cons(sym("->"), cons(nret, withcap)) : withcap);
  return cons(head(f), cons(nhdr, cons(nparams, nrest)));
}

/**
 * Rewrites field type annotations inside a module struct or ADT variant declaration, keeping extra spec elements and an
 * improper tail verbatim so the expanded declaration is still rejected exactly as it would be at top level.
 */
export function xaeModRwStructFields(fields: unknown, tpset: unknown, env: unknown, acc: unknown): unknown {
  if ((fields === null)) {
    return reverse(acc);
  } else if ((!pairp(fields))) {
    return xaeRevOnto(acc, fields);
  } else {
    const sp = head(fields);
    if ((pairp(sp) && pairp(tail(sp)))) {
      return xaeModRwStructFields(tail(fields), tpset, env, cons(
        cons(
          head(sp),
          cons(xaeModRwTypeLex(head(tail(sp)), tpset, env, xaeT12FieldLex(sp)), xaeT12ModRwFieldTail(sp, env))
        ),
        acc
      ));
    } else {
      return xaeModRwStructFields(tail(fields), tpset, env, cons(sp, acc));
    }
  }
}

/** Prepends the reversed accumulator onto tail (restoring source order before an improper tail). */
export function xaeRevOnto(acc: unknown, tail_2: unknown): unknown {
  if (pairp(acc)) {
    return xaeRevOnto(tail(acc), cons(head(acc), tail_2));
  } else {
    return tail_2;
  }
}

/**
 * Auto-promotes bare-symbol field specs naming a 0-arity module/imported/outer type, in-scope value generic
 * type parameter, or nullary builtin value type to `(<low> <Type>)` before module qualification, preserving
 * improper tails verbatim so malformed field lists stay rejected.
 */
export function xaeModPromoteFields(fields: unknown, typs: unknown, tpset: unknown, acc: unknown): unknown {
  if ((fields === null)) {
    return reverse(acc);
  } else if ((!pairp(fields))) {
    return xaeRevOnto(acc, fields);
  } else {
    const sp = head(fields);
    const bare = (symbolp(sp) && (al_bool((!(sp === null))) && al_bool((!(al_eq(sp, true))))));
    if ((bare === null)) {
      return xaeModPromoteFields(tail(fields), typs, tpset, cons(sp, acc));
    } else {
      const fnm = stringDowncase(al_str(sp));
      const ar = (typs.get(fnm) ?? null);
      const prom = (numberp(ar) ? al_bool((ar === 0n)) : ((tpset.has(fnm) && (al_len(fnm) > 0n) && (!(al_at(fnm, 0n) === 33n))) ? true : xaePromotableBuiltinP(sp)));
      return xaeModPromoteFields(tail(fields), typs, tpset, cons((al_truthy(prom) ? [stringToSymbol(fnm), sp] : sp), acc));
    }
  }
}

/**
 * Rewrites ADT variant constructors and field types, auto-promoting bare 0-arity type fields before qualifying
 * variant names and field types, and keeping malformed variants and improper tails verbatim.
 */
export function xaeModRwDataVars(vars: unknown, curmod: unknown, typs: unknown, tpset: unknown, env: unknown, acc: unknown): unknown {
  if ((vars === null)) {
    return reverse(acc);
  } else if ((!pairp(vars))) {
    return xaeRevOnto(acc, vars);
  } else {
    const v = head(vars);
    if (symbolp(v)) {
      const vn = stringDowncase(al_str(v));
      const nv = ((curmod === null) ? v : stringToSymbol((curmod + "/" + vn)));
      return xaeModRwDataVars(tail(vars), curmod, typs, tpset, env, cons(nv, acc));
    } else if (pairp(v)) {
      const vn = stringDowncase(al_str(head(v)));
      const nv = ((curmod === null) ? head(v) : stringToSymbol((curmod + "/" + vn)));
      const fspecs = xaeModPromoteFields(tail(v), typs, tpset, null);
      const rfs = xaeModRwStructFields(fspecs, tpset, env, null);
      return xaeModRwDataVars(tail(vars), curmod, typs, tpset, env, cons(cons(nv, rfs), acc));
    } else {
      return xaeModRwDataVars(tail(vars), curmod, typs, tpset, env, cons(v, acc));
    }
  }
}

/** Qualifies a bare or generic struct/data header type name with the enclosing module prefix. */
export function xaeModRwTopHdr(hdr: unknown, curmod: unknown): unknown {
  if ((curmod === null)) {
    return hdr;
  } else if (symbolp(hdr)) {
    return stringToSymbol((curmod + "/" + stringDowncase(al_str(hdr))));
  } else {
    return cons(stringToSymbol((curmod + "/" + stringDowncase(al_str(head(hdr))))), tail(hdr));
  }
}

/** the macro-time copy of a flowing helper definition: same source, qualified templates, copy-calling, fresh name */
export function xaeModRwDefCopy(f: unknown, env: unknown): unknown {
  const curmod = al_at(env, 0n);
  const hdr = head(tail(f));
  const fnm = xaeDefHdrName(hdr);
  const lowfn = ((fnm === null) ? "" : stringDowncase(al_str(fnm)));
  if (((!(curmod === null)) &&
    (!(fnm === null)) &&
    (al_len(env) > 10n) &&
    (al_at(env, 10n)).has(lowfn))) {
    const mhsym = stringToSymbol(("__xa_mh_" + lowfn));
    const mhhdr = (pairp(hdr) ? cons(mhsym, tail(hdr)) : mhsym);
    const cf = xaeModRwDefForm(cons(head(f), cons(mhhdr, tail(tail(f)))), xaeModEnvMt(env));
    return cons(sym("defun-local"), tail(cf));
  } else {
    return null;
  }
}

/**
 * Qualifies a trait binder or a method of the named trait under the declaring module.
 * Rejects a source slash rather than letting a binder claim another module's name.
 */
// local
function xaeModQualifyTraitBinder(s: string, curmod: unknown, tdisp: unknown): string {
  const nm = stringDowncase(al_str(s));
  if ((stringFind(nm, "/", 0n) >= 0n)) {
    return xaeRaise(
      (
        (tdisp === null)
          ? ("Trait error: invalid trait name " + nm)
          : ("Trait error: invalid method name " + nm + " in trait " + tdisp)
      )
    );
  } else if ((curmod === null)) {
    return stringToSymbol(nm);
  } else {
    return stringToSymbol((curmod + "/" + nm));
  }
}

/**
 * Qualifies the `requires` / `ensures` / `decreases` clauses of a trait method signature (no body follows them,
 * so unlike a function's contracts every remaining clause is one).
 */
export function xaeModRwTraitCtrs(cs: unknown, lex: unknown, env: unknown, acc: unknown): unknown {
  if ((!pairp(cs))) {
    return reverse(acc);
  } else {
    const c = head(cs);
    if ((pairp(c) && symbolp(head(c)) && al_truthy(xaeProperListP(c)))) {
      const elex = (al_equal(stringDowncase(al_str(head(c))), "ensures") ? mapPut(lex, "result", true) : lex);
      return xaeModRwTraitCtrs(tail(cs), lex, env, cons(cons(head(c), xaeModRwExprs(tail(c), elex, env)), acc));
    } else {
      return xaeModRwTraitCtrs(tail(cs), lex, env, cons(c, acc));
    }
  }
}

/**
 * Qualifies the `-> R [!eff] [contracts ...]` tail of one trait method signature, leaving a malformed tail for
 * the trait validator to report. The return goes through `xae-mod-rw-ret-sig`, as an impl method's does (`tpset` rides
 * on the env): read as a plain type, a `-> (i64 (pos-p result))` return left `pos-p` bare while the impl's became
 * `m/pos-p`, and every impl was rejected for returning a different type.
 */
export function xaeModRwTraitMsig(rest: unknown, lex: unknown, tpset: unknown, env: unknown): unknown {
  if ((!(pairp(rest) &&
    symbolp(head(rest)) &&
    (!(head(rest) === null)) &&
    al_equal(stringDowncase(al_str(head(rest))), "->") &&
    pairp(tail(rest))))) {
    return rest;
  } else {
    const nret = xaeModRwRetSig(head(tail(rest)), lex, xaeModEnvWithTpset(env, tpset));
    const tail_2 = tail(tail(rest));
    const has = (pairp(tail_2) ? xaeTraitCapFormP(head(tail_2)) : null);
    const ctrs = xaeModRwTraitCtrs((al_truthy(has) ? tail(tail_2) : tail_2), lex, env, null);
    const wcap = (al_truthy(has) ? cons(head(tail_2), ctrs) : ctrs);
    return cons(head(rest), cons(nret, wcap));
  }
}

/**
 * Qualifies one `(m ((x a) ...) -> R ...)` trait method declaration: its name becomes a member of the enclosing
 * module and every type and contract expression is resolved in the module's scope. A default `(def m ...)` method
 * is qualified like an impl method, with the trait's type parameter kept unqualified.
 */
export function xaeModRwTraitMethod(m: unknown, curmod: unknown, tpset: unknown, env: unknown, tdisp: string): unknown {
  if (al_truthy(xaeT15AssocFormP(m))) {
    return xaeT15ModRwAssocDecl(m, curmod, env, tdisp);
  } else if ((pairp(m) && al_truthy(xaeImplDefHeadP(head(m))))) {
    return xaeModRwImplMethod(m, curmod, xaeModEnvWithTpset(env, tpset), tdisp);
  } else if ((!(pairp(m) &&
    symbolp(head(m)) &&
    (!(head(m) === null)) &&
    al_truthy(xaeProperListP(m)) &&
    pairp(tail(m))))) {
    return m;
  } else {
    const nm = xaeModQualifyTraitBinder(head(m), curmod, tdisp);
    const env1 = xaeModEnvWithTpset(env, tpset);
    const pr = xaeModRwParams(head(tail(m)), new Map(), env1);
    const nsig = xaeModRwTraitMsig(tail(tail(m)), tail(pr), tpset, env1);
    return cons(nm, cons(head(pr), nsig));
  }
}

/** Resolves the trait names of a `:super` spec (one `(Eq a)` entry or a list of them) in the module's scope. */
export function xaeModRwSuperSpec(spec: unknown, env: unknown): unknown {
  if ((pairp(spec) && symbolp(head(spec)) && (!(head(spec) === null)))) {
    return cons(xaeModRwSym(head(spec), new Map(), null, env), tail(spec));
  } else if ((pairp(spec) && al_truthy(xaeProperListP(spec)))) {
    return xaeModRwSuperList(spec, env, null);
  } else {
    return spec;
  }
}

/** Resolves each entry of a supertrait list. */
export function xaeModRwSuperList(es: unknown, env: unknown, acc: unknown): unknown {
  if ((!pairp(es))) {
    return reverse(acc);
  } else {
    return xaeModRwSuperList(tail(es), env, cons(
      (
        (pairp(head(es)) && symbolp(head(head(es))) && (!(head(head(es)) === null)))
          ? cons(xaeModRwSym(head(head(es)), new Map(), null, env), tail(head(es)))
          : head(es)
      ),
      acc
    ));
  }
}

/** Qualifies every method declaration of one trait. */
export function xaeModRwTraitMethods(ms: unknown, curmod: unknown, tpset: unknown, env: unknown, tdisp: string, acc: unknown): unknown {
  if ((!pairp(ms))) {
    return reverse(acc);
  } else {
    return xaeModRwTraitMethods(tail(ms), curmod, tpset, env, tdisp, cons(xaeModRwTraitMethod(head(ms), curmod, tpset, env, tdisp), acc));
  }
}

/**
 * Qualifies a `(trait (Name a) ...)` declaration written inside `(module m ...)`: the trait becomes `m/Name`
 * and each method `m/<method>`, the names an importer of `m` reaches them by, so a trait is exported, kept
 * private and aliased exactly as a struct or a function of the same module is.
 */
export function xaeModRwTraitForm(f: unknown, env: unknown): unknown {
  const curmod = al_at(env, 0n);
  const hdr = (pairp(tail(f)) ? head(tail(f)) : null);
  if ((!(al_truthy(xaeProperListP(f)) &&
    pairp(hdr) &&
    al_truthy(xaeProperListP(hdr)) &&
    symbolp(head(hdr)) &&
    (!(head(hdr) === null))))) {
    return xaeRaise("Trait error: expected (trait (Name a) (method ((x a) ...) -> T) ...)");
  } else {
    const tdisp = stringDowncase(al_str(head(hdr)));
    const nname = xaeModQualifyTraitBinder(head(hdr), curmod, null);
    const tpset = xaeModTpSet(tail(hdr), new Map());
    const body = tail(tail(f));
    const sup = (pairp(body) ? (al_truthy(xaeSuperKwP(head(body))) ? pairp(tail(body)) : null) : null);
    const nsup = (al_truthy(sup) ? [head(body), xaeModRwSuperSpec(head(tail(body)), env)] : null);
    const nms = xaeModRwTraitMethods((al_truthy(sup) ? tail(tail(body)) : body), curmod, tpset, env, tdisp, null);
    return cons(head(f), cons(cons(nname, tail(hdr)), append(nsup, nms)));
  }
}

/**
 * Collects the type-parameter names of a `(Name a)` trait header, so the trait's own type parameter stays
 * unqualified in every method signature.
 */
export function xaeModTpSet(ps: unknown, acc: XaeStrSet): XaeStrSet {
  if ((!pairp(ps))) {
    return acc;
  } else {
    return xaeModTpSet(tail(ps), (
      (symbolp(head(ps)) && (!(head(ps) === null)))
        ? mapPut(acc, stringDowncase(al_str(head(ps))), true)
        : acc
    ));
  }
}

/**
 * Qualifies one `(def method ((x T) ...) -> R body)` of an impl block: the method name is qualified by the
 * module writing the impl, and its signature, contracts and body are resolved in that module's scope.
 */
export function xaeModRwImplMethod(d: unknown, curmod: unknown, env: unknown, tdisp: string): unknown {
  if (al_truthy(xaeT15AssocFormP(d))) {
    return xaeT15ModRwAssocBind(d, env);
  } else if ((!(pairp(d) &&
    symbolp(head(d)) &&
    al_truthy(xaeProperListP(d)) &&
    al_truthy(xaeImplDefHeadP(head(d))) &&
    pairp(tail(d)) &&
    symbolp(head(tail(d))) &&
    (!(head(tail(d)) === null)) &&
    pairp(tail(tail(d)))))) {
    return d;
  } else {
    const nm = xaeModQualifyTraitBinder(head(tail(d)), curmod, tdisp);
    const pr = xaeModRwParams(nth(2n, d), new Map(), env);
    const lex = tail(pr);
    const after = tail(tail(tail(d)));
    const hasret = (
      pairp(after) &&
      (
        symbolp(head(after)) &&
        (al_bool((!(head(after) === null))) && al_equal(stringDowncase(al_str(head(after))), "->"))
      )
    );
    const nret = (al_truthy(hasret) ? xaeModRwRetSig(head(tail(after)), lex, env) : null);
    const after1 = (al_truthy(hasret) ? tail(tail(after)) : after);
    const hascap = (pairp(after1) ? (pairp(tail(after1)) ? xaeTraitCapFormP(head(after1)) : null) : null);
    const rawcap = (al_truthy(hascap) ? head(after1) : null);
    const rem = (al_truthy(hascap) ? tail(after1) : after1);
    const nbody = xaeModRwContractsBody(rem, lex, env, null);
    const withcap = (al_truthy(hascap) ? cons(rawcap, nbody) : nbody);
    const nrest = (al_truthy(hasret) ? cons(sym("->"), cons(nret, withcap)) : withcap);
    return cons(head(d), cons(nm, cons(head(pr), nrest)));
  }
}

/** Qualifies every method of one impl block. */
export function xaeModRwImplMethods(ds: unknown, curmod: unknown, env: unknown, tdisp: string, acc: unknown): unknown {
  if ((!pairp(ds))) {
    return reverse(acc);
  } else {
    return xaeModRwImplMethods(tail(ds), curmod, env, tdisp, cons(xaeModRwImplMethod(head(ds), curmod, env, tdisp), acc));
  }
}

/**
 * Qualifies an `(impl (Trait Type) ...)` declaration: the trait name resolves through the module's own
 * declarations and imports to the one canonical identity `m/Trait` (rejecting a trait module `m` keeps
 * private), and the target type through the same type scope every signature uses, so one `(trait, type)` pair
 * names one impl across the whole program wherever either side was declared.
 */
export function xaeModRwImplForm(f: unknown, env: unknown): unknown {
  if (al_truthy(xaeImplParFormP(tail(f)))) {
    return xaeModRwImplParForm(f, env);
  } else {
    return xaeModRwImplPlainForm(f, env);
  }
}

/** Type-parameter names of a parameterized impl's `(a (b Ord) ...)` list. */
export function xaeModCsTpSet(cs: unknown, acc: XaeStrSet): XaeStrSet {
  if ((!pairp(cs))) {
    return acc;
  } else if ((symbolp(head(cs)) &&
    (!(head(cs) === null)) &&
    al_equal(stringDowncase(al_str(head(cs))), ":where"))) {
    return acc;
  } else {
    return xaeModCsTpSet(tail(cs), ((symbolp(head(cs)) && (!(head(cs) === null))) ? mapPut(acc, stringDowncase(al_str(head(cs))), true) : ((pairp(head(cs)) && symbolp(head(head(cs))) && (!(head(head(cs)) === null))) ? mapPut(acc, stringDowncase(al_str(head(head(cs)))), true) : acc)));
  }
}

/**
 * Qualifies a parameterized `(impl ((a Ord) ...) (Trait (Ctor a ...)) defs ...)`: constraint and trait names resolve
 * in the module's scope, the target and method signatures keep the impl's type parameters unqualified.
 */
export function xaeModRwImplParForm(f: unknown, env: unknown): unknown {
  const curmod = al_at(env, 0n);
  const cs = head(tail(f));
  const h = nth(2n, f);
  const tdisp = stringDowncase(al_str(head(h)));
  const tpset = xaeModCsTpSet(cs, new Map());
  const env1 = xaeModEnvWithTpset(env, tpset);
  const ncs = xaeModRwHdrTcons(cs, env, null);
  const ntr = xaeModRwSym(head(h), new Map(), null, env);
  const ntys = xaeModRwTypeList(tail(h), tpset, env1, null);
  const nds = xaeModRwImplMethods(tail(tail(tail(f))), curmod, env1, tdisp, null);
  return cons(head(f), cons(ncs, cons(cons(ntr, ntys), nds)));
}

/** Qualifies a plain `(impl (Trait Type ...) defs ...)` (see xae-mod-rw-impl-form). */
export function xaeModRwImplPlainForm(f: unknown, env: unknown): unknown {
  const curmod = al_at(env, 0n);
  const hdr = (pairp(tail(f)) ? head(tail(f)) : null);
  if ((!(al_truthy(xaeProperListP(f)) &&
    pairp(hdr) &&
    (xaeProperListLenLoop(hdr, 0n) >= 2n) &&
    symbolp(head(hdr)) &&
    (!(head(hdr) === null))))) {
    return xaeRaise("Impl error: expected (impl (Trait Type) (def method ((x Type) ...) -> R body ...) ...)");
  } else {
    const tdisp = stringDowncase(al_str(head(hdr)));
    const ntr = xaeModRwSym(head(hdr), new Map(), null, env);
    const ntys = xaeModRwTypeList(tail(hdr), new Map(), env, null);
    const nds = xaeModRwImplMethods(tail(tail(f)), curmod, env, tdisp, null);
    return cons(head(f), cons(cons(ntr, ntys), nds));
  }
}

/**
 * Resolves the trait names of one `(a Ord ...)` constrained type parameter of a def header in the module's
 * scope, so a generic constrained by a module trait names the one canonical trait `m/Ord`.
 */
export function xaeModRwHdrTnames(ts: unknown, env: unknown, acc: unknown): unknown {
  if ((ts === null)) {
    return reverse(acc);
  } else if ((!pairp(ts))) {
    return xaeRevOnto(acc, ts);
  } else {
    return xaeModRwHdrTnames(tail(ts), env, cons(
      (
        (symbolp(head(ts)) && (!(head(ts) === null)))
          ? xaeModRwSym(head(ts), new Map(), null, env)
          : head(ts)
      ),
      acc
    ));
  }
}

/** Resolves the trait constraints of one header type parameter, leaving a plain or malformed one untouched. */
export function xaeModRwHdrTcon(p: unknown, env: unknown): unknown {
  if ((pairp(p) &&
    al_truthy(xaeProperListP(p)) &&
    symbolp(head(p)) &&
    (!(head(p) === null)) &&
    pairp(tail(p)))) {
    return cons(head(p), xaeModRwHdrTnames(tail(p), env, null));
  } else {
    return p;
  }
}

/** Resolves every trait constraint of a `(f (a Ord) !e)` generic header; a plain `f` header has none. */
export function xaeModRwHdrTcons(ps: unknown, env: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else if ((!pairp(ps))) {
    return xaeRevOnto(acc, ps);
  } else if ((symbolp(head(ps)) &&
    (!(head(ps) === null)) &&
    al_equal(stringDowncase(al_str(head(ps))), ":where"))) {
    return append(reverse(acc), cons(head(ps), xaeT15ModRwWhereList(tail(ps), env, null)));
  } else {
    return xaeModRwHdrTcons(tail(ps), env, cons(xaeModRwHdrTcon(head(ps), env), acc));
  }
}

/** Resolves the trait constraints of a definition header before it is qualified. */
export function xaeModRwDefHdrCons(hdr: unknown, env: unknown): unknown {
  if ((pairp(hdr) && al_truthy(xaeProperListP(hdr)) && symbolp(head(hdr)) && (!(head(hdr) === null)))) {
    return cons(head(hdr), xaeModRwHdrTcons(tail(hdr), env, null));
  } else {
    return hdr;
  }
}

/**
 * Flattens modules and imports into top-level qualified forms, returning `(rewritten-forms . top-unqual)` so trait
 * checks can reject unqualified top-level imports colliding with trait methods (including macro-generated traits).
 */
export function xaeModRwTopListU(outerTypes: unknown, forms: unknown, env: unknown, stk: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    if ((stk === null)) {
      return cons(reverse(acc), al_at(env, 4n));
    } else {
      const top = head(stk);
      return xaeModRwTopListU(outerTypes, tail(top), head(top), tail(stk), acc);
    }
  } else {
    const f = head(forms);
    const curmod = al_at(env, 0n);
    if ((pairp(f) && symbolp(head(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if (al_equal(hn, "module")) {
        const mname = stringDowncase(al_str(head(tail(f))));
        const mrec = ((al_at(env, 6n)).get(mname) ?? null);
        const mfl = xaeMflModule(tail(tail(f)));
        const menv = [
          mname,
          al_at(mrec, 1n),
          al_at(mrec, 2n),
          al_at(mrec, 3n),
          new Map(),
          new Map(),
          al_at(env, 6n),
          null,
          tail(mfl),
          head(mfl),
          ((al_len(head(mfl)) === 0n) ? new Map() : xaeMflCopyset(tail(tail(f)), head(mfl), new Map())),
          new Map(),
          outerTypes
        ];
        return xaeModRwTopListU(outerTypes, tail(tail(f)), menv, cons(cons(env, tail(forms)), stk), acc);
      } else if (al_equal(hn, "import")) {
        const res = xaeModProcessImport(f, curmod, al_at(env, 1n), al_at(env, 4n), al_at(env, 5n), al_at(env, 6n));
        const nenv = [
          curmod,
          al_at(env, 1n),
          al_at(env, 2n),
          al_at(env, 3n),
          head(res),
          tail(res),
          al_at(env, 6n),
          null,
          al_at(env, 8n),
          al_at(env, 9n),
          al_at(env, 10n),
          al_vec_get_or(env, 11n, new Map()),
          al_vec_get_or(env, 12n, new Map())
        ];
        return xaeModRwTopListU(outerTypes, tail(forms), nenv, stk, acc);
      } else if (al_equal(hn, "export")) {
        if ((curmod === null)) {
          return xaeModRwTopListU(outerTypes, tail(forms), env, stk, cons(f, acc));
        } else {
          return xaeModRwTopListU(outerTypes, tail(forms), env, stk, acc);
        }
      } else if ((al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "defun-local"))) {
        const cp = xaeModRwDefCopy(f, env);
        return xaeModRwTopListU(outerTypes, tail(forms), env, stk, (
          (cp === null)
            ? cons(xaeModRwDefForm(f, env), acc)
            : cons(cp, cons(xaeModRwDefForm(f, env), acc))
        ));
      } else if (al_equal(hn, "defmacro")) {
        if (((!al_truthy(xaeProperListP(f))) ||
          (xaeProperListLenLoop(f, 0n) < 4n) ||
          (!symbolp(head(tail(f)))))) {
          return xaeRaise("Malformed defmacro");
        } else {
          const fnm = head(tail(f));
          const nfnm = ((curmod === null) ? fnm : stringToSymbol((curmod + "/" + stringDowncase(al_str(fnm)))));
          const ps = nth(2n, f);
          const mlex = xaeMacBindPs(ps, new Map());
          const menv2 = (
            ((curmod === null) && (al_len(al_at(env, 4n)) === 0n) && (al_len(al_at(env, 5n)) === 0n))
              ? env
              : xaeModEnvMt(env)
          );
          const nbody = xaeModRwExprs(tail(tail(tail(f))), mlex, menv2);
          return xaeModRwTopListU(outerTypes, tail(forms), env, stk, cons(cons(sym("defmacro"), cons(nfnm, cons(ps, nbody))), acc));
        }
      } else if ((al_equal(hn, "struct") || al_equal(hn, "defstruct"))) {
        const hinfo = xaeParseTypeHdr(head(tail(f)), "Struct error");
        const _pchk = (al_truthy(xaeProperListP(f)) ? true : xaeRaise("Struct error: malformed struct form"));
        const tpset = xaeTparamSet(al_at(hinfo, 2n), new Map());
        const typs = mapMerge(outerTypes, xaeModAllTypesMap(env));
        const fields0 = xaeModRawStructFields(tail(tail(f)), tpset, typs);
        const fields = xaeModPromoteFields(fields0, typs, tpset, null);
        const qname = ((curmod === null) ? al_at(hinfo, 0n) : (curmod + "/" + al_at(hinfo, 0n)));
        const _fchk = xaeValidateFields(fields, "Struct error", qname, new Map());
        const nhdr = xaeModRwTopHdr(head(tail(f)), curmod);
        const nfs = xaeModRwStructFields(fields, tpset, env, null);
        return xaeModRwTopListU(outerTypes, tail(forms), env, stk, cons(cons(head(f), cons(nhdr, nfs)), acc));
      } else if (al_equal(hn, "data")) {
        const hinfo = xaeParseTypeHdr(head(tail(f)), "Data error");
        const tpset = xaeTparamSet(al_at(hinfo, 2n), new Map());
        const typs = mapMerge(outerTypes, xaeModAllTypesMap(env));
        const nhdr = xaeModRwTopHdr(head(tail(f)), curmod);
        const nvs = xaeModRwDataVars(tail(tail(f)), curmod, typs, tpset, env, null);
        return xaeModRwTopListU(outerTypes, tail(forms), env, stk, cons(cons(sym("data"), cons(nhdr, nvs)), acc));
      } else if (al_equal(hn, "type")) {
        if ((!(xaeProperListLenLoop(f, 0n) === 3n))) {
          return xaeRaise("Type error: malformed type alias (expected (type Name Target) or (type (Name T ...) Target))");
        } else {
          const hinfo = xaeParseTypeAliasHdr(head(tail(f)));
          const tpset = xaeTparamSet(al_at(hinfo, 2n), new Map());
          const nhdr = xaeModRwTopHdr(head(tail(f)), curmod);
          const nrhs = xaeModRwType(nth(2n, f), tpset, env);
          return xaeModRwTopListU(outerTypes, tail(forms), env, stk, cons([sym("type"), nhdr, nrhs], acc));
        }
      } else if (al_equal(hn, "defvar")) {
        return xaeRaise("Pure error: Alien is strictly pure; defvar is not supported");
      } else if (al_equal(hn, "trait")) {
        const rw = xaeModRwTraitForm(f, env);
        const outf = ((curmod === null) ? rw : [sym("__xa_mod_top"), curmod, rw]);
        return xaeModRwTopListU(outerTypes, tail(forms), env, stk, cons(outf, acc));
      } else if (al_equal(hn, "impl")) {
        const rw = xaeModRwImplForm(f, env);
        const outf = ((curmod === null) ? rw : [sym("__xa_mod_top"), curmod, rw]);
        return xaeModRwTopListU(outerTypes, tail(forms), env, stk, cons(outf, acc));
      } else {
        const rw = xaeModRwExpr(f, new Map(), env);
        const outf = ((curmod === null) ? rw : [sym("__xa_mod_top"), curmod, rw]);
        return xaeModRwTopListU(outerTypes, tail(forms), env, stk, cons(outf, acc));
      }
    } else {
      const rw = xaeModRwExpr(f, new Map(), env);
      const outf = ((curmod === null) ? rw : [sym("__xa_mod_top"), curmod, rw]);
      return xaeModRwTopListU(outerTypes, tail(forms), env, stk, cons(outf, acc));
    }
  }
}

/** Increments an authorization count for one legitimate module-flattened qualified declaration. */
export function xaeModAcInc(k: string, acc: XaeStrIntMap): XaeStrIntMap {
  return mapPut(acc, k, al_wrap((al_map_get_or(acc, k, 0n) + 1n)));
}

/** Consumes one authorization count for a qualified declaration, returning `(ok . updated-counts)`. */
export function xaeModAcConsume(k: string, acc: XaeStrIntMap): unknown {
  const n = al_map_get_or(acc, k, 0n);
  if ((n > 0n)) {
    return cons(true, mapPut(acc, k, al_wrap((n - 1n))));
  } else {
    return cons(null, acc);
  }
}

/**
 * Tallies legitimate module-qualified defs, macros, structs, ADTs, type aliases, traits (`trt:<name>`) and impls
 * (`imp:<module>`, one per impl block a module writes, which flattening wraps in `__xa_mod_top`) emitted by module
 * flattening so post-macro enforcement blocks forged `/` declarations.
 */
export function xaeModBuildAuthcounts(forms: readonly unknown[], acc: XaeStrIntMap): XaeStrIntMap {
  if ((forms === null)) {
    return acc;
  } else {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)) && pairp(tail(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if ((al_equal(hn, "trait") || al_equal(hn, "impl") || al_equal(hn, "__xa_mod_top"))) {
        return xaeModBuildAuthcounts(tail(forms), xaeModAcDecl(xaeUnwrapModTop(f), acc));
      } else if (((al_equal(hn, "def") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun-local")) &&
        (!al_truthy(xaeMhCopyFormP(f))) &&
        (!(xaeDefHdrName(head(tail(f))) === null)))) {
        const low = stringDowncase(al_str(xaeDefHdrName(head(tail(f)))));
        return xaeModBuildAuthcounts(tail(forms), ((stringFind(low, "/", 0n) >= 0n) ? xaeModAcInc(("fn:" + low), acc) : acc));
      } else if ((al_equal(hn, "defmacro") && symbolp(head(tail(f))) && (!(head(tail(f)) === null)))) {
        const low = stringDowncase(al_str(head(tail(f))));
        return xaeModBuildAuthcounts(tail(forms), ((stringFind(low, "/", 0n) >= 0n) ? xaeModAcInc(("mac:" + low), acc) : acc));
      } else if (((al_equal(hn, "struct") ||
          al_equal(hn, "defstruct") ||
          al_equal(hn, "data") ||
          al_equal(hn, "type")) &&
        (!(xaeDefHdrName(head(tail(f))) === null)))) {
        const low = stringDowncase(al_str(xaeDefHdrName(head(tail(f)))));
        return xaeModBuildAuthcounts(tail(forms), ((stringFind(low, "/", 0n) >= 0n) ? xaeModAcInc(("typ:" + low), acc) : acc));
      } else {
        return xaeModBuildAuthcounts(tail(forms), acc);
      }
    } else {
      return xaeModBuildAuthcounts(tail(forms), acc);
    }
  }
}

/**
 * Rejects definitions emitted inside `__xa_mod_top` whose names contain `/` (forged cross-module definitions): the
 * definition or type name, the variant and field names a declaration derives definitions from
 * (`xae-mod-chk-mtop-members`) and an `extern-c` binding. Module flattening wraps a module's own trait and impl
 * declarations, so those are authorized by `xae-mod-decl-auth` instead.
 */
export function xaeModChkMtopInnerDef(inner: unknown): boolean {
  if ((pairp(inner) && symbolp(head(inner)) && pairp(tail(inner)))) {
    const hn = stringDowncase(al_str(head(inner)));
    if ((al_equal(hn, "def") ||
      al_equal(hn, "defun") ||
      al_equal(hn, "def-") ||
      al_equal(hn, "defun-local") ||
      al_equal(hn, "defmacro") ||
      al_equal(hn, "struct") ||
      al_equal(hn, "defstruct") ||
      al_equal(hn, "data") ||
      al_equal(hn, "type"))) {
      const nm0 = xaeDefHdrName(head(tail(inner)));
      if (((!(nm0 === null)) && (stringFind(stringDowncase(al_str(nm0)), "/", 0n) >= 0n))) {
        return xaeRaise(("Module error: identifier cannot contain '/': " + al_str(nm0)));
      } else {
        return xaeModChkMtopMembers(hn, inner);
      }
    } else if (al_equal(hn, "extern-c")) {
      return xaeModChkNamesOwn(xaeModDeclNames(hn, inner), null);
    } else {
      return true;
    }
  } else {
    return true;
  }
}

/**
 * The `xae-mod-chk-decl-members` check of a macro-generated declaration `f` (head `hn`, unqualified type) over the
 * member names that are names under every struct reading (`xae-mod-gen-sure-fields`; xa-mod-chk-mtop-members).
 */
export function xaeModChkMtopMembers(hn: string, f: unknown): boolean {
  if (al_equal(hn, "data")) {
    return xaeModChkVariantMembers(tail(tail(f)), "");
  } else if ((al_equal(hn, "struct") || al_equal(hn, "defstruct"))) {
    return xaeModChkNoSlashNames(xaeModGenSureFields(tail(tail(f))));
  } else {
    return true;
  }
}

/**
 * The lowercase names declaration `f` (head `hn`) binds globally, in order (xa-mod-decl-names): a trait's name (`""`
 * when its header is malformed) and then its members, an impl's methods, or an `extern-c` binding.
 */
export function xaeModDeclNames(hn: string, f: unknown): readonly string[] {
  const a1 = (pairp(tail(f)) ? head(tail(f)) : null);
  if (al_equal(hn, "trait")) {
    return cons(
      (
        (pairp(a1) && symbolp(head(a1)) && (!(head(a1) === null)))
          ? stringDowncase(al_str(head(a1)))
          : ""
      ),
      reverse(xaeModTraitMembers((pairp(tail(f)) ? tail(tail(f)) : null), null))
    );
  } else if (al_equal(hn, "impl")) {
    return reverse(xaeModImplMembers(tail(f), null));
  } else if ((symbolp(a1) && (!(a1 === null)))) {
    return [stringDowncase(al_str(a1))];
  } else {
    return null;
  }
}

/**
 * The lowercase member names trait body `ms` binds, onto `acc` (reversed): each required method `(m ...)`, default
 * method (`xae-impl-def-head-p`, as module flattening reads it) and associated type `(:type Name ...)`; the `:super`
 * clause names other traits and is skipped (xa-mod-trait-members).
 */
export function xaeModTraitMembers(ms: unknown, acc: readonly string[]): readonly string[] {
  if ((!pairp(ms))) {
    return acc;
  } else if ((al_truthy(xaeSuperKwP(head(ms))) && pairp(tail(ms)))) {
    return xaeModTraitMembers(tail(tail(ms)), acc);
  } else {
    const m = head(ms);
    const s = ((!pairp(m)) ? null : ((al_truthy(xaeT15AssocFormP(m)) || al_truthy(xaeImplDefHeadP(head(m)))) ? (pairp(tail(m)) ? head(tail(m)) : null) : head(m)));
    return xaeModTraitMembers(tail(ms), ((symbolp(s) && (!(s === null))) ? cons(stringDowncase(al_str(s)), acc) : acc));
  }
}

/**
 * The lowercase names of the method definitions among impl entries `xs`, onto `acc` (reversed); the first one's module
 * owns the impl (xa-mod-impl-members).
 */
export function xaeModImplMembers(xs: unknown, acc: readonly string[]): readonly string[] {
  if ((!pairp(xs))) {
    return acc;
  } else {
    const x = head(xs);
    return xaeModImplMembers(tail(xs), (
      (pairp(x) &&
        al_truthy(xaeImplDefHeadP(head(x))) &&
        pairp(tail(x)) &&
        symbolp(head(tail(x))) &&
        (!(head(tail(x)) === null)))
        ? cons(stringDowncase(al_str(head(tail(x)))), acc)
        : acc
    ));
  }
}

/**
 * Rejects the first of `names` (lowercase binder names) that is no member of module `own`: a name carrying `/` must be
 * `own/<member>`, so nil `own` admits `/`-free names only (xa-mod-chk-names-own).
 */
export function xaeModChkNamesOwn(names: unknown, own: unknown): boolean {
  if ((!pairp(names))) {
    return true;
  } else if (((stringFind(head(names), "/", 0n) >= 0n) &&
    ((own === null) || (!(al_equal(xaeNameMod(head(names)), own)))))) {
    return xaeRaise(("Module error: identifier cannot contain '/': " + head(names)));
  } else {
    return xaeModChkNamesOwn(tail(names), own);
  }
}

/** Counts one module-flattened trait (`trt:<name>`) or impl (`imp:<module>`) form `f` into `acc`. */
export function xaeModAcDecl(f: unknown, acc: XaeStrIntMap): XaeStrIntMap {
  const hn = xaeModGenHead(f);
  const names = ((al_equal(hn, "trait") || al_equal(hn, "impl")) ? xaeModDeclNames(hn, f) : null);
  const own = (pairp(names) ? xaeNameMod(head(names)) : null);
  if ((own === null)) {
    return acc;
  } else if (al_equal(hn, "trait")) {
    return xaeModAcInc(("trt:" + head(names)), acc);
  } else {
    return xaeModAcInc(("imp:" + own), acc);
  }
}

/**
 * Authorizes trait, impl or `extern-c` form `f` (head `hn`) that module `wown` wraps (nil at top level), returning
 * `(ok . counts)`: its names must be members of its owner (the trait's module, or the module of the impl's first
 * method), and a module-owned one must sit in that module's own wrapper and consume the count flattening gave it; an
 * `extern-c` binding is never module-qualified (xa-mod-enforce-loop).
 */
export function xaeModDeclAuth(hn: string, f: unknown, wown: unknown, hasauth: boolean, ac: XaeStrIntMap): unknown {
  const names = xaeModDeclNames(hn, f);
  const own = (((!pairp(names)) || al_equal(hn, "extern-c")) ? null : xaeNameMod(head(names)));
  const _m = xaeModChkNamesOwn(names, own);
  const cr = ((own === null) ? cons(true, ac) : ((!(al_equal(own, wown))) ? cons(null, ac) : ((!al_truthy(hasauth)) ? cons(true, ac) : xaeModAcConsume((al_equal(hn, "trait") ? ("trt:" + head(names)) : ("imp:" + own)), ac))));
  if (al_truthy(head(cr))) {
    return cr;
  } else {
    return xaeRaise(("Module error: identifier cannot contain '/': " + head(names)));
  }
}

/** Records all non-exported module definitions as qualified private keys mapped to their owning module. */
export function xaeModAddPrivsFor(mname: string, ks: XaeStrList, expmap: XaeStrSet, acc: XaeStrMap): XaeStrMap {
  if ((ks === null)) {
    return acc;
  } else {
    const d = head(ks);
    if (expmap.has(d)) {
      return xaeModAddPrivsFor(mname, tail(ks), expmap, acc);
    } else {
      return xaeModAddPrivsFor(mname, tail(ks), expmap, mapPut(acc, (mname + "/" + d), mname));
    }
  }
}

/** Builds the global map of private qualified module symbols used to enforce encapsulation after macro expansion. */
export function xaeModBuildPrivmapLoop(mns: XaeStrList, modmap: ReadonlyMap<string, readonly unknown[]>, acc: XaeStrMap): XaeStrMap {
  if ((mns === null)) {
    return acc;
  } else {
    const mn = head(mns);
    const mrec = (modmap.get(mn) ?? null);
    const expmap = al_at(mrec, 0n);
    const defmap = al_at(mrec, 1n);
    return xaeModBuildPrivmapLoop(tail(mns), modmap, xaeModAddPrivsFor(mn, mapKeys(defmap), expmap, acc));
  }
}

/**
 * Iteratively scans an AST tree and raises a Module error if any private symbol is referenced outside its owning module.
 * Impl helpers and specializations are checked as the names they are as private as (`xae-mod-priv-hit`).
 */
export function xaeModChkPrivStk(stk: readonly unknown[], privmap: XaeStrMap, ownmod: unknown): boolean {
  if (((al_len(privmap) === 0n) || (stk === null))) {
    return true;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (symbolp(x)) {
      const hit = xaeModPrivHit(stringDowncase(al_str(x)), privmap);
      if (((!(hit === null)) && ((ownmod === null) || (!(al_equal(tail(hit), ownmod)))))) {
        const low = head(hit);
        const sl = xaeModLastSlash(low, 0n, -1n);
        const mem = ((sl < 0n) ? low : al_sub(low, al_wrap((sl + 1n)), al_len(low)));
        return xaeRaise(("Module error: symbol " + mem + " is not exported by module " + tail(hit)));
      } else {
        return xaeModChkPrivStk(rem, privmap, ownmod);
      }
    } else if (pairp(x)) {
      return xaeModChkPrivStk(cons(head(x), cons(tail(x), rem)), privmap, ownmod);
    } else if (vecp(x)) {
      return xaeModChkPrivStk(xaePushVecWork(x, al_wrap((al_len(x) - 1n)), rem), privmap, ownmod);
    } else {
      return xaeModChkPrivStk(rem, privmap, ownmod);
    }
  }
}

/**
 * Generated-name collision guard (twin of the compiler's xa-mod-chk-gen-collisions). Macro output in a `__xa_mod_top`
 * wrapper defines global names, so a same-named definition with a different form from another scope (a module, or
 * top-level code) would silently rebind the first scope's calls; such a pair is rejected. Tracked: every `/`-free
 * `def`/`def-`/`defun`/`defun-local` name and every helper a `/`-free `struct`/`defstruct`/`data` declaration
 * generates. One scope may repeat a name (last wins) until a second scope binds it; from then on every definition of
 * it, from any scope, must be equivalent. Every declaration's member names are checked for a forged `/` too
 * (`xae-mod-chk-decl-members`).
 */
export function xaeModChkGenCollisions(forms: readonly unknown[], seen: ReadonlyMap<string, unknown>): boolean {
  const units = xaeModGenUnits(xaeModGenOwnAll(null, forms, null), null);
  return xaeModGenScan(units, units, seen, null, xaeModGenDecls(forms, new Map()));
}

/** Prepends `(own . x)` for every form x of `xs` (in order) onto `rest`. */
export function xaeModGenOwnAll(own: unknown, xs: unknown, rest: readonly unknown[]): readonly unknown[] {
  return append(xaeModGenOwnRev(own, xs, null), rest);
}

/** `(own . x)` for each form x of `xs`, preserving order. */
export function xaeModGenOwnRev(own: unknown, xs: unknown, acc: readonly unknown[]): readonly unknown[] {
  if (pairp(xs)) {
    return xaeModGenOwnRev(own, tail(xs), cons(cons(own, head(xs)), acc));
  } else {
    return reverse(acc);
  }
}

/** Lowercase head of a top-level form with at least one argument, or "". */
export function xaeModGenHead(f: unknown): string {
  if ((pairp(f) && symbolp(head(f)) && (!(head(f) === null)) && pairp(tail(f)))) {
    return stringDowncase(al_str(head(f)));
  } else {
    return "";
  }
}

/** Whether `hn` is a definition head (`def`, `def-`, `defun`, `defun-local`). */
export function xaeModGenDefHeadP(hn: string): boolean {
  return (
    al_equal(hn, "def") ||
    (al_equal(hn, "def-") || (al_equal(hn, "defun") || al_equal(hn, "defun-local")))
  );
}

/** Whether `hn` is a struct/data declaration head (`struct`, `defstruct`, `data`). */
export function xaeModGenDeclHeadP(hn: string): boolean {
  return (al_equal(hn, "struct") || (al_equal(hn, "defstruct") || al_equal(hn, "data")));
}

/**
 * The `(own . form)` units of the work list `stk`, in order: a `progn` body is spliced under its owner and the form of
 * a `(__xa_mod_top mod form)` wrapper belongs to module `mod` (nil owns top-level code).
 */
export function xaeModGenUnits(stk: readonly unknown[], acc: readonly unknown[]): readonly unknown[] {
  if ((stk === null)) {
    return reverse(acc);
  } else {
    const u = head(stk);
    const f = tail(u);
    const hn = xaeModGenHead(f);
    if ((al_equal(hn, "__xa_mod_top") && pairp(tail(tail(f))))) {
      return xaeModGenUnits(cons(cons(head(tail(f)), nth(2n, f)), tail(stk)), acc);
    } else if ((al_equal(hn, "progn") && al_truthy(xaeProperListP(f)))) {
      return xaeModGenUnits(xaeModGenOwnAll(head(u), tail(f), tail(stk)), acc);
    } else {
      return xaeModGenUnits(tail(stk), cons(u, acc));
    }
  }
}

/** Lowercase header name of a definition or type declaration `f`, or "" when it has none. */
export function xaeModGenHdrStr(f: unknown): string {
  const nm0 = xaeDefHdrName(head(tail(f)));
  if ((nm0 === null)) {
    return "";
  } else {
    return stringDowncase(al_str(nm0));
  }
}

/**
 * Folds the guard over `rest`, a suffix of `units`; `seen` and `pins` as in `xae-mod-gen-note`, `decls` the declared
 * types of `xae-mod-gen-decls`.
 */
export function xaeModGenScan(rest: readonly unknown[], units: readonly unknown[], seen: ReadonlyMap<string, unknown>, pins: unknown, decls: unknown): boolean {
  if ((rest === null)) {
    return true;
  } else {
    const own = head(head(rest));
    const f = tail(head(rest));
    const hn = xaeModGenHead(f);
    const r = (al_truthy(xaeModGenDefHeadP(hn)) ? (() => {
      const nm = xaeModGenHdrStr(f);
      if ((al_equal(nm, "") || (stringFind(nm, "/", 0n) >= 0n))) {
        return cons(seen, pins);
      } else {
        return xaeModGenNote(nm, own, cons(((al_equal(hn, "def") || al_equal(hn, "defun")) ? sym("def") : sym("def-")), tail(f)), units, seen, pins, decls);
      }
    })() : (al_truthy(xaeModGenDeclHeadP(hn)) ? (() => {
      const _m = xaeModChkDeclMembers(hn, f, decls);
      return xaeModGenNoteAll(xaeModGenDeclNames(hn, f, decls), own, [sym("__xa_gen_decl"), cons((al_equal(hn, "data") ? sym("data") : sym("struct")), tail(f))], units, seen, pins, decls);
    })() : cons(seen, pins)));
    return xaeModGenScan(tail(rest), units, head(r), tail(r), decls);
  }
}

/** `xae-mod-gen-note` for each of `names` with one shared `form`; returns `(seen . pins)`. */
export function xaeModGenNoteAll(names: unknown, own: unknown, form: unknown, units: readonly unknown[], seen: ReadonlyMap<string, unknown>, pins: unknown, decls: unknown): unknown {
  if ((names === null)) {
    return cons(seen, pins);
  } else {
    const r = xaeModGenNote(head(names), own, form, units, seen, pins, decls);
    return xaeModGenNoteAll(tail(names), own, form, units, head(r), tail(r), decls);
  }
}

/**
 * Records definition `form` of global name `nm` from scope `own` (a module name, nil for top-level code); returns
 * `(seen . pins)`. `seen` maps a name to `(first-own shared other-own form)`: while one scope owns the name it may
 * redefine it (last wins); an equivalent definition from another scope makes the name shared, and from then on every
 * definition from any scope must stay equivalent. Anything else raises, naming a scope other than `own`. `pins` is nil
 * until a comparison first needs `(list (xae-mod-gen-pins units (map) decls))` (xa-mod-gen-note).
 */
export function xaeModGenNote(nm: string, own: unknown, form: unknown, units: readonly unknown[], seen: ReadonlyMap<string, unknown>, pins: unknown, decls: unknown): unknown {
  if ((!seen.has(nm))) {
    return cons(mapPut(seen, nm, [own, null, null, form]), pins);
  } else if (((nth(1n, (seen.get(nm) ?? null)) === null) && al_equal(own, nth(0n, (seen.get(nm) ?? null))))) {
    return cons(mapPut(seen, nm, [own, null, null, form]), pins);
  } else {
    const e = (seen.get(nm) ?? null);
    const pins1 = (
      ((!(pins === null)) || al_equal(nth(3n, e), form))
        ? pins
        : [xaeModGenPins(units, new Map(), decls)]
    );
    if (al_truthy(xaeModGenSameP(nth(3n, e), form, head(pins1)))) {
      return cons((al_truthy(nth(1n, e)) ? seen : mapPut(seen, nm, [nth(0n, e), true, own, nth(3n, e)])), pins1);
    } else {
      return xaeRaise(("Module error: generated definition `" + nm + "` in " + xaeModGenScope(own) + " conflicts with the one in " + xaeModGenScope(((al_truthy(nth(1n, e)) && al_equal(own, nth(0n, e))) ? nth(2n, e) : nth(0n, e))) + " (macro-generated definition names are global; give each expansion a distinct name)"));
    }
  }
}

/** Diagnostic name of a definition scope: `module NAME`, or `top-level code` for nil. */
export function xaeModGenScope(own: unknown): string {
  if ((own === null)) {
    return "top-level code";
  } else {
    return ("module " + al_str(own));
  }
}

/**
 * The global helper names (lowercase) a `/`-free struct/defstruct (`hn`) or data declaration `f` generates; nil for a
 * qualified or unnamed one; `decls` as in `xae-mod-gen-sfields` (xa-mod-gen-decl-names).
 */
export function xaeModGenDeclNames(hn: string, f: unknown, decls: unknown): readonly string[] {
  const nm = xaeModGenHdrStr(f);
  if ((al_equal(nm, "") || (stringFind(nm, "/", 0n) >= 0n))) {
    return null;
  } else if (al_equal(hn, "data")) {
    return xaeModGenVariantNames(tail(tail(f)), [(nm + "-p")]);
  } else {
    return xaeMresFieldNames(nm, xaeModGenSfields(head(tail(f)), tail(tail(f)), decls), [("make-" + nm), (nm + "-p")]);
  }
}

/**
 * Field specs of struct specs `r2` (header `hdr`), read as `xae-defstruct-raw-fields` does: a lone list spec `(a X)`
 * is the typed field `a` when X is surely a type (`xae-mod-gen-sure-type-p`, with the declared types `decls`);
 * otherwise it may be the old-syntax field list `a X ...`, decided later against the type table, whose names include
 * the typed reading's, so its elements are returned (xa-mod-gen-sfields, which also takes an inline refinement).
 */
export function xaeModGenSfields(hdr: unknown, r2: unknown, decls: unknown): unknown {
  const f0 = ((pairp(r2) && (tail(r2) === null)) ? head(r2) : null);
  if ((!pairp(f0))) {
    return r2;
  } else if ((symbolp(head(f0)) &&
    pairp(tail(f0)) &&
    (tail(tail(f0)) === null) &&
    al_truthy(xaeModGenSureTypeP(head(tail(f0)), hdr, decls)))) {
    return r2;
  } else {
    return f0;
  }
}

/**
 * Whether field type `x` is a type to the struct reader whatever else the program declares: a type application
 * `(C ...)`, a `/`-qualified name, a `!` name (a unique container), a builtin type both readers take bare
 * (`xae-mod-gen-builtin-type-p`), a declared type of `decls` or one of header `hdr`'s type parameters
 * (xa-mod-gen-sure-type-p).
 */
export function xaeModGenSureTypeP(x: unknown, hdr: unknown, decls: unknown): boolean {
  if (al_truthy(xaeT21aNtbaseP(x))) {
    return true;
  } else if (pairp(x)) {
    return (symbolp(head(x)) ? ((!(head(x) === null)) ? xaeProperListP(x) : null) : null);
  } else if ((symbolp(x) && (!(x === null)))) {
    const s = stringDowncase(al_str(x));
    return (
      (stringFind(s, "/", 0n) >= 0n)
        ? true
        : (
          ((al_len(s) > 1n) && (al_at(s, 0n) === 33n))
            ? true
            : al_or(
              xaeModGenBuiltinTypeP(x, s),
              () => (decls.has(s) ? true : (pairp(hdr) ? xaeModGenSymInP(s, tail(hdr)) : null))
            )
        )
    );
  } else {
    return null;
  }
}

/**
 * Builtin type names (`s`, lowercase of symbol `x`) both struct readers take as a bare field type: the known type names
 * but the keywords and non-type spellings the compiler's reader refuses (xa-mod-gen-builtin-type-p).
 */
export function xaeModGenBuiltinTypeP(x: unknown, s: string): boolean {
  return (
    al_truthy(xaeKnownTypeSymP(x))
      ? al_bool((!(al_equal(s, "values") ||
        al_equal(s, "struct") ||
        al_equal(s, "data") ||
        al_equal(s, "type") ||
        al_equal(s, "module") ||
        al_equal(s, "import") ||
        al_equal(s, "t") ||
        al_equal(s, "nil") ||
        al_equal(s, "_") ||
        al_equal(s, "?") ||
        al_equal(s, "tuple"))))
      : null
  );
}

/**
 * The lowercase names (a set) of the struct, defstruct, data and type declarations written directly at top level or as
 * the form of a `(__xa_mod_top mod form)` wrapper, all registered by the prescan before any struct is read; the
 * compiler's reader leaves a `progn` body's declarations unknown, so neither tool counts them (xa-mod-gen-decls).
 */
export function xaeModGenDecls(forms: readonly unknown[], acc: ReadonlyMap<string, unknown>): ReadonlyMap<string, unknown> {
  if ((!pairp(forms))) {
    return acc;
  } else {
    const f0 = head(forms);
    const f = (
      (al_equal(xaeModGenHead(f0), "__xa_mod_top") &&
        pairp(tail(tail(f0))) &&
        (tail(tail(tail(f0))) === null))
        ? nth(2n, f0)
        : f0
    );
    const hn = xaeModGenHead(f);
    const hdr = (al_equal(hn, "") ? null : head(tail(f)));
    const ok = (al_equal(hn, "type") ? al_bool((xaeProperListLenLoop(f, 0n) === 3n)) : (al_truthy(xaeModGenDeclHeadP(hn)) ? (symbolp(hdr) || (pairp(hdr) && al_bool((xaeProperListLenLoop(tail(hdr), 0n) > 0n)))) : null));
    const nm = (al_truthy(ok) ? xaeModGenHdrStr(f) : "");
    return xaeModGenDecls(tail(forms), (al_equal(nm, "") ? acc : mapPut(acc, nm, true)));
  }
}

/**
 * Rejects a forged `/` in a member name of struct/defstruct/data declaration `f` (head `hn`): every struct field (read
 * with `decls`) and variant field must be `/`-free under any type name, and every variant too under an unqualified type;
 * a module's own flattened `(data m/T m/V ...)` keeps each variant under its type's prefix `m/` (xa-mod-chk-decl-members).
 */
export function xaeModChkDeclMembers(hn: string, f: unknown, decls: unknown): boolean {
  const nm = xaeModGenHdrStr(f);
  const sl = xaeModLastSlash(nm, 0n, -1n);
  if (al_equal(hn, "data")) {
    return xaeModChkVariantMembers(tail(tail(f)), ((sl < 0n) ? "" : al_sub(nm, 0n, al_wrap((sl + 1n)))));
  } else {
    return xaeModChkNoSlashNames(xaeModGenSfields(head(tail(f)), tail(tail(f)), decls));
  }
}

/**
 * Checks data variants `vars` for `xae-mod-chk-decl-members`: a variant name may carry `/` only inside the prefix `pfx`
 * of its qualified type (empty for an unqualified type), and a variant field never.
 */
export function xaeModChkVariantMembers(vars: unknown, pfx: string): boolean {
  if ((!pairp(vars))) {
    return true;
  } else {
    const v = head(vars);
    const vs = (pairp(v) ? head(v) : v);
    const vn = ((symbolp(vs) && (!(vs === null))) ? stringDowncase(al_str(vs)) : "");
    const ownP = (
      al_bool((al_len(pfx) > 0n)) &&
      (al_bool((al_len(vn) >= al_len(pfx))) && al_equal(al_sub(vn, 0n, al_len(pfx)), pfx))
    );
    const _vn = (
      (stringFind(vn, "/", (al_truthy(ownP) ? al_len(pfx) : 0n)) >= 0n)
        ? xaeRaise(("Module error: identifier cannot contain '/': " + al_str(vs)))
        : true
    );
    const _vf = (pairp(v) ? xaeModChkNoSlashNames(tail(v)) : true);
    return xaeModChkVariantMembers(tail(vars), pfx);
  }
}

/** Rejects a `/` in the name of any field spec of `specs` (a bare name or `(name T ...)`). */
export function xaeModChkNoSlashNames(specs: unknown): boolean {
  if ((!pairp(specs))) {
    return true;
  } else {
    const fs = xaeMresFieldSym(head(specs));
    const _ok = (
      (symbolp(fs) && (!(fs === null)) && (stringFind(al_str(fs), "/", 0n) >= 0n))
        ? xaeRaise(("Module error: identifier cannot contain '/': " + al_str(fs)))
        : true
    );
    return xaeModChkNoSlashNames(tail(specs));
  }
}

/**
 * The field specs of struct specs `r2` that name a field however the reader takes a lone list spec: a lone `(a X)`
 * gives only `a` (X is a field only when it is no type, so then it carries no `/`); every other spec list is all
 * fields (xa-mod-gen-sure-fields).
 */
export function xaeModGenSureFields(r2: unknown): unknown {
  const f0 = ((pairp(r2) && (tail(r2) === null)) ? head(r2) : null);
  if ((!pairp(f0))) {
    return r2;
  } else if ((symbolp(head(f0)) && pairp(tail(f0)) && (tail(tail(f0)) === null))) {
    return [head(f0)];
  } else {
    return f0;
  }
}

/** Whether some symbol of list `xs` has the lowercase name `s`. */
export function xaeModGenSymInP(s: string, xs: unknown): boolean {
  if ((!pairp(xs))) {
    return null;
  } else if ((symbolp(head(xs)) && (!(head(xs) === null)) && al_equal(stringDowncase(al_str(head(xs))), s))) {
    return true;
  } else {
    return xaeModGenSymInP(s, tail(xs));
  }
}

/** The `/`-free constructor, predicate and field accessor names of data variants `vars`, onto `acc`. */
export function xaeModGenVariantNames(vars: unknown, acc: readonly string[]): readonly string[] {
  if ((!pairp(vars))) {
    return acc;
  } else {
    const v = head(vars);
    const vs = (pairp(v) ? head(v) : v);
    const vn = ((symbolp(vs) && (!(vs === null))) ? stringDowncase(al_str(vs)) : "");
    return xaeModGenVariantNames(tail(vars), ((al_equal(vn, "") || (stringFind(vn, "/", 0n) >= 0n)) ? acc : (pairp(v) ? xaeMresVfieldNames(vn, tail(v), cons(vn, cons((vn + "-p"), acc))) : cons(vn, cons((vn + "-p"), acc)))));
  }
}

/**
 * True when generated definitions `a` and `b` are equal up to a consistent renaming of the gensym ids (`__mg_<id>_`) of
 * their local names; a gensym in `pins` (it names a global or is used as data) must match exactly (xa-mod-gen-same-p).
 */
export function xaeModGenSameP(a: unknown, b: unknown, pins: unknown): boolean {
  return (
    al_equal(a, b) ||
    al_equal(xaeModGenCanon([a], null, new Map(), 0n, pins), xaeModGenCanon([b], null, new Map(), 0n, pins))
  );
}

/**
 * Gensym id span of a lowercase symbol name: `(start . end)` of `__mg_<digits>` (end at the `_` after the digits), or
 * nil when the name carries no gensym (the compiler's xa-mpm-mg-span).
 */
export function xaeModGenMgSpan(s: string): unknown {
  const i = stringFind(s, "__mg_", 0n);
  if ((i < 0n)) {
    return null;
  } else {
    const j = xaeModGenDigitsEnd(s, al_wrap((i + 5n)), al_len(s));
    if (((j > al_wrap((i + 5n))) && (j < al_len(s)) && (al_at(s, j) === 95n))) {
      return cons(i, j);
    } else {
      return null;
    }
  }
}

/** Index of the first non-digit byte of `s` at or after `i`. */
export function xaeModGenDigitsEnd(s: string, i: bigint, n: bigint): bigint {
  if (((i < n) && (al_at(s, i) >= 48n) && (al_at(s, i) <= 57n))) {
    return xaeModGenDigitsEnd(s, al_wrap((i + 1n)), n);
  } else {
    return i;
  }
}

/**
 * Flattens a work list of forms into canonical tokens (reversed), renumbering gensym ids by first occurrence (tag "g")
 * except in the names of `pins`, which stay plain symbols (tag "s", exact case) like every other symbol.
 */
export function xaeModGenCanon(stk: readonly unknown[], acc: readonly unknown[], idmap: unknown, nid: bigint, pins: unknown): readonly unknown[] {
  if ((stk === null)) {
    return acc;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if ((x === null)) {
      return xaeModGenCanon(rem, cons(cons("n", null), acc), idmap, nid, pins);
    } else if (symbolp(x)) {
      const s = al_str(x);
      const ls = stringDowncase(s);
      const sp = (((!(pins === null)) && pins.has(ls)) ? null : xaeModGenMgSpan(ls));
      if ((sp === null)) {
        return xaeModGenCanon(rem, cons(cons("s", s), acc), idmap, nid, pins);
      } else {
        const id = al_sub(s, al_wrap((head(sp) + 5n)), tail(sp));
        const k = (idmap.has(id) ? (idmap.get(id) ?? null) : nid);
        return xaeModGenCanon(rem, cons(
          cons("g", (al_sub(s, 0n, head(sp)) + "__mg_c" + al_str(k) + al_sub(s, tail(sp), al_len(s)))),
          acc
        ), (idmap.has(id) ? idmap : mapPut(idmap, id, k)), (idmap.has(id) ? nid : al_wrap((nid + 1n))), pins);
      }
    } else if (pairp(x)) {
      return xaeModGenCanon(cons(head(x), cons(tail(x), rem)), cons(cons("p", null), acc), idmap, nid, pins);
    } else if (vecp(x)) {
      return xaeModGenCanon(xaePushVecWork(x, al_wrap((al_len(x) - 1n)), rem), cons(cons("v", al_len(x)), acc), idmap, nid, pins);
    } else {
      return xaeModGenCanon(rem, cons(cons("a", x), acc), idmap, nid, pins);
    }
  }
}

/**
 * The gensym-bearing (`__mg_`) names (lowercase set) that `xae-mod-gen-same-p` must compare exactly, over the top-level
 * `units`: global names (definition names, struct/data type and helper names, read with the declared types `decls`)
 * and every gensym used as data (`xae-mod-gen-pin-walk`); in any other top-level form, every gensym (xa-mod-gen-pins).
 */
export function xaeModGenPins(units: readonly unknown[], acc: unknown, decls: unknown): unknown {
  if ((units === null)) {
    return acc;
  } else {
    const f = tail(head(units));
    const hn = xaeModGenHead(f);
    return xaeModGenPins(tail(units), (al_truthy(xaeModGenDefHeadP(hn)) ? xaeModGenPinWalk([cons(f, null)], xaeModGenPinStrs([xaeModGenHdrStr(f)], acc)) : (al_truthy(xaeModGenDeclHeadP(hn)) ? xaeModGenPinWalk([cons(f, null)], xaeModGenPinStrs(cons(xaeModGenHdrStr(f), xaeModGenDeclNames(hn, f, decls)), acc)) : xaeModGenPinWalk([cons(f, true)], acc))), decls);
  }
}

/** Adds each gensym-bearing name of `strs` to the set `acc`. */
export function xaeModGenPinStrs(strs: unknown, acc: unknown): unknown {
  if ((strs === null)) {
    return acc;
  } else if ((stringFind(head(strs), "__mg_", 0n) >= 0n)) {
    return xaeModGenPinStrs(tail(strs), mapPut(acc, head(strs), true));
  } else {
    return xaeModGenPinStrs(tail(strs), acc);
  }
}

/**
 * Adds to the set `acc` the lowercase name of every gensym-bearing symbol of the work list `stk` of `(x . data)` items
 * that sits in a data position (`data` non-nil): under `quote`, in a vector literal (a raw vector or its `__xa_vec_lit`
 * form), among `case` keys, as the key of a `(record ...)` / `(!record ...)` field (a map key), or inside a `quasiquote`
 * template, whose depth `data` counts so an evaluated `,x` / `,@x` hole stays code (xa-mod-gen-pin-walk).
 */
export function xaeModGenPinWalk(stk: readonly unknown[], acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const x = head(head(stk));
    const d = tail(head(stk));
    const rem = tail(stk);
    const hn = ((pairp(x) && symbolp(head(x)) && (!(head(x) === null))) ? stringDowncase(al_str(head(x))) : "");
    if ((symbolp(x) && (!(x === null)))) {
      return xaeModGenPinWalk(rem, (al_truthy(d) ? xaeModGenPinStrs([stringDowncase(al_str(x))], acc) : acc));
    } else if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
      return xaeModGenPinWalk(cons(cons(tail(x), true), rem), acc);
    } else if (al_equal(hn, "quasiquote")) {
      return xaeModGenPinWalk(cons(cons(tail(x), ((d === null) ? 1n : (al_eq(d, true) ? true : al_wrap((d + 1n))))), rem), acc);
    } else if (((al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing")) && numberp(d))) {
      return xaeModGenPinWalk(cons(cons(tail(x), ((d > 1n) ? al_wrap((d - 1n)) : null)), rem), acc);
    } else if ((al_equal(hn, "case") && pairp(tail(x)))) {
      return xaeModGenPinWalk(cons(cons(head(tail(x)), d), xaeModGenPinClauses(tail(tail(x)), d, rem)), acc);
    } else if ((al_equal(hn, "record") || al_equal(hn, "!record"))) {
      return xaeModGenPinWalk(xaeModGenPinRec(tail(x), d, rem), acc);
    } else if (pairp(x)) {
      return xaeModGenPinWalk(cons(cons(head(x), d), cons(cons(tail(x), d), rem)), acc);
    } else if (vecp(x)) {
      return xaeModGenPinWalk(xaeModGenPinVec(x, 0n, al_len(x), rem), acc);
    } else {
      return xaeModGenPinWalk(rem, acc);
    }
  }
}

/**
 * Pushes the items `its` of a record type onto `rem` for `xae-mod-gen-pin-walk`: each field's key as data, the rest of
 * the field (`:opt` and its type) and every other item (`&open` and a row variable) as `d` (xa-mod-gen-pin-rec).
 */
export function xaeModGenPinRec(its: unknown, d: unknown, rem: readonly unknown[]): readonly unknown[] {
  if ((!pairp(its))) {
    return cons(cons(its, d), rem);
  } else if (pairp(head(its))) {
    return xaeModGenPinRec(tail(its), d, cons(cons(head(head(its)), true), cons(cons(tail(head(its)), d), rem)));
  } else {
    return xaeModGenPinRec(tail(its), d, cons(cons(head(its), d), rem));
  }
}

/** Pushes the elements of vector `v` from index `i` onto `rem` as data items. */
export function xaeModGenPinVec(v: unknown, i: bigint, n: bigint, rem: readonly unknown[]): readonly unknown[] {
  if ((i >= n)) {
    return rem;
  } else {
    return xaeModGenPinVec(v, al_wrap((i + 1n)), n, cons(cons(al_at(v, i), true), rem));
  }
}

/** Pushes the `case` clauses `cls` onto `rem` for `xae-mod-gen-pin-walk`: each clause's keys as data, its body as `d`. */
export function xaeModGenPinClauses(cls: unknown, d: unknown, rem: readonly unknown[]): readonly unknown[] {
  if ((!pairp(cls))) {
    return cons(cons(cls, d), rem);
  } else if (pairp(head(cls))) {
    return xaeModGenPinClauses(tail(cls), d, cons(cons(head(head(cls)), true), cons(cons(tail(head(cls)), d), rem)));
  } else {
    return xaeModGenPinClauses(tail(cls), d, cons(cons(head(cls), d), rem));
  }
}

/**
 * Enforces module privacy and authorized qualified declarations across top-level forms, unwrapping `__xa_mod_top` markers
 * and splicing every proper `progn` body (wrapped bodies stay with their module), whose declarations the evaluator runs
 * as top-level ones.
 */
export function xaeModEnforcePrivsLoop(forms: readonly unknown[], privmap: XaeStrMap, hasauth: boolean, authcounts: XaeStrIntMap, acc: readonly unknown[]): readonly unknown[] {
  if ((forms === null)) {
    return reverse(acc);
  } else {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if ((al_equal(hn, "progn") && al_truthy(xaeProperListP(f)))) {
        return xaeModEnforcePrivsLoop(append(tail(f), tail(forms)), privmap, hasauth, authcounts, acc);
      } else if ((al_equal(hn, "__xa_mod_top") &&
        pairp(tail(f)) &&
        pairp(tail(tail(f))) &&
        (tail(tail(tail(f))) === null) &&
        al_equal(xaeModGenHead(nth(2n, f)), "progn") &&
        al_truthy(xaeProperListP(nth(2n, f))))) {
        return xaeModEnforcePrivsLoop(append(reverse(xaeMacWrapMtopOnto(head(tail(f)), tail(nth(2n, f)), null)), tail(forms)), privmap, hasauth, authcounts, acc);
      } else if ((al_equal(hn, "__xa_mod_top") &&
        pairp(tail(f)) &&
        pairp(tail(tail(f))) &&
        (tail(tail(tail(f))) === null))) {
        const own = head(tail(f));
        const inn = nth(2n, f);
        const ihn = xaeModGenHead(inn);
        const _ns = xaeModChkMtopInnerDef(inn);
        const cr = (
          (al_equal(ihn, "trait") || al_equal(ihn, "impl"))
            ? xaeModDeclAuth(ihn, inn, own, hasauth, authcounts)
            : cons(true, authcounts)
        );
        const _ok = xaeModChkPrivStk([inn], privmap, own);
        return xaeModEnforcePrivsLoop(tail(forms), privmap, hasauth, tail(cr), cons(inn, acc));
      } else if ((al_equal(hn, "trait") || al_equal(hn, "impl") || al_equal(hn, "extern-c"))) {
        const cr = xaeModDeclAuth(hn, f, null, hasauth, authcounts);
        const _ok = xaeModChkPrivStk([f], privmap, null);
        return xaeModEnforcePrivsLoop(tail(forms), privmap, hasauth, tail(cr), cons(f, acc));
      } else if (((al_equal(hn, "def") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun-local")) &&
        pairp(tail(f)) &&
        (!(xaeDefHdrName(head(tail(f))) === null)))) {
        const fn0 = xaeDefHdrName(head(tail(f)));
        const lowfn = stringDowncase(al_str(fn0));
        const hassl = al_bool((stringFind(lowfn, "/", 0n) >= 0n));
        const cr = (
          (al_truthy(hassl) && al_truthy(hasauth))
            ? xaeModAcConsume(("fn:" + lowfn), authcounts)
            : cons(true, authcounts)
        );
        const _auth = (
          al_truthy(head(cr))
            ? true
            : xaeRaise(("Module error: identifier cannot contain '/': " + al_str(fn0)))
        );
        const own = (al_truthy(hassl) ? xaeModPrivOfFn(lowfn) : null);
        const chk = (pairp(head(tail(f))) ? cons(tail(head(tail(f))), tail(tail(f))) : tail(tail(f)));
        const _ok = xaeModChkPrivStk([chk], privmap, own);
        return xaeModEnforcePrivsLoop(tail(forms), privmap, hasauth, tail(cr), cons(f, acc));
      } else if ((al_equal(hn, "defmacro") &&
        pairp(tail(f)) &&
        symbolp(head(tail(f))) &&
        (!(head(tail(f)) === null)))) {
        const fn0 = head(tail(f));
        const lowfn = stringDowncase(al_str(fn0));
        const hassl = al_bool((stringFind(lowfn, "/", 0n) >= 0n));
        const cr = (
          (al_truthy(hassl) && al_truthy(hasauth))
            ? xaeModAcConsume(("mac:" + lowfn), authcounts)
            : cons(true, authcounts)
        );
        const _auth = (
          al_truthy(head(cr))
            ? true
            : xaeRaise(("Module error: identifier cannot contain '/': " + al_str(fn0)))
        );
        const own = (al_truthy(hassl) ? xaeModPrivOfFn(lowfn) : null);
        const _ok = xaeModChkPrivStk([tail(tail(f))], privmap, own);
        return xaeModEnforcePrivsLoop(tail(forms), privmap, hasauth, tail(cr), cons(f, acc));
      } else if (((al_equal(hn, "struct") ||
          al_equal(hn, "defstruct") ||
          al_equal(hn, "data") ||
          al_equal(hn, "type")) &&
        pairp(tail(f)) &&
        (!(xaeDefHdrName(head(tail(f))) === null)))) {
        const tn0 = xaeDefHdrName(head(tail(f)));
        const lowt = stringDowncase(al_str(tn0));
        const hassl = al_bool((stringFind(lowt, "/", 0n) >= 0n));
        const cr = (
          (al_truthy(hassl) && al_truthy(hasauth))
            ? xaeModAcConsume(("typ:" + lowt), authcounts)
            : cons(true, authcounts)
        );
        const _auth = (
          al_truthy(head(cr))
            ? true
            : xaeRaise(("Module error: identifier cannot contain '/': " + lowt))
        );
        const own = (al_truthy(hassl) ? xaeModPrivOfFn(lowt) : null);
        const _ok = xaeModChkPrivStk([tail(tail(f))], privmap, own);
        return xaeModEnforcePrivsLoop(tail(forms), privmap, hasauth, tail(cr), cons(f, acc));
      } else if (al_equal(hn, "export")) {
        const _ok = xaeModChkExportPriv(tail(f), privmap);
        return xaeModEnforcePrivsLoop(tail(forms), privmap, hasauth, authcounts, cons(f, acc));
      } else {
        const _ok = xaeModChkPrivStk([f], privmap, null);
        return xaeModEnforcePrivsLoop(tail(forms), privmap, hasauth, authcounts, cons(f, acc));
      }
    } else {
      const _ok = xaeModChkPrivStk([f], privmap, null);
      return xaeModEnforcePrivsLoop(tail(forms), privmap, hasauth, authcounts, cons(f, acc));
    }
  }
}

/** True for an XAO prelude-mangled name `__xam_p<digit>...` (xa-mod-xam-mangled-p). */
export function xaeMresXamMangledP(nm: unknown): unknown {
  return (
    (al_len(nm) >= 8n)
      ? (
        al_equal(al_sub(nm, 0n, 7n), "__xam_p")
          ? (() => {
            const c = al_at(nm, 7n);
            return (al_bool((c >= 48n)) && al_bool((c <= 57n)));
          })()
          : null
      )
      : null
  );
}

/**
 * `(module . member)` of a lowercase `<mod>/<name>` definition name; nil for an unqualified name, a name with an empty
 * part or an XAO prelude mangling.
 */
export function xaeMresSplit(nm: unknown): unknown {
  const sl = xaeModLastSlash(nm, 0n, -1n);
  if (((sl < 1n) || (al_wrap((sl + 1n)) === al_len(nm)) || al_truthy(xaeMresXamMangledP(nm)))) {
    return null;
  } else {
    return cons(al_sub(nm, 0n, sl), al_sub(nm, al_wrap((sl + 1n)), al_len(nm)));
  }
}

/** Member part of a lowercase, possibly `<mod>/`-qualified, name. */
export function xaeMresMember(nm: unknown): unknown {
  const sl = xaeModLastSlash(nm, 0n, -1n);
  if ((sl < 0n)) {
    return nm;
  } else {
    return al_sub(nm, al_wrap((sl + 1n)), al_len(nm));
  }
}

/** Name symbol of a struct or variant field spec (a bare symbol or `(name type ...)`). */
export function xaeMresFieldSym(spec: unknown): unknown {
  if (pairp(spec)) {
    return head(spec);
  } else {
    return spec;
  }
}

/** The accessor and updater names `<s>-<field>` and `<s>-with-<field>` of a struct's fields, onto `acc`. */
export function xaeMresFieldNames(s: unknown, fields: unknown, acc: unknown): unknown {
  if ((!pairp(fields))) {
    return acc;
  } else {
    const fs = xaeMresFieldSym(head(fields));
    return xaeMresFieldNames(s, tail(fields), (
      (symbolp(fs) && (!(fs === null)))
        ? (() => {
          const fnm = stringDowncase(al_str(fs));
          return cons((s + "-" + fnm), cons((s + "-with-" + fnm), acc));
        })()
        : acc
    ));
  }
}

/** The accessor names `<v>-<field>` of a data variant's fields, onto `acc`. */
export function xaeMresVfieldNames(v: unknown, fields: unknown, acc: unknown): unknown {
  if ((!pairp(fields))) {
    return acc;
  } else {
    const fs = xaeMresFieldSym(head(fields));
    return xaeMresVfieldNames(v, tail(fields), ((symbolp(fs) && (!(fs === null))) ? cons((v + "-" + stringDowncase(al_str(fs))), acc) : acc));
  }
}

/** The constructor, predicate and accessor names of data variants, onto `acc`. */
export function xaeMresVariantNames(vars: unknown, acc: unknown): unknown {
  if ((!pairp(vars))) {
    return acc;
  } else {
    const v = head(vars);
    const vs = (pairp(v) ? head(v) : v);
    const vn = ((symbolp(vs) && (!(vs === null))) ? xaeMresMember(stringDowncase(al_str(vs))) : null);
    return xaeMresVariantNames(tail(vars), ((vn === null) ? acc : (pairp(v) ? xaeMresVfieldNames(vn, tail(v), cons(vn, cons((vn + "-p"), acc))) : cons(vn, cons((vn + "-p"), acc)))));
  }
}

/**
 * The function names a module definition form with head `hn` and member name `nm` binds: the name of a definition,
 * or the helpers a struct/defstruct or data declaration generates.
 */
export function xaeMresFormNames(hn: unknown, f: unknown, nm: unknown): unknown {
  if ((al_equal(hn, "struct") || al_equal(hn, "defstruct"))) {
    return xaeMresFieldNames(nm, tail(tail(f)), [("make-" + nm), (nm + "-p")]);
  } else if (al_equal(hn, "data")) {
    return xaeMresVariantNames(tail(tail(f)), [(nm + "-p")]);
  } else {
    return [nm];
  }
}

/** Add each of `names` to the set `acc`, skipping macro-time helper copies (`__xa_mh_*`). */
export function xaeMresPutAll(names: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else if (((al_len(head(names)) >= 8n) && al_equal(al_sub(head(names), 0n, 8n), "__xa_mh_"))) {
    return xaeMresPutAll(tail(names), acc);
  } else {
    return xaeMresPutAll(tail(names), mapPut(acc, head(names), true));
  }
}

/**
 * Index the module function names of the top-level forms: each module maps to the names its own `<mod>/<name>`
 * definitions and struct/data declarations bind. Macro output in a `__xa_mod_top` wrapper defines global names and
 * belongs to no module (xa-mres-index).
 */
export function xaeMresIndex(stk: unknown, mods: unknown): unknown {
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
    const hd = (al_truthy(decl) ? xaeDefHdrName(head(tail(f))) : null);
    const sp = ((symbolp(hd) && (!(hd === null))) ? xaeMresSplit(stringDowncase(al_str(hd))) : null);
    if ((al_equal(hn, "progn") && al_truthy(xaeProperListP(f)))) {
      return xaeMresIndex(xaeMacPushAny(tail(f), rem), mods);
    } else if ((sp === null)) {
      return xaeMresIndex(rem, mods);
    } else {
      const m = head(sp);
      return xaeMresIndex(rem, mapPut(mods, m, xaeMresPutAll(xaeMresFormNames(hn, f, tail(sp)), al_map_get_or(mods, m, new Map()))));
    }
  }
}

/**
 * The candidate map of the program `forms` one macro wave expands: each module with at least one function name -> that
 * name set (xae-mres-index).
 */
export function xaeMresCands(forms: unknown): unknown {
  return xaeMresIndex(forms, new Map());
}

/**
 * Module context of a definition the top-level expander walks: `own` inside a module's top-level form, else the module
 * prefix of the definition's name; nil for a macro-time helper copy or an expander-internal name (__xam_def_ctx).
 */
export function xaeMresDefMod(own: unknown, hdr: unknown): unknown {
  if ((!(own === null))) {
    return own;
  } else {
    const s = (pairp(hdr) ? head(hdr) : hdr);
    if (((s === null) || (!symbolp(s)))) {
      return null;
    } else {
      const nm = stringDowncase(al_str(s));
      const n = al_len(nm);
      const i = xaeModLastSlash(nm, 0n, -1n);
      const mb = ((i > 0n) ? al_sub(nm, al_wrap((i + 1n)), n) : "");
      if (((i <= 0n) ||
        (al_wrap((i + 1n)) >= n) ||
        ((n >= 6n) && al_equal(al_sub(nm, 0n, 6n), "__xam_")) ||
        ((al_len(mb) >= 8n) && al_equal(al_sub(mb, 0n, 8n), "__xa_mh_")))) {
        return null;
      } else {
        return al_sub(nm, 0n, i);
      }
    }
  }
}

/**
 * Lexical seed of a top-level form expanded in module `m`: a map whose key 0 carries `(m . candidates)` when `m` has
 * resolvable names in `cmap` (the shadowing checks only read string keys), else an empty map.
 */
export function xaeMresCtx(m: unknown, cmap: unknown): unknown {
  if ((stringp(m) && cmap.has(m))) {
    return mapPut(new Map(), 0n, cons(m, (cmap.get(m) ?? null)));
  } else {
    return new Map();
  }
}

/**
 * Output `ex` of the macro `mrec` expanded in lexical scope `lex`, resolved when the macro belongs to the module the
 * expansion site is in (__xam_mres_out).
 */
export function xaeMresOut(ex: unknown, mrec: unknown, lex: unknown): unknown {
  const ctx = al_map_get_or(lex, 0n, null);
  if ((pairp(ctx) && al_equal(head(ctx), al_vec_get_or(mrec, 6n, null)))) {
    return xaeMresRun([[0n, ex, lex]], null, head(ctx), tail(ctx));
  } else {
    return ex;
  }
}

/** A free name naming a candidate of module `m` that scope `sc` does not bind becomes `m/<name>`. */
export function xaeMresSym(s: unknown, sc: unknown, m: unknown, cands: unknown): unknown {
  if ((s === null)) {
    return s;
  } else {
    const nm = stringDowncase(al_str(s));
    if (((!sc.has(nm)) && cands.has(nm))) {
      return stringToSymbol((m + "/" + nm));
    } else {
      return s;
    }
  }
}

/** Heads of quoted data, declarations and metadata records, kept as written with all their subforms. */
export function xaeMresOpqP(hn: unknown): unknown {
  return (
    al_equal(hn, "quote") ||
    (
      al_equal(hn, "__xa_vec_lit") ||
      (
        al_equal(hn, "unquote") ||
        (
          al_equal(hn, "unquote-splicing") ||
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
                        al_equal(hn, "defmacro") ||
                        (
                          al_equal(hn, "module") ||
                          (
                            al_equal(hn, "import") ||
                            (
                              al_equal(hn, "export") ||
                              (
                                al_equal(hn, "export-c") ||
                                (
                                  al_equal(hn, "extern-c") ||
                                  (
                                    al_equal(hn, "law") ||
                                    (
                                      al_equal(hn, "bidi-law") ||
                                      (
                                        al_equal(hn, "verify-theorem") ||
                                        (
                                          al_bool((al_len(hn) > 5n)) &&
                                          (al_equal(al_sub(hn, 0n, 5n), "__xa_") && al_bool((stringFind(hn, "meta", 0n) >= 0n)))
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

/** Special forms whose head stays as written (a module function may share the name) while every argument resolves. */
export function xaeMresSpfP(hn: unknown): unknown {
  return (
    al_equal(hn, "if") ||
    (
      al_equal(hn, "and") ||
      (
        al_equal(hn, "or") ||
        (
          al_equal(hn, "progn") ||
          (
            al_equal(hn, "values") ||
            (
              al_equal(hn, "with-arena") ||
              (
                al_equal(hn, "catch-return") ||
                (
                  al_equal(hn, "return-val") ||
                  (
                    al_equal(hn, "future") ||
                    (al_equal(hn, "->>") || (al_equal(hn, "__xa_while") || al_equal(hn, "__xa_setq")))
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

/** Contract clause heads recognized at the start of a definition body. */
export function xaeMresCtrP(hn: unknown): unknown {
  return (al_equal(hn, "requires") || (al_equal(hn, "ensures") || al_equal(hn, "decreases")));
}

/** Capability annotation: a `!name` symbol or a list headed by one (__xam_cap_p). */
export function xaeMresCapP(x: unknown): unknown {
  const s = (pairp(x) ? head(x) : x);
  return (
    symbolp(s) &&
    (
      al_bool((!(s === null))) &&
      (al_bool((al_len(al_str(s)) > 1n)) && al_bool((al_at(al_str(s), 0n) === 33n)))
    )
  );
}

/** Proper-list length, or -1 for an improper list. */
export function xaeMresLen(x: unknown): unknown {
  return xaeProperListLenLoop(x, 0n);
}

/** Reverse the work items of `racc` onto `tl`. */
export function xaeMresRevon(racc: unknown, tl: unknown): unknown {
  if ((racc === null)) {
    return tl;
  } else {
    return xaeMresRevon(tail(racc), cons(head(racc), tl));
  }
}

/** Push a resolve item for each of the reversed expressions `rxs` onto the work list. */
export function xaeMresXr(rxs: unknown, sc: unknown, wk: unknown): unknown {
  if ((rxs === null)) {
    return wk;
  } else {
    return xaeMresXr(tail(rxs), sc, cons([0n, head(rxs), sc], wk));
  }
}

/** Work items resolving each expression of the proper list `xs` in order, on top of `wk`. */
export function xaeMresXs(xs: unknown, sc: unknown, wk: unknown): unknown {
  return xaeMresXr(reverse(xs), sc, wk);
}

/** Pop `n` values into a list ending in `acc`, keeping their push order; returns the new value stack (list . rest). */
export function xaeMresPop(n: unknown, vs: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return cons(acc, vs);
  } else {
    return xaeMresPop(al_wrap((n - 1n)), tail(vs), cons(head(vs), acc));
  }
}

/**
 * Work items building a parameter list (reversed in `rps`) whose refinement predicates `(x T pred ...)` resolve in the
 * parameter scope `psc`; every other parameter stays as written.
 */
export function xaeMresPr(rps: unknown, psc: unknown, wk: unknown): unknown {
  if ((rps === null)) {
    return wk;
  } else {
    const p = head(rps);
    return xaeMresPr(tail(rps), psc, (
      (pairp(p) && pairp(tail(p)) && pairp(tail(tail(p))))
        ? cons(
          [1n, head(p)],
          cons(
            [1n, head(tail(p))],
            cons([0n, nth(2n, p), psc], cons([1n, tail(tail(tail(p)))], cons([4n], cons([4n], cons([4n], wk)))))
          )
        )
        : cons([1n, p], wk)
    ));
  }
}

/** Work items building one parameter list value (an improper list stays as written). */
export function xaeMresPs(ps: unknown, psc: unknown, wk: unknown): unknown {
  if ((xaeMresLen(ps) < 0n)) {
    return cons([1n, ps], wk);
  } else {
    return xaeMresPr(reverse(ps), psc, cons([2n, xaeMresLen(ps), null], wk));
  }
}

/** Work items for a return type: a refinement `(T pred)` resolves `pred` with `result` in scope. */
export function xaeMresRt(rt: unknown, psc: unknown, wk: unknown): unknown {
  if (al_truthy(xaeMacRetRefinementP(rt))) {
    return cons(
      [1n, head(rt)],
      cons([0n, head(tail(rt)), mapPut(psc, "result", true)], cons([2n, 2n, null], wk))
    );
  } else {
    return cons([1n, rt], wk);
  }
}

/**
 * Work items for a definition body: leading `requires`/`ensures`/`decreases` clauses followed by more forms keep their
 * head (`result` in scope for `ensures` only), then every remaining form resolves in the parameter scope.
 */
export function xaeMresCb(xs: unknown, psc: unknown, racc: unknown, wk: unknown): unknown {
  if ((pairp(xs) &&
    pairp(tail(xs)) &&
    pairp(head(xs)) &&
    symbolp(caar(xs)) &&
    (xaeMresLen(head(xs)) >= 1n) &&
    al_truthy(xaeMresCtrP(stringDowncase(al_str(caar(xs))))))) {
    return xaeMresCb(tail(xs), psc, cons(
      [
        6n,
        head(xs),
        (al_equal(stringDowncase(al_str(caar(xs))), "ensures") ? mapPut(psc, "result", true) : psc)
      ],
      racc
    ), wk);
  } else {
    return xaeMresRevon(racc, xaeMresXs(xs, psc, wk));
  }
}

/**
 * Work items for a def-family form: its name, a `-> T` return type and capability annotations stay; parameter
 * refinements, a return refinement, contract clauses and the body resolve with the parameters in scope.
 */
export function xaeMresDef(x: unknown, sc: unknown, wk: unknown): unknown {
  if ((xaeMresLen(x) < 3n)) {
    return cons([1n, x], wk);
  } else {
    const ps = nth(2n, x);
    const psc = xaeMacBindPs(ps, sc);
    const rest = tail(tail(tail(x)));
    const hasr = (
      pairp(rest) &&
      (
        symbolp(head(rest)) &&
        (al_equal(al_str(head(rest)), "->") && (pairp(tail(rest)) && pairp(tail(tail(rest)))))
      )
    );
    const aft = (al_truthy(hasr) ? tail(tail(rest)) : rest);
    const hasc = (pairp(aft) ? (al_truthy(xaeMresCapP(head(aft))) ? pairp(tail(aft)) : null) : null);
    const tl = xaeMresCb((al_truthy(hasc) ? tail(aft) : aft), psc, null, cons([2n, xaeMresLen(x), null], wk));
    const tl2 = (al_truthy(hasc) ? cons([1n, head(aft)], tl) : tl);
    const tl3 = (al_truthy(hasr) ? cons([1n, head(rest)], xaeMresRt(head(tail(rest)), psc, tl2)) : tl2);
    return cons([1n, head(x)], cons([1n, head(tail(x))], xaeMresPs(ps, psc, tl3)));
  }
}

/** Work items for `(lambda params [-> T] body...)`: the parameters scope the refinements and the body. */
export function xaeMresLam(x: unknown, sc: unknown, wk: unknown): unknown {
  if ((xaeMresLen(x) < 2n)) {
    return cons([1n, x], wk);
  } else {
    const ps = head(tail(x));
    const psc = xaeMacBindPs(ps, sc);
    const aft = tail(tail(x));
    const hasr = (pairp(aft) && (symbolp(head(aft)) && (al_equal(al_str(head(aft)), "->") && pairp(tail(aft)))));
    const tl = xaeMresXs((al_truthy(hasr) ? tail(tail(aft)) : aft), psc, cons([2n, xaeMresLen(x), null], wk));
    const tl2 = (al_truthy(hasr) ? cons([1n, head(aft)], cons([1n, head(tail(aft))], tl)) : tl);
    return cons([1n, head(x)], xaeMresPs(ps, psc, tl2));
  }
}

/**
 * Let-binding loop: a `(name init)` binding resolves `init` in the outer scope `osc` (the growing scope `nsc` for
 * `let*`) and binds `name`; any other shape stays and binds its name. Then the body resolves in the scope of every binder.
 */
export function xaeMresBn(bs: unknown, osc: unknown, isstar: unknown, nsc: unknown, racc: unknown, nb: unknown, x: unknown, wk: unknown): unknown {
  if ((bs === null)) {
    return xaeMresRevon(racc, cons([2n, nb, null], xaeMresXs(tail(tail(x)), nsc, cons([2n, xaeMresLen(x), null], wk))));
  } else {
    const b = head(bs);
    if ((pairp(b) && (xaeMresLen(b) === 2n))) {
      return xaeMresBn(tail(bs), osc, isstar, xaeMacBindOne(head(b), nsc), cons(
        [2n, 2n, null],
        cons([0n, head(tail(b)), (al_truthy(isstar) ? nsc : osc)], cons([1n, head(b)], racc))
      ), al_wrap((nb + 1n)), x, wk);
    } else {
      return xaeMresBn(tail(bs), osc, isstar, xaeMacBindOne(b, nsc), cons([1n, b], racc), al_wrap((nb + 1n)), x, wk);
    }
  }
}

/** Work items for `let`/`let*`/`par-let` (a malformed form stays as written). */
export function xaeMresLet(x: unknown, isstar: unknown, sc: unknown, wk: unknown): unknown {
  if (((xaeMresLen(x) < 2n) || (xaeMresLen(head(tail(x))) < 0n))) {
    return cons([1n, x], wk);
  } else {
    return xaeMresBn(head(tail(x)), sc, isstar, sc, [[1n, head(x)]], 0n, x, wk);
  }
}

/** True for a `recv-match` timeout pattern `(:after ms ...)`. */
export function xaeMresAftP(pat: unknown): unknown {
  return (
    pairp(pat) &&
    (
      symbolp(head(pat)) &&
      (
        al_bool((!(head(pat) === null))) &&
        (al_equal(stringDowncase(al_str(head(pat))), ":after") && pairp(tail(pat)))
      )
    )
  );
}

/**
 * Work items for one clause (mode 0 `cond`: every element; 1 `case`: keys stay; 2 `match` and 3 `recv-match`: the
 * pattern stays and its names scope the arm, a `(:after ms)` timeout resolves in the outer scope).
 */
export function xaeMresCl(cl: unknown, sc: unknown, mode: unknown, wk: unknown): unknown {
  if ((xaeMresLen(cl) < 1n)) {
    return cons([1n, cl], wk);
  } else if ((mode === 0n)) {
    return cons([5n, cl, sc], wk);
  } else if ((mode === 1n)) {
    return cons([1n, head(cl)], xaeMresXs(tail(cl), sc, cons([2n, xaeMresLen(cl), null], wk)));
  } else if (((mode === 3n) && al_truthy(xaeMresAftP(head(cl))))) {
    return cons(
      [1n, caar(cl)],
      cons(
        [0n, head(tail(head(cl))), sc],
        cons(
          [1n, tail(tail(head(cl)))],
          cons([4n], cons([4n], xaeMresXs(tail(cl), sc, cons([2n, xaeMresLen(cl), null], wk))))
        )
      )
    );
  } else {
    return cons(
      [1n, head(cl)],
      xaeMresXs(tail(cl), xaeMacClausePatLex(head(cl), sc), cons([2n, xaeMresLen(cl), null], wk))
    );
  }
}

/** Work items for the clauses (reversed in `rcls`), one value each, on top of `wk`. */
export function xaeMresClr(rcls: unknown, sc: unknown, mode: unknown, wk: unknown): unknown {
  if ((rcls === null)) {
    return wk;
  } else {
    return xaeMresClr(tail(rcls), sc, mode, xaeMresCl(head(rcls), sc, mode, wk));
  }
}

/** Work items resolving a proper list headed by the symbol named `hn`. */
export function xaeMresForm(x: unknown, hn: unknown, sc: unknown, wk: unknown): unknown {
  if (al_truthy(xaeMresOpqP(hn))) {
    return cons([1n, x], wk);
  } else if (al_equal(hn, "quasiquote")) {
    if ((xaeMresLen(x) === 2n)) {
      return cons([1n, head(x)], cons([3n, head(tail(x)), 0n, sc], cons([2n, 2n, null], wk)));
    } else {
      return cons([1n, x], wk);
    }
  } else if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let"))) {
    return xaeMresLet(x, al_equal(hn, "let*"), sc, wk);
  } else if (al_equal(hn, "lambda")) {
    return xaeMresLam(x, sc, wk);
  } else if ((al_equal(hn, "bind") || al_equal(hn, "mv-let"))) {
    if ((xaeMresLen(x) >= 3n)) {
      return cons(
        [1n, head(x)],
        cons(
          [1n, head(tail(x))],
          cons(
            [0n, nth(2n, x), sc],
            xaeMresXs(tail(tail(tail(x))), xaeMacBindPs(head(tail(x)), sc), cons([2n, xaeMresLen(x), null], wk))
          )
        )
      );
    } else {
      return cons([1n, x], wk);
    }
  } else if ((al_equal(hn, "def") ||
    al_equal(hn, "defun") ||
    al_equal(hn, "def-") ||
    al_equal(hn, "defun-local"))) {
    return xaeMresDef(x, sc, wk);
  } else if (al_equal(hn, "cond")) {
    return cons([1n, head(x)], xaeMresClr(reverse(tail(x)), sc, 0n, cons([2n, xaeMresLen(x), null], wk)));
  } else if ((al_equal(hn, "case") || al_equal(hn, "match"))) {
    if ((xaeMresLen(x) >= 2n)) {
      return cons(
        [1n, head(x)],
        cons(
          [0n, head(tail(x)), sc],
          xaeMresClr(reverse(tail(tail(x))), sc, (al_equal(hn, "case") ? 1n : 2n), cons([2n, xaeMresLen(x), null], wk))
        )
      );
    } else {
      return cons([1n, x], wk);
    }
  } else if (al_equal(hn, "recv-match")) {
    return cons([1n, head(x)], xaeMresClr(reverse(tail(x)), sc, 3n, cons([2n, xaeMresLen(x), null], wk)));
  } else if (al_truthy(xaeMresSpfP(hn))) {
    return cons([6n, x, sc], wk);
  } else {
    return cons([5n, x, sc], wk);
  }
}

/** Work items resolving one expression `x` in scope `sc`. */
export function xaeMresEx(x: unknown, sc: unknown, m: unknown, cands: unknown, wk: unknown): unknown {
  if (symbolp(x)) {
    return cons([1n, xaeMresSym(x, sc, m, cands)], wk);
  } else if (((!pairp(x)) || (xaeMresLen(x) < 0n))) {
    return cons([1n, x], wk);
  } else if (((head(x) === null) || (!symbolp(head(x))))) {
    return cons([5n, x, sc], wk);
  } else {
    return xaeMresForm(x, stringDowncase(al_str(head(x))), sc, wk);
  }
}

/** Work items walking quasiquote template `q` at nesting depth `d`: only the expressions of depth-0 unquote holes resolve. */
export function xaeMresQq(q: unknown, d: unknown, sc: unknown, wk: unknown): unknown {
  if ((!pairp(q))) {
    return cons([1n, q], wk);
  } else {
    const hd = head(q);
    const hn = ((symbolp(hd) && (!(hd === null))) ? stringDowncase(al_str(hd)) : "");
    const one = (pairp(tail(q)) && al_bool((tail(tail(q)) === null)));
    if ((al_truthy(one) && (al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing")))) {
      return cons(
        [1n, hd],
        cons(
          ((d === 0n) ? [0n, head(tail(q)), sc] : [3n, head(tail(q)), al_wrap((d - 1n)), sc]),
          cons([2n, 2n, null], wk)
        )
      );
    } else if ((al_truthy(one) && al_equal(hn, "quasiquote"))) {
      return cons([1n, hd], cons([3n, head(tail(q)), al_wrap((d + 1n)), sc], cons([2n, 2n, null], wk)));
    } else {
      return cons([3n, hd, d, sc], cons([3n, tail(q), d, sc], cons([4n], wk)));
    }
  }
}

/**
 * Work-stack resolver (no native recursion over the output): item kinds 0 resolve an expression, 1 push a value,
 * 2 build a list from the top n values, 3 walk a quasiquote template, 4 cons the top two values, 5 resolve every
 * element of a list, 6 keep a list's head and resolve the rest. Returns the last value left.
 */
export function xaeMresRun(wk: unknown, vs: unknown, m: unknown, cands: unknown): unknown {
  if ((wk === null)) {
    return head(vs);
  } else {
    const it = head(wk);
    const rem = tail(wk);
    const k = head(it);
    if ((k === 0n)) {
      return xaeMresRun(xaeMresEx(head(tail(it)), nth(2n, it), m, cands, rem), vs, m, cands);
    } else if ((k === 1n)) {
      return xaeMresRun(rem, cons(head(tail(it)), vs), m, cands);
    } else if ((k === 2n)) {
      return xaeMresRun(rem, xaeMresPop(head(tail(it)), vs, nth(2n, it)), m, cands);
    } else if ((k === 3n)) {
      return xaeMresRun(xaeMresQq(head(tail(it)), nth(2n, it), nth(3n, it), rem), vs, m, cands);
    } else if ((k === 4n)) {
      return xaeMresRun(rem, cons(cons(head(tail(vs)), head(vs)), tail(tail(vs))), m, cands);
    } else if ((k === 5n)) {
      return xaeMresRun(xaeMresXs(head(tail(it)), nth(2n, it), cons([2n, xaeMresLen(head(tail(it))), null], rem)), vs, m, cands);
    } else {
      return xaeMresRun(cons(
        [1n, head(head(tail(it)))],
        xaeMresXs(tail(head(tail(it))), nth(2n, it), cons([2n, xaeMresLen(head(tail(it))), null], rem))
      ), vs, m, cands);
    }
  }
}

/** Collects lowercase symbol names from a top-level import's :only list without raising on malformed input. */
export function xaeModImpOnlySet(syms: unknown, acc: unknown): unknown {
  if ((syms === null)) {
    return cons(true, acc);
  } else if ((pairp(syms) && symbolp(head(syms)) && (!(head(syms) === null)))) {
    return xaeModImpOnlySet(tail(syms), mapPut(acc, stringDowncase(al_str(head(syms))), true));
  } else {
    return null;
  }
}

/** Parses top-level import options to detect unqualified imports (:as absent) and any :only filter without raising. */
export function xaeModImpUnqualOpts(opts: unknown, hasonly: unknown, onlyset: unknown): unknown {
  if ((opts === null)) {
    return [true, hasonly, onlyset];
  } else if ((!symbolp(head(opts)))) {
    return null;
  } else {
    const ks = stringDowncase(al_str(head(opts)));
    if (al_equal(ks, ":as")) {
      return null;
    } else if (al_equal(ks, ":only")) {
      if ((al_truthy(hasonly) || (!pairp(tail(opts))) || (!al_truthy(xaeProperListP(head(tail(opts))))))) {
        return null;
      } else {
        const os = xaeModImpOnlySet(head(tail(opts)), new Map());
        if ((os === null)) {
          return null;
        } else {
          return xaeModImpUnqualOpts(tail(tail(opts)), true, tail(os));
        }
      }
    } else {
      return null;
    }
  }
}

/** Adds unqualified-imported exported type arities from one module into the top-level type map for struct parsing. */
export function xaeModImpAddTypes(ks: unknown, expmap: unknown, typmap: unknown, hasonly: unknown, onlyset: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    if ((expmap.has(k) && ((hasonly === null) || onlyset.has(k)))) {
      const ar0 = (typmap.get(k) ?? null);
      const ar = (numberp(ar0) ? ar0 : 0n);
      return xaeModImpAddTypes(tail(ks), expmap, typmap, hasonly, onlyset, mapPut(acc, k, ar));
    } else {
      return xaeModImpAddTypes(tail(ks), expmap, typmap, hasonly, onlyset, acc);
    }
  }
}

/** Extends top-level type arities with exported types brought into scope by an unqualified top-level (import ...). */
export function xaeModImpTypesStep(impform: unknown, modmap: unknown, typs: unknown): unknown {
  if (((!al_truthy(xaeProperListP(impform))) ||
    (!pairp(tail(impform))) ||
    (!symbolp(head(tail(impform)))))) {
    return typs;
  } else {
    const mrec = (modmap.get(stringDowncase(al_str(head(tail(impform))))) ?? null);
    if ((mrec === null)) {
      return typs;
    } else {
      const opts = xaeModImpUnqualOpts(tail(tail(impform)), null, new Map());
      if ((opts === null)) {
        return typs;
      } else {
        const typmap = al_at(mrec, 2n);
        return xaeModImpAddTypes(mapKeys(typmap), al_at(mrec, 0n), typmap, al_at(opts, 1n), al_at(opts, 2n), typs);
      }
    }
  }
}

/**
 * Adds the names a top-level struct/data/type/trait declaration defines (type or trait name, constructor, predicate,
 * accessors, updaters) to the top-level definition set, tracking unqualified imported types in source order so
 * single-field structs referencing imported types parse accurately before collision checks.
 */
export function xaeModTopDeclDefs(forms: unknown, modmap: unknown, toptypes: unknown, defs: unknown): unknown {
  if ((forms === null)) {
    return defs;
  } else {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)) && pairp(tail(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if (al_equal(hn, "import")) {
        return xaeModTopDeclDefs(tail(forms), modmap, xaeModImpTypesStep(f, modmap, toptypes), defs);
      } else if ((al_equal(hn, "struct") || al_equal(hn, "defstruct"))) {
        const hinfo = xaeParseTypeHdr(head(tail(f)), "Struct error");
        const sname = al_at(hinfo, 0n);
        const d0 = mapPut(mapPut(mapPut(defs, sname, true), ("make-" + sname), true), (sname + "-p"), true);
        const d1 = (
          al_truthy(xaeProperListP(f))
            ? (() => {
              const fields = xaeModRawStructFields(tail(tail(f)), xaeTparamSet(al_at(hinfo, 2n), new Map()), toptypes);
              if (al_truthy(xaeProperListP(fields))) {
                return xaeModAddStructDefs(sname, fields, d0);
              } else {
                return d0;
              }
            })()
            : d0
        );
        return xaeModTopDeclDefs(tail(forms), modmap, toptypes, d1);
      } else if (al_equal(hn, "data")) {
        const tname = al_at(xaeParseTypeHdr(head(tail(f)), "Data error"), 0n);
        return xaeModTopDeclDefs(tail(forms), modmap, toptypes, mapPut(mapPut(defs, tname, true), (tname + "-p"), true));
      } else if (al_equal(hn, "type")) {
        const aname = al_at(xaeParseTypeAliasHdr(head(tail(f))), 0n);
        return xaeModTopDeclDefs(tail(forms), modmap, toptypes, mapPut(defs, aname, true));
      } else if ((al_equal(hn, "trait") &&
        pairp(head(tail(f))) &&
        symbolp(head(head(tail(f)))) &&
        (!(head(head(tail(f))) === null)))) {
        return xaeModTopDeclDefs(tail(forms), modmap, toptypes, mapPut(defs, stringDowncase(al_str(head(head(tail(f))))), true));
      } else {
        return xaeModTopDeclDefs(tail(forms), modmap, toptypes, defs);
      }
    } else {
      return xaeModTopDeclDefs(tail(forms), modmap, toptypes, defs);
    }
  }
}

/**
 * Runs module collection, rewriting, and privacy/auth map construction, returning
 * `#(rewritten-forms privmap top-unqual authcounts modmap)`.
 */
export function xaeExpandModulesWithPrivsU(forms: unknown): unknown {
  const outerTypes = xaeModPrescanTypes(forms, new Map());
  const modExptyps = xaeModPrescanModExptyps(forms, new Map());
  const col = xaeModCollectLoop(outerTypes, modExptyps, forms, new Map(), new Map(), new Map(), new Map());
  const modmap = al_at(col, 0n);
  const privmap = xaeModBuildPrivmapLoop(mapKeys(modmap), modmap, new Map());
  const topdefs = xaeModTopDeclDefs(forms, modmap, al_at(col, 2n), al_at(col, 1n));
  const topmfl = ((al_len(modmap) === 0n) ? cons(new Map(), null) : xaeMflModule(forms));
  const env0 = [
    null,
    topdefs,
    al_at(col, 2n),
    al_at(col, 3n),
    new Map(),
    new Map(),
    modmap,
    null,
    tail(topmfl),
    head(topmfl),
    new Map(),
    new Map(),
    outerTypes
  ];
  const rwp = xaeModRwTopListU(outerTypes, forms, env0, null, null);
  const authcounts = ((al_len(modmap) === 0n) ? new Map() : xaeModBuildAuthcounts(head(rwp), new Map()));
  return [head(rwp), privmap, tail(rwp), authcounts, modmap];
}

/** Pass 1 of type prescanning: indexes struct, data, and type alias arities/bodies while rejecting alias name collisions. */
export function xaePrescanCollectLoop(forms: unknown, smap: unknown, sdSeen: unknown, alSeen: unknown, alNames: unknown): unknown {
  if ((forms === null)) {
    return cons(smap, reverse(alNames));
  } else {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)) && pairp(tail(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if ((al_equal(hn, "progn") && al_truthy(xaeProperListP(f)))) {
        return xaePrescanCollectLoop(append(tail(f), tail(forms)), smap, sdSeen, alSeen, alNames);
      } else if ((al_equal(hn, "struct") || al_equal(hn, "defstruct") || al_equal(hn, "data"))) {
        const hdr = head(tail(f));
        if ((symbolp(hdr) && (!(hdr === null)))) {
          const nm = stringDowncase(al_str(hdr));
          if (alSeen.has(nm)) {
            return xaeRaise(("Type error: duplicate type definition " + nm));
          } else {
            return xaePrescanCollectLoop(tail(forms), xaeT21aPrescanCarrier(f, nm, null, mapPut(smap, stringToSymbol(("__typ_decl:" + nm)), 0n)), mapPut(sdSeen, nm, true), alSeen, alNames);
          }
        } else if ((pairp(hdr) &&
          symbolp(head(hdr)) &&
          (!(head(hdr) === null)) &&
          (xaeProperListLenLoop(tail(hdr), 0n) > 0n))) {
          const nm = stringDowncase(al_str(head(hdr)));
          const ar = xaeProperListLenLoop(tail(hdr), 0n);
          const tps = xaeCollectSymStrs(tail(hdr), null);
          if (alSeen.has(nm)) {
            return xaeRaise(("Type error: duplicate type definition " + nm));
          } else {
            return xaePrescanCollectLoop(tail(forms), xaeT21aPrescanCarrier(
              f,
              nm,
              reverse(tps),
              xaeSmapAddAllTparams(
                mapPut(mapPut(smap, stringToSymbol(("__typ_decl:" + nm)), ar), stringToSymbol(("__typ_params:" + nm)), reverse(tps)),
                tps
              )
            ), mapPut(sdSeen, nm, true), alSeen, alNames);
          }
        } else {
          return xaePrescanCollectLoop(tail(forms), smap, sdSeen, alSeen, alNames);
        }
      } else if (al_equal(hn, "type")) {
        if ((!(xaeProperListLenLoop(f, 0n) === 3n))) {
          return xaeRaise("Type error: malformed type alias (expected (type Name Target) or (type (Name T ...) Target))");
        } else {
          const hinfo = xaeParseTypeAliasHdr(head(tail(f)));
          const nm = al_at(hinfo, 0n);
          const ar = al_at(hinfo, 1n);
          const tps = al_at(hinfo, 2n);
          const rhs = nth(2n, f);
          if (alSeen.has(nm)) {
            return xaeRaise(("Type error: duplicate type alias " + nm));
          } else if (sdSeen.has(nm)) {
            return xaeRaise(("Type error: duplicate type definition " + nm));
          } else {
            const sm1 = mapPut(mapPut(mapPut(mapPut(smap, sym("__xae_has_alias"), true), stringToSymbol(("__typ_decl:" + nm)), ar), stringToSymbol(("__typ_params:" + nm)), tps), stringToSymbol(("__typ_alias:" + nm)), [tps, rhs]);
            return xaePrescanCollectLoop(tail(forms), sm1, sdSeen, mapPut(alSeen, nm, true), cons(nm, alNames));
          }
        }
      } else {
        return xaePrescanCollectLoop(tail(forms), smap, sdSeen, alSeen, alNames);
      }
    } else {
      return xaePrescanCollectLoop(tail(forms), smap, sdSeen, alSeen, alNames);
    }
  }
}

/** Pass 2 of type prescanning: validates every collected type alias RHS for boundness, arities, and expanded validity. */
export function xaePrescanValidateAliases(alNames: unknown, smap: unknown): unknown {
  if ((alNames === null)) {
    return true;
  } else {
    const arec = xaeLookupAlias(head(alNames), smap);
    if ((!(arec === null))) {
      xaeValidateAndExpandRetType(
        al_at(arec, 1n),
        smap,
        xaeTparamSet(al_at(arec, 0n), new Map()),
        xaeTparamSet(al_at(arec, 0n), new Map())
      );
    } else {
      true;
    }
    return xaePrescanValidateAliases(tail(alNames), smap);
  }
}

/** Lenient type prescan for intermediate macro-expansion waves where macro-emitted types may not yet be expanded. */
export function xaePrescanTypeDeclsSoft(forms: unknown, smap: unknown): unknown {
  const res = (() => {
    try {
      return cons(xaeOkSentinel, head(xaePrescanCollectLoop(forms, smap, new Map(), new Map(), null)));
    } catch (_rv) {
      return _rv;
    }
  })();
  if ((pairp(res) && al_eq(head(res), xaeOkSentinel))) {
    return tail(res);
  } else {
    return smap;
  }
}

/** Pre-populates struct, data, and type alias declarations into smap and verifies alias acyclicity and well-formedness. */
export function xaePrescanTypeDeclsLoop(forms: unknown, smap: unknown): unknown {
  const res = xaePrescanCollectLoop(forms, smap, new Map(), new Map(), null);
  const sm1 = head(res);
  const alNames = tail(res);
  if ((!(alNames === null))) {
    xaeAliasCheckAll(alNames, new Map(), sm1);
    xaePrescanValidateAliases(alNames, sm1);
  } else {
    true;
  }
  return xaeT21aFinalizePrescan(reverse(al_map_get_or(sm1, sym("__nt_names"), null)), sm1);
}

