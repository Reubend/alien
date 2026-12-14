// [Alien pure view (ts) | 180 fns, 0 structs | 0 effectful]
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

/** Proven-Z congruence key for R3/R3w address matching: unwraps `(l.fix.word w)` strictly when `Z(w)` holds at `lbn`. */
export function xaBeLeafRwZkey(cfg: unknown, an: unknown, lbn: unknown, nm: unknown): unknown {
  return xaBeLeafRwZkeyF(cfg, an, lbn, nm, 16n);
}

export function xaBeLeafRwZkeyF(cfg: unknown, an: unknown, lbn: unknown, nm: unknown, fuel: unknown): unknown {
  const k = xaBeLeafIvCkey(cfg, nm);
  const ins = ((fuel > 0n) ? xaBeLeafIvDef(cfg, k) : null);
  const w = (
    (al_truthy(ins) && al_equal(al_str(xaAirInstOp(ins)), "l.fix.word"))
      ? xaBeLeafIvA0var(ins)
      : null
  );
  if ((al_truthy(w) && al_truthy(xaBeLeafIvZ(xaBeLeafRwAv(an, lbn, [sym("var"), w]))))) {
    return xaBeLeafRwZkeyF(cfg, an, lbn, w, al_wrap((fuel - 1n)));
  } else {
    return k;
  }
}

/**
 * Nontrapping address proof (N1)-(N3) at block lbn for address tuple `(wp wo disp)` against cold call `(pv ov)`:
 * tag-0 base and offset words, base `lo >= 8`, and exact sum in `[8, 2^63 - 8]` or a dominating positive `l.add`.
 */
export function xaBeLeafRwAddrSafeP(ref: unknown, an: unknown, lbn: unknown, ad: unknown, pv: unknown, ov: unknown): unknown {
  const cfg = (an.get("cfg") ?? null);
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
                al_equal(xaBeLeafRwZkey(cfg, an, lbn, nth(0n, ad)), xaBeLeafRwZkey(cfg, an, lbn, pvn))
                  ? (
                    (nth(1n, ad) === null)
                      ? (al_truthy(cn) ? (al_truthy(xaBeLeafIvFixP(cn)) ? al_bool((cn === nth(2n, ad))) : null) : null)
                      : al_equal(xaBeLeafRwZkey(cfg, an, lbn, nth(1n, ad)), xaBeLeafRwZkey(cfg, an, lbn, ovn))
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

/** Nontrapping-read proof (N1)-(N3) at the load block (N0 is Invariant I1). */
export function xaBeLeafRwR3SafeP(ref: unknown, an: unknown, m: unknown): unknown {
  const ld = nth(5n, m);
  const lbn = head(xaBeLeafRwDef(ref, ld));
  return xaBeLeafRwAddrSafeP(ref, an, lbn, xaBeLeafRwLoadAddr(ref, ld), nth(7n, m), nth(8n, m));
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
              al_equal(xaBeLeafRwZkey(cfg, an, lbn, xaBeLeafRwVname(a)), xaBeLeafRwZkey(cfg, an, lbn, wp))
                ? (
                  al_truthy((
                    (wo === null)
                      ? xaBeLeafRwImmP(b, k)
                      : (
                        al_truthy(xaBeLeafRwVname(b))
                          ? al_equal(xaBeLeafRwZkey(cfg, an, lbn, xaBeLeafRwVname(b)), xaBeLeafRwZkey(cfg, an, lbn, wo))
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

/** Collect EVERY `int` type guard on word w across ref's blocks (unlike `int-guard` which stops at the first). */
export function xaBeLeafRwIntGuardsAll(ref: unknown, w: unknown): unknown {
  return xaBeLeafRwIgaNs(ref, (ref.get("order") ?? null), w, null);
}

export function xaBeLeafRwIgaNs(ref: unknown, ns: unknown, w: unknown, acc: unknown): unknown {
  if ((ns === null)) {
    return reverse(acc);
  } else {
    const m = xaBeLeafRwIntGuardAt(ref, head(ns), w);
    return xaBeLeafRwIgaNs(ref, tail(ns), w, (al_truthy(m) ? cons(m, acc) : acc));
  }
}

/**
 * Exact constant operand key for R3-eq false-arm equivalence: `('imm . k)` for `(imm-i k)` or `(h.const (imm-i k))`,
 * `'nil` for `(h.const (imm-nil))`, else nil.
 */
export function xaBeLeafRwR3eqConst(ref: unknown, o: unknown): unknown {
  if ((pairp(o) && al_eq(head(o), sym("imm-i")) && numberp(nth(1n, o)))) {
    return cons(sym("imm"), nth(1n, o));
  } else if (al_truthy(xaBeLeafRwVname(o))) {
    const hi = xaBeLeafRwDop(ref, xaBeLeafRwVname(o), "h.const");
    const a0 = (al_truthy(hi) ? xaBeLeafRwArg(hi, 0n) : null);
    if ((pairp(a0) &&
      al_eq(head(a0), sym("imm-i")) &&
      numberp(nth(1n, a0)) &&
      al_truthy(xaBeLeafIvFixP(nth(1n, a0))))) {
      return cons(sym("imm"), nth(1n, a0));
    } else if ((pairp(a0) && al_eq(head(a0), sym("imm-nil")))) {
      return null;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Match the `rt_b_num_eq` cold arm `cb` of an R3-eq diamond on carrier `r`: returns `(k ne-nm)` or nil. */
export function xaBeLeafRwR3eqCold(ref: unknown, cb: unknown, r: unknown, signedP: unknown): unknown {
  const hit = xaBeLeafRwR3eqColdScan(ref, xaBeLeafRbInsts(cb), r, null, null, null);
  if (((hit === null) || al_eq(hit, sym("fail")))) {
    return null;
  } else {
    const k = nth(0n, hit);
    const ne = nth(1n, hit);
    if ((numberp(k) &&
      al_truthy(xaBeLeafIvFixP(k)) &&
      (al_truthy(signedP) || (k >= 0n)) &&
      al_truthy(ne))) {
      return [k, ne];
    } else {
      return null;
    }
  }
}

export function xaBeLeafRwR3eqColdScan(ref: unknown, is: unknown, r: unknown, call: unknown, rb: unknown, ne: unknown): unknown {
  if ((is === null)) {
    if ((al_truthy(call) && al_truthy(rb) && al_truthy(ne))) {
      return [head(call), ne];
    } else {
      return null;
    }
  } else {
    const i = head(is);
    const op = xaBeLeafRwOp(i);
    const rs = xaBeLeafRwRtSym(i);
    if (((call === null) && al_equal(rs, "rt_b_num_eq") && (xaListLen(xaAirInstArgs(i)) === 3n))) {
      const a1 = xaBeLeafRwArg(i, 1n);
      const a2 = xaBeLeafRwArg(i, 2n);
      const ko = (al_truthy(xaBeLeafRwVarP(a1, r)) ? a2 : (al_truthy(xaBeLeafRwVarP(a2, r)) ? a1 : null));
      const kc = (al_truthy(ko) ? xaBeLeafRwR3eqConst(ref, ko) : null);
      if ((pairp(kc) && al_eq(head(kc), sym("imm")))) {
        return xaBeLeafRwR3eqColdScan(ref, tail(is), r, cons(tail(kc), xaBeLeafRwD0(i)), rb, ne);
      } else {
        return sym("fail");
      }
    } else if ((!al_truthy(xaBeLeafRwPureP(i)))) {
      return sym("fail");
    } else if ((al_truthy(call) &&
      (rb === null) &&
      al_equal(op, "l.val.bits") &&
      al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(i, 0n), tail(call))))) {
      return xaBeLeafRwR3eqColdScan(ref, tail(is), r, call, xaBeLeafRwD0(i), ne);
    } else if ((al_truthy(rb) &&
      (ne === null) &&
      al_equal(op, "l.ne") &&
      ((al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(i, 0n), rb)) &&
          al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(i, 1n), 7n))) ||
        (al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(i, 1n), rb)) &&
          al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(i, 0n), 7n)))))) {
      return xaBeLeafRwR3eqColdScan(ref, tail(is), r, call, rb, xaBeLeafRwD0(i));
    } else {
      return xaBeLeafRwR3eqColdScan(ref, tail(is), r, call, rb, ne);
    }
  }
}

/** Match `cmp = (l.eq w (imm-i 8*k))` (either order) in fast arm `fb` with NO other reads of `w` or `r`: returns `cmp-ins` or nil. */
export function xaBeLeafRwR3eqFastCmp(ref: unknown, fb: unknown, r: unknown, w: unknown, k: unknown): unknown {
  const hit = xaBeLeafRwR3eqFcScan(xaBeLeafRbInsts(fb), r, w, (8n * k), null);
  if ((al_truthy(hit) &&
    (!(al_eq(hit, sym("fail")))) &&
    (xaBeLeafRwCountOps(xaAirTermArgs(xaBeLeafRbTerm(fb)), r, 0n) === 0n) &&
    (xaBeLeafRwCountOps(xaAirTermArgs(xaBeLeafRbTerm(fb)), w, 0n) === 0n))) {
    return hit;
  } else {
    return null;
  }
}

export function xaBeLeafRwR3eqFcScan(is: unknown, r: unknown, w: unknown, k8: unknown, found: unknown): unknown {
  if ((is === null)) {
    return found;
  } else {
    const i = head(is);
    const op = xaBeLeafRwOp(i);
    const as = xaAirInstArgs(i);
    if ((!al_truthy(xaBeLeafRwPureP(i)))) {
      return sym("fail");
    } else if (((found === null) &&
      al_equal(op, "l.eq") &&
      (xaListLen(as) === 2n) &&
      ((al_truthy(xaBeLeafRwVarP(head(as), w)) && al_truthy(xaBeLeafRwImmP(nth(1n, as), k8))) ||
        (al_truthy(xaBeLeafRwVarP(nth(1n, as), w)) && al_truthy(xaBeLeafRwImmP(head(as), k8)))))) {
      return xaBeLeafRwR3eqFcScan(tail(is), r, w, k8, i);
    } else if (((xaBeLeafRwCountOps(as, r, 0n) > 0n) || (xaBeLeafRwCountOps(as, w, 0n) > 0n))) {
      return sym("fail");
    } else {
      return xaBeLeafRwR3eqFcScan(tail(is), r, w, k8, found);
    }
  }
}

/** Unwrap optional `(l.fix.word (l.shl sel 3))` around a `l.select` return value for R3-eq `"ret"` arm matching. */
export function xaBeLeafRwR3eqRetSel(ref: unknown, o: unknown): unknown {
  const vn = xaBeLeafRwVname(o);
  const i0 = (al_truthy(vn) ? xaBeLeafRwDinst(ref, vn) : null);
  if ((i0 === null)) {
    return null;
  } else if (al_equal(xaBeLeafRwOp(i0), "l.select")) {
    return i0;
  } else if (al_equal(xaBeLeafRwOp(i0), "l.fix.word")) {
    const s1 = xaBeLeafRwDop(ref, xaBeLeafRwVname(xaBeLeafRwArg(i0, 0n)), "l.shl");
    const v2 = (
      (al_truthy(s1) && al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(s1, 1n), 3n)))
        ? xaBeLeafRwVname(xaBeLeafRwArg(s1, 0n))
        : null
    );
    if (al_truthy(v2)) {
      return xaBeLeafRwDop(ref, v2, "l.select");
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Verify false-case equivalence between fast arm `fb` (condition `fc`) and cold arm `cb` (condition `cc`). */
export function xaBeLeafRwR3eqFalseEqP(ref: unknown, fb: unknown, fc: unknown, cb: unknown, cc: unknown): unknown {
  const ft = xaBeLeafRwTop(fb);
  const ct = xaBeLeafRwTop(cb);
  const fta = xaAirTermArgs(xaBeLeafRbTerm(fb));
  const cta = xaAirTermArgs(xaBeLeafRbTerm(cb));
  if ((al_equal(ft, "br") &&
    al_equal(ct, "br") &&
    al_truthy(xaBeLeafRwVarP(head(fta), fc)) &&
    al_truthy(xaBeLeafRwVarP(head(cta), cc)) &&
    al_equal(nth(2n, fta), nth(2n, cta)))) {
    return true;
  } else if ((al_equal(ft, "jump") &&
    al_equal(ct, "jump") &&
    pairp(fta) &&
    pairp(cta) &&
    al_equal(nth(1n, head(fta)), nth(1n, head(cta))) &&
    (xaListLen(nth(2n, head(fta))) === 1n) &&
    (xaListLen(nth(2n, head(cta))) === 1n))) {
    const sf = xaBeLeafRwR3eqRetSel(ref, head(nth(2n, head(fta))));
    const sc = xaBeLeafRwR3eqRetSel(ref, head(nth(2n, head(cta))));
    const fv = (
      (al_truthy(sf) && al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(sf, 0n), fc)))
        ? xaBeLeafRwR3eqConst(ref, xaBeLeafRwArg(sf, 2n))
        : null
    );
    const cv = (
      (al_truthy(sc) && al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(sc, 0n), cc)))
        ? xaBeLeafRwR3eqConst(ref, xaBeLeafRwArg(sc, 2n))
        : null
    );
    return (al_bool((!(fv === null))) && al_equal(fv, cv));
  } else if ((al_equal(ft, "ret") &&
    al_equal(ct, "ret") &&
    pairp(fta) &&
    pairp(cta) &&
    (tail(fta) === null) &&
    (tail(cta) === null))) {
    const sf = xaBeLeafRwR3eqRetSel(ref, head(fta));
    const sc = xaBeLeafRwR3eqRetSel(ref, head(cta));
    const fv = (
      (al_truthy(sf) && al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(sf, 0n), fc)))
        ? xaBeLeafRwR3eqConst(ref, xaBeLeafRwArg(sf, 2n))
        : null
    );
    const cv = (
      (al_truthy(sc) && al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(sc, 0n), cc)))
        ? xaBeLeafRwR3eqConst(ref, xaBeLeafRwArg(sc, 2n))
        : null
    );
    return (al_bool((!(fv === null))) && al_equal(fv, cv));
  } else {
    return null;
  }
}

/**
 * Match a tag-guarded fixnum-constant equality diamond headed by `hn` on wide-read carrier `r` (word `w`):
 * returns `(hn fn cn n1 tr cmp-ins k tn c0 g1)` or nil.
 */
export function xaBeLeafRwR3eqAt(ref: unknown, hn: unknown, r: unknown, w: unknown, signedP: unknown): unknown {
  const h = xaBeLeafRwBlk(ref, hn);
  const ta = ((al_truthy(h) && al_equal(xaBeLeafRwTop(h), "br")) ? xaAirTermArgs(xaBeLeafRbTerm(h)) : null);
  const c0 = (al_truthy(ta) ? xaBeLeafRwVname(head(ta)) : null);
  const ci = xaBeLeafRwDop(ref, c0, "l.eq");
  const tn = (
    (al_truthy(ci) && al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(ci, 1n), 0n)))
      ? xaBeLeafRwVname(xaBeLeafRwArg(ci, 0n))
      : null
  );
  const ti = xaBeLeafRwDop(ref, tn, "l.and");
  const fn = (
    (al_truthy(ti) &&
      al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(ti, 1n), 7n)) &&
      al_truthy(xaBeLeafRwWordEqP(ref, xaBeLeafRwVname(xaBeLeafRwArg(ti, 0n)), w)))
      ? nth(1n, nth(1n, ta))
      : null
  );
  const n1c = (al_truthy(fn) ? nth(1n, nth(2n, ta)) : null);
  const fb = (al_truthy(fn) ? xaBeLeafRwBlk(ref, fn) : null);
  const nb = (al_truthy(n1c) ? xaBeLeafRwBlk(ref, n1c) : null);
  if ((!(al_truthy(fb) &&
    al_truthy(nb) &&
    (!(al_equal(fn, n1c))) &&
    (nth(2n, nth(1n, ta)) === null) &&
    (nth(2n, nth(2n, ta)) === null) &&
    al_truthy(xaBeLeafRwSingleEntryP(ref, fn, hn, 1n)) &&
    al_truthy(xaBeLeafRwSingleEntryP(ref, n1c, hn, 2n))))) {
    return null;
  } else {
    const directCold = xaBeLeafRwColdP(nb);
    const nta = (
      ((!al_truthy(directCold)) && al_equal(xaBeLeafRwTop(nb), "br"))
        ? xaAirTermArgs(xaBeLeafRbTerm(nb))
        : null
    );
    const g1 = (al_truthy(nta) ? xaBeLeafRwVname(head(nta)) : null);
    const g1i = xaBeLeafRwDop(ref, g1, "l.eq");
    const n1Ok = (
      (!al_truthy(directCold))
        ? (
          al_truthy(g1i)
            ? (
              al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(g1i, 0n), tn))
                ? (
                  al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(g1i, 1n), 6n))
                    ? (
                      al_equal(xaBeLeafRbInsts(nb), [g1i]) &&
                      (
                        al_bool((xaBeLeafRwNuses(ref, g1) === 1n)) &&
                        (al_bool((nth(2n, nth(1n, nta)) === null)) && al_bool((nth(2n, nth(2n, nta)) === null)))
                      )
                    )
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
    const cn = (al_truthy(directCold) ? n1c : (al_truthy(n1Ok) ? nth(1n, nth(1n, nta)) : null));
    const tr = (al_truthy(n1Ok) ? nth(1n, nth(2n, nta)) : null);
    const cb = (al_truthy(cn) ? xaBeLeafRwBlk(ref, cn) : null);
    const trb = (al_truthy(tr) ? xaBeLeafRwBlk(ref, tr) : null);
    const trOk = (
      al_truthy(directCold)
        ? directCold
        : (
          al_truthy(trb)
            ? (
              al_truthy(xaBeLeafRwColdP(trb))
                ? (
                  (xaBeLeafRbInsts(trb) === null)
                    ? (
                      al_truthy(xaBeLeafRwTypeTrapP(xaBeLeafRbTerm(trb)))
                        ? (
                          al_truthy(xaBeLeafRwSingleEntryP(ref, tr, n1c, 2n))
                            ? xaBeLeafRwSingleEntryP(ref, cn, n1c, 1n)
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
    );
    const cm = (
      (al_truthy(cb) &&
        al_truthy(trOk) &&
        al_truthy(xaBeLeafRwColdP(cb)) &&
        al_truthy(xaBeLeafRwLocalDefsP(ref, cb)))
        ? xaBeLeafRwR3eqCold(ref, cb, r, signedP)
        : null
    );
    const cmp = (al_truthy(cm) ? xaBeLeafRwR3eqFastCmp(ref, fb, r, w, nth(0n, cm)) : null);
    if ((al_truthy(cmp) &&
      al_truthy(xaBeLeafRwR3eqFalseEqP(ref, fb, xaBeLeafRwD0(cmp), cb, nth(1n, cm))))) {
      return [hn, fn, cn, (al_truthy(directCold) ? null : n1c), tr, cmp, nth(0n, cm), tn, c0, g1];
    } else {
      return null;
    }
  }
}

/** Collect all matched R3-eq diamonds on `(r, w)` across ref's blocks. */
export function xaBeLeafRwR3eqAll(ref: unknown, r: unknown, w: unknown, signedP: unknown): unknown {
  return xaBeLeafRwR3eqAllNs(ref, (ref.get("order") ?? null), r, w, signedP, null);
}

export function xaBeLeafRwR3eqAllNs(ref: unknown, ns: unknown, r: unknown, w: unknown, signedP: unknown, acc: unknown): unknown {
  if ((ns === null)) {
    return reverse(acc);
  } else {
    const m = xaBeLeafRwR3eqAt(ref, head(ns), r, w, signedP);
    return xaBeLeafRwR3eqAllNs(ref, tail(ns), r, w, signedP, (al_truthy(m) ? cons(m, acc) : acc));
  }
}

/** True when cold block `cbn` is the cold arm of a matched R3-eq diamond on `r`. */
export function xaBeLeafRwR3eqColdP(ref: unknown, cbn: unknown, r: unknown, signedP: unknown): unknown {
  const prs = xaBeLeafRwRefsTo(ref, cbn);
  return (
    pairp(prs)
      ? (
        (tail(prs) === null)
          ? (() => {
            const p0 = nth(0n, head(prs));
            const prs2 = xaBeLeafRwRefsTo(ref, p0);
            return al_or(
              xaBeLeafRwR3eqAtAnywP(ref, p0, r, cbn, signedP),
              () => (
                pairp(prs2)
                  ? (
                    (tail(prs2) === null)
                      ? xaBeLeafRwR3eqAtAnywP(ref, nth(0n, head(prs2)), r, cbn, signedP)
                      : null
                  )
                  : null
              )
            );
          })()
          : null
      )
      : null
  );
}

export function xaBeLeafRwR3eqAtAnywP(ref: unknown, hn: unknown, r: unknown, cbn: unknown, signedP: unknown): unknown {
  const h = xaBeLeafRwBlk(ref, hn);
  const ta = ((al_truthy(h) && al_equal(xaBeLeafRwTop(h), "br")) ? xaAirTermArgs(xaBeLeafRbTerm(h)) : null);
  const c0 = (al_truthy(ta) ? xaBeLeafRwVname(head(ta)) : null);
  const ci = xaBeLeafRwDop(ref, c0, "l.eq");
  const tn = (
    (al_truthy(ci) && al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(ci, 1n), 0n)))
      ? xaBeLeafRwVname(xaBeLeafRwArg(ci, 0n))
      : null
  );
  const ti = xaBeLeafRwDop(ref, tn, "l.and");
  const w = (
    (al_truthy(ti) && al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(ti, 1n), 7n)))
      ? xaBeLeafRwVname(xaBeLeafRwArg(ti, 0n))
      : null
  );
  const m = (
    (al_truthy(w) && al_truthy(xaBeLeafRwWordOfP(ref, w, r)))
      ? xaBeLeafRwR3eqAt(ref, hn, r, w, signedP)
      : null
  );
  return (al_truthy(m) ? al_equal(nth(2n, m), cbn) : null);
}

/** Apply all matched R3-eq diamonds `(hn fn cn n1 tr cmp k tn c0 g1)` using raw loaded word `raw-w`. */
export function xaBeLeafRwR3eqApplyAll(ref: unknown, eqs: unknown, rawW: unknown): unknown {
  if ((eqs === null)) {
    return ref;
  } else {
    const e = head(eqs);
    const hn = nth(0n, e);
    const fn = nth(1n, e);
    const cn = nth(2n, e);
    const n1 = nth(3n, e);
    const tr = nth(4n, e);
    const cmp = nth(5n, e);
    const k = nth(6n, e);
    const dead = xaAppendFast([cn], (al_truthy(n1) ? [n1, tr] : null));
    const r1 = (
      al_truthy(xaBeLeafRwBlk(ref, hn))
        ? (() => {
          const ni = xaAirMkInst(
            xaAirInstDsts(cmp),
            "l.eq",
            [[sym("var"), rawW], [sym("imm-i"), k]],
            xaAirInstFacts(cmp),
            xaAirInstSrc(cmp),
            xaAirInstAttrs(cmp)
          );
          const ra = xaBeLeafRwReplInst(ref, fn, cmp, ni);
          const rb = xaBeLeafRwSetTerm(ra, hn, xaAirMkTerm("jump", [[sym("blk-ref"), fn, null]], null, null));
          return xaBeLeafRwPrune(xaBeLeafRwRmBlks(rb, dead));
        })()
        : ref
    );
    return xaBeLeafRwR3eqApplyAll(r1, tail(eqs), rawW);
  }
}

/**
 * Classify the reads of the join parameter r: `ret`, edge arguments into pass-through parameters, the exact
 * `-> int` return-guard exemption, R3-eq fixnum-constant equality diamonds, an R4 diamond head, or the cold
 * `rt_w1d_val_to_low_u64` arm of an R4 diamond. Returns `(guards words tags eqs)` or 'fail.
 */
export function xaBeLeafRwR3Closure(ref: unknown, pset: unknown, r: unknown, ss: unknown, gs: unknown, ws: unknown): unknown {
  return xaBeLeafRwR3ClosureT(ref, pset, r, ss, gs, ws, null, null, true);
}

export function xaBeLeafRwR3ClosureT(ref: unknown, pset: unknown, r: unknown, ss: unknown, gs: unknown, ws: unknown, ts: unknown, eqs: unknown, signedP: unknown): unknown {
  if ((ss === null)) {
    return [gs, ws, ts, eqs];
  } else {
    const s = head(ss);
    const i = nth(2n, s);
    if (al_truthy(xaBeLeafRwEdgeSiteP(ref, s, r, pset))) {
      return xaBeLeafRwR3ClosureT(ref, pset, r, tail(ss), gs, ws, ts, eqs, signedP);
    } else if ((al_eq(nth(1n, s), sym("term")) && al_equal(al_str(xaAirTermOp(i)), "ret"))) {
      return xaBeLeafRwR3ClosureT(ref, pset, r, tail(ss), gs, ws, ts, eqs, signedP);
    } else if ((al_eq(nth(1n, s), sym("inst")) &&
      al_equal(xaBeLeafRwOp(i), "call.rt") &&
      al_equal(xaBeLeafRwRtSym(i), "rt_w1d_val_to_low_u64"))) {
      return xaBeLeafRwR3ClosureT(ref, pset, r, tail(ss), gs, ws, ts, eqs, signedP);
    } else if ((al_eq(nth(1n, s), sym("inst")) &&
      al_equal(xaBeLeafRwOp(i), "call.rt") &&
      al_equal(xaBeLeafRwRtSym(i), "rt_b_num_eq") &&
      al_truthy(xaBeLeafRwR3eqColdP(ref, nth(0n, s), r, signedP)))) {
      return xaBeLeafRwR3ClosureT(ref, pset, r, tail(ss), gs, ws, ts, eqs, signedP);
    } else if ((al_eq(nth(1n, s), sym("inst")) && al_equal(xaBeLeafRwOp(i), "l.val.bits"))) {
      const w = xaBeLeafRwD0(i);
      const gs1 = xaBeLeafRwIntGuardsAll(ref, w);
      const eqs1 = xaBeLeafRwR3eqAll(ref, r, w, signedP);
      const wt = xaBeLeafRwU64W(ref, w, xaBeLeafRwSites(ref, w), null);
      if (((gs1 === null) && (eqs1 === null) && al_eq(wt, sym("fail")))) {
        return sym("fail");
      } else {
        return xaBeLeafRwR3ClosureT(ref, pset, r, tail(ss), xaAppendFast(gs1, gs), cons(w, ws), xaAppendFast((al_eq(wt, sym("fail")) ? null : wt), xaAppendFast(xaBeLeafRwR3eqTags(eqs1, null), ts)), xaAppendFast(eqs1, eqs), signedP);
      }
    } else {
      return sym("fail");
    }
  }
}

export function xaBeLeafRwR3eqTags(eqs: unknown, acc: unknown): unknown {
  if ((eqs === null)) {
    return acc;
  } else {
    return xaBeLeafRwR3eqTags(tail(eqs), cons(nth(7n, head(eqs)), acc));
  }
}

/**
 * (R3) Wide-read collapse at join jn: replace the join parameter by the raw loaded word (sort `i64-raw`, return
 * provenance signed for `rt_ffi_read_i64`, unsigned for `rt_ffi_read_u64_be`), delete the pure `ffok_` arm and the
 * cold reread (unobservable under the stable-storage precondition and the nontrapping-read proof), and consume every
 * use of the parameter in the same transaction.
 */
export function xaBeLeafRwR3(ref: unknown, jn: unknown): unknown {
  const m = xaBeLeafRwR3Match(ref, jn);
  if ((m === null)) {
    return sym("fail");
  } else {
    const ra = xaBeLeafRwAn(ref);
    const ref1 = head(ra);
    const an = tail(ra);
    const r = (al_eq(an, sym("fail")) ? null : head(head(xaBeLeafRbParams(xaBeLeafRwBlk(ref1, jn)))));
    const signedP = al_equal(nth(3n, m), "rt_ffi_read_i64");
    const pset = (al_truthy(r) ? xaBeLeafRwPassClosure(ref1, [r]) : null);
    const cl = (
      (al_truthy(r) && al_truthy(xaBeLeafRwR3SafeP(ref1, an, m)))
        ? xaBeLeafRwR3ClosureT(ref1, pset, r, xaBeLeafRwSites(ref1, r), null, null, null, null, signedP)
        : sym("fail")
    );
    if (al_eq(cl, sym("fail"))) {
      return sym("fail");
    } else {
      const w = nth(4n, m);
      const r0 = xaBeLeafRwR3eqApplyAll(ref1, nth(3n, cl), w);
      const r1 = xaBeLeafRwFoldGuards(r0, nth(0n, cl));
      const r2 = xaBeLeafRwCollapseQ(r1, r, xaBeLeafRwDiamondHeads(r1, r, (r1.get("order") ?? null), null, null));
      const sw = xaAppendFast(xaBeLeafRwTagEqs(ref1, nth(2n, cl), null), xaAppendFast(nth(2n, cl), nth(1n, cl)));
      const r3 = (al_eq(r2, sym("fail")) ? sym("fail") : xaBeLeafRwSweep(xaBeLeafRwR3Apply(r2, jn, m, r, w), sw));
      if ((al_eq(r3, sym("fail")) ||
        (!(al_truthy(xaBeLeafRwClosureEmptyP(r3, cons(w, xaBeLeafRwListRm(pset, r)))))))) {
        return sym("fail");
      } else {
        return xaBeLeafRwDirty(
          xaBeLeafRwLog(
            mapPut(xaBeLeafRwRetypeAll(r3, xaBeLeafRwListRm(pset, r), "i64"), "rp", xaBeLeafRwRpAll((r3.get("rp") ?? null), cons(w, xaBeLeafRwListRm(pset, r)), (al_truthy(signedP) ? sym("signed") : sym("unsigned")))),
            [sym("r3"), jn, nth(3n, m)]
          )
        );
      }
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
    const g = head(gs);
    return xaBeLeafRwFoldGuards((
      (al_truthy(xaBeLeafRwBlk(ref, nth(0n, g))) && al_truthy(xaBeLeafRwBlk(ref, nth(1n, g))))
        ? xaBeLeafRwGuardFoldKeep(ref, g)
        : ref
    ), tail(gs));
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
 * Cold write call of an R3w cold block `cb`: either `((call.rt ...))` (4 args) or `((= c (h.const (i k))) (call.rt ... c ...))`
 * where the cold-sunk pure fixnum offset constant c is used solely as arg 2 (offv).
 */
export function xaBeLeafRwR3wColdCall(ref: unknown, cb: unknown): unknown {
  const ci = ((al_truthy(cb) && al_truthy(xaBeLeafRwColdP(cb))) ? xaBeLeafRbInsts(cb) : null);
  if ((pairp(ci) && (tail(ci) === null) && (xaListLen(xaAirInstArgs(head(ci))) === 4n))) {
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
      (xaListLen(xaAirInstArgs(call)) === 4n) &&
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

/** True when terminator tm is `(jump jn)` (0 args) or `(jump jn x)` (1 arg). */
export function xaBeLeafRwR3wJmpP(tm: unknown, jn: unknown): unknown {
  const ta = xaAirTermArgs(tm);
  return (
    al_equal(al_str(xaAirTermOp(tm)), "jump") &&
    (
      pairp(ta) &&
      (al_equal(nth(1n, head(ta)), jn) && al_bool((xaListLen(nth(2n, head(ta))) <= 1n)))
    )
  );
}

/** Address and value operand of an `i64` `l.store`/`l.storex` instruction: `(wp wo-or-nil disp val-op)` or nil. */
export function xaBeLeafRwStoreAddr(ref: unknown, st: unknown): unknown {
  const op = xaBeLeafRwOp(st);
  const as = xaAirInstArgs(st);
  const pi = (
    ((al_equal(op, "l.store") || al_equal(op, "l.storex")) &&
      al_truthy(xaBeLeafOpTyP(nth(0n, as), "i64")))
      ? xaBeLeafRwDop(ref, xaBeLeafRwVname(nth(1n, as)), "l.i64.to.ptr")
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
  } else if ((al_equal(op, "l.store") &&
    (xaListLen(as) === 4n) &&
    pairp(nth(2n, as)) &&
    al_eq(head(nth(2n, as)), sym("imm-i")))) {
    return [wp, null, nth(1n, nth(2n, as)), nth(3n, as)];
  } else if ((al_equal(op, "l.storex") &&
    (xaListLen(as) === 6n) &&
    al_truthy(xaBeLeafRwImmP(nth(3n, as), 1n)) &&
    al_truthy(xaBeLeafRwImmP(nth(4n, as), 0n)))) {
    const oi = xaBeLeafRwDop(ref, xaBeLeafRwVname(nth(2n, as)), "l.sar");
    if ((al_truthy(oi) && al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(oi, 1n), 3n)))) {
      return [wp, xaBeLeafRwVname(xaBeLeafRwArg(oi, 0n)), null, nth(5n, as)];
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Single effect instruction of block sb (must be an `l.store`/`l.storex`, all other instructions pure), else nil. */
export function xaBeLeafRwR3wOnlyStore(is: unknown, found: unknown): unknown {
  if ((is === null)) {
    return found;
  } else if ((al_equal(xaBeLeafRwOp(head(is)), "l.store") || al_equal(xaBeLeafRwOp(head(is)), "l.storex"))) {
    if (al_truthy(found)) {
      return null;
    } else {
      return xaBeLeafRwR3wOnlyStore(tail(is), head(is));
    }
  } else if (al_truthy(xaBeLeafRwPureP(head(is)))) {
    return xaBeLeafRwR3wOnlyStore(tail(is), found);
  } else {
    return null;
  }
}

/**
 * Unboxed word `(raw-name . rp)` of a boxed value `val-v` (`rt_w1d_u64_to_val` -> 'unsigned, `rt_w1d_i64_to_val` ->
 * 'signed), verified within the value domain of write builtin sym at block ffo; nil when unprovable.
 */
export function xaBeLeafRwR3wRaw(ref: unknown, an: unknown, ffo: unknown, sym_2: unknown, valV: unknown): unknown {
  const vn = xaBeLeafRwVname(valV);
  const vi = (al_truthy(vn) ? xaBeLeafRwDinst(ref, vn) : null);
  const rs = (al_truthy(vi) ? xaBeLeafRwRtSym(vi) : "");
  const rw = (
    (al_truthy(vi) && (xaListLen(xaAirInstArgs(vi)) === 2n))
      ? xaBeLeafRwVname(xaBeLeafRwArg(vi, 1n))
      : null
  );
  const av = (
    (al_truthy(rw) && al_equal(xaBeLeafRwTy(ref, rw), "i64"))
      ? xaBeLeafRwAv(an, ffo, [sym("var"), rw])
      : null
  );
  if ((av === null)) {
    return null;
  } else if ((al_equal(sym_2, "rt_ffi_write_i64") && al_equal(rs, "rt_w1d_i64_to_val"))) {
    return cons(rw, vn);
  } else if ((al_equal(sym_2, "rt_ffi_write_i64") &&
    al_equal(rs, "rt_w1d_u64_to_val") &&
    (xaBeLeafIvUhi(av) <= xaBeLeafIvSmax()))) {
    return cons(rw, vn);
  } else if ((al_equal(sym_2, "rt_ffi_write_u64_be") && al_equal(rs, "rt_w1d_u64_to_val"))) {
    return cons(rw, vn);
  } else if ((al_equal(sym_2, "rt_ffi_write_u64_be") &&
    al_equal(rs, "rt_w1d_i64_to_val") &&
    (xaBeLeafIvLo(av) >= 0n))) {
    return cons(rw, vn);
  } else {
    return null;
  }
}

/** Split predecessors rs of join jn into `(non-cold-list . cold-list)`. */
export function xaBeLeafRwR3wSplit(ref: unknown, rs: unknown, nc: unknown, cl: unknown): unknown {
  if ((rs === null)) {
    return cons(reverse(nc), reverse(cl));
  } else {
    const bn = nth(0n, head(rs));
    const b = xaBeLeafRwBlk(ref, bn);
    if (al_truthy(xaBeLeafRwColdP(b))) {
      return xaBeLeafRwR3wSplit(ref, tail(rs), nc, cons(bn, cl));
    } else {
      return xaBeLeafRwR3wSplit(ref, tail(rs), cons(bn, nc), cl);
    }
  }
}

/**
 * Match the `rt_ffi_write_i64` or `rt_ffi_write_u64_be` value-tag diamond at join jn:
 * `(ffo store-blk st-ins shift-name bswap-ins-or-nil raw-name box-name sweep-names)` or nil.
 */
export function xaBeLeafRwR3wMatch(ref: unknown, an: unknown, jn: unknown): unknown {
  const jb = xaBeLeafRwBlk(ref, jn);
  const ps = (al_truthy(jb) ? xaBeLeafRbParams(jb) : null);
  const pOk = (
    al_truthy(jb)
      ? (
        al_bool((ps === null)) ||
        (al_bool((tail(ps) === null)) && al_bool((xaBeLeafRwNuses(ref, head(head(ps))) === 0n)))
      )
      : null
  );
  const sp = (al_truthy(pOk) ? xaBeLeafRwR3wSplit(ref, xaBeLeafRwRefsTo(ref, jn), null, null) : null);
  const nc = (al_truthy(sp) ? head(sp) : null);
  const cl = (al_truthy(sp) ? tail(sp) : null);
  const sbn = ((pairp(nc) && (tail(nc) === null)) ? head(nc) : null);
  const ncl = xaListLen(cl);
  if (((sbn === null) || (!((ncl === 1n) || (ncl === 2n))))) {
    return null;
  } else if ((ncl === 1n)) {
    return xaBeLeafRwR3wI64(ref, an, jn, sbn, head(cl));
  } else {
    return xaBeLeafRwR3wU64be(ref, an, jn, sbn, nth(0n, cl), nth(1n, cl));
  }
}

/** Match `rt_ffi_write_i64` shape: `ffo -(fvf)-> sbn, cn -> jn`. */
export function xaBeLeafRwR3wI64(ref: unknown, an: unknown, jn: unknown, sbn: unknown, cn: unknown): unknown {
  const cb = xaBeLeafRwBlk(ref, cn);
  const call = xaBeLeafRwR3wColdCall(ref, cb);
  const crs = xaBeLeafRwRefsTo(ref, cn);
  const ffo = (
    (al_truthy(call) &&
      al_equal(xaBeLeafRwRtSym(call), "rt_ffi_write_i64") &&
      pairp(crs) &&
      (tail(crs) === null) &&
      (nth(1n, head(crs)) === 2n))
      ? nth(0n, head(crs))
      : null
  );
  const sb = xaBeLeafRwBlk(ref, sbn);
  const st = (
    (al_truthy(ffo) &&
      al_truthy(xaBeLeafRwSingleEntryP(ref, sbn, ffo, 1n)) &&
      al_truthy(xaBeLeafRwSingleEntryP(ref, cn, ffo, 2n)) &&
      al_truthy(xaBeLeafRwR3wJmpP(xaBeLeafRbTerm(sb), jn)) &&
      al_truthy(xaBeLeafRwR3wJmpP(xaBeLeafRbTerm(cb), jn)))
      ? xaBeLeafRwR3wOnlyStore(xaBeLeafRbInsts(sb), null)
      : null
  );
  const ad = (al_truthy(st) ? xaBeLeafRwStoreAddr(ref, st) : null);
  const valV = (al_truthy(call) ? xaBeLeafRwArg(call, 3n) : null);
  const fvf = (al_truthy(ffo) ? xaBeLeafRwR3wTagBr(ref, ffo, xaBeLeafRwVname(valV)) : null);
  const shi = (al_truthy(ad) ? xaBeLeafRwDop(ref, xaBeLeafRwVname(nth(3n, ad)), "l.sar") : null);
  const shOk = (
    al_truthy(shi)
      ? (
        al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(shi, 1n), 3n))
          ? xaBeLeafRwWordOfP(ref, xaBeLeafRwVname(xaBeLeafRwArg(shi, 0n)), xaBeLeafRwVname(valV))
          : null
      )
      : null
  );
  const raw = (
    (al_truthy(fvf) &&
      al_truthy(shOk) &&
      al_truthy(xaBeLeafRwAddrSafeP(ref, an, sbn, ad, xaBeLeafRwArg(call, 1n), xaBeLeafRwArg(call, 2n))))
      ? xaBeLeafRwR3wRaw(ref, an, ffo, "rt_ffi_write_i64", valV)
      : null
  );
  if (al_truthy(raw)) {
    return [ffo, sbn, st, xaBeLeafRwD0(shi), null, head(raw), tail(raw), fvf];
  } else {
    return null;
  }
}

/** Match `rt_ffi_write_u64_be` shape: `ffo -(fvf)-> ffv, c0; ffv -(ffq: fvw >= 0)-> sbn, c1 -> jn`. */
export function xaBeLeafRwR3wU64be(ref: unknown, an: unknown, jn: unknown, sbn: unknown, ca: unknown, cb0: unknown): unknown {
  const sbrs = xaBeLeafRwRefsTo(ref, sbn);
  const ffv = (
    (pairp(sbrs) && (tail(sbrs) === null) && (nth(1n, head(sbrs)) === 1n))
      ? nth(0n, head(sbrs))
      : null
  );
  const c1 = ((al_truthy(ffv) && al_truthy(xaBeLeafRwSingleEntryP(ref, ca, ffv, 2n))) ? ca : ((al_truthy(ffv) && al_truthy(xaBeLeafRwSingleEntryP(ref, cb0, ffv, 2n))) ? cb0 : null));
  const c0 = (al_truthy(c1) ? (al_equal(c1, ca) ? cb0 : ca) : null);
  const vrs = (al_truthy(ffv) ? xaBeLeafRwRefsTo(ref, ffv) : null);
  const ffo = (
    (al_truthy(c0) &&
      pairp(vrs) &&
      (tail(vrs) === null) &&
      (nth(1n, head(vrs)) === 1n) &&
      al_truthy(xaBeLeafRwSingleEntryP(ref, c0, nth(0n, head(vrs)), 2n)))
      ? nth(0n, head(vrs))
      : null
  );
  const b0 = (al_truthy(c0) ? xaBeLeafRwBlk(ref, c0) : null);
  const b1 = (al_truthy(c1) ? xaBeLeafRwBlk(ref, c1) : null);
  const k0 = xaBeLeafRwR3wColdCall(ref, b0);
  const k1 = xaBeLeafRwR3wColdCall(ref, b1);
  const valV = (
    (al_truthy(k0) &&
      al_truthy(k1) &&
      al_equal(xaBeLeafRwRtSym(k0), "rt_ffi_write_u64_be") &&
      al_equal(xaBeLeafRwRtSym(k1), "rt_ffi_write_u64_be") &&
      al_equal(xaBeLeafRwArg(k0, 1n), xaBeLeafRwArg(k1, 1n)) &&
      al_equal(xaBeLeafRwArg(k0, 3n), xaBeLeafRwArg(k1, 3n)))
      ? xaBeLeafRwArg(k0, 3n)
      : null
  );
  const vb = (al_truthy(ffv) ? xaBeLeafRwBlk(ref, ffv) : null);
  const vi = (al_truthy(vb) ? xaBeLeafRbInsts(vb) : null);
  const ffq = (
    (al_truthy(valV) &&
      pairp(vi) &&
      (tail(vi) === null) &&
      al_equal(xaBeLeafRwOp(head(vi)), "l.ge") &&
      al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(head(vi), 1n), 0n)) &&
      al_truthy(xaBeLeafRwWordOfP(ref, xaBeLeafRwVname(xaBeLeafRwArg(head(vi), 0n)), xaBeLeafRwVname(valV))) &&
      al_equal(xaBeLeafRwTop(vb), "br") &&
      al_truthy(xaBeLeafRwVarP(head(xaAirTermArgs(xaBeLeafRbTerm(vb))), xaBeLeafRwD0(head(vi)))))
      ? xaBeLeafRwD0(head(vi))
      : null
  );
  const sb = xaBeLeafRwBlk(ref, sbn);
  const st = (
    (al_truthy(ffo) &&
      al_truthy(ffq) &&
      al_truthy(xaBeLeafRwR3wJmpP(xaBeLeafRbTerm(sb), jn)) &&
      al_truthy(xaBeLeafRwR3wJmpP(xaBeLeafRbTerm(b0), jn)) &&
      al_truthy(xaBeLeafRwR3wJmpP(xaBeLeafRbTerm(b1), jn)))
      ? xaBeLeafRwR3wOnlyStore(xaBeLeafRbInsts(sb), null)
      : null
  );
  const ad = (al_truthy(st) ? xaBeLeafRwStoreAddr(ref, st) : null);
  const bsi = (al_truthy(ad) ? xaBeLeafRwDop(ref, xaBeLeafRwVname(nth(3n, ad)), "l.bswap") : null);
  const shi = (al_truthy(bsi) ? xaBeLeafRwDop(ref, xaBeLeafRwVname(xaBeLeafRwArg(bsi, 0n)), "l.shr") : null);
  const shOk = (
    al_truthy(shi)
      ? (
        al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(shi, 1n), 3n))
          ? xaBeLeafRwWordOfP(ref, xaBeLeafRwVname(xaBeLeafRwArg(shi, 0n)), xaBeLeafRwVname(valV))
          : null
      )
      : null
  );
  const fvf = (al_truthy(ffo) ? xaBeLeafRwR3wTagBr(ref, ffo, xaBeLeafRwVname(valV)) : null);
  const raw = (
    (al_truthy(fvf) &&
      al_truthy(shOk) &&
      al_truthy(xaBeLeafRwAddrSafeP(ref, an, sbn, ad, xaBeLeafRwArg(k0, 1n), xaBeLeafRwArg(k0, 2n))) &&
      al_truthy(xaBeLeafRwAddrSafeP(ref, an, sbn, ad, xaBeLeafRwArg(k1, 1n), xaBeLeafRwArg(k1, 2n))))
      ? xaBeLeafRwR3wRaw(ref, an, ffo, "rt_ffi_write_u64_be", valV)
      : null
  );
  if (al_truthy(raw)) {
    return [ffo, sbn, st, xaBeLeafRwD0(shi), bsi, head(raw), tail(raw), cons(ffq, fvf)];
  } else {
    return null;
  }
}

/** Match `br (l.eq (l.and (l.val.bits vn) 7) 0)` at block ffo; returns `(fvf fvt fvw)` or nil. */
export function xaBeLeafRwR3wTagBr(ref: unknown, ffo: unknown, vn: unknown): unknown {
  const b = xaBeLeafRwBlk(ref, ffo);
  const ta = ((al_truthy(b) && al_equal(xaBeLeafRwTop(b), "br")) ? xaAirTermArgs(xaBeLeafRbTerm(b)) : null);
  const c = (al_truthy(ta) ? xaBeLeafRwVname(head(ta)) : null);
  const ci = xaBeLeafRwDop(ref, c, "l.eq");
  const t1 = (
    (al_truthy(ci) && al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(ci, 1n), 0n)))
      ? xaBeLeafRwVname(xaBeLeafRwArg(ci, 0n))
      : null
  );
  const ti = xaBeLeafRwDop(ref, t1, "l.and");
  const w = (
    (al_truthy(ti) && al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(ti, 1n), 7n)))
      ? xaBeLeafRwVname(xaBeLeafRwArg(ti, 0n))
      : null
  );
  if ((al_truthy(vn) && al_truthy(w) && al_truthy(xaBeLeafRwWordOfP(ref, w, vn)))) {
    return [c, t1, w];
  } else {
    return null;
  }
}

/** Fast structural pre-check for R3w candidate join jn (avoids running `iv-analyze` on non-join blocks). */
export function xaBeLeafRwR3wPreP(ref: unknown, jn: unknown): unknown {
  const jb = xaBeLeafRwBlk(ref, jn);
  const ps = (al_truthy(jb) ? xaBeLeafRbParams(jb) : null);
  const pOk = (
    al_truthy(jb)
      ? (
        al_bool((ps === null)) ||
        (al_bool((tail(ps) === null)) && al_bool((xaBeLeafRwNuses(ref, head(head(ps))) === 0n)))
      )
      : null
  );
  const sp = (al_truthy(pOk) ? xaBeLeafRwR3wSplit(ref, xaBeLeafRwRefsTo(ref, jn), null, null) : null);
  return (
    al_truthy(sp)
      ? (
        pairp(head(sp)) &&
        (
          al_bool((tail(head(sp)) === null)) &&
          (al_bool((xaListLen(tail(sp)) === 1n)) || al_bool((xaListLen(tail(sp)) === 2n)))
        )
      )
      : null
  );
}

/**
 * (R3w) Wide-write collapse at join jn: replace the stored word directly by raw_w, fold `ffo` to `(jump store-blk)`,
 * prune the cold write copy(s) and dead value checks, and delete/log the now-dead `rt_w1d_u64_to_val`/`i64_to_val` box.
 */
export function xaBeLeafRwR3w(ref: unknown, jn: unknown): unknown {
  if ((!(al_truthy(xaBeLeafRwR3wPreP(ref, jn))))) {
    return sym("fail");
  } else {
    const ra = xaBeLeafRwAn(ref);
    const ref1 = head(ra);
    const an = tail(ra);
    const m = (al_eq(an, sym("fail")) ? null : xaBeLeafRwR3wMatch(ref1, an, jn));
    if ((m === null)) {
      return sym("fail");
    } else {
      const ffo = nth(0n, m);
      const sbn = nth(1n, m);
      const st = nth(2n, m);
      const shn = nth(3n, m);
      const bsi = nth(4n, m);
      const rw = nth(5n, m);
      const boxn = nth(6n, m);
      const sw = nth(7n, m);
      const r1 = (
        al_truthy(bsi)
          ? xaBeLeafRwReplInst(
            ref1,
            sbn,
            bsi,
            xaAirMkInst(
              xaAirInstDsts(bsi),
              xaAirInstOp(bsi),
              [[sym("var"), rw]],
              null,
              xaAirInstSrc(bsi),
              xaAirInstAttrs(bsi)
            )
          )
          : xaBeLeafRwReplInst(
            ref1,
            sbn,
            st,
            xaAirMkInst(
              xaAirInstDsts(st),
              xaAirInstOp(st),
              xaBeLeafRwSubstOps(xaAirInstArgs(st), shn, [sym("var"), rw]),
              null,
              xaAirInstSrc(st),
              xaAirInstAttrs(st)
            )
          )
      );
      const r2 = xaBeLeafRwPrune(xaBeLeafRwSetTerm(r1, ffo, xaAirMkTerm("jump", [[sym("blk-ref"), sbn, null]], null, null)));
      const r3 = xaBeLeafRwSweep(r2, cons(shn, sw));
      const r4 = ((xaBeLeafRwNuses(r3, boxn) === 0n) ? xaBeLeafRwDelDef(r3, boxn, sym("r3w")) : r3);
      return xaBeLeafRwDirty(xaBeLeafRwLog(r4, [sym("r3w"), jn]));
    }
  }
}

/**
 * (R5) `(ret (call.rt (sym rt_w1d_u64_to_val) r))` whose box is read only by that `ret` of a C `-> u64` export:
 * return r (sort `i64-raw`, `rp = unsigned`), declining if r already carries conflicting `'signed` provenance.
 */
export function xaBeLeafRwR5(ref: unknown, bn: unknown): unknown {
  const b = xaBeLeafRwBlk(ref, bn);
  const ta = ((al_truthy(b) && al_equal(xaBeLeafRwTop(b), "ret")) ? xaAirTermArgs(xaBeLeafRbTerm(b)) : null);
  const v = ((al_truthy(ta) && (tail(ta) === null)) ? xaBeLeafRwVname(head(ta)) : null);
  const ci = (al_truthy(v) ? xaBeLeafRwDinst(ref, v) : null);
  const x = (
    (al_truthy(ci) &&
      al_equal((ref.get("cret") ?? null), "u64") &&
      al_equal(xaBeLeafRwRtSym(ci), "rt_w1d_u64_to_val") &&
      (xaListLen(xaAirInstArgs(ci)) === 2n) &&
      (xaBeLeafRwNuses(ref, v) === 1n))
      ? xaBeLeafRwArg(ci, 1n)
      : null
  );
  const xn = (al_truthy(x) ? xaBeLeafRwVname(x) : null);
  const rp = (ref.get("rp") ?? null);
  if (((xn === null) || (rp.has(xn) && (!(al_eq((rp.get(xn) ?? null), sym("unsigned"))))))) {
    return sym("fail");
  } else {
    return xaBeLeafRwDirty(
      xaBeLeafRwLog(
        mapPut(xaBeLeafRwDelDef(xaBeLeafRwSetTerm(ref, bn, xaAirMkTerm("ret", [x], null, null)), v, sym("r5")), "rp", mapPut(rp, xn, sym("unsigned"))),
        [sym("r5"), bn]
      )
    );
  }
}

/**
 * (R5u) Interval-proved fixnum lowering of `(= (dn val) (call.rt (sym rt_w1d_u64_to_val|rt_u64_to_val) x))`:
 * when `U(x) <= 2^60 - 1`, the fast path ALWAYS returns `(l.fix.word (l.shl x 3))` (or `(h.const (i u))` for an
 * immediate operand) without allocating (`rt_w1d_i64_to_val` stays hot per Section 3.4 / Test #5).
 */
export function xaBeLeafRwU64BoxSymP(s: unknown): unknown {
  return (al_equal(s, "rt_w1d_u64_to_val") || al_equal(s, "rt_u64_to_val"));
}

export function xaBeLeafRwR5u(ref: unknown, dn: unknown): unknown {
  const d = xaBeLeafRwDef(ref, dn);
  const ci = ((al_truthy(d) && (!(al_eq(tail(d), sym("param"))))) ? tail(d) : null);
  const xo = (
    (al_truthy(ci) &&
      al_truthy(xaBeLeafRwU64BoxSymP(xaBeLeafRwRtSym(ci))) &&
      (xaListLen(xaAirInstArgs(ci)) === 2n))
      ? xaBeLeafRwArg(ci, 1n)
      : null
  );
  const xn = (al_truthy(xo) ? xaBeLeafRwVname(xo) : null);
  const immU = (
    (al_truthy(xo) && pairp(xo) && al_eq(head(xo), sym("imm-i")) && numberp(nth(1n, xo)))
      ? tail(xaBeLeafIvWord(nth(1n, xo)))
      : null
  );
  if (((!(immU === null)) && (immU <= 1152921504606846975n))) {
    const r1 = xaBeLeafRwReplInst(ref, head(d), ci, xaBeLeafRwMk(dn, "val", "h.const", [[sym("imm-i"), immU]]));
    return xaBeLeafRwDirty(xaBeLeafRwLog(r1, [sym("r5u"), head(d), dn, "call.rt"]));
  } else if ((!(al_truthy(xn) && al_equal(xaBeLeafRwTy(ref, xn), "i64")))) {
    return sym("fail");
  } else {
    const ra = xaBeLeafRwAn(ref);
    const ref1 = head(ra);
    const an = tail(ra);
    const av = (al_eq(an, sym("fail")) ? null : xaBeLeafRwAv(an, head(d), xo));
    if (((av === null) || (xaBeLeafIvUhi(av) > 1152921504606846975n))) {
      return sym("fail");
    } else {
      const fr = xaBeLeafRwFresh(ref1, (dn + "_fx"));
      const sh = head(fr);
      const i1 = xaBeLeafRwMk(sh, "i64", "l.shl", [xo, [sym("imm-i"), 3n]]);
      const i2 = xaBeLeafRwMk(dn, "val", "l.fix.word", [[sym("var"), sh]]);
      const r1 = xaBeLeafRwReplInstMany(tail(fr), head(d), ci, [i1, i2]);
      return xaBeLeafRwDirty(xaBeLeafRwLog(r1, [sym("r5u"), head(d), dn, "call.rt"]));
    }
  }
}

/** Non-negative fixnum constant operand `(h.const (i k))` with `0 <= k <= 2^60 - 1` -> `(imm-i k)`, else nil. */
export function xaBeLeafRwU64Const(ref: unknown, n: unknown): unknown {
  const i = xaBeLeafRwDop(ref, n, "h.const");
  const a0 = ((al_truthy(i) && al_equal(xaBeLeafRwDty(i), "val")) ? xaBeLeafRwArg(i, 0n) : null);
  if ((pairp(a0) &&
    al_eq(head(a0), sym("imm-i")) &&
    numberp(nth(1n, a0)) &&
    (nth(1n, a0) >= 0n) &&
    (nth(1n, a0) <= 1152921504606846975n))) {
    return [sym("imm-i"), nth(1n, a0)];
  } else {
    return null;
  }
}

/** Collect all fresh `u64` box calls `dn = (call.rt rt_w1d_u64_to_val|rt_u64_to_val xo)` into map `dn -> xo`. */
export function xaBeLeafRwR5u64Boxes(ref: unknown, ns: unknown, m: unknown): unknown {
  if ((ns === null)) {
    return m;
  } else {
    return xaBeLeafRwR5u64Boxes(ref, tail(ns), xaBeLeafRwR5u64BoxesIs(ref, xaBeLeafRbInsts(xaBeLeafRwBlk(ref, head(ns))), m));
  }
}

export function xaBeLeafRwR5u64BoxesIs(ref: unknown, is: unknown, m: unknown): unknown {
  if ((is === null)) {
    return m;
  } else {
    const i = head(is);
    const xo = (
      (al_truthy(xaBeLeafRwU64BoxSymP(xaBeLeafRwRtSym(i))) &&
        al_equal(xaBeLeafRwDty(i), "val") &&
        (xaListLen(xaAirInstArgs(i)) === 2n))
        ? xaBeLeafRwArg(i, 1n)
        : null
    );
    const ok = (
      al_truthy(xo)
        ? (
          al_truthy(xaBeLeafRwVname(xo))
            ? al_equal(xaBeLeafRwTy(ref, xaBeLeafRwVname(xo)), "i64")
            : null
        )
        : null
    );
    return xaBeLeafRwR5u64BoxesIs(ref, tail(is), (al_truthy(ok) ? mapPut(m, xaBeLeafRwD0(i), xo) : m));
  }
}

/** Canonical raw `i64` operand of an admitted `u64` value relative to network `cm` and box map `bm`, or nil. */
export function xaBeLeafRwR5u64Op(ref: unknown, cm: unknown, bm: unknown, o: unknown): unknown {
  const n = xaBeLeafRwVname(o);
  if ((n === null)) {
    return null;
  } else if ((cm.has(n) && bm.has(n))) {
    return (bm.get(n) ?? null);
  } else if (cm.has(n)) {
    return o;
  } else {
    return xaBeLeafRwU64Const(ref, n);
  }
}

/**
 * Grow candidate `u64` network `cm` from boxes `bm`: adds `val` `l.select`s and non-entry `val` block params whose
 * every incoming value is in `cm` or a non-negative fixnum constant.
 */
export function xaBeLeafRwR5u64Seed(ks: unknown, m: unknown): unknown {
  if ((ks === null)) {
    return m;
  } else {
    return xaBeLeafRwR5u64Seed(tail(ks), mapPut(m, head(ks), sym("box")));
  }
}

export function xaBeLeafRwR5u64Grow(ref: unknown, bm: unknown, cm: unknown): unknown {
  const cm1 = xaBeLeafRwR5u64GrowNs(ref, bm, (ref.get("order") ?? null), cm);
  if ((al_len(cm1) === al_len(cm))) {
    return cm;
  } else {
    return xaBeLeafRwR5u64Grow(ref, bm, cm1);
  }
}

export function xaBeLeafRwR5u64GrowNs(ref: unknown, bm: unknown, ns: unknown, cm: unknown): unknown {
  if ((ns === null)) {
    return cm;
  } else {
    const bn = head(ns);
    const b = xaBeLeafRwBlk(ref, bn);
    const c1 = xaBeLeafRwR5u64GrowIs(ref, bm, xaBeLeafRbInsts(b), cm);
    const c2 = (
      al_equal(bn, head((ref.get("order") ?? null)))
        ? c1
        : xaBeLeafRwR5u64GrowPs(ref, bm, xaBeLeafRbParams(b), 0n, xaBeLeafRwRefsTo(ref, bn), c1)
    );
    return xaBeLeafRwR5u64GrowNs(ref, bm, tail(ns), c2);
  }
}

export function xaBeLeafRwR5u64GrowIs(ref: unknown, bm: unknown, is: unknown, cm: unknown): unknown {
  if ((is === null)) {
    return cm;
  } else if (al_truthy((() => {
    const i = head(is);
    return (
      al_equal(xaBeLeafRwOp(i), "l.select")
        ? (
          al_equal(xaBeLeafRwDty(i), "val")
            ? (
              (!cm.has(xaBeLeafRwD0(i)))
                ? (
                  al_truthy(xaBeLeafRwR5u64Op(ref, cm, bm, xaBeLeafRwArg(i, 1n)))
                    ? xaBeLeafRwR5u64Op(ref, cm, bm, xaBeLeafRwArg(i, 2n))
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
  })())) {
    return xaBeLeafRwR5u64GrowIs(ref, bm, tail(is), mapPut(cm, xaBeLeafRwD0(head(is)), sym("sel")));
  } else {
    return xaBeLeafRwR5u64GrowIs(ref, bm, tail(is), cm);
  }
}

export function xaBeLeafRwR5u64GrowPs(ref: unknown, bm: unknown, ps: unknown, j: unknown, rs: unknown, cm: unknown): unknown {
  if ((ps === null)) {
    return cm;
  } else if (al_truthy((() => {
    const pn = head(head(ps));
    return (
      pairp(rs)
        ? (
          al_equal(al_str(xaAirVParamType(head(ps))), "val")
            ? (
              (!cm.has(pn))
                ? ((xaBeLeafRwNuses(ref, pn) > 0n) ? xaBeLeafRwR5u64ArgsOkP(ref, cm, bm, rs, j) : null)
                : null
            )
            : null
        )
        : null
    );
  })())) {
    return xaBeLeafRwR5u64GrowPs(ref, bm, tail(ps), al_wrap((j + 1n)), rs, mapPut(cm, head(head(ps)), sym("param")));
  } else {
    return xaBeLeafRwR5u64GrowPs(ref, bm, tail(ps), al_wrap((j + 1n)), rs, cm);
  }
}

export function xaBeLeafRwR5u64ArgsOkP(ref: unknown, cm: unknown, bm: unknown, rs: unknown, j: unknown): unknown {
  if ((rs === null)) {
    return true;
  } else if (al_truthy(xaBeLeafRwR5u64Op(ref, cm, bm, nth(j, nth(2n, head(rs)))))) {
    return xaBeLeafRwR5u64ArgsOkP(ref, cm, bm, tail(rs), j);
  } else {
    return null;
  }
}

/** Match unsigned `< 0` comparison diamond headed by `hn` on `u64` carrier `v`: returns `(F C F_ref c tt w)` or nil. */
export function xaBeLeafRwU64Lt0Match(ref: unknown, hn: unknown, v: unknown): unknown {
  const h = xaBeLeafRwBlk(ref, hn);
  const ta = ((al_truthy(h) && al_equal(xaBeLeafRwTop(h), "br")) ? xaAirTermArgs(xaBeLeafRbTerm(h)) : null);
  const c = (al_truthy(ta) ? xaBeLeafRwVname(head(ta)) : null);
  const ci = xaBeLeafRwDop(ref, c, "l.eq");
  const tt = (
    (al_truthy(ci) && al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(ci, 1n), 0n)))
      ? xaBeLeafRwVname(xaBeLeafRwArg(ci, 0n))
      : null
  );
  const ti = xaBeLeafRwDop(ref, tt, "l.and");
  const w = (
    (al_truthy(ti) && al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(ti, 1n), 7n)))
      ? xaBeLeafRwVname(xaBeLeafRwArg(ti, 0n))
      : null
  );
  const fn = (al_truthy(ta) ? nth(1n, nth(1n, ta)) : null);
  const cn = (al_truthy(ta) ? nth(1n, nth(2n, ta)) : null);
  const fb = (al_truthy(fn) ? xaBeLeafRwBlk(ref, fn) : null);
  const cb = (al_truthy(cn) ? xaBeLeafRwBlk(ref, cn) : null);
  if ((!(al_truthy(w) &&
    al_truthy(xaBeLeafRwWordOfP(ref, w, v)) &&
    al_truthy(fb) &&
    al_truthy(cb) &&
    (!(al_equal(fn, cn))) &&
    (nth(2n, nth(1n, ta)) === null) &&
    (nth(2n, nth(2n, ta)) === null) &&
    al_truthy(xaBeLeafRwSingleEntryP(ref, fn, hn, 1n)) &&
    al_truthy(xaBeLeafRwSingleEntryP(ref, cn, hn, 2n)) &&
    al_truthy(xaBeLeafRwColdP(cb)) &&
    al_truthy(xaBeLeafRwLocalDefsP(ref, fb)) &&
    al_truthy(xaBeLeafRwLocalDefsP(ref, cb)) &&
    al_equal(xaBeLeafRwTop(fb), "br") &&
    al_equal(xaBeLeafRwTop(cb), "br")))) {
    return null;
  } else {
    const fis = xaBeLeafRbInsts(fb);
    const fta = xaAirTermArgs(xaBeLeafRbTerm(fb));
    const cis = xaBeLeafRbInsts(cb);
    const cta = xaAirTermArgs(xaBeLeafRbTerm(cb));
    const fOk = (
      pairp(fis)
        ? (
          (tail(fis) === null)
            ? (
              al_equal(xaBeLeafRwOp(head(fis)), "l.lt")
                ? (
                  al_truthy(xaBeLeafRwWordOfP(ref, xaBeLeafRwVname(xaBeLeafRwArg(head(fis), 0n)), v))
                    ? (
                      al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(head(fis), 1n), 0n))
                        ? xaBeLeafRwVarP(head(fta), xaBeLeafRwD0(head(fis)))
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
    const cOk = (
      al_truthy(fOk)
        ? (
          al_equal(nth(1n, fta), nth(1n, cta))
            ? (al_equal(nth(2n, fta), nth(2n, cta)) ? xaBeLeafRwU64Lt0ColdP(ref, cis, cta, v) : null)
            : null
        )
        : null
    );
    if (al_truthy(cOk)) {
      return [fn, cn, nth(2n, fta), c, tt, w];
    } else {
      return null;
    }
  }
}

export function xaBeLeafRwU64Lt0ColdP(ref: unknown, cis: unknown, cta: unknown, v: unknown): unknown {
  const n = xaListLen(cis);
  const i0 = ((n === 3n) ? nth(0n, cis) : ((n === 4n) ? nth(1n, cis) : null));
  const i1 = ((n === 3n) ? nth(1n, cis) : ((n === 4n) ? nth(2n, cis) : null));
  const i2 = ((n === 3n) ? nth(2n, cis) : ((n === 4n) ? nth(3n, cis) : null));
  const z = (
    (al_truthy(i0) &&
      al_equal(xaBeLeafRwRtSym(i0), "rt_b_lt") &&
      (xaListLen(xaAirInstArgs(i0)) === 3n) &&
      al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(i0, 1n), v)))
      ? xaBeLeafRwVname(xaBeLeafRwArg(i0, 2n))
      : null
  );
  const zc = (al_truthy(z) ? xaBeLeafRwU64Const(ref, z) : null);
  const c0Ok = (al_bool((n === 3n)) || (al_bool((n === 4n)) && al_equal(xaBeLeafRwD0(nth(0n, cis)), z)));
  return (
    al_truthy(zc)
      ? (
        (nth(1n, zc) === 0n)
          ? (
            al_truthy(c0Ok)
              ? (
                al_equal(xaBeLeafRwOp(i1), "l.val.bits")
                  ? (
                    al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(i1, 0n), xaBeLeafRwD0(i0)))
                      ? (
                        al_equal(xaBeLeafRwOp(i2), "l.ne")
                          ? (
                            al_truthy(al_or(
                              (
                                al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(i2, 0n), xaBeLeafRwD0(i1)))
                                  ? xaBeLeafRwImmP(xaBeLeafRwArg(i2, 1n), 7n)
                                  : null
                              ),
                              () => (
                                al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(i2, 1n), xaBeLeafRwD0(i1)))
                                  ? xaBeLeafRwImmP(xaBeLeafRwArg(i2, 0n), 7n)
                                  : null
                              )
                            ))
                              ? xaBeLeafRwVarP(head(cta), xaBeLeafRwD0(i2))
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
 * Match positive-fixnum `rt_mod2` diamond headed by `hn` on `u64` carrier `v` under analysis `an`:
 * `hn` tests `((w_v | w_d) & 7) == 0` -> `(fn, cn)` where `fn` is either the fast `l.srem` block jumping to `jn`
 * (2-arm) OR a zero-test block `(br (l.ne wd 0) fn2 cn2)` preserved by `keep-w2` (3-arm, both `fn2` and cold `cn2`
 * jumping to `jn`), `d` proven positive fixnum (`Z(d) && lo(d) >= 8`) with W1 constant or W2 witness.
 * Returns `(dead-blks jn d k-or-nil c tt mv wv)` or nil.
 */
export function xaBeLeafRwU64ModMatch(ref: unknown, an: unknown, hn: unknown, v: unknown): unknown {
  const h = xaBeLeafRwBlk(ref, hn);
  const ta = ((al_truthy(h) && al_equal(xaBeLeafRwTop(h), "br")) ? xaAirTermArgs(xaBeLeafRbTerm(h)) : null);
  const c = (al_truthy(ta) ? xaBeLeafRwVname(head(ta)) : null);
  const ci = xaBeLeafRwDop(ref, c, "l.eq");
  const tt = (
    (al_truthy(ci) && al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(ci, 1n), 0n)))
      ? xaBeLeafRwVname(xaBeLeafRwArg(ci, 0n))
      : null
  );
  const ti = xaBeLeafRwDop(ref, tt, "l.and");
  const mv = (
    (al_truthy(ti) && al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(ti, 1n), 7n)))
      ? xaBeLeafRwVname(xaBeLeafRwArg(ti, 0n))
      : null
  );
  const oi = xaBeLeafRwDop(ref, mv, "l.or");
  const directP = ((oi === null) ? (al_truthy(mv) ? xaBeLeafRwWordOfP(ref, mv, v) : null) : null);
  const fn = (al_truthy(ta) ? nth(1n, nth(1n, ta)) : null);
  const cn = (al_truthy(ta) ? nth(1n, nth(2n, ta)) : null);
  const fb = (al_truthy(fn) ? xaBeLeafRwBlk(ref, fn) : null);
  const cb = (al_truthy(cn) ? xaBeLeafRwBlk(ref, cn) : null);
  if ((!((al_truthy(oi) || al_truthy(directP)) &&
    al_truthy(fb) &&
    al_truthy(cb) &&
    (!(al_equal(fn, cn))) &&
    (nth(2n, nth(1n, ta)) === null) &&
    (nth(2n, nth(2n, ta)) === null) &&
    al_truthy(xaBeLeafRwSingleEntryP(ref, fn, hn, 1n)) &&
    al_truthy(xaBeLeafRwSingleEntryP(ref, cn, hn, 2n)) &&
    al_truthy(xaBeLeafRwColdP(cb)) &&
    al_truthy(xaBeLeafRwLocalDefsP(ref, fb)) &&
    al_truthy(xaBeLeafRwLocalDefsP(ref, cb))))) {
    return null;
  } else {
    const call = xaBeLeafRwU64ModCold(ref, cb, v);
    const dn = (al_truthy(call) ? xaBeLeafRwVname(xaBeLeafRwArg(call, 2n)) : null);
    const jn = (al_truthy(call) ? xaBeLeafRwJumpTgt(xaBeLeafRbTerm(cb), xaBeLeafRwD0(call)) : null);
    const jb = (al_truthy(jn) ? xaBeLeafRwBlk(ref, jn) : null);
    const o0 = (al_truthy(oi) ? xaBeLeafRwVname(xaBeLeafRwArg(oi, 0n)) : null);
    const o1 = (al_truthy(oi) ? xaBeLeafRwVname(xaBeLeafRwArg(oi, 1n)) : null);
    const wv = (al_truthy(directP) ? mv : ((al_truthy(xaBeLeafRwWordOfP(ref, o0, v)) && al_truthy(xaBeLeafRwWordOfP(ref, o1, dn))) ? o0 : ((al_truthy(xaBeLeafRwWordOfP(ref, o1, v)) && al_truthy(xaBeLeafRwWordOfP(ref, o0, dn))) ? o1 : null)));
    const wd = ((!al_truthy(wv)) ? null : (al_truthy(directP) ? xaBeLeafRwU64ModFindWd(xaBeLeafRbInsts(h), dn) : (al_equal(wv, o0) ? o1 : o0)));
    const avd = ((al_truthy(dn) && (!(al_eq(an, sym("fail"))))) ? xaBeLeafRwAv(an, hn, [sym("var"), dn]) : null);
    const dc = (al_truthy(dn) ? xaBeLeafRwU64Const(ref, dn) : null);
    const dk = ((al_truthy(dc) && (nth(1n, dc) >= 1n)) ? nth(1n, dc) : null);
    const witOk = (
      al_truthy(avd)
        ? (
          al_truthy(xaBeLeafIvZ(avd))
            ? (
              (xaBeLeafIvLo(avd) >= 8n)
                ? (
                  (!(dk === null))
                    ? true
                    : (al_truthy(wd) ? al_bool((!(xaBeLeafRwW2(ref, an, hn, wd) === null))) : null)
                )
                : null
            )
            : null
        )
        : null
    );
    const arms = (
      (al_truthy(wv) && al_truthy(witOk) && al_truthy(jb) && (xaListLen(xaBeLeafRbParams(jb)) === 1n))
        ? xaBeLeafRwU64ModArms(ref, fn, fb, cn, jn, v, dn, dk)
        : null
    );
    if (al_truthy(arms)) {
      return [arms, jn, dn, dk, c, tt, (al_truthy(directP) ? null : mv), wv];
    } else {
      return null;
    }
  }
}

export function xaBeLeafRwU64ModFindWd(is: unknown, dn: unknown): unknown {
  if ((is === null)) {
    return null;
  } else if ((al_equal(xaBeLeafRwOp(head(is)), "l.val.bits") &&
    al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(head(is), 0n), dn)))) {
    return xaBeLeafRwD0(head(is));
  } else {
    return xaBeLeafRwU64ModFindWd(tail(is), dn);
  }
}

/** Follow up to `fuel` single-entry pure 0-arg `jump` hops from `(cur . acc)` before matching the fast `l.srem` arm. */
export function xaBeLeafRwU64ModArms(ref: unknown, fn: unknown, fb: unknown, cn: unknown, jn: unknown, v: unknown, dn: unknown, dk: unknown): unknown {
  return xaBeLeafRwU64ModHop(ref, fn, fb, cn, jn, v, dn, dk, null, 4n);
}

export function xaBeLeafRwU64ModHop(ref: unknown, fn: unknown, fb: unknown, cn: unknown, jn: unknown, v: unknown, dn: unknown, dk: unknown, trail: unknown, fuel: unknown): unknown {
  const top = xaBeLeafRwTop(fb);
  const jrefs = xaListLen(xaBeLeafRwRefsTo(ref, jn));
  if ((al_equal(top, "jump") && (jrefs === 2n))) {
    const fta = xaAirTermArgs(xaBeLeafRbTerm(fb));
    const tgt = (
      (pairp(fta) && pairp(head(fta)) && al_eq(head(head(fta)), sym("blk-ref")))
        ? nth(1n, head(fta))
        : null
    );
    const targs = (al_truthy(tgt) ? nth(2n, head(fta)) : null);
    if ((al_equal(tgt, jn) && (xaListLen(targs) === 1n))) {
      const fm = xaBeLeafRwU64ModFastEq(ref, head(targs), v, dn, dk);
      if ((al_truthy(fm) && al_truthy(xaBeLeafRwU64ModFastOkP(xaBeLeafRbInsts(fb), tail(fm))))) {
        return xaAppendFast(reverse(cons(fn, trail)), [cn]);
      } else {
        return null;
      }
    } else if ((al_truthy(tgt) &&
      (targs === null) &&
      (fuel > 0n) &&
      (!(al_equal(tgt, cn))) &&
      (!(al_truthy(member(tgt, trail)))) &&
      al_truthy(xaBeLeafRwSingleEntryP(ref, tgt, fn, 0n)) &&
      al_truthy(xaBeLeafRwAllPureP(xaBeLeafRbInsts(fb))) &&
      al_truthy(xaBeLeafRwLocalDefsP(ref, fb)))) {
      const tb = xaBeLeafRwBlk(ref, tgt);
      if ((al_truthy(tb) && (!al_truthy(xaBeLeafRwColdP(tb))) && al_truthy(xaBeLeafRwLocalDefsP(ref, tb)))) {
        return xaBeLeafRwU64ModHop(ref, tgt, tb, cn, jn, v, dn, dk, cons(fn, trail), al_wrap((fuel - 1n)));
      } else {
        return null;
      }
    } else {
      return null;
    }
  } else if ((al_equal(top, "br") && (jrefs === 3n) && al_truthy(xaBeLeafRwAllPureP(xaBeLeafRbInsts(fb))))) {
    const fta = xaAirTermArgs(xaBeLeafRbTerm(fb));
    const c2v = (pairp(fta) ? xaBeLeafRwVname(head(fta)) : null);
    const c2i = xaBeLeafRwDop(ref, c2v, "l.ne");
    const nzOk = (
      al_truthy(c2i)
        ? al_or(
          (
            al_truthy(xaBeLeafRwWordOfP(ref, xaBeLeafRwVname(xaBeLeafRwArg(c2i, 0n)), dn))
              ? xaBeLeafRwImmP(xaBeLeafRwArg(c2i, 1n), 0n)
              : null
          ),
          () => (
            al_truthy(xaBeLeafRwWordOfP(ref, xaBeLeafRwVname(xaBeLeafRwArg(c2i, 1n)), dn))
              ? xaBeLeafRwImmP(xaBeLeafRwArg(c2i, 0n), 0n)
              : null
          )
        )
        : null
    );
    const f2 = nth(1n, nth(1n, fta));
    const c2 = nth(1n, nth(2n, fta));
    const fb2 = xaBeLeafRwBlk(ref, f2);
    const cb2 = xaBeLeafRwBlk(ref, c2);
    const k2 = (
      (al_truthy(nzOk) && al_truthy(cb2) && al_truthy(xaBeLeafRwColdP(cb2)))
        ? xaBeLeafRwU64ModCold(ref, cb2, v)
        : null
    );
    const fchain = (
      (al_truthy(k2) &&
        al_truthy(fb2) &&
        (!al_truthy(xaBeLeafRwColdP(fb2))) &&
        (!(al_equal(f2, c2))) &&
        (!(al_equal(c2, cn))) &&
        (nth(2n, nth(1n, fta)) === null) &&
        (nth(2n, nth(2n, fta)) === null) &&
        al_truthy(xaBeLeafRwSingleEntryP(ref, f2, fn, 1n)) &&
        al_truthy(xaBeLeafRwSingleEntryP(ref, c2, fn, 2n)) &&
        al_truthy(xaBeLeafRwLocalDefsP(ref, fb2)) &&
        al_truthy(xaBeLeafRwLocalDefsP(ref, cb2)) &&
        al_equal(xaBeLeafRwVname(xaBeLeafRwArg(k2, 2n)), dn) &&
        al_equal(xaBeLeafRwJumpTgt(xaBeLeafRbTerm(cb2), xaBeLeafRwD0(k2)), jn))
        ? xaBeLeafRwU64ModFchain(ref, f2, fb2, cn, c2, jn, v, dn, dk, null, 4n)
        : null
    );
    if (al_truthy(fchain)) {
      return xaAppendFast(reverse(cons(fn, trail)), xaAppendFast(fchain, [cn, c2]));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Follow up to `fuel` single-entry pure 0-arg jump hops on the 3-arm inner fast branch and verify exact mod equivalence. */
export function xaBeLeafRwU64ModFchain(ref: unknown, fn: unknown, fb: unknown, cn: unknown, c2: unknown, jn: unknown, v: unknown, dn: unknown, dk: unknown, trail: unknown, fuel: unknown): unknown {
  if ((!(al_equal(xaBeLeafRwTop(fb), "jump")))) {
    return null;
  } else {
    const fta = xaAirTermArgs(xaBeLeafRbTerm(fb));
    const tgt = (
      (pairp(fta) && pairp(head(fta)) && al_eq(head(head(fta)), sym("blk-ref")))
        ? nth(1n, head(fta))
        : null
    );
    const targs = (al_truthy(tgt) ? nth(2n, head(fta)) : null);
    if ((al_equal(tgt, jn) && (xaListLen(targs) === 1n))) {
      const fm = xaBeLeafRwU64ModFastEq(ref, head(targs), v, dn, dk);
      if ((al_truthy(fm) && al_truthy(xaBeLeafRwU64ModFastOkP(xaBeLeafRbInsts(fb), tail(fm))))) {
        return reverse(cons(fn, trail));
      } else {
        return null;
      }
    } else if ((al_truthy(tgt) &&
      (targs === null) &&
      (fuel > 0n) &&
      (!(al_equal(tgt, cn))) &&
      (!(al_equal(tgt, c2))) &&
      (!(al_truthy(member(tgt, trail)))) &&
      al_truthy(xaBeLeafRwSingleEntryP(ref, tgt, fn, 0n)) &&
      al_truthy(xaBeLeafRwAllPureP(xaBeLeafRbInsts(fb))) &&
      al_truthy(xaBeLeafRwLocalDefsP(ref, fb)))) {
      const tb = xaBeLeafRwBlk(ref, tgt);
      if ((al_truthy(tb) && (!al_truthy(xaBeLeafRwColdP(tb))) && al_truthy(xaBeLeafRwLocalDefsP(ref, tb)))) {
        return xaBeLeafRwU64ModFchain(ref, tgt, tb, cn, c2, jn, v, dn, dk, cons(fn, trail), al_wrap((fuel - 1n)));
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

export function xaBeLeafRwU64ModCold(ref: unknown, cb: unknown, v: unknown): unknown {
  const cis = xaBeLeafRbInsts(cb);
  if ((pairp(cis) &&
    (tail(cis) === null) &&
    al_equal(xaBeLeafRwRtSym(head(cis)), "rt_mod2") &&
    (xaListLen(xaAirInstArgs(head(cis))) === 3n) &&
    al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(head(cis), 1n), v)))) {
    return head(cis);
  } else if ((pairp(cis) &&
    pairp(tail(cis)) &&
    (tail(tail(cis)) === null) &&
    al_equal(xaBeLeafRwRtSym(nth(1n, cis)), "rt_mod2") &&
    (xaListLen(xaAirInstArgs(nth(1n, cis))) === 3n) &&
    al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(nth(1n, cis), 1n), v)) &&
    al_truthy(xaBeLeafRwU64Const(ref, xaBeLeafRwD0(head(cis)))) &&
    al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(nth(1n, cis), 2n), xaBeLeafRwD0(head(cis)))))) {
    return nth(1n, cis);
  } else {
    return null;
  }
}

/** Verify every instruction in the fast mod arm is pure or the single matched `l.srem` destination `srem-nm`. */
export function xaBeLeafRwU64ModFastOkP(is: unknown, sremNm: unknown): unknown {
  if ((is === null)) {
    return true;
  } else if (al_truthy(xaBeLeafRwPureP(head(is)))) {
    return xaBeLeafRwU64ModFastOkP(tail(is), sremNm);
  } else if ((al_truthy(sremNm) &&
    al_equal(xaBeLeafRwOp(head(is)), "l.srem") &&
    al_equal(xaBeLeafRwD0(head(is)), sremNm))) {
    return xaBeLeafRwU64ModFastOkP(tail(is), sremNm);
  } else {
    return null;
  }
}

/** True when operand o unboxes fixnum carrier nm via `(l.sar w 3)` on a word of nm. */
export function xaBeLeafRwU64ModUnboxP(ref: unknown, o: unknown, nm: unknown): unknown {
  const si = xaBeLeafRwDop(ref, xaBeLeafRwVname(o), "l.sar");
  return (
    al_truthy(si)
      ? (
        al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(si, 1n), 3n))
          ? xaBeLeafRwWordOfP(ref, xaBeLeafRwVname(xaBeLeafRwArg(si, 0n)), nm)
          : null
      )
      : null
  );
}

/** True when operand o is the exact unboxed divisor for `(dn, dk)`: `(l.sar wd 3)` or constant `dk`. */
export function xaBeLeafRwU64ModDivOpP(ref: unknown, o: unknown, dn: unknown, dk: unknown): unknown {
  return al_or(
    xaBeLeafRwU64ModUnboxP(ref, o, dn),
    () => ((!(dk === null)) ? xaBeLeafRwU64ModImmkP(ref, o, dk) : null)
  );
}

/** Return the signed 64-bit immediate value of operand o, or nil. */
export function xaBeLeafRwU64ModImm(o: unknown): unknown {
  const w = xaBeLeafIvImmw(o);
  if (al_truthy(w)) {
    return head(w);
  } else {
    return null;
  }
}

/** True when `flr` matches `rem + adj` for constant or variable positive-divisor floored-mod sign adjustment. */
export function xaBeLeafRwU64ModAdjP(ref: unknown, rem: unknown, adj: unknown, dn: unknown, dk: unknown): unknown {
  const ai = xaBeLeafRwDop(ref, adj, "l.and");
  const a0 = (al_truthy(ai) ? xaBeLeafRwArg(ai, 0n) : null);
  const a1 = (al_truthy(ai) ? xaBeLeafRwArg(ai, 1n) : null);
  if ((ai === null)) {
    return null;
  } else {
    return al_or(
      (
        al_truthy(xaBeLeafRwU64ModDivOpP(ref, a1, dn, dk))
          ? xaBeLeafRwU64ModMaskP(ref, xaBeLeafRwVname(a0), rem, a1, dn, dk)
          : null
      ),
      () => (
        al_truthy(xaBeLeafRwU64ModDivOpP(ref, a0, dn, dk))
          ? xaBeLeafRwU64ModMaskP(ref, xaBeLeafRwVname(a1), rem, a0, dn, dk)
          : null
      )
    );
  }
}

/**
 * True when `mn` is the constant-divisor mask `(l.sar rem 63)` or variable-divisor mask `(((rem ^ sign) - sign) >> 63)`
 * (accepting both `(l.sar bu 63)` and `-O2`-folded `(l.sar wd 63)` since `sign(wd >> 3) == sign(wd)`).
 */
export function xaBeLeafRwU64ModMaskP(ref: unknown, mn: unknown, rem: unknown, bu: unknown, dn: unknown, dk: unknown): unknown {
  const mi = xaBeLeafRwDop(ref, mn, "l.sar");
  if ((!(al_truthy(mi) && al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(mi, 1n), 63n))))) {
    return null;
  } else {
    const src = xaBeLeafRwVname(xaBeLeafRwArg(mi, 0n));
    const di = xaBeLeafRwDop(ref, src, "l.sub");
    const flp = (al_truthy(di) ? xaBeLeafRwVname(xaBeLeafRwArg(di, 0n)) : null);
    const sgn = (al_truthy(di) ? xaBeLeafRwVname(xaBeLeafRwArg(di, 1n)) : null);
    const fi = xaBeLeafRwDop(ref, flp, "l.xor");
    const si = xaBeLeafRwDop(ref, sgn, "l.sar");
    return (
      ((!(dk === null)) && al_equal(src, rem))
        ? true
        : (
          al_truthy(fi)
            ? (
              al_truthy(si)
                ? (
                  al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(si, 1n), 63n))
                    ? (
                      al_truthy((
                        al_equal(xaBeLeafRwArg(si, 0n), bu)
                          ? true
                          : xaBeLeafRwWordOfP(ref, xaBeLeafRwVname(xaBeLeafRwArg(si, 0n)), dn)
                      ))
                        ? al_or(
                          (
                            al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(fi, 0n), rem))
                              ? xaBeLeafRwVarP(xaBeLeafRwArg(fi, 1n), sgn)
                              : null
                          ),
                          () => (
                            al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(fi, 1n), rem))
                              ? xaBeLeafRwVarP(xaBeLeafRwArg(fi, 0n), sgn)
                              : null
                          )
                        )
                        : null
                    )
                    : null
                )
                : null
            )
            : null
        )
    );
  }
}

/** Strip optional floored-mod sign adjustment from `flrn`, returning the underlying truncated-remainder SSA name. */
export function xaBeLeafRwU64ModUnfloor(ref: unknown, flrn: unknown, dn: unknown, dk: unknown): unknown {
  const ai = xaBeLeafRwDop(ref, flrn, "l.add");
  if ((ai === null)) {
    return flrn;
  } else {
    const n0 = xaBeLeafRwVname(xaBeLeafRwArg(ai, 0n));
    const n1 = xaBeLeafRwVname(xaBeLeafRwArg(ai, 1n));
    if ((al_truthy(n0) && al_truthy(n1) && al_truthy(xaBeLeafRwU64ModAdjP(ref, n0, n1, dn, dk)))) {
      return n0;
    } else if ((al_truthy(n0) && al_truthy(n1) && al_truthy(xaBeLeafRwU64ModAdjP(ref, n1, n0, dn, dk)))) {
      return n1;
    } else {
      return flrn;
    }
  }
}

/** True when `qd` matches the `-O2` power-of-2 strength-reduced quotient `q << p` for `au srem dk` (`dk = 2^p >= 2`). */
export function xaBeLeafRwU64ModSrPow2P(ref: unknown, qd: unknown, au: unknown, dk: unknown): unknown {
  const sh = xaBeLeafRwDop(ref, qd, "l.shl");
  const p = (al_truthy(sh) ? xaBeLeafIvShcnt(xaBeLeafRwArg(sh, 1n)) : null);
  const qi = (
    (al_truthy(p) && (p >= 1n) && (p <= 59n) && (dk === xaBeLeafIvPow2(p)))
      ? xaBeLeafRwDop(ref, xaBeLeafRwVname(xaBeLeafRwArg(sh, 0n)), "l.sar")
      : null
  );
  const ai = (
    (al_truthy(qi) && al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(qi, 1n), p)))
      ? xaBeLeafRwDop(ref, xaBeLeafRwVname(xaBeLeafRwArg(qi, 0n)), "l.add")
      : null
  );
  const bias = ((ai === null) ? null : (al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(ai, 0n), au)) ? xaBeLeafRwVname(xaBeLeafRwArg(ai, 1n)) : (al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(ai, 1n), au)) ? xaBeLeafRwVname(xaBeLeafRwArg(ai, 0n)) : null)));
  const bi = xaBeLeafRwDop(ref, bias, "l.shr");
  if ((bi === null)) {
    return null;
  } else if ((p === 1n)) {
    return (
      al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(bi, 0n), au))
        ? xaBeLeafRwImmP(xaBeLeafRwArg(bi, 1n), 63n)
        : null
    );
  } else {
    const si = xaBeLeafRwDop(ref, xaBeLeafRwVname(xaBeLeafRwArg(bi, 0n)), "l.sar");
    return (
      al_truthy(si)
        ? (
          al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(bi, 1n), al_wrap((64n - p))))
            ? (
              al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(si, 0n), au))
                ? xaBeLeafRwImmP(xaBeLeafRwArg(si, 1n), 63n)
                : null
            )
            : null
        )
        : null
    );
  }
}

/** True when `qd` matches the `-O2` signed Granlund-Montgomery strength-reduced `q * dk` for `0 <= au <= 2^60 - 1`. */
export function xaBeLeafRwU64ModSrGmP(ref: unknown, qd: unknown, au: unknown, dk: unknown): unknown {
  const mi = xaBeLeafRwDop(ref, qd, "l.mul");
  const q = ((mi === null) ? xaBeLeafRwU64ModShlkQ(ref, qd, dk) : (al_truthy(xaBeLeafRwU64ModImmkP(ref, xaBeLeafRwArg(mi, 1n), dk)) ? xaBeLeafRwVname(xaBeLeafRwArg(mi, 0n)) : (al_truthy(xaBeLeafRwU64ModImmkP(ref, xaBeLeafRwArg(mi, 0n), dk)) ? xaBeLeafRwVname(xaBeLeafRwArg(mi, 1n)) : null)));
  const qi = xaBeLeafRwDop(ref, q, "l.add");
  const v2 = (
    al_truthy(qi)
      ? xaBeLeafRwU64ModGmStripSgn(ref, xaBeLeafRwArg(qi, 0n), xaBeLeafRwArg(qi, 1n), au)
      : null
  );
  const si = xaBeLeafRwDop(ref, v2, "l.sar");
  const s = (al_truthy(si) ? xaBeLeafIvShcnt(xaBeLeafRwArg(si, 1n)) : 0n);
  const v1 = ((al_truthy(si) && (!(s === null)) && (s >= 1n)) ? xaBeLeafRwVname(xaBeLeafRwArg(si, 0n)) : v2);
  const shn = ((al_truthy(si) && (!(s === null)) && (s >= 1n)) ? s : 0n);
  const ai = xaBeLeafRwDop(ref, v1, "l.add");
  const t0 = ((ai === null) ? v1 : (al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(ai, 1n), au)) ? xaBeLeafRwVname(xaBeLeafRwArg(ai, 0n)) : (al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(ai, 0n), au)) ? xaBeLeafRwVname(xaBeLeafRwArg(ai, 1n)) : null)));
  const addP = (al_bool((!(ai === null))) && al_bool((!(t0 === null))));
  const hi = xaBeLeafRwDop(ref, t0, "l.mulh");
  const ms = ((hi === null) ? null : (al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(hi, 0n), au)) ? xaBeLeafRwU64ModImm(xaBeLeafRwArg(hi, 1n)) : (al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(hi, 1n), au)) ? xaBeLeafRwU64ModImm(xaBeLeafRwArg(hi, 0n)) : null)));
  if (((!(ms === null)) && al_eq(addP, al_bool((ms < 0n))))) {
    const m = (al_truthy(addP) ? (ms + xaBeLeafIvP64()) : ms);
    const p = xaBeLeafIvPow2(al_wrap((64n + shn)));
    const md = (m * dk);
    return (
      al_bool((m > 0n)) &&
      (
        al_bool((md >= p)) &&
        al_bool((((xaBeLeafIvFdiv(1152921504606846975n, dk) * (md - p)) + ((dk - 1n) * m)) < p))
      )
    );
  } else {
    return null;
  }
}

/** True when operand o is the constant dk: `(imm-i dk)` or an `-O2` wide-constant materialization `(l.add (i dk) (i 0))`. */
export function xaBeLeafRwU64ModImmkP(ref: unknown, o: unknown, dk: unknown): unknown {
  return al_or(
    xaBeLeafRwImmP(o, dk),
    () => (() => {
      const ci = xaBeLeafRwDop(ref, xaBeLeafRwVname(o), "l.add");
      return (
        al_truthy(ci)
          ? al_or(
            (
              al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(ci, 0n), dk))
                ? xaBeLeafRwImmP(xaBeLeafRwArg(ci, 1n), 0n)
                : null
            ),
            () => (
              al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(ci, 1n), dk))
                ? xaBeLeafRwImmP(xaBeLeafRwArg(ci, 0n), 0n)
                : null
            )
          )
          : null
      );
    })()
  );
}

/** Quotient q of `-O2` strength-reduced `q * dk`: `(l.sub (l.shl q k) q)` for `dk = 2^k - 1` or `(l.add (l.shl q k) q)` for `dk = 2^k + 1`. */
export function xaBeLeafRwU64ModShlkQ(ref: unknown, qd: unknown, dk: unknown): unknown {
  const si = xaBeLeafRwDop(ref, qd, "l.sub");
  const ai = (al_truthy(si) ? null : xaBeLeafRwDop(ref, qd, "l.add"));
  if (al_truthy(si)) {
    const sh = xaBeLeafRwDop(ref, xaBeLeafRwVname(xaBeLeafRwArg(si, 0n)), "l.shl");
    const k = (al_truthy(sh) ? xaBeLeafIvShcnt(xaBeLeafRwArg(sh, 1n)) : null);
    const q = (al_truthy(sh) ? xaBeLeafRwVname(xaBeLeafRwArg(sh, 0n)) : null);
    if ((al_truthy(k) &&
      al_truthy(q) &&
      (k >= 2n) &&
      (k <= 60n) &&
      (dk === (xaBeLeafIvPow2(k) - 1n)) &&
      al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(si, 1n), q)))) {
      return q;
    } else {
      return null;
    }
  } else if (al_truthy(ai)) {
    const s0 = xaBeLeafRwDop(ref, xaBeLeafRwVname(xaBeLeafRwArg(ai, 0n)), "l.shl");
    const s1 = xaBeLeafRwDop(ref, xaBeLeafRwVname(xaBeLeafRwArg(ai, 1n)), "l.shl");
    const sh = (al_truthy(s0) ? s0 : s1);
    const oth = (al_truthy(s0) ? xaBeLeafRwArg(ai, 1n) : xaBeLeafRwArg(ai, 0n));
    const k = (al_truthy(sh) ? xaBeLeafIvShcnt(xaBeLeafRwArg(sh, 1n)) : null);
    const q = (al_truthy(sh) ? xaBeLeafRwVname(xaBeLeafRwArg(sh, 0n)) : null);
    if ((al_truthy(k) &&
      al_truthy(q) &&
      (k >= 1n) &&
      (k <= 59n) &&
      (dk === (xaBeLeafIvPow2(k) + 1n)) &&
      al_truthy(xaBeLeafRwVarP(oth, q)))) {
      return q;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Strip `+ (l.shr au 63)` from `(l.add o0 o1)` (either order), returning the sibling var name or nil. */
export function xaBeLeafRwU64ModGmStripSgn(ref: unknown, o0: unknown, o1: unknown, au: unknown): unknown {
  const i0 = xaBeLeafRwDop(ref, xaBeLeafRwVname(o0), "l.shr");
  const i1 = xaBeLeafRwDop(ref, xaBeLeafRwVname(o1), "l.shr");
  if ((al_truthy(i1) &&
    al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(i1, 0n), au)) &&
    al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(i1, 1n), 63n)))) {
    return xaBeLeafRwVname(o0);
  } else if ((al_truthy(i0) &&
    al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(i0, 0n), au)) &&
    al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(i0, 1n), 63n)))) {
    return xaBeLeafRwVname(o1);
  } else {
    return null;
  }
}

/**
 * Strictly verify fast-arm join operand `arg0` computes exact reboxed `(v mod d)` for non-negative fixnum `v` and
 * positive fixnum `(dn, dk)`: returns `(t . srem-name-or-nil)` or nil.
 */
export function xaBeLeafRwU64ModFastEq(ref: unknown, arg0: unknown, v: unknown, dn: unknown, dk: unknown): unknown {
  const rv = xaBeLeafRwVname(arg0);
  const fwi = xaBeLeafRwDop(ref, rv, "l.fix.word");
  const hc = (al_truthy(fwi) ? null : xaBeLeafRwU64Const(ref, rv));
  if ((rv === null)) {
    return null;
  } else if (((!(dk === null)) &&
    (dk === 1n) &&
    ((al_truthy(fwi) && al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(fwi, 0n), 0n))) ||
      (al_truthy(hc) && (nth(1n, hc) === 0n))))) {
    return cons(true, null);
  } else if ((fwi === null)) {
    return null;
  } else {
    const fwn = xaBeLeafRwVname(xaBeLeafRwArg(fwi, 0n));
    const p2Ok = (
      (!(dk === null))
        ? (
          (dk >= 2n)
            ? (
              (xaBeLeafIvBcm((dk - 1n), 0n) === (dk - 1n))
                ? (() => {
                  const andi = xaBeLeafRwDop(ref, fwn, "l.and");
                  const msk = (8n * (dk - 1n));
                  return (
                    al_truthy(andi)
                      ? al_or(
                        (
                          al_truthy(xaBeLeafRwWordOfP(ref, xaBeLeafRwVname(xaBeLeafRwArg(andi, 0n)), v))
                            ? xaBeLeafRwImmP(xaBeLeafRwArg(andi, 1n), msk)
                            : null
                        ),
                        () => (
                          al_truthy(xaBeLeafRwWordOfP(ref, xaBeLeafRwVname(xaBeLeafRwArg(andi, 1n)), v))
                            ? xaBeLeafRwImmP(xaBeLeafRwArg(andi, 0n), msk)
                            : null
                        )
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
    const shi = (al_truthy(p2Ok) ? null : xaBeLeafRwDop(ref, fwn, "l.shl"));
    const flrn = (
      (al_truthy(shi) && al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(shi, 1n), 3n)))
        ? xaBeLeafRwVname(xaBeLeafRwArg(shi, 0n))
        : null
    );
    const remn = (al_truthy(flrn) ? xaBeLeafRwU64ModUnfloor(ref, flrn, dn, dk) : null);
    const sri = xaBeLeafRwDop(ref, remn, "l.srem");
    const subi = (al_truthy(sri) ? null : xaBeLeafRwDop(ref, remn, "l.sub"));
    if (al_truthy(p2Ok)) {
      return cons(true, null);
    } else if ((al_truthy(sri) &&
      al_truthy(xaBeLeafRwU64ModUnboxP(ref, xaBeLeafRwArg(sri, 0n), v)) &&
      al_truthy(xaBeLeafRwU64ModDivOpP(ref, xaBeLeafRwArg(sri, 1n), dn, dk)))) {
      return cons(true, remn);
    } else if ((al_truthy(subi) &&
      (!(dk === null)) &&
      (dk >= 2n) &&
      al_truthy(xaBeLeafRwU64ModUnboxP(ref, xaBeLeafRwArg(subi, 0n), v)) &&
      al_truthy((() => {
        const au = xaBeLeafRwVname(xaBeLeafRwArg(subi, 0n));
        const qd = xaBeLeafRwVname(xaBeLeafRwArg(subi, 1n));
        return (
          al_truthy(au)
            ? (
              al_truthy(qd)
                ? al_or(xaBeLeafRwU64ModSrPow2P(ref, qd, au, dk), () => xaBeLeafRwU64ModSrGmP(ref, qd, au, dk))
                : null
            )
            : null
        );
      })()))) {
      return cons(true, null);
    } else {
      return null;
    }
  }
}

/**
 * Prune candidate `u64` network `cm` to the greatest closed subset whose every member has only admitted producers and
 * consumers (R4, bare `rt_w1d_val_to_low_u64`, exempt `int` guard, unsigned `< 0`, positive `rt_mod2`, `ret -> u64`,
 * admitted params/selects).
 */
export function xaBeLeafRwR5u64Prune(ref: unknown, an: unknown, bm: unknown, cm: unknown): unknown {
  const cm1 = xaBeLeafRwR5u64Keep(ref, an, bm, cm, mapKeys(cm), new Map());
  if ((al_len(cm1) === al_len(cm))) {
    return cm;
  } else {
    return xaBeLeafRwR5u64Prune(ref, an, bm, cm1);
  }
}

/** True when returning `u64` carrier `v` under C `-> u64` does not conflict with an existing `'signed` `rp` on its raw word. */
export function xaBeLeafRwR5u64RetOkP(ref: unknown, bm: unknown, v: unknown): unknown {
  const rp = (ref.get("rp") ?? null);
  const rn = (bm.has(v) ? xaBeLeafRwVname((bm.get(v) ?? null)) : v);
  return (
    al_equal((ref.get("cret") ?? null), "u64") &&
    (
      al_bool((rn === null)) ||
      (al_bool((!rp.has(rn))) || al_eq((rp.get(rn) ?? null), sym("unsigned")))
    )
  );
}

export function xaBeLeafRwR5u64Keep(ref: unknown, an: unknown, bm: unknown, cm: unknown, ks: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const v = head(ks);
    return xaBeLeafRwR5u64Keep(ref, an, bm, cm, tail(ks), (
      (al_truthy(xaBeLeafRwR5u64ProdOkP(ref, bm, cm, v)) &&
        al_truthy(xaBeLeafRwR5u64UsesOkP(ref, an, bm, cm, v, xaBeLeafRwSites(ref, v))))
        ? mapPut(acc, v, (cm.get(v) ?? null))
        : acc
    ));
  }
}

export function xaBeLeafRwR5u64ProdOkP(ref: unknown, bm: unknown, cm: unknown, v: unknown): unknown {
  const k = (cm.get(v) ?? null);
  const d = xaBeLeafRwDef(ref, v);
  if (al_eq(k, sym("box"))) {
    return (al_truthy(d) ? al_bool(bm.has(v)) : null);
  } else if ((d === null)) {
    return null;
  } else if (al_eq(k, sym("param"))) {
    const b = xaBeLeafRwBlk(ref, head(d));
    const j = xaBeLeafRwPidx(xaBeLeafRbParams(b), v, 0n);
    return (al_truthy(j) ? xaBeLeafRwR5u64ArgsOkP(ref, cm, bm, xaBeLeafRwRefsTo(ref, head(d)), j) : null);
  } else {
    return (
      al_truthy(xaBeLeafRwR5u64Op(ref, cm, bm, xaBeLeafRwArg(tail(d), 1n)))
        ? xaBeLeafRwR5u64Op(ref, cm, bm, xaBeLeafRwArg(tail(d), 2n))
        : null
    );
  }
}

export function xaBeLeafRwR5u64UsesOkP(ref: unknown, an: unknown, bm: unknown, cm: unknown, v: unknown, ss: unknown): unknown {
  if ((ss === null)) {
    return true;
  } else {
    const s = head(ss);
    const bn = nth(0n, s);
    const i = nth(2n, s);
    const op = (al_eq(nth(1n, s), sym("inst")) ? xaBeLeafRwOp(i) : "");
    const rsym = (al_eq(nth(1n, s), sym("inst")) ? xaBeLeafRwRtSym(i) : "");
    const ks = mapKeys(cm);
    return (
      al_truthy((al_truthy(xaBeLeafRwEdgeSiteP(ref, s, v, ks)) ? true : ((al_equal(op, "l.select") &&
        cm.has(xaBeLeafRwD0(i)) &&
        (!(al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(i, 0n), v))))) ? true : ((al_eq(nth(1n, s), sym("term")) &&
        al_equal(al_str(xaAirTermOp(i)), "ret") &&
        al_truthy(xaBeLeafRwR5u64RetOkP(ref, bm, v))) ? true : (al_equal(rsym, "rt_w1d_val_to_low_u64") ? true : (al_equal(rsym, "rt_b_lt") ? (() => {
        const prs = xaBeLeafRwRefsTo(ref, bn);
        return (
          pairp(prs) &&
          (
            al_bool((tail(prs) === null)) &&
            al_bool((!(xaBeLeafRwU64Lt0Match(ref, nth(0n, head(prs)), v) === null)))
          )
        );
      })() : (al_equal(rsym, "rt_mod2") ? (() => {
        const prs = xaBeLeafRwRefsTo(ref, bn);
        return (
          pairp(prs)
            ? (
              (tail(prs) === null)
                ? (() => {
                  const p0 = nth(0n, head(prs));
                  const prs2 = xaBeLeafRwRefsTo(ref, p0);
                  return (
                    al_bool((!(xaBeLeafRwU64ModMatch(ref, an, p0, v) === null))) ||
                    (
                      pairp(prs2) &&
                      (
                        al_bool((tail(prs2) === null)) &&
                        al_bool((!(xaBeLeafRwU64ModMatch(ref, an, nth(0n, head(prs2)), v) === null)))
                      )
                    )
                  );
                })()
                : null
            )
            : null
        );
      })() : (al_equal(op, "l.val.bits") ? xaBeLeafRwR5u64WOkP(ref, an, v, xaBeLeafRwD0(i), xaBeLeafRwSites(ref, xaBeLeafRwD0(i))) : null))))))))
        ? xaBeLeafRwR5u64UsesOkP(ref, an, bm, cm, v, tail(ss))
        : null
    );
  }
}

/** Verify every use of `w = (l.val.bits v)` is strictly consumed by a matched R4, lt0, mod, or `int`-guard rewrite. */
export function xaBeLeafRwR5u64WOkP(ref: unknown, an: unknown, v: unknown, w: unknown, ss: unknown): unknown {
  if ((ss === null)) {
    return true;
  } else if (al_truthy((() => {
    const s = head(ss);
    const bn = nth(0n, s);
    const i = nth(2n, s);
    const op = (al_eq(nth(1n, s), sym("inst")) ? xaBeLeafRwOp(i) : "");
    return al_or(
      (
        al_equal(op, "l.sar")
          ? (
            al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(i, 0n), w))
              ? (
                al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(i, 1n), 3n))
                  ? xaBeLeafRwR5u64SarOkP(ref, an, v, bn)
                  : null
              )
              : null
          )
          : null
      ),
      () => al_or(
        (
          al_equal(op, "l.lt")
            ? (
              al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(i, 0n), w))
                ? (al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(i, 1n), 0n)) ? xaBeLeafRwR5u64LtOkP(ref, v, bn) : null)
                : null
            )
            : null
        ),
        () => al_or(
          (
            al_equal(op, "l.and")
              ? (
                al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(i, 0n), w))
                  ? (
                    al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(i, 1n), 7n))
                      ? xaBeLeafRwR5u64TagOkP(ref, an, v, w, xaBeLeafRwD0(i))
                      : null
                  )
                  : null
              )
              : null
          ),
          () => al_or(
            (
              al_equal(op, "l.and")
                ? (
                  al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(i, 0n), w))
                    ? xaBeLeafRwR5u64ModBlkP(ref, an, v, bn, bn, 5n)
                    : null
                )
                : null
            ),
            () => (al_equal(op, "l.or") ? xaBeLeafRwR5u64OrModP(ref, an, v, xaBeLeafRwD0(i)) : null)
          )
        )
      )
    );
  })())) {
    return xaBeLeafRwR5u64WOkP(ref, an, v, w, tail(ss));
  } else {
    return null;
  }
}

/** True when `bn` sits inside the fast arm of a matched R4 diamond or positive-divisor `u64-mod-match` on `v`. */
export function xaBeLeafRwR5u64SarOkP(ref: unknown, an: unknown, v: unknown, bn: unknown): unknown {
  const prs = xaBeLeafRwRefsTo(ref, bn);
  return (
    pairp(prs)
      ? (
        (tail(prs) === null)
          ? (() => {
            const m4 = xaBeLeafRwR4Match(ref, nth(0n, head(prs)), v);
            return al_or(
              (al_truthy(m4) ? al_equal(nth(0n, m4), bn) : null),
              () => xaBeLeafRwR5u64ModBlkP(ref, an, v, bn, bn, 5n)
            );
          })()
          : null
      )
      : null
  );
}

/** Walk up to `fuel` single-predecessor hops from `cur` to confirm `bn` is in `dead-blks` of a matched `u64-mod-match`. */
export function xaBeLeafRwR5u64ModBlkP(ref: unknown, an: unknown, v: unknown, bn: unknown, cur: unknown, fuel: unknown): unknown {
  if ((fuel <= 0n)) {
    return null;
  } else {
    const prs = xaBeLeafRwRefsTo(ref, cur);
    if ((!(pairp(prs) && (tail(prs) === null)))) {
      return null;
    } else {
      const p0 = nth(0n, head(prs));
      const mm = xaBeLeafRwU64ModMatch(ref, an, p0, v);
      if ((al_truthy(mm) && al_truthy(member(bn, nth(0n, mm))))) {
        return true;
      } else {
        return xaBeLeafRwR5u64ModBlkP(ref, an, v, bn, p0, al_wrap((fuel - 1n)));
      }
    }
  }
}

/** True when `bn` is the fast arm of a matched `u64-lt0-match` on `v`. */
export function xaBeLeafRwR5u64LtOkP(ref: unknown, v: unknown, bn: unknown): unknown {
  const prs = xaBeLeafRwRefsTo(ref, bn);
  return (
    pairp(prs)
      ? (
        (tail(prs) === null)
          ? (() => {
            const m = xaBeLeafRwU64Lt0Match(ref, nth(0n, head(prs)), v);
            return (al_truthy(m) ? al_equal(nth(0n, m), bn) : null);
          })()
          : null
      )
      : null
  );
}

/** True when every use of tag `tn = (l.and w 7)` is `(l.eq tn 0|6)` feeding ONLY matched guard / lt0 / mod / R4 `br`s. */
export function xaBeLeafRwR5u64TagOkP(ref: unknown, an: unknown, v: unknown, w: unknown, tn: unknown): unknown {
  return xaBeLeafRwR5u64TagSsP(ref, an, v, w, tn, xaBeLeafRwSites(ref, tn));
}

export function xaBeLeafRwR5u64TagSsP(ref: unknown, an: unknown, v: unknown, w: unknown, tn: unknown, ss: unknown): unknown {
  if ((ss === null)) {
    return true;
  } else {
    const s = head(ss);
    const i = nth(2n, s);
    const ok = (
      al_eq(nth(1n, s), sym("inst"))
        ? (
          al_equal(xaBeLeafRwOp(i), "l.eq")
            ? (
              al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(i, 0n), tn))
                ? (al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(i, 1n), 0n)) ? xaBeLeafRwR5u64Eq0BrsP(ref, an, v, w, xaBeLeafRwSites(ref, xaBeLeafRwD0(i))) : (al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(i, 1n), 6n)) ? xaBeLeafRwR5u64Eq6BrsP(ref, w, xaBeLeafRwSites(ref, xaBeLeafRwD0(i))) : null))
                : null
            )
            : null
        )
        : null
    );
    return (al_truthy(ok) ? xaBeLeafRwR5u64TagSsP(ref, an, v, w, tn, tail(ss)) : null);
  }
}

export function xaBeLeafRwR5u64Eq0BrsP(ref: unknown, an: unknown, v: unknown, w: unknown, ss: unknown): unknown {
  if ((ss === null)) {
    return true;
  } else {
    const s = head(ss);
    const hn = nth(0n, s);
    const tm = nth(2n, s);
    return (
      al_eq(nth(1n, s), sym("term"))
        ? (
          al_equal(al_str(xaAirTermOp(tm)), "br")
            ? (
              ((!(xaBeLeafRwIntGuardAt(ref, hn, w) === null)) ||
                (!(xaBeLeafRwU64Lt0Match(ref, hn, v) === null)) ||
                (!(xaBeLeafRwU64ModMatch(ref, an, hn, v) === null)) ||
                (!(xaBeLeafRwR4Match(ref, hn, v) === null)))
                ? xaBeLeafRwR5u64Eq0BrsP(ref, an, v, w, tail(ss))
                : null
            )
            : null
        )
        : null
    );
  }
}

export function xaBeLeafRwR5u64Eq6BrsP(ref: unknown, w: unknown, ss: unknown): unknown {
  if ((ss === null)) {
    return true;
  } else {
    const s = head(ss);
    const n1 = nth(0n, s);
    const tm = nth(2n, s);
    const prs = xaBeLeafRwRefsTo(ref, n1);
    const g = ((pairp(prs) && (tail(prs) === null)) ? xaBeLeafRwIntGuardAt(ref, nth(0n, head(prs)), w) : null);
    return (
      al_eq(nth(1n, s), sym("term"))
        ? (
          al_equal(al_str(xaAirTermOp(tm)), "br")
            ? (
              al_truthy(g)
                ? (al_equal(nth(1n, g), n1) ? xaBeLeafRwR5u64Eq6BrsP(ref, w, tail(ss)) : null)
                : null
            )
            : null
        )
        : null
    );
  }
}

export function xaBeLeafRwR5u64OrModP(ref: unknown, an: unknown, v: unknown, ov: unknown): unknown {
  const ss = xaBeLeafRwSites(ref, ov);
  const ti = (
    (pairp(ss) &&
      (tail(ss) === null) &&
      al_eq(nth(1n, head(ss)), sym("inst")) &&
      al_equal(xaBeLeafRwOp(nth(2n, head(ss))), "l.and") &&
      al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(nth(2n, head(ss)), 1n), 7n)))
      ? xaBeLeafRwD0(nth(2n, head(ss)))
      : null
  );
  const cs = (al_truthy(ti) ? xaBeLeafRwSites(ref, ti) : null);
  const ci = (
    (pairp(cs) &&
      (tail(cs) === null) &&
      al_eq(nth(1n, head(cs)), sym("inst")) &&
      al_equal(xaBeLeafRwOp(nth(2n, head(cs))), "l.eq") &&
      al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(nth(2n, head(cs)), 1n), 0n)))
      ? xaBeLeafRwD0(nth(2n, head(cs)))
      : null
  );
  const bs = (al_truthy(ci) ? xaBeLeafRwSites(ref, ci) : null);
  return (
    pairp(bs) &&
    (
      al_bool((tail(bs) === null)) &&
      (
        al_eq(nth(1n, head(bs)), sym("term")) &&
        al_bool((!(xaBeLeafRwU64ModMatch(ref, an, nth(0n, head(bs)), v) === null)))
      )
    )
  );
}

/**
 * Apply all consumer rewrites for `v` in `cm`: exempt `int` guards, unsigned `< 0` diamonds, positive `rt_mod2`
 * diamonds, R4 `rt_w1d_val_to_low_u64` diamonds, and bare `rt_w1d_val_to_low_u64` calls.
 */
export function xaBeLeafRwR5u64Consumers(ref: unknown, an: unknown, ks: unknown): unknown {
  if ((ks === null)) {
    return ref;
  } else {
    const r1 = xaBeLeafRwR5u64ConsV(ref, an, head(ks));
    if (al_eq(r1, sym("fail"))) {
      return sym("fail");
    } else {
      return xaBeLeafRwR5u64Consumers(r1, an, tail(ks));
    }
  }
}

export function xaBeLeafRwR5u64ConsV(ref: unknown, an: unknown, v: unknown): unknown {
  const ws = xaBeLeafRwR5u64Words(xaBeLeafRwSites(ref, v), null);
  const gs = xaBeLeafRwR5u64Guards(ref, ws, null);
  const r1 = xaBeLeafRwFoldGuards(ref, gs);
  const r2 = xaBeLeafRwR5u64Lt0s(r1, v, (r1.get("order") ?? null));
  const r3 = xaBeLeafRwR5u64Mods(r2, an, v, (r2.get("order") ?? null));
  const r4 = (
    al_eq(r3, sym("fail"))
      ? sym("fail")
      : xaBeLeafRwCollapseQ(r3, v, xaBeLeafRwDiamondHeads(r3, v, (r3.get("order") ?? null), null, null))
  );
  const r5 = (al_eq(r4, sym("fail")) ? sym("fail") : xaBeLeafRwR5u64BareUnbox(r4, v, xaBeLeafRwSites(r4, v)));
  if (al_eq(r5, sym("fail"))) {
    return sym("fail");
  } else {
    const ts = xaBeLeafRwR5u64Wtags(r5, ws, null);
    const sw = xaAppendFast(xaBeLeafRwTagEqs(r5, ts, null), xaAppendFast(ts, ws));
    return xaBeLeafRwSweep(r5, sw);
  }
}

export function xaBeLeafRwR5u64Words(ss: unknown, acc: unknown): unknown {
  if ((ss === null)) {
    return acc;
  } else if ((al_eq(nth(1n, head(ss)), sym("inst")) &&
    al_equal(xaBeLeafRwOp(nth(2n, head(ss))), "l.val.bits"))) {
    return xaBeLeafRwR5u64Words(tail(ss), cons(xaBeLeafRwD0(nth(2n, head(ss))), acc));
  } else {
    return xaBeLeafRwR5u64Words(tail(ss), acc);
  }
}

export function xaBeLeafRwR5u64Guards(ref: unknown, ws: unknown, acc: unknown): unknown {
  if ((ws === null)) {
    return acc;
  } else {
    const g = xaBeLeafRwIntGuard(ref, head(ws));
    return xaBeLeafRwR5u64Guards(ref, tail(ws), (
      (al_truthy(g) && (!(al_truthy(xaBeLeafRwR5u64GuardHasP(acc, nth(0n, g))))))
        ? cons(g, acc)
        : acc
    ));
  }
}

export function xaBeLeafRwR5u64GuardHasP(gs: unknown, hn: unknown): unknown {
  if ((gs === null)) {
    return null;
  } else if (al_equal(nth(0n, head(gs)), hn)) {
    return true;
  } else {
    return xaBeLeafRwR5u64GuardHasP(tail(gs), hn);
  }
}

export function xaBeLeafRwR5u64Lt0s(ref: unknown, v: unknown, ns: unknown): unknown {
  if ((ns === null)) {
    return ref;
  } else {
    const m = xaBeLeafRwU64Lt0Match(ref, head(ns), v);
    if ((m === null)) {
      return xaBeLeafRwR5u64Lt0s(ref, v, tail(ns));
    } else {
      const r1 = xaBeLeafRwSetTerm(ref, head(ns), xaAirMkTerm("jump", [nth(2n, m)], null, null));
      const r2 = xaBeLeafRwSweep(xaBeLeafRwPrune(r1), [nth(3n, m), nth(4n, m), nth(5n, m)]);
      return xaBeLeafRwR5u64Lt0s(xaBeLeafRwLog(r2, [sym("r5u64lt0"), head(ns)]), v, tail(ns));
    }
  }
}

export function xaBeLeafRwR5u64Mods(ref: unknown, an: unknown, v: unknown, ns: unknown): unknown {
  if ((ns === null)) {
    return ref;
  } else {
    const m = xaBeLeafRwU64ModMatch(ref, an, head(ns), v);
    if ((m === null)) {
      return xaBeLeafRwR5u64Mods(ref, an, v, tail(ns));
    } else {
      const hn = head(ns);
      const hb = xaBeLeafRwBlk(ref, hn);
      const dblks = nth(0n, m);
      const jn = nth(1n, m);
      const dn = nth(2n, m);
      const dk = nth(3n, m);
      const fr = xaBeLeafRwFreshes(ref, [(hn + "_umw"), (hn + "_umd"), (hn + "_umr"), (hn + "_ums"), (hn + "_umf")], null);
      const dw = nth(0n, head(fr));
      const di = nth(1n, head(fr));
      const rm = nth(2n, head(fr));
      const sh = nth(3n, head(fr));
      const fx = nth(4n, head(fr));
      const addIs = (
        (!(dk === null))
          ? [
            xaBeLeafRwMk(rm, "i64", "l.urem", [[sym("var"), v], [sym("imm-i"), dk]]),
            xaBeLeafRwMk(sh, "i64", "l.shl", [[sym("var"), rm], [sym("imm-i"), 3n]]),
            xaBeLeafRwMk(fx, "val", "l.fix.word", [[sym("var"), sh]])
          ]
          : [
            xaBeLeafRwMk(dw, "i64", "l.val.bits", [[sym("var"), dn]]),
            xaBeLeafRwMk(di, "i64", "l.sar", [[sym("var"), dw], [sym("imm-i"), 3n]]),
            xaBeLeafRwMk(rm, "i64", "l.urem", [[sym("var"), v], [sym("var"), di]]),
            xaBeLeafRwMk(sh, "i64", "l.shl", [[sym("var"), rm], [sym("imm-i"), 3n]]),
            xaBeLeafRwMk(fx, "val", "l.fix.word", [[sym("var"), sh]])
          ]
      );
      const r1 = xaBeLeafRwPutBlk(
        tail(fr),
        xaBeLeafRbMk(
          hn,
          xaBeLeafRbParams(hb),
          xaAppendFast(xaBeLeafRbInsts(hb), addIs),
          xaAirMkTerm("jump", [[sym("blk-ref"), jn, [[sym("var"), fx]]]], null, null),
          xaBeLeafRbAttrs(hb)
        )
      );
      const r2 = xaBeLeafRwSweep(xaBeLeafRwRmBlks(r1, dblks), xaBeLeafRwR5u64ModsSw(m));
      return xaBeLeafRwR5u64Mods(xaBeLeafRwLog(r2, [sym("r5u64add"), hn, rm, "l.urem", sym("add")]), an, v, tail(ns));
    }
  }
}

export function xaBeLeafRwR5u64ModsSw(m: unknown): unknown {
  const base = [nth(4n, m), nth(5n, m), nth(7n, m)];
  if (al_truthy(nth(6n, m))) {
    return cons(nth(6n, m), base);
  } else {
    return base;
  }
}

export function xaBeLeafRwR5u64BareUnbox(ref: unknown, v: unknown, ss: unknown): unknown {
  if ((ss === null)) {
    return ref;
  } else {
    const s = head(ss);
    const i = nth(2n, s);
    if ((al_eq(nth(1n, s), sym("inst")) &&
      al_equal(xaBeLeafRwRtSym(i), "rt_w1d_val_to_low_u64") &&
      (xaListLen(xaAirInstArgs(i)) === 2n) &&
      al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(i, 1n), v)))) {
      const dn = xaBeLeafRwD0(i);
      return xaBeLeafRwR5u64BareUnbox(xaBeLeafRwDelDef(xaBeLeafRwSubst(ref, dn, [sym("var"), v]), dn, sym("r5u64")), v, tail(ss));
    } else {
      return xaBeLeafRwR5u64BareUnbox(ref, v, tail(ss));
    }
  }
}

export function xaBeLeafRwR5u64Wtags(ref: unknown, ws: unknown, acc: unknown): unknown {
  if ((ws === null)) {
    return acc;
  } else {
    return xaBeLeafRwR5u64Wtags(ref, tail(ws), xaBeLeafRwR5u64WtSites(xaBeLeafRwSites(ref, head(ws)), acc));
  }
}

export function xaBeLeafRwR5u64WtSites(ss: unknown, acc: unknown): unknown {
  if ((ss === null)) {
    return acc;
  } else if ((al_eq(nth(1n, head(ss)), sym("inst")) &&
    (al_equal(xaBeLeafRwOp(nth(2n, head(ss))), "l.and") ||
      al_equal(xaBeLeafRwOp(nth(2n, head(ss))), "l.or")))) {
    return xaBeLeafRwR5u64WtSites(tail(ss), cons(xaBeLeafRwD0(nth(2n, head(ss))), acc));
  } else {
    return xaBeLeafRwR5u64WtSites(tail(ss), acc);
  }
}

/** Rewrite non-negative `h.const` edge args into `cm` params, retype `cm` params/selects to `i64`, and substitute/delete boxes. */
export function xaBeLeafRwR5u64Edges(ref: unknown, cm: unknown, bm: unknown, ns: unknown): unknown {
  if ((ns === null)) {
    return ref;
  } else {
    const bn = head(ns);
    const tm = xaBeLeafRbTerm(xaBeLeafRwBlk(ref, bn));
    const ntm = xaAirMkTerm(
      xaAirTermOp(tm),
      xaBeLeafRwR5u64Eops(ref, cm, bm, xaAirTermArgs(tm), null),
      xaAirTermSrc(tm),
      xaAirTermAttrs(tm)
    );
    return xaBeLeafRwR5u64Edges(xaBeLeafRwSetTerm(ref, bn, ntm), cm, bm, tail(ns));
  }
}

export function xaBeLeafRwR5u64Eops(ref: unknown, cm: unknown, bm: unknown, os: unknown, acc: unknown): unknown {
  if ((os === null)) {
    return reverse(acc);
  } else if ((pairp(head(os)) && al_eq(head(head(os)), sym("blk-ref")))) {
    const b = xaBeLeafRwBlk(ref, nth(1n, head(os)));
    return xaBeLeafRwR5u64Eops(ref, cm, bm, tail(os), cons(
      [
        sym("blk-ref"),
        nth(1n, head(os)),
        xaBeLeafRwR5u64Eargs(ref, cm, bm, nth(2n, head(os)), xaBeLeafRbParams(b), null)
      ],
      acc
    ));
  } else if ((pairp(head(os)) &&
    al_eq(head(head(os)), sym("sw-arm")) &&
    pairp(nth(2n, head(os))) &&
    al_eq(head(nth(2n, head(os))), sym("blk-ref")))) {
    const br = nth(2n, head(os));
    const b = xaBeLeafRwBlk(ref, nth(1n, br));
    return xaBeLeafRwR5u64Eops(ref, cm, bm, tail(os), cons(
      [
        sym("sw-arm"),
        nth(1n, head(os)),
        [
          sym("blk-ref"),
          nth(1n, br),
          xaBeLeafRwR5u64Eargs(ref, cm, bm, nth(2n, br), xaBeLeafRbParams(b), null)
        ]
      ],
      acc
    ));
  } else {
    return xaBeLeafRwR5u64Eops(ref, cm, bm, tail(os), cons(head(os), acc));
  }
}

export function xaBeLeafRwR5u64Eargs(ref: unknown, cm: unknown, bm: unknown, as: unknown, ps: unknown, acc: unknown): unknown {
  if (((as === null) || (ps === null))) {
    return reverse(acc);
  } else {
    const a = head(as);
    const pn = head(head(ps));
    const na = (
      cm.has(pn)
        ? (() => {
          const c = xaBeLeafRwR5u64Op(ref, cm, bm, a);
          if (al_truthy(c)) {
            return c;
          } else {
            return a;
          }
        })()
        : a
    );
    return xaBeLeafRwR5u64Eargs(ref, cm, bm, tail(as), tail(ps), cons(na, acc));
  }
}

export function xaBeLeafRwR5u64Retype(ref: unknown, cm: unknown, bm: unknown, ks: unknown): unknown {
  if ((ks === null)) {
    return ref;
  } else {
    const v = head(ks);
    const k = (cm.get(head(ks)) ?? null);
    return xaBeLeafRwR5u64Retype((al_eq(k, sym("param")) ? xaBeLeafRwRetypeParam(ref, v, "i64") : (al_eq(k, sym("sel")) ? (() => {
      const si = xaBeLeafRwDinst(ref, v);
      return xaBeLeafRwRetypeDst(
        ref,
        v,
        "i64",
        [
          xaBeLeafRwArg(si, 0n),
          xaBeLeafRwR5u64Op(ref, cm, bm, xaBeLeafRwArg(si, 1n)),
          xaBeLeafRwR5u64Op(ref, cm, bm, xaBeLeafRwArg(si, 2n))
        ]
      );
    })() : ref)), cm, bm, tail(ks));
  }
}

export function xaBeLeafRwR5u64DelBoxes(ref: unknown, cm: unknown, bm: unknown, ks: unknown): unknown {
  if ((ks === null)) {
    return ref;
  } else {
    const v = head(ks);
    if ((al_eq((cm.get(v) ?? null), sym("box")) && al_truthy(xaBeLeafRwDinst(ref, v)))) {
      return xaBeLeafRwR5u64DelBoxes(xaBeLeafRwDelDef(xaBeLeafRwSubst(ref, v, (bm.get(v) ?? null)), v, sym("r5u64")), cm, bm, tail(ks));
    } else {
      return xaBeLeafRwR5u64DelBoxes(ref, cm, bm, tail(ks));
    }
  }
}

export function xaBeLeafRwR5u64Rp(rp: unknown, cm: unknown, bm: unknown, ks: unknown): unknown {
  if ((ks === null)) {
    return rp;
  } else {
    const v = head(ks);
    const k = (cm.get(v) ?? null);
    const rn = (al_eq(k, sym("box")) ? xaBeLeafRwVname((bm.get(v) ?? null)) : v);
    return xaBeLeafRwR5u64Rp(((al_truthy(rn) && (!rp.has(rn))) ? mapPut(rp, rn, sym("unsigned")) : rp), cm, bm, tail(ks));
  }
}

/**
 * (R5u64) Promote the maximal closed network of `rt_w1d_u64_to_val`/`rt_u64_to_val` boxes, `val` block parameters,
 * and `val` selects whose every use is an R4 `rt_w1d_val_to_low_u64` diamond, bare `rt_w1d_val_to_low_u64`, exempt
 * `int` guard, unsigned `< 0` diamond, positive-fixnum `rt_mod2` diamond (with W1/W2 witness), or C `-> u64` `ret`.
 */
export function xaBeLeafRwR5u64(ref: unknown): unknown {
  const bm = xaBeLeafRwR5u64Boxes(ref, (ref.get("order") ?? null), new Map());
  if ((al_len(bm) === 0n)) {
    return sym("fail");
  } else {
    const ra = xaBeLeafRwAn(ref);
    const ref1 = head(ra);
    const an = tail(ra);
    const cm0 = xaBeLeafRwR5u64Grow(ref1, bm, xaBeLeafRwR5u64Seed(mapKeys(bm), new Map()));
    const cm = (al_eq(an, sym("fail")) ? new Map() : xaBeLeafRwR5u64Prune(ref1, an, bm, cm0));
    if ((al_len(cm) === 0n)) {
      return sym("fail");
    } else {
      const ks = mapKeys(cm);
      const r1 = xaBeLeafRwR5u64Consumers(ref1, an, ks);
      const r2 = (
        al_eq(r1, sym("fail"))
          ? sym("fail")
          : xaBeLeafRwR5u64Edges(r1, cm, bm, (r1.get("order") ?? null))
      );
      const r3 = (al_eq(r2, sym("fail")) ? sym("fail") : xaBeLeafRwR5u64Retype(r2, cm, bm, ks));
      const c3 = ((!(al_eq(r3, sym("fail")))) ? xaBeLeafRwClosureEmptyP(r3, ks) : null);
      const r4 = (al_truthy(c3) ? xaBeLeafRwR5u64DelBoxes(r3, cm, bm, ks) : sym("fail"));
      if ((al_eq(r4, sym("fail")) ||
        (!(al_truthy(xaBeLeafRwClosureEmptyP(r4, xaBeLeafRwF64Live(r4, ks))))))) {
        return sym("fail");
      } else {
        return xaBeLeafRwDirty(
          xaBeLeafRwLog(
            mapPut(r4, "rp", xaBeLeafRwR5u64Rp((r4.get("rp") ?? null), cm, bm, ks)),
            [sym("r5u64"), ks]
          )
        );
      }
    }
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

/** Canonical `val-bool` operand relative to candidate set C (`h.const t`/`nil`, `vb`, or in C), or nil. */
export function xaBeLeafRwR7bOp(ref: unknown, cm: unknown, o: unknown): unknown {
  const n = xaBeLeafRwVname(o);
  if ((n === null)) {
    return null;
  } else if (al_truthy(xaBeLeafRwBoolConst(ref, n))) {
    return xaBeLeafRwBoolConst(ref, n);
  } else if (cm.has(n)) {
    return o;
  } else if ((((ref.get("vb") ?? null) === null) ? new Map() : (ref.get("vb") ?? null)).has(n)) {
    return o;
  } else {
    return null;
  }
}

/**
 * Grow candidate `val-bool` set C: `val` `l.select` of two `val-bool` operands, and non-entry `val` block parameters
 * with `>= 1` use whose EVERY incoming reference passes a `val-bool` operand.
 */
export function xaBeLeafRwR7bGrow(ref: unknown, cm: unknown): unknown {
  const cm1 = xaBeLeafRwR7bGrowNs(ref, (ref.get("order") ?? null), cm);
  if ((al_len(cm1) === al_len(cm))) {
    return cm;
  } else {
    return xaBeLeafRwR7bGrow(ref, cm1);
  }
}

export function xaBeLeafRwR7bGrowNs(ref: unknown, ns: unknown, cm: unknown): unknown {
  if ((ns === null)) {
    return cm;
  } else {
    const bn = head(ns);
    const b = xaBeLeafRwBlk(ref, bn);
    const c1 = xaBeLeafRwR7bGrowIs(ref, xaBeLeafRbInsts(b), cm);
    const c2 = (
      al_equal(bn, head((ref.get("order") ?? null)))
        ? c1
        : xaBeLeafRwR7bGrowPs(ref, xaBeLeafRbParams(b), 0n, xaBeLeafRwRefsTo(ref, bn), c1)
    );
    return xaBeLeafRwR7bGrowNs(ref, tail(ns), c2);
  }
}

export function xaBeLeafRwR7bGrowIs(ref: unknown, is: unknown, cm: unknown): unknown {
  if ((is === null)) {
    return cm;
  } else if (al_truthy((() => {
    const i = head(is);
    return (
      al_equal(xaBeLeafRwOp(i), "l.select")
        ? (
          al_equal(xaBeLeafRwDty(i), "val")
            ? (
              (!cm.has(xaBeLeafRwD0(i)))
                ? (
                  al_truthy(xaBeLeafRwR7bOp(ref, cm, xaBeLeafRwArg(i, 1n)))
                    ? xaBeLeafRwR7bOp(ref, cm, xaBeLeafRwArg(i, 2n))
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
  })())) {
    return xaBeLeafRwR7bGrowIs(ref, tail(is), mapPut(cm, xaBeLeafRwD0(head(is)), sym("sel")));
  } else {
    return xaBeLeafRwR7bGrowIs(ref, tail(is), cm);
  }
}

export function xaBeLeafRwR7bGrowPs(ref: unknown, ps: unknown, j: unknown, rs: unknown, cm: unknown): unknown {
  if ((ps === null)) {
    return cm;
  } else if (al_truthy((() => {
    const pn = head(head(ps));
    return (
      pairp(rs)
        ? (
          al_equal(al_str(xaAirVParamType(head(ps))), "val")
            ? (
              (!cm.has(pn))
                ? ((xaBeLeafRwNuses(ref, pn) > 0n) ? xaBeLeafRwR7bArgsOkP(ref, cm, rs, j) : null)
                : null
            )
            : null
        )
        : null
    );
  })())) {
    return xaBeLeafRwR7bGrowPs(ref, tail(ps), al_wrap((j + 1n)), rs, mapPut(cm, head(head(ps)), sym("param")));
  } else {
    return xaBeLeafRwR7bGrowPs(ref, tail(ps), al_wrap((j + 1n)), rs, cm);
  }
}

export function xaBeLeafRwR7bArgsOkP(ref: unknown, cm: unknown, rs: unknown, j: unknown): unknown {
  if ((rs === null)) {
    return true;
  } else if (al_truthy(xaBeLeafRwR7bOp(ref, cm, nth(j, nth(2n, head(rs)))))) {
    return xaBeLeafRwR7bArgsOkP(ref, cm, tail(rs), j);
  } else {
    return null;
  }
}

/** Prune C to the greatest closed subset whose every member has ONLY admitted `val-bool` producers and consumers. */
export function xaBeLeafRwR7bPrune(ref: unknown, cm: unknown): unknown {
  const cm1 = xaBeLeafRwR7bKeep(ref, cm, mapKeys(cm), new Map());
  if ((al_len(cm1) === al_len(cm))) {
    return cm;
  } else {
    return xaBeLeafRwR7bPrune(ref, cm1);
  }
}

export function xaBeLeafRwR7bKeep(ref: unknown, cm: unknown, ks: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const v = head(ks);
    return xaBeLeafRwR7bKeep(ref, cm, tail(ks), (
      (al_truthy(xaBeLeafRwR7bProdOkP(ref, cm, v)) &&
        al_truthy(xaBeLeafRwR7bUsesOkP(ref, cm, v, xaBeLeafRwSites(ref, v))))
        ? mapPut(acc, v, (cm.get(v) ?? null))
        : acc
    ));
  }
}

export function xaBeLeafRwR7bProdOkP(ref: unknown, cm: unknown, v: unknown): unknown {
  const d = xaBeLeafRwDef(ref, v);
  if ((d === null)) {
    return null;
  } else if (al_eq(tail(d), sym("param"))) {
    const b = xaBeLeafRwBlk(ref, head(d));
    const j = xaBeLeafRwPidx(xaBeLeafRbParams(b), v, 0n);
    return (al_truthy(j) ? xaBeLeafRwR7bArgsOkP(ref, cm, xaBeLeafRwRefsTo(ref, head(d)), j) : null);
  } else {
    return (
      al_truthy(xaBeLeafRwR7bOp(ref, cm, xaBeLeafRwArg(tail(d), 1n)))
        ? xaBeLeafRwR7bOp(ref, cm, xaBeLeafRwArg(tail(d), 2n))
        : null
    );
  }
}

export function xaBeLeafRwR7bUsesOkP(ref: unknown, cm: unknown, v: unknown, ss: unknown): unknown {
  if ((ss === null)) {
    return true;
  } else {
    const s = head(ss);
    const i = nth(2n, s);
    const op = (al_eq(nth(1n, s), sym("inst")) ? xaBeLeafRwOp(i) : "");
    const ks = mapKeys(cm);
    return (
      al_truthy((al_truthy(xaBeLeafRwEdgeSiteP(ref, s, v, ks)) ? true : ((al_equal(op, "l.select") &&
        cm.has(xaBeLeafRwD0(i)) &&
        (!(al_truthy(xaBeLeafRwVarP(xaBeLeafRwArg(i, 0n), v))))) ? true : ((al_eq(nth(1n, s), sym("term")) &&
        al_equal(al_str(xaAirTermOp(i)), "ret") &&
        (al_equal((ref.get("cret") ?? null), "bool") || al_equal((ref.get("cret") ?? null), "void"))) ? true : ((al_equal(op, "l.val.bits") &&
        al_truthy(xaBeLeafRwBoolWordOkP(ref, ks, xaBeLeafRwSites(ref, xaBeLeafRwD0(i)), xaBeLeafRwD0(i)))) ? true : null)))))
        ? xaBeLeafRwR7bUsesOkP(ref, cm, v, tail(ss))
        : null
    );
  }
}

/** Collect `(v . w)` for every `l.val.bits` word reading any v in ks. */
export function xaBeLeafRwR7bWords(ref: unknown, ks: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    return xaBeLeafRwR7bWords(ref, tail(ks), xaBeLeafRwR7bWordsV(head(ks), xaBeLeafRwSites(ref, head(ks)), acc));
  }
}

export function xaBeLeafRwR7bWordsV(v: unknown, ss: unknown, acc: unknown): unknown {
  if ((ss === null)) {
    return acc;
  } else if ((al_eq(nth(1n, head(ss)), sym("inst")) &&
    al_equal(xaBeLeafRwOp(nth(2n, head(ss))), "l.val.bits"))) {
    return xaBeLeafRwR7bWordsV(v, tail(ss), cons(cons(v, xaBeLeafRwD0(nth(2n, head(ss)))), acc));
  } else {
    return xaBeLeafRwR7bWordsV(v, tail(ss), acc);
  }
}

/** Rewrite `h.const t` / `h.const nil` edge arguments targeting block parameters in cm across all terminators. */
export function xaBeLeafRwR7bEdges(ref: unknown, cm: unknown, ns: unknown): unknown {
  if ((ns === null)) {
    return ref;
  } else {
    const bn = head(ns);
    const tm = xaBeLeafRbTerm(xaBeLeafRwBlk(ref, bn));
    const ntm = xaAirMkTerm(
      xaAirTermOp(tm),
      xaBeLeafRwR7bEops(ref, cm, xaAirTermArgs(tm), null),
      xaAirTermSrc(tm),
      xaAirTermAttrs(tm)
    );
    return xaBeLeafRwR7bEdges(xaBeLeafRwSetTerm(ref, bn, ntm), cm, tail(ns));
  }
}

export function xaBeLeafRwR7bEops(ref: unknown, cm: unknown, os: unknown, acc: unknown): unknown {
  if ((os === null)) {
    return reverse(acc);
  } else if ((pairp(head(os)) && al_eq(head(head(os)), sym("blk-ref")))) {
    const b = xaBeLeafRwBlk(ref, nth(1n, head(os)));
    return xaBeLeafRwR7bEops(ref, cm, tail(os), cons(
      [
        sym("blk-ref"),
        nth(1n, head(os)),
        xaBeLeafRwR7bEargs(ref, cm, nth(2n, head(os)), xaBeLeafRbParams(b), null)
      ],
      acc
    ));
  } else if ((pairp(head(os)) &&
    al_eq(head(head(os)), sym("sw-arm")) &&
    pairp(nth(2n, head(os))) &&
    al_eq(head(nth(2n, head(os))), sym("blk-ref")))) {
    const br = nth(2n, head(os));
    const b = xaBeLeafRwBlk(ref, nth(1n, br));
    return xaBeLeafRwR7bEops(ref, cm, tail(os), cons(
      [
        sym("sw-arm"),
        nth(1n, head(os)),
        [sym("blk-ref"), nth(1n, br), xaBeLeafRwR7bEargs(ref, cm, nth(2n, br), xaBeLeafRbParams(b), null)]
      ],
      acc
    ));
  } else {
    return xaBeLeafRwR7bEops(ref, cm, tail(os), cons(head(os), acc));
  }
}

export function xaBeLeafRwR7bEargs(ref: unknown, cm: unknown, as: unknown, ps: unknown, acc: unknown): unknown {
  if (((as === null) || (ps === null))) {
    return reverse(acc);
  } else {
    const a = head(as);
    const pn = head(head(ps));
    const na = (
      cm.has(pn)
        ? (() => {
          const c = xaBeLeafRwR7bOp(ref, cm, a);
          if (al_truthy(c)) {
            return c;
          } else {
            return a;
          }
        })()
        : a
    );
    return xaBeLeafRwR7bEargs(ref, cm, tail(as), tail(ps), cons(na, acc));
  }
}

/** Retype every `l.select` and block parameter in cm to `i64` (rewriting select const operands to 0/1). */
export function xaBeLeafRwR7bRetype(ref: unknown, cm: unknown, ks: unknown): unknown {
  if ((ks === null)) {
    return ref;
  } else {
    const v = head(ks);
    const k = (cm.get(head(ks)) ?? null);
    return xaBeLeafRwR7bRetype((
      al_eq(k, sym("param"))
        ? xaBeLeafRwRetypeParam(ref, v, "i64")
        : (() => {
          const si = xaBeLeafRwDinst(ref, v);
          return xaBeLeafRwRetypeDst(
            ref,
            v,
            "i64",
            [
              xaBeLeafRwArg(si, 0n),
              xaBeLeafRwR7bOp(ref, cm, xaBeLeafRwArg(si, 1n)),
              xaBeLeafRwR7bOp(ref, cm, xaBeLeafRwArg(si, 2n))
            ]
          );
        })()
    ), cm, tail(ks));
  }
}

/**
 * (R7b) Promote the maximal closed `val-bool` network of `val` `l.select`s and non-entry `val` block parameters to
 * canonical `{0, 1}` `i64` words (unlocking `-> bool` joins, boolean helpers, and `eq` of booleans without `rt_val_t`).
 */
export function xaBeLeafRwR7b(ref: unknown): unknown {
  const cm = xaBeLeafRwR7bPrune(ref, xaBeLeafRwR7bGrow(ref, new Map()));
  if ((al_len(cm) === 0n)) {
    return sym("fail");
  } else {
    const ks = mapKeys(cm);
    const ws = xaBeLeafRwR7bWords(ref, ks, null);
    const r1 = xaBeLeafRwR7bEdges(ref, cm, (ref.get("order") ?? null));
    const r2 = xaBeLeafRwR7bRetype(r1, cm, ks);
    const r3 = xaBeLeafRwBoolWordsRw(r2, ks, ws);
    if ((!(al_truthy(xaBeLeafRwClosureEmptyP(r3, ks))))) {
      return sym("fail");
    } else {
      return xaBeLeafRwDirty(xaBeLeafRwLog(mapPut(r3, "vb", xaBeLeafRwSetAdd((r3.get("vb") ?? null), ks)), [sym("r7b"), ks]));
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
  const cached = (ref.get("r6-an") ?? null);
  const ctch = ((!(cached === null)) ? (ref.get("r6-tch") ?? null) : null);
  const ra = ((!(cached === null)) ? cons(ref, cached) : xaBeLeafRwAn(ref));
  const ref1 = head(ra);
  const an = tail(ra);
  const b = xaBeLeafRwBlk(ref1, bn);
  const ta = ((al_truthy(b) && al_equal(xaBeLeafRwTop(b), "ret")) ? xaAirTermArgs(xaBeLeafRbTerm(b)) : null);
  const v = ((al_truthy(ta) && (tail(ta) === null)) ? xaBeLeafRwVname(head(ta)) : null);
  const done = al_bool((((ref1.get("conv") ?? null) === null) ? new Map() : (ref1.get("conv") ?? null)).has(bn));
  const cret = (ref1.get("cret") ?? null);
  const plan = ((al_truthy(v) && (!al_truthy(done)) && (!(al_eq(an, sym("fail"))))) ? xaBeLeafRwR6Plan(xaBeLeafRwRetClass(ref1, an, bn, v), cret) : ((al_truthy(ta) && (!al_truthy(done)) && al_equal(cret, "void")) ? [sym("imm"), 0n] : null));
  const chkP = (
    al_truthy(plan)
      ? (
        al_bool((al_len(al_str(head(plan))) >= 3n)) &&
        al_equal(al_sub(al_str(head(plan)), 0n, 3n), "chk")
      )
      : null
  );
  const tm = ((!al_truthy(chkP)) ? null : ((!(ctch === null)) ? ctch : xaBeLeafRwTouched(ref1)));
  if ((plan === null)) {
    return sym("fail");
  } else if ((al_truthy(chkP) && (tm.has(bn) || al_truthy(xaBeLeafRwNonpreBlkAtP(ref1, an, bn, b))))) {
    return sym("fail");
  } else {
    const r2 = xaBeLeafRwDirty(
      xaBeLeafRwLog(
        xaBeLeafRwConvAdd(xaBeLeafRwR6Apply(ref1, bn, b, v, plan), bn),
        [sym("r6"), bn, head(plan)]
      )
    );
    if (al_eq(an, sym("fail"))) {
      return r2;
    } else {
      return mapPut(mapPut(r2, "r6-an", an), "r6-tch", ((tm === null) ? ctch : tm));
    }
  }
}

/**
 * Seed the R6 caches of ref once before a run of R6 attempts: the interval analysis and the touched-effect map of the
 * current CFG, so attempts the gate rejects (which keep the previous state) do not recompute them.
 */
export function xaBeLeafRwR6Seed(ref: unknown): unknown {
  const ra = xaBeLeafRwAn(ref);
  const r1 = head(ra);
  const an = tail(ra);
  if (al_eq(an, sym("fail"))) {
    return r1;
  } else {
    const tr = xaBeLeafRwTouchedRes(r1);
    return mapPut(mapPut(head(tr), "r6-an", an), "r6-tch", tail(tr));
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

/** Flip an integer compare opcode when swapping operands `(imm op x) -> (x op' imm)`. */
export function xaBeLeafRwSwapCmp(op: unknown): unknown {
  if (al_equal(op, "l.eq")) {
    return "l.eq";
  } else if (al_equal(op, "l.ne")) {
    return "l.ne";
  } else if (al_equal(op, "l.lt")) {
    return "l.gt";
  } else if (al_equal(op, "l.le")) {
    return "l.ge";
  } else if (al_equal(op, "l.gt")) {
    return "l.lt";
  } else if (al_equal(op, "l.ge")) {
    return "l.le";
  } else if (al_equal(op, "l.ult")) {
    return "l.ugt";
  } else if (al_equal(op, "l.ule")) {
    return "l.uge";
  } else if (al_equal(op, "l.ugt")) {
    return "l.ult";
  } else if (al_equal(op, "l.uge")) {
    return "l.ule";
  } else {
    return "";
  }
}

/**
 * Branch slot (`1` true edge, `2` false edge, or nil) of `(op x (imm-i k))` that proves 64-bit `x != 0`, restricted
 * to immediate bounds lowered directly by x86-64 `cmp r, i32` / `test r, r` and AArch64 `cmp-i`/`cmn-i`/`cbz`/`tbz`.
 * For `l.ne`/`l.eq` against 0, matches full-width zero tests; for ordered compares against small signed 32-bit
 * immediates, matches exact sign/range proofs (`x > c >= 0`, `x >= c >= 1`, `x < c <= 0`, `x <= c <= -1`, `u(x) > u`,
 * `u(x) >= u >= 1`) that both MIR verifiers independently re-verify on the final post-peephole machine stream.
 */
export function xaBeLeafRwW2Slot(op: unknown, k: unknown): unknown {
  const w = xaBeLeafIvWord(k);
  const s = head(w);
  const u = tail(w);
  const i32P = (al_bool((s >= -2147483648n)) && al_bool((s <= 2147483647n)));
  if ((al_equal(op, "l.ne") && (u === 0n))) {
    return 1n;
  } else if ((al_equal(op, "l.eq") && (u === 0n))) {
    return 2n;
  } else if ((!al_truthy(i32P))) {
    return null;
  } else if ((al_equal(op, "l.gt") && (s >= 0n))) {
    return 1n;
  } else if ((al_equal(op, "l.gt") && (s <= -1n))) {
    return 2n;
  } else if ((al_equal(op, "l.le") && (s >= 0n))) {
    return 2n;
  } else if ((al_equal(op, "l.le") && (s <= -1n))) {
    return 1n;
  } else if ((al_equal(op, "l.ge") && (s >= 1n))) {
    return 1n;
  } else if ((al_equal(op, "l.ge") && (s <= 0n))) {
    return 2n;
  } else if ((al_equal(op, "l.lt") && (s <= 0n))) {
    return 1n;
  } else if ((al_equal(op, "l.lt") && (s >= 1n))) {
    return 2n;
  } else if (al_equal(op, "l.ugt")) {
    return 1n;
  } else if (al_equal(op, "l.ule")) {
    return 2n;
  } else if ((al_equal(op, "l.uge") && (u >= 1n))) {
    return 1n;
  } else if ((al_equal(op, "l.ult") && (u >= 1n))) {
    return 2n;
  } else {
    return null;
  }
}

/** Extract `(x-name . nz-slot)` from a 64-bit compare instruction ci against an immediate proving `x != 0`, or nil. */
export function xaBeLeafRwW2Cmp(ci: unknown): unknown {
  const op = (al_truthy(ci) ? xaBeLeafRwOp(ci) : "");
  const as = (al_truthy(ci) ? xaAirInstArgs(ci) : null);
  const a0 = (pairp(as) ? head(as) : null);
  const a1 = ((pairp(as) && pairp(tail(as))) ? nth(1n, as) : null);
  if ((al_truthy(xaBeLeafRwVname(a0)) &&
    pairp(a1) &&
    al_eq(head(a1), sym("imm-i")) &&
    numberp(nth(1n, a1)))) {
    const sl = xaBeLeafRwW2Slot(op, nth(1n, a1));
    if (al_truthy(sl)) {
      return cons(xaBeLeafRwVname(a0), sl);
    } else {
      return null;
    }
  } else if ((al_truthy(xaBeLeafRwVname(a1)) &&
    pairp(a0) &&
    al_eq(head(a0), sym("imm-i")) &&
    numberp(nth(1n, a0)))) {
    const sl = xaBeLeafRwW2Slot(xaBeLeafRwSwapCmp(op), nth(1n, a0));
    if (al_truthy(sl)) {
      return cons(xaBeLeafRwVname(a1), sl);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * W2 witness of divisor dv at block dbn: a surviving nonzero compare (`l.ne`/`l.eq` 0, or ordered nonzero compare
 * `l.gt`/`l.le`/`l.ge`/`l.lt`/`l.ugt`/`l.ule`/`l.uge`/`l.ult` against a signed 32-bit immediate) on a word congruent
 * to dv itself, or on a word w with `Z(w)` and `dv = (l.sar w' 3)` (w, w' congruent), whose nonzero-edge target has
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
  const cm = xaBeLeafRwW2Cmp(ci);
  const x = (al_truthy(cm) ? head(cm) : null);
  const sl = (al_truthy(cm) ? tail(cm) : null);
  const nz = (al_truthy(sl) ? nth(1n, nth(sl, ta)) : null);
  const cfg = (al_eq(an, sym("fail")) ? null : (an.get("cfg") ?? null));
  const dirP = (
    al_truthy(x)
      ? (
        al_truthy(cfg)
          ? (al_equal(x, dv) || al_equal(xaBeLeafIvCkey(cfg, x), xaBeLeafIvCkey(cfg, dv)))
          : null
      )
      : null
  );
  const si = (al_truthy(dirP) ? null : xaBeLeafRwDop(ref, dv, "l.sar"));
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
    (al_truthy(dirP) || al_truthy(sarP)) &&
    al_truthy(xaBeLeafRwSingleEntryP(ref, nz, tn, sl)) &&
    al_truthy(xaBeLeafIvBidx(an, nz)) &&
    al_truthy(xaBeLeafIvBidx(an, dbn)) &&
    al_truthy(xaBeLeafIvDomP((an.get("idom") ?? null), xaBeLeafIvBidx(an, nz), xaBeLeafIvBidx(an, dbn))))) {
    return cons(sym("w2"), sarP);
  } else {
    return null;
  }
}

/**
 * Index of candidate W2 nonzero-branch witnesses `ckey(x) -> list of (tn nz-bidx x sl)` under analysis an:
 * walks `order` checking `single-entry-p` (constant for 0/1 pred at this two-edge `br` site; in general `refs-to`
 * avoids an `order` scan for 0/1 distinct pred while inspecting terminator edges, and scans `order` on multi-pred joins).
 */
export function xaBeLeafRwW2Index(ref: unknown, an: unknown): unknown {
  if (al_eq(an, sym("fail"))) {
    return new Map();
  } else {
    return xaBeLeafRwW2iNs(ref, an, (an.get("cfg") ?? null), (ref.get("order") ?? null), new Map());
  }
}

export function xaBeLeafRwW2iNs(ref: unknown, an: unknown, cfg: unknown, ns: unknown, wm: unknown): unknown {
  if ((ns === null)) {
    return wm;
  } else {
    const tn = head(ns);
    const b = xaBeLeafRwBlk(ref, tn);
    const ta = ((al_truthy(b) && al_equal(xaBeLeafRwTop(b), "br")) ? xaAirTermArgs(xaBeLeafRbTerm(b)) : null);
    const ci = (al_truthy(ta) ? xaBeLeafRwDinst(ref, xaBeLeafRwVname(head(ta))) : null);
    const cm = xaBeLeafRwW2Cmp(ci);
    const x = (al_truthy(cm) ? head(cm) : null);
    const sl = (al_truthy(cm) ? tail(cm) : null);
    const nz = (al_truthy(sl) ? nth(1n, nth(sl, ta)) : null);
    const nzbi = (
      (al_truthy(nz) && al_truthy(xaBeLeafRwSingleEntryP(ref, nz, tn, sl)))
        ? xaBeLeafIvBidx(an, nz)
        : null
    );
    if (al_truthy(nzbi)) {
      const k = xaBeLeafIvCkey(cfg, x);
      const e = [tn, nzbi, x, sl];
      const wm1 = mapPut(wm, k, cons(e, (wm.has(k) ? (wm.get(k) ?? null) : null)));
      return xaBeLeafRwW2iNs(ref, an, cfg, tail(ns), wm1);
    } else {
      return xaBeLeafRwW2iNs(ref, an, cfg, tail(ns), wm);
    }
  }
}

/** Indexed W2 lookup for divisor dv at block dbn via `wm` (walks `idom` in `xa-be-leaf-iv-dom-p` per candidate): returns `('w2 . sar-p)` or nil. */
export function xaBeLeafRwW2Wm(ref: unknown, an: unknown, wm: unknown, dbn: unknown, dv: unknown): unknown {
  const dbi = (al_eq(an, sym("fail")) ? null : xaBeLeafIvBidx(an, dbn));
  if ((dbi === null)) {
    return null;
  } else {
    const cfg = (an.get("cfg") ?? null);
    const idom = (an.get("idom") ?? null);
    const dk = xaBeLeafIvCkey(cfg, dv);
    const dHit = (wm.has(dk) ? xaBeLeafRwW2iHit(an, idom, dbi, (wm.get(dk) ?? null), null) : null);
    if (al_truthy(dHit)) {
      return cons(sym("w2"), null);
    } else {
      const si = xaBeLeafRwDop(ref, dv, "l.sar");
      const v0 = (
        (al_truthy(si) && al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(si, 1n), 3n)))
          ? xaBeLeafRwVname(xaBeLeafRwArg(si, 0n))
          : null
      );
      const sk = (al_truthy(v0) ? xaBeLeafIvCkey(cfg, v0) : null);
      if ((al_truthy(sk) &&
        wm.has(sk) &&
        al_truthy(xaBeLeafRwW2iHit(an, idom, dbi, (wm.get(sk) ?? null), true)))) {
        return cons(sym("w2"), true);
      } else {
        return null;
      }
    }
  }
}

export function xaBeLeafRwW2iHit(an: unknown, idom: unknown, dbi: unknown, es: unknown, needZ: unknown): unknown {
  if ((es === null)) {
    return null;
  } else if (al_truthy((() => {
    const e = head(es);
    return (
      al_truthy(xaBeLeafIvDomP(idom, nth(1n, e), dbi))
        ? (
          (!al_truthy(needZ))
            ? true
            : xaBeLeafIvZ(xaBeLeafRwAv(an, nth(0n, e), [sym("var"), nth(2n, e)]))
        )
        : null
    );
  })())) {
    return nth(0n, head(es));
  } else {
    return xaBeLeafRwW2iHit(an, idom, dbi, tail(es), needZ);
  }
}

/** Return the SOLE W2 witness block name `tn` for divisor dv at block dbn via `wm` (walks `idom` per candidate), or nil when 0 or >= 2. */
export function xaBeLeafRwW2SoleWm(ref: unknown, an: unknown, wm: unknown, dbn: unknown, dv: unknown): unknown {
  const dbi = (al_eq(an, sym("fail")) ? null : xaBeLeafIvBidx(an, dbn));
  if ((dbi === null)) {
    return null;
  } else {
    const cfg = (an.get("cfg") ?? null);
    const idom = (an.get("idom") ?? null);
    const dk = xaBeLeafIvCkey(cfg, dv);
    const acc1 = (wm.has(dk) ? xaBeLeafRwW2iCollect(an, idom, dbi, (wm.get(dk) ?? null), null, null) : null);
    if ((pairp(acc1) && pairp(tail(acc1)))) {
      return null;
    } else {
      const si = xaBeLeafRwDop(ref, dv, "l.sar");
      const v0 = (
        (al_truthy(si) && al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(si, 1n), 3n)))
          ? xaBeLeafRwVname(xaBeLeafRwArg(si, 0n))
          : null
      );
      const sk = (al_truthy(v0) ? xaBeLeafIvCkey(cfg, v0) : null);
      const acc2 = (
        (al_truthy(sk) && wm.has(sk))
          ? xaBeLeafRwW2iCollect(an, idom, dbi, (wm.get(sk) ?? null), true, acc1)
          : acc1
      );
      if ((pairp(acc2) && (tail(acc2) === null))) {
        return head(acc2);
      } else {
        return null;
      }
    }
  }
}

export function xaBeLeafRwW2iCollect(an: unknown, idom: unknown, dbi: unknown, es: unknown, needZ: unknown, acc: unknown): unknown {
  if (((es === null) || (pairp(acc) && pairp(tail(acc))))) {
    return acc;
  } else if (al_truthy((() => {
    const e = head(es);
    return (
      (!(al_truthy(member(nth(0n, e), acc))))
        ? (
          al_truthy(xaBeLeafIvDomP(idom, nth(1n, e), dbi))
            ? (
              (!al_truthy(needZ))
                ? true
                : xaBeLeafIvZ(xaBeLeafRwAv(an, nth(0n, e), [sym("var"), nth(2n, e)]))
            )
            : null
        )
        : null
    );
  })())) {
    return xaBeLeafRwW2iCollect(an, idom, dbi, tail(es), needZ, cons(nth(0n, head(es)), acc));
  } else {
    return xaBeLeafRwW2iCollect(an, idom, dbi, tail(es), needZ, acc);
  }
}

/** Indexed W1/W2 divisor witness derivation using precomputed `wm`. */
export function xaBeLeafRwDivWitWm(ref: unknown, an: unknown, wm: unknown, dbn: unknown, i: unknown): unknown {
  const op = (al_truthy(i) ? xaBeLeafRwOp(i) : "");
  if ((!(al_truthy(i) &&
    al_truthy(xaBeX64LeafInP(op, ["l.sdiv", "l.srem", "l.udiv", "l.urem"])) &&
    al_equal(xaBeLeafRwDty(i), "i64")))) {
    return null;
  } else {
    const dvo = xaBeLeafRwArg(i, 1n);
    const w1 = (
      pairp(dvo) &&
      (
        al_eq(head(dvo), sym("imm-i")) &&
        (numberp(nth(1n, dvo)) && al_bool((!(tail(xaBeLeafIvWord(nth(1n, dvo))) === 0n))))
      )
    );
    if (al_truthy(w1)) {
      return cons(sym("w1"), tail(xaBeLeafIvWord(nth(1n, dvo))));
    } else if (((!(al_eq(an, sym("fail")))) && al_truthy(xaBeLeafRwVname(dvo)))) {
      return xaBeLeafRwW2Wm(ref, an, wm, dbn, xaBeLeafRwAliasSrc(ref, xaBeLeafRwVname(dvo), 8n));
    } else {
      return null;
    }
  }
}

/**
 * Shared W1/W2 divisor witness derivation for a 64-bit integer division instruction `i` in block `dbn` of `ref`:
 * returns `('w1 . u)` (u nonzero normalized word), `('w2 . sar-p)`, or nil.
 */
export function xaBeLeafRwDivWit(ref: unknown, an: unknown, dbn: unknown, i: unknown): unknown {
  const op = (al_truthy(i) ? xaBeLeafRwOp(i) : "");
  if ((!(al_truthy(i) &&
    al_truthy(xaBeX64LeafInP(op, ["l.sdiv", "l.srem", "l.udiv", "l.urem"])) &&
    al_equal(xaBeLeafRwDty(i), "i64")))) {
    return null;
  } else {
    const dvo = xaBeLeafRwArg(i, 1n);
    const w1 = (
      pairp(dvo) &&
      (
        al_eq(head(dvo), sym("imm-i")) &&
        (numberp(nth(1n, dvo)) && al_bool((!(tail(xaBeLeafIvWord(nth(1n, dvo))) === 0n))))
      )
    );
    if (al_truthy(w1)) {
      return cons(sym("w1"), tail(xaBeLeafIvWord(nth(1n, dvo))));
    } else if (((!(al_eq(an, sym("fail")))) && al_truthy(xaBeLeafRwVname(dvo)))) {
      return xaBeLeafRwW2(ref, an, dbn, xaBeLeafRwAliasSrc(ref, xaBeLeafRwVname(dvo), 8n));
    } else {
      return null;
    }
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
    const wit = xaBeLeafRwDivWit(ref1, an, head(d), i);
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

/** Split instruction list `is` at target instruction `ins`: returns `(pre . post)` with `(car post) == ins`, or nil. */
export function xaBeLeafRwR9gSplit(is: unknown, ins: unknown, pre: unknown): unknown {
  if ((is === null)) {
    return null;
  } else if (al_eq(head(is), ins)) {
    return cons(reverse(pre), is);
  } else {
    return xaBeLeafRwR9gSplit(tail(is), ins, cons(head(is), pre));
  }
}

/** True when every instruction in `pre` is replayable in PRE under `ref` and `an` (PRE_OPS, `bigs`, or witnessed division). */
export function xaBeLeafRwR9gPreOkP(ref: unknown, an: unknown, dbn: unknown, pre: unknown): unknown {
  if ((pre === null)) {
    return true;
  } else if ((al_truthy(xaBeLeafRwPreInstP(head(pre))) ||
    al_truthy(xaBeLeafRwPreBigP(ref, head(pre))) ||
    ((!(al_eq(an, sym("fail")))) && (!(xaBeLeafRwDivWit(ref, an, dbn, head(pre)) === null))))) {
    return xaBeLeafRwR9gPreOkP(ref, an, dbn, tail(pre));
  } else {
    return null;
  }
}

/**
 * True when a `('w2 . t)` witness on `dv = (l.sar w 3)` either comes from a loop-header parameter (where MIR `zwalk`
 * fails closed on revisited loop labels) OR its `l.sar` is defined in a block NOT dominated by the W2 branch (so the
 * `sar` is hoisted above the zero-test and MIR `wwalk` walks past the test on the shifted register).
 */
export function xaBeLeafRwR9gSarLoopP(ref: unknown, an: unknown, dbn: unknown, dv: unknown): unknown {
  const dv0 = xaBeLeafRwAliasSrc(ref, dv, 8n);
  const sd = xaBeLeafRwDef(ref, dv0);
  const si = ((al_truthy(sd) && (!(al_eq(tail(sd), sym("param"))))) ? tail(sd) : null);
  const w = (
    (al_truthy(si) &&
      al_equal(xaBeLeafRwOp(si), "l.sar") &&
      al_truthy(xaBeLeafRwImmP(xaBeLeafRwArg(si, 1n), 3n)))
      ? xaBeLeafRwVname(xaBeLeafRwArg(si, 0n))
      : null
  );
  const cfg = ((al_truthy(w) && (!(al_eq(an, sym("fail"))))) ? (an.get("cfg") ?? null) : null);
  const k = (al_truthy(cfg) ? xaBeLeafIvCkey(cfg, w) : null);
  const d = (al_truthy(k) ? xaBeLeafRwDef(ref, k) : null);
  const bi = ((al_truthy(d) && al_eq(tail(d), sym("param"))) ? xaBeLeafIvBidx(an, head(d)) : null);
  const sbi = ((al_truthy(cfg) && al_truthy(sd)) ? xaBeLeafIvBidx(an, head(sd)) : null);
  const w2Ok = (al_truthy(sbi) ? xaBeLeafRwR9gW2DomsSarP(ref, an, sbi, dbn, dv0) : null);
  return al_or(
    (al_truthy(bi) ? al_bool((an.get("loops") ?? null).has(bi)) : null),
    () => al_bool((!al_truthy(w2Ok)))
  );
}

export function xaBeLeafRwR9gW2DomsSarP(ref: unknown, an: unknown, sbi: unknown, dbn: unknown, dv0: unknown): unknown {
  return xaBeLeafRwR9gW2dsNs(ref, an, sbi, dbn, dv0, (ref.get("order") ?? null));
}

export function xaBeLeafRwR9gW2dsNs(ref: unknown, an: unknown, sbi: unknown, dbn: unknown, dv0: unknown, ns: unknown): unknown {
  if ((ns === null)) {
    return null;
  } else {
    const tn = head(ns);
    const m = xaBeLeafRwW2At(ref, an, dbn, dv0, tn);
    const tbi = (al_truthy(m) ? xaBeLeafIvBidx(an, tn) : null);
    if ((al_truthy(m) &&
      al_truthy(tbi) &&
      al_truthy(xaBeLeafIvDomP((an.get("idom") ?? null), tbi, sbi)))) {
      return true;
    } else {
      return xaBeLeafRwR9gW2dsNs(ref, an, sbi, dbn, dv0, tail(ns));
    }
  }
}

/**
 * (R9g) Guarded division W2 injection at `touched-effect == false` for 64-bit `l.sdiv`/`l.srem`/`l.udiv`/`l.urem` `dn`
 * whose variable divisor `dv` has no W1/W2 witness (or a loop-header / hoisted-sar `('w2 . t)` witness whose MIR
 * `wwalk`/`zwalk` fails closed): splits block `dbn` right before `dn` into `(br (l.ne dv 0) ok bail)` where `bail` is
 * cold `(trap "leaf_bail")` and `ok` holds `dn` and the block's tail, giving both AIR `R9` and the independent
 * x86-64/AArch64 MIR verifiers a textbook dominating `('w2 . nil)` nonzero witness with zero `#DE` risk.
 */
export function xaBeLeafRwR9g(ref: unknown, dn: unknown): unknown {
  const ra = xaBeLeafRwAn(ref);
  const ref1 = head(ra);
  const an = tail(ra);
  const d = xaBeLeafRwDef(ref1, dn);
  const dbn = ((al_truthy(d) && (!(al_eq(tail(d), sym("param"))))) ? head(d) : null);
  const ins = (al_truthy(dbn) ? tail(d) : null);
  const op = (al_truthy(ins) ? xaBeLeafRwOp(ins) : "");
  const dv = (
    (al_truthy(ins) &&
      al_truthy(xaBeX64LeafInP(op, ["l.sdiv", "l.srem", "l.udiv", "l.urem"])) &&
      al_equal(xaBeLeafRwDty(ins), "i64"))
      ? xaBeLeafRwVname(xaBeLeafRwArg(ins, 1n))
      : null
  );
  const wit = (al_truthy(dv) ? xaBeLeafRwDivWit(ref1, an, dbn, ins) : null);
  const need = (
    al_truthy(dv)
      ? (
        (wit === null)
          ? true
          : (
            al_eq(head(wit), sym("w2"))
              ? (al_truthy(tail(wit)) ? xaBeLeafRwR9gSarLoopP(ref1, an, dbn, dv) : null)
              : null
          )
      )
      : null
  );
  const b = (al_truthy(need) ? xaBeLeafRwBlk(ref1, dbn) : null);
  const sp = (al_truthy(b) ? xaBeLeafRwR9gSplit(xaBeLeafRbInsts(b), ins, null) : null);
  if (((sp === null) ||
    xaBeLeafRwTouched(ref1).has(dbn) ||
    (!(al_truthy(xaBeLeafRwR9gPreOkP(ref1, an, dbn, head(sp))))))) {
    return sym("fail");
  } else {
    const fr = xaBeLeafRwFreshes(ref1, [(dn + "_r9gc"), (dn + "_r9go"), (dn + "_r9gb")], null);
    const cn = nth(0n, head(fr));
    const okn = nth(1n, head(fr));
    const bln = nth(2n, head(fr));
    const ci = xaBeLeafRwMk(cn, "b1", "l.ne", [[sym("var"), dv], [sym("imm-i"), 0n]]);
    const r1 = xaBeLeafRwPutBlk(
      tail(fr),
      xaBeLeafRbMk(
        dbn,
        xaBeLeafRbParams(b),
        xaAppendFast(head(sp), [ci]),
        xaAirMkTerm(
          "br",
          [[sym("var"), cn], [sym("blk-ref"), okn, null], [sym("blk-ref"), bln, null]],
          null,
          null
        ),
        xaBeLeafRbAttrs(b)
      )
    );
    const r2 = xaBeLeafRwPutBlk(r1, xaBeLeafRbMk(okn, null, tail(sp), xaBeLeafRbTerm(b), null));
    const r3 = xaBeLeafRwPutBlk(r2, xaBeLeafRbMk(bln, null, null, xaBeLeafRwBailTerm(), ["cold"]));
    const r4 = mapPut(r3, "order", xaBeLeafRwSplice((r3.get("order") ?? null), dbn, [dbn, okn, bln]));
    return xaBeLeafRwDirty(xaBeLeafRwLog(r4, [sym("r9g"), dbn, okn, bln, dn]));
  }
}

