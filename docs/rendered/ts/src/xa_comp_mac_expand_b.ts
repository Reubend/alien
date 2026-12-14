// [Alien pure view (ts) | 107 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x: any): string => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Recognizes reserved `xa-std-*`, `xa-pvec-*`, and `__xa_*` internal names that sandboxed code may not redefine. */
export function xaSbStdOrIntNameP(s: unknown): unknown {
  const low = stringDowncase(s);
  return (
    (al_bool((al_len(low) >= 7n)) && al_equal(al_sub(low, 0n, 7n), "xa-std-")) ||
    (
      (al_bool((al_len(low) >= 8n)) && al_equal(al_sub(low, 0n, 8n), "xa-pvec-")) ||
      (al_bool((al_len(low) >= 5n)) && al_equal(al_sub(low, 0n, 5n), "__xa_"))
    )
  );
}

/** Sandbox preflight rejecting top-level definitions that attempt to shadow `xa-std-*` or `__xa_*` names. */
export function xaSbCheckNoStdRedef(forms: unknown): unknown {
  if ((forms === null)) {
    return true;
  } else {
    const f0 = head(forms);
    const f = (
      (pairp(f0) && al_equal(head(f0), sym("__xa_mod_top")) && pairp(tail(tail(f0))))
        ? nth(2n, f0)
        : f0
    );
    if ((pairp(f) && symbolp(head(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if ((al_equal(hn, "defun") ||
        al_equal(hn, "defun-local") ||
        al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defvar"))) {
        const nm = (pairp(tail(f)) ? xaDefHdrName(nth(1n, f)) : null);
        if (((!(nm === null)) && al_truthy(xaSbStdOrIntNameP(al_str(nm))))) {
          throw new Error("Sandbox forbids redefining stdlib/internal functions");
        } else {
          return xaSbCheckNoStdRedef(tail(forms));
        }
      } else {
        return xaSbCheckNoStdRedef(tail(forms));
      }
    } else {
      return xaSbCheckNoStdRedef(tail(forms));
    }
  }
}

/** Verifies a list is proper and bounded by `lim` elements under sandbox AST resource limits. */
export function xaSbCheckProperList(xs: unknown, lim: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((lim <= 0n)) {
    throw new Error("Sandbox quoted literal too large");
  } else if (pairp(xs)) {
    return xaSbCheckProperList(tail(xs), (lim - 1n));
  } else {
    throw new Error("Sandbox improper list in code position");
  }
}

/** Explicit-stack quota checker bounding quoted-datum size (<=4096 conses) and nesting depth (<=128) in sandbox mode. */
export function xaSbCheckQuotedLoop(qstk: unknown, qcnt: unknown): unknown {
  if ((qcnt > 4096n)) {
    throw new Error("Sandbox quoted literal too large");
  } else if ((qstk === null)) {
    return qcnt;
  } else {
    const top = head(qstk);
    const rem = tail(qstk);
    const val = head(top);
    const d = tail(top);
    if ((d > 128n)) {
      throw new Error("Sandbox AST depth limit exceeded");
    } else if (pairp(val)) {
      const s1 = cons(cons(tail(val), d), rem);
      return xaSbCheckQuotedLoop(cons(cons(head(val), (d + 1n)), s1), (qcnt + 1n));
    } else {
      return xaSbCheckQuotedLoop(rem, qcnt);
    }
  }
}

/** Validates a quoted literal against sandbox depth/size caps and charges its nodes to the 32,768 total AST budget. */
export function xaSbCheckQuoted(datum: unknown, depth: unknown, nodes: unknown): unknown {
  const qcnt = xaSbCheckQuotedLoop([cons(datum, depth)], 0n);
  const nn = (nodes + (qcnt + 1n));
  if ((nn > 32768n)) {
    throw new Error("Sandbox AST node limit exceeded");
  } else {
    return nn;
  }
}

/**
 * Walks a quasiquoted `__xa_vec_lit` element list under sandbox quotas, queueing depth-0 `,@` splices as code
 * and other elements individually without treating tail sublists as dotted unquote/quasiquote forms.
 */
export function xaSbCheckQqVec(xs: unknown, d: unknown, qqd: unknown, qstk: unknown, astk: unknown, nodes: unknown, qcnt: unknown): unknown {
  if ((qcnt > 4096n)) {
    throw new Error("Sandbox quoted literal too large");
  } else if ((nodes > 32768n)) {
    throw new Error("Sandbox AST node limit exceeded");
  } else if ((xs === null)) {
    return xaSbCheckQqLoop(qstk, astk, nodes, qcnt);
  } else if ((pairp(xs) === null)) {
    throw new Error("Malformed vector literal");
  } else {
    const el = head(xs);
    const rest = tail(xs);
    if ((al_equal(qqd, 0n) &&
      pairp(el) &&
      symbolp(head(el)) &&
      al_equal(stringDowncase(al_str(head(el))), "unquote-splicing"))) {
      if ((xaQqOneArgP(tail(el)) === null)) {
        throw new Error("Sandbox improper list in code position");
      } else {
        return xaSbCheckQqVec(rest, d, qqd, qstk, cons(cons(nth(1n, el), (d + 1n)), astk), (nodes + 2n), (qcnt + 1n));
      }
    } else {
      return xaSbCheckQqVec(rest, d, qqd, cons([el, (d + 1n), qqd], qstk), astk, (nodes + 1n), (qcnt + 1n));
    }
  }
}

/** Sandbox AST quota validator for `quasiquote` templates that bounds literal nodes while queueing depth-0 unquotes. */
export function xaSbCheckQqLoop(qstk: unknown, astk: unknown, nodes: unknown, qcnt: unknown): unknown {
  if ((qcnt > 4096n)) {
    throw new Error("Sandbox quoted literal too large");
  } else if ((nodes > 32768n)) {
    throw new Error("Sandbox AST node limit exceeded");
  } else if ((qstk === null)) {
    return cons(astk, nodes);
  } else {
    const top = head(qstk);
    const rem = tail(qstk);
    const val = nth(0n, top);
    const d = nth(1n, top);
    const qqd = nth(2n, top);
    if ((d > 128n)) {
      throw new Error("Sandbox AST depth limit exceeded");
    } else if ((pairp(val) === null)) {
      return xaSbCheckQqLoop(rem, astk, (nodes + 1n), qcnt);
    } else {
      const hd = head(val);
      const tl = tail(val);
      if ((symbolp(hd) && al_equal(stringDowncase(al_str(hd)), "__xa_vec_lit"))) {
        return xaSbCheckQqVec(tl, d, qqd, rem, astk, (nodes + 1n), (qcnt + 1n));
      } else if ((symbolp(hd) && al_equal(stringDowncase(al_str(hd)), "unquote"))) {
        if ((xaQqOneArgP(tl) === null)) {
          throw new Error("Sandbox improper list in code position");
        } else if (al_equal(qqd, 0n)) {
          return xaSbCheckQqLoop(rem, cons(cons(head(tl), (d + 1n)), astk), (nodes + 2n), qcnt);
        } else {
          return xaSbCheckQqLoop(cons([head(tl), (d + 1n), (qqd - 1n)], rem), astk, (nodes + 1n), (qcnt + 1n));
        }
      } else if ((symbolp(hd) && al_equal(stringDowncase(al_str(hd)), "unquote-splicing"))) {
        if ((xaQqOneArgP(tl) === null)) {
          throw new Error("Sandbox improper list in code position");
        } else if (al_equal(qqd, 0n)) {
          throw new Error("unquote-splicing (,@) only valid inside list quasiquote");
        } else {
          return xaSbCheckQqLoop(cons([head(tl), (d + 1n), (qqd - 1n)], rem), astk, (nodes + 1n), (qcnt + 1n));
        }
      } else if ((symbolp(hd) && al_equal(stringDowncase(al_str(hd)), "quasiquote"))) {
        if ((xaQqOneArgP(tl) === null)) {
          throw new Error("Sandbox improper list in code position");
        } else {
          return xaSbCheckQqLoop(cons([head(tl), (d + 1n), (qqd + 1n)], rem), astk, (nodes + 1n), (qcnt + 1n));
        }
      } else if ((al_equal(qqd, 0n) &&
        pairp(hd) &&
        symbolp(head(hd)) &&
        al_equal(stringDowncase(al_str(head(hd))), "unquote-splicing"))) {
        if ((xaQqOneArgP(tail(hd)) === null)) {
          throw new Error("Sandbox improper list in code position");
        } else {
          return xaSbCheckQqLoop(cons([tl, d, 0n], rem), cons(cons(nth(1n, hd), (d + 1n)), astk), (nodes + 2n), (qcnt + 1n));
        }
      } else {
        const s1 = cons([tl, d, qqd], rem);
        return xaSbCheckQqLoop(cons([hd, (d + 1n), qqd], s1), astk, (nodes + 1n), (qcnt + 1n));
      }
    }
  }
}

/** Pushes a proper list's elements onto the sandbox AST check stack while enforcing the 32,768-node budget. */
export function xaSbPushListChecked(xs: unknown, depth: unknown, stk: unknown, nodes: unknown): unknown {
  if ((nodes > 32768n)) {
    throw new Error("Sandbox AST node limit exceeded");
  } else if ((xs === null)) {
    return cons(stk, nodes);
  } else if ((pairp(xs) === null)) {
    throw new Error("Sandbox improper list in code position");
  } else {
    return xaSbPushListChecked(tail(xs), depth, cons(cons(head(xs), depth), stk), (nodes + 1n));
  }
}

/** Validates type/struct declaration subtrees against sandbox proper-list, depth (<=128), and total node limits. */
export function xaSbCheckDeclLoop(dstk: unknown, nodes: unknown): unknown {
  if ((nodes > 32768n)) {
    throw new Error("Sandbox AST node limit exceeded");
  } else if ((dstk === null)) {
    return nodes;
  } else {
    const top = head(dstk);
    const rem = tail(dstk);
    const node = head(top);
    const d = tail(top);
    if ((d > 128n)) {
      throw new Error("Sandbox AST depth limit exceeded");
    } else if ((pairp(node) === null)) {
      return xaSbCheckDeclLoop(rem, (nodes + 1n));
    } else {
      const pr = xaSbPushListChecked(node, (d + 1n), rem, (nodes + 1n));
      return xaSbCheckDeclLoop(head(pr), tail(pr));
    }
  }
}

/** Validates `let`/`let*` bindings and optional type annotations under sandbox AST depth and node caps. */
export function xaSbCheckLetBnds(bnds: unknown, depth: unknown, stk: unknown, nodes: unknown): unknown {
  if ((nodes > 32768n)) {
    throw new Error("Sandbox AST node limit exceeded");
  } else if ((bnds === null)) {
    return cons(stk, nodes);
  } else if ((pairp(bnds) === null)) {
    throw new Error("Sandbox improper list in code position");
  } else {
    const b = head(bnds);
    if (((pairp(b) === null) || (pairp(tail(b)) === null) || (!(tail(tail(b)) === null)))) {
      throw new Error("Sandbox improper list in code position");
    } else {
      const lhs = head(b);
      const rhs = nth(1n, b);
      if (symbolp(lhs)) {
        return xaSbCheckLetBnds(tail(bnds), depth, cons(cons(rhs, (depth + 2n)), stk), (nodes + 2n));
      } else if ((pairp(lhs) && symbolp(head(lhs)) && pairp(tail(lhs)) && (tail(tail(lhs)) === null))) {
        const nn = xaSbCheckDeclLoop([cons(nth(1n, lhs), (depth + 2n))], (nodes + 2n));
        return xaSbCheckLetBnds(tail(bnds), depth, cons(cons(rhs, (depth + 2n)), stk), nn);
      } else {
        throw new Error("Sandbox improper list in code position");
      }
    }
  }
}

/** Validates `cond` clause shapes and charges their subexpressions to the sandbox AST node budget. */
export function xaSbCheckCondCls(cls: unknown, depth: unknown, stk: unknown, nodes: unknown): unknown {
  if ((nodes > 32768n)) {
    throw new Error("Sandbox AST node limit exceeded");
  } else if ((cls === null)) {
    return cons(stk, nodes);
  } else if ((pairp(cls) === null)) {
    throw new Error("Sandbox improper list in code position");
  } else {
    const cl = head(cls);
    if ((pairp(cl) === null)) {
      throw new Error("Sandbox improper list in code position");
    } else {
      const pr = xaSbPushListChecked(cl, (depth + 2n), stk, (nodes + 1n));
      return xaSbCheckCondCls(tail(cls), depth, head(pr), tail(pr));
    }
  }
}

/** Validates `case` key datums as quoted literals and queues clause bodies under sandbox AST caps. */
export function xaSbCheckCaseCls(cls: unknown, depth: unknown, stk: unknown, nodes: unknown): unknown {
  if ((nodes > 32768n)) {
    throw new Error("Sandbox AST node limit exceeded");
  } else if ((cls === null)) {
    return cons(stk, nodes);
  } else if ((pairp(cls) === null)) {
    throw new Error("Sandbox improper list in code position");
  } else {
    const cl = head(cls);
    if ((pairp(cl) === null)) {
      throw new Error("Sandbox improper list in code position");
    } else {
      const nn = xaSbCheckQuoted(head(cl), (depth + 2n), (nodes + 1n));
      const pr = xaSbPushListChecked(tail(cl), (depth + 2n), stk, nn);
      return xaSbCheckCaseCls(tail(cls), depth, head(pr), tail(pr));
    }
  }
}

/** Pushes pattern constructor arguments onto the sandbox pattern-complexity stack while counting `or` arity. */
export function xaSbPushPatArgs(xs: unknown, depth: unknown, ordepth: unknown, pstk: unknown, nodes: unknown, arms: unknown): unknown {
  if ((nodes > 32768n)) {
    throw new Error("Sandbox AST node limit exceeded");
  } else if ((xs === null)) {
    return [pstk, nodes, arms];
  } else if ((pairp(xs) === null)) {
    throw new Error("Sandbox improper list in code position");
  } else {
    return xaSbPushPatArgs(tail(xs), depth, ordepth, cons([head(xs), depth, ordepth], pstk), (nodes + 1n), (arms + 1n));
  }
}

/**
 * Enforces sandbox limits on match patterns: depth <=128, `or` arity <=16, `or` nesting <=4, and Cartesian
 * product <=64.
 */
export function xaSbCheckPatLoop(pstk: unknown, nodes: unknown, orprod: unknown): unknown {
  if ((nodes > 32768n)) {
    throw new Error("Sandbox AST node limit exceeded");
  } else if ((pstk === null)) {
    return cons(nodes, orprod);
  } else {
    const top = head(pstk);
    const rem = tail(pstk);
    const pat = nth(0n, top);
    const d = nth(1n, top);
    const od = nth(2n, top);
    if ((d > 128n)) {
      throw new Error("Sandbox AST depth limit exceeded");
    } else if ((pairp(pat) === null)) {
      return xaSbCheckPatLoop(rem, (nodes + 1n), orprod);
    } else {
      const hd = head(pat);
      if (symbolp(hd)) {
        const hn = stringDowncase(al_str(hd));
        if (al_equal(hn, "quote")) {
          if (((pairp(tail(pat)) === null) || (!(tail(tail(pat)) === null)))) {
            throw new Error("Sandbox improper list in code position");
          } else {
            const nn = xaSbCheckQuoted(nth(1n, pat), (d + 1n), (nodes + 1n));
            return xaSbCheckPatLoop(rem, nn, orprod);
          }
        } else if (al_equal(hn, "__xa_vec_lit")) {
          const _ok = xaSbCheckProperList(tail(pat), 4096n);
          const nn = xaSbCheckQuoted(tail(pat), (d + 1n), (nodes + 1n));
          return xaSbCheckPatLoop(rem, nn, orprod);
        } else if (al_equal(hn, "or")) {
          const nod = (od + 1n);
          const pr = xaSbPushPatArgs(tail(pat), (d + 1n), nod, rem, (nodes + 1n), 0n);
          const arms = nth(2n, pr);
          const mult = ((arms > 1n) ? arms : 1n);
          const nprod = (orprod * mult);
          if (((arms > 16n) || (nod > 4n) || (nprod > 64n))) {
            throw new Error("Sandbox match complexity limit exceeded: pattern or-expansion limit exceeded");
          } else {
            return xaSbCheckPatLoop(head(pr), nth(1n, pr), nprod);
          }
        } else {
          const pr = xaSbPushPatArgs(tail(pat), (d + 1n), od, rem, (nodes + 1n), 0n);
          return xaSbCheckPatLoop(head(pr), nth(1n, pr), orprod);
        }
      } else {
        const pr = xaSbPushPatArgs(pat, (d + 1n), od, rem, (nodes + 1n), 0n);
        return xaSbCheckPatLoop(head(pr), nth(1n, pr), orprod);
      }
    }
  }
}

/** Validates all `match` clauses under sandbox pattern-expansion (total product <=256) and AST node caps. */
export function xaSbCheckMatchCls(cls: unknown, depth: unknown, stk: unknown, nodes: unknown, ormult: unknown): unknown {
  if ((nodes > 32768n)) {
    throw new Error("Sandbox AST node limit exceeded");
  } else if ((cls === null)) {
    return [stk, nodes, ormult];
  } else if ((pairp(cls) === null)) {
    throw new Error("Sandbox improper list in code position");
  } else {
    const cl = head(cls);
    if ((pairp(cl) === null)) {
      throw new Error("Sandbox improper list in code position");
    } else {
      const ppr = xaSbCheckPatLoop([[head(cl), (depth + 2n), 0n]], (nodes + 1n), 1n);
      const nn = head(ppr);
      const nm = ((tail(ppr) > 1n) ? (ormult + tail(ppr)) : ormult);
      if ((nm > 256n)) {
        throw new Error("Sandbox match complexity limit exceeded");
      } else {
        const pr = xaSbPushListChecked(tail(cl), (depth + 2n), stk, nn);
        return xaSbCheckMatchCls(tail(cls), depth, head(pr), tail(pr), nm);
      }
    }
  }
}

/** Validates `recv-match` patterns, `:when` guards, bodies, and `:after` arms under sandbox complexity limits. */
export function xaSbCheckRecvCls(cls: unknown, depth: unknown, stk: unknown, nodes: unknown, ormult: unknown): unknown {
  if ((nodes > 32768n)) {
    throw new Error("Sandbox AST node limit exceeded");
  } else if ((cls === null)) {
    return [stk, nodes, ormult];
  } else if ((pairp(cls) === null)) {
    throw new Error("Sandbox improper list in code position");
  } else {
    const cl = head(cls);
    if ((pairp(cl) === null)) {
      throw new Error("Sandbox improper list in code position");
    } else {
      const pat = head(cl);
      if ((pairp(pat) && symbolp(head(pat)) && al_equal(stringDowncase(al_str(head(pat))), ":after"))) {
        const pr1 = xaSbPushListChecked(tail(pat), (depth + 2n), stk, (nodes + 1n));
        const pr2 = xaSbPushListChecked(tail(cl), (depth + 2n), head(pr1), tail(pr1));
        return xaSbCheckRecvCls(tail(cls), depth, head(pr2), tail(pr2), ormult);
      } else {
        const ppr = xaSbCheckPatLoop([[pat, (depth + 2n), 0n]], (nodes + 1n), 1n);
        const nn = head(ppr);
        const nm = ((tail(ppr) > 1n) ? (ormult + tail(ppr)) : ormult);
        if ((nm > 256n)) {
          throw new Error("Sandbox match complexity limit exceeded");
        } else {
          const rest = tail(cl);
          const exprs = (
            (pairp(rest) && symbolp(head(rest)) && al_equal(stringDowncase(al_str(head(rest))), ":when"))
              ? tail(rest)
              : rest
          );
          const pr = xaSbPushListChecked(exprs, (depth + 2n), stk, nn);
          return xaSbCheckRecvCls(tail(cls), depth, head(pr), tail(pr), nm);
        }
      }
    }
  }
}

/** Validates typed `lambda`/`bind`/`mv-let` binders (bare symbols or 2-element `(sym Type)` pairs) under sandbox AST limits. */
export function xaSbCheckLamParams(ps: unknown, depth: unknown, nodes: unknown): unknown {
  if ((nodes > 32768n)) {
    throw new Error("Sandbox AST node limit exceeded");
  } else if ((ps === null)) {
    return nodes;
  } else if ((pairp(ps) === null)) {
    throw new Error("Sandbox improper list in code position");
  } else {
    const p = head(ps);
    if (symbolp(p)) {
      return xaSbCheckLamParams(tail(ps), depth, (nodes + 1n));
    } else if ((pairp(p) && symbolp(head(p)) && pairp(tail(p)) && (tail(tail(p)) === null))) {
      const nn = xaSbCheckDeclLoop([cons(nth(1n, p), (depth + 2n))], (nodes + 1n));
      return xaSbCheckLamParams(tail(ps), depth, nn);
    } else {
      throw new Error("Sandbox improper list in code position");
    }
  }
}

/**
 * Validates typed `defun` parameters (including optional type expressions and refinement predicates) under
 * sandbox caps.
 */
export function xaSbCheckTypedParams(ps: unknown, depth: unknown, nodes: unknown): unknown {
  if ((nodes > 32768n)) {
    throw new Error("Sandbox AST node limit exceeded");
  } else if ((ps === null)) {
    return nodes;
  } else if ((pairp(ps) === null)) {
    throw new Error("Sandbox improper list in code position");
  } else {
    const p = head(ps);
    if (symbolp(p)) {
      return xaSbCheckTypedParams(tail(ps), depth, (nodes + 1n));
    } else if ((pairp(p) && symbolp(head(p)) && pairp(tail(p)))) {
      if ((tail(tail(p)) === null)) {
        const nn = xaSbCheckDeclLoop([cons(nth(1n, p), (depth + 2n))], (nodes + 1n));
        return xaSbCheckTypedParams(tail(ps), depth, nn);
      } else if ((tail(tail(tail(p))) === null)) {
        const nn = xaSbCheckDeclLoop([cons(nth(1n, p), (depth + 2n))], (nodes + 1n));
        const nn2 = xaSbAstLoop([cons(nth(2n, p), (depth + 2n))], nn, 0n);
        return xaSbCheckTypedParams(tail(ps), depth, nn2);
      } else {
        throw new Error("Sandbox improper list in code position");
      }
    } else {
      throw new Error("Sandbox improper list in code position");
    }
  }
}

/** Ensures sandboxed `data` declarations do not define ADT variants shadowing `xa-std-*` or `__xa_*` names. */
export function xaSbCheckDataVars(vs: unknown): unknown {
  if ((vs === null)) {
    return true;
  } else if ((pairp(vs) === null)) {
    throw new Error("Sandbox improper list in code position");
  } else {
    const v = head(vs);
    const vn = (symbolp(v) ? al_str(v) : ((pairp(v) && symbolp(head(v))) ? al_str(head(v)) : ""));
    if (((al_len(vn) > 0n) && al_truthy(xaSbStdOrIntNameP(vn)))) {
      throw new Error("Sandbox forbids redefining stdlib/internal functions");
    } else {
      return xaSbCheckDataVars(tail(vs));
    }
  }
}

/** Per-special-form sandbox AST validator checking proper-list shapes, stdlib redefinition bans, and complexity caps. */
export function xaSbAstForm(hd: unknown, hn: unknown, args: unknown, depth: unknown, rem: unknown, nodes: unknown, ormult: unknown): unknown {
  if (al_equal(hn, "quote")) {
    if (((pairp(args) === null) || (!(tail(args) === null)))) {
      throw new Error("Sandbox improper list in code position");
    } else {
      const nn = xaSbCheckQuoted(head(args), (depth + 1n), nodes);
      return xaSbAstLoop(rem, nn, ormult);
    }
  } else if (al_equal(hn, "quasiquote")) {
    if (((pairp(args) === null) || (!(tail(args) === null)))) {
      throw new Error("Sandbox improper list in code position");
    } else {
      const qpr = xaSbCheckQqLoop([[head(args), (depth + 1n), 0n]], rem, (nodes + 1n), 0n);
      return xaSbAstLoop(head(qpr), tail(qpr), ormult);
    }
  } else if (al_equal(hn, "__xa_vec_lit")) {
    const _ok = xaSbCheckProperList(args, 4096n);
    const nn = xaSbCheckQuoted(args, (depth + 1n), nodes);
    return xaSbAstLoop(rem, nn, ormult);
  } else if ((al_equal(hn, "let") || al_equal(hn, "let*"))) {
    if ((pairp(args) === null)) {
      throw new Error("Sandbox improper list in code position");
    } else {
      const bpr = xaSbCheckLetBnds(head(args), depth, rem, nodes);
      const pr = xaSbPushListChecked(tail(args), (depth + 1n), head(bpr), tail(bpr));
      return xaSbAstLoop(head(pr), tail(pr), ormult);
    }
  } else if (al_equal(hn, "cond")) {
    const pr = xaSbCheckCondCls(args, depth, rem, nodes);
    return xaSbAstLoop(head(pr), tail(pr), ormult);
  } else if (al_equal(hn, "case")) {
    if ((pairp(args) === null)) {
      throw new Error("Sandbox improper list in code position");
    } else {
      const cpr = xaSbCheckCaseCls(tail(args), depth, cons(cons(head(args), (depth + 1n)), rem), (nodes + 1n));
      return xaSbAstLoop(head(cpr), tail(cpr), ormult);
    }
  } else if (al_equal(hn, "match")) {
    if ((pairp(args) === null)) {
      throw new Error("Sandbox improper list in code position");
    } else {
      const mpr = xaSbCheckMatchCls(tail(args), depth, cons(cons(head(args), (depth + 1n)), rem), (nodes + 1n), ormult);
      return xaSbAstLoop(nth(0n, mpr), nth(1n, mpr), nth(2n, mpr));
    }
  } else if (al_equal(hn, "recv-match")) {
    const rpr = xaSbCheckRecvCls(args, depth, rem, (nodes + 1n), ormult);
    return xaSbAstLoop(nth(0n, rpr), nth(1n, rpr), nth(2n, rpr));
  } else if (al_equal(hn, "lambda")) {
    if ((pairp(args) === null)) {
      throw new Error("Sandbox improper list in code position");
    } else {
      const nn = xaSbCheckLamParams(head(args), depth, nodes);
      const lh = xaParseLambdaHdr(args);
      const rn = (al_truthy(nth(2n, lh)) ? xaSbCheckDeclLoop([cons(nth(3n, lh), (depth + 1n))], nn) : nn);
      const pr = xaSbPushListChecked(nth(4n, lh), (depth + 1n), rem, rn);
      return xaSbAstLoop(head(pr), tail(pr), ormult);
    }
  } else if ((al_equal(hn, "mv-let") || al_equal(hn, "bind"))) {
    if ((pairp(args) === null)) {
      throw new Error("Sandbox improper list in code position");
    } else {
      const nn = xaSbCheckLamParams(head(args), depth, nodes);
      const pr = xaSbPushListChecked(tail(args), (depth + 1n), rem, nn);
      return xaSbAstLoop(head(pr), tail(pr), ormult);
    }
  } else if ((al_equal(hn, "defun") ||
    al_equal(hn, "def") ||
    al_equal(hn, "def-") ||
    al_equal(hn, "defun-local"))) {
    const fn0 = (pairp(args) ? xaDefHdrName(head(args)) : null);
    if (((pairp(args) === null) || (fn0 === null) || (pairp(tail(args)) === null))) {
      throw new Error("Sandbox improper list in code position");
    } else if (al_truthy(xaSbStdOrIntNameP(al_str(fn0)))) {
      throw new Error("Sandbox forbids redefining stdlib/internal functions");
    } else {
      const hn0 = (
        pairp(head(args))
          ? xaSbCheckDeclLoop([cons(head(args), (depth + 1n))], (nodes + 1n))
          : (nodes + 1n)
      );
      const pn = xaSbCheckTypedParams(nth(1n, args), depth, hn0);
      const rest = tail(tail(args));
      if (al_truthy(xaDefunHasRetP(rest))) {
        const rn = xaSbCheckDeclLoop([cons(nth(1n, rest), (depth + 1n))], pn);
        const pr = xaSbPushListChecked(tail(tail(rest)), (depth + 1n), rem, rn);
        return xaSbAstLoop(head(pr), tail(pr), ormult);
      } else {
        const pr = xaSbPushListChecked(rest, (depth + 1n), rem, pn);
        return xaSbAstLoop(head(pr), tail(pr), ormult);
      }
    }
  } else if (al_equal(hn, "defvar")) {
    if (((pairp(args) === null) || (symbolp(head(args)) === null))) {
      throw new Error("Sandbox improper list in code position");
    } else if (al_truthy(xaSbStdOrIntNameP(al_str(head(args))))) {
      throw new Error("Sandbox forbids redefining stdlib/internal functions");
    } else {
      const pr = xaSbPushListChecked(tail(args), (depth + 1n), rem, (nodes + 1n));
      return xaSbAstLoop(head(pr), tail(pr), ormult);
    }
  } else if ((al_equal(hn, "defstruct") ||
    al_equal(hn, "struct") ||
    al_equal(hn, "data") ||
    al_equal(hn, "type"))) {
    if (((pairp(args) === null) ||
      ((symbolp(head(args)) === null) && (!(pairp(head(args)) && symbolp(head(head(args)))))))) {
      throw new Error("Sandbox improper list in code position");
    } else {
      const tn0 = (symbolp(head(args)) ? head(args) : head(head(args)));
      if (al_truthy(xaSbStdOrIntNameP(al_str(tn0)))) {
        throw new Error("Sandbox forbids redefining stdlib/internal functions");
      } else {
        const _dok = (al_equal(hn, "data") ? xaSbCheckDataVars(tail(args)) : true);
        const dpr = xaSbPushListChecked((pairp(head(args)) ? args : tail(args)), (depth + 1n), null, (nodes + 1n));
        const nn = xaSbCheckDeclLoop(head(dpr), tail(dpr));
        return xaSbAstLoop(rem, nn, ormult);
      }
    }
  } else {
    const pr = xaSbPushListChecked(args, (depth + 1n), rem, nodes);
    return xaSbAstLoop(head(pr), tail(pr), ormult);
  }
}

/** Explicit-stack sandbox AST validation driver enforcing max depth (128), max nodes (32,768), and match expansion caps. */
export function xaSbAstLoop(stk: unknown, nodes: unknown, ormult: unknown): unknown {
  if ((nodes > 32768n)) {
    throw new Error("Sandbox AST node limit exceeded");
  } else if ((stk === null)) {
    return nodes;
  } else {
    const top = head(stk);
    const rem = tail(stk);
    const node = head(top);
    const depth = tail(top);
    if ((depth > 128n)) {
      throw new Error("Sandbox AST depth limit exceeded");
    } else if ((pairp(node) === null)) {
      return xaSbAstLoop(rem, nodes, ormult);
    } else {
      const hd = head(node);
      if (symbolp(hd)) {
        return xaSbAstForm(hd, stringDowncase(al_str(hd)), tail(node), depth, rem, nodes, ormult);
      } else {
        const pr = xaSbPushListChecked(node, (depth + 1n), rem, nodes);
        return xaSbAstLoop(head(pr), tail(pr), ormult);
      }
    }
  }
}

/** Entry point validating raw user forms against all sandbox AST resource and redefinition invariants. */
export function xaSbValidateAst(forms: unknown): unknown {
  const init = xaSbPushListChecked(forms, 0n, null, 0n);
  return xaSbAstLoop(head(init), tail(init), 0n);
}

/** Pushes expressions tagged with lexical bound-var set and top-level flag onto the `--pure` syntax check stack. */
export function xaPurePushItems(xs: unknown, bnd: unknown, istop: unknown, stk: unknown): unknown {
  if ((xs === null)) {
    return stk;
  } else {
    return xaPurePushItems(tail(xs), bnd, istop, cons([head(xs), bnd, istop], stk));
  }
}

/** Extracts parameter symbol names (from bare or typed specs) to extend lexical scope during `--pure` checking. */
export function xaPureParamNames(ps: unknown, acc: unknown): unknown {
  if ((pairp(ps) === null)) {
    return reverse(acc);
  } else {
    const p = head(ps);
    const sym0 = (pairp(p) ? head(p) : p);
    const nacc = (symbolp(sym0) ? cons(sym0, acc) : acc);
    return xaPureParamNames(tail(ps), nacc);
  }
}

/** Queues parameter refinement predicates onto the `--pure` syntax check stack under the function's parameter scope. */
export function xaPurePushParamPreds(ps: unknown, bnd: unknown, stk: unknown): unknown {
  if ((ps === null)) {
    return stk;
  } else {
    const p = head(ps);
    const ns = (
      (pairp(p) && pairp(tail(p)) && pairp(tail(tail(p))))
        ? cons([nth(2n, p), bnd, null], stk)
        : stk
    );
    return xaPurePushParamPreds(tail(ps), bnd, ns);
  }
}

/** Queues `let`/`par-let` initializer RHSs under outer scope and body forms under the extended lexical scope. */
export function xaPurePushLet(bnds: unknown, bnd: unknown, body: unknown, stk: unknown, acc: unknown): unknown {
  if ((bnds === null)) {
    return xaPurePushItems(body, xaSymSetAddList(acc, bnd), null, stk);
  } else {
    const b = head(bnds);
    if ((pairp(b) && pairp(tail(b)))) {
      const bv = xaMacBndVar(b);
      const nacc = (symbolp(bv) ? cons(bv, acc) : acc);
      return xaPurePushLet(tail(bnds), bnd, body, cons([nth(1n, b), bnd, null], stk), nacc);
    } else {
      return xaPurePushLet(tail(bnds), bnd, body, stk, acc);
    }
  }
}

/** Queues `let*` initializer RHSs sequentially with incrementally extended lexical scope before checking the body. */
export function xaPurePushLetstar(bnds: unknown, bnd: unknown, body: unknown, stk: unknown): unknown {
  if ((bnds === null)) {
    return xaPurePushItems(body, bnd, null, stk);
  } else {
    const b = head(bnds);
    if ((pairp(b) && pairp(tail(b)))) {
      const bv = xaMacBndVar(b);
      const nbnd = (symbolp(bv) ? xaAvlPut(al_str(bv), true, bnd) : bnd);
      return xaPurePushLetstar(tail(bnds), nbnd, body, cons([nth(1n, b), bnd, null], stk));
    } else {
      return xaPurePushLetstar(tail(bnds), bnd, body, stk);
    }
  }
}

/** Queues all test and body subforms of `cond` clauses onto the `--pure` syntax check stack. */
export function xaPurePushCond(cls: unknown, bnd: unknown, stk: unknown): unknown {
  if ((cls === null)) {
    return stk;
  } else {
    const cl = head(cls);
    const ns = (pairp(cl) ? xaPurePushItems(cl, bnd, null, stk) : stk);
    return xaPurePushCond(tail(cls), bnd, ns);
  }
}

/** Queues `case` clause body expressions for `--pure` syntax checking while skipping datum keys. */
export function xaPurePushCase(cls: unknown, bnd: unknown, stk: unknown): unknown {
  if ((cls === null)) {
    return stk;
  } else {
    const cl = head(cls);
    const ns = (pairp(cl) ? xaPurePushItems(tail(cl), bnd, null, stk) : stk);
    return xaPurePushCase(tail(cls), bnd, ns);
  }
}

/** Queues `match`/`recv-match` clause guards, bodies, and `:after` timeouts with pattern-bound variables in scope. */
export function xaPurePushMatch(cls: unknown, bnd: unknown, isrecv: unknown, stk: unknown): unknown {
  if ((cls === null)) {
    return stk;
  } else {
    const cl = head(cls);
    if ((pairp(cl) === null)) {
      return xaPurePushMatch(tail(cls), bnd, isrecv, stk);
    } else {
      const pat = head(cl);
      const crest = tail(cl);
      if ((al_truthy(isrecv) &&
        pairp(pat) &&
        symbolp(head(pat)) &&
        al_equal(stringDowncase(al_str(head(pat))), ":after"))) {
        const s1 = (pairp(tail(pat)) ? cons([nth(1n, pat), bnd, null], stk) : stk);
        return xaPurePushMatch(tail(cls), bnd, isrecv, xaPurePushItems(crest, bnd, null, s1));
      } else {
        const pvs = xaMacAvlValsStk([xaMacPatFlatVarsLoop([pat], null, null, null)], null);
        const pbnd = xaSymSetAddList(pvs, bnd);
        const exprs = (
          (pairp(crest) && symbolp(head(crest)) && al_equal(stringDowncase(al_str(head(crest))), ":when"))
            ? tail(crest)
            : crest
        );
        return xaPurePushMatch(tail(cls), bnd, isrecv, xaPurePushItems(exprs, pbnd, null, stk));
      }
    }
  }
}

/**
 * Recognizes declarative top-level forms (`import`, `export`, `struct`, `data`, internal metas) skipped by
 * `--pure` checking.
 */
export function xaPureTopSkipP(hn: unknown): unknown {
  return (
    al_equal(hn, "import") ||
    (
      al_equal(hn, "export") ||
      (
        al_equal(hn, "extern-c") ||
        (
          al_equal(hn, "export-c") ||
          (
            al_equal(hn, "defstruct") ||
            (
              al_equal(hn, "struct") ||
              (
                al_equal(hn, "data") ||
                (
                  al_equal(hn, "type") ||
                  (
                    al_equal(hn, "__xa_struct_meta") ||
                    (
                      al_equal(hn, "__xa_data_meta") ||
                      (
                        al_equal(hn, "__xa_type_meta") ||
                        (al_equal(hn, "__xa_newtype_meta") || al_equal(hn, "__xa_mod_priv_meta"))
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

/**
 * Explicit-stack `--pure` syntax gate rejecting imperative forms (`defvar`, `setq`, `while`) and typed
 * `lambda`/`bind` params.
 */
export function xaPureSyntaxLoop(stk: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const it = head(stk);
    const rem = tail(stk);
    const expr = nth(0n, it);
    const bnd = nth(1n, it);
    const istop = nth(2n, it);
    if ((pairp(expr) === null)) {
      return xaPureSyntaxLoop(rem);
    } else {
      const hd = head(expr);
      const args = tail(expr);
      if ((symbolp(hd) === null)) {
        return xaPureSyntaxLoop(xaPurePushItems(expr, bnd, null, rem));
      } else {
        const raw = al_str(hd);
        const hn = stringDowncase(raw);
        if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
          return xaPureSyntaxLoop(rem);
        } else if (al_equal(hn, "quasiquote")) {
          if ((pairp(args) && (tail(args) === null))) {
            return xaPureSyntaxLoop(cons([xaQqExpandArgs(args), bnd, null], rem));
          } else {
            return xaPureSyntaxLoop(rem);
          }
        } else if ((al_truthy(istop) && al_equal(hn, "defmacro"))) {
          if (((pairp(args) === null) || (pairp(tail(args)) === null) || (pairp(tail(tail(args))) === null))) {
            return xaPureSyntaxLoop(rem);
          } else {
            return xaPureSyntaxLoop(xaPurePushItems(tail(tail(args)), bnd, null, rem));
          }
        } else if ((al_truthy(istop) && al_equal(hn, "module"))) {
          if ((pairp(args) && pairp(tail(args)))) {
            return xaPureSyntaxLoop(xaPurePushItems(tail(args), bnd, true, rem));
          } else {
            return xaPureSyntaxLoop(rem);
          }
        } else if ((al_truthy(istop) && al_equal(hn, "__xa_mod_top"))) {
          if ((pairp(args) && pairp(tail(args)))) {
            return xaPureSyntaxLoop(cons([nth(1n, args), bnd, true], rem));
          } else {
            return xaPureSyntaxLoop(rem);
          }
        } else if ((al_truthy(istop) && al_truthy(xaPureTopSkipP(hn)))) {
          return xaPureSyntaxLoop(rem);
        } else if (al_equal(hn, "defvar")) {
          throw new Error("Pure error: Alien is strictly pure; defvar is not supported");
        } else if (al_equal(hn, "setq")) {
          throw new Error("Pure error: Alien is strictly pure; setq is not supported");
        } else if (al_equal(hn, "while")) {
          throw new Error("Pure error: Alien is strictly pure; while is not supported");
        } else if ((al_equal(hn, "defun") ||
          al_equal(hn, "defun-local") ||
          al_equal(hn, "def") ||
          al_equal(hn, "def-"))) {
          if (((pairp(args) === null) || (pairp(tail(args)) === null) || (pairp(tail(tail(args))) === null))) {
            return xaPureSyntaxLoop(rem);
          } else {
            const ps = nth(1n, args);
            const fntps = (
              pairp(head(args))
                ? xaStrListToAvl(nth(2n, xaParseFnHdr(head(args), "Function error")), null)
                : null
            );
            const nbnd = xaSymSetAddList(xaPureParamNames(ps, null), bnd);
            const sig = xaSplitDefunSig(tail(tail(args)));
            const s1 = xaPurePushItems(nth(4n, sig), nbnd, null, xaPurePushParamPreds(ps, nbnd, rem));
            const sp = (
              (al_truthy(head(sig)) && pairp(nth(1n, sig)))
                ? xaSplitRetRefinementTp(nth(1n, sig), null, null, fntps)
                : cons(null, null)
            );
            const s2 = ((tail(sp) === null) ? s1 : cons([tail(sp), xaAvlPut("result", true, nbnd), null], s1));
            return xaPureSyntaxLoop(s2);
          }
        } else if ((al_equal(hn, "let") || al_equal(hn, "par-let"))) {
          if ((pairp(args) === null)) {
            return xaPureSyntaxLoop(rem);
          } else if (al_truthy(xaProperListP(head(args)))) {
            return xaPureSyntaxLoop(xaPurePushLet(head(args), bnd, tail(args), rem, null));
          } else {
            return xaPureSyntaxLoop(xaPurePushItems(args, bnd, null, rem));
          }
        } else if (al_equal(hn, "let*")) {
          if ((pairp(args) === null)) {
            return xaPureSyntaxLoop(rem);
          } else {
            return xaPureSyntaxLoop(xaPurePushLetstar(head(args), bnd, tail(args), rem));
          }
        } else if ((al_equal(hn, "mv-let") || al_equal(hn, "bind"))) {
          if (((pairp(args) === null) || (pairp(tail(args)) === null))) {
            return xaPureSyntaxLoop(rem);
          } else {
            const nbnd = xaSymSetAddList(xaPureParamNames(xaPureIdChk(head(args)), null), bnd);
            return xaPureSyntaxLoop(cons([nth(1n, args), bnd, null], xaPurePushItems(tail(tail(args)), nbnd, null, rem)));
          }
        } else if (al_equal(hn, "lambda")) {
          if ((pairp(args) === null)) {
            return xaPureSyntaxLoop(rem);
          } else {
            const _idok = xaPureIdChk(xaRefLamStripPreds(head(args)));
            const lh = xaParseLambdaHdr(args);
            const _retok = (
              (al_truthy(nth(2n, lh)) && al_truthy(xaLamRetHasUniqP(nth(3n, lh))))
                ? (() => { throw new Error("Type error: uniqueness annotation ! is not supported in lambda return type"); })()
                : true
            );
            const nbnd = xaSymSetAddList(nth(1n, lh), bnd);
            return xaPureSyntaxLoop(xaPurePushItems(nth(4n, lh), nbnd, null, rem));
          }
        } else if (al_equal(hn, "cond")) {
          return xaPureSyntaxLoop(xaPurePushCond(args, bnd, rem));
        } else if (al_equal(hn, "case")) {
          if ((pairp(args) === null)) {
            return xaPureSyntaxLoop(rem);
          } else {
            return xaPureSyntaxLoop(cons([head(args), bnd, null], xaPurePushCase(tail(args), bnd, rem)));
          }
        } else if (al_equal(hn, "match")) {
          if ((pairp(args) === null)) {
            return xaPureSyntaxLoop(rem);
          } else {
            return xaPureSyntaxLoop(cons([head(args), bnd, null], xaPurePushMatch(tail(args), bnd, null, rem)));
          }
        } else if (al_equal(hn, "recv-match")) {
          return xaPureSyntaxLoop(xaPurePushMatch(args, bnd, true, rem));
        } else {
          return xaPureSyntaxLoop(xaPurePushItems(args, bnd, null, rem));
        }
      }
    }
  }
}

/** Reports whether any binder in a `lambda`/`bind`/`mv-let` binder list carries a `(var Type)` annotation. */
export function xaPureTypedBinderP(ps: unknown): unknown {
  if (pairp(ps)) {
    if (pairp(head(ps))) {
      return true;
    } else {
      return xaPureTypedBinderP(tail(ps));
    }
  } else {
    return null;
  }
}

/** Tail-recursive validator for `lambda`/`bind`/`mv-let` binder lists accepting bare non-nil symbols or 2-elem `(sym Type)` without `!` unique types. */
export function xaPureIdChkLoop(ps: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if ((pairp(ps) === null)) {
    throw new Error("Malformed lambda/bind parameter specification");
  } else {
    const p = head(ps);
    if ((symbolp(p) && (al_bool((p === null)) === null))) {
      return xaPureIdChkLoop(tail(ps));
    } else if ((pairp(p) &&
      al_truthy(xaProperListP(p)) &&
      symbolp(head(p)) &&
      (al_bool((head(p) === null)) === null) &&
      pairp(tail(p)) &&
      (tail(tail(p)) === null))) {
      if (al_truthy(xaTypeIsUniqueP(nth(1n, p)))) {
        throw new Error("Type error: uniqueness annotation ! is not supported in lambda/bind (unique typed parameters are not supported)");
      } else {
        const _b = xaBorChkLambdaParam(nth(1n, p));
        return xaPureIdChkLoop(tail(ps));
      }
    } else {
      throw new Error("Malformed lambda/bind parameter specification");
    }
  }
}

/** Validates `lambda`/`bind`/`mv-let` binder lists, allowing optional 2-elem `(var Type)` annotations while rejecting `!` unique types and malformed binders. */
export function xaPureIdChk(ps: unknown): unknown {
  const _ok = xaPureIdChkLoop(ps);
  return ps;
}

/**
 * Post-alias-expansion twin of the `!` check in `xa-pure-id-chk-loop` for `lambda`/`bind`/`mv-let` binders, so a binder
 * typed through `(type UV (!vec i64))` is rejected at every optimization level (and on every target) with the same message.
 */
export function xaChkBinderUniqLoop(ps: unknown): unknown {
  if ((pairp(ps) === null)) {
    return true;
  } else if ((pairp(head(ps)) && pairp(tail(head(ps))) && al_truthy(xaTypeIsUniqueP(nth(1n, head(ps)))))) {
    throw new Error("Type error: uniqueness annotation ! is not supported in lambda/bind (unique typed parameters are not supported)");
  } else if ((pairp(head(ps)) && pairp(tail(head(ps))))) {
    const _b = xaBorChkLambdaParam(nth(1n, head(ps)));
    return xaChkBinderUniqLoop(tail(ps));
  } else {
    return xaChkBinderUniqLoop(tail(ps));
  }
}

/**
 * Post-alias-expansion check rejecting `(values ...)` annotations on `lambda`/`bind`/`mv-let` binders even under
 * `--no-typecheck`.
 */
export function xaChkBinderNotValuesLoop(ps: unknown): unknown {
  if ((pairp(ps) === null)) {
    return true;
  } else if ((pairp(head(ps)) && pairp(tail(head(ps))))) {
    const _ok = xaChkNotValuesType(nth(1n, head(ps)));
    return xaChkBinderNotValuesLoop(tail(ps));
  } else {
    return xaChkBinderNotValuesLoop(tail(ps));
  }
}

/**
 * Post-alias-expansion validation for `lambda` headers: rejects `!` unique parameter or return annotations and
 * `(values ...)` parameter annotations uniformly across optimization levels and `--no-typecheck`.
 */
export function xaChkLamHdrTypes(lh: unknown): unknown {
  const ps = nth(0n, lh);
  const _uq = xaChkBinderUniqLoop(ps);
  const _nv = xaChkBinderNotValuesLoop(ps);
  if ((al_truthy(nth(2n, lh)) && al_truthy(xaLamRetHasUniqP(nth(3n, lh))))) {
    throw new Error("Type error: uniqueness annotation ! is not supported in lambda/bind");
  } else if (al_truthy(nth(2n, lh))) {
    return xaBorChkNotHere(nth(3n, lh));
  } else {
    return true;
  }
}

/** Entry point verifying that all user forms obey Alien's pure-functional syntax subset (`--pure`). */
export function xaCheckPureSyntax(forms: unknown): unknown {
  return xaPureSyntaxLoop(xaPurePushItems(forms, null, true, null));
}

/**
 * True when raw AST worklist `stk` holds a vector object, `__xa_vec_lit`, `__xa_qs`, or the empty symbol `||` (failing
 * closed to sandbox: quoted vectors compile as vectors, only quasiquote `__xa_qs` binders are admitted, and the sandbox
 * types `'||` as the singleton `sym:` that never widens to `sym`).
 */
// local
function xaFevHasVeclitP(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (vecp(x)) {
      return true;
    } else if (symbolp(x)) {
      const s = stringDowncase(al_str(x));
      if ((al_equal(s, "__xa_vec_lit") || al_equal(s, "__xa_qs") || al_equal(s, ""))) {
        return true;
      } else {
        return xaFevHasVeclitP(rem);
      }
    } else if (pairp(x)) {
      return xaFevHasVeclitP(cons(head(x), cons(tail(x), rem)));
    } else {
      return xaFevHasVeclitP(rem);
    }
  }
}

/** Verify a quasiquote template is structurally valid (and contains no vector literals) before calling `xa-qq-expand-args`. */
// local
function xaFevQqOkP(stk: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const it = head(stk);
    const rem = tail(stk);
    const e = head(it);
    const d = tail(it);
    if (vecp(e)) {
      return null;
    } else if ((!pairp(e))) {
      return xaFevQqOkP(rem);
    } else {
      const hd = head(e);
      const tl = tail(e);
      if ((symbolp(hd) && al_equal(stringDowncase(al_str(hd)), "__xa_vec_lit"))) {
        return null;
      } else if ((symbolp(hd) && al_equal(stringDowncase(al_str(hd)), "unquote"))) {
        if ((pairp(tl) && (tail(tl) === null))) {
          if ((d === 0n)) {
            return xaFevQqOkP(rem);
          } else {
            return xaFevQqOkP(cons(cons(head(tl), al_wrap((d - 1n))), rem));
          }
        } else {
          return null;
        }
      } else if ((symbolp(hd) && al_equal(stringDowncase(al_str(hd)), "unquote-splicing"))) {
        if ((pairp(tl) && (tail(tl) === null) && (d > 0n))) {
          return xaFevQqOkP(cons(cons(head(tl), al_wrap((d - 1n))), rem));
        } else {
          return null;
        }
      } else if ((symbolp(hd) && al_equal(stringDowncase(al_str(hd)), "quasiquote"))) {
        if ((pairp(tl) && (tail(tl) === null))) {
          return xaFevQqOkP(cons(cons(head(tl), al_wrap((d + 1n))), rem));
        } else {
          return null;
        }
      } else if (((d === 0n) &&
        pairp(hd) &&
        symbolp(head(hd)) &&
        al_equal(stringDowncase(al_str(head(hd))), "unquote-splicing"))) {
        if ((pairp(tail(hd)) && (tail(tail(hd)) === null))) {
          return xaFevQqOkP(cons(cons(tl, 0n), rem));
        } else {
          return null;
        }
      } else {
        return xaFevQqOkP(cons(cons(hd, d), cons(cons(tl, d), rem)));
      }
    }
  }
}

/** Lower a `->>` pipeline `(x step1 ...)` into nested calls; returns `(t . lowered)` or `nil` on malformed step. */
// local
function xaFevThreadLoop(cur: unknown, steps: unknown): unknown {
  if ((steps === null)) {
    return cons(true, cur);
  } else {
    const st = head(steps);
    if ((symbolp(st) && (!(st === null)) && (!(al_eq(st, true))))) {
      return xaFevThreadLoop([st, cur], tail(steps));
    } else if ((pairp(st) && (xaFevPlen(st, 0n) >= 1n))) {
      return xaFevThreadLoop(xaAppendFast(st, [cur]), tail(steps));
    } else {
      return null;
    }
  }
}

/** True when `hn` is a supported direct-host builtin and `argc` matches its exact arity. */
// local
function xaFevBiArityOkP(hn: unknown, argc: unknown): unknown {
  if (al_truthy(xaStrIn(hn, "list", "append", "cat", "string-append"))) {
    return true;
  } else if (al_truthy(xaStrIn(
    hn,
    "car",
    "cdr",
    "caar",
    "cadr",
    "cdar",
    "cddr",
    "reverse",
    "null",
    "not",
    "pairp",
    "symbolp",
    "stringp",
    "numberp",
    "f64p",
    "vecp",
    "str",
    "symbol-to-string",
    "sym",
    "string-to-symbol",
    "string-downcase",
    "len",
    "length",
    "string-length",
    "bytes-concat",
    "bytes-byte",
    "bytes-u32",
    "format-sexp",
    "error",
    "__xam_spl",
    "xa-std-proper-list-p"
  ))) {
    return al_bool((argc === 1n));
  } else if (al_truthy(xaStrIn(
    hn,
    "cons",
    "nth",
    "eq",
    "equal",
    "member",
    "assoc",
    "char-code-at",
    "at",
    "byte",
    "fx+",
    "fx-",
    "fx*",
    "fx/",
    "fxmod",
    "fx=",
    "fx<",
    "fx>",
    "fx<=",
    "fx>=",
    "-",
    "/",
    "mod",
    "=",
    "<",
    ">",
    "<=",
    ">=",
    "__xam_mg",
    "__xam_len",
    "__xam_drop"
  ))) {
    return al_bool((argc === 2n));
  } else if ((al_equal(hn, "+") || al_equal(hn, "*"))) {
    return al_bool((argc >= 2n));
  } else if (al_truthy(xaStrIn(hn, "sub", "substring", "string-find", "string-eq-at"))) {
    return al_bool((argc === 3n));
  } else {
    return null;
  }
}

/** True when every binding in a `let`/`let*` header is a plain `(sym init)` form (rejecting duplicate binders in `let`). */
// local
function xaFevLetBndsOkP(bs: unknown, isStar: unknown, seen: unknown): unknown {
  if ((bs === null)) {
    return true;
  } else if ((pairp(bs) &&
    pairp(head(bs)) &&
    (xaFevPlen(head(bs), 0n) === 2n) &&
    symbolp(head(head(bs))) &&
    (!(head(head(bs)) === null)) &&
    (!(al_eq(head(head(bs)), true))))) {
    const bn = stringDowncase(al_str(head(head(bs))));
    if (((al_truthy(xaChkBadBindP(bn, null)) && (!(al_equal(bn, "__xa_qs")))) ||
      ((!al_truthy(isStar)) && seen.has(bn)))) {
      return null;
    } else {
      return xaFevLetBndsOkP(tail(bs), isStar, (al_truthy(isStar) ? seen : mapPut(seen, bn, true)));
    }
  } else {
    return null;
  }
}

/** Validate plain unannotated `lambda` parameter list into `(t . lowercase-symbols)`, or `nil` on invalid/duplicate params. */
// local
function xaFevLamParamsOk(ps: unknown, seen: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return cons(true, reverse(acc));
  } else if ((pairp(ps) && symbolp(head(ps)) && (!(head(ps) === null)) && (!(al_eq(head(ps), true))))) {
    const bn = stringDowncase(al_str(head(ps)));
    if ((al_equal(bn, "&rest") || al_truthy(xaChkBadBindP(bn, null)) || seen.has(bn))) {
      return null;
    } else {
      return xaFevLamParamsOk(tail(ps), mapPut(seen, bn, true), cons(stringToSymbol(bn), acc));
    }
  } else {
    return null;
  }
}

/** Bind lowercase symbols `xs` into lowercase-string lexical scope map `lex` (allowing shadowing of outer names). */
// local
function xaFevShadowNames(xs: unknown, lex: unknown): unknown {
  if ((xs === null)) {
    return lex;
  } else {
    return xaFevShadowNames(tail(xs), mapPut(lex, al_str(head(xs)), true));
  }
}

/** Insert a list of lowercase variable names into lexical scope map `lex`, returning `nil` on duplicates. */
// local
function xaFevPutNames(xs: unknown, lex: unknown): unknown {
  if ((xs === null)) {
    return lex;
  } else if (lex.has(head(xs))) {
    return null;
  } else {
    return xaFevPutNames(tail(xs), mapPut(lex, head(xs), true));
  }
}

/** Record one atomic `case` datum key into `seen`, returning `nil` on duplicate or unsupported key so the sandbox handles it. */
// local
function xaFevCaseAddAtom(k: unknown, seen: unknown): unknown {
  if (((k === null) || pairp(k) || vecp(k))) {
    return null;
  } else if ((symbolp(k) || numberp(k) || f64p(k) || stringp(k))) {
    const nk = (symbolp(k) ? stringToSymbol(stringDowncase(al_str(k))) : k);
    if (seen.has(nk)) {
      return null;
    } else {
      return mapPut(seen, nk, true);
    }
  } else {
    return null;
  }
}

/** Record a list of `case` datum keys into `seen`, returning updated `seen` or `nil` on duplicate/malformed key. */
// local
function xaFevCaseAddList(ks: unknown, seen: unknown): unknown {
  if ((ks === null)) {
    return seen;
  } else if ((!pairp(ks))) {
    return null;
  } else {
    const s1 = xaFevCaseAddAtom(head(ks), seen);
    if ((s1 === null)) {
      return null;
    } else {
      return xaFevCaseAddList(tail(ks), s1);
    }
  }
}

/** Validate one `case` clause key spec (atom, proper key list, or last-only `t`/`else`) and update duplicate-key set `seen`. */
// local
function xaFevCaseKeyAdd(k: unknown, isLast: unknown, seen: unknown): unknown {
  if ((k === null)) {
    return seen;
  } else if ((symbolp(k) && (al_eq(k, true) || al_equal(stringDowncase(al_str(k)), "else")))) {
    if (al_truthy(isLast)) {
      return seen;
    } else {
      return null;
    }
  } else if (pairp(k)) {
    return xaFevCaseAddList(k, seen);
  } else {
    return xaFevCaseAddAtom(k, seen);
  }
}

/**
 * Pre-pass one expression for the direct host macro evaluator, lowering `quasiquote` and `->>`, normalizing variable and
 * call-head symbols to lowercase interned symbols, and checking bindings, shadowing, and exact arities; returns `(t . expr)` or `nil`.
 */
// local
function xaFevPrepEv(e: unknown, lex: unknown, harity: unknown, kstk: unknown): unknown {
  if (((e === null) || al_eq(e, true) || numberp(e) || f64p(e) || stringp(e))) {
    return xaFevPrepCo(e, harity, kstk);
  } else if (symbolp(e)) {
    const nm = stringDowncase(al_str(e));
    if (lex.has(nm)) {
      return xaFevPrepCo(stringToSymbol(nm), harity, kstk);
    } else {
      return null;
    }
  } else if ((!pairp(e))) {
    return null;
  } else if (((!symbolp(head(e))) || (head(e) === null) || (xaFevPlen(e, 0n) < 1n))) {
    return null;
  } else {
    const args = tail(e);
    const hn = stringDowncase(al_str(head(e)));
    const hd = stringToSymbol(hn);
    if (al_equal(hn, "quote")) {
      if ((pairp(args) && (tail(args) === null) && (!al_truthy(xaFevHasVeclitP([head(args)]))))) {
        return xaFevPrepCo(cons(sym("quote"), args), harity, kstk);
      } else {
        return null;
      }
    } else if (al_equal(hn, "quasiquote")) {
      if ((pairp(args) && (tail(args) === null) && al_truthy(xaFevQqOkP([cons(head(args), 0n)])))) {
        return xaFevPrepEv(xaQqExpandArgs(args), lex, harity, kstk);
      } else {
        return null;
      }
    } else if (al_equal(hn, "->>")) {
      if (pairp(args)) {
        const th = xaFevThreadLoop(head(args), tail(args));
        if ((th === null)) {
          return null;
        } else {
          return xaFevPrepEv(tail(th), lex, harity, kstk);
        }
      } else {
        return null;
      }
    } else if (al_equal(hn, "if")) {
      const n = xaFevPlen(args, 0n);
      if (((n === 2n) || (n === 3n))) {
        return xaFevPrepList(args, lex, harity, cons([1n, hd], kstk));
      } else {
        return null;
      }
    } else if ((al_equal(hn, "and") || al_equal(hn, "or") || al_equal(hn, "progn"))) {
      return xaFevPrepList(args, lex, harity, cons([1n, hd], kstk));
    } else if ((al_equal(hn, "let") || al_equal(hn, "let*"))) {
      const isSt = al_equal(hn, "let*");
      if ((pairp(args) && pairp(tail(args)) && al_truthy(xaFevLetBndsOkP(head(args), isSt, new Map())))) {
        return xaFevPrepBnds(head(args), null, tail(args), hd, lex, lex, isSt, harity, kstk);
      } else {
        return null;
      }
    } else if (al_equal(hn, "cond")) {
      return xaFevPrepCond(args, null, hd, lex, harity, kstk);
    } else if (al_equal(hn, "case")) {
      if (pairp(args)) {
        return xaFevPrepEv(head(args), lex, harity, cons([4n, hd, tail(args), lex], kstk));
      } else {
        return null;
      }
    } else if (al_equal(hn, "lambda")) {
      if ((pairp(args) &&
        pairp(tail(args)) &&
        (!(symbolp(nth(1n, args)) && al_equal(stringDowncase(al_str(nth(1n, args))), "->"))))) {
        const pr = xaFevLamParamsOk(head(args), new Map(), null);
        if ((pr === null)) {
          return null;
        } else {
          const pnames = tail(pr);
          const body = tail(args);
          const b0 = ((tail(body) === null) ? head(body) : cons(sym("progn"), body));
          return xaFevPrepEv(b0, xaFevShadowNames(pnames, lex), harity, cons([7n, hd, pnames], kstk));
        }
      } else {
        return null;
      }
    } else if (lex.has(hn)) {
      return xaFevPrepList(args, lex, harity, cons([1n, hd], kstk));
    } else if (harity.has(hn)) {
      if ((xaFevPlen(args, 0n) === (harity.get(hn) ?? null))) {
        return xaFevPrepList(args, lex, harity, cons([1n, hd], kstk));
      } else {
        return null;
      }
    } else if (al_truthy(xaFevBiArityOkP(hn, xaFevPlen(args, 0n)))) {
      return xaFevPrepList(args, lex, harity, cons([1n, hd], kstk));
    } else {
      return null;
    }
  }
}

/** Pre-pass a list of argument/body expressions under `lex` onto continuation stack `kstk`. */
// local
function xaFevPrepList(xs: unknown, lex: unknown, harity: unknown, kstk: unknown): unknown {
  if ((xs === null)) {
    return xaFevPrepCo(null, harity, kstk);
  } else {
    return xaFevPrepEv(head(xs), lex, harity, cons([0n, null, tail(xs), lex], kstk));
  }
}

/** Pre-pass `let`/`let*` binding initializers then body expressions tracking static lexical bindings. */
// local
function xaFevPrepBnds(bs: unknown, done: unknown, body: unknown, hd: unknown, olex: unknown, blex: unknown, isSt: unknown, harity: unknown, kstk: unknown): unknown {
  if ((bs === null)) {
    return xaFevPrepList(body, blex, harity, cons([2n, hd, reverse(done)], kstk));
  } else {
    const b = head(bs);
    const bn = stringDowncase(al_str(head(b)));
    const ilev = (al_truthy(isSt) ? blex : olex);
    return xaFevPrepEv(nth(1n, b), ilev, harity, cons([3n, hd, stringToSymbol(bn), done, tail(bs), body, olex, mapPut(blex, bn, true), isSt], kstk));
  }
}

/** Pre-pass `cond` clauses validating non-empty clauses and honoring lexical shadowing of `else`. */
// local
function xaFevPrepCond(cls: unknown, done: unknown, hd: unknown, lex: unknown, harity: unknown, kstk: unknown): unknown {
  if ((cls === null)) {
    return xaFevPrepCo(cons(hd, reverse(done)), harity, kstk);
  } else {
    const cl = head(cls);
    if ((pairp(cl) && (xaFevPlen(cl, 0n) >= 1n))) {
      const ct = head(cl);
      if ((symbolp(ct) && al_equal(stringDowncase(al_str(ct)), "else") && (!lex.has("else")))) {
        if ((tail(cl) === null)) {
          return null;
        } else {
          return xaFevPrepList(tail(cl), lex, harity, cons([1n, sym("else")], cons([5n, hd, done, tail(cls), lex], kstk)));
        }
      } else {
        return xaFevPrepList(cl, lex, harity, cons([5n, hd, done, tail(cls), lex], kstk));
      }
    } else {
      return null;
    }
  }
}

/** Pre-pass `case` clauses validating key specs (rejecting duplicates) and pre-passing clause body forms under `lex`. */
// local
function xaFevPrepCase(cls: unknown, done: unknown, hd: unknown, scrut: unknown, lex: unknown, harity: unknown, seen: unknown, kstk: unknown): unknown {
  if ((cls === null)) {
    return xaFevPrepCo(cons(hd, cons(scrut, reverse(done))), harity, kstk);
  } else {
    const cl = head(cls);
    const rest = tail(cls);
    if ((pairp(cl) && (xaFevPlen(cl, 0n) >= 2n))) {
      const s1 = xaFevCaseKeyAdd(head(cl), al_bool((rest === null)), seen);
      if ((s1 === null)) {
        return null;
      } else {
        return xaFevPrepList(tail(cl), lex, harity, cons([6n, hd, scrut, head(cl), done, rest, lex, s1], kstk));
      }
    } else {
      return null;
    }
  }
}

/** Continuation dispatcher for `xa-fev-prep-ev`. */
// local
function xaFevPrepCo(val: unknown, harity: unknown, kstk: unknown): unknown {
  if ((kstk === null)) {
    return cons(true, val);
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const k = head(fr);
    if ((k === 0n)) {
      const nd = cons(val, nth(1n, fr));
      const td = nth(2n, fr);
      if ((td === null)) {
        return xaFevPrepCo(reverse(nd), harity, rem);
      } else {
        return xaFevPrepEv(head(td), nth(3n, fr), harity, cons([0n, nd, tail(td), nth(3n, fr)], rem));
      }
    } else if ((k === 1n)) {
      return xaFevPrepCo(cons(nth(1n, fr), val), harity, rem);
    } else if ((k === 2n)) {
      return xaFevPrepCo(cons(nth(1n, fr), cons(nth(2n, fr), val)), harity, rem);
    } else if ((k === 3n)) {
      return xaFevPrepBnds(nth(4n, fr), cons([nth(2n, fr), val], nth(3n, fr)), nth(5n, fr), nth(1n, fr), nth(6n, fr), nth(7n, fr), nth(8n, fr), harity, rem);
    } else if ((k === 4n)) {
      return xaFevPrepCase(nth(2n, fr), null, nth(1n, fr), val, nth(3n, fr), harity, new Map(), rem);
    } else if ((k === 5n)) {
      return xaFevPrepCond(nth(3n, fr), cons(val, nth(2n, fr)), nth(1n, fr), nth(4n, fr), harity, rem);
    } else if ((k === 6n)) {
      return xaFevPrepCase(nth(5n, fr), cons(cons(nth(3n, fr), val), nth(4n, fr)), nth(1n, fr), nth(2n, fr), nth(6n, fr), harity, nth(7n, fr), rem);
    } else {
      return xaFevPrepCo([nth(1n, fr), nth(2n, fr), val], harity, rem);
    }
  }
}

/** Wrap base type tag `ty` in `d` nested `(list-of ...)` constructors. */
// local
function xaFevWrapListTy(ty: unknown, d: bigint): unknown {
  if ((d <= 0n)) {
    return ty;
  } else {
    return xaFevWrapListTy(cons(sym("list-of"), ty), al_wrap((d - 1n)));
  }
}

/** Tail-recursive parser for scalar/list or nested `(list T)` type annotations (up to depth 4), else `nil`. */
// local
function xaFevScalarTyLoop(rawt: unknown, d: bigint): unknown {
  if ((symbolp(rawt) && (!(rawt === null)))) {
    const s = stringDowncase(al_str(rawt));
    if ((al_equal(s, "i64") ||
      al_equal(s, "str") ||
      al_equal(s, "bool") ||
      al_equal(s, "sym") ||
      al_equal(s, "any") ||
      al_equal(s, "list"))) {
      return xaFevWrapListTy(s, d);
    } else {
      return null;
    }
  } else if (((d < 4n) &&
    pairp(rawt) &&
    (xaFevPlen(rawt, 0n) === 2n) &&
    symbolp(head(rawt)) &&
    al_equal(stringDowncase(al_str(head(rawt))), "list"))) {
    return xaFevScalarTyLoop(nth(1n, rawt), al_wrap((d + 1n)));
  } else {
    return null;
  }
}

/** Normalize a simple scalar/list or nested `(list T)` type annotation to a tag, else `nil`. */
// local
function xaFevScalarTy(rawt: unknown): unknown {
  return xaFevScalarTyLoop(rawt, 0n);
}

/** Parse helper parameter specs (bare symbols or 2-elem `(sym ScalarType)`) into `(names . tys)`, else `nil`. */
// local
function xaFevParseHparams(ps: unknown, nacc: unknown, tacc: unknown): unknown {
  if ((ps === null)) {
    return cons(reverse(nacc), reverse(tacc));
  } else if ((!pairp(ps))) {
    return null;
  } else {
    const p = head(ps);
    if ((symbolp(p) &&
      (!(p === null)) &&
      (!(al_eq(p, true))) &&
      (!(al_equal(stringDowncase(al_str(p)), "&rest"))))) {
      const bn = stringDowncase(al_str(p));
      if (al_truthy(xaChkBadBindP(bn, null))) {
        return null;
      } else {
        return xaFevParseHparams(tail(ps), cons(bn, nacc), cons(null, tacc));
      }
    } else if ((pairp(p) &&
      (xaFevPlen(p, 0n) === 2n) &&
      symbolp(head(p)) &&
      (!(head(p) === null)) &&
      (!(al_eq(head(p), true))))) {
      const bn = stringDowncase(al_str(head(p)));
      const ty = xaFevScalarTy(nth(1n, p));
      if (((ty === null) || al_truthy(xaChkBadBindP(bn, null)))) {
        return null;
      } else {
        return xaFevParseHparams(tail(ps), cons(bn, nacc), cons(ty, tacc));
      }
    } else {
      return null;
    }
  }
}

/** True when helper form head `hhd` is a type/data/struct declaration ignored unless its ops are actually called. */
// local
function xaFevTypeDeclP(hhd: unknown): unknown {
  return (
    al_equal(hhd, "struct") ||
    (al_equal(hhd, "defstruct") || (al_equal(hhd, "data") || al_equal(hhd, "type")))
  );
}

/**
 * Collect eligible helper names and exact arities into `harity`, recording struct/data generated ops as `-1`
 * (so any call fails closed to sandbox) and returning `nil` on duplicate or malformed helpers.
 */
// local
function xaFevCollectHnames(helpers: unknown, harity: unknown): unknown {
  if (((helpers === null) || (harity === null))) {
    return harity;
  } else {
    const hf = head(helpers);
    if ((pairp(hf) && symbolp(head(hf)))) {
      const hhd = stringDowncase(al_str(head(hf)));
      if (al_truthy(xaFevTypeDeclP(hhd))) {
        return xaFevCollectHnames(tail(helpers), xaUmacFevAddTdecl(hhd, hf, harity));
      } else if (((xaFevPlen(hf, 0n) >= 4n) &&
        symbolp(nth(1n, hf)) &&
        (!(nth(1n, hf) === null)) &&
        (al_equal(hhd, "def") ||
          al_equal(hhd, "defun") ||
          al_equal(hhd, "def-") ||
          al_equal(hhd, "defun-local")))) {
        const hnm = stringDowncase(al_str(nth(1n, hf)));
        const np = xaFevPlen(nth(2n, hf), 0n);
        if (((np < 0n) || harity.has(hnm))) {
          return null;
        } else {
          return xaFevCollectHnames(tail(helpers), mapPut(harity, hnm, np));
        }
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** True when any helper parameter type list contains an explicit non-nil type annotation. */
// local
function xaFevAnyTyP(tys: unknown): unknown {
  if ((tys === null)) {
    return null;
  } else if ((!(head(tys) === null))) {
    return true;
  } else {
    return xaFevAnyTyP(tail(tys));
  }
}

/** Convert a list of lowercase string names to interned symbols for zero-alloc symbol-keyed `xa-fev-eval` envs. */
// local
function xaFevStrsToSyms(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaFevStrsToSyms(tail(xs), cons(stringToSymbol(head(xs)), acc));
  }
}

/** Index eligible pure helpers into `(fn-map . has-typed-p)`, checking lexical scope, arity, and rejecting vector literals. */
// local
function xaFevIndexHelpers(helpers: unknown, harity: unknown, fnMap: unknown, typedP: unknown): unknown {
  if ((helpers === null)) {
    return cons(fnMap, typedP);
  } else {
    const hf = head(helpers);
    const hhd = stringDowncase(al_str(head(hf)));
    if (al_truthy(xaFevTypeDeclP(hhd))) {
      return xaFevIndexHelpers(tail(helpers), harity, fnMap, typedP);
    } else {
      const hnm = stringDowncase(al_str(nth(1n, hf)));
      const pinfo = xaFevParseHparams(nth(2n, hf), null, null);
      const lex0 = ((pinfo === null) ? null : xaFevPutNames(head(pinfo), new Map()));
      const sig = xaSplitDefunSig(tail(tail(tail(hf))));
      const cs = xaSplitDefunContracts(nth(4n, sig), null, null, null);
      const rty = (al_truthy(head(sig)) ? xaFevScalarTy(nth(1n, sig)) : sym("none"));
      const body = nth(4n, sig);
      if (((lex0 === null) ||
        (rty === null) ||
        al_truthy(nth(2n, sig)) ||
        al_truthy(xaFevHasVeclitP(body)) ||
        (!(nth(0n, cs) === null)) ||
        (!(nth(1n, cs) === null)) ||
        (!(nth(2n, cs) === null)) ||
        (body === null))) {
        return null;
      } else {
        const b0 = ((tail(body) === null) ? head(body) : cons(sym("progn"), body));
        const bp = xaFevPrepEv(b0, lex0, harity, null);
        if ((bp === null)) {
          return null;
        } else {
          const rty1 = (al_eq(rty, sym("none")) ? null : rty);
          return xaFevIndexHelpers(tail(helpers), harity, mapPut(fnMap, stringToSymbol(hnm), [xaFevStrsToSyms(head(pinfo), null), tail(pinfo), rty1, tail(bp)]), (al_truthy(typedP) ? typedP : ((!(rty1 === null)) ? true : xaFevAnyTyP(tail(pinfo)))));
        }
      }
    }
  }
}

/** Lower symbolic names in a `defmacro` fixed parameter list to lowercase strings. */
// local
function xaFevSymNames(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaFevSymNames(tail(xs), cons(stringDowncase(al_str(head(xs))), acc));
  }
}

/** Index eligible ready `defmacro` definitions into `mac-map`, rejecting empty macro names and vector literals. */
// local
function xaFevIndexMacros(ready: unknown, harity: unknown, macMap: unknown): unknown {
  if ((ready === null)) {
    return macMap;
  } else {
    const mf = head(ready);
    const mname = stringDowncase(al_str(nth(1n, mf)));
    const ps = xaUmacParseParamsLoop(nth(2n, mf), null, null, mname);
    const fixed = xaFevSymNames(head(ps), null);
    const rname = ((tail(ps) === null) ? null : stringDowncase(al_str(tail(ps))));
    const lex0 = xaFevPutNames(fixed, (
      (rname === null)
        ? mapPut(new Map(), "__xam_mid", true)
        : mapPut(mapPut(new Map(), "__xam_mid", true), rname, true)
    ));
    const rawBody = tail(tail(tail(mf)));
    const b0 = ((tail(rawBody) === null) ? head(rawBody) : cons(sym("progn"), rawBody));
    const b1 = xaUmacRwGsEval(b0, null, 0n, null);
    const bp = (
      ((al_len(mname) === 0n) || (lex0 === null) || al_truthy(xaFevHasVeclitP(rawBody)))
        ? null
        : xaFevPrepEv(b1, lex0, harity, null)
    );
    if ((bp === null)) {
      return null;
    } else {
      return xaFevIndexMacros(tail(ready), harity, mapPut(macMap, mname, [
        xaFevStrsToSyms(fixed, null),
        ((rname === null) ? null : stringToSymbol(rname)),
        xaFevPlen(fixed, 0n),
        tail(bp)
      ]));
    }
  }
}

/**
 * True when static type `act` is compatible with declared target type `exp` under Alien gradual typing.
 * True when static type `ty` is a `lambda` function descriptor `('fn arity . ret)`.
 */
// local
function xaFevFnTyP(ty: unknown): unknown {
  return (pairp(ty) && al_eq(head(ty), sym("fn")));
}

/** Check whether actual static type `act` is compatible with expected `exp` (treating `"lam-p"` like `"any"` for builtins). */
// local
function xaFevTyCompatP(act: unknown, exp: unknown): unknown {
  if (((exp === null) ||
    al_equal(exp, "any") ||
    al_equal(act, "any") ||
    al_equal(act, "lam-p") ||
    al_equal(act, "bot") ||
    al_equal(act, exp))) {
    return true;
  } else if ((al_equal(act, "nil") &&
    (al_equal(exp, "bool") ||
      al_equal(exp, "list") ||
      (pairp(exp) && al_eq(head(exp), sym("list-of")))))) {
    return true;
  } else if ((al_equal(act, "pair") && al_equal(exp, "list"))) {
    return true;
  } else if ((pairp(act) && al_eq(head(act), sym("list-of")) && al_equal(exp, "list"))) {
    return true;
  } else {
    return null;
  }
}

/**
 * Check helper-call argument types `atys` against `ptys`, rejecting unannotated lambda parameters (`"lam-p"`) into
 * concrete typed helper parameters so dead-branch call mismatches fall back to the sandbox compiler.
 */
// local
function xaFevTchkUargsP(atys: unknown, ptys: unknown): unknown {
  if (((atys === null) && (ptys === null))) {
    return true;
  } else if (((atys === null) || (ptys === null))) {
    return null;
  } else if ((al_equal(head(atys), "lam-p") && (!(head(ptys) === null)) && (!(al_equal(head(ptys), "any"))))) {
    return null;
  } else if (al_truthy(xaFevTyCompatP(head(atys), head(ptys)))) {
    return xaFevTchkUargsP(tail(atys), tail(ptys));
  } else {
    return null;
  }
}

/** Join two branch static types conservatively, preserving `"lam-p"` polymorphism taint as `"unk"` when mixed. */
// local
function xaFevTyJoin(t1: unknown, t2: unknown): unknown {
  if (al_equal(t1, "bot")) {
    return t2;
  } else if (al_equal(t2, "bot")) {
    return t1;
  } else if (al_equal(t1, t2)) {
    return t1;
  } else if ((al_equal(t1, "unk") || al_equal(t2, "unk") || al_equal(t1, "lam-p") || al_equal(t2, "lam-p"))) {
    return "unk";
  } else if (((al_equal(t1, "pair") || al_equal(t1, "list") || (pairp(t1) && al_eq(head(t1), sym("list-of")))) &&
    (al_equal(t2, "pair") || al_equal(t2, "list") || (pairp(t2) && al_eq(head(t2), sym("list-of")))))) {
    return "list";
  } else if ((al_equal(t1, "nil") &&
    (al_equal(t2, "bool") || al_equal(t2, "list") || (pairp(t2) && al_eq(head(t2), sym("list-of")))))) {
    return t2;
  } else if ((al_equal(t2, "nil") &&
    (al_equal(t1, "bool") || al_equal(t1, "list") || (pairp(t1) && al_eq(head(t1), sym("list-of")))))) {
    return t1;
  } else {
    return "any";
  }
}

/** Join a list of branch static types conservatively into `acc`. */
// local
function xaFevTyJoinAll(ts: unknown, acc: unknown): unknown {
  if ((ts === null)) {
    return acc;
  } else {
    return xaFevTyJoinAll(tail(ts), xaFevTyJoin(acc, head(ts)));
  }
}

/** Check every argument type in `atys` against helper parameter types `ptys`. */
// local
function xaFevTchkArgsP(atys: unknown, ptys: unknown): unknown {
  if (((atys === null) && (ptys === null))) {
    return true;
  } else if (((atys === null) || (ptys === null))) {
    return null;
  } else if (al_truthy(xaFevTyCompatP(head(atys), head(ptys)))) {
    return xaFevTchkArgsP(tail(atys), tail(ptys));
  } else {
    return null;
  }
}

/** Check every argument type in `atys` against a uniform expected type `exp`. */
// local
function xaFevTchkAllP(atys: unknown, exp: unknown): unknown {
  if ((atys === null)) {
    return true;
  } else if (al_truthy(xaFevTyCompatP(head(atys), exp))) {
    return xaFevTchkAllP(tail(atys), exp);
  } else {
    return null;
  }
}

/**
 * Static result type for list/pair accessors (`car`/`cdr`/`caar`/`cadr`/`cdar`/`cddr`) preserving `(list T)` element types
 * and tainting unannotated lambda parameters (`"lam-p"`) as `"unk"` so polymorphic dead-branch mismatches fall back.
 */
// local
function xaFevBiListAcc(hn: unknown, ty: unknown): unknown {
  if (al_equal(ty, "lam-p")) {
    return "unk";
  } else if (al_equal(ty, "unk")) {
    return "unk";
  } else if ((pairp(ty) && al_eq(head(ty), sym("list-of")))) {
    const el = tail(ty);
    if ((al_equal(hn, "car") || al_equal(hn, "cadr"))) {
      return el;
    } else if ((al_equal(hn, "cdr") || al_equal(hn, "cddr"))) {
      return ty;
    } else if (al_equal(hn, "caar")) {
      if ((pairp(el) && al_eq(head(el), sym("list-of")))) {
        return tail(el);
      } else if ((al_equal(el, "any") || al_equal(el, "list") || al_equal(el, "pair") || al_equal(el, "bot"))) {
        return "any";
      } else {
        return null;
      }
    } else {
      if ((pairp(el) && al_eq(head(el), sym("list-of")))) {
        return el;
      } else if ((al_equal(el, "any") || al_equal(el, "list") || al_equal(el, "pair") || al_equal(el, "bot"))) {
        return "any";
      } else {
        return null;
      }
    }
  } else if ((al_equal(ty, "any") ||
    al_equal(ty, "list") ||
    al_equal(ty, "pair") ||
    al_equal(ty, "nil") ||
    al_equal(ty, "bot"))) {
    return "any";
  } else {
    return null;
  }
}

/** Static type check + result type for builtin `hn` applied to `atys`; returns type string or `nil` on mismatch. */
// local
function xaFevBiTchk(hn: unknown, atys: unknown): unknown {
  if (al_equal(hn, "error")) {
    return "bot";
  } else if (al_truthy(xaStrIn(hn, "cat", "string-append", "string-downcase"))) {
    if (al_truthy(xaFevTchkAllP(atys, "str"))) {
      return "str";
    } else {
      return null;
    }
  } else if (al_truthy(xaStrIn(hn, "sub", "substring"))) {
    if (al_truthy(xaFevTchkArgsP(atys, ["str", "i64", "i64"]))) {
      return "str";
    } else {
      return null;
    }
  } else if (al_equal(hn, "string-find")) {
    if (al_truthy(xaFevTchkArgsP(atys, ["str", "str", "i64"]))) {
      return "i64";
    } else {
      return null;
    }
  } else if (al_equal(hn, "string-eq-at")) {
    if (al_truthy(xaFevTchkArgsP(atys, ["str", "i64", "str"]))) {
      return "bool";
    } else {
      return null;
    }
  } else if (al_truthy(xaStrIn(hn, "char-code-at", "byte"))) {
    if (al_truthy(xaFevTchkArgsP(atys, ["str", "i64"]))) {
      return "i64";
    } else {
      return null;
    }
  } else if (al_equal(hn, "string-length")) {
    if (al_truthy(xaFevTchkArgsP(atys, ["str"]))) {
      return "i64";
    } else {
      return null;
    }
  } else if (al_truthy(xaStrIn(hn, "len", "length"))) {
    if (al_truthy(xaFevFnTyP(head(atys)))) {
      return null;
    } else {
      return "i64";
    }
  } else if (al_equal(hn, "at")) {
    if (((!al_truthy(xaFevFnTyP(head(atys)))) && al_truthy(xaFevTyCompatP(nth(1n, atys), "i64")))) {
      const a0 = head(atys);
      if (al_equal(a0, "str")) {
        return "i64";
      } else if ((pairp(a0) && al_eq(head(a0), sym("list-of")))) {
        return tail(a0);
      } else if ((al_equal(a0, "unk") || al_equal(a0, "lam-p"))) {
        return "unk";
      } else {
        return "any";
      }
    } else {
      return null;
    }
  } else if (al_truthy(xaStrIn(hn, "str", "format-sexp"))) {
    return "str";
  } else if (al_equal(hn, "symbol-to-string")) {
    if (al_truthy(xaFevTchkArgsP(atys, ["sym"]))) {
      return "str";
    } else {
      return null;
    }
  } else if (al_truthy(xaStrIn(hn, "bytes-byte", "bytes-u32"))) {
    if (al_truthy(xaFevTchkArgsP(atys, ["i64"]))) {
      return "str";
    } else {
      return null;
    }
  } else if (al_equal(hn, "bytes-concat")) {
    if (al_truthy(xaFevTchkArgsP(atys, ["list"]))) {
      return "str";
    } else {
      return null;
    }
  } else if (al_truthy(xaStrIn(hn, "sym", "string-to-symbol"))) {
    return "sym";
  } else if (al_truthy(xaStrIn(hn, "fx+", "fx-", "fx*", "fx/", "fxmod", "-", "/", "mod"))) {
    if (al_truthy(xaFevTchkArgsP(atys, ["i64", "i64"]))) {
      return "i64";
    } else {
      return null;
    }
  } else if ((al_equal(hn, "+") || al_equal(hn, "*"))) {
    if (al_truthy(xaFevTchkAllP(atys, "i64"))) {
      return "i64";
    } else {
      return null;
    }
  } else if (al_truthy(xaStrIn(hn, "fx=", "fx<", "fx>", "fx<=", "fx>=", "=", "<", ">", "<=", ">="))) {
    if (al_truthy(xaFevTchkArgsP(atys, ["i64", "i64"]))) {
      return "bool";
    } else {
      return null;
    }
  } else if (al_truthy(xaStrIn(
    hn,
    "null",
    "not",
    "pairp",
    "symbolp",
    "stringp",
    "numberp",
    "f64p",
    "vecp",
    "eq",
    "equal",
    "xa-std-proper-list-p"
  ))) {
    return "bool";
  } else if (al_equal(hn, "nth")) {
    if (al_truthy(xaFevTyCompatP(head(atys), "i64"))) {
      const a1 = nth(1n, atys);
      if ((pairp(a1) && al_eq(head(a1), sym("list-of")))) {
        return tail(a1);
      } else if ((al_equal(a1, "unk") || al_equal(a1, "lam-p"))) {
        return "unk";
      } else {
        return "any";
      }
    } else {
      return null;
    }
  } else if (al_truthy(xaStrIn(hn, "car", "cdr", "caar", "cadr", "cdar", "cddr"))) {
    return xaFevBiListAcc(hn, head(atys));
  } else if (al_equal(hn, "__xam_mg")) {
    if (al_truthy(xaFevTchkArgsP(atys, ["i64", "str"]))) {
      return "sym";
    } else {
      return null;
    }
  } else if (al_equal(hn, "__xam_len")) {
    if (al_truthy(xaFevTyCompatP(nth(1n, atys), "i64"))) {
      return "i64";
    } else {
      return null;
    }
  } else if (al_equal(hn, "__xam_drop")) {
    if (al_truthy(xaFevTyCompatP(head(atys), "i64"))) {
      return "any";
    } else {
      return null;
    }
  } else if (al_equal(hn, "reverse")) {
    const a0 = head(atys);
    if ((pairp(a0) && al_eq(head(a0), sym("list-of")))) {
      return a0;
    } else {
      return "list";
    }
  } else if (al_equal(hn, "list")) {
    return "list";
  } else if (al_equal(hn, "cons")) {
    return "pair";
  } else {
    return "any";
  }
}

/**
 * Tail-recursive conservative static type checker over pre-passed expressions (invoked only when typed helpers exist
 * so dead-branch call/return mismatches fall back cleanly to the sandbox compiler).
 */
// local
function xaFevTchkEv(e: unknown, tenv: unknown, fnMap: unknown, req: unknown, kstk: unknown): unknown {
  if ((e === null)) {
    return xaFevTchkCo("nil", fnMap, req, kstk);
  } else if (al_eq(e, true)) {
    return xaFevTchkCo("bool", fnMap, req, kstk);
  } else if (f64p(e)) {
    return xaFevTchkCo("f64", fnMap, req, kstk);
  } else if (numberp(e)) {
    return xaFevTchkCo((() => {
      const d = xaTypIntLitType(e);
      if (al_equal(d, 1n)) {
        return "i64";
      } else if ((al_equal(d, 0n) || al_equal(d, "i64b"))) {
        return "any";
      } else {
        return "int";
      }
    })(), fnMap, req, kstk);
  } else if (stringp(e)) {
    return xaFevTchkCo("str", fnMap, req, kstk);
  } else if (symbolp(e)) {
    return xaFevTchkCo((() => {
      const v = (tenv.get(e) ?? null);
      if ((v === null)) {
        return "any";
      } else {
        return v;
      }
    })(), fnMap, req, kstk);
  } else {
    const hd = head(e);
    const args = tail(e);
    if (al_eq(hd, sym("quote"))) {
      const q = head(args);
      return xaFevTchkCo(((pairp(req) && al_eq(head(req), sym("list-of")) && (xaFevValTyFuel(q, req, 65536n) > 0n)) ? req : ((q === null) ? "nil" : (al_eq(q, true) ? "bool" : (symbolp(q) ? "sym" : (stringp(q) ? "str" : (f64p(q) ? "f64" : (numberp(q) ? (() => {
        const d = xaTypIntLitType(q);
        if (al_equal(d, 1n)) {
          return "i64";
        } else if ((al_equal(d, 0n) || al_equal(d, "i64b"))) {
          return "any";
        } else {
          return "int";
        }
      })() : (pairp(q) ? "list" : "any")))))))), fnMap, req, kstk);
    } else if (al_eq(hd, sym("lambda"))) {
      const pnames = head(args);
      const body = nth(1n, args);
      return xaFevTchkEv(body, xaFevTchkLamPenv(pnames, tenv), fnMap, null, cons([12n, xaFevPlen(pnames, 0n), req], kstk));
    } else if (al_eq(hd, sym("if"))) {
      return xaFevTchkEv(head(args), tenv, fnMap, null, cons([0n, nth(1n, args), (pairp(tail(tail(args))) ? nth(2n, args) : null), tenv, req], kstk));
    } else if (al_eq(hd, sym("progn"))) {
      return xaFevTchkSeq(args, tenv, fnMap, req, kstk);
    } else if ((al_eq(hd, sym("and")) || al_eq(hd, sym("or")))) {
      if ((args === null)) {
        return xaFevTchkCo("bool", fnMap, req, kstk);
      } else {
        return xaFevTchkList(args, tenv, fnMap, cons([7n, al_eq(hd, sym("or")), req], kstk));
      }
    } else if ((al_eq(hd, sym("let")) || al_eq(hd, sym("let*")))) {
      const bs = head(args);
      const body = tail(args);
      if ((bs === null)) {
        return xaFevTchkSeq(body, tenv, fnMap, req, kstk);
      } else {
        return xaFevTchkEv(nth(1n, head(bs)), tenv, fnMap, null, cons([2n, head(head(bs)), tail(bs), body, tenv, tenv, al_eq(hd, sym("let*")), req], kstk));
      }
    } else if (al_eq(hd, sym("cond"))) {
      if ((args === null)) {
        return xaFevTchkCo("nil", fnMap, req, kstk);
      } else {
        return xaFevTchkCond(args, "bot", null, tenv, fnMap, req, kstk);
      }
    } else if (al_eq(hd, sym("case"))) {
      return xaFevTchkEv(head(args), tenv, fnMap, null, cons([4n, tail(args), tenv, req], kstk));
    } else if (tenv.has(hd)) {
      const tv = (tenv.get(hd) ?? null);
      if ((al_equal(tv, "any") || al_equal(tv, "lam-p"))) {
        if ((args === null)) {
          return xaFevTchkCo("any", fnMap, req, kstk);
        } else {
          return xaFevTchkList(args, tenv, fnMap, cons([13n, "any", req], kstk));
        }
      } else if ((pairp(tv) && al_eq(head(tv), sym("fn")) && (head(tail(tv)) === xaFevPlen(args, 0n)))) {
        const rt0 = tail(tail(tv));
        const rt = (al_equal(rt0, "lam-p") ? "unk" : rt0);
        if ((args === null)) {
          return xaFevTchkCo(rt, fnMap, req, kstk);
        } else {
          return xaFevTchkList(args, tenv, fnMap, cons([13n, rt, req], kstk));
        }
      } else {
        return null;
      }
    } else if ((args === null)) {
      return xaFevTchkCall(hd, null, fnMap, req, kstk);
    } else {
      return xaFevTchkList(args, tenv, fnMap, cons([6n, hd, req], kstk));
    }
  }
}

/** Type-check a sequence of body expressions, enforcing `req` only on the tail expression. */
// local
function xaFevTchkSeq(xs: unknown, tenv: unknown, fnMap: unknown, req: unknown, kstk: unknown): unknown {
  if ((xs === null)) {
    return xaFevTchkCo("nil", fnMap, req, kstk);
  } else if ((tail(xs) === null)) {
    return xaFevTchkEv(head(xs), tenv, fnMap, req, kstk);
  } else {
    return xaFevTchkEv(head(xs), tenv, fnMap, null, cons([8n, tail(xs), tenv, req], kstk));
  }
}

/** Type-check a list of expressions under `tenv`, delivering reversed types to `kstk`. */
// local
function xaFevTchkList(xs: unknown, tenv: unknown, fnMap: unknown, kstk: unknown): unknown {
  if ((xs === null)) {
    return xaFevTchkCo(null, fnMap, null, kstk);
  } else {
    return xaFevTchkEv(head(xs), tenv, fnMap, null, cons([5n, null, tail(xs), tenv], kstk));
  }
}

/** Type-check `cond` clauses, checking each clause body against `req` and accounting for implicit nil fallthrough. */
// local
function xaFevTchkCond(cls: unknown, accTy: unknown, hasDef: unknown, tenv: unknown, fnMap: unknown, req: unknown, kstk: unknown): unknown {
  if ((cls === null)) {
    if (((!al_truthy(hasDef)) && (!(req === null)) && (!(al_truthy(xaFevTyCompatP("nil", req)))))) {
      return null;
    } else {
      return xaFevTchkCo((al_truthy(hasDef) ? (al_equal(accTy, "bot") ? "nil" : accTy) : xaFevTyJoin(accTy, "nil")), fnMap, req, kstk);
    }
  } else {
    const cl = head(cls);
    const ct = head(cl);
    const cb = tail(cl);
    if ((al_eq(ct, sym("else")) && (!tenv.has(sym("else"))))) {
      return xaFevTchkSeq(cb, tenv, fnMap, req, cons([3n, tail(cls), accTy, true, tenv, req], kstk));
    } else {
      return xaFevTchkEv(ct, tenv, fnMap, null, cons([9n, cb, tail(cls), accTy, (al_truthy(hasDef) ? hasDef : al_eq(ct, true)), tenv, req], kstk));
    }
  }
}

/** Type-check `case` clause bodies against `req` and account for implicit nil fallthrough when no default clause exists. */
// local
function xaFevTchkCase(cls: unknown, accTy: unknown, hasDef: unknown, tenv: unknown, fnMap: unknown, req: unknown, kstk: unknown): unknown {
  if ((cls === null)) {
    if (((!al_truthy(hasDef)) && (!(req === null)) && (!(al_truthy(xaFevTyCompatP("nil", req)))))) {
      return null;
    } else {
      return xaFevTchkCo((al_truthy(hasDef) ? (al_equal(accTy, "bot") ? "nil" : accTy) : xaFevTyJoin(accTy, "nil")), fnMap, req, kstk);
    }
  } else {
    const cl = head(cls);
    const ck = head(cl);
    const defP = (
      al_truthy(hasDef)
        ? hasDef
        : (symbolp(ck) && (al_eq(ck, true) || al_equal(stringDowncase(al_str(ck)), "else")))
    );
    return xaFevTchkSeq(tail(cl), tenv, fnMap, req, cons([10n, tail(cls), accTy, defP, tenv, req], kstk));
  }
}

/** Verify call `(hd . atys)` against helper signature or builtin table. */
// local
function xaFevTchkCall(hd: unknown, atys: unknown, fnMap: unknown, req: unknown, kstk: unknown): unknown {
  if (fnMap.has(hd)) {
    const hf = (fnMap.get(hd) ?? null);
    if (al_truthy(xaFevTchkUargsP(atys, nth(1n, hf)))) {
      return xaFevTchkCo((() => {
        const rt = nth(2n, hf);
        if ((rt === null)) {
          const it = nth(4n, hf);
          if ((it === null)) {
            return "bot";
          } else {
            return it;
          }
        } else {
          return rt;
        }
      })(), fnMap, req, kstk);
    } else {
      return null;
    }
  } else {
    const rt = xaFevBiTchk(al_str(hd), atys);
    if ((rt === null)) {
      return null;
    } else {
      return xaFevTchkCo(rt, fnMap, req, kstk);
    }
  }
}

/** Continuation dispatcher for `xa-fev-tchk-ev`, failing closed (`nil`) on any type mismatch against `req`. */
// local
function xaFevTchkCo(ty: unknown, fnMap: unknown, req: unknown, kstk: unknown): unknown {
  if (((!(req === null)) && (!(al_truthy(xaFevTyCompatP(ty, req)))))) {
    return null;
  } else if ((kstk === null)) {
    return ty;
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const k = head(fr);
    if ((k === 0n)) {
      return xaFevTchkEv(nth(1n, fr), nth(3n, fr), fnMap, nth(4n, fr), cons([1n, nth(2n, fr), nth(3n, fr), nth(4n, fr)], rem));
    } else if ((k === 1n)) {
      return xaFevTchkEv(nth(1n, fr), nth(2n, fr), fnMap, nth(3n, fr), cons([11n, ty, nth(3n, fr)], rem));
    } else if ((k === 2n)) {
      const isSt = nth(6n, fr);
      const td = nth(2n, fr);
      const nenv = mapPut(nth(5n, fr), nth(1n, fr), ty);
      if ((td === null)) {
        return xaFevTchkSeq(nth(3n, fr), nenv, fnMap, nth(7n, fr), rem);
      } else {
        return xaFevTchkEv(nth(1n, head(td)), (al_truthy(isSt) ? nenv : nth(4n, fr)), fnMap, null, cons([2n, head(head(td)), tail(td), nth(3n, fr), nth(4n, fr), nenv, isSt, nth(7n, fr)], rem));
      }
    } else if ((k === 3n)) {
      return xaFevTchkCond(nth(1n, fr), xaFevTyJoin(nth(2n, fr), ty), nth(3n, fr), nth(4n, fr), fnMap, nth(5n, fr), rem);
    } else if ((k === 4n)) {
      return xaFevTchkCase(nth(1n, fr), "bot", null, nth(2n, fr), fnMap, nth(3n, fr), rem);
    } else if ((k === 5n)) {
      const nd = cons(ty, nth(1n, fr));
      const td = nth(2n, fr);
      if ((td === null)) {
        return xaFevTchkCo(reverse(nd), fnMap, null, rem);
      } else {
        return xaFevTchkEv(head(td), nth(3n, fr), fnMap, null, cons([5n, nd, tail(td), nth(3n, fr)], rem));
      }
    } else if ((k === 6n)) {
      return xaFevTchkCall(nth(1n, fr), ty, fnMap, nth(2n, fr), rem);
    } else if ((k === 7n)) {
      return xaFevTchkCo((al_truthy(nth(1n, fr)) ? xaFevTyJoinAll(ty, "bot") : (al_equal(head(reverse(ty)), "bool") ? "bool" : "any")), fnMap, nth(2n, fr), rem);
    } else if ((k === 8n)) {
      return xaFevTchkSeq(nth(1n, fr), nth(2n, fr), fnMap, nth(3n, fr), rem);
    } else if ((k === 9n)) {
      if ((nth(1n, fr) === null)) {
        return xaFevTchkCond(nth(2n, fr), xaFevTyJoin(nth(3n, fr), ty), nth(4n, fr), nth(5n, fr), fnMap, nth(6n, fr), rem);
      } else {
        return xaFevTchkSeq(nth(1n, fr), nth(5n, fr), fnMap, nth(6n, fr), cons([3n, nth(2n, fr), nth(3n, fr), nth(4n, fr), nth(5n, fr), nth(6n, fr)], rem));
      }
    } else if ((k === 10n)) {
      return xaFevTchkCase(nth(1n, fr), xaFevTyJoin(nth(2n, fr), ty), nth(3n, fr), nth(4n, fr), fnMap, nth(5n, fr), rem);
    } else if ((k === 11n)) {
      return xaFevTchkCo(xaFevTyJoin(nth(1n, fr), ty), fnMap, nth(2n, fr), rem);
    } else if ((k === 12n)) {
      return xaFevTchkCo(cons(sym("fn"), cons(nth(1n, fr), ty)), fnMap, nth(2n, fr), rem);
    } else {
      return xaFevTchkCo(nth(1n, fr), fnMap, nth(2n, fr), rem);
    }
  }
}

/** Bind unannotated `lambda` parameters to `"lam-p"` in `tenv` so typed user helper calls on them fall back cleanly. */
// local
function xaFevTchkLamPenv(pnames: unknown, env: unknown): unknown {
  if ((pnames === null)) {
    return env;
  } else {
    return xaFevTchkLamPenv(tail(pnames), mapPut(env, head(pnames), "lam-p"));
  }
}

/** Push every element of list `xs` onto stack `stk` (elements only, never list tails). */
// local
function xaFevPushElems(xs: unknown, stk: unknown): unknown {
  if (pairp(xs)) {
    return xaFevPushElems(tail(xs), cons(head(xs), stk));
  } else {
    return stk;
  }
}

/** True when any non-quoted subexpression in element stack `stk` is a `(lambda ...)` form. */
// local
function xaFevExprHasLamP(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if ((!pairp(e))) {
      return xaFevExprHasLamP(rem);
    } else if (al_eq(head(e), sym("quote"))) {
      return xaFevExprHasLamP(rem);
    } else if (al_eq(head(e), sym("lambda"))) {
      return true;
    } else {
      return xaFevExprHasLamP(xaFevPushElems(e, rem));
    }
  }
}

/** True when any indexed helper or macro body contains a `(lambda ...)` form. */
// local
function xaFevEnvHasLamP(fks: unknown, fnMap: unknown, mks: unknown, macMap: unknown): unknown {
  if (pairp(fks)) {
    if (al_truthy(xaFevExprHasLamP([nth(3n, (fnMap.get(head(fks)) ?? null))]))) {
      return true;
    } else {
      return xaFevEnvHasLamP(tail(fks), fnMap, mks, macMap);
    }
  } else if (pairp(mks)) {
    if (al_truthy(xaFevExprHasLamP([nth(3n, (macMap.get(head(mks)) ?? null))]))) {
      return true;
    } else {
      return xaFevEnvHasLamP(null, fnMap, tail(mks), macMap);
    }
  } else {
    return null;
  }
}

/** Build initial parameter type map for `xa-fev-tchk-ev`. */
// local
function xaFevTchkPenv(pnames: unknown, ptys: unknown, env: unknown): unknown {
  if ((pnames === null)) {
    return env;
  } else {
    return xaFevTchkPenv(tail(pnames), ((ptys === null) ? null : tail(ptys)), mapPut(env, head(pnames), (((ptys === null) || (head(ptys) === null)) ? "any" : head(ptys))));
  }
}

/** Type-check every indexed helper body in `fn-map`. */
// local
function xaFevTchkHelpers(ks: unknown, fnMap: unknown): unknown {
  if ((ks === null)) {
    return true;
  } else {
    const hf = (fnMap.get(head(ks)) ?? null);
    const tenv = xaFevTchkPenv(nth(0n, hf), nth(1n, hf), new Map());
    if ((xaFevTchkEv(nth(3n, hf), tenv, fnMap, nth(2n, hf), null) === null)) {
      return null;
    } else {
      return xaFevTchkHelpers(tail(ks), fnMap);
    }
  }
}

/** Type-check every indexed macro body in `mac-map` against `fn-map`. */
// local
function xaFevTchkMacros(ks: unknown, macMap: unknown, fnMap: unknown): unknown {
  if ((ks === null)) {
    return true;
  } else {
    const mf = (macMap.get(head(ks)) ?? null);
    const t0 = mapPut(new Map(), sym("__xam_mid"), "i64");
    const t1 = ((nth(1n, mf) === null) ? t0 : mapPut(t0, nth(1n, mf), "list"));
    const tenv = xaFevTchkPenv(nth(0n, mf), null, t1);
    if ((xaFevTchkEv(nth(3n, mf), tenv, fnMap, null, null) === null)) {
      return null;
    } else {
      return xaFevTchkMacros(tail(ks), macMap, fnMap);
    }
  }
}

/** One untyped-helper inference pass: slot 4 := body type under `src` (`unk` on error; uninferred callees read `bot`). */
// local
function xaFevInferPass(ks: unknown, src: unknown, fm: unknown, chg: unknown): unknown {
  if ((ks === null)) {
    return cons(fm, chg);
  } else {
    const hf = (src.get(head(ks)) ?? null);
    const ty = (
      (nth(2n, hf) === null)
        ? xaFevTchkEv(nth(3n, hf), xaFevTchkPenv(nth(0n, hf), nth(1n, hf), new Map()), src, null, null)
        : true
    );
    const it = ((ty === null) ? "unk" : ty);
    if (al_eq(ty, true)) {
      return xaFevInferPass(tail(ks), src, fm, chg);
    } else {
      return xaFevInferPass(tail(ks), src, mapPut(fm, head(ks), [nth(0n, hf), nth(1n, hf), null, nth(3n, hf), it]), (al_truthy(chg) ? chg : al_bool((!(al_equal(it, nth(4n, hf)))))));
    }
  }
}

/** Infer untyped helper result types (the sandbox compiler infers them) to a fixpoint within `n` passes, else `nil`. */
// local
function xaFevInferRtys(fm: unknown, n: unknown): unknown {
  const r = xaFevInferPass(mapKeys(fm), fm, fm, null);
  if ((!al_truthy(tail(r)))) {
    return head(r);
  } else if ((n > 0n)) {
    return xaFevInferRtys(head(r), al_wrap((n - 1n)));
  } else {
    return null;
  }
}

/**
 * Build `(fn-map . mac-map)` for direct host macro evaluation when no builtins are shadowed, all ready macros and
 * helpers lie inside the pure Stage-0 subset, and static checks pass; returns `nil` to fall back to sandbox JIT.
 */
export function xaFevBuildEnv(ready: unknown, helpers: unknown, forms: unknown): unknown {
  if ((!(xaPrepShadowNames(forms, null) === null))) {
    return null;
  } else {
    const hset = xaFevCollectHnames(helpers, new Map());
    if ((hset === null)) {
      return null;
    } else {
      const hres = xaFevIndexHelpers(helpers, hset, new Map(), null);
      if ((hres === null)) {
        return null;
      } else {
        const typedP = tail(hres);
        const fnMap = (al_truthy(typedP) ? xaFevInferRtys(head(hres), 6n) : head(hres));
        const macMap = xaFevIndexMacros(ready, hset, new Map());
        if (((fnMap === null) || (macMap === null))) {
          return null;
        } else if (((al_truthy(typedP) ||
            al_truthy(xaFevEnvHasLamP(mapKeys(fnMap), fnMap, mapKeys(macMap), macMap))) &&
          ((xaFevTchkHelpers(mapKeys(fnMap), fnMap) === null) ||
            (xaFevTchkMacros(mapKeys(macMap), macMap, fnMap) === null)))) {
          return null;
        } else {
          return cons(fnMap, macMap);
        }
      }
    }
  }
}

/** Iterative fuel-charged runtime value guard supporting scalar, `list`, and nested `(list-of T)` specs; returns remaining fuel or -1. */
// local
function xaFevValTyStk(stk: unknown, fuel: unknown): unknown {
  if ((fuel <= 0n)) {
    return -1n;
  } else if ((stk === null)) {
    return fuel;
  } else {
    const it = head(stk);
    const rem = tail(stk);
    const v = head(it);
    const ty = tail(it);
    if (((ty === null) || al_equal(ty, "any"))) {
      return xaFevValTyStk(rem, fuel);
    } else if (al_equal(ty, "bool")) {
      if (((v === null) || al_eq(v, true))) {
        return xaFevValTyStk(rem, fuel);
      } else {
        return -1n;
      }
    } else if (al_equal(ty, "i64")) {
      if ((numberp(v) && (!f64p(v)) && al_truthy(xaFixnumFits(v)))) {
        return xaFevValTyStk(rem, fuel);
      } else {
        return -1n;
      }
    } else if (al_equal(ty, "str")) {
      if (stringp(v)) {
        return xaFevValTyStk(rem, fuel);
      } else {
        return -1n;
      }
    } else if (al_equal(ty, "sym")) {
      if (symbolp(v)) {
        return xaFevValTyStk(rem, fuel);
      } else {
        return -1n;
      }
    } else if (al_equal(ty, "list")) {
      const pl = xaFevPlenLim(v, 0n, fuel);
      if ((pl >= 0n)) {
        return xaFevValTyStk(rem, al_wrap((fuel - al_wrap((pl + 1n)))));
      } else {
        return -1n;
      }
    } else if ((pairp(ty) && al_eq(head(ty), sym("list-of")))) {
      if ((v === null)) {
        return xaFevValTyStk(rem, al_wrap((fuel - 1n)));
      } else if (pairp(v)) {
        return xaFevValTyStk(cons(cons(head(v), tail(ty)), cons(cons(tail(v), ty), rem)), al_wrap((fuel - 1n)));
      } else {
        return -1n;
      }
    } else {
      return -1n;
    }
  }
}

/** Check whether runtime value `v` satisfies scalar/list/`(list T)` guard `ty`, charging fuel; returns remaining fuel or -1. */
// local
function xaFevValTyFuel(v: unknown, ty: unknown, fuel: unknown): unknown {
  if (((ty === null) || al_equal(ty, "any"))) {
    return fuel;
  } else if (pairp(ty)) {
    return xaFevValTyStk([cons(v, ty)], fuel);
  } else if (al_equal(ty, "bool")) {
    if (((v === null) || al_eq(v, true))) {
      return fuel;
    } else {
      return -1n;
    }
  } else if (al_equal(ty, "i64")) {
    if ((numberp(v) && (!f64p(v)) && al_truthy(xaFixnumFits(v)))) {
      return fuel;
    } else {
      return -1n;
    }
  } else if (al_equal(ty, "str")) {
    if (stringp(v)) {
      return fuel;
    } else {
      return -1n;
    }
  } else if (al_equal(ty, "sym")) {
    if (symbolp(v)) {
      return fuel;
    } else {
      return -1n;
    }
  } else if (al_equal(ty, "list")) {
    const pl = xaFevPlenLim(v, 0n, fuel);
    if ((pl >= 0n)) {
      return al_wrap((fuel - al_wrap((pl + 1n))));
    } else {
      return -1n;
    }
  } else {
    return -1n;
  }
}

/** Fast pointer-`eq` lookup of interned symbol `sy` in alist `env`, returning the `(sy . val)` cell or `nil`. */
// local
function xaFevEnvFind(sy: unknown, env: unknown): unknown {
  if ((env === null)) {
    return null;
  } else if (al_eq(head(head(env)), sy)) {
    return head(env);
  } else {
    return xaFevEnvFind(sy, tail(env));
  }
}

/** Bind helper arguments `vals` to `pnames` checking scalar/list guards and charging fuel; returns `(cons env rem-fuel)` or `nil`. */
// local
function xaFevBindHargs(pnames: unknown, ptys: unknown, vals: unknown, env: unknown, fuel: unknown): unknown {
  if (((pnames === null) && (vals === null))) {
    return cons(env, fuel);
  } else if (((pnames === null) || (vals === null))) {
    return null;
  } else {
    const f1 = xaFevValTyFuel(head(vals), head(ptys), fuel);
    if ((f1 <= 0n)) {
      return null;
    } else {
      return xaFevBindHargs(tail(pnames), tail(ptys), tail(vals), cons(cons(head(pnames), head(vals)), env), f1);
    }
  }
}

/** Bind macro call arguments `args` against `(fixed-names rest-name)` plus `__xam_mid`, returning alist env or `'bad` on arity error. */
// local
function xaFevBindMargs(fixed: unknown, restName: unknown, args: unknown, env: unknown): unknown {
  if ((fixed === null)) {
    if ((!(restName === null))) {
      return cons(cons(restName, args), env);
    } else if ((args === null)) {
      return env;
    } else {
      return sym("bad");
    }
  } else if ((pairp(args) === null)) {
    return sym("bad");
  } else {
    return xaFevBindMargs(tail(fixed), restName, tail(args), cons(cons(head(fixed), head(args)), env));
  }
}

/** Fuel-charged `case` key match: returns `(list t matched-bool rem-fuel)` or `nil` on fuel exhaustion (NEVER silently returns miss!). */
// local
function xaFevCaseMatch(k: unknown, v: unknown, fuel: unknown): unknown {
  if ((fuel <= 0n)) {
    return null;
  } else if ((k === null)) {
    return [true, null, al_wrap((fuel - 1n))];
  } else if ((symbolp(k) && (al_eq(k, true) || al_equal(stringDowncase(al_str(k)), "else")))) {
    return [true, true, al_wrap((fuel - 1n))];
  } else if (pairp(k)) {
    const m = xaFevSafeMember(v, k, fuel);
    if ((m === null)) {
      return null;
    } else {
      return [true, al_bool((!(nth(1n, m) === null))), nth(2n, m)];
    }
  } else {
    return xaFevSafeEqual([cons(k, v)], fuel);
  }
}

/** Dispatch a `case` scrutinee value `v` against `clauses` in the CESK evaluator, bailing to sandbox on fuel exhaustion. */
// local
function xaFevCaseStep(v: unknown, cls: unknown, env: unknown, fnMap: unknown, fuel: unknown, mem: unknown, depth: unknown, kstk: unknown): unknown {
  if ((cls === null)) {
    return xaFevCo(null, fnMap, fuel, mem, depth, kstk);
  } else {
    const cl = head(cls);
    const mr = xaFevCaseMatch(head(cl), v, fuel);
    if ((mr === null)) {
      return null;
    } else if (al_truthy(nth(1n, mr))) {
      return xaFevEvalSeq(tail(cl), env, fnMap, nth(2n, mr), mem, depth, kstk);
    } else {
      return xaFevCaseStep(v, tail(cls), env, fnMap, nth(2n, mr), mem, depth, kstk);
    }
  }
}

/** Evaluate a non-empty sequence of body expressions in tail position (only the last expression is in tail position). */
// local
function xaFevEvalSeq(xs: unknown, env: unknown, fnMap: unknown, fuel: unknown, mem: unknown, depth: unknown, kstk: unknown): unknown {
  if ((xs === null)) {
    return xaFevCo(null, fnMap, fuel, mem, depth, kstk);
  } else if ((tail(xs) === null)) {
    return xaFevEval(head(xs), env, fnMap, fuel, mem, depth, kstk);
  } else {
    return xaFevEval(head(xs), env, fnMap, fuel, mem, depth, cons([4n, tail(xs), env], kstk));
  }
}

/** Tail-recursive fuel- and memory-bounded CESK expression evaluator for pure Stage-0 macro bodies and helpers. */
// local
function xaFevEval(e: unknown, env: unknown, fnMap: unknown, fuel: unknown, mem: unknown, depth: unknown, kstk: unknown): unknown {
  if (((fuel <= 0n) || (mem <= 0n))) {
    return null;
  } else {
    const f1 = al_wrap((fuel - 1n));
    if (((e === null) || al_eq(e, true) || numberp(e) || f64p(e) || stringp(e))) {
      return xaFevCo(e, fnMap, f1, mem, depth, kstk);
    } else if (symbolp(e)) {
      const hit = xaFevEnvFind(e, env);
      if ((!(hit === null))) {
        return xaFevCo(tail(hit), fnMap, f1, mem, depth, kstk);
      } else {
        return null;
      }
    } else if ((!pairp(e))) {
      return null;
    } else {
      const hd = head(e);
      const args = tail(e);
      if (al_eq(hd, sym("quote"))) {
        return xaFevCo(head(args), fnMap, f1, mem, depth, kstk);
      } else if (al_eq(hd, sym("lambda"))) {
        const m1 = al_wrap((mem - 64n));
        if ((m1 <= 0n)) {
          return null;
        } else {
          return xaFevCo([sym("__fev_clo"), head(args), nth(1n, args), env], fnMap, f1, m1, depth, kstk);
        }
      } else if (al_eq(hd, sym("if"))) {
        return xaFevEval(head(args), env, fnMap, f1, mem, depth, cons([0n, nth(1n, args), (pairp(tail(tail(args))) ? nth(2n, args) : null), env], kstk));
      } else if (al_eq(hd, sym("cond"))) {
        if ((args === null)) {
          return xaFevCo(null, fnMap, f1, mem, depth, kstk);
        } else {
          const ct = head(head(args));
          const cb = tail(head(args));
          if ((al_eq(ct, sym("else")) && (xaFevEnvFind(sym("else"), env) === null))) {
            return xaFevEvalSeq(cb, env, fnMap, f1, mem, depth, kstk);
          } else {
            return xaFevEval(ct, env, fnMap, f1, mem, depth, cons([1n, cb, tail(args), env], kstk));
          }
        }
      } else if (al_eq(hd, sym("and"))) {
        if ((args === null)) {
          return xaFevCo(true, fnMap, f1, mem, depth, kstk);
        } else if ((tail(args) === null)) {
          return xaFevEval(head(args), env, fnMap, f1, mem, depth, kstk);
        } else {
          return xaFevEval(head(args), env, fnMap, f1, mem, depth, cons([2n, tail(args), env], kstk));
        }
      } else if (al_eq(hd, sym("or"))) {
        if ((args === null)) {
          return xaFevCo(null, fnMap, f1, mem, depth, kstk);
        } else if ((tail(args) === null)) {
          return xaFevEval(head(args), env, fnMap, f1, mem, depth, kstk);
        } else {
          return xaFevEval(head(args), env, fnMap, f1, mem, depth, cons([3n, tail(args), env], kstk));
        }
      } else if (al_eq(hd, sym("progn"))) {
        return xaFevEvalSeq(args, env, fnMap, f1, mem, depth, kstk);
      } else if ((al_eq(hd, sym("let")) || al_eq(hd, sym("let*")))) {
        const bs = head(args);
        const body = tail(args);
        if ((bs === null)) {
          return xaFevEvalSeq(body, env, fnMap, f1, mem, depth, kstk);
        } else {
          return xaFevEval(nth(1n, head(bs)), env, fnMap, f1, al_wrap((mem - 64n)), depth, cons([5n, head(head(bs)), null, tail(bs), body, env, env, al_eq(hd, sym("let*"))], kstk));
        }
      } else if (al_eq(hd, sym("case"))) {
        return xaFevEval(head(args), env, fnMap, f1, mem, depth, cons([6n, tail(args), env], kstk));
      } else if ((args === null)) {
        return xaFevApplyCall(hd, null, env, fnMap, f1, mem, depth, kstk);
      } else {
        return xaFevEval(head(args), env, fnMap, f1, mem, depth, cons([7n, hd, null, tail(args), env], kstk));
      }
    }
  }
}

/** Bind parallel `let` results `(name . val)` onto alist `env`. */
// local
function xaFevBindPairs(ps: unknown, env: unknown): unknown {
  if ((ps === null)) {
    return env;
  } else {
    return xaFevBindPairs(tail(ps), cons(head(ps), env));
  }
}

/** Bind unannotated lambda parameter list `pnames` to `vals` on captured alist `env`, returning `'bad` on arity mismatch. */
// local
function xaFevBindCargs(pnames: unknown, vals: unknown, env: unknown): unknown {
  if (((pnames === null) && (vals === null))) {
    return env;
  } else if (((pnames === null) || (vals === null))) {
    return sym("bad");
  } else {
    return xaFevBindCargs(tail(pnames), tail(vals), cons(cons(head(pnames), head(vals)), env));
  }
}

/** Apply evaluated call `(hd . vals)` to a lexical closure, helper in `fn-map`, or pure builtin with tail-call frame reuse. */
// local
function xaFevApplyCall(hd: unknown, vals: unknown, env: unknown, fnMap: unknown, fuel: unknown, mem: unknown, depth: unknown, kstk: unknown): unknown {
  const ehit = xaFevEnvFind(hd, env);
  if ((!(ehit === null))) {
    const clo = tail(ehit);
    if ((!al_truthy(xaFevCloP(clo)))) {
      return null;
    } else {
      const nenv = xaFevBindCargs(al_vec_ref(clo, 1n), vals, al_vec_ref(clo, 3n));
      if (al_eq(nenv, sym("bad"))) {
        return null;
      } else if (((kstk === null) || (head(head(kstk)) === 8n))) {
        return xaFevEval(al_vec_ref(clo, 2n), nenv, fnMap, fuel, mem, depth, kstk);
      } else if (((depth >= 256n) || (mem <= 64n))) {
        return null;
      } else {
        return xaFevEval(al_vec_ref(clo, 2n), nenv, fnMap, fuel, al_wrap((mem - 64n)), al_wrap((depth + 1n)), cons([8n, null, depth], kstk));
      }
    }
  } else if (fnMap.has(hd)) {
    const hf = (fnMap.get(hd) ?? null);
    const br = xaFevBindHargs(nth(0n, hf), nth(1n, hf), vals, null, fuel);
    if ((br === null)) {
      return null;
    } else {
      const nenv = head(br);
      const f1 = tail(br);
      const rty = nth(2n, hf);
      const tailOk = (
        al_bool((rty === null)) ||
        (pairp(kstk) && (al_bool((head(head(kstk)) === 8n)) && al_equal(nth(1n, head(kstk)), rty)))
      );
      if ((al_truthy(tailOk) && ((kstk === null) || (head(head(kstk)) === 8n)))) {
        return xaFevEval(nth(3n, hf), nenv, fnMap, f1, mem, depth, kstk);
      } else if (((depth >= 256n) || (mem <= 64n))) {
        return null;
      } else {
        return xaFevEval(nth(3n, hf), nenv, fnMap, f1, al_wrap((mem - 64n)), al_wrap((depth + 1n)), cons([8n, rty, depth], kstk));
      }
    }
  } else {
    const r = xaFevApplyBiSym(hd, vals, fuel, mem);
    if ((r === null)) {
      return null;
    } else {
      return xaFevCo(nth(1n, r), fnMap, nth(2n, r), nth(3n, r), depth, kstk);
    }
  }
}

/** Continuation dispatcher for `xa-fev-eval`; returns `(list t val rem-fuel rem-mem)` on success or `nil` on fallback. */
// local
function xaFevCo(val: unknown, fnMap: unknown, fuel: unknown, mem: unknown, depth: unknown, kstk: unknown): unknown {
  if ((kstk === null)) {
    return [true, val, fuel, mem];
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const k = head(fr);
    if ((k === 0n)) {
      return xaFevEval(((val === null) ? nth(2n, fr) : nth(1n, fr)), nth(3n, fr), fnMap, fuel, mem, depth, rem);
    } else if ((k === 1n)) {
      if ((!(val === null))) {
        const cb = nth(1n, fr);
        if ((cb === null)) {
          return xaFevCo(val, fnMap, fuel, mem, depth, rem);
        } else {
          return xaFevEvalSeq(cb, nth(3n, fr), fnMap, fuel, mem, depth, rem);
        }
      } else {
        const rc = nth(2n, fr);
        if ((rc === null)) {
          return xaFevCo(null, fnMap, fuel, mem, depth, rem);
        } else {
          const ct = head(head(rc));
          const cb = tail(head(rc));
          if ((al_eq(ct, sym("else")) && (xaFevEnvFind(sym("else"), nth(3n, fr)) === null))) {
            return xaFevEvalSeq(cb, nth(3n, fr), fnMap, fuel, mem, depth, rem);
          } else {
            return xaFevEval(ct, nth(3n, fr), fnMap, fuel, mem, depth, cons([1n, cb, tail(rc), nth(3n, fr)], rem));
          }
        }
      }
    } else if ((k === 2n)) {
      if ((val === null)) {
        return xaFevCo(null, fnMap, fuel, mem, depth, rem);
      } else {
        const rs = nth(1n, fr);
        if ((tail(rs) === null)) {
          return xaFevEval(head(rs), nth(2n, fr), fnMap, fuel, mem, depth, rem);
        } else {
          return xaFevEval(head(rs), nth(2n, fr), fnMap, fuel, mem, depth, cons([2n, tail(rs), nth(2n, fr)], rem));
        }
      }
    } else if ((k === 3n)) {
      if ((!(val === null))) {
        return xaFevCo(val, fnMap, fuel, mem, depth, rem);
      } else {
        const rs = nth(1n, fr);
        if ((tail(rs) === null)) {
          return xaFevEval(head(rs), nth(2n, fr), fnMap, fuel, mem, depth, rem);
        } else {
          return xaFevEval(head(rs), nth(2n, fr), fnMap, fuel, mem, depth, cons([3n, tail(rs), nth(2n, fr)], rem));
        }
      }
    } else if ((k === 4n)) {
      return xaFevEvalSeq(nth(1n, fr), nth(2n, fr), fnMap, fuel, mem, depth, rem);
    } else if ((k === 5n)) {
      const isSt = nth(7n, fr);
      const td = nth(3n, fr);
      const nenv = (al_truthy(isSt) ? cons(cons(nth(1n, fr), val), nth(6n, fr)) : nth(6n, fr));
      const nd = (al_truthy(isSt) ? null : cons(cons(nth(1n, fr), val), nth(2n, fr)));
      if ((td === null)) {
        return xaFevEvalSeq(nth(4n, fr), (al_truthy(isSt) ? nenv : xaFevBindPairs(reverse(nd), nth(5n, fr))), fnMap, fuel, mem, depth, rem);
      } else {
        const b = head(td);
        return xaFevEval(nth(1n, b), (al_truthy(isSt) ? nenv : nth(5n, fr)), fnMap, fuel, mem, depth, cons([5n, head(b), nd, tail(td), nth(4n, fr), nth(5n, fr), nenv, isSt], rem));
      }
    } else if ((k === 6n)) {
      return xaFevCaseStep(val, nth(1n, fr), nth(2n, fr), fnMap, fuel, mem, depth, rem);
    } else if ((k === 7n)) {
      const nd = cons(val, nth(2n, fr));
      const td = nth(3n, fr);
      if ((td === null)) {
        return xaFevApplyCall(nth(1n, fr), reverse(nd), nth(4n, fr), fnMap, fuel, mem, depth, rem);
      } else {
        return xaFevEval(head(td), nth(4n, fr), fnMap, fuel, mem, depth, cons([7n, nth(1n, fr), nd, tail(td), nth(4n, fr)], rem));
      }
    } else {
      const f1 = xaFevValTyFuel(val, nth(1n, fr), fuel);
      if ((f1 <= 0n)) {
        return null;
      } else {
        return xaFevCo(val, fnMap, f1, mem, nth(2n, fr), rem);
      }
    }
  }
}

/**
 * Invoke macro `mname` directly on raw unevaluated `args` at gensym id `mid` under step budget `fuel` and allocation
 * byte cap `mem`; returns `(list t expanded-form rem-fuel rem-mem)` on success or `nil` to fall back to sandbox JIT.
 */
export function xaFevCallMacro(mname: unknown, args: unknown, mid: unknown, fenv: unknown, fuel: unknown, mem: unknown): unknown {
  const fnMap = head(fenv);
  const macMap = tail(fenv);
  const mspec = (macMap.get(mname) ?? null);
  if ((mspec === null)) {
    return null;
  } else {
    const menv = xaFevBindMargs(nth(0n, mspec), nth(1n, mspec), args, [cons(sym("__xam_mid"), mid)]);
    if (al_eq(menv, sym("bad"))) {
      return null;
    } else {
      const r = xaFevEval(nth(3n, mspec), menv, fnMap, fuel, mem, 0n, null);
      if (((r === null) || al_truthy(xaFevHasCloP([nth(1n, r)])))) {
        return null;
      } else {
        return r;
      }
    }
  }
}

