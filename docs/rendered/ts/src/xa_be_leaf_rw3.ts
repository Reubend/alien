// [Alien pure view (ts) | 49 fns, 0 structs | 0 effectful]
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Analysis AV of operand o at the block defining-or-using name bn (via the current ref analysis an). */
export function xaBeLeafRwAv(an: unknown, bn: unknown, o: unknown): unknown {
  const bi = xaBeLeafIvBidx(an, bn);
  if ((bi === null)) {
    return xaBeLeafIvTop();
  } else {
    return xaBeLeafIvAt(an, bi, o);
  }
}

/**
 * Cold reread instruction of an R3 cold block `cb`: either `((call.rt ...))` or `((= c (h.const (i k))) (call.rt ... c))`
 * where the cold-sunk pure fixnum offset constant `c` is used solely as the call's offset operand.
 */
export function xaBeLeafRwR3ColdCall(ref: unknown, cb: unknown): unknown {
  const ci = ((al_truthy(cb) && al_truthy(xaBeLeafRwColdP(cb))) ? xaBeLeafRbInsts(cb) : null);
  if ((pairp(ci) && (tail(ci) === null) && (xaListLen(xaAirInstArgs(head(ci))) === 3n))) {
    return head(ci);
  } else if ((pairp(ci) && pairp(tail(ci)) && (tail(tail(ci)) === null))) {
    const c0 = head(ci);
    const call = nth(1n, ci);
    const ds = xaAirInstDsts(c0);
    const cn = ((pairp(ds) && (tail(ds) === null)) ? xaAirVDstName(head(ds)) : null);
    const a0 = (al_equal(xaBeLeafRwOp(c0), "h.const") ? xaBeLeafRwArg(c0, 0n) : null);
    if ((al_truthy(cn) &&
      (xaListLen(xaAirInstArgs(c0)) === 1n) &&
      pairp(a0) &&
      al_eq(head(a0), sym("imm-i")) &&
      numberp(nth(1n, a0)) &&
      al_truthy(xaBeLeafIvFixP(nth(1n, a0))) &&
      (xaListLen(xaAirInstArgs(call)) === 3n) &&
      al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(call, 2n), cn)) &&
      (xaBeLeafRwNuses(ref, cn) === 1n))) {
      return call;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Match the R3 transaction at join block jn: `(L O C sym w ld lb fits-names pv offv)` or nil. */
export function xaBeLeafRwR3Match(ref: unknown, jn: unknown): unknown {
  const jb = xaBeLeafRwBlk(ref, jn);
  const rs = (al_truthy(jb) ? xaBeLeafRwRefsTo(ref, jn) : null);
  const two = (
    al_truthy(jb)
      ? (al_bool((xaListLen(xaBeLeafRbParams(jb)) === 1n)) && al_bool((xaListLen(rs) === 2n)))
      : null
  );
  const c1 = (al_truthy(two) ? xaBeLeafRwBlk(ref, nth(0n, head(rs))) : null);
  const coldFirst = (al_truthy(c1) ? xaBeLeafRwColdP(c1) : null);
  const cn = (al_truthy(two) ? nth(0n, (al_truthy(coldFirst) ? head(rs) : nth(1n, rs))) : null);
  const on = (al_truthy(two) ? nth(0n, (al_truthy(coldFirst) ? nth(1n, rs) : head(rs))) : null);
  const cb = (al_truthy(cn) ? xaBeLeafRwBlk(ref, cn) : null);
  const call = xaBeLeafRwR3ColdCall(ref, cb);
  const sym_2 = (al_truthy(call) ? xaBeLeafRwRtSym(call) : "");
  const crs = (al_truthy(cn) ? xaBeLeafRwRefsTo(ref, cn) : null);
  const ln = (
    (pairp(crs) && (tail(crs) === null) && (nth(1n, head(crs)) === 2n))
      ? nth(0n, head(crs))
      : null
  );
  if ((al_truthy(ln) &&
    al_truthy(call) &&
    (al_equal(sym_2, "rt_ffi_read_i64") || al_equal(sym_2, "rt_ffi_read_u64_be")) &&
    al_truthy(xaBeLeafRwSingleEntryP(ref, on, ln, 1n)) &&
    al_truthy(xaBeLeafRwSingleEntryP(ref, cn, ln, 2n)) &&
    al_equal(xaBeLeafRwJumpTgt(xaBeLeafRbTerm(cb), xaBeLeafRwD0(call)), jn))) {
    return xaBeLeafRwR3MatchLoad(ref, jn, ln, on, cn, sym_2, call);
  } else {
    return null;
  }
}

/** Match the load block ln, the exact pure `ffok_` arm on, the fits test and the load/address/endian flow. */
export function xaBeLeafRwR3MatchLoad(ref: unknown, jn: unknown, ln: unknown, on: unknown, cn: unknown, sym_2: unknown, call: unknown): unknown {
  const signedP = al_equal(sym_2, "rt_ffi_read_i64");
  const lb = xaBeLeafRwBlk(ref, ln);
  const lta = xaAirTermArgs(xaBeLeafRbTerm(lb));
  const fits = (al_equal(xaBeLeafRwTop(lb), "br") ? xaBeLeafRwVname(head(lta)) : null);
  const fi = (al_truthy(fits) ? xaBeLeafRwDinst(ref, fits) : null);
  const ob = xaBeLeafRwBlk(ref, on);
  const oi = xaBeLeafRbInsts(ob);
  const x = xaBeLeafRwFfokX(ref, oi, signedP);
  const w = ((fi === null) ? null : (al_truthy(signedP) ? xaBeLeafRwFitsI64W(ref, fi, head(oi)) : ((al_equal(xaBeLeafRwOp(fi), "l.ult") &&
    al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(fi, 1n), 1152921504606846976n))) ? xaBeLeafRwVname(xaBeLeafRwArg(fi, 0n)) : null)));
  const ld = ((w === null) ? null : (al_truthy(signedP) ? w : (() => {
    const bs = xaBeLeafRwDop(ref, w, "l.bswap");
    if (al_truthy(bs)) {
      return xaBeLeafRwVname(xaBeLeafRwArg(bs, 0n));
    } else {
      return null;
    }
  })()));
  const u64ArmOk = (
    al_truthy(signedP)
      ? signedP
      : (al_truthy(x) ? xaBeLeafRwVarP(xaBeLeafRwArg(head(oi), 0n), w) : null)
  );
  if ((al_truthy(x) &&
    al_truthy(w) &&
    al_truthy(ld) &&
    al_truthy(u64ArmOk) &&
    al_truthy(xaBeLeafRwJumpTgt(xaBeLeafRbTerm(ob), x)) &&
    al_equal(xaBeLeafRwJumpTgt(xaBeLeafRbTerm(ob), x), jn) &&
    (nth(2n, nth(1n, lta)) === null) &&
    (nth(2n, nth(2n, lta)) === null))) {
    return [ln, on, cn, sym_2, w, ld, fits, xaBeLeafRwArg(call, 1n), xaBeLeafRwArg(call, 2n)];
  } else {
    return null;
  }
}

/**
 * The `ffok_` arm body is EXACTLY `(= x (l.fix.word h))` (i64) or `(= h' (l.shl w 3)) (= x (l.fix.word h'))` (u64-be);
 * returns x or nil (the `tag0` attribute is never trusted).
 */
export function xaBeLeafRwFfokX(ref: unknown, oi: unknown, signedP: unknown): unknown {
  if ((al_truthy(signedP) &&
    pairp(oi) &&
    (tail(oi) === null) &&
    al_equal(xaBeLeafRwOp(head(oi)), "l.fix.word"))) {
    return xaBeLeafRwD0(head(oi));
  } else if (((!al_truthy(signedP)) &&
    pairp(oi) &&
    pairp(tail(oi)) &&
    (tail(tail(oi)) === null) &&
    al_equal(xaBeLeafRwOp(head(oi)), "l.shl") &&
    al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(head(oi), 1n), 3n)) &&
    al_equal(xaBeLeafRwOp(nth(1n, oi)), "l.fix.word") &&
    al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(nth(1n, oi), 0n), xaBeLeafRwD0(head(oi)))))) {
    return xaBeLeafRwD0(nth(1n, oi));
  } else {
    return null;
  }
}

/** `rt_ffi_read_i64` fits test `(l.eq (l.sar h 3) w)` with `h = (l.shl w 3)` that the `ffok_` fix.word boxes; returns w. */
export function xaBeLeafRwFitsI64W(ref: unknown, fi: unknown, fx: unknown): unknown {
  const s = (
    al_equal(xaBeLeafRwOp(fi), "l.eq")
      ? xaBeLeafRwDop(ref, xaBeLeafRwVname(xaBeLeafRwArg(fi, 0n)), "l.sar")
      : null
  );
  const h = (
    (al_truthy(s) && al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(s, 1n), 3n)))
      ? xaBeLeafRwDop(ref, xaBeLeafRwVname(xaBeLeafRwArg(s, 0n)), "l.shl")
      : null
  );
  const w = (
    (al_truthy(h) && al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(h, 1n), 3n)))
      ? xaBeLeafRwVname(xaBeLeafRwArg(h, 0n))
      : null
  );
  if ((al_truthy(w) &&
    al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(fi, 1n), w)) &&
    al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(fx, 0n), xaBeLeafRwVname(xaBeLeafRwArg(s, 0n)))))) {
    return w;
  } else {
    return null;
  }
}

/**
 * Address flow of load ld: `(base-word offset-word-or-nil disp-n)` for `(l.load i64 ptr d)` / `(l.loadx i64 ptr off 1 0)`
 * with `ptr = (l.i64.to.ptr (l.shr wp 3))` carrying `("cap" "ffi")`, or nil.
 */
export function xaBeLeafRwLoadAddr(ref: unknown, ld: unknown): unknown {
  const li = xaBeLeafRwDinst(ref, ld);
  const op = (al_truthy(li) ? xaBeLeafRwOp(li) : "");
  const pi = (
    (al_truthy(li) &&
      al_truthy(xaBeLeafOpTyP(xaBeLeafRwArg(li, 0n), "i64")) &&
      al_equal(xaBeLeafRwDty(li), "i64"))
      ? xaBeLeafRwDop(ref, xaBeLeafRwVname(xaBeLeafRwArg(li, 1n)), "l.i64.to.ptr")
      : null
  );
  const cap = (al_truthy(pi) ? xaAirVGetAttr(xaAirInstAttrs(pi), "cap") : null);
  const bi = (
    (al_truthy(pi) && al_truthy(cap) && al_equal(al_str(tail(cap)), "ffi"))
      ? xaBeLeafRwDop(ref, xaBeLeafRwVname(xaBeLeafRwArg(pi, 0n)), "l.shr")
      : null
  );
  const wp = (
    (al_truthy(bi) && al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(bi, 1n), 3n)))
      ? xaBeLeafRwVname(xaBeLeafRwArg(bi, 0n))
      : null
  );
  if ((wp === null)) {
    return null;
  } else if ((al_equal(op, "l.load") &&
    (xaListLen(xaAirInstArgs(li)) === 3n) &&
    pairp(xaBeLeafRwArg(li, 2n)) &&
    al_eq(head(xaBeLeafRwArg(li, 2n)), sym("imm-i")))) {
    return [wp, null, nth(1n, xaBeLeafRwArg(li, 2n))];
  } else if ((al_equal(op, "l.loadx") &&
    (xaListLen(xaAirInstArgs(li)) === 5n) &&
    al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(li, 3n), 1n)) &&
    al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(li, 4n), 0n)))) {
    const oi = xaBeLeafRwDop(ref, xaBeLeafRwVname(xaBeLeafRwArg(li, 2n)), "l.sar");
    if ((al_truthy(oi) && al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(oi, 1n), 3n)))) {
      return [wp, xaBeLeafRwVname(xaBeLeafRwArg(oi, 0n)), null];
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Nontrapping-read proof (N1)-(N3) at the load block (N0 is Invariant I1): tag-0 base and offset words, base
 * `lo >= 8`, and an exact sum inside `[8, 2^63 - 8]` or a dominating positive `l.add` of congruent words.
 */
export function xaBeLeafRwR3SafeP(ref: unknown, an: unknown, m: unknown): unknown {
  const ld = nth(5n, m);
  const lbn = head(xaBeLeafRwDef(ref, ld));
  const ad = xaBeLeafRwLoadAddr(ref, ld);
  const cfg = (an.get("cfg") ?? null);
  const pv = nth(7n, m);
  const ov = nth(8n, m);
  const pvn = xaBeLeafRwVname(pv);
  const ovn = xaBeLeafRwVname(ov);
  const oc = (al_truthy(ovn) ? xaBeLeafRwDop(ref, ovn, "h.const") : null);
  const cn = (
    (al_truthy(oc) &&
      pairp(xaBeLeafRwArg(oc, 0n)) &&
      al_eq(head(xaBeLeafRwArg(oc, 0n)), sym("imm-i")))
      ? nth(1n, xaBeLeafRwArg(oc, 0n))
      : null
  );
  const addrOk = (
    al_truthy(ad)
      ? (
        al_truthy(pvn)
          ? (
            al_truthy(ovn)
              ? (
                al_equal(xaBeLeafIvCkey(cfg, nth(0n, ad)), xaBeLeafIvVkey(cfg, pvn))
                  ? (
                    (nth(1n, ad) === null)
                      ? (al_truthy(cn) ? (al_truthy(xaBeLeafIvFixP(cn)) ? al_bool((cn === nth(2n, ad))) : null) : null)
                      : al_equal(xaBeLeafIvCkey(cfg, nth(1n, ad)), xaBeLeafIvVkey(cfg, ovn))
                  )
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
  const awp = (al_truthy(addrOk) ? xaBeLeafRwAv(an, lbn, [sym("var"), nth(0n, ad)]) : null);
  const awo = ((!al_truthy(addrOk)) ? null : ((nth(1n, ad) === null) ? xaBeLeafIvConst((8n * cn)) : xaBeLeafRwAv(an, lbn, [sym("var"), nth(1n, ad)])));
  return (
    al_truthy(addrOk)
      ? (
        al_truthy(xaBeLeafIvZ(awp))
          ? (
            al_truthy(xaBeLeafIvZ(awo))
              ? (
                (xaBeLeafIvLo(awp) >= 8n)
                  ? (
                    (((xaBeLeafIvLo(awp) + xaBeLeafIvLo(awo)) >= 8n) &&
                      ((xaBeLeafIvHi(awp) + xaBeLeafIvHi(awo)) <= (xaBeLeafIvP63() - 8n)))
                      ? true
                      : xaBeLeafRwSumGuardP(ref, an, lbn, nth(0n, ad), nth(1n, ad), ((nth(1n, ad) === null) ? (8n * cn) : null))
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
 * True when some `(= s (l.add a b))` with a congruent to the base word and b congruent to the offset word (or the
 * immediate 8n), defined in a block that DOMINATES the load block, has `S(s) lo > 0` at the load block (a surviving
 * dominating `(l.gt sum 0)` true edge). A sum computed in a sibling block carries that block's path refinement (for
 * example `off > 0`), which never holds at a load the sibling does not dominate (Neon R1 CRITICAL-4).
 */
export function xaBeLeafRwSumGuardP(ref: unknown, an: unknown, lbn: unknown, wp: unknown, wo: unknown, k: unknown): unknown {
  return xaBeLeafRwSumGuardNs(ref, an, lbn, wp, wo, k, (ref.get("order") ?? null));
}

export function xaBeLeafRwSumGuardNs(ref: unknown, an: unknown, lbn: unknown, wp: unknown, wo: unknown, k: unknown, ns: unknown): unknown {
  if ((ns === null)) {
    return null;
  } else if ((al_truthy((() => {
      const bidx = xaBeLeafIvBidx(an, head(ns));
      const lidx = xaBeLeafIvBidx(an, lbn);
      return (
        al_truthy(bidx)
          ? (al_truthy(lidx) ? xaBeLeafIvDomP((an.get("idom") ?? null), bidx, lidx) : null)
          : null
      );
    })()) &&
    al_truthy(xaBeLeafRwSumGuardIs(ref, an, lbn, wp, wo, k, xaBeLeafRbInsts(xaBeLeafRwBlk(ref, head(ns))))))) {
    return true;
  } else {
    return xaBeLeafRwSumGuardNs(ref, an, lbn, wp, wo, k, tail(ns));
  }
}

export function xaBeLeafRwSumGuardIs(ref: unknown, an: unknown, lbn: unknown, wp: unknown, wo: unknown, k: unknown, is: unknown): unknown {
  if ((is === null)) {
    return null;
  } else if (al_truthy((() => {
    const i = head(is);
    const cfg = (an.get("cfg") ?? null);
    const a = xaBeLeafRwArg(i, 0n);
    const b = xaBeLeafRwArg(i, 1n);
    return (
      al_equal(xaBeLeafRwOp(i), "l.add")
        ? (
          al_truthy(xaBeLeafRwVname(a))
            ? (
              al_equal(xaBeLeafIvCkey(cfg, xaBeLeafRwVname(a)), xaBeLeafIvCkey(cfg, wp))
                ? (
                  al_truthy((
                    (wo === null)
                      ? xaBeLeafRwImmP(b, k)
                      : (
                        al_truthy(xaBeLeafRwVname(b))
                          ? al_equal(xaBeLeafIvCkey(cfg, xaBeLeafRwVname(b)), xaBeLeafIvCkey(cfg, wo))
                          : null
                      )
                  ))
                    ? al_bool((xaBeLeafIvLo(xaBeLeafRwAv(an, lbn, [sym("var"), xaBeLeafRwD0(i)])) > 0n))
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
  })())) {
    return true;
  } else {
    return xaBeLeafRwSumGuardIs(ref, an, lbn, wp, wo, k, tail(is));
  }
}

/**
 * Classify the reads of the join parameter r: `ret`, edge arguments into pass-through parameters, the exact
 * `-> int` return-guard exemption, an R4 diamond head, or the cold `rt_w1d_val_to_low_u64` arm of an R4 diamond (each
 * head is then re-matched exactly by the collapse, and the empty-closure check rejects any arm left uncollapsed).
 * Returns `(guards words tags)` (the R4 heads' tags, swept with their compares after the collapse) or 'fail.
 */
export function xaBeLeafRwR3Closure(ref: unknown, pset: unknown, r: unknown, ss: unknown, gs: unknown, ws: unknown): unknown {
  return xaBeLeafRwR3ClosureT(ref, pset, r, ss, gs, ws, null);
}

export function xaBeLeafRwR3ClosureT(ref: unknown, pset: unknown, r: unknown, ss: unknown, gs: unknown, ws: unknown, ts: unknown): unknown {
  if ((ss === null)) {
    return [gs, ws, ts];
  } else {
    const s = head(ss);
    const i = nth(2n, s);
    if (al_truthy(xaBeLeafRwEdgeSiteP(ref, s, r, pset))) {
      return xaBeLeafRwR3ClosureT(ref, pset, r, tail(ss), gs, ws, ts);
    } else if ((al_eq(nth(1n, s), sym("term")) && al_equal(al_str(xaAirTermOp(i)), "ret"))) {
      return xaBeLeafRwR3ClosureT(ref, pset, r, tail(ss), gs, ws, ts);
    } else if ((al_eq(nth(1n, s), sym("inst")) &&
      al_equal(xaBeLeafRwOp(i), "call.rt") &&
      al_equal(xaBeLeafRwRtSym(i), "rt_w1d_val_to_low_u64"))) {
      return xaBeLeafRwR3ClosureT(ref, pset, r, tail(ss), gs, ws, ts);
    } else if ((al_eq(nth(1n, s), sym("inst")) && al_equal(xaBeLeafRwOp(i), "l.val.bits"))) {
      const w = xaBeLeafRwD0(i);
      const g = xaBeLeafRwIntGuard(ref, w);
      const wt = xaBeLeafRwU64W(ref, w, xaBeLeafRwSites(ref, w), null);
      if (((g === null) && al_eq(wt, sym("fail")))) {
        return sym("fail");
      } else {
        return xaBeLeafRwR3ClosureT(ref, pset, r, tail(ss), (al_truthy(g) ? cons(g, gs) : gs), cons(w, ws), (al_eq(wt, sym("fail")) ? ts : xaAppendFast(wt, ts)));
      }
    } else {
      return sym("fail");
    }
  }
}

/**
 * (R3) Wide-read collapse at join jn: replace the join parameter by the raw loaded word (sort `i64-raw`, return
 * provenance signed for `rt_ffi_read_i64`, unsigned for `rt_ffi_read_u64_be`), delete the pure `ffok_` arm and the
 * cold reread (unobservable under the stable-storage precondition and the nontrapping-read proof), and consume every
 * use of the parameter in the same transaction.
 */
export function xaBeLeafRwR3(ref: unknown, jn: unknown): unknown {
  const ra = xaBeLeafRwAn(ref);
  const ref1 = head(ra);
  const an = tail(ra);
  const m = (al_eq(an, sym("fail")) ? null : xaBeLeafRwR3Match(ref1, jn));
  const r = (al_truthy(m) ? head(head(xaBeLeafRbParams(xaBeLeafRwBlk(ref1, jn)))) : null);
  const pset = (al_truthy(r) ? xaBeLeafRwPassClosure(ref1, [r]) : null);
  const cl = (
    (al_truthy(m) && al_truthy(xaBeLeafRwR3SafeP(ref1, an, m)))
      ? xaBeLeafRwR3Closure(ref1, pset, r, xaBeLeafRwSites(ref1, r), null, null)
      : sym("fail")
  );
  if (al_eq(cl, sym("fail"))) {
    return sym("fail");
  } else {
    const w = nth(4n, m);
    const r1 = xaBeLeafRwFoldGuards(ref1, nth(0n, cl));
    const r2 = xaBeLeafRwCollapseQ(r1, r, xaBeLeafRwDiamondHeads(r1, r, (r1.get("order") ?? null), null, null));
    const sw = xaAppendFast(xaBeLeafRwTagEqs(ref1, nth(2n, cl), null), xaAppendFast(nth(2n, cl), nth(1n, cl)));
    const r3 = (al_eq(r2, sym("fail")) ? sym("fail") : xaBeLeafRwSweep(xaBeLeafRwR3Apply(r2, jn, m, r, w), sw));
    if ((al_eq(r3, sym("fail")) ||
      (!(al_truthy(xaBeLeafRwClosureEmptyP(r3, cons(w, xaBeLeafRwListRm(pset, r)))))))) {
      return sym("fail");
    } else {
      return xaBeLeafRwDirty(
        xaBeLeafRwLog(
          mapPut(xaBeLeafRwRetypeAll(r3, xaBeLeafRwListRm(pset, r), "i64"), "rp", xaBeLeafRwRpAll((r3.get("rp") ?? null), cons(w, xaBeLeafRwListRm(pset, r)), (al_equal(nth(3n, m), "rt_ffi_read_i64") ? sym("signed") : sym("unsigned")))),
          [sym("r3"), jn, nth(3n, m)]
        )
      );
    }
  }
}

export function xaBeLeafRwRpAll(m: unknown, ns: unknown, v: unknown): unknown {
  if ((ns === null)) {
    return m;
  } else {
    return xaBeLeafRwRpAll(mapPut(m, head(ns), v), tail(ns), v);
  }
}

export function xaBeLeafRwFoldGuards(ref: unknown, gs: unknown): unknown {
  if ((gs === null)) {
    return ref;
  } else {
    return xaBeLeafRwFoldGuards(xaBeLeafRwGuardFoldKeep(ref, head(gs)), tail(gs));
  }
}

/**
 * Apply the matched R3 footprint: L jumps to J, O and C are deleted, J's parameter becomes the word w, and the dead
 * fits chain and the parameter's dead words are swept.
 */
export function xaBeLeafRwR3Apply(ref: unknown, jn: unknown, m: unknown, r: unknown, w: unknown): unknown {
  const jb = xaBeLeafRwBlk(ref, jn);
  const r1 = xaBeLeafRwPutBlk(
    ref,
    xaBeLeafRbMk(jn, null, xaBeLeafRbInsts(jb), xaBeLeafRbTerm(jb), xaBeLeafRbAttrs(jb))
  );
  const r2 = xaBeLeafRwSetTerm(r1, nth(0n, m), xaAirMkTerm("jump", [[sym("blk-ref"), jn, null]], null, null));
  const r3 = xaBeLeafRwRmBlks(r2, [nth(1n, m), nth(2n, m)]);
  const r4 = xaBeLeafRwSubst(r3, r, [sym("var"), w]);
  return xaBeLeafRwSweep(r4, xaBeLeafRwR3Chain(r4, nth(6n, m), null));
}

/** The fits compare and its pure operand chain (sar/shl of w), collected by name. */
export function xaBeLeafRwR3Chain(ref: unknown, fits: unknown, acc: unknown): unknown {
  const i = (al_truthy(fits) ? xaBeLeafRwDinst(ref, fits) : null);
  if (((i === null) ||
    (!al_truthy(xaBeLeafRwPureP(i))) ||
    al_truthy(member(fits, acc)) ||
    (xaListLen(acc) > 4n))) {
    return acc;
  } else {
    return xaBeLeafRwR3Chain(ref, xaBeLeafRwVname(xaBeLeafRwArg(i, 0n)), cons(fits, acc));
  }
}

/**
 * (R5) `(ret (call.rt (sym rt_w1d_u64_to_val) r))` whose box is read only by that `ret` of a C `-> u64` export:
 * return r (sort `i64-raw`, `rp = unsigned`).
 */
export function xaBeLeafRwR5(ref: unknown, bn: unknown): unknown {
  const b = xaBeLeafRwBlk(ref, bn);
  const ta = ((al_truthy(b) && al_equal(xaBeLeafRwTop(b), "ret")) ? xaAirTermArgs(xaBeLeafRbTerm(b)) : null);
  const v = ((al_truthy(ta) && (tail(ta) === null)) ? xaBeLeafRwVname(head(ta)) : null);
  const ci = (al_truthy(v) ? xaBeLeafRwDinst(ref, v) : null);
  if (((ci === null) ||
    (!(al_equal((ref.get("cret") ?? null), "u64"))) ||
    (!(al_equal(xaBeLeafRwRtSym(ci), "rt_w1d_u64_to_val"))) ||
    (!(xaListLen(xaAirInstArgs(ci)) === 2n)) ||
    (!(xaBeLeafRwNuses(ref, v) === 1n)) ||
    (xaBeLeafRwVname(xaBeLeafRwArg(ci, 1n)) === null))) {
    return sym("fail");
  } else {
    const x = xaBeLeafRwArg(ci, 1n);
    return xaBeLeafRwDirty(
      xaBeLeafRwLog(
        mapPut(xaBeLeafRwDelDef(xaBeLeafRwSetTerm(ref, bn, xaAirMkTerm("ret", [x], null, null)), v, sym("r5")), "rp", mapPut((ref.get("rp") ?? null), xaBeLeafRwVname(x), sym("unsigned"))),
        [sym("r5"), bn]
      )
    );
  }
}

/** Canonical `val-bool` immediate of a `h.const t` / `h.const nil` value name, or nil. */
export function xaBeLeafRwBoolConst(ref: unknown, n: unknown): unknown {
  const i = xaBeLeafRwDop(ref, n, "h.const");
  if ((i === null)) {
    return null;
  } else if (al_equal(xaBeLeafRwArg(i, 0n), [sym("imm-t")])) {
    return [sym("imm-i"), 1n];
  } else if (al_equal(xaBeLeafRwArg(i, 0n), [sym("imm-nil")])) {
    return [sym("imm-i"), 0n];
  } else {
    return null;
  }
}

/** Canonical operand of a `val-bool` producer operand o (constant or member of the `val-bool` set), or nil. */
export function xaBeLeafRwVbOp(ref: unknown, o: unknown): unknown {
  const n = xaBeLeafRwVname(o);
  if ((n === null)) {
    return null;
  } else if (al_truthy(xaBeLeafRwBoolConst(ref, n))) {
    return xaBeLeafRwBoolConst(ref, n);
  } else if ((((ref.get("vb") ?? null) === null) ? new Map() : (ref.get("vb") ?? null)).has(n)) {
    return o;
  } else {
    return null;
  }
}

/**
 * (R7) Canonicalize the `val` select sn of two `val-bool` operands to an `i64` select of `{0, 1}` words, rewriting its
 * whole consumer closure (`ret`, truthiness tests) in the same transaction.
 */
export function xaBeLeafRwR7(ref: unknown, sn: unknown): unknown {
  const si = xaBeLeafRwDop(ref, sn, "l.select");
  const o1 = (al_truthy(si) ? xaBeLeafRwVbOp(ref, xaBeLeafRwArg(si, 1n)) : null);
  const o2 = (al_truthy(si) ? xaBeLeafRwVbOp(ref, xaBeLeafRwArg(si, 2n)) : null);
  const ws = (
    (al_truthy(o1) && al_truthy(o2) && al_equal(xaBeLeafRwDty(si), "val"))
      ? xaBeLeafRwBoolClosure(ref, [sn], [sn], null)
      : sym("fail")
  );
  if (al_eq(ws, sym("fail"))) {
    return sym("fail");
  } else {
    const r1 = xaBeLeafRwRetypeDst(ref, sn, "i64", [xaBeLeafRwArg(si, 0n), o1, o2]);
    const r2 = xaBeLeafRwTruthyRewrite(r1, ws);
    if ((!(al_truthy(xaBeLeafRwClosureEmptyP(r2, [sn]))))) {
      return sym("fail");
    } else {
      return xaBeLeafRwDirty(xaBeLeafRwLog(mapPut(r2, "vb", xaBeLeafRwSetAdd((r2.get("vb") ?? null), [sn])), [sym("r7"), sn]));
    }
  }
}

/** Uniform AIR return type of C return type cret: `"f64"` for `f64`, `"i64"` for every other admitted type. */
export function xaBeLeafRwUniformRet(cret: unknown): unknown {
  if (al_equal(cret, "f64")) {
    return "f64";
  } else {
    return "i64";
  }
}

/** AIR type of SSA name n in ref ("" when unknown). */
export function xaBeLeafRwTy(ref: unknown, n: unknown): unknown {
  const d = xaBeLeafRwDef(ref, n);
  if ((d === null)) {
    return "";
  } else if (al_eq(tail(d), sym("param"))) {
    return al_str(xaAirVParamType(xaBeLeafRwFindParam(xaBeLeafRbParams(xaBeLeafRwBlk(ref, head(d))), n)));
  } else {
    return xaBeLeafRwDty(tail(d));
  }
}

/**
 * Sort class of the `ret` operand name v at block bn: `('fx n-or-nil av)` (`val-fx`, with the constant n of an
 * in-range `h.const`), `('vb)`, `('bool k)` (a `t`/`nil` constant), `('raw rp av)` (`i64-raw` with provenance),
 * `('f64)`, or nil (no sort: declines).
 */
export function xaBeLeafRwRetClass(ref: unknown, an: unknown, bn: unknown, v: unknown): unknown {
  const ty = xaBeLeafRwTy(ref, v);
  const hc = xaBeLeafRwDop(ref, v, "h.const");
  const av = xaBeLeafRwAv(an, bn, [sym("var"), v]);
  if (al_equal(ty, "f64")) {
    return [sym("f64")];
  } else if ((al_equal(ty, "i64") &&
    (((ref.get("vb") ?? null) === null) ? new Map() : (ref.get("vb") ?? null)).has(v))) {
    return [sym("vb")];
  } else if (al_equal(ty, "i64")) {
    if ((ref.get("rp") ?? null).has(v)) {
      return [sym("raw"), ((ref.get("rp") ?? null).get(v) ?? null), av];
    } else {
      return null;
    }
  } else if ((al_equal(ty, "val") && al_truthy(hc) && al_truthy(xaBeLeafRwBoolConst(ref, v)))) {
    return [sym("bool"), nth(1n, xaBeLeafRwBoolConst(ref, v))];
  } else if ((al_equal(ty, "val") &&
    al_truthy(hc) &&
    pairp(xaBeLeafRwArg(hc, 0n)) &&
    al_eq(head(xaBeLeafRwArg(hc, 0n)), sym("imm-i")) &&
    al_truthy(xaBeLeafIvFixP(nth(1n, xaBeLeafRwArg(hc, 0n)))))) {
    return [sym("fx"), nth(1n, xaBeLeafRwArg(hc, 0n)), av];
  } else if ((al_equal(ty, "val") && al_truthy(xaBeLeafIvZ(av)))) {
    return [sym("fx"), null, av];
  } else {
    return null;
  }
}

/**
 * Conversion plan of class cl for C return type cret: `('imm n)`, `('var)`, `('sar)`, `('chk-sar lo hi)` (tagged
 * word range then `sar 3`), `('chk-s lo hi)` / `('chk-u hi)` (raw word range), or nil (declines).
 */
export function xaBeLeafRwR6Plan(cl: unknown, cret: unknown): unknown {
  const k = (pairp(cl) ? head(cl) : null);
  if ((k === null)) {
    if (al_equal(cret, "void")) {
      return [sym("imm"), 0n];
    } else {
      return null;
    }
  } else if (al_equal(cret, "void")) {
    return [sym("imm"), 0n];
  } else if (al_equal(cret, "f64")) {
    if (al_eq(k, sym("f64"))) {
      return [sym("var")];
    } else {
      return null;
    }
  } else if (al_equal(cret, "bool")) {
    if (al_eq(k, sym("vb"))) {
      return [sym("var")];
    } else if (al_eq(k, sym("fx"))) {
      return [sym("imm"), 1n];
    } else if (al_eq(k, sym("bool"))) {
      return [sym("imm"), nth(1n, cl)];
    } else {
      return null;
    }
  } else if (al_eq(k, sym("fx"))) {
    return xaBeLeafRwR6Fx(nth(1n, cl), nth(2n, cl), cret);
  } else if (al_eq(k, sym("raw"))) {
    return xaBeLeafRwR6Raw(nth(1n, cl), nth(2n, cl), cret);
  } else {
    return null;
  }
}

export function xaBeLeafRwR6Fx(n: unknown, av: unknown, cret: unknown): unknown {
  const rng = ((al_equal(cret, "i64") || al_equal(cret, "int")) ? [xaBeLeafIvSmin(), xaBeLeafIvSmax()] : (al_equal(cret, "u64") ? [0n, xaBeLeafIvSmax()] : (al_equal(cret, "i32") ? [(0n - xaBeLeafIvPow2(34n)), (xaBeLeafIvPow2(34n) - 8n)] : (al_equal(cret, "u32") ? [0n, (xaBeLeafIvPow2(35n) - 8n)] : null))));
  const lo = (al_truthy(rng) ? nth(0n, rng) : 0n);
  const hi = (al_truthy(rng) ? nth(1n, rng) : 0n);
  if ((rng === null)) {
    return null;
  } else if ((al_truthy(n) && ((8n * n) >= lo) && ((8n * n) <= hi))) {
    return [sym("imm"), n];
  } else if (((xaBeLeafIvLo(av) >= lo) && (xaBeLeafIvHi(av) <= hi))) {
    return [sym("sar")];
  } else {
    return [sym("chk-sar"), lo, hi];
  }
}

export function xaBeLeafRwSInP(av: unknown, lo: unknown, hi: unknown): unknown {
  return (al_bool((xaBeLeafIvLo(av) >= lo)) && al_bool((xaBeLeafIvHi(av) <= hi)));
}

export function xaBeLeafRwR6Raw(rp: unknown, av: unknown, cret: unknown): unknown {
  const m63 = xaBeLeafIvSmax();
  const m31 = (xaBeLeafIvPow2(31n) - 1n);
  const m32 = (xaBeLeafIvPow2(32n) - 1n);
  const n31 = (0n - xaBeLeafIvPow2(31n));
  if ((al_equal(cret, "i64") || al_equal(cret, "int"))) {
    if (al_eq(rp, sym("signed"))) {
      return [sym("var")];
    } else if ((xaBeLeafIvUhi(av) <= m63)) {
      return [sym("var")];
    } else {
      return [sym("chk-u"), m63];
    }
  } else if (al_equal(cret, "u64")) {
    if (al_eq(rp, sym("unsigned"))) {
      return [sym("var")];
    } else if ((xaBeLeafIvLo(av) >= 0n)) {
      return [sym("var")];
    } else {
      return [sym("chk-u"), m63];
    }
  } else if (al_equal(cret, "i32")) {
    if (al_eq(rp, sym("signed"))) {
      if (al_truthy(xaBeLeafRwSInP(av, n31, m31))) {
        return [sym("var")];
      } else {
        return [sym("chk-s"), n31, m31];
      }
    } else if ((xaBeLeafIvUhi(av) <= m31)) {
      return [sym("var")];
    } else {
      return [sym("chk-u"), m31];
    }
  } else if (al_equal(cret, "u32")) {
    if (al_truthy((al_eq(rp, sym("signed")) ? xaBeLeafRwSInP(av, 0n, m32) : al_bool((xaBeLeafIvUhi(av) <= m32))))) {
      return [sym("var")];
    } else {
      return [sym("chk-u"), m32];
    }
  } else {
    return null;
  }
}

/** Fresh names `(n1 n2 ...)` from bases, threading ref: returns `(names . ref)`. */
export function xaBeLeafRwFreshes(ref: unknown, bases: unknown, acc: unknown): unknown {
  if ((bases === null)) {
    return cons(reverse(acc), ref);
  } else {
    const r = xaBeLeafRwFresh(ref, head(bases));
    return xaBeLeafRwFreshes(tail(r), tail(bases), cons(head(r), acc));
  }
}

/** Instruction `(= (d ty) (op args...))`. */
export function xaBeLeafRwMk(d: unknown, ty: unknown, op: unknown, args: unknown): unknown {
  return xaAirMkInst([[d, ty]], op, args, null, null, null);
}

/**
 * Range-check instructions on word operand x for `x in [lo, hi]` (signed view; `lo = 0` folds to one unsigned
 * compare) or unsigned `x <= hi` (lo nil): `(insts . ck-name)`, threading fresh names from base.
 */
export function xaBeLeafRwChkInsts(ref: unknown, base: unknown, x: unknown, lo: unknown, hi: unknown): unknown {
  const fr = xaBeLeafRwFreshes(ref, [(base + "_rca"), (base + "_rck")], null);
  const a = nth(0n, head(fr));
  const ck = nth(1n, head(fr));
  if (((lo === null) || (lo === 0n))) {
    return [tail(fr), [xaBeLeafRwMk(ck, "b1", "l.ule", [x, [sym("imm-i"), hi]])], ck];
  } else {
    return [
      tail(fr),
      [
        xaBeLeafRwMk(a, "i64", "l.sub", [x, [sym("imm-i"), lo]]),
        xaBeLeafRwMk(ck, "b1", "l.ule", [[sym("var"), a], [sym("imm-i"), (hi - lo)]])
      ],
      ck
    ];
  }
}

/**
 * (R6) Lower the C-ABI return conversion of the reachable `ret` of block bn in that block (Section 3.4 return matrix);
 * an unproven range inserts a `PRE` range check whose failure edge enters a fresh cold `(trap "leaf_bail")` block
 * (the R0 bail block), legal only at `touched-effect == false`.
 */
export function xaBeLeafRwR6(ref: unknown, bn: unknown): unknown {
  const ra = xaBeLeafRwAn(ref);
  const ref1 = head(ra);
  const an = tail(ra);
  const b = xaBeLeafRwBlk(ref1, bn);
  const ta = ((al_truthy(b) && al_equal(xaBeLeafRwTop(b), "ret")) ? xaAirTermArgs(xaBeLeafRbTerm(b)) : null);
  const v = ((al_truthy(ta) && (tail(ta) === null)) ? xaBeLeafRwVname(head(ta)) : null);
  const done = al_bool((((ref1.get("conv") ?? null) === null) ? new Map() : (ref1.get("conv") ?? null)).has(bn));
  const cret = (ref1.get("cret") ?? null);
  const plan = ((al_truthy(v) && (!al_truthy(done)) && (!(al_eq(an, sym("fail"))))) ? xaBeLeafRwR6Plan(xaBeLeafRwRetClass(ref1, an, bn, v), cret) : ((al_truthy(ta) && (!al_truthy(done)) && al_equal(cret, "void")) ? [sym("imm"), 0n] : null));
  if ((plan === null)) {
    return sym("fail");
  } else if (((al_len(al_str(head(plan))) >= 3n) &&
    al_equal(al_sub(al_str(head(plan)), 0n, 3n), "chk") &&
    (xaBeLeafRwTouched(ref1).has(bn) || al_truthy(xaBeLeafRwNonpreBlkP(b))))) {
    return sym("fail");
  } else {
    return xaBeLeafRwDirty(
      xaBeLeafRwLog(
        xaBeLeafRwConvAdd(xaBeLeafRwR6Apply(ref1, bn, b, v, plan), bn),
        [sym("r6"), bn, head(plan)]
      )
    );
  }
}

/** Apply conversion plan to ret block bn returning v. */
export function xaBeLeafRwR6Apply(ref: unknown, bn: unknown, b: unknown, v: unknown, plan: unknown): unknown {
  const k = head(plan);
  const is = xaBeLeafRbInsts(b);
  if (al_eq(k, sym("imm"))) {
    return xaBeLeafRwSetTerm(ref, bn, xaAirMkTerm("ret", [[sym("imm-i"), nth(1n, plan)]], null, null));
  } else if (al_eq(k, sym("var"))) {
    return ref;
  } else if (al_eq(k, sym("sar"))) {
    const fr = xaBeLeafRwFreshes(ref, [(bn + "_rcw"), (bn + "_rcd")], null);
    const w = nth(0n, head(fr));
    const d = nth(1n, head(fr));
    return xaBeLeafRwPutBlk(
      tail(fr),
      xaBeLeafRbMk(
        bn,
        xaBeLeafRbParams(b),
        xaAppendFast(
          is,
          [
            xaBeLeafRwMk(w, "i64", "l.val.bits", [[sym("var"), v]]),
            xaBeLeafRwMk(d, "i64", "l.sar", [[sym("var"), w], [sym("imm-i"), 3n]])
          ]
        ),
        xaAirMkTerm("ret", [[sym("var"), d]], null, null),
        xaBeLeafRbAttrs(b)
      )
    );
  } else {
    return xaBeLeafRwR6Chk(ref, bn, b, v, plan);
  }
}

/**
 * Range-checked conversion: block bn ends `br ck ok bail`, `ok` returns the converted word, `bail` is cold
 * `(trap "leaf_bail")`.
 */
export function xaBeLeafRwR6Chk(ref: unknown, bn: unknown, b: unknown, v: unknown, plan: unknown): unknown {
  const sarP = al_eq(head(plan), sym("chk-sar"));
  const fr = xaBeLeafRwFreshes(ref, [(bn + "_rcw"), (bn + "_rcd"), (bn + "_rok"), (bn + "_rbail")], null);
  const w = nth(0n, head(fr));
  const d = nth(1n, head(fr));
  const okn = nth(2n, head(fr));
  const bln = nth(3n, head(fr));
  const x = (al_truthy(sarP) ? [sym("var"), w] : [sym("var"), v]);
  const ci = xaBeLeafRwChkInsts(tail(fr), bn, x, (al_eq(head(plan), sym("chk-u")) ? null : nth(1n, plan)), (al_eq(head(plan), sym("chk-u")) ? nth(1n, plan) : nth(2n, plan)));
  const pre = (al_truthy(sarP) ? [xaBeLeafRwMk(w, "i64", "l.val.bits", [[sym("var"), v]])] : null);
  const r1 = xaBeLeafRwPutBlk(
    nth(0n, ci),
    xaBeLeafRbMk(
      bn,
      xaBeLeafRbParams(b),
      xaAppendFast(xaBeLeafRbInsts(b), xaAppendFast(pre, nth(1n, ci))),
      xaAirMkTerm(
        "br",
        [[sym("var"), nth(2n, ci)], [sym("blk-ref"), okn, null], [sym("blk-ref"), bln, null]],
        null,
        null
      ),
      xaBeLeafRbAttrs(b)
    )
  );
  const r2 = xaBeLeafRwPutBlk(
    r1,
    xaBeLeafRbMk(
      okn,
      null,
      (
        al_truthy(sarP)
          ? [xaBeLeafRwMk(d, "i64", "l.sar", [[sym("var"), w], [sym("imm-i"), 3n]])]
          : null
      ),
      xaAirMkTerm("ret", [(al_truthy(sarP) ? [sym("var"), d] : [sym("var"), v])], null, null),
      null
    )
  );
  const r3 = xaBeLeafRwPutBlk(r2, xaBeLeafRbMk(bln, null, null, xaBeLeafRwBailTerm(), ["cold"]));
  return xaBeLeafRwConvAdd(xaBeLeafRwLog(
    xaBeLeafRwLog(
      mapPut(r3, "order", xaBeLeafRwSplice((r3.get("order") ?? null), bn, [bn, okn, bln])),
      [sym("r0"), bln, sym("bail")]
    ),
    [sym("r6ok"), okn]
  ), okn);
}

/** Mark ret block bn converted. */
export function xaBeLeafRwConvAdd(ref: unknown, bn: unknown): unknown {
  return mapPut(ref, "conv", mapPut((((ref.get("conv") ?? null) === null) ? new Map() : (ref.get("conv") ?? null)), bn, true));
}

/** Ret blocks of ref, in order. */
export function xaBeLeafRwRetBlks(ref: unknown, ns: unknown): unknown {
  return xaBeLeafRwRetBlksAcc(ref, ns, null);
}

export function xaBeLeafRwRetBlksAcc(ref: unknown, ns: unknown, acc: unknown): unknown {
  if ((ns === null)) {
    return reverse(acc);
  } else if (al_equal(xaBeLeafRwTop(xaBeLeafRwBlk(ref, head(ns))), "ret")) {
    return xaBeLeafRwRetBlksAcc(ref, tail(ns), cons(head(ns), acc));
  } else {
    return xaBeLeafRwRetBlksAcc(ref, tail(ns), acc);
  }
}

/** True when the ret operand of block bn has the uniform type ty. */
export function xaBeLeafRwRetTyOkP(ref: unknown, bn: unknown, ty: unknown): unknown {
  const ta = xaAirTermArgs(xaBeLeafRbTerm(xaBeLeafRwBlk(ref, bn)));
  const o = (pairp(ta) ? head(ta) : null);
  return (
    pairp(ta)
      ? (
        (tail(ta) === null)
          ? ((pairp(o) && al_eq(head(o), sym("imm-i"))) ? al_equal(ty, "i64") : (al_truthy(xaBeLeafRwVname(o)) ? al_equal(xaBeLeafRwTy(ref, xaBeLeafRwVname(o)), ty) : null))
          : null
      )
      : null
  );
}

/** (R6, final) Once every reachable `ret` is converted, the function return type becomes the uniform type. */
export function xaBeLeafRwR6Final(ref: unknown): unknown {
  const ty = xaBeLeafRwUniformRet((ref.get("cret") ?? null));
  const rb = xaBeLeafRwRetBlks(ref, (ref.get("order") ?? null));
  const conv = (((ref.get("conv") ?? null) === null) ? new Map() : (ref.get("conv") ?? null));
  if ((pairp(rb) && al_truthy(xaBeLeafRwAllConvP(ref, rb, conv, ty)))) {
    return xaBeLeafRwDirty(xaBeLeafRwLog(mapPut(ref, "rets", [ty]), [sym("r6"), sym("final"), ty]));
  } else {
    return sym("fail");
  }
}

export function xaBeLeafRwAllConvP(ref: unknown, rb: unknown, conv: unknown, ty: unknown): unknown {
  if ((rb === null)) {
    return true;
  } else if ((conv.has(head(rb)) && al_truthy(xaBeLeafRwRetTyOkP(ref, head(rb), ty)))) {
    return xaBeLeafRwAllConvP(ref, tail(rb), conv, ty);
  } else {
    return null;
  }
}

/** Instruction attrs without keys ks. */
export function xaBeLeafRwAttrsRm(as: unknown, ks: unknown): unknown {
  return xaBeLeafRwAttrsRmAcc(as, ks, null);
}

export function xaBeLeafRwAttrsRmAcc(as: unknown, ks: unknown, acc: unknown): unknown {
  if ((as === null)) {
    return reverse(acc);
  } else if ((pairp(head(as)) && al_truthy(member(al_str(head(head(as))), ks)))) {
    return xaBeLeafRwAttrsRmAcc(tail(as), ks, acc);
  } else if (al_truthy(member(al_str(head(as)), ks))) {
    return xaBeLeafRwAttrsRmAcc(tail(as), ks, acc);
  } else {
    return xaBeLeafRwAttrsRmAcc(tail(as), ks, cons(head(as), acc));
  }
}

/**
 * W2 witness of divisor dv at block dbn: a surviving zero test `(l.ne x 0)` (true edge) / `(l.eq x 0)` (false edge)
 * on dv itself, or on a word w with `Z(w)` and `dv = (l.sar w' 3)` (w, w' congruent), whose nonzero-edge target has
 * that single incoming reference and dominates dbn. Returns `('w2 . sar-p)` or nil.
 */
export function xaBeLeafRwW2(ref: unknown, an: unknown, dbn: unknown, dv: unknown): unknown {
  return xaBeLeafRwW2Ns(ref, an, dbn, dv, (ref.get("order") ?? null));
}

export function xaBeLeafRwW2Ns(ref: unknown, an: unknown, dbn: unknown, dv: unknown, ns: unknown): unknown {
  if ((ns === null)) {
    return null;
  } else {
    const r = xaBeLeafRwW2At(ref, an, dbn, dv, head(ns));
    if (al_truthy(r)) {
      return r;
    } else {
      return xaBeLeafRwW2Ns(ref, an, dbn, dv, tail(ns));
    }
  }
}

export function xaBeLeafRwW2At(ref: unknown, an: unknown, dbn: unknown, dv: unknown, tn: unknown): unknown {
  const b = xaBeLeafRwBlk(ref, tn);
  const ta = (al_equal(xaBeLeafRwTop(b), "br") ? xaAirTermArgs(xaBeLeafRbTerm(b)) : null);
  const ci = (al_truthy(ta) ? xaBeLeafRwDinst(ref, xaBeLeafRwVname(head(ta))) : null);
  const op = (al_truthy(ci) ? xaBeLeafRwOp(ci) : "");
  const x = (
    (al_truthy(ci) &&
      (al_equal(op, "l.ne") || al_equal(op, "l.eq")) &&
      al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(ci, 1n), 0n)))
      ? xaBeLeafRwVname(xaBeLeafRwArg(ci, 0n))
      : null
  );
  const nz = (al_truthy(x) ? nth(1n, (al_equal(op, "l.ne") ? nth(1n, ta) : nth(2n, ta))) : null);
  const cfg = (al_eq(an, sym("fail")) ? null : (an.get("cfg") ?? null));
  const si = xaBeLeafRwDop(ref, dv, "l.sar");
  const sarP = (
    al_truthy(x)
      ? (
        al_truthy(cfg)
          ? (
            al_truthy(si)
              ? (
                al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(si, 1n), 3n))
                  ? (
                    al_truthy(xaBeLeafRwVname(xaBeLeafRwArg(si, 0n)))
                      ? (
                        al_equal(xaBeLeafIvCkey(cfg, x), xaBeLeafIvCkey(cfg, xaBeLeafRwVname(xaBeLeafRwArg(si, 0n))))
                          ? xaBeLeafIvZ(xaBeLeafRwAv(an, tn, [sym("var"), x]))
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
  if ((al_truthy(nz) &&
    al_truthy(cfg) &&
    (al_equal(x, dv) || al_truthy(sarP)) &&
    al_truthy(xaBeLeafRwSingleEntryP(ref, nz, tn, (al_equal(op, "l.ne") ? 1n : 2n))) &&
    al_truthy(xaBeLeafIvBidx(an, nz)) &&
    al_truthy(xaBeLeafIvBidx(an, dbn)) &&
    al_truthy(xaBeLeafIvDomP((an.get("idom") ?? null), xaBeLeafIvBidx(an, nz), xaBeLeafIvBidx(an, dbn))))) {
    return cons(sym("w2"), sarP);
  } else {
    return null;
  }
}

/**
 * The divisor value itself through single-source block parameters (a non-entry parameter every incoming reference
 * of which passes the same SSA value is that value).
 */
export function xaBeLeafRwAliasSrc(ref: unknown, nm: unknown, fuel: unknown): unknown {
  const d = xaBeLeafRwDef(ref, nm);
  const src = (
    (al_truthy(d) &&
      al_eq(tail(d), sym("param")) &&
      (!(al_equal(head(d), head((ref.get("order") ?? null))))) &&
      (fuel > 0n))
      ? xaBeLeafRwSingleSrc(xaBeLeafRwRefsTo(ref, head(d)), xaBeLeafRwPidx(xaBeLeafRbParams(xaBeLeafRwBlk(ref, head(d))), nm, 0n), null)
      : null
  );
  if (al_truthy(src)) {
    return xaBeLeafRwAliasSrc(ref, src, al_wrap((fuel - 1n)));
  } else {
    return nm;
  }
}

export function xaBeLeafRwSingleSrc(rs: unknown, j: unknown, acc: unknown): unknown {
  if ((rs === null)) {
    return acc;
  } else if (al_truthy((() => {
    const a = xaBeLeafRwVname(nth(j, nth(2n, head(rs))));
    return (al_truthy(a) ? (al_bool((acc === null)) || al_equal(a, acc)) : null);
  })())) {
    return xaBeLeafRwSingleSrc(tail(rs), j, xaBeLeafRwVname(nth(j, nth(2n, head(rs)))));
  } else {
    return null;
  }
}

/**
 * (R9) Strip every `"u32"` attribute from division dn and attach `(attr nz t)` only with a re-derived full-width
 * witness (inherited `"nz"` is never trusted). Records the witness for the MIR verifier: `('w1 . u)` with u the
 * normalized nonzero divisor word, or `('w2 . sar-p)`.
 */
export function xaBeLeafRwR9(ref: unknown, dn: unknown): unknown {
  const ra = xaBeLeafRwAn(ref);
  const ref1 = head(ra);
  const an = tail(ra);
  const d = xaBeLeafRwDef(ref1, dn);
  const i = ((al_truthy(d) && (!(al_eq(tail(d), sym("param"))))) ? tail(d) : null);
  const op = (al_truthy(i) ? xaBeLeafRwOp(i) : "");
  if (((i === null) ||
    (!(al_truthy(xaBeX64LeafInP(op, ["l.sdiv", "l.srem", "l.udiv", "l.urem"])))) ||
    (!(al_equal(xaBeLeafRwDty(i), "i64"))))) {
    return sym("fail");
  } else {
    const dvo = xaBeLeafRwArg(i, 1n);
    const w1 = (
      pairp(dvo) &&
      (
        al_eq(head(dvo), sym("imm-i")) &&
        (numberp(nth(1n, dvo)) && al_bool((!(tail(xaBeLeafIvWord(nth(1n, dvo))) === 0n))))
      )
    );
    const wit = (al_truthy(w1) ? cons(sym("w1"), tail(xaBeLeafIvWord(nth(1n, dvo)))) : (al_truthy(xaBeLeafRwVname(dvo)) ? xaBeLeafRwW2(ref1, an, head(d), xaBeLeafRwAliasSrc(ref1, xaBeLeafRwVname(dvo), 8n)) : null));
    const as = xaBeLeafRwAttrsRm(xaAirInstAttrs(i), ["u32", "nz"]);
    const ni = xaAirMkInst(
      xaAirInstDsts(i),
      xaAirInstOp(i),
      xaAirInstArgs(i),
      xaAirInstFacts(i),
      xaAirInstSrc(i),
      (al_truthy(wit) ? xaAppendFast(as, [["nz", true]]) : as)
    );
    return xaBeLeafRwLog(
      mapPut(xaBeLeafRwReplInst(ref1, head(d), i, ni), "nz", mapPut((((ref1.get("nz") ?? null) === null) ? new Map() : (ref1.get("nz") ?? null)), dn, (al_truthy(wit) ? wit : sym("none")))),
      [sym("r9"), dn, (al_truthy(wit) ? head(wit) : sym("none"))]
    );
  }
}

