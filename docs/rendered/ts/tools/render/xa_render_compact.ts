// [Alien pure view (ts) | 108 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
function mapPut(m: any, k: any, v: any): any { const out = new Map(m); out.set(k, v); return out; }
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

/** Return true when symbol `x` equals any of the listed quoted symbols (evaluating `x` once). */
// macro
export function xarCsMSymIn(x: unknown, ...syms: readonly unknown[]): unknown {
  const go = ((self, v, xs, acc) => {
    if ((xs === null)) {
      return reverse(acc);
    } else {
      return self(self, v, tail(xs), cons([sym("eq"), v, [sym("quote"), head(xs)]], acc));
    }
  });
  return [sym("let"), [[sym("x#"), x]], [sym("or"), ...(go(go, sym("x#"), syms, null))]];
}

/**
 * Only aliases whose behaviour is identical for EVERY input (including ill-typed ones and
 * error messages) may be canonicalized: verified against the compiler.  The polymorphic
 * 1-token forms len/at/put/str/sym/int are NOT equivalent to the typed builtins
 * (string-length, vec-ref, vec-set, number-to-string, string-to-number, ...): the typed
 * ones raise on wrong types or differ on valid input (f64->str 5 = "5.0"), the polymorphic
 * ones silently accept, so rewriting one into the other would change behaviour.
 */
export function xarCompactRenameBuiltin(hn: unknown): unknown {
  return xarPjtrMStrCase(
    hn,
    "string-append"(sym("cat")),
    "substring"(sym("sub")),
    "map-get"(sym("get")),
    "map-get-or"(sym("get-or")),
    "map-has"(sym("has")),
    "map-del"(sym("del")),
    else_(null)
  );
}

/** Record a non-wildcard bound symbol in the compact rewriter's lexical shadow set. */
export function xarCompactBindSym(sym_2: unknown, bound: unknown): unknown {
  if (symbolp(sym_2)) {
    const nm = al_str(sym_2);
    if (al_equal(nm, "_")) {
      return bound;
    } else {
      return mapPut(bound, nm, true);
    }
  } else {
    return bound;
  }
}

/**
 * Extract the variable symbol from a possibly typed `let` binder and add it to the lexical shadow
 * set.
 */
export function xarCompactBindLhs(lhs: unknown, bound: unknown): unknown {
  const [sym_2, _ht, _ty] = xarSplitLetLhs(lhs);
  return xarCompactBindSym(sym_2, bound);
}

/**
 * Add all parameter symbols (including rest parameters) of a `def`/`lambda` to the compact rewriter's
 * shadow set.
 */
export function xarCompactBindParams(ps: unknown, bound: unknown): unknown {
  if ((ps === null)) {
    return bound;
  } else if (pairp(ps)) {
    const [sym_2, _ht, _ty] = xarSplitTypedItem(head(ps));
    return xarCompactBindParams(tail(ps), xarCompactBindSym(sym_2, bound));
  } else if (symbolp(ps)) {
    return xarCompactBindSym(ps, bound);
  } else {
    return bound;
  }
}

/**
 * Recursively compact refinement predicates inside typed parameter declarations while leaving plain
 * parameters untouched.
 */
export function xarCompactParamsListCtx(ps: unknown, bound: unknown, stbl: unknown, modCtx: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else if (pairp(ps)) {
    const [sym_2, hasTy, ty, hasPred, pred] = xarSplitTypedParam(head(ps));
    if (al_truthy(hasPred)) {
      return xarCompactParamsListCtx(tail(ps), bound, stbl, modCtx, cons([sym_2, ty, xarCompactExprCtx(pred, bound, stbl, modCtx)], acc));
    } else {
      return xarCompactParamsListCtx(tail(ps), bound, stbl, modCtx, cons(head(ps), acc));
    }
  } else {
    return xarRevAppend(acc, ps);
  }
}

/**
 * Add all destructured binder variables of an `mv-let`/`bind` form to the compact rewriter's shadow
 * set.
 */
export function xarCompactBindVarList(vars: unknown, bound: unknown): unknown {
  if ((vars === null)) {
    return bound;
  } else if (pairp(vars)) {
    return xarCompactBindVarList(tail(vars), xarCompactBindLhs(head(vars), bound));
  } else if (symbolp(vars)) {
    return xarCompactBindSym(vars, bound);
  } else {
    return bound;
  }
}

/** Collect lexical binders introduced by a list of match sub-patterns for the compact rewriter. */
export function xarCompactPatBindList(pats: unknown, bound: unknown): unknown {
  if ((pats === null)) {
    return bound;
  } else if (pairp(pats)) {
    return xarCompactPatBindList(tail(pats), xarCompactPatBind(head(pats), bound));
  } else {
    return xarCompactPatBind(pats, bound);
  }
}

/** Record bindings introduced by `(record (:k) (:k pat) (:k :opt pat [dflt]) (:k :default e) &open rest)` field specs. */
// local
function xarCompactRecPatBind(fs: unknown, bound: unknown): unknown {
  if ((!pairp(fs))) {
    return bound;
  } else {
    const f = head(fs);
    return xarCompactRecPatBind(tail(fs), ((pairp(f) && symbolp(head(f)) && (!(head(f) === null))) ? (() => {
      const ks = al_str(head(f));
      const isKw = (al_bool((al_len(ks) > 1n)) && al_bool((al_at(ks, 0n) === 58n)));
      const tail_2 = tail(f);
      const t0Low = (
        (pairp(tail_2) && symbolp(head(tail_2)) && (!(head(tail_2) === null)))
          ? stringDowncase(al_str(head(tail_2)))
          : ""
      );
      if ((al_truthy(isKw) && ((tail_2 === null) || al_equal(t0Low, ":default")))) {
        const pun = stringDowncase(al_sub(ks, 1n, al_len(ks)));
        if ((al_equal(pun, "_") || al_equal(pun, "t") || al_equal(pun, "nil"))) {
          return bound;
        } else {
          return mapPut(bound, pun, true);
        }
      } else if ((al_equal(t0Low, ":opt") && pairp(tail(tail_2)))) {
        return xarCompactPatBind(head(tail(tail_2)), bound);
      } else if (pairp(tail_2)) {
        return xarCompactPatBind(head(tail_2), bound);
      } else {
        return bound;
      }
    })() : ((symbolp(f) && (!(f === null)) && (!(al_equal(stringDowncase(al_str(f)), "&open")))) ? xarCompactPatBind(f, bound) : bound)));
  }
}

/**
 * Record variable symbols bound by a `match` pattern (skipping literals, quotes, `_`, `nil`, `t`) so
 * body rewrites respect shadowing.
 */
export function xarCompactPatBind(pat: unknown, bound: unknown): unknown {
  if (((pat === null) || al_eq(pat, true) || numberp(pat) || f64p(pat) || stringp(pat))) {
    return bound;
  } else if (symbolp(pat)) {
    const nm = al_str(pat);
    if ((al_equal(nm, "_") || al_equal(nm, "nil") || al_equal(nm, "t"))) {
      return bound;
    } else {
      return mapPut(bound, nm, true);
    }
  } else if ((!pairp(pat))) {
    return bound;
  } else if ((symbolp(head(pat)) &&
    (al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("__xa_vec_lit"))))) {
    return bound;
  } else if ((symbolp(head(pat)) && al_eq(head(pat), sym("record")))) {
    return xarCompactRecPatBind(tail(pat), bound);
  } else if (symbolp(head(pat))) {
    return xarCompactPatBindList(tail(pat), bound);
  } else {
    return bound;
  }
}

/** Apply semantics-preserving compact canonicalization to every expression in a list. */
export function xarCompactExprListCtx(xs: unknown, bound: unknown, stbl: unknown, modCtx: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xarCompactExprListCtx(tail(xs), bound, stbl, modCtx, cons(xarCompactExprCtx(head(xs), bound, stbl, modCtx), acc));
  }
}

/**
 * Compact parallel `let`/`par-let` binding RHS expressions under the outer shadow set while
 * accumulating newly bound names.
 */
export function xarCompactLetBndsCtx(bnds: unknown, outerBound: unknown, curBound: unknown, stbl: unknown, modCtx: unknown, acc: unknown): unknown {
  if ((bnds === null)) {
    return [reverse(acc), curBound];
  } else {
    const b = head(bnds);
    if ((pairp(b) && pairp(tail(b)))) {
      const lhs = head(b);
      const rhs2 = xarCompactExprCtx(head(tail(b)), outerBound, stbl, modCtx);
      const nb = cons(lhs, cons(rhs2, tail(tail(b))));
      const nbound = xarCompactBindLhs(lhs, curBound);
      return xarCompactLetBndsCtx(tail(bnds), outerBound, nbound, stbl, modCtx, cons(nb, acc));
    } else {
      return xarCompactLetBndsCtx(tail(bnds), outerBound, xarCompactBindLhs(b, curBound), stbl, modCtx, cons(b, acc));
    }
  }
}

/** Compact sequential `let*` bindings, extending the lexical shadow set after each binding. */
export function xarCompactLetstarBndsCtx(bnds: unknown, bound: unknown, stbl: unknown, modCtx: unknown, acc: unknown): unknown {
  if ((bnds === null)) {
    return [reverse(acc), bound];
  } else {
    const b = head(bnds);
    if ((pairp(b) && pairp(tail(b)))) {
      const lhs = head(b);
      const rhs2 = xarCompactExprCtx(head(tail(b)), bound, stbl, modCtx);
      const nb = cons(lhs, cons(rhs2, tail(tail(b))));
      const nbound = xarCompactBindLhs(lhs, bound);
      return xarCompactLetstarBndsCtx(tail(bnds), nbound, stbl, modCtx, cons(nb, acc));
    } else {
      return xarCompactLetstarBndsCtx(tail(bnds), xarCompactBindLhs(b, bound), stbl, modCtx, cons(b, acc));
    }
  }
}

/** Compact every test and body expression across all `(cond ...)` clauses. */
export function xarCompactCondClausesCtx(clauses: unknown, bound: unknown, stbl: unknown, modCtx: unknown, acc: unknown): unknown {
  if ((clauses === null)) {
    return reverse(acc);
  } else {
    const cl = head(clauses);
    if ((pairp(cl) && al_truthy(xarProperListP(cl)))) {
      return xarCompactCondClausesCtx(tail(clauses), bound, stbl, modCtx, cons(xarCompactExprListCtx(cl, bound, stbl, modCtx, null), acc));
    } else {
      return xarCompactCondClausesCtx(tail(clauses), bound, stbl, modCtx, cons(cl, acc));
    }
  }
}

/** Compact `case` clause bodies while leaving the literal key patterns in clause heads untouched. */
export function xarCompactCaseClausesCtx(clauses: unknown, bound: unknown, stbl: unknown, modCtx: unknown, acc: unknown): unknown {
  if ((clauses === null)) {
    return reverse(acc);
  } else {
    const cl = head(clauses);
    if ((pairp(cl) && al_truthy(xarProperListP(cl)))) {
      const ncl = cons(head(cl), xarCompactExprListCtx(tail(cl), bound, stbl, modCtx, null));
      return xarCompactCaseClausesCtx(tail(clauses), bound, stbl, modCtx, cons(ncl, acc));
    } else {
      return xarCompactCaseClausesCtx(tail(clauses), bound, stbl, modCtx, cons(cl, acc));
    }
  }
}

/** Compact `match` clause `:when` guards and bodies under each clause's pattern-extended shadow set. */
export function xarCompactMatchClausesCtx(clauses: unknown, bound: unknown, stbl: unknown, modCtx: unknown, acc: unknown): unknown {
  if ((clauses === null)) {
    return reverse(acc);
  } else {
    const cl = head(clauses);
    if ((pairp(cl) && al_truthy(xarProperListP(cl)) && pairp(tail(cl)))) {
      const [pat, hasG, guard, body] = xarSplitMatchClause(cl);
      const cbound = xarCompactPatBind(pat, bound);
      const body2 = xarCompactExprListCtx(body, cbound, stbl, modCtx, null);
      const ncl = (
        al_truthy(hasG)
          ? cons(pat, cons(head(tail(cl)), cons(xarCompactExprCtx(guard, cbound, stbl, modCtx), body2)))
          : cons(pat, body2)
      );
      return xarCompactMatchClausesCtx(tail(clauses), bound, stbl, modCtx, cons(ncl, acc));
    } else {
      return xarCompactMatchClausesCtx(tail(clauses), bound, stbl, modCtx, cons(cl, acc));
    }
  }
}

/** Compact `recv-match` `:after` timeout clauses and pattern-guarded message clauses. */
export function xarCompactRecvClausesCtx(clauses: unknown, bound: unknown, stbl: unknown, modCtx: unknown, acc: unknown): unknown {
  if ((clauses === null)) {
    return reverse(acc);
  } else {
    const cl = head(clauses);
    if ((pairp(cl) && al_truthy(xarProperListP(cl)))) {
      if ((pairp(head(cl)) &&
        symbolp(head(head(cl))) &&
        al_equal(stringDowncase(al_str(head(head(cl)))), ":after"))) {
        const a0 = head(cl);
        const na0 = (
          pairp(tail(a0))
            ? cons(head(a0), cons(xarCompactExprCtx(head(tail(a0)), bound, stbl, modCtx), tail(tail(a0))))
            : a0
        );
        const ncl = cons(na0, xarCompactExprListCtx(tail(cl), bound, stbl, modCtx, null));
        return xarCompactRecvClausesCtx(tail(clauses), bound, stbl, modCtx, cons(ncl, acc));
      } else {
        const [pat, hasG, guard, body] = xarSplitMatchClause(cl);
        const cbound = xarCompactPatBind(pat, bound);
        const body2 = xarCompactExprListCtx(body, cbound, stbl, modCtx, null);
        const ncl = (
          al_truthy(hasG)
            ? cons(pat, cons(head(tail(cl)), cons(xarCompactExprCtx(guard, cbound, stbl, modCtx), body2)))
            : cons(pat, body2)
        );
        return xarCompactRecvClausesCtx(tail(clauses), bound, stbl, modCtx, cons(ncl, acc));
      }
    } else {
      return xarCompactRecvClausesCtx(tail(clauses), bound, stbl, modCtx, cons(cl, acc));
    }
  }
}

/**
 * Compact a function/lambda's optional return refinement predicate (with `result` bound and local
 * type parameters), capability/effect header, and body forms.
 */
export function xarCompactRetRestTpEv(rest: unknown, bound: unknown, stbl: unknown, tpset: unknown, evset: unknown, modCtx: unknown): unknown {
  const [hasRet, rawRet, hasCap, capSpec, reqs, ens, decs, body] = xarSplitDefunPartsEv(rest, evset);
  const afterRetList = (al_truthy(hasRet) ? (() => {
    const r2 = tail(tail(rest));
    if (al_truthy(hasCap)) {
      return tail(r2);
    } else {
      return r2;
    }
  })() : (al_truthy(hasCap) ? tail(rest) : rest));
  const compRest = (
    ((hasRet === null) && (hasCap === null) && (reqs === null) && (ens === null) && (decs === null))
      ? xarCompactExprListCtx(rest, bound, stbl, modCtx, null)
      : xarCompactExprListCtx(afterRetList, bound, stbl, modCtx, null)
  );
  const withCap = (al_truthy(hasCap) ? cons(capSpec, compRest) : compRest);
  if ((!al_truthy(hasRet))) {
    return withCap;
  } else {
    const [rbase, hasRp, rpred] = xarSplitRetRefinementTp(rawRet, stbl, tpset, modCtx);
    const nret = (
      al_truthy(hasRp)
        ? [rbase, xarCompactExprCtx(rpred, mapPut(bound, "result", true), stbl, modCtx)]
        : rawRet
    );
    return cons(sym("->"), cons(nret, withCap));
  }
}

/**
 * Compact a function/lambda's optional return refinement predicate (with `result` bound and local
 * type parameters), static capability header, and body forms.
 */
export function xarCompactRetRestTp(rest: unknown, bound: unknown, stbl: unknown, tpset: unknown, modCtx: unknown): unknown {
  return xarCompactRetRestTpEv(rest, bound, stbl, tpset, null, modCtx);
}

/**
 * Compact a function/lambda's optional return refinement predicate (with `result` bound), capability
 * header, and body forms.
 */
export function xarCompactRetRestCtx(rest: unknown, bound: unknown, stbl: unknown, modCtx: unknown): unknown {
  return xarCompactRetRestTp(rest, bound, stbl, null, modCtx);
}

/**
 * Quasiquote depth-aware walker for AST compact rewriting (Sol-5):
 * never rewrites heads or keywords inside quasiquoted data; only rewrites active unquoted code at depth 1.
 */
export function xarCompactQqCtx(expr: unknown, depth: unknown, bound: unknown, stbl: unknown, modCtx: unknown): unknown {
  if ((!pairp(expr))) {
    return expr;
  } else if ((symbolp(head(expr)) && al_truthy(xarProperListP(expr)) && (xarProperListLen(expr) === 2n))) {
    const hn = al_str(head(expr));
    if (al_equal(hn, "quasiquote")) {
      return [head(expr), xarCompactQqCtx(head(tail(expr)), al_wrap((depth + 1n)), bound, stbl, modCtx)];
    } else if ((al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing"))) {
      if ((depth === 1n)) {
        return [head(expr), xarCompactExprCtx(head(tail(expr)), bound, stbl, modCtx)];
      } else {
        return [head(expr), xarCompactQqCtx(head(tail(expr)), al_wrap((depth - 1n)), bound, stbl, modCtx)];
      }
    } else {
      return cons(
        xarCompactQqCtx(head(expr), depth, bound, stbl, modCtx),
        xarCompactQqCtx(tail(expr), depth, bound, stbl, modCtx)
      );
    }
  } else {
    return cons(
      xarCompactQqCtx(head(expr), depth, bound, stbl, modCtx),
      xarCompactQqCtx(tail(expr), depth, bound, stbl, modCtx)
    );
  }
}

/**
 * AST-level compact canonicalizer rewriting exact aliases (`mv-let`->`bind`, 0-arg `make-map`->`map`,
 * Strip any leading `mod/` prefix from a symbol name so qualified `lib/macros.aln` binders are recognized.
 */
// local
function xarCompactBaseName(s: string): string {
  const n = al_len(s);
  return xarCompactBaseNameLoop(s, al_wrap((n - 1n)), n);
}

/** Tail-recursive backward scan for `/` in `xar-compact-base-name`. */
// local
function xarCompactBaseNameLoop(s: string, i: bigint, n: bigint): string {
  if ((i < 0n)) {
    return s;
  } else if ((al_at(s, i) === 47n)) {
    return al_sub(s, al_wrap((i + 1n)), n);
  } else {
    return xarCompactBaseNameLoop(s, al_wrap((i - 1n)), n);
  }
}

/** Rewrite `let-some` / `let-result` (both standard and 2-ctor forms) with sequential `let*` scoping. */
// local
function xarCompactLetAdtCtx(hd: unknown, args: unknown, bound: unknown, stbl: unknown, modCtx: unknown): unknown {
  if ((pairp(args) &&
    pairp(head(args)) &&
    pairp(head(head(args))) &&
    al_truthy(xarProperListP(head(args))))) {
    const [bnds2, bound2] = xarCompactLetstarBndsCtx(head(args), bound, stbl, modCtx, null);
    return cons(hd, cons(bnds2, xarCompactExprListCtx(tail(args), bound2, stbl, modCtx, null)));
  } else if ((pairp(args) && pairp(tail(args)) && al_truthy(xarProperListP(head(tail(args)))))) {
    const [bnds2, bound2] = xarCompactLetstarBndsCtx(head(tail(args)), bound, stbl, modCtx, null);
    return cons(
      hd,
      cons(head(args), cons(bnds2, xarCompactExprListCtx(tail(tail(args)), bound2, stbl, modCtx, null)))
    );
  } else {
    return cons(hd, xarCompactExprListCtx(args, bound, stbl, modCtx, null));
  }
}

/** Compact single-binding `(x e)` or multi-binding `((x e) ((y T) e2) ...)` `if-some`/`when-some`/`if-let`/`when-let`. */
// local
function xarCompactSomeFormCtx(hd: unknown, bhn: unknown, args: unknown, bound: unknown, stbl: unknown, modCtx: unknown): unknown {
  const bnds = head(args);
  const rest = tail(args);
  const isIf = (al_equal(bhn, "if-some") || al_equal(bhn, "if-let"));
  const [nbnds, bound2] = (
  (symbolp(head(bnds)) && pairp(tail(bnds)))
    ? (() => {
      const rhs2 = xarCompactExprCtx(head(tail(bnds)), bound, stbl, modCtx);
      return [cons(head(bnds), cons(rhs2, tail(tail(bnds)))), xarCompactBindLhs(head(bnds), bound)];
    })()
    : xarCompactLetstarBndsCtx(bnds, bound, stbl, modCtx, null)
);
  if ((al_truthy(isIf) && pairp(rest) && pairp(tail(rest)))) {
    return cons(
      hd,
      cons(
        nbnds,
        cons(
          xarCompactExprCtx(head(rest), bound2, stbl, modCtx),
          cons(
            xarCompactExprCtx(head(tail(rest)), bound, stbl, modCtx),
            xarCompactExprListCtx(tail(tail(rest)), bound, stbl, modCtx, null)
          )
        )
      )
    );
  } else {
    return cons(hd, cons(nbnds, xarCompactExprListCtx(rest, bound2, stbl, modCtx, null)));
  }
}

/**
 * Canonicalize an expression AST by rewriting long-form builtins (`defun`->`def`, `mv-let`->`bind`,
 * `string-append`->`cat`, etc.) while respecting lexical shadowing.
 */
export function xarCompactExprCtx(expr: unknown, bound: unknown, stbl: unknown, modCtx: unknown): unknown {
  if (((!pairp(expr)) || (!al_truthy(xarProperListP(expr))))) {
    return expr;
  } else {
    const hd = head(expr);
    const args = tail(expr);
    if ((!symbolp(hd))) {
      return cons(
        xarCompactExprCtx(hd, bound, stbl, modCtx),
        xarCompactExprListCtx(args, bound, stbl, modCtx, null)
      );
    } else {
      const hn = al_str(hd);
      const bhn = xarCompactBaseName(hn);
      if (al_truthy(xarStrEq2(hn, "quote", "__xa_vec_lit"))) {
        return expr;
      } else if ((al_equal(hn, "quasiquote") && (xarProperListLen(args) === 1n))) {
        return [hd, xarCompactQqCtx(head(args), 1n, bound, stbl, modCtx)];
      } else if ((al_truthy(xarStrEq2(hn, "mv-let", "bind")) && pairp(args) && pairp(tail(args)))) {
        const vars = head(args);
        const prod2 = xarCompactExprCtx(head(tail(args)), bound, stbl, modCtx);
        const bound2 = xarCompactBindVarList(vars, bound);
        const body2 = xarCompactExprListCtx(tail(tail(args)), bound2, stbl, modCtx, null);
        return cons(sym("bind"), cons(vars, cons(prod2, body2)));
      } else if ((al_truthy(xarStrEq2(hn, "let", "par-let")) &&
        pairp(args) &&
        al_truthy(xarProperListP(head(args))))) {
        const [bnds2, bound2] = xarCompactLetBndsCtx(head(args), bound, bound, stbl, modCtx, null);
        return cons(
          (al_equal(hn, "par-let") ? sym("par-let") : sym("let")),
          cons(bnds2, xarCompactExprListCtx(tail(args), bound2, stbl, modCtx, null))
        );
      } else if (((al_equal(hn, "let*") || al_equal(bhn, "let-ok") || al_equal(bhn, "and-let*")) &&
        pairp(args) &&
        al_truthy(xarProperListP(head(args))))) {
        const [bnds2, bound2] = xarCompactLetstarBndsCtx(head(args), bound, stbl, modCtx, null);
        return cons(hd, cons(bnds2, xarCompactExprListCtx(tail(args), bound2, stbl, modCtx, null)));
      } else if ((al_equal(bhn, "let-some") || al_equal(bhn, "let-result"))) {
        return xarCompactLetAdtCtx(hd, args, bound, stbl, modCtx);
      } else if ((al_equal(bhn, "do-with") &&
        pairp(args) &&
        pairp(tail(args)) &&
        al_truthy(xarProperListP(head(tail(args)))))) {
        const bf2 = xarCompactExprCtx(head(args), bound, stbl, modCtx);
        const [bnds2, bound2] = xarCompactLetstarBndsCtx(head(tail(args)), bound, stbl, modCtx, null);
        return cons(
          hd,
          cons(bf2, cons(bnds2, xarCompactExprListCtx(tail(tail(args)), bound2, stbl, modCtx, null)))
        );
      } else if ((al_equal(bhn, "as->") && pairp(args) && pairp(tail(args)))) {
        const e2 = xarCompactExprCtx(head(args), bound, stbl, modCtx);
        const nm = head(tail(args));
        const bound2 = xarCompactBindLhs(nm, bound);
        return cons(hd, cons(e2, cons(nm, xarCompactExprListCtx(tail(tail(args)), bound2, stbl, modCtx, null))));
      } else if ((al_equal(hn, "lambda") && pairp(args))) {
        const params = head(args);
        const bound2 = xarCompactBindParams(params, bound);
        const params2 = xarCompactParamsListCtx(params, bound2, stbl, modCtx, null);
        const rest2 = xarCompactRetRestCtx(tail(args), bound2, stbl, modCtx);
        return cons(sym("lambda"), cons(params2, rest2));
      } else if (al_equal(hn, "cond")) {
        return cons(sym("cond"), xarCompactCondClausesCtx(args, bound, stbl, modCtx, null));
      } else if ((al_equal(hn, "case") && pairp(args))) {
        return cons(
          sym("case"),
          cons(
            xarCompactExprCtx(head(args), bound, stbl, modCtx),
            xarCompactCaseClausesCtx(tail(args), bound, stbl, modCtx, null)
          )
        );
      } else if ((al_equal(hn, "match") && pairp(args))) {
        return cons(
          sym("match"),
          cons(
            xarCompactExprCtx(head(args), bound, stbl, modCtx),
            xarCompactMatchClausesCtx(tail(args), bound, stbl, modCtx, null)
          )
        );
      } else if ((al_equal(hn, "recv-match") && pairp(args))) {
        return cons(sym("recv-match"), xarCompactRecvClausesCtx(args, bound, stbl, modCtx, null));
      } else if (((al_equal(bhn, "if-some") ||
          al_equal(bhn, "when-some") ||
          al_equal(bhn, "if-let") ||
          al_equal(bhn, "when-let")) &&
        pairp(args) &&
        pairp(head(args)) &&
        al_truthy(xarProperListP(head(args))))) {
        return xarCompactSomeFormCtx(hd, bhn, args, bound, stbl, modCtx);
      } else if (((al_equal(hn, "if-match") || al_equal(hn, "when-match")) && pairp(args) && pairp(tail(args)))) {
        const pat = head(args);
        const scrut2 = xarCompactExprCtx(head(tail(args)), bound, stbl, modCtx);
        const bound2 = xarCompactPatBind(pat, bound);
        const rest = tail(tail(args));
        if ((al_equal(hn, "if-match") && pairp(rest) && pairp(tail(rest)))) {
          return cons(
            hd,
            cons(
              pat,
              cons(
                scrut2,
                cons(
                  xarCompactExprCtx(head(rest), bound2, stbl, modCtx),
                  cons(
                    xarCompactExprCtx(head(tail(rest)), bound, stbl, modCtx),
                    xarCompactExprListCtx(tail(tail(rest)), bound, stbl, modCtx, null)
                  )
                )
              )
            )
          );
        } else {
          return cons(hd, cons(pat, cons(scrut2, xarCompactExprListCtx(rest, bound2, stbl, modCtx, null))));
        }
      } else if ((al_equal(hn, "pack-dyn") && pairp(args) && pairp(tail(args)))) {
        return cons(hd, cons(head(args), xarCompactExprListCtx(tail(args), bound, stbl, modCtx, null)));
      } else if (al_truthy(xarStrEq2(hn, "with-arena", "->>"))) {
        return cons(hd, xarCompactExprListCtx(args, bound, stbl, modCtx, null));
      } else if ((al_equal(hn, "make-map") && (args === null))) {
        if ((bound.has("make-map") || bound.has("map"))) {
          return expr;
        } else {
          return [sym("map")];
        }
      } else {
        const ren = (bound.has(hn) ? null : xarCompactRenameBuiltin(hn));
        const nhd = (((!(ren === null)) && (!bound.has(al_str(ren)))) ? ren : hd);
        return cons(nhd, xarCompactExprListCtx(args, bound, stbl, modCtx, null));
      }
    }
  }
}

/**
 * Canonicalize top-level declarations (`defun`->`def`, `defun-local`->`def-`, `defstruct`->`struct`)
 * with top-level shadow bindings seeded in `top-bound`.
 */
export function xarCompactTopFormCtxB(f: unknown, topBound: unknown, stbl: unknown, modCtx: unknown): unknown {
  if ((!(pairp(f) && symbolp(head(f)) && al_truthy(xarProperListP(f))))) {
    return xarCompactExprCtx(f, topBound, stbl, modCtx);
  } else {
    const hn = al_str(head(f));
    const flen = xarProperListLen(f);
    if (((al_equal(hn, "defun") ||
        al_equal(hn, "defun-local") ||
        al_equal(hn, "def") ||
        al_equal(hn, "def-")) &&
      (flen >= 3n) &&
      al_truthy(xarFnHdrP(head(tail(f)))))) {
      const [_fsym, _fraw, tps0] = xarSplitFnHdr(head(tail(f)));
      const [tps, evs] = xarPartitionTparams(tps0);
      const nhd = (al_truthy(xarStrEq2(hn, "defun", "def")) ? sym("def") : sym("def-"));
      const fname = head(tail(f));
      const tpset = ((tps === null) ? null : xarTparamStrsToSet(tps, new Map()));
      const evset = ((evs === null) ? null : xarTparamStrsToSet(evs, new Map()));
      const params = head(tail(tail(f)));
      const rest = tail(tail(tail(f)));
      const bound = xarCompactBindParams(params, topBound);
      const params2 = xarCompactParamsListCtx(params, bound, stbl, modCtx, null);
      const rest2 = xarCompactRetRestTpEv(rest, bound, stbl, tpset, evset, modCtx);
      return cons(nhd, cons(fname, cons(params2, rest2)));
    } else if (al_truthy(xarTraitFormP(f))) {
      return f;
    } else if (al_truthy(xarT15AssocP(f))) {
      return f;
    } else if ((al_truthy(xarImplFormP(f)) && al_truthy(xarImplParamP(f)))) {
      return cons(
        head(f),
        cons(
          head(tail(f)),
          cons(
            head(tail(tail(f))),
            xarMapList(
              tail(tail(tail(f))),
              ((d) => {
                return xarCompactTopFormCtxB(d, topBound, stbl, modCtx);
              })
            )
          )
        )
      );
    } else if (al_truthy(xarImplFormP(f))) {
      return cons(
        head(f),
        cons(
          head(tail(f)),
          xarMapList(
            tail(tail(f)),
            ((d) => {
              return xarCompactTopFormCtxB(d, topBound, stbl, modCtx);
            })
          )
        )
      );
    } else if ((al_equal(hn, "defmacro") && (flen >= 4n) && symbolp(head(tail(f))))) {
      const params = head(tail(tail(f)));
      const body = tail(tail(tail(f)));
      const bound = xarCompactBindParams(params, topBound);
      return cons(
        head(f),
        cons(head(tail(f)), cons(params, xarCompactExprListCtx(body, bound, stbl, modCtx, null)))
      );
    } else if ((al_truthy(xarStrEq2(hn, "defstruct", "struct")) &&
      (flen >= 2n) &&
      (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f)))))))) {
      return cons(sym("struct"), tail(f));
    } else if ((al_equal(hn, "data") &&
      (flen >= 2n) &&
      (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f)))))))) {
      return f;
    } else if ((al_equal(hn, "type") &&
      (flen >= 3n) &&
      (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f)))))))) {
      return f;
    } else if (al_truthy(xarT21aNewtypeFormP(f))) {
      return f;
    } else if (al_truthy(xarStrEq2(hn, "export", "import"))) {
      return f;
    } else if ((al_equal(hn, "module") && (flen >= 2n) && symbolp(head(tail(f))))) {
      const mpfx = stringDowncase(al_str(head(tail(f))));
      return cons(
        sym("module"),
        cons(
          head(tail(f)),
          xarCompactFormsCtxLoop(tail(tail(f)), topBound, stbl, xarModCtxEmpty(mpfx), null)
        )
      );
    } else {
      return xarCompactExprCtx(f, topBound, stbl, modCtx);
    }
  }
}

/** Canonicalize a top-level declaration without pre-seeded top-level shadow bindings. */
export function xarCompactTopFormCtx(f: unknown, stbl: unknown, modCtx: unknown): unknown {
  return xarCompactTopFormCtxB(f, new Map(), stbl, modCtx);
}

/** Inner loop for `xar-compact-forms-ctx` carrying top-level shadow bindings across forms. */
export function xarCompactFormsCtxLoop(forms: unknown, topBound: unknown, stbl: unknown, modCtx: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return reverse(acc);
  } else {
    const f = head(forms);
    const mctx2 = (
      (pairp(f) && symbolp(head(f)) && al_equal(al_str(head(f)), "import"))
        ? xarModCtxApplyImport(modCtx, f, stbl)
        : modCtx
    );
    return xarCompactFormsCtxLoop(tail(forms), topBound, stbl, mctx2, cons(xarCompactTopFormCtxB(f, topBound, stbl, modCtx), acc));
  }
}

/**
 * Canonicalize a sequence of top-level forms while propagating `(import ...)` context and
 * top-level user definitions (`def`/`defmacro`/`data`/`struct`) for shadow-safe renaming.
 */
export function xarCompactFormsCtx(forms: unknown, stbl: unknown, modCtx: unknown, acc: unknown): unknown {
  return xarCompactFormsCtxLoop(forms, xarCsCollectTopfns(forms), stbl, modCtx, acc);
}

/**
 * Tail-recursive flat formatter (handles strings with escapes, 'quote, #(vec), dotted pairs)
 * Split a cons chain into its reversed proper elements and dotted tail, stopping before
 * `__xa_vec_lit` tails.
 */
export function xarFmtCollectList(cur: unknown, acc: unknown): unknown {
  if ((pairp(cur) && (!(symbolp(head(cur)) && al_eq(head(cur), sym("__xa_vec_lit")))))) {
    return xarFmtCollectList(tail(cur), cons(head(cur), acc));
  } else {
    return cons(acc, cur);
  }
}

/** Push reversed list elements separated by spaces onto the flat formatter's explicit work stack. */
export function xarFmtPushRevElems(relems: unknown, stk: unknown): unknown {
  if ((relems === null)) {
    return stk;
  } else {
    const nxt = tail(relems);
    const s1 = cons(cons(1n, head(relems)), stk);
    const s2 = ((nxt === null) ? s1 : cons(cons(0n, " "), s1));
    return xarFmtPushRevElems(nxt, s2);
  }
}

/**
 * Tail-recursive stack machine serializing an S-expression onto a single line with escaped strings,
 * `'quote`, `#(vec)`, and dotted pairs.
 */
export function xarFmtCompactFlatLoop(stk: unknown, out: unknown): unknown {
  if ((stk === null)) {
    return bytesConcat(reverse(out));
  } else {
    const top = head(stk);
    const rem = tail(stk);
    const tag = head(top);
    const item = tail(top);
    if ((tag === 0n)) {
      return xarFmtCompactFlatLoop(rem, cons(item, out));
    } else if ((item === null)) {
      return xarFmtCompactFlatLoop(rem, cons("nil", out));
    } else if (al_eq(item, true)) {
      return xarFmtCompactFlatLoop(rem, cons("t", out));
    } else if (symbolp(item)) {
      return xarFmtCompactFlatLoop(rem, cons(formatSexp(item), out));
    } else if (numberp(item)) {
      return xarFmtCompactFlatLoop(rem, cons(al_str(item), out));
    } else if (f64p(item)) {
      return xarFmtCompactFlatLoop(rem, cons(al_str(item), out));
    } else if (stringp(item)) {
      return xarFmtCompactFlatLoop(rem, cons(formatSexp(item), out));
    } else if (vecp(item)) {
      const relems = reverse(xarVecToList(item));
      const s1 = cons(cons(0n, ")"), rem);
      const s2 = xarFmtPushRevElems(relems, s1);
      return xarFmtCompactFlatLoop(s2, cons("#(", out));
    } else if (pairp(item)) {
      if ((symbolp(head(item)) &&
        al_eq(head(item), sym("quote")) &&
        pairp(tail(item)) &&
        (tail(tail(item)) === null))) {
        return xarFmtCompactFlatLoop(cons(cons(1n, head(tail(item))), rem), cons("'", out));
      } else if ((symbolp(head(item)) &&
        al_eq(head(item), sym("__xa_vec_lit")) &&
        al_truthy(xarProperListP(tail(item))))) {
        const relems = reverse(tail(item));
        const s1 = cons(cons(0n, ")"), rem);
        const s2 = xarFmtPushRevElems(relems, s1);
        return xarFmtCompactFlatLoop(s2, cons("#(", out));
      } else if ((symbolp(head(item)) &&
        (al_eq(head(item), sym("fn")) || al_eq(head(item), sym("function"))) &&
        pairp(tail(item)) &&
        (head(tail(item)) === null) &&
        pairp(tail(tail(item))) &&
        (tail(tail(tail(item))) === null))) {
        return xarFmtCompactFlatLoop(cons(
          cons(0n, ("(" + al_str(head(item)) + " () ")),
          cons(cons(1n, head(tail(tail(item)))), cons(cons(0n, ")"), rem))
        ), out);
      } else if ((symbolp(head(item)) &&
        (al_eq(head(item), sym("fn")) || al_eq(head(item), sym("function"))) &&
        (xarProperListLen(item) === 4n) &&
        al_truthy(xarEffSpecValidP(nth(3n, item))) &&
        ((head(tail(item)) === null) || (nth(3n, item) === null)))) {
        const pitem = head(tail(item));
        const ritem = nth(2n, item);
        const eitem = nth(3n, item);
        const sEnd = (
          (eitem === null)
            ? cons(cons(0n, " ())"), rem)
            : cons(cons(0n, " "), cons(cons(1n, eitem), cons(cons(0n, ")"), rem)))
        );
        const sRet = cons(cons(0n, " "), cons(cons(1n, ritem), sEnd));
        const sPar = (
          (pitem === null)
            ? cons(cons(0n, ("(" + al_str(head(item)) + " ()")), sRet)
            : cons(cons(0n, ("(" + al_str(head(item)) + " ")), cons(cons(1n, pitem), sRet))
        );
        return xarFmtCompactFlatLoop(sPar, out);
      } else {
        const col = xarFmtCollectList(item, null);
        const relems = head(col);
        const tail_2 = tail(col);
        const s1 = cons(cons(0n, ")"), rem);
        const s2 = ((tail_2 === null) ? s1 : cons(cons(0n, " . "), cons(cons(1n, tail_2), s1)));
        const s3 = xarFmtPushRevElems(relems, s2);
        return xarFmtCompactFlatLoop(s3, cons("(", out));
      }
    } else {
      return xarFmtCompactFlatLoop(rem, cons(formatSexp(item), out));
    }
  }
}

/** Format an S-expression as a single flat canonical line. */
export function xarFmtCompactFlat(val: unknown): unknown {
  return xarFmtCompactFlatLoop([cons(1n, val)], null);
}

/**
 * Prevent single-line collapsing when an empty parameter/binding list (`nil`) must print as `()` via
 * multi-line formatting.
 */
export function xarFmtCompactHasEmptyBindlistP(node: unknown): unknown {
  if ((pairp(node) && symbolp(head(node)))) {
    const hn = al_str(head(node));
    if ((al_equal(hn, "def") ||
      al_equal(hn, "def-") ||
      al_equal(hn, "defun") ||
      al_equal(hn, "defun-local"))) {
      return (pairp(tail(node)) && (pairp(tail(tail(node))) && al_bool((head(tail(tail(node))) === null))));
    } else if ((al_equal(hn, "lambda") ||
      al_equal(hn, "let") ||
      al_equal(hn, "par-let") ||
      al_equal(hn, "let*") ||
      al_equal(hn, "bind") ||
      al_equal(hn, "mv-let"))) {
      return (pairp(tail(node)) && al_bool((head(tail(node)) === null)));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Format a parameter or binder list, printing empty `nil` as `()` instead of `nil`. */
export function xarFmtCompactParams(ps: unknown): unknown {
  if ((ps === null)) {
    return "()";
  } else {
    return xarFmtCompactFlat(ps);
  }
}

/** Format a sequence of indented child forms separated by a precomputed newline-and-padding string. */
export function xarFmtCompactItems(items: unknown, col: unknown, sep: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const s = xarFmtCompactNode(head(items), col);
    return xarFmtCompactItems(tail(items), col, sep, cons(s, cons(sep, acc)));
  }
}

/**
 * Pretty-print a `let`/`let*` binding pair on one line if it fits within column limits, or break
 * before its RHS.
 */
export function xarFmtCompactBinding(b: unknown, bcol: unknown): unknown {
  const bflat = xarFmtCompactFlat(b);
  if (((al_len(bflat) <= 72n) && (al_wrap((bcol + al_len(bflat))) <= 96n))) {
    return bflat;
  } else if ((pairp(b) && al_truthy(xarProperListP(b)) && (xarProperListLen(b) === 2n))) {
    const lhsS = xarFmtCompactFlat(head(b));
    const rhs = head(tail(b));
    const rhsCol = al_wrap((bcol + al_wrap((al_len(lhsS) + 2n))));
    if ((rhsCol <= 60n)) {
      return ("(" + lhsS + " " + xarFmtCompactNode(rhs, rhsCol) + ")");
    } else {
      return ("(" + lhsS + "\n" + xarSpacesLoop(al_wrap((bcol + 2n)), null) + xarFmtCompactNode(rhs, al_wrap((bcol + 2n))) + ")");
    }
  } else {
    return bflat;
  }
}

/** Pretty-print a `let`/`let*` binding list with each binding aligned at the opening binding column. */
export function xarFmtCompactBindings(bnds: unknown, bcol: unknown, first: unknown, acc: unknown): unknown {
  if ((bnds === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const bs = xarFmtCompactBinding(head(bnds), bcol);
    const pfx = (al_truthy(first) ? "" : ("\n" + xarSpacesLoop(bcol, null)));
    return xarFmtCompactBindings(tail(bnds), bcol, null, cons(bs, cons(pfx, acc)));
  }
}

/** Pretty-print a `cond`/`case`/`match` clause flat when short, or with indented body lines when long. */
export function xarFmtCompactClause(cl: unknown, col: unknown): unknown {
  const cflat = xarFmtCompactFlat(cl);
  if (((al_len(cflat) <= 72n) && (al_wrap((col + al_len(cflat))) <= 96n))) {
    return cflat;
  } else if ((pairp(cl) && al_truthy(xarProperListP(cl)))) {
    const headS = xarFmtCompactNode(head(cl), al_wrap((col + 1n)));
    const sep = ("\n" + xarSpacesLoop(al_wrap((col + 2n)), null));
    const bodyS = xarFmtCompactItems(tail(cl), al_wrap((col + 2n)), sep, null);
    return ("(" + headS + bodyS + ")");
  } else {
    return cflat;
  }
}

/** Pretty-print a sequence of `cond`/`case`/`match` clauses separated by a newline and indentation. */
export function xarFmtCompactClauses(clauses: unknown, col: unknown, sep: unknown, acc: unknown): unknown {
  if ((clauses === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const cs = xarFmtCompactClause(head(clauses), col);
    return xarFmtCompactClauses(tail(clauses), col, sep, cons(cs, cons(sep, acc)));
  }
}

/**
 * Pretty-print `def`/`def-`/`defun`/`lambda` keeping name, params, optional `-> RetType`, and
 * capability/effect spec on the header line.
 */
export function xarFmtCompactDefun(hn: unknown, node: unknown, col: unknown): unknown {
  const isLam = al_equal(hn, "lambda");
  const evset = (
    ((!al_truthy(isLam)) && al_truthy(xarFnHdrP(head(tail(node)))))
      ? (() => {
        const [_fs, _fr, tps0] = xarSplitFnHdr(head(tail(node)));
        const [_vt, evs] = xarPartitionTparams(tps0);
        if ((evs === null)) {
          return null;
        } else {
          return xarTparamStrsToSet(evs, new Map());
        }
      })()
      : null
  );
  const params = (al_truthy(isLam) ? head(tail(node)) : head(tail(tail(node))));
  const pstr = xarFmtCompactParams(params);
  const hdr0 = (
    al_truthy(isLam)
      ? ("(lambda " + pstr)
      : ("(" + hn + " " + xarFmtCompactFlat(head(tail(node))) + " " + pstr)
  );
  const rest = (al_truthy(isLam) ? tail(tail(node)) : tail(tail(tail(node))));
  const hasRet = (
    pairp(rest) &&
    (
      symbolp(head(rest)) &&
      (al_eq(head(rest), sym("->")) && (pairp(tail(rest)) && pairp(tail(tail(rest)))))
    )
  );
  const hdr1 = (al_truthy(hasRet) ? (hdr0 + " -> " + xarFmtCompactFlat(head(tail(rest)))) : hdr0);
  const rest1 = (al_truthy(hasRet) ? tail(tail(rest)) : rest);
  const hasCap = (
    pairp(rest1)
      ? (
        al_truthy(al_or(xarCapSpecValidEvP(head(rest1), evset), () => xarT18bEffArgP(head(rest1))))
          ? pairp(tail(rest1))
          : null
      )
      : null
  );
  const hdr = (al_truthy(hasCap) ? (hdr1 + " " + xarFmtCompactFlat(head(rest1))) : hdr1);
  const body = (al_truthy(hasCap) ? tail(rest1) : rest1);
  const bcol = al_wrap((col + 2n));
  const sep = ("\n" + xarSpacesLoop(bcol, null));
  return (hdr + xarFmtCompactItems(body, bcol, sep, null) + ")");
}

/** Pretty-print `let`/`par-let`/`let*` with column-aligned bindings and 2-space indented body forms. */
export function xarFmtCompactLet(hn: unknown, node: unknown, col: unknown): unknown {
  const bnds = head(tail(node));
  const body = tail(tail(node));
  const bcol = al_wrap((col + (al_equal(hn, "let") ? 6n : (al_equal(hn, "let*") ? 7n : 10n))));
  const bndsS = ((bnds === null) ? "()" : ("(" + xarFmtCompactBindings(bnds, bcol, true, null) + ")"));
  const bodyCol = al_wrap((col + 2n));
  const sep = ("\n" + xarSpacesLoop(bodyCol, null));
  return ("(" + hn + " " + bndsS + xarFmtCompactItems(body, bodyCol, sep, null) + ")");
}

/**
 * Pretty-print `bind`/`mv-let`, keeping short producer expressions on the header line and wrapping
 * long ones.
 */
export function xarFmtCompactBind(hn: unknown, node: unknown, col: unknown): unknown {
  const varsS = xarFmtCompactParams(head(tail(node)));
  const prod = head(tail(tail(node)));
  const body = tail(tail(tail(node)));
  const pflat = xarFmtCompactFlat(prod);
  const bcol = al_wrap((col + 2n));
  const sep = ("\n" + xarSpacesLoop(bcol, null));
  const pfxLen = al_wrap((al_len(hn) + al_wrap((al_len(varsS) + 3n))));
  const prodS = (
    ((al_len(pflat) <= 64n) && (al_wrap((col + al_wrap((pfxLen + al_len(pflat))))) <= 96n))
      ? (" " + pflat)
      : (sep + xarFmtCompactNode(prod, bcol))
  );
  return ("(" + hn + " " + varsS + prodS + xarFmtCompactItems(body, bcol, sep, null) + ")");
}

/**
 * Pretty-print `(if test then else)` with the test on the header line and branches indented by 2
 * spaces.
 */
export function xarFmtCompactIf(node: unknown, col: unknown): unknown {
  const tst = head(tail(node));
  const thn = head(tail(tail(node)));
  const elsRest = tail(tail(tail(node)));
  const tflat = xarFmtCompactFlat(tst);
  const tstS = (
    (al_wrap((col + al_wrap((4n + al_len(tflat))))) <= 88n)
      ? tflat
      : xarFmtCompactNode(tst, al_wrap((col + 4n)))
  );
  const bcol = al_wrap((col + 2n));
  const sep = ("\n" + xarSpacesLoop(bcol, null));
  const thnS = (sep + xarFmtCompactNode(thn, bcol));
  const elsS = ((elsRest === null) ? "" : (sep + xarFmtCompactNode(head(elsRest), bcol)));
  return ("(if " + tstS + thnS + elsS + ")");
}

/**
 * Break a `trait` or `impl` across lines while keeping its header flat on the first line: the trait
 * header with any `:super` operand, or the impl header with a parameterized impl's constraint list.
 */
export function xarFmtCompactTraitImpl(node: unknown, col: unknown): string {
  const isTrait = al_equal(al_str(head(node)), "trait");
  const nhead = ((al_truthy(isTrait) &&
    pairp(tail(tail(node))) &&
    symbolp(head(tail(tail(node)))) &&
    al_equal(stringDowncase(al_str(head(tail(tail(node))))), ":super") &&
    pairp(tail(tail(tail(node))))) ? 4n : (((!al_truthy(isTrait)) && al_truthy(xarImplParamP(node))) ? 3n : 2n));
  const bcol = al_wrap((col + 2n));
  const sep = ("\n" + xarSpacesLoop(bcol, null));
  return ("(" + stringJoin(
    xarMapList(
      xarTakeN(node, nhead, null),
      ((x) => {
        return xarFmtCompactFlat(x);
      })
    ),
    " "
  ) + xarFmtCompactItems(xarDropN(node, nhead), bcol, sep, null) + ")");
}

/** List remaining after dropping the first `n` elements. */
// local
function xarDropN(xs: unknown, n: bigint): unknown {
  if (((n <= 0n) || (!pairp(xs)))) {
    return xs;
  } else {
    return xarDropN(tail(xs), al_wrap((n - 1n)));
  }
}

/** First `n` elements of a list, in order. */
// local
function xarTakeN(xs: unknown, n: bigint, acc: unknown): unknown {
  if (((n <= 0n) || (!pairp(xs)))) {
    return reverse(acc);
  } else {
    return xarTakeN(tail(xs), al_wrap((n - 1n)), cons(head(xs), acc));
  }
}

/**
 * Pretty-print any compact S-expression node, keeping forms under 72 chars (and column 96) flat and
 * breaking special forms idiomatically.
 */
export function xarFmtCompactNode(node: unknown, col: unknown): unknown {
  if (((!pairp(node)) || (!al_truthy(xarProperListP(node))))) {
    return xarFmtCompactFlat(node);
  } else {
    const hd = head(node);
    if ((symbolp(hd) &&
      ((al_eq(hd, sym("quote")) && pairp(tail(node)) && (tail(tail(node)) === null)) ||
        al_eq(hd, sym("__xa_vec_lit"))))) {
      return xarFmtCompactFlat(node);
    } else {
      const flat = xarFmtCompactFlat(node);
      const flen = al_len(flat);
      const shortOk = (
        al_bool((flen <= 72n)) &&
        (
          al_bool((al_wrap((col + flen)) <= 96n)) &&
          al_bool((!al_truthy(xarFmtCompactHasEmptyBindlistP(node))))
        )
      );
      if (al_truthy(shortOk)) {
        return flat;
      } else if (symbolp(hd)) {
        const hn = al_str(hd);
        const len_2 = xarProperListLen(node);
        if (((al_equal(hn, "def") ||
            al_equal(hn, "def-") ||
            al_equal(hn, "defun") ||
            al_equal(hn, "defun-local")) &&
          (len_2 >= 3n))) {
          return xarFmtCompactDefun(hn, node, col);
        } else if ((al_equal(hn, "lambda") && (len_2 >= 2n))) {
          return xarFmtCompactDefun(hn, node, col);
        } else if (((al_equal(hn, "struct") ||
            al_equal(hn, "defstruct") ||
            al_equal(hn, "data") ||
            al_equal(hn, "type")) &&
          (len_2 >= 2n))) {
          const bcol = al_wrap((col + 2n));
          const sep = ("\n" + xarSpacesLoop(bcol, null));
          return ("(" + hn + " " + xarFmtCompactFlat(head(tail(node))) + xarFmtCompactItems(tail(tail(node)), bcol, sep, null) + ")");
        } else if (((al_equal(hn, "trait") && al_truthy(xarTraitFormP(node))) ||
          (al_equal(hn, "impl") && al_truthy(xarImplFormP(node))))) {
          return xarFmtCompactTraitImpl(node, col);
        } else if (al_truthy(xarT15RecordP(node))) {
          const bcol = al_wrap((col + 2n));
          const sep = ("\n" + xarSpacesLoop(bcol, null));
          return ("(" + hn + xarT15CompactRecordItems(tail(node), bcol, sep, null) + ")");
        } else if ((al_truthy(xarStrEq2(hn, "fn", "function")) &&
          (((len_2 === 3n) && (head(tail(node)) === null)) ||
            ((len_2 === 4n) &&
              al_truthy(xarEffSpecValidP(nth(3n, node))) &&
              ((head(tail(node)) === null) || (nth(3n, node) === null)))))) {
          const bcol = al_wrap((col + 2n));
          const sep = ("\n" + xarSpacesLoop(bcol, null));
          const pS = ((head(tail(node)) === null) ? " ()" : (sep + xarFmtCompactNode(head(tail(node)), bcol)));
          const rS = xarFmtCompactNode(nth(2n, node), bcol);
          const eS = (
            (len_2 === 4n)
              ? (sep + ((nth(3n, node) === null) ? "()" : xarFmtCompactNode(nth(3n, node), bcol)))
              : ""
          );
          return ("(" + hn + pS + sep + rS + eS + ")");
        } else if (((al_equal(hn, "let") || al_equal(hn, "par-let") || al_equal(hn, "let*")) &&
          (len_2 >= 2n) &&
          al_truthy(xarProperListP(head(tail(node)))))) {
          return xarFmtCompactLet(hn, node, col);
        } else if ((al_truthy(xarStrEq2(hn, "bind", "mv-let")) && (len_2 >= 3n))) {
          return xarFmtCompactBind(hn, node, col);
        } else if ((al_equal(hn, "if") && ((len_2 === 3n) || (len_2 === 4n)))) {
          return xarFmtCompactIf(node, col);
        } else if (al_equal(hn, "cond")) {
          const bcol = al_wrap((col + 2n));
          const sep = ("\n" + xarSpacesLoop(bcol, null));
          return ("(cond" + xarFmtCompactClauses(tail(node), bcol, sep, null) + ")");
        } else if ((al_truthy(xarStrEq2(hn, "case", "match")) && (len_2 >= 2n))) {
          const scrut = head(tail(node));
          const sflat = xarFmtCompactFlat(scrut);
          const scol = al_wrap((col + al_wrap((al_len(hn) + 2n))));
          const scrutS = ((al_wrap((scol + al_len(sflat))) <= 88n) ? sflat : xarFmtCompactNode(scrut, scol));
          const bcol = al_wrap((col + 2n));
          const sep = ("\n" + xarSpacesLoop(bcol, null));
          return ("(" + hn + " " + scrutS + xarFmtCompactClauses(tail(tail(node)), bcol, sep, null) + ")");
        } else if (al_equal(hn, "progn")) {
          const bcol = al_wrap((col + 2n));
          const sep = ("\n" + xarSpacesLoop(bcol, null));
          return ("(progn" + xarFmtCompactItems(tail(node), bcol, sep, null) + ")");
        } else if (al_equal(hn, "with-arena")) {
          const bcol = al_wrap((col + 2n));
          const sep = ("\n" + xarSpacesLoop(bcol, null));
          return ("(with-arena" + xarFmtCompactItems(tail(node), bcol, sep, null) + ")");
        } else if ((al_equal(hn, "recv-match") && (len_2 >= 1n))) {
          const bcol = al_wrap((col + 2n));
          const sep = ("\n" + xarSpacesLoop(bcol, null));
          return ("(recv-match" + xarFmtCompactClauses(tail(node), bcol, sep, null) + ")");
        } else if ((al_equal(hn, "module") && (len_2 >= 2n))) {
          const bcol = al_wrap((col + 2n));
          const sep = ("\n" + xarSpacesLoop(bcol, null));
          return ("(module " + xarFmtCompactFlat(head(tail(node))) + xarFmtCompactItems(tail(tail(node)), bcol, sep, null) + ")");
        } else {
          const args = tail(node);
          const bcol = al_wrap((col + 2n));
          const sep = ("\n" + xarSpacesLoop(bcol, null));
          if ((args === null)) {
            return ("(" + hn + ")");
          } else {
            const a0flat = xarFmtCompactFlat(head(args));
            if ((pairp(tail(args)) &&
              (al_len(a0flat) <= 44n) &&
              (al_wrap((col + al_wrap((al_len(hn) + al_wrap((2n + al_len(a0flat))))))) <= 76n))) {
              return ("(" + hn + " " + a0flat + xarFmtCompactItems(tail(args), bcol, sep, null) + ")");
            } else {
              return ("(" + hn + xarFmtCompactItems(args, bcol, sep, null) + ")");
            }
          }
        }
      } else {
        const hdS = xarFmtCompactNode(hd, al_wrap((col + 1n)));
        const bcol = al_wrap((col + 2n));
        const sep = ("\n" + xarSpacesLoop(bcol, null));
        return ("(" + hdS + xarFmtCompactItems(tail(node), bcol, sep, null) + ")");
      }
    }
  }
}

/**
 * Pretty-print all compacted top-level forms separated by blank lines with optional `; Alien:` source
 * annotations.
 */
export function xarFmtCompactTopLoop(rawForms: unknown, cmpForms: unknown, annotate: unknown, acc: unknown): unknown {
  if ((cmpForms === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const rf = head(rawForms);
    const cf = head(cmpForms);
    const ann = (al_truthy(annotate) ? xarAnnotateLine(rf, "compact") : "");
    const code = xarFmtCompactNode(cf, 0n);
    const tail_2 = ((tail(cmpForms) === null) ? "\n" : "\n\n");
    return xarFmtCompactTopLoop(tail(rawForms), tail(cmpForms), annotate, cons(tail_2, cons(code, cons(ann, acc))));
  }
}

/**
 * Run AST-based compact canonicalization and pretty-printing (used when comments/layout do not need
 * to be preserved).
 */
export function xarRenderCompact(forms: unknown, _path: unknown, opts: unknown): unknown {
  const stats = xarPrescan(forms);
  const df = al_at(stats, 0n);
  const st = al_at(stats, 1n);
  const ef = al_at(stats, 2n);
  const annotate = ((opts === null) ? null : (opts.get("annotate") ?? null));
  const cforms = xarCompactFormsCtx(forms, al_at(stats, 7n), new Map(), null);
  const out = xarFmtCompactTopLoop(forms, cforms, annotate, null);
  const lines = xarCountLines(out);
  return [out, df, st, ef, lines];
}

/**
 * Source-preserving, comment-preserving, indentation-preserving lexical-scope-aware rewriter
 * Map exact 1:1 long builtin names to their short Alien aliases as strings for in-place source
 * rewriting.
 */
export function xarCsRenameBuiltin(hn: unknown): unknown {
  if (al_equal(hn, "string-append")) {
    return "cat";
  } else if (al_equal(hn, "substring")) {
    return "sub";
  } else if (al_equal(hn, "map-get")) {
    return "get";
  } else if (al_equal(hn, "map-get-or")) {
    return "get-or";
  } else if (al_equal(hn, "map-has")) {
    return "has";
  } else if (al_equal(hn, "map-del")) {
    return "del";
  } else {
    return null;
  }
}

/**
 * Collect top-level and inline-module user function names so the source rewriter never renames
 * shadowed builtins.
 * Record generated struct accessor (`S-field`) and updater (`S-with-field`) names in the top-level shadow map.
 */
export function xarCsAddStructFields(sn: unknown, fnames: unknown, acc: unknown): unknown {
  if ((fnames === null)) {
    return acc;
  } else {
    const fn = stringDowncase(al_str(head(fnames)));
    return xarCsAddStructFields(sn, tail(fnames), mapPut(mapPut(acc, (sn + "-" + fn), true), (sn + "-with-" + fn), true));
  }
}

/** Record generated data variant field accessor (`V-field`) names in the top-level shadow map. */
export function xarCsAddDataFields(vn: unknown, fnames: unknown, acc: unknown): unknown {
  if ((fnames === null)) {
    return acc;
  } else {
    const fn = stringDowncase(al_str(head(fnames)));
    return xarCsAddDataFields(vn, tail(fnames), mapPut(acc, (vn + "-" + fn), true));
  }
}

/** Record generated data constructor, predicate (`V-p`), and field accessor names in the top-level shadow map. */
export function xarCsAddDataVariants(vs: unknown, acc: unknown): unknown {
  if ((!pairp(vs))) {
    return acc;
  } else {
    const v = head(vs);
    if (symbolp(v)) {
      const vn = stringDowncase(al_str(v));
      return xarCsAddDataVariants(tail(vs), mapPut(mapPut(acc, vn, true), (vn + "-p"), true));
    } else if ((pairp(v) && symbolp(head(v)))) {
      const vn = stringDowncase(al_str(head(v)));
      const __th_1 = true;
      const __th_2 = mapPut(mapPut(acc, vn, true), (vn + "-p"), __th_1);
      const __th_3 = xarCsAddDataFields(vn, xarFieldNamesLoop(tail(v), null), __th_2);
      return xarCsAddDataVariants(tail(vs), __th_3);
    } else {
      return xarCsAddDataVariants(tail(vs), acc);
    }
  }
}

/** Record a list of imported symbol names in the top-level shadow map. */
export function xarCsAddSymList(syms: unknown, acc: unknown): unknown {
  if ((!pairp(syms))) {
    return acc;
  } else {
    const s = head(syms);
    return xarCsAddSymList(tail(syms), (symbolp(s) ? mapPut(acc, stringDowncase(al_str(s)), true) : acc));
  }
}

/**
 * Record a trait's method names as user definitions, so the compact rewriter never canonicalizes a
 * trait method that happens to share a name with a builtin alias.
 */
export function xarCsAddTraitMethods(ms: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return acc;
  } else {
    return xarCsAddTraitMethods(tail(ms), mapPut(acc, stringDowncase(al_str(head(head(ms)))), true));
  }
}

/** Record an impl's member names as user definitions for the same reason. */
export function xarCsAddImplMembers(ds: unknown, acc: unknown): unknown {
  if ((ds === null)) {
    return acc;
  } else {
    return xarCsAddImplMembers(tail(ds), mapPut(acc, stringDowncase(xarImplMemberName(head(ds))), true));
  }
}

/** Collect all top-level and module-nested definition, macro, struct, data, and `:only`-imported names that shadow builtin aliases. */
export function xarCsCollectTopfnsLoop(forms: unknown, acc: unknown): unknown {
  if ((!pairp(forms))) {
    return acc;
  } else {
    const f = head(forms);
    const rem = tail(forms);
    if ((pairp(f) && symbolp(head(f)))) {
      if (((al_eq(head(f), sym("defun")) ||
          al_eq(head(f), sym("def")) ||
          al_eq(head(f), sym("defun-local")) ||
          al_eq(head(f), sym("def-"))) &&
        pairp(tail(f)) &&
        al_truthy(xarFnHdrP(head(tail(f)))))) {
        const [_fsym, fraw, _tps] = xarSplitFnHdr(head(tail(f)));
        return xarCsCollectTopfnsLoop(rem, mapPut(acc, stringDowncase(fraw), true));
      } else if ((al_eq(head(f), sym("defmacro")) && pairp(tail(f)) && symbolp(head(tail(f))))) {
        return xarCsCollectTopfnsLoop(rem, mapPut(acc, stringDowncase(al_str(head(tail(f)))), true));
      } else if (((al_eq(head(f), sym("struct")) || al_eq(head(f), sym("defstruct"))) && pairp(tail(f)))) {
        const [_ssym, sraw, _tps] = xarSplitTypeHdr(head(tail(f)));
        if ((al_len(sraw) === 0n)) {
          return xarCsCollectTopfnsLoop(rem, acc);
        } else {
          const sn = stringDowncase(sraw);
          const a1 = mapPut(mapPut(mapPut(acc, ("make-" + sn), true), (sn + "-p"), true), (sn + "?"), true);
          const fnames = xarFieldNamesLoop(xarStructFields(f, null), null);
          const a2 = xarCsAddStructFields(sn, fnames, a1);
          return xarCsCollectTopfnsLoop(rem, a2);
        }
      } else if (al_truthy(xarT21aNewtypeFormP(f))) {
        return xarCsCollectTopfnsLoop(rem, xarT21aCompactAddTopfns(f, acc));
      } else if ((al_eq(head(f), sym("data")) && pairp(tail(f)))) {
        const [_dsym, draw, _tps] = xarSplitTypeHdr(head(tail(f)));
        if ((al_len(draw) === 0n)) {
          return xarCsCollectTopfnsLoop(rem, acc);
        } else {
          const dn = stringDowncase(draw);
          const __th_1 = true;
          const __th_2 = mapPut(acc, (dn + "-p"), __th_1);
          const __th_3 = xarCsAddDataVariants(tail(tail(f)), __th_2);
          return xarCsCollectTopfnsLoop(rem, __th_3);
        }
      } else if ((al_eq(head(f), sym("import")) && pairp(tail(f)))) {
        const [hasAl, _alias, hasOn, onlys] = xarParseImportOpts(tail(tail(f)), null, null, null, null);
        const a1 = (((!al_truthy(hasAl)) && al_truthy(hasOn) && pairp(onlys)) ? xarCsAddSymList(onlys, acc) : acc);
        return xarCsCollectTopfnsLoop(rem, a1);
      } else if ((al_eq(head(f), sym("module")) && pairp(tail(f)) && pairp(tail(tail(f))))) {
        return xarCsCollectTopfnsLoop(rem, xarCsCollectTopfnsLoop(tail(tail(f)), acc));
      } else if (al_truthy(xarTraitFormP(f))) {
        return xarCsCollectTopfnsLoop(rem, xarCsAddTraitMethods(xarTraitMethods(f), acc));
      } else if (al_truthy(xarImplFormP(f))) {
        return xarCsCollectTopfnsLoop(rem, xarCsCollectTopfnsLoop(xarImplMembers(f), xarCsAddImplMembers(xarImplMembers(f), acc)));
      } else {
        return xarCsCollectTopfnsLoop(rem, acc);
      }
    } else {
      return xarCsCollectTopfnsLoop(rem, acc);
    }
  }
}

/**
 * Build the set of user-defined top-level function names for shadowing checks in the
 * source-preserving compact rewriter.
 */
export function xarCsCollectTopfns(forms: unknown): unknown {
  return xarCsCollectTopfnsLoop(forms, new Map());
}

/** Advance past a backslash-escaped string literal during raw-source compact rewriting. */
export function xarCsSkipStrEsc(s: unknown, idx: unknown, n: unknown): unknown {
  if ((idx >= n)) {
    return n;
  } else {
    const cc = al_at(s, idx);
    if ((cc === 34n)) {
      return al_wrap((idx + 1n));
    } else if (((cc === 92n) && (al_wrap((idx + 1n)) < n))) {
      return xarCsSkipStrEsc(s, al_wrap((idx + 2n)), n);
    } else {
      return xarCsSkipStrEsc(s, al_wrap((idx + 1n)), n);
    }
  }
}

/** Skip over a string literal verbatim so comments and text inside strings are never rewritten. */
export function xarCsSkipStr(s: unknown, start: unknown, n: unknown): unknown {
  const q = bytesFindByte(s, start, 34n);
  if ((q < 0n)) {
    return n;
  } else {
    const bs = xarFindBsBefore(s, start, q);
    if ((bs < 0n)) {
      return al_wrap((q + 1n));
    } else {
      return xarCsSkipStrEsc(s, bs, n);
    }
  }
}

/** Decode a |...| pipe-escaped symbol token using Alien's One Reader rules (\n, \t, \r, \x -> x) */
export function xarCsBarNameLoop(s: unknown, i: unknown, end: unknown, acc: unknown): unknown {
  if ((i >= end)) {
    return bytesConcat(reverse(acc));
  } else if (((al_at(s, i) === 92n) && (al_wrap((i + 1n)) < end))) {
    const e = al_at(s, al_wrap((i + 1n)));
    return xarCsBarNameLoop(s, al_wrap((i + 2n)), end, cons(
      ((e === 110n) ? "\n" : ((e === 116n) ? "\t" : ((e === 114n) ? "\r" : al_sub(s, al_wrap((i + 1n)), al_wrap((i + 2n)))))),
      acc
    ));
  } else {
    return xarCsBarNameLoop(s, al_wrap((i + 1n)), end, cons(al_sub(s, i, al_wrap((i + 1n))), acc));
  }
}

export function xarCsBarTokP(s: unknown, i: unknown, end: unknown): unknown {
  return (
    al_bool((al_wrap((end - i)) >= 2n)) &&
    (al_bool((al_at(s, i) === 124n)) && al_bool((al_at(s, al_wrap((end - 1n))) === 124n)))
  );
}

export function xarCsDecodeSym(s: unknown, i: unknown, end: unknown): unknown {
  if (al_truthy(xarCsBarTokP(s, i, end))) {
    return stringDowncase(xarCsBarNameLoop(s, al_wrap((i + 1n)), al_wrap((end - 1n)), null));
  } else {
    return stringDowncase(al_sub(s, i, end));
  }
}

/**
 * Return the lowercased identifier name if a raw token can introduce a lexical binding (rejecting
 * numbers, `#`, `.`, `_`, `nil`, `t`).
 */
export function xarCsBindableSym(s: unknown, i: unknown, end: unknown): unknown {
  const len_2 = al_wrap((end - i));
  if ((len_2 <= 0n)) {
    return null;
  } else if (al_truthy(xarCsBarTokP(s, i, end))) {
    const low = stringDowncase(xarCsBarNameLoop(s, al_wrap((i + 1n)), al_wrap((end - 1n)), null));
    if (al_equal(low, "_")) {
      return null;
    } else if (al_equal(low, "nil")) {
      return "|nil";
    } else {
      return low;
    }
  } else {
    const c0 = al_at(s, i);
    if (((c0 >= 48n) && (c0 <= 57n))) {
      return null;
    } else if ((c0 === 35n)) {
      return null;
    } else if (((c0 === 45n) &&
      (len_2 > 1n) &&
      al_truthy((() => {
        const c1 = al_at(s, al_wrap((i + 1n)));
        return (al_bool((c1 >= 48n)) && al_bool((c1 <= 57n)));
      })()))) {
      return null;
    } else if (((len_2 === 1n) && ((c0 === 46n) || (c0 === 95n)))) {
      return null;
    } else {
      const low = stringDowncase(al_sub(s, i, end));
      if (al_truthy(xarStrEq2(low, "nil", "t"))) {
        return null;
      } else {
        return low;
      }
    }
  }
}

/** Apply pending reader prefixes ('q, 'qq, 'uq) in source order to parent (fq, qq) -> (values nfq nqq) */
export function xarCsApplyPendingLoop(ops: unknown, fq: unknown, qq: unknown): unknown {
  if ((ops === null)) {
    return [fq, qq];
  } else {
    const op = head(ops);
    if ((fq > 0n)) {
      return [1n, qq];
    } else if (al_eq(op, sym("q"))) {
      return [1n, qq];
    } else if (al_eq(op, sym("qq"))) {
      return xarCsApplyPendingLoop(tail(ops), 0n, al_wrap((qq + 1n)));
    } else if (al_eq(op, sym("uq"))) {
      return xarCsApplyPendingLoop(tail(ops), 0n, ((qq > 0n) ? al_wrap((qq - 1n)) : 0n));
    } else {
      return xarCsApplyPendingLoop(tail(ops), fq, qq);
    }
  }
}

export function xarCsApplyPending(pending: unknown, fq: unknown, qq: unknown): unknown {
  if ((pending === null)) {
    return [fq, qq];
  } else {
    return xarCsApplyPendingLoop(reverse(pending), fq, qq);
  }
}

/**
 * Increment a parser-stack frame's element index and clear transient `ret-ty` state after consuming
 * one form, reusing the frame untouched once `expr` argument index >= 1 or in `raw` mode.
 */
export function xarCsBump(fr: unknown): unknown {
  const fk = al_at(fr, 0n);
  const fidx = al_at(fr, 1n);
  const ctx = al_at(fr, 5n);
  if (((ctx === null) && (al_eq(fk, sym("raw")) || (al_eq(fk, sym("expr")) && (fidx >= 1n))))) {
    return fr;
  } else {
    return [
      fk,
      al_wrap((fidx + 1n)),
      al_at(fr, 2n),
      al_at(fr, 3n),
      al_at(fr, 4n),
      (al_eq(ctx, sym("ret-ty")) ? null : ctx),
      al_at(fr, 6n)
    ];
  }
}

/**
 * Pop a completed S-expression frame in the source rewriter and propagate bound variables (`params`,
 * `bnds`, `pat`) into its parent.
 */
export function xarCsCloseFrame(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const fr = head(stk);
    const rem = tail(stk);
    if ((rem === null)) {
      return null;
    } else {
      const fk = al_at(fr, 0n);
      const par = head(rem);
      const pk = al_at(par, 0n);
      if ((al_eq(pk, sym("expr")) &&
        (al_at(par, 1n) >= 1n) &&
        (al_at(par, 5n) === null) &&
        (!(al_truthy(xarCsMSymIn(fk, params, paramPair, bnd, bnds, bndsStar, someBnds, pat, recField, recDef)))))) {
        return rem;
      } else {
        const fextra0 = al_at(fr, 4n);
        const fextra = (
          (al_eq(fk, sym("rec-field")) && stringp(al_at(fr, 5n)))
            ? mapPut(fextra0, al_at(fr, 5n), true)
            : fextra0
        );
        const pidx = al_wrap((al_at(par, 1n) + 1n));
        const pq = al_at(par, 2n);
        const pbound = al_at(par, 3n);
        const pextra = al_at(par, 4n);
        const pctx = (al_eq(al_at(par, 5n), sym("ret-ty")) ? null : ((al_eq(pk, sym("rec-field")) && al_eq(fk, sym("pat"))) ? null : ((al_eq(pk, sym("let-adt")) &&
          al_eq(fk, sym("bnds-star")) &&
          al_eq(al_at(fr, 5n), sym("atom-pair"))) ? sym("need-bnds") : ((al_eq(pk, sym("let-adt")) && al_eq(fk, sym("bnds-star"))) ? null : al_at(par, 5n)))));
        const pqq = al_at(par, 6n);
        const nb = ((al_eq(fk, sym("params")) && (!(al_eq(pk, sym("bind"))))) ? fextra : ((al_eq(fk, sym("bnd")) && al_truthy(xarCsMSymIn(pk, bndsStar, someBnds))) ? fextra : ((al_eq(fk, sym("bnds-star")) &&
          al_eq(pk, sym("let-adt")) &&
          al_eq(al_at(fr, 5n), sym("atom-pair"))) ? pbound : ((al_truthy(xarCsMSymIn(fk, bnds, bndsStar)) &&
          al_truthy(xarCsMSymIn(pk, let_, parLet, letStar, letAdt, doWith))) ? fextra : ((al_eq(fk, sym("pat")) && al_eq(pk, sym("match-cl"))) ? fextra : pbound)))));
        const ne = ((al_eq(fk, sym("params")) && al_eq(pk, sym("bind"))) ? fextra : ((al_eq(fk, sym("param-pair")) && al_truthy(xarCsMSymIn(pk, params, bnd))) ? fextra : ((al_eq(fk, sym("bnd")) && al_truthy(xarCsMSymIn(pk, bnds, bndsStar, someBnds))) ? fextra : ((al_eq(fk, sym("some-bnds")) && al_truthy(xarCsMSymIn(pk, ifSome, whenSome))) ? fextra : ((al_eq(fk, sym("pat")) && al_truthy(xarCsMSymIn(pk, pat, recField, ifMatch, whenMatch))) ? fextra : (((al_eq(fk, sym("rec-field")) || al_eq(fk, sym("rec-def"))) && al_eq(pk, sym("pat"))) ? fextra : pextra))))));
        return cons([pk, pidx, pq, nb, ne, pctx, pqq], tail(rem));
      }
    }
  }
}

/**
 * Push a context-typed frame (`expr`, `params`, `bnds`, `pat`, `raw`, etc.) on `(` to track lexical
 * scope and quote nesting.
 */
export function xarCsPushOpen(stk: unknown, pending: unknown): unknown {
  if ((stk === null)) {
    const [nfq, nqq] = xarCsApplyPending(pending, 0n, 0n);
    return cons([((nfq > 0n) ? sym("raw") : sym("expr")), 0n, nfq, new Map(), null, null, nqq], null);
  } else {
    const fr = head(stk);
    const fk = al_at(fr, 0n);
    const fidx = al_at(fr, 1n);
    const fq = al_at(fr, 2n);
    const fbound = al_at(fr, 3n);
    const fextra = al_at(fr, 4n);
    const fctx = al_at(fr, 5n);
    const fqq = al_at(fr, 6n);
    const [nfq, nqq] = xarCsApplyPending(pending, fq, fqq);
    const child = (((!(pending === null)) && (nfq > 0n)) ? [sym("raw"), 0n, 1n, fbound, null, null, 0n] : (((pending === null) && al_eq(fk, sym("params"))) ? [sym("param-pair"), 0n, 1n, fbound, fextra, null, 0n] : (((pending === null) && (al_eq(fk, sym("bnds")) || al_eq(fk, sym("bnds-star")))) ? [sym("bnd"), 0n, 0n, fbound, fextra, null, 0n] : (((pending === null) && al_eq(fk, sym("some-bnds")) && (!(al_eq(fctx, sym("single"))))) ? [sym("bnd"), 0n, 0n, fbound, fextra, null, 0n] : (((pending === null) && al_eq(fk, sym("bnd")) && (fidx === 0n)) ? [sym("param-pair"), 0n, 1n, fbound, fextra, null, 0n] : (((pending === null) && al_eq(fk, sym("pat")) && al_eq(fctx, sym("rec-pat")) && (fidx >= 1n)) ? [sym("rec-field"), 0n, 1n, fbound, fextra, null, 0n] : (((pending === null) &&
      al_eq(fk, sym("rec-field")) &&
      ((fidx === 1n) || ((fidx === 2n) && al_eq(fctx, sym("opt"))))) ? [sym("pat"), 0n, 1n, fbound, fextra, null, 0n] : (((pending === null) &&
      al_eq(fk, sym("pat")) &&
      (!(al_eq(fctx, sym("no-bind")))) &&
      (fidx >= 1n)) ? [sym("pat"), 0n, 1n, fbound, fextra, null, 0n] : ((nfq > 0n) ? [sym("raw"), 0n, 1n, fbound, null, null, 0n] : ((nqq > 0n) ? [sym("expr"), 0n, 0n, fbound, null, null, nqq] : ((al_eq(fk, sym("defun")) && (fidx === 1n)) ? [sym("raw"), 0n, 1n, fbound, null, null, 0n] : ((al_eq(fk, sym("pack-dyn")) && (fidx === 1n)) ? [sym("raw"), 0n, 1n, fbound, null, null, 0n] : (((al_eq(fk, sym("defun")) && (fidx === 2n)) ||
      (al_eq(fk, sym("lambda")) && (fidx === 1n)) ||
      (al_eq(fk, sym("bind")) && (fidx === 1n))) ? [sym("params"), 0n, 1n, fbound, fbound, null, 0n] : (((al_eq(fk, sym("defun")) || al_eq(fk, sym("lambda"))) && al_eq(fctx, sym("ret-ty"))) ? [sym("raw"), 0n, 1n, fbound, null, null, 0n] : (((al_eq(fk, sym("let")) || al_eq(fk, sym("par-let"))) && (fidx === 1n)) ? [sym("bnds"), 0n, 1n, fbound, fbound, null, 0n] : ((al_eq(fk, sym("let*")) && (fidx === 1n)) ? [sym("bnds-star"), 0n, 1n, fbound, fbound, null, 0n] : ((al_eq(fk, sym("let-adt")) && ((fidx === 1n) || al_eq(fctx, sym("need-bnds")))) ? [sym("bnds-star"), 0n, 1n, fbound, fbound, null, 0n] : ((al_eq(fk, sym("do-with")) && (fidx === 2n)) ? [sym("bnds-star"), 0n, 1n, fbound, fbound, null, 0n] : (((al_eq(fk, sym("if-some")) || al_eq(fk, sym("when-some"))) && (fidx === 1n)) ? [sym("some-bnds"), 0n, 0n, fbound, fbound, null, 0n] : (((al_eq(fk, sym("if-match")) || al_eq(fk, sym("when-match"))) && (fidx === 1n)) ? [sym("pat"), 0n, 1n, fbound, fbound, null, 0n] : ((al_eq(fk, sym("case")) && (fidx >= 2n)) ? [sym("case-cl"), 0n, 0n, fbound, null, null, 0n] : ((al_eq(fk, sym("case-cl")) && (fidx === 0n)) ? [sym("raw"), 0n, 1n, fbound, null, null, 0n] : ((al_eq(fk, sym("match")) && (fidx >= 2n)) ? [sym("match-cl"), 0n, 0n, fbound, null, null, 0n] : ((al_eq(fk, sym("recv-match")) && (fidx >= 1n)) ? [sym("match-cl"), 0n, 0n, fbound, null, null, 0n] : ((al_eq(fk, sym("match-cl")) && (fidx === 0n)) ? [sym("pat"), 0n, 1n, fbound, fbound, null, 0n] : (() => {
      const ebound = (
        ((al_eq(fk, sym("bind")) && (fidx >= 3n)) ||
          (al_eq(fk, sym("if-some")) && (fidx === 2n)) ||
          (al_eq(fk, sym("when-some")) && (fidx >= 2n)) ||
          (al_eq(fk, sym("if-match")) && (fidx === 3n)) ||
          (al_eq(fk, sym("when-match")) && (fidx >= 3n)))
          ? fextra
          : fbound
      );
      return [sym("expr"), 0n, 0n, ebound, null, null, 0n];
    })())))))))))))))))))))))))));
    return cons(child, stk);
  }
}

/** Update a `pat` or `rec-field` frame on one raw atom token (handling `:opt`, `:default`, and record field puns). */
// local
function xarCsStepPatFrame(src: unknown, i: unknown, end: unknown, fr: unknown): unknown {
  const fk = al_at(fr, 0n);
  const fidx = al_at(fr, 1n);
  const fq = al_at(fr, 2n);
  const fbound = al_at(fr, 3n);
  const fextra = al_at(fr, 4n);
  const fctx = al_at(fr, 5n);
  const fqq = al_at(fr, 6n);
  if (al_eq(fk, sym("rec-field"))) {
    if ((fidx === 0n)) {
      const hn = xarCsDecodeSym(src, i, end);
      const pun0 = (
        ((al_len(hn) > 1n) &&
          (al_at(hn, 0n) === 58n) &&
          (!(al_equal(hn, ":default"))) &&
          (!(al_equal(hn, ":opt"))))
          ? al_sub(hn, 1n, al_len(hn))
          : null
      );
      const pun = (
        ((pun0 === null) || al_equal(pun0, "_") || al_equal(pun0, "t") || al_equal(pun0, "nil"))
          ? null
          : pun0
      );
      return [fk, 1n, fq, fbound, fextra, pun, fqq];
    } else if (((fidx === 1n) && al_equal(xarCsDecodeSym(src, i, end), ":default"))) {
      return [sym("rec-def"), 2n, 0n, fbound, (stringp(fctx) ? mapPut(fextra, fctx, true) : fextra), null, 0n];
    } else if (((fidx === 1n) && al_equal(xarCsDecodeSym(src, i, end), ":opt"))) {
      return [fk, 2n, fq, fbound, fextra, sym("opt"), fqq];
    } else if ((fidx === 1n)) {
      const nm = xarCsBindableSym(src, i, end);
      return [fk, 2n, fq, fbound, ((nm === null) ? fextra : mapPut(fextra, nm, true)), null, fqq];
    } else if (((fidx === 2n) && al_eq(fctx, sym("opt")))) {
      const nm = xarCsBindableSym(src, i, end);
      return [sym("rec-def"), 3n, 0n, fbound, ((nm === null) ? fextra : mapPut(fextra, nm, true)), null, 0n];
    } else if (((fidx === 2n) && al_equal(xarCsDecodeSym(src, i, end), ":default"))) {
      return [sym("rec-def"), 3n, 0n, fbound, fextra, null, 0n];
    } else {
      return xarCsBump(fr);
    }
  } else if ((fidx === 0n)) {
    const hn = xarCsDecodeSym(src, i, end);
    const nctx = ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit") || al_equal(hn, ":after")) ? sym("no-bind") : (al_equal(hn, "record") ? sym("rec-pat") : fctx));
    return [fk, 1n, fq, fbound, fextra, nctx, fqq];
  } else if ((!(al_eq(fctx, sym("no-bind"))))) {
    const nm = xarCsBindableSym(src, i, end);
    if (((nm === null) || (al_eq(fctx, sym("rec-pat")) && al_equal(nm, "&open")))) {
      return xarCsBump(fr);
    } else {
      return [fk, al_wrap((fidx + 1n)), fq, fbound, mapPut(fextra, nm, true), fctx, fqq];
    }
  } else {
    return xarCsBump(fr);
  }
}

/** Flush the unmodified raw-source slice up to the current token and append its canonical replacement. */
export function xarCsEmit(src: unknown, spanStart: unknown, i: unknown, rep: unknown, out: unknown): unknown {
  const out1 = ((spanStart < i) ? cons(al_sub(src, spanStart, i), out) : out);
  return cons(rep, out1);
}

/**
 * Process one raw atom token: update binding frames, track `->` return types, and rewrite unshadowed
 * aliases (`defun`, `mv-let`, `string-append`, etc.).
 */
export function xarCsHandleAtom(src: unknown, i: unknown, end: unknown, n: unknown, topfns: unknown, stk: unknown, pending: unknown, spanStart: unknown, out: unknown): unknown {
  if ((stk === null)) {
    return [null, spanStart, out];
  } else {
    const fr = head(stk);
    const fk = al_at(fr, 0n);
    const fidx = al_at(fr, 1n);
    const fq = al_at(fr, 2n);
    const fqq = al_at(fr, 6n);
    if (((pending === null) && al_eq(fk, sym("expr")) && (fidx >= 1n) && (fq === 0n) && (fqq === 0n))) {
      return [stk, spanStart, out];
    } else {
      const rem = tail(stk);
      const fbound = al_at(fr, 3n);
      const fextra = al_at(fr, 4n);
      const fctx = al_at(fr, 5n);
      const [afq, aqq] = xarCsApplyPending(pending, fq, fqq);
      if ((!(pending === null))) {
        return [cons(xarCsBump(fr), rem), spanStart, out];
      } else if ((afq > 0n)) {
        if ((al_eq(fk, sym("params")) || (al_eq(fk, sym("param-pair")) && (fidx === 0n)))) {
          const nm = xarCsBindableSym(src, i, end);
          if ((nm === null)) {
            return [cons(xarCsBump(fr), rem), spanStart, out];
          } else {
            return [cons([fk, al_wrap((fidx + 1n)), fq, fbound, mapPut(fextra, nm, true), fctx, fqq], rem), spanStart, out];
          }
        } else if ((al_eq(fk, sym("bnds")) || al_eq(fk, sym("bnds-star")))) {
          const nm = xarCsBindableSym(src, i, end);
          if ((nm === null)) {
            return [cons(xarCsBump(fr), rem), spanStart, out];
          } else {
            const nextra = mapPut(fextra, nm, true);
            const nbound = (al_eq(fk, sym("bnds-star")) ? nextra : fbound);
            return [cons([fk, al_wrap((fidx + 1n)), fq, nbound, nextra, sym("atom-pair"), fqq], rem), spanStart, out];
          }
        } else if ((al_eq(fk, sym("pat")) || al_eq(fk, sym("rec-field")))) {
          return [cons(xarCsStepPatFrame(src, i, end, fr), rem), spanStart, out];
        } else {
          return [cons(xarCsBump(fr), rem), spanStart, out];
        }
      } else if ((aqq > 0n)) {
        if ((al_eq(fk, sym("expr")) && (fidx === 0n))) {
          const hn = xarCsDecodeSym(src, i, end);
          if (al_equal(hn, "quasiquote")) {
            return [cons([sym("qq"), 1n, 0n, fbound, fextra, null, al_wrap((fqq + 1n))], rem), spanStart, out];
          } else if ((al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing"))) {
            return [cons([sym("uq"), 1n, 0n, fbound, fextra, null, al_wrap((fqq - 1n))], rem), spanStart, out];
          } else {
            return [cons(xarCsBump(fr), rem), spanStart, out];
          }
        } else {
          return [cons(xarCsBump(fr), rem), spanStart, out];
        }
      } else if (((al_eq(fk, sym("bnd")) || al_eq(fk, sym("some-bnds"))) && (fidx === 0n))) {
        const nm = xarCsBindableSym(src, i, end);
        const nctx = (al_eq(fk, sym("some-bnds")) ? sym("single") : fctx);
        if ((nm === null)) {
          return [cons([fk, 1n, 0n, fbound, fextra, nctx, 0n], rem), spanStart, out];
        } else {
          return [cons([fk, 1n, 0n, fbound, mapPut(fextra, nm, true), nctx, 0n], rem), spanStart, out];
        }
      } else if (((al_eq(fk, sym("if-match")) || al_eq(fk, sym("when-match"))) && (fidx === 1n))) {
        const nm = xarCsBindableSym(src, i, end);
        if ((nm === null)) {
          return [cons(xarCsBump(fr), rem), spanStart, out];
        } else {
          return [cons([fk, 2n, 0n, fbound, mapPut(fextra, nm, true), fctx, 0n], rem), spanStart, out];
        }
      } else if ((al_eq(fk, sym("match-cl")) && (fidx === 0n))) {
        const nm = xarCsBindableSym(src, i, end);
        if ((nm === null)) {
          return [cons(xarCsBump(fr), rem), spanStart, out];
        } else {
          return [cons([fk, 1n, 0n, mapPut(fbound, nm, true), fextra, fctx, 0n], rem), spanStart, out];
        }
      } else if ((al_eq(fk, sym("as-arrow")) && (fidx === 2n))) {
        const nm = xarCsBindableSym(src, i, end);
        if ((nm === null)) {
          return [cons(xarCsBump(fr), rem), spanStart, out];
        } else {
          return [cons([fk, 3n, 0n, mapPut(fbound, nm, true), fextra, fctx, 0n], rem), spanStart, out];
        }
      } else if ((al_eq(fk, sym("case-cl")) && (fidx === 0n))) {
        return [cons(xarCsBump(fr), rem), spanStart, out];
      } else if (((al_eq(fk, sym("defun")) || al_eq(fk, sym("lambda"))) && al_eq(fctx, sym("ret-ty")))) {
        return [cons([fk, al_wrap((fidx + 1n)), 0n, fbound, fextra, null, 0n], rem), spanStart, out];
      } else if (((al_eq(fk, sym("defun")) || al_eq(fk, sym("lambda"))) &&
        (fidx === (al_eq(fk, sym("defun")) ? 3n : 2n)))) {
        if (al_equal(xarCsDecodeSym(src, i, end), "->")) {
          return [cons([fk, al_wrap((fidx + 1n)), 0n, fbound, fextra, sym("ret-ty"), 0n], rem), spanStart, out];
        } else {
          return [cons(xarCsBump(fr), rem), spanStart, out];
        }
      } else if ((al_eq(fk, sym("expr")) && (fidx === 0n))) {
        const hn = xarCsDecodeSym(src, i, end);
        const bhn = xarCompactBaseName(hn);
        const isBar = xarCsBarTokP(src, i, end);
        if (al_truthy(xarPjtrMStrIn(hn, "quote", "export", "import", ":type"))) {
          return [cons([fk, 1n, 1n, fbound, fextra, null, 0n], rem), spanStart, out];
        } else if (al_equal(hn, "pack-dyn")) {
          return [cons([sym("pack-dyn"), 1n, 0n, fbound, fextra, null, 0n], rem), spanStart, out];
        } else if (al_equal(hn, "quasiquote")) {
          return [cons([sym("qq"), 1n, 0n, fbound, fextra, null, 1n], rem), spanStart, out];
        } else if (al_equal(hn, "make-map")) {
          const nfr = [sym("expr"), 1n, 0n, fbound, fextra, null, 0n];
          if (((!al_truthy(isBar)) &&
            (!fbound.has("make-map")) &&
            (!topfns.has("make-map")) &&
            (!fbound.has("map")) &&
            (!topfns.has("map")) &&
            al_truthy((() => {
              const nxt = xarSkipWs(src, end, n);
              return (al_bool((nxt < n)) && al_bool((al_at(src, nxt) === 41n)));
            })()))) {
            return [cons(nfr, rem), end, xarCsEmit(src, spanStart, i, "map", out)];
          } else {
            return [cons(nfr, rem), spanStart, out];
          }
        } else if ((al_truthy(xarPjtrMStrIn(
            hn,
            "defun",
            "def",
            "defun-local",
            "def-",
            "defmacro",
            "lambda",
            "let",
            "par-let",
            "let*",
            "mv-let",
            "bind",
            "if-some",
            "when-some",
            "if-match",
            "when-match",
            "case",
            "match",
            "recv-match",
            "defstruct",
            "struct",
            "data",
            "type"
          )) ||
          al_truthy(xarPjtrMStrIn(
            bhn,
            "if-let",
            "when-let",
            "let-ok",
            "and-let*",
            "let-some",
            "let-result",
            "do-with",
            "as->"
          )))) {
          const nfr = xarPjtrMStrCase(
            bhn,
            "if-let"("if-some")([sym("if-some"), 1n, 0n, fbound, fbound, null, 0n]),
            "when-let"("when-some")([sym("when-some"), 1n, 0n, fbound, fbound, null, 0n]),
            ("let*"("let-ok", "and-let*"))([sym("let*"), 1n, 0n, fbound, fextra, null, 0n]),
            "let-some"("let-result")([sym("let-adt"), 1n, 0n, fbound, fextra, null, 0n]),
            "do-with"([sym("do-with"), 1n, 0n, fbound, fextra, null, 0n]),
            "as->"([sym("as-arrow"), 1n, 0n, fbound, fextra, null, 0n]),
            else_(
              xarPjtrMStrCase(
                hn,
                ("defun"("def", "defun-local", "def-", "defmacro"))([sym("defun"), 1n, 0n, fbound, fextra, null, 0n]),
                "lambda"([sym("lambda"), 1n, 0n, fbound, fextra, null, 0n]),
                "let"([sym("let"), 1n, 0n, fbound, fextra, null, 0n]),
                "par-let"([sym("par-let"), 1n, 0n, fbound, fextra, null, 0n]),
                "mv-let"("bind")([sym("bind"), 1n, 0n, fbound, fbound, null, 0n]),
                "if-match"([sym("if-match"), 1n, 0n, fbound, fbound, null, 0n]),
                "when-match"([sym("when-match"), 1n, 0n, fbound, fbound, null, 0n]),
                "case"([sym("case"), 1n, 0n, fbound, fextra, null, 0n]),
                "match"([sym("match"), 1n, 0n, fbound, fextra, null, 0n]),
                "recv-match"([sym("recv-match"), 1n, 0n, fbound, fextra, null, 0n]),
                else_([sym("struct"), 1n, 1n, fbound, fextra, null, 0n])
              )
            )
          );
          const rep = (
            al_truthy(isBar)
              ? null
              : xarPjtrMStrCase(
                hn,
                "defun"("def"),
                "defun-local"("def-"),
                "mv-let"("bind"),
                "defstruct"("struct"),
                else_(null)
              )
          );
          if ((rep === null)) {
            return [cons(nfr, rem), spanStart, out];
          } else {
            return [cons(nfr, rem), end, xarCsEmit(src, spanStart, i, rep, out)];
          }
        } else {
          const nfr = [sym("expr"), 1n, 0n, fbound, fextra, null, 0n];
          const rep = (al_truthy(isBar) ? null : xarCsRenameBuiltin(hn));
          if (((!(rep === null)) &&
            (!fbound.has(hn)) &&
            (!topfns.has(hn)) &&
            (!fbound.has(rep)) &&
            (!topfns.has(rep)))) {
            return [cons(nfr, rem), end, xarCsEmit(src, spanStart, i, rep, out)];
          } else {
            return [cons(nfr, rem), spanStart, out];
          }
        }
      } else {
        return [cons(xarCsBump(fr), rem), spanStart, out];
      }
    }
  }
}

/**
 * Single-pass streaming source rewriter preserving comments, whitespace, and indentation while
 * canonicalizing exact aliases and optionally emitting `; Alien:` annotations before top-level forms.
 */
export function xarCsLoopAnn(src: unknown, idx: unknown, n: unknown, topfns: unknown, stk: unknown, pending: unknown, spanStart: unknown, out: unknown, annotate: unknown, remForms: unknown): unknown {
  const i = xarSkipWs(src, idx, n);
  if ((i >= n)) {
    const finalOut = ((spanStart < n) ? cons(al_sub(src, spanStart, n), out) : out);
    return bytesConcat(reverse(finalOut));
  } else {
    const cc = al_at(src, i);
    const needAnn = (
      al_truthy(annotate)
        ? (
          al_bool((stk === null)) &&
          (al_bool((pending === null)) && (pairp(remForms) && al_bool((!(cc === 41n)))))
        )
        : null
    );
    const out0 = (
      al_truthy(needAnn)
        ? xarCsEmit(src, spanStart, i, xarAnnotateLine(head(remForms), "compact"), out)
        : out
    );
    const span0 = (al_truthy(needAnn) ? i : spanStart);
    const rem0 = (al_truthy(needAnn) ? tail(remForms) : remForms);
    if ((cc === 39n)) {
      return xarCsLoopAnn(src, al_wrap((i + 1n)), n, topfns, stk, cons(sym("q"), pending), span0, out0, annotate, rem0);
    } else if ((cc === 96n)) {
      return xarCsLoopAnn(src, al_wrap((i + 1n)), n, topfns, stk, cons(sym("qq"), pending), span0, out0, annotate, rem0);
    } else if ((cc === 44n)) {
      const nxt = (
        ((al_wrap((i + 1n)) < n) && (al_at(src, al_wrap((i + 1n))) === 64n))
          ? al_wrap((i + 2n))
          : al_wrap((i + 1n))
      );
      return xarCsLoopAnn(src, nxt, n, topfns, stk, cons(sym("uq"), pending), span0, out0, annotate, rem0);
    } else if ((cc === 40n)) {
      return xarCsLoopAnn(src, al_wrap((i + 1n)), n, topfns, xarCsPushOpen(stk, pending), null, span0, out0, annotate, rem0);
    } else if (((cc === 35n) && (al_wrap((i + 1n)) < n) && (al_at(src, al_wrap((i + 1n))) === 40n))) {
      const b = ((stk === null) ? new Map() : al_at(head(stk), 3n));
      return xarCsLoopAnn(src, al_wrap((i + 2n)), n, topfns, cons([sym("raw"), 0n, 1n, b, null, null, 0n], stk), null, span0, out0, annotate, rem0);
    } else if ((cc === 41n)) {
      return xarCsLoopAnn(src, al_wrap((i + 1n)), n, topfns, xarCsCloseFrame(stk), null, span0, out0, annotate, rem0);
    } else if ((cc === 34n)) {
      const nidx = xarCsSkipStr(src, al_wrap((i + 1n)), n);
      const nstk = ((stk === null) ? null : cons(xarCsBump(head(stk)), tail(stk)));
      return xarCsLoopAnn(src, nidx, n, topfns, nstk, null, span0, out0, annotate, rem0);
    } else {
      const end = xarAtomEnd(src, i, n, al_wrap((i + 1n)));
      const [nstk, nspan, nout] = xarCsHandleAtom(src, i, end, n, topfns, stk, pending, span0, out0);
      return xarCsLoopAnn(src, end, n, topfns, nstk, null, nspan, nout, annotate, rem0);
    }
  }
}

/**
 * Entry point rewriting raw Alien source text in place with lexical-scope-aware compact alias
 * canonicalization and optional `; Alien:` top-level form annotations.
 */
export function xarCompactSrcRewriteOpts(src: unknown, forms: unknown, annotate: unknown): unknown {
  const n = al_len(src);
  return xarCsLoopAnn(src, xarSkipShebang(src, n), n, xarCsCollectTopfns(forms), null, null, 0n, null, annotate, forms);
}

/**
 * Entry point rewriting raw Alien source text in place with lexical-scope-aware compact alias
 * canonicalization.
 */
export function xarCompactSrcRewrite(src: unknown, forms: unknown): unknown {
  return xarCompactSrcRewriteOpts(src, forms, null);
}

/**
 * Render compact Alien by preserving original layout/comments via `xar-compact-src-rewrite-opts`
 * inside a temporary arena, honoring `--annotate`.
 */
export function xarRenderCompactSrc(src: unknown, forms: unknown, opts: unknown): unknown {
  const annotate = ((!(opts === null)) ? (opts.get("annotate") ?? null) : null);
  const r = (() => {
    const stats = xarPrescan(forms);
    const out = xarCompactSrcRewriteOpts(src, forms, annotate);
    return [out, al_at(stats, 0n), al_at(stats, 1n), al_at(stats, 2n), xarCountLines(out)];
  })();
  return [al_at(r, 0n), al_at(r, 1n), al_at(r, 2n), al_at(r, 3n), al_at(r, 4n)];
}

/** Collects every declared ADT variant name (lowercased), descending into module bodies. */
export function xarMnormVariants(forms: unknown, acc: unknown): unknown {
  if ((!pairp(forms))) {
    return acc;
  } else if ((pairp(head(forms)) && symbolp(head(head(forms))) && al_truthy(xarProperListP(head(forms))))) {
    const f = head(forms);
    const hn = stringDowncase(al_str(head(f)));
    return xarMnormVariants(tail(forms), ((al_equal(hn, "data") && pairp(tail(f))) ? xarMnormVariantNames(tail(tail(f)), acc) : ((al_equal(hn, "module") && pairp(tail(f))) ? xarMnormVariants(tail(tail(f)), acc) : acc)));
  } else {
    return xarMnormVariants(tail(forms), acc);
  }
}

/** Adds the names of a `data` form's variant specs (bare symbols or `(Name fields...)`). */
export function xarMnormVariantNames(vs: unknown, acc: unknown): unknown {
  if ((!pairp(vs))) {
    return acc;
  } else if ((symbolp(head(vs)) && (!(head(vs) === null)))) {
    return xarMnormVariantNames(tail(vs), mapPut(acc, stringDowncase(al_str(head(vs))), true));
  } else if ((pairp(head(vs)) && symbolp(head(head(vs))) && (!(head(head(vs)) === null)))) {
    return xarMnormVariantNames(tail(vs), mapPut(acc, stringDowncase(al_str(head(head(vs)))), true));
  } else {
    return xarMnormVariantNames(tail(vs), acc);
  }
}

/** Collects the variables one `or` alternative binds (a nested `or` contributes its first alternative). */
export function xarMnormAltVars(pat: unknown, vars: unknown, acc: unknown): unknown {
  if (((pat === null) || al_eq(pat, true) || numberp(pat) || f64p(pat) || stringp(pat))) {
    return acc;
  } else if (symbolp(pat)) {
    const nm = stringDowncase(al_str(pat));
    if ((al_equal(nm, "_") ||
      al_equal(nm, "nil") ||
      al_equal(nm, "t") ||
      vars.has(nm) ||
      (stringFind(nm, "/", 0n) >= 0n))) {
      return acc;
    } else {
      return mapPut(acc, nm, true);
    }
  } else if ((pairp(pat) && al_truthy(xarProperListP(pat)) && symbolp(head(pat)))) {
    if ((al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("__xa_vec_lit")))) {
      return acc;
    } else if (al_eq(head(pat), sym("or"))) {
      if (pairp(tail(pat))) {
        return xarMnormAltVars(head(tail(pat)), vars, acc);
      } else {
        return acc;
      }
    } else {
      return xarMnormAltVarsList(tail(pat), vars, acc);
    }
  } else {
    return acc;
  }
}

/** Folds `xar-mnorm-alt-vars` over the sub-patterns of a compound pattern. */
export function xarMnormAltVarsList(pats: unknown, vars: unknown, acc: unknown): unknown {
  if (pairp(pats)) {
    return xarMnormAltVarsList(tail(pats), vars, xarMnormAltVars(head(pats), vars, acc));
  } else {
    return acc;
  }
}

/** Raises the compiler's error for an empty `or` or for `or` alternatives binding different variables, at any depth. */
export function xarMnormCheckPat(pat: unknown, vars: unknown): unknown {
  if ((!(pairp(pat) && al_truthy(xarProperListP(pat)) && symbolp(head(pat))))) {
    return true;
  } else if ((al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("__xa_vec_lit")))) {
    return true;
  } else if (al_eq(head(pat), sym("or"))) {
    if ((tail(pat) === null)) {
      throw new Error("Match error: invalid or-pattern");
    } else {
      const ref = xarMnormAltVars(head(tail(pat)), vars, new Map());
      xarMnormCheckAlts(tail(tail(pat)), vars, ref);
      return xarMnormCheckPats(tail(pat), vars);
    }
  } else {
    return xarMnormCheckPats(tail(pat), vars);
  }
}

/** Checks every sub-pattern of a compound pattern. */
export function xarMnormCheckPats(pats: unknown, vars: unknown): unknown {
  if (pairp(pats)) {
    xarMnormCheckPat(head(pats), vars);
    return xarMnormCheckPats(tail(pats), vars);
  } else {
    return true;
  }
}

/** Compares each remaining `or` alternative's bound-variable set with the first alternative's. */
export function xarMnormCheckAlts(alts: unknown, vars: unknown, ref: unknown): unknown {
  if ((alts === null)) {
    return true;
  } else {
    const vs = xarMnormAltVars(head(alts), vars, new Map());
    if (((al_len(vs) === al_len(ref)) && al_truthy(xarMapSameKeysLoop(mapKeys(vs), ref)))) {
      return xarMnormCheckAlts(tail(alts), vars, ref);
    } else {
      throw new Error("Match error: or-pattern alternatives must bind identical variables");
    }
  }
}

/** Returns the ADT constructor an alternative requires (a declared variant name), or nil. */
export function xarMnormCtor(pat: unknown, vars: unknown): unknown {
  if ((symbolp(pat) && (!(pat === null)) && vars.has(stringDowncase(al_str(pat))))) {
    return stringDowncase(al_str(pat));
  } else if ((pairp(pat) &&
    symbolp(head(pat)) &&
    (!(head(pat) === null)) &&
    vars.has(stringDowncase(al_str(head(pat)))))) {
    return stringDowncase(al_str(head(pat)));
  } else {
    return null;
  }
}

/**
 * Proves two patterns can never match the same value (different constructors, literals or vector arities at some
 * common position); nil means they may overlap.
 */
export function xarMnormDisjointP(p1: unknown, p2: unknown, vars: unknown): unknown {
  const c1 = xarMnormCtor(p1, vars);
  const c2 = xarMnormCtor(p2, vars);
  if (((!(c1 === null)) && (!(c2 === null)))) {
    if (al_equal(c1, c2)) {
      return (pairp(p1) ? (pairp(p2) ? xarMnormDisjointListP(tail(p1), tail(p2), vars) : null) : null);
    } else {
      return true;
    }
  } else if ((numberp(p1) && numberp(p2))) {
    return al_bool((!(al_equal(p1, p2))));
  } else if ((stringp(p1) && stringp(p2))) {
    return al_bool((!(al_equal(p1, p2))));
  } else if ((((p1 === null) && al_eq(p2, true)) || (al_eq(p1, true) && (p2 === null)))) {
    return true;
  } else if ((pairp(p1) &&
    pairp(p2) &&
    al_eq(head(p1), sym("cons")) &&
    al_eq(head(p2), sym("cons")) &&
    (xarProperListLen(p1) === 3n) &&
    (xarProperListLen(p2) === 3n))) {
    return xarMnormDisjointListP(tail(p1), tail(p2), vars);
  } else if ((pairp(p1) &&
    pairp(p2) &&
    al_eq(head(p1), sym("vec")) &&
    al_eq(head(p2), sym("vec")) &&
    al_truthy(xarProperListP(p1)) &&
    al_truthy(xarProperListP(p2)))) {
    if ((xarProperListLen(p1) === xarProperListLen(p2))) {
      return xarMnormDisjointListP(tail(p1), tail(p2), vars);
    } else {
      return true;
    }
  } else if ((pairp(p1) &&
    pairp(p2) &&
    al_eq(head(p1), sym("list")) &&
    al_eq(head(p2), sym("list")) &&
    al_truthy(xarProperListP(p1)) &&
    al_truthy(xarProperListP(p2)))) {
    if ((xarProperListLen(p1) === xarProperListLen(p2))) {
      return xarMnormDisjointListP(tail(p1), tail(p2), vars);
    } else {
      return true;
    }
  } else if (((al_truthy(xarMnormSeqKindP(p1, sym("list"))) && al_truthy(xarMnormSeqKindP(p2, sym("vec")))) ||
    (al_truthy(xarMnormSeqKindP(p1, sym("vec"))) && al_truthy(xarMnormSeqKindP(p2, sym("list")))))) {
    return true;
  } else {
    return null;
  }
}

/** Classifies a pattern as matching only lists (`cons`/`list`) or only vectors (`vec`), so the two never overlap. */
export function xarMnormSeqKindP(p: unknown, kind: unknown): unknown {
  return (
    pairp(p)
      ? (
        symbolp(head(p))
          ? (
            al_eq(kind, sym("vec"))
              ? al_eq(head(p), sym("vec"))
              : (al_eq(head(p), sym("cons")) || al_eq(head(p), sym("list")))
          )
          : null
      )
      : null
  );
}

/** Tests whether some pair of corresponding sub-patterns is disjoint. */
export function xarMnormDisjointListP(ps1: unknown, ps2: unknown, vars: unknown): unknown {
  if (((!pairp(ps1)) || (!pairp(ps2)))) {
    return null;
  } else if (al_truthy(xarMnormDisjointP(head(ps1), head(ps2), vars))) {
    return true;
  } else {
    return xarMnormDisjointListP(tail(ps1), tail(ps2), vars);
  }
}

/** Tests whether the alternatives of an `or` pattern are pairwise disjoint. */
export function xarMnormAltsDisjointP(alts: unknown, vars: unknown): unknown {
  if ((alts === null)) {
    return true;
  } else if (al_truthy(xarMnormDisjointAllP(head(alts), tail(alts), vars))) {
    return xarMnormAltsDisjointP(tail(alts), vars);
  } else {
    return null;
  }
}

/** Tests whether an alternative is disjoint from every alternative in a list. */
export function xarMnormDisjointAllP(p: unknown, ps: unknown, vars: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if (al_truthy(xarMnormDisjointP(p, head(ps), vars))) {
    return xarMnormDisjointAllP(p, tail(ps), vars);
  } else {
    return null;
  }
}

/**
 * Finds a variable-binding `or` the target cannot render faithfully: a guarded overlapping one in
 * Rust/Erlang (they re-run the guard per alternative, while Alien runs it only on the first match).
 */
export function xarMnormBadOrP(pat: unknown, vars: unknown, lang: unknown, hasg: unknown): unknown {
  if ((!(pairp(pat) && al_truthy(xarProperListP(pat)) && symbolp(head(pat))))) {
    return null;
  } else if ((al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("__xa_vec_lit")))) {
    return null;
  } else if ((al_eq(head(pat), sym("or")) &&
    (al_len(xarMnormAltVars(pat, vars, new Map())) > 0n) &&
    al_truthy(hasg) &&
    (al_equal(lang, "rust") || al_equal(lang, "erl")) &&
    (!(al_truthy(xarMnormAltsDisjointP(tail(pat), vars)))))) {
    return true;
  } else {
    return xarMnormBadOrListP(tail(pat), vars, lang, hasg);
  }
}

/** Tests whether any sub-pattern contains an unsupported binding `or`. */
export function xarMnormBadOrListP(pats: unknown, vars: unknown, lang: unknown, hasg: unknown): unknown {
  if ((!pairp(pats))) {
    return null;
  } else if (al_truthy(xarMnormBadOrP(head(pats), vars, lang, hasg))) {
    return true;
  } else {
    return xarMnormBadOrListP(tail(pats), vars, lang, hasg);
  }
}

/** Normalizes and validates the clause patterns of a `match`/`recv-match` clause list (`:after` arms kept). */
export function xarMnormClauses(cls: unknown, vars: unknown, lang: unknown, racc: unknown): unknown {
  if ((cls === null)) {
    return reverse(racc);
  } else if ((!pairp(cls))) {
    return xarRevAppend(racc, cls);
  } else if ((!pairp(head(cls)))) {
    return xarMnormClauses(tail(cls), vars, lang, cons(head(cls), racc));
  } else {
    const cl = head(cls);
    const pat = head(cl);
    const hasg = (
      pairp(tail(cl)) &&
      (
        symbolp(head(tail(cl))) &&
        (
          al_bool((!(head(tail(cl)) === null))) &&
          al_equal(stringDowncase(al_str(head(tail(cl)))), ":when")
        )
      )
    );
    if ((pairp(pat) && symbolp(head(pat)) && al_equal(stringDowncase(al_str(head(pat))), ":after"))) {
      return xarMnormClauses(tail(cls), vars, lang, cons(cl, racc));
    } else if ((symbolp(pat) && (!(pat === null)) && al_equal(stringDowncase(al_str(pat)), "else"))) {
      return xarMnormClauses(tail(cls), vars, lang, cons(cons(sym("_"), tail(cl)), racc));
    } else {
      xarMnormCheckPat(pat, vars);
      if (al_truthy(xarMnormBadOrP(pat, vars, lang, hasg))) {
        throw new Error(("Match error: " + lang + " rendering does not support a guarded variable-binding or-pattern" + " with overlapping alternatives"));
      }
      return xarMnormClauses(tail(cls), vars, lang, cons(cl, racc));
    }
  }
}

/** Normalizes the clause patterns of one `match`/`recv-match` form. */
export function xarMnormMatchForm(e: unknown, vars: unknown, lang: unknown): unknown {
  if (al_eq(head(e), sym("recv-match"))) {
    return cons(head(e), xarMnormClauses(tail(e), vars, lang, null));
  } else if (pairp(tail(e))) {
    return cons(head(e), cons(head(tail(e)), xarMnormClauses(tail(tail(e)), vars, lang, null)));
  } else {
    return e;
  }
}

/** Walk proper lists in depth-first order, retaining the original spine unless a descendant changed. */
// local
function xarMnormEval(e: unknown, vars: ReadonlyMap<unknown, unknown>, lang: string, kstk: readonly (readonly unknown[])[]): unknown {
  if (((!pairp(e)) ||
    (!al_truthy(xarProperListP(e))) ||
    al_eq(head(e), sym("quote")) ||
    al_eq(head(e), sym("__xa_vec_lit")) ||
    al_eq(head(e), sym("quasiquote")))) {
    return xarMnormCont(e, vars, lang, kstk);
  } else {
    const forms = (
      (al_eq(head(e), sym("match")) || al_eq(head(e), sym("recv-match")))
        ? xarMnormMatchForm(e, vars, lang)
        : e
    );
    return xarMnormItems(forms, forms, null, vars, lang, kstk);
  }
}

/** Visit only compound children; atoms never need match normalization or a continuation frame. */
// local
function xarMnormItems(forms: unknown, rest: unknown, edits: readonly [unknown, unknown][], vars: ReadonlyMap<unknown, unknown>, lang: string, kstk: readonly (readonly unknown[])[]): unknown {
  if ((rest === null)) {
    return xarMnormCont(((edits === null) ? forms : xarMnormPatch(forms, reverse(edits), null)), vars, lang, kstk);
  } else if (pairp(head(rest))) {
    return xarMnormEval(head(rest), vars, lang, cons([forms, rest, edits], kstk));
  } else {
    return xarMnormItems(forms, tail(rest), edits, vars, lang, kstk);
  }
}

/** Record just the changed child and the identity of its original list cell. */
// local
function xarMnormCont(val: unknown, vars: ReadonlyMap<unknown, unknown>, lang: string, kstk: readonly (readonly unknown[])[]): unknown {
  if ((kstk === null)) {
    return val;
  } else {
    const fr = head(kstk);
    const cell = al_at(fr, 1n);
    const edits = al_at(fr, 2n);
    const next = (al_eq(val, head(cell)) ? edits : cons(cons(cell, val), edits));
    return xarMnormItems(al_at(fr, 0n), tail(cell), next, vars, lang, tail(kstk));
  }
}

/** Rebuild through the last edited cell, sharing the untouched suffix with the input. */
// local
function xarMnormPatch(forms: unknown, edits: readonly [unknown, unknown][], acc: readonly unknown[]): unknown {
  if ((edits === null)) {
    return xarRevAppend(acc, forms);
  } else if (al_eq(forms, caar(edits))) {
    return xarMnormPatch(tail(forms), tail(edits), cons(cdar(edits), acc));
  } else {
    return xarMnormPatch(tail(forms), edits, cons(head(forms), acc));
  }
}

/** Zero-allocation check whether an AST subtree contains any unquoted `match` or `recv-match` form. */
// local
function xarMnormHasMatchP(x: unknown): boolean {
  if ((!pairp(x))) {
    return null;
  } else {
    const a = head(x);
    if ((al_eq(a, sym("quote")) || al_eq(a, sym("__xa_vec_lit")) || al_eq(a, sym("quasiquote")))) {
      return null;
    } else if ((al_eq(a, sym("match")) || al_eq(a, sym("recv-match")))) {
      return true;
    } else if ((pairp(a) && al_truthy(xarMnormHasMatchP(a)))) {
      return true;
    } else {
      return xarMnormHasMatchP(tail(x));
    }
  }
}

/** Normalize top-level forms, running the continuation-passing rewriter only on forms containing `match`/`recv-match`. */
// local
function xarMnormTopLoop(forms: unknown, vars: unknown, lang: unknown, acc: unknown, chg: unknown): unknown {
  if ((forms === null)) {
    if (al_truthy(chg)) {
      return reverse(acc);
    } else {
      return null;
    }
  } else {
    const f = head(forms);
    const nf = (al_truthy(xarMnormHasMatchP(f)) ? xarMnormEval(f, vars, lang, null) : f);
    return xarMnormTopLoop(tail(forms), vars, lang, cons(nf, acc), (al_truthy(chg) ? chg : al_bool((!(al_eq(nf, f))))));
  }
}

/** Normalizes every match clause pattern of a program before rendering it in `lang`. */
export function xarMnormForms(forms: unknown, lang: unknown): unknown {
  if ((!al_truthy(xarMnormHasMatchP(forms)))) {
    return forms;
  } else {
    const vars = xarMnormVariants(forms, new Map());
    const res = xarMnormTopLoop(forms, vars, lang, null, null);
    if ((res === null)) {
      return forms;
    } else {
      return res;
    }
  }
}

/** Return true when every byte in `s[i..end)` is a Python ASCII identifier character (`[A-Za-z0-9_]`). */
export function xarPyIdentSpanP(s: unknown, i: unknown, end: unknown): unknown {
  if ((i >= end)) {
    return true;
  } else {
    const b = al_at(s, i);
    if ((((b >= 97n) && (b <= 122n)) ||
      ((b >= 65n) && (b <= 90n)) ||
      ((b >= 48n) && (b <= 57n)) ||
      (b === 95n))) {
      return xarPyIdentSpanP(s, al_wrap((i + 1n)), end);
    } else {
      return null;
    }
  }
}

/**
 * Scan rendered Python lines for function parameter annotations (`def ...(...: ...):`) or top-level
 * annotated assignments (`ident: Type = ...`) that require `from __future__ import annotations`.
 */
export function xarPyHasParamAnnLoop(body: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const nl = bytesFindByte(body, i, 10n);
    const eol = ((nl < 0n) ? n : nl);
    const llen = al_wrap((eol - i));
    if (((llen >= 6n) && al_truthy(stringEqAt(body, i, "def ")))) {
      const lp = bytesFindByte(body, al_wrap((i + 4n)), 40n);
      if (((lp >= 0n) && (lp < eol))) {
        const col = stringFind(body, ": ", al_wrap((lp + 1n)));
        if (((col >= 0n) && (col < eol))) {
          return true;
        } else {
          return xarPyHasParamAnnLoop(body, al_wrap((eol + 1n)), n);
        }
      } else {
        return xarPyHasParamAnnLoop(body, al_wrap((eol + 1n)), n);
      }
    } else if (((llen >= 6n) &&
      al_truthy((() => {
        const c0 = al_at(body, i);
        return (
          (al_bool((c0 >= 97n)) && al_bool((c0 <= 122n))) ||
          ((al_bool((c0 >= 65n)) && al_bool((c0 <= 90n))) || al_bool((c0 === 95n)))
        );
      })()))) {
      const col = stringFind(body, ": ", i);
      if (((col > i) &&
        (col < eol) &&
        al_truthy(xarPyIdentSpanP(body, i, col)) &&
        al_truthy((() => {
          const eqp = stringFind(body, " = ", al_wrap((col + 2n)));
          return (al_bool((eqp >= 0n)) && al_bool((eqp < eol)));
        })()))) {
        return true;
      } else {
        return xarPyHasParamAnnLoop(body, al_wrap((eol + 1n)), n);
      }
    } else {
      return xarPyHasParamAnnLoop(body, al_wrap((eol + 1n)), n);
    }
  }
}

/**
 * Detect whether rendered Python code references postponed annotations (`Any`, `Pid`, `Callable`,
 * type aliases, parameter/return annotations, or top-level annotated bindings) requiring
 * `from __future__ import annotations`.
 */
export function xarPyNeedsFutureAnnP(body: unknown, stbl: unknown): unknown {
  return (
    stbl.has("__has_type_alias")
      ? true
      : al_or(
        xarStrContainsP(body, "Callable["),
        () => al_or(
          xarStrContainsP(body, "Future["),
          () => al_or(
            xarStrContainsP(body, ": Any"),
            () => al_or(
              xarStrContainsP(body, "-> Any"),
              () => al_or(
                xarStrContainsP(body, "[Any"),
                () => al_or(
                  xarStrContainsP(body, ", Any"),
                  () => al_or(
                    xarStrContainsP(body, "Any |"),
                    () => al_or(
                      xarStrContainsP(body, ": Pid"),
                      () => al_or(
                        xarStrContainsP(body, "-> Pid"),
                        () => al_or(
                          xarStrContainsP(body, "[Pid"),
                          () => al_or(
                            xarStrContainsP(body, ", Pid"),
                            () => al_or(xarStrContainsP(body, ") -> "), () => xarPyHasParamAnnLoop(body, 0n, al_len(body)))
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

/**
 * Full rendering pipeline: match normalization, then per target the Wave-T11 preparation, pre-scan,
 * injective mangling, PascalCase collision fix, TS import disambiguation, banner, body, minimal
 * `al_*` prelude, and UTF-8 byte escaping.
 */
export function xarRenderProgramWithCases(forms0: unknown, lang: unknown, annotate: unknown, cases: unknown, docmap: unknown): unknown {
  const forms = (
    al_equal(lang, "compact")
      ? forms0
      : xarMnormForms(xarFfiCbNormForms(xarT18Forms(forms0, lang)), lang)
  );
  return xarRenderProgramDispatch(forms, lang, annotate, cases, docmap);
}

/** Dispatches a (normalized) program to the compact, Go, Erlang, C++20, Swift, Kotlin, or shared py/js/ts/rust renderer. */
export function xarRenderProgramDispatch(forms: unknown, lang: unknown, annotate: unknown, cases: unknown, docmap: unknown): unknown {
  if (al_equal(lang, "compact")) {
    return xarRenderCompact(forms, "", (al_truthy(annotate) ? mapPut(new Map(), "annotate", true) : new Map()));
  } else if (al_equal(lang, "go")) {
    return xarRenderGoProgramFull(forms, annotate, cases, docmap);
  } else if (al_equal(lang, "erl")) {
    return xarRenderErlProgramDocs(forms, annotate, cases, docmap);
  } else if (al_equal(lang, "cpp")) {
    return xarRenderCppProgramFull(forms, annotate, cases, docmap);
  } else if (al_equal(lang, "swift")) {
    return xarRenderSwiftProgramFull(forms, annotate, cases, docmap);
  } else if (al_equal(lang, "kotlin")) {
    return xarRenderKotlinProgramFull(forms, annotate, cases, docmap);
  } else {
    const r = (() => {
      const [forms_2, info] = xarT11Prepare(forms, lang);
      const stats = xarPrescanWithCases(forms_2, cases);
      const stbl00 = xarFixPascalCollisions(mapPut(al_at(stats, 7n), ("__kw_" + lang), xarBuildMangle(forms_2, lang, al_at(stats, 7n))));
      const stbl0 = xarT11Stbl(stbl00, info, lang);
      const stbl1 = (al_equal(lang, "ts") ? xarTsPrescanImports(forms_2, stbl0) : stbl0);
      const stbl = (al_equal(lang, "rust") ? xarT21PrescanBorfns(forms_2, stbl1, null) : stbl1);
      const banner0 = xarRenderBanner(stats, lang);
      const body = xarRenderTopLoopEnv(
        forms_2,
        stbl,
        lang,
        annotate,
        xarEnvSeedTopDefsIn(forms_2, xarEnvEmptyS(lang, stbl), stbl, lang),
        docmap,
        "t:",
        0n,
        null
      );
      const banner1 = (
        (al_equal(lang, "py") &&
          (!(al_truthy(xarStrContainsP(banner0, "from __future__ import annotations")))) &&
          al_truthy(xarPyNeedsFutureAnnP(body, stbl)))
          ? (banner0 + "from __future__ import annotations\n")
          : banner0
      );
      const banner = (al_equal(lang, "py") ? (banner1 + xarT21PyBorImports(body)) : banner1);
      const prelude = (xarT11NumPrelude(lang, stbl) + xarRenderPrelude(body, lang));
      const out = xarFixBytes(((al_len(body) === 0n) ? banner : (banner + prelude + "\n" + body)), lang);
      return [out, al_at(stats, 0n), al_at(stats, 1n), al_at(stats, 2n), xarCountLines(out)];
    })();
    return [al_at(r, 0n), al_at(r, 1n), al_at(r, 2n), al_at(r, 3n), al_at(r, 4n)];
  }
}

/**
 * Render a parsed program while scanning raw source text first to preserve original type/variant
 * casing and positional docblocks across all rendered target languages.
 */
export function xarRenderProgramSrc(src: unknown, forms: unknown, lang: unknown, annotate: unknown): unknown {
  const docmap = (al_equal(lang, "compact") ? new Map() : xarScanDocblocks(src));
  return xarRenderProgramWithCases(forms, lang, annotate, xarScanDeclCases(src), docmap);
}

/** Render a parsed program without raw source casing metadata. */
export function xarRenderProgram(forms: unknown, lang: unknown, annotate: unknown): unknown {
  return xarRenderProgramWithCases(forms, lang, annotate, new Map(), new Map());
}

