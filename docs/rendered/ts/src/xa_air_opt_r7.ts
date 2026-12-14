// [Alien pure view (ts) | 226 fns, 0 structs | 0 effectful]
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
function al_map_fold(fn: any, init: any, m: any): any { // unordered fold calling fn(acc, k, v) for each entry
  if (typeof fn !== "function") throw new TypeError("map-fold: expected function");
  if (!(m instanceof Map)) throw new TypeError("map-fold: expected map");
  let acc = init;
  for (const [k, v] of m.entries()) acc = fn(acc, k, v);
  return acc;
}
function al_div(a: any, b: any): any { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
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
  if (((rem <= 0n) || (budget <= 0n) || (nb > 4800n))) {
    return fn;
  } else {
    const h1 = xaAirOptLlFindSiteEx(
      0n,
      nb,
      xaAirFnName(fn),
      xaAirFnRets(fn),
      ceff,
      blocks,
      xaAirFnValtbl(fn),
      cands,
      budget,
      5200n,
      true
    );
    const hit = (
      (!(h1 === null))
        ? h1
        : xaAirOptLlFindSiteEx(
          0n,
          nb,
          xaAirFnName(fn),
          xaAirFnRets(fn),
          ceff,
          blocks,
          xaAirFnValtbl(fn),
          cands,
          budget,
          5200n,
          null
        )
    );
    if ((hit === null)) {
      return fn;
    } else {
      return xaAirR16ilLoop(xaAirOptLlApplyPub(fn, hit), cands, al_wrap((rem - 1n)), al_wrap((budget - nth(4n, hit))));
    }
  }
}

/** Per-function R16 leaf-pwf inline task (order-preserving `pmap-vec` worker for >= 8 fns). */
// local
function xaAirR16ilOne(fn: unknown, ptwM: unknown, cands: unknown): unknown {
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
  const f1 = (al_truthy(ok) ? xaAirR16ilLoop(fn, cands, 64n, 4800n) : fn);
  if (al_eq(f1, fn)) {
    return fn;
  } else {
    return xaAirOptLCfgDce(xaAirOptR5StrideBceFn(xaAirOptR6VecLenOptFn(f1)));
  }
}

// local
function xaAirR16ilParTask(t0: unknown): unknown {
  return xaAirR16ilOne(nth(0n, t0), nth(1n, t0), nth(2n, t0));
}

// local
function xaAirR16ilMkTasks(fns: unknown, ptwM: unknown, cands: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaAirR16ilMkTasks(tail(fns), ptwM, cands, cons([head(fns), ptwM, cands], acc));
  }
}

// local
function xaAirR16ilMap(fns: unknown, ptwM: unknown, cands: unknown, acc: unknown): unknown {
  if (((acc === null) && (xaListLen(fns) >= 8n))) {
    return xaBeX64VecToList(pmapVec(xaAirR16ilParTask, xaAirR16ilMkTasks(fns, ptwM, cands, null)));
  } else if ((fns === null)) {
    return reverse(acc);
  } else {
    return xaAirR16ilMap(tail(fns), ptwM, cands, cons(xaAirR16ilOne(head(fns), ptwM, cands), acc));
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
  } else if (delM.has(i)) {
    return xaAirR16dsPackD2Emit(iv, al_wrap((i + 1n)), n, delM, repM, acc);
  } else if (repM.has(i)) {
    return xaAirR16dsPackD2Emit(iv, al_wrap((i + 1n)), n, delM, repM, xaAppendFast(reverse((repM.get(i) ?? null)), acc));
  } else {
    return xaAirR16dsPackD2Emit(iv, al_wrap((i + 1n)), n, delM, repM, cons(al_vec_ref(iv, i), acc));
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

/** Rewrite one `len-lin` peer term list `(c v) ...` through SSA renaming map `sm`. */
// local
function xaAirR16a4RenLlTerms(terms: unknown, sm: unknown, acc: unknown): unknown {
  if ((terms === null)) {
    return reverse(acc);
  } else {
    const tm = head(terms);
    const v = nth(1n, tm);
    const r = (sm.get(v) ?? null);
    const v1 = ((pairp(r) && al_eq(head(r), sym("var"))) ? head(tail(r)) : v);
    return xaAirR16a4RenLlTerms(tail(terms), sm, cons([nth(0n, tm), v1], acc));
  }
}

/** Rewrite peer-referencing facts (`len-of` and `len-lin`) through SSA renaming map `sm`. */
// local
function xaAirR16a4RenFact(f: unknown, sm: unknown): unknown {
  if ((!pairp(f))) {
    return f;
  } else if ((al_equal(head(f), "len-of") && pairp(tail(f)))) {
    const r = (sm.get(nth(1n, f)) ?? null);
    if ((pairp(r) && al_eq(head(r), sym("var")))) {
      return ["len-of", head(tail(r))];
    } else {
      return f;
    }
  } else if ((al_equal(head(f), "len-lin") && pairp(tail(f)) && pairp(tail(tail(f))))) {
    return cons("len-lin", cons(nth(1n, f), xaAirR16a4RenLlTerms(tail(tail(f)), sm, null)));
  } else {
    return f;
  }
}

/** Rewrite every fact in `fs` through SSA renaming map `sm`. */
// local
function xaAirR16a4RenFacts(fs: unknown, sm: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return reverse(acc);
  } else {
    return xaAirR16a4RenFacts(tail(fs), sm, cons(xaAirR16a4RenFact(head(fs), sm), acc));
  }
}

/** Rewrite operands in `ops` through `sm`, including `imm-fact` payloads (`h.refine`). */
// local
function xaAirR16a4RenOps(ops: unknown, sm: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return reverse(acc);
  } else {
    const op = head(ops);
    const op1 = (
      al_eq(xaAirVOpTag(op), sym("imm-fact"))
        ? [sym("imm-fact"), xaAirR16a4RenFact(xaAirVOpArg1(op), sm)]
        : xaAirOptSubstOp(op, sm)
    );
    return xaAirR16a4RenOps(tail(ops), sm, cons(op1, acc));
  }
}

/** Pass 1 of parameter renaming: allocate fresh names and populate `sm` for all parameters first. */
// local
function xaAirR16a4RenPsNames(ps: unknown, sfx: string, idx: bigint, vt: unknown, taken: unknown, sm: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return [reverse(acc), sm, taken];
  } else {
    const p = head(ps);
    const nm = xaAirVParamName(p);
    const nn = xaAirOptLoopFreshBlk((nm + sfx), "", idx, vt, taken);
    return xaAirR16a4RenPsNames(tail(ps), sfx, al_wrap((idx + 1n)), vt, mapPut(taken, nn, true), mapPut(sm, nm, [sym("var"), nn]), cons([nn, xaAirVParamType(p), xaAirVParamFacts(p)], acc));
  }
}

/** Pass 2 of parameter renaming: rewrite every parameter's relational facts through the complete `sm`. */
// local
function xaAirR16a4RenPsFacts(ps: unknown, sm: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const p = head(ps);
    const fs = nth(2n, p);
    return xaAirR16a4RenPsFacts(tail(ps), sm, cons([nth(0n, p), nth(1n, p), ((fs === null) ? null : xaAirR16a4RenFacts(fs, sm, null))], acc));
  }
}

/** Collision-free fresh renaming of every SSA var defined in `ps`/`iv` (including `len-of`/`len-lin` facts). */
// local
function xaAirR16a4RenPs(ps: unknown, sfx: string, idx: bigint, vt: unknown, taken: unknown, sm: unknown, acc: unknown): unknown {
  const r1 = xaAirR16a4RenPsNames(ps, sfx, idx, vt, taken, sm, acc);
  return [xaAirR16a4RenPsFacts(nth(0n, r1), nth(1n, r1), null), nth(1n, r1), nth(2n, r1)];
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
    const as1 = xaAirR16a4RenOps(xaAirInstArgs(ins), sm, null);
    const fs0 = xaAirInstFacts(ins);
    const fs1 = ((fs0 === null) ? null : xaAirR16a4RenFacts(fs0, sm, null));
    const dr = xaAirR16a4RenDs(xaAirInstDsts(ins), sfx, i, vt, taken, sm, null);
    return xaAirR16a4RenIv(iv, al_wrap((i + 1n)), n, sfx, vt, nth(2n, dr), nth(1n, dr), cons(
      xaAirMkInst(nth(0n, dr), xaAirInstOp(ins), as1, fs1, xaAirInstSrc(ins), xaAirInstAttrs(ins)),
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
    al_truthy(xaAirVHasAttrP(at, "no-loop-vec")) ||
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
  const at = xaAirFnAttrs(fn);
  if (((!al_truthy(xaAirOptLoopEnabledP(fn))) ||
    al_truthy(xaAirVHasAttrP(at, "no-loop-vec")) ||
    al_truthy(xaAirVHasAttrP(at, "opt-size")) ||
    al_truthy(xaAirVHasAttrP(at, "wproof-body")))) {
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

/** True when `blk` has zero calls and is neither `handler` nor already `cold` nor a `loop-header`. */
// local
function xaAirR17hlPlainBlkP(blk: unknown): boolean {
  const at = xaAirBlkAttrs(blk);
  return (
    al_bool((!(al_truthy(xaAirVHasAttrP(at, "handler"))))) &&
    (
      al_bool((!(al_truthy(xaAirVHasAttrP(at, "cold"))))) &&
      al_bool((!(al_truthy(xaAirVHasAttrP(at, "loop-header")))))
    )
  );
}

// local
function xaAirR17hlNoCallP(iv: readonly unknown[], i: bigint, n: bigint): boolean {
  if ((i >= n)) {
    return true;
  } else if (al_truthy(xaAirVAnyCallOpP(al_str(xaAirInstOp(al_vec_ref(iv, i)))))) {
    return null;
  } else {
    return xaAirR17hlNoCallP(iv, al_wrap((i + 1n)), n);
  }
}

/** Tail-recursive 1..3-hop hot-continuation cost check: returns total insts to `hbid` (`<= 10`) or -1. */
// local
function xaAirR17hlHotCostWl(wl: unknown, hbid: bigint, blks: readonly unknown[], bi: unknown, lset: unknown): bigint {
  if ((wl === null)) {
    return -1n;
  } else {
    const it = head(wl);
    const bid = nth(0n, it);
    const hops = nth(1n, it);
    const acc = nth(2n, it);
    const rest = tail(wl);
    if ((bid === hbid)) {
      return acc;
    } else if (((hops <= 0n) || (acc > 10n) || (!lset.has(bid)))) {
      return xaAirR17hlHotCostWl(rest, hbid, blks, bi, lset);
    } else {
      const blk = al_vec_ref(blks, bid);
      const iv = xaAirBlkInsts(blk);
      const ni = al_len(iv);
      const tm = xaAirBlkTerm(blk);
      const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
      const tas = ((tm === null) ? null : xaAirTermArgs(tm));
      if (((ni > 6n) ||
        (!al_truthy(xaAirR17hlPlainBlkP(blk))) ||
        (!(al_truthy(xaAirR17hlNoCallP(iv, 0n, ni)))))) {
        return xaAirR17hlHotCostWl(rest, hbid, blks, bi, lset);
      } else if ((al_equal(top, "jump") &&
        (xaListLen(tas) === 1n) &&
        al_eq(xaAirVOpTag(head(tas)), sym("blk-ref")))) {
        const ti = (bi.get(al_str(xaAirVOpArg1(head(tas)))) ?? null);
        return xaAirR17hlHotCostWl(((ti === null) ? rest : cons([ti, al_wrap((hops - 1n)), al_wrap((acc + ni))], rest)), hbid, blks, bi, lset);
      } else if ((al_equal(top, "br") &&
        (xaListLen(tas) === 3n) &&
        al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")) &&
        al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref")))) {
        const t1 = (bi.get(al_str(xaAirVOpArg1(nth(1n, tas)))) ?? null);
        const t2 = (bi.get(al_str(xaAirVOpArg1(nth(2n, tas)))) ?? null);
        const w1 = ((t2 === null) ? rest : cons([t2, al_wrap((hops - 1n)), al_wrap((acc + ni))], rest));
        const w2 = ((t1 === null) ? w1 : cons([t1, al_wrap((hops - 1n)), al_wrap((acc + ni))], w1));
        return xaAirR17hlHotCostWl(w2, hbid, blks, bi, lset);
      } else {
        return xaAirR17hlHotCostWl(rest, hbid, blks, bi, lset);
      }
    }
  }
}

// local
function xaAirR17hlHotCost(bid: bigint, hbid: bigint, blks: readonly unknown[], bi: unknown, lset: unknown, hops: bigint, acc: bigint): bigint {
  return xaAirR17hlHotCostWl([[bid, hops, acc]], hbid, blks, bi, lset);
}

/** Collect total instructions reachable from `wl` inside `lset` (stopping at `hbid` and `hot-bid`), up to `fuel` blocks. */
// local
function xaAirR17hlColdSub(wl: unknown, hbid: bigint, hotBid: bigint, blks: readonly unknown[], bi: unknown, lset: unknown, seen: unknown, tot: bigint, fuel: bigint): unknown {
  if (((wl === null) || (fuel <= 0n))) {
    return cons(tot, seen);
  } else {
    const b = head(wl);
    if (((b === hbid) || (b === hotBid) || (!lset.has(b)) || seen.has(b))) {
      return xaAirR17hlColdSub(tail(wl), hbid, hotBid, blks, bi, lset, seen, tot, fuel);
    } else {
      const blk = al_vec_ref(blks, b);
      const iv = xaAirBlkInsts(blk);
      const tm = xaAirBlkTerm(blk);
      const tgs = ((tm === null) ? null : xaAirR3dbTargs(xaAirTermArgs(tm), bi, null));
      return xaAirR17hlColdSub(xaRevPrepend(tgs, tail(wl)), hbid, hotBid, blks, bi, lset, mapPut(seen, b, true), al_wrap((tot + al_len(iv))), al_wrap((fuel - 1n)));
    }
  }
}

/** True when every predecessor of `b` is inside `sub-m` (so marking `b` cold affects no hot path outside `cold-root`). */
// local
function xaAirR17hlAllIn(ps: unknown, subM: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if (subM.has(head(ps))) {
    return xaAirR17hlAllIn(tail(ps), subM);
  } else {
    return null;
  }
}

/** Fixed-point filter of `sub-m`: keep `cold-root` plus every block in `sub-m` whose predecessors all lie in `owned-m`. */
// local
function xaAirR17hlGrowOwned(ks: unknown, predsM: unknown, ownedM: unknown, chg: unknown): unknown {
  if ((ks === null)) {
    return cons(ownedM, chg);
  } else {
    const b = head(ks);
    if (((!ownedM.has(b)) && al_truthy(xaAirR17hlAllIn((predsM.get(b) ?? null), ownedM)))) {
      return xaAirR17hlGrowOwned(tail(ks), predsM, mapPut(ownedM, b, true), true);
    } else {
      return xaAirR17hlGrowOwned(tail(ks), predsM, ownedM, chg);
    }
  }
}

// local
function xaAirR17hlOwnedFix(ks: unknown, predsM: unknown, ownedM: unknown, rem: bigint): unknown {
  if ((rem <= 0n)) {
    return ownedM;
  } else {
    const r = xaAirR17hlGrowOwned(ks, predsM, ownedM, null);
    if ((!al_truthy(tail(r)))) {
      return head(r);
    } else {
      return xaAirR17hlOwnedFix(ks, predsM, head(r), al_wrap((rem - 1n)));
    }
  }
}

// local
function xaAirR17hlMarkM(ks: unknown, blks: readonly unknown[], coldM: unknown): unknown {
  if ((ks === null)) {
    return coldM;
  } else {
    const b = head(ks);
    const blk = al_vec_ref(blks, b);
    return xaAirR17hlMarkM(tail(ks), blks, (((b > 0n) && al_truthy(xaAirR17hlPlainBlkP(blk))) ? mapPut(coldM, b, true) : coldM));
  }
}

// local
function xaAirR17hlTryArm(b: bigint, hotBid: bigint, coldBid: bigint, hbid: bigint, blks: readonly unknown[], bi: unknown, predsM: unknown, lset: unknown, hm: unknown, coldM: unknown): unknown {
  const ps = (predsM.get(coldBid) ?? null);
  const hc = (
    ((!(b === hbid)) &&
      (!hm.has(b)) &&
      (!hm.has(coldBid)) &&
      (!hm.has(hotBid)) &&
      lset.has(hotBid) &&
      lset.has(coldBid) &&
      pairp(ps) &&
      (tail(ps) === null) &&
      (head(ps) === b) &&
      (!(coldBid === hbid)) &&
      (!(coldBid === b)) &&
      al_truthy(xaAirR17hlPlainBlkP(al_vec_ref(blks, coldBid))))
      ? xaAirR17hlHotCost(hotBid, hbid, blks, bi, lset, 3n, 0n)
      : -1n
  );
  if (((hc < 0n) || (hc > 10n))) {
    return coldM;
  } else {
    const sr = xaAirR17hlColdSub([coldBid], hbid, hotBid, blks, bi, lset, new Map(), 0n, 32n);
    const ctot = head(sr);
    const subM = tail(sr);
    if (((ctot < 18n) || (ctot < al_wrap((al_wrap((hc + 1n)) * 2n))))) {
      return coldM;
    } else {
      const owned = xaAirR17hlOwnedFix(mapKeys(subM), predsM, mapPut(new Map(), coldBid, true), 12n);
      return xaAirR17hlMarkM(mapKeys(owned), blks, coldM);
    }
  }
}

// local
function xaAirR17hlScanLoop(bids: unknown, hbid: bigint, blks: readonly unknown[], bi: unknown, predsM: unknown, lset: unknown, hm: unknown, coldM: unknown): unknown {
  if ((bids === null)) {
    return coldM;
  } else {
    const b = head(bids);
    const blk = al_vec_ref(blks, b);
    const tm = xaAirBlkTerm(blk);
    const tas = ((tm === null) ? null : xaAirTermArgs(tm));
    if (((tm === null) ||
      (!(al_equal(al_str(xaAirTermOp(tm)), "br"))) ||
      (!(xaListLen(tas) === 3n)) ||
      (!(al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")))) ||
      (!(al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref")))) ||
      coldM.has(b))) {
      return xaAirR17hlScanLoop(tail(bids), hbid, blks, bi, predsM, lset, hm, coldM);
    } else {
      const t1 = (bi.get(al_str(xaAirVOpArg1(nth(1n, tas)))) ?? null);
      const t2 = (bi.get(al_str(xaAirVOpArg1(nth(2n, tas)))) ?? null);
      const m1 = (
        ((t1 === null) || (t2 === null) || (t1 === t2))
          ? coldM
          : xaAirR17hlTryArm(b, t1, t2, hbid, blks, bi, predsM, lset, hm, coldM)
      );
      const m2 = (
        ((t1 === null) || (t2 === null) || (t1 === t2) || (!(al_eq(m1, coldM))))
          ? m1
          : xaAirR17hlTryArm(b, t2, t1, hbid, blks, bi, predsM, lset, hm, m1)
      );
      return xaAirR17hlScanLoop(tail(bids), hbid, blks, bi, predsM, lset, hm, m2);
    }
  }
}

// local
function xaAirR17hlLoops(hs: unknown, hm: unknown, blks: readonly unknown[], bi: unknown, predsM: unknown, rn: unknown, coldM: unknown): unknown {
  if ((hs === null)) {
    return coldM;
  } else {
    const h = head(hs);
    const backs = (hm.get(h) ?? null);
    const lset = xaAirOptLicmBodyWl(backs, mapPut(new Map(), h, true), predsM, rn);
    const cm1 = (
      (al_len(lset) > 80n)
        ? coldM
        : xaAirR17hlScanLoop(mapKeys(lset), h, blks, bi, predsM, lset, hm, coldM)
    );
    return xaAirR17hlLoops(tail(hs), hm, blks, bi, predsM, rn, cm1);
  }
}

// local
function xaAirR17hlApply(blks: readonly unknown[], b: bigint, nb: bigint, coldM: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blks, b);
    const nblk = (
      (!coldM.has(b))
        ? blk
        : xaAirMkBlk(
          b,
          xaAirBlkName(blk),
          xaAirBlkParams(blk),
          xaAirBlkInsts(blk),
          xaAirBlkTerm(blk),
          cons("cold", xaAirBlkAttrs(blk))
        )
    );
    return xaAirR17hlApply(blks, al_wrap((b + 1n)), nb, coldM, cons(nblk, acc));
  }
}

export function xaAirOptR17HotLayoutFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    if ((nb < 4n)) {
      return fn;
    } else {
      const bi = xaAirFnBlkidx(fn);
      const pri = xaAirOptBlksPri(blks, bi);
      const predsM = nth(0n, pri);
      const rpo = nth(1n, pri);
      const idom = nth(2n, pri);
      if ((!(xaListLen(rpo) === nb))) {
        return fn;
      } else {
        const hm = xaAirOptLicmBackedges(rpo, blks, bi, idom, new Map());
        const rn = xaAirOptBuildRpoNum(rpo, 0n, new Map());
        const coldM = xaAirR17hlLoops(mapKeys(hm), hm, blks, bi, predsM, rn, new Map());
        if ((al_len(coldM) === 0n)) {
          return fn;
        } else {
          return xaAirOptRebuildFn(fn, xaAirR17hlApply(blks, 0n, nb, coldM, null));
        }
      }
    }
  }
}

/**
 * Build map of SSA names proven `>= 0` (either `(range lo hi)` param fact with `lo >= 0`, `l.ult v C` guard
 * true-edge, or `(l.shl nonneg k)` with `0 <= k <= 3` where `nonneg` has bounded range/ult).
 */
// local
function xaAirR17sfParamNn(ps: unknown, m: unknown): unknown {
  if ((ps === null)) {
    return m;
  } else {
    const p = head(ps);
    const nm = xaAirVParamName(p);
    const fs = ((xaListLen(p) >= 3n) ? nth(2n, p) : null);
    const ok = xaAirR17sfFactsNnP(fs);
    return xaAirR17sfParamNn(tail(ps), (al_truthy(ok) ? mapPut(m, nm, true) : m));
  }
}

/**
 * True when `(range lo hi)` proves `0 <= x <= 2^26` (`67108864`), guaranteeing `((x << 3) + 1024) * 4 < 2^31`
 * with ZERO possibility of 64-bit scaled-index address wraparound!
 */
// local
function xaAirR17sfFactsNnP(fs: unknown): unknown {
  if ((fs === null)) {
    return null;
  } else if ((pairp(head(fs)) &&
    al_equal(al_str(head(head(fs))), "range") &&
    (xaListLen(head(fs)) === 3n) &&
    al_truthy(xaAirS3FixnumP(nth(1n, head(fs)))) &&
    al_truthy(xaAirS3FixnumP(nth(2n, head(fs)))) &&
    (nth(1n, head(fs)) >= 0n) &&
    (nth(2n, head(fs)) <= 67108864n))) {
    return true;
  } else {
    return xaAirR17sfFactsNnP(tail(fs));
  }
}

/** True when `tgt` is strictly edge-dominated by `b -> tgt` (single predecessor `b`, `tgt != b`, `tgt != other`). */
// local
function xaAirR17sfSoleEdgeP(b: bigint, tgt: unknown, other: unknown, predsM: unknown): boolean {
  return (
    (!(tgt === null))
      ? (
        (!(tgt === b))
          ? (
            ((other === null) || (!(tgt === other)))
              ? (() => {
                const ps = (predsM.get(tgt) ?? null);
                return (pairp(ps) && (al_bool((tail(ps) === null)) && al_bool((head(ps) === b))));
              })()
              : null
          )
          : null
      )
      : null
  );
}

/**
 * Collect vars proven in `[0, C)` (`0 <= C <= 2^26`) -- CONVENTION: every `(cons blk C)` in `nn-m` stores an
 * EXCLUSIVE upper bound `C` (`0 <= v < C`, inclusive `[0, C-1]`). `dom-ub` returns inclusive `C-1`; `edge-ult-lim` converts back to `du+1`.
 */
export function xaAirR17sfEdgeUltLim(p: bigint, tb: bigint, xnm: string, blks: readonly unknown[], bi: unknown, defM: unknown, m: unknown, idom: unknown, nb: bigint): bigint {
  const pblk = al_vec_ref(blks, p);
  const tm = xaAirBlkTerm(pblk);
  const tas = ((tm === null) ? null : xaAirTermArgs(tm));
  const direct = (
    ((!(tm === null)) &&
      al_equal(al_str(xaAirTermOp(tm)), "br") &&
      (xaListLen(tas) === 3n) &&
      al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")) &&
      al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref")) &&
      al_equal((bi.get(al_str(xaAirVOpArg1(nth(1n, tas)))) ?? null), tb) &&
      (!(al_equal((bi.get(al_str(xaAirVOpArg1(nth(2n, tas)))) ?? null), tb))))
      ? (() => {
        const ci = (defM.get(xaAirVOpArg1(nth(0n, tas))) ?? null);
        const cas = (((!(ci === null)) && al_equal(al_str(xaAirInstOp(ci)), "l.ult")) ? xaAirInstArgs(ci) : null);
        if (((xaListLen(cas) === 2n) &&
          al_eq(xaAirVOpTag(nth(0n, cas)), sym("var")) &&
          al_equal(xaAirVOpArg1(nth(0n, cas)), xnm) &&
          al_eq(xaAirVOpTag(nth(1n, cas)), sym("imm-i")) &&
          al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, cas)))) &&
          (xaAirVOpArg1(nth(1n, cas)) >= 0n) &&
          (xaAirVOpArg1(nth(1n, cas)) <= 67108864n))) {
          return xaAirVOpArg1(nth(1n, cas));
        } else {
          return -1n;
        }
      })()
      : -1n
  );
  if ((direct >= 0n)) {
    return direct;
  } else if (m.has(xnm)) {
    const du = xaAirR17sfDomUb((m.get(xnm) ?? null), p, idom, nb, -1n);
    if (((du >= 0n) && (du < 67108864n))) {
      return al_wrap((du + 1n));
    } else {
      return -1n;
    }
  } else {
    return -1n;
  }
}

// local
function xaAirR17sfAllPredsLim(ps: unknown, tb: bigint, xnm: string, blks: readonly unknown[], bi: unknown, defM: unknown, m: unknown, idom: unknown, nb: bigint, hi: bigint): bigint {
  if ((ps === null)) {
    return hi;
  } else {
    const pl = xaAirR17sfEdgeUltLim(head(ps), tb, xnm, blks, bi, defM, m, idom, nb);
    if ((pl < 0n)) {
      return -1n;
    } else {
      return xaAirR17sfAllPredsLim(tail(ps), tb, xnm, blks, bi, defM, m, idom, nb, ((pl > hi) ? pl : hi));
    }
  }
}

// local
function xaAirR17sfScanAndIv(iv: readonly unknown[], i: bigint, n: bigint, b: bigint, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    const m1 = (
      (al_equal(op, "l.and") &&
        (xaListLen(as) === 2n) &&
        pairp(ds) &&
        (tail(ds) === null) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))) &&
        (xaAirVOpArg1(nth(1n, as)) >= 0n) &&
        (xaAirVOpArg1(nth(1n, as)) < 67108864n))
        ? (() => {
          const dn = xaAirVDstName(head(ds));
          return mapPut(m, dn, cons(cons(b, al_wrap((xaAirVOpArg1(nth(1n, as)) + 1n))), (m.get(dn) ?? null)));
        })()
        : m
    );
    return xaAirR17sfScanAndIv(iv, al_wrap((i + 1n)), n, b, m1);
  }
}

// local
function xaAirR17sfScanNn(blks: readonly unknown[], b: bigint, nb: bigint, bi: unknown, predsM: unknown, defM: unknown, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    const blk = al_vec_ref(blks, b);
    const iv = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const tas = ((tm === null) ? null : xaAirTermArgs(tm));
    const m0 = xaAirR17sfParamNn(xaAirBlkParams(blk), m);
    const m1 = xaAirR17sfScanAndIv(iv, 0n, al_len(iv), b, m0);
    if (((tm === null) ||
      (!(al_equal(al_str(xaAirTermOp(tm)), "br"))) ||
      (!(xaListLen(tas) === 3n)) ||
      (!(al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")))) ||
      (!(al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")))) ||
      (!(al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref")))))) {
      return xaAirR17sfScanNn(blks, al_wrap((b + 1n)), nb, bi, predsM, defM, m1);
    } else {
      const cins = (defM.get(xaAirVOpArg1(nth(0n, tas))) ?? null);
      const cop = ((cins === null) ? "" : al_str(xaAirInstOp(cins)));
      const cas = ((cins === null) ? null : xaAirInstArgs(cins));
      const tb = (bi.get(al_str(xaAirVOpArg1(nth(1n, tas)))) ?? null);
      const fb = (bi.get(al_str(xaAirVOpArg1(nth(2n, tas)))) ?? null);
      const m2 = (
        (al_equal(cop, "l.ult") &&
          (xaListLen(cas) === 2n) &&
          al_truthy(xaAirR17sfSoleEdgeP(b, tb, fb, predsM)) &&
          al_eq(xaAirVOpTag(nth(0n, cas)), sym("var")) &&
          al_eq(xaAirVOpTag(nth(1n, cas)), sym("imm-i")) &&
          al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, cas)))) &&
          (xaAirVOpArg1(nth(1n, cas)) >= 0n) &&
          (xaAirVOpArg1(nth(1n, cas)) <= 67108864n))
          ? mapPut(m1, xaAirVOpArg1(nth(0n, cas)), cons(cons(tb, xaAirVOpArg1(nth(1n, cas))), (m1.get(xaAirVOpArg1(nth(0n, cas))) ?? null)))
          : m1
      );
      return xaAirR17sfScanNn(blks, al_wrap((b + 1n)), nb, bi, predsM, defM, m2);
    }
  }
}

/**
 * Second pass over multi-predecessor join blocks `b`: if EVERY predecessor of `b` proves `x in [0, C_p)` for some
 * `l.ult x C` targeting `b`, add `(cons b max(C_p))` to `nn-m`!
 */
// local
function xaAirR17sfScanNnJoins(blks: readonly unknown[], b: bigint, nb: bigint, bi: unknown, predsM: unknown, defM: unknown, idom: unknown, m: unknown): unknown {
  if ((b >= nb)) {
    return xaAirR19NnBparams(blks, nb, bi, predsM, defM, idom, m, 3n);
  } else {
    const blk = al_vec_ref(blks, b);
    const tm = xaAirBlkTerm(blk);
    const tas = ((tm === null) ? null : xaAirTermArgs(tm));
    const m1 = (
      ((!(tm === null)) &&
        al_equal(al_str(xaAirTermOp(tm)), "br") &&
        (xaListLen(tas) === 3n) &&
        al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")) &&
        al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref")))
        ? (() => {
          const cins = (defM.get(xaAirVOpArg1(nth(0n, tas))) ?? null);
          const cas = (
            ((!(cins === null)) && al_equal(al_str(xaAirInstOp(cins)), "l.ult"))
              ? xaAirInstArgs(cins)
              : null
          );
          const tb = (bi.get(al_str(xaAirVOpArg1(nth(1n, tas)))) ?? null);
          const ps = (((!(tb === null)) && (tb > 0n)) ? (predsM.get(tb) ?? null) : null);
          if (((xaListLen(cas) === 2n) &&
            al_eq(xaAirVOpTag(nth(0n, cas)), sym("var")) &&
            pairp(ps) &&
            pairp(tail(ps)))) {
            const xnm = xaAirVOpArg1(nth(0n, cas));
            const hl = xaAirR17sfAllPredsLim(ps, tb, xnm, blks, bi, defM, m, idom, nb, 0n);
            if ((hl > 0n)) {
              return mapPut(m, xnm, cons(cons(tb, hl), (m.get(xnm) ?? null)));
            } else {
              return m;
            }
          } else {
            return m;
          }
        })()
        : m
    );
    return xaAirR17sfScanNnJoins(blks, al_wrap((b + 1n)), nb, bi, predsM, defM, idom, m1);
  }
}

/** Return tight proven upper bound `hi <= 67108864` (with `0 <= v <= hi`) at block `cur`, or `-1` if unproven! */
export function xaAirR17sfDomUb(bs: unknown, cur: bigint, idom: unknown, nb: bigint, best: bigint): bigint {
  if ((bs === null)) {
    return best;
  } else if (al_eq(bs, true)) {
    return 67108864n;
  } else {
    const pr = head(bs);
    const tb = head(pr);
    const lim = al_wrap((tail(pr) - 1n));
    const nbest = (
      ((lim >= 0n) && al_truthy(xaAirR1DomP(tb, cur, idom, nb)) && ((best < 0n) || (lim < best)))
        ? lim
        : best
    );
    return xaAirR17sfDomUb(tail(bs), cur, idom, nb, nbest);
  }
}

/**
 * Return proven upper bound `ub >= 0` (`0 <= v <= ub < 2^30`) at block `cur`, or `-1` if unproven.
 * Tail-recursive upper bound for `i64` `v` at `cur` via `(u << sh) + add-c`: requires `i64` width on every link and
 * enforces `<= 2^30` (`1073741824`) so `4 * idx + d` can never wrap 32-bit or 64-bit address arithmetic.
 * Strict tail-recursive worklist computing proven inclusive upper bound `0 <= v <= ub` at block `cur`,
 * walking through `l.shl`, `l.sar`/`l.shr`/`l.lshr`, `l.add` by non-negative imm, `l.select`, and non-negative imms.
 * Each work item is `(list op sh-l sh-r add-c depth)` evaluating `(((ub(op) >> sh-r) << sh-l) + add-c)`.
 */
// local
function xaAirR17sfUbWl(wl: unknown, cur: bigint, vt: unknown, nnM: unknown, defM: unknown, idom: unknown, nb: bigint, acc: bigint): bigint {
  if ((wl === null)) {
    return acc;
  } else {
    const it = head(wl);
    const op = nth(0n, it);
    const shl = nth(1n, it);
    const shr = nth(2n, it);
    const addc = nth(3n, it);
    const dp = nth(4n, it);
    const tg = xaAirVOpTag(op);
    if (((dp <= 0n) || (shl > 8n) || (shr > 16n) || (addc > 1048576n))) {
      return -1n;
    } else if ((al_eq(tg, sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(op))) &&
      (xaAirVOpArg1(op) >= 0n) &&
      (xaAirVOpArg1(op) <= 67108864n))) {
      const u0 = (xaAirVOpArg1(op) >> (shr & 63n));
      const res = al_wrap((al_wrap((u0 << (shl & 63n))) + addc));
      if ((res > 1073741824n)) {
        return -1n;
      } else {
        return xaAirR17sfUbWl(tail(wl), cur, vt, nnM, defM, idom, nb, ((res > acc) ? res : acc));
      }
    } else if ((!(al_eq(tg, sym("var"))))) {
      return -1n;
    } else {
      const v = xaAirVOpArg1(op);
      if ((!(al_equal(al_str(xaAirVOpType(op, vt)), "i64")))) {
        return -1n;
      } else if (nnM.has(v)) {
        const ub = xaAirR17sfDomUb((nnM.get(v) ?? null), cur, idom, nb, -1n);
        if (((ub < 0n) || (ub > 67108864n))) {
          return -1n;
        } else {
          const res = al_wrap((al_wrap(((ub >> (shr & 63n)) << (shl & 63n))) + addc));
          if ((res > 1073741824n)) {
            return -1n;
          } else {
            return xaAirR17sfUbWl(tail(wl), cur, vt, nnM, defM, idom, nb, ((res > acc) ? res : acc));
          }
        }
      } else {
        const ins = (defM.get(v) ?? null);
        const iop = ((ins === null) ? "" : al_str(xaAirInstOp(ins)));
        const as = ((ins === null) ? null : xaAirInstArgs(ins));
        if ((al_equal(iop, "l.shl") &&
          (shr === 0n) &&
          (xaListLen(as) === 2n) &&
          al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
          al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
          al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))) &&
          (xaAirVOpArg1(nth(1n, as)) >= 0n) &&
          (xaAirVOpArg1(nth(1n, as)) <= 3n))) {
          return xaAirR17sfUbWl(cons(
            [nth(0n, as), al_wrap((shl + xaAirVOpArg1(nth(1n, as)))), 0n, addc, al_wrap((dp - 1n))],
            tail(wl)
          ), cur, vt, nnM, defM, idom, nb, acc);
        } else if (((al_equal(iop, "l.sar") || al_equal(iop, "l.shr") || al_equal(iop, "l.lshr")) &&
          (xaListLen(as) === 2n) &&
          al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
          al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
          al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))) &&
          (xaAirVOpArg1(nth(1n, as)) >= 0n) &&
          (xaAirVOpArg1(nth(1n, as)) <= 16n))) {
          return xaAirR17sfUbWl(cons(
            [nth(0n, as), shl, al_wrap((shr + xaAirVOpArg1(nth(1n, as)))), addc, al_wrap((dp - 1n))],
            tail(wl)
          ), cur, vt, nnM, defM, idom, nb, acc);
        } else if ((al_equal(iop, "l.select") && (xaListLen(as) === 3n))) {
          return xaAirR17sfUbWl(cons(
            [nth(1n, as), shl, shr, addc, al_wrap((dp - 1n))],
            cons([nth(2n, as), shl, shr, addc, al_wrap((dp - 1n))], tail(wl))
          ), cur, vt, nnM, defM, idom, nb, acc);
        } else if ((al_equal(iop, "l.add") &&
          (shr === 0n) &&
          (xaListLen(as) === 2n) &&
          al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
          al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
          al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))) &&
          (xaAirVOpArg1(nth(1n, as)) >= 0n) &&
          (xaAirVOpArg1(nth(1n, as)) <= 1024n))) {
          return xaAirR17sfUbWl(cons(
            [
              nth(0n, as),
              shl,
              0n,
              al_wrap((addc + al_wrap((xaAirVOpArg1(nth(1n, as)) << (shl & 63n))))),
              al_wrap((dp - 1n))
            ],
            tail(wl)
          ), cur, vt, nnM, defM, idom, nb, acc);
        } else {
          return -1n;
        }
      }
    }
  }
}

// local
function xaAirR17sfUbAt(v: string, cur: bigint, vt: unknown, nnM: unknown, defM: unknown, idom: unknown, nb: bigint, depth: bigint, sh: bigint, addC: bigint): bigint {
  return xaAirR17sfUbWl([[[sym("var"), v], sh, 0n, addC, depth]], cur, vt, nnM, defM, idom, nb, -1n);
}

// local
function xaAirR17sfNnAtP(v: string, cur: bigint, vt: unknown, nnM: unknown, defM: unknown, idom: unknown, nb: bigint, depth: bigint): boolean {
  return al_bool((xaAirR17sfUbAt(v, cur, vt, nnM, defM, idom, nb, depth, 0n, 0n) >= 0n));
}

/**
 * Kill `ents` (`(list base idx d val)`) on a constant-offset `(l.store T base o _)` ONLY if it may overlap!
 * Contract (matches `xa_air_lower_tvec.aln:383`, `xa_air_verify.aln:943`, `xa_air_opt_r3.aln:1406`): in Alien AIR-L,
 * `l.store`/`l.storex` are non-volatile, non-trapping raw stores onto already-verified RW GC-heap objects (frozen/readonly
 * checks run via header bit tests or `call.rt` BEFORE lowering to `l.store`/`l.storex`, and `imm-data` is statically rejected).
 */
// local
function xaAirR17sfKillSt(ents: unknown, bstr: string, o: bigint, sz: bigint, cur: bigint, vt: unknown, nnM: unknown, defM: unknown, idom: unknown, blks: readonly unknown[], nb: bigint, acc: unknown): unknown {
  if ((ents === null)) {
    return reverse(acc);
  } else {
    const e = head(ents);
    const eb = nth(0n, e);
    const ei = nth(1n, e);
    const ed = nth(2n, e);
    const disj = (
      al_equal(eb, bstr)
        ? (
          (ei === null)
            ? (
              (o >= 0n)
                ? (
                  (ed >= 0n)
                    ? ((o <= ed) ? al_bool((al_wrap((ed - o)) >= sz)) : al_bool((al_wrap((o - ed)) >= 4n)))
                    : null
                )
                : null
            )
            : al_or(
              (
                (o >= 0n)
                  ? (
                    (o <= ed)
                      ? ((al_wrap((ed - o)) >= sz) ? xaAirR17sfNnAtP(ei, cur, vt, nnM, defM, idom, nb, 4n) : null)
                      : null
                  )
                  : null
              ),
              () => ((sz === 4n) ? xaAirR17spStrideDisjP(ei, ed, o, defM, blks, nb) : null)
            )
        )
        : null
    );
    return xaAirR17sfKillSt(tail(ents), bstr, o, sz, cur, vt, nnM, defM, idom, blks, nb, (al_truthy(disj) ? cons(e, acc) : acc));
  }
}

// local
function xaAirR17sfFind(ents: unknown, base: string, idx: unknown, d: bigint): unknown {
  if ((ents === null)) {
    return null;
  } else if ((al_equal(nth(0n, head(ents)), base) &&
    al_equal(nth(1n, head(ents)), idx) &&
    (nth(2n, head(ents)) === d))) {
    return head(ents);
  } else {
    return xaAirR17sfFind(tail(ents), base, idx, d);
  }
}

/**
 * Keep `(base, idx, d)` entries disjoint from `(l.storex i32 base2 idx2 4 d2 _)`:
 * identical `base` & `idx` with `|d2 - d| >= 4` (overflow-safe ordered subtraction on non-negative fixnums!) cannot overlap.
 */
// local
function xaAirR17sfKillStx(ents: unknown, bstr: string, istr: string, d2: bigint, cur: bigint, vt: unknown, nnM: unknown, defM: unknown, idom: unknown, blks: readonly unknown[], nb: bigint, acc: unknown): unknown {
  if ((ents === null)) {
    return reverse(acc);
  } else {
    const e = head(ents);
    const eb = nth(0n, e);
    const ei = nth(1n, e);
    const ed = nth(2n, e);
    const disj = (
      al_equal(eb, bstr)
        ? (
          (ei === null)
            ? al_or(
              (
                (ed >= 0n)
                  ? (
                    (ed <= d2)
                      ? ((al_wrap((d2 - ed)) >= 4n) ? xaAirR17sfNnAtP(istr, cur, vt, nnM, defM, idom, nb, 4n) : null)
                      : null
                  )
                  : null
              ),
              () => xaAirR17spStrideDisjP(istr, d2, ed, defM, blks, nb)
            )
            : (
              al_equal(ei, istr)
                ? (
                  (d2 >= 0n)
                    ? (
                      (ed >= 0n)
                        ? ((d2 <= ed) ? al_bool((al_wrap((ed - d2)) >= 4n)) : al_bool((al_wrap((d2 - ed)) >= 4n)))
                        : null
                    )
                    : null
                )
                : null
            )
        )
        : null
    );
    return xaAirR17sfKillStx(tail(ents), bstr, istr, d2, cur, vt, nnM, defM, idom, blks, nb, (al_truthy(disj) ? cons(e, acc) : acc));
  }
}

// local
function xaAirR17sfFwdIv(iv: readonly unknown[], i: bigint, n: bigint, cur: bigint, vt: unknown, nnM: unknown, defM: unknown, idom: unknown, blks: readonly unknown[], nb: bigint, ents: unknown, subM: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [(al_truthy(chg) ? xaAirListToVec(reverse(acc)) : iv), subM, chg, ents];
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    if ((al_equal(op, "l.loadx") &&
      (xaListLen(as) === 5n) &&
      (xaAirInstAttrs(ins) === null) &&
      (xaAirInstFacts(ins) === null) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i32") &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      (al_eq(xaAirVOpTag(nth(2n, as)), sym("var")) ||
        (al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i")) &&
          al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(2n, as)))) &&
          (xaAirVOpArg1(nth(2n, as)) >= 0n) &&
          (xaAirVOpArg1(nth(2n, as)) <= 16777216n))) &&
      al_eq(xaAirVOpTag(nth(3n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(3n, as)), 4n) &&
      al_eq(xaAirVOpTag(nth(4n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(4n, as)))) &&
      (xaAirVOpArg1(nth(4n, as)) >= 0n) &&
      pairp(xaAirInstDsts(ins)) &&
      (tail(xaAirInstDsts(ins)) === null))) {
      const base = xaAirVOpArg1(nth(1n, as));
      const isC = al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i"));
      const idx = (al_truthy(isC) ? null : xaAirVOpArg1(nth(2n, as)));
      const d = (
        al_truthy(isC)
          ? al_wrap((xaAirVOpArg1(nth(4n, as)) + al_wrap((4n * xaAirVOpArg1(nth(2n, as))))))
          : xaAirVOpArg1(nth(4n, as))
      );
      const dnm = xaAirVDstName(head(xaAirInstDsts(ins)));
      const hit = xaAirR17sfFind(ents, base, idx, d);
      if ((!(hit === null))) {
        return xaAirR17sfFwdIv(iv, al_wrap((i + 1n)), n, cur, vt, nnM, defM, idom, blks, nb, ents, mapPut(subM, dnm, nth(3n, hit)), acc, true);
      } else {
        const nins = (
          al_truthy(isC)
            ? xaAirMkInst(
              xaAirInstDsts(ins),
              "l.load",
              [[sym("imm-type"), "i32"], nth(1n, as), [sym("imm-i"), d]],
              null,
              xaAirInstSrc(ins),
              null
            )
            : ins
        );
        return xaAirR17sfFwdIv(iv, al_wrap((i + 1n)), n, cur, vt, nnM, defM, idom, blks, nb, cons([base, idx, d, [sym("var"), dnm]], ents), subM, cons(nins, acc), (al_truthy(chg) ? chg : isC));
      }
    } else if ((al_equal(op, "l.storex") &&
      (xaListLen(as) === 6n) &&
      (xaAirInstAttrs(ins) === null) &&
      (xaAirInstFacts(ins) === null) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i32") &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(2n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(3n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(3n, as)), 4n) &&
      al_eq(xaAirVOpTag(nth(4n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(4n, as)))) &&
      (xaAirVOpArg1(nth(4n, as)) >= 0n) &&
      al_eq(xaAirVOpTag(nth(5n, as)), sym("var")) &&
      al_equal(al_str(xaAirVOpType(nth(5n, as), vt)), "i32"))) {
      const base = xaAirVOpArg1(nth(1n, as));
      const idx = xaAirVOpArg1(nth(2n, as));
      const d = xaAirVOpArg1(nth(4n, as));
      const vop = nth(5n, as);
      const hit = xaAirR17sfFind(ents, base, idx, d);
      if (((!(hit === null)) && al_equal(nth(3n, hit), vop))) {
        return xaAirR17sfFwdIv(iv, al_wrap((i + 1n)), n, cur, vt, nnM, defM, idom, blks, nb, ents, subM, acc, true);
      } else {
        return xaAirR17sfFwdIv(iv, al_wrap((i + 1n)), n, cur, vt, nnM, defM, idom, blks, nb, cons(
          [base, idx, d, vop],
          xaAirR17sfKillStx(ents, base, idx, d, cur, vt, nnM, defM, idom, blks, nb, null)
        ), subM, cons(ins, acc), chg);
      }
    } else if ((al_equal(op, "l.store") &&
      (xaListLen(as) === 4n) &&
      (xaAirInstAttrs(ins) === null) &&
      (xaAirInstFacts(ins) === null) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(2n, as)))))) {
      const sz = xaAirR2mTySz(xaAirVOpArg1(nth(0n, as)));
      const bstr = xaAirVOpArg1(nth(1n, as));
      const off = xaAirVOpArg1(nth(2n, as));
      const e1 = (
        (sz > 0n)
          ? xaAirR17sfKillSt(ents, bstr, off, sz, cur, vt, nnM, defM, idom, blks, nb, null)
          : null
      );
      const e2 = (
        (al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i32") &&
          (off >= 0n) &&
          al_eq(xaAirVOpTag(nth(3n, as)), sym("var")) &&
          al_equal(al_str(xaAirVOpType(nth(3n, as), vt)), "i32"))
          ? cons([bstr, null, off, nth(3n, as)], e1)
          : e1
      );
      return xaAirR17sfFwdIv(iv, al_wrap((i + 1n)), n, cur, vt, nnM, defM, idom, blks, nb, e2, subM, cons(ins, acc), chg);
    } else if ((al_equal(op, "l.load") ||
      al_equal(op, "l.val.bits") ||
      al_equal(op, "l.fix.word") ||
      al_equal(op, "l.bitcast") ||
      al_equal(op, "l.add") ||
      al_equal(op, "l.sub") ||
      al_equal(op, "l.mul") ||
      al_equal(op, "l.sar") ||
      al_equal(op, "l.shl") ||
      al_equal(op, "l.sext") ||
      al_equal(op, "l.zext") ||
      al_equal(op, "l.trunc") ||
      al_equal(op, "l.and") ||
      al_equal(op, "l.or") ||
      al_equal(op, "l.xor") ||
      al_equal(op, "l.eq") ||
      al_equal(op, "l.ne") ||
      al_equal(op, "l.lt") ||
      al_equal(op, "l.le") ||
      al_equal(op, "l.gt") ||
      al_equal(op, "l.ge") ||
      al_equal(op, "l.ult") ||
      al_equal(op, "l.ule") ||
      al_equal(op, "l.select") ||
      al_equal(op, "h.const"))) {
      return xaAirR17sfFwdIv(iv, al_wrap((i + 1n)), n, cur, vt, nnM, defM, idom, blks, nb, ents, subM, cons(ins, acc), chg);
    } else {
      return xaAirR17sfFwdIv(iv, al_wrap((i + 1n)), n, cur, vt, nnM, defM, idom, blks, nb, null, subM, cons(ins, acc), chg);
    }
  }
}

/**
 * Intersect `ents` lists across all predecessors of `b`: keep `(base, idx, d, val)` iff every pred is in `out-m`
 * and carries that exact `(base, idx, d, val)` tuple!
 */
// local
function xaAirR17sfInEnts(e: unknown, ents: unknown): boolean {
  if ((ents === null)) {
    return null;
  } else if (al_equal(head(ents), e)) {
    return true;
  } else {
    return xaAirR17sfInEnts(e, tail(ents));
  }
}

// local
function xaAirR17sfInter2(e1: unknown, e2: unknown, acc: unknown): unknown {
  if ((e1 === null)) {
    return reverse(acc);
  } else {
    return xaAirR17sfInter2(tail(e1), e2, (al_truthy(xaAirR17sfInEnts(head(e1), e2)) ? cons(head(e1), acc) : acc));
  }
}

// local
function xaAirR17sfMergePreds(ps: unknown, blks: readonly unknown[], bnm: string, bps: unknown, outM: unknown, cur: unknown): unknown {
  if ((ps === null)) {
    return cur;
  } else if ((!outM.has(head(ps)))) {
    return null;
  } else {
    const pe = xaAirR17sfPredEnts(head(ps), blks, bnm, bps, outM);
    if ((pe === null)) {
      return null;
    } else {
      return xaAirR17sfMergePreds(tail(ps), blks, bnm, bps, outM, xaAirR17sfInter2(cur, pe, null));
    }
  }
}

/** Extend R17-2 `l.storex`/`l.loadx` forwarding across RPO dominator/join paths (exact phi-translated pred intersection). */
// local
function xaAirR17sfBlksRpo(rpo: unknown, blks: readonly unknown[], predsM: unknown, vt: unknown, nnM: unknown, defM: unknown, idom: unknown, nb: bigint, outM: unknown, subM: unknown, edits: unknown, chg: unknown): unknown {
  if ((rpo === null)) {
    return [xaAirR2ApplyEdits(blks, 0n, nb, edits, null), subM, chg];
  } else {
    const b = head(rpo);
    const blk = al_vec_ref(blks, b);
    const iv = xaAirBlkInsts(blk);
    const bnm = al_str(xaAirBlkName(blk));
    const bps = xaAirBlkParams(blk);
    const ps = (predsM.get(b) ?? null);
    const inEnts = (
      ((b > 0n) &&
        (!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")))) &&
        pairp(ps) &&
        outM.has(head(ps)))
        ? (() => {
          const e0 = xaAirR17sfPredEnts(head(ps), blks, bnm, bps, outM);
          if ((tail(ps) === null)) {
            return e0;
          } else {
            return xaAirR17sfMergePreds(tail(ps), blks, bnm, bps, outM, e0);
          }
        })()
        : null
    );
    const r = xaAirR17sfFwdIv(iv, 0n, al_len(iv), b, vt, nnM, defM, idom, blks, nb, inEnts, new Map(), null, null);
    const bchg = nth(2n, r);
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
    const sm1 = ((al_len(nth(1n, r)) === 0n) ? subM : xaAirR2mMergeMap(mapKeys(nth(1n, r)), nth(1n, r), subM));
    return xaAirR17sfBlksRpo(tail(rpo), blks, predsM, vt, nnM, defM, idom, nb, mapPut(outM, b, nth(3n, r)), sm1, edits1, (al_truthy(chg) ? chg : bchg));
  }
}

export function xaAirOptR17StorexFwdFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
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
      const nn0 = xaAirR17sfScanNn(blks, 0n, nb, bi, predsM, defM, xaAirR17sfParamNn(xaAirFnParams(fn), new Map()));
      const nnM = xaAirR17sfScanNnJoins(blks, 0n, nb, bi, predsM, defM, idom, nn0);
      const r = xaAirR17sfBlksRpo(rpo, blks, predsM, vt, nnM, defM, idom, nb, new Map(), new Map(), new Map(), null);
      if ((!(al_truthy(nth(2n, r))))) {
        return fn;
      } else {
        const sm0 = nth(1n, r);
        const n0 = al_len(sm0);
        const sm = ((n0 === 0n) ? sm0 : xaAirR2mFlatten(mapKeys(sm0), sm0, al_wrap((n0 + 2n)), new Map()));
        if (((sm === null) || ((al_len(sm) > 0n) && (!(al_truthy(xaAirR2uFactsCleanP(fn, blks, sm))))))) {
          return fn;
        } else {
          const b2 = ((al_len(sm) === 0n) ? nth(0n, r) : xaAirOptApplySubstBlks(nth(0n, r), 0n, nb, sm, null));
          return xaAirOptLCfgDce(xaAirOptRebuildFn(fn, b2));
        }
      }
    }
  }
}

/** True when `fn` param `nm` is an `i32-vec` with `(len-is L)` proving `[off, off + 4)` strictly inside `[11, 11+4*L)`. */
// local
function xaAirR17spParamLen(ps: unknown, nm: string): bigint {
  if ((ps === null)) {
    return -1n;
  } else {
    const p = head(ps);
    if ((!(al_equal(xaAirVParamName(p), nm)))) {
      return xaAirR17spParamLen(tail(ps), nm);
    } else if ((xaListLen(p) < 3n)) {
      return -1n;
    } else {
      return xaAirR17spFactsI32len(nth(2n, p), null, -1n);
    }
  }
}

// local
function xaAirR17spFactsI32len(fs: unknown, kindOk: unknown, ln: bigint): bigint {
  if ((fs === null)) {
    if (al_truthy(kindOk)) {
      return ln;
    } else {
      return -1n;
    }
  } else {
    const f = head(fs);
    if ((pairp(f) &&
      al_equal(al_str(head(f)), "kind") &&
      (xaListLen(f) === 2n) &&
      al_equal(al_str(nth(1n, f)), "i32-vec"))) {
      return xaAirR17spFactsI32len(tail(fs), true, ln);
    } else if ((pairp(f) &&
      al_equal(al_str(head(f)), "len-is") &&
      (xaListLen(f) === 2n) &&
      al_truthy(xaAirS3FixnumP(nth(1n, f))) &&
      (nth(1n, f) > 0n))) {
      return xaAirR17spFactsI32len(tail(fs), kindOk, nth(1n, f));
    } else {
      return xaAirR17spFactsI32len(tail(fs), kindOk, ln);
    }
  }
}

/**
 * Return proven `i32-vec` length of `base` if `base` is an `i32-vec` fn-param, block-param (at a block dominating
 * `hbid`), or inst with `(len-is L)` / `call.rt rt_b_i32_vec_make` strictly dominating `hbid` (`db != hbid`)!
 */
// local
function xaAirR17spVarLen(fn: unknown, blks: readonly unknown[], base: string, hbid: bigint, vt: unknown, defM: unknown, idom: unknown, nb: bigint): bigint {
  const pl = xaAirR17spParamLen(xaAirFnParams(fn), base);
  if ((pl > 0n)) {
    return pl;
  } else {
    const ve = (vt.get(base) ?? null);
    const db = ((ve === null) ? -1n : nth(3n, ve));
    if (((!numberp(db)) || (db < 0n) || (!(al_truthy(xaAirR1DomP(db, hbid, idom, nb)))))) {
      return -1n;
    } else {
      const bpl = xaAirR17spParamLen(xaAirBlkParams(al_vec_ref(blks, db)), base);
      if ((bpl > 0n)) {
        return bpl;
      } else if ((db === hbid)) {
        return -1n;
      } else {
        const ins = (defM.get(base) ?? null);
        if ((ins === null)) {
          return -1n;
        } else {
          const fl = xaAirR17spFactsI32len(xaAirInstFacts(ins), null, -1n);
          if ((fl > 0n)) {
            return fl;
          } else {
            const op = al_str(xaAirInstOp(ins));
            const as = xaAirInstArgs(ins);
            if ((al_equal(op, "call.rt") &&
              (xaListLen(as) >= 2n) &&
              al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-sym")) &&
              al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "rt_b_i32_vec_make") &&
              al_eq(xaAirVOpTag(nth(1n, as)), sym("var")))) {
              const ci = (defM.get(xaAirVOpArg1(nth(1n, as))) ?? null);
              const cop = ((ci === null) ? "" : al_str(xaAirInstOp(ci)));
              const cas = ((ci === null) ? null : xaAirInstArgs(ci));
              if ((al_equal(cop, "h.const") &&
                (xaListLen(cas) === 1n) &&
                al_eq(xaAirVOpTag(head(cas)), sym("imm-i")) &&
                al_truthy(xaAirS3FixnumP(xaAirVOpArg1(head(cas)))) &&
                (xaAirVOpArg1(head(cas)) > 0n) &&
                ((xaAirVOpArg1(head(cas)) & 7n) === 0n))) {
                return (xaAirVOpArg1(head(cas)) >> 3n);
              } else {
                return -1n;
              }
            } else {
              return -1n;
            }
          }
        }
      }
    }
  }
}

/** Overflow-safe byte-end (`11 + 4 * ln`) for `0 < ln <= 2^28` (`268435456`, so `end-b <= 2^30 + 11 << FIXNUM_MAX`). */
// local
function xaAirR17spEndB(ln: bigint): bigint {
  if (((ln > 0n) && (ln <= 268435456n))) {
    return al_wrap((11n + al_wrap((4n * ln))));
  } else {
    return -1n;
  }
}

/** Overflow-safe ordered-subtraction range check: `[o, o + sz) subset [11, end-b)`. */
// local
function xaAirR17spRangeOkP(o: bigint, sz: bigint, endB: bigint): boolean {
  return (
    al_bool((endB >= 15n)) &&
    (
      al_bool((sz >= 1n)) &&
      (al_bool((o >= 11n)) && (al_bool((o <= endB)) && al_bool((al_wrap((endB - o)) >= sz))))
    )
  );
}

// local
function xaAirR17spInboundsAtP(fn: unknown, blks: readonly unknown[], base: string, off: bigint, hbid: bigint, vt: unknown, defM: unknown, idom: unknown, nb: bigint): boolean {
  return xaAirR17spRangeOkP(off, 4n, xaAirR17spEndB(xaAirR17spVarLen(fn, blks, base, hbid, vt, defM, idom, nb)));
}

/** Pure non-memory allowlist for `F` blocks (forbids calls, allocs, barriers, unknown side effects). */
export function xaAirR17spPureOpP(op: string): boolean {
  return (
    al_equal(op, "l.val.bits") ||
    (
      al_equal(op, "l.fix.word") ||
      (
        al_equal(op, "l.bitcast") ||
        (
          al_equal(op, "h.const") ||
          (
            al_equal(op, "l.add") ||
            (
              al_equal(op, "l.sub") ||
              (
                al_equal(op, "l.mul") ||
                (
                  al_equal(op, "l.sar") ||
                  (
                    al_equal(op, "l.shl") ||
                    (
                      al_equal(op, "l.shr") ||
                      (
                        al_equal(op, "l.lshr") ||
                        (
                          al_equal(op, "l.sext") ||
                          (
                            al_equal(op, "l.zext") ||
                            (
                              al_equal(op, "l.trunc") ||
                              (
                                al_equal(op, "l.and") ||
                                (
                                  al_equal(op, "l.or") ||
                                  (
                                    al_equal(op, "l.xor") ||
                                    (
                                      al_equal(op, "l.eq") ||
                                      (
                                        al_equal(op, "l.ne") ||
                                        (
                                          al_equal(op, "l.lt") ||
                                          (
                                            al_equal(op, "l.le") ||
                                            (
                                              al_equal(op, "l.gt") ||
                                              (
                                                al_equal(op, "l.ge") ||
                                                (
                                                  al_equal(op, "l.ult") ||
                                                  (
                                                    al_equal(op, "l.ule") ||
                                                    (
                                                      al_equal(op, "l.ugt") ||
                                                      (
                                                        al_equal(op, "l.uge") ||
                                                        (
                                                          al_equal(op, "l.select") ||
                                                          (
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
                                                                      al_equal(op, "l.feq") ||
                                                                      (
                                                                        al_equal(op, "l.flt") ||
                                                                        (
                                                                          al_equal(op, "l.fle") ||
                                                                          (
                                                                            al_equal(op, "l.fgt") ||
                                                                            (
                                                                              al_equal(op, "l.fge") ||
                                                                              (
                                                                                al_equal(op, "l.i2f") ||
                                                                                (al_equal(op, "l.f2i") || (al_equal(op, "l.fneg") || al_equal(op, "l.fabs")))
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

/**
 * True when SSA var `v` is proven a multiple of `1 << k` (`1 <= k <= 4`): either directly `(l.shl _ (i k))`,
 * or a block param whose every incoming edge passes `(l.shl _ (i k))` or itself!
 */
// local
function xaAirR17spShlK(v: string, defM: unknown, blks: readonly unknown[], nb: bigint): bigint {
  const ins = (defM.get(v) ?? null);
  const op = ((ins === null) ? "" : al_str(xaAirInstOp(ins)));
  const as = ((ins === null) ? null : xaAirInstArgs(ins));
  if ((al_equal(op, "l.shl") &&
    (xaListLen(as) === 2n) &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
    al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))) &&
    (xaAirVOpArg1(nth(1n, as)) >= 1n) &&
    (xaAirVOpArg1(nth(1n, as)) <= 4n))) {
    return xaAirVOpArg1(nth(1n, as));
  } else {
    return xaAirR17spParamShlK(blks, 0n, nb, v, defM);
  }
}

export function xaAirR17spFindPidx(ps: unknown, v: string, k: bigint): bigint {
  if ((ps === null)) {
    return -1n;
  } else if (al_equal(xaAirVParamName(head(ps)), v)) {
    return k;
  } else {
    return xaAirR17spFindPidx(tail(ps), v, al_wrap((k + 1n)));
  }
}

// local
function xaAirR17spEdgeShl(ops: unknown, bnm: string, pidx: bigint, v: string, defM: unknown, k: bigint): bigint {
  if ((ops === null)) {
    return k;
  } else {
    const a = head(ops);
    if ((al_eq(xaAirVOpTag(a), sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(a)), bnm))) {
      const ea = xaAirVOpArg2(a);
      if ((pidx >= xaListLen(ea))) {
        return -1n;
      } else {
        const ev = nth(pidx, ea);
        if ((!(al_eq(xaAirVOpTag(ev), sym("var"))))) {
          return -1n;
        } else if (al_equal(xaAirVOpArg1(ev), v)) {
          return xaAirR17spEdgeShl(tail(ops), bnm, pidx, v, defM, k);
        } else {
          const ins = (defM.get(xaAirVOpArg1(ev)) ?? null);
          const op = ((ins === null) ? "" : al_str(xaAirInstOp(ins)));
          const as = ((ins === null) ? null : xaAirInstArgs(ins));
          if ((al_equal(op, "l.shl") &&
            (xaListLen(as) === 2n) &&
            al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
            al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))) &&
            (xaAirVOpArg1(nth(1n, as)) >= 1n) &&
            (xaAirVOpArg1(nth(1n, as)) <= 4n) &&
            ((k === 0n) || (k === xaAirVOpArg1(nth(1n, as)))))) {
            return xaAirR17spEdgeShl(tail(ops), bnm, pidx, v, defM, xaAirVOpArg1(nth(1n, as)));
          } else {
            return -1n;
          }
        }
      }
    } else if (al_eq(xaAirVOpTag(a), sym("sw-arm"))) {
      return xaAirR17spEdgeShl(cons(nth(2n, a), tail(ops)), bnm, pidx, v, defM, k);
    } else {
      return xaAirR17spEdgeShl(tail(ops), bnm, pidx, v, defM, k);
    }
  }
}

// local
function xaAirR17spAllEdgesShl(blks: readonly unknown[], b: bigint, nb: bigint, bnm: string, pidx: bigint, v: string, defM: unknown, k: bigint): bigint {
  if ((b >= nb)) {
    return k;
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blks, b));
    const k1 = ((tm === null) ? k : xaAirR17spEdgeShl(xaAirTermArgs(tm), bnm, pidx, v, defM, k));
    if ((k1 < 0n)) {
      return -1n;
    } else {
      return xaAirR17spAllEdgesShl(blks, al_wrap((b + 1n)), nb, bnm, pidx, v, defM, k1);
    }
  }
}

// local
function xaAirR17spParamShlK(blks: readonly unknown[], b: bigint, nb: bigint, v: string, defM: unknown): bigint {
  if ((b >= nb)) {
    return 0n;
  } else {
    const blk = al_vec_ref(blks, b);
    const pidx = xaAirR17spFindPidx(xaAirBlkParams(blk), v, 0n);
    if ((pidx < 0n)) {
      return xaAirR17spParamShlK(blks, al_wrap((b + 1n)), nb, v, defM);
    } else if ((b === 0n)) {
      return 0n;
    } else {
      const k = xaAirR17spAllEdgesShl(blks, 0n, nb, al_str(xaAirBlkName(blk)), pidx, v, defM, 0n);
      if ((k > 0n)) {
        return k;
      } else {
        return 0n;
      }
    }
  }
}

/** Check if `idx` has a power-of-2 byte stride `4 << k` (`1 <= k <= 4`) proving `[xoff+4*idx, +4)` cannot overlap `[off, +4)`. */
export function xaAirR17spStrideDisjP(idx: string, xoff: bigint, off: bigint, defM: unknown, blks: readonly unknown[], nb: bigint): boolean {
  const k = xaAirR17spShlK(idx, defM, blks, nb);
  return (
    (k >= 1n)
      ? (
        (k <= 4n)
          ? (() => {
            const s = al_wrap((4n << (k & 63n)));
            const r = (al_wrap((xoff - off)) & al_wrap((s - 1n)));
            return (al_bool((r >= 4n)) && al_bool((r <= al_wrap((s - 4n)))));
          })()
          : null
      )
      : null
  );
}

/**
 * Check if `idx` is a counted inner-loop IV (`b > 0`, sole-edge guarded `gb`, `>= 1` `(i 0)` init edge, and every
 * `(l.add pnm st)` backedge dominated by `gb`) proving `0 <= idx <= max_iv < lim` with zero wraparound!
 */
// local
function xaAirR17spIvHiMap(blks: readonly unknown[], b: bigint, nb: bigint, bi: unknown, predsM: unknown, defM: unknown, idom: unknown, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    const blk = al_vec_ref(blks, b);
    const ps = xaAirBlkParams(blk);
    const tm = xaAirBlkTerm(blk);
    const tas = ((tm === null) ? null : xaAirTermArgs(tm));
    if (((b === 0n) ||
      (ps === null) ||
      (tm === null) ||
      (!(al_equal(al_str(xaAirTermOp(tm)), "br"))) ||
      (!(xaListLen(tas) === 3n)) ||
      (!(al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")))) ||
      (!(al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")))) ||
      (!(al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref")))))) {
      return xaAirR17spIvHiMap(blks, al_wrap((b + 1n)), nb, bi, predsM, defM, idom, m);
    } else {
      const p0 = head(ps);
      const pnm = xaAirVParamName(p0);
      const cins = (defM.get(xaAirVOpArg1(nth(0n, tas))) ?? null);
      const cop = ((cins === null) ? "" : al_str(xaAirInstOp(cins)));
      const cas = ((cins === null) ? null : xaAirInstArgs(cins));
      const tb = (bi.get(al_str(xaAirVOpArg1(nth(1n, tas)))) ?? null);
      const fb = (bi.get(al_str(xaAirVOpArg1(nth(2n, tas)))) ?? null);
      const isGe = (al_equal(cop, "l.ge") ? xaAirR17sfSoleEdgeP(b, fb, tb, predsM) : null);
      const isLt = (al_equal(cop, "l.lt") ? xaAirR17sfSoleEdgeP(b, tb, fb, predsM) : null);
      const gb = (al_truthy(isGe) ? fb : (al_truthy(isLt) ? tb : -1n));
      const m1 = (
        ((al_truthy(isGe) || al_truthy(isLt)) &&
          (xaListLen(cas) === 2n) &&
          al_eq(xaAirVOpTag(nth(0n, cas)), sym("var")) &&
          al_equal(xaAirVOpArg1(nth(0n, cas)), pnm) &&
          al_eq(xaAirVOpTag(nth(1n, cas)), sym("imm-i")) &&
          al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, cas)))) &&
          (xaAirVOpArg1(nth(1n, cas)) > 0n) &&
          (xaAirVOpArg1(nth(1n, cas)) <= 1048576n))
          ? (() => {
            const sr = xaAirR17spParamStep(blks, 0n, nb, al_str(xaAirBlkName(blk)), pnm, gb, defM, idom, 0n, null);
            if (((head(sr) > 0n) && al_truthy(tail(sr)))) {
              const mx = al_wrap((head(sr) * al_div(al_wrap((xaAirVOpArg1(nth(1n, cas)) - 1n)), head(sr))));
              return mapPut(m, pnm, cons(gb, mx));
            } else {
              return m;
            }
          })()
          : m
      );
      return xaAirR17spIvHiMap(blks, al_wrap((b + 1n)), nb, bi, predsM, defM, idom, m1);
    }
  }
}

/**
 * Verify every incoming edge to param 0 of `hnm` passes either `(i 0)` or `(l.add pnm (i st))` from a block `src`
 * dominated by the `< lim` target `gb` (preventing unguarded increment wraparound!), returning `(cons st has-init0)`.
 */
// local
function xaAirR17spEdgeStep(ops: unknown, src: bigint, hnm: string, pnm: string, gb: bigint, defM: unknown, idom: unknown, nb: bigint, st: bigint, hi0: unknown): unknown {
  if ((ops === null)) {
    return cons(st, hi0);
  } else {
    const a = head(ops);
    if ((al_eq(xaAirVOpTag(a), sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(a)), hnm))) {
      const ea = xaAirVOpArg2(a);
      if ((ea === null)) {
        return cons(-1n, null);
      } else {
        const v0 = head(ea);
        const tg = xaAirVOpTag(v0);
        if ((al_eq(tg, sym("imm-i")) && al_equal(xaAirVOpArg1(v0), 0n))) {
          return xaAirR17spEdgeStep(tail(ops), src, hnm, pnm, gb, defM, idom, nb, st, true);
        } else if ((al_eq(tg, sym("var")) && al_truthy(xaAirR1DomP(gb, src, idom, nb)))) {
          const ins = (defM.get(xaAirVOpArg1(v0)) ?? null);
          const op = ((ins === null) ? "" : al_str(xaAirInstOp(ins)));
          const as = ((ins === null) ? null : xaAirInstArgs(ins));
          if ((al_equal(op, "l.add") &&
            (xaListLen(as) === 2n) &&
            al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
            al_equal(xaAirVOpArg1(nth(0n, as)), pnm) &&
            al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
            al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))) &&
            (xaAirVOpArg1(nth(1n, as)) > 0n) &&
            (xaAirVOpArg1(nth(1n, as)) <= 64n) &&
            ((st === 0n) || (st === xaAirVOpArg1(nth(1n, as)))))) {
            return xaAirR17spEdgeStep(tail(ops), src, hnm, pnm, gb, defM, idom, nb, xaAirVOpArg1(nth(1n, as)), hi0);
          } else {
            return cons(-1n, null);
          }
        } else {
          return cons(-1n, null);
        }
      }
    } else if (al_eq(xaAirVOpTag(a), sym("sw-arm"))) {
      return xaAirR17spEdgeStep(cons(nth(2n, a), tail(ops)), src, hnm, pnm, gb, defM, idom, nb, st, hi0);
    } else {
      return xaAirR17spEdgeStep(tail(ops), src, hnm, pnm, gb, defM, idom, nb, st, hi0);
    }
  }
}

// local
function xaAirR17spParamStep(blks: readonly unknown[], b: bigint, nb: bigint, hnm: string, pnm: string, gb: bigint, defM: unknown, idom: unknown, st: bigint, hi0: unknown): unknown {
  if ((b >= nb)) {
    return cons(st, hi0);
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blks, b));
    const r1 = (
      (tm === null)
        ? cons(st, hi0)
        : xaAirR17spEdgeStep(xaAirTermArgs(tm), b, hnm, pnm, gb, defM, idom, nb, st, hi0)
    );
    if ((head(r1) < 0n)) {
      return r1;
    } else {
      return xaAirR17spParamStep(blks, al_wrap((b + 1n)), nb, hnm, pnm, gb, defM, idom, head(r1), tail(r1));
    }
  }
}

/**
 * Unwrap affine constant offset `idx = (l.add idx0 (i c))` (or `(l.add (i c) idx0)`, `0 <= c <= 65536`)
 * into `(cons idx0 (+ xo (* 4 c)))` when `idx0` is non-negative or strided, so `(l.loadx i32 b (l.add p*8 56) 4 11)`
 * exposes its exact effective byte offset `11 + 4*56 = 235`!
 */
// local
function xaAirR17spUnwrapIdx(idx: string, xo: bigint, defM: unknown, depth: bigint): unknown {
  if ((depth <= 0n)) {
    return cons(idx, xo);
  } else {
    const ins = (defM.get(idx) ?? null);
    const op = ((ins === null) ? "" : al_str(xaAirInstOp(ins)));
    const as = ((ins === null) ? null : xaAirInstArgs(ins));
    if ((al_equal(op, "l.add") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))) &&
      (xaAirVOpArg1(nth(1n, as)) >= 0n) &&
      (xaAirVOpArg1(nth(1n, as)) <= 65536n))) {
      return xaAirR17spUnwrapIdx(xaAirVOpArg1(nth(0n, as)), al_wrap((xo + al_wrap((4n * xaAirVOpArg1(nth(1n, as)))))), defM, al_wrap((depth - 1n)));
    } else if ((al_equal(op, "l.add") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-i")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(0n, as)))) &&
      (xaAirVOpArg1(nth(0n, as)) >= 0n) &&
      (xaAirVOpArg1(nth(0n, as)) <= 65536n))) {
      return xaAirR17spUnwrapIdx(xaAirVOpArg1(nth(1n, as)), al_wrap((xo + al_wrap((4n * xaAirVOpArg1(nth(0n, as)))))), defM, al_wrap((depth - 1n)));
    } else {
      return cons(idx, xo);
    }
  }
}

/**
 * True when block `b` is eligible for hot region `F` of slot `(base, off)` with proven `base` length `blen`:
 * EVERY memory op inside `F` must be BOTH provably non-trapping (strictly within `[11, 11+4*blen)` or header
 * length `l.load i64 base 3`) AND provably disjoint from `[off, off+4)` (or exact `i32` access to `(base, off)`).
 */
// local
function xaAirR17spBlkOkIv(iv: readonly unknown[], i: bigint, n: bigint, b: bigint, base: string, blen: bigint, off: bigint, vt: unknown, nnM: unknown, addNnM: unknown, hiM: unknown, defM: unknown, idom: unknown, blks: readonly unknown[], nb: bigint, stCnt: bigint): bigint {
  if ((i >= n)) {
    return stCnt;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const endB = xaAirR17spEndB(blen);
    if ((!(al_truthy(xaAirR17spRangeOkP(off, 4n, endB))))) {
      return -1n;
    } else if (al_truthy(xaAirR17spPureOpP(op))) {
      return xaAirR17spBlkOkIv(iv, al_wrap((i + 1n)), n, b, base, blen, off, vt, nnM, addNnM, hiM, defM, idom, blks, nb, stCnt);
    } else if (((al_equal(op, "l.load") || al_equal(op, "l.store")) &&
      (xaAirInstAttrs(ins) === null) &&
      (xaListLen(as) >= 3n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), base) &&
      al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(2n, as)))))) {
      const ty = al_str(xaAirVOpArg1(nth(0n, as)));
      const o2 = xaAirVOpArg1(nth(2n, as));
      const sz = xaAirR2mTySz(xaAirVOpArg1(nth(0n, as)));
      const ib = (
        (al_equal(op, "l.load") && (o2 === 3n) && (sz === 8n))
          ? true
          : xaAirR17spRangeOkP(o2, sz, endB)
      );
      if ((!al_truthy(ib))) {
        return -1n;
      } else if ((al_equal(ty, "i32") && (o2 === off))) {
        if (al_equal(op, "l.load")) {
          if (((xaAirInstFacts(ins) === null) &&
            pairp(xaAirInstDsts(ins)) &&
            (tail(xaAirInstDsts(ins)) === null))) {
            return xaAirR17spBlkOkIv(iv, al_wrap((i + 1n)), n, b, base, blen, off, vt, nnM, addNnM, hiM, defM, idom, blks, nb, stCnt);
          } else {
            return -1n;
          }
        } else if (((xaListLen(as) === 4n) &&
          al_eq(xaAirVOpTag(nth(3n, as)), sym("var")) &&
          al_equal(al_str(xaAirVOpType(nth(3n, as), vt)), "i32"))) {
          return xaAirR17spBlkOkIv(iv, al_wrap((i + 1n)), n, b, base, blen, off, vt, nnM, addNnM, hiM, defM, idom, blks, nb, al_wrap((stCnt + 1n)));
        } else {
          return -1n;
        }
      } else if (al_truthy(((o2 <= off) ? al_bool((al_wrap((off - o2)) >= sz)) : al_bool((al_wrap((o2 - off)) >= 4n))))) {
        return xaAirR17spBlkOkIv(iv, al_wrap((i + 1n)), n, b, base, blen, off, vt, nnM, addNnM, hiM, defM, idom, blks, nb, stCnt);
      } else {
        return -1n;
      }
    } else if (((al_equal(op, "l.loadx") || al_equal(op, "l.storex")) &&
      (xaAirInstAttrs(ins) === null) &&
      (xaListLen(as) >= 5n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i32") &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), base) &&
      al_eq(xaAirVOpTag(nth(2n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(3n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(3n, as)), 4n) &&
      al_eq(xaAirVOpTag(nth(4n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(4n, as)))) &&
      (xaAirVOpArg1(nth(4n, as)) >= 11n) &&
      (xaAirVOpArg1(nth(4n, as)) <= 1048576n))) {
      const idx0 = xaAirVOpArg1(nth(2n, as));
      const xo0 = xaAirVOpArg1(nth(4n, as));
      const uw = xaAirR17spUnwrapIdx(idx0, xo0, defM, 2n);
      const idx = head(uw);
      const xo = tail(uw);
      const ub = xaAirR17sfUbAt(idx, b, vt, nnM, defM, idom, nb, 5n, 0n, 0n);
      const spanA = (((ub >= 0n) && (ub <= 268435456n)) ? al_wrap((al_wrap((4n * ub)) + 4n)) : -1n);
      const okA = (
        (spanA > 0n)
          ? (
            al_truthy(xaAirR17spRangeOkP(xo, spanA, endB))
              ? (
                ((xo >= off) && (al_wrap((xo - off)) >= 4n))
                  ? true
                  : (
                    ((xo <= off) && (al_wrap((off - xo)) >= spanA))
                      ? true
                      : xaAirR17spStrideDisjP(idx, xo, off, defM, blks, nb)
                  )
              )
              : null
          )
          : null
      );
      const okB = (
        (!al_truthy(okA))
          ? (
            al_truthy(xaAirR20AddNnInboundsP(idx0, xo0, b, endB, nnM, addNnM, idom, nb))
              ? xaAirR17spStrideDisjP(idx0, xo0, off, defM, blks, nb)
              : null
          )
          : null
      );
      const okC = (
        hiM.has(idx0)
          ? (() => {
            const hp = (hiM.get(idx0) ?? null);
            const hlim = tail(hp);
            const spanC = (((hlim >= 0n) && (hlim <= 268435456n)) ? al_wrap((al_wrap((4n * hlim)) + 4n)) : -1n);
            return (
              al_truthy(xaAirR1DomP(head(hp), b, idom, nb))
                ? (
                  (spanC > 0n)
                    ? (
                      al_truthy(xaAirR17spRangeOkP(xo0, spanC, endB))
                        ? (
                          (al_bool((xo0 <= off)) && al_bool((al_wrap((off - xo0)) >= spanC))) ||
                          (al_bool((xo0 >= off)) && al_bool((al_wrap((xo0 - off)) >= 4n)))
                        )
                        : null
                    )
                    : null
                )
                : null
            );
          })()
          : null
      );
      if ((al_truthy(okA) || al_truthy(okB) || al_truthy(okC))) {
        return xaAirR17spBlkOkIv(iv, al_wrap((i + 1n)), n, b, base, blen, off, vt, nnM, addNnM, hiM, defM, idom, blks, nb, stCnt);
      } else {
        return -1n;
      }
    } else {
      return -1n;
    }
  }
}

// local
function xaAirR17spBlkTermOkP(blk: unknown): boolean {
  const tm = xaAirBlkTerm(blk);
  const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
  return (
    al_bool((!(tm === null))) &&
    (
      al_bool((xaAirTermAttrs(tm) === null)) &&
      (al_equal(top, "jump") || (al_equal(top, "br") || al_equal(top, "ret")))
    )
  );
}

// local
function xaAirR17spGrowF(wl: unknown, blks: readonly unknown[], bi: unknown, base: string, blen: bigint, off: bigint, vt: unknown, nnM: unknown, addNnM: unknown, hiM: unknown, defM: unknown, idom: unknown, nb: bigint, it: unknown, fset: unknown, stTot: bigint): unknown {
  if ((wl === null)) {
    return cons(fset, stTot);
  } else {
    const b = head(wl);
    if (fset.has(b)) {
      return xaAirR17spGrowF(tail(wl), blks, bi, base, blen, off, vt, nnM, addNnM, hiM, defM, idom, nb, it, fset, stTot);
    } else {
      const blk = al_vec_ref(blks, b);
      const at = xaAirBlkAttrs(blk);
      const iv = xaAirBlkInsts(blk);
      const okH = (
        (!(al_truthy(xaAirVHasAttrP(at, "handler"))))
          ? ((!it.has(al_str(xaAirBlkName(blk)))) ? xaAirR17spBlkTermOkP(blk) : null)
          : null
      );
      const sc = (
        al_truthy(okH)
          ? xaAirR17spBlkOkIv(iv, 0n, al_len(iv), b, base, blen, off, vt, nnM, addNnM, hiM, defM, idom, blks, nb, 0n)
          : -1n
      );
      if ((sc < 0n)) {
        return xaAirR17spGrowF(tail(wl), blks, bi, base, blen, off, vt, nnM, addNnM, hiM, defM, idom, nb, it, fset, stTot);
      } else {
        const tgs = xaAirR3dbTargs(xaAirTermArgs(xaAirBlkTerm(blk)), bi, null);
        return xaAirR17spGrowF(xaRevPrepend(tgs, tail(wl)), blks, bi, base, blen, off, vt, nnM, addNnM, hiM, defM, idom, nb, it, mapPut(fset, b, true), al_wrap((stTot + sc)));
      }
    }
  }
}

/** Unordered `map-fold` predecessor pruning (zero `map-keys` sort across up to 256 rounds!). */
// local
function xaAirR17spPruneHFix(hbid: bigint, predsM: unknown, fset: unknown, rem: bigint): unknown {
  if ((rem <= 0n)) {
    return new Map();
  } else {
    const nf = al_map_fold(((acc, b, _v) => {
      if (((b === hbid) || al_truthy(xaAirR17hlAllIn((predsM.get(b) ?? null), fset)))) {
        return mapPut(acc, b, true);
      } else {
        return acc;
      }
    }), new Map(), fset);
    if ((al_len(nf) === al_len(fset))) {
      return fset;
    } else {
      return xaAirR17spPruneHFix(hbid, predsM, nf, al_wrap((rem - 1n)));
    }
  }
}

/** Verify `base` is loop-invariant on EVERY internal backedge to `hnm` inside `fset` when `bpidx >= 0`. */
// local
function xaAirR17spBeBaseOps(ops: unknown, hnm: string, base: string, bpidx: bigint): boolean {
  if ((ops === null)) {
    return true;
  } else {
    const a = head(ops);
    if ((al_eq(xaAirVOpTag(a), sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(a)), hnm))) {
      const ea = xaAirVOpArg2(a);
      if (((bpidx < xaListLen(ea)) && al_equal(nth(bpidx, ea), [sym("var"), base]))) {
        return xaAirR17spBeBaseOps(tail(ops), hnm, base, bpidx);
      } else {
        return null;
      }
    } else if (al_eq(xaAirVOpTag(a), sym("sw-arm"))) {
      return xaAirR17spBeBaseOps(cons(nth(2n, a), tail(ops)), hnm, base, bpidx);
    } else {
      return xaAirR17spBeBaseOps(tail(ops), hnm, base, bpidx);
    }
  }
}

// local
function xaAirR17spBaseInvP(ks: unknown, blks: readonly unknown[], hnm: string, base: string, bpidx: bigint): boolean {
  if (((ks === null) || (bpidx < 0n))) {
    return true;
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blks, head(ks)));
    if (((tm === null) || al_truthy(xaAirR17spBeBaseOps(xaAirTermArgs(tm), hnm, base, bpidx)))) {
      return xaAirR17spBaseInvP(tail(ks), blks, hnm, base, bpidx);
    } else {
      return null;
    }
  }
}

/** Count stores to `(base, off)` remaining inside pruned `fset` (excluding `ret` blocks) and verify a backedge to `hbid`! */
// local
function xaAirR17spFsetStats(ks: unknown, hbid: bigint, blks: readonly unknown[], bi: unknown, base: string, off: bigint, stC: bigint, hasBe: unknown): unknown {
  if ((ks === null)) {
    return cons(stC, hasBe);
  } else {
    const b = head(ks);
    const blk = al_vec_ref(blks, b);
    const iv = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
    const tgs = ((tm === null) ? null : xaAirR3dbTargs(xaAirTermArgs(tm), bi, null));
    const be1 = (al_truthy(hasBe) ? hasBe : xaAirR17spMemI(tgs, hbid));
    const sc1 = (al_equal(top, "ret") ? stC : xaAirR17spCountSt(iv, 0n, al_len(iv), base, off, stC));
    return xaAirR17spFsetStats(tail(ks), hbid, blks, bi, base, off, sc1, be1);
  }
}

// local
function xaAirR17spMemI(xs: unknown, v: bigint): boolean {
  if ((xs === null)) {
    return null;
  } else if ((head(xs) === v)) {
    return true;
  } else {
    return xaAirR17spMemI(tail(xs), v);
  }
}

// local
function xaAirR17spCountSt(iv: readonly unknown[], i: bigint, n: bigint, base: string, off: bigint, c: bigint): bigint {
  if ((i >= n)) {
    return c;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const hit = (
      al_equal(op, "l.store") &&
      (
        al_bool((xaListLen(as) === 4n)) &&
        (
          al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
          (
            al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i32") &&
            (
              al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
              (
                al_equal(xaAirVOpArg1(nth(1n, as)), base) &&
                (al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i")) && al_equal(xaAirVOpArg1(nth(2n, as)), off))
              )
            )
          )
        )
      )
    );
    return xaAirR17spCountSt(iv, al_wrap((i + 1n)), n, base, off, (al_truthy(hit) ? al_wrap((c + 1n)) : c));
  }
}

/** Collect candidate `(base . off)` pairs from all `(l.store i32 base (i off) v)` in non-ret blocks for header `hbid`. */
// local
function xaAirR17spCandsIv(fn: unknown, blks: readonly unknown[], iv: readonly unknown[], i: bigint, n: bigint, hbid: bigint, vt: unknown, defM: unknown, idom: unknown, nb: bigint, doneM: unknown, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    if ((al_equal(op, "l.store") &&
      (xaListLen(as) === 4n) &&
      (xaAirInstAttrs(ins) === null) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i32") &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(2n, as)))))) {
      const bstr = xaAirVOpArg1(nth(1n, as));
      const off = xaAirVOpArg1(nth(2n, as));
      const k = (bstr + (":" + al_str(off)));
      if (((!doneM.has(k)) &&
        al_truthy(xaAirR17spInboundsAtP(fn, blks, bstr, off, hbid, vt, defM, idom, nb)))) {
        return xaAirR17spCandsIv(fn, blks, iv, al_wrap((i + 1n)), n, hbid, vt, defM, idom, nb, doneM, mapPut(m, k, cons(bstr, off)));
      } else {
        return xaAirR17spCandsIv(fn, blks, iv, al_wrap((i + 1n)), n, hbid, vt, defM, idom, nb, doneM, m);
      }
    } else {
      return xaAirR17spCandsIv(fn, blks, iv, al_wrap((i + 1n)), n, hbid, vt, defM, idom, nb, doneM, m);
    }
  }
}

// local
function xaAirR17spCands(fn: unknown, blks: readonly unknown[], b: bigint, nb: bigint, hbid: bigint, vt: unknown, defM: unknown, idom: unknown, doneM: unknown, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    const blk = al_vec_ref(blks, b);
    const tm = xaAirBlkTerm(blk);
    const isRet = (al_bool((!(tm === null))) && al_equal(al_str(xaAirTermOp(tm)), "ret"));
    return xaAirR17spCands(fn, blks, al_wrap((b + 1n)), nb, hbid, vt, defM, idom, doneM, (
      al_truthy(isRet)
        ? m
        : xaAirR17spCandsIv(fn, blks, xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), hbid, vt, defM, idom, nb, doneM, m)
    ));
  }
}

// local
function xaAirR17spFsetOkP(fset: unknown, hbid: bigint, blks: readonly unknown[], bi: unknown, hnm: string, base: string, bpidx: bigint, off: bigint): boolean {
  if (((!fset.has(hbid)) || (al_len(fset) > 2400n))) {
    return null;
  } else {
    const ks = mapKeys(fset);
    const invOk = xaAirR17spBaseInvP(ks, blks, hnm, base, bpidx);
    const st = (
      al_truthy(invOk)
        ? xaAirR17spFsetStats(ks, hbid, blks, bi, base, off, 0n, null)
        : cons(0n, null)
    );
    return (al_truthy(invOk) ? (al_truthy(tail(st)) ? al_bool((head(st) >= 1n)) : null) : null);
  }
}

/**
 * Pick first candidate `(base . off)` for loop header `hbid` whose pruned hot region `F` contains `hbid`,
 * keeps `base` loop-invariant across every backedge, has a backedge to `hbid`, and `>= 1` non-ret store!
 */
// local
function xaAirR17spPickH(fn: unknown, ks: unknown, cm: unknown, hbid: bigint, blks: readonly unknown[], bi: unknown, predsM: unknown, vt: unknown, nnM: unknown, addNnM: unknown, hiM: unknown, defM: unknown, idom: unknown, nb: bigint, it: unknown): unknown {
  if ((ks === null)) {
    return null;
  } else {
    const pr = (cm.get(head(ks)) ?? null);
    const base = head(pr);
    const off = tail(pr);
    const blen = xaAirR17spVarLen(fn, blks, base, hbid, vt, defM, idom, nb);
    const gr = (
      (blen > 0n)
        ? xaAirR17spGrowF([hbid], blks, bi, base, blen, off, vt, nnM, addNnM, hiM, defM, idom, nb, it, new Map(), 0n)
        : cons(new Map(), 0n)
    );
    const f0 = head(gr);
    if (((!f0.has(hbid)) || (tail(gr) <= 0n))) {
      return xaAirR17spPickH(fn, tail(ks), cm, hbid, blks, bi, predsM, vt, nnM, addNnM, hiM, defM, idom, nb, it);
    } else {
      const f1 = xaAirR17spPruneHFix(hbid, predsM, f0, 256n);
      const hblk = al_vec_ref(blks, hbid);
      const hnm = al_str(xaAirBlkName(hblk));
      const bpidx = xaAirR17spFindPidx(xaAirBlkParams(hblk), base, 0n);
      if (al_truthy(xaAirR17spFsetOkP(f1, hbid, blks, bi, hnm, base, bpidx, off))) {
        return [hbid, base, off, f1, head(ks)];
      } else {
        return xaAirR17spPickH(fn, tail(ks), cm, hbid, blks, bi, predsM, vt, nnM, addNnM, hiM, defM, idom, nb, it);
      }
    }
  }
}

/** Scan candidate loop headers (`hbid = 0` or any block with `"loop-header"` attr having `>= 1` predecessor). */
// local
function xaAirR17spFindHdr(fn: unknown, blks: readonly unknown[], h: bigint, nb: bigint, bi: unknown, predsM: unknown, vt: unknown, nnM: unknown, addNnM: unknown, hiM: unknown, defM: unknown, idom: unknown, it: unknown, doneM: unknown): unknown {
  if ((h >= nb)) {
    return null;
  } else {
    const blk = al_vec_ref(blks, h);
    const isHdr = (
      pairp((predsM.get(h) ?? null))
        ? ((h === 0n) ? true : xaAirVHasAttrP(xaAirBlkAttrs(blk), "loop-header"))
        : null
    );
    if ((!al_truthy(isHdr))) {
      return xaAirR17spFindHdr(fn, blks, al_wrap((h + 1n)), nb, bi, predsM, vt, nnM, addNnM, hiM, defM, idom, it, doneM);
    } else {
      const cm = xaAirR17spCands(fn, blks, 0n, nb, h, vt, defM, idom, doneM, new Map());
      const hit = (
        (al_len(cm) === 0n)
          ? null
          : xaAirR17spPickH(fn, mapKeys(cm), cm, h, blks, bi, predsM, vt, nnM, addNnM, hiM, defM, idom, nb, it)
      );
      if ((!(hit === null))) {
        return hit;
      } else {
        return xaAirR17spFindHdr(fn, blks, al_wrap((h + 1n)), nb, bi, predsM, vt, nnM, addNnM, hiM, defM, idom, it, doneM);
      }
    }
  }
}

/** Build fresh SSA param name for each block `b in F`. */
// local
function xaAirR17spPnames(ks: unknown, vt: unknown, pnmM: unknown, taken: unknown): unknown {
  if ((ks === null)) {
    return cons(pnmM, taken);
  } else {
    const b = head(ks);
    const nm = xaAirOptLoopFreshBlk("_r17sp_", "", b, vt, taken);
    return xaAirR17spPnames(tail(ks), vt, mapPut(pnmM, b, nm), mapPut(taken, nm, true));
  }
}

/**
 * Rewrite instructions of one block `b in F`: replace `(l.load i32 base off)` with `cur`, drop `(l.store i32 base off v)`
 * updating `cur` to `v` (resolving transitively through `sub-m`).
 */
// local
function xaAirR17spRwIv(iv: readonly unknown[], i: bigint, n: bigint, base: string, off: bigint, cur: unknown, subM: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return [xaAirListToVec(reverse(acc)), cur, subM];
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    if ((al_equal(op, "l.load") &&
      (xaListLen(as) === 3n) &&
      (xaAirInstAttrs(ins) === null) &&
      (xaAirInstFacts(ins) === null) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i32") &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), base) &&
      al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(2n, as)), off) &&
      pairp(xaAirInstDsts(ins)) &&
      (tail(xaAirInstDsts(ins)) === null))) {
      const dnm = xaAirVDstName(head(xaAirInstDsts(ins)));
      return xaAirR17spRwIv(iv, al_wrap((i + 1n)), n, base, off, cur, mapPut(subM, dnm, cur), acc);
    } else if ((al_equal(op, "l.store") &&
      (xaListLen(as) === 4n) &&
      (xaAirInstAttrs(ins) === null) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i32") &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), base) &&
      al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(2n, as)), off))) {
      const nv = xaAirR17spRes(nth(3n, as), subM, 16n);
      return xaAirR17spRwIv(iv, al_wrap((i + 1n)), n, base, off, nv, subM, acc);
    } else {
      return xaAirR17spRwIv(iv, al_wrap((i + 1n)), n, base, off, cur, subM, cons(ins, acc));
    }
  }
}

// local
function xaAirR17spRes(op: unknown, subM: unknown, fuel: bigint): unknown {
  if (((fuel <= 0n) || (!(al_eq(xaAirVOpTag(op), sym("var")))))) {
    return op;
  } else {
    const v = xaAirVOpArg1(op);
    if (subM.has(v)) {
      return xaAirR17spRes((subM.get(v) ?? null), subM, al_wrap((fuel - 1n)));
    } else {
      return op;
    }
  }
}

/**
 * Emit guarded writeback stub `(old = l.load i32 base off; br (l.ne cur old) wb_do orig)` so zero memory writes
 * ever occur on 0-trip / frozen / read-only paths where memory already holds `cur` (and `cur != old` implies
 * a store occurred in the loop, proving `base` writable; zero extra live register across the loop!).
 */
// local
function xaAirR17spRwRef(ref: unknown, b: bigint, bi: unknown, fset: unknown, base: string, off: bigint, cur: unknown, vt: unknown, taken: unknown, stubs: unknown): unknown {
  const tnm = al_str(xaAirVOpArg1(ref));
  const targs = xaAirVOpArg2(ref);
  const ti = (bi.get(tnm) ?? null);
  if (((!(ti === null)) && fset.has(ti))) {
    return [[sym("blk-ref"), tnm, xaAppendFast(targs, [cur])], taken, stubs];
  } else {
    const cnm = xaAirOptLoopFreshBlk("_r17wc_", "", b, vt, taken);
    const tk1 = mapPut(taken, cnm, true);
    const snm = xaAirOptLoopFreshBlk("_r17wb_", "", b, vt, tk1);
    const tk2 = mapPut(tk1, snm, true);
    const onm = xaAirOptLoopFreshBlk("_r17wo_", "", b, vt, tk2);
    const tk3 = mapPut(tk2, onm, true);
    const dnm = xaAirOptLoopFreshBlk("_r17wd_", "", b, vt, tk3);
    const tk4 = mapPut(tk3, dnm, true);
    const ldOld = xaAirMkInst(
      [[onm, "i32"]],
      "l.load",
      [[sym("imm-type"), "i32"], [sym("var"), base], [sym("imm-i"), off]],
      null,
      null,
      null
    );
    const cmpIns = xaAirMkInst([[dnm, "b1"]], "l.ne", [cur, [sym("var"), onm]], null, null, null);
    const stIns = xaAirMkInst(
      null,
      "l.store",
      [[sym("imm-type"), "i32"], [sym("var"), base], [sym("imm-i"), off], cur],
      null,
      null,
      null
    );
    const cblk = xaAirMkBlk(
      -1n,
      cnm,
      null,
      xaAirListToVec([ldOld, cmpIns]),
      xaAirMkTerm("br", [[sym("var"), dnm], [sym("blk-ref"), snm, null], ref], null, null),
      ["cold"]
    );
    const sblk = xaAirMkBlk(
      -1n,
      snm,
      null,
      xaAirListToVec([stIns]),
      xaAirMkTerm("jump", [ref], null, null),
      ["cold"]
    );
    return [[sym("blk-ref"), cnm, null], tk4, cons(sblk, cons(cblk, stubs))];
  }
}

/**
 * Rewrite one `blk-ref` inside an external (outside-`F`) block `b`: if target is `hnm`, split edge with reload stub!
 * When `base-pidx >= 0` (`base` is param `base-pidx` of `hbid`), reload from `(nth base-pidx targs)` (valid in `b`!).
 */
// local
function xaAirR17spRwExtRef(ref: unknown, b: bigint, hnm: string, base: string, basePidx: bigint, off: bigint, vt: unknown, taken: unknown, stubs: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(ref), sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(ref)), hnm)))) {
    return [ref, taken, stubs];
  } else {
    const targs = xaAirVOpArg2(ref);
    const bop = (
      ((basePidx >= 0n) && (basePidx < xaListLen(targs)))
        ? nth(basePidx, targs)
        : [sym("var"), base]
    );
    const snm = xaAirOptLoopFreshBlk("_r17rl_", "", b, vt, taken);
    const vnm = xaAirOptLoopFreshBlk("_r17rv_", "", b, vt, mapPut(taken, snm, true));
    const ldIns = xaAirMkInst(
      [[vnm, "i32"]],
      "l.load",
      [[sym("imm-type"), "i32"], bop, [sym("imm-i"), off]],
      null,
      null,
      null
    );
    const sblk = xaAirMkBlk(
      -1n,
      snm,
      null,
      xaAirListToVec([ldIns]),
      xaAirMkTerm("jump", [[sym("blk-ref"), hnm, xaAppendFast(targs, [[sym("var"), vnm]])]], null, null),
      ((b === 0n) ? null : ["cold"])
    );
    return [[sym("blk-ref"), snm, null], mapPut(mapPut(taken, snm, true), vnm, true), cons(sblk, stubs)];
  }
}

// local
function xaAirR17spRwExtOps(ops: unknown, b: bigint, hnm: string, base: string, basePidx: bigint, off: bigint, vt: unknown, taken: unknown, stubs: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return [reverse(acc), taken, stubs];
  } else {
    const a = head(ops);
    if (al_eq(xaAirVOpTag(a), sym("blk-ref"))) {
      const r = xaAirR17spRwExtRef(a, b, hnm, base, basePidx, off, vt, taken, stubs);
      return xaAirR17spRwExtOps(tail(ops), b, hnm, base, basePidx, off, vt, nth(1n, r), nth(2n, r), cons(nth(0n, r), acc));
    } else if (al_eq(xaAirVOpTag(a), sym("sw-arm"))) {
      const r = xaAirR17spRwExtRef(nth(2n, a), b, hnm, base, basePidx, off, vt, taken, stubs);
      return xaAirR17spRwExtOps(tail(ops), b, hnm, base, basePidx, off, vt, nth(1n, r), nth(2n, r), cons([sym("sw-arm"), nth(1n, a), nth(0n, r)], acc));
    } else {
      return xaAirR17spRwExtOps(tail(ops), b, hnm, base, basePidx, off, vt, taken, stubs, cons(a, acc));
    }
  }
}

/**
 * Rewrite all blocks `0..nb-1` for promoted slot `(base, off)` across hot region `fset`.
 * Guarded exit writeback compares `cur` against current memory `(l.load i32 base off)` so zero stores occur on frozen/0-trip paths!
 */
// local
function xaAirR17spRwBlks(blks: readonly unknown[], b: bigint, nb: bigint, bi: unknown, fset: unknown, hnm: string, base: string, basePidx: bigint, off: bigint, pnmM: unknown, vt: unknown, taken: unknown, subM: unknown, stubs: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return [reverse(acc), subM, reverse(stubs), taken];
  } else {
    const blk = al_vec_ref(blks, b);
    const iv = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
    const tas = ((tm === null) ? null : xaAirTermArgs(tm));
    if ((!fset.has(b))) {
      if ((tm === null)) {
        return xaAirR17spRwBlks(blks, al_wrap((b + 1n)), nb, bi, fset, hnm, base, basePidx, off, pnmM, vt, taken, subM, stubs, cons(blk, acc));
      } else {
        const er = xaAirR17spRwExtOps(tas, b, hnm, base, basePidx, off, vt, taken, stubs, null);
        const ntm = xaAirMkTerm(top, nth(0n, er), xaAirTermSrc(tm), xaAirTermAttrs(tm));
        const nblk = xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), iv, ntm, xaAirBlkAttrs(blk));
        return xaAirR17spRwBlks(blks, al_wrap((b + 1n)), nb, bi, fset, hnm, base, basePidx, off, pnmM, vt, nth(1n, er), subM, nth(2n, er), cons(nblk, acc));
      }
    } else {
      const pnm = (pnmM.get(b) ?? null);
      const nps = xaAppendFast(xaAirBlkParams(blk), [[pnm, "i32"]]);
      const ir = xaAirR17spRwIv(iv, 0n, al_len(iv), base, off, [sym("var"), pnm], subM, null);
      const niv0 = nth(0n, ir);
      const cur = nth(1n, ir);
      const sm1 = nth(2n, ir);
      if (al_equal(top, "ret")) {
        const wbnm = xaAirOptLoopFreshBlk("_r17rw_", "", b, vt, taken);
        const tk1 = mapPut(taken, wbnm, true);
        const rtnm = xaAirOptLoopFreshBlk("_r17rt_", "", b, vt, tk1);
        const tk2 = mapPut(tk1, rtnm, true);
        const onm = xaAirOptLoopFreshBlk("_r17ro_", "", b, vt, tk2);
        const tk3 = mapPut(tk2, onm, true);
        const dnm = xaAirOptLoopFreshBlk("_r17rd_", "", b, vt, tk3);
        const tk4 = mapPut(tk3, dnm, true);
        const ldOld = xaAirMkInst(
          [[onm, "i32"]],
          "l.load",
          [[sym("imm-type"), "i32"], [sym("var"), base], [sym("imm-i"), off]],
          null,
          null,
          null
        );
        const cmpIns = xaAirMkInst([[dnm, "b1"]], "l.ne", [cur, [sym("var"), onm]], null, null, null);
        const stIns = xaAirMkInst(
          null,
          "l.store",
          [[sym("imm-type"), "i32"], [sym("var"), base], [sym("imm-i"), off], cur],
          null,
          null,
          null
        );
        const niv = xaAirListToVec(xaAppendFast(reverse(xaAirOptGvnPrefix(niv0, 0n, al_len(niv0), null)), [ldOld, cmpIns]));
        const ntm = xaAirMkTerm(
          "br",
          [[sym("var"), dnm], [sym("blk-ref"), wbnm, null], [sym("blk-ref"), rtnm, null]],
          null,
          null
        );
        const nblk = xaAirMkBlk(b, xaAirBlkName(blk), nps, niv, ntm, xaAirBlkAttrs(blk));
        const wbBlk = xaAirMkBlk(
          -1n,
          wbnm,
          null,
          xaAirListToVec([stIns]),
          xaAirMkTerm("jump", [[sym("blk-ref"), rtnm, null]], null, null),
          null
        );
        const rtBlk = xaAirMkBlk(-1n, rtnm, null, xaAirListToVec(null), tm, null);
        return xaAirR17spRwBlks(blks, al_wrap((b + 1n)), nb, bi, fset, hnm, base, basePidx, off, pnmM, vt, tk4, sm1, cons(rtBlk, cons(wbBlk, stubs)), cons(nblk, acc));
      } else if (al_equal(top, "jump")) {
        const rr = xaAirR17spRwRef(nth(0n, tas), b, bi, fset, base, off, cur, vt, taken, stubs);
        const ntm = xaAirMkTerm("jump", [nth(0n, rr)], xaAirTermSrc(tm), xaAirTermAttrs(tm));
        const nblk = xaAirMkBlk(b, xaAirBlkName(blk), nps, niv0, ntm, xaAirBlkAttrs(blk));
        return xaAirR17spRwBlks(blks, al_wrap((b + 1n)), nb, bi, fset, hnm, base, basePidx, off, pnmM, vt, nth(1n, rr), sm1, nth(2n, rr), cons(nblk, acc));
      } else {
        const r1 = xaAirR17spRwRef(nth(1n, tas), b, bi, fset, base, off, cur, vt, taken, stubs);
        const r2 = xaAirR17spRwRef(nth(2n, tas), b, bi, fset, base, off, cur, vt, nth(1n, r1), nth(2n, r1));
        const ntm = xaAirMkTerm("br", [nth(0n, tas), nth(0n, r1), nth(0n, r2)], xaAirTermSrc(tm), xaAirTermAttrs(tm));
        const nblk = xaAirMkBlk(b, xaAirBlkName(blk), nps, niv0, ntm, xaAirBlkAttrs(blk));
        return xaAirR17spRwBlks(blks, al_wrap((b + 1n)), nb, bi, fset, hnm, base, basePidx, off, pnmM, vt, nth(1n, r2), sm1, nth(2n, r2), cons(nblk, acc));
      }
    }
  }
}

// local
function xaAirR17spParamVars(ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    return xaAirR17spParamVars(tail(ps), cons([sym("var"), xaAirVParamName(head(ps))], acc));
  }
}

/** Rewrite `len-of`/`len-lin` peer facts on renamed preheader params, keeping 2-element shape when facts are absent. */
// local
function xaAirR17spPreFacts(ps: unknown, sm: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const p = head(ps);
    const np = (
      ((xaListLen(p) >= 3n) && pairp(nth(2n, p)))
        ? [nth(0n, p), nth(1n, p), xaAirR16a4RenFacts(nth(2n, p), sm, null)]
        : p
    );
    return xaAirR17spPreFacts(tail(ps), sm, cons(np, acc));
  }
}

/** Pass 1 of entry preheader param renaming: allocate fresh names and build old -> new `sm` map. */
// local
function xaAirR17spPreParamsGo(ps: unknown, vt: unknown, taken: unknown, sm: unknown, pacc: unknown, aacc: unknown): unknown {
  if ((ps === null)) {
    return [xaAirR17spPreFacts(reverse(pacc), sm, null), reverse(aacc), taken];
  } else {
    const p = head(ps);
    const old = xaAirVParamName(p);
    const nm = xaAirOptLoopFreshBlk("_r17ep_", "", xaListLen(pacc), vt, taken);
    const np = ((xaListLen(p) >= 3n) ? [nm, nth(1n, p), nth(2n, p)] : [nm, nth(1n, p)]);
    return xaAirR17spPreParamsGo(tail(ps), vt, mapPut(taken, nm, true), mapPut(sm, old, [sym("var"), nm]), cons(np, pacc), cons([sym("var"), nm], aacc));
  }
}

/** Freshly rename block 0 params and their `len-of`/`len-lin` facts for the new entry preheader `_r17pre_`. */
// local
function xaAirR17spPreParams(ps: unknown, vt: unknown, taken: unknown, pacc: unknown, aacc: unknown): unknown {
  return xaAirR17spPreParamsGo(ps, vt, taken, new Map(), pacc, aacc);
}

// local
function xaAirR17spFindPreBase(origPs: unknown, prePs: unknown, base: string): string {
  if ((origPs === null)) {
    return base;
  } else if (al_equal(xaAirVParamName(head(origPs)), base)) {
    return xaAirVParamName(head(prePs));
  } else {
    return xaAirR17spFindPreBase(tail(origPs), tail(prePs), base);
  }
}

/** Single round of R17-1 generalized loop-header (`hbid == 0` OR interior `hbid > 0`) region scalar promotion. */
// local
function xaAirR17spPromOne(fn: unknown, doneM: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return cons(fn, doneM);
  } else {
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    if ((nb < 3n)) {
      return cons(fn, doneM);
    } else {
      const bi = xaAirFnBlkidx(fn);
      const vt = xaAirFnValtbl(fn);
      const pri = xaAirOptBlksPri(blks, bi);
      const predsM = nth(0n, pri);
      const rpo = nth(1n, pri);
      const idom = nth(2n, pri);
      if ((!(xaListLen(rpo) === nb))) {
        return cons(fn, doneM);
      } else {
        const defM = nth(0n, xaAirR1ScanBlks(blks, 0n, nb, new Map(), new Map(), new Map(), new Map()));
        const nn0 = xaAirR17sfScanNn(blks, 0n, nb, bi, predsM, defM, xaAirR17sfParamNn(xaAirFnParams(fn), new Map()));
        const nnM = xaAirR17sfScanNnJoins(blks, 0n, nb, bi, predsM, defM, idom, nn0);
        const addNnM = xaAirR20AddNnMap(nnM, defM);
        const hiM = xaAirR17spIvHiMap(blks, 0n, nb, bi, predsM, defM, idom, new Map());
        const it = xaAirDbpInstTgtsBlks(blks, 0n, nb, new Map());
        const hit = xaAirR17spFindHdr(fn, blks, 0n, nb, bi, predsM, vt, nnM, addNnM, hiM, defM, idom, it, doneM);
        if ((hit === null)) {
          return cons(fn, doneM);
        } else {
          const hbid = nth(0n, hit);
          const base = nth(1n, hit);
          const off = nth(2n, hit);
          const fset = nth(3n, hit);
          const dkey = nth(4n, hit);
          const hblk = al_vec_ref(blks, hbid);
          const hnm = al_str(xaAirBlkName(hblk));
          const bpidx = xaAirR17spFindPidx(xaAirBlkParams(hblk), base, 0n);
          const pnr = xaAirR17spPnames(mapKeys(fset), vt, new Map(), bi);
          const pnmM = head(pnr);
          const tk0 = tail(pnr);
          const rr = xaAirR17spRwBlks(blks, 0n, nb, bi, fset, hnm, base, bpidx, off, pnmM, vt, tk0, new Map(), null, null);
          const sm0 = nth(1n, rr);
          const n0 = al_len(sm0);
          const sm = ((n0 === 0n) ? sm0 : xaAirR2mFlatten(mapKeys(sm0), sm0, al_wrap((n0 + 2n)), new Map()));
          if (((sm === null) || ((al_len(sm) > 0n) && (!(al_truthy(xaAirR2uFactsCleanP(fn, blks, sm))))))) {
            return cons(fn, doneM);
          } else if ((hbid > 0n)) {
            const allBlks = xaAirListToVec(xaAppendFast(nth(0n, rr), nth(2n, rr)));
            const b2 = ((al_len(sm) === 0n) ? allBlks : xaAirOptApplySubstBlks(allBlks, 0n, al_len(allBlks), sm, null));
            return cons(xaAirOptLCfgDce(xaAirOptRebuildFn(fn, b2)), mapPut(doneM, dkey, true));
          } else {
            const tk1 = nth(3n, rr);
            const preNm = xaAirOptLoopFreshBlk("_r17pre_", "", 0n, vt, tk1);
            const vinit = xaAirOptLoopFreshBlk("_r17iv_", "", 0n, vt, mapPut(tk1, preNm, true));
            const pp = xaAirR17spPreParams(xaAirFnParams(fn), vt, mapPut(mapPut(tk1, preNm, true), vinit, true), null, null);
            const prePs = nth(0n, pp);
            const preArgs = nth(1n, pp);
            const preBase = xaAirR17spFindPreBase(xaAirFnParams(fn), prePs, base);
            const ldInit = xaAirMkInst(
              [[vinit, "i32"]],
              "l.load",
              [[sym("imm-type"), "i32"], [sym("var"), preBase], [sym("imm-i"), off]],
              null,
              null,
              null
            );
            const preBlk = xaAirMkBlk(
              0n,
              preNm,
              prePs,
              xaAirListToVec([ldInit]),
              xaAirMkTerm(
                "jump",
                [[sym("blk-ref"), hnm, xaAppendFast(preArgs, [[sym("var"), vinit]])]],
                null,
                null
              ),
              null
            );
            const allBlks = xaAirListToVec(cons(preBlk, xaAppendFast(nth(0n, rr), nth(2n, rr))));
            const b2 = ((al_len(sm) === 0n) ? allBlks : xaAirOptApplySubstBlks(allBlks, 0n, al_len(allBlks), sm, null));
            return cons(
              xaAirOptLCfgDce(
                xaAirOptRebuildFn(
                  xaAirMkFn(
                    xaAirFnName(fn),
                    prePs,
                    xaAirFnRets(fn),
                    xaAirFnEffects(fn),
                    xaAirFnCaps(fn),
                    b2,
                    xaAirFnValtbl(fn),
                    xaAirFnValord(fn),
                    xaAirFnBlkidx(fn),
                    xaAirFnAttrs(fn)
                  ),
                  b2
                )
              ),
              mapPut(doneM, dkey, true)
            );
          }
        }
      }
    }
  }
}

// local
function xaAirR17spRounds(fn: unknown, doneM: unknown, rem: bigint): unknown {
  if ((rem <= 0n)) {
    return fn;
  } else {
    const r = xaAirR17spPromOne(fn, doneM);
    if (al_eq(head(r), fn)) {
      return fn;
    } else {
      return xaAirR17spRounds(head(r), tail(r), al_wrap((rem - 1n)));
    }
  }
}

export function xaAirOptR17PromEntryLoopFn(fn: unknown): unknown {
  return xaAirR17spRounds(fn, new Map(), 6n);
}

/** Edge-specific `nn-m` enrichment along `p -> k` (sound for any `pc[k] >= 1` because callers intersect ALL preds!). */
// local
function xaAirR18lpEdgeNn(p: bigint, k: bigint, blks: readonly unknown[], defM: unknown, vt: unknown, nnM: unknown, l1: unknown): unknown {
  const pblk = al_vec_ref(blks, p);
  const tm = xaAirBlkTerm(pblk);
  const knm = al_str(xaAirBlkName(al_vec_ref(blks, k)));
  if (((tm === null) || (!(al_equal(al_str(xaAirTermOp(tm)), "br"))))) {
    return nnM;
  } else {
    const tas = xaAirTermArgs(tm);
    const isT = (
      al_bool((xaListLen(tas) >= 3n)) &&
      (
        al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")) &&
        (
          al_equal(al_str(xaAirVOpArg1(nth(1n, tas))), knm) &&
          (
            al_bool((!(al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref"))))) ||
            al_bool((!(al_equal(al_str(xaAirVOpArg1(nth(2n, tas))), knm))))
          )
        )
      )
    );
    const pr = (al_truthy(isT) ? xaAirR3lpBrUltPair(nth(0n, tas), defM, vt) : null);
    if ((!(pr === null))) {
      const base = head(pr);
      const nn1 = mapPut(nnM, xaAirR3lpPairKey(base, tail(pr)), true);
      const ci = (defM.get(xaAirVOpArg1(nth(0n, tas))) ?? null);
      const a0 = ((!(ci === null)) ? nth(0n, xaAirInstArgs(ci)) : null);
      const ak = (
        ((!(a0 === null)) && al_eq(xaAirVOpTag(a0), sym("var")))
          ? xaAirR6R3lpAddKey(xaAirVOpArg1(a0), defM)
          : null
      );
      const nn2 = ((ak === null) ? nn1 : mapPut(nn1, xaAirR3lpPairKey(base, ak), true));
      const nn2b = (
        ((!(a0 === null)) && al_eq(xaAirVOpTag(a0), sym("var")))
          ? xaAirR6R3lpAddMod8Hi(base, xaAirVOpArg1(a0), defM, vt, nn2)
          : nn2
      );
      const ml = ((a0 === null) ? 0n : xaAirR6R3lpUltMinLen(a0, defM, vt));
      const oml = (nn2b.get(("ml:" + base)) ?? null);
      if (((ml > 0n) && ((oml === null) || (ml > oml)))) {
        return mapPut(nn2b, ("ml:" + base), ml);
      } else {
        return nn2b;
      }
    } else if ((al_truthy(isT) && al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")))) {
      const ci = (defM.get(xaAirVOpArg1(nth(0n, tas))) ?? null);
      const cas = (((!(ci === null)) && al_equal(al_str(xaAirInstOp(ci)), "l.ult")) ? xaAirInstArgs(ci) : null);
      if (((xaListLen(cas) === 2n) &&
        al_eq(xaAirVOpTag(nth(1n, cas)), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, cas)))) &&
        (xaAirVOpArg1(nth(1n, cas)) > 0n))) {
        return xaAirR3lpNnConstUlt(nth(0n, cas), xaAirVOpArg1(nth(1n, cas)), defM, vt, nnM, l1);
      } else if ((xaListLen(cas) === 2n)) {
        return xaAirR6R3lpAddWgUlt(nth(0n, cas), nth(1n, cas), defM, vt, nnM);
      } else {
        return nnM;
      }
    } else {
      return nnM;
    }
  }
}

/**
 * Intersect two `nn-m` maps soundly via unordered `map-fold` over the smaller map (zero `map-keys` sort):
 * pointer-eq / exact equality for `t`/pair values, `min` for numeric `ml:`/`d:` bounds!
 */
// local
function xaAirR18lpInterMaps(m1: unknown, m2: unknown): unknown {
  const sw = al_bool((al_len(m1) > al_len(m2)));
  const sm = (al_truthy(sw) ? m2 : m1);
  const bg = (al_truthy(sw) ? m1 : m2);
  if ((al_len(sm) === 0n)) {
    return new Map();
  } else {
    return al_map_fold(((acc, k, v1) => {
      const v2 = (bg.get(k) ?? null);
      if ((v2 === null)) {
        return acc;
      } else if ((al_eq(v1, v2) || al_equal(v1, v2))) {
        return mapPut(acc, k, v1);
      } else if ((al_truthy(xaAirS3FixnumP(v1)) && al_truthy(xaAirS3FixnumP(v2)))) {
        return mapPut(acc, k, ((v1 < v2) ? v1 : v2));
      } else {
        return acc;
      }
    }), new Map(), sm);
  }
}

// local
function xaAirR18lpMergePreds(ps: unknown, b: bigint, blks: readonly unknown[], defM: unknown, vt: unknown, outM: unknown, l1: unknown, cur: unknown): unknown {
  if ((ps === null)) {
    return cur;
  } else {
    const p = head(ps);
    const po = (outM.get(p) ?? null);
    if ((po === null)) {
      return null;
    } else {
      const em = xaAirR18lpEdgeNn(p, b, blks, defM, vt, po, l1);
      return xaAirR18lpMergePreds(tail(ps), b, blks, defM, vt, outM, l1, ((cur === null) ? em : xaAirR18lpInterMaps(cur, em)));
    }
  }
}

/**
 * Extended header-safety check: when `allow-fbip-p` is true (ONLY for `lpres-m` length-preservation), also permits
 * fixed-length `rt_fbip_*_vec_set`, read-only `rt_w1d_vec_writable`, and `l.tc.load` -- strictly rejecting resizing ops!
 */
// local
function xaAirR18lpInstsSafeP(iv: readonly unknown[], i: bigint, n: bigint, lpM: unknown, vt: unknown, nnM: unknown, l1: unknown, m8: unknown, allowFbipP: unknown): boolean {
  if ((i >= n)) {
    return true;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    if ((al_equal(op, "call") || al_equal(op, "call.u"))) {
      if (((xaListLen(as) >= 2n) &&
        al_eq(xaAirVOpTag(head(as)), sym("imm-sym")) &&
        lpM.has(al_str(xaAirVOpArg1(head(as)))))) {
        return xaAirR18lpInstsSafeP(iv, al_wrap((i + 1n)), n, lpM, vt, nnM, l1, m8, allowFbipP);
      } else {
        return null;
      }
    } else if ((al_equal(op, "call.rt") &&
      pairp(as) &&
      al_eq(xaAirVOpTag(head(as)), sym("imm-sym")) &&
      al_truthy((() => {
        const sn = al_str(xaAirVOpArg1(head(as)));
        return al_or(
          xaBeX64NoreturnRtP(sn),
          () => (
            al_truthy(allowFbipP)
              ? al_or(xaAirR18alFbipSetRtP(sn), () => al_equal(sn, "rt_w1d_vec_writable"))
              : null
          )
        );
      })()))) {
      return xaAirR18lpInstsSafeP(iv, al_wrap((i + 1n)), n, lpM, vt, nnM, l1, m8, allowFbipP);
    } else if ((al_truthy(allowFbipP) && al_equal(op, "l.tc.load"))) {
      return xaAirR18lpInstsSafeP(iv, al_wrap((i + 1n)), n, lpM, vt, nnM, l1, m8, allowFbipP);
    } else if (al_truthy(xaAirR3lpHdrSafeOpP(op, as, vt, nnM, l1, m8))) {
      return xaAirR18lpInstsSafeP(iv, al_wrap((i + 1n)), n, lpM, vt, nnM, l1, m8, allowFbipP);
    } else {
      return null;
    }
  }
}

// local
function xaAirR18lpRpoSafeP(rpo: unknown, blks: readonly unknown[], nb: bigint, predsM: unknown, idom: unknown, pc: unknown, defM: unknown, lpM: unknown, vt: unknown, l1: unknown, m8: unknown, allowFbipP: unknown, pvkM0: unknown, outM: unknown): boolean {
  if ((rpo === null)) {
    return true;
  } else {
    const b = head(rpo);
    const blk = al_vec_ref(blks, b);
    const ps = (predsM.get(b) ?? null);
    const nn0 = ((b === 0n) ? pvkM0 : (pairp(ps) ? (() => {
      const mg = xaAirR18lpMergePreds(ps, b, blks, defM, vt, outM, l1, null);
      if ((!(mg === null))) {
        return mg;
      } else {
        const id = (vecp(idom) ? al_vec_ref(idom, b) : (idom.get(b) ?? null));
        const io = (((!(id === null)) && (id >= 0n)) ? (outM.get(id) ?? null) : null);
        if ((io === null)) {
          return pvkM0;
        } else {
          return io;
        }
      }
    })() : pvkM0));
    const nn1 = (
      (b > 0n)
        ? xaAirR3lpNnAddPs(
          xaAirBlkParams(blk),
          0n,
          blks,
          ps,
          al_str(xaAirBlkName(blk)),
          idom,
          pc,
          defM,
          vt,
          nn0,
          l1
        )
        : nn0
    );
    const iv = xaAirBlkInsts(blk);
    if ((!(al_truthy(xaAirR18lpInstsSafeP(iv, 0n, al_len(iv), lpM, vt, nn1, l1, m8, allowFbipP))))) {
      return null;
    } else {
      return xaAirR18lpRpoSafeP(tail(rpo), blks, nb, predsM, idom, pc, defM, lpM, vt, l1, m8, allowFbipP, pvkM0, mapPut(outM, b, nn1));
    }
  }
}

export function xaAirR18lpHdrSafePEx(fn: unknown, blks: readonly unknown[], nb: bigint, lpM: unknown, allowFbipP: unknown): boolean {
  const bi = xaAirFnBlkidx(fn);
  const vt = xaAirFnValtbl(fn);
  const pri = xaAirOptBlksPri(blks, bi);
  const predsM = nth(0n, pri);
  const rpo = nth(1n, pri);
  const idom = nth(2n, pri);
  if ((!(xaListLen(rpo) === nb))) {
    return null;
  } else {
    const pc = xaAirOptLDpPredCounts(blks, 0n, nb, bi, new Map());
    const defM = nth(0n, xaAirR1ScanBlks(blks, 0n, nb, new Map(), new Map(), new Map(), new Map()));
    const m8M = xaAirR6R3lpCollectM8(blks, nb, defM, vt);
    const pvkM0 = mapPut(new Map(), "x00pvk", xaAirR3lpPvkOf(vt, null));
    return xaAirR18lpRpoSafeP(rpo, blks, nb, predsM, idom, pc, defM, lpM, vt, null, m8M, allowFbipP, pvkM0, new Map());
  }
}

export function xaAirR18lpHdrSafeP(fn: unknown, blks: readonly unknown[], nb: bigint, lpM: unknown): boolean {
  return xaAirR18lpHdrSafePEx(fn, blks, nb, lpM, null);
}

/** Parallel Jacobi step for `xa-air-r18lp-collect` (monotone least fixed point; exact when `rem >= |fns|`). */
// local
function xaAirR18lpCheckOne(t0: unknown): unknown {
  const fn = nth(0n, t0);
  const ptwM = nth(1n, t0);
  const badM = nth(2n, t0);
  const lpM = nth(3n, t0);
  const nm = xaAirFnName(fn);
  const at = xaAirFnAttrs(fn);
  const blks = xaAirFnBlocks(fn);
  const nb = al_len(blks);
  const ps0 = ((nb >= 1n) ? xaAirBlkParams(al_vec_ref(blks, 0n)) : null);
  const p0nm = (pairp(ps0) ? xaAirVParamName(head(ps0)) : null);
  const visOk = (
    (!badM.has(nm))
      ? (
        (!(al_truthy(xaAirVHasAttrP(at, "ffi-export"))))
          ? (
            ptwM.has(nm)
              ? true
              : al_or(xaAirVHasAttrP(at, "mod-local"), () => xaAirVHasAttrP(at, "closed-world"))
          )
          : null
      )
      : null
  );
  const ok0 = (
    al_truthy(visOk)
      ? (
        (!lpM.has(nm))
          ? (
            (xaListLen(xaAirFnRets(fn)) === 1n)
              ? ((!(p0nm === null)) ? xaAirR18lpHdrSafeP(fn, blks, nb, lpM) : null)
              : null
          )
          : null
      )
      : null
  );
  const pm = (al_truthy(ok0) ? xaAirR3lpScanBlks(blks, 0n, nb, xaAirFnBlkidx(fn), new Map()) : null);
  const eqm = (
    al_truthy(ok0)
      ? xaAirR3lpEqFix(blks, nb, lpM, mapKeys(pm), pm, mapPut(new Map(), p0nm, true), 8n)
      : null
  );
  const p0Eds = (
    al_truthy(ok0)
      ? xaAirUivInEdges(blks, 0n, nb, al_str(xaAirBlkName(al_vec_ref(blks, 0n))), 0n, null)
      : null
  );
  const b0Ok = ((p0Eds === null) ? true : xaAirR3lpEdsInEqmP(p0Eds, eqm));
  if ((al_truthy(ok0) && al_truthy(b0Ok) && al_truthy(xaAirR3lpBlksRet0P(blks, 0n, nb, nm, lpM, eqm)))) {
    return nm;
  } else {
    return null;
  }
}

// local
function xaAirR18lpCollectMk(fns: unknown, ptwM: unknown, badM: unknown, lpM: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaAirR18lpCollectMk(tail(fns), ptwM, badM, lpM, cons([head(fns), ptwM, badM, lpM], acc));
  }
}

// local
function xaAirR18lpCollectUnp(v: readonly unknown[], i: bigint, n: bigint, lpM: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return cons(lpM, chg);
  } else {
    const nm = al_vec_ref(v, i);
    return xaAirR18lpCollectUnp(v, al_wrap((i + 1n)), n, ((nm === null) ? lpM : mapPut(lpM, nm, true)), (al_truthy(chg) ? chg : al_bool((!(nm === null)))));
  }
}

// local
function xaAirR18lpCollectStep(fns: unknown, ptwM: unknown, badM: unknown, lpM: unknown, chg: unknown): unknown {
  if (((chg === null) && (xaListLen(fns) >= 8n))) {
    const rv = pmapVec(xaAirR18lpCheckOne, xaAirR18lpCollectMk(fns, ptwM, badM, lpM, null));
    return xaAirR18lpCollectUnp(rv, 0n, al_len(rv), lpM, null);
  } else if ((fns === null)) {
    return cons(lpM, chg);
  } else {
    const nm = xaAirR18lpCheckOne([head(fns), ptwM, badM, lpM]);
    return xaAirR18lpCollectStep(tail(fns), ptwM, badM, ((nm === null) ? lpM : mapPut(lpM, nm, true)), (al_truthy(chg) ? chg : al_bool((!(nm === null)))));
  }
}

export function xaAirR18lpCollect(fns: unknown, ptwM: unknown, badM: unknown, lpM: unknown, rem: bigint): unknown {
  if ((rem <= 0n)) {
    return lpM;
  } else {
    const r = xaAirR18lpCollectStep(fns, ptwM, badM, lpM, null);
    if (al_truthy(tail(r))) {
      return xaAirR18lpCollect(fns, ptwM, badM, head(r), al_wrap((rem - 1n)));
    } else {
      return head(r);
    }
  }
}

// local
function xaAirR18alEqm(fn: unknown, blks: readonly unknown[], nb: bigint, lpM: unknown): unknown {
  const ps = xaAirFnParams(fn);
  if (((nb < 1n) || (ps === null) || (!(al_truthy(xaAirR18lpHdrSafeP(fn, blks, nb, lpM)))))) {
    return new Map();
  } else {
    const p0nm = xaAirVParamName(head(ps));
    const pm = xaAirR3lpScanBlks(blks, 0n, nb, xaAirFnBlkidx(fn), new Map());
    return xaAirR3lpEqFix(blks, nb, lpM, mapKeys(pm), pm, mapPut(new Map(), p0nm, true), 8n);
  }
}

// local
function xaAirR18alScanCall(caller: string, eqm: unknown, p0lv: bigint, hdrOk: unknown, as: unknown, vt: unknown, accM: unknown): unknown {
  if (((as === null) || (!(al_eq(xaAirVOpTag(head(as)), sym("imm-sym")))) || (tail(as) === null))) {
    return accM;
  } else {
    const cnm = al_str(xaAirVOpArg1(head(as)));
    const a0 = nth(1n, as);
    if ((al_truthy(hdrOk) &&
      al_equal(cnm, caller) &&
      al_eq(xaAirVOpTag(a0), sym("var")) &&
      eqm.has(xaAirVOpArg1(a0)))) {
      return accM;
    } else {
      const anm = (al_eq(xaAirVOpTag(a0), sym("var")) ? xaAirVOpArg1(a0) : "");
      const lv0 = ((al_truthy(hdrOk) && (al_len(anm) > 0n)) ? xaAirR9alLenVal(xaAirVValFacts(anm, vt)) : -1n);
      const lv = ((lv0 >= 0n) ? lv0 : ((al_truthy(hdrOk) && (p0lv >= 0n) && eqm.has(anm)) ? p0lv : -1n));
      return xaAirR9alMerge(accM, cnm, lv);
    }
  }
}

// local
function xaAirR18alScanIv(iv: readonly unknown[], i: bigint, n: bigint, caller: string, eqm: unknown, p0lv: bigint, hdrOk: unknown, vt: unknown, accM: unknown): unknown {
  if ((i >= n)) {
    return accM;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    return xaAirR18alScanIv(iv, al_wrap((i + 1n)), n, caller, eqm, p0lv, hdrOk, vt, (
      (al_equal(op, "call") || al_equal(op, "call.u"))
        ? xaAirR18alScanCall(caller, eqm, p0lv, hdrOk, xaAirInstArgs(ins), vt, accM)
        : accM
    ));
  }
}

// local
function xaAirR18alScanBlks(blks: readonly unknown[], b: bigint, nb: bigint, caller: string, eqm: unknown, p0lv: bigint, hdrOk: unknown, vt: unknown, accM: unknown): unknown {
  if ((b >= nb)) {
    return accM;
  } else {
    const blk = al_vec_ref(blks, b);
    const iv = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
    const m1 = xaAirR18alScanIv(iv, 0n, al_len(iv), caller, eqm, p0lv, hdrOk, vt, accM);
    const m2 = (
      (al_equal(top, "tailcall") || al_equal(top, "tailcall.u"))
        ? xaAirR18alScanCall(caller, eqm, p0lv, hdrOk, xaAirTermArgs(tm), vt, m1)
        : m1
    );
    return xaAirR18alScanBlks(blks, al_wrap((b + 1n)), nb, caller, eqm, p0lv, hdrOk, vt, m2);
  }
}

/**
 * True when runtime helper `sn` is a fixed-length typed-vector element mutator (`rt_fbip_*_vec_set`):
 * always returns a typed vector of the EXACT same runtime length and kind as its arg 0 (never resizes!).
 */
// local
function xaAirR18alFbipSetRtP(sn: string): boolean {
  return (
    al_equal(sn, "rt_fbip_i32_vec_set") ||
    (
      al_equal(sn, "rt_fbip_i64_vec_set") ||
      (
        al_equal(sn, "rt_fbip_f64_vec_set") ||
        (al_equal(sn, "rt_fbip_f32_vec_set") || al_equal(sn, "rt_fbip_u8_vec_set"))
      )
    )
  );
}

/**
 * Extend `eqm` (vars proven same runtime length as `p0nm`) through `lp-m` calls, `rt_fbip_*_vec_set` calls,
 * `l.select`, and non-entry merge block params (used ONLY for `(len-is N)` call-argument propagation, never
 * to relax header-safety `xa-air-r18lp-hdr-safe-p`!).
 */
// local
function xaAirR18alLeqIv(iv: readonly unknown[], i: bigint, n: bigint, lpresM: unknown, eqm: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return cons(eqm, chg);
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    const dnm = ((pairp(ds) && (tail(ds) === null)) ? xaAirVDstName(head(ds)) : null);
    const hit = (
      (!(dnm === null))
        ? (
          (!eqm.has(dnm))
            ? (((al_equal(op, "call") || al_equal(op, "call.u")) &&
              (xaListLen(as) >= 2n) &&
              al_eq(xaAirVOpTag(head(as)), sym("imm-sym")) &&
              lpresM.has(al_str(xaAirVOpArg1(head(as)))) &&
              al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
              eqm.has(xaAirVOpArg1(nth(1n, as)))) ? true : ((al_equal(op, "call.rt") &&
              (xaListLen(as) >= 2n) &&
              al_eq(xaAirVOpTag(head(as)), sym("imm-sym")) &&
              al_truthy(xaAirR18alFbipSetRtP(al_str(xaAirVOpArg1(head(as))))) &&
              al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
              eqm.has(xaAirVOpArg1(nth(1n, as)))) ? true : ((al_equal(op, "l.select") &&
              (xaListLen(as) === 3n) &&
              al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
              eqm.has(xaAirVOpArg1(nth(1n, as))) &&
              al_eq(xaAirVOpTag(nth(2n, as)), sym("var")) &&
              eqm.has(xaAirVOpArg1(nth(2n, as)))) ? true : null)))
            : null
        )
        : null
    );
    return xaAirR18alLeqIv(iv, al_wrap((i + 1n)), n, lpresM, (al_truthy(hit) ? mapPut(eqm, dnm, true) : eqm), (al_truthy(chg) ? chg : hit));
  }
}

// local
function xaAirR18alLeqBlks(blks: readonly unknown[], b: bigint, nb: bigint, lpresM: unknown, eqm: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return cons(eqm, chg);
  } else {
    const iv = xaAirBlkInsts(al_vec_ref(blks, b));
    const r = xaAirR18alLeqIv(iv, 0n, al_len(iv), lpresM, eqm, chg);
    return xaAirR18alLeqBlks(blks, al_wrap((b + 1n)), nb, lpresM, head(r), tail(r));
  }
}

// local
function xaAirR18alPnames(ps: unknown, m: unknown): unknown {
  if ((ps === null)) {
    return m;
  } else {
    return xaAirR18alPnames(tail(ps), mapPut(m, xaAirVParamName(head(ps)), true));
  }
}

/**
 * Propagate `eqm` ONLY across NON-ENTRY merge block params (`(not (has b0-ps k))`): entry-block params receive
 * external caller arguments not represented in `pm` and must NEVER be equated to `p0nm` via backedges alone!
 */
// local
function xaAirR18alLeqPhis(pks: unknown, pm: unknown, b0Ps: unknown, eqm: unknown, chg: unknown): unknown {
  if ((pks === null)) {
    return cons(eqm, chg);
  } else {
    const k = head(pks);
    const eds = (pm.get(k) ?? null);
    const ok = (
      (!b0Ps.has(k))
        ? ((!eqm.has(k)) ? (pairp(eds) ? xaAirR18alEdsOkP(eds, k, eqm) : null) : null)
        : null
    );
    return xaAirR18alLeqPhis(tail(pks), pm, b0Ps, (al_truthy(ok) ? mapPut(eqm, k, true) : eqm), (al_truthy(chg) ? chg : ok));
  }
}

// local
function xaAirR18alEdsOkP(eds: unknown, self: string, eqm: unknown): boolean {
  if ((eds === null)) {
    return true;
  } else if ((al_eq(xaAirVOpTag(head(eds)), sym("var")) &&
    al_truthy((() => {
      const vn = xaAirVOpArg1(head(eds));
      return (al_equal(vn, self) || al_bool(eqm.has(vn)));
    })()))) {
    return xaAirR18alEdsOkP(tail(eds), self, eqm);
  } else {
    return null;
  }
}

// local
function xaAirR18alLeqFix(blks: readonly unknown[], nb: bigint, lpresM: unknown, pks: unknown, pm: unknown, b0Ps: unknown, eqm: unknown, rem: bigint): unknown {
  if ((rem <= 0n)) {
    return eqm;
  } else {
    const r1 = xaAirR18alLeqBlks(blks, 0n, nb, lpresM, eqm, null);
    const r2 = xaAirR18alLeqPhis(pks, pm, b0Ps, head(r1), tail(r1));
    if (al_truthy(tail(r2))) {
      return xaAirR18alLeqFix(blks, nb, lpresM, pks, pm, b0Ps, head(r2), al_wrap((rem - 1n)));
    } else {
      return head(r2);
    }
  }
}

/** Parallel Jacobi step for `xa-air-r18al-lpres-collect` (monotone least fixed point; exact when `rem >= |fns|`). */
// local
function xaAirR18alLpresOne(t0: unknown): unknown {
  const fn = nth(0n, t0);
  const ptwM = nth(1n, t0);
  const badM = nth(2n, t0);
  const lpresM = nth(3n, t0);
  const nm = al_str(xaAirFnName(fn));
  const at = xaAirFnAttrs(fn);
  const blks = xaAirFnBlocks(fn);
  const nb = al_len(blks);
  const ps0 = ((nb >= 1n) ? xaAirBlkParams(al_vec_ref(blks, 0n)) : null);
  const p0nm = (pairp(ps0) ? xaAirVParamName(head(ps0)) : null);
  const visOk = (
    (!badM.has(nm))
      ? (
        (!(al_truthy(xaAirVHasAttrP(at, "ffi-export"))))
          ? (
            ptwM.has(nm)
              ? true
              : al_or(xaAirVHasAttrP(at, "mod-local"), () => xaAirVHasAttrP(at, "closed-world"))
          )
          : null
      )
      : null
  );
  const ok0 = (
    al_truthy(visOk)
      ? (
        (!lpresM.has(nm))
          ? (
            (xaListLen(xaAirFnRets(fn)) === 1n)
              ? ((!(p0nm === null)) ? xaAirR18lpHdrSafePEx(fn, blks, nb, lpresM, true) : null)
              : null
          )
          : null
      )
      : null
  );
  const pm = (al_truthy(ok0) ? xaAirR3lpScanBlks(blks, 0n, nb, xaAirFnBlkidx(fn), new Map()) : null);
  const eqm = (
    al_truthy(ok0)
      ? xaAirR18alLeqFix(blks, nb, lpresM, mapKeys(pm), pm, xaAirR18alPnames(ps0, new Map()), mapPut(new Map(), p0nm, true), 8n)
      : null
  );
  const p0Eds = (
    al_truthy(ok0)
      ? xaAirUivInEdges(blks, 0n, nb, al_str(xaAirBlkName(al_vec_ref(blks, 0n))), 0n, null)
      : null
  );
  const b0Ok = ((p0Eds === null) ? true : xaAirR3lpEdsInEqmP(p0Eds, eqm));
  if ((al_truthy(ok0) &&
    al_truthy(b0Ok) &&
    al_truthy(xaAirR3lpBlksRet0P(blks, 0n, nb, nm, lpresM, eqm)))) {
    return nm;
  } else {
    return null;
  }
}

// local
function xaAirR18alLpresStep(fns: unknown, ptwM: unknown, badM: unknown, lpresM: unknown, chg: unknown): unknown {
  if (((chg === null) && (xaListLen(fns) >= 8n))) {
    const rv = pmapVec(xaAirR18alLpresOne, xaAirR18lpCollectMk(fns, ptwM, badM, lpresM, null));
    return xaAirR18lpCollectUnp(rv, 0n, al_len(rv), lpresM, null);
  } else if ((fns === null)) {
    return cons(lpresM, chg);
  } else {
    const nm = xaAirR18alLpresOne([head(fns), ptwM, badM, lpresM]);
    return xaAirR18alLpresStep(tail(fns), ptwM, badM, ((nm === null) ? lpresM : mapPut(lpresM, nm, true)), (al_truthy(chg) ? chg : al_bool((!(nm === null)))));
  }
}

// local
function xaAirR18alLpresCollect(fns: unknown, ptwM: unknown, badM: unknown, lpresM: unknown, rem: bigint): unknown {
  if ((rem <= 0n)) {
    return lpresM;
  } else {
    const r = xaAirR18alLpresStep(fns, ptwM, badM, lpresM, null);
    if (al_truthy(tail(r))) {
      return xaAirR18alLpresCollect(fns, ptwM, badM, head(r), al_wrap((rem - 1n)));
    } else {
      return head(r);
    }
  }
}

// local
function xaAirR18alScanFns(fns: unknown, lpresM: unknown, deadM: unknown, accM: unknown): unknown {
  if ((fns === null)) {
    return accM;
  } else {
    const fn = head(fns);
    const nm = al_str(xaAirFnName(fn));
    if (deadM.has(nm)) {
      return xaAirR18alScanFns(tail(fns), lpresM, deadM, accM);
    } else {
      const ps = xaAirFnParams(fn);
      const blks = xaAirFnBlocks(fn);
      const nb = al_len(blks);
      const p0lv = (pairp(ps) ? xaAirR9alLenVal(xaAirVParamFacts(head(ps))) : -1n);
      const hdrOk = (pairp(ps) ? ((nb >= 1n) ? xaAirR18lpHdrSafePEx(fn, blks, nb, lpresM, true) : null) : null);
      const eqm = (
        al_truthy(hdrOk)
          ? (() => {
            const p0nm = xaAirVParamName(head(ps));
            const b0Ps = xaAirR18alPnames(xaAirBlkParams(al_vec_ref(blks, 0n)), new Map());
            const pm = xaAirR3lpScanBlks(blks, 0n, nb, xaAirFnBlkidx(fn), new Map());
            return xaAirR18alLeqFix(blks, nb, lpresM, mapKeys(pm), pm, b0Ps, mapPut(new Map(), p0nm, true), 8n);
          })()
          : new Map()
      );
      return xaAirR18alScanFns(tail(fns), lpresM, deadM, xaAirR18alScanBlks(blks, 0n, nb, nm, eqm, (al_truthy(hdrOk) ? p0lv : -1n), hdrOk, xaAirFnValtbl(fn), accM));
    }
  }
}

/** Collect SSA variable names referenced as operand 0 of `h.refine` in `iv` (cannot be deleted via imm substitution). */
// local
function xaAirR18HrefIv(iv: readonly unknown[], i: bigint, n: bigint, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const ins = al_vec_ref(iv, i);
    const as = xaAirInstArgs(ins);
    const m1 = (
      (al_equal(al_str(xaAirInstOp(ins)), "h.refine") &&
        pairp(as) &&
        al_eq(xaAirVOpTag(head(as)), sym("var")))
        ? mapPut(m, xaAirVOpArg1(head(as)), true)
        : m
    );
    return xaAirR18HrefIv(iv, al_wrap((i + 1n)), n, m1);
  }
}

/** Collect SSA variable names referenced as operand 0 of `h.refine` across `blks`. */
// local
function xaAirR18HrefBlks(blks: readonly unknown[], b: bigint, nb: bigint, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    const iv = xaAirBlkInsts(al_vec_ref(blks, b));
    return xaAirR18HrefBlks(blks, al_wrap((b + 1n)), nb, xaAirR18HrefIv(iv, 0n, al_len(iv), m));
  }
}

/** Fold `(l.load (type i64) v (i 3))` -> `(i lv)` across all `v` in `eqm` (safe under `xa-air-r18lp-hdr-safe-p`). */
// local
function xaAirR18alFoldIv(iv: readonly unknown[], i: bigint, n: bigint, eqm: unknown, hrefM: unknown, lv: bigint, subM: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [(al_truthy(chg) ? xaAirListToVec(reverse(acc)) : iv), subM, chg];
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    if ((al_equal(op, "l.load") &&
      (xaListLen(as) === 3n) &&
      (xaAirInstAttrs(ins) === null) &&
      (xaAirInstFacts(ins) === null) &&
      pairp(ds) &&
      (tail(ds) === null) &&
      (!hrefM.has(xaAirVDstName(head(ds)))) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i64") &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      eqm.has(xaAirVOpArg1(nth(1n, as))) &&
      al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(2n, as)), 3n))) {
      return xaAirR18alFoldIv(iv, al_wrap((i + 1n)), n, eqm, hrefM, lv, mapPut(subM, xaAirVDstName(head(ds)), [sym("imm-i"), lv]), acc, true);
    } else {
      return xaAirR18alFoldIv(iv, al_wrap((i + 1n)), n, eqm, hrefM, lv, subM, cons(ins, acc), chg);
    }
  }
}

// local
function xaAirR18alFoldBlks(blks: readonly unknown[], b: bigint, nb: bigint, eqm: unknown, hrefM: unknown, lv: bigint, subM: unknown, acc: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    if ((!al_truthy(chg))) {
      return blks;
    } else {
      const bv = xaAirListToVec(reverse(acc));
      return xaAirOptApplySubstBlks(bv, 0n, nb, subM, null);
    }
  } else {
    const blk = al_vec_ref(blks, b);
    const iv = xaAirBlkInsts(blk);
    const r = xaAirR18alFoldIv(iv, 0n, al_len(iv), eqm, hrefM, lv, subM, null, null);
    const nbk = (
      al_truthy(nth(2n, r))
        ? xaAirMkBlk(
          b,
          xaAirBlkName(blk),
          xaAirBlkParams(blk),
          nth(0n, r),
          xaAirBlkTerm(blk),
          xaAirBlkAttrs(blk)
        )
        : blk
    );
    return xaAirR18alFoldBlks(blks, al_wrap((b + 1n)), nb, eqm, hrefM, lv, nth(1n, r), cons(nbk, acc), (al_truthy(chg) ? chg : nth(2n, r)));
  }
}

// local
function xaAirR18alApplyFn(fn: unknown, lv: bigint, lpM: unknown): unknown {
  const blks = xaAirFnBlocks(fn);
  const nb = al_len(blks);
  const ps = xaAirFnParams(fn);
  if (((nb < 1n) || (ps === null))) {
    return fn;
  } else {
    const p0 = head(ps);
    const p0fs = xaAirVParamFacts(p0);
    const b0 = al_vec_ref(blks, 0n);
    const b0ps = xaAirBlkParams(b0);
    if (((b0ps === null) || (!(al_equal(xaAirVParamName(head(b0ps)), xaAirVParamName(p0)))))) {
      return fn;
    } else {
      const it = xaAirDbpInstTgtsBlks(blks, 0n, nb, new Map());
      const b0nm = al_str(xaAirBlkName(b0));
      const p0nm = xaAirVParamName(p0);
      const p0Eds = xaAirUivInEdges(blks, 0n, nb, b0nm, 0n, null);
      const hasBe = pairp(p0Eds);
      const eqm = xaAirR18alEqm(fn, blks, nb, lpM);
      const beOk = (
        (!al_truthy(hasBe))
          ? true
          : al_or(
            xaAirR5uaParamAliasOf(blks, 0n, nb, b0nm, 0n, p0nm, p0nm),
            () => ((al_len(eqm) > 0n) ? xaAirR3lpEdsInEqmP(p0Eds, eqm) : null)
          )
      );
      if ((it.has(b0nm) || (!al_truthy(beOk)))) {
        return fn;
      } else {
        const lf = ["len-is", lv];
        const np0 = [p0nm, xaAirVParamType(p0), cons(lf, p0fs)];
        const nps = cons(np0, tail(ps));
        const nb0p0 = [p0nm, xaAirVParamType(head(b0ps)), cons(lf, xaAirVParamFacts(head(b0ps)))];
        const nb0 = xaAirMkBlk(
          0n,
          b0nm,
          cons(nb0p0, tail(b0ps)),
          xaAirBlkInsts(b0),
          xaAirBlkTerm(b0),
          xaAirBlkAttrs(b0)
        );
        const nblks0 = xaAirR2ApplyEdits(blks, 0n, nb, mapPut(new Map(), 0n, nb0), null);
        const nblks = (
          (al_len(eqm) > 0n)
            ? xaAirR18alFoldBlks(nblks0, 0n, nb, eqm, xaAirR18HrefBlks(nblks0, 0n, nb, new Map()), lv, new Map(), null, null)
            : nblks0
        );
        const nf0 = xaAirMkFn(
          xaAirFnName(fn),
          nps,
          xaAirFnRets(fn),
          xaAirFnEffects(fn),
          xaAirFnCaps(fn),
          nblks,
          new Map(),
          null,
          new Map(),
          xaAirFnAttrs(fn)
        );
        const nf1 = xaAirOptRebuildFn(nf0, nblks);
        if (al_truthy(xaAirPtwColdWrapP(nf1))) {
          return nf1;
        } else {
          return xaAirOptR17PostModFn(xaAirOptLCfgDce(xaAirOptR5StrideBceFn(xaAirOptLFnCore(xaAirOptR6VecLenOptFnEx(nf1, lpM)))));
        }
      }
    }
  }
}

// local
function xaAirR18alMapFns(fns: unknown, pwfM: unknown, lpM: unknown, escM: unknown, lenM: unknown, acc: unknown, chg: unknown): unknown {
  if ((fns === null)) {
    return cons((al_truthy(chg) ? reverse(acc) : fns), chg);
  } else {
    const fn = head(fns);
    const nm = al_str(xaAirFnName(fn));
    const lv = (lenM.get(nm) ?? null);
    const ps = xaAirFnParams(fn);
    const ok = (
      (!(lv === null))
        ? (
          (lv >= 0n)
            ? (
              (!escM.has(nm))
                ? (
                  (!(al_equal(nm, "main")))
                    ? (
                      al_truthy(xaAirOptLoopEnabledP(fn))
                        ? (
                          al_truthy(xaAirR9alVisOkP(xaAirFnAttrs(fn), pwfM, nm))
                            ? (
                              pairp(ps)
                                ? (
                                  al_equal(al_str(xaAirVParamType(head(ps))), "val")
                                    ? (() => {
                                      const pfs = xaAirVParamFacts(head(ps));
                                      return (al_bool((xaAirR9alLenVal(pfs) < 0n)) && al_bool((!(xaAirR6mKindFact(pfs) === null))));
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
    const nfn = (al_truthy(ok) ? xaAirR18alApplyFn(fn, lv, lpM) : fn);
    return xaAirR18alMapFns(tail(fns), pwfM, lpM, escM, lenM, cons(nfn, acc), (al_truthy(chg) ? chg : al_bool((!(al_eq(nfn, fn))))));
  }
}

// local
function xaAirR18alRounds(fns: unknown, pwfM: unknown, lpM: unknown, lpresM: unknown, escM: unknown, deadM: unknown, rem: bigint): unknown {
  if ((rem <= 0n)) {
    return fns;
  } else {
    const lenM = xaAirR18alScanFns(fns, lpresM, deadM, new Map());
    if ((al_len(lenM) === 0n)) {
      return fns;
    } else {
      const r = xaAirR18alMapFns(fns, pwfM, lpM, escM, lenM, null, null);
      if ((!al_truthy(tail(r)))) {
        return fns;
      } else {
        return xaAirR18alRounds(head(r), pwfM, lpM, lpresM, escM, deadM, al_wrap((rem - 1n)));
      }
    }
  }
}

export function xaAirOptR18PropArgLenFnsData(fns: unknown, ptwM: unknown, lpM: unknown, deadM: unknown, modData: unknown): unknown {
  const dref = ((modData === null) ? new Map() : xaAirIpa2ScanData(modData, new Map()));
  const escM = xaAirR9alEscFns(fns, dref);
  const badM = tail(xaAirR3lpScanCFns(fns, new Map(), dref));
  const lpresM = xaAirR18alLpresCollect(fns, ptwM, badM, lpM, xaListLen(fns));
  const dead2 = xaAirR9alDeadPriv(fns, ptwM, xaAirR7mRefFns(fns, dref), deadM);
  return xaAirR18alRounds(fns, ptwM, lpM, lpresM, escM, dead2, 6n);
}

/**
 * Post-R10 interprocedural `(len-is N)` pass: re-runs `xa-air-r18lp-collect` + `xa-air-opt-r18-prop-arg-len-fns-data`
 * after `r10-thread-hot-ult` & `r13-scale-guard` simplify bounds guards, unlocking `(len-is N)` across mutually calling
 * header-safe `__pwf` functions and their PTW wrappers!
 */
export function xaAirOptR18PostR10LenData(fns: unknown, modData: unknown): unknown {
  const dref = ((modData === null) ? new Map() : xaAirIpa2ScanData(modData, new Map()));
  const ptwM = xaAirR3PtwTwinsMap(fns);
  const bad0 = tail(xaAirR3lpScanCFns(fns, new Map(), dref));
  const lpM = xaAirR18lpCollect(fns, ptwM, bad0, new Map(), xaListLen(fns));
  const deadM = xaAirR7mDeadPtwMapData(fns, ptwM, modData);
  return xaAirOptR18PropArgLenFnsData(fns, ptwM, lpM, deadM, modData);
}

// local
function xaAirR18rfOpRng(op: unknown, rm: unknown): unknown {
  if (al_eq(xaAirVOpTag(op), sym("imm-i"))) {
    const k = xaAirVOpArg1(op);
    if (al_truthy(xaAirS3FixnumP(k))) {
      return cons(k, k);
    } else {
      return null;
    }
  } else if (al_eq(xaAirVOpTag(op), sym("var"))) {
    return (rm.get(xaAirVOpArg1(op)) ?? null);
  } else {
    return null;
  }
}

// local
function xaAirR18rfRangeFact(fs: unknown): unknown {
  if ((fs === null)) {
    return null;
  } else if ((pairp(head(fs)) &&
    al_equal(al_str(head(head(fs))), "range") &&
    (xaListLen(head(fs)) === 3n) &&
    al_truthy(xaAirS3FixnumP(nth(1n, head(fs)))) &&
    al_truthy(xaAirS3FixnumP(nth(2n, head(fs)))) &&
    (nth(1n, head(fs)) <= nth(2n, head(fs))))) {
    return cons(nth(1n, head(fs)), nth(2n, head(fs)));
  } else {
    return xaAirR18rfRangeFact(tail(fs));
  }
}

// local
function xaAirR18rfSeedParams(ps: unknown, rm: unknown): unknown {
  if ((ps === null)) {
    return rm;
  } else {
    const p = head(ps);
    const pnm = xaAirVParamName(p);
    const pty = al_str(xaAirVParamType(p));
    const r = (al_equal(pty, "i64") ? xaAirR18rfRangeFact(xaAirVParamFacts(p)) : null);
    return xaAirR18rfSeedParams(tail(ps), (pairp(r) ? mapPut(rm, pnm, r) : rm));
  }
}

/**
 * Recognize exact non-negative Granlund-Montgomery signed remainder `x - q * d` (`2 <= d <= 65536`, non-pow2):
 * verifies `(M, s) == (xa-air-opt-sdiv-magic d)` and `0 <= lo(x) <= hi(x) <= 2^50` -> exact range `[0, d - 1]`.
 */
// local
function xaAirR18rfSremD(xnm: string, qdnm: string, defM: unknown, rm: unknown): bigint {
  const xr = (rm.get(xnm) ?? null);
  const qdi = (defM.get(qdnm) ?? null);
  if (((xr === null) ||
    (head(xr) < 0n) ||
    (tail(xr) > 1125899906842624n) ||
    (qdi === null) ||
    (!(al_equal(al_str(xaAirInstOp(qdi)), "l.mul"))))) {
    return -1n;
  } else {
    const qas = xaAirInstArgs(qdi);
    if ((!((xaListLen(qas) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, qas)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, qas)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, qas))))))) {
      return -1n;
    } else {
      const d = xaAirVOpArg1(nth(1n, qas));
      const qnm = xaAirVOpArg1(nth(0n, qas));
      if (((d < 2n) || (d > 65536n) || (xaAirOptU64Pow2Exp(d) >= 1n))) {
        return -1n;
      } else {
        const mg = xaAirOptSdivMagic(d);
        const s = head(mg);
        const ms = xaAirOptI64Wrap(tail(mg));
        const qi = (defM.get(qnm) ?? null);
        const v1nm = ((s === 0n) ? qnm : (((!(qi === null)) &&
          al_equal(al_str(xaAirInstOp(qi)), "l.sar") &&
          (xaListLen(xaAirInstArgs(qi)) === 2n) &&
          al_eq(xaAirVOpTag(nth(0n, xaAirInstArgs(qi))), sym("var")) &&
          al_eq(xaAirVOpTag(nth(1n, xaAirInstArgs(qi))), sym("imm-i")) &&
          al_equal(xaAirVOpArg1(nth(1n, xaAirInstArgs(qi))), s)) ? xaAirVOpArg1(nth(0n, xaAirInstArgs(qi))) : null));
        const v1i = ((v1nm === null) ? null : (defM.get(v1nm) ?? null));
        const v0nm = ((v1nm === null) ? null : ((ms >= 0n) ? v1nm : (((!(v1i === null)) &&
          al_equal(al_str(xaAirInstOp(v1i)), "l.add") &&
          (xaListLen(xaAirInstArgs(v1i)) === 2n) &&
          al_eq(xaAirVOpTag(nth(0n, xaAirInstArgs(v1i))), sym("var")) &&
          al_eq(xaAirVOpTag(nth(1n, xaAirInstArgs(v1i))), sym("var")) &&
          al_equal(xaAirVOpArg1(nth(1n, xaAirInstArgs(v1i))), xnm)) ? xaAirVOpArg1(nth(0n, xaAirInstArgs(v1i))) : null)));
        const v0i = ((v0nm === null) ? null : (defM.get(v0nm) ?? null));
        if (((!(v0i === null)) &&
          al_equal(al_str(xaAirInstOp(v0i)), "l.mulh") &&
          (xaListLen(xaAirInstArgs(v0i)) === 2n) &&
          al_eq(xaAirVOpTag(nth(0n, xaAirInstArgs(v0i))), sym("var")) &&
          al_equal(xaAirVOpArg1(nth(0n, xaAirInstArgs(v0i))), xnm) &&
          al_eq(xaAirVOpTag(nth(1n, xaAirInstArgs(v0i))), sym("imm-i")) &&
          al_equal(xaAirVOpArg1(nth(1n, xaAirInstArgs(v0i))), ms))) {
          return d;
        } else {
          return -1n;
        }
      }
    }
  }
}

// local
function xaAirR18rfInstRng(op: string, as: unknown, vt: unknown, defM: unknown, rm: unknown): unknown {
  if ((al_equal(op, "l.and") &&
    (xaListLen(as) === 2n) &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
    al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))) &&
    (xaAirVOpArg1(nth(1n, as)) >= 0n))) {
    return cons(0n, xaAirVOpArg1(nth(1n, as)));
  } else if ((al_equal(op, "l.sar") &&
    (xaListLen(as) === 2n) &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
    al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))))) {
    const r0 = xaAirR18rfOpRng(nth(0n, as), rm);
    const s = xaAirVOpArg1(nth(1n, as));
    if ((pairp(r0) && (s >= 0n) && (s <= 63n))) {
      return cons((head(r0) >> (s & 63n)), (tail(r0) >> (s & 63n)));
    } else {
      return null;
    }
  } else if ((al_equal(op, "l.shl") &&
    (xaListLen(as) === 2n) &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
    al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))))) {
    const r0 = xaAirR18rfOpRng(nth(0n, as), rm);
    const s = xaAirVOpArg1(nth(1n, as));
    if ((pairp(r0) &&
      (s >= 0n) &&
      (s <= 3n) &&
      (head(r0) >= -144115188075855872n) &&
      (tail(r0) <= 144115188075855871n))) {
      return cons(al_wrap((head(r0) << (s & 63n))), al_wrap((tail(r0) << (s & 63n))));
    } else {
      return null;
    }
  } else if ((al_equal(op, "l.add") && (xaListLen(as) === 2n))) {
    const r0 = xaAirR18rfOpRng(nth(0n, as), rm);
    const r1 = xaAirR18rfOpRng(nth(1n, as), rm);
    if ((pairp(r0) &&
      pairp(r1) &&
      (head(r0) >= -288230376151711744n) &&
      (tail(r0) <= 288230376151711743n) &&
      (head(r1) >= -288230376151711744n) &&
      (tail(r1) <= 288230376151711743n))) {
      return cons(al_wrap((head(r0) + head(r1))), al_wrap((tail(r0) + tail(r1))));
    } else {
      return null;
    }
  } else if ((al_equal(op, "l.sub") && (xaListLen(as) === 2n))) {
    const d = (
      (al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) && al_eq(xaAirVOpTag(nth(1n, as)), sym("var")))
        ? xaAirR18rfSremD(xaAirVOpArg1(nth(0n, as)), xaAirVOpArg1(nth(1n, as)), defM, rm)
        : -1n
    );
    if ((d > 0n)) {
      return cons(0n, al_wrap((d - 1n)));
    } else {
      const r0 = xaAirR18rfOpRng(nth(0n, as), rm);
      const r1 = xaAirR18rfOpRng(nth(1n, as), rm);
      if ((pairp(r0) &&
        pairp(r1) &&
        (head(r0) >= -288230376151711744n) &&
        (tail(r0) <= 288230376151711743n) &&
        (head(r1) >= -288230376151711744n) &&
        (tail(r1) <= 288230376151711743n))) {
        return cons(al_wrap((head(r0) - tail(r1))), al_wrap((tail(r0) - head(r1))));
      } else {
        return null;
      }
    }
  } else if ((al_equal(op, "l.sext") &&
    (xaListLen(as) === 2n) &&
    al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
    al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i64") &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
    al_equal(al_str(xaAirVOpType(nth(1n, as), vt)), "i32"))) {
    return cons(-2147483648n, 2147483647n);
  } else if ((al_equal(op, "l.zext") &&
    (xaListLen(as) === 2n) &&
    al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
    al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i64") &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
    al_equal(al_str(xaAirVOpType(nth(1n, as), vt)), "i32"))) {
    return cons(0n, 4294967295n);
  } else {
    return null;
  }
}

// local
function xaAirR18rfFoldIv(iv: readonly unknown[], i: bigint, n: bigint, vt: unknown, defM: unknown, hrefM: unknown, rm: unknown, subM: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [(al_truthy(chg) ? xaAirListToVec(reverse(acc)) : iv), rm, subM, chg];
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    const oneD = (
      pairp(ds) &&
      (
        al_bool((tail(ds) === null)) &&
        (al_bool((xaAirInstAttrs(ins) === null)) && al_bool((xaAirInstFacts(ins) === null)))
      )
    );
    const dnm = (al_truthy(oneD) ? xaAirVDstName(head(ds)) : "");
    const dty = (al_truthy(oneD) ? al_str(xaAirVDstType(head(ds))) : "");
    const repl = ((!al_truthy(oneD)) ? null : ((al_equal(op, "l.sar") &&
      al_equal(dty, "i64") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i"))) ? (() => {
      const xnm = xaAirVOpArg1(nth(0n, as));
      const s = xaAirVOpArg1(nth(1n, as));
      const xr = (rm.get(xnm) ?? null);
      const xi = (defM.get(xnm) ?? null);
      if ((al_equal(s, 63n) && pairp(xr) && (head(xr) >= 0n))) {
        return [sym("imm-i"), 0n];
      } else if ((al_truthy(xaAirS3FixnumP(s)) &&
        (s >= 1n) &&
        (s <= 3n) &&
        (!(xi === null)) &&
        al_equal(al_str(xaAirInstOp(xi)), "l.shl") &&
        (xaListLen(xaAirInstArgs(xi)) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, xaAirInstArgs(xi))), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, xaAirInstArgs(xi))), sym("imm-i")) &&
        al_equal(xaAirVOpArg1(nth(1n, xaAirInstArgs(xi))), s))) {
        const wnm = xaAirVOpArg1(nth(0n, xaAirInstArgs(xi)));
        const wr = (rm.get(wnm) ?? null);
        if ((pairp(wr) && (head(wr) >= -144115188075855872n) && (tail(wr) <= 144115188075855871n))) {
          return [sym("var"), wnm];
        } else {
          return null;
        }
      } else if ((al_truthy(xaAirS3FixnumP(s)) &&
        (s >= 1n) &&
        (s <= 3n) &&
        (!(xi === null)) &&
        (al_equal(al_str(xaAirInstOp(xi)), "l.add") || al_equal(al_str(xaAirInstOp(xi)), "l.sub")) &&
        (xaListLen(xaAirInstArgs(xi)) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, xaAirInstArgs(xi))), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, xaAirInstArgs(xi))), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, xaAirInstArgs(xi))))))) {
        const aop = al_str(xaAirInstOp(xi));
        const shnm = xaAirVOpArg1(nth(0n, xaAirInstArgs(xi)));
        const k2 = xaAirVOpArg1(nth(1n, xaAirInstArgs(xi)));
        const msk = al_wrap((al_wrap((1n << (s & 63n))) - 1n));
        const shi = (defM.get(shnm) ?? null);
        if ((((k2 & msk) === 0n) &&
          (k2 >= -1152921504606846976n) &&
          (k2 <= 1152921504606846975n) &&
          (!(shi === null)) &&
          al_equal(al_str(xaAirInstOp(shi)), "l.shl") &&
          (xaListLen(xaAirInstArgs(shi)) === 2n) &&
          al_eq(xaAirVOpTag(nth(0n, xaAirInstArgs(shi))), sym("var")) &&
          al_eq(xaAirVOpTag(nth(1n, xaAirInstArgs(shi))), sym("imm-i")) &&
          al_equal(xaAirVOpArg1(nth(1n, xaAirInstArgs(shi))), s))) {
          const wnm = xaAirVOpArg1(nth(0n, xaAirInstArgs(shi)));
          const wr = (rm.get(wnm) ?? null);
          const k = (k2 >> (s & 63n));
          if ((pairp(wr) &&
            (head(wr) >= -72057594037927936n) &&
            (tail(wr) <= 72057594037927935n) &&
            (k >= -72057594037927936n) &&
            (k <= 72057594037927935n))) {
            return [sym("inst"), aop, [[sym("var"), wnm], [sym("imm-i"), k]]];
          } else {
            return null;
          }
        } else {
          return null;
        }
      } else {
        return null;
      }
    })() : ((al_equal(op, "l.sext") &&
      al_equal(dty, "i64") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i64") &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var"))) ? (() => {
      const ti = (defM.get(xaAirVOpArg1(nth(1n, as))) ?? null);
      if (((!(ti === null)) &&
        al_equal(al_str(xaAirInstOp(ti)), "l.trunc") &&
        (xaListLen(xaAirInstArgs(ti)) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, xaAirInstArgs(ti))), sym("imm-type")) &&
        al_equal(al_str(xaAirVOpArg1(nth(0n, xaAirInstArgs(ti)))), "i32") &&
        al_eq(xaAirVOpTag(nth(1n, xaAirInstArgs(ti))), sym("var")))) {
        const xnm = xaAirVOpArg1(nth(1n, xaAirInstArgs(ti)));
        const xr = (rm.get(xnm) ?? null);
        if ((pairp(xr) && (head(xr) >= -2147483648n) && (tail(xr) <= 2147483647n))) {
          return [sym("var"), xnm];
        } else {
          return null;
        }
      } else {
        return null;
      }
    })() : ((al_equal(op, "l.eq") &&
      al_equal(dty, "b1") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var"))) ? (() => {
      const a0 = xaAirVOpArg1(nth(0n, as));
      const a1 = xaAirVOpArg1(nth(1n, as));
      const i0 = (defM.get(a0) ?? null);
      const r1 = (rm.get(a1) ?? null);
      if ((pairp(r1) &&
        (head(r1) >= -2147483648n) &&
        (tail(r1) <= 2147483647n) &&
        (!(i0 === null)) &&
        al_equal(al_str(xaAirInstOp(i0)), "l.sext") &&
        (xaListLen(xaAirInstArgs(i0)) === 2n) &&
        al_eq(xaAirVOpTag(nth(1n, xaAirInstArgs(i0))), sym("var")))) {
        const ti = (defM.get(xaAirVOpArg1(nth(1n, xaAirInstArgs(i0)))) ?? null);
        if (((!(ti === null)) &&
          al_equal(al_str(xaAirInstOp(ti)), "l.trunc") &&
          (xaListLen(xaAirInstArgs(ti)) === 2n) &&
          al_eq(xaAirVOpTag(nth(0n, xaAirInstArgs(ti))), sym("imm-type")) &&
          al_equal(al_str(xaAirVOpArg1(nth(0n, xaAirInstArgs(ti)))), "i32") &&
          al_equal(nth(1n, xaAirInstArgs(ti)), [sym("var"), a1]))) {
          return sym("b1-true");
        } else {
          return null;
        }
      } else {
        return null;
      }
    })() : (((al_equal(op, "l.le") || al_equal(op, "l.ge") || al_equal(op, "l.lt") || al_equal(op, "l.ult")) &&
      al_equal(dty, "b1") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as))))) ? (() => {
      const r0 = (rm.get(xaAirVOpArg1(nth(0n, as))) ?? null);
      const k = xaAirVOpArg1(nth(1n, as));
      if ((r0 === null)) {
        return null;
      } else if ((al_equal(op, "l.le") && (tail(r0) <= k))) {
        return sym("b1-true");
      } else if ((al_equal(op, "l.ge") && (head(r0) >= k))) {
        return sym("b1-true");
      } else if ((al_equal(op, "l.lt") && (head(r0) >= k))) {
        return sym("b1-false");
      } else if ((al_equal(op, "l.ult") && (k >= 0n) && (head(r0) >= 0n) && (tail(r0) < k))) {
        return sym("b1-true");
      } else {
        return null;
      }
    })() : null)))));
    if ((al_eq(repl, sym("b1-true")) || al_eq(repl, sym("b1-false")))) {
      const ni = xaAirMkInst(
        ds,
        "l.eq",
        (
          al_eq(repl, sym("b1-true"))
            ? [[sym("imm-i"), 0n], [sym("imm-i"), 0n]]
            : [[sym("imm-i"), 0n], [sym("imm-i"), 1n]]
        ),
        null,
        xaAirInstSrc(ins),
        null
      );
      return xaAirR18rfFoldIv(iv, al_wrap((i + 1n)), n, vt, defM, hrefM, rm, subM, cons(ni, acc), true);
    } else if ((pairp(repl) && al_eq(head(repl), sym("inst")))) {
      const ni = xaAirMkInst(ds, nth(1n, repl), nth(2n, repl), null, xaAirInstSrc(ins), null);
      const nr = xaAirR18rfInstRng(nth(1n, repl), nth(2n, repl), vt, defM, rm);
      return xaAirR18rfFoldIv(iv, al_wrap((i + 1n)), n, vt, defM, hrefM, (pairp(nr) ? mapPut(rm, dnm, nr) : rm), subM, cons(ni, acc), true);
    } else if (((!(repl === null)) &&
      ((!hrefM.has(dnm)) || al_eq(xaAirVOpTag(xaAirOptSubstResolve(repl, subM, 0n)), sym("var"))))) {
      const nr = xaAirR18rfOpRng(repl, rm);
      return xaAirR18rfFoldIv(iv, al_wrap((i + 1n)), n, vt, defM, hrefM, (pairp(nr) ? mapPut(rm, dnm, nr) : rm), mapPut(subM, dnm, repl), acc, true);
    } else {
      const nr = ((al_truthy(oneD) && al_equal(dty, "i64")) ? xaAirR18rfInstRng(op, as, vt, defM, rm) : null);
      return xaAirR18rfFoldIv(iv, al_wrap((i + 1n)), n, vt, defM, hrefM, (pairp(nr) ? mapPut(rm, dnm, nr) : rm), subM, cons(ins, acc), chg);
    }
  }
}

// local
function xaAirR18rfRpo(rpo: unknown, blks: readonly unknown[], bi: unknown, predsM: unknown, idom: unknown, vt: unknown, defM: unknown, hrefM: unknown, nb: bigint, rmEntry: unknown, outRmM: unknown, subM: unknown, edits: unknown, chg: unknown): unknown {
  if ((rpo === null)) {
    return [xaAirR2ApplyEdits(blks, 0n, nb, edits, null), subM, chg];
  } else {
    const b = head(rpo);
    const blk = al_vec_ref(blks, b);
    const iv = xaAirBlkInsts(blk);
    const rmIn = ((b === 0n) ? rmEntry : xaAirR20RfEdgeRm(b, blks, bi, predsM, defM, vt, outRmM, idom));
    const rm0 = xaAirR18rfSeedParams(xaAirBlkParams(blk), rmIn);
    const r = xaAirR18rfFoldIv(iv, 0n, al_len(iv), vt, defM, hrefM, rm0, subM, null, null);
    const bchg = nth(3n, r);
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
    return xaAirR18rfRpo(tail(rpo), blks, bi, predsM, idom, vt, defM, hrefM, nb, rmEntry, mapPut(outRmM, b, nth(1n, r)), nth(2n, r), edits1, (al_truthy(chg) ? chg : bchg));
  }
}

export function xaAirOptR18RangeFoldFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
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
      const hrefM = xaAirR18HrefBlks(blks, 0n, nb, new Map());
      const rm0 = xaAirR18rfSeedParams(xaAirFnParams(fn), new Map());
      const r = xaAirR18rfRpo(rpo, blks, bi, predsM, idom, vt, defM, hrefM, nb, rm0, new Map(), new Map(), new Map(), null);
      if ((!(al_truthy(nth(2n, r))))) {
        return fn;
      } else {
        const b1 = xaAirOptApplySubstBlks(nth(0n, r), 0n, nb, nth(1n, r), null);
        const nf = xaAirOptRebuildFn(fn, b1);
        return xaAirOptLCfgDce(xaAirOptLFnCore(nf));
      }
    }
  }
}

/** Match `abs_v = (l.select (l.lt v 0) (l.sub 0 v) v)` (or flipped `(l.ge v 0)`); returns `(cons v neg_v)` or nil. */
// local
function xaAirR18asMatchAbs(anm: string, defM: unknown): unknown {
  const ai = (defM.get(anm) ?? null);
  if (((ai === null) ||
    (!(al_equal(al_str(xaAirInstOp(ai)), "l.select"))) ||
    (!(xaListLen(xaAirInstArgs(ai)) === 3n)))) {
    return null;
  } else {
    const as = xaAirInstArgs(ai);
    const co = nth(0n, as);
    const to_2 = nth(1n, as);
    const fo = nth(2n, as);
    if ((!(al_eq(xaAirVOpTag(co), sym("var")) &&
      al_eq(xaAirVOpTag(to_2), sym("var")) &&
      al_eq(xaAirVOpTag(fo), sym("var"))))) {
      return null;
    } else {
      const ci = (defM.get(xaAirVOpArg1(co)) ?? null);
      const cop = ((ci === null) ? "" : al_str(xaAirInstOp(ci)));
      const cas = ((ci === null) ? null : xaAirInstArgs(ci));
      const tnm = xaAirVOpArg1(to_2);
      const fnm = xaAirVOpArg1(fo);
      if ((!((xaListLen(cas) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, cas)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, cas)), sym("imm-i")) &&
        al_equal(xaAirVOpArg1(nth(1n, cas)), 0n)))) {
        return null;
      } else {
        const vnm = xaAirVOpArg1(nth(0n, cas));
        const negnm = ((al_equal(cop, "l.lt") && al_equal(fnm, vnm)) ? tnm : ((al_equal(cop, "l.ge") && al_equal(tnm, vnm)) ? fnm : null));
        const ni = ((negnm === null) ? null : (defM.get(negnm) ?? null));
        if (((!(ni === null)) &&
          al_equal(al_str(xaAirInstOp(ni)), "l.sub") &&
          (xaListLen(xaAirInstArgs(ni)) === 2n) &&
          al_equal(nth(0n, xaAirInstArgs(ni)), [sym("imm-i"), 0n]) &&
          al_equal(nth(1n, xaAirInstArgs(ni)), [sym("var"), vnm]))) {
          return cons(vnm, negnm);
        } else {
          return null;
        }
      }
    }
  }
}

// local
function xaAirR18asIsNegOf(nnm: string, xnm: string, defM: unknown): boolean {
  const ni = (defM.get(nnm) ?? null);
  return (
    al_bool((!(ni === null))) &&
    (
      al_equal(al_str(xaAirInstOp(ni)), "l.sub") &&
      (
        al_bool((xaListLen(xaAirInstArgs(ni)) === 2n)) &&
        (
          al_equal(nth(0n, xaAirInstArgs(ni)), [sym("imm-i"), 0n]) &&
          al_equal(nth(1n, xaAirInstArgs(ni)), [sym("var"), xnm])
        )
      )
    )
  );
}

// local
function xaAirR18asRwIv(iv: readonly unknown[], i: bigint, n: bigint, defM: unknown, vt: unknown, fid: bigint, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [(al_truthy(chg) ? xaAirListToVec(reverse(acc)) : iv), fid, chg];
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    if ((!(al_equal(op, "l.select") &&
      (xaListLen(as) === 3n) &&
      (xaAirInstAttrs(ins) === null) &&
      (xaAirInstFacts(ins) === null) &&
      pairp(ds) &&
      (tail(ds) === null) &&
      al_equal(al_str(xaAirVDstType(head(ds))), "i64") &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(2n, as)), sym("var"))))) {
      return xaAirR18asRwIv(iv, al_wrap((i + 1n)), n, defM, vt, fid, cons(ins, acc), chg);
    } else {
      const cnm = xaAirVOpArg1(nth(0n, as));
      const tnm = xaAirVOpArg1(nth(1n, as));
      const fnm = xaAirVOpArg1(nth(2n, as));
      const ci = (defM.get(cnm) ?? null);
      const cop = ((ci === null) ? "" : al_str(xaAirInstOp(ci)));
      const cas = ((ci === null) ? null : xaAirInstArgs(ci));
      const cOk = (
        (al_equal(cop, "l.ge") || al_equal(cop, "l.lt")) &&
        (
          al_bool((xaListLen(cas) === 2n)) &&
          (
            al_eq(xaAirVOpTag(nth(0n, cas)), sym("var")) &&
            (
              al_equal(al_str(xaAirVOpType(nth(0n, cas), vt)), "i64") &&
              (al_eq(xaAirVOpTag(nth(1n, cas)), sym("imm-i")) && al_equal(xaAirVOpArg1(nth(1n, cas)), 0n))
            )
          )
        )
      );
      const m1 = (
        (al_truthy(cOk) && al_truthy(xaAirR18asIsNegOf(tnm, fnm, defM)))
          ? xaAirR18asMatchAbs(fnm, defM)
          : null
      );
      const m2 = (
        (al_truthy(cOk) && (m1 === null) && al_truthy(xaAirR18asIsNegOf(fnm, tnm, defM)))
          ? xaAirR18asMatchAbs(tnm, defM)
          : null
      );
      const mp = ((!(m1 === null)) ? m1 : m2);
      if ((mp === null)) {
        return xaAirR18asRwIv(iv, al_wrap((i + 1n)), n, defM, vt, fid, cons(ins, acc), chg);
      } else {
        const ynm = xaAirVOpArg1(nth(0n, cas));
        const vnm = head(mp);
        const negnm = tail(mp);
        const negOnGe = ((!(m1 === null)) ? al_equal(cop, "l.ge") : al_equal(cop, "l.lt"));
        const src = xaAirInstSrc(ins);
        const r1 = xaAirOptFreshVar("_r18sx_", fid, vt);
        const xv = head(r1);
        const r2 = xaAirOptFreshVar("_r18sc_", tail(r1), vt);
        const cv = head(r2);
        const ix = xaAirMkInst([[xv, "i64"]], "l.xor", [[sym("var"), ynm], [sym("var"), vnm]], null, src, null);
        const ic = xaAirMkInst(
          [[cv, "b1"]],
          (al_truthy(negOnGe) ? "l.ge" : "l.lt"),
          [[sym("var"), xv], [sym("imm-i"), 0n]],
          null,
          src,
          null
        );
        const is = xaAirMkInst(
          ds,
          "l.select",
          [[sym("var"), cv], [sym("var"), negnm], [sym("var"), vnm]],
          null,
          src,
          null
        );
        return xaAirR18asRwIv(iv, al_wrap((i + 1n)), n, defM, vt, tail(r2), cons(is, cons(ic, cons(ix, acc))), true);
      }
    }
  }
}

// local
function xaAirR18asBlks(blks: readonly unknown[], b: bigint, nb: bigint, defM: unknown, vt: unknown, fid: bigint, acc: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return cons((al_truthy(chg) ? xaAirListToVec(reverse(acc)) : blks), chg);
  } else {
    const blk = al_vec_ref(blks, b);
    const iv = xaAirBlkInsts(blk);
    const r = xaAirR18asRwIv(iv, 0n, al_len(iv), defM, vt, fid, null, null);
    const nbk = (
      al_truthy(nth(2n, r))
        ? xaAirMkBlk(
          b,
          xaAirBlkName(blk),
          xaAirBlkParams(blk),
          nth(0n, r),
          xaAirBlkTerm(blk),
          xaAirBlkAttrs(blk)
        )
        : blk
    );
    return xaAirR18asBlks(blks, al_wrap((b + 1n)), nb, defM, vt, nth(1n, r), cons(nbk, acc), (al_truthy(chg) ? chg : nth(2n, r)));
  }
}

export function xaAirOptR18AlgSelFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    const vt = xaAirFnValtbl(fn);
    const defM = nth(0n, xaAirR1ScanBlks(blks, 0n, nb, new Map(), new Map(), new Map(), new Map()));
    const r = xaAirR18asBlks(blks, 0n, nb, defM, vt, 0n, null, null);
    if ((!al_truthy(tail(r)))) {
      return fn;
    } else {
      return xaAirOptLFnCore(xaAirOptRebuildFn(fn, head(r)));
    }
  }
}

/** Direct AIR-L text wrapper for `xa-air-opt-r18-post-r10-len-data` (tags functions `mod-local` like `xa-air-r7m-dead-ptw-text`). */
export function xaAirOptR18PropLenText(txt: string): string {
  const pr = xaAirParseStr(txt);
  if ((head(pr) === null)) {
    throw new Error(tail(pr));
  } else {
    const m = tail(pr);
    const fns = xaAirR7mTagMl(xaAirModFuncs(m), null);
    const out = xaAirOptR18PostR10LenData(fns, xaAirModData(m));
    return xaAirPrintMod(xaAirMkMod(xaAirModName(m), xaAirModData(m), out, xaAirModAttrs(m)));
  }
}

/** Direct AIR-L text wrapper for `xa-air-opt-r17-post-mod-fn` (used by R17/R18 unit tests). */
export function xaAirOptR17PostModText(txt: string): string {
  const pr = xaAirParseStr(txt);
  if ((head(pr) === null)) {
    throw new Error(tail(pr));
  } else {
    const m = tail(pr);
    const fns = xaAirModFuncs(m);
    return xaAirPrintMod(xaAirMkMod(xaAirModName(m), xaAirModData(m), xaAirR17MapFns(fns, null), xaAirModAttrs(m)));
  }
}

// local
function xaAirR17MapFns(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    return xaAirR17MapFns(tail(fns), cons(xaAirOptR17PostModFn(head(fns)), acc));
  }
}

export function xaAirOptR17PostModFn(fn: unknown): unknown {
  if (al_truthy(xaAirPtwColdWrapP(fn))) {
    return fn;
  } else {
    const u0 = xaAirOptR17UnrollConstFn(fn);
    const u1 = (al_eq(u0, fn) ? fn : xaAirR2jLoop(u0, 16n));
    const u2 = xaAirOptR17UntagSelectFn(u1);
    const u3 = (al_eq(u2, fn) ? fn : xaAirOptLCfgDce(xaAirOptR5StrideBceFn(xaAirOptR6VecLenOptFn(u2))));
    const rf1 = xaAirOptR18RangeFoldFn(u3);
    const mid = xaAirOptR17StorexFwdFn(xaAirOptR22Fn(xaAirOptR20DupDispFn(xaAirOptR18AlgSelFn(xaAirOptR17PromEntryLoopFn(xaAirOptR17InvBparamFn(rf1))))));
    const rf2 = (al_eq(mid, rf1) ? mid : xaAirOptR18RangeFoldFn(mid));
    return xaAirOptR19SimdEarlyExitFn(xaAirOptR19SentinelBceFn(xaAirOptR17HotLayoutFn(xaAirOptR17StlfSinkFn(rf2))));
  }
}

