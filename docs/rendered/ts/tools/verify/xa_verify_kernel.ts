// [Alien pure view (ts) | 170 fns, 0 structs | 0 effectful]
// effects: pmap=2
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
function al_map_get_or(m: any, k: any, d: any): any { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
function al_div(a: any, b: any): any { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
}
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Construct a constant linear inequality k <= 0 with empty variable terms. */
export function xanLinConst(k: unknown): unknown {
  return cons(k, null);
}

/** Construct the unit linear expression 1 * x_v <= 0. */
export function xanLinVar(v: unknown): unknown {
  return cons(0n, [cons(v, 1n)]);
}

/** Construct the single-term linear expression c * x_v <= 0 (or 0 <= 0 when c = 0). */
export function xanLinVarC(v: unknown, c: unknown): unknown {
  if ((c === 0n)) {
    return cons(0n, null);
  } else {
    return cons(0n, [cons(v, c)]);
  }
}

/** Scale every sparse (var . coeff) term by an exact BigInt weight, dropping zeroed terms. */
export function xanLinScaleCoeffs(cs: unknown, w: unknown, acc: unknown): unknown {
  if ((cs === null)) {
    return reverse(acc);
  } else {
    const p = head(cs);
    const nc = (tail(p) * w);
    if ((nc === 0n)) {
      return xanLinScaleCoeffs(tail(cs), w, acc);
    } else {
      return xanLinScaleCoeffs(tail(cs), w, cons(cons(head(p), nc), acc));
    }
  }
}

/** Multiply a canonical linear inequality by an exact BigInt scalar, sharing it for unit weight. */
export function xanLinScale(lin: unknown, w: unknown): unknown {
  if ((w === 0n)) {
    return cons(0n, null);
  } else if (al_eq(w, 1n)) {
    return lin;
  } else {
    return cons((head(lin) * w), xanLinScaleCoeffs(tail(lin), w, null));
  }
}

/** Merge two ascending sparse variable-coefficient lists by exact BigInt addition, cancelling zeroes. */
export function xanLinMergeCoeffs(a: unknown, b: unknown, acc: unknown): unknown {
  if ((a === null)) {
    return xanRevAppend(acc, b);
  } else if ((b === null)) {
    return xanRevAppend(acc, a);
  } else {
    const pa = head(a);
    const pb = head(b);
    const va = head(pa);
    const vb = head(pb);
    if ((va < vb)) {
      return xanLinMergeCoeffs(tail(a), b, cons(pa, acc));
    } else if ((va > vb)) {
      return xanLinMergeCoeffs(a, tail(b), cons(pb, acc));
    } else {
      const sc = (tail(pa) + tail(pb));
      if ((sc === 0n)) {
        return xanLinMergeCoeffs(tail(a), tail(b), acc);
      } else {
        return xanLinMergeCoeffs(tail(a), tail(b), cons(cons(va, sc), acc));
      }
    }
  }
}

/** Add two canonical linear inequalities using exact BigInt arithmetic. */
export function xanLinAdd(l1: unknown, l2: unknown): unknown {
  return cons((head(l1) + head(l2)), xanLinMergeCoeffs(tail(l1), tail(l2), null));
}

/** Negate ordered exact nonzero coefficients, sharing the last result cell with the final list. */
export function xanLinNegCoeffs(cs: unknown, acc: unknown): unknown {
  if ((cs === null)) {
    return reverse(acc);
  } else {
    const p = head(cs);
    const neg = cons(head(p), (0n - tail(p)));
    const rem = tail(cs);
    if ((rem === null)) {
      return xanRevAppend(acc, [neg]);
    } else {
      return xanLinNegCoeffs(rem, cons(neg, acc));
    }
  }
}

/** Negate a canonical linear form directly: exact negation cannot introduce zero coefficients. */
export function xanLinNeg(l: unknown): unknown {
  return cons((0n - head(l)), xanLinNegCoeffs(tail(l), null));
}

/** Subtract two canonical linear forms (l1 - l2) in exact BigInt arithmetic. */
export function xanLinSub(l1: unknown, l2: unknown): unknown {
  return xanLinAdd(l1, xanLinNeg(l2));
}

/** Linear form v1 - v2 over two term variables (v1 <= v2 when asserted as <= 0). */
export function xanLinDiff(v1: unknown, v2: unknown): unknown {
  return xanLinSub(xanLinVar(v1), xanLinVar(v2));
}

/** Linear form v1 - v2 + 1 over two term variables (strict v1 < v2 when asserted as <= 0). */
export function xanLinLt(v1: unknown, v2: unknown): unknown {
  return xanLinAdd(xanLinDiff(v1, v2), xanLinConst(1n));
}

/** Return true if a canonical linear inequality is a constant contradiction (c0 <= 0 with c0 > 0). */
export function xanLinIsContraP(l: unknown): unknown {
  return (al_bool((tail(l) === null)) && al_bool((head(l) > 0n)));
}

/** Return true if a canonical linear inequality is a trivial tautology (c0 <= 0 with c0 <= 0). */
export function xanLinIsTautP(l: unknown): unknown {
  return (al_bool((tail(l) === null)) && al_bool((head(l) <= 0n)));
}

/** Look up the exact BigInt coefficient of a variable in an ascending sparse coefficient list. */
export function xanLinCoeff(cs: unknown, v: unknown): unknown {
  if ((cs === null)) {
    return 0n;
  } else {
    const p = head(cs);
    if ((head(p) === v)) {
      return tail(p);
    } else if ((head(p) > v)) {
      return 0n;
    } else {
      return xanLinCoeff(tail(cs), v);
    }
  }
}

/** Return the gcd across sparse coefficients, stopping at a unit coefficient. */
export function xanLinCoeffsGcd(cs: unknown, g: unknown): unknown {
  if ((cs === null)) {
    return g;
  } else {
    const c = tail(head(cs));
    if ((al_eq(c, 1n) || al_eq(c, -1n))) {
      return 1n;
    } else {
      const ng = xanGcd(g, c);
      if ((ng === 1n)) {
        return 1n;
      } else {
        return xanLinCoeffsGcd(tail(cs), ng);
      }
    }
  }
}

/** Verify that a positive divisor d evenly divides every variable coefficient of a linear form. */
export function xanLinAllDivP(cs: unknown, d: unknown): unknown {
  if ((cs === null)) {
    return true;
  } else if ((al_mod(tail(head(cs)), d) === 0n)) {
    return xanLinAllDivP(tail(cs), d);
  } else {
    return null;
  }
}

/** Divide every variable coefficient by an exact common divisor d. */
export function xanLinDivCoeffs(cs: unknown, d: unknown, acc: unknown): unknown {
  if ((cs === null)) {
    return reverse(acc);
  } else {
    const p = head(cs);
    return xanLinDivCoeffs(tail(cs), d, cons(cons(head(p), al_div(tail(p), d)), acc));
  }
}

/** Exact CG integer division cut: requires d > 0 and d | c_i for all i */
export function xanLinCgDiv(l: unknown, d: unknown): unknown {
  if (((d <= 0n) || (!(al_truthy(xanLinAllDivP(tail(l), d)))))) {
    return null;
  } else {
    return cons(xanCeilDiv(head(l), d), xanLinDivCoeffs(tail(l), d, null));
  }
}

/**
 * Check structural validity of linear form against terms table (all vars must be int terms)
 * Look up the semantic kind of a term ID in the terms table (mul/fdiv/fmod are always 'int).
 */
export function xanTermKind(v: unknown, terms: unknown): unknown {
  if (((!numberp(v)) || (!terms.has(v)))) {
    return null;
  } else {
    const d = (terms.get(v) ?? null);
    const tag = al_at(d, 0n);
    if ((al_eq(tag, sym("mul")) ||
      al_eq(tag, sym("fdiv-c")) ||
      al_eq(tag, sym("fmod-c")) ||
      al_eq(tag, sym("fdiv")) ||
      al_eq(tag, sym("fmod")))) {
      return sym("int");
    } else if (al_eq(tag, sym("var"))) {
      return al_at(d, 2n);
    } else if (al_eq(tag, sym("app"))) {
      return al_at(d, 3n);
    } else {
      return null;
    }
  }
}

/** Return true if a term ID denotes an integer-typed symbolic term. */
export function xanTermIsIntP(v: unknown, terms: unknown): unknown {
  return xanIntKP(xanTermKind(v, terms));
}

/** Kernel check verifying sparse coefficients are strictly ascending, non-zero, and reference int terms. */
export function xanLinValidCoeffsP(cs: unknown, prev: unknown, terms: unknown): unknown {
  if ((cs === null)) {
    return true;
  } else if ((!pairp(cs))) {
    return null;
  } else {
    const p = head(cs);
    if ((!(pairp(p) &&
      numberp(head(p)) &&
      numberp(tail(p)) &&
      (!(tail(p) === 0n)) &&
      ((prev === null) || (prev < head(p))) &&
      al_truthy(xanTermIsIntP(head(p), terms))))) {
      return null;
    } else {
      return xanLinValidCoeffsP(tail(cs), head(p), terms);
    }
  }
}

/** Kernel check verifying a linear inequality is canonically well-formed over integer terms. */
export function xanLinValidP(l: unknown, terms: unknown): unknown {
  return (pairp(l) ? (numberp(head(l)) ? xanLinValidCoeffsP(tail(l), null, terms) : null) : null);
}

/** Pure lexicographic order on sparse monomials (guarantees multiplicative monotonicity over Z[x]). */
export function xanMonoCmp(m1: unknown, m2: unknown): unknown {
  if (((m1 === null) && (m2 === null))) {
    return 0n;
  } else if ((m1 === null)) {
    return -1n;
  } else if ((m2 === null)) {
    return 1n;
  } else {
    const p1 = head(m1);
    const p2 = head(m2);
    const v1 = head(p1);
    const v2 = head(p2);
    const e1 = tail(p1);
    const e2 = tail(p2);
    if ((v1 < v2)) {
      return 1n;
    } else if ((v1 > v2)) {
      return -1n;
    } else if ((e1 < e2)) {
      return -1n;
    } else if ((e1 > e2)) {
      return 1n;
    } else {
      return xanMonoCmp(tail(m1), tail(m2));
    }
  }
}

/** Multiply two canonical sparse monomials by adding exponents of shared variables. */
export function xanMonoMul(m1: unknown, m2: unknown, acc: unknown): unknown {
  if ((m1 === null)) {
    return xanRevAppend(acc, m2);
  } else if ((m2 === null)) {
    return xanRevAppend(acc, m1);
  } else {
    const p1 = head(m1);
    const p2 = head(m2);
    const v1 = head(p1);
    const v2 = head(p2);
    if ((v1 < v2)) {
      return xanMonoMul(tail(m1), m2, cons(p1, acc));
    } else if ((v1 > v2)) {
      return xanMonoMul(m1, tail(m2), cons(p2, acc));
    } else {
      return xanMonoMul(tail(m1), tail(m2), cons(cons(v1, (tail(p1) + tail(p2))), acc));
    }
  }
}

/** Construct a constant multivariate integer polynomial (nil for 0). */
export function xanPolyConst(k: unknown): unknown {
  if ((k === 0n)) {
    return null;
  } else {
    return [cons(null, k)];
  }
}

/** Construct a single-variable linear polynomial x_v over Z. */
export function xanPolyVar(v: unknown): unknown {
  return [cons([cons(v, 1n)], 1n)];
}

/** Add two canonical lex-sorted multivariate polynomials over Z, cancelling zero terms. */
export function xanPolyAdd(p1: unknown, p2: unknown, acc: unknown): unknown {
  if ((p1 === null)) {
    return xanRevAppend(acc, p2);
  } else if ((p2 === null)) {
    return xanRevAppend(acc, p1);
  } else {
    const t1 = head(p1);
    const t2 = head(p2);
    const c = xanMonoCmp(head(t1), head(t2));
    if ((c < 0n)) {
      return xanPolyAdd(tail(p1), p2, cons(t1, acc));
    } else if ((c > 0n)) {
      return xanPolyAdd(p1, tail(p2), cons(t2, acc));
    } else {
      const sc = (tail(t1) + tail(t2));
      if ((sc === 0n)) {
        return xanPolyAdd(tail(p1), tail(p2), acc);
      } else {
        return xanPolyAdd(tail(p1), tail(p2), cons(cons(head(t1), sc), acc));
      }
    }
  }
}

/** Multiply every term of a multivariate polynomial by an exact BigInt scalar. */
export function xanPolyScale(p: unknown, k: unknown, acc: unknown): unknown {
  if (((k === 0n) || (p === null))) {
    return reverse(acc);
  } else {
    const t0 = head(p);
    return xanPolyScale(tail(p), k, cons(cons(head(t0), (tail(t0) * k)), acc));
  }
}

/** Negate a multivariate integer polynomial. */
export function xanPolyNeg(p: unknown): unknown {
  return xanPolyScale(p, -1n, null);
}

/** Subtract two multivariate integer polynomials (p1 - p2). */
export function xanPolySub(p1: unknown, p2: unknown): unknown {
  return xanPolyAdd(p1, xanPolyNeg(p2), null);
}

/** Multiply a polynomial by a single (monomial, coefficient) term while preserving lex order. */
export function xanPolyMulTerm(m: unknown, k: unknown, p: unknown, acc: unknown): unknown {
  if ((p === null)) {
    return reverse(acc);
  } else {
    const t0 = head(p);
    return xanPolyMulTerm(m, k, tail(p), cons(cons(xanMonoMul(m, head(t0), null), (k * tail(t0))), acc));
  }
}

/** Accumulate partial term products for multivariate polynomial multiplication. */
export function xanPolyMulLoop(p1: unknown, p2: unknown, acc: unknown): unknown {
  if ((p1 === null)) {
    return acc;
  } else {
    const t0 = head(p1);
    const prod = xanPolyMulTerm(head(t0), tail(t0), p2, null);
    return xanPolyMulLoop(tail(p1), p2, xanPolyAdd(acc, prod, null));
  }
}

/** Multiply two canonical multivariate integer polynomials over Z. */
export function xanPolyMul(p1: unknown, p2: unknown): unknown {
  if (((p1 === null) || (p2 === null))) {
    return null;
  } else {
    return xanPolyMulLoop(p1, p2, null);
  }
}

/**
 * Standalone Kernel Check for Pure Ring Polynomial Laws (law / bidi-law / verify-theorem)
 * Kernel check ensuring a polynomial law variable or let binder is a non-reserved symbol.
 */
export function xanKPolyValidBinderP(s: unknown): unknown {
  return (al_truthy(xanNameSymP(s)) ? al_bool((!al_truthy(xanReservedOpP(s)))) : null);
}

/** Kernel ring evaluator compiling a pure (+, -, *, let, let*, progn) AST into a canonical polynomial over Z. */
export function xanKPolyOfAst(expr: unknown, env: unknown): unknown {
  if (numberp(expr)) {
    return cons(true, xanPolyConst(expr));
  } else if (symbolp(expr)) {
    if (((!(expr === null)) && (!(al_eq(expr, true))) && env.has(expr))) {
      return cons(true, (env.get(expr) ?? null));
    } else {
      return cons(null, "unbound variable in polynomial law");
    }
  } else if ((pairp(expr) && al_truthy(xanProperListP(expr)) && symbolp(head(expr)))) {
    const hd = head(expr);
    const args = tail(expr);
    const n = xanProperListLen(args);
    if (env.has(hd)) {
      return xanErrCat("local variable cannot be called in polynomial law: ", al_str(hd));
    } else if (al_eq(hd, sym("+"))) {
      if ((n < 2n)) {
        return cons(null, "bad + arity");
      } else {
        return xanKPolyFoldAdd(args, env, null);
      }
    } else if (al_eq(hd, sym("*"))) {
      if ((n < 2n)) {
        return cons(null, "bad * arity");
      } else {
        return xanKPolyFoldMul(args, env, xanPolyConst(1n));
      }
    } else if (al_eq(hd, sym("-"))) {
      if ((n === 1n)) {
        return xanLetOk((r(xanKPolyOfAst(head(args), env)))(), cons(true, xanPolyNeg(r)));
      } else if ((n >= 2n)) {
        return xanLetOk((r0(xanKPolyOfAst(head(args), env)))(), xanKPolyFoldSub(tail(args), env, r0));
      } else {
        return cons(null, "bad - arity");
      }
    } else if ((al_eq(hd, sym("let")) || al_eq(hd, sym("par-let")))) {
      if (((n < 2n) || (!al_truthy(xanProperListP(head(args)))))) {
        return cons(null, "malformed let in law");
      } else {
        return xanLetOk(
          (br(xanKPolyEvalParBinds(head(args), env, env, new Map())))(),
          xanKPolyProgn(tail(args), br)
        );
      }
    } else if (al_eq(hd, sym("let*"))) {
      if (((n < 2n) || (!al_truthy(xanProperListP(head(args)))))) {
        return cons(null, "malformed let* in law");
      } else {
        return xanLetOk((br(xanKPolyEvalSeqBinds(head(args), env)))(), xanKPolyProgn(tail(args), br));
      }
    } else if ((al_eq(hd, sym("progn")) || al_eq(hd, sym("with-arena")))) {
      if ((args === null)) {
        return cons(null, "empty progn");
      } else {
        return xanKPolyProgn(args, env);
      }
    } else {
      return xanErrCat("non-polynomial op in law: ", al_str(hd));
    }
  } else {
    return cons(null, "non-polynomial expr in law");
  }
}

/** Fold n-ary addition into a canonical polynomial in the kernel ring checker. */
export function xanKPolyFoldAdd(args: unknown, env: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return cons(true, acc);
  } else {
    return xanLetOk(
      (r(xanKPolyOfAst(head(args), env)))(),
      xanKPolyFoldAdd(tail(args), env, xanPolyAdd(acc, r, null))
    );
  }
}

/** Fold n-ary multiplication into a canonical polynomial in the kernel ring checker. */
export function xanKPolyFoldMul(args: unknown, env: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return cons(true, acc);
  } else {
    return xanLetOk(
      (r(xanKPolyOfAst(head(args), env)))(),
      xanKPolyFoldMul(tail(args), env, xanPolyMul(acc, r))
    );
  }
}

/** Fold left-associative subtraction into a canonical polynomial in the kernel ring checker. */
export function xanKPolyFoldSub(args: unknown, env: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return cons(true, acc);
  } else {
    return xanLetOk(
      (r(xanKPolyOfAst(head(args), env)))(),
      xanKPolyFoldSub(tail(args), env, xanPolySub(acc, r))
    );
  }
}

/** Evaluate parallel let/par-let bindings in the kernel ring evaluator while rejecting duplicate binders. */
export function xanKPolyEvalParBinds(bs: unknown, evalEnv: unknown, outEnv: unknown, seen: unknown): unknown {
  if ((bs === null)) {
    return cons(true, outEnv);
  } else {
    const b = head(bs);
    if ((!(pairp(b) && (xanProperListLen(b) === 2n) && al_truthy(xanKPolyValidBinderP(head(b)))))) {
      return cons(null, "bad let binding");
    } else if (seen.has(head(b))) {
      return cons(null, "duplicate let binder");
    } else {
      return xanLetOk(
        (vr(xanKPolyOfAst(head(tail(b)), evalEnv)))(),
        xanKPolyEvalParBinds(tail(bs), evalEnv, mapPut(outEnv, head(b), vr), mapPut(seen, head(b), true))
      );
    }
  }
}

/** Evaluate sequential let* bindings in the kernel ring evaluator. */
export function xanKPolyEvalSeqBinds(bs: unknown, env: unknown): unknown {
  if ((bs === null)) {
    return cons(true, env);
  } else {
    const b = head(bs);
    if ((!(pairp(b) && (xanProperListLen(b) === 2n) && al_truthy(xanKPolyValidBinderP(head(b)))))) {
      return cons(null, "bad let* binding");
    } else {
      return xanLetOk(
        (vr(xanKPolyOfAst(head(tail(b)), env)))(),
        xanKPolyEvalSeqBinds(tail(bs), mapPut(env, head(b), vr))
      );
    }
  }
}

/** Evaluate a progn/with-arena sequence in the kernel ring evaluator, checking every expression. */
export function xanKPolyProgn(xs: unknown, env: unknown): unknown {
  if ((tail(xs) === null)) {
    return xanKPolyOfAst(head(xs), env);
  } else {
    return xanLetOk((r(xanKPolyOfAst(head(xs), env)))(), xanKPolyProgn(tail(xs), env));
  }
}

/** Map distinct law variables to fresh polynomial indeterminate IDs for kernel ring checking. */
export function xanKMakePolyEnv(vars: unknown, idx: unknown, env: unknown): unknown {
  if ((vars === null)) {
    return cons(true, env);
  } else if ((!pairp(vars))) {
    return cons(null, null);
  } else {
    const v = head(vars);
    if (((!al_truthy(xanKPolyValidBinderP(v))) || env.has(v))) {
      return cons(null, null);
    } else {
      return xanKMakePolyEnv(tail(vars), al_wrap((idx + 1n)), mapPut(env, v, xanPolyVar(idx)));
    }
  }
}

/** Zero-trust kernel check certifying a ring identity (law/bidi-law/verify-theorem) by canonical polynomial equality. */
export function xanKCheckPolyLaw(vars: unknown, lhs: unknown, rhs: unknown): unknown {
  const er = xanKMakePolyEnv(vars, 0n, new Map());
  if ((head(er) === null)) {
    return null;
  } else {
    const env = tail(er);
    const pl = xanKPolyOfAst(lhs, env);
    const pr = xanKPolyOfAst(rhs, env);
    return (al_truthy(head(pl)) ? (al_truthy(head(pr)) ? al_equal(tail(pl), tail(pr)) : null) : null);
  }
}

/** Kernel check for polynomial identity over bank + terms definitions */
export function xanKPolyOfLinRhs(v: unknown, c0: unknown, cs: unknown, pmap: unknown): unknown {
  return xanKPolyLinLoop(v, cs, pmap, xanPolyConst((0n - c0)));
}

/** Substitute existing polynomial definitions into the remaining terms of a linear equality RHS. */
export function xanKPolyLinLoop(v: unknown, cs: unknown, pmap: unknown, acc: unknown): unknown {
  if ((cs === null)) {
    return acc;
  } else {
    const p = head(cs);
    const u = head(p);
    const c = tail(p);
    if ((u === v)) {
      return xanKPolyLinLoop(v, tail(cs), pmap, acc);
    } else {
      const pu = al_map_get_or(pmap, u, xanPolyVar(u));
      const term = xanPolyScale(pu, (0n - c), null);
      return xanKPolyLinLoop(v, tail(cs), pmap, xanPolyAdd(acc, term, null));
    }
  }
}

/** Zero-trust kernel replayer verifying acyclic lin-def and mul-def polynomial substitutions against the CG bank. */
export function xanKPolyReplayDefs(steps: unknown, bank: unknown, bankN: unknown, terms: unknown, pmap: unknown): unknown {
  if ((steps === null)) {
    return cons(true, pmap);
  } else {
    const st = head(steps);
    const tag = (pairp(st) ? head(st) : null);
    if ((al_eq(tag, sym("lin-def")) && (xanProperListLen(st) === 4n))) {
      const v = nth(1n, st);
      const i1 = nth(2n, st);
      const i2 = nth(3n, st);
      if (((!numberp(v)) ||
        pmap.has(v) ||
        (!(al_truthy(xanTermIsIntP(v, terms)))) ||
        (!numberp(i1)) ||
        (!numberp(i2)) ||
        (i1 < 0n) ||
        (i1 >= bankN) ||
        (i2 < 0n) ||
        (i2 >= bankN))) {
        return cons(null, null);
      } else {
        const l1 = (bank.get(i1) ?? null);
        const l2 = (bank.get(i2) ?? null);
        const s = xanLinAdd(l1, l2);
        if (((head(s) === 0n) && (tail(s) === null) && (xanLinCoeff(tail(l1), v) === 1n))) {
          const pv = xanKPolyOfLinRhs(v, head(l1), tail(l1), pmap);
          return xanKPolyReplayDefs(tail(steps), bank, bankN, terms, mapPut(pmap, v, pv));
        } else {
          return cons(null, null);
        }
      }
    } else if ((al_eq(tag, sym("mul-def")) && (xanProperListLen(st) === 2n))) {
      const v = nth(1n, st);
      if (((!numberp(v)) || pmap.has(v) || (!terms.has(v)))) {
        return cons(null, null);
      } else {
        const td = (terms.get(v) ?? null);
        if ((!(al_eq(al_at(td, 0n), sym("mul"))))) {
          return cons(null, null);
        } else {
          const va = al_at(td, 1n);
          const vb = al_at(td, 2n);
          if (((va === v) ||
            (vb === v) ||
            (!(al_truthy(xanTermIsIntP(va, terms)))) ||
            (!(al_truthy(xanTermIsIntP(vb, terms)))))) {
            return cons(null, null);
          } else {
            const pa = al_map_get_or(pmap, va, xanPolyVar(va));
            const pb = al_map_get_or(pmap, vb, xanPolyVar(vb));
            const pv = xanPolyMul(pa, pb);
            return xanKPolyReplayDefs(tail(steps), bank, bankN, terms, mapPut(pmap, v, pv));
          }
        }
      }
    } else {
      return cons(null, null);
    }
  }
}

/** Zero-trust kernel check proving v1 = v2 via replayed linear and multiplicative polynomial definitions. */
export function xanKCheckPolyDefEq(bank: unknown, bankN: unknown, terms: unknown, v1: unknown, v2: unknown, defSteps: unknown): unknown {
  if (((!(al_truthy(xanTermIsIntP(v1, terms)))) ||
    (!(al_truthy(xanTermIsIntP(v2, terms)))) ||
    (!al_truthy(xanProperListP(defSteps))))) {
    return null;
  } else {
    const r = xanKPolyReplayDefs(defSteps, bank, bankN, terms, new Map());
    if ((head(r) === null)) {
      return null;
    } else {
      const pmap = tail(r);
      const p1 = al_map_get_or(pmap, v1, xanPolyVar(v1));
      const p2 = al_map_get_or(pmap, v2, xanPolyVar(v2));
      return al_equal(p1, p2);
    }
  }
}

/** Helper: check if pair (t1 . t2) or (t2 . t1) is in list of pairs (exact BigInt =) */
export function xanPairMemSymP(xs: unknown, a: unknown, b: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const p = head(xs);
    if ((((head(p) === a) && (tail(p) === b)) || ((head(p) === b) && (tail(p) === a)))) {
      return true;
    } else {
      return xanPairMemSymP(tail(xs), a, b);
    }
  }
}

/** Return true for exact integer vector kinds (i64vec, i32vec, u8vec), excluding quantizing f32vec. */
export function xanExactIntVecKindP(vt: unknown): unknown {
  return (al_eq(vt, sym("i64vec")) || (al_eq(vt, sym("i32vec")) || al_eq(vt, sym("u8vec"))));
}

/** Kernel check proving two terms are semantically disjoint (distinct ADT ctors, bool lits, or exact str/sym lits). */
export function xanTermsDisjointP(t1: unknown, t2: unknown, terms: unknown): unknown {
  if (((!numberp(t1)) || (!numberp(t2)) || (!terms.has(t1)) || (!terms.has(t2)))) {
    return null;
  } else {
    const d1 = (terms.get(t1) ?? null);
    const d2 = (terms.get(t2) ?? null);
    if ((al_eq(al_at(d1, 0n), sym("app")) && al_eq(al_at(d2, 0n), sym("app")))) {
      const op1 = al_at(d1, 1n);
      const op2 = al_at(d2, 1n);
      if ((pairp(op1) && al_eq(head(op1), sym("ctor")) && pairp(op2) && al_eq(head(op2), sym("ctor")))) {
        return al_bool((!(al_eq(tail(op1), tail(op2)))));
      } else if ((pairp(op1) &&
        al_eq(head(op1), sym("bool-lit")) &&
        pairp(op2) &&
        al_eq(head(op2), sym("bool-lit")))) {
        return al_bool((!(al_eq(tail(op1), tail(op2)))));
      } else if ((pairp(op1) && al_eq(head(op1), sym("lit")) && pairp(op2) && al_eq(head(op2), sym("lit")))) {
        const k1 = al_at(d1, 3n);
        const k2 = al_at(d2, 3n);
        return (
          (al_eq(k1, sym("str")) || al_eq(k1, sym("sym"))) &&
          (al_eq(k1, k2) && al_bool((!(al_equal(tail(op1), tail(op2))))))
        );
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/**
 * Kernel Term-Equality Checker (xan-k-check-teq) -- enforces matching term kinds + exact int checks
 * Kernel helper verifying pointwise term-equality proofs across argument lists for congruence.
 */
export function xanKCheckTeqList(hypsLe: unknown, hypsTeq: unknown, terms: unknown, pfs: unknown, a1: unknown, a2: unknown, depth: unknown): unknown {
  if (((pfs === null) && (a1 === null) && (a2 === null))) {
    return true;
  } else if (((!pairp(pfs)) || (!pairp(a1)) || (!pairp(a2)))) {
    return null;
  } else {
    return (
      al_truthy(xanKCheckTeq(hypsLe, hypsTeq, terms, head(pfs), head(a1), head(a2), al_wrap((depth + 1n))))
        ? xanKCheckTeqList(hypsLe, hypsTeq, terms, tail(pfs), tail(a1), tail(a2), depth)
        : null
    );
  }
}

/** Zero-trust kernel checker for term-equality proofs (refl, hyp, sym, trans, congr, lia-eq, struct-proj, vec axioms, ctor-inj). */
export function xanKCheckTeq(hypsLe: unknown, hypsTeq: unknown, terms: unknown, pf: unknown, t1: unknown, t2: unknown, depth: unknown): unknown {
  if (((depth > 64n) ||
    (!pairp(pf)) ||
    (!al_truthy(xanProperListP(pf))) ||
    (!numberp(t1)) ||
    (!numberp(t2)) ||
    (!terms.has(t1)) ||
    (!terms.has(t2)) ||
    al_truthy((() => {
      const k1 = xanTermKind(t1, terms);
      const k2 = xanTermKind(t2, terms);
      return al_bool((!(al_equal(k1, k2) || (al_truthy(xanIntKP(k1)) && al_truthy(xanIntKP(k2))))));
    })()))) {
    return null;
  } else {
    const tag = head(pf);
    if (al_eq(tag, sym("refl"))) {
      return al_bool((t1 === t2));
    } else if (al_eq(tag, sym("hyp"))) {
      return xanPairMemSymP(hypsTeq, t1, t2);
    } else if ((al_eq(tag, sym("sym")) && (xanProperListLen(pf) === 2n))) {
      return xanKCheckTeq(hypsLe, hypsTeq, terms, head(tail(pf)), t2, t1, al_wrap((depth + 1n)));
    } else if ((al_eq(tag, sym("trans")) && (xanProperListLen(pf) === 4n))) {
      const mid = nth(1n, pf);
      return (
        numberp(mid)
          ? (
            terms.has(mid)
              ? (
                al_truthy(xanKCheckTeq(hypsLe, hypsTeq, terms, nth(2n, pf), t1, mid, al_wrap((depth + 1n))))
                  ? xanKCheckTeq(hypsLe, hypsTeq, terms, nth(3n, pf), mid, t2, al_wrap((depth + 1n)))
                  : null
              )
              : null
          )
          : null
      );
    } else if ((al_eq(tag, sym("congr")) && (xanProperListLen(pf) === 2n))) {
      const d1 = (terms.get(t1) ?? null);
      const d2 = (terms.get(t2) ?? null);
      return (
        al_eq(al_at(d1, 0n), sym("app"))
          ? (
            al_eq(al_at(d2, 0n), sym("app"))
              ? (
                al_equal(al_at(d1, 1n), al_at(d2, 1n))
                  ? (
                    al_truthy(xanProperListP(head(tail(pf))))
                      ? xanKCheckTeqList(hypsLe, hypsTeq, terms, head(tail(pf)), al_at(d1, 2n), al_at(d2, 2n), depth)
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      );
    } else if ((al_eq(tag, sym("lia-eq")) && (xanProperListLen(pf) === 3n))) {
      if ((!(al_truthy(xanTermIsIntP(t1, terms)) && al_truthy(xanTermIsIntP(t2, terms))))) {
        return null;
      } else {
        const ltIneq = xanLinLt(t1, t2);
        const gtIneq = xanLinLt(t2, t1);
        return (
          al_truthy(xanKCheckRefutation(cons(ltIneq, hypsLe), hypsTeq, null, terms, nth(1n, pf), al_wrap((depth + 1n))))
            ? xanKCheckRefutation(cons(gtIneq, hypsLe), hypsTeq, null, terms, nth(2n, pf), al_wrap((depth + 1n)))
            : null
        );
      }
    } else if ((al_eq(tag, sym("struct-proj")) && (xanProperListLen(pf) === 2n))) {
      const idx = head(tail(pf));
      const d1 = (terms.get(t1) ?? null);
      if ((!(numberp(idx) &&
        (idx >= 0n) &&
        al_eq(al_at(d1, 0n), sym("app")) &&
        pairp(al_at(d1, 1n)) &&
        al_eq(head(al_at(d1, 1n)), sym("sget")) &&
        (xanProperListLen(al_at(d1, 2n)) === 1n)))) {
        return null;
      } else {
        const op1 = tail(al_at(d1, 1n));
        const sn1 = head(op1);
        const fi1 = tail(op1);
        const arg = head(al_at(d1, 2n));
        if ((!((fi1 === idx) && terms.has(arg)))) {
          return null;
        } else {
          const da = (terms.get(arg) ?? null);
          return (
            al_eq(al_at(da, 0n), sym("app")) &&
            (
              pairp(al_at(da, 1n)) &&
              (
                al_eq(head(al_at(da, 1n)), sym("smake")) &&
                (
                  al_eq(tail(al_at(da, 1n)), sn1) &&
                  (al_bool((idx < xanProperListLen(al_at(da, 2n)))) && al_bool((nth(idx, al_at(da, 2n)) === t2)))
                )
              )
            )
          );
        }
      }
    } else if ((al_eq(tag, sym("vec-ref-set-same")) && (xanProperListLen(pf) === 5n))) {
      const eqIj = nth(1n, pf);
      const vlenId = nth(2n, pf);
      const certGe0 = nth(3n, pf);
      const certLt = nth(4n, pf);
      const d1 = (terms.get(t1) ?? null);
      if ((!(al_eq(al_at(d1, 0n), sym("app")) &&
        pairp(al_at(d1, 1n)) &&
        al_eq(head(al_at(d1, 1n)), sym("vref")) &&
        al_truthy(xanExactIntVecKindP(tail(al_at(d1, 1n)))) &&
        (xanProperListLen(al_at(d1, 2n)) === 2n)))) {
        return null;
      } else {
        const vt = tail(al_at(d1, 1n));
        const vs = nth(0n, al_at(d1, 2n));
        const j = nth(1n, al_at(d1, 2n));
        if ((!(terms.has(vs) &&
          terms.has(vlenId) &&
          al_truthy(xanTermIsIntP(j, terms)) &&
          al_truthy(xanTermIsIntP(vlenId, terms))))) {
          return null;
        } else {
          const ds = (terms.get(vs) ?? null);
          const dl = (terms.get(vlenId) ?? null);
          if ((!(al_eq(al_at(ds, 0n), sym("app")) &&
            pairp(al_at(ds, 1n)) &&
            al_eq(head(al_at(ds, 1n)), sym("vset")) &&
            al_eq(tail(al_at(ds, 1n)), vt) &&
            (xanProperListLen(al_at(ds, 2n)) === 3n) &&
            al_eq(al_at(dl, 0n), sym("app")) &&
            al_eq(al_at(dl, 1n), sym("vlen")) &&
            (xanProperListLen(al_at(dl, 2n)) === 1n) &&
            (head(al_at(dl, 2n)) === nth(0n, al_at(ds, 2n)))))) {
            return null;
          } else {
            const i = nth(1n, al_at(ds, 2n));
            const x = nth(2n, al_at(ds, 2n));
            return (
              (x === t2)
                ? (
                  al_truthy(xanTermIsIntP(i, terms))
                    ? (
                      al_truthy(xanTermIsIntP(x, terms))
                        ? (
                          al_truthy(xanKCheckTeq(hypsLe, hypsTeq, terms, eqIj, i, j, al_wrap((depth + 1n))))
                            ? (
                              al_truthy(xanKCheckRefutation(cons(xanLinAdd(xanLinVar(i), xanLinConst(1n)), hypsLe), hypsTeq, null, terms, certGe0, al_wrap((depth + 1n))))
                                ? xanKCheckRefutation(cons(xanLinDiff(vlenId, i), hypsLe), hypsTeq, null, terms, certLt, al_wrap((depth + 1n)))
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
      }
    } else if ((al_eq(tag, sym("vec-ref-make")) && (xanProperListLen(pf) === 3n))) {
      const certGe0 = nth(1n, pf);
      const certLt = nth(2n, pf);
      const d1 = (terms.get(t1) ?? null);
      if ((!(al_eq(al_at(d1, 0n), sym("app")) &&
        pairp(al_at(d1, 1n)) &&
        al_eq(head(al_at(d1, 1n)), sym("vref")) &&
        al_truthy(xanExactIntVecKindP(tail(al_at(d1, 1n)))) &&
        (xanProperListLen(al_at(d1, 2n)) === 2n)))) {
        return null;
      } else {
        const vt = tail(al_at(d1, 1n));
        const vm = nth(0n, al_at(d1, 2n));
        const j = nth(1n, al_at(d1, 2n));
        if ((!(terms.has(vm) && al_truthy(xanTermIsIntP(j, terms))))) {
          return null;
        } else {
          const dm = (terms.get(vm) ?? null);
          if ((!(al_eq(al_at(dm, 0n), sym("app")) &&
            pairp(al_at(dm, 1n)) &&
            al_eq(head(al_at(dm, 1n)), sym("vmake")) &&
            al_eq(tail(al_at(dm, 1n)), vt) &&
            (xanProperListLen(al_at(dm, 2n)) === 2n)))) {
            return null;
          } else {
            const n = nth(0n, al_at(dm, 2n));
            const x = nth(1n, al_at(dm, 2n));
            return (
              (x === t2)
                ? (
                  al_truthy(xanTermIsIntP(n, terms))
                    ? (
                      al_truthy(xanTermIsIntP(x, terms))
                        ? (
                          al_truthy(xanKCheckRefutation(cons(xanLinAdd(xanLinVar(j), xanLinConst(1n)), hypsLe), hypsTeq, null, terms, certGe0, al_wrap((depth + 1n))))
                            ? xanKCheckRefutation(cons(xanLinDiff(n, j), hypsLe), hypsTeq, null, terms, certLt, al_wrap((depth + 1n)))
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
      }
    } else if ((al_eq(tag, sym("ctor-inj")) && (xanProperListLen(pf) === 5n))) {
      const c1 = nth(1n, pf);
      const c2 = nth(2n, pf);
      const idx = nth(3n, pf);
      const eqC = nth(4n, pf);
      if ((!(numberp(c1) && numberp(c2) && terms.has(c1) && terms.has(c2) && numberp(idx) && (idx >= 0n)))) {
        return null;
      } else {
        const d1 = (terms.get(c1) ?? null);
        const d2 = (terms.get(c2) ?? null);
        return (
          al_eq(al_at(d1, 0n), sym("app"))
            ? (
              al_eq(al_at(d2, 0n), sym("app"))
                ? (
                  pairp(al_at(d1, 1n))
                    ? (
                      al_eq(head(al_at(d1, 1n)), sym("ctor"))
                        ? (
                          al_equal(al_at(d1, 1n), al_at(d2, 1n))
                            ? (
                              (idx < xanProperListLen(al_at(d1, 2n)))
                                ? (
                                  (idx < xanProperListLen(al_at(d2, 2n)))
                                    ? (
                                      (nth(idx, al_at(d1, 2n)) === t1)
                                        ? (
                                          (nth(idx, al_at(d2, 2n)) === t2)
                                            ? xanKCheckTeq(hypsLe, hypsTeq, terms, eqC, c1, c2, al_wrap((depth + 1n)))
                                            : null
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
                    )
                    : null
                )
                : null
            )
            : null
        );
      }
    } else {
      return null;
    }
  }
}

/**
 * Kernel CG Bank Loader & Step Replayer
 * Load initial linear inequality hypotheses into the kernel's 0-indexed CG proof bank.
 */
export function xanKLoadBank(hyps: unknown, idx: unknown, bank: unknown): unknown {
  if ((hyps === null)) {
    return cons(idx, bank);
  } else {
    return xanKLoadBank(tail(hyps), al_wrap((idx + 1n)), mapPut(bank, idx, head(hyps)));
  }
}

/** Kernel check computing a strictly positive-weight Farkas linear combination of existing bank inequalities. */
export function xanKEvalComb(wlist: unknown, bank: unknown, bankN: unknown, acc: unknown): unknown {
  if ((wlist === null)) {
    return cons(true, acc);
  } else if ((!pairp(wlist))) {
    return cons(null, null);
  } else {
    const p = head(wlist);
    if ((!(pairp(p) &&
      numberp(head(p)) &&
      numberp(tail(p)) &&
      (head(p) >= 0n) &&
      (head(p) < bankN) &&
      (tail(p) > 0n)))) {
      return cons(null, null);
    } else {
      const scaled = xanLinScale((bank.get(head(p)) ?? null), tail(p));
      return xanKEvalComb(tail(wlist), bank, bankN, xanLinAdd(acc, scaled));
    }
  }
}

/** Check if inequality is strictly single-variable s*x_v + k <= 0 with s in {1, -1} */
export function xanKExtractUnitBound(lin: unknown, expectedV: unknown): unknown {
  const cs = tail(lin);
  if ((pairp(cs) && (tail(cs) === null) && (head(head(cs)) === expectedV))) {
    const s = tail(head(cs));
    if (((s === 1n) || (s === -1n))) {
      return cons(s, head(lin));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Kernel McCormick step: re-derive the bilinear envelope for mv = va*vb from two unit bounds in the bank (nil rejects). */
export function xanKCgMccormick(st: unknown, bank: unknown, bankN: unknown, terms: unknown): unknown {
  const mv = nth(1n, st);
  const i1 = nth(2n, st);
  const i2 = nth(3n, st);
  if ((!(numberp(mv) &&
    terms.has(mv) &&
    numberp(i1) &&
    numberp(i2) &&
    (i1 >= 0n) &&
    (i1 < bankN) &&
    (i2 >= 0n) &&
    (i2 < bankN)))) {
    return null;
  } else {
    const td = (terms.get(mv) ?? null);
    if ((!(al_eq(al_at(td, 0n), sym("mul"))))) {
      return null;
    } else {
      const va = al_at(td, 1n);
      const vb = al_at(td, 2n);
      if ((!(al_truthy(xanTermIsIntP(va, terms)) && al_truthy(xanTermIsIntP(vb, terms))))) {
        return null;
      } else {
        const b1 = xanKExtractUnitBound((bank.get(i1) ?? null), va);
        const b2 = xanKExtractUnitBound((bank.get(i2) ?? null), vb);
        if (((b1 === null) || (b2 === null))) {
          return null;
        } else {
          const s1 = head(b1);
          const k1 = tail(b1);
          const s2 = head(b2);
          const k2 = tail(b2);
          const l0 = xanLinConst((0n - (k1 * k2)));
          const l1 = xanLinAdd(l0, xanLinVarC(mv, (0n - (s1 * s2))));
          const l2 = xanLinAdd(l1, xanLinVarC(va, (0n - (s1 * k2))));
          return xanLinAdd(l2, xanLinVarC(vb, (0n - (s2 * k1))));
        }
      }
    }
  }
}

/** Kernel mul-const step: (mul-const mvar which-arg idx-le idx-ge side) pins one factor to c by two opposite unit bounds. */
export function xanKCgMulConst(st: unknown, bank: unknown, bankN: unknown, terms: unknown): unknown {
  const mv = nth(1n, st);
  const wa = nth(2n, st);
  const i1 = nth(3n, st);
  const i2 = nth(4n, st);
  const side = nth(5n, st);
  if ((!(numberp(mv) &&
    terms.has(mv) &&
    numberp(wa) &&
    ((wa === 0n) || (wa === 1n)) &&
    numberp(side) &&
    ((side === 1n) || (side === -1n)) &&
    numberp(i1) &&
    numberp(i2) &&
    (i1 >= 0n) &&
    (i1 < bankN) &&
    (i2 >= 0n) &&
    (i2 < bankN)))) {
    return null;
  } else {
    const td = (terms.get(mv) ?? null);
    if ((!(al_eq(al_at(td, 0n), sym("mul"))))) {
      return null;
    } else {
      const va = al_at(td, 1n);
      const vb = al_at(td, 2n);
      if ((!(al_truthy(xanTermIsIntP(va, terms)) && al_truthy(xanTermIsIntP(vb, terms))))) {
        return null;
      } else {
        const vc = ((wa === 0n) ? va : vb);
        const vo = ((wa === 0n) ? vb : va);
        const b1 = xanKExtractUnitBound((bank.get(i1) ?? null), vc);
        const b2 = xanKExtractUnitBound((bank.get(i2) ?? null), vc);
        if (((!(b1 === null)) &&
          (!(b2 === null)) &&
          (head(b1) === 1n) &&
          (head(b2) === -1n) &&
          ((tail(b1) + tail(b2)) === 0n))) {
          const c = tail(b2);
          const eqLin = xanLinSub(xanLinVar(mv), xanLinVarC(vo, c));
          if ((side === 1n)) {
            return eqLin;
          } else {
            return xanLinNeg(eqLin);
          }
        } else {
          return null;
        }
      }
    }
  }
}

/** Kernel mul-sq step: a square term x*x of an integer x yields -mv <= 0 (nil rejects). */
export function xanKCgMulSq(st: unknown, terms: unknown): unknown {
  const mv = nth(1n, st);
  if ((!(numberp(mv) && terms.has(mv)))) {
    return null;
  } else {
    const td = (terms.get(mv) ?? null);
    if ((al_eq(al_at(td, 0n), sym("mul")) &&
      (al_at(td, 1n) === al_at(td, 2n)) &&
      al_truthy(xanTermIsIntP(al_at(td, 1n), terms)))) {
      return xanLinVarC(mv, -1n);
    } else {
      return null;
    }
  }
}

/** Kernel fdiv-c step: one side (w = 1 or 2) of the floor-division-by-constant bracket for qv = floor(va / d). */
export function xanKCgFdivC(st: unknown, terms: unknown): unknown {
  const qv = nth(1n, st);
  const w = nth(2n, st);
  if ((!(numberp(qv) && terms.has(qv) && numberp(w) && ((w === 1n) || (w === 2n))))) {
    return null;
  } else {
    const td = (terms.get(qv) ?? null);
    if ((!(al_eq(al_at(td, 0n), sym("fdiv-c"))))) {
      return null;
    } else {
      const va = al_at(td, 1n);
      const d = al_at(td, 2n);
      if (((!(al_truthy(xanTermIsIntP(va, terms)))) || (!numberp(d)) || (d === 0n))) {
        return null;
      } else if ((d > 0n)) {
        if ((w === 1n)) {
          return xanLinSub(xanLinVarC(qv, d), xanLinVar(va));
        } else {
          return xanLinAdd(xanLinSub(xanLinVar(va), xanLinVarC(qv, d)), xanLinConst((1n - d)));
        }
      } else if ((w === 1n)) {
        return xanLinSub(xanLinVar(va), xanLinVarC(qv, d));
      } else {
        return xanLinAdd(xanLinSub(xanLinVarC(qv, d), xanLinVar(va)), xanLinConst((d + 1n)));
      }
    }
  }
}

/** Kernel fmod-c step: one of the four (w = 1..4) floor-mod-by-constant facts linking rv, qv = floor(va / d) and va. */
export function xanKCgFmodC(st: unknown, terms: unknown): unknown {
  const rv = nth(1n, st);
  const qv = nth(2n, st);
  const w = nth(3n, st);
  if ((!(numberp(rv) &&
    numberp(qv) &&
    terms.has(rv) &&
    terms.has(qv) &&
    numberp(w) &&
    (w >= 1n) &&
    (w <= 4n)))) {
    return null;
  } else {
    const tr = (terms.get(rv) ?? null);
    const tq = (terms.get(qv) ?? null);
    if ((!(al_eq(al_at(tr, 0n), sym("fmod-c")) &&
      al_eq(al_at(tq, 0n), sym("fdiv-c")) &&
      (al_at(tr, 1n) === al_at(tq, 1n)) &&
      al_truthy(xanTermIsIntP(al_at(tr, 1n), terms)) &&
      numberp(al_at(tr, 2n)) &&
      numberp(al_at(tq, 2n)) &&
      (al_at(tr, 2n) === al_at(tq, 2n)) &&
      (!(al_at(tr, 2n) === 0n))))) {
      return null;
    } else {
      const va = al_at(tr, 1n);
      const d = al_at(tr, 2n);
      if ((w === 1n)) {
        return xanLinAdd(xanLinDiff(rv, va), xanLinVarC(qv, d));
      } else if ((w === 2n)) {
        return xanLinSub(xanLinDiff(va, rv), xanLinVarC(qv, d));
      } else if ((w === 3n)) {
        if ((d > 0n)) {
          return xanLinVarC(rv, -1n);
        } else {
          return xanLinVar(rv);
        }
      } else {
        if ((d > 0n)) {
          return xanLinAdd(xanLinVar(rv), xanLinConst((1n - d)));
        } else {
          return xanLinAdd(xanLinVarC(rv, -1n), xanLinConst((d + 1n)));
        }
      }
    }
  }
}

/** Kernel fdiv-var step: (fdiv-var qv rv pv idx-sign which) floor division by a sign-bounded variable divisor. */
export function xanKCgFdivVar(st: unknown, bank: unknown, bankN: unknown, terms: unknown): unknown {
  const qv = nth(1n, st);
  const rv = nth(2n, st);
  const pv = nth(3n, st);
  const isign = nth(4n, st);
  const w = nth(5n, st);
  if ((!(numberp(qv) &&
    numberp(rv) &&
    numberp(pv) &&
    terms.has(qv) &&
    terms.has(rv) &&
    terms.has(pv) &&
    numberp(isign) &&
    (isign >= 0n) &&
    (isign < bankN) &&
    numberp(w) &&
    (w >= 1n) &&
    (w <= 4n)))) {
    return null;
  } else {
    const tq = (terms.get(qv) ?? null);
    const tr = (terms.get(rv) ?? null);
    const tp = (terms.get(pv) ?? null);
    if ((!(al_eq(al_at(tq, 0n), sym("fdiv")) &&
      al_eq(al_at(tr, 0n), sym("fmod")) &&
      al_eq(al_at(tp, 0n), sym("mul")) &&
      (al_at(tq, 1n) === al_at(tr, 1n)) &&
      (al_at(tq, 2n) === al_at(tr, 2n)) &&
      (al_at(tp, 1n) === qv) &&
      (al_at(tp, 2n) === al_at(tq, 2n)) &&
      al_truthy(xanTermIsIntP(al_at(tq, 1n), terms)) &&
      al_truthy(xanTermIsIntP(al_at(tq, 2n), terms))))) {
      return null;
    } else {
      const va = al_at(tq, 1n);
      const vd = al_at(tq, 2n);
      const sb = xanKExtractUnitBound((bank.get(isign) ?? null), vd);
      const isPos = (al_bool((!(sb === null))) && (al_bool((head(sb) === -1n)) && al_bool((tail(sb) >= 1n))));
      const isNeg = (al_bool((!(sb === null))) && (al_bool((head(sb) === 1n)) && al_bool((tail(sb) >= 1n))));
      if ((!(al_truthy(isPos) || al_truthy(isNeg)))) {
        return null;
      } else if ((w === 1n)) {
        return xanLinSub(xanLinAdd(xanLinVar(pv), xanLinVar(rv)), xanLinVar(va));
      } else if ((w === 2n)) {
        return xanLinSub(xanLinVar(va), xanLinAdd(xanLinVar(pv), xanLinVar(rv)));
      } else if ((w === 3n)) {
        if (al_truthy(isPos)) {
          return xanLinVarC(rv, -1n);
        } else {
          return xanLinVar(rv);
        }
      } else {
        if (al_truthy(isPos)) {
          return xanLinLt(rv, vd);
        } else {
          return xanLinLt(vd, rv);
        }
      }
    }
  }
}

/** Kernel poly-eq / teq-le steps: an equality v1 = v2 justified by polynomial definitions or a term-equality proof. */
export function xanKCgEqStep(st: unknown, tag: unknown, bank: unknown, bankN: unknown, hypsLe: unknown, hypsTeq: unknown, terms: unknown, depth: unknown): unknown {
  const v1 = nth(1n, st);
  const v2 = nth(2n, st);
  const pf = nth(3n, st);
  const side = nth(4n, st);
  if ((numberp(side) &&
    ((side === 1n) || (side === -1n)) &&
    al_truthy((
      al_eq(tag, sym("poly-eq"))
        ? (al_truthy(xanProperListP(pf)) ? xanKCheckPolyDefEq(bank, bankN, terms, v1, v2, pf) : null)
        : (
          al_truthy(xanTermIsIntP(v1, terms))
            ? (
              al_truthy(xanTermIsIntP(v2, terms))
                ? xanKCheckTeq(hypsLe, hypsTeq, terms, pf, v1, v2, al_wrap((depth + 1n)))
                : null
            )
            : null
        )
    )))) {
    if ((side === 1n)) {
      return xanLinDiff(v1, v2);
    } else {
      return xanLinDiff(v2, v1);
    }
  } else {
    return null;
  }
}

/** Derive the linear fact of one certificate step against the current bank, or nil when the kernel rejects it. */
export function xanKCgStep(st: unknown, bank: unknown, bankN: unknown, hypsLe: unknown, hypsTeq: unknown, terms: unknown, depth: unknown): unknown {
  const tag = ((pairp(st) && al_truthy(xanProperListP(st))) ? head(st) : null);
  const n = ((pairp(st) && al_truthy(xanProperListP(st))) ? xanProperListLen(st) : 0n);
  if ((al_eq(tag, sym("comb")) &&
    (n === 2n) &&
    pairp(head(tail(st))) &&
    al_truthy(xanProperListP(head(tail(st)))))) {
    const cr = xanKEvalComb(head(tail(st)), bank, bankN, xanLinConst(0n));
    if ((head(cr) === null)) {
      return null;
    } else {
      return tail(cr);
    }
  } else if ((al_eq(tag, sym("div")) && (n === 3n))) {
    const idx = nth(1n, st);
    const d = nth(2n, st);
    if ((!(numberp(idx) && numberp(d) && (idx >= 0n) && (idx < bankN) && (d > 0n)))) {
      return null;
    } else {
      return xanLinCgDiv((bank.get(idx) ?? null), d);
    }
  } else if ((al_eq(tag, sym("mccormick")) && (n === 4n))) {
    return xanKCgMccormick(st, bank, bankN, terms);
  } else if ((al_eq(tag, sym("mul-const")) && (n === 6n))) {
    return xanKCgMulConst(st, bank, bankN, terms);
  } else if ((al_eq(tag, sym("mul-sq")) && (n === 2n))) {
    return xanKCgMulSq(st, terms);
  } else if ((al_eq(tag, sym("fdiv-c")) && (n === 3n))) {
    return xanKCgFdivC(st, terms);
  } else if ((al_eq(tag, sym("fmod-c")) && (n === 4n))) {
    return xanKCgFmodC(st, terms);
  } else if ((al_eq(tag, sym("fdiv-var")) && (n === 6n))) {
    return xanKCgFdivVar(st, bank, bankN, terms);
  } else if (((al_eq(tag, sym("poly-eq")) || al_eq(tag, sym("teq-le"))) && (n === 5n))) {
    return xanKCgEqStep(st, tag, bank, bankN, hypsLe, hypsTeq, terms, depth);
  } else {
    return null;
  }
}

/** Zero-trust kernel step replayer verifying comb, div, mccormick, mul-const, mul-sq, fdiv/fmod, poly-eq, and teq-le deductions. */
export function xanKReplayCg(steps: unknown, bank: unknown, bankN: unknown, hypsLe: unknown, hypsTeq: unknown, terms: unknown, depth: unknown): unknown {
  if ((steps === null)) {
    return cons(true, cons(bankN, bank));
  } else if ((!pairp(steps))) {
    return cons(null, null);
  } else {
    const res = xanKCgStep(head(steps), bank, bankN, hypsLe, hypsTeq, terms, depth);
    if ((res === null)) {
      return cons(null, null);
    } else {
      return xanKReplayCg(tail(steps), mapPut(bank, bankN, res), al_wrap((bankN + 1n)), hypsLe, hypsTeq, terms, depth);
    }
  }
}

/** Index the immutable hypothesis list directly for the sparse, no-derivation proof path. */
// local
function xanKHypAt(hyps: readonly unknown[], idx: bigint): unknown {
  if ((hyps === null)) {
    return null;
  } else if ((idx === 0n)) {
    return head(hyps);
  } else {
    return xanKHypAt(tail(hyps), al_wrap((idx - 1n)));
  }
}

/** Replay a single combination using the same positive integral weights and exact linear arithmetic as the bank. */
// local
function xanKCombHyps(weights: readonly unknown[], hyps: readonly unknown[], n: bigint, acc: unknown): [boolean, unknown] {
  if ((weights === null)) {
    return cons(true, acc);
  } else {
    const p = head(weights);
    if ((!(pairp(p) &&
      numberp(head(p)) &&
      numberp(tail(p)) &&
      (head(p) >= 0n) &&
      (head(p) < n) &&
      (tail(p) > 0n)))) {
      return cons(null, null);
    } else {
      const scaled = xanLinScale(xanKHypAt(hyps, head(p)), tail(p));
      return xanKCombHyps(tail(weights), hyps, n, xanLinAdd(acc, scaled));
    }
  }
}

/** Main Zero-Trust Proof Kernel Entrypoint */
export function xanKCheckRefutation(hypsLe: unknown, hypsTeq: unknown, hypsTne: unknown, terms: unknown, cert: unknown, depth: unknown): unknown {
  if (((depth > 64n) || (!pairp(cert)) || (!al_truthy(xanProperListP(cert))))) {
    return null;
  } else {
    const tag = head(cert);
    if ((al_eq(tag, sym("cg")) && (xanProperListLen(cert) === 3n))) {
      const steps = nth(1n, cert);
      const cidx = nth(2n, cert);
      if ((!(numberp(cidx) && (cidx >= 0n) && al_truthy(xanProperListP(steps))))) {
        return null;
      } else if ((steps === null)) {
        return ((cidx < xanProperListLen(hypsLe)) ? xanLinIsContraP(xanKHypAt(hypsLe, cidx)) : null);
      } else if (((tail(steps) === null) &&
        pairp(head(steps)) &&
        al_eq(caar(steps), sym("comb")) &&
        (xanProperListLen(head(steps)) === 2n) &&
        (cidx === xanProperListLen(hypsLe)))) {
        const weights = head(tail(head(steps)));
        return (
          pairp(weights)
            ? (
              al_truthy(xanProperListP(weights))
                ? (() => {
                  const r = xanKCombHyps(weights, hypsLe, cidx, xanLinConst(0n));
                  return (al_truthy(r[0]) ? xanLinIsContraP(r[1]) : null);
                })()
                : null
            )
            : null
        );
      } else {
        const loaded = xanKLoadBank(hypsLe, 0n, new Map());
        const rr = xanKReplayCg(steps, tail(loaded), head(loaded), hypsLe, hypsTeq, terms, depth);
        return (
          al_truthy(head(rr))
            ? ((cidx < head(tail(rr))) ? xanLinIsContraP((tail(tail(rr)).get(cidx) ?? null)) : null)
            : null
        );
      }
    } else if ((al_eq(tag, sym("split")) && (xanProperListLen(cert) === 5n))) {
      const lexpr = nth(1n, cert);
      const k = nth(2n, cert);
      const lcert = nth(3n, cert);
      const rcert = nth(4n, cert);
      if ((!(al_truthy(xanLinValidP(lexpr, terms)) && numberp(k)))) {
        return null;
      } else {
        const leftLe = xanLinAdd(lexpr, xanLinConst((0n - k)));
        const rightLe = xanLinAdd(xanLinNeg(lexpr), xanLinConst((k + 1n)));
        return (
          al_truthy(xanKCheckRefutation(cons(leftLe, hypsLe), hypsTeq, hypsTne, terms, lcert, al_wrap((depth + 1n))))
            ? xanKCheckRefutation(cons(rightLe, hypsLe), hypsTeq, hypsTne, terms, rcert, al_wrap((depth + 1n)))
            : null
        );
      }
    } else if ((al_eq(tag, sym("teq-contra")) && (xanProperListLen(cert) === 4n))) {
      const t1 = nth(1n, cert);
      const t2 = nth(2n, cert);
      const epf = nth(3n, cert);
      return (
        numberp(t1)
          ? (
            numberp(t2)
              ? (
                al_truthy(xanPairMemSymP(hypsTne, t1, t2))
                  ? xanKCheckTeq(hypsLe, hypsTeq, terms, epf, t1, t2, al_wrap((depth + 1n)))
                  : null
              )
              : null
          )
          : null
      );
    } else if ((al_eq(tag, sym("ctor-disjoint")) && (xanProperListLen(cert) === 4n))) {
      const t1 = nth(1n, cert);
      const t2 = nth(2n, cert);
      const epf = nth(3n, cert);
      return (
        numberp(t1)
          ? (
            numberp(t2)
              ? (
                al_truthy(xanTermsDisjointP(t1, t2, terms))
                  ? xanKCheckTeq(hypsLe, hypsTeq, terms, epf, t1, t2, al_wrap((depth + 1n)))
                  : null
              )
              : null
          )
          : null
      );
    } else {
      return null;
    }
  }
}

/** Append a directed equality-proof edge to one node's adjacency list in the CC proof graph. */
export function xanSAdjAddOne(adj: unknown, a: unknown, b: unknown, pf: unknown): unknown {
  return mapPut(adj, a, cons(cons(b, pf), (adj.get(a) ?? null)));
}

/** Insert a bidirectional equality proof edge (forward and sym) into the CC proof graph. */
export function xanSAdjAdd(adj: unknown, a: unknown, b: unknown, pf: unknown): unknown {
  if ((a === b)) {
    return adj;
  } else {
    return xanSAdjAddOne(xanSAdjAddOne(adj, a, b, pf), b, a, [sym("sym"), pf]);
  }
}

/** Seed the congruence-closure proof graph with all path term-equality hypotheses. */
export function xanSCcInitHyps(hypsTeq: unknown, adj: unknown): unknown {
  if ((hypsTeq === null)) {
    return adj;
  } else {
    const p = head(hypsTeq);
    return xanSCcInitHyps(tail(hypsTeq), xanSAdjAdd(adj, head(p), tail(p), [sym("hyp")]));
  }
}

/** O(1) amortized two-stack BFS shortest path from src to dst in adj -> proof or nil */
export function xanSCcBfsStep(edges: unknown, cur: bigint, pf: unknown, qfront: unknown, qback: unknown, dst: bigint, adj: unknown, visited: XanIntuset): unknown {
  if ((!(edges === null))) {
    const e = head(edges);
    const nxt = head(e);
    const epf = tail(e);
    if (visited.has(nxt)) {
      return xanSCcBfsStep(tail(edges), cur, pf, qfront, qback, dst, adj, visited);
    } else {
      const npf = (al_eq(head(pf), sym("refl")) ? epf : [sym("trans"), cur, pf, epf]);
      if ((nxt === dst)) {
        return npf;
      } else {
        return xanSCcBfsStep(tail(edges), cur, pf, qfront, cons(cons(nxt, npf), qback), dst, adj, mapPut(visited, nxt, true));
      }
    }
  } else if ((!(qfront === null))) {
    const item = head(qfront);
    const ncur = head(item);
    const npf = tail(item);
    if ((ncur === dst)) {
      return npf;
    } else {
      return xanSCcBfsStep((adj.get(ncur) ?? null), ncur, npf, tail(qfront), qback, dst, adj, visited);
    }
  } else if ((!(qback === null))) {
    const nf = reverse(qback);
    const item = head(nf);
    const ncur = head(item);
    const npf = tail(item);
    if ((ncur === dst)) {
      return npf;
    } else {
      return xanSCcBfsStep((adj.get(ncur) ?? null), ncur, npf, tail(nf), null, dst, adj, visited);
    }
  } else {
    return null;
  }
}

/** Query the CC proof graph for a shortest certified term-equality proof between two term IDs. */
export function xanSCcFindProof(adj: unknown, src: unknown, dst: unknown): unknown {
  if ((src === dst)) {
    return [sym("refl"), src];
  } else if (((al_len(adj) === 0n) || ((adj.get(src) ?? null) === null) || ((adj.get(dst) ?? null) === null))) {
    return null;
  } else {
    const v0: XanIntuset = mapPut(new Map(), src, true);
    return xanSCcBfsStep((adj.get(src) ?? null), src, [sym("refl"), src], null, null, dst, adj, v0);
  }
}

/** Add struct-proj edges directly from terms table */
export function xanSCcAddStructProjs(tids: unknown, terms: unknown, adj: unknown): unknown {
  if ((tids === null)) {
    return adj;
  } else {
    const tid = head(tids);
    const td = (terms.get(tid) ?? null);
    if ((al_eq(al_at(td, 0n), sym("app")) &&
      pairp(al_at(td, 1n)) &&
      al_eq(head(al_at(td, 1n)), sym("sget")) &&
      (xanProperListLen(al_at(td, 2n)) === 1n))) {
      const op = tail(al_at(td, 1n));
      const sn = head(op);
      const fi = tail(op);
      const arg = head(al_at(td, 2n));
      if (terms.has(arg)) {
        const da = (terms.get(arg) ?? null);
        if ((al_eq(al_at(da, 0n), sym("app")) &&
          pairp(al_at(da, 1n)) &&
          al_eq(head(al_at(da, 1n)), sym("smake")) &&
          al_eq(tail(al_at(da, 1n)), sn) &&
          (fi < xanProperListLen(al_at(da, 2n))))) {
          return xanSCcAddStructProjs(tail(tids), terms, xanSAdjAdd(adj, tid, nth(fi, al_at(da, 2n)), [sym("struct-proj"), fi]));
        } else {
          return xanSCcAddStructProjs(tail(tids), terms, adj);
        }
      } else {
        return xanSCcAddStructProjs(tail(tids), terms, adj);
      }
    } else {
      return xanSCcAddStructProjs(tail(tids), terms, adj);
    }
  }
}

/** Group app terms by (op . kind), preserving deterministic first-seen tid order (never merging distinct kinds). */
export function xanSCcGroupAppsLoop(tids: unknown, terms: unknown, acc: unknown, opOrder: unknown): unknown {
  if ((tids === null)) {
    return cons(acc, opOrder);
  } else {
    const tid = head(tids);
    const td = (terms.get(tid) ?? null);
    if (al_eq(al_at(td, 0n), sym("app"))) {
      const key = cons(al_at(td, 1n), al_at(td, 3n));
      const old = (acc.get(key) ?? null);
      const ord1 = ((old === null) ? cons(key, opOrder) : opOrder);
      return xanSCcGroupAppsLoop(tail(tids), terms, mapPut(acc, key, cons(tid, old)), ord1);
    } else {
      return xanSCcGroupAppsLoop(tail(tids), terms, acc, opOrder);
    }
  }
}

/** Keep only operator buckets with at least two application terms since singleton buckets can never form a congruence pair. */
export function xanSCcMultiBuckets(ks: unknown, opmap: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const b = (opmap.get(head(ks)) ?? null);
    if ((pairp(b) && pairp(tail(b)))) {
      return xanSCcMultiBuckets(tail(ks), opmap, cons(reverse(b), acc));
    } else {
      return xanSCcMultiBuckets(tail(ks), opmap, acc);
    }
  }
}

/** Group application term IDs by operator symbol and discard singletons to accelerate congruence-closure pair scanning. */
export function xanSCcBuildBuckets(tids: unknown, terms: unknown): unknown {
  const gr = xanSCcGroupAppsLoop(tids, terms, new Map(), null);
  return xanSCcMultiBuckets(tail(gr), head(gr), null);
}

/**
 * Congruence closure step over app terms
 * Collect CC equality proofs for every corresponding pair of arguments to derive a 'congr edge.
 */
export function xanSCcArgsProofs(a1: unknown, a2: unknown, adj: unknown, acc: unknown): unknown {
  if (((a1 === null) && (a2 === null))) {
    return cons(true, reverse(acc));
  } else if (((a1 === null) || (a2 === null))) {
    return cons(null, null);
  } else {
    const p = xanSCcFindProof(adj, head(a1), head(a2));
    if ((p === null)) {
      return cons(null, null);
    } else {
      return xanSCcArgsProofs(tail(a1), tail(a2), adj, cons(p, acc));
    }
  }
}

/** Propagate ADT constructor injectivity by adding 'ctor-inj proof edges between fields of equal constructor terms. */
export function xanSCcInjFields(c1: unknown, c2: unknown, a1: unknown, a2: unknown, idx: unknown, eqC: unknown, adj: unknown, changed: unknown): unknown {
  if (((a1 === null) || (a2 === null))) {
    return cons(adj, changed);
  } else {
    const u1 = head(a1);
    const u2 = head(a2);
    if ((xanSCcFindProof(adj, u1, u2) === null)) {
      return xanSCcInjFields(c1, c2, tail(a1), tail(a2), al_wrap((idx + 1n)), eqC, xanSAdjAdd(adj, u1, u2, [sym("ctor-inj"), c1, c2, idx, eqC]), true);
    } else {
      return xanSCcInjFields(c1, c2, tail(a1), tail(a2), al_wrap((idx + 1n)), eqC, adj, changed);
    }
  }
}

/** Check one pair of matching-operator app terms for constructor injectivity or congruence closure. */
export function xanSCcPairStep(id1: unknown, d1: unknown, rest: unknown, terms: unknown, adj: unknown, changed: unknown): unknown {
  if ((rest === null)) {
    return cons(adj, changed);
  } else {
    const id2 = head(rest);
    const d2 = (terms.get(id2) ?? null);
    const existing = xanSCcFindProof(adj, id1, id2);
    if ((!(existing === null))) {
      if ((pairp(al_at(d1, 1n)) && al_eq(head(al_at(d1, 1n)), sym("ctor")))) {
        const ir = xanSCcInjFields(id1, id2, al_at(d1, 2n), al_at(d2, 2n), 0n, existing, adj, changed);
        return xanSCcPairStep(id1, d1, tail(rest), terms, head(ir), tail(ir));
      } else {
        return xanSCcPairStep(id1, d1, tail(rest), terms, adj, changed);
      }
    } else {
      const ar = xanSCcArgsProofs(al_at(d1, 2n), al_at(d2, 2n), adj, null);
      if (al_truthy(head(ar))) {
        return xanSCcPairStep(id1, d1, tail(rest), terms, xanSAdjAdd(adj, id1, id2, [sym("congr"), tail(ar)]), true);
      } else {
        return xanSCcPairStep(id1, d1, tail(rest), terms, adj, changed);
      }
    }
  }
}

/** Run one pairwise congruence-discovery pass over a single operator bucket, adding newly justified equality edges to `adj`. */
export function xanSCcRoundBucket(tids: unknown, terms: unknown, adj: unknown, changed: unknown): unknown {
  if (((tids === null) || (tail(tids) === null))) {
    return cons(adj, changed);
  } else {
    const id1 = head(tids);
    const d1 = (terms.get(id1) ?? null);
    const pr = xanSCcPairStep(id1, d1, tail(tids), terms, adj, changed);
    return xanSCcRoundBucket(tail(tids), terms, head(pr), tail(pr));
  }
}

/** Execute one congruence-closure round across all multi-term operator buckets and report whether any equality was added. */
export function xanSCcRoundBuckets(buckets: unknown, terms: unknown, adj: unknown, changed: unknown): unknown {
  if ((buckets === null)) {
    return cons(adj, changed);
  } else {
    const br = xanSCcRoundBucket(head(buckets), terms, adj, changed);
    return xanSCcRoundBuckets(tail(buckets), terms, head(br), tail(br));
  }
}

/** Repeat bucketed congruence-closure rounds up to `rounds` iterations until a fixed point is reached. */
export function xanSCcSaturateBuckets(buckets: unknown, terms: unknown, adj: unknown, rounds: unknown): unknown {
  if (((buckets === null) || (rounds <= 0n))) {
    return adj;
  } else {
    const r = xanSCcRoundBuckets(buckets, terms, adj, null);
    if ((tail(r) === null)) {
      return head(r);
    } else {
      return xanSCcSaturateBuckets(buckets, terms, head(r), al_wrap((rounds - 1n)));
    }
  }
}

/** Scan disequality hypotheses for any pair proved equal in CC, emitting a 'teq-contra certificate. */
export function xanSCcCheckTne(hypsTne: unknown, adj: unknown): unknown {
  if ((hypsTne === null)) {
    return null;
  } else {
    const p = head(hypsTne);
    const pf = xanSCcFindProof(adj, head(p), tail(p));
    if ((!(pf === null))) {
      return [sym("teq-contra"), head(p), tail(p), pf];
    } else {
      return xanSCcCheckTne(tail(hypsTne), adj);
    }
  }
}

/** Search for a CC equality proof between one term and any later semantically disjoint term. */
export function xanSCcCheckDisjointInner(id1: unknown, rest: unknown, terms: unknown, adj: unknown): unknown {
  if ((rest === null)) {
    return null;
  } else {
    const id2 = head(rest);
    if (al_truthy(xanTermsDisjointP(id1, id2, terms))) {
      const pf = xanSCcFindProof(adj, id1, id2);
      if ((!(pf === null))) {
        return [sym("ctor-disjoint"), id1, id2, pf];
      } else {
        return xanSCcCheckDisjointInner(id1, tail(rest), terms, adj);
      }
    } else {
      return xanSCcCheckDisjointInner(id1, tail(rest), terms, adj);
    }
  }
}

/** Check all pairs in a term list for disjoint-constructor/constant conflicts connected in the congruence graph. */
export function xanSCcCheckDisjointList(tids: unknown, terms: unknown, adj: unknown): unknown {
  if (((tids === null) || (tail(tids) === null))) {
    return null;
  } else {
    const r = xanSCcCheckDisjointInner(head(tids), tail(tids), terms, adj);
    if ((!(r === null))) {
      return r;
    } else {
      return xanSCcCheckDisjointList(tail(tids), terms, adj);
    }
  }
}

/** Scan all term pairs for a CC equality between distinct constructors/literals, emitting 'ctor-disjoint. */
export function xanSCcCheckDisjoint(tids: unknown, terms: unknown, adj: unknown): unknown {
  if ((al_len(adj) === 0n)) {
    return null;
  } else {
    return xanSCcCheckDisjointList(mapKeys(adj), terms, adj);
  }
}

/** Collect connected int pairs from CC to bridge into LIA */
export function xanSCcCollectIntEqsInner(id1: unknown, rest: unknown, terms: unknown, adj: unknown, acc: unknown): unknown {
  if ((rest === null)) {
    return acc;
  } else {
    const id2 = head(rest);
    if (al_truthy(xanTermIsIntP(id2, terms))) {
      const pf = xanSCcFindProof(adj, id1, id2);
      if ((!(pf === null))) {
        return xanSCcCollectIntEqsInner(id1, tail(rest), terms, adj, cons([id1, id2, pf], acc));
      } else {
        return xanSCcCollectIntEqsInner(id1, tail(rest), terms, adj, acc);
      }
    } else {
      return xanSCcCollectIntEqsInner(id1, tail(rest), terms, adj, acc);
    }
  }
}

/** Collect integer-typed term pairs made equal by congruence closure for Nelson-Oppen propagation into the LIA solver. */
export function xanSCcCollectIntEqsList(tids: unknown, terms: unknown, adj: unknown, acc: unknown): unknown {
  if (((tids === null) || (tail(tids) === null))) {
    return acc;
  } else {
    const id1 = head(tids);
    if (al_truthy(xanTermIsIntP(id1, terms))) {
      return xanSCcCollectIntEqsList(tail(tids), terms, adj, xanSCcCollectIntEqsInner(id1, tail(tids), terms, adj, acc));
    } else {
      return xanSCcCollectIntEqsList(tail(tids), terms, adj, acc);
    }
  }
}

/** Harvest all CC-proved equalities between integer-typed terms to bridge into the LIA solver. */
export function xanSCcCollectIntEqs(tids: unknown, terms: unknown, adj: unknown, acc: unknown): unknown {
  if ((al_len(adj) === 0n)) {
    return acc;
  } else {
    return xanSCcCollectIntEqsList(mapKeys(adj), terms, adj, acc);
  }
}

/**
 * Solver state: (vec mixes bank-n steps-rev active step-limit)
 * The solver never reads bank rows back (live rows travel in `active` as (idx . lin), and the kernel rebuilds its
 * own bank from the hypotheses and steps), so only bank-n, the index the next derived row takes, is tracked. Slot 0
 * holds the read-only per-refutation term weight table of xan-s-make-mixes.
 * Append a derived linear inequality and its kernel-checkable proof step at the next CG bank index.
 */
export function xanSEmitStep(st: unknown, step: unknown, lin: unknown): unknown {
  const mixes = al_at(st, 0n);
  const bn = al_at(st, 1n);
  const srev = al_at(st, 2n);
  const act = al_at(st, 3n);
  const lim = al_at(st, 4n);
  return [mixes, al_wrap((bn + 1n)), cons(step, srev), cons(cons(bn, lin), act), lim];
}

/** Load inequalities in bank order, or return the first constant contradiction without building its suffix. */
// local
function xanSLoadHyps(hyps: readonly unknown[], idx: bigint, mixes: bigint[], actRev: readonly unknown[]): unknown {
  if ((hyps === null)) {
    return cons(null, [mixes, idx, null, reverse(actRev), 6000n]);
  } else {
    const h = head(hyps);
    if (al_truthy(xanLinIsContraP(h))) {
      return cons(idx, null);
    } else {
      return xanSLoadHyps(tail(hyps), al_wrap((idx + 1n)), mixes, cons(cons(idx, h), actRev));
    }
  }
}

/** Inject CC int equalities into CG bank */
export function xanSInjectCcEqs(eqs: unknown, st: unknown): unknown {
  if ((eqs === null)) {
    return st;
  } else {
    const e = head(eqs);
    const v1 = al_at(e, 0n);
    const v2 = al_at(e, 1n);
    const pf = al_at(e, 2n);
    const st1 = xanSEmitStep(st, [sym("teq-le"), v1, v2, pf, 1n], xanLinDiff(v1, v2));
    const st2 = xanSEmitStep(st1, [sym("teq-le"), v1, v2, pf, -1n], xanLinDiff(v2, v1));
    return xanSInjectCcEqs(tail(eqs), st2);
  }
}

/**
 * Inject fdiv-c, fmod-c, mul-sq axioms for terms in terms table
 * Find the matching constant-divisor 'fdiv-c term ID paired with an 'fmod-c remainder term.
 */
export function xanSFindFdivCPair(tids: unknown, terms: unknown, va: unknown, d: unknown): unknown {
  if ((tids === null)) {
    return null;
  } else {
    const tid = head(tids);
    const td = (terms.get(tid) ?? null);
    if ((al_eq(al_at(td, 0n), sym("fdiv-c")) && (al_at(td, 1n) === va) && (al_at(td, 2n) === d))) {
      return tid;
    } else {
      return xanSFindFdivCPair(tail(tids), terms, va, d);
    }
  }
}

/** Emit kernel-checkable mul-sq, fdiv-c, and fmod-c defining inequalities for static nonlinear terms. */
export function xanSInjectStaticNl(tids: unknown, allTids: unknown, terms: unknown, st: unknown): unknown {
  if ((tids === null)) {
    return st;
  } else {
    const tid = head(tids);
    const td = (terms.get(tid) ?? null);
    const tag = al_at(td, 0n);
    if ((al_eq(tag, sym("mul")) && (al_at(td, 1n) === al_at(td, 2n)))) {
      return xanSInjectStaticNl(tail(tids), allTids, terms, xanSEmitStep(st, [sym("mul-sq"), tid], xanLinVarC(tid, -1n)));
    } else if (al_eq(tag, sym("fdiv-c"))) {
      const va = al_at(td, 1n);
      const d = al_at(td, 2n);
      if ((d === 0n)) {
        return xanSInjectStaticNl(tail(tids), allTids, terms, st);
      } else {
        const l1 = (
          (d > 0n)
            ? xanLinSub(xanLinVarC(tid, d), xanLinVar(va))
            : xanLinSub(xanLinVar(va), xanLinVarC(tid, d))
        );
        const l2 = (
          (d > 0n)
            ? xanLinAdd(xanLinSub(xanLinVar(va), xanLinVarC(tid, d)), xanLinConst((1n - d)))
            : xanLinAdd(xanLinSub(xanLinVarC(tid, d), xanLinVar(va)), xanLinConst((d + 1n)))
        );
        const st1 = xanSEmitStep(st, [sym("fdiv-c"), tid, 1n], l1);
        const st2 = xanSEmitStep(st1, [sym("fdiv-c"), tid, 2n], l2);
        return xanSInjectStaticNl(tail(tids), allTids, terms, st2);
      }
    } else if (al_eq(tag, sym("fmod-c"))) {
      const va = al_at(td, 1n);
      const d = al_at(td, 2n);
      const qv = ((d === 0n) ? null : xanSFindFdivCPair(allTids, terms, va, d));
      if ((qv === null)) {
        return xanSInjectStaticNl(tail(tids), allTids, terms, st);
      } else {
        const l1 = xanLinAdd(xanLinDiff(tid, va), xanLinVarC(qv, d));
        const l2 = xanLinSub(xanLinDiff(va, tid), xanLinVarC(qv, d));
        const l3 = ((d > 0n) ? xanLinVarC(tid, -1n) : xanLinVar(tid));
        const l4 = (
          (d > 0n)
            ? xanLinAdd(xanLinVar(tid), xanLinConst((1n - d)))
            : xanLinAdd(xanLinVarC(tid, -1n), xanLinConst((d + 1n)))
        );
        const st1 = xanSEmitStep(st, [sym("fmod-c"), tid, qv, 1n], l1);
        const st2 = xanSEmitStep(st1, [sym("fmod-c"), tid, qv, 2n], l2);
        const st3 = xanSEmitStep(st2, [sym("fmod-c"), tid, qv, 3n], l3);
        const st4 = xanSEmitStep(st3, [sym("fmod-c"), tid, qv, 4n], l4);
        return xanSInjectStaticNl(tail(tids), allTids, terms, st4);
      }
    } else {
      return xanSInjectStaticNl(tail(tids), allTids, terms, st);
    }
  }
}

/**
 * GCD normalize active list & deduplicate/subsume identical coeff vectors (keep max c0)
 * Rows below the watermark `wm` already passed this loop (gcd 1, neither contradiction nor tautology) and rows are
 * immutable, so they are kept as is without recomputing the gcd; every row at or above `wm` is new since that pass.
 */
export function xanSGcdNormLoop(act: unknown, mixes: unknown, bn: unknown, srev: unknown, outAct: unknown, wm: bigint): unknown {
  if ((act === null)) {
    return [null, mixes, bn, srev, reverse(outAct)];
  } else {
    const item = head(act);
    const idx = head(item);
    const lin = tail(item);
    if ((idx < wm)) {
      return xanSGcdNormLoop(tail(act), mixes, bn, srev, cons(item, outAct), wm);
    } else if ((tail(lin) === null)) {
      if ((head(lin) > 0n)) {
        return [idx, mixes, bn, srev, outAct];
      } else {
        return xanSGcdNormLoop(tail(act), mixes, bn, srev, outAct, wm);
      }
    } else {
      const g = xanSCoeffsGcd(tail(lin), 0n);
      if ((g > 1n)) {
        const nlin = cons(xanCeilDiv(head(lin), g), xanLinDivCoeffs(tail(lin), g, null));
        if ((!(tail(nlin) === null))) {
          return xanSGcdNormLoop(tail(act), mixes, al_wrap((bn + 1n)), cons([sym("div"), idx, g], srev), cons(cons(bn, nlin), outAct), wm);
        } else if ((head(nlin) > 0n)) {
          return [bn, mixes, al_wrap((bn + 1n)), cons([sym("div"), idx, g], srev), outAct];
        } else {
          return xanSGcdNormLoop(tail(act), mixes, bn, srev, outAct, wm);
        }
      } else {
        return xanSGcdNormLoop(tail(act), mixes, bn, srev, cons(item, outAct), wm);
      }
    }
  }
}

/**
 * The exact gcd of a nonempty coefficient list (as xan-lin-coeffs-gcd), stopping at the first unit coefficient or
 * unit partial gcd; g is the gcd so far (0 to start).
 */
// local
function xanSCoeffsGcd(cs: readonly unknown[], g: unknown): unknown {
  if ((cs === null)) {
    return g;
  } else {
    const c = tail(head(cs));
    if ((al_eq(c, 1n) || al_eq(c, -1n))) {
      return 1n;
    } else {
      const ac = ((c < 0n) ? (0n - c) : c);
      const ng = ((g === 0n) ? ac : ((ac === 0n) ? g : xanGcdLoop(g, ac)));
      if ((ng === 1n)) {
        return 1n;
      } else {
        return xanSCoeffsGcd(tail(cs), ng);
      }
    }
  }
}

/** Pseudo-random direction-hash weight of a small term ID (xorshift-multiply mix). */
// local
function xanSVarMix(v: bigint): bigint {
  const x1 = al_wrap((al_wrap((v + 40503n)) * 1024819115206086677n));
  const x2 = (x1 ^ (x1 >> 29n));
  const x3 = al_wrap((x2 * 945431628472861957n));
  return (x3 ^ (x3 >> 31n));
}

/** Fill slots v..n-1 of a weight table with xan-s-var-mix. */
// local
/** @unique tb: !i64-vec, -> !i64-vec */
function xanSFillMixes(tb: bigint[], v: bigint, n: bigint): bigint[] {
  if ((v >= n)) {
    return tb;
  } else {
    return xanSFillMixes(mapPut(tb, v, xanSVarMix(v)), al_wrap((v + 1n)), n);
  }
}

/**
 * Per-refutation table of the direction-hash weight of every term ID below n (at least one slot). It rides in solver
 * state slot 0, and its length also bounds the term IDs counted in a vector by xan-s-count-signs-fused.
 */
// local
function xanSMakeMixes(n: bigint): bigint[] {
  const m = ((n > 0n) ? n : 1n);
  return xanSFillMixes(new Array(al_idx(m)).fill(0n), 0n, m);
}

/**
 * Linear direction hash sum(c_i * mix(v_i)) of a coefficient vector in wrapping fixnum arithmetic (mix read from the
 * table for IDs it covers), so the opposite vector hashes to the exact negation. Returns nil unless every term ID and
 * coefficient is an exact integer strictly inside (-2^40, 2^40) (other vectors take the structural path).
 */
// local
function xanSCsHash(cs: readonly unknown[], mixes: bigint[], h: bigint): unknown {
  if ((cs === null)) {
    return h;
  } else {
    const p = head(cs);
    const v = head(p);
    const c = tail(p);
    if ((numberp(v) &&
      numberp(c) &&
      (v > -1099511627776n) &&
      (v < 1099511627776n) &&
      (c > -1099511627776n) &&
      (c < 1099511627776n))) {
      return xanSCsHash(tail(cs), mixes, al_wrap((h + al_wrap((c * (((v >= 0n) && (v < al_len(mixes))) ? al_at(mixes, v) : xanSVarMix(v)))))));
    } else {
      return null;
    }
  }
}

/** True when two small-valued coefficient vectors are identical term by term (exact `equal` on hashed vectors). */
// local
function xanSCsEqP(a: readonly unknown[], b: readonly unknown[]): boolean {
  if ((a === null)) {
    return al_bool((b === null));
  } else if ((b === null)) {
    return null;
  } else {
    const pa = head(a);
    const pb = head(b);
    if (((head(pa) === head(pb)) && (tail(pa) === tail(pb)))) {
      return xanSCsEqP(tail(a), tail(b));
    } else {
      return null;
    }
  }
}

/** True when small-valued vector b is exactly the negation of a (same term IDs, opposite coefficients). */
// local
function xanSCsNegP(a: readonly unknown[], b: readonly unknown[]): boolean {
  if ((a === null)) {
    return al_bool((b === null));
  } else if ((b === null)) {
    return null;
  } else {
    const pa = head(a);
    const pb = head(b);
    if (((head(pa) === head(pb)) && (al_wrap((tail(pa) + tail(pb))) === 0n))) {
      return xanSCsNegP(tail(a), tail(b));
    } else {
      return null;
    }
  }
}

/**
 * Table slot where probing for a vector with direction hash h starts: a final xorshift-multiply avalanche (the linear
 * hash keeps the low-bit patterns of its coefficients) masked to the table size.
 */
// local
function xanSSlot(h: bigint, mask: bigint): bigint {
  const x = al_wrap(((h ^ (h >> 31n)) * 945431628472861957n));
  return ((x ^ (x >> 29n)) & mask);
}

/** Smallest power of two m >= 2n (from the given start): an open-addressing table that is at most half full. */
// local
function xanSTableSize(n: bigint, m: bigint): bigint {
  if ((m >= al_wrap((2n * n)))) {
    return m;
  } else {
    return xanSTableSize(n, al_wrap((m * 2n)));
  }
}

/**
 * One open-addressing pass of the direction dedup. Small vectors live in `tbl` (2^k slots, linear probing), each slot
 * holding 1 + the position in `rows` of the current best row of one exact coefficient vector (0 = empty slot); any
 * other vector keeps its exact structural key in `slow`. A vector and its negation always take the same path. Modes:
 * 0 starts row p, 1 probes from slot s for the opposite vector, 2 probes from slot s for the same vector (s2 is where
 * the same-vector probe starts). `key-order` collects the slot (or structural key) of every distinct vector, newest
 * first.
 */
// local
/** @unique tbl: !i64-vec */
function xanSDedupTblLoop(act: readonly unknown[], mixes: bigint[], p: bigint, tbl: bigint[], rows: readonly unknown[], mask: bigint, slow: XanAnyumap, keyOrder: readonly unknown[], mode: bigint, s: bigint, s2: bigint): unknown {
  if ((act === null)) {
    return cons(null, xanSDedupCollect(keyOrder, tbl, rows, slow, null));
  } else if ((mode === 0n)) {
    const item = head(act);
    const lin = tail(item);
    const cs = tail(lin);
    const hh = xanSCsHash(cs, mixes, 0n);
    if ((hh === null)) {
      const opp = (slow.get(xanLinNegCoeffs(cs, null)) ?? null);
      if (((!(opp === null)) && ((head(lin) + head(tail(opp))) > 0n))) {
        return cons(cons(item, opp), null);
      } else {
        const prev = (slow.get(cs) ?? null);
        if ((prev === null)) {
          return xanSDedupTblLoop(tail(act), mixes, al_wrap((p + 1n)), tbl, rows, mask, mapPut(slow, cs, item), cons(cs, keyOrder), 0n, 0n, 0n);
        } else if ((head(lin) > head(tail(prev)))) {
          return xanSDedupTblLoop(tail(act), mixes, al_wrap((p + 1n)), tbl, rows, mask, mapPut(slow, cs, item), keyOrder, 0n, 0n, 0n);
        } else {
          return xanSDedupTblLoop(tail(act), mixes, al_wrap((p + 1n)), tbl, rows, mask, slow, keyOrder, 0n, 0n, 0n);
        }
      }
    } else {
      return xanSDedupTblLoop(act, mixes, p, tbl, rows, mask, slow, keyOrder, 1n, xanSSlot(al_wrap((0n - hh)), mask), xanSSlot(hh, mask));
    }
  } else if ((mode === 1n)) {
    const v = al_at(tbl, s);
    if ((v === 0n)) {
      return xanSDedupTblLoop(act, mixes, p, tbl, rows, mask, slow, keyOrder, 2n, s2, s2);
    } else {
      const r = al_at(rows, al_wrap((v - 1n)));
      const item = head(act);
      if ((!(al_truthy(xanSCsNegP(tail(tail(r)), tail(tail(item))))))) {
        return xanSDedupTblLoop(act, mixes, p, tbl, rows, mask, slow, keyOrder, 1n, (al_wrap((s + 1n)) & mask), s2);
      } else if (((head(tail(item)) + head(tail(r))) > 0n)) {
        return cons(cons(item, r), null);
      } else {
        return xanSDedupTblLoop(act, mixes, p, tbl, rows, mask, slow, keyOrder, 2n, s2, s2);
      }
    }
  } else {
    const v = al_at(tbl, s);
    if ((v === 0n)) {
      return xanSDedupTblLoop(tail(act), mixes, al_wrap((p + 1n)), mapPut(tbl, s, al_wrap((p + 1n))), rows, mask, slow, cons(s, keyOrder), 0n, 0n, 0n);
    } else {
      const r = al_at(rows, al_wrap((v - 1n)));
      const item = head(act);
      if ((!(al_truthy(xanSCsEqP(tail(tail(r)), tail(tail(item))))))) {
        return xanSDedupTblLoop(act, mixes, p, tbl, rows, mask, slow, keyOrder, 2n, (al_wrap((s + 1n)) & mask), s2);
      } else if ((head(tail(item)) > head(tail(r)))) {
        return xanSDedupTblLoop(tail(act), mixes, al_wrap((p + 1n)), mapPut(tbl, s, al_wrap((p + 1n))), rows, mask, slow, keyOrder, 0n, 0n, 0n);
      } else {
        return xanSDedupTblLoop(tail(act), mixes, al_wrap((p + 1n)), tbl, rows, mask, slow, keyOrder, 0n, 0n, 0n);
      }
    }
  }
}

/** Materialize the deduplicated active inequality list (final best row per vector) in first-occurrence order. */
// local
/** @unique tbl: !i64-vec */
function xanSDedupCollect(keys: readonly unknown[], tbl: bigint[], rows: readonly unknown[], slow: XanAnyumap, acc: readonly unknown[]): readonly unknown[] {
  if ((keys === null)) {
    return acc;
  } else {
    const k = head(keys);
    const row = (numberp(k) ? al_at(rows, al_wrap((al_at(tbl, k) - 1n))) : (slow.get(k) ?? null));
    return xanSDedupCollect(tail(keys), tbl, rows, slow, cons(row, acc));
  }
}

/**
 * Deduplicate active inequalities sharing the same coefficient vector, keeping only the tightest constant term (the
 * first row on ties) at the vector's first position. Returns (cons nil rows), or (cons (cons row opp) nil) for the
 * first row whose opposite vector's current best makes the constant sum positive.
 */
export function xanSDedupActive(act: readonly unknown[], mixes: bigint[]): unknown {
  const n = xanProperListLen(act);
  if ((n === 0n)) {
    return cons(null, null);
  } else {
    const m = xanSTableSize(n, 8n);
    return xanSDedupTblLoop(act, mixes, 0n, new Array(al_idx(m)).fill(0n), vec(...act), al_wrap((m - 1n)), new Map(), null, 0n, 0n, 0n);
  }
}

/** Returns (cons contra-idx-or-nil updated-st); rows of st with bank index below wm are already normalized. */
export function xanSNormAndDedup(st: unknown, wm: bigint): unknown {
  const nr = xanSGcdNormLoop(al_at(st, 3n), al_at(st, 0n), al_at(st, 1n), al_at(st, 2n), null, wm);
  if ((!(al_at(nr, 0n) === null))) {
    return cons(al_at(nr, 0n), [al_at(nr, 1n), al_at(nr, 2n), al_at(nr, 3n), null, al_at(st, 4n)]);
  } else {
    const dr = xanSDedupActive(al_at(nr, 4n), al_at(st, 0n));
    if ((!(head(dr) === null))) {
      const pair = head(dr);
      const it1 = head(pair);
      const it2 = tail(pair);
      const bn = al_at(nr, 2n);
      const step = [sym("comb"), [cons(head(it1), 1n), cons(head(it2), 1n)]];
      return cons(bn, [al_at(nr, 1n), al_wrap((bn + 1n)), cons(step, al_at(nr, 3n)), null, al_at(st, 4n)]);
    } else {
      return cons(null, [al_at(nr, 1n), al_at(nr, 2n), al_at(nr, 3n), tail(dr), al_at(st, 4n)]);
    }
  }
}

/**
 * Collect tightest unit single-var bounds from active:
 * lo-map: v -> (cons k idx) meaning -v + k <= 0 (v >= k)
 * hi-map: v -> (cons k idx) meaning  v + k <= 0 (v <= -k)
 */
export function xanSCollectBounds(act: readonly unknown[], lom: XanIntanyumap, him: XanIntanyumap): unknown {
  if ((act === null)) {
    return cons(lom, him);
  } else {
    const item = head(act);
    const idx = head(item);
    const lin = tail(item);
    const cs = tail(lin);
    if ((pairp(cs) && (tail(cs) === null))) {
      const v = head(head(cs));
      const s = tail(head(cs));
      const k = head(lin);
      if ((s === -1n)) {
        const old = (lom.get(v) ?? null);
        if (((old === null) || (k > head(old)))) {
          return xanSCollectBounds(tail(act), mapPut(lom, v, cons(k, idx)), him);
        } else {
          return xanSCollectBounds(tail(act), lom, him);
        }
      } else if ((s === 1n)) {
        const old = (him.get(v) ?? null);
        if (((old === null) || (k > head(old)))) {
          return xanSCollectBounds(tail(act), lom, mapPut(him, v, cons(k, idx)));
        } else {
          return xanSCollectBounds(tail(act), lom, him);
        }
      } else {
        return xanSCollectBounds(tail(act), lom, him);
      }
    } else {
      return xanSCollectBounds(tail(act), lom, him);
    }
  }
}

/**
 * Emit McCormick + mul-const + fdiv-var steps using discovered bounds
 * Emit one McCormick bilinear envelope inequality for a 'mul term from a pair of unit bounds on its factors.
 */
export function xanSEmitOneMccormick(mv: unknown, va: unknown, vb: unknown, b1: unknown, s1: unknown, b2: unknown, s2: unknown, st: unknown, done: unknown): unknown {
  if (((b1 === null) || (b2 === null))) {
    return cons(st, done);
  } else {
    const i1 = tail(b1);
    const k1 = head(b1);
    const i2 = tail(b2);
    const k2 = head(b2);
    const dk = ("mc:" + al_str(mv) + ":" + al_str(i1) + ":" + al_str(i2));
    if (done.has(dk)) {
      return cons(st, done);
    } else {
      const l0 = xanLinConst((0n - (k1 * k2)));
      const l1 = xanLinAdd(l0, xanLinVarC(mv, (0n - (s1 * s2))));
      const l2 = xanLinAdd(l1, xanLinVarC(va, (0n - (s1 * k2))));
      const l3 = xanLinAdd(l2, xanLinVarC(vb, (0n - (s2 * k1))));
      const st1 = xanSEmitStep(st, [sym("mccormick"), mv, i1, i2], l3);
      return cons(st1, mapPut(done, dk, true));
    }
  }
}

/** Locate the paired 'fmod remainder and 'mul quotient*divisor terms for a variable-divisor 'fdiv term. */
export function xanSFindFmodAndMul(tids: unknown, terms: unknown, va: unknown, vd: unknown, qv: unknown): unknown {
  return xanSFindFmodAndMulLoop(tids, terms, va, vd, qv, null, null);
}

/** Scan term descriptors to match 'fmod(a, d) and 'mul(q, d) for a variable floor-division term. */
export function xanSFindFmodAndMulLoop(tids: unknown, terms: unknown, va: unknown, vd: unknown, qv: unknown, rv: unknown, pv: unknown): unknown {
  if ((tids === null)) {
    return cons(rv, pv);
  } else {
    const tid = head(tids);
    const td = (terms.get(tid) ?? null);
    const tag = al_at(td, 0n);
    const nrv = (
      ((rv === null) && al_eq(tag, sym("fmod")) && (al_at(td, 1n) === va) && (al_at(td, 2n) === vd))
        ? tid
        : rv
    );
    const npv = (
      ((pv === null) && al_eq(tag, sym("mul")) && (al_at(td, 1n) === qv) && (al_at(td, 2n) === vd))
        ? tid
        : pv
    );
    return xanSFindFmodAndMulLoop(tail(tids), terms, va, vd, qv, nrv, npv);
  }
}

/** Emit mul-const, McCormick bilinear envelopes, and variable-divisor fdiv-var axioms using discovered unit bounds. */
export function xanSEnrichNl(tids: unknown, allTids: unknown, terms: unknown, lom: unknown, him: unknown, st: unknown, done: unknown): unknown {
  if ((tids === null)) {
    return cons(st, done);
  } else {
    const tid = head(tids);
    const td = (terms.get(tid) ?? null);
    const tag = al_at(td, 0n);
    if (al_eq(tag, sym("mul"))) {
      const va = al_at(td, 1n);
      const vb = al_at(td, 2n);
      const loa = (lom.get(va) ?? null);
      const hia = (him.get(va) ?? null);
      const lob = (lom.get(vb) ?? null);
      const hib = (him.get(vb) ?? null);
      const r0 = (
        ((!(loa === null)) &&
          (!(hia === null)) &&
          ((head(loa) + head(hia)) === 0n) &&
          (!(done.has(("mc0:" + al_str(tid))))))
          ? (() => {
            const c = head(loa);
            const eqLin = xanLinSub(xanLinVar(tid), xanLinVarC(vb, c));
            const s1 = xanSEmitStep(st, [sym("mul-const"), tid, 0n, tail(hia), tail(loa), 1n], eqLin);
            const s2 = xanSEmitStep(s1, [sym("mul-const"), tid, 0n, tail(hia), tail(loa), -1n], xanLinNeg(eqLin));
            return cons(s2, mapPut(done, ("mc0:" + al_str(tid)), true));
          })()
          : cons(st, done)
      );
      const r1 = (
        ((!(lob === null)) &&
          (!(hib === null)) &&
          ((head(lob) + head(hib)) === 0n) &&
          (!(tail(r0).has(("mc1:" + al_str(tid))))))
          ? (() => {
            const c = head(lob);
            const eqLin = xanLinSub(xanLinVar(tid), xanLinVarC(va, c));
            const s1 = xanSEmitStep(head(r0), [sym("mul-const"), tid, 1n, tail(hib), tail(lob), 1n], eqLin);
            const s2 = xanSEmitStep(s1, [sym("mul-const"), tid, 1n, tail(hib), tail(lob), -1n], xanLinNeg(eqLin));
            return cons(s2, mapPut(tail(r0), ("mc1:" + al_str(tid)), true));
          })()
          : r0
      );
      const r2 = xanSEmitOneMccormick(tid, va, vb, loa, -1n, lob, -1n, head(r1), tail(r1));
      const r3 = xanSEmitOneMccormick(tid, va, vb, hia, 1n, hib, 1n, head(r2), tail(r2));
      const r4 = xanSEmitOneMccormick(tid, va, vb, loa, -1n, hib, 1n, head(r3), tail(r3));
      const r5 = xanSEmitOneMccormick(tid, va, vb, hia, 1n, lob, -1n, head(r4), tail(r4));
      return xanSEnrichNl(tail(tids), allTids, terms, lom, him, head(r5), tail(r5));
    } else if (al_eq(tag, sym("fdiv"))) {
      const va = al_at(td, 1n);
      const vd = al_at(td, 2n);
      const lod = (lom.get(vd) ?? null);
      const hid = (him.get(vd) ?? null);
      const isPos = (al_bool((!(lod === null))) && al_bool((head(lod) >= 1n)));
      const isNeg = (al_bool((!(hid === null))) && al_bool((head(hid) >= 1n)));
      const dk = ("fdv:" + al_str(tid));
      if (((al_truthy(isPos) || al_truthy(isNeg)) && (!done.has(dk)))) {
        const rp = xanSFindFmodAndMul(allTids, terms, va, vd, tid);
        const rv = head(rp);
        const pv = tail(rp);
        if (((rv === null) || (pv === null))) {
          return xanSEnrichNl(tail(tids), allTids, terms, lom, him, st, done);
        } else {
          const isign = (al_truthy(isPos) ? tail(lod) : tail(hid));
          const l1 = xanLinSub(xanLinAdd(xanLinVar(pv), xanLinVar(rv)), xanLinVar(va));
          const l2 = xanLinSub(xanLinVar(va), xanLinAdd(xanLinVar(pv), xanLinVar(rv)));
          const l3 = (al_truthy(isPos) ? xanLinVarC(rv, -1n) : xanLinVar(rv));
          const l4 = (al_truthy(isPos) ? xanLinLt(rv, vd) : xanLinLt(vd, rv));
          const s1 = xanSEmitStep(st, [sym("fdiv-var"), tid, rv, pv, isign, 1n], l1);
          const s2 = xanSEmitStep(s1, [sym("fdiv-var"), tid, rv, pv, isign, 2n], l2);
          const s3 = xanSEmitStep(s2, [sym("fdiv-var"), tid, rv, pv, isign, 3n], l3);
          const s4 = xanSEmitStep(s3, [sym("fdiv-var"), tid, rv, pv, isign, 4n], l4);
          return xanSEnrichNl(tail(tids), allTids, terms, lom, him, s4, mapPut(done, dk, true));
        }
      } else {
        return xanSEnrichNl(tail(tids), allTids, terms, lom, him, st, done);
      }
    } else {
      return xanSEnrichNl(tail(tids), allTids, terms, lom, him, st, done);
    }
  }
}

/**
 * One open-addressing pass of the equality-pair search, keyed exactly like `xan-s-dedup-tbl-loop` (same modes): a row
 * whose opposite vector is stored with the negated constant pairs with it (and is not stored); any other row is stored
 * under its vector, replacing an earlier row with the same vector.
 */
// local
/** @unique tbl: !i64-vec */
function xanSEqTblLoop(act: readonly unknown[], mixes: bigint[], p: bigint, tbl: bigint[], rows: readonly unknown[], mask: bigint, slow: XanAnyumap, eqs: readonly unknown[], mode: bigint, s: bigint, s2: bigint): readonly unknown[] {
  if ((act === null)) {
    return eqs;
  } else if ((mode === 0n)) {
    const it = head(act);
    const lin = tail(it);
    const cs = tail(lin);
    const hh = xanSCsHash(cs, mixes, 0n);
    if ((hh === null)) {
      const hit = (slow.get(xanLinNegCoeffs(cs, null)) ?? null);
      if (((!(hit === null)) && ((head(lin) + head(tail(hit))) === 0n))) {
        return xanSEqTblLoop(tail(act), mixes, al_wrap((p + 1n)), tbl, rows, mask, slow, cons(cons(it, hit), eqs), 0n, 0n, 0n);
      } else {
        return xanSEqTblLoop(tail(act), mixes, al_wrap((p + 1n)), tbl, rows, mask, mapPut(slow, cs, it), eqs, 0n, 0n, 0n);
      }
    } else {
      return xanSEqTblLoop(act, mixes, p, tbl, rows, mask, slow, eqs, 1n, xanSSlot(al_wrap((0n - hh)), mask), xanSSlot(hh, mask));
    }
  } else if ((mode === 1n)) {
    const v = al_at(tbl, s);
    if ((v === 0n)) {
      return xanSEqTblLoop(act, mixes, p, tbl, rows, mask, slow, eqs, 2n, s2, s2);
    } else {
      const r = al_at(rows, al_wrap((v - 1n)));
      const it = head(act);
      if ((!(al_truthy(xanSCsNegP(tail(tail(r)), tail(tail(it))))))) {
        return xanSEqTblLoop(act, mixes, p, tbl, rows, mask, slow, eqs, 1n, (al_wrap((s + 1n)) & mask), s2);
      } else if (((head(tail(it)) + head(tail(r))) === 0n)) {
        return xanSEqTblLoop(tail(act), mixes, al_wrap((p + 1n)), tbl, rows, mask, slow, cons(cons(it, r), eqs), 0n, 0n, 0n);
      } else {
        return xanSEqTblLoop(act, mixes, p, tbl, rows, mask, slow, eqs, 2n, s2, s2);
      }
    }
  } else {
    const v = al_at(tbl, s);
    if (((v === 0n) ||
      al_truthy(xanSCsEqP(tail(tail(al_at(rows, al_wrap((v - 1n))))), tail(tail(head(act))))))) {
      return xanSEqTblLoop(tail(act), mixes, al_wrap((p + 1n)), mapPut(tbl, s, al_wrap((p + 1n))), rows, mask, slow, eqs, 0n, 0n, 0n);
    } else {
      return xanSEqTblLoop(act, mixes, p, tbl, rows, mask, slow, eqs, 2n, (al_wrap((s + 1n)) & mask), s2);
    }
  }
}

/**
 * Match normalized inequalities by coefficient direction. Dedup leaves at most one row per direction,
 * so the constant need not be part of the key, but must be compared exactly before returning a pair.
 */
// local
function xanSFindEqPairs(act: readonly unknown[], mixes: bigint[]): readonly unknown[] {
  const n = xanProperListLen(act);
  if ((n === 0n)) {
    return null;
  } else {
    const m = xanSTableSize(n, 8n);
    return xanSEqTblLoop(act, mixes, 0n, new Array(al_idx(m)).fill(0n), vec(...act), al_wrap((m - 1n)), new Map(), null, 0n, 0n, 0n);
  }
}

/** Iteratively extract acyclic lin-def and mul-def polynomial definitions for the polynomial contradiction shortcut. */
export function xanSBuildPolyDefs(eqPairs: unknown, mulTids: unknown, terms: unknown, pmap: unknown, dstepsRev: unknown, rounds: unknown): unknown {
  if ((rounds <= 0n)) {
    return cons(pmap, reverse(dstepsRev));
  } else {
    const r1 = xanSPolyDefPassEqs(eqPairs, pmap, dstepsRev, null);
    const r2 = xanSPolyDefPassMuls(mulTids, terms, al_at(r1, 0n), al_at(r1, 1n), al_at(r1, 2n));
    if ((al_at(r2, 2n) === null)) {
      return cons(al_at(r2, 0n), reverse(al_at(r2, 1n)));
    } else {
      return xanSBuildPolyDefs(eqPairs, mulTids, terms, al_at(r2, 0n), al_at(r2, 1n), al_wrap((rounds - 1n)));
    }
  }
}

/** Choose an undefined variable with coefficient +1 or -1 in a linear equality to turn into a lin-def. */
export function xanSFindUndefUnitVar(cs: unknown, pmap: unknown): unknown {
  return xanSFindUndefUnitLoop(cs, pmap, null);
}

/** Pick the largest-ID undefined unit-coefficient variable in a linear equality. */
export function xanSFindUndefUnitLoop(cs: unknown, pmap: unknown, best: unknown): unknown {
  if ((cs === null)) {
    return best;
  } else {
    const p = head(cs);
    const v = head(p);
    const c = tail(p);
    if ((((c === 1n) || (c === -1n)) && (!pmap.has(v)))) {
      if (((best === null) || (v > head(best)))) {
        return xanSFindUndefUnitLoop(tail(cs), pmap, p);
      } else {
        return xanSFindUndefUnitLoop(tail(cs), pmap, best);
      }
    } else {
      return xanSFindUndefUnitLoop(tail(cs), pmap, best);
    }
  }
}

/** Run one pass recording 'lin-def polynomial definitions from discovered linear equalities. */
export function xanSPolyDefPassEqs(eqs: unknown, pmap: unknown, dstepsRev: unknown, changed: unknown): unknown {
  if ((eqs === null)) {
    return [pmap, dstepsRev, changed];
  } else {
    const ep = head(eqs);
    const it1 = head(ep);
    const it2 = tail(ep);
    const l1 = tail(it1);
    const uv = xanSFindUndefUnitVar(tail(l1), pmap);
    if ((uv === null)) {
      return xanSPolyDefPassEqs(tail(eqs), pmap, dstepsRev, changed);
    } else {
      const v = head(uv);
      const c = tail(uv);
      const posIt = ((c === 1n) ? it1 : it2);
      const negIt = ((c === 1n) ? it2 : it1);
      const pl = tail(posIt);
      const pv = xanKPolyOfLinRhs(v, head(pl), tail(pl), pmap);
      return xanSPolyDefPassEqs(tail(eqs), mapPut(pmap, v, pv), cons([sym("lin-def"), v, head(posIt), head(negIt)], dstepsRev), true);
    }
  }
}

/** Run one pass recording 'mul-def polynomial definitions for 'mul terms. */
export function xanSPolyDefPassMuls(tids: unknown, terms: unknown, pmap: unknown, dstepsRev: unknown, changed: unknown): unknown {
  if ((tids === null)) {
    return [pmap, dstepsRev, changed];
  } else {
    const v = head(tids);
    const td = (terms.get(v) ?? null);
    if ((al_eq(al_at(td, 0n), sym("mul")) && (!pmap.has(v)))) {
      const va = al_at(td, 1n);
      const vb = al_at(td, 2n);
      const pa = al_map_get_or(pmap, va, xanPolyVar(va));
      const pb = al_map_get_or(pmap, vb, xanPolyVar(vb));
      const pv = xanPolyMul(pa, pb);
      return xanSPolyDefPassMuls(tail(tids), terms, mapPut(pmap, v, pv), cons([sym("mul-def"), v], dstepsRev), true);
    } else {
      return xanSPolyDefPassMuls(tail(tids), terms, pmap, dstepsRev, changed);
    }
  }
}

/** Attempt to refute the active set by finding a strict inequality v1 < v2 whose polynomial normal forms are equal. */
export function xanSTryPolyContra(act: unknown, allTids: unknown, terms: unknown, st: unknown): unknown {
  const eqs = xanSFindEqPairs(act, al_at(st, 0n));
  const pr = xanSBuildPolyDefs(eqs, allTids, terms, new Map(), null, 12n);
  const pmap = head(pr);
  const dsteps = tail(pr);
  return xanSScanPolyStrict(act, pmap, dsteps, st);
}

/** Scan active strict difference inequalities (v1 - v2 + k <= 0, k > 0) for matching polynomials and emit 'poly-eq. */
export function xanSScanPolyStrict(act: unknown, pmap: unknown, dsteps: unknown, st: unknown): unknown {
  if ((act === null)) {
    return null;
  } else {
    const it = head(act);
    const idx = head(it);
    const lin = tail(it);
    const cs = tail(lin);
    if (((head(lin) > 0n) && pairp(cs) && pairp(tail(cs)) && (tail(tail(cs)) === null))) {
      const p1 = head(cs);
      const p2 = head(tail(cs));
      const v1 = head(p1);
      const c1 = tail(p1);
      const v2 = head(p2);
      const c2 = tail(p2);
      if ((((c1 + c2) === 0n) && ((c1 === 1n) || (c1 === -1n)))) {
        const pv1 = al_map_get_or(pmap, v1, xanPolyVar(v1));
        const pv2 = al_map_get_or(pmap, v2, xanPolyVar(v2));
        if (al_equal(pv1, pv2)) {
          const side = ((c1 === 1n) ? -1n : 1n);
          const peqLin = ((c1 === 1n) ? xanLinDiff(v2, v1) : xanLinDiff(v1, v2));
          const st1 = xanSEmitStep(st, [sym("poly-eq"), v1, v2, dsteps, side], peqLin);
          const peqIdx = al_wrap((al_at(st1, 1n) - 1n));
          const cLin = xanLinAdd(lin, peqLin);
          const st2 = xanSEmitStep(st1, [sym("comb"), [cons(idx, 1n), cons(peqIdx, 1n)]], cLin);
          const cIdx = al_wrap((al_at(st2, 1n) - 1n));
          return [sym("cg"), reverse(al_at(st2, 2n)), cIdx];
        } else {
          return xanSScanPolyStrict(tail(act), pmap, dsteps, st);
        }
      } else {
        return xanSScanPolyStrict(tail(act), pmap, dsteps, st);
      }
    } else {
      return xanSScanPolyStrict(tail(act), pmap, dsteps, st);
    }
  }
}

/** Collect variables used as operands OR results of mul/fdiv/fmod so unit-eq elim preserves NL structure */
export function xanSCollectNlVars(tids: unknown, terms: unknown, m: unknown): unknown {
  if ((tids === null)) {
    return m;
  } else {
    const tid = head(tids);
    const td = (terms.get(tid) ?? null);
    const tag = al_at(td, 0n);
    if ((al_eq(tag, sym("mul")) || al_eq(tag, sym("fdiv")) || al_eq(tag, sym("fmod")))) {
      return xanSCollectNlVars(tail(tids), terms, mapPut(mapPut(mapPut(m, tid, true), al_at(td, 1n), true), al_at(td, 2n), true));
    } else {
      return xanSCollectNlVars(tail(tids), terms, m);
    }
  }
}

/** Unit-coefficient equality substitution pass (prefers largest non-NL unit var) */
export function xanSFindUnitEq(eqs: unknown, nlVars: unknown): unknown {
  if ((eqs === null)) {
    return null;
  } else {
    const ep = head(eqs);
    const it1 = head(ep);
    const it2 = tail(ep);
    const l1 = tail(it1);
    const uv = xanSPickUnitVar(tail(l1), nlVars, null);
    if ((!(uv === null))) {
      return [head(uv), tail(uv), it1, it2];
    } else {
      return xanSFindUnitEq(tail(eqs), nlVars);
    }
  }
}

/** Select the largest-ID non-NL variable with coefficient +/-1 for Gaussian unit-equality elimination. */
export function xanSPickUnitVar(cs: unknown, nlVars: unknown, best: unknown): unknown {
  if ((cs === null)) {
    return best;
  } else {
    const p = head(cs);
    if ((((tail(p) === 1n) || (tail(p) === -1n)) && (!nlVars.has(head(p))))) {
      if (((best === null) || (head(p) > head(best)))) {
        return xanSPickUnitVar(tail(cs), nlVars, p);
      } else {
        return xanSPickUnitVar(tail(cs), nlVars, best);
      }
    } else {
      return xanSPickUnitVar(tail(cs), nlVars, best);
    }
  }
}

/** Substitute a unit equality across all other active inequalities using certified positive-weight 'comb steps. */
export function xanSSubstVarLoop(act: unknown, v: unknown, posIdx: unknown, posLin: unknown, negIdx: unknown, negLin: unknown, mixes: unknown, bn: unknown, srev: unknown, outAct: unknown): unknown {
  if ((act === null)) {
    return [null, mixes, bn, srev, reverse(outAct)];
  } else {
    const it = head(act);
    const idx = head(it);
    const lin = tail(it);
    if (((idx === posIdx) || (idx === negIdx))) {
      return xanSSubstVarLoop(tail(act), v, posIdx, posLin, negIdx, negLin, mixes, bn, srev, outAct);
    } else {
      const c = xanLinCoeff(tail(lin), v);
      if ((c === 0n)) {
        return xanSSubstVarLoop(tail(act), v, posIdx, posLin, negIdx, negLin, mixes, bn, srev, cons(it, outAct));
      } else {
        const useIdx = ((c > 0n) ? negIdx : posIdx);
        const useLin = ((c > 0n) ? negLin : posLin);
        const w = xanAbs(c);
        const nlin = xanSLinComb2(lin, 1n, useLin, w);
        const step = [sym("comb"), [cons(idx, 1n), cons(useIdx, w)]];
        if (al_truthy(xanLinIsContraP(nlin))) {
          return [bn, mixes, al_wrap((bn + 1n)), cons(step, srev), outAct];
        } else if (al_truthy(xanLinIsTautP(nlin))) {
          return xanSSubstVarLoop(tail(act), v, posIdx, posLin, negIdx, negLin, mixes, bn, srev, outAct);
        } else {
          return xanSSubstVarLoop(tail(act), v, posIdx, posLin, negIdx, negLin, mixes, al_wrap((bn + 1n)), cons(step, srev), cons(cons(bn, nlin), outAct));
        }
      }
    }
  }
}

/** Returns (vec contra-idx-or-nil st eq-trace) */
export function xanSElimUnitEqs(st: unknown, nlVars: unknown, eqTrace: unknown, maxIters: unknown): unknown {
  if ((maxIters <= 0n)) {
    return [null, st, eqTrace];
  } else {
    const eqs = xanSFindEqPairs(al_at(st, 3n), al_at(st, 0n));
    const u = xanSFindUnitEq(eqs, nlVars);
    if ((u === null)) {
      return [null, st, eqTrace];
    } else {
      const v = al_at(u, 0n);
      const c = al_at(u, 1n);
      const it1 = al_at(u, 2n);
      const it2 = al_at(u, 3n);
      const posIt = ((c === 1n) ? it1 : it2);
      const negIt = ((c === 1n) ? it2 : it1);
      const sr = xanSSubstVarLoop(al_at(st, 3n), v, head(posIt), tail(posIt), head(negIt), tail(negIt), al_at(st, 0n), al_at(st, 1n), al_at(st, 2n), null);
      if ((!(al_at(sr, 0n) === null))) {
        return [al_at(sr, 0n), [al_at(sr, 1n), al_at(sr, 2n), al_at(sr, 3n), null, al_at(st, 4n)], eqTrace];
      } else {
        const st1 = [al_at(sr, 1n), al_at(sr, 2n), al_at(sr, 3n), al_at(sr, 4n), al_at(st, 4n)];
        const nr = xanSNormAndDedup(st1, al_at(st, 1n));
        if ((!(head(nr) === null))) {
          return [head(nr), tail(nr), eqTrace];
        } else {
          return xanSElimUnitEqs(tail(nr), nlVars, cons([v, [posIt], [negIt]], eqTrace), al_wrap((maxIters - 1n)));
        }
      }
    }
  }
}

/**
 * Packed sign counter of one variable: positive count in bits 33 and up, negative count in bits 1..32 (both are
 * below the row count) and a seen bit 0, updated for one coefficient c (a zero coefficient only marks it seen).
 */
// local
function xanSBumpSigns(e: bigint, c: unknown): bigint {
  return (((c > 0n) ? al_wrap((e + 8589934592n)) : ((c < 0n) ? al_wrap((e + 2n)) : e)) | 1n);
}

/**
 * Fourier-Motzkin variable selection (minimum fill-in |pos|*|neg|) with one packed counter per variable, in the
 * !i64-vec `cnt` for term IDs below its length and in the linear !map `big` otherwise; the first sighting of a variable
 * conses it onto vlist.
 */
/** @unique cnt: !i64-vec */
export function xanSCountSignsFused(act: readonly unknown[], cs: readonly unknown[], cnt: bigint[], big: XanIntcntumap, vlist: XanIntlist): unknown {
  if ((!(cs === null))) {
    const p = head(cs);
    const v = head(p);
    const c = tail(p);
    if (((v >= 0n) && (v < al_len(cnt)))) {
      const e = al_at(cnt, v);
      return xanSCountSignsFused(act, tail(cs), mapPut(cnt, v, xanSBumpSigns(e, c)), big, ((e === 0n) ? cons(v, vlist) : vlist));
    } else {
      const e = al_map_get_or(big, v, 0n);
      return xanSCountSignsFused(act, tail(cs), cnt, mapPut(big, v, xanSBumpSigns(e, c)), ((e === 0n) ? cons(v, vlist) : vlist));
    }
  } else if ((!(act === null))) {
    return xanSCountSignsFused(tail(act), tail(tail(head(act))), cnt, big, vlist);
  } else {
    return xanSPickBestVar(vlist, cnt, big, null, 0n);
  }
}

/** Select the next Fourier-Motzkin elimination variable minimizing |pos| * |neg| fill-in (first minimum in vlist). */
export function xanSPickBestVar(vlist: XanIntlist, cnt: bigint[], big: ReadonlyMap<bigint, bigint>, bestV: unknown, bestScore: unknown): unknown {
  if ((vlist === null)) {
    return bestV;
  } else {
    const v = head(vlist);
    const e = (((v >= 0n) && (v < al_len(cnt))) ? al_at(cnt, v) : al_map_get_or(big, v, 0n));
    const sc = ((e >> 33n) * ((e >> 1n) & 4294967295n));
    if (((bestV === null) || (sc < bestScore))) {
      return xanSPickBestVar(tail(vlist), cnt, big, v, sc);
    } else {
      return xanSPickBestVar(tail(vlist), cnt, big, bestV, bestScore);
    }
  }
}

/** Partition active inequalities into positive-, negative-, and zero-coefficient buckets for a chosen variable. */
export function xanSPartByVar(act: unknown, v: unknown, pos: unknown, neg: unknown, zero: unknown): unknown {
  if ((act === null)) {
    return [reverse(pos), reverse(neg), reverse(zero)];
  } else {
    const it = head(act);
    const c = xanLinCoeff(tail(tail(it)), v);
    if ((c > 0n)) {
      return xanSPartByVar(tail(act), v, cons(it, pos), neg, zero);
    } else if ((c < 0n)) {
      return xanSPartByVar(tail(act), v, pos, cons(it, neg), zero);
    } else {
      return xanSPartByVar(tail(act), v, pos, neg, cons(it, zero));
    }
  }
}

/** Exact product of a coefficient and a combination weight, keeping the value itself for a unit weight. */
// local
function xanSMulw(c: unknown, w: unknown): unknown {
  if (al_eq(w, 1n)) {
    return c;
  } else {
    return (c * w);
  }
}

/**
 * Scale the untouched tail of one side of a fused combination exactly like xan-lin-scale: a unit weight shares the
 * tail, any other weight copies it with scaled coefficients, dropping zero products.
 */
// local
function xanSScaleTail(cs: readonly unknown[], w: unknown): readonly unknown[] {
  if (al_eq(w, 1n)) {
    return cs;
  } else {
    return xanLinScaleCoeffs(cs, w, null);
  }
}

/**
 * Merge two ascending sparse coefficient lists scaled by wa and wb in one pass, cancelling zero sums; the result is
 * the list xan-lin-add returns for the two scaled forms, without building either scaled list.
 */
// local
function xanSMergeScaled(a: readonly unknown[], wa: unknown, b: readonly unknown[], wb: unknown, acc: readonly unknown[]): readonly unknown[] {
  if ((a === null)) {
    return xanRevAppend(acc, xanSScaleTail(b, wb));
  } else if ((b === null)) {
    return xanRevAppend(acc, xanSScaleTail(a, wa));
  } else {
    const pa = head(a);
    const pb = head(b);
    const va = head(pa);
    const vb = head(pb);
    if ((va < vb)) {
      if (al_eq(wa, 1n)) {
        return xanSMergeScaled(tail(a), wa, b, wb, cons(pa, acc));
      } else {
        const x = (tail(pa) * wa);
        return xanSMergeScaled(tail(a), wa, b, wb, ((x === 0n) ? acc : cons(cons(va, x), acc)));
      }
    } else if ((va > vb)) {
      if (al_eq(wb, 1n)) {
        return xanSMergeScaled(a, wa, tail(b), wb, cons(pb, acc));
      } else {
        const x = (tail(pb) * wb);
        return xanSMergeScaled(a, wa, tail(b), wb, ((x === 0n) ? acc : cons(cons(vb, x), acc)));
      }
    } else {
      const sc = ((al_eq(wa, 1n) ? tail(pa) : (tail(pa) * wa)) + (al_eq(wb, 1n) ? tail(pb) : (tail(pb) * wb)));
      return xanSMergeScaled(tail(a), wa, tail(b), wb, ((sc === 0n) ? acc : cons(cons(va, sc), acc)));
    }
  }
}

/**
 * Fused exact combination l1*w1 + l2*w2 of two canonical forms (w1, w2 >= 1), equal to
 * (xan-lin-add (xan-lin-scale l1 w1) (xan-lin-scale l2 w2)).
 */
// local
function xanSLinComb2(l1: unknown, w1: unknown, l2: unknown, w2: unknown): unknown {
  return cons(
    (xanSMulw(head(l1), w1) + xanSMulw(head(l2), w2)),
    xanSMergeScaled(tail(l1), w1, tail(l2), w2, null)
  );
}

/** Pair every negative row with b, the negated (positive) coefficient of the eliminated variable v, once per step. */
// local
function xanSNegWeights(negs: readonly unknown[], v: unknown, acc: readonly unknown[]): readonly unknown[] {
  if ((negs === null)) {
    return reverse(acc);
  } else {
    return xanSNegWeights(tail(negs), v, cons(cons((0n - xanLinCoeff(tail(tail(head(negs))), v)), head(negs)), acc));
  }
}

/**
 * Eliminate one variable between a single positive inequality (coefficient a > 0) and all negative inequalities
 * (pre-paired with their b > 0 by xan-s-neg-weights) via GCD-scaled 'comb steps.
 */
export function xanSFmCrossInner(ip: unknown, lp: unknown, a: unknown, bnegs: unknown, mixes: unknown, bn: unknown, srev: unknown, outAct: unknown, lim: unknown): unknown {
  if ((bnegs === null)) {
    return [null, mixes, bn, srev, outAct];
  } else if ((bn >= lim)) {
    return [sym("budget"), mixes, bn, srev, outAct];
  } else {
    const bnit = head(bnegs);
    const b = head(bnit);
    const nit = tail(bnit);
    const in_ = head(nit);
    const ln = tail(nit);
    const g = xanGcdLoop(a, b);
    const wp = al_div(b, g);
    const wq = al_div(a, g);
    const nlin = xanSLinComb2(lp, wp, ln, wq);
    const step = [sym("comb"), [cons(ip, wp), cons(in_, wq)]];
    if ((!(tail(nlin) === null))) {
      return xanSFmCrossInner(ip, lp, a, tail(bnegs), mixes, al_wrap((bn + 1n)), cons(step, srev), cons(cons(bn, nlin), outAct), lim);
    } else if ((head(nlin) > 0n)) {
      return [bn, mixes, al_wrap((bn + 1n)), cons(step, srev), outAct];
    } else {
      return xanSFmCrossInner(ip, lp, a, tail(bnegs), mixes, bn, srev, outAct, lim);
    }
  }
}

/** Compute all pairwise Fourier-Motzkin cross-combinations for one variable elimination step within the budget. */
export function xanSFmCross(pos: unknown, bnegs: unknown, v: unknown, mixes: unknown, bn: unknown, srev: unknown, outAct: unknown, lim: unknown): unknown {
  if ((pos === null)) {
    return [null, mixes, bn, srev, outAct];
  } else {
    const pit = head(pos);
    const ip = head(pit);
    const lp = tail(pit);
    const a = xanLinCoeff(tail(lp), v);
    const ir = xanSFmCrossInner(ip, lp, a, bnegs, mixes, bn, srev, outAct, lim);
    if ((!(al_at(ir, 0n) === null))) {
      return ir;
    } else {
      return xanSFmCross(tail(pos), bnegs, v, al_at(ir, 1n), al_at(ir, 2n), al_at(ir, 3n), al_at(ir, 4n), lim);
    }
  }
}

/** FM loop -> (vec status contra-idx-or-nil st trace) where status in 'contra | 'sat | 'budget */
export function xanSFmLoop(st: unknown, trace: unknown): unknown {
  const act = al_at(st, 3n);
  if ((act === null)) {
    return [sym("sat"), null, st, trace];
  } else if ((al_at(st, 1n) >= al_at(st, 4n))) {
    return [sym("budget"), null, st, trace];
  } else {
    const v = xanSCountSignsFused(act, null, new Array(al_idx(al_len(al_at(st, 0n)))).fill(0n), new Map(), null);
    if ((v === null)) {
      return [sym("sat"), null, st, trace];
    } else {
      const pv = xanSPartByVar(act, v, null, null, null);
      const pos = al_at(pv, 0n);
      const neg = al_at(pv, 1n);
      const zero = al_at(pv, 2n);
      const ntrace = cons([v, pos, neg], trace);
      if (((pos === null) || (neg === null))) {
        return xanSFmLoop([al_at(st, 0n), al_at(st, 1n), al_at(st, 2n), zero, al_at(st, 4n)], ntrace);
      } else if ((xanProperListLen(zero) > 350n)) {
        return [sym("budget"), null, st, trace];
      } else {
        const cr = xanSFmCross(pos, xanSNegWeights(neg, v, null), v, al_at(st, 0n), al_at(st, 1n), al_at(st, 2n), zero, al_at(st, 4n));
        if (al_eq(al_at(cr, 0n), sym("budget"))) {
          return [sym("budget"), null, st, trace];
        } else if ((!(al_at(cr, 0n) === null))) {
          return [
            sym("contra"),
            al_at(cr, 0n),
            [al_at(cr, 1n), al_at(cr, 2n), al_at(cr, 3n), null, al_at(st, 4n)],
            ntrace
          ];
        } else {
          const st1 = [al_at(cr, 1n), al_at(cr, 2n), al_at(cr, 3n), al_at(cr, 4n), al_at(st, 4n)];
          const nr = xanSNormAndDedup(st1, al_at(st, 1n));
          if ((!(head(nr) === null))) {
            return [sym("contra"), head(nr), tail(nr), ntrace];
          } else {
            return xanSFmLoop(tail(nr), ntrace);
          }
        }
      }
    }
  }
}

/**
 * Exact Rational Witness Back-Substitution to Detect Integer Gaps for Branch-and-Bound
 * Rational: (cons num den) with den > 0
 */
export function xanRatLeP(r1: unknown, r2: unknown): unknown {
  return al_bool(((head(r1) * tail(r2)) <= (head(r2) * tail(r1))));
}

/** Return the larger of two exact rational numbers (treating nil as -infinity). */
export function xanRatMax(r1: unknown, r2: unknown): unknown {
  if ((r1 === null)) {
    return r2;
  } else if ((r2 === null)) {
    return r1;
  } else if (al_truthy(xanRatLeP(r1, r2))) {
    return r2;
  } else {
    return r1;
  }
}

/** Return the smaller of two exact rational numbers (treating nil as +infinity). */
export function xanRatMin(r1: unknown, r2: unknown): unknown {
  if ((r1 === null)) {
    return r2;
  } else if ((r2 === null)) {
    return r1;
  } else if (al_truthy(xanRatLeP(r1, r2))) {
    return r1;
  } else {
    return r2;
  }
}

/** Evaluate all already-assigned variables in a linear form during exact rational back-substitution. */
export function xanEvalOtherVars(cs: unknown, skipV: unknown, asgn: unknown, acc: unknown): unknown {
  if ((cs === null)) {
    return acc;
  } else {
    const p = head(cs);
    const u = head(p);
    const c = tail(p);
    if ((u === skipV)) {
      return xanEvalOtherVars(tail(cs), skipV, asgn, acc);
    } else {
      const val = al_map_get_or(asgn, u, 0n);
      return xanEvalOtherVars(tail(cs), skipV, asgn, (acc + (c * val)));
    }
  }
}

/** For c*v + rest <= 0 with c > 0 => v <= (-rest)/c */
export function xanTraceUpper(pos: unknown, v: unknown, asgn: unknown, best: unknown): unknown {
  if ((pos === null)) {
    return best;
  } else {
    const lin = tail(head(pos));
    const c = xanLinCoeff(tail(lin), v);
    const rest = (head(lin) + xanEvalOtherVars(tail(lin), v, asgn, 0n));
    const cand = cons((0n - rest), c);
    return xanTraceUpper(tail(pos), v, asgn, xanRatMin(best, cand));
  }
}

/** For (-b)*v + rest <= 0 with b > 0 => v >= rest/b */
export function xanTraceLower(neg: unknown, v: unknown, asgn: unknown, best: unknown): unknown {
  if ((neg === null)) {
    return best;
  } else {
    const lin = tail(head(neg));
    const b = (0n - xanLinCoeff(tail(lin), v));
    const rest = (head(lin) + xanEvalOtherVars(tail(lin), v, asgn, 0n));
    const cand = cons(rest, b);
    return xanTraceLower(tail(neg), v, asgn, xanRatMax(best, cand));
  }
}

/** Returns (cons 'int-sat asgn) or (cons 'gap (cons v k)) where v has fractional gap at floor(hi)=k */
export function xanSBacksubInt(trace: unknown, asgn: unknown): unknown {
  if ((trace === null)) {
    return cons(sym("int-sat"), asgn);
  } else {
    const fr = head(trace);
    const v = al_at(fr, 0n);
    const lo = xanTraceLower(al_at(fr, 2n), v, asgn, null);
    const hi = xanTraceUpper(al_at(fr, 1n), v, asgn, null);
    if (((lo === null) && (hi === null))) {
      return xanSBacksubInt(tail(trace), mapPut(asgn, v, 0n));
    } else if ((lo === null)) {
      const k = al_div(head(hi), tail(hi));
      return xanSBacksubInt(tail(trace), mapPut(asgn, v, k));
    } else if ((hi === null)) {
      const k = xanCeilDiv(head(lo), tail(lo));
      return xanSBacksubInt(tail(trace), mapPut(asgn, v, k));
    } else {
      const ilo = xanCeilDiv(head(lo), tail(lo));
      const ihi = al_div(head(hi), tail(hi));
      if ((ilo <= ihi)) {
        return xanSBacksubInt(tail(trace), mapPut(asgn, v, ilo));
      } else {
        return cons(sym("gap"), cons(v, ihi));
      }
    }
  }
}

/**
 * Single-pass classification of nonlinear terms:
 * (vec static-nl-tids dyn-nl-tids has-mul nl-vars)
 */
export function xanSClassifyNlLoop(tids: XanIntlist, terms: ReadonlyMap<bigint, unknown>, snl: XanIntlist, dnl: XanIntlist, hasMul: boolean, nlv: XanIntuset): readonly unknown[] {
  if ((tids === null)) {
    return [reverse(snl), reverse(dnl), hasMul, nlv];
  } else {
    const tid = head(tids);
    const td = (terms.get(tid) ?? null);
    const tag = al_at(td, 0n);
    if (al_eq(tag, sym("mul"))) {
      const a = al_at(td, 1n);
      const b = al_at(td, 2n);
      const snl1 = ((a === b) ? cons(tid, snl) : snl);
      const m1: XanIntuset = mapPut(nlv, tid, true);
      const m2: XanIntuset = mapPut(m1, a, true);
      const m3: XanIntuset = mapPut(m2, b, true);
      return xanSClassifyNlLoop(tail(tids), terms, snl1, cons(tid, dnl), true, m3);
    } else if (al_eq(tag, sym("fdiv"))) {
      const m1: XanIntuset = mapPut(nlv, tid, true);
      const m2: XanIntuset = mapPut(m1, al_at(td, 1n), true);
      const m3: XanIntuset = mapPut(m2, al_at(td, 2n), true);
      return xanSClassifyNlLoop(tail(tids), terms, snl, cons(tid, dnl), hasMul, m3);
    } else if (al_eq(tag, sym("fmod"))) {
      const m1: XanIntuset = mapPut(nlv, tid, true);
      const m2: XanIntuset = mapPut(m1, al_at(td, 1n), true);
      const m3: XanIntuset = mapPut(m2, al_at(td, 2n), true);
      return xanSClassifyNlLoop(tail(tids), terms, snl, dnl, hasMul, m3);
    } else if ((al_eq(tag, sym("fdiv-c")) || al_eq(tag, sym("fmod-c")))) {
      return xanSClassifyNlLoop(tail(tids), terms, cons(tid, snl), dnl, hasMul, nlv);
    } else {
      return xanSClassifyNlLoop(tail(tids), terms, snl, dnl, hasMul, nlv);
    }
  }
}

/** Scan all term IDs to classify nonlinear subterms (squares, products, divisions) for nonlinear bound-tightening lemmas. */
export function xanSClassifyNl(allTids: unknown, terms: unknown): unknown {
  return xanSClassifyNlLoop(allTids, terms, null, null, null, new Map());
}

/**
 * Certifying single-pass interval bound propagation for nonlinear terms:
 * Given active inequalities and current single-var bounds (lom/him), derive tighter
 * single-var bounds for variables (e.g. from y+z=w or q+r<=K) using exact CG comb/div steps.
 * Each bound row scaled by |cu| cancels exactly the u term it is combined with, so the sum of the inequality and
 * all scaled bounds is c0 + sum(|cu| * k_u) on the target term alone (pair `tp`, shared from the input row): build it
 * directly, without the intermediate forms. Returns (cons weights combined-row), or nil when a bound is missing.
 */
export function xanSTryBoundComb(cs: unknown, targetV: unknown, lom: unknown, him: unknown, accW: unknown, c0: unknown, tp: unknown): unknown {
  if ((cs === null)) {
    return cons(accW, cons(c0, [tp]));
  } else {
    const p = head(cs);
    const u = head(p);
    const cu = tail(p);
    if ((u === targetV)) {
      return xanSTryBoundComb(tail(cs), targetV, lom, him, accW, c0, p);
    } else {
      const b = ((cu > 0n) ? (lom.get(u) ?? null) : (him.get(u) ?? null));
      if ((b === null)) {
        return null;
      } else {
        const w = xanAbs(cu);
        return xanSTryBoundComb(tail(cs), targetV, lom, him, cons(cons(tail(b), w), accW), (c0 + xanSMulw(head(b), w)), tp);
      }
    }
  }
}

/** Try tightening each variable's lower or upper bound from one linear inequality by combining it with current bounds on the other variables and emitting proof steps. */
export function xanSPropOneIneqVars(csRem: unknown, idx: unknown, lin: unknown, lom: unknown, him: unknown, st: unknown, chg: unknown): unknown {
  if (((csRem === null) || (al_at(st, 1n) >= al_at(st, 4n)))) {
    return [lom, him, st, chg];
  } else {
    const p = head(csRem);
    const v = head(p);
    const cv = tail(p);
    const res = xanSTryBoundComb(tail(lin), v, lom, him, [cons(idx, 1n)], head(lin), null);
    if ((res === null)) {
      return xanSPropOneIneqVars(tail(csRem), idx, lin, lom, him, st, chg);
    } else {
      const wlist = head(res);
      const rawLin = tail(res);
      const absCv = xanAbs(cv);
      const kFinal = ((absCv > 1n) ? xanCeilDiv(head(rawLin), absCv) : head(rawLin));
      const isLo = al_bool((cv < 0n));
      const oldB = (al_truthy(isLo) ? (lom.get(v) ?? null) : (him.get(v) ?? null));
      if (((!(oldB === null)) && (kFinal <= head(oldB)))) {
        return xanSPropOneIneqVars(tail(csRem), idx, lin, lom, him, st, chg);
      } else {
        const st1 = xanSEmitStep(st, [sym("comb"), wlist], rawLin);
        const idx1 = al_wrap((al_at(st1, 1n) - 1n));
        const st2 = (
          (absCv > 1n)
            ? xanSEmitStep(st1, [sym("div"), idx1, absCv], cons(kFinal, [cons(v, (al_truthy(isLo) ? -1n : 1n))]))
            : st1
        );
        const bIdx = al_wrap((al_at(st2, 1n) - 1n));
        const lom1 = (al_truthy(isLo) ? mapPut(lom, v, cons(kFinal, bIdx)) : lom);
        const him1 = (al_truthy(isLo) ? him : mapPut(him, v, cons(kFinal, bIdx)));
        return xanSPropOneIneqVars(tail(csRem), idx, lin, lom1, him1, st2, true);
      }
    }
  }
}

/** Sweep one bound-propagation pass over active multi-variable inequalities (skipping unit and >32-variable rows) within the step budget. */
export function xanSPropBoundsPass(act: unknown, lom: unknown, him: unknown, st: unknown, chg: unknown): unknown {
  if (((act === null) || (al_at(st, 1n) >= al_at(st, 4n)))) {
    return [lom, him, st, chg];
  } else {
    const it = head(act);
    const idx = head(it);
    const lin = tail(it);
    const cs = tail(lin);
    if (((cs === null) || (tail(cs) === null) || (xanProperListLen(cs) > 32n))) {
      return xanSPropBoundsPass(tail(act), lom, him, st, chg);
    } else {
      const r = xanSPropOneIneqVars(cs, idx, lin, lom, him, st, chg);
      return xanSPropBoundsPass(tail(act), al_at(r, 0n), al_at(r, 1n), al_at(r, 2n), al_at(r, 3n));
    }
  }
}

/** Iterate alternating-direction linear bound-propagation passes up to `rounds` times until no bound tightens. */
export function xanSPropBoundsRounds(act: unknown, lom: unknown, him: unknown, st: unknown, rounds: unknown): unknown {
  if ((rounds <= 0n)) {
    return [lom, him, st];
  } else {
    const r = xanSPropBoundsPass(act, lom, him, st, null);
    if ((al_at(r, 3n) === null)) {
      return [al_at(r, 0n), al_at(r, 1n), al_at(r, 2n)];
    } else {
      return xanSPropBoundsRounds(reverse(act), al_at(r, 0n), al_at(r, 1n), al_at(r, 2n), al_wrap((rounds - 1n)));
    }
  }
}

/** Top-level certifying refutation search (with B&B split depth limit & preclassified NL info) */
export function xanSRefuteLiaEx(hypsLe: unknown, hypsTeq: unknown, allTids: unknown, terms: unknown, ccEqs: unknown, nlInfo: unknown, bbDepth: unknown): unknown {
  const initial = xanSLoadHyps(hypsLe, 0n, xanSMakeMixes(xanProperListLen(allTids)), null);
  const c0 = head(initial);
  if ((!(c0 === null))) {
    return [sym("cg"), null, c0];
  } else {
    const st0 = tail(initial);
    const staticNl = al_at(nlInfo, 0n);
    const dynNl = al_at(nlInfo, 1n);
    const hasMul = al_at(nlInfo, 2n);
    const nlVars = al_at(nlInfo, 3n);
    const st1 = ((ccEqs === null) ? st0 : xanSInjectCcEqs(ccEqs, st0));
    const st2 = ((staticNl === null) ? st1 : xanSInjectStaticNl(staticNl, allTids, terms, st1));
    const nr0 = xanSNormAndDedup(st2, 0n);
    if ((!(head(nr0) === null))) {
      return [sym("cg"), reverse(al_at(tail(nr0), 2n)), head(nr0)];
    } else {
      const st3 = tail(nr0);
      const er0 = (
        (dynNl === null)
          ? cons(st3, new Map())
          : (() => {
            const bs0 = xanSCollectBounds(al_at(st3, 3n), new Map(), new Map());
            const pb0 = xanSPropBoundsRounds(al_at(st3, 3n), head(bs0), tail(bs0), st3, 6n);
            return xanSEnrichNl(dynNl, allTids, terms, al_at(pb0, 0n), al_at(pb0, 1n), al_at(pb0, 2n), new Map());
          })()
      );
      const nr1 = (
        (al_at(head(er0), 1n) === al_at(st3, 1n))
          ? cons(null, head(er0))
          : xanSNormAndDedup(head(er0), al_at(st3, 1n))
      );
      if ((!(head(nr1) === null))) {
        return [sym("cg"), reverse(al_at(tail(nr1), 2n)), head(nr1)];
      } else {
        const polyHit = ((hasMul === null) ? null : xanSTryPolyContra(al_at(tail(nr1), 3n), dynNl, terms, tail(nr1)));
        if ((!(polyHit === null))) {
          return polyHit;
        } else {
          const ue = xanSElimUnitEqs(tail(nr1), nlVars, null, 40n);
          if ((!(al_at(ue, 0n) === null))) {
            return [sym("cg"), reverse(al_at(al_at(ue, 1n), 2n)), al_at(ue, 0n)];
          } else {
            const st4 = al_at(ue, 1n);
            const eqTrace = al_at(ue, 2n);
            const nr2 = (
              (dynNl === null)
                ? cons(null, st4)
                : (() => {
                  const bs1 = xanSCollectBounds(al_at(st4, 3n), new Map(), new Map());
                  const pb1 = xanSPropBoundsRounds(al_at(st4, 3n), head(bs1), tail(bs1), st4, 6n);
                  const er1 = xanSEnrichNl(dynNl, allTids, terms, al_at(pb1, 0n), al_at(pb1, 1n), al_at(pb1, 2n), tail(er0));
                  if ((al_at(head(er1), 1n) === al_at(st4, 1n))) {
                    return cons(null, head(er1));
                  } else {
                    return xanSNormAndDedup(head(er1), al_at(st4, 1n));
                  }
                })()
            );
            if ((!(head(nr2) === null))) {
              return [sym("cg"), reverse(al_at(tail(nr2), 2n)), head(nr2)];
            } else {
              const fmr = xanSFmLoop(tail(nr2), eqTrace);
              if (al_eq(al_at(fmr, 0n), sym("contra"))) {
                return [sym("cg"), reverse(al_at(al_at(fmr, 2n), 2n)), al_at(fmr, 1n)];
              } else if ((al_eq(al_at(fmr, 0n), sym("sat")) && (bbDepth < 8n))) {
                const bsr = xanSBacksubInt(al_at(fmr, 3n), new Map());
                if (al_eq(head(bsr), sym("gap"))) {
                  const gv = head(tail(bsr));
                  const gk = tail(tail(bsr));
                  const lexpr = xanLinVar(gv);
                  const leftLe = xanLinAdd(lexpr, xanLinConst((0n - gk)));
                  const rightLe = xanLinAdd(xanLinNeg(lexpr), xanLinConst((gk + 1n)));
                  const lcert = xanSRefuteLiaEx(cons(leftLe, hypsLe), hypsTeq, allTids, terms, ccEqs, nlInfo, al_wrap((bbDepth + 1n)));
                  if ((lcert === null)) {
                    return null;
                  } else {
                    const rcert = xanSRefuteLiaEx(cons(rightLe, hypsLe), hypsTeq, allTids, terms, ccEqs, nlInfo, al_wrap((bbDepth + 1n)));
                    if ((rcert === null)) {
                      return null;
                    } else {
                      return [sym("split"), lexpr, gk, lcert, rcert];
                    }
                  }
                } else {
                  return null;
                }
              } else {
                return null;
              }
            }
          }
        }
      }
    }
  }
}

/**
 * Full VC Refuter: CC + Vector Read-Over-Write + LIA + Mandatory Kernel Gate
 * Build the ordered term ID list without allocating a second copy to reverse it.
 */
// local
function xanSCollectTidsLoop(n: bigint, acc: XanIntlist): XanIntlist {
  if ((n <= 0n)) {
    return acc;
  } else {
    const i = al_wrap((n - 1n));
    return xanSCollectTidsLoop(i, cons(i, acc));
  }
}

/** Find an exact opposing coefficient vector in a short hypothesis prefix. A miss still goes to full search. */
// local
function xanSQuickOpposite(hyps: readonly unknown[], idx: bigint, cs: readonly unknown[], threshold: unknown): bigint | null {
  if (((hyps === null) || (idx > 32n))) {
    return null;
  } else if (((caar(hyps) > threshold) && al_equal(cdar(hyps), cs))) {
    return idx;
  } else {
    return xanSQuickOpposite(tail(hyps), al_wrap((idx + 1n)), cs, threshold);
  }
}

/**
 * Build a plain CG certificate for a constant contradiction or two exact opposing inequalities.
 * Bank indices are in input order; the unmodified kernel replays all arithmetic and checks the conclusion.
 */
// local
function xanSQuickCg(hyps: readonly unknown[]): unknown {
  if ((hyps === null)) {
    return null;
  } else {
    const h = head(hyps);
    if ((tail(h) === null)) {
      if ((head(h) > 0n)) {
        return [sym("cg"), null, 0n];
      } else {
        return null;
      }
    } else if ((tail(hyps) === null)) {
      return null;
    } else {
      const idx = xanSQuickOpposite(tail(hyps), 1n, xanLinNegCoeffs(tail(h), null), (0n - head(h)));
      if ((idx === null)) {
        return null;
      } else {
        return [sym("cg"), [[sym("comb"), [cons(0n, 1n), cons(idx, 1n)]]], xanProperListLen(hyps)];
      }
    }
  }
}

/** Attempt a pure LIA refutation using precomputed nonlinear metadata and return the certificate only if the kernel checker verifies it. */
export function xanSProveLiaOnlyEx(hypsLe: unknown, hypsTeq: unknown, allTids: unknown, terms: unknown, nlInfo: unknown): unknown {
  const cert = al_or(
    xanSQuickCg(hypsLe),
    () => xanSRefuteLiaEx(hypsLe, hypsTeq, allTids, terms, null, nlInfo, 0n)
  );
  if (((!(cert === null)) && al_truthy(xanKCheckRefutation(hypsLe, hypsTeq, null, terms, cert, 0n)))) {
    return cert;
  } else {
    return null;
  }
}

/** Locate an existing 'vlen(v) term ID in the terms table for vector read-over-write axiom instantiation. */
export function xanSFindVlenId(tids: unknown, terms: unknown, v: unknown): unknown {
  if ((tids === null)) {
    return null;
  } else {
    const tid = head(tids);
    const td = (terms.get(tid) ?? null);
    if ((al_eq(al_at(td, 0n), sym("app")) &&
      al_eq(al_at(td, 1n), sym("vlen")) &&
      (xanProperListLen(al_at(td, 2n)) === 1n) &&
      (head(al_at(td, 2n)) === v))) {
      return tid;
    } else {
      return xanSFindVlenId(tail(tids), terms, v);
    }
  }
}

/** Add exact integer-vector edges using the same nonlinear inventory for every bound proof in this VC. */
export function xanSCcAddVecAxioms(tids: unknown, allTids: unknown, hypsLe: unknown, hypsTeq: unknown, terms: unknown, nlInfo: unknown, adj: unknown): unknown {
  if ((tids === null)) {
    return adj;
  } else {
    const tid = head(tids);
    const td = (terms.get(tid) ?? null);
    if ((al_eq(al_at(td, 0n), sym("app")) &&
      pairp(al_at(td, 1n)) &&
      al_eq(head(al_at(td, 1n)), sym("vref")) &&
      al_truthy(xanExactIntVecKindP(tail(al_at(td, 1n)))) &&
      (xanProperListLen(al_at(td, 2n)) === 2n))) {
      const vt = tail(al_at(td, 1n));
      const vs = nth(0n, al_at(td, 2n));
      const j = nth(1n, al_at(td, 2n));
      const ds = (terms.get(vs) ?? null);
      if ((al_eq(al_at(ds, 0n), sym("app")) &&
        pairp(al_at(ds, 1n)) &&
        al_eq(head(al_at(ds, 1n)), sym("vset")) &&
        al_eq(tail(al_at(ds, 1n)), vt) &&
        (xanProperListLen(al_at(ds, 2n)) === 3n))) {
        const v0 = nth(0n, al_at(ds, 2n));
        const i = nth(1n, al_at(ds, 2n));
        const x = nth(2n, al_at(ds, 2n));
        const vlenId = xanSFindVlenId(allTids, terms, v0);
        const eqIj = (
          (i === j)
            ? [sym("refl"), i]
            : (() => {
              const clt = xanSProveLiaOnlyEx(cons(xanLinLt(i, j), hypsLe), hypsTeq, allTids, terms, nlInfo);
              const cgt = xanSProveLiaOnlyEx(cons(xanLinLt(j, i), hypsLe), hypsTeq, allTids, terms, nlInfo);
              if (((!(clt === null)) && (!(cgt === null)))) {
                return [sym("lia-eq"), clt, cgt];
              } else {
                return null;
              }
            })()
        );
        if (((!(vlenId === null)) && (!(eqIj === null)))) {
          const cGe0 = xanSProveLiaOnlyEx(cons(xanLinAdd(xanLinVar(i), xanLinConst(1n)), hypsLe), hypsTeq, allTids, terms, nlInfo);
          const cLt = xanSProveLiaOnlyEx(cons(xanLinDiff(vlenId, i), hypsLe), hypsTeq, allTids, terms, nlInfo);
          if (((!(cGe0 === null)) && (!(cLt === null)))) {
            return xanSCcAddVecAxioms(tail(tids), allTids, hypsLe, hypsTeq, terms, nlInfo, xanSAdjAdd(adj, tid, x, [sym("vec-ref-set-same"), eqIj, vlenId, cGe0, cLt]));
          } else {
            return xanSCcAddVecAxioms(tail(tids), allTids, hypsLe, hypsTeq, terms, nlInfo, adj);
          }
        } else {
          return xanSCcAddVecAxioms(tail(tids), allTids, hypsLe, hypsTeq, terms, nlInfo, adj);
        }
      } else if ((al_eq(al_at(ds, 0n), sym("app")) &&
        pairp(al_at(ds, 1n)) &&
        al_eq(head(al_at(ds, 1n)), sym("vmake")) &&
        al_eq(tail(al_at(ds, 1n)), vt) &&
        (xanProperListLen(al_at(ds, 2n)) === 2n))) {
        const n = nth(0n, al_at(ds, 2n));
        const x = nth(1n, al_at(ds, 2n));
        const cGe0 = xanSProveLiaOnlyEx(cons(xanLinAdd(xanLinVar(j), xanLinConst(1n)), hypsLe), hypsTeq, allTids, terms, nlInfo);
        const cLt = xanSProveLiaOnlyEx(cons(xanLinDiff(n, j), hypsLe), hypsTeq, allTids, terms, nlInfo);
        if (((!(cGe0 === null)) && (!(cLt === null)))) {
          return xanSCcAddVecAxioms(tail(tids), allTids, hypsLe, hypsTeq, terms, nlInfo, xanSAdjAdd(adj, tid, x, [sym("vec-ref-make"), cGe0, cLt]));
        } else {
          return xanSCcAddVecAxioms(tail(tids), allTids, hypsLe, hypsTeq, terms, nlInfo, adj);
        }
      } else {
        return xanSCcAddVecAxioms(tail(tids), allTids, hypsLe, hypsTeq, terms, nlInfo, adj);
      }
    } else {
      return xanSCcAddVecAxioms(tail(tids), allTids, hypsLe, hypsTeq, terms, nlInfo, adj);
    }
  }
}

/**
 * Collect CC-relevant int terms (args of repeated-op app terms, hyps-tne int endpoints, or int nodes already in adj).
 * Any int term outside this set has degree 0 in adj, no tne, and no repeated-op app parent, so Nelson-Oppen LIA->CC
 * propagation on it can never trigger congr, ctor-inj, ctor-disjoint, or teq-contra.
 */
export function xanSAddIntArgs(args: XanIntlist, terms: ReadonlyMap<bigint, unknown>, m: XanIntuset): XanIntuset {
  if ((args === null)) {
    return m;
  } else {
    const a = head(args);
    if (al_truthy(xanTermIsIntP(a, terms))) {
      return xanSAddIntArgs(tail(args), terms, mapPut(m, a, true));
    } else {
      return xanSAddIntArgs(tail(args), terms, m);
    }
  }
}

/** Record all integer-typed argument term IDs from applications in one congruence bucket for targeted Nelson-Oppen equality probing. */
export function xanSAddBucketIntArgs(tids: XanIntlist, terms: ReadonlyMap<bigint, unknown>, m: XanIntuset): XanIntuset {
  if ((tids === null)) {
    return m;
  } else {
    const td = (terms.get(head(tids)) ?? null);
    return xanSAddBucketIntArgs(tail(tids), terms, xanSAddIntArgs(al_at(td, 2n), terms, m));
  }
}

/** Aggregate integer-typed application arguments across all multi-term congruence buckets into `m`. */
export function xanSAddBucketsIntArgs(buckets: readonly XanIntlist[], terms: ReadonlyMap<bigint, unknown>, m: XanIntuset): XanIntuset {
  if ((buckets === null)) {
    return m;
  } else {
    return xanSAddBucketsIntArgs(tail(buckets), terms, xanSAddBucketIntArgs(head(buckets), terms, m));
  }
}

/** Record integer-typed endpoints of term-disequality hypotheses in the set of Nelson-Oppen relevant integer terms. */
export function xanSAddTneInts(hypsTne: readonly [bigint, bigint][], terms: ReadonlyMap<bigint, unknown>, m: XanIntuset): XanIntuset {
  if ((hypsTne === null)) {
    return m;
  } else {
    const p = head(hypsTne);
    const a = p[0];
    const b = p[1];
    const m1: XanIntuset = (al_truthy(xanTermIsIntP(a, terms)) ? mapPut(m, a, true) : m);
    const m2: XanIntuset = (al_truthy(xanTermIsIntP(b, terms)) ? mapPut(m1, b, true) : m1);
    return xanSAddTneInts(tail(hypsTne), terms, m2);
  }
}

/** Record integer-typed nodes present in the congruence adjacency graph as Nelson-Oppen relevant integer terms. */
export function xanSAddAdjInts(ks: XanIntlist, terms: ReadonlyMap<bigint, unknown>, m: XanIntuset): XanIntuset {
  if ((ks === null)) {
    return m;
  } else {
    const k = head(ks);
    if (al_truthy(xanTermIsIntP(k, terms))) {
      return xanSAddAdjInts(tail(ks), terms, mapPut(m, k, true));
    } else {
      return xanSAddAdjInts(tail(ks), terms, m);
    }
  }
}

/** Collect the minimal set of integer term IDs shared across congruence buckets, disequalities, and EUF edges to avoid wasteful Nelson-Oppen probing. */
export function xanSCcRelevantInts(buckets: readonly XanIntlist[], hypsTne: readonly [bigint, bigint][], adj: ReadonlyMap<bigint, unknown>, terms: ReadonlyMap<bigint, unknown>): XanIntlist {
  const m0: XanIntuset = xanSAddBucketsIntArgs(buckets, terms, new Map());
  const m1: XanIntuset = xanSAddTneInts(hypsTne, terms, m0);
  const m2: XanIntuset = ((al_len(adj) === 0n) ? m1 : xanSAddAdjInts(mapKeys(adj), terms, m1));
  return mapKeys(m2);
}

/**
 * Propagate LIA-proved equalities between CC-relevant int terms into CC (for congruence on app args!)
 * Returns (cons changed-p adj)
 */
export function xanSCcAddLiaEqsInner(id1: unknown, rest: unknown, hypsLe: unknown, hypsTeq: unknown, allTids: unknown, terms: unknown, nlInfo: unknown, adj: unknown, chg: unknown): unknown {
  if ((rest === null)) {
    return cons(chg, adj);
  } else {
    const id2 = head(rest);
    if ((xanSCcFindProof(adj, id1, id2) === null)) {
      const clt = xanSProveLiaOnlyEx(cons(xanLinLt(id1, id2), hypsLe), hypsTeq, allTids, terms, nlInfo);
      if ((clt === null)) {
        return xanSCcAddLiaEqsInner(id1, tail(rest), hypsLe, hypsTeq, allTids, terms, nlInfo, adj, chg);
      } else {
        const cgt = xanSProveLiaOnlyEx(cons(xanLinLt(id2, id1), hypsLe), hypsTeq, allTids, terms, nlInfo);
        if ((cgt === null)) {
          return xanSCcAddLiaEqsInner(id1, tail(rest), hypsLe, hypsTeq, allTids, terms, nlInfo, adj, chg);
        } else {
          return xanSCcAddLiaEqsInner(id1, tail(rest), hypsLe, hypsTeq, allTids, terms, nlInfo, xanSAdjAdd(adj, id1, id2, [sym("lia-eq"), clt, cgt]), true);
        }
      }
    } else {
      return xanSCcAddLiaEqsInner(id1, tail(rest), hypsLe, hypsTeq, allTids, terms, nlInfo, adj, chg);
    }
  }
}

/** Probe pairs of relevant integer terms via LIA for implied equalities and add justified `'lia-eq` edges to the EUF graph. */
export function xanSCcAddLiaEqsLoop(tids: unknown, allTids: unknown, hypsLe: unknown, hypsTeq: unknown, terms: unknown, nlInfo: unknown, adj: unknown, chg: unknown): unknown {
  if (((tids === null) || (tail(tids) === null))) {
    return cons(chg, adj);
  } else {
    const r = xanSCcAddLiaEqsInner(head(tids), tail(tids), hypsLe, hypsTeq, allTids, terms, nlInfo, adj, chg);
    return xanSCcAddLiaEqsLoop(tail(tids), allTids, hypsLe, hypsTeq, terms, nlInfo, tail(r), head(r));
  }
}

/**
 * MANDATORY KERNEL-GATED REFUTATION ENTRYPOINT
 * Returns (cons 'ok cert) | (cons 'kernel-err msg) | (cons 'unproved nil)
 */
export function xanProveRefutationCore(hypsLe: unknown, hypsTeq: unknown, hypsTne: unknown, nextId: unknown, terms: unknown): unknown {
  const allTids = xanSCollectTidsLoop(nextId, null);
  const nlInfo = xanSClassifyNl(allTids, terms);
  const buckets = xanSCcBuildBuckets(allTids, terms);
  const adj0 = xanSCcInitHyps(hypsTeq, new Map());
  const adj1 = xanSCcAddStructProjs(allTids, terms, adj0);
  const adj2 = xanSCcAddVecAxioms(allTids, allTids, hypsLe, hypsTeq, terms, nlInfo, adj1);
  const adj3 = xanSCcSaturateBuckets(buckets, terms, adj2, 5n);
  const ccHit = al_or(xanSCcCheckTne(hypsTne, adj3), () => xanSCcCheckDisjoint(allTids, terms, adj3));
  if ((!(ccHit === null))) {
    if (al_truthy(xanKCheckRefutation(hypsLe, hypsTeq, hypsTne, terms, ccHit, 0n))) {
      return cons(sym("ok"), ccHit);
    } else {
      return cons(sym("kernel-err"), "Internal kernel rejection on CC certificate");
    }
  } else {
    const ccEqs = xanSCcCollectIntEqs(allTids, terms, adj3, null);
    const liaCert = xanSRefuteLiaEx(hypsLe, hypsTeq, allTids, terms, ccEqs, nlInfo, 0n);
    if ((!(liaCert === null))) {
      if (al_truthy(xanKCheckRefutation(hypsLe, hypsTeq, hypsTne, terms, liaCert, 0n))) {
        return cons(sym("ok"), liaCert);
      } else {
        return cons(sym("kernel-err"), "Internal kernel rejection on LIA certificate");
      }
    } else {
      const ccInts = ((nextId > 48n) ? null : xanSCcRelevantInts(buckets, hypsTne, adj3, terms));
      if (((ccInts === null) || (tail(ccInts) === null))) {
        return cons(sym("unproved"), null);
      } else {
        const noR = xanSCcAddLiaEqsLoop(ccInts, allTids, hypsLe, hypsTeq, terms, nlInfo, adj3, null);
        if ((head(noR) === null)) {
          return cons(sym("unproved"), null);
        } else {
          const adj4 = tail(noR);
          const adj5 = xanSCcSaturateBuckets(buckets, terms, adj4, 4n);
          const ccHit2 = al_or(xanSCcCheckTne(hypsTne, adj5), () => xanSCcCheckDisjoint(allTids, terms, adj5));
          if ((!(ccHit2 === null))) {
            if (al_truthy(xanKCheckRefutation(hypsLe, hypsTeq, hypsTne, terms, ccHit2, 0n))) {
              return cons(sym("ok"), ccHit2);
            } else {
              return cons(sym("kernel-err"), "Internal kernel rejection on NO-CC certificate");
            }
          } else {
            const ccEqs2 = xanSCcCollectIntEqs(allTids, terms, adj5, null);
            const liaCert2 = (
              (ccEqs2 === null)
                ? null
                : xanSRefuteLiaEx(hypsLe, hypsTeq, allTids, terms, ccEqs2, nlInfo, 0n)
            );
            if ((liaCert2 === null)) {
              return cons(sym("unproved"), null);
            } else if (al_truthy(xanKCheckRefutation(hypsLe, hypsTeq, hypsTne, terms, liaCert2, 0n))) {
              return cons(sym("ok"), liaCert2);
            } else {
              return cons(sym("kernel-err"), "Internal kernel rejection on NO-LIA certificate");
            }
          }
        }
      }
    }
  }
}

/** Run the refutation prover in a scratch arena, avoiding graph construction for a direct CG contradiction. */
export function xanProveRefutation(hypsLe: unknown, hypsTeq: unknown, hypsTne: unknown, nextId: unknown, terms: unknown): unknown {
  {
    // with-arena
    const cert = xanSQuickCg(hypsLe);
    if ((cert === null)) {
      return xanProveRefutationCore(hypsLe, hypsTeq, hypsTne, nextId, terms);
    } else if (al_truthy(xanKCheckRefutation(hypsLe, hypsTeq, hypsTne, terms, cert, 0n))) {
      return cons(sym("ok"), cert);
    } else {
      return cons(sym("kernel-err"), "Internal kernel rejection on direct CG certificate");
    }
  }
}

