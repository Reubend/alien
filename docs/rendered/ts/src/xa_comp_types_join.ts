// [Alien pure view (ts) | 149 fns, 0 structs | 0 effectful]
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
function al_vec_ref(v: any, i: any): any { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Joins opaque `"__unk__"` with `other`, preserving closed union only when `other` carries a negative effect obligation or typed pid. */
export function xaGtypJoinUnk(d1: unknown, d2: unknown, subst: unknown): unknown {
  if ((al_truthy(xaGtypEffClaimNegP(d1, subst)) ||
    al_truthy(xaGtypEffClaimNegP(d2, subst)) ||
    al_truthy(xaGtypTypeHasTypedPidP(d1, subst)) ||
    al_truthy(xaGtypTypeHasTypedPidP(d2, subst)))) {
    return xaGtypMkOrIn([d1, d2], subst);
  } else {
    return "__unk__";
  }
}

/**
 * True when two `"fn"` types should route through `xa-gtyp-join-fn`: always for matching arities, and under
 * `--strict-types` for mismatched arities so incompatible joins fail closed instead of erasing to `any`.
 */
// local
function xaGtypJoinFnOkP(d1: unknown, d2: unknown, subst: unknown): unknown {
  return (
    pairp(d1)
      ? (
        pairp(d2)
          ? (
            al_equal(head(d1), "fn")
              ? (
                al_equal(head(d2), "fn")
                  ? (al_equal(xaListLen(nth(1n, d1)), xaListLen(nth(1n, d2))) ? true : xaGtypSubstStrictP(subst))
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
 * Explicit-stack gradual join of two types (bounded by 4x `xa-gtyp-size-lim` visited nodes): widens `(any, T)` to `any`,
 * preserves explicit `(? T)`, joins `"nil"` via `xa-gtyp-join-nil-with`, joins `"values"`, `"g"`, `"fn"` and same-length
 * heterogeneous vector literal slots element-wise, unifies `"uv"`s, rejects two differing nominal effect arguments outright
 * (invariant), splits differing `(pid M)` to a closed union (`xa-gtyp-pid-split-p`), merges heterogeneous list literal
 * element types (`xa-gtyp-het-list-join`), and otherwise keeps the side the other unifies into, bottom-filled.
 */
export function xaGtypJoinEval(t1: unknown, t2: unknown, kstk: unknown, dyn: unknown, n: unknown, strictP: unknown): unknown {
  const n1 = (n + 1n);
  const _c = xaGtypSizeChkIn(n1, (4n * xaGtypSizeLim()), head(dyn));
  const subst = head(dyn);
  const d1 = xaGtypDerefRaw(t1, subst);
  const d2 = xaGtypDerefRaw(t2, subst);
  if (al_equal(d1, "__err__")) {
    return xaGtypJoinCont(d2, kstk, dyn, n1, strictP);
  } else if (al_equal(d2, "__err__")) {
    return xaGtypJoinCont(d1, kstk, dyn, n1, strictP);
  } else if ((al_equal(d1, "__unk__") || al_equal(d2, "__unk__"))) {
    return xaGtypJoinCont(xaGtypJoinUnk(d1, d2, subst), kstk, dyn, n1, strictP);
  } else if ((((d1 === null) || al_truthy(xaGtypEaP(d1))) && pairp(d2) && al_equal(head(d2), "eff"))) {
    return xaGtypJoinCont(d2, kstk, dyn, n1, strictP);
  } else if ((((d2 === null) || al_truthy(xaGtypEaP(d2))) && pairp(d1) && al_equal(head(d1), "eff"))) {
    return xaGtypJoinCont(d1, kstk, dyn, n1, strictP);
  } else if ((al_truthy(xaGtypEaP(d1)) || al_truthy(xaGtypEaP(d2)))) {
    return xaGtypJoinCont(xaGtypJoinEa(d1, d2, subst), kstk, dyn, n1, strictP);
  } else if (((d1 === null) || (d2 === null))) {
    return xaGtypJoinCont(xaGtypJoinAnyClaim(d1, d2, subst), kstk, dyn, n1, strictP);
  } else if ((al_truthy(xaGtypJaP(d1)) || al_truthy(xaGtypJaP(d2)))) {
    return xaGtypJoinCont(xaGtypJoinJa(d1, d2, subst), kstk, dyn, n1, strictP);
  } else if (al_equal(d1, "nil")) {
    return xaGtypJoinCont(xaGtypJoinKeepNeg(xaGtypJoinNilWith(d2, strictP), d1, d2, subst), kstk, dyn, n1, strictP);
  } else if (al_equal(d2, "nil")) {
    return xaGtypJoinCont(xaGtypJoinKeepNeg(xaGtypJoinNilWith(d1, strictP), d1, d2, subst), kstk, dyn, n1, strictP);
  } else if ((pairp(d1) && al_equal(head(d1), "?") && pairp(d2) && al_equal(head(d2), "?"))) {
    return xaGtypJoinEval(nth(1n, d1), nth(1n, d2), cons([4n, (al_truthy(xaNthSafe(2n, d1)) ? xaNthSafe(2n, d2) : null)], kstk), dyn, n1, strictP);
  } else if ((pairp(d1) && al_equal(head(d1), "?"))) {
    return xaGtypJoinEval(nth(1n, d1), d2, cons([4n, xaNthSafe(2n, d1)], kstk), dyn, n1, strictP);
  } else if ((pairp(d2) && al_equal(head(d2), "?"))) {
    return xaGtypJoinEval(d1, nth(1n, d2), cons([4n, xaNthSafe(2n, d2)], kstk), dyn, n1, strictP);
  } else if ((pairp(d1) && al_equal(head(d1), "values") && pairp(d2) && al_equal(head(d2), "values"))) {
    const a1 = nth(1n, d1);
    const a2 = nth(1n, d2);
    const expl = (al_bool((!(xaNthSafe(2n, d1) === null))) || al_bool((!(xaNthSafe(2n, d2) === null))));
    if (((a1 === null) && (a2 === null))) {
      return xaGtypJoinCont((al_truthy(expl) ? ["values", null, true] : ["values", null]), kstk, dyn, n1, strictP);
    } else if ((pairp(a1) && al_equal(xaListLen(a1), xaListLen(a2)))) {
      return xaGtypJoinEval(head(a1), head(a2), cons([3n, null, tail(a1), tail(a2), expl], kstk), dyn, n1, strictP);
    } else {
      return xaGtypJoinCont(xaGtypJoinKeepNeg(null, d1, d2, subst), kstk, dyn, n1, strictP);
    }
  } else if (((pairp(d1) && al_equal(head(d1), "values")) || (pairp(d2) && al_equal(head(d2), "values")))) {
    return xaGtypJoinCont(xaGtypJoinKeepNeg(null, d1, d2, subst), kstk, dyn, n1, strictP);
  } else if (((pairp(d1) && al_equal(head(d1), "uv")) || (pairp(d2) && al_equal(head(d2), "uv")))) {
    const ur = xaGtypUnifyOne(d1, d2, dyn);
    if (al_truthy(head(ur))) {
      return xaGtypJoinCont(xaGtypResolveEval(d1, head(tail(ur)), null), kstk, tail(ur), n1, strictP);
    } else {
      return xaGtypJoinCont(xaGtypJoinKeepNeg(null, d1, d2, subst), kstk, dyn, n1, strictP);
    }
  } else if ((al_truthy(xaGtrecTermP(d1)) || al_truthy(xaGtrecTermP(d2)))) {
    const jr = xaGtrecJoin(d1, d2, dyn, strictP);
    return xaGtypJoinCont(xaGtypJoinKeepNeg(head(jr), d1, d2, head(tail(jr))), kstk, tail(jr), n1, strictP);
  } else if ((pairp(d1) && al_equal(head(d1), "eff") && pairp(d2) && al_equal(head(d2), "eff"))) {
    if (al_equal(xaGtypFmtEff(d1), xaGtypFmtEff(d2))) {
      return xaGtypJoinCont(d1, kstk, dyn, n1, strictP);
    } else {
      throw new Error(("Type error: branches disagree on the invariant effect argument " + (xaGtypFmtEff(d1) + (" vs " + xaGtypFmtEff(d2)))));
    }
  } else if ((al_truthy(strictP) && al_truthy(xaGtypPidGradualPairP(d1, d2)))) {
    return xaGtypJoinCont(xaGtypPidStrictJoin(d1, d2), kstk, dyn, n1, strictP);
  } else if ((al_truthy(xaGtypOrP(d1)) || al_truthy(xaGtypOrP(d2)) || (!(xaSymJoinGen(d1, d2) === null)))) {
    return xaGtypJoinCont(xaSymJoinOr(d1, d2, subst), kstk, dyn, n1, strictP);
  } else if ((al_truthy(xaGtypVnP(d1)) || al_truthy(xaGtypVnP(d2)))) {
    return xaGtypJoinCont(xaGtypJoinKeepNeg(xaGtypJoinVn(d1, d2, subst), d1, d2, subst), kstk, dyn, n1, strictP);
  } else if ((stringp(d1) && stringp(d2))) {
    return xaGtypJoinCont(xaGtypJoinStrsStrict(d1, d2, subst), kstk, dyn, n1, strictP);
  } else if ((pairp(d1) && pairp(d2) && al_equal(head(d1), "tp") && al_equal(head(d2), "tp"))) {
    return xaGtypJoinCont(xaGtypJoinKeepNeg(xaGtypJoinTpTp(d1, d2, subst), d1, d2, subst), kstk, dyn, n1, strictP);
  } else if (((xaGtypSubstStrictP(subst) === null) &&
    ((al_truthy(xaGtypVecTpP(d1)) && al_truthy(xaGtypVecAnyP(d2, subst))) ||
      (al_truthy(xaGtypVecTpP(d2)) && al_truthy(xaGtypVecAnyP(d1, subst)))))) {
    return xaGtypJoinCont(xaGtypJoinKeepNeg("vec", d1, d2, subst), kstk, dyn, n1, strictP);
  } else if ((al_truthy(xaGtypTpScalarRefP(xaGtypTpRefKind(d1))) && al_equal(xaGtypTpRefKind(d1), d2))) {
    return xaGtypJoinCont(d2, kstk, dyn, n1, strictP);
  } else if ((al_truthy(xaGtypTpScalarRefP(xaGtypTpRefKind(d2))) && al_equal(xaGtypTpRefKind(d2), d1))) {
    return xaGtypJoinCont(d1, kstk, dyn, n1, strictP);
  } else if (al_truthy(xaGtypPidSplitP(d1, d2, subst))) {
    return xaGtypJoinCont(xaGtypMkOrIn([d1, d2], subst), kstk, dyn, n1, strictP);
  } else if ((pairp(d1) &&
    pairp(d2) &&
    (al_equal(head(d1), "g") || al_equal(head(d1), "m")) &&
    (al_equal(head(d2), "g") || al_equal(head(d2), "m")) &&
    al_equal(nth(1n, d1), nth(1n, d2)) &&
    al_equal(xaListLen(nth(2n, d1)), xaListLen(nth(2n, d2))) &&
    pairp(nth(2n, d1)))) {
    const a1 = xaGtypJoinEvArgs(nth(1n, d1), nth(2n, d1), nth(2n, d2), 0n, subst, null);
    const a2 = xaGtypJoinEvArgs(nth(1n, d1), nth(2n, d2), nth(2n, d1), 0n, subst, null);
    const knd = ((al_equal(head(d1), "m") && al_equal(head(d2), "m")) ? 5n : 0n);
    return xaGtypJoinEval(head(a1), head(a2), cons([knd, nth(1n, d1), null, tail(a1), tail(a2)], kstk), dyn, n1, strictP);
  } else if ((pairp(d1) &&
    pairp(d2) &&
    al_equal(head(d1), "g") &&
    al_equal(head(d2), "g") &&
    al_equal(nth(1n, d1), "list") &&
    al_equal(xaListLen(nth(2n, d1)), 1n) &&
    al_equal(nth(1n, d2), "pair") &&
    al_equal(xaListLen(nth(2n, d2)), 2n) &&
    al_equal(xaGtypDeref(nth(1n, nth(2n, d2)), subst), "nil"))) {
    return xaGtypJoinEval(head(nth(2n, d1)), head(nth(2n, d2)), cons([0n, "list", null, null, null], kstk), dyn, n1, strictP);
  } else if ((pairp(d1) &&
    pairp(d2) &&
    al_equal(head(d1), "g") &&
    al_equal(head(d2), "g") &&
    al_equal(nth(1n, d1), "pair") &&
    al_equal(xaListLen(nth(2n, d1)), 2n) &&
    al_equal(xaGtypDeref(nth(1n, nth(2n, d1)), subst), "nil") &&
    al_equal(nth(1n, d2), "list") &&
    al_equal(xaListLen(nth(2n, d2)), 1n))) {
    return xaGtypJoinEval(head(nth(2n, d1)), head(nth(2n, d2)), cons([0n, "list", null, null, null], kstk), dyn, n1, strictP);
  } else if ((pairp(d1) &&
    pairp(d2) &&
    al_equal(head(d1), "g") &&
    al_equal(head(d2), "g") &&
    al_equal(nth(1n, d1), "list") &&
    al_equal(xaListLen(nth(2n, d1)), 1n) &&
    al_equal(nth(1n, d2), "pair") &&
    al_equal(xaListLen(nth(2n, d2)), 2n))) {
    return xaGtypJoinEval(["g", "pair", [head(nth(2n, d1)), d1]], d2, kstk, dyn, n1, strictP);
  } else if ((pairp(d1) &&
    pairp(d2) &&
    al_equal(head(d1), "g") &&
    al_equal(head(d2), "g") &&
    al_equal(nth(1n, d1), "pair") &&
    al_equal(xaListLen(nth(2n, d1)), 2n) &&
    al_equal(nth(1n, d2), "list") &&
    al_equal(xaListLen(nth(2n, d2)), 1n))) {
    return xaGtypJoinEval(d1, ["g", "pair", [head(nth(2n, d2)), d2]], kstk, dyn, n1, strictP);
  } else if (al_truthy(xaGtypJoinFnOkP(d1, d2, subst))) {
    return xaGtypJoinFn(d1, d2, subst, kstk, dyn, n1, strictP);
  } else if ((stringp(d2) &&
    pairp(d1) &&
    (al_equal(head(d1), "g") || al_equal(head(d1), "m")) &&
    al_truthy(xaGtypGradualCompatP(d1, d2)))) {
    return xaGtypJoinCont((al_truthy(xaGtypEffEraseBadP(d1, subst)) ? xaGtypMkOrIn([d1, xaGtypNormBase(d2)], subst) : (((!(strictP === null)) &&
      al_eq(xaGtypInvMode(nth(1n, d1)), sym("strict")) &&
      (xaGtypClaimBotP([d1], subst) === null)) ? d1 : xaGtypJoinKeepNeg(xaGtypNormBase(d2), d1, d2, subst))), kstk, dyn, n1, strictP);
  } else if ((stringp(d1) &&
    pairp(d2) &&
    (al_equal(head(d2), "g") || al_equal(head(d2), "m")) &&
    al_truthy(xaGtypGradualCompatP(d2, d1)))) {
    return xaGtypJoinCont((al_truthy(xaGtypEffEraseBadP(d2, subst)) ? xaGtypMkOrIn([xaGtypNormBase(d1), d2], subst) : (((!(strictP === null)) &&
      al_eq(xaGtypInvMode(nth(1n, d2)), sym("strict")) &&
      (xaGtypClaimBotP([d2], subst) === null)) ? d2 : xaGtypJoinKeepNeg(xaGtypNormBase(d1), d1, d2, subst))), kstk, dyn, n1, strictP);
  } else if ((stringp(d2) && pairp(d1) && al_equal(head(d1), "h") && al_truthy(xaGtypHetCompatStrP(d1, d2)))) {
    return xaGtypJoinCont(xaGtypJoinHetKeep(d1, xaGtypNormBase(d2), subst), kstk, dyn, n1, strictP);
  } else if ((stringp(d1) && pairp(d2) && al_equal(head(d2), "h") && al_truthy(xaGtypHetCompatStrP(d2, d1)))) {
    return xaGtypJoinCont(xaGtypJoinHetKeep(d2, xaGtypNormBase(d1), subst), kstk, dyn, n1, strictP);
  } else if ((pairp(d1) &&
    pairp(d2) &&
    al_equal(head(d1), "h") &&
    (al_equal(head(d2), "g") || al_equal(head(d2), "m")) &&
    al_truthy(xaGtypHetCompatGP(d1, d2, head(dyn))))) {
    return xaGtypJoinCont(xaGtypJoinHetKeep(d1, d2, subst), kstk, dyn, n1, strictP);
  } else if ((pairp(d1) &&
    pairp(d2) &&
    al_equal(head(d2), "h") &&
    (al_equal(head(d1), "g") || al_equal(head(d1), "m")) &&
    al_truthy(xaGtypHetCompatGP(d2, d1, head(dyn))))) {
    return xaGtypJoinCont(xaGtypJoinHetKeep(d2, d1, subst), kstk, dyn, n1, strictP);
  } else if ((pairp(d1) &&
    pairp(d2) &&
    al_equal(head(d1), "h") &&
    al_equal(head(d2), "h") &&
    al_equal(nth(1n, d1), "list") &&
    al_equal(nth(1n, d2), "list"))) {
    return xaGtypJoinCont(xaGtypHetListJoin(d1, d2, subst), kstk, dyn, n1, strictP);
  } else if ((al_truthy(xaGtypHetVecSlotsP(d1)) &&
    al_truthy(xaGtypHetVecSlotsP(d2)) &&
    al_equal(xaListLen(nth(2n, d1)), xaListLen(nth(2n, d2))))) {
    const l1 = nth(2n, d1);
    const l2 = nth(2n, d2);
    return xaGtypJoinEval(head(l1), head(l2), cons([6n, null, tail(l1), tail(l2)], kstk), dyn, n1, strictP);
  } else {
    const jr = xaGtypJoinEvalFallback(d1, d2, subst, dyn, strictP);
    return xaGtypJoinCont(xaGtypJoinKeepNeg(head(jr), d1, d2, subst), kstk, tail(jr), n1, strictP);
  }
}

/** Join arm for two bare type names: numeric lattice, pair/list -> list, vec/struct -> vec, else nil. */
// local
function xaGtypJoinStrs(d1: unknown, d2: unknown): unknown {
  const s1 = xaGtypNormBase(d1);
  const s2 = xaGtypNormBase(d2);
  if (al_equal(s1, s2)) {
    return s1;
  } else if ((!(xaGtypNumJoinBase(s1, s2) === null))) {
    return xaGtypNumJoinBase(s1, s2);
  } else if (((al_equal(s1, "pair") && al_equal(s2, "list")) ||
    (al_equal(s2, "pair") && al_equal(s1, "list")))) {
    return "list";
  } else if (((al_equal(s1, "vec") && al_truthy(xaTypIsStructP(s2)) && (xaTrdynCtyName(s2) === null)) ||
    (al_equal(s2, "vec") && al_truthy(xaTypIsStructP(s1)) && (xaTrdynCtyName(s1) === null)))) {
    return "vec";
  } else {
    return null;
  }
}

/**
 * Join arm for two `(tp ...)` type parameters: identical name keeps matching refined kind, otherwise closes
 * to a union under `--strict-types` or bottoms to `nil` in gradual mode.
 */
// local
function xaGtypJoinTpTp(d1: unknown, d2: unknown, subst: unknown): unknown {
  if ((!(al_equal(nth(1n, d1), nth(1n, d2))))) {
    if (al_truthy(xaGtypSubstStrictP(subst))) {
      return xaGtypMkOrIn([xaGtypStripVecTp(d1), xaGtypStripVecTp(d2)], subst);
    } else {
      return null;
    }
  } else if (((!(xaGtypTpRefKind(d1) === null)) && al_equal(xaGtypTpRefKind(d1), xaGtypTpRefKind(d2)))) {
    return d1;
  } else {
    return ["tp", nth(1n, d1)];
  }
}

/**
 * Fallback join arm: try to unify each side into the other and keep the winner's bottom slots filled, or a closed
 * union under `--strict-types` when a typed pid or rigid type parameter would otherwise erase to `any`.
 */
// local
function xaGtypJoinEvalFallback(d1: unknown, d2: unknown, subst: unknown, dyn: unknown, strictP: unknown): unknown {
  if (al_truthy(xaGtypJaWashP(d1, d2, subst))) {
    return cons(null, dyn);
  } else {
    const ur = xaGtypUnifyOne(d1, d2, dyn);
    if (al_truthy(head(ur))) {
      return cons(xaGtypBotKeep(d1, d2, head(tail(ur))), tail(ur));
    } else {
      const ur2 = xaGtypUnifyOne(d2, d1, dyn);
      if (al_truthy(head(ur2))) {
        return cons(xaGtypBotKeep(d2, d1, head(tail(ur2))), tail(ur2));
      } else {
        return cons(
          (
            ((al_truthy(strictP) &&
                (al_truthy(xaGtypTypeHasTypedPidP(d1, subst)) || al_truthy(xaGtypTypeHasTypedPidP(d2, subst)))) ||
              al_truthy(xaGtypStrictNtSplitP(d1, d2, subst)) ||
              (al_truthy(xaGtypSubstStrictP(subst)) &&
                (al_truthy(xaGtypTpClosedJoinP(d1)) ||
                  al_truthy(xaGtypTpClosedJoinP(d2)) ||
                  (al_truthy(xaGtypTypeHasTpP(d1, subst)) && al_truthy(xaGtypTypeHasBarePidP(d2, subst))) ||
                  (al_truthy(xaGtypTypeHasTpP(d2, subst)) && al_truthy(xaGtypTypeHasBarePidP(d1, subst))))))
              ? xaGtypMkOrIn([xaGtypStripVecTp(d1), xaGtypStripVecTp(d2)], subst)
              : null
          ),
          dyn
        );
      }
    }
  }
}

/**
 * Branch join `r` of a heterogeneous type `h` with a bare or `any`-element container, kept when `h` owes a negative
 * effect obligation that `r` no longer does: a list joins as an element-less list owing both sides' obligations, any
 * other container as the closed union of both sides, so the obligation survives the join.
 */
export function xaGtypJoinHetKeep(h: unknown, r: unknown, subst: unknown): unknown {
  if (((xaGtypEffClaimNegP(h, subst) === null) || al_truthy(xaGtypEffClaimNegP(r, subst)))) {
    return r;
  } else if (al_equal(nth(1n, h), "list")) {
    return xaGtypMkH("list", null, xaGtypHetOwnObl(h, subst));
  } else {
    return xaGtypMkOrIn([h, r], subst);
  }
}

/**
 * Continuation step of `xa-gtyp-join-eval` rebuilding joined `"g"`, `"m"`, `"fn"`, `"values"`, heterogeneous vector and
 * `"?"` type terms while threading node count `n`.
 */
export function xaGtypJoinCont(val: unknown, kstk: unknown, dyn: unknown, n: unknown, strictP: unknown): unknown {
  if ((kstk === null)) {
    return cons(val, dyn);
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const kind = head(fr);
    if ((al_equal(kind, 0n) || al_equal(kind, 5n))) {
      const ndone = cons(val, nth(2n, fr));
      const r1 = nth(3n, fr);
      const r2 = nth(4n, fr);
      if ((r1 === null)) {
        return xaGtypJoinCont([(al_equal(kind, 5n) ? "m" : "g"), nth(1n, fr), reverse(ndone)], rem, dyn, n, strictP);
      } else {
        return xaGtypJoinEval(head(r1), head(r2), cons([kind, nth(1n, fr), ndone, tail(r1), tail(r2)], rem), dyn, n, strictP);
      }
    } else if (al_equal(kind, 1n)) {
      const ndone = cons(val, nth(1n, fr));
      const r1 = nth(2n, fr);
      const r2 = nth(3n, fr);
      if ((r1 === null)) {
        return xaGtypJoinEval(nth(4n, fr), nth(5n, fr), cons([2n, reverse(ndone), nth(6n, fr)], rem), dyn, n, strictP);
      } else {
        return xaGtypJoinEval(head(r1), head(r2), cons([1n, ndone, tail(r1), tail(r2), nth(4n, fr), nth(5n, fr), nth(6n, fr)], rem), dyn, n, strictP);
      }
    } else if (al_equal(kind, 2n)) {
      return xaGtypJoinCont(xaGtypMkFn(nth(1n, fr), val, nth(2n, fr)), rem, dyn, n, strictP);
    } else if (al_equal(kind, 3n)) {
      const ndone = cons(val, nth(1n, fr));
      const r1 = nth(2n, fr);
      const r2 = nth(3n, fr);
      const expl = nth(4n, fr);
      if ((r1 === null)) {
        return xaGtypJoinCont((al_truthy(expl) ? ["values", reverse(ndone), true] : ["values", reverse(ndone)]), rem, dyn, n, strictP);
      } else {
        return xaGtypJoinEval(head(r1), head(r2), cons([3n, ndone, tail(r1), tail(r2), expl], rem), dyn, n, strictP);
      }
    } else if (al_equal(kind, 6n)) {
      const ndone = cons(val, nth(1n, fr));
      const r1 = nth(2n, fr);
      const r2 = nth(3n, fr);
      if ((r1 === null)) {
        return xaGtypJoinCont(["h", "vec", reverse(ndone)], rem, dyn, n, strictP);
      } else {
        return xaGtypJoinEval(head(r1), head(r2), cons([6n, ndone, tail(r1), tail(r2)], rem), dyn, n, strictP);
      }
    } else {
      return xaGtypJoinCont(xaGtypMkOptK(val, nth(1n, fr)), rem, dyn, n, strictP);
    }
  }
}

/**
 * Joins two branch types during generic inference: ignores `"__err__"`, unifies UVs, and widens gradual mismatches,
 * except that a side owing a negative effect obligation keeps it (`xa-gtyp-join-top-keep-neg`).
 */
export function xaGtypJoin2(t1: unknown, t2: unknown, dyn: unknown): unknown {
  return xaGtypJoinTopKeepNeg(t1, t2, xaGtypJoinEval(t1, t2, null, dyn, 0n, null));
}

/**
 * Joins two branch types with explicit strictness flag `strict-p` (`t` promotes `"nil"` + `T` to `(? T)`), keeping a
 * negative effect obligation as `xa-gtyp-join2` does.
 */
export function xaGtypJoin2Strict(t1: unknown, t2: unknown, dyn: unknown, strictP: unknown): unknown {
  return xaGtypJoinTopKeepNeg(t1, t2, xaGtypJoinEval(t1, t2, null, dyn, 0n, strictP));
}

/**
 * Rebinds a local and replaces its variant/alias facts while advancing the binding version; a fresh (non-shadowing)
 * name skips the metadata updates, but a shadowing rebind always advances the version so stale aliases stay dead.
 */
export function xaGtypEnvRebind(vn: unknown, tp: unknown, alias: unknown, env: unknown): unknown {
  const tm0 = head(env);
  const shd = ((!(tm0 === null)) ? xaSbHasP(vn, tm0) : null);
  const tm = xaAvlPut(vn, tp, tm0);
  const vt0 = tail(env);
  const vempty = (al_bool((vt0 === null)) || al_bool((al_len(vt0) === 0n)));
  if ((!al_truthy(shd))) {
    return cons(
      tm,
      ((!(alias === null)) ? xaAvlPut((" ?al:" + vn), alias, vt0) : ((vt0 === null) ? new Map() : vt0))
    );
  } else if (al_truthy(vempty)) {
    return cons(
      tm,
      mapPut(((alias === null) ? new Map() : xaAvlPut((" ?al:" + vn), alias, new Map())), (" ?ver:" + vn), 1n)
    );
  } else {
    const vkey = (" ?ver:" + vn);
    const ver = xaSbGetVal(vkey, vt0);
    const nver = ((al_truthy(ver) || al_truthy(xaSbHasP(vkey, vt0))) ? (ver + 1n) : 1n);
    const vt1 = (al_truthy(xaSbHasP(vn, vt0)) ? mapPut(vt0, vn, null) : vt0);
    const akey = (" ?al:" + vn);
    const vt2 = (((!(alias === null)) || al_truthy(xaSbHasP(akey, vt1))) ? mapPut(vt1, akey, alias) : vt1);
    const lkey = (" ?le:" + vn);
    const vt3 = (al_truthy(xaSbHasP(lkey, vt2)) ? mapPut(vt2, lkey, null) : vt2);
    return cons(tm, mapPut(vt3, vkey, nver));
  }
}

/** Updates a variable's generic type and invalidates variant facts or aliases from its old binding. */
export function xaGtypEnvPut(vn: unknown, tp: unknown, env: unknown): unknown {
  return xaGtypEnvRebind(vn, tp, null, env);
}

/** Binds `vn` to `tp` and records a version-checked immutable alias to `rhs` when `rhs` is an unmutated local symbol. */
export function xaGtypEnvPutAlias(vn: unknown, tp: unknown, rhs: unknown, evalenv: unknown, mset: unknown, cenv: unknown): unknown {
  const alias = (
    (symbolp(rhs) && (!(rhs === null)) && (xaSbHasP(vn, mset) === null))
      ? (() => {
        const rnm = al_str(rhs);
        if (((!(al_equal(rnm, vn))) &&
          (xaSbHasP(rnm, mset) === null) &&
          al_truthy(xaSbHasP(rnm, head(evalenv))))) {
          const vt = tail(evalenv);
          if (((vt === null) || (al_len(vt) === 0n))) {
            return cons(rnm, 0n);
          } else {
            const evh = xaSbGet((" ?ver:" + rnm), vt);
            return cons(rnm, ((evh === null) ? 0n : tail(evh)));
          }
        } else {
          return null;
        }
      })()
      : null
  );
  return xaGtypEnvRebind(vn, tp, alias, cenv);
}

/** Propagates an ADT variant refinement along version-checked immutable `let` aliases (e.g., `match` scrutinee temps). */
export function xaGtypRefineAliasChain(cur: unknown, rt: unknown, vfields: unknown, env1: unknown, vt1: unknown, steps: unknown): unknown {
  const env2 = ((rt === null) ? env1 : xaAvlPut(cur, rt, env1));
  const vt2 = xaAvlPut(cur, vfields, vt1);
  const ahit = ((steps <= 0n) ? null : xaAvlGet((" ?al:" + cur), vt2));
  if (((ahit === null) || (tail(ahit) === null))) {
    return cons(env2, vt2);
  } else {
    const tgt = head(tail(ahit));
    const ever = tail(tail(ahit));
    const vh = xaAvlGet((" ?ver:" + tgt), vt2);
    const aver = ((vh === null) ? 0n : tail(vh));
    if (al_equal(aver, ever)) {
      return xaGtypRefineAliasChain(tgt, rt, vfields, env2, vt2, (steps - 1n));
    } else {
      return cons(env2, vt2);
    }
  }
}

/** In-place `!map` fast builder for initial function parameter environments when `env` starts empty. */
// local
/** @unique tm: !map, -> !map */
function xaGtypEnvBindParamsU(params: unknown, ptypes: unknown, tm: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((params === null)) {
    return tm;
  } else {
    return xaGtypEnvBindParamsU(tail(params), ((ptypes === null) ? null : tail(ptypes)), mapPut(tm, al_str(head(params)), ((ptypes === null) ? null : head(ptypes))));
  }
}

/** Binds formal parameters to their instantiated generic types in the local generic type environment. */
export function xaGtypEnvBindParams(params: unknown, ptypes: unknown, env: unknown): unknown {
  if ((params === null)) {
    return env;
  } else if (((head(env) === null) && (tail(env) === null))) {
    return cons(xaGtypEnvBindParamsU(params, ptypes, new Map()), new Map());
  } else {
    const tp = ((ptypes === null) ? null : head(ptypes));
    const rp = ((ptypes === null) ? null : tail(ptypes));
    return xaGtypEnvBindParams(tail(params), rp, xaGtypEnvPut(al_str(head(params)), tp, env));
  }
}

/** Tests whether union member `m` is an instance of the ADT `dstr` (`"struct:<name>"`) a variant tag belongs to. */
export function xaGtypAdtOfTagP(m: unknown, dstr: unknown): unknown {
  return (
    (stringp(m) && al_equal(m, dstr)) ||
    (pairp(m) && (al_equal(head(m), "g") && al_equal(("struct:" + nth(1n, m)), dstr)))
  );
}

/**
 * Tests whether a closed-union member other than the matched ADT can never pass that ADT's `match` discriminant
 * test (a vector holding the variant's tag fixnum in slot 0): non-vectors fail `vecp`, a struct keeps a header symbol
 * in slot 0, and another ADT's variants carry other tags. A plain vector or tuple may hold that fixnum and a `pvec` is
 * opaque to the test's flat-vector reads (rejected on it), so they (or a member of unknown kind) block narrowing.
 */
export function xaGtypAdtTagOtherSafeP(m: unknown): unknown {
  const k = xaGtypMemberKind(m);
  return (al_bool((!(k === null))) && al_bool((!(al_truthy(xaStrIn(k, "vec", "tuple", "pvec"))))));
}

/**
 * Scans a closed union's members for the single instance of ADT `dstr`, returning it when every other member
 * is safe per `xa-gtyp-adt-tag-other-safe-p`, else nil. A newtype member is judged by its erased base, so one over
 * `dstr` itself (which passes the discriminant test) keeps the union whole.
 */
export function xaGtypAdtTagMemberLoop(ms: unknown, dstr: unknown, subst: unknown, hit: unknown, st0: unknown): unknown {
  if ((ms === null)) {
    return hit;
  } else {
    const m = xaGtypDeref(head(ms), subst);
    const nt = xaMtyNtMemberP(m, st0);
    const rm = (al_truthy(nt) ? xaMtyNtRtMember(m, st0) : m);
    if ((al_truthy(nt) && al_truthy(xaGtypAdtOfTagP(rm, dstr)))) {
      return null;
    } else if (al_truthy(xaGtypAdtOfTagP(m, dstr))) {
      if ((hit === null)) {
        return xaGtypAdtTagMemberLoop(tail(ms), dstr, subst, m, st0);
      } else {
        return null;
      }
    } else if (al_truthy((al_truthy(nt) ? xaGtypAdtTagOtherSafeP(xaMtyNtBaseStr(rm)) : xaGtypAdtTagOtherSafeP(m)))) {
      return xaGtypAdtTagMemberLoop(tail(ms), dstr, subst, hit, st0);
    } else {
      return null;
    }
  }
}

/**
 * Member of a closed-union or nullable scrutinee type `vt` that a passed discriminant test for variant tag
 * `tagk` proves the value has (`(? (Opt i64))` or `(or (Opt i64) str)` -> `(Opt i64)`), or nil when `vt`
 * is neither or the tag cannot single one member out soundly.
 */
export function xaGtypAdtTagMember(vt: unknown, tagk: unknown, st0: unknown, subst: unknown): unknown {
  const dstr = xaSbGetVal(("datatag:" + al_str(tagk)), st0);
  const isopt = (pairp(vt) && al_equal(head(vt), "?"));
  const inner = (al_truthy(isopt) ? xaGtypDeref(nth(1n, vt), subst) : vt);
  if ((!stringp(dstr))) {
    return null;
  } else if (al_truthy(xaGtypOrP(inner))) {
    return xaGtypAdtTagMemberLoop(nth(1n, inner), dstr, subst, null, st0);
  } else if ((al_truthy(isopt) && al_truthy(xaGtypAdtOfTagP(inner, dstr)))) {
    return inner;
  } else {
    return null;
  }
}

/**
 * Refines a generic or concrete ADT variable's per-field types in `env` for discriminant `tagk` via `__xa_data_meta`.
 * A nullable or closed-union variable is first narrowed to the ADT member the passed tag test proves.
 */
export function xaGtypRefineAdtVar(vnm: unknown, tagk: unknown, env0: unknown, state: unknown, dyn: unknown): unknown {
  const vhit = xaAvlGet(vnm, head(env0));
  if ((vhit === null)) {
    return env0;
  } else {
    const vt0 = xaGtypDeref(tail(vhit), head(dyn));
    const um = xaGtypAdtTagMember(vt0, tagk, al_vec_ref(state, 3n), head(dyn));
    const vt = ((um === null) ? vt0 : um);
    const env = ((um === null) ? env0 : xaGtypEnvPut(vnm, um, env0));
    if (((pairp(vt) && al_equal(head(vt), "g")) || (stringp(vt) && al_truthy(xaTypIsStructP(vt))))) {
      const isgen = (pairp(vt) && al_equal(head(vt), "g"));
      const tname = (al_truthy(isgen) ? nth(1n, vt) : al_sub(vt, 7n, al_len(vt)));
      const targs = (al_truthy(isgen) ? nth(2n, vt) : null);
      const st0 = al_vec_ref(state, 3n);
      const dthit = xaSbGetVal(("datatag:" + al_str(tagk)), st0);
      if (((!(dthit === null)) && al_equal(dthit, ("struct:" + tname)))) {
        const dhit = xaSbGetVal(("data:" + tname), st0);
        const tm = xaSbGetVal((" ?typmeta:" + tname), st0);
        if (((!(dhit === null)) && (!(tm === null)))) {
          const base = head(dhit);
          const idx = (tagk - base);
          const tparams = nth(1n, tm);
          const rawvars = nth(2n, tm);
          if (((idx >= 0n) && (idx < xaListLen(rawvars)))) {
            const rawfields = tail(nth(idx, rawvars));
            const tmap = (al_truthy(isgen) ? xaGtypBindTmap(tparams, targs, null) : null);
            const vfields = xaGtypRawList(rawfields, tmap, st0, null);
            const rt = (
              al_truthy(isgen)
                ? (() => {
                  const vtmap = xaGtypVariantTmap(tparams, rawfields, tmap);
                  const ntargs = xaGtypUvsFromTmap(tparams, vtmap, null);
                  return ["g", tname, ntargs];
                })()
                : null
            );
            return xaGtypRefineAliasChain(vnm, rt, vfields, head(env), tail(env), 16n);
          } else {
            return env;
          }
        } else {
          return env;
        }
      } else {
        return env;
      }
    } else {
      return env;
    }
  }
}

/**
 * Verifies a builtin operator symbol in a refinement guard is unshadowed (either a `__xa_b_` alias or absent
 * from lexical `env` and module `funs`).
 */
export function xaGtypUnshadowedBiP(rawHn: unknown, env: unknown, state: unknown): unknown {
  return al_or(
    xaBiAliasP(rawHn),
    () => (
      al_bool((xaAvlGet(rawHn, head(env)) === null)) &&
      al_bool((xaSbGet(rawHn, al_vec_ref(state, 1n)) === null))
    )
  );
}

/** Extracts `(var-name . tag-int)` from an unshadowed ADT discriminant equality test `(eq|fx=|= (vec-ref v 0) k)`. */
export function xaGtypTagEqPair(condexpr: unknown, env: unknown, state: unknown): unknown {
  if ((pairp(condexpr) && symbolp(head(condexpr)) && al_equal(xaListLen(tail(condexpr)), 2n))) {
    const rhn = al_str(head(condexpr));
    const hn = xaBiName(rhn);
    if (((al_equal(hn, "eq") || al_equal(hn, "fx=") || al_equal(hn, "=")) &&
      al_truthy(xaGtypUnshadowedBiP(rhn, env, state)))) {
      const a = nth(1n, condexpr);
      const b = nth(2n, condexpr);
      if ((pairp(a) &&
        symbolp(head(a)) &&
        al_equal(xaBiName(al_str(head(a))), "vec-ref") &&
        al_truthy(xaGtypUnshadowedBiP(al_str(head(a)), env, state)) &&
        al_equal(xaListLen(tail(a)), 2n) &&
        symbolp(nth(1n, a)) &&
        al_equal(nth(2n, a), 0n) &&
        numberp(b))) {
        return cons(al_str(nth(1n, a)), b);
      } else if ((pairp(b) &&
        symbolp(head(b)) &&
        al_equal(xaBiName(al_str(head(b))), "vec-ref") &&
        al_truthy(xaGtypUnshadowedBiP(al_str(head(b)), env, state)) &&
        al_equal(xaListLen(tail(b)), 2n) &&
        symbolp(nth(1n, b)) &&
        al_equal(nth(2n, b), 0n) &&
        numberp(a))) {
        return cons(al_str(nth(1n, b)), a);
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

/** Tests whether a type is a function type with at least one parameter (never a valid `xa-try` thunk). */
export function xaGtypFnArityPosP(tp: unknown, dyn: unknown): unknown {
  const d = xaGtypDeref(tp, head(dyn));
  return (pairp(d) && (al_equal(head(d), "fn") && (pairp(tail(d)) && pairp(nth(1n, d)))));
}

/**
 * A call head still names the builtin (no local binding or module function shadows it), so a type test through it
 * may narrow its argument.
 */
export function xaGtypBuiltinHeadP(hs: unknown, env: unknown, state: unknown): unknown {
  return (
    al_bool((xaSbHasP(hs, head(env)) === null)) &&
    al_bool((xaSbHasP(hs, al_vec_ref(state, 1n)) === null))
  );
}

/**
 * Maps a canonical union member type to the runtime kind name predicate narrowing reasons about (a record is a
 * `map`), or `nil` when the member's runtime kind is not statically known (rigid type parameters, unification variables).
 */
export function xaGtypMemberKind(m: unknown): unknown {
  if (al_equal(m, "__unk__")) {
    return null;
  } else if (stringp(m)) {
    if (al_truthy(xaTypIsStructP(m))) {
      return "struct";
    } else if (al_truthy(xaSymLitP(m))) {
      return "sym";
    } else if (al_equal(m, "i64b")) {
      return "int";
    } else {
      return m;
    }
  } else if ((pairp(m) === null)) {
    return null;
  } else if (al_equal(head(m), "fn")) {
    return "fn";
  } else if (al_equal(head(m), "vn")) {
    return nth(1n, m);
  } else if (al_truthy(xaGtrecTermP(m))) {
    return "map";
  } else if ((al_equal(head(m), "g") || al_equal(head(m), "m") || al_equal(head(m), "h"))) {
    const c = nth(1n, m);
    if (al_truthy(xaStrIn(c, "list", "vec", "pvec", "map", "pair", "future", "pid", "tuple"))) {
      return c;
    } else {
      return "struct";
    }
  } else {
    return null;
  }
}

/**
 * `xa-gtyp-member-kind` as the runtime tests see a member: a newtype member (`xa-mty-nt-member-p`) has the kind of
 * its erased base (resolved through `st0`, a record base a `map` and a tuple a `tuple` by `xa-mty-nt-base-str`; `nil`
 * when the base is not known), since every test of the base passes the newtype's values as it passes the base's own.
 */
export function xaGtypMemberKindSt(m: unknown, st0: unknown): unknown {
  if (al_truthy(xaMtyNtMemberP(m, st0))) {
    const s = xaMtyNtBaseStr(xaMtyNtRtMember(m, st0));
    if ((s === null)) {
      return null;
    } else {
      return xaGtypMemberKind(s);
    }
  } else {
    return xaGtypMemberKind(m);
  }
}

/**
 * Tests whether 1-arg builtin predicate `bn` is GUARANTEED true for every value of runtime kind `k`; the
 * conservative gaps (`numberp` vs `f64`, `fixnump` vs a 61..64-bit `allowbig` `i64`, `symbolp` vs `bool`, `pairp`
 * vs a `list`/`pair` that may be the empty list, `vecp` vs `pvec`, `__xa_plain_vec_p` vs raw `f64`/`i64` structs)
 * are what keeps false-branch union narrowing sound.
 */
export function xaGtypPredKindMustP(bn: unknown, k: unknown): unknown {
  if ((k === null)) {
    return null;
  } else if (al_equal(bn, "stringp")) {
    return al_equal(k, "str");
  } else if (al_equal(bn, "f64p")) {
    return al_equal(k, "f64");
  } else if (al_equal(bn, "numberp")) {
    return (al_equal(k, "i64") || al_equal(k, "int"));
  } else if (al_equal(bn, "integerp")) {
    return (al_equal(k, "i64") || al_equal(k, "int"));
  } else if (al_equal(bn, "symbolp")) {
    return al_equal(k, "sym");
  } else if (al_equal(bn, "slicep")) {
    return al_equal(k, "slice");
  } else if (al_equal(bn, "strbufp")) {
    return al_equal(k, "strbuf");
  } else if (al_equal(bn, "ext-bytes-p")) {
    return al_equal(k, "ext-bytes");
  } else if (al_equal(bn, "mut-bytes-p")) {
    return al_equal(k, "mut-bytes");
  } else if (al_equal(bn, "pidp")) {
    return al_equal(k, "pid");
  } else if (al_equal(bn, "pairp")) {
    return null;
  } else if (al_equal(bn, "mapp")) {
    return al_equal(k, "map");
  } else if (al_equal(bn, "pvecp")) {
    return al_equal(k, "pvec");
  } else if (al_equal(bn, "functionp")) {
    return al_equal(k, "fn");
  } else if (al_equal(bn, "futurep")) {
    return al_equal(k, "future");
  } else if (al_equal(bn, "vecp")) {
    return xaStrIn(k, "vec", "tuple", "struct");
  } else if (al_equal(bn, "__xa_plain_vec_p")) {
    return xaStrIn(k, "vec", "tuple");
  } else if (al_truthy(xaStrIn(bn, "i64-vecp", "f64-vecp", "f32-vecp", "i32-vecp", "u8-vecp"))) {
    return al_equal(k, al_sub(bn, 0n, (al_len(bn) - 1n)));
  } else {
    return null;
  }
}

/** Tests whether 1-arg builtin predicate `bn` CAN hold for some value of runtime kind `k` (unknown kinds always can). */
export function xaGtypPredKindMayP(bn: unknown, k: unknown): unknown {
  if ((k === null)) {
    return true;
  } else if (al_equal(bn, "numberp")) {
    return xaStrIn(k, "i64", "int", "num", "f64");
  } else if (al_equal(bn, "integerp")) {
    return xaStrIn(k, "i64", "int", "num");
  } else if (al_equal(bn, "fixnump")) {
    return xaStrIn(k, "i64", "int", "num");
  } else if (al_equal(bn, "f64p")) {
    return (al_equal(k, "f64") || al_equal(k, "num"));
  } else if (al_equal(bn, "symbolp")) {
    return (al_equal(k, "sym") || al_equal(k, "bool"));
  } else if (al_equal(bn, "pairp")) {
    return (al_equal(k, "pair") || al_equal(k, "list"));
  } else if ((al_equal(bn, "vecp") || al_equal(bn, "__xa_plain_vec_p"))) {
    return xaStrIn(k, "vec", "tuple", "struct", "pvec");
  } else {
    return xaGtypPredKindMustP(bn, k);
  }
}

/** Keeps every union member whose runtime kind (`xa-gtyp-member-kind-st`) can satisfy `bn` (the true-branch partition). */
export function xaGtypOrFilterMay(bn: unknown, ms: unknown, st0: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return reverse(acc);
  } else {
    return xaGtypOrFilterMay(bn, tail(ms), st0, (
      al_truthy(xaGtypPredKindMayP(bn, xaGtypMemberKindSt(head(ms), st0)))
        ? cons(xaGtypOrRefineMem(bn, head(ms), true), acc)
        : acc
    ));
  }
}

/**
 * Keeps every union member for which `bn` is not guaranteed true (the sound false-branch partition), refining a kept
 * `num` member to the half a failed numeric predicate leaves.
 */
export function xaGtypOrFilterKeep(bn: unknown, ms: unknown, st0: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return reverse(acc);
  } else {
    return xaGtypOrFilterKeep(bn, tail(ms), st0, (
      al_truthy(xaGtypPredKindMustP(bn, xaGtypMemberKindSt(head(ms), st0)))
        ? acc
        : cons(xaGtypOrRefineMem(bn, head(ms), null), acc)
    ));
  }
}

/**
 * Narrows a closed-union local through a 1-arg builtin predicate, returning `(t . narrowed)` or `nil` when
 * the branch learns nothing; `isopt` re-adds `"nil"` on the false branch because no such predicate holds for `nil`.
 */
export function xaGtypNarrowOrPred(bn: unknown, ms: unknown, isopt: unknown, truth: unknown, st0: unknown): unknown {
  if (al_truthy(truth)) {
    const sel = xaGtypOrFilterMay(bn, ms, st0, null);
    if ((sel === null)) {
      return null;
    } else if (((tail(sel) === null) && pairp(head(sel)) && al_equal(head(head(sel)), "tp"))) {
      const rk = xaGtypTpPredKind(bn);
      return cons(true, ((rk === null) ? head(sel) : ["tp", nth(1n, head(sel)), rk]));
    } else {
      return cons(true, xaGtypMkOr(sel));
    }
  } else {
    const sel = xaGtypOrFilterKeep(bn, ms, st0, null);
    if (al_equal(sel, ms)) {
      return null;
    } else if (((sel === null) && (isopt === null))) {
      return null;
    } else {
      return cons(true, xaGtypMkOr((al_truthy(isopt) ? cons("nil", sel) : sel)));
    }
  }
}

/** Tests whether a union member is exactly the concrete or generic struct/ADT named `base`. */
export function xaGtypSpMemberMustP(base: unknown, m: unknown): unknown {
  return (
    al_equal(m, ("struct:" + base)) ||
    (pairp(m) && (al_equal(head(m), "g") && al_equal(nth(1n, m), base)))
  );
}

/**
 * Tests whether a union member could be the struct/ADT named `base`: an exact match (a newtype over `base`
 * included, read through its erased base), an unknown runtime kind, or (for a BOXED struct only) a vector/tuple
 * member whose slot-0 header kind can actually hold `base`'s tag (`xa-mty-vec-sym-p`).
 */
export function xaGtypSpMemberMayP(base: unknown, m: unknown, boxed: unknown, subst: unknown, st0: unknown): unknown {
  const k = xaGtypMemberKindSt(m, st0);
  const rm = xaMtyNtRtMember(m, st0);
  return al_or(
    xaGtypSpMemberMustP(base, rm),
    () => (
      (k === null)
        ? true
        : (
          (!(boxed === null))
            ? (
              (al_equal(k, "vec") || al_equal(k, "tuple"))
                ? (() => {
                  const cx = [subst, st0];
                  return xaMtyVecSymP(rm, xaMtyHdrKind(base, cx), cx);
                })()
                : null
            )
            : null
        )
    )
  );
}

/**
 * Reports whether the struct/ADT named `base` is BOXED (a tagged vector) rather than an unboxed raw
 * all-`i64` / all-`f64` struct; unknown names stay boxed, the conservative answer.
 */
export function xaGtypStructBoxedP(base: unknown, st0: unknown): unknown {
  const srec = xaSbGetVal(("struct:" + base), st0);
  if (((srec === null) || (numberp(head(srec)) === null))) {
    return true;
  } else {
    const isgen = al_bool((!(xaSbGetVal((" ?gstruct:" + base), st0) === null)));
    const isf64 = ((isgen === null) ? xaTypAllF64FieldsP(tail(srec)) : null);
    const isi64 = ((isgen === null) ? ((isf64 === null) ? xaTypAllI64FieldsP(tail(srec)) : null) : null);
    return (al_bool((isf64 === null)) && al_bool((isi64 === null)));
  }
}

/**
 * True-branch partition of a union under a `<Struct>-p` / `<Data>-p` predicate. On an unboxed raw struct, which no
 * plain vector can spoof, an opaque `"__unk__"` member becomes the struct itself: the test proves its value is one,
 * but not that it is a value of a newtype member over the struct, so it must not merge into one.
 */
export function xaGtypOrFilterSpMay(base: unknown, ms: unknown, boxed: unknown, subst: unknown, st0: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return reverse(acc);
  } else {
    return xaGtypOrFilterSpMay(base, tail(ms), boxed, subst, st0, (((boxed === null) && al_equal(head(ms), "__unk__")) ? cons(("struct:" + base), acc) : (al_truthy(xaGtypSpMemberMayP(base, head(ms), boxed, subst, st0)) ? cons(head(ms), acc) : acc)));
  }
}

/** False-branch partition of a union under a `<Struct>-p` / `<Data>-p` predicate. */
export function xaGtypOrFilterSpKeep(base: unknown, ms: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return reverse(acc);
  } else {
    return xaGtypOrFilterSpKeep(base, tail(ms), (al_truthy(xaGtypSpMemberMustP(base, head(ms))) ? acc : cons(head(ms), acc)));
  }
}

/**
 * Narrows a closed-union local through a compiler-generated struct/ADT predicate; `boxed` says whether
 * the struct is a tagged vector, which decides if anonymous vector-shaped members survive the true branch.
 */
export function xaGtypNarrowOrSp(base: unknown, ms: unknown, isopt: unknown, truth: unknown, boxed: unknown, subst: unknown, st0: unknown): unknown {
  if (al_truthy(truth)) {
    const sel = xaGtypOrFilterSpMay(base, ms, boxed, subst, st0, null);
    if ((sel === null)) {
      return null;
    } else {
      return cons(true, xaGtypMkOr(sel));
    }
  } else {
    const sel = xaGtypOrFilterSpKeep(base, ms, null);
    if (al_equal(xaListLen(sel), xaListLen(ms))) {
      return null;
    } else if (((sel === null) && (isopt === null))) {
      return null;
    } else {
      return cons(true, xaGtypMkOr((al_truthy(isopt) ? cons("nil", sel) : sel)));
    }
  }
}

/**
 * Narrows a local's generic type under a genuine `<Struct>-p` / `<Data>-p` test, covering nullable, closed-union (a
 * fold's two-sided union included, member by member), and rigid `("tp" a)` / `("tp" a "vec")` locals; `strict`
 * requires an admissible source-level positive narrowing, `boxed` marks a tagged-vector layout (which does not narrow
 * rigid params under `--strict-types` because `<base>-p` is a tag-and-length check), and structs with effect claims
 * (or pids/closures/generics for rigid params) are never narrowed into.
 */
export function xaGtypNarrowStructType(base: unknown, cur: unknown, truth: unknown, strict: unknown, boxed: unknown, subst: unknown, st0: unknown): unknown {
  const isopt = (pairp(cur) && al_equal(head(cur), "?"));
  const inner0 = (al_truthy(isopt) ? nth(1n, cur) : cur);
  const inner = (al_truthy(xaGtypEaP(inner0)) ? null : inner0);
  if (al_truthy(xaGtypOrP(inner))) {
    return xaGtypNarrowOrSp(base, nth(1n, inner), isopt, truth, boxed, subst, st0);
  } else if (al_truthy(xaGtypJaP(inner))) {
    if ((al_truthy(xaGtypNomClaimP(("struct:" + base), subst)) ||
      al_truthy(xaGtypNomNegclaimP(("struct:" + base), subst)))) {
      return null;
    } else {
      return xaGtypNarrowStructType(base, null, truth, strict, boxed, subst, st0);
    }
  } else if ((pairp(inner) && al_equal(head(inner), "u"))) {
    const ms = xaGtypUMembers([inner], null);
    if (al_truthy(xaGtypUUnkMemberP(ms))) {
      return null;
    } else {
      return xaGtypNarrowOrSp(base, ms, isopt, truth, boxed, subst, st0);
    }
  } else if (al_truthy(truth)) {
    if (al_truthy(xaGtypSpMemberMustP(base, inner))) {
      return cons(true, inner);
    } else if ((pairp(inner) && al_equal(head(inner), "tp"))) {
      const rk = xaGtypTpRefKind(inner);
      const sstr = ("struct:" + base);
      if (al_equal(rk, sstr)) {
        return cons(true, inner);
      } else if ((((rk === null) || al_equal(rk, "vec")) &&
        (xaGtypNomClaimP(sstr, subst) === null) &&
        ((strict === null) ||
          (((boxed === null) || (xaGtypSubstStrictP(subst) === null)) &&
            al_truthy(xaGtypStructTpNarrowOkP(base, st0, subst)))))) {
        return cons(true, ["tp", nth(1n, inner), sstr]);
      } else {
        return null;
      }
    } else if ((al_truthy(xaGtypNomClaimP(("struct:" + base), subst)) ||
      al_truthy(xaGtypNomNegclaimP(("struct:" + base), subst)))) {
      return null;
    } else if ((al_truthy(boxed) &&
      (!(strict === null)) &&
      al_truthy(xaGtypSubstStrictP(subst)) &&
      (!(al_equal(inner, "__err__"))))) {
      return null;
    } else if (((strict === null) ||
      (inner === null) ||
      ((boxed === null) && al_equal(inner, "__unk__")) ||
      al_equal(inner, "vec") ||
      al_equal(inner, "__err__") ||
      (pairp(inner) && (al_equal(head(inner), "uv") || al_equal(head(inner), "u"))))) {
      return cons(true, ("struct:" + base));
    } else {
      return null;
    }
  } else if ((al_truthy(isopt) && al_truthy(xaGtypSpMemberMustP(base, inner)))) {
    return cons(true, "nil");
  } else {
    return null;
  }
}

/** Reports whether `inner` is unknown (`any`/`__unk__`/`uv`/`u`/`__err__`) or already equal to `target` for safe positive narrowing. */
export function xaGtypNarrowScalarOkP(inner: unknown, target: unknown): unknown {
  return (
    al_bool((inner === null)) ||
    (
      al_equal(inner, target) ||
      (
        al_equal(inner, "__err__") ||
        (
          al_equal(inner, "__unk__") ||
          (pairp(inner) && (al_equal(head(inner), "uv") || al_equal(head(inner), "u")))
        )
      )
    )
  );
}

/**
 * Tests whether 1-arg builtin predicate `bn` is exactly the kind test of a length-indexed vector term, so
 * narrowing keeps the length index instead of collapsing to the unindexed kind.
 */
export function xaGtypVnPredMatchP(bn: unknown, inner: unknown): unknown {
  return (
    al_truthy(xaGtypVnP(inner))
      ? (
        al_equal(bn, (nth(1n, inner) + "p")) ||
        (al_equal(nth(1n, inner), "vec") && al_equal(bn, "__xa_plain_vec_p"))
      )
      : null
  );
}

/**
 * Names the 1-argument builtins `xa-gtyp-narrow-pred-type` actually narrows on. Every other builtin
 * (`len`, `f64-vec-len`, `vec-len`, ...) only reads its argument, so a truthy result says nothing about
 * the argument's type and must never narrow it (least of all to the bottom type `"__err__"`).
 */
export function xaGtypNarrowPredBnP(bn: unknown): unknown {
  return (
    al_equal(bn, "strbufp")
      ? true
      : al_or(
        xaStrIn(bn, "stringp", "f64p", "numberp", "integerp", "fixnump", "symbolp", "slicep", "pidp"),
        () => al_or(
          xaStrIn(bn, "i64-vecp", "f64-vecp", "f32-vecp", "i32-vecp", "u8-vecp"),
          () => al_or(
            xaStrIn(bn, "pvecp", "mapp", "pairp", "functionp", "futurep"),
            () => xaStrIn(bn, "vecp", "__xa_plain_vec_p")
          )
        )
      )
  );
}

/**
 * Members of the two-sided union `("u" a b)` a fold builds (`map-fold`, `pfold`), nested two-sided and closed unions
 * flattened in order.
 */
export function xaGtypUMembers(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return reverse(acc);
  } else if ((pairp(head(stk)) && al_equal(head(head(stk)), "u"))) {
    return xaGtypUMembers(cons(nth(1n, head(stk)), cons(nth(2n, head(stk)), tail(stk))), acc);
  } else if (al_truthy(xaGtypOrP(head(stk)))) {
    return xaGtypUMembers(xaRevPrepend(reverse(nth(1n, head(stk))), tail(stk)), acc);
  } else {
    return xaGtypUMembers(tail(stk), cons(head(stk), acc));
  }
}

/** True when a member list holds an unknown member (`any`), which would absorb a narrowed union into `any`. */
export function xaGtypUUnkMemberP(ms: unknown): unknown {
  if ((ms === null)) {
    return null;
  } else if ((head(ms) === null)) {
    return true;
  } else {
    return xaGtypUUnkMemberP(tail(ms));
  }
}

/**
 * Narrows a fold's two-sided union `u` through 1-arg builtin predicate `bn` member by member, as a closed union narrows
 * (`xa-gtyp-narrow-or-pred`): a held `functionp` keeps `(fn (Port) i64)` rather than the bare `fn` that accepts every
 * argument, and a held test no member can pass leaves the branch dead (bottom). A union with an unknown member stays
 * as it is, so every use still checks it member by member.
 */
export function xaGtypNarrowUPred(bn: unknown, u: unknown, isopt: unknown, truth: unknown, st0: unknown): unknown {
  const ms = xaGtypUMembers([u], null);
  if (al_truthy(xaGtypUUnkMemberP(ms))) {
    return null;
  } else if ((al_truthy(truth) && (xaGtypOrFilterMay(bn, ms, st0, null) === null))) {
    return cons(true, "__err__");
  } else {
    return xaGtypNarrowOrPred(bn, ms, isopt, truth, st0);
  }
}

/**
 * Narrows a nominal newtype local `inner` (`"nt:<n>:<rk>"` or a generic newtype term) through 1-arg builtin predicate
 * `bn` by the runtime kind of its erased base (`xa-gtyp-member-kind-st`), as a closed union narrows a newtype member: a
 * held test keeps the newtype, its identity and the obligations its base owes, unless no base value can pass the test,
 * which leaves the branch dead (bottom); a failed test on `(? N)` leaves `nil` only when every base value passes it.
 */
export function xaGtypNarrowNtPred(bn: unknown, inner: unknown, isopt: unknown, truth: unknown, st0: unknown): unknown {
  const k = xaGtypMemberKindSt(inner, st0);
  if (al_truthy(truth)) {
    return cons(true, (al_truthy(xaGtypPredKindMayP(bn, k)) ? inner : "__err__"));
  } else if ((al_truthy(isopt) && al_truthy(xaGtypPredKindMustP(bn, k)))) {
    return cons(true, "nil");
  } else {
    return null;
  }
}

/**
 * Narrows a local variable's type `cur` when a 1-arg builtin predicate `bn` holds (`truth=t`) or fails (`truth=nil` on `(? T)`
 * or a closed union), refining rigid `("tp" a)` to `("tp" a kind)` under non-`pid` positive predicates (through a nullable
 * `(? ("tp" a))` too) while keeping `pidp` closed against `(pid M)` erasure. A fold's two-sided union is filtered
 * member by member and a newtype is read through its erased base (`xa-gtyp-narrow-u-pred`, `xa-gtyp-narrow-nt-pred`),
 * never traded for the predicate's bare kind. A non-predicate builtin narrows nothing.
 */
export function xaGtypNarrowPredType(bn: unknown, cur: unknown, truth: unknown, st0: unknown): unknown {
  const isopt = (pairp(cur) && al_equal(head(cur), "?"));
  const inner0 = (al_truthy(isopt) ? nth(1n, cur) : cur);
  const inner = (al_truthy(xaGtypEaP(inner0)) ? null : inner0);
  if ((xaGtypNarrowPredBnP(bn) === null)) {
    return null;
  } else if (al_truthy(xaGtypOrP(inner))) {
    return xaGtypNarrowOrPred(bn, nth(1n, inner), isopt, truth, st0);
  } else if (al_truthy(xaGtypJaP(inner))) {
    return xaGtypNarrowJaPred(bn, inner, isopt, truth, st0);
  } else if ((pairp(inner) && al_equal(head(inner), "u"))) {
    return xaGtypNarrowUPred(bn, inner, isopt, truth, st0);
  } else if (al_truthy(xaMtyNtMemberP(inner, st0))) {
    return xaGtypNarrowNtPred(bn, inner, isopt, truth, st0);
  } else if ((pairp(inner) && al_equal(head(inner), "tp"))) {
    const rk = (al_truthy(truth) ? xaGtypTpPredKind(bn) : null);
    if ((!(rk === null))) {
      return cons(true, ["tp", nth(1n, inner), rk]);
    } else {
      return null;
    }
  } else if ((truth === null)) {
    if ((al_truthy(isopt) &&
      ((al_equal(bn, "stringp") && al_equal(inner, "str")) ||
        (al_equal(bn, "f64p") && al_equal(inner, "f64")) ||
        (al_equal(bn, "numberp") && al_truthy(xaStrIn(inner, "i64", "i64b", "int"))) ||
        (al_equal(bn, "integerp") && al_truthy(xaStrIn(inner, "i64", "i64b", "int"))) ||
        (al_equal(bn, "symbolp") && (al_equal(inner, "sym") || al_truthy(xaSymLitP(inner)))) ||
        (al_equal(bn, "slicep") && al_equal(inner, "slice")) ||
        (al_equal(bn, "strbufp") && al_equal(inner, "strbuf")) ||
        (al_equal(bn, "ext-bytes-p") && al_equal(inner, "ext-bytes")) ||
        (al_equal(bn, "mut-bytes-p") && al_equal(inner, "mut-bytes")) ||
        (al_equal(bn, "pidp") &&
          (al_equal(inner, "pid") ||
            (pairp(inner) && al_equal(head(inner), "g") && al_equal(nth(1n, inner), "pid")))) ||
        al_truthy(xaGtypVnPredMatchP(bn, inner)) ||
        (al_equal(bn, "i64-vecp") && al_equal(inner, "i64-vec")) ||
        (al_equal(bn, "f64-vecp") && al_equal(inner, "f64-vec")) ||
        (al_equal(bn, "f32-vecp") && al_equal(inner, "f32-vec")) ||
        (al_equal(bn, "i32-vecp") && al_equal(inner, "i32-vec")) ||
        (al_equal(bn, "u8-vecp") && al_equal(inner, "u8-vec")) ||
        (al_equal(bn, "pvecp") &&
          (al_equal(inner, "pvec") ||
            (pairp(inner) && al_equal(head(inner), "g") && al_equal(nth(1n, inner), "pvec")))) ||
        (al_equal(bn, "mapp") &&
          (al_equal(inner, "map") ||
            al_truthy(xaGtrecTermP(inner)) ||
            (pairp(inner) &&
              (al_equal(head(inner), "g") || al_equal(head(inner), "m")) &&
              al_equal(nth(1n, inner), "map")))) ||
        (al_equal(bn, "pairp") &&
          (al_equal(inner, "pair") ||
            (pairp(inner) && al_equal(head(inner), "g") && al_equal(nth(1n, inner), "pair")))) ||
        (al_equal(bn, "functionp") &&
          (al_equal(inner, "fn") || (pairp(inner) && al_equal(head(inner), "fn")))) ||
        (al_equal(bn, "futurep") &&
          (al_equal(inner, "future") ||
            (pairp(inner) && al_equal(head(inner), "g") && al_equal(nth(1n, inner), "future")))) ||
        (al_equal(bn, "vecp") &&
          (al_equal(inner, "vec") ||
            (stringp(inner) && al_truthy(xaTypIsStructP(inner))) ||
            (pairp(inner) && al_equal(head(inner), "h") && al_equal(nth(1n, inner), "vec")) ||
            (pairp(inner) &&
              al_equal(head(inner), "g") &&
              (!(al_truthy(xaGtrecNameP(nth(1n, inner))))) &&
              (!(al_truthy(xaStrIn(nth(1n, inner), "list", "pair", "map", "pvec", "future", "pid")))))))))) {
      return cons(true, "nil");
    } else {
      return null;
    }
  } else if (al_truthy(xaGtypVnP(inner))) {
    if (al_truthy(xaGtypVnPredMatchP(bn, inner))) {
      return cons(true, inner);
    } else {
      return cons(true, "__err__");
    }
  } else if (al_equal(bn, "stringp")) {
    if (al_truthy(xaGtypNarrowScalarOkP(inner, "str"))) {
      return cons(true, "str");
    } else {
      return cons(true, "__err__");
    }
  } else if (al_equal(bn, "f64p")) {
    if ((al_equal(inner, "num") || al_truthy(xaGtypNarrowScalarOkP(inner, "f64")))) {
      return cons(true, "f64");
    } else {
      return cons(true, "__err__");
    }
  } else if (al_equal(bn, "numberp")) {
    if (al_truthy(xaStrIn(inner, "i64", "i64b", "int", "num", "f64"))) {
      return cons(true, inner);
    } else if (al_equal(inner, "__unk__")) {
      return cons(true, "int");
    } else {
      return null;
    }
  } else if (al_equal(bn, "integerp")) {
    if (al_equal(inner, "i64")) {
      return cons(true, "i64");
    } else if (al_truthy(xaStrIn(inner, "i64b", "int", "num"))) {
      return cons(true, "int");
    } else if (al_truthy(xaGtypNarrowScalarOkP(inner, "int"))) {
      return cons(true, "int");
    } else {
      return cons(true, "__err__");
    }
  } else if (al_equal(bn, "fixnump")) {
    if ((al_truthy(xaStrIn(inner, "i64", "i64b", "int", "num")) ||
      al_truthy(xaGtypNarrowScalarOkP(inner, "i64")))) {
      return cons(true, "i64");
    } else {
      return cons(true, "__err__");
    }
  } else if (al_equal(bn, "symbolp")) {
    if ((al_equal(inner, "bool") || al_equal(inner, "nil"))) {
      return null;
    } else if (al_truthy(xaSymLitP(inner))) {
      return cons(true, inner);
    } else if (al_truthy(xaGtypNarrowScalarOkP(inner, "sym"))) {
      return cons(true, "sym");
    } else {
      return cons(true, "__err__");
    }
  } else if (al_equal(bn, "slicep")) {
    if (al_truthy(xaGtypNarrowScalarOkP(inner, "slice"))) {
      return cons(true, "slice");
    } else {
      return cons(true, "__err__");
    }
  } else if (al_equal(bn, "strbufp")) {
    if (al_truthy(xaGtypNarrowScalarOkP(inner, "strbuf"))) {
      return cons(true, "strbuf");
    } else {
      return cons(true, "__err__");
    }
  } else if (al_equal(bn, "ext-bytes-p")) {
    if (al_truthy(xaGtypNarrowScalarOkP(inner, "ext-bytes"))) {
      return cons(true, "ext-bytes");
    } else {
      return cons(true, "__err__");
    }
  } else if (al_equal(bn, "mut-bytes-p")) {
    if (al_truthy(xaGtypNarrowScalarOkP(inner, "mut-bytes"))) {
      return cons(true, "mut-bytes");
    } else {
      return cons(true, "__err__");
    }
  } else if (al_equal(bn, "pidp")) {
    if (al_equal(inner, "__unk__")) {
      return cons(true, "__unk__");
    } else if ((pairp(inner) && al_equal(head(inner), "g") && al_equal(nth(1n, inner), "pid"))) {
      return cons(true, inner);
    } else if (al_truthy(xaGtypNarrowScalarOkP(inner, "pid"))) {
      return cons(true, "pid");
    } else {
      return cons(true, "__err__");
    }
  } else if (al_equal(bn, "i64-vecp")) {
    if (al_truthy(xaGtypNarrowScalarOkP(inner, "i64-vec"))) {
      return cons(true, "i64-vec");
    } else {
      return cons(true, "__err__");
    }
  } else if (al_equal(bn, "f64-vecp")) {
    if (al_truthy(xaGtypNarrowScalarOkP(inner, "f64-vec"))) {
      return cons(true, "f64-vec");
    } else {
      return cons(true, "__err__");
    }
  } else if (al_equal(bn, "f32-vecp")) {
    if (al_truthy(xaGtypNarrowScalarOkP(inner, "f32-vec"))) {
      return cons(true, "f32-vec");
    } else {
      return cons(true, "__err__");
    }
  } else if (al_equal(bn, "i32-vecp")) {
    if (al_truthy(xaGtypNarrowScalarOkP(inner, "i32-vec"))) {
      return cons(true, "i32-vec");
    } else {
      return cons(true, "__err__");
    }
  } else if (al_equal(bn, "u8-vecp")) {
    if (al_truthy(xaGtypNarrowScalarOkP(inner, "u8-vec"))) {
      return cons(true, "u8-vec");
    } else {
      return cons(true, "__err__");
    }
  } else if (al_equal(bn, "pvecp")) {
    if (al_equal(inner, "__unk__")) {
      return cons(true, ["g", "pvec", ["__unk__"]]);
    } else if ((al_equal(inner, "pvec") ||
      (pairp(inner) && al_equal(head(inner), "g") && al_equal(nth(1n, inner), "pvec")))) {
      return cons(true, inner);
    } else if ((inner0 === null)) {
      return null;
    } else {
      return cons(true, "pvec");
    }
  } else if (al_equal(bn, "mapp")) {
    if (al_equal(inner, "__unk__")) {
      return cons(true, ["g", "map", ["__unk__", "__unk__"]]);
    } else if ((al_equal(inner, "map") ||
      al_truthy(xaGtrecTermP(inner)) ||
      (pairp(inner) &&
        (al_equal(head(inner), "g") || al_equal(head(inner), "m")) &&
        al_equal(nth(1n, inner), "map")))) {
      return cons(true, inner);
    } else if ((inner0 === null)) {
      return null;
    } else {
      return cons(true, "map");
    }
  } else if (al_equal(bn, "pairp")) {
    if (al_equal(inner, "__unk__")) {
      return cons(true, ["g", "pair", ["__unk__", "__unk__"]]);
    } else if ((al_equal(inner, "pair") ||
      al_equal(inner, "list") ||
      (pairp(inner) &&
        (al_equal(head(inner), "g") || al_equal(head(inner), "h")) &&
        (al_equal(nth(1n, inner), "pair") || al_equal(nth(1n, inner), "list"))))) {
      return cons(true, inner);
    } else if ((inner0 === null)) {
      return null;
    } else {
      return cons(true, "pair");
    }
  } else if (al_equal(bn, "functionp")) {
    if (al_equal(inner, "__unk__")) {
      return cons(true, "__unk__");
    } else if ((al_equal(inner, "fn") || (pairp(inner) && al_equal(head(inner), "fn")))) {
      return cons(true, inner);
    } else if ((inner0 === null)) {
      return null;
    } else {
      return cons(true, "fn");
    }
  } else if (al_equal(bn, "futurep")) {
    if (al_equal(inner, "__unk__")) {
      return cons(true, ["g", "future", ["__unk__"]]);
    } else if ((al_equal(inner, "future") ||
      (pairp(inner) && al_equal(head(inner), "g") && al_equal(nth(1n, inner), "future")))) {
      return cons(true, inner);
    } else if ((inner0 === null)) {
      return null;
    } else {
      return cons(true, "future");
    }
  } else if ((al_equal(bn, "vecp") || al_equal(bn, "__xa_plain_vec_p"))) {
    if (al_equal(inner, "__unk__")) {
      return cons(true, ["g", "vec", ["__unk__"]]);
    } else if ((al_equal(inner, "vec") ||
      al_equal(inner, "pvec") ||
      (stringp(inner) && al_truthy(xaTypIsStructP(inner))) ||
      (pairp(inner) && al_equal(head(inner), "h") && al_equal(nth(1n, inner), "vec")) ||
      (pairp(inner) &&
        al_equal(head(inner), "g") &&
        (!(al_truthy(xaGtrecNameP(nth(1n, inner))))) &&
        (!(al_truthy(xaStrIn(nth(1n, inner), "list", "pair", "map", "future", "pid"))))))) {
      return cons(true, inner);
    } else if ((inner0 === null)) {
      return null;
    } else {
      return cons(true, "vec");
    }
  } else {
    return null;
  }
}

/** Verifies that top-level `<base>-p` is the unmodified compiler-generated struct or ADT predicate (not a user redef). */
export function xaGtypGenPredP(rhn: unknown, base: unknown, funs: unknown, st0: unknown): unknown {
  const frec = xaSbGetVal(rhn, funs);
  if (((frec === null) ||
    (!(al_equal(nth(1n, frec), 1n))) ||
    (pairp(nth(3n, frec)) === null) ||
    (!(tail(nth(3n, frec)) === null)))) {
    return null;
  } else {
    const b0 = head(nth(3n, frec));
    const srec = xaSbGetVal(("struct:" + base), st0);
    if (((!(srec === null)) && numberp(head(srec)) && (head(srec) >= 0n))) {
      const nf = head(srec);
      const tag = stringToSymbol(("__struct_" + base));
      const isgen = al_bool((!(xaSbGetVal((" ?gstruct:" + base), st0) === null)));
      const isf64 = ((isgen === null) ? xaTypAllF64FieldsP(tail(srec)) : null);
      const isi64 = ((isgen === null) ? ((isf64 === null) ? xaTypAllI64FieldsP(tail(srec)) : null) : null);
      if (al_truthy(isf64)) {
        return al_equal(b0, [sym("__xa_raw_f64_struct_p"), sym("v"), nf, [sym("quote"), tag]]);
      } else if (al_truthy(isi64)) {
        return al_equal(b0, [sym("__xa_raw_i64_struct_p"), sym("v"), nf, [sym("quote"), tag]]);
      } else {
        return (
          pairp(b0)
            ? (
              al_equal(head(b0), sym("and"))
                ? (
                  al_equal(xaListLen(tail(b0)), 2n)
                    ? (() => {
                      const p1 = nth(1n, b0);
                      const p2 = nth(2n, b0);
                      return (
                        pairp(p1)
                          ? (
                            symbolp(head(p1))
                              ? (
                                al_equal(xaListLen(tail(p1)), 1n)
                                  ? (
                                    al_equal(nth(1n, p1), sym("v"))
                                      ? (
                                        (al_equal(al_str(head(p1)), "__xa_plain_vec_p") || al_equal(xaBiName(al_str(head(p1))), "vecp"))
                                          ? (
                                            pairp(p2)
                                              ? (
                                                al_equal(head(p2), sym("and"))
                                                  ? (
                                                    al_equal(xaListLen(tail(p2)), 2n)
                                                      ? (() => {
                                                        const p2a = nth(1n, p2);
                                                        const p2b = nth(2n, p2);
                                                        return (
                                                          pairp(p2a) &&
                                                          (
                                                            symbolp(head(p2a)) &&
                                                            (
                                                              al_equal(xaBiName(al_str(head(p2a))), "fx=") &&
                                                              (
                                                                al_equal(xaListLen(tail(p2a)), 2n) &&
                                                                (
                                                                  al_equal(nth(2n, p2a), (nf + 1n)) &&
                                                                  (
                                                                    pairp(nth(1n, p2a)) &&
                                                                    (
                                                                      symbolp(head(nth(1n, p2a))) &&
                                                                      (
                                                                        al_equal(xaBiName(al_str(head(nth(1n, p2a)))), "vec-len") &&
                                                                        (
                                                                          al_equal(xaListLen(tail(nth(1n, p2a))), 1n) &&
                                                                          (
                                                                            al_equal(nth(1n, nth(1n, p2a)), sym("v")) &&
                                                                            (
                                                                              pairp(p2b) &&
                                                                              (
                                                                                symbolp(head(p2b)) &&
                                                                                (
                                                                                  al_equal(xaBiName(al_str(head(p2b))), "eq") &&
                                                                                  (
                                                                                    al_equal(xaListLen(tail(p2b)), 2n) &&
                                                                                    (
                                                                                      al_equal(nth(2n, p2b), [sym("quote"), tag]) &&
                                                                                      (
                                                                                        pairp(nth(1n, p2b)) &&
                                                                                        (
                                                                                          symbolp(head(nth(1n, p2b))) &&
                                                                                          (
                                                                                            al_equal(xaBiName(al_str(head(nth(1n, p2b)))), "vec-ref") &&
                                                                                            (
                                                                                              al_equal(xaListLen(tail(nth(1n, p2b))), 2n) &&
                                                                                              (al_equal(nth(1n, nth(1n, p2b)), sym("v")) && al_equal(nth(2n, nth(1n, p2b)), 0n))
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
            )
            : null
        );
      }
    } else if (((!(srec === null)) && numberp(head(srec)) && al_equal(head(srec), -1n) && pairp(tail(srec)))) {
      const drec = tail(srec);
      const dbase = head(drec);
      const dhi = (dbase + xaListLen(nth(1n, drec)));
      return al_equal(b0, [
        sym("if"),
        [sym("vecp"), sym("x")],
        [
          sym("if"),
          [sym(">="), [sym("vec-len"), sym("x")], 1n],
          [
            sym("let"),
            [[sym("__dt"), [sym("vec-ref"), sym("x"), 0n]]],
            [
              sym("if"),
              [sym("numberp"), sym("__dt")],
              [sym("if"), [sym(">="), sym("__dt"), dbase], [sym("<"), sym("__dt"), dhi], null],
              null
            ]
          ],
          null
        ],
        null
      ]);
    } else {
      return null;
    }
  }
}

/** Pushes every condition in `xs` paired with polarity `truth` onto narrowing worklist `stk`. */
export function xaGtypNarrowPush(xs: unknown, truth: unknown, stk: unknown): unknown {
  if ((xs === null)) {
    return stk;
  } else {
    return xaGtypNarrowPush(tail(xs), truth, cons(cons(head(xs), truth), stk));
  }
}

/**
 * Polarity-aware flow-sensitive type narrowing for `if`, `cond`, `and`, `or` handling nullable vars,
 * `(null x)`, `(not c)`, builtin type predicates, genuine `<struct>-p`/`<data>-p` predicates, and ADT tags.
 */
export function xaGtypNarrowEnvLoop(stk: unknown, env: unknown, state: unknown, dyn: unknown): unknown {
  if ((stk === null)) {
    return env;
  } else {
    const it = head(stk);
    const c = head(it);
    const truth = tail(it);
    const rem = tail(stk);
    const mset = al_vec_ref(state, 4n);
    if ((symbolp(c) && (!(c === null)))) {
      const vnm = al_str(c);
      const hit = (al_truthy(xaSbHasP(vnm, mset)) ? null : xaAvlGet(vnm, head(env)));
      if ((hit === null)) {
        return xaGtypNarrowEnvLoop(rem, env, state, dyn);
      } else {
        const cur = xaGtypDeref(tail(hit), head(dyn));
        if ((pairp(cur) && al_equal(head(cur), "?"))) {
          return xaGtypNarrowEnvLoop(rem, xaGtypEnvPut(vnm, (al_truthy(truth) ? nth(1n, cur) : "nil"), env), state, dyn);
        } else {
          return xaGtypNarrowEnvLoop(rem, env, state, dyn);
        }
      }
    } else if ((!(pairp(c) && symbolp(head(c))))) {
      return xaGtypNarrowEnvLoop(rem, env, state, dyn);
    } else {
      const hd = head(c);
      const args = tail(c);
      switch (hd) {
        case sym("and"):
        {
          if (al_truthy(truth)) {
            return xaGtypNarrowEnvLoop(xaGtypNarrowPush(reverse(args), true, rem), env, state, dyn);
          } else {
            return xaGtypNarrowEnvLoop(rem, env, state, dyn);
          }
        }
        case sym("or"):
        {
          if ((truth === null)) {
            return xaGtypNarrowEnvLoop(xaGtypNarrowPush(reverse(args), null, rem), env, state, dyn);
          } else if ((pairp(args) && (tail(args) === null))) {
            return xaGtypNarrowEnvLoop(cons(cons(head(args), true), rem), env, state, dyn);
          } else {
            return xaGtypNarrowEnvLoop(rem, env, state, dyn);
          }
        }
        case sym("not"):
        {
          if ((al_truthy(xaGtypUnshadowedBiP("not", env, state)) && pairp(args) && (tail(args) === null))) {
            return xaGtypNarrowEnvLoop(cons(cons(head(args), al_bool((!al_truthy(truth)))), rem), env, state, dyn);
          } else {
            return xaGtypNarrowEnvLoop(rem, env, state, dyn);
          }
        }
        case sym("null"):
        {
          if ((al_truthy(xaGtypUnshadowedBiP("null", env, state)) &&
            pairp(args) &&
            (tail(args) === null) &&
            symbolp(head(args)) &&
            (!(head(args) === null)))) {
            const vnm = al_str(head(args));
            const hit = (al_truthy(xaSbHasP(vnm, mset)) ? null : xaAvlGet(vnm, head(env)));
            if ((hit === null)) {
              return xaGtypNarrowEnvLoop(rem, env, state, dyn);
            } else {
              const cur = xaGtypDeref(tail(hit), head(dyn));
              if ((al_truthy(truth) &&
                ((cur === null) ||
                  al_equal(cur, "nil") ||
                  al_equal(cur, "bool") ||
                  al_equal(cur, "__err__") ||
                  (pairp(cur) &&
                    (al_equal(head(cur), "?") || al_equal(head(cur), "uv") || al_equal(head(cur), "u")))))) {
                return xaGtypNarrowEnvLoop(rem, xaGtypEnvPut(vnm, "nil", env), state, dyn);
              } else if ((al_truthy(truth) && pairp(cur) && al_equal(head(cur), "tp"))) {
                return xaGtypNarrowEnvLoop(rem, xaGtypEnvPut(vnm, ["tp", nth(1n, cur), "nil"], env), state, dyn);
              } else if (((truth === null) && pairp(cur) && al_equal(head(cur), "?"))) {
                return xaGtypNarrowEnvLoop(rem, xaGtypEnvPut(vnm, nth(1n, cur), env), state, dyn);
              } else {
                return xaGtypNarrowEnvLoop(rem, env, state, dyn);
              }
            }
          } else {
            return xaGtypNarrowEnvLoop(rem, env, state, dyn);
          }
        }
        default:
        {
          const rhn = al_str(hd);
          const bn = xaBiName(rhn);
          if ((al_equal(bn, "not") &&
            al_truthy(xaGtypUnshadowedBiP(rhn, env, state)) &&
            pairp(args) &&
            (tail(args) === null))) {
            return xaGtypNarrowEnvLoop(cons(cons(head(args), al_bool((!al_truthy(truth)))), rem), env, state, dyn);
          } else if ((al_equal(bn, "null") &&
            al_truthy(xaGtypUnshadowedBiP(rhn, env, state)) &&
            pairp(args) &&
            (tail(args) === null) &&
            symbolp(head(args)) &&
            (!(head(args) === null)))) {
            const vnm = al_str(head(args));
            const hit = (al_truthy(xaSbHasP(vnm, mset)) ? null : xaAvlGet(vnm, head(env)));
            if ((hit === null)) {
              return xaGtypNarrowEnvLoop(rem, env, state, dyn);
            } else {
              const cur = xaGtypDeref(tail(hit), head(dyn));
              if ((al_truthy(truth) &&
                ((cur === null) ||
                  al_equal(cur, "nil") ||
                  al_equal(cur, "bool") ||
                  al_equal(cur, "__err__") ||
                  (pairp(cur) &&
                    (al_equal(head(cur), "?") || al_equal(head(cur), "uv") || al_equal(head(cur), "u")))))) {
                return xaGtypNarrowEnvLoop(rem, xaGtypEnvPut(vnm, "nil", env), state, dyn);
              } else if ((al_truthy(truth) && pairp(cur) && al_equal(head(cur), "tp"))) {
                return xaGtypNarrowEnvLoop(rem, xaGtypEnvPut(vnm, ["tp", nth(1n, cur), "nil"], env), state, dyn);
              } else if (((truth === null) && pairp(cur) && al_equal(head(cur), "?"))) {
                return xaGtypNarrowEnvLoop(rem, xaGtypEnvPut(vnm, nth(1n, cur), env), state, dyn);
              } else {
                return xaGtypNarrowEnvLoop(rem, env, state, dyn);
              }
            }
          } else if ((pairp(args) && (tail(args) === null) && symbolp(head(args)) && (!(head(args) === null)))) {
            const vnm = al_str(head(args));
            const hit = (al_truthy(xaSbHasP(vnm, mset)) ? null : xaAvlGet(vnm, head(env)));
            if ((hit === null)) {
              return xaGtypNarrowEnvLoop(rem, env, state, dyn);
            } else {
              const cur = xaGtypDerefRaw(tail(hit), head(dyn));
              const isStdPvecp = (
                al_equal(rhn, "pvecp") &&
                (
                  al_bool((xaAvlGet("pvecp", head(env)) === null)) &&
                  (
                    al_bool((al_vec_ref(state, 13n) === null)) ||
                    al_bool((xaSbGetVal(" ?user_std:pvecp", al_vec_ref(state, 3n)) === null))
                  )
                )
              );
              const biRes = (
                (al_truthy(xaGtypUnshadowedBiP(rhn, env, state)) || al_truthy(isStdPvecp))
                  ? xaGtypNarrowPredNum(bn, cur, truth, al_vec_ref(state, 3n))
                  : null
              );
              if ((!(biRes === null))) {
                return xaGtypNarrowEnvLoop(rem, xaGtypEnvPut(vnm, tail(biRes), env), state, dyn);
              } else {
                const rlen = al_len(rhn);
                if ((al_truthy(al_vec_ref(state, 14n)) &&
                  (rlen > 2n) &&
                  (al_at(rhn, al_wrap((rlen - 2n))) === 45n) &&
                  ((al_at(rhn, al_wrap((rlen - 1n))) === 112n) || (al_at(rhn, al_wrap((rlen - 1n))) === 80n)) &&
                  (xaAvlGet(rhn, head(env)) === null))) {
                  const low = stringDowncase(rhn);
                  const st0 = al_vec_ref(state, 3n);
                  const base = al_sub(low, 0n, al_wrap((rlen - 2n)));
                  if (((al_truthy(xaSbHasP(("struct:" + base), st0)) || al_truthy(xaSbHasP(("data:" + base), st0))) &&
                    al_truthy(xaGtypGenPredP(rhn, base, al_vec_ref(state, 1n), st0)))) {
                    const sres = xaGtypNarrowStructType(base, cur, truth, true, xaGtypStructBoxedP(base, st0), head(dyn), st0);
                    if ((sres === null)) {
                      return xaGtypNarrowEnvLoop(rem, env, state, dyn);
                    } else {
                      return xaGtypNarrowEnvLoop(rem, xaGtypEnvPut(vnm, tail(sres), env), state, dyn);
                    }
                  } else {
                    return xaGtypNarrowEnvLoop(rem, env, state, dyn);
                  }
                } else {
                  return xaGtypNarrowEnvLoop(rem, env, state, dyn);
                }
              }
            }
          } else if ((al_truthy(truth) &&
            al_truthy(xaStrIn(bn, "has", "map-has")) &&
            al_truthy(xaGtypUnshadowedBiP(rhn, env, state)) &&
            pairp(args) &&
            pairp(tail(args)) &&
            (tail(tail(args)) === null) &&
            symbolp(head(args)) &&
            (!(head(args) === null)) &&
            al_truthy(xaRecKwLitP(nth(1n, args))) &&
            (xaSbHasP(al_str(head(args)), mset) === null))) {
            return xaGtypNarrowEnvLoop(rem, xaGtrecNarrowHasEnv(al_str(head(args)), al_str(nth(1n, nth(1n, args))), env, dyn), state, dyn);
          } else if ((al_truthy(xaStrIn(bn, "eq", "equal")) &&
            al_truthy(xaGtypUnshadowedBiP(rhn, env, state)) &&
            pairp(args) &&
            pairp(tail(args)) &&
            (tail(tail(args)) === null) &&
            (!(xaSymEqTestPair(args, al_vec_ref(state, 4n)) === null)))) {
            return xaGtypNarrowEnvLoop(rem, xaSymNarrowEqEnv(args, env, state, dyn, truth), state, dyn);
          } else if ((al_equal(rhn, "__xa_raw_f64_struct_p") || al_equal(rhn, "__xa_raw_i64_struct_p"))) {
            const spr = xaStructMatchTestPair(c);
            if (((spr === null) || al_truthy(xaSbHasP(head(spr), mset)))) {
              return xaGtypNarrowEnvLoop(rem, env, state, dyn);
            } else {
              const vnm = head(spr);
              const base = tail(spr);
              const hit = xaAvlGet(vnm, head(env));
              if ((hit === null)) {
                return xaGtypNarrowEnvLoop(rem, env, state, dyn);
              } else {
                const cur = xaGtypDerefRaw(tail(hit), head(dyn));
                const sres = xaGtypNarrowStructType(base, cur, truth, null, null, head(dyn), al_vec_ref(state, 3n));
                if ((sres === null)) {
                  return xaGtypNarrowEnvLoop(rem, env, state, dyn);
                } else {
                  return xaGtypNarrowEnvLoop(rem, xaGtypEnvPut(vnm, tail(sres), env), state, dyn);
                }
              }
            }
          } else if ((al_truthy(truth) && (al_truthy(al_vec_ref(state, 14n)) || al_equal(bn, "eq")))) {
            const pr = (al_truthy(al_vec_ref(state, 14n)) ? xaGtypTagEqPair(c, env, state) : null);
            if ((!(pr === null))) {
              return xaGtypNarrowEnvLoop(rem, xaGtypRefineAdtVar(head(pr), tail(pr), env, state, dyn), state, dyn);
            } else {
              return xaGtypNarrowEnvLoop(rem, xaGtypNarrowStructTagEnv(c, mset, env, state, dyn), state, dyn);
            }
          } else {
            return xaGtypNarrowEnvLoop(rem, env, state, dyn);
          }
        }
      }
    }
  }
}

/** Entry point refining `env` along the truthy branch of `condexpr`. */
export function xaGtypIfThenEnv(condexpr: unknown, env: unknown, state: unknown, dyn: unknown): unknown {
  return xaGtypNarrowEnvLoop([cons(condexpr, true)], env, state, dyn);
}

/** Entry point refining `env` along the falsy branch of `condexpr` (else-branch of `if`, subsequent `cond` arms, later `or` operands). */
export function xaGtypIfElseEnv(condexpr: unknown, env: unknown, state: unknown, dyn: unknown): unknown {
  return xaGtypNarrowEnvLoop([cons(condexpr, null)], env, state, dyn);
}

/**
 * Refines a generic or concrete ADT scrutinee's per-field types inside a `case` arm (supporting unshadowed
 * `(vec-ref v 0)` and `match`-generated `(if _ (__xa_b_vec-ref v 0) -1)` scrutinees with non-negative tag).
 */
export function xaGtypCaseArmEnv(scrut: unknown, cl: unknown, env: unknown, state: unknown, dyn: unknown): unknown {
  if ((pairp(head(cl)) && (tail(head(cl)) === null) && numberp(head(head(cl))))) {
    const tagk = head(head(cl));
    const isIf = (
      pairp(scrut) &&
      (
        symbolp(head(scrut)) &&
        (al_equal(al_str(head(scrut)), "if") && al_equal(xaListLen(tail(scrut)), 3n))
      )
    );
    const s0 = (
      al_truthy(isIf)
        ? (((tagk >= 0n) && al_equal(nth(3n, scrut), -1n)) ? nth(2n, scrut) : null)
        : scrut
    );
    const rhn = ((pairp(s0) && symbolp(head(s0))) ? al_str(head(s0)) : "");
    const shn = xaBiName(rhn);
    if ((al_equal(shn, "vec-ref") &&
      al_truthy(xaGtypUnshadowedBiP(rhn, env, state)) &&
      al_equal(xaListLen(tail(s0)), 2n) &&
      symbolp(nth(1n, s0)) &&
      al_equal(nth(2n, s0), 0n))) {
      return xaGtypRefineAdtVar(al_str(nth(1n, s0)), tagk, env, state, dyn);
    } else {
      return env;
    }
  } else {
    return env;
  }
}

/** True when any type-argument position `idx .. n-1` of `name` is non-covariant (`'strict`, `'inv`, or `'contra`). */
export function xaGtypHasNoncovPosP(name: unknown, mode: unknown, idx: unknown, n: unknown, subst: unknown): unknown {
  if ((idx >= n)) {
    return null;
  } else if ((!(al_eq(xaGtypInvModeAt(name, mode, idx, subst), sym("cov"))))) {
    return true;
  } else {
    return xaGtypHasNoncovPosP(name, mode, (idx + 1n), n, subst);
  }
}

/**
 * Non-raising pass of `xa-gtyp-chk-arg-pairs` wrapped in a call-level length transaction: returns
 * `(-1 . dyn')` when every argument fits and the length system commits, else `(i . dyn)` rolled back.
 */
export function xaGtypArgPairsFit(args: unknown, exps: unknown, dyn: unknown, i: unknown): unknown {
  const r = xaGtypArgPairsFitLoop(args, exps, xaVluTxOpen(dyn), i);
  if ((head(r) < 0n)) {
    const cr = xaVluTxCommit(tail(r));
    if (al_truthy(head(cr))) {
      return cons(-1n, tail(cr));
    } else {
      return cons(0n, dyn);
    }
  } else {
    return cons(head(r), dyn);
  }
}

/** Worker of `xa-gtyp-arg-pairs-fit` collecting length equations and gradual absorptions per argument. */
export function xaGtypArgPairsFitLoop(args: unknown, exps: unknown, dyn: unknown, i: unknown): unknown {
  if (((args === null) || (exps === null))) {
    return cons(-1n, dyn);
  } else {
    const ta = head(args);
    const tk = head(exps);
    if (al_truthy(xaGtypArgSkipP(ta, tk, dyn))) {
      return xaGtypArgPairsFitLoop(tail(args), tail(exps), (
        (ta === null)
          ? cons(xaVluTxAbsorbType(tk, xaGtypAbsorbUnkDeep(tk, head(dyn))), tail(dyn))
          : dyn
      ), (i + 1n));
    } else {
      const ur = xaGtypCompatOne(ta, tk, dyn);
      if (al_truthy(head(ur))) {
        return xaGtypArgPairsFitLoop(tail(args), tail(exps), tail(ur), (i + 1n));
      } else {
        return cons(i, dyn);
      }
    }
  }
}

/** Moves the 0-based element `i` of `xs` to the front while keeping all other elements in their original order. */
export function xaGtypNthFront(i: unknown, xs: unknown): unknown {
  return xaGtypNthFrontLoop(i, xs, null);
}

/** Tail-recursive worker of `xa-gtyp-nth-front`. */
export function xaGtypNthFrontLoop(i: unknown, xs: unknown, acc: unknown): unknown {
  if ((pairp(xs) === null)) {
    return xaRevPrepend(acc, xs);
  } else if ((i <= 0n)) {
    return cons(head(xs), xaRevPrepend(acc, tail(xs)));
  } else {
    return xaGtypNthFrontLoop((i - 1n), tail(xs), cons(head(xs), acc));
  }
}

/**
 * Unifies actual call argument types against expected parameter types during generic checking, raising capability
 * errors on function sub-effect mismatches and type errors on all other mismatches. A gradual `any` argument skips
 * the check unless the parameter makes a definite effect claim (`xa-gtyp-eff-cast-bad-p`), which it never satisfies;
 * the open parameter variables it meets become `any` (`xa-gtyp-absorb-unk-deep`). Arguments unify left to right; when
 * a failing argument's expected type contains an invariant, contravariant, or function parameter (directly or inside
 * `(? ...)`, `(list ...)`, `(vec ...)`, `(pvec ...)`, `(or ...)`, `(values ...)`), the call is retried from the
 * original substitution first with the failing argument moved to the front (handling e.g. `(two-s (Sink (? i64)) (Sink i64))`)
 * and then with all non-covariant arguments partitioned first. Under `--strict-types` a successful fit then goes through
 * `xa-gtyp-strict-pid-fix`, so a type variable bound to `(self)` first still takes a later `(pid M)` protocol. Message
 * 18 (`xa-nt-gchk-refined-args`) runs on the original substitution and again on the one the left-to-right fit reaches,
 * so an `any` argument also meets the refined newtype a later argument binds its parameter's variable to.
 */
export function xaGtypChkArgPairs(hn: unknown, args: unknown, exps: unknown, state: unknown, dyn: unknown): unknown {
  const r = (
    al_truthy(xaNtGchkRefinedArgs(args, exps, state, dyn))
      ? xaGtypArgPairsFit(args, exps, dyn, 0n)
      : null
  );
  const _nt = xaNtGchkRefinedArgs(args, exps, state, tail(r));
  if ((head(r) < 0n)) {
    return xaGtypStrictPidFix(hn, args, exps, state, tail(r));
  } else {
    const r2 = (
      ((head(r) > 0n) && al_truthy(xaGtypHasInvContainerP(nth(head(r), exps), head(tail(r)))))
        ? (() => {
          const rf = xaGtypArgPairsFit(xaGtypNthFront(head(r), args), xaGtypNthFront(head(r), exps), dyn, 0n);
          if ((head(rf) < 0n)) {
            return rf;
          } else {
            const part = xaGtypPartitionInvArgs(args, exps, head(dyn), null, null, null, null);
            return xaGtypArgPairsFit(head(part), tail(part), dyn, 0n);
          }
        })()
        : r
    );
    if ((head(r2) < 0n)) {
      return xaGtypStrictPidFix(hn, args, exps, state, tail(r2));
    } else {
      return xaGtypChkArgPairsRaise(hn, args, exps, state, dyn);
    }
  }
}

/**
 * Raising left-to-right pass of `xa-gtyp-chk-arg-pairs`: raises capability errors on function sub-effect
 * mismatches, type errors on argument mismatches (message 18 first, on the substitution the earlier arguments
 * reached), and C4/C5/C6/C7 diagnostics on length transaction failure.
 */
export function xaGtypChkArgPairsRaise(hn: unknown, args: unknown, exps: unknown, state: unknown, dyn: unknown): unknown {
  return xaGtypChkArgPairsRaiseLoop(hn, args, exps, state, xaVluTxOpen(dyn));
}

/** Worker of `xa-gtyp-chk-arg-pairs-raise` running inside the opened call length transaction. */
export function xaGtypChkArgPairsRaiseLoop(hn: unknown, args: unknown, exps: unknown, state: unknown, dyn: unknown): unknown {
  if (((args === null) || (exps === null))) {
    return xaVluTxCommitOrRaise(dyn);
  } else {
    const ta = head(args);
    const tk = head(exps);
    if (al_truthy(xaGtypArgSkipP(ta, tk, dyn))) {
      return xaGtypChkArgPairsRaiseLoop(hn, tail(args), tail(exps), state, (
        (ta === null)
          ? cons(xaVluTxAbsorbType(tk, xaGtypAbsorbUnkDeep(tk, head(dyn))), tail(dyn))
          : dyn
      ));
    } else {
      const ur = xaGtypCompatOne(ta, tk, dyn);
      if (al_truthy(head(ur))) {
        return xaGtypChkArgPairsRaiseLoop(hn, tail(args), tail(exps), state, tail(ur));
      } else {
        const da = xaGtypDeref(ta, head(dyn));
        const dk = xaGtypDeref(tk, head(dyn));
        if ((pairp(da) &&
          al_equal(head(da), "fn") &&
          pairp(dk) &&
          al_equal(head(dk), "fn") &&
          al_equal(xaListLen(nth(1n, da)), xaListLen(nth(1n, dk))) &&
          (!(al_truthy(xaGtypEffSubP(xaGtypFnEff(da), xaGtypFnEff(dk))))))) {
          throw new Error(("Capability error in " + (al_vec_ref(state, 0n) + (": function effect " + (xaGtypFmtEff(xaGtypFnEff(da)) + (" exceeds expected " + xaGtypFmtEff(xaGtypFnEff(dk))))))));
        } else {
          const _nt = xaNtGchkRefined(ta, tk, state, dyn);
          const _w = xaGtrecRaiseWhy(state, ta, tk, head(dyn));
          throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to " + (hn + (" expected " + (xaGtypFmtEval(tk, head(dyn), null) + (", got " + (xaGtypFmtEval(ta, head(dyn), null) + xaVecnArgLenNote(da, dk, head(dyn)))))))))));
        }
      }
    }
  }
}

/**
 * Recognizes an unshadowed list/vector literal constructor (`(list ...)`, `(vec ...)`, a quoted proper list or
 * vector, or a `#(...)` literal). The type the checker infers for such an expression lists exactly the element
 * types it is built from, so a heterogeneous one may be checked element by element against its expected type.
 */
export function xaGtypLitCtorExprP(e: unknown, env: unknown, state: unknown): unknown {
  return (
    pairp(e)
      ? (
        al_truthy(xaProperListP(e))
          ? (
            symbolp(head(e))
              ? (
                (!(head(e) === null))
                  ? (() => {
                    const hs = stringDowncase(al_str(head(e)));
                    if ((al_equal(hs, "list") || al_equal(hs, "vec"))) {
                      return xaGtypBuiltinHeadP(hs, env, state);
                    } else if (al_equal(hs, "quote")) {
                      return (pairp(tail(e)) ? (pairp(nth(1n, e)) ? xaProperListP(nth(1n, e)) : null) : null);
                    } else if (al_equal(hs, "__xa_vec_lit")) {
                      return true;
                    } else {
                      return null;
                    }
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

/**
 * Checks a heterogeneous literal's element types `es` one by one against the element type `u` of its expected
 * immutable `(list u)` / `(vec u)` container, returning `(ok . dyn)`.
 */
export function xaGtypLitElemsFit(es: unknown, u: unknown, dyn: unknown): unknown {
  if ((es === null)) {
    return cons(true, dyn);
  } else {
    const ur = xaGtypLitElemFit(head(es), u, dyn);
    if (al_truthy(head(ur))) {
      return xaGtypLitElemsFit(tail(es), u, tail(ur));
    } else {
      return cons(null, dyn);
    }
  }
}

/**
 * One literal element type `te` against the expected element type `u` (`(ok . dyn)`): an element owing a negative
 * effect obligation fits only an element type that owes one too (never `any`, a bare container or a bare `fn`, which
 * would erase it); any other element meets `u` as usual (`xa-gtyp-compat-one`).
 */
export function xaGtypLitElemFit(te: unknown, u: unknown, dyn: unknown): unknown {
  if ((al_truthy(xaGtypEffClaimNegP(te, head(dyn))) && (xaGtypEffClaimNegP(u, head(dyn)) === null))) {
    return cons(null, dyn);
  } else {
    return xaGtypCompatOne(te, u, dyn);
  }
}

/**
 * Accepts the list/vector literal `e`, whose inferred heterogeneous type is `ta`, as the expected `(list U)` /
 * `(vec U)` type `tk` of the same constructor when every element fits `U`, so `(list 1 "a")` is a
 * `(list (or i64 str))`. Only a literal qualifies: a bound variable's heterogeneous type may come from a join
 * that kept one branch's element types. Returns `(ok . dyn)`, `ok` nil when the rule does not apply.
 */
export function xaGtypLitFit(e: unknown, ta: unknown, tk: unknown, env: unknown, state: unknown, dyn: unknown): unknown {
  const da = xaGtypDeref(ta, head(dyn));
  const dk = xaGtypDeref(tk, head(dyn));
  if ((pairp(da) &&
    al_equal(head(da), "h") &&
    (!(xaGtypHetElems(da) === null)) &&
    pairp(dk) &&
    al_equal(head(dk), "g") &&
    al_equal(nth(1n, da), nth(1n, dk)) &&
    (al_equal(nth(1n, da), "list") ||
      (al_equal(nth(1n, da), "vec") &&
        (!(xaGtypHetDistinct(xaGtypHetElems(da), head(dyn), null, 0n) === null)))) &&
    al_equal(xaListLen(nth(2n, dk)), 1n) &&
    al_truthy(xaGtypLitCtorExprP(e, env, state)))) {
    return xaGtypLitElemsFit(xaGtypHetElems(da), head(nth(2n, dk)), dyn);
  } else {
    return xaGtypLitFitOblList(e, da, dk, env, state, dyn);
  }
}

/**
 * `xa-gtyp-lit-fit` for a `(list ...)` literal `e` whose inferred type `da` is an element-less heterogeneous list
 * owing obligations (slot 3) against an expected `(list U)` `dk` (xa-gtyp-lit-fit-obl), else `(nil . dyn)`.
 */
export function xaGtypLitFitOblList(e: unknown, da: unknown, dk: unknown, env: unknown, state: unknown, dyn: unknown): unknown {
  if ((pairp(da) &&
    al_equal(head(da), "h") &&
    al_equal(nth(1n, da), "list") &&
    pairp(xaGtypHetObl(da)) &&
    pairp(dk) &&
    al_equal(head(dk), "g") &&
    al_equal(nth(1n, dk), "list") &&
    al_equal(xaListLen(nth(2n, dk)), 1n) &&
    al_truthy(xaGtypLitCtorExprP(e, env, state)) &&
    al_equal(xaBiName(stringDowncase(al_str(head(e)))), "list"))) {
    return xaGtypLitFitObl(tail(e), head(nth(2n, dk)), env, state, dyn);
  } else {
    return cons(null, dyn);
  }
}

/**
 * `xa-gtyp-lit-fit` for an element-less `(list e1 ... en)` literal owing obligations (`("h" "list" nil obl)`): the
 * element forms `es` are typed again one by one and each must fit `u`, so a declared `(list (or i64 (fn ...)))`
 * binder keeps the claim of every element. Returns `(ok . dyn)`.
 */
export function xaGtypLitFitObl(es: unknown, u: unknown, env: unknown, state: unknown, dyn: unknown): unknown {
  if ((es === null)) {
    return cons(true, dyn);
  } else {
    const er = xaGtypEval(head(es), env, null, state, dyn);
    const ur = xaGtypLitElemFit(head(er), u, tail(er));
    if (al_truthy(head(ur))) {
      return xaGtypLitFitObl(tail(es), u, env, state, tail(ur));
    } else {
      return cons(null, dyn);
    }
  }
}

/**
 * Replaces the type of every list/vector literal argument that `xa-gtyp-lit-fit` accepts with its expected type,
 * so the ordinary argument check that follows sees a fitting container (under `--strict-types` any typed `(pid M)`
 * inside the literal still updates bare-`pid` type variables before replacement and keeps the original literal type
 * when an un-rebound bare `pid` erasure remains so the call check rejects it), and gives an inline `lambda` argument
 * a provisional result variable (`xa-gtyp-lam-arg-provisional`); returns `(arg-types . dyn)`.
 */
export function xaGtypLitArgs(exprs: unknown, tas: unknown, tks: unknown, env: unknown, state: unknown, dyn: unknown, acc: unknown): unknown {
  if (((pairp(exprs) === null) || (tas === null) || (tks === null))) {
    return cons(xaAppendFast(reverse(acc), tas), dyn);
  } else {
    const fr = xaGtypLitFit(head(exprs), head(tas), head(tks), env, state, dyn);
    if (al_truthy(head(fr))) {
      const dyn1 = tail(fr);
      const dyn2 = (
        (al_truthy(al_vec_ref(state, 10n)) && al_truthy(xaGtypTypeHasTypedPidP(head(tas), head(dyn1))))
          ? (() => {
            const rb = xaGtypStrictPidRebindLoop([cons(head(tas), head(tks))], dyn1, 0n, null);
            if (al_truthy(head(rb))) {
              return tail(rb);
            } else {
              return dyn1;
            }
          })()
          : dyn1
      );
      const keepOrig = (
        al_truthy(al_vec_ref(state, 10n))
          ? xaGtypStrictPidBareErasureLoop([cons(head(tas), head(tks))], dyn2, 0n)
          : null
      );
      return xaGtypLitArgs(tail(exprs), tail(tas), tail(tks), env, state, dyn2, cons((al_truthy(keepOrig) ? head(tas) : head(tks)), acc));
    } else {
      const pr = xaGtypLamArgProvisional(head(exprs), head(tas), head(tks), dyn);
      return xaGtypLitArgs(tail(exprs), tail(tas), tail(tks), env, state, tail(pr), cons(head(pr), acc));
    }
  }
}

/**
 * Gives an inline `lambda` argument `e` without a declared return type, whose body's type is still unknown (`nil`),
 * a fresh result variable while it meets an expected function type `tk` of its arity: `xa-gtyp-refine-lambda-args`
 * re-checks that body against the expected result right after the call's arguments unify, so the provisional `nil`
 * must not absorb the expected result's variables into `any` (`xa-gtyp-absorb-unk-deep`) the way a function value
 * of unknown result type does. Returns `(type . dyn)`.
 */
export function xaGtypLamArgProvisional(e: unknown, ta: unknown, tk: unknown, dyn: unknown): unknown {
  const da = xaGtypDeref(ta, head(dyn));
  const dk = xaGtypUnwrapOpt(tk, head(dyn));
  if ((pairp(e) &&
    symbolp(head(e)) &&
    al_equal(al_str(head(e)), "lambda") &&
    pairp(tail(e)) &&
    pairp(tail(tail(e))) &&
    pairp(da) &&
    al_equal(head(da), "fn") &&
    (nth(2n, da) === null) &&
    pairp(dk) &&
    al_equal(head(dk), "fn") &&
    al_equal(xaListLen(nth(1n, e)), xaListLen(nth(1n, dk))) &&
    (nth(2n, xaParseLambdaHdr(tail(e))) === null))) {
    const gid = tail(dyn);
    return cons(xaGtypMkFn(nth(1n, da), ["uv", gid], xaGtypFnEff(da)), cons(head(dyn), (gid + 1n)));
  } else {
    return cons(ta, dyn);
  }
}

/**
 * Unifies builtin call arguments, skipping unconstrained actuals before consulting the signature table.
 * `symbol-to-string` also accepts the bool and nil singletons alongside symbols, and open unification
 * variables stay unbound against widening numeric supertypes (`int`/`num`) so they are not over-widened.
 */
export function xaGtypChkBiArgs(hn: unknown, argc: unknown, args: unknown, idx: unknown, state: unknown, dyn: unknown): unknown {
  if ((args === null)) {
    return dyn;
  } else {
    const ta = head(args);
    const tk = ((ta === null) ? null : xaGtypNormBase(xaTypBuiltinArgType(hn, argc, idx)));
    const da = ((tk === null) ? null : xaGtypDeref(ta, head(dyn)));
    if (((tk === null) ||
      ((al_equal(tk, "int") || al_equal(tk, "num")) && pairp(da) && al_equal(head(da), "uv")) ||
      (al_equal(hn, "symbol-to-string") &&
        al_equal(argc, 1n) &&
        (al_equal(da, "bool") || al_equal(da, "nil"))))) {
      return xaGtypChkBiArgs(hn, argc, tail(args), (idx + 1n), state, dyn);
    } else {
      const ur = xaGtypCompatOne(ta, tk, dyn);
      if (al_truthy(head(ur))) {
        return xaGtypChkBiArgs(hn, argc, tail(args), (idx + 1n), state, tail(ur));
      } else {
        throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to " + (hn + (" expected " + (xaGtypFmtEval(tk, head(dyn), null) + (", got " + xaGtypFmtEval(ta, head(dyn), null)))))))));
      }
    }
  }
}

/** Tests whether a dereferenced type term is any kind of list (`"list"`, `("g" "list" _)`, `("h" "list")`). */
export function xaGtypIsListLikeP(t0: unknown): unknown {
  return (
    al_equal(t0, "list") ||
    (
      pairp(t0) &&
      ((al_equal(head(t0), "g") || al_equal(head(t0), "h")) && al_equal(nth(1n, t0), "list"))
    )
  );
}

/** Tests whether a dereferenced type term is any kind of vector (`"vec"`, `("g" "vec"|"tuple" _)`, `("h" "vec" _)`). */
export function xaGtypIsVecLikeP(t0: unknown): unknown {
  return (
    al_equal(t0, "vec") ||
    (
      (pairp(t0) && (al_equal(head(t0), "h") && al_equal(nth(1n, t0), "vec"))) ||
      (
        pairp(t0) &&
        (al_equal(head(t0), "g") && (al_equal(nth(1n, t0), "vec") || al_equal(nth(1n, t0), "tuple")))
      )
    )
  );
}

/**
 * Joins a non-empty list of element types under `dyn`, promoting `nil` + `T` to `(? T)`, widening mixed
 * list-of-lists / vec-of-vecs to `"list"` / `"vec"`, keeping typed pids of differing protocols apart as their
 * closed union, and returning `"__het__"` on unrelated concrete conflicts. A kept element type has its bottom slots
 * filled from the other (`xa-gtyp-bot-keep`), and under `--strict-types` (`strict-p`) a typed pid joined with a bare
 * lifecycle-only `pid` keeps its protocol at top level and recursively across nested containers whichever comes first.
 */
export function xaGtypJoinListLoop(xs: unknown, acc: unknown, hasany: unknown, dyn: unknown, strictP: unknown): unknown {
  if ((xs === null)) {
    return cons((al_eq(hasany, sym("ea")) ? ["ea"] : (al_truthy(hasany) ? null : acc)), dyn);
  } else {
    const subst = head(dyn);
    const d1 = xaSymWidenDeep(xaGtypStripVecTp(xaGtypDerefRaw(acc, subst)));
    const d2 = xaSymWidenDeep(xaGtypStripVecTp(xaGtypDerefRaw(head(xs), subst)));
    if (al_equal(d2, "__err__")) {
      return xaGtypJoinListLoop(tail(xs), d1, hasany, dyn, strictP);
    } else if (al_equal(d1, "__err__")) {
      return xaGtypJoinListLoop(tail(xs), d2, hasany, dyn, strictP);
    } else if (al_truthy(xaGtypEaP(d2))) {
      return xaGtypJoinListLoop(tail(xs), d1, sym("ea"), dyn, strictP);
    } else if (al_truthy(xaGtypEaP(d1))) {
      return xaGtypJoinListLoop(tail(xs), d2, sym("ea"), dyn, strictP);
    } else if ((d2 === null)) {
      return xaGtypJoinListLoop(tail(xs), d1, (al_eq(hasany, sym("ea")) ? sym("ea") : true), dyn, strictP);
    } else if ((d1 === null)) {
      return xaGtypJoinListLoop(tail(xs), d2, (al_eq(hasany, sym("ea")) ? sym("ea") : true), dyn, strictP);
    } else if (al_truthy(xaGtypJaWashP(d1, d2, subst))) {
      const jr = xaGtypJoin2Strict(d1, d2, dyn, strictP);
      if (((head(jr) === null) || al_truthy(xaGtypJaP(head(jr))))) {
        return cons("__het__", tail(jr));
      } else {
        return xaGtypJoinListLoop(tail(xs), head(jr), hasany, tail(jr), strictP);
      }
    } else if ((al_truthy(xaGtypJaP(d1)) || al_truthy(xaGtypJaP(d2)))) {
      return xaGtypJoinListLoop(tail(xs), xaGtypMkJa([d1, d2]), hasany, dyn, strictP);
    } else if ((al_equal(d1, "nil") && al_equal(d2, "nil"))) {
      return xaGtypJoinListLoop(tail(xs), "nil", hasany, dyn, strictP);
    } else if (al_equal(d1, "nil")) {
      return xaGtypJoinListLoop(tail(xs), xaGtypMkOptK(d2, true), hasany, dyn, strictP);
    } else if (al_equal(d2, "nil")) {
      return xaGtypJoinListLoop(tail(xs), xaGtypMkOptK(d1, true), hasany, dyn, strictP);
    } else if ((((pairp(d1) && al_equal(head(d1), "uv")) || (pairp(d2) && al_equal(head(d2), "uv"))) &&
      (!(al_equal(d1, d2))))) {
      return xaGtypJoinListLoop(tail(xs), d1, (al_eq(hasany, sym("ea")) ? sym("ea") : true), dyn, strictP);
    } else if ((al_truthy(strictP) && al_truthy(xaGtypPidGradualPairP(d1, d2)))) {
      return xaGtypJoinListLoop(tail(xs), xaGtypPidStrictJoin(d1, d2), hasany, dyn, strictP);
    } else {
      const ur = xaGtypUnifyOne(d1, d2, dyn);
      if (al_truthy(head(ur))) {
        const mr = xaGtypStrictPidMerge2(d1, d2, d2, tail(ur), strictP);
        return xaGtypJoinListLoop(tail(xs), head(mr), hasany, tail(mr), strictP);
      } else {
        const ur2 = xaGtypUnifyOne(d2, d1, dyn);
        if (al_truthy(head(ur2))) {
          const mr = xaGtypStrictPidMerge2(d1, d2, d1, tail(ur2), strictP);
          return xaGtypJoinListLoop(tail(xs), head(mr), hasany, tail(mr), strictP);
        } else if ((al_truthy(strictP) &&
          al_truthy(xaGtypTypeHasTypedPidP(d1, subst)) &&
          al_truthy(xaGtypTypeHasTypedPidP(d2, subst)))) {
          const jr = xaGtypJoinEval(d1, d2, null, dyn, 0n, true);
          if (((!(head(jr) === null)) &&
            (!al_truthy(xaGtypJaP(head(jr)))) &&
            al_truthy(xaGtypTypeHasTypedPidP(head(jr), head(tail(jr)))))) {
            return xaGtypJoinListLoop(tail(xs), head(jr), hasany, tail(jr), strictP);
          } else if ((al_truthy(xaGtypIsListLikeP(d1)) && al_truthy(xaGtypIsListLikeP(d2)))) {
            return xaGtypJoinListLoop(tail(xs), "list", hasany, dyn, strictP);
          } else if ((al_truthy(xaGtypIsVecLikeP(d1)) && al_truthy(xaGtypIsVecLikeP(d2)))) {
            return xaGtypJoinListLoop(tail(xs), "vec", hasany, dyn, strictP);
          } else {
            return cons("__het__", dyn);
          }
        } else if ((al_truthy(xaGtypIsListLikeP(d1)) && al_truthy(xaGtypIsListLikeP(d2)))) {
          return xaGtypJoinListLoop(tail(xs), "list", hasany, dyn, strictP);
        } else if ((al_truthy(xaGtypIsVecLikeP(d1)) && al_truthy(xaGtypIsVecLikeP(d2)))) {
          return xaGtypJoinListLoop(tail(xs), "vec", hasany, dyn, strictP);
        } else if ((al_truthy(xaGtypTypedPidsP(d1)) && al_truthy(xaGtypTypedPidsP(d2)))) {
          return xaGtypJoinListLoop(tail(xs), xaGtypMkOrIn([d1, d2], subst), hasany, dyn, strictP);
        } else {
          return cons("__het__", dyn);
        }
      }
    }
  }
}

/**
 * Tests whether a dereferenced type is a typed pid `(pid M)`, a closed union of typed pids, or a nullable one
 * (a `nil` element joined first), so a container literal mixing protocols types its elements as their union
 * instead of the gradual heterogeneous `any`.
 */
export function xaGtypTypedPidsP(d: unknown): unknown {
  if (al_truthy(xaGtypOrP(d))) {
    return xaGtypTypedPidAllP(nth(1n, d));
  } else if ((pairp(d) && al_equal(head(d), "?") && pairp(tail(d)))) {
    return xaGtypTypedPidsP(nth(1n, d));
  } else {
    return (pairp(d) && (al_equal(head(d), "g") && al_equal(nth(1n, d), "pid")));
  }
}

/** Tests whether every closed-union member is a typed pid `(pid M)`. */
export function xaGtypTypedPidAllP(ms: unknown): unknown {
  if ((ms === null)) {
    return true;
  } else if ((pairp(head(ms)) && al_equal(head(head(ms)), "g") && al_equal(nth(1n, head(ms)), "pid"))) {
    return xaGtypTypedPidAllP(tail(ms));
  } else {
    return null;
  }
}

/**
 * Entry point joining element types of a container literal into a single element type, `nil`, or `"__het__"`;
 * `strict-p` is the module's `--strict-types` flag (see `xa-gtyp-join-list-loop`).
 */
export function xaGtypJoinList(xs: unknown, dyn: unknown, strictP: unknown): unknown {
  if ((xs === null)) {
    return cons(null, dyn);
  } else {
    const d0 = xaSymWidenDeep(xaGtypStripVecTp(xaGtypDerefRaw(head(xs), head(dyn))));
    return xaGtypJoinListKeepNeg(xs, xaGtypJoinListLoop(tail(xs), d0, (al_truthy(xaGtypEaP(d0)) ? sym("ea") : ((d0 === null) ? true : null)), dyn, strictP));
  }
}

/**
 * Join answer `jr` of the element types `xs`, made `"__het__"` when an element owes a negative effect obligation the
 * joined type no longer owes (an `any` sibling, or two list-like or vec-like elements widened to a bare container),
 * so the literal keeps each element's type (`xa-gtyp-mk-het-list` collects the obligation, a vector its slots).
 */
export function xaGtypJoinListKeepNeg(xs: unknown, jr: unknown): unknown {
  const r = head(jr);
  const subst = head(tail(jr));
  if ((al_equal(r, "__het__") ||
    al_equal(r, "__err__") ||
    al_truthy(xaGtypEffClaimNegP(r, subst)) ||
    (xaGtypAnyNegP(xs, subst) === null))) {
    return jr;
  } else {
    return cons("__het__", tail(jr));
  }
}

/**
 * Infers the container type of an untagged `(vec ...)` call from its element types (`("g" "vec" (T) arg_vals)`
 * or `("h" "vec" arg_vals)`), preserving per-slot literal types for fixed-arity `(tuple ...)` checking; `strict-p`
 * is the `--strict-types` flag of the element join.
 */
export function xaGtypEvalVecElems(arg_vals: unknown, dyn: unknown, strictP: unknown): unknown {
  if ((arg_vals === null)) {
    const gid = tail(dyn);
    return cons(["g", "vec", [["uv", gid]], sym("empty")], cons(head(dyn), (gid + 1n)));
  } else {
    const jr = xaGtypJoinList(arg_vals, dyn, strictP);
    const jt = head(jr);
    const dyn1 = tail(jr);
    if (al_equal(jt, "__het__")) {
      return cons(["h", "vec", arg_vals], dyn1);
    } else if (al_equal(jt, "__err__")) {
      const gid = tail(dyn1);
      return cons(["g", "vec", [["uv", gid]], arg_vals], cons(head(dyn1), (gid + 1n)));
    } else if ((jt === null)) {
      return cons(["g", "vec", [null], arg_vals], dyn1);
    } else {
      return cons(["g", "vec", [jt], arg_vals], dyn1);
    }
  }
}

/**
 * Replaces any unbound unification variables `("uv" ...)` left after constructor argument unification with
 * `nil` (`any`) while preserving phantom bottom `"__err__"` slots (e.g. `None`) and concrete types.
 */
export function xaGtypEraseUnboundUvs(uvs: unknown, subst: unknown, acc: unknown): unknown {
  if ((uvs === null)) {
    return reverse(acc);
  } else {
    const d = xaGtypDeref(head(uvs), subst);
    return xaGtypEraseUnboundUvs(tail(uvs), subst, cons(((pairp(d) && al_equal(head(d), "uv")) ? null : d), acc));
  }
}

/**
 * Checks element-wise whether a candidate `(vec tag ...)` argument type list statically satisfies expected
 * field types without throwing on mismatch; returns `(ok . updated-dyn)`.
 */
export function xaGtypVecFieldsFitLoop(vals: unknown, exps: unknown, dyn: unknown): unknown {
  if ((vals === null)) {
    return cons(true, dyn);
  } else {
    const subst = head(dyn);
    const da = xaGtypDeref(head(vals), subst);
    const dk = xaGtypDeref(head(exps), subst);
    if (((dk === null) || al_equal(dk, "bool"))) {
      return xaGtypVecFieldsFitLoop(tail(vals), tail(exps), dyn);
    } else if ((pairp(dk) && al_equal(head(dk), "uv"))) {
      if ((da === null)) {
        return xaGtypVecFieldsFitLoop(tail(vals), tail(exps), cons(xaGtypAbsorbUnkDeep(dk, subst), tail(dyn)));
      } else {
        const ur = xaGtypUnifyOne(da, dk, dyn);
        if (al_truthy(head(ur))) {
          return xaGtypVecFieldsFitLoop(tail(vals), tail(exps), tail(ur));
        } else {
          return cons(null, dyn);
        }
      }
    } else if (((da === null) || al_equal(da, "__err__"))) {
      return cons(null, dyn);
    } else if ((stringp(dk) && stringp(da) && (!(al_equal(dk, da))))) {
      return cons(null, dyn);
    } else {
      const ur = xaGtypCompatOne(da, dk, dyn);
      if (al_truthy(head(ur))) {
        return xaGtypVecFieldsFitLoop(tail(vals), tail(exps), tail(ur));
      } else {
        return cons(null, dyn);
      }
    }
  }
}

/** Verifies length parity and element-wise static type fit for a candidate struct/ADT `(vec ...)` call. */
export function xaGtypVecFieldsFitP(vals: unknown, exps: unknown, dyn: unknown): unknown {
  if ((!(al_equal(xaListLen(vals), xaListLen(exps))))) {
    return cons(null, dyn);
  } else {
    return xaGtypVecFieldsFitLoop(vals, exps, dyn);
  }
}

/**
 * Infers struct/ADT/`pvec` types for `(vec tag ...)` and raw struct constructors only when arity, layout,
 * and every element statically fit declared field types; otherwise infers untagged vector element types.
 */
export function xaGtypEvalVec(hn: unknown, args_orig: unknown, arg_vals: unknown, state: unknown, dyn: unknown): unknown {
  const st0 = al_vec_ref(state, 3n);
  const fb = (al_equal(hn, "vec") ? "vec" : null);
  if ((pairp(args_orig) &&
    pairp(head(args_orig)) &&
    symbolp(head(head(args_orig))) &&
    al_equal(al_str(head(head(args_orig))), "quote") &&
    pairp(tail(head(args_orig))) &&
    (tail(tail(head(args_orig))) === null) &&
    symbolp(nth(1n, head(args_orig))))) {
    const qs = stringDowncase(al_str(nth(1n, head(args_orig))));
    if ((al_equal(qs, "__pvec") && al_equal(hn, "vec") && al_equal(xaListLen(args_orig), 5n))) {
      return cons("pvec", dyn);
    } else if (((al_len(qs) >= 10n) && al_equal(al_sub(qs, 0n, 9n), "__struct_"))) {
      const sname = al_sub(qs, 9n, al_len(qs));
      const st = ("struct:" + sname);
      const rec = xaSbGetVal(st, st0);
      const tm = xaSbGetVal((" ?typmeta:" + sname), st0);
      if (((rec === null) || (head(rec) < 0n) || (tm === null))) {
        if (al_equal(hn, "vec")) {
          return xaGtypEvalVecElems(arg_vals, dyn, al_vec_ref(state, 10n));
        } else {
          return cons(null, dyn);
        }
      } else {
        const nt = nth(0n, tm);
        const isgen = al_bool((nt > 0n));
        const israwf64 = ((isgen === null) ? xaTypAllF64FieldsP(tail(rec)) : null);
        const israwi64 = ((israwf64 === null) ? ((isgen === null) ? xaTypAllI64FieldsP(tail(rec)) : null) : null);
        const repok = (al_equal(hn, "vec") ? (al_bool((israwf64 === null)) && al_bool((israwi64 === null))) : (al_equal(hn, "__xa_raw_f64_struct") ? israwf64 : israwi64));
        if ((repok === null)) {
          if (al_equal(hn, "vec")) {
            return xaGtypEvalVecElems(arg_vals, dyn, al_vec_ref(state, 10n));
          } else {
            return cons(null, dyn);
          }
        } else if ((isgen === null)) {
          const exps = xaGtypRawList(nth(2n, tm), null, st0, null);
          const fit = xaGtypVecFieldsFitP(tail(arg_vals), exps, dyn);
          if (al_truthy(head(fit))) {
            return cons(st, tail(fit));
          } else if (al_equal(hn, "vec")) {
            return xaGtypEvalVecElems(arg_vals, dyn, al_vec_ref(state, 10n));
          } else {
            return cons(null, dyn);
          }
        } else {
          const tps = nth(1n, tm);
          const fr = xaGtypFreshFromList(tps, null, tail(dyn));
          const tmap1 = head(fr);
          const dyn1 = cons(head(dyn), tail(fr));
          const uvs = xaGtypUvsFromTmap(tps, xaGtypVariantTmap(tps, nth(2n, tm), tmap1), null);
          const exps = xaGtypRawList(nth(2n, tm), tmap1, st0, null);
          const fit0 = xaGtypVecFieldsFitP(tail(arg_vals), exps, dyn1);
          const fit = (
            (al_truthy(head(fit0)) &&
              al_truthy(al_vec_ref(state, 10n)) &&
              al_truthy(xaGtypAnyTypedPidP(tail(arg_vals), head(tail(fit0)))))
              ? (() => {
                const rb = xaGtypStrictPidRebindLoop(
                  reverse(xaGtypPushPairs(tail(arg_vals), exps, null)),
                  tail(fit0),
                  0n,
                  null
                );
                if (al_truthy(head(rb))) {
                  return xaGtypVecFieldsFitP(tail(arg_vals), exps, tail(rb));
                } else {
                  return fit0;
                }
              })()
              : fit0
          );
          if (al_truthy(head(fit))) {
            const dyn2 = tail(fit);
            const euvs = xaGtypEraseUnboundUvs(uvs, head(dyn2), null);
            return cons(xaGtypResolveEval(["g", sname, euvs], head(dyn2), null), dyn2);
          } else if (al_equal(hn, "vec")) {
            return xaGtypEvalVecElems(arg_vals, dyn, al_vec_ref(state, 10n));
          } else {
            return cons(null, dyn);
          }
        }
      }
    } else {
      if (al_equal(hn, "vec")) {
        return xaGtypEvalVecElems(arg_vals, dyn, al_vec_ref(state, 10n));
      } else {
        return cons(null, dyn);
      }
    }
  } else if ((al_equal(hn, "vec") && pairp(args_orig) && numberp(head(args_orig)))) {
    const tagk = head(args_orig);
    const dstr = xaSbGetVal(("datatag:" + al_str(tagk)), st0);
    if ((dstr === null)) {
      return xaGtypEvalVecElems(arg_vals, dyn, al_vec_ref(state, 10n));
    } else {
      const tname = al_sub(dstr, 7n, al_len(dstr));
      const dhit = xaSbGetVal(("data:" + tname), st0);
      const tm = xaSbGetVal((" ?typmeta:" + tname), st0);
      if (((dhit === null) || (tm === null))) {
        return xaGtypEvalVecElems(arg_vals, dyn, al_vec_ref(state, 10n));
      } else {
        const base = head(dhit);
        const vmeta = nth(1n, dhit);
        const idx = (tagk - base);
        const rawvars = nth(2n, tm);
        if (((idx < 0n) || (idx >= xaListLen(vmeta)) || (idx >= xaListLen(rawvars)))) {
          return xaGtypEvalVecElems(arg_vals, dyn, al_vec_ref(state, 10n));
        } else {
          const nt = nth(0n, tm);
          if ((nt <= 0n)) {
            const exps = xaGtypRawList(tail(nth(idx, rawvars)), null, st0, null);
            const fit = xaGtypVecFieldsFitP(tail(arg_vals), exps, dyn);
            if (al_truthy(head(fit))) {
              return cons(dstr, tail(fit));
            } else {
              return xaGtypEvalVecElems(arg_vals, dyn, al_vec_ref(state, 10n));
            }
          } else {
            const tps = nth(1n, tm);
            const fr = xaGtypFreshFromList(tps, null, tail(dyn));
            const tmap1 = head(fr);
            const dyn1 = cons(head(dyn), tail(fr));
            const fields = tail(nth(idx, rawvars));
            const uvs = xaGtypUvsFromTmap(tps, xaGtypVariantTmap(tps, fields, tmap1), null);
            const exps = xaGtypRawList(fields, tmap1, st0, null);
            const fit0 = xaGtypVecFieldsFitP(tail(arg_vals), exps, dyn1);
            const fit = (
              (al_truthy(head(fit0)) &&
                al_truthy(al_vec_ref(state, 10n)) &&
                al_truthy(xaGtypAnyTypedPidP(tail(arg_vals), head(tail(fit0)))))
                ? (() => {
                  const rb = xaGtypStrictPidRebindLoop(
                    reverse(xaGtypPushPairs(tail(arg_vals), exps, null)),
                    tail(fit0),
                    0n,
                    null
                  );
                  if (al_truthy(head(rb))) {
                    return xaGtypVecFieldsFitP(tail(arg_vals), exps, tail(rb));
                  } else {
                    return fit0;
                  }
                })()
                : fit0
            );
            if (al_truthy(head(fit))) {
              const dyn2 = tail(fit);
              const euvs = xaGtypEraseUnboundUvs(uvs, head(dyn2), null);
              return cons(xaGtypResolveEval(["g", tname, euvs], head(dyn2), null), dyn2);
            } else {
              return xaGtypEvalVecElems(arg_vals, dyn, al_vec_ref(state, 10n));
            }
          }
        }
      }
    }
  } else {
    if (al_equal(hn, "vec")) {
      return xaGtypEvalVecElems(arg_vals, dyn, al_vec_ref(state, 10n));
    } else {
      return cons(fb, dyn);
    }
  }
}

/**
 * Returns the element type (`"i64"` or `"f64"`) for `at`/`vec-ref` on primitive indexable types
 * (`str`, `slice`, and packed typed vectors), `("ja" slots)` for dynamic reads of heterogeneous vector literals,
 * or `nil` otherwise.
 */
export function xaGtypEvalVecrefPrim(t0: unknown, dyn: unknown): unknown {
  if ((stringp(t0) &&
    (al_equal(t0, "str") ||
      al_equal(t0, "slice") ||
      al_equal(t0, "i64-vec") ||
      al_equal(t0, "i32-vec") ||
      al_equal(t0, "u8-vec")))) {
    return cons("i64", dyn);
  } else if ((al_equal(t0, "f64-vec") || al_equal(t0, "f32-vec"))) {
    return cons("f64", dyn);
  } else if ((pairp(t0) &&
    al_equal(head(t0), "h") &&
    al_equal(nth(1n, t0), "vec") &&
    pairp(xaNthSafe(2n, t0)))) {
    return cons(xaGtypMkJa(xaGtypResolveList(nth(2n, t0), head(dyn), null)), dyn);
  } else {
    return cons(null, dyn);
  }
}

/**
 * Merges one key or value slot `t0` into an inferred map builder slot `m0`, preserving join-synthesized `"ja"`
 * provenance on an empty builder's open variable and closing any `"ja"`-vs-negative-obligation slot via join.
 */
// local
function xaGtypPutInferredSlot(t0: unknown, m0: unknown, dyn: unknown, strictP: unknown): unknown {
  const subst = head(dyn);
  const dm = xaGtypDerefRaw(m0, subst);
  if (al_equal(m0, "__het__")) {
    return cons("__het__", dyn);
  } else if ((al_truthy(xaGtypOpenUvP(dm)) && (al_truthy(xaGtypJaP(t0)) || al_truthy(xaGtypEaP(t0))))) {
    return cons(t0, cons(xaAvlPut(xaGtypUvKey(nth(1n, dm)), t0, subst), tail(dyn)));
  } else if (al_truthy(xaGtypJaWashP(t0, m0, subst))) {
    const jr = xaGtypJoin2Strict(t0, m0, dyn, true);
    if (((head(jr) === null) || al_truthy(xaGtypJaP(head(jr))))) {
      return cons("__het__", tail(jr));
    } else {
      return jr;
    }
  } else {
    const ur = xaGtypUnifyOne(t0, m0, dyn);
    if (al_truthy(head(ur))) {
      return xaGtypStrictPidMerge2(t0, m0, m0, tail(ur), strictP);
    } else {
      const jr = xaGtypJoin2Strict(t0, m0, dyn, true);
      if (((head(jr) === null) || al_truthy(xaGtypJaP(head(jr))))) {
        return cons("__het__", tail(jr));
      } else {
        return jr;
      }
    }
  }
}

/**
 * Widens an inferred map-literal builder `("m" "map" (K V))` on `put`/`map-put`, promoting `nil` + `T` to `(? T)`,
 * preserving typed `(pid M)` protocols recursively under `--strict-types` (`strict-p`), and marking concrete
 * mismatches as `"__het__"` so heterogeneous option maps remain valid as `map` / `(map K any)`.
 */
export function xaGtypPutInferredMap(margs: unknown, tk0: unknown, tv0: unknown, dyn: unknown, strictP: unknown): unknown {
  const tk = xaSymWidenDeep(xaGtypDerefRaw(tk0, head(dyn)));
  const tv = xaSymWidenDeep(xaGtypDerefRaw(tv0, head(dyn)));
  const rk = xaGtypPutInferredSlot(tk, nth(0n, margs), dyn, strictP);
  const nk = head(rk);
  const dyn1 = tail(rk);
  const rv = xaGtypPutInferredSlot(tv, nth(1n, margs), dyn1, strictP);
  const nv = head(rv);
  const dyn2 = tail(rv);
  return cons(xaGtypResolveEval(["m", "map", [nk, nv]], head(dyn2), null), dyn2);
}

/** Tests whether a dereferenced type term is bare `"pvec"` or parameterized `("g" "pvec" ...)`. */
export function xaGtypIsPvecTypeP(t0: unknown): unknown {
  return (
    al_equal(t0, "pvec") ||
    (pairp(t0) && (al_equal(head(t0), "g") && al_equal(nth(1n, t0), "pvec")))
  );
}

/** Tests whether a base type string names a packed flat vector (`i64-vec`, `f64-vec`, `f32-vec`, `i32-vec`, `u8-vec`). */
export function xaGtypPackedVecStrP(t0: unknown): unknown {
  return (stringp(t0) ? xaStrIn(t0, "i64-vec", "f64-vec", "f32-vec", "i32-vec", "u8-vec") : null);
}

/** Tests whether a base type string names a non-container scalar type rejected by `vec-set`/`put`. */
export function xaGtypScalarStrP(t0: unknown): unknown {
  return (
    stringp(t0)
      ? al_or(
        xaSymLitP(t0),
        () => xaStrIn(
          t0,
          "i64",
          "f64",
          "bool",
          "str",
          "sym",
          "slice",
          "strbuf",
          "ext-bytes",
          "mut-bytes",
          "pid",
          "fn",
          "future",
          "nil"
        )
      )
      : null
  );
}

/**
 * Length of a literal list argument (`(list e ...)`, `'(e ...)`, `nil`) written at a call site, or `nil`
 * when the argument is anything else or `list` is shadowed by a local or user definition.
 */
export function xaGtypLitListLen(x: unknown, env: unknown, state: unknown): unknown {
  if ((x === null)) {
    return 0n;
  } else if (al_equal(x, [sym("quote"), null])) {
    return 0n;
  } else if ((pairp(x) === null)) {
    return null;
  } else if ((symbolp(head(x)) && al_equal(al_str(head(x)), "quote") && al_equal(xaListLen(tail(x)), 1n))) {
    const q = nth(1n, x);
    if ((pairp(q) && al_truthy(xaProperListP(q)))) {
      return xaListLen(q);
    } else {
      return null;
    }
  } else if ((symbolp(head(x)) &&
    al_truthy(xaProperListP(x)) &&
    al_equal(xaBiName(al_str(head(x))), "list") &&
    al_truthy(xaGtypUnshadowedBiP(al_str(head(x)), env, state)))) {
    return xaListLen(tail(x));
  } else {
    return null;
  }
}

/**
 * Explicit-stack test for effect information anywhere inside an instantiated type term: a function type
 * carrying a non-empty effect annotation, or a bare effect argument. Only such a slot needs the precise
 * closed union below; every other slot keeps the gradual `any` the checker already produced, so inference
 * elsewhere is untouched.
 */
export function xaGtypTypeHasEffP(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const t0 = head(stk);
    const rem = tail(stk);
    if ((pairp(t0) === null)) {
      return xaGtypTypeHasEffP(rem);
    } else if (al_equal(head(t0), "eff")) {
      return true;
    } else if ((al_equal(head(t0), "fn") && al_truthy(xaGtypEffNonemptyP(xaGtypFnEff(t0))))) {
      return true;
    } else {
      return xaGtypTypeHasEffP(cons(head(t0), cons(tail(t0), rem)));
    }
  }
}

/**
 * Reports whether a parsed `("eff" mask evars)` record constrains anything at all (a capability bit or an
 * effect variable); `!pure` and a missing annotation both constrain nothing.
 */
export function xaGtypEffNonemptyP(ef: unknown): unknown {
  return (pairp(ef) && (al_bool((!(al_equal(nth(1n, ef), 0n)))) || pairp(nth(2n, ef))));
}

/**
 * Slot-`idx` raw field type of every ADT variant, instantiated under `tmap`; `nil` when any variant lacks
 * that slot, because then the read says nothing at all about the value.
 */
export function xaGtypAdtSlotTypes(vars: unknown, idx: unknown, tmap: unknown, st0: unknown, acc: unknown): unknown {
  if ((vars === null)) {
    return reverse(acc);
  } else if ((pairp(head(vars)) === null)) {
    return null;
  } else if ((xaListLen(tail(head(vars))) < idx)) {
    return null;
  } else {
    return xaGtypAdtSlotTypes(tail(vars), idx, tmap, st0, cons(xaGtypRawEval(nth((idx - 1n), tail(head(vars))), tmap, st0, null), acc));
  }
}

/**
 * Type of `(at adt idx)` when the variant is not statically known: the closed union of that slot across
 * every variant, so a callback read out of an effect-parameterized ADT keeps its effect instead of
 * decaying to gradual `any` and smuggling the capability past the checker. Slots that carry no effect at
 * all stay `any`, exactly as before, because `match` already refines them far more precisely.
 */
export function xaGtypAdtSlotType(vars: unknown, idx: unknown, tmap: unknown, st0: unknown): unknown {
  const ts = xaGtypAdtSlotTypes(vars, idx, tmap, st0, null);
  if (((ts === null) || (xaGtypTypeHasEffP(ts) === null))) {
    return null;
  } else {
    return xaGtypMkOr(ts);
  }
}

/**
 * Tests whether a dereferenced type can never hold a flat vector, tuple, struct or ADT value (the only values the
 * runtime `vec-len` accepts), so the call is rejected statically; unknown and rigid types stay gradual.
 */
export function xaGtypNonvecKnownP(t0: unknown): unknown {
  if (stringp(t0)) {
    return al_bool((!(al_equal(t0, "vec") ||
      al_equal(t0, "__err__") ||
      al_equal(t0, "__het__") ||
      al_truthy(xaTypIsStructP(t0)))));
  } else if ((pairp(t0) && al_equal(head(t0), "fn"))) {
    return true;
  } else if ((pairp(t0) && (al_equal(head(t0), "g") || al_equal(head(t0), "m")))) {
    return xaStrIn(nth(1n, t0), "list", "pair", "map", "pvec", "future", "pid");
  } else if ((pairp(t0) && al_equal(head(t0), "h"))) {
    return al_bool((!(al_equal(nth(1n, t0), "vec"))));
  } else if (al_truthy(xaGtypVnP(t0))) {
    return al_bool((!(al_equal(nth(1n, t0), "vec"))));
  } else {
    return null;
  }
}

/**
 * Tests whether a dereferenced type (or a nullable type's payload) is a scalar, function, future or pid, or a closed
 * union with such a member, which the runtime `len` may reject; strings, slices, lists, maps, vectors and packed
 * vectors stay legal.
 */
export function xaGtypNolenKnownP(t0: unknown): unknown {
  if ((pairp(t0) && al_equal(head(t0), "?"))) {
    return xaGtypNolenKnownP(nth(1n, t0));
  } else if (stringp(t0)) {
    return xaStrIn(t0, "i64", "f64", "bool", "sym", "strbuf", "ext-bytes", "mut-bytes", "pid", "fn", "future");
  } else if ((pairp(t0) && al_equal(head(t0), "fn"))) {
    return true;
  } else if ((pairp(t0) && (al_equal(head(t0), "g") || al_equal(head(t0), "m")))) {
    return xaStrIn(nth(1n, t0), "future", "pid");
  } else if (al_truthy(xaGtypOrP(t0))) {
    return xaGtypOrNonLenP(nth(1n, t0));
  } else {
    return null;
  }
}

/**
 * Tests whether a dereferenced type is a scalar, function, future, pid or map, or a closed union with a member the
 * runtime `at` never indexes (see `xa-gtyp-or-non-idx-p`); strings, slices, lists, pairs, vectors and packed
 * vectors stay legal.
 */
export function xaGtypNoidxKnownP(t0: unknown): unknown {
  if (stringp(t0)) {
    return xaStrIn(
      t0,
      "i64",
      "f64",
      "bool",
      "sym",
      "strbuf",
      "ext-bytes",
      "mut-bytes",
      "pid",
      "fn",
      "future",
      "map"
    );
  } else if ((pairp(t0) && al_equal(head(t0), "fn"))) {
    return true;
  } else if ((pairp(t0) && (al_equal(head(t0), "g") || al_equal(head(t0), "m")))) {
    return xaStrIn(nth(1n, t0), "map", "future", "pid");
  } else if (al_truthy(xaGtypOrP(t0))) {
    return xaGtypOrNonIdxP(nth(1n, t0));
  } else {
    return null;
  }
}

/**
 * Tests whether the module runs full generic checking (`--strict-types` or any parameterized annotation), where a
 * builtin argument of a statically known wrong kind is rejected instead of left to the runtime check; untyped
 * modules stay gradual even when inference derives a precise type.
 */
export function xaGtypGenCtxP(state: unknown): unknown {
  return al_bool((!(xaSbHasP(" ?has_gen", al_vec_ref(state, 3n)) === null)));
}

/**
 * Infers element/field types of `vec-ref`/`at`, handling `(tuple T1 ... TN)` constant-index bounds and slot types,
 * rejecting nullable `(? T)` and `pvec` (and non-vec targets on `vec-ref`), plus structs/ADTs/containers.
 */
export function xaGtypEvalVecref(hn: unknown, args_orig: unknown, arg_vals: unknown, env: unknown, state: unknown, dyn: unknown): unknown {
  const st0 = al_vec_ref(state, 3n);
  const arg0 = head(args_orig);
  const idx = nth(1n, args_orig);
  const t0 = xaGtypDeref(head(arg_vals), head(dyn));
  const _dop = xaTrdynOpaqueChk(hn, t0, state);
  if (al_equal(t0, "__err__")) {
    return cons("__err__", dyn);
  } else if (al_truthy(xaGtypIsPvecTypeP(t0))) {
    throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to " + (hn + (" does not support pvec (use pvec-ref), got " + xaGtypFmtEval(t0, head(dyn), null)))))));
  } else if ((pairp(t0) && al_equal(head(t0), "?"))) {
    throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to " + (hn + (" expected non-nullable container, got " + xaGtypFmtEval(t0, head(dyn), null)))))));
  } else if (al_truthy(xaGtypVnP(t0))) {
    if ((al_equal(hn, "vec-ref") && (al_equal(nth(1n, t0), "vec") === null))) {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to vec-ref expected vec, got " + xaGtypFmtEval(t0, head(dyn), null)))));
    } else {
      const dyn1 = xaGtypChkArgPairs(hn, [nth(1n, arg_vals)], ["i64"], state, dyn);
      const _b = xaGtypChkVecnIdx(hn, (al_truthy(xaGtypVnInferredP(t0)) ? null : idx), nth(3n, t0), state);
      return cons(xaGtypResolveEval(nth(2n, t0), head(dyn1), null), dyn1);
    }
  } else if ((pairp(t0) && al_equal(head(t0), "g") && al_equal(nth(1n, t0), "tuple"))) {
    return xaGtypEvalVecrefTuple(hn, idx, nth(2n, t0), arg_vals, state, dyn);
  } else if ((pairp(t0) &&
    al_equal(head(t0), "g") &&
    al_equal(xaListLen(nth(2n, t0)), 1n) &&
    al_equal(nth(1n, t0), "vec"))) {
    const dyn1 = xaGtypChkArgPairs(hn, [nth(1n, arg_vals)], ["i64"], state, dyn);
    return cons(xaGtypResolveEval(head(nth(2n, t0)), head(dyn1), null), dyn1);
  } else if ((pairp(t0) &&
    al_equal(head(t0), "g") &&
    al_equal(xaListLen(nth(2n, t0)), 1n) &&
    al_equal(nth(1n, t0), "list"))) {
    if (al_equal(hn, "at")) {
      const dyn1 = xaGtypChkArgPairs(hn, [nth(1n, arg_vals)], ["i64"], state, dyn);
      return cons(xaGtypResolveEval(head(nth(2n, t0)), head(dyn1), null), dyn1);
    } else {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to vec-ref expected vec, got " + xaGtypFmtEval(t0, head(dyn), null)))));
    }
  } else if ((pairp(t0) && al_equal(head(t0), "h"))) {
    if ((al_equal(nth(1n, t0), "vec") || (al_equal(hn, "at") && al_equal(nth(1n, t0), "list")))) {
      const dyn1 = xaGtypChkArgPairs(hn, [nth(1n, arg_vals)], ["i64"], state, dyn);
      const lits = xaNthSafe(2n, t0);
      return xaGtypVecrefNegChk(
        hn,
        t0,
        idx,
        state,
        (
          (al_equal(nth(1n, t0), "vec") && pairp(lits) && numberp(idx) && (!f64p(idx)))
            ? (() => {
              const n = xaListLen(lits);
              const ridx = ((idx < 0n) ? (n + idx) : idx);
              if (((ridx >= 0n) && (ridx < n))) {
                return cons(xaGtypResolveEval(nth(ridx, lits), head(dyn1), null), dyn1);
              } else {
                return cons(null, dyn1);
              }
            })()
            : xaGtypVecrefHetDyn(lits, state, dyn1)
        )
      );
    } else {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to " + (hn + (" expected vec, got " + xaGtypFmtEval(t0, head(dyn), null)))))));
    }
  } else if ((al_equal(hn, "at") && al_equal(t0, "nil"))) {
    const dyn1 = xaGtypChkArgPairs(hn, [nth(1n, arg_vals)], ["i64"], state, dyn);
    return cons("nil", dyn1);
  } else if (al_equal(t0, "vec")) {
    const dyn1 = xaGtypChkArgPairs(hn, [nth(1n, arg_vals)], ["i64"], state, dyn);
    return xaGtypVecrefNegChk(hn, t0, idx, state, cons(null, dyn1));
  } else if (al_truthy(xaGtypVecTpP(t0))) {
    const dyn1 = xaGtypChkArgPairs(hn, [nth(1n, arg_vals)], ["i64"], state, dyn);
    return xaGtypVecrefNegChk(
      hn,
      t0,
      idx,
      state,
      cons((al_truthy(al_vec_ref(state, 10n)) ? xaGtypTpElem(t0, "#e") : null), dyn1)
    );
  } else if ((stringp(xaGtypTpRefKind(t0)) && al_truthy(xaTypIsStructP(xaGtypTpRefKind(t0))))) {
    const dyn1 = xaGtypChkArgPairs(hn, [nth(1n, arg_vals)], ["i64"], state, dyn);
    const rk = xaGtypTpRefKind(t0);
    if ((numberp(idx) && (idx >= 1n))) {
      const tm = xaSbGetVal((" ?typmeta:" + al_sub(rk, 7n, al_len(rk))), st0);
      if (((!(tm === null)) && (nth(3n, tm) === null) && (idx <= xaListLen(nth(2n, tm))))) {
        return cons(xaGtypRawEval(nth((idx - 1n), nth(2n, tm)), xaGtypTmOwnTmap(tm), st0, null), dyn1);
      } else {
        return cons(xaGtypNormBase(xaTypStField(rk, idx, st0)), dyn1);
      }
    } else {
      return xaGtypVecrefNegChk(
        hn,
        t0,
        idx,
        state,
        cons((al_truthy(al_vec_ref(state, 10n)) ? xaGtypTpElem(t0, "#e") : null), dyn1)
      );
    }
  } else if ((al_equal(hn, "at") && al_equal(xaGtypTpRefKind(t0), "pair"))) {
    const dyn1 = xaGtypChkArgPairs(hn, [nth(1n, arg_vals)], ["i64"], state, dyn);
    return xaGtypVecrefNegChk(
      hn,
      t0,
      idx,
      state,
      cons((al_truthy(al_vec_ref(state, 10n)) ? xaGtypTpElem(t0, "#e") : null), dyn1)
    );
  } else if ((al_equal(hn, "at") &&
    al_truthy(xaStrIn(
      xaGtypTpRefKind(t0),
      "nil",
      "str",
      "slice",
      "i64-vec",
      "f64-vec",
      "f32-vec",
      "i32-vec",
      "u8-vec"
    )))) {
    const dyn1 = xaGtypChkArgPairs(hn, [nth(1n, arg_vals)], ["i64"], state, dyn);
    const rk = xaGtypTpRefKind(t0);
    if (al_equal(rk, "nil")) {
      return cons("nil", dyn1);
    } else {
      return xaGtypEvalVecrefPrim(rk, dyn1);
    }
  } else if ((pairp(t0) && al_equal(head(t0), "tp"))) {
    throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to " + (hn + ((al_equal(hn, "at") ? " expected indexable, got " : " expected vec, got ") + xaGtypFmtEval(t0, head(dyn), null)))))));
  } else if ((al_equal(hn, "at") &&
    ((pairp(t0) && al_equal(head(t0), "fn")) ||
      al_truthy(xaGtypNoLenP(t0)) ||
      (al_truthy(xaGtypOrP(t0)) && al_truthy(xaGtypOrNonLenP(nth(1n, t0)))) ||
      (al_truthy(xaGtypNoidxKnownP(t0)) && al_truthy(xaGtypGenCtxP(state)))))) {
    throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to at expected str, list, vec, typed vec, or slice, got " + xaGtypFmtEval(t0, head(dyn), null)))));
  } else if ((al_equal(hn, "vec-ref") &&
    ((pairp(t0) && al_equal(head(t0), "fn")) ||
      (pairp(t0) &&
        (al_equal(head(t0), "g") || al_equal(head(t0), "m")) &&
        al_truthy(xaStrIn(nth(1n, t0), "map", "pair", "future", "pid"))) ||
      (al_truthy(xaGtypOrP(t0)) && al_truthy(xaGtypOrNonVecP(nth(1n, t0)))) ||
      (stringp(t0) && (!al_truthy(xaTypIsStructP(t0))))))) {
    throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to vec-ref expected vec, got " + xaGtypFmtEval(t0, head(dyn), null)))));
  } else if ((numberp(idx) && (idx >= 1n))) {
    return xaGtypEvalVecrefSlot(hn, arg0, idx, t0, args_orig, arg_vals, env, st0, state, dyn);
  } else {
    const dyn1 = xaGtypChkArgPairs(hn, [nth(1n, arg_vals)], ["i64"], state, dyn);
    if (al_truthy(xaGtypOrP(t0))) {
      return xaGtypEvalVecrefOr(hn, nth(1n, t0), t0, idx, args_orig, arg_vals, env, state, dyn1);
    } else {
      return xaGtypVecrefNomDyn(hn, t0, idx, state, dyn1);
    }
  }
}

/**
 * Preserves a nominal struct only for a literal, in-bounds data slot and a value compatible with its field.
 * `vec any` carries no nominal type or field information, including for ADTs whose variant is unknown, and is also
 * the result when the field's type has a bottom slot (a phantom type argument) the stored value may fill.
 */
export function xaGtypEvalVecsetStruct(hn: unknown, tp: unknown, name: unknown, targs: unknown, idx: unknown, tidx: unknown, tval: unknown, state: unknown, dyn: unknown): unknown {
  const st0 = al_vec_ref(state, 3n);
  const tm = xaSbGetVal((" ?typmeta:" + name), st0);
  const _seal = ((tm === null) ? true : xaRefVecsetSeal(hn, name));
  const dyn1 = xaGtypChkArgPairs(hn, [tidx], ["i64"], state, dyn);
  const wide = ["g", "vec", [null]];
  if (((!(tm === null)) &&
    (nth(3n, tm) === null) &&
    numberp(idx) &&
    al_truthy(xaFixnumFits(idx)) &&
    (idx >= 1n) &&
    (idx <= xaListLen(nth(2n, tm))))) {
    const tmap = xaGtypBindTmap(nth(1n, tm), targs, null);
    const expf = xaGtypRawEval(nth((idx - 1n), nth(2n, tm)), tmap, st0, null);
    if (((!(xaGtypDeref(expf, head(dyn1)) === null)) && (xaGtypDeref(tval, head(dyn1)) === null))) {
      return cons(wide, dyn1);
    } else {
      const dyn2 = xaGtypChkArgPairs(hn, [tval], [expf], state, dyn1);
      return cons(
        (al_truthy(xaGtypHasBotP(expf, head(dyn2))) ? wide : xaGtypResolveEval(tp, head(dyn2), null)),
        dyn2
      );
    }
  } else {
    return cons(wide, dyn1);
  }
}

/**
 * Explicit-stack strict-fit check for variable-index tuple updates: ensures `tval` does not rely on gradual `any` or
 * unparameterized container wildcards (`vec`, `list`, `fn`, `(vec any)`, etc.) to satisfy a more specific slot type.
 */
export function xaGtypSlotStrictFitP(stk: unknown, subst: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const pr = head(stk);
    const rem = tail(stk);
    const a = xaGtypDeref(head(pr), subst);
    const b = xaGtypDeref(tail(pr), subst);
    if (((b === null) || al_equal(b, "__err__") || al_equal(a, "__err__"))) {
      return xaGtypSlotStrictFitP(rem, subst);
    } else if ((a === null)) {
      return null;
    } else if ((pairp(a) && al_equal(head(a), "uv"))) {
      return xaGtypSlotStrictFitP(rem, subst);
    } else if ((pairp(b) && al_equal(head(b), "uv"))) {
      return xaGtypSlotStrictFitP(rem, subst);
    } else if ((pairp(a) && al_equal(head(a), "u"))) {
      return xaGtypSlotStrictFitP(cons(cons(nth(1n, a), b), cons(cons(nth(2n, a), b), rem)), subst);
    } else if ((pairp(b) && al_equal(head(b), "u"))) {
      return xaGtypSlotStrictFitP(cons(cons(a, nth(1n, b)), cons(cons(a, nth(2n, b)), rem)), subst);
    } else if ((pairp(b) && al_equal(head(b), "?"))) {
      if (al_equal(a, "nil")) {
        return xaGtypSlotStrictFitP(rem, subst);
      } else if ((pairp(a) && al_equal(head(a), "?"))) {
        return xaGtypSlotStrictFitP(cons(cons(nth(1n, a), nth(1n, b)), rem), subst);
      } else {
        return xaGtypSlotStrictFitP(cons(cons(a, nth(1n, b)), rem), subst);
      }
    } else if ((pairp(a) && al_equal(head(a), "?"))) {
      return null;
    } else if ((stringp(a) &&
      pairp(b) &&
      (al_equal(head(b), "g") || al_equal(head(b), "m") || al_equal(head(b), "fn")))) {
      if ((al_equal(a, "nil") && al_equal(head(b), "g") && al_equal(nth(1n, b), "list"))) {
        return xaGtypSlotStrictFitP(rem, subst);
      } else if ((al_truthy(xaTypIsStructP(a)) &&
        al_equal(head(b), "g") &&
        al_equal(nth(1n, b), "vec") &&
        al_equal(xaListLen(nth(2n, b)), 1n) &&
        (xaGtypDeref(head(nth(2n, b)), subst) === null))) {
        return xaGtypSlotStrictFitP(rem, subst);
      } else {
        return null;
      }
    } else if ((pairp(a) && al_equal(head(a), "h") && pairp(b) && al_equal(head(b), "g"))) {
      if ((al_equal(nth(1n, a), "vec") && al_equal(nth(1n, b), "tuple"))) {
        const lits = xaNthSafe(2n, a);
        const es = nth(2n, b);
        if ((pairp(lits) && al_equal(xaListLen(lits), xaListLen(es)))) {
          return xaGtypSlotStrictFitP(xaGtypPushPairs(lits, es, rem), subst);
        } else {
          return null;
        }
      } else if ((al_equal(nth(1n, a), nth(1n, b)) &&
        al_equal(xaListLen(nth(2n, b)), 1n) &&
        (xaGtypDeref(head(nth(2n, b)), subst) === null))) {
        return xaGtypSlotStrictFitP(rem, subst);
      } else {
        return null;
      }
    } else if ((pairp(a) && al_equal(head(a), "fn") && pairp(b) && al_equal(head(b), "fn"))) {
      if (al_equal(xaListLen(nth(1n, a)), xaListLen(nth(1n, b)))) {
        return xaGtypSlotStrictFitP(cons(cons(nth(2n, a), nth(2n, b)), xaGtypPushPairs(nth(1n, b), nth(1n, a), rem)), subst);
      } else {
        return null;
      }
    } else if ((pairp(a) &&
      pairp(b) &&
      (al_equal(head(a), "g") || al_equal(head(a), "m")) &&
      (al_equal(head(b), "g") || al_equal(head(b), "m")))) {
      if ((al_equal(nth(1n, a), nth(1n, b)) && al_equal(xaListLen(nth(2n, a)), xaListLen(nth(2n, b))))) {
        return xaGtypSlotStrictFitP(xaGtypPushGArgs(nth(1n, a), xaGtypInvMode(nth(1n, a)), nth(2n, a), nth(2n, b), subst, 0n, rem), subst);
      } else if ((al_equal(nth(1n, a), "vec") && al_equal(nth(1n, b), "tuple"))) {
        const lits = xaNthSafe(3n, a);
        const es = nth(2n, b);
        if ((pairp(lits) && al_equal(xaListLen(lits), xaListLen(es)))) {
          return xaGtypSlotStrictFitP(xaGtypPushPairs(lits, es, rem), subst);
        } else {
          return null;
        }
      } else if ((al_equal(nth(1n, a), "tuple") &&
        al_equal(nth(1n, b), "vec") &&
        al_equal(xaListLen(nth(2n, b)), 1n))) {
        return xaGtypSlotStrictFitP(xaGtypPushAllToOne(nth(2n, a), head(nth(2n, b)), rem), subst);
      } else if ((al_equal(nth(1n, a), "pair") &&
        al_equal(xaListLen(nth(2n, a)), 2n) &&
        al_equal(nth(1n, b), "list") &&
        al_equal(xaListLen(nth(2n, b)), 1n))) {
        return xaGtypSlotStrictFitP(cons(cons(nth(0n, nth(2n, a)), nth(0n, nth(2n, b))), cons(cons(nth(1n, nth(2n, a)), b), rem)), subst);
      } else {
        return null;
      }
    } else {
      return xaGtypSlotStrictFitP(rem, subst);
    }
  }
}

/**
 * Non-constant-index `vec-set`/`put` on a tuple: `(t . dyn')` when the value strictly fits every slot type without
 * gradual wildcard downcasting (so no slot can be silently retyped), else `(nil . dyn)` to widen to `(vec any)`.
 */
export function xaGtypFitsAllSlots(ts: unknown, tval: unknown, dyn: unknown): unknown {
  if ((ts === null)) {
    return cons(true, dyn);
  } else if ((xaGtypSlotStrictFitP([cons(tval, head(ts))], head(dyn)) === null)) {
    return cons(null, dyn);
  } else {
    const ur = xaGtypCompatOne(tval, xaGtypBotExp(tval, head(ts), head(dyn)), dyn);
    if (al_truthy(head(ur))) {
      return xaGtypFitsAllSlots(tail(ts), tval, tail(ur));
    } else {
      return cons(null, dyn);
    }
  }
}

/**
 * Obligations a vector update keeps: those of the container `t0` (a heterogeneous vector's own, a tuple's obligated
 * slots, or `t0` itself, as a type parameter marked owing one in a generic re-check) and of the stored value `tval`
 * (`xa-gtyp-het-obl-collect`); nil when none owes a negative effect claim.
 */
export function xaGtypVecsetObl(t0: unknown, tval: unknown, subst: unknown): unknown {
  const own = ((pairp(t0) && al_equal(head(t0), "h")) ? xaGtypHetOwnObl(t0, subst) : ((pairp(t0) && al_equal(head(t0), "g") && al_equal(nth(1n, t0), "tuple")) ? xaGtypHetOblCollect(nth(2n, t0), subst, null) : xaGtypHetOblCollect([t0], subst, null)));
  return xaGtypHetOblUnion(own, xaGtypHetOblCollect([tval], subst, null));
}

/**
 * Type of a `vec-set`/`put` that widens `t0` to the bare vector `wide`: an element-less heterogeneous vector owing
 * the obligations `xa-gtyp-vecset-obl` collects, so `(vec-set (vec 1 "a") 0 pure-g)` reads back no `any`.
 */
export function xaGtypVecsetWiden(t0: unknown, tval: unknown, wide: unknown, subst: unknown): unknown {
  const obl = xaGtypVecsetObl(t0, tval, subst);
  if (pairp(obl)) {
    return xaGtypMkH("vec", null, obl);
  } else {
    return wide;
  }
}

/** First type of `ts` owing a negative effect obligation (`xa-gtyp-eff-claim-neg-p`), else nil. */
export function xaGtypFirstNeg(ts: unknown, subst: unknown): unknown {
  if ((ts === null)) {
    return null;
  } else if (al_truthy(xaGtypEffClaimNegP(head(ts), subst))) {
    return head(ts);
  } else {
    return xaGtypFirstNeg(tail(ts), subst);
  }
}

/**
 * Refuses a container update `hn` storing the types `ts` into a slot of type `r` when one of them owes a negative
 * effect obligation that `r` does not (a bare `map`, an `any` container or a `"__het__"` slot reads it back as `any`).
 * A slot demanding bottom where the obligation was owed accepts nothing there, so it stands (`xa-gtyp-join-keep-neg`).
 */
export function xaGtypNegKeptChk(hn: unknown, ts: unknown, r: unknown, state: unknown, subst: unknown): unknown {
  const bad = xaGtypFirstNeg(ts, subst);
  if (((bad === null) ||
    al_truthy(xaGtypEffClaimNegP(r, subst)) ||
    al_truthy(xaGtypBotPosLoop([cons(r, null)], subst, 0n, null)))) {
    return true;
  } else {
    throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": " + (hn + (" would widen " + (xaGtypFmtEval(bad, subst, null) + ", which owes an effect obligation, to any (give the container a precise element type)")))))));
  }
}

/**
 * Answer `res` (`(type . dyn)`) of a container update `hn` storing `ts`, checked by `xa-gtyp-neg-kept-chk` against
 * the answer's own type (an `"__err__"` answer stands).
 */
export function xaGtypUpdKeepNeg(hn: unknown, ts: unknown, res: unknown, state: unknown): unknown {
  if ((al_equal(head(res), "__err__") || al_truthy(xaGtypHasErrP(ts)))) {
    return res;
  } else {
    const _k = xaGtypNegKeptChk(hn, ts, head(res), state, head(tail(res)));
    return res;
  }
}

/** True when a type of `ts` is the diverging `"__err__"`: the update never returns, so nothing is stored. */
export function xaGtypHasErrP(ts: unknown): unknown {
  if ((ts === null)) {
    return null;
  } else if (al_equal(head(ts), "__err__")) {
    return true;
  } else {
    return xaGtypHasErrP(tail(ts));
  }
}

/**
 * Record-site answer `res`: a `put`/`map-put`/`map-merge` is checked by `xa-gtyp-upd-keep-neg` over every argument, so
 * a record widened to a bare `map` keeps no obligation it cannot owe, and a `get`/`get-or` read (dynamic key into an
 * open record) by `xa-gtyp-neg-kept-chk` over the record and default, so neither is read back as `any`.
 */
export function xaGtypRecUpdKeepNeg(hn: unknown, arg_vals: unknown, res: unknown, state: unknown): unknown {
  if (al_truthy(xaStrIn(hn, "put", "map-put", "map-merge"))) {
    return xaGtypUpdKeepNeg(hn, arg_vals, res, state);
  } else if ((al_truthy(xaStrIn(hn, "get", "map-get", "get-or", "map-get-or")) && (head(res) === null))) {
    const _k = xaGtypNegKeptChk(hn, cons(head(arg_vals), tail(tail(arg_vals))), head(res), state, head(tail(res)));
    return res;
  } else {
    return res;
  }
}

/**
 * `xa-gtyp-put-inferred-map` with each new key and value slot checked (`xa-gtyp-neg-kept-chk`) against the stored
 * key or value and the builder's old slot, so neither obligation is widened to `"__het__"`.
 */
export function xaGtypPutInferredMapChk(hn: unknown, margs: unknown, tk: unknown, tv: unknown, state: unknown, dyn: unknown): unknown {
  const res = xaGtypPutInferredMap(margs, tk, tv, dyn, al_vec_ref(state, 10n));
  const r = head(res);
  const subst = head(tail(res));
  const sl = (
    (pairp(r) && al_truthy(xaStrIn(head(r), "m", "g")) && al_equal(xaListLen(nth(2n, r)), 2n))
      ? nth(2n, r)
      : [r, r]
  );
  const _k = xaGtypNegKeptChk(hn, [tk, nth(0n, margs)], nth(0n, sl), state, subst);
  const _v = xaGtypNegKeptChk(hn, [tv, nth(1n, margs)], nth(1n, sl), state, subst);
  return res;
}

/**
 * `map-merge` of two inferred map builders with slot types `a0`/`a1` (key, value): joins each slot (`"__het__"`
 * when the join fails) and refuses (`xa-gtyp-neg-kept-chk`) a slot whose join drops an obligation one side owes.
 */
export function xaGtypMergeInferredMaps(hn: unknown, a0: unknown, a1: unknown, state: unknown, dyn: unknown): unknown {
  const jk = xaGtypJoin2Strict(nth(0n, a0), nth(0n, a1), dyn, true);
  const nk = (((head(jk) === null) || al_truthy(xaGtypJaP(head(jk)))) ? "__het__" : head(jk));
  const dyn1 = tail(jk);
  const jv = xaGtypJoin2Strict(nth(1n, a0), nth(1n, a1), dyn1, true);
  const nv = (((head(jv) === null) || al_truthy(xaGtypJaP(head(jv)))) ? "__het__" : head(jv));
  const dyn2 = tail(jv);
  const _k = xaGtypNegKeptChk(hn, [nth(0n, a0), nth(0n, a1)], nk, state, head(dyn2));
  const _v = xaGtypNegKeptChk(hn, [nth(1n, a0), nth(1n, a1)], nv, state, head(dyn2));
  return cons(xaGtypResolveEval(["m", "map", [nk, nv]], head(dyn2), null), dyn2);
}

/**
 * Types `vec-set`/`put` updates by collection kind, checking parameterized element types and struct fields; an updated
 * element, slot, key or value type keeps its bottom slots filled from the stored value (`xa-gtyp-bot-keep`).
 */
export function xaGtypEvalVecset(hn: unknown, args_orig: unknown, arg_vals: unknown, state: unknown, dyn: unknown): unknown {
  const t0 = xaGtypDeref(nth(0n, arg_vals), head(dyn));
  const _dop = xaTrdynOpaqueChk(hn, t0, state);
  const _useal = xaRefVecsetOrSeal(hn, t0, al_vec_ref(state, 3n));
  const idx = nth(1n, args_orig);
  const t1 = nth(1n, arg_vals);
  const tval = nth(2n, arg_vals);
  if (al_equal(t0, "__err__")) {
    return cons("__err__", dyn);
  } else if (al_truthy(xaGtypIsPvecTypeP(t0))) {
    throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to " + (hn + (" does not support pvec (use pvec-set), got " + xaGtypFmtEval(t0, head(dyn), null)))))));
  } else if ((pairp(t0) && al_equal(head(t0), "?"))) {
    throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to " + (hn + (" expected non-nullable container, got " + xaGtypFmtEval(t0, head(dyn), null)))))));
  } else if (al_truthy(xaGtypVnP(t0))) {
    const dyn1 = xaGtypChkArgPairs(hn, [t1], ["i64"], state, dyn);
    const _b = xaGtypChkVecnIdx(hn, (al_truthy(xaGtypVnInferredP(t0)) ? null : idx), nth(3n, t0), state);
    const dyn2 = xaGtypChkArgPairs(hn, [tval], [xaGtypBotExp(tval, nth(2n, t0), head(dyn1))], state, dyn1);
    if ((al_equal(hn, "vec-set") && (al_equal(nth(1n, t0), "vec") === null))) {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to vec-set expected vec, got " + xaGtypFmtEval(t0, head(dyn), null)))));
    } else {
      return cons(
        xaGtypResolveEval(
          xaGtypMkVnK(
            nth(1n, t0),
            xaGtypBotKeep(tval, nth(2n, t0), head(dyn2)),
            nth(3n, t0),
            xaNthSafe(4n, t0)
          ),
          head(dyn2),
          null
        ),
        dyn2
      );
    }
  } else if ((pairp(t0) && al_equal(head(t0), "g") && al_equal(nth(1n, t0), "tuple"))) {
    return xaGtypEvalVecsetTuple(hn, t0, idx, t1, tval, state, dyn);
  } else if ((pairp(t0) &&
    al_equal(head(t0), "g") &&
    al_equal(xaListLen(nth(2n, t0)), 1n) &&
    al_equal(nth(1n, t0), "vec"))) {
    const el0 = head(nth(2n, t0));
    const dyn2 = xaGtypChkArgPairs(hn, [t1, tval], ["i64", xaGtypBotExp(tval, el0, head(dyn))], state, dyn);
    const mr = xaGtypStrictPidMerge2(tval, el0, el0, dyn2, al_vec_ref(state, 10n));
    return cons(["g", "vec", [head(mr)]], tail(mr));
  } else if ((al_equal(t0, "vec") || (pairp(t0) && al_equal(head(t0), "h") && al_equal(nth(1n, t0), "vec")))) {
    return xaGtypVecsetHetArm(hn, t0, t1, tval, state, dyn);
  } else if ((al_truthy(xaGtypVecTpP(t0)) ||
    (stringp(xaGtypTpRefKind(t0)) && al_truthy(xaTypIsStructP(xaGtypTpRefKind(t0)))))) {
    const dyn2 = xaGtypChkArgPairs(hn, [t1], ["i64"], state, dyn);
    return cons(
      (
        al_truthy(al_vec_ref(state, 10n))
          ? xaGtypTpDerived(t0, "#s", "vec")
          : xaGtypVecsetWiden(t0, tval, ["g", "vec", [null]], head(dyn2))
      ),
      dyn2
    );
  } else if ((pairp(t0) &&
    al_equal(head(t0), "m") &&
    al_equal(nth(1n, t0), "map") &&
    al_equal(xaListLen(nth(2n, t0)), 2n))) {
    if (al_equal(hn, "put")) {
      return xaGtypPutInferredMapChk(hn, nth(2n, t0), t1, tval, state, dyn);
    } else {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to vec-set expected vec, got " + xaGtypFmtEval(t0, head(dyn), null)))));
    }
  } else if ((pairp(t0) &&
    al_equal(head(t0), "g") &&
    al_equal(nth(1n, t0), "map") &&
    al_equal(xaListLen(nth(2n, t0)), 2n))) {
    if (al_equal(hn, "put")) {
      const dyn2 = xaGtypChkArgPairs(hn, [t1, tval], [
        xaGtypBotExp(t1, nth(0n, nth(2n, t0)), head(dyn)),
        xaGtypBotExp(tval, nth(1n, nth(2n, t0)), head(dyn))
      ], state, dyn);
      return cons(
        [
          "g",
          "map",
          [
            xaGtypBotKeep(t1, nth(0n, nth(2n, t0)), head(dyn2)),
            xaGtypBotKeep(tval, nth(1n, nth(2n, t0)), head(dyn2))
          ]
        ],
        dyn2
      );
    } else {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to vec-set expected vec, got " + xaGtypFmtEval(t0, head(dyn), null)))));
    }
  } else if (al_equal(t0, "map")) {
    if (al_equal(hn, "put")) {
      return cons("map", dyn);
    } else {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + ": argument to vec-set expected vec, got map")));
    }
  } else if ((al_equal(hn, "put") && al_equal(xaGtypTpRefKind(t0), "map"))) {
    return cons(xaGtypTpDerived(t0, "#p", "map"), dyn);
  } else if ((al_equal(hn, "put") && al_truthy(xaGtypPackedVecStrP(xaGtypTpRefKind(t0))))) {
    const rk = xaGtypTpRefKind(t0);
    const el = ((al_equal(rk, "f64-vec") || al_equal(rk, "f32-vec")) ? "f64" : "i64");
    const dyn2 = xaGtypChkArgPairs(hn, [t1, tval], ["i64", el], state, dyn);
    return cons(rk, dyn2);
  } else if ((al_equal(t0, "list") ||
    al_equal(t0, "pair") ||
    (pairp(t0) && al_equal(head(t0), "tp")) ||
    (pairp(t0) && al_equal(head(t0), "fn")) ||
    (pairp(t0) && al_equal(head(t0), "h") && al_equal(nth(1n, t0), "list")) ||
    (pairp(t0) &&
      al_equal(head(t0), "g") &&
      al_truthy(xaStrIn(nth(1n, t0), "list", "pair", "future", "pid"))) ||
    (al_truthy(xaGtypOrP(t0)) && al_truthy(xaGtypOrNonVecP(nth(1n, t0)))) ||
    al_truthy(xaGtypScalarStrP(t0)))) {
    throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to " + (hn + ((al_equal(hn, "put") ? " expected vec/map/packed-vec, got " : " expected vec, got ") + xaGtypFmtEval(t0, head(dyn), null)))))));
  } else if (al_truthy(xaGtypOrP(t0))) {
    return xaGtypEvalVecsetOr(hn, nth(1n, t0), args_orig, arg_vals, state, dyn);
  } else if (al_truthy(xaGtypPackedVecStrP(t0))) {
    if (al_equal(hn, "put")) {
      const el = ((al_equal(t0, "f64-vec") || al_equal(t0, "f32-vec")) ? "f64" : "i64");
      const dyn2 = xaGtypChkArgPairs(hn, [t1, tval], ["i64", el], state, dyn);
      return cons(t0, dyn2);
    } else {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to vec-set expected vec, got " + t0))));
    }
  } else if ((pairp(t0) && al_equal(head(t0), "g"))) {
    return xaGtypEvalVecsetStruct(hn, t0, nth(1n, t0), nth(2n, t0), idx, t1, tval, state, dyn);
  } else if (al_truthy(xaTypIsStructP(t0))) {
    return xaGtypEvalVecsetStruct(hn, t0, al_sub(t0, 7n, al_len(t0)), null, idx, t1, tval, state, dyn);
  } else {
    return cons((al_equal(hn, "vec-set") ? xaGtypVecsetWiden(t0, tval, "vec", head(dyn)) : t0), dyn);
  }
}

/** Maps a non-pair, non-vector quoted atom to its static type tag (`nil` for non-fixnum bignums or unknown atoms). */
export function xaGtypQuoteAtomType(x: unknown): unknown {
  if ((x === null)) {
    return "nil";
  } else if (al_eq(x, true)) {
    return "bool";
  } else if (f64p(x)) {
    return "f64";
  } else if (numberp(x)) {
    return xaGtypIntLitType(x);
  } else if (stringp(x)) {
    return "str";
  } else if (symbolp(x)) {
    return "sym";
  } else {
    return null;
  }
}

/**
 * Single-pass zero-frame type inference for a quoted proper list of atoms; returns `'fallback` if any element is
 * compound (`pairp`/`vecp`) or the list is improper.
 */
export function xaGtypQuoteFlatList(cur: unknown, acc: unknown, hasany: unknown, hds: unknown): unknown {
  if ((cur === null)) {
    if (al_equal(acc, "__het__")) {
      if (al_eq(hds, sym("bad"))) {
        return ["h", "list"];
      } else {
        return ["h", "list", reverse(hds)];
      }
    } else if (al_truthy(hasany)) {
      return "list";
    } else {
      return ["g", "list", [acc]];
    }
  } else if ((!pairp(cur))) {
    return sym("fallback");
  } else {
    const el = head(cur);
    if ((pairp(el) || vecp(el))) {
      return sym("fallback");
    } else {
      const t1 = xaGtypQuoteAtomType(el);
      const nhds = (al_eq(hds, sym("bad")) ? sym("bad") : ((t1 === null) ? sym("bad") : (al_truthy(xaStrInListP(t1, hds)) ? hds : cons(t1, hds))));
      if (al_eq(acc, sym("init"))) {
        return xaGtypQuoteFlatList(tail(cur), t1, al_bool((t1 === null)), nhds);
      } else if (al_equal(acc, "__het__")) {
        return xaGtypQuoteFlatList(tail(cur), "__het__", hasany, nhds);
      } else if ((t1 === null)) {
        return xaGtypQuoteFlatList(tail(cur), acc, true, nhds);
      } else if ((acc === null)) {
        return xaGtypQuoteFlatList(tail(cur), t1, true, nhds);
      } else if (al_equal(acc, t1)) {
        return xaGtypQuoteFlatList(tail(cur), acc, hasany, nhds);
      } else if (al_equal(acc, "nil")) {
        return xaGtypQuoteFlatList(tail(cur), xaGtypMkOptK(t1, true), hasany, nhds);
      } else if (al_equal(t1, "nil")) {
        return xaGtypQuoteFlatList(tail(cur), xaGtypMkOptK(acc, true), hasany, nhds);
      } else if ((pairp(acc) && al_equal(head(acc), "?") && al_equal(nth(1n, acc), t1))) {
        return xaGtypQuoteFlatList(tail(cur), acc, hasany, nhds);
      } else {
        return xaGtypQuoteFlatList(tail(cur), "__het__", hasany, nhds);
      }
    }
  }
}

/** Incrementally tracks distinct closed element types for heterogeneous quoted lists up to `xa-gtyp-or-lim`. */
export function xaGtypQuoteAddHds(val: unknown, subst: unknown, hds: unknown, hn: unknown): unknown {
  if (al_eq(hds, sym("bad"))) {
    return cons(sym("bad"), hn);
  } else {
    const d = ((subst === null) ? val : xaGtypDeref(val, subst));
    if ((d === null)) {
      return cons(sym("bad"), hn);
    } else if (al_truthy(xaGtypOrMemberP(d, hds))) {
      return cons(hds, hn);
    } else if ((hn >= xaGtypOrLim())) {
      return cons(sym("bad"), hn);
    } else if (((!stringp(d)) && (xaGtypHetClosedP([d], subst, 0n) === null))) {
      return cons(sym("bad"), hn);
    } else {
      return cons(cons(d, hds), al_wrap((hn + 1n)));
    }
  }
}

/** Widened, vec-tp-stripped and dereferenced form in which a quoted list element (or the running join) is joined. */
export function xaGtypQuoteWd(val: unknown, subst: unknown): unknown {
  return xaSymWidenDeep(xaGtypStripVecTp(xaGtypDeref(val, subst)));
}

/**
 * One incremental join step matching `xa-gtyp-join-list-loop` for a quoted proper list element already widened to
 * `d2` (xa-gtyp-quote-wd); `acc` is never `"__het__"` here. Returns `(nacc nhasany ndyn)`.
 */
export function xaGtypQuoteJoin1(acc: unknown, hasany: unknown, d2: unknown, dyn: unknown): unknown {
  const subst = head(dyn);
  if (al_eq(acc, sym("init"))) {
    return [d2, al_bool((d2 === null)), dyn];
  } else if (al_equal(d2, "__err__")) {
    return [acc, hasany, dyn];
  } else if (al_equal(acc, "__err__")) {
    return [d2, hasany, dyn];
  } else if ((d2 === null)) {
    return [acc, true, dyn];
  } else if ((acc === null)) {
    return [d2, true, dyn];
  } else {
    const d1 = xaGtypQuoteWd(acc, subst);
    if ((al_equal(d1, "nil") && al_equal(d2, "nil"))) {
      return ["nil", hasany, dyn];
    } else if (al_equal(d1, "nil")) {
      return [xaGtypMkOptK(d2, true), hasany, dyn];
    } else if (al_equal(d2, "nil")) {
      return [xaGtypMkOptK(d1, true), hasany, dyn];
    } else if ((((pairp(d1) && al_equal(head(d1), "uv")) || (pairp(d2) && al_equal(head(d2), "uv"))) &&
      (!(al_equal(d1, d2))))) {
      return [d1, true, dyn];
    } else if (al_equal(d1, d2)) {
      return [d1, hasany, dyn];
    } else {
      const ur = xaGtypUnifyOne(d1, d2, dyn);
      if (al_truthy(head(ur))) {
        const dyn1 = tail(ur);
        return [xaGtypResolveEval(d2, head(dyn1), null), hasany, dyn1];
      } else {
        const ur2 = xaGtypUnifyOne(d2, d1, dyn);
        if (al_truthy(head(ur2))) {
          const dyn1 = tail(ur2);
          return [xaGtypResolveEval(d1, head(dyn1), null), hasany, dyn1];
        } else if ((al_truthy(xaGtypIsListLikeP(d1)) && al_truthy(xaGtypIsListLikeP(d2)))) {
          return ["list", hasany, dyn];
        } else if ((al_truthy(xaGtypIsVecLikeP(d1)) && al_truthy(xaGtypIsVecLikeP(d2)))) {
          return ["vec", hasany, dyn];
        } else if ((al_truthy(xaGtypTypedPidsP(d1)) && al_truthy(xaGtypTypedPidsP(d2)))) {
          return [xaGtypMkOr([d1, d2]), hasany, dyn];
        } else {
          return ["__het__", hasany, dyn];
        }
      }
    }
  }
}

/**
 * Explicit-stack type evaluator for quoted data literals (`'(...)`, `#(...)`, dotted pairs, atoms),
 * inferring parameterized `(list T)`/`(vec T)`/`(pair A B)` or heterogeneous `("h" C)` types with exact vector slots.
 */
export function xaGtypQuoteEval(qv: unknown, kstk: unknown, dyn: unknown): unknown {
  if ((qv === null)) {
    return xaGtypQuoteCont("nil", kstk, dyn);
  } else if (al_eq(qv, true)) {
    return xaGtypQuoteCont("bool", kstk, dyn);
  } else if (f64p(qv)) {
    return xaGtypQuoteCont("f64", kstk, dyn);
  } else if (numberp(qv)) {
    return xaGtypQuoteCont(xaGtypIntLitType(qv), kstk, dyn);
  } else if (stringp(qv)) {
    return xaGtypQuoteCont("str", kstk, dyn);
  } else if (symbolp(qv)) {
    return xaGtypQuoteCont(xaSymMk(al_str(qv)), kstk, dyn);
  } else if (pairp(qv)) {
    if ((symbolp(head(qv)) && al_equal(al_str(head(qv)), "__xa_vec_lit"))) {
      const elems = tail(qv);
      if ((elems === null)) {
        const gid = tail(dyn);
        return xaGtypQuoteCont(["g", "vec", [["uv", gid]], sym("empty")], kstk, cons(head(dyn), (gid + 1n)));
      } else {
        return xaGtypQuoteEval(head(elems), cons([0n, "vec", null, tail(elems)], kstk), dyn);
      }
    } else {
      const flat = xaGtypQuoteFlatList(qv, sym("init"), null, null);
      if ((!(al_eq(flat, sym("fallback"))))) {
        return xaGtypQuoteCont(flat, kstk, dyn);
      } else if (al_truthy(xaProperListP(qv))) {
        return xaGtypQuoteEval(head(qv), cons([3n, sym("init"), null, null, 0n, tail(qv), null], kstk), dyn);
      } else {
        return xaGtypQuoteEval(head(qv), cons([1n, tail(qv)], kstk), dyn);
      }
    }
  } else if (vecp(qv)) {
    return xaGtypQuoteCont("vec", kstk, dyn);
  } else {
    return xaGtypQuoteCont(null, kstk, dyn);
  }
}

/**
 * Lazily tracks up to `xa-gtyp-or-lim` distinct element types of a quoted list without calling `xa-gtyp-het-closed-p`
 * until a conflict actually produces `"__het__"`.
 */
export function xaGtypQuoteAddHdsRaw(val: unknown, subst: unknown, hds: unknown, hn: unknown): unknown {
  if (al_eq(hds, sym("bad"))) {
    return cons(sym("bad"), hn);
  } else {
    const d = xaGtypDeref(val, subst);
    if ((d === null)) {
      return cons(sym("bad"), hn);
    } else if (al_truthy(xaGtypOrMemberP(d, hds))) {
      return cons(hds, hn);
    } else if ((hn >= xaGtypOrLim())) {
      return cons(sym("bad"), hn);
    } else {
      return cons(cons(d, hds), al_wrap((hn + 1n)));
    }
  }
}

/** Validates every lazily collected distinct element type with `xa-gtyp-het-closed-p` once a quoted list turns `"__het__"`. */
export function xaGtypQuoteCloseHds(xs: unknown, subst: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((xaGtypHetClosedP([head(xs)], subst, 0n) === null)) {
    return null;
  } else {
    return xaGtypQuoteCloseHds(tail(xs), subst);
  }
}

/**
 * Next step after a quoted list element left the running join `acc` unchanged: finish the list type or evaluate the
 * next element. `nrm` is `(subst)` once `acc` is known to be its own xa-gtyp-quote-wd form under that substitution.
 */
export function xaGtypQuoteElemNext(acc: unknown, hasany: unknown, nhds: unknown, nhn: unknown, todo: unknown, rem: unknown, dyn: unknown, nrm: unknown): unknown {
  if ((todo === null)) {
    return xaGtypQuoteCont((al_equal(acc, "__err__") ? ["g", "list", [["uv", tail(dyn)]]] : ((al_truthy(hasany) || (acc === null)) ? "list" : ["g", "list", [acc]])), rem, (al_equal(acc, "__err__") ? cons(head(dyn), (tail(dyn) + 1n)) : dyn));
  } else {
    return xaGtypQuoteEval(head(todo), cons([3n, acc, hasany, nhds, nhn, tail(todo), nrm], rem), dyn);
  }
}

/**
 * Joins one quoted proper-list element `val` into frame `fr` = `(3 acc hasany hds hn todo nrm)`. An element whose
 * type already equals `acc`, or whose widened type does while `acc` is its own widened form (checked once per
 * substitution), keeps `acc` without a join; `"__het__"` skips widening the element.
 */
export function xaGtypQuoteContElem(fr: unknown, rem: unknown, val: unknown, dyn: unknown): unknown {
  const acc = nth(1n, fr);
  const hasany = nth(2n, fr);
  const hds = nth(3n, fr);
  const hn = nth(4n, fr);
  const todo = nth(5n, fr);
  const nrm = nth(6n, fr);
  const wasHet = al_equal(acc, "__het__");
  const sval = ((al_eq(acc, sym("init")) || al_truthy(wasHet) || (val === null)) ? null : (stringp(val) ? val : xaGtypStripVecTp(val)));
  if (((!(sval === null)) && al_equal(sval, acc))) {
    const hr = (
      (al_eq(hds, sym("bad")) || al_truthy(xaGtypOrMemberP(val, hds)))
        ? cons(hds, hn)
        : xaGtypQuoteAddHdsRaw(val, head(dyn), hds, hn)
    );
    return xaGtypQuoteElemNext(acc, hasany, head(hr), tail(hr), todo, rem, dyn, nrm);
  } else {
    const subst = head(dyn);
    const d2 = (al_truthy(wasHet) ? null : (stringp(val) ? val : xaGtypQuoteWd(val, subst)));
    if (((!al_truthy(wasHet)) &&
      (!(al_eq(acc, sym("init")))) &&
      (!(acc === null)) &&
      (!(al_equal(acc, "__err__"))) &&
      al_equal(d2, acc) &&
      ((pairp(nrm) && al_eq(head(nrm), subst)) || al_equal(xaGtypQuoteWd(acc, subst), acc)))) {
      const hr = (al_eq(hds, sym("bad")) ? cons(sym("bad"), hn) : xaGtypQuoteAddHdsRaw(val, subst, hds, hn));
      return xaGtypQuoteElemNext(acc, hasany, head(hr), tail(hr), todo, rem, dyn, [subst]);
    } else {
      return xaGtypQuoteJoinElem(acc, hasany, hds, hn, todo, rem, val, dyn, (al_truthy(wasHet) ? ["__het__", hasany, dyn] : xaGtypQuoteJoin1(acc, hasany, d2, dyn)));
    }
  }
}

/**
 * Slow path of xa-gtyp-quote-cont-elem: folds the join result `jr` of one element into the distinct-type tracking
 * and finishes the list type or evaluates the next element.
 */
export function xaGtypQuoteJoinElem(acc: unknown, hasany: unknown, hds: unknown, hn: unknown, todo: unknown, rem: unknown, val: unknown, dyn: unknown, jr: unknown): unknown {
  const wasHet = al_equal(acc, "__het__");
  const nacc = nth(0n, jr);
  const nhasany = nth(1n, jr);
  const dyn1 = nth(2n, jr);
  const hr = (al_equal(nacc, "__het__") ? (() => {
    const h0 = (
      (al_truthy(wasHet) || al_eq(hds, sym("bad")) || al_truthy(xaGtypQuoteCloseHds(hds, head(dyn1))))
        ? hds
        : sym("bad")
    );
    return xaGtypQuoteAddHds(val, head(dyn1), h0, hn);
  })() : (al_eq(hds, sym("bad")) ? cons(sym("bad"), hn) : xaGtypQuoteAddHdsRaw(val, head(dyn1), hds, hn)));
  const nhds = head(hr);
  const nhn = tail(hr);
  if ((al_equal(nacc, "__het__") && al_eq(nhds, sym("bad")))) {
    return xaGtypQuoteCont(["h", "list"], rem, dyn1);
  } else if ((todo === null)) {
    if (al_equal(nacc, "__het__")) {
      return xaGtypQuoteCont(["h", "list", reverse(nhds)], rem, dyn1);
    } else if (al_equal(nacc, "__err__")) {
      const gid = tail(dyn1);
      return xaGtypQuoteCont(["g", "list", [["uv", gid]]], rem, cons(head(dyn1), (gid + 1n)));
    } else if ((al_truthy(nhasany) || (nacc === null))) {
      return xaGtypQuoteCont("list", rem, dyn1);
    } else {
      return xaGtypQuoteCont(["g", "list", [nacc]], rem, dyn1);
    }
  } else {
    return xaGtypQuoteEval(head(todo), cons([3n, nacc, nhasany, nhds, nhn, tail(todo), null], rem), dyn1);
  }
}

/** Continuation step for `xa-gtyp-quote-eval` joining quoted list/vector elements and assembling pair types. */
export function xaGtypQuoteCont(val: unknown, kstk: unknown, dyn: unknown): unknown {
  if ((kstk === null)) {
    return cons(val, dyn);
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const kind = head(fr);
    if (al_equal(kind, 3n)) {
      return xaGtypQuoteContElem(fr, rem, val, dyn);
    } else if (al_equal(kind, 0n)) {
      const ctor = nth(1n, fr);
      const ndone = cons(val, nth(2n, fr));
      const todo = nth(3n, fr);
      if ((todo === null)) {
        const elems = reverse(ndone);
        const jr = xaGtypJoinList(elems, dyn, null);
        const jt = head(jr);
        const dyn1 = tail(jr);
        if (al_equal(jt, "__het__")) {
          return xaGtypQuoteCont((al_equal(ctor, "vec") ? ["h", ctor, elems] : xaGtypMkHetList(elems, head(dyn1))), rem, dyn1);
        } else if (al_equal(jt, "__err__")) {
          const gid = tail(dyn1);
          return xaGtypQuoteCont((al_equal(ctor, "vec") ? ["g", ctor, [["uv", gid]], elems] : ["g", ctor, [["uv", gid]]]), rem, cons(head(dyn1), (gid + 1n)));
        } else if ((jt === null)) {
          return xaGtypQuoteCont((al_equal(ctor, "vec") ? ["g", ctor, [null], elems] : ctor), rem, dyn1);
        } else {
          return xaGtypQuoteCont((al_equal(ctor, "vec") ? ["g", ctor, [jt], elems] : ["g", ctor, [jt]]), rem, dyn1);
        }
      } else {
        return xaGtypQuoteEval(head(todo), cons([0n, ctor, ndone, tail(todo)], rem), dyn);
      }
    } else if (al_equal(kind, 1n)) {
      return xaGtypQuoteEval(nth(1n, fr), cons([2n, val], rem), dyn);
    } else {
      return xaGtypQuoteCont(["g", "pair", [nth(1n, fr), val]], rem, dyn);
    }
  }
}

/** Predicate returning `t` when every element in a raw parameter type list is `nil` (unannotated). */
export function xaGtypAllNilP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((!(head(xs) === null))) {
    return null;
  } else {
    return xaGtypAllNilP(tail(xs));
  }
}

/** Tests whether a recorded `" ?gfn:"` raw signature has no declared parameter or return type annotations. */
export function xaGtypRawsigUntypedP(ghit: unknown): unknown {
  return ((ghit === null) ? true : ((tail(ghit) === null) ? xaGtypAllNilP(head(ghit)) : null));
}

/** Erases a freshly allocated unification variable `("uv" gid)` to `nil` (`any`) when it remained unconstrained. */
export function xaGtypOwnUvOrNil(rt: unknown, gid: unknown): unknown {
  if ((pairp(rt) && al_equal(head(rt), "uv") && al_equal(nth(1n, rt), gid))) {
    return null;
  } else {
    return rt;
  }
}

/**
 * Unifies each `append` argument against `("g" "list" (elem-uv))`, returning `(nil . dyn)` on element mismatch
 * or heterogeneous list input.
 */
export function xaGtypEvalAppendLoop(xs: unknown, elemUv: unknown, dyn: unknown): unknown {
  if ((xs === null)) {
    return cons(true, dyn);
  } else {
    const a0 = head(xs);
    const d0 = xaGtypDeref(a0, head(dyn));
    if ((pairp(d0) && al_equal(head(d0), "h"))) {
      return cons(null, dyn);
    } else {
      const ur = xaGtypCompatOne(a0, ["g", "list", [elemUv]], dyn);
      if (al_truthy(head(ur))) {
        return xaGtypEvalAppendLoop(tail(xs), elemUv, tail(ur));
      } else {
        return cons(null, dyn);
      }
    }
  }
}

/**
 * Infers the result type of `(append ...)`, returning `("g" "list" (T))` when homogeneous, `"list"` if
 * unconstrained, or an element-less `("h" "list")` when operand element types conflict, which owes the union of the
 * operands' obligations (`xa-gtyp-append-obl`). Under `--strict-types` (`strict-p`), typed `(pid M)` protocols and
 * rigid type parameters survive recursively across operands regardless of order.
 */
export function xaGtypEvalAppend(arg_vals: unknown, dyn: unknown, strictP: unknown): unknown {
  if ((arg_vals === null)) {
    return cons(null, dyn);
  } else {
    const se = (al_truthy(strictP) ? xaGtypAppendStrictElems(arg_vals, head(dyn), null, null) : null);
    if ((pairp(se) && pairp(head(se)))) {
      const elems = head(se);
      const jr = xaGtypJoinList(elems, dyn, true);
      const jt = head(jr);
      const dyn1 = tail(jr);
      if (al_equal(jt, "__het__")) {
        const uj = xaGtypAppendJoinStrict(tail(elems), head(elems), dyn);
        if (((head(uj) === null) || al_truthy(xaGtypJaP(head(uj))))) {
          const closed = xaGtypMkOr(xaGtypResolveList(elems, head(tail(uj)), null));
          return cons(xaGtypAppendKeepNeg(["g", "list", [closed]], arg_vals, head(tail(uj))), tail(uj));
        } else {
          return cons(xaGtypAppendKeepNeg(["g", "list", [head(uj)]], arg_vals, head(tail(uj))), tail(uj));
        }
      } else if ((jt === null)) {
        return cons(xaGtypAppendKeepNeg("list", arg_vals, head(dyn1)), dyn1);
      } else {
        return cons(xaGtypAppendKeepNeg(["g", "list", [jt]], arg_vals, head(dyn1)), dyn1);
      }
    } else {
      const gid = tail(dyn);
      const uv = ["uv", gid];
      const dyn1 = cons(head(dyn), (gid + 1n));
      const res = xaGtypEvalAppendLoop(arg_vals, uv, dyn1);
      if ((head(res) === null)) {
        return cons(xaGtypMkH("list", null, xaGtypAppendObl(arg_vals, head(dyn), null)), dyn);
      } else {
        const dyn2 = tail(res);
        const rt = xaGtypResolveEval(uv, head(dyn2), null);
        return cons(
          xaGtypAppendKeepNeg((((rt === null) || (xaGtypOwnUvOrNil(rt, gid) === null)) ? "list" : ["g", "list", [rt]]), arg_vals, head(dyn2)),
          dyn2
        );
      }
    }
  }
}

/**
 * `append` result `r` kept as an element-less list owing the operands' obligations (`xa-gtyp-append-obl`) when an
 * operand owes one that `r` no longer does (an `any` element slot or a bare `list` absorbed it).
 */
export function xaGtypAppendKeepNeg(r: unknown, ts: unknown, subst: unknown): unknown {
  if (al_truthy(xaGtypEffClaimNegP(r, subst))) {
    return r;
  } else {
    const obl = xaGtypAppendObl(ts, subst, null);
    if ((obl === null)) {
      return r;
    } else {
      return xaGtypMkH("list", null, obl);
    }
  }
}

/**
 * Union of the obligations the `append` operands `ts` owe: a heterogeneous operand's own (`xa-gtyp-het-own-obl`), the
 * element type of an obligated `(list E)`, or any other obligated operand type itself.
 */
export function xaGtypAppendObl(ts: unknown, subst: unknown, acc: unknown): unknown {
  if ((ts === null)) {
    return acc;
  } else {
    const d = xaGtypDeref(head(ts), subst);
    return xaGtypAppendObl(tail(ts), subst, ((pairp(d) && al_equal(head(d), "h")) ? xaGtypHetOblUnion(acc, xaGtypHetOwnObl(d, subst)) : ((xaGtypEffClaimNegP(d, subst) === null) ? acc : ((pairp(d) &&
      al_equal(head(d), "g") &&
      al_equal(nth(1n, d), "list") &&
      al_equal(xaListLen(nth(2n, d)), 1n)) ? xaGtypHetOblUnion(acc, [xaGtypResolveEval(head(nth(2n, d)), subst, null)]) : xaGtypHetOblUnion(acc, [xaGtypResolveEval(d, subst, null)])))));
  }
}

export function xaGtypNonPairLoop(stk: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const t0 = head(stk);
    const rem = tail(stk);
    if (((t0 === null) ||
      al_equal(t0, "__err__") ||
      al_equal(t0, "nil") ||
      al_equal(t0, "pair") ||
      al_equal(t0, "list"))) {
      return null;
    } else if ((pairp(t0) && al_equal(head(t0), "uv"))) {
      return null;
    } else if ((pairp(t0) && al_equal(head(t0), "tp"))) {
      if ((al_equal(xaGtypTpRefKind(t0), "pair") || al_equal(xaGtypTpRefKind(t0), "nil"))) {
        return null;
      } else {
        return xaGtypNonPairLoop(rem);
      }
    } else if ((pairp(t0) && al_equal(head(t0), "?") && pairp(tail(t0)))) {
      return xaGtypNonPairLoop(cons(nth(1n, t0), rem));
    } else if ((pairp(t0) && al_equal(head(t0), "h"))) {
      if ((al_equal(nth(1n, t0), "list") || al_equal(nth(1n, t0), "pair"))) {
        return null;
      } else {
        return xaGtypNonPairLoop(rem);
      }
    } else if ((pairp(t0) && al_equal(head(t0), "g"))) {
      if ((al_equal(nth(1n, t0), "list") || al_equal(nth(1n, t0), "pair"))) {
        return null;
      } else {
        return xaGtypNonPairLoop(rem);
      }
    } else if ((pairp(t0) && al_equal(head(t0), "u"))) {
      return xaGtypNonPairLoop(cons(nth(1n, t0), cons(nth(2n, t0), rem)));
    } else if (al_truthy(xaGtypOrP(t0))) {
      if (al_truthy(xaGtypNonPairAnyP(nth(1n, t0)))) {
        return true;
      } else {
        return xaGtypNonPairLoop(rem);
      }
    } else {
      return xaGtypNonPairLoop(rem);
    }
  }
}

/**
 * Tests whether any member of a closed union is statically known not to be a pair or list, so an
 * un-narrowed union never reaches `car` / `cdr`.
 */
export function xaGtypNonPairAnyP(ms: unknown): unknown {
  if ((ms === null)) {
    return null;
  } else if (al_truthy(xaGtypNonPairP(head(ms)))) {
    return true;
  } else {
    return xaGtypNonPairAnyP(tail(ms));
  }
}

/** Tests whether a dereferenced generic type term is statically known not to be a pair or list. */
export function xaGtypNonPairP(t0: unknown): unknown {
  return xaGtypNonPairLoop([t0]);
}

/** Unwraps outer `("?" ...)` nullable wrappers through `subst`, returning `(inner . was-opt-p)`. */
export function xaGtypUnwrapOptLoop(t0: unknown, subst: unknown, optp: unknown): unknown {
  const d = xaGtypDeref(t0, subst);
  if ((pairp(d) && al_equal(head(d), "?") && pairp(tail(d)))) {
    return xaGtypUnwrapOptLoop(nth(1n, d), subst, true);
  } else {
    return cons(d, optp);
  }
}

/** Wraps a `car`/`cdr`/`cadr`/`cddr` element type with `nil` when its pair/list receiver was nullable (`optp`). */
export function xaGtypOptRes(res: unknown, optp: unknown, subst: unknown): unknown {
  if (al_truthy(optp)) {
    return xaGtypJoinNilWith(xaGtypDerefRaw(res, subst), true);
  } else {
    return res;
  }
}

/** Tail-recursive explicit-stack helper testing whether any branch of a union/type term is statically non-numeric. */
export function xaGtypNonNumLoop(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const t0 = head(stk);
    const rem = tail(stk);
    if (((t0 === null) ||
      al_equal(t0, "__err__") ||
      al_equal(t0, "i64") ||
      al_equal(t0, "i64b") ||
      al_equal(t0, "f64") ||
      al_equal(t0, "int") ||
      al_equal(t0, "num") ||
      al_truthy(xaGtypNumBaseP(xaGtypTpRefKind(t0))))) {
      return xaGtypNonNumLoop(rem);
    } else if ((pairp(t0) && al_equal(head(t0), "uv"))) {
      return xaGtypNonNumLoop(rem);
    } else if ((pairp(t0) && al_equal(head(t0), "u"))) {
      return xaGtypNonNumLoop(cons(nth(1n, t0), cons(nth(2n, t0), rem)));
    } else if (al_truthy(xaGtypOrP(t0))) {
      if (al_truthy(xaGtypNonNumAllP(nth(1n, t0)))) {
        return true;
      } else {
        return xaGtypNonNumLoop(rem);
      }
    } else {
      return true;
    }
  }
}

/**
 * Tests whether any member of a closed union is statically known to be non-numeric, so an un-narrowed
 * union never reaches an arithmetic builtin.
 */
export function xaGtypNonNumAllP(ms: unknown): unknown {
  if ((ms === null)) {
    return null;
  } else if (al_truthy(xaGtypNonNumP(head(ms)))) {
    return true;
  } else {
    return xaGtypNonNumAllP(tail(ms));
  }
}

/** Tests whether a dereferenced generic type term is statically known to be non-numeric. */
export function xaGtypNonNumP(t0: unknown): unknown {
  return xaGtypNonNumLoop([t0]);
}

/** Rejects any known non-numeric argument (including rigid `"tp"` vars) to `+`/`-`/`*`/`/`/`<`/`<=`/`>`/`>=`. */
export function xaGtypChkNumArgs(hn: unknown, args: unknown, state: unknown, dyn: unknown): unknown {
  if ((args === null)) {
    return dyn;
  } else {
    const t0 = xaGtypDeref(head(args), head(dyn));
    if (al_truthy(xaGtypNonNumP(t0))) {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to " + (hn + (" expected numeric, got " + xaGtypFmtEval(t0, head(dyn), null)))))));
    } else {
      return xaGtypChkNumArgs(hn, tail(args), state, dyn);
    }
  }
}

/**
 * Least upper bound of two numeric scalar result types; `i64` and `f64` keep their legacy `f64` join (f64
 * wins on `+`/`-`/`*`/`/`), while any `int`/`num` operand mixed with `f64` widens to the exact-or-float `num`.
 */
export function xaGtypNumResJoin(a: unknown, b: unknown): unknown {
  if (al_equal(a, b)) {
    return a;
  } else if (al_truthy(xaGtypNumWidenOkP(a, b))) {
    return b;
  } else if (al_truthy(xaGtypNumWidenOkP(b, a))) {
    return a;
  } else if (((al_equal(a, "i64") && al_equal(b, "f64")) || (al_equal(a, "f64") && al_equal(b, "i64")))) {
    return "f64";
  } else {
    return "num";
  }
}

/**
 * Infers the numeric result type by folding `xa-gtyp-num-res-join` over the argument types, starting from the
 * carried accumulator (`"i64"` for an empty argument list); any non-numeric argument makes the result gradual.
 */
export function xaGtypNumResType(args: unknown, subst: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return acc;
  } else {
    const t0 = xaGtypDeref(head(args), subst);
    const b0 = (al_truthy(xaGtypNumBaseP(t0)) ? t0 : xaGtypTpRefKind(t0));
    if (al_truthy(xaGtypNumBaseP(b0))) {
      return xaGtypNumResType(tail(args), subst, xaGtypNumResJoin(acc, b0));
    } else {
      return null;
    }
  }
}

/** Identifies stdlib helpers with built-in polymorphic signatures, avoiding unrelated name comparisons. */
export function xaGtypStdPolyP(hn: unknown): unknown {
  if ((al_len(hn) < 5n)) {
    return null;
  } else {
    switch (al_at(hn, 0n)) {
      case 112n:
      {
        return xaStrIn(hn, "pvec-empty", "pvecp", "pvec-len", "pvec-ref", "pvec-set", "pvec-push", "pvec-get-or");
      }
      case 109n:
      {
        return al_equal(hn, "map-get-or");
      }
      case 103n:
      {
        return al_equal(hn, "get-or");
      }
      case 118n:
      {
        return al_equal(hn, "vec-get-or");
      }
      case 108n:
      {
        return al_equal(hn, "list-head-or");
      }
      case 116n:
      {
        return al_equal(hn, "try-parse-lisp");
      }
      default:
      {
        return null;
      }
    }
  }
}

/**
 * Helper for `*-get-or` / `list-head-or`: checks whether container `t0` had a concrete element type (or was an
 * empty literal `nil` / fresh-uv container) vs a gradual `any`/bare/container-of-`any` whose return stays `any`.
 */
export function xaGtypGetorElemAnyP(t0: unknown, uv: unknown, subst0: unknown, subst1: unknown): unknown {
  const d1 = xaGtypDeref(uv, subst1);
  return (
    pairp(d1) &&
    (
      al_equal(head(d1), "uv") &&
      (
        al_equal(nth(1n, d1), nth(1n, uv)) &&
        (
          al_bool((!(al_equal(t0, "nil")))) &&
          al_bool((!(pairp(t0) &&
            al_equal(head(t0), "g") &&
            pairp(nth(2n, t0)) &&
            al_truthy((() => {
              const e0 = xaGtypDeref(head(nth(2n, t0)), subst0);
              return (pairp(e0) && al_equal(head(e0), "uv"));
            })()))))
        )
      )
    )
  );
}

/**
 * Checks the fallback argument of `*-get-or` / `list-head-or` against container element type `ev`:
 * a `nil` fallback yields nullable `(? ev)` (via `xa-gtyp-join-nil-with`), while any other fallback
 * must unify with `ev` (preserving type-mismatch diagnostics), and the result keeps `ev` with its bottom slots
 * filled from the fallback (`xa-gtyp-bot-keep`), which the call returns when the element is missing.
 */
export function xaGtypChkGetorDef(hn: unknown, tdef: unknown, ev: unknown, ownGid: unknown, state: unknown, dyn: unknown): unknown {
  const ddef = xaGtypDeref(tdef, head(dyn));
  const dev = ((ev === null) ? null : xaGtypDeref(ev, head(dyn)));
  if ((al_equal(ddef, "nil") && (!(dev === null)) && (!(pairp(dev) && al_equal(head(dev), "uv"))))) {
    return cons(xaGtypJoinNilWith(xaGtypResolveEval(dev, head(dyn), null), true), dyn);
  } else if (((!(ev === null)) && al_truthy(xaGtypJaWashP(tdef, ev, head(dyn))))) {
    const jr = xaGtypJoin2Strict(ev, tdef, dyn, true);
    const rt = head(jr);
    return cons(((ownGid === null) ? rt : xaGtypOwnUvOrNil(rt, ownGid)), tail(jr));
  } else {
    const dyn2 = xaGtypChkArgPairs(hn, [tdef], [xaGtypBotExp(tdef, ev, head(dyn))], state, dyn);
    const rt0 = ((ev === null) ? null : xaGtypBotKeep(tdef, ev, head(dyn2)));
    const mr = (
      (rt0 === null)
        ? cons(null, dyn2)
        : xaGtypStrictPidMerge2(tdef, rt0, rt0, dyn2, al_vec_ref(state, 10n))
    );
    const rt = head(mr);
    return cons(((ownGid === null) ? rt : xaGtypOwnUvOrNil(rt, ownGid)), tail(mr));
  }
}

/**
 * Types an in-bounds constant-index tuple `vec-get-or` as the exact slot type `tk`: the exact-length tuple guard means
 * the default is never returned, but a non-`nil` default must still be compatible with `tk` (else a type error).
 */
export function xaGtypTupleGetorSlot(hn: unknown, tdef: unknown, tk: unknown, state: unknown, dyn: unknown): unknown {
  if (al_equal(xaGtypDeref(tdef, head(dyn)), "nil")) {
    return cons(xaGtypResolveEval(tk, head(dyn), null), dyn);
  } else {
    const dyn2 = xaGtypChkArgPairs(hn, [tdef], [tk], state, dyn);
    return cons(xaGtypResolveEval(tk, head(dyn2), null), dyn2);
  }
}

/**
 * Polymorphic type inference and checking for embedded stdlib container helpers (`pvec-*`, `*-get-or`,
 * `list-head-or`, `try-parse-lisp`) when not shadowed by user code. An element read as `any` from a container owing a
 * negative effect obligation (a refined type parameter a generic re-check marks) is refused (`xa-gtyp-vecref-neg-chk`).
 */
export function xaGtypEvalStdPoly(hn: unknown, argc: unknown, args_orig: unknown, arg_vals: unknown, state: unknown, dyn: unknown): unknown {
  if ((al_equal(hn, "pvec-empty") && al_equal(argc, 0n))) {
    const gid = tail(dyn);
    return cons(["g", "pvec", [["uv", gid]]], cons(head(dyn), (gid + 1n)));
  } else if ((al_equal(hn, "pvecp") && al_equal(argc, 1n))) {
    return cons("bool", dyn);
  } else if ((al_equal(hn, "pvec-len") && al_equal(argc, 1n))) {
    const gid = tail(dyn);
    const uv = ["uv", gid];
    const __th_1 = cons(head(dyn), (gid + 1n));
    const __th_2 = xaGtypChkArgPairs(hn, arg_vals, [["g", "pvec", [uv]]], state, __th_1);
    return cons("i64", __th_2);
  } else if ((al_equal(hn, "pvec-push") && al_equal(argc, 2n))) {
    const t0 = xaGtypDeref(nth(0n, arg_vals), head(dyn));
    if (al_equal(xaGtypTpRefKind(t0), "pvec")) {
      return cons(xaGtypTpDerived(t0, "#p", "pvec"), dyn);
    } else {
      const gid = tail(dyn);
      const uv = ["uv", gid];
      const pexp = ["g", "pvec", [uv]];
      const dyn1 = cons(head(dyn), (gid + 1n));
      const dyn2 = xaGtypChkArgPairs(hn, arg_vals, [pexp, uv], state, dyn1);
      const rt = xaGtypResolveEval(uv, head(dyn2), null);
      const mr = xaGtypStrictPidMerge2(rt, nth(1n, arg_vals), rt, dyn2, al_vec_ref(state, 10n));
      return cons(["g", "pvec", [head(mr)]], tail(mr));
    }
  } else if ((al_equal(hn, "pvec-ref") && al_equal(argc, 2n))) {
    const gid = tail(dyn);
    const uv = ["uv", gid];
    const pexp = ["g", "pvec", [uv]];
    const dyn1 = cons(head(dyn), (gid + 1n));
    const dyn2 = xaGtypChkArgPairs(hn, arg_vals, [pexp, "i64"], state, dyn1);
    const rt = xaGtypResolveEval(uv, head(dyn2), null);
    return xaGtypVecrefNegChk(
      hn,
      xaGtypDeref(nth(0n, arg_vals), head(dyn)),
      null,
      state,
      cons(xaGtypOwnUvOrNil(rt, gid), dyn2)
    );
  } else if ((al_equal(hn, "pvec-set") && al_equal(argc, 3n))) {
    const t0 = xaGtypDeref(nth(0n, arg_vals), head(dyn));
    if (al_equal(xaGtypTpRefKind(t0), "pvec")) {
      const dyn1 = xaGtypChkArgPairs(hn, [nth(1n, arg_vals)], ["i64"], state, dyn);
      return cons(xaGtypTpDerived(t0, "#p", "pvec"), dyn1);
    } else {
      const gid = tail(dyn);
      const uv = ["uv", gid];
      const pexp = ["g", "pvec", [uv]];
      const dyn1 = cons(head(dyn), (gid + 1n));
      const dyn2 = xaGtypChkArgPairs(hn, arg_vals, [pexp, "i64", uv], state, dyn1);
      const rt = xaGtypResolveEval(uv, head(dyn2), null);
      const mr = xaGtypStrictPidMerge2(rt, nth(2n, arg_vals), rt, dyn2, al_vec_ref(state, 10n));
      return cons(["g", "pvec", [head(mr)]], tail(mr));
    }
  } else if (((al_equal(hn, "map-get-or") || al_equal(hn, "get-or")) && al_equal(argc, 3n))) {
    const tm = xaGtypDeref(nth(0n, arg_vals), head(dyn));
    if (al_equal(xaGtypTpRefKind(tm), "map")) {
      if (al_truthy(al_vec_ref(state, 10n))) {
        const ev = xaGtypTpElem(tm, "#v");
        const tdef = xaGtypDeref(nth(2n, arg_vals), head(dyn));
        if (al_equal(tdef, "nil")) {
          return cons(xaGtypJoinNilWith(ev, true), dyn);
        } else {
          return xaGtypJoin2Strict(ev, tdef, dyn, true);
        }
      } else {
        const _k = xaGtypNegKeptChk(hn, [nth(2n, arg_vals)], null, state, head(dyn));
        return xaGtypVecrefNegChk(hn, tm, null, state, cons(null, dyn));
      }
    } else if ((pairp(tm) &&
      (al_equal(head(tm), "m") || al_equal(head(tm), "g")) &&
      al_equal(nth(1n, tm), "map") &&
      al_equal(xaListLen(nth(2n, tm)), 2n))) {
      const mk0 = xaGtypDeref(nth(0n, nth(2n, tm)), head(dyn));
      const mv0 = xaGtypDeref(nth(1n, nth(2n, tm)), head(dyn));
      const ek = (al_equal(mk0, "__het__") ? null : mk0);
      const ev = (al_equal(mv0, "__het__") ? null : mv0);
      const dyn1 = xaGtypChkArgPairs(hn, [nth(1n, arg_vals)], [ek], state, dyn);
      return xaGtypChkGetorDef(hn, nth(2n, arg_vals), ev, null, state, dyn1);
    } else {
      const gid = tail(dyn);
      const uk = ["uv", gid];
      const uv = ["uv", (gid + 1n)];
      const mexp = ["g", "map", [uk, uv]];
      const dyn1 = cons(head(dyn), (gid + 2n));
      const dyn1a = xaGtypChkArgPairs(hn, [nth(0n, arg_vals), nth(1n, arg_vals)], [mexp, uk], state, dyn1);
      return xaGtypVecrefNegChk(
        hn,
        tm,
        null,
        state,
        (
          al_truthy(xaGtypGetorElemAnyP(tm, uv, head(dyn), head(dyn1a)))
            ? (() => {
              const _k = xaGtypNegKeptChk(hn, [nth(2n, arg_vals)], null, state, head(dyn1a));
              return cons(null, dyn1a);
            })()
            : xaGtypChkGetorDef(hn, nth(2n, arg_vals), uv, (gid + 1n), state, dyn1a)
        )
      );
    }
  } else if ((al_equal(hn, "vec-get-or") && al_equal(argc, 3n))) {
    const t0 = xaGtypDeref(nth(0n, arg_vals), head(dyn));
    if ((pairp(t0) && al_equal(head(t0), "g") && al_equal(nth(1n, t0), "tuple"))) {
      const dyn1 = xaGtypChkArgPairs(hn, [nth(1n, arg_vals)], ["i64"], state, dyn);
      const ts = nth(2n, t0);
      const n = xaListLen(ts);
      const idx = nth(1n, args_orig);
      const tdef = nth(2n, arg_vals);
      if ((numberp(idx) && (!f64p(idx)))) {
        const ridx = ((idx < 0n) ? (n + idx) : idx);
        if (((ridx < 0n) || (ridx >= n))) {
          return cons(xaGtypResolveEval(tdef, head(dyn1), null), dyn1);
        } else {
          return xaGtypTupleGetorSlot(hn, tdef, nth(ridx, ts), state, dyn1);
        }
      } else {
        return xaGtypTupleGetorDyn(hn, t0, ts, tdef, state, dyn1);
      }
    } else {
      const gid = tail(dyn);
      const uv = ["uv", gid];
      const vexp = ["g", "vec", [uv]];
      const dyn1 = cons(head(dyn), (gid + 1n));
      const dyn1a = xaGtypChkArgPairs(hn, [nth(0n, arg_vals), nth(1n, arg_vals)], [vexp, "i64"], state, dyn1);
      return xaGtypVecrefNegChk(
        hn,
        t0,
        null,
        state,
        (
          al_truthy(xaGtypGetorElemAnyP(t0, uv, head(dyn), head(dyn1a)))
            ? (() => {
              const _k = xaGtypNegKeptChk(hn, [nth(2n, arg_vals)], null, state, head(dyn1a));
              return cons(null, dyn1a);
            })()
            : xaGtypChkGetorDef(hn, nth(2n, arg_vals), uv, gid, state, dyn1a)
        )
      );
    }
  } else if ((al_equal(hn, "pvec-get-or") && al_equal(argc, 3n))) {
    const t0 = xaGtypDeref(nth(0n, arg_vals), head(dyn));
    const gid = tail(dyn);
    const uv = ["uv", gid];
    const pexp = ["g", "pvec", [uv]];
    const dyn1 = cons(head(dyn), (gid + 1n));
    const dyn1a = xaGtypChkArgPairs(hn, [nth(0n, arg_vals), nth(1n, arg_vals)], [pexp, "i64"], state, dyn1);
    return xaGtypVecrefNegChk(
      hn,
      t0,
      null,
      state,
      (
        al_truthy(xaGtypGetorElemAnyP(t0, uv, head(dyn), head(dyn1a)))
          ? (() => {
            const _k = xaGtypNegKeptChk(hn, [nth(2n, arg_vals)], null, state, head(dyn1a));
            return cons(null, dyn1a);
          })()
          : xaGtypChkGetorDef(hn, nth(2n, arg_vals), uv, gid, state, dyn1a)
      )
    );
  } else if ((al_equal(hn, "list-head-or") && al_equal(argc, 2n))) {
    const t0 = xaGtypDeref(nth(0n, arg_vals), head(dyn));
    if ((pairp(t0) &&
      al_equal(head(t0), "g") &&
      al_equal(nth(1n, t0), "pair") &&
      al_equal(xaListLen(nth(2n, t0)), 2n))) {
      return xaGtypChkGetorDef(hn, nth(1n, arg_vals), nth(0n, nth(2n, t0)), null, state, dyn);
    } else {
      const gid = tail(dyn);
      const uv = ["uv", gid];
      const lexp = ["g", "list", [uv]];
      const dyn1 = cons(head(dyn), (gid + 1n));
      const dyn1a = xaGtypChkArgPairs(hn, [nth(0n, arg_vals)], [lexp], state, dyn1);
      return xaGtypVecrefNegChk(
        hn,
        t0,
        null,
        state,
        (
          al_truthy(xaGtypGetorElemAnyP(t0, uv, head(dyn), head(dyn1a)))
            ? (() => {
              const _k = xaGtypNegKeptChk(hn, [nth(1n, arg_vals)], null, state, head(dyn1a));
              return cons(null, dyn1a);
            })()
            : xaGtypChkGetorDef(hn, nth(1n, arg_vals), uv, gid, state, dyn1a)
        )
      );
    }
  } else if ((al_equal(hn, "try-parse-lisp") && al_equal(argc, 1n))) {
    const dyn1 = xaGtypChkArgPairs(hn, arg_vals, ["str"], state, dyn);
    return cons("vec", dyn1);
  } else {
    return cons(null, dyn);
  }
}

/** Tests whether an AST expression is a literal empty list (`nil`, `'()`, or `(list)`). */
export function xaGtypLitNilP(e: unknown): unknown {
  return (
    al_bool((e === null)) ||
    (
      (
        pairp(e) &&
        (al_equal(head(e), sym("quote")) && (pairp(tail(e)) && al_bool((nth(1n, e) === null))))
      ) ||
      (pairp(e) && (al_equal(head(e), sym("list")) && al_bool((tail(e) === null))))
    )
  );
}

/** Tests whether every member of a closed union is a pid (bare or typed), so `send` / `monitor` accept it. */
export function xaGtypAllPidP(ms: unknown): unknown {
  if ((ms === null)) {
    return true;
  } else if ((al_equal(head(ms), "pid") ||
    (pairp(head(ms)) && al_equal(head(head(ms)), "g") && al_equal(nth(1n, head(ms)), "pid")))) {
    return xaGtypAllPidP(tail(ms));
  } else {
    return null;
  }
}

/** Checks a sent message against the message type of every typed pid member of a union target. */
export function xaGtypSendOrMsg(ms: unknown, msg: unknown, state: unknown, dyn: unknown): unknown {
  if ((ms === null)) {
    return dyn;
  } else if ((pairp(head(ms)) &&
    al_equal(head(head(ms)), "g") &&
    al_equal(nth(1n, head(ms)), "pid") &&
    al_equal(xaListLen(nth(2n, head(ms))), 1n))) {
    return xaGtypSendOrMsg(tail(ms), msg, state, xaGtypChkArgPairs("send", [msg], [head(nth(2n, head(ms)))], state, dyn));
  } else {
    return xaGtypSendOrMsg(tail(ms), msg, state, dyn);
  }
}

