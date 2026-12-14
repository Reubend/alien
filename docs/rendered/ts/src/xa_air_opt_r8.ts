// [Alien pure view (ts) | 26 fns, 0 structs | 0 effectful]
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
function al_vec_ref(v: any, i: any): any { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** True when `k` is in integer list `ks`. */
// local
function xaAirR22MemI(ks: unknown, k: bigint): boolean {
  if ((ks === null)) {
    return null;
  } else if ((head(ks) === k)) {
    return true;
  } else {
    return xaAirR22MemI(tail(ks), k);
  }
}

/** Seed `s61-m` with every `i64` param whose `(range lo hi)` fact lies inside signed 61-bit `[-2^60, 2^60-1]`. */
// local
function xaAirR22SeedS61Ps(ps: unknown, m: unknown): unknown {
  if ((ps === null)) {
    return m;
  } else {
    const p = head(ps);
    const nm = xaAirVParamName(p);
    const ty = al_str(xaAirVParamType(p));
    const rg = xaAirR18rfRangeFact(xaAirVParamFacts(p));
    return xaAirR22SeedS61Ps(tail(ps), (
      (al_equal(ty, "i64") &&
        pairp(rg) &&
        (head(rg) >= -1152921504606846976n) &&
        (tail(rg) <= 1152921504606846975n))
        ? mapPut(m, nm, true)
        : m
    ));
  }
}

/** Scan instructions of one block to mark every `i64` value guaranteed in `[-2^60, 2^60-1]` (`l.sar >= 3`, `l.sext`/`l.zext i32`). */
// local
function xaAirR22S61Iv(iv: readonly unknown[], i: bigint, n: bigint, vt: unknown, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    const ok = (
      pairp(ds)
        ? (
          (tail(ds) === null)
            ? (
              al_equal(al_str(xaAirVDstType(head(ds))), "i64")
                ? (
                  (xaListLen(as) === 2n)
                    ? al_or(
                      (
                        al_equal(op, "l.sar")
                          ? (
                            al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i"))
                              ? (
                                al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as))))
                                  ? (al_bool((xaAirVOpArg1(nth(1n, as)) >= 3n)) && al_bool((xaAirVOpArg1(nth(1n, as)) <= 63n)))
                                  : null
                              )
                              : null
                          )
                          : null
                      ),
                      () => (
                        (al_equal(op, "l.sext") || al_equal(op, "l.zext")) &&
                        (
                          al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
                          (
                            al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i64") &&
                            (
                              al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
                              al_equal(al_str(xaAirVOpType(nth(1n, as), vt)), "i32")
                            )
                          )
                        )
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
    return xaAirR22S61Iv(iv, al_wrap((i + 1n)), n, vt, (al_truthy(ok) ? mapPut(m, xaAirVDstName(head(ds)), true) : m));
  }
}

/** Scan all blocks to collect initial `s61-m` and all block names targeted by any instruction-level `blk-ref`. */
// local
function xaAirR22S61Blks(blks: readonly unknown[], b: bigint, nb: bigint, vt: unknown, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    const blk = al_vec_ref(blks, b);
    const iv = xaAirBlkInsts(blk);
    const m1 = xaAirR22SeedS61Ps(xaAirBlkParams(blk), m);
    return xaAirR22S61Blks(blks, al_wrap((b + 1n)), nb, vt, xaAirR22S61Iv(iv, 0n, al_len(iv), vt, m1));
  }
}

/** Collect instruction-level `blk-ref` targets across `ops`. */
// local
function xaAirR22IrefOps(ops: unknown, m: unknown): unknown {
  if ((ops === null)) {
    return m;
  } else if (al_eq(xaAirVOpTag(head(ops)), sym("blk-ref"))) {
    return xaAirR22IrefOps(tail(ops), mapPut(m, al_str(xaAirVOpArg1(head(ops))), true));
  } else {
    return xaAirR22IrefOps(tail(ops), m);
  }
}

/** Collect instruction-level `blk-ref` targets across one block's instructions. */
// local
function xaAirR22IrefIv(iv: readonly unknown[], i: bigint, n: bigint, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    return xaAirR22IrefIv(iv, al_wrap((i + 1n)), n, xaAirR22IrefOps(xaAirInstArgs(al_vec_ref(iv, i)), m));
  }
}

/** Collect instruction-level `blk-ref` targets across all blocks. */
// local
function xaAirR22IrefBlks(blks: readonly unknown[], b: bigint, nb: bigint, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    const iv = xaAirBlkInsts(al_vec_ref(blks, b));
    return xaAirR22IrefBlks(blks, al_wrap((b + 1n)), nb, xaAirR22IrefIv(iv, 0n, al_len(iv), m));
  }
}

/**
 * Check whether every incoming terminator edge to `(bnm, pidx)` passes a value in `s61-m` (or fixnum imm or self `pnm`).
 * Returns `(cons ok-p non-self-p)`.
 */
// local
function xaAirR22InOps(ops: unknown, bnm: string, pidx: bigint, pnm: string, s61M: unknown, ok: unknown, nself: unknown): unknown {
  if (((!al_truthy(ok)) || (ops === null))) {
    return cons(ok, nself);
  } else {
    const a = head(ops);
    if ((al_eq(xaAirVOpTag(a), sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(a)), bnm))) {
      const ea = xaAirVOpArg2(a);
      if ((xaListLen(ea) <= pidx)) {
        return cons(null, null);
      } else {
        const v = nth(pidx, ea);
        const tg = xaAirVOpTag(v);
        if ((al_eq(tg, sym("var")) && al_equal(xaAirVOpArg1(v), pnm))) {
          return xaAirR22InOps(tail(ops), bnm, pidx, pnm, s61M, ok, nself);
        } else if ((al_eq(tg, sym("var")) && s61M.has(xaAirVOpArg1(v)))) {
          return xaAirR22InOps(tail(ops), bnm, pidx, pnm, s61M, ok, true);
        } else if ((al_eq(tg, sym("imm-i")) && al_truthy(xaAirS3FixnumP(xaAirVOpArg1(v))))) {
          return xaAirR22InOps(tail(ops), bnm, pidx, pnm, s61M, ok, true);
        } else {
          return cons(null, null);
        }
      }
    } else if (al_eq(xaAirVOpTag(a), sym("sw-arm"))) {
      return xaAirR22InOps(cons(nth(2n, a), tail(ops)), bnm, pidx, pnm, s61M, ok, nself);
    } else {
      return xaAirR22InOps(tail(ops), bnm, pidx, pnm, s61M, ok, nself);
    }
  }
}

/** Walk all blocks' terminators checking incoming args for param `(bnm, pidx, pnm)`. */
// local
function xaAirR22ParamS61P(blks: readonly unknown[], b: bigint, nb: bigint, bnm: string, pidx: bigint, pnm: string, s61M: unknown, nself: unknown): boolean {
  if ((b >= nb)) {
    return nself;
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blks, b));
    const r = (
      (tm === null)
        ? cons(true, nself)
        : xaAirR22InOps(xaAirTermArgs(tm), bnm, pidx, pnm, s61M, true, nself)
    );
    if ((!al_truthy(head(r)))) {
      return null;
    } else {
      return xaAirR22ParamS61P(blks, al_wrap((b + 1n)), nb, bnm, pidx, pnm, s61M, tail(r));
    }
  }
}

/** Promote block params of `blk` whose every incoming edge is already in `s61-m`. */
// local
function xaAirR22S61BlkPs(ps: unknown, pidx: bigint, bnm: string, blks: readonly unknown[], nb: bigint, s61M: unknown): unknown {
  if ((ps === null)) {
    return s61M;
  } else {
    const p = head(ps);
    const nm = xaAirVParamName(p);
    const ty = al_str(xaAirVParamType(p));
    return xaAirR22S61BlkPs(tail(ps), al_wrap((pidx + 1n)), bnm, blks, nb, (
      (al_equal(ty, "i64") &&
        (!s61M.has(nm)) &&
        al_truthy(xaAirR22ParamS61P(blks, 0n, nb, bnm, pidx, nm, s61M, null)))
        ? mapPut(s61M, nm, true)
        : s61M
    ));
  }
}

/** Promote `s61-m` across all non-handler blocks without instruction-level `blk-ref`s. */
// local
function xaAirR22S61Params(blks: readonly unknown[], b: bigint, nb: bigint, irefM: unknown, s61M: unknown): unknown {
  if ((b >= nb)) {
    return s61M;
  } else {
    const blk = al_vec_ref(blks, b);
    const bnm = al_str(xaAirBlkName(blk));
    const s1 = (
      ((b === 0n) || al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) || irefM.has(bnm))
        ? s61M
        : xaAirR22S61BlkPs(xaAirBlkParams(blk), 0n, bnm, blks, nb, s61M)
    );
    return xaAirR22S61Params(blks, al_wrap((b + 1n)), nb, irefM, s1);
  }
}

/** True when `T` is a scalar memory type supported by alias-free `l.store -> l.load` forwarding / self-store DSE. */
// local
function xaAirR22MtyP(ty: string): boolean {
  return (
    al_equal(ty, "i8") ||
    (
      al_equal(ty, "i16") ||
      (al_equal(ty, "i32") || (al_equal(ty, "i64") || (al_equal(ty, "f64") || al_equal(ty, "val"))))
    )
  );
}

/**
 * Derive sole-predecessor edge state `(list eq-m ne-m nn-m ld-m st-m)` for block `b` from `out-m`.
 * Inherits `eq-m`/`ne-m`/`nn-m` from `idom[b]`; inherits `ld-m`/`st-m` ONLY along a sole non-handler pred edge.
 */
// local
function xaAirR22EdgeSt(b: bigint, blks: readonly unknown[], bi: unknown, predsM: unknown, defM: unknown, vt: unknown, irefM: unknown, outM: unknown, idom: unknown): unknown {
  const idb = (idom.get(b) ?? null);
  const idSt = (((b > 0n) && (!(idb === null)) && outM.has(idb)) ? (outM.get(idb) ?? null) : null);
  const eq0 = ((idSt === null) ? new Map() : nth(0n, idSt));
  const ne0 = ((idSt === null) ? new Map() : nth(1n, idSt));
  const nn0 = ((idSt === null) ? new Map() : nth(2n, idSt));
  const ps = (predsM.get(b) ?? null);
  const bblk = ((b > 0n) ? al_vec_ref(blks, b) : null);
  const bnm = ((bblk === null) ? "" : al_str(xaAirBlkName(bblk)));
  const soleP = (
    al_bool((b > 0n)) &&
    (
      pairp(ps) &&
      (
        al_bool((tail(ps) === null)) &&
        (
          al_bool((!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(bblk), "handler"))))) &&
          al_bool((!irefM.has(bnm)))
        )
      )
    )
  );
  const pSt = ((al_truthy(soleP) && outM.has(head(ps))) ? (outM.get(head(ps)) ?? null) : null);
  const ld0 = ((pSt === null) ? new Map() : nth(3n, pSt));
  const st0 = ((pSt === null) ? new Map() : nth(4n, pSt));
  if ((!al_truthy(soleP))) {
    return [eq0, ne0, nn0, ld0, st0];
  } else {
    const p = head(ps);
    const pblk = al_vec_ref(blks, p);
    const tm = xaAirBlkTerm(pblk);
    const tas = ((tm === null) ? null : xaAirTermArgs(tm));
    if ((!((!(tm === null)) &&
      al_equal(al_str(xaAirTermOp(tm)), "br") &&
      (xaListLen(tas) === 3n) &&
      al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")) &&
      al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref"))))) {
      return [eq0, ne0, nn0, ld0, st0];
    } else {
      const tb = (bi.get(al_str(xaAirVOpArg1(nth(1n, tas)))) ?? null);
      const fb = (bi.get(al_str(xaAirVOpArg1(nth(2n, tas)))) ?? null);
      if (((tb === null) || (fb === null) || (tb === fb) || ((!(b === tb)) && (!(b === fb))))) {
        return [eq0, ne0, nn0, ld0, st0];
      } else {
        const isT = al_bool((b === tb));
        const ci = (defM.get(xaAirVOpArg1(nth(0n, tas))) ?? null);
        const cop = ((ci === null) ? "" : al_str(xaAirInstOp(ci)));
        const cas = ((ci === null) ? null : xaAirInstArgs(ci));
        if ((!((xaListLen(cas) === 2n) &&
          al_eq(xaAirVOpTag(nth(0n, cas)), sym("var")) &&
          al_equal(al_str(xaAirVOpType(nth(0n, cas), vt)), "i64") &&
          al_eq(xaAirVOpTag(nth(1n, cas)), sym("imm-i")) &&
          al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, cas))))))) {
          return [eq0, ne0, nn0, ld0, st0];
        } else {
          const x = xaAirVOpArg1(nth(0n, cas));
          const k = xaAirVOpArg1(nth(1n, cas));
          const eq1 = (
            ((al_equal(cop, "l.eq") && al_truthy(isT)) || (al_equal(cop, "l.ne") && (!al_truthy(isT))))
              ? mapPut(eq0, x, k)
              : eq0
          );
          const neOld = (ne0.get(x) ?? null);
          const ne1 = (
            (((al_equal(cop, "l.eq") && (!al_truthy(isT))) || (al_equal(cop, "l.ne") && al_truthy(isT))) &&
              (!(al_truthy(xaAirR22MemI(neOld, k)))) &&
              (xaListLen(neOld) < 8n))
              ? mapPut(ne0, x, cons(k, neOld))
              : ne0
          );
          const nn1 = (
            ((al_equal(cop, "l.lt") && (!al_truthy(isT)) && (k >= 0n)) ||
              (al_equal(cop, "l.ge") && al_truthy(isT) && (k >= 0n)) ||
              (al_equal(cop, "l.le") && (!al_truthy(isT)) && (k >= -1n)) ||
              (al_equal(cop, "l.gt") && al_truthy(isT) && (k >= -1n)) ||
              (al_equal(cop, "l.ult") && al_truthy(isT) && (k > 0n)) ||
              (al_equal(cop, "l.ule") && al_truthy(isT) && (k >= 0n)))
              ? mapPut(nn0, x, true)
              : nn0
          );
          return [eq1, ne1, nn1, ld0, st0];
        }
      }
    }
  }
}

/** Rewrite one block's instructions for R22-A (eq/ne folding, sub-zero fold, 61-bit sar-shl unbox, self-store DSE & fwd). */
// local
function xaAirR22FoldIv(iv: readonly unknown[], i: bigint, n: bigint, vt: unknown, defM: unknown, hrefM: unknown, s61M: unknown, eqM: unknown, neM: unknown, nnM: unknown, ldM: unknown, stM: unknown, subM: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [(al_truthy(chg) ? xaAirListToVec(reverse(acc)) : iv), defM, ldM, stM, subM, chg];
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    const plain = (al_bool((xaAirInstAttrs(ins) === null)) && al_bool((xaAirInstFacts(ins) === null)));
    const oneD = (al_truthy(plain) ? (pairp(ds) && al_bool((tail(ds) === null))) : null);
    const dnm = (al_truthy(oneD) ? xaAirVDstName(head(ds)) : "");
    const dty = (al_truthy(oneD) ? al_str(xaAirVDstType(head(ds))) : "");
    if ((al_truthy(plain) &&
      al_equal(op, "l.store") &&
      (xaListLen(as) === 4n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_truthy(xaAirR22MtyP(al_str(xaAirVOpArg1(nth(0n, as))))) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(2n, as)))) &&
      (xaAirVOpArg1(nth(2n, as)) >= 0n))) {
      const ty = al_str(xaAirVOpArg1(nth(0n, as)));
      const b = xaAirVOpArg1(nth(1n, as));
      const off = xaAirVOpArg1(nth(2n, as));
      const vop = xaAirOptSubstResolve(nth(3n, as), subM, 0n);
      const key = (ty + "|" + b + "|" + al_str(off));
      const vnm = (al_eq(xaAirVOpTag(vop), sym("var")) ? xaAirVOpArg1(vop) : "");
      const vOk = (al_bool((!(al_equal(vnm, "")))) && al_equal(al_str(xaAirVOpType(vop, vt)), ty));
      if ((al_truthy(vOk) && al_equal((ldM.get(vnm) ?? null), key))) {
        return xaAirR22FoldIv(iv, al_wrap((i + 1n)), n, vt, defM, hrefM, s61M, eqM, neM, nnM, ldM, stM, subM, acc, true);
      } else {
        const st1 = (al_truthy(vOk) ? mapPut(new Map(), key, cons(vop, ty)) : new Map());
        return xaAirR22FoldIv(iv, al_wrap((i + 1n)), n, vt, defM, hrefM, s61M, eqM, neM, nnM, new Map(), st1, subM, cons(ins, acc), chg);
      }
    } else if ((al_truthy(oneD) &&
      al_equal(op, "l.load") &&
      (xaListLen(as) === 3n) &&
      al_truthy(xaAirR22MtyP(dty)) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, as))), dty) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(2n, as)))) &&
      (xaAirVOpArg1(nth(2n, as)) >= 0n))) {
      const key = (dty + "|" + xaAirVOpArg1(nth(1n, as)) + "|" + al_str(xaAirVOpArg1(nth(2n, as))));
      const hit = (stM.get(key) ?? null);
      if ((pairp(hit) && al_equal(tail(hit), dty) && (!hrefM.has(dnm)))) {
        return xaAirR22FoldIv(iv, al_wrap((i + 1n)), n, vt, defM, hrefM, s61M, eqM, neM, nnM, ldM, stM, mapPut(subM, dnm, head(hit)), acc, true);
      } else {
        return xaAirR22FoldIv(iv, al_wrap((i + 1n)), n, vt, defM, hrefM, s61M, eqM, neM, nnM, mapPut(ldM, dnm, key), mapPut(stM, key, cons([sym("var"), dnm], dty)), subM, cons(ins, acc), chg);
      }
    } else if ((al_truthy(oneD) &&
      (al_equal(op, "l.eq") || al_equal(op, "l.ne")) &&
      al_equal(dty, "b1") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_equal(al_str(xaAirVOpType(nth(0n, as), vt)), "i64") &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))))) {
      const x0 = xaAirVOpArg1(nth(0n, as));
      const k0 = xaAirVOpArg1(nth(1n, as));
      const xi = ((k0 === 0n) ? (defM.get(x0) ?? null) : null);
      const xop = ((xi === null) ? "" : al_str(xaAirInstOp(xi)));
      const xas = ((xi === null) ? null : xaAirInstArgs(xi));
      const subOk = (
        al_equal(xop, "l.sub")
          ? (
            (xaAirInstAttrs(xi) === null)
              ? (
                (xaAirInstFacts(xi) === null)
                  ? (
                    (xaListLen(xas) === 2n)
                      ? (
                        al_eq(xaAirVOpTag(nth(0n, xas)), sym("var"))
                          ? (
                            al_equal(al_str(xaAirVOpType(nth(0n, xas), vt)), "i64")
                              ? (
                                al_eq(xaAirVOpTag(nth(1n, xas)), sym("imm-i"))
                                  ? xaAirS3FixnumP(xaAirVOpArg1(nth(1n, xas)))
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
      const x = (al_truthy(subOk) ? xaAirVOpArg1(nth(0n, xas)) : x0);
      const k = (al_truthy(subOk) ? xaAirVOpArg1(nth(1n, xas)) : k0);
      const isEq = al_equal(op, "l.eq");
      const foldV = (((eqM.has(x) && ((eqM.get(x) ?? null) === k)) ||
        (al_truthy(subOk) && eqM.has(x0) && ((eqM.get(x0) ?? null) === 0n))) ? (al_truthy(isEq) ? sym("b1-t") : sym("b1-f")) : ((eqM.has(x) ||
        al_truthy(xaAirR22MemI((neM.get(x) ?? null), k)) ||
        (al_truthy(subOk) && (eqM.has(x0) || al_truthy(xaAirR22MemI((neM.get(x0) ?? null), 0n))))) ? (al_truthy(isEq) ? sym("b1-f") : sym("b1-t")) : null));
      if ((!(foldV === null))) {
        const ni = xaAirMkInst(
          ds,
          "l.eq",
          (
            al_eq(foldV, sym("b1-t"))
              ? [[sym("imm-i"), 0n], [sym("imm-i"), 0n]]
              : [[sym("imm-i"), 0n], [sym("imm-i"), 1n]]
          ),
          null,
          xaAirInstSrc(ins),
          null
        );
        return xaAirR22FoldIv(iv, al_wrap((i + 1n)), n, vt, mapPut(defM, dnm, ni), hrefM, s61M, eqM, neM, nnM, ldM, stM, subM, cons(ni, acc), true);
      } else if (al_truthy(subOk)) {
        const ni = xaAirMkInst(ds, op, [nth(0n, xas), nth(1n, xas)], null, xaAirInstSrc(ins), null);
        return xaAirR22FoldIv(iv, al_wrap((i + 1n)), n, vt, mapPut(defM, dnm, ni), hrefM, s61M, eqM, neM, nnM, ldM, stM, subM, cons(ni, acc), true);
      } else {
        return xaAirR22FoldIv(iv, al_wrap((i + 1n)), n, vt, defM, hrefM, s61M, eqM, neM, nnM, ldM, stM, subM, cons(ins, acc), chg);
      }
    } else if ((al_truthy(oneD) &&
      al_equal(op, "l.sar") &&
      al_equal(dty, "i64") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), 3n))) {
      const xi = (defM.get(xaAirVOpArg1(nth(0n, as))) ?? null);
      const xop = ((xi === null) ? "" : al_str(xaAirInstOp(xi)));
      const xas = ((xi === null) ? null : xaAirInstArgs(xi));
      const ni = (
        ((al_equal(xop, "l.sub") || al_equal(xop, "l.add")) &&
          (xaListLen(xas) === 2n) &&
          al_eq(xaAirVOpTag(nth(0n, xas)), sym("var")) &&
          al_eq(xaAirVOpTag(nth(1n, xas)), sym("imm-i")) &&
          al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, xas)))))
          ? (() => {
            const k2 = xaAirVOpArg1(nth(1n, xas));
            const shi = (defM.get(xaAirVOpArg1(nth(0n, xas))) ?? null);
            if ((((k2 & 7n) === 0n) &&
              (k2 >= -8192n) &&
              (k2 <= 8192n) &&
              (!(shi === null)) &&
              al_equal(al_str(xaAirInstOp(shi)), "l.shl") &&
              (xaListLen(xaAirInstArgs(shi)) === 2n) &&
              al_eq(xaAirVOpTag(nth(0n, xaAirInstArgs(shi))), sym("var")) &&
              al_eq(xaAirVOpTag(nth(1n, xaAirInstArgs(shi))), sym("imm-i")) &&
              al_equal(xaAirVOpArg1(nth(1n, xaAirInstArgs(shi))), 3n))) {
              const wnm = xaAirVOpArg1(nth(0n, xaAirInstArgs(shi)));
              const dk = (k2 >> 3n);
              const delta = (al_equal(xop, "l.sub") ? al_wrap((0n - dk)) : dk);
              if ((s61M.has(wnm) && ((delta === 0n) || ((delta < 0n) && (delta >= -1024n) && nnM.has(wnm))))) {
                return xaAirMkInst(ds, xop, [[sym("var"), wnm], [sym("imm-i"), dk]], null, xaAirInstSrc(ins), null);
              } else {
                return null;
              }
            } else {
              return null;
            }
          })()
          : null
      );
      if ((!(ni === null))) {
        return xaAirR22FoldIv(iv, al_wrap((i + 1n)), n, vt, mapPut(defM, dnm, ni), hrefM, s61M, eqM, neM, nnM, ldM, stM, subM, cons(ni, acc), true);
      } else {
        return xaAirR22FoldIv(iv, al_wrap((i + 1n)), n, vt, defM, hrefM, s61M, eqM, neM, nnM, ldM, stM, subM, cons(ins, acc), chg);
      }
    } else if ((al_truthy(xaAirR17spPureOpP(op)) || al_equal(op, "l.load") || al_equal(op, "l.loadx"))) {
      return xaAirR22FoldIv(iv, al_wrap((i + 1n)), n, vt, defM, hrefM, s61M, eqM, neM, nnM, ldM, stM, subM, cons(ins, acc), chg);
    } else {
      return xaAirR22FoldIv(iv, al_wrap((i + 1n)), n, vt, defM, hrefM, s61M, eqM, neM, nnM, new Map(), new Map(), subM, cons(ins, acc), chg);
    }
  }
}

/** RPO walk for R22-A across all blocks of a function. */
// local
function xaAirR22Rpo(rpo: unknown, blks: readonly unknown[], bi: unknown, predsM: unknown, idom: unknown, vt: unknown, defM: unknown, hrefM: unknown, irefM: unknown, s61M: unknown, nb: bigint, outM: unknown, subM: unknown, edits: unknown, chg: unknown): unknown {
  if ((rpo === null)) {
    return [xaAirR2ApplyEdits(blks, 0n, nb, edits, null), subM, chg];
  } else {
    const b = head(rpo);
    const blk = al_vec_ref(blks, b);
    const iv = xaAirBlkInsts(blk);
    const es = xaAirR22EdgeSt(b, blks, bi, predsM, defM, vt, irefM, outM, idom);
    const r = xaAirR22FoldIv(iv, 0n, al_len(iv), vt, defM, hrefM, s61M, nth(0n, es), nth(1n, es), nth(2n, es), nth(3n, es), nth(4n, es), subM, null, null);
    const bchg = nth(5n, r);
    const edits1 = (
      al_truthy(bchg)
        ? mapPut(edits, b, xaAirMkBlk(
          b,
          xaAirBlkName(blk),
          xaAirBlkParams(blk),
          nth(0n, r),
          xaAirBlkTerm(blk),
          xaAirBlkAttrs(blk)
        ))
        : edits
    );
    const ost = [nth(0n, es), nth(1n, es), nth(2n, es), nth(2n, r), nth(3n, r)];
    return xaAirR22Rpo(tail(rpo), blks, bi, predsM, idom, vt, nth(1n, r), hrefM, irefM, s61M, nb, mapPut(outM, b, ost), nth(4n, r), edits1, (al_truthy(chg) ? chg : bchg));
  }
}

/** Extract `(len-is N)` when facts list `fs` carries both `(kind i32-vec)` and `(len-is N)` (`N > 0`), else -1. */
// local
function xaAirR22FactsI32len(fs: unknown, hasK: unknown, n: bigint): bigint {
  if ((fs === null)) {
    if ((al_truthy(hasK) && (n > 0n))) {
      return n;
    } else {
      return -1n;
    }
  } else if ((pairp(head(fs)) &&
    al_equal(al_str(head(head(fs))), "kind") &&
    pairp(tail(head(fs))) &&
    al_equal(al_str(head(tail(head(fs)))), "i32-vec"))) {
    return xaAirR22FactsI32len(tail(fs), true, n);
  } else if ((pairp(head(fs)) &&
    al_equal(al_str(head(head(fs))), "len-is") &&
    pairp(tail(head(fs))) &&
    al_truthy(xaAirS3FixnumP(head(tail(head(fs))))) &&
    (head(tail(head(fs))) > 0n))) {
    return xaAirR22FactsI32len(tail(fs), hasK, head(tail(head(fs))));
  } else {
    return xaAirR22FactsI32len(tail(fs), hasK, n);
  }
}

/** Find `(kind i32-vec) (len-is N)` in parameter list `ps` for `base`, else -1. */
// local
function xaAirR22ParamI32len(ps: unknown, base: string): bigint {
  if ((ps === null)) {
    return -1n;
  } else if (al_equal(xaAirVParamName(head(ps)), base)) {
    return xaAirR22FactsI32len(xaAirVParamFacts(head(ps)), null, -1n);
  } else {
    return xaAirR22ParamI32len(tail(ps), base);
  }
}

/** Proven `i32-vec` length of `base` dominating block `b1`, or -1. */
// local
function xaAirR22I32vLen(fn: unknown, blks: readonly unknown[], base: string, b1: bigint, vt: unknown, defM: unknown, idom: unknown, nb: bigint): bigint {
  const pl = xaAirR22ParamI32len(xaAirFnParams(fn), base);
  if ((pl > 0n)) {
    return pl;
  } else {
    const ve = (vt.get(base) ?? null);
    const db = ((ve === null) ? -1n : nth(3n, ve));
    if (((!numberp(db)) || (db < 0n) || (!((db === b1) || al_truthy(xaAirR1DomP(db, b1, idom, nb)))))) {
      return -1n;
    } else {
      const bpl = xaAirR22ParamI32len(xaAirBlkParams(al_vec_ref(blks, db)), base);
      if ((bpl > 0n)) {
        return bpl;
      } else {
        const ins = (defM.get(base) ?? null);
        if ((ins === null)) {
          return -1n;
        } else {
          return xaAirR22FactsI32len(xaAirInstFacts(ins), null, -1n);
        }
      }
    }
  }
}

/** True when instruction `ins` in `B2` is safe to speculate into `B1` (pure non-trapping ALU/cast or proven-in-bounds `i32-vec` load). */
// local
function xaAirR22ZaInstOkP(ins: unknown, fn: unknown, blks: readonly unknown[], b1: bigint, vt: unknown, defM: unknown, idom: unknown, nb: bigint, rm: unknown): boolean {
  const op = al_str(xaAirInstOp(ins));
  const as = xaAirInstArgs(ins);
  if (((!(xaAirInstAttrs(ins) === null)) || (!(xaAirInstFacts(ins) === null)))) {
    return null;
  } else if ((al_equal(op, "l.sext") ||
    al_equal(op, "l.zext") ||
    al_equal(op, "l.trunc") ||
    al_equal(op, "l.add") ||
    al_equal(op, "l.sub") ||
    al_equal(op, "l.and") ||
    al_equal(op, "l.or") ||
    al_equal(op, "l.xor") ||
    al_equal(op, "l.shl") ||
    al_equal(op, "l.sar") ||
    al_equal(op, "l.shr") ||
    al_equal(op, "l.eq") ||
    al_equal(op, "l.ne"))) {
    return true;
  } else if ((al_equal(op, "l.load") &&
    (xaListLen(as) === 3n) &&
    al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
    al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i32") &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
    al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i")) &&
    al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(2n, as)))))) {
    const disp = xaAirVOpArg1(nth(2n, as));
    const blen = xaAirR22I32vLen(fn, blks, xaAirVOpArg1(nth(1n, as)), b1, vt, defM, idom, nb);
    return (
      al_bool((blen > 0n)) &&
      (
        al_bool((blen <= 268435455n)) &&
        (
          al_bool((disp >= 11n)) &&
          (
            al_bool(((al_wrap((disp - 11n)) & 3n) === 0n)) &&
            al_bool(((al_wrap((disp - 11n)) >> 2n) < blen))
          )
        )
      )
    );
  } else if ((al_equal(op, "l.loadx") &&
    (xaListLen(as) === 5n) &&
    al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
    al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i32") &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
    al_eq(xaAirVOpTag(nth(2n, as)), sym("var")) &&
    al_eq(xaAirVOpTag(nth(3n, as)), sym("imm-i")) &&
    al_equal(xaAirVOpArg1(nth(3n, as)), 4n) &&
    al_eq(xaAirVOpTag(nth(4n, as)), sym("imm-i")) &&
    al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(4n, as)))))) {
    const disp = xaAirVOpArg1(nth(4n, as));
    const blen = xaAirR22I32vLen(fn, blks, xaAirVOpArg1(nth(1n, as)), b1, vt, defM, idom, nb);
    const irg = (rm.get(xaAirVOpArg1(nth(2n, as))) ?? null);
    return (
      al_bool((blen > 0n)) &&
      (
        al_bool((blen <= 268435455n)) &&
        (
          al_bool((disp >= 11n)) &&
          (
            al_bool(((al_wrap((disp - 11n)) & 3n) === 0n)) &&
            (
              pairp(irg) &&
              (
                al_bool((head(irg) >= 0n)) &&
                (
                  al_bool((tail(irg) <= 268435455n)) &&
                  al_bool((al_wrap(((al_wrap((disp - 11n)) >> 2n) + tail(irg))) < blen))
                )
              )
            )
          )
        )
      )
    );
  } else {
    return null;
  }
}

/** Check all instructions `i..lim-1` in `iv` are safe to speculate into `b1`. */
// local
function xaAirR22ZaIvOkP(iv: readonly unknown[], i: bigint, lim: bigint, fn: unknown, blks: readonly unknown[], b1: bigint, vt: unknown, defM: unknown, idom: unknown, nb: bigint, rm: unknown): boolean {
  if ((i >= lim)) {
    return true;
  } else if ((!(al_truthy(xaAirR22ZaInstOkP(al_vec_ref(iv, i), fn, blks, b1, vt, defM, idom, nb, rm))))) {
    return null;
  } else {
    return xaAirR22ZaIvOkP(iv, al_wrap((i + 1n)), lim, fn, blks, b1, vt, defM, idom, nb, rm);
  }
}

/** Extract `v` when `ins` is plain `(= (cnm b1) (l.eq v (i 0)))` with `v` an `i64` var, else `""`. */
// local
function xaAirR22ZaEq0Var(ins: unknown, cnm: string, vt: unknown): string {
  const ds = xaAirInstDsts(ins);
  const as = xaAirInstArgs(ins);
  if (((xaAirInstAttrs(ins) === null) &&
    (xaAirInstFacts(ins) === null) &&
    al_equal(al_str(xaAirInstOp(ins)), "l.eq") &&
    pairp(ds) &&
    (tail(ds) === null) &&
    al_equal(xaAirVDstName(head(ds)), cnm) &&
    al_equal(al_str(xaAirVDstType(head(ds))), "b1") &&
    (xaListLen(as) === 2n) &&
    al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
    al_equal(al_str(xaAirVOpType(nth(0n, as), vt)), "i64") &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
    al_equal(xaAirVOpArg1(nth(1n, as)), 0n))) {
    return xaAirVOpArg1(nth(0n, as));
  } else {
    return "";
  }
}

/**
 * Collect elements `i..lim-1` of `iv` onto `acc`, replacing `(l.sext (type i64) x_i32)` with `(l.zext (type i64) x_i32)`
 * in-place when its dest equals `ztarget` (and `ztarget` has single use, so x86-64 fuses directly into `op 42`/`135`!).
 */
// local
function xaAirR22ZaTakeZ(iv: readonly unknown[], i: bigint, lim: bigint, ztarget: string, vt: unknown, acc: unknown): unknown {
  if ((i >= lim)) {
    return acc;
  } else {
    const ins = al_vec_ref(iv, i);
    const ds = xaAirInstDsts(ins);
    const as = xaAirInstArgs(ins);
    const ni = (
      ((!(al_equal(ztarget, ""))) &&
        (xaAirInstAttrs(ins) === null) &&
        (xaAirInstFacts(ins) === null) &&
        al_equal(al_str(xaAirInstOp(ins)), "l.sext") &&
        pairp(ds) &&
        (tail(ds) === null) &&
        al_equal(xaAirVDstName(head(ds)), ztarget) &&
        (xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
        al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i64") &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
        al_equal(al_str(xaAirVOpType(nth(1n, as), vt)), "i32"))
        ? xaAirMkInst(ds, "l.zext", as, null, xaAirInstSrc(ins), null)
        : ins
    );
    return xaAirR22ZaTakeZ(iv, al_wrap((i + 1n)), lim, ztarget, vt, cons(ni, acc));
  }
}

/**
 * True when `b1` is itself a non-entry continuation of a short-circuit chain targeting `f-op`
 * (sole pred `p0` ends in `(br _ (blk b1) f-op)`), preserving the primary fast filter on `p0`.
 */
// local
function xaAirR22ZaChainedP(b1: bigint, blks: readonly unknown[], predsM: unknown, fOp: unknown): boolean {
  const ps1 = (predsM.get(b1) ?? null);
  if ((!(pairp(ps1) && (tail(ps1) === null)))) {
    return null;
  } else {
    const p0 = head(ps1);
    const tm0 = xaAirBlkTerm(al_vec_ref(blks, p0));
    const tas0 = ((tm0 === null) ? null : xaAirTermArgs(tm0));
    return (
      al_bool((!(tm0 === null))) &&
      (
        al_equal(al_str(xaAirTermOp(tm0)), "br") &&
        (al_bool((xaListLen(tas0) === 3n)) && al_equal(nth(2n, tas0), fOp))
      )
    );
  }
}

/**
 * RPO pass collapsing `(v1 == 0) && (v2 == 0)` -> `((v1 | v2) == 0)` across sole-pred pure/in-bounds `B1 -> B2`
 * when `B1` is already a chained arm (`A && B && C` -> `A && ((B | C) == 0)`), rewriting single-use `l.sext(i32)`
 * in-place to zero-extending `l.zext(i32)` so x86-64 emits 1-cycle zero-STLF `op 42`/`op 135`.
 */
// local
function xaAirR22ZaRpo(rpo: unknown, fn: unknown, blks: readonly unknown[], bi: unknown, predsM: unknown, idom: unknown, vt: unknown, defM: unknown, ucM: unknown, irefM: unknown, nb: bigint, rmEntry: unknown, outRmM: unknown, edits: unknown, merged: unknown, fid: bigint, chg: unknown): unknown {
  if ((rpo === null)) {
    return cons((al_truthy(chg) ? xaAirR2ApplyEdits(blks, 0n, nb, edits, null) : blks), chg);
  } else {
    const b1 = head(rpo);
    const blk1 = al_vec_ref(blks, b1);
    const iv1 = xaAirBlkInsts(blk1);
    const n1 = al_len(iv1);
    const rmIn = ((b1 === 0n) ? rmEntry : xaAirR20RfEdgeRm(b1, blks, bi, predsM, defM, vt, outRmM, idom));
    const rm0 = xaAirR18rfSeedParams(xaAirBlkParams(blk1), rmIn);
    const tm1 = xaAirBlkTerm(blk1);
    const tas1 = ((tm1 === null) ? null : xaAirTermArgs(tm1));
    const ok1 = (
      (!merged.has(b1))
        ? (
          (n1 >= 1n)
            ? (
              (!(tm1 === null))
                ? (
                  al_equal(al_str(xaAirTermOp(tm1)), "br")
                    ? (
                      (xaListLen(tas1) === 3n)
                        ? (
                          al_eq(xaAirVOpTag(nth(0n, tas1)), sym("var"))
                            ? (
                              al_eq(xaAirVOpTag(nth(1n, tas1)), sym("blk-ref"))
                                ? (
                                  (xaAirVOpArg2(nth(1n, tas1)) === null)
                                    ? (
                                      al_eq(xaAirVOpTag(nth(2n, tas1)), sym("blk-ref"))
                                        ? xaAirR22ZaChainedP(b1, blks, predsM, nth(2n, tas1))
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
    const c1nm = (al_truthy(ok1) ? xaAirVOpArg1(nth(0n, tas1)) : "");
    const v1nm = (
      (al_truthy(ok1) && al_equal((ucM.get(c1nm) ?? null), 1n))
        ? xaAirR22ZaEq0Var(al_vec_ref(iv1, al_wrap((n1 - 1n))), c1nm, vt)
        : ""
    );
    const b2 = ((!(al_equal(v1nm, ""))) ? (bi.get(al_str(xaAirVOpArg1(nth(1n, tas1)))) ?? null) : null);
    const ps2 = ((b2 === null) ? null : (predsM.get(b2) ?? null));
    const blk2 = (
      ((!(b2 === null)) &&
        (!(b2 === b1)) &&
        (!merged.has(b2)) &&
        pairp(ps2) &&
        (tail(ps2) === null) &&
        (head(ps2) === b1))
        ? al_vec_ref(blks, b2)
        : null
    );
    const b2nm = ((blk2 === null) ? "" : al_str(xaAirBlkName(blk2)));
    const iv2 = ((blk2 === null) ? null : xaAirBlkInsts(blk2));
    const n2 = ((iv2 === null) ? 0n : al_len(iv2));
    const tm2 = ((blk2 === null) ? null : xaAirBlkTerm(blk2));
    const tas2 = ((tm2 === null) ? null : xaAirTermArgs(tm2));
    const ok2 = (
      al_bool((!(blk2 === null))) &&
      (
        al_bool((xaAirBlkParams(blk2) === null)) &&
        (
          al_bool((!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk2), "handler"))))) &&
          (
            al_bool((!irefM.has(b2nm))) &&
            (
              al_bool((n2 >= 1n)) &&
              (
                al_bool((n2 <= 4n)) &&
                (
                  al_bool((!(tm2 === null))) &&
                  (
                    al_equal(al_str(xaAirTermOp(tm2)), "br") &&
                    (
                      al_bool((xaListLen(tas2) === 3n)) &&
                      (
                        al_eq(xaAirVOpTag(nth(0n, tas2)), sym("var")) &&
                        (
                          al_eq(xaAirVOpTag(nth(1n, tas2)), sym("blk-ref")) &&
                          (
                            al_equal(nth(2n, tas2), nth(2n, tas1)) &&
                            al_bool((!(al_equal(al_str(xaAirVOpArg1(nth(1n, tas2))), b2nm))))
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
    const c2nm = (al_truthy(ok2) ? xaAirVOpArg1(nth(0n, tas2)) : "");
    const v2nm = (
      (al_truthy(ok2) && al_equal((ucM.get(c2nm) ?? null), 1n))
        ? xaAirR22ZaEq0Var(al_vec_ref(iv2, al_wrap((n2 - 1n))), c2nm, vt)
        : ""
    );
    const fire = (
      (!(al_equal(v2nm, "")))
        ? xaAirR22ZaIvOkP(iv2, 0n, al_wrap((n2 - 1n)), fn, blks, b1, vt, defM, idom, nb, rm0)
        : null
    );
    if ((!al_truthy(fire))) {
      return xaAirR22ZaRpo(tail(rpo), fn, blks, bi, predsM, idom, vt, defM, ucM, irefM, nb, rmEntry, mapPut(outRmM, b1, rm0), edits, merged, fid, chg);
    } else {
      const src2 = xaAirInstSrc(al_vec_ref(iv2, al_wrap((n2 - 1n))));
      const z1 = (al_equal((ucM.get(v1nm) ?? null), 1n) ? v1nm : "");
      const z2 = (al_equal((ucM.get(v2nm) ?? null), 1n) ? v2nm : "");
      const p1 = xaAirR22ZaTakeZ(iv1, 0n, al_wrap((n1 - 1n)), z1, vt, null);
      const p2 = xaAirR22ZaTakeZ(iv2, 0n, al_wrap((n2 - 1n)), z2, vt, p1);
      const fr = xaAirOptFreshVar("_r22zo_", fid, vt);
      const ornm = head(fr);
      const fid1 = tail(fr);
      const iOr = xaAirMkInst([[ornm, "i64"]], "l.or", [[sym("var"), v1nm], [sym("var"), v2nm]], null, src2, null);
      const iEq = xaAirMkInst([[c2nm, "b1"]], "l.eq", [[sym("var"), ornm], [sym("imm-i"), 0n]], null, src2, null);
      const niv1 = xaAirListToVec(reverse(cons(iEq, cons(iOr, p2))));
      const nb1 = xaAirMkBlk(b1, xaAirBlkName(blk1), xaAirBlkParams(blk1), niv1, tm2, xaAirBlkAttrs(blk1));
      return xaAirR22ZaRpo(tail(rpo), fn, blks, bi, predsM, idom, vt, defM, ucM, irefM, nb, rmEntry, mapPut(outRmM, b1, rm0), mapPut(edits, b1, nb1), mapPut(mapPut(merged, b1, true), b2, true), fid1, true);
    }
  }
}

/**
 * General-purpose AIR-L branchless zero-and pass: collapses `(v1 == 0) && (v2 == 0)` -> `((v1 | v2) == 0)` when
 * `B2` contains only pure ALU/cast or proven-in-bounds `i32-vec` loads (up to `rem` rounds).
 */
// local
function xaAirR22ZaRounds(fn: unknown, rem: bigint): unknown {
  if (((rem <= 0n) || (!al_truthy(xaAirOptLoopEnabledP(fn))))) {
    return fn;
  } else {
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    const vt = xaAirFnValtbl(fn);
    const bi = xaAirFnBlkidx(fn);
    const pri = xaAirOptBlksPri(blks, bi);
    const predsM = nth(0n, pri);
    const rpo = nth(1n, pri);
    const idom = nth(2n, pri);
    if ((!(xaListLen(rpo) === nb))) {
      return fn;
    } else {
      const defM = nth(0n, xaAirR1ScanBlks(blks, 0n, nb, new Map(), new Map(), new Map(), new Map()));
      const ucM = xaAirOptCountUsesBlks(blks, 0n, nb, new Map());
      const irefM = xaAirR22IrefBlks(blks, 0n, nb, new Map());
      const rm0 = xaAirR18rfSeedParams(xaAirFnParams(fn), new Map());
      const r = xaAirR22ZaRpo(rpo, fn, blks, bi, predsM, idom, vt, defM, ucM, irefM, nb, rm0, new Map(), new Map(), new Map(), 0n, null);
      if ((!al_truthy(tail(r)))) {
        return fn;
      } else {
        return xaAirR22ZaRounds(xaAirOptLCfgDce(xaAirOptLFnCore(xaAirOptRebuildFn(fn, head(r)))), al_wrap((rem - 1n)));
      }
    }
  }
}

/**
 * General-purpose AIR-L R22 pass: dominated `l.eq`/`l.ne` folding, `(l.sub x C) == 0 -> x == C`,
 * 61-bit all-`sar-3` loop-param unbox, alias-free self-store DSE / forwarding, and branchless zero-and collapse.
 */
export function xaAirOptR22Fn(fn: unknown): unknown {
  const f1 = (
    (!al_truthy(xaAirOptLoopEnabledP(fn)))
      ? fn
      : (() => {
        const blks = xaAirFnBlocks(fn);
        const nb = al_len(blks);
        const vt = xaAirFnValtbl(fn);
        const bi = xaAirFnBlkidx(fn);
        const pri = xaAirOptBlksPri(blks, bi);
        const predsM = nth(0n, pri);
        const rpo = nth(1n, pri);
        const idom = nth(2n, pri);
        if ((!(xaListLen(rpo) === nb))) {
          return fn;
        } else {
          const defM = nth(0n, xaAirR1ScanBlks(blks, 0n, nb, new Map(), new Map(), new Map(), new Map()));
          const hrefM = xaAirR18HrefBlks(blks, 0n, nb, new Map());
          const irefM = xaAirR22IrefBlks(blks, 0n, nb, new Map());
          const s610 = xaAirR22S61Blks(blks, 0n, nb, vt, xaAirR22SeedS61Ps(xaAirFnParams(fn), new Map()));
          const s61M = xaAirR22S61Params(blks, 0n, nb, irefM, s610);
          const r = xaAirR22Rpo(rpo, blks, bi, predsM, idom, vt, defM, hrefM, irefM, s61M, nb, new Map(), new Map(), new Map(), null);
          if ((!(al_truthy(nth(2n, r))))) {
            return fn;
          } else {
            const b1 = (
              (al_len(nth(1n, r)) === 0n)
                ? nth(0n, r)
                : xaAirOptApplySubstBlks(nth(0n, r), 0n, nb, nth(1n, r), null)
            );
            const nf = xaAirOptRebuildFn(fn, b1);
            return xaAirOptLCfgDce(xaAirOptLFnCore(nf));
          }
        }
      })()
  );
  return xaAirR22ZaRounds(f1, 2n);
}

