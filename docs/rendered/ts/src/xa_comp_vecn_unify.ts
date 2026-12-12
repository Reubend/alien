// [Alien pure view (ts) | 89 fns, 0 structs | 0 effectful]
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
function al_idx(i: any): number { // integer index (BigInt) -> JS Number for array/string access; a float index is an error as in Alien
  if (typeof i !== "bigint") throw new TypeError("index must be an integer");
  return Number(i);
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

/**
 * Expands a length slot under `subst` into a bounded work form `(list c0 terms)`
 * for solving and canonicalization; returns `nil` on budget overflow or unknown `nil`.
 */
export function xaVluSubstWork(slot: unknown, subst: unknown): unknown {
  return xaVluSubstWorkN(slot, subst, 16n);
}

/** Depth-bounded worker of `xa-vlu-subst-work` following flexible variable chains safely. */
export function xaVluSubstWorkN(slot: unknown, subst: unknown, depth: unknown): unknown {
  if (((slot === null) || (depth <= 0n))) {
    return null;
  } else if (al_truthy(xaVecnIntLitP(slot))) {
    if (al_truthy(xaVlinInBoundP(slot, 1073741824n))) {
      return [slot, null];
    } else {
      return null;
    }
  } else if (al_truthy(xaVecnLenRigidP(slot))) {
    return [0n, [cons(slot, 1n)]];
  } else if (al_truthy(xaVecnLenVarP(slot))) {
    const d = xaGtypDeref(slot, subst);
    if ((d === null)) {
      return null;
    } else if (al_truthy(xaVecnLenVarP(d))) {
      return [0n, [cons(d, 1n)]];
    } else {
      return xaVluSubstWorkN(d, subst, (depth - 1n));
    }
  } else if (al_truthy(xaVlinP(slot))) {
    const c0 = nth(1n, slot);
    if (al_truthy(xaVlinInBoundP(c0, 1073741824n))) {
      return xaVluSubstTerms(nth(2n, slot), subst, (depth - 1n), [c0, null]);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Accumulates substituted linear terms into a work form using intermediate work arithmetic. */
export function xaVluSubstTerms(ts: unknown, subst: unknown, depth: unknown, acc: unknown): unknown {
  if ((acc === null)) {
    return null;
  } else if ((ts === null)) {
    return acc;
  } else {
    const it = head(ts);
    const vw = xaVluSubstWorkN(head(it), subst, depth);
    const sw = xaVlinWorkScale(vw, tail(it));
    return xaVluSubstTerms(tail(ts), subst, depth, xaVlinWorkAdd(acc, sw));
  }
}

/**
 * Dereferences any canonical length slot under `subst`, folding bound variables inside `"lin"`
 * and returning `nil` if a length variable resolved to `any` or overflowed the canonical bound.
 */
export function xaVluDerefLen(l: unknown, subst: unknown): unknown {
  if (al_truthy(xaVecnIntLitP(l))) {
    return l;
  } else if (al_truthy(xaVecnLenRigidP(l))) {
    return l;
  } else if (al_truthy(xaVecnLenVarP(l))) {
    const d = xaGtypDeref(l, subst);
    if ((d === null)) {
      return null;
    } else if (al_truthy(xaVlinP(d))) {
      return xaVlinWorkSlot(xaVluSubstWork(d, subst));
    } else {
      return d;
    }
  } else if (al_truthy(xaVlinP(l))) {
    return xaVlinWorkSlot(xaVluSubstWork(l, subst));
  } else {
    return l;
  }
}

/** Refreshes every variable inside a `"lin"` slot via `tmap` and `uvmap`, returning `(slot uvmap gid)`. */
export function xaVluFreshLen(l: unknown, tmap: unknown, uvmap: unknown, gid: unknown): unknown {
  return xaVluFreshTerms(nth(2n, l), tmap, uvmap, gid, [nth(1n, l), null]);
}

/** Worker of `xa-vlu-fresh-len` threading `uvmap`, `gid`, and the accumulated work form. */
export function xaVluFreshTerms(ts: unknown, tmap: unknown, uvmap: unknown, gid: unknown, wacc: unknown): unknown {
  if ((wacc === null)) {
    return [null, uvmap, gid];
  } else if ((ts === null)) {
    return [xaVlinWorkSlot(wacc), uvmap, gid];
  } else {
    const it = head(ts);
    const fr = xaVecnFreshLen(head(it), tmap, uvmap, gid);
    const fw = xaVlinParts(nth(0n, fr));
    const sw = xaVlinWorkScale(fw, tail(it));
    return xaVluFreshTerms(tail(ts), tmap, nth(1n, fr), nth(2n, fr), xaVlinWorkAdd(wacc, sw));
  }
}

/** Instantiates lambda-local length UVs (`uid >= min_gid`) inside an atomic or compound length slot. */
export function xaVluInstPolyLen(l: unknown, minGid: unknown, uvmap: unknown, gid: unknown): unknown {
  if ((al_truthy(xaVecnLenVarP(l)) && (nth(1n, l) >= minGid))) {
    const uk = al_str(nth(1n, l));
    const uh = xaAvlGet(uk, uvmap);
    if ((!(uh === null))) {
      return [tail(uh), uvmap, gid];
    } else {
      const nv = ["uv", gid];
      return [nv, xaAvlPut(uk, nv, uvmap), (gid + 1n)];
    }
  } else if (al_truthy(xaVlinP(l))) {
    return xaVluInstPolyTerms(nth(2n, l), minGid, uvmap, gid, [nth(1n, l), null]);
  } else {
    return [l, uvmap, gid];
  }
}

/** Worker of `xa-vlu-inst-poly-len` over `"lin"` coefficient terms. */
export function xaVluInstPolyTerms(ts: unknown, minGid: unknown, uvmap: unknown, gid: unknown, wacc: unknown): unknown {
  if ((wacc === null)) {
    return [null, uvmap, gid];
  } else if ((ts === null)) {
    return [xaVlinWorkSlot(wacc), uvmap, gid];
  } else {
    const it = head(ts);
    const ir = xaVluInstPolyLen(head(it), minGid, uvmap, gid);
    const sw = xaVlinWorkScale(xaVlinParts(nth(0n, ir)), tail(it));
    return xaVluInstPolyTerms(tail(ts), minGid, nth(1n, ir), nth(2n, ir), xaVlinWorkAdd(wacc, sw));
  }
}

/** Tests whether a length slot contains any unbound flexible variable with `uid >= min_gid`. */
export function xaVluLenHasUvGeP(l: unknown, minGid: unknown, subst: unknown): unknown {
  const d = xaVluDerefLen(l, subst);
  if (al_truthy(xaVecnLenVarP(d))) {
    return al_bool((nth(1n, d) >= minGid));
  } else if (al_truthy(xaVlinP(d))) {
    return xaVluTermsUvGeP(nth(2n, d), minGid);
  } else {
    return null;
  }
}

/** Worker of `xa-vlu-len-has-uv-ge-p` scanning canonical `"lin"` terms. */
export function xaVluTermsUvGeP(ts: unknown, minGid: unknown): unknown {
  if ((ts === null)) {
    return null;
  } else if ((al_truthy(xaVecnLenVarP(head(head(ts)))) && (nth(1n, head(head(ts))) >= minGid))) {
    return true;
  } else {
    return xaVluTermsUvGeP(tail(ts), minGid);
  }
}

/** Tests whether a length slot mentions any flexible variable whose id string is in `uvset`. */
export function xaVluLenHasUvInP(l: unknown, uvset: unknown): unknown {
  if ((uvset === null)) {
    return null;
  } else if (al_truthy(xaVecnLenVarP(l))) {
    return al_bool((!(xaSbHasP(al_str(nth(1n, l)), uvset) === null)));
  } else if (al_truthy(xaVlinP(l))) {
    return xaVluTermsUvInP(nth(2n, l), uvset);
  } else {
    return null;
  }
}

/** Worker of `xa-vlu-len-has-uv-in-p` scanning `"lin"` terms. */
export function xaVluTermsUvInP(ts: unknown, uvset: unknown): unknown {
  if ((ts === null)) {
    return null;
  } else if ((al_truthy(xaVecnLenVarP(head(head(ts)))) &&
    (!(xaSbHasP(al_str(nth(1n, head(head(ts)))), uvset) === null)))) {
    return true;
  } else {
    return xaVluTermsUvInP(tail(ts), uvset);
  }
}

/** Pushes every variable term of a `"lin"` alist onto an explicit traversal stack. */
export function xaVluPushVars(ts: unknown, rem: unknown): unknown {
  if ((ts === null)) {
    return rem;
  } else {
    return xaVluPushVars(tail(ts), cons(head(head(ts)), rem));
  }
}

/** Records `uv-key -> param-name` entries from a call's `tmap` for C4/C5/C6 diagnostic spelling. */
export function xaVluTmapNames(tmap: unknown, acc: unknown): unknown {
  if ((tmap === null)) {
    return acc;
  } else {
    return xaVluTmapNamesLoop(mapKeys(tmap), tmap, acc);
  }
}

/** Worker of `xa-vlu-tmap-names` iterating over `tmap` keys. */
export function xaVluTmapNamesLoop(ks: unknown, tmap: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const nm = head(ks);
    const v = (tmap.get(nm) ?? null);
    return xaVluTmapNamesLoop(tail(ks), tmap, (al_truthy(xaVecnLenVarP(v)) ? xaAvlPut(xaGtypUvKey(nth(1n, v)), xaGtypLrPlain(nm), acc) : acc));
  }
}

/** Merges `tmap` length display names into `subst`'s `" ?vlnames"` map when `tmap` is non-empty. */
export function xaVluNoteTmapNames(tmap: unknown, subst: unknown): unknown {
  if ((tmap === null)) {
    return subst;
  } else {
    const nm = xaVluTmapNames(tmap, ((subst === null) ? null : (subst.get(" ?vlnames") ?? null)));
    if ((nm === null)) {
      return subst;
    } else {
      return xaAvlPut(" ?vlnames", nm, subst);
    }
  }
}

/** Looks up the diagnostic display name of a flexible variable, falling back to `"_"`. */
export function xaVluUvDispName(u: unknown, names: unknown): unknown {
  const hit = ((names === null) ? null : xaAvlGet(xaGtypUvKey(nth(1n, u)), names));
  if ((!(hit === null))) {
    return tail(hit);
  } else {
    return "_";
  }
}

/** Replaces flexible variables inside a `"lin"` term list with their display strings for printing. */
export function xaVluMapDispTerms(ts: unknown, names: unknown, acc: unknown): unknown {
  if ((ts === null)) {
    return reverse(acc);
  } else {
    const it = head(ts);
    const v = head(it);
    const nv = (al_truthy(xaVecnLenVarP(v)) ? xaVluUvDispName(v, names) : (al_truthy(xaVecnLenRigidP(v)) ? nth(1n, v) : v));
    return xaVluMapDispTerms(tail(ts), names, cons(cons(nv, tail(it)), acc));
  }
}

/** Formats a canonical length slot for user diagnostics, preserving signed ints and named variables. */
export function xaVluFmtSlot(slot: unknown, names: unknown): unknown {
  if ((slot === null)) {
    return "_";
  } else if (al_truthy(xaVecnIntLitP(slot))) {
    return al_str(slot);
  } else if (al_truthy(xaVecnLenRigidP(slot))) {
    return nth(1n, slot);
  } else if (al_truthy(xaVecnLenVarP(slot))) {
    return xaVluUvDispName(slot, names);
  } else if (al_truthy(xaVlinP(slot))) {
    const mapped = xaVluMapDispTerms(nth(2n, slot), names, null);
    return xaVlinFmtUser(["lin", nth(1n, slot), mapped]);
  } else {
    return al_str(slot);
  }
}

/**
 * Formats a length slot after dereferencing under `subst`, keeping `_` for unbound flexible vars
 * to preserve Wave-T12 argument diagnostics while printing `"lin"` slots in user-facing form.
 */
export function xaVluFmtLen(l: unknown, subst: unknown): unknown {
  return xaVluFmtSlot(xaVluDerefLen(l, subst), null);
}

/** Tests whether a generic type term contains any `"vn"` length-indexed vector (bounded explicit stack). */
export function xaVluTypeHasVnP(tp: unknown, subst: unknown): unknown {
  return xaVluHasVnLoop([tp], subst, 0n);
}

/** Worker of `xa-vlu-type-has-vn-p` walking compound generic type constructors. */
export function xaVluHasVnLoop(stk: unknown, subst: unknown, n: unknown): unknown {
  if (((stk === null) || (n > 256n))) {
    return null;
  } else {
    const t0 = xaGtypDeref(head(stk), subst);
    const rem = tail(stk);
    const n1 = (n + 1n);
    if ((!pairp(t0))) {
      return xaVluHasVnLoop(rem, subst, n1);
    } else if (al_equal(head(t0), "vn")) {
      return true;
    } else if ((al_equal(head(t0), "g") || al_equal(head(t0), "m"))) {
      return xaVluHasVnLoop(xaRevPrepend(nth(2n, t0), rem), subst, n1);
    } else if (al_equal(head(t0), "fn")) {
      return xaVluHasVnLoop(cons(nth(2n, t0), xaRevPrepend(nth(1n, t0), rem)), subst, n1);
    } else if ((al_equal(head(t0), "or") || al_equal(head(t0), "values"))) {
      return xaVluHasVnLoop(xaRevPrepend(nth(1n, t0), rem), subst, n1);
    } else if (al_equal(head(t0), "?")) {
      return xaVluHasVnLoop(cons(nth(1n, t0), rem), subst, n1);
    } else if (al_equal(head(t0), "u")) {
      return xaVluHasVnLoop(cons(nth(1n, t0), cons(nth(2n, t0), rem)), subst, n1);
    } else {
      return xaVluHasVnLoop(rem, subst, n1);
    }
  }
}

/**
 * Widens any `"vn"` in a call result `r0` whose length still mentions an unbound UV from `terms`,
 * so an expected return type at the caller can never bind or invent a callee length variable.
 */
export function xaVluWidenCallRet(r0: unknown, terms: unknown): unknown {
  if ((!pairp(r0))) {
    return r0;
  } else {
    const uvset = xaGtypCollectUvsLoop(terms, null);
    if ((uvset === null)) {
      return r0;
    } else {
      return xaVluWidenVnEval(r0, uvset, null);
    }
  }
}

/** Explicit-stack walker widening only `"vn"` slots whose length contains a UV in `uvset`. */
export function xaVluWidenVnEval(t0: unknown, uvset: unknown, kstk: unknown): unknown {
  if ((!pairp(t0))) {
    return xaVluWidenVnCont(t0, uvset, kstk);
  } else if (al_equal(head(t0), "vn")) {
    const len0 = (al_truthy(xaVluLenHasUvInP(nth(3n, t0), uvset)) ? null : nth(3n, t0));
    return xaVluWidenVnEval(nth(2n, t0), uvset, cons([10n, nth(1n, t0), len0, xaNthSafe(4n, t0)], kstk));
  } else if ((al_equal(head(t0), "g") || al_equal(head(t0), "m"))) {
    const as = nth(2n, t0);
    if ((as === null)) {
      return xaVluWidenVnCont(t0, uvset, kstk);
    } else {
      return xaVluWidenVnEval(head(as), uvset, cons([0n, head(t0), nth(1n, t0), null, tail(as)], kstk));
    }
  } else if (al_equal(head(t0), "fn")) {
    const ps = nth(1n, t0);
    const rt = nth(2n, t0);
    const ef = xaGtypFnEff(t0);
    if ((ps === null)) {
      return xaVluWidenVnEval(rt, uvset, cons([2n, null, ef], kstk));
    } else {
      return xaVluWidenVnEval(head(ps), uvset, cons([1n, null, tail(ps), rt, ef], kstk));
    }
  } else if (al_equal(head(t0), "values")) {
    const ts = nth(1n, t0);
    if ((ts === null)) {
      return xaVluWidenVnCont(t0, uvset, kstk);
    } else {
      return xaVluWidenVnEval(head(ts), uvset, cons([5n, null, tail(ts), xaNthSafe(2n, t0)], kstk));
    }
  } else if (al_equal(head(t0), "?")) {
    return xaVluWidenVnEval(nth(1n, t0), uvset, cons([6n], kstk));
  } else if (al_truthy(xaGtypOrP(t0))) {
    const ms = nth(1n, t0);
    return xaVluWidenVnEval(head(ms), uvset, cons([9n, null, tail(ms), xaNthSafe(2n, t0)], kstk));
  } else if (al_equal(head(t0), "u")) {
    return xaVluWidenVnEval(nth(1n, t0), uvset, cons([3n, nth(2n, t0)], kstk));
  } else {
    return xaVluWidenVnCont(t0, uvset, kstk);
  }
}

/** Continuation dispatcher for `xa-vlu-widen-vn-eval`. */
export function xaVluWidenVnCont(val: unknown, uvset: unknown, kstk: unknown): unknown {
  if ((kstk === null)) {
    return val;
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const kind = head(fr);
    if (al_equal(kind, 0n)) {
      const ndone = cons(val, nth(3n, fr));
      const rest = nth(4n, fr);
      if ((rest === null)) {
        return xaVluWidenVnCont([nth(1n, fr), nth(2n, fr), reverse(ndone)], uvset, rem);
      } else {
        return xaVluWidenVnEval(head(rest), uvset, cons([0n, nth(1n, fr), nth(2n, fr), ndone, tail(rest)], rem));
      }
    } else if (al_equal(kind, 1n)) {
      const ndone = cons(val, nth(1n, fr));
      const rest = nth(2n, fr);
      if ((rest === null)) {
        return xaVluWidenVnEval(nth(3n, fr), uvset, cons([2n, reverse(ndone), nth(4n, fr)], rem));
      } else {
        return xaVluWidenVnEval(head(rest), uvset, cons([1n, ndone, tail(rest), nth(3n, fr), nth(4n, fr)], rem));
      }
    } else if (al_equal(kind, 2n)) {
      return xaVluWidenVnCont(xaGtypMkFn(nth(1n, fr), val, nth(2n, fr)), uvset, rem);
    } else if (al_equal(kind, 3n)) {
      return xaVluWidenVnEval(nth(1n, fr), uvset, cons([4n, val], rem));
    } else if (al_equal(kind, 4n)) {
      return xaVluWidenVnCont(["u", nth(1n, fr), val], uvset, rem);
    } else if (al_equal(kind, 5n)) {
      const ndone = cons(val, nth(1n, fr));
      const rest = nth(2n, fr);
      const expl = nth(3n, fr);
      if ((rest === null)) {
        return xaVluWidenVnCont((al_truthy(expl) ? ["values", reverse(ndone), true] : ["values", reverse(ndone)]), uvset, rem);
      } else {
        return xaVluWidenVnEval(head(rest), uvset, cons([5n, ndone, tail(rest), expl], rem));
      }
    } else if (al_equal(kind, 9n)) {
      const ndone = cons(val, nth(1n, fr));
      const rest = nth(2n, fr);
      const inf = nth(3n, fr);
      if ((rest === null)) {
        return xaVluWidenVnCont(xaGtypMkOrK(reverse(ndone), inf), uvset, rem);
      } else {
        return xaVluWidenVnEval(head(rest), uvset, cons([9n, ndone, tail(rest), inf], rem));
      }
    } else if (al_equal(kind, 10n)) {
      return xaVluWidenVnCont((
        (nth(2n, fr) === null)
          ? (al_equal(nth(1n, fr), "vec") ? ["g", "vec", [val]] : nth(1n, fr))
          : xaGtypMkVnK(nth(1n, fr), val, nth(2n, fr), nth(3n, fr))
      ), uvset, rem);
    } else {
      return xaVluWidenVnCont(xaGtypMkOpt(val), uvset, rem);
    }
  }
}

/** Returns the list of non-negativity length facts established by the enclosing function's entry guards. */
export function xaVluFacts(subst: unknown): unknown {
  if ((subst === null)) {
    return null;
  } else {
    return (subst.get(" ?vlfacts") ?? null);
  }
}

/** Adds `l` to `acc` only when it is a compound length whose non-negativity is not already syntactic. */
export function xaVluAddFact(l: unknown, acc: unknown): unknown {
  if ((al_truthy(xaVlinP(l)) && (xaVlinNonnegSynP(l) === null))) {
    return cons(l, acc);
  } else {
    return acc;
  }
}

/** Collects guaranteed non-negativity facts from top-level non-nullable `"vn"` parameter types. */
export function xaVluParamFacts(pts: unknown, acc: unknown): unknown {
  if ((pts === null)) {
    return acc;
  } else {
    const p = head(pts);
    return xaVluParamFacts(tail(pts), (al_truthy(xaGtypVnP(p)) ? xaVluAddFact(nth(3n, p), acc) : acc));
  }
}

/** Collects guaranteed non-negativity facts from a function's return type (guarded at entry). */
export function xaVluRetFacts(ret: unknown, acc: unknown): unknown {
  if (al_truthy(xaGtypVnP(ret))) {
    return xaVluAddFact(nth(3n, ret), acc);
  } else if ((pairp(ret) && al_equal(head(ret), "?"))) {
    return xaVluRetFacts(nth(1n, ret), acc);
  } else if (al_truthy(xaGtypOrP(ret))) {
    return xaVluRetOrFacts(nth(1n, ret), acc);
  } else {
    return acc;
  }
}

/** Collects guaranteed non-negativity facts from every `"vn"` member of a union return type. */
export function xaVluRetOrFacts(ms: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return acc;
  } else {
    return xaVluRetOrFacts(tail(ms), xaVluRetFacts(head(ms), acc));
  }
}

/** Attaches the enclosing definition's entry-guarded length facts to `dyn` under `" ?vlfacts"`. */
export function xaVluWithFacts(dyn: unknown, ptypes: unknown, ret: unknown): unknown {
  const fs = xaVluRetFacts(ret, xaVluParamFacts(ptypes, null));
  if ((fs === null)) {
    return dyn;
  } else {
    return cons(xaAvlPut(" ?vlfacts", fs, head(dyn)), tail(dyn));
  }
}

/** Opens a new call-level length transaction on `dyn`, saving any outer transaction for restoration. */
export function xaVluTxOpen(dyn: unknown): unknown {
  const s0 = head(dyn);
  const outer = ((s0 === null) ? null : (s0.get(" ?vltx") ?? null));
  return cons(xaAvlPut(" ?vltx", [null, null, outer, null], s0), tail(dyn));
}

/** Restores the outer transaction slot after a transaction finishes or rolls back. */
export function xaVluTxRestore(subst: unknown, outer: unknown): unknown {
  return xaAvlPut(" ?vltx", outer, subst);
}

/** Records one length equation `(actual expected)` into the active transaction in `subst`. */
export function xaVluTxAdd(l1: unknown, l2: unknown, subst: unknown): unknown {
  const tx = (subst.get(" ?vltx") ?? null);
  return xaAvlPut(" ?vltx", [cons([l1, l2], nth(0n, tx)), nth(1n, tx), nth(2n, tx), nth(3n, tx)], subst);
}

/** Marks every flexible variable inside length slot `l` as absorbed by a gradual argument. */
export function xaVluTxAbsorbLen(l: unknown, abs_2: unknown): unknown {
  if (al_truthy(xaVecnLenVarP(l))) {
    return xaAvlPut(xaGtypUvKey(nth(1n, l)), true, abs_2);
  } else if (al_truthy(xaVlinP(l))) {
    return xaVluTxAbsorbTerms(nth(2n, l), abs_2);
  } else {
    return abs_2;
  }
}

/** Worker of `xa-vlu-tx-absorb-len` over `"lin"` terms. */
export function xaVluTxAbsorbTerms(ts: unknown, abs_2: unknown): unknown {
  if ((ts === null)) {
    return abs_2;
  } else {
    return xaVluTxAbsorbTerms(tail(ts), xaVluTxAbsorbLen(head(head(ts)), abs_2));
  }
}

/** Marks flexible length variables inside a single length slot `l` as absorbed when a tx is active. */
export function xaVluTxAbsorbSlot(l: unknown, subst: unknown): unknown {
  const tx = ((subst === null) ? null : (subst.get(" ?vltx") ?? null));
  if ((tx === null)) {
    return subst;
  } else {
    const abs1 = xaVluTxAbsorbLen(xaVluDerefLen(l, subst), nth(1n, tx));
    return xaAvlPut(" ?vltx", [nth(0n, tx), abs1, nth(2n, tx), nth(3n, tx)], subst);
  }
}

/** Marks every flexible length variable in `tk` as absorbed when a length transaction is active. */
export function xaVluTxAbsorbType(tk: unknown, subst: unknown): unknown {
  const tx = ((subst === null) ? null : (subst.get(" ?vltx") ?? null));
  if ((tx === null)) {
    return subst;
  } else {
    const abs1 = xaVluTxAbsorbLoop([tk], subst, nth(1n, tx), 0n);
    return xaAvlPut(" ?vltx", [nth(0n, tx), abs1, nth(2n, tx), nth(3n, tx)], subst);
  }
}

/** Explicit-stack walker recording all `"vn"` length variables inside a skipped gradual parameter type. */
export function xaVluTxAbsorbLoop(stk: unknown, subst: unknown, abs_2: unknown, n: unknown): unknown {
  if (((stk === null) || (n > 256n))) {
    return abs_2;
  } else {
    const t0 = xaGtypDeref(head(stk), subst);
    const rem = tail(stk);
    const n1 = (n + 1n);
    if ((!pairp(t0))) {
      return xaVluTxAbsorbLoop(rem, subst, abs_2, n1);
    } else if (al_equal(head(t0), "vn")) {
      return xaVluTxAbsorbLoop(cons(nth(2n, t0), rem), subst, xaVluTxAbsorbLen(xaVluDerefLen(nth(3n, t0), subst), abs_2), n1);
    } else if ((al_equal(head(t0), "g") || al_equal(head(t0), "m"))) {
      return xaVluTxAbsorbLoop(xaRevPrepend(nth(2n, t0), rem), subst, abs_2, n1);
    } else if (al_equal(head(t0), "fn")) {
      return xaVluTxAbsorbLoop(cons(nth(2n, t0), xaRevPrepend(nth(1n, t0), rem)), subst, abs_2, n1);
    } else if ((al_equal(head(t0), "or") || al_equal(head(t0), "values"))) {
      return xaVluTxAbsorbLoop(xaRevPrepend(nth(1n, t0), rem), subst, abs_2, n1);
    } else if (al_equal(head(t0), "?")) {
      return xaVluTxAbsorbLoop(cons(nth(1n, t0), rem), subst, abs_2, n1);
    } else if (al_equal(head(t0), "u")) {
      return xaVluTxAbsorbLoop(cons(nth(1n, t0), cons(nth(2n, t0), rem)), subst, abs_2, n1);
    } else {
      return xaVluTxAbsorbLoop(rem, subst, abs_2, n1);
    }
  }
}

/** Exact integer division of signed `x` by positive `d > 0`, returning `nil` when `d` does not divide `x`. */
export function xaVluDivExact(x: unknown, d: unknown): unknown {
  if (al_equal(x, 0n)) {
    return 0n;
  } else if ((x > 0n)) {
    const q = al_div(x, d);
    if (al_equal((q * d), x)) {
      return q;
    } else {
      return null;
    }
  } else {
    const ax = (0n - x);
    const q = al_div(ax, d);
    if (al_equal((q * d), ax)) {
      return (0n - q);
    } else {
      return null;
    }
  }
}

/** Divides every coefficient in `ts` by positive `d > 0`, returning `(t . quotients)` or `nil`. */
export function xaVluDivTerms(ts: unknown, d: unknown, acc: unknown): unknown {
  if ((ts === null)) {
    return cons(true, reverse(acc));
  } else {
    const it = head(ts);
    const q = xaVluDivExact(tail(it), d);
    if ((q === null)) {
      return null;
    } else {
      return xaVluDivTerms(tail(ts), d, cons(cons(head(it), q), acc));
    }
  }
}

/** Partitions work-form terms into `(flex-terms . rigid-terms)`. */
export function xaVluSplitFlex(ts: unknown, flex: unknown, rest: unknown): unknown {
  if ((ts === null)) {
    return cons(reverse(flex), reverse(rest));
  } else {
    const it = head(ts);
    if (al_truthy(xaVecnLenVarP(head(it)))) {
      return xaVluSplitFlex(tail(ts), cons(it, flex), rest);
    } else {
      return xaVluSplitFlex(tail(ts), flex, cons(it, rest));
    }
  }
}

/**
 * Solves `a * u + (c0 + rest) = 0` for the single unbound flexible variable `u`, enforcing
 * exact divisibility, canonical bounds, and non-negativity under `facts`.
 */
export function xaVluSolveOneVar(c0: unknown, u: unknown, a: unknown, rest: unknown, facts: unknown): unknown {
  const d = ((a > 0n) ? a : (0n - a));
  const rhs = xaVlinWorkScale([c0, rest], ((a > 0n) ? -1n : 1n));
  const qc = ((rhs === null) ? null : xaVluDivExact(head(rhs), d));
  const qt = ((qc === null) ? null : xaVluDivTerms(nth(1n, rhs), d, null));
  if ((rhs === null)) {
    return [sym("budget")];
  } else if (((qc === null) || (qt === null))) {
    return [sym("mismatch")];
  } else {
    const sol = xaVlinWorkSlot([qc, tail(qt)]);
    if ((sol === null)) {
      return [sym("budget")];
    } else if (al_truthy(xaVlinNonnegP(sol, facts))) {
      return [sym("bind"), u, sol];
    } else {
      return [sym("neg"), sol, u];
    }
  }
}

/** Runs one elimination pass over pending equations, binding every 1-variable equation found. */
export function xaVluSolvePass(eqs: unknown, subst: unknown, facts: unknown, rem: unknown, prog: unknown): unknown {
  if ((eqs === null)) {
    return [sym("pass"), subst, reverse(rem), prog];
  } else {
    const eq0 = head(eqs);
    const l1 = nth(0n, eq0);
    const l2 = nth(1n, eq0);
    const w1 = xaVluSubstWork(l1, subst);
    const w2 = xaVluSubstWork(l2, subst);
    const diff = ((al_truthy(w1) && al_truthy(w2)) ? xaVlinWorkAdd(w1, xaVlinWorkScale(w2, -1n)) : null);
    if ((diff === null)) {
      return [sym("budget"), l1, l2];
    } else {
      const sp = xaVluSplitFlex(nth(1n, diff), null, null);
      const fl = head(sp);
      const rg = tail(sp);
      const c0 = head(diff);
      if ((fl === null)) {
        if ((al_equal(c0, 0n) && (rg === null))) {
          return xaVluSolvePass(tail(eqs), subst, facts, rem, prog);
        } else {
          const s1 = xaVlinWorkSlot(w1);
          const s2 = xaVlinWorkSlot(w2);
          return [sym("mismatch"), ((s1 === null) ? l1 : s1), ((s2 === null) ? l2 : s2)];
        }
      } else if ((tail(fl) === null)) {
        const u = head(head(fl));
        const a = tail(head(fl));
        const sr = xaVluSolveOneVar(c0, u, a, rg, facts);
        const tag = head(sr);
        if (al_eq(tag, sym("bind"))) {
          return xaVluSolvePass(tail(eqs), xaVecnBindLen(nth(1n, sr), nth(2n, sr), subst), facts, rem, true);
        } else if (al_eq(tag, sym("neg"))) {
          return [sym("neg"), nth(1n, sr), nth(2n, sr)];
        } else {
          const s1 = xaVlinWorkSlot(w1);
          const s2 = xaVlinWorkSlot(w2);
          return [tag, ((s1 === null) ? l1 : s1), ((s2 === null) ? l2 : s2)];
        }
      } else {
        return xaVluSolvePass(tail(eqs), subst, facts, cons(eq0, rem), prog);
      }
    }
  }
}

/** Repeats one-variable elimination to a fixed point, returning `(ok subst rem)` or an error tuple. */
export function xaVluSolveFix(eqs: unknown, subst: unknown, facts: unknown): unknown {
  const pr = xaVluSolvePass(eqs, subst, facts, null, null);
  if ((!(al_eq(head(pr), sym("pass"))))) {
    return pr;
  } else {
    const s1 = nth(1n, pr);
    const rem = nth(2n, pr);
    const prog = nth(3n, pr);
    if (((rem === null) || (prog === null))) {
      return [sym("ok"), s1, rem];
    } else {
      return xaVluSolveFix(rem, s1, facts);
    }
  }
}

/** Tests whether any flexible variable in `fl` was touched by a gradual argument in `absorbed`. */
export function xaVluAnyAbsorbedP(fl: unknown, absorbed: unknown): unknown {
  if (((fl === null) || (absorbed === null))) {
    return null;
  } else if ((!(xaSbHasP(xaGtypUvKey(nth(1n, head(head(fl)))), absorbed) === null))) {
    return true;
  } else {
    return xaVluAnyAbsorbedP(tail(fl), absorbed);
  }
}

/**
 * Checks remaining equations after fixed point: absorbs equations touching gradual arguments
 * and reports C4 for underdetermined equations among fully indexed arguments.
 */
export function xaVluChkRem(rem: unknown, subst: unknown, absorbed: unknown): unknown {
  if ((rem === null)) {
    return [sym("ok")];
  } else {
    const eq0 = head(rem);
    const l1 = nth(0n, eq0);
    const l2 = nth(1n, eq0);
    const w1 = xaVluSubstWork(l1, subst);
    const w2 = xaVluSubstWork(l2, subst);
    const diff = ((al_truthy(w1) && al_truthy(w2)) ? xaVlinWorkAdd(w1, xaVlinWorkScale(w2, -1n)) : null);
    if ((diff === null)) {
      return [sym("budget"), l1, l2];
    } else {
      const fl = head(xaVluSplitFlex(nth(1n, diff), null, null));
      if (al_truthy(xaVluAnyAbsorbedP(fl, absorbed))) {
        return xaVluChkRem(tail(rem), subst, absorbed);
      } else {
        return [sym("underdet"), xaVlinWorkSlot(w1), xaVlinWorkSlot(w2), head(nth(0n, fl)), head(nth(1n, fl))];
      }
    }
  }
}

/** Tests whether any union member in `ms` contains a length-indexed `"vn"` vector. */
export function xaVluOrHasVnP(ms: unknown, subst: unknown): unknown {
  if ((ms === null)) {
    return null;
  } else if (al_truthy(xaVluTypeHasVnP(head(ms), subst))) {
    return true;
  } else {
    return xaVluOrHasVnP(tail(ms), subst);
  }
}

/** Merges all keys from absorbed-UV map `src` into `dst`. */
export function xaVluAbsMerge(src: unknown, dst: unknown): unknown {
  if ((src === null)) {
    return dst;
  } else if ((dst === null)) {
    return src;
  } else {
    return xaVluAbsMergeKs(mapKeys(src), dst);
  }
}

/** Worker of `xa-vlu-abs-merge`. */
export function xaVluAbsMergeKs(ks: unknown, dst: unknown): unknown {
  if ((ks === null)) {
    return dst;
  } else {
    return xaVluAbsMergeKs(tail(ks), xaAvlPut(head(ks), true, dst));
  }
}

/** Strips probe substitutions from collected union branches, leaving `(eqs abs disjs t1 m)`. */
export function xaVluStripBranches(bs: unknown, acc: unknown): unknown {
  if ((bs === null)) {
    return reverse(acc);
  } else {
    const b = head(bs);
    return xaVluStripBranches(tail(bs), cons([nth(0n, b), nth(1n, b), nth(2n, b), nth(4n, b), nth(5n, b)], acc));
  }
}

/**
 * Probes every member of an expected union `(or ...)` under `" ?vlrec"` recording mode,
 * keeping only branches that unify and stay locally feasible against `outer-eqs`.
 */
export function xaVluOrSomeProbe(t1: unknown, ms: unknown, subst: unknown, outerEqs: unknown, n: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return reverse(acc);
  } else {
    const _c = xaGtypSizeChk(n, (4n * xaGtypSizeLim()));
    const m = head(ms);
    const sprobe = xaAvlPut(" ?vlrec", true, xaAvlPut(" ?vltx", [null, null, null, null], subst));
    const r = xaGtypUnifyLoopN([cons(t1, m)], sprobe, n);
    if ((head(r) === null)) {
      return xaVluOrSomeProbe(t1, tail(ms), subst, outerEqs, (n + 1n), acc);
    } else {
      const bs = tail(r);
      const btx = (bs.get(" ?vltx") ?? null);
      const beqs = reverse(nth(0n, btx));
      const checkEqs = xaAppendFast(outerEqs, beqs);
      const sbase = xaAvlPut(" ?vlrec", null, xaVluTxRestore(subst, null));
      const ok = (
        al_bool((checkEqs === null)) ||
        al_eq(head(xaVluSolveFix(checkEqs, sbase, xaVluFacts(sbase))), sym("ok"))
      );
      return xaVluOrSomeProbe(t1, tail(ms), subst, outerEqs, (n + 1n), (al_truthy(ok) ? cons([beqs, nth(1n, btx), nth(3n, btx), bs, t1, m], acc) : acc));
    }
  }
}

/**
 * Handles `xa-gtyp-unify-or-some` inside an active length transaction: prunes infeasible
 * union members, commits unique surviving members inline, and defers 2+ feasible members as
 * a disjunction in `" ?vltx"` to be resolved by unit propagation and bounded search at commit.
 */
export function xaVluOrSome(t1: unknown, ms: unknown, subst: unknown, n: unknown): unknown {
  const tx = (subst.get(" ?vltx") ?? null);
  const outerEqs = reverse(nth(0n, tx));
  const prevRec = (subst.get(" ?vlrec") ?? null);
  const bs = xaVluOrSomeProbe(t1, ms, subst, outerEqs, n, null);
  if ((bs === null)) {
    return cons(null, subst);
  } else if ((tail(bs) === null)) {
    const b = head(bs);
    const s1 = xaAvlPut(" ?vlrec", prevRec, nth(3n, b));
    const neqs = xaRevPrepend(nth(0n, b), nth(0n, tx));
    const nabs = xaVluAbsMerge(nth(1n, b), nth(1n, tx));
    const ndisjs = xaAppendFast(nth(2n, b), nth(3n, tx));
    return cons(true, xaAvlPut(" ?vltx", [neqs, nabs, nth(2n, tx), ndisjs], s1));
  } else {
    const d = xaVluStripBranches(bs, null);
    return cons(true, xaAvlPut(" ?vltx", [nth(0n, tx), nth(1n, tx), nth(2n, tx), cons(d, nth(3n, tx))], subst));
  }
}

/** Filters branches of one disjunction to those locally feasible under `(subst, rem, facts)`. */
export function xaVluFilterBranches(bs: unknown, subst: unknown, rem: unknown, facts: unknown, acc: unknown, lastErr: unknown): unknown {
  if ((bs === null)) {
    return cons(reverse(acc), lastErr);
  } else {
    const b = head(bs);
    const res = xaVluSolveFix(xaAppendFast(rem, nth(0n, b)), subst, facts);
    if (al_eq(head(res), sym("ok"))) {
      return xaVluFilterBranches(tail(bs), subst, rem, facts, cons(b, acc), lastErr);
    } else {
      return xaVluFilterBranches(tail(bs), subst, rem, facts, acc, res);
    }
  }
}

/**
 * Selects the disjunction with the fewest feasible branches (MRV + unit propagation: 0 prunes
 * immediately, 1 resolves deterministically without branching). Returns `(best-bs others err)`.
 */
export function xaVluPickDisj(disjs: unknown, subst: unknown, rem: unknown, facts: unknown, before: unknown, bestC: unknown, bestBs: unknown, bestOthers: unknown, lastErr: unknown): unknown {
  if ((disjs === null)) {
    return [bestBs, bestOthers, lastErr];
  } else {
    const d = head(disjs);
    const fr = xaVluFilterBranches(d, subst, rem, facts, null, lastErr);
    const fbs = head(fr);
    const err1 = tail(fr);
    const cnt = xaListLen(fbs);
    const others = xaAppendFast(reverse(before), tail(disjs));
    if (al_equal(cnt, 0n)) {
      return [null, others, err1];
    } else if (((bestC < 0n) || (cnt < bestC))) {
      if (al_equal(cnt, 1n)) {
        return [fbs, others, err1];
      } else {
        return xaVluPickDisj(tail(disjs), subst, rem, facts, cons(d, before), cnt, fbs, others, err1);
      }
    } else {
      return xaVluPickDisj(tail(disjs), subst, rem, facts, cons(d, before), bestC, bestBs, bestOthers, err1);
    }
  }
}

/** Pushes candidate search states for each feasible branch onto `work` in source order. */
export function xaVluPushBranchStates(rbs: unknown, subst: unknown, rem: unknown, abs_2: unknown, others: unknown, replays: unknown, work: unknown): unknown {
  if ((rbs === null)) {
    return work;
  } else {
    const b = head(rbs);
    const st = [
      subst,
      xaAppendFast(rem, nth(0n, b)),
      xaVluAbsMerge(nth(1n, b), abs_2),
      xaAppendFast(nth(2n, b), others),
      cons(cons(nth(3n, b), nth(4n, b)), replays)
    ];
    return xaVluPushBranchStates(tail(rbs), subst, rem, abs_2, others, replays, cons(st, work));
  }
}

/** Replays value-type unification pairs for every chosen union branch after lengths commit. */
export function xaVluReplayPairs(replays: unknown, subst: unknown): unknown {
  if ((replays === null)) {
    return cons(true, subst);
  } else {
    const pr = head(replays);
    const s0 = xaAvlPut(" ?vlrec", null, xaVluTxRestore(subst, null));
    const r = xaGtypUnifyLoopN([pr], s0, 0n);
    if (al_truthy(head(r))) {
      return xaVluReplayPairs(tail(replays), tail(r));
    } else {
      return cons(null, [sym("replay"), head(pr), tail(pr)]);
    }
  }
}

/**
 * Explicit-stack bounded backtracking search with MRV unit propagation over deferred union
 * length disjunctions. Returns `(t . subst')` on the first consistent assignment or `(nil . err)`.
 */
export function xaVluSearchDisjs(work: unknown, budget: unknown, lastErr: unknown): unknown {
  if ((work === null)) {
    return cons(null, ((lastErr === null) ? [sym("mismatch"), null, null] : lastErr));
  } else if ((budget <= 0n)) {
    return cons(null, [sym("budget"), null, null]);
  } else {
    const st = head(work);
    const restWork = tail(work);
    const subst = nth(0n, st);
    const eqs = nth(1n, st);
    const abs_2 = nth(2n, st);
    const disjs = nth(3n, st);
    const replays = nth(4n, st);
    const facts = xaVluFacts(subst);
    const res = ((eqs === null) ? [sym("ok"), subst, null] : xaVluSolveFix(eqs, subst, facts));
    if ((!(al_eq(head(res), sym("ok"))))) {
      return xaVluSearchDisjs(restWork, (budget - 1n), res);
    } else {
      const s1 = nth(1n, res);
      const rem = nth(2n, res);
      if ((disjs === null)) {
        const cr = xaVluChkRem(rem, s1, abs_2);
        if ((!(al_eq(head(cr), sym("ok"))))) {
          return xaVluSearchDisjs(restWork, (budget - 1n), cr);
        } else {
          const rr = xaVluReplayPairs(reverse(replays), s1);
          if (al_truthy(head(rr))) {
            return rr;
          } else {
            return xaVluSearchDisjs(restWork, (budget - 1n), tail(rr));
          }
        }
      } else {
        const pk = xaVluPickDisj(disjs, s1, rem, facts, null, -1n, null, null, lastErr);
        if ((nth(0n, pk) === null)) {
          return xaVluSearchDisjs(restWork, (budget - 1n), nth(2n, pk));
        } else {
          return xaVluSearchDisjs(xaVluPushBranchStates(reverse(nth(0n, pk)), s1, rem, abs_2, nth(1n, pk), replays, restWork), (budget - 1n), nth(2n, pk));
        }
      }
    }
  }
}

/** Non-raising commit of the active transaction on `dyn`: returns `(t . dyn')` on success or `(nil . err)`. */
export function xaVluTxCommit(dyn: unknown): unknown {
  const s0 = head(dyn);
  const tx = ((s0 === null) ? null : (s0.get(" ?vltx") ?? null));
  if ((tx === null)) {
    return cons(true, dyn);
  } else {
    const eqs = nth(0n, tx);
    const abs_2 = nth(1n, tx);
    const outer = nth(2n, tx);
    const disjs = nth(3n, tx);
    if (((eqs === null) && (disjs === null))) {
      return cons(true, cons(xaVluTxRestore(s0, outer), tail(dyn)));
    } else if ((disjs === null)) {
      const s1 = xaVluTxRestore(s0, outer);
      const res = xaVluSolveFix(reverse(eqs), s1, xaVluFacts(s1));
      if ((!(al_eq(head(res), sym("ok"))))) {
        return cons(null, res);
      } else {
        const cr = xaVluChkRem(nth(2n, res), nth(1n, res), abs_2);
        if (al_eq(head(cr), sym("ok"))) {
          return cons(true, cons(nth(1n, res), tail(dyn)));
        } else {
          return cons(null, cr);
        }
      }
    } else {
      const s1 = xaAvlPut(" ?vlrec", null, xaVluTxRestore(s0, null));
      const sr = xaVluSearchDisjs([[s1, reverse(eqs), abs_2, reverse(disjs), null]], 256n, null);
      if (al_truthy(head(sr))) {
        return cons(true, cons(xaVluTxRestore(tail(sr), outer), tail(dyn)));
      } else {
        return cons(null, tail(sr));
      }
    }
  }
}

/**
 * Feasibility check for a single union alternative trial: rejects provably inconsistent,
 * non-divisible, or negative trials while allowing still-underdetermined multi-variable equations.
 */
export function xaVluTxTrialOkP(subst: unknown): unknown {
  const tx = ((subst === null) ? null : (subst.get(" ?vltx") ?? null));
  if (((tx === null) || (nth(0n, tx) === null))) {
    return true;
  } else {
    const s1 = xaVluTxRestore(subst, null);
    const res = xaVluSolveFix(reverse(nth(0n, tx)), s1, xaVluFacts(s1));
    return al_eq(head(res), sym("ok"));
  }
}

/** Raises the exact Wave-T21 C4, C5, C6, or C7 diagnostic for a failed length transaction. */
export function xaVluTxRaise(err: unknown, subst: unknown): unknown {
  const tag = head(err);
  const names = ((subst === null) ? null : (subst.get(" ?vlnames") ?? null));
  if (al_eq(tag, sym("underdet"))) {
    const a1 = nth(1n, err);
    const a2 = nth(2n, err);
    const s1 = xaVluFmtSlot((al_truthy(xaVlinP(a2)) ? a2 : a1), names);
    const s2 = xaVluFmtSlot((al_truthy(xaVlinP(a2)) ? a1 : a2), names);
    const u1 = xaVluUvDispName(nth(3n, err), names);
    const u2 = xaVluUvDispName(nth(4n, err), names);
    throw new Error(("Type error: underdetermined length: cannot solve " + (s1 + (" = " + (s2 + (" for both " + (u1 + (" and " + (u2 + "; give one argument a known length")))))))));
  } else if (al_eq(tag, sym("neg"))) {
    throw new Error(("Type error: length " + (xaVluFmtSlot(nth(1n, err), names) + (" inferred for " + (xaVluUvDispName(nth(2n, err), names) + " may be negative")))));
  } else if (al_eq(tag, sym("budget"))) {
    throw new Error(("Type error: length " + (xaVluFmtSlot((al_truthy(xaVlinP(nth(2n, err))) ? nth(2n, err) : nth(1n, err)), names) + " exceeds the length budget")));
  } else if (al_eq(tag, sym("replay"))) {
    throw new Error(("Type error: argument expected " + (xaGtypFmtEval(nth(2n, err), subst, null) + (", got " + xaGtypFmtEval(nth(1n, err), subst, null)))));
  } else {
    throw new Error(("Type error: length mismatch: " + (xaVluFmtSlot(nth(2n, err), names) + (" vs " + xaVluFmtSlot(nth(1n, err), names)))));
  }
}

/** Commits the active transaction on `dyn` or raises the exact C4/C5/C6/C7 diagnostic. */
export function xaVluTxCommitOrRaise(dyn: unknown): unknown {
  const r = xaVluTxCommit(dyn);
  if (al_truthy(head(r))) {
    return tail(r);
  } else {
    return xaVluTxRaise(tail(r), head(dyn));
  }
}

/** Runs `xa-gtyp-chk-arg-pairs` with `tmap` display names installed for length diagnostics. */
export function xaVluChkArgPairsTmap(hn: unknown, args: unknown, exps: unknown, tmap: unknown, state: unknown, dyn: unknown): unknown {
  if ((tmap === null)) {
    return xaGtypChkArgPairs(hn, args, exps, state, dyn);
  } else {
    const s0 = head(dyn);
    const prev = ((s0 === null) ? null : (s0.get(" ?vlnames") ?? null));
    const dyn1 = cons(xaVluNoteTmapNames(tmap, s0), tail(dyn));
    const dyn2 = xaGtypChkArgPairs(hn, args, exps, state, dyn1);
    return cons(xaAvlPut(" ?vlnames", prev, head(dyn2)), tail(dyn2));
  }
}

/**
 * Replaces unknown-tail parameter slots carrying `"vn"` (without definite effect claims) with `nil`
 * so gradual absorption handles them cleanly instead of flagging C4 on partial prefix arguments.
 */
export function xaVluApplyUnkTail(ps: unknown, npre: unknown, subst: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const p = head(ps);
    return xaVluApplyUnkTail(tail(ps), (npre - 1n), subst, cons(
      (
        ((npre <= 0n) && al_truthy(xaVluTypeHasVnP(p, subst)) && (xaGtypEffCastBadP(p, subst) === null))
          ? null
          : p
      ),
      acc
    ));
  }
}

/**
 * Handles `(apply fn ...)` when `ft0` mentions a length-indexed vector: reconstructs exact args
 * when possible and widens unresolved lengths when the spread tail is unknown.
 */
export function xaVluApplyVn(hn: unknown, ft0: unknown, argsOrig: unknown, argVals: unknown, env: unknown, state: unknown, dyn: unknown): unknown {
  const remOrig = (pairp(argsOrig) ? tail(argsOrig) : null);
  const ap = xaGtypApplyArgs(ft0, tail(argVals), remOrig, env, state, dyn);
  if (al_truthy(nth(3n, ap))) {
    return xaGtypCallFnType(hn, ft0, nth(0n, ap), nth(1n, ap), env, state, nth(2n, ap));
  } else {
    const dyn1 = xaGtypChkApplyClaims(hn, tail(argVals), remOrig, nth(1n, ft0), env, state, nth(2n, ap));
    const npre = (pairp(tail(argVals)) ? (xaListLen(tail(argVals)) - 1n) : 0n);
    const av = xaVluApplyUnkTail(nth(0n, ap), npre, head(dyn1), null);
    const r = xaGtypCallFnType(hn, ft0, av, nth(1n, ap), env, state, dyn1);
    return cons(xaVluWidenCallRet(head(r), [ft0]), tail(r));
  }
}

/**
 * Verifies that `raw-hn` resolves to its builtin identity (not shadowed locally, in module defs,
 * or by an imported function signature).
 */
export function xaVluUnshadowedBiP(rawHn: unknown, env: unknown, state: unknown): unknown {
  return al_or(
    xaBiAliasP(rawHn),
    () => (
      al_bool((xaAvlGet(rawHn, head(env)) === null)) &&
      (
        al_bool((xaSbHasP(rawHn, al_vec_ref(state, 1n)) === null)) &&
        (
          al_bool((xaGtypRawSignature(rawHn, state) === null)) &&
          al_bool((xaSbHasP(rawHn, al_vec_ref(state, 2n)) === null))
        )
      )
    )
  );
}

/** Maps a vector-length builtin name to the vector family it measures (`'any` for polymorphic `len`). */
export function xaVluLenBiKind(bn: unknown): unknown {
  if (al_equal(bn, "len")) {
    return sym("any");
  } else if (al_equal(bn, "vec-len")) {
    return "vec";
  } else if (al_equal(bn, "f64-vec-len")) {
    return "f64-vec";
  } else if (al_equal(bn, "i64-vec-len")) {
    return "i64-vec";
  } else if (al_equal(bn, "f32-vec-len")) {
    return "f32-vec";
  } else if (al_equal(bn, "i32-vec-len")) {
    return "i32-vec";
  } else if (al_equal(bn, "u8-vec-len")) {
    return "u8-vec";
  } else {
    return null;
  }
}

/** Looks up the indexed length slot of a variable symbol `vsym` when `lk` matches its vector family. */
export function xaVluVarVecLen(vsym: unknown, lk: unknown, env: unknown, subst: unknown): unknown {
  if (((symbolp(vsym) === null) || (vsym === null))) {
    return null;
  } else {
    const bh = xaAvlGet(al_str(vsym), head(env));
    if ((bh === null)) {
      return null;
    } else {
      const tv = xaGtypDeref(tail(bh), subst);
      if ((al_truthy(xaGtypVnP(tv)) && (al_eq(lk, sym("any")) || al_equal(lk, nth(1n, tv))))) {
        return xaVluSubstWork(nth(3n, tv), subst);
      } else if ((pairp(tv) &&
        al_equal(head(tv), "g") &&
        al_equal(nth(1n, tv), "vec") &&
        (al_eq(lk, sym("any")) || al_equal(lk, "vec")) &&
        (!(xaGtypVecLitLen(tv) === null)))) {
        return [xaGtypVecLitLen(tv), null];
      } else if ((pairp(tv) &&
        al_equal(head(tv), "g") &&
        al_equal(nth(1n, tv), "tuple") &&
        (al_eq(lk, sym("any")) || al_equal(lk, "vec")))) {
        return [xaListLen(nth(2n, tv)), null];
      } else {
        return null;
      }
    }
  }
}

/** Reads a pure `i64` expression as a bounded canonical length slot, or `nil` if unanalyzable. */
export function xaVluLenExpr(expr: unknown, env: unknown, state: unknown, subst: unknown): unknown {
  return xaVlinWorkSlot(xaVluLeEval(expr, env, state, subst, 1n, 0n, null));
}

/** Explicit-stack evaluator for `xa-vlu-len-expr` (bounded at depth <= 8, nodes <= 32). */
export function xaVluLeEval(expr: unknown, env: unknown, state: unknown, subst: unknown, depth: unknown, nodes: unknown, kstk: unknown): unknown {
  if (((depth > 8n) || (nodes >= 32n))) {
    return null;
  } else {
    const n1 = (nodes + 1n);
    if (al_truthy(xaVecnIntLitP(expr))) {
      if (al_truthy(xaVlinInBoundP(expr, 1048576n))) {
        return xaVluLeCont([expr, null], env, state, subst, depth, n1, kstk);
      } else {
        return null;
      }
    } else if ((symbolp(expr) && (!(expr === null)))) {
      const nm = al_str(expr);
      const mset = al_vec_ref(state, 4n);
      const lh = (al_truthy(xaSbHasP(nm, mset)) ? null : xaAvlGet((" ?le:" + nm), tail(env)));
      if (((!(lh === null)) && (!(tail(lh) === null)))) {
        return xaVluLeCont(xaVluSubstWork(tail(lh), subst), env, state, subst, depth, n1, kstk);
      } else {
        return null;
      }
    } else if ((pairp(expr) && symbolp(head(expr)) && al_truthy(xaProperListP(expr)))) {
      const rawHn = stringDowncase(al_str(head(expr)));
      const args = tail(expr);
      const argc = xaListLen(args);
      if ((xaVluUnshadowedBiP(rawHn, env, state) === null)) {
        return null;
      } else {
        const bn = xaBiName(rawHn);
        const lk = (al_equal(argc, 1n) ? xaVluLenBiKind(bn) : null);
        if ((!(lk === null))) {
          const w = xaVluVarVecLen(head(args), lk, env, subst);
          if ((w === null)) {
            return null;
          } else {
            return xaVluLeCont(w, env, state, subst, depth, n1, kstk);
          }
        } else if ((al_equal(bn, "+") && (argc >= 2n) && (argc <= 8n))) {
          return xaVluLeEval(head(args), env, state, subst, (depth + 1n), n1, cons([sym("add"), [0n, null], tail(args), depth], kstk));
        } else if ((al_equal(bn, "-") && al_equal(argc, 2n))) {
          return xaVluLeEval(head(args), env, state, subst, (depth + 1n), n1, cons([sym("sub1"), nth(1n, args), depth], kstk));
        } else if ((al_equal(bn, "*") && al_equal(argc, 2n))) {
          if ((al_truthy(xaVecnIntLitP(head(args))) && (head(args) >= 0n) && (head(args) <= 1048576n))) {
            return xaVluLeEval(nth(1n, args), env, state, subst, (depth + 1n), n1, cons([sym("mul"), head(args), depth], kstk));
          } else if ((al_truthy(xaVecnIntLitP(nth(1n, args))) &&
            (nth(1n, args) >= 0n) &&
            (nth(1n, args) <= 1048576n))) {
            return xaVluLeEval(head(args), env, state, subst, (depth + 1n), n1, cons([sym("mul"), nth(1n, args), depth], kstk));
          } else {
            return null;
          }
        } else {
          return null;
        }
      }
    } else {
      return null;
    }
  }
}

/** Continuation step of `xa-vlu-le-eval` combining `+`, `-`, and literal `*` work forms. */
export function xaVluLeCont(w: unknown, env: unknown, state: unknown, subst: unknown, depth: unknown, nodes: unknown, kstk: unknown): unknown {
  if ((w === null)) {
    return null;
  } else if ((kstk === null)) {
    return w;
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const kind = head(fr);
    if (al_eq(kind, sym("add"))) {
      const acc1 = xaVlinWorkAdd(nth(1n, fr), w);
      const todo = nth(2n, fr);
      if ((acc1 === null)) {
        return null;
      } else if ((todo === null)) {
        return xaVluLeCont(acc1, env, state, subst, nth(3n, fr), nodes, rem);
      } else {
        return xaVluLeEval(head(todo), env, state, subst, (nth(3n, fr) + 1n), nodes, cons([sym("add"), acc1, tail(todo), nth(3n, fr)], rem));
      }
    } else if (al_eq(kind, sym("sub1"))) {
      return xaVluLeEval(nth(1n, fr), env, state, subst, (nth(2n, fr) + 1n), nodes, cons([sym("sub2"), w, nth(2n, fr)], rem));
    } else if (al_eq(kind, sym("sub2"))) {
      return xaVluLeCont(xaVlinWorkAdd(nth(1n, fr), xaVlinWorkScale(w, -1n)), env, state, subst, nth(2n, fr), nodes, rem);
    } else {
      return xaVluLeCont(xaVlinWorkScale(w, nth(1n, fr)), env, state, subst, nth(2n, fr), nodes, rem);
    }
  }
}

/** Records `vn`'s length-expression value in `env` when `vn` is never assigned via `setq`. */
export function xaVluEnvBindLen(vn: unknown, rhs: unknown, evalenv: unknown, mset: unknown, state: unknown, subst: unknown, env: unknown): unknown {
  if ((!(xaSbHasP(vn, mset) === null))) {
    return env;
  } else {
    const l = xaVluLenExpr(rhs, evalenv, state, subst);
    if ((l === null)) {
      return env;
    } else {
      return cons(head(env), mapPut(tail(env), (" ?le:" + vn), l));
    }
  }
}

/** Recognizes the six Wave-T21 length-aware vector builtins at their exact arities. */
export function xaVluBiP(hn: unknown, argc: unknown): unknown {
  if ((al_equal(argc, 2n) && al_truthy(xaStrIn(hn, "vec-append", "vec-push", "vec-take", "vec-drop")))) {
    return true;
  } else if ((al_equal(argc, 3n) && al_equal(hn, "vec-sub"))) {
    return true;
  } else if ((al_equal(argc, 1n) && al_equal(hn, "vec-tail"))) {
    return true;
  } else {
    return null;
  }
}

/** Checks whether a closed-union member list consists solely of one vector family, returning `(fam elem nil nil)`. */
export function xaVluOrVecInfo(ms: unknown, subst: unknown, fam: unknown, elem: unknown): unknown {
  if ((ms === null)) {
    if ((fam === null)) {
      return sym("bad");
    } else {
      return [fam, elem, null, null];
    }
  } else {
    const mi = xaVluVecInfo(xaGtypDeref(head(ms), subst), subst);
    if ((!pairp(mi))) {
      return sym("bad");
    } else if ((fam === null)) {
      return xaVluOrVecInfo(tail(ms), subst, nth(0n, mi), nth(1n, mi));
    } else if ((!(al_equal(fam, nth(0n, mi))))) {
      return sym("bad");
    } else {
      const e1 = (al_equal(elem, nth(1n, mi)) ? elem : (((!(elem === null)) &&
        (!(nth(1n, mi) === null)) &&
        (al_truthy(xaGtypSubstStrictP(subst)) ||
          al_truthy(xaGtypAnyTypedPidP([elem, nth(1n, mi)], subst)) ||
          al_truthy(xaGtypTypeHasEffP([elem, nth(1n, mi)])) ||
          al_truthy(xaGtypAnyNegP([elem, nth(1n, mi)], subst)))) ? xaGtypMkOr(xaGtypResolveList([elem, nth(1n, mi)], subst, null)) : null));
      return xaVluOrVecInfo(tail(ms), subst, fam, e1);
    }
  }
}

/**
 * Classifies a dereferenced operand for the six vector builtins into `(list fam elem len empty-p)`,
 * `'unk` (gradual/open UV), `'err` (bottom), or `'bad` (provably non-vector).
 */
export function xaVluVecInfo(t0: unknown, subst: unknown): unknown {
  if ((t0 === null)) {
    return sym("unk");
  } else if (al_equal(t0, "__err__")) {
    return sym("err");
  } else if ((pairp(t0) && al_equal(head(t0), "uv"))) {
    return sym("unk");
  } else if (al_truthy(xaGtypVnP(t0))) {
    const vl = xaVluDerefLen(nth(3n, t0), subst);
    return [
      nth(1n, t0),
      nth(2n, t0),
      vl,
      (al_equal(nth(1n, t0), "vec") && (al_bool((nth(2n, t0) === null)) && al_equal(vl, 0n)))
    ];
  } else if (al_equal(t0, "vec")) {
    return ["vec", null, null, null];
  } else if (al_truthy(xaVecnPackedKindP(t0))) {
    return [t0, xaVecnPackedElem(t0), null, null];
  } else if ((pairp(t0) &&
    al_equal(head(t0), "g") &&
    al_equal(nth(1n, t0), "vec") &&
    al_equal(xaListLen(nth(2n, t0)), 1n))) {
    const ll = xaGtypVecLitLen(t0);
    return ["vec", head(nth(2n, t0)), ll, al_eq(xaNthSafe(3n, t0), sym("empty"))];
  } else if ((pairp(t0) && al_equal(head(t0), "h") && al_equal(nth(1n, t0), "vec"))) {
    const ls = xaNthSafe(2n, t0);
    return ["vec", (pairp(ls) ? xaVluTupleElem(ls, subst) : null), (pairp(ls) ? xaListLen(ls) : null), null];
  } else if ((pairp(t0) && al_equal(head(t0), "g") && al_equal(nth(1n, t0), "tuple"))) {
    const es = nth(2n, t0);
    return ["vec", xaVluTupleElem(es, subst), xaListLen(es), al_bool((es === null))];
  } else if ((pairp(t0) && al_equal(head(t0), "tp") && al_equal(xaGtypTpRefKind(t0), "vec"))) {
    return ["vec", null, null, null];
  } else if (al_truthy(xaGtypOrP(t0))) {
    return xaVluOrVecInfo(nth(1n, t0), subst, null, null);
  } else {
    return sym("bad");
  }
}

/**
 * Common element type of a tuple or heterogeneous vector when all slots agree nominally, closing to `(or ...)`
 * under `--strict-types` or when slots carry typed pids/effects/negative obligations, else `nil`.
 */
export function xaVluTupleElem(es: unknown, subst: unknown): unknown {
  if ((es === null)) {
    return null;
  } else {
    const same = xaVluTupleElemLoop(tail(es), xaGtypDeref(head(es), subst), subst);
    if ((!(same === null))) {
      return same;
    } else if ((al_truthy(xaGtypSubstStrictP(subst)) ||
      al_truthy(xaGtypAnyTypedPidP(es, subst)) ||
      al_truthy(xaGtypTypeHasEffP(es)) ||
      al_truthy(xaGtypAnyNegP(es, subst)))) {
      return xaGtypMkOr(xaGtypResolveList(es, subst, null));
    } else {
      return null;
    }
  }
}

/** Worker of `xa-vlu-tuple-elem`. */
export function xaVluTupleElemLoop(es: unknown, e0: unknown, subst: unknown): unknown {
  if ((es === null)) {
    return e0;
  } else if (al_equal(xaGtypDeref(head(es), subst), e0)) {
    return xaVluTupleElemLoop(tail(es), e0, subst);
  } else {
    return null;
  }
}

/** Builds a length-indexed vector type when `len` is valid and non-negativity is entailed, else unindexed. */
export function xaVluMkVecRes(fam: unknown, elem: unknown, len_2: unknown, facts: unknown): unknown {
  if (((!(len_2 === null)) && al_truthy(xaVlinNonnegP(len_2, facts)))) {
    return xaGtypMkVnK(fam, elem, len_2, sym("inf"));
  } else if ((!(al_equal(fam, "vec")))) {
    return fam;
  } else if ((elem === null)) {
    return "vec";
  } else {
    return ["g", "vec", [elem]];
  }
}

/** Unifies two `"vec"` element types nominally and invariantly for `vec-append`, returning `(elem . dyn')`. */
export function xaVluElemUnifyNom(e1: unknown, e2: unknown, empty1: unknown, empty2: unknown, state: unknown, dyn: unknown): unknown {
  const d1 = xaGtypDeref(e1, head(dyn));
  const d2 = xaGtypDeref(e2, head(dyn));
  if ((al_truthy(empty1) && (d1 === null))) {
    return cons(d2, dyn);
  } else if ((al_truthy(empty2) && (d2 === null))) {
    return cons(d1, dyn);
  } else if (((d1 === null) && (d2 === null))) {
    return cons(null, dyn);
  } else if ((d1 === null)) {
    if (al_truthy(xaGtypEffClaimNegP(d2, head(dyn)))) {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + ": argument to vec-append cannot erase effect obligation")));
    } else {
      return cons(null, dyn);
    }
  } else if ((d2 === null)) {
    if (al_truthy(xaGtypEffClaimNegP(d1, head(dyn)))) {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + ": argument to vec-append cannot erase effect obligation")));
    } else {
      return cons(null, dyn);
    }
  } else {
    const u1 = xaGtypUnifyOne(d1, d2, dyn);
    if ((head(u1) === null)) {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to vec-append element type mismatch: " + (xaGtypFmtEval(d1, head(dyn), null) + (" vs " + xaGtypFmtEval(d2, head(dyn), null)))))));
    } else {
      const dyn1 = tail(u1);
      const u2 = xaGtypUnifyOne(d2, d1, dyn1);
      if ((al_truthy(head(u2)) && al_truthy(xaGtypInvEqLoop([cons(d1, d2)], head(tail(u2)))))) {
        const dyn2 = tail(u2);
        return cons(xaGtypResolveEval(xaGtypBotKeep(d1, d2, head(dyn2)), head(dyn2), null), dyn2);
      } else {
        throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to vec-append element type mismatch: " + (xaGtypFmtEval(d1, head(dyn), null) + (" vs " + xaGtypFmtEval(d2, head(dyn), null)))))));
      }
    }
  }
}

/** Types `(vec-append a b)` across all six vector families with nominal invariant element unification. */
export function xaVluEvalAppend(argVals: unknown, state: unknown, dyn: unknown): unknown {
  const subst = head(dyn);
  const d1 = xaGtypDeref(nth(0n, argVals), subst);
  const d2 = xaGtypDeref(nth(1n, argVals), subst);
  const i1 = xaVluVecInfo(d1, subst);
  const i2 = xaVluVecInfo(d2, subst);
  if (al_eq(i1, sym("bad"))) {
    throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to vec-append expected vector, got " + xaGtypFmtEval(d1, subst, null)))));
  } else if (al_eq(i2, sym("bad"))) {
    throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to vec-append expected vector, got " + xaGtypFmtEval(d2, subst, null)))));
  } else if (((!pairp(i1)) && (!pairp(i2)))) {
    return cons(((al_eq(i1, sym("err")) || al_eq(i2, sym("err"))) ? "__err__" : null), dyn);
  } else if ((!pairp(i1))) {
    const f2 = nth(0n, i2);
    if ((al_equal(f2, "vec") && al_truthy(xaGtypEffClaimNegP(nth(1n, i2), subst)))) {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + ": argument to vec-append cannot erase effect obligation")));
    } else {
      return cons((al_equal(f2, "vec") ? "vec" : f2), dyn);
    }
  } else if ((!pairp(i2))) {
    const f1 = nth(0n, i1);
    if ((al_equal(f1, "vec") && al_truthy(xaGtypEffClaimNegP(nth(1n, i1), subst)))) {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + ": argument to vec-append cannot erase effect obligation")));
    } else {
      return cons((al_equal(f1, "vec") ? "vec" : f1), dyn);
    }
  } else if ((!(al_equal(nth(0n, i1), nth(0n, i2))))) {
    throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to vec-append expected " + (nth(0n, i1) + (", got " + xaGtypFmtEval(d2, subst, null)))))));
  } else {
    const fam = nth(0n, i1);
    const er = (
      al_equal(fam, "vec")
        ? xaVluElemUnifyNom(nth(1n, i1), nth(1n, i2), nth(3n, i1), nth(3n, i2), state, dyn)
        : cons(nth(1n, i1), dyn)
    );
    const dyn1 = tail(er);
    const l1 = nth(2n, i1);
    const l2 = nth(2n, i2);
    const lsum = (((!(l1 === null)) && (!(l2 === null))) ? xaVlinAdd(l1, l2) : null);
    return cons(xaVluMkVecRes(fam, head(er), lsum, xaVluFacts(head(dyn1))), dyn1);
  }
}

/** Types `(vec-push v x)` across all six vector families, returning `(fam (+ L 1))` when `v` is indexed. */
export function xaVluEvalPush(argsOrig: unknown, argVals: unknown, state: unknown, dyn: unknown): unknown {
  const subst = head(dyn);
  const d0 = xaGtypDeref(nth(0n, argVals), subst);
  const tx = nth(1n, argVals);
  const info = xaVluVecInfo(d0, subst);
  if (al_eq(info, sym("bad"))) {
    throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to vec-push expected vector, got " + xaGtypFmtEval(d0, subst, null)))));
  } else if ((!pairp(info))) {
    const _sl = xaGtypChkStrictLamArgs(argsOrig, null, state, dyn);
    return cons((al_eq(info, sym("err")) ? "__err__" : null), dyn);
  } else {
    const fam = nth(0n, info);
    const elem = nth(1n, info);
    const len0 = nth(2n, info);
    const empty0 = nth(3n, info);
    const _sl = xaGtypChkStrictLamArgs(
      argsOrig,
      ((al_equal(fam, "vec") && (!(elem === null))) ? [null, elem] : null),
      state,
      dyn
    );
    const er = xaVluPushChkElem(fam, elem, empty0, tx, state, dyn);
    const dyn1 = tail(er);
    const l1 = ((len0 === null) ? null : xaVlinAdd(len0, 1n));
    return cons(xaVluMkVecRes(fam, head(er), l1, xaVluFacts(head(dyn1))), dyn1);
  }
}

/** Checks the pushed element `tx` against `fam`/`elem`, returning `(result-elem . dyn')`. */
export function xaVluPushChkElem(fam: unknown, elem: unknown, empty0: unknown, tx: unknown, state: unknown, dyn: unknown): unknown {
  const dt = xaGtypDeref(tx, head(dyn));
  if ((al_equal(fam, "f64-vec") || al_equal(fam, "f32-vec"))) {
    const ur = xaGtypCompatOne(tx, "num", dyn);
    if (al_truthy(head(ur))) {
      return cons("f64", tail(ur));
    } else {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to vec-push expected num, got " + xaGtypFmtEval(tx, head(dyn), null)))));
    }
  } else if ((!(al_equal(fam, "vec")))) {
    const ur = xaGtypCompatOne(tx, "i64", dyn);
    if (al_truthy(head(ur))) {
      return cons("i64", tail(ur));
    } else {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to vec-push expected i64, got " + xaGtypFmtEval(tx, head(dyn), null)))));
    }
  } else if ((al_truthy(empty0) && (xaGtypDeref(elem, head(dyn)) === null))) {
    return cons((al_equal(dt, "__err__") ? null : dt), dyn);
  } else if ((xaGtypDeref(elem, head(dyn)) === null)) {
    if (al_truthy(xaGtypEffClaimNegP(tx, head(dyn)))) {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + ": argument to vec-push cannot erase effect obligation")));
    } else {
      return cons(null, dyn);
    }
  } else {
    const exp = xaGtypBotExp(tx, elem, head(dyn));
    const ur = xaGtypCompatOne(tx, exp, dyn);
    if (al_truthy(head(ur))) {
      const dyn1 = tail(ur);
      return cons(xaGtypResolveEval(xaGtypBotKeep(tx, elem, head(dyn1)), head(dyn1), null), dyn1);
    } else {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to vec-push expected " + (xaGtypFmtEval(elem, head(dyn), null) + (", got " + xaGtypFmtEval(tx, head(dyn), null)))))));
    }
  }
}

/** Verifies an index argument of `vec-sub`/`vec-take`/`vec-drop` fits `i64`. */
export function xaVluChkIdxArg(hn: unknown, ta: unknown, state: unknown, dyn: unknown): unknown {
  const ur = xaGtypCompatOne(ta, "i64", dyn);
  if (al_truthy(head(ur))) {
    return tail(ur);
  } else {
    throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to " + (hn + (" expected i64, got " + xaGtypFmtEval(ta, head(dyn), null)))))));
  }
}

/**
 * Types `vec-sub`, `vec-take`, `vec-drop`, and `vec-tail`, returning an indexed slice length only
 * when `0 <= lo`, `lo <= hi`, and `hi <= L` are all entailed under body facts.
 */
export function xaVluEvalSlice(hn: unknown, argc: unknown, argsOrig: unknown, argVals: unknown, env: unknown, state: unknown, dyn: unknown): unknown {
  const subst = head(dyn);
  const d0 = xaGtypDeref(nth(0n, argVals), subst);
  const info = xaVluVecInfo(d0, subst);
  if (al_eq(info, sym("bad"))) {
    throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to " + (hn + (" expected vector, got " + xaGtypFmtEval(d0, subst, null)))))));
  } else {
    const dyn1 = (al_equal(hn, "vec-sub") ? xaVluChkIdxArg(hn, nth(2n, argVals), state, xaVluChkIdxArg(hn, nth(1n, argVals), state, dyn)) : ((al_equal(hn, "vec-take") || al_equal(hn, "vec-drop")) ? xaVluChkIdxArg(hn, nth(1n, argVals), state, dyn) : dyn));
    if ((!pairp(info))) {
      return cons((al_eq(info, sym("err")) ? "__err__" : null), dyn1);
    } else {
      const fam = nth(0n, info);
      const elem = nth(1n, info);
      const vlen = nth(2n, info);
      const s1 = head(dyn1);
      const facts = xaVluFacts(s1);
      const lo = (al_equal(hn, "vec-sub") ? xaVluLenExpr(nth(1n, argsOrig), env, state, s1) : (al_equal(hn, "vec-take") ? 0n : (al_equal(hn, "vec-drop") ? xaVluLenExpr(nth(1n, argsOrig), env, state, s1) : 1n)));
      const hi = (al_equal(hn, "vec-sub") ? xaVluLenExpr(nth(2n, argsOrig), env, state, s1) : (al_equal(hn, "vec-take") ? xaVluLenExpr(nth(1n, argsOrig), env, state, s1) : vlen));
      const dres = (((!(vlen === null)) && (!(lo === null)) && (!(hi === null))) ? xaVlinSub(hi, lo) : null);
      const dtop = ((dres === null) ? null : xaVlinSub(vlen, hi));
      const ok = (
        (!(dres === null))
          ? (
            (!(dtop === null))
              ? (
                al_truthy(xaVlinNonnegP(lo, facts))
                  ? (al_truthy(xaVlinNonnegP(dres, facts)) ? xaVlinNonnegP(dtop, facts) : null)
                  : null
              )
              : null
          )
          : null
      );
      return cons(xaVluMkVecRes(fam, elem, (al_truthy(ok) ? dres : null), facts), dyn1);
    }
  }
}

/**
 * Dispatches the six Wave-T21 length-aware vector builtins in the generic checker. A `vecp`-refined type parameter
 * operand (`("tp" a "vec")`, `xa-vlu-tp-operands`) holds elements nothing types here: one whose instance owes a
 * negative effect obligation is refused as an element read of it is (`xa-vlu-tp-neg-chk`), and under
 * `--strict-types` the result stays an opaque vector derived from the parameter, as `vec-set` keeps it, rather than a
 * bare `vec`.
 */
export function xaVluEvalBi(hn: unknown, argc: unknown, argsOrig: unknown, argVals: unknown, env: unknown, state: unknown, dyn: unknown): unknown {
  const tps = xaVluTpOperands(hn, argc, argVals, head(dyn));
  const _ng = xaVluTpNegChk(hn, tps, state, dyn);
  const res = ((al_equal(hn, "vec-append") && al_equal(argc, 2n)) ? xaVluEvalAppend(argVals, state, dyn) : ((al_equal(hn, "vec-push") && al_equal(argc, 2n)) ? xaVluEvalPush(argsOrig, argVals, state, dyn) : xaVluEvalSlice(hn, argc, argsOrig, argVals, env, state, dyn)));
  if ((pairp(tps) && al_truthy(al_vec_ref(state, 10n)) && (!(al_equal(head(res), "__err__"))))) {
    return cons(xaGtypTpDerived(head(tps), "#vx", "vec"), tail(res));
  } else {
    return res;
  }
}

/**
 * The `vecp`-refined type parameter operands (`("tp" a "vec")`) of vector builtin `hn`: its receiver, and the second
 * vector of `vec-append`.
 */
export function xaVluTpOperands(hn: unknown, argc: unknown, argVals: unknown, subst: unknown): unknown {
  const d0 = xaGtypDeref(nth(0n, argVals), subst);
  const d1 = (
    (al_equal(hn, "vec-append") && al_equal(argc, 2n))
      ? xaGtypDeref(nth(1n, argVals), subst)
      : null
  );
  const r1 = (al_truthy(xaGtypVecTpP(d1)) ? [d1] : null);
  if (al_truthy(xaGtypVecTpP(d0))) {
    return cons(d0, r1);
  } else {
    return r1;
  }
}

/**
 * Refuses vector builtin `hn` copying the elements of a type parameter operand of `tps` whose instance owes a negative
 * effect obligation (`xa-gtyp-vecref-neg-chk`); returns t otherwise.
 */
export function xaVluTpNegChk(hn: unknown, tps: unknown, state: unknown, dyn: unknown): unknown {
  if ((tps === null)) {
    return true;
  } else {
    const _r = xaGtypVecrefNegChk(hn, head(tps), null, state, cons(null, dyn));
    return xaVluTpNegChk(hn, tail(tps), state, dyn);
  }
}

/** Maps a mono-checker type code to its vector family string, `'unk`, or `'bad`. */
export function xaVluMonoVecKind(t0: unknown): unknown {
  if ((al_equal(t0, 0n) || al_equal(t0, "__err__"))) {
    return sym("unk");
  } else if (al_truthy(xaTypIsVecnP(t0))) {
    return xaTypVecnKind(t0);
  } else if (al_truthy(xaTypIsTupP(t0))) {
    return "vec";
  } else if ((stringp(t0) && (al_equal(t0, "vec") || al_truthy(xaVecnPackedKindP(t0))))) {
    return t0;
  } else if (al_truthy(xaTypIsOptP(t0))) {
    return xaVluMonoVecKind(xaTypOptInner(t0));
  } else if ((pairp(t0) && al_eq(head(t0), sym("opt")))) {
    return sym("unk");
  } else if (al_truthy(xaNormOrDescP(t0))) {
    return sym("unk");
  } else {
    return sym("bad");
  }
}

/** Validates arguments of the six vector builtins in the default mono checker. */
export function xaVluMonoChkBi(hn: unknown, argc: unknown, args: unknown, env: unknown, state: unknown): unknown {
  const t0 = xaTypInferVal(nth(0n, args), env, state);
  const k0 = xaVluMonoVecKind(t0);
  if (al_eq(k0, sym("bad"))) {
    throw new Error(("Type error in " + (head(state) + (": argument to " + (hn + (" expected vector, got " + xaTypName(t0)))))));
  } else if ((al_equal(hn, "vec-append") && al_equal(argc, 2n))) {
    const t1 = xaTypInferVal(nth(1n, args), env, state);
    const k1 = xaVluMonoVecKind(t1);
    if (al_eq(k1, sym("bad"))) {
      throw new Error(("Type error in " + (head(state) + (": argument to vec-append expected vector, got " + xaTypName(t1)))));
    } else if ((stringp(k0) && stringp(k1) && (!(al_equal(k0, k1))))) {
      throw new Error(("Type error in " + (head(state) + (": argument to vec-append expected " + (k0 + (", got " + xaTypName(t1)))))));
    } else {
      return true;
    }
  } else if ((al_equal(hn, "vec-push") && al_equal(argc, 2n))) {
    const t1 = xaTypInferVal(nth(1n, args), env, state);
    if ((stringp(k0) &&
      (al_equal(k0, "f64-vec") || al_equal(k0, "f32-vec")) &&
      (!(al_truthy(xaTypCompatP(t1, "num")))))) {
      throw new Error(("Type error in " + (head(state) + (": argument to vec-push expected num, got " + xaTypName(t1)))));
    } else if ((stringp(k0) &&
      (!(al_equal(k0, "vec"))) &&
      (!(al_equal(k0, "f64-vec") || al_equal(k0, "f32-vec"))) &&
      (!(al_truthy(xaTypCompatP(t1, 1n)))))) {
      throw new Error(("Type error in " + (head(state) + (": argument to vec-push expected i64, got " + xaTypName(t1)))));
    } else {
      return true;
    }
  } else if ((al_equal(hn, "vec-sub") && al_equal(argc, 3n))) {
    const t1 = xaTypInferVal(nth(1n, args), env, state);
    const t2 = xaTypInferVal(nth(2n, args), env, state);
    if ((!(al_truthy(xaTypCompatP(t1, 1n))))) {
      throw new Error(("Type error in " + (head(state) + (": argument to vec-sub expected i64, got " + xaTypName(t1)))));
    } else if ((!(al_truthy(xaTypCompatP(t2, 1n))))) {
      throw new Error(("Type error in " + (head(state) + (": argument to vec-sub expected i64, got " + xaTypName(t2)))));
    } else {
      return true;
    }
  } else if (((al_equal(hn, "vec-take") || al_equal(hn, "vec-drop")) && al_equal(argc, 2n))) {
    const t1 = xaTypInferVal(nth(1n, args), env, state);
    if (al_truthy(xaTypCompatP(t1, 1n))) {
      return true;
    } else {
      throw new Error(("Type error in " + (head(state) + (": argument to " + (hn + (" expected i64, got " + xaTypName(t1)))))));
    }
  } else {
    return true;
  }
}

