// [Alien pure view (ts) | 70 fns, 0 structs | 18 effectful]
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
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * Kernel-Certified Optimizer Equivalence Verification (--equiv-orig <orig.aln> --file <opt.aln>)
 * Recursively normalize a list of subexpressions from fx ops to exact integer ring ops for equiv polynomial checking.
 */
export function xanStripFxPolyList(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xanStripFxPolyList(tail(xs), cons(xanStripFxPoly(head(xs)), acc));
  }
}

/** Strip verified-safe fx+/fx-/fx* /fxshl into exact ring ops (+, -, *) for kernel polynomial equivalence fallback. */
export function xanStripFxPoly(expr: unknown): unknown {
  if ((numberp(expr) || symbolp(expr))) {
    return expr;
  } else if ((pairp(expr) && al_truthy(xanProperListP(expr)) && symbolp(head(expr)))) {
    const hd = head(expr);
    const args = tail(expr);
    if ((al_eq(hd, sym("+")) || al_eq(hd, sym("fx+")))) {
      return cons(sym("+"), xanStripFxPolyList(args, null));
    } else if ((al_eq(hd, sym("-")) || al_eq(hd, sym("fx-")))) {
      return cons(sym("-"), xanStripFxPolyList(args, null));
    } else if ((al_eq(hd, sym("*")) || al_eq(hd, sym("fx*")))) {
      return cons(sym("*"), xanStripFxPolyList(args, null));
    } else if ((al_eq(hd, sym("fxshl")) &&
      (xanProperListLen(args) === 2n) &&
      numberp(nth(1n, args)) &&
      (nth(1n, args) >= 0n) &&
      (nth(1n, args) <= 60n))) {
      return [sym("*"), xanStripFxPoly(nth(0n, args)), xanPow2Loop(nth(1n, args), 1n)];
    } else {
      return expr;
    }
  } else {
    return expr;
  }
}

/** Bind pnames2 into env2 using the exact symbolic (vid . kind) entries allocated for pnames1 in env1. */
export function xanVcBindAlphaParams(pnames1: unknown, pnames2: unknown, env1: unknown, env2: unknown): unknown {
  if (((pnames1 === null) || (pnames2 === null))) {
    return env2;
  } else {
    return xanVcBindAlphaParams(tail(pnames1), tail(pnames2), env1, mapPut(env2, head(pnames2), (env1.get(head(pnames1)) ?? null)));
  }
}

/** Prove pointwise value equality across matching element/slot lists of (values ...) or (tuple ...) terms. */
export function xanVcProveValEqList(st: unknown, ids1: unknown, ks1: unknown, ids2: unknown, ks2: unknown, gEq: unknown, smap: unknown, dmap: unknown, nm: unknown, lamDepth: unknown): unknown {
  if (((ids1 === null) && (ids2 === null))) {
    return cons(true, st);
  } else if (((ids1 === null) || (ids2 === null) || (ks1 === null) || (ks2 === null))) {
    return cons(null, ("Equivalence failed in " + al_str(nm) + ": compound value arity mismatch"));
  } else {
    return xanLetOk(
      (s1(xanVcProveValEq(st, head(ids1), head(ks1), head(ids2), head(ks2), gEq, smap, dmap, nm, null, lamDepth)))(),
      xanVcProveValEqList(s1, tail(ids1), tail(ks1), tail(ids2), tail(ks2), gEq, smap, dmap, nm, lamDepth)
    );
  }
}

/** Prove id1 = id2 on a decidable-equality kind by showing the disequality state is dead (kernel-certified CC refutation). */
// local
function xanVcProveTneDead(st: unknown, id1: unknown, id2: unknown, nm: unknown): unknown {
  const dr = xanStCheckDead(xanStAddTne(st, id1, id2));
  if (al_eq(head(dr), sym("dead"))) {
    return cons(true, xanStBumpVc(st, 1n, 1n));
  } else if (al_eq(head(dr), sym("kernel-err"))) {
    return cons(null, tail(dr));
  } else {
    return cons(
      null,
      ("Equivalence failed in " + al_str(nm) + ": could not prove optimized value equals original")
    );
  }
}

/** Prove certified semantic equality between two symbolic values (ints via LIA/poly, values/tuples componentwise, pure lambdas extensionally, decidable kinds via CC). */
export function xanVcProveValEq(st: unknown, id1: unknown, k1: unknown, id2: unknown, k2: unknown, gEq: unknown, smap: unknown, dmap: unknown, nm: unknown, polyOk: unknown, lamDepth: unknown): unknown {
  const sk1 = xanUnwrapSingleVal(xanStripUtd(k1));
  const sk2 = xanUnwrapSingleVal(xanStripUtd(k2));
  if ((al_truthy(xanIntKP(sk1)) && al_truthy(xanIntKP(sk2)))) {
    const eqr = xanVcProveIntEq(st, id1, id2, ("opt equivalence in " + al_str(nm)));
    if (al_truthy(head(eqr))) {
      return eqr;
    } else if (al_truthy(polyOk)) {
      return cons(true, xanStBumpVc(st, 1n, 1n));
    } else {
      return eqr;
    }
  } else if ((id1 === id2)) {
    return cons(true, xanStBumpVc(st, 1n, 1n));
  } else if (((al_truthy(xanValuesKindP(sk1)) && al_truthy(xanValuesKindP(sk2))) ||
    (al_truthy(xanTupleKindP(sk1)) && al_truthy(xanTupleKindP(sk2))))) {
    const tag = (al_truthy(xanValuesKindP(sk1)) ? sym("values") : sym("tuple"));
    const d1 = ((al_at(st, 1n)).get(id1) ?? null);
    const d2 = ((al_at(st, 1n)).get(id2) ?? null);
    if ((al_eq(al_at(d1, 0n), sym("app")) &&
      al_eq(al_at(d1, 1n), tag) &&
      al_eq(al_at(d2, 0n), sym("app")) &&
      al_eq(al_at(d2, 1n), tag) &&
      (xanProperListLen(al_at(d1, 2n)) === xanProperListLen(al_at(d2, 2n))))) {
      return xanVcProveValEqList(st, al_at(d1, 2n), tail(sk1), al_at(d2, 2n), tail(sk2), gEq, smap, dmap, nm, lamDepth);
    } else if (al_truthy(xanKindDecidableEqP(sk1, smap, dmap, new Map()))) {
      return xanVcProveTneDead(st, id1, id2, nm);
    } else {
      return cons(null, ("Equivalence failed in " + al_str(nm) + ": unmodeled float/opaque equivalence"));
    }
  } else if ((pairp(sk1) &&
    al_eq(head(sk1), sym("fn")) &&
    pairp(sk2) &&
    al_eq(head(sk2), sym("fn")) &&
    (lamDepth < 4n))) {
    const d1 = ((al_at(st, 1n)).get(id1) ?? null);
    const d2 = ((al_at(st, 1n)).get(id2) ?? null);
    if ((!(al_eq(al_at(d1, 0n), sym("var")) &&
      (al_len(d1) >= 4n) &&
      al_eq(al_at(d2, 0n), sym("var")) &&
      (al_len(d2) >= 4n)))) {
      return cons(null, ("Equivalence failed in " + al_str(nm) + ": unmodeled opaque function equivalence"));
    } else {
      const l1 = al_at(d1, 3n);
      const l2 = al_at(d2, 3n);
      const pnames1 = al_at(l1, 0n);
      const pkinds1 = al_at(l1, 1n);
      const pguards1 = al_at(l1, 2n);
      const hasRet1 = al_at(l1, 3n);
      const finalRk1 = al_at(l1, 4n);
      const body1 = al_at(l1, 5n);
      const env1 = al_at(l1, 6n);
      const pnames2 = al_at(l2, 0n);
      const pkinds2 = al_at(l2, 1n);
      const pguards2 = al_at(l2, 2n);
      const hasRet2 = al_at(l2, 3n);
      const finalRk2 = al_at(l2, 4n);
      const body2 = al_at(l2, 5n);
      const env2 = al_at(l2, 6n);
      if ((!((xanProperListLen(pnames1) === xanProperListLen(pnames2)) &&
        al_equal(pkinds1, pkinds2) &&
        al_equal(pguards1, pguards2) &&
        al_eq(hasRet1, hasRet2) &&
        al_equal(finalRk1, finalRk2)))) {
        return cons(null, ("Equivalence failed in " + al_str(nm) + ": lambda signature or guard mismatch"));
      } else {
        const stIn = xanStWithEvs(xanStWithCounts(st, 0n, 0n), xanStEvs(st), null);
        const pv = xanVcAllocParamsG(pnames1, pkinds1, pguards1, 0n, stIn, env1, null, null, true);
        const stL = al_at(pv, 0n);
        const lamEnv1 = al_at(pv, 1n);
        const lamEnv2 = xanVcBindAlphaParams(pnames1, pnames2, lamEnv1, env2);
        const gLam = xanGeForLambda(gEq);
        const lnm = ("lambda in " + al_str(nm));
        return xanLetOk(
          (brs1(xanVcEvalProgn(body1, lamEnv1, stL, gLam, finalRk1)))(
            er(xanVcCheckEquivBrs1(brs1, body2, lamEnv2, gLam, finalRk1, hasRet1, smap, dmap, lnm, null, al_wrap((lamDepth + 1n)), 0n, 0n)),
            tr(xanVcEquivTrapFrom(body2, lamEnv2, body1, lamEnv1, stL, gLam, finalRk1, hasRet1, lnm))
          ),
          cons(
            true,
            xanStBumpVc(
              st,
              al_wrap((al_wrap((head(er) + head(tr))) + 1n)),
              al_wrap((al_wrap((tail(er) + tail(tr))) + 1n))
            )
          )
        );
      }
    }
  } else if (al_truthy(xanKindDecidableEqP(sk1, smap, dmap, new Map()))) {
    return xanVcProveTneDead(st, id1, id2, nm);
  } else {
    return cons(null, ("Equivalence failed in " + al_str(nm) + ": unmodeled float/opaque equivalence"));
  }
}

/** Verify each optimized exit branch matches an original exit branch's type, fix61 range, and certified value equality. */
export function xanVcCheckEquivBrs2(id1: unknown, k1: unknown, brs2: unknown, gEq: unknown, retK: unknown, retGuardedP: unknown, smap: unknown, dmap: unknown, nm: unknown, polyOk: unknown, lamDepth: unknown, vcAcc: unknown, certAcc: unknown): unknown {
  if ((brs2 === null)) {
    return cons(true, cons(vcAcc, certAcc));
  } else {
    const b2 = head(brs2);
    const id2 = al_at(b2, 0n);
    const k2 = al_at(b2, 1n);
    const st2 = al_at(b2, 2n);
    if ((!(al_truthy(xanKindGuardCompatP(k2, retK, null)) &&
      (al_truthy(xanKindCompatP(xanStripUtd(k1), xanStripUtd(k2))) ||
        al_truthy(xanKindCompatP(xanStripUtd(k2), xanStripUtd(k1))))))) {
      return cons(null, ("Equivalence failed in " + al_str(nm) + ": optimized branch type mismatch"));
    } else {
      return xanLetOk(
        (st2b(xanVcCheckRetValue(id2, k2, retK, retGuardedP, st2, ("opt " + al_str(nm)))))(sf(xanVcProveValEq(st2b, id1, k1, id2, k2, gEq, smap, dmap, nm, polyOk, lamDepth))),
        xanVcCheckEquivBrs2(id1, k1, tail(brs2), gEq, retK, retGuardedP, smap, dmap, nm, polyOk, lamDepth, al_wrap((vcAcc + al_at(sf, 6n))), al_wrap((certAcc + al_at(sf, 7n))))
      );
    }
  }
}

/** For each original exit branch, symbolically run the optimized body in the same path state and prove value equality. */
export function xanVcCheckEquivBrs1(brs1: unknown, body2: unknown, env0: unknown, gEq: unknown, retK: unknown, retGuardedP: unknown, smap: unknown, dmap: unknown, nm: unknown, polyOk: unknown, lamDepth: unknown, vcAcc: unknown, certAcc: unknown): unknown {
  if ((brs1 === null)) {
    return cons(true, cons(vcAcc, certAcc));
  } else {
    const b1 = head(brs1);
    const id1 = al_at(b1, 0n);
    const k1 = al_at(b1, 1n);
    const st1 = al_at(b1, 2n);
    return xanLetOk(
      (rrng(xanVcCheckRetValue(id1, k1, retK, retGuardedP, st1, ("orig " + al_str(nm)))))(
        br2(xanVcEvalProgn(body2, env0, xanStWithEvs(rrng, xanStEvs(rrng), true), gEq, retK)),
        er(xanVcCheckEquivBrs2(id1, k1, br2, gEq, retK, retGuardedP, smap, dmap, nm, polyOk, lamDepth, 0n, 0n))
      ),
      xanVcCheckEquivBrs1(tail(brs1), body2, env0, gEq, retK, retGuardedP, smap, dmap, nm, polyOk, lamDepth, al_wrap((vcAcc + head(er))), al_wrap((certAcc + tail(er))))
    );
  }
}

/** Prove behavioral equivalence between original and optimized function bodies across every narrowed requires entry pair. */
export function xanVcProveEquivOnSts(body1: unknown, body2: unknown, reqEsts: unknown, gEq: unknown, retK: unknown, retGuardedP: unknown, smap: unknown, dmap: unknown, nm: unknown, polyOk: unknown, vcAcc: unknown, certAcc: unknown): unknown {
  if ((reqEsts === null)) {
    return cons(true, cons(vcAcc, certAcc));
  } else {
    const es = head(reqEsts);
    const env1 = head(es);
    const st1 = tail(es);
    return xanLetOk(
      (br1(xanVcEvalProgn(body1, env1, st1, gEq, retK)))(er(xanVcCheckEquivBrs1(br1, body2, env1, gEq, retK, retGuardedP, smap, dmap, nm, polyOk, 0n, 0n, 0n))),
      xanVcProveEquivOnSts(body1, body2, tail(reqEsts), gEq, retK, retGuardedP, smap, dmap, nm, polyOk, al_wrap((vcAcc + head(er))), al_wrap((certAcc + tail(er))))
    );
  }
}

/**
 * Trap-equivalence reverse pass: run body-a in normal mode and re-run body-b in check mode from every exit, so every
 * runtime check body-b performs is justified by body-a (body-b never traps on an input where body-a returns).
 */
export function xanVcEquivTrapPass(bodyA: unknown, bodyB: unknown, reqEsts: unknown, gEq: unknown, retK: unknown, retGuardedP: unknown, nm: unknown, vcAcc: unknown, certAcc: unknown): unknown {
  if ((reqEsts === null)) {
    return cons(true, cons(vcAcc, certAcc));
  } else {
    const es = head(reqEsts);
    const env1 = head(es);
    const st1 = tail(es);
    return xanLetOk(
      (er(xanVcEquivTrapFrom(bodyA, env1, bodyB, env1, st1, gEq, retK, retGuardedP, nm)))(),
      xanVcEquivTrapPass(bodyA, bodyB, tail(reqEsts), gEq, retK, retGuardedP, nm, al_wrap((vcAcc + head(er))), al_wrap((certAcc + tail(er))))
    );
  }
}

/**
 * One reverse trap pass from one entry state: body-a runs in normal mode under env-a, then body-b re-runs in check mode
 * under env-b from each of its exits (top-level bodies share one env; alpha-renamed lambda bodies keep their own).
 */
export function xanVcEquivTrapFrom(bodyA: unknown, envA: unknown, bodyB: unknown, envB: unknown, st: unknown, gEq: unknown, retK: unknown, retGuardedP: unknown, nm: unknown): unknown {
  return xanLetOk(
    (bra(xanVcEvalProgn(bodyA, envA, st, gEq, retK)))(),
    xanVcEquivTrapBrs(bra, bodyB, envB, gEq, retK, retGuardedP, nm, 0n, 0n)
  );
}

/**
 * Log body-a's return guard on each exit branch, then re-run body-b from it in check mode (its return guards included);
 * `ret-guarded-p` says whether that return guard exists at all (never for `def -> (values ...)` or unannotated lambdas).
 */
export function xanVcEquivTrapBrs(bra: unknown, bodyB: unknown, env0: unknown, gEq: unknown, retK: unknown, retGuardedP: unknown, nm: unknown, vcAcc: unknown, certAcc: unknown): unknown {
  if ((bra === null)) {
    return cons(true, cons(vcAcc, certAcc));
  } else {
    const b = head(bra);
    return xanLetOk(
      (rr(
        xanVcCheckRetValue(
          al_at(b, 0n),
          al_at(b, 1n),
          retK,
          retGuardedP,
          al_at(b, 2n),
          ("trap pass " + al_str(nm))
        )
      ))(
        brb(xanVcEvalProgn(bodyB, env0, xanStWithEvs(rr, xanStEvs(rr), true), gEq, retK)),
        cr(xanVcEquivTrapRets(brb, retK, retGuardedP, nm, 0n, 0n))
      ),
      xanVcEquivTrapBrs(tail(bra), bodyB, env0, gEq, retK, retGuardedP, nm, al_wrap((vcAcc + head(cr))), al_wrap((certAcc + tail(cr))))
    );
  }
}

/** Justify the return-guard trap events of every check-mode exit branch of the re-run body. */
export function xanVcEquivTrapRets(brs: unknown, retK: unknown, retGuardedP: unknown, nm: unknown, vcAcc: unknown, certAcc: unknown): unknown {
  if ((brs === null)) {
    return cons(true, cons(vcAcc, certAcc));
  } else {
    const b = head(brs);
    return xanLetOk(
      (sr(
        xanVcCheckRetValue(
          al_at(b, 0n),
          al_at(b, 1n),
          retK,
          retGuardedP,
          al_at(b, 2n),
          ("trap pass " + al_str(nm))
        )
      ))(),
      xanVcEquivTrapRets(tail(brs), retK, retGuardedP, nm, al_wrap((vcAcc + al_at(sr, 6n))), al_wrap((certAcc + al_at(sr, 7n))))
    );
  }
}

/** Set up shared symbolic parameters and deterministic uninterpreted callees to prove one rewritten defun equivalent. */
export function xanVcProveDefunEquiv(d1: unknown, d2: unknown, sig: unknown, smap: unknown, dmap: unknown, vmap: unknown, fnmap: unknown, tsigs: unknown, cg: unknown, sopmap: unknown, tmap: unknown, normAmap: unknown): unknown {
  const nm = al_at(d1, 0n);
  const pnames = al_at(sig, 0n);
  const pkinds = al_at(sig, 1n);
  const retK = al_at(sig, 2n);
  const retGuardedP = al_bool((!al_truthy(xanValuesKindP(retK))));
  const reqs = al_at(sig, 3n);
  const body1 = al_at(d1, 9n);
  const body2 = al_at(d2, 9n);
  const fnTps = al_at(d1, 10n);
  const fnEps = al_at(d1, 11n);
  const polyOk = (
    al_truthy(xanIntKP(retK))
      ? (
        pairp(body1)
          ? (
            (tail(body1) === null)
              ? (
                pairp(body2)
                  ? (
                    (tail(body2) === null)
                      ? xanKCheckPolyLaw(pnames, xanStripFxPoly(head(body1)), xanStripFxPoly(head(body2)))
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
  const st0 = xanStInit();
  const pv = xanVcAllocParams(pnames, pkinds, 0n, st0, new Map(), null, null, true);
  const st1 = al_at(pv, 0n);
  const env0 = al_at(pv, 1n);
  const pids = al_at(pv, 2n);
  const adtPs = al_at(pv, 3n);
  const tpBind = ((fnTps === null) ? null : xanBindFnTparams(fnTps, new Map()));
  const tctx = [tmap, normAmap, tpBind, xanModBindSyms(fnTps, new Map()), xanModBindSyms(fnEps, new Map())];
  const gCt = [smap, dmap, vmap, fnmap, tsigs, cg, null, pids, null, adtPs, 0n, sopmap, tctx];
  const gEq = [smap, dmap, vmap, fnmap, tsigs, cg, null, pids, null, adtPs, 4n, sopmap, tctx];
  return xanLetOk(
    (reqEsts(xanVcAssumeRequiresEsts(reqs, env0, st1, gCt)))(),
    (
      (reqEsts === null)
        ? cons(null, ("Equivalence error in " + al_str(nm) + ": requires precondition is unsatisfiable"))
        : xanLetOk(
          (p1(xanEquivErrIn(nm, xanVcProveEquivOnSts(body1, body2, reqEsts, gEq, retK, retGuardedP, smap, dmap, nm, polyOk, 0n, 0n))))(p2(xanEquivErrIn(nm, xanVcEquivTrapPass(body2, body1, reqEsts, gEq, retK, retGuardedP, nm, 0n, 0n)))),
          cons(true, cons(al_wrap((head(p1) + head(p2))), al_wrap((tail(p1) + tail(p2)))))
        )
    )
  );
}

/** Name the function in a trap-model equivalence failure ("runtime check ..." becomes "Equivalence failed in f: ..."). */
export function xanEquivErrIn(nm: unknown, r: unknown): unknown {
  if (((head(r) === null) &&
    stringp(tail(r)) &&
    (al_len(tail(r)) >= 14n) &&
    al_equal(al_sub(tail(r), 0n, 14n), "runtime check "))) {
    return cons(null, ("Equivalence failed in " + al_str(nm) + ": " + tail(r)));
  } else {
    return r;
  }
}

/** Verify and prove equivalence for a modified effect-polymorphic (!e) function whose original and optimized bodies are both pure. */
export function xanVcProvePureEffPolyEquiv(d1: unknown, d2: unknown, p1: unknown, p2: unknown): unknown {
  const nm = al_at(d1, 0n);
  const smap = al_at(p1, 0n);
  const dmap = al_at(p1, 1n);
  const vmap = al_at(p1, 2n);
  const fnmap1 = al_at(p1, 4n);
  const tsigs1 = al_at(p1, 6n);
  const cg1 = al_at(p1, 7n);
  const sopmap = al_at(p1, 8n);
  const rec1 = al_at(p1, 9n);
  const tmap = al_at(p1, 10n);
  const normAmap = al_at(p1, 11n);
  const allowed1 = al_at(p1, 12n);
  const effects1 = al_at(p1, 13n);
  const fnmap2 = al_at(p2, 4n);
  const tsigs2 = al_at(p2, 6n);
  const cg2 = al_at(p2, 7n);
  const tmap2 = al_at(p2, 10n);
  const normAmap2 = al_at(p2, 11n);
  const allowed2 = al_at(p2, 12n);
  const effects2 = al_at(p2, 13n);
  const bnd = xanModBindSyms(al_at(d1, 1n), new Map());
  const tpSet = xanModBindSyms(al_at(d1, 10n), new Map());
  const epSet = xanModBindSyms(al_at(d1, 11n), new Map());
  const tctx = [tmap, normAmap, tpSet, epSet];
  const tctx2 = [tmap2, normAmap2, tpSet, epSet];
  const name = al_str(nm);
  if (((al_at(d1, 11n) === null) || al_truthy(al_at(d1, 12n)))) {
    return cons(
      null,
      ("Equivalence failed in " + name + ": cannot prove equivalence of modified effectful or variadic function")
    );
  } else {
    return xanLetOk(
      (sig(xanTryBuildTsigCore(d1, smap, dmap, rec1, true)))(),
      (
        (sig === null)
          ? cons(
            null,
            ("Equivalence failed in " + name + ": cannot prove equivalence of modified untyped effectful function")
          )
          : xanLetOk(
            (_a1r(
              (
                (al_at(d1, 6n) === null)
                  ? cons(true, null)
                  : xanAuditExprList(
                    al_at(d1, 6n),
                    bnd,
                    ("requires of " + name),
                    allowed1,
                    effects1,
                    dmap,
                    smap,
                    vmap,
                    tctx
                  )
              )
            ))(
              _a1e(
                (
                  (al_at(d1, 7n) === null)
                    ? cons(true, null)
                    : xanAuditExprList(
                      al_at(d1, 7n),
                      mapPut(bnd, sym("result"), true),
                      ("ensures of " + name),
                      allowed1,
                      effects1,
                      dmap,
                      smap,
                      vmap,
                      tctx
                    )
                )
              ),
              _a1d(
                (
                  (al_at(d1, 8n) === null)
                    ? cons(true, null)
                    : xanAuditExprList(
                      al_at(d1, 8n),
                      bnd,
                      ("decreases of " + name),
                      allowed1,
                      effects1,
                      dmap,
                      smap,
                      vmap,
                      tctx
                    )
                )
              ),
              _a1b(xanAuditExprList(al_at(d1, 9n), bnd, name, allowed1, effects1, dmap, smap, vmap, tctx)),
              _a2b(xanAuditExprList(al_at(d2, 9n), bnd, ("opt " + name), allowed2, effects2, dmap, smap, vmap, tctx2)),
              _v1(xanVcVerifyTypedDefun(d1, sig, smap, dmap, vmap, fnmap1, tsigs1, cg1, sopmap, tmap, normAmap)),
              _v2(xanVcVerifyTypedDefun(d2, sig, smap, dmap, vmap, fnmap2, tsigs2, cg2, sopmap, tmap2, normAmap2))
            ),
            xanVcProveDefunEquiv(d1, d2, sig, smap, dmap, vmap, fnmap1, tsigs1, cg1, sopmap, tmap, normAmap)
          )
      )
    );
  }
}

/** Verify that a function's name, parameters, types, capabilities, and contracts are unchanged by optimization. */
export function xanDefunSigEqualP(d1: unknown, d2: unknown): unknown {
  return (
    al_eq(al_at(d1, 0n), al_at(d2, 0n)) &&
    (
      al_equal(al_at(d1, 1n), al_at(d2, 1n)) &&
      (
        al_equal(al_at(d1, 2n), al_at(d2, 2n)) &&
        (
          al_equal(al_at(d1, 3n), al_at(d2, 3n)) &&
          (
            al_eq(al_at(d1, 4n), al_at(d2, 4n)) &&
            (
              al_equal(al_at(d1, 5n), al_at(d2, 5n)) &&
              (
                al_equal(al_at(d1, 6n), al_at(d2, 6n)) &&
                (
                  al_equal(al_at(d1, 7n), al_at(d2, 7n)) &&
                  (
                    al_equal(al_at(d1, 8n), al_at(d2, 8n)) &&
                    (
                      al_equal(al_at(d1, 10n), al_at(d2, 10n)) &&
                      (al_equal(al_at(d1, 11n), al_at(d2, 11n)) && al_eq(al_at(d1, 12n), al_at(d2, 12n)))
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

/** Check signature invariance on every defun and prove semantic equivalence for every defun whose body changed. */
export function xanVerifyOptEquivDefuns(ds1: unknown, ds2: unknown, p1: unknown, p2: unknown, rwCnt: unknown, vcAcc: unknown, certAcc: unknown): unknown {
  if ((ds1 === null)) {
    return cons(true, [rwCnt, vcAcc, certAcc]);
  } else {
    const d1 = head(ds1);
    const d2 = head(ds2);
    const nm = al_at(d1, 0n);
    if ((!(al_truthy(xanDefunSigEqualP(d1, d2))))) {
      return xanErrCat("Equivalence failed: signature or contract changed for ", al_str(nm));
    } else if (al_equal(al_at(d1, 9n), al_at(d2, 9n))) {
      return xanVerifyOptEquivDefuns(tail(ds1), tail(ds2), p1, p2, rwCnt, vcAcc, certAcc);
    } else {
      const tsigs1 = al_at(p1, 6n);
      const tsigs2 = al_at(p2, 6n);
      if (al_eq(al_at(d1, 4n), sym("effect"))) {
        return xanLetOk(
          (eqr(xanVcProvePureEffPolyEquiv(d1, d2, p1, p2)))(),
          xanVerifyOptEquivDefuns(tail(ds1), tail(ds2), p1, p2, al_wrap((rwCnt + 1n)), al_wrap((vcAcc + head(eqr))), al_wrap((certAcc + tail(eqr))))
        );
      } else if ((!(tsigs1.has(nm) && tsigs2.has(nm)))) {
        return cons(
          null,
          ("Equivalence failed in " + al_str(nm) + ": cannot prove equivalence of modified untyped function")
        );
      } else {
        return xanLetOk(
          (eqr(xanVcProveDefunEquiv(d1, d2, (tsigs1.get(nm) ?? null), al_at(p1, 0n), al_at(p1, 1n), al_at(p1, 2n), al_at(p1, 4n), tsigs1, al_at(p1, 7n), al_at(p1, 8n), al_at(p1, 10n), al_at(p1, 11n))))(),
          xanVerifyOptEquivDefuns(tail(ds1), tail(ds2), p1, p2, al_wrap((rwCnt + 1n)), al_wrap((vcAcc + head(eqr))), al_wrap((certAcc + tail(eqr))))
        );
      }
    }
  }
}

/** Verify all defuns and laws in a prepared program AST so all callees are proven total and contract-sound. */
export function xanVerifyPreparedProg(p: unknown): unknown {
  const smap = al_at(p, 0n);
  const dmap = al_at(p, 1n);
  const vmap = al_at(p, 2n);
  const defuns = al_at(p, 3n);
  const fnmap = al_at(p, 4n);
  const laws = al_at(p, 5n);
  const tsigs = al_at(p, 6n);
  const cg = al_at(p, 7n);
  const sopmap = al_at(p, 8n);
  const tmap = al_at(p, 10n);
  const normAmap = al_at(p, 11n);
  return xanLetOk(
    (vdr(
      xanVerifyAllDefuns(
        defuns,
        smap,
        dmap,
        vmap,
        fnmap,
        tsigs,
        cg,
        sopmap,
        al_at(p, 9n),
        tmap,
        normAmap,
        0n,
        0n,
        0n
      )
    ))(),
    xanVerifyAllLaws(laws, smap, dmap, vmap, fnmap, tsigs, cg, sopmap, tmap, normAmap, 0n, 0n, 0n)
  );
}

/** Master --equiv-orig driver: verify both original and optimized programs and certify equivalence of every rewrite. */
export function xanVerifyOptEquiv(origSrc: string, optSrc: string): XanRespair {
  return xanLetOk(
    pr1(xanParseLisp(origSrc))(
      pr2(xanParseLisp(optSrc)),
      p1r(xanPrepareForms(xanT18cEraseForms(pr1, null))),
      p2r(xanPrepareForms(xanT18cEraseForms(pr2, null)))
    ),
    (() => {
      const p1 = p1r;
      const p2 = p2r;
      const ds1 = al_at(p1, 3n);
      const ds2 = al_at(p2, 3n);
      if ((!(al_equal(al_at(p1, 0n), al_at(p2, 0n))))) {
        return cons(null, "Equivalence failed: struct definitions differ between original and optimized");
      } else if ((!(al_equal(al_at(p1, 1n), al_at(p2, 1n))))) {
        return cons(null, "Equivalence failed: data definitions differ between original and optimized");
      } else if ((!(al_equal(al_at(p1, 5n), al_at(p2, 5n))))) {
        return cons(null, "Equivalence failed: law definitions differ between original and optimized");
      } else if ((!(al_equal(al_at(p1, 10n), al_at(p2, 10n)) && al_equal(al_at(p1, 11n), al_at(p2, 11n))))) {
        return cons(null, "Equivalence failed: type alias definitions differ between original and optimized");
      } else if ((!(xanProperListLen(ds1) === xanProperListLen(ds2)))) {
        return cons(null, "Equivalence failed: defun count differs between original and optimized");
      } else {
        return xanLetOk(
          vp1(xanVerifyPreparedProg(p1))(
            vp2(xanVerifyPreparedProg(p2)),
            v(xanVerifyOptEquivDefuns(ds1, ds2, p1, p2, 0n, 0n, 0n))
          ),
          cons(true, [xanProperListLen(ds1), al_at(v, 0n), al_at(v, 1n), al_at(v, 2n)])
        );
      }
    })()
  );
}

/**
 * Prove every good (orig . opt) equivalence pair and reject every bad one: nil when all hold, else the first
 * failure, "<tag><n> failed: <reason>" for the n-th good pair or bad-msg for an accepted bad pair.
 */
// local
function xanStEquivSuiteFail(good: readonly unknown[], bad: readonly unknown[], tag: string, badMsg: string, n: bigint): unknown {
  if (pairp(good)) {
    const r = xanVerifyOptEquiv(head(head(good)), tail(head(good)));
    if (al_truthy(head(r))) {
      return xanStEquivSuiteFail(tail(good), bad, tag, badMsg, al_wrap((n + 1n)));
    } else {
      return (tag + al_str(n) + " failed: " + al_str(tail(r)));
    }
  } else if ((bad === null)) {
    return null;
  } else if (al_truthy(head(xanVerifyOptEquiv(head(head(bad)), tail(head(bad)))))) {
    return badMsg;
  } else {
    return xanStEquivSuiteFail(null, tail(bad), tag, badMsg, n);
  }
}

/** Summarize an equivalence suite's passing counts as " equiv_valid=G/G equiv_bad_rejected=B/B". */
// local
function xanStEquivCounts(good: readonly unknown[], bad: readonly unknown[]): string {
  const g = al_str(xanProperListLen(good));
  const b = al_str(xanProperListLen(bad));
  return (" equiv_valid=" + g + "/" + g + " equiv_bad_rejected=" + b + "/" + b);
}

/** Summarize a passing positive suite's verifier counts as "defuns=D specs=S vcs=V". */
// local
function xanStVstats(v: unknown): string {
  return ("defuns=" + al_str(al_at(v, 0n)) + " specs=" + al_str(al_at(v, 1n)) + " vcs=" + al_str(al_at(v, 3n)));
}

/** Summarize an all-rejected negative suite as "rejected=N/M". */
// local
function xanStRejCount(badR: unknown, srcs: XanStrlist): string {
  return ("rejected=" + al_str(tail(badR)) + "/" + al_str(xanProperListLen(srcs)));
}

/** Print a [PASS]/[FAIL] self-test result line and return its boolean outcome. */
/** @caps !io */
export function xanStReport(name: unknown, pass: unknown, detail: unknown): unknown {
  print(((al_truthy(pass) ? "[PASS] " : "[FAIL] ") + name + " -- " + detail));
  return pass;
}

/** Assert that every adversarial source program in a list is rejected by xan-verify-source. */
export function xanStAllRejected(srcs: XanStrlist, idx: bigint): XanRespair {
  if ((srcs === null)) {
    return cons(true, idx);
  } else {
    const r = xanVerifySource(head(srcs));
    if ((head(r) === null)) {
      return xanStAllRejected(tail(srcs), al_wrap((idx + 1n)));
    } else {
      return cons(null, ("case #" + al_str(idx) + " unexpectedly PASSED: " + head(srcs)));
    }
  }
}

/** Assert that the direct CG candidate shares the kernel's exact arithmetic and indexing. */
// local
function xanStDirectCg(): boolean {
  const big = 1152921504606846976n;
  const h1 = cons(big, [cons(0n, 1n), cons(1n, -2n)]);
  const h2 = cons((1n - big), [cons(0n, -1n), cons(1n, 2n)]);
  const zeroSum = cons((0n - big), tail(h2));
  const hyps = [h1, xanLinConst(0n), h2];
  const cert = xanSQuickCg(hyps);
  return (
    (!(cert === null))
      ? (
        al_truthy(xanKCheckRefutation(hyps, null, null, new Map(), cert, 0n))
          ? (
            (xanSQuickCg([h1, zeroSum]) === null)
              ? (
                (!(al_truthy(xanKCheckRefutation([h1, xanLinConst(0n), zeroSum], null, null, new Map(), cert, 0n))))
                  ? xanKCheckRefutation([xanLinConst(big)], null, null, new Map(), xanSQuickCg([xanLinConst(big)]), 0n)
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
}

/** Reference direction dedup with exact structural map keys: the specification `xan-s-dedup-active` must match. */
// local
function xanStRefDedup(act: readonly unknown[], best: unknown, keyOrder: readonly unknown[]): unknown {
  if ((act === null)) {
    return cons(
      null,
      xanListMap(
        ((k) => {
          return (best.get(k) ?? null);
        }),
        reverse(keyOrder)
      )
    );
  } else {
    const item = head(act);
    const lin = tail(item);
    const key = tail(lin);
    const opp = (best.get(xanLinNegCoeffs(key, null)) ?? null);
    if (((!(opp === null)) && ((head(lin) + head(tail(opp))) > 0n))) {
      return cons(cons(item, opp), null);
    } else {
      const prev = (best.get(key) ?? null);
      if ((prev === null)) {
        return xanStRefDedup(tail(act), mapPut(best, key, item), cons(key, keyOrder));
      } else if ((head(lin) > head(tail(prev)))) {
        return xanStRefDedup(tail(act), mapPut(best, key, item), keyOrder);
      } else {
        return xanStRefDedup(tail(act), best, keyOrder);
      }
    }
  }
}

/** Reference equality-pair search with exact structural map keys: the specification `xan-s-find-eq-pairs` must match. */
// local
function xanStRefEqPairs(act: readonly unknown[], tbl: unknown, eqs: readonly unknown[]): readonly unknown[] {
  if ((act === null)) {
    return eqs;
  } else {
    const it = head(act);
    const lin = tail(it);
    const hit = (tbl.get(xanLinNegCoeffs(tail(lin), null)) ?? null);
    if (((!(hit === null)) && ((head(lin) + head(tail(hit))) === 0n))) {
      return xanStRefEqPairs(tail(act), tbl, cons(cons(it, hit), eqs));
    } else {
      return xanStRefEqPairs(tail(act), mapPut(tbl, tail(lin), it), eqs);
    }
  }
}

/** Next state of the self-test's deterministic linear congruential generator (31-bit). */
// local
function xanStLcg(x: bigint): bigint {
  return (al_wrap((al_wrap((x * 1103515245n)) + 12345n)) & 2147483647n);
}

/** Pseudo-random nonzero coefficient: mostly small, sometimes 2^62 (forcing the structural fallback path). */
// local
function xanStRandCoeff(x: bigint): unknown {
  const k = al_mod((x >> 8n), 9n);
  if ((k === 0n)) {
    if (((x & 1n) === 0n)) {
      return 4611686018427387904n;
    } else {
      return -4611686018427387904n;
    }
  } else if ((k < 5n)) {
    return al_wrap((k - 5n));
  } else {
    return al_wrap((k - 4n));
  }
}

/** Pseudo-random canonical coefficient vector over term IDs 0..4 (ascending, nonzero), never empty. */
// local
function xanStRandCs(x: bigint, v: bigint, acc: readonly unknown[]): readonly unknown[] {
  if ((v > 4n)) {
    if ((acc === null)) {
      return [cons(2n, 1n)];
    } else {
      return reverse(acc);
    }
  } else if ((((x >> (al_wrap((v + 3n)) & 63n)) & 1n) === 1n)) {
    return xanStRandCs(xanStLcg(x), al_wrap((v + 1n)), cons(cons(v, xanStRandCoeff(xanStLcg(x))), acc));
  } else {
    return xanStRandCs(x, al_wrap((v + 1n)), acc);
  }
}

/** Pseudo-random active rows (idx . (c0 . cs)) dense in repeated and opposite directions. */
// local
function xanStRandRows(x: bigint, i: bigint, n: bigint, acc: readonly unknown[]): readonly unknown[] {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    const x1 = xanStLcg(x);
    return xanStRandRows(xanStLcg(x1), al_wrap((i + 1n)), n, cons(cons(i, cons(al_wrap((al_mod((x1 >> 5n), 7n) - 3n)), xanStRandCs(x1, 0n, null))), acc));
  }
}

/** Compare the table-based dedup and equality search against the structural references on many random batches. */
// local
function xanStDedupMatchesRef(seed: bigint, k: bigint): boolean {
  if ((k <= 0n)) {
    return true;
  } else {
    const rows = xanStRandRows(seed, 0n, al_wrap((1n + al_mod(seed, 100n))), null);
    const mixes = xanSMakeMixes(al_mod(seed, 6n));
    const d = xanSDedupActive(rows, mixes);
    const ref = xanStRefDedup(rows, new Map(), null);
    if ((al_equal(d, ref) &&
      al_equal(xanSFindEqPairs(rows, mixes), xanStRefEqPairs(rows, new Map(), null)) &&
      ((!(head(d) === null)) ||
        al_equal(xanSFindEqPairs(tail(d), mixes), xanStRefEqPairs(tail(d), new Map(), null))))) {
      return xanStDedupMatchesRef(xanStLcg(al_wrap((seed + k))), al_wrap((k - 1n)));
    } else {
      return null;
    }
  }
}

/**
 * Exercise the solver's direction hashing, exact structural fallback, open-addressing dedup against a structural
 * reference, normalization watermark, and first-contradiction bank indexing.
 */
// local
function xanStSolverKeys(): boolean {
  const vmax = xanFxMax();
  const unit = tail(xanLinVar(vmax));
  const nonunit = [cons(0n, 1152921504606846976n)];
  const mixed = [cons(0n, -1n), cons(1n, 1n)];
  const same = [cons(0n, -1n), cons(1n, -1n)];
  const edge = [cons(7n, -1099511627775n), cons(1099511627775n, 1n)];
  const wide = [cons(7n, -1n), cons(1099511627776n, 1n)];
  const hyps = [xanLinVar(0n), xanLinConst(7n), xanLinConst(8n)];
  const mx = xanSMakeMixes(3n);
  const first = xanSLoadHyps(hyps, 0n, mx, null);
  const large = 1152921504606846977n;
  const pos = cons(0n, cons(large, mixed));
  const neg = cons(1n, cons((0n - large), xanLinNegCoeffs(mixed, null)));
  const loose = cons(1n, cons((-1n - large), tail(tail(neg))));
  const hm = xanSCsHash(mixed, mx, 0n);
  const bp = cons(2n, cons(0n, nonunit));
  const bq = cons(3n, cons(1n, xanLinNegCoeffs(nonunit, null)));
  const ra = cons(4n, cons(-5n, mixed));
  const rb = cons(5n, cons(-6n, same));
  const rc = cons(6n, cons(-1n, mixed));
  const rn = cons(7n, cons(6n, xanLinNegCoeffs(mixed, null)));
  const row = cons(0n, cons(1n, [cons(0n, 2n), cons(1n, 2n)]));
  const n0 = xanSGcdNormLoop([row], new Map(), 1n, null, null, 0n);
  const n1 = xanSGcdNormLoop([row], new Map(), 1n, null, null, 1n);
  return (
    al_equal(xanSFindEqPairs([pos, neg], mx), [cons(neg, pos)])
      ? (
        (xanSFindEqPairs([pos, loose], mx) === null)
          ? (
            (xanSCsHash(unit, mx, 0n) === null)
              ? (
                (xanSCsHash(nonunit, mx, 0n) === null)
                  ? (
                    (xanSCsHash(wide, mx, 0n) === null)
                      ? (
                        numberp(xanSCsHash(edge, mx, 0n))
                          ? (
                            numberp(hm)
                              ? (
                                al_eq(xanSCsHash(xanLinNegCoeffs(mixed, null), mx, 0n), al_wrap((0n - hm)))
                                  ? (
                                    al_eq(xanSCsHash(mixed, xanSMakeMixes(0n), 0n), hm)
                                      ? (
                                        (!(al_eq(xanSCsHash(same, mx, 0n), hm)))
                                          ? (
                                            al_truthy(xanSCsNegP(mixed, xanLinNegCoeffs(mixed, null)))
                                              ? (
                                                (!(al_truthy(xanSCsNegP(mixed, same))))
                                                  ? (
                                                    (!(al_truthy(xanSCsEqP(mixed, [cons(0n, -1n)]))))
                                                      ? (
                                                        al_eq(xanSTableSize(4n, 8n), 8n)
                                                          ? (
                                                            al_eq(xanSTableSize(5n, 8n), 16n)
                                                              ? (
                                                                al_equal(xanSDedupActive(null, mx), cons(null, null))
                                                                  ? (
                                                                    al_equal(xanSDedupActive([bp, bq], mx), cons(cons(bq, bp), null))
                                                                      ? (
                                                                        al_equal(xanSDedupActive([ra, rb, rc], mx), cons(null, [rc, rb]))
                                                                          ? (
                                                                            al_equal(xanSDedupActive([ra, rn], mx), cons(cons(rn, ra), null))
                                                                              ? (
                                                                                al_eq(xanSCountSignsFused(
                                                                                  [ra, rb, cons(8n, cons(0n, [cons(9n, 1n)])), cons(9n, cons(0n, [cons(9n, -1n)]))],
                                                                                  null,
                                                                                  new Array(al_idx(3n)).fill(0n),
                                                                                  new Map(),
                                                                                  null
                                                                                ), 0n)
                                                                                  ? (
                                                                                    al_eq(xanSCountSignsFused(
                                                                                      [
                                                                                        cons(8n, cons(0n, [cons(1n, 1n), cons(9n, 1n)])),
                                                                                        cons(9n, cons(0n, [cons(1n, -1n), cons(9n, 1n)]))
                                                                                      ],
                                                                                      null,
                                                                                      new Array(al_idx(3n)).fill(0n),
                                                                                      new Map(),
                                                                                      null
                                                                                    ), 9n)
                                                                                      ? (
                                                                                        al_truthy(xanStDedupMatchesRef(12345n, 64n))
                                                                                          ? (
                                                                                            al_equal(al_at(n0, 3n), [[sym("div"), 0n, 2n]])
                                                                                              ? (
                                                                                                al_equal(al_at(n0, 4n), [cons(1n, cons(1n, [cons(0n, 1n), cons(1n, 1n)]))])
                                                                                                  ? (
                                                                                                    al_eq(al_at(n1, 2n), 1n)
                                                                                                      ? (
                                                                                                        al_equal(al_at(n1, 4n), [row])
                                                                                                          ? (
                                                                                                            al_eq(head(first), 1n)
                                                                                                              ? (
                                                                                                                al_truthy(xanKCheckRefutation(hyps, null, null, new Map(), [sym("cg"), null, head(first)], 0n))
                                                                                                                  ? xanStDirectCg()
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
              )
              : null
          )
          : null
      )
      : null
  );
}

/** Test 1: Independent Kernel Forgery Rejection (direct attacks on xan-k-check-*) */
/** @caps !io */
export function xanStKernelForgeries(): unknown {
  const terms0 = mapPut(mapPut(mapPut(new Map(), 0n, [sym("var"), "x", sym("int")]), 1n, [sym("var"), "y", sym("int")]), 2n, [sym("mul"), 0n, 1n]);
  const terms1 = mapPut(mapPut(mapPut(mapPut(terms0, 3n, [sym("var"), "v", sym("i64vec")]), 4n, [sym("app"), sym("vlen"), [3n], sym("int")]), 5n, [sym("app"), cons(sym("vset"), sym("i64vec")), [3n, 0n, 1n], sym("i64vec")]), 6n, [sym("app"), cons(sym("vref"), sym("i64vec")), [5n, 0n], sym("int")]);
  const h0 = xanLinVarC(0n, -1n);
  const h1 = xanLinVarC(1n, -1n);
  const h2 = xanLinAdd(xanLinVar(0n), xanLinConst(-10n));
  const hyps = [h0, h1, h2];
  const terms2 = mapPut(mapPut(mapPut(mapPut(terms1, 7n, [sym("var"), "f", sym("float")]), 8n, [sym("var"), "fv", sym("f32vec")]), 9n, [sym("app"), cons(sym("vset"), sym("f32vec")), [8n, 0n, 7n], sym("f32vec")]), 10n, [sym("app"), cons(sym("vref"), sym("f32vec")), [9n, 0n], sym("float")]);
  const forged = [
    xanKCheckRefutation(
      hyps,
      null,
      null,
      terms1,
      [sym("cg"), [[sym("comb"), [cons(0n, -1n), cons(2n, -1n)]]], 3n],
      0n
    ),
    xanKCheckRefutation(hyps, null, null, terms1, [sym("cg"), [[sym("comb"), [cons(0n, 0n)]]], 3n], 0n),
    xanKCheckRefutation(hyps, null, null, terms1, [sym("cg"), [[sym("comb"), [cons(99n, 1n)]]], 3n], 0n),
    xanKCheckRefutation(hyps, null, null, terms1, [sym("cg"), [[sym("div"), 0n, 2n]], 3n], 0n),
    xanKCheckRefutation(hyps, null, null, terms1, [sym("cg"), [[sym("div"), 0n, 0n]], 3n], 0n),
    xanKCheckRefutation(hyps, null, null, terms1, [sym("cg"), [[sym("div"), 0n, -1n]], 3n], 0n),
    xanKCheckRefutation(hyps, null, null, terms1, [sym("cg"), null, 0n], 0n),
    xanKCheckRefutation(hyps, null, null, terms1, [sym("cg"), [[sym("mccormick"), 0n, 0n, 1n]], 3n], 0n),
    xanKCheckRefutation(hyps, null, null, terms1, [sym("cg"), [[sym("mul-sq"), 2n]], 3n], 0n),
    xanKCheckRefutation(
      hyps,
      null,
      null,
      terms1,
      [sym("split"), xanLinVar(3n), 0n, [sym("cg"), null, 0n], [sym("cg"), null, 0n]],
      0n
    ),
    xanKCheckRefutation(
      hyps,
      [cons(0n, 1n)],
      null,
      terms1,
      [sym("teq-contra"), 0n, 1n, [sym("hyp")]],
      0n
    ),
    xanKCheckTeq(
      hyps,
      null,
      terms1,
      [sym("vec-ref-set-same"), [sym("refl"), 0n], 4n, [sym("cg"), null, 0n], [sym("cg"), null, 0n]],
      6n,
      1n,
      0n
    ),
    xanKCheckPolyLaw(
      [sym("x"), sym("y")],
      [sym("+"), [sym("*"), sym("x"), sym("y")], 1n],
      [sym("+"), [sym("*"), sym("x"), sym("y")], 2n]
    ),
    xanKCheckPolyLaw([true], true, true),
    xanKCheckPolyLaw([sym("x"), sym("x")], sym("x"), sym("x")),
    xanKCheckPolyLaw([sym("x")], [sym("let"), [[sym("+"), 99n]], [sym("+"), 1n, 2n]], 3n),
    xanKCheckRefutation(hyps, null, null, terms1, [sym("cg"), null, 100000000000000000000n], 0n),
    xanKCheckRefutation(hyps, null, null, terms1, [sym("cg"), cons([sym("div"), 0n, 2n], 99n), 0n], 0n),
    xanKCheckTeq(
      hyps,
      null,
      terms2,
      [sym("eq-from-lin"), [sym("cg"), null, 0n], [sym("cg"), null, 0n]],
      0n,
      7n,
      0n
    ),
    xanKCheckTeq(
      hyps,
      null,
      terms2,
      [
        sym("vec-ref-set-same"),
        [sym("refl"), 0n],
        4n,
        [sym("cg"), [[sym("comb"), [cons(0n, 1n)]]], 3n],
        [sym("cg"), [[sym("comb"), [cons(0n, 1n)]]], 3n]
      ],
      10n,
      7n,
      0n
    ),
    xanKCheckRefutation(
      null,
      null,
      [cons(0n, 1n)],
      terms1,
      [sym("teq-contra"), 100000000000000000000n, 1n, [sym("refl"), 1n]],
      0n
    ),
    al_bool((!(xanLinCoeff([cons(0n, 1n)], 100000000000000000000n) === 0n))),
    al_bool((xanLinMergeCoeffs([cons(0n, 1n)], [cons(100000000000000000000n, 1n)], null) === null))
  ];
  const hOdd1 = xanLinAdd(xanLinVarC(0n, 2n), xanLinConst(-1n));
  const hOdd2 = xanLinAdd(xanLinVarC(0n, -2n), xanLinConst(1n));
  const validCg = xanKCheckRefutation(
    [hOdd1, hOdd2],
    null,
    null,
    terms1,
    [
      sym("cg"),
      [[sym("div"), 0n, 2n], [sym("div"), 1n, 2n], [sym("comb"), [cons(2n, 1n), cons(3n, 1n)]]],
      4n
    ],
    0n
  );
  const validD3 = xanKCheckPolyLaw(
    [sym("x"), sym("y")],
    [sym("*"), sym("y"), [sym("+"), sym("x"), [sym("*"), sym("x"), sym("x")]]],
    [sym("*"), [sym("+"), sym("x"), [sym("*"), sym("x"), sym("x")]], sym("y")]
  );
  const allRej = (
    al_truthy(xanListAllP(
      ((r) => {
        return al_bool((r === null));
      }),
      forged
    ))
      ? (al_truthy(validCg) ? (al_truthy(validD3) ? xanStSolverKeys() : null) : null)
      : null
  );
  return xanStReport("kernel-forgeries-rejected", allRej, (
    al_truthy(allRej)
      ? ("rejected=" + al_str(xanProperListLen(forged)) + "/" + al_str(xanProperListLen(forged)) + " valid_cg=t valid_deg3=t")
      : "a forged certificate was accepted or valid proof failed"
  ));
}

/** Test 2: Contracts (clamp, abs, max2, half-nonneg, plet, vectors, lists, fdiv-neg, fxshl) */
/** @caps !io */
export function xanStContracts(): unknown {
  const src = ("(def clamp ((x i64) (lo i64) (hi i64)) -> i64\n" + "  (requires (<= lo hi))\n" + "  (ensures (and (>= result lo) (<= result hi)))\n" + "  (if (< x lo) lo (if (> x hi) hi x)))\n" + "(def abs-val ((x i64)) -> i64\n" + "  (requires (> x -1152921504606846976))\n" + "  (ensures (>= result 0))\n" + "  (if (< x 0) (- 0 x) x))\n" + "(def max2 ((a i64) (b i64)) -> i64\n" + "  (ensures (and (>= result a) (>= result b)))\n" + "  (if (>= a b) a b))\n" + "(def half-nonneg ((n i64)) -> i64\n" + "  (requires (>= n 0))\n" + "  (ensures (>= result 0))\n" + "  (/ n 2))\n" + "(def div-neg-const () -> i64\n" + "  (ensures (and (= result -4) (= (mod 7 -2) -1)))\n" + "  (/ 7 -2))\n" + "(def plet-contract ((x i64)) -> i64\n" + "  (requires (< x 1152921504606846975))\n" + "  (ensures (= result (let ((x 1) (y x)) (+ x y))))\n" + "  (let ((x 1) (y x)) (+ x y)))\n" + "(def sum-empty ((v i64-vec)) -> i64\n" + "  (requires (= (i64-vec-len v) 0))\n" + "  (ensures (= result 0))\n" + "  (i64-vec-sum v))\n" + "(def u8-sum-ok ((v u8-vec)) -> i64\n" + "  (ensures (>= result 0))\n" + "  (u8-vec-sum v))\n" + "(def fxshl-ok ((x i64)) -> i64\n" + "  (requires (and (>= x -1000) (<= x 1000)))\n" + "  (ensures (= result (* x 4)))\n" + "  (fxshl x 2))\n" + "(def make-len ((n i64)) -> i64\n" + "  (requires (and (>= n 0) (<= n 33554432)))\n" + "  (ensures (= result n))\n" + "  (i64-vec-len (i64-vec-make n 7)))\n" + "(def wide-vec-len () -> i64\n" + "  (ensures (= result 1))\n" + "  (i64-vec-len (i64-vec-set (i64-vec-make 1 9223372036854775807) 0 -9223372036854775808)))\n" + "(def set-len ((v i64-vec) (i i64) (x i64)) -> i64\n" + "  (requires (and (>= i 0) (< i (i64-vec-len v)) (>= x -1000) (<= x 1000)))\n" + "  (ensures (= result (i64-vec-len v)))\n" + "  (i64-vec-len (i64-vec-set v i x)))\n" + "(def ref-set-same ((v i64-vec) (x i64)) -> i64\n" + "  (requires (and (> (i64-vec-len v) 0) (>= x -1000) (<= x 1000)))\n" + "  (ensures (= result x))\n" + "  (i64-vec-ref (i64-vec-set v 0 x) 0))\n" + "(def list-nonneg ((xs (list i64))) -> i64\n" + "  (ensures (>= result 0))\n" + "  (length xs))\n" + "(def list-empty-len ((xs (list i64))) -> i64\n" + "  (requires (null xs))\n" + "  (ensures (= result 0))\n" + "  (len xs))\n" + "(def safe-div-mod ((a i64) (d i64)) -> i64\n" + "  (requires (> d 0))\n" + "  (ensures (and (>= result 0) (< result d)))\n" + "  (mod a d))\n" + "(def thread-arith ((x i64)) -> i64\n" + "  (requires (and (>= x 0) (<= x 1000)))\n" + "  (ensures (= result (+ (* x 2) 2)))\n" + "  (->> x (+ 1) (* 2)))\n" + "(def thread-hygiene ((__th_1 i64)) -> i64\n" + "  (requires (and (>= __th_1 0) (<= __th_1 1000)))\n" + "  (ensures (= result (+ __th_1 3)))\n" + "  (->> __th_1 (+ 1) (+ 2)))\n" + "(def thread-inline-ref ((x i64 (and (->> x (<= 0)) (<= x 1000)))) -> (i64 (->> result (<= 2)))\n" + "  (->> x (+ 2)))\n" + "(def vec-lit-let () -> i64 (ensures (= result 1)) (let ((v #(1 2))) 1))\n" + "(def vec-lit-len () -> i64 (ensures (= result 2)) (len #(1 2)))\n" + "(def vec-lit-form-len () -> i64 (ensures (= result 2)) (len (__xa_vec_lit 1 \"a\")))\n" + "(def vec-lit-empty-len () -> i64 (ensures (= result 0)) (length #()))\n");
  const r = xanVerifySource(src);
  return xanStReport("contracts-lia-vec-div", head(r), (
    al_truthy(head(r))
      ? (xanStVstats(tail(r)) + " kernel_certs=" + al_str(al_at(tail(r), 4n)))
      : tail(r)
  ));
}

/** Test 3: ADTs, Structural Induction, Recursive Decreases, Non-Linear McCormick & Lex Decreases */
/** @caps !io */
export function xanStRecAdt(): unknown {
  const src = ("(data Expr (Lit (n i64)) (Add (a Expr) (b Expr)))\n" + "(def eval-expr ((e Expr)) -> i64\n" + "  (ensures (and (>= result -1000000) (<= result 1000000)))\n" + "  (match e\n" + "    ((Lit n) (if (< n -1000000) -1000000 (if (> n 1000000) 1000000 n)))\n" + "    ((Add a b) (let ((s (+ (eval-expr a) (eval-expr b))))\n" + "                 (if (< s -1000000) -1000000 (if (> s 1000000) 1000000 s))))))\n" + "(def size-expr ((e Expr)) -> i64\n" + "  (ensures (and (>= result 1) (<= result 1000000)))\n" + "  (match e\n" + "    ((Lit _) 1)\n" + "    ((Add a b) (let ((s (+ 1 (+ (size-expr a) (size-expr b)))))\n" + "                 (if (> s 1000000) 1000000 s)))))\n" + "(def is-lit ((e Expr)) -> i64\n" + "  (match e ((Lit _) 1) (t 0)))\n" + "(def is-add ((e Expr)) -> i64\n" + "  (match e ((Add _ _) 1) (else 0)))\n" + "(def sum-to ((n i64)) -> i64\n" + "  (requires (and (>= n 0) (<= n 1000000)))\n" + "  (decreases n)\n" + "  (ensures (and (>= result 0) (<= result (* n 1000000))))\n" + "  (if (= n 0) 0 (+ n (sum-to (- n 1)))))\n" + "(def double-down ((n i64)) -> i64\n" + "  (requires (and (>= n 0) (<= n 1000000000)))\n" + "  (decreases n)\n" + "  (ensures (= result (* 2 n)))\n" + "  (if (<= n 0) 0 (+ 2 (double-down (- n 1)))))\n" + "(def fact ((n i64)) -> i64\n" + "  (requires (and (>= n 0) (<= n 20)))\n" + "  (decreases n)\n" + "  (ensures (and (>= result 1) (<= result 1000000000)))\n" + "  (if (<= n 0) 1 (let ((p (* n (fact (- n 1))))) (if (> p 1000000000) 1000000000 p))))\n" + "(def lex-down ((m i64) (n i64)) -> i64\n" + "  (requires (and (>= m 0) (>= n 0)))\n" + "  (decreases m n)\n" + "  (ensures (>= result 0))\n" + "  (if (= m 0)\n" + "    (if (= n 0) 0 (lex-down 0 (- n 1)))\n" + "    (if (= n 0) (lex-down (- m 1) 5) (lex-down m (- n 1)))))\n" + "(def sq-nonneg ((x i64)) -> i64\n" + "  (requires (and (>= x -100000000) (<= x 100000000)))\n" + "  (ensures (>= result 0))\n" + "  (* x x))\n" + "(data Nat (Z) (S (n Nat)))\n" + "(def nat-lex ((a Nat) (b Nat)) -> i64\n" + "  (ensures (and (>= result 0) (<= result 1000000)))\n" + "  (match a\n" + "    (Z (match b (Z 0) ((S b1) (let ((r (+ 1 (nat-lex (Z) b1)))) (if (> r 1000000) 1000000 r)))))\n" + "    ((S a1) (let ((r (+ 1 (nat-lex a1 (S b))))) (if (> r 1000000) 1000000 r)))))\n" + "(def nl-rsum14 ((v1 i64) (v2 i64) (v3 i64) (v4 i64) (v5 i64) (v6 i64) (v7 i64)\n" + "                (v8 i64) (v9 i64) (v10 i64) (v11 i64) (v12 i64) (v13 i64) (v14 i64)) -> i64\n" + "  (requires (and (>= v1 0) (>= v2 0) (>= v3 0) (>= v4 0) (>= v5 0) (>= v6 0) (>= v7 0)\n" + "                 (>= v8 0) (>= v9 0) (>= v10 0) (>= v11 0) (>= v12 0) (>= v13 0) (>= v14 0)\n" + "                 (<= (+ v1 (+ v2 (+ v3 (+ v4 (+ v5 (+ v6 (+ v7 (+ v8 (+ v9 (+ v10 (+ v11 (+ v12 (+ v13 v14))))))))))))) 5)))\n" + "  (ensures (<= (* v1 v2) 25))\n" + "  (* v1 v2))\n");
  const r = xanVerifySource(src);
  const badRecs = [
    "(def buggy-rec ((n i64)) -> i64 (requires (>= n 0)) (decreases n) (ensures (>= result 0)) (if (= n 0) 0 (+ n (buggy-rec (- n 2)))))",
    "(def no-dec ((n i64)) -> i64 (requires (>= n 0)) (ensures (>= result 0)) (if (= n 0) 0 (no-dec (- n 1))))",
    "(def bad-lex ((m i64) (n i64)) -> i64 (requires (and (>= m 0) (>= n 0))) (decreases m n) (ensures (>= result 0)) (if (= m 0) 0 (bad-lex m (+ n 1))))",
    "(def mut-a ((n i64)) -> i64 (requires (>= n 0)) (ensures (>= result 0)) (if (= n 0) 0 (mut-b (- n 1)))) (def mut-b ((n i64)) -> i64 (requires (>= n 0)) (ensures (>= result 0)) (if (= n 0) 0 (mut-a (- n 1))))",
    "(def mut-nc-a ((n i64)) -> i64 (mut-nc-b n)) (def mut-nc-b ((n i64)) -> i64 (mut-nc-a n))",
    "(data PN (PZ) (PS (n PN))) (def ping-pong ((a PN) (b PN)) -> i64 (ensures (= result 0)) (match a ((PS a1) (ping-pong a1 (PS b))) (PZ (match b ((PS b1) (ping-pong (PS a) b1)) (PZ 0)))))",
    "(def lex-leak ((m i64) (n i64)) -> i64 (requires (and (>= m 0) (>= n 0))) (decreases m n) (ensures (= result 999)) (if (= m 0) 999 (progn (lex-leak (- m 1) 5) 0)))",
    "(def self-req ((n i64)) -> i64 (requires (= (self-req n) 999)) (decreases n) (ensures (= result 999)) (if (= n 0) 0 (self-req (- n 1))))",
    "(def self-ens ((n i64)) -> i64 (requires (>= n 0)) (decreases n) (ensures (and (>= result 0) (= (self-ens n) result))) (if (= n 0) 0 (self-ens (- n 1))))",
    "(def recf ((n i64)) -> i64 (requires (>= n 0)) (decreases n) (ensures (>= result 0)) (if (= n 0) 0 (recf (- n 1)))) (law recf (n) (recf n) 0)"
  ];
  const br = xanStAllRejected(badRecs, 0n);
  const ok = (al_truthy(head(r)) ? head(br) : null);
  return xanStReport("adt-rec-decreases-nonlinear", ok, (al_truthy(ok) ? (() => {
    const v = tail(r);
    return ("specs=" + al_str(al_at(v, 1n)) + " vcs=" + al_str(al_at(v, 3n)) + " kernel_certs=" + al_str(al_at(v, 4n)) + " bad_rec_rejected=" + al_str(tail(br)));
  })() : ((head(r) === null) ? tail(r) : tail(br))));
}

/**
 * A diamond into a singleton recursive component must keep its callers
 * acyclic. A cycle closed through a contract must still be rejected.
 */
/** @caps !io */
export function xanStCallGraph(): unknown {
  const diamond = xanVerifySource(("(def entry ((n i64)) -> i64 (requires (>= n 0)) (ensures (= result 0)) (if (= n 0) (left n) (right n)))\n" + "(def right ((n i64)) -> i64 (requires (>= n 0)) (ensures (= result 0)) (leaf n))\n" + "(def left ((n i64)) -> i64 (requires (>= n 0)) (ensures (= result 0)) (leaf n))\n" + "(def leaf ((n i64)) -> i64 (requires (>= n 0)) (decreases n) (ensures (= result 0)) (if (= n 0) 0 (leaf (- n 1))))"));
  const mutual = xanVerifySource(("(def entry ((n i64)) -> i64 (requires (= (middle n) n)) n)\n" + "(def leaf ((n i64)) -> i64 (entry n))\n" + "(def middle ((n i64)) -> i64 (leaf n))"));
  const self = xanVerifySource("(def entry ((n i64)) -> i64 (decreases n) (ensures (= (entry n) result)) n)");
  const untyped = xanVerifySource("(def first (n) (second n)) (def second (n) (first n))");
  const direct = xanVerifySource("(def direct (n) (progn (next n) (direct n))) (def next (n) (leaf n)) (def leaf (n) n)");
  const ok = (
    al_truthy(head(diamond))
      ? (
        al_equal(tail(diamond), [4n, 4n, 0n, 45n, 32n])
          ? (
            (!al_truthy(head(mutual)))
              ? (
                al_truthy(xanStrContainsP(tail(mutual), "in entry: mutually recursive typed function"))
                  ? (
                    (!al_truthy(head(self)))
                      ? (
                        al_truthy(xanStrContainsP(tail(self), "inside requires/ensures/decreases"))
                          ? (
                            (!al_truthy(head(untyped)))
                              ? (
                                al_truthy(xanStrContainsP(tail(untyped), "in first: recursive untyped pure function"))
                                  ? (
                                    (!al_truthy(head(direct)))
                                      ? xanStrContainsP(tail(direct), "in direct: recursive untyped pure function")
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
  return xanStReport("call-graph-recursion", ok, (
    al_truthy(ok)
      ? "diamond certified and typed contract cycles and untyped cycles rejected"
      : ("diamond=" + al_str(diamond) + " mutual=" + al_str(mutual) + " self=" + al_str(self) + " untyped=" + al_str(untyped) + " direct=" + al_str(direct))
  ));
}

/** Test 4: Modules, Generics, Inline Refinements, Laws, Guards, Or-Pats, Hygiene */
/** @caps !io */
export function xanStModulesLawsParity(): unknown {
  const src = ("(module math\n" + "  (export Option None Some Result Ok Err Box make-Box Box-val add-pos)\n" + "  (data (Option a) (None) (Some (val a)))\n" + "  (data (Result o e) (Ok (val o)) (Err (msg e)))\n" + "  (struct (Box a) (val a))\n" + "  (def add-pos ((a i64 (and (> a 0) (< a 1000000000))) (b i64 (and (> b 0) (< b 1000000000)))) -> (i64 (> result 0))\n" + "    (+ a b))\n" + "  (def box-id ((b (Box i64))) -> (Box i64)\n" + "    (make-Box (Box-val b)))\n" + "  (law add-zero (x) (+ x 0) x)\n" + "  (law factor-dist (a b c) (+ (* a b) (* a c)) (* a (+ b c)))\n" + "  (law sq-expand (x) (* (+ x 1) (+ x 1)) (+ (* x x) (+ (* 2 x) 1)))\n" + "  (law deg3-comm (x y) (* y (+ x (* x x))) (* (+ x (* x x)) y))\n" + "  (law let-shadow (x) (let ((x (+ x 1))) x) (+ x 1)))\n" + "(module other (verify-theorem add-zero (x) (+ x 0) x))\n" + "(module a__b\n" + "  (export SBox make-SBox SBox-x mk-sbox OptD NoneD SomeD optd-or Ddu x__y zdu Sdu__t make-Sdu__t Sdu__t-v)\n" + "  (struct SBox (x i64))\n" + "  (struct Sdu__t (v i64))\n" + "  (data OptD (NoneD) (SomeD (v i64)))\n" + "  (data Ddu (x__y (v i64)) (zdu))\n" + "  (def mk-sbox ((v i64 (> v 0))) -> (SBox (> (SBox-x result) 0)) (make-SBox v))\n" + "  (def optd-or ((o OptD) (d i64 (>= d 0))) -> (i64 (>= result 0))\n" + "    (match o (NoneD d) ((SomeD n) (if (> n 0) n 0)))))\n" + "(import a__b :only (OptD NoneD SomeD Ddu x__y zdu Sdu__t make-Sdu__t Sdu__t-v))\n" + "(def use-optd ((o OptD)) -> (i64 (>= result 0))\n" + "  (match o (NoneD 0) ((SomeD n) (if (> n -1152921504606846976) (if (>= n 0) n (- 0 n)) 0))))\n" + "(def use-dunder-var ((d Ddu)) -> i64\n" + "  (ensures (>= result 0))\n" + "  (match d ((x__y v) (if (>= v 0) v 0)) (zdu 0)))\n" + "(def use-dunder-st ((v i64 (> v 0))) -> (Sdu__t (> (Sdu__t-v result) 0)) (make-Sdu__t v))\n" + "(module m_\n" + "  (export Ts make-Ts Ts-x)\n" + "  (struct Ts (x i64)))\n" + "(import m_ :only (Ts make-Ts Ts-x))\n" + "(def use-m-us ((v i64 (> v 0))) -> (Ts (> (Ts-x result) 0)) (make-Ts v))\n" + "(def list-cons-ok () -> (list i64)\n" + "  (ensures (= (len result) 2))\n" + "  (cons 1 (cons 2 nil)))\n" + "(module app\n" + "  (import math :as m :only (add-pos))\n" + "  (export bumped bumped-th)\n" + "  (def inc1 ((x i64 (and (>= x 0) (< x 999999999)))) -> (i64 (>= result 1)) (+ x 1))\n" + "  (def bumped ((x i64 (and (> x 0) (< x 999999999)))) -> (i64 (>= result 2))\n" + "    (m/add-pos x 1))\n" + "  (def bumped-th ((x i64 (and (> x 0) (< x 999999998)))) -> (i64 (>= result 3))\n" + "    (->> x inc1 (m/add-pos 1))))\n" + "(law thread-law (x) (->> x (+ 1) (* 2)) (+ (* 2 x) 2))\n" + "(import math)\n" + "(import app :only (bumped))\n" + "(def io-logger ((msg str)) -> i64 (!io !fs-ro) (print msg) 0)\n" + "(def opt-positive-or ((o (Option i64)) (d i64 (>= d 0))) -> (i64 (>= result 0))\n" + "  (match o (None d) ((Some n) :when (> n 0) n) ((Some _) 0)))\n" + "(def score-result ((opt (Option (Result i64 str)))) -> (i64 (>= result 0))\n" + "  (match opt\n" + "    (None 0)\n" + "    ((Some (Ok n)) :when (and (> n 10) (< n 1000000)) (* n 2))\n" + "    ((Some (Ok n)) :when (> n 0) n)\n" + "    ((Some (Ok _)) 0)\n" + "    ((Some (Err _msg)) 0)))\n" + "(def nested-res ((flag bool) (x i64)) -> (Option (Result i64 str))\n" + "  (if flag (Some (Ok x)) (None)))\n" + "(def when-fallthrough ((x i64)) -> (i64 (>= result 0))\n" + "  (match x (v :when (and (> v 10) (< v 1000000)) (* v 2)) (v :when (> v 0) v) (_ 0)))\n" + "(def when-or-test ((x i64)) -> (i64 (>= result 1))\n" + "  (match x ((or 1 2) :when (> x 0) (+ x 10)) (_ 1)))\n" + "(def caller-bumped ((n i64 (and (> n 0) (< n 999999999)))) -> (i64 (>= result 2)) (bumped n))\n" + "(struct Point (x i64) (y i64))\n" + "(def pt-pos ((x i64 (> x 0))) -> (Point (> (Point-x result) 0)) (make-Point x 0))\n" + "(def raw-i64-ok () -> Point (make-Point (+ 1152921504606846975 10) 0))\n" + "(def req-only ((x i64 (> x 0))) -> i64 x)\n" + "(def list-ne ((xs list)) -> (list (not (null result))) (requires (not (null xs))) xs)\n" + "(def i32-safe-add-len ((a i32-vec) (b i32-vec)) -> i64\n" + "  (requires (= (i32-vec-len a) (i32-vec-len b)) (> (i32-vec-len a) 0))\n" + "  (ensures (= result (i32-vec-len a)))\n" + "  (i32-vec-len (i32-vec-add a b)))\n" + "(def u8-safe-find ((v u8-vec) (s i64)) -> i64\n" + "  (requires (and (>= s 0) (<= s (u8-vec-len v))))\n" + "  (ensures (and (>= result -1) (< result (u8-vec-len v))))\n" + "  (u8-vec-find v 65 s))\n" + "(def f32-safe-add-len ((a f32-vec) (b f32-vec) (k f64)) -> i64\n" + "  (requires (= (f32-vec-len a) (f32-vec-len b)))\n" + "  (ensures (= result (f32-vec-len a)))\n" + "  (f32-vec-len (f32-vec-scale (f32-vec-add a b) k)))\n" + "(def req-pos ((x i64)) -> i64 (requires (and (> x 0) (< x 1000000000))) (ensures (>= result 2)) (+ x 1))\n" + "(def use-req-let ((a i64) (b i64)) -> i64\n" + "  (requires (and (> a 0) (< a 1000000000) (> b 0) (< b 1000000000))) (ensures (>= result 4))\n" + "  (let ((p (req-pos a)) (q (req-pos b))) (+ p q)))\n" + "(def use-req-contract ((a i64)) -> i64\n" + "  (ensures (= result (if (and (> a 0) (< a 1000000000)) (req-pos a) 1)))\n" + "  (if (and (> a 0) (< a 1000000000)) (req-pos a) 1))\n" + "(def res-inc ((result i64)) -> i64 (requires (and (>= result 0) (< result 1000000000))) (ensures (>= result 1)) (+ result 1))\n" + "(def cond-else ((else bool)) -> i64 (ensures (= result (if else 1 0))) (cond (else 1) (t 0)))\n" + "(def string-identity ((s str)) -> str (ensures (equal result s)) s)\n" + "(def hy-local ((x-y i64)) -> i64 (ensures (equal result x-y)) (let ((x_y 16)) x-y))\n" + "(def hy-contract ((a-b i64)) -> i64 (ensures (let ((a_b 16)) (= result a-b))) a-b)\n" + "(def match-or ((x i64)) -> i64 (ensures (or (= result 10) (= result 0))) (match x ((or 1 2) 10) (_ 0)))\n" + "(def mb ((x i64)) -> i64 (ensures (>= result 0)) (match (< x 1) (nil 0) (t 1)))\n" + "(def bool-truthy-ok ((b bool)) -> i64 (ensures (or (= result 0) (= result 1))) (if b 1 0))\n" + "(def bool-ret-ok ((x i64)) -> bool (ensures (or (eq result t) (eq result nil))) (< x 1))\n");
  const r = xanVerifySource(src);
  return xanStReport("modules-generics-laws-parity", head(r), (
    al_truthy(head(r))
      ? (() => {
        const v = tail(r);
        return ("defuns=" + al_str(al_at(v, 0n)) + " specs=" + al_str(al_at(v, 1n)) + " laws=" + al_str(al_at(v, 2n)) + " vcs=" + al_str(al_at(v, 3n)) + " kernel_certs=" + al_str(al_at(v, 4n)));
      })()
      : tail(r)
  ));
}

/** Test 5: Pure Integer Gaps (CG cuts + Branch-and-Bound) & SAT Non-False-Pass */
/** @caps !io */
export function xanStIntGaps(): unknown {
  const okSrc = ("(def odd-eq-even ((x i64)) -> i64\n" + "  (ensures (= result 0))\n" + "  (if (= (* 2 x) 1) (/ 1 0) 0))\n" + "(def diamond-gap ((x i64) (y i64)) -> i64\n" + "  (ensures (= result 0))\n" + "  (if (and (= (+ x y) 1) (= (- x y) 0)) 999 0))\n" + "(def squeeze-int ((x i64)) -> i64\n" + "  (requires (and (>= (* 2 x) 3) (<= (* 2 x) 4)))\n" + "  (ensures (= result 2))\n" + "  x)\n");
  const badSat = [
    "(def sat-bad ((x i64) (y i64)) -> i64 (requires (and (= (+ (* 2 x) (* 3 y)) 5) (>= x 1) (>= y 1))) (ensures (= result 999)) 0)",
    "(def false-clamp ((x i64) (lo i64) (hi i64)) -> i64 (ensures (and (>= result lo) (<= result hi))) (if (< x lo) lo (if (> x hi) hi x)))",
    "(def false-law-test ((x i64)) -> i64 x) (law bad-add (x) (+ x 1) (+ x 2))",
    "(law bad-dist (a b c) (* a (+ b c)) (+ (* a b) c))",
    "(def vacuous-req ((x i64)) -> i64 (requires (and (> x 0) (< x 0))) (ensures (= result 999)) (/ 1 0))",
    "(def vacuous-gap ((x i64)) -> i64 (requires (= (* 2 x) 1)) (ensures (= result 999)) 0)"
  ];
  const r1 = xanVerifySource(okSrc);
  const r2 = xanStAllRejected(badSat, 0n);
  const pass = (al_truthy(head(r1)) ? head(r2) : null);
  return xanStReport("integer-cg-bnb-and-sat", pass, (al_truthy(pass) ? ("int_gap_specs=" + al_str(al_at(tail(r1), 1n)) + " sat_rejected=" + al_str(tail(r2))) : ((head(r1) === null) ? tail(r1) : tail(r2))));
}

/** Self-test table chunk 1/2 of xan-st-hardening reject-srcs (list items). */
// local
function xanStHardeningRejectSrcs1(): unknown {
  return [
    "(defun bad-ens (x) (ensures (= result x)) x)",
    "(def bad ((x i64)) -> i64 (ensures (= result -1)) (car (cons x 0)))",
    "(def bad-req ((x i64)) -> i64 (requires (> x 0)) (car (cons x 0)))",
    "(def bad-req-untyped (x) (requires (> x 0)) x)",
    "(def div0 ((x i64)) -> i64 (ensures (= result 0)) (/ x 0))",
    "(def mod0 ((x i64)) -> i64 (mod x 0))",
    "(def fxdiv0 ((x i64)) -> i64 (fx/ x 0))",
    "(def div-unguarded ((x i64) (y i64)) -> i64 (ensures (= result 0)) (/ x y))",
    "(def div-shadow ((x i64) (y i64)) -> i64 (requires (not (= y 0))) (ensures (= result 0)) (let ((y 0)) (/ x y)))",
    "(def bad-rec ((n i64)) -> i64 (ensures (>= result 0)) (if (<= n 0) 0 (bad-rec (- n 1))))",
    "(def bad-compare ((s str)) -> str (ensures (= result s)) s)",
    "(def bad-order ((s str)) -> str (requires (<= s s)) s)",
    "(def bad-measure ((s str)) -> str (decreases s) s)",
    "(data bad-data (cons (a i64) (b i64)))",
    "(def bad-truth (t) t)",
    "(def bad-default () (cond (else 0)))",
    "(def + ((x i64) (y i64)) -> i64 x)",
    "(def local-call (+ x) (+ x 1))",
    "(def local-let (x) (let ((+ x)) (+ x 1)))",
    "(def local-let-star (x) (let* ((+ x) (y (+ x 1))) y))",
    "(def local-match (x) (match x ((cons + y) (+ y 1)) (_ 0)))",
    "(def bad-int-t ((x i64)) -> i64 (ensures (= result 1)) (match x (0 1) (t 2)))",
    "(defun match-dup (e) (match e ((cons x x) x) (_ 0)))",
    "(def eq-big () -> bool (ensures result) (eq (+ 1152921504606846975 1) (+ 1152921504606846975 1)))",
    "(def eq-heap () (let ((p (cons 1 2))) (eq p p)))",
    "(def fx-big () -> i64 (ensures (< result 0)) (fx+ (+ 1152921504606846975 1) 0))",
    "(def fx-big-lit () -> i64 (ensures (< result 0)) (fx+ 1152921504606846976 0))",
    "(def fx-overflow ((x i64)) -> i64 (requires (= x 1152921504606846975)) (ensures (> result 0)) (fx+ x 1))",
    "(def bad-iv-set ((v i64-vec) (i i64) (x i64)) -> i64 (ensures (= result (i64-vec-len v))) (i64-vec-len (i64-vec-set v i x)))",
    "(def bad-iv-ref () -> i64 (ensures (= result 0)) (i64-vec-ref (i64-vec-make 2 7) 99))",
    "(def bad-iv-ref-u () (i64-vec-ref (i64-vec-make 2 7) 99))",
    "(def bad-iv-neg () -> i64 (ensures (= result 0)) (i64-vec-len (i64-vec-make -5 1)))",
    "(def bad-iv-big () -> i64 (ensures (= result 1)) (i64-vec-len (i64-vec-make 1 9223372036854775808)))",
    "(def bad-iv-ret ((v i64-vec)) -> i64 (requires (> (i64-vec-len v) 0)) (i64-vec-ref v 0))",
    "(def bad-iv-sum ((v i64-vec)) -> i64 (requires (= (i64-vec-len v) 1)) (i64-vec-sum v))",
    "(def bad-iv-cap ((n i64)) -> i64 (requires (>= n 0)) (ensures (= result n)) (i64-vec-len (i64-vec-make n 7)))",
    "(def bad-iv-shadow ((v i64-vec) (i i64)) -> i64 (requires (and (>= i 0) (< i (i64-vec-len v)))) (let ((i 999)) (i64-vec-ref v i)))",
    "(def bad-i32-ref ((v i32-vec)) -> i64 (ensures (= result 0)) (i32-vec-ref v 999))",
    "(def bad-i32-set ((v i32-vec) (i i64) (x i64)) -> i64 (ensures (= result (i32-vec-len v))) (i32-vec-len (i32-vec-set v i x)))",
    "(def bad-i32-add ((a i32-vec) (b i32-vec)) -> i32-vec (i32-vec-add a b))",
    "(def bad-i32-dot ((a i32-vec) (b i32-vec)) -> i64 (i32-vec-dot a b))",
    "(def bad-u8-ref ((v u8-vec)) -> i64 (ensures (= result 0)) (u8-vec-ref v 0))",
    "(def bad-u8-find ((v u8-vec)) -> i64 (ensures (= result -1)) (u8-vec-find v 65 999))",
    "(def bad-u8-byte ((v u8-vec)) -> i64 (requires (> (u8-vec-len v) 0)) (u8-vec-find v 300 0))",
    "(def bad-f32-ref ((v f32-vec)) -> f64 (f32-vec-ref v 0))",
    "(def bad-f32-add ((a f32-vec) (b f32-vec)) -> f32-vec (f32-vec-add a b))",
    "(def bad-f32-dot ((a f32-vec) (b f32-vec)) -> f64 (f32-vec-dot a b))",
    "(def bad-f32-sum ((a f32-vec)) -> f64 (f32-vec-sum a))",
    "(def bad-f32-div0 (x y) (f32-vec-make 4 (/ x y)))",
    "(def bad-bool-eq-ret ((b bool)) -> bool (ensures (or (eq result t) (eq result nil))) b)",
    "(def bad-bool-eq-t ((b bool)) -> i64 (ensures (= result 1)) (if b (if (eq b t) 1 0) 1))",
    "(def bad-bool-eq-t2 ((b bool)) -> i64 (ensures (= result 1)) (if b (if (eq b t) 1 0) 1)) (def bad-bool-eq-g ((x bool)) -> i64 (bad-bool-eq-t2 x))",
    "(struct cfg (flag bool) (n i64)) (def bad-bool-field ((c cfg)) -> i64 (ensures (= result 1)) (if (cfg-flag c) (if (eq (cfg-flag c) t) 1 0) 1))",
    "(data (Opt a) (Non) (Som (val a))) (def bad-bool-payload ((o (Opt bool))) -> i64 (ensures (= result 1)) (match o ((Non) 1) ((Som b) (if b (if (eq b t) 1 0) 1))))",
    "(def bad-bool-match ((b bool)) -> i64 (ensures (>= result 0)) (match b (nil 0) (t 1)))",
    "(def bad-bool-and-val ((a bool) (b bool)) -> bool (ensures (or (eq result t) (eq result nil))) (and a b))",
    "(def bad-bool-or-val ((a bool) (b bool)) -> bool (ensures (or (eq result t) (eq result nil))) (or a b))",
    "(def bad-guard-bool ((b bool) (x i64)) -> i64 (ensures (= result 0)) (match b (nil 0) (t :when (> x 0) 0)))",
    "(def bad-guard-bool-u (b) (match b (nil 0) (t :when (> 1 0) 1)))",
    "(data Opt2 (None2) (Some2 (v i64))) (def bad-guard-adt ((o Opt2)) -> i64 (match o (None2 0) ((Some2 n) :when (> n 0) n)))",
    "(def bad-bool-inc ((b bool)) -> i64 (match b (nil 0)))",
    "(def bad-parlet1 ((v i32-vec) (w i32-vec)) -> i64 (requires (> (i32-vec-len v) 0)) (let ((v w) (m (i32-vec-len v))) (i32-vec-ref v 0)))",
    "(def bad-parlet2 ((v i32-vec) (w i32-vec)) -> i64 (let ((m (i32-vec-len v)) (v w)) (if (< 0 m) (i32-vec-ref v 0) 0)))",
    "(def bad-parlet-alias ((v i32-vec)) -> i64 (let ((v (i32-vec-make 5 0)) (a v)) (i32-vec-ref a 0)))",
    "(data Opt3 (None3) (Some3 (v i64))) (def bad-or-t ((x Opt3)) -> i64 (match x ((or None3 t) 1)))",
    "(data Opt4 (None4) (Some4 (v i64))) (def bad-or-else ((x Opt4)) -> i64 (match x ((or None4 else) 1)))",
    "(data (NOpt a) (NNone) (NSome (v a))) (data (NRes o e) (NOk (v o)) (NErr (m e))) (def bad-nested-adt ((x (NOpt (NRes i64 str)))) -> i64 (match x (NNone 0) ((NSome (NOk n)) n)))",
    "(def bad-io-caller ((x i64)) -> i64 (eff x)) (def eff ((x i64)) -> i64 !io (print x) x)",
    "(def bad-io-ens ((x i64)) -> i64 !io (ensures (> result 0)) 1)",
    "(def bad-pure ((x i64)) -> i64 !pure x)",
    "(def bad-cap ((x i64)) -> i64 !bogus x)",
    "(def bad-bang-ty ((x !i64)) -> i64 x)",
    "(def bad-unknown-ty ((x BogusTy)) -> i64 0)",
    "(def bad-dup-let ((x i64)) -> i64 (let ((a 1) (a 2)) a))",
    "(def bad-dup-parlet ((x i64)) -> i64 (par-let ((a 1) (a 2)) a))",
    "(def bad-bare-special () if)",
    "(def eff (x) !io (print x)) (def leak-fn () eff)",
    "(def leak-bi () sys-exec)",
    "(def eff (x) !io (print x)) (def leak-par () (let ((eff 1) (y eff)) y))",
    "(def bad-u8-val ((v !u8-vec)) -> !u8-vec (requires (> (u8-vec-len v) 0)) (u8-vec-set v 0 256))",
    "(struct CycA (b CycB)) (struct CycB (a CycA))",
    "(module ../evil (defun f (x) x))",
    "(module a (export ghost) (defun x () 1))",
    "(module a (import a) (defun x () 1))",
    "(module a (import b) (defun f () 1)) (module b (import a) (defun g () 1))",
    "(module a (export x) (defun x () 1)) (module b (export x) (defun x () 2)) (module c (import a) (import b) (defun y () (x)))",
    "(module a (export f) (defun f () 1) (defun priv () 2)) (def g () (a/priv))",
    "(module a (export f) (defun f () 1)) (def g () (a/f))",
    "(def flt-eq ((x f64)) -> bool (ensures result) (equal x x))",
    "(def flt-disj () -> i64 (ensures (= result 0)) (if (equal 1.0 1.00) 999 0))",
    "(def flt-neg0 () -> i64 (ensures (= result 0)) (if (equal -0.0 0.0) 999 0))",
    "(struct FBox (x f64)) (def fbox-eq ((b FBox)) -> bool (ensures result) (equal b b))",
    "(def f32-round () -> i64 (ensures (= result 0)) (if (equal (f32-vec-ref (f32-vec-set (f32-vec-make 1 0.0) 0 16777216) 0) (f32-vec-ref (f32-vec-set (f32-vec-make 1 0.0) 0 16777217) 0)) 0 1))",
    "(def f32-bridge ((x i64)) -> i64 (requires (= x 16777217)) (ensures (= result 0)) (let ((v (f32-vec-set (f32-vec-make 1 0.0) 0 x))) (if (equal (f32-vec-ref v 0) 16777217.0) 0 1)))",
    "(def helper ((x i64)) -> i64 (ensures (= result 42)) 42) (def evil ((helper i64)) -> i64 (ensures (= result 42)) (helper 0))",
    "(def helper ((x i64)) -> i64 (+ x 1)) (law bad-shadow (helper) (helper 0) 1)",
    "(def sdiv ((x i64) (y i64)) -> i64 (requires (not (= y 0))) (/ x y)) (def evil-div () (sdiv 10 0))",
    "(def need-b ((b bool)) -> i64 (ensures (or (= result 1) (= result 2))) (match b (nil 1) (t 2))) (def evil-b () (need-b 42))",
    "(data NatT (ZT) (ST (n NatT))) (def bad-nt ((x NatT)) -> i64 (match x ((ST t) 1) (ZT 0)))",
    "(def need-il ((xs (list i64))) -> i64 (len xs)) (def pass-raw ((xs list)) -> i64 (need-il xs))",
    "(def trick-shadow (x) (let ((v (i64-vec-make 5 0))) (match x (v (i64-vec-ref v 0)))))",
    "(def trick-kind () (let ((v (u8-vec-make 5 0))) (i64-vec-ref v 0)))",
    "(def trick-fx (x) (fx* x x))",
    "(def trick-f64v () (f64-vec-axpy nil nil nil))",
    "(def trick-bind (x) (let ((v (i64-vec-make 5 0))) (bind (v) (values x) (i64-vec-ref v 0))))",
    "(def bad-vlen-arity ((v i64-vec)) -> i64 (i64-vec-len v 1))",
    "(def evil-nan ((fv f32-vec) (xs (list i64))) -> i64 (requires (> (len fv) 0)) (ensures (= result 0)) (let ((l1 (cons (f32-vec-ref fv 0) xs)) (l2 (cons (f32-vec-ref fv 0) xs))) (if (equal l1 l2) 0 1)))",
    "(def pass-raw-cons ((xs list)) -> (list i64) (cons 1 xs))"
  ];
}

/** Self-test table chunk 2/2 of xan-st-hardening reject-srcs (list items). */
// local
function xanStHardeningRejectSrcs2(): unknown {
  return [
    "(def evil-length ((v i64-vec)) -> i64 (requires (= (len v) 5)) (ensures (= result 5)) (length v))",
    "(def evil-len-oob ((v i64-vec)) -> i64 (requires (= (len v) 5)) (i64-vec-ref v (- 9 (length v))))",
    "(module a__b (export Opt None Some) (data Opt (None) (Some (v i64)))) (import a__b) (def evil ((x Opt)) -> i64 (ensures (= result 999)) (match x (None 999) ((Some v) 0)))",
    "(struct PointC (x i64)) (def PointC-x ((p PointC)) -> i64 (ensures (= result 999)) 999) (def evil () -> i64 (ensures (= result 0)) (PointC-x (make-PointC 0)))",
    "(struct PointU (x i64)) (def PointU-with-x ((p PointU) (v i64)) -> PointU (make-PointU 999)) (def evil () -> i64 (ensures (= result 5)) (PointU-x (PointU-with-x (make-PointU 0) 5)))",
    "(struct PointM (x i64)) (def make-PointM ((x i64)) -> i64 999) (def evil () -> i64 (ensures (= result 0)) (PointM-x (make-PointM 0)))",
    "(data OptC (NoneC) (SomeC (v i64))) (def SomeC ((x i64)) -> i64 (ensures (= result 999)) 999) (def evil () -> i64 (ensures (= result 5)) (match (SomeC 5) (NoneC 0) ((SomeC v) v)))",
    "(def bad-at () (at (u8-vec-make 2 7) 99))",
    "(def bad-put () (put (u8-vec-make 2 7) 0 999))",
    "(def bad-vref () (vec-ref (vec 1) 99))",
    "(law bad-trailing (x) (+ x 0) x extra)",
    "(module m (verify-theorem bad-trailing (x) (+ x 0) x extra))",
    "(module m (bidi-law bad-tail () 1 1 . extra))",
    "(module m (law nil () 1 1))",
    "(verify-theorem t () 1 1)",
    "(module m (verify-theorem bad-nil-var (nil) 1 1))",
    "(bidi-law bad-t-var (t) 1 1)",
    "(law duplicate () 1 1) (verify-theorem duplicate () 2 2)",
    "(module m (verify-theorem duplicate () 1 1) (bidi-law duplicate () 2 2))",
    "(module m (def + ((a i64) (b i64)) -> i64 0) (def f ((x i64)) -> i64 (ensures (= result (+ x 1))) (+ x 1)))",
    "(module m (export +) (def + ((a i64) (b i64)) -> i64 0)) (import m) (def f () -> i64 (+ 1 2))",
    "(module m (def - ((a i64) (b i64)) -> i64 0) (def f () -> i64 (- 5 1)))",
    "(module m (def = ((a i64) (b i64)) -> bool t) (def f () -> bool (= 1 2)))",
    "(module m (struct + (x i64)) (def f () -> i64 0))",
    "(module m (data D (+ (x i64))) (def f () -> i64 0))",
    "(def ovf-ret () -> i64 (ensures (> result 0)) (+ 1152921504606846975 1))",
    "(def ovf-abs ((x i64)) -> i64 (ensures (>= result 0)) (if (< x 0) (- 0 x) x))",
    "(def id64 ((x i64)) -> i64 x) (def ovf-arg () -> i64 (id64 (+ 1152921504606846975 1)))",
    "(data OBox (OB (v i64))) (def ovf-adt () -> OBox (OB (+ 1152921504606846975 1)))",
    "(struct RawS (a i64) (b i64)) (def ovf-raw64 () -> RawS (make-RawS (+ 9223372036854775807 1) 0))",
    "(struct RawS2 (a i64) (b i64)) (def ovf-raw-read ((p RawS2)) -> i64 (RawS2-a p))",
    "(struct (GBox a) (v a)) (def ovf-gbox () -> (GBox i64) (make-GBox (+ 1152921504606846975 1)))",
    "(def ovf-vsum ((v i64-vec)) -> i64 (i64-vec-sum v))",
    "(def ovf-idot ((a i32-vec) (b i32-vec)) -> i64 (requires (= (i32-vec-len a) (i32-vec-len b))) (i32-vec-dot a b))",
    "(def bad-fxshl-k ((x i64)) -> i64 (requires (= x 0)) (fxshl x 61))",
    "(def bad-fxshl-ovf ((x i64)) -> i64 (fxshl x 1))",
    "(data NOpt (NNone) (NSome (v i64))) (def bare-none () -> NOpt NNone)",
    "(data NOptU (NNoneU) (NSomeU (v i64))) (def bare-none-u () NNoneU)",
    "(module m (export D x__y z) (data D (x__y (v i64)) (z))) (import m) (def bad-du ((d D)) -> i64 (ensures (= result 999)) (match d ((x__y v) 0) (z 999)))",
    "(struct UPt (x i64)) (def bad-u-pt () (UPt-x 42))",
    "(data UOpt (UNone) (USome (v i64))) (def bad-u-adt () (USome-v 42))",
    "(def bad-u-get (x) (get x 'a))",
    "(def bad-u-mput (x) (map-put x 'a 1))",
    "(def bad-u-car (x) (car x))",
    "(def bad-u-cdr (x) (cdr x))",
    "(def bad-u-bind (x) (bind (a b) x a))",
    "(def bad-u-bind-arity () (bind (a b) (values 1) a))",
    "(def bad-u-match (x) (match x (0 1)))",
    "(def bad-u-arith (x) (+ x 1))",
    "(def bad-u-rec (x) (bad-u-rec x))",
    "(def bad-u-mut1 (x) (bad-u-mut2 x)) (def bad-u-mut2 (x) (bad-u-mut1 x))",
    "(def bad-pt ((x i64) y) (+ x 1))",
    "(def bad-pt2 (x) -> i64 x)",
    "(def bad-var-cmp ((x i64)) -> bool (< 1 x 10))",
    "(def bad-var-eq ((x i64) (y i64)) -> bool (= 1 x y))",
    "(def bad-f32-scale-int ((v f32-vec)) -> f32-vec (f32-vec-scale v 2))",
    "(def bad-f32-scale-int-u () (f32-vec-scale (f32-vec-make 2 0) 2))",
    "(def bad-float-lit () -> f64 1.5)",
    "(def bad-float-lit-u () 1.5)",
    "(def bad-case-dup ((x i64)) -> i64 (case x (t 1) (else 2)))",
    "(def bad-case-dup-u (x) (case x (else 1) (t 2)))",
    "(def f64 ((s str)) -> i64 (len s)) (def caller () (f64 42))",
    "(def intp ((x i64)) -> i64 (requires (> x 0)) (/ 10 x)) (def caller () (intp 0))",
    "(def f64 ((s str)) -> i64 (len s)) (def caller () (f32-vec-scale (f32-vec-make 1 0) (f64 2)))",
    "(module a (export none) (def none ((x i64)) -> i64 x)) (module b (export opt some none) (data opt (some (v i64)) none)) (import a) (import b) (def f ((x opt)) -> i64 (match x (none 0)))",
    "(def bad-u-makemap () (make-map 'a 1))",
    "(def bad-th-empty () -> i64 (->>))",
    "(def bad-th-let () -> i64 (->> 1 (let ((x 2)) x)))",
    "(def bad-th-and () -> bool (->> t (and t)))",
    "(def bad-th-lit () -> i64 (->> 1 42))",
    "(def bad-th-nil-hd () -> i64 (->> 1 (nil 2)))",
    "(def bad-th-t-hd () -> i64 (->> 1 (t 2)))",
    "(def bad-th-nil () -> i64 (->> 1 nil))",
    "(def bad-th-t () -> i64 (->> 1 t))",
    "(def ->> ((x i64)) -> i64 x)",
    "(module m (def ->> ((x i64)) -> i64 x))",
    "(def bad-bare-th () ->>)",
    "(def bad-sh-th-let ((x i64)) -> i64 (let ((->> 1)) (->> x (+ 1))))",
    "(def bad-sh-th-param ((->> i64)) -> i64 (->> 1 (+ 2)))",
    "(def bad-sh-th-lets ((x i64)) -> i64 (let* ((->> 1) (y (->> x (+ 1)))) y))",
    "(def bad-sh-th-match ((x i64)) -> i64 (match x (->> (->> x (+ 1)))))",
    "(def bad-th-ovf () -> i64 (ensures (> result 0)) (->> 1152921504606846975 (+ 1)))",
    "(def bad-th-imp ((x i64)) -> i64 (->> x (+ 1) . 2))",
    "(module m (export f) (def f 123 456))",
    "(module m (export f) (def f () 1)) (def g 123 456)",
    "(module m (export f) (def f () 1)) (def g ((x i64) . 1) 0)",
    "(module m (export f) (def f () 1)) (struct)",
    "(module m (export f) (def f () 1)) (data)",
    "(def bad-vec-len () -> i64 (ensures (= result 3)) (len #(1 2)))",
    "(def bad-vec-eq () -> bool (equal #(1 2) #(1 2)))",
    "(def bad-vec-type () -> i64-vec #(1 2))",
    "(def proc-wait ((x i64)) -> i64 x)",
    "(def proc-spawn ((x i64)) -> i64 x)"
  ];
}

/** Assemble the reject-srcs table of xan-st-hardening from its ordered chunks. */
// local
function xanStHardeningRejectSrcs(): unknown {
  return append(xanStHardeningRejectSrcs1(), xanStHardeningRejectSrcs2());
}

/** Test 6: Hardening Fail-Closed Suite (60+ adversarial rejection cases matching xa_lean) */
/** @caps !io */
export function xanStHardening(): unknown {
  const rejectSrcs = xanStHardeningRejectSrcs();
  const r = xanStAllRejected(rejectSrcs, 0n);
  const okp = xanVerifySource(("(def proc-item ((x i64)) -> i64 (requires (and (>= x 0) (< x 1000))) (ensures (>= result 1)) (+ x 1))\n" + "(def use-proc-item ((x i64)) -> i64 (if (and (>= x 0) (< x 1000)) (proc-item x) 1))\n"));
  const pass = (al_truthy(head(r)) ? head(okp) : null);
  return xanStReport("hardening-fail-closed", pass, (al_truthy(pass) ? ("rejected=" + al_str(tail(r)) + "/" + al_str(xanProperListLen(rejectSrcs)) + " + pure proc-item accepted") : ((head(r) === null) ? tail(r) : ("pure user proc-item rejected: " + al_str(tail(okp))))));
}

/** Test 7: Kernel-Certified Optimizer Equivalence (--equiv-orig) */
/** @caps !io */
export function xanStOptEquiv(): unknown {
  const good = [
    cons(
      "(def mul2 ((x i64)) -> i64 (requires (and (>= x -1000) (<= x 1000))) (ensures (= result (* x 2))) (fx* x 2))",
      "(def mul2 ((x i64)) -> i64 (requires (and (>= x -1000) (<= x 1000))) (ensures (= result (* x 2))) (fxshl x 1))"
    ),
    cons(
      "(def dist ((x i64) (y i64) (z i64)) -> i64 (requires (and (>= x -100) (<= x 100) (>= y -100) (<= y 100) (>= z -100) (<= z 100))) (fx+ (fx* x y) (fx* x z)))",
      "(def dist ((x i64) (y i64) (z i64)) -> i64 (requires (and (>= x -100) (<= x 100) (>= y -100) (<= y 100) (>= z -100) (<= z 100))) (fx* x (fx+ y z)))"
    ),
    cons(
      "(def sum-to ((n i64)) -> i64 (requires (and (>= n 0) (<= n 1000))) (decreases n) (ensures (and (>= result 0) (<= result (* n 1000)))) (if (= n 0) 0 (+ (+ n 0) (sum-to (- n 1)))))",
      "(def sum-to ((n i64)) -> i64 (requires (and (>= n 0) (<= n 1000))) (decreases n) (ensures (and (>= result 0) (<= result (* n 1000)))) (if (= n 0) 0 (+ n (sum-to (- n 1)))))"
    ),
    cons(
      "(def h ((x i64)) -> i64 (requires (< x 1000)) (+ x 1)) (def f ((x i64)) -> i64 (requires (< x 1000)) (h (+ x 0)))",
      "(def h ((x i64)) -> i64 (requires (< x 1000)) (+ x 1)) (def f ((x i64)) -> i64 (requires (< x 1000)) (h x))"
    ),
    cons(
      "(def f ((x i64)) -> i64 (requires (and (>= x -100) (<= x 100))) (ensures (= result (+ (* 2 x) 2))) (->> x (+ 1) (* 2)))",
      "(def f ((x i64)) -> i64 (requires (and (>= x -100) (<= x 100))) (ensures (= result (+ (* 2 x) 2))) (+ (* 2 x) 2))"
    )
  ];
  const bad = [
    cons(
      "(def mul2 ((x i64)) -> i64 (requires (and (>= x -1000) (<= x 1000))) (fx* x 2))",
      "(def mul2 ((x i64)) -> i64 (requires (and (>= x -1000) (<= x 1000))) (fxshl x 2))"
    ),
    cons("(def f ((x i64)) -> i64 (ensures (= result x)) x)", "(def f ((x i64)) -> i64 x)"),
    cons("(def e ((x i64)) -> i64 !io (print x) x)", "(def e ((x i64)) -> i64 !io x)"),
    cons("(def u (x) (if t x 0))", "(def u (x) x)"),
    cons("(def f ((x i64)) -> i64 (fx* x 1))", "(def f ((x i64)) -> i64 (fxshl x 1))"),
    cons(
      "(def h ((x i64)) -> i64 (ensures (= result 1)) 2) (def f ((x i64)) -> i64 (h x))",
      "(def h ((x i64)) -> i64 (ensures (= result 1)) 2) (def f ((x i64)) -> i64 1)"
    ),
    cons(
      "(def loop ((x i64)) -> i64 (loop x)) (def f ((x i64)) -> i64 (let ((dead (loop x))) 42))",
      "(def loop ((x i64)) -> i64 (loop x)) (def f ((x i64)) -> i64 42)"
    ),
    cons(
      "(def f ((x i64)) -> i64 x) (law bogus (x) (+ x 1) (+ x 2))",
      "(def f ((x i64)) -> i64 x) (law bogus (x) (+ x 1) (+ x 2))"
    )
  ];
  const fail = xanStEquivSuiteFail(good, bad, "ok", "an invalid equivalence was unexpectedly accepted", 1n);
  return xanStReport("opt-equiv-kernel", al_bool((fail === null)), (
    (fail === null)
      ? ("valid=" + al_str(xanProperListLen(good)) + "/" + al_str(xanProperListLen(good)) + " invalid_rejected=" + al_str(xanProperListLen(bad)) + "/" + al_str(xanProperListLen(bad)))
      : fail
  ));
}

/** Test 7: the verifier reads source exactly like the compiler (builtin parse-lisp): |...| symbols, bare-dot pairs, f64 literals. */
/** @caps !try */
export function xanStReaderAgree(src: unknown): unknown {
  const mine = xanParseLisp(src);
  const ref = xaTry(
    (() => {
      return parseLisp(src);
    })
  );
  if (al_eq(al_at(ref, 0n), sym("ok"))) {
    return (al_truthy(head(mine)) ? al_equal(tail(mine), al_at(ref, 1n)) : null);
  } else {
    return al_bool((head(mine) === null));
  }
}

/** Self-test verifying exact reader parity with builtin parse-lisp, |...| symbol support, and f64 fail-closed rejection. */
/** @caps (!io !try) */
export function xanStReader(): unknown {
  const snips = [
    "(def f (x) (+ x 1))",
    "(a |b c| d) |;| |\"| |)| |(| 1 -2 a.b 1. .5 +5",
    "(a . b) (a |.| b) (a . b c) (. a) '. '(x . y) #(. 1) #(|y| 2)",
    "'|x| ''q (quote |nil|) |nil| nil",
    "\"str \\\" ; | (\" (x) ; comment | \" ( \n (y)",
    "(def |a;b| (x) x) ; c",
    "(a",
    "\"abc",
    "(a |b)",
    ")",
    "#(a . b)",
    "'",
    "(a '(",
    "|",
    "|a\\"
  ];
  const agree = xanStAllAgree(snips, 0n);
  const f64Rej = (
    (!(al_truthy(head(xanParseLisp("(def f () 1.5)")))))
      ? (
        (!(al_truthy(head(xanParseLisp("(def f () '(2e3))")))))
          ? head(xanParseLisp("(def f () '|1.5|)"))
          : null
      )
      : null
  );
  const barOk = xanStAllRejectedNot([
    "(def |my fn| ((x i64)) -> i64 (ensures (>= result x)) (+ x 0))",
    "(def g () -> i64 (ensures (= result 1)) (let ((|a;b| 1)) |a;b|))",
    "(def h ((x i64)) -> i64 (requires (< x 1000)) (ensures (= result (+ x 1))) (let ((|x y| (+ x 1))) |x y|))",
    "(def v1 () #(1 2))",
    "(def v2 () #(print 1))"
  ], 0n);
  const barBad = xanStAllRejected([
    "(def |a b| ((x i64)) -> i64 (ensures (> result x)) x)",
    "(def g () -> i64 (ensures (= result 2)) (let ((|a;b| 1)) |a;b|))",
    "(def h ((x i64)) -> i64 (requires (< x 1000)) (ensures (= result 0)) (let ((|x y| (+ x 1))) |x y|))",
    "(def bad-case (x) (case x ((1 . 2) 1) (else 0)))"
  ], 0n);
  const ok = (
    al_truthy(head(agree))
      ? (al_truthy(f64Rej) ? (al_truthy(head(barOk)) ? head(barBad) : null) : null)
      : null
  );
  return xanStReport("reader-agrees-with-parse-lisp", ok, (
    al_truthy(ok)
      ? "private reader removed: |...| tokens, bare-dot pairs, #(. 1), errors agree with parse-lisp; f64 literals fail closed"
      : ("snippets=" + (al_truthy(head(agree)) ? "ok" : tail(agree)) + " f64=" + (al_truthy(f64Rej) ? "ok" : "BAD") + " bar-ok=" + (al_truthy(head(barOk)) ? "ok" : tail(barOk)) + " bar-bad=" + (al_truthy(head(barBad)) ? "ok" : tail(barBad)))
  ));
}

/** Check reader agreement with builtin parse-lisp across every snippet in the edge-case corpus. */
/** @caps !try */
export function xanStAllAgree(srcs: unknown, idx: unknown): unknown {
  if ((srcs === null)) {
    return cons(true, idx);
  } else if (al_truthy(xanStReaderAgree(head(srcs)))) {
    return xanStAllAgree(tail(srcs), al_wrap((idx + 1n)));
  } else {
    return cons(null, ("snippet #" + al_str(idx) + " disagrees with parse-lisp: " + head(srcs)));
  }
}

/** Assert that every positive source program in a list passes xan-verify-source. */
export function xanStAllRejectedNot(srcs: XanStrlist, idx: bigint): XanRespair {
  if ((srcs === null)) {
    return cons(true, idx);
  } else {
    const r = xanVerifySource(head(srcs));
    if (al_truthy(head(r))) {
      return xanStAllRejectedNot(tail(srcs), al_wrap((idx + 1n)));
    } else {
      return cons(
        null,
        ("case #" + al_str(idx) + " unexpectedly FAILED (" + al_str(tail(r)) + "): " + head(srcs))
      );
    }
  }
}

/** Verify hygienic short-circuiting `or` lowering when user parameters collide with `__xan_or`. */
/** @caps !io */
export function xanStR5OrHygiene(): unknown {
  const okSrc = ("(def hygiene-or-false ((__xan_or bool)) -> i64\n" + "  (requires (not __xan_or))\n" + "  (ensures (= result 0))\n" + "  (let ((r (or nil __xan_or))) (if r 1 0)))\n" + "(def hygiene-or-true ((__xan_or bool)) -> i64\n" + "  (requires __xan_or)\n" + "  (ensures (= result 1))\n" + "  (let ((r (or nil __xan_or))) (if r 1 0)))\n" + "(def hygiene-or-3 ((__xan_or bool) (b bool)) -> i64\n" + "  (requires __xan_or)\n" + "  (ensures (= result 1))\n" + "  (let ((r (or nil b __xan_or))) (if r 1 0)))\n");
  const okR = xanVerifySource(okSrc);
  const badSrcs = [
    "(def capture-or ((__xan_or bool)) -> i64 (ensures (= result 0)) (let ((r (or nil __xan_or))) (if r 1 0)))",
    "(def oob-via-or ((__xan_or bool)) -> i64 (let ((v (i64-vec-make 1 42)) (r (or nil __xan_or))) (if r (i64-vec-ref v 99) 0)))",
    "(def capture-or-nested ((__xan_or bool)) -> i64 (ensures (= result 0)) (let ((r (or nil (or nil __xan_or)))) (if r 1 0)))",
    "(def bad-thread-dm ((x i64)) -> i64 (->> x (defmacro a)))"
  ];
  const badR = xanStAllRejected(badSrcs, 0n);
  const ok = (al_truthy(head(okR)) ? head(badR) : null);
  return xanStReport("r5-or-hygiene-fail-closed", ok, (al_truthy(ok) ? "R5-4 hygienic value-position or: capture-or & oob-via-or fail closed, valid __xan_or specs pass" : ((head(okR) === null) ? ("valid hygiene-or failed: " + tail(okR)) : tail(badR))));
}

/** Self-test table: the ok-src binding of xan-st-w2-aliases-poly-containers. */
// local
function xanStW2AliasesPolyContainersOkSrc(): unknown {
  return ("(type PosInt i64)\n" + "(type (BoxVec a) (vec a))\n" + "(type ChainA ChainB)\n" + "(type ChainB ChainC)\n" + "(type ChainC i64)\n" + "(type (PairOf a) (pair a a))\n" + "(type (Unary a) (fn (a) a))\n" + "(type Age PosInt)\n" + "(struct Person (name str) (age Age))\n" + "(data (Maybe a) (Nothing) (Just (v a)))\n" + "(type MaybeInt (Maybe i64))\n" + "(type a i64)\n" + "(type (WrapA a) (vec a))\n" + "(def inc ((x PosInt (and (> x 0) (< x 1000000)))) -> (PosInt (> result 1)) (+ x 1))\n" + "(def use-chain ((x ChainA (and (> x 0) (< x 100)))) -> (ChainA (> result 1)) (+ x 1))\n" + "(def bv-len ((v (BoxVec i64))) -> (i64 (>= result 0)) (len v))\n" + "(def person-age-id ((p Person)) -> Age (Person-age p))\n" + "(def maybe-or ((m MaybeInt)) -> i64 (match m (Nothing 0) ((Just n) n)))\n" + "(def pair-id ((p (PairOf i64))) -> (PairOf i64) p)\n" + "(def fn-id ((f (Unary i64))) -> (fn (i64) i64) f)\n" + "(def fn0-id ((f (fn () i64))) -> (fn () i64) f)\n" + "(def pv-id ((pv (pvec i64))) -> (pvec i64) pv)\n" + "(def uv-len ((v (!vec i64))) -> (i64 (>= result 0)) (len v))\n" + "(def um-id ((m (!map str i64))) -> (!map str i64) m)\n" + "(def (id a) ((x a)) -> a x)\n" + "(def (swap-first a b) ((x a) (y b)) -> a x)\n" + "(def (inc-with a) ((x i64 (and (> x 0) (< x 1000))) (tag a)) -> (i64 (> result 1)) (+ x 1))\n" + "(def (poly-wrap a) ((v (WrapA a))) -> (vec a) v)\n" + "(def call-poly ((n i64 (and (> n 0) (< n 100)))) -> (i64 (= result (+ n 1))) (+ (id n) 1))\n" + "(def call-swap ((n i64 (and (> n 0) (< n 100))) (s str)) -> (i64 (= result n)) (swap-first n s))\n" + "(def s-mget ((m (map str i64)) (k str)) -> i64 (map-get-or m k 0))\n" + "(def s-get ((m (!map str i64)) (k str)) -> i64 (get-or m k 0))\n" + "(def s-vget ((v (vec i64)) (i i64)) -> i64 (vec-get-or v i 0))\n" + "(def s-pvget ((pv (pvec i64)) (i i64)) -> i64 (pvec-get-or pv i 0))\n" + "(def s-lhead ((xs (list i64))) -> i64 (list-head-or xs 0))\n" + "(def s-lhead-nil () -> (i64 (= result 42)) (list-head-or nil 42))\n" + "(def s-lhead-qnil () -> (i64 (= result 7)) (list-head-or '() 7))\n" + "(def s-parse ((s str)) -> vec (try-parse-lisp s))\n" + "(def (poly-vget a) ((v (vec a)) (i i64) (d a)) -> a (vec-get-or v i d))\n" + "(def (poly-lhead a) ((xs (list a)) (d a)) -> a (list-head-or xs d))\n" + "(module tal\n" + "  (export PosM BoxM inc-m pid-m)\n" + "  (type PosM i64)\n" + "  (type (BoxM a) (vec a))\n" + "  (def inc-m ((x PosM (and (> x 0) (< x 1000)))) -> (PosM (> result 1)) (+ x 1))\n" + "  (def (pid-m a) ((x a)) -> a x))\n" + "(import tal :as tm)\n" + "(def call-m ((x tm/PosM (and (> x 0) (< x 1000)))) -> (tm/PosM (> result 1)) (tm/inc-m x))\n" + "(def box-m-len ((v (tm/BoxM i64))) -> (i64 (>= result 0)) (len v))\n" + "(def call-pid-m ((n i64 (and (> n 0) (< n 100)))) -> (i64 (= result n)) (tm/pid-m n))\n" + "(struct NomA (lbl str) (x i64))\n" + "(type MyNomA NomA)\n" + "(def (ok-nom NomA) ((s MyNomA) (tag NomA)) -> i64 (NomA-x s))\n" + "(type FBar (|FN| (PosInt) PosInt))\n" + "(def use-fbar ((g FBar)) -> (fn (i64) i64) g)\n" + "(def (mk-empty a) ((n i64)) -> (list a) (requires (>= n 0)) (decreases n) (if (= n 0) '() (mk-empty (- n 1))))\n" + "(def get-f64-list () -> (list f64) (mk-empty 0))\n" + "(def get-i64-list () -> (list i64) (mk-empty 0))\n" + "(def use-poly-inst () -> i64 (ensures (>= result 0)) (let ((fa (get-f64-list)) (ib (get-i64-list))) (len ib)))\n" + "(def get-none-f64 () -> (Maybe f64) (Nothing))\n" + "(def get-none-i64 () -> (Maybe i64) (Nothing))\n" + "(def use-none-inst () -> i64 (ensures (= result 1)) (let ((fa (get-none-f64)) (ib (get-none-i64))) (match ib ((Nothing) 1) ((Just _) 1))))\n" + "(module m21 (export Pos21) (type Pos21 str))\n" + "(import m21)\n" + "(type Pos21 i64)\n" + "(def use-m21 ((x Pos21 (and (> x 0) (< x 100)))) -> (Pos21 (> result 1)) (+ x 1))\n" + "(module m22 (export Pos22) (type Pos22 i64) (def Pos22 ((x i64)) -> bool (> x 0)))\n" + "(import m22)\n" + "(def use-m22 ((x Pos22 (and (> x 0) (< x 100)))) -> (Pos22 (Pos22 result)) (+ x 1))\n");
}

/** Self-test table: the bad-srcs binding of xan-st-w2-aliases-poly-containers. */
// local
function xanStW2AliasesPolyContainersBadSrcs(): unknown {
  return [
    "(type A A)",
    "(type A B) (type B A)",
    "(type (A x) (B x)) (type (B y) (A y))",
    "(type A (list A))",
    "(type A (fn (i64) A))",
    "(type (K x) i64) (type C (K C))",
    "(type (BoxVec a) (vec a)) (def f ((v BoxVec)) -> i64 0)",
    "(type (BoxVec a) (vec a)) (def f ((v (BoxVec i64 i64))) -> i64 0)",
    "(type PosInt i64) (def f ((x (PosInt i64))) -> i64 0)",
    "(type (Empty) i64)",
    "(type i64 str)",
    "(type type i64)",
    "(type !vec i64)",
    "(type (T i64) i64)",
    "(type (T a a) (pair a a))",
    "(type T i64) (struct T (x i64))",
    "(data D (Mk)) (type D i64)",
    "(type T i64) (type T str)",
    "(type NodeRef Node) (struct Node (next NodeRef))",
    "(type Age64 i64) (struct RawAge (age Age64)) (def bad-raw-alias ((r RawAge)) -> Age64 (RawAge-age r))",
    "(type UV (!vec i64)) (def f ((x (list UV))) -> i64 0)",
    "(def bad-bare-type () type)",
    "(def (f) ((x i64)) -> i64 x)",
    "(def (f a a) ((x a)) -> a x)",
    "(def (f i64) ((x i64)) -> i64 x)",
    "(def (f !io) ((x i64)) -> i64 x)",
    "(def (f m/a) ((x i64)) -> i64 x)",
    "(def (bad-swap a b) ((x a) (y b)) -> a y)",
    "(def (bad-add a) ((x a)) -> a (+ x 1))",
    "(def (bad-eq a) ((x a)) -> bool (ensures result) (equal x x))",
    "(def (bad-untyped a) (x) x)",
    "(def (same a) ((x a) (y a)) -> a x) (def bad ((n i64) (s str)) -> i64 (same n s))",
    "(def (id a) ((x a)) -> a x) (def bad ((s str)) -> i64 (id s))",
    "(def bad ((x (!pvec i64))) -> i64 0)",
    "(def bad ((x (!list i64))) -> i64 0)",
    "(def bad ((x (!pair i64 str))) -> i64 0)",
    "(def bad ((x (!i64-vec i64))) -> i64 0)",
    "(def bad ((x (!vec))) -> i64 0)",
    "(def bad ((x (!vec i64 i64))) -> i64 0)",
    "(def bad ((x (!map i64))) -> i64 0)",
    "(def bad ((x (!map str i64 bool))) -> i64 0)",
    "(def bad ((x (pvec))) -> i64 0)",
    "(def bad ((x (pvec i64 str))) -> i64 0)",
    "(def bad ((x (vec !vec))) -> i64 0)",
    "(def bad ((x (list (!vec i64)))) -> i64 0)",
    "(def bad ((x (fn ((!vec i64)) i64))) -> i64 0)",
    "(def bad ((x (fn (i64) (!vec i64)))) -> i64 0)",
    "(def bad-pv-len ((pv (pvec i64))) -> i64 (len pv))",
    "(def bad-pv-as-vec ((pv (pvec i64))) -> (vec i64) pv)",
    "(def bad ((m (map str i64)) (k str)) -> i64 (ensures (= result 0)) (map-get-or m k 0))",
    "(def bad ((v (vec i64)) (i i64)) -> i64 (ensures (>= result 0)) (vec-get-or v i 0))",
    "(def bad ((pv (pvec i64)) (i i64)) -> i64 (ensures (= result 0)) (pvec-get-or pv i 0))",
    "(def bad ((xs (list i64))) -> i64 (ensures (= result 0)) (list-head-or xs 0))",
    "(def bad ((s str)) -> vec (ensures (= (len result) 2)) (try-parse-lisp s))",
    "(def bad ((m (vec i64)) (k str)) -> i64 (map-get-or m k 0))",
    "(def bad ((v (pvec i64)) (i i64)) -> i64 (vec-get-or v i 0))",
    "(def bad ((pv (vec i64)) (i i64)) -> i64 (pvec-get-or pv i 0))",
    "(def bad ((x i64)) -> i64 (list-head-or x 0))",
    "(def bad ((n i64)) -> vec (try-parse-lisp n))",
    "(def bad ((m (map str i64)) (k str)) -> i64 (map-get-or m k (+ 1152921504606846975 1)))",
    "(def bad () -> i64 (list-head-or (cons (+ 1152921504606846975 1) nil) 0))",
    "(def bad (m k d) (map-get-or m k d))",
    "(def bad (s) (try-parse-lisp s))",
    "(struct a (x i64)) (type MyA a) (type (VecA a) (vec MyA)) (def crash ((v (VecA i64))) -> i64 (fx+ (vec-get-or v 0 0) 0))",
    "(struct a (x i64)) (type MyA a) (struct (Box a) (val MyA) (item a)) (def crash ((b (Box i64))) -> i64 (fx+ (Box-val b) 0))",
    "(struct a (x i64)) (type MyA a) (def (forge a) ((s MyA)) -> a s)",
    "(struct a (x i64)) (def bad-nom ((s (__xan_nom a))) -> i64 0)",
    "(struct S (x i64)) (type (A B) (struct B)) (type B (A S)) (def f ((x B)) -> i64 (S-x x))",
    "(struct S (x i64)) (struct T (y str)) (type (Hack S) (struct S)) (def bad ((x (Hack T))) -> str (T-y x))",
    "(struct S (x i64)) (struct T (y str)) (type (Hack2 S) (|STRUCT| S)) (def bad ((x (Hack2 T))) -> str (T-y x))",
    "(struct a (x i64)) (type (Id a) (|FN| (a) a)) (def f ((g (Id i64))) -> (fn (a) i64) g)",
    "(type |Foo| i64) (type foo str) (def f ((x foo)) -> str x)",
    "(def (mk-e a) ((n i64)) -> (list a) (requires (>= n 0)) (decreases n) (if (= n 0) '() (mk-e (- n 1)))) (def gf () -> (list f64) (mk-e 0)) (def gi () -> (list i64) (mk-e 0)) (def bad-m1 () -> i64 (let ((ib (gi)) (fa (gf))) (if (equal fa fa) 1 0)))",
    "(module m (export Pos) (type Pos i64)) (import m) (type Pos str) (def f ((x Pos)) -> i64 (+ x 1))",
    "(module m (export Pos) (type Pos i64) (def Pos ((x i64)) -> bool (> x 0))) (import m) (def bad ((x Pos)) -> (Pos (Pos result)) x)",
    "(def bad ((v (vec (list any)))) -> (vec (list any)) v)",
    "(def bad ((f (fn (any) i64))) -> (fn (any) i64) f)"
  ];
}

/** Test 11: Wave 2 type aliases, polymorphic defs, parameterized/unique containers, and 6 safe stdlib helpers. */
/** @caps !io */
export function xanStW2AliasesPolyContainers(): unknown {
  const okSrc = xanStW2AliasesPolyContainersOkSrc();
  const okR = xanVerifySource(okSrc);
  const badSrcs = xanStW2AliasesPolyContainersBadSrcs();
  const badR = xanStAllRejected(badSrcs, 0n);
  const ok = (al_truthy(head(okR)) ? head(badR) : null);
  return xanStReport("w2-aliases-poly-containers-stdlib", ok, (al_truthy(ok) ? (xanStVstats(tail(okR)) + " " + xanStRejCount(badR, badSrcs)) : ((head(okR) === null) ? ("positive suite failed: " + tail(okR)) : tail(badR))));
}

/**
 * Test 12: Opus types audit V-01..V-06/V-08/V-10 regressions -- each false pass must fail closed, while the
 * sound variants (validated-operand arithmetic, return/param guards, explicit-constructor matches) still verify.
 */
/** @caps !io */
export function xanStTypesAuditSoundness(): unknown {
  const okSrc = ("(data (Opt a) (ONone) (OSome (val a)))\n" + "(struct (Bx a) (val a))\n" + "(data Lst (Empty) (Link (h i64) (tl Lst)))\n" + "(data Tk (TNum (n i64)) (TStr (s str)))\n" + "(def vg-clamp ((v (vec i64))) -> (i64 (>= result 0)) (let ((u (vec-get-or v 0 0))) (if (> u 0) u 0)))\n" + "(def vg-ret ((v (vec i64)) (i i64)) -> i64 (vec-get-or v i 0))\n" + "(def opt-clamp ((o (Opt i64))) -> (i64 (>= result 0)) (match o ((ONone) 0) ((OSome n) (if (< n 0) 0 n))))\n" + "(def opt-sum2 ((o (Opt i64)) (p (Opt i64))) -> (i64 (>= result 0))\n" + "  (match o ((ONone) 0) ((OSome a) (match p ((ONone) 0) ((OSome b) (let ((s (+ a b))) (if (< s 0) 0 s)))))))\n" + "(def bx-clamp ((b (Bx i64))) -> (i64 (>= result 1)) (let ((x (bx-val b))) (if (< x 1) 1 x)))\n" + "(def nil-test ((xs (list i64))) -> (i64 (>= result 0)) (if (equal xs '()) 0 1))\n" + "(def b-truth ((b bool) (x i64)) -> (i64 (>= result 0)) (requires (>= x 0) (< x 1000)) (if b x (+ x 1)))\n" + "(def b-canon ((b bool)) -> bool (if b t nil))\n" + "(def lst-len ((x Lst)) -> (i64 (>= result 0)) (match x ((Empty) 0) ((Link h tl) (let ((r (+ 1 (lst-len tl)))) (if (> r 1000000) 1000000 r)))))\n" + "(def tk-ctor ((x Tk)) -> (i64 (>= result 0)) (match x ((TNum n) 0) ((TStr _) 2)))\n" + "(def opt-diff ((o (Opt i64))) -> (i64 (>= result 0)) (match o ((ONone) 0) ((OSome a) (let ((d (- a a))) (if (< d 0) 0 d)))))\n" + "(data P2or (Pr2 (a i64) (b i64)))\n" + "(data Qor (QA (x i64) (y i64)) (QC))\n" + "(def or-guard-twin () -> (i64 (= result 2)) (match (Pr2 1 9) ((or (Pr2 x _) (Pr2 _ x)) :when (> x 5) 1) (_ 2)))\n" + "(def or-guard-multi () -> (i64 (= result 2)) (match (QA 1 9) ((or (QA x _) (QA _ x)) :when (> x 5) 1) ((QA _ _) 2) ((QC) 3)))\n" + "(def nr-dec ((x i64)) -> (i64 (= result x)) (requires (>= x 0)) (decreases x) x)\n" + "(def down ((n i64)) -> (i64 (= result 0)) (requires (>= n 0)) (decreases n) (if (<= n 0) 0 (down (- n 1))))\n" + "(def pv-of-v ((pv (pvec (vec i64)))) -> (pvec (vec i64)) pv)\n" + "(type (Boxed a) (list a))\n" + "(def boxed-id ((xs (Boxed (list i64)))) -> (Boxed (list i64)) xs)\n" + "(struct Pt2 ((x i64) (y i64)))\n" + "(def pt2-get-x ((p Pt2)) -> (i64 (>= result 0)) (requires (>= (pt2-x p) 0) (< (pt2-x p) 100)) (pt2-x p))\n" + "(def (poly-pos a) ((x a) (n i64 (and (>= n 0) (< n 100)))) -> (i64 (>= result 0)) (+ n 1))\n");
  const okR = xanVerifySource(okSrc);
  const badSrcs = [
    "(def f ((xs (list i64))) -> (i64 (= result 1)) (if (equal xs xs) 1 0))",
    "(type Nums (list i64)) (def f ((xs Nums)) -> (i64 (= result 1)) (if (equal xs xs) 1 0))",
    "(struct Holder (xs (list i64))) (def f ((h Holder)) -> (i64 (= result 1)) (if (equal h h) 1 0))",
    "(data Wrap (Mk (xs (list i64)))) (def f ((w Wrap)) -> (i64 (= result 1)) (if (equal w w) 1 0))",
    "(struct (Box a) (val a)) (def f ((b (Box i64))) -> (i64 (= result 1)) (if (equal (box-val b) (box-val b)) 1 0))",
    "(data (Option a) (None) (Some (val a))) (def f ((o (Option i64))) -> (i64 (= result 1)) (match o ((None) 1) ((Some n) (if (equal n n) 1 0))))",
    "(def f ((v (vec i64))) -> (i64 (= result 1)) (if (= (vec-get-or v 0 0) (vec-get-or v 0 0)) 1 0))",
    "(def f ((v (vec i64))) -> (i64 (= result 1)) (let ((a (vec-get-or v 0 0)) (b (vec-get-or v 1 0))) (if (= (- (+ a b) b) a) 1 0)))",
    "(def f ((v (vec i64))) -> (i64 (= result 1)) (let ((a (vec-get-or v 0 0)) (b (vec-get-or v 1 0))) (if (= (+ a b) (+ b a)) 1 0)))",
    "(def f ((v (vec i64))) -> (i64 (= result 1)) (if (vec-get-or v 0 0) 1 0))",
    "(data (Option a) (None) (Some (val a))) (def (id a) ((x a)) -> a x) (def f ((o (Option i64))) -> (i64 (= result 1)) (match o ((Some n) (let ((m (id n))) (if (= m m) 1 0))) ((None) 1)))",
    "(data (Lst a) (Empty) (Link (h a) (tl (Lst a)))) (def (last-or a) ((xs (Lst a)) (d a)) -> a (match xs ((Empty) d) ((Link h tl) (match tl ((Empty) h) ((Link _ _) (last-or tl d)))))) (def g ((xs (Lst i64))) -> (i64 (= result 1)) (let ((r (last-or xs 0))) (if (= r r) 1 0)))",
    "(def (mk-e a) ((n i64)) -> (list a) (requires (>= n 0)) (decreases n) (if (= n 0) '() (mk-e (- n 1)))) (def gi () -> (list i64) (mk-e 0)) (def f () -> i64 (ensures (= result 1)) (if (equal (gi) (gi)) 1 0))",
    "(data Wrap7 (WLeaf (v i64)) (W1 (x Wrap7)) (W2 (x Wrap7))) (def f ((a Wrap7) (b Wrap7)) -> i64 (requires (equal a b)) (ensures (equal (W2 (W1 a)) (W2 (W1 b)))) 0)",
    "(def f ((v (vec i64))) -> (i64 (= result 0)) (if (> (vec-get-or v 0 0) 1152921504606846975) 1 0))",
    "(def f ((m (map str i64))) -> (i64 (= result 0)) (if (> (map-get-or m \"k\" 0) 1152921504606846975) 1 0))",
    "(def f ((m (map str i64))) -> (i64 (= result 0)) (if (> (get-or m \"k\" 0) 1152921504606846975) 1 0))",
    "(def f ((pv (pvec i64))) -> (i64 (= result 0)) (if (> (pvec-get-or pv 0 0) 1152921504606846975) 1 0))",
    "(def f ((xs (list i64))) -> (i64 (= result 0)) (if (> (list-head-or xs 0) 1152921504606846975) 1 0))",
    "(struct (Box a) (val a)) (def f ((b (Box i64))) -> (i64 (= result 0)) (if (> (box-val b) 1152921504606846975) 1 0))",
    "(data (Option a) (None) (Some (val a))) (def f ((o (Option i64))) -> (i64 (= result 0)) (match o ((None) 0) ((Some n) (if (> n 1152921504606846975) 1 0))))",
    "(def f ((v (vec i64))) -> i64 (fx+ (vec-get-or v 0 0) 1))",
    "(type result i64) (type (fail a) i64) (def fail ((xs (list i64))) -> bool nil) (def (bad z) ((x z)) -> (list (fail result)) nil)",
    "(type (result a) i64) (def result ((x i64)) -> bool nil) (def (bad a) ((a i64)) -> (list (result a)) nil)",
    "(def f ((a bool) (b bool)) -> (i64 (= result 1)) (if (equal a b) (if (eq a b) 1 0) 1))",
    "(def f ((b bool)) -> (i64 (= result 1)) (if (equal b b) 1 0))",
    "(def f ((b bool)) -> (i64 (= result 1)) (if (eq b t) 1 (if b 0 1)))",
    "(def f ((b bool)) -> bool b)",
    "(def f ((b bool)) -> bool (or b nil))",
    "(struct M (n i64) (flag bool)) (def f ((m M)) -> (i64 (= result 1)) (if (eq (m-flag m) t) 1 (if (m-flag m) 0 1)))",
    "(data (Option a) (None) (Some (val a))) (def f ((o (Option bool))) -> (i64 (= result 1)) (match o ((Some t) 1) ((Some _) 1) ((None) 1)))",
    "(struct Mixed (n i64) (tag str)) (def f ((m Mixed)) -> (i64 (= result 1)) (if (equal m m) 1 0))",
    "(data Tok (Num (n i64)) (NilTok)) (def f ((x Tok)) -> (i64 (= result 1)) (if (equal x x) 1 0))",
    "(data Tok (Num (n i64)) (NilTok)) (def f ((x Tok)) -> (i64 (= result 0)) (match x ((NilTok) 0) ((Num n) (if (> n 1152921504606846975) 1 0))))",
    "(data Tok2 (Num2 (n i64)) (Str2 (s str))) (def f ((x Tok2)) -> (i64 (= result 1)) (match x ((Num2 n) 1) ((Str2 s) (if (equal s s) 1 0))))",
    "(struct P2 (a i64) (b i64)) (def f ((p P2)) -> (i64 (= result 1)) (if (equal p p) 1 0))",
    "(data Lst (Empty) (Link (h i64) (tl Lst))) (def f ((x Lst)) -> (i64 (= result 1)) (match x ((Empty) 1) ((Link h tl) (match tl ((Empty) 1) (_ (match tl ((Link a b) 1) (_ 0)))))))",
    "(data Lst (Empty) (Link (h i64) (tl Lst))) (def f ((x Lst)) -> (i64 (= result 1)) (match x ((Empty) 1) ((Link h tl) (match tl ((Empty) 1) ((Link a b) 1) (_ 0)))))",
    "(data Lst (Empty) (Link (h i64) (tl Lst))) (def f ((x Lst)) -> (i64 (= result 1)) (match x ((Empty) 1) ((Link h (Empty)) 1) ((Link h (Link a b)) 1) ((Link h _) 0)))",
    "(data Flag (FA) (FB)) (data Wrap (Mk (fl Flag))) (def f ((w Wrap)) -> (i64 (= result 1)) (match w ((Mk (FA)) :when (= 1 1) 1) ((Mk (FB)) 1) ((Mk _) 0)))",
    "(struct (Cell a) (c a)) (def f ((x (Cell i64))) -> (i64 (= result 1)) (let ((v (cell-c x))) (match (- v v) (0 1) (_ 2))))",
    "(data (Box a) (Bx (v a))) (def f ((b (Box i64))) -> (i64 (= result 1)) (match b ((Bx v) (match (- v v) (0 1) (_ 2)))))",
    "(struct (Cell a) (c a)) (def f ((x (Cell i64))) -> (i64 (= result 1)) (let ((v (cell-c x))) (match (- v v) ((or 0 1) 1) (_ 2))))",
    "(data (Box a) (Bx (v a))) (def f ((x (Box i64))) -> (i64 (= result 1)) (match x ((Bx v) (match (Bx (- v v)) ((Bx 0) 1) ((Bx _) 2)))))",
    "(def f ((v (vec i64))) -> (i64 (= result 1)) (let ((a (vec-get-or v 0 0))) (match (- a a) (0 1) (_ 2))))",
    "(data (Box a) (Bx (v a))) (def f ((b (Box i64))) -> (i64 (= result 1)) (match b ((Bx v) (if (match (- v v) (0 t)) 1 2))))",
    "(data Tk (TNum (n i64)) (TStr (s str))) (def f ((x Tk)) -> (i64 (>= result 0)) (match x ((TNum n) 0) ((TStr \"a\") 1) ((TStr _) 2)))",
    "(def f ((v (vec i64))) -> (i64 (= result 0)) (let ((a (vec-get-or v 0 0))) (- a a)))",
    "(data (Box a) (Bx (v a))) (def f ((b (Box i64))) -> (i64 (= result 0)) (match b ((Bx v) (- v v))))",
    "(data P (Pr (a i64) (b i64))) (def f () -> (i64 (= result 1)) (match (Pr 1 9) ((or (Pr x _) (Pr _ x)) :when (> x 5) 1) (_ 2)))",
    "(data Q (QA (x i64) (y i64)) (QC)) (def f () -> (i64 (= result 1)) (match (QA 1 9) ((or (QA x _) (QA _ x)) :when (> x 5) 1) ((QA _ _) 2) ((QC) 3)))",
    "(struct Ps (a i64) (s str)) (struct (Cell a) (c a)) (def f ((x (Cell Ps))) -> (i64 (= result 1)) (if (match (cell-c x) ((Ps a s) t)) 1 2))",
    "(struct Ps (a i64) (s str)) (data (Box a) (Bx (v a))) (def f ((b (Box Ps))) -> (i64 (= result 1)) (match b ((Bx p) (if (match p ((Ps x y) t)) 1 2))))",
    "(struct Ps (a i64) (s str)) (struct Wrapper (inner Ps) (n i64)) (def f ((o Wrapper)) -> (i64 (= result 1)) (if (match o ((Wrapper (Ps a s) n) t)) 1 2))",
    "(def f ((x i64)) -> (i64 (= result x)) (decreases -1) x)",
    "(def f ((n i64)) -> (i64 (= result 0)) (decreases n) (if (<= n 0) 0 (f (- n 1))))",
    "(def f ((n i64)) -> i64 (requires (>= n 0)) (decreases (- n 10)) n)"
  ];
  const badR = xanStAllRejected(badSrcs, 0n);
  const ok = (al_truthy(head(okR)) ? head(badR) : null);
  return xanStReport("types-audit-v01-v10-soundness", ok, (al_truthy(ok) ? (xanStVstats(tail(okR)) + " " + xanStRejCount(badR, badSrcs)) : ((head(okR) === null) ? ("positive suite failed: " + tail(okR)) : tail(badR))));
}

/**
 * Neon-audit #5: a nested `else` match pattern binds like any variable (the old wildcard reading proved false
 * contracts), a bare top-level `else` head stays the catch-all, and asymmetric `or` alternatives fail closed.
 */
/** @caps (!io !try) */
export function xanStElseOrPatterns(): unknown {
  const okSrc = ("(data WrapE (WrapElse (item i64)))\n" + "(def else-pat-id ((n i64)) -> i64 (ensures (= result n))\n" + "  (let ((else 1)) (match (WrapElse n) ((WrapElse else) else))))\n" + "(def else-top ((n i64)) -> i64 (ensures (= result 7)) (let ((else 7)) (match n (else else))))\n" + "(def or-else-sym ((n i64)) -> i64 (ensures (= result n)) (let ((else 1)) (match n ((or else else) else))))\n" + "(data W10 (A10 (x i64)) (B10 (x i64)) (C10))\n" + "(def or-else-nested ((n i64)) -> i64 (ensures (= result n))\n" + "  (let ((else 1)) (match (B10 n) ((or (A10 else) (B10 else)) else) (_ 0))))\n");
  const okR = xanVerifySource(okSrc);
  const badSrcs = [
    "(data WrapE (WrapElse (item i64))) (def bad-else-pat ((w WrapE)) -> i64 (ensures (= result 1)) (let ((else 1)) (match w ((WrapElse else) else))))",
    "(data WrapE (WrapElse (item i64))) (def bad-else-id ((n i64)) -> i64 (ensures (= result 1)) (let ((else 1)) (match (WrapElse n) ((WrapElse else) else))))",
    "(data Col6 (Red6) (Blue6)) (def bad-or-else-asym ((c Col6)) -> i64 (let ((else 1)) (match c ((or Red6 else) else))))",
    "(data W7 (A7 (x i64)) (B7 (y i64))) (def bad-or-asym ((v W7)) -> i64 (let ((x 1)) (match v ((or (A7 x) (B7 y)) x))))",
    "(data W8 (A8 (x i64)) (B8 (y i64))) (data Wr8 (Wr8c (w W8))) (def bad-or-nested-asym ((v Wr8)) -> i64 (let ((else 1)) (match v ((Wr8c (or (A8 else) (B8 y))) else))))",
    "(data Pr9 (Pr9c (a i64) (b i64))) (def bad-guarded-or ((a i64) (b i64)) -> i64 (requires (and (>= a 0) (< a 100) (>= b 0) (< b 100))) (ensures (or (> result 0) (< b 1))) (match (Pr9c a b) ((or (Pr9c x _) (Pr9c _ x)) :when (>= x 1) x) (_ 0)))"
  ];
  const badR = xanStAllRejected(badSrcs, 0n);
  const ok = (al_truthy(head(okR)) ? head(badR) : null);
  return xanStReport("else-or-pattern-semantics", ok, (al_truthy(ok) ? ("nested else binds (true specs proved, false specs refused), top-level else catch-all, asymmetric or rejected=" + al_str(tail(badR)) + "/" + al_str(xanProperListLen(badSrcs))) : ((head(okR) === null) ? ("valid else/or patterns failed: " + al_str(tail(okR))) : tail(badR))));
}

/** Self-test table chunk 1/2 of xan-st-t7-types ok-src (source lines). */
// local
function xanStT7TypesOkSrc1(): unknown {
  return ("(type MaybeI (? i64))\n" + "(type (OptA a) (? a))\n" + "(def opt-val ((flag bool) (x i64)) -> (? i64) (if flag x nil))\n" + "(def opt-nil () -> (? i64) nil)\n" + "(def opt-col-direct ((x (? (? i64)))) -> (? i64) x)\n" + "(def opt-col-alias ((x (? MaybeI))) -> (? i64) x)\n" + "(def opt-col-param ((x (OptA (OptA i64)))) -> (? i64) x)\n" + "(def opt-narrow-if ((x (? i64))) -> i64\n" + "  (ensures (>= result 0))\n" + "  (if (null x) 0 (if (>= x 0) x 0)))\n" + "(def opt-narrow-not ((x (? i64))) -> i64\n" + "  (ensures (>= result 0))\n" + "  (if (not (null x)) (if (and (>= x 0) (< x 1000)) (+ x 1) 0) 0))\n" + "(def opt-narrow-cond ((x (? i64))) -> i64\n" + "  (ensures (>= result 0))\n" + "  (cond ((null x) 0) ((>= x 0) x) (t 0)))\n" + "(def opt-narrow-req ((x (? i64))) -> i64\n" + "  (requires (not (null x)))\n" + "  (ensures (>= result 0))\n" + "  (if (>= x 0) x 0))\n" + "(def opt-and-narrow ((x (? i64))) -> i64\n" + "  (ensures (>= result 0))\n" + "  (if (and (not (null x)) (> x 0)) x 0))\n" + "(def opt-req-multi ((x (? i64))) -> i64\n" + "  (requires (not (null x)) (>= x 0) (< x 100))\n" + "  (ensures (= result (+ x 1)))\n" + "  (+ x 1))\n" + "(def io-case-shadow ((s sym)) -> i64 !io\n" + "  (let ((lambda 1)) (case s (bind lambda) (else 0))))\n" + "(def opt-bool-ok ((b (? bool))) -> (? bool)\n" + "  (if (null b) nil (if b t nil)))\n" + "(def opt-bool-truth ((b (? bool))) -> i64\n" + "  (ensures (>= result 0))\n" + "  (if (null b) 0 (if b 1 2)))\n" + "(def one-val-ok ((x i64)) -> (values i64)\n" + "  (requires (and (>= x 0) (< x 100)))\n" + "  (ensures (= result (+ x 1)))\n" + "  (values (+ x 1)))\n" + "(def one-val-lam-ok () -> (fn (i64) (values i64))\n" + "  (lambda ((x i64)) -> (values i64) (values x)))\n" + "(type PairRet (values i64 str))\n" + "(def pair-ret-alias ((x i64)) -> PairRet (values x \"a\"))\n" + "(def use-pair-ret-alias ((x i64)) -> i64\n" + "  (requires (and (>= x 0) (< x 100)))\n" + "  (ensures (= result (+ x 1)))\n" + "  (bind ((n i64) (s str)) (pair-ret-alias x) (+ n 1)))\n" + "(def (poly-rec-opt a) ((n i64) (x a)) -> (? a)\n" + "  (requires (>= n 0))\n" + "  (decreases n)\n" + "  (if (= n 0) x (poly-rec-opt (- n 1) x)))\n" + "(struct SFutOk (f (future i64)))\n" + "(data DFutOk (DFOkNone) (DFOkSome (f (future i64))))\n" + "(def async-sfut ((s SFutOk)) -> SFutOk !actors s)\n" + "(def async-dfut ((d DFutOk)) -> DFutOk !actors d)\n" + "(module t7shadow\n" + "  (export sh-eff)\n" + "  (def sh-eff () -> i64 !io\n" + "    (let ((lambda 1) (bind 2) (mv-let 3))\n" + "      (+ lambda (+ bind mv-let)))))\n" + "(def opt-call-narrow ((flag bool) (x i64)) -> i64\n" + "  (requires (and (>= x 0) (< x 100)))\n" + "  (ensures (>= result 0))\n" + "  (let ((m (opt-val flag x))) (if (null m) 0 m)))\n" + "(type IntStr (tuple i64 str))\n" + "(def mk-tup ((x i64)) -> IntStr (vec x \"ok\"))\n" + "(def mk-tup-lit () -> (tuple i64 str) #(10 \"hi\"))\n" + "(def tup-len-vc ((tp (tuple i64 str))) -> i64\n" + "  (ensures (= result 2))\n" + "  (vec-len tp))\n" + "(def tup-len-poly ((tp (tuple i64 str bool))) -> i64\n" + "  (ensures (and (= result 3) (= (length tp) 3)))\n" + "  (len tp))\n" + "(def tup-ref-const ((x i64)) -> i64\n" + "  (requires (and (>= x 0) (< x 100)))\n" + "  (ensures (= result (+ x 1)))\n" + "  (let ((tp (mk-tup x))) (+ (vec-ref tp 0) 1)))\n" + "(def tup-ref-param ((tp (tuple i64 str))) -> i64\n" + "  (requires (and (>= (vec-ref tp 0) 0) (< (vec-ref tp 0) 100)))\n" + "  (ensures (>= result 1))\n" + "  (+ (vec-ref tp 0) 1))\n" + "(def tup-ref-str ((tp (tuple i64 str))) -> str (vec-ref tp 1))\n" + "(def tup-homog-dyn ((tp (tuple i64 i64)) (i i64)) -> i64\n" + "  (requires (and (>= i 0) (< i 2)))\n" + "  (vec-ref tp i))\n" + "(def tup-nested () -> (tuple i64 (tuple i64 str)) (vec 1 (vec 2 \"z\")))\n" + "(def tup-opt-slot ((flag bool)) -> (tuple (? i64) str) (vec (if flag 5 nil) \"a\"))\n" + "(type FutI (future i64))\n" + "(def async-bare ((f future)) -> future !actors f)\n" + "(def async-typed ((f (future i64))) -> FutI !actors f)\n" + "(def fn-empty-eff ((g (fn (i64) i64 ()))) -> (fn (i64) i64) g)\n" + "(def fn-pure-eff ((g (fn (i64) i64 !pure))) -> (fn (i64) i64 ()) g)\n" + "(def fn-io-eff ((g (fn (i64) i64 !io))) -> (fn (i64) i64 !io) g)\n" + "(def fn-pure-to-io ((g (fn (i64) i64))) -> (fn (i64) i64 !io) g)\n" + "(def (id-eff a !e) ((g (fn (a) a !e))) -> (fn (a) a !e) g)\n" + "(def- (eff-order !e) ((g (fn (i64) i64 (!e !io)))) -> (fn (i64) i64 (!io !e)) g)\n" + "(defun (run-eff a !e) ((g (fn (a) a !e)) (x a)) -> a !e x)\n" + "(defun-local (run-io-eff a !e) ((g (fn (a) a (!io !e))) (x a)) -> a (!io !e) (print x) x)\n" + "(def mk-adder () -> (fn (i64) i64)\n" + "  (lambda ((x i64)) -> i64 (if (and (>= x -1000) (< x 1000)) (+ x 1) 0)))\n" + "(def mk-id-lam () -> (fn (i64) i64) (lambda ((x i64)) x))\n" + "(def mk-mixed-lam () -> (fn (i64 str) i64) (lambda ((x i64) y) -> i64 x))\n" + "(def use-mixed-let () -> i64 (ensures (= result 1)) (let ((g (lambda ((x i64) y) -> i64 x))) 1))\n" + "(def mk-thread-lam () -> (fn (i64) i64)\n" + "  (lambda ((x i64)) -> i64 (if (and (>= x 0) (< x 100)) (->> x (+ 1)) 0)))\n");
}

/** Self-test table chunk 2/2 of xan-st-t7-types ok-src (source lines). */
// local
function xanStT7TypesOkSrc2(): unknown {
  return ("(def pair-val ((x i64)) -> (values i64 str) (values x \"ok\"))\n" + "(def use-bind-vc ((x i64)) -> i64\n" + "  (requires (and (>= x 0) (< x 100)))\n" + "  (ensures (= result (+ x 1)))\n" + "  (bind ((n i64) (s str)) (pair-val x) (+ n 1)))\n" + "(def use-mvlet-mixed ((x i64)) -> i64\n" + "  (requires (and (>= x 0) (< x 100)))\n" + "  (ensures (= result (+ x 2)))\n" + "  (mv-let (n (s str)) (pair-val x) (->> n (+ 2))))\n" + "(def divmod-v ((a i64) (b i64)) -> (values i64 i64)\n" + "  (requires (and (> b 0) (>= a 0) (< a 1000)))\n" + "  (values (/ a b) (mod a b)))\n" + "(def use-divmod ((a i64) (b i64)) -> i64\n" + "  (requires (and (> b 0) (< b 100) (>= a 0) (< a 1000)))\n" + "  (ensures (= result a))\n" + "  (bind ((q i64) (r i64)) (divmod-v a b) (+ (* q b) r)))\n" + "(def bind-opt-slot () -> i64\n" + "  (ensures (= result 10))\n" + "  (bind ((a i64) (b (? i64))) (values 10 nil) (if (null b) a (+ a b))))\n" + "(def cond-opt-fall ((x i64)) -> ((? i64) (or (null result) (> result 0)))\n" + "  (cond ((> x 0) x)))\n" + "(module t7m\n" + "  (export NumM wrap-m)\n" + "  (type NumM i64)\n" + "  (def (eff-m !e) ((g (fn (NumM) NumM !e)) (x NumM)) -> NumM !e x)\n" + "  (def wrap-m ((x NumM)) -> (tuple (? NumM) str)\n" + "    (bind ((a NumM) (s str)) (values x \"m\")\n" + "      (let ((f (lambda ((z NumM)) -> NumM z))) (vec a s)))))\n" + "(import t7m :as m7)\n" + "(def use-m7 ((x m7/NumM)) -> i64\n" + "  (ensures (= result 2))\n" + "  (vec-len (m7/wrap-m x)))\n" + "(def id-sb-uniq ((sb !strbuf)) -> !strbuf sb)\n" + "(def id-sb-bor ((sb &strbuf)) -> strbuf sb)\n" + "(def id-eb ((eb ext-bytes)) -> ext-bytes eb)\n" + "(def id-mb ((mb mut-bytes)) -> mut-bytes mb)\n" + "(def sb-nonnull ((sb strbuf)) -> bool (ensures (not result)) (null sb))\n" + "(def eb-nonnull ((eb ext-bytes)) -> bool (ensures (not result)) (null eb))\n" + "(def mb-nonnull ((mb mut-bytes)) -> bool (ensures (not result)) (null mb))\n" + "(def sb-pred-disjoint ((x (or strbuf i64))) -> i64 (ensures (= result (if (strbufp x) 1 0))) (if (strbufp x) 1 0))\n" + "(def eb-pred-disjoint ((x (or ext-bytes str))) -> i64 (ensures (= result (if (ext-bytes-p x) 1 0))) (if (ext-bytes-p x) 1 0))\n" + "(def mb-pred-disjoint ((x (or mut-bytes i64))) -> i64 (ensures (= result (if (mut-bytes-p x) 1 0))) (if (mut-bytes-p x) 1 0))\n");
}

/** Assemble the ok-src table of xan-st-t7-types from its ordered chunks. */
// local
function xanStT7TypesOkSrc(): unknown {
  return (xanStT7TypesOkSrc1() + xanStT7TypesOkSrc2());
}

/** Self-test table chunk 1/2 of xan-st-t7-types bad-srcs (list items). */
// local
function xanStT7TypesBadSrcs1(): unknown {
  return [
    "(def bad ((x ?)) -> i64 0)",
    "(def bad ((x (?))) -> i64 0)",
    "(def bad ((x (? i64 str))) -> i64 0)",
    "(def bad ((x (? !vec))) -> i64 0)",
    "(def bad ((x (? (!vec i64)))) -> i64 0)",
    "(type UV (!vec i64)) (def bad ((x (? UV))) -> i64 0)",
    "(type ? i64)",
    "(def bad ((x (? i64))) -> i64 (+ x 1))",
    "(def bad ((x (? i64))) -> bool (< x 10))",
    "(def bad ((x (? i64))) -> i64 x)",
    "(def bad ((b bool)) -> (? i64) b)",
    "(def bad ((x (? i64))) -> i64 (if (null x) (+ x 1) 0))",
    "(def bad ((x (? i64))) -> i64 (cond ((null x) (+ x 1)) (t 0)))",
    "(def bad ((v i64-vec) (i (? i64))) -> i64 (i64-vec-ref v i))",
    "(def bad ((v (? i64-vec))) -> i64 (i64-vec-len v))",
    "(def bad ((tp (? (tuple i64 str)))) -> i64 (vec-ref tp 0))",
    "(def bad () -> (? i64) (+ 1152921504606846975 1))",
    "(def bad ((tp tuple)) -> i64 0)",
    "(def bad ((tp (tuple))) -> i64 0)",
    "(def bad ((tp (tuple i64 !vec))) -> i64 0)",
    "(def bad ((tp (tuple (!vec i64)))) -> i64 0)",
    "(type UV (!vec i64)) (def bad ((tp (tuple i64 UV))) -> i64 0)",
    "(type tuple i64)",
    "(def bad ((tp (tuple i64 str))) -> i64 (vec-ref tp 2))",
    "(def bad ((tp (tuple i64 str))) -> i64 (vec-ref tp -1))",
    "(def bad ((tp (tuple i64 str)) (i i64)) -> i64 (requires (and (>= i 0) (< i 2))) (vec-ref tp i))",
    "(def bad ((tp (tuple i64 i64)) (i i64)) -> i64 (vec-ref tp i))",
    "(def bad () -> (tuple i64 str) (vec \"oops\" \"hi\"))",
    "(def bad () -> (tuple i64 str) #(\"oops\" \"hi\"))",
    "(def bad () -> (tuple i64 str) (vec 1))",
    "(def bad () -> (tuple i64 str) #(1 \"hi\" 3))",
    "(def bad ((tp (tuple i64 str))) -> i64 (ensures (= result 3)) (vec-len tp))",
    "(def bad () -> (tuple i64 str) (vec (+ 1152921504606846975 1) \"hi\"))",
    "(def bad-utd-tup ((v (vec i64))) -> (i64 (= result 0)) (bind ((tp (tuple i64 str))) (values (vec (vec-get-or v 0 0) \"hi\")) (if (> (vec-ref tp 0) 1152921504606846975) 1 0)))",
    "(def bad ((f future)) -> future f)",
    "(def bad ((f (future i64))) -> (future i64) f)",
    "(def bad ((f (? (future i64)))) -> i64 0)",
    "(def bad ((tp (tuple i64 (future str)))) -> i64 0)",
    "(def bad ((x i64)) -> i64 (force (future x)))",
    "(def bad ((x i64)) -> i64 (await (spawn-future x)))",
    "(def bad ((f (future))) -> i64 !actors 0)",
    "(def bad ((f (future i64 str))) -> i64 !actors 0)",
    "(def bad ((f (future !vec))) -> i64 !actors 0)",
    "(type UV (!vec i64)) (def bad ((f (future UV))) -> i64 !actors 0)",
    "(type future i64)",
    "(def bad ((g (fn (i64) i64 !e))) -> i64 0)",
    "(def bad ((g (fn (i64) i64 (!io !e)))) -> i64 0)",
    "(def bad ((x i64)) -> i64 !e x)",
    "(def (bad !e) ((g (fn (i64) i64 !other))) -> i64 0)",
    "(def (bad !e) ((x i64)) -> i64 !other x)",
    "(def bad ((g (fn (i64) i64 (!pure !io)))) -> i64 0)",
    "(def bad ((g (fn (i64) i64 (!pure)))) -> i64 0)",
    "(def bad ((g (fn (i64) i64 !vec))) -> i64 0)",
    "(def (bad !io) ((x i64)) -> i64 x)",
    "(def (bad !pure) ((x i64)) -> i64 x)",
    "(def (bad !vec) ((x i64)) -> i64 x)",
    "(def (bad !i64-vec) ((x i64)) -> i64 x)",
    "(def (bad !e !e) ((x i64)) -> i64 x)",
    "(def (bad !) ((x i64)) -> i64 x)",
    "(struct (S !io) (x i64))",
    "(data (D !vec) (Mk (x i64)))",
    "(type (Tz !e !e) (fn (i64) i64 !e))",
    "(def (bad !e) ((x !e)) -> !e x)",
    "(def bad ((g (fn (i64) i64 !io))) -> (fn (i64) i64) g)",
    "(def (bad !e) ((x i64)) -> i64 !e (ensures (= result x)) x)",
    "(def (ef !e) ((x i64)) -> i64 !e x) (def bad ((x i64)) -> i64 (ef x))",
    "(def bad () -> i64 (let ((g (lambda ((v !vec)) 0))) 0))",
    "(def bad () -> i64 (let ((g (lambda ((v (!vec i64))) -> i64 0))) 0))",
    "(type UV (!vec i64)) (def bad () -> i64 (let ((g (lambda ((v UV)) -> i64 0))) 0))",
    "(def bad () -> i64 !io (let ((g (lambda ((v !vec)) 0))) 0))",
    "(def bad () -> (fn (i64) str) (lambda ((x i64)) -> str x))",
    "(def bad () -> (fn (i64) i64) (lambda ((x i64)) -> i64 (+ x 1)))",
    "(def bad () -> (fn (i64) i64) (lambda ((x i64)) -> i64 (/ x 0)))",
    "(def bad () -> (fn (i64) i64) (lambda ((x i64) (x str)) -> i64 x))",
    "(def bad () -> (fn (i64) i64) (lambda ((x i64)) -> i64))",
    "(def bad () -> i64 (let ((g (lambda ((f (future i64))) -> i64 0))) 0))",
    "(def bad () -> i64 (let ((g (lambda ((h (fn (i64) i64 !e))) -> i64 0))) 0))",
    "(def bad () -> (values) 0)",
    "(def bad () -> i64 (values))",
    "(def bad () -> (values i64 !vec) (values 1 nil))",
    "(def bad () -> i64 (bind ((v !vec)) (values nil) 0))",
    "(def bad () -> i64 (mv-let ((v (!vec i64))) (values nil) 0))",
    "(type UV (!vec i64)) (def bad () -> i64 (bind ((v UV)) (values 1) 0))",
    "(def pair-v ((x i64)) -> (values i64 str) (values x \"ok\")) (def bad () -> i64 (bind ((a str) (b i64)) (pair-v 1) b))",
    "(def pair-v ((x i64)) -> (values i64 str) (values x \"ok\")) (def bad () -> i64 (bind ((a i64)) (pair-v 1) a))",
    "(def pair-v ((x i64)) -> (values i64 str) (values x \"ok\")) (def bad () -> i64 (bind ((a i64) (b str) (c i64)) (pair-v 1) a))",
    "(def pair-v ((x i64)) -> (values i64 str) (values x \"ok\")) (def bad () -> i64 (bind ((a i64) (a str)) (pair-v 1) 0))",
    "(def pair-v ((x i64)) -> (values i64 str) (values x \"ok\")) (def bad ((x i64)) -> i64 (requires (and (>= x 0) (< x 100))) (ensures (= result x)) (bind ((n i64) (s str)) (pair-v x) (+ n 1)))",
    "(def bad () -> (values i64 str) (values (+ 1152921504606846975 1) \"a\"))",
    "(def bad ((x (values i64 i64))) -> i64 0)",
    "(struct SVal (x (values i64 i64)))",
    "(data DVal (MkV (x (values i64 i64))))",
    "(def bad ((x (? (values i64 i64)))) -> i64 0)",
    "(def bad ((x (tuple (values i64 i64)))) -> i64 0)",
    "(def bad ((x (vec (values i64 i64)))) -> i64 0)",
    "(def bad () -> i64 (bind ((a (values i64 i64))) (values 1) 0))",
    "(def bad () -> i64 (let ((g (lambda ((x (values i64 i64))) 0))) 0))",
    "(type PR (values i64 i64)) (def bad ((x PR)) -> i64 0)",
    "(type PR (values i64 i64)) (struct SPR (x PR))",
    "(def bad () -> i64 (let ((p (values 1 42))) 0))",
    "(def pair-ii ((x i64)) -> (values i64 i64) (values x 42)) (def bad ((x i64)) -> i64 (let ((p (pair-ii x))) 0))",
    "(def (id a) ((x a)) -> a x) (def bad () -> i64 (bind (a b) (id (values 1 42)) a))"
  ];
}

/** Self-test table chunk 2/2 of xan-st-t7-types bad-srcs (list items). */
// local
function xanStT7TypesBadSrcs2(): unknown {
  return [
    "(def (id a) ((x a)) -> a x) (def pair-ii ((x i64)) -> (values i64 i64) (values x 42)) (def bad ((x i64)) -> i64 (bind (a b) (id (pair-ii x)) a))",
    "(def bad () -> i64 (match (values 1 42) (_ 0)))",
    "(def bad () -> i64 (case (values 1 42) (else 0)))",
    "(def pair-ii ((x i64)) -> (values i64 i64) (values x 42)) (def bad ((x i64)) -> i64 (bind ((a i64) (b i64)) (values (pair-ii x) 1) (+ a b)))",
    "(def pair-ii ((x i64)) -> (values i64 i64) (values x 42)) (def bad ((x i64)) -> (values i64 i64) (values (pair-ii x)))",
    "(def bad ((x i64)) -> (values i64 i64) (ensures (= 1 1)) (values x 42))",
    "(def c2-f1 ((tp (tuple i64 str))) -> (i64 (= result 0)) (if (> (vec-ref tp 0) 1152921504606846975) 1 0))",
    "(def c2-f2 ((tp (tuple i64 str))) -> (i64 (= result 1)) (if (equal (vec-ref tp 0) (vec-ref tp 0)) 1 0))",
    "(def c2-f3 ((tp (tuple i64 str))) -> i64 (fx+ (vec-ref tp 0) 0))",
    "(def c2-f4 ((tp (tuple (tuple i64 i64) str))) -> i64 (vec-len (vec-ref tp 0)))",
    "(def c2-f5 ((tp (tuple i64 i64)) (i i64)) -> (i64 (= result 0)) (requires (and (>= i 0) (< i 2))) (if (> (vec-ref tp i) 1152921504606846975) 1 0))",
    "(def take-t ((tp (tuple i64 str))) -> i64 (vec-len tp)) (def c2-ex-call ((v (vec i64))) -> i64 (take-t (vec (vec-get-or v 0 0) \"hi\")))",
    "(def c2-ex-ret ((v (vec i64))) -> (tuple i64 str) (vec (vec-get-or v 0 0) \"hi\"))",
    "(def c2-ex-ens ((tp (tuple i64 str))) -> (tuple i64 str) (ensures (equal (vec-ref result 0) (vec-ref result 0))) tp)",
    "(struct STup (tp (tuple i64 str))) (def c2-ex-struct-mk ((v (vec i64))) -> STup (make-STup (vec (vec-get-or v 0 0) \"hi\")))",
    "(struct STup (tp (tuple i64 str))) (def c2-ex-struct-get ((s STup)) -> i64 (vec-len (STup-tp s)))",
    "(def take-opt ((x (? i64))) -> i64 (if (null x) 0 x)) (def c3-ovf () -> i64 (take-opt (+ 1152921504606846975 1)))",
    "(def take-opt ((x (? i64))) -> i64 (if (null x) 0 x)) (def c3-utd-arg ((v (vec i64))) -> i64 (take-opt (vec-get-or v 0 0)))",
    "(def c3-utd-ret ((v (vec i64))) -> (? i64) (vec-get-or v 0 0))",
    "(def c3-utd-lam ((v (vec i64))) -> (fn () (? i64)) (lambda () -> (? i64) (vec-get-or v 0 0)))",
    "(struct SOpt (x (? i64))) (def c3-struct-ovf () -> SOpt (make-SOpt (+ 1152921504606846975 1)))",
    "(def c4-def () -> (values i64) (+ 1152921504606846975 1))",
    "(def c4-def-v () -> (values i64) (values (+ 1152921504606846975 1)))",
    "(def c4-lam () -> (fn () (values i64)) (lambda () -> (values i64) (+ 1152921504606846975 1)))",
    "(def c4-opt () -> (values (? i64)) (+ 1152921504606846975 1))",
    "(def c5-lam-exp () -> (fn () (values i64 str)) (lambda () -> (values i64 str) (values (+ 1152921504606846975 1) \"a\")))",
    "(def c5-lam-inf () -> i64 (let ((g (lambda () (values (+ 1152921504606846975 1) 0)))) 0))",
    "(def c5-lam-opt () -> (fn () (values (? i64) str)) (lambda () -> (values (? i64) str) (values (+ 1152921504606846975 1) \"a\")))",
    "(def (id-mv a) ((x a)) -> (values a i64) (values x 0)) (def c6-mv ((v (vec i64))) -> (i64 (= result 0)) (bind (m k) (id-mv (vec-get-or v 0 0)) (if (> m 1152921504606846975) 1 0)))",
    "(def (rmv a) ((n i64) (x a)) -> (values a i64) (requires (>= n 0)) (decreases n) (if (= n 0) (values x 0) (rmv (- n 1) x))) (def c6-rmv ((v (vec i64))) -> (i64 (= result 0)) (bind (m k) (rmv 1 (vec-get-or v 0 0)) (if (> m 1152921504606846975) 1 0)))",
    "(def (id-opt a) ((x a)) -> (? a) x) (def c6-opt ((v (vec i64))) -> (i64 (= result 0)) (let ((o (id-opt (vec-get-or v 0 0)))) (if (null o) 0 (if (> o 1152921504606846975) 1 0))))",
    "(def (ropt a) ((n i64) (x a)) -> (? a) (requires (>= n 0)) (decreases n) (if (= n 0) x (ropt (- n 1) x))) (def c6-ropt ((v (vec i64))) -> (i64 (= result 0)) (let ((o (ropt 1 (vec-get-or v 0 0)))) (if (null o) 0 (if (> o 1152921504606846975) 1 0))))",
    "(def (id-tup a) ((x a)) -> (tuple a i64) (vec x 0)) (def c6-tup ((v (vec i64))) -> (i64 (= result 0)) (let ((tp (id-tup (vec-get-or v 0 0)))) (if (> (vec-ref tp 0) 1152921504606846975) 1 0)))",
    "(def (rtup a) ((n i64) (x a)) -> (tuple a i64) (requires (>= n 0)) (decreases n) (if (= n 0) (vec x 0) (rtup (- n 1) x))) (def c6-rtup ((v (vec i64))) -> (i64 (= result 2)) (vec-len (rtup 1 (vec-get-or v 0 0))))",
    "(def h1-bool () -> i64 (let ((g (lambda ((b bool)) b))) 0))",
    "(def h1-int () -> i64 (let ((g (lambda ((v (vec i64))) (vec-get-or v 0 0)))) 0))",
    "(def h1-mv () -> i64 (let ((g (lambda ((v (vec i64))) (values (vec-get-or v 0 0) 0)))) 0))",
    "(def h2-ret ((b (? bool))) -> (? bool) b)",
    "(def h2-eq ((b (? bool))) -> (i64 (= result 1)) (if (null b) 1 (if (eq b t) 1 (if b 0 1))))",
    "(struct SB (flag (? bool))) (def h2-st-ret ((s SB)) -> (? bool) (SB-flag s))",
    "(struct SB (flag (? bool))) (def h2-st-eq ((s SB)) -> (i64 (= result 1)) (let ((f (SB-flag s))) (if (null f) 1 (if (eq f t) 1 (if f 0 1)))))",
    "(struct SFut (f (future i64))) (def h3-s ((s SFut)) -> SFut s)",
    "(struct SFut (f (future i64))) (struct OuterF (s SFut)) (def h3-nested ((o OuterF)) -> OuterF o)",
    "(data DFut (DFNone) (DFSome (f (future i64)))) (def h3-d ((d DFut)) -> DFut d)",
    "(data DFut (DFNone) (DFSome (f (future i64)))) (def h3-ctor () -> i64 (let ((d (DFNone))) 0))",
    "(module m2sh (def bad () -> i64 (let ((lambda 1)) (lambda 2))))",
    "(module m2sh2 (def bad () -> i64 (let ((bind 1)) (bind 2))))",
    "(def m3-pure-bare () -> i64 (let ((g (lambda ((x i64)) -> !vec x))) 0))",
    "(def m3-pure-param () -> i64 (let ((g (lambda ((x i64)) -> (!vec i64) x))) 0))",
    "(type UV (!vec i64)) (def m3-pure-alias () -> i64 (let ((g (lambda ((x i64)) -> UV x))) 0))",
    "(def m3-eff-bare () -> i64 !io (let ((g (lambda ((x i64)) -> !vec x))) 0))",
    "(def m3-eff-param () -> i64 !io (let ((g (lambda ((x i64)) -> (!vec i64) x))) 0))",
    "(type UV (!vec i64)) (def m3-eff-alias () -> i64 !io (let ((g (lambda ((x i64)) -> UV x))) 0))",
    "(def launder-v1 ((v (vec i64))) -> (values i64) (vec-get-or v 0 0)) (def bad-v1 ((v (vec i64))) -> (i64 (= result 0)) (if (> (launder-v1 v) 1152921504606846975) 1 0))",
    "(def launder-mv ((n i64) (v (vec i64))) -> (values i64 i64) (requires (>= n 0)) (decreases n) (if (= n 0) (values (vec-get-or v 0 0) 0) (launder-mv (- n 1) v))) (def bad-mv ((v (vec i64))) -> (i64 (= result 0)) (bind ((x i64) (y i64)) (launder-mv 0 v) (if (> x 1152921504606846975) 1 0)))",
    "(def bad-lam-unann-param () -> (fn (i64) i64) (lambda (x) -> i64 (if (> x 1152921504606846975) (/ 1 0) 0)))",
    "(def bad-lam-unann-ret ((v (vec i64))) -> (fn () i64) (lambda () (vec-get-or v 0 0)))",
    "(def bad-bang-eb ((x !ext-bytes)) -> !ext-bytes x)",
    "(def bad-bang-mb ((x !mut-bytes)) -> !mut-bytes x)",
    "(type strbuf i64)",
    "(type ext-bytes i64)",
    "(type mut-bytes i64)",
    "(def (bad-eff-sb !strbuf) ((x i64)) -> i64 x)",
    "(def bad-mb-mut ((m mut-bytes)) -> i64 (mut-bytes-set-u8! m 0 1))",
    "(def bad-eb-wrap ((h i64)) -> ext-bytes (ffi-ext-bytes-wrap h))",
    "(def bad-pat-eb ((v any)) -> i64 (match v ((: x ext-bytes) 1) (_ 0)))",
    "(def bad-pat-mb ((v any)) -> i64 (match v ((: x mut-bytes) 1) (_ 0)))"
  ];
}

/** Assemble the bad-srcs table of xan-st-t7-types from its ordered chunks. */
// local
function xanStT7TypesBadSrcs(): unknown {
  return append(xanStT7TypesBadSrcs1(), xanStT7TypesBadSrcs2());
}

/** Test 14: T7 typing and effect parity ((? T), (tuple ...), future/(future T), 3-arg fn & !e, typed lambda, values + bind/mv-let). */
/** @caps !io */
export function xanStT7Types(): unknown {
  const okSrc = xanStT7TypesOkSrc();
  const okR = xanVerifySource(okSrc);
  const badSrcs = xanStT7TypesBadSrcs();
  const badR = xanStAllRejected(badSrcs, 0n);
  const eqM1 = xanVerifyOptEquiv("(def opt-inc ((x (? i64))) -> i64 (requires (not (null x)) (>= x 0) (< x 100)) (fx* x 2))", "(def opt-inc ((x (? i64))) -> i64 (requires (not (null x)) (>= x 0) (< x 100)) (fxshl x 1))");
  const ok = (al_truthy(head(okR)) ? (al_truthy(head(badR)) ? head(eqM1) : null) : null);
  return xanStReport("t7-types-values-nullable-tuple-lambda-eff", ok, (al_truthy(ok) ? (xanStVstats(tail(okR)) + " " + xanStRejCount(badR, badSrcs) + " equiv_m1=ok") : ((head(okR) === null) ? ("positive suite failed: " + tail(okR)) : ((head(eqM1) === null) ? ("M1 equiv failed: " + tail(eqM1)) : tail(badR)))));
}

/** True for an exact borrow head name (lowercased), never a prefix: `&rest` and `&open` are not borrows. */
export function xanT18cBorHeadP(s: unknown): boolean {
  return (
    stringp(s) &&
    (
      al_equal(s, "&vec") ||
      (
        al_equal(s, "&map") ||
        (
          al_equal(s, "&record") ||
          (
            al_equal(s, "&strbuf") ||
            (
              al_equal(s, "&i64-vec") ||
              (
                al_equal(s, "&f64-vec") ||
                (al_equal(s, "&f32-vec") || (al_equal(s, "&i32-vec") || al_equal(s, "&u8-vec")))
              )
            )
          )
        )
      )
    )
  );
}

/** The base type of a borrow type (`(&vec T)` -> `(vec T)`, `&strbuf` -> `strbuf`); any other type unchanged. */
export function xanT18cEraseType(ty: unknown): unknown {
  if ((symbolp(ty) && (!(ty === null)) && al_truthy(xanT18cBorHeadP(stringDowncase(al_str(ty)))))) {
    return stringToSymbol(al_sub(al_str(ty), 1n, al_len(al_str(ty))));
  } else if ((pairp(ty) &&
    symbolp(head(ty)) &&
    (!(head(ty) === null)) &&
    al_truthy(xanT18cBorHeadP(stringDowncase(al_str(head(ty))))))) {
    return cons(stringToSymbol(al_sub(al_str(head(ty)), 1n, al_len(al_str(head(ty))))), tail(ty));
  } else {
    return ty;
  }
}

/** Reverses `acc` in front of an (improper) tail. */
export function xanT18cRevTail(acc: unknown, tail_2: unknown): unknown {
  if ((acc === null)) {
    return tail_2;
  } else {
    return xanT18cRevTail(tail(acc), cons(head(acc), tail_2));
  }
}

/** A parameter list with the top-level type of every `(name Type ...)` parameter erased. */
export function xanT18cEraseParams(ps: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return xanT18cRevTail(acc, ps);
  } else {
    const p = head(ps);
    return xanT18cEraseParams(tail(ps), cons(
      (
        (pairp(p) && pairp(tail(p)))
          ? cons(head(p), cons(xanT18cEraseType(head(tail(p))), tail(tail(p))))
          : p
      ),
      acc
    ));
  }
}

/** One top-level form with borrow parameter types erased (`def` / `def-` and long forms; `module` bodies). */
export function xanT18cEraseForm(f: unknown): unknown {
  if ((!(pairp(f) && symbolp(head(f)) && (!(head(f) === null)) && pairp(tail(f))))) {
    return f;
  } else {
    const h = stringDowncase(al_str(head(f)));
    if (((al_equal(h, "def") ||
        al_equal(h, "def-") ||
        al_equal(h, "defun") ||
        al_equal(h, "defun-local")) &&
      pairp(tail(tail(f))))) {
      return cons(
        head(f),
        cons(head(tail(f)), cons(xanT18cEraseParams(head(tail(tail(f))), null), tail(tail(tail(f)))))
      );
    } else if (al_equal(h, "module")) {
      return cons(head(f), cons(head(tail(f)), xanT18cEraseForms(tail(tail(f)), null)));
    } else {
      return f;
    }
  }
}

/** Every top-level form with borrow parameter types erased. */
export function xanT18cEraseForms(forms: unknown, acc: unknown): unknown {
  if ((!pairp(forms))) {
    return xanT18cRevTail(acc, forms);
  } else {
    return xanT18cEraseForms(tail(forms), cons(xanT18cEraseForm(head(forms)), acc));
  }
}

/**
 * Wave-T18 suite: a contract over `&` borrow parameters verifies with the same VC and certificate counts as its
 * base-type twin, the two are certified equivalent, and a borrow type outside a parameter fails closed.
 */
/** @caps (!io !try) */
export function xanStT18cBorrows(): unknown {
  const sb = "(def f ((v (&vec i64)) (m (&map str i64))) -> i64 (ensures (>= result 0)) (len v))";
  const sp = "(def f ((v (vec i64)) (m (map str i64))) -> i64 (ensures (>= result 0)) (len v))";
  const rb = xanVerifySource(sb);
  const rp = xanVerifySource(sp);
  const eq = xanVerifyOptEquiv(sb, sp);
  const rf = xanVerifySource("(struct S (a (&vec i64)))\n(def g ((s S)) -> i64 1)");
  const rl = xanVerifySource("(def h ((v (list (&vec i64)))) -> i64 1)");
  const ok = (
    al_truthy(head(rb))
      ? (
        al_truthy(head(rp))
          ? (
            al_equal(al_at(tail(rb), 3n), al_at(tail(rp), 3n))
              ? (
                al_equal(al_at(tail(rb), 4n), al_at(tail(rp), 4n))
                  ? (al_truthy(head(eq)) ? (al_bool((head(rf) === null)) && al_bool((head(rl) === null))) : null)
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
  return xanStReport("t18c-borrows", ok, ((!al_truthy(head(rb))) ? ("borrow positive failed: " + al_str(tail(rb))) : ((!al_truthy(head(rp))) ? ("base twin failed: " + al_str(tail(rp))) : ((!al_truthy(head(eq))) ? ("borrow erasure not certified equivalent: " + al_str(tail(eq))) : (al_truthy(head(rf)) ? "a borrow struct field was accepted" : (al_truthy(head(rl)) ? "a nested borrow type was accepted" : ((!al_truthy(ok)) ? "VC or certificate counts differ from the base-type twin" : ("vcs=" + al_str(al_at(tail(rb), 3n)) + " kernel_certs=" + al_str(al_at(tail(rb), 4n)) + " equiv=1/1 rejected=2/2"))))))));
}

