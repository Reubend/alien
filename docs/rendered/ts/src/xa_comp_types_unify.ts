// [Alien pure view (ts) | 172 fns, 0 structs | 0 effectful]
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * Sub-effecting check: returns `t` when actual effect `eff1` is permitted by expected effect `eff2`
 * (an unconstrained `nil` actual effect cannot satisfy an explicit monomorphic effect bound).
 */
export function xaGtypEffSubP(eff1: unknown, eff2: unknown): unknown {
  if ((eff2 === null)) {
    return true;
  } else if (al_truthy(xaGtypEvarsHasEuvP(nth(2n, eff2)))) {
    return true;
  } else if ((eff1 === null)) {
    return null;
  } else {
    return (
      al_equal((nth(1n, eff1) & nth(1n, eff2)), nth(1n, eff1))
        ? xaGtypEvarsSubsetP(nth(2n, eff1), nth(2n, eff2))
        : null
    );
  }
}

/**
 * True when an effect record pins a DEFINITE effect (a capability set, `!pure` or a rigid effect variable) rather
 * than `!dyn`, which already admits every effect, or an instantiated call-site placeholder still to be bound.
 */
export function xaGtypEffDefiniteP(ef: unknown): unknown {
  return (
    pairp(ef) &&
    (
      al_equal(head(ef), "eff") &&
      (al_equal((nth(1n, ef) & 256n), 0n) && al_bool((xaGtypEvarsHasEuvP(nth(2n, ef)) === null)))
    )
  );
}

/**
 * True when type `t0` (bound unification variables followed through `subst`) makes a definite effect claim in a
 * POSITIVE position: a nominal effect argument (`(Router !pure)`) or a function type's effect (`(fn (i64) i64 !e)`)
 * that is `xa-gtyp-eff-definite-p`, wherever the holder reads a value of the type (the type itself, a function's
 * effect and result, a container's elements) or receives one back through a callback (a parameter of a parameter).
 * A user nominal whose declared fields make such a claim (`xa-gtyp-nom-claim-p`) and a type parameter a generic
 * re-check marks (`xa-gtyp-tp-marked-p`, or `xa-gtyp-tp-nmarked-p` in the negative reading) claim too. A function's own parameters are negative: they only constrain
 * what the holder passes in. Effects are erased at runtime, so no value of unknown type may be cast to such a type:
 * a `(Router !pure)` forged from `any` would let an effect-tracked call through it run its real effect uncharged.
 */
export function xaGtypEffClaimP(stk: unknown, subst: unknown, n: unknown): unknown {
  return xaGtypEffClaimPolP(xaGtypClaimPushPol(stk, true, null), subst, n);
}

/** Pushes each type of `xs` onto worklist `rem` as a `(type . positive-p)` item of polarity `pol`. */
export function xaGtypClaimPushPol(xs: unknown, pol: unknown, rem: unknown): unknown {
  if ((pairp(xs) === null)) {
    return rem;
  } else {
    return xaGtypClaimPushPol(tail(xs), pol, cons(cons(head(xs), pol), rem));
  }
}

/**
 * Pushes each type argument of a `("g"/"m" name args)` term onto `xa-gtyp-eff-claim-pol-p`'s worklist using
 * that parameter's computed variance (`'strict` pushes both polarities, `'contra` flips `pos`).
 */
export function xaGtypClaimPushG(name: unknown, args: unknown, pos: unknown, idx: unknown, subst: unknown, rem: unknown): unknown {
  if ((pairp(args) === null)) {
    return rem;
  } else {
    const m = xaGtypInvModeAt(name, xaGtypInvMode(name), idx, subst);
    const a = head(args);
    const rem1 = (al_eq(m, sym("strict")) ? cons(cons(a, true), cons(cons(a, null), rem)) : (al_eq(m, sym("contra")) ? cons(cons(a, al_bool((!al_truthy(pos)))), rem) : cons(cons(a, pos), rem)));
    return xaGtypClaimPushG(name, tail(args), pos, (idx + 1n), subst, rem1);
  }
}

/**
 * Worker of `xa-gtyp-eff-claim-p` over `(type . positive-p)` items; a function type's parameters flip polarity,
 * parameterized containers/nominals apply each argument position's computed variance (`xa-gtyp-claim-push-g`), and a
 * user nominal claims through the table of its item's polarity (`xa-gtyp-nom-pol-claim-p`).
 */
export function xaGtypEffClaimPolP(stk: unknown, subst: unknown, n: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const it = head(stk);
    const t0 = xaGtypDeref(head(it), subst);
    const pos = tail(it);
    const rem = tail(stk);
    if ((n > (4n * xaGtypSizeLim()))) {
      return true;
    } else if ((pairp(t0) === null)) {
      if ((stringp(t0) && al_truthy(xaGtypNomPolClaimP(t0, pos, subst)))) {
        return true;
      } else {
        return xaGtypEffClaimPolP(rem, subst, (n + 1n));
      }
    } else if (al_equal(head(t0), "eff")) {
      if ((al_truthy(pos) && al_truthy(xaGtypEffDefiniteP(t0)))) {
        return true;
      } else {
        return xaGtypEffClaimPolP(rem, subst, (n + 1n));
      }
    } else if (al_equal(head(t0), "fn")) {
      if ((al_truthy(pos) && al_truthy(xaGtypEffDefiniteP(xaGtypFnEff(t0))))) {
        return true;
      } else {
        return xaGtypEffClaimPolP(cons(cons(nth(2n, t0), pos), xaGtypClaimPushPol(nth(1n, t0), al_bool((!al_truthy(pos))), rem)), subst, (n + 1n));
      }
    } else if ((al_equal(head(t0), "g") || al_equal(head(t0), "m"))) {
      if (al_truthy(xaGtypNomPolClaimP(t0, pos, subst))) {
        return true;
      } else {
        const lits = xaNthSafe(3n, t0);
        return xaGtypEffClaimPolP(xaGtypClaimPushG(nth(1n, t0), nth(2n, t0), pos, 0n, subst, (pairp(lits) ? xaGtypClaimPushPol(lits, pos, rem) : rem)), subst, (n + 1n));
      }
    } else if (al_equal(head(t0), "tp")) {
      if (al_truthy((al_truthy(pos) ? xaGtypTpMarkedP(nth(1n, t0), subst) : xaGtypTpNmarkedP(nth(1n, t0), subst)))) {
        return true;
      } else {
        return xaGtypEffClaimPolP(rem, subst, (n + 1n));
      }
    } else if (al_equal(head(t0), "h")) {
      const lits = xaNthSafe(2n, t0);
      return xaGtypEffClaimPolP(xaGtypClaimPushPol(xaGtypHetObl(t0), pos, (pairp(lits) ? xaGtypClaimPushPol(lits, pos, rem) : rem)), subst, (n + 1n));
    } else if ((al_equal(head(t0), "or") || al_equal(head(t0), "values"))) {
      return xaGtypEffClaimPolP(xaGtypClaimPushPol(nth(1n, t0), pos, rem), subst, (n + 1n));
    } else if (al_equal(head(t0), "?")) {
      return xaGtypEffClaimPolP(cons(cons(nth(1n, t0), pos), rem), subst, (n + 1n));
    } else if (al_equal(head(t0), "u")) {
      return xaGtypEffClaimPolP(cons(cons(nth(1n, t0), pos), cons(cons(nth(2n, t0), pos), rem)), subst, (n + 1n));
    } else if (al_equal(head(t0), "vn")) {
      return xaGtypEffClaimPolP(cons(cons(nth(2n, t0), pos), rem), subst, (n + 1n));
    } else {
      return xaGtypEffClaimPolP(rem, subst, (n + 1n));
    }
  }
}

/**
 * True when an unknown actual (`any`, or the bare `fn` / container name standing for every instance) may NOT be
 * cast to expected type `t2` because `t2` makes a definite effect claim (`xa-gtyp-eff-claim-p`).
 */
export function xaGtypEffCastBadP(t2: unknown, subst: unknown): unknown {
  return (
    (!(t2 === null))
      ? (
        (!(al_equal(t2, "__err__")))
          ? al_or(xaGtypClaimBotP([t2], subst), () => xaGtrecCastBadP(t2, subst))
          : null
      )
      : null
  );
}

/**
 * True when a type in `ts` makes a definite effect claim (`xa-gtyp-eff-claim-p`) or holds a bottom slot `"__err__"` in
 * a POSITIVE position (bound unification variables followed): a bottom slot claims its values never exist, which no
 * unknown or wider value satisfies, so every guard keeping a claiming type against `any` must keep bottom out too.
 */
export function xaGtypClaimBotP(ts: unknown, subst: unknown): unknown {
  return al_or(
    xaGtypEffClaimP(ts, subst, 0n),
    () => xaGtypBotPosLoop(xaGtypClaimPushPol(ts, true, null), subst, 0n, null)
  );
}

/**
 * Worker of `xa-gtyp-claim-bot-p` over `(type . positive-p)` items (a function type's parameters flip polarity, the
 * top-level bottom of an item counts only below the root), true on a positive `"__err__"` below the root.
 */
export function xaGtypBotPosLoop(stk: unknown, subst: unknown, n: unknown, seen: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const it = head(stk);
    const raw = head(it);
    const pos = tail(it);
    const mk = (
      (pairp(raw) && al_equal(head(raw), "uv") && pairp(tail(raw)))
        ? (al_str(xaGtypUvKey(nth(1n, raw))) + (al_truthy(pos) ? "+" : "-"))
        : null
    );
    const t0 = (((!(mk === null)) && (!(xaSbHasP(mk, seen) === null))) ? null : xaGtypDeref(raw, subst));
    const seen_2 = ((mk === null) ? seen : xaAvlPut(mk, true, seen));
    const rem = tail(stk);
    if ((n > (4n * xaGtypSizeLim()))) {
      return true;
    } else if ((pairp(t0) === null)) {
      if ((al_truthy(pos) && al_equal(t0, "__err__") && (n > 0n))) {
        return true;
      } else {
        return xaGtypBotPosLoop(rem, subst, (n + 1n), seen_2);
      }
    } else if (al_equal(head(t0), "fn")) {
      return xaGtypBotPosLoop(cons(cons(nth(2n, t0), pos), xaGtypClaimPushPol(nth(1n, t0), al_bool((!al_truthy(pos))), rem)), subst, (n + 1n), seen_2);
    } else if ((al_equal(head(t0), "g") || al_equal(head(t0), "m"))) {
      const lits = xaNthSafe(3n, t0);
      return xaGtypBotPosLoop(xaGtypClaimPushG(nth(1n, t0), nth(2n, t0), pos, 0n, subst, (pairp(lits) ? xaGtypClaimPushPol(lits, pos, rem) : rem)), subst, (n + 1n), seen_2);
    } else if (al_equal(head(t0), "h")) {
      const lits = xaNthSafe(2n, t0);
      return xaGtypBotPosLoop((pairp(lits) ? xaGtypClaimPushPol(lits, pos, rem) : rem), subst, (n + 1n), seen_2);
    } else if ((al_equal(head(t0), "or") || al_equal(head(t0), "values"))) {
      return xaGtypBotPosLoop(xaGtypClaimPushPol(nth(1n, t0), pos, rem), subst, (n + 1n), seen_2);
    } else if (al_equal(head(t0), "?")) {
      return xaGtypBotPosLoop(cons(cons(nth(1n, t0), pos), rem), subst, (n + 1n), seen_2);
    } else if (al_equal(head(t0), "u")) {
      return xaGtypBotPosLoop(cons(cons(nth(1n, t0), pos), cons(cons(nth(2n, t0), pos), rem)), subst, (n + 1n), seen_2);
    } else if (al_equal(head(t0), "vn")) {
      return xaGtypBotPosLoop(cons(cons(nth(2n, t0), pos), rem), subst, (n + 1n), seen_2);
    } else {
      return xaGtypBotPosLoop(rem, subst, (n + 1n), seen_2);
    }
  }
}

/**
 * True when unification variable key `key` is RIGID in `subst`: its binding was fixed by a receiver (it flowed into a
 * type holding bottom), so its bottom slots must stay empty and are never refilled.
 */
export function xaGtypRigidKeyP(key: unknown, subst: unknown): unknown {
  const rs = (subst.get(" ?rigid") ?? null);
  return (al_bool((!(rs === null))) && al_bool((!(xaSbHasP(key, rs) === null))));
}

/** `subst` with unification variable key `key` marked rigid (`xa-gtyp-rigid-key-p`). */
export function xaGtypRigidMark(key: unknown, subst: unknown): unknown {
  return xaAvlPut(" ?rigid", xaAvlPut(key, true, (subst.get(" ?rigid") ?? null)), subst);
}

/**
 * The binding key of the chain end of the raw term `r` when `r` is a bound, non-rigid unification variable whose binding
 * holds bottom (`xa-gtyp-has-bot-p`), else nil: such a FLEXIBLE binding only ever took values in, so a further value
 * refills its bottom slots (`xa-gtyp-bot-fill`).
 */
export function xaGtypFlexBotKey(r: unknown, subst: unknown): unknown {
  if ((pairp(r) &&
    al_equal(head(r), "uv") &&
    pairp(tail(r)) &&
    (!((subst.get(xaGtypUvKey(nth(1n, r))) ?? null) === null)))) {
    const key = xaGtypUvKey(nth(1n, xaGtypUvChainEnd(r, subst)));
    if (((xaGtypRigidKeyP(key, subst) === null) &&
      al_truthy(xaGtypHasBotP((subst.get(key) ?? null), subst)))) {
      return key;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** True when an invariant or contravariant argument of `("g"/"m" name args)` claims in either polarity, so a branch join or bare `let` annotation must keep that contract. */
export function xaGtypEffEraseArgsBadP(name: unknown, mode: unknown, args: unknown, idx: unknown, subst: unknown): unknown {
  if ((pairp(args) === null)) {
    return null;
  } else {
    const m = xaGtypInvModeAt(name, mode, idx, subst);
    if (((al_eq(m, sym("strict")) || al_eq(m, sym("contra"))) &&
      al_truthy(xaGtypEffClaimEitherP(head(args), subst)))) {
      return true;
    } else {
      return xaGtypEffEraseArgsBadP(name, mode, tail(args), (idx + 1n), subst);
    }
  }
}

/**
 * Wrapper testing whether collapsing `t1` (`("g"/"m" name args)` or `("vn" ...)`) to a bare type string discards an
 * invariant or contravariant definite effect claim, or a negative effect obligation its readers would see as `any`
 * (`xa-gtyp-erase-neg-p`, `(list pure-g)` as `list`, `(vec pure-g 1)` as `vec`).
 */
export function xaGtypEffEraseBadP(t1: unknown, subst: unknown): unknown {
  return al_or(
    (al_truthy(xaGtypVnP(t1)) ? xaGtypEffClaimNegP(nth(2n, t1), subst) : null),
    () => (
      pairp(t1)
        ? (
          (al_equal(head(t1), "g") || al_equal(head(t1), "m"))
            ? al_or(
              xaGtypEffEraseArgsBadP(nth(1n, t1), xaGtypInvMode(nth(1n, t1)), nth(2n, t1), 0n, subst),
              () => xaGtypEraseNegP(t1, subst)
            )
            : null
        )
        : null
    )
  );
}

/**
 * Binds every unbound unification variable inside expected type `t2` to `any` when an unknown actual meets it,
 * as when `(g x)` passes an `any` to the open parameter of `(lambda (y) y)`, or `(pick x r)` of
 * `(def (pick A) ((xs (list A)) (d A)) -> A ...)` an `any` or bare-`list` `x`. A variable that absorbed an unknown
 * value is `any` from then on, exactly as one meeting a heterogeneous slot is: binding it later to `(Router !pure)`
 * (here through `d`) would let every value it types, the unknown one included, pass for a pure router. A variable
 * already bound is left alone, except that a flexible binding holding bottom (`xa-gtyp-flex-bot-key`) has its bottom
 * slots refilled with `any`: `(pick (None) x)` with an unknown `x` is an `(Opt any)`, never an `(Opt __err__)`.
 */
export function xaGtypAbsorbUnkDeep(t2: unknown, subst: unknown): unknown {
  return xaGtypAbsorbDeepLoop([t2], subst, 0n);
}

/** Worker of `xa-gtyp-absorb-unk-deep` over a worklist of type terms (bounded by 4x `xa-gtyp-size-lim` nodes). */
export function xaGtypAbsorbDeepLoop(stk: unknown, subst: unknown, n: unknown): unknown {
  if ((stk === null)) {
    return subst;
  } else {
    const _c = xaGtypSizeChkIn(n, (4n * xaGtypSizeLim()), subst);
    const fk = xaGtypFlexBotKey(head(stk), subst);
    const subst_2 = (
      (fk === null)
        ? subst
        : xaAvlPut(
          fk,
          xaGtypResolveEval(xaGtypBotFill(null, (subst.get(fk) ?? null), subst), subst, null),
          subst
        )
    );
    const t0 = xaGtypDeref(head(stk), subst_2);
    const rem = tail(stk);
    if ((pairp(t0) === null)) {
      return xaGtypAbsorbDeepLoop(rem, subst_2, (n + 1n));
    } else if (al_equal(head(t0), "uv")) {
      return xaGtypAbsorbDeepLoop(rem, xaAvlPut(xaGtypUvKey(nth(1n, t0)), null, subst_2), (n + 1n));
    } else if ((al_equal(head(t0), "g") || al_equal(head(t0), "m"))) {
      const lits = xaNthSafe(3n, t0);
      return xaGtypAbsorbDeepLoop(xaRevPrepend(nth(2n, t0), (pairp(lits) ? xaRevPrepend(lits, rem) : rem)), subst_2, (n + 1n));
    } else if (al_equal(head(t0), "fn")) {
      return xaGtypAbsorbDeepLoop(cons(nth(2n, t0), xaRevPrepend(nth(1n, t0), rem)), subst_2, (n + 1n));
    } else if (al_equal(head(t0), "h")) {
      const lits = xaNthSafe(2n, t0);
      return xaGtypAbsorbDeepLoop((pairp(lits) ? xaRevPrepend(lits, rem) : rem), subst_2, (n + 1n));
    } else if ((al_equal(head(t0), "or") || al_equal(head(t0), "values"))) {
      return xaGtypAbsorbDeepLoop(xaRevPrepend(nth(1n, t0), rem), subst_2, (n + 1n));
    } else if (al_equal(head(t0), "?")) {
      return xaGtypAbsorbDeepLoop(cons(nth(1n, t0), rem), subst_2, (n + 1n));
    } else if (al_equal(head(t0), "u")) {
      return xaGtypAbsorbDeepLoop(cons(nth(1n, t0), cons(nth(2n, t0), rem)), subst_2, (n + 1n));
    } else if (al_equal(head(t0), "vn")) {
      return xaGtypAbsorbDeepLoop(cons(nth(2n, t0), rem), xaVluTxAbsorbSlot(nth(3n, t0), subst_2), (n + 1n));
    } else {
      return xaGtypAbsorbDeepLoop(rem, subst_2, (n + 1n));
    }
  }
}

/**
 * Name of the user nominal a resolved term refers to: the `"struct:<name>"` string a struct or ADT evaluates to
 * (`"data:"` / `"adt:"` too), the nominal code `"nt:<name>:<rk>"` of a newtype, or the head of a `("g" name args)`
 * application; else nil.
 */
export function xaGtypClaimNomName(t0: unknown): unknown {
  if (stringp(t0)) {
    const n = al_len(t0);
    if (((n > 7n) && al_truthy(stringEqAt(t0, 0n, "struct:")))) {
      return al_sub(t0, 7n, n);
    } else if (((n > 5n) && al_truthy(stringEqAt(t0, 0n, "data:")))) {
      return al_sub(t0, 5n, n);
    } else if (((n > 4n) && al_truthy(stringEqAt(t0, 0n, "adt:")))) {
      return al_sub(t0, 4n, n);
    } else if (al_truthy(xaNtCodeP(t0))) {
      return xaNtCodeName(t0);
    } else {
      return null;
    }
  } else if ((pairp(t0) && (al_equal(head(t0), "g") || al_equal(head(t0), "m")) && stringp(nth(1n, t0)))) {
    return nth(1n, t0);
  } else {
    return null;
  }
}

/**
 * True when the user nominal `t0` names is in the effect-claim table `xa-gtyp-init-dyn` seeds into `subst` under
 * `" ?eclaims"` (`xa-gtyp-claim-noms`): one of its declared fields, such as the `r` of
 * `(struct Holder2 (r (Router !pure)))`, makes a definite effect claim no type argument of it covers.
 */
export function xaGtypNomClaimP(t0: unknown, subst: unknown): unknown {
  return xaGtypNomTblClaimP(t0, " ?eclaims", subst);
}

/**
 * True when the user nominal `t0` names is in the NEGATIVE effect-claim table (`" ?enclaims"`): a declared field owes
 * an obligation its holder must supply, as `(struct Box (f (fn ((fn (i64) i64 !pure)) i64)))` makes every caller of
 * `f` pass a pure callback, so a Box escaping into `any` would let an index read hand `f` an impure one.
 */
export function xaGtypNomNegclaimP(t0: unknown, subst: unknown): unknown {
  return xaGtypNomTblClaimP(t0, " ?enclaims", subst);
}

/** The nominal claim read in polarity `pos`: the positive table for a positive item, the negative table otherwise. */
export function xaGtypNomPolClaimP(t0: unknown, pos: unknown, subst: unknown): unknown {
  if (al_truthy(pos)) {
    return xaGtypNomClaimP(t0, subst);
  } else {
    return xaGtypNomNegclaimP(t0, subst);
  }
}

/** True when the user nominal `t0` names is an entry of the claim table stored under `key` in `subst`. */
export function xaGtypNomTblClaimP(t0: unknown, key: unknown, subst: unknown): unknown {
  const tbl = ((subst === null) ? null : (subst.get(key) ?? null));
  return (
    (!(tbl === null))
      ? (() => {
        const nm = xaGtypClaimNomName(t0);
        return (al_bool((!(nm === null))) && al_bool((!((tbl.get(nm) ?? null) === null))));
      })()
      : null
  );
}

/**
 * True when rigid type parameter `nm` (or the root of a derived opaque pair) is marked effect-carrying in `subst`
 * (`" ?efftp"`, seeded by `xa-gtyp-init-dyn` for the generic re-check `xa-gtyp-eff-tp-recheck` runs on claiming calls).
 */
export function xaGtypTpMarkedP(nm: unknown, subst: unknown): unknown {
  const ms = ((subst === null) ? null : (subst.get(" ?efftp") ?? null));
  const root = xaGtypTpRootName(nm);
  return ((!(ms === null)) ? ((!(al_equal(root, ""))) ? xaSbHasP(root, ms) : null) : null);
}

/**
 * True when rigid type parameter `nm` (or the root of a derived opaque pair) is marked as owing a negative effect
 * obligation (`" ?effntp"`): the re-check of a generic a call instantiates with such a type, as `(launder pure-g)`.
 */
export function xaGtypTpNmarkedP(nm: unknown, subst: unknown): unknown {
  const ms = ((subst === null) ? null : (subst.get(" ?effntp") ?? null));
  const root = xaGtypTpRootName(nm);
  return ((!(ms === null)) ? ((!(al_equal(root, ""))) ? xaSbHasP(root, ms) : null) : null);
}

/** Joins two field-use variances in the lattice `'none < ('cov, 'contra) < 'inv` (`'invt`, invariant for type parameters but effect-transparent, normalizes to `'inv` at the parameter). */
export function xaGtypVarJoin(v1: unknown, v2: unknown): unknown {
  if (al_eq(v1, sym("none"))) {
    return v2;
  } else if (al_eq(v2, sym("none"))) {
    return v1;
  } else if (al_eq(v1, v2)) {
    return v1;
  } else {
    return sym("inv");
  }
}

/** Composes an enclosing polarity `outer` with a nested parameter variance `inner` (`contra * contra = cov`). */
export function xaGtypVarCompose(outer: unknown, inner: unknown): unknown {
  if ((al_eq(outer, sym("none")) || al_eq(inner, sym("none")))) {
    return sym("none");
  } else if ((al_eq(outer, sym("inv")) ||
    al_eq(inner, sym("inv")) ||
    al_eq(outer, sym("invt")) ||
    al_eq(inner, sym("invt")))) {
    return sym("inv");
  } else if (al_eq(outer, sym("cov"))) {
    return inner;
  } else if (al_eq(inner, sym("cov"))) {
    return outer;
  } else {
    return sym("cov");
  }
}

/** Builds a list of `n` `'none` entries as the initial variance vector for a generic struct or ADT. */
export function xaGtypTvarInitList(n: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xaGtypTvarInitList((n - 1n), cons(sym("none"), acc));
  }
}

/**
 * Collects `(name tparams raw-fields)` records for every generic `" ?typmeta:<name>"` in `st0` and seeds
 * `tbl` with all-`'none` variance lists, returning `(decls . tbl)`.
 */
export function xaGtypTvarDecls(keys: unknown, st0: unknown, decls: unknown, tbl: unknown): unknown {
  if ((keys === null)) {
    return cons(decls, tbl);
  } else {
    const k = head(keys);
    if ((stringp(k) && (al_len(k) > 10n) && al_truthy(stringEqAt(k, 0n, " ?typmeta:")))) {
      const tm = (st0.get(k) ?? null);
      const ntp = nth(0n, tm);
      if ((numberp(ntp) && (ntp > 0n))) {
        const nm = al_sub(k, 10n, al_len(k));
        const tps = nth(1n, tm);
        const raws = (al_truthy(xaNthSafe(3n, tm)) ? xaDataVarsRawTypes(nth(2n, tm), null) : nth(2n, tm));
        return xaGtypTvarDecls(tail(keys), st0, cons([nm, tps, raws], decls), xaAvlPut(nm, xaGtypTvarInitList(xaListLen(tps), null), tbl));
      } else {
        return xaGtypTvarDecls(tail(keys), st0, decls, tbl);
      }
    } else {
      return xaGtypTvarDecls(tail(keys), st0, decls, tbl);
    }
  }
}

/** Seeds a per-declaration parameter->variance AVL map from formal names `tps` and their current variances `vs`. */
export function xaGtypTvarVmapSeed(tps: unknown, vs: unknown, acc: unknown): unknown {
  if (((tps === null) || (vs === null))) {
    return acc;
  } else {
    return xaGtypTvarVmapSeed(tail(tps), tail(vs), xaAvlPut(head(tps), head(vs), acc));
  }
}

/** Reads back the ordered variance list for `tps` from `vmap`. */
export function xaGtypTvarVmapRead(tps: unknown, vmap: unknown, acc: unknown): unknown {
  if ((tps === null)) {
    return reverse(acc);
  } else {
    const hit = xaAvlGet(head(tps), vmap);
    return xaGtypTvarVmapRead(tail(tps), vmap, cons(((hit === null) ? sym("inv") : tail(hit)), acc));
  }
}

/** Pushes each raw type expression in `xs` onto worklist `rem` with polarity `pol` (skipping `'none`). */
export function xaGtypTvarPushPol(xs: unknown, pol: unknown, rem: unknown): unknown {
  if (((pairp(xs) === null) || al_eq(pol, sym("none")))) {
    return rem;
  } else {
    return xaGtypTvarPushPol(tail(xs), pol, cons(cons(head(xs), pol), rem));
  }
}

/**
 * Pushes arguments `args` of a user generic application using its current parameter variances `vs` composed
 * with `pol`, skipping positions whose composed variance is `'none`.
 */
export function xaGtypTvarPushNom(args: unknown, vs: unknown, pol: unknown, rem: unknown): unknown {
  if (((pairp(args) === null) || (pairp(vs) === null))) {
    return rem;
  } else {
    const p1 = xaGtypVarCompose(pol, head(vs));
    return xaGtypTvarPushNom(tail(args), tail(vs), pol, (al_eq(p1, sym("none")) ? rem : cons(cons(head(args), p1), rem)));
  }
}

/** Marks every parameter in `tps` as `'inv` (fail-closed fallback on worklist budget exhaustion). */
export function xaGtypTvarAllInv(tps: unknown, acc: unknown): unknown {
  if ((tps === null)) {
    return acc;
  } else {
    return xaGtypTvarAllInv(tail(tps), xaAvlPut(head(tps), sym("inv"), acc));
  }
}

/**
 * Explicit-stack walk over `(raw-type . polarity)` items updating `vmap` for one generic struct or ADT under
 * the current module variance table `tbl`. Builtin `pid` and mutable `!vec`/`!map` force `'inv`, `fn` params
 * flip polarity, immutable containers preserve polarity, and unknown nominals or budget overflow fail closed.
 */
export function xaGtypTvarWalk(stk: unknown, tps: unknown, tbl: unknown, vmap: unknown, n: unknown): unknown {
  if ((stk === null)) {
    return vmap;
  } else if ((n > (4n * xaGtypSizeLim()))) {
    return xaGtypTvarAllInv(tps, null);
  } else {
    const it = head(stk);
    const x = head(it);
    const pol = tail(it);
    const rem = tail(stk);
    if (((x === null) || al_eq(pol, sym("none")))) {
      return xaGtypTvarWalk(rem, tps, tbl, vmap, (n + 1n));
    } else if (symbolp(x)) {
      const low = stringDowncase(al_str(x));
      const hit = xaAvlGet(low, vmap);
      return xaGtypTvarWalk(rem, tps, tbl, (
        (hit === null)
          ? vmap
          : xaAvlPut(low, xaGtypVarJoin(tail(hit), (al_eq(pol, sym("invt")) ? sym("inv") : pol)), vmap)
      ), (n + 1n));
    } else if ((pairp(x) === null)) {
      return xaGtypTvarWalk(rem, tps, tbl, vmap, (n + 1n));
    } else if (al_truthy(xaEffListTargP(x))) {
      return xaGtypTvarWalk(xaGtypTvarPushPol(x, pol, rem), tps, tbl, vmap, (n + 1n));
    } else if ((al_truthy(xaProperListP(x)) && symbolp(head(x)))) {
      const hs = stringDowncase(al_str(head(x)));
      const args = tail(x);
      if (al_equal(hs, "fn")) {
        const fps = xaNthSafe(0n, args);
        const fret = xaNthSafe(1n, args);
        const feff = xaNthSafe(2n, args);
        const r1 = ((feff === null) ? rem : cons(cons(feff, (al_eq(pol, sym("invt")) ? sym("cov") : pol)), rem));
        const r2 = cons(cons(fret, pol), r1);
        const r3 = (
          al_truthy(xaProperListP(fps))
            ? xaGtypTvarPushPol(fps, xaGtypVarCompose(pol, sym("contra")), r2)
            : r2
        );
        return xaGtypTvarWalk(r3, tps, tbl, vmap, (n + 1n));
      } else if (al_truthy(xaStrIn(hs, "pid", "!vec", "!map"))) {
        return xaGtypTvarWalk(xaGtypTvarPushPol(args, sym("inv"), rem), tps, tbl, vmap, (n + 1n));
      } else if (al_truthy(xaStrIn(hs, "pair", "tuple", "future"))) {
        return xaGtypTvarWalk(xaGtypTvarPushPol(args, sym("invt"), rem), tps, tbl, vmap, (n + 1n));
      } else if (al_equal(hs, "map")) {
        return xaGtypTvarWalk(xaGtypTvarPushMap(args, pol, rem), tps, tbl, vmap, (n + 1n));
      } else if (al_truthy(xaStrIn(hs, "vec", "list", "pvec", "?", "or", "values"))) {
        return xaGtypTvarWalk(xaGtypTvarPushPol(args, pol, rem), tps, tbl, vmap, (n + 1n));
      } else if (al_truthy(xaStrIn(hs, "record", "!record"))) {
        return xaGtypTvarWalk(xaGtypTvarPushPol(xaRecRawFieldTypes(x), (al_equal(hs, "record") ? pol : sym("inv")), rem), tps, tbl, vmap, (n + 1n));
      } else if (al_equal(hs, "struct")) {
        return xaGtypTvarWalk(rem, tps, tbl, vmap, (n + 1n));
      } else {
        const hit = xaAvlGet(hs, tbl);
        if (((!(hit === null)) && al_equal(xaListLen(tail(hit)), xaListLen(args)))) {
          return xaGtypTvarWalk(xaGtypTvarPushNom(args, tail(hit), pol, rem), tps, tbl, vmap, (n + 1n));
        } else {
          return xaGtypTvarWalk(xaGtypTvarPushPol(args, sym("inv"), rem), tps, tbl, vmap, (n + 1n));
        }
      }
    } else {
      return xaGtypTvarWalk(cons(cons(head(x), sym("inv")), cons(cons(tail(x), sym("inv")), rem)), tps, tbl, vmap, (n + 1n));
    }
  }
}

/** One fixpoint pass over all generic struct/ADT declarations `decls`, returning `(changed-p . updated-tbl)`. */
export function xaGtypTvarPass(decls: unknown, tbl: unknown, changed: unknown): unknown {
  if ((decls === null)) {
    return cons(changed, tbl);
  } else {
    const d = head(decls);
    const nm = nth(0n, d);
    const tps = nth(1n, d);
    const raws = nth(2n, d);
    const old = tail(xaAvlGet(nm, tbl));
    const vmap0 = xaGtypTvarVmapSeed(tps, old, null);
    const vmap1 = xaGtypTvarWalk(xaGtypTvarPushPol(raws, sym("cov"), null), tps, tbl, vmap0, 0n);
    const cur = xaGtypTvarVmapRead(tps, vmap1, null);
    if (al_equal(cur, old)) {
      return xaGtypTvarPass(tail(decls), tbl, changed);
    } else {
      return xaGtypTvarPass(tail(decls), xaAvlPut(nm, cur, tbl), true);
    }
  }
}

/**
 * Iterates `xa-gtyp-tvar-pass` to a least fixpoint over the height-2 variance lattice (cycle-safe on recursive
 * and mutually recursive generic structs and ADTs).
 */
export function xaGtypTvarFix(decls: unknown, tbl: unknown): unknown {
  const r = xaGtypTvarPass(decls, tbl, null);
  if (al_truthy(head(r))) {
    return xaGtypTvarFix(decls, tail(r));
  } else {
    return tail(r);
  }
}

/**
 * Computes the field-use variance table (`name -> (v0 v1 ...)`) for all generic structs and ADTs in `st0`,
 * or `nil` when none exist.
 */
export function xaGtypTvarNoms(keys: unknown, st0: unknown): unknown {
  const dt = xaGtypTvarDecls(keys, st0, null, null);
  if ((head(dt) === null)) {
    return null;
  } else {
    return xaGtypTvarFix(head(dt), tail(dt));
  }
}

/** Returns `st0` with its generic struct/ADT field-use variance table stored under `" ?tvar"` when non-empty. */
export function xaGtypWithTvarNoms(keys: unknown, st0: unknown): unknown {
  const tbl = xaGtypTvarNoms(keys, st0);
  if ((tbl === null)) {
    return st0;
  } else {
    return mapPut(st0, " ?tvar", tbl);
  }
}

/**
 * `st0` with the positive and negative effect-claim tables of its user nominals (`xa-gtyp-claim-noms` over its
 * `keys`) under `" ?eclaims"` and `" ?enclaims"`, each stored when non-empty.
 */
export function xaGtypWithClaimNoms(keys: unknown, st0: unknown): unknown {
  const tbls = xaGtypClaimNoms(keys, st0);
  const st1 = ((head(tbls) === null) ? st0 : mapPut(st0, " ?eclaims", head(tbls)));
  if ((tail(tbls) === null)) {
    return st1;
  } else {
    return mapPut(st1, " ?enclaims", tail(tbls));
  }
}

/**
 * Effect-claim tables `(positive . negative)` (each `name -> t`, or nil) of the user nominals recorded in `st0`: a
 * struct or ADT whose declared field types make a definite effect claim by themselves in the positive reading
 * (`xa-gtyp-eff-claim-p`), or owe one in the negative reading (`xa-gtyp-eff-claim-neg-p`, as a field
 * `(fn ((fn (i64) i64 !pure)) i64)` does), with its own type parameters rigid and its effect parameters standing
 * for `!dyn` (its type arguments cover those), directly or through a field of another qualifying nominal; iterated
 * to a joint fixpoint over the finite set of declarations. A refined newtype claims positively from the start
 * (`xa-nt-refined-claims`): its predicate is erased like an effect, so no unknown value may be cast into it, and
 * every nominal, generic instantiation or function type holding one inherits the claim through the same guards.
 */
export function xaGtypClaimNoms(keys: unknown, st0: unknown): unknown {
  const decls = xaGtypClaimDecls(keys, st0, null);
  const tvtbl = xaSbGetVal(" ?tvar", st0);
  const rtbl = (al_truthy(xaSbHasP(" ?nt", st0)) ? xaNtRefinedClaims(keys, st0, null) : null);
  if ((decls === null)) {
    return cons(rtbl, null);
  } else {
    return xaGtypClaimFix(decls, rtbl, null, tvtbl);
  }
}

/**
 * `(name . field-types)` for every user nominal recorded under `" ?typmeta:<name>"` among `keys` of `st0` (an
 * ADT's variants flattened), its field types evaluated with `xa-gtyp-claim-tmap`.
 */
export function xaGtypClaimDecls(keys: unknown, st0: unknown, acc: unknown): unknown {
  if ((keys === null)) {
    return acc;
  } else {
    const k = head(keys);
    if ((stringp(k) && (al_len(k) > 10n) && al_truthy(stringEqAt(k, 0n, " ?typmeta:")))) {
      const tm = (st0.get(k) ?? null);
      const raws = (al_truthy(xaNthSafe(3n, tm)) ? xaDataVarsRawTypes(nth(2n, tm), null) : nth(2n, tm));
      const fts = xaGtypRawList(raws, xaGtypClaimTmap(nth(1n, tm), null), st0, null);
      return xaGtypClaimDecls(tail(keys), st0, ((fts === null) ? acc : cons(cons(al_sub(k, 10n, al_len(k)), fts), acc)));
    } else {
      return xaGtypClaimDecls(tail(keys), st0, acc);
    }
  }
}

/**
 * Type-parameter map of `xa-gtyp-claim-decls`: a type parameter stays a rigid `("tp" name)` and an effect
 * parameter `"!e"` reads as `!dyn`, so only the claims a declaration pins itself count.
 */
export function xaGtypClaimTmap(tps: unknown, acc: unknown): unknown {
  if ((pairp(tps) === null)) {
    return acc;
  } else if ((stringp(head(tps)) && (al_len(head(tps)) > 1n) && al_equal(al_at(head(tps), 0n), 33n))) {
    return xaGtypClaimTmap(tail(tps), xaAvlPut(head(tps), ["eff", 256n, null], acc));
  } else if (stringp(head(tps))) {
    return xaGtypClaimTmap(tail(tps), xaAvlPut(head(tps), ["tp", head(tps)], acc));
  } else {
    return xaGtypClaimTmap(tail(tps), acc);
  }
}

/**
 * Joint fixpoint of `xa-gtyp-claim-noms` over the positive table `ptbl` and the negative table `ntbl`: each pass reads
 * every pending declaration's fields both ways under the current tables, enters it into the table of each reading
 * that claims and keeps it pending until it is in both; a pass that enters nothing ends the iteration (at most two
 * per declaration, as the tables only grow). Returns `(ptbl . ntbl)`.
 */
export function xaGtypClaimFix(decls: unknown, ptbl: unknown, ntbl: unknown, tvtbl: unknown): unknown {
  const r = xaGtypClaimPass(decls, ptbl, ntbl, tvtbl, null, null);
  if (al_truthy(nth(0n, r))) {
    return xaGtypClaimFix(nth(3n, r), nth(1n, r), nth(2n, r), tvtbl);
  } else {
    return cons(ptbl, ntbl);
  }
}

/** One pass of `xa-gtyp-claim-fix`, returning `(moved-p ptbl ntbl pending)`. */
export function xaGtypClaimPass(decls: unknown, ptbl: unknown, ntbl: unknown, tvtbl: unknown, moved: unknown, pend: unknown): unknown {
  if ((decls === null)) {
    return [moved, ptbl, ntbl, pend];
  } else {
    const d = head(decls);
    const nm = head(d);
    const s0 = xaAvlPut(
      " ?enclaims",
      ntbl,
      xaAvlPut(" ?eclaims", ptbl, ((tvtbl === null) ? null : xaAvlPut(" ?tvar", tvtbl, null)))
    );
    const p0 = al_bool((!(xaSbGetVal(nm, ptbl) === null)));
    const n0 = al_bool((!(xaSbGetVal(nm, ntbl) === null)));
    const p1 = (al_truthy(p0) ? p0 : xaGtypEffClaimP(tail(d), s0, 0n));
    const n1 = (al_truthy(n0) ? n0 : xaGtypEffClaimPolP(xaGtypClaimPushPol(tail(d), null, null), s0, 0n));
    const moved1 = (
      al_truthy(moved)
        ? moved
        : al_or(
          (al_truthy(p1) ? al_bool((!al_truthy(p0))) : null),
          () => (al_truthy(n1) ? al_bool((!al_truthy(n0))) : null)
        )
    );
    return xaGtypClaimPass(tail(decls), ((al_truthy(p1) && (!al_truthy(p0))) ? xaAvlPut(nm, true, ptbl) : ptbl), ((al_truthy(n1) && (!al_truthy(n0))) ? xaAvlPut(nm, true, ntbl) : ntbl), tvtbl, moved1, ((al_truthy(p1) && al_truthy(n1)) ? pend : cons(d, pend)));
  }
}

/**
 * Type parameters among `tps` that a generic instantiation `tmap` binds (under `subst`) to a type making a definite
 * effect claim (`neg` nil), or to one owing a negative effect obligation (`neg` t, `xa-gtyp-eff-claim-neg-p`).
 */
export function xaGtypEffTpBound(tps: unknown, tmap: unknown, subst: unknown, acc: unknown, neg: unknown): unknown {
  if ((tps === null)) {
    return acc;
  } else {
    const hit = xaAvlGet(head(tps), tmap);
    const hot = (
      (!(hit === null))
        ? (
          (!(tail(hit) === null))
            ? (
              al_truthy(neg)
                ? xaGtypEffClaimNegP(tail(hit), subst)
                : xaGtypEffClaimP([tail(hit)], subst, 0n)
            )
            : null
        )
        : null
    );
    return xaGtypEffTpBound(tail(tps), tmap, subst, (al_truthy(hot) ? cons(head(tps), acc) : acc), neg);
  }
}

/**
 * Type parameters among `tps` through which a value can flow from the generic back to its caller, judged on the
 * generic's raw signature `ghit` (`(params . ret)`): those occurring in the result type, in a parameter of a
 * function-typed parameter, or anywhere inside a user nominal or `pid` (whose variance is not tracked). A generic
 * declaring no result type returns the type inferred for its body, `grhit` from `grtbl` (`xa-gtyp-inf-ret-tp-out-p`).
 * A parameter met only in plain argument positions such as `(xs (list A))` only receives values, so the body, which
 * sees it rigid, can never hand a forged one to code trusting its instantiation.
 */
export function xaGtypTpOutFilter(tps: unknown, ghit: unknown, grhit: unknown, acc: unknown): unknown {
  if ((tps === null)) {
    return reverse(acc);
  } else if (((ghit === null) ||
    al_truthy(xaGtypRawTpOutP(head(tps), cons(cons(tail(ghit), sym("pos")), xaGtypRawPolPush(head(ghit), sym("neg"), null)), 0n)) ||
    ((tail(ghit) === null) && al_truthy(xaGtypInfRetTpOutP(head(tps), grhit))))) {
    return xaGtypTpOutFilter(tail(tps), ghit, grhit, cons(head(tps), acc));
  } else {
    return xaGtypTpOutFilter(tail(tps), ghit, grhit, acc);
  }
}

/**
 * True when type parameter `nm` of a generic declaring no result type can flow back through the result inferred for
 * its body, `grhit` (rigid parameters read `("tp" nm)`): it occurs there at a positive or invariant position
 * (`xa-gtyp-res-tp-out-p`), or the inferred result is missing (`any`) or widened (`xa-gtyp-widened-p`), which fails
 * closed. `(def (sneak A) ((x A) (y any)) (mv-let ((r A)) y r))` returns its rigid `A` while declaring nothing.
 */
export function xaGtypInfRetTpOutP(nm: unknown, grhit: unknown): unknown {
  return (
    (grhit === null)
      ? true
      : al_or(xaGtypWidenedP(grhit), () => xaGtypResTpOutP(nm, [cons(grhit, sym("pos"))], 0n))
  );
}

/**
 * `xa-gtyp-raw-tp-out-p` over resolved type terms: true when the rigid parameter `("tp" nm)` occurs at a positive or
 * invariant position of the `(term . polarity)` worklist `stk`. A function type flips the polarity of its parameters,
 * the builtin immutable containers keep it, any other application (a user nominal, `pid`) is invariant, and an
 * unknown form or a budget past 4x `xa-gtyp-size-lim` answers true (fails closed). An unbound variable of an inferred
 * result is generalized at every call (`xa-gtyp-fresh-uvs-eval`), so it never carries the parameter.
 */
export function xaGtypResTpOutP(nm: unknown, stk: unknown, n: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else if ((n > (4n * xaGtypSizeLim()))) {
    return true;
  } else {
    const it = head(stk);
    const x = head(it);
    const pol = tail(it);
    const rem = tail(stk);
    if ((pairp(x) === null)) {
      return xaGtypResTpOutP(nm, rem, (n + 1n));
    } else if (al_equal(head(x), "tp")) {
      if (((!(al_eq(pol, sym("neg")))) && al_equal(xaGtypTpRootName(nth(1n, x)), nm))) {
        return true;
      } else {
        return xaGtypResTpOutP(nm, rem, (n + 1n));
      }
    } else if (al_truthy(xaStrIn(head(x), "uv", "eff"))) {
      return xaGtypResTpOutP(nm, rem, (n + 1n));
    } else if (al_equal(head(x), "fn")) {
      return xaGtypResTpOutP(nm, cons(cons(nth(2n, x), pol), xaGtypRawPolPush(nth(1n, x), xaGtypRawPolFlip(pol), rem)), (n + 1n));
    } else if ((al_equal(head(x), "g") || al_equal(head(x), "m"))) {
      const lits = xaNthSafe(3n, x);
      const p1 = (
        al_truthy(xaStrIn(nth(1n, x), "list", "vec", "pvec", "pair", "tuple", "map", "future"))
          ? pol
          : sym("both")
      );
      return xaGtypResTpOutP(nm, xaGtypRawPolPush(nth(2n, x), p1, (pairp(lits) ? xaGtypRawPolPush(lits, p1, rem) : rem)), (n + 1n));
    } else if (al_equal(head(x), "h")) {
      const lits = xaNthSafe(2n, x);
      return xaGtypResTpOutP(nm, (pairp(lits) ? xaGtypRawPolPush(lits, pol, rem) : rem), (n + 1n));
    } else if ((al_equal(head(x), "or") || al_equal(head(x), "values"))) {
      return xaGtypResTpOutP(nm, xaGtypRawPolPush(nth(1n, x), pol, rem), (n + 1n));
    } else if (al_equal(head(x), "?")) {
      return xaGtypResTpOutP(nm, cons(cons(nth(1n, x), pol), rem), (n + 1n));
    } else if (al_equal(head(x), "u")) {
      return xaGtypResTpOutP(nm, cons(cons(nth(1n, x), pol), cons(cons(nth(2n, x), pol), rem)), (n + 1n));
    } else if (al_equal(head(x), "vn")) {
      return xaGtypResTpOutP(nm, cons(cons(nth(2n, x), pol), rem), (n + 1n));
    } else {
      return true;
    }
  }
}

/** Pushes each raw type of `xs` with polarity `pol` (`'pos`, `'neg` or `'both`) onto `rem`. */
export function xaGtypRawPolPush(xs: unknown, pol: unknown, rem: unknown): unknown {
  if ((pairp(xs) === null)) {
    return rem;
  } else {
    return xaGtypRawPolPush(tail(xs), pol, cons(cons(head(xs), pol), rem));
  }
}

/** Flips a raw-type polarity across a function parameter (`'both` stays). */
export function xaGtypRawPolFlip(pol: unknown): unknown {
  if (al_eq(pol, sym("pos"))) {
    return sym("neg");
  } else if (al_eq(pol, sym("neg"))) {
    return sym("pos");
  } else {
    return sym("both");
  }
}

/**
 * True when type parameter `nm` occurs at a positive or invariant position of the `(raw-type . polarity)`
 * worklist `stk`; a budget past 4x `xa-gtyp-size-lim` answers true (fails closed).
 */
export function xaGtypRawTpOutP(nm: unknown, stk: unknown, n: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else if ((n > (4n * xaGtypSizeLim()))) {
    return true;
  } else {
    const it = head(stk);
    const x = head(it);
    const pol = tail(it);
    const rem = tail(stk);
    if (symbolp(x)) {
      if (((!(x === null)) && (!(al_eq(pol, sym("neg")))) && al_equal(stringDowncase(al_str(x)), nm))) {
        return true;
      } else {
        return xaGtypRawTpOutP(nm, rem, (n + 1n));
      }
    } else if (((pairp(x) === null) || (xaProperListP(x) === null))) {
      return xaGtypRawTpOutP(nm, rem, (n + 1n));
    } else if ((symbolp(head(x)) && al_equal(stringDowncase(al_str(head(x))), "fn"))) {
      const ps = xaNthSafe(1n, x);
      return xaGtypRawTpOutP(nm, cons(
        cons(xaNthSafe(2n, x), pol),
        (al_truthy(xaProperListP(ps)) ? xaGtypRawPolPush(ps, xaGtypRawPolFlip(pol), rem) : rem)
      ), (n + 1n));
    } else if ((symbolp(head(x)) &&
      al_truthy(xaStrIn(
        stringDowncase(al_str(head(x))),
        "list",
        "vec",
        "pvec",
        "pair",
        "tuple",
        "?",
        "or",
        "values",
        "map",
        "future"
      )))) {
      return xaGtypRawTpOutP(nm, xaGtypRawPolPush(tail(x), pol, rem), (n + 1n));
    } else {
      return xaGtypRawTpOutP(nm, xaGtypRawPolPush(x, sym("both"), rem), (n + 1n));
    }
  }
}

/** True when every type-parameter name in `tps` is in AVL set `done`. */
export function xaGtypStrListInAvlP(tps: unknown, done: unknown): unknown {
  if ((tps === null)) {
    return true;
  } else if (((done === null) || (xaSbHasP(head(tps), done) === null))) {
    return null;
  } else {
    return xaGtypStrListInAvlP(tail(tps), done);
  }
}

/**
 * Re-runs the generic checker over the body `frec` of `fn` with the type parameters in AVL set `tpavl` marked as
 * claiming (`" ?efftp"`, seeded into the substitution by `xa-gtyp-init-dyn`), so a body casting an unknown value into
 * one of them is refused, or with `neg` as owing a negative effect obligation (`" ?effntp"`), so a body letting one
 * escape into `any` is refused. A generic declaring no result type is checked against the result inferred for its body
 * (`grtbl`, its variables renamed apart by `xa-gtyp-fresh-uvs-eval`) unless that result is missing or widened. The set
 * is also kept as `" ?efftp-active:<fn>"` (`" ?effntp-active:<fn>"`), so polymorphic recursion re-checks only when it
 * marks a further parameter (at most `|tps|` nested re-checks per function and reading). Returns the sandbox work clock
 * `w`, advanced by the re-check when `state` has a budget.
 */
export function xaGtypEffTpRecheck(fn: unknown, frec: unknown, ghit: unknown, tpavl: unknown, neg: unknown, state: unknown, w: unknown): unknown {
  const st0a = al_vec_ref(state, 3n);
  const funs = al_vec_ref(state, 1n);
  const grtbl = al_vec_ref(state, 5n);
  const wlim = al_vec_ref(state, 8n);
  const st0 = (
    al_truthy(neg)
      ? xaSbPut(
        " ?efftp",
        null,
        xaSbPut(" ?effntp", tpavl, xaSbPut((" ?effntp-active:" + fn), tpavl, st0a))
      )
      : xaSbPut(" ?effntp", null, xaSbPut(" ?efftp", tpavl, xaSbPut((" ?efftp-active:" + fn), tpavl, st0a)))
  );
  const rawps = head(ghit);
  const fntps = xaSbGetVal((" ?gfntp:" + fn), st0);
  const sktmap = xaGtypRetOnlyTmap(fn, rawps, st0, ((fntps === null) ? null : xaGtypSkolemTmap(fntps, null)));
  const ptypes = xaRestFixPtypes(fn, st0, xaGtypRawList(rawps, sktmap, st0, null));
  const dyni = xaGtypWithFn(fn, xaGtypInitDyn(st0, wlim, w));
  const gret = ((tail(ghit) === null) ? xaSbGetVal(fn, grtbl) : null);
  const gfr = (
    ((gret === null) || al_truthy(xaGtypWidenedP(gret)))
      ? null
      : xaGtypFreshUvsEval(gret, null, null, null, tail(dyni))
  );
  const ret = ((!(tail(ghit) === null)) ? xaGtypRawEval(tail(ghit), sktmap, st0, null) : ((gfr === null) ? null : nth(0n, gfr)));
  const env0 = xaGtypEnvBindParams(nth(2n, frec), ptypes, cons(null, null));
  const msets = xaSbGetVal(" ?gtyp-msets", st0);
  const st = xaGtypMakeState(
    fn,
    funs,
    al_vec_ref(state, 2n),
    st0,
    ((msets === null) ? null : (msets.get(fn) ?? null)),
    grtbl,
    null,
    sktmap,
    wlim
  );
  const dyn0 = xaGtypChkLoop(
    xaGtypChkPushSeq(nth(3n, frec), env0, ret, null),
    st,
    ((gfr === null) ? dyni : cons(head(dyni), nth(2n, gfr)))
  );
  const dyn = xaGtypEffTpDrain(st, dyn0);
  if ((wlim === null)) {
    return w;
  } else {
    return tail(dyn);
  }
}

/**
 * At an instantiation `tmap` of generic module function `hn` with type parameters `tps`, re-checks the body
 * (`xa-gtyp-eff-tp-recheck`) for the parameters a value can flow back through (`xa-gtyp-tp-out-filter`) that the
 * instantiation binds to a claiming type (`xa-gtyp-eff-tp-bound`), and for every parameter it binds to a type owing a
 * negative effect obligation (a value of it flows into the body, which must not hand it to `any`), each unless all of
 * them are already active for `hn`. A body the module does not hold, as for a generic imported from a separately
 * compiled unit, cannot be re-checked, so such an instantiation is refused (fail closed). Skipped while return types
 * are inferred. Returns `dyn`, its work clock advanced in a sandbox.
 */
export function xaGtypEffTpChkCall(hn: unknown, tps: unknown, tmap: unknown, state: unknown, dyn: unknown): unknown {
  if (((tps === null) || (!(al_vec_ref(state, 6n) === null)))) {
    return dyn;
  } else {
    const st0 = al_vec_ref(state, 3n);
    const ghit = xaSbGetVal((" ?gfn:" + hn), st0);
    const grhit = (((ghit === null) || (!(tail(ghit) === null))) ? null : xaSbGetVal(hn, al_vec_ref(state, 5n)));
    const bound = (
      (ghit === null)
        ? null
        : xaGtypEffTpBound(xaGtypTpOutFilter(tps, ghit, grhit, null), tmap, head(dyn), null, null)
    );
    const nbound = ((ghit === null) ? null : xaGtypEffTpBound(tps, tmap, head(dyn), null, true));
    const funs = al_vec_ref(state, 1n);
    const frec = ((funs === null) ? null : (funs.get(hn) ?? null));
    if (((bound === null) && (nbound === null))) {
      return dyn;
    } else if (((frec === null) || (nth(3n, frec) === null))) {
      throw new Error(("Capability error in " + (al_vec_ref(state, 0n) + (": generic " + (hn + (" is defined in a separately compiled unit, so its body cannot be re-checked for the " + "effect-carrying instantiation of its type parameters; compile the units together"))))));
    } else {
      return xaGtypEffTpRecheckIf(hn, frec, ghit, nbound, true, state, xaGtypEffTpRecheckIf(hn, frec, ghit, bound, null, state, dyn));
    }
  }
}

/**
 * Re-checks generic `hn` (`xa-gtyp-eff-tp-recheck`) with its type parameters `bound` marked claiming (`neg` nil) or
 * as owing a negative obligation (`neg` t), unless all of them are already active for `hn` in that reading; a length
 * or row variable instantiated under `xa-gtyp-lr-key` is marked by its own name, the one its body reads. Returns
 * `dyn`, its work clock advanced in a sandbox.
 */
export function xaGtypEffTpRecheckIf(hn: unknown, frec: unknown, ghit: unknown, bound0: unknown, neg: unknown, state: unknown, dyn: unknown): unknown {
  if ((bound0 === null)) {
    return dyn;
  } else {
    const bound = xaGtypLrPlainList(bound0, null);
    const prev = xaSbGetVal(((al_truthy(neg) ? " ?effntp-active:" : " ?efftp-active:") + hn), al_vec_ref(state, 3n));
    if (al_truthy(xaGtypStrListInAvlP(bound, prev))) {
      return dyn;
    } else {
      const w = xaGtypEffTpRecheck(hn, frec, ghit, xaStrListToAvl(bound, prev), neg, state, tail(dyn));
      if ((al_vec_ref(state, 8n) === null)) {
        return dyn;
      } else {
        return cons(head(dyn), w);
      }
    }
  }
}

/**
 * `dyn` with an instantiation `tmap` of generic `nm` (type parameters `tps`), a direct call or a first-class
 * reference, recorded under `" ?efftp-refs"` in its substitution, so `xa-gtyp-eff-tp-drain` re-checks the body
 * against the bindings the instantiation has once the enclosing body is fully unified: `(funcall sneak r1 r2)`
 * binds `A` only after the reference is typed, and an empty `(vec)` argument may be bound to `(vec (Router !pure))`
 * by a later use.
 */
export function xaGtypEffTpNoteRef(nm: unknown, tps: unknown, tmap: unknown, state: unknown, dyn: unknown): unknown {
  if (((tps === null) || (!(al_vec_ref(state, 6n) === null)))) {
    return dyn;
  } else {
    const s0 = head(dyn);
    const old = ((s0 === null) ? null : (s0.get(" ?efftp-refs") ?? null));
    return cons(xaAvlPut(" ?efftp-refs", cons([nm, tps, tmap], old), s0), tail(dyn));
  }
}

/**
 * Re-checks every generic instantiation recorded in `dyn` (`xa-gtyp-eff-tp-note-ref`: direct calls and first-class
 * references) against the bindings it has at the end of the enclosing body.
 */
export function xaGtypEffTpDrain(state: unknown, dyn: unknown): unknown {
  const refs = ((head(dyn) === null) ? null : (head(dyn).get(" ?efftp-refs") ?? null));
  if (((refs === null) || (!(al_vec_ref(state, 6n) === null)))) {
    return dyn;
  } else {
    return xaGtypEffTpDrainLoop(refs, state, dyn);
  }
}

/** Worker of `xa-gtyp-eff-tp-drain`. */
export function xaGtypEffTpDrainLoop(refs: unknown, state: unknown, dyn: unknown): unknown {
  if ((refs === null)) {
    return dyn;
  } else {
    const r = head(refs);
    return xaGtypEffTpDrainLoop(tail(refs), state, xaGtypEffTpChkCall(nth(0n, r), nth(1n, r), nth(2n, r), state, dyn));
  }
}

/**
 * The recorded generic references among `refs` whose instantiation shares a variable of a `let`-polymorphic
 * binding (an unbound variable with id >= `bgid`, at any depth: `xa-gtyp-has-uv-ge-deep-p`), which
 * `xa-gtyp-bind-val-type` keeps with the binding.
 */
export function xaGtypEffRefsGe(refs: unknown, bgid: unknown, subst: unknown, acc: unknown): unknown {
  if ((refs === null)) {
    return acc;
  } else {
    const r = head(refs);
    return xaGtypEffRefsGe(tail(refs), bgid, subst, (
      al_truthy(xaGtypHasUvGeDeepP(xaGtypTmapVals(nth(1n, r), nth(2n, r), null), bgid, subst, 0n))
        ? cons(r, acc)
        : acc
    ));
  }
}

/**
 * `xa-gtyp-has-uv-ge-p` over every constructor that can hold a variable, the literal element types of `"g"` and
 * `"h"` terms and the element of a length-indexed vector (`(sneak (vec x x) z)` binds `A` to `("vn" "vec" x 2)`)
 * included: true when a term of `stk` holds an unbound variable with id >= `min_gid`. A budget past 4x
 * `xa-gtyp-size-lim` nodes answers true (fails closed).
 */
export function xaGtypHasUvGeDeepP(stk: unknown, min_gid: unknown, subst: unknown, n: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const t0 = xaGtypDeref(head(stk), subst);
    const rem = tail(stk);
    if ((n > (4n * xaGtypSizeLim()))) {
      return true;
    } else if ((pairp(t0) === null)) {
      return xaGtypHasUvGeDeepP(rem, min_gid, subst, (n + 1n));
    } else if (al_equal(head(t0), "uv")) {
      if ((nth(1n, t0) >= min_gid)) {
        return true;
      } else {
        return xaGtypHasUvGeDeepP(rem, min_gid, subst, (n + 1n));
      }
    } else if ((al_equal(head(t0), "g") || al_equal(head(t0), "m"))) {
      const lits = xaNthSafe(3n, t0);
      return xaGtypHasUvGeDeepP(xaRevPrepend(nth(2n, t0), (pairp(lits) ? xaRevPrepend(lits, rem) : rem)), min_gid, subst, (n + 1n));
    } else if (al_equal(head(t0), "fn")) {
      return xaGtypHasUvGeDeepP(cons(nth(2n, t0), xaRevPrepend(nth(1n, t0), rem)), min_gid, subst, (n + 1n));
    } else if (al_equal(head(t0), "h")) {
      const lits = xaNthSafe(2n, t0);
      return xaGtypHasUvGeDeepP((pairp(lits) ? xaRevPrepend(lits, rem) : rem), min_gid, subst, (n + 1n));
    } else if ((al_equal(head(t0), "or") || al_equal(head(t0), "values"))) {
      return xaGtypHasUvGeDeepP(xaRevPrepend(nth(1n, t0), rem), min_gid, subst, (n + 1n));
    } else if (al_equal(head(t0), "?")) {
      return xaGtypHasUvGeDeepP(cons(nth(1n, t0), rem), min_gid, subst, (n + 1n));
    } else if (al_equal(head(t0), "u")) {
      return xaGtypHasUvGeDeepP(cons(nth(1n, t0), cons(nth(2n, t0), rem)), min_gid, subst, (n + 1n));
    } else if (al_equal(head(t0), "vn")) {
      return xaGtypHasUvGeDeepP(cons(nth(2n, t0), rem), min_gid, subst, (n + 1n));
    } else {
      return xaGtypHasUvGeDeepP(rem, min_gid, subst, (n + 1n));
    }
  }
}

/** Values of `tmap` for the names `tps`. */
export function xaGtypTmapVals(tps: unknown, tmap: unknown, acc: unknown): unknown {
  if ((tps === null)) {
    return acc;
  } else {
    const h = xaAvlGet(head(tps), tmap);
    return xaGtypTmapVals(tail(tps), tmap, ((h === null) ? acc : cons(tail(h), acc)));
  }
}

/**
 * Re-records the generic references `refs` a `let`-polymorphic binding kept for one use of it, renaming their
 * instantiation variables through `uvmap` to the use's fresh copies.
 */
export function xaGtypEffRemapRefs(refs: unknown, uvmap: unknown, subst: unknown, acc: unknown): unknown {
  if ((refs === null)) {
    return acc;
  } else {
    const r = head(refs);
    const tps = nth(1n, r);
    const ntmap = xaGtypEffRemapTmap(tps, nth(2n, r), uvmap, subst, null);
    return xaGtypEffRemapRefs(tail(refs), uvmap, subst, cons([nth(0n, r), tps, ntmap], acc));
  }
}

/**
 * Renames each type parameter's binding in `tmap` through `uvmap` (keys are printed variable ids) at any depth
 * (`xa-gtyp-uv-rename`): `(sneak (list x) z)` in a `let`-polymorphic lambda binds `A` to `("g" "list" (x))`, whose
 * `x` must become the use's fresh copy too, or the use's bindings never reach the re-check.
 */
export function xaGtypEffRemapTmap(tps: unknown, tmap: unknown, uvmap: unknown, subst: unknown, acc: unknown): unknown {
  if ((tps === null)) {
    return acc;
  } else {
    const k = head(tps);
    const h = xaAvlGet(k, tmap);
    const nv = ((h === null) ? null : xaGtypUvRename(tail(h), uvmap, subst));
    return xaGtypEffRemapTmap(tail(tps), tmap, uvmap, subst, xaAvlPut(k, nv, acc));
  }
}

/**
 * Type `t0`, resolved under `subst`, with every unbound unification variable that `uvmap` renames (keys are printed
 * variable ids) replaced by its copy wherever it occurs: the renamings are added to `subst` as bindings of the old
 * variables (`xa-gtyp-uv-ren-subst`), which `xa-gtyp-resolve-eval` then substitutes through every constructor.
 */
export function xaGtypUvRename(t0: unknown, uvmap: unknown, subst: unknown): unknown {
  if ((t0 === null)) {
    return null;
  } else {
    return xaGtypResolveEval(t0, xaGtypUvRenSubst([t0], uvmap, subst, subst, 0n), null);
  }
}

/**
 * `ren` (initially `subst`) extended with a binding of each unbound variable reachable from the terms of `stk`
 * under `subst` that `uvmap` renames, to its copy (bounded by 4x `xa-gtyp-size-lim` visited nodes).
 */
export function xaGtypUvRenSubst(stk: unknown, uvmap: unknown, subst: unknown, ren: unknown, n: unknown): unknown {
  if ((stk === null)) {
    return ren;
  } else {
    const _c = xaGtypSizeChk(n, (4n * xaGtypSizeLim()));
    const t0 = xaGtypDeref(head(stk), subst);
    const rem = tail(stk);
    if ((pairp(t0) === null)) {
      return xaGtypUvRenSubst(rem, uvmap, subst, ren, (n + 1n));
    } else if (al_equal(head(t0), "uv")) {
      const uh = xaAvlGet(al_str(nth(1n, t0)), uvmap);
      return xaGtypUvRenSubst(rem, uvmap, subst, ((uh === null) ? ren : xaAvlPut(xaGtypUvKey(nth(1n, t0)), tail(uh), ren)), (n + 1n));
    } else if ((al_equal(head(t0), "g") || al_equal(head(t0), "m"))) {
      const lits = xaNthSafe(3n, t0);
      return xaGtypUvRenSubst(xaRevPrepend(nth(2n, t0), (pairp(lits) ? xaRevPrepend(lits, rem) : rem)), uvmap, subst, ren, (n + 1n));
    } else if (al_equal(head(t0), "fn")) {
      return xaGtypUvRenSubst(cons(nth(2n, t0), xaRevPrepend(nth(1n, t0), rem)), uvmap, subst, ren, (n + 1n));
    } else if (al_equal(head(t0), "h")) {
      const lits = xaNthSafe(2n, t0);
      return xaGtypUvRenSubst((pairp(lits) ? xaRevPrepend(lits, rem) : rem), uvmap, subst, ren, (n + 1n));
    } else if ((al_equal(head(t0), "or") || al_equal(head(t0), "values"))) {
      return xaGtypUvRenSubst(xaRevPrepend(nth(1n, t0), rem), uvmap, subst, ren, (n + 1n));
    } else if (al_equal(head(t0), "?")) {
      return xaGtypUvRenSubst(cons(nth(1n, t0), rem), uvmap, subst, ren, (n + 1n));
    } else if (al_equal(head(t0), "u")) {
      return xaGtypUvRenSubst(cons(nth(1n, t0), cons(nth(2n, t0), rem)), uvmap, subst, ren, (n + 1n));
    } else if (al_equal(head(t0), "vn")) {
      return xaGtypUvRenSubst(cons(nth(2n, t0), rem), uvmap, subst, ren, (n + 1n));
    } else {
      return xaGtypUvRenSubst(rem, uvmap, subst, ren, (n + 1n));
    }
  }
}

/**
 * Pushes `(src . target_i)` pairs for every expected slot in `ys`, so one actual element type is checked
 * against each slot of a wider expected tuple (`(vec T N)` widening to an N-slot tuple).
 */
export function xaGtypPushOneToAll(src: unknown, ys: unknown, stk: unknown): unknown {
  if ((ys === null)) {
    return stk;
  } else {
    return xaGtypPushOneToAll(src, tail(ys), cons(cons(src, head(ys)), stk));
  }
}

/** Pushes `(elem_i . target)` pairs for every element of `xs` onto constraint stack `stk` (used for tuple-to-vec checks). */
export function xaGtypPushAllToOne(xs: unknown, target: unknown, stk: unknown): unknown {
  if ((xs === null)) {
    return stk;
  } else {
    return xaGtypPushAllToOne(tail(xs), target, cons(cons(head(xs), target), stk));
  }
}

/** Tests whether a type term is a `vecp`-refined rigid type parameter `("tp" name "vec")`. */
export function xaGtypVecTpP(tp: unknown): unknown {
  return al_equal(xaGtypTpRefKind(tp), "vec");
}

/** Tests if a type requires only the outer vector kind and makes no claim about its elements. */
export function xaGtypVecAnyP(tp: unknown, subst: unknown): unknown {
  return (
    al_equal(tp, "vec") ||
    (
      pairp(tp) &&
      (
        al_equal(head(tp), "g") &&
        (al_equal(nth(1n, tp), "vec") && al_bool((xaGtypDeref(head(nth(2n, tp)), subst) === null)))
      )
    )
  );
}

/**
 * Reports whether a type term contains any flow-refined rigid parameter `("tp" name kind)` or a
 * heterogeneous list type that records its element types.
 */
export function xaGtypHasVecTpP(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const t0 = head(stk);
    const rem = tail(stk);
    if ((!pairp(t0))) {
      return xaGtypHasVecTpP(rem);
    } else if ((!(xaGtypTpRefKind(t0) === null))) {
      return true;
    } else if ((al_equal(head(t0), "g") || al_equal(head(t0), "m"))) {
      const s1 = xaRevPrepend(nth(2n, t0), rem);
      const lits = xaNthSafe(3n, t0);
      const s2 = (pairp(lits) ? xaRevPrepend(lits, s1) : s1);
      return xaGtypHasVecTpP(s2);
    } else if (al_equal(head(t0), "h")) {
      const lits = xaNthSafe(2n, t0);
      if ((pairp(lits) === null)) {
        return xaGtypHasVecTpP(rem);
      } else if (al_equal(nth(1n, t0), "list")) {
        return true;
      } else {
        return xaGtypHasVecTpP(xaRevPrepend(lits, rem));
      }
    } else if (al_equal(head(t0), "values")) {
      return xaGtypHasVecTpP(xaRevPrepend(nth(1n, t0), rem));
    } else if (al_equal(head(t0), "or")) {
      return xaGtypHasVecTpP(xaRevPrepend(nth(1n, t0), rem));
    } else if (al_equal(head(t0), "?")) {
      return xaGtypHasVecTpP(cons(nth(1n, t0), rem));
    } else if (al_equal(head(t0), "fn")) {
      return xaGtypHasVecTpP(cons(nth(2n, t0), xaRevPrepend(nth(1n, t0), rem)));
    } else if (al_equal(head(t0), "u")) {
      return xaGtypHasVecTpP(cons(nth(1n, t0), cons(nth(2n, t0), rem)));
    } else if (al_equal(head(t0), "vn")) {
      return xaGtypHasVecTpP(cons(nth(2n, t0), rem));
    } else {
      return xaGtypHasVecTpP(rem);
    }
  }
}

/**
 * Explicit-stack worker replacing every flow-refined `("tp" name kind)` with `("tp" name)` inside a compound type
 * term and dropping the recorded element types of heterogeneous lists, preserving `"fn"` effect annotations, `"?"` /
 * `"values"` flags, and `"g"` / `"h"` vector literal slot lists.
 */
export function xaGtypStripVecTpEv(t0: unknown, kstk: unknown): unknown {
  if ((!pairp(t0))) {
    return xaGtypStripVecTpCont(t0, kstk);
  } else if ((!(xaGtypTpRefKind(t0) === null))) {
    return xaGtypStripVecTpCont(["tp", nth(1n, t0)], kstk);
  } else if ((al_equal(head(t0), "g") || al_equal(head(t0), "m"))) {
    const as = nth(2n, t0);
    const lits = xaNthSafe(3n, t0);
    if ((as === null)) {
      if (pairp(lits)) {
        return xaGtypStripVecTpEv(head(lits), cons([7n, head(t0), nth(1n, t0), null, null, tail(lits)], kstk));
      } else {
        return xaGtypStripVecTpCont(t0, kstk);
      }
    } else {
      return xaGtypStripVecTpEv(head(as), cons([0n, head(t0), nth(1n, t0), null, tail(as), lits], kstk));
    }
  } else if ((al_equal(head(t0), "h") && al_equal(nth(1n, t0), "list"))) {
    return xaGtypStripVecTpCont(xaGtypStripHetList(t0), kstk);
  } else if ((al_equal(head(t0), "h") && pairp(xaNthSafe(2n, t0)))) {
    const lits = nth(2n, t0);
    return xaGtypStripVecTpEv(head(lits), cons([8n, nth(1n, t0), null, tail(lits), xaGtypHetObl(t0)], kstk));
  } else if ((al_equal(head(t0), "values") && pairp(nth(1n, t0)))) {
    const ts = nth(1n, t0);
    const expl = xaNthSafe(2n, t0);
    return xaGtypStripVecTpEv(head(ts), cons([5n, null, tail(ts), expl], kstk));
  } else if (al_truthy(xaGtypOrP(t0))) {
    const ms = nth(1n, t0);
    return xaGtypStripVecTpEv(head(ms), cons([9n, null, tail(ms), xaNthSafe(2n, t0)], kstk));
  } else if (al_equal(head(t0), "?")) {
    return xaGtypStripVecTpEv(nth(1n, t0), cons([6n, xaNthSafe(2n, t0)], kstk));
  } else if (al_equal(head(t0), "fn")) {
    const ps = nth(1n, t0);
    const rt = nth(2n, t0);
    const feff = xaGtypFnEff(t0);
    if ((ps === null)) {
      return xaGtypStripVecTpEv(rt, cons([2n, null, feff], kstk));
    } else {
      return xaGtypStripVecTpEv(head(ps), cons([1n, null, tail(ps), rt, feff], kstk));
    }
  } else if (al_equal(head(t0), "u")) {
    return xaGtypStripVecTpEv(nth(1n, t0), cons([3n, nth(2n, t0)], kstk));
  } else if (al_equal(head(t0), "vn")) {
    return xaGtypStripVecTpEv(nth(2n, t0), cons([10n, nth(1n, t0), nth(3n, t0), xaNthSafe(4n, t0)], kstk));
  } else {
    return xaGtypStripVecTpCont(t0, kstk);
  }
}

/** Continuation dispatcher for `xa-gtyp-strip-vec-tp-ev`. */
export function xaGtypStripVecTpCont(val: unknown, kstk: unknown): unknown {
  if ((kstk === null)) {
    return val;
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const kind = head(fr);
    if (al_equal(kind, 0n)) {
      const ndone = cons(val, nth(3n, fr));
      const rest = nth(4n, fr);
      const lits = nth(5n, fr);
      if ((rest === null)) {
        const rargs = reverse(ndone);
        if (pairp(lits)) {
          return xaGtypStripVecTpEv(head(lits), cons([7n, nth(1n, fr), nth(2n, fr), rargs, null, tail(lits)], rem));
        } else if ((!(lits === null))) {
          return xaGtypStripVecTpCont([nth(1n, fr), nth(2n, fr), rargs, lits], rem);
        } else {
          return xaGtypStripVecTpCont([nth(1n, fr), nth(2n, fr), rargs], rem);
        }
      } else {
        return xaGtypStripVecTpEv(head(rest), cons([0n, nth(1n, fr), nth(2n, fr), ndone, tail(rest), lits], rem));
      }
    } else if (al_equal(kind, 1n)) {
      const ndone = cons(val, nth(1n, fr));
      const rest = nth(2n, fr);
      if ((rest === null)) {
        return xaGtypStripVecTpEv(nth(3n, fr), cons([2n, reverse(ndone), nth(4n, fr)], rem));
      } else {
        return xaGtypStripVecTpEv(head(rest), cons([1n, ndone, tail(rest), nth(3n, fr), nth(4n, fr)], rem));
      }
    } else if (al_equal(kind, 2n)) {
      return xaGtypStripVecTpCont(xaGtypMkFn(nth(1n, fr), val, nth(2n, fr)), rem);
    } else if (al_equal(kind, 3n)) {
      return xaGtypStripVecTpEv(nth(1n, fr), cons([4n, val], rem));
    } else if (al_equal(kind, 4n)) {
      return xaGtypStripVecTpCont(["u", nth(1n, fr), val], rem);
    } else if (al_equal(kind, 5n)) {
      const ndone = cons(val, nth(1n, fr));
      const rest = nth(2n, fr);
      const expl = nth(3n, fr);
      if ((rest === null)) {
        return xaGtypStripVecTpCont((al_truthy(expl) ? ["values", reverse(ndone), true] : ["values", reverse(ndone)]), rem);
      } else {
        return xaGtypStripVecTpEv(head(rest), cons([5n, ndone, tail(rest), expl], rem));
      }
    } else if (al_equal(kind, 6n)) {
      return xaGtypStripVecTpCont(xaGtypMkOptK(val, nth(1n, fr)), rem);
    } else if (al_equal(kind, 7n)) {
      const ndone = cons(val, nth(4n, fr));
      const rest = nth(5n, fr);
      if ((rest === null)) {
        return xaGtypStripVecTpCont([nth(1n, fr), nth(2n, fr), nth(3n, fr), reverse(ndone)], rem);
      } else {
        return xaGtypStripVecTpEv(head(rest), cons([7n, nth(1n, fr), nth(2n, fr), nth(3n, fr), ndone, tail(rest)], rem));
      }
    } else if (al_equal(kind, 9n)) {
      const ndone = cons(val, nth(1n, fr));
      const rest = nth(2n, fr);
      const inf = nth(3n, fr);
      if ((rest === null)) {
        return xaGtypStripVecTpCont(xaGtypMkOrK(reverse(ndone), inf), rem);
      } else {
        return xaGtypStripVecTpEv(head(rest), cons([9n, ndone, tail(rest), inf], rem));
      }
    } else if (al_equal(kind, 10n)) {
      return xaGtypStripVecTpCont(xaGtypMkVnK(nth(1n, fr), val, nth(2n, fr), nth(3n, fr)), rem);
    } else {
      const ndone = cons(val, nth(2n, fr));
      const rest = nth(3n, fr);
      if ((rest === null)) {
        return xaGtypStripVecTpCont(xaGtypMkH(nth(1n, fr), reverse(ndone), nth(4n, fr)), rem);
      } else {
        return xaGtypStripVecTpEv(head(rest), cons([8n, nth(1n, fr), ndone, tail(rest), nth(4n, fr)], rem));
      }
    }
  }
}

/**
 * Strips flow-sensitive predicate refinements from rigid `"tp"` parameters before storing into `subst` or containers,
 * together with the element types a heterogeneous list literal records: a type variable or container slot
 * may later hold other lists, which those element types would not cover. The obligations stay (slot 3).
 */
export function xaGtypStripVecTp(tp: unknown): unknown {
  if ((!pairp(tp))) {
    return tp;
  } else if ((al_equal(head(tp), "h") && al_equal(nth(1n, tp), "list"))) {
    if ((tail(tail(tp)) === null)) {
      return tp;
    } else {
      return xaGtypStripHetList(tp);
    }
  } else if ((!(xaGtypTpRefKind(tp) === null))) {
    return ["tp", nth(1n, tp)];
  } else if (al_truthy(xaGtypHasVecTpP([tp]))) {
    return xaGtypStripVecTpEv(tp, null);
  } else {
    return tp;
  }
}

/**
 * Element-less form of a heterogeneous list type `h` for a type-variable or container slot: its recorded element
 * types go, but the obligations it owes stay as slot 3 (`xa-gtyp-het-own-obl`).
 */
export function xaGtypStripHetList(h: unknown): unknown {
  return xaGtypMkH("list", null, xaGtypHetOwnObl(h, null));
}

/**
 * Explicit-stack HM + gradual + subtyping unifier (`car` = actual, `cdr` = expected) supporting `any`, `"nil"`,
 * nullable `"?"`, `"values"`, `"tuple"`, `"future"`, `"fn"` sub-effecting, `"uv"`, `"tp"`, structs, and `"h"`.
 */
export function xaGtypUnifyLoop(stk: unknown, subst: unknown): unknown {
  return xaGtypUnifyLoopN(stk, subst, 0n);
}

/**
 * Worker of `xa-gtyp-unify-loop` threading the processed-pair count `n` (bounded by 4x `xa-gtyp-size-lim`); a uv
 * unified with a heterogeneous slot `"__het__"` binds to `any`, so the marker never escapes as a type. Gradual
 * `any`, bare `fn` and bare container names stay compatible with everything except a definite effect claim. A bound
 * uv whose binding has a bottom slot is rebound once a pair puts a type against that slot (`xa-gtyp-bot-rebind-p`), and
 * a heterogeneous vector literal type's recorded slots take in only matching slots (`xa-gtyp-unify-het-slots`).
 */
export function xaGtypUnifyLoopN(stk: unknown, subst: unknown, n0: unknown): unknown {
  if ((stk === null)) {
    return cons(true, subst);
  } else {
    const pr = head(stk);
    const rem = tail(stk);
    const n = (n0 + 1n);
    const _c = xaGtypSizeChkIn(n, (4n * xaGtypSizeLim()), subst);
    const t1 = xaGtypDeref(head(pr), subst);
    const t2 = xaGtypDeref(tail(pr), subst);
    if (al_eq(t1, sym("xa-gtyp-inv-recheck"))) {
      if (al_truthy(xaGtypInvArgsClaimOkP(nth(0n, t2), nth(1n, t2), nth(2n, t2), nth(3n, t2), subst))) {
        return xaGtypUnifyLoopN(rem, subst, n);
      } else {
        return cons(null, subst);
      }
    } else if (al_eq(t1, sym("xa-gtyp-bot-rebind"))) {
      const key = xaGtypUvKey(nth(1n, t2));
      const nb = xaGtypResolveEval(xaGtypBotNarrow(nth(2n, t2), nth(3n, t2), subst), subst, null);
      const s1 = xaAvlPut(key, nb, subst);
      return xaGtypUnifyLoopN(rem, (al_truthy(xaGtypHasBotP(nb, s1)) ? xaGtypRigidMark(key, s1) : s1), n);
    } else if (((!(al_equal(t1, "__err__"))) &&
      (!(pairp(t1) && al_equal(head(t1), "uv"))) &&
      (!(xaGtypFlexBotKey(tail(pr), subst) === null)) &&
      (xaGtypOccursP(nth(1n, xaGtypUvChainEnd(tail(pr), subst)), [t1], subst) === null))) {
      const key = xaGtypFlexBotKey(tail(pr), subst);
      const nb = xaGtypResolveEval(xaGtypBotFill(t1, t2, subst), subst, null);
      return xaGtypUnifyLoopN(cons(cons(t1, nb), rem), xaAvlPut(key, nb, subst), n);
    } else if ((pairp(tail(pr)) &&
      al_equal(head(tail(pr)), "uv") &&
      al_truthy(xaGtypRigidRawP(tail(pr), subst)) &&
      al_truthy(xaGtypBotSinkBadP(t1, t2, subst)))) {
      return cons(null, subst);
    } else if (al_truthy(xaGtypBotRebindP(head(pr), t2, t1, subst))) {
      return xaGtypUnifyLoopN(cons(cons(t1, t2), xaGtypBotRebindPush(pr, t1, t2, subst, rem)), subst, n);
    } else if (al_eq(t1, sym("xa-gtyp-eff-cov"))) {
      return xaGtypUnifyEffCov(t2, rem, subst, n);
    } else if (((t1 === null) &&
      (!(t2 === null)) &&
      (!(pairp(t2) && al_equal(head(t2), "eff"))) &&
      al_truthy(xaGtypEffCastBadP(t2, xaGtypAbsorbUnkDeep(tail(pr), subst))))) {
      return cons(null, subst);
    } else if (((t2 === null) &&
      pairp(t1) &&
      al_equal(head(t1), "eff") &&
      (xaGtypEvarsHasEuvP(nth(2n, t1)) === null))) {
      return cons(null, subst);
    } else if (((t2 === null) && al_truthy(xaGtypEffClaimNegP(t1, subst)))) {
      return cons(null, subst);
    } else if (((t1 === null) && al_truthy(xaGtrecTopRecP(t2, subst)))) {
      return cons(null, subst);
    } else if (((t1 === null) &&
      pairp(t2) &&
      al_equal(head(t2), "uv") &&
      (al_truthy(xaGtypJaP(xaGtypDerefRaw(head(pr), subst))) ||
        al_truthy(xaGtypEaP(xaGtypDerefRaw(head(pr), subst)))))) {
      return xaGtypUnifyLoopN(rem, xaAvlPut(xaGtypUvKey(nth(1n, t2)), xaGtypDerefRaw(head(pr), subst), subst), n);
    } else if (((t1 === null) && pairp(t2) && (!(al_equal(head(t2), "eff"))))) {
      return xaGtypUnifyLoopN(rem, xaGtypAbsorbUnkDeep(tail(pr), subst), n);
    } else if ((al_equal(t2, "__err__") && pairp(t1) && al_equal(head(t1), "uv"))) {
      return xaGtypUnifyLoopN(rem, xaAvlPut(xaGtypUvKey(nth(1n, t1)), "__err__", subst), n);
    } else if (((t1 === null) || (t2 === null) || al_equal(t1, "__err__") || al_equal(t2, "__err__"))) {
      return xaGtypUnifyLoopN(rem, subst, n);
    } else if ((pairp(t1) && al_equal(head(t1), "uv"))) {
      return xaGtypUnifyUvT1(t1, t2, rem, subst, n);
    } else if ((pairp(t2) && al_equal(head(t2), "uv"))) {
      return xaGtypUnifyUvT2(t1, t2, rem, subst, n);
    } else if (al_equal(t1, "nil")) {
      return xaGtypUnifyNilT1(t2, rem, subst, n);
    } else if (al_equal(t2, "nil")) {
      return cons(null, subst);
    } else if ((pairp(t2) && al_equal(head(t2), "?"))) {
      if ((pairp(t1) && al_equal(head(t1), "?"))) {
        return xaGtypUnifyLoopN(cons(cons(nth(1n, t1), nth(1n, t2)), rem), subst, n);
      } else {
        return xaGtypUnifyLoopN(cons(cons(t1, nth(1n, t2)), rem), subst, n);
      }
    } else if ((pairp(t1) && al_equal(head(t1), "?"))) {
      return cons(null, subst);
    } else if (al_truthy(xaGtypOrP(t1))) {
      return xaGtypUnifyOrT1(t1, t2, rem, subst, n);
    } else if (al_truthy(xaGtypOrP(t2))) {
      return xaGtypUnifyOrT2(t1, t2, rem, subst, n);
    } else if ((pairp(t1) && al_equal(head(t1), "eff") && pairp(t2) && al_equal(head(t2), "eff"))) {
      if ((al_truthy(xaGtypEffSubP(t1, t2)) && al_truthy(xaGtypEffSubP(t2, t1)))) {
        return xaGtypUnifyLoopN(rem, subst, n);
      } else {
        return cons(null, subst);
      }
    } else if (((pairp(t1) && al_equal(head(t1), "eff")) || (pairp(t2) && al_equal(head(t2), "eff")))) {
      return cons(null, subst);
    } else if ((al_truthy(xaGtypVnP(t1)) || al_truthy(xaGtypVnP(t2)))) {
      const r = xaGtypUnifyVn(t1, t2, rem, subst, n);
      if (al_truthy(head(r))) {
        return r;
      } else {
        return cons(null, subst);
      }
    } else if ((pairp(t1) && al_equal(head(t1), "values") && pairp(t2) && al_equal(head(t2), "values"))) {
      if (al_equal(xaListLen(nth(1n, t1)), xaListLen(nth(1n, t2)))) {
        return xaGtypUnifyLoopN(xaGtypPushPairs(nth(1n, t1), nth(1n, t2), rem), subst, n);
      } else {
        return cons(null, subst);
      }
    } else if (((pairp(t1) && al_equal(head(t1), "values")) || (pairp(t2) && al_equal(head(t2), "values")))) {
      return cons(null, subst);
    } else if ((al_truthy(xaGtrecTermP(t1)) || al_truthy(xaGtrecTermP(t2)))) {
      return xaGtrecUnify(t1, t2, rem, subst, n);
    } else if ((stringp(t1) && stringp(t2))) {
      return xaGtypUnifyStrs(t1, t2, rem, subst, n);
    } else if ((pairp(t1) && al_equal(head(t1), "h") && pairp(t2) && al_equal(head(t2), "h"))) {
      return xaGtypUnifyHH(t1, t2, rem, subst, n);
    } else if ((pairp(t1) && al_equal(head(t1), "h") && stringp(t2))) {
      if ((al_truthy(xaGtypHetCompatStrP(t1, t2)) && (xaGtypEffClaimNegP(t1, subst) === null))) {
        return xaGtypUnifyLoopN(rem, subst, n);
      } else {
        return cons(null, subst);
      }
    } else if ((stringp(t1) && pairp(t2) && al_equal(head(t2), "h"))) {
      return xaGtypUnifyStrH(t1, t2, rem, subst, n);
    } else if ((pairp(t1) && al_equal(head(t1), "h") && pairp(t2) && al_equal(head(t2), "g"))) {
      return xaGtypUnifyHG(t1, t2, rem, subst, n);
    } else if ((pairp(t1) && al_equal(head(t1), "g") && pairp(t2) && al_equal(head(t2), "h"))) {
      return xaGtypUnifyGH(t1, t2, rem, subst, n);
    } else if ((pairp(t1) && (al_equal(head(t1), "g") || al_equal(head(t1), "m")) && stringp(t2))) {
      if ((al_truthy(xaGtypGradualCompatP(t1, t2)) && (xaGtypEraseNegP(t1, subst) === null))) {
        return xaGtypUnifyLoopN(rem, subst, n);
      } else {
        return cons(null, subst);
      }
    } else if ((stringp(t1) && pairp(t2) && (al_equal(head(t2), "g") || al_equal(head(t2), "m")))) {
      if ((al_truthy(xaGtypGradualCompatP(t2, t1)) && (xaGtypEffCastBadP(t2, subst) === null))) {
        return xaGtypUnifyLoopN(rem, xaGtypAbsorbUnkDeep(t2, subst), n);
      } else {
        return cons(null, subst);
      }
    } else if ((pairp(t1) && al_equal(head(t1), "u"))) {
      return xaGtypUnifyLoopN(cons(cons(nth(1n, t1), t2), cons(cons(nth(2n, t1), t2), rem)), subst, n);
    } else if ((pairp(t2) && al_equal(head(t2), "u"))) {
      return xaGtypUnifyLoopN(cons(cons(t1, nth(1n, t2)), cons(cons(t1, nth(2n, t2)), rem)), subst, n);
    } else if (((pairp(t1) && al_equal(head(t1), "fn")) || (pairp(t2) && al_equal(head(t2), "fn")))) {
      return xaGtypUnifyFn(t1, t2, rem, subst, n);
    } else if ((pairp(t1) && pairp(t2) && al_equal(head(t1), "tp") && al_equal(head(t2), "tp"))) {
      if (al_equal(nth(1n, t1), nth(1n, t2))) {
        return xaGtypUnifyLoopN(rem, subst, n);
      } else {
        return cons(null, subst);
      }
    } else if ((pairp(t1) &&
      pairp(t2) &&
      (al_equal(head(t1), "g") || al_equal(head(t1), "m")) &&
      (al_equal(head(t2), "g") || al_equal(head(t2), "m")))) {
      return xaGtypUnifyGmGm(t1, t2, rem, subst, n);
    } else {
      return cons(null, subst);
    }
  }
}

/**
 * `unify-loop-n` uv-left arm: binds a free unification variable to `t2`, intercepts `uv == uv`, `__het__` erasure, and
 * the occurs check that would create a cyclic substitution.
 */
// local
function xaGtypUnifyUvT1(t1: unknown, t2: unknown, rem: unknown, subst: unknown, n: unknown): unknown {
  if ((pairp(t2) && al_equal(head(t2), "uv") && al_equal(nth(1n, t1), nth(1n, t2)))) {
    return xaGtypUnifyLoopN(rem, subst, n);
  } else if (al_equal(t2, "__het__")) {
    return xaGtypUnifyLoopN(rem, xaAvlPut(xaGtypUvKey(nth(1n, t1)), null, subst), n);
  } else if (al_truthy(xaGtypOccursP(nth(1n, t1), [t2], subst))) {
    return cons(null, subst);
  } else {
    const s1 = xaAvlPut(xaGtypUvKey(nth(1n, t1)), xaGtypStripVecTp(t2), subst);
    return xaGtypUnifyLoopN(rem, (al_truthy(xaGtypHasBotP(t2, subst)) ? xaGtypRigidMark(xaGtypUvKey(nth(1n, t1)), s1) : s1), n);
  }
}

/** `unify-loop-n` uv-right arm: binds a free unification variable to `t1`, intercepting `__het__` and occurs. */
// local
function xaGtypUnifyUvT2(t1: unknown, t2: unknown, rem: unknown, subst: unknown, n: unknown): unknown {
  if (al_equal(t1, "__het__")) {
    return xaGtypUnifyLoopN(rem, xaAvlPut(xaGtypUvKey(nth(1n, t2)), null, subst), n);
  } else if (al_truthy(xaGtypOccursP(nth(1n, t2), [t1], subst))) {
    return cons(null, subst);
  } else {
    return xaGtypUnifyLoopN(rem, xaAvlPut(
      xaGtypUvKey(nth(1n, t2)),
      xaGtrecBindWiden(xaSymWidenDeep(xaGtypStripVecTp(t1)), subst),
      subst
    ), n);
  }
}

/** `unify-loop-n` `nil`-left arm: `nil` accepts `nil`/`bool`/`list`/`(? T)`/`list`-head generic/`(u ...)` union/`(or ...)` carrying nil; fails otherwise. */
// local
function xaGtypUnifyNilT1(t2: unknown, rem: unknown, subst: unknown, n: unknown): unknown {
  if ((al_equal(t2, "nil") || al_equal(t2, "bool") || al_equal(t2, "list"))) {
    return xaGtypUnifyLoopN(rem, subst, n);
  } else if ((pairp(t2) && al_equal(head(t2), "?"))) {
    return xaGtypUnifyLoopN(rem, xaVluTxAbsorbType(nth(1n, t2), subst), n);
  } else if ((pairp(t2) &&
    (al_equal(head(t2), "g") || al_equal(head(t2), "h")) &&
    al_equal(nth(1n, t2), "list"))) {
    return xaGtypUnifyLoopN(rem, subst, n);
  } else if ((pairp(t2) && al_equal(head(t2), "u"))) {
    return xaGtypUnifyLoopN(cons(cons("nil", nth(1n, t2)), cons(cons("nil", nth(2n, t2)), rem)), subst, n);
  } else if (al_truthy(xaGtypOrP(t2))) {
    if (al_truthy(xaGtypOrNilOkP(nth(1n, t2)))) {
      return xaGtypUnifyLoopN(rem, subst, n);
    } else {
      return cons(null, subst);
    }
  } else {
    return cons(null, subst);
  }
}

/** `unify-loop-n` `(or ...)`-left arm: unifies each `t1` member against `t2` (member-wise when `t2` is also `(or ...)`). */
// local
function xaGtypUnifyOrT1(t1: unknown, t2: unknown, rem: unknown, subst: unknown, n: unknown): unknown {
  if (al_truthy(xaGtypOrP(t2))) {
    const r = xaGtypUnifyOrAll(nth(1n, t1), nth(1n, t2), subst, n);
    if (al_truthy(head(r))) {
      return xaGtypUnifyLoopN(rem, tail(r), n);
    } else {
      return cons(null, subst);
    }
  } else {
    const r = xaGtypUnifyOrEvery(nth(1n, t1), t2, subst, n);
    if (al_truthy(head(r))) {
      return xaGtypUnifyLoopN(rem, tail(r), n);
    } else {
      return cons(null, subst);
    }
  }
}

/** `unify-loop-n` `(or ...)`-right arm: `t1` only needs to match one member of `t2`'s union. */
// local
function xaGtypUnifyOrT2(t1: unknown, t2: unknown, rem: unknown, subst: unknown, n: unknown): unknown {
  const r = xaGtypUnifyOrSome(t1, nth(1n, t2), subst, n);
  if (al_truthy(head(r))) {
    return xaGtypUnifyLoopN(rem, tail(r), n);
  } else {
    return cons(null, subst);
  }
}

/**
 * `unify-loop-n` bare-name/bare-name arm: identical, numeric-widenable, symbol-widenable, or the handful of accepted
 * vec/struct, list/pair relations unify; a bare `vec` never satisfies a struct's own field claims, and a struct owing
 * a negative effect obligation never passes for a bare `vec` (whose reads are `any`).
 */
// local
function xaGtypUnifyStrs(t1: unknown, t2: unknown, rem: unknown, subst: unknown, n: unknown): unknown {
  if (al_equal(t1, t2)) {
    return xaGtypUnifyLoopN(rem, subst, n);
  } else if (al_truthy(xaGtypNumWidenOkP(t1, t2))) {
    return xaGtypUnifyLoopN(rem, subst, n);
  } else if ((al_equal(t1, "i64b") &&
    (xaGtypSubstStrictP(subst) === null) &&
    (xaNtCodeP(t2) === null) &&
    (xaGtypEffCastBadP(t2, subst) === null))) {
    return xaGtypUnifyLoopN(rem, subst, n);
  } else if (al_truthy(xaSymWidenOkP(t1, t2))) {
    return xaGtypUnifyLoopN(rem, subst, n);
  } else if ((al_equal(t1, "vec") && al_truthy(xaTypIsStructP(t2)) && al_truthy(xaGtypNomClaimP(t2, subst)))) {
    return cons(null, subst);
  } else if ((al_equal(t2, "vec") &&
    al_truthy(xaTypIsStructP(t1)) &&
    al_truthy(xaGtypNomNegclaimP(t1, subst)))) {
    return cons(null, subst);
  } else if (((al_truthy(xaTypIsStructP(t1)) && al_equal(t2, "vec")) ||
    (al_truthy(xaTypIsStructP(t2)) && al_equal(t1, "vec")) ||
    (al_equal(t1, "list") && al_equal(t2, "pair")) ||
    (al_equal(t1, "pair") && al_equal(t2, "list")))) {
    return xaGtypUnifyLoopN(rem, subst, n);
  } else {
    return cons(null, subst);
  }
}

/** `unify-loop-n` `h`/`h` arm: heterogeneous lists unify slot by slot or element by element; a mismatched head fails. */
// local
function xaGtypUnifyHH(t1: unknown, t2: unknown, rem: unknown, subst: unknown, n: unknown): unknown {
  if ((al_equal(nth(1n, t1), nth(1n, t2)) === null)) {
    return cons(null, subst);
  } else if (al_truthy(xaGtypHetVecSlotsP(t2))) {
    return xaGtypUnifyHetSlots(xaNthSafe(2n, t1), t2, rem, subst, n);
  } else if ((xaGtypHetListElemsP(t2) === null)) {
    return xaGtypUnifyLoopN(rem, subst, n);
  } else if (al_truthy(xaGtypHetListElemsP(t1))) {
    const r = xaGtypUnifyOrAll(nth(2n, t1), nth(2n, t2), subst, n);
    if (al_truthy(head(r))) {
      return xaGtypUnifyLoopN(rem, tail(r), n);
    } else {
      return cons(null, subst);
    }
  } else {
    return cons(null, subst);
  }
}

/** `unify-loop-n` bare-name / `h` arm: accepts when compatible and fills slot-typed vectors. */
// local
function xaGtypUnifyStrH(t1: unknown, t2: unknown, rem: unknown, subst: unknown, n: unknown): unknown {
  if ((xaGtypHetCompatStrP(t2, t1) === null)) {
    return cons(null, subst);
  } else if (al_truthy(xaGtypHetVecSlotsP(t2))) {
    return xaGtypUnifyHetSlots(null, t2, rem, subst, n);
  } else {
    return xaGtypUnifyLoopN(rem, subst, n);
  }
}

/**
 * `unify-loop-n` `h` / `g` arm: vec-literal into tuple pushes per-slot pairs, a monomorphic element covers an
 * `(or A B ...)` destination, and the compatible path checks each literal slot. A literal owing a negative effect
 * obligation never meets an `any` element slot (`(list any)`, `(pair any any)`, `(vec any)`), which would erase it.
 */
// local
function xaGtypUnifyHG(t1: unknown, t2: unknown, rem: unknown, subst: unknown, n: unknown): unknown {
  if ((al_equal(nth(1n, t1), "vec") && al_equal(nth(1n, t2), "tuple"))) {
    const lits = xaNthSafe(2n, t1);
    const es = nth(2n, t2);
    if ((pairp(lits) && al_equal(xaListLen(lits), xaListLen(es)))) {
      return xaGtypUnifyLoopN(xaGtypPushPairs(lits, es, rem), subst, n);
    } else {
      return cons(null, subst);
    }
  } else if (al_truthy(xaGtypHetOrElemP(t1, t2, subst))) {
    return xaGtypUnifyLoopN(xaGtypPushAllToOne(nth(2n, t1), head(nth(2n, t2)), rem), subst, n);
  } else if (al_truthy(xaGtypHetCompatGP(t1, t2, subst))) {
    if (pairp(xaNthSafe(3n, t2))) {
      return xaGtypUnifyLitSlots(xaNthSafe(2n, t1), nth(3n, t2), t2, rem, subst, n);
    } else if (al_truthy(xaGtypEffClaimNegP(t1, subst))) {
      return cons(null, subst);
    } else {
      return xaGtypUnifyLoopN(rem, subst, n);
    }
  } else {
    return cons(null, subst);
  }
}

/** `unify-loop-n` `g` / `h` arm: fills slot-typed vectors when the generic shape is compatible. */
// local
function xaGtypUnifyGH(t1: unknown, t2: unknown, rem: unknown, subst: unknown, n: unknown): unknown {
  if ((xaGtypHetCompatGP(t2, t1, subst) === null)) {
    return cons(null, subst);
  } else if (al_truthy(xaGtypHetVecSlotsP(t2))) {
    return xaGtypUnifyHetSlots(xaNthSafe(3n, t1), t2, rem, subst, n);
  } else {
    return xaGtypUnifyLoopN(rem, subst, n);
  }
}

/**
 * `unify-loop-n` `fn`/`fn` arm (merging the three fn-related dispatch cases): handles bare `fn` on either side
 * (claim-neg check / absorb) and full `(fn ...)`/`(fn ...)` with contravariant param, covariant return, and `!e <= !e'`.
 */
// local
function xaGtypUnifyFn(t1: unknown, t2: unknown, rem: unknown, subst: unknown, n: unknown): unknown {
  if ((pairp(t1) && al_equal(head(t1), "fn") && al_equal(t2, "fn"))) {
    if (al_truthy(xaGtypEffClaimNegP(t1, subst))) {
      return cons(null, subst);
    } else {
      return xaGtypUnifyLoopN(rem, subst, n);
    }
  } else if ((al_equal(t1, "fn") && pairp(t2) && al_equal(head(t2), "fn"))) {
    if (al_truthy(xaGtypEffCastBadP(t2, subst))) {
      return cons(null, subst);
    } else {
      return xaGtypUnifyLoopN(rem, xaGtypAbsorbUnkDeep(t2, subst), n);
    }
  } else if ((pairp(t1) && al_equal(head(t1), "fn") && pairp(t2) && al_equal(head(t2), "fn"))) {
    if ((al_equal(xaListLen(nth(1n, t1)), xaListLen(nth(1n, t2))) &&
      al_truthy(xaGtypEffSubP(xaGtypFnEff(t1), xaGtypFnEff(t2))) &&
      (xaGtypBotSinksBadP(nth(1n, t2), nth(1n, t1), subst) === null))) {
      return xaGtypUnifyLoopN(cons(cons(nth(2n, t1), nth(2n, t2)), xaGtypPushPairs(nth(1n, t2), nth(1n, t1), rem)), subst, n);
    } else {
      return cons(null, subst);
    }
  } else {
    return cons(null, subst);
  }
}

/**
 * `unify-loop-n` `(g/m ...)` on both sides arm: identical nominal heads with per-arg invariance recheck, plus the
 * `vec`/`tuple`, `tuple`/`vec` 1-arg, and `list`/`pair` shape bridges.
 */
// local
function xaGtypUnifyGmGm(t1: unknown, t2: unknown, rem: unknown, subst: unknown, n: unknown): unknown {
  if ((al_equal(nth(1n, t1), nth(1n, t2)) && al_equal(xaListLen(nth(2n, t1)), xaListLen(nth(2n, t2))))) {
    const mode = xaGtypInvMode(nth(1n, t1));
    if (al_truthy(xaGtypInvArgsClaimOkP(nth(1n, t1), mode, nth(2n, t1), nth(2n, t2), subst))) {
      if (pairp(xaNthSafe(3n, t2))) {
        return xaGtypUnifyLitSlots(xaNthSafe(3n, t1), nth(3n, t2), t2, xaGtypPushGArgs(nth(1n, t1), mode, nth(2n, t1), nth(2n, t2), subst, 0n, xaGtypInvRecheckPush(nth(1n, t1), mode, nth(2n, t1), nth(2n, t2), subst, rem)), subst, n);
      } else {
        return xaGtypUnifyLoopN(xaGtypPushGArgs(nth(1n, t1), mode, nth(2n, t1), nth(2n, t2), subst, 0n, xaGtypInvRecheckPush(nth(1n, t1), mode, nth(2n, t1), nth(2n, t2), subst, rem)), subst, n);
      }
    } else {
      return cons(null, subst);
    }
  } else if ((al_equal(nth(1n, t1), "vec") && al_equal(nth(1n, t2), "tuple"))) {
    const lits = xaNthSafe(3n, t1);
    const es = nth(2n, t2);
    if ((pairp(lits) && al_equal(xaListLen(lits), xaListLen(es)))) {
      return xaGtypUnifyLoopN(xaGtypPushPairs(lits, es, rem), subst, n);
    } else {
      return cons(null, subst);
    }
  } else if ((al_equal(nth(1n, t1), "tuple") &&
    al_equal(nth(1n, t2), "vec") &&
    al_equal(xaListLen(nth(2n, t2)), 1n))) {
    return xaGtypUnifyLoopN(xaGtypPushAllToOne(nth(2n, t1), head(nth(2n, t2)), rem), subst, n);
  } else if ((al_equal(nth(1n, t1), "list") &&
    al_equal(xaListLen(nth(2n, t1)), 1n) &&
    al_equal(nth(1n, t2), "pair") &&
    al_equal(xaListLen(nth(2n, t2)), 2n))) {
    return xaGtypUnifyLoopN(cons(cons(nth(0n, nth(2n, t1)), nth(0n, nth(2n, t2))), cons(cons(t1, nth(1n, nth(2n, t2))), rem)), subst, n);
  } else if ((al_equal(nth(1n, t2), "list") &&
    al_equal(xaListLen(nth(2n, t2)), 1n) &&
    al_equal(nth(1n, t1), "pair") &&
    al_equal(xaListLen(nth(2n, t1)), 2n))) {
    return xaGtypUnifyLoopN(cons(cons(nth(0n, nth(2n, t1)), nth(0n, nth(2n, t2))), cons(cons(nth(1n, nth(2n, t1)), t2), rem)), subst, n);
  } else {
    return cons(null, subst);
  }
}

/**
 * Wave-T11 covariant-effect arm of `xa-gtyp-unify-loop-n`: a definite effect pair passes when the actual set is a
 * subset of the expected one, and anything else falls back to the invariant unify path.
 */
export function xaGtypUnifyEffCov(t2: unknown, rem: unknown, subst: unknown, n: unknown): unknown {
  const ea = xaGtypDeref(head(t2), subst);
  const eb = xaGtypDeref(tail(t2), subst);
  if ((pairp(ea) && al_equal(head(ea), "eff") && pairp(eb) && al_equal(head(eb), "eff"))) {
    if (al_truthy(xaGtypEffSubP(ea, eb))) {
      return xaGtypUnifyLoopN(rem, subst, n);
    } else {
      return cons(null, subst);
    }
  } else {
    return xaGtypUnifyLoopN(cons(cons(ea, eb), rem), subst, n);
  }
}

/**
 * Unifies an actual vector whose literal slot types are `ls1` (nil when unknown) against the heterogeneous vector
 * literal type `t2`, whose recorded slots a tuple check reads as exact claims: equal-length slots pair up, other
 * recorded slots fail, and unknown slots pass only when no slot of `t2` makes a definite effect claim
 * (`xa-gtyp-eff-cast-bad-p`), binding `t2`'s open variables to `any` like any other unknown actual.
 */
export function xaGtypUnifyHetSlots(ls1: unknown, t2: unknown, rem: unknown, subst: unknown, n: unknown): unknown {
  if ((pairp(ls1) && al_equal(xaListLen(ls1), xaListLen(nth(2n, t2))))) {
    return xaGtypUnifyLoopN(xaGtypPushPairs(ls1, nth(2n, t2), rem), subst, n);
  } else if (pairp(ls1)) {
    return cons(null, subst);
  } else if (al_truthy(xaGtypEffCastBadP(t2, subst))) {
    return cons(null, subst);
  } else {
    return xaGtypUnifyLoopN(rem, xaGtypAbsorbUnkDeep(t2, subst), n);
  }
}

/**
 * Unifies the recorded literal slot types `ls1` of an actual vector (nil when unknown) against the recorded slots `ls2`
 * of an expected `("g" "vec" (E) ls2)` term `t2` (exact per-slot claims a tuple check reads): equal-length slots pair
 * up, other recorded slots fail, and unknown slots pass only when no slot makes a claim (`xa-gtyp-claim-bot-p`).
 */
export function xaGtypUnifyLitSlots(ls1: unknown, ls2: unknown, t2: unknown, rem: unknown, subst: unknown, n: unknown): unknown {
  if ((pairp(ls1) && al_equal(xaListLen(ls1), xaListLen(ls2)))) {
    return xaGtypUnifyLoopN(xaGtypPushPairs(ls1, ls2, rem), subst, n);
  } else if (pairp(ls1)) {
    return cons(null, subst);
  } else if (al_truthy(xaGtypClaimBotP(ls2, subst))) {
    return cons(null, subst);
  } else {
    return xaGtypUnifyLoopN(rem, xaGtypAbsorbUnkDeep(t2, subst), n);
  }
}

/** True when the raw term `r` is a bound unification variable whose chain end is rigid (`xa-gtyp-rigid-key-p`). */
export function xaGtypRigidRawP(r: unknown, subst: unknown): unknown {
  return (
    (!((subst.get(xaGtypUvKey(nth(1n, r))) ?? null) === null))
      ? xaGtypRigidKeyP(xaGtypUvKey(nth(1n, xaGtypUvChainEnd(r, subst))), subst)
      : null
  );
}

/**
 * True when a value of type `a` flowing into a receiver of type `e` would put a value into one of `e`'s bottom slots:
 * a `"__err__"` receiver slot met by anything but bottom or an open variable (which binds to it), followed through
 * matching constructors, with a function's parameters flowing back the other way. Such a receiver is RIGID (a
 * function's parameter, a rigid binding): its body or users assumed the slot empty, so the value must be refused.
 * Never inside a bottom-flag probe (`" ?probe"`, `xa-gtyp-probe-body`), whose parameters are bottom by construction.
 */
export function xaGtypBotSinkBadP(a: unknown, e: unknown, subst: unknown): unknown {
  return (
    ((subst.get(" ?probe") ?? null) === null)
      ? xaGtypBotSinkLoop([cons(a, e)], subst, 0n, null)
      : null
  );
}

/** True when some argument type of `as` would put a value into a bottom slot of the matching receiver type in `es`. */
export function xaGtypBotSinksBadP(as: unknown, es: unknown, subst: unknown): unknown {
  if (((pairp(as) === null) || (pairp(es) === null))) {
    return null;
  } else if (al_truthy(xaGtypBotSinkBadP(head(as), head(es), subst))) {
    return true;
  } else {
    return xaGtypBotSinksBadP(tail(as), tail(es), subst);
  }
}

/**
 * Worker of `xa-gtyp-bot-sink-bad-p` over `(source . receiver)` pairs aligned structurally; mismatched shapes stop the
 * walk there (the unifier itself decides whether they fit).
 */
export function xaGtypBotSinkLoop(stk: unknown, subst: unknown, n: unknown, seen: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const ra = head(head(stk));
    const re = tail(head(stk));
    const mk = (
      ((pairp(ra) && al_equal(head(ra), "uv")) || (pairp(re) && al_equal(head(re), "uv")))
        ? (al_str((pairp(ra) ? nth(1n, ra) : ra)) + ("|" + al_str((pairp(re) ? nth(1n, re) : re))))
        : null
    );
    const dup = (al_bool((!(mk === null))) && al_bool((!(xaSbHasP(mk, seen) === null))));
    const seen_2 = ((mk === null) ? seen : xaAvlPut(mk, true, seen));
    const a = (al_truthy(dup) ? null : xaGtypDeref(ra, subst));
    const e = (al_truthy(dup) ? "__ok__" : xaGtypDeref(re, subst));
    const rem = tail(stk);
    if ((n > (4n * xaGtypSizeLim()))) {
      return true;
    } else if (al_truthy(dup)) {
      return xaGtypBotSinkLoop(rem, subst, (n + 1n), seen_2);
    } else if (al_equal(e, "__err__")) {
      if ((al_equal(a, "__err__") || (pairp(a) && al_equal(head(a), "uv")))) {
        return xaGtypBotSinkLoop(rem, subst, (n + 1n), seen_2);
      } else {
        return true;
      }
    } else if ((pairp(e) &&
      ((a === null) || (stringp(a) && (!(al_equal(a, "nil"))) && (!(al_equal(a, "__err__"))))) &&
      al_truthy(xaGtypBotPosLoop([cons(e, true)], subst, 1n, null)))) {
      return true;
    } else if (((pairp(a) === null) || (pairp(e) === null))) {
      return xaGtypBotSinkLoop(rem, subst, (n + 1n), seen_2);
    } else if (al_equal(head(e), "?")) {
      return xaGtypBotSinkLoop(cons(cons((al_equal(head(a), "?") ? nth(1n, a) : a), nth(1n, e)), rem), subst, (n + 1n), seen_2);
    } else if (((al_equal(head(a), "g") || al_equal(head(a), "m")) &&
      (al_equal(head(e), "g") || al_equal(head(e), "m")) &&
      al_equal(nth(1n, a), nth(1n, e)) &&
      al_equal(xaListLen(nth(2n, a)), xaListLen(nth(2n, e))))) {
      const la = xaNthSafe(3n, a);
      const le = xaNthSafe(3n, e);
      const r1 = (
        (pairp(la) && pairp(le) && al_equal(xaListLen(la), xaListLen(le)))
          ? xaGtypPushPairs(la, le, rem)
          : rem
      );
      return xaGtypBotSinkLoop(xaGtypPushGArgs(nth(1n, a), xaGtypInvMode(nth(1n, a)), nth(2n, a), nth(2n, e), subst, 0n, r1), subst, (n + 1n), seen_2);
    } else if ((al_equal(head(a), "fn") &&
      al_equal(head(e), "fn") &&
      al_equal(xaListLen(nth(1n, a)), xaListLen(nth(1n, e))))) {
      return xaGtypBotSinkLoop(cons(cons(nth(2n, a), nth(2n, e)), xaGtypPushPairs(nth(1n, e), nth(1n, a), rem)), subst, (n + 1n), seen_2);
    } else if ((al_equal(head(a), "values") &&
      al_equal(head(e), "values") &&
      al_equal(xaListLen(nth(1n, a)), xaListLen(nth(1n, e))))) {
      return xaGtypBotSinkLoop(xaGtypPushPairs(nth(1n, a), nth(1n, e), rem), subst, (n + 1n), seen_2);
    } else if ((al_truthy(xaGtypVnP(a)) && al_truthy(xaGtypVnP(e)))) {
      return xaGtypBotSinkLoop(cons(cons(nth(2n, a), nth(2n, e)), rem), subst, (n + 1n), seen_2);
    } else if ((al_equal(head(a), "h") &&
      al_equal(head(e), "h") &&
      pairp(xaNthSafe(2n, a)) &&
      pairp(xaNthSafe(2n, e)) &&
      al_equal(xaListLen(nth(2n, a)), xaListLen(nth(2n, e))))) {
      return xaGtypBotSinkLoop(xaGtypPushPairs(nth(2n, a), nth(2n, e), rem), subst, (n + 1n), seen_2);
    } else {
      return xaGtypBotSinkLoop(rem, subst, (n + 1n), seen_2);
    }
  }
}

/**
 * Tries to unify actual type `t1` against each member of a closed union until one succeeds, returning
 * `(ok . subst)`; failed attempts never leak their bindings because `subst` is persistent, and the shared
 * step count `n` bounds the search.
 */
export function xaGtypUnifyOrSome(t1: unknown, ms: unknown, subst: unknown, n: unknown): unknown {
  if ((al_truthy(subst) &&
    (!((subst.get(" ?vltx") ?? null) === null)) &&
    al_truthy(xaVluOrHasVnP(ms, subst)))) {
    return xaVluOrSome(t1, ms, subst, n);
  } else {
    return xaGtypUnifyOrSomePlain(t1, ms, subst, n);
  }
}

/** Plain member-by-member union matching when no active length-indexed disjunction is present. */
export function xaGtypUnifyOrSomePlain(t1: unknown, ms: unknown, subst: unknown, n: unknown): unknown {
  if ((ms === null)) {
    return cons(null, subst);
  } else {
    const _c = xaGtypSizeChkIn(n, (4n * xaGtypSizeLim()), subst);
    const r = xaGtypUnifyLoopN([cons(t1, head(ms))], subst, n);
    if ((al_truthy(head(r)) && al_truthy(xaVluTxTrialOkP(tail(r))))) {
      return r;
    } else {
      return xaGtypUnifyOrSomePlain(t1, tail(ms), subst, (n + 1n));
    }
  }
}

/** Checks that every member of an actual closed union is accepted by some member of the expected union. */
export function xaGtypUnifyOrAll(ss: unknown, ms: unknown, subst: unknown, n: unknown): unknown {
  if ((ss === null)) {
    return cons(true, subst);
  } else {
    const r = xaGtypUnifyOrSome(head(ss), ms, subst, n);
    if (al_truthy(head(r))) {
      return xaGtypUnifyOrAll(tail(ss), ms, tail(r), (n + 1n));
    } else {
      return cons(null, subst);
    }
  }
}

/** Upcasts a closed union to one non-union expected type: sound only when every member satisfies it. */
export function xaGtypUnifyOrEvery(ss: unknown, tk: unknown, subst: unknown, n: unknown): unknown {
  if ((ss === null)) {
    return cons(true, subst);
  } else {
    const _c = xaGtypSizeChkIn(n, (4n * xaGtypSizeLim()), subst);
    const r = xaGtypUnifyLoopN([cons(head(ss), tk)], subst, n);
    if (al_truthy(head(r))) {
      return xaGtypUnifyOrEvery(tail(ss), tk, tail(r), (n + 1n));
    } else {
      return cons(null, subst);
    }
  }
}

/**
 * Tests whether every member of `as` also appears in `bs` (closed unions compare as member sets, so
 * source order never matters).
 */
export function xaGtypOrSubsetP(as: unknown, bs: unknown): unknown {
  if ((as === null)) {
    return true;
  } else if (al_truthy(xaGtypOrMemberP(head(as), bs))) {
    return xaGtypOrSubsetP(tail(as), bs);
  } else {
    return null;
  }
}

/** Set equality of two closed-union member lists. */
export function xaGtypOrSetEqP(as: unknown, bs: unknown): unknown {
  return (al_equal(xaListLen(as), xaListLen(bs)) ? xaGtypOrSubsetP(as, bs) : null);
}

/**
 * Tests for an unbound unification variable left by `xa-gtyp-deref`: inference may still bind it to any
 * type, a closed union included.
 */
export function xaGtypOpenUvP(d: unknown): unknown {
  return (pairp(d) && al_equal(head(d), "uv"));
}

/**
 * Initial `(subst . next-uid)` state for one generic-checker run in module table `st0` (the uid starts at `w` under a
 * sandbox work budget `wlim`, else at 1). `subst` starts out holding `st0` itself under `" ?st0"`, so unifier guards
 * (`xa-gtyp-eff-opaque-p`) can resolve nominal struct/ADT field types without extra threading, plus the nominal
 * effect-claim tables (`" ?eclaims"`, `" ?enclaims"`) and the type parameters a generic re-check marks
 * (`" ?efftp"`, `" ?effntp"`), all read by `xa-gtyp-eff-claim-pol-p`. Unification variable ids are fixnums, so the string keys
 * never meet a binding.
 */
export function xaGtypInitDyn(st0: unknown, wlim: unknown, w: unknown): unknown {
  const gid = ((wlim === null) ? 1n : w);
  if ((st0 === null)) {
    return cons(null, gid);
  } else {
    const cl = xaSbGetVal(" ?eclaims", st0);
    const ncl = xaSbGetVal(" ?enclaims", st0);
    const tv = xaSbGetVal(" ?tvar", st0);
    const pn = xaSbGetVal(" ?pidnoms", st0);
    const fn = xaSbGetVal(" ?fnnoms", st0);
    const mk = xaSbGetVal(" ?efftp", st0);
    const nmk = xaSbGetVal(" ?effntp", st0);
    const ec = xaSbGetVal(" ?effcov", st0);
    const s0 = xaAvlPut(" ?st0", st0, null);
    const s1 = ((ncl === null) ? s0 : xaAvlPut(" ?enclaims", ncl, s0));
    const s2 = ((cl === null) ? s1 : xaAvlPut(" ?eclaims", cl, s1));
    const s3 = ((tv === null) ? s2 : xaAvlPut(" ?tvar", tv, s2));
    const s4 = ((ec === null) ? s3 : xaAvlPut(" ?effcov", ec, s3));
    const s5 = ((pn === null) ? s4 : xaAvlPut(" ?pidnoms", pn, s4));
    const s6 = ((fn === null) ? s5 : xaAvlPut(" ?fnnoms", fn, s5));
    const s7 = ((nmk === null) ? s6 : xaAvlPut(" ?effntp", nmk, s6));
    return cons(((mk === null) ? s7 : xaAvlPut(" ?efftp", mk, s7)), gid);
  }
}

/** Records the enclosing function name `fn` in `dyn`'s substitution under `" ?fn"` so deep diagnostics name it. */
export function xaGtypWithFn(fn: unknown, dyn: unknown): unknown {
  if (stringp(fn)) {
    return cons(xaAvlPut(" ?fn", fn, head(dyn)), tail(dyn));
  } else {
    return dyn;
  }
}

/**
 * True when the substitution `subst` of a generic-checker run (`xa-gtyp-init-dyn`) belongs to a `--strict-types`
 * compile (`" ?strict_tc"` in the module table it holds under `" ?st0"`).
 */
export function xaGtypSubstStrictP(subst: unknown): unknown {
  const st0 = xaSbGetVal(" ?st0", subst);
  return (al_bool((!(st0 === null))) && al_bool((!(xaSbGetVal(" ?strict_tc", st0) === null))));
}

/**
 * True when string atom `s` is a known scalar or bare container name carrying no hidden effect parameter or
 * function type (`"fn"` and `"__het__"` are excluded, and unknown atoms fail closed).
 */
export function xaGtypEffOpaqueAtomOkP(s: unknown): unknown {
  return al_or(
    xaSymLitP(s),
    () => al_or(
      xaStrIn(
        s,
        "i64",
        "f64",
        "f32",
        "i32",
        "u8",
        "bool",
        "str",
        "sym",
        "nil",
        "slice",
        "strbuf",
        "ext-bytes",
        "mut-bytes",
        "pid"
      ),
      () => al_or(
        xaStrIn(s, "i64-vec", "f64-vec", "f32-vec", "i32-vec", "u8-vec"),
        () => xaStrIn(s, "vec", "list", "pvec", "map", "pair", "tuple", "future", "__err__")
      )
    )
  );
}

/** Builtin generic container constructors whose type arguments alone determine effect opacity. */
export function xaGtypEffOpaqueBuiltinGP(nm: unknown): unknown {
  return xaStrIn(nm, "vec", "list", "pvec", "map", "pair", "tuple", "pid", "future");
}

/** True when a nominal type's formal parameter list `tps` declares any effect parameter (leading `!`). */
export function xaGtypTparamsHasEffP(tps: unknown): unknown {
  if ((tps === null)) {
    return null;
  } else if ((stringp(head(tps)) && (al_len(head(tps)) > 0n) && al_equal(al_at(head(tps), 0n), 33n))) {
    return true;
  } else {
    return xaGtypTparamsHasEffP(tail(tps));
  }
}

/**
 * Maps every non-effect formal type parameter in `tps` to the effect-free scalar `"i64"` so expanding a generic
 * nominal type's body checks only concrete types introduced by its declaration (its actual type arguments are
 * checked directly on the worklist).
 */
export function xaGtypEffOpaqueTmap(tps: unknown, acc: unknown): unknown {
  if ((tps === null)) {
    return acc;
  } else {
    return xaGtypEffOpaqueTmap(tail(tps), xaAvlPut(head(tps), "i64", acc));
  }
}

/**
 * Resolves nominal struct/ADT `nm` through `st0`'s `" ?typmeta:"` table for `xa-gtyp-eff-opaque-p`, skipping
 * already-visited names (`seen`) to terminate on recursive declarations, failing closed on missing metadata,
 * effect-parameterized headers, or unapplied generics, and returning `(opaque . (rem . seen))`.
 */
export function xaGtypEffOpaqueNomExpand(nm: unknown, targs: unknown, hasArgs: unknown, rem: unknown, st0: unknown, seen: unknown): unknown {
  if (al_truthy(xaSbHasP(nm, seen))) {
    return cons(null, cons(rem, seen));
  } else {
    const tm = ((st0 === null) ? null : xaSbGetVal((" ?typmeta:" + nm), st0));
    if ((tm === null)) {
      return cons(true, null);
    } else if (((hasArgs === null) && (nth(0n, tm) > 0n))) {
      return cons(true, null);
    } else if (al_truthy(xaGtypTparamsHasEffP(nth(1n, tm)))) {
      return cons(true, null);
    } else if ((al_truthy(hasArgs) && (xaListLen(targs) < nth(0n, tm)))) {
      return cons(true, null);
    } else {
      const tmap = (al_truthy(hasArgs) ? xaGtypEffOpaqueTmap(nth(1n, tm), null) : null);
      const rawts = (al_truthy(nth(3n, tm)) ? xaDataVarsRawTypes(nth(2n, tm), null) : nth(2n, tm));
      const ftys = xaGtypRawList(rawts, tmap, st0, null);
      const seen1 = xaSbPut(nm, true, seen);
      return cons(null, cons(xaRevPrepend(ftys, rem), seen1));
    }
  }
}

/**
 * Explicit-stack structural test whether a type term may carry an effect that runtime guards cannot see: a
 * function type (bare `"fn"` or `("fn" ...)`), an effect argument (`(Router !io)` and `(Router !pure)` share one
 * runtime layout), a type/unification variable, or a nominal `struct`/`data` type whose declared fields/payloads
 * transitively reach one (resolved via `st0` with cycle detection `seen`). Walks type-AST constructors explicitly
 * (never raw cons tails) and fails closed on unknown forms or budget exhaustion, so closed-union checking stays
 * member-order-independent and blocks monomorphic struct/ADT wrappers holding effect-parameterized values.
 */
export function xaGtypEffOpaqueP(stk: unknown, subst: unknown, st0: unknown, seen: unknown, n: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const t0 = xaGtypDeref(head(stk), subst);
    const rem = tail(stk);
    if ((n > (4n * xaGtypSizeLim()))) {
      return true;
    } else if ((t0 === null)) {
      return xaGtypEffOpaqueP(rem, subst, st0, seen, (n + 1n));
    } else if (stringp(t0)) {
      if (al_truthy(xaGtypEffOpaqueAtomOkP(t0))) {
        return xaGtypEffOpaqueP(rem, subst, st0, seen, (n + 1n));
      } else if (al_truthy(xaTypIsStructP(t0))) {
        const er = xaGtypEffOpaqueNomExpand(al_sub(t0, 7n, al_len(t0)), null, null, rem, st0, seen);
        if (al_truthy(head(er))) {
          return true;
        } else {
          return xaGtypEffOpaqueP(head(tail(er)), subst, st0, tail(tail(er)), (n + 1n));
        }
      } else {
        return true;
      }
    } else if ((pairp(t0) === null)) {
      return true;
    } else if (al_truthy(xaStrIn(head(t0), "eff", "tp", "uv", "fn", "poly"))) {
      return true;
    } else if ((al_equal(head(t0), "g") || al_equal(head(t0), "m"))) {
      const nm = nth(1n, t0);
      const targs = nth(2n, t0);
      const lits = xaNthSafe(3n, t0);
      const s1 = xaRevPrepend(targs, (pairp(lits) ? xaRevPrepend(lits, rem) : rem));
      if (al_truthy(xaGtypEffOpaqueBuiltinGP(nm))) {
        return xaGtypEffOpaqueP(s1, subst, st0, seen, (n + 1n));
      } else {
        const er = xaGtypEffOpaqueNomExpand(nm, targs, true, s1, st0, seen);
        if (al_truthy(head(er))) {
          return true;
        } else {
          return xaGtypEffOpaqueP(head(tail(er)), subst, st0, tail(tail(er)), (n + 1n));
        }
      }
    } else if (al_equal(head(t0), "h")) {
      const lits = xaNthSafe(2n, t0);
      if (pairp(lits)) {
        return xaGtypEffOpaqueP(xaRevPrepend(lits, rem), subst, st0, seen, (n + 1n));
      } else {
        return true;
      }
    } else if ((al_equal(head(t0), "or") || al_equal(head(t0), "values"))) {
      return xaGtypEffOpaqueP(xaRevPrepend(nth(1n, t0), rem), subst, st0, seen, (n + 1n));
    } else if (al_equal(head(t0), "?")) {
      return xaGtypEffOpaqueP(cons(nth(1n, t0), rem), subst, st0, seen, (n + 1n));
    } else if (al_equal(head(t0), "u")) {
      return xaGtypEffOpaqueP(cons(nth(1n, t0), cons(nth(2n, t0), rem)), subst, st0, seen, (n + 1n));
    } else if (al_equal(head(t0), "vn")) {
      return xaGtypEffOpaqueP(cons(nth(2n, t0), rem), subst, st0, seen, (n + 1n));
    } else {
      return true;
    }
  }
}

/**
 * Gradual `any` (the unifier's `nil`) or an earlier `__err__` against a closed union in a container argument: `any`
 * is consistent with every type, a union included, exactly as `(pair sym i64)` meets `(pair sym any)`, unless the
 * union holds an effect-opaque member (`xa-gtyp-eff-opaque-p`), which keeps the closed-union guard.
 */
export function xaGtypGradualUnionOkP(da: unknown, db: unknown, subst: unknown): unknown {
  const st0 = xaSbGetVal(" ?st0", subst);
  if ((((da === null) || al_equal(da, "__err__")) && al_truthy(xaGtypOrP(db)))) {
    return al_bool((xaGtypEffOpaqueP([db], subst, st0, null, 0n) === null));
  } else if ((((db === null) || al_equal(db, "__err__")) && al_truthy(xaGtypOrP(da)))) {
    return al_bool((xaGtypEffOpaqueP([da], subst, st0, null, 0n) === null));
  } else {
    return null;
  }
}

/**
 * Invariance guard for a container's type argument: a closed union may only meet an identical union
 * there, because `(map (or i64 str) V)` and `(map i64 V)` must stay distinct types. An open type variable
 * is the exception: `(get m 1)` instantiates `(map K V)`, and binding `K` to the union itself keeps both
 * sides identical, so union-keyed containers reach every generic builtin and user generic. Gradual `any`
 * meets an effect-free union in either direction (`xa-gtyp-gradual-union-ok-p`).
 */
export function xaGtypInvArgOkP(a: unknown, b: unknown, subst: unknown): unknown {
  const da = xaGtypDeref(a, subst);
  const db = xaGtypDeref(b, subst);
  if ((al_truthy(xaGtypOpenUvP(da)) || al_truthy(xaGtypOpenUvP(db)))) {
    return true;
  } else if (al_truthy(xaGtypGradualUnionOkP(da, db, subst))) {
    return true;
  } else if (al_truthy(xaSymUnionWidenOkP(da, db))) {
    return true;
  } else if ((al_truthy(xaGtypOrP(da)) && al_truthy(xaGtypOrP(db)))) {
    return xaGtypOrSetEqP(nth(1n, da), nth(1n, db));
  } else if (al_truthy(xaGtypOrP(da))) {
    return null;
  } else if (al_truthy(xaGtypOrP(db))) {
    return null;
  } else {
    return true;
  }
}

/**
 * Element-position guard for the covariant containers `(list T)`, `(vec T)`, `(pvec T)` and `(map K V)` values:
 * a narrower actual element may flow into a wider closed union or a nullable `(? T)` whose inner type accepts it,
 * an open type variable binds to an actual union element, and an effect-free union element also flows into gradual
 * `any` (`xa-gtyp-gradual-union-ok-p`), while narrowing into a smaller union or concrete non-union element stays rejected.
 */
export function xaGtypCovArgOkP(a: unknown, b: unknown, subst: unknown): unknown {
  const da = xaGtypDeref(a, subst);
  const db = xaGtypDeref(b, subst);
  if (al_truthy(xaGtypGradualUnionOkP(da, db, subst))) {
    return true;
  } else if ((pairp(db) && al_equal(head(db), "?"))) {
    return xaGtypCovArgOkP(da, nth(1n, db), subst);
  } else if (al_truthy(xaSymUnionWidenOkP(da, db))) {
    return true;
  } else if ((al_truthy(xaGtypOrP(da)) && al_truthy(xaGtypOrP(db)))) {
    return xaGtypOrSubsetP(nth(1n, da), nth(1n, db));
  } else if ((al_truthy(xaGtypOrP(da)) && (xaGtypOpenUvP(db) === null))) {
    return null;
  } else {
    return true;
  }
}

/**
 * Order-insensitive equality of two optional effect terms (`nil` or `("eff" mask evars)`), used by invariant
 * container comparison (`(pid ...)`) so `(!e1 !e2)` and `(!e2 !e1)` denote the same effect set.
 */
export function xaGtypEffEqP(e1: unknown, e2: unknown): unknown {
  if (((e1 === null) && (e2 === null))) {
    return true;
  } else if (((e1 === null) || (e2 === null))) {
    return null;
  } else {
    return (al_truthy(xaGtypEffSubP(e1, e2)) ? xaGtypEffSubP(e2, e1) : null);
  }
}

/**
 * Explicit-stack structural equality for invariant container arguments: `(pid M)` admits exactly one `M`,
 * so every compound (`(? T)`, `(fn ...)` with its effects, `(tuple ...)`, `(vec ...)`, `(pair ...)`,
 * `(list ...)`, `(map ...)`, `(or ...)`, `(pid ...)`, `(future ...)`, structs and ADTs) is compared
 * recursively instead of unifying with a wider or nullable partner. Gradual `any`, `__err__` and unbound
 * `("uv" ...)` slots stay open so inference can still bind them; during `--strict-types` pid re-checking
 * (`" ?spid_rechk"`), an actual bare `pid` outside any nested `(pid M)` protocol also meets a rebound `(pid M)`.
 */
export function xaGtypInvEqLoop(stk: unknown, subst: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const pr = head(stk);
    const rem = tail(stk);
    if (al_eq(head(pr), sym("xa-spid-restore"))) {
      return xaGtypInvEqLoop(rem, xaAvlPut(" ?spid_rechk", tail(pr), subst));
    } else {
      const a = xaGtypDeref(head(pr), subst);
      const b = xaGtypDeref(tail(pr), subst);
      if (((a === null) || (b === null))) {
        return xaGtypInvEqLoop(rem, subst);
      } else if ((al_equal(a, "__err__") || al_equal(b, "__err__"))) {
        return xaGtypInvEqLoop(rem, subst);
      } else if (((pairp(a) && al_equal(head(a), "uv")) || (pairp(b) && al_equal(head(b), "uv")))) {
        return xaGtypInvEqLoop(rem, subst);
      } else if (((!((subst.get(" ?spid_rechk") ?? null) === null)) &&
        al_equal(a, "pid") &&
        pairp(b) &&
        al_equal(head(b), "g") &&
        al_equal(nth(1n, b), "pid"))) {
        return xaGtypInvEqLoop(rem, subst);
      } else if ((stringp(a) && stringp(b))) {
        if (al_equal(a, b)) {
          return xaGtypInvEqLoop(rem, subst);
        } else {
          return null;
        }
      } else if (((pairp(a) === null) || (pairp(b) === null))) {
        if (al_equal(a, b)) {
          return xaGtypInvEqLoop(rem, subst);
        } else {
          return null;
        }
      } else if ((al_truthy(xaGtrecTermP(a)) && al_truthy(xaGtrecTermP(b)))) {
        const r = xaGtrecInvEqPush(a, b, subst, rem);
        if (al_eq(r, sym("fail"))) {
          return null;
        } else {
          return xaGtypInvEqLoop(r, subst);
        }
      } else if ((al_equal(head(a), head(b)) === null)) {
        return null;
      } else if (al_truthy(xaGtypOrP(a))) {
        if ((al_truthy(xaGtypOrP(b)) && al_truthy(xaGtypOrSetEqP(nth(1n, a), nth(1n, b))))) {
          return xaGtypInvEqLoop(rem, subst);
        } else {
          return null;
        }
      } else if (al_equal(head(a), "?")) {
        return xaGtypInvEqLoop(cons(cons(nth(1n, a), nth(1n, b)), rem), subst);
      } else if (al_equal(head(a), "u")) {
        return xaGtypInvEqLoop(cons(cons(nth(1n, a), nth(1n, b)), cons(cons(nth(2n, a), nth(2n, b)), rem)), subst);
      } else if (al_equal(head(a), "tp")) {
        if (al_equal(nth(1n, a), nth(1n, b))) {
          return xaGtypInvEqLoop(rem, subst);
        } else {
          return null;
        }
      } else if (al_equal(head(a), "eff")) {
        if (al_truthy(xaGtypEffEqP(a, b))) {
          return xaGtypInvEqLoop(rem, subst);
        } else {
          return null;
        }
      } else if (al_equal(head(a), "fn")) {
        if ((al_equal(xaListLen(nth(1n, a)), xaListLen(nth(1n, b))) &&
          al_truthy(xaGtypEffEqP(xaGtypFnEff(a), xaGtypFnEff(b))))) {
          return xaGtypInvEqLoop(xaGtypPushPairs(nth(1n, a), nth(1n, b), cons(cons(nth(2n, a), nth(2n, b)), rem)), subst);
        } else {
          return null;
        }
      } else if (al_equal(head(a), "values")) {
        if (al_equal(xaListLen(nth(1n, a)), xaListLen(nth(1n, b)))) {
          return xaGtypInvEqLoop(xaGtypPushPairs(nth(1n, a), nth(1n, b), rem), subst);
        } else {
          return null;
        }
      } else if (al_equal(head(a), "vn")) {
        if ((al_equal(nth(1n, a), nth(1n, b)) &&
          al_equal(xaVecnDerefLen(nth(3n, a), subst), xaVecnDerefLen(nth(3n, b), subst)))) {
          return xaGtypInvEqLoop(cons(cons(nth(2n, a), nth(2n, b)), rem), subst);
        } else {
          return null;
        }
      } else if ((al_equal(head(a), "g") || al_equal(head(a), "m"))) {
        if ((al_equal(nth(1n, a), nth(1n, b)) && al_equal(xaListLen(nth(2n, a)), xaListLen(nth(2n, b))))) {
          if ((al_equal(nth(1n, a), "pid") && (!((subst.get(" ?spid_rechk") ?? null) === null)))) {
            return xaGtypInvEqLoop(xaGtypPushPairs(nth(2n, a), nth(2n, b), cons(cons(sym("xa-spid-restore"), true), rem)), xaAvlPut(" ?spid_rechk", null, subst));
          } else {
            return xaGtypInvEqLoop(xaGtypPushPairs(nth(2n, a), nth(2n, b), rem), subst);
          }
        } else {
          return null;
        }
      } else if ((al_equal(head(a), "h") &&
        al_equal(nth(1n, a), nth(1n, b)) &&
        pairp(xaNthSafe(2n, a)) &&
        pairp(xaNthSafe(2n, b)) &&
        al_equal(xaListLen(nth(2n, a)), xaListLen(nth(2n, b))))) {
        return xaGtypInvEqLoop(xaGtypPushPairs(nth(2n, a), nth(2n, b), rem), subst);
      } else if (al_equal(a, b)) {
        return xaGtypInvEqLoop(rem, subst);
      } else {
        return null;
      }
    }
  }
}

/** True when `tps` declares at least one effect parameter (a `"!e"` entry). */
export function xaGtypHasEffparamP(tps: unknown): unknown {
  if ((pairp(tps) === null)) {
    return null;
  } else if ((stringp(head(tps)) && (al_len(head(tps)) > 1n) && (al_at(head(tps), 0n) === 33n))) {
    return true;
  } else {
    return xaGtypHasEffparamP(tail(tps));
  }
}

/**
 * `(name tps raw-field-types)` for every user nominal in `st0` declaring an effect parameter, an ADT's
 * variant field types flattened, forming the input of the variance fixpoint.
 */
export function xaGtypEffvarDecls(keys: unknown, st0: unknown, acc: unknown): unknown {
  if ((keys === null)) {
    return acc;
  } else {
    const k = head(keys);
    if ((stringp(k) && (al_len(k) > 10n) && al_truthy(stringEqAt(k, 0n, " ?typmeta:")))) {
      const tm = (st0.get(k) ?? null);
      return xaGtypEffvarDecls(tail(keys), st0, (
        al_truthy(xaGtypHasEffparamP(nth(1n, tm)))
          ? cons(
            [
              al_sub(k, 10n, al_len(k)),
              nth(1n, tm),
              (al_truthy(xaNthSafe(3n, tm)) ? xaDataVarsRawTypes(nth(2n, tm), null) : nth(2n, tm))
            ],
            acc
          )
          : acc
      ));
    } else {
      return xaGtypEffvarDecls(tail(keys), st0, acc);
    }
  }
}

/** Flips the polarity of a stored function's parameter position; an invariant position stays invariant. */
export function xaGtypEvFlip(pol: unknown): unknown {
  if (al_eq(pol, sym("pos"))) {
    return sym("neg");
  } else if (al_eq(pol, sym("neg"))) {
    return sym("pos");
  } else {
    return sym("inv");
  }
}

/** Pushes every member of `xs` onto the variance walk stack at polarity `pol`. */
export function xaGtypEvPush(xs: unknown, pol: unknown, rem: unknown): unknown {
  if ((pairp(xs) === null)) {
    return rem;
  } else {
    return xaGtypEvPush(tail(xs), pol, cons(cons(head(xs), pol), rem));
  }
}

/**
 * Pushes a nominal application's type arguments at the polarity its own variance entry allows: a covariant
 * effect slot keeps `pol`, every other slot is invariant.
 */
export function xaGtypEvPushNom(args: unknown, flags: unknown, pol: unknown, rem: unknown): unknown {
  if ((pairp(args) === null)) {
    return rem;
  } else {
    return xaGtypEvPushNom(tail(args), (pairp(flags) ? tail(flags) : null), pol, cons(cons(head(args), ((pairp(flags) && al_truthy(head(flags))) ? pol : sym("inv"))), rem));
  }
}

/**
 * Explicit-stack walk of one declaration's raw field types collecting, into AVL set `bad`, every effect
 * parameter occurring at a non-covariant position.
 */
export function xaGtypEvScan(stk: unknown, tbl: unknown, bad: unknown, n: unknown): unknown {
  if ((stk === null)) {
    return bad;
  } else {
    const _c = xaGtypSizeChk(n, (4n * xaGtypSizeLim()));
    const it = head(stk);
    const x = head(it);
    const pol = tail(it);
    const rem = tail(stk);
    const n1 = (n + 1n);
    if (symbolp(x)) {
      const sy = ((x === null) ? "" : stringDowncase(al_str(x)));
      return xaGtypEvScan(rem, tbl, (
        ((al_len(sy) > 1n) && (al_at(sy, 0n) === 33n) && (al_eq(pol, sym("pos")) === null))
          ? xaSbPut(sy, true, bad)
          : bad
      ), n1);
    } else if (((pairp(x) === null) || (xaProperListP(x) === null))) {
      return xaGtypEvScan(rem, tbl, bad, n1);
    } else if (al_truthy(xaEffListTargP(x))) {
      return xaGtypEvScan(xaGtypEvPush(x, pol, rem), tbl, bad, n1);
    } else if ((symbolp(head(x)) === null)) {
      return xaGtypEvScan(xaGtypEvPush(x, sym("inv"), rem), tbl, bad, n1);
    } else {
      const hs = stringDowncase(al_str(head(x)));
      const hit = xaAvlGet(stringDowncase(al_str(head(x))), tbl);
      if (al_equal(hs, "fn")) {
        const ps = xaNthSafe(1n, x);
        return xaGtypEvScan(xaGtypEvPush(tail(tail(x)), pol, (al_truthy(xaProperListP(ps)) ? xaGtypEvPush(ps, xaGtypEvFlip(pol), rem) : rem)), tbl, bad, n1);
      } else if (al_truthy(xaStrIn(hs, "list", "vec", "pvec", "pair", "tuple", "?", "or", "values", "future"))) {
        return xaGtypEvScan(xaGtypEvPush(tail(x), pol, rem), tbl, bad, n1);
      } else if (al_equal(hs, "map")) {
        return xaGtypEvScan(xaGtypEvPush(tail(tail(x)), pol, xaGtypEvPush([xaNthSafe(1n, x)], sym("inv"), rem)), tbl, bad, n1);
      } else if ((!(hit === null))) {
        return xaGtypEvScan(xaGtypEvPushNom(tail(x), tail(hit), pol, rem), tbl, bad, n1);
      } else {
        return xaGtypEvScan(xaGtypEvPush(tail(x), sym("inv"), rem), tbl, bad, n1);
      }
    }
  }
}

/**
 * Variance flags for one declaration: an effect parameter is covariant (`t`) unless `bad` holds its name,
 * and every value type parameter stays invariant (`nil`).
 */
export function xaGtypEvFlags(tps: unknown, bad: unknown, acc: unknown): unknown {
  if ((pairp(tps) === null)) {
    return reverse(acc);
  } else {
    return xaGtypEvFlags(tail(tps), bad, cons(
      (
        stringp(head(tps)) &&
        (
          al_bool((al_len(head(tps)) > 1n)) &&
          (
            al_bool((al_at(head(tps), 0n) === 33n)) &&
            al_bool((xaSbHasP(stringDowncase(head(tps)), bad) === null))
          )
        )
      ),
      acc
    ));
  }
}

/** One fixpoint pass rescanning every declaration under the current table; returns `(changed . tbl)`. */
export function xaGtypEvPass(decls: unknown, tbl: unknown, changed: unknown): unknown {
  if ((decls === null)) {
    return cons(changed, tbl);
  } else {
    const d = head(decls);
    const nm = nth(0n, d);
    const nf = xaGtypEvFlags(nth(1n, d), xaGtypEvScan(xaGtypEvPush(nth(2n, d), sym("pos"), null), tbl, null, 0n), null);
    const old = xaAvlGet(nm, tbl);
    if (al_equal(tail(old), nf)) {
      return xaGtypEvPass(tail(decls), tbl, changed);
    } else {
      return xaGtypEvPass(tail(decls), xaAvlPut(nm, nf, tbl), true);
    }
  }
}

/**
 * Greatest fixpoint of the variance table: each changing pass demotes at least one covariant effect parameter, so `rounds`
 * (one per declared effect parameter, plus the confirming pass) suffices; an exhausted budget fails closed with an empty, all-invariant table.
 */
export function xaGtypEvFix(decls: unknown, tbl: unknown, rounds: unknown): unknown {
  if ((rounds <= 0n)) {
    return null;
  } else {
    const r = xaGtypEvPass(decls, tbl, null);
    if (al_truthy(head(r))) {
      return xaGtypEvFix(decls, tail(r), al_wrap((rounds - 1n)));
    } else {
      return tail(r);
    }
  }
}

/** Seeds every declaration's effect parameters as covariant before the fixpoint demotes them. */
export function xaGtypEvSeed(decls: unknown, tbl: unknown): unknown {
  if ((decls === null)) {
    return tbl;
  } else {
    return xaGtypEvSeed(tail(decls), xaAvlPut(nth(0n, head(decls)), xaGtypEvFlags(nth(1n, head(decls)), null, null), tbl));
  }
}

/**
 * Effect-parameter variance table for every user nominal in `st0`, keyed by the lowercase declaration name
 * and holding one flag per declared type parameter (`t` marks a covariant effect parameter).
 */
export function xaGtypEffvarTbl(keys: unknown, st0: unknown): unknown {
  if ((st0 === null)) {
    return null;
  } else {
    const decls = xaGtypEffvarDecls(keys, st0, null);
    if ((decls === null)) {
      return null;
    } else {
      return xaGtypEvFix(decls, xaGtypEvSeed(decls, null), (xaGtypEvNparams(decls, 0n) + 1n));
    }
  }
}

/**
 * True when type-argument position `idx` of user nominal `nm` is an effect parameter proven covariant, so a
 * narrower effect set may flow into it and two branches may union there.
 */
export function xaGtypEffCovAtP(nm: unknown, idx: unknown, subst: unknown): unknown {
  const tbl = xaSbGetVal(" ?effcov", subst);
  if ((tbl === null)) {
    return null;
  } else {
    const hit = xaAvlGet(nm, tbl);
    return (al_bool((!(hit === null))) && al_bool((!(xaNthSafe(idx, tail(hit)) === null))));
  }
}

/**
 * Replaces each covariant effect argument of nominal `name` with the union of both branches' effects, so the
 * element-wise branch join widens `(Route !pure)` and `(Route !io)` to `(Route !io)`; every other position
 * keeps the value from `xs`.
 */
export function xaGtypJoinEvArgs(name: unknown, xs: unknown, ys: unknown, idx: unknown, subst: unknown, acc: unknown): unknown {
  if (((xs === null) || (ys === null))) {
    return reverse(acc);
  } else {
    const da = xaGtypDeref(head(xs), subst);
    const db = xaGtypDeref(head(ys), subst);
    return xaGtypJoinEvArgs(name, tail(xs), tail(ys), (idx + 1n), subst, cons(
      (
        (al_truthy(xaGtypEffCovAtP(name, idx, subst)) &&
          pairp(da) &&
          al_equal(head(da), "eff") &&
          pairp(db) &&
          al_equal(head(db), "eff"))
          ? xaGtypJoinEff(da, db)
          : head(xs)
      ),
      acc
    ));
  }
}

/**
 * Variance of a container's type arguments: `strict` structural equality for `(pid M)` message protocols,
 * `cov` for immutable `list`/`vec`/`pvec` elements, and the closed-union guard for every other container.
 */
export function xaGtypInvMode(name: unknown): unknown {
  if (al_truthy(xaGtrecNameP(name))) {
    return sym("cov");
  } else if (al_equal(name, "pid")) {
    return sym("strict");
  } else if ((al_equal(name, "list") || al_equal(name, "vec") || al_equal(name, "pvec"))) {
    return sym("cov");
  } else {
    return sym("inv");
  }
}

/**
 * Variance mode of one type-argument position: `pid` `'strict`, immutable `list`/`vec`/`pvec` and a `map` value
 * `'cov`, every other builtin `'inv` (read like `'strict` by `xa-gtyp-claim-any-args-bad-p`), a user generic its
 * `" ?tvar"` variance.
 */
export function xaGtypInvModeAt(name: unknown, mode: unknown, idx: unknown, subst: unknown): unknown {
  if (al_truthy(xaGtrecNameP(name))) {
    return sym("cov");
  } else if (al_equal(name, "pid")) {
    return sym("strict");
  } else if (al_truthy(xaStrIn(name, "list", "vec", "pvec"))) {
    return sym("cov");
  } else if (al_equal(name, "map")) {
    if (al_equal(idx, 1n)) {
      return sym("cov");
    } else {
      return sym("inv");
    }
  } else if (al_truthy(xaStrIn(name, "pair", "tuple", "future"))) {
    return sym("inv");
  } else {
    const tvtbl = ((subst === null) ? null : xaSbGetVal(" ?tvar", subst));
    if ((tvtbl === null)) {
      return mode;
    } else {
      const vs = xaSbGetVal(name, tvtbl);
      if ((vs === null)) {
        return mode;
      } else {
        const v = xaNthSafe(idx, vs);
        if (al_eq(v, sym("inv"))) {
          return sym("strict");
        } else if (al_eq(v, sym("contra"))) {
          return sym("contra");
        } else if (al_eq(v, sym("cov"))) {
          return sym("cov");
        } else if (al_eq(v, sym("none"))) {
          return sym("inv");
        } else {
          return sym("strict");
        }
      }
    }
  }
}

/** Applies the variance `mode` to one container or nominal type-argument position. */
export function xaGtypInvArgModeOkP(mode: unknown, a: unknown, b: unknown, subst: unknown): unknown {
  if (al_eq(mode, sym("strict"))) {
    return xaGtypInvEqLoop([cons(a, b)], subst);
  } else if (al_eq(mode, sym("contra"))) {
    return xaGtypCovArgOkP(b, a, subst);
  } else if (al_eq(mode, sym("cov"))) {
    return xaGtypCovArgOkP(a, b, subst);
  } else {
    return xaGtypInvArgOkP(a, b, subst);
  }
}

/** Applies the container or nominal's per-position variance across two parallel type-argument lists. */
export function xaGtypInvArgsOkP(name: unknown, mode: unknown, as: unknown, bs: unknown, subst: unknown, idx: unknown): unknown {
  if (((as === null) || (bs === null))) {
    return true;
  } else if (al_truthy(xaGtypInvArgModeOkP(xaGtypInvModeAt(name, mode, idx, subst), head(as), head(bs), (
    (al_equal(name, "pid") && (!((subst.get(" ?spid_rechk") ?? null) === null)))
      ? xaAvlPut(" ?spid_rechk", null, subst)
      : subst
  )))) {
    return xaGtypInvArgsOkP(name, mode, tail(as), tail(bs), subst, (idx + 1n));
  } else {
    return null;
  }
}

/**
 * Tail-recursively pushes unification pairs for two matching `("g"/"m" name args)` applications honoring
 * per-position variance: `'cov`/`'inv` push `(a . b)`, `'contra` pushes `(b . a)`, and `'strict` pushes
 * both `(a . b)` and `(b . a)` so invariant positions also reject effect-claiming casts to `any`. Nominal
 * `("eff" ...)` arguments keep `(a . b)` because `xa-gtyp-unify-loop-n` already enforces exact effect equality
 * while allowing generated struct constructors (`(Sink any)` -> `(Sink !e)`) to typecheck.
 */
export function xaGtypPushGArgs(name: unknown, mode: unknown, as: unknown, bs: unknown, subst: unknown, idx: unknown, rem: unknown): unknown {
  if (((as === null) || (bs === null))) {
    return rem;
  } else {
    const m = xaGtypInvModeAt(name, mode, idx, subst);
    const a = head(as);
    const b = head(bs);
    const ad = xaGtypDeref(a, subst);
    const bd = xaGtypDeref(b, subst);
    const effp = ((pairp(ad) && al_equal(head(ad), "eff")) || (pairp(bd) && al_equal(head(bd), "eff")));
    const rem1 = (al_truthy(effp) ? (
      al_truthy(xaGtypEffCovAtP(name, idx, subst))
        ? cons(cons(sym("xa-gtyp-eff-cov"), cons(a, b)), rem)
        : cons(cons(a, b), rem)
    ) : (al_eq(m, sym("strict")) ? cons(cons(a, b), cons(cons(b, a), rem)) : (al_eq(m, sym("contra")) ? cons(cons(b, a), rem) : cons(cons(a, b), rem))));
    return xaGtypPushGArgs(name, mode, tail(as), tail(bs), subst, (idx + 1n), rem1);
  }
}

/**
 * True when any position of `name` requires a post-unification variance re-check (`'strict` always, because
 * `xa-gtyp-inv-eq-loop` skips nested open variables; `'inv`/`'contra` when either top-level argument is open).
 */
export function xaGtypNeedsRecheckP(name: unknown, mode: unknown, as: unknown, bs: unknown, subst: unknown, idx: unknown): unknown {
  if (((as === null) || (bs === null))) {
    return null;
  } else {
    const m = xaGtypInvModeAt(name, mode, idx, subst);
    if (al_eq(m, sym("strict"))) {
      return true;
    } else if (((al_eq(m, sym("inv")) || al_eq(m, sym("contra"))) &&
      (al_truthy(xaGtypOpenUvP(xaGtypDeref(head(as), subst))) ||
        al_truthy(xaGtypOpenUvP(xaGtypDeref(head(bs), subst)))))) {
      return true;
    } else {
      return xaGtypNeedsRecheckP(name, mode, tail(as), tail(bs), subst, (idx + 1n));
    }
  }
}

/**
 * Queues a re-check of an invariant or contravariant container/nominal's arguments under the live substitution,
 * below the argument pairs so it runs after them.
 */
export function xaGtypInvRecheckPush(name: unknown, mode: unknown, as: unknown, bs: unknown, subst: unknown, rem: unknown): unknown {
  if (al_truthy(xaGtypNeedsRecheckP(name, mode, as, bs, subst, 0n))) {
    return cons(cons(sym("xa-gtyp-inv-recheck"), [name, mode, as, bs]), rem);
  } else {
    return rem;
  }
}

/** Tests whether any type in `ts` dereferences to an unbound unification variable. */
export function xaGtypAnyOpenUvP(ts: unknown, subst: unknown): unknown {
  if ((ts === null)) {
    return null;
  } else if (al_truthy(xaGtypOpenUvP(xaGtypDeref(head(ts), subst)))) {
    return true;
  } else {
    return xaGtypAnyOpenUvP(tail(ts), subst);
  }
}

/**
 * True when any invariant (`'strict`) or contravariant (`'contra`) argument position of two same-head generic
 * applications disagrees structurally (or pairs gradual `any` with an effect-claiming type), excluding nominal
 * `("eff" ...)` arguments so `xa-gtyp-join-eval` keeps raising the direct invariant-effect error on them.
 */
export function xaGtypArgsSplitP(name: unknown, mode: unknown, as: unknown, bs: unknown, subst: unknown, idx: unknown): unknown {
  if (((as === null) || (bs === null))) {
    return null;
  } else {
    const m = xaGtypInvModeAt(name, mode, idx, subst);
    const a = xaGtypDeref(head(as), subst);
    const b = xaGtypDeref(head(bs), subst);
    const effp = (pairp(a) && (al_equal(head(a), "eff") && (pairp(b) && al_equal(head(b), "eff"))));
    if (((al_eq(m, sym("strict")) || al_eq(m, sym("contra"))) &&
      (effp === null) &&
      ((xaGtypInvEqLoop([cons(a, b)], subst) === null) ||
        al_truthy(xaGtypAnyClaimPairBadP([cons(a, b)], subst, 0n))))) {
      return true;
    } else {
      return xaGtypArgsSplitP(name, mode, tail(as), tail(bs), subst, (idx + 1n));
    }
  }
}

/**
 * True when a join meets two same-head `(pid M)` or invariant/contravariant user generic values whose
 * invariant/contravariant arguments differ. An element-wise join would widen a protocol or sink input, so
 * branch and container joins keep both as the closed union `(or d1 d2)` instead.
 */
export function xaGtypPidSplitP(d1: unknown, d2: unknown, subst: unknown): unknown {
  return (
    pairp(d1)
      ? (
        pairp(d2)
          ? (
            al_equal(head(d1), "g")
              ? (
                al_equal(head(d2), "g")
                  ? (
                    al_equal(nth(1n, d1), nth(1n, d2))
                      ? (
                        al_equal(xaListLen(nth(2n, d1)), xaListLen(nth(2n, d2)))
                          ? xaGtypArgsSplitP(nth(1n, d1), xaGtypInvMode(nth(1n, d1)), nth(2n, d1), nth(2n, d2), subst, 0n)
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

/**
 * Unifies two generic type terms (`t1` actual against `t2` expected) against `(subst . next-uid)` and returns `(ok . updated-dyn)`;
 * an unknown actual fails only against a positively claiming expected type, an unknown expected type only against a negatively claiming actual, and an unknown actual binds the open expected variables to `any`.
 */
export function xaGtypUnifyOne(t1: unknown, t2: unknown, dyn: unknown): unknown {
  const p1 = al_or(xaGtypJaP(t1), () => xaGtypEaP(t1));
  const a1 = ((t1 === null) ? true : p1);
  const a2 = ((t2 === null) ? true : al_or(xaGtypJaP(t2), () => xaGtypEaP(t2)));
  const d2 = (al_truthy(p1) ? xaGtypDerefRaw(t2, head(dyn)) : null);
  if ((al_truthy(p1) && al_truthy(xaGtypOpenUvP(d2)))) {
    return cons(true, cons(xaAvlPut(xaGtypUvKey(nth(1n, d2)), t1, head(dyn)), tail(dyn)));
  } else if ((al_truthy(a1) && al_truthy(xaGtypEffCastBadP(t2, xaGtypAbsorbUnkDeep(t2, head(dyn)))))) {
    return cons(null, dyn);
  } else if (al_truthy(a1)) {
    return cons(true, cons(xaGtypAbsorbUnkDeep(t2, head(dyn)), tail(dyn)));
  } else if (al_truthy(xaGtrecMapBoundaryP(t1, t2, head(dyn)))) {
    return cons(true, cons(xaGtypAbsorbUnkDeep(t2, head(dyn)), tail(dyn)));
  } else if ((al_truthy(a2) && al_truthy(xaGtypEffClaimNegP(t1, head(dyn))))) {
    return cons(null, dyn);
  } else if ((al_truthy(a2) ||
    al_equal(t1, "__err__") ||
    al_equal(t2, "__err__") ||
    (stringp(t1) && al_equal(t1, t2)))) {
    return cons(true, dyn);
  } else {
    const res = xaGtypUnifyLoop([cons(t1, t2)], head(dyn));
    return cons(head(res), cons(tail(res), tail(dyn)));
  }
}

/**
 * Directionally checks that actual type `ta` satisfies expected type `tk`: scalar/safe-struct refined rigid parameters
 * upcast to `rk`, polymorphic container refinements (`pair`/`vec`/`map`/`pvec`/`future`) unify through an opaque
 * rigid-element structural view (preventing `any` erasure and concrete element forging), and `"fn"` matches only bare
 * `"fn"`, never unifying in reverse or letting a concrete value forge `a`. A container or callable refinement whose
 * instance owes a negative effect obligation (a generic re-check marks it) meets neither: a bare `fn`, a bare container
 * or one of `any` elements would drop the obligation.
 */
export function xaGtypCompatOne(ta: unknown, tk: unknown, dyn: unknown): unknown {
  const subst = head(dyn);
  const da = xaGtypDeref(ta, subst);
  const dk = xaGtypDeref(tk, subst);
  const dk0 = ((pairp(dk) && al_equal(head(dk), "?")) ? xaGtypDeref(nth(1n, dk), subst) : dk);
  const rk = xaGtypTpRefKind(da);
  if (((!(rk === null)) &&
    (!(dk0 === null)) &&
    (!(pairp(dk) && al_equal(head(dk), "uv"))) &&
    (!(pairp(dk0) && al_equal(head(dk0), "tp"))) &&
    (xaGtypEffCastBadP(dk, subst) === null) &&
    (xaGtypTypeHasTypedPidP(dk, subst) === null))) {
    const ur = xaGtypUnifyOne(ta, tk, dyn);
    if (al_truthy(head(ur))) {
      return ur;
    } else if (al_truthy(xaGtypTpScalarRefP(rk))) {
      return xaGtypUnifyOne(rk, dk, dyn);
    } else if (al_truthy(xaGtypEffClaimNegP(da, subst))) {
      return cons(null, dyn);
    } else if (al_equal(rk, "fn")) {
      if (al_equal(dk0, "fn")) {
        return cons(true, dyn);
      } else {
        return cons(null, dyn);
      }
    } else if (al_truthy(xaGtypTpPolyRefP(rk))) {
      const vw = xaGtypTpPolyView(da, dk0, xaGtypSubstStrictP(subst));
      if ((vw === null)) {
        return cons(null, dyn);
      } else {
        return xaGtypUnifyOne(vw, dk, dyn);
      }
    } else {
      return cons(null, dyn);
    }
  } else {
    return xaGtypUnifyOne(ta, tk, dyn);
  }
}

/**
 * Explicit-stack test whether the bottom type `"__err__"` occurs anywhere in the type term `t0` as written (bound
 * unification variables are not followed), visiting at most 4x `xa-gtyp-size-lim` cons cells (past that, `t`).
 */
export function xaGtypLitBotP(t0: unknown): unknown {
  return xaGtypLitBotLoop([t0], 0n);
}

/** Worker of `xa-gtyp-lit-bot-p` walking every cons cell of the pending terms `stk`. */
export function xaGtypLitBotLoop(stk: unknown, n: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else if ((n > (4n * xaGtypSizeLim()))) {
    return true;
  } else if (pairp(head(stk))) {
    return xaGtypLitBotLoop(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), (n + 1n));
  } else if (al_equal(head(stk), "__err__")) {
    return true;
  } else {
    return xaGtypLitBotLoop(tail(stk), (n + 1n));
  }
}

/**
 * Explicit-stack test whether the bottom type `"__err__"` occurs anywhere in the type term `t0`, also inside the
 * bindings `subst` gives its unification variables (bounded like `xa-gtyp-lit-bot-p`).
 */
export function xaGtypHasBotP(t0: unknown, subst: unknown): unknown {
  return xaGtypHasBotLoop([t0], subst, 0n, null);
}

/**
 * Worker of `xa-gtyp-has-bot-p`; a bound `("uv" id)` cell also queues the binding it dereferences to, once per variable
 * (`seen`), so a binding shared through an exponential DAG of variables is walked a single time.
 */
export function xaGtypHasBotLoop(stk: unknown, subst: unknown, n: unknown, seen: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else if ((n > (4n * xaGtypSizeLim()))) {
    return true;
  } else if (pairp(head(stk))) {
    const x = head(stk);
    const s1 = cons(head(x), cons(tail(x), tail(stk)));
    const uvp = (al_equal(head(x), "uv") && pairp(tail(x)));
    const key = (al_truthy(uvp) ? xaGtypUvKey(nth(1n, x)) : null);
    if ((al_truthy(uvp) && (!(xaSbHasP(key, seen) === null)))) {
      return xaGtypHasBotLoop(tail(stk), subst, (n + 1n), seen);
    } else if (al_truthy(uvp)) {
      const d = xaGtypDeref(x, subst);
      return xaGtypHasBotLoop(((pairp(d) && al_equal(head(d), "uv")) ? tail(stk) : cons(d, tail(stk))), subst, (n + 1n), xaAvlPut(key, true, seen));
    } else {
      return xaGtypHasBotLoop(s1, subst, (n + 1n), seen);
    }
  } else if (al_equal(head(stk), "__err__")) {
    return true;
  } else {
    return xaGtypHasBotLoop(tail(stk), subst, (n + 1n), seen);
  }
}

/**
 * Bottom-filling retention for a check that accepted actual `a` into the expected or accumulated type `e`. The unifier
 * lets a bottom slot (`"__err__"`: a phantom `None` payload, a provably empty list) accept any value, so a check that
 * keeps `e` keeps it with each bottom slot replaced by `a`'s matching slot; otherwise `car`, `Some-v` and friends
 * would read a concrete (say `!io`-carrying) value back as bottom, which every type accepts. Slots `a` does not line
 * up with become gradual `any`, and function parameters keep `e`'s (contravariant) types.
 */
export function xaGtypBotFill(a: unknown, e: unknown, subst: unknown): unknown {
  return xaGtypBotFillEv(a, e, subst, null, 0n, null);
}

/**
 * Constraint form of `xa-gtyp-bot-fill` for a value of type `e` (a bound variable's binding) that flowed into `a`: each
 * bottom slot takes `a`'s matching slot, so later values for the variable must also fit it, while slots `a` leaves
 * unknown or unaligned stay bottom, as `a` constrains nothing there.
 */
export function xaGtypBotNarrow(a: unknown, e: unknown, subst: unknown): unknown {
  return xaGtypBotFillEv(a, e, subst, null, 0n, true);
}

/**
 * Worker of `xa-gtyp-bot-fill` / `xa-gtyp-bot-narrow` (`cm`) over the continuation stack `kstk`, counting visited nodes
 * in `n`.
 */
export function xaGtypBotFillEv(a: unknown, e: unknown, subst: unknown, kstk: unknown, n: unknown, cm: unknown): unknown {
  const n1 = (n + 1n);
  const _c = xaGtypSizeChk(n1, (4n * xaGtypSizeLim()));
  const de = xaGtypDeref(e, subst);
  const d0 = xaGtypDeref(a, subst);
  const da = (al_equal(d0, "__het__") ? null : d0);
  if (al_equal(de, "__err__")) {
    return xaGtypBotFillCont(((al_truthy(cm) && (da === null)) ? "__err__" : da), subst, kstk, n1, cm);
  } else if (((!pairp(de)) || (xaGtypHasBotP(de, subst) === null))) {
    return xaGtypBotFillCont(de, subst, kstk, n1, cm);
  } else if ((al_equal(head(de), "g") || al_equal(head(de), "m"))) {
    const args = nth(2n, de);
    const dh = xaGtypBotFillSameHead(de, da, subst);
    const as = xaGtypBotFillAlign(de, dh, subst);
    if ((!pairp(args))) {
      return xaGtypBotFillCont([head(de), nth(1n, de), args], subst, kstk, n1, cm);
    } else if ((al_truthy(cm) && (as === null) && (!(da === null)))) {
      return xaGtypBotFillCont((pairp(dh) ? dh : da), subst, kstk, n1, cm);
    } else {
      return xaGtypBotFillEv(head(as), head(args), subst, cons(
        [
          0n,
          head(de),
          nth(1n, de),
          null,
          tail(as),
          tail(args),
          xaNthSafe(3n, de),
          xaGtypBotFillAlits(de, dh)
        ],
        kstk
      ), n1, cm);
    }
  } else if (al_equal(head(de), "?")) {
    return xaGtypBotFillEv(((pairp(da) && al_equal(head(da), "?")) ? nth(1n, da) : (al_equal(da, "nil") ? "__err__" : da)), nth(1n, de), subst, cons([1n, xaNthSafe(2n, de)], kstk), n1, cm);
  } else if (al_equal(head(de), "fn")) {
    return xaGtypBotFillEv((
      (pairp(da) &&
        al_equal(head(da), "fn") &&
        al_equal(xaListLen(nth(1n, da)), xaListLen(nth(1n, de))))
        ? nth(2n, da)
        : null
    ), nth(2n, de), subst, cons([2n, nth(1n, de), xaGtypFnEff(de)], kstk), n1, cm);
  } else if ((al_equal(head(de), "values") && pairp(nth(1n, de)))) {
    const ts = nth(1n, de);
    const as = (
      (pairp(da) &&
        al_equal(head(da), "values") &&
        al_equal(xaListLen(nth(1n, da)), xaListLen(nth(1n, de))))
        ? nth(1n, da)
        : null
    );
    return xaGtypBotFillEv(head(as), head(ts), subst, cons([3n, null, tail(as), tail(ts), xaNthSafe(2n, de)], kstk), n1, cm);
  } else if (al_truthy(xaGtypVnP(de))) {
    return xaGtypBotFillEv(((al_truthy(xaGtypVnP(da)) && al_equal(nth(1n, da), nth(1n, de))) ? nth(2n, da) : ((pairp(da) &&
      al_equal(head(da), "g") &&
      al_equal(nth(1n, da), "vec") &&
      al_equal(xaListLen(nth(2n, da)), 1n)) ? head(nth(2n, da)) : null)), nth(2n, de), subst, cons([4n, nth(1n, de), nth(3n, de), xaNthSafe(4n, de)], kstk), n1, cm);
  } else if ((al_equal(head(de), "h") && pairp(xaNthSafe(2n, de)))) {
    const ls = nth(2n, de);
    const as = xaGtypBotFillHlits(de, da);
    if (pairp(as)) {
      return xaGtypBotFillEv(head(as), head(ls), subst, cons([5n, nth(1n, de), null, tail(as), tail(ls), xaGtypHetObl(de)], kstk), n1, cm);
    } else if ((al_truthy(cm) && (!(da === null)))) {
      return xaGtypBotFillCont(da, subst, kstk, n1, cm);
    } else {
      return xaGtypBotFillCont((al_truthy(cm) ? de : xaGtypMkH(nth(1n, de), null, xaGtypHetOwnObl(de, subst))), subst, kstk, n1, cm);
    }
  } else if ((al_truthy(cm) && (!(da === null)))) {
    return xaGtypBotFillCont(da, subst, kstk, n1, cm);
  } else {
    return xaGtypBotFillCont((al_truthy(cm) ? de : null), subst, kstk, n1, cm);
  }
}

/**
 * Continuation step of `xa-gtyp-bot-fill-ev` rebuilding `"g"`/`"m"` (arguments, then vector literal slots, which are
 * dropped when they hold bottom and `a` has no matching slots, unless `cm`), `"?"`, `"fn"`, `"values"`, `"vn"` and `"h"`
 * terms.
 */
export function xaGtypBotFillCont(val: unknown, subst: unknown, kstk: unknown, n: unknown, cm: unknown): unknown {
  if ((kstk === null)) {
    return val;
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const kind = head(fr);
    if (al_equal(kind, 0n)) {
      const ndone = cons(val, nth(3n, fr));
      const as = nth(4n, fr);
      const es = nth(5n, fr);
      const lits = nth(6n, fr);
      const alits = nth(7n, fr);
      if (pairp(es)) {
        return xaGtypBotFillEv(head(as), head(es), subst, cons([0n, nth(1n, fr), nth(2n, fr), ndone, tail(as), tail(es), lits, alits], rem), n, cm);
      } else if ((lits === null)) {
        return xaGtypBotFillCont([nth(1n, fr), nth(2n, fr), reverse(ndone)], subst, rem, n, cm);
      } else if (((!pairp(lits)) || (xaGtypHasBotP(lits, subst) === null))) {
        return xaGtypBotFillCont([nth(1n, fr), nth(2n, fr), reverse(ndone), lits], subst, rem, n, cm);
      } else if (pairp(alits)) {
        return xaGtypBotFillEv(head(alits), head(lits), subst, cons([6n, nth(1n, fr), nth(2n, fr), reverse(ndone), null, tail(alits), tail(lits)], rem), n, cm);
      } else if (al_truthy(cm)) {
        return xaGtypBotFillCont([nth(1n, fr), nth(2n, fr), reverse(ndone), lits], subst, rem, n, cm);
      } else {
        return xaGtypBotFillCont([nth(1n, fr), nth(2n, fr), reverse(ndone)], subst, rem, n, cm);
      }
    } else if (al_equal(kind, 1n)) {
      return xaGtypBotFillCont(xaGtypMkOptK(val, nth(1n, fr)), subst, rem, n, cm);
    } else if (al_equal(kind, 2n)) {
      return xaGtypBotFillCont(xaGtypMkFn(nth(1n, fr), val, nth(2n, fr)), subst, rem, n, cm);
    } else if (al_equal(kind, 3n)) {
      const ndone = cons(val, nth(1n, fr));
      const as = nth(2n, fr);
      const es = nth(3n, fr);
      const expl = nth(4n, fr);
      if (pairp(es)) {
        return xaGtypBotFillEv(head(as), head(es), subst, cons([3n, ndone, tail(as), tail(es), expl], rem), n, cm);
      } else {
        return xaGtypBotFillCont((al_truthy(expl) ? ["values", reverse(ndone), true] : ["values", reverse(ndone)]), subst, rem, n, cm);
      }
    } else if (al_equal(kind, 4n)) {
      return xaGtypBotFillCont(xaGtypMkVnK(nth(1n, fr), val, nth(2n, fr), nth(3n, fr)), subst, rem, n, cm);
    } else if (al_equal(kind, 5n)) {
      const ndone = cons(val, nth(2n, fr));
      const as = nth(3n, fr);
      const es = nth(4n, fr);
      if (pairp(es)) {
        return xaGtypBotFillEv(head(as), head(es), subst, cons([5n, nth(1n, fr), ndone, tail(as), tail(es), nth(5n, fr)], rem), n, cm);
      } else {
        return xaGtypBotFillCont(xaGtypMkH(nth(1n, fr), reverse(ndone), nth(5n, fr)), subst, rem, n, cm);
      }
    } else {
      const ndone = cons(val, nth(4n, fr));
      const as = nth(5n, fr);
      const es = nth(6n, fr);
      if (pairp(es)) {
        return xaGtypBotFillEv(head(as), head(es), subst, cons([6n, nth(1n, fr), nth(2n, fr), nth(3n, fr), ndone, tail(as), tail(es)], rem), n, cm);
      } else {
        return xaGtypBotFillCont([nth(1n, fr), nth(2n, fr), nth(3n, fr), reverse(ndone)], subst, rem, n, cm);
      }
    }
  }
}

/**
 * Slot types of actual `da` lined up with the type arguments of the `"g"`/`"m"` term `de` for `xa-gtyp-bot-fill`: the
 * same constructor's arguments, the head of a one-cell `(pair A nil)` for a list element, a list's element and the
 * list itself for a pair, or a vector literal's slots for a tuple; nil (every slot unknown) otherwise.
 */
export function xaGtypBotFillAlign(de: unknown, da: unknown, subst: unknown): unknown {
  const args = nth(2n, de);
  const nm = nth(1n, de);
  if ((!pairp(da))) {
    return null;
  } else if (((al_equal(head(da), "g") || al_equal(head(da), "m")) &&
    al_equal(nth(1n, da), nm) &&
    al_equal(xaListLen(nth(2n, da)), xaListLen(args)))) {
    return nth(2n, da);
  } else if ((al_equal(nm, "list") &&
    al_equal(xaListLen(args), 1n) &&
    al_equal(head(da), "g") &&
    al_equal(nth(1n, da), "pair") &&
    al_equal(xaListLen(nth(2n, da)), 2n) &&
    al_equal(xaGtypDeref(nth(1n, nth(2n, da)), subst), "nil"))) {
    return [nth(0n, nth(2n, da))];
  } else if ((al_equal(nm, "pair") &&
    al_equal(xaListLen(args), 2n) &&
    al_equal(head(da), "g") &&
    al_equal(nth(1n, da), "list") &&
    al_equal(xaListLen(nth(2n, da)), 1n))) {
    return [head(nth(2n, da)), da];
  } else if ((al_equal(nm, "tuple") &&
    al_equal(head(da), "g") &&
    al_equal(nth(1n, da), "vec") &&
    pairp(xaNthSafe(3n, da)) &&
    al_equal(xaListLen(nth(3n, da)), xaListLen(args)))) {
    return nth(3n, da);
  } else if ((al_equal(nm, "tuple") &&
    al_equal(head(da), "h") &&
    al_equal(nth(1n, da), "vec") &&
    pairp(xaNthSafe(2n, da)) &&
    al_equal(xaListLen(nth(2n, da)), xaListLen(args)))) {
    return nth(2n, da);
  } else {
    return null;
  }
}

/**
 * The part of the other side `da` that lines up with the `"g"`/`"m"` term `de` in `xa-gtyp-bot-fill-ev`: the payload of a
 * nullable `(? T)`, the only closed-union member with `de`'s constructor and name (nil when none or several), or `da`.
 */
export function xaGtypBotFillSameHead(de: unknown, da: unknown, subst: unknown): unknown {
  if ((pairp(da) && al_equal(head(da), "?"))) {
    return xaGtypBotFillSameHead(de, xaGtypDeref(nth(1n, da), subst), subst);
  } else if (al_truthy(xaGtypOrP(da))) {
    return xaGtypBotFillOrMember(de, nth(1n, da), subst, null);
  } else {
    return da;
  }
}

/**
 * The only member of the closed union `ms` sharing the constructor and name of the `"g"`/`"m"` term `de` (the one met so
 * far is `found`), else nil.
 */
export function xaGtypBotFillOrMember(de: unknown, ms: unknown, subst: unknown, found: unknown): unknown {
  if ((ms === null)) {
    return found;
  } else {
    const m = xaGtypDeref(head(ms), subst);
    if ((!(pairp(m) &&
      (al_equal(head(m), "g") || al_equal(head(m), "m")) &&
      al_equal(nth(1n, m), nth(1n, de))))) {
      return xaGtypBotFillOrMember(de, tail(ms), subst, found);
    } else if ((found === null)) {
      return xaGtypBotFillOrMember(de, tail(ms), subst, m);
    } else {
      return null;
    }
  }
}

/** Literal slot types of actual `da` lined up with the literal slot list of the `"g"`/`"m"` vector term `de`, else nil. */
export function xaGtypBotFillAlits(de: unknown, da: unknown): unknown {
  const ls = xaNthSafe(3n, de);
  if (((!pairp(ls)) || (!pairp(da)))) {
    return null;
  } else if (((al_equal(head(da), "g") || al_equal(head(da), "m")) &&
    pairp(xaNthSafe(3n, da)) &&
    al_equal(xaListLen(nth(3n, da)), xaListLen(ls)))) {
    return nth(3n, da);
  } else if ((al_equal(head(da), "h") &&
    al_equal(nth(1n, da), nth(1n, de)) &&
    pairp(xaNthSafe(2n, da)) &&
    al_equal(xaListLen(nth(2n, da)), xaListLen(ls)))) {
    return nth(2n, da);
  } else {
    return null;
  }
}

/**
 * Slot types of actual `da` lined up with the recorded slots of the heterogeneous vector term `de`, else nil (a
 * heterogeneous list records a set of distinct element types, which has no slots to line up).
 */
export function xaGtypBotFillHlits(de: unknown, da: unknown): unknown {
  const ls = nth(2n, de);
  if (((!(al_equal(nth(1n, de), "vec"))) || (!pairp(da)))) {
    return null;
  } else if ((al_equal(head(da), "h") &&
    al_equal(nth(1n, da), "vec") &&
    pairp(xaNthSafe(2n, da)) &&
    al_equal(xaListLen(nth(2n, da)), xaListLen(ls)))) {
    return nth(2n, da);
  } else if (((al_equal(head(da), "g") || al_equal(head(da), "m")) &&
    al_equal(nth(1n, da), "vec") &&
    pairp(xaNthSafe(3n, da)) &&
    al_equal(xaListLen(nth(3n, da)), xaListLen(ls)))) {
    return nth(3n, da);
  } else if ((al_equal(head(da), "g") &&
    al_equal(nth(1n, da), "tuple") &&
    al_equal(xaListLen(nth(2n, da)), xaListLen(ls)))) {
    return nth(2n, da);
  } else {
    return null;
  }
}

/**
 * The expected type a container update checks its value `ta` against: the element, slot, key or value type `tk` with
 * its bottom slots filled from `ta` (`xa-gtyp-bot-keep`, `any` for an unknown value), since the update keeps that
 * filled type; `tk` itself when it holds no bottom.
 */
export function xaGtypBotExp(ta: unknown, tk: unknown, subst: unknown): unknown {
  if (al_truthy(xaGtypHasBotP(tk, subst))) {
    return xaGtypBotKeep(ta, tk, subst);
  } else {
    return tk;
  }
}

/**
 * The type a check keeps after accepting actual `ta` into the expected or accumulated type `tk`: `tk` resolved, with
 * its bottom slots filled from `ta` (`xa-gtyp-bot-fill`) when it has any.
 */
export function xaGtypBotKeep(ta: unknown, tk: unknown, subst: unknown): unknown {
  const rk = xaGtypResolveEval(tk, subst, null);
  if (al_truthy(xaGtypLitBotP(rk))) {
    return xaGtypResolveEval(xaGtypBotFill(ta, rk, subst), subst, null);
  } else {
    return rk;
  }
}

/**
 * Tuple slot types after `vec-set`/`put` stores a value of type `tval` at slot `ridx` (at every slot when `ridx` is
 * nil, a non-constant index): each such slot keeps its type with bottom slots filled from `tval` (`xa-gtyp-bot-keep`).
 */
export function xaGtypBotKeepSlots(ts: unknown, tval: unknown, ridx: unknown, i: unknown, subst: unknown, acc: unknown): unknown {
  if ((ts === null)) {
    return reverse(acc);
  } else {
    return xaGtypBotKeepSlots(tail(ts), tval, ridx, (i + 1n), subst, cons(
      (((ridx === null) || al_equal(i, ridx)) ? xaGtypBotKeep(tval, head(ts), subst) : head(ts)),
      acc
    ));
  }
}

/**
 * The last unification variable on the binding chain from the bound variable term `tp`: the one bound to a term that
 * is not itself a bound variable, whose binding every alias on the chain shares.
 */
export function xaGtypUvChainEnd(tp: unknown, subst: unknown): unknown {
  const v = (subst.get(xaGtypUvKey(nth(1n, tp))) ?? null);
  if ((pairp(v) &&
    al_equal(head(v), "uv") &&
    pairp(tail(v)) &&
    (!((subst.get(xaGtypUvKey(nth(1n, v))) ?? null) === null)))) {
    return xaGtypUvChainEnd(v, subst);
  } else {
    return tp;
  }
}

/**
 * True when the raw ACTUAL term `r` of a unifier pair is a bound, non-rigid unification variable whose binding `tb`
 * holds bottom (`xa-gtyp-has-bot-p`) and its values flow into a known receiver `to` (neither `any`, bottom,
 * `"__het__"` nor an open variable): the variable is then narrowed to the receiver's slot types once the pair unifies
 * (`xa-gtyp-bot-rebind-push`), so a later value cannot refill a slot a receiver already constrained.
 */
export function xaGtypBotRebindP(r: unknown, to: unknown, tb: unknown, subst: unknown): unknown {
  return (
    pairp(r)
      ? (
        al_equal(head(r), "uv")
          ? (
            pairp(tail(r))
              ? (
                (!((subst.get(xaGtypUvKey(nth(1n, r))) ?? null) === null))
                  ? (
                    (xaGtypRigidRawP(r, subst) === null)
                      ? (
                        (!(to === null))
                          ? (
                            (!(al_equal(to, "__err__")))
                              ? (
                                (!(al_equal(to, "__het__")))
                                  ? (
                                    (!(pairp(to) && al_equal(head(to), "uv")))
                                      ? ((!(pairp(tb) && al_equal(head(tb), "uv"))) ? xaGtypHasBotP(tb, subst) : null)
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

/**
 * Queues the `'xa-gtyp-bot-rebind` marker below a pair (it runs once the pair unified) narrowing the actual-side
 * variable of `(car pr)` to the receiver `t2` (`xa-gtyp-bot-narrow`), so `(app (None) pf (Some r))` of
 * `(def (app A) ((x A) (f (fn (A) i64)) (y A)) ...)` cannot hand an `!io` router to a `pf` typed for `!pure` ones.
 */
export function xaGtypBotRebindPush(pr: unknown, t1: unknown, t2: unknown, subst: unknown, rem: unknown): unknown {
  return cons(
    cons(
      sym("xa-gtyp-bot-rebind"),
      [sym("bot"), nth(1n, xaGtypUvChainEnd(head(pr), subst)), t2, t1, true]
    ),
    rem
  );
}

/**
 * True when `h` is a heterogeneous vector literal type recording its per-slot types, which a tuple check reads as
 * exact slot claims (so an h-vec may only take in vectors whose slots satisfy them).
 */
export function xaGtypHetVecSlotsP(h: unknown): unknown {
  return (
    pairp(h) &&
    (al_equal(head(h), "h") && (al_equal(nth(1n, h), "vec") && pairp(xaNthSafe(2n, h))))
  );
}

/** Joins two optional function effect annotations (`nil` if either is unconstrained, else bitwise union of caps and union of evars). */
export function xaGtypJoinEff(e1: unknown, e2: unknown): unknown {
  if (((e1 === null) || (e2 === null))) {
    return null;
  } else {
    return ["eff", (nth(1n, e1) | nth(1n, e2)), xaFncapUnionCaps(nth(2n, e1), nth(2n, e2))];
  }
}

/**
 * Joins `"nil"` with a dereferenced type `t0`: preserves `nil`/`bool`/`list`/`(? T)`, widens 1-element
 * `("g" "pair" (A "nil"))` to `(list A)`, and produces `(? T)` under `--strict-types` or gradual `any` otherwise.
 */
export function xaGtypJoinNilWith(t0: unknown, strictP: unknown): unknown {
  if ((al_equal(t0, "nil") || al_equal(t0, "bool") || al_equal(t0, "list"))) {
    return t0;
  } else if ((pairp(t0) && al_equal(head(t0), "?"))) {
    return t0;
  } else if ((pairp(t0) &&
    (al_equal(head(t0), "g") || al_equal(head(t0), "h")) &&
    al_equal(nth(1n, t0), "list"))) {
    return t0;
  } else if ((pairp(t0) &&
    al_equal(head(t0), "g") &&
    al_equal(nth(1n, t0), "pair") &&
    al_equal(nth(1n, nth(2n, t0)), "nil"))) {
    return ["g", "list", [nth(0n, nth(2n, t0))]];
  } else if (al_truthy(strictP)) {
    return xaGtypMkOpt(t0);
  } else {
    return null;
  }
}

/**
 * Reports whether parameter type `ta` is a definite subtype of `tb`, so a contravariant parameter meet can keep the
 * stricter side: a non-empty `(pair A (list A))` under `(list A)`, bare `pair` under `list`, and `T` under `(? T)`.
 */
export function xaGtypParamSubP(ta: unknown, tb: unknown, subst: unknown): unknown {
  const da = xaGtypDeref(ta, subst);
  const db = xaGtypDeref(tb, subst);
  if (((da === null) || (db === null))) {
    return null;
  } else if ((pairp(db) && al_equal(head(db), "?"))) {
    return al_equal(xaGtypResolveEval(da, subst, null), xaGtypResolveEval(nth(1n, db), subst, null));
  } else if ((pairp(da) &&
    al_equal(head(da), "g") &&
    al_equal(nth(1n, da), "pair") &&
    al_equal(xaListLen(nth(2n, da)), 2n) &&
    pairp(db) &&
    al_equal(head(db), "g") &&
    al_equal(nth(1n, db), "list") &&
    al_equal(xaListLen(nth(2n, db)), 1n))) {
    return (
      al_equal(xaGtypResolveEval(nth(0n, nth(2n, da)), subst, null), xaGtypResolveEval(head(nth(2n, db)), subst, null)) &&
      al_equal(xaGtypResolveEval(nth(1n, nth(2n, da)), subst, null), xaGtypResolveEval(db, subst, null))
    );
  } else if ((al_equal(da, "pair") && al_equal(db, "list"))) {
    return true;
  } else {
    return null;
  }
}

/**
 * Contravariant meet of a `(list E)` parameter with a non-empty `(pair A B)` one, in either order, as `(type . dyn)`:
 * the pair side when it fits the list side (its head into `E` and its tail into `(list E)`, `xa-gtyp-unify-one`),
 * so every argument it admits suits both functions; nil for other shapes or when it does not fit, leaving the
 * general unification of `xa-gtyp-meet-param-list`. Keeping the pair side unchecked would let
 * `(if c f1 f2)` of `f1 ((xs (list (Router !pure))))` and `f2 ((p (pair (Router !io) (list (Router !io)))))` take an
 * `!io` router for `f1`, or a `(pair str (list str))` for a `(list i64)`.
 */
export function xaGtypMeetListPair(da: unknown, db: unknown, dyn: unknown): unknown {
  if (al_truthy(xaGtypListPairShapesP(da, db))) {
    return xaGtypMeetPairFit(db, da, dyn);
  } else if (al_truthy(xaGtypListPairShapesP(db, da))) {
    return xaGtypMeetPairFit(da, db, dyn);
  } else {
    return null;
  }
}

/** True when `dl` is a `("g" "list" (E))` term and `dp` a `("g" "pair" (A B))` term. */
export function xaGtypListPairShapesP(dl: unknown, dp: unknown): unknown {
  return (
    pairp(dl) &&
    (
      al_equal(head(dl), "g") &&
      (
        al_equal(nth(1n, dl), "list") &&
        (
          al_equal(xaListLen(nth(2n, dl)), 1n) &&
          (
            pairp(dp) &&
            (
              al_equal(head(dp), "g") &&
              (al_equal(nth(1n, dp), "pair") && al_equal(xaListLen(nth(2n, dp)), 2n))
            )
          )
        )
      )
    )
  );
}

/** `(dp . dyn)`, `dp` resolved, when the pair parameter type `dp` unifies into the list parameter type `dl`, else nil. */
export function xaGtypMeetPairFit(dp: unknown, dl: unknown, dyn: unknown): unknown {
  const ur = xaGtypUnifyOne(dp, dl, dyn);
  if (al_truthy(head(ur))) {
    return cons(xaGtypResolveEval(dp, head(tail(ur)), null), tail(ur));
  } else {
    return null;
  }
}

/** Computes the contravariant parameter meet of two function parameter lists for branch joins, returning `(params . dyn)` or `nil` when incompatible. */
export function xaGtypMeetParamList(p1: unknown, p2: unknown, dyn: unknown, acc: unknown): unknown {
  if ((p1 === null)) {
    return cons(reverse(acc), dyn);
  } else {
    const subst = head(dyn);
    const da = xaGtypDeref(head(p1), subst);
    const db = xaGtypDeref(head(p2), subst);
    const lp = xaGtypMeetListPair(da, db, dyn);
    if (al_equal(da, db)) {
      return xaGtypMeetParamList(tail(p1), tail(p2), dyn, cons(da, acc));
    } else if ((da === null)) {
      return xaGtypMeetParamList(tail(p1), tail(p2), dyn, cons(db, acc));
    } else if ((db === null)) {
      return xaGtypMeetParamList(tail(p1), tail(p2), dyn, cons(da, acc));
    } else if (al_truthy(xaGtypParamSubP(da, db, subst))) {
      return xaGtypMeetParamList(tail(p1), tail(p2), dyn, cons(da, acc));
    } else if (al_truthy(xaGtypParamSubP(db, da, subst))) {
      return xaGtypMeetParamList(tail(p1), tail(p2), dyn, cons(db, acc));
    } else if ((stringp(da) &&
      pairp(db) &&
      (al_equal(head(db), "g") || al_equal(head(db), "m")) &&
      al_truthy(xaGtypGradualCompatP(db, da)))) {
      return xaGtypMeetParamList(tail(p1), tail(p2), dyn, cons(db, acc));
    } else if ((stringp(db) &&
      pairp(da) &&
      (al_equal(head(da), "g") || al_equal(head(da), "m")) &&
      al_truthy(xaGtypGradualCompatP(da, db)))) {
      return xaGtypMeetParamList(tail(p1), tail(p2), dyn, cons(da, acc));
    } else if ((!(lp === null))) {
      return xaGtypMeetParamList(tail(p1), tail(p2), tail(lp), cons(head(lp), acc));
    } else {
      const u1 = xaGtypUnifyOne(da, db, dyn);
      if (al_truthy(head(u1))) {
        const dyn1 = tail(u1);
        return xaGtypMeetParamList(tail(p1), tail(p2), dyn1, cons(xaGtypResolveEval(da, head(dyn1), null), acc));
      } else {
        const u2 = xaGtypUnifyOne(db, da, dyn);
        if (al_truthy(head(u2))) {
          const dyn1 = tail(u2);
          return xaGtypMeetParamList(tail(p1), tail(p2), dyn1, cons(xaGtypResolveEval(db, head(dyn1), null), acc));
        } else {
          return null;
        }
      }
    }
  }
}

/** Unindexed widening of a length-indexed vector term, used when a branch join cannot keep the length. */
export function xaGtypVnWide(d: unknown): unknown {
  if (al_equal(nth(1n, d), "vec")) {
    return ["g", "vec", [nth(2n, d)]];
  } else {
    return nth(1n, d);
  }
}

/**
 * Joins a length-indexed vector with another type. The join never invents an element type: equal kind,
 * element and length keep the index; a differing length keeps the element and drops the index; a differing
 * element drops to the bare vector kind (which claims nothing about elements) or to gradual `any`.
 */
export function xaGtypJoinVn(d1: unknown, d2: unknown, subst: unknown): unknown {
  if ((al_truthy(xaGtypVnP(d1)) && al_truthy(xaGtypVnP(d2)))) {
    if ((al_equal(nth(1n, d1), nth(1n, d2)) === null)) {
      return null;
    } else if ((al_equal(nth(2n, d1), nth(2n, d2)) === null)) {
      if (al_equal(nth(1n, d1), "vec")) {
        return null;
      } else {
        return nth(1n, d1);
      }
    } else if (((!(xaVecnDerefLen(nth(3n, d1), subst) === null)) &&
      al_equal(xaVecnDerefLen(nth(3n, d1), subst), xaVecnDerefLen(nth(3n, d2), subst)))) {
      return xaGtypMkVnK(
        nth(1n, d1),
        nth(2n, d1),
        xaVecnDerefLen(nth(3n, d1), subst),
        al_or(xaNthSafe(4n, d1), () => xaNthSafe(4n, d2))
      );
    } else {
      return xaGtypVnWide(d1);
    }
  } else if (al_truthy(xaGtypVnP(d1))) {
    return xaGtypJoinVnOne(d1, d2, subst);
  } else {
    return xaGtypJoinVnOne(d2, d1, subst);
  }
}

/**
 * Element term of a non-indexed vector partner (`(vec T)`), or the marker `'none` when the partner claims
 * nothing about its elements, so a join can tell "unknown element" from "different element".
 */
export function xaGtypJoinVnOtherElem(dother: unknown): unknown {
  if ((pairp(dother) &&
    al_equal(head(dother), "g") &&
    al_equal(nth(1n, dother), "vec") &&
    al_equal(xaListLen(nth(2n, dother)), 1n))) {
    return head(nth(2n, dother));
  } else {
    return sym("none");
  }
}

/**
 * Joins a length-indexed vector `dv` with a non-indexed partner. A bare polymorphic `"vec"` claims nothing about its
 * elements, so joining it with `(vec T N)` always drops to bare `"vec"` (never inventing `T` for the unknown elements).
 * A bare packed kind (`i64-vec`, `f64-vec`, ...) already guarantees its element type, so its gradual join keeps `dv`'s
 * length as an INFERRED index (static index rejection stays off, runtime guard stays on). A `(vec T)` partner with the
 * same element keeps that element and drops only the length; anything else falls back to `"vec"` or `nil`.
 */
export function xaGtypJoinVnOne(dv: unknown, dother: unknown, subst: unknown): unknown {
  const oe = xaGtypJoinVnOtherElem(dother);
  if ((al_equal(dother, nth(1n, dv)) && al_equal(dother, "vec"))) {
    return "vec";
  } else if (al_equal(dother, nth(1n, dv))) {
    return xaGtypMkVnK(nth(1n, dv), nth(2n, dv), nth(3n, dv), sym("inf"));
  } else if ((al_equal(nth(1n, dv), "vec") && (!(al_eq(oe, sym("none")))) && al_equal(oe, nth(2n, dv)))) {
    return dother;
  } else if ((al_equal(nth(1n, dv), "vec") &&
    pairp(dother) &&
    al_equal(head(dother), "g") &&
    al_equal(nth(1n, dother), "vec"))) {
    return "vec";
  } else if ((al_equal(nth(1n, dv), "vec") &&
    pairp(dother) &&
    al_equal(head(dother), "h") &&
    al_equal(nth(1n, dother), "vec"))) {
    return "vec";
  } else {
    return null;
  }
}

/**
 * Drops the length index from a vector term, leaving the unindexed shape the sequence builtins match on,
 * so a term whose length was merely INFERRED (`(i64-vec-from-list (list 1 2))`) is still accepted wherever
 * its unindexed kind is; non-indexed terms pass through untouched.
 */
export function xaGtypVnUnindex(t0: unknown): unknown {
  if (al_truthy(xaGtypVnP(t0))) {
    return xaGtypVnWide(t0);
  } else {
    return t0;
  }
}

