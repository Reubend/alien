// [Alien pure view (ts) | 83 fns, 0 structs | 0 effectful]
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

/** AIR-L verifier helper for `v.pack` / `v.packh` (hosted in `xa_air_opt_r7` to keep `xa_air_verify` under 3000 LOC). */
export function xaAirVCheckPack(opstr: string, ndsts: bigint, d0ty: unknown, args: unknown, valtbl: unknown, fnName: unknown, blkName: unknown, src: unknown, errs: unknown): unknown {
  const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
  const mty = (al_truthy(hasTy) ? xaAirVOpArg1(head(args)) : null);
  const a0 = ((al_truthy(hasTy) && (xaListLen(args) === 3n)) ? nth(1n, args) : null);
  const a1 = ((al_truthy(hasTy) && (xaListLen(args) === 3n)) ? nth(2n, args) : null);
  const t0 = ((a0 === null) ? null : xaAirVOpType(a0, valtbl));
  const t1 = ((a1 === null) ? null : xaAirVOpType(a1, valtbl));
  const e1 = (
    ((ndsts === 1n) &&
      al_truthy(hasTy) &&
      al_truthy(xaAirVVecTypeP(d0ty)) &&
      al_equal(al_str(nth(1n, d0ty)), "f64") &&
      (al_equal(nth(2n, d0ty), 2n) || (al_equal(opstr, "v.pack") && al_equal(nth(2n, d0ty), 4n))) &&
      al_truthy(xaAirTypeEqP(d0ty, mty)))
      ? errs
      : xaAirVPushErr(errs, fnName, blkName, src, (opstr + " must produce (vec f64 2|4) matching imm-type"))
  );
  const v2ty = [sym("vec"), "f64", 2n];
  const okLanes = (al_equal(opstr, "v.packh") ? (
    (!(t0 === null))
      ? ((!(t1 === null)) ? (al_truthy(xaAirTypeEqP(t0, v2ty)) ? xaAirTypeEqP(t1, v2ty) : null) : null)
      : null
  ) : ((al_truthy(xaAirVVecTypeP(d0ty)) && al_equal(nth(2n, d0ty), 4n)) ? (
    (!(t0 === null))
      ? ((!(t1 === null)) ? (al_truthy(xaAirTypeEqP(t0, v2ty)) ? xaAirTypeEqP(t1, v2ty) : null) : null)
      : null
  ) : (
    (!(t0 === null))
      ? (
        (!(t1 === null))
          ? (
            (al_equal(al_str(t0), "f64") && al_equal(al_str(t1), "f64"))
              ? true
              : (al_truthy(xaAirTypeEqP(t0, v2ty)) ? xaAirTypeEqP(t1, v2ty) : null)
          )
          : null
      )
      : null
  )));
  if (al_truthy(okLanes)) {
    return e1;
  } else {
    return xaAirVPushErr(e1, fnName, blkName, src, (opstr + " operand type mismatch"));
  }
}

/** True when `vnm:i64` is directly defined by `(= (vnm i64) (l.sext (type i64) x:i32))` in `blocks`. */
// local
function xaAirR16fwSext32P(vnm: string, valtbl: unknown, blocks: readonly unknown[]): boolean {
  const se = (valtbl.get(vnm) ?? null);
  const sb = ((se === null) ? -1n : nth(3n, se));
  const si = ((se === null) ? -1n : nth(4n, se));
  return (
    numberp(sb)
      ? (
        (sb >= 0n)
          ? (
            numberp(si)
              ? (
                (si >= 0n)
                  ? (() => {
                    const sins = al_vec_ref(xaAirBlkInsts(al_vec_ref(blocks, sb)), si);
                    const sas = xaAirInstArgs(sins);
                    return (
                      al_equal(xaAirOptLicmOpstr(xaAirInstOp(sins)), "l.sext") &&
                      (
                        al_bool((xaListLen(sas) === 2n)) &&
                        (
                          al_eq(xaAirVOpTag(nth(0n, sas)), sym("imm-type")) &&
                          (
                            al_equal(al_str(xaAirVOpArg1(nth(0n, sas))), "i64") &&
                            (
                              al_eq(xaAirVOpTag(nth(1n, sas)), sym("var")) &&
                              al_equal(al_str(xaAirVOpType(nth(1n, sas), valtbl)), "i32")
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
  );
}

// local
function xaAirR16fwOpI32P(op: unknown, valtbl: unknown, blocks: readonly unknown[]): boolean {
  const tg = xaAirVOpTag(op);
  if (al_eq(tg, sym("var"))) {
    return xaAirR16fwSext32P(xaAirVOpArg1(op), valtbl, blocks);
  } else if ((al_eq(tg, sym("imm-i")) && al_truthy(xaAirS3FixnumP(xaAirVOpArg1(op))))) {
    return (al_bool((xaAirVOpArg1(op) >= -2147483648n)) && al_bool((xaAirVOpArg1(op) <= 2147483647n)));
  } else {
    return null;
  }
}

// local
function xaAirR16fwPidx(ps: unknown, nm: string, i: bigint): bigint {
  if ((ps === null)) {
    return -1n;
  } else if (al_equal(xaAirVParamName(head(ps)), nm)) {
    return i;
  } else {
    return xaAirR16fwPidx(tail(ps), nm, al_wrap((i + 1n)));
  }
}

// local
function xaAirR16fwOpsOk(ops: unknown, bnm: string, pidx: bigint, valtbl: unknown, blocks: readonly unknown[], cnt: bigint): bigint {
  if ((ops === null)) {
    return cnt;
  } else {
    const a = head(ops);
    const tg = xaAirVOpTag(a);
    if ((al_eq(tg, sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(a)), bnm))) {
      const as = xaAirVOpArg2(a);
      if (((pidx < xaListLen(as)) && al_truthy(xaAirR16fwOpI32P(nth(pidx, as), valtbl, blocks)))) {
        return xaAirR16fwOpsOk(tail(ops), bnm, pidx, valtbl, blocks, al_wrap((cnt + 1n)));
      } else {
        return -1n;
      }
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirR16fwOpsOk(cons(nth(2n, a), tail(ops)), bnm, pidx, valtbl, blocks, cnt);
    } else {
      return xaAirR16fwOpsOk(tail(ops), bnm, pidx, valtbl, blocks, cnt);
    }
  }
}

// local
function xaAirR16fwEdgesOk(blocks: readonly unknown[], b: bigint, nb: bigint, bnm: string, pidx: bigint, valtbl: unknown, cnt: bigint): bigint {
  if ((b >= nb)) {
    return cnt;
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blocks, b));
    if ((tm === null)) {
      return xaAirR16fwEdgesOk(blocks, al_wrap((b + 1n)), nb, bnm, pidx, valtbl, cnt);
    } else {
      const c1 = xaAirR16fwOpsOk(xaAirTermArgs(tm), bnm, pidx, valtbl, blocks, cnt);
      if ((c1 < 0n)) {
        return -1n;
      } else {
        return xaAirR16fwEdgesOk(blocks, al_wrap((b + 1n)), nb, bnm, pidx, valtbl, c1);
      }
    }
  }
}

/**
 * True when `vnm:i64` is a non-entry, non-handler, non-inst-target block param whose EVERY incoming edge
 * passes a direct `sext32` var or `i32`-range immediate (`[-2^31, 2^31-1]`, zero cyclic self-refs).
 */
// local
function xaAirR16fwBpI32P(vnm: string, valtbl: unknown, blocks: readonly unknown[]): boolean {
  const se = (valtbl.get(vnm) ?? null);
  const sb = ((se === null) ? -1n : nth(3n, se));
  const si = ((se === null) ? -1n : nth(4n, se));
  const nb = al_len(blocks);
  if ((!(numberp(sb) && (sb > 0n) && (sb < nb) && ((!numberp(si)) || (si < 0n))))) {
    return null;
  } else {
    const blk = al_vec_ref(blocks, sb);
    const bnm = al_str(xaAirBlkName(blk));
    const ps = xaAirBlkParams(blk);
    const pidx = xaAirR16fwPidx(ps, vnm, 0n);
    return (
      al_bool((pidx >= 0n)) &&
      (
        al_equal(al_str(xaAirVParamType(nth(pidx, ps))), "i64") &&
        (
          al_bool((!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler"))))) &&
          (
            al_bool((!((xaAirDbpInstTgtsBlks(blocks, 0n, nb, new Map())).has(bnm)))) &&
            al_bool((xaAirR16fwEdgesOk(blocks, 0n, nb, bnm, pidx, valtbl, 0n) >= 1n))
          )
        )
      )
    );
  }
}

/** True when `w-nm` (operand of `l.fix.word`) is `(= (w-nm i64) (l.shl sx (i 3)))` where `sx:i64` is provably in `[-2^31, 2^31-1]`. */
export function xaAirOptR16FixwordI32P(wNm: string, valtbl: unknown, blocks: readonly unknown[]): boolean {
  const we = (valtbl.get(wNm) ?? null);
  const wb = ((we === null) ? -1n : nth(3n, we));
  const wi = ((we === null) ? -1n : nth(4n, we));
  return (
    numberp(wb)
      ? (
        (wb >= 0n)
          ? (
            numberp(wi)
              ? (
                (wi >= 0n)
                  ? (() => {
                    const wins = al_vec_ref(xaAirBlkInsts(al_vec_ref(blocks, wb)), wi);
                    const wds = xaAirInstDsts(wins);
                    const was = xaAirInstArgs(wins);
                    return (
                      al_equal(xaAirOptLicmOpstr(xaAirInstOp(wins)), "l.shl")
                        ? (
                          pairp(wds)
                            ? (
                              (tail(wds) === null)
                                ? (
                                  al_equal(al_str(xaAirVDstType(head(wds))), "i64")
                                    ? (
                                      (xaListLen(was) === 2n)
                                        ? (
                                          al_eq(xaAirVOpTag(nth(0n, was)), sym("var"))
                                            ? (
                                              al_eq(xaAirVOpTag(nth(1n, was)), sym("imm-i"))
                                                ? (
                                                  al_equal(xaAirVOpArg1(nth(1n, was)), 3n)
                                                    ? (() => {
                                                      const sx = xaAirVOpArg1(nth(0n, was));
                                                      return al_or(xaAirR16fwSext32P(sx, valtbl, blocks), () => xaAirR16fwBpI32P(sx, valtbl, blocks));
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
      )
      : null
  );
}

/** True when `ins` is `(l.fix.word w)` with explicit `(attr tag0 t)` (proves low 3 bits == 0, i.e., `"fix"`). */
export function xaAirOptR16FixwordTag0P(ins: unknown): boolean {
  return (
    al_equal(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.fix.word")
      ? xaAirR5ubTag0TrueP(xaAirInstAttrs(ins))
      : null
  );
}

// local
function xaAirR16ilSmallCands(fns: unknown, ptwM: unknown, badM: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return acc;
  } else {
    const fn = head(fns);
    const nm = xaAirFnName(fn);
    const at = xaAirFnAttrs(fn);
    const blocks = xaAirFnBlocks(fn);
    const nb = al_len(blocks);
    const ok0 = (
      ptwM.has(nm)
        ? (
          (!badM.has(nm))
            ? (
              al_truthy(xaAirOptLicmTagP(at, "loop-opt"))
                ? (
                  al_bool((!(al_truthy(xaAirVHasAttrP(at, "opt-size"))))) &&
                  (
                    al_bool((!(al_truthy(xaAirVHasAttrP(at, "wproof-body"))))) &&
                    (
                      al_bool((!(al_truthy(xaAirVHasAttrP(at, "acr-preempt"))))) &&
                      (
                        al_bool((!(al_truthy(xaAirVHasAttrP(at, "ffi-export"))))) &&
                        (
                          al_bool((!al_truthy(xaAirOptHInlineFnForbiddenAttrP(fn)))) &&
                          (
                            al_bool((xaListLen(xaAirFnRets(fn)) === 1n)) &&
                            (
                              al_bool((nb >= 1n)) &&
                              (
                                al_bool((nb <= 24n)) &&
                                al_bool((xaListLen(xaAirBlkParams(al_vec_ref(blocks, 0n))) === xaListLen(xaAirFnParams(fn))))
                              )
                            )
                          )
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
    );
    const ni = (
      al_truthy(ok0)
        ? xaAirR3ipBlksOk(blocks, 0n, nb, xaAirFnValtbl(fn), xaAirFnBlkidx(fn), 0n)
        : -1n
    );
    return xaAirR16ilSmallCands(tail(fns), ptwM, badM, (((ni >= 0n) && (ni <= 80n)) ? mapPut(acc, nm, cons(fn, ni)) : acc));
  }
}

// local
function xaAirR16ilLoop(fn: unknown, cands: unknown, rem: bigint, budget: bigint): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const ceff = (() => {
    const v = xaAirFnEffects(fn);
    if (numberp(v)) {
      return v;
    } else {
      return 0n;
    }
  })();
  if (((rem <= 0n) || (budget <= 0n) || (nb > 2400n))) {
    return fn;
  } else {
    const hit = xaAirOptLlFindSiteEx(
      0n,
      nb,
      xaAirFnName(fn),
      xaAirFnRets(fn),
      ceff,
      blocks,
      xaAirFnValtbl(fn),
      cands,
      budget,
      2600n,
      null
    );
    if ((hit === null)) {
      return fn;
    } else {
      return xaAirR16ilLoop(xaAirOptLlApplyPub(fn, hit), cands, al_wrap((rem - 1n)), al_wrap((budget - nth(4n, hit))));
    }
  }
}

// local
function xaAirR16ilMap(fns: unknown, ptwM: unknown, cands: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    const fn = head(fns);
    const nm = xaAirFnName(fn);
    const at = xaAirFnAttrs(fn);
    const blocks = xaAirFnBlocks(fn);
    const ok = (
      ptwM.has(nm)
        ? (
          al_truthy(xaAirOptLicmTagP(at, "loop-opt"))
            ? (
              al_bool((!(al_truthy(xaAirVHasAttrP(at, "opt-size"))))) &&
              (
                al_bool((!(al_truthy(xaAirVHasAttrP(at, "wproof-body"))))) &&
                (
                  al_bool((!(al_truthy(xaAirVHasAttrP(at, "acr-preempt"))))) &&
                  (
                    al_bool((!(al_truthy(xaAirVHasAttrP(at, "pure"))))) &&
                    (
                      al_bool((!(al_truthy(xaAirVHasAttrP(at, "noalloc"))))) &&
                      (
                        al_bool((!(al_truthy(xaAirVHasAttrP(at, "total"))))) &&
                        al_bool((!(al_truthy(xaAirOptHasHandlerP(blocks, 0n, al_len(blocks))))))
                      )
                    )
                  )
                )
              )
            )
            : null
        )
        : null
    );
    const f1 = (al_truthy(ok) ? xaAirR16ilLoop(fn, cands, 24n, 1600n) : fn);
    const f2 = (al_eq(f1, fn) ? fn : xaAirOptLCfgDce(xaAirOptR5StrideBceFn(xaAirOptR6VecLenOptFn(f1))));
    return xaAirR16ilMap(tail(fns), ptwM, cands, cons(f2, acc));
  }
}

export function xaAirOptR16InlLeafPwfFns(fns: unknown, ptwM: unknown): unknown {
  if ((al_len(ptwM) === 0n)) {
    return fns;
  } else {
    const bad0 = tail(xaAirR3lpScanCFns(fns, new Map(), new Map()));
    const cands = xaAirR16ilSmallCands(fns, ptwM, bad0, new Map());
    if ((al_len(cands) === 0n)) {
      return fns;
    } else {
      return xaAirR16ilMap(fns, ptwM, cands, null);
    }
  }
}

// local
function xaAirR16dsPureOrLoadP(ins: unknown): boolean {
  return (
    (xaAirInstFacts(ins) === null)
      ? (
        (xaAirInstAttrs(ins) === null)
          ? (() => {
            const op = al_str(xaAirInstOp(ins));
            return (
              al_equal(op, "l.fadd") ||
              (
                al_equal(op, "l.fsub") ||
                (
                  al_equal(op, "l.fmul") ||
                  (
                    al_equal(op, "l.fdiv") ||
                    (
                      al_equal(op, "l.fsqrt") ||
                      (
                        al_equal(op, "l.fneg") ||
                        (
                          al_equal(op, "l.fabs") ||
                          (
                            al_equal(op, "l.bitcast") ||
                            (
                              al_equal(op, "l.load") ||
                              (
                                al_equal(op, "v.load") ||
                                (
                                  al_equal(op, "v.add") ||
                                  (
                                    al_equal(op, "v.sub") ||
                                    (
                                      al_equal(op, "v.mul") ||
                                      (
                                        al_equal(op, "v.div") ||
                                        (
                                          al_equal(op, "v.sqrt") ||
                                          (
                                            al_equal(op, "v.broadcast") ||
                                            (
                                              al_equal(op, "v.pack") ||
                                              (
                                                al_equal(op, "v.packh") ||
                                                (
                                                  al_equal(op, "v.extract") ||
                                                  (
                                                    al_equal(op, "l.add") ||
                                                    (
                                                      al_equal(op, "l.sub") ||
                                                      (
                                                        al_equal(op, "l.mul") ||
                                                        (
                                                          al_equal(op, "l.sext") ||
                                                          (al_equal(op, "l.zext") || (al_equal(op, "l.trunc") || al_equal(op, "h.const")))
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
                  )
                )
              )
            );
          })()
          : null
      )
      : null
  );
}

// local
function xaAirR16dsNostoreRangeP(iv: readonly unknown[], lo: bigint, hi: bigint): boolean {
  if ((lo > hi)) {
    return true;
  } else if ((!(al_truthy(xaAirR16dsPureOrLoadP(al_vec_ref(iv, lo)))))) {
    return null;
  } else {
    return xaAirR16dsNostoreRangeP(iv, al_wrap((lo + 1n)), hi);
  }
}

/**
 * Recursively collect all SSA `var` names referenced anywhere in operand list `as`, descending into
 * composite CFG edge operands (`blk-ref` argument lists and `sw-arm` target refs) so `ext-m` never misses
 * a variable passed to a successor block parameter on `jump`, `br`, or `switch`!
 */
// local
function xaAirR16dsVarArgs(as: unknown, acc: unknown): unknown {
  if ((as === null)) {
    return acc;
  } else {
    const a = head(as);
    const tg = xaAirVOpTag(a);
    if (al_eq(tg, sym("var"))) {
      return xaAirR16dsVarArgs(tail(as), cons(xaAirVOpArg1(a), acc));
    } else if (al_eq(tg, sym("blk-ref"))) {
      return xaAirR16dsVarArgs(xaAppendFast(xaAirVOpArg2(a), tail(as)), acc);
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirR16dsVarArgs(cons(nth(2n, a), tail(as)), acc);
    } else {
      return xaAirR16dsVarArgs(tail(as), acc);
    }
  }
}

// local
function xaAirR16dsAddUses(vs: unknown, idx: bigint, um: unknown): unknown {
  if ((vs === null)) {
    return um;
  } else {
    const v = head(vs);
    const cur = (um.get(v) ?? null);
    return xaAirR16dsAddUses(tail(vs), idx, mapPut(um, v, cons(idx, cur)));
  }
}

// local
function xaAirR16dsAddSet(vs: unknown, sm: unknown): unknown {
  if ((vs === null)) {
    return sm;
  } else {
    return xaAirR16dsAddSet(tail(vs), mapPut(sm, head(vs), true));
  }
}

// local
function xaAirR16dsExtBlk(iv: readonly unknown[], i: bigint, n: bigint, sm: unknown): unknown {
  if ((i >= n)) {
    return sm;
  } else {
    return xaAirR16dsExtBlk(iv, al_wrap((i + 1n)), n, xaAirR16dsAddSet(xaAirR16dsVarArgs(xaAirInstArgs(al_vec_ref(iv, i)), null), sm));
  }
}

// local
function xaAirR16dsExtUses(blks: readonly unknown[], k: bigint, nb: bigint, skip: bigint, sm: unknown): unknown {
  if ((k >= nb)) {
    return sm;
  } else {
    const blk = al_vec_ref(blks, k);
    const tm = xaAirBlkTerm(blk);
    const s1 = ((tm === null) ? sm : xaAirR16dsAddSet(xaAirR16dsVarArgs(xaAirTermArgs(tm), null), sm));
    const s2 = (
      (k === skip)
        ? s1
        : (() => {
          const iv = xaAirBlkInsts(blk);
          return xaAirR16dsExtBlk(iv, 0n, al_len(iv), s1);
        })()
    );
    return xaAirR16dsExtUses(blks, al_wrap((k + 1n)), nb, skip, s2);
  }
}

// local
function xaAirR16dsScanBlk(iv: readonly unknown[], i: bigint, n: bigint, dm: unknown, um: unknown, nsq: bigint, ndv: bigint): unknown {
  if ((i >= n)) {
    return [dm, um, nsq, ndv];
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const ds = xaAirInstDsts(ins);
    const dm1 = ((pairp(ds) && (tail(ds) === null)) ? mapPut(dm, xaAirVDstName(head(ds)), i) : dm);
    const um1 = xaAirR16dsAddUses(xaAirR16dsVarArgs(xaAirInstArgs(ins), null), i, um);
    return xaAirR16dsScanBlk(iv, al_wrap((i + 1n)), n, dm1, um1, (al_equal(op, "l.fsqrt") ? al_wrap((nsq + 1n)) : nsq), (al_equal(op, "l.fdiv") ? al_wrap((ndv + 1n)) : ndv));
  }
}

// local
function xaAirR16dsF64DstNm(ins: unknown): unknown {
  const ds = xaAirInstDsts(ins);
  if ((pairp(ds) &&
    (tail(ds) === null) &&
    al_equal(al_str(xaAirVDstType(head(ds))), "f64") &&
    (xaAirInstFacts(ins) === null) &&
    (xaAirInstAttrs(ins) === null))) {
    return xaAirVDstName(head(ds));
  } else {
    return null;
  }
}

// local
function xaAirR16dsF64VarNm(opnd: unknown, vt: unknown): unknown {
  if ((al_eq(xaAirVOpTag(opnd), sym("var")) && al_equal(al_str(xaAirVOpType(opnd, vt)), "f64"))) {
    return xaAirVOpArg1(opnd);
  } else {
    return null;
  }
}

/**
 * Backward intra-block slice `S` in `[lo..j-1]` needed to compute worklist `wl`; returns `nil` if it hits `<= lo`
 * (depends on lane 1 at `lo`), exceeds `24` insts, or hits any non-hoistable instruction.
 */
// local
function xaAirR16dsSlice(iv: readonly unknown[], lo: bigint, dm: unknown, wl: unknown, sl: unknown, cnt: bigint): unknown {
  if ((cnt > 24n)) {
    return null;
  } else if ((wl === null)) {
    return sl;
  } else {
    const v = head(wl);
    const d = (dm.get(v) ?? null);
    if ((d === null)) {
      return xaAirR16dsSlice(iv, lo, dm, tail(wl), sl, cnt);
    } else if ((d < lo)) {
      return xaAirR16dsSlice(iv, lo, dm, tail(wl), sl, cnt);
    } else if ((d === lo)) {
      return null;
    } else if (sl.has(d)) {
      return xaAirR16dsSlice(iv, lo, dm, tail(wl), sl, cnt);
    } else if ((!(al_truthy(xaAirR16dsPureOrLoadP(al_vec_ref(iv, d)))))) {
      return null;
    } else {
      return xaAirR16dsSlice(iv, lo, dm, xaAirR16dsVarArgs(xaAirInstArgs(al_vec_ref(iv, d)), tail(wl)), mapPut(sl, d, true), al_wrap((cnt + 1n)));
    }
  }
}

/** Return `(idx dst-nm)` if `v` has a single intra-block use (and zero external uses) matching `(l.fmul x v)` or `(l.fmul v x)`. */
// local
function xaAirR16dsMatchMul(iv: readonly unknown[], v: string, x: string, um: unknown, extM: unknown, vt: unknown): unknown {
  if (extM.has(v)) {
    return null;
  } else {
    const us = (um.get(v) ?? null);
    if ((!(pairp(us) && (tail(us) === null)))) {
      return null;
    } else {
      const k = head(us);
      const ins = al_vec_ref(iv, k);
      const dnm = xaAirR16dsF64DstNm(ins);
      const as = xaAirInstArgs(ins);
      if (((!(dnm === null)) && al_equal(al_str(xaAirInstOp(ins)), "l.fmul") && (xaListLen(as) === 2n))) {
        const a0 = xaAirR16dsF64VarNm(nth(0n, as), vt);
        const a1 = xaAirR16dsF64VarNm(nth(1n, as), vt);
        if (((al_equal(a0, x) && al_equal(a1, v)) || (al_equal(a0, v) && al_equal(a1, x)))) {
          return [k, dnm];
        } else {
          return null;
        }
      } else {
        return null;
      }
    }
  }
}

/** Return `(idx dst-nm num-nm)` if `v` has a single intra-block use (and zero external uses) matching `(l.fdiv num v)`. */
// local
function xaAirR16dsMatchDiv(iv: readonly unknown[], v: string, um: unknown, extM: unknown, vt: unknown): unknown {
  if (extM.has(v)) {
    return null;
  } else {
    const us = (um.get(v) ?? null);
    if ((!(pairp(us) && (tail(us) === null)))) {
      return null;
    } else {
      const k = head(us);
      const ins = al_vec_ref(iv, k);
      const dnm = xaAirR16dsF64DstNm(ins);
      const as = xaAirInstArgs(ins);
      if (((!(dnm === null)) && al_equal(al_str(xaAirInstOp(ins)), "l.fdiv") && (xaListLen(as) === 2n))) {
        const a0 = xaAirR16dsF64VarNm(nth(0n, as), vt);
        const a1 = xaAirR16dsF64VarNm(nth(1n, as), vt);
        if (((!(a0 === null)) && al_equal(a1, v))) {
          return [k, dnm, a0];
        } else {
          return null;
        }
      } else {
        return null;
      }
    }
  }
}

// local
function xaAirR16dsAvailP(v: string, i: bigint, dm: unknown, sl: unknown): unknown {
  const d = (dm.get(v) ?? null);
  return (al_bool((d === null)) || (al_bool((d < i)) || al_bool(sl.has(d))));
}

// local
function xaAirR16dsConstMemInfo(ins: unknown): unknown {
  const op = al_str(xaAirInstOp(ins));
  const as = xaAirInstArgs(ins);
  if (((al_equal(op, "l.store") || al_equal(op, "v.store")) &&
    (xaListLen(as) === 4n) &&
    (xaAirInstFacts(ins) === null) &&
    (xaAirInstAttrs(ins) === null) &&
    al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
    al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i")) &&
    al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(2n, as)))))) {
    const sz = xaAirR2mTySz(xaAirVOpArg1(nth(0n, as)));
    if ((sz > 0n)) {
      return [sym("st"), xaAirVOpArg1(nth(1n, as)), xaAirVOpArg1(nth(2n, as)), sz];
    } else {
      return null;
    }
  } else if (((al_equal(op, "l.load") || al_equal(op, "v.load")) &&
    (xaListLen(as) === 3n) &&
    (xaAirInstFacts(ins) === null) &&
    (xaAirInstAttrs(ins) === null) &&
    al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
    al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i")) &&
    al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(2n, as)))))) {
    const sz = xaAirR2mTySz(xaAirVOpArg1(nth(0n, as)));
    if ((sz > 0n)) {
      return [sym("ld"), xaAirVOpArg1(nth(1n, as)), xaAirVOpArg1(nth(2n, as)), sz];
    } else {
      return null;
    }
  } else {
    return null;
  }
}

// local
function xaAirR16dsScanRangeStores(iv: readonly unknown[], lo: bigint, hi: bigint, acc: unknown): unknown {
  if ((lo > hi)) {
    return cons(true, acc);
  } else {
    const ins = al_vec_ref(iv, lo);
    if (al_truthy(xaAirR16dsPureOrLoadP(ins))) {
      return xaAirR16dsScanRangeStores(iv, al_wrap((lo + 1n)), hi, acc);
    } else {
      const mi = xaAirR16dsConstMemInfo(ins);
      if ((pairp(mi) && al_eq(head(mi), sym("st")))) {
        return xaAirR16dsScanRangeStores(iv, al_wrap((lo + 1n)), hi, cons(mi, acc));
      } else {
        return cons(null, null);
      }
    }
  }
}

/**
 * Overflow-safe byte-interval disjointness: bounds offsets to `[0, 2^59]` (`<= 576460752303423488`)
 * and sizes to `(0, 64]` so `(fx+ off sz)` can never overflow Stage-0 fixnums (`[-2^60, 2^60-1]`).
 */
// local
function xaAirR16dsLdDisjointStsP(ldMi: unknown, sts: unknown): unknown {
  if ((sts === null)) {
    return true;
  } else {
    const st = head(sts);
    const lb = nth(1n, ldMi);
    const lo = nth(2n, ldMi);
    const ls = nth(3n, ldMi);
    const sb = nth(1n, st);
    const so = nth(2n, st);
    const ss = nth(3n, st);
    if ((al_equal(lb, sb) &&
      (lo >= 0n) &&
      (lo <= 576460752303423488n) &&
      (ls > 0n) &&
      (ls <= 64n) &&
      (so >= 0n) &&
      (so <= 576460752303423488n) &&
      (ss > 0n) &&
      (ss <= 64n) &&
      ((al_wrap((lo + ls)) <= so) || (al_wrap((so + ss)) <= lo)))) {
      return xaAirR16dsLdDisjointStsP(ldMi, tail(sts));
    } else {
      return null;
    }
  }
}

// local
function xaAirR16dsSliceMemOkP(iv: readonly unknown[], ks: unknown, sts: unknown): unknown {
  if ((ks === null)) {
    return true;
  } else {
    const ins = al_vec_ref(iv, head(ks));
    const op = al_str(xaAirInstOp(ins));
    if ((al_equal(op, "l.load") || al_equal(op, "v.load"))) {
      const mi = xaAirR16dsConstMemInfo(ins);
      if ((pairp(mi) && al_eq(head(mi), sym("ld")) && al_truthy(xaAirR16dsLdDisjointStsP(mi, sts)))) {
        return xaAirR16dsSliceMemOkP(iv, tail(ks), sts);
      } else {
        return null;
      }
    } else {
      return xaAirR16dsSliceMemOkP(iv, tail(ks), sts);
    }
  }
}

// local
function xaAirR16dsUsesInSetP(us: unknown, sl: unknown, j: bigint): boolean {
  if ((us === null)) {
    return true;
  } else {
    const u = head(us);
    if (((u === j) || sl.has(u))) {
      return xaAirR16dsUsesInSetP(tail(us), sl, j);
    } else {
      return null;
    }
  }
}

// local
function xaAirR16dsTrySqrtPair(iv: readonly unknown[], i: bigint, j: bigint, dm: unknown, um: unknown, extM: unknown, vt: unknown): unknown {
  const ins1 = al_vec_ref(iv, i);
  const ins2 = al_vec_ref(iv, j);
  const s1 = xaAirR16dsF64DstNm(ins1);
  const s2 = xaAirR16dsF64DstNm(ins2);
  const as1 = xaAirInstArgs(ins1);
  const as2 = xaAirInstArgs(ins2);
  const x1 = (((!(s1 === null)) && (xaListLen(as1) === 1n)) ? xaAirR16dsF64VarNm(head(as1), vt) : null);
  const x2 = (((!(s2 === null)) && (xaListLen(as2) === 1n)) ? xaAirR16dsF64VarNm(head(as2), vt) : null);
  const sr = (
    ((x1 === null) || (x2 === null))
      ? cons(null, null)
      : xaAirR16dsScanRangeStores(iv, al_wrap((i + 1n)), al_wrap((j - 1n)), null)
  );
  if ((!al_truthy(head(sr)))) {
    return null;
  } else {
    const sl = xaAirR16dsSlice(iv, i, dm, [x2], new Map(), 0n);
    if (((sl === null) ||
      (pairp(tail(sr)) && (!(al_truthy(xaAirR16dsSliceMemOkP(iv, mapKeys(sl), tail(sr)))))))) {
      return null;
    } else {
      const m1 = xaAirR16dsMatchMul(iv, s1, x1, um, extM, vt);
      const m2 = ((m1 === null) ? null : xaAirR16dsMatchMul(iv, s2, x2, um, extM, vt));
      const useMul = (
        (!(m1 === null))
          ? (
            (!(m2 === null))
              ? head(xaAirR16dsScanRangeStores(iv, al_wrap((i + 1n)), ((head(m1) > head(m2)) ? head(m1) : head(m2)), null))
              : null
          )
          : null
      );
      const d1 = (al_truthy(useMul) ? nth(1n, m1) : s1);
      const d2 = (al_truthy(useMul) ? nth(1n, m2) : s2);
      const dv1 = xaAirR16dsMatchDiv(iv, d1, um, extM, vt);
      const dv2 = ((dv1 === null) ? null : xaAirR16dsMatchDiv(iv, d2, um, extM, vt));
      const useDiv = (
        (!(dv1 === null))
          ? (
            (!(dv2 === null))
              ? (
                al_truthy(xaAirR16dsAvailP(nth(2n, dv1), i, dm, new Map()))
                  ? (
                    al_truthy(xaAirR16dsAvailP(nth(2n, dv2), i, dm, sl))
                      ? head(xaAirR16dsScanRangeStores(iv, al_wrap((i + 1n)), ((head(dv1) > head(dv2)) ? head(dv1) : head(dv2)), null))
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      );
      return [
        sym("sqrt"),
        i,
        j,
        sl,
        x1,
        x2,
        s1,
        s2,
        (al_truthy(useMul) ? m1 : null),
        (al_truthy(useMul) ? m2 : null),
        (al_truthy(useDiv) ? dv1 : null),
        (al_truthy(useDiv) ? dv2 : null)
      ];
    }
  }
}

// local
function xaAirR16dsFindJ(iv: readonly unknown[], i: bigint, j: bigint, n: bigint, dm: unknown, um: unknown, extM: unknown, vt: unknown): unknown {
  if ((j >= n)) {
    return null;
  } else if (al_equal(al_str(xaAirInstOp(al_vec_ref(iv, j))), "l.fsqrt")) {
    const h = xaAirR16dsTrySqrtPair(iv, i, j, dm, um, extM, vt);
    if ((!(h === null))) {
      return h;
    } else {
      return xaAirR16dsFindJ(iv, i, al_wrap((j + 1n)), n, dm, um, extM, vt);
    }
  } else {
    return xaAirR16dsFindJ(iv, i, al_wrap((j + 1n)), n, dm, um, extM, vt);
  }
}

// local
function xaAirR16dsFindPair(iv: readonly unknown[], i: bigint, n: bigint, dm: unknown, um: unknown, extM: unknown, vt: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_equal(al_str(xaAirInstOp(al_vec_ref(iv, i))), "l.fsqrt")) {
    const h = xaAirR16dsFindJ(iv, i, al_wrap((i + 1n)), n, dm, um, extM, vt);
    if ((!(h === null))) {
      return h;
    } else {
      return xaAirR16dsFindPair(iv, al_wrap((i + 1n)), n, dm, um, extM, vt);
    }
  } else {
    return xaAirR16dsFindPair(iv, al_wrap((i + 1n)), n, dm, um, extM, vt);
  }
}

/**
 * Compute exact moved subset `move-m` backwards from `j-1` down to `i+1`: an instruction `k` in `sl`
 * can be moved (deleted at its original site) iff it has zero external uses AND every intra-block use
 * is either `j` or another instruction ALREADY in `move-m`. Otherwise it is cloned in the hoisted slice
 * and kept in place after `i` so its inputs do not stay live across lane-1's body!
 */
// local
function xaAirR16dsCalcMove(iv: readonly unknown[], k: bigint, i: bigint, j: bigint, sl: unknown, um: unknown, extM: unknown, moveM: unknown): unknown {
  if ((k <= i)) {
    return moveM;
  } else if ((!sl.has(k))) {
    return xaAirR16dsCalcMove(iv, al_wrap((k - 1n)), i, j, sl, um, extM, moveM);
  } else {
    const ds = xaAirInstDsts(al_vec_ref(iv, k));
    const dnm = ((pairp(ds) && (tail(ds) === null)) ? xaAirVDstName(head(ds)) : "");
    const mv = (
      (!(al_equal(dnm, "")))
        ? ((!extM.has(dnm)) ? xaAirR16dsUsesInSetP((um.get(dnm) ?? null), moveM, j) : null)
        : null
    );
    return xaAirR16dsCalcMove(iv, al_wrap((k - 1n)), i, j, sl, um, extM, (al_truthy(mv) ? mapPut(moveM, k, true) : moveM));
  }
}

// local
function xaAirR16dsEmitSlice(iv: readonly unknown[], k: bigint, j: bigint, sl: unknown, moveM: unknown, vt: unknown, taken: unknown, csub: unknown, acc: unknown): unknown {
  if ((k >= j)) {
    return [acc, csub, taken];
  } else if ((!sl.has(k))) {
    return xaAirR16dsEmitSlice(iv, al_wrap((k + 1n)), j, sl, moveM, vt, taken, csub, acc);
  } else {
    const ins0 = al_vec_ref(iv, k);
    const ds = xaAirInstDsts(ins0);
    const d0 = ((pairp(ds) && (tail(ds) === null)) ? head(ds) : null);
    const dnm = ((d0 === null) ? "" : xaAirVDstName(d0));
    const dty = ((d0 === null) ? null : xaAirVDstType(d0));
    const as1 = (
      (al_len(csub) === 0n)
        ? xaAirInstArgs(ins0)
        : xaAirOptSubstOps(xaAirInstArgs(ins0), csub, null)
    );
    if (moveM.has(k)) {
      const ins1 = xaAirMkInst(ds, xaAirInstOp(ins0), as1, null, null, null);
      return xaAirR16dsEmitSlice(iv, al_wrap((k + 1n)), j, sl, moveM, vt, taken, csub, cons(ins1, acc));
    } else {
      const cnm = xaAirOptLoopFreshBlk("_r16c_", "", k, vt, taken);
      const ins1 = xaAirMkInst([[cnm, dty]], xaAirInstOp(ins0), as1, null, null, null);
      return xaAirR16dsEmitSlice(iv, al_wrap((k + 1n)), j, sl, moveM, vt, mapPut(taken, cnm, true), mapPut(csub, dnm, [sym("var"), cnm]), cons(ins1, acc));
    }
  }
}

// local
function xaAirR16dsCopyRest(iv: readonly unknown[], k: bigint, n: bigint, skipM: unknown, acc: unknown): unknown {
  if ((k >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaAirR16dsCopyRest(iv, al_wrap((k + 1n)), n, skipM, (skipM.has(k) ? acc : cons(al_vec_ref(iv, k), acc)));
  }
}

// local
function xaAirR16dsCopyPre(iv: readonly unknown[], k: bigint, hi: bigint, acc: unknown): unknown {
  if ((k >= hi)) {
    return acc;
  } else {
    return xaAirR16dsCopyPre(iv, al_wrap((k + 1n)), hi, cons(al_vec_ref(iv, k), acc));
  }
}

// local
function xaAirR16dsSubstNm(nm: string, csub: unknown): unknown {
  const v = (csub.get(nm) ?? null);
  if ((v === null)) {
    return nm;
  } else {
    return xaAirVOpArg1(v);
  }
}

// local
function xaAirR16dsApply(iv: readonly unknown[], hit: unknown, um: unknown, extM: unknown, vt: unknown, taken: unknown): unknown {
  const i = nth(1n, hit);
  const j = nth(2n, hit);
  const sl = nth(3n, hit);
  const x1 = nth(4n, hit);
  const x20 = nth(5n, hit);
  const s1 = nth(6n, hit);
  const s2 = nth(7n, hit);
  const m1 = nth(8n, hit);
  const m2 = nth(9n, hit);
  const dv1 = nth(10n, hit);
  const dv2 = nth(11n, hit);
  const vty = [sym("vec"), "f64", 2n];
  const moveM = xaAirR16dsCalcMove(iv, al_wrap((j - 1n)), i, j, sl, um, extM, new Map());
  const sr = xaAirR16dsEmitSlice(iv, al_wrap((i + 1n)), j, sl, moveM, vt, taken, new Map(), xaAirR16dsCopyPre(iv, 0n, i, null));
  const pre = nth(0n, sr);
  const csub = nth(1n, sr);
  const t0 = nth(2n, sr);
  const x2 = xaAirR16dsSubstNm(x20, csub);
  const vx = xaAirOptLoopFreshBlk("_r16px_", "", i, vt, t0);
  const t1 = mapPut(t0, vx, true);
  const vs = xaAirOptLoopFreshBlk("_r16sq_", "", i, vt, t1);
  const t2 = mapPut(t1, vs, true);
  const iPk = xaAirMkInst(
    [[vx, vty]],
    "v.pack",
    [[sym("imm-type"), vty], [sym("var"), x1], [sym("var"), x2]],
    null,
    null,
    null
  );
  const iSq = xaAirMkInst([[vs, vty]], "v.sqrt", [[sym("var"), vx]], null, null, null);
  const a0 = cons(iSq, cons(iPk, pre));
  const sk0 = mapPut(mapPut(moveM, i, true), j, true);
  const mr = (
    (m1 === null)
      ? [vs, a0, sk0, t2]
      : (() => {
        const vp = xaAirOptLoopFreshBlk("_r16mp_", "", i, vt, t2);
        const t3 = mapPut(t2, vp, true);
        const iMp = xaAirMkInst([[vp, vty]], "v.mul", [[sym("var"), vx], [sym("var"), vs]], null, null, null);
        return [vp, cons(iMp, a0), mapPut(mapPut(sk0, head(m1), true), head(m2), true), t3];
      })()
  );
  const vcur = nth(0n, mr);
  const a1 = nth(1n, mr);
  const sk1 = nth(2n, mr);
  const t4 = nth(3n, mr);
  const dr = (
    (dv1 === null)
      ? (() => {
        const o1 = ((m1 === null) ? s1 : nth(1n, m1));
        const o2 = ((m1 === null) ? s2 : nth(1n, m2));
        return [vcur, o1, o2, a1, sk1, t4];
      })()
      : (() => {
        const n1 = nth(2n, dv1);
        const n2 = xaAirR16dsSubstNm(nth(2n, dv2), csub);
        const vn = xaAirOptLoopFreshBlk("_r16dn_", "", i, vt, t4);
        const t5 = mapPut(t4, vn, true);
        const vm = xaAirOptLoopFreshBlk("_r16dv_", "", i, vt, t5);
        const t6 = mapPut(t5, vm, true);
        const iN = (
          al_equal(n1, n2)
            ? xaAirMkInst(
              [[vn, vty]],
              "v.broadcast",
              [[sym("imm-type"), vty], [sym("var"), n1]],
              null,
              null,
              null
            )
            : xaAirMkInst(
              [[vn, vty]],
              "v.pack",
              [[sym("imm-type"), vty], [sym("var"), n1], [sym("var"), n2]],
              null,
              null,
              null
            )
        );
        const iDv = xaAirMkInst([[vm, vty]], "v.div", [[sym("var"), vn], [sym("var"), vcur]], null, null, null);
        return [
          vm,
          nth(1n, dv1),
          nth(1n, dv2),
          cons(iDv, cons(iN, a1)),
          mapPut(mapPut(sk1, head(dv1), true), head(dv2), true),
          t6
        ];
      })()
  );
  const vf = nth(0n, dr);
  const o1 = nth(1n, dr);
  const o2 = nth(2n, dr);
  const a2 = nth(3n, dr);
  const sk2 = nth(4n, dr);
  const t7 = nth(5n, dr);
  const iE0 = xaAirMkInst(
    [[o1, "f64"]],
    "v.extract",
    [[sym("imm-type"), "f64"], [sym("var"), vf], [sym("imm-i"), 0n]],
    null,
    null,
    null
  );
  const iE1 = xaAirMkInst(
    [[o2, "f64"]],
    "v.extract",
    [[sym("imm-type"), "f64"], [sym("var"), vf], [sym("imm-i"), 1n]],
    null,
    null,
    null
  );
  return cons(xaAirR16dsCopyRest(iv, al_wrap((i + 1n)), al_len(iv), sk2, cons(iE1, cons(iE0, a2))), t7);
}

// local
function xaAirR16dsBlkRounds(iv: readonly unknown[], extM: unknown, vt: unknown, taken: unknown, rem: bigint, chg: unknown): unknown {
  if ((rem <= 0n)) {
    return [iv, taken, chg];
  } else {
    const sc = xaAirR16dsScanBlk(iv, 0n, al_len(iv), new Map(), new Map(), 0n, 0n);
    const hit = (
      (nth(2n, sc) >= 2n)
        ? xaAirR16dsFindPair(iv, 0n, al_len(iv), nth(0n, sc), nth(1n, sc), extM, vt)
        : null
    );
    if ((hit === null)) {
      return [iv, taken, chg];
    } else {
      const r = xaAirR16dsApply(iv, hit, nth(1n, sc), extM, vt, taken);
      return xaAirR16dsBlkRounds(head(r), extM, vt, tail(r), al_wrap((rem - 1n)), true);
    }
  }
}

/**
 * Phase 2 of R16-3: Critical-Path FP Divider/Sqrt Grouping (`xa-air-r16ds-group-vsqrt`).
 *   When a basic block contains multiple independent `(v.sqrt -> [v.mul] -> [v.div])` chains separated by
 *   intervening non-aliasing FP work (e.g. velocity updates between unrolled body pairs), hoists each
 *   subsequent chain (plus its minimal pure/load dependency slice, cloning any slice value also used
 *   after the chain) right after the previous chain's `v.div`/`v.sqrt` while keeping `v.extract`s in place.
 *   This packs all independent `sqrtpd`/`divpd` ops inside the CPU's FP register-file window so they
 *   overlap back-to-back on the non-pipelined FP divider instead of serializing across 100+ intervening ops!
 */
// local
function xaAirR16dsFindVsqrt(iv: readonly unknown[], i: bigint, n: bigint): bigint {
  if ((i >= n)) {
    return -1n;
  } else if (al_equal(al_str(xaAirInstOp(al_vec_ref(iv, i))), "v.sqrt")) {
    return i;
  } else {
    return xaAirR16dsFindVsqrt(iv, al_wrap((i + 1n)), n);
  }
}

/**
 * Match a strictly dataflow-linked `(vec f64 2)` chain starting at `v.sqrt` index `k`:
 *   `k`: `sq = (v.sqrt vx)` -> optional `mp`: `p = (v.mul vx sq | sq vx)` -> optional `dn`+`dv`:
 *   `n = (v.broadcast|v.pack ...)`, `d = (v.div n dcur)` (or `dv` directly without `dn`).
 *   Never includes `dn` unless a matching `dv` consumes `dn`, and validates exact SSA linkage + types!
 */
// local
function xaAirR16dsV2f64Dst(ins: unknown): unknown {
  const ds = xaAirInstDsts(ins);
  if ((pairp(ds) &&
    (tail(ds) === null) &&
    (xaAirInstFacts(ins) === null) &&
    (xaAirInstAttrs(ins) === null) &&
    al_truthy(xaAirTypeEqP(xaAirVDstType(head(ds)), [sym("vec"), "f64", 2n])))) {
    return xaAirVDstName(head(ds));
  } else {
    return null;
  }
}

// local
function xaAirR16dsVchain(iv: readonly unknown[], k: bigint, n: bigint, um: unknown, extM: unknown): unknown {
  const i0 = al_vec_ref(iv, k);
  const sq = xaAirR16dsV2f64Dst(i0);
  const a0 = xaAirInstArgs(i0);
  const vx = (
    ((!(sq === null)) && (xaListLen(a0) === 1n) && al_eq(xaAirVOpTag(head(a0)), sym("var")))
      ? xaAirVOpArg1(head(a0))
      : null
  );
  if ((vx === null)) {
    return null;
  } else {
    const k1 = al_wrap((k + 1n));
    const mp = (
      ((k1 < n) && al_truthy(xaAirR16dsOneUseP(sq, um, extM)))
        ? (() => {
          const i1 = al_vec_ref(iv, k1);
          const m1 = xaAirR16dsV2f64Dst(i1);
          const a1 = xaAirInstArgs(i1);
          if (((!(m1 === null)) &&
            al_equal(al_str(xaAirInstOp(i1)), "v.mul") &&
            (xaListLen(a1) === 2n) &&
            al_eq(xaAirVOpTag(nth(0n, a1)), sym("var")) &&
            al_eq(xaAirVOpTag(nth(1n, a1)), sym("var")) &&
            ((al_equal(xaAirVOpArg1(nth(0n, a1)), vx) && al_equal(xaAirVOpArg1(nth(1n, a1)), sq)) ||
              (al_equal(xaAirVOpArg1(nth(0n, a1)), sq) && al_equal(xaAirVOpArg1(nth(1n, a1)), vx))))) {
            return k1;
          } else {
            return -1n;
          }
        })()
        : -1n
    );
    const dcur = ((mp >= 0n) ? xaAirR16dsV2f64Dst(al_vec_ref(iv, mp)) : sq);
    const k2 = ((mp >= 0n) ? al_wrap((mp + 1n)) : k1);
    const candDn = (
      ((k2 < n) && al_truthy(xaAirR16dsOneUseP(dcur, um, extM)))
        ? (() => {
          const i2 = al_vec_ref(iv, k2);
          const op2 = al_str(xaAirInstOp(i2));
          const dn2 = xaAirR16dsV2f64Dst(i2);
          if (((!(dn2 === null)) &&
            (al_equal(op2, "v.broadcast") || al_equal(op2, "v.pack")) &&
            al_truthy(xaAirR16dsOneUseP(dn2, um, extM)))) {
            return k2;
          } else {
            return -1n;
          }
        })()
        : -1n
    );
    const k3 = ((candDn >= 0n) ? al_wrap((candDn + 1n)) : k2);
    const dv = (
      ((k3 < n) && al_truthy(xaAirR16dsOneUseP(dcur, um, extM)))
        ? (() => {
          const i3 = al_vec_ref(iv, k3);
          const d3 = xaAirR16dsV2f64Dst(i3);
          const a3 = xaAirInstArgs(i3);
          if (((!(d3 === null)) &&
            al_equal(al_str(xaAirInstOp(i3)), "v.div") &&
            (xaListLen(a3) === 2n) &&
            al_eq(xaAirVOpTag(nth(0n, a3)), sym("var")) &&
            al_eq(xaAirVOpTag(nth(1n, a3)), sym("var")) &&
            al_equal(xaAirVOpArg1(nth(1n, a3)), dcur) &&
            ((candDn < 0n) ||
              al_equal(xaAirVOpArg1(nth(0n, a3)), xaAirR16dsV2f64Dst(al_vec_ref(iv, candDn)))))) {
            return k3;
          } else {
            return -1n;
          }
        })()
        : -1n
    );
    const dn = ((dv >= 0n) ? candDn : -1n);
    const endI = ((dv >= 0n) ? dv : ((mp >= 0n) ? mp : k));
    return [k, mp, dn, dv, endI];
  }
}

// local
function xaAirR16dsFilterNotIn(vs: unknown, skipM: unknown, acc: unknown): unknown {
  if ((vs === null)) {
    return acc;
  } else {
    return xaAirR16dsFilterNotIn(tail(vs), skipM, (skipM.has(head(vs)) ? acc : cons(head(vs), acc)));
  }
}

/** Collect EVERY external (non-chain-defined) var operand of every instruction in `ch` (defense in depth!). */
// local
function xaAirR16dsChainRoots(iv: readonly unknown[], ch: unknown): unknown {
  const k = nth(0n, ch);
  const mp = nth(1n, ch);
  const dn = nth(2n, ch);
  const dv = nth(3n, ch);
  const chDefs = (() => {
    const m0 = mapPut(new Map(), xaAirVDstName(head(xaAirInstDsts(al_vec_ref(iv, k)))), true);
    const m1 = ((mp >= 0n) ? mapPut(m0, xaAirVDstName(head(xaAirInstDsts(al_vec_ref(iv, mp)))), true) : m0);
    if ((dn >= 0n)) {
      return mapPut(m1, xaAirVDstName(head(xaAirInstDsts(al_vec_ref(iv, dn)))), true);
    } else {
      return m1;
    }
  })();
  const r0 = xaAirR16dsVarArgs(xaAirInstArgs(al_vec_ref(iv, k)), null);
  const r1 = ((mp >= 0n) ? xaAirR16dsVarArgs(xaAirInstArgs(al_vec_ref(iv, mp)), r0) : r0);
  const r2 = ((dn >= 0n) ? xaAirR16dsVarArgs(xaAirInstArgs(al_vec_ref(iv, dn)), r1) : r1);
  const r3 = ((dv >= 0n) ? xaAirR16dsVarArgs(xaAirInstArgs(al_vec_ref(iv, dv)), r2) : r2);
  return xaAirR16dsFilterNotIn(r3, chDefs, null);
}

/** Slice backward from `wl` within `[ins-pos .. k-1]`; rejects if any dep hits `>= k`, exceeds 32 insts, or is non-hoistable. */
// local
function xaAirR16dsGslice(iv: readonly unknown[], insPos: bigint, k: bigint, dm: unknown, wl: unknown, sl: unknown, cnt: bigint): unknown {
  if ((cnt > 32n)) {
    return null;
  } else if ((wl === null)) {
    return sl;
  } else {
    const v = head(wl);
    const d = (dm.get(v) ?? null);
    if (((d === null) || (d < insPos))) {
      return xaAirR16dsGslice(iv, insPos, k, dm, tail(wl), sl, cnt);
    } else if ((d >= k)) {
      return null;
    } else if (sl.has(d)) {
      return xaAirR16dsGslice(iv, insPos, k, dm, tail(wl), sl, cnt);
    } else if ((!(al_truthy(xaAirR16dsPureOrLoadP(al_vec_ref(iv, d)))))) {
      return null;
    } else {
      return xaAirR16dsGslice(iv, insPos, k, dm, xaAirR16dsVarArgs(xaAirInstArgs(al_vec_ref(iv, d)), tail(wl)), mapPut(sl, d, true), al_wrap((cnt + 1n)));
    }
  }
}

// local
function xaAirR16dsChMap(ch: unknown, m: unknown): unknown {
  const m0 = mapPut(m, nth(0n, ch), true);
  const m1 = ((nth(1n, ch) >= 0n) ? mapPut(m0, nth(1n, ch), true) : m0);
  const m2 = ((nth(2n, ch) >= 0n) ? mapPut(m1, nth(2n, ch), true) : m1);
  if ((nth(3n, ch) >= 0n)) {
    return mapPut(m2, nth(3n, ch), true);
  } else {
    return m2;
  }
}

// local
function xaAirR16dsUsesInMapP(us: unknown, mp: unknown): boolean {
  if ((us === null)) {
    return true;
  } else if (mp.has(head(us))) {
    return xaAirR16dsUsesInMapP(tail(us), mp);
  } else {
    return null;
  }
}

// local
function xaAirR16dsGcalcMove(iv: readonly unknown[], p: bigint, insPos: bigint, sl: unknown, chM: unknown, um: unknown, extM: unknown, moveM: unknown): unknown {
  if ((p < insPos)) {
    return moveM;
  } else if ((!sl.has(p))) {
    return xaAirR16dsGcalcMove(iv, al_wrap((p - 1n)), insPos, sl, chM, um, extM, moveM);
  } else {
    const ds = xaAirInstDsts(al_vec_ref(iv, p));
    const dnm = ((pairp(ds) && (tail(ds) === null)) ? xaAirVDstName(head(ds)) : "");
    const mv = (
      (!(al_equal(dnm, "")))
        ? (
          (!extM.has(dnm))
            ? xaAirR16dsUsesInMapP((um.get(dnm) ?? null), xaAirR16dsUnionM(moveM, chM))
            : null
        )
        : null
    );
    return xaAirR16dsGcalcMove(iv, al_wrap((p - 1n)), insPos, sl, chM, um, extM, (al_truthy(mv) ? mapPut(moveM, p, true) : moveM));
  }
}

// local
function xaAirR16dsUnionM(a: unknown, b: unknown): unknown {
  return xaAirR16dsAddSet(mapKeys(a), b);
}

// local
function xaAirR16dsEmitChainIs(iv: readonly unknown[], p: bigint, hi: bigint, chM: unknown, csub: unknown, acc: unknown): unknown {
  if ((p > hi)) {
    return acc;
  } else if ((!chM.has(p))) {
    return xaAirR16dsEmitChainIs(iv, al_wrap((p + 1n)), hi, chM, csub, acc);
  } else {
    const ins0 = al_vec_ref(iv, p);
    const as1 = (
      (al_len(csub) === 0n)
        ? xaAirInstArgs(ins0)
        : xaAirOptSubstOps(xaAirInstArgs(ins0), csub, null)
    );
    const ins1 = xaAirMkInst(
      xaAirInstDsts(ins0),
      xaAirInstOp(ins0),
      as1,
      xaAirInstFacts(ins0),
      xaAirInstSrc(ins0),
      xaAirInstAttrs(ins0)
    );
    return xaAirR16dsEmitChainIs(iv, al_wrap((p + 1n)), hi, chM, csub, cons(ins1, acc));
  }
}

/**
 * Phase 3 of R16-3: Pack paired 3D Euclidean norm-squared trees feeding `(= (vx (v f64 2)) (v.pack (type (v f64 2)) d2_1 d2_2))`:
 *   When each `d2_k` is `l.fadd (v.extract vxy2_k 0) (l.fadd (v.extract vxy2_k 1) (l.fmul dz_k dz_k))` with all
 *   five scalar intermediates dead outside `d2_k`, collapses the 11 scalar/extract/pack ops into 6 IEEE-754
 *   bit-exact `(vec f64 2)` ops: `v.pack vxy2_1 vxy2_2`, `v.packh vxy2_1 vxy2_2`, `v.pack dz_1 dz_2`,
 *   `v.mul vz vz`, `v.add vy2 vz2`, `v.add vx2 vsy`!
 */
// local
function xaAirR16dsOneUseP(nm: string, um: unknown, extM: unknown): boolean {
  return (
    (!extM.has(nm))
      ? (() => {
        const us = (um.get(nm) ?? null);
        return (pairp(us) && al_bool((tail(us) === null)));
      })()
      : null
  );
}

/** Resolve SSA var type from current block `iv`/`dm` first (covers freshly cloned `_r16c_*` vars), then `vt`! */
// local
function xaAirR16dsVarTy(iv: readonly unknown[], opnd: unknown, dm: unknown, vt: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(opnd), sym("var"))))) {
    return null;
  } else {
    const nm = xaAirVOpArg1(opnd);
    const k = (dm.get(nm) ?? null);
    if ((k === null)) {
      return xaAirVOpType(opnd, vt);
    } else {
      const ds = xaAirInstDsts(al_vec_ref(iv, k));
      if ((pairp(ds) && (tail(ds) === null))) {
        return xaAirVDstType(head(ds));
      } else {
        return null;
      }
    }
  }
}

/** Strictly typed matchers for Phase 3 (`xa-air-r16ds-pack-d2`): require exact `f64` scalar types and `(vec f64 2)` vector types! */
// local
function xaAirR16dsMatchExt(iv: readonly unknown[], nm: string, lane: bigint, dm: unknown, um: unknown, extM: unknown, vt: unknown): unknown {
  if ((!(al_truthy(xaAirR16dsOneUseP(nm, um, extM))))) {
    return null;
  } else {
    const k = (dm.get(nm) ?? null);
    if ((k === null)) {
      return null;
    } else {
      const ins = al_vec_ref(iv, k);
      const as = xaAirInstArgs(ins);
      const dnm = xaAirR16dsF64DstNm(ins);
      if (((!(dnm === null)) &&
        al_equal(al_str(xaAirInstOp(ins)), "v.extract") &&
        (xaListLen(as) === 3n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
        al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "f64") &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
        al_truthy(xaAirTypeEqP(xaAirR16dsVarTy(iv, nth(1n, as), dm, vt), [sym("vec"), "f64", 2n])) &&
        al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i")) &&
        al_equal(xaAirVOpArg1(nth(2n, as)), lane))) {
        return cons(k, xaAirVOpArg1(nth(1n, as)));
      } else {
        return null;
      }
    }
  }
}

// local
function xaAirR16dsMatchSq(iv: readonly unknown[], nm: string, dm: unknown, um: unknown, extM: unknown, vt: unknown): unknown {
  if ((!(al_truthy(xaAirR16dsOneUseP(nm, um, extM))))) {
    return null;
  } else {
    const k = (dm.get(nm) ?? null);
    if ((k === null)) {
      return null;
    } else {
      const ins = al_vec_ref(iv, k);
      const as = xaAirInstArgs(ins);
      const dnm = xaAirR16dsF64DstNm(ins);
      if (((!(dnm === null)) &&
        al_equal(al_str(xaAirInstOp(ins)), "l.fmul") &&
        (xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
        al_equal(al_str(xaAirR16dsVarTy(iv, nth(0n, as), dm, vt)), "f64") &&
        al_equal(xaAirVOpArg1(nth(0n, as)), xaAirVOpArg1(nth(1n, as))))) {
        return cons(k, xaAirVOpArg1(nth(0n, as)));
      } else {
        return null;
      }
    }
  }
}

/** Match `d2:f64 = l.fadd(v.extract(vxy2:(vec f64 2), 0), l.fadd(v.extract(vxy2, 1), l.fmul(dz:f64, dz)))`. */
// local
function xaAirR16dsMatchD2(iv: readonly unknown[], nm: string, dm: unknown, um: unknown, extM: unknown, vt: unknown): unknown {
  if ((!(al_truthy(xaAirR16dsOneUseP(nm, um, extM))))) {
    return null;
  } else {
    const kd = (dm.get(nm) ?? null);
    if ((kd === null)) {
      return null;
    } else {
      const ins = al_vec_ref(iv, kd);
      const as = xaAirInstArgs(ins);
      const dnm = xaAirR16dsF64DstNm(ins);
      if ((!((!(dnm === null)) &&
        al_equal(al_str(xaAirInstOp(ins)), "l.fadd") &&
        (xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("var"))))) {
        return null;
      } else {
        const e0 = xaAirR16dsMatchExt(iv, xaAirVOpArg1(nth(0n, as)), 0n, dm, um, extM, vt);
        const snm = xaAirVOpArg1(nth(1n, as));
        const ks = (
          ((!(e0 === null)) && al_truthy(xaAirR16dsOneUseP(snm, um, extM)))
            ? (dm.get(snm) ?? null)
            : null
        );
        if ((ks === null)) {
          return null;
        } else {
          const sins = al_vec_ref(iv, ks);
          const sas = xaAirInstArgs(sins);
          const sdnm = xaAirR16dsF64DstNm(sins);
          if ((!((!(sdnm === null)) &&
            al_equal(al_str(xaAirInstOp(sins)), "l.fadd") &&
            (xaListLen(sas) === 2n) &&
            al_eq(xaAirVOpTag(nth(0n, sas)), sym("var")) &&
            al_eq(xaAirVOpTag(nth(1n, sas)), sym("var"))))) {
            return null;
          } else {
            const e1 = xaAirR16dsMatchExt(iv, xaAirVOpArg1(nth(0n, sas)), 1n, dm, um, extM, vt);
            const sq = xaAirR16dsMatchSq(iv, xaAirVOpArg1(nth(1n, sas)), dm, um, extM, vt);
            if (((!(e1 === null)) && (!(sq === null)) && al_equal(tail(e0), tail(e1)))) {
              return [tail(e0), tail(sq), [kd, ks, head(e0), head(e1), head(sq)]];
            } else {
              return null;
            }
          }
        }
      }
    }
  }
}

// local
function xaAirR16dsPackD2Scan(iv: readonly unknown[], i: bigint, n: bigint, dm: unknown, um: unknown, extM: unknown, vt: unknown, taken: unknown, delM: unknown, repM: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [delM, repM, taken, chg];
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    const v2ty = [sym("vec"), "f64", 2n];
    if ((al_equal(op, "v.pack") &&
      (xaListLen(as) === 3n) &&
      pairp(ds) &&
      (tail(ds) === null) &&
      (xaAirInstFacts(ins) === null) &&
      (xaAirInstAttrs(ins) === null) &&
      al_truthy(xaAirTypeEqP(xaAirVDstType(head(ds)), v2ty)) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_truthy(xaAirTypeEqP(xaAirVOpArg1(nth(0n, as)), v2ty)) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(2n, as)), sym("var")) &&
      (!(al_equal(xaAirVOpArg1(nth(1n, as)), xaAirVOpArg1(nth(2n, as))))))) {
      const m1 = xaAirR16dsMatchD2(iv, xaAirVOpArg1(nth(1n, as)), dm, um, extM, vt);
      const m2 = ((m1 === null) ? null : xaAirR16dsMatchD2(iv, xaAirVOpArg1(nth(2n, as)), dm, um, extM, vt));
      if (((m1 === null) || (m2 === null))) {
        return xaAirR16dsPackD2Scan(iv, al_wrap((i + 1n)), n, dm, um, extM, vt, taken, delM, repM, chg);
      } else {
        const vx2 = xaAirOptLoopFreshBlk("_r16x2_", "", i, vt, taken);
        const t1 = mapPut(taken, vx2, true);
        const vy2 = xaAirOptLoopFreshBlk("_r16y2_", "", i, vt, t1);
        const t2 = mapPut(t1, vy2, true);
        const vz = xaAirOptLoopFreshBlk("_r16z_", "", i, vt, t2);
        const t3 = mapPut(t2, vz, true);
        const vz2 = xaAirOptLoopFreshBlk("_r16z2_", "", i, vt, t3);
        const t4 = mapPut(t3, vz2, true);
        const vsy = xaAirOptLoopFreshBlk("_r16sy_", "", i, vt, t4);
        const t5 = mapPut(t4, vsy, true);
        const is6 = [
          xaAirMkInst(
            [[vx2, v2ty]],
            "v.pack",
            [[sym("imm-type"), v2ty], [sym("var"), nth(0n, m1)], [sym("var"), nth(0n, m2)]],
            null,
            null,
            null
          ),
          xaAirMkInst(
            [[vy2, v2ty]],
            "v.packh",
            [[sym("imm-type"), v2ty], [sym("var"), nth(0n, m1)], [sym("var"), nth(0n, m2)]],
            null,
            null,
            null
          ),
          xaAirMkInst(
            [[vz, v2ty]],
            "v.pack",
            [[sym("imm-type"), v2ty], [sym("var"), nth(1n, m1)], [sym("var"), nth(1n, m2)]],
            null,
            null,
            null
          ),
          xaAirMkInst([[vz2, v2ty]], "v.mul", [[sym("var"), vz], [sym("var"), vz]], null, null, null),
          xaAirMkInst([[vsy, v2ty]], "v.add", [[sym("var"), vy2], [sym("var"), vz2]], null, null, null),
          xaAirMkInst(ds, "v.add", [[sym("var"), vx2], [sym("var"), vsy]], null, null, null)
        ];
        const dm1 = xaAirR16dsAddSet(nth(2n, m1), xaAirR16dsAddSet(nth(2n, m2), delM));
        return xaAirR16dsPackD2Scan(iv, al_wrap((i + 1n)), n, dm, um, extM, vt, t5, dm1, mapPut(repM, i, is6), true);
      }
    } else {
      return xaAirR16dsPackD2Scan(iv, al_wrap((i + 1n)), n, dm, um, extM, vt, taken, delM, repM, chg);
    }
  }
}

// local
function xaAirR16dsPackD2Emit(iv: readonly unknown[], i: bigint, n: bigint, delM: unknown, repM: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    if (delM.has(i)) {
      return xaAirR16dsPackD2Emit(iv, al_wrap((i + 1n)), n, delM, repM, acc);
    } else if (repM.has(i)) {
      return xaAirR16dsPackD2Emit(iv, al_wrap((i + 1n)), n, delM, repM, xaAppendFast(reverse((repM.get(i) ?? null)), acc));
    } else {
      return xaAirR16dsPackD2Emit(iv, al_wrap((i + 1n)), n, delM, repM, cons(al_vec_ref(iv, i), acc));
    }
  }
}

// local
function xaAirR16dsPackD2(iv: readonly unknown[], extM: unknown, vt: unknown, taken: unknown): unknown {
  const n = al_len(iv);
  const sc = xaAirR16dsScanBlk(iv, 0n, n, new Map(), new Map(), 0n, 0n);
  const r = xaAirR16dsPackD2Scan(iv, 0n, n, nth(0n, sc), nth(1n, sc), extM, vt, taken, new Map(), new Map(), null);
  if ((!(al_truthy(nth(3n, r))))) {
    return [iv, taken, null];
  } else {
    return [xaAirR16dsPackD2Emit(iv, 0n, n, nth(0n, r), nth(1n, r), null), nth(2n, r), true];
  }
}

// local
function xaAirR16dsGroupLoop(iv: readonly unknown[], insPos: bigint, extM: unknown, vt: unknown, taken: unknown, rem: bigint, chg: unknown): unknown {
  const n = al_len(iv);
  if (((rem <= 0n) || (insPos >= n))) {
    return [iv, taken, chg, insPos];
  } else {
    const k = xaAirR16dsFindVsqrt(iv, insPos, n);
    if ((k < 0n)) {
      return [iv, taken, chg, insPos];
    } else {
      const sc = xaAirR16dsScanBlk(iv, 0n, n, new Map(), new Map(), 0n, 0n);
      const dm = nth(0n, sc);
      const um = nth(1n, sc);
      const ch = xaAirR16dsVchain(iv, k, n, um, extM);
      if ((ch === null)) {
        return [iv, taken, chg, insPos];
      } else {
        const endI = nth(4n, ch);
        const sr = xaAirR16dsScanRangeStores(iv, insPos, endI, null);
        if ((!al_truthy(head(sr)))) {
          return [iv, taken, chg, insPos];
        } else {
          const sl = xaAirR16dsGslice(iv, insPos, k, dm, xaAirR16dsChainRoots(iv, ch), new Map(), 0n);
          if (((sl === null) ||
            (pairp(tail(sr)) && (!(al_truthy(xaAirR16dsSliceMemOkP(iv, mapKeys(sl), tail(sr)))))))) {
            return [iv, taken, chg, insPos];
          } else {
            const chM = xaAirR16dsChMap(ch, new Map());
            const moveM = xaAirR16dsGcalcMove(iv, al_wrap((k - 1n)), insPos, sl, chM, um, extM, new Map());
            const er = xaAirR16dsEmitSlice(iv, insPos, k, sl, moveM, vt, taken, new Map(), xaAirR16dsCopyPre(iv, 0n, insPos, null));
            const a1 = xaAirR16dsEmitChainIs(iv, k, endI, chM, nth(1n, er), nth(0n, er));
            const newPos = xaListLen(a1);
            const skipM = xaAirR16dsUnionM(moveM, chM);
            const niv = xaAirR16dsCopyRest(iv, insPos, n, skipM, a1);
            return xaAirR16dsGroupLoop(niv, newPos, extM, vt, nth(2n, er), al_wrap((rem - 1n)), true);
          }
        }
      }
    }
  }
}

/**
 * Phase 4 of R16-3: Sink pure `v.load`/`l.load` instructions in `[0 .. hi)` whose FIRST use is `>= hi` (strictly
 * after the grouped `v.sqrt`/`v.div` prefix!) right to `hi` whenever no aliasing store sits in `[0 .. hi)`.
 * Frees XMM registers that are only needed for post-divider updates so all grouped `sqrtpd`/`divpd` results stay in registers!
 */
// local
function xaAirR16dsFirstUse(us: unknown, best: bigint): bigint {
  if ((us === null)) {
    return best;
  } else {
    const u = head(us);
    return xaAirR16dsFirstUse(tail(us), ((u < best) ? u : best));
  }
}

// local
function xaAirR16dsSinkLoadsScan(iv: readonly unknown[], i: bigint, hi: bigint, um: unknown, extM: unknown, sts: unknown, sinkM: unknown): unknown {
  if ((i >= hi)) {
    return sinkM;
  } else {
    const ins = al_vec_ref(iv, i);
    const mi = xaAirR16dsConstMemInfo(ins);
    const ds = xaAirInstDsts(ins);
    const dnm = ((pairp(ds) && (tail(ds) === null)) ? xaAirVDstName(head(ds)) : null);
    if (((!(dnm === null)) &&
      pairp(mi) &&
      al_eq(head(mi), sym("ld")) &&
      ((sts === null) || al_truthy(xaAirR16dsLdDisjointStsP(mi, sts))) &&
      al_truthy((() => {
        const us = (um.get(dnm) ?? null);
        return (pairp(us) && al_bool((xaAirR16dsFirstUse(us, 999999999n) >= hi)));
      })()))) {
      return xaAirR16dsSinkLoadsScan(iv, al_wrap((i + 1n)), hi, um, extM, sts, mapPut(sinkM, i, true));
    } else {
      return xaAirR16dsSinkLoadsScan(iv, al_wrap((i + 1n)), hi, um, extM, sts, sinkM);
    }
  }
}

// local
function xaAirR16dsSinkLoadsEmit(iv: readonly unknown[], i: bigint, hi: bigint, n: bigint, sinkM: unknown, sunk: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else if ((i === hi)) {
    return xaAirR16dsSinkLoadsEmit(iv, al_wrap((i + 1n)), hi, n, sinkM, null, cons(al_vec_ref(iv, i), xaAppendFast(sunk, acc)));
  } else if (((i < hi) && sinkM.has(i))) {
    return xaAirR16dsSinkLoadsEmit(iv, al_wrap((i + 1n)), hi, n, sinkM, cons(al_vec_ref(iv, i), sunk), acc);
  } else {
    return xaAirR16dsSinkLoadsEmit(iv, al_wrap((i + 1n)), hi, n, sinkM, sunk, cons(al_vec_ref(iv, i), acc));
  }
}

// local
function xaAirR16dsSinkPrefixLoads(iv: readonly unknown[], hi: bigint, extM: unknown): unknown {
  const n = al_len(iv);
  const sr = xaAirR16dsScanRangeStores(iv, 0n, al_wrap((hi - 1n)), null);
  if (((hi <= 1n) || (hi >= n) || (!al_truthy(head(sr))))) {
    return cons(iv, null);
  } else {
    const sc = xaAirR16dsScanBlk(iv, 0n, n, new Map(), new Map(), 0n, 0n);
    const sm = xaAirR16dsSinkLoadsScan(iv, 0n, hi, nth(1n, sc), extM, tail(sr), new Map());
    if ((al_len(sm) === 0n)) {
      return cons(iv, null);
    } else {
      return cons(xaAirR16dsSinkLoadsEmit(iv, 0n, hi, n, sm, null, null), true);
    }
  }
}

// local
function xaAirR16dsBlks(blks: readonly unknown[], b: bigint, nb: bigint, vt: unknown, taken: unknown, acc: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return cons((al_truthy(chg) ? xaAirListToVec(reverse(acc)) : blks), chg);
  } else {
    const blk = al_vec_ref(blks, b);
    const iv = xaAirBlkInsts(blk);
    const ni = al_len(iv);
    const sc = (
      ((ni >= 4n) && (!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")))))
        ? xaAirR16dsScanBlk(iv, 0n, ni, new Map(), new Map(), 0n, 0n)
        : null
    );
    if (((sc === null) || (nth(2n, sc) < 2n))) {
      return xaAirR16dsBlks(blks, al_wrap((b + 1n)), nb, vt, taken, cons(blk, acc), chg);
    } else {
      const extM = xaAirR16dsExtUses(blks, 0n, nb, b, new Map());
      const r = xaAirR16dsBlkRounds(iv, extM, vt, taken, 16n, null);
      const iv1 = nth(0n, r);
      const tk1 = nth(1n, r);
      const ch1 = nth(2n, r);
      const k0 = (al_truthy(ch1) ? xaAirR16dsFindVsqrt(iv1, 0n, al_len(iv1)) : -1n);
      const gr = (
        (k0 >= 0n)
          ? (() => {
            const sc0 = xaAirR16dsScanBlk(iv1, 0n, al_len(iv1), new Map(), new Map(), 0n, 0n);
            const ch0 = xaAirR16dsVchain(iv1, k0, al_len(iv1), nth(1n, sc0), extM);
            if ((ch0 === null)) {
              return [iv1, tk1, null, 0n];
            } else {
              return xaAirR16dsGroupLoop(iv1, al_wrap((nth(4n, ch0) + 1n)), extM, vt, tk1, 4n, null);
            }
          })()
          : [iv1, tk1, null, 0n]
      );
      const sk = (
        al_truthy(nth(2n, gr))
          ? xaAirR16dsSinkPrefixLoads(nth(0n, gr), nth(3n, gr), extM)
          : cons(nth(0n, gr), null)
      );
      const dr = (
        (al_truthy(ch1) || al_truthy(nth(2n, gr)))
          ? xaAirR16dsPackD2(head(sk), extM, vt, nth(1n, gr))
          : [head(sk), nth(1n, gr), null]
      );
      const iv2 = nth(0n, dr);
      const tk2 = nth(1n, dr);
      const ch2 = (al_truthy(ch1) ? ch1 : al_or(nth(2n, gr), () => al_or(tail(sk), () => nth(2n, dr))));
      const nblk = (
        al_truthy(ch2)
          ? xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), iv2, xaAirBlkTerm(blk), xaAirBlkAttrs(blk))
          : blk
      );
      return xaAirR16dsBlks(blks, al_wrap((b + 1n)), nb, vt, tk2, cons(nblk, acc), (al_truthy(chg) ? chg : ch2));
    }
  }
}

/**
 * Match a full 4-inst `(vec f64 2)` chain starting at `k`: `v.sqrt`, `v.mul`, `v.broadcast`, `v.div`.
 * Returns `(k end-i vx-nm num-nm dv-dst-nm)` or `nil`.
 */
// local
function xaAirR16a4MatchCh(iv: readonly unknown[], k: bigint, n: bigint, vt: unknown): unknown {
  if ((al_wrap((k + 3n)) > al_wrap((n - 1n)))) {
    return null;
  } else {
    const i0 = al_vec_ref(iv, k);
    const i1 = al_vec_ref(iv, al_wrap((k + 1n)));
    const i2 = al_vec_ref(iv, al_wrap((k + 2n)));
    const i3 = al_vec_ref(iv, al_wrap((k + 3n)));
    const v2ty = [sym("vec"), "f64", 2n];
    const sq = xaAirR16dsV2f64Dst(i0);
    const mp = xaAirR16dsV2f64Dst(i1);
    const dn = xaAirR16dsV2f64Dst(i2);
    const dv = xaAirR16dsV2f64Dst(i3);
    const a0 = xaAirInstArgs(i0);
    const a1 = xaAirInstArgs(i1);
    const a2 = xaAirInstArgs(i2);
    const a3 = xaAirInstArgs(i3);
    if (((!(sq === null)) &&
      (!(mp === null)) &&
      (!(dn === null)) &&
      (!(dv === null)) &&
      al_equal(al_str(xaAirInstOp(i0)), "v.sqrt") &&
      al_equal(al_str(xaAirInstOp(i1)), "v.mul") &&
      al_equal(al_str(xaAirInstOp(i2)), "v.broadcast") &&
      al_equal(al_str(xaAirInstOp(i3)), "v.div") &&
      (xaListLen(a0) === 1n) &&
      al_eq(xaAirVOpTag(head(a0)), sym("var")) &&
      (xaListLen(a1) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, a1)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, a1)), sym("var")) &&
      (xaListLen(a2) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, a2)), sym("imm-type")) &&
      al_truthy(xaAirTypeEqP(xaAirVOpArg1(nth(0n, a2)), v2ty)) &&
      al_eq(xaAirVOpTag(nth(1n, a2)), sym("var")) &&
      al_equal(al_str(xaAirVOpType(nth(1n, a2), vt)), "f64") &&
      (xaListLen(a3) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, a3)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, a3)), sym("var")))) {
      const vx = xaAirVOpArg1(head(a0));
      const num = xaAirVOpArg1(nth(1n, a2));
      if ((((al_equal(xaAirVOpArg1(nth(0n, a1)), vx) && al_equal(xaAirVOpArg1(nth(1n, a1)), sq)) ||
          (al_equal(xaAirVOpArg1(nth(0n, a1)), sq) && al_equal(xaAirVOpArg1(nth(1n, a1)), vx))) &&
        al_equal(xaAirVOpArg1(nth(0n, a3)), dn) &&
        al_equal(xaAirVOpArg1(nth(1n, a3)), mp))) {
        return [k, al_wrap((k + 3n)), vx, num, dv, sq, mp, dn];
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

// local
function xaAirR16a4UsesBeforeP(us: unknown, lim: bigint): boolean {
  if ((us === null)) {
    return null;
  } else if ((head(us) <= lim)) {
    return true;
  } else {
    return xaAirR16a4UsesBeforeP(tail(us), lim);
  }
}

/** Find next pair of widenable adjacent 128-bit chains `(c1 c2)` in `iv` starting at `i`. */
// local
function xaAirR16a4FindPair(iv: readonly unknown[], i: bigint, n: bigint, um: unknown, extM: unknown, vt: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const c1 = xaAirR16a4MatchCh(iv, i, n, vt);
    if (((c1 === null) ||
      (!(al_truthy(xaAirR16dsOneUseP(nth(5n, c1), um, extM)))) ||
      (!(al_truthy(xaAirR16dsOneUseP(nth(6n, c1), um, extM)))) ||
      (!(al_truthy(xaAirR16dsOneUseP(nth(7n, c1), um, extM)))))) {
      return xaAirR16a4FindPair(iv, al_wrap((i + 1n)), n, um, extM, vt);
    } else {
      const k2 = xaAirR16dsFindVsqrt(iv, al_wrap((nth(1n, c1) + 1n)), n);
      if (((k2 < 0n) || (al_wrap((k2 - nth(1n, c1))) > 32n))) {
        return xaAirR16a4FindPair(iv, al_wrap((nth(1n, c1) + 1n)), n, um, extM, vt);
      } else {
        const c2 = xaAirR16a4MatchCh(iv, k2, n, vt);
        if (((!(c2 === null)) &&
          al_equal(nth(3n, c1), nth(3n, c2)) &&
          (!(al_truthy(xaAirR16a4UsesBeforeP((um.get(nth(4n, c1)) ?? null), nth(1n, c2))))) &&
          al_truthy(xaAirR16dsOneUseP(nth(5n, c2), um, extM)) &&
          al_truthy(xaAirR16dsOneUseP(nth(6n, c2), um, extM)) &&
          al_truthy(xaAirR16dsOneUseP(nth(7n, c2), um, extM)))) {
          return cons(c1, c2);
        } else {
          return xaAirR16a4FindPair(iv, al_wrap((nth(1n, c1) + 1n)), n, um, extM, vt);
        }
      }
    }
  }
}

// local
function xaAirR16a4WidenOne(iv: readonly unknown[], c1: unknown, c2: unknown, vt: unknown, taken: unknown): unknown {
  const k1 = nth(0n, c1);
  const k2 = nth(0n, c2);
  const v4ty = [sym("vec"), "f64", 4n];
  const v2ty = [sym("vec"), "f64", 2n];
  const ypk = xaAirOptLoopFreshBlk("_a4pk_", "", k2, vt, taken);
  const t1 = mapPut(taken, ypk, true);
  const ysq = xaAirOptLoopFreshBlk("_a4sq_", "", k2, vt, t1);
  const t2 = mapPut(t1, ysq, true);
  const ymp = xaAirOptLoopFreshBlk("_a4mp_", "", k2, vt, t2);
  const t3 = mapPut(t2, ymp, true);
  const ydn = xaAirOptLoopFreshBlk("_a4dn_", "", k2, vt, t3);
  const t4 = mapPut(t3, ydn, true);
  const ydv = xaAirOptLoopFreshBlk("_a4dv_", "", k2, vt, t4);
  const t5 = mapPut(t4, ydv, true);
  const i8 = [
    xaAirMkInst(
      [[ypk, v4ty]],
      "v.pack",
      [[sym("imm-type"), v4ty], [sym("var"), nth(2n, c1)], [sym("var"), nth(2n, c2)]],
      null,
      null,
      null
    ),
    xaAirMkInst([[ysq, v4ty]], "v.sqrt", [[sym("var"), ypk]], null, null, null),
    xaAirMkInst([[ymp, v4ty]], "v.mul", [[sym("var"), ypk], [sym("var"), ysq]], null, null, null),
    xaAirMkInst(
      [[ydn, v4ty]],
      "v.broadcast",
      [[sym("imm-type"), v4ty], [sym("var"), nth(3n, c1)]],
      null,
      null,
      null
    ),
    xaAirMkInst([[ydv, v4ty]], "v.div", [[sym("var"), ydn], [sym("var"), ymp]], null, null, null),
    xaAirMkInst(
      [[nth(4n, c1), v2ty]],
      "v.extract",
      [[sym("imm-type"), v2ty], [sym("var"), ydv], [sym("imm-i"), 0n]],
      null,
      null,
      null
    ),
    xaAirMkInst(
      [[nth(4n, c2), v2ty]],
      "v.extract",
      [[sym("imm-type"), v2ty], [sym("var"), ydv], [sym("imm-i"), 1n]],
      null,
      null,
      null
    ),
    xaAirMkInst(null, "v.zeroupper", null, null, null, null)
  ];
  const delM = mapPut(mapPut(mapPut(mapPut(mapPut(mapPut(mapPut(new Map(), k1, true), al_wrap((k1 + 1n)), true), al_wrap((k1 + 2n)), true), al_wrap((k1 + 3n)), true), al_wrap((k2 + 1n)), true), al_wrap((k2 + 2n)), true), al_wrap((k2 + 3n)), true);
  return cons(xaAirR16dsPackD2Emit(iv, 0n, al_len(iv), delM, mapPut(new Map(), k2, i8), null), t5);
}

// local
function xaAirR16a4WidenIv(iv: readonly unknown[], extM: unknown, vt: unknown, taken: unknown, rem: bigint, cnt: bigint): unknown {
  if ((rem <= 0n)) {
    return [iv, taken, cnt];
  } else {
    const sc = xaAirR16dsScanBlk(iv, 0n, al_len(iv), new Map(), new Map(), 0n, 0n);
    const pr = xaAirR16a4FindPair(iv, 0n, al_len(iv), nth(1n, sc), extM, vt);
    if ((pr === null)) {
      return [iv, taken, cnt];
    } else {
      const r = xaAirR16a4WidenOne(iv, head(pr), tail(pr), vt, taken);
      return xaAirR16a4WidenIv(head(r), extM, vt, tail(r), al_wrap((rem - 1n)), al_wrap((cnt + 1n)));
    }
  }
}

/** Collision-free fresh renaming of every SSA var defined in `ps`/`iv` via `xa-air-opt-loop-fresh-blk`! */
// local
function xaAirR16a4RenPs(ps: unknown, sfx: string, idx: bigint, vt: unknown, taken: unknown, sm: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return [reverse(acc), sm, taken];
  } else {
    const p = head(ps);
    const nm = xaAirVParamName(p);
    const nn = xaAirOptLoopFreshBlk((nm + sfx), "", idx, vt, taken);
    return xaAirR16a4RenPs(tail(ps), sfx, al_wrap((idx + 1n)), vt, mapPut(taken, nn, true), mapPut(sm, nm, [sym("var"), nn]), cons([nn, xaAirVParamType(p), xaAirVParamFacts(p)], acc));
  }
}

// local
function xaAirR16a4RenDs(ds: unknown, sfx: string, idx: bigint, vt: unknown, taken: unknown, sm: unknown, acc: unknown): unknown {
  if ((ds === null)) {
    return [reverse(acc), sm, taken];
  } else {
    const d = head(ds);
    const nm = xaAirVDstName(d);
    const nn = xaAirOptLoopFreshBlk((nm + sfx), "", idx, vt, taken);
    return xaAirR16a4RenDs(tail(ds), sfx, al_wrap((idx + 1n)), vt, mapPut(taken, nn, true), mapPut(sm, nm, [sym("var"), nn]), cons([nn, xaAirVDstType(d)], acc));
  }
}

// local
function xaAirR16a4RenIv(iv: readonly unknown[], i: bigint, n: bigint, sfx: string, vt: unknown, taken: unknown, sm: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return [xaAirListToVec(reverse(acc)), sm, taken];
  } else {
    const ins = al_vec_ref(iv, i);
    const as1 = xaAirOptSubstOps(xaAirInstArgs(ins), sm, null);
    const dr = xaAirR16a4RenDs(xaAirInstDsts(ins), sfx, i, vt, taken, sm, null);
    return xaAirR16a4RenIv(iv, al_wrap((i + 1n)), n, sfx, vt, nth(2n, dr), nth(1n, dr), cons(
      xaAirMkInst(
        nth(0n, dr),
        xaAirInstOp(ins),
        as1,
        xaAirInstFacts(ins),
        xaAirInstSrc(ins),
        xaAirInstAttrs(ins)
      ),
      acc
    ));
  }
}

// local
function xaAirR16a4RenRef(ref: unknown, oldNm: string, newNm: string, sm: unknown): unknown {
  const tnm = xaAirR16RefNm(ref);
  const as1 = xaAirOptSubstOps(xaAirR16RefArgs(ref), sm, null);
  return [sym("blk-ref"), (al_equal(tnm, oldNm) ? newNm : tnm), as1];
}

// local
function xaAirR16a4Pvars(ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    return xaAirR16a4Pvars(tail(ps), cons([sym("var"), xaAirVParamName(head(ps))], acc));
  }
}

/** Dual-dispatch 3-block tail-loop `(entry -> br exit body, body -> jump entry)` behind `lv-avx2`! */
export function xaAirOptR16Avx2DivsqrtFn(fn: unknown): unknown {
  const blks = xaAirFnBlocks(fn);
  const nb = al_len(blks);
  const at = xaAirFnAttrs(fn);
  if (((!al_truthy(xaAirOptLoopEnabledP(fn))) ||
    (!(nb === 3n)) ||
    al_truthy(xaAirVHasAttrP(at, "opt-size")) ||
    al_truthy(xaAirVHasAttrP(at, "wproof-body")) ||
    al_truthy(xaAirVHasAttrP(at, "ffi-export")) ||
    al_truthy(xaAirOptLvAvx2P(fn)))) {
    return fn;
  } else {
    const b0 = al_vec_ref(blks, 0n);
    const b1 = al_vec_ref(blks, 1n);
    const b2 = al_vec_ref(blks, 2n);
    const t0 = xaAirBlkTerm(b0);
    const t1 = xaAirBlkTerm(b1);
    const t2 = xaAirBlkTerm(b2);
    if ((!((!(t0 === null)) &&
      al_equal(al_str(xaAirTermOp(t0)), "br") &&
      (xaListLen(xaAirTermArgs(t0)) === 3n) &&
      (!(t1 === null)) &&
      al_equal(al_str(xaAirTermOp(t1)), "ret") &&
      (al_len(xaAirBlkInsts(b1)) === 0n) &&
      (!(t2 === null)) &&
      al_equal(al_str(xaAirTermOp(t2)), "jump") &&
      (xaListLen(xaAirTermArgs(t2)) === 1n) &&
      al_equal(xaAirR16RefNm(nth(1n, xaAirTermArgs(t0))), al_str(xaAirBlkName(b1))) &&
      al_equal(xaAirR16RefNm(nth(2n, xaAirTermArgs(t0))), al_str(xaAirBlkName(b2))) &&
      (xaAirBlkParams(b1) === null) &&
      (xaAirBlkParams(b2) === null) &&
      al_equal(xaAirR16RefNm(head(xaAirTermArgs(t2))), al_str(xaAirBlkName(b0)))))) {
      return fn;
    } else {
      const vt = xaAirFnValtbl(fn);
      const bi = xaAirFnBlkidx(fn);
      const extM = xaAirR16dsExtUses(blks, 0n, nb, 2n, new Map());
      const wr = xaAirR16a4WidenIv(xaAirBlkInsts(b2), extM, vt, bi, 8n, 0n);
      if ((nth(2n, wr) < 1n)) {
        return fn;
      } else {
        const tk0 = nth(1n, wr);
        const hnm = al_str(xaAirBlkName(b0));
        const hs2 = xaAirOptLoopFreshBlk("_a4s2_", "", 0n, vt, tk0);
        const tk1 = mapPut(tk0, hs2, true);
        const ha4 = xaAirOptLoopFreshBlk("_a4h_", "", 0n, vt, tk1);
        const tk2 = mapPut(tk1, ha4, true);
        const ba4 = xaAirOptLoopFreshBlk("_a4b_", "", 0n, vt, tk2);
        const tk3 = mapPut(tk2, ba4, true);
        const ea4 = xaAirOptLoopFreshBlk("_a4e_", "", 0n, vt, tk3);
        const tk4 = mapPut(tk3, ea4, true);
        const hx = xaAirOptLoopFreshBlk("_a4hx_", "", 0n, vt, tk4);
        const tk5 = mapPut(tk4, hx, true);
        const ps0 = xaAirBlkParams(b0);
        const pv0 = xaAirR16a4Pvars(ps0, null);
        const rH0 = xaAirR16a4RenPs(ps0, "_s2_", 0n, vt, tk5, new Map(), null);
        const rH0i = xaAirR16a4RenIv(xaAirBlkInsts(b0), 0n, al_len(xaAirBlkInsts(b0)), "_s2_", vt, nth(2n, rH0), nth(1n, rH0), null);
        const smS2 = nth(1n, rH0i);
        const tk6 = nth(2n, rH0i);
        const bHs2 = xaAirMkBlk(
          1n,
          hs2,
          nth(0n, rH0),
          nth(0n, rH0i),
          xaAirMkTerm(
            "br",
            [
              head(xaAirOptSubstOps([nth(0n, xaAirTermArgs(t0))], smS2, null)),
              nth(1n, xaAirTermArgs(t0)),
              nth(2n, xaAirTermArgs(t0))
            ],
            xaAirTermSrc(t0),
            xaAirTermAttrs(t0)
          ),
          xaAirBlkAttrs(b0)
        );
        const bE1 = xaAirMkBlk(
          2n,
          xaAirBlkName(b1),
          null,
          xaAirBlkInsts(b1),
          xaAirMkTerm(
            "ret",
            xaAirOptSubstOps(xaAirTermArgs(t1), smS2, null),
            xaAirTermSrc(t1),
            xaAirTermAttrs(t1)
          ),
          xaAirBlkAttrs(b1)
        );
        const rB2 = xaAirR16a4RenIv(xaAirBlkInsts(b2), 0n, al_len(xaAirBlkInsts(b2)), "_s2_", vt, tk6, smS2, null);
        const tk7 = nth(2n, rB2);
        const bB2 = xaAirMkBlk(
          3n,
          xaAirBlkName(b2),
          null,
          nth(0n, rB2),
          xaAirMkTerm(
            "jump",
            [xaAirR16a4RenRef(head(xaAirTermArgs(t2)), hnm, hs2, nth(1n, rB2))],
            xaAirTermSrc(t2),
            xaAirTermAttrs(t2)
          ),
          xaAirBlkAttrs(b2)
        );
        const rHa = xaAirR16a4RenPs(ps0, "_a4_", 0n, vt, tk7, new Map(), null);
        const rHai = xaAirR16a4RenIv(xaAirBlkInsts(b0), 0n, al_len(xaAirBlkInsts(b0)), "_a4_", vt, nth(2n, rHa), nth(1n, rHa), null);
        const smA4 = nth(1n, rHai);
        const tk8 = nth(2n, rHai);
        const bHa4 = xaAirMkBlk(
          4n,
          ha4,
          nth(0n, rHa),
          nth(0n, rHai),
          xaAirMkTerm(
            "br",
            [
              head(xaAirOptSubstOps([nth(0n, xaAirTermArgs(t0))], smA4, null)),
              [sym("blk-ref"), ea4, null],
              [sym("blk-ref"), ba4, null]
            ],
            xaAirTermSrc(t0),
            xaAirTermAttrs(t0)
          ),
          xaAirBlkAttrs(b0)
        );
        const bEa4 = xaAirMkBlk(
          5n,
          ea4,
          null,
          [xaAirMkInst(null, "v.zeroupper", null, null, null, null)],
          xaAirMkTerm(
            "ret",
            xaAirOptSubstOps(xaAirTermArgs(t1), smA4, null),
            xaAirTermSrc(t1),
            xaAirTermAttrs(t1)
          ),
          null
        );
        const rBa = xaAirR16a4RenIv(nth(0n, wr), 0n, al_len(nth(0n, wr)), "_a4_", vt, tk8, smA4, null);
        const bBa4 = xaAirMkBlk(
          6n,
          ba4,
          null,
          nth(0n, rBa),
          xaAirMkTerm(
            "jump",
            [xaAirR16a4RenRef(head(xaAirTermArgs(t2)), hnm, ha4, nth(1n, rBa))],
            xaAirTermSrc(t2),
            xaAirTermAttrs(t2)
          ),
          xaAirBlkAttrs(b2)
        );
        const bSel = xaAirMkBlk(
          0n,
          hnm,
          ps0,
          [xaAirMkInst([[hx, "b1"]], "l.cpu.has", [[sym("imm-sym"), "avx2-fma"]], null, null, null)],
          xaAirMkTerm(
            "br",
            [[sym("var"), hx], [sym("blk-ref"), ha4, pv0], [sym("blk-ref"), hs2, pv0]],
            null,
            null
          ),
          ["lv-avx2"]
        );
        return xaAirOptLvAvx2Eff(xaAirOptRebuildFn(fn, [bSel, bHs2, bE1, bB2, bHa4, bEa4, bBa4]));
      }
    }
  }
}

export function xaAirOptR16F64DivsqrtSlpFn(fn: unknown): unknown {
  if (((!al_truthy(xaAirOptLoopEnabledP(fn))) ||
    al_truthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "opt-size")) ||
    al_truthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "wproof-body")))) {
    return fn;
  } else {
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    const r = xaAirR16dsBlks(blks, 0n, nb, xaAirFnValtbl(fn), new Map(), null, null);
    if ((!al_truthy(tail(r)))) {
      return fn;
    } else {
      return xaAirOptR16Avx2DivsqrtFn(xaAirOptLCfgDce(xaAirOptRebuildFn(fn, head(r))));
    }
  }
}

// local
function xaAirR16RefNm(ref: unknown): unknown {
  if (al_eq(xaAirVOpTag(ref), sym("blk-ref"))) {
    return al_str(xaAirVOpArg1(ref));
  } else {
    return "";
  }
}

// local
function xaAirR16RefArgs(ref: unknown): unknown {
  if (al_eq(xaAirVOpTag(ref), sym("blk-ref"))) {
    return xaAirVOpArg2(ref);
  } else {
    return null;
  }
}

/** Direct AIR-L text wrapper for `xa-air-opt-r16-f64-divsqrt-slp-fn` (used by unit tests). */
export function xaAirOptR16F64DivsqrtSlpText(txt: string): string {
  const pr = xaAirParseStr(txt);
  if ((head(pr) === null)) {
    throw new Error(tail(pr));
  } else {
    const m = tail(pr);
    const fns = xaAirModFuncs(m);
    return xaAirPrintMod(xaAirMkMod(xaAirModName(m), xaAirModData(m), xaAirR16dsMapFns(fns, null), xaAirModAttrs(m)));
  }
}

// local
function xaAirR16dsMapFns(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    return xaAirR16dsMapFns(tail(fns), cons(xaAirOptR16F64DivsqrtSlpFn(head(fns)), acc));
  }
}

