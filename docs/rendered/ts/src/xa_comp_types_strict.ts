// [Alien pure view (ts) | 126 fns, 0 structs | 0 effectful]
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

/**
 * Binds every unbound unification variable inside expected type `t2` to a fresh unforgeable opaque rigid type
 * `("tp" (nil . "#ap:<gid>"))` rather than gradual `any`, so a `--strict-types` `apply` mismatch on a rigid or
 * heterogeneous argument never erases the callee's return type into `any` and never collides with user names.
 */
export function xaGtypAbsorbOpaqueDeep(t2: unknown, dyn: unknown): unknown {
  return xaGtypAbsorbOpaqueLoop([t2], head(dyn), tail(dyn), 0n);
}

/** Worker of `xa-gtyp-absorb-opaque-deep` over a worklist of type terms (bounded by 4x `xa-gtyp-size-lim` nodes). */
export function xaGtypAbsorbOpaqueLoop(stk: unknown, subst: unknown, gid: unknown, n: unknown): unknown {
  if ((stk === null)) {
    return cons(subst, gid);
  } else {
    const _c = xaGtypSizeChk(n, (4n * xaGtypSizeLim()));
    const t0 = xaGtypDeref(head(stk), subst);
    const rem = tail(stk);
    if ((pairp(t0) === null)) {
      return xaGtypAbsorbOpaqueLoop(rem, subst, gid, (n + 1n));
    } else if (al_equal(head(t0), "uv")) {
      return xaGtypAbsorbOpaqueLoop(rem, xaAvlPut(xaGtypUvKey(nth(1n, t0)), ["tp", cons(null, ("#ap:" + al_str(gid)))], subst), (gid + 1n), (n + 1n));
    } else if ((al_equal(head(t0), "g") || al_equal(head(t0), "m"))) {
      const lits = xaNthSafe(3n, t0);
      return xaGtypAbsorbOpaqueLoop(xaRevPrepend(nth(2n, t0), (pairp(lits) ? xaRevPrepend(lits, rem) : rem)), subst, gid, (n + 1n));
    } else if (al_equal(head(t0), "fn")) {
      return xaGtypAbsorbOpaqueLoop(cons(nth(2n, t0), xaRevPrepend(nth(1n, t0), rem)), subst, gid, (n + 1n));
    } else if (al_equal(head(t0), "h")) {
      const lits = xaNthSafe(2n, t0);
      return xaGtypAbsorbOpaqueLoop((pairp(lits) ? xaRevPrepend(lits, rem) : rem), subst, gid, (n + 1n));
    } else if ((al_equal(head(t0), "or") || al_equal(head(t0), "values"))) {
      return xaGtypAbsorbOpaqueLoop(xaRevPrepend(nth(1n, t0), rem), subst, gid, (n + 1n));
    } else if (al_equal(head(t0), "?")) {
      return xaGtypAbsorbOpaqueLoop(cons(nth(1n, t0), rem), subst, gid, (n + 1n));
    } else if (al_equal(head(t0), "u")) {
      return xaGtypAbsorbOpaqueLoop(cons(nth(1n, t0), cons(nth(2n, t0), rem)), subst, gid, (n + 1n));
    } else if (al_equal(head(t0), "vn")) {
      return xaGtypAbsorbOpaqueLoop(cons(nth(2n, t0), rem), subst, gid, (n + 1n));
    } else {
      return xaGtypAbsorbOpaqueLoop(rem, subst, gid, (n + 1n));
    }
  }
}

/**
 * Formats a rigid `"tp"` identifier: user names are strings, while derived opaque identifiers are `(root . path)` pairs
 * rendered in angle brackets (`<a#0>`, `<#ap:2>`) so diagnostics never visually alias user type-parameter names.
 */
export function xaGtypTpFmtName(nm: unknown): unknown {
  if (stringp(nm)) {
    return nm;
  } else if (pairp(nm)) {
    return ("<" + ((stringp(head(nm)) ? (head(nm) + tail(nm)) : tail(nm)) + ">"));
  } else {
    return "?";
  }
}

/**
 * Extracts the root user type-parameter name from a rigid `"tp"` identifier (`("a" . "#0#v")` -> `"a"`, `"a"` -> `"a"`),
 * so effect-carrying marks in `" ?efftp"` apply to values unpacked from a refined rigid type parameter.
 */
export function xaGtypTpRootName(nm: unknown): unknown {
  if (pairp(nm)) {
    if (stringp(head(nm))) {
      return head(nm);
    } else {
      return "";
    }
  } else if (stringp(nm)) {
    return nm;
  } else {
    return "";
  }
}

/** True when `t0` names a user struct or ADT in `" ?pidnoms"` whose declared fields transitively carry a typed `(pid M)`. */
export function xaGtypNomPidP(t0: unknown, subst: unknown): unknown {
  const tbl = ((subst === null) ? null : (subst.get(" ?pidnoms") ?? null));
  return (
    (!(tbl === null))
      ? (() => {
        const nm = xaGtypClaimNomName(t0);
        return (al_bool((!(nm === null))) && al_bool((!((tbl.get(nm) ?? null) === null))));
      })()
      : null
  );
}

/** `st0` with its typed-pid nominal table (`xa-gtyp-pid-noms` over `keys`) stored under `" ?pidnoms"` when non-empty. */
export function xaGtypWithPidNoms(keys: unknown, st0: unknown): unknown {
  const tbl = xaGtypPidNoms(keys, st0);
  if ((tbl === null)) {
    return st0;
  } else {
    return mapPut(st0, " ?pidnoms", tbl);
  }
}

/** Least-fixpoint table (`name -> t`) of user structs/ADTs whose declared fields transitively carry a typed `(pid M)`. */
export function xaGtypPidNoms(keys: unknown, st0: unknown): unknown {
  const decls = xaGtypClaimDecls(keys, st0, null);
  if ((decls === null)) {
    return null;
  } else {
    return xaGtypPidFix(decls, null);
  }
}

/** Fixpoint loop of `xa-gtyp-pid-noms`; terminates in at most one pass per declaration (cycle-safe on recursive nominals). */
export function xaGtypPidFix(decls: unknown, tbl: unknown): unknown {
  const r = xaGtypPidPass(decls, tbl, null, null);
  if (al_truthy(nth(0n, r))) {
    return xaGtypPidFix(nth(2n, r), nth(1n, r));
  } else {
    return tbl;
  }
}

/** One pass of `xa-gtyp-pid-fix`, returning `(moved-p tbl pending)`. */
export function xaGtypPidPass(decls: unknown, tbl: unknown, moved: unknown, pend: unknown): unknown {
  if ((decls === null)) {
    return [moved, tbl, pend];
  } else {
    const d = head(decls);
    const s0 = xaAvlPut(" ?pidnoms", tbl, null);
    if (al_truthy(xaGtypAnyTypedPidP(tail(d), s0))) {
      return xaGtypPidPass(tail(decls), xaAvlPut(head(d), true, tbl), true, pend);
    } else {
      return xaGtypPidPass(tail(decls), tbl, moved, cons(d, pend));
    }
  }
}

/** True when `t0` names a user struct or ADT in `" ?fnnoms"` whose declared fields transitively carry a function type. */
export function xaGtypNomFnP(t0: unknown, subst: unknown): unknown {
  const tbl = ((subst === null) ? null : (subst.get(" ?fnnoms") ?? null));
  return (
    (!(tbl === null))
      ? (() => {
        const nm = xaGtypClaimNomName(t0);
        return (al_bool((!(nm === null))) && al_bool((!((tbl.get(nm) ?? null) === null))));
      })()
      : null
  );
}

/** `st0` with its function-carrying nominal table (`xa-gtyp-fn-noms` over `keys`) stored under `" ?fnnoms"` when non-empty. */
export function xaGtypWithFnNoms(keys: unknown, st0: unknown): unknown {
  const tbl = xaGtypFnNoms(keys, st0);
  if ((tbl === null)) {
    return st0;
  } else {
    return mapPut(st0, " ?fnnoms", tbl);
  }
}

/** Least-fixpoint table (`name -> t`) of user structs/ADTs whose declared fields transitively carry a `fn` type. */
export function xaGtypFnNoms(keys: unknown, st0: unknown): unknown {
  const decls = xaGtypClaimDecls(keys, st0, null);
  if ((decls === null)) {
    return null;
  } else {
    return xaGtypFnFix(decls, null);
  }
}

/** Fixpoint loop of `xa-gtyp-fn-noms`; terminates in at most one pass per declaration (cycle-safe on recursive nominals). */
export function xaGtypFnFix(decls: unknown, tbl: unknown): unknown {
  const r = xaGtypFnPass(decls, tbl, null, null);
  if (al_truthy(nth(0n, r))) {
    return xaGtypFnFix(nth(2n, r), nth(1n, r));
  } else {
    return tbl;
  }
}

/** One pass of `xa-gtyp-fn-fix`, returning `(moved-p tbl pending)`. */
export function xaGtypFnPass(decls: unknown, tbl: unknown, moved: unknown, pend: unknown): unknown {
  if ((decls === null)) {
    return [moved, tbl, pend];
  } else {
    const d = head(decls);
    const s0 = xaAvlPut(" ?fnnoms", tbl, null);
    if (al_truthy(xaGtypAnyFnP(tail(d), s0))) {
      return xaGtypFnPass(tail(decls), xaAvlPut(head(d), true, tbl), true, pend);
    } else {
      return xaGtypFnPass(tail(decls), tbl, moved, cons(d, pend));
    }
  }
}

/** True when any type term in `ts` contains a function type (directly or inside a nominal's fields). */
export function xaGtypAnyFnP(ts: unknown, subst: unknown): unknown {
  if ((ts === null)) {
    return null;
  } else if (al_truthy(xaGtypTypeHasFnP(head(ts), subst))) {
    return true;
  } else {
    return xaGtypAnyFnP(tail(ts), subst);
  }
}

/** Explicit-stack walk testing whether any dereferenced node of a type term is a function type or a nominal carrying one. */
export function xaGtypTypeHasFnLoop(stk: unknown, subst: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const d = xaGtypDeref(head(stk), subst);
    const rem = tail(stk);
    if ((d === null)) {
      return xaGtypTypeHasFnLoop(rem, subst);
    } else if (stringp(d)) {
      if (al_truthy(xaGtypNomFnP(d, subst))) {
        return true;
      } else {
        return xaGtypTypeHasFnLoop(rem, subst);
      }
    } else if ((!pairp(d))) {
      return xaGtypTypeHasFnLoop(rem, subst);
    } else if (al_equal(head(d), "fn")) {
      return true;
    } else if ((al_equal(head(d), "g") || al_equal(head(d), "m"))) {
      if (al_truthy(xaGtypNomFnP(d, subst))) {
        return true;
      } else {
        const s1 = xaRevPrepend(nth(2n, d), rem);
        const lits = xaNthSafe(3n, d);
        const s2 = (pairp(lits) ? xaRevPrepend(lits, s1) : s1);
        return xaGtypTypeHasFnLoop(s2, subst);
      }
    } else if (al_equal(head(d), "h")) {
      const lits = xaNthSafe(2n, d);
      return xaGtypTypeHasFnLoop((pairp(lits) ? xaRevPrepend(lits, rem) : rem), subst);
    } else if ((al_equal(head(d), "?") && pairp(tail(d)))) {
      return xaGtypTypeHasFnLoop(cons(nth(1n, d), rem), subst);
    } else if (al_truthy(xaGtypOrP(d))) {
      return xaGtypTypeHasFnLoop(xaRevPrepend(nth(1n, d), rem), subst);
    } else if (al_truthy(xaGtypVnP(d))) {
      return xaGtypTypeHasFnLoop(cons(nth(2n, d), rem), subst);
    } else if ((al_equal(head(d), "u") && pairp(tail(tail(d))))) {
      return xaGtypTypeHasFnLoop(cons(nth(1n, d), cons(nth(2n, d), rem)), subst);
    } else if ((al_equal(head(d), "values") && pairp(tail(d)))) {
      return xaGtypTypeHasFnLoop(xaRevPrepend(nth(1n, d), rem), subst);
    } else {
      return xaGtypTypeHasFnLoop(rem, subst);
    }
  }
}

/** True iff type term `t0` contains a `fn` type directly or inside a container or user nominal's declared fields. */
export function xaGtypTypeHasFnP(t0: unknown, subst: unknown): unknown {
  const d = xaGtypDeref(t0, subst);
  if ((d === null)) {
    return null;
  } else if (stringp(d)) {
    return xaGtypNomFnP(d, subst);
  } else if ((!pairp(d))) {
    return null;
  } else {
    return xaGtypTypeHasFnLoop([d], subst);
  }
}

/** True when `t0` names a user struct or ADT in `" ?ntnoms"` whose declared fields transitively carry a newtype. */
export function xaGtypNomNtP(t0: unknown, st0: unknown): unknown {
  const tbl = ((st0 === null) ? null : xaSbGetVal(" ?ntnoms", st0));
  return (
    (!(tbl === null))
      ? (() => {
        const nm = xaGtypClaimNomName(t0);
        return (al_bool((!(nm === null))) && al_bool((!((tbl.get(nm) ?? null) === null))));
      })()
      : null
  );
}

/** `st0` with its newtype-carrying nominal table (`xa-gtyp-nt-noms` over `keys`) stored under `" ?ntnoms"` when non-empty. */
export function xaGtypWithNtNoms(keys: unknown, st0: unknown): unknown {
  if ((xaNteNeededP(st0) === null)) {
    return st0;
  } else {
    const tbl = xaGtypNtNoms(keys, st0);
    if ((tbl === null)) {
      return st0;
    } else {
      return mapPut(st0, " ?ntnoms", tbl);
    }
  }
}

/** Least-fixpoint table (`name -> t`) of user structs/ADTs whose declared fields transitively carry a nominal newtype. */
export function xaGtypNtNoms(keys: unknown, st0: unknown): unknown {
  const decls = xaGtypClaimDecls(keys, st0, null);
  if ((decls === null)) {
    return null;
  } else {
    return xaGtypNtFix(decls, null, st0);
  }
}

/** Fixpoint loop of `xa-gtyp-nt-noms`; terminates in at most one pass per declaration (cycle-safe on recursive nominals). */
export function xaGtypNtFix(decls: unknown, tbl: unknown, st0: unknown): unknown {
  const r = xaGtypNtPass(decls, tbl, st0, null, null);
  if (al_truthy(nth(0n, r))) {
    return xaGtypNtFix(nth(2n, r), nth(1n, r), st0);
  } else {
    return tbl;
  }
}

/** One pass of `xa-gtyp-nt-fix`, returning `(moved-p tbl pending)`. */
export function xaGtypNtPass(decls: unknown, tbl: unknown, st0: unknown, moved: unknown, pend: unknown): unknown {
  if ((decls === null)) {
    return [moved, tbl, pend];
  } else {
    const d = head(decls);
    const st1 = ((tbl === null) ? st0 : mapPut(st0, " ?ntnoms", tbl));
    if (al_truthy(xaGtypAnyNtP(tail(d), st1))) {
      return xaGtypNtPass(tail(decls), xaAvlPut(head(d), true, tbl), st0, true, pend);
    } else {
      return xaGtypNtPass(tail(decls), tbl, st0, moved, cons(d, pend));
    }
  }
}

/** True when any type term in `ts` contains a nominal newtype (directly or inside a nominal's declared fields). */
export function xaGtypAnyNtP(ts: unknown, st0: unknown): unknown {
  if ((ts === null)) {
    return null;
  } else if (al_truthy(xaGtypTypeHasNtP(head(ts), st0, null))) {
    return true;
  } else {
    return xaGtypAnyNtP(tail(ts), st0);
  }
}

/**
 * Explicit-stack walk testing whether any dereferenced node of a type term is an erased newtype (`nt:` code,
 * generic newtype application, or a user nominal whose declared fields transitively carry a newtype).
 */
export function xaGtypTypeHasNtLoop(stk: unknown, st0: unknown, subst: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const d = xaGtypDeref(head(stk), subst);
    const rem = tail(stk);
    if ((d === null)) {
      return xaGtypTypeHasNtLoop(rem, st0, subst);
    } else if (stringp(d)) {
      if ((al_truthy(xaNtCodeP(d)) || al_truthy(xaGtypNomNtP(d, st0)))) {
        return true;
      } else {
        return xaGtypTypeHasNtLoop(rem, st0, subst);
      }
    } else if ((!pairp(d))) {
      return xaGtypTypeHasNtLoop(rem, st0, subst);
    } else if ((al_equal(head(d), "g") || al_equal(head(d), "m"))) {
      if (((stringp(nth(1n, d)) && (!(xaNtRep(nth(1n, d), st0) === null))) ||
        al_truthy(xaGtypNomNtP(d, st0)))) {
        return true;
      } else {
        const s1 = xaRevPrepend(nth(2n, d), rem);
        const lits = xaNthSafe(3n, d);
        const s2 = (pairp(lits) ? xaRevPrepend(lits, s1) : s1);
        return xaGtypTypeHasNtLoop(s2, st0, subst);
      }
    } else if (al_equal(head(d), "h")) {
      const lits = xaNthSafe(2n, d);
      return xaGtypTypeHasNtLoop((pairp(lits) ? xaRevPrepend(lits, rem) : rem), st0, subst);
    } else if ((al_equal(head(d), "?") && pairp(tail(d)))) {
      return xaGtypTypeHasNtLoop(cons(nth(1n, d), rem), st0, subst);
    } else if (al_truthy(xaGtypOrP(d))) {
      return xaGtypTypeHasNtLoop(xaRevPrepend(nth(1n, d), rem), st0, subst);
    } else if (al_truthy(xaGtypVnP(d))) {
      return xaGtypTypeHasNtLoop(cons(nth(2n, d), rem), st0, subst);
    } else if ((al_equal(head(d), "u") && pairp(tail(tail(d))))) {
      return xaGtypTypeHasNtLoop(cons(nth(1n, d), cons(nth(2n, d), rem)), st0, subst);
    } else if ((al_equal(head(d), "fn") && pairp(tail(tail(d))))) {
      return xaGtypTypeHasNtLoop(cons(nth(2n, d), xaRevPrepend(nth(1n, d), rem)), st0, subst);
    } else if ((al_equal(head(d), "values") && pairp(tail(d)))) {
      return xaGtypTypeHasNtLoop(xaRevPrepend(nth(1n, d), rem), st0, subst);
    } else {
      return xaGtypTypeHasNtLoop(rem, st0, subst);
    }
  }
}

/**
 * True iff type term `t0` contains a nominal newtype anywhere inside it (directly or inside a user nominal's
 * declared fields; O(1) nil when the module declares no newtypes).
 */
export function xaGtypTypeHasNtP(t0: unknown, st0: unknown, subst: unknown): unknown {
  if ((xaNteNeededP(st0) === null)) {
    return null;
  } else {
    const d = xaGtypDeref(t0, subst);
    if ((d === null)) {
      return null;
    } else if (stringp(d)) {
      return al_or(xaNtCodeP(d), () => xaGtypNomNtP(d, st0));
    } else if ((!pairp(d))) {
      return null;
    } else {
      return xaGtypTypeHasNtLoop([d], st0, subst);
    }
  }
}

/** True when any type term in `ts` contains a nominal newtype under substitution `subst`. */
export function xaGtypAnyNtSubstP(ts: unknown, st0: unknown, subst: unknown): unknown {
  if ((ts === null)) {
    return null;
  } else if (al_truthy(xaGtypTypeHasNtP(head(ts), st0, subst))) {
    return true;
  } else {
    return xaGtypAnyNtSubstP(tail(ts), st0, subst);
  }
}

/**
 * True under `--strict-types` when either side of an incompatible join carries a nominal newtype, so the join
 * closes to `(or d1 d2)` instead of widening to gradual `any` (`ja`) and silently forging erased newtypes.
 */
export function xaGtypStrictNtSplitP(d1: unknown, d2: unknown, subst: unknown): unknown {
  return (
    al_truthy(xaGtypSubstStrictP(subst))
      ? (() => {
        const st0 = xaSbGetVal(" ?st0", subst);
        return (
          (!(st0 === null))
            ? al_or(xaGtypTypeHasNtP(d1, st0, subst), () => xaGtypTypeHasNtP(d2, st0, subst))
            : null
        );
      })()
      : null
  );
}

/** True under `--strict-types` when any slot type in `ts` carries a nominal newtype. */
export function xaGtypStrictAnyNtP(ts: unknown, subst: unknown): unknown {
  return (
    al_truthy(xaGtypSubstStrictP(subst))
      ? (() => {
        const st0 = xaSbGetVal(" ?st0", subst);
        return ((!(st0 === null)) ? xaGtypAnyNtSubstP(ts, st0, subst) : null);
      })()
      : null
  );
}

/**
 * True under `--strict-types` when type `r` carries a typed `(pid M)`, nominal newtype, or function type that
 * container/control-flow lookups must preserve instead of erasing to gradual `any`.
 */
export function xaGtypStrictKeepValP(r: unknown, subst: unknown): unknown {
  return (
    al_truthy(xaGtypSubstStrictP(subst))
      ? al_or(
        xaGtypTypeHasTypedPidP(r, subst),
        () => al_or(xaGtypStrictAnyNtP([r], subst), () => xaGtypTypeHasFnP(r, subst))
      )
      : null
  );
}

/** True under `--strict-types` when any type in `ts` carries a typed `(pid M)`, nominal newtype, or function type. */
export function xaGtypStrictAnyKeepP(ts: unknown, subst: unknown): unknown {
  return (
    al_truthy(xaGtypSubstStrictP(subst))
      ? al_or(
        xaGtypAnyTypedPidP(ts, subst),
        () => al_or(xaGtypStrictAnyNtP(ts, subst), () => xaGtypAnyFnP(ts, subst))
      )
      : null
  );
}

/** Extracts `(keys . vals)` from a list of pair types `("g" "pair" (K V))`, returning nil if any element is not a 2-slot pair. */
export function xaGtypPairListKvs(xs: unknown, subst: unknown, ks: unknown, vs: unknown): unknown {
  if ((xs === null)) {
    return cons(reverse(ks), reverse(vs));
  } else {
    const d = xaGtypDeref(head(xs), subst);
    if ((pairp(d) &&
      al_equal(head(d), "g") &&
      al_equal(nth(1n, d), "pair") &&
      al_equal(xaListLen(nth(2n, d)), 2n))) {
      return xaGtypPairListKvs(tail(xs), subst, cons(nth(0n, nth(2n, d)), ks), cons(nth(1n, nth(2n, d)), vs));
    } else {
      return null;
    }
  }
}

/**
 * Under `--strict-types`, types `(map-from-pairs xs)` on a heterogeneous pair list `("h" "list" lits)` by closing
 * the key and value unions into `(map K V)` instead of erasing to untyped `map`; returns nil when elements are not pairs.
 */
export function xaGtypMapFromPairsHlist(lits: unknown, state: unknown, dyn: unknown): unknown {
  const kvs = xaGtypPairListKvs(lits, head(dyn), null, null);
  if ((kvs === null)) {
    return null;
  } else {
    const kr = xaGtypCloseOrJoin(head(kvs), state, dyn);
    const vr = xaGtypCloseOrJoin(tail(kvs), state, tail(kr));
    return cons(["g", "map", [head(kr), head(vr)]], tail(vr));
  }
}

/** Joins two bare type names `d1` and `d2`, closing incompatible newtype joins to `(or d1 d2)` under `--strict-types`. */
export function xaGtypJoinStrsStrict(d1: unknown, d2: unknown, subst: unknown): unknown {
  const jr = xaGtypJoinStrs(d1, d2);
  if (((jr === null) && al_truthy(xaGtypStrictNtSplitP(d1, d2, subst)))) {
    return xaGtypMkOrIn([d1, d2], subst);
  } else {
    return xaGtypJoinKeepNeg(jr, d1, d2, subst);
  }
}

/** Returns the flow-refined kind string of a refined rigid type parameter `("tp" name kind)`, else `nil`. */
export function xaGtypTpRefKind(tp: unknown): unknown {
  if ((pairp(tp) && al_equal(head(tp), "tp") && stringp(xaNthSafe(2n, tp)))) {
    return nth(2n, tp);
  } else {
    return null;
  }
}

/**
 * Builds an unforgeable derived opaque identifier `(root . path)` (always a pair, never equal to any user type-parameter
 * string) from rigid parameter `tp` and suffix `sfx`.
 */
export function xaGtypTpDeriveId(tp: unknown, sfx: unknown): unknown {
  const nm = nth(1n, tp);
  if (pairp(nm)) {
    return cons(head(nm), (tail(nm) + sfx));
  } else {
    return cons(nm, sfx);
  }
}

/**
 * Builds an opaque rigid element type derived from rigid parameter `tp` and tag `sfx` (e.g. `"#0"`, `"#e"`, `"#v"`),
 * keeping unpacked container elements and call results closed against `send`, `(pid M)`, and concrete forging.
 */
export function xaGtypTpElem(tp: unknown, sfx: unknown): unknown {
  return ["tp", xaGtypTpDeriveId(tp, sfx)];
}

/** Builds a derived opaque container rigid type with flow-refined kind `rk` (e.g. `"vec"`, `"map"`, `"pair"`, `"pvec"`). */
export function xaGtypTpDerived(tp: unknown, sfx: unknown, rk: unknown): unknown {
  return ["tp", xaGtypTpDeriveId(tp, sfx), rk];
}

/**
 * True when refined kind `rk` is a scalar, packed numeric vector, or verified-safe concrete struct/ADT that cannot
 * carry an untyped `(pid M)` or closure payload, so directional upcasting and same-kind joins stay sound.
 */
export function xaGtypTpScalarRefP(rk: unknown): unknown {
  return (
    stringp(rk)
      ? al_or(
        xaStrIn(
          rk,
          "nil",
          "i64",
          "int",
          "num",
          "f64",
          "str",
          "sym",
          "slice",
          "strbuf",
          "ext-bytes",
          "mut-bytes",
          "i64-vec",
          "f64-vec",
          "f32-vec",
          "i32-vec",
          "u8-vec"
        ),
        () => xaTypIsStructP(rk)
      )
      : null
  );
}

/**
 * True when refined kind `rk` is a polymorphic container or callable (`pair`, `vec`, `map`, `pvec`, `future`, `fn`)
 * whose unpacked elements/results must stay opaque rigid types rather than erasing to gradual `any`.
 */
export function xaGtypTpPolyRefP(rk: unknown): unknown {
  return (stringp(rk) ? xaStrIn(rk, "pair", "vec", "map", "pvec", "future", "fn") : null);
}

/**
 * True when `d` is an opaque derived element `("tp" (root . path))` or a polymorphic container/callable-refined rigid
 * parameter `("tp" a kind)`, whose incompatible branch joins must stay closed unions under `--strict-types`.
 */
export function xaGtypTpClosedJoinP(d: unknown): unknown {
  return (
    pairp(d)
      ? (
        al_equal(head(d), "tp")
          ? al_or(xaGtypTpPolyRefP(xaGtypTpRefKind(d)), () => pairp(nth(1n, d)))
          : null
      )
      : null
  );
}

/**
 * Structural container view of a polymorphic refined rigid parameter `tp` against expected type `dk0`: under
 * `--strict-types` (`strict-p`), binds open element variables to unforgeable opaque derived rigid types instead of
 * absorbing `any`; in gradual mode, keeps `any` element slots for box-idiom parity (`"fn"` never upcasts to `(fn ...)`).
 */
export function xaGtypTpPolyView(tp: unknown, dk0: unknown, strictP: unknown): unknown {
  const rk = xaGtypTpRefKind(tp);
  if (al_equal(rk, "pair")) {
    if ((pairp(dk0) && al_equal(head(dk0), "g") && al_equal(nth(1n, dk0), "pair"))) {
      return [
        "g",
        "pair",
        (al_truthy(strictP) ? [xaGtypTpElem(tp, "#0"), xaGtypTpElem(tp, "#1")] : [null, null])
      ];
    } else {
      return ["g", "list", [(al_truthy(strictP) ? xaGtypTpElem(tp, "#e") : null)]];
    }
  } else if (al_equal(rk, "vec")) {
    return ["g", "vec", [(al_truthy(strictP) ? xaGtypTpElem(tp, "#e") : null)]];
  } else if (al_equal(rk, "map")) {
    return ["g", "map", (al_truthy(strictP) ? [xaGtypTpElem(tp, "#k"), xaGtypTpElem(tp, "#v")] : [null, null])];
  } else if (al_equal(rk, "pvec")) {
    return ["g", "pvec", [(al_truthy(strictP) ? xaGtypTpElem(tp, "#e") : null)]];
  } else if (al_equal(rk, "future")) {
    return ["g", "future", [(al_truthy(strictP) ? xaGtypTpElem(tp, "#v") : null)]];
  } else {
    return null;
  }
}

/**
 * Join two function types `d1`/`d2`: rejects unequal arities under `--strict-types`, meets parameters contravariantly,
 * joins effects, and continues on returns.
 */
export function xaGtypJoinFn(d1: unknown, d2: unknown, subst: unknown, kstk: unknown, dyn: unknown, n1: unknown, strictP: unknown): unknown {
  const p1 = nth(1n, d1);
  const p2 = nth(1n, d2);
  if ((!(al_equal(xaListLen(p1), xaListLen(p2))))) {
    throw new Error(("Strict type error: branches join function types " + (xaGtypFmtEval(d1, subst, null) + (" and " + (xaGtypFmtEval(d2, subst, null) + " with different arities")))));
  } else {
    const je = xaGtypJoinEff(xaGtypFnEff(d1), xaGtypFnEff(d2));
    const mp = xaGtypMeetParamList(p1, p2, dyn, null);
    if ((!(mp === null))) {
      return xaGtypJoinEval(nth(2n, d1), nth(2n, d2), cons([2n, head(mp), je], kstk), tail(mp), n1, strictP);
    } else if (al_truthy(xaGtypSubstStrictP(subst))) {
      throw new Error(("Strict type error: branches join function types " + (xaGtypFmtEval(d1, subst, null) + (" and " + (xaGtypFmtEval(d2, subst, null) + " whose parameter types admit no common argument")))));
    } else {
      return xaGtypJoinCont(xaGtypJoinKeepNeg("fn", d1, d2, subst), kstk, dyn, n1, strictP);
    }
  }
}

/**
 * Explicit-stack verifier checking whether a concrete non-generic struct/ADT has only closed, pid-free,
 * function-free, future-free, effect-free field types across nested nominals so compiler-generated `<base>-p` can
 * soundly refine a rigid `("tp" a)` or `("tp" a "vec")` to `("tp" a "struct:<base>")`.
 */
export function xaGtypStructTpSafeLoop(stk: unknown, st0: unknown, subst: unknown, seen: unknown, n: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else if ((n > xaGtypSizeLim())) {
    return null;
  } else {
    const t0 = xaGtypDeref(head(stk), subst);
    const rem = tail(stk);
    if (((t0 === null) || al_equal(t0, "__err__") || al_equal(t0, "__het__"))) {
      return null;
    } else if (stringp(t0)) {
      if (al_truthy(xaStrIn(
        t0,
        "i64",
        "int",
        "num",
        "f64",
        "bool",
        "str",
        "sym",
        "slice",
        "strbuf",
        "ext-bytes",
        "mut-bytes",
        "nil",
        "i64-vec",
        "f64-vec",
        "f32-vec",
        "i32-vec",
        "u8-vec"
      ))) {
        return xaGtypStructTpSafeLoop(rem, st0, subst, seen, (n + 1n));
      } else if (al_truthy(xaTypIsStructP(t0))) {
        const nm = al_sub(t0, 7n, al_len(t0));
        if (al_truthy(xaSbHasP(nm, seen))) {
          return xaGtypStructTpSafeLoop(rem, st0, subst, seen, (n + 1n));
        } else if (al_truthy(xaGtypNomClaimP(t0, subst))) {
          return null;
        } else {
          const tm = ((st0 === null) ? null : xaSbGetVal((" ?typmeta:" + nm), st0));
          if (((tm === null) || (nth(0n, tm) > 0n))) {
            return null;
          } else {
            const raws = (al_truthy(nth(3n, tm)) ? xaDataVarsRawTypes(nth(2n, tm), null) : nth(2n, tm));
            const fts = xaGtypRawList(raws, null, st0, null);
            return xaGtypStructTpSafeLoop(xaRevPrepend(fts, rem), st0, subst, xaSbPut(nm, true, seen), (n + 1n));
          }
        }
      } else {
        return null;
      }
    } else if ((!pairp(t0))) {
      return null;
    } else if (al_equal(head(t0), "?")) {
      return xaGtypStructTpSafeLoop(cons(nth(1n, t0), rem), st0, subst, seen, (n + 1n));
    } else if (al_truthy(xaGtypOrP(t0))) {
      return xaGtypStructTpSafeLoop(xaRevPrepend(nth(1n, t0), rem), st0, subst, seen, (n + 1n));
    } else if (al_truthy(xaGtypVnP(t0))) {
      return xaGtypStructTpSafeLoop(cons(nth(2n, t0), rem), st0, subst, seen, (n + 1n));
    } else if ((al_equal(head(t0), "g") || al_equal(head(t0), "m"))) {
      const nm = nth(1n, t0);
      const as = nth(2n, t0);
      if (al_truthy(xaStrIn(nm, "pid", "future"))) {
        return null;
      } else if (al_truthy(xaStrIn(nm, "list", "vec", "pvec", "map", "pair", "tuple"))) {
        return xaGtypStructTpSafeLoop(xaRevPrepend(as, rem), st0, subst, seen, (n + 1n));
      } else if (al_truthy(xaGtypNomClaimP(t0, subst))) {
        return null;
      } else if (al_truthy(xaSbHasP(nm, seen))) {
        return xaGtypStructTpSafeLoop(xaRevPrepend(as, rem), st0, subst, seen, (n + 1n));
      } else {
        const tm = ((st0 === null) ? null : xaSbGetVal((" ?typmeta:" + nm), st0));
        if (((tm === null) || al_truthy(xaGtypTparamsHasEffP(nth(1n, tm))) || (xaListLen(as) < nth(0n, tm)))) {
          return null;
        } else {
          const tmap = xaTaBindSubmap(nth(1n, tm), as, null);
          const raws = (al_truthy(nth(3n, tm)) ? xaDataVarsRawTypes(nth(2n, tm), null) : nth(2n, tm));
          const fts = xaGtypRawList(raws, tmap, st0, null);
          return xaGtypStructTpSafeLoop(xaRevPrepend(fts, xaRevPrepend(as, rem)), st0, subst, xaSbPut(nm, true, seen), (n + 1n));
        }
      }
    } else {
      return null;
    }
  }
}

/**
 * Reports whether compiler-generated `<base>-p` may refine a rigid `("tp" a)` or `("tp" a "vec")` to
 * `("tp" a "struct:<base>")`: `base` must be concrete (non-generic) with no effect claims, pids, closures,
 * futures, `any`, or bare containers anywhere in its transitive layout.
 */
export function xaGtypStructTpNarrowOkP(base: unknown, st0: unknown, subst: unknown): unknown {
  return xaGtypStructTpSafeLoop([("struct:" + base)], st0, subst, null, 0n);
}

/**
 * Maps a non-`pid` 1-arg builtin type predicate to the flow-refined kind string stored on `("tp" a kind)`;
 * returns `nil` for `pidp` (keeping `(pid M)` closed against generic erasure). `numberp` tests exact integers
 * (fixnum or BigInt, excluding `f64`), so it refines rigid type parameters to `"int"`; only `fixnump` yields `"i64"`.
 */
export function xaGtypTpPredKind(bn: unknown): unknown {
  if ((al_equal(bn, "vecp") || al_equal(bn, "__xa_plain_vec_p"))) {
    return "vec";
  } else if (al_equal(bn, "pairp")) {
    return "pair";
  } else if (al_equal(bn, "stringp")) {
    return "str";
  } else if (al_equal(bn, "fixnump")) {
    return "i64";
  } else if (al_equal(bn, "integerp")) {
    return "int";
  } else if (al_equal(bn, "numberp")) {
    return "int";
  } else if (al_equal(bn, "f64p")) {
    return "f64";
  } else if (al_equal(bn, "symbolp")) {
    return "sym";
  } else if (al_equal(bn, "slicep")) {
    return "slice";
  } else if (al_equal(bn, "strbufp")) {
    return "strbuf";
  } else if (al_equal(bn, "ext-bytes-p")) {
    return "ext-bytes";
  } else if (al_equal(bn, "mut-bytes-p")) {
    return "mut-bytes";
  } else if (al_equal(bn, "i64-vecp")) {
    return "i64-vec";
  } else if (al_equal(bn, "f64-vecp")) {
    return "f64-vec";
  } else if (al_equal(bn, "f32-vecp")) {
    return "f32-vec";
  } else if (al_equal(bn, "i32-vecp")) {
    return "i32-vec";
  } else if (al_equal(bn, "u8-vecp")) {
    return "u8-vec";
  } else if (al_equal(bn, "pvecp")) {
    return "pvec";
  } else if (al_equal(bn, "mapp")) {
    return "map";
  } else if (al_equal(bn, "functionp")) {
    return "fn";
  } else if (al_equal(bn, "futurep")) {
    return "future";
  } else {
    return null;
  }
}

/**
 * `--strict-types` closure of generic instantiation (rev sol2-r61 MED-2 & rev-1-r57 MED-3): unification binds a type
 * variable on first sight and only checks later arguments gradually against it, so `(pick c (self) p)` with
 * `p : (pid i64)` bound `a` to the bare `pid` of `(self)`, erasing the protocol of the result. When an argument
 * carries a typed pid, every variable whose binding holds a bare `pid` where an argument supplies `(pid M)` (across
 * containers, `fn`, `tuple`/`vec`, `or`, `values`, and `(? ...)`) is rebound to their strict join (the typed protocol
 * wins, as in container and branch joins), and the call is re-checked under the new bindings, so two different
 * protocols meeting through `(self)` are rejected as they are in any other argument order.
 */
export function xaGtypStrictPidFix(hn: unknown, args: unknown, exps: unknown, state: unknown, dyn: unknown): unknown {
  if ((al_truthy(al_vec_ref(state, 10n)) && al_truthy(xaGtypAnyTypedPidP(args, head(dyn))))) {
    const rb = xaGtypStrictPidRebindLoop(reverse(xaGtypPushPairs(args, exps, null)), dyn, 0n, null);
    if ((head(rb) === null)) {
      return dyn;
    } else {
      const dyn1 = tail(rb);
      const dyn1r = cons(xaAvlPut(" ?spid_rechk", true, head(dyn1)), tail(dyn1));
      const r = xaGtypArgPairsFit(args, exps, dyn1r, 0n);
      if ((head(r) < 0n)) {
        return cons(xaAvlPut(" ?spid_rechk", null, head(tail(r))), tail(tail(r)));
      } else {
        return xaGtypChkArgPairsRaise(hn, args, exps, state, dyn1r);
      }
    }
  } else {
    return dyn;
  }
}

/** True when any type term in `ts` contains a typed actor handle `(pid M)` (see `xa-gtyp-type-has-typed-pid-p`). */
export function xaGtypAnyTypedPidP(ts: unknown, subst: unknown): unknown {
  if ((ts === null)) {
    return null;
  } else if (al_truthy(xaGtypTypeHasTypedPidP(head(ts), subst))) {
    return true;
  } else {
    return xaGtypAnyTypedPidP(tail(ts), subst);
  }
}

/**
 * Follows a unification-variable chain from `tp` to its last variable (the one holding a non-variable binding or
 * none), or nil when `tp` is not a variable.
 */
export function xaGtypDerefLastUv(tp: unknown, subst: unknown): unknown {
  if ((pairp(tp) && al_equal(head(tp), "uv"))) {
    const val = (subst.get(xaGtypUvKey(nth(1n, tp))) ?? null);
    if ((pairp(val) && al_equal(head(val), "uv"))) {
      return xaGtypDerefLastUv(val, subst);
    } else {
      return tp;
    }
  } else {
    return null;
  }
}

/** Pushes `(da . k)` for every union member `k` in `ks` compatible with `da` under `dyn` onto `stk`. */
export function xaGtypPushOrCompatLoop(da: unknown, ks: unknown, dyn: unknown, stk: unknown): unknown {
  if ((ks === null)) {
    return stk;
  } else {
    const k = head(ks);
    if (al_truthy(head(xaGtypCompatOne(da, k, dyn)))) {
      return xaGtypPushOrCompatLoop(da, tail(ks), dyn, cons(cons(da, k), stk));
    } else {
      return xaGtypPushOrCompatLoop(da, tail(ks), dyn, stk);
    }
  }
}

/** Pushes compatible `(d . k)` pairs for every typed-pid-carrying member `d` of union `ds` against union `ks`. */
export function xaGtypPushOrPairsLoop(ds: unknown, ks: unknown, dyn: unknown, stk: unknown): unknown {
  if ((ds === null)) {
    return stk;
  } else {
    const d = head(ds);
    if (al_truthy(xaGtypTypeHasTypedPidP(d, head(dyn)))) {
      return xaGtypPushOrPairsLoop(tail(ds), ks, dyn, xaGtypPushOrCompatLoop(d, ks, dyn, stk));
    } else {
      return xaGtypPushOrPairsLoop(tail(ds), ks, dyn, stk);
    }
  }
}

/**
 * Explicit-stack walk of `(actual . expected)` argument pairs for `xa-gtyp-strict-pid-fix`: descends through matching
 * `(? T)`, `fn`, `values`, `or`, `tuple`/`vec`/`h`, `list`/`pair` and generic container shapes, and rebinds each type
 * variable of the expected side whose binding holds a bare `pid` while the actual side holds a typed pid to their
 * `xa-gtyp-strict-pid-merge2` join. Returns `(changed . dyn)`; bounded by `xa-gtyp-size-lim` visited pairs.
 */
export function xaGtypStrictPidRebindLoop(stk: unknown, dyn: unknown, n: unknown, chg: unknown): unknown {
  if (((stk === null) || (n > xaGtypSizeLim()))) {
    return cons(chg, dyn);
  } else {
    const pr = head(stk);
    const rem = tail(stk);
    const subst = head(dyn);
    const ta = head(pr);
    const tk = tail(pr);
    const da = xaGtypDeref(ta, subst);
    if (((ta === null) || (tk === null) || (da === null))) {
      return xaGtypStrictPidRebindLoop(rem, dyn, (n + 1n), chg);
    } else if ((pairp(tk) && al_equal(head(tk), "uv"))) {
      const lv = xaGtypDerefLastUv(tk, subst);
      const b = xaGtypDeref(tk, subst);
      if (((b === null) || al_truthy(xaGtypOpenUvP(b)))) {
        return xaGtypStrictPidRebindLoop(rem, dyn, (n + 1n), chg);
      } else if ((al_truthy(xaGtypTypeHasBarePidP(b, subst)) && al_truthy(xaGtypTypeHasTypedPidP(da, subst)))) {
        const mr = xaGtypStrictPidMerge2(da, b, b, dyn, true);
        if (((!(head(mr) === null)) && al_truthy(xaGtypTypeHasTypedPidP(head(mr), head(tail(mr)))))) {
          return xaGtypStrictPidRebindLoop(rem, cons(xaAvlPut(xaGtypUvKey(nth(1n, lv)), head(mr), head(tail(mr))), tail(tail(mr))), (n + 1n), true);
        } else {
          return xaGtypStrictPidRebindLoop(rem, dyn, (n + 1n), chg);
        }
      } else {
        return xaGtypStrictPidRebindLoop(cons(cons(da, b), rem), dyn, (n + 1n), chg);
      }
    } else if ((!pairp(tk))) {
      return xaGtypStrictPidRebindLoop(rem, dyn, (n + 1n), chg);
    } else if (al_equal(head(tk), "?")) {
      return xaGtypStrictPidRebindLoop(cons(cons(((pairp(da) && al_equal(head(da), "?")) ? nth(1n, da) : da), nth(1n, tk)), rem), dyn, (n + 1n), chg);
    } else if (al_truthy(xaGtypOrP(tk))) {
      const nstk = (
        al_truthy(xaGtypOrP(da))
          ? xaGtypPushOrPairsLoop(nth(1n, da), nth(1n, tk), dyn, rem)
          : xaGtypPushOrCompatLoop(da, nth(1n, tk), dyn, rem)
      );
      return xaGtypStrictPidRebindLoop(nstk, dyn, (n + 1n), chg);
    } else if ((!pairp(da))) {
      return xaGtypStrictPidRebindLoop(rem, dyn, (n + 1n), chg);
    } else if (al_truthy(xaGtypOrP(da))) {
      return xaGtypStrictPidRebindLoop(xaAirOptKdAddRefAliases(nth(1n, da), tk, rem), dyn, (n + 1n), chg);
    } else if ((al_equal(head(tk), "fn") &&
      al_equal(head(da), "fn") &&
      al_equal(xaListLen(nth(1n, tk)), xaListLen(nth(1n, da))))) {
      return xaGtypStrictPidRebindLoop(cons(cons(nth(2n, da), nth(2n, tk)), xaGtypPushPairs(nth(1n, da), nth(1n, tk), rem)), dyn, (n + 1n), chg);
    } else if ((al_equal(head(tk), "values") &&
      al_equal(head(da), "values") &&
      al_equal(xaListLen(nth(1n, tk)), xaListLen(nth(1n, da))))) {
      return xaGtypStrictPidRebindLoop(xaGtypPushPairs(nth(1n, da), nth(1n, tk), rem), dyn, (n + 1n), chg);
    } else if (((al_equal(head(tk), "g") || al_equal(head(tk), "m")) &&
      (al_equal(head(da), "g") || al_equal(head(da), "m")) &&
      al_equal(nth(1n, tk), nth(1n, da)) &&
      al_equal(xaListLen(nth(2n, tk)), xaListLen(nth(2n, da))))) {
      return xaGtypStrictPidRebindLoop(xaGtypPushPairs(nth(2n, da), nth(2n, tk), rem), dyn, (n + 1n), chg);
    } else if ((al_equal(head(tk), "g") &&
      al_equal(nth(1n, tk), "tuple") &&
      al_equal(head(da), "h") &&
      al_equal(nth(1n, da), "vec"))) {
      const lits = xaNthSafe(2n, da);
      const es = nth(2n, tk);
      return xaGtypStrictPidRebindLoop((
        (pairp(lits) && al_equal(xaListLen(lits), xaListLen(es)))
          ? xaGtypPushPairs(lits, es, rem)
          : rem
      ), dyn, (n + 1n), chg);
    } else if ((al_equal(head(tk), "g") &&
      al_equal(nth(1n, tk), "tuple") &&
      al_equal(head(da), "g") &&
      al_equal(nth(1n, da), "vec"))) {
      const lits = xaNthSafe(3n, da);
      const es = nth(2n, tk);
      return xaGtypStrictPidRebindLoop(((pairp(lits) && al_equal(xaListLen(lits), xaListLen(es))) ? xaGtypPushPairs(lits, es, rem) : (pairp(nth(2n, da)) ? xaTrdynPushMs(head(nth(2n, da)), es, rem) : rem)), dyn, (n + 1n), chg);
    } else if ((al_equal(head(tk), "g") &&
      al_equal(nth(1n, tk), "vec") &&
      al_equal(xaListLen(nth(2n, tk)), 1n) &&
      al_equal(head(da), "g") &&
      al_equal(nth(1n, da), "tuple"))) {
      return xaGtypStrictPidRebindLoop(xaAirOptKdAddRefAliases(nth(2n, da), head(nth(2n, tk)), rem), dyn, (n + 1n), chg);
    } else if ((al_equal(head(tk), "g") &&
      (al_equal(nth(1n, tk), "vec") || al_equal(nth(1n, tk), "list")) &&
      al_equal(xaListLen(nth(2n, tk)), 1n) &&
      al_equal(head(da), "h") &&
      al_equal(nth(1n, da), nth(1n, tk)) &&
      pairp(xaNthSafe(2n, da)))) {
      return xaGtypStrictPidRebindLoop(xaAirOptKdAddRefAliases(nth(2n, da), head(nth(2n, tk)), rem), dyn, (n + 1n), chg);
    } else if ((al_equal(head(tk), "g") &&
      al_equal(nth(1n, tk), "list") &&
      al_equal(xaListLen(nth(2n, tk)), 1n) &&
      al_equal(head(da), "g") &&
      al_equal(nth(1n, da), "pair") &&
      al_equal(xaListLen(nth(2n, da)), 2n))) {
      return xaGtypStrictPidRebindLoop(cons(cons(nth(0n, nth(2n, da)), nth(0n, nth(2n, tk))), cons(cons(nth(1n, nth(2n, da)), tk), rem)), dyn, (n + 1n), chg);
    } else {
      return xaGtypStrictPidRebindLoop(rem, dyn, (n + 1n), chg);
    }
  }
}

/**
 * True when non-union `da` (carrying a typed pid) matches at least one member of union `ks` yet every compatible
 * member of `ks` erases a typed pid to bare `pid` (no preserving member such as `(pid M)` itself accepts `da`).
 */
export function xaGtypStrictPidOrErasedP(da: unknown, ks: unknown, dyn: unknown, anyHit: unknown): unknown {
  if ((ks === null)) {
    return anyHit;
  } else {
    const k = head(ks);
    if (al_truthy(head(xaGtypCompatOne(da, k, dyn)))) {
      if (al_truthy(xaGtypStrictPidBareErasureLoop([cons(da, k)], dyn, 0n))) {
        return xaGtypStrictPidOrErasedP(da, tail(ks), dyn, true);
      } else {
        return null;
      }
    } else {
      return xaGtypStrictPidOrErasedP(da, tail(ks), dyn, anyHit);
    }
  }
}

/**
 * Explicit-stack walk detecting `--strict-types` typed-pid erasure into bare `pid` across direct calls, containers,
 * `values`, `tuple`/`vec`/`h`, `or`, and contravariant `fn` parameters (closing `M12`/`M40` generic `(fn (a) a)`
 * closures instantiated on `(self)` as well as higher-order contravariant erasure).
 */
export function xaGtypStrictPidBareErasureLoop(stk: unknown, dyn: unknown, n: unknown): unknown {
  if (((stk === null) || (n > xaGtypSizeLim()))) {
    return null;
  } else {
    const pr = head(stk);
    const rem = tail(stk);
    const subst = head(dyn);
    const da = xaGtypDeref(head(pr), subst);
    const dk = xaGtypDeref(tail(pr), subst);
    if (((da === null) || (dk === null))) {
      return xaGtypStrictPidBareErasureLoop(rem, dyn, (n + 1n));
    } else if ((al_equal(dk, "pid") && al_truthy(xaGtypTypeHasTypedPidP(da, subst)))) {
      return true;
    } else if ((pairp(dk) && al_equal(head(dk), "?"))) {
      return xaGtypStrictPidBareErasureLoop(cons(cons(((pairp(da) && al_equal(head(da), "?")) ? nth(1n, da) : da), nth(1n, dk)), rem), dyn, (n + 1n));
    } else if ((pairp(da) && al_equal(head(da), "?"))) {
      return xaGtypStrictPidBareErasureLoop(cons(cons(nth(1n, da), dk), rem), dyn, (n + 1n));
    } else if (al_truthy(xaGtypOrP(da))) {
      return xaGtypStrictPidBareErasureLoop(xaAirOptKdAddRefAliases(nth(1n, da), dk, rem), dyn, (n + 1n));
    } else if (al_truthy(xaGtypOrP(dk))) {
      if ((al_truthy(xaGtypTypeHasTypedPidP(da, subst)) &&
        al_truthy(xaGtypStrictPidOrErasedP(da, nth(1n, dk), dyn, null)))) {
        return true;
      } else {
        return xaGtypStrictPidBareErasureLoop(rem, dyn, (n + 1n));
      }
    } else if (((!pairp(da)) || (!pairp(dk)))) {
      return xaGtypStrictPidBareErasureLoop(rem, dyn, (n + 1n));
    } else if ((al_equal(head(da), "fn") &&
      al_equal(head(dk), "fn") &&
      al_equal(xaListLen(nth(1n, da)), xaListLen(nth(1n, dk))))) {
      return xaGtypStrictPidBareErasureLoop(cons(cons(nth(2n, da), nth(2n, dk)), xaGtypPushPairs(nth(1n, dk), nth(1n, da), rem)), dyn, (n + 1n));
    } else if ((al_equal(head(da), "values") &&
      al_equal(head(dk), "values") &&
      al_equal(xaListLen(nth(1n, da)), xaListLen(nth(1n, dk))))) {
      return xaGtypStrictPidBareErasureLoop(xaGtypPushPairs(nth(1n, da), nth(1n, dk), rem), dyn, (n + 1n));
    } else if (((al_equal(head(da), "g") || al_equal(head(da), "m")) &&
      (al_equal(head(dk), "g") || al_equal(head(dk), "m")) &&
      al_equal(nth(1n, da), nth(1n, dk)) &&
      al_equal(xaListLen(nth(2n, da)), xaListLen(nth(2n, dk))))) {
      return xaGtypStrictPidBareErasureLoop(xaGtypPushPairs(nth(2n, da), nth(2n, dk), rem), dyn, (n + 1n));
    } else if ((al_equal(head(dk), "g") &&
      al_equal(nth(1n, dk), "tuple") &&
      al_equal(head(da), "h") &&
      al_equal(nth(1n, da), "vec"))) {
      const lits = xaNthSafe(2n, da);
      const es = nth(2n, dk);
      return xaGtypStrictPidBareErasureLoop((
        (pairp(lits) && al_equal(xaListLen(lits), xaListLen(es)))
          ? xaGtypPushPairs(lits, es, rem)
          : rem
      ), dyn, (n + 1n));
    } else if ((al_equal(head(dk), "g") &&
      al_equal(nth(1n, dk), "tuple") &&
      al_equal(head(da), "g") &&
      al_equal(nth(1n, da), "vec"))) {
      const lits = xaNthSafe(3n, da);
      const es = nth(2n, dk);
      return xaGtypStrictPidBareErasureLoop(((pairp(lits) && al_equal(xaListLen(lits), xaListLen(es))) ? xaGtypPushPairs(lits, es, rem) : (pairp(nth(2n, da)) ? xaTrdynPushMs(head(nth(2n, da)), es, rem) : rem)), dyn, (n + 1n));
    } else if ((al_equal(head(dk), "g") &&
      al_equal(nth(1n, dk), "vec") &&
      al_equal(xaListLen(nth(2n, dk)), 1n) &&
      al_equal(head(da), "g") &&
      al_equal(nth(1n, da), "tuple"))) {
      return xaGtypStrictPidBareErasureLoop(xaAirOptKdAddRefAliases(nth(2n, da), head(nth(2n, dk)), rem), dyn, (n + 1n));
    } else if ((al_equal(head(dk), "g") &&
      (al_equal(nth(1n, dk), "vec") || al_equal(nth(1n, dk), "list")) &&
      al_equal(xaListLen(nth(2n, dk)), 1n) &&
      al_equal(head(da), "h") &&
      al_equal(nth(1n, da), nth(1n, dk)) &&
      pairp(xaNthSafe(2n, da)))) {
      return xaGtypStrictPidBareErasureLoop(xaAirOptKdAddRefAliases(nth(2n, da), head(nth(2n, dk)), rem), dyn, (n + 1n));
    } else if ((al_equal(head(dk), "g") &&
      al_equal(nth(1n, dk), "list") &&
      al_equal(xaListLen(nth(2n, dk)), 1n) &&
      al_equal(head(da), "g") &&
      al_equal(nth(1n, da), "pair") &&
      al_equal(xaListLen(nth(2n, da)), 2n))) {
      return xaGtypStrictPidBareErasureLoop(cons(cons(nth(0n, nth(2n, da)), nth(0n, nth(2n, dk))), cons(cons(nth(1n, nth(2n, da)), dk), rem)), dyn, (n + 1n));
    } else if ((al_equal(head(dk), "g") &&
      al_equal(nth(1n, dk), "pair") &&
      al_equal(xaListLen(nth(2n, dk)), 2n) &&
      al_equal(head(da), "g") &&
      al_equal(nth(1n, da), "list") &&
      al_equal(xaListLen(nth(2n, da)), 1n))) {
      return xaGtypStrictPidBareErasureLoop(cons(cons(nth(0n, nth(2n, da)), nth(0n, nth(2n, dk))), cons(cons(da, nth(1n, nth(2n, dk))), rem)), dyn, (n + 1n));
    } else {
      return xaGtypStrictPidBareErasureLoop(rem, dyn, (n + 1n));
    }
  }
}

/**
 * Under `--strict-types`, rejects passing a typed `(pid M)` (or a container/closure carrying one) into a non-builtin
 * function or closure parameter of bare `pid` (or contravariantly passing `(fn (pid) ...)` where `(fn ((pid M)) ...)`
 * is expected).
 */
export function xaGtypStrictPidChkErasure(hn: unknown, args: unknown, exps: unknown, state: unknown, dyn: unknown): unknown {
  if (((al_vec_ref(state, 10n) === null) || (args === null) || (exps === null))) {
    return true;
  } else {
    const ta = head(args);
    const tk = head(exps);
    if (((!(ta === null)) &&
      (!(tk === null)) &&
      al_truthy(xaGtypStrictPidBareErasureLoop([cons(ta, tk)], dyn, 0n)))) {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to " + (hn + (" expected " + (xaGtypFmtEval(tk, head(dyn), null) + (", got " + xaGtypFmtEval(ta, head(dyn), null)))))))));
    } else {
      return xaGtypStrictPidChkErasure(hn, tail(args), tail(exps), state, dyn);
    }
  }
}

/**
 * Explicit-stack walk testing whether an expected type contains a non-covariant container/nominal (`(pid M)`,
 * `(map K V)`, `(pair A B)`, `(future T)`, or a generic user type with an invariant/contravariant position) or a
 * function type directly or wrapped in `(? ...)`, `(list ...)`, `(vec ...)`, `(pvec ...)`, `(or ...)`, or `(values ...)`.
 */
export function xaGtypHasInvContainerLoop(stk: unknown, subst: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const d = xaGtypDeref(head(stk), subst);
    const rem = tail(stk);
    if ((!pairp(d))) {
      return xaGtypHasInvContainerLoop(rem, subst);
    } else if ((al_equal(head(d), "g") || al_equal(head(d), "m"))) {
      if ((stringp(nth(1n, d)) &&
        al_truthy(xaGtypHasNoncovPosP(nth(1n, d), xaGtypInvMode(nth(1n, d)), 0n, xaListLen(nth(2n, d)), subst)))) {
        return true;
      } else {
        return xaGtypHasInvContainerLoop(xaRevPrepend(nth(2n, d), rem), subst);
      }
    } else if (al_equal(head(d), "fn")) {
      return true;
    } else if ((al_equal(head(d), "?") && pairp(tail(d)))) {
      return xaGtypHasInvContainerLoop(cons(nth(1n, d), rem), subst);
    } else if (al_truthy(xaGtypOrP(d))) {
      return xaGtypHasInvContainerLoop(xaRevPrepend(nth(1n, d), rem), subst);
    } else if ((al_equal(head(d), "values") && pairp(tail(d)))) {
      return xaGtypHasInvContainerLoop(xaRevPrepend(nth(1n, d), rem), subst);
    } else {
      return xaGtypHasInvContainerLoop(rem, subst);
    }
  }
}

/** Tests whether expected type `tk` contains an invariant/contravariant container or function parameter. */
export function xaGtypHasInvContainerP(tk: unknown, subst: unknown): unknown {
  return xaGtypHasInvContainerLoop([tk], subst);
}

/**
 * Stably partitions parallel `(args, exps)` so every argument whose expected type contains a non-covariant container
 * precedes the remaining arguments, returning `(reordered-args . reordered-exps)`.
 */
export function xaGtypPartitionInvArgs(args: unknown, exps: unknown, subst: unknown, invA: unknown, invE: unknown, restA: unknown, restE: unknown): unknown {
  if (((args === null) || (exps === null))) {
    return cons(
      xaRevPrepend(invA, xaAppendFast(reverse(restA), args)),
      xaRevPrepend(invE, xaAppendFast(reverse(restE), exps))
    );
  } else if (al_truthy(xaGtypHasInvContainerP(head(exps), subst))) {
    return xaGtypPartitionInvArgs(tail(args), tail(exps), subst, cons(head(args), invA), cons(head(exps), invE), restA, restE);
  } else {
    return xaGtypPartitionInvArgs(tail(args), tail(exps), subst, invA, invE, cons(head(args), restA), cons(head(exps), restE));
  }
}

/**
 * Explicit-stack walk testing whether any dereferenced node of a type term is a typed actor handle `("g" "pid" ...)`
 * or a user nominal in `" ?pidnoms"` whose declared fields transitively carry one, descending into heterogeneous
 * literal lists `("h" C lits)` and `"g" "vec"` literal element lists as well.
 */
export function xaGtypTypeHasTypedPidLoop(stk: unknown, subst: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const d = xaGtypDeref(head(stk), subst);
    const rem = tail(stk);
    if ((d === null)) {
      return xaGtypTypeHasTypedPidLoop(rem, subst);
    } else if (stringp(d)) {
      if (al_truthy(xaGtypNomPidP(d, subst))) {
        return true;
      } else {
        return xaGtypTypeHasTypedPidLoop(rem, subst);
      }
    } else if ((!pairp(d))) {
      return xaGtypTypeHasTypedPidLoop(rem, subst);
    } else if ((al_equal(head(d), "g") && al_equal(nth(1n, d), "pid"))) {
      return true;
    } else if ((al_equal(head(d), "g") || al_equal(head(d), "m"))) {
      if (al_truthy(xaGtypNomPidP(d, subst))) {
        return true;
      } else {
        const s1 = xaRevPrepend(nth(2n, d), rem);
        const lits = xaNthSafe(3n, d);
        const s2 = (pairp(lits) ? xaRevPrepend(lits, s1) : s1);
        return xaGtypTypeHasTypedPidLoop(s2, subst);
      }
    } else if (al_equal(head(d), "h")) {
      const lits = xaNthSafe(2n, d);
      return xaGtypTypeHasTypedPidLoop((pairp(lits) ? xaRevPrepend(lits, rem) : rem), subst);
    } else if ((al_equal(head(d), "?") && pairp(tail(d)))) {
      return xaGtypTypeHasTypedPidLoop(cons(nth(1n, d), rem), subst);
    } else if (al_truthy(xaGtypOrP(d))) {
      return xaGtypTypeHasTypedPidLoop(xaRevPrepend(nth(1n, d), rem), subst);
    } else if (al_truthy(xaGtypVnP(d))) {
      return xaGtypTypeHasTypedPidLoop(cons(nth(2n, d), rem), subst);
    } else if ((al_equal(head(d), "u") && pairp(tail(tail(d))))) {
      return xaGtypTypeHasTypedPidLoop(cons(nth(1n, d), cons(nth(2n, d), rem)), subst);
    } else if ((al_equal(head(d), "fn") && pairp(tail(tail(d))))) {
      return xaGtypTypeHasTypedPidLoop(cons(nth(2n, d), xaRevPrepend(nth(1n, d), rem)), subst);
    } else if ((al_equal(head(d), "values") && pairp(tail(d)))) {
      return xaGtypTypeHasTypedPidLoop(xaRevPrepend(nth(1n, d), rem), subst);
    } else {
      return xaGtypTypeHasTypedPidLoop(rem, subst);
    }
  }
}

/**
 * Explicit-stack walk testing whether any dereferenced node of a type term is the bare untyped `pid` of `self`,
 * `spawn` and `make-pid` (see `xa-gtyp-type-has-typed-pid-loop`).
 */
export function xaGtypTypeHasBarePidLoop(stk: unknown, subst: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const d = xaGtypDeref(head(stk), subst);
    const rem = tail(stk);
    if (al_equal(d, "pid")) {
      return true;
    } else if ((!pairp(d))) {
      return xaGtypTypeHasBarePidLoop(rem, subst);
    } else if ((al_equal(head(d), "g") || al_equal(head(d), "m"))) {
      const s1 = xaRevPrepend(nth(2n, d), rem);
      const lits = xaNthSafe(3n, d);
      const s2 = (pairp(lits) ? xaRevPrepend(lits, s1) : s1);
      return xaGtypTypeHasBarePidLoop(s2, subst);
    } else if (al_equal(head(d), "h")) {
      const lits = xaNthSafe(2n, d);
      return xaGtypTypeHasBarePidLoop((pairp(lits) ? xaRevPrepend(lits, rem) : rem), subst);
    } else if ((al_equal(head(d), "?") && pairp(tail(d)))) {
      return xaGtypTypeHasBarePidLoop(cons(nth(1n, d), rem), subst);
    } else if (al_truthy(xaGtypOrP(d))) {
      return xaGtypTypeHasBarePidLoop(xaRevPrepend(nth(1n, d), rem), subst);
    } else if (al_truthy(xaGtypVnP(d))) {
      return xaGtypTypeHasBarePidLoop(cons(nth(2n, d), rem), subst);
    } else if ((al_equal(head(d), "u") && pairp(tail(tail(d))))) {
      return xaGtypTypeHasBarePidLoop(cons(nth(1n, d), cons(nth(2n, d), rem)), subst);
    } else if ((al_equal(head(d), "fn") && pairp(tail(tail(d))))) {
      return xaGtypTypeHasBarePidLoop(cons(nth(2n, d), xaRevPrepend(nth(1n, d), rem)), subst);
    } else if ((al_equal(head(d), "values") && pairp(tail(d)))) {
      return xaGtypTypeHasBarePidLoop(xaRevPrepend(nth(1n, d), rem), subst);
    } else {
      return xaGtypTypeHasBarePidLoop(rem, subst);
    }
  }
}

/** True iff type term `t0` contains the bare untyped `pid` anywhere inside it. */
export function xaGtypTypeHasBarePidP(t0: unknown, subst: unknown): unknown {
  return xaGtypTypeHasBarePidLoop([t0], subst);
}

/** Fast predicate returning true iff type term `t0` contains a typed `(pid M)` anywhere inside it or in a nominal's fields. */
export function xaGtypTypeHasTypedPidP(t0: unknown, subst: unknown): unknown {
  const d = xaGtypDeref(t0, subst);
  if ((d === null)) {
    return null;
  } else if (stringp(d)) {
    return xaGtypNomPidP(d, subst);
  } else if ((!pairp(d))) {
    return null;
  } else {
    return xaGtypTypeHasTypedPidLoop([d], subst);
  }
}

/** Explicit-stack walk testing whether any dereferenced node of a type term is a rigid type parameter `("tp" ...)`. */
export function xaGtypTypeHasTpLoop(stk: unknown, subst: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const d = xaGtypDeref(head(stk), subst);
    const rem = tail(stk);
    if ((!pairp(d))) {
      return xaGtypTypeHasTpLoop(rem, subst);
    } else if (al_equal(head(d), "tp")) {
      return true;
    } else if ((al_equal(head(d), "g") || al_equal(head(d), "m"))) {
      const s1 = xaRevPrepend(nth(2n, d), rem);
      const lits = xaNthSafe(3n, d);
      const s2 = (pairp(lits) ? xaRevPrepend(lits, s1) : s1);
      return xaGtypTypeHasTpLoop(s2, subst);
    } else if (al_equal(head(d), "h")) {
      const lits = xaNthSafe(2n, d);
      return xaGtypTypeHasTpLoop((pairp(lits) ? xaRevPrepend(lits, rem) : rem), subst);
    } else if ((al_equal(head(d), "?") && pairp(tail(d)))) {
      return xaGtypTypeHasTpLoop(cons(nth(1n, d), rem), subst);
    } else if (al_truthy(xaGtypOrP(d))) {
      return xaGtypTypeHasTpLoop(xaRevPrepend(nth(1n, d), rem), subst);
    } else if (al_truthy(xaGtypVnP(d))) {
      return xaGtypTypeHasTpLoop(cons(nth(2n, d), rem), subst);
    } else if ((al_equal(head(d), "u") && pairp(tail(tail(d))))) {
      return xaGtypTypeHasTpLoop(cons(nth(1n, d), cons(nth(2n, d), rem)), subst);
    } else if ((al_equal(head(d), "fn") && pairp(tail(tail(d))))) {
      return xaGtypTypeHasTpLoop(cons(nth(2n, d), xaRevPrepend(nth(1n, d), rem)), subst);
    } else if ((al_equal(head(d), "values") && pairp(tail(d)))) {
      return xaGtypTypeHasTpLoop(xaRevPrepend(nth(1n, d), rem), subst);
    } else {
      return xaGtypTypeHasTpLoop(rem, subst);
    }
  }
}

/** True iff type term `t0` contains a rigid type parameter `("tp" ...)` anywhere inside it. */
export function xaGtypTypeHasTpP(t0: unknown, subst: unknown): unknown {
  const d = xaGtypDeref(t0, subst);
  if ((!pairp(d))) {
    return null;
  } else {
    return xaGtypTypeHasTpLoop([d], subst);
  }
}

/**
 * Joins two compatible types `d1` and `d2` after unification, preserving typed `(pid M)` protocols recursively across
 * nested containers under `--strict-types` (`strict-p`) instead of letting bare `pid` overwrite them; falls back to
 * `fb` with bottom slots filled from the partner (`xa-gtyp-bot-keep`) when `strict-p` is off or neither side mentions
 * a typed pid.
 */
export function xaGtypStrictPidMerge2(d1: unknown, d2: unknown, fb: unknown, dyn: unknown, strictP: unknown): unknown {
  const fb1 = (al_equal(fb, d2) ? xaGtypBotKeep(d1, fb, head(dyn)) : (al_equal(fb, d1) ? xaGtypBotKeep(d2, fb, head(dyn)) : xaGtypBotKeep(d1, xaGtypBotKeep(d2, fb, head(dyn)), head(dyn))));
  if ((al_truthy(strictP) &&
    (al_truthy(xaGtypTypeHasTypedPidP(d1, head(dyn))) ||
      al_truthy(xaGtypTypeHasTypedPidP(d2, head(dyn)))))) {
    const jr = xaGtypJoinEval(d1, d2, null, dyn, 0n, true);
    if ((head(jr) === null)) {
      return cons(fb1, dyn);
    } else {
      return cons(xaGtypResolveEval(head(jr), head(tail(jr)), null), tail(jr));
    }
  } else {
    return cons(fb1, dyn);
  }
}

/** Tests for the bare untyped `pid` (the type of `self`, `spawn` and `make-pid` results) or its nullable `(? pid)`. */
export function xaGtypBarePidP(d: unknown): unknown {
  return (
    al_equal(d, "pid") ||
    (pairp(d) && (al_equal(head(d), "?") && (pairp(tail(d)) && al_equal(nth(1n, d), "pid"))))
  );
}

/**
 * True when a join meets a bare `pid` and a typed pid, a closed union of typed pids or a nullable one, in either
 * order: the gradual unification of the two takes whichever side comes last, which can drop the typed protocol.
 */
export function xaGtypPidGradualPairP(d1: unknown, d2: unknown): unknown {
  return al_or(
    (al_truthy(xaGtypBarePidP(d1)) ? xaGtypTypedPidsP(d2) : null),
    () => (al_truthy(xaGtypBarePidP(d2)) ? xaGtypTypedPidsP(d1) : null)
  );
}

/**
 * `--strict-types` join of an `xa-gtyp-pid-gradual-pair-p` pair: the typed side, nullable when the bare side is,
 * so a container mixing a typed pid with `(self)` still checks every `send` read back out of it against the protocol.
 */
export function xaGtypPidStrictJoin(d1: unknown, d2: unknown): unknown {
  const d1Typed = xaGtypTypedPidsP(d1);
  const typed = (al_truthy(d1Typed) ? d1 : d2);
  const bare = (al_truthy(d1Typed) ? d2 : d1);
  if (pairp(bare)) {
    return xaGtypMkOptK(typed, true);
  } else {
    return typed;
  }
}

/**
 * Resolve a literal slot read `(vec-ref|at target idx)` (`idx >= 1`) against struct/ADT metadata or match-narrowed
 * variant field types, falling back to `xa-gtyp-eval-vecref-prim` for primitive containers.
 */
export function xaGtypEvalVecrefSlot(hn: unknown, arg0: unknown, idx: unknown, t0: unknown, args_orig: unknown, arg_vals: unknown, env: unknown, st0: unknown, state: unknown, dyn: unknown): unknown {
  const dyn1 = xaGtypChkArgPairs(hn, [nth(1n, arg_vals)], ["i64"], state, dyn);
  const vhit = ((symbolp(arg0) && (!(tail(env) === null))) ? xaAvlGet(al_str(arg0), tail(env)) : null);
  if (((!(vhit === null)) && (idx <= xaListLen(tail(vhit))))) {
    return cons(nth((idx - 1n), tail(vhit)), dyn1);
  } else if ((pairp(t0) && al_equal(head(t0), "g"))) {
    const tm = xaSbGetVal((" ?typmeta:" + nth(1n, t0)), st0);
    if ((tm === null)) {
      return cons(null, dyn1);
    } else if ((nth(3n, tm) === null)) {
      const rawfields = nth(2n, tm);
      if ((idx <= xaListLen(rawfields))) {
        const tmap = xaTaBindSubmap(nth(1n, tm), nth(2n, t0), null);
        return cons(xaGtypRawEval(nth((idx - 1n), rawfields), tmap, st0, null), dyn1);
      } else {
        return cons((al_truthy(al_vec_ref(state, 10n)) ? "__unk__" : null), dyn1);
      }
    } else {
      const tmap = xaTaBindSubmap(nth(1n, tm), nth(2n, t0), null);
      return xaGtypAdtConstSlot(nth(2n, tm), idx, tmap, st0, state, dyn1);
    }
  } else if ((stringp(t0) && al_truthy(xaTypIsStructP(t0)))) {
    const tm = xaSbGetVal((" ?typmeta:" + al_sub(t0, 7n, al_len(t0))), st0);
    if (((!(tm === null)) && (nth(3n, tm) === null) && (idx <= xaListLen(nth(2n, tm))))) {
      return cons(xaGtypRawEval(nth((idx - 1n), nth(2n, tm)), xaGtypTmOwnTmap(tm), st0, null), dyn1);
    } else if (((!(tm === null)) && al_truthy(nth(3n, tm)))) {
      return xaGtypAdtConstSlot(nth(2n, tm), idx, xaGtypTmOwnTmap(tm), st0, state, dyn1);
    } else if (((!(tm === null)) && al_truthy(al_vec_ref(state, 10n)))) {
      return cons("__unk__", dyn1);
    } else {
      return xaGtypNomAtType(t0, idx, tm, st0, dyn1);
    }
  } else if (al_truthy(xaGtypOrP(t0))) {
    return xaGtypEvalVecrefOr(hn, nth(1n, t0), t0, idx, args_orig, arg_vals, env, state, dyn1);
  } else {
    return xaGtypVecrefNegChk(hn, t0, idx, state, xaGtypEvalVecrefPrim(t0, dyn1));
  }
}

/**
 * Joins a non-empty list of element types via `xa-gtyp-join2-strict` so `append` over typed pids or rigid type
 * parameters preserves their union under `--strict-types` instead of falling back to untyped `("h" "list")`.
 */
export function xaGtypAppendJoinStrict(xs: unknown, acc: unknown, dyn: unknown): unknown {
  if ((xs === null)) {
    return cons(acc, dyn);
  } else {
    const jr = xaGtypJoin2Strict(acc, head(xs), dyn, true);
    if ((head(jr) === null)) {
      return cons(null, tail(jr));
    } else {
      return xaGtypAppendJoinStrict(tail(xs), head(jr), tail(jr));
    }
  }
}

/**
 * Collects element types from `append` operands that are typed lists `("g" "list" (E))`, heterogeneous list literals
 * `("h" "list" lits)`, proper `("g" "pair" ...)` spines, `pairp`/`null`-refined rigid type parameters, or `"nil"`,
 * returning `(elems . t)` when any element carries a typed `(pid M)`, rigid `("tp" ...)`, nominal newtype, or function
 * type under `--strict-types`, else `nil`.
 */
export function xaGtypAppendStrictElems(xs: unknown, subst: unknown, acc: unknown, hasStrict: unknown): unknown {
  if ((xs === null)) {
    if (al_truthy(hasStrict)) {
      return cons(reverse(acc), true);
    } else {
      return null;
    }
  } else {
    const d = xaGtypDeref(head(xs), subst);
    if ((al_equal(d, "nil") || al_equal(d, "__err__") || al_equal(xaGtypTpRefKind(d), "nil"))) {
      return xaGtypAppendStrictElems(tail(xs), subst, acc, hasStrict);
    } else if (al_equal(xaGtypTpRefKind(d), "pair")) {
      return xaGtypAppendStrictElems(tail(xs), subst, cons(xaGtypTpElem(d, "#e"), acc), true);
    } else if ((pairp(d) &&
      al_equal(head(d), "g") &&
      al_equal(nth(1n, d), "list") &&
      al_equal(xaListLen(nth(2n, d)), 1n))) {
      const el = head(nth(2n, d));
      return xaGtypAppendStrictElems(tail(xs), subst, cons(el, acc), (
        al_truthy(hasStrict)
          ? hasStrict
          : al_or(xaGtypStrictKeepValP(el, subst), () => xaGtypTypeHasTpP(el, subst))
      ));
    } else if ((pairp(d) && al_equal(head(d), "h") && al_equal(nth(1n, d), "list") && pairp(xaNthSafe(2n, d)))) {
      const lits = xaNthSafe(2n, d);
      return xaGtypAppendStrictElems(tail(xs), subst, xaRevPrepend(lits, acc), (
        al_truthy(hasStrict)
          ? hasStrict
          : al_or(xaGtypStrictAnyKeepP(lits, subst), () => xaGtypAnyTpP(lits, subst))
      ));
    } else if ((pairp(d) &&
      al_equal(head(d), "g") &&
      al_equal(nth(1n, d), "pair") &&
      al_equal(xaListLen(nth(2n, d)), 2n))) {
      const sp = xaGtypPairSpine(d, subst, null);
      const es = head(sp);
      const tl = tail(sp);
      const all = (al_equal(tl, "nil") ? es : ((pairp(tl) &&
        al_equal(head(tl), "g") &&
        al_equal(nth(1n, tl), "list") &&
        al_equal(xaListLen(nth(2n, tl)), 1n)) ? cons(head(nth(2n, tl)), es) : ((pairp(tl) &&
        al_equal(head(tl), "h") &&
        al_equal(nth(1n, tl), "list") &&
        pairp(xaNthSafe(2n, tl))) ? xaAppendFast(xaNthSafe(2n, tl), es) : (al_equal(xaGtypTpRefKind(tl), "pair") ? cons(xaGtypTpElem(tl, "#e"), es) : null))));
      if ((all === null)) {
        return null;
      } else {
        return xaGtypAppendStrictElems(tail(xs), subst, xaRevPrepend(all, acc), (
          al_truthy(hasStrict)
            ? hasStrict
            : al_or(xaGtypStrictAnyKeepP(all, subst), () => xaGtypAnyTpP(all, subst))
        ));
      }
    } else {
      return null;
    }
  }
}

/** Repeats `x` `n` times into a list tail-recursively. */
export function xaGtypRepeatVal(n: unknown, x: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xaGtypRepeatVal((n - 1n), x, cons(x, acc));
  }
}

/** Drops the first `n` elements of `xs` tail-recursively. */
export function xaGtypDropN(n: unknown, xs: unknown): unknown {
  if (((n <= 0n) || (xs === null))) {
    return xs;
  } else {
    return xaGtypDropN((n - 1n), tail(xs));
  }
}

/** Evaluates a list of AST expressions under `env`/`state`/`dyn`, returning `(types . dyn')`. */
export function xaGtypEvalExprs(xs: unknown, env: unknown, state: unknown, dyn: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(reverse(acc), dyn);
  } else {
    const er = xaGtypEval(head(xs), env, null, state, dyn);
    return xaGtypEvalExprs(tail(xs), env, state, tail(er), cons(head(er), acc));
  }
}

/**
 * Peels nested `("g" "pair" (A B))` cells off an `apply` tail argument to recover `rem-n` positional argument types,
 * returning `nil` when the tail structure does not match `rem-n`.
 */
export function xaGtypApplyPeelPairs(t0: unknown, remN: unknown, subst: unknown, acc: unknown): unknown {
  const d = xaGtypDeref(t0, subst);
  if ((al_equal(remN, 0n) && al_equal(d, "nil"))) {
    return reverse(acc);
  } else if (((remN > 0n) &&
    pairp(d) &&
    al_equal(head(d), "g") &&
    al_equal(nth(1n, d), "pair") &&
    al_equal(xaListLen(nth(2n, d)), 2n))) {
    return xaGtypApplyPeelPairs(nth(1n, nth(2n, d)), (remN - 1n), subst, cons(nth(0n, nth(2n, d)), acc));
  } else if ((pairp(d) &&
    al_equal(head(d), "g") &&
    al_equal(nth(1n, d), "list") &&
    al_equal(xaListLen(nth(2n, d)), 1n))) {
    return xaAppendFast(reverse(acc), xaGtypRepeatVal(remN, head(nth(2n, d)), null));
  } else {
    return null;
  }
}

/**
 * Explicit-worklist extractor yielding `(elem-type . dyn')` for an `apply` spread tail across lists, heterogeneous
 * lists, proper pair spines, nullable lists, and unions of lists; returns `(nil . dyn')` if any member has unknown elements.
 */
// local
function xaGtypApplySpreadLoop(stk: unknown, state: unknown, dyn: unknown, acc: unknown, n: unknown): unknown {
  if ((stk === null)) {
    if ((acc === null)) {
      return cons(null, dyn);
    } else {
      return xaGtypCloseOrJoin(reverse(acc), state, dyn);
    }
  } else if ((n <= 0n)) {
    return cons(null, dyn);
  } else {
    const d = xaGtypDeref(head(stk), head(dyn));
    const rem = tail(stk);
    if (al_equal(d, "nil")) {
      return xaGtypApplySpreadLoop(rem, state, dyn, acc, (n - 1n));
    } else if ((pairp(d) &&
      al_equal(head(d), "g") &&
      al_equal(nth(1n, d), "list") &&
      al_equal(xaListLen(nth(2n, d)), 1n))) {
      return xaGtypApplySpreadLoop(rem, state, dyn, cons(head(nth(2n, d)), acc), (n - 1n));
    } else if ((pairp(d) && al_equal(head(d), "h") && al_equal(nth(1n, d), "list"))) {
      const r = xaGtypHlistElem(xaNthSafe(2n, d), state, dyn);
      if ((head(r) === null)) {
        return cons(null, tail(r));
      } else {
        return xaGtypApplySpreadLoop(rem, state, tail(r), cons(head(r), acc), (n - 1n));
      }
    } else if ((pairp(d) &&
      al_equal(head(d), "g") &&
      al_equal(nth(1n, d), "pair") &&
      al_equal(xaListLen(nth(2n, d)), 2n))) {
      const es = xaGtypPairElems(d, state, head(dyn));
      if ((pairp(es) === null)) {
        return cons(null, dyn);
      } else {
        return xaGtypApplySpreadLoop(rem, state, dyn, xaRevPrepend(es, acc), (n - 1n));
      }
    } else if ((pairp(d) && al_equal(head(d), "?") && pairp(tail(d)))) {
      return xaGtypApplySpreadLoop(cons(nth(1n, d), rem), state, dyn, acc, (n - 1n));
    } else if (al_truthy(xaGtypOrP(d))) {
      return xaGtypApplySpreadLoop(xaRevPrepend(nth(1n, d), rem), state, dyn, acc, (n - 1n));
    } else {
      return cons(null, dyn);
    }
  }
}

/** Returns `(list arg-types orig-exprs dyn)` when `rem-vals` has a statically known wrong arity for `want`, else `nil`. */
// local
function xaGtypApplyBadArity(want: unknown, remVals: unknown, remOrig: unknown, env: unknown, state: unknown, dyn: unknown): unknown {
  if ((remVals === null)) {
    return null;
  } else {
    const sv = xaAirRtSSplitLast(remVals, null);
    const pvals = head(sv);
    const lval = tail(sv);
    const so = (pairp(remOrig) ? xaAirRtSSplitLast(remOrig, null) : cons(null, null));
    const porig = head(so);
    const lorig = tail(so);
    const npre = xaListLen(pvals);
    const dlval = xaGtypDeref(lval, head(dyn));
    if ((npre > want)) {
      return [pvals, porig, dyn];
    } else if (((lorig === null) ||
      al_equal(dlval, "nil") ||
      (pairp(lorig) &&
        al_equal(head(lorig), sym("quote")) &&
        pairp(tail(lorig)) &&
        (nth(1n, lorig) === null)))) {
      if (al_equal(npre, want)) {
        return null;
      } else {
        return [pvals, porig, dyn];
      }
    } else if ((pairp(lorig) &&
      symbolp(head(lorig)) &&
      al_equal(xaBiName(al_str(head(lorig))), "list") &&
      al_truthy(xaGtypBuiltinHeadP(al_str(head(lorig)), env, state)))) {
      const telems = tail(lorig);
      if (al_equal((npre + xaListLen(telems)), want)) {
        return null;
      } else {
        const er = xaGtypEvalExprs(telems, env, state, dyn, null);
        return [xaAppendFast(pvals, head(er)), xaAppendFast(porig, telems), tail(er)];
      }
    } else if ((pairp(dlval) &&
      al_equal(head(dlval), "g") &&
      al_equal(nth(1n, dlval), "pair") &&
      al_equal(xaListLen(nth(2n, dlval)), 2n))) {
      const spn = xaGtypPairSpine(dlval, head(dyn), null);
      if ((al_equal(tail(spn), "nil") && (!(al_equal((npre + xaListLen(head(spn))), want))))) {
        return [xaAppendFast(pvals, head(spn)), null, dyn];
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** 6-arg entry point of `xa-gtyp-apply-args-opt` with `spread-p = nil` (for `strict-pid` and `vecn` callers). */
export function xaGtypApplyArgs(ft: unknown, remVals: unknown, remOrig: unknown, env: unknown, state: unknown, dyn: unknown): unknown {
  return xaGtypApplyArgsOpt(ft, remVals, remOrig, env, state, dyn, null);
}

/**
 * Reconstructs positional `(arg-types orig-exprs dyn' exact-p)` for `(apply fn prefix... tail)` against callee type
 * `ft` when `tail` is `nil`, a literal `(list ...)`, a typed/heterogeneous/union list (when `spread-p` is set), or a
 * `(pair ...)` chain; falls back to `ft`'s parameter types (`exact-p = nil`) on unknown tail shapes so
 * `xa-gtyp-chk-apply-claims` still binds open vars.
 */
export function xaGtypApplyArgsOpt(ft: unknown, remVals: unknown, remOrig: unknown, env: unknown, state: unknown, dyn: unknown, spreadP: unknown): unknown {
  const fps = nth(1n, ft);
  if ((remVals === null)) {
    return [fps, null, dyn, null];
  } else {
    const want = xaListLen(fps);
    const sp = al_vec_ref(state, 10n);
    const sv = xaAirRtSSplitLast(remVals, null);
    const pvals = head(sv);
    const lval = tail(sv);
    const so = (pairp(remOrig) ? xaAirRtSSplitLast(remOrig, null) : cons(null, null));
    const porig = head(so);
    const lorig = tail(so);
    const npre = xaListLen(pvals);
    const dlval = xaGtypDeref(lval, head(dyn));
    if (((lorig === null) ||
      (al_truthy(sp) && al_truthy(spreadP) && al_equal(dlval, "nil")) ||
      (pairp(lorig) &&
        al_equal(head(lorig), sym("quote")) &&
        pairp(tail(lorig)) &&
        (nth(1n, lorig) === null)))) {
      if ((al_truthy(sp) || al_equal(npre, want))) {
        return [pvals, porig, dyn, true];
      } else {
        return [fps, null, dyn, null];
      }
    } else if ((pairp(lorig) &&
      symbolp(head(lorig)) &&
      al_equal(xaBiName(al_str(head(lorig))), "list") &&
      al_truthy(xaGtypBuiltinHeadP(al_str(head(lorig)), env, state)))) {
      const telems = tail(lorig);
      const nt = xaListLen(telems);
      if ((al_truthy(sp) || al_equal((npre + nt), want))) {
        const er = xaGtypEvalExprs(telems, env, state, dyn, null);
        return [xaAppendFast(pvals, head(er)), xaAppendFast(porig, telems), tail(er), true];
      } else {
        return [fps, null, dyn, null];
      }
    } else if ((pairp(dlval) &&
      al_equal(head(dlval), "g") &&
      al_equal(nth(1n, dlval), "list") &&
      al_equal(xaListLen(nth(2n, dlval)), 1n) &&
      (npre <= want))) {
      return [xaAppendFast(pvals, xaGtypRepeatVal((want - npre), head(nth(2n, dlval)), null)), null, dyn, true];
    } else if ((pairp(dlval) &&
      al_equal(head(dlval), "g") &&
      al_equal(nth(1n, dlval), "pair") &&
      al_equal(xaListLen(nth(2n, dlval)), 2n) &&
      (npre <= want))) {
      const peeled = xaGtypApplyPeelPairs(dlval, (want - npre), head(dyn), null);
      if ((!(peeled === null))) {
        return [xaAppendFast(pvals, peeled), null, dyn, true];
      } else if ((al_truthy(sp) && al_truthy(spreadP))) {
        const spn = xaGtypPairSpine(dlval, head(dyn), null);
        if (al_equal(tail(spn), "nil")) {
          return [xaAppendFast(pvals, head(spn)), null, dyn, true];
        } else {
          const sr = xaGtypApplySpreadLoop([dlval], state, dyn, null, 64n);
          if ((!(head(sr) === null))) {
            return [xaAppendFast(pvals, xaGtypRepeatVal((want - npre), head(sr), null)), null, tail(sr), true];
          } else if ((npre > 0n)) {
            return [xaAppendFast(pvals, xaGtypDropN(npre, fps)), null, tail(sr), null];
          } else {
            return [fps, null, tail(sr), null];
          }
        }
      } else if (((npre > 0n) && (npre <= want))) {
        return [xaAppendFast(pvals, xaGtypDropN(npre, fps)), null, dyn, null];
      } else {
        return [fps, null, dyn, null];
      }
    } else if ((al_truthy(sp) &&
      al_truthy(spreadP) &&
      (npre <= want) &&
      ((pairp(dlval) && al_equal(head(dlval), "h") && al_equal(nth(1n, dlval), "list")) ||
        al_truthy(xaGtypOrP(dlval)) ||
        (pairp(dlval) && al_equal(head(dlval), "?") && pairp(tail(dlval)))))) {
      const sr = xaGtypApplySpreadLoop([dlval], state, dyn, null, 64n);
      if ((!(head(sr) === null))) {
        return [xaAppendFast(pvals, xaGtypRepeatVal((want - npre), head(sr), null)), null, tail(sr), true];
      } else if ((npre > 0n)) {
        return [xaAppendFast(pvals, xaGtypDropN(npre, fps)), null, tail(sr), null];
      } else {
        return [fps, null, tail(sr), null];
      }
    } else if (((npre > 0n) && (npre <= want))) {
      return [xaAppendFast(pvals, xaGtypDropN(npre, fps)), null, dyn, null];
    } else if ((al_truthy(sp) && (npre > want))) {
      return [pvals, porig, dyn, true];
    } else {
      return [fps, null, dyn, null];
    }
  }
}

/**
 * True when `(apply f ...)` has no prefix arguments and a spread tail statically known to be empty (`nil`, `'()`,
 * `(list)`, or a `null`-refined type parameter).
 */
export function xaGtypApplyKnownEmptyP(remVals: unknown, remOrig: unknown, env: unknown, state: unknown, subst: unknown): unknown {
  if ((pairp(remVals) && (tail(remVals) === null))) {
    const d = xaGtypDeref(head(remVals), subst);
    const lo = (pairp(remOrig) ? head(remOrig) : null);
    return (
      al_equal(d, "nil")
        ? true
        : (
          al_equal(xaGtypTpRefKind(d), "nil")
            ? true
            : (
              pairp(remOrig)
                ? (
                  (lo === null)
                    ? true
                    : (
                      (pairp(lo) && al_equal(head(lo), sym("quote")) && pairp(tail(lo)) && (nth(1n, lo) === null))
                        ? true
                        : (
                          pairp(lo)
                            ? (
                              symbolp(head(lo))
                                ? (
                                  al_equal(xaBiName(al_str(head(lo))), "list")
                                    ? (
                                      al_truthy(xaGtypBuiltinHeadP(al_str(head(lo)), env, state))
                                        ? al_bool((tail(lo) === null))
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
                : null
            )
        )
    );
  } else {
    return null;
  }
}

/** True when every member of a union type `ms` is a valid proper-list tail for `apply`/`spawn`/`append`. */
export function xaGtypProperListTailAllP(ms: unknown, subst: unknown, strictP: unknown, n: unknown): unknown {
  if ((ms === null)) {
    return true;
  } else if (al_truthy(xaGtypProperListTailOkP(head(ms), subst, strictP, n))) {
    return xaGtypProperListTailAllP(tail(ms), subst, strictP, n);
  } else {
    return null;
  }
}

/**
 * True when `t0` can be a proper list at runtime (`nil`, `list`, `(list T)`, proper `(pair ...)` spine, `?`/union of
 * proper lists, or gradual unknown/`uv`). Rejects non-lists (`i64`, `str`, `vec`, ...) and dotted pairs `(cons 1 2)`.
 */
export function xaGtypProperListTailOkP(t0: unknown, subst: unknown, strictP: unknown, n: unknown): unknown {
  if ((n <= 0n)) {
    return true;
  } else {
    const d = xaGtypDeref(t0, subst);
    if (((d === null) ||
      al_equal(d, "__err__") ||
      al_equal(d, "list") ||
      al_equal(d, "nil") ||
      al_equal(d, "pair"))) {
      return true;
    } else if ((pairp(d) === null)) {
      return null;
    } else if (al_equal(head(d), "uv")) {
      return true;
    } else if ((al_equal(head(d), "h") && al_equal(nth(1n, d), "list"))) {
      return true;
    } else if (((al_equal(head(d), "g") || al_equal(head(d), "m")) && al_equal(nth(1n, d), "list"))) {
      return true;
    } else if ((al_equal(head(d), "g") && al_equal(nth(1n, d), "pair") && al_equal(xaListLen(nth(2n, d)), 2n))) {
      return xaGtypProperListTailOkP(nth(1n, nth(2n, d)), subst, strictP, (n - 1n));
    } else if (al_equal(head(d), "?")) {
      return xaGtypProperListTailOkP(nth(1n, d), subst, strictP, (n - 1n));
    } else if (al_truthy(xaGtypOrP(d))) {
      return xaGtypProperListTailAllP(nth(1n, d), subst, strictP, (n - 1n));
    } else if (al_equal(head(d), "tp")) {
      const rk = xaGtypTpRefKind(d);
      if (al_truthy(strictP)) {
        return (al_equal(rk, "nil") || (al_equal(rk, "list") || al_equal(rk, "pair")));
      } else {
        return (
          al_bool((rk === null)) ||
          (al_equal(rk, "nil") || (al_equal(rk, "list") || al_equal(rk, "pair")))
        );
      }
    } else {
      return null;
    }
  }
}

/**
 * Validates under `--strict-types` that the final spread argument of `apply` or `spawn` can be a proper list at
 * runtime, rejecting non-lists (`i64`, `str`, `vec`) and improper dotted pairs (`(cons 1 2)`).
 */
export function xaGtypChkApplyTail(hn: unknown, remVals: unknown, state: unknown, subst: unknown): unknown {
  if (((remVals === null) || (al_vec_ref(state, 10n) === null))) {
    return true;
  } else {
    const dlval = xaGtypDeref(tail(xaAirRtSSplitLast(remVals, null)), subst);
    if (al_truthy(xaGtypProperListTailOkP(dlval, subst, true, 64n))) {
      return true;
    } else {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": " + (hn + (" spread argument must be a typed list under --strict-types, got " + xaGtypFmtEval(dlval, subst, null)))))));
    }
  }
}

/**
 * Validates that `xa-try`'s argument `ft` is a 0-argument callable (or gradual unknown/unification variable),
 * rejecting non-functions and non-nullary functions so runtime `xa-try expects a 0-arg function` cannot escape.
 */
export function xaGtypChkXatryThunk(ft: unknown, state: unknown, subst: unknown): unknown {
  const d = xaGtypDeref(ft, subst);
  if (((d === null) || al_equal(d, "fn") || al_equal(d, "__err__"))) {
    return true;
  } else if ((pairp(d) && al_equal(head(d), "uv"))) {
    return true;
  } else if ((pairp(d) && al_equal(head(d), "tp") && al_equal(xaGtypTpRefKind(d), "fn"))) {
    return true;
  } else if ((pairp(d) && al_equal(head(d), "fn"))) {
    if (pairp(nth(1n, d))) {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": xa-try expects a 0-argument thunk, got " + (al_str(xaListLen(nth(1n, d))) + "-arg function")))));
    } else {
      return true;
    }
  } else {
    throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": xa-try expects a 0-argument thunk, got " + xaGtypFmtEval(d, subst, null)))));
  }
}

/**
 * Rejects non-list or improper-pair arguments to `append` under `--strict-types` so `(append xs 42)` cannot be typed
 * as a proper `list` and crash downstream `car`/`cdr` with `Expected pair`.
 */
export function xaGtypChkAppendArgs(xs: unknown, state: unknown, subst: unknown): unknown {
  if (((xs === null) || (al_vec_ref(state, 10n) === null))) {
    return true;
  } else {
    const d = xaGtypDeref(head(xs), subst);
    if (al_truthy(xaGtypProperListTailOkP(d, subst, true, 64n))) {
      return xaGtypChkAppendArgs(tail(xs), state, subst);
    } else {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to append expected list, got " + xaGtypFmtEval(d, subst, null)))));
    }
  }
}

/** True when any dereferenced type in `ts` is gradual `any` (`nil`). */
export function xaGtypAnyNilP(ts: unknown, subst: unknown): unknown {
  if ((ts === null)) {
    return null;
  } else if ((xaGtypDeref(head(ts), subst) === null)) {
    return true;
  } else {
    return xaGtypAnyNilP(tail(ts), subst);
  }
}

/**
 * Positional `--strict-types` `apply`/`spawn` check covering both monomorphic and generic callees: exact positional
 * lists run `xa-gtyp-call-fn-type` so concrete and repeated-type-parameter mismatches never get swallowed, while
 * generic callees receiving an `any` element run `xa-gtyp-chk-apply-claims` first so open variables absorb opaque `#ap`.
 */
export function xaGtypApplyStrictPos(hn: unknown, ft0: unknown, remVals: unknown, remOrig: unknown, env: unknown, state: unknown, dyn: unknown): unknown {
  const ap = xaGtypApplyArgsOpt(ft0, remVals, remOrig, env, state, dyn, true);
  if (al_truthy(nth(3n, ap))) {
    if ((al_truthy(xaGtypHasUvGeP(nth(1n, ft0), 0n, head(dyn))) &&
      al_truthy(xaGtypAnyNilP(nth(0n, ap), head(nth(2n, ap)))))) {
      const dyn1 = xaGtypChkApplyClaims(hn, remVals, remOrig, nth(1n, ft0), env, state, nth(2n, ap));
      return xaGtypCallFnType(hn, ft0, nth(0n, ap), nth(1n, ap), env, state, dyn1);
    } else {
      const r0 = xaGtypCallFnType(hn, ft0, nth(0n, ap), nth(1n, ap), env, state, nth(2n, ap));
      const dyn1 = xaGtypChkApplyClaims(hn, remVals, remOrig, nth(1n, ft0), env, state, tail(r0));
      return cons(head(r0), dyn1);
    }
  } else {
    const dyn1 = xaGtypChkApplyClaims(hn, remVals, remOrig, nth(1n, ft0), env, state, nth(2n, ap));
    return xaGtypCallFnType(hn, ft0, nth(0n, ap), nth(1n, ap), env, state, dyn1);
  }
}

/**
 * Check an `apply`-shaped call (`apply` or strict-mode `spawn`) against callee type `ft0`: rejects non-function or
 * `functionp`-refined rigid callables with arguments (in every mode once the instance owes a negative effect
 * obligation, `xa-gtyp-tp-fn-neg-chk`), rejects untyped callables receiving typed `(pid ...)` under
 * `--strict-types`, validates the spread tail is a proper list, reconstructs positional arg types under
 * `--strict-types`, and checks claims/effects.
 */
export function xaGtypEvalApplyLike(hn: unknown, args_orig: unknown, arg_vals: unknown, env: unknown, state: unknown, dyn: unknown): unknown {
  const ft0 = xaGtypDeref(head(arg_vals), head(dyn));
  if ((pairp(ft0) && al_equal(head(ft0), "tp"))) {
    if (al_equal(xaGtypTpRefKind(ft0), "fn")) {
      if ((al_truthy(al_vec_ref(state, 10n)) &&
        (!(al_truthy(xaGtypApplyKnownEmptyP(tail(arg_vals), (pairp(args_orig) ? tail(args_orig) : null), env, state, head(dyn))))))) {
        throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": cannot " + (hn + (" functionp-refined type parameter of type " + (xaGtypFmtEval(ft0, head(dyn), null) + " with arguments under --strict-types")))))));
      } else {
        const _tl = xaGtypChkApplyTail(hn, tail(arg_vals), state, head(dyn));
        const _ng = xaGtypTpFnNegChk(hn, ft0, state, head(dyn));
        const _sl0 = (pairp(args_orig) ? xaGtypChkStrictLamArgs([head(args_orig)], null, state, dyn) : true);
        return cons(
          (al_equal(hn, "spawn") ? "pid" : (al_truthy(al_vec_ref(state, 10n)) ? xaGtypTpElem(ft0, "#r") : null)),
          dyn
        );
      }
    } else {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to " + (hn + (" expected function, got " + xaGtypFmtEval(ft0, head(dyn), null)))))));
    }
  } else if ((al_truthy(al_vec_ref(state, 10n)) &&
    ((ft0 === null) || al_equal(ft0, "fn")) &&
    al_truthy(xaGtypAnyTypedPidP(tail(arg_vals), head(dyn))))) {
    throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": cannot " + (hn + " untyped callable to typed (pid ...) argument under --strict-types")))));
  } else if ((pairp(ft0) && al_equal(head(ft0), "fn"))) {
    const _tl = xaGtypChkApplyTail(hn, tail(arg_vals), state, head(dyn));
    const sp = al_vec_ref(state, 10n);
    const strictPidArgs = (al_truthy(sp) ? xaGtypAnyTypedPidP(tail(arg_vals), head(dyn)) : null);
    const strictPid = (
      al_truthy(strictPidArgs)
        ? strictPidArgs
        : al_or(
          (al_truthy(sp) ? xaGtypAnyTypedPidP(nth(1n, ft0), head(dyn)) : null),
          () => (al_truthy(sp) ? xaGtypTypeHasTpP(["values", nth(1n, ft0)], head(dyn)) : null)
        )
    );
    const hasVn = xaVluTypeHasVnP(ft0, head(dyn));
    const isRest = (
      pairp(args_orig) &&
      (
        symbolp(head(args_orig)) &&
        (
          al_bool((!(head(args_orig) === null))) &&
          al_bool((!(xaSbGet((" ?rest:" + al_str(head(args_orig))), al_vec_ref(state, 3n)) === null)))
        )
      )
    );
    const strictPos = (
      al_truthy(sp)
        ? (
          al_bool((hasVn === null)) &&
          (
            al_bool((isRest === null)) &&
            al_bool((!(al_truthy(xaGtypHasUvGeP(nth(1n, ft0), 0n, head(dyn))) &&
              al_truthy(xaGtypAnyTpP(tail(arg_vals), head(dyn))))))
          )
        )
        : null
    );
    const _pe = (
      (al_truthy(strictPidArgs) &&
        al_truthy(xaGtypTypeHasBarePidP(["values", nth(1n, ft0)], head(dyn))))
        ? (() => { throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to " + (hn + (" cannot pass typed (pid ...) to bare pid function " + xaGtypFmtEval(ft0, head(dyn), null))))))); })()
        : true
    );
    const _sl0 = (pairp(args_orig) ? xaGtypChkStrictLamArgs([head(args_orig)], null, state, dyn) : true);
    const remOrig = (pairp(args_orig) ? tail(args_orig) : null);
    const r = (al_truthy(strictPid) ? (() => {
      const ap = xaGtypApplyArgs(ft0, tail(arg_vals), remOrig, env, state, dyn);
      if (al_truthy(nth(3n, ap))) {
        const r0 = xaGtypCallFnType(hn, ft0, nth(0n, ap), nth(1n, ap), env, state, nth(2n, ap));
        const dyn1 = xaGtypChkApplyClaims(hn, tail(arg_vals), remOrig, nth(1n, ft0), env, state, tail(r0));
        return cons(head(r0), dyn1);
      } else {
        const tl = xaGtypDeref(tail(xaAirRtSSplitLast(tail(arg_vals), null)), head(dyn));
        const _rt = (
          (al_truthy(sp) && pairp(tl) && al_equal(head(tl), "tp"))
            ? (() => { throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": " + (hn + (" spread argument must be a typed list under --strict-types, got " + xaGtypFmtEval(tl, head(dyn), null))))))); })()
            : true
        );
        const dyn1 = xaGtypChkApplyClaims(hn, tail(arg_vals), remOrig, nth(1n, ft0), env, state, nth(2n, ap));
        return xaGtypCallFnType(hn, ft0, nth(0n, ap), nth(1n, ap), env, state, dyn1);
      }
    })() : (al_truthy(hasVn) ? xaVluApplyVn(hn, ft0, args_orig, arg_vals, env, state, dyn) : (al_truthy(strictPos) ? xaGtypApplyStrictPos(hn, ft0, tail(arg_vals), remOrig, env, state, dyn) : (() => {
      const bad = (
        (al_truthy(sp) && (hasVn === null) && (isRest === null))
          ? xaGtypApplyBadArity(xaListLen(nth(1n, ft0)), tail(arg_vals), remOrig, env, state, dyn)
          : null
      );
      if ((!(bad === null))) {
        return xaGtypCallFnType(hn, ft0, nth(0n, bad), nth(1n, bad), env, state, nth(2n, bad));
      } else {
        const dyn1 = xaGtypChkApplyClaims(hn, tail(arg_vals), remOrig, nth(1n, ft0), env, state, dyn);
        return xaGtypCallFnType(hn, ft0, nth(1n, ft0), null, env, state, dyn1);
      }
    })())));
    if (al_equal(hn, "spawn")) {
      return cons("pid", tail(r));
    } else {
      return r;
    }
  } else if (((ft0 === null) ||
    al_equal(ft0, "fn") ||
    al_equal(ft0, "__err__") ||
    (pairp(ft0) && al_equal(head(ft0), "uv")))) {
    const _tl = xaGtypChkApplyTail(hn, tail(arg_vals), state, head(dyn));
    return null;
  } else {
    throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to " + (hn + (" expected function, got " + xaGtypFmtEval(ft0, head(dyn), null)))))));
  }
}

/**
 * Joins a fold's initial accumulator type `tinit` and step-result type `tret`: preserves typed `(pid M)` protocols
 * (including nested containers) under `--strict-types` instead of letting bare `pid` overwrite them via gradual
 * unification.
 */
export function xaGtypStrictFoldAccJoin(tinit: unknown, tret: unknown, dyn: unknown, strictP: unknown): unknown {
  if (al_equal(tinit, "__err__")) {
    return cons(tret, dyn);
  } else if (al_equal(tret, "__err__")) {
    return cons(tinit, dyn);
  } else if (((tinit === null) || al_truthy(xaGtypEaP(tinit)) || al_truthy(xaGtypJaP(tinit)))) {
    return cons(xaGtypFoldUnkJoin(tinit, tret, head(dyn)), dyn);
  } else if (((tret === null) || al_truthy(xaGtypEaP(tret)) || al_truthy(xaGtypJaP(tret)))) {
    return cons(xaGtypFoldUnkJoin(tret, tinit, head(dyn)), dyn);
  } else if (al_truthy(xaGtypJaWashP(tinit, tret, head(dyn)))) {
    return xaGtypJoin2Strict(tinit, tret, dyn, strictP);
  } else if ((al_truthy(strictP) && al_truthy(xaGtypPidGradualPairP(tinit, tret)))) {
    return cons(xaGtypPidStrictJoin(tinit, tret), dyn);
  } else {
    const ur = xaGtypUnifyOne(tinit, tret, dyn);
    if (al_truthy(head(ur))) {
      const dyn5 = tail(ur);
      return xaGtypStrictPidMerge2(tinit, tret, xaGtypBotKeep(tinit, tret, head(dyn5)), dyn5, strictP);
    } else {
      const ur2 = xaGtypUnifyOne(tret, tinit, dyn);
      if (al_truthy(head(ur2))) {
        const dyn5 = tail(ur2);
        return xaGtypStrictPidMerge2(tret, tinit, xaGtypBotKeep(tret, tinit, head(dyn5)), dyn5, strictP);
      } else {
        return cons(["u", tinit, tret], dyn);
      }
    }
  }
}

/**
 * Summarizes the value type of a dereferenced record `tm` for map-level operations (`map-fold`, `map-merge`):
 * returns `('open . dyn)` for open records, `('empty . dyn)` for empty closed records, `('het . dyn)` for plain
 * non-effect heterogeneous records in gradual mode, or `(val-type . dyn)` (closed union when strict or carrying
 * effects, negative obligations, or typed pids).
 */
export function xaGtypRecValType(tm: unknown, dyn: unknown, strictP: unknown): unknown {
  const fv = xaGtrecFlat(tm, head(dyn));
  const fs = xaGtrecFFields(fv);
  if (al_truthy(xaGtrecFOpen(fv))) {
    return cons(sym("open"), dyn);
  } else {
    const ftys = xaGtrecFieldTypes(fs, null);
    if ((ftys === null)) {
      return cons(sym("empty"), dyn);
    } else {
      const jr = xaGtypJoinList(ftys, dyn, strictP);
      const jv = head(jr);
      const dyn1 = tail(jr);
      const sub = head(dyn1);
      if (((jv === null) || al_equal(jv, "__het__") || al_truthy(xaGtypJaP(jv)))) {
        if ((al_truthy(strictP) ||
          al_truthy(xaGtypTypeHasEffP(ftys)) ||
          al_truthy(xaGtypAnyNegP(ftys, sub)) ||
          al_truthy(xaGtypAnyTypedPidP(ftys, sub)))) {
          return cons(xaGtypMkOr(xaGtypResolveList(ftys, sub, null)), dyn1);
        } else {
          return cons(sym("het"), dyn1);
        }
      } else {
        return cons(jv, dyn1);
      }
    }
  }
}

/**
 * Joins two map key/value slot types `a` and `b` for record/map merging: closes heterogeneous joins to `(or a b)`
 * when `strict-p` or when either slot carries effects, negative obligations, or typed pids; returns `('wide . dyn)`
 * only in plain gradual mode.
 */
export function xaGtypMergeSlotClosed(a: unknown, b: unknown, dyn: unknown, strictP: unknown): unknown {
  const jr = xaGtypJoin2Strict(a, b, dyn, true);
  const jv = head(jr);
  const dyn1 = tail(jr);
  const sub = head(dyn1);
  if ((!((jv === null) || al_equal(jv, "__het__") || al_truthy(xaGtypJaP(jv))))) {
    return cons(jv, dyn1);
  } else {
    const pairLs = [a, b];
    if ((al_truthy(strictP) ||
      al_truthy(xaGtypTypeHasEffP(pairLs)) ||
      al_truthy(xaGtypAnyNegP(pairLs, sub)) ||
      al_truthy(xaGtypAnyTypedPidP(pairLs, sub)))) {
      return cons(xaGtypMkOr(xaGtypResolveList(pairLs, sub, null)), dyn1);
    } else {
      return cons(sym("wide"), dyn1);
    }
  }
}

/**
 * Merges a closed record `rec-t` with a typed or inferred map `map-t` (`("g"|"m" "map" (K V))`): returns
 * `(result-type . dyn)`, or `nil` when widening to bare `map` is required.
 */
export function xaGtypRecMergeMap(recT: unknown, mapT: unknown, dyn: unknown, strictP: unknown): unknown {
  const rr = xaGtypRecValType(recT, dyn, strictP);
  if (al_eq(head(rr), sym("empty"))) {
    return cons(mapT, tail(rr));
  } else if ((al_eq(head(rr), sym("open")) || al_eq(head(rr), sym("het")))) {
    return null;
  } else {
    const rv = head(rr);
    const dyn1 = tail(rr);
    const mk = nth(0n, nth(2n, mapT));
    const mv = nth(1n, nth(2n, mapT));
    const rk = xaGtypMergeSlotClosed("sym", mk, dyn1, strictP);
    if (al_eq(head(rk), sym("wide"))) {
      return null;
    } else {
      const rv2 = xaGtypMergeSlotClosed(rv, mv, tail(rk), strictP);
      if (al_eq(head(rv2), sym("wide"))) {
        return null;
      } else {
        return cons(["g", "map", [head(rk), head(rv2)]], tail(rv2));
      }
    }
  }
}

/**
 * Widens a variable-index update `(vec-set|put tup idx val)` when `val` does not fit every slot of `tup`: under
 * `--strict-types` (or whenever any slot/value carries positive effects or typed pids), produces
 * `(vec <joined-or-union>)` instead of `(vec any)` so slot types, effects, and `(pid M)` protocols stay sound,
 * while gradual negative-obligation cases keep `xa-gtyp-vecset-widen`.
 */
export function xaGtypVecsetTupleDyn(t0: unknown, ts: unknown, tval: unknown, state: unknown, dyn1: unknown): unknown {
  const strictP = al_vec_ref(state, 10n);
  const all = cons(tval, ts);
  const sub = head(dyn1);
  const mustClose = (
    al_truthy(strictP)
      ? strictP
      : al_or(
        xaGtypAnyTypedPidP(all, sub),
        () => ((!(al_truthy(xaGtypAnyNegP(all, sub)))) ? xaGtypTypeHasEffP(all) : null)
      )
  );
  if ((!al_truthy(mustClose))) {
    return cons(xaGtypVecsetWiden(t0, tval, ["g", "vec", [null]], sub), dyn1);
  } else {
    const jr = xaGtypJoinList(all, dyn1, strictP);
    const jt = head(jr);
    const dyn2 = tail(jr);
    const el = (
      ((jt === null) || al_equal(jt, "__het__") || al_truthy(xaGtypJaP(jt)))
        ? xaGtypMkOr(xaGtypResolveList(all, head(dyn2), null))
        : jt
    );
    return cons(["g", "vec", [el]], dyn2);
  }
}

/**
 * Types a dynamic-index read of heterogeneous vector literal slots `lits`: closes to a union under `--strict-types`
 * for concrete slots (or whenever any slot carries typed pids, strict newtypes, or positive effects without negative
 * obligations), while keeping gradual `ja` (and `lib/result`'s rigid-`tp` dynamic-index coercion) otherwise.
 */
export function xaGtypVecrefHetDyn(lits: unknown, state: unknown, dyn1: unknown): unknown {
  const sub = head(dyn1);
  if ((!pairp(lits))) {
    return cons(null, dyn1);
  } else if (((al_truthy(al_vec_ref(state, 10n)) &&
      (xaGtypAnyTpP(lits, sub) === null) &&
      (xaGtypAnyNilP(lits, sub) === null)) ||
    al_truthy(xaGtypAnyTypedPidP(lits, sub)) ||
    al_truthy(xaGtypStrictAnyNtP(lits, sub)) ||
    ((!(al_truthy(xaGtypAnyNegP(lits, sub)))) && al_truthy(xaGtypTypeHasEffP(lits))))) {
    const jr = xaGtypJoinList(lits, dyn1, al_vec_ref(state, 10n));
    const jt = head(jr);
    const dyn2 = tail(jr);
    const el = (
      ((jt === null) || al_equal(jt, "__het__") || al_truthy(xaGtypJaP(jt)))
        ? xaGtypMkOr(xaGtypResolveList(lits, head(dyn2), null))
        : jt
    );
    return cons(el, dyn2);
  } else {
    return cons(xaGtypMkJa(xaGtypResolveList(lits, sub, null)), dyn1);
  }
}

/**
 * Types a dynamic-index or slot-0 `(vec-ref|at nom idx)` on a nominal struct/ADT `t0`: slot 0 yields its header
 * type (`sym` for structs, `i64` for ADTs); a dynamic index under `--strict-types` (or when fields carry positive
 * effects without negative obligations, or typed pids) closes to the union of the header and all field types.
 */
export function xaGtypVecrefNomDyn(hn: unknown, t0: unknown, idx: unknown, state: unknown, dyn1: unknown): unknown {
  const st0 = al_vec_ref(state, 3n);
  const nm = ((stringp(t0) && al_truthy(xaTypIsStructP(t0))) ? al_sub(t0, 7n, al_len(t0)) : ((pairp(t0) &&
    al_equal(head(t0), "g") &&
    (!(al_truthy(xaStrIn(nth(1n, t0), "vec", "list", "pvec", "map", "pair", "tuple", "pid", "future")))) &&
    (xaGtrecNameP(nth(1n, t0)) === null)) ? nth(1n, t0) : null));
  const tm = ((nm === null) ? null : xaSbGetVal((" ?typmeta:" + nm), st0));
  if ((tm === null)) {
    return xaGtypVecrefNegChk(hn, t0, idx, state, xaGtypEvalVecrefPrim(t0, dyn1));
  } else {
    const hdrTy = (al_truthy(nth(3n, tm)) ? "i64" : "sym");
    if ((numberp(idx) && (!f64p(idx)) && al_equal(idx, 0n))) {
      return cons(hdrTy, dyn1);
    } else {
      const tmap = (pairp(t0) ? xaTaBindSubmap(nth(1n, tm), nth(2n, t0), null) : xaGtypTmOwnTmap(tm));
      const rawts = (al_truthy(nth(3n, tm)) ? xaDataVarsRawTypes(nth(2n, tm), null) : nth(2n, tm));
      const ftys = xaGtypRawList(rawts, tmap, st0, null);
      const all = cons(hdrTy, ftys);
      const sub = head(dyn1);
      if ((al_truthy(al_vec_ref(state, 10n)) ||
        al_truthy(xaGtypAnyTypedPidP(all, sub)) ||
        ((!(al_truthy(xaGtypAnyNegP(all, sub)))) && al_truthy(xaGtypTypeHasEffP(all))))) {
        return cons(xaGtypMkOr(xaGtypResolveList(all, sub, null)), dyn1);
      } else {
        return xaGtypVecrefNegChk(hn, t0, idx, state, xaGtypEvalVecrefPrim(t0, dyn1));
      }
    }
  }
}

/** True when any type term in `ts` contains a rigid type parameter `("tp" ...)`. */
export function xaGtypAnyTpP(ts: unknown, subst: unknown): unknown {
  if ((ts === null)) {
    return null;
  } else if (al_truthy(xaGtypTypeHasTpP(head(ts), subst))) {
    return true;
  } else {
    return xaGtypAnyTpP(tail(ts), subst);
  }
}

/** True when dereferenced `t0` names a user struct or ADT (monomorphic `"struct:..."` or generic `("g" Name ...)`). */
export function xaGtypNomStructOrAdtP(t0: unknown): unknown {
  return al_or(
    (stringp(t0) ? xaTypIsStructP(t0) : null),
    () => (
      pairp(t0) &&
      (
        al_equal(head(t0), "g") &&
        (
          al_bool((!(al_truthy(xaStrIn(nth(1n, t0), "vec", "list", "pvec", "map", "pair", "tuple", "pid", "future"))))) &&
          al_bool((xaGtrecNameP(nth(1n, t0)) === null))
        )
      )
    )
  );
}

/**
 * Joins a non-empty list of types `ts`, closing heterogeneous results to `(or ...)` so neither `--strict-types` nor
 * typed-pid/effect slots decay to `any`.
 */
export function xaGtypCloseOrJoin(ts: unknown, state: unknown, dyn: unknown): unknown {
  const jr = xaGtypJoinList(ts, dyn, al_vec_ref(state, 10n));
  const jt = head(jr);
  const dyn2 = tail(jr);
  const el = (
    ((jt === null) || al_equal(jt, "__het__") || al_truthy(xaGtypJaP(jt)))
      ? xaGtypMkOr(xaGtypResolveList(ts, head(dyn2), null))
      : jt
  );
  return cons(el, dyn2);
}

/**
 * Types a constant-index `(vec-ref|at adt idx)` (`idx >= 1`) on an ADT: collects slot `idx` across every variant
 * holding it and returns their union under `--strict-types` or when carrying typed pids/effects/negative obligations.
 */
export function xaGtypAdtConstSlot(vars: unknown, idx: unknown, tmap: unknown, st0: unknown, state: unknown, dyn1: unknown): unknown {
  const nt = xaGtypAdtHeldSlots(vars, idx, tmap, st0, null);
  if ((nt === null)) {
    return cons((al_truthy(al_vec_ref(state, 10n)) ? "__unk__" : null), dyn1);
  } else if ((al_truthy(al_vec_ref(state, 10n)) ||
    al_truthy(xaGtypTypeHasEffP(nt)) ||
    al_truthy(xaGtypAnyTypedPidP(nt, head(dyn1))) ||
    al_truthy(xaGtypAnyNegP(nt, head(dyn1))))) {
    return cons(((tail(nt) === null) ? head(nt) : xaGtypMkOr(nt)), dyn1);
  } else {
    return cons(xaGtypAdtSlotType(vars, idx, tmap, st0), dyn1);
  }
}

/**
 * Types a read from a heterogeneous list `("h" "list" lits)`: closes `lits` to a union under `--strict-types` or when
 * any element carries typed pids or positive effects (without negative obligations), else returns gradual `any`.
 */
export function xaGtypHlistElem(lits: unknown, state: unknown, dyn: unknown): unknown {
  const sub = head(dyn);
  if ((pairp(lits) &&
    (al_truthy(al_vec_ref(state, 10n)) ||
      al_truthy(xaGtypAnyTypedPidP(lits, sub)) ||
      ((!(al_truthy(xaGtypAnyNegP(lits, sub)))) && al_truthy(xaGtypTypeHasEffP(lits)))))) {
    return xaGtypCloseOrJoin(lits, state, dyn);
  } else {
    return cons(null, dyn);
  }
}

/** Walks a `("g" "pair" (A B))` chain tail-recursively, returning `(elems-in-order . terminal-tail)`. */
export function xaGtypPairSpine(t0: unknown, subst: unknown, acc: unknown): unknown {
  const d = xaGtypDeref(t0, subst);
  if ((pairp(d) &&
    al_equal(head(d), "g") &&
    al_equal(nth(1n, d), "pair") &&
    al_equal(xaListLen(nth(2n, d)), 2n))) {
    return xaGtypPairSpine(nth(1n, nth(2n, d)), subst, cons(nth(0n, nth(2n, d)), acc));
  } else {
    return cons(reverse(acc), d);
  }
}

/** Walks `idx` steps down a `("g" "pair" ...)` chain for constant-index `nth`/`elt`. */
export function xaGtypPairNthStep(cur: unknown, idx: unknown, state: unknown, dyn: unknown): unknown {
  const d = xaGtypDeref(cur, head(dyn));
  if (al_equal(d, "nil")) {
    return cons("nil", dyn);
  } else if ((pairp(d) &&
    al_equal(head(d), "g") &&
    al_equal(nth(1n, d), "pair") &&
    al_equal(xaListLen(nth(2n, d)), 2n))) {
    if ((idx === 0n)) {
      return cons(xaGtypResolveEval(nth(0n, nth(2n, d)), head(dyn), null), dyn);
    } else {
      return xaGtypPairNthStep(nth(1n, nth(2n, d)), (idx - 1n), state, dyn);
    }
  } else if ((pairp(d) &&
    al_equal(head(d), "g") &&
    al_equal(nth(1n, d), "list") &&
    al_equal(xaListLen(nth(2n, d)), 1n))) {
    return cons(xaGtypResolveEval(head(nth(2n, d)), head(dyn), null), dyn);
  } else if ((pairp(d) && al_equal(head(d), "h") && al_equal(nth(1n, d), "list"))) {
    return xaGtypHlistElem(xaNthSafe(2n, d), state, dyn);
  } else if (al_equal(xaGtypTpRefKind(d), "pair")) {
    return cons((al_truthy(al_vec_ref(state, 10n)) ? xaGtypTpElem(d, "#e") : null), dyn);
  } else {
    return cons(null, dyn);
  }
}

/** Collects all element types of a proper `("g" "pair" ...)` spine (`nil` when improper/unknown). */
export function xaGtypPairElems(t0: unknown, state: unknown, subst: unknown): unknown {
  const sp = xaGtypPairSpine(t0, subst, null);
  const es = head(sp);
  const tl = tail(sp);
  if (al_equal(tl, "nil")) {
    return es;
  } else if ((pairp(tl) &&
    al_equal(head(tl), "g") &&
    al_equal(nth(1n, tl), "list") &&
    al_equal(xaListLen(nth(2n, tl)), 1n))) {
    return xaAppendFast(es, [head(nth(2n, tl))]);
  } else if ((pairp(tl) &&
    al_equal(head(tl), "h") &&
    al_equal(nth(1n, tl), "list") &&
    pairp(xaNthSafe(2n, tl)))) {
    return xaAppendFast(es, xaNthSafe(2n, tl));
  } else if (al_equal(xaGtypTpRefKind(tl), "pair")) {
    if (al_truthy(al_vec_ref(state, 10n))) {
      return xaAppendFast(es, [xaGtypTpElem(tl, "#e")]);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Types `(nth idx pair)` and `(elt pair idx)` on a `("g" "pair" ...)` chain: steps exact literal indices and closes
 * dynamic indices to a union under `--strict-types` or when elements carry typed pids/positive effects.
 */
export function xaGtypPairNth(idx: unknown, t0: unknown, state: unknown, dyn: unknown): unknown {
  if ((numberp(idx) && (!f64p(idx)) && (idx >= 0n))) {
    return xaGtypPairNthStep(t0, idx, state, dyn);
  } else {
    const all = xaGtypPairElems(t0, state, head(dyn));
    if ((pairp(all) &&
      (al_truthy(al_vec_ref(state, 10n)) ||
        al_truthy(xaGtypAnyTypedPidP(all, head(dyn))) ||
        ((!(al_truthy(xaGtypAnyNegP(all, head(dyn))))) && al_truthy(xaGtypTypeHasEffP(all)))))) {
      return xaGtypCloseOrJoin(all, state, dyn);
    } else {
      return cons(null, dyn);
    }
  }
}

/**
 * Types `(reverse p)` on a `("g" "pair" ...)` chain: preserves single-element `(pair A nil)` and joins multi-element
 * proper spines into `(list E)` (closing heterogeneous spines under `--strict-types` or typed-pid/effect elements).
 */
export function xaGtypReversePair(t0: unknown, state: unknown, dyn: unknown): unknown {
  const sub = head(dyn);
  const sp = xaGtypPairSpine(t0, sub, null);
  const es = head(sp);
  const tl = tail(sp);
  if ((al_equal(tl, "nil") && pairp(es) && (tail(es) === null))) {
    return cons(t0, dyn);
  } else {
    const all = xaGtypPairElems(t0, state, sub);
    if ((all === null)) {
      return cons(null, dyn);
    } else {
      const jr = xaGtypJoinList(all, dyn, al_vec_ref(state, 10n));
      const jt = head(jr);
      const dyn1 = tail(jr);
      if (al_equal(jt, "__het__")) {
        if ((al_truthy(al_vec_ref(state, 10n)) ||
          al_truthy(xaGtypAnyTypedPidP(all, head(dyn1))) ||
          ((!(al_truthy(xaGtypAnyNegP(all, head(dyn1))))) && al_truthy(xaGtypTypeHasEffP(all))))) {
          return cons(["g", "list", [xaGtypMkOr(xaGtypResolveList(all, head(dyn1), null))]], dyn1);
        } else {
          return cons(xaGtypMkHetList(all, head(dyn1)), dyn1);
        }
      } else if ((jt === null)) {
        return cons("list", dyn1);
      } else {
        return cons(["g", "list", [jt]], dyn1);
      }
    }
  }
}

/** Extracts the element type of a typed list, proper pair spine, or heterogeneous list for `assoc`/`member`, or `nil`. */
export function xaGtypSeqListElem(t1: unknown, state: unknown, dyn: unknown): unknown {
  const uw = xaGtypUnwrapOptLoop(t1, head(dyn), null);
  const d = head(uw);
  if ((pairp(d) &&
    al_equal(head(d), "g") &&
    al_equal(nth(1n, d), "list") &&
    al_equal(xaListLen(nth(2n, d)), 1n))) {
    return cons(xaGtypResolveEval(head(nth(2n, d)), head(dyn), null), dyn);
  } else if ((pairp(d) &&
    al_equal(head(d), "g") &&
    al_equal(nth(1n, d), "pair") &&
    al_equal(xaListLen(nth(2n, d)), 2n))) {
    const all = xaGtypPairElems(d, state, head(dyn));
    if (pairp(all)) {
      return xaGtypCloseOrJoin(all, state, dyn);
    } else {
      return cons(null, dyn);
    }
  } else if ((pairp(d) && al_equal(head(d), "h") && al_equal(nth(1n, d), "list"))) {
    return xaGtypHlistElem(xaNthSafe(2n, d), state, dyn);
  } else {
    return cons(null, dyn);
  }
}

/**
 * Types `(assoc k xs)` and `(member x xs)` on typed lists/pairs/heterogeneous lists: `assoc` returns `(? E)` under
 * `--strict-types` (or when elements carry typed pids); `member` returns `(list E)` when elements carry typed pids or
 * rigid type parameters (preserving `-> bool` predicate uses of `(member s strs)`), else falls back to gradual `any`.
 */
export function xaGtypEvalAssocMember(hn: unknown, t1: unknown, state: unknown, dyn: unknown): unknown {
  if (al_equal(t1, "nil")) {
    return cons("nil", dyn);
  } else if ((pairp(t1) && al_equal(head(t1), "tp"))) {
    if (al_equal(xaGtypTpRefKind(t1), "nil")) {
      return cons("nil", dyn);
    } else if (al_equal(hn, "assoc")) {
      return xaGtypVecrefNegChk(
        hn,
        t1,
        null,
        state,
        cons((al_truthy(al_vec_ref(state, 10n)) ? xaGtypMkOpt(xaGtypTpElem(t1, "#0")) : null), dyn)
      );
    } else {
      return xaGtypVecrefNegChk(
        hn,
        t1,
        null,
        state,
        cons(
          (al_truthy(al_vec_ref(state, 10n)) ? xaGtypMkOpt(xaGtypTpDerived(t1, "#m", "pair")) : null),
          dyn
        )
      );
    }
  } else {
    const er = xaGtypSeqListElem(t1, state, dyn);
    const el = head(er);
    const dyn1 = tail(er);
    const sub = head(dyn1);
    if ((el === null)) {
      return null;
    } else if (al_equal(hn, "assoc")) {
      if ((al_truthy(al_vec_ref(state, 10n)) || al_truthy(xaGtypTypeHasTypedPidP(el, sub)))) {
        return cons(xaGtypMkOpt(el), dyn1);
      } else {
        return null;
      }
    } else if ((al_truthy(xaGtypTypeHasTypedPidP(el, sub)) ||
      al_truthy(xaGtypStrictKeepValP(el, sub)) ||
      (al_truthy(al_vec_ref(state, 10n)) && al_truthy(xaGtypTypeHasTpP(el, sub))))) {
      return cons(["g", "list", [el]], dyn1);
    } else {
      return null;
    }
  }
}

/**
 * Types a dynamic-index `(vec-get-or tup idx def)` on a tuple: closes all slot types plus `def` to a union under
 * `--strict-types` or when any member carries typed pids/positive effects, preserving gradual fallback otherwise.
 */
export function xaGtypTupleGetorDyn(hn: unknown, t0: unknown, ts: unknown, tdef: unknown, state: unknown, dyn1: unknown): unknown {
  const all = cons(tdef, ts);
  const sub = head(dyn1);
  if ((al_truthy(al_vec_ref(state, 10n)) ||
    al_truthy(xaGtypAnyTypedPidP(all, sub)) ||
    ((!(al_truthy(xaGtypAnyNegP(all, sub)))) && al_truthy(xaGtypTypeHasEffP(all))))) {
    return xaGtypCloseOrJoin(all, state, dyn1);
  } else {
    const _k = xaGtypNegKeptChk(hn, [t0, tdef], null, state, sub);
    return cons(null, dyn1);
  }
}

/**
 * Result type of `(xa-try thunk)` for evaluated thunk type `ft`: under `--strict-types`, returns the exact
 * disjoint tagged-tuple union `(or (tuple 'ok R) (tuple 'err str))` whenever the thunk has a known return type `R`
 * (or `(tuple 'err str)` for diverging `"__err__"`), so `(at r 1)` cannot erase `R` to gradual `any` while
 * `(if (eq (at r 0) 'ok) (at r 1) ...)` narrows `(at r 1)` cleanly to `R`.
 */
export function xaGtypXatryRet(ft: unknown, state: unknown, subst: unknown): unknown {
  const d = xaGtypDeref(ft, subst);
  if ((al_truthy(al_vec_ref(state, 10n)) && pairp(d) && al_equal(head(d), "fn"))) {
    const r = xaGtypDeref(nth(2n, d), subst);
    if ((r === null)) {
      return "vec";
    } else if (al_equal(r, "__err__")) {
      return ["g", "tuple", ["sym:err", "str"]];
    } else {
      const rr = xaGtypResolveEval(nth(2n, d), subst, null);
      return xaGtypMkOr([["g", "tuple", ["sym:ok", rr]], ["g", "tuple", ["sym:err", "str"]]]);
    }
  } else {
    return "vec";
  }
}

/**
 * Continuation handler for `xa-gtyp-cont-at` kind-12 frames (`xa-try`, `catch-return`, `return-val`): runs
 * `xa-gtyp-chk-any-args` and preserves strict results of `xa-try` under `--strict-types`.
 */
export function xaGtypContAt12(val: unknown, fr: unknown, rem: unknown, state: unknown, dyn: unknown): unknown {
  const dyn1 = xaGtypChkAnyArgs(al_vec_ref(fr, 3n), [val], state, dyn);
  const rt = (
    al_equal(al_vec_ref(fr, 3n), "xa-try")
      ? xaGtypXatryRet(val, state, head(dyn1))
      : al_vec_ref(fr, 1n)
  );
  return xaGtypCont(rt, al_vec_ref(fr, 2n), rem, state, dyn1);
}

/** Types `car`/`cadr` on a heterogeneous list `base` (`("h" "list" lits)`), preserving optional wrapping `optp`. */
export function xaGtypHlistCarRes(base: unknown, optp: unknown, state: unknown, dyn: unknown): unknown {
  const r = xaGtypHlistElem(xaNthSafe(2n, base), state, dyn);
  return cons(((head(r) === null) ? null : xaGtypOptRes(head(r), optp, head(tail(r)))), tail(r));
}

/**
 * True when `cdr`/`cddr` on heterogeneous list `base` should preserve its element list under `--strict-types`
 * (leaving negative-obligation lists to fail at `cdr` via `xa-gtyp-read-neg-chk`).
 */
export function xaGtypHlistCdrKeepP(base: unknown, state: unknown, subst: unknown): unknown {
  return (
    pairp(base)
      ? (
        al_equal(head(base), "h")
          ? (
            al_equal(nth(1n, base), "list")
              ? (al_truthy(al_vec_ref(state, 10n)) ? al_bool((xaGtypEffClaimNegP(base, subst) === null)) : null)
              : null
          )
          : null
      )
      : null
  );
}

/**
 * Common type of all field types when they are equal, closing heterogeneous closed records carrying typed `(pid M)`
 * protocols (or nominal newtypes, function types, or rigid type parameters under `--strict-types`) to `(or ...)` so
 * widening to `(map sym V)` cannot erase them, else nil (gradual `any`).
 */
export function xaGtrecCommonTypeClose(fields: unknown, subst: unknown): unknown {
  const ct = xaGtrecCommonTypeLoop(tail(fields), subst, xaGtypResolveEval(nth(2n, head(fields)), subst, null));
  if ((!(ct === null))) {
    return ct;
  } else {
    const ftys = xaGtrecFieldTypes(fields, null);
    if ((al_truthy(xaGtypAnyTypedPidP(ftys, subst)) || al_truthy(xaGtypStrictAnyKeepP(ftys, subst)))) {
      return xaGtypMkOr(xaGtypResolveList(ftys, subst, null));
    } else {
      return null;
    }
  }
}

/** Worker of `xa-gtrec-common-type-close` checking whether every remaining field resolves to `acc`. */
export function xaGtrecCommonTypeLoop(fields: unknown, subst: unknown, acc: unknown): unknown {
  if ((fields === null)) {
    return acc;
  } else if (al_equal(xaGtypResolveEval(nth(2n, head(fields)), subst, null), acc)) {
    return xaGtrecCommonTypeLoop(tail(fields), subst, acc);
  } else {
    return null;
  }
}

/**
 * Types `(vec-set|put v idx val)` on bare `"vec"` or heterogeneous `("h" "vec" lits)`: preserves closed element unions
 * for literal heterogeneous vectors under `--strict-types` or when slots/value carry typed pids.
 */
export function xaGtypVecsetHetArm(hn: unknown, t0: unknown, t1: unknown, tval: unknown, state: unknown, dyn: unknown): unknown {
  const dyn2 = xaGtypChkArgPairs(hn, [t1], ["i64"], state, dyn);
  const lits = ((pairp(t0) && al_equal(head(t0), "h")) ? xaNthSafe(2n, t0) : null);
  const sub = head(dyn2);
  if ((pairp(lits) &&
    (al_truthy(al_vec_ref(state, 10n)) || al_truthy(xaGtypAnyTypedPidP(cons(tval, lits), sub))))) {
    return xaGtypVecsetTupleDyn(t0, lits, tval, state, dyn2);
  } else {
    return cons(xaGtypVecsetWiden(t0, tval, "vec", sub), dyn2);
  }
}

/** Types `at`/`vec-ref` on a closed union by checking negative-obligation refusal first, then joining each member's element type. */
export function xaGtypEvalVecrefOr(hn: unknown, ms: unknown, t0: unknown, idx: unknown, args_orig: unknown, arg_vals: unknown, env: unknown, state: unknown, dyn: unknown): unknown {
  const _nc = xaGtypVecrefNegChk(hn, t0, idx, state, cons(null, dyn));
  return xaGtypEvalVecrefOrLoop(hn, ms, args_orig, arg_vals, env, state, dyn, null);
}

/** Worker of `xa-gtyp-eval-vecref-or`. */
export function xaGtypEvalVecrefOrLoop(hn: unknown, ms: unknown, args_orig: unknown, arg_vals: unknown, env: unknown, state: unknown, dyn: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return xaMtyJoinAll(reverse(acc), null, dyn);
  } else {
    const r = xaGtypEvalVecref(hn, args_orig, cons(head(ms), tail(arg_vals)), env, state, dyn);
    return xaGtypEvalVecrefOrLoop(hn, tail(ms), args_orig, arg_vals, env, state, tail(r), cons(head(r), acc));
  }
}

/** Types `vec-set`/`put` on a closed union by checking the index and value against every member and joining the results. */
export function xaGtypEvalVecsetOr(hn: unknown, ms: unknown, args_orig: unknown, arg_vals: unknown, state: unknown, dyn: unknown): unknown {
  return xaGtypEvalVecsetOrLoop(hn, ms, args_orig, arg_vals, state, dyn, null);
}

/** Worker of `xa-gtyp-eval-vecset-or`. */
export function xaGtypEvalVecsetOrLoop(hn: unknown, ms: unknown, args_orig: unknown, arg_vals: unknown, state: unknown, dyn: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return xaMtyJoinAll(reverse(acc), null, dyn);
  } else {
    const r = xaGtypEvalVecset(hn, args_orig, cons(head(ms), tail(arg_vals)), state, dyn);
    return xaGtypEvalVecsetOrLoop(hn, tail(ms), args_orig, arg_vals, state, tail(r), cons(head(r), acc));
  }
}

/** Types `at`/`vec-ref` on a tuple `("g" "tuple" ts)` with constant-index bounds checking or dynamic slot join. */
export function xaGtypEvalVecrefTuple(hn: unknown, idx: unknown, ts: unknown, arg_vals: unknown, state: unknown, dyn: unknown): unknown {
  const dyn1 = xaGtypChkArgPairs(hn, [nth(1n, arg_vals)], ["i64"], state, dyn);
  const n = xaListLen(ts);
  if ((numberp(idx) && (!f64p(idx)))) {
    const ridx = ((idx < 0n) ? (n + idx) : idx);
    if (((ridx < 0n) || (ridx >= n))) {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": tuple index " + (al_str(idx) + (" out of bounds for " + (al_str(n) + "-tuple")))))));
    } else {
      return cons(xaGtypResolveEval(nth(ridx, ts), head(dyn1), null), dyn1);
    }
  } else {
    const jr = xaGtypJoinList(ts, dyn1, al_vec_ref(state, 10n));
    if ((al_equal(head(jr), "__het__") &&
      (al_truthy(al_vec_ref(state, 10n)) ||
        al_truthy(xaGtypTypeHasEffP(ts)) ||
        al_truthy(xaGtypAnyNegP(ts, head(tail(jr)))) ||
        al_truthy(xaGtypAnyTypedPidP(ts, head(tail(jr))))))) {
      return cons(xaGtypMkOr(xaGtypResolveList(ts, head(tail(jr)), null)), tail(jr));
    } else {
      return cons(
        (
          al_equal(head(jr), "__het__")
            ? xaGtypMkJa(xaGtypResolveList(ts, head(tail(jr)), null))
            : head(jr)
        ),
        tail(jr)
      );
    }
  }
}

/** Types `vec-set`/`put` on a tuple `t0 = ("g" "tuple" ts)` with constant-index bounds checking or dynamic slot update. */
export function xaGtypEvalVecsetTuple(hn: unknown, t0: unknown, idx: unknown, t1: unknown, tval: unknown, state: unknown, dyn: unknown): unknown {
  const dyn1 = xaGtypChkArgPairs(hn, [t1], ["i64"], state, dyn);
  const ts = nth(2n, t0);
  const n = xaListLen(ts);
  if ((numberp(idx) && (!f64p(idx)))) {
    const ridx = ((idx < 0n) ? (n + idx) : idx);
    if (((ridx < 0n) || (ridx >= n))) {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": tuple index " + (al_str(idx) + (" out of bounds for " + (al_str(n) + "-tuple")))))));
    } else {
      const dyn2 = xaGtypChkArgPairs(hn, [tval], [xaGtypBotExp(tval, nth(ridx, ts), head(dyn1))], state, dyn1);
      return cons(
        xaGtypResolveEval(
          ["g", "tuple", xaGtypBotKeepSlots(ts, tval, ridx, 0n, head(dyn2), null)],
          head(dyn2),
          null
        ),
        dyn2
      );
    }
  } else {
    const fr = xaGtypFitsAllSlots(ts, tval, dyn1);
    if (al_truthy(head(fr))) {
      return cons(
        xaGtypResolveEval(
          ["g", "tuple", xaGtypBotKeepSlots(ts, tval, null, 0n, head(tail(fr)), null)],
          head(tail(fr)),
          null
        ),
        tail(fr)
      );
    } else {
      return xaGtypVecsetTupleDyn(t0, ts, tval, state, dyn1);
    }
  }
}

/** Extracts the lowercase struct name from `(quote __struct_<name>)`, or nil. */
export function xaGtypQuotedStructTag(q: unknown): unknown {
  if ((pairp(q) &&
    al_equal(head(q), sym("quote")) &&
    pairp(tail(q)) &&
    (tail(tail(q)) === null) &&
    symbolp(nth(1n, q)))) {
    const qs = stringDowncase(al_str(nth(1n, q)));
    if (((al_len(qs) >= 10n) && al_equal(al_sub(qs, 0n, 9n), "__struct_"))) {
      return al_sub(qs, 9n, al_len(qs));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Extracts the lowercase symbol name from `(quote <sym>)`, or nil. */
export function xaGtypQuotedSymTag(q: unknown): unknown {
  if ((pairp(q) &&
    al_equal(head(q), sym("quote")) &&
    pairp(tail(q)) &&
    (tail(tail(q)) === null) &&
    symbolp(nth(1n, q)) &&
    (!(nth(1n, q) === null)))) {
    return stringDowncase(al_str(nth(1n, q)));
  } else {
    return null;
  }
}

/** Extracts `(var-name . is-vecref)` from an unshadowed `(at v 0)` or `(vec-ref v 0)` expression, or nil. */
export function xaGtypSlot0Var(e: unknown, env: unknown, state: unknown): unknown {
  if ((pairp(e) &&
    symbolp(head(e)) &&
    al_truthy((() => {
      const bn = xaBiName(al_str(head(e)));
      return (
        (al_equal(bn, "vec-ref") || al_equal(bn, "at"))
          ? xaGtypUnshadowedBiP(al_str(head(e)), env, state)
          : null
      );
    })()) &&
    al_equal(xaListLen(tail(e)), 2n) &&
    symbolp(nth(1n, e)) &&
    (!(nth(1n, e) === null)) &&
    al_equal(nth(2n, e), 0n))) {
    return cons(al_str(nth(1n, e)), al_equal(xaBiName(al_str(head(e))), "vec-ref"));
  } else {
    return null;
  }
}

/** True when union member `m` is NOT a tagged tuple whose slot-0 singleton symbol provably differs from `tag`. */
export function xaGtypTupleTagMayP(m: unknown, tag: unknown, subst: unknown): unknown {
  const d = xaGtypDeref(m, subst);
  if ((pairp(d) && al_equal(head(d), "g") && al_equal(nth(1n, d), "tuple") && pairp(nth(2n, d)))) {
    const s0 = xaGtypDeref(head(nth(2n, d)), subst);
    if (al_truthy(xaSymLitP(s0))) {
      return al_equal(xaSymLitName(s0), tag);
    } else {
      return true;
    }
  } else {
    return true;
  }
}

/** Filters closed-union members `ms` to those whose slot-0 tag can equal `tag`. */
export function xaGtypNarrowTupleTagMs(ms: unknown, tag: unknown, subst: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return reverse(acc);
  } else {
    return xaGtypNarrowTupleTagMs(tail(ms), tag, subst, (al_truthy(xaGtypTupleTagMayP(head(ms), tag, subst)) ? cons(head(ms), acc) : acc));
  }
}

/**
 * Narrows a closed-union local in `env` on an unshadowed boxed-struct tag test `(eq (vec-ref v 0) '__struct_<base>)`
 * or tagged-tuple discriminant test `(eq (at|vec-ref v 0) '<sym>)`. Only `vec-ref` narrows structs because `at` also
 * indexes lists and pairs that can carry a struct tag symbol at index 0.
 */
export function xaGtypNarrowStructTagEnv(c: unknown, mset: unknown, env: unknown, state: unknown, dyn: unknown): unknown {
  if ((pairp(c) &&
    symbolp(head(c)) &&
    al_equal(xaListLen(tail(c)), 2n) &&
    al_truthy((() => {
      const rhn = al_str(head(c));
      return (al_equal(xaBiName(rhn), "eq") ? xaGtypUnshadowedBiP(rhn, env, state) : null);
    })()))) {
    const a = nth(1n, c);
    const b = nth(2n, c);
    const va = xaGtypSlot0Var(a, env, state);
    const vb = ((va === null) ? xaGtypSlot0Var(b, env, state) : null);
    const vpr = ((!(va === null)) ? va : vb);
    const vn = (pairp(vpr) ? head(vpr) : null);
    const isVr = (pairp(vpr) ? tail(vpr) : null);
    const qexpr = ((!(va === null)) ? b : a);
    const stag = (((!(vn === null)) && al_truthy(isVr)) ? xaGtypQuotedStructTag(qexpr) : null);
    const qsym = (((vn === null) || (!(stag === null))) ? null : xaGtypQuotedSymTag(qexpr));
    if (((vn === null) || ((stag === null) && (qsym === null)) || al_truthy(xaSbHasP(vn, mset)))) {
      return env;
    } else {
      const hit = xaAvlGet(vn, head(env));
      if ((hit === null)) {
        return env;
      } else {
        const cur = xaGtypDerefRaw(tail(hit), head(dyn));
        if ((xaGtypOrP(cur) === null)) {
          return env;
        } else if ((!(stag === null))) {
          const sres = xaGtypNarrowStructType(stag, cur, true, true, true, head(dyn), al_vec_ref(state, 3n));
          if ((sres === null)) {
            return env;
          } else {
            return xaGtypEnvPut(vn, tail(sres), env);
          }
        } else {
          const ms = nth(1n, cur);
          const kept = xaGtypNarrowTupleTagMs(ms, qsym, head(dyn), null);
          if ((pairp(kept) && (xaListLen(kept) < xaListLen(ms)))) {
            return xaGtypEnvPut(vn, ((tail(kept) === null) ? head(kept) : xaGtypMkOr(kept)), env);
          } else {
            return env;
          }
        }
      }
    }
  } else {
    return env;
  }
}

