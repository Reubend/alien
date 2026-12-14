// [Alien pure view (js) | 220 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s) => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x) => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x) => (x ? true : null); // Alien predicates return true or null (nil)
const al_or = (a, b) => (al_truthy(a) ? a : b()); // Alien `or`: first non-nil operand
const al_eq = (a, b) => (a === b ? true : null); // eq: identity (numbers by value; returns true or null)
function al_equal(a, b) { // equal: structural (NaN != NaN even in shared containers); returns true or null
  if (a === null || typeof a !== "object") return a === b ? true : null;
  if (b === null || typeof b !== "object") return null;
  if (Array.isArray(a) !== Array.isArray(b)) return null;
  if (a instanceof Map && b instanceof Map) return (a.size === b.size && [...a].every(([k, v]) => b.has(k) && al_equal(k, k) === true && al_equal(v, b.get(k)) === true)) ? true : null;
  if (a.constructor !== b.constructor) return null;
  const ka = Object.keys(a), kb = Object.keys(b);
  return (ka.length === kb.length && ka.every((k) => Object.prototype.hasOwnProperty.call(b, k) && al_equal(a[k], b[k]) === true)) ? true : null;
}
function al_bytes(s) { // UTF-8 bytes of a string; a lone surrogate U+DC80..U+DCFF stands for the raw byte 0x80..0xFF
  const out = [];
  for (const ch of s) {
    const c = ch.codePointAt(0);
    if (c >= 0xDC80 && c <= 0xDCFF) out.push(c - 0xDC00);
    else for (const b of new TextEncoder().encode(ch)) out.push(b);
  }
  return Uint8Array.from(out);
}
function al_idx(i) { // integer index (BigInt) -> JS Number for array/string access; a float index is an error as in Alien
  if (typeof i !== "bigint") throw new TypeError("index must be an integer");
  return Number(i);
}
function al_at(v, i) { // at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
  if (v === null) return null;
  const b = typeof v === "string" ? al_bytes(v) : v; // strings are byte strings (UTF-8)
  const k = i < 0 ? b.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= b.length) throw new Error("Index out of bounds");
  return (b instanceof Uint8Array || b instanceof Int32Array) ? BigInt(b[k]) : b[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_len(v) { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
function al_sub(s, i, j) { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
}
function al_map_get_or(m, k, d) { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Rejects special forms and declarations from being used as thread-last (`->>`) pipeline steps. */
function xalThreadBadHeadP(hn) {
  return (
    al_equal(hn, "quote") ||
    (
      al_equal(hn, "__xa_vec_lit") ||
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
                  al_equal(hn, "if-some") ||
                  (
                    al_equal(hn, "when-some") ||
                    (
                      al_equal(hn, "if-match") ||
                      (
                        al_equal(hn, "when-match") ||
                        (
                          al_equal(hn, "pack-dyn") ||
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
                                                      al_equal(hn, "struct") ||
                                                      (
                                                        al_equal(hn, "defstruct") ||
                                                        (
                                                          al_equal(hn, "newtype") ||
                                                          (
                                                            al_equal(hn, "data") ||
                                                            (
                                                              al_equal(hn, "module") ||
                                                              (
                                                                al_equal(hn, "import") ||
                                                                (
                                                                  al_equal(hn, "export") ||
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
                                                                                        al_equal(hn, "quasiquote") ||
                                                                                        (
                                                                                          al_equal(hn, "unquote") ||
                                                                                          (
                                                                                            al_equal(hn, "unquote-splicing") ||
                                                                                            (al_equal(hn, "defmacro") || (al_equal(hn, "nil") || al_equal(hn, "t")))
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

/** Fast scan checking whether any form in the program mentions the `->>` threading macro. */
function xalHasThreadLoop(stk) {
  if ((stk === null)) {
    return null;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if (al_eq(e, sym("->>"))) {
      return true;
    } else if (pairp(e)) {
      return xalHasThreadLoop(cons(head(e), cons(tail(e), rem)));
    } else {
      return xalHasThreadLoop(rem);
    }
  }
}

/** Collects every symbol appearing in the program so fresh `->>` temp bindings (`__th_N`) cannot capture user vars. */
function xalThreadUsedLoop(stk, used) {
  if ((stk === null)) {
    return used;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if (symbolp(e)) {
      return xalThreadUsedLoop(rem, mapPut(used, stringDowncase(al_str(e)), true));
    } else if (pairp(e)) {
      return xalThreadUsedLoop(cons(head(e), cons(tail(e), rem)), used);
    } else {
      return xalThreadUsedLoop(rem, used);
    }
  }
}

/** Allocates the next hygienic `__th_N` temporary symbol not present in the program's used-symbol set. */
function xalThreadFresh(n, used) {
  const nm = ("__th_" + al_str(n));
  if (used.has(nm)) {
    return xalThreadFresh(al_wrap((n + 1n)), used);
  } else {
    return [stringToSymbol(nm), al_wrap((n + 1n)), mapPut(used, nm, true)];
  }
}

/** Appends the threaded temporary symbol as the last argument of one `->>` step (bare fn or call list). */
function xalThreadApplyStep(st, tsym) {
  if (symbolp(st)) {
    if (((st === null) || al_eq(st, true) || al_truthy(xalThreadBadHeadP(stringDowncase(al_str(st)))))) {
      return cons(null, ("Invalid ->> step: " + formatSexp(st)));
    } else {
      return cons(true, [st, tsym]);
    }
  } else if ((pairp(st) && al_truthy(xalProperListP(st)))) {
    const shd = head(st);
    if ((pairp(shd) ||
      (symbolp(shd) &&
        (!(shd === null)) &&
        (!(al_eq(shd, true))) &&
        (!al_truthy(xalThreadBadHeadP(stringDowncase(al_str(shd)))))))) {
      return cons(true, append(st, [tsym]));
    } else {
      return cons(null, ("Invalid ->> step: " + formatSexp(st)));
    }
  } else {
    return cons(null, ("Invalid ->> step: " + formatSexp(st)));
  }
}

/** Lowers a multi-step `->>` pipeline into a hygienic `let*` chain matching the compiler's `->>` expansion. */
function xalThreadBuildLetstar(steps, prevSym, n, used, acc) {
  const ar = xalThreadApplyStep(head(steps), prevSym);
  if ((head(ar) === null)) {
    return [null, tail(ar), n, used];
  } else if ((tail(steps) === null)) {
    return [true, [sym("let*"), reverse(acc), tail(ar)], n, used];
  } else {
    const [nsym, n1, u1] = xalThreadFresh(n, used);
    return xalThreadBuildLetstar(tail(steps), nsym, n1, u1, cons([nsym, tail(ar)], acc));
  }
}

/** Expands `->>` forms across a list of argument or body expressions while threading the hygiene counter. */
function xalThreadExpandList(xs, n, used, acc) {
  if ((xs === null)) {
    return [true, reverse(acc), n, used];
  } else {
    const [ok, v, n1, u1] = xalThreadExpandExpr(head(xs), n, used);
    if ((ok === null)) {
      return [null, v, n1, u1];
    } else {
      return xalThreadExpandList(tail(xs), n1, u1, cons(v, acc));
    }
  }
}

/** Expands `->>` forms inside `let`/`let*`/`par-let` initializer expressions. */
function xalThreadExpandBnds(bnds, n, used, acc) {
  if ((bnds === null)) {
    return [true, reverse(acc), n, used];
  } else {
    const b = head(bnds);
    if ((pairp(b) && al_truthy(xalProperListP(b)) && (xalProperListLen(b) === 2n))) {
      const [ok, rv, n1, u1] = xalThreadExpandExpr(head(tail(b)), n, used);
      if ((ok === null)) {
        return [null, rv, n1, u1];
      } else {
        return xalThreadExpandBnds(tail(bnds), n1, u1, cons([head(b), rv], acc));
      }
    } else {
      return xalThreadExpandBnds(tail(bnds), n, used, cons(b, acc));
    }
  }
}

/** Expands `->>` forms across all test and body expressions of `cond` clauses. */
function xalThreadExpandCond(cls, n, used, acc) {
  if ((cls === null)) {
    return [true, reverse(acc), n, used];
  } else {
    const cl = head(cls);
    if ((pairp(cl) && al_truthy(xalProperListP(cl)))) {
      const [ok, cl2, n1, u1] = xalThreadExpandList(cl, n, used, null);
      if ((ok === null)) {
        return [null, cl2, n1, u1];
      } else {
        return xalThreadExpandCond(tail(cls), n1, u1, cons(cl2, acc));
      }
    } else {
      return xalThreadExpandCond(tail(cls), n, used, cons(cl, acc));
    }
  }
}

/** Expands `->>` forms inside `case` clause bodies without altering datum key lists. */
function xalThreadExpandCase(cls, n, used, acc) {
  if ((cls === null)) {
    return [true, reverse(acc), n, used];
  } else {
    const cl = head(cls);
    if ((pairp(cl) && al_truthy(xalProperListP(cl)))) {
      const [ok, b2, n1, u1] = xalThreadExpandList(tail(cl), n, used, null);
      if ((ok === null)) {
        return [null, b2, n1, u1];
      } else {
        return xalThreadExpandCase(tail(cls), n1, u1, cons(cons(head(cl), b2), acc));
      }
    } else {
      return xalThreadExpandCase(tail(cls), n, used, cons(cl, acc));
    }
  }
}

/** Expands `->>` forms inside `match` `:when` guards and arm bodies while leaving patterns intact. */
function xalThreadExpandMatch(cls, n, used, acc) {
  if ((cls === null)) {
    return [true, reverse(acc), n, used];
  } else {
    const cl = head(cls);
    if ((pairp(cl) && al_truthy(xalProperListP(cl)) && pairp(tail(cl)))) {
      const pat = head(cl);
      const rest = tail(cl);
      if ((symbolp(head(rest)) &&
        al_equal(stringDowncase(al_str(head(rest))), ":when") &&
        pairp(tail(rest)) &&
        pairp(tail(tail(rest))))) {
        const [ok, g2, n1, u1] = xalThreadExpandExpr(head(tail(rest)), n, used);
        if ((ok === null)) {
          return [null, g2, n1, u1];
        } else {
          const [ok2, b2, n2, u2] = xalThreadExpandList(tail(tail(rest)), n1, u1, null);
          if ((ok2 === null)) {
            return [null, b2, n2, u2];
          } else {
            return xalThreadExpandMatch(tail(cls), n2, u2, cons(cons(pat, cons(head(rest), cons(g2, b2))), acc));
          }
        }
      } else {
        const [ok, b2, n1, u1] = xalThreadExpandList(rest, n, used, null);
        if ((ok === null)) {
          return [null, b2, n1, u1];
        } else {
          return xalThreadExpandMatch(tail(cls), n1, u1, cons(cons(pat, b2), acc));
        }
      }
    } else {
      return xalThreadExpandMatch(tail(cls), n, used, cons(cl, acc));
    }
  }
}

/** Recursively expands every `->>` expression into hygienic `let*` chains while skipping quoted datums. */
function xalThreadExpandExpr(expr, n, used) {
  if ((!pairp(expr))) {
    return [true, expr, n, used];
  } else if ((!al_truthy(xalProperListP(expr)))) {
    if ((symbolp(head(expr)) && al_equal(stringDowncase(al_str(head(expr))), "->>"))) {
      return [null, "Malformed ->>: improper argument list", n, used];
    } else {
      return [true, expr, n, used];
    }
  } else {
    const hd = head(expr);
    const args = tail(expr);
    if ((!symbolp(hd))) {
      return xalThreadExpandList(expr, n, used, null);
    } else {
      const hn = stringDowncase(al_str(hd));
      if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
        return [true, expr, n, used];
      } else if (al_equal(hn, "->>")) {
        if ((args === null)) {
          return [null, "Syntax error: ->> requires at least 1 argument", n, used];
        } else if ((tail(args) === null)) {
          return xalThreadExpandExpr(head(args), n, used);
        } else {
          const [tsym, n1, u1] = xalThreadFresh(n, used);
          const [ok, built, n2, u2] = xalThreadBuildLetstar(tail(args), tsym, n1, u1, [[tsym, head(args)]]);
          if ((ok === null)) {
            return [null, built, n2, u2];
          } else {
            return xalThreadExpandExpr(built, n2, u2);
          }
        }
      } else if (((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
        pairp(args) &&
        al_truthy(xalProperListP(head(args))))) {
        const [ok, b2, n1, u1] = xalThreadExpandBnds(head(args), n, used, null);
        if ((ok === null)) {
          return [null, b2, n1, u1];
        } else {
          const [ok2, bd2, n2, u2] = xalThreadExpandList(tail(args), n1, u1, null);
          if ((ok2 === null)) {
            return [null, bd2, n2, u2];
          } else {
            return [true, cons(hd, cons(b2, bd2)), n2, u2];
          }
        }
      } else if (((al_equal(hn, "mv-let") || al_equal(hn, "bind")) && pairp(args) && pairp(tail(args)))) {
        const [ok, p2, n1, u1] = xalThreadExpandExpr(head(tail(args)), n, used);
        if ((ok === null)) {
          return [null, p2, n1, u1];
        } else {
          const [ok2, bd2, n2, u2] = xalThreadExpandList(tail(tail(args)), n1, u1, null);
          if ((ok2 === null)) {
            return [null, bd2, n2, u2];
          } else {
            return [true, cons(hd, cons(head(args), cons(p2, bd2))), n2, u2];
          }
        }
      } else if ((al_equal(hn, "lambda") && pairp(args))) {
        const rest = tail(args);
        if ((pairp(rest) &&
          al_truthy(xalArrowSymP(head(rest))) &&
          pairp(tail(rest)) &&
          pairp(tail(tail(rest))))) {
          const [ok, bd2, n1, u1] = xalThreadExpandList(tail(tail(rest)), n, used, null);
          if ((ok === null)) {
            return [null, bd2, n1, u1];
          } else {
            return [true, cons(hd, cons(head(args), cons(head(rest), cons(head(tail(rest)), bd2)))), n1, u1];
          }
        } else {
          const [ok, bd2, n1, u1] = xalThreadExpandList(rest, n, used, null);
          if ((ok === null)) {
            return [null, bd2, n1, u1];
          } else {
            return [true, cons(hd, cons(head(args), bd2)), n1, u1];
          }
        }
      } else if (al_equal(hn, "cond")) {
        const [ok, c2, n1, u1] = xalThreadExpandCond(args, n, used, null);
        if ((ok === null)) {
          return [null, c2, n1, u1];
        } else {
          return [true, cons(hd, c2), n1, u1];
        }
      } else if ((al_equal(hn, "case") && pairp(args))) {
        const [ok, k2, n1, u1] = xalThreadExpandExpr(head(args), n, used);
        if ((ok === null)) {
          return [null, k2, n1, u1];
        } else {
          const [ok2, c2, n2, u2] = xalThreadExpandCase(tail(args), n1, u1, null);
          if ((ok2 === null)) {
            return [null, c2, n2, u2];
          } else {
            return [true, cons(hd, cons(k2, c2)), n2, u2];
          }
        }
      } else if ((al_equal(hn, "match") && pairp(args))) {
        const [ok, s2, n1, u1] = xalThreadExpandExpr(head(args), n, used);
        if ((ok === null)) {
          return [null, s2, n1, u1];
        } else {
          const [ok2, c2, n2, u2] = xalThreadExpandMatch(tail(args), n1, u1, null);
          if ((ok2 === null)) {
            return [null, c2, n2, u2];
          } else {
            return [true, cons(hd, cons(s2, c2)), n2, u2];
          }
        }
      } else {
        const [ok, a2, n1, u1] = xalThreadExpandList(args, n, used, null);
        if ((ok === null)) {
          return [null, a2, n1, u1];
        } else {
          return [true, cons(hd, a2), n1, u1];
        }
      }
    }
  }
}

/** Expands `->>` forms appearing inside parameter refinement predicates `(x ty pred)`. */
function xalThreadExpandParams(ps, n, used, acc) {
  if ((ps === null)) {
    return [true, reverse(acc), n, used];
  } else {
    const p = head(ps);
    if ((pairp(p) && al_truthy(xalProperListP(p)) && (xalProperListLen(p) === 3n))) {
      const [ok, pr2, n1, u1] = xalThreadExpandExpr(nth(2n, p), n, used);
      if ((ok === null)) {
        return [null, pr2, n1, u1];
      } else {
        return xalThreadExpandParams(tail(ps), n1, u1, cons([head(p), head(tail(p)), pr2], acc));
      }
    } else {
      return xalThreadExpandParams(tail(ps), n, used, cons(p, acc));
    }
  }
}

/** Expands `->>` forms across a function's return refinement, contracts, and body after its parameter list. */
function xalThreadExpandRest(rest, n, used) {
  if ((pairp(rest) &&
    symbolp(head(rest)) &&
    al_equal(stringDowncase(al_str(head(rest))), "->") &&
    pairp(tail(rest)) &&
    pairp(tail(tail(rest))))) {
    const rt = head(tail(rest));
    const after = tail(tail(rest));
    const [ok, rt2, n1, u1] = (
  (pairp(rt) &&
    al_truthy(xalProperListP(rt)) &&
    (xalProperListLen(rt) === 2n) &&
    pairp(head(tail(rt))))
    ? (() => {
      const [okp, pr2, np, up] = xalThreadExpandExpr(head(tail(rt)), n, used);
      if ((okp === null)) {
        return [null, pr2, np, up];
      } else {
        return [true, [head(rt), pr2], np, up];
      }
    })()
    : [true, rt, n, used]
);
    if ((ok === null)) {
      return [null, rt2, n1, u1];
    } else if ((pairp(after) && al_truthy(xalCapFormP(head(after))) && pairp(tail(after)))) {
      const [ok2, b2, n2, u2] = xalThreadExpandList(tail(after), n1, u1, null);
      if ((ok2 === null)) {
        return [null, b2, n2, u2];
      } else {
        return [true, cons(head(rest), cons(rt2, cons(head(after), b2))), n2, u2];
      }
    } else {
      const [ok2, b2, n2, u2] = xalThreadExpandList(after, n1, u1, null);
      if ((ok2 === null)) {
        return [null, b2, n2, u2];
      } else {
        return [true, cons(head(rest), cons(rt2, b2)), n2, u2];
      }
    }
  } else if ((pairp(rest) && al_truthy(xalCapFormP(head(rest))) && pairp(tail(rest)))) {
    const [ok, b2, n1, u1] = xalThreadExpandList(tail(rest), n, used, null);
    if ((ok === null)) {
      return [null, b2, n1, u1];
    } else {
      return [true, cons(head(rest), b2), n1, u1];
    }
  } else {
    return xalThreadExpandList(rest, n, used, null);
  }
}

/** Expands `->>` across all top-level functions, laws, and expressions while leaving type declarations untouched. */
function xalThreadExpandTopLoop(forms, n, used, acc) {
  if ((forms === null)) {
    return cons(true, reverse(acc));
  } else {
    const f = head(forms);
    if ((pairp(f) && al_truthy(xalProperListP(f)) && symbolp(head(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if ((al_equal(hn, "struct") ||
        al_equal(hn, "defstruct") ||
        al_equal(hn, "data") ||
        al_equal(hn, "type") ||
        al_equal(hn, "export") ||
        al_equal(hn, "extern-c") ||
        al_equal(hn, "export-c"))) {
        return xalThreadExpandTopLoop(tail(forms), n, used, cons(f, acc));
      } else if (((al_equal(hn, "def") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun-local")) &&
        pairp(tail(f)) &&
        pairp(tail(tail(f))) &&
        al_truthy(xalProperListP(nth(2n, f))))) {
        const [ok, ps2, n1, u1] = xalThreadExpandParams(nth(2n, f), n, used, null);
        if ((ok === null)) {
          return cons(null, ps2);
        } else {
          const [ok2, r2, n2, u2] = xalThreadExpandRest(tail(tail(tail(f))), n1, u1);
          if ((ok2 === null)) {
            return cons(null, r2);
          } else {
            return xalThreadExpandTopLoop(tail(forms), n2, u2, cons(cons(head(f), cons(head(tail(f)), cons(ps2, r2))), acc));
          }
        }
      } else if (((al_equal(hn, "law") || al_equal(hn, "bidi-law") || al_equal(hn, "verify-theorem")) &&
        (xalProperListLen(f) >= 5n) &&
        symbolp(head(tail(f))) &&
        al_truthy(xalProperListP(nth(2n, f))))) {
        const [ok1, l2, n1, u1] = xalThreadExpandExpr(nth(3n, f), n, used);
        if ((ok1 === null)) {
          return cons(null, l2);
        } else {
          const [ok2, r2, n2, u2] = xalThreadExpandExpr(nth(4n, f), n1, u1);
          if ((ok2 === null)) {
            return cons(null, r2);
          } else {
            return xalThreadExpandTopLoop(tail(forms), n2, u2, cons(
              cons(
                head(f),
                cons(head(tail(f)), cons(nth(2n, f), cons(l2, cons(r2, tail(tail(tail(tail(tail(f)))))))))
              ),
              acc
            ));
          }
        }
      } else {
        const [ok, f2, n1, u1] = xalThreadExpandExpr(f, n, used);
        if ((ok === null)) {
          return cons(null, f2);
        } else {
          return xalThreadExpandTopLoop(tail(forms), n1, u1, cons(f2, acc));
        }
      }
    } else if ((pairp(f) && symbolp(head(f)) && al_equal(stringDowncase(al_str(head(f))), "->>"))) {
      return cons(null, "Malformed ->>: improper argument list");
    } else {
      return xalThreadExpandTopLoop(tail(forms), n, used, cons(f, acc));
    }
  }
}

/** Top-level `->>` expansion pass running after module flattening so extractor and compiler desugar identically. */
function xalExpandThreadForms(forms) {
  if ((!al_truthy(xalHasThreadLoop([forms])))) {
    return cons(true, forms);
  } else {
    const used = xalThreadUsedLoop([forms], new Map());
    return xalThreadExpandTopLoop(forms, 1n, used, null);
  }
}

/** Returns a 4-value failure tuple `(nil msg 0 0)` for `xal-translate-program`. */
function xalFailMv4(msg) {
  return [null, msg, 0n, 0n];
}

/** Tests whether a pattern contains an `or` sub-pattern outside quoted data. */
function xalPatHasOrP(pat) {
  if ((!pairp(pat))) {
    return null;
  } else if ((!al_truthy(xalProperListP(pat)))) {
    return null;
  } else if ((al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("__xa_vec_lit")))) {
    return null;
  } else if (al_eq(head(pat), sym("or"))) {
    return true;
  } else {
    return xalPatsHaveOrP(tail(pat));
  }
}

/** Tests whether any pattern in a list contains an `or` sub-pattern. */
function xalPatsHaveOrP(pats) {
  if ((!pairp(pats))) {
    return null;
  } else if (al_truthy(xalPatHasOrP(head(pats)))) {
    return true;
  } else {
    return xalPatsHaveOrP(tail(pats));
  }
}

/** Counts the or-free disjuncts of a pattern, saturating at 129 so huge products are never built. */
function xalPatDisjCount(pat) {
  if (((!pairp(pat)) ||
    (!al_truthy(xalProperListP(pat))) ||
    al_eq(head(pat), sym("quote")) ||
    al_eq(head(pat), sym("__xa_vec_lit")))) {
    return 1n;
  } else if (al_eq(head(pat), sym("or"))) {
    return xalPatDisjCountSum(tail(pat), 0n);
  } else {
    return xalPatDisjCountProd(tail(pat), 1n);
  }
}

/** Saturating sum of the disjunct counts of `or` alternatives. */
function xalPatDisjCountSum(alts, acc) {
  if ((acc > 128n)) {
    return 129n;
  } else if ((alts === null)) {
    return acc;
  } else {
    return xalPatDisjCountSum(tail(alts), al_wrap((acc + xalPatDisjCount(head(alts)))));
  }
}

/** Saturating product of the disjunct counts of compound-pattern arguments (0 when an argument is an empty `or`). */
function xalPatDisjCountProd(args, acc) {
  if ((acc === 0n)) {
    return 0n;
  } else if ((acc > 128n)) {
    return 129n;
  } else if ((args === null)) {
    return acc;
  } else {
    return xalPatDisjCountProd(tail(args), al_wrap((acc * xalPatDisjCount(head(args)))));
  }
}

/** Lists a pattern's or-free disjuncts, leftmost `or` varying slowest (the compiler's distribution order). */
function xalPatDisjuncts(pat) {
  if (((!pairp(pat)) ||
    (!al_truthy(xalProperListP(pat))) ||
    al_eq(head(pat), sym("quote")) ||
    al_eq(head(pat), sym("__xa_vec_lit")))) {
    return [pat];
  } else if (al_eq(head(pat), sym("or"))) {
    return xalPatDisjunctsAlts(tail(pat), null);
  } else {
    return xalConsEach(head(pat), xalPatCombos(tail(pat)));
  }
}

/** Concatenates the disjuncts of each `or` alternative in order. */
function xalPatDisjunctsAlts(alts, racc) {
  if ((alts === null)) {
    return reverse(racc);
  } else {
    return xalPatDisjunctsAlts(tail(alts), xalRevAppend(xalPatDisjuncts(head(alts)), racc));
  }
}

/** Cartesian product of the arguments' disjunct lists, leftmost argument varying slowest. */
function xalPatCombos(args) {
  if ((args === null)) {
    return [null];
  } else {
    const rest = xalPatCombos(tail(args));
    return xalPatCombosEach(xalPatDisjuncts(head(args)), rest, null);
  }
}

/** Prefixes every combination in `rest` with each disjunct of the current argument, in order. */
function xalPatCombosEach(ds, rest, racc) {
  if ((ds === null)) {
    return reverse(racc);
  } else {
    return xalPatCombosEach(tail(ds), rest, xalRevAppend(xalConsEach(head(ds), rest), racc));
  }
}

/** Conses `x` onto every list in `xss`. */
function xalConsEach(x, xss) {
  if ((xss === null)) {
    return null;
  } else {
    return cons(cons(x, head(xss)), xalConsEach(x, tail(xss)));
  }
}

/**
 * Normalizes one match clause pattern: bare `else` -> `_`; nested `or`s distributed (empty `or`s are left for the
 * validator to reject; more than 128 disjuncts fails closed like the compiler).
 */
function xalMnormPat(pat) {
  if ((symbolp(pat) && (!(pat === null)) && al_equal(stringDowncase(al_str(pat)), "else"))) {
    return cons(true, sym("_"));
  } else if ((!al_truthy(xalPatHasOrP(pat)))) {
    return cons(true, pat);
  } else {
    const n = xalPatDisjCount(pat);
    if ((n === 0n)) {
      return cons(true, pat);
    } else if ((n > 128n)) {
      return cons(null, "Match error: or-pattern expansion exceeds 128 branches");
    } else {
      const ds = xalPatDisjuncts(pat);
      return cons(true, ((tail(ds) === null) ? head(ds) : cons(sym("or"), ds)));
    }
  }
}

/** Normalizes the pattern of every clause in a `match`/`recv-match` clause list (non-pattern entries kept). */
function xalMnormClauses(cls, racc) {
  if ((cls === null)) {
    return cons(true, reverse(racc));
  } else if ((!pairp(cls))) {
    return cons(true, xalRevAppend(racc, cls));
  } else if ((!pairp(head(cls)))) {
    return xalMnormClauses(tail(cls), cons(head(cls), racc));
  } else if ((pairp(head(head(cls))) &&
    symbolp(head(head(head(cls)))) &&
    al_equal(stringDowncase(al_str(head(head(head(cls))))), ":after"))) {
    return xalMnormClauses(tail(cls), cons(head(cls), racc));
  } else {
    return xalLetOk(
      np(xalMnormPat(head(head(cls))))(),
      xalMnormClauses(tail(cls), cons(cons(np, tail(head(cls))), racc))
    );
  }
}

/** Normalizes the clause patterns of one `match`/`recv-match` form. */
function xalMnormMatchForm(e) {
  if (al_eq(head(e), sym("recv-match"))) {
    return xalLetOk((ncls(xalMnormClauses(tail(e), null)))(), cons(true, cons(head(e), ncls)));
  } else if (pairp(tail(e))) {
    return xalLetOk(
      (ncls(xalMnormClauses(tail(tail(e)), null)))(),
      cons(true, cons(head(e), cons(head(tail(e)), ncls)))
    );
  } else {
    return cons(true, e);
  }
}

/**
 * Explicit-stack rewriter applying `xal-mnorm-match-form` to every `match`/`recv-match` in an expression tree;
 * quoted data and `case` clause key datum lists are left untouched. Returns `(t . expr)` or `(nil . err)`.
 */
function xalMnormEval(e, kstk) {
  if (((!pairp(e)) ||
    (!al_truthy(xalProperListP(e))) ||
    al_eq(head(e), sym("quote")) ||
    al_eq(head(e), sym("__xa_vec_lit")) ||
    al_eq(head(e), sym("quasiquote")))) {
    return xalMnormCont(cons(true, e), kstk);
  } else if ((al_eq(head(e), sym("case")) && pairp(tail(e)))) {
    return xalMnormEval(head(tail(e)), cons([[head(e)], tail(tail(e)), true], kstk));
  } else {
    const r = (
      (al_eq(head(e), sym("match")) || al_eq(head(e), sym("recv-match")))
        ? xalMnormMatchForm(e)
        : cons(true, e)
    );
    if ((head(r) === null)) {
      return r;
    } else {
      return xalMnormEval(head(tail(r)), cons([null, tail(tail(r)), null], kstk));
    }
  }
}

/** Continuation step of `xal-mnorm-eval` rebuilding normalized lists bottom-up while keeping `case` key datums verbatim. */
function xalMnormCont(res, kstk) {
  if ((head(res) === null)) {
    return res;
  } else if ((kstk === null)) {
    return res;
  } else {
    const fr = head(kstk);
    const done = cons(tail(res), al_at(fr, 0n));
    const todo = al_at(fr, 1n);
    const isCase = al_at(fr, 2n);
    if ((todo === null)) {
      return xalMnormCont(cons(true, reverse(done)), tail(kstk));
    } else if (al_truthy(isCase)) {
      const cl = head(todo);
      const rem = tail(todo);
      if ((pairp(cl) && al_truthy(xalProperListP(cl)) && pairp(tail(cl)))) {
        return xalMnormEval(head(tail(cl)), cons([[head(cl)], tail(tail(cl)), null], cons([done, rem, true], tail(kstk))));
      } else {
        return xalMnormCont(cons(true, cl), cons([done, rem, true], tail(kstk)));
      }
    } else {
      return xalMnormEval(head(todo), cons([done, tail(todo), null], tail(kstk)));
    }
  }
}

/** Packs a 4-slot failure vector `(vec nil msg 0 0)` for arena-wrapped translation steps. */
function xalFailVec4(msg) {
  return [null, msg, 0n, 0n];
}

/** Push all defun bodies and `requires`/`ensures`/`decreases` clauses onto one flat worklist for shared static soundness gates. */
function xalCollectStkFromDefuns(defuns, acc) {
  if ((defuns === null)) {
    return acc;
  } else {
    const drec = head(defuns);
    return xalCollectStkFromDefuns(tail(defuns), xalRevAppend(
      al_at(drec, 6n),
      xalRevAppend(al_at(drec, 7n), xalRevAppend(al_at(drec, 8n), xalRevAppend(al_at(drec, 2n), acc)))
    ));
  }
}

/** Push both sides of every parsed law onto the shared static-validation expression worklist. */
function xalCollectStkFromLaws(laws, acc) {
  if ((laws === null)) {
    return acc;
  } else {
    const f = head(laws);
    return xalCollectStkFromLaws(tail(laws), cons(nth(3n, f), cons(nth(4n, f), acc)));
  }
}

/** Runs all static soundness and hygiene gates (duplicates, collisions, matches, div0, typed-vecs, type topo-sort). */
function xalTranslateValidate(tdecls, defuns, laws, topOther, tenv) {
  const stk0 = xalRevAppend(topOther, null);
  const stk1 = xalCollectStkFromLaws(laws, stk0);
  const stk2 = xalCollectStkFromDefuns(defuns, stk1);
  return xalLetOk(
    (_dup(xalCheckDupTdeclsLoop(tdecls, new Map(), new Map())))(
      _col(xalCheckLeanCollisions(tdecls, defuns, laws, tenv)),
      _mat(xalCheckMatchDupsLoop(stk2, tenv)),
      _dz(xalCheckDiv0Loop(stk2)),
      _iv(xalCheckI64vecParsed(defuns, laws, topOther, tenv)),
      _in(xalCheckIntnumParsed(defuns, laws, topOther, tenv))
    ),
    xalTopoSortTdecls(tdecls)
  );
}

/**
 * PROOF-2: a function with `requires` carries a proof obligation at every call site, which only the
 * typed extraction generates (_h_req).  An untyped function (extracted to the AVal model) that calls
 * or references such a function would silently skip the obligation, so fail closed (same rule as
 * alien-verify: "cannot call typed/contracted function ... from untyped function").
 * Lists functions whose preconditions or proof-carrying signatures require a checked caller.
 */
function xalCollectReqNames(defuns, tenv, acc) {
  if ((defuns === null)) {
    return acc;
  } else if (((!(al_at(head(defuns), 6n) === null)) || al_truthy(xalT14SignatureProofP(head(defuns), tenv)))) {
    return xalCollectReqNames(tail(defuns), tenv, mapPut(acc, al_at(head(defuns), 0n), true));
  } else {
    return xalCollectReqNames(tail(defuns), tenv, acc);
  }
}

/** Scans an untyped function body for any call or reference to a precondition-bearing function. */
function xalFindReqMention(stk, reqs) {
  if ((stk === null)) {
    return null;
  } else {
    const e = head(stk);
    if ((e === null)) {
      return xalFindReqMention(tail(stk), reqs);
    } else if (symbolp(e)) {
      if (reqs.has(e)) {
        return e;
      } else {
        return xalFindReqMention(tail(stk), reqs);
      }
    } else if (pairp(e)) {
      return xalFindReqMention(cons(head(e), cons(tail(e), tail(stk))), reqs);
    } else if (vecp(e)) {
      return xalFindReqMention(tail(stk), reqs);
    } else {
      return xalFindReqMention(tail(stk), reqs);
    }
  }
}

/** Enforces PROOF-2 by rejecting untyped functions that call or mention functions with unchecked `requires` contracts. */
function xalCheckUntypedReqCalls(defuns, tsigs, reqs) {
  if ((defuns === null)) {
    return cons(true, null);
  } else if (tsigs.has(al_at(head(defuns), 0n))) {
    return xalCheckUntypedReqCalls(tail(defuns), tsigs, reqs);
  } else {
    const hit = xalFindReqMention(al_at(head(defuns), 2n), reqs);
    if ((hit === null)) {
      return xalCheckUntypedReqCalls(tail(defuns), tsigs, reqs);
    } else {
      return cons(
        null,
        ("Lean verify error: untyped function '" + al_str(al_at(head(defuns), 0n)) + "' calls or references '" + al_str(hit) + "' which has requires or a proof-carrying signature; add type annotations to the caller so the precondition is checked")
      );
    }
  }
}

/** Reject precondition-bearing references in laws: their AVal backend has no call-site proof arguments. */
// local
/** @param {readonly unknown[]} laws @param {ReadonlyMap<string, boolean>} reqs @returns {[boolean, unknown]} */
function xalCheckLawReqCalls(laws, reqs) {
  if ((laws === null)) {
    return cons(true, null);
  } else {
    const law = head(laws);
    const hit = xalFindReqMention([nth(3n, law), nth(4n, law)], reqs);
    if ((hit === null)) {
      return xalCheckLawReqCalls(tail(laws), reqs);
    } else {
      return cons(
        null,
        ("Lean verify error: law '" + al_str(nth(1n, law)) + "' calls or references '" + al_str(hit) + "' which has requires; use a typed ensures instead")
      );
    }
  }
}

/** Returns the theorem name declared on the line starting at i (`theorem n` or `@[attr] theorem n`), or nil. */
// local
/** @param {string} s @param {bigint} i @param {bigint} eol @returns {unknown} */
function xalLineTheoremName(s, i, eol) {
  const atP = stringEqAt(s, i, "@[");
  const k = (al_truthy(stringEqAt(s, i, "theorem ")) ? al_wrap((i + 8n)) : (al_truthy(atP) ? (() => {
    const j = stringFind(s, "] theorem ", i);
    if (((j >= 0n) && (j < eol))) {
      return al_wrap((j + 10n));
    } else {
      return -1n;
    }
  })() : -1n));
  if ((k < 0n)) {
    return null;
  } else {
    const e = stringFind(s, " ", k);
    if (((e < 0n) || (e > eol) || (e === k))) {
      return null;
    } else {
      return al_sub(s, k, e);
    }
  }
}

/** Renders one `#print axioms` line per name, in reverse list order onto acc. */
// local
/** @param {readonly string[]} names @param {readonly string[]} acc @returns {readonly string[]} */
function xalAxiomAuditLines(names, acc) {
  if ((names === null)) {
    return acc;
  } else {
    return xalAxiomAuditLines(tail(names), cons(("#print axioms " + head(names) + "\n"), acc));
  }
}

/** Collects, in reverse order, the public theorem names declared at line starts of s from byte i on. */
// local
/** @param {string} s @param {bigint} i @param {readonly string[]} acc @returns {readonly string[]} */
function xalCollectTheoremNames(s, i, acc) {
  if ((i >= al_len(s))) {
    return acc;
  } else {
    const nl = bytesFindByte(s, i, 10n);
    const eol = ((nl < 0n) ? al_len(s) : nl);
    const nm = xalLineTheoremName(s, i, eol);
    const acc2 = ((nm === null) ? acc : cons(nm, acc));
    if ((nl < 0n)) {
      return acc2;
    } else {
      return xalCollectTheoremNames(s, al_wrap((nl + 1n)), acc2);
    }
  }
}

/**
 * Renders a `#print axioms` line for each inlined prelude theorem when the body already audits its own theorems,
 * so a file that carries any audit command audits every public theorem it declares (full-coverage proof gate).
 */
// local
/** @param {string} sPre @param {string} body @returns {string} */
function xalPreludeAxiomAudits(sPre, body, usePre) {
  if ((al_truthy(usePre) || (!(al_truthy(xalStrContainsP(body, "\n#print axioms ")))))) {
    return "";
  } else {
    const rnames = xalCollectTheoremNames(sPre, 0n, null);
    if ((rnames === null)) {
      return "";
    } else {
      return ("-- Axiom audits of the inlined prelude theorems\n" + stringJoin(xalAxiomAuditLines(rnames, null), "") + "\n");
    }
  }
}

/**
 * Runs call-graph/SCC/fuel analysis and emits the Lean 4 namespace with either inline prelude or AlienPrelude .olean import;
 * `rec-preds` is the Lean text of the Wave-T15 record shape predicates, emitted after the type declarations.
 */
function xalTranslateEmitOpts(modName, defuns, tdeclsOrd, laws, defMap, tenv, usePre, recPreds) {
  const cg = xalBuildCallgraphLoop(defuns, defMap, new Map());
  const cyc = xalFindCycles(defuns, cg);
  const [nf, mut] = xalFuelClosures(cg, cyc);
  const [nonf, mutf, wrapf] = xalSplitDefunsLoop(defuns, nf, mut, null, null, null);
  const nonfOrd = xalTopoSort(nonf, cg);
  const wrapfOrd = xalTopoSort(wrapf, cg);
  const cgNoself = xalBuildNoselfCgLoop(mutf, cg, new Map());
  const mutfOrd = xalTopoSort(mutf, cgNoself);
  const sPre = (al_eq(usePre, sym("open")) ? xalEmitPreludeOpen(modName) : (al_truthy(usePre) ? xalEmitPreludeImport(modName) : xalEmitPrelude(modName)));
  const sTypes = xalEmitTypeDeclsLoop(tdeclsOrd, xalTenvSmap(tenv), xalTenvDmap(tenv), null);
  const nonfRes = xalEmitNonfuelDefunsLoop(nonfOrd, nf, new Map(), tenv, cg, null);
  if ((al_at(nonfRes, 0n) === null)) {
    return [null, al_at(nonfRes, 1n), 0n, 0n];
  } else {
    const sNonf = al_at(nonfRes, 1n);
    const tsigs1 = al_at(nonfRes, 2n);
    const sMut = ((mutf === null) ? "" : ((tail(mutf) === null) ? xalEmitMutualDefun(head(mutf), nf, tenv) : ("mutual\n" + xalEmitDefunsLoop(mutf, 2n, nf, tenv, null) + "end\n\n")));
    const sWrap = xalEmitDefunsLoop(wrapfOrd, 3n, nf, tenv, null);
    const mutTRes = xalEmitRecTypedLoop(mutfOrd, cyc, cg, nf, tsigs1, tenv, null);
    if ((al_at(mutTRes, 0n) === null)) {
      return [null, al_at(mutTRes, 1n), 0n, 0n];
    } else {
      const wrapTRes = xalEmitRecTypedLoop(wrapfOrd, cyc, cg, nf, al_at(mutTRes, 2n), tenv, null);
      if ((al_at(wrapTRes, 0n) === null)) {
        return [null, al_at(wrapTRes, 1n), 0n, 0n];
      } else {
        const reqs = xalCollectReqNames(defuns, tenv, new Map());
        const rq = xalLetOk(
          (_c(xalT14CheckUntypedCtors(defuns, al_at(wrapTRes, 2n), tenv)))(),
          (
            (al_len(reqs) === 0n)
              ? cons(true, null)
              : xalLetOk(
                (_r(xalCheckLawReqCalls(laws, reqs)))(),
                xalCheckUntypedReqCalls(defuns, al_at(wrapTRes, 2n), reqs)
              )
          )
        );
        if ((head(rq) === null)) {
          return [null, tail(rq), 0n, 0n];
        } else {
          const sRecT = (al_at(mutTRes, 1n) + al_at(wrapTRes, 1n));
          const sLaws = xalEmitLawsLoop(laws, nf, defMap, cg, tenv, null);
          const body = bytesConcat([sTypes, recPreds, sNonf, sMut, sWrap, sRecT, sLaws]);
          const out = bytesConcat([sPre, body, xalPreludeAxiomAudits(sPre, body, usePre), "end ", modName, "\n"]);
          const dcnt = xalProperListLen(defuns);
          const lcnt = xalCountLines(out);
          return [true, out, dcnt, lcnt];
        }
      }
    }
  }
}

/** Runs call-graph/SCC/fuel analysis and emits the standalone Lean 4 namespace with inline prelude. */
function xalTranslateEmit(modName, defuns, tdeclsOrd, laws, defMap, tenv) {
  return xalTranslateEmitOpts(modName, defuns, tdeclsOrd, laws, defMap, tenv, null, "");
}

/**
 * Test for a possible normalizer target before rebuilding ordinary programs. Dotted and quoted data can
 * trigger the slow path, but no match/recv-match head that the rewriter could visit is missed.
 */
// local
/** @param {unknown} e @param {readonly unknown[]} pending @returns {boolean} */
function xalMnormNeededP(e, pending) {
  if (pairp(e)) {
    const hd = head(e);
    return (
      al_eq(hd, sym("match"))
        ? true
        : (
          al_eq(hd, sym("recv-match"))
            ? true
            : (pairp(hd) ? xalMnormNeededP(hd, cons(tail(e), pending)) : xalMnormNeededP(tail(e), pending))
        )
    );
  } else if ((pending === null)) {
    return null;
  } else {
    return xalMnormNeededP(head(pending), tail(pending));
  }
}

/** Name of a top-level definition form (generic `(name a !e)` headers included), or nil for any other form. */
// local
function xalRootsDefName(f) {
  if ((pairp(f) &&
    pairp(tail(f)) &&
    (al_eq(head(f), sym("def")) ||
      al_eq(head(f), sym("def-")) ||
      al_eq(head(f), sym("defun")) ||
      al_eq(head(f), sym("defun-local"))))) {
    const h = head(tail(f));
    if (symbolp(h)) {
      return h;
    } else if ((pairp(h) && symbolp(head(h)))) {
      return head(h);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Indexes the definitions of a flattened program by name. */
// local
function xalRootsDefMap(forms, acc) {
  if ((forms === null)) {
    return acc;
  } else {
    const nm = xalRootsDefName(head(forms));
    return xalRootsDefMap(tail(forms), ((nm === null) ? acc : mapPut(acc, nm, head(forms))));
  }
}

/** Definition names matching one requested root: the exact name, or a module-qualified `m/name` for `name`. */
// local
function xalRootsMatches(root, keys, acc) {
  if ((keys === null)) {
    return acc;
  } else {
    const k = al_str(head(keys));
    const hit = (
      al_equal(k, root) ||
      (
        al_bool((al_len(k) > al_len(root))) &&
        al_equal(al_sub(k, al_wrap((al_len(k) - al_wrap((al_len(root) + 1n)))), al_len(k)), ("/" + root))
      )
    );
    return xalRootsMatches(root, tail(keys), (al_truthy(hit) ? cons(head(keys), acc) : acc));
  }
}

/** Resolves every root to exactly one definition, failing closed on a missing or ambiguous name. */
// local
function xalRootsResolveAll(roots, keys, acc) {
  if ((roots === null)) {
    return cons(true, reverse(acc));
  } else {
    const ms = xalRootsMatches(head(roots), keys, null);
    if ((ms === null)) {
      return cons(null, ("--roots: no definition named " + head(roots)));
    } else if ((!(tail(ms) === null))) {
      return cons(null, ("--roots: ambiguous definition name " + head(roots)));
    } else {
      return xalRootsResolveAll(tail(roots), keys, cons(head(ms), acc));
    }
  }
}

/**
 * Marks every definition reachable from the worklist: any symbol occurring in a kept body that names a definition
 * is kept (a conservative over-approximation of the call graph, so no callee is ever dropped).
 */
// local
function xalRootsClose(stk, defs, keep) {
  if ((stk === null)) {
    return keep;
  } else {
    const x = head(stk);
    const rest = tail(stk);
    if (pairp(x)) {
      return xalRootsClose(cons(head(x), cons(tail(x), rest)), defs, keep);
    } else if (vecp(x)) {
      return xalRootsClose(xalRevAppend(reverse(xalVecToList(x)), rest), defs, keep);
    } else if ((symbolp(x) && (!(x === null)) && defs.has(x) && (!keep.has(x)))) {
      return xalRootsClose(cons((defs.get(x) ?? null), rest), defs, mapPut(keep, x, true));
    } else {
      return xalRootsClose(rest, defs, keep);
    }
  }
}

/** Keeps every non-definition form and exactly the definitions reachable from the roots, in source order. */
// local
function xalRootsFilter(forms, keep, acc) {
  if ((forms === null)) {
    return reverse(acc);
  } else {
    const nm = xalRootsDefName(head(forms));
    return xalRootsFilter(tail(forms), keep, (((nm === null) || keep.has(nm)) ? cons(head(forms), acc) : acc));
  }
}

/**
 * `--roots` slicing: prunes a flattened program to the call-graph closure of the named roots, failing closed on an
 * unknown root and re-running the non-UTF-8 literal check over what is kept (only pruned code may hold such bytes).
 */
function xalRootsPrune(forms, roots) {
  const defs = xalRootsDefMap(forms, new Map());
  return xalLetOk(
    (resolved(xalRootsResolveAll(roots, mapKeys(defs), null)))(),
    (() => {
      const keep = xalRootsClose(xalListMap(
        ((k) => {
          return (defs.get(k) ?? null);
        }),
        resolved
      ), defs, xalRootsMark(resolved, new Map()));
      const kept = xalRootsFilter(forms, keep, null);
      if (al_truthy(xalHasNonUtf8P([kept]))) {
        return cons(null, xalNonUtf8Msg());
      } else {
        return cons(true, kept);
      }
    })()
  );
}

/** Seeds the reachability set with the resolved roots themselves. */
// local
function xalRootsMark(names, acc) {
  if ((names === null)) {
    return acc;
  } else {
    return xalRootsMark(tail(names), mapPut(acc, head(names), true));
  }
}

/** End-to-end AST-to-Lean 4 pipeline with optional precompiled AlienPrelude import (for --self-test). */
function xalTranslateProgramOpts(forms0, modName, usePre) {
  return xalTranslateProgramRoots(forms0, modName, usePre, null);
}

/**
 * Pipeline core: `roots` (a list of definition names, or nil for the whole program) slices the flattened program
 * before the purity audit, so only the named definitions and their callees must have a Lean model.
 */
function xalTranslateProgramRoots(forms0, modName, usePre, roots) {
  return xalLetOkOr(
    xalFailMv4,
    (_internal((al_truthy(xalHasSymLoop([forms0], sym("__xat_match_field"))) ? cons(null, "Type error: reserved ADT field marker") : ((!(xalT15FindSym([forms0], "__xal_t18_") === null)) ? cons(null, "Reserved extractor name is not allowed in source: __xal_t18_") : cons(true, null)))))(
      t21af(xalT21aDesugar(forms0)),
      rf0(xalT21RefineDesugar(t21af)),
      t18f(xalT18aDesugar(xalMvBoxForms(rf0))),
      nforms((al_truthy(xalMnormNeededP(t18f, null)) ? xalMnormEval(t18f, null) : cons(true, t18f))),
      _pc(xalT9cPrecheckRaw(nforms)),
      mforms(xalExpandModules(nforms)),
      t21f(xalT21DynDesugar(mforms, nforms, roots)),
      t18bf(xalT18bDesugar(t21f, roots)),
      t15(xalT15Desugar(t18bf)),
      tforms(xalT9cDesugar(al_at(t15, 0n))),
      forms1(xalExpandThreadForms(tforms)),
      forms(((roots === null) ? cons(true, forms1) : xalRootsPrune(forms1, roots))),
      pinfo(xalVerifyPurityAndParse(forms))
    ),
    (() => {
      const parsed = tail(pinfo);
      const [defuns, tdecls0, laws, defMap, tenv00, topOther] = xalCollectParsedLoop(
      parsed,
      null,
      null,
      null,
      null,
      new Map(),
      new Map(),
      new Map(),
      new Map(),
      new Map()
    );
      const [tdecls, tenv0] = xalT21aResolveTenv(tdecls0, tenv00);
      const tenv = xalTenvWithRmap(tenv0, al_at(t15, 2n));
      const vres = xalTranslateValidate(tdecls, defuns, laws, topOther, tenv);
      if ((head(vres) === null)) {
        return [null, tail(vres), 0n, 0n];
      } else {
        const t14 = xalT14CheckUnextracted(parsed, topOther, defuns, tenv, xalT12CtorRefNames(forms));
        if ((head(t14) === null)) {
          return [null, tail(t14), 0n, 0n];
        } else {
          const r = xalTranslateEmitOpts(modName, defuns, tail(vres), laws, defMap, tenv, usePre, al_at(t15, 1n));
          return [al_at(r, 0n), al_at(r, 1n), al_at(r, 2n), al_at(r, 3n)];
        }
      }
    })()
  );
}

/** End-to-end AST-to-Lean 4 pipeline: module expansion, `->>` desugaring, purity/soundness audits, and standalone emission. */
function xalTranslateProgram(forms0, modName) {
  return xalTranslateProgramOpts(forms0, modName, null);
}

/** Lowercased head symbol of a list form; the empty string marks anything that is not a symbol-headed list. */
// local
/** @param {unknown} f @returns {string} */
function xalT9cHead(f) {
  if ((pairp(f) && symbolp(head(f)) && (!(head(f) === null)))) {
    return stringDowncase(al_str(head(f)));
  } else {
    return "";
  }
}

/** Push vector elements onto a worklist so the reserved-namespace scan inspects vector literals too. */
// local
/** @param {unknown} v @param {bigint} i @param {readonly unknown[]} stk @returns {readonly unknown[]} */
function xalT9cPushVec(v, i, stk) {
  if ((i < 0n)) {
    return stk;
  } else {
    return xalT9cPushVec(v, al_wrap((i - 1n)), cons(al_at(v, i), stk));
  }
}

/**
 * First symbol anywhere in the worklist that invades the generated `__xat_` namespace, or nil when user code
 * leaves the reserved namespace alone.
 */
// local
/** @param {readonly unknown[]} stk @returns {(string | null)} */
function xalT9cReservedHit(stk) {
  if ((stk === null)) {
    return null;
  } else if ((symbolp(head(stk)) &&
    (!(head(stk) === null)) &&
    al_truthy(xalStrContainsP(stringDowncase(al_str(head(stk))), "__xat_")))) {
    return al_str(head(stk));
  } else if (pairp(head(stk))) {
    return xalT9cReservedHit(cons(caar(stk), cons(cdar(stk), tail(stk))));
  } else if (vecp(head(stk))) {
    return xalT9cReservedHit(xalT9cPushVec(head(stk), al_wrap((al_len(head(stk)) - 1n)), tail(stk)));
  } else {
    return xalT9cReservedHit(tail(stk));
  }
}

/** Reports whether any `!`-sigil symbol occurs in a form, the gate that keeps trait methods and impl members pure. */
// local
/** @param {readonly unknown[]} stk @returns {boolean} */
function xalT9cHasBang(stk) {
  if ((stk === null)) {
    return null;
  } else if (al_truthy(xalSymBangP(head(stk)))) {
    return true;
  } else if (pairp(head(stk))) {
    return xalT9cHasBang(cons(caar(stk), cons(cdar(stk), tail(stk))));
  } else {
    return xalT9cHasBang(tail(stk));
  }
}

/** A 2+-element list anywhere in a def header tail is the `(tyvar Trait ...)` marker of a constrained generic. */
// local
/** @param {unknown} xs @returns {boolean} */
function xalT9cHasConstraintP(xs) {
  if ((!pairp(xs))) {
    return null;
  } else if ((pairp(head(xs)) && al_truthy(xalProperListP(head(xs))) && (xalProperListLen(head(xs)) >= 2n))) {
    return true;
  } else {
    return xalT9cHasConstraintP(tail(xs));
  }
}

/** Classifies a form as one of the three T9C constructs, returning nil for every ordinary top-level form. */
// local
/** @param {unknown} f @returns {unknown} */
function xalT9cKind(f) {
  const hn = xalT9cHead(f);
  if (al_equal(hn, "trait")) {
    return sym("trait");
  } else if (al_equal(hn, "impl")) {
    return sym("impl");
  } else if (((al_equal(hn, "def") ||
      al_equal(hn, "def-") ||
      al_equal(hn, "defun") ||
      al_equal(hn, "defun-local")) &&
    pairp(tail(f)) &&
    pairp(head(tail(f))) &&
    al_truthy(xalProperListP(head(tail(f)))) &&
    al_truthy(xalT9cHasConstraintP(tail(head(tail(f))))))) {
    return sym("generic");
  } else {
    return null;
  }
}

/** Lets programs without any trait construct skip the whole pass unchanged. */
// local
/** @param {unknown} forms @returns {boolean} */
function xalT9cAnyP(forms) {
  if ((!pairp(forms))) {
    return null;
  } else if ((!(xalT9cKind(head(forms)) === null))) {
    return true;
  } else {
    return xalT9cAnyP(tail(forms));
  }
}

/**
 * Residual guard against an UNFLATTENED module form reaching the trait pass. Module-scoped `(trait ...)` and
 * `(impl ...)` are fully modelled: the module flattener runs first and hands this pass the qualified `m/Name`
 * declarations, so this check can only fire on a module body the flattener did not rewrite.
 */
// local
/** @param {unknown} forms @param {boolean} inmod @returns {XalRespair} */
function xalT9cCheckModules(forms, inmod) {
  if ((!pairp(forms))) {
    return cons(true, null);
  } else {
    const f = head(forms);
    const k = xalT9cKind(f);
    if ((al_truthy(inmod) && (!(k === null)))) {
      return cons(
        null,
        ("Trait error: " + al_str(k) + " declarations inside a module are not yet modelled by Lean 4 extraction")
      );
    } else if ((al_equal(xalT9cHead(f), "module") && al_truthy(xalProperListP(f)) && pairp(tail(f)))) {
      return xalLetOk((_r(xalT9cCheckModules(tail(tail(f)), true)))(), xalT9cCheckModules(tail(forms), inmod));
    } else {
      return xalT9cCheckModules(tail(forms), inmod);
    }
  }
}

/** Splits a list after `n` elements so a def's signature prefix can be kept verbatim. */
// local
/** @param {unknown} xs @param {bigint} n @param {readonly unknown[]} acc @returns {[unknown, unknown]} */
function xalT9cSplitAt(xs, n, acc) {
  if (((n <= 0n) || (!pairp(xs)))) {
    return cons(reverse(acc), xs);
  } else {
    return xalT9cSplitAt(tail(xs), al_wrap((n - 1n)), cons(head(xs), acc));
  }
}

/** Recognizes a def's effect annotation, either one `!tag` symbol or a parenthesized list of them. */
// local
/** @param {unknown} x @returns {boolean} */
function xalT9cEffSpecP(x) {
  return al_or(
    xalSymBangP(x),
    () => (
      pairp(x)
        ? (
          al_truthy(xalProperListP(x))
            ? xalListAllP(
              ((y) => {
                return xalSymBangP(y);
              }),
              x
            )
            : null
        )
        : null
    )
  );
}

/**
 * Structural type comparison with ASCII case folding: an impl signature must equal the trait signature with
 * the trait type variable substituted.
 */
// local
/** @param {unknown} a @param {unknown} b @returns {boolean} */
function xalT9cTypeEqP(a, b) {
  if ((symbolp(a) && symbolp(b))) {
    return al_equal(stringDowncase(al_str(a)), stringDowncase(al_str(b)));
  } else if ((pairp(a) && pairp(b))) {
    return (al_truthy(xalT9cTypeEqP(head(a), head(b))) ? xalT9cTypeEqP(tail(a), tail(b)) : null);
  } else {
    return al_equal(a, b);
  }
}

/** Compares two typed parameter lists position by position, ignoring the parameter names. */
// local
/** @param {unknown} a @param {unknown} b @returns {boolean} */
function xalT9cParamTypesEqP(a, b) {
  if (((!pairp(a)) && (!pairp(b)))) {
    return true;
  } else if (((!pairp(a)) || (!pairp(b)))) {
    return null;
  } else if ((!(al_truthy(xalT9cTypeEqP(nth(1n, head(a)), nth(1n, head(b))))))) {
    return null;
  } else {
    return xalT9cParamTypesEqP(tail(a), tail(b));
  }
}

/**
 * Parallel symbol substitution over a form tree, used for type instantiation and positional contract renaming;
 * quoted data is never rewritten.
 */
// local
/** @param {unknown} e @param {ReadonlyMap<string, unknown>} sub @returns {unknown} */
function xalT9cSubst(e, sub) {
  if ((symbolp(e) && (!(e === null)))) {
    const low = stringDowncase(al_str(e));
    if (sub.has(low)) {
      return (sub.get(low) ?? null);
    } else {
      return e;
    }
  } else if ((!pairp(e))) {
    return e;
  } else if ((al_eq(head(e), sym("quote")) || al_eq(head(e), sym("quasiquote")))) {
    return e;
  } else {
    return xalT9cSubstList(e, sub, null);
  }
}

/** Spine-iterative helper of the substituting tree walk, preserving any dotted tail. */
// local
/** @param {unknown} xs @param {ReadonlyMap<string, unknown>} sub @param {readonly unknown[]} acc @returns {unknown} */
function xalT9cSubstList(xs, sub, acc) {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((!pairp(xs))) {
    return xalRevAppend(acc, xs);
  } else {
    return xalT9cSubstList(tail(xs), sub, cons(xalT9cSubst(head(xs), sub), acc));
  }
}

/** Parses a typed parameter list into `(name type)` pairs, rejecting bare or malformed trait parameters. */
// local
/** @param {unknown} ps @param {string} what @param {ReadonlyMap<string, boolean>} seen @param {readonly unknown[]} acc @returns {XalRespair} */
function xalT9cParseParams(ps, what, seen, acc) {
  if ((ps === null)) {
    return cons(true, reverse(acc));
  } else if ((!pairp(ps))) {
    return cons(null, ("Trait error: malformed parameter list in " + what));
  } else {
    const p = head(ps);
    if ((!(pairp(p) &&
      al_truthy(xalProperListP(p)) &&
      (xalProperListLen(p) === 2n) &&
      symbolp(head(p)) &&
      (!(head(p) === null))))) {
      return cons(null, ("Trait error: every parameter of " + what + " must be a typed (name type) pair"));
    } else {
      const low = stringDowncase(al_str(head(p)));
      if (seen.has(low)) {
        return cons(null, ("Trait error: duplicate parameter " + low + " in " + what));
      } else if (al_equal(low, "result")) {
        return cons(
          null,
          ("Trait error: " + what + " may not name a parameter result (result names the return value in contracts)")
        );
      } else {
        return xalT9cParseParams(tail(ps), what, mapPut(seen, low, true), cons(p, acc));
      }
    }
  }
}

/** A trait method spec is bodyless: everything after the return type must be a `requires` or `ensures` contract. */
// local
/** @param {unknown} xs @param {string} what @returns {XalRespair} */
function xalT9cOnlyContracts(xs, what) {
  if ((xs === null)) {
    return cons(true, true);
  } else if ((!pairp(xs))) {
    return cons(null, ("Trait error: malformed contract list in " + what));
  } else if (al_truthy((() => {
    const hn = xalT9cHead(head(xs));
    return (al_equal(hn, "requires") || al_equal(hn, "ensures"));
  })())) {
    return xalT9cOnlyContracts(tail(xs), what);
  } else {
    return cons(null, ("Trait error: " + what + " must be bodyless with only requires/ensures contracts"));
  }
}

/** Splits a def tail into its leading contracts and the remaining body forms. */
// local
/** @param {unknown} xs @param {readonly unknown[]} acc @returns {[unknown, unknown]} */
function xalT9cSplitContracts(xs, acc) {
  if ((pairp(xs) &&
    al_truthy((() => {
      const hn = xalT9cHead(head(xs));
      return (al_equal(hn, "requires") || al_equal(hn, "ensures"));
    })()))) {
    return xalT9cSplitContracts(tail(xs), cons(head(xs), acc));
  } else {
    return cons(reverse(acc), xs);
  }
}

/**
 * A punctuation-only head is an operator spelling, never a legal trait method or constrained generic name,
 * so the reserved-name test requires at least one ASCII letter.
 */
// local
/** @param {string} s @param {bigint} i @returns {boolean} */
function xalT9cHasLetterP(s, i) {
  if ((i >= al_len(s))) {
    return null;
  } else if (((al_at(s, i) >= 97n) && (al_at(s, i) <= 122n))) {
    return true;
  } else if (((al_at(s, i) >= 65n) && (al_at(s, i) <= 90n))) {
    return true;
  } else {
    return xalT9cHasLetterP(s, al_wrap((i + 1n)));
  }
}

/**
 * A trait method or constrained generic name becomes a call head during resolution, so a name that shadows a
 * builtin, special form, declaration keyword, contract clause or type name would redirect unrelated calls
 * into an impl and model a program the compiler never produces; such names are refused.
 * Rejects a name that would capture an unrelated call: a builtin, special form, declaration keyword, type
 * name, punctuation-only or `__` name.  A module-qualified `m/cmp` produced by the flattener is exempt from
 * the builtin and type-name checks (qualification already prevents capture) but keeps the `__` and
 * has-a-letter rules.
 */
// local
/** @param {unknown} nm @returns {boolean} */
function xalT9cReservedNameP(nm) {
  if ((!(symbolp(nm) && (!(nm === null)) && (!(al_eq(nm, true)))))) {
    return true;
  } else {
    const low = stringDowncase(al_str(nm));
    if (al_truthy(xalT9cQualNameP(low))) {
      return xalT9cReservedBaseP(xalT9cBaseName(low));
    } else {
      return al_or(xalT9cReservedBaseP(low), () => al_bool((xalLastSlashLoop(low, 0n, -1n) >= 0n)));
    }
  }
}

/**
 * The reserved-name test on one unqualified name, applied to the BASE component of a flattened `m/cmp`
 * exactly as the compiler's own trait-method check does, so a module trait may not name a method `len`.
 */
// local
/** @param {string} low @returns {boolean} */
function xalT9cReservedBaseP(low) {
  const nm = stringToSymbol(low);
  return al_or(
    xalImpureOpP(nm),
    () => al_or(
      xalPureBuiltinP(nm),
      () => al_or(
        xalThreadBadHeadP(low),
        () => al_or(
          xalKnownTypeSymP(nm),
          () => al_or(
            xalReservedTypeNameP(nm),
            () => al_or(
              xalRestSymP(nm),
              () => (
                al_equal(low, "type")
                  ? true
                  : (
                    al_equal(low, "trait")
                      ? true
                      : (
                        al_equal(low, "impl")
                          ? true
                          : (
                            al_equal(low, "result")
                              ? true
                              : (
                                al_equal(low, "->")
                                  ? true
                                  : (
                                    al_equal(low, "_")
                                      ? true
                                      : (
                                        al_equal(low, "law")
                                          ? true
                                          : (
                                            al_equal(low, "bidi-law")
                                              ? true
                                              : (
                                                al_equal(low, "verify-theorem")
                                                  ? true
                                                  : (
                                                    al_equal(low, "requires")
                                                      ? true
                                                      : (
                                                        al_equal(low, "ensures")
                                                          ? true
                                                          : (
                                                            al_equal(low, "decreases")
                                                              ? true
                                                              : (
                                                                al_equal(low, "extern-c")
                                                                  ? true
                                                                  : (
                                                                    al_equal(low, "export-c")
                                                                      ? true
                                                                      : (
                                                                        al_equal(low, "recv-match")
                                                                          ? true
                                                                          : (
                                                                            al_equal(low, "when")
                                                                              ? true
                                                                              : (
                                                                                al_equal(low, "unless")
                                                                                  ? true
                                                                                  : (
                                                                                    al_equal(low, "assert")
                                                                                      ? true
                                                                                      : (
                                                                                        al_equal(low, "unquote")
                                                                                          ? true
                                                                                          : (
                                                                                            al_equal(low, "unquote-splicing")
                                                                                              ? true
                                                                                              : (
                                                                                                al_equal(low, "quasiquote")
                                                                                                  ? true
                                                                                                  : al_or(xalStrStartsWithP(low, "__"), () => al_bool((!(al_truthy(xalT9cHasLetterP(low, 0n))))))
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

/** Registers one struct field's generated accessor and `-with-` updater names. */
// local
/** @param {unknown} sn @param {unknown} fn @param {ReadonlyMap<string, boolean>} acc @returns {ReadonlyMap<string, boolean>} */
function xalT9cPutField(sn, fn, acc) {
  return mapPut(mapPut(acc, stringDowncase(al_str(xalStructOpSymGet(sn, fn))), true), stringDowncase(al_str(xalStructOpSymSet(sn, fn))), true);
}

/** Registers every symbol of an `export` list so a module export cannot be captured after an unqualified import. */
// local
/** @param {unknown} xs @param {ReadonlyMap<string, boolean>} acc @returns {ReadonlyMap<string, boolean>} */
function xalT9cPutSyms(xs, acc) {
  if ((!pairp(xs))) {
    return acc;
  } else if ((symbolp(head(xs)) && (!(head(xs) === null)) && (!(al_eq(head(xs), true))))) {
    return xalT9cPutSyms(tail(xs), mapPut(acc, stringDowncase(al_str(head(xs))), true));
  } else {
    return xalT9cPutSyms(tail(xs), acc);
  }
}

/**
 * Collects a struct's field operator names in both the flat and parenthesized field-list spellings; a field
 * entry this pass cannot read fails the program closed rather than leaving a capturable free name.
 */
// local
/** @param {unknown} sn @param {unknown} flds @param {ReadonlyMap<string, boolean>} acc @returns {XalRespair} */
function xalT9cStructOps(sn, flds, acc) {
  if ((flds === null)) {
    return cons(true, acc);
  } else if ((!pairp(flds))) {
    return cons(null, "Trait error: unreadable struct field list; a trait method could capture its operators");
  } else {
    const fd = head(flds);
    if ((symbolp(fd) && (!(fd === null)) && (!(al_eq(fd, true))))) {
      return xalT9cStructOps(sn, tail(flds), xalT9cPutField(sn, fd, acc));
    } else if ((pairp(fd) && symbolp(head(fd)) && (!(head(fd) === null)))) {
      return xalT9cStructOps(sn, tail(flds), xalT9cPutField(sn, head(fd), acc));
    } else if ((pairp(fd) && pairp(head(fd)))) {
      return xalLetOk((inner(xalT9cStructOps(sn, fd, acc)))(), xalT9cStructOps(sn, tail(flds), inner));
    } else {
      return cons(null, "Trait error: unreadable struct field; a trait method could capture its operators");
    }
  }
}

/**
 * Collects a `data` declaration's variant constructor names, bare nullary variants included, with each variant's
 * generated `<variant>-p` predicate (as the native verifier's `xan-t9c-sop-var` does); an unreadable variant fails the
 * program closed.
 */
// local
/** @param {unknown} vs @param {ReadonlyMap<string, boolean>} acc @returns {XalRespair} */
function xalT9cDataOps(vs, acc) {
  if ((vs === null)) {
    return cons(true, acc);
  } else if ((!pairp(vs))) {
    return cons(
      null,
      "Trait error: unreadable data variant list; a trait method could capture its constructors"
    );
  } else {
    const v = head(vs);
    if ((symbolp(v) && (!(v === null)) && (!(al_eq(v, true))))) {
      const vlow = stringDowncase(al_str(v));
      return xalT9cDataOps(tail(vs), mapPut(mapPut(acc, vlow, true), (vlow + "-p"), true));
    } else if ((pairp(v) && symbolp(head(v)) && (!(head(v) === null)))) {
      const vlow = stringDowncase(al_str(head(v)));
      return xalLetOk(
        (a(xalT9cVarFieldOps(vlow, tail(v), mapPut(mapPut(acc, vlow, true), (vlow + "-p"), true))))(),
        xalT9cDataOps(tail(vs), a)
      );
    } else {
      return cons(null, "Trait error: unreadable data variant; a trait method could capture its constructors");
    }
  }
}

/** Registers the accessor names one data variant's fields generate, so no trait method can capture one. */
// local
/** @param {string} vlow @param {unknown} fs @param {ReadonlyMap<string, boolean>} acc @returns {XalRespair} */
function xalT9cVarFieldOps(vlow, fs, acc) {
  if ((fs === null)) {
    return cons(true, acc);
  } else if ((!pairp(fs))) {
    return cons(
      null,
      "Trait error: unreadable data variant field list; a trait method could capture its accessors"
    );
  } else if ((pairp(head(fs)) && pairp(head(head(fs))))) {
    return xalLetOk(
      (inner(xalT9cVarFieldOps(vlow, head(fs), acc)))(),
      xalT9cVarFieldOps(vlow, tail(fs), inner)
    );
  } else if ((pairp(head(fs)) && symbolp(head(head(fs))) && (!(head(head(fs)) === null)))) {
    return xalT9cVarFieldOps(vlow, tail(fs), mapPut(acc, (vlow + "-" + stringDowncase(al_str(head(head(fs))))), true));
  } else if ((symbolp(head(fs)) && (!(head(fs) === null)) && (!(al_eq(head(fs), true))))) {
    return xalT9cVarFieldOps(vlow, tail(fs), mapPut(acc, (vlow + "-" + stringDowncase(al_str(head(fs)))), true));
  } else {
    return cons(null, "Trait error: unreadable data variant field; a trait method could capture its accessors");
  }
}

/**
 * Collects every call head a program's declarations introduce, generated struct and data operators, FFI
 * bindings, export lists and module bodies included (an unqualified import lands those at top level), so no
 * trait method or constrained generic can capture one of them.
 */
// local
/** @param {unknown} forms @param {ReadonlyMap<string, boolean>} acc @returns {XalRespair} */
function xalT9cDeclNames(forms, acc) {
  if ((!pairp(forms))) {
    return cons(true, acc);
  } else {
    const f = head(forms);
    const hn = xalT9cHead(f);
    const hdr = ((pairp(f) && pairp(tail(f))) ? head(tail(f)) : null);
    const nm = ((symbolp(hdr) && (!(hdr === null)) && (!(al_eq(hdr, true)))) ? hdr : ((pairp(hdr) && symbolp(head(hdr)) && (!(head(hdr) === null))) ? head(hdr) : null));
    const acc1 = ((nm === null) ? acc : mapPut(acc, stringDowncase(al_str(nm)), true));
    if ((al_equal(hn, "struct") || al_equal(hn, "defstruct"))) {
      if ((nm === null)) {
        return cons(null, "Trait error: unreadable struct declaration; a trait method could capture its operators");
      } else {
        return xalLetOk(
          (a(xalT9cStructOps(nm, tail(tail(f)), mapPut(mapPut(acc1, stringDowncase(al_str(xalStructOpSymMake(nm))), true), stringDowncase(al_str(xalStructOpSymPred(nm))), true))))(),
          xalT9cDeclNames(tail(forms), a)
        );
      }
    } else if (al_equal(hn, "data")) {
      if ((nm === null)) {
        return cons(
          null,
          "Trait error: unreadable data declaration; a trait method could capture its constructors"
        );
      } else {
        return xalLetOk(
          (a(xalT9cDataOps(tail(tail(f)), mapPut(acc1, stringDowncase(al_str(xalStructOpSymPred(nm))), true))))(),
          xalT9cDeclNames(tail(forms), a)
        );
      }
    } else if (al_equal(hn, "module")) {
      return xalLetOk((a(xalT9cDeclNames(tail(tail(f)), acc1)))(), xalT9cDeclNames(tail(forms), a));
    } else if (al_equal(hn, "export")) {
      return xalT9cDeclNames(tail(forms), xalT9cPutSyms(tail(f), acc));
    } else if ((al_equal(hn, "type") ||
      al_equal(hn, "extern-c") ||
      al_equal(hn, "export-c") ||
      al_equal(hn, "defvar"))) {
      return xalT9cDeclNames(tail(forms), acc1);
    } else if (((al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "defun-local")) &&
      (xalT9cKind(f) === null))) {
      return xalT9cDeclNames(tail(forms), acc1);
    } else {
      return xalT9cDeclNames(tail(forms), acc);
    }
  }
}

/** True when at least one typed parameter of a trait method carries the trait's type variable. */
// local
/** @param {unknown} ps @param {string} tvlow @returns {boolean} */
function xalT9cParamsHaveTvP(ps, tvlow) {
  if ((!pairp(ps))) {
    return null;
  } else if (al_truthy((() => {
    const ty = nth(1n, head(ps));
    return (symbolp(ty) && (al_bool((!(ty === null))) && al_equal(stringDowncase(al_str(ty)), tvlow)));
  })())) {
    return true;
  } else {
    return xalT9cParamsHaveTvP(tail(ps), tvlow);
  }
}

/**
 * True when a lowercased name is a module-qualified `mod/base` produced by the flattener: exactly one `/`,
 * with a non-empty module prefix and a non-empty base component.
 */
// local
/** @param {string} low @returns {boolean} */
function xalT9cQualNameP(low) {
  const sl = xalLastSlashLoop(low, 0n, -1n);
  return (
    al_bool((sl > 0n)) &&
    (al_bool((al_wrap((sl + 1n)) < al_len(low))) && al_bool((sl === xalT9cFirstSlash(low, 0n))))
  );
}

/** Index of the first `/` byte of a name, or -1 when it has none. */
// local
/** @param {string} s @param {bigint} i @returns {bigint} */
function xalT9cFirstSlash(s, i) {
  if ((i >= al_len(s))) {
    return -1n;
  } else if ((al_at(s, i) === 47n)) {
    return i;
  } else {
    return xalT9cFirstSlash(s, al_wrap((i + 1n)));
  }
}

/**
 * The unqualified base component of a flattened `mod/name`, the spelling the compiler's naming contract
 * uses for the METHOD component of an `__xat_impl_...` helper.
 */
// local
/** @param {string} low @returns {string} */
function xalT9cBaseName(low) {
  const sl = xalLastSlashLoop(low, 0n, -1n);
  if ((sl < 0n)) {
    return low;
  } else {
    return al_sub(low, al_wrap((sl + 1n)), al_len(low));
  }
}

/** Tests whether a symbol carries a `/`, the marker of a module-qualified name. */
// local
/** @param {unknown} s @returns {boolean} */
function xalT9cSlashSymP(s) {
  return (
    symbolp(s) &&
    (
      al_bool((!(s === null))) &&
      (
        al_bool((!(al_eq(s, true)))) &&
        al_bool((xalLastSlashLoop(stringDowncase(al_str(s)), 0n, -1n) >= 0n))
      )
    )
  );
}

/**
 * Rejects a hand-written `/` in a trait or trait-method declaration name before module flattening: only the
 * flattener may introduce the qualified `m/ord` spelling, so `(trait (Ord/x a) ...)` stays rejected.
 */
// local
/** @param {unknown} xs @returns {XalRespair} */
function xalT9cPrecheckTraitBody(xs) {
  if ((!pairp(xs))) {
    return cons(true, null);
  } else if (al_truthy(xalModSuperKwP(head(xs)))) {
    if (pairp(tail(xs))) {
      return xalT9cPrecheckTraitBody(tail(tail(xs)));
    } else {
      return cons(true, null);
    }
  } else if ((pairp(head(xs)) &&
    al_truthy(xalProperListP(head(xs))) &&
    pairp(tail(head(xs))) &&
    symbolp(head(head(xs))) &&
    (!(head(head(xs)) === null)))) {
    const m = head(xs);
    const h = stringDowncase(al_str(head(m)));
    const nm = ((al_equal(h, "def") || al_equal(h, "defun")) ? (pairp(head(tail(m))) ? head(head(tail(m))) : head(tail(m))) : (al_equal(h, ":type") ? head(tail(m)) : head(m)));
    if (al_truthy(xalT9cSlashSymP(nm))) {
      return cons(null, ("Trait error: invalid trait method name " + al_str(nm)));
    } else {
      return xalT9cPrecheckTraitBody(tail(xs));
    }
  } else {
    return xalT9cPrecheckTraitBody(tail(xs));
  }
}

/** Pre-flattening scan of one form (recursing into module bodies) for hand-written qualified trait names. */
// local
/** @param {unknown} f @returns {XalRespair} */
function xalT9cPrecheckForm(f) {
  const hn = xalT9cHead(f);
  if (al_equal(hn, "module")) {
    if (al_truthy(xalProperListP(f))) {
      return xalT9cPrecheckList(tail(tail(f)));
    } else {
      return cons(true, null);
    }
  } else if (al_equal(hn, "trait")) {
    const hdr = ((al_truthy(xalProperListP(f)) && pairp(tail(f))) ? head(tail(f)) : null);
    if (al_truthy(xalT9cSlashSymP((pairp(hdr) ? head(hdr) : hdr)))) {
      return cons(null, ("Trait error: invalid trait name " + al_str((pairp(hdr) ? head(hdr) : hdr))));
    } else if (al_truthy(xalProperListP(f))) {
      return xalT9cPrecheckTraitBody(tail(tail(f)));
    } else {
      return cons(true, null);
    }
  } else {
    return cons(true, null);
  }
}

/** Threads the pre-flattening trait-name scan across a list of forms. */
// local
/** @param {unknown} forms @returns {XalRespair} */
function xalT9cPrecheckList(forms) {
  if ((!pairp(forms))) {
    return cons(true, null);
  } else {
    return xalLetOk(r(xalT9cPrecheckForm(head(forms)))(), xalT9cPrecheckList(tail(forms)));
  }
}

/**
 * Wave-T11 entry point: refuses hand-written module-qualified trait and trait-method declaration names
 * before `xal-expand-modules` introduces the flattener's own `m/ord` and `m/cmp` spellings.
 */
/** @param {unknown} forms @returns {XalRespair} */
function xalT9cPrecheckRaw(forms) {
  return xalT9cPrecheckList(forms);
}

/**
 * Validates one bodyless trait method spec and records its name, parameters, return type, contracts and an
 * empty default body.
 */
// local
/** @param {unknown} m @param {string} tname @param {string} tvlow @param {ReadonlyMap<string, boolean>} decls @returns {XalRespair} */
function xalT9cParseMethod(m, tname, tvlow, decls) {
  if ((!(pairp(m) && al_truthy(xalProperListP(m)) && (xalProperListLen(m) >= 4n)))) {
    return cons(null, ("Trait error: malformed method spec in trait " + al_str(tname)));
  } else if ((!(symbolp(head(m)) && (!(head(m) === null)) && (!(al_eq(head(m), true)))))) {
    return cons(null, ("Trait error: a method name in trait " + al_str(tname) + " must be a symbol"));
  } else if (al_truthy(xalT9cReservedNameP(head(m)))) {
    return cons(
      null,
      ("Trait error: reserved name: method " + al_str(head(m)) + " of trait " + al_str(tname) + " shadows a builtin, special form, declaration keyword or type name")
    );
  } else if (decls.has(stringDowncase(al_str(head(m))))) {
    return cons(
      null,
      ("Trait error: reserved name: method " + al_str(head(m)) + " of trait " + al_str(tname) + " collides with a declaration or generated operator of this program")
    );
  } else if ((!(al_eq(nth(2n, m), sym("->"))))) {
    return cons(
      null,
      ("Trait error: method " + al_str(head(m)) + " of trait " + al_str(tname) + " needs an explicit -> return type")
    );
  } else if (al_truthy(xalT9cHasBang(m))) {
    return cons(
      null,
      ("Trait error: method " + al_str(head(m)) + " of trait " + al_str(tname) + " may not carry an effect tag")
    );
  } else {
    const what = ("method " + al_str(head(m)) + " of trait " + al_str(tname));
    const cs = tail(tail(tail(tail(m))));
    return xalLetOk(
      (ps(xalT9cParseParams(head(tail(m)), what, new Map(), null)))(_c(xalT9cOnlyContracts(cs, what))),
      (
        (!(al_truthy(xalT9cParamsHaveTvP(ps, tvlow))))
          ? cons(null, ("Trait error: " + what + " has no receiver parameter of type " + tvlow))
          : cons(true, [head(m), ps, nth(3n, m), cs, null])
      )
    );
  }
}

/**
 * Validates a trait DEFAULT method `(def m ((x a) ...) -> R contracts... body...)`: an impl that omits the
 * method inherits this body, instantiated and verified at the impl's concrete type.
 */
// local
/** @param {unknown} d @param {string} tname @param {string} tvlow @param {ReadonlyMap<string, boolean>} decls @returns {XalRespair} */
function xalT9cParseDefaultMethod(d, tname, tvlow, decls) {
  if ((!(pairp(d) && al_truthy(xalProperListP(d)) && (xalProperListLen(d) >= 5n)))) {
    return cons(null, ("Trait error: malformed default method in trait " + al_str(tname)));
  } else if ((!(symbolp(head(tail(d))) && (!(head(tail(d)) === null)) && (!(al_eq(head(tail(d)), true)))))) {
    return cons(
      null,
      ("Trait error: a default method of trait " + al_str(tname) + " needs a plain symbol name (no type parameters)")
    );
  } else if (al_truthy(xalT9cHasBang(d))) {
    return cons(
      null,
      ("Trait error: default method " + al_str(head(tail(d))) + " of trait " + al_str(tname) + " may not carry an effect tag")
    );
  } else {
    const nm = head(tail(d));
    const rest = tail(tail(tail(tail(tail(d)))));
    const sp = xalT9cSplitContracts(rest, null);
    const cs = head(sp);
    const body = tail(sp);
    const hdr = cons(nm, cons(nth(2n, d), cons(sym("->"), cons(nth(4n, d), cs))));
    if ((!(al_eq(nth(3n, d), sym("->"))))) {
      return cons(
        null,
        ("Trait error: default method " + al_str(nm) + " of trait " + al_str(tname) + " needs an explicit -> return type")
      );
    } else if ((body === null)) {
      return cons(
        null,
        ("Trait error: default method " + al_str(nm) + " of trait " + al_str(tname) + " has no body")
      );
    } else {
      return xalLetOk(
        (mr(xalT9cParseMethod(hdr, tname, tvlow, decls)))(),
        cons(true, [al_at(mr, 0n), al_at(mr, 1n), al_at(mr, 2n), al_at(mr, 3n), body])
      );
    }
  }
}

/**
 * Collects a trait's method specs and default methods, enforcing name uniqueness inside the trait and across
 * every declared trait.
 */
// local
/** @param {unknown} ms @param {string} tname @param {string} tvlow @param {ReadonlyMap<string, string>} owners @param {ReadonlyMap<string, boolean>} decls @param {readonly unknown[]} acc @returns {XalRespair} */
function xalT9cParseMethods(ms, tname, tvlow, owners, decls, acc) {
  if ((ms === null)) {
    return cons(true, cons(reverse(acc), owners));
  } else if ((!pairp(ms))) {
    return cons(null, ("Trait error: malformed method list in trait " + al_str(tname)));
  } else {
    return xalLetOk(
      (mr(
        (
          al_truthy(xalT9cDfltMethodP(head(ms)))
            ? xalT9cParseDefaultMethod(head(ms), tname, tvlow, decls)
            : xalT9cParseMethod(head(ms), tname, tvlow, decls)
        )
      ))(),
      (() => {
        const low = stringDowncase(al_str(al_at(mr, 0n)));
        if (owners.has(low)) {
          return cons(null, ("Trait error: duplicate trait method name " + low));
        } else {
          return xalT9cParseMethods(tail(ms), tname, tvlow, mapPut(owners, low, stringDowncase(al_str(tname))), decls, cons(mr, acc));
        }
      })()
    );
  }
}

/** Recognizes a trait body element written as a full `(def ...)`, which declares a DEFAULT method. */
// local
/** @param {unknown} m @returns {boolean} */
function xalT9cDfltMethodP(m) {
  const h = xalT9cHead(m);
  return (al_equal(h, "def") || al_equal(h, "defun"));
}

/**
 * Splits an optional leading `:super <supertraits>` option off a trait body, returning the lowercased
 * supertrait names and the remaining method list.
 */
// local
/** @param {unknown} xs @param {string} tname @param {string} tvlow @returns {XalRespair} */
function xalT9cSplitSuper(xs, tname, tvlow) {
  if ((!(pairp(xs) && al_truthy(xalModSuperKwP(head(xs)))))) {
    return cons(true, cons(null, xs));
  } else if ((!pairp(tail(xs)))) {
    return cons(null, ("Trait error: :super of trait " + al_str(tname) + " needs a supertrait list"));
  } else {
    return xalLetOk(
      (_a(xalT9cSuperArgsOkP(head(tail(xs)), tname, tvlow)))(ss(xalT9cSuperNames(head(tail(xs)), tname, null))),
      cons(true, cons(ss, tail(tail(xs))))
    );
  }
}

/**
 * A supertrait must be applied to the trait's OWN type variable: `:super (Eq a)` on `(trait (Ord a) ...)`,
 * never `(Eq i64)` or `(Eq b)`, which would name an unrelated instance.
 */
// local
/** @param {unknown} ss @param {string} tname @param {string} tvlow @returns {XalRespair} */
function xalT9cSuperArgsOkP(ss, tname, tvlow) {
  if ((!pairp(ss))) {
    return cons(true, null);
  } else if ((symbolp(head(ss)) && (!(head(ss) === null)) && (!(al_eq(head(ss), true))))) {
    if (((xalProperListLen(ss) === 2n) &&
      symbolp(nth(1n, ss)) &&
      al_equal(stringDowncase(al_str(nth(1n, ss))), tvlow))) {
      return cons(true, null);
    } else {
      return cons(
        null,
        ("Trait error: supertrait " + formatSexp(ss) + " of trait " + al_str(tname) + " must be applied to the trait type parameter " + tvlow)
      );
    }
  } else {
    return xalT9cSuperArgsListOkP(ss, tname, tvlow);
  }
}

/** Checks every element of a `:super ((Eq a) (Show a))` list. */
// local
/** @param {unknown} ss @param {string} tname @param {string} tvlow @returns {XalRespair} */
function xalT9cSuperArgsListOkP(ss, tname, tvlow) {
  if ((!pairp(ss))) {
    return cons(true, null);
  } else {
    return xalLetOk(
      (_r(xalT9cSuperArgsOkP(head(ss), tname, tvlow)))(),
      xalT9cSuperArgsListOkP(tail(ss), tname, tvlow)
    );
  }
}

/**
 * Reads one `:super` argument, accepting a single `(Eq a)` application or a list of them, and returning the
 * lowercased supertrait names.
 */
// local
/** @param {unknown} ss @param {string} tname @param {readonly string[]} acc @returns {XalRespair} */
function xalT9cSuperNames(ss, tname, acc) {
  if ((pairp(ss) &&
    al_truthy(xalProperListP(ss)) &&
    symbolp(head(ss)) &&
    (!(head(ss) === null)) &&
    (!(al_eq(head(ss), true))))) {
    return cons(true, [stringDowncase(al_str(head(ss)))]);
  } else if ((ss === null)) {
    return cons(null, ("Trait error: empty :super list on trait " + al_str(tname)));
  } else if (pairp(ss)) {
    return xalT9cSuperNamesLoop(ss, tname, null);
  } else if ((symbolp(ss) && (!(ss === null)))) {
    return cons(true, [stringDowncase(al_str(ss))]);
  } else {
    return cons(null, ("Trait error: malformed :super list on trait " + al_str(tname)));
  }
}

/** Reads every element of a `:super ((Eq a) (Show a))` list. */
// local
/** @param {unknown} ss @param {string} tname @param {readonly string[]} acc @returns {XalRespair} */
function xalT9cSuperNamesLoop(ss, tname, acc) {
  if ((ss === null)) {
    return cons(true, reverse(acc));
  } else if ((!pairp(ss))) {
    return cons(null, ("Trait error: malformed :super list on trait " + al_str(tname)));
  } else {
    const s = head(ss);
    if ((pairp(s) && al_truthy(xalProperListP(s)) && symbolp(head(s)) && (!(head(s) === null)))) {
      return xalT9cSuperNamesLoop(tail(ss), tname, cons(stringDowncase(al_str(head(s))), acc));
    } else if ((symbolp(s) && (!(s === null)) && (!(al_eq(s, true))))) {
      return xalT9cSuperNamesLoop(tail(ss), tname, cons(stringDowncase(al_str(s)), acc));
    } else {
      return cons(null, ("Trait error: malformed supertrait in :super of trait " + al_str(tname)));
    }
  }
}

/** Validates a `(trait (Name tyvar) [:super ...] spec ...)` declaration and returns its record with the updated owner map. */
// local
/** @param {unknown} f @param {ReadonlyMap<string, string>} owners @param {ReadonlyMap<string, boolean>} decls @returns {XalRespair} */
function xalT9cParseTrait(f, owners, decls) {
  const hdr = ((al_truthy(xalProperListP(f)) && pairp(tail(f))) ? head(tail(f)) : null);
  if ((!(al_truthy(xalProperListP(f)) && (xalProperListLen(f) >= 3n)))) {
    return cons(null, "Trait error: a trait needs a (TraitName tyvar) header and at least one method spec");
  } else if ((!(pairp(hdr) &&
    al_truthy(xalProperListP(hdr)) &&
    (xalProperListLen(hdr) === 2n) &&
    symbolp(head(hdr)) &&
    (!(head(hdr) === null)) &&
    (!(al_eq(head(hdr), true)))))) {
    return cons(null, "Trait error: malformed trait header, expected (TraitName tyvar)");
  } else if ((al_truthy(xalDeclReservedTypeNameP(head(hdr))) ||
    (al_truthy(xalKnownTypeSymP(head(hdr))) && (!al_truthy(xalNumTypeP(head(hdr))))) ||
    al_truthy((() => {
      const low = stringDowncase(al_str(head(hdr)));
      return (al_bool((xalLastSlashLoop(low, 0n, -1n) >= 0n)) && al_bool((!al_truthy(xalT9cQualNameP(low)))));
    })()))) {
    return cons(null, ("Trait error: invalid trait name " + al_str(head(hdr))));
  } else if ((!al_truthy(xalTparamSymValidP(head(tail(hdr)))))) {
    return cons(null, ("Trait error: invalid trait type parameter " + al_str(head(tail(hdr)))));
  } else {
    return xalLetOk(
      (sr(xalT9cSplitSuper(tail(tail(f)), head(hdr), stringDowncase(al_str(head(tail(hdr)))))))(),
      (
        (tail(sr) === null)
          ? cons(null, ("Trait error: trait " + al_str(head(hdr)) + " declares no method"))
          : xalLetOk(
            (mr(xalT9cParseMethods(tail(sr), head(hdr), stringDowncase(al_str(head(tail(hdr)))), owners, decls, null)))(),
            cons(true, cons([head(hdr), head(tail(hdr)), head(mr), head(sr)], tail(mr)))
          )
      )
    );
  }
}

/** First T9C pass: builds the trait table and the global method-to-trait owner map. */
// local
/** @param {unknown} forms @param {ReadonlyMap<string, unknown>} traits @param {ReadonlyMap<string, string>} owners @param {ReadonlyMap<string, boolean>} decls @returns {XalRespair} */
function xalT9cCollectTraits(forms, traits, owners, decls) {
  if ((!pairp(forms))) {
    return cons(true, cons(traits, owners));
  } else if (al_eq(xalT9cKind(head(forms)), sym("trait"))) {
    return xalLetOk(
      (tr(xalT9cParseTrait(head(forms), owners, decls)))(),
      (() => {
        const low = stringDowncase(al_str(al_at(head(tr), 0n)));
        if (traits.has(low)) {
          return cons(null, ("Trait error: duplicate trait declaration " + low));
        } else {
          return xalT9cCollectTraits(tail(forms), mapPut(traits, low, head(tr)), tail(tr), decls);
        }
      })()
    );
  } else {
    return xalT9cCollectTraits(tail(forms), traits, owners, decls);
  }
}

/** Finds a trait method record by its lowercased name. */
// local
/** @param {readonly unknown[]} ms @param {string} low @returns {unknown} */
function xalT9cFindMethod(ms, low) {
  if ((ms === null)) {
    return null;
  } else if (al_equal(stringDowncase(al_str(al_at(head(ms), 0n))), low)) {
    return head(ms);
  } else {
    return xalT9cFindMethod(tail(ms), low);
  }
}

/** Reports the first trait method an impl failed to define, so a partial impl can never reach the kernel. */
// local
/** @param {readonly unknown[]} ms @param {ReadonlyMap<string, boolean>} got @returns {(string | null)} */
function xalT9cMissingMethod(ms, got) {
  if ((ms === null)) {
    return null;
  } else if (got.has(stringDowncase(al_str(al_at(head(ms), 0n))))) {
    return xalT9cMissingMethod(tail(ms), got);
  } else {
    return stringDowncase(al_str(al_at(head(ms), 0n)));
  }
}

/** Splits an impl member def into its name, parameters, return type, own contracts and body forms. */
// local
/** @param {unknown} d @param {string} what @returns {XalRespair} */
function xalT9cParseMember(d, what) {
  if ((!(al_equal(xalT9cHead(d), "def")))) {
    return cons(null, ("Trait error: every member of " + what + " must be a `def` form"));
  } else if ((!(al_truthy(xalProperListP(d)) && (xalProperListLen(d) >= 5n)))) {
    return cons(null, ("Trait error: malformed member def in " + what));
  } else if ((!(symbolp(head(tail(d))) && (!(head(tail(d)) === null)) && (!(al_eq(head(tail(d)), true)))))) {
    return cons(null, ("Trait error: a member of " + what + " must have a plain method name"));
  } else if ((!(al_eq(nth(3n, d), sym("->"))))) {
    return cons(
      null,
      ("Trait error: member " + al_str(head(tail(d))) + " of " + what + " needs an explicit -> return type")
    );
  } else if (al_truthy(xalT9cHasBang(d))) {
    return cons(
      null,
      ("Trait error: member " + al_str(head(tail(d))) + " of " + what + " may not carry an effect tag")
    );
  } else {
    const rest = tail(tail(tail(tail(tail(d)))));
    const sp = xalT9cSplitContracts(rest, null);
    if ((!pairp(tail(sp)))) {
      return cons(null, ("Trait error: member " + al_str(head(tail(d))) + " of " + what + " has no body"));
    } else {
      return xalLetOk(
        (ps(xalT9cParseParams(nth(2n, d), ("member " + al_str(head(tail(d))) + " of " + what), new Map(), null)))(),
        cons(true, [head(tail(d)), ps, nth(4n, d), head(sp), tail(sp)])
      );
    }
  }
}

/**
 * Builds the positional rename carrying a trait method's parameter names onto one impl's parameter names,
 * keeping parameter renaming separate from type-variable substitution so value binders never become type names.
 */
// local
/** @param {unknown} tps @param {unknown} ips @param {ReadonlyMap<string, unknown>} sub @returns {ReadonlyMap<string, unknown>} */
function xalT9cContractSub(tps, ips, sub) {
  if (((!pairp(tps)) || (!pairp(ips)))) {
    return sub;
  } else {
    return xalT9cContractSub(tail(tps), tail(ips), mapPut(sub, stringDowncase(al_str(head(head(tps)))), head(head(ips))));
  }
}

/**
 * Collects the lowercase target names of a parameter rename map so inner binders colliding with them can be
 * alpha-renamed away instead of capturing free occurrences of the renamed trait parameters.
 */
// local
/** @param {unknown} ips @param {ReadonlyMap<string, boolean>} acc @returns {ReadonlyMap<string, boolean>} */
function xalT9cContractTargets(ips, acc) {
  if ((!pairp(ips))) {
    return acc;
  } else {
    return xalT9cContractTargets(tail(ips), mapPut(acc, stringDowncase(al_str(head(head(ips)))), true));
  }
}

/**
 * Alpha-renames one local binder `(name [ty])` or `name` if it collides with `targets`, otherwise drops it from
 * `psub` when it shadows a renamed trait parameter, and substitutes any type annotation with `tsub` only.
 */
// local
/** @param {unknown} bv @param {ReadonlyMap<string, unknown>} psub @param {ReadonlyMap<string, unknown>} tsub @param {ReadonlyMap<string, boolean>} targets @param {bigint} seq @returns {readonly unknown[]} */
function xalT9cScBinder(bv, psub, tsub, targets, seq) {
  const typed = (
    pairp(bv)
      ? (
        al_truthy(xalProperListP(bv))
          ? (
            al_bool((xalProperListLen(bv) === 2n)) &&
            (symbolp(head(bv)) && al_bool((!(head(bv) === null))))
          )
          : null
      )
      : null
  );
  const nm = (al_truthy(typed) ? head(bv) : ((symbolp(bv) && (!(bv === null))) ? bv : null));
  if ((nm === null)) {
    return [bv, psub, targets, seq];
  } else {
    const low = stringDowncase(al_str(nm));
    const nt = (al_truthy(typed) ? xalT9cSubst(nth(1n, bv), tsub) : null);
    if (targets.has(low)) {
      const fresh = stringToSymbol(("__xat_cv_" + al_str(seq)));
      const nbv = (al_truthy(typed) ? [fresh, nt] : fresh);
      return [
        nbv,
        mapPut(psub, low, fresh),
        mapPut(targets, stringDowncase(al_str(fresh)), true),
        al_wrap((seq + 1n))
      ];
    } else {
      const nbv = (al_truthy(typed) ? [nm, nt] : nm);
      return [nbv, (psub.has(low) ? mapDel(psub, low) : psub), targets, seq];
    }
  }
}

/** Alpha-renames a list of parameter/bind binders for capture-avoiding contract substitution. */
// local
/** @param {unknown} ps @param {ReadonlyMap<string, unknown>} psub @param {ReadonlyMap<string, unknown>} tsub @param {ReadonlyMap<string, boolean>} targets @param {bigint} seq @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xalT9cScBinders(ps, psub, tsub, targets, seq, acc) {
  if ((!pairp(ps))) {
    return [xalRevAppend(acc, ps), psub, targets, seq];
  } else {
    const r = xalT9cScBinder(head(ps), psub, tsub, targets, seq);
    return xalT9cScBinders(tail(ps), al_at(r, 1n), tsub, al_at(r, 2n), al_at(r, 3n), cons(al_at(r, 0n), acc));
  }
}

/** Alpha-renames variables bound inside a `match` pattern while leaving constructor heads and literals untouched. */
// local
/** @param {unknown} pat @param {ReadonlyMap<string, unknown>} psub @param {ReadonlyMap<string, boolean>} targets @param {bigint} seq @returns {readonly unknown[]} */
function xalT9cScPat(pat, psub, targets, seq) {
  if ((symbolp(pat) && (!(pat === null)) && (!(al_eq(pat, true))) && (!(al_equal(al_str(pat), "_"))))) {
    const low = stringDowncase(al_str(pat));
    if (targets.has(low)) {
      const fresh = stringToSymbol(("__xat_cv_" + al_str(seq)));
      return [
        fresh,
        mapPut(psub, low, fresh),
        mapPut(targets, stringDowncase(al_str(fresh)), true),
        al_wrap((seq + 1n))
      ];
    } else {
      return [pat, (psub.has(low) ? mapDel(psub, low) : psub), targets, seq];
    }
  } else if ((pairp(pat) && al_truthy(xalProperListP(pat)))) {
    if ((symbolp(head(pat)) &&
      (!(head(pat) === null)) &&
      (al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("quasiquote"))))) {
      return [pat, psub, targets, seq];
    } else {
      const r = xalT9cScPatList(tail(pat), psub, targets, seq, null);
      return [cons(head(pat), al_at(r, 0n)), al_at(r, 1n), al_at(r, 2n), al_at(r, 3n)];
    }
  } else {
    return [pat, psub, targets, seq];
  }
}

/** Alpha-renames each subpattern of a constructor pattern in order. */
// local
/** @param {unknown} ps @param {ReadonlyMap<string, unknown>} psub @param {ReadonlyMap<string, boolean>} targets @param {bigint} seq @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xalT9cScPatList(ps, psub, targets, seq, acc) {
  if ((!pairp(ps))) {
    return [xalRevAppend(acc, ps), psub, targets, seq];
  } else {
    const r = xalT9cScPat(head(ps), psub, targets, seq);
    return xalT9cScPatList(tail(ps), al_at(r, 1n), al_at(r, 2n), al_at(r, 3n), cons(al_at(r, 0n), acc));
  }
}

/** Capture-avoidingly substitutes a list of contract expressions, threading the fresh-binder counter. */
// local
/** @param {unknown} xs @param {ReadonlyMap<string, unknown>} psub @param {ReadonlyMap<string, unknown>} tsub @param {ReadonlyMap<string, boolean>} targets @param {bigint} seq @param {readonly unknown[]} acc @returns {[unknown, bigint]} */
function xalT9cScList(xs, psub, tsub, targets, seq, acc) {
  if ((xs === null)) {
    return cons(reverse(acc), seq);
  } else if ((!pairp(xs))) {
    return cons(xalRevAppend(acc, xs), seq);
  } else {
    const r = xalT9cSubstContract(head(xs), psub, tsub, targets, seq);
    return xalT9cScList(tail(xs), psub, tsub, targets, tail(r), cons(head(r), acc));
  }
}

/** Capture-avoidingly substitutes `let`/`let*`/`par-let` bindings in a trait contract. */
// local
/** @param {unknown} bs @param {ReadonlyMap<string, unknown>} ipsub @param {ReadonlyMap<string, unknown>} cpsub @param {ReadonlyMap<string, unknown>} tsub @param {ReadonlyMap<string, boolean>} targets @param {boolean} seq @param {bigint} cnt @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xalT9cScBinds(bs, ipsub, cpsub, tsub, targets, seq, cnt, acc) {
  if ((!pairp(bs))) {
    return [xalRevAppend(acc, bs), cpsub, targets, cnt];
  } else if ((!(pairp(head(bs)) && al_truthy(xalProperListP(head(bs))) && (xalProperListLen(head(bs)) === 2n)))) {
    return xalT9cScBinds(tail(bs), ipsub, cpsub, tsub, targets, seq, cnt, cons(head(bs), acc));
  } else {
    const b = head(bs);
    const ir = xalT9cSubstContract(nth(1n, b), ipsub, tsub, targets, cnt);
    const br = xalT9cScBinder(head(b), cpsub, tsub, targets, tail(ir));
    return xalT9cScBinds(tail(bs), (al_truthy(seq) ? al_at(br, 1n) : ipsub), al_at(br, 1n), tsub, al_at(br, 2n), seq, al_at(br, 3n), cons([al_at(br, 0n), head(ir)], acc));
  }
}

/** Capture-avoidingly substitutes `match` clauses in a trait contract. */
// local
/** @param {unknown} cls @param {ReadonlyMap<string, unknown>} psub @param {ReadonlyMap<string, unknown>} tsub @param {ReadonlyMap<string, boolean>} targets @param {bigint} seq @param {readonly unknown[]} acc @returns {[unknown, bigint]} */
function xalT9cScMatchCls(cls, psub, tsub, targets, seq, acc) {
  if ((cls === null)) {
    return cons(reverse(acc), seq);
  } else if ((!pairp(cls))) {
    return cons(xalRevAppend(acc, cls), seq);
  } else {
    const sp = xalSplitMatchClause(head(cls));
    if ((al_at(sp, 0n) === null)) {
      return xalT9cScMatchCls(tail(cls), psub, tsub, targets, seq, cons(head(cls), acc));
    } else {
      const pr = xalT9cScPat(al_at(sp, 1n), psub, targets, seq);
      const gr = (
        al_truthy(al_at(sp, 2n))
          ? xalT9cSubstContract(al_at(sp, 3n), al_at(pr, 1n), tsub, al_at(pr, 2n), al_at(pr, 3n))
          : cons(null, al_at(pr, 3n))
      );
      const br = xalT9cScList(al_at(sp, 4n), al_at(pr, 1n), tsub, al_at(pr, 2n), tail(gr), null);
      const cl2 = (
        al_truthy(al_at(sp, 2n))
          ? cons(al_at(pr, 0n), cons(head(tail(head(cls))), cons(head(gr), head(br))))
          : cons(al_at(pr, 0n), head(br))
      );
      return xalT9cScMatchCls(tail(cls), psub, tsub, targets, tail(br), cons(cl2, acc));
    }
  }
}

/** Capture-avoidingly substitutes `case` clause bodies in a trait contract without touching literal datum keys. */
// local
/** @param {unknown} cls @param {ReadonlyMap<string, unknown>} psub @param {ReadonlyMap<string, unknown>} tsub @param {ReadonlyMap<string, boolean>} targets @param {bigint} seq @param {readonly unknown[]} acc @returns {[unknown, bigint]} */
function xalT9cScCaseCls(cls, psub, tsub, targets, seq, acc) {
  if ((cls === null)) {
    return cons(reverse(acc), seq);
  } else if ((!pairp(cls))) {
    return cons(xalRevAppend(acc, cls), seq);
  } else if ((!(pairp(head(cls)) && al_truthy(xalProperListP(head(cls)))))) {
    return xalT9cScCaseCls(tail(cls), psub, tsub, targets, seq, cons(head(cls), acc));
  } else {
    const br = xalT9cScList(tail(head(cls)), psub, tsub, targets, seq, null);
    return xalT9cScCaseCls(tail(cls), psub, tsub, targets, tail(br), cons(cons(head(head(cls)), head(br)), acc));
  }
}

/** Capture-avoidingly substitutes `cond` clauses in a trait contract. */
// local
/** @param {unknown} cls @param {ReadonlyMap<string, unknown>} psub @param {ReadonlyMap<string, unknown>} tsub @param {ReadonlyMap<string, boolean>} targets @param {bigint} seq @param {readonly unknown[]} acc @returns {[unknown, bigint]} */
function xalT9cScCondCls(cls, psub, tsub, targets, seq, acc) {
  if ((cls === null)) {
    return cons(reverse(acc), seq);
  } else if ((!pairp(cls))) {
    return cons(xalRevAppend(acc, cls), seq);
  } else if ((!(pairp(head(cls)) && al_truthy(xalProperListP(head(cls)))))) {
    return xalT9cScCondCls(tail(cls), psub, tsub, targets, seq, cons(head(cls), acc));
  } else {
    const br = xalT9cScList(head(cls), psub, tsub, targets, seq, null);
    return xalT9cScCondCls(tail(cls), psub, tsub, targets, tail(br), cons(head(br), acc));
  }
}

/**
 * Capture-avoiding, scope-aware substitution for trait contracts: renames free trait parameters via `psub`
 * (alpha-renaming any colliding local binder), substitutes type annotations via `tsub` only, and preserves quotes.
 */
// local
/** @param {unknown} e @param {ReadonlyMap<string, unknown>} psub @param {ReadonlyMap<string, unknown>} tsub @param {ReadonlyMap<string, boolean>} targets @param {bigint} seq @returns {[unknown, bigint]} */
function xalT9cSubstContract(e, psub, tsub, targets, seq) {
  if ((symbolp(e) && (!(e === null)))) {
    const low = stringDowncase(al_str(e));
    return cons((psub.has(low) ? (psub.get(low) ?? null) : e), seq);
  } else if ((!pairp(e))) {
    return cons(e, seq);
  } else if ((!al_truthy(xalProperListP(e)))) {
    return cons(e, seq);
  } else if ((al_eq(head(e), sym("quote")) ||
    al_eq(head(e), sym("quasiquote")) ||
    al_eq(head(e), sym("__xa_vec_lit")))) {
    return cons(e, seq);
  } else {
    const hn = xalT9cHead(e);
    if (((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) && pairp(tail(e)))) {
      const br = xalT9cScBinds(head(tail(e)), psub, psub, tsub, targets, al_equal(hn, "let*"), seq, null);
      const bod = xalT9cScList(tail(tail(e)), al_at(br, 1n), tsub, al_at(br, 2n), al_at(br, 3n), null);
      return cons(cons(head(e), cons(al_at(br, 0n), head(bod))), tail(bod));
    } else if ((al_equal(hn, "lambda") && pairp(tail(e)))) {
      const pr = xalT9cScBinders(head(tail(e)), psub, tsub, targets, seq, null);
      const rest = tail(tail(e));
      const hasr = (pairp(rest) && (al_eq(head(rest), sym("->")) && pairp(tail(rest))));
      const pre = (al_truthy(hasr) ? [sym("->"), xalT9cSubst(nth(1n, rest), tsub)] : null);
      const bod = xalT9cScList((al_truthy(hasr) ? tail(tail(rest)) : rest), al_at(pr, 1n), tsub, al_at(pr, 2n), al_at(pr, 3n), null);
      return cons(cons(head(e), cons(al_at(pr, 0n), xalAppendFast(pre, head(bod)))), tail(bod));
    } else if (((al_equal(hn, "bind") || al_equal(hn, "mv-let")) && pairp(tail(e)) && pairp(tail(tail(e))))) {
      const prod = xalT9cSubstContract(nth(2n, e), psub, tsub, targets, seq);
      const pr = xalT9cScBinders(head(tail(e)), psub, tsub, targets, tail(prod), null);
      const bod = xalT9cScList(tail(tail(tail(e))), al_at(pr, 1n), tsub, al_at(pr, 2n), al_at(pr, 3n), null);
      return cons(cons(head(e), cons(al_at(pr, 0n), cons(head(prod), head(bod)))), tail(bod));
    } else if ((al_equal(hn, "match") && pairp(tail(e)))) {
      const sr = xalT9cSubstContract(head(tail(e)), psub, tsub, targets, seq);
      const cr = xalT9cScMatchCls(tail(tail(e)), psub, tsub, targets, tail(sr), null);
      return cons(cons(head(e), cons(head(sr), head(cr))), tail(cr));
    } else if ((al_equal(hn, "case") && pairp(tail(e)))) {
      const sr = xalT9cSubstContract(head(tail(e)), psub, tsub, targets, seq);
      const cr = xalT9cScCaseCls(tail(tail(e)), psub, tsub, targets, tail(sr), null);
      return cons(cons(head(e), cons(head(sr), head(cr))), tail(cr));
    } else if (al_equal(hn, "cond")) {
      const cr = xalT9cScCondCls(tail(e), psub, tsub, targets, seq, null);
      return cons(cons(head(e), head(cr)), tail(cr));
    } else if (symbolp(head(e))) {
      const ar = xalT9cScList(tail(e), psub, tsub, targets, seq, null);
      return cons(cons(head(e), head(ar)), tail(ar));
    } else {
      return xalT9cScList(e, psub, tsub, targets, seq, null);
    }
  }
}

/** Lowercase hex digit of one nibble, the alphabet of the `z<hh>` escape of the shared naming contract. */
// local
/** @param {bigint} v @returns {string} */
function xalT9cHex(v) {
  return al_sub("0123456789abcdef", v, al_wrap((v + 1n)));
}

/** Z-encodes one lowercased name component in O(N) time using chunk accumulation and `bytes-concat`. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} seg @returns {string} */
function xalT9cZencLoop(s, i, n, seg, acc) {
  if ((i >= n)) {
    if (((acc === null) && (seg === 0n))) {
      return s;
    } else {
      return bytesConcat(reverse(((seg < n) ? cons(al_sub(s, seg, n), acc) : acc)));
    }
  } else {
    const c = al_at(s, i);
    if (((!(c === 122n)) && (((c >= 97n) && (c <= 122n)) || ((c >= 48n) && (c <= 57n))))) {
      return xalT9cZencLoop(s, al_wrap((i + 1n)), n, seg, acc);
    } else {
      const acc1 = ((i > seg) ? cons(al_sub(s, seg, i), acc) : acc);
      const esc = ((c === 122n) ? "zz" : ("z" + xalT9cHex((c >> 4n)) + xalT9cHex((c & 15n))));
      return xalT9cZencLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), cons(esc, acc1));
    }
  }
}

/** Z-encoded component of a generated name. */
// local
/** @param {string} s @returns {string} */
function xalT9cZenc(s) {
  return xalT9cZencLoop(s, 0n, al_len(s), 0n, null);
}

/**
 * The compiler's impl helper name `__xat_impl_<trait>_<type>_<method>`, so an extracted theorem names the very
 * function the compiled binary calls.  The trait component carries the qualified `m/ord`, while the method
 * component uses the unqualified BASE name `cmp`, matching `xa-tr-base-name`.
 */
// local
/** @param {string} tlow @param {string} ty @param {string} mlow @returns {string} */
function xalT9cImplName(tlow, ty, mlow) {
  return stringToSymbol(("__xat_impl_" + xalT9cZenc(tlow) + "_" + xalT9cZenc(ty) + "_" + xalT9cZenc(xalT9cBaseName(mlow))));
}

/**
 * Checks one impl member against its trait method and lowers it to a concrete `__xat_impl_...` defun whose
 * trait contracts, renamed positionally without variable capture, precede the impl's own contracts and body.
 */
// local
/** @param {unknown} mem @param {readonly unknown[]} trec @param {string} tlow @param {string} ctys @param {unknown} hty @param {string} what @returns {XalRespair} */
function xalT9cLowerMember(mem, trec, tlow, ctys, hty, what) {
  return xalLetOk(
    (mr(xalT9cParseMember(mem, what)))(),
    (() => {
      const mlow = stringDowncase(al_str(al_at(mr, 0n)));
      const tm = xalT9cFindMethod(al_at(trec, 2n), mlow);
      if ((tm === null)) {
        return cons(null, ("Trait error: " + what + " defines unknown method " + mlow));
      } else if ((!(xalProperListLen(al_at(mr, 1n)) === xalProperListLen(al_at(tm, 1n))))) {
        return cons(null, ("Trait error: " + what + " method " + mlow + " has the wrong parameter count"));
      } else {
        const tsub = mapPut(new Map(), stringDowncase(al_str(al_at(trec, 1n))), hty);
        const wantp = xalT9cSubst(al_at(tm, 1n), tsub);
        const wantr = xalT9cSubst(al_at(tm, 2n), tsub);
        if ((!(al_truthy(xalT9cParamTypesEqP(wantp, al_at(mr, 1n)))))) {
          return cons(
            null,
            ("Trait error: " + what + " method " + mlow + " has a parameter type that differs from the trait signature")
          );
        } else if ((!(al_truthy(xalT9cTypeEqP(wantr, al_at(mr, 2n)))))) {
          return cons(
            null,
            ("Trait error: " + what + " method " + mlow + " has a return type that differs from the trait signature")
          );
        } else {
          const psub = xalT9cContractSub(al_at(tm, 1n), al_at(mr, 1n), new Map());
          const targets = xalT9cContractTargets(al_at(mr, 1n), new Map());
          const tcs = head(xalT9cScList(al_at(tm, 3n), psub, tsub, targets, 0n, null));
          const nm = xalT9cImplName(tlow, ctys, mlow);
          return cons(
            true,
            cons(
              mlow,
              cons(
                sym("def"),
                cons(
                  nm,
                  cons(
                    al_at(mr, 1n),
                    cons(
                      sym("->"),
                      cons(al_at(mr, 2n), xalAppendFast(tcs, xalAppendFast(al_at(mr, 3n), al_at(mr, 4n))))
                    )
                  )
                )
              )
            )
          );
        }
      }
    })()
  );
}

/** Lowers every member of one impl block in source order, rejecting duplicate members. */
// local
/** @param {unknown} ms @param {readonly unknown[]} trec @param {string} tlow @param {string} ctys @param {unknown} hty @param {string} what @param {ReadonlyMap<string, boolean>} got @param {readonly unknown[]} acc @returns {XalRespair} */
function xalT9cLowerMembers(ms, trec, tlow, ctys, hty, what, got, acc) {
  if ((ms === null)) {
    return cons(true, cons(reverse(acc), got));
  } else if ((!pairp(ms))) {
    return cons(null, ("Trait error: malformed member list in " + what));
  } else {
    return xalLetOk(
      (lr(xalT9cLowerMember(head(ms), trec, tlow, ctys, hty, what)))(),
      (
        got.has(head(lr))
          ? cons(null, ("Trait error: duplicate member " + head(lr) + " in " + what))
          : xalT9cLowerMembers(tail(ms), trec, tlow, ctys, hty, what, mapPut(got, head(lr), true), cons(tail(lr), acc))
      )
    );
  }
}

/** The lowercased supertrait names of a parsed trait record (empty for a trait with no `:super`). */
// local
/** @param {readonly unknown[]} trec @returns {readonly string[]} */
function xalT9cTraitSupers(trec) {
  if ((al_len(trec) >= 4n)) {
    return al_at(trec, 3n);
  } else {
    return null;
  }
}

/** The default body of a trait method record, or nil for a bodyless spec. */
// local
/** @param {readonly unknown[]} m @returns {unknown} */
function xalT9cMethodBody(m) {
  if ((al_len(m) >= 5n)) {
    return al_at(m, 4n);
  } else {
    return null;
  }
}

/**
 * Worklist closure over the supertrait relation: every name must be a declared trait, and the bounded fuel
 * makes the walk total even on a malformed table.
 */
// local
/** @param {readonly string[]} work @param {ReadonlyMap<string, unknown>} traits @param {bigint} fuel @param {ReadonlyMap<string, boolean>} seen @param {readonly string[]} acc @returns {XalRespair} */
function xalT9cClosureLoop(work, traits, fuel, seen, acc) {
  if ((work === null)) {
    return cons(true, reverse(acc));
  } else if ((fuel <= 0n)) {
    return cons(null, "Trait error: supertrait chain is too deep");
  } else if ((!traits.has(head(work)))) {
    return cons(null, ("Trait error: undeclared supertrait " + head(work)));
  } else if (seen.has(head(work))) {
    return xalT9cClosureLoop(tail(work), traits, al_wrap((fuel - 1n)), seen, acc);
  } else {
    return xalT9cClosureLoop(xalAppendFast(xalT9cTraitSupers((traits.get(head(work)) ?? null)), tail(work)), traits, al_wrap((fuel - 1n)), mapPut(seen, head(work), true), cons(head(work), acc));
  }
}

/** Transitive supertrait closure of one trait's direct supertraits. */
// local
/** @param {string} tlow @param {ReadonlyMap<string, unknown>} traits @returns {XalRespair} */
function xalT9cSupersOf(tlow, traits) {
  return xalT9cClosureLoop(xalT9cTraitSupers((traits.get(tlow) ?? null)), traits, 512n, new Map(), null);
}

/** Rejects an undeclared supertrait and any supertrait cycle (a trait that is its own supertrait). */
// local
/** @param {readonly string[]} keys @param {ReadonlyMap<string, unknown>} traits @returns {XalRespair} */
function xalT9cCheckSupers(keys, traits) {
  if ((keys === null)) {
    return cons(true, null);
  } else {
    return xalLetOk(
      (cl(xalT9cSupersOf(head(keys), traits)))(),
      (
        al_truthy(xalT9cStrMemP(head(keys), cl))
          ? cons(null, ("Trait error: supertrait cycle involving trait " + head(keys)))
          : xalT9cCheckSupers(tail(keys), traits)
      )
    );
  }
}

/**
 * Collects every `(impl (Trait Ty) ...)` pair of the program, so an impl's supertrait obligations can be
 * checked against impls declared later in the file.
 */
// local
/** @param {unknown} forms @param {ReadonlyMap<string, boolean>} mts @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xalT9cImplPairs(forms, mts, acc) {
  if ((!pairp(forms))) {
    return reverse(acc);
  } else {
    const f = head(forms);
    if (((!(al_eq(xalT9cKind(f), sym("impl")))) || al_truthy(xalT9cParamImplP(f)))) {
      return xalT9cImplPairs(tail(forms), mts, acc);
    } else {
      const hdr = ((al_truthy(xalProperListP(f)) && pairp(tail(f))) ? head(tail(f)) : null);
      return xalT9cImplPairs(tail(forms), mts, ((!(pairp(hdr) &&
        al_truthy(xalProperListP(hdr)) &&
        (xalProperListLen(hdr) === 2n) &&
        symbolp(head(hdr)) &&
        (!(head(hdr) === null)))) ? acc : ((symbolp(nth(1n, hdr)) && (!(nth(1n, hdr) === null))) ? cons(cons(stringDowncase(al_str(head(hdr))), stringDowncase(al_str(nth(1n, hdr)))), acc) : (pairp(nth(1n, hdr)) ? cons(
        cons(stringDowncase(al_str(head(hdr))), xalT9cTyKey(xalT9cTyOf(nth(1n, hdr), new Map(), mts))),
        acc
      ) : acc))));
    }
  }
}

/** Tests membership of a `(trait . type)` impl pair in the program's collected impl list. */
// local
/** @param {string} tlow @param {string} ty @param {readonly unknown[]} ps @returns {boolean} */
function xalT9cPairMemP(tlow, ty, ps) {
  if ((ps === null)) {
    return null;
  } else if ((al_equal(head(head(ps)), tlow) && al_equal(tail(head(ps)), ty))) {
    return true;
  } else {
    return xalT9cPairMemP(tlow, ty, tail(ps));
  }
}

/** Every supertrait of an implemented trait must itself be implemented for the same concrete type. */
// local
/** @param {readonly string[]} sups @param {string} ty @param {string} tlow @param {readonly unknown[]} ps @returns {XalRespair} */
function xalT9cCheckSuperImpls1(sups, ty, tlow, ps) {
  if ((sups === null)) {
    return cons(true, null);
  } else if (al_truthy(xalT9cPairMemP(head(sups), ty, ps))) {
    return xalT9cCheckSuperImpls1(tail(sups), ty, tlow, ps);
  } else {
    return cons(
      null,
      ("Trait error: impl of trait " + tlow + " for " + ty + " needs an impl of its supertrait " + head(sups) + " for " + ty)
    );
  }
}

/** Checks the supertrait obligation of every impl in the program. */
// local
/** @param {readonly unknown[]} ps @param {readonly unknown[]} all @param {ReadonlyMap<string, unknown>} traits @returns {XalRespair} */
function xalT9cCheckSuperImpls(ps, all, traits) {
  if ((ps === null)) {
    return cons(true, null);
  } else {
    const tlow = head(head(ps));
    if ((!traits.has(tlow))) {
      return xalT9cCheckSuperImpls(tail(ps), all, traits);
    } else {
      return xalLetOk(
        (sups(xalT9cSupersOf(tlow, traits)))(_r(xalT9cCheckSuperImpls1(sups, tail(head(ps)), tlow, all))),
        xalT9cCheckSuperImpls(tail(ps), all, traits)
      );
    }
  }
}

/**
 * Instantiates every trait default method an impl omitted, at the impl's concrete type, and lowers it like an
 * ordinary member so the trait's contracts are verified at that type; a bodyless method stays mandatory.
 */
// local
/** @param {readonly unknown[]} ms @param {readonly unknown[]} trec @param {string} tlow @param {string} ctys @param {unknown} hty @param {string} what @param {ReadonlyMap<string, boolean>} got @param {readonly unknown[]} acc @returns {XalRespair} */
function xalT9cAddDefaults(ms, trec, tlow, ctys, hty, what, got, acc) {
  if ((ms === null)) {
    return cons(true, reverse(acc));
  } else if (got.has(stringDowncase(al_str(al_at(head(ms), 0n))))) {
    return xalT9cAddDefaults(tail(ms), trec, tlow, ctys, hty, what, got, acc);
  } else if ((xalT9cMethodBody(head(ms)) === null)) {
    return cons(
      null,
      ("Trait error: " + what + " is missing method " + stringDowncase(al_str(al_at(head(ms), 0n))))
    );
  } else {
    const m = head(ms);
    const tvlow = stringDowncase(al_str(al_at(trec, 1n)));
    const tsub = mapPut(new Map(), tvlow, hty);
    const tvset = mapPut(new Map(), tvlow, true);
    const nps = xalT9cSubstBinders(al_at(m, 1n), tsub, null);
    const nret = xalT9cSubst(al_at(m, 2n), tsub);
    return xalLetOk(
      (nbody(xalT9cInstList(xalT9cMethodBody(m), tsub, tvset, null)))(),
      (() => {
        const synth = cons(sym("def"), cons(al_at(m, 0n), cons(nps, cons(sym("->"), cons(nret, nbody)))));
        return xalLetOk(
          (lr(xalT9cLowerMember(synth, trec, tlow, ctys, hty, what)))(),
          xalT9cAddDefaults(tail(ms), trec, tlow, ctys, hty, what, got, cons(tail(lr), acc))
        );
      })()
    );
  }
}

/**
 * Validates an `(impl (Trait Ty) def ...)` block and returns its key together with the generated defuns.
 * `Ty` is a type NAME or, for a monomorphized parameterized impl, a concrete container type expression
 * whose canonical key (`(list i64)`) becomes the type component of the lowered helper names.
 */
// local
/** @param {unknown} f @param {ReadonlyMap<string, unknown>} traits @param {ReadonlyMap<string, boolean>} impls @param {ReadonlyMap<string, boolean>} mts @param {boolean} gen @returns {XalRespair} */
function xalT9cLowerImpl(f, traits, impls, mts, gen) {
  const hdr = ((al_truthy(xalProperListP(f)) && pairp(tail(f))) ? head(tail(f)) : null);
  if ((!(al_truthy(xalProperListP(f)) && (xalProperListLen(f) >= 2n)))) {
    return cons(null, "Trait error: malformed impl block");
  } else if ((!(pairp(hdr) &&
    al_truthy(xalProperListP(hdr)) &&
    (xalProperListLen(hdr) === 2n) &&
    symbolp(head(hdr)) &&
    (!(head(hdr) === null)) &&
    ((symbolp(nth(1n, hdr)) && (!(nth(1n, hdr) === null))) ||
      (pairp(nth(1n, hdr)) && al_truthy(xalProperListP(nth(1n, hdr)))))))) {
    return cons(null, "Trait error: malformed impl header, expected (TraitName ConcreteType)");
  } else {
    const tlow = stringDowncase(al_str(head(hdr)));
    const hty = nth(1n, hdr);
    const cty = xalT9cTyOf(hty, new Map(), mts);
    const ctys = (symbolp(hty) ? stringDowncase(al_str(hty)) : ((cty === null) ? formatSexp(hty) : xalT9cTyKey(cty)));
    const what = ("impl (" + tlow + " " + ctys + ")");
    const key = (tlow + "/" + ctys);
    if ((!traits.has(tlow))) {
      return cons(null, ("Trait error: impl of undeclared trait " + tlow));
    } else if ((!(al_truthy(xalT9cConcreteTyP(cty, mts)) ||
      (al_truthy(gen) && al_truthy(xalT9cContainerTyP(cty, mts)))))) {
      return cons(
        null,
        ("Trait error: unmodeled trait type " + ctys + "; only i64, bool, str and declared pure struct or data types whose fields are" + " themselves modelled may carry an impl, and a container type only through a" + " parameterized impl")
      );
    } else if (impls.has(key)) {
      return cons(null, ("Trait error: duplicate impl of trait " + tlow + " for " + ctys));
    } else {
      const trec = (traits.get(tlow) ?? null);
      return xalLetOk(
        (lr(xalT9cLowerMembers(tail(tail(f)), trec, tlow, ctys, hty, what, new Map(), null)))(),
        xalLetOk(
          (dr(xalT9cAddDefaults(al_at(trec, 2n), trec, tlow, ctys, hty, what, tail(lr), null)))(),
          cons(true, cons(key, xalAppendFast(head(lr), dr)))
        )
      );
    }
  }
}

/** Validates one type variable's list of trait bounds `(Trait1 Trait2 ...)`, rejecting undeclared or duplicate bounds. */
// local
/** @param {unknown} ts @param {string} fname @param {unknown} tv @param {ReadonlyMap<string, unknown>} traits @param {ReadonlyMap<string, boolean>} seen @param {readonly string[]} acc @returns {XalRespair} */
function xalT9cParseBounds(ts, fname, tv, traits, seen, acc) {
  if ((!pairp(ts))) {
    return cons(true, reverse(acc));
  } else {
    const tn = head(ts);
    const tlow = ((symbolp(tn) && (!(tn === null))) ? stringDowncase(al_str(tn)) : "");
    if ((!traits.has(tlow))) {
      return cons(
        null,
        ("Trait error: generic " + al_str(fname) + " constrains " + al_str(tv) + " by undeclared trait " + al_str(tn))
      );
    } else if (seen.has(tlow)) {
      return cons(
        null,
        ("Trait error: duplicate trait constraint " + tlow + " on " + al_str(tv) + " in generic " + al_str(fname))
      );
    } else {
      return xalT9cParseBounds(tail(ts), fname, tv, traits, mapPut(seen, tlow, true), cons(tlow, acc));
    }
  }
}

/**
 * Closes a type variable's declared trait bounds under the supertrait relation: a bound `Ord` whose
 * `:super` names `Eq` grants `Eq` on that variable inside the constrained generic.
 */
// local
/** @param {readonly string[]} bs @param {ReadonlyMap<string, unknown>} traits @returns {XalRespair} */
function xalT9cCloseBounds(bs, traits) {
  if ((bs === null)) {
    return cons(true, bs);
  } else {
    return xalT9cClosureLoop(bs, traits, 512n, new Map(), null);
  }
}

/**
 * Parses a constrained generic header, partitioning `(tyvar Trait ...)` constraints from preserved `!e` binders
 * and rejecting a bare value type parameter or a constraint naming an undeclared or duplicate trait.
 */
// local
/** @param {unknown} xs @param {string} fname @param {ReadonlyMap<string, unknown>} traits @param {ReadonlyMap<string, boolean>} seen @param {readonly unknown[]} cacc @param {readonly unknown[]} eacc @returns {XalRespair} */
function xalT9cParseHdr(xs, fname, traits, seen, cacc, eacc) {
  if ((xs === null)) {
    return cons(true, cons(reverse(cacc), reverse(eacc)));
  } else if ((!pairp(xs))) {
    return cons(null, ("Trait error: malformed header of generic " + al_str(fname)));
  } else if (al_truthy(xalSymBangP(head(xs)))) {
    if ((!al_truthy(xalEffVarSymP(head(xs))))) {
      return cons(
        null,
        ("Trait error: invalid effect binder " + al_str(head(xs)) + " in generic " + al_str(fname))
      );
    } else {
      return xalT9cParseHdr(tail(xs), fname, traits, seen, cacc, cons(head(xs), eacc));
    }
  } else if ((!(pairp(head(xs)) && al_truthy(xalProperListP(head(xs))) && (xalProperListLen(head(xs)) >= 2n)))) {
    return cons(
      null,
      ("Trait error: every type parameter of constrained generic " + al_str(fname) + " must be a (tyvar Trait ...) constraint")
    );
  } else {
    const tv = head(head(xs));
    if ((!al_truthy(xalTparamSymValidP(tv)))) {
      return cons(
        null,
        ("Trait error: invalid constrained type parameter " + al_str(tv) + " in generic " + al_str(fname))
      );
    } else if (seen.has(stringDowncase(al_str(tv)))) {
      return cons(null, ("Trait error: duplicate type parameter " + al_str(tv) + " in generic " + al_str(fname)));
    } else {
      return xalLetOk(
        (bnds0(xalT9cParseBounds(tail(head(xs)), fname, tv, traits, new Map(), null)))(bnds(xalT9cCloseBounds(bnds0, traits))),
        xalT9cParseHdr(tail(xs), fname, traits, mapPut(seen, stringDowncase(al_str(tv)), true), cons(cons(tv, bnds), cacc), eacc)
      );
    }
  }
}

/**
 * True for a type expression built only from proper lists: a dotted one is refused rather than carried into
 * substitution, where it would crash the pass instead of failing closed.
 */
// local
/** @param {unknown} ty @returns {boolean} */
function xalT9cTyProperP(ty) {
  if ((!pairp(ty))) {
    return true;
  } else if ((!al_truthy(xalProperListP(ty)))) {
    return null;
  } else {
    return xalT9cTyProperListP(ty);
  }
}

/** Component check of `xal-t9c-ty-proper-p`. */
// local
/** @param {unknown} xs @returns {boolean} */
function xalT9cTyProperListP(xs) {
  if ((xs === null)) {
    return true;
  } else if ((!pairp(xs))) {
    return null;
  } else if ((!al_truthy(xalT9cTyProperP(head(xs))))) {
    return null;
  } else {
    return xalT9cTyProperListP(tail(xs));
  }
}

/** Refuses a constrained generic whose parameter list carries a type expression this pass cannot substitute. */
// local
/** @param {unknown} ps @param {string} fname @returns {XalRespair} */
function xalT9cParamsProperP(ps, fname) {
  if ((!pairp(ps))) {
    return cons(true, true);
  } else if ((pairp(head(ps)) &&
    al_truthy(xalProperListP(head(ps))) &&
    (xalProperListLen(head(ps)) >= 2n) &&
    (!(al_truthy(xalT9cTyProperP(nth(1n, head(ps)))))))) {
    return cons(null, ("Trait error: malformed parameter type in constrained generic " + al_str(fname)));
  } else {
    return xalT9cParamsProperP(tail(ps), fname);
  }
}

/** Parses a constrained generic def into `(vec keyword name constraints effects params signature tail)`. */
// local
/** @param {unknown} f @param {ReadonlyMap<string, unknown>} traits @param {ReadonlyMap<string, boolean>} decls @returns {XalRespair} */
function xalT9cParseGeneric(f, traits, decls) {
  const hdr = ((al_truthy(xalProperListP(f)) && pairp(tail(f))) ? head(tail(f)) : null);
  if ((!(al_truthy(xalProperListP(f)) &&
    (xalProperListLen(f) >= 4n) &&
    pairp(hdr) &&
    al_truthy(xalProperListP(hdr)) &&
    symbolp(head(hdr)) &&
    (!(head(hdr) === null)) &&
    (!(al_eq(head(hdr), true)))))) {
    return cons(null, "Trait error: malformed constrained generic def");
  } else {
    const fname = head(hdr);
    if ((al_truthy(xalT9cReservedNameP(fname)) || decls.has(stringDowncase(al_str(fname))))) {
      return cons(
        null,
        ("Trait error: reserved name: constrained generic " + al_str(fname) + " shadows a builtin, special form, declaration keyword, type name" + " or another declaration of this program")
      );
    } else {
      return xalLetOk(
        (_pp(xalT9cParamsProperP(nth(2n, f), fname)))(hr(xalT9cParseHdr(tail(hdr), fname, traits, new Map(), null, null))),
        (() => {
          const rest = tail(tail(tail(f)));
          const n1 = ((pairp(rest) && al_eq(head(rest), sym("->")) && pairp(tail(rest))) ? 2n : 0n);
          const sp1 = xalT9cSplitAt(rest, n1, null);
          const n2 = ((pairp(tail(sp1)) && al_truthy(xalT9cEffSpecP(head(tail(sp1))))) ? 1n : 0n);
          const sp2 = xalT9cSplitAt(tail(sp1), n2, null);
          return cons(
            true,
            [head(f), fname, head(hr), tail(hr), nth(2n, f), xalAppendFast(head(sp1), head(sp2)), tail(sp2)]
          );
        })()
      );
    }
  }
}

/** Maps each constrained type variable to its concrete instantiation for one product combination. */
// local
/** @param {readonly unknown[]} cs @param {readonly string[]} tys @param {ReadonlyMap<string, unknown>} sub @returns {ReadonlyMap<string, unknown>} */
function xalT9cBuildSub(cs, tys, sub) {
  if (((cs === null) || (tys === null))) {
    return sub;
  } else {
    return xalT9cBuildSub(tail(cs), tail(tys), mapPut(sub, stringDowncase(al_str(head(head(cs)))), stringToSymbol(head(tys))));
  }
}

/** Set of a generic's constrained type variables mapped to their lists of required trait names. */
// local
/** @param {readonly unknown[]} cs @param {ReadonlyMap<string, unknown>} acc @returns {ReadonlyMap<string, unknown>} */
function xalT9cTvset(cs, acc) {
  if ((cs === null)) {
    return acc;
  } else {
    return xalT9cTvset(tail(cs), mapPut(acc, stringDowncase(al_str(head(head(cs)))), tail(head(cs))));
  }
}

/** Collects z-encoded instance type suffixes in O(N) time. */
// local
/** @param {readonly string[]} tys @returns {readonly string[]} */
function xalT9cInstParts(tys, acc) {
  if ((tys === null)) {
    return reverse(acc);
  } else {
    return xalT9cInstParts(tail(tys), cons(xalT9cZenc(head(tys)), cons("_", acc)));
  }
}

/** Builds the locked instance name `<fname>__xat_<ty1>[_<ty2>...]`. */
// local
/** @param {string} fname @param {readonly string[]} tys @param {string} acc @returns {string} */
function xalT9cInstName(fname, tys, acc) {
  return bytesConcat(cons(al_str(fname), cons("__xat", cons(acc, xalT9cInstParts(tys, null)))));
}

/** Rewrites a binder's declared type while leaving the bound name alone (supporting inline-refined params too). */
// local
/** @param {unknown} bv @param {ReadonlyMap<string, unknown>} sub @returns {unknown} */
function xalT9cSubstBinder(bv, sub) {
  if ((pairp(bv) && al_truthy(xalProperListP(bv)) && (xalProperListLen(bv) === 2n))) {
    return [head(bv), xalT9cSubst(nth(1n, bv), sub)];
  } else if ((pairp(bv) && al_truthy(xalProperListP(bv)) && (xalProperListLen(bv) === 3n))) {
    return [head(bv), xalT9cSubst(nth(1n, bv), sub), nth(2n, bv)];
  } else {
    return bv;
  }
}

/** Substitutes the declared type of every typed entry in a parameter or binder list. */
// local
/** @param {unknown} ps @param {ReadonlyMap<string, unknown>} sub @param {readonly unknown[]} acc @returns {unknown} */
function xalT9cSubstBinders(ps, sub, acc) {
  if ((!pairp(ps))) {
    return xalRevAppend(acc, ps);
  } else {
    return xalT9cSubstBinders(tail(ps), sub, cons(xalT9cSubstBinder(head(ps), sub), acc));
  }
}

/**
 * Instantiates a generic body: type variables are replaced inside type annotations only, and one found in a
 * value position fails closed instead of silently becoming a concrete type name.
 */
// local
/** @param {unknown} e @param {ReadonlyMap<string, unknown>} sub @param {ReadonlyMap<string, unknown>} tvset @returns {XalRespair} */
function xalT9cInstExpr(e, sub, tvset) {
  if ((symbolp(e) && (!(e === null)) && tvset.has(stringDowncase(al_str(e))))) {
    return cons(
      null,
      ("Trait error: type variable " + stringDowncase(al_str(e)) + " used in a value position of a constrained generic")
    );
  } else if ((!pairp(e))) {
    return cons(true, e);
  } else if ((al_eq(head(e), sym("quote")) || al_eq(head(e), sym("quasiquote")))) {
    return cons(true, e);
  } else {
    const hn = xalT9cHead(e);
    if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let"))) {
      return xalT9cInstLet(e, sub, tvset);
    } else if (al_equal(hn, "lambda")) {
      return xalT9cInstLambda(e, sub, tvset);
    } else if ((al_equal(hn, "bind") || al_equal(hn, "mv-let"))) {
      return xalT9cInstBind(e, sub, tvset);
    } else {
      return xalT9cInstList(e, sub, tvset, null);
    }
  }
}

/** Instantiates each element of a form list, preserving any dotted tail. */
// local
/** @param {unknown} xs @param {ReadonlyMap<string, unknown>} sub @param {ReadonlyMap<string, unknown>} tvset @param {readonly unknown[]} acc @returns {XalRespair} */
function xalT9cInstList(xs, sub, tvset, acc) {
  if ((xs === null)) {
    return cons(true, reverse(acc));
  } else if ((!pairp(xs))) {
    return cons(true, xalRevAppend(acc, xs));
  } else {
    return xalLetOk(
      (r(xalT9cInstExpr(head(xs), sub, tvset)))(),
      xalT9cInstList(tail(xs), sub, tvset, cons(r, acc))
    );
  }
}

/** Instantiates a `let`-family form: binder annotations are substituted, initializers and body are walked. */
// local
/** @param {unknown} e @param {ReadonlyMap<string, unknown>} sub @param {ReadonlyMap<string, unknown>} tvset @returns {XalRespair} */
function xalT9cInstLet(e, sub, tvset) {
  if ((!pairp(tail(e)))) {
    return xalT9cInstList(e, sub, tvset, null);
  } else {
    return xalLetOk(
      (bs(xalT9cInstBinds(head(tail(e)), sub, tvset, null)))(body(xalT9cInstList(tail(tail(e)), sub, tvset, null))),
      cons(true, cons(head(e), cons(bs, body)))
    );
  }
}

/** Substitutes each typed binder's annotation and instantiates its initializer. */
// local
/** @param {unknown} bs @param {ReadonlyMap<string, unknown>} sub @param {ReadonlyMap<string, unknown>} tvset @param {readonly unknown[]} acc @returns {XalRespair} */
function xalT9cInstBinds(bs, sub, tvset, acc) {
  if ((!pairp(bs))) {
    return cons(true, xalRevAppend(acc, bs));
  } else if ((!(pairp(head(bs)) && al_truthy(xalProperListP(head(bs))) && (xalProperListLen(head(bs)) === 2n)))) {
    return xalLetOk(
      (r(xalT9cInstExpr(head(bs), sub, tvset)))(),
      xalT9cInstBinds(tail(bs), sub, tvset, cons(r, acc))
    );
  } else {
    return xalLetOk(
      (ir(xalT9cInstExpr(nth(1n, head(bs)), sub, tvset)))(),
      xalT9cInstBinds(tail(bs), sub, tvset, cons([xalT9cSubstBinder(head(head(bs)), sub), ir], acc))
    );
  }
}

/** Instantiates a lambda: parameter and return annotations are substituted, the body is walked. */
// local
/** @param {unknown} e @param {ReadonlyMap<string, unknown>} sub @param {ReadonlyMap<string, unknown>} tvset @returns {XalRespair} */
function xalT9cInstLambda(e, sub, tvset) {
  if ((!pairp(tail(e)))) {
    return cons(true, e);
  } else {
    const ps = xalT9cSubstBinders(head(tail(e)), sub, null);
    const rest = tail(tail(e));
    const hasr = (pairp(rest) && (al_eq(head(rest), sym("->")) && pairp(tail(rest))));
    const pre = (al_truthy(hasr) ? [sym("->"), xalT9cSubst(nth(1n, rest), sub)] : null);
    const body = (al_truthy(hasr) ? tail(tail(rest)) : rest);
    return xalLetOk(
      (br(xalT9cInstList(body, sub, tvset, null)))(),
      cons(true, cons(head(e), cons(ps, xalAppendFast(pre, br))))
    );
  }
}

/** Instantiates `bind` / `mv-let`: binder annotations are substituted, producer and body are walked. */
// local
/** @param {unknown} e @param {ReadonlyMap<string, unknown>} sub @param {ReadonlyMap<string, unknown>} tvset @returns {XalRespair} */
function xalT9cInstBind(e, sub, tvset) {
  if ((!(pairp(tail(e)) && pairp(tail(tail(e)))))) {
    return xalT9cInstList(e, sub, tvset, null);
  } else {
    return xalLetOk(
      (pr(xalT9cInstExpr(nth(2n, e), sub, tvset)))(br(xalT9cInstList(tail(tail(tail(e))), sub, tvset, null))),
      cons(true, cons(head(e), cons(xalT9cSubstBinders(head(tail(e)), sub, null), cons(pr, br))))
    );
  }
}

/** Builds one monomorphic instance of a constrained generic for a concrete type assignment. */
// local
/** @param {readonly unknown[]} g @param {readonly string[]} tys @returns {XalRespair} */
function xalT9cMakeInstance(g, tys) {
  const sub = xalT9cBuildSub(al_at(g, 2n), tys, new Map());
  const tvset = xalT9cTvset(al_at(g, 2n), new Map());
  const nm = stringToSymbol(xalT9cInstName(al_at(g, 1n), tys, ""));
  const hdr = ((al_at(g, 3n) === null) ? nm : cons(nm, al_at(g, 3n)));
  const ps = xalT9cSubstBinders(al_at(g, 4n), sub, null);
  const pre = xalT9cSubst(al_at(g, 5n), sub);
  return xalLetOk(
    (tail(xalT9cInstList(al_at(g, 6n), sub, tvset, null)))(),
    cons(true, cons(al_at(g, 0n), cons(hdr, cons(ps, xalAppendFast(pre, tail)))))
  );
}

/** True when `ty` implements every trait in `tr-list`. */
// local
/** @param {readonly string[]} trList @param {string} ty @param {ReadonlyMap<string, boolean>} impls @returns {boolean} */
function xalT9cHasAllImplsP(trList, ty, impls) {
  if ((trList === null)) {
    return true;
  } else if ((!(impls.has((head(trList) + "/" + ty))))) {
    return null;
  } else {
    return xalT9cHasAllImplsP(tail(trList), ty, impls);
  }
}

/** Concrete types implementing every trait in `tr-list`, in the locked i64, bool, str order. */
// local
/** @param {readonly string[]} trList @param {ReadonlyMap<string, boolean>} impls @param {readonly string[]} cands @param {readonly string[]} acc @returns {readonly string[]} */
function xalT9cImplTypes(trList, impls, cands, acc) {
  if ((cands === null)) {
    return reverse(acc);
  } else if (al_truthy(xalT9cHasAllImplsP(trList, head(cands), impls))) {
    return xalT9cImplTypes(trList, impls, tail(cands), cons(head(cands), acc));
  } else {
    return xalT9cImplTypes(trList, impls, tail(cands), acc);
  }
}

/** Per-constraint candidate type lists in header order; a constraint set with no common impl fails closed. */
// local
/** @param {readonly unknown[]} cs @param {ReadonlyMap<string, boolean>} impls @param {readonly string[]} cands @param {readonly unknown[]} acc @returns {XalRespair} */
function xalT9cCandLists(cs, impls, cands, acc) {
  if ((cs === null)) {
    return cons(true, reverse(acc));
  } else {
    const trList = tail(head(cs));
    const tys = xalT9cImplTypes(trList, impls, cands, null);
    if ((tys === null)) {
      return cons(null, ("Trait error: missing impl: trait " + head(trList) + " has no matching impl"));
    } else {
      return xalT9cCandLists(tail(cs), impls, cands, cons(tys, acc));
    }
  }
}

/** Prefixes one concrete type onto every tail combination of the cartesian product. */
// local
/** @param {string} h @param {readonly unknown[]} tails @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xalT9cProdCons(h, tails, acc) {
  if ((tails === null)) {
    return reverse(acc);
  } else {
    return xalT9cProdCons(h, tail(tails), cons(cons(h, head(tails)), acc));
  }
}

/** Joins each head type's expansions so the first type variable varies slowest. */
// local
/** @param {readonly string[]} heads @param {readonly unknown[]} tails @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xalT9cProdJoin(heads, tails, acc) {
  if ((heads === null)) {
    return acc;
  } else {
    return xalT9cProdJoin(tail(heads), tails, xalAppendFast(acc, xalT9cProdCons(head(heads), tails, null)));
  }
}

/** Cartesian product of the per-constraint type lists, in header order. */
// local
/** @param {readonly unknown[]} lists @returns {readonly unknown[]} */
function xalT9cProd(lists) {
  if ((lists === null)) {
    return [null];
  } else {
    return xalT9cProdJoin(head(lists), xalT9cProd(tail(lists)), null);
  }
}

/** Builds every instance of one combination list, keeping product order. */
// local
/** @param {readonly unknown[]} g @param {readonly unknown[]} combos @param {readonly unknown[]} acc @returns {XalRespair} */
function xalT9cMakeInstances(g, combos, acc) {
  if ((combos === null)) {
    return cons(true, reverse(acc));
  } else {
    return xalLetOk(
      (inst(xalT9cMakeInstance(g, head(combos))))(),
      xalT9cMakeInstances(g, tail(combos), cons(inst, acc))
    );
  }
}

/** Expands one constrained generic into its instances while enforcing the 64-instance per-program cap. */
// local
/** @param {readonly unknown[]} g @param {ReadonlyMap<string, boolean>} impls @param {readonly string[]} cands @param {bigint} budget @returns {XalRespair} */
function xalT9cExpandGeneric(g, impls, cands, budget) {
  return xalLetOk(
    (lists(xalT9cCandLists(al_at(g, 2n), impls, cands, null)))(),
    (
      (xalT9cProdCount(lists, 1n, budget) > budget)
        ? cons(null, "Trait error: constrained generic expansion exceeds the 64-instance per-program cap")
        : (() => {
          const combos = xalT9cProd(lists);
          const n = xalProperListLen(combos);
          if ((n > budget)) {
            return cons(null, "Trait error: constrained generic expansion exceeds the 64-instance per-program cap");
          } else {
            return xalLetOk(
              (insts(xalT9cMakeInstances(g, combos, null)))(),
              cons(true, cons(insts, al_wrap((budget - n))))
            );
          }
        })()
    )
  );
}

/** Size of the cartesian product, saturating at `cap` so a huge count is reported without being built. */
// local
/** @param {readonly unknown[]} lists @param {bigint} acc @param {bigint} cap @returns {bigint} */
function xalT9cProdCount(lists, acc, cap) {
  if ((lists === null)) {
    return acc;
  } else if ((acc > cap)) {
    return acc;
  } else {
    return xalT9cProdCount(tail(lists), al_wrap((acc * xalProperListLen(head(lists)))), cap);
  }
}

/** Membership check for a trait name inside one type variable's list of required trait bounds. */
// local
/** @param {string} s @param {unknown} xs @returns {boolean} */
function xalT9cStrMemP(s, xs) {
  if ((!pairp(xs))) {
    return null;
  } else if (al_equal(s, head(xs))) {
    return true;
  } else {
    return xalT9cStrMemP(s, tail(xs));
  }
}

/** True when every trait in `req` appears in `have`. */
// local
/** @param {readonly string[]} req @param {unknown} have @returns {boolean} */
function xalT9cBoundsSubsetP(req, have) {
  if ((req === null)) {
    return true;
  } else if ((!(al_truthy(xalT9cStrMemP(head(req), have))))) {
    return null;
  } else {
    return xalT9cBoundsSubsetP(tail(req), have);
  }
}

/** The scalars this extractor models exactly, the base case of every modelled type. */
// local
/** @param {unknown} s @returns {boolean} */
function xalT9cScalarTyP(s) {
  return (
    stringp(s) &&
    (al_equal(s, "i64") || (al_equal(s, "int") || (al_equal(s, "bool") || al_equal(s, "str"))))
  );
}

/** Canonical name of a declared type, type variable or scalar, or nil when the extractor does not model it. */
// local
/** @param {unknown} ty @param {ReadonlyMap<string, unknown>} tvmap @param {ReadonlyMap<string, boolean>} mts @returns {(string | null)} */
function xalT9cNamedTy(ty, tvmap, mts) {
  if ((!(symbolp(ty) && (!(ty === null)) && (!(al_eq(ty, true)))))) {
    return null;
  } else {
    const s = stringDowncase(al_str(ty));
    if (al_truthy(xalT9cScalarTyP(s))) {
      return s;
    } else if (tvmap.has(s)) {
      return s;
    } else if (mts.has(s)) {
      return s;
    } else {
      return null;
    }
  }
}

/**
 * Static type of a declared annotation for T9C dispatch: a scalar, a declared pure struct or data type, a
 * header type variable while checking a generic pre-substitution, one of the container shapes an element is
 * read back out of (`("list" T)`, `("vec" T)`, `("pair" A B)`), an optional `("?" T)` or map `("map" K V)` that
 * constrained-generic solving matches structurally, or nil (unknown), which fails closed.
 */
// local
/** @param {unknown} ty @param {ReadonlyMap<string, unknown>} tvmap @param {ReadonlyMap<string, boolean>} mts @returns {unknown} */
function xalT9cTyOf(ty, tvmap, mts) {
  if (symbolp(ty)) {
    return xalT9cNamedTy(ty, tvmap, mts);
  } else if ((!(pairp(ty) && al_truthy(xalProperListP(ty)) && symbolp(head(ty)) && (!(head(ty) === null))))) {
    return null;
  } else {
    const h = stringDowncase(al_str(head(ty)));
    const n = xalProperListLen(ty);
    if (((n === 2n) && al_equal(h, "list"))) {
      const e = xalT9cTyOf(nth(1n, ty), tvmap, mts);
      if ((e === null)) {
        return null;
      } else {
        return ["list", e];
      }
    } else if (((n === 2n) && al_equal(h, "pvec"))) {
      const e = xalT9cTyOf(nth(1n, ty), tvmap, mts);
      if ((e === null)) {
        return null;
      } else {
        return ["pvec", e];
      }
    } else if (((n === 2n) && al_equal(h, "vec"))) {
      const e = xalT9cTyOf(nth(1n, ty), tvmap, mts);
      if ((e === null)) {
        return null;
      } else {
        return ["vec", e];
      }
    } else if (((n === 3n) && al_equal(h, "vec") && numberp(nth(2n, ty)))) {
      const e = xalT9cTyOf(nth(1n, ty), tvmap, mts);
      if ((e === null)) {
        return null;
      } else {
        return ["vec", e];
      }
    } else if (((n === 3n) && al_equal(h, "pair"))) {
      const a = xalT9cTyOf(nth(1n, ty), tvmap, mts);
      const b = xalT9cTyOf(nth(2n, ty), tvmap, mts);
      if (((a === null) || (b === null))) {
        return null;
      } else {
        return ["pair", a, b];
      }
    } else if (((n === 2n) && al_equal(h, "?"))) {
      const e = xalT9cTyOf(nth(1n, ty), tvmap, mts);
      if ((e === null)) {
        return null;
      } else {
        return ["?", e];
      }
    } else if (((n === 3n) && al_equal(h, "map"))) {
      const k = xalT9cTyOf(nth(1n, ty), tvmap, mts);
      const v = xalT9cTyOf(nth(2n, ty), tvmap, mts);
      if (((k === null) || (v === null))) {
        return null;
      } else {
        return ["map", k, v];
      }
    } else if (((n === 2n) && pairp(head(tail(ty))))) {
      return xalT9cNamedTy(head(ty), tvmap, mts);
    } else {
      return null;
    }
  }
}

/** Head of a container type value produced by `xal-t9c-ty-of`, or the empty string for a named type. */
// local
/** @param {unknown} ty @returns {string} */
function xalT9cCtyHead(ty) {
  if ((pairp(ty) && al_truthy(xalProperListP(ty)) && stringp(head(ty)))) {
    return head(ty);
  } else {
    return "";
  }
}

/** Type `car` reads: the element of a list, or the left component of a pair. */
// local
/** @param {unknown} ty @returns {unknown} */
function xalT9cCarTy(ty) {
  const h = xalT9cCtyHead(ty);
  if ((al_equal(h, "list") || al_equal(h, "pvec"))) {
    return nth(1n, ty);
  } else if (al_equal(h, "pair")) {
    return nth(1n, ty);
  } else {
    return null;
  }
}

/** Type `cdr` returns: a list spine keeps its own type, a pair yields its right component. */
// local
/** @param {unknown} ty @returns {unknown} */
function xalT9cCdrTy(ty) {
  const h = xalT9cCtyHead(ty);
  if (al_equal(h, "list")) {
    return ty;
  } else if (al_equal(h, "pair")) {
    return nth(2n, ty);
  } else {
    return null;
  }
}

/** Element type `at` and `vec-ref` read out of a vector. */
// local
/** @param {unknown} ty @returns {unknown} */
function xalT9cVecElemTy(ty) {
  const h = xalT9cCtyHead(ty);
  if ((al_equal(h, "vec") || al_equal(h, "pvec"))) {
    return nth(1n, ty);
  } else {
    return null;
  }
}

/**
 * True for a concrete type a trait may be implemented at: a modelled scalar or a declared pure struct or
 * data type, never a container and never a type variable.
 */
// local
/** @param {unknown} s @param {ReadonlyMap<string, boolean>} mts @returns {boolean} */
function xalT9cConcreteTyP(s, mts) {
  return (stringp(s) ? al_or(xalT9cScalarTyP(s), () => al_bool(mts.has(s))) : null);
}

/**
 * Field types one struct declaration declares, with a readability flag: an unreadable field spec leaves the
 * whole declaration unmodelled rather than modelled with a guessed field.
 */
// local
/** @param {unknown} fs @param {readonly unknown[]} acc @returns {[boolean, unknown]} */
function xalT9cMtsSfields(fs, acc) {
  if ((fs === null)) {
    return cons(true, reverse(acc));
  } else if ((pairp(fs) && pairp(head(fs)) && pairp(head(head(fs))))) {
    const inner = xalT9cMtsSfields(head(fs), null);
    if ((head(inner) === null)) {
      return cons(null, null);
    } else {
      const rest = xalT9cMtsSfields(tail(fs), null);
      if ((head(rest) === null)) {
        return cons(null, null);
      } else {
        return cons(true, xalAppendFast(reverse(acc), xalAppendFast(tail(inner), tail(rest))));
      }
    }
  } else if ((!(pairp(fs) &&
    pairp(head(fs)) &&
    al_truthy(xalProperListP(head(fs))) &&
    (xalProperListLen(head(fs)) >= 2n) &&
    symbolp(head(head(fs))) &&
    (!(head(head(fs)) === null))))) {
    return cons(null, null);
  } else {
    return xalT9cMtsSfields(tail(fs), cons(xalT21aStripNtbase(nth(1n, head(fs))), acc));
  }
}

/** Flattens a grouped field list into the flat `(name type ...)` specs the operation tables index. */
// local
/** @param {unknown} fs @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xalT9cFlatFields(fs, acc) {
  if ((!pairp(fs))) {
    return reverse(acc);
  } else if ((pairp(head(fs)) && pairp(head(head(fs))))) {
    return xalT9cFlatFields(tail(fs), xalRevAppend(xalT9cFlatFields(head(fs), null), acc));
  } else {
    return xalT9cFlatFields(tail(fs), cons(xalT21aFlatField(head(fs)), acc));
  }
}

/** Field types of every variant of one data declaration, with the same readability flag. */
// local
/** @param {unknown} vars @param {readonly unknown[]} acc @returns {[boolean, unknown]} */
function xalT9cMtsDfields(vars, acc) {
  if ((vars === null)) {
    return cons(true, acc);
  } else if ((symbolp(head(vars)) && (!(head(vars) === null)) && (!(al_eq(head(vars), true))))) {
    return xalT9cMtsDfields(tail(vars), acc);
  } else if ((pairp(head(vars)) &&
    al_truthy(xalProperListP(head(vars))) &&
    symbolp(head(head(vars))) &&
    (!(head(head(vars)) === null)))) {
    const r = xalT9cMtsSfields(tail(head(vars)), null);
    if ((head(r) === null)) {
      return cons(null, null);
    } else {
      return xalT9cMtsDfields(tail(vars), xalAppendFast(acc, tail(r)));
    }
  } else {
    return cons(null, null);
  }
}

/**
 * Candidate declared types with their field types, in declaration order. A parameterized header or an
 * unreadable field shape is left out, so such a type is never modelled and every impl on it fails closed.
 */
// local
/** @param {unknown} forms @param {ReadonlyMap<string, unknown>} acc @param {readonly string[]} order @returns {[unknown, unknown]} */
function xalT9cMtsCands(forms, acc, order) {
  if ((!pairp(forms))) {
    return cons(acc, reverse(order));
  } else {
    const f = head(forms);
    const hn = xalT9cHead(f);
    const nm = (
      (pairp(f) &&
        pairp(tail(f)) &&
        symbolp(head(tail(f))) &&
        (!(head(tail(f)) === null)) &&
        (!(al_eq(head(tail(f)), true))))
        ? head(tail(f))
        : null
    );
    const r = ((nm === null) ? cons(null, null) : ((al_equal(hn, "struct") || al_equal(hn, "defstruct")) ? xalT9cMtsSfields(tail(tail(f)), null) : (al_equal(hn, "data") ? xalT9cMtsDfields(tail(tail(f)), null) : cons(null, null))));
    if ((head(r) === null)) {
      return xalT9cMtsCands(tail(forms), acc, order);
    } else {
      return xalT9cMtsCands(tail(forms), mapPut(acc, stringDowncase(al_str(nm)), tail(r)), cons(stringDowncase(al_str(nm)), order));
    }
  }
}

/** True when every field type of one candidate is a modelled scalar or a type still in the candidate set. */
// local
/** @param {unknown} tys @param {ReadonlyMap<string, boolean>} cur @returns {boolean} */
function xalT9cMtsFieldsOkP(tys, cur) {
  if ((tys === null)) {
    return true;
  } else if ((!(symbolp(head(tys)) &&
    (!(head(tys) === null)) &&
    (!(al_eq(head(tys), true))) &&
    al_truthy((() => {
      const s = stringDowncase(al_str(head(tys)));
      return al_or(xalT9cScalarTyP(s), () => al_bool(cur.has(s)));
    })())))) {
    return null;
  } else {
    return xalT9cMtsFieldsOkP(tail(tys), cur);
  }
}

/** One removal round over the surviving set, dropping every type that declares an unmodelled field type. */
// local
/** @param {readonly string[]} keys @param {ReadonlyMap<string, unknown>} cands @param {ReadonlyMap<string, boolean>} cur @param {ReadonlyMap<string, boolean>} acc @returns {ReadonlyMap<string, boolean>} */
function xalT9cMtsRound(keys, cands, cur, acc) {
  if ((keys === null)) {
    return acc;
  } else {
    return xalT9cMtsRound(tail(keys), cands, cur, (
      al_truthy(xalT9cMtsFieldsOkP(al_map_get_or(cands, head(keys), null), cur))
        ? mapPut(acc, head(keys), true)
        : acc
    ));
  }
}

/**
 * Greatest fixpoint of the removal round: one unmodelled field (a float, a container, an unknown name)
 * removes its owner and every type that reaches it, while recursive declarations of modelled fields survive.
 */
// local
/** @param {ReadonlyMap<string, unknown>} cands @param {ReadonlyMap<string, boolean>} cur @param {bigint} fuel @returns {ReadonlyMap<string, boolean>} */
function xalT9cMtsFix(cands, cur, fuel) {
  const nxt = xalT9cMtsRound(mapKeys(cur), cands, cur, new Map());
  if (((al_len(nxt) === al_len(cur)) || (fuel <= 0n))) {
    return nxt;
  } else {
    return xalT9cMtsFix(cands, nxt, al_wrap((fuel - 1n)));
  }
}

/** Seeds the fixpoint with every candidate name. */
// local
/** @param {readonly string[]} keys @param {ReadonlyMap<string, boolean>} acc @returns {ReadonlyMap<string, boolean>} */
function xalT9cMtsSeed(keys, acc) {
  if ((keys === null)) {
    return acc;
  } else {
    return xalT9cMtsSeed(tail(keys), mapPut(acc, head(keys), true));
  }
}

/** Keeps the declaration order of the modelled types, so monomorphization order stays deterministic. */
// local
/** @param {readonly string[]} order @param {ReadonlyMap<string, boolean>} mts @param {readonly string[]} acc @returns {readonly string[]} */
function xalT9cMtsKeep(order, mts, acc) {
  if ((order === null)) {
    return reverse(acc);
  } else if (mts.has(head(order))) {
    return xalT9cMtsKeep(tail(order), mts, cons(head(order), acc));
  } else {
    return xalT9cMtsKeep(tail(order), mts, acc);
  }
}

/** Declared struct and data types this extractor models exactly, as a set and in declaration order. */
// local
/** @param {unknown} forms @returns {[unknown, unknown]} */
function xalT9cMts(forms) {
  const cr = xalT9cMtsCands(forms, new Map(), null);
  const mts = xalT9cMtsFix(head(cr), xalT9cMtsSeed(tail(cr), new Map()), xalProperListLen(tail(cr)));
  return cons(mts, xalT9cMtsKeep(tail(cr), mts, null));
}

/** Result types of the accessors and functional updaters one struct declaration generates. */
// local
/** @param {string} nstr @param {unknown} nm @param {unknown} fs @param {ReadonlyMap<string, unknown>} tvmap @param {ReadonlyMap<string, boolean>} mts @param {ReadonlyMap<string, unknown>} acc @returns {ReadonlyMap<string, unknown>} */
function xalT9cSopFields(nstr, nm, fs, tvmap, mts, acc) {
  if ((fs === null)) {
    return acc;
  } else {
    const fnm = stringDowncase(al_str(head(head(fs))));
    const fty = xalT9cTyOf(nth(1n, head(fs)), tvmap, mts);
    return xalT9cSopFields(nstr, nm, tail(fs), tvmap, mts, mapPut(((fty === null) ? acc : mapPut(acc, (nstr + "-" + fnm), fty)), (nstr + "-with-" + fnm), nstr));
  }
}

/** Result types of the operations one data variant generates: its constructor, predicate and accessors. */
// local
/** @param {string} nstr @param {unknown} v @param {ReadonlyMap<string, unknown>} tvmap @param {ReadonlyMap<string, boolean>} mts @param {ReadonlyMap<string, unknown>} acc @returns {ReadonlyMap<string, unknown>} */
function xalT9cSopVar(nstr, v, tvmap, mts, acc) {
  if ((symbolp(v) && (!(v === null)) && (!(al_eq(v, true))))) {
    return mapPut(mapPut(acc, stringDowncase(al_str(v)), nstr), (stringDowncase(al_str(v)) + "-p"), "bool");
  } else {
    const vstr = stringDowncase(al_str(head(v)));
    return xalT9cSopVfields(vstr, xalT9cFlatFields(tail(v), null), tvmap, mts, mapPut(mapPut(acc, vstr, nstr), (vstr + "-p"), "bool"));
  }
}

/** Accessor result types of one data variant's fields. */
// local
/** @param {string} vstr @param {unknown} fs @param {ReadonlyMap<string, unknown>} tvmap @param {ReadonlyMap<string, boolean>} mts @param {ReadonlyMap<string, unknown>} acc @returns {ReadonlyMap<string, unknown>} */
function xalT9cSopVfields(vstr, fs, tvmap, mts, acc) {
  if ((fs === null)) {
    return acc;
  } else {
    const fnm = stringDowncase(al_str(head(head(fs))));
    const fty = xalT9cTyOf(nth(1n, head(fs)), tvmap, mts);
    return xalT9cSopVfields(vstr, tail(fs), tvmap, mts, ((fty === null) ? acc : mapPut(acc, (vstr + "-" + fnm), fty)));
  }
}

/**
 * Result types of every operation the readable struct and data declarations generate, so a trait call on a
 * field read or on a freshly constructed record resolves at the type the compiler gives it.
 */
// local
/** @param {unknown} forms @param {ReadonlyMap<string, boolean>} mts @param {ReadonlyMap<string, unknown>} acc @returns {ReadonlyMap<string, unknown>} */
function xalT9cSops(forms, mts, acc) {
  if ((!pairp(forms))) {
    return acc;
  } else {
    const f = head(forms);
    const hn = xalT9cHead(f);
    const nm = (
      (pairp(f) &&
        pairp(tail(f)) &&
        symbolp(head(tail(f))) &&
        (!(head(tail(f)) === null)) &&
        (!(al_eq(head(tail(f)), true))))
        ? head(tail(f))
        : null
    );
    const nstr = ((nm === null) ? "" : stringDowncase(al_str(nm)));
    if ((nm === null)) {
      return xalT9cSops(tail(forms), mts, acc);
    } else if ((al_equal(hn, "struct") || al_equal(hn, "defstruct"))) {
      const r = xalT9cMtsSfields(tail(tail(f)), null);
      if ((head(r) === null)) {
        return xalT9cSops(tail(forms), mts, acc);
      } else {
        return xalT9cSops(tail(forms), mts, xalT9cSopFields(nstr, nm, xalT9cFlatFields(tail(tail(f)), null), new Map(), mts, mapPut(mapPut(acc, stringDowncase(al_str(xalStructOpSymMake(nm))), nstr), (nstr + "-p"), "bool")));
      }
    } else if (al_equal(hn, "data")) {
      const r = xalT9cMtsDfields(tail(tail(f)), null);
      if ((head(r) === null)) {
        return xalT9cSops(tail(forms), mts, acc);
      } else {
        return xalT9cSops(tail(forms), mts, xalT9cSopVars(nstr, tail(tail(f)), mts, mapPut(acc, (nstr + "-p"), "bool")));
      }
    } else {
      return xalT9cSops(tail(forms), mts, acc);
    }
  }
}

/** Walks every variant of one data declaration. */
// local
/** @param {string} nstr @param {unknown} vars @param {ReadonlyMap<string, boolean>} mts @param {ReadonlyMap<string, unknown>} acc @returns {ReadonlyMap<string, unknown>} */
function xalT9cSopVars(nstr, vars, mts, acc) {
  if ((vars === null)) {
    return acc;
  } else {
    return xalT9cSopVars(nstr, tail(vars), mts, xalT9cSopVar(nstr, head(vars), new Map(), mts, acc));
  }
}

/**
 * Declared parameters of every plain (non-parameterized) def and of the constructors, accessors and updaters the
 * readable struct and data declarations generate, one `(type . annotation)` pair per parameter (an untyped one is
 * `(nil . nil)`), so a generic body cannot pass a value of a caller type variable where one declares a concrete type.
 */
// local
/** @param {unknown} forms @param {ReadonlyMap<string, boolean>} mts @param {ReadonlyMap<string, unknown>} acc @returns {ReadonlyMap<string, unknown>} */
function xalT9cPsigs(forms, mts, acc) {
  if ((!pairp(forms))) {
    return acc;
  } else {
    const f = head(forms);
    const hn = xalT9cHead(f);
    const nm = (
      (pairp(f) &&
        pairp(tail(f)) &&
        symbolp(head(tail(f))) &&
        (!(head(tail(f)) === null)) &&
        (!(al_eq(head(tail(f)), true))))
        ? head(tail(f))
        : null
    );
    const nstr = ((nm === null) ? "" : stringDowncase(al_str(nm)));
    if ((nm === null)) {
      return xalT9cPsigs(tail(forms), mts, acc);
    } else if (((al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "defun-local")) &&
      pairp(tail(tail(f))))) {
      return xalT9cPsigs(tail(forms), mts, mapPut(acc, nstr, xalT9cPsigParams(nth(2n, f), mts, null)));
    } else if ((al_equal(hn, "struct") || al_equal(hn, "defstruct"))) {
      const fs = xalT9cFlatFields(tail(tail(f)), null);
      const self = cons(nstr, nm);
      return xalT9cPsigs(tail(forms), mts, xalT9cPsigSfields(nstr, self, fs, mts, mapPut(mapPut(acc, ("make-" + nstr), xalT9cPsigParams(fs, mts, null)), stringDowncase(al_str(xalStructOpSymMake(nm))), xalT9cPsigParams(fs, mts, null))));
    } else if (al_equal(hn, "data")) {
      return xalT9cPsigs(tail(forms), mts, xalT9cPsigVars(cons(nstr, nm), tail(tail(f)), mts, acc));
    } else {
      return xalT9cPsigs(tail(forms), mts, acc);
    }
  }
}

/** `(type . annotation)` pairs of one parameter or field list, in order. */
// local
/** @param {unknown} ps @param {ReadonlyMap<string, boolean>} mts @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xalT9cPsigParams(ps, mts, acc) {
  if ((!pairp(ps))) {
    return reverse(acc);
  } else {
    const p = head(ps);
    return xalT9cPsigParams(tail(ps), mts, cons(
      (
        (pairp(p) && pairp(tail(p)) && symbolp(head(p)))
          ? cons(xalT9cTyOf(nth(1n, p), new Map(), mts), nth(1n, p))
          : cons(null, null)
      ),
      acc
    ));
  }
}

/**
 * Accessor and updater parameters of one struct's fields: `<s>-<f>` takes the struct, `<s>-with-<f>` the struct and
 * the field's type.
 */
// local
/** @param {string} nstr @param {unknown} self @param {unknown} fs @param {ReadonlyMap<string, boolean>} mts @param {ReadonlyMap<string, unknown>} acc @returns {ReadonlyMap<string, unknown>} */
function xalT9cPsigSfields(nstr, self, fs, mts, acc) {
  if ((!pairp(fs))) {
    return acc;
  } else {
    const fd = head(fs);
    const ok = (pairp(fd) && (pairp(tail(fd)) && (symbolp(head(fd)) && al_bool((!(head(fd) === null))))));
    const fnm = (al_truthy(ok) ? stringDowncase(al_str(head(fd))) : "");
    return xalT9cPsigSfields(nstr, self, tail(fs), mts, (
      (!al_truthy(ok))
        ? acc
        : mapPut(mapPut(acc, (nstr + "-" + fnm), [self]), (nstr + "-with-" + fnm), [self, cons(xalT9cTyOf(nth(1n, fd), new Map(), mts), nth(1n, fd))])
    ));
  }
}

/**
 * Constructor and accessor parameters of every variant of one data declaration: a variant constructor takes its
 * fields and a field accessor `<v>-<f>` the data type.
 */
// local
/** @param {unknown} self @param {unknown} vars @param {ReadonlyMap<string, boolean>} mts @param {ReadonlyMap<string, unknown>} acc @returns {ReadonlyMap<string, unknown>} */
function xalT9cPsigVars(self, vars, mts, acc) {
  if ((!pairp(vars))) {
    return acc;
  } else {
    const v = head(vars);
    return xalT9cPsigVars(self, tail(vars), mts, (
      (pairp(v) && symbolp(head(v)) && (!(head(v) === null)))
        ? (() => {
          const vstr = stringDowncase(al_str(head(v)));
          const fs = xalT9cFlatFields(tail(v), null);
          return xalT9cPsigVfields(vstr, self, fs, mapPut(acc, vstr, xalT9cPsigParams(fs, mts, null)));
        })()
        : acc
    ));
  }
}

/** Field accessor parameters `<v>-<f>` of one data variant. */
// local
/** @param {string} vstr @param {unknown} self @param {unknown} fs @param {ReadonlyMap<string, unknown>} acc @returns {ReadonlyMap<string, unknown>} */
function xalT9cPsigVfields(vstr, self, fs, acc) {
  if ((!pairp(fs))) {
    return acc;
  } else {
    return xalT9cPsigVfields(vstr, self, tail(fs), (
      (pairp(head(fs)) && symbolp(head(head(fs))) && (!(head(head(fs)) === null)))
        ? mapPut(acc, (vstr + "-" + stringDowncase(al_str(head(head(fs))))), [self])
        : acc
    ));
  }
}

/**
 * Carries the declaration-generated operation types into the return-type table, never over a type a
 * definition of the same name already supplied.
 */
// local
/** @param {readonly string[]} keys @param {ReadonlyMap<string, unknown>} sops @param {ReadonlyMap<string, unknown>} acc @returns {ReadonlyMap<string, unknown>} */
function xalT9cDefretSops(keys, sops, acc) {
  if ((keys === null)) {
    return acc;
  } else {
    return xalT9cDefretSops(tail(keys), sops, (
      (al_map_get_or(acc, head(keys), null) === null)
        ? mapPut(acc, head(keys), (sops.get(head(keys)) ?? null))
        : acc
    ));
  }
}

/** Collects all binder names from a parameter or `bind` list so shadowing checks can reject colliding locals. */
// local
/** @param {unknown} ps @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xalT9cBinderNames(ps, acc) {
  if ((!pairp(ps))) {
    return reverse(acc);
  } else {
    const p = head(ps);
    return xalT9cBinderNames(tail(ps), ((pairp(p) && symbolp(head(p)) && (!(head(p) === null))) ? cons(head(p), acc) : ((symbolp(p) && (!(p === null))) ? cons(p, acc) : acc)));
  }
}

/** Collects every symbol in a pattern tree so `match` arms cannot shadow trait methods or constrained generics. */
// local
/** @param {readonly unknown[]} stk @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xalT9cPatNames(stk, acc) {
  if ((stk === null)) {
    return acc;
  } else if ((symbolp(head(stk)) && (!(head(stk) === null)))) {
    return xalT9cPatNames(tail(stk), cons(head(stk), acc));
  } else if (pairp(head(stk))) {
    return xalT9cPatNames(cons(caar(stk), cons(cdar(stk), tail(stk))), acc);
  } else {
    return xalT9cPatNames(tail(stk), acc);
  }
}

/**
 * Refuses any local binder that shadows a trait method or constrained generic name, preventing silent mis-dispatch
 * into an impl when runtime calls would resolve to the local binding instead.
 */
// local
/** @param {readonly unknown[]} names @param {readonly unknown[]} ctx @returns {XalRespair} */
function xalT9cCheckShadow(names, ctx) {
  if ((names === null)) {
    return cons(true, true);
  } else {
    const nm = head(names);
    if ((!(symbolp(nm) && (!(nm === null))))) {
      return xalT9cCheckShadow(tail(names), ctx);
    } else {
      const low = stringDowncase(al_str(nm));
      if ((al_at(ctx, 0n)).has(low)) {
        return cons(null, ("Trait error: binder " + low + " may not shadow trait method " + low));
      } else if ((al_at(ctx, 3n)).has(low)) {
        return cons(null, ("Trait error: binder " + low + " may not shadow constrained generic " + low));
      } else {
        return xalT9cCheckShadow(tail(names), ctx);
      }
    }
  }
}

/**
 * Clears every symbol a pattern or binder list can bind: this pass types only a def's own parameters and
 * `let` binders, so a shadowed name must lose its declared type rather than keep a stale one.
 */
// local
/** @param {readonly unknown[]} stk @param {ReadonlyMap<string, unknown>} env @returns {ReadonlyMap<string, unknown>} */
function xalT9cClearPat(stk, env) {
  if ((stk === null)) {
    return env;
  } else if ((symbolp(head(stk)) && (!(head(stk) === null)))) {
    return xalT9cClearPat(tail(stk), mapPut(env, stringDowncase(al_str(head(stk))), null));
  } else if (pairp(head(stk))) {
    return xalT9cClearPat(cons(caar(stk), cons(cdar(stk), tail(stk))), env);
  } else {
    return xalT9cClearPat(tail(stk), env);
  }
}

/** Seeds a def body's static type environment from its typed or refined parameters; untyped ones stay unknown. */
// local
/** @param {unknown} ps @param {ReadonlyMap<string, unknown>} tvmap @param {ReadonlyMap<string, boolean>} mts @param {ReadonlyMap<string, unknown>} env @returns {ReadonlyMap<string, unknown>} */
function xalT9cParamEnv(ps, tvmap, mts, env) {
  if ((!pairp(ps))) {
    return env;
  } else {
    const p = head(ps);
    if ((pairp(p) &&
      al_truthy(xalProperListP(p)) &&
      al_truthy((() => {
        const n = xalProperListLen(p);
        return (al_bool((n === 2n)) || al_bool((n === 3n)));
      })()) &&
      symbolp(head(p)) &&
      (!(head(p) === null)))) {
      return xalT9cParamEnv(tail(ps), tvmap, mts, mapPut(env, stringDowncase(al_str(head(p))), xalT9cTyOf(nth(1n, p), tvmap, mts)));
    } else if ((symbolp(p) && (!(p === null)))) {
      return xalT9cParamEnv(tail(ps), tvmap, mts, mapPut(env, stringDowncase(al_str(p)), null));
    } else {
      return xalT9cParamEnv(tail(ps), tvmap, mts, env);
    }
  }
}

/** Rewrites a call's arguments, returning the rewritten list together with their inferred static types. */
// local
/** @param {unknown} xs @param {ReadonlyMap<string, unknown>} env @param {readonly unknown[]} ctx @param {readonly unknown[]} aacc @param {readonly unknown[]} tacc @returns {XalRespair} */
function xalT9cRwArgs(xs, env, ctx, aacc, tacc) {
  if ((!pairp(xs))) {
    return cons(true, [reverse(aacc), reverse(tacc)]);
  } else {
    return xalLetOk(
      (r(xalT9cRw(head(xs), env, ctx)))(),
      xalT9cRwArgs(tail(xs), env, ctx, cons(al_at(r, 0n), aacc), cons(al_at(r, 1n), tacc))
    );
  }
}

/** Rewrites every expression of a form list under one environment, preserving order and any dotted tail. */
// local
/** @param {unknown} xs @param {ReadonlyMap<string, unknown>} env @param {readonly unknown[]} ctx @param {readonly unknown[]} acc @returns {XalRespair} */
function xalT9cRwList(xs, env, ctx, acc) {
  if ((xs === null)) {
    return cons(true, reverse(acc));
  } else if ((!pairp(xs))) {
    return cons(true, xalRevAppend(acc, xs));
  } else {
    return xalLetOk(
      (r(xalT9cRw(head(xs), env, ctx)))(),
      xalT9cRwList(tail(xs), env, ctx, cons(al_at(r, 0n), acc))
    );
  }
}

/** True when every inferred argument type in `tys` is `"i64"`. */
// local
/** @param {readonly unknown[]} tys @returns {boolean} */
function xalT9cAllI64TysP(tys) {
  if ((tys === null)) {
    return true;
  } else if ((!(al_equal(head(tys), "i64")))) {
    return null;
  } else {
    return xalT9cAllI64TysP(tail(tys));
  }
}

/**
 * Infers the static result type of a plain call to a total builtin or declared def, returning nil when unknown.
 * `string-length` and `char-code` stay unknown: the compiler's resolver does not type them as receivers either. Inside
 * a generic body (`'check` mode), operand-typed builtins (`fx*`, `<`/`>`/`<=`/`>=`, `cat`/`string-append`) and plain
 * defs or struct/data ops with non-`any` parameters stay unknown if any required operand has unknown type, since that
 * operand may hide a caller type variable (for example `(car (list x))`) that the compiler rejects there.
 */
// local
/** @param {string} hn @param {readonly unknown[]} atys @param {readonly unknown[]} ctx @returns {unknown} */
function xalT9cPlainRetTy(hn, atys, ctx) {
  const dr = al_map_get_or(al_at(ctx, 4n), hn, null);
  const chk = al_eq(al_at(ctx, 6n), sym("check"));
  if ((!(dr === null))) {
    if ((al_truthy(chk) &&
      (al_at(ctx, 8n)).has(hn) &&
      (!(al_truthy(xalT9cPsigAllKnownP(((al_at(ctx, 8n)).get(hn) ?? null), atys)))))) {
      return null;
    } else {
      return dr;
    }
  } else if ((al_equal(hn, "car") && (xalProperListLen(atys) === 1n))) {
    return xalT9cCarTy(head(atys));
  } else if ((al_equal(hn, "cdr") && (xalProperListLen(atys) === 1n))) {
    return xalT9cCdrTy(head(atys));
  } else if (((al_equal(hn, "at") || al_equal(hn, "vec-ref")) && (xalProperListLen(atys) === 2n))) {
    return xalT9cVecElemTy(head(atys));
  } else if ((al_equal(hn, "fx+") ||
    al_equal(hn, "fx-") ||
    al_equal(hn, "fx*") ||
    al_equal(hn, "fxand") ||
    al_equal(hn, "fxor") ||
    al_equal(hn, "fxxor") ||
    al_equal(hn, "fxshl") ||
    al_equal(hn, "fxshr") ||
    al_equal(hn, "fxmulhi"))) {
    if ((al_truthy(chk) && (!al_truthy(xalT9cAllKnownP(atys))))) {
      return null;
    } else {
      return "i64";
    }
  } else if (al_equal(hn, "len")) {
    return "i64";
  } else if (((al_equal(hn, "+") || al_equal(hn, "-") || al_equal(hn, "*")) &&
    pairp(atys) &&
    al_truthy(xalT9cAllI64TysP(atys)))) {
    return "i64";
  } else if ((al_equal(hn, "not") ||
    al_equal(hn, "null") ||
    al_equal(hn, "=") ||
    al_equal(hn, "equal") ||
    al_equal(hn, "eq"))) {
    return "bool";
  } else if ((al_equal(hn, "<") ||
    al_equal(hn, ">") ||
    al_equal(hn, "<=") ||
    al_equal(hn, ">=") ||
    al_equal(hn, "fx=") ||
    al_equal(hn, "fx<") ||
    al_equal(hn, "fx>") ||
    al_equal(hn, "fx<=") ||
    al_equal(hn, "fx>="))) {
    if ((al_truthy(chk) && (!al_truthy(xalT9cAllKnownP(atys))))) {
      return null;
    } else {
      return "bool";
    }
  } else if (al_equal(hn, "str")) {
    return "str";
  } else if ((al_equal(hn, "cat") || al_equal(hn, "string-append"))) {
    if ((al_truthy(chk) && (!al_truthy(xalT9cAllKnownP(atys))))) {
      return null;
    } else {
      return "str";
    }
  } else if ((al_equal(hn, "if") && (xalProperListLen(atys) === 3n))) {
    return xalT9cJoinTy(nth(1n, atys), nth(2n, atys));
  } else if ((al_equal(hn, "progn") && pairp(atys))) {
    return nth(al_wrap((xalProperListLen(atys) - 1n)), atys);
  } else if (al_equal(hn, "list")) {
    return xalT9cLitTy("list-lit", atys);
  } else if (al_equal(hn, "vec")) {
    return xalT9cLitTy("vec-lit", atys);
  } else if ((al_equal(hn, "cons") && (xalProperListLen(atys) === 2n))) {
    return xalT9cConsLitTy(head(atys), nth(1n, atys));
  } else if ((al_equal(hn, "reverse") && (xalProperListLen(atys) === 1n))) {
    return xalT9cAsLitTy("list", head(atys));
  } else if ((al_equal(hn, "append") && pairp(atys))) {
    return xalT9cAppendLitTy(atys, ["list-lit"]);
  } else {
    return null;
  }
}

/** True when no inferred type in `tys` is unknown. */
// local
/** @param {readonly unknown[]} tys @returns {boolean} */
function xalT9cAllKnownP(tys) {
  if ((tys === null)) {
    return true;
  } else if ((head(tys) === null)) {
    return null;
  } else {
    return xalT9cAllKnownP(tail(tys));
  }
}

/**
 * Type of an `if` whose branches have types `t1` and `t2`: their common type, or the literal form of a list or
 * vector both branches are (a declared `(list T)` joins a `(list ...)` literal of T, or nil, as `("list-lit" T)`).
 */
// local
/** @param {unknown} t1 @param {unknown} t2 @returns {unknown} */
function xalT9cJoinTy(t1, t2) {
  if (((!(t1 === null)) && al_equal(t1, t2))) {
    return t1;
  } else if (((t1 === null) || (t2 === null))) {
    return null;
  } else {
    const l1 = xalT9cAsLitTy("list", t1);
    const l2 = xalT9cAsLitTy("list", t2);
    const v1 = xalT9cAsLitTy("vec", t1);
    const v2 = xalT9cAsLitTy("vec", t2);
    if (((!(l1 === null)) && (!(l2 === null)))) {
      return xalT9cMeetLitTy(l1, l2);
    } else if (((!(v1 === null)) && (!(v2 === null)))) {
      return xalT9cMeetLitTy(v1, v2);
    } else {
      return null;
    }
  }
}

/**
 * Literal form `("list-lit" ...)` (or `("vec-lit" ...)` for `kind` "vec") of a declared or literal container type of
 * that kind, else nil.
 */
// local
/** @param {string} kind @param {unknown} ty @returns {unknown} */
function xalT9cAsLitTy(kind, ty) {
  const h = xalT9cCtyHead(ty);
  const lit = (kind + "-lit");
  if (al_equal(h, lit)) {
    return ty;
  } else if ((al_equal(h, kind) && (xalProperListLen(ty) === 2n))) {
    return [lit, nth(1n, ty)];
  } else {
    return null;
  }
}

/**
 * Common literal type of two literal container types of one kind: an empty literal takes the other's element type,
 * equal element types are kept, and different ones are unknown.
 */
// local
/** @param {unknown} a @param {unknown} b @returns {unknown} */
function xalT9cMeetLitTy(a, b) {
  if ((tail(a) === null)) {
    return b;
  } else if ((tail(b) === null)) {
    return a;
  } else if (al_equal(nth(1n, a), nth(1n, b))) {
    return a;
  } else {
    return null;
  }
}

/**
 * Type of `(append l ...)`: the literal list type every argument shares, or nil when one is not a list of the
 * common element type.
 */
// local
/** @param {readonly unknown[]} tys @param {unknown} acc @returns {unknown} */
function xalT9cAppendLitTy(tys, acc) {
  if ((tys === null)) {
    return acc;
  } else {
    const l = xalT9cAsLitTy("list", head(tys));
    if ((l === null)) {
      return null;
    } else {
      const m = xalT9cMeetLitTy(acc, l);
      if ((m === null)) {
        return null;
      } else {
        return xalT9cAppendLitTy(tail(tys), m);
      }
    }
  }
}

/**
 * Literal container type `(head T)` when every element type is the one named type T, `(head)` when there are no
 * elements, else nil (unknown).
 */
// local
/** @param {string} head_2 @param {readonly unknown[]} atys @returns {unknown} */
function xalT9cLitTy(head_2, atys) {
  if ((atys === null)) {
    return [head_2];
  } else if ((stringp(head(atys)) && al_truthy(xalT9cAllTyP(tail(atys), head(atys))))) {
    return [head_2, head(atys)];
  } else {
    return null;
  }
}

/** True when every type in `tys` is the named type `ty`. */
// local
/** @param {readonly unknown[]} tys @param {string} ty @returns {boolean} */
function xalT9cAllTyP(tys, ty) {
  if ((tys === null)) {
    return true;
  } else if ((!(al_equal(head(tys), ty)))) {
    return null;
  } else {
    return xalT9cAllTyP(tail(tys), ty);
  }
}

/**
 * Type of `(cons e l)`: a literal list of e's named type when l is a list (literal or declared) of that type or the
 * empty literal, a literal pair `("pair-lit" E L)` when l has a known non-list type, else nil (unknown).
 */
// local
/** @param {unknown} ety @param {unknown} lty @returns {unknown} */
function xalT9cConsLitTy(ety, lty) {
  const h = xalT9cCtyHead(lty);
  if (((ety === null) || (lty === null))) {
    return null;
  } else if ((al_equal(h, "list") || al_equal(h, "list-lit"))) {
    if ((!stringp(ety))) {
      return null;
    } else if ((al_equal(h, "list-lit") && (tail(lty) === null))) {
      return ["list-lit", ety];
    } else if (al_equal(nth(1n, lty), ety)) {
      return ["list-lit", ety];
    } else {
      return null;
    }
  } else {
    return ["pair-lit", ety, lty];
  }
}

/**
 * Collects def parameters whose static type is a runtime-guarded non-callable scalar (`i64` or `str`; never `bool`,
 * container elements, or local bindings), used solely to restrict `xal-t9c-fold-functionp-p` to sound cases.
 */
// local
/** @param {unknown} ps @param {ReadonlyMap<string, unknown>} tvmap @param {ReadonlyMap<string, boolean>} mts @param {ReadonlyMap<string, boolean>} acc @returns {ReadonlyMap<string, boolean>} */
function xalT9cGuardedParams(ps, tvmap, mts, acc) {
  if ((!pairp(ps))) {
    return acc;
  } else {
    const p = head(ps);
    if ((pairp(p) &&
      al_truthy(xalProperListP(p)) &&
      al_truthy((() => {
        const n = xalProperListLen(p);
        return (al_bool((n === 2n)) || al_bool((n === 3n)));
      })()) &&
      symbolp(head(p)) &&
      (!(head(p) === null)))) {
      const ty = xalT9cTyOf(nth(1n, p), tvmap, mts);
      return xalT9cGuardedParams(tail(ps), tvmap, mts, (
        (al_equal(ty, "i64") || al_equal(ty, "str"))
          ? mapPut(acc, stringDowncase(al_str(head(p))), true)
          : acc
      ));
    } else {
      return xalT9cGuardedParams(tail(ps), tvmap, mts, acc);
    }
  }
}

/** True when any top-level, module, or progn declaration introduces a macro or name matching `target`. */
// local
/** @param {unknown} forms @param {string} target @returns {boolean} */
function xalT9cMacroOrPrognDefinesP(forms, target) {
  if ((!pairp(forms))) {
    return null;
  } else {
    const f = head(forms);
    const hn = xalT9cHead(f);
    const hdr = ((pairp(f) && pairp(tail(f))) ? head(tail(f)) : null);
    const nm = ((symbolp(hdr) && (!(hdr === null)) && (!(al_eq(hdr, true)))) ? hdr : ((pairp(hdr) && symbolp(head(hdr)) && (!(head(hdr) === null))) ? head(hdr) : null));
    if ((al_equal(hn, "defmacro") && (!(nm === null)) && al_equal(stringDowncase(al_str(nm)), target))) {
      return true;
    } else if (al_equal(hn, "module")) {
      return al_or(
        xalT9cMacroOrPrognDefinesP(tail(tail(f)), target),
        () => xalT9cMacroOrPrognDefinesP(tail(forms), target)
      );
    } else if (al_equal(hn, "progn")) {
      const pr = xalT9cDeclNames(tail(f), new Map());
      return (
        (head(pr) === null)
          ? true
          : (
            tail(pr).has(target)
              ? true
              : al_or(
                xalT9cMacroOrPrognDefinesP(tail(f), target),
                () => xalT9cMacroOrPrognDefinesP(tail(forms), target)
              )
          )
      );
    } else {
      return xalT9cMacroOrPrognDefinesP(tail(forms), target);
    }
  }
}

/** Replaces slot 10 (the runtime-guarded scalar parameter set) in T9C rewrite context `ctx`. */
// local
/** @param {readonly unknown[]} ctx @param {ReadonlyMap<string, boolean>} gp @returns {readonly unknown[]} */
function xalT9cWithGuarded(ctx, gp) {
  return [
    al_at(ctx, 0n),
    al_at(ctx, 1n),
    al_at(ctx, 2n),
    al_at(ctx, 3n),
    al_at(ctx, 4n),
    al_at(ctx, 5n),
    al_at(ctx, 6n),
    al_at(ctx, 7n),
    al_at(ctx, 8n),
    al_at(ctx, 9n),
    gp,
    al_at(ctx, 11n)
  ];
}

/** Deletes every symbol name in `names` from guarded-parameter map `gp`. */
// local
/** @param {readonly unknown[]} names @param {ReadonlyMap<string, boolean>} gp @returns {ReadonlyMap<string, boolean>} */
function xalT9cDelGuarded(names, gp) {
  if (((names === null) || (al_len(gp) === 0n))) {
    return gp;
  } else {
    const nm = head(names);
    return xalT9cDelGuarded(tail(names), ((symbolp(nm) && (!(nm === null))) ? mapDel(gp, stringDowncase(al_str(nm))) : gp));
  }
}

/** Drops shadowed binder names from slot 10 of `ctx`, returning `ctx` unchanged in O(1) when no guarded params remain. */
// local
/** @param {readonly unknown[]} names @param {readonly unknown[]} ctx @returns {readonly unknown[]} */
function xalT9cDropGuarded(names, ctx) {
  const gp = al_at(ctx, 10n);
  if (((names === null) || (al_len(gp) === 0n))) {
    return ctx;
  } else {
    return xalT9cWithGuarded(ctx, xalT9cDelGuarded(names, gp));
  }
}

/** Folds functionp only when unshadowed globally and locally on a runtime-guarded scalar def parameter (`i64` or `str`). */
// local
/** @param {string} hn @param {unknown} args @param {readonly unknown[]} argTypes @param {ReadonlyMap<string, unknown>} env @param {readonly unknown[]} ctx @returns {boolean} */
function xalT9cFoldFunctionpP(hn, args, argTypes, env, ctx) {
  return (
    al_eq(al_at(ctx, 6n), sym("rw"))
      ? (
        al_truthy(al_at(ctx, 11n))
          ? (
            al_equal(hn, "functionp") &&
            (
              al_bool((!env.has(hn))) &&
              (
                al_bool((!((al_at(ctx, 8n)).has(hn)))) &&
                (
                  pairp(args) &&
                  (
                    al_bool((tail(args) === null)) &&
                    (
                      symbolp(head(args)) &&
                      (
                        al_bool((!(head(args) === null))) &&
                        al_bool((al_at(ctx, 10n)).has(stringDowncase(al_str(head(args)))))
                      )
                    )
                  )
                )
              )
            )
          )
          : null
      )
      : null
  );
}

/**
 * Rewrites an ordinary call or special form, inferring concrete scalar types from known defs, `if`, and total builtins.
 * Inside a generic body (`'check` mode) a named call's arguments are first checked by `xal-t9c-check-plain-args`.
 */
// local
/** @param {unknown} e @param {string} hn @param {ReadonlyMap<string, unknown>} env @param {readonly unknown[]} ctx @returns {XalRespair} */
function xalT9cRwPlain(e, hn, env, ctx) {
  return xalLetOk(
    (hr((symbolp(head(e)) ? cons(true, [head(e), null]) : xalT9cRw(head(e), env, ctx))))(
      ar(xalT9cRwArgs(tail(e), env, ctx, null, null)),
      _ck(
        (
          (al_eq(al_at(ctx, 6n), sym("check")) && symbolp(head(e)) && (!env.has(hn)))
            ? xalT9cCheckPlainArgs(hn, al_at(ar, 1n), ctx)
            : cons(true, true)
        )
      )
    ),
    (
      al_truthy(xalT9cFoldFunctionpP(hn, al_at(ar, 0n), al_at(ar, 1n), env, ctx))
        ? cons(true, [null, "bool"])
        : cons(true, [cons(al_at(hr, 0n), al_at(ar, 0n)), xalT9cPlainRetTy(hn, al_at(ar, 1n), ctx)])
    )
  );
}

