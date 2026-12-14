// [Alien pure view (ts) | 150 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
function mapPut(m: any, k: any, v: any): any { const out = new Map(m); out.set(k, v); return out; }
function mapDel(m: any, k: any): any { const out = new Map(m); out.delete(k); return out; }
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
function al_map_get_or(m: any, k: any, d: any): any { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
function al_list_head_or(xs: any, d: any): any { // head of list or default
  if (xs === null || xs === undefined) return d;
  if (!Array.isArray(xs)) throw new TypeError("list-head-or: expected list");
  return xs.length === 0 ? d : xs[0];
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Refines integer intervals, vector minimum/exact lengths, and `<`/`<=`/`=` vector relations from a comparison branch. */
export function xalVtAddCmpBounds(hd: unknown, a: unknown, b: unknown, isFx: unknown, vt: unknown): unknown {
  const al = xalVecLenExprSym(a, vt);
  const bl = xalVecLenExprSym(b, vt);
  const ba = xalExprIbound(a, vt);
  const bb = xalExprIbound(b, vt);
  const blo = (al_truthy(xalSafeBoundForCmp(head(bb), isFx)) ? head(bb) : null);
  const bhi = (al_truthy(xalSafeBoundForCmp(tail(bb), isFx)) ? tail(bb) : null);
  const alo = (al_truthy(xalSafeBoundForCmp(head(ba), isFx)) ? head(ba) : null);
  const ahi = (al_truthy(xalSafeBoundForCmp(tail(ba), isFx)) ? tail(ba) : null);
  if ((al_eq(hd, sym(">=")) || al_eq(hd, sym("fx>=")))) {
    const vt1 = ((symbolp(a) && (!(blo === null))) ? xalVtRefineIbound(vt, a, blo, null) : vt);
    const vt2 = ((symbolp(b) && (!(ahi === null))) ? xalVtRefineIbound(vt1, b, null, ahi) : vt1);
    const vt3 = (((!(al === null)) && (!(blo === null)) && (blo >= 1n)) ? xalVtMarkVlenMin(vt2, al, blo) : vt2);
    const vt4 = (((!(al === null)) && symbolp(b)) ? xalVtMarkLeVlen(vt3, b, al) : vt3);
    if ((symbolp(a) && symbolp(b))) {
      return xalVtMarkLeVlen(vt4, b, a);
    } else {
      return vt4;
    }
  } else if ((al_eq(hd, sym(">")) || al_eq(hd, sym("fx>")))) {
    const vt1 = ((symbolp(a) && (!(blo === null))) ? xalVtRefineIbound(vt, a, (blo + 1n), null) : vt);
    const vt2 = ((symbolp(b) && (!(ahi === null))) ? xalVtRefineIbound(vt1, b, null, (ahi - 1n)) : vt1);
    const vt3 = (((!(al === null)) && symbolp(b)) ? xalVtMarkLeVlen(xalVtMarkLtVlen(vt2, b, al), b, al) : vt2);
    const vt4 = ((symbolp(a) && symbolp(b)) ? xalVtMarkLeVlen(xalVtMarkLtVlen(vt3, b, a), b, a) : vt3);
    if (((!(al === null)) && (!(blo === null)) && (blo >= 0n))) {
      return xalVtMarkVlenMin(vt4, al, (blo + 1n));
    } else {
      return vt4;
    }
  } else if ((al_eq(hd, sym("<=")) || al_eq(hd, sym("fx<=")))) {
    return xalVtAddCmpBounds((al_truthy(isFx) ? sym("fx>=") : sym(">=")), b, a, isFx, vt);
  } else if ((al_eq(hd, sym("<")) || al_eq(hd, sym("fx<")))) {
    return xalVtAddCmpBounds((al_truthy(isFx) ? sym("fx>") : sym(">")), b, a, isFx, vt);
  } else if ((al_eq(hd, sym("=")) || al_eq(hd, sym("fx=")))) {
    const vt1 = xalVtAddCmpBounds((al_truthy(isFx) ? sym("fx>=") : sym(">=")), a, b, isFx, vt);
    const vt2 = xalVtAddCmpBounds((al_truthy(isFx) ? sym("fx>=") : sym(">=")), b, a, isFx, vt1);
    const vt3 = (((!(al === null)) && (!(bl === null))) ? xalVtMarkEqVlen(vt2, al, bl) : vt2);
    const vt4 = (((!(al === null)) && symbolp(b)) ? xalVtMarkVlenSym(vt3, al, b) : vt3);
    const vt5 = (((!(bl === null)) && symbolp(a)) ? xalVtMarkVlenSym(vt4, bl, a) : vt4);
    const vt6 = (
      ((!(al === null)) && (!(blo === null)) && (!(bhi === null)) && (blo === bhi) && (blo >= 0n))
        ? xalVtMarkVlenExact(vt5, al, blo)
        : vt5
    );
    if (((!(bl === null)) && (!(alo === null)) && (!(ahi === null)) && (alo === ahi) && (alo >= 0n))) {
      return xalVtMarkVlenExact(vt6, bl, alo);
    } else {
      return vt6;
    }
  } else {
    return vt;
  }
}

/** Retrieves the set of typed functions whose declared return type is `i64`, from `vt`. */
export function xalVtGetFix61Fns(vt: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  return al_map_get_or(vt, 15n, new Map());
}

/**
 * A call to such a function is a valid `fx*` operand for exactly the reason a declared `i64` parameter is: the
 * runtime guards a typed `i64` return into the 61-bit fixnum range (an out-of-range result raises
 * "i64 overflow" instead of returning), so the call either fails or yields a fixnum.
 */
export function xalVtIsFix61CallP(vt: ReadonlyMap<unknown, unknown>, hd: unknown): boolean {
  return (symbolp(hd) && al_bool(xalVtGetFix61Fns(vt).has(hd)));
}

/** Checks that every operand in an argument list is statically proven to stay within the 61-bit fixnum range. */
export function xalFix61ExprListP(args: unknown, vt: unknown): unknown {
  if ((args === null)) {
    return true;
  } else if (al_truthy(xalFix61ExprP(head(args), vt))) {
    return xalFix61ExprListP(tail(args), vt);
  } else {
    return null;
  }
}

/** Checks whether an expression is guaranteed to produce a 61-bit signed fixnum (preventing runtime trap mismatch). */
export function xalFix61ExprP(expr: unknown, vt: unknown): unknown {
  if (numberp(expr)) {
    return xalSafeConstForCmp(expr, true);
  } else if (symbolp(expr)) {
    return xalVtIsFixP(vt, expr);
  } else if ((pairp(expr) && al_truthy(xalProperListP(expr)) && symbolp(head(expr)))) {
    const hd = head(expr);
    const args = tail(expr);
    if ((!(xalFxBinIntFn(hd) === null))) {
      return xalFix61ExprListP(args, vt);
    } else if ((al_eq(hd, sym("if")) && (xalProperListLen(args) === 3n))) {
      return (al_truthy(xalFix61ExprP(nth(1n, args), vt)) ? xalFix61ExprP(nth(2n, args), vt) : null);
    } else if (al_truthy(xalVtIsFix61CallP(vt, hd))) {
      return true;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Applies De Morgan's law on `(not (or a b ...))` to record negated refinement facts for every disjunct. */
export function xalVtAddNzFromNotOr(args: unknown, vt: unknown): unknown {
  if ((args === null)) {
    return vt;
  } else {
    return xalVtAddNzFromNotOr(tail(args), xalVtAddNzFromPred([sym("not"), head(args)], vt));
  }
}

/** Folds a conjunction of predicate expressions into `vt` to refine nonzero, interval, and vector-length facts. */
export function xalVtAddNzFromPreds(preds: unknown, vt: unknown): unknown {
  if ((preds === null)) {
    return vt;
  } else {
    return xalVtAddNzFromPreds(tail(preds), xalVtAddNzFromPred(head(preds), vt));
  }
}

/** Extracts nonzero-divisor and comparison-bound refinements from a branch condition or `requires` predicate. */
export function xalVtAddNzFromPred(pred: unknown, vt: unknown): unknown {
  if ((!(pairp(pred) && al_truthy(xalProperListP(pred)) && symbolp(head(pred))))) {
    return vt;
  } else {
    const hd = head(pred);
    const args = tail(pred);
    const len_2 = xalProperListLen(args);
    if (al_eq(hd, sym("and"))) {
      return xalVtAddNzFromPreds(args, vt);
    } else if ((al_eq(hd, sym("not")) && (len_2 === 1n))) {
      const inner = head(args);
      if ((!(pairp(inner) && al_truthy(xalProperListP(inner)) && symbolp(head(inner))))) {
        return vt;
      } else {
        const ihd = head(inner);
        const iargs = tail(inner);
        const ilen = xalProperListLen(tail(inner));
        if ((al_eq(ihd, sym("not")) && (ilen === 1n))) {
          return xalVtAddNzFromPred(head(iargs), vt);
        } else if ((al_eq(ihd, sym("null")) && (ilen === 1n) && symbolp(head(iargs)))) {
          return xalT18VtMarkNonnull(vt, head(iargs));
        } else if (al_eq(ihd, sym("or"))) {
          return xalVtAddNzFromNotOr(iargs, vt);
        } else if (((al_eq(ihd, sym("eq")) || al_eq(ihd, sym("equal"))) && (ilen === 2n))) {
          return xalT12VtNarrowSymEq(nth(0n, iargs), nth(1n, iargs), null, vt);
        } else if (((al_eq(ihd, sym("=")) || al_eq(ihd, sym("fx="))) && (ilen === 2n))) {
          const a = nth(0n, iargs);
          const b = nth(1n, iargs);
          const isFx = al_eq(ihd, sym("fx="));
          if ((symbolp(a) && al_truthy(xalZeroLitP(b, isFx)))) {
            return xalVtMarkNz(vt, a, isFx);
          } else if ((symbolp(b) && al_truthy(xalZeroLitP(a, isFx)))) {
            return xalVtMarkNz(vt, b, isFx);
          } else {
            return vt;
          }
        } else if ((al_eq(ihd, sym("<=")) && (ilen === 2n))) {
          return xalVtAddNzFromPred([sym(">"), nth(0n, iargs), nth(1n, iargs)], vt);
        } else if ((al_eq(ihd, sym("fx<=")) && (ilen === 2n))) {
          return xalVtAddNzFromPred([sym("fx>"), nth(0n, iargs), nth(1n, iargs)], vt);
        } else if ((al_eq(ihd, sym(">=")) && (ilen === 2n))) {
          return xalVtAddNzFromPred([sym("<"), nth(0n, iargs), nth(1n, iargs)], vt);
        } else if ((al_eq(ihd, sym("fx>=")) && (ilen === 2n))) {
          return xalVtAddNzFromPred([sym("fx<"), nth(0n, iargs), nth(1n, iargs)], vt);
        } else if ((al_eq(ihd, sym("<")) && (ilen === 2n))) {
          return xalVtAddNzFromPred([sym(">="), nth(0n, iargs), nth(1n, iargs)], vt);
        } else if ((al_eq(ihd, sym("fx<")) && (ilen === 2n))) {
          return xalVtAddNzFromPred([sym("fx>="), nth(0n, iargs), nth(1n, iargs)], vt);
        } else if ((al_eq(ihd, sym(">")) && (ilen === 2n))) {
          return xalVtAddNzFromPred([sym("<="), nth(0n, iargs), nth(1n, iargs)], vt);
        } else if ((al_eq(ihd, sym("fx>")) && (ilen === 2n))) {
          return xalVtAddNzFromPred([sym("fx<="), nth(0n, iargs), nth(1n, iargs)], vt);
        } else {
          return vt;
        }
      }
    } else if ((len_2 === 2n)) {
      const a = nth(0n, args);
      const b = nth(1n, args);
      const isFx = xalFxCmpOpP(hd);
      const vt1 = ((al_eq(hd, sym(">")) || al_eq(hd, sym("fx>"))) ? ((symbolp(a) && al_truthy(xalSafeConstForCmp(b, isFx)) && (b >= 0n)) ? xalVtMarkNz(vt, a, isFx) : ((symbolp(b) && al_truthy(xalSafeConstForCmp(a, isFx)) && (a <= 0n)) ? xalVtMarkNz(vt, b, isFx) : vt)) : ((al_eq(hd, sym("<")) || al_eq(hd, sym("fx<"))) ? ((symbolp(a) && al_truthy(xalSafeConstForCmp(b, isFx)) && (b <= 0n)) ? xalVtMarkNz(vt, a, isFx) : ((symbolp(b) && al_truthy(xalSafeConstForCmp(a, isFx)) && (a >= 0n)) ? xalVtMarkNz(vt, b, isFx) : vt)) : ((al_eq(hd, sym(">=")) || al_eq(hd, sym("fx>="))) ? ((symbolp(a) && al_truthy(xalSafeConstForCmp(b, isFx)) && (b >= 1n)) ? xalVtMarkNz(vt, a, isFx) : ((symbolp(b) && al_truthy(xalSafeConstForCmp(a, isFx)) && (a <= -1n)) ? xalVtMarkNz(vt, b, isFx) : vt)) : ((al_eq(hd, sym("<=")) || al_eq(hd, sym("fx<="))) ? ((symbolp(a) && al_truthy(xalSafeConstForCmp(b, isFx)) && (b <= -1n)) ? xalVtMarkNz(vt, a, isFx) : ((symbolp(b) && al_truthy(xalSafeConstForCmp(a, isFx)) && (a >= 1n)) ? xalVtMarkNz(vt, b, isFx) : vt)) : ((al_eq(hd, sym("=")) || al_eq(hd, sym("fx="))) ? ((symbolp(a) && al_truthy(xalNonzeroLitP(b, isFx))) ? xalVtMarkNz(vt, a, isFx) : ((symbolp(b) && al_truthy(xalNonzeroLitP(a, isFx))) ? xalVtMarkNz(vt, b, isFx) : vt)) : ((al_eq(hd, sym("eq")) || al_eq(hd, sym("equal"))) ? xalT12VtNarrowSymEq(a, b, true, vt) : ((al_eq(hd, sym("has")) || al_eq(hd, sym("map-has"))) ? xalT18VtMarkHas(vt, a, b) : vt)))))));
      return xalVtAddCmpBounds(hd, a, b, isFx, vt1);
    } else {
      return vt;
    }
  }
}

/** Verifies that a division/modulo divisor is statically known nonzero (unbounded or mod-2^61 for fixnum ops). */
export function xalDivDivisorSafeP(dexpr: unknown, vt: unknown, isFx: unknown): unknown {
  if (numberp(dexpr)) {
    return xalNonzeroLitP(dexpr, isFx);
  } else if (symbolp(dexpr)) {
    return xalVtIsNzP(vt, dexpr, isFx);
  } else {
    return null;
  }
}

/** Checks that a `*-vec-make` length argument is statically proven to lie in `[0, maxcap]`. */
export function xalVecLenArgSafeP(nexpr: unknown, maxcap: unknown, vt: unknown): unknown {
  const b = xalExprIbound(nexpr, vt);
  return (
    al_bool((!(head(b) === null))) &&
    (al_bool((head(b) >= 0n)) && (al_bool((!(tail(b) === null))) && al_bool((tail(b) <= maxcap))))
  );
}

/** Proves a packed lane is either a fixnum or an integer within the full signed 64-bit range. */
export function xalI64ValSafeP(vexpr: unknown, vt: unknown): unknown {
  return al_or(
    xalFix61ExprP(vexpr, vt),
    () => (() => {
      const b = xalExprIbound(vexpr, vt);
      return (
        al_bool((!(head(b) === null))) &&
        (
          al_bool((head(b) >= xalI64MinVal())) &&
          (al_bool((!(tail(b) === null))) && al_bool((tail(b) <= xalI64MaxVal())))
        )
      );
    })()
  );
}

/** Verifies that an integer expression's interval fits inside signed 32-bit `[-2^31, 2^31-1]` without wrapping mismatch. */
export function xalI32ValSafeP(vexpr: unknown, vt: unknown): unknown {
  const b = xalExprIbound(vexpr, vt);
  return (
    al_bool((!(head(b) === null))) &&
    (
      al_bool((head(b) >= xalI32MinVal())) &&
      (al_bool((!(tail(b) === null))) && al_bool((tail(b) <= xalI32MaxVal())))
    )
  );
}

/** Verifies that an integer expression's interval fits inside unsigned byte range `[0, 255]`. */
export function xalU8ValSafeP(vexpr: unknown, vt: unknown): unknown {
  const b = xalExprIbound(vexpr, vt);
  return (
    al_bool((!(head(b) === null))) &&
    (al_bool((head(b) >= 0n)) && (al_bool((!(tail(b) === null))) && al_bool((tail(b) <= 255n))))
  );
}

/** Verifies that every operand of an arithmetic expression can safely convert to a runtime float value. */
export function xalF32ArgsSafeP(args: unknown, vt: unknown): unknown {
  if ((args === null)) {
    return true;
  } else if (al_truthy(xalF32ValSafeP(head(args), vt))) {
    return xalF32ArgsSafeP(tail(args), vt);
  } else {
    return null;
  }
}

/** Checks that an expression is statically known numeric and trap-free so f32 conversion matches the Lean model. */
export function xalF32ValSafeP(vexpr: unknown, vt: unknown): unknown {
  if (numberp(vexpr)) {
    return true;
  } else if (symbolp(vexpr)) {
    const k = (vt.get(vexpr) ?? null);
    return (
      al_eq(k, sym("float"))
        ? true
        : (
          (al_eq(k, sym("int")) && (!(al_truthy(xalVtIsExactIntP(vt, vexpr)))))
            ? true
            : al_or(
              xalVtIsFixP(vt, vexpr),
              () => (
                al_bool((!(head(xalVtGetIbound(vt, vexpr)) === null))) ||
                al_bool((!(tail(xalVtGetIbound(vt, vexpr)) === null)))
              )
            )
        )
    );
  } else if ((pairp(vexpr) && al_truthy(xalProperListP(vexpr)) && symbolp(head(vexpr)))) {
    const hd = head(vexpr);
    const args = tail(vexpr);
    const alen = xalProperListLen(args);
    if ((al_eq(hd, sym("+")) || al_eq(hd, sym("*")))) {
      return xalF32ArgsSafeP(args, vt);
    } else if (al_eq(hd, sym("-"))) {
      return ((alen >= 1n) ? xalF32ArgsSafeP(args, vt) : null);
    } else if ((al_eq(hd, sym("/")) || al_eq(hd, sym("mod")))) {
      return (
        (alen === 2n)
          ? (
            al_truthy(xalF32ValSafeP(nth(0n, args), vt))
              ? (
                al_truthy(xalF32ValSafeP(nth(1n, args), vt))
                  ? xalDivDivisorSafeP(nth(1n, args), vt, null)
                  : null
              )
              : null
          )
          : null
      );
    } else if ((al_eq(hd, sym("f32-vec-ref")) ||
      al_eq(hd, sym("i32-vec-ref")) ||
      al_eq(hd, sym("u8-vec-ref")) ||
      al_eq(hd, sym("i64-vec-ref")) ||
      al_eq(hd, sym("i32-vec-dot")))) {
      return xalVecSafeP(hd, args, vt);
    } else if (((al_eq(hd, sym("i32-vec-sum")) || al_eq(hd, sym("i32-vec-len"))) && (alen === 1n))) {
      return (symbolp(head(args)) && al_eq((vt.get(head(args)) ?? null), sym("i32vec")));
    } else if (((al_eq(hd, sym("u8-vec-sum")) || al_eq(hd, sym("u8-vec-len"))) && (alen === 1n))) {
      return (symbolp(head(args)) && al_eq((vt.get(head(args)) ?? null), sym("u8vec")));
    } else if (((al_eq(hd, sym("i64-vec-sum")) || al_eq(hd, sym("i64-vec-len"))) && (alen === 1n))) {
      return (symbolp(head(args)) && al_eq((vt.get(head(args)) ?? null), sym("i64vec")));
    } else if ((al_eq(hd, sym("f32-vec-len")) && (alen === 1n))) {
      return (symbolp(head(args)) && al_eq((vt.get(head(args)) ?? null), sym("f32vec")));
    } else if (((al_eq(hd, sym("len")) || al_eq(hd, sym("length"))) && (alen === 1n))) {
      return true;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Validates that every element in a literal list fits the target typed vector's element domain.
 * A quoted list is data, never code: its elements must be numeric literals (`(+ 1 2)` there traps at runtime).
 */
export function xalVecElemsSafeP(kind: unknown, xs: unknown, vt: unknown, quoted: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else {
    const x = head(xs);
    const litOk = (al_bool((quoted === null)) || (numberp(x) || (al_eq(kind, sym("f32")) && f64p(x))));
    const ok = (
      al_truthy(litOk)
        ? (al_eq(kind, sym("i64")) ? xalI64ValSafeP(x, vt) : (al_eq(kind, sym("i32")) ? xalI32ValSafeP(x, vt) : (al_eq(kind, sym("u8")) ? xalU8ValSafeP(x, vt) : xalF32ValSafeP(x, vt))))
        : null
    );
    if (al_truthy(ok)) {
      return xalVecElemsSafeP(kind, tail(xs), vt, quoted);
    } else {
      return null;
    }
  }
}

/** Proves a `*-vec-from-list` call uses a compile-time list within capacity whose elements cannot trap. */
export function xalVecFromListSafeP(kind: unknown, lexpr: unknown, maxcap: unknown, vt: unknown): unknown {
  return xalLetOkNil(
    elems(xalLiteralListElems(lexpr))(),
    (() => {
      const k = xalProperListLen(elems);
      return (
        (k >= 0n)
          ? ((k <= maxcap) ? xalVecElemsSafeP(kind, elems, vt, xalnTagP(lexpr, sym("quote"))) : null)
          : null
      );
    })()
  );
}

/**
 * Is `isym < len(w)` known for some vector `w` proven to have the same length as `vexpr`?  This is
 * what discharges a symbolic length index: the entry precondition `(= (len b) (len a))` puts `a`
 * and `b` in the equal-length graph, so a bound proved against `a` also bounds `b`.
 */
// local
function xalVtLtVlenViaEqP(vt: unknown, isym: unknown, vexpr: unknown): unknown {
  return xalT12LtVlenPeerP(xalVtGetListK(vt, 5n), vt, isym, vexpr);
}

/** Scans the recorded `< length` facts for one whose vector shares a proven length with `vexpr`. */
export function xalT12LtVlenPeerP(pairs: unknown, vt: unknown, isym: unknown, vexpr: unknown): unknown {
  if ((pairs === null)) {
    return null;
  } else if ((al_eq(head(head(pairs)), isym) && al_truthy(xalVecSameLenP(tail(head(pairs)), vexpr, vt)))) {
    return true;
  } else {
    return xalT12LtVlenPeerP(tail(pairs), vt, isym, vexpr);
  }
}

/** Proves a vector index satisfies `0 <= idx < len(v)` via interval bounds or symbolic `< vlen` facts. */
export function xalVecIdxSafeP(vexpr: unknown, iexpr: unknown, vt: unknown): unknown {
  const ib = xalExprIbound(iexpr, vt);
  const rg = xalVecKnownLenRange(vexpr, vt);
  const ml = head(rg);
  if (((!(head(ib) === null)) && (head(ib) >= 0n) && (!(tail(ib) === null)) && (tail(ib) < ml))) {
    return true;
  } else if (symbolp(iexpr)) {
    const vsym = xalVecBaseSym(vexpr, vt);
    const lsym = xalVecExprLenSym(vexpr, vt);
    return (
      (!(head(ib) === null))
        ? (
          (head(ib) >= 0n)
            ? al_or(
              ((!(vsym === null)) ? xalVtIsLtVlenP(vt, iexpr, vsym) : null),
              () => al_or(
                ((!(lsym === null)) ? xalVtIsLtVlenP(vt, iexpr, lsym) : null),
                () => ((!(vsym === null)) ? xalVtLtVlenViaEqP(vt, iexpr, vsym) : null)
              )
            )
            : null
        )
        : null
    );
  } else {
    return null;
  }
}

/** Proves a `u8-vec-find` start offset satisfies `0 <= start <= len(v)` so it cannot trigger an OOB trap. */
export function xalVecStartSafeP(vexpr: unknown, sexpr: unknown, vt: unknown): unknown {
  const sb = xalExprIbound(sexpr, vt);
  const rg = xalVecKnownLenRange(vexpr, vt);
  const ml = head(rg);
  if (((!(head(sb) === null)) && (head(sb) >= 0n) && (!(tail(sb) === null)) && (tail(sb) <= ml))) {
    return true;
  } else if (symbolp(sexpr)) {
    const vsym = xalVecBaseSym(vexpr, vt);
    const lsym = xalVecExprLenSym(vexpr, vt);
    return (
      (!(head(sb) === null))
        ? (
          (head(sb) >= 0n)
            ? al_or(
              ((!(vsym === null)) ? xalVtIsLeVlenP(vt, sexpr, vsym) : null),
              () => ((!(lsym === null)) ? xalVtIsLeVlenP(vt, sexpr, lsym) : null)
            )
            : null
        )
        : null
    );
  } else {
    return null;
  }
}

/** Lists typed-vector primitives that require static bounds, domain, or equal-length proofs before typed lowering. */
export function xalVecSafeOpP(hd: unknown): unknown {
  return (
    al_eq(hd, sym("i64-vec-make")) ||
    (
      al_eq(hd, sym("i64-vec-from-list")) ||
      (
        al_eq(hd, sym("i64-vec-ref")) ||
        (
          al_eq(hd, sym("i64-vec-set")) ||
          (
            al_eq(hd, sym("i32-vec-make")) ||
            (
              al_eq(hd, sym("i32-vec-from-list")) ||
              (
                al_eq(hd, sym("i32-vec-ref")) ||
                (
                  al_eq(hd, sym("i32-vec-set")) ||
                  (
                    al_eq(hd, sym("i32-vec-add")) ||
                    (
                      al_eq(hd, sym("i32-vec-dot")) ||
                      (
                        al_eq(hd, sym("u8-vec-make")) ||
                        (
                          al_eq(hd, sym("u8-vec-from-list")) ||
                          (
                            al_eq(hd, sym("u8-vec-ref")) ||
                            (
                              al_eq(hd, sym("u8-vec-set")) ||
                              (
                                al_eq(hd, sym("u8-vec-find")) ||
                                (
                                  al_eq(hd, sym("f32-vec-make")) ||
                                  (
                                    al_eq(hd, sym("f32-vec-from-list")) ||
                                    (
                                      al_eq(hd, sym("f32-vec-ref")) ||
                                      (
                                        al_eq(hd, sym("f32-vec-set")) ||
                                        (
                                          al_eq(hd, sym("f32-vec-add")) ||
                                          (al_eq(hd, sym("f32-vec-dot")) || al_eq(hd, sym("f32-vec-scale")))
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

/** Dispatches static trap-freedom proofs (capacity, bounds, element domain, equal length) for typed-vector ops. */
export function xalVecSafeP(op: unknown, args: unknown, vt: unknown): unknown {
  const alen = xalProperListLen(args);
  if ((al_eq(op, sym("i64-vec-make")) && (alen === 2n))) {
    return (
      al_truthy(xalVecLenArgSafeP(nth(0n, args), xalI64vecMaxLen(), vt))
        ? xalI64ValSafeP(nth(1n, args), vt)
        : null
    );
  } else if ((al_eq(op, sym("i64-vec-from-list")) && (alen === 1n))) {
    return xalVecFromListSafeP(sym("i64"), nth(0n, args), xalI64vecMaxLen(), vt);
  } else if ((al_eq(op, sym("i64-vec-ref")) && (alen === 2n))) {
    return xalVecIdxSafeP(nth(0n, args), nth(1n, args), vt);
  } else if ((al_eq(op, sym("i64-vec-set")) && (alen === 3n))) {
    return (
      al_truthy(xalVecIdxSafeP(nth(0n, args), nth(1n, args), vt))
        ? xalI64ValSafeP(nth(2n, args), vt)
        : null
    );
  } else if ((al_eq(op, sym("i32-vec-make")) && (alen === 2n))) {
    return (
      al_truthy(xalVecLenArgSafeP(nth(0n, args), xalI32vecMaxLen(), vt))
        ? xalI32ValSafeP(nth(1n, args), vt)
        : null
    );
  } else if ((al_eq(op, sym("i32-vec-from-list")) && (alen === 1n))) {
    return xalVecFromListSafeP(sym("i32"), nth(0n, args), xalI32vecMaxLen(), vt);
  } else if ((al_eq(op, sym("i32-vec-ref")) && (alen === 2n))) {
    return xalVecIdxSafeP(nth(0n, args), nth(1n, args), vt);
  } else if ((al_eq(op, sym("i32-vec-set")) && (alen === 3n))) {
    return (
      al_truthy(xalVecIdxSafeP(nth(0n, args), nth(1n, args), vt))
        ? xalI32ValSafeP(nth(2n, args), vt)
        : null
    );
  } else if (((al_eq(op, sym("i32-vec-add")) || al_eq(op, sym("i32-vec-dot"))) && (alen === 2n))) {
    return xalVecSameLenP(nth(0n, args), nth(1n, args), vt);
  } else if ((al_eq(op, sym("u8-vec-make")) && (alen === 2n))) {
    return (
      al_truthy(xalVecLenArgSafeP(nth(0n, args), xalU8vecMaxLen(), vt))
        ? xalU8ValSafeP(nth(1n, args), vt)
        : null
    );
  } else if ((al_eq(op, sym("u8-vec-from-list")) && (alen === 1n))) {
    return xalVecFromListSafeP(sym("u8"), nth(0n, args), xalU8vecMaxLen(), vt);
  } else if ((al_eq(op, sym("u8-vec-ref")) && (alen === 2n))) {
    return xalVecIdxSafeP(nth(0n, args), nth(1n, args), vt);
  } else if ((al_eq(op, sym("u8-vec-set")) && (alen === 3n))) {
    return (
      al_truthy(xalVecIdxSafeP(nth(0n, args), nth(1n, args), vt))
        ? xalU8ValSafeP(nth(2n, args), vt)
        : null
    );
  } else if ((al_eq(op, sym("u8-vec-find")) && (alen === 3n))) {
    return (
      al_truthy(xalU8ValSafeP(nth(1n, args), vt))
        ? xalVecStartSafeP(nth(0n, args), nth(2n, args), vt)
        : null
    );
  } else if ((al_eq(op, sym("f32-vec-make")) && (alen === 2n))) {
    return (
      al_truthy(xalVecLenArgSafeP(nth(0n, args), xalF32vecMaxLen(), vt))
        ? xalF32ValSafeP(nth(1n, args), vt)
        : null
    );
  } else if ((al_eq(op, sym("f32-vec-from-list")) && (alen === 1n))) {
    return xalVecFromListSafeP(sym("f32"), nth(0n, args), xalF32vecMaxLen(), vt);
  } else if ((al_eq(op, sym("f32-vec-ref")) && (alen === 2n))) {
    return xalVecIdxSafeP(nth(0n, args), nth(1n, args), vt);
  } else if ((al_eq(op, sym("f32-vec-set")) && (alen === 3n))) {
    return (
      al_truthy(xalVecIdxSafeP(nth(0n, args), nth(1n, args), vt))
        ? xalF32ValSafeP(nth(2n, args), vt)
        : null
    );
  } else if (((al_eq(op, sym("f32-vec-add")) || al_eq(op, sym("f32-vec-dot"))) && (alen === 2n))) {
    return xalVecSameLenP(nth(0n, args), nth(1n, args), vt);
  } else if ((al_eq(op, sym("f32-vec-scale")) && (alen === 2n))) {
    return xalF32ValSafeP(nth(1n, args), vt);
  } else {
    return null;
  }
}

/** Alias delegating typed-vector safety checks to `xal-vec-safe-p`. */
export function xalI64vecSafeP(op: unknown, args: unknown, vt: unknown): unknown {
  return xalVecSafeP(op, args, vt);
}

/**
 * Typed Native Emitter (<name>_typed for pure scalar, struct & ADT functions)
 * Converts all declared parameter types of a function into internal kinds, failing if any parameter is untyped/opaque.
 */
export function xalTypedParamKinds(ptypes: unknown, smap: unknown, dmap: unknown, acc: unknown): unknown {
  if ((ptypes === null)) {
    return cons(true, reverse(acc));
  } else {
    const k = xalTypeKind(head(ptypes), smap, dmap);
    if ((k === null)) {
      return cons(null, null);
    } else {
      return xalTypedParamKinds(tail(ptypes), smap, dmap, cons(k, acc));
    }
  }
}

/** Zips generic type parameter names with instantiated kind arguments into a substitution map. */
export function xalMakeTpEnv(tps: unknown, ks: unknown, acc: unknown): unknown {
  if (((tps === null) || (ks === null))) {
    return acc;
  } else {
    return xalMakeTpEnv(tail(tps), tail(ks), mapPut(acc, head(tps), head(ks)));
  }
}

/** Resolves a list of field types under a generic type-parameter map into concrete internal kinds. */
export function xalFieldKindsListIn(ftypes: unknown, tpEnv: unknown, smap: unknown, dmap: unknown, acc: unknown): unknown {
  if ((ftypes === null)) {
    return reverse(acc);
  } else {
    return xalFieldKindsListIn(tail(ftypes), tpEnv, smap, dmap, cons(xalFieldTypeKindIn(head(ftypes), tpEnv, smap, dmap), acc));
  }
}

/** Monomorphic wrapper resolving a struct or variant's field types into internal kinds. */
export function xalFieldKindsList(ftypes: unknown, smap: unknown, dmap: unknown, acc: unknown): unknown {
  return xalFieldKindsListIn(ftypes, null, smap, dmap, acc);
}

/** Unifies parallel lists of generic field type templates and actual argument kinds to infer type parameters. */
export function xalUnifyTypelist(fts: unknown, aks: unknown, tps: unknown, tpEnv: unknown, smap: unknown, dmap: unknown): unknown {
  if (((fts === null) && (aks === null))) {
    return cons(true, tpEnv);
  } else if (((fts === null) || (aks === null))) {
    return cons(null, null);
  } else {
    return xalLetOk(
      (r(xalUnifyTypeTerm(head(fts), head(aks), tps, tpEnv, smap, dmap)))(),
      xalUnifyTypelist(tail(fts), tail(aks), tps, r, smap, dmap)
    );
  }
}

/** Unifies one generic type expression against an inferred argument kind, extending or checking `tp-env`. */
export function xalUnifyTypeTerm(ft: unknown, argK: unknown, tps: unknown, tpEnv: unknown, smap: unknown, dmap: unknown): unknown {
  if (al_truthy(xalT14RefTypeP(ft))) {
    const rk = xalT14RefKind(ft, tpEnv, smap, dmap);
    if ((rk === null)) {
      return xalUnifyTypeTerm(head(tail(ft)), argK, tps, tpEnv, smap, dmap);
    } else if (al_truthy(xalKindBoundaryOkP(argK, xalT14ValueKind(rk), true))) {
      return cons(true, tpEnv);
    } else {
      return cons(null, null);
    }
  } else if ((symbolp(ft) && (!(member(ft, tps) === null)))) {
    if (tpEnv.has(ft)) {
      if (al_equal((tpEnv.get(ft) ?? null), argK)) {
        return cons(true, tpEnv);
      } else {
        return cons(null, null);
      }
    } else {
      return cons(true, mapPut(tpEnv, ft, argK));
    }
  } else if ((pairp(ft) && al_truthy(xalProperListP(ft)) && symbolp(head(ft)))) {
    const hs = stringDowncase(al_str(head(ft)));
    const fargs = tail(ft);
    if ((al_equal(hs, "list") && (xalProperListLen(fargs) === 1n) && al_truthy(xalListKindP(argK)))) {
      return xalUnifyTypeTerm(head(fargs), head(tail(argK)), tps, tpEnv, smap, dmap);
    } else if ((pairp(argK) &&
      (al_truthy(xalnTagP(argK, sym("data"))) || al_truthy(xalnTagP(argK, sym("struct")))) &&
      al_truthy(xalnTagP(ft, head(tail(argK)))))) {
      const nm = head(tail(argK));
      const allPs = ((al_truthy(xalnTagP(argK, sym("data"))) && (!(dmap === null)) && dmap.has(nm)) ? xalDarecAllParams((dmap.get(nm) ?? null)) : ((al_truthy(xalnTagP(argK, sym("struct"))) && (!(smap === null)) && smap.has(nm)) ? xalSrecAllParams((smap.get(nm) ?? null)) : null));
      const vfargs = (
        ((!(allPs === null)) && (xalProperListLen(fargs) === xalProperListLen(allPs)))
          ? xalFilterTypeArgs(fargs, allPs, null)
          : fargs
      );
      if ((xalProperListLen(vfargs) === xalProperListLen(xalKindTargs(argK)))) {
        return xalUnifyTypelist(vfargs, xalKindTargs(argK), tps, tpEnv, smap, dmap);
      } else {
        return cons(null, null);
      }
    } else {
      return cons(null, null);
    }
  } else {
    const fk = xalFieldTypeKindIn(ft, null, smap, dmap);
    if (al_equal(fk, argK)) {
      return cons(true, tpEnv);
    } else {
      return cons(null, null);
    }
  }
}

/** Materializes the ordered list of inferred type arguments once unification has bound every type parameter. */
export function xalResolveTargsFromMap(tps: unknown, tpEnv: unknown, acc: unknown): unknown {
  if ((tps === null)) {
    return cons(true, reverse(acc));
  } else if ((!tpEnv.has(head(tps)))) {
    return cons(null, null);
  } else {
    return xalResolveTargsFromMap(tail(tps), tpEnv, cons((tpEnv.get(head(tps)) ?? null), acc));
  }
}

/**
 * Type-checks constructor arguments while unifying polymorphic type parameters left-to-right for typed emission
 * (an unvalidated argument unifies by its shape; generic payloads are read back as unvalidated).
 */
export function xalTypedInferCtorArgs(args: unknown, ftypes: unknown, tps: unknown, tpEnv: unknown, vt: unknown, tsigs: unknown, tenv: unknown, astrs: unknown): unknown {
  if (((args === null) && (ftypes === null))) {
    return cons(true, cons(tpEnv, reverse(astrs)));
  } else if (((args === null) || (ftypes === null))) {
    return cons(null, null);
  } else {
    const ft = head(ftypes);
    const ref = (
      al_truthy(xalT14RefTypeP(ft))
        ? xalT14RefKind(ft, tpEnv, xalTenvSmap(tenv), xalTenvDmap(tenv))
        : null
    );
    const ek = ((symbolp(ft) && al_truthy(member(ft, tps)) && tpEnv.has(ft)) ? (tpEnv.get(ft) ?? null) : null);
    const ar = xalTypedExpr(head(args), vt, tsigs, tenv, null, ek);
    if ((ar === null)) {
      return cons(null, null);
    } else {
      return xalLetOkOr(
        xalFailCons,
        (ur(xalUnifyTypeTerm(ft, xalStripUtd(head(ar)), tps, tpEnv, xalTenvSmap(tenv), xalTenvDmap(tenv))))(),
        xalTypedInferCtorArgs(tail(args), tail(ftypes), tps, ur, vt, tsigs, tenv, cons(xalT14Pack(ref, tail(ar)), astrs))
      );
    }
  }
}

/** Type-checks constructor arguments inside contract terms while unifying generic type parameters (by shape). */
export function xalContractInferCtorArgs(args: unknown, ftypes: unknown, tps: unknown, tpEnv: unknown, vt: unknown, tsigs: unknown, tenv: unknown, astrs: unknown): unknown {
  if (((args === null) && (ftypes === null))) {
    return cons(true, cons(tpEnv, reverse(astrs)));
  } else if (((args === null) || (ftypes === null))) {
    return cons(null, null);
  } else {
    const ft = head(ftypes);
    const ref = (
      al_truthy(xalT14RefTypeP(ft))
        ? xalT14RefKind(ft, tpEnv, xalTenvSmap(tenv), xalTenvDmap(tenv))
        : null
    );
    const ek = ((symbolp(ft) && al_truthy(member(ft, tps)) && tpEnv.has(ft)) ? (tpEnv.get(ft) ?? null) : null);
    const ar = xalContractTerm(head(args), vt, tsigs, tenv, ek);
    if ((ar === null)) {
      return cons(null, null);
    } else {
      return xalLetOkOr(
        xalFailCons,
        (ur(xalUnifyTypeTerm(ft, xalStripUtd(head(ar)), tps, tpEnv, xalTenvSmap(tenv), xalTenvDmap(tenv))))(),
        xalContractInferCtorArgs(tail(args), tail(ftypes), tps, ur, vt, tsigs, tenv, cons(xalT14Pack(ref, tail(ar)), astrs))
      );
    }
  }
}

/**
 * PROOF-1: the runtime never checks `bool` guards, so a bool-typed input (param, struct field,
 * data payload, list element) can hold ANY value; only its truthiness is meaningful.  Such values
 * get kind 'tbool (modelled as the Lean Bool "is truthy").  'tbool is accepted ONLY where a truth
 * test happens (if/cond/guard tests, and/or/not operands, contract props).  Every other use
 * (eq/equal, return, t/nil match patterns, stored results) fails the kind checks, i.e. fails closed.
 * Taints untrusted stored/input `bool` kinds into `'tbool` because the runtime does not enforce boolean tags.
 */
export function xalTaintKind(k: unknown): unknown {
  if (al_eq(k, sym("bool"))) {
    return sym("tbool");
  } else {
    return k;
  }
}

/** True for an unvalidated (utd . K) kind. */
export function xalUtdP(k: unknown): unknown {
  return (pairp(k) ? xalnTagP(k, sym("utd")) : null);
}

/** Strip a top-level unvalidated wrapper. */
export function xalStripUtd(k: unknown): unknown {
  if (al_truthy(xalUtdP(k))) {
    return tail(k);
  } else {
    return k;
  }
}

/** Kind of a value read from an unchecked position (`bool` keeps the truthiness-only 'tbool taint). */
export function xalUtdKind(k: unknown): unknown {
  if ((al_eq(k, sym("bool")) || al_eq(k, sym("tbool")))) {
    return sym("tbool");
  } else if (((k === null) || al_eq(k, sym("aval")) || al_truthy(xalUtdP(k)))) {
    return k;
  } else {
    return cons(sym("utd"), k);
  }
}

/** True for an unvalidated int. */
export function xalUtdIntP(k: unknown): unknown {
  return (al_truthy(xalUtdP(k)) ? al_eq(tail(k), sym("int")) : null);
}

/**
 * May a value of kind `actual` flow where `expected` is required at a re-validating boundary? Exact kinds, an
 * unvalidated value of the expected (non-bool) kind, a truthiness-only bool where the receiver re-taints it, or a
 * closed symbol union into a closed symbol union, whose membership the receiver proves (xal-t12-symset-flow-ok-p).
 */
export function xalKindBoundaryOkP(actual: unknown, expected: unknown, allowTbool: unknown): unknown {
  return (
    al_equal(actual, expected)
      ? true
      : al_or(
        (
          al_truthy(xalUtdP(actual))
            ? (al_equal(tail(actual), expected) && al_bool((!(al_eq(expected, sym("bool"))))))
            : null
        ),
        () => al_or(
          (al_truthy(allowTbool) ? (al_eq(actual, sym("tbool")) && al_eq(expected, sym("bool"))) : null),
          () => al_or(
            xalT12SymsetFlowOkP(xalStripUtd(actual), expected),
            () => xalT18KindFlowOkP(xalStripUtd(actual), expected)
          )
        )
      )
  );
}

/**
 * Join of two branch kinds at a control-flow merge: equal kinds, K with (utd . K) -> (utd . K), the union of two
 * closed symbol unions; nil otherwise.
 */
export function xalKindJoin(a: unknown, b: unknown): unknown {
  if (al_equal(a, b)) {
    return a;
  } else if ((al_truthy(xalUtdP(a)) && al_equal(tail(a), b))) {
    return a;
  } else if ((al_truthy(xalUtdP(b)) && al_equal(tail(b), a))) {
    return b;
  } else if ((al_truthy(xalT12SymsetKindP(a)) && al_truthy(xalT12SymsetKindP(b)))) {
    return xalT12SymsetJoin(a, b);
  } else if (al_truthy(xalT18KindFlowOkP(a, b))) {
    return a;
  } else {
    return null;
  }
}

/**
 * Are two operand kinds admissible for an int arithmetic op or comparison? Both validated ints, or exactly one
 * unvalidated (non-fx only): the runtime raises "Expected integer" on a mixed int/float or non-number operand.
 */
export function xalIntOperandPairOkP(ka: unknown, kb: unknown, isFx: unknown): unknown {
  return (
    (al_eq(ka, sym("int")) && al_eq(kb, sym("int")))
      ? true
      : (
        (!al_truthy(isFx))
          ? al_or(
            (al_eq(ka, sym("int")) ? xalUtdIntP(kb) : null),
            () => (al_truthy(xalUtdIntP(ka)) ? al_eq(kb, sym("int")) : null)
          )
          : null
      )
  );
}

/**
 * Result kind of a non-fx int arithmetic op over operand kinds: a validated int when any operand is validated
 * (mixed int/float operands trap), else an unvalidated int (float + float does not trap).
 */
export function xalIntArithKind(ks: unknown): unknown {
  if ((member(sym("int"), ks) === null)) {
    return cons(sym("utd"), sym("int"));
  } else {
    return sym("int");
  }
}

/** Left fold of the model-dependent aUtdInt over translated operands (runtime evaluation order). */
export function xalUtdArithFold(aop: unknown, items: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return acc;
  } else {
    return xalUtdArithFold(aop, tail(items), ("(aUtdInt " + xalLeanStr(aop) + " " + acc + " " + head(items) + ")"));
  }
}

/**
 * Lean term of an int arithmetic op over translated operands `rs` of kinds `ks`: exact Int arithmetic when any
 * operand is a validated int (a non-int operand traps there), else (F1) the model-dependent aUtdInt fold, since float op float
 * does not trap and an exact identity such as v - v = 0 would let a literal pattern or a proof see a wrong value.
 */
export function xalIntArithTerm(aop: unknown, ks: unknown, rs: unknown): unknown {
  if (al_truthy(xalUtdP(xalIntArithKind(ks)))) {
    return xalUtdArithFold(aop, tail(rs), head(rs));
  } else if ((al_equal(aop, "Int.fdiv") || al_equal(aop, "Int.fmod"))) {
    return ("(" + aop + " " + nth(0n, rs) + " " + nth(1n, rs) + ")");
  } else {
    return xalFoldInfix(aop, tail(rs), head(rs));
  }
}

/** Checks whether a typed expression result carries either a trusted `'bool` or truthiness-only `'tbool` kind. */
export function xalBoolishP(r: unknown): unknown {
  return ((!(r === null)) ? al_or(xalnTagP(r, sym("bool")), () => xalnTagP(r, sym("tbool"))) : null);
}

/** Lists operators and typed user functions guaranteed to return canonical runtime booleans (`t`/`nil`). */
export function xalRealBoolHeadP(hd: unknown, tsigs: unknown): unknown {
  return (
    (al_bool((!(tsigs === null))) && al_bool(tsigs.has(hd))) ||
    al_bool((!(member(
      hd,
      [
        sym("eq"),
        sym("equal"),
        sym("not"),
        sym("null"),
        sym("pairp"),
        sym("has"),
        sym("map-has"),
        sym("and"),
        sym("or"),
        sym("if"),
        sym("cond"),
        sym("case"),
        sym("match"),
        sym("progn"),
        sym("with-arena"),
        sym("let"),
        sym("par-let"),
        sym("let*"),
        sym("->>"),
        sym("<"),
        sym("<="),
        sym(">"),
        sym(">="),
        sym("="),
        sym("fx<"),
        sym("fx<="),
        sym("fx>"),
        sym("fx>="),
        sym("fx=")
      ]
    ) === null)))
  );
}

/**
 * A bool-kind result of a call is only trusted (t/nil) for comparison/predicate/control forms and
 * calls to typed user functions; any other producer (accessor, list/vec getter, ...) is arbitrary.
 */
export function xalTaintResult(expr: unknown, tsigs: unknown, r: unknown): unknown {
  if (((!(r === null)) &&
    al_eq(head(r), sym("bool")) &&
    pairp(expr) &&
    symbolp(head(expr)) &&
    (!(al_truthy(xalRealBoolHeadP(head(expr), tsigs)))))) {
    return cons(sym("tbool"), tail(r));
  } else {
    return r;
  }
}

/** Tests whether every operand kind in a list is a trusted canonical `'bool` rather than `'tbool`. */
export function xalKindsAllRealP(ks: unknown): unknown {
  if ((ks === null)) {
    return true;
  } else if (al_eq(head(ks), sym("bool"))) {
    return xalKindsAllRealP(tail(ks));
  } else {
    return null;
  }
}

/** Returns the last element of a non-empty list of operand kinds (used for `and` result typing). */
export function xalLastKind(ks: unknown): unknown {
  if ((tail(ks) === null)) {
    return head(ks);
  } else {
    return xalLastKind(tail(ks));
  }
}

/** and/or VALUE kind: (and ..) yields nil or its LAST operand; (or ..) yields its first truthy operand. */
export function xalAndorKind(hd: unknown, ks: unknown): unknown {
  if ((ks === null)) {
    return sym("bool");
  } else if (al_eq(hd, sym("and"))) {
    return xalLastKind(ks);
  } else if (al_truthy(xalKindsAllRealP(ks))) {
    return sym("bool");
  } else {
    return sym("tbool");
  }
}

/** Translates operands of `and`/`or` in typed mode, requiring every operand to be `'bool` or `'tbool`. */
export function xalTypedBoolOperands(args: unknown, vt: unknown, tsigs: unknown, tenv: unknown, ks: unknown, ss: unknown): unknown {
  if ((args === null)) {
    return cons(true, [reverse(ks), reverse(ss)]);
  } else {
    const r = xalTypedExpr(head(args), vt, tsigs, tenv, null, sym("bool"));
    if (al_truthy(xalBoolishP(r))) {
      return xalTypedBoolOperands(tail(args), vt, tsigs, tenv, cons(head(r), ks), cons(tail(r), ss));
    } else {
      return cons(null, null);
    }
  }
}

/** Validates that every operand of a contract-level `and`/`or` is `'bool` or `'tbool`. */
export function xalContractBoolOperands(args: unknown, vt: unknown, tsigs: unknown, tenv: unknown, ks: unknown): unknown {
  if ((args === null)) {
    return cons(true, reverse(ks));
  } else {
    const r = xalContractTerm(head(args), vt, tsigs, tenv, sym("bool"));
    if (al_truthy(xalBoolishP(r))) {
      return xalContractBoolOperands(tail(args), vt, tsigs, tenv, cons(head(r), ks));
    } else {
      return cons(null, null);
    }
  }
}

/**
 * Seeds the typed companion's value tracker with parameter kinds (tainting `bool` -> `tbool`), marking a
 * 61-bit fixnum fact only for `i64`/`fixnum` parameters: an exact `int` parameter may hold a bigint, so it
 * is marked exact-int instead and never gains a wrap/trap assumption.
 */
export function xalTypedBindVars(params: unknown, kinds: unknown, ptypes: unknown, vt: unknown, allowBig: unknown): unknown {
  if (((params === null) || (kinds === null))) {
    return vt;
  } else {
    const p = head(params);
    const pt = al_list_head_or(ptypes, null);
    const k = xalTaintKind(head(kinds));
    const vt1 = mapPut(vt, p, k);
    const vt2 = ((al_eq(k, sym("int")) && al_truthy(xalIntExactTypeP(pt))) ? xalVtMarkExactInt(vt1, p) : ((al_eq(k, sym("int")) && (allowBig === null) && (!al_truthy(xalIntExactTypeP(pt)))) ? xalVtMarkFix(vt1, p) : vt1));
    return xalTypedBindVars(tail(params), tail(kinds), (pairp(ptypes) ? tail(ptypes) : null), vt2, allowBig);
  }
}

/** Formats typed companion parameters as Lean `(__xal_var_x : LeanType)` binders. */
export function xalFmtTypedParamsLoop(params: unknown, kinds: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return xalJoin(reverse(acc), " ");
  } else {
    const tstr = xalKindLeanType(head(kinds));
    return xalFmtTypedParamsLoop(tail(params), tail(kinds), cons(("(" + xalLeanVar(head(params)) + " : " + tstr + ")"), acc));
  }
}

/** Maps integer arithmetic operators to Lean infix symbols or `Int.fdiv`/`Int.fmod` helpers. */
export function xalTypedArithOp(op: unknown): unknown {
  switch (op) {
    case sym("+"):
    {
      return "+";
    }
    case sym("-"):
    {
      return "-";
    }
    case sym("*"):
    {
      return "*";
    }
    case sym("/"):
    {
      return "Int.fdiv";
    }
    case sym("mod"):
    {
      return "Int.fmod";
    }
    default:
    {
      return null;
    }
  }
}

/** Maps numeric and fixnum comparison operators to Lean comparison operators. */
export function xalTypedCmpOp(op: unknown): unknown {
  switch (op) {
    case sym("<"):
    {
      return "<";
    }
    case sym("fx<"):
    {
      return "<";
    }
    case sym("<="):
    {
      return "<=";
    }
    case sym("fx<="):
    {
      return "<=";
    }
    case sym(">"):
    {
      return ">";
    }
    case sym("fx>"):
    {
      return ">";
    }
    case sym(">="):
    {
      return ">=";
    }
    case sym("fx>="):
    {
      return ">=";
    }
    case sym("="):
    {
      return "=";
    }
    case sym("fx="):
    {
      return "=";
    }
    default:
    {
      return null;
    }
  }
}

/** Translates a list of expressions in typed mode, optionally enforcing a uniform expected kind. */
export function xalTypedExprList(args: unknown, vt: unknown, tsigs: unknown, tenv: unknown, expectedK: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return cons(true, reverse(acc));
  } else {
    const r = xalTypedExpr(head(args), vt, tsigs, tenv, null, expectedK);
    if (((r === null) || ((!(expectedK === null)) && (!(al_equal(head(r), expectedK)))))) {
      return cons(null, null);
    } else {
      return xalTypedExprList(tail(args), vt, tsigs, tenv, expectedK, cons(tail(r), acc));
    }
  }
}

/**
 * Translates int-operator operands in typed mode: each must be an int or an unvalidated int (the result kind is
 * xal-int-arith-kind of the returned kinds) -> (cons t (cons kinds lean-strs)) | (cons nil nil).
 */
export function xalIntArgsTyped(args: unknown, vt: unknown, tsigs: unknown, tenv: unknown, ks: unknown, ss: unknown): unknown {
  if ((args === null)) {
    return cons(true, cons(reverse(ks), reverse(ss)));
  } else {
    const r = xalTypedExpr(head(args), vt, tsigs, tenv, null, sym("int"));
    if (((r === null) || (!(al_eq(head(r), sym("int")) || al_truthy(xalUtdIntP(head(r))))))) {
      return cons(null, null);
    } else {
      return xalIntArgsTyped(tail(args), vt, tsigs, tenv, cons(head(r), ks), cons(tail(r), ss));
    }
  }
}

/**
 * Translates call arguments against a typed callee's parameter kinds: exact kinds, or an unvalidated value the
 * callee's entry guard (or a constructor's field check) re-validates (xal-kind-boundary-ok-p).
 */
export function xalTypedCallArgs(args: unknown, paramKinds: unknown, vt: unknown, tsigs: unknown, tenv: unknown, acc: unknown): unknown {
  if (((args === null) && (paramKinds === null))) {
    return cons(true, reverse(acc));
  } else if (((args === null) || (paramKinds === null))) {
    return cons(null, null);
  } else {
    const storage = head(paramKinds);
    const base = xalT14ValueKind(storage);
    const r = xalTypedExpr(head(args), vt, tsigs, tenv, null, base);
    if (((r === null) || (!(al_truthy(xalKindBoundaryOkP(head(r), base, true)))))) {
      return cons(null, null);
    } else {
      return xalTypedCallArgs(tail(args), tail(paramKinds), vt, tsigs, tenv, cons(xalT14Pack(storage, tail(r)), acc));
    }
  }
}

/** Collects the set of symbols bound by a parallel `let` header so aliases do not capture shadowed names. */
export function xalCollectLetBoundSet(binds: unknown, acc: unknown): unknown {
  if ((binds === null)) {
    return acc;
  } else {
    const b = head(binds);
    if ((pairp(b) && (xalProperListLen(b) === 2n))) {
      const vs = (symbolp(head(b)) ? head(b) : ((pairp(head(b)) && symbolp(head(head(b)))) ? head(head(b)) : null));
      return xalCollectLetBoundSet(tail(binds), ((vs === null) ? acc : mapPut(acc, vs, true)));
    } else {
      return xalCollectLetBoundSet(tail(binds), acc);
    }
  }
}

/** Extracts a parallel list of packed-vector exact lengths (`nil` or `N`) from a parameter type list. */
// local
function xalParamVlensList(ptypes: unknown, acc: unknown): unknown {
  if ((ptypes === null)) {
    return reverse(acc);
  } else {
    return xalParamVlensList(tail(ptypes), cons(xalPackedVecTypeLen(head(ptypes)), acc));
  }
}

/** Collects `(param . N)` pairs for parameters annotated with length-indexed packed numeric vectors. */
// local
function xalVlenParamFacts(params: unknown, ptypes: unknown, acc: unknown): unknown {
  if (((params === null) || (ptypes === null))) {
    return reverse(acc);
  } else {
    const vl = xalPackedVecTypeLen(head(ptypes));
    return xalVlenParamFacts(tail(params), tail(ptypes), ((vl === null) ? acc : cons(cons(head(params), vl), acc)));
  }
}

/** Seeds exact vector lengths for length-indexed packed-vector parameters into `vt`. */
// local
function xalVtMarkVlenParams(vfacts: unknown, vt: unknown): unknown {
  if ((vfacts === null)) {
    return vt;
  } else {
    return xalVtMarkVlenParams(tail(vfacts), xalVtMarkVlenExact(vt, head(head(vfacts)), tail(head(vfacts))));
  }
}

/** Emits auto-discharged `(_h_vlenN : x.length = K := by ...)` binders on `_typed` definitions. */
// local
function xalVlenTypedBinders(vfacts: unknown, idx: unknown, acc: unknown): unknown {
  if ((vfacts === null)) {
    return reverse(acc);
  } else {
    const vf = head(vfacts);
    const lv = xalLeanVar(head(vf));
    const nstr = al_str(tail(vf));
    return xalVlenTypedBinders(tail(vfacts), al_wrap((idx + 1n)), cons(
      ("(_h_vlen" + al_str(idx) + " : " + lv + ".length = " + nstr + " := by first | rfl | decide | omega | (simp_all; done) | (simp_all; omega) | (simp_all [Int.fdiv_eq_ediv, Int.fmod_eq_emod]; omega))"),
      acc
    ));
  }
}

/** Emits `(_h_vlenN : x.length = K)` hypothesis binders on `_spec` theorems. */
// local
function xalVlenSpecBinders(vfacts: unknown, idx: unknown, acc: unknown): unknown {
  if ((vfacts === null)) {
    return reverse(acc);
  } else {
    const vf = head(vfacts);
    const lv = xalLeanVar(head(vf));
    const nstr = al_str(tail(vf));
    return xalVlenSpecBinders(tail(vfacts), al_wrap((idx + 1n)), cons(("(_h_vlen" + al_str(idx) + " : " + lv + ".length = " + nstr + ")"), acc));
  }
}

/** Generates ordered `_h_vlen0`, `_h_vlen1`, ... hypothesis names passed from `_spec` to `_typed`. */
// local
function xalVlenArgNames(vfacts: unknown, idx: unknown, acc: unknown): unknown {
  if ((vfacts === null)) {
    return reverse(acc);
  } else {
    return xalVlenArgNames(tail(vfacts), al_wrap((idx + 1n)), cons(("_h_vlen" + al_str(idx)), acc));
  }
}

/** Threads `let`/`let*` exact vector-length facts across bindings for return-length verification. */
// local
function xalExactVlenLetBinds(binds: unknown, vt: unknown, vtCur: unknown, tsigs: unknown, seqP: unknown, boundSet: unknown): unknown {
  if ((binds === null)) {
    return vtCur;
  } else {
    const b = head(binds);
    const lp = ((pairp(b) && (xalProperListLen(b) === 2n)) ? xalLetLhsParts(head(b)) : null);
    if ((lp === null)) {
      return vtCur;
    } else {
      const vsym = al_at(lp, 0n);
      const rhs = head(tail(b));
      const evVt = (al_truthy(seqP) ? vtCur : vt);
      const vt1 = xalVtClearNz(vtCur, vsym);
      const vt2 = xalVtBindI64vecInfoIn(vt1, vsym, rhs, evVt, boundSet);
      const ex = xalExprExactVecLen(rhs, evVt, tsigs);
      const vt3 = ((ex === null) ? vt2 : xalVtMarkVlenExact(vt2, vsym, ex));
      return xalExactVlenLetBinds(tail(binds), vt, vt3, tsigs, seqP, boundSet);
    }
  }
}

/** Returns the statically verified exact length of a packed-vector expression, or nil if unknown. */
// local
function xalExprExactVecLen(expr: unknown, vt: unknown, tsigs: unknown): unknown {
  if (symbolp(expr)) {
    return tail(xalVecKnownLenRange(expr, vt));
  } else if ((pairp(expr) && al_truthy(xalProperListP(expr)) && symbolp(head(expr)))) {
    const hd = head(expr);
    const args = tail(expr);
    const alen = xalProperListLen(args);
    if ((((alen === 2n) && (!(xalVecMakeMax(hd) === null))) ||
      ((alen === 1n) && (!(xalVecFromListMax(hd) === null))))) {
      return tail(xalVecKnownLenRange(expr, vt));
    } else if ((((al_eq(hd, sym("i64-vec-set")) ||
          al_eq(hd, sym("i32-vec-set")) ||
          al_eq(hd, sym("u8-vec-set")) ||
          al_eq(hd, sym("f32-vec-set"))) &&
        (alen === 3n)) ||
      (al_eq(hd, sym("f32-vec-scale")) && (alen === 2n)))) {
      return xalExprExactVecLen(head(args), vt, tsigs);
    } else if (((al_eq(hd, sym("i32-vec-add")) || al_eq(hd, sym("f32-vec-add"))) && (alen === 2n))) {
      const la = xalExprExactVecLen(nth(0n, args), vt, tsigs);
      const lb = xalExprExactVecLen(nth(1n, args), vt, tsigs);
      if (((!(la === null)) && (!(lb === null)) && (la === lb))) {
        return la;
      } else {
        return null;
      }
    } else if (al_truthy(xalT21cVecxOpP(hd))) {
      return xalT21cExactVecLen(hd, args, vt, tsigs);
    } else if ((al_eq(hd, sym("progn")) || al_eq(hd, sym("with-arena")))) {
      return xalPrognExactVecLen(args, vt, tsigs);
    } else if ((al_eq(hd, sym("if")) && (alen === 3n))) {
      const condE = nth(0n, args);
      const lt = xalExprExactVecLen(nth(1n, args), xalVtAddNzFromPred(condE, vt), tsigs);
      const lf = xalExprExactVecLen(nth(2n, args), xalVtAddNzFromPred([sym("not"), condE], vt), tsigs);
      if (((!(lt === null)) && (!(lf === null)) && (lt === lf))) {
        return lt;
      } else {
        return null;
      }
    } else if (((al_eq(hd, sym("let")) || al_eq(hd, sym("par-let")) || al_eq(hd, sym("let*"))) &&
      (alen >= 2n) &&
      al_truthy(xalProperListP(head(args))))) {
      const seqP = al_eq(hd, sym("let*"));
      const bset = (al_truthy(seqP) ? null : xalCollectLetBoundSet(head(args), new Map()));
      const vt2 = xalExactVlenLetBinds(head(args), vt, vt, tsigs, seqP, bset);
      return xalPrognExactVecLen(tail(args), vt2, tsigs);
    } else if (((!(tsigs === null)) && tsigs.has(hd))) {
      const sig = (tsigs.get(hd) ?? null);
      const rvl = al_at(sig, 3n);
      const pvlens = al_at(sig, 2n);
      if (((!(rvl === null)) && al_truthy(xalCallVlensOkP(args, pvlens, vt, tsigs)))) {
        return rvl;
      } else {
        return null;
      }
    } else if ((xalVtGetMapK(vt, 14n)).has(hd)) {
      const ent = ((xalVtGetMapK(vt, 14n)).get(hd) ?? null);
      const rvl = head(ent);
      const pvlens = tail(ent);
      if (((!(rvl === null)) && al_truthy(xalCallVlensOkP(args, pvlens, vt, tsigs)))) {
        return rvl;
      } else {
        return null;
      }
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Returns the statically verified exact length of the final expression in a `progn` body, or nil. */
// local
function xalPrognExactVecLen(exprs: unknown, vt: unknown, tsigs: unknown): unknown {
  if ((exprs === null)) {
    return null;
  } else if ((tail(exprs) === null)) {
    return xalExprExactVecLen(head(exprs), vt, tsigs);
  } else {
    return xalPrognExactVecLen(tail(exprs), vt, tsigs);
  }
}

/** Verifies that every call argument for a length-indexed callee parameter has the exact required length. */
// local
function xalCallVlensOkP(args: unknown, pvlens: unknown, vt: unknown, tsigs: unknown): unknown {
  if (((args === null) && (pvlens === null))) {
    return true;
  } else if (((args === null) || (pvlens === null))) {
    return null;
  } else if ((head(pvlens) === null)) {
    return xalCallVlensOkP(tail(args), tail(pvlens), vt, tsigs);
  } else if (al_equal(xalExprExactVecLen(head(args), vt, tsigs), head(pvlens))) {
    return xalCallVlensOkP(tail(args), tail(pvlens), vt, tsigs);
  } else {
    return null;
  }
}

/** Type-checks and translates `let`/`let*` bindings while propagating fix61, vector-length, and interval facts. */
export function xalTypedLetBindsIn(binds: unknown, vt: unknown, tsigs: unknown, tenv: unknown, seqP: unknown, boundSet: unknown, pnames: unknown, vstrs: unknown, vtCur: unknown): unknown {
  if ((binds === null)) {
    return cons(true, [reverse(pnames), reverse(vstrs), vtCur]);
  } else {
    const b = head(binds);
    const lp = ((pairp(b) && (xalProperListLen(b) === 2n)) ? xalLetLhsParts(head(b)) : null);
    if ((!(lp === null))) {
      const vsym = al_at(lp, 0n);
      const hasTy = al_at(lp, 1n);
      const vty = al_at(lp, 2n);
      const reqVl = (al_truthy(hasTy) ? xalPackedVecTypeLen(vty) : null);
      const ek = ((hasTy === null) ? null : xalTypeKind(vty, xalTenvSmap(tenv), xalTenvDmap(tenv)));
      if ((al_truthy(hasTy) && (ek === null))) {
        return cons(null, null);
      } else {
        const evVt = (al_truthy(seqP) ? vtCur : vt);
        const r = xalTypedExpr(head(tail(b)), evVt, tsigs, tenv, null, ek);
        const rhsVl = xalExprExactVecLen(head(tail(b)), evVt, tsigs);
        if (((r === null) ||
          ((!(ek === null)) && (!(al_equal(head(r), ek)))) ||
          ((!(reqVl === null)) && (!(al_equal(rhsVl, reqVl)))))) {
          return cons(null, null);
        } else {
          const vt1 = xalVtPutVar(vtCur, vsym, head(r));
          const vt1x = ((al_truthy(hasTy) && al_truthy(xalIntExactTypeP(vty))) ? xalVtMarkExactInt(vt1, vsym) : vt1);
          const vt2a = (
            (al_truthy(xalnTagP(r, sym("int"))) && al_truthy(xalFix61ExprP(head(tail(b)), evVt)))
              ? xalVtMarkFix(vt1x, vsym)
              : vt1x
          );
          const vt2b = xalVtBindI64vecInfoIn(vt2a, vsym, head(tail(b)), evVt, boundSet);
          const vt2 = ((rhsVl === null) ? vt2b : xalVtMarkVlenExact(vt2b, vsym, rhsVl));
          return xalTypedLetBindsIn(tail(binds), vt, tsigs, tenv, seqP, boundSet, cons(xalLeanVar(vsym), pnames), cons(tail(r), vstrs), vt2);
        }
      }
    } else {
      return cons(null, null);
    }
  }
}

/** Wrapper around `xal-typed-let-binds-in` computing the parallel bound-name set when not sequential. */
export function xalTypedLetBinds(binds: unknown, vt: unknown, tsigs: unknown, tenv: unknown, seqP: unknown, pnames: unknown, vstrs: unknown, vtCur: unknown): unknown {
  const boundSet = (al_truthy(seqP) ? null : xalCollectLetBoundSet(binds, new Map()));
  return xalTypedLetBindsIn(binds, vt, tsigs, tenv, seqP, boundSet, pnames, vstrs, vtCur);
}

/** Emits sequential typed `let*` bindings as nested Lean `let` expressions. */
export function xalTypedLetStarEmit(pnames: unknown, vstrs: unknown, bstr: unknown): unknown {
  if ((pnames === null)) {
    return bstr;
  } else {
    return ("(let " + head(pnames) + " := " + head(vstrs) + "; " + xalTypedLetStarEmit(tail(pnames), tail(vstrs), bstr) + ")");
  }
}

/** Emits sequential typed `progn` expressions, discarding intermediate values with `let _ := ...;`. */
export function xalTypedProgn(exprs: unknown, vt: unknown, tsigs: unknown, tenv: unknown, expectedK: unknown): unknown {
  if ((exprs === null)) {
    return null;
  } else if ((tail(exprs) === null)) {
    return xalTypedExpr(head(exprs), vt, tsigs, tenv, null, expectedK);
  } else {
    const r1 = xalTypedExpr(head(exprs), vt, tsigs, tenv, null, null);
    const r2 = xalTypedProgn(tail(exprs), vt, tsigs, tenv, expectedK);
    if (((r1 === null) || (r2 === null))) {
      return null;
    } else {
      return cons(head(r2), ("(let _ := " + tail(r1) + "; " + tail(r2) + ")"));
    }
  }
}

/** Recognizes an unshadowed `t` branch in typed `cond` as the unconditional fallback. */
export function xalTypedCondDefaultP(test: unknown, vt: unknown, tenv: unknown): unknown {
  return (al_eq(test, true) && al_bool((!vt.has(test))));
}

/** Translates typed `cond` into Lean dependent `if _h : ...` chains while propagating branch refinements. */
export function xalTypedCond(clauses: unknown, vt: unknown, tsigs: unknown, tenv: unknown, expectedK: unknown): unknown {
  if ((clauses === null)) {
    if (((!(expectedK === null)) && al_truthy(xalListKindP(expectedK)))) {
      return cons(expectedK, ("([] : " + xalKindLeanType(expectedK) + ")"));
    } else if (al_eq(expectedK, sym("bool"))) {
      return cons(sym("bool"), "false");
    } else {
      return null;
    }
  } else {
    const cl = head(clauses);
    if ((!(pairp(cl) && al_truthy(xalProperListP(cl))))) {
      return null;
    } else {
      const test = head(cl);
      const body = tail(cl);
      const isDefault = xalTypedCondDefaultP(test, vt, tenv);
      const vtThen = (al_truthy(isDefault) ? vt : xalVtAddNzFromPred(test, vt));
      const rb0 = (((body === null) && al_truthy(isDefault)) ? (((expectedK === null) || al_eq(expectedK, sym("bool"))) ? cons(sym("bool"), "true") : null) : ((body === null) ? xalTypedExpr(test, vt, tsigs, tenv, null, expectedK) : xalTypedProgn(body, vtThen, tsigs, tenv, expectedK)));
      if (al_truthy(isDefault)) {
        return rb0;
      } else {
        const rc = xalTypedExpr(test, vt, tsigs, tenv, true, sym("bool"));
        const vtElse = xalVtAddNzFromPred([sym("not"), test], vt);
        const expRest = ((!(expectedK === null)) ? expectedK : ((rb0 === null) ? null : head(rb0)));
        const rr = xalTypedCond(tail(clauses), vtElse, tsigs, tenv, expRest);
        const rb = (
          ((rb0 === null) && (!(rr === null)) && (expectedK === null))
            ? (
              (body === null)
                ? xalTypedExpr(test, vt, tsigs, tenv, null, head(rr))
                : xalTypedProgn(body, vtThen, tsigs, tenv, head(rr))
            )
            : rb0
        );
        if (((!(rc === null)) &&
          al_truthy(xalBoolishP(rc)) &&
          (!(rb === null)) &&
          (!(rr === null)) &&
          (!(xalKindJoin(head(rb), head(rr)) === null)))) {
          return cons(
            xalKindJoin(head(rb), head(rr)),
            ("(if _h : " + tail(rc) + " then " + tail(rb) + " else " + tail(rr) + ")")
          );
        } else {
          return null;
        }
      }
    }
  }
}

/** Translates one typed `case` datum literal against validated scalar scrutinee kind `sk` (`'int`, `'str`, or `'bool`). */
export function xalTypedCaseOneKey(k: unknown, svar: unknown, sk: unknown): unknown {
  if ((al_truthy(xalT12SymishP(sk)) && al_truthy(xalT12SymOkP(k)))) {
    return ("(" + svar + " = (AVal.sym " + xalLeanStr(al_str(k)) + "))");
  } else if ((al_eq(sk, sym("int")) && numberp(k) && al_truthy(xalSafeConstForCmp(k, null)))) {
    return ("(" + svar + " = " + ((k < 0n) ? ("(" + al_str(k) + " : Int)") : ("(" + al_str(k) + " : Int)")) + ")");
  } else if ((al_eq(sk, sym("str")) && stringp(k))) {
    return ("(" + svar + " = " + xalLeanBytes(k) + ")");
  } else if ((al_eq(sk, sym("bool")) && ((k === null) || al_eq(k, true)))) {
    return ("(" + svar + " = " + ((k === null) ? "false" : "true") + ")");
  } else {
    return null;
  }
}

/** Builds a Lean `∨`-disjunction matching `svar` against every datum in `ks` (or nil on type mismatch). */
export function xalTypedCaseKeysCond(ks: unknown, svar: unknown, sk: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    const xs = reverse(acc);
    if ((xs === null)) {
      return null;
    } else {
      return xalFoldInfix("∨", tail(xs), head(xs));
    }
  } else {
    const c = xalTypedCaseOneKey(head(ks), svar, sk);
    if ((c === null)) {
      return null;
    } else {
      return xalTypedCaseKeysCond(tail(ks), svar, sk, cons(c, acc));
    }
  }
}

/** Translates typed `case` clauses sequentially into Lean dependent `if _h : ...` chains with int refinements. */
export function xalTypedCaseClauses(clauses: unknown, svar: unknown, sref: unknown, sk: unknown, vt: unknown, tsigs: unknown, tenv: unknown, expectedK: unknown): unknown {
  if ((clauses === null)) {
    if (((!(expectedK === null)) && al_truthy(xalListKindP(expectedK)))) {
      return cons(expectedK, ("([] : " + xalKindLeanType(expectedK) + ")"));
    } else if (al_eq(expectedK, sym("bool"))) {
      return cons(sym("bool"), "false");
    } else {
      return null;
    }
  } else {
    const cl = head(clauses);
    const keys = head(cl);
    const body = tail(cl);
    if ((al_eq(keys, sym("else")) || al_eq(keys, true))) {
      return xalTypedProgn(body, vt, tsigs, tenv, expectedK);
    } else if ((keys === null)) {
      return xalTypedCaseClauses(tail(clauses), svar, sref, sk, vt, tsigs, tenv, expectedK);
    } else {
      const klist = ((pairp(keys) && al_truthy(xalProperListP(keys))) ? keys : [keys]);
      const cstr = xalTypedCaseKeysCond(klist, svar, sk, null);
      if ((cstr === null)) {
        return null;
      } else {
        const singleInt = (
          al_eq(sk, sym("int")) &&
          (symbolp(sref) && (al_bool((tail(klist) === null)) && numberp(head(klist))))
        );
        const vtThen = (al_truthy(singleInt) ? xalVtAddNzFromPred([sym("="), sref, head(klist)], vt) : vt);
        const vtElse = (
          al_truthy(singleInt)
            ? xalVtAddNzFromPred([sym("not"), [sym("="), sref, head(klist)]], vt)
            : vt
        );
        const rb0 = xalTypedProgn(body, vtThen, tsigs, tenv, expectedK);
        const expRest = ((!(expectedK === null)) ? expectedK : ((rb0 === null) ? null : head(rb0)));
        const rr = xalTypedCaseClauses(tail(clauses), svar, sref, sk, vtElse, tsigs, tenv, expRest);
        const rb = (
          ((rb0 === null) && (!(rr === null)) && (expectedK === null))
            ? xalTypedProgn(body, vtThen, tsigs, tenv, head(rr))
            : rb0
        );
        if (((!(rb === null)) && (!(rr === null)) && (!(xalKindJoin(head(rb), head(rr)) === null)))) {
          return cons(
            xalKindJoin(head(rb), head(rr)),
            ("(if _h : " + cstr + " then " + tail(rb) + " else " + tail(rr) + ")")
          );
        } else {
          return null;
        }
      }
    }
  }
}

/** Translates a typed `case` expression over a validated scalar scrutinee (`int`, `str`, or `bool`) into Lean. */
export function xalTypedCase(scrut: unknown, clauses: unknown, vt: unknown, tsigs: unknown, tenv: unknown, expectedK: unknown): unknown {
  if (((clauses === null) || (!(al_truthy(xalValidCaseClausesP(clauses, null)))))) {
    return null;
  } else {
    const rs = xalTypedExpr(scrut, vt, tsigs, tenv, null, null);
    if ((rs === null)) {
      return null;
    } else {
      const sk = head(rs);
      if ((!(al_eq(sk, sym("int")) ||
        al_eq(sk, sym("str")) ||
        al_eq(sk, sym("bool")) ||
        al_truthy(xalT12SymishP(sk))))) {
        return null;
      } else {
        const useLet = al_bool((!(symbolp(scrut) && vt.has(scrut))));
        const svar = (al_truthy(useLet) ? "__xal_tc" : tail(rs));
        const sref = (al_truthy(useLet) ? null : scrut);
        const cls2 = (symbolp(scrut) ? xalT12CaseExhaustiveElse(clauses, sk) : clauses);
        const res = xalTypedCaseClauses(cls2, svar, sref, sk, vt, tsigs, tenv, expectedK);
        if ((res === null)) {
          return null;
        } else if (al_truthy(useLet)) {
          return cons(head(res), ("(let __xal_tc := " + tail(rs) + "; " + tail(res) + ")"));
        } else {
          return res;
        }
      }
    }
  }
}

/** Checks whether every sub-pattern in a struct/constructor argument list is irrefutable. */
export function xalPatListIrrefutableP(pats: unknown, tenv: unknown): unknown {
  if ((pats === null)) {
    return true;
  } else if (al_truthy(xalPatIrrefutableP(head(pats), tenv))) {
    return xalPatListIrrefutableP(tail(pats), tenv);
  } else {
    return null;
  }
}

/**
 * Is a top-level match pattern a catch-all (`_`, `else`, `t`, or a variable binder rather than a nullary
 * constructor)? Used to fail closed on unvalidated ADT/struct scrutinees.
 */
export function xalPatCatchAllLikeP(pat: unknown, tenv: unknown): unknown {
  if ((al_eq(pat, sym("_")) || al_eq(pat, sym("else")) || al_eq(pat, true))) {
    return true;
  } else if ((symbolp(pat) && (!(pat === null)))) {
    const vmap = xalTenvVmap(tenv);
    return al_bool((!((!(vmap === null)) && vmap.has(pat) && (al_at((vmap.get(pat) ?? null), 2n) === null))));
  } else {
    return null;
  }
}

/** Determines whether a pattern always matches (wildcard, variable binder, or irrefutable single-ctor struct). */
export function xalPatIrrefutableP(pat: unknown, tenv: unknown): unknown {
  if (((pat === null) || al_eq(pat, true))) {
    return null;
  } else if (al_eq(pat, sym("_"))) {
    return true;
  } else if (symbolp(pat)) {
    const vmap = xalTenvVmap(tenv);
    if (((!(vmap === null)) && vmap.has(pat) && (al_at((vmap.get(pat) ?? null), 2n) === null))) {
      return null;
    } else {
      return true;
    }
  } else if ((pairp(pat) && al_truthy(xalProperListP(pat)) && symbolp(head(pat)))) {
    const smap = xalTenvSmap(tenv);
    if (((!(smap === null)) &&
      smap.has(head(pat)) &&
      al_truthy(al_at((smap.get(head(pat)) ?? null), 3n)))) {
      return xalPatListIrrefutableP(tail(pat), tenv);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Returns the ADT variant name exhaustively covered by a pattern whose sub-patterns are all irrefutable. */
export function xalPatTopCtorCovered(pat: unknown, tenv: unknown): unknown {
  const vmap = xalTenvVmap(tenv);
  if ((symbolp(pat) &&
    (!(vmap === null)) &&
    vmap.has(pat) &&
    (al_at((vmap.get(pat) ?? null), 2n) === null))) {
    return al_at((vmap.get(pat) ?? null), 1n);
  } else if ((pairp(pat) &&
    al_truthy(xalProperListP(pat)) &&
    symbolp(head(pat)) &&
    (!(vmap === null)) &&
    vmap.has(head(pat)) &&
    al_truthy(xalPatListIrrefutableP(tail(pat), tenv)))) {
    return al_at((vmap.get(head(pat)) ?? null), 1n);
  } else {
    return null;
  }
}

/** Checks whether a set of covered variant names includes every constructor of an ADT. */
export function xalAllVariantsCoveredP(vs: unknown, seenCtors: unknown): unknown {
  if ((vs === null)) {
    return true;
  } else if (seenCtors.has(al_at(head(vs), 0n))) {
    return xalAllVariantsCoveredP(tail(vs), seenCtors);
  } else {
    return null;
  }
}

/** Tests whether remaining match clauses contain an unguarded catch-all arm for exhaustiveness checking. */
export function xalClausesHaveFallbackP(clauses: unknown, tenv: unknown): unknown {
  if ((clauses === null)) {
    return null;
  } else {
    const item = head(clauses);
    const cl = (vecp(item) ? al_at(item, 0n) : item);
    const fromOr = (vecp(item) ? al_at(item, 1n) : null);
    const sr = xalSplitMatchClause(cl);
    if (((!(al_at(sr, 0n) === null)) && (al_at(sr, 2n) === null))) {
      const p = al_at(sr, 1n);
      if (((!(al_truthy(fromOr) && al_truthy(xalPatOrLitTP(p)))) &&
        (al_truthy(xalPatIrrefutableP(p, tenv)) || (al_eq(p, true) && pairp(clauses))))) {
        return true;
      } else {
        return xalClausesHaveFallbackP(tail(clauses), tenv);
      }
    } else {
      return xalClausesHaveFallbackP(tail(clauses), tenv);
    }
  }
}

/** Collects all ADT constructor names exhaustively matched by unguarded arms in a clause list. */
export function xalClausesCollectTopCtors(clauses: unknown, tenv: unknown, m: unknown): unknown {
  if ((clauses === null)) {
    return m;
  } else {
    const item = head(clauses);
    const cl = (vecp(item) ? al_at(item, 0n) : item);
    const sr = xalSplitMatchClause(cl);
    if (((!(al_at(sr, 0n) === null)) && (al_at(sr, 2n) === null))) {
      const vn = xalPatTopCtorCovered(al_at(sr, 1n), tenv);
      return xalClausesCollectTopCtors(tail(clauses), tenv, ((vn === null) ? m : mapPut(m, vn, true)));
    } else {
      return xalClausesCollectTopCtors(tail(clauses), tenv, m);
    }
  }
}

/** Filters previously seen guarded-arm constructors to those not covered by any later unguarded arm. */
export function xalFilterMissingUnguarded(seen: unknown, remCtors: unknown, acc: unknown): unknown {
  if ((seen === null)) {
    return reverse(acc);
  } else {
    const item = head(seen);
    const vn = head(item);
    const cl = tail(item);
    return xalFilterMissingUnguarded(tail(seen), remCtors, (remCtors.has(vn) ? acc : cons(cl, acc)));
  }
}

/** Lowers constructor fields, opening proof-carrying payloads and leaving ordinary fields unvalidated. */
export function xalTypedMatchSubpats(pats: unknown, ftypes: unknown, tpEnv: unknown, vt: unknown, tenv: unknown, acc: unknown): unknown {
  if (((pats === null) && (ftypes === null))) {
    return cons(true, [reverse(acc), vt]);
  } else if (((pats === null) || (ftypes === null))) {
    return cons(null, null);
  } else {
    const smap = xalTenvSmap(tenv);
    const dmap = xalTenvDmap(tenv);
    const fk = xalFieldTypeKindIn(head(ftypes), tpEnv, smap, dmap);
    return xalLetOkOr(
      xalFailCons,
      (pinfo(xalT14Subpat(head(pats), fk, vt, tenv)))(),
      (() => {
        const pstr = al_at(pinfo, 0n);
        const vt1 = al_at(pinfo, 1n);
        const seg = (al_truthy(xalStrContainsP(pstr, " ")) ? ("(" + pstr + ")") : pstr);
        return xalTypedMatchSubpats(tail(pats), tail(ftypes), tpEnv, vt1, tenv, cons(seg, acc));
      })()
    );
  }
}

/**
 * Compiles a typed Alien `match` pattern into native Lean pattern syntax and extends `vt` with bound vars. An
 * unvalidated (utd) scrutinee is matched on its stripped kind while variable binders keep the utd kind.
 */
export function xalTypedMatchPat(pat: unknown, expectedK: unknown, vt: unknown, tenv: unknown, topP: unknown, isLast: unknown): unknown {
  return xalTypedMatchPatCore(pat, xalStripUtd(expectedK), expectedK, vt, tenv, topP, isLast);
}

/** Is `pat` a literal match pattern (number, string, t/nil or a quoted datum)? */
export function xalLiteralPatP(pat: unknown): unknown {
  return (
    (pat === null)
      ? true
      : (
        al_eq(pat, true)
          ? true
          : (
            numberp(pat)
              ? true
              : (stringp(pat) ? true : (pairp(pat) ? xalnTagP(pat, sym("quote")) : null))
          )
      )
  );
}

/**
 * Pattern compiler behind xal-typed-match-pat: `expected-k` drives the structural checks, `bind-k` is the kind a
 * variable pattern binds (the possibly-unvalidated scrutinee kind).
 */
export function xalTypedMatchPatCore(pat: unknown, expectedK: unknown, bindK: unknown, vt: unknown, tenv: unknown, topP: unknown, isLast: unknown): unknown {
  if ((al_truthy(topP) &&
    (al_eq(pat, sym("_")) ||
      (al_eq(pat, true) && pairp(expectedK) && al_truthy(xalnTagP(expectedK, sym("data"))))))) {
    return cons(true, ["_", vt]);
  } else if ((al_truthy(xalUtdP(bindK)) && al_truthy(xalLiteralPatP(pat)))) {
    return cons(null, null);
  } else if ((pat === null)) {
    if (al_equal(expectedK, sym("bool"))) {
      return cons(true, ["false", vt]);
    } else {
      return cons(null, null);
    }
  } else if (al_eq(pat, true)) {
    if (al_equal(expectedK, sym("bool"))) {
      return cons(true, ["true", vt]);
    } else {
      return cons(null, null);
    }
  } else if (numberp(pat)) {
    if (al_equal(expectedK, sym("int"))) {
      return cons(true, [xalLeanInt(pat), vt]);
    } else {
      return cons(null, null);
    }
  } else if (stringp(pat)) {
    if (al_equal(expectedK, sym("str"))) {
      return cons(true, [xalLeanBytesPat(pat), vt]);
    } else {
      return cons(null, null);
    }
  } else if (symbolp(pat)) {
    const vmap = xalTenvVmap(tenv);
    if (al_eq(pat, sym("_"))) {
      return cons(true, ["_", vt]);
    } else if (((!(vmap === null)) &&
      vmap.has(pat) &&
      (al_at((vmap.get(pat) ?? null), 2n) === null) &&
      pairp(expectedK) &&
      al_truthy(xalnTagP(expectedK, sym("data"))) &&
      al_eq(head(tail(expectedK)), al_at((vmap.get(pat) ?? null), 0n)))) {
      const vi = (vmap.get(pat) ?? null);
      return cons(true, [("." + xalLeanVariantIdent(al_at(vi, 1n))), vt]);
    } else {
      return cons(true, [xalLeanVar(pat), xalVtPutVar(vt, pat, bindK)]);
    }
  } else if ((pairp(pat) && al_truthy(xalProperListP(pat)) && symbolp(head(pat)))) {
    const hd = head(pat);
    const args = tail(pat);
    const vmap = xalTenvVmap(tenv);
    const smap = xalTenvSmap(tenv);
    if ((al_eq(hd, sym("quote")) && (xalProperListLen(args) === 1n))) {
      const q = head(args);
      if (((q === null) && al_equal(expectedK, sym("bool")))) {
        return cons(true, ["false", vt]);
      } else if ((al_eq(q, true) && al_equal(expectedK, sym("bool")))) {
        return cons(true, ["true", vt]);
      } else if ((numberp(q) && al_equal(expectedK, sym("int")))) {
        return cons(true, [xalLeanInt(q), vt]);
      } else if ((stringp(q) && al_equal(expectedK, sym("str")))) {
        return cons(true, [xalLeanBytesPat(q), vt]);
      } else {
        return cons(null, null);
      }
    } else if (((!(vmap === null)) && vmap.has(hd))) {
      const vi = (vmap.get(hd) ?? null);
      const tname = al_at(vi, 0n);
      const vname = al_at(vi, 1n);
      const fields = al_at(vi, 2n);
      const ftypes = al_at(vi, 3n);
      const tps = al_at(vi, 4n);
      if ((!(pairp(expectedK) &&
        al_truthy(xalnTagP(expectedK, sym("data"))) &&
        al_eq(head(tail(expectedK)), tname) &&
        (xalProperListLen(args) === xalProperListLen(fields))))) {
        return cons(null, null);
      } else {
        const tpEnv = xalMakeTpEnv(tps, xalKindTargs(expectedK), new Map());
        return xalLetOkOr(
          xalFailCons,
          (sinfo(xalTypedMatchSubpats(args, ftypes, tpEnv, vt, tenv, null)))(),
          (() => {
            const pstrs = al_at(sinfo, 0n);
            const vt1 = al_at(sinfo, 1n);
            const vn = xalLeanVariantIdent(vname);
            const pstr = ((pstrs === null) ? ("." + vn) : ("." + vn + " " + xalJoin(pstrs, " ")));
            return cons(true, [pstr, vt1]);
          })()
        );
      }
    } else if ((al_truthy(xalUtdP(bindK)) && (!(smap === null)) && smap.has(hd))) {
      return cons(null, null);
    } else if (((!(smap === null)) && smap.has(hd) && al_truthy(al_at((smap.get(hd) ?? null), 3n)))) {
      const srec = (smap.get(hd) ?? null);
      const fields = al_at(srec, 1n);
      const ftypes = al_at(srec, 2n);
      const tps = al_at(srec, 4n);
      if ((!(pairp(expectedK) &&
        al_truthy(xalnTagP(expectedK, sym("struct"))) &&
        al_eq(head(tail(expectedK)), hd) &&
        (xalProperListLen(args) === xalProperListLen(fields))))) {
        return cons(null, null);
      } else {
        const tpEnv = xalMakeTpEnv(tps, xalKindTargs(expectedK), new Map());
        return xalLetOkOr(
          xalFailCons,
          (sinfo(xalTypedMatchSubpats(args, ftypes, tpEnv, vt, tenv, null)))(),
          (() => {
            const pstrs = al_at(sinfo, 0n);
            const vt1 = al_at(sinfo, 1n);
            return cons(true, [("⟨" + xalJoin(pstrs, ", ") + "⟩"), vt1]);
          })()
        );
      }
    } else {
      return cons(null, null);
    }
  } else {
    return cons(null, null);
  }
}

/** Classifies a literal boolean pattern (`t`, `nil`, `'t`, `'nil`) for match exhaustiveness tracking. */
export function xalPatBoolLit(pat: unknown): unknown {
  if ((pat === null)) {
    return sym("bool_false");
  } else if (al_eq(pat, true)) {
    return sym("bool_true");
  } else if ((pairp(pat) &&
    al_truthy(xalProperListP(pat)) &&
    al_truthy(xalnTagP(pat, sym("quote"))) &&
    (xalProperListLen(pat) === 2n))) {
    const q = head(tail(pat));
    if ((q === null)) {
      return sym("bool_false");
    } else if (al_eq(q, true)) {
      return sym("bool_true");
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Verifies that a typed `match` exhaustively covers its scrutinee (via wildcard, both bools, or all ADT variants). */
export function xalMatchCovCompleteP(sk: unknown, seenCtors: unknown, covWild: unknown, tenv: unknown): unknown {
  if (al_truthy(covWild)) {
    return true;
  } else if (al_eq(sk, sym("bool"))) {
    return (al_bool(seenCtors.has(sym("bool_true"))) && al_bool(seenCtors.has(sym("bool_false"))));
  } else if ((pairp(sk) && al_truthy(xalnTagP(sk, sym("data"))))) {
    const drec = (xalTenvDmap(tenv).get(head(tail(sk))) ?? null);
    return ((!(drec === null)) ? xalAllVariantsCoveredP(al_at(drec, 1n), seenCtors) : null);
  } else {
    return null;
  }
}

/** True iff pattern `p` is catch-all-like (including inside `(or ...)` alternatives) for V-05 nested-payload checks. */
export function xalPatWildOrP(p: unknown, tenv: unknown): unknown {
  if (al_truthy(xalPatCatchAllLikeP(p, tenv))) {
    return true;
  } else if ((pairp(p) && al_truthy(xalProperListP(p)) && al_truthy(xalnTagP(p, sym("or"))))) {
    return xalPatsAnyWildOrP(tail(p), tenv);
  } else {
    return null;
  }
}

/** True iff any pattern in `ps` satisfies `xal-pat-wild-or-p`. */
export function xalPatsAnyWildOrP(ps: unknown, tenv: unknown): unknown {
  if ((!pairp(ps))) {
    return null;
  } else if (al_truthy(xalPatWildOrP(head(ps), tenv))) {
    return true;
  } else {
    return xalPatsAnyWildOrP(tail(ps), tenv);
  }
}

/** True iff pattern `p` is a refutable ADT/struct constructor pattern (directly or inside `(or ...)`). */
export function xalPatCtorRefutP(p: unknown, tenv: unknown): unknown {
  const vmap = xalTenvVmap(tenv);
  const smap = xalTenvSmap(tenv);
  if ((symbolp(p) &&
    (!(p === null)) &&
    (!(vmap === null)) &&
    vmap.has(p) &&
    (al_at((vmap.get(p) ?? null), 2n) === null))) {
    return true;
  } else if ((pairp(p) && al_truthy(xalProperListP(p)) && al_truthy(xalnTagP(p, sym("or"))))) {
    return xalPatsAnyCtorRefutP(tail(p), tenv);
  } else if ((pairp(p) &&
    al_truthy(xalProperListP(p)) &&
    symbolp(head(p)) &&
    (((!(vmap === null)) && vmap.has(head(p))) || ((!(smap === null)) && smap.has(head(p)))))) {
    return true;
  } else {
    return null;
  }
}

/** True iff any pattern in `ps` is a refutable ADT/struct constructor pattern. */
export function xalPatsAnyCtorRefutP(ps: unknown, tenv: unknown): unknown {
  if ((!pairp(ps))) {
    return null;
  } else if (al_truthy(xalPatCtorRefutP(head(ps), tenv))) {
    return true;
  } else {
    return xalPatsAnyCtorRefutP(tail(ps), tenv);
  }
}

/** Pre-scan nested constructor sub-patterns inside `pat`, threading `marks` left-to-right across `(or ...)` alternatives. */
export function xalPrescanNestedPat(pat: unknown, tenv: unknown, marks: unknown): unknown {
  const vmap = xalTenvVmap(tenv);
  const smap = xalTenvSmap(tenv);
  if ((pairp(pat) &&
    al_truthy(xalProperListP(pat)) &&
    symbolp(head(pat)) &&
    (((!(vmap === null)) && vmap.has(head(pat))) || ((!(smap === null)) && smap.has(head(pat)))))) {
    return xalPrescanCtorArgs(al_str(head(pat)), tail(pat), 0n, tenv, marks);
  } else {
    return cons(true, marks);
  }
}

/** Pre-scan one constructor argument at key `k = "ctor:idx"`, walking nested `(or ...)` alternatives sequentially. */
export function xalPrescanCtorArg(k: unknown, a: unknown, tenv: unknown, marks: unknown): unknown {
  if ((pairp(a) && al_truthy(xalProperListP(a)) && al_truthy(xalnTagP(a, sym("or"))))) {
    return xalPrescanArgOr(k, tail(a), tenv, marks);
  } else if ((marks.has(k) && al_truthy(xalPatWildOrP(a, tenv)))) {
    return cons(null, true);
  } else {
    const r = xalPrescanNestedPat(a, tenv, marks);
    if ((head(r) === null)) {
      return r;
    } else {
      return cons(true, (al_truthy(xalPatCtorRefutP(a, tenv)) ? mapPut(tail(r), k, true) : tail(r)));
    }
  }
}

/** Walk alternatives of a nested `(or ...)` inside a constructor argument, updating `marks` after each alternative. */
export function xalPrescanArgOr(k: unknown, alts: unknown, tenv: unknown, marks: unknown): unknown {
  if ((!pairp(alts))) {
    return cons(true, marks);
  } else {
    const r = xalPrescanCtorArg(k, head(alts), tenv, marks);
    if ((head(r) === null)) {
      return r;
    } else {
      return xalPrescanArgOr(k, tail(alts), tenv, tail(r));
    }
  }
}

/** Walk constructor sub-patterns `args` left-to-right, rejecting marked catch-alls and updating `marks`. */
export function xalPrescanCtorArgs(cname: unknown, args: unknown, idx: unknown, tenv: unknown, marks: unknown): unknown {
  if ((!pairp(args))) {
    return cons(true, marks);
  } else {
    const k = (cname + (":" + al_str(idx)));
    const r = xalPrescanCtorArg(k, head(args), tenv, marks);
    if ((head(r) === null)) {
      return r;
    } else {
      return xalPrescanCtorArgs(cname, tail(args), al_wrap((idx + 1n)), tenv, tail(r));
    }
  }
}

/** Pre-scan one top-level clause pattern, threading `marks` sequentially across top-level `(or ...)` alternatives. */
export function xalPrescanTopPat(pat: unknown, tenv: unknown, marks: unknown): unknown {
  if ((pairp(pat) && al_truthy(xalProperListP(pat)) && al_truthy(xalnTagP(pat, sym("or"))))) {
    return xalPrescanTopOr(tail(pat), tenv, marks);
  } else if (((al_len(marks) > 0n) && al_truthy(xalPatWildOrP(pat, tenv)))) {
    return cons(null, true);
  } else {
    return xalPrescanNestedPat(pat, tenv, marks);
  }
}

/** Walk top-level `(or ...)` alternatives sequentially so later catch-alls after refutable patterns fail closed. */
export function xalPrescanTopOr(alts: unknown, tenv: unknown, marks: unknown): unknown {
  if ((!pairp(alts))) {
    return cons(true, marks);
  } else {
    const r = xalPrescanTopPat(head(alts), tenv, marks);
    if ((head(r) === null)) {
      return r;
    } else {
      return xalPrescanTopOr(tail(alts), tenv, tail(r));
    }
  }
}

/**
 * Return t iff a match clause list has a catch-all arm (outer, nested, or later inside an `(or ...)`) after a refutable
 * nested ADT/struct pattern over an unvalidated payload, which forged payloads can reach at runtime contrary to Lean.
 */
export function xalMatchHasUnsafeNestedCatchallP(clauses: unknown, tenv: unknown, marks: unknown): unknown {
  if ((clauses === null)) {
    return null;
  } else {
    const item = head(clauses);
    const cl = (vecp(item) ? al_at(item, 0n) : item);
    const sr = xalSplitMatchClause(cl);
    if (((al_at(sr, 0n) === null) || (al_at(sr, 4n) === null))) {
      return null;
    } else {
      const r = xalPrescanTopPat(al_at(sr, 1n), tenv, marks);
      if ((head(r) === null)) {
        return true;
      } else {
        return xalMatchHasUnsafeNestedCatchallP(tail(clauses), tenv, tail(r));
      }
    }
  }
}

/** Resolve each constructor field type list under `tp-env` for eta-retyping compatibility checks. */
export function xalEtaFieldKinds(ftypes: unknown, tpEnv: unknown, tenv: unknown, acc: unknown): unknown {
  if ((ftypes === null)) {
    return cons(true, reverse(acc));
  } else {
    const fk = xalFieldTypeKindIn(head(ftypes), tpEnv, xalTenvSmap(tenv), xalTenvDmap(tenv));
    if ((fk === null)) {
      return cons(null, null);
    } else {
      return xalEtaFieldKinds(tail(ftypes), tpEnv, tenv, cons(fk, acc));
    }
  }
}

/**
 * Check that every constructor sub-pattern is `_` or a variable symbol (no nested constructors/literals), returning
 * Lean binder identifiers (generating `__xal_rc<idx>` for `_`).
 */
export function xalEtaFlatBinders(args: unknown, idx: unknown, vmap: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return cons(true, reverse(acc));
  } else {
    const a = head(args);
    if (al_eq(a, sym("_"))) {
      return xalEtaFlatBinders(tail(args), al_wrap((idx + 1n)), vmap, cons(("__xal_rc" + al_str(idx)), acc));
    } else if ((symbolp(a) &&
      (!(a === null)) &&
      (!(al_eq(a, true))) &&
      (!((!(vmap === null)) && vmap.has(a) && (al_at((vmap.get(a) ?? null), 2n) === null))))) {
      return xalEtaFlatBinders(tail(args), al_wrap((idx + 1n)), vmap, cons(xalLeanVar(a), acc));
    } else {
      return cons(null, null);
    }
  }
}

/**
 * When a type-changing ADT match arm `((C p1..pk) scrut)` returns the scrutinee directly (e.g. hygienic `let-result`
 * / `let-some`) and `C`'s field types are identical under both `bk` and `ret-k`, emit the eta-equivalent Lean
 * constructor arm `(cons pstr bstr)` (`| .C b0.. => (D.C b0.. : D T1..Tn)`) so Lean 4 typechecks the retyping.
 */
export function xalTypedMatchCtorEta(pat: unknown, body: unknown, origScrut: unknown, bk: unknown, retK: unknown, tenv: unknown): unknown {
  if ((!(pairp(bk) &&
    al_truthy(xalnTagP(bk, sym("data"))) &&
    pairp(retK) &&
    al_truthy(xalnTagP(retK, sym("data"))) &&
    al_eq(head(tail(bk)), head(tail(retK))) &&
    (!(al_equal(bk, retK))) &&
    pairp(body) &&
    (tail(body) === null) &&
    symbolp(head(body)) &&
    symbolp(origScrut) &&
    al_eq(head(body), origScrut) &&
    (member(origScrut, xalCollectPatVars(pat, xalTenvVmap(tenv), null)) === null)))) {
    return null;
  } else {
    const vmap = xalTenvVmap(tenv);
    const hd = ((pairp(pat) && al_truthy(xalProperListP(pat)) && symbolp(head(pat))) ? head(pat) : ((symbolp(pat) && (!(pat === null))) ? pat : null));
    const args = (pairp(pat) ? tail(pat) : null);
    if (((hd === null) || (vmap === null) || (!vmap.has(hd)))) {
      return null;
    } else {
      const vi = (vmap.get(hd) ?? null);
      const tname = al_at(vi, 0n);
      const vname = al_at(vi, 1n);
      const fields = al_at(vi, 2n);
      const ftypes = al_at(vi, 3n);
      const tps = al_at(vi, 4n);
      if ((!(al_eq(tname, head(tail(bk))) && (xalProperListLen(args) === xalProperListLen(fields))))) {
        return null;
      } else {
        const tpB = xalMakeTpEnv(tps, xalKindTargs(bk), new Map());
        const tpR = xalMakeTpEnv(tps, xalKindTargs(retK), new Map());
        const fkb = xalEtaFieldKinds(ftypes, tpB, tenv, null);
        const fkr = xalEtaFieldKinds(ftypes, tpR, tenv, null);
        const bnds = xalEtaFlatBinders(args, 0n, vmap, null);
        if ((!(al_truthy(head(fkb)) &&
          al_truthy(head(fkr)) &&
          al_equal(tail(fkb), tail(fkr)) &&
          al_truthy(head(bnds))))) {
          return null;
        } else {
          const vn = xalLeanVariantIdent(vname);
          const tn = xalLeanTypeIdent(tname);
          const cname = (tn + "." + vn);
          const bs = tail(bnds);
          const pstr = ((bs === null) ? ("." + vn) : ("." + vn + " " + xalJoin(bs, " ")));
          const app = ((bs === null) ? cname : (cname + " " + xalJoin(bs, " ")));
          const bstr = ("(" + app + " : " + xalKindLeanType(retK) + ")");
          return cons(pstr, bstr);
        }
      }
    }
  }
}

/** Inserts every symbol in a list into a map for O(1) binder-shadowing checks. */
export function xalSymsToMap(syms: unknown, acc: unknown): unknown {
  if ((syms === null)) {
    return acc;
  } else {
    return xalSymsToMap(tail(syms), mapPut(acc, head(syms), true));
  }
}

/** Iteratively tests whether any expression in a worklist mentions a symbol present in `sym-set`. */
export function xalExprMentionsAnySymWork(work: unknown, symSet: unknown): unknown {
  if ((work === null)) {
    return null;
  } else {
    const cur = head(work);
    const rem = tail(work);
    if (symbolp(cur)) {
      if (symSet.has(cur)) {
        return true;
      } else {
        return xalExprMentionsAnySymWork(rem, symSet);
      }
    } else if (pairp(cur)) {
      return xalExprMentionsAnySymWork(cons(head(cur), cons(tail(cur), rem)), symSet);
    } else {
      return xalExprMentionsAnySymWork(rem, symSet);
    }
  }
}

/** Tests whether any clause in a tagged `match` clause list carries a `:when` guard. */
export function xalMatchClausesHaveGuardP(clauses: unknown): unknown {
  if ((clauses === null)) {
    return null;
  } else {
    const item = head(clauses);
    const cl = (vecp(item) ? al_at(item, 0n) : item);
    const sr = xalSplitMatchClause(cl);
    if (((!(al_at(sr, 0n) === null)) && (!(al_at(sr, 2n) === null)))) {
      return true;
    } else {
      return xalMatchClausesHaveGuardP(tail(clauses));
    }
  }
}

/** Tests whether any clause pattern in a tagged `match` clause list binds `sym` (shadowing a symbol scrutinee). */
export function xalMatchClausesBindSymP(clauses: unknown, sym_2: unknown, vmap: unknown): unknown {
  if ((clauses === null)) {
    return null;
  } else {
    const item = head(clauses);
    const cl = (vecp(item) ? al_at(item, 0n) : item);
    const sr = xalSplitMatchClause(cl);
    if (((!(al_at(sr, 0n) === null)) &&
      (!(member(sym_2, xalCollectPatVars(al_at(sr, 1n), vmap, null)) === null)))) {
      return true;
    } else {
      return xalMatchClausesBindSymP(tail(clauses), sym_2, vmap);
    }
  }
}

/** Repeats pattern `x` `n` times for Maranget wildcard specialization rows. */
export function xalRepeatPat(n: unknown, x: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xalRepeatPat(al_wrap((n - 1n)), x, cons(x, acc));
  }
}

/** Extracts the first pattern of every matrix row. */
export function xalMapCarPats(rows: unknown, acc: unknown): unknown {
  if ((rows === null)) {
    return reverse(acc);
  } else {
    return xalMapCarPats(tail(rows), cons(head(head(rows)), acc));
  }
}

/** Finds the first ADT type referenced in a column of patterns. */
export function xalFirstAdtInPats(pats: unknown, vmap: unknown): unknown {
  if ((pats === null)) {
    return null;
  } else {
    const a = xalPatAdtType(head(pats), vmap);
    if ((!(a === null))) {
      return a;
    } else {
      return xalFirstAdtInPats(tail(pats), vmap);
    }
  }
}

/** Checks whether any row in a pattern matrix has exclusively irrefutable field patterns. */
export function xalAnyAllIrrefRowP(rows: unknown, tenv: unknown): unknown {
  if ((rows === null)) {
    return null;
  } else if (al_truthy(xalPatListIrrefutableP(head(rows), tenv))) {
    return true;
  } else {
    return xalAnyAllIrrefRowP(tail(rows), tenv);
  }
}

/** Specializes a pattern matrix on column-0 ADT constructor `vn` of arity `nf`. */
export function xalSpecRowsCtor(vn: unknown, nf: unknown, rows: unknown, tenv: unknown, acc: unknown): unknown {
  if ((rows === null)) {
    return reverse(acc);
  } else {
    const row = head(rows);
    const p0 = head(row);
    const rest = tail(row);
    if (((nf === 0n) && al_eq(p0, vn))) {
      return xalSpecRowsCtor(vn, nf, tail(rows), tenv, cons(rest, acc));
    } else if ((pairp(p0) && al_eq(head(p0), vn) && (xalProperListLen(tail(p0)) === nf))) {
      return xalSpecRowsCtor(vn, nf, tail(rows), tenv, cons(xalAppendFast(tail(p0), rest), acc));
    } else if (al_truthy(xalPatIrrefutableP(p0, tenv))) {
      return xalSpecRowsCtor(vn, nf, tail(rows), tenv, cons(xalAppendFast(xalRepeatPat(nf, sym("_"), null), rest), acc));
    } else {
      return xalSpecRowsCtor(vn, nf, tail(rows), tenv, acc);
    }
  }
}

/** Filters matrix rows to those with an irrefutable column-0 pattern, dropping column 0. */
export function xalFilterIrrefCol0(rows: unknown, tenv: unknown, acc: unknown): unknown {
  if ((rows === null)) {
    return reverse(acc);
  } else {
    const row = head(rows);
    if (al_truthy(xalPatIrrefutableP(head(row), tenv))) {
      return xalFilterIrrefCol0(tail(rows), tenv, cons(tail(row), acc));
    } else {
      return xalFilterIrrefCol0(tail(rows), tenv, acc);
    }
  }
}

/** Verifies that every variant of an ADT has an exhaustive specialized pattern matrix. */
export function xalAllVariantsRowsCovP(vlist: unknown, rows: unknown, tenv: unknown, depth: unknown): unknown {
  if ((vlist === null)) {
    return true;
  } else {
    const v = head(vlist);
    const vn = al_at(v, 0n);
    const nf = xalProperListLen(al_at(v, 1n));
    const srows = xalSpecRowsCtor(vn, nf, rows, tenv, null);
    if (al_truthy(xalSubpatRowsExhaustiveP(srows, tenv, al_wrap((depth + 1n))))) {
      return xalAllVariantsRowsCovP(tail(vlist), rows, tenv, depth);
    } else {
      return null;
    }
  }
}

/** Recursively checks whether a multi-column pattern matrix is exhaustive over nested ADTs (depth capped at 12). */
export function xalSubpatRowsExhaustiveP(rows: unknown, tenv: unknown, depth: unknown): unknown {
  if (((depth > 12n) || (rows === null))) {
    return null;
  } else if ((head(rows) === null)) {
    return true;
  } else if (al_truthy(xalAnyAllIrrefRowP(rows, tenv))) {
    return true;
  } else {
    const col0 = xalMapCarPats(rows, null);
    const dname = xalFirstAdtInPats(col0, xalTenvVmap(tenv));
    const dmap = xalTenvDmap(tenv);
    if (((!(dname === null)) && (!(dmap === null)) && dmap.has(dname))) {
      return xalAllVariantsRowsCovP(al_at((dmap.get(dname) ?? null), 1n), rows, tenv, depth);
    } else {
      return xalSubpatRowsExhaustiveP(xalFilterIrrefCol0(rows, tenv, null), tenv, al_wrap((depth + 1n)));
    }
  }
}

/** Wraps a list of single-column patterns into 1-column matrix rows for `xal-subpat-rows-exhaustive-p`. */
export function xalPatsToRows(pats: unknown, acc: unknown): unknown {
  if ((pats === null)) {
    return reverse(acc);
  } else {
    return xalPatsToRows(tail(pats), cons([head(pats)], acc));
  }
}

/** Returns t iff a list of unguarded patterns exhausts ADT `dname` via nested constructor specialization. */
export function xalAdtPatsExhaustiveP(dname: unknown, pats: unknown, tenv: unknown): unknown {
  const dmap = xalTenvDmap(tenv);
  return (
    (!(dname === null))
      ? (
        (!(dmap === null))
          ? (
            dmap.has(dname)
              ? xalAllVariantsRowsCovP(al_at((dmap.get(dname) ?? null), 1n), xalPatsToRows(pats, null), tenv, 0n)
              : null
          )
          : null
      )
      : null
  );
}

/**
 * Wraps any preceding unguarded arms `acc` around a guarded tail expression `gexpr`, omitting `| _ =>` when `acc`
 * already covers every value of `bk`.
 */
export function xalTypedMatchWrapAcc(acc: unknown, scrutStr: unknown, bk: unknown, synCtors: unknown, synWild: unknown, tenv: unknown, gexpr: unknown): unknown {
  if ((acc === null)) {
    return gexpr;
  } else if (al_truthy(xalMatchCovCompleteP(bk, synCtors, synWild, tenv))) {
    return ("(match " + scrutStr + " with " + xalJoin(reverse(acc), " ") + ")");
  } else {
    return ("(match " + scrutStr + " with " + xalJoin(reverse(cons(("| _ => " + gexpr), acc)), " ") + ")");
  }
}

/**
 * Lowers the pattern alternatives of a guarded `(or ...)` clause into nested Lean `match` arms whose guard-failure
 * and pattern-exhaustion paths both invoke hoisted `__xal_fall ()`.
 */
export function xalTypedMatchGuardAlts(alts: unknown, fromOr: unknown, guard: unknown, body: unknown, scrutStr: unknown, sk: unknown, bk: unknown, vt: unknown, tsigs: unknown, tenv: unknown, retK: unknown): unknown {
  if ((alts === null)) {
    if ((retK === null)) {
      return cons(null, null);
    } else {
      return cons(retK, "__xal_fall ()");
    }
  } else {
    const pat = head(alts);
    const isOrTElse = (al_truthy(fromOr) ? xalPatOrLitTP(pat) : null);
    if (((al_truthy(isOrTElse) && pairp(bk) && al_truthy(xalnTagP(bk, sym("data")))) ||
      (al_truthy(xalUtdP(sk)) &&
        pairp(bk) &&
        (al_truthy(xalnTagP(bk, sym("data"))) || al_truthy(xalnTagP(bk, sym("struct")))) &&
        al_truthy(xalPatCatchAllLikeP(pat, tenv))))) {
      return cons(null, null);
    } else {
      return xalLetOkOr(
        xalFailCons,
        (pinfo(xalTypedMatchPat(pat, sk, vt, tenv, al_bool((!al_truthy(fromOr))), null)))(),
        (() => {
          const pstr = al_at(pinfo, 0n);
          const vt1 = al_at(pinfo, 1n);
          const irref = (al_truthy(isOrTElse) ? null : xalPatIrrefutableP(pat, tenv));
          const gr = xalTypedExpr(guard, vt1, tsigs, tenv, true, sym("bool"));
          const vtBody = xalVtAddNzFromPred(guard, vt1);
          const br = xalTypedProgn(body, vtBody, tsigs, tenv, retK);
          const jk = ((br === null) ? null : ((retK === null) ? head(br) : xalKindJoin(retK, head(br))));
          if (((!al_truthy(xalBoolishP(gr))) || (jk === null))) {
            return cons(null, null);
          } else {
            const cv = (al_eq(bk, sym("bool")) ? xalPatBoolLit(pat) : ((al_eq(pat, true) && pairp(bk) && al_eq(head(bk), sym("data"))) ? null : xalPatTopCtorCovered(pat, tenv)));
            const isWildSyn = (
              al_truthy(irref)
                ? irref
                : (
                  al_bool((!al_truthy(fromOr))) &&
                  (al_eq(pat, true) && (pairp(bk) && al_eq(head(bk), sym("data"))))
                )
            );
            const singleCov = xalMatchCovCompleteP(bk, ((cv === null) ? new Map() : mapPut(new Map(), cv, true)), isWildSyn, tenv);
            const garm = ("| " + pstr + " => (if _h_wg : " + tail(gr) + " then " + tail(br) + " else __xal_fall ())");
            const restR = xalTypedMatchGuardAlts(tail(alts), fromOr, guard, body, scrutStr, sk, bk, vt, tsigs, tenv, jk);
            if ((head(restR) === null)) {
              return cons(null, null);
            } else if (al_truthy(singleCov)) {
              return cons(head(restR), ("(match " + scrutStr + " with " + garm + ")"));
            } else {
              return cons(head(restR), ("(match " + scrutStr + " with " + garm + " | _ => " + tail(restR) + ")"));
            }
          }
        })()
      );
    }
  }
}

/**
 * Lowers the clauses a failed guarded arm continues with into an exhaustive Lean expression; for an ADT scrutinee
 * without a fallback, earlier unguarded constructor arms they miss are re-added so the nested match stays exhaustive.
 */
export function xalTypedMatchRemExpr(rem0: unknown, bk: unknown, seenUng: unknown, scrutStr: unknown, origScrut: unknown, sk: unknown, vt: unknown, tsigs: unknown, tenv: unknown, rk: unknown): unknown {
  const remCls = (
    (pairp(bk) &&
      al_eq(head(bk), sym("data")) &&
      (!(al_truthy(xalClausesHaveFallbackP(rem0, tenv)))))
      ? (() => {
        const rct = xalClausesCollectTopCtors(rem0, tenv, new Map());
        return xalAppendFast(xalFilterMissingUnguarded(reverse(seenUng), rct, null), rem0);
      })()
      : rem0
  );
  return xalTypedMatchClausesWith(remCls, scrutStr, origScrut, sk, vt, tsigs, tenv, rk, null, new Map(), null, null, new Map(), null, null);
}

/** Track exhaustiveness and avoid emitting redundant constructors while lowering unguarded arms. */
// local
function xalTypedMatchUnguardedArm(clauses: unknown, scrutStr: unknown, origScrut: unknown, sk: unknown, vt: unknown, tsigs: unknown, tenv: unknown, retK: unknown, acc: unknown, seenCtors: unknown, seenUng: unknown, covWild: unknown, synCtors: unknown, synWild: unknown, ungPats: unknown, bk: unknown, pat: unknown, body: unknown, fromOr: unknown, isLast: unknown, item: unknown): unknown {
  const isOrTElse = (al_truthy(fromOr) ? xalPatOrLitTP(pat) : null);
  if (((al_truthy(isOrTElse) && pairp(bk) && al_truthy(xalnTagP(bk, sym("data")))) ||
    (al_truthy(xalUtdP(sk)) &&
      pairp(bk) &&
      (al_truthy(xalnTagP(bk, sym("data"))) || al_truthy(xalnTagP(bk, sym("struct")))) &&
      al_truthy(xalPatCatchAllLikeP(pat, tenv))))) {
    return cons(null, null);
  } else {
    return xalLetOkOr(
      xalFailCons,
      (pinfo(xalTypedMatchPat(pat, sk, vt, tenv, al_bool((!al_truthy(fromOr))), isLast)))(),
      (() => {
        const pstr = al_at(pinfo, 0n);
        const vt1 = al_at(pinfo, 1n);
        const irref = (al_truthy(isOrTElse) ? null : xalPatIrrefutableP(pat, tenv));
        const eta = xalTypedMatchCtorEta(pat, body, origScrut, bk, retK, tenv);
        const pstrUse = ((eta === null) ? pstr : head(eta));
        const br = ((eta === null) ? xalTypedProgn(body, vt1, tsigs, tenv, retK) : cons(retK, tail(eta)));
        const jk = ((br === null) ? null : ((retK === null) ? head(br) : xalKindJoin(retK, head(br))));
        if ((jk === null)) {
          return cons(null, null);
        } else {
          const rk = jk;
          const arm = ("| " + pstrUse + " => " + tail(br));
          const isWildCov = (
            al_truthy(irref)
              ? irref
              : (
                al_bool((!al_truthy(fromOr))) &&
                (al_eq(pat, true) && (pairp(bk) && al_eq(head(bk), sym("data"))))
              )
          );
          const cv = (al_eq(bk, sym("bool")) ? xalPatBoolLit(pat) : ((al_eq(pat, true) && pairp(bk) && al_eq(head(bk), sym("data"))) ? null : xalPatTopCtorCovered(pat, tenv)));
          const sc2 = ((cv === null) ? seenCtors : mapPut(seenCtors, cv, true));
          const syc2 = ((cv === null) ? synCtors : mapPut(synCtors, cv, true));
          const su2 = ((cv === null) ? seenUng : cons(cons(cv, item), seenUng));
          const prevAllSyn = (
            (!(acc === null))
              ? al_or(
                xalMatchCovCompleteP(bk, synCtors, synWild, tenv),
                () => (
                  pairp(bk)
                    ? (
                      al_truthy(xalnTagP(bk, sym("data")))
                        ? xalAdtPatsExhaustiveP(head(tail(bk)), reverse(ungPats), tenv)
                        : null
                    )
                    : null
                )
              )
              : null
          );
          const dupCtor = (al_bool((!(cv === null))) && al_bool(synCtors.has(cv)));
          const acc2 = ((al_truthy(prevAllSyn) || al_truthy(dupCtor)) ? acc : cons(arm, acc));
          return xalTypedMatchClausesWith(tail(clauses), scrutStr, origScrut, sk, vt, tsigs, tenv, rk, acc2, sc2, su2, (al_truthy(covWild) ? covWild : isWildCov), syc2, (al_truthy(synWild) ? synWild : isWildCov), cons(pat, ungPats));
        }
      })()
    );
  }
}

/** Lower a guarded arm, refining fallthrough only when the guard has no bound variables. */
// local
function xalTypedMatchGuardedArm(clauses: unknown, scrutStr: unknown, origScrut: unknown, sk: unknown, vt: unknown, tsigs: unknown, tenv: unknown, retK: unknown, acc: unknown, seenUng: unknown, synCtors: unknown, synWild: unknown, ungPats: unknown, bk: unknown, pat: unknown, guard: unknown, body: unknown, fromOr: unknown): unknown {
  const isOrTElse = (al_truthy(fromOr) ? xalPatOrLitTP(pat) : null);
  const rem0 = tail(clauses);
  if (((rem0 === null) ||
    (al_truthy(isOrTElse) && pairp(bk) && al_truthy(xalnTagP(bk, sym("data")))) ||
    (al_truthy(xalUtdP(sk)) &&
      pairp(bk) &&
      (al_truthy(xalnTagP(bk, sym("data"))) || al_truthy(xalnTagP(bk, sym("struct")))) &&
      al_truthy(xalPatCatchAllLikeP(pat, tenv))))) {
    return cons(null, null);
  } else {
    return xalLetOkOr(
      xalFailCons,
      (pinfo(xalTypedMatchPat(pat, sk, vt, tenv, al_bool((!al_truthy(fromOr))), null)))(),
      (() => {
        const pstr = al_at(pinfo, 0n);
        const vt1 = al_at(pinfo, 1n);
        const irref = (al_truthy(isOrTElse) ? null : xalPatIrrefutableP(pat, tenv));
        const gr = xalTypedExpr(guard, vt1, tsigs, tenv, true, sym("bool"));
        const vtBody = xalVtAddNzFromPred(guard, vt1);
        const br = xalTypedProgn(body, vtBody, tsigs, tenv, retK);
        const jk = ((br === null) ? null : ((retK === null) ? head(br) : xalKindJoin(retK, head(br))));
        if (((!al_truthy(xalBoolishP(gr))) || (jk === null))) {
          return cons(null, null);
        } else {
          const pvars = (al_truthy(irref) ? xalCollectPatVars(pat, xalTenvVmap(tenv), null) : null);
          const safeVtRem = (
            al_truthy(irref)
              ? (
                al_bool((pvars === null)) ||
                al_bool((!(al_truthy(xalExprMentionsAnySymWork([guard], xalSymsToMap(pvars, new Map()))))))
              )
              : null
          );
          const vtRem = (al_truthy(safeVtRem) ? xalVtAddNzFromPred([sym("not"), guard], vt) : vt);
          const rr = xalTypedMatchRemExpr(rem0, bk, seenUng, scrutStr, origScrut, sk, vtRem, tsigs, tenv, jk);
          if ((head(rr) === null)) {
            return cons(null, null);
          } else {
            const kres = xalKindJoin(jk, head(rr));
            if ((kres === null)) {
              return cons(null, null);
            } else {
              const fallTy = xalKindLeanType(xalStripUtd(kres));
              const garm = ("| " + pstr + " => (if _h_wg : " + tail(gr) + " then " + tail(br) + " else __xal_fall ())");
              const cv = (al_eq(bk, sym("bool")) ? xalPatBoolLit(pat) : ((al_eq(pat, true) && pairp(bk) && al_eq(head(bk), sym("data"))) ? null : xalPatTopCtorCovered(pat, tenv)));
              const isWildSyn = (
                al_truthy(irref)
                  ? irref
                  : (
                    al_bool((!al_truthy(fromOr))) &&
                    (al_eq(pat, true) && (pairp(bk) && al_eq(head(bk), sym("data"))))
                  )
              );
              const prevAllSyn = (
                (!(acc === null))
                  ? al_or(
                    xalMatchCovCompleteP(bk, synCtors, synWild, tenv),
                    () => (
                      pairp(bk)
                        ? (
                          al_truthy(xalnTagP(bk, sym("data")))
                            ? xalAdtPatsExhaustiveP(head(tail(bk)), reverse(ungPats), tenv)
                            : null
                        )
                        : null
                    )
                  )
                  : null
              );
              if (al_truthy(prevAllSyn)) {
                return cons(kres, ("(match " + scrutStr + " with " + xalJoin(reverse(acc), " ") + ")"));
              } else if (((!(cv === null)) && synCtors.has(cv))) {
                const inner = ("(let __xal_fall : Unit → " + fallTy + " := fun (_ : Unit) => " + tail(rr) + "; (match " + scrutStr + " with " + garm + " | _ => __xal_fall ()))");
                return cons(kres, xalTypedMatchWrapAcc(acc, scrutStr, bk, synCtors, synWild, tenv, inner));
              } else {
                const syc2 = ((cv === null) ? synCtors : mapPut(synCtors, cv, true));
                const allSyn = xalMatchCovCompleteP(bk, syc2, (al_truthy(synWild) ? synWild : isWildSyn), tenv);
                const arms = (
                  al_truthy(allSyn)
                    ? reverse(cons(garm, acc))
                    : reverse(cons("| _ => __xal_fall ()", cons(garm, acc)))
                );
                return cons(
                  kres,
                  ("(let __xal_fall : Unit → " + fallTy + " := fun (_ : Unit) => " + tail(rr) + "; (match " + scrutStr + " with " + xalJoin(arms, " ") + "))")
                );
              }
            }
          }
        }
      })()
    );
  }
}

/** Lower a guarded or-pattern and hoist its shared fallthrough outside all alternatives. */
// local
function xalTypedMatchGuardedOr(clauses: unknown, scrutStr: unknown, origScrut: unknown, sk: unknown, vt: unknown, tsigs: unknown, tenv: unknown, retK: unknown, acc: unknown, seenUng: unknown, synCtors: unknown, synWild: unknown, bk: unknown, pat: unknown, guard: unknown, body: unknown, topOr: unknown): unknown {
  const alts = (al_truthy(topOr) ? xalOrPatFlatAlts(tail(pat), null) : xalDistPatOr(pat, 64n));
  const rem0 = tail(clauses);
  if (((alts === null) || (rem0 === null))) {
    return cons(null, null);
  } else {
    const grRes = xalTypedMatchGuardAlts(alts, true, guard, body, scrutStr, sk, bk, vt, tsigs, tenv, retK);
    if ((head(grRes) === null)) {
      return cons(null, null);
    } else {
      const gk = head(grRes);
      const rr = xalTypedMatchRemExpr(rem0, bk, seenUng, scrutStr, origScrut, sk, vt, tsigs, tenv, gk);
      if ((head(rr) === null)) {
        return cons(null, null);
      } else {
        const kres = xalKindJoin(gk, head(rr));
        if ((kres === null)) {
          return cons(null, null);
        } else {
          const fallTy = xalKindLeanType(xalStripUtd(kres));
          const gexpr = ("(let __xal_fall : Unit → " + fallTy + " := fun (_ : Unit) => " + tail(rr) + "; " + tail(grRes) + ")");
          return cons(kres, xalTypedMatchWrapAcc(acc, scrutStr, bk, synCtors, synWild, tenv, gexpr));
        }
      }
    }
  }
}

/**
 * Lowers typed `match` clauses (including `:when` guards and `or` patterns) into an exhaustive Lean expression,
 * hoisting guarded-arm continuations outside pattern binders so failed guards never read shadowed variables.
 */
export function xalTypedMatchClausesWith(clauses: unknown, scrutStr: unknown, origScrut: unknown, sk: unknown, vt: unknown, tsigs: unknown, tenv: unknown, retK: unknown, acc: unknown, seenCtors: unknown, seenUng: unknown, covWild: unknown, synCtors: unknown, synWild: unknown, ungPats: unknown): unknown {
  const bk = xalStripUtd(sk);
  if ((clauses === null)) {
    const covOk = al_or(
      xalMatchCovCompleteP(bk, seenCtors, covWild, tenv),
      () => (
        pairp(bk)
          ? (
            al_truthy(xalnTagP(bk, sym("data")))
              ? xalAdtPatsExhaustiveP(head(tail(bk)), reverse(ungPats), tenv)
              : null
          )
          : null
      )
    );
    if (((retK === null) || (!al_truthy(covOk)))) {
      return cons(null, null);
    } else {
      return cons(retK, ("(match " + scrutStr + " with " + xalJoin(reverse(acc), " ") + ")"));
    }
  } else {
    const item = head(clauses);
    const cl = (vecp(item) ? al_at(item, 0n) : item);
    const fromOr = (vecp(item) ? al_at(item, 1n) : null);
    const isLast = al_bool((tail(clauses) === null));
    const sr = xalSplitMatchClause(cl);
    if (((al_at(sr, 0n) === null) || (al_at(sr, 4n) === null))) {
      return cons(null, null);
    } else {
      const pat = al_at(sr, 1n);
      const hasg = al_at(sr, 2n);
      const guard = al_at(sr, 3n);
      const body = al_at(sr, 4n);
      const topOr = (pairp(pat) ? (al_truthy(xalProperListP(pat)) ? xalnTagP(pat, sym("or")) : null) : null);
      const nestedOr = ((!al_truthy(topOr)) ? xalPatHasOrP(pat) : null);
      const isOrPat = (al_truthy(topOr) ? topOr : nestedOr);
      if ((al_truthy(isOrPat) && (hasg === null))) {
        const alts = (al_truthy(topOr) ? tail(pat) : xalDistPatOr(pat, 64n));
        if ((alts === null)) {
          return cons(null, null);
        } else {
          return xalTypedMatchClausesWith(xalMatchExpandOrTaggedRev(reverse(alts), tail(cl), tail(clauses)), scrutStr, origScrut, sk, vt, tsigs, tenv, retK, acc, seenCtors, seenUng, covWild, synCtors, synWild, ungPats);
        }
      } else if ((al_truthy(isOrPat) && (!(hasg === null)))) {
        return xalTypedMatchGuardedOr(clauses, scrutStr, origScrut, sk, vt, tsigs, tenv, retK, acc, seenUng, synCtors, synWild, bk, pat, guard, body, topOr);
      } else if ((!(hasg === null))) {
        return xalTypedMatchGuardedArm(clauses, scrutStr, origScrut, sk, vt, tsigs, tenv, retK, acc, seenUng, synCtors, synWild, ungPats, bk, pat, guard, body, fromOr);
      } else {
        return xalTypedMatchUnguardedArm(clauses, scrutStr, origScrut, sk, vt, tsigs, tenv, retK, acc, seenCtors, seenUng, covWild, synCtors, synWild, ungPats, bk, pat, body, fromOr, isLast, item);
      }
    }
  }
}

/** Translates a typed `match` expression into Lean `match`, binding non-symbol or shadowed guarded scrutinees in `__xal_tm`. */
export function xalTypedMatch(scrut: unknown, clauses: unknown, vt: unknown, tsigs: unknown, tenv: unknown, expectedK: unknown): unknown {
  if ((clauses === null)) {
    return null;
  } else {
    const rs = xalTypedExpr(scrut, vt, tsigs, tenv, null, null);
    if ((rs === null)) {
      return null;
    } else {
      const sstr = tail(rs);
      const tcls = xalTagMatchClauses(clauses, null, null);
      const useLet = (
        (!symbolp(scrut))
          ? true
          : (
            al_truthy(xalMatchClausesHaveGuardP(tcls))
              ? xalMatchClausesBindSymP(tcls, scrut, xalTenvVmap(tenv))
              : null
          )
      );
      const scId = (al_truthy(useLet) ? "__xal_tm" : sstr);
      const cr = (
        al_truthy(xalMatchHasUnsafeNestedCatchallP(tcls, tenv, new Map()))
          ? cons(null, null)
          : xalTypedMatchClausesWith(tcls, scId, scrut, head(rs), vt, tsigs, tenv, expectedK, null, new Map(), null, null, new Map(), null, null)
      );
      if ((head(cr) === null)) {
        return null;
      } else if (al_truthy(useLet)) {
        return cons(
          head(cr),
          ("(let __xal_tm : " + xalKindLeanType(head(rs)) + " := " + sstr + "; " + tail(cr) + ")")
        );
      } else {
        return cr;
      }
    }
  }
}

/** Identifies typed packed-vector and length-indexed boxed-vector kinds whose `(len v)` lowers to `Int.ofNat v.length`. */
export function xalTypedVecLenKindP(k: unknown): unknown {
  return (
    al_eq(k, sym("i64vec")) ||
    (
      al_eq(k, sym("f64vec")) ||
      (
        al_eq(k, sym("f32vec")) ||
        (al_eq(k, sym("i32vec")) || (al_eq(k, sym("u8vec")) || al_eq(k, sym("bvec"))))
      )
    )
  );
}

/** Wraps a translated non-optional value of kind `ik` into `(some ...)` when expected kind is `(opt ik)`. */
export function xalOptCoerceRes(r: unknown, expK: unknown): unknown {
  if ((r === null)) {
    return null;
  } else if ((al_truthy(xalOptKindP(expK)) &&
    (!al_truthy(xalOptKindP(xalStripUtd(head(r))))) &&
    al_truthy(xalKindBoundaryOkP(head(r), head(tail(expK)), null)))) {
    return cons(expK, ("(some " + tail(r) + ")"));
  } else {
    return r;
  }
}

/** Recognizes an `if` condition testing nullness of an `(opt ik)` variable in `vt`, returning `(vec var ik null-is-then)` or nil. */
export function xalOptIfVar(condE: unknown, vt: unknown): unknown {
  if ((symbolp(condE) &&
    (!(condE === null)) &&
    vt.has(condE) &&
    al_truthy(xalOptKindP((vt.get(condE) ?? null))))) {
    return [condE, head(tail((vt.get(condE) ?? null))), null];
  } else if ((pairp(condE) &&
    al_truthy(xalProperListP(condE)) &&
    (xalProperListLen(condE) === 2n) &&
    al_eq(head(condE), sym("null")) &&
    symbolp(head(tail(condE))) &&
    vt.has(head(tail(condE))) &&
    al_truthy(xalOptKindP((vt.get(head(tail(condE))) ?? null))))) {
    return [head(tail(condE)), head(tail((vt.get(head(tail(condE))) ?? null))), true];
  } else if ((pairp(condE) &&
    al_truthy(xalProperListP(condE)) &&
    (xalProperListLen(condE) === 2n) &&
    al_eq(head(condE), sym("not")))) {
    const in_ = xalOptIfVar(head(tail(condE)), vt);
    if ((in_ === null)) {
      return null;
    } else {
      return [al_at(in_, 0n), al_at(in_, 1n), al_bool((!(al_truthy(al_at(in_, 2n)))))];
    }
  } else {
    return null;
  }
}

/** Translates an f32 operation's input, rounding integers to f32 before widening for the typed model. */
export function xalTypedAsFloat(expr: unknown, vt: unknown, tsigs: unknown, tenv: unknown): unknown {
  const r = xalTypedExpr(expr, vt, tsigs, tenv, null, sym("float"));
  if ((r === null)) {
    return null;
  } else if (al_truthy(xalnTagP(r, sym("float")))) {
    return tail(r);
  } else if (al_truthy(xalnTagP(r, sym("int")))) {
    return ("(aIntToF32Float " + tail(r) + ")");
  } else {
    return null;
  }
}

/** Translates literal `f32-vec-from-list` elements into Lean `Float` expressions rounded via `aF32Cast`. */
export function xalTypedFloatList(xs: unknown, vt: unknown, tsigs: unknown, tenv: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(true, reverse(acc));
  } else {
    const s = xalTypedAsFloat(head(xs), vt, tsigs, tenv);
    if ((s === null)) {
      return cons(null, null);
    } else {
      return xalTypedFloatList(tail(xs), vt, tsigs, tenv, cons(("(aF32Cast " + s + ")"), acc));
    }
  }
}

/** Translates literal `i32`/`u8`-vec-from-list elements into Lean `Int` terms optionally wrapped with a range helper. */
export function xalTypedIntList(xs: unknown, vt: unknown, tsigs: unknown, tenv: unknown, wrapFn: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(true, reverse(acc));
  } else {
    const r = xalTypedExpr(head(xs), vt, tsigs, tenv, null, sym("int"));
    if (((r === null) || (!(al_truthy(xalnTagP(r, sym("int"))))))) {
      return cons(null, null);
    } else {
      return xalTypedIntList(tail(xs), vt, tsigs, tenv, wrapFn, cons(((wrapFn === null) ? tail(r) : ("(" + wrapFn + " " + tail(r) + ")")), acc));
    }
  }
}

/** Detects calls to typed user functions inside `and`/`or` tails so short-circuiting uses dependent `if _h :`. */
export function xalExprHasTsigsCallP(work: unknown, tsigs: unknown): unknown {
  if ((work === null)) {
    return null;
  } else {
    const e = head(work);
    const rem = tail(work);
    if (vecp(e)) {
      return xalExprHasTsigsCallP(rem, tsigs);
    } else if ((!pairp(e))) {
      return xalExprHasTsigsCallP(rem, tsigs);
    } else {
      const hd = head(e);
      if ((symbolp(hd) && al_eq(hd, sym("quote")))) {
        return xalExprHasTsigsCallP(rem, tsigs);
      } else if ((symbolp(hd) && tsigs.has(hd))) {
        return true;
      } else {
        const next = (al_truthy(xalProperListP(e)) ? xalRevAppend(e, rem) : rem);
        return xalExprHasTsigsCallP(next, tsigs);
      }
    }
  }
}

/** Emits short-circuiting `and` via nested dependent `if _h :` expressions so later clauses receive earlier refinements. */
export function xalTypedAndDep(args: unknown, vt: unknown, tsigs: unknown, tenv: unknown): unknown {
  if ((args === null)) {
    return cons(sym("bool"), "true");
  } else if ((tail(args) === null)) {
    const r = xalTypedExpr(head(args), vt, tsigs, tenv, null, sym("bool"));
    if (al_truthy(xalBoolishP(r))) {
      return r;
    } else {
      return null;
    }
  } else {
    const r1 = xalTypedExpr(head(args), vt, tsigs, tenv, true, sym("bool"));
    if ((!al_truthy(xalBoolishP(r1)))) {
      return null;
    } else {
      const vt1 = xalVtAddNzFromPred(head(args), vt);
      const r2 = xalTypedAndDep(tail(args), vt1, tsigs, tenv);
      if ((r2 === null)) {
        return null;
      } else {
        return cons(head(r2), ("(if _h : " + tail(r1) + " then " + tail(r2) + " else false)"));
      }
    }
  }
}

/** Emits short-circuiting `or` via nested dependent `if _h :` expressions, refining later clauses with negated tests. */
export function xalTypedOrDep(args: unknown, vt: unknown, tsigs: unknown, tenv: unknown): unknown {
  if ((args === null)) {
    return cons(sym("bool"), "false");
  } else if ((tail(args) === null)) {
    const r = xalTypedExpr(head(args), vt, tsigs, tenv, null, sym("bool"));
    if (al_truthy(xalBoolishP(r))) {
      return r;
    } else {
      return null;
    }
  } else {
    const r1 = xalTypedExpr(head(args), vt, tsigs, tenv, true, sym("bool"));
    if ((!al_truthy(xalBoolishP(r1)))) {
      return null;
    } else {
      const vt1 = xalVtAddNzFromPred([sym("not"), head(args)], vt);
      const r2 = xalTypedOrDep(tail(args), vt1, tsigs, tenv);
      if ((r2 === null)) {
        return null;
      } else {
        return cons(
          xalAndorKind(sym("or"), [head(r1), head(r2)]),
          ("(if _h : " + tail(r1) + " then true else " + tail(r2) + ")")
        );
      }
    }
  }
}

/** Evaluates parallel `let` initializers into sequential `__xal_pb_N` temps to preserve non-recursive scoping in Lean. */
export function xalEmitParLetTemps(pnames: unknown, vstrs: unknown, bstr: unknown, idx: unknown, tnames: unknown): unknown {
  if ((vstrs === null)) {
    return xalTypedLetStarEmit(pnames, reverse(tnames), bstr);
  } else {
    const tn = ("__xal_pb_" + al_str(idx));
    return ("(let " + tn + " := " + head(vstrs) + "; " + xalEmitParLetTemps(pnames, tail(vstrs), bstr, al_wrap((idx + 1n)), cons(tn, tnames)) + ")");
  }
}

/**
 * Translates an expression into native Lean typed syntax and taints untrusted `bool` results into `'tbool` (a newtype
 * `<n>-p` predicate is canonical t/nil and stays `'bool`).
 */
export function xalTypedExpr(expr: unknown, vt: unknown, tsigs: unknown, tenv: unknown, propCtx: unknown, expectedK: unknown): unknown {
  const ek = xalStripUtd(expectedK);
  const r = xalTypedExprCore(expr, vt, tsigs, tenv, propCtx, ek);
  return xalOptCoerceRes((
    (pairp(expr) &&
      symbolp(head(expr)) &&
      (!vt.has(head(expr))) &&
      (!(xalT21aPredNt(head(expr), xalTenvSmap(tenv)) === null)))
      ? r
      : xalTaintResult(expr, tsigs, r)
  ), ek);
}

/** Verify argument kinds and emit the selected ADT constructor. */
// local
function xalTypedExprAdt(hd: unknown, args: unknown, len_2: unknown, vt: unknown, tsigs: unknown, tenv: unknown, expectedK: unknown, vmap: unknown, smap: unknown, dmap: unknown): unknown {
  const vi = (vmap.get(hd) ?? null);
  const tname = al_at(vi, 0n);
  const vname = al_at(vi, 1n);
  const ftypes = al_at(vi, 3n);
  const tps = al_at(vi, 4n);
  const cname = (xalLeanTypeIdent(tname) + "." + xalLeanVariantIdent(vname));
  if ((!(len_2 === xalProperListLen(ftypes)))) {
    return null;
  } else if ((tps === null)) {
    if (al_truthy(xalAnyAvalFieldGuardedP(ftypes, null, null, smap, dmap))) {
      return null;
    } else {
      const fkinds = xalFieldKindsList(ftypes, smap, dmap, null);
      return xalLetOkNil(
        (astrs(xalTypedCallArgs(args, fkinds, vt, tsigs, tenv, null)))(),
        cons(
          [sym("data"), tname, null],
          ((astrs === null) ? cname : ("(" + cname + " " + xalJoin(astrs, " ") + ")"))
        )
      );
    }
  } else {
    const expTargs = (
      (pairp(expectedK) &&
        al_truthy(xalnTagP(expectedK, sym("data"))) &&
        al_eq(head(tail(expectedK)), tname))
        ? xalKindTargs(expectedK)
        : null
    );
    if ((!(expTargs === null))) {
      const tpEnv = xalMakeTpEnv(tps, expTargs, new Map());
      if (al_truthy(xalAnyAvalFieldGuardedP(ftypes, tps, tpEnv, smap, dmap))) {
        return null;
      } else {
        const fkinds = xalFieldKindsListIn(ftypes, tpEnv, smap, dmap, null);
        return xalLetOkNil(
          (astrs(xalTypedCallArgs(args, fkinds, vt, tsigs, tenv, null)))(),
          (() => {
            const app = ((astrs === null) ? cname : (cname + " " + xalJoin(astrs, " ")));
            return cons(expectedK, ("(" + app + " : " + xalKindLeanType(expectedK) + ")"));
          })()
        );
      }
    } else {
      const ir = xalTypedInferCtorArgs(args, ftypes, tps, new Map(), vt, tsigs, tenv, null);
      if ((head(ir) === null)) {
        return null;
      } else {
        const tpEnv = head(tail(ir));
        const astrs = tail(tail(ir));
        if (al_truthy(xalAnyAvalFieldGuardedP(ftypes, tps, tpEnv, smap, dmap))) {
          return null;
        } else {
          return xalLetOkNil(
            (tr(xalResolveTargsFromMap(tps, tpEnv, null)))(),
            (() => {
              const rk = [sym("data"), tname, tr];
              const app = ((astrs === null) ? cname : (cname + " " + xalJoin(astrs, " ")));
              return cons(rk, ("(" + app + " : " + xalKindLeanType(rk) + ")"));
            })()
          );
        }
      }
    }
  }
}

/** Check and emit structure construction, field reads, and functional updates. */
// local
function xalTypedExprStruct(hd: unknown, args: unknown, len_2: unknown, vt: unknown, tsigs: unknown, tenv: unknown, expectedK: unknown, sop: unknown, smap: unknown, dmap: unknown): unknown {
  const opinfo = (sop.get(hd) ?? null);
  const okind = al_at(opinfo, 0n);
  const sn = al_at(opinfo, 1n);
  const tps = al_at(opinfo, 4n);
  if (al_eq(okind, sym("make"))) {
    const ftypes = al_at(opinfo, 3n);
    const mkname = (xalLeanTypeIdent(sn) + ".mk");
    if ((!(len_2 === xalProperListLen(ftypes)))) {
      return null;
    } else if ((tps === null)) {
      if (al_truthy(xalAnyAvalFieldGuardedP(ftypes, null, null, smap, dmap))) {
        return null;
      } else {
        const fkinds = xalFieldKindsList(ftypes, smap, dmap, null);
        return xalLetOkNil(
          (astrs(xalTypedCallArgs(args, fkinds, vt, tsigs, tenv, null)))(),
          cons(
            [sym("struct"), sn, null],
            ((astrs === null) ? mkname : ("(" + mkname + " " + xalJoin(astrs, " ") + ")"))
          )
        );
      }
    } else {
      const expTargs = (
        (pairp(expectedK) &&
          al_truthy(xalnTagP(expectedK, sym("struct"))) &&
          al_eq(head(tail(expectedK)), sn))
          ? xalKindTargs(expectedK)
          : null
      );
      if ((!(expTargs === null))) {
        const tpEnv = xalMakeTpEnv(tps, expTargs, new Map());
        if (al_truthy(xalAnyAvalFieldGuardedP(ftypes, tps, tpEnv, smap, dmap))) {
          return null;
        } else {
          const fkinds = xalFieldKindsListIn(ftypes, tpEnv, smap, dmap, null);
          return xalLetOkNil(
            (astrs(xalTypedCallArgs(args, fkinds, vt, tsigs, tenv, null)))(),
            (() => {
              const app = ((astrs === null) ? mkname : (mkname + " " + xalJoin(astrs, " ")));
              return cons(expectedK, ("(" + app + " : " + xalKindLeanType(expectedK) + ")"));
            })()
          );
        }
      } else {
        const ir = xalTypedInferCtorArgs(args, ftypes, tps, new Map(), vt, tsigs, tenv, null);
        if ((head(ir) === null)) {
          return null;
        } else {
          const tpEnv = head(tail(ir));
          const astrs = tail(tail(ir));
          if (al_truthy(xalAnyAvalFieldGuardedP(ftypes, tps, tpEnv, smap, dmap))) {
            return null;
          } else {
            return xalLetOkNil(
              (tr(xalResolveTargsFromMap(tps, tpEnv, null)))(),
              (() => {
                const rk = [sym("struct"), sn, tr];
                const app = ((astrs === null) ? mkname : (mkname + " " + xalJoin(astrs, " ")));
                return cons(rk, ("(" + app + " : " + xalKindLeanType(rk) + ")"));
              })()
            );
          }
        }
      }
    }
  } else if ((al_eq(okind, sym("get")) && (len_2 === 1n))) {
    const r0 = xalTypedExpr(head(args), vt, tsigs, tenv, null, null);
    if (((r0 === null) ||
      (!pairp(xalStripUtd(head(r0)))) ||
      (!(al_truthy(xalnTagP(xalStripUtd(head(r0)), sym("struct"))))) ||
      (!(al_eq(head(tail(xalStripUtd(head(r0)))), sn))))) {
      return null;
    } else {
      const tpEnv = xalMakeTpEnv(tps, xalKindTargs(xalStripUtd(head(r0))), new Map());
      if (al_truthy(xalAvalFieldGuardedP(al_at(opinfo, 3n), tps, tpEnv, smap, dmap))) {
        return null;
      } else {
        const fk0 = xalFieldTypeKindIn(al_at(opinfo, 3n), tpEnv, smap, dmap);
        const fk = ((tps === null) ? fk0 : xalUtdKind(fk0));
        return cons(fk, (tail(r0) + "." + xalLeanIdent(al_at(opinfo, 2n))));
      }
    }
  } else if ((al_eq(okind, sym("set")) && (len_2 === 2n))) {
    const r0 = xalTypedExpr(nth(0n, args), vt, tsigs, tenv, null, null);
    if (((r0 === null) ||
      (!pairp(xalStripUtd(head(r0)))) ||
      (!(al_truthy(xalnTagP(xalStripUtd(head(r0)), sym("struct"))))) ||
      (!(al_eq(head(tail(xalStripUtd(head(r0)))), sn))))) {
      return null;
    } else {
      const tpEnv = xalMakeTpEnv(tps, xalKindTargs(xalStripUtd(head(r0))), new Map());
      if (al_truthy(xalAvalFieldGuardedP(al_at(opinfo, 3n), tps, tpEnv, smap, dmap))) {
        return null;
      } else {
        const fk = xalFieldTypeKindIn(al_at(opinfo, 3n), tpEnv, smap, dmap);
        const r1 = xalTypedExpr(nth(1n, args), vt, tsigs, tenv, null, fk);
        if (((!(r1 === null)) && al_truthy(xalKindBoundaryOkP(head(r1), fk, true)))) {
          return cons(
            xalStripUtd(head(r0)),
            ("{ " + tail(r0) + " with " + xalLeanIdent(al_at(opinfo, 2n)) + " := " + tail(r1) + " }")
          );
        } else {
          return null;
        }
      }
    }
  } else {
    return null;
  }
}

/** Check i64-vector operations against index, length, and element facts. */
// local
function xalTypedExprI64Vectors(hd: unknown, args: unknown, len_2: unknown, vt: unknown, tsigs: unknown, tenv: unknown, propCtx: unknown, expectedK: unknown, vmap: unknown, sop: unknown, smap: unknown, dmap: unknown): unknown {
  if (al_truthy(xalT21cVecxOpP(hd))) {
    return xalT21cTypedExpr(hd, args, len_2, vt, tsigs, tenv, null);
  } else if ((al_eq(hd, sym("i64-vec-len")) && (len_2 === 1n))) {
    const r = xalTypedExpr(head(args), vt, tsigs, tenv, null, sym("i64vec"));
    if (((!(r === null)) && al_truthy(xalnTagP(r, sym("i64vec"))))) {
      return cons(sym("int"), ("(aI64VecLenTyped " + tail(r) + ")"));
    } else {
      return null;
    }
  } else if ((al_eq(hd, sym("i64-vec-make")) && (len_2 === 2n))) {
    if ((!(al_truthy(xalI64vecSafeP(sym("i64-vec-make"), args, vt))))) {
      return null;
    } else {
      const r0 = xalTypedExpr(nth(0n, args), vt, tsigs, tenv, null, sym("int"));
      const r1 = xalTypedExpr(nth(1n, args), vt, tsigs, tenv, null, sym("int"));
      if (((!(r0 === null)) &&
        (!(r1 === null)) &&
        al_truthy(xalnTagP(r0, sym("int"))) &&
        al_truthy(xalnTagP(r1, sym("int"))))) {
        return cons(sym("i64vec"), ("(aI64VecMakeTyped " + tail(r0) + " " + tail(r1) + ")"));
      } else {
        return null;
      }
    }
  } else if ((al_eq(hd, sym("i64-vec-ref")) && (len_2 === 2n))) {
    if ((!(al_truthy(xalI64vecSafeP(sym("i64-vec-ref"), args, vt))))) {
      return null;
    } else {
      const r0 = xalTypedExpr(nth(0n, args), vt, tsigs, tenv, null, sym("i64vec"));
      const r1 = xalTypedExpr(nth(1n, args), vt, tsigs, tenv, null, sym("int"));
      if (((!(r0 === null)) &&
        (!(r1 === null)) &&
        al_truthy(xalnTagP(r0, sym("i64vec"))) &&
        al_truthy(xalnTagP(r1, sym("int"))))) {
        return cons(sym("int"), ("(aI64VecRefTyped " + tail(r0) + " " + tail(r1) + ")"));
      } else {
        return null;
      }
    }
  } else if ((al_eq(hd, sym("i64-vec-set")) && (len_2 === 3n))) {
    if ((!(al_truthy(xalI64vecSafeP(sym("i64-vec-set"), args, vt))))) {
      return null;
    } else {
      const r0 = xalTypedExpr(nth(0n, args), vt, tsigs, tenv, null, sym("i64vec"));
      const r1 = xalTypedExpr(nth(1n, args), vt, tsigs, tenv, null, sym("int"));
      const r2 = xalTypedExpr(nth(2n, args), vt, tsigs, tenv, null, sym("int"));
      if (((!(r0 === null)) &&
        (!(r1 === null)) &&
        (!(r2 === null)) &&
        al_truthy(xalnTagP(r0, sym("i64vec"))) &&
        al_truthy(xalnTagP(r1, sym("int"))) &&
        al_truthy(xalnTagP(r2, sym("int"))))) {
        return cons(sym("i64vec"), ("(aI64VecSetTyped " + tail(r0) + " " + tail(r1) + " " + tail(r2) + ")"));
      } else {
        return null;
      }
    }
  } else if ((al_eq(hd, sym("i64-vec-sum")) && (len_2 === 1n))) {
    const r = xalTypedExpr(head(args), vt, tsigs, tenv, null, sym("i64vec"));
    if (((!(r === null)) && al_truthy(xalnTagP(r, sym("i64vec"))))) {
      return cons(sym("int"), ("(aSumInts " + tail(r) + ")"));
    } else {
      return null;
    }
  } else {
    return xalTypedExprF32Vectors(hd, args, len_2, vt, tsigs, tenv, propCtx, expectedK, vmap, sop, smap, dmap);
  }
}

/** Lower f32-vector construction and lane operations after typed bounds checks. */
// local
function xalTypedExprF32Vectors(hd: unknown, args: unknown, len_2: unknown, vt: unknown, tsigs: unknown, tenv: unknown, propCtx: unknown, expectedK: unknown, vmap: unknown, sop: unknown, smap: unknown, dmap: unknown): unknown {
  if ((al_eq(hd, sym("f32-vec-len")) && (len_2 === 1n))) {
    const r = xalTypedExpr(head(args), vt, tsigs, tenv, null, sym("f32vec"));
    if (((!(r === null)) && al_truthy(xalnTagP(r, sym("f32vec"))))) {
      return cons(sym("int"), ("(aF32VecLenTyped " + tail(r) + ")"));
    } else {
      return null;
    }
  } else if ((al_eq(hd, sym("f32-vec-make")) && (len_2 === 2n))) {
    if ((!(al_truthy(xalVecSafeP(sym("f32-vec-make"), args, vt))))) {
      return null;
    } else {
      const r0 = xalTypedExpr(nth(0n, args), vt, tsigs, tenv, null, sym("int"));
      const s1 = xalTypedAsFloat(nth(1n, args), vt, tsigs, tenv);
      if (((!(r0 === null)) && al_truthy(xalnTagP(r0, sym("int"))) && (!(s1 === null)))) {
        return cons(sym("f32vec"), ("(aF32VecMakeTyped " + tail(r0) + " " + s1 + ")"));
      } else {
        return null;
      }
    }
  } else if ((al_eq(hd, sym("f32-vec-from-list")) && (len_2 === 1n))) {
    if ((!(al_truthy(xalVecSafeP(sym("f32-vec-from-list"), args, vt))))) {
      return null;
    } else {
      return xalLetOkNil(
        lr(xalLiteralListElems(head(args)))(fr(xalTypedFloatList(lr, vt, tsigs, tenv, null))),
        cons(sym("f32vec"), ("[" + xalJoin(fr, ", ") + "]"))
      );
    }
  } else if ((al_eq(hd, sym("f32-vec-ref")) && (len_2 === 2n))) {
    if ((!(al_truthy(xalVecSafeP(sym("f32-vec-ref"), args, vt))))) {
      return null;
    } else {
      return xalnEmitBinop(
        xalTypedExpr(nth(0n, args), vt, tsigs, tenv, null, sym("f32vec")),
        xalTypedExpr(nth(1n, args), vt, tsigs, tenv, null, sym("int")),
        sym("f32vec"),
        sym("int"),
        sym("float"),
        "(aF32VecRefTyped "
      );
    }
  } else if ((al_eq(hd, sym("f32-vec-set")) && (len_2 === 3n))) {
    if ((!(al_truthy(xalVecSafeP(sym("f32-vec-set"), args, vt))))) {
      return null;
    } else {
      const r0 = xalTypedExpr(nth(0n, args), vt, tsigs, tenv, null, sym("f32vec"));
      const r1 = xalTypedExpr(nth(1n, args), vt, tsigs, tenv, null, sym("int"));
      const s2 = xalTypedAsFloat(nth(2n, args), vt, tsigs, tenv);
      if (((!(r0 === null)) &&
        (!(r1 === null)) &&
        (!(s2 === null)) &&
        al_truthy(xalnTagP(r0, sym("f32vec"))) &&
        al_truthy(xalnTagP(r1, sym("int"))))) {
        return cons(sym("f32vec"), ("(aF32VecSetTyped " + tail(r0) + " " + tail(r1) + " " + s2 + ")"));
      } else {
        return null;
      }
    }
  } else if ((al_eq(hd, sym("f32-vec-add")) && (len_2 === 2n))) {
    if ((!(al_truthy(xalVecSafeP(sym("f32-vec-add"), args, vt))))) {
      return null;
    } else {
      return xalnEmitBinop(
        xalTypedExpr(nth(0n, args), vt, tsigs, tenv, null, sym("f32vec")),
        xalTypedExpr(nth(1n, args), vt, tsigs, tenv, null, sym("f32vec")),
        sym("f32vec"),
        sym("f32vec"),
        sym("f32vec"),
        "(aF32VecAddTyped "
      );
    }
  } else if ((al_eq(hd, sym("f32-vec-scale")) && (len_2 === 2n))) {
    if ((!(al_truthy(xalVecSafeP(sym("f32-vec-scale"), args, vt))))) {
      return null;
    } else {
      const r0 = xalTypedExpr(nth(0n, args), vt, tsigs, tenv, null, sym("f32vec"));
      const s1 = xalTypedAsFloat(nth(1n, args), vt, tsigs, tenv);
      if (((!(r0 === null)) && al_truthy(xalnTagP(r0, sym("f32vec"))) && (!(s1 === null)))) {
        return cons(sym("f32vec"), ("(aF32VecScaleTyped " + tail(r0) + " " + s1 + ")"));
      } else {
        return null;
      }
    }
  } else if ((al_eq(hd, sym("f32-vec-dot")) && (len_2 === 2n))) {
    if ((!(al_truthy(xalVecSafeP(sym("f32-vec-dot"), args, vt))))) {
      return null;
    } else {
      return xalnEmitBinop(
        xalTypedExpr(nth(0n, args), vt, tsigs, tenv, null, sym("f32vec")),
        xalTypedExpr(nth(1n, args), vt, tsigs, tenv, null, sym("f32vec")),
        sym("f32vec"),
        sym("f32vec"),
        sym("float"),
        "(aF32VecDotTyped "
      );
    }
  } else if ((al_eq(hd, sym("f32-vec-sum")) && (len_2 === 1n))) {
    const r = xalTypedExpr(head(args), vt, tsigs, tenv, null, sym("f32vec"));
    if (((!(r === null)) && al_truthy(xalnTagP(r, sym("f32vec"))))) {
      return cons(sym("float"), ("(aF32VecSumTyped " + tail(r) + ")"));
    } else {
      return null;
    }
  } else {
    return xalTypedExprI32Vectors(hd, args, len_2, vt, tsigs, tenv, propCtx, expectedK, vmap, sop, smap, dmap);
  }
}

/** Lower signed narrow-vector operations in the unboxed model. */
// local
function xalTypedExprI32Vectors(hd: unknown, args: unknown, len_2: unknown, vt: unknown, tsigs: unknown, tenv: unknown, propCtx: unknown, expectedK: unknown, vmap: unknown, sop: unknown, smap: unknown, dmap: unknown): unknown {
  if ((al_eq(hd, sym("i32-vec-len")) && (len_2 === 1n))) {
    const r = xalTypedExpr(head(args), vt, tsigs, tenv, null, sym("i32vec"));
    if (((!(r === null)) && al_truthy(xalnTagP(r, sym("i32vec"))))) {
      return cons(sym("int"), ("(aI32VecLenTyped " + tail(r) + ")"));
    } else {
      return null;
    }
  } else if ((al_eq(hd, sym("i32-vec-make")) && (len_2 === 2n))) {
    if ((!(al_truthy(xalVecSafeP(sym("i32-vec-make"), args, vt))))) {
      return null;
    } else {
      return xalnEmitBinop(
        xalTypedExpr(nth(0n, args), vt, tsigs, tenv, null, sym("int")),
        xalTypedExpr(nth(1n, args), vt, tsigs, tenv, null, sym("int")),
        sym("int"),
        sym("int"),
        sym("i32vec"),
        "(aI32VecMakeTyped "
      );
    }
  } else if ((al_eq(hd, sym("i32-vec-from-list")) && (len_2 === 1n))) {
    if ((!(al_truthy(xalVecSafeP(sym("i32-vec-from-list"), args, vt))))) {
      return null;
    } else {
      return xalLetOkNil(
        lr(xalLiteralListElems(head(args)))(ir(xalTypedIntList(lr, vt, tsigs, tenv, "aI32Wrap", null))),
        cons(sym("i32vec"), ("[" + xalJoin(ir, ", ") + "]"))
      );
    }
  } else if ((al_eq(hd, sym("i32-vec-ref")) && (len_2 === 2n))) {
    if ((!(al_truthy(xalVecSafeP(sym("i32-vec-ref"), args, vt))))) {
      return null;
    } else {
      return xalnEmitBinop(
        xalTypedExpr(nth(0n, args), vt, tsigs, tenv, null, sym("i32vec")),
        xalTypedExpr(nth(1n, args), vt, tsigs, tenv, null, sym("int")),
        sym("i32vec"),
        sym("int"),
        sym("int"),
        "(aI32VecRefTyped "
      );
    }
  } else if ((al_eq(hd, sym("i32-vec-set")) && (len_2 === 3n))) {
    if ((!(al_truthy(xalVecSafeP(sym("i32-vec-set"), args, vt))))) {
      return null;
    } else {
      const r0 = xalTypedExpr(nth(0n, args), vt, tsigs, tenv, null, sym("i32vec"));
      const r1 = xalTypedExpr(nth(1n, args), vt, tsigs, tenv, null, sym("int"));
      const r2 = xalTypedExpr(nth(2n, args), vt, tsigs, tenv, null, sym("int"));
      if (((!(r0 === null)) &&
        (!(r1 === null)) &&
        (!(r2 === null)) &&
        al_truthy(xalnTagP(r0, sym("i32vec"))) &&
        al_truthy(xalnTagP(r1, sym("int"))) &&
        al_truthy(xalnTagP(r2, sym("int"))))) {
        return cons(sym("i32vec"), ("(aI32VecSetTyped " + tail(r0) + " " + tail(r1) + " " + tail(r2) + ")"));
      } else {
        return null;
      }
    }
  } else if ((al_eq(hd, sym("i32-vec-add")) && (len_2 === 2n))) {
    if ((!(al_truthy(xalVecSafeP(sym("i32-vec-add"), args, vt))))) {
      return null;
    } else {
      return xalnEmitBinop(
        xalTypedExpr(nth(0n, args), vt, tsigs, tenv, null, sym("i32vec")),
        xalTypedExpr(nth(1n, args), vt, tsigs, tenv, null, sym("i32vec")),
        sym("i32vec"),
        sym("i32vec"),
        sym("i32vec"),
        "(aI32VecAddTyped "
      );
    }
  } else if ((al_eq(hd, sym("i32-vec-dot")) && (len_2 === 2n))) {
    if ((!(al_truthy(xalVecSafeP(sym("i32-vec-dot"), args, vt))))) {
      return null;
    } else {
      return xalnEmitBinop(
        xalTypedExpr(nth(0n, args), vt, tsigs, tenv, null, sym("i32vec")),
        xalTypedExpr(nth(1n, args), vt, tsigs, tenv, null, sym("i32vec")),
        sym("i32vec"),
        sym("i32vec"),
        sym("int"),
        "(aI32VecDotTyped "
      );
    }
  } else if ((al_eq(hd, sym("i32-vec-sum")) && (len_2 === 1n))) {
    const r = xalTypedExpr(head(args), vt, tsigs, tenv, null, sym("i32vec"));
    if (((!(r === null)) && al_truthy(xalnTagP(r, sym("i32vec"))))) {
      return cons(sym("int"), ("(aSumInts ((" + tail(r) + ").map aI32Wrap))"));
    } else {
      return null;
    }
  } else {
    return xalTypedExprU8Vectors(hd, args, len_2, vt, tsigs, tenv, propCtx, expectedK, vmap, sop, smap, dmap);
  }
}

/** Check byte-vector operations and the bounded start index of a search. */
// local
function xalTypedExprU8Vectors(hd: unknown, args: unknown, len_2: unknown, vt: unknown, tsigs: unknown, tenv: unknown, propCtx: unknown, expectedK: unknown, vmap: unknown, sop: unknown, smap: unknown, dmap: unknown): unknown {
  if ((al_eq(hd, sym("u8-vec-len")) && (len_2 === 1n))) {
    const r = xalTypedExpr(head(args), vt, tsigs, tenv, null, sym("u8vec"));
    if (((!(r === null)) && al_truthy(xalnTagP(r, sym("u8vec"))))) {
      return cons(sym("int"), ("(aU8VecLenTyped " + tail(r) + ")"));
    } else {
      return null;
    }
  } else if ((al_eq(hd, sym("u8-vec-make")) && (len_2 === 2n))) {
    if ((!(al_truthy(xalVecSafeP(sym("u8-vec-make"), args, vt))))) {
      return null;
    } else {
      return xalnEmitBinop(
        xalTypedExpr(nth(0n, args), vt, tsigs, tenv, null, sym("int")),
        xalTypedExpr(nth(1n, args), vt, tsigs, tenv, null, sym("int")),
        sym("int"),
        sym("int"),
        sym("u8vec"),
        "(aU8VecMakeTyped "
      );
    }
  } else if ((al_eq(hd, sym("u8-vec-from-list")) && (len_2 === 1n))) {
    if ((!(al_truthy(xalVecSafeP(sym("u8-vec-from-list"), args, vt))))) {
      return null;
    } else {
      return xalLetOkNil(
        lr(xalLiteralListElems(head(args)))(ir(xalTypedIntList(lr, vt, tsigs, tenv, "aU8Wrap", null))),
        cons(sym("u8vec"), ("[" + xalJoin(ir, ", ") + "]"))
      );
    }
  } else if ((al_eq(hd, sym("u8-vec-ref")) && (len_2 === 2n))) {
    if ((!(al_truthy(xalVecSafeP(sym("u8-vec-ref"), args, vt))))) {
      return null;
    } else {
      return xalnEmitBinop(
        xalTypedExpr(nth(0n, args), vt, tsigs, tenv, null, sym("u8vec")),
        xalTypedExpr(nth(1n, args), vt, tsigs, tenv, null, sym("int")),
        sym("u8vec"),
        sym("int"),
        sym("int"),
        "(aU8VecRefTyped "
      );
    }
  } else if ((al_eq(hd, sym("u8-vec-set")) && (len_2 === 3n))) {
    if ((!(al_truthy(xalVecSafeP(sym("u8-vec-set"), args, vt))))) {
      return null;
    } else {
      const r0 = xalTypedExpr(nth(0n, args), vt, tsigs, tenv, null, sym("u8vec"));
      const r1 = xalTypedExpr(nth(1n, args), vt, tsigs, tenv, null, sym("int"));
      const r2 = xalTypedExpr(nth(2n, args), vt, tsigs, tenv, null, sym("int"));
      if (((!(r0 === null)) &&
        (!(r1 === null)) &&
        (!(r2 === null)) &&
        al_truthy(xalnTagP(r0, sym("u8vec"))) &&
        al_truthy(xalnTagP(r1, sym("int"))) &&
        al_truthy(xalnTagP(r2, sym("int"))))) {
        return cons(sym("u8vec"), ("(aU8VecSetTyped " + tail(r0) + " " + tail(r1) + " " + tail(r2) + ")"));
      } else {
        return null;
      }
    }
  } else if ((al_eq(hd, sym("u8-vec-find")) && (len_2 === 3n))) {
    if ((!(al_truthy(xalVecSafeP(sym("u8-vec-find"), args, vt))))) {
      return null;
    } else {
      const r0 = xalTypedExpr(nth(0n, args), vt, tsigs, tenv, null, sym("u8vec"));
      const r1 = xalTypedExpr(nth(1n, args), vt, tsigs, tenv, null, sym("int"));
      const r2 = xalTypedExpr(nth(2n, args), vt, tsigs, tenv, null, sym("int"));
      if (((!(r0 === null)) &&
        (!(r1 === null)) &&
        (!(r2 === null)) &&
        al_truthy(xalnTagP(r0, sym("u8vec"))) &&
        al_truthy(xalnTagP(r1, sym("int"))) &&
        al_truthy(xalnTagP(r2, sym("int"))))) {
        return cons(sym("int"), ("(aU8VecFindTyped " + tail(r0) + " " + tail(r1) + " " + tail(r2) + ")"));
      } else {
        return null;
      }
    }
  } else if ((al_eq(hd, sym("u8-vec-sum")) && (len_2 === 1n))) {
    const r = xalTypedExpr(head(args), vt, tsigs, tenv, null, sym("u8vec"));
    if (((!(r === null)) && al_truthy(xalnTagP(r, sym("u8vec"))))) {
      return cons(sym("int"), ("(aSumInts ((" + tail(r) + ").map aU8Wrap))"));
    } else {
      return null;
    }
  } else {
    return xalTypedExprControl(hd, args, len_2, vt, tsigs, tenv, propCtx, expectedK, vmap, sop, smap, dmap);
  }
}

/** Translate length tests and control flow with typed facts and proposition context. */
// local
function xalTypedExprControl(hd: unknown, args: unknown, len_2: unknown, vt: unknown, tsigs: unknown, tenv: unknown, propCtx: unknown, expectedK: unknown, vmap: unknown, sop: unknown, smap: unknown, dmap: unknown): unknown {
  if ((al_eq(hd, sym("null")) && (len_2 === 1n))) {
    const r = xalTypedExpr(head(args), vt, tsigs, tenv, null, null);
    if ((r === null)) {
      return null;
    } else if (al_truthy(xalListKindP(head(r)))) {
      const em = ("(" + tail(r) + ").isEmpty");
      return cons(sym("bool"), (al_truthy(propCtx) ? (em + " = true") : em));
    } else if (al_truthy(xalOptKindP(head(r)))) {
      const em = ("(" + tail(r) + ").isNone");
      return cons(sym("bool"), (al_truthy(propCtx) ? (em + " = true") : em));
    } else if ((pairp(head(r)) && al_eq(head(head(r)), sym("rlist")))) {
      const em = ("(" + tail(r) + " = AVal.nil)");
      return cons(sym("bool"), (al_truthy(propCtx) ? em : ("(decide " + em + ")")));
    } else {
      return null;
    }
  } else if (((al_eq(hd, sym("length")) ||
      al_eq(hd, sym("len")) ||
      al_eq(hd, sym("string-length")) ||
      al_eq(hd, sym("vec-len"))) &&
    (len_2 === 1n))) {
    const r = xalTypedExpr(head(args), vt, tsigs, tenv, null, null);
    if ((r === null)) {
      return null;
    } else if ((al_truthy(xalnTagP(r, sym("str"))) &&
      (al_eq(hd, sym("len")) || al_eq(hd, sym("string-length"))))) {
      return cons(sym("int"), ("(Int.ofNat (" + tail(r) + ").length)"));
    } else if ((al_eq(hd, sym("vec-len")) && al_eq(head(r), sym("bvec")))) {
      return cons(sym("int"), ("(Int.ofNat (" + tail(r) + ").length)"));
    } else if ((((al_eq(hd, sym("length")) || al_eq(hd, sym("len"))) && al_truthy(xalListKindP(head(r)))) ||
      (al_eq(hd, sym("len")) && al_truthy(xalTypedVecLenKindP(head(r)))))) {
      return cons(sym("int"), ("(Int.ofNat (" + tail(r) + ").length)"));
    } else if (al_truthy(xalT18AvalKindP(head(r)))) {
      return xalT18ExprDispatch(hd, args, len_2, vt, tsigs, tenv, propCtx, expectedK, null);
    } else {
      return null;
    }
  } else if (al_eq(hd, sym("and"))) {
    if ((len_2 === 0n)) {
      return cons(sym("bool"), "true");
    } else if ((len_2 === 1n)) {
      const r = xalTypedExpr(head(args), vt, tsigs, tenv, null, sym("bool"));
      if (al_truthy(xalBoolishP(r))) {
        return r;
      } else {
        return null;
      }
    } else if (al_truthy(xalExprHasTsigsCallP(tail(args), tsigs))) {
      return xalTypedAndDep(args, vt, tsigs, tenv);
    } else {
      const ro = xalTypedBoolOperands(args, vt, tsigs, tenv, null, null);
      if ((head(ro) === null)) {
        return null;
      } else {
        return cons(
          xalAndorKind(sym("and"), al_at(tail(ro), 0n)),
          xalFoldInfix("&&", tail(al_at(tail(ro), 1n)), head(al_at(tail(ro), 1n)))
        );
      }
    }
  } else if (al_eq(hd, sym("or"))) {
    if ((len_2 === 0n)) {
      return cons(sym("bool"), "false");
    } else if ((len_2 === 1n)) {
      const r = xalTypedExpr(head(args), vt, tsigs, tenv, null, sym("bool"));
      if (al_truthy(xalBoolishP(r))) {
        return r;
      } else {
        return null;
      }
    } else if (al_truthy(xalExprHasTsigsCallP(tail(args), tsigs))) {
      return xalTypedOrDep(args, vt, tsigs, tenv);
    } else {
      const ro = xalTypedBoolOperands(args, vt, tsigs, tenv, null, null);
      if ((head(ro) === null)) {
        return null;
      } else {
        return cons(
          xalAndorKind(sym("or"), al_at(tail(ro), 0n)),
          xalFoldInfix("||", tail(al_at(tail(ro), 1n)), head(al_at(tail(ro), 1n)))
        );
      }
    }
  } else if ((al_eq(hd, sym("if")) && (len_2 === 3n))) {
    const condE = nth(0n, args);
    const ov = xalOptIfVar(condE, vt);
    if ((!(ov === null))) {
      const v = al_at(ov, 0n);
      const ik = al_at(ov, 1n);
      const nullThen = al_at(ov, 2n);
      const lv = xalLeanVar(v);
      const eNone = (al_truthy(nullThen) ? nth(1n, args) : nth(2n, args));
      const eSome = (al_truthy(nullThen) ? nth(2n, args) : nth(1n, args));
      const vtSome = mapPut(vt, v, ik);
      const rn0 = xalTypedExpr(eNone, vt, tsigs, tenv, null, expectedK);
      const expS = ((!(expectedK === null)) ? expectedK : ((rn0 === null) ? null : head(rn0)));
      const rs = xalTypedExpr(eSome, vtSome, tsigs, tenv, null, expS);
      const rn = (
        ((rn0 === null) && (!(rs === null)) && (expectedK === null))
          ? xalTypedExpr(eNone, vt, tsigs, tenv, null, head(rs))
          : rn0
      );
      if (((!(rn === null)) && (!(rs === null)) && (!(xalKindJoin(head(rn), head(rs)) === null)))) {
        return cons(
          xalKindJoin(head(rn), head(rs)),
          ("(match " + lv + " with | none => " + tail(rn) + " | some " + lv + " => " + tail(rs) + ")")
        );
      } else {
        return null;
      }
    } else {
      const rc = xalTypedExpr(condE, vt, tsigs, tenv, true, sym("bool"));
      const vtT = xalVtAddNzFromPred(condE, vt);
      const vtF = xalVtAddNzFromPred([sym("not"), condE], vt);
      const rt0 = xalTypedExpr(nth(1n, args), vtT, tsigs, tenv, null, expectedK);
      const expB = ((!(expectedK === null)) ? expectedK : ((rt0 === null) ? null : head(rt0)));
      const rf = xalTypedExpr(nth(2n, args), vtF, tsigs, tenv, null, expB);
      const rt = (
        ((rt0 === null) && (!(rf === null)) && (expectedK === null))
          ? xalTypedExpr(nth(1n, args), vtT, tsigs, tenv, null, head(rf))
          : rt0
      );
      if (((!(rc === null)) &&
        (!(rt === null)) &&
        (!(rf === null)) &&
        al_truthy(xalBoolishP(rc)) &&
        (!(xalKindJoin(head(rt), head(rf)) === null)))) {
        return cons(
          xalKindJoin(head(rt), head(rf)),
          ("(if _h : " + tail(rc) + " then " + tail(rt) + " else " + tail(rf) + ")")
        );
      } else {
        return null;
      }
    }
  } else if ((al_eq(hd, sym("progn")) || al_eq(hd, sym("with-arena")))) {
    return xalTypedProgn(args, vt, tsigs, tenv, expectedK);
  } else if (al_eq(hd, sym("cond"))) {
    return xalTypedCond(args, vt, tsigs, tenv, expectedK);
  } else if ((al_eq(hd, sym("case")) && (len_2 >= 2n))) {
    return xalTypedCase(head(args), tail(args), vt, tsigs, tenv, expectedK);
  } else if ((al_eq(hd, sym("match")) && (len_2 >= 2n))) {
    return xalTypedMatch(head(args), tail(args), vt, tsigs, tenv, expectedK);
  } else if (((al_eq(hd, sym("let")) || al_eq(hd, sym("par-let")) || al_eq(hd, sym("let*"))) &&
    (len_2 >= 2n) &&
    al_truthy(xalProperListP(head(args))))) {
    const seqP = al_eq(hd, sym("let*"));
    return xalLetOkNil(
      (info(xalTypedLetBinds(head(args), vt, tsigs, tenv, seqP, null, null, vt)))(),
      (() => {
        const pnames = al_at(info, 0n);
        const vstrs = al_at(info, 1n);
        const vt2 = al_at(info, 2n);
        const rbody = xalTypedProgn(tail(args), vt2, tsigs, tenv, expectedK);
        if ((rbody === null)) {
          return null;
        } else if ((al_truthy(seqP) || (pnames === null) || (tail(pnames) === null))) {
          return cons(head(rbody), xalTypedLetStarEmit(pnames, vstrs, tail(rbody)));
        } else {
          return cons(head(rbody), xalEmitParLetTemps(pnames, vstrs, tail(rbody), 0n, null));
        }
      })()
    );
  } else {
    return xalTypedExprCall(hd, args, len_2, vt, tsigs, tenv, propCtx, expectedK, vmap, sop, smap, dmap);
  }
}

/** Resolve a constructor, structure operation, declared function signature, or Wave-T18 container/record op. */
// local
function xalTypedExprCall(hd: unknown, args: unknown, len_2: unknown, vt: unknown, tsigs: unknown, tenv: unknown, propCtx: unknown, expectedK: unknown, vmap: unknown, sop: unknown, smap: unknown, dmap: unknown): unknown {
  if (((!(vmap === null)) && vmap.has(hd))) {
    return xalTypedExprAdt(hd, args, len_2, vt, tsigs, tenv, expectedK, vmap, smap, dmap);
  } else if (((!(sop === null)) && sop.has(hd))) {
    return xalTypedExprStruct(hd, args, len_2, vt, tsigs, tenv, expectedK, sop, smap, dmap);
  } else if (((!vt.has(hd)) && (!(xalT21aPredNt(hd, smap) === null)))) {
    return xalT21aTypedPred(xalT21aPredNt(hd, smap), args, vt, tsigs, tenv);
  } else if (tsigs.has(hd)) {
    const sig = (tsigs.get(hd) ?? null);
    const rk = al_at(sig, 0n);
    const pks = al_at(sig, 1n);
    const pvlens = al_at(sig, 2n);
    if ((!(al_truthy(xalCallVlensOkP(args, pvlens, vt, tsigs))))) {
      return null;
    } else {
      return xalLetOkNil(
        (ra(xalTypedCallArgs(args, pks, vt, tsigs, tenv, null)))(),
        (() => {
          const cname = (xalLeanIdent(hd) + "_typed");
          const astrs = ra;
          return cons(rk, ((astrs === null) ? cname : ("(" + cname + " " + xalJoin(astrs, " ") + ")")));
        })()
      );
    }
  } else {
    return xalT18ExprDispatch(hd, args, len_2, vt, tsigs, tenv, propCtx, expectedK, null);
  }
}

/** Core native typed translator lowering scalars, structs, ADTs, typed vectors, and control flow to Lean terms. */
export function xalTypedExprCore(expr: unknown, vt: unknown, tsigs: unknown, tenv: unknown, propCtx: unknown, expectedK: unknown): unknown {
  if (numberp(expr)) {
    return cons(sym("int"), xalLeanInt(expr));
  } else if (al_eq(expr, true)) {
    return cons(sym("bool"), "true");
  } else if ((expr === null)) {
    if (al_truthy(xalOptKindP(expectedK))) {
      return cons(expectedK, ("(none : " + xalKindLeanType(expectedK) + ")"));
    } else if ((pairp(expectedK) && al_eq(head(expectedK), sym("rlist")))) {
      return cons(expectedK, "AVal.nil");
    } else {
      return cons(sym("bool"), "false");
    }
  } else if (stringp(expr)) {
    return cons(sym("str"), xalLeanBytes(expr));
  } else if ((!(xalT12SymlitName(expr) === null))) {
    return cons(xalT12SymsetKind(expr), ("(AVal.sym " + xalLeanStr(xalT12SymlitName(expr)) + ")"));
  } else if (symbolp(expr)) {
    const k = (vt.get(expr) ?? null);
    if ((!(k === null))) {
      return cons(k, xalLeanVar(expr));
    } else {
      const vmap = xalTenvVmap(tenv);
      if (((!(vmap === null)) && vmap.has(expr) && (al_at((vmap.get(expr) ?? null), 2n) === null))) {
        const vi = (vmap.get(expr) ?? null);
        const tname = al_at(vi, 0n);
        const vname = al_at(vi, 1n);
        const tps = al_at(vi, 4n);
        const cname = (xalLeanTypeIdent(tname) + "." + xalLeanVariantIdent(vname));
        if ((tps === null)) {
          return cons([sym("data"), tname, null], cname);
        } else if ((pairp(expectedK) &&
          al_truthy(xalnTagP(expectedK, sym("data"))) &&
          al_eq(head(tail(expectedK)), tname))) {
          return cons(expectedK, ("(" + cname + " : " + xalKindLeanType(expectedK) + ")"));
        } else {
          return null;
        }
      } else {
        return null;
      }
    }
  } else if ((!pairp(expr))) {
    return null;
  } else if ((!symbolp(head(expr)))) {
    return null;
  } else if ((!al_truthy(xalProperListP(expr)))) {
    return null;
  } else {
    const hd = head(expr);
    const args = tail(expr);
    const len_2 = xalProperListLen(args);
    const aop = xalTypedArithOp(hd);
    const fxop = xalFxBinIntFn(hd);
    const cop = xalTypedCmpOp(hd);
    const fxOk = al_bool((!((vt.get(19n) ?? null) === null)));
    const vt_2 = (al_truthy(fxOk) ? mapDel(vt, 19n) : vt);
    const vmap = xalTenvVmap(tenv);
    const sop = xalTenvSop(tenv);
    const smap = xalTenvSmap(tenv);
    const dmap = xalTenvDmap(tenv);
    if ((!(aop === null))) {
      if ((al_equal(aop, "Int.fdiv") || al_equal(aop, "Int.fmod"))) {
        if (((!(len_2 === 2n)) || (!(al_truthy(xalDivDivisorSafeP(nth(1n, args), vt_2, null)))))) {
          return null;
        } else {
          return xalLetOkNil(
            (ir(xalIntArgsTyped(args, vt_2, tsigs, tenv, null, null)))(),
            cons(xalIntArithKind(head(ir)), xalIntArithTerm(aop, head(ir), tail(ir)))
          );
        }
      } else if ((len_2 === 0n)) {
        if (al_equal(aop, "+")) {
          return cons(sym("int"), "0");
        } else if (al_equal(aop, "*")) {
          return cons(sym("int"), "1");
        } else {
          return null;
        }
      } else if ((len_2 === 1n)) {
        const r = xalTypedExpr(head(args), vt_2, tsigs, tenv, null, sym("int"));
        if (((r === null) || (!(al_truthy(xalnTagP(r, sym("int"))) || al_truthy(xalUtdIntP(head(r))))))) {
          return null;
        } else if (al_equal(aop, "-")) {
          return cons(sym("int"), ("(0 - " + tail(r) + ")"));
        } else {
          return r;
        }
      } else {
        return xalLetOkNil(
          (ir(xalIntArgsTyped(args, vt_2, tsigs, tenv, null, null)))(),
          cons(xalIntArithKind(head(ir)), xalIntArithTerm(aop, head(ir), tail(ir)))
        );
      }
    } else if ((!(fxop === null))) {
      if (((!al_truthy(fxOk)) && (!(al_truthy(xalFix61ExprListP(args, vt_2)))))) {
        return null;
      } else {
        const vtFx = mapPut(vt_2, 19n, true);
        if ((al_eq(hd, sym("fx-")) && (len_2 === 1n))) {
          const r = xalTypedExpr(head(args), vtFx, tsigs, tenv, null, sym("int"));
          if (((r === null) || (!(al_truthy(xalnTagP(r, sym("int"))))))) {
            return null;
          } else {
            return cons(sym("int"), ("(aFxSubInt 0 " + tail(r) + ")"));
          }
        } else if (((al_eq(hd, sym("fx+")) || al_eq(hd, sym("fx*"))) && (len_2 === 1n))) {
          const r = xalTypedExpr(head(args), vtFx, tsigs, tenv, null, sym("int"));
          if (((r === null) || (!(al_truthy(xalnTagP(r, sym("int"))))))) {
            return null;
          } else {
            return cons(sym("int"), ("(aFxWrap " + tail(r) + ")"));
          }
        } else if (al_truthy(xalFxDivOpP(hd))) {
          if (((!(len_2 === 2n)) || (!(al_truthy(xalDivDivisorSafeP(nth(1n, args), vt_2, true)))))) {
            return null;
          } else {
            return xalLetOkNil(
              (rs(xalTypedExprList(args, vtFx, tsigs, tenv, sym("int"), null)))(),
              cons(sym("int"), xalFoldLeft(fxop, tail(rs), head(rs)))
            );
          }
        } else if (al_truthy((al_truthy(xalIntBinOnlyOpP(hd)) ? al_bool((len_2 === 2n)) : al_bool((len_2 >= 2n))))) {
          return xalLetOkNil(
            (rs(xalTypedExprList(args, vtFx, tsigs, tenv, sym("int"), null)))(),
            cons(sym("int"), xalFoldLeft(fxop, tail(rs), head(rs)))
          );
        } else {
          return null;
        }
      }
    } else if ((!(cop === null))) {
      if (((!(len_2 === 2n)) ||
        (al_truthy(xalFxCmpOpP(hd)) && (!(al_truthy(xalFix61ExprListP(args, vt_2))))))) {
        return null;
      } else {
        const r0 = xalTypedExpr(nth(0n, args), vt_2, tsigs, tenv, null, null);
        const r1 = xalTypedExpr(nth(1n, args), vt_2, tsigs, tenv, null, null);
        if (((!(r0 === null)) &&
          (!(r1 === null)) &&
          (al_truthy(xalIntOperandPairOkP(head(r0), head(r1), xalFxCmpOpP(hd))) ||
            (al_equal(head(r0), head(r1)) && al_truthy(xalT21aNtCmpKindP(hd, head(r0), tenv)))))) {
          const isFx = xalFxCmpOpP(hd);
          const s0 = (al_truthy(isFx) ? ("(aFxWrap " + tail(r0) + ")") : xalT21aNtCmpTerm(head(r0), tail(r0), tenv));
          const s1 = (al_truthy(isFx) ? ("(aFxWrap " + tail(r1) + ")") : xalT21aNtCmpTerm(head(r1), tail(r1), tenv));
          const cmp = (s0 + " " + cop + " " + s1);
          return cons(sym("bool"), (al_truthy(propCtx) ? cmp : ("(decide (" + cmp + "))")));
        } else {
          return null;
        }
      }
    } else if ((al_eq(hd, sym("eq")) || al_eq(hd, sym("equal")))) {
      if ((!(len_2 === 2n))) {
        return null;
      } else {
        const r0a = xalTypedExpr(nth(0n, args), vt_2, tsigs, tenv, null, null);
        const r1 = (
          (!(r0a === null))
            ? xalTypedExpr(nth(1n, args), vt_2, tsigs, tenv, null, head(r0a))
            : xalTypedExpr(nth(1n, args), vt_2, tsigs, tenv, null, null)
        );
        const r0 = (
          ((r0a === null) && (!(r1 === null)))
            ? xalTypedExpr(nth(0n, args), vt_2, tsigs, tenv, null, head(r1))
            : r0a
        );
        if (((!(r0 === null)) &&
          (!(r1 === null)) &&
          (al_truthy(xalT12SymCmpOkP(head(r0), head(r1))) ||
            (al_equal(head(r0), head(r1)) && al_truthy(xalComparisonKindP(hd, head(r0), tenv)))))) {
          const cmp = (xalT21aNtCmpTerm(head(r0), tail(r0), tenv) + " = " + xalT21aNtCmpTerm(head(r1), tail(r1), tenv));
          return cons(sym("bool"), (al_truthy(propCtx) ? cmp : ("(decide (" + cmp + "))")));
        } else {
          return null;
        }
      }
    } else if (al_eq(hd, sym("not"))) {
      if ((!(len_2 === 1n))) {
        return null;
      } else {
        const r = xalTypedExpr(head(args), vt_2, tsigs, tenv, null, sym("bool"));
        if (al_truthy(xalBoolishP(r))) {
          return cons(sym("bool"), ("(!" + tail(r) + ")"));
        } else {
          return null;
        }
      }
    } else {
      return xalTypedExprI64Vectors(hd, args, len_2, vt_2, tsigs, tenv, propCtx, expectedK, vmap, sop, smap, dmap);
    }
  }
}

