// [Alien pure view (ts) | 222 fns, 0 structs | 0 effectful]
// effects: pmap=3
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

// local
function xaAirR4NoRegP(blocks: readonly unknown[], b: bigint, nb: bigint): unknown {
  if ((b >= nb)) {
    return true;
  } else {
    const blk = al_vec_ref(blocks, b);
    const at = xaAirBlkAttrs(blk);
    const iv = xaAirBlkInsts(blk);
    if ((al_truthy(xaAirVHasAttrP(at, "handler")) ||
      (!(al_truthy(xaAirR2rlNoRegP(iv, 0n, al_len(iv))))))) {
      return null;
    } else {
      return xaAirR4NoRegP(blocks, al_wrap((b + 1n)), nb);
    }
  }
}

// local
function xaAirR4CollectVarsWl(ops: unknown, wl: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    if ((wl === null)) {
      return acc;
    } else {
      return xaAirR4CollectVarsWl(head(wl), tail(wl), acc);
    }
  } else {
    const a = head(ops);
    const tg = xaAirVOpTag(a);
    if (al_eq(tg, sym("var"))) {
      return xaAirR4CollectVarsWl(tail(ops), wl, mapPut(acc, xaAirVOpArg1(a), true));
    } else if (al_eq(tg, sym("blk-ref"))) {
      return xaAirR4CollectVarsWl(xaAirVOpArg2(a), cons(tail(ops), wl), acc);
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirR4CollectVarsWl([nth(2n, a)], cons(tail(ops), wl), acc);
    } else {
      return xaAirR4CollectVarsWl(tail(ops), wl, acc);
    }
  }
}

// local
function xaAirR4CollectVarsOps(ops: unknown, acc: unknown): unknown {
  return xaAirR4CollectVarsWl(ops, null, acc);
}

// local
function xaAirR4InstVars(ins: unknown, acc: unknown): unknown {
  return xaAirR4CollectVarsOps(xaAirInstArgs(ins), acc);
}

// local
function xaAirR4OneDst(ins: unknown): unknown {
  const ds = xaAirInstDsts(ins);
  if ((pairp(ds) && (tail(ds) === null))) {
    return xaAirVDstName(head(ds));
  } else {
    return null;
  }
}

/** Return `(cons has-i32vec len-or--1)` from parameter `p`'s facts (fail-closed if no `(kind i32-vec)`). */
// local
function xaAirR4ParamI32vecInfo(ps: unknown, vnm: unknown): unknown {
  if ((ps === null)) {
    return cons(null, -1n);
  } else if (al_equal(xaAirVParamName(head(ps)), vnm)) {
    if ((xaListLen(head(ps)) < 3n)) {
      return cons(null, -1n);
    } else {
      return xaAirR4PvecFacts(nth(2n, head(ps)), null, -1n);
    }
  } else {
    return xaAirR4ParamI32vecInfo(tail(ps), vnm);
  }
}

// local
function xaAirR4PvecFacts(fs: unknown, isIv: unknown, lv: bigint): unknown {
  if ((fs === null)) {
    return cons(isIv, lv);
  } else if ((pairp(head(fs)) &&
    al_equal(al_str(head(head(fs))), "kind") &&
    (xaListLen(head(fs)) === 2n) &&
    al_equal(al_str(nth(1n, head(fs))), "i32-vec"))) {
    return xaAirR4PvecFacts(tail(fs), true, lv);
  } else if ((pairp(head(fs)) &&
    al_equal(al_str(head(head(fs))), "len-is") &&
    (xaListLen(head(fs)) === 2n) &&
    al_truthy(xaAirS3FixnumP(nth(1n, head(fs)))) &&
    (nth(1n, head(fs)) >= 0n) &&
    (nth(1n, head(fs)) <= 1048576n))) {
    return xaAirR4PvecFacts(tail(fs), isIv, nth(1n, head(fs)));
  } else {
    return xaAirR4PvecFacts(tail(fs), isIv, lv);
  }
}

/** True when `base` is an entry parameter with `((len-is L) (kind i32-vec))` and `[off, off+4)` lies strictly in bounds. */
// local
function xaAirR4I32vecInboundsP(fn: unknown, base: unknown, off: bigint): unknown {
  const inf = xaAirR4ParamI32vecInfo(xaAirFnParams(fn), base);
  return (
    al_truthy(head(inf))
      ? (
        al_bool((tail(inf) > 0n)) &&
        (
          al_bool((off >= 11n)) &&
          (
            al_bool((off <= 1048576n)) &&
            al_bool((al_wrap((off + 4n)) <= al_wrap((11n + al_wrap((4n * tail(inf)))))))
          )
        )
      )
      : null
  );
}

/** True when `ins` is a provably non-trapping, non-volatile `(l.load (type i32) base (i off))` on an in-bounds `i32-vec` param. */
// local
function xaAirR4sb0SafeLoadP(fn: unknown, ins: unknown): unknown {
  const as = xaAirInstArgs(ins);
  return (
    al_equal(al_str(xaAirInstOp(ins)), "l.load")
      ? (
        (xaAirInstAttrs(ins) === null)
          ? (
            (xaAirInstFacts(ins) === null)
              ? (
                (xaListLen(as) === 3n)
                  ? (
                    al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type"))
                      ? (
                        al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i32")
                          ? (
                            al_eq(xaAirVOpTag(nth(1n, as)), sym("var"))
                              ? (
                                al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i"))
                                  ? (
                                    al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(2n, as))))
                                      ? xaAirR4I32vecInboundsP(fn, xaAirVOpArg1(nth(1n, as)), xaAirVOpArg1(nth(2n, as)))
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

// local
function xaAirR4sb0PureOpP(op: string): unknown {
  return (
    al_equal(op, "l.sext") ||
    (
      al_equal(op, "l.zext") ||
      (
        al_equal(op, "l.trunc") ||
        (
          al_equal(op, "l.eq") ||
          (
            al_equal(op, "l.ne") ||
            (
              al_equal(op, "l.lt") ||
              (al_equal(op, "l.le") || (al_equal(op, "l.gt") || al_equal(op, "l.ge")))
            )
          )
        )
      )
    )
  );
}

// local
function xaAirR4sb0NontrapAluP(op: string): unknown {
  return (
    al_equal(op, "l.sar") ||
    (
      al_equal(op, "l.shl") ||
      (
        al_equal(op, "l.shr") ||
        (
          al_equal(op, "l.add") ||
          (
            al_equal(op, "l.sub") ||
            (
              al_equal(op, "l.and") ||
              (
                al_equal(op, "l.or") ||
                (
                  al_equal(op, "l.xor") ||
                  (al_equal(op, "l.sext") || (al_equal(op, "l.zext") || al_equal(op, "l.trunc")))
                )
              )
            )
          )
        )
      )
    )
  );
}

// local
function xaAirR4sb0SplitInsts(fn: unknown, iv: readonly unknown[], i: bigint, n: bigint, keepVars: unknown, keepAcc: unknown, sinkAcc: unknown): unknown {
  if ((i >= n)) {
    return [true, reverse(keepAcc), reverse(sinkAcc)];
  } else {
    const ins = al_vec_ref(iv, i);
    const d = xaAirR4OneDst(ins);
    const op = al_str(xaAirInstOp(ins));
    if (al_truthy(xaAirR4sdStoreP(ins))) {
      return [null, null, null];
    } else if (((!(d === null)) && keepVars.has(d))) {
      return xaAirR4sb0SplitInsts(fn, iv, al_wrap((i + 1n)), n, keepVars, cons(ins, keepAcc), sinkAcc);
    } else if (((!(d === null)) &&
      (xaAirInstFacts(ins) === null) &&
      (xaAirInstAttrs(ins) === null) &&
      (al_truthy(xaAirR4sb0PureOpP(op)) || al_truthy(xaAirR4sb0SafeLoadP(fn, ins))))) {
      return xaAirR4sb0SplitInsts(fn, iv, al_wrap((i + 1n)), n, keepVars, keepAcc, cons(ins, sinkAcc));
    } else {
      return [null, null, null];
    }
  }
}

/** Backward closure of `need` inside `iv[0 .. n - 1]`. */
// local
function xaAirR4sb0KeepSet(iv: readonly unknown[], i: bigint, need: unknown): unknown {
  if ((i < 0n)) {
    return need;
  } else {
    const ins = al_vec_ref(iv, i);
    const d = xaAirR4OneDst(ins);
    if (((!(d === null)) && need.has(d))) {
      return xaAirR4sb0KeepSet(iv, al_wrap((i - 1n)), xaAirR4InstVars(ins, need));
    } else {
      return xaAirR4sb0KeepSet(iv, al_wrap((i - 1n)), need);
    }
  }
}

// local
function xaAirR4sb0HasB1P(is: unknown): unknown {
  if ((is === null)) {
    return null;
  } else if (al_equal(al_str(xaAirVDstType(head(xaAirInstDsts(head(is))))), "b1")) {
    return true;
  } else {
    return xaAirR4sb0HasB1P(tail(is));
  }
}

/** Append only across strictly non-trapping ALU/cast instructions that do not reference `dset` (preserves trap order!). */
// local
function xaAirR4sb0CanAppendP(iv: readonly unknown[], i: bigint, n: bigint, dset: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const ins = al_vec_ref(iv, i);
    if (((!al_truthy(xaAirR4sb0NontrapAluP(al_str(xaAirInstOp(ins))))) ||
      al_truthy(xaAirR4jtOverlapP(mapKeys(dset), xaAirR4InstVars(ins, new Map()))))) {
      return null;
    } else {
      return xaAirR4sb0CanAppendP(iv, al_wrap((i + 1n)), n, dset);
    }
  }
}

// local
function xaAirR4sb0DstsMap(is: unknown, m: unknown): unknown {
  if ((is === null)) {
    return m;
  } else {
    const d = xaAirR4OneDst(head(is));
    return xaAirR4sb0DstsMap(tail(is), ((d === null) ? m : mapPut(m, d, true)));
  }
}

// local
function xaAirR4sb0CloneInsts(is: unknown, dren: unknown, vren: unknown, acc: unknown): unknown {
  if ((is === null)) {
    return reverse(acc);
  } else {
    const ins = head(is);
    const d = xaAirR4OneDst(ins);
    const dty = xaAirVDstType(head(xaAirInstDsts(ins)));
    const nd = (dren.get(d) ?? null);
    const nargs = xaAirOptSubstOps(xaAirInstArgs(ins), vren, null);
    return xaAirR4sb0CloneInsts(tail(is), dren, vren, cons(
      xaAirMkInst([[nd, dty]], xaAirInstOp(ins), nargs, null, xaAirInstSrc(ins), xaAirInstAttrs(ins)),
      acc
    ));
  }
}

// local
function xaAirR4sb0MkVren(ks: unknown, sfx: unknown, m: unknown): unknown {
  if ((ks === null)) {
    return m;
  } else {
    return xaAirR4sb0MkVren(tail(ks), sfx, mapPut(m, head(ks), [sym("var"), (head(ks) + sfx)]));
  }
}

// local
function xaAirR4sb0MkDren(ks: unknown, sfx: unknown, m: unknown): unknown {
  if ((ks === null)) {
    return m;
  } else {
    return xaAirR4sb0MkDren(tail(ks), sfx, mapPut(m, head(ks), (head(ks) + sfx)));
  }
}

// local
function xaAirR4sb0Reach(wl: unknown, blocks: readonly unknown[], bi: unknown, seen: unknown): unknown {
  if ((wl === null)) {
    return seen;
  } else {
    const b = head(wl);
    if (seen.has(b)) {
      return xaAirR4sb0Reach(tail(wl), blocks, bi, seen);
    } else {
      const tm = xaAirBlkTerm(al_vec_ref(blocks, b));
      const tgs = ((tm === null) ? null : xaAirR2eqTargs(xaAirTermArgs(tm), bi, null));
      return xaAirR4sb0Reach(xaRevPrepend(tgs, tail(wl)), blocks, bi, mapPut(seen, b, true));
    }
  }
}

// local
function xaAirR4sb0DisjP(ks: unknown, m: unknown): unknown {
  if ((ks === null)) {
    return true;
  } else if (m.has(head(ks))) {
    return null;
  } else {
    return xaAirR4sb0DisjP(tail(ks), m);
  }
}

// local
function xaAirR4sb0SubSubset(blocks: readonly unknown[], b: bigint, nb: bigint, tset: unknown, subM: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else if ((!tset.has(b))) {
    return xaAirR4sb0SubSubset(blocks, al_wrap((b + 1n)), nb, tset, subM, cons(al_vec_ref(blocks, b), acc));
  } else {
    const blk = al_vec_ref(blocks, b);
    const tm = xaAirBlkTerm(blk);
    const iv1 = xaAirR2rlSubInsts(xaAirBlkInsts(blk), subM);
    const tm1 = (
      (tm === null)
        ? null
        : xaAirMkTerm(
          xaAirTermOp(tm),
          xaAirOptSubstOps(xaAirTermArgs(tm), subM, null),
          xaAirTermSrc(tm),
          xaAirTermAttrs(tm)
        )
    );
    return xaAirR4sb0SubSubset(blocks, al_wrap((b + 1n)), nb, tset, subM, cons(xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), iv1, tm1, xaAirBlkAttrs(blk)), acc));
  }
}

export function xaAirOptR4SinkB0CmpFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    if (((nb < 3n) || (!(al_truthy(xaAirR4NoRegP(blks, 0n, nb)))))) {
      return fn;
    } else {
      const bi = xaAirFnBlkidx(fn);
      const vt = xaAirFnValtbl(fn);
      const pri = xaAirOptBlksPri(blks, bi);
      const predsM = nth(0n, pri);
      const rpo = nth(1n, pri);
      if ((!(xaListLen(rpo) === nb))) {
        return fn;
      } else {
        const b0 = al_vec_ref(blks, 0n);
        const iv0 = xaAirBlkInsts(b0);
        const n0 = al_len(iv0);
        const tm0 = xaAirBlkTerm(b0);
        const it = xaAirDbpInstTgtsBlks(blks, 0n, nb, new Map());
        if (((n0 < 4n) ||
          (n0 > 8n) ||
          (tm0 === null) ||
          (!(al_equal(al_str(xaAirTermOp(tm0)), "br"))) ||
          (!(xaAirTermAttrs(tm0) === null)) ||
          al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(b0), "loop-header")))) {
          return fn;
        } else {
          const tas = xaAirTermArgs(tm0);
          if ((!((xaListLen(tas) >= 3n) &&
            al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")) &&
            al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")) &&
            (xaAirVOpArg2(nth(1n, tas)) === null) &&
            al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref")) &&
            (xaAirVOpArg2(nth(2n, tas)) === null)))) {
            return fn;
          } else {
            const tid = (bi.get(al_str(xaAirVOpArg1(nth(1n, tas)))) ?? null);
            const fid = (bi.get(al_str(xaAirVOpArg1(nth(2n, tas)))) ?? null);
            const keepVs = xaAirR4sb0KeepSet(iv0, al_wrap((n0 - 1n)), mapPut(new Map(), xaAirVOpArg1(nth(0n, tas)), true));
            const sp = xaAirR4sb0SplitInsts(fn, iv0, 0n, n0, keepVs, null, null);
            const sinkIs = nth(2n, sp);
            if (((!(al_truthy(nth(0n, sp)))) ||
              (sinkIs === null) ||
              (!al_truthy(xaAirR4sb0HasB1P(sinkIs))) ||
              (tid === null) ||
              (fid === null) ||
              (tid === fid) ||
              (!(xaListLen((predsM.get(tid) ?? null)) === 1n)) ||
              (!(xaListLen((predsM.get(fid) ?? null)) === 1n)) ||
              pairp(xaAirBlkParams(al_vec_ref(blks, tid))) ||
              pairp(xaAirBlkParams(al_vec_ref(blks, fid))) ||
              it.has(al_str(xaAirBlkName(al_vec_ref(blks, tid)))) ||
              it.has(al_str(xaAirBlkName(al_vec_ref(blks, fid)))))) {
              return fn;
            } else {
              const tset = xaAirR4sb0Reach([tid], blks, bi, new Map());
              const fset = xaAirR4sb0Reach([fid], blks, bi, new Map());
              const dset = xaAirR4sb0DstsMap(sinkIs, new Map());
              if ((tset.has(0n) ||
                fset.has(0n) ||
                (!(al_truthy(xaAirR4sb0DisjP(mapKeys(tset), fset)))) ||
                (!(al_truthy(xaAirR2uFactsCleanP(fn, blks, dset)))))) {
                return fn;
              } else {
                const dks = mapKeys(dset);
                const sfx = xaAirR2PickSfx("_r4sk", dks, null, vt, bi, 0n);
                const vren = xaAirR4sb0MkVren(dks, sfx, new Map());
                const dren = xaAirR4sb0MkDren(dks, sfx, new Map());
                const clSink = xaAirR4sb0CloneInsts(sinkIs, dren, vren, null);
                const nb0 = xaAirMkBlk(
                  0n,
                  xaAirBlkName(b0),
                  xaAirBlkParams(b0),
                  xaAirListToVec(nth(1n, sp)),
                  tm0,
                  xaAirBlkAttrs(b0)
                );
                const tblk = al_vec_ref(blks, tid);
                const tiv = xaAirBlkInsts(tblk);
                const ntblk = xaAirMkBlk(
                  tid,
                  xaAirBlkName(tblk),
                  null,
                  xaAirListToVec(xaAppendFast(clSink, reverse(xaAirOptGvnPrefix(tiv, 0n, al_len(tiv), null)))),
                  xaAirBlkTerm(tblk),
                  xaAirBlkAttrs(tblk)
                );
                const fblk = al_vec_ref(blks, fid);
                const fiv = xaAirBlkInsts(fblk);
                const fivL = reverse(xaAirOptGvnPrefix(fiv, 0n, al_len(fiv), null));
                const appF = xaAirR4sb0CanAppendP(fiv, 0n, al_len(fiv), dset);
                const nfblk = xaAirMkBlk(
                  fid,
                  xaAirBlkName(fblk),
                  null,
                  xaAirListToVec((al_truthy(appF) ? xaAppendFast(fivL, sinkIs) : xaAppendFast(sinkIs, fivL))),
                  xaAirBlkTerm(fblk),
                  xaAirBlkAttrs(fblk)
                );
                const b1 = xaAirR2ApplyEdits(
                  blks,
                  0n,
                  nb,
                  mapPut(mapPut(mapPut(new Map(), 0n, nb0), tid, ntblk), fid, nfblk),
                  null
                );
                const b2 = xaAirR4sb0SubSubset(b1, 0n, nb, tset, vren, null);
                return xaAirOptRebuildFn(fn, b2);
              }
            }
          }
        }
      }
    }
  }
}

// local
function xaAirR4d2DropNth(xs: unknown, k: bigint, i: bigint, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((i === k)) {
    return xaAirR4d2DropNth(tail(xs), k, al_wrap((i + 1n)), acc);
  } else {
    return xaAirR4d2DropNth(tail(xs), k, al_wrap((i + 1n)), cons(head(xs), acc));
  }
}

// local
function xaAirR4d2FindSubK(iv: readonly unknown[], i: bigint, n: bigint, l0Nm: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(iv, i);
    const d = xaAirR4OneDst(ins);
    const as = xaAirInstArgs(ins);
    if (((!(d === null)) &&
      al_equal(al_str(xaAirInstOp(ins)), "l.sub") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, as)), l0Nm) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))) &&
      (xaAirVOpArg1(nth(1n, as)) > 0n))) {
      return cons(d, xaAirVOpArg1(nth(1n, as)));
    } else {
      return xaAirR4d2FindSubK(iv, al_wrap((i + 1n)), n, l0Nm);
    }
  }
}

/** Find single backedge block jumping to `hnm` passing `(l.fix.word (l.sub l0-nm step))` at `pidx`. */
// local
function xaAirR4d2FindBackedge(blocks: readonly unknown[], b: bigint, nb: bigint, hnm: unknown, pidx: bigint, l0Nm: unknown, step: bigint, found: unknown): unknown {
  if ((b >= nb)) {
    return found;
  } else {
    const blk = al_vec_ref(blocks, b);
    const tm = xaAirBlkTerm(blk);
    if (((!(tm === null)) && al_equal(al_str(xaAirTermOp(tm)), "jump"))) {
      const bref = head(xaAirTermArgs(tm));
      if ((!(al_equal(al_str(xaAirVOpArg1(bref)), hnm)))) {
        return xaAirR4d2FindBackedge(blocks, al_wrap((b + 1n)), nb, hnm, pidx, l0Nm, step, found);
      } else if ((!(found === null))) {
        return sym("multi");
      } else {
        const bargs = xaAirVOpArg2(bref);
        const iv = xaAirBlkInsts(blk);
        const ak = ((pidx < xaListLen(bargs)) ? nth(pidx, bargs) : null);
        const ok = (
          (!(ak === null))
            ? (
              al_eq(xaAirVOpTag(ak), sym("var"))
                ? xaAirR4d2IsFixSubP(iv, xaAirVOpArg1(ak), l0Nm, step)
                : null
            )
            : null
        );
        if (al_truthy(ok)) {
          return xaAirR4d2FindBackedge(blocks, al_wrap((b + 1n)), nb, hnm, pidx, l0Nm, step, cons(b, bargs));
        } else {
          return sym("multi");
        }
      }
    } else {
      return xaAirR4d2FindBackedge(blocks, al_wrap((b + 1n)), nb, hnm, pidx, l0Nm, step, found);
    }
  }
}

// local
function xaAirR4d2IsFixSubP(iv: readonly unknown[], vnm: unknown, l0Nm: unknown, step: bigint): unknown {
  const defM = xaAirR4d2IvDefs(iv, 0n, al_len(iv), new Map());
  const fi = (defM.get(vnm) ?? null);
  if (((!(fi === null)) &&
    al_equal(al_str(xaAirInstOp(fi)), "l.fix.word") &&
    (xaListLen(xaAirInstArgs(fi)) === 1n) &&
    al_eq(xaAirVOpTag(head(xaAirInstArgs(fi))), sym("var")))) {
    const si = (defM.get(xaAirVOpArg1(head(xaAirInstArgs(fi)))) ?? null);
    return (
      al_bool((!(si === null))) &&
      (
        al_equal(al_str(xaAirInstOp(si)), "l.sub") &&
        (
          al_bool((xaListLen(xaAirInstArgs(si)) === 2n)) &&
          (
            al_eq(xaAirVOpTag(nth(0n, xaAirInstArgs(si))), sym("var")) &&
            (
              al_equal(xaAirVOpArg1(nth(0n, xaAirInstArgs(si))), l0Nm) &&
              (
                al_eq(xaAirVOpTag(nth(1n, xaAirInstArgs(si))), sym("imm-i")) &&
                al_equal(xaAirVOpArg1(nth(1n, xaAirInstArgs(si))), step)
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

// local
function xaAirR4d2IvDefs(iv: readonly unknown[], i: bigint, n: bigint, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const ins = al_vec_ref(iv, i);
    const d = xaAirR4OneDst(ins);
    return xaAirR4d2IvDefs(iv, al_wrap((i + 1n)), n, ((d === null) ? m : mapPut(m, d, ins)));
  }
}

/** Verify `jargs` matches `dsts` in exact 1-to-1 order (`(var d0) ... (var d_{k-1})`). */
// local
function xaAirR4d2ArgsMatchDsts(dsts: unknown, jargs: unknown): unknown {
  if (((dsts === null) && (jargs === null))) {
    return true;
  } else if (((dsts === null) || (jargs === null))) {
    return null;
  } else if ((al_eq(xaAirVOpTag(head(jargs)), sym("var")) &&
    al_equal(xaAirVOpArg1(head(jargs)), xaAirVDstName(head(dsts))))) {
    return xaAirR4d2ArgsMatchDsts(tail(dsts), tail(jargs));
  } else {
    return null;
  }
}

/** Verify none of `dsts` escape `sid` (only used inside `sid`'s `(jump cont d0 ...)` so cloning `cins` keeps SSA dominance). */
// local
function xaAirR4d2DstsLocalP(dsts: unknown, blocks: readonly unknown[], nb: bigint, sid: bigint): unknown {
  if ((dsts === null)) {
    return true;
  } else if (al_truthy(xaAirR4jpUsesOutsideP(blocks, 0n, nb, sid, new Map(), xaAirVDstName(head(dsts))))) {
    return null;
  } else {
    return xaAirR4d2DstsLocalP(tail(dsts), blocks, nb, sid);
  }
}

/**
 * Strictly validate `rec_blk` -> `(br (l.eq lsub K) peeled slow)` where `slow` has sole pred `rec_blk`, 0 params,
 * 1 inst `cins = (call fname ... (l.fix.word lsub) ...)` and `(jump cont d0 ... d_{nrets-1})` with all `d_i` local to `slow`.
 */
// local
function xaAirR4d2MatchSlow(rblk: unknown, recId: bigint, blocks: readonly unknown[], nb: bigint, bi: unknown, predsM: unknown, fname: unknown, np: bigint, nrets: bigint, pidx: bigint, lsubNm: unknown, kval: bigint): unknown {
  const riv = xaAirBlkInsts(rblk);
  const rtm = xaAirBlkTerm(rblk);
  const rdefs = xaAirR4d2IvDefs(riv, 0n, al_len(riv), new Map());
  if (((rtm === null) ||
    (!(al_equal(al_str(xaAirTermOp(rtm)), "br"))) ||
    (!(xaAirTermAttrs(rtm) === null)))) {
    return null;
  } else {
    const tas = xaAirTermArgs(rtm);
    const ci = (
      ((xaListLen(tas) >= 3n) && al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")))
        ? (rdefs.get(xaAirVOpArg1(nth(0n, tas))) ?? null)
        : null
    );
    const cas = (((!(ci === null)) && al_equal(al_str(xaAirInstOp(ci)), "l.eq")) ? xaAirInstArgs(ci) : null);
    const cOk = (
      al_bool((xaListLen(cas) === 2n)) &&
      (
        al_eq(xaAirVOpTag(nth(0n, cas)), sym("var")) &&
        (
          al_equal(xaAirVOpArg1(nth(0n, cas)), lsubNm) &&
          (
            al_eq(xaAirVOpTag(nth(1n, cas)), sym("imm-i")) &&
            (
              al_equal(xaAirVOpArg1(nth(1n, cas)), kval) &&
              (
                al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")) &&
                (
                  al_bool((xaAirVOpArg2(nth(1n, tas)) === null)) &&
                  (
                    al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref")) &&
                    al_bool((xaAirVOpArg2(nth(2n, tas)) === null))
                  )
                )
              )
            )
          )
        )
      )
    );
    const sid = (al_truthy(cOk) ? (bi.get(al_str(xaAirVOpArg1(nth(2n, tas)))) ?? null) : null);
    if (((sid === null) || (!(al_equal((predsM.get(sid) ?? null), [recId]))))) {
      return null;
    } else {
      const sblk = al_vec_ref(blocks, sid);
      const siv = xaAirBlkInsts(sblk);
      const stm = xaAirBlkTerm(sblk);
      if ((pairp(xaAirBlkParams(sblk)) ||
        (!(al_len(siv) === 1n)) ||
        (stm === null) ||
        (!(al_equal(al_str(xaAirTermOp(stm)), "jump"))) ||
        (!(xaAirTermAttrs(stm) === null)))) {
        return null;
      } else {
        const cins = al_vec_ref(siv, 0n);
        const as = xaAirInstArgs(cins);
        const jref = head(xaAirTermArgs(stm));
        const cargs = (pairp(as) ? tail(as) : null);
        const ak = ((pidx < xaListLen(cargs)) ? nth(pidx, cargs) : null);
        const fwi = (
          ((!(ak === null)) && al_eq(xaAirVOpTag(ak), sym("var")))
            ? (rdefs.get(xaAirVOpArg1(ak)) ?? null)
            : null
        );
        const akOk = (
          al_bool((!(fwi === null))) &&
          (
            al_equal(al_str(xaAirInstOp(fwi)), "l.fix.word") &&
            (
              al_bool((xaListLen(xaAirInstArgs(fwi)) === 1n)) &&
              (
                al_eq(xaAirVOpTag(head(xaAirInstArgs(fwi))), sym("var")) &&
                al_equal(xaAirVOpArg1(head(xaAirInstArgs(fwi))), lsubNm)
              )
            )
          )
        );
        if ((al_truthy(akOk) &&
          al_equal(al_str(xaAirInstOp(cins)), "call") &&
          (xaListLen(xaAirInstDsts(cins)) === nrets) &&
          al_eq(xaAirVOpTag(head(as)), sym("imm-sym")) &&
          al_equal(al_str(xaAirVOpArg1(head(as))), fname) &&
          (xaListLen(cargs) === np) &&
          (xaAirInstFacts(cins) === null) &&
          al_truthy(xaAirR4d2ArgsMatchDsts(xaAirInstDsts(cins), xaAirVOpArg2(jref))) &&
          al_truthy(xaAirR4d2DstsLocalP(xaAirInstDsts(cins), blocks, nb, sid)))) {
          return [sid, cins, jref];
        } else {
          return null;
        }
      }
    }
  }
}

/** Rebuild raw-mv `abi` attr with parameter `pidx` dropped (7 -> 6 params so 100% fits in SysV registers!). */
// local
function xaAirR4d2DropAbiParam(attrs: unknown, pidx: bigint, acc: unknown): unknown {
  if ((attrs === null)) {
    return reverse(acc);
  } else {
    const a = head(attrs);
    if ((pairp(a) && al_equal(al_str(head(a)), "abi") && pairp(tail(a)) && pairp(head(tail(a))))) {
      const spec = head(tail(a));
      const tag = nth(0n, spec);
      const ps = nth(1n, spec);
      const rs = nth(2n, spec);
      const ps1 = (
        (pairp(ps) && al_equal(al_str(head(ps)), "params"))
          ? cons(head(ps), xaAirR4d2DropNth(tail(ps), pidx, 0n, null))
          : ps
      );
      return xaAirR4d2DropAbiParam(tail(attrs), pidx, cons(["abi", [tag, ps1, rs]], acc));
    } else {
      return xaAirR4d2DropAbiParam(tail(attrs), pidx, cons(a, acc));
    }
  }
}

/** Check whether `fn` qualifies for 6-arg constant-step specialization (`F__r4d2` & `F__r4d3`). */
// local
function xaAirR4d2Match(fn: unknown, fnNames: unknown): unknown {
  const at = xaAirFnAttrs(fn);
  const fname = al_str(xaAirFnName(fn));
  const ps = xaAirFnParams(fn);
  const np = xaListLen(ps);
  const nrets = xaListLen(xaAirFnRets(fn));
  if (((!al_truthy(xaAirOptLoopEnabledP(fn))) ||
    (!(al_truthy(xaAirVHasAttrP(at, "raw-mv")))) ||
    al_truthy(xaAirVHasAttrP(at, "opt-size")) ||
    al_truthy(xaAirVHasAttrP(at, "wproof-body")) ||
    al_truthy(xaAirVHasAttrP(at, "ffi-export")) ||
    (!(al_truthy(xaAirVHasAttrP(at, "closed-world")) || al_truthy(xaAirVHasAttrP(at, "mod-local")))) ||
    (!(np === 7n)) ||
    (nrets < 2n) ||
    fnNames.has((fname + "__r4d2")) ||
    fnNames.has((fname + "__r4d3")))) {
    return null;
  } else {
    const blocks = xaAirFnBlocks(fn);
    const nb = al_len(blocks);
    const bi = xaAirFnBlkidx(fn);
    if (((nb < 6n) || (!(al_truthy(xaAirR4NoRegP(blocks, 0n, nb)))))) {
      return null;
    } else {
      const pri = xaAirOptBlksPri(blocks, bi);
      const predsM = nth(0n, pri);
      const rpo = nth(1n, pri);
      if ((!(xaListLen(rpo) === nb))) {
        return null;
      } else {
        const it = xaAirDbpInstTgtsBlks(blocks, 0n, nb, new Map());
        const spec = xaAirR4mlMatchEntry(fn, blocks, bi, it);
        if ((spec === null)) {
          return null;
        } else {
          const pidx = nth(0n, spec);
          const kval = nth(1n, spec);
          const baseId = nth(2n, spec);
          const recId = nth(3n, spec);
          const bset = nth(4n, spec);
          const l0Nm = nth(5n, spec);
          const b0 = al_vec_ref(blocks, 0n);
          const iv0 = xaAirBlkInsts(b0);
          const pknm = xaAirVParamName(nth(pidx, ps));
          const rblk = al_vec_ref(blocks, recId);
          const riv = xaAirBlkInsts(rblk);
          const sub = xaAirR4d2FindSubK(riv, 0n, al_len(riv), l0Nm);
          if (((sub === null) ||
            (!(al_len(iv0) === 2n)) ||
            al_truthy(xaAirR4jpIvUses(iv0, 1n, 2n, pknm)) ||
            al_truthy(xaAirR4jpUsesOutsideP(blocks, 0n, nb, 0n, new Map(), pknm)))) {
            return null;
          } else {
            const lsubNm = head(sub);
            const step = tail(sub);
            const k2 = (kval + step);
            const s2 = (step * 2n);
            const k3 = (kval + s2);
            const kOk = (
              al_truthy(xaAirS3FixnumP(kval))
                ? (
                  al_truthy(xaAirS3FixnumP(step))
                    ? (
                      al_truthy(xaAirS3FixnumP(k2))
                        ? (
                          al_truthy(xaAirS3FixnumP(s2))
                            ? (
                              al_truthy(xaAirS3FixnumP(k3))
                                ? (al_bool(((kval & 7n) === 0n)) && al_bool(((step & 7n) === 0n)))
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
            const be = (
              al_truthy(kOk)
                ? xaAirR4d2FindBackedge(blocks, 1n, nb, al_str(xaAirBlkName(b0)), pidx, l0Nm, step, null)
                : null
            );
            const beOk = (
              (!(be === null))
                ? (
                  (!(al_eq(be, sym("multi"))))
                    ? (
                      al_equal((predsM.get(0n) ?? null), [head(be)])
                        ? (
                          (!it.has(al_str(xaAirBlkName(b0))))
                            ? xaAirR2uFactsCleanP(fn, blocks, xaAirR4jtPnames(xaAirBlkParams(b0), mapPut(new Map(), l0Nm, true)))
                            : null
                        )
                        : null
                    )
                    : null
                )
                : null
            );
            const sl = (
              al_truthy(beOk)
                ? xaAirR4d2MatchSlow(rblk, recId, blocks, nb, bi, predsM, fname, np, nrets, pidx, lsubNm, kval)
                : null
            );
            if (((sl === null) || it.has(al_str(xaAirBlkName(al_vec_ref(blocks, nth(0n, sl))))))) {
              return null;
            } else {
              return [pidx, kval, step, baseId, recId, bset, l0Nm, lsubNm, be, sl];
            }
          }
        }
      }
    }
  }
}

/** Build `F__r4d2` (`p_k = K + step`, 6 params, 0 calls, 0 loops) or `F__r4d3` (`K + 2*step`, 6 params, calls `F__r4d2`). */
// local
function xaAirR4d2BuildSpec(fn: unknown, spec: unknown, sname: unknown, kconst: bigint, nextCallNm: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const vt = xaAirFnValtbl(fn);
  const bi = xaAirFnBlkidx(fn);
  const pidx = nth(0n, spec);
  const kval = nth(1n, spec);
  const baseId = nth(3n, spec);
  const bset = nth(5n, spec);
  const l0Nm = nth(6n, spec);
  const be = nth(8n, spec);
  const beId = head(be);
  const beArgs = tail(be);
  const sl = nth(9n, spec);
  const slId = nth(0n, sl);
  const slIns = nth(1n, sl);
  const b0 = al_vec_ref(blocks, 0n);
  const ps0 = xaAirBlkParams(b0);
  const ps6 = xaAirR4d2DropNth(ps0, pidx, 0n, null);
  const fnAt6 = xaAirR4d2DropAbiParam(xaAirFnAttrs(fn), pidx, null);
  const kIns = xaAirMkInst(
    [[l0Nm, "i64"]],
    "l.add",
    [[sym("imm-i"), kconst], [sym("imm-i"), 0n]],
    null,
    null,
    null
  );
  const i1B0 = al_vec_ref(xaAirBlkInsts(b0), 1n);
  const nb0 = xaAirMkBlk(
    0n,
    xaAirBlkName(b0),
    ps6,
    xaAirListToVec([kIns, i1B0]),
    xaAirBlkTerm(b0),
    xaAirR2uStripLh(xaAirBlkAttrs(b0), null)
  );
  const beBlk = al_vec_ref(blocks, beId);
  const be6 = xaAirR4d2DropNth(beArgs, pidx, 0n, null);
  if ((!(nextCallNm === null))) {
    const slArgs6 = xaAirR4d2DropNth(tail(xaAirInstArgs(slIns)), pidx, 0n, null);
    const slAt6 = xaAirR4d2DropAbiParam(xaAirInstAttrs(slIns), pidx, null);
    const slIns6 = xaAirMkInst(
      xaAirInstDsts(slIns),
      "call",
      cons([sym("imm-sym"), nextCallNm], slArgs6),
      null,
      xaAirInstSrc(slIns),
      slAt6
    );
    const nsl = xaAirMkBlk(
      slId,
      xaAirBlkName(al_vec_ref(blocks, slId)),
      null,
      xaAirListToVec([slIns6]),
      xaAirBlkTerm(al_vec_ref(blocks, slId)),
      null
    );
    const beTc = xaAirMkTerm("tailcall", cons([sym("imm-sym"), nextCallNm], be6), null, slAt6);
    const nbe = xaAirMkBlk(
      beId,
      xaAirBlkName(beBlk),
      xaAirBlkParams(beBlk),
      xaAirBlkInsts(beBlk),
      beTc,
      xaAirBlkAttrs(beBlk)
    );
    const b1 = xaAirR2ApplyEdits(
      blocks,
      0n,
      nb,
      mapPut(mapPut(mapPut(new Map(), 0n, nb0), slId, nsl), beId, nbe),
      null
    );
    const sfn = xaAirMkFn(
      sname,
      ps6,
      xaAirFnRets(fn),
      xaAirFnEffects(fn),
      xaAirFnCaps(fn),
      b1,
      new Map(),
      null,
      new Map(),
      fnAt6
    );
    return xaAirOptLFnCore(xaAirOptLCfgDce(xaAirOptRebuildFn(sfn, b1)));
  } else {
    const bbids = mapKeys(bset);
    const ds = xaAirR2eqDset(bbids, blocks, new Map(), new Map());
    const dset = head(ds);
    const bsetN = tail(ds);
    const sfx = xaAirR2PickSfx("_r4d2", mapKeys(dset), mapKeys(bsetN), vt, bi, 0n);
    const vren = xaAirR2uBuildVren(mapKeys(dset), sfx, new Map());
    const pmap0 = xaAirR2jBindParams(ps6, be6, new Map());
    const pmap = mapPut(pmap0, l0Nm, [sym("imm-i"), kval]);
    const clones = xaAirR4d2CloneBase(bbids, blocks, vren, bsetN, sfx, pmap, null);
    const nbe = xaAirMkBlk(
      beId,
      xaAirBlkName(beBlk),
      xaAirBlkParams(beBlk),
      xaAirBlkInsts(beBlk),
      xaAirMkTerm(
        "jump",
        [[sym("blk-ref"), (al_str(xaAirBlkName(al_vec_ref(blocks, baseId))) + sfx), null]],
        null,
        null
      ),
      xaAirBlkAttrs(beBlk)
    );
    const b1 = xaAirR2ApplyEdits(blocks, 0n, nb, mapPut(mapPut(new Map(), 0n, nb0), beId, nbe), null);
    const b2 = xaAirOptLAppendBlks(b1, 0n, nb, clones, null);
    const sfn = xaAirMkFn(
      sname,
      ps6,
      xaAirFnRets(fn),
      xaAirFnEffects(fn),
      xaAirFnCaps(fn),
      b2,
      new Map(),
      null,
      new Map(),
      fnAt6
    );
    return xaAirOptLFnCore(xaAirOptLCfgDce(xaAirOptRebuildFn(sfn, b2)));
  }
}

// local
function xaAirR4d2CloneBase(bbids: unknown, blocks: readonly unknown[], vren: unknown, bsetN: unknown, sfx: unknown, pmap: unknown, acc: unknown): unknown {
  if ((bbids === null)) {
    return reverse(acc);
  } else {
    const b = head(bbids);
    const blk = al_vec_ref(blocks, b);
    const bnm = (al_str(xaAirBlkName(blk)) + sfx);
    const ps1 = xaAirR4mlRenParams(xaAirBlkParams(blk), vren, null);
    const iv0 = xaAirR2uRenInsts(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), vren, bsetN, "", "", sfx, null);
    const iv1 = xaAirR2rlSubInsts(iv0, pmap);
    const tm = xaAirBlkTerm(blk);
    const targs1 = xaAirOptSubstOps(xaAirR2uRenOps(xaAirTermArgs(tm), vren, bsetN, "", "", sfx, null), pmap, null);
    const tm1 = xaAirMkTerm(xaAirTermOp(tm), targs1, xaAirTermSrc(tm), xaAirTermAttrs(tm));
    return xaAirR4d2CloneBase(tail(bbids), blocks, vren, bsetN, sfx, pmap, cons(xaAirMkBlk(-1n, bnm, ps1, iv1, tm1, xaAirR2uStripLh(xaAirBlkAttrs(blk), null)), acc));
  }
}

/** Dispatch `sl_blk` in original `F`: `lsub == K+step -> F__r4d2`, `lsub == K+2*step -> F__r4d3`, else `F`! */
// local
function xaAirR4d2PatchOrig(fn: unknown, spec: unknown, d2nm: unknown, d3nm: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const vt = xaAirFnValtbl(fn);
  const bi = xaAirFnBlkidx(fn);
  const pidx = nth(0n, spec);
  const kval = nth(1n, spec);
  const step = nth(2n, spec);
  const lsubNm = nth(7n, spec);
  const sl = nth(9n, spec);
  const slId = nth(0n, sl);
  const slIns = nth(1n, sl);
  const slJref = nth(2n, sl);
  const slBlk = al_vec_ref(blocks, slId);
  const args6 = xaAirR4d2DropNth(tail(xaAirInstArgs(slIns)), pidx, 0n, null);
  const at6 = xaAirR4d2DropAbiParam(xaAirInstAttrs(slIns), pidx, null);
  const c2nm = xaAirOptLoopFreshBlk("_r4d2c_", "", 0n, vt, new Map());
  const c3nm = xaAirOptLoopFreshBlk("_r4d3c_", "", 0n, vt, mapPut(new Map(), c2nm, true));
  const fd2 = xaAirR4mlMkFreshDsts(xaAirInstDsts(slIns), vt, mapPut(mapPut(new Map(), c2nm, true), c3nm, true), 10n, null, null);
  const fd3 = xaAirR4mlMkFreshDsts(xaAirInstDsts(slIns), vt, nth(2n, fd2), 20n, null, null);
  const b2nm = xaAirOptLoopFreshBlk("r4d2_c_", "", 0n, bi, new Map());
  const b3chk = xaAirOptLoopFreshBlk("r4d3_k_", "", 0n, bi, mapPut(new Map(), b2nm, true));
  const b3nm = xaAirOptLoopFreshBlk("r4d3_c_", "", 0n, bi, mapPut(mapPut(new Map(), b2nm, true), b3chk, true));
  const brnm = xaAirOptLoopFreshBlk(
    "r4d2_r_",
    "",
    0n,
    bi,
    mapPut(mapPut(mapPut(new Map(), b2nm, true), b3chk, true), b3nm, true)
  );
  const cnm = al_str(xaAirVOpArg1(slJref));
  const nsl = xaAirMkBlk(
    slId,
    xaAirBlkName(slBlk),
    null,
    xaAirListToVec(
      [
        xaAirMkInst(
          [[c2nm, "b1"]],
          "l.eq",
          [[sym("var"), lsubNm], [sym("imm-i"), al_wrap((kval + step))]],
          null,
          null,
          null
        )
      ]
    ),
    xaAirMkTerm(
      "br",
      [[sym("var"), c2nm], [sym("blk-ref"), b2nm, null], [sym("blk-ref"), b3chk, null]],
      null,
      null
    ),
    null
  );
  const bd2 = xaAirMkBlk(
    -1n,
    b2nm,
    null,
    xaAirListToVec(
      [
        xaAirMkInst(
          nth(0n, fd2),
          "call",
          cons([sym("imm-sym"), d2nm], args6),
          null,
          xaAirInstSrc(slIns),
          at6
        )
      ]
    ),
    xaAirMkTerm("jump", [[sym("blk-ref"), cnm, nth(1n, fd2)]], null, null),
    null
  );
  const bk3 = xaAirMkBlk(
    -1n,
    b3chk,
    null,
    xaAirListToVec(
      [
        xaAirMkInst(
          [[c3nm, "b1"]],
          "l.eq",
          [[sym("var"), lsubNm], [sym("imm-i"), al_wrap((kval + al_wrap((step * 2n))))]],
          null,
          null,
          null
        )
      ]
    ),
    xaAirMkTerm(
      "br",
      [[sym("var"), c3nm], [sym("blk-ref"), b3nm, null], [sym("blk-ref"), brnm, null]],
      null,
      null
    ),
    null
  );
  const bd3 = xaAirMkBlk(
    -1n,
    b3nm,
    null,
    xaAirListToVec(
      [
        xaAirMkInst(
          nth(0n, fd3),
          "call",
          cons([sym("imm-sym"), d3nm], args6),
          null,
          xaAirInstSrc(slIns),
          at6
        )
      ]
    ),
    xaAirMkTerm("jump", [[sym("blk-ref"), cnm, nth(1n, fd3)]], null, null),
    null
  );
  const brec = xaAirMkBlk(-1n, brnm, null, xaAirBlkInsts(slBlk), xaAirBlkTerm(slBlk), null);
  const b1 = xaAirR2ApplyEdits(blocks, 0n, nb, mapPut(new Map(), slId, nsl), null);
  const b2 = xaAirOptLAppendBlks(b1, 0n, nb, [bd2, bk3, bd3, brec], null);
  return xaAirOptRebuildFn(fn, b2);
}

// local
function xaAirR4d2FnNames(fns: unknown, m: unknown): unknown {
  if ((fns === null)) {
    return m;
  } else {
    return xaAirR4d2FnNames(tail(fns), mapPut(m, al_str(xaAirFnName(head(fns))), true));
  }
}

// local
function xaAirR4d2ModLoop(fns: unknown, fnNames: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    const fn = head(fns);
    const spec = xaAirR4d2Match(fn, fnNames);
    if ((spec === null)) {
      return xaAirR4d2ModLoop(tail(fns), fnNames, cons(fn, acc));
    } else {
      const blks = xaAirFnBlocks(fn);
      const pknm = xaAirVParamName(nth(nth(0n, spec), xaAirFnParams(fn)));
      if (al_truthy(xaAirR4jpUsesOutsideP(blks, 0n, al_len(blks), 0n, new Map(), pknm))) {
        return xaAirR4d2ModLoop(tail(fns), fnNames, cons(fn, acc));
      } else {
        const fname = al_str(xaAirFnName(fn));
        const d2nm = (fname + "__r4d2");
        const d3nm = (fname + "__r4d3");
        const kval = nth(1n, spec);
        const step = nth(2n, spec);
        const fD2 = xaAirOptR4SplitEnumFn(xaAirR4d2BuildSpec(fn, spec, d2nm, al_wrap((kval + step)), null));
        const fD3 = xaAirR4d2BuildSpec(fn, spec, d3nm, al_wrap((kval + al_wrap((step * 2n)))), d2nm);
        const fn1 = xaAirR4d2PatchOrig(fn, spec, d2nm, d3nm);
        return xaAirR4d2ModLoop(tail(fns), mapPut(mapPut(fnNames, d2nm, true), d3nm, true), cons(fD3, cons(fD2, cons(fn1, acc))));
      }
    }
  }
}

export function xaAirOptR4SpecRecD2Fns(fns: unknown): unknown {
  return xaAirR4d2ModLoop(fns, xaAirR4d2FnNames(fns, new Map()), null);
}

// local
function xaAirR4sdStoreP(ins: unknown): unknown {
  const op = al_str(xaAirInstOp(ins));
  return (
    al_equal(op, "l.store") ||
    (
      al_equal(op, "l.storex") ||
      (
        al_equal(op, "v.store") ||
        (
          al_equal(op, "call") ||
          (
            al_equal(op, "call.u") ||
            (
              al_equal(op, "call.ind") ||
              (
                al_equal(op, "call.rt") ||
                (
                  al_equal(op, "l.alloc") ||
                  (al_equal(op, "l.gc.wb") || (al_equal(op, "l.atomic.cas") || al_equal(op, "l.atomic.rmw")))
                )
              )
            )
          )
        )
      )
    )
  );
}

// local
function xaAirR4ssNegCmpOp(op: string): unknown {
  if (al_equal(op, "l.ge")) {
    return "l.lt";
  } else if (al_equal(op, "l.lt")) {
    return "l.ge";
  } else if (al_equal(op, "l.gt")) {
    return "l.le";
  } else if (al_equal(op, "l.le")) {
    return "l.gt";
  } else if (al_equal(op, "l.eq")) {
    return "l.ne";
  } else if (al_equal(op, "l.ne")) {
    return "l.eq";
  } else if (al_equal(op, "l.uge")) {
    return "l.ult";
  } else if (al_equal(op, "l.ult")) {
    return "l.uge";
  } else if (al_equal(op, "l.ugt")) {
    return "l.ule";
  } else if (al_equal(op, "l.ule")) {
    return "l.ugt";
  } else {
    return "";
  }
}

// local
function xaAirR4ssOpKey(op: unknown): unknown {
  const tg = xaAirVOpTag(op);
  if (al_eq(tg, sym("var"))) {
    const s = al_str(xaAirVOpArg1(op));
    return ("v" + (al_str(al_len(s)) + (":" + s)));
  } else if (al_eq(tg, sym("imm-i"))) {
    return ("i:" + al_str(xaAirVOpArg1(op)));
  } else {
    return "";
  }
}

// local
function xaAirR4ssCmpKey(op: string, a: unknown, b: unknown): unknown {
  const ka = xaAirR4ssOpKey(a);
  const kb = xaAirR4ssOpKey(b);
  if ((al_equal(ka, "") || al_equal(kb, ""))) {
    return "";
  } else {
    return (op + ("|" + (ka + ("|" + kb))));
  }
}

// local
function xaAirR4ssSelKey(dty: string, c: unknown, a: unknown, b: unknown): unknown {
  const kc = xaAirR4ssOpKey(c);
  const ka = xaAirR4ssOpKey(a);
  const kb = xaAirR4ssOpKey(b);
  if ((al_equal(kc, "") || al_equal(ka, "") || al_equal(kb, ""))) {
    return "";
  } else {
    return (dty + ("|" + (kc + ("|" + (ka + ("|" + kb))))));
  }
}

/**
 * Collect block-level `def-blk`, `cmp-m` (integer compares only!), `sel-m`, `ldx-m` (unattributed `i32` loads on
 * writable `i32-vec` params), and `tm` (ONLY exact width-preserving `l.sext i64 (i32)` and `l.trunc i32 (i64)`!).
 */
// local
function xaAirR4ssIntOpP(op: unknown, vt: unknown): unknown {
  const tg = xaAirVOpTag(op);
  if (al_eq(tg, sym("imm-i"))) {
    return true;
  } else if (al_eq(tg, sym("var"))) {
    const ty = al_str(xaAirVOpType(op, vt));
    return (al_equal(ty, "i64") || (al_equal(ty, "i32") || (al_equal(ty, "i16") || al_equal(ty, "i8"))));
  } else {
    return null;
  }
}

// local
function xaAirR4ssScanInst(fn: unknown, vt: unknown, iv: readonly unknown[], i: bigint, n: bigint, b: bigint, db: unknown, cm: unknown, sm: unknown, lm: unknown, tm: unknown): unknown {
  if ((i >= n)) {
    return [db, cm, sm, lm, tm];
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const d = xaAirR4OneDst(ins);
    if ((d === null)) {
      return xaAirR4ssScanInst(fn, vt, iv, al_wrap((i + 1n)), n, b, db, cm, sm, lm, tm);
    } else {
      const db1 = mapPut(db, d, b);
      const cm1 = (
        ((!(al_equal(xaAirR4ssNegCmpOp(op), ""))) &&
          (xaListLen(as) === 2n) &&
          al_truthy(xaAirR4ssIntOpP(nth(0n, as), vt)) &&
          al_truthy(xaAirR4ssIntOpP(nth(1n, as), vt)))
          ? mapPut(cm, d, [op, nth(0n, as), nth(1n, as)])
          : cm
      );
      const sm1 = (
        (al_equal(op, "l.select") && (xaListLen(as) === 3n) && (xaAirInstFacts(ins) === null))
          ? mapPut(sm, d, [nth(0n, as), nth(1n, as), nth(2n, as)])
          : sm
      );
      const lm1 = (
        (al_equal(op, "l.loadx") &&
          (xaAirInstAttrs(ins) === null) &&
          (xaListLen(as) === 5n) &&
          al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
          al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i32") &&
          al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
          al_eq(xaAirVOpTag(nth(2n, as)), sym("var")) &&
          al_eq(xaAirVOpTag(nth(3n, as)), sym("imm-i")) &&
          al_eq(xaAirVOpTag(nth(4n, as)), sym("imm-i")) &&
          al_truthy(head(xaAirR4ParamI32vecInfo(xaAirFnParams(fn), xaAirVOpArg1(nth(1n, as))))))
          ? (() => {
            const kb = xaAirR4ssOpKey(nth(1n, as));
            const ki = xaAirR4ssOpKey(nth(2n, as));
            return mapPut(lm, d, [
              b,
              xaAirVOpArg1(nth(1n, as)),
              (kb + ("|" + (ki + ("|" + (al_str(xaAirVOpArg1(nth(3n, as))) + ("|" + al_str(xaAirVOpArg1(nth(4n, as)))))))))
            ]);
          })()
          : lm
      );
      const tm1 = ((al_equal(op, "l.sext") &&
        (xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
        al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i64") &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
        al_equal(al_str(xaAirVOpType(nth(1n, as), vt)), "i32")) ? mapPut(tm, d, cons(sym("sx64"), xaAirVOpArg1(nth(1n, as)))) : ((al_equal(op, "l.trunc") &&
        (xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
        al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i32") &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
        al_equal(al_str(xaAirVOpType(nth(1n, as), vt)), "i64")) ? mapPut(tm, d, cons(sym("tr32"), xaAirVOpArg1(nth(1n, as)))) : tm));
      return xaAirR4ssScanInst(fn, vt, iv, al_wrap((i + 1n)), n, b, db1, cm1, sm1, lm1, tm1);
    }
  }
}

// local
function xaAirR4ssScanBlks(fn: unknown, vt: unknown, blocks: readonly unknown[], b: bigint, nb: bigint, db: unknown, cm: unknown, sm: unknown, lm: unknown, tm: unknown): unknown {
  if ((b >= nb)) {
    return [db, cm, sm, lm, tm];
  } else {
    const iv = xaAirBlkInsts(al_vec_ref(blocks, b));
    const r = xaAirR4ssScanInst(fn, vt, iv, 0n, al_len(iv), b, db, cm, sm, lm, tm);
    return xaAirR4ssScanBlks(fn, vt, blocks, al_wrap((b + 1n)), nb, nth(0n, r), nth(1n, r), nth(2n, r), nth(3n, r), nth(4n, r));
  }
}

// local
function xaAirR4ssBlkWritesP(iv: readonly unknown[], i: bigint, n: bigint): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_truthy(xaAirR4sdStoreP(al_vec_ref(iv, i)))) {
    return true;
  } else {
    return xaAirR4ssBlkWritesP(iv, al_wrap((i + 1n)), n);
  }
}

/** True when no instruction in `iv[lo .. hi - 1]` writes memory or calls. */
// local
function xaAirR4ssRangeCleanP(iv: readonly unknown[], lo: bigint, hi: bigint): unknown {
  if ((lo >= hi)) {
    return true;
  } else if (al_truthy(xaAirR4sdStoreP(al_vec_ref(iv, lo)))) {
    return null;
  } else {
    return xaAirR4ssRangeCleanP(iv, al_wrap((lo + 1n)), hi);
  }
}

/** Reverse-BFS from `preds[cur]` back to `ld-b`, ensuring zero writes/calls occur on any path `(ld-b -> ... -> cur)`. */
// local
function xaAirR4ssPathsCleanP(wl: unknown, ldB: bigint, blocks: readonly unknown[], predsM: unknown, seen: unknown, fuel: bigint): unknown {
  if ((wl === null)) {
    return true;
  } else if ((fuel <= 0n)) {
    return null;
  } else {
    const b = head(wl);
    if (((b === ldB) || seen.has(b))) {
      return xaAirR4ssPathsCleanP(tail(wl), ldB, blocks, predsM, seen, fuel);
    } else if (al_truthy(xaAirR4ssBlkWritesP(xaAirBlkInsts(al_vec_ref(blocks, b)), 0n, al_len(xaAirBlkInsts(al_vec_ref(blocks, b)))))) {
      return null;
    } else {
      const ps = (predsM.get(b) ?? null);
      if ((ps === null)) {
        return null;
      } else {
        return xaAirR4ssPathsCleanP(xaRevPrepend(ps, tail(wl)), ldB, blocks, predsM, mapPut(seen, b, true), al_wrap((fuel - 1n)));
      }
    }
  }
}

/** Resolve ONLY direct `ld` or exact identity `(l.trunc i32 (l.sext i64 ld))` back to `lm` entry. */
// local
function xaAirR4ssLdOf(v: unknown, lm: unknown, tm: unknown): unknown {
  if (lm.has(v)) {
    return (lm.get(v) ?? null);
  } else if ((tm.has(v) && al_eq(head((tm.get(v) ?? null)), sym("tr32")))) {
    const s = (tm.get(tail((tm.get(v) ?? null))) ?? null);
    if (((!(s === null)) && al_eq(head(s), sym("sx64")) && lm.has(tail(s)))) {
      return (lm.get(tail(s)) ?? null);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Walk block `b` in RPO order: fold negated-cond nested selects, CSE dominating selects, drop redundant same-val `l.storex`. */
// local
function xaAirR4ssRwInsts(iv: readonly unknown[], i: bigint, n: bigint, b: bigint, blocks: readonly unknown[], predsM: unknown, idom: unknown, nb: bigint, cm: unknown, sm: unknown, lm: unknown, tm: unknown, selDom: unknown, subM: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [(al_truthy(chg) ? xaAirListToVec(reverse(acc)) : iv), selDom, subM, chg];
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const d = xaAirR4OneDst(ins);
    if ((al_equal(op, "l.storex") &&
      (xaAirInstAttrs(ins) === null) &&
      (xaListLen(as) === 6n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i32") &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(2n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(3n, as)), sym("imm-i")) &&
      al_eq(xaAirVOpTag(nth(4n, as)), sym("imm-i")) &&
      al_eq(xaAirVOpTag(nth(5n, as)), sym("var")))) {
      const kb = xaAirR4ssOpKey(nth(1n, as));
      const ki = xaAirR4ssOpKey(nth(2n, as));
      const skey = (kb + ("|" + (ki + ("|" + (al_str(xaAirVOpArg1(nth(3n, as))) + ("|" + al_str(xaAirVOpArg1(nth(4n, as)))))))));
      const ld = xaAirR4ssLdOf(xaAirVOpArg1(nth(5n, as)), lm, tm);
      const sameP = (
        (!(ld === null))
          ? (
            al_equal(nth(2n, ld), skey)
              ? (
                al_truthy(xaAirR1DomP(nth(0n, ld), b, idom, nb))
                  ? (
                    (nth(0n, ld) === b)
                      ? xaAirR4ssRangeCleanP(iv, 0n, i)
                      : (
                        al_truthy(xaAirR4ssRangeCleanP(iv, 0n, i))
                          ? (
                            al_truthy((() => {
                              const liv = xaAirBlkInsts(al_vec_ref(blocks, nth(0n, ld)));
                              return al_bool((!(al_truthy(xaAirR4ssBlkWritesP(liv, 0n, al_len(liv))))));
                            })())
                              ? xaAirR4ssPathsCleanP((predsM.get(b) ?? null), nth(0n, ld), blocks, predsM, new Map(), 48n)
                              : null
                          )
                          : null
                      )
                  )
                  : null
              )
              : null
          )
          : null
      );
      if (al_truthy(sameP)) {
        return xaAirR4ssRwInsts(iv, al_wrap((i + 1n)), n, b, blocks, predsM, idom, nb, cm, sm, lm, tm, selDom, subM, acc, true);
      } else {
        return xaAirR4ssRwInsts(iv, al_wrap((i + 1n)), n, b, blocks, predsM, idom, nb, cm, sm, lm, tm, selDom, subM, cons(ins, acc), chg);
      }
    } else if ((al_equal(op, "l.select") &&
      (xaListLen(as) === 3n) &&
      (!(d === null)) &&
      (xaAirInstFacts(ins) === null))) {
      const c1 = nth(0n, as);
      const a1 = nth(1n, as);
      const b1 = nth(2n, as);
      const bSel = (al_eq(xaAirVOpTag(b1), sym("var")) ? (sm.get(xaAirVOpArg1(b1)) ?? null) : null);
      const c1Inf = (al_eq(xaAirVOpTag(c1), sym("var")) ? (cm.get(xaAirVOpArg1(c1)) ?? null) : null);
      const c2Inf = (
        ((!(bSel === null)) && al_eq(xaAirVOpTag(nth(0n, bSel)), sym("var")))
          ? (cm.get(xaAirVOpArg1(nth(0n, bSel))) ?? null)
          : null
      );
      const k1 = ((!(c1Inf === null)) ? xaAirR4ssCmpKey("x", nth(1n, c1Inf), nth(2n, c1Inf)) : "");
      const k2 = ((!(c2Inf === null)) ? xaAirR4ssCmpKey("x", nth(1n, c2Inf), nth(2n, c2Inf)) : "");
      const negHit = (
        al_bool((!(c1Inf === null))) &&
        (
          al_bool((!(c2Inf === null))) &&
          (
            al_bool((!(al_equal(k1, "")))) &&
            (al_equal(k1, k2) && al_equal(xaAirR4ssNegCmpOp(nth(0n, c1Inf)), nth(0n, c2Inf)))
          )
        )
      );
      const nb1 = (al_truthy(negHit) ? nth(1n, bSel) : b1);
      const ins1 = (
        al_truthy(negHit)
          ? xaAirMkInst(
            xaAirInstDsts(ins),
            "l.select",
            [c1, a1, nb1],
            null,
            xaAirInstSrc(ins),
            xaAirInstAttrs(ins)
          )
          : ins
      );
      const skey = xaAirR4ssSelKey(al_str(xaAirVDstType(head(xaAirInstDsts(ins)))), c1, a1, nb1);
      const prev = (al_equal(skey, "") ? null : (selDom.get(skey) ?? null));
      const cseHit = ((!(prev === null)) ? xaAirR1DomP(tail(prev), b, idom, nb) : null);
      if (al_truthy(cseHit)) {
        return xaAirR4ssRwInsts(iv, al_wrap((i + 1n)), n, b, blocks, predsM, idom, nb, cm, sm, lm, tm, selDom, mapPut(subM, d, [sym("var"), head(prev)]), acc, true);
      } else {
        const sd1 = ((al_equal(skey, "") || selDom.has(skey)) ? selDom : mapPut(selDom, skey, cons(d, b)));
        return xaAirR4ssRwInsts(iv, al_wrap((i + 1n)), n, b, blocks, predsM, idom, nb, cm, sm, lm, tm, sd1, subM, cons(ins1, acc), (al_truthy(chg) ? chg : negHit));
      }
    } else {
      return xaAirR4ssRwInsts(iv, al_wrap((i + 1n)), n, b, blocks, predsM, idom, nb, cm, sm, lm, tm, selDom, subM, cons(ins, acc), chg);
    }
  }
}

// local
function xaAirR4ssRpoLoop(rpo: unknown, blocks: readonly unknown[], predsM: unknown, idom: unknown, nb: bigint, cm: unknown, sm: unknown, lm: unknown, tm: unknown, selDom: unknown, subM: unknown, edits: unknown, chg: unknown): unknown {
  if ((rpo === null)) {
    return [edits, subM, chg];
  } else {
    const b = head(rpo);
    const blk = al_vec_ref(blocks, b);
    const iv = xaAirBlkInsts(blk);
    const r = xaAirR4ssRwInsts(iv, 0n, al_len(iv), b, blocks, predsM, idom, nb, cm, sm, lm, tm, selDom, subM, null, null);
    const ed1 = (
      al_truthy(nth(3n, r))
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
    return xaAirR4ssRpoLoop(tail(rpo), blocks, predsM, idom, nb, cm, sm, lm, tm, nth(1n, r), nth(2n, r), ed1, (al_truthy(chg) ? chg : nth(3n, r)));
  }
}

// local
function xaAirR4ssSubBlks(blocks: readonly unknown[], b: bigint, nb: bigint, subM: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blocks, b);
    const tm = xaAirBlkTerm(blk);
    const iv1 = xaAirR2rlSubInsts(xaAirBlkInsts(blk), subM);
    const tm1 = (
      (tm === null)
        ? null
        : xaAirMkTerm(
          xaAirTermOp(tm),
          xaAirOptSubstOps(xaAirTermArgs(tm), subM, null),
          xaAirTermSrc(tm),
          xaAirTermAttrs(tm)
        )
    );
    return xaAirR4ssSubBlks(blocks, al_wrap((b + 1n)), nb, subM, cons(xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), iv1, tm1, xaAirBlkAttrs(blk)), acc));
  }
}

export function xaAirOptR4SimpSelectStoreFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    if (((nb < 1n) || (!(al_truthy(xaAirR4NoRegP(blks, 0n, nb)))))) {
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
        const sc = xaAirR4ssScanBlks(fn, xaAirFnValtbl(fn), blks, 0n, nb, new Map(), new Map(), new Map(), new Map(), new Map());
        const rw = xaAirR4ssRpoLoop(rpo, blks, predsM, idom, nb, nth(1n, sc), nth(2n, sc), nth(3n, sc), nth(4n, sc), new Map(), new Map(), new Map(), null);
        if ((!(al_truthy(nth(2n, rw))))) {
          return fn;
        } else {
          const subM = nth(1n, rw);
          if (((al_len(subM) > 0n) && (!(al_truthy(xaAirR2uFactsCleanP(fn, blks, subM)))))) {
            return fn;
          } else {
            const b1 = xaAirR2ApplyEdits(blks, 0n, nb, nth(0n, rw), null);
            const b2 = ((al_len(subM) === 0n) ? b1 : xaAirR4ssSubBlks(b1, 0n, nb, subM, null));
            return xaAirOptLFnCore(xaAirOptRebuildFn(fn, b2));
          }
        }
      }
    }
  }
}

/** Collect all blocks in natural loop headed by `hbid` via reverse-walk from backedge preds. */
// local
function xaAirR4spLoopBlks(wl: unknown, hbid: bigint, predsM: unknown, lset: unknown): unknown {
  if ((wl === null)) {
    return lset;
  } else {
    const b = head(wl);
    if ((lset.has(b) || (b === hbid))) {
      return xaAirR4spLoopBlks(tail(wl), hbid, predsM, mapPut(lset, b, true));
    } else {
      return xaAirR4spLoopBlks(xaRevPrepend((predsM.get(b) ?? null), tail(wl)), hbid, predsM, mapPut(lset, b, true));
    }
  }
}

// local
function xaAirR4spBackedges(ps: unknown, hbid: bigint, idom: unknown, nb: bigint, acc: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else {
    const p = head(ps);
    return xaAirR4spBackedges(tail(ps), hbid, idom, nb, (al_truthy(xaAirR1DomP(hbid, p, idom, nb)) ? cons(p, acc) : acc));
  }
}

// local
function xaAirR4spPreheaders(ps: unknown, hbid: bigint, idom: unknown, nb: bigint, acc: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else {
    const p = head(ps);
    return xaAirR4spPreheaders(tail(ps), hbid, idom, nb, (al_truthy(xaAirR1DomP(hbid, p, idom, nb)) ? acc : cons(p, acc)));
  }
}

/** Verify `hbid` dominates every block in `bids`, and every pred of every `b != hbid` in `bids` stays inside `lset`. */
// local
function xaAirR4spReducibleP(bids: unknown, hbid: bigint, lset: unknown, predsM: unknown, idom: unknown, nb: bigint): unknown {
  if ((bids === null)) {
    return true;
  } else {
    const b = head(bids);
    if ((al_truthy(xaAirR1DomP(hbid, b, idom, nb)) &&
      ((b === hbid) || al_truthy(xaAirR4spAllInLset((predsM.get(b) ?? null), lset))))) {
      return xaAirR4spReducibleP(tail(bids), hbid, lset, predsM, idom, nb);
    } else {
      return null;
    }
  }
}

// local
function xaAirR4spAllInLset(ps: unknown, lset: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if (lset.has(head(ps))) {
    return xaAirR4spAllInLset(tail(ps), lset);
  } else {
    return null;
  }
}

/** Strict allowlist of pure non-memory ops allowed inside a scalar-promoted natural loop. */
// local
function xaAirR4spPureOpP(op: string): unknown {
  return (
    al_equal(op, "l.add") ||
    (
      al_equal(op, "l.sub") ||
      (
        al_equal(op, "l.mul") ||
        (
          al_equal(op, "l.and") ||
          (
            al_equal(op, "l.or") ||
            (
              al_equal(op, "l.xor") ||
              (
                al_equal(op, "l.shl") ||
                (
                  al_equal(op, "l.shr") ||
                  (
                    al_equal(op, "l.sar") ||
                    (
                      al_equal(op, "l.sext") ||
                      (
                        al_equal(op, "l.zext") ||
                        (
                          al_equal(op, "l.trunc") ||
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
                                                (al_equal(op, "l.val.bits") || (al_equal(op, "l.fix.word") || al_equal(op, "h.const")))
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
 * Extract `(list iv-name start step lim)` from a simple single-IV natural loop header `hblk` + preheader `pblk`, else nil.
 * Matches preheader `(jump H ... (i start) ...)` and header `(l.ge iv (i lim))` + `br exit body` (or `l.lt` inverted),
 * where every backedge passes `(l.add iv (i step))` for `iv` with `start >= 0, step > 0, lim > start`.
 */
// local
function xaAirR4spFindIvPos(hps: unknown, iv: unknown, k: bigint): unknown {
  if ((hps === null)) {
    return -1n;
  } else if (al_equal(xaAirVParamName(head(hps)), iv)) {
    return k;
  } else {
    return xaAirR4spFindIvPos(tail(hps), iv, al_wrap((k + 1n)));
  }
}

// local
function xaAirR4spBackedgeStep(bes: unknown, hbid: bigint, hnm: unknown, pos: bigint, iv: unknown, blocks: readonly unknown[], defM: unknown, step: unknown): unknown {
  if ((bes === null)) {
    return step;
  } else {
    const blk = al_vec_ref(blocks, head(bes));
    const tm = xaAirBlkTerm(blk);
    if (((tm === null) || (!(al_equal(al_str(xaAirTermOp(tm)), "jump"))))) {
      return -1n;
    } else {
      const bref = head(xaAirTermArgs(tm));
      const bargs = xaAirVOpArg2(bref);
      if (((!(al_equal(al_str(xaAirVOpArg1(bref)), hnm))) || (pos >= xaListLen(bargs)))) {
        return -1n;
      } else {
        const aop = nth(pos, bargs);
        const ins = (al_eq(xaAirVOpTag(aop), sym("var")) ? (defM.get(xaAirVOpArg1(aop)) ?? null) : null);
        if (((!(ins === null)) &&
          al_equal(al_str(xaAirInstOp(ins)), "l.add") &&
          (xaListLen(xaAirInstArgs(ins)) === 2n) &&
          al_eq(xaAirVOpTag(nth(0n, xaAirInstArgs(ins))), sym("var")) &&
          al_equal(xaAirVOpArg1(nth(0n, xaAirInstArgs(ins))), iv) &&
          al_eq(xaAirVOpTag(nth(1n, xaAirInstArgs(ins))), sym("imm-i")))) {
          const st = xaAirVOpArg1(nth(1n, xaAirInstArgs(ins)));
          if ((al_truthy(xaAirS3FixnumP(st)) && (st > 0n) && ((step === 0n) || (step === st)))) {
            return xaAirR4spBackedgeStep(tail(bes), hbid, hnm, pos, iv, blocks, defM, st);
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

// local
function xaAirR4spMatchIv(hblk: unknown, pblk: unknown, hbid: bigint, bes: unknown, lset: unknown, bi: unknown, blocks: readonly unknown[], defM: unknown): unknown {
  const hiv = xaAirBlkInsts(hblk);
  const htm = xaAirBlkTerm(hblk);
  const ptm = xaAirBlkTerm(pblk);
  const hps = xaAirBlkParams(hblk);
  if (((!(al_len(hiv) === 1n)) ||
    (htm === null) ||
    (!(al_equal(al_str(xaAirTermOp(htm)), "br"))) ||
    (ptm === null) ||
    (!(al_equal(al_str(xaAirTermOp(ptm)), "jump"))))) {
    return null;
  } else {
    const ci = al_vec_ref(hiv, 0n);
    const cd = xaAirR4OneDst(ci);
    const cop = al_str(xaAirInstOp(ci));
    const cas = xaAirInstArgs(ci);
    const tas = xaAirTermArgs(htm);
    const tid = (
      ((xaListLen(tas) >= 3n) && al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")))
        ? (bi.get(al_str(xaAirVOpArg1(nth(1n, tas)))) ?? null)
        : null
    );
    const fid = (
      ((xaListLen(tas) >= 3n) && al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref")))
        ? (bi.get(al_str(xaAirVOpArg1(nth(2n, tas)))) ?? null)
        : null
    );
    const polOk = (
      al_bool((!(cd === null))) &&
      (
        al_bool((!(tid === null))) &&
        (
          al_bool((!(fid === null))) &&
          (
            al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")) &&
            (
              al_equal(xaAirVOpArg1(nth(0n, tas)), cd) &&
              (
                (al_equal(cop, "l.ge") && (al_bool((!lset.has(tid))) && al_bool(lset.has(fid)))) ||
                (al_equal(cop, "l.lt") && (al_bool(lset.has(tid)) && al_bool((!lset.has(fid)))))
              )
            )
          )
        )
      )
    );
    if ((al_truthy(polOk) &&
      (xaListLen(cas) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, cas)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, cas)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, cas)))))) {
      const iv = xaAirVOpArg1(nth(0n, cas));
      const lim = xaAirVOpArg1(nth(1n, cas));
      const pos = xaAirR4spFindIvPos(hps, iv, 0n);
      const pargs = xaAirVOpArg2(head(xaAirTermArgs(ptm)));
      if (((pos < 0n) ||
        (!(al_equal(al_str(xaAirVParamType(nth(pos, hps))), "i64"))) ||
        (pos >= xaListLen(pargs)) ||
        (!(al_eq(xaAirVOpTag(nth(pos, pargs)), sym("imm-i")))) ||
        (!(al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(pos, pargs)))))))) {
        return null;
      } else {
        const start = xaAirVOpArg1(nth(pos, pargs));
        const stp = xaAirR4spBackedgeStep(bes, hbid, al_str(xaAirBlkName(hblk)), pos, iv, blocks, defM, 0n);
        if (((start >= 0n) && (stp > 0n) && (stp <= 1048576n) && (lim > start) && (lim <= 1048576n))) {
          const maxIv = al_wrap((start + al_wrap((al_div(al_wrap((al_wrap((lim - 1n)) - start)), stp) * stp))));
          return [iv, start, stp, lim, maxIv];
        } else {
          return null;
        }
      }
    } else {
      return null;
    }
  }
}

/**
 * Scan all instructions in `lset` using a fail-closed pure allowlist + exact `i32` load/store collection.
 * Marks any `(base, off)` slot in `bad-m` if any load has facts/attrs or any store stores a non-`i32` var/has attrs!
 */
// local
function xaAirR4spScanLsetInsts(iv: readonly unknown[], i: bigint, n: bigint, vt: unknown, lds: unknown, sts: unknown, badM: unknown): unknown {
  if ((i >= n)) {
    return [true, lds, sts, badM];
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    if (al_truthy(xaAirR4spPureOpP(op))) {
      return xaAirR4spScanLsetInsts(iv, al_wrap((i + 1n)), n, vt, lds, sts, badM);
    } else if ((al_equal(op, "l.loadx") || al_equal(op, "l.storex"))) {
      return xaAirR4spScanLsetInsts(iv, al_wrap((i + 1n)), n, vt, lds, sts, badM);
    } else if ((al_equal(op, "l.load") &&
      (xaListLen(as) === 3n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i32") &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(2n, as)))))) {
      const k = (xaAirVOpArg1(nth(1n, as)) + (":" + al_str(xaAirVOpArg1(nth(2n, as)))));
      const okLd = (
        al_bool((xaAirInstFacts(ins) === null)) &&
        (al_bool((xaAirInstAttrs(ins) === null)) && al_bool((!(xaAirR4OneDst(ins) === null))))
      );
      return xaAirR4spScanLsetInsts(iv, al_wrap((i + 1n)), n, vt, mapPut(lds, k, cons(xaAirVOpArg1(nth(1n, as)), xaAirVOpArg1(nth(2n, as)))), sts, (al_truthy(okLd) ? badM : mapPut(badM, k, true)));
    } else if ((al_equal(op, "l.store") &&
      (xaListLen(as) === 4n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i32") &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(2n, as)))))) {
      const k = (xaAirVOpArg1(nth(1n, as)) + (":" + al_str(xaAirVOpArg1(nth(2n, as)))));
      const vop = nth(3n, as);
      const okSt = (
        al_bool((xaAirInstAttrs(ins) === null)) &&
        (al_eq(xaAirVOpTag(vop), sym("var")) && al_equal(al_str(xaAirVOpType(vop, vt)), "i32"))
      );
      return xaAirR4spScanLsetInsts(iv, al_wrap((i + 1n)), n, vt, lds, mapPut(sts, k, cons(xaAirVOpArg1(nth(1n, as)), xaAirVOpArg1(nth(2n, as)))), (al_truthy(okSt) ? badM : mapPut(badM, k, true)));
    } else if ((al_equal(op, "l.load") || al_equal(op, "l.store"))) {
      return xaAirR4spScanLsetInsts(iv, al_wrap((i + 1n)), n, vt, lds, sts, badM);
    } else {
      return [null, lds, sts, badM];
    }
  }
}

// local
function xaAirR4spHasSwarmP(ops: unknown): unknown {
  if ((ops === null)) {
    return null;
  } else if (al_eq(xaAirVOpTag(head(ops)), sym("sw-arm"))) {
    return true;
  } else {
    return xaAirR4spHasSwarmP(tail(ops));
  }
}

// local
function xaAirR4spScanLset(bids: unknown, blocks: readonly unknown[], vt: unknown, lds: unknown, sts: unknown, badM: unknown): unknown {
  if ((bids === null)) {
    return [true, lds, sts, badM];
  } else {
    const blk = al_vec_ref(blocks, head(bids));
    const tm = xaAirBlkTerm(blk);
    const iv = xaAirBlkInsts(blk);
    if ((al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) ||
      ((!(tm === null)) && al_truthy(xaAirR4spHasSwarmP(xaAirTermArgs(tm)))))) {
      return [null, lds, sts, badM];
    } else {
      const r = xaAirR4spScanLsetInsts(iv, 0n, al_len(iv), vt, lds, sts, badM);
      if ((!(al_truthy(nth(0n, r))))) {
        return r;
      } else {
        return xaAirR4spScanLset(tail(bids), blocks, vt, nth(1n, r), nth(2n, r), nth(3n, r));
      }
    }
  }
}

/** Resolve operand `op` transitively through `sub-m` so `sub-m` never holds multi-hop chains to deleted SSA defs. */
// local
function xaAirR4ResolveSub(op: unknown, subM: unknown, fuel: bigint): unknown {
  if (((fuel <= 0n) || (!(al_eq(xaAirVOpTag(op), sym("var")))))) {
    return op;
  } else {
    const v = xaAirVOpArg1(op);
    if (subM.has(v)) {
      return xaAirR4ResolveSub((subM.get(v) ?? null), subM, al_wrap((fuel - 1n)));
    } else {
      return op;
    }
  }
}

/** Filter `rpo` to members of `lset` so loop blocks are always visited in strict RPO (dominator) order. */
// local
function xaAirR4spRpoInLset(rpo: unknown, lset: unknown, acc: unknown): unknown {
  if ((rpo === null)) {
    return reverse(acc);
  } else if (lset.has(head(rpo))) {
    return xaAirR4spRpoInLset(tail(rpo), lset, cons(head(rpo), acc));
  } else {
    return xaAirR4spRpoInLset(tail(rpo), lset, acc);
  }
}

/** True when `[lo, hi)` lies strictly inside `i32-vec` param `base`'s proven `(len-is L)` payload `[11, 11 + 4*L)`. */
// local
function xaAirR4I32vecRangeInboundsP(fn: unknown, base: unknown, lo: bigint, hi: bigint): unknown {
  const inf = xaAirR4ParamI32vecInfo(xaAirFnParams(fn), base);
  return (
    al_truthy(head(inf))
      ? (
        al_bool((tail(inf) > 0n)) &&
        (
          al_bool((lo >= 11n)) &&
          (al_bool((lo <= hi)) && al_bool((hi <= al_wrap((11n + al_wrap((4n * tail(inf))))))))
        )
      )
      : null
  );
}

/**
 * Verify `(base, K)` is provably disjoint from EVERY other memory instruction in `lset`, AND every memory instruction
 * in `lset` has zero attributes (non-volatile) and lies strictly within proven `(len-is L)` bounds (non-trapping!).
 */
// local
function xaAirR4spSlotDisjInsts(fn: unknown, iv: readonly unknown[], i: bigint, n: bigint, base: unknown, k: bigint, ivInfo: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    if ((al_equal(op, "l.load") || al_equal(op, "l.store"))) {
      if (((xaAirInstAttrs(ins) === null) &&
        (xaListLen(as) >= 3n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(2n, as)))) &&
        al_equal(xaAirVOpArg1(nth(1n, as)), base))) {
        const ty = al_str(xaAirVOpArg1(nth(0n, as)));
        const o2 = xaAirVOpArg1(nth(2n, as));
        const sz2 = (al_equal(ty, "i32") ? 4n : (al_equal(ty, "i64") ? 8n : (al_equal(ty, "f64") ? 8n : (al_equal(ty, "val") ? 8n : 0n))));
        const ib = (
          (al_equal(op, "l.load") && (o2 === 3n) && (sz2 === 8n))
            ? true
            : xaAirR4I32vecRangeInboundsP(fn, base, o2, al_wrap((o2 + sz2)))
        );
        if (((sz2 > 0n) &&
          (o2 >= 0n) &&
          (o2 <= 1048576n) &&
          al_truthy(ib) &&
          ((al_equal(ty, "i32") && (o2 === k)) || (al_wrap((o2 + sz2)) <= k) || (al_wrap((k + 4n)) <= o2)))) {
          return xaAirR4spSlotDisjInsts(fn, iv, al_wrap((i + 1n)), n, base, k, ivInfo);
        } else {
          return null;
        }
      } else {
        return null;
      }
    } else if ((al_equal(op, "l.loadx") || al_equal(op, "l.storex"))) {
      if (((xaAirInstAttrs(ins) === null) &&
        (!(ivInfo === null)) &&
        (xaListLen(as) >= 5n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
        al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i32") &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
        al_equal(xaAirVOpArg1(nth(1n, as)), base) &&
        al_eq(xaAirVOpTag(nth(2n, as)), sym("var")) &&
        al_equal(xaAirVOpArg1(nth(2n, as)), nth(0n, ivInfo)) &&
        al_eq(xaAirVOpTag(nth(3n, as)), sym("imm-i")) &&
        al_equal(xaAirVOpArg1(nth(3n, as)), 4n) &&
        al_eq(xaAirVOpTag(nth(4n, as)), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(4n, as)))))) {
        const off = xaAirVOpArg1(nth(4n, as));
        if (((off < 0n) || (off > 1048576n))) {
          return null;
        } else {
          const loB = al_wrap((off + al_wrap((4n * nth(1n, ivInfo)))));
          const hiB = al_wrap((off + al_wrap((al_wrap((4n * nth(4n, ivInfo))) + 4n))));
          if ((al_truthy(xaAirR4I32vecRangeInboundsP(fn, base, loB, hiB)) &&
            ((al_wrap((k + 4n)) <= loB) || (hiB <= k)))) {
            return xaAirR4spSlotDisjInsts(fn, iv, al_wrap((i + 1n)), n, base, k, ivInfo);
          } else {
            return null;
          }
        }
      } else {
        return null;
      }
    } else {
      return xaAirR4spSlotDisjInsts(fn, iv, al_wrap((i + 1n)), n, base, k, ivInfo);
    }
  }
}

// local
function xaAirR4spSlotDisjBlks(fn: unknown, bids: unknown, blocks: readonly unknown[], base: unknown, k: bigint, ivInfo: unknown): unknown {
  if ((bids === null)) {
    return true;
  } else {
    const iv = xaAirBlkInsts(al_vec_ref(blocks, head(bids)));
    if (al_truthy(xaAirR4spSlotDisjInsts(fn, iv, 0n, al_len(iv), base, k, ivInfo))) {
      return xaAirR4spSlotDisjBlks(fn, tail(bids), blocks, base, k, ivInfo);
    } else {
      return null;
    }
  }
}

// local
function xaAirR4spPickSlot(fn: unknown, ks: unknown, sts: unknown, badM: unknown, bids: unknown, blocks: readonly unknown[], ivInfo: unknown, hbid: bigint, hpsM: unknown, idom: unknown, nb: bigint, defBlkM: unknown): unknown {
  if ((ks === null)) {
    return null;
  } else {
    const k = head(ks);
    if (((!sts.has(k)) || badM.has(k))) {
      return xaAirR4spPickSlot(fn, tail(ks), sts, badM, bids, blocks, ivInfo, hbid, hpsM, idom, nb, defBlkM);
    } else {
      const pr = (sts.get(k) ?? null);
      const base = head(pr);
      const off = tail(pr);
      const db = (defBlkM.get(base) ?? null);
      if ((al_truthy(xaAirR4I32vecInboundsP(fn, base, off)) &&
        (!hpsM.has(base)) &&
        ((db === null) || ((!(db === hbid)) && al_truthy(xaAirR1DomP(db, hbid, idom, nb)))) &&
        al_truthy(xaAirR4spSlotDisjBlks(fn, bids, blocks, base, off, ivInfo)))) {
        return pr;
      } else {
        return xaAirR4spPickSlot(fn, tail(ks), sts, badM, bids, blocks, ivInfo, hbid, hpsM, idom, nb, defBlkM);
      }
    }
  }
}

/** Rewrite instructions of one loop block `b` promoting `(base, off)` from SSA var `cur` (transitively resolving `sub-m`!). */
// local
function xaAirR4spRwLoopInsts(iv: readonly unknown[], i: bigint, n: bigint, base: unknown, off: bigint, cur: unknown, subM: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return [xaAirListToVec(reverse(acc)), cur, subM];
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const d = xaAirR4OneDst(ins);
    if ((al_equal(op, "l.load") &&
      (!(d === null)) &&
      (xaAirInstFacts(ins) === null) &&
      (xaListLen(as) === 3n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i32") &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), base) &&
      al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(2n, as)), off))) {
      return xaAirR4spRwLoopInsts(iv, al_wrap((i + 1n)), n, base, off, cur, mapPut(subM, d, xaAirR4ResolveSub(cur, subM, 16n)), acc);
    } else if ((al_equal(op, "l.store") &&
      (xaListLen(as) === 4n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i32") &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), base) &&
      al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(2n, as)), off))) {
      const v1 = xaAirR4ResolveSub(nth(3n, as), subM, 16n);
      return xaAirR4spRwLoopInsts(iv, al_wrap((i + 1n)), n, base, off, v1, subM, acc);
    } else {
      return xaAirR4spRwLoopInsts(iv, al_wrap((i + 1n)), n, base, off, cur, subM, cons(ins, acc));
    }
  }
}

/**
 * Rewrite outgoing `blk-ref` args of a block in `lset`: append `cur` for targets inside `lset`; for EVERY exit target
 * outside `lset`, route through a guarded trampoline `(br (l.ne cur v-init) wb-do orig-exit)` so non-storing runs
 * perform ZERO memory writes while storing runs ALWAYS flush `cur` before exit (including trap/unreachable exits!).
 */
// local
function xaAirR4spRwTargs(ops: unknown, lset: unknown, blocks: readonly unknown[], bi: unknown, vt: unknown, base: unknown, off: bigint, cur: unknown, vInit: unknown, taken: unknown, vtaken: unknown, extra: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return [reverse(acc), taken, vtaken, extra];
  } else {
    const a = head(ops);
    const tg = xaAirVOpTag(a);
    if ((!(al_eq(tg, sym("blk-ref"))))) {
      return xaAirR4spRwTargs(tail(ops), lset, blocks, bi, vt, base, off, cur, vInit, taken, vtaken, extra, cons(a, acc));
    } else {
      const tnm = al_str(xaAirVOpArg1(a));
      const tid = (bi.get(tnm) ?? null);
      if (((!(tid === null)) && lset.has(tid))) {
        return xaAirR4spRwTargs(tail(ops), lset, blocks, bi, vt, base, off, cur, vInit, taken, vtaken, extra, cons([sym("blk-ref"), tnm, xaAppendFast(xaAirVOpArg2(a), [cur])], acc));
      } else {
        const k = xaListLen(extra);
        const gnm = xaAirOptLoopFreshBlk("_r4wg_", "", k, bi, taken);
        const tk1 = mapPut(taken, gnm, true);
        const wnm = xaAirOptLoopFreshBlk("_r4wb_", "", k, bi, tk1);
        const tk2 = mapPut(tk1, wnm, true);
        const cnm = xaAirOptLoopFreshBlk("_r4wc_", "", k, vt, vtaken);
        const vt1 = mapPut(vtaken, cnm, true);
        const cmpIns = xaAirMkInst([[cnm, "b1"]], "l.ne", [cur, [sym("var"), vInit]], null, null, null);
        const gBlk = xaAirMkBlk(
          -1n,
          gnm,
          null,
          xaAirListToVec([cmpIns]),
          xaAirMkTerm("br", [[sym("var"), cnm], [sym("blk-ref"), wnm, null], a], null, null),
          null
        );
        const wbIns = xaAirMkInst(
          null,
          "l.store",
          [[sym("imm-type"), "i32"], [sym("var"), base], [sym("imm-i"), off], cur],
          null,
          null,
          null
        );
        const wbBlk = xaAirMkBlk(-1n, wnm, null, xaAirListToVec([wbIns]), xaAirMkTerm("jump", [a], null, null), null);
        return xaAirR4spRwTargs(tail(ops), lset, blocks, bi, vt, base, off, cur, vInit, tk2, vt1, cons(wbBlk, cons(gBlk, extra)), cons([sym("blk-ref"), gnm, null], acc));
      }
    }
  }
}

// local
function xaAirR4spBuildPnames(bids: unknown, vt: unknown, taken: unknown, acc: unknown): unknown {
  if ((bids === null)) {
    return cons(acc, taken);
  } else {
    const b = head(bids);
    const vnm = xaAirOptLoopFreshBlk("_r4sp_", "", b, vt, taken);
    return xaAirR4spBuildPnames(tail(bids), vt, mapPut(taken, vnm, true), mapPut(acc, b, vnm));
  }
}

// local
function xaAirR4spRwAllLoop(bids: unknown, blocks: readonly unknown[], bi: unknown, vt: unknown, lset: unknown, base: unknown, off: bigint, pnmM: unknown, vInit: unknown, edits: unknown, subM: unknown, taken: unknown, vtaken: unknown, extra: unknown): unknown {
  if ((bids === null)) {
    return [edits, subM, extra];
  } else {
    const b = head(bids);
    const blk = al_vec_ref(blocks, b);
    const vnm = (pnmM.get(b) ?? null);
    const r1 = xaAirR4spRwLoopInsts(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), base, off, [sym("var"), vnm], subM, null);
    const tm = xaAirBlkTerm(blk);
    const r2 = (
      (tm === null)
        ? [null, taken, vtaken, extra]
        : xaAirR4spRwTargs(xaAirTermArgs(tm), lset, blocks, bi, vt, base, off, nth(1n, r1), vInit, taken, vtaken, extra, null)
    );
    const tm1 = (
      (tm === null)
        ? null
        : xaAirMkTerm(xaAirTermOp(tm), nth(0n, r2), xaAirTermSrc(tm), xaAirTermAttrs(tm))
    );
    const nbk = xaAirMkBlk(
      b,
      xaAirBlkName(blk),
      xaAppendFast(xaAirBlkParams(blk), [[vnm, "i32"]]),
      nth(0n, r1),
      tm1,
      xaAirBlkAttrs(blk)
    );
    return xaAirR4spRwAllLoop(tail(bids), blocks, bi, vt, lset, base, off, pnmM, vInit, mapPut(edits, b, nbk), nth(2n, r1), nth(1n, r2), nth(2n, r2), nth(3n, r2));
  }
}

// local
function xaAirR4spTryHdr(fn: unknown, blocks: readonly unknown[], hbid: bigint, nb: bigint, bi: unknown, rpo: unknown, predsM: unknown, idom: unknown, defM: unknown, defBlkM: unknown, instTgts: unknown): unknown {
  const hblk = al_vec_ref(blocks, hbid);
  const hat = xaAirBlkAttrs(hblk);
  const ps = (predsM.get(hbid) ?? null);
  if (((!(al_truthy(xaAirVHasAttrP(hat, "loop-header")))) ||
    al_truthy(xaAirVHasAttrP(hat, "handler")) ||
    instTgts.has(al_str(xaAirBlkName(hblk))) ||
    (xaListLen(ps) < 2n))) {
    return null;
  } else {
    const pres = xaAirR4spPreheaders(ps, hbid, idom, nb, null);
    const bes = xaAirR4spBackedges(ps, hbid, idom, nb, null);
    if (((!(xaListLen(pres) === 1n)) || (bes === null))) {
      return null;
    } else {
      const pre = head(pres);
      const pblk = al_vec_ref(blocks, pre);
      const ptm = xaAirBlkTerm(pblk);
      const lset = xaAirR4spLoopBlks(bes, hbid, predsM, mapPut(new Map(), hbid, true));
      const bids = xaAirR4spRpoInLset(rpo, lset, null);
      if (((ptm === null) ||
        (!(al_equal(al_str(xaAirTermOp(ptm)), "jump"))) ||
        lset.has(pre) ||
        lset.has(0n) ||
        (xaListLen(bids) > 48n) ||
        (!(al_truthy(xaAirR4spReducibleP(bids, hbid, lset, predsM, idom, nb)))))) {
        return null;
      } else {
        const ivInfo = xaAirR4spMatchIv(hblk, pblk, hbid, bes, lset, bi, blocks, defM);
        const sc = (
          (ivInfo === null)
            ? null
            : xaAirR4spScanLset(bids, blocks, xaAirFnValtbl(fn), new Map(), new Map(), new Map())
        );
        if (((sc === null) || (!(al_truthy(nth(0n, sc)))))) {
          return null;
        } else {
          const hpsM = xaAirOptLoopDset(xaAirBlkParams(hblk), new Map());
          const slot = xaAirR4spPickSlot(fn, mapKeys(nth(1n, sc)), nth(2n, sc), nth(3n, sc), bids, blocks, ivInfo, hbid, hpsM, idom, nb, defBlkM);
          if ((slot === null)) {
            return null;
          } else {
            return [hbid, pre, lset, bids, head(slot), tail(slot)];
          }
        }
      }
    }
  }
}

// local
function xaAirR4spFind(fn: unknown, blocks: readonly unknown[], b: bigint, nb: bigint, bi: unknown, rpo: unknown, predsM: unknown, idom: unknown, defM: unknown, defBlkM: unknown, instTgts: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const hit = xaAirR4spTryHdr(fn, blocks, b, nb, bi, rpo, predsM, idom, defM, defBlkM, instTgts);
    if ((!(hit === null))) {
      return hit;
    } else {
      return xaAirR4spFind(fn, blocks, al_wrap((b + 1n)), nb, bi, rpo, predsM, idom, defM, defBlkM, instTgts);
    }
  }
}

// local
function xaAirR4spDefBlks(blocks: readonly unknown[], b: bigint, nb: bigint, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    const blk = al_vec_ref(blocks, b);
    const iv = xaAirBlkInsts(blk);
    const m1 = xaAirR4spDbParams(xaAirBlkParams(blk), b, m);
    return xaAirR4spDefBlks(blocks, al_wrap((b + 1n)), nb, xaAirR4spDbInsts(iv, 0n, al_len(iv), b, m1));
  }
}

// local
function xaAirR4spDbParams(ps: unknown, b: bigint, m: unknown): unknown {
  if ((ps === null)) {
    return m;
  } else {
    return xaAirR4spDbParams(tail(ps), b, mapPut(m, xaAirVParamName(head(ps)), b));
  }
}

// local
function xaAirR4spDbInsts(iv: readonly unknown[], i: bigint, n: bigint, b: bigint, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const d = xaAirR4OneDst(al_vec_ref(iv, i));
    return xaAirR4spDbInsts(iv, al_wrap((i + 1n)), n, b, ((d === null) ? m : mapPut(m, d, b)));
  }
}

export function xaAirOptR4PromoteLoopSlotFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    if (((nb < 3n) || (!(al_truthy(xaAirR4NoRegP(blks, 0n, nb)))))) {
      return fn;
    } else {
      const bi = xaAirFnBlkidx(fn);
      const vt = xaAirFnValtbl(fn);
      const pri = xaAirOptBlksPri(blks, bi);
      const predsM = nth(0n, pri);
      const rpo = nth(1n, pri);
      const idom = nth(2n, pri);
      if ((!(xaListLen(rpo) === nb))) {
        return fn;
      } else {
        const defM = nth(0n, xaAirR1ScanBlks(blks, 0n, nb, new Map(), new Map(), new Map(), new Map()));
        const dbM = xaAirR4spDefBlks(blks, 0n, nb, new Map());
        const it = xaAirDbpInstTgtsBlks(blks, 0n, nb, new Map());
        const hit = xaAirR4spFind(fn, blks, 0n, nb, bi, rpo, predsM, idom, defM, dbM, it);
        if ((hit === null)) {
          return fn;
        } else {
          const hbid = nth(0n, hit);
          const pre = nth(1n, hit);
          const lset = nth(2n, hit);
          const bids = nth(3n, hit);
          const base = nth(4n, hit);
          const off = nth(5n, hit);
          const pnr = xaAirR4spBuildPnames(bids, vt, new Map(), new Map());
          const pnmM = head(pnr);
          const vInit = xaAirOptLoopFreshBlk("_r4si_", "", hbid, vt, tail(pnr));
          const vt0 = mapPut(tail(pnr), vInit, true);
          const r = xaAirR4spRwAllLoop(bids, blks, bi, vt, lset, base, off, pnmM, vInit, new Map(), new Map(), new Map(), vt0, null);
          const subM = nth(1n, r);
          if (((al_len(subM) > 0n) && (!(al_truthy(xaAirR2uFactsCleanP(fn, blks, subM)))))) {
            return fn;
          } else {
            const pblk = al_vec_ref(blks, pre);
            const piv = xaAirBlkInsts(pblk);
            const ptm = xaAirBlkTerm(pblk);
            const pbref = head(xaAirTermArgs(ptm));
            const ldInit = xaAirMkInst(
              [[vInit, "i32"]],
              "l.load",
              [[sym("imm-type"), "i32"], [sym("var"), base], [sym("imm-i"), off]],
              null,
              null,
              null
            );
            const piv1 = xaAirListToVec(xaAppendFast(reverse(xaAirOptGvnPrefix(piv, 0n, al_len(piv), null)), [ldInit]));
            const ptm1 = xaAirMkTerm(
              "jump",
              [
                [
                  sym("blk-ref"),
                  al_str(xaAirVOpArg1(pbref)),
                  xaAppendFast(xaAirVOpArg2(pbref), [[sym("var"), vInit]])
                ]
              ],
              xaAirTermSrc(ptm),
              xaAirTermAttrs(ptm)
            );
            const npblk = xaAirMkBlk(pre, xaAirBlkName(pblk), xaAirBlkParams(pblk), piv1, ptm1, xaAirBlkAttrs(pblk));
            const ed1 = mapPut(nth(0n, r), pre, npblk);
            const b1 = xaAirR2ApplyEdits(blks, 0n, nb, ed1, null);
            const b2 = xaAirOptLAppendBlks(b1, 0n, nb, reverse(nth(2n, r)), null);
            const b3 = ((al_len(subM) === 0n) ? b2 : xaAirR4ssSubBlks(b2, 0n, al_len(b2), subM, null));
            return xaAirOptLFnCore(xaAirOptRebuildFn(fn, b3));
          }
        }
      }
    }
  }
}

/**
 * Walk single-entry subgraph rooted at `tid`, stopping at `mid` and shared trap/unreachable blocks (rejecting any
 * `handler` or `inst-tgts` block inside `tset` so `tid` strictly dominates every exit into `mid`!).
 */
// local
function xaAirR4jpSub(wl: unknown, mid: bigint, jid: bigint, blocks: readonly unknown[], bi: unknown, instTgts: unknown, tset: unknown, exits: unknown, traps: unknown, fuel: bigint): unknown {
  if ((wl === null)) {
    return [true, tset, exits, traps];
  } else if ((fuel <= 0n)) {
    return [null, tset, exits, traps];
  } else {
    const b = head(wl);
    if ((b === mid)) {
      return xaAirR4jpSub(tail(wl), mid, jid, blocks, bi, instTgts, tset, exits, traps, fuel);
    } else if ((b === jid)) {
      return [null, tset, exits, traps];
    } else if ((tset.has(b) || traps.has(b))) {
      return xaAirR4jpSub(tail(wl), mid, jid, blocks, bi, instTgts, tset, exits, traps, fuel);
    } else {
      const blk = al_vec_ref(blocks, b);
      const tm = xaAirBlkTerm(blk);
      const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
      if ((al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) ||
        instTgts.has(al_str(xaAirBlkName(blk))))) {
        return [null, tset, exits, traps];
      } else if ((al_equal(top, "trap") || al_equal(top, "unreachable"))) {
        return xaAirR4jpSub(tail(wl), mid, jid, blocks, bi, instTgts, tset, exits, mapPut(traps, b, true), al_wrap((fuel - 1n)));
      } else if ((al_equal(top, "ret") ||
        al_equal(top, "tailcall") ||
        al_equal(top, "tailcall.ind") ||
        (tm === null) ||
        al_truthy(xaAirR4spHasSwarmP(xaAirTermArgs(tm))))) {
        return [null, tset, exits, traps];
      } else {
        const tgs = xaAirR2eqTargs(xaAirTermArgs(tm), bi, null);
        const hitsM = xaAirR4jpMemI(tgs, mid);
        return xaAirR4jpSub(xaRevPrepend(tgs, tail(wl)), mid, jid, blocks, bi, instTgts, mapPut(tset, b, true), (al_truthy(hitsM) ? mapPut(exits, b, true) : exits), traps, al_wrap((fuel - 1n)));
      }
    }
  }
}

// local
function xaAirR4jpMemI(xs: unknown, v: bigint): unknown {
  if ((xs === null)) {
    return null;
  } else if ((head(xs) === v)) {
    return true;
  } else {
    return xaAirR4jpMemI(tail(xs), v);
  }
}

// local
function xaAirR4jpPredsOk(bids: unknown, jid: bigint, tset: unknown, predsM: unknown): unknown {
  if ((bids === null)) {
    return true;
  } else if (al_truthy(xaAirR4jpPsIn((predsM.get(head(bids)) ?? null), jid, tset))) {
    return xaAirR4jpPredsOk(tail(bids), jid, tset, predsM);
  } else {
    return null;
  }
}

// local
function xaAirR4jpPsIn(ps: unknown, jid: bigint, tset: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if (((head(ps) === jid) || tset.has(head(ps)))) {
    return xaAirR4jpPsIn(tail(ps), jid, tset);
  } else {
    return null;
  }
}

// local
function xaAirR4jpUsesInP(bids: unknown, blocks: readonly unknown[], v: unknown): unknown {
  if ((bids === null)) {
    return null;
  } else {
    const blk = al_vec_ref(blocks, head(bids));
    const iv = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const u0 = xaAirR4jpIvUses(iv, 0n, al_len(iv), v);
    const u1 = (
      al_truthy(u0)
        ? true
        : ((tm === null) ? null : al_bool((xaAirR4CollectVarsOps(xaAirTermArgs(tm), new Map())).has(v)))
    );
    if (al_truthy(u1)) {
      return true;
    } else {
      return xaAirR4jpUsesInP(tail(bids), blocks, v);
    }
  }
}

// local
function xaAirR4jpIvUses(iv: readonly unknown[], i: bigint, n: bigint, v: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if ((xaAirR4InstVars(al_vec_ref(iv, i), new Map())).has(v)) {
    return true;
  } else {
    return xaAirR4jpIvUses(iv, al_wrap((i + 1n)), n, v);
  }
}

// local
function xaAirR4jpUsesDomByM(blocks: readonly unknown[], b: bigint, nb: bigint, jid: bigint, mid: bigint, tset: unknown, idom: unknown, v: unknown): unknown {
  if ((b >= nb)) {
    return true;
  } else if (((b === jid) || tset.has(b) || (!(al_truthy(xaAirR4jpUsesInP([b], blocks, v)))))) {
    return xaAirR4jpUsesDomByM(blocks, al_wrap((b + 1n)), nb, jid, mid, tset, idom, v);
  } else if (al_truthy(xaAirR1DomP(mid, b, idom, nb))) {
    return xaAirR4jpUsesDomByM(blocks, al_wrap((b + 1n)), nb, jid, mid, tset, idom, v);
  } else {
    return null;
  }
}

// local
function xaAirR4jpPickParam(fn: unknown, jps: unknown, blocks: readonly unknown[], nb: bigint, jid: bigint, mid: bigint, tset: unknown, tbids: unknown, trapBids: unknown, idom: unknown, iv: unknown): unknown {
  if ((jps === null)) {
    return null;
  } else {
    const p0 = head(jps);
    const p0nm = xaAirVParamName(p0);
    if ((al_truthy(xaAirR2uFactsCleanP(fn, blocks, mapPut(new Map(), p0nm, true))) &&
      (!(al_truthy(xaAirR4jpIvUses(iv, 0n, 1n, p0nm)))) &&
      (!(al_truthy(xaAirR4jpUsesInP(tbids, blocks, p0nm)))) &&
      (!(al_truthy(xaAirR4jpUsesInP(trapBids, blocks, p0nm)))) &&
      al_truthy(xaAirR4jpUsesOutsideP(blocks, 0n, nb, jid, tset, p0nm)) &&
      al_truthy(xaAirR4jpUsesDomByM(blocks, 0n, nb, jid, mid, tset, idom, p0nm)))) {
      return p0;
    } else {
      return xaAirR4jpPickParam(fn, tail(jps), blocks, nb, jid, mid, tset, tbids, trapBids, idom, iv);
    }
  }
}

// local
function xaAirR4jpNoParamInTset(jps: unknown, tbids: unknown, blocks: readonly unknown[]): unknown {
  if ((jps === null)) {
    return true;
  } else if (al_truthy(xaAirR4jpUsesInP(tbids, blocks, xaAirVParamName(head(jps))))) {
    return null;
  } else {
    return xaAirR4jpNoParamInTset(tail(jps), tbids, blocks);
  }
}

// local
function xaAirR4jpFind(fn: unknown, blocks: readonly unknown[], jid: bigint, nb: bigint, bi: unknown, predsM: unknown, idom: unknown, instTgts: unknown): unknown {
  if ((jid >= nb)) {
    return null;
  } else {
    const jblk = al_vec_ref(blocks, jid);
    const iv = xaAirBlkInsts(jblk);
    const tm = xaAirBlkTerm(jblk);
    const jps = xaAirBlkParams(jblk);
    const jat = xaAirBlkAttrs(jblk);
    if (((!(al_len(iv) === 1n)) ||
      (tm === null) ||
      (!(al_equal(al_str(xaAirTermOp(tm)), "br"))) ||
      (!(xaAirTermAttrs(tm) === null)) ||
      (jps === null) ||
      (xaListLen(jps) > 6n) ||
      al_truthy(xaAirVHasAttrP(jat, "handler")) ||
      al_truthy(xaAirVHasAttrP(jat, "loop-header")) ||
      instTgts.has(al_str(xaAirBlkName(jblk))))) {
      return xaAirR4jpFind(fn, blocks, al_wrap((jid + 1n)), nb, bi, predsM, idom, instTgts);
    } else {
      const ci = al_vec_ref(iv, 0n);
      const tas = xaAirTermArgs(tm);
      if ((!(al_equal(al_str(xaAirInstOp(ci)), "l.eq") &&
        (xaListLen(tas) >= 3n) &&
        al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")) &&
        al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref"))))) {
        return xaAirR4jpFind(fn, blocks, al_wrap((jid + 1n)), nb, bi, predsM, idom, instTgts);
      } else {
        const tid = (bi.get(al_str(xaAirVOpArg1(nth(1n, tas)))) ?? null);
        const mid = (bi.get(al_str(xaAirVOpArg1(nth(2n, tas)))) ?? null);
        if (((tid === null) ||
          (mid === null) ||
          (tid === 0n) ||
          (mid === 0n) ||
          (tid === jid) ||
          (mid === jid) ||
          (tid === mid) ||
          al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(blocks, tid)), "loop-header")) ||
          al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(blocks, tid)), "handler")) ||
          instTgts.has(al_str(xaAirBlkName(al_vec_ref(blocks, tid)))) ||
          al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(blocks, mid)), "loop-header")) ||
          al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(blocks, mid)), "handler")) ||
          instTgts.has(al_str(xaAirBlkName(al_vec_ref(blocks, mid)))))) {
          return xaAirR4jpFind(fn, blocks, al_wrap((jid + 1n)), nb, bi, predsM, idom, instTgts);
        } else {
          const sr = xaAirR4jpSub([tid], mid, jid, blocks, bi, instTgts, new Map(), new Map(), new Map(), 14n);
          const tset = nth(1n, sr);
          const tbids = mapKeys(tset);
          const trapBids = mapKeys(nth(3n, sr));
          const p0 = (
            (al_truthy(nth(0n, sr)) &&
              (xaListLen(tbids) > 0n) &&
              (xaListLen(tbids) <= 8n) &&
              al_equal((predsM.get(tid) ?? null), [jid]) &&
              al_truthy(xaAirR4jpPredsOk(tbids, jid, tset, predsM)) &&
              al_truthy(xaAirR4jpPredsOk([mid], jid, tset, predsM)) &&
              al_truthy(xaAirR4jpNoParamInTset(jps, tbids, blocks)))
              ? xaAirR4jpPickParam(fn, jps, blocks, nb, jid, mid, tset, tbids, trapBids, idom, iv)
              : null
          );
          if ((!(p0 === null))) {
            return [jid, tid, mid, p0, tset, nth(2n, sr)];
          } else {
            return xaAirR4jpFind(fn, blocks, al_wrap((jid + 1n)), nb, bi, predsM, idom, instTgts);
          }
        }
      }
    }
  }
}

// local
function xaAirR4jpUsesOutsideP(blocks: readonly unknown[], b: bigint, nb: bigint, jid: bigint, tset: unknown, v: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else if (((b === jid) || tset.has(b))) {
    return xaAirR4jpUsesOutsideP(blocks, al_wrap((b + 1n)), nb, jid, tset, v);
  } else if (al_truthy(xaAirR4jpUsesInP([b], blocks, v))) {
    return true;
  } else {
    return xaAirR4jpUsesOutsideP(blocks, al_wrap((b + 1n)), nb, jid, tset, v);
  }
}

// local
function xaAirR4jpAppendEdgeArg(ops: unknown, tnm: unknown, arg: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return reverse(acc);
  } else {
    const a = head(ops);
    const tg = xaAirVOpTag(a);
    if ((al_eq(tg, sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(a)), tnm))) {
      return xaAirR4jpAppendEdgeArg(tail(ops), tnm, arg, cons([sym("blk-ref"), tnm, xaAppendFast(xaAirVOpArg2(a), [arg])], acc));
    } else if ((al_eq(tg, sym("sw-arm")) &&
      al_eq(xaAirVOpTag(nth(2n, a)), sym("blk-ref")) &&
      al_equal(al_str(xaAirVOpArg1(nth(2n, a))), tnm))) {
      return xaAirR4jpAppendEdgeArg(tail(ops), tnm, arg, cons(
        [sym("sw-arm"), nth(1n, a), [sym("blk-ref"), tnm, xaAppendFast(xaAirVOpArg2(nth(2n, a)), [arg])]],
        acc
      ));
    } else {
      return xaAirR4jpAppendEdgeArg(tail(ops), tnm, arg, cons(a, acc));
    }
  }
}

/** Push `p0` from `J` into BOTH `T` (`pt`) and `M` (`pm`), so `p0` has ZERO uses outside `J`! */
// local
function xaAirR4jpApply(fn: unknown, blocks: readonly unknown[], nb: bigint, hit: unknown, seq: bigint): unknown {
  const jid = nth(0n, hit);
  const tid = nth(1n, hit);
  const mid = nth(2n, hit);
  const p0 = nth(3n, hit);
  const tset = nth(4n, hit);
  const exits = nth(5n, hit);
  const p0nm = xaAirVParamName(p0);
  const p0ty = xaAirVParamType(p0);
  const tnm = al_str(xaAirBlkName(al_vec_ref(blocks, tid)));
  const mnm = al_str(xaAirBlkName(al_vec_ref(blocks, mid)));
  const vt = xaAirFnValtbl(fn);
  const pm = xaAirOptLoopFreshBlk("_r4jpm_", "", seq, vt, new Map());
  const pt = xaAirOptLoopFreshBlk("_r4jpt_", "", seq, vt, mapPut(new Map(), pm, true));
  const subM = mapPut(new Map(), p0nm, [sym("var"), pm]);
  return xaAirOptRebuildFn(
    fn,
    xaAirR4jpRwBlks(blocks, 0n, nb, jid, tid, mid, tnm, mnm, tset, exits, p0nm, pt, pm, p0ty, subM, null)
  );
}

// local
function xaAirR4jpRwBlks(blocks: readonly unknown[], b: bigint, nb: bigint, jid: bigint, tid: bigint, mid: bigint, tnm: unknown, mnm: unknown, tset: unknown, exits: unknown, p0nm: unknown, pt: unknown, pm: unknown, p0ty: unknown, subM: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blocks, b);
    const tm = xaAirBlkTerm(blk);
    if ((b === jid)) {
      const as1 = xaAirR4jpAppendEdgeArg(xaAirTermArgs(tm), tnm, [sym("var"), p0nm], null);
      const as2 = xaAirR4jpAppendEdgeArg(as1, mnm, [sym("var"), p0nm], null);
      const tm1 = xaAirMkTerm(xaAirTermOp(tm), as2, xaAirTermSrc(tm), xaAirTermAttrs(tm));
      return xaAirR4jpRwBlks(blocks, al_wrap((b + 1n)), nb, jid, tid, mid, tnm, mnm, tset, exits, p0nm, pt, pm, p0ty, subM, cons(
        xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), xaAirBlkInsts(blk), tm1, xaAirBlkAttrs(blk)),
        acc
      ));
    } else if (((b === tid) && exits.has(b))) {
      const ps1 = xaAppendFast(xaAirBlkParams(blk), [[pt, p0ty]]);
      const tm1 = xaAirMkTerm(
        xaAirTermOp(tm),
        xaAirR4jpAppendEdgeArg(xaAirTermArgs(tm), mnm, [sym("var"), pt], null),
        xaAirTermSrc(tm),
        xaAirTermAttrs(tm)
      );
      return xaAirR4jpRwBlks(blocks, al_wrap((b + 1n)), nb, jid, tid, mid, tnm, mnm, tset, exits, p0nm, pt, pm, p0ty, subM, cons(xaAirMkBlk(b, xaAirBlkName(blk), ps1, xaAirBlkInsts(blk), tm1, xaAirBlkAttrs(blk)), acc));
    } else if ((b === tid)) {
      const ps1 = xaAppendFast(xaAirBlkParams(blk), [[pt, p0ty]]);
      return xaAirR4jpRwBlks(blocks, al_wrap((b + 1n)), nb, jid, tid, mid, tnm, mnm, tset, exits, p0nm, pt, pm, p0ty, subM, cons(xaAirMkBlk(b, xaAirBlkName(blk), ps1, xaAirBlkInsts(blk), tm, xaAirBlkAttrs(blk)), acc));
    } else if (exits.has(b)) {
      const tm1 = xaAirMkTerm(
        xaAirTermOp(tm),
        xaAirR4jpAppendEdgeArg(xaAirTermArgs(tm), mnm, [sym("var"), pt], null),
        xaAirTermSrc(tm),
        xaAirTermAttrs(tm)
      );
      return xaAirR4jpRwBlks(blocks, al_wrap((b + 1n)), nb, jid, tid, mid, tnm, mnm, tset, exits, p0nm, pt, pm, p0ty, subM, cons(
        xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), xaAirBlkInsts(blk), tm1, xaAirBlkAttrs(blk)),
        acc
      ));
    } else if (tset.has(b)) {
      return xaAirR4jpRwBlks(blocks, al_wrap((b + 1n)), nb, jid, tid, mid, tnm, mnm, tset, exits, p0nm, pt, pm, p0ty, subM, cons(blk, acc));
    } else if ((b === mid)) {
      const iv1 = xaAirR2rlSubInsts(xaAirBlkInsts(blk), subM);
      const tm1 = (
        (tm === null)
          ? null
          : xaAirMkTerm(
            xaAirTermOp(tm),
            xaAirOptSubstOps(xaAirTermArgs(tm), subM, null),
            xaAirTermSrc(tm),
            xaAirTermAttrs(tm)
          )
      );
      const ps1 = xaAppendFast(xaAirBlkParams(blk), [[pm, p0ty]]);
      return xaAirR4jpRwBlks(blocks, al_wrap((b + 1n)), nb, jid, tid, mid, tnm, mnm, tset, exits, p0nm, pt, pm, p0ty, subM, cons(xaAirMkBlk(b, xaAirBlkName(blk), ps1, iv1, tm1, xaAirBlkAttrs(blk)), acc));
    } else {
      const iv1 = xaAirR2rlSubInsts(xaAirBlkInsts(blk), subM);
      const tm1 = (
        (tm === null)
          ? null
          : xaAirMkTerm(
            xaAirTermOp(tm),
            xaAirOptSubstOps(xaAirTermArgs(tm), subM, null),
            xaAirTermSrc(tm),
            xaAirTermAttrs(tm)
          )
      );
      return xaAirR4jpRwBlks(blocks, al_wrap((b + 1n)), nb, jid, tid, mid, tnm, mnm, tset, exits, p0nm, pt, pm, p0ty, subM, cons(xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), iv1, tm1, xaAirBlkAttrs(blk)), acc));
    }
  }
}

/** Multi-param correlated `l.eq` jump-threading: supports 0..6 params on `J` (generalizing `xa-air-opt-r2-jthread-fn`). */
// local
function xaAirR4jtFacts(b: bigint, blocks: readonly unknown[], idom: unknown, predCnt: unknown, defM: unknown, instTgts: unknown, eqM: unknown, neM: unknown, fuel: bigint): unknown {
  if (((b <= 0n) || (fuel <= 0n))) {
    return cons(eqM, neM);
  } else {
    const p = (vecp(idom) ? al_vec_ref(idom, b) : (idom.get(b) ?? null));
    if (((p === null) || (p < 0n) || (p === b))) {
      return cons(eqM, neM);
    } else {
      const pblk = al_vec_ref(blocks, p);
      const ptm = xaAirBlkTerm(pblk);
      const bnm = al_str(xaAirBlkName(al_vec_ref(blocks, b)));
      const pc = (predCnt.get(b) ?? null);
      const singleP = (
        al_bool((!(pc === null))) &&
        (
          al_bool((pc === 1n)) &&
          (
            al_bool((!instTgts.has(bnm))) &&
            (al_bool((!(ptm === null))) && al_equal(al_str(xaAirTermOp(ptm)), "br"))
          )
        )
      );
      const tas = (al_truthy(singleP) ? xaAirTermArgs(ptm) : null);
      const tNm = (
        (al_truthy(singleP) &&
          (xaListLen(tas) >= 3n) &&
          al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")))
          ? al_str(xaAirVOpArg1(nth(1n, tas)))
          : ""
      );
      const fNm = (
        (al_truthy(singleP) &&
          (xaListLen(tas) >= 3n) &&
          al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref")))
          ? al_str(xaAirVOpArg1(nth(2n, tas)))
          : ""
      );
      const isT = (al_truthy(singleP) ? (al_equal(tNm, bnm) && al_bool((!(al_equal(fNm, bnm))))) : null);
      const isF = (al_truthy(singleP) ? (al_equal(fNm, bnm) && al_bool((!(al_equal(tNm, bnm))))) : null);
      const ci = (
        ((al_truthy(isT) || al_truthy(isF)) && al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")))
          ? (defM.get(xaAirVOpArg1(nth(0n, tas))) ?? null)
          : null
      );
      const cop = ((ci === null) ? "" : al_str(xaAirInstOp(ci)));
      const cas = ((ci === null) ? null : xaAirInstArgs(ci));
      const ceq = (
        (al_equal(cop, "l.eq") || al_equal(cop, "l.ne"))
          ? (
            (xaListLen(cas) === 2n)
              ? (
                al_eq(xaAirVOpTag(nth(0n, cas)), sym("var"))
                  ? (
                    al_eq(xaAirVOpTag(nth(1n, cas)), sym("imm-i"))
                      ? xaAirS3FixnumP(xaAirVOpArg1(nth(1n, cas)))
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      );
      const vn = (al_truthy(ceq) ? xaAirVOpArg1(nth(0n, cas)) : null);
      const kv = (al_truthy(ceq) ? xaAirVOpArg1(nth(1n, cas)) : 0n);
      const holdsEq = (
        al_truthy(ceq)
          ? al_or(
            (al_truthy(isT) ? al_equal(cop, "l.eq") : null),
            () => (al_truthy(isF) ? al_equal(cop, "l.ne") : null)
          )
          : null
      );
      const holdsNe = (
        al_truthy(ceq)
          ? al_or(
            (al_truthy(isF) ? al_equal(cop, "l.eq") : null),
            () => (al_truthy(isT) ? al_equal(cop, "l.ne") : null)
          )
          : null
      );
      const em1 = ((al_truthy(holdsEq) && (!eqM.has(vn))) ? mapPut(eqM, vn, kv) : eqM);
      const nm1 = (al_truthy(holdsNe) ? mapPut(neM, (vn + (":" + numberToString(kv))), true) : neM);
      return xaAirR4jtFacts(p, blocks, idom, predCnt, defM, instTgts, em1, nm1, al_wrap((fuel - 1n)));
    }
  }
}

// local
function xaAirR4jtPnames(ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else {
    return xaAirR4jtPnames(tail(ps), mapPut(acc, xaAirVParamName(head(ps)), true));
  }
}

// local
function xaAirR4jtNoEsc(blocks: readonly unknown[], b: bigint, nb: bigint, jid: bigint, dset: unknown): unknown {
  if ((b >= nb)) {
    return true;
  } else if ((b === jid)) {
    return xaAirR4jtNoEsc(blocks, al_wrap((b + 1n)), nb, jid, dset);
  } else {
    const blk = al_vec_ref(blocks, b);
    const iv = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const us = xaAirR4jtBlkVars(iv, 0n, al_len(iv), ((tm === null) ? new Map() : xaAirR4CollectVarsOps(xaAirTermArgs(tm), new Map())));
    if (al_truthy(xaAirR4jtOverlapP(mapKeys(dset), us))) {
      return null;
    } else {
      return xaAirR4jtNoEsc(blocks, al_wrap((b + 1n)), nb, jid, dset);
    }
  }
}

// local
function xaAirR4jtBlkVars(iv: readonly unknown[], i: bigint, n: bigint, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    return xaAirR4jtBlkVars(iv, al_wrap((i + 1n)), n, xaAirR4InstVars(al_vec_ref(iv, i), acc));
  }
}

// local
function xaAirR4jtOverlapP(ks: unknown, m: unknown): unknown {
  if ((ks === null)) {
    return null;
  } else if (m.has(head(ks))) {
    return true;
  } else {
    return xaAirR4jtOverlapP(tail(ks), m);
  }
}

// local
function xaAirR4jtMatchJoin(fn: unknown, jblk: unknown, jid: bigint, blocks: readonly unknown[], nb: bigint, instTgts: unknown): unknown {
  const iv = xaAirBlkInsts(jblk);
  const tm = xaAirBlkTerm(jblk);
  const jat = xaAirBlkAttrs(jblk);
  const jps = xaAirBlkParams(jblk);
  if (((!(al_len(iv) === 1n)) ||
    (tm === null) ||
    (!(al_equal(al_str(xaAirTermOp(tm)), "br"))) ||
    (!(xaAirTermAttrs(tm) === null)) ||
    instTgts.has(al_str(xaAirBlkName(jblk))) ||
    al_truthy(xaAirVHasAttrP(jat, "handler")) ||
    al_truthy(xaAirVHasAttrP(jat, "loop-header")) ||
    (xaListLen(jps) > 6n))) {
    return null;
  } else {
    const ci = al_vec_ref(iv, 0n);
    const cd = xaAirR4OneDst(ci);
    const cas = xaAirInstArgs(ci);
    const tas = xaAirTermArgs(tm);
    const escD = ((cd === null) ? new Map() : mapPut(xaAirR4jtPnames(jps, new Map()), cd, true));
    if (((!(cd === null)) &&
      (xaAirInstFacts(ci) === null) &&
      al_equal(al_str(xaAirInstOp(ci)), "l.eq") &&
      (xaListLen(cas) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, cas)), sym("var")) &&
      (!(escD.has(xaAirVOpArg1(nth(0n, cas))))) &&
      al_eq(xaAirVOpTag(nth(1n, cas)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, cas)))) &&
      (xaListLen(tas) >= 3n) &&
      al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, tas)), cd) &&
      al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")) &&
      al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref")) &&
      (!((xaAirR4CollectVarsOps(xaAirVOpArg2(nth(1n, tas)), new Map())).has(cd))) &&
      (!((xaAirR4CollectVarsOps(xaAirVOpArg2(nth(2n, tas)), new Map())).has(cd))) &&
      al_truthy(xaAirR4jtNoEsc(blocks, 0n, nb, jid, escD)) &&
      al_truthy(xaAirR2uFactsCleanP(fn, blocks, escD)))) {
      return [xaAirVOpArg1(nth(0n, cas)), xaAirVOpArg1(nth(1n, cas)), nth(1n, tas), nth(2n, tas), jps];
    } else {
      return null;
    }
  }
}

// local
function xaAirR4jtScan(fn: unknown, blocks: readonly unknown[], b: bigint, nb: bigint, bi: unknown, idom: unknown, predCnt: unknown, defM: unknown, instTgts: unknown, acc: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return cons((al_truthy(chg) ? xaAirListToVec(reverse(acc)) : blocks), chg);
  } else {
    const blk = al_vec_ref(blocks, b);
    const tm = xaAirBlkTerm(blk);
    if (((tm === null) ||
      (!(al_equal(al_str(xaAirTermOp(tm)), "jump"))) ||
      (!(xaAirTermAttrs(tm) === null)))) {
      return xaAirR4jtScan(fn, blocks, al_wrap((b + 1n)), nb, bi, idom, predCnt, defM, instTgts, cons(blk, acc), chg);
    } else {
      const bref = head(xaAirTermArgs(tm));
      const jid = (bi.get(al_str(xaAirVOpArg1(bref))) ?? null);
      const mj = (
        ((!(jid === null)) && (!(jid === b)))
          ? xaAirR4jtMatchJoin(fn, al_vec_ref(blocks, jid), jid, blocks, nb, instTgts)
          : null
      );
      if ((mj === null)) {
        return xaAirR4jtScan(fn, blocks, al_wrap((b + 1n)), nb, bi, idom, predCnt, defM, instTgts, cons(blk, acc), chg);
      } else {
        const fs = xaAirR4jtFacts(b, blocks, idom, predCnt, defM, instTgts, new Map(), new Map(), 28n);
        const eqV = (head(fs).get(nth(0n, mj)) ?? null);
        const isT = (al_bool((!(eqV === null))) && al_equal(eqV, nth(1n, mj)));
        const isF = (
          (al_bool((!(eqV === null))) && al_bool((!(al_equal(eqV, nth(1n, mj)))))) ||
          al_bool(tail(fs).has((nth(0n, mj) + (":" + numberToString(nth(1n, mj))))))
        );
        const rawRef = (al_truthy(isT) ? nth(2n, mj) : nth(3n, mj));
        const tid = (bi.get(al_str(xaAirVOpArg1(rawRef))) ?? null);
        const tOk = (
          al_bool((!(tid === null))) &&
          (
            al_bool((!instTgts.has(al_str(xaAirVOpArg1(rawRef))))) &&
            (
              al_bool((!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(blocks, tid)), "handler"))))) &&
              al_bool((!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(blocks, tid)), "loop-header")))))
            )
          )
        );
        if (((!(al_truthy(isT) || al_truthy(isF))) || (!al_truthy(tOk)))) {
          return xaAirR4jtScan(fn, blocks, al_wrap((b + 1n)), nb, bi, idom, predCnt, defM, instTgts, cons(blk, acc), chg);
        } else {
          const pmap = xaAirR2jBindParams(nth(4n, mj), xaAirVOpArg2(bref), new Map());
          const newRef = head(xaAirOptSubstOps([rawRef], pmap, null));
          const nbk = xaAirMkBlk(
            b,
            xaAirBlkName(blk),
            xaAirBlkParams(blk),
            xaAirBlkInsts(blk),
            xaAirMkTerm("jump", [newRef], xaAirTermSrc(tm), null),
            xaAirBlkAttrs(blk)
          );
          return xaAirR4jtScan(fn, blocks, al_wrap((b + 1n)), nb, bi, idom, predCnt, defM, instTgts, cons(nbk, acc), true);
        }
      }
    }
  }
}

// local
function xaAirR4jtRounds(fn: unknown, rem: bigint): unknown {
  if ((rem <= 0n)) {
    return fn;
  } else {
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    if ((nb < 4n)) {
      return fn;
    } else {
      const bi = xaAirFnBlkidx(fn);
      const pri = xaAirOptBlksPri(blks, bi);
      const rpo = nth(1n, pri);
      const idom = nth(2n, pri);
      if ((!(xaListLen(rpo) === nb))) {
        return fn;
      } else {
        const pc = xaAirOptLDpPredCounts(blks, 0n, nb, bi, new Map());
        const defM = nth(0n, xaAirR1ScanBlks(blks, 0n, nb, new Map(), new Map(), new Map(), new Map()));
        const it = xaAirDbpInstTgtsBlks(blks, 0n, nb, new Map());
        const r = xaAirR4jtScan(fn, blks, 0n, nb, bi, idom, pc, defM, it, null, null);
        if ((!al_truthy(tail(r)))) {
          return fn;
        } else {
          return xaAirR4jtRounds(xaAirOptLCfgDce(xaAirOptRebuildFn(fn, head(r))), al_wrap((rem - 1n)));
        }
      }
    }
  }
}

// local
function xaAirR4jpRounds(fn: unknown, seq: bigint, rem: bigint): unknown {
  if ((rem <= 0n)) {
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
        const it = xaAirDbpInstTgtsBlks(blks, 0n, nb, new Map());
        const hit = xaAirR4jpFind(fn, blks, 0n, nb, bi, predsM, idom, it);
        if ((hit === null)) {
          return fn;
        } else {
          const f1 = xaAirR4jpApply(fn, blks, nb, hit, seq);
          return xaAirR4jpRounds(xaAirR4jtRounds(f1, 8n), al_wrap((seq + 1n)), al_wrap((rem - 1n)));
        }
      }
    }
  }
}

/**
 * Split a 1-inst `(l.eq x K)` + `br c T F` block `J(p0)` when EVERY predecessor `P` of `J` is `(jump (J arg))`
 * with dominating `r4jt-facts` resolving `x == K` or `x != K`, `T` & `F` each have sole pred `J` with 0 params, and
 * every use of `p0` lies in a block strictly dominated by `T` or `F` (eliminates duplicate `cons`/nil tag checks!).
 */
// local
function xaAirR4sbPredsResolved(ps: unknown, v: unknown, k: bigint, jnm: unknown, blocks: readonly unknown[], idom: unknown, pc: unknown, defM: unknown, it: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return cons(true, acc);
  } else {
    const p = head(ps);
    const pblk = al_vec_ref(blocks, p);
    const ptm = xaAirBlkTerm(pblk);
    if (((ptm === null) ||
      (!(al_equal(al_str(xaAirTermOp(ptm)), "jump"))) ||
      (!(xaAirTermAttrs(ptm) === null)))) {
      return cons(null, acc);
    } else {
      const bref = head(xaAirTermArgs(ptm));
      const fs = (
        al_equal(al_str(xaAirVOpArg1(bref)), jnm)
          ? xaAirR4jtFacts(p, blocks, idom, pc, defM, it, new Map(), new Map(), 24n)
          : null
      );
      const eqV = ((fs === null) ? null : (head(fs).get(v) ?? null));
      const isT = (al_bool((!(eqV === null))) && al_equal(eqV, k));
      const isF = (
        al_bool((!(fs === null))) &&
        (
          (al_bool((!(eqV === null))) && al_bool((!(al_equal(eqV, k))))) ||
          al_bool(tail(fs).has((v + (":" + numberToString(k)))))
        )
      );
      if ((al_truthy(isT) || al_truthy(isF))) {
        return xaAirR4sbPredsResolved(tail(ps), v, k, jnm, blocks, idom, pc, defM, it, mapPut(acc, p, cons(isT, xaAirVOpArg2(bref))));
      } else {
        return cons(null, acc);
      }
    }
  }
}

// local
function xaAirR4sbUsesSplitOk(blocks: readonly unknown[], b: bigint, nb: bigint, jid: bigint, tid: bigint, fid: bigint, idom: unknown, p0nm: unknown): unknown {
  if ((b >= nb)) {
    return true;
  } else if (((b === jid) || (!(al_truthy(xaAirR4jpUsesInP([b], blocks, p0nm)))))) {
    return xaAirR4sbUsesSplitOk(blocks, al_wrap((b + 1n)), nb, jid, tid, fid, idom, p0nm);
  } else if ((al_truthy(xaAirR1DomP(tid, b, idom, nb)) || al_truthy(xaAirR1DomP(fid, b, idom, nb)))) {
    return xaAirR4sbUsesSplitOk(blocks, al_wrap((b + 1n)), nb, jid, tid, fid, idom, p0nm);
  } else {
    return null;
  }
}

// local
function xaAirR4sbPredsOk(ps: unknown, jid: bigint, tid: bigint, fid: bigint, idom: unknown, nb: bigint): unknown {
  if ((ps === null)) {
    return true;
  } else if (((head(ps) === jid) ||
    al_truthy(xaAirR1DomP(tid, head(ps), idom, nb)) ||
    al_truthy(xaAirR1DomP(fid, head(ps), idom, nb)))) {
    return null;
  } else {
    return xaAirR4sbPredsOk(tail(ps), jid, tid, fid, idom, nb);
  }
}

// local
function xaAirR4sbFind(fn: unknown, blocks: readonly unknown[], jid: bigint, nb: bigint, bi: unknown, predsM: unknown, pc: unknown, idom: unknown, defM: unknown, it: unknown): unknown {
  if ((jid >= nb)) {
    return null;
  } else {
    const jblk = al_vec_ref(blocks, jid);
    const iv = xaAirBlkInsts(jblk);
    const tm = xaAirBlkTerm(jblk);
    const jps = xaAirBlkParams(jblk);
    const jat = xaAirBlkAttrs(jblk);
    const jnm = al_str(xaAirBlkName(jblk));
    const ps = (predsM.get(jid) ?? null);
    if (((!(al_len(iv) === 1n)) ||
      (tm === null) ||
      (!(al_equal(al_str(xaAirTermOp(tm)), "br"))) ||
      (!(xaAirTermAttrs(tm) === null)) ||
      (!(xaListLen(jps) === 1n)) ||
      (ps === null) ||
      al_truthy(xaAirVHasAttrP(jat, "handler")) ||
      al_truthy(xaAirVHasAttrP(jat, "loop-header")) ||
      it.has(jnm))) {
      return xaAirR4sbFind(fn, blocks, al_wrap((jid + 1n)), nb, bi, predsM, pc, idom, defM, it);
    } else {
      const ci = al_vec_ref(iv, 0n);
      const cd = xaAirR4OneDst(ci);
      const cas = xaAirInstArgs(ci);
      const tas = xaAirTermArgs(tm);
      const p0 = head(jps);
      const p0nm = xaAirVParamName(p0);
      if ((!((!(cd === null)) &&
        (xaAirInstFacts(ci) === null) &&
        al_equal(al_str(xaAirInstOp(ci)), "l.eq") &&
        (xaListLen(cas) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, cas)), sym("var")) &&
        (!(al_equal(xaAirVOpArg1(nth(0n, cas)), p0nm))) &&
        al_eq(xaAirVOpTag(nth(1n, cas)), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, cas)))) &&
        (xaListLen(tas) >= 3n) &&
        al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")) &&
        al_equal(xaAirVOpArg1(nth(0n, tas)), cd) &&
        al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")) &&
        (xaAirVOpArg2(nth(1n, tas)) === null) &&
        al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref")) &&
        (xaAirVOpArg2(nth(2n, tas)) === null)))) {
        return xaAirR4sbFind(fn, blocks, al_wrap((jid + 1n)), nb, bi, predsM, pc, idom, defM, it);
      } else {
        const tid = (bi.get(al_str(xaAirVOpArg1(nth(1n, tas)))) ?? null);
        const fid = (bi.get(al_str(xaAirVOpArg1(nth(2n, tas)))) ?? null);
        if (((tid === null) ||
          (fid === null) ||
          (tid === fid) ||
          (tid === jid) ||
          (fid === jid) ||
          (!(al_equal((pc.get(tid) ?? null), 1n))) ||
          (!(al_equal((pc.get(fid) ?? null), 1n))) ||
          it.has(al_str(xaAirBlkName(al_vec_ref(blocks, tid)))) ||
          it.has(al_str(xaAirBlkName(al_vec_ref(blocks, fid)))) ||
          al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(blocks, tid)), "handler")) ||
          al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(blocks, fid)), "handler")) ||
          al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(blocks, tid)), "loop-header")) ||
          al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(blocks, fid)), "loop-header")) ||
          pairp(xaAirBlkParams(al_vec_ref(blocks, tid))) ||
          pairp(xaAirBlkParams(al_vec_ref(blocks, fid))) ||
          (!(al_truthy(xaAirR4sbPredsOk(ps, jid, tid, fid, idom, nb)))) ||
          (!(al_truthy(xaAirR4jtNoEsc(blocks, 0n, nb, jid, mapPut(new Map(), cd, true))))) ||
          (!(al_truthy(xaAirR2uFactsCleanP(fn, blocks, mapPut(mapPut(new Map(), p0nm, true), cd, true))))) ||
          (!(al_truthy(xaAirR4sbUsesSplitOk(blocks, 0n, nb, jid, tid, fid, idom, p0nm)))))) {
          return xaAirR4sbFind(fn, blocks, al_wrap((jid + 1n)), nb, bi, predsM, pc, idom, defM, it);
        } else {
          const pr = xaAirR4sbPredsResolved(ps, xaAirVOpArg1(nth(0n, cas)), xaAirVOpArg1(nth(1n, cas)), jnm, blocks, idom, pc, defM, it, new Map());
          if (al_truthy(head(pr))) {
            return [jid, tid, fid, p0, tail(pr)];
          } else {
            return xaAirR4sbFind(fn, blocks, al_wrap((jid + 1n)), nb, bi, predsM, pc, idom, defM, it);
          }
        }
      }
    }
  }
}

// local
function xaAirR4sbRwBlks(blocks: readonly unknown[], b: bigint, nb: bigint, tid: bigint, fid: bigint, tnm: unknown, fnm: unknown, idom: unknown, p0nm: unknown, pt: unknown, pf: unknown, p0ty: unknown, pmap: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blocks, b);
    const tm = xaAirBlkTerm(blk);
    if (pmap.has(b)) {
      const ent = (pmap.get(b) ?? null);
      const tn = (al_truthy(head(ent)) ? tnm : fnm);
      const tm1 = xaAirMkTerm("jump", [[sym("blk-ref"), tn, tail(ent)]], xaAirTermSrc(tm), null);
      return xaAirR4sbRwBlks(blocks, al_wrap((b + 1n)), nb, tid, fid, tnm, fnm, idom, p0nm, pt, pf, p0ty, pmap, cons(
        xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), xaAirBlkInsts(blk), tm1, xaAirBlkAttrs(blk)),
        acc
      ));
    } else if ((al_truthy(xaAirR1DomP(tid, b, idom, nb)) || al_truthy(xaAirR1DomP(fid, b, idom, nb)))) {
      const isT = xaAirR1DomP(tid, b, idom, nb);
      const sm = mapPut(new Map(), p0nm, [sym("var"), (al_truthy(isT) ? pt : pf)]);
      const ps1 = ((b === tid) ? [[pt, p0ty]] : ((b === fid) ? [[pf, p0ty]] : xaAirBlkParams(blk)));
      const iv1 = xaAirR2rlSubInsts(xaAirBlkInsts(blk), sm);
      const tm1 = (
        (tm === null)
          ? null
          : xaAirMkTerm(
            xaAirTermOp(tm),
            xaAirOptSubstOps(xaAirTermArgs(tm), sm, null),
            xaAirTermSrc(tm),
            xaAirTermAttrs(tm)
          )
      );
      return xaAirR4sbRwBlks(blocks, al_wrap((b + 1n)), nb, tid, fid, tnm, fnm, idom, p0nm, pt, pf, p0ty, pmap, cons(xaAirMkBlk(b, xaAirBlkName(blk), ps1, iv1, tm1, xaAirBlkAttrs(blk)), acc));
    } else {
      return xaAirR4sbRwBlks(blocks, al_wrap((b + 1n)), nb, tid, fid, tnm, fnm, idom, p0nm, pt, pf, p0ty, pmap, cons(blk, acc));
    }
  }
}

// local
function xaAirR4sbRounds(fn: unknown, seq: bigint, rem: bigint): unknown {
  if ((rem <= 0n)) {
    return fn;
  } else {
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    if ((nb < 4n)) {
      return fn;
    } else {
      const bi = xaAirFnBlkidx(fn);
      const vt = xaAirFnValtbl(fn);
      const pri = xaAirOptBlksPri(blks, bi);
      const predsM = nth(0n, pri);
      const rpo = nth(1n, pri);
      const idom = nth(2n, pri);
      if ((!(xaListLen(rpo) === nb))) {
        return fn;
      } else {
        const pc = xaAirOptLDpPredCounts(blks, 0n, nb, bi, new Map());
        const defM = nth(0n, xaAirR1ScanBlks(blks, 0n, nb, new Map(), new Map(), new Map(), new Map()));
        const it = xaAirDbpInstTgtsBlks(blks, 0n, nb, new Map());
        const hit = xaAirR4sbFind(fn, blks, 0n, nb, bi, predsM, pc, idom, defM, it);
        if ((hit === null)) {
          return fn;
        } else {
          const tid = nth(1n, hit);
          const fid = nth(2n, hit);
          const p0 = nth(3n, hit);
          const p0nm = xaAirVParamName(p0);
          const p0ty = xaAirVParamType(p0);
          const tnm = al_str(xaAirBlkName(al_vec_ref(blks, tid)));
          const fnm = al_str(xaAirBlkName(al_vec_ref(blks, fid)));
          const pt = xaAirOptLoopFreshBlk("_r4sbt_", "", seq, vt, new Map());
          const pf = xaAirOptLoopFreshBlk("_r4sbf_", "", seq, vt, mapPut(new Map(), pt, true));
          const b1 = xaAirR4sbRwBlks(blks, 0n, nb, tid, fid, tnm, fnm, idom, p0nm, pt, pf, p0ty, nth(4n, hit), null);
          return xaAirR4sbRounds(xaAirOptLCfgDce(xaAirOptRebuildFn(fn, b1)), al_wrap((seq + 1n)), al_wrap((rem - 1n)));
        }
      }
    }
  }
}

export function xaAirOptR4PushJparamFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    const f1 = xaAirR4jpRounds(fn, 0n, 32n);
    const f1b = (al_eq(f1, fn) ? fn : xaAirOptLFnCore(xaAirOptLCfgDce(xaAirR4jtRounds(f1, 8n))));
    const f2 = (al_eq(f1b, fn) ? fn : xaAirR4sbRounds(f1b, 0n, 12n));
    if (al_eq(f2, fn)) {
      return fn;
    } else {
      return xaAirOptLFnCore(xaAirOptLCfgDce(f2));
    }
  }
}

/**
 * Collect reachable subgraph from `base-id`, verifying <= 36 blocks, <= 110 insts, zero user calls,
 * no reach back to `0` or `rec-id`, no handlers, no `inst-tgts`, and matching `nrets` on every `ret`.
 */
// local
function xaAirR4mlScanBase(wl: unknown, recId: bigint, nrets: bigint, blocks: readonly unknown[], bi: unknown, instTgts: unknown, bset: unknown, icnt: bigint): unknown {
  if ((wl === null)) {
    return [true, bset];
  } else {
    const b = head(wl);
    if (((b === 0n) || (b === recId))) {
      return [null, bset];
    } else if (bset.has(b)) {
      return xaAirR4mlScanBase(tail(wl), recId, nrets, blocks, bi, instTgts, bset, icnt);
    } else if ((al_len(bset) >= 36n)) {
      return [null, bset];
    } else {
      const blk = al_vec_ref(blocks, b);
      const iv = xaAirBlkInsts(blk);
      const tm = xaAirBlkTerm(blk);
      const ic1 = al_wrap((icnt + al_len(iv)));
      const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
      if (((ic1 > 110n) ||
        al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) ||
        instTgts.has(al_str(xaAirBlkName(blk))) ||
        (!(al_truthy(xaAirR4mlInstsOk(iv, 0n, al_len(iv))))) ||
        (tm === null) ||
        al_equal(top, "tailcall") ||
        al_equal(top, "tailcall.ind") ||
        al_truthy(xaAirR4spHasSwarmP(xaAirTermArgs(tm))) ||
        (al_equal(top, "ret") && (!(xaListLen(xaAirTermArgs(tm)) === nrets))))) {
        return [null, bset];
      } else {
        const tgs = xaAirR2eqTargs(xaAirTermArgs(tm), bi, null);
        return xaAirR4mlScanBase(xaRevPrepend(tgs, tail(wl)), recId, nrets, blocks, bi, instTgts, mapPut(bset, b, true), ic1);
      }
    }
  }
}

// local
function xaAirR4mlInstsOk(iv: readonly unknown[], i: bigint, n: bigint): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const op = al_str(xaAirInstOp(al_vec_ref(iv, i)));
    if ((al_equal(op, "call") || al_equal(op, "call.u") || al_equal(op, "call.ind"))) {
      return null;
    } else {
      return xaAirR4mlInstsOk(iv, al_wrap((i + 1n)), n);
    }
  }
}

/** Match entry block `b0`: `(= (vb i64) (l.val.bits p_k))` + `(= (c b1) (l.eq vb (i K)))` + `(br c base rec)` (or vice versa). */
// local
function xaAirR4mlMatchEntry(fn: unknown, blocks: readonly unknown[], bi: unknown, instTgts: unknown): unknown {
  const b0 = al_vec_ref(blocks, 0n);
  const iv = xaAirBlkInsts(b0);
  const tm = xaAirBlkTerm(b0);
  const ps = xaAirBlkParams(b0);
  const nrets = xaListLen(xaAirFnRets(fn));
  if (((!(al_len(iv) === 2n)) ||
    (tm === null) ||
    (!(al_equal(al_str(xaAirTermOp(tm)), "br"))) ||
    (!(xaAirTermAttrs(tm) === null)) ||
    (nrets < 2n))) {
    return null;
  } else {
    const i0 = al_vec_ref(iv, 0n);
    const i1 = al_vec_ref(iv, 1n);
    const tas = xaAirTermArgs(tm);
    const d0 = xaAirR4OneDst(i0);
    const d1 = xaAirR4OneDst(i1);
    if (((!(d0 === null)) &&
      (!(d1 === null)) &&
      (xaAirInstFacts(i0) === null) &&
      (xaAirInstFacts(i1) === null) &&
      al_equal(al_str(xaAirInstOp(i0)), "l.val.bits") &&
      al_equal(al_str(xaAirInstOp(i1)), "l.eq") &&
      (xaListLen(xaAirInstArgs(i0)) === 1n) &&
      al_eq(xaAirVOpTag(head(xaAirInstArgs(i0))), sym("var")) &&
      (xaListLen(xaAirInstArgs(i1)) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, xaAirInstArgs(i1))), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, xaAirInstArgs(i1))), d0) &&
      al_eq(xaAirVOpTag(nth(1n, xaAirInstArgs(i1))), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, xaAirInstArgs(i1))))) &&
      (xaListLen(tas) >= 3n) &&
      al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, tas)), d1) &&
      al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")) &&
      (xaAirVOpArg2(nth(1n, tas)) === null) &&
      al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref")) &&
      (xaAirVOpArg2(nth(2n, tas)) === null))) {
      const pnm = xaAirVOpArg1(head(xaAirInstArgs(i0)));
      const pidx = xaAirR4spFindIvPos(ps, pnm, 0n);
      const kval = xaAirVOpArg1(nth(1n, xaAirInstArgs(i1)));
      const tid = (bi.get(al_str(xaAirVOpArg1(nth(1n, tas)))) ?? null);
      const fid = (bi.get(al_str(xaAirVOpArg1(nth(2n, tas)))) ?? null);
      if (((pidx < 0n) ||
        (tid === null) ||
        (fid === null) ||
        (tid === fid) ||
        (tid === 0n) ||
        (fid === 0n))) {
        return null;
      } else {
        const sb = xaAirR4mlScanBase([tid], fid, nrets, blocks, bi, instTgts, new Map(), 0n);
        if ((al_truthy(nth(0n, sb)) &&
          (al_len(nth(1n, sb)) > 0n) &&
          (!(al_truthy(xaAirR4jpUsesInP(mapKeys(nth(1n, sb)), blocks, d1)))))) {
          return [pidx, kval, tid, fid, nth(1n, sb), d0];
        } else {
          return null;
        }
      }
    } else {
      return null;
    }
  }
}

/**
 * Accept ONLY `nil`, `("abi" ...)`, or `("mv-exact" ...)` calling-convention attrs on self-recursive `call`
 * (fail-closed on any unwind/EH/handler/unknown call-site attribute!).
 */
// local
function xaAirR4mlCallAttrsOk(attrs: unknown): unknown {
  if ((attrs === null)) {
    return true;
  } else if ((pairp(head(attrs)) &&
    (al_equal(al_str(head(head(attrs))), "abi") || al_equal(al_str(head(head(attrs))), "mv-exact")))) {
    return xaAirR4mlCallAttrsOk(tail(attrs));
  } else {
    return null;
  }
}

/** Find a self-recursive `call` instruction in `rec-id` matching `fname` with exact arity `np`, `nrets` dsts, and no EH attrs. */
// local
function xaAirR4mlFindCall(iv: readonly unknown[], i: bigint, n: bigint, fname: unknown, np: bigint, nrets: bigint): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    if ((al_equal(op, "call") &&
      (xaListLen(xaAirInstDsts(ins)) === nrets) &&
      pairp(as) &&
      al_eq(xaAirVOpTag(head(as)), sym("imm-sym")) &&
      al_equal(al_str(xaAirVOpArg1(head(as))), fname) &&
      (xaListLen(tail(as)) === np) &&
      (xaAirInstFacts(ins) === null) &&
      al_truthy(xaAirR4mlCallAttrsOk(xaAirInstAttrs(ins))))) {
      return cons(i, ins);
    } else {
      return xaAirR4mlFindCall(iv, al_wrap((i + 1n)), n, fname, np, nrets);
    }
  }
}

/**
 * Clone all blocks in `bbids` with renamed defs/blocks, substituting entry params -> `cargs` and `d0 -> vb-nm`,
 * and rewriting every `(ret vs...)` to `(jump cont-nm vs...)`.
 */
// local
function xaAirR4mlCloneBlks(bbids: unknown, blocks: readonly unknown[], vren: unknown, bsetN: unknown, sfx: unknown, pmap: unknown, contNm: unknown, acc: unknown): unknown {
  if ((bbids === null)) {
    return reverse(acc);
  } else {
    const b = head(bbids);
    const blk = al_vec_ref(blocks, b);
    const bnm = (al_str(xaAirBlkName(blk)) + sfx);
    const ps1 = xaAirR4mlRenParams(xaAirBlkParams(blk), vren, null);
    const iv0 = xaAirR2uRenInsts(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), vren, bsetN, "", "", sfx, null);
    const iv1 = xaAirR2rlSubInsts(iv0, pmap);
    const tm = xaAirBlkTerm(blk);
    const top = al_str(xaAirTermOp(tm));
    const targs1 = xaAirOptSubstOps(xaAirR2uRenOps(xaAirTermArgs(tm), vren, bsetN, "", "", sfx, null), pmap, null);
    const tm1 = (
      al_equal(top, "ret")
        ? xaAirMkTerm("jump", [[sym("blk-ref"), contNm, targs1]], null, null)
        : xaAirMkTerm(top, targs1, xaAirTermSrc(tm), xaAirTermAttrs(tm))
    );
    return xaAirR4mlCloneBlks(tail(bbids), blocks, vren, bsetN, sfx, pmap, contNm, cons(xaAirMkBlk(-1n, bnm, ps1, iv1, tm1, xaAirR2uStripLh(xaAirBlkAttrs(blk), null)), acc));
  }
}

// local
function xaAirR4mlRenParams(ps: unknown, vren: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const p = head(ps);
    const nm = xaAirVParamName(p);
    const nnm = (vren.has(nm) ? (vren.get(nm) ?? null) : nm);
    return xaAirR4mlRenParams(tail(ps), vren, cons(((xaListLen(p) >= 3n) ? [nnm, nth(1n, p), nth(2n, p)] : [nnm, nth(1n, p)]), acc));
  }
}

// local
function xaAirR4mlMkFreshDsts(dsts: unknown, vt: unknown, taken: unknown, k: bigint, dsAcc: unknown, vsAcc: unknown): unknown {
  if ((dsts === null)) {
    return [reverse(dsAcc), reverse(vsAcc), taken];
  } else {
    const d = head(dsts);
    const ty = xaAirVDstType(d);
    const nm = xaAirOptLoopFreshBlk("_r4mr_", "", k, vt, taken);
    return xaAirR4mlMkFreshDsts(tail(dsts), vt, mapPut(taken, nm, true), al_wrap((k + 1n)), cons([nm, ty], dsAcc), cons([sym("var"), nm], vsAcc));
  }
}

export function xaAirOptR4RecMvLeafFn(fn: unknown): unknown {
  const at = xaAirFnAttrs(fn);
  if (((!al_truthy(xaAirOptLoopEnabledP(fn))) ||
    al_truthy(xaAirVHasAttrP(at, "opt-size")) ||
    al_truthy(xaAirVHasAttrP(at, "wproof-body")) ||
    al_truthy(xaAirVHasAttrP(at, "ffi-export")) ||
    (!(al_truthy(xaAirVHasAttrP(at, "closed-world")) || al_truthy(xaAirVHasAttrP(at, "mod-local")))))) {
    return fn;
  } else {
    const blocks = xaAirFnBlocks(fn);
    const nb = al_len(blocks);
    const bi = xaAirFnBlkidx(fn);
    const vt = xaAirFnValtbl(fn);
    if (((nb < 3n) || (!(al_truthy(xaAirR4NoRegP(blocks, 0n, nb)))))) {
      return fn;
    } else {
      const it = xaAirDbpInstTgtsBlks(blocks, 0n, nb, new Map());
      const spec = xaAirR4mlMatchEntry(fn, blocks, bi, it);
      if ((spec === null)) {
        return fn;
      } else {
        const pidx = nth(0n, spec);
        const kval = nth(1n, spec);
        const baseId = nth(2n, spec);
        const recId = nth(3n, spec);
        const bset = nth(4n, spec);
        const d0Nm = nth(5n, spec);
        const bbids = mapKeys(bset);
        const rblk = al_vec_ref(blocks, recId);
        const riv = xaAirBlkInsts(rblk);
        const hit = xaAirR4mlFindCall(riv, 0n, al_len(riv), al_str(xaAirFnName(fn)), xaListLen(xaAirFnParams(fn)), xaListLen(xaAirFnRets(fn)));
        if ((hit === null)) {
          return fn;
        } else {
          const idx = head(hit);
          const cins = tail(hit);
          const cargs = tail(xaAirInstArgs(cins));
          const ds = xaAirR2eqDset(bbids, blocks, new Map(), new Map());
          const dset = head(ds);
          const bsetN = tail(ds);
          const pmap0 = xaAirR2jBindParams(xaAirBlkParams(al_vec_ref(blocks, 0n)), cargs, new Map());
          if (((!(al_truthy(xaAirR2uFactsCleanP(fn, blocks, dset)))) ||
            (!(al_truthy(xaAirR2uFactsCleanP(fn, blocks, pmap0)))))) {
            return fn;
          } else {
            const sfx = xaAirR2PickSfx("_r4ml", mapKeys(dset), mapKeys(bsetN), vt, bi, 0n);
            const vren = xaAirR2uBuildVren(mapKeys(dset), sfx, new Map());
            const vbNm = xaAirOptLoopFreshBlk("_r4mb_", "", 0n, vt, new Map());
            const cmpNm = xaAirOptLoopFreshBlk("_r4mc_", "", 0n, vt, mapPut(new Map(), vbNm, true));
            const slowNm = xaAirOptLoopFreshBlk("r4ml_sl_", "", 0n, bi, new Map());
            const contNm = xaAirOptLoopFreshBlk("r4ml_ct_", "", 0n, bi, mapPut(new Map(), slowNm, true));
            const pmap = mapPut(pmap0, d0Nm, [sym("var"), vbNm]);
            const preIs = reverse(xaAirOptGvnPrefix(riv, 0n, idx, null));
            const chkIs = [
              xaAirMkInst([[vbNm, "i64"]], "l.val.bits", [nth(pidx, cargs)], null, null, null),
              xaAirMkInst([[cmpNm, "b1"]], "l.eq", [[sym("var"), vbNm], [sym("imm-i"), kval]], null, null, null)
            ];
            const nbHead = xaAirMkBlk(
              recId,
              xaAirBlkName(rblk),
              xaAirBlkParams(rblk),
              xaAirListToVec(xaAppendFast(preIs, chkIs)),
              xaAirMkTerm(
                "br",
                [
                  [sym("var"), cmpNm],
                  [sym("blk-ref"), (al_str(xaAirBlkName(al_vec_ref(blocks, baseId))) + sfx), null],
                  [sym("blk-ref"), slowNm, null]
                ],
                null,
                null
              ),
              xaAirBlkAttrs(rblk)
            );
            const postIs = xaAirR1VecSlice(riv, al_wrap((idx + 1n)), al_len(riv), null);
            const nbCont = xaAirMkBlk(
              -1n,
              contNm,
              xaAirInstDsts(cins),
              postIs,
              xaAirBlkTerm(rblk),
              xaAirR2uStripLh(xaAirBlkAttrs(rblk), null)
            );
            const fd = xaAirR4mlMkFreshDsts(xaAirInstDsts(cins), vt, mapPut(mapPut(new Map(), vbNm, true), cmpNm, true), 0n, null, null);
            const cins2 = xaAirMkInst(
              nth(0n, fd),
              xaAirInstOp(cins),
              xaAirInstArgs(cins),
              null,
              xaAirInstSrc(cins),
              xaAirInstAttrs(cins)
            );
            const nbSlow = xaAirMkBlk(
              -1n,
              slowNm,
              null,
              xaAirListToVec([cins2]),
              xaAirMkTerm("jump", [[sym("blk-ref"), contNm, nth(1n, fd)]], null, null),
              null
            );
            const clones = xaAirR4mlCloneBlks(bbids, blocks, vren, bsetN, sfx, pmap, contNm, null);
            const b1 = xaAirR2ApplyEdits(blocks, 0n, nb, mapPut(new Map(), recId, nbHead), null);
            const b2 = xaAirOptLAppendBlks(b1, 0n, nb, xaAppendFast(clones, [nbSlow, nbCont]), null);
            return xaAirOptLFnCore(xaAirOptRebuildFn(fn, b2));
          }
        }
      }
    }
  }
}

/**
 * Classify signed range width (in bits of magnitude) ONLY for `i64` values:
 *   `sext` of `i32`/`i16`/`i8` -> 32; `add`/`sub` -> max+1; `sdiv` -> w0+1 (sound even for `INT_MIN / -1`!).
 * Any `i64` value with width `<= 58` guarantees `(x << 3) >> 3 == x` with ZERO overflow!
 */
// local
function xaAirR4s3ScanInst(vt: unknown, iv: readonly unknown[], i: bigint, n: bigint, bw: unknown, shM: unknown, asM: unknown): unknown {
  if ((i >= n)) {
    return [bw, shM, asM];
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const d = xaAirR4OneDst(ins);
    const isI64 = (al_bool((!(d === null))) && al_equal(al_str(xaAirVDstType(head(xaAirInstDsts(ins)))), "i64"));
    if ((!al_truthy(isI64))) {
      return xaAirR4s3ScanInst(vt, iv, al_wrap((i + 1n)), n, bw, shM, asM);
    } else {
      const w = ((al_equal(op, "l.sext") &&
        (xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
        al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i64") &&
        al_truthy((() => {
          const sty = al_str(xaAirVOpType(nth(1n, as), vt));
          return (al_equal(sty, "i32") || (al_equal(sty, "i16") || (al_equal(sty, "i8") || al_equal(sty, "b1"))));
        })())) ? 32n : ((al_equal(op, "l.sar") &&
        (xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as))))) ? (() => {
        const k = xaAirVOpArg1(nth(1n, as));
        const w0 = xaAirR4s3OpW(nth(0n, as), bw);
        if (((k < 0n) || (k >= 64n))) {
          return 0n;
        } else if ((k >= 32n)) {
          return 32n;
        } else if (((w0 > 0n) && (k > 0n))) {
          if ((w0 > k)) {
            return al_wrap((w0 - k));
          } else {
            return 1n;
          }
        } else if ((k >= 6n)) {
          return al_wrap((64n - k));
        } else {
          return 0n;
        }
      })() : ((al_equal(op, "l.shl") &&
        (xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as))))) ? (() => {
        const k = xaAirVOpArg1(nth(1n, as));
        const w0 = xaAirR4s3OpW(nth(0n, as), bw);
        if (((w0 > 0n) && (k >= 0n) && (k < 64n) && (al_wrap((w0 + k)) <= 58n))) {
          return al_wrap((w0 + k));
        } else {
          return 0n;
        }
      })() : (((al_equal(op, "l.add") || al_equal(op, "l.sub")) && (xaListLen(as) === 2n)) ? (() => {
        const w0 = xaAirR4s3OpW(nth(0n, as), bw);
        const w1 = xaAirR4s3OpW(nth(1n, as), bw);
        const mx = ((w0 > w1) ? w0 : w1);
        if (((w0 > 0n) && (w1 > 0n) && (mx < 56n))) {
          return al_wrap((mx + 1n));
        } else {
          return 0n;
        }
      })() : ((al_equal(op, "l.sdiv") && (xaListLen(as) === 2n)) ? (() => {
        const w0 = xaAirR4s3OpW(nth(0n, as), bw);
        if (((w0 > 0n) && (w0 <= 55n))) {
          return al_wrap((w0 + 1n));
        } else {
          return 0n;
        }
      })() : 0n)))));
      const bw1 = ((w > 0n) ? mapPut(bw, d, w) : bw);
      const sh1 = (
        (al_equal(op, "l.shl") &&
          (xaListLen(as) === 2n) &&
          al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
          al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
          al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))))
          ? mapPut(shM, d, cons(xaAirVOpArg1(nth(0n, as)), xaAirVOpArg1(nth(1n, as))))
          : shM
      );
      const as1 = (
        ((al_equal(op, "l.add") || al_equal(op, "l.sub")) && (xaListLen(as) === 2n))
          ? mapPut(asM, d, [op, nth(0n, as), nth(1n, as)])
          : asM
      );
      return xaAirR4s3ScanInst(vt, iv, al_wrap((i + 1n)), n, bw1, sh1, as1);
    }
  }
}

// local
function xaAirR4s3OpW(op: unknown, bw: unknown): unknown {
  const tg = xaAirVOpTag(op);
  if (al_eq(tg, sym("var"))) {
    const w = (bw.get(xaAirVOpArg1(op)) ?? null);
    if ((w === null)) {
      return 0n;
    } else {
      return w;
    }
  } else if (al_eq(tg, sym("imm-i"))) {
    const v = xaAirVOpArg1(op);
    if ((al_truthy(xaAirS3FixnumP(v)) && (v >= -2147483648n) && (v <= 2147483647n))) {
      return 32n;
    } else {
      return 0n;
    }
  } else {
    return 0n;
  }
}

// local
function xaAirR4s3PropEdge(ps: unknown, args: unknown, bw: unknown, pm: unknown): unknown {
  if (((ps === null) || (args === null))) {
    return pm;
  } else {
    const nm = xaAirVParamName(head(ps));
    const w = xaAirR4s3OpW(head(args), bw);
    const old = (pm.get(nm) ?? null);
    const nw = ((w <= 0n) ? -1n : ((old === null) ? w : ((old < 0n) ? -1n : ((w > old) ? w : old))));
    return xaAirR4s3PropEdge(tail(ps), tail(args), bw, mapPut(pm, nm, nw));
  }
}

// local
function xaAirR4s3PropOps(ops: unknown, blocks: readonly unknown[], bi: unknown, bw: unknown, pm: unknown): unknown {
  if ((ops === null)) {
    return pm;
  } else {
    const a = head(ops);
    const tg = xaAirVOpTag(a);
    if (al_eq(tg, sym("blk-ref"))) {
      const tid = (bi.get(al_str(xaAirVOpArg1(a))) ?? null);
      return xaAirR4s3PropOps(tail(ops), blocks, bi, bw, (
        (tid === null)
          ? pm
          : xaAirR4s3PropEdge(xaAirBlkParams(al_vec_ref(blocks, tid)), xaAirVOpArg2(a), bw, pm)
      ));
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirR4s3PropOps(cons(nth(2n, a), tail(ops)), blocks, bi, bw, pm);
    } else {
      return xaAirR4s3PropOps(tail(ops), blocks, bi, bw, pm);
    }
  }
}

// local
function xaAirR4s3AllPredsSeen(ps: unknown, seen: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if (seen.has(head(ps))) {
    return xaAirR4s3AllPredsSeen(tail(ps), seen);
  } else {
    return null;
  }
}

// local
function xaAirR4s3MergeBlkPs(ps: unknown, pm: unknown, bw: unknown): unknown {
  if ((ps === null)) {
    return bw;
  } else {
    const k = xaAirVParamName(head(ps));
    const ty = al_str(xaAirVParamType(head(ps)));
    const w = (pm.get(k) ?? null);
    return xaAirR4s3MergeBlkPs(tail(ps), pm, ((al_equal(ty, "i64") && (!(w === null)) && (w > 0n)) ? mapPut(bw, k, w) : bw));
  }
}

// local
function xaAirR4s3ScanRpo(rpo: unknown, blocks: readonly unknown[], vt: unknown, bi: unknown, predsM: unknown, it: unknown, seen: unknown, bw: unknown, shM: unknown, asM: unknown, pm: unknown): unknown {
  if ((rpo === null)) {
    return [bw, shM, asM];
  } else {
    const bid = head(rpo);
    const blk = al_vec_ref(blocks, bid);
    const iv = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const ps = xaAirBlkParams(blk);
    const bw0 = (
      (pairp(ps) &&
        (bid > 0n) &&
        (!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")))) &&
        (!it.has(al_str(xaAirBlkName(blk)))) &&
        al_truthy(xaAirR4s3AllPredsSeen((predsM.get(bid) ?? null), seen)))
        ? xaAirR4s3MergeBlkPs(ps, pm, bw)
        : bw
    );
    const r = xaAirR4s3ScanInst(vt, iv, 0n, al_len(iv), bw0, shM, asM);
    const pm1 = ((tm === null) ? pm : xaAirR4s3PropOps(xaAirTermArgs(tm), blocks, bi, nth(0n, r), pm));
    return xaAirR4s3ScanRpo(tail(rpo), blocks, vt, bi, predsM, it, mapPut(seen, bid, true), nth(0n, r), nth(1n, r), nth(2n, r), pm1);
  }
}

/** Rewrite exact `i64` `(l.sar x (i 3))` in one block using proven range widths `bw`, `sh-m`, `as-m`. */
// local
function xaAirR4s3RwInsts(iv: readonly unknown[], i: bigint, n: bigint, bw: unknown, shM: unknown, asM: unknown, vt: unknown, taken: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [(al_truthy(chg) ? xaAirListToVec(reverse(acc)) : iv), taken, chg];
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const d = xaAirR4OneDst(ins);
    if ((!(al_equal(op, "l.sar") &&
      (!(d === null)) &&
      (xaAirInstFacts(ins) === null) &&
      al_equal(al_str(xaAirVDstType(head(xaAirInstDsts(ins)))), "i64") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), 3n)))) {
      return xaAirR4s3RwInsts(iv, al_wrap((i + 1n)), n, bw, shM, asM, vt, taken, cons(ins, acc), chg);
    } else {
      const x = xaAirVOpArg1(nth(0n, as));
      const sh = (shM.get(x) ?? null);
      const a3 = (asM.get(x) ?? null);
      if (((!(sh === null)) &&
        (tail(sh) === 3n) &&
        al_truthy((() => {
          const wy = (bw.get(head(sh)) ?? null);
          return (al_bool((!(wy === null))) && al_bool((wy <= 58n)));
        })()))) {
        const ni = xaAirMkInst(
          xaAirInstDsts(ins),
          "l.add",
          [[sym("var"), head(sh)], [sym("imm-i"), 0n]],
          null,
          xaAirInstSrc(ins),
          xaAirInstAttrs(ins)
        );
        return xaAirR4s3RwInsts(iv, al_wrap((i + 1n)), n, bw, shM, asM, vt, taken, cons(ni, acc), true);
      } else if (((!(a3 === null)) &&
        al_eq(xaAirVOpTag(nth(1n, a3)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(2n, a3)), sym("var")) &&
        al_truthy((() => {
          const s0 = (shM.get(xaAirVOpArg1(nth(1n, a3))) ?? null);
          const s1 = (shM.get(xaAirVOpArg1(nth(2n, a3))) ?? null);
          return (
            (!(s0 === null))
              ? (
                (!(s1 === null))
                  ? (
                    (tail(s0) === 3n)
                      ? (
                        (tail(s1) === 3n)
                          ? (() => {
                            const w0 = (bw.get(head(s0)) ?? null);
                            const w1 = (bw.get(head(s1)) ?? null);
                            return (
                              al_bool((!(w0 === null))) &&
                              (al_bool((!(w1 === null))) && (al_bool((w0 <= 57n)) && al_bool((w1 <= 57n))))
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
        })()))) {
        const s0 = (shM.get(xaAirVOpArg1(nth(1n, a3))) ?? null);
        const s1 = (shM.get(xaAirVOpArg1(nth(2n, a3))) ?? null);
        const ni = xaAirMkInst(
          xaAirInstDsts(ins),
          nth(0n, a3),
          [[sym("var"), head(s0)], [sym("var"), head(s1)]],
          null,
          xaAirInstSrc(ins),
          xaAirInstAttrs(ins)
        );
        return xaAirR4s3RwInsts(iv, al_wrap((i + 1n)), n, bw, shM, asM, vt, taken, cons(ni, acc), true);
      } else if (((!(a3 === null)) &&
        al_equal(nth(0n, a3), "l.add") &&
        al_truthy((() => {
          const p0 = nth(1n, a3);
          const p1 = nth(2n, a3);
          const vop = ((al_eq(xaAirVOpTag(p0), sym("var")) && al_eq(xaAirVOpTag(p1), sym("imm-i"))) ? p0 : ((al_eq(xaAirVOpTag(p1), sym("var")) && al_eq(xaAirVOpTag(p0), sym("imm-i"))) ? p1 : null));
          const iop = ((vop === null) ? null : (al_eq(vop, p0) ? p1 : p0));
          const sv = ((vop === null) ? null : (shM.get(xaAirVOpArg1(vop)) ?? null));
          const cv = ((iop === null) ? 1n : xaAirVOpArg1(iop));
          return (
            (!(sv === null))
              ? (
                (tail(sv) >= 4n)
                  ? (
                    (tail(sv) <= 28n)
                      ? (
                        al_truthy((() => {
                          const wy = (bw.get(head(sv)) ?? null);
                          return (al_bool((!(wy === null))) && al_bool((wy <= 32n)));
                        })())
                          ? (
                            al_truthy(xaAirS3FixnumP(cv))
                              ? (al_bool((cv >= -1073741824n)) && (al_bool((cv <= 1073741824n)) && al_bool(((cv & 7n) === 0n))))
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
        })()))) {
        const p0 = nth(1n, a3);
        const p1 = nth(2n, a3);
        const vop = (al_eq(xaAirVOpTag(p0), sym("var")) ? p0 : p1);
        const iop = (al_eq(vop, p0) ? p1 : p0);
        const sv = (shM.get(xaAirVOpArg1(vop)) ?? null);
        const cv = al_div(xaAirVOpArg1(iop), 8n);
        const tnm = xaAirOptLoopFreshBlk("_r4s3_", "", i, vt, taken);
        const ish = xaAirMkInst(
          [[tnm, "i64"]],
          "l.shl",
          [[sym("var"), head(sv)], [sym("imm-i"), al_wrap((tail(sv) - 3n))]],
          null,
          null,
          null
        );
        const iad = xaAirMkInst(
          xaAirInstDsts(ins),
          "l.add",
          [[sym("var"), tnm], [sym("imm-i"), cv]],
          null,
          xaAirInstSrc(ins),
          xaAirInstAttrs(ins)
        );
        return xaAirR4s3RwInsts(iv, al_wrap((i + 1n)), n, bw, shM, asM, vt, mapPut(taken, tnm, true), cons(iad, cons(ish, acc)), true);
      } else {
        return xaAirR4s3RwInsts(iv, al_wrap((i + 1n)), n, bw, shM, asM, vt, taken, cons(ins, acc), chg);
      }
    }
  }
}

// local
function xaAirR4s3RwBlks(blocks: readonly unknown[], b: bigint, nb: bigint, bw: unknown, shM: unknown, asM: unknown, vt: unknown, taken: unknown, acc: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return cons((al_truthy(chg) ? xaAirListToVec(reverse(acc)) : blocks), chg);
  } else {
    const blk = al_vec_ref(blocks, b);
    const iv = xaAirBlkInsts(blk);
    const r = xaAirR4s3RwInsts(iv, 0n, al_len(iv), bw, shM, asM, vt, taken, null, null);
    if (al_truthy(nth(2n, r))) {
      return xaAirR4s3RwBlks(blocks, al_wrap((b + 1n)), nb, bw, shM, asM, vt, nth(1n, r), cons(
        xaAirMkBlk(
          b,
          xaAirBlkName(blk),
          xaAirBlkParams(blk),
          nth(0n, r),
          xaAirBlkTerm(blk),
          xaAirBlkAttrs(blk)
        ),
        acc
      ), true);
    } else {
      return xaAirR4s3RwBlks(blocks, al_wrap((b + 1n)), nb, bw, shM, asM, vt, nth(1n, r), cons(blk, acc), chg);
    }
  }
}

export function xaAirOptR4I32Sar3Fn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    if (((nb < 1n) || (!(al_truthy(xaAirR4NoRegP(blks, 0n, nb)))))) {
      return fn;
    } else {
      const bi = xaAirFnBlkidx(fn);
      const vt = xaAirFnValtbl(fn);
      const pri = xaAirOptBlksPri(blks, bi);
      const predsM = nth(0n, pri);
      const rpo = nth(1n, pri);
      if ((!(xaListLen(rpo) === nb))) {
        return fn;
      } else {
        const it = xaAirDbpInstTgtsBlks(blks, 0n, nb, new Map());
        const sc = xaAirR4s3ScanRpo(rpo, blks, vt, bi, predsM, it, new Map(), new Map(), new Map(), new Map(), new Map());
        const r = xaAirR4s3RwBlks(blks, 0n, nb, nth(0n, sc), nth(1n, sc), nth(2n, sc), vt, new Map(), null, null);
        if (al_truthy(tail(r))) {
          return xaAirOptLFnCore(xaAirOptRebuildFn(fn, head(r)));
        } else {
          return fn;
        }
      }
    }
  }
}

/**
 * Scan all blocks for `p=(l.alloc 24 6152)`, `(l.store val p 8 a)`, `(l.store val p 16 b)`, `v=(l.tag p 1)`
 * plus collect use counts (`uc-m`) and store-bases (`sb-m`) to verify `p` never escapes and `v` is never mutated.
 */
// local
function xaAirR4scCountOps(ops: unknown, m: unknown): unknown {
  return xaAirR4scCountWl(ops, null, m);
}

// local
function xaAirR4scCountWl(ops: unknown, wl: unknown, m: unknown): unknown {
  if ((ops === null)) {
    if ((wl === null)) {
      return m;
    } else {
      return xaAirR4scCountWl(head(wl), tail(wl), m);
    }
  } else {
    const a = head(ops);
    const tg = xaAirVOpTag(a);
    if (al_eq(tg, sym("var"))) {
      const v = xaAirVOpArg1(a);
      const c = (m.get(v) ?? null);
      return xaAirR4scCountWl(tail(ops), wl, mapPut(m, v, ((c === null) ? 1n : al_wrap((c + 1n)))));
    } else if (al_eq(tg, sym("blk-ref"))) {
      return xaAirR4scCountWl(xaAirVOpArg2(a), cons(tail(ops), wl), m);
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirR4scCountWl([nth(2n, a)], cons(tail(ops), wl), m);
    } else {
      return xaAirR4scCountWl(tail(ops), wl, m);
    }
  }
}

/**
 * Collect `uc-m`, `cm`, `st-bases` (all store base vars), `has-impure` (any call/storex/atomic/wb/v.store),
 * `esc-v` (any var used outside `l.load val v 7/15`, `l.val.bits v`, or `ret`), and `vb-of` (`l.val.bits` dst -> src).
 */
// local
function xaAirR4scMarkAllOps(ops: unknown, wl: unknown, m: unknown): unknown {
  if ((ops === null)) {
    if ((wl === null)) {
      return m;
    } else {
      return xaAirR4scMarkAllOps(head(wl), tail(wl), m);
    }
  } else {
    const a = head(ops);
    const tg = xaAirVOpTag(a);
    if (al_eq(tg, sym("var"))) {
      return xaAirR4scMarkAllOps(tail(ops), wl, mapPut(m, xaAirVOpArg1(a), true));
    } else if (al_eq(tg, sym("blk-ref"))) {
      return xaAirR4scMarkAllOps(xaAirVOpArg2(a), cons(tail(ops), wl), m);
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirR4scMarkAllOps([nth(2n, a)], cons(tail(ops), wl), m);
    } else {
      return xaAirR4scMarkAllOps(tail(ops), wl, m);
    }
  }
}

// local
function xaAirR4scSafeVUseP(ins: unknown): unknown {
  const op = al_str(xaAirInstOp(ins));
  const as = xaAirInstArgs(ins);
  return (
    (
      al_equal(op, "l.load") &&
      (
        al_bool((xaAirInstAttrs(ins) === null)) &&
        (
          al_bool((xaListLen(as) === 3n)) &&
          (
            al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
            (
              al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "val") &&
              (
                al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
                (
                  al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i")) &&
                  (al_equal(xaAirVOpArg1(nth(2n, as)), 7n) || al_equal(xaAirVOpArg1(nth(2n, as)), 15n))
                )
              )
            )
          )
        )
      )
    ) ||
    (
      al_equal(op, "l.val.bits") &&
      (
        al_bool((xaAirInstAttrs(ins) === null)) &&
        (al_bool((xaListLen(as) === 1n)) && al_eq(xaAirVOpTag(head(as)), sym("var")))
      )
    )
  );
}

// local
function xaAirR4scSafeVbUseP(ins: unknown): unknown {
  const op = al_str(xaAirInstOp(ins));
  const as = xaAirInstArgs(ins);
  return (
    (al_equal(op, "l.and") || al_equal(op, "l.eq")) &&
    (
      al_bool((xaListLen(as) === 2n)) &&
      (
        al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
        (al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) && al_equal(xaAirVOpArg1(nth(1n, as)), 7n))
      )
    )
  );
}

/**
 * Strict fail-closed allowlist of pure non-writing AIR-L ops for R4-8 Rule 2 (`l.store` is separately constrained
 * by `all-init-stores-p` to fresh `uc[p]==3` cons initialization stores only!).
 */
// local
function xaAirR4scPureOpP(op: string): unknown {
  return (
    al_equal(op, "l.alloc") ||
    (
      al_equal(op, "l.load") ||
      (
        al_equal(op, "l.loadx") ||
        (
          al_equal(op, "l.tag") ||
          (
            al_equal(op, "l.untag") ||
            (
              al_equal(op, "l.val.bits") ||
              (
                al_equal(op, "l.fix.word") ||
                (
                  al_equal(op, "h.const") ||
                  (
                    al_equal(op, "l.select") ||
                    (
                      al_equal(op, "l.add") ||
                      (
                        al_equal(op, "l.sub") ||
                        (
                          al_equal(op, "l.mul") ||
                          (
                            al_equal(op, "l.and") ||
                            (
                              al_equal(op, "l.or") ||
                              (
                                al_equal(op, "l.xor") ||
                                (
                                  al_equal(op, "l.shl") ||
                                  (
                                    al_equal(op, "l.shr") ||
                                    (
                                      al_equal(op, "l.sar") ||
                                      (
                                        al_equal(op, "l.sext") ||
                                        (
                                          al_equal(op, "l.zext") ||
                                          (
                                            al_equal(op, "l.trunc") ||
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
                                                          (al_equal(op, "l.ule") || (al_equal(op, "l.ugt") || al_equal(op, "l.uge")))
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

// local
function xaAirR4scScanIv(iv: readonly unknown[], i: bigint, n: bigint, b: bigint, ucM: unknown, stM: unknown, impure: unknown, cm: unknown, escV: unknown, vbOf: unknown, escVb: unknown): unknown {
  if ((i >= n)) {
    return [ucM, stM, impure, cm, escV, vbOf, escVb];
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const d = xaAirR4OneDst(ins);
    const uc1 = xaAirR4scCountOps(as, ucM);
    const okInitSt = (
      al_equal(op, "l.store") &&
      (
        al_bool((xaAirInstAttrs(ins) === null)) &&
        (al_bool((xaListLen(as) === 4n)) && al_eq(xaAirVOpTag(nth(1n, as)), sym("var")))
      )
    );
    const imp1 = (
      al_truthy(impure)
        ? impure
        : al_bool((!(al_truthy(okInitSt) || al_truthy(xaAirR4scPureOpP(op)))))
    );
    const st1 = (al_truthy(okInitSt) ? mapPut(stM, xaAirVOpArg1(nth(1n, as)), true) : stM);
    const esc1 = (al_truthy(xaAirR4scSafeVUseP(ins)) ? escV : xaAirR4scMarkAllOps(as, null, escV));
    const vb1 = (
      (al_equal(op, "l.val.bits") &&
        (!(d === null)) &&
        (xaAirInstAttrs(ins) === null) &&
        (xaListLen(as) === 1n) &&
        al_eq(xaAirVOpTag(head(as)), sym("var")))
        ? mapPut(vbOf, d, xaAirVOpArg1(head(as)))
        : vbOf
    );
    const evb1 = (al_truthy(xaAirR4scSafeVbUseP(ins)) ? escVb : xaAirR4scMarkAllOps(as, null, escVb));
    const cm1 = (
      ((al_wrap((i + 4n)) <= n) &&
        al_equal(op, "l.alloc") &&
        (xaAirInstAttrs(ins) === null) &&
        (xaAirInstFacts(ins) === null) &&
        (xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-i")) &&
        al_equal(xaAirVOpArg1(nth(0n, as)), 24n) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
        al_equal(xaAirVOpArg1(nth(1n, as)), 6152n))
        ? (() => {
          const p = d;
          const s1 = al_vec_ref(iv, al_wrap((i + 1n)));
          const s2 = al_vec_ref(iv, al_wrap((i + 2n)));
          const tg = al_vec_ref(iv, al_wrap((i + 3n)));
          const a1 = xaAirInstArgs(s1);
          const a2 = xaAirInstArgs(s2);
          const at = xaAirInstArgs(tg);
          const v = xaAirR4OneDst(tg);
          if (((!(p === null)) &&
            (!(v === null)) &&
            (xaAirInstFacts(tg) === null) &&
            (xaAirInstAttrs(s1) === null) &&
            (xaAirInstAttrs(s2) === null) &&
            (xaAirInstAttrs(tg) === null) &&
            al_equal(al_str(xaAirInstOp(s1)), "l.store") &&
            (xaListLen(a1) === 4n) &&
            al_eq(xaAirVOpTag(nth(0n, a1)), sym("imm-type")) &&
            al_equal(al_str(xaAirVOpArg1(nth(0n, a1))), "val") &&
            al_eq(xaAirVOpTag(nth(1n, a1)), sym("var")) &&
            al_equal(xaAirVOpArg1(nth(1n, a1)), p) &&
            al_eq(xaAirVOpTag(nth(2n, a1)), sym("imm-i")) &&
            al_equal(xaAirVOpArg1(nth(2n, a1)), 8n) &&
            al_equal(al_str(xaAirInstOp(s2)), "l.store") &&
            (xaListLen(a2) === 4n) &&
            al_eq(xaAirVOpTag(nth(0n, a2)), sym("imm-type")) &&
            al_equal(al_str(xaAirVOpArg1(nth(0n, a2))), "val") &&
            al_eq(xaAirVOpTag(nth(1n, a2)), sym("var")) &&
            al_equal(xaAirVOpArg1(nth(1n, a2)), p) &&
            al_eq(xaAirVOpTag(nth(2n, a2)), sym("imm-i")) &&
            al_equal(xaAirVOpArg1(nth(2n, a2)), 16n) &&
            al_equal(al_str(xaAirInstOp(tg)), "l.tag") &&
            (xaListLen(at) === 2n) &&
            al_eq(xaAirVOpTag(nth(0n, at)), sym("var")) &&
            al_equal(xaAirVOpArg1(nth(0n, at)), p) &&
            al_eq(xaAirVOpTag(nth(1n, at)), sym("imm-i")) &&
            al_equal(xaAirVOpArg1(nth(1n, at)), 1n))) {
            return mapPut(cm, v, [b, p, nth(3n, a1), nth(3n, a2)]);
          } else {
            return cm;
          }
        })()
        : cm
    );
    return xaAirR4scScanIv(iv, al_wrap((i + 1n)), n, b, uc1, st1, imp1, cm1, esc1, vb1, evb1);
  }
}

// local
function xaAirR4scScanBlks(blocks: readonly unknown[], b: bigint, nb: bigint, ucM: unknown, stM: unknown, impure: unknown, cm: unknown, escV: unknown, vbOf: unknown, escVb: unknown): unknown {
  if ((b >= nb)) {
    return [ucM, stM, impure, cm, escV, vbOf, escVb];
  } else {
    const blk = al_vec_ref(blocks, b);
    const iv = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const r = xaAirR4scScanIv(iv, 0n, al_len(iv), b, ucM, stM, impure, cm, escV, vbOf, escVb);
    const uc2 = ((tm === null) ? nth(0n, r) : xaAirR4scCountOps(xaAirTermArgs(tm), nth(0n, r)));
    const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
    const imp2 = al_or(nth(2n, r), () => (al_equal(top, "tailcall") || al_equal(top, "tailcall.ind")));
    const esc2 = (
      ((tm === null) || al_equal(top, "ret"))
        ? nth(4n, r)
        : xaAirR4scMarkAllOps(xaAirTermArgs(tm), null, nth(4n, r))
    );
    const evb2 = ((tm === null) ? nth(6n, r) : xaAirR4scMarkAllOps(xaAirTermArgs(tm), null, nth(6n, r)));
    return xaAirR4scScanBlks(blocks, al_wrap((b + 1n)), nb, uc2, nth(1n, r), imp2, nth(3n, r), esc2, nth(5n, r), evb2);
  }
}

/** Propagate any escaping `l.val.bits` dst back to its source var in `esc-v`. */
// local
function xaAirR4scPropVb(ks: unknown, vbOf: unknown, escVb: unknown, escV: unknown): unknown {
  if ((ks === null)) {
    return escV;
  } else {
    const d = head(ks);
    return xaAirR4scPropVb(tail(ks), vbOf, escVb, (escVb.has(d) ? mapPut(escV, (vbOf.get(d) ?? null), true) : escV));
  }
}

// local
function xaAirR4scCmPSet(ks: unknown, cm: unknown, ucM: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const e = (cm.get(head(ks)) ?? null);
    const p = nth(1n, e);
    return xaAirR4scCmPSet(tail(ks), cm, ucM, (al_equal((ucM.get(p) ?? null), 3n) ? mapPut(acc, p, true) : acc));
  }
}

// local
function xaAirR4scAllInitStoresP(ks: unknown, cmPSet: unknown): unknown {
  if ((ks === null)) {
    return true;
  } else if (cmPSet.has(head(ks))) {
    return xaAirR4scAllInitStoresP(tail(ks), cmPSet);
  } else {
    return null;
  }
}

/**
 * Keep only provably immutable `cons` entries: `uc[p] == 3` AND either:
 *   (Rule 1) `v` never escapes (`not (has esc-v v)`), OR
 *   (Rule 2) the entire function is call-free and EVERY store initializes a fresh `uc[p]==3` cons cell!
 */
// local
function xaAirR4scFilter(ks: unknown, cm: unknown, ucM: unknown, escV: unknown, pureConsFn: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const v = head(ks);
    const e = (cm.get(v) ?? null);
    const p = nth(1n, e);
    if ((al_equal((ucM.get(p) ?? null), 3n) && (al_truthy(pureConsFn) || (!escV.has(v))))) {
      return xaAirR4scFilter(tail(ks), cm, ucM, escV, pureConsFn, mapPut(acc, v, e));
    } else {
      return xaAirR4scFilter(tail(ks), cm, ucM, escV, pureConsFn, acc);
    }
  }
}

/** Forward `l.load val v 7 -> a`, `l.load val v 15 -> b`, `l.and (l.val.bits v) 7 -> 1`, `l.eq (l.val.bits v) 7 -> false`. */
// local
function xaAirR4scFwdIv(iv: readonly unknown[], i: bigint, n: bigint, b: bigint, cm: unknown, idom: unknown, nb: bigint, bm: unknown, subM: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [(al_truthy(chg) ? xaAirListToVec(reverse(acc)) : iv), bm, subM, chg];
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const d = xaAirR4OneDst(ins);
    if ((al_equal(op, "l.val.bits") &&
      (!(d === null)) &&
      (xaAirInstAttrs(ins) === null) &&
      (xaListLen(as) === 1n) &&
      al_eq(xaAirVOpTag(head(as)), sym("var")) &&
      cm.has(xaAirVOpArg1(head(as))) &&
      al_truthy(xaAirR1DomP(nth(0n, (cm.get(xaAirVOpArg1(head(as))) ?? null)), b, idom, nb)))) {
      return xaAirR4scFwdIv(iv, al_wrap((i + 1n)), n, b, cm, idom, nb, mapPut(bm, d, xaAirVOpArg1(head(as))), subM, cons(ins, acc), chg);
    } else if ((al_equal(op, "l.load") &&
      (!(d === null)) &&
      (xaAirInstFacts(ins) === null) &&
      (xaAirInstAttrs(ins) === null) &&
      (xaListLen(as) === 3n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "val") &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      cm.has(xaAirVOpArg1(nth(1n, as))) &&
      al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i")) &&
      (al_equal(xaAirVOpArg1(nth(2n, as)), 7n) || al_equal(xaAirVOpArg1(nth(2n, as)), 15n)) &&
      al_truthy(xaAirR1DomP(nth(0n, (cm.get(xaAirVOpArg1(nth(1n, as))) ?? null)), b, idom, nb)))) {
      const e = (cm.get(xaAirVOpArg1(nth(1n, as))) ?? null);
      const rep0 = (al_equal(xaAirVOpArg1(nth(2n, as)), 7n) ? nth(2n, e) : nth(3n, e));
      const rep = xaAirR4ResolveSub(rep0, subM, 16n);
      return xaAirR4scFwdIv(iv, al_wrap((i + 1n)), n, b, cm, idom, nb, bm, mapPut(subM, d, rep), acc, true);
    } else if ((al_equal(op, "l.and") &&
      (!(d === null)) &&
      (xaAirInstFacts(ins) === null) &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      bm.has(xaAirVOpArg1(nth(0n, as))) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), 7n))) {
      const ni = xaAirMkInst(
        xaAirInstDsts(ins),
        "l.add",
        [[sym("imm-i"), 1n], [sym("imm-i"), 0n]],
        null,
        xaAirInstSrc(ins),
        xaAirInstAttrs(ins)
      );
      return xaAirR4scFwdIv(iv, al_wrap((i + 1n)), n, b, cm, idom, nb, bm, subM, cons(ni, acc), true);
    } else if ((al_equal(op, "l.eq") &&
      (!(d === null)) &&
      (xaAirInstFacts(ins) === null) &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      bm.has(xaAirVOpArg1(nth(0n, as))) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), 7n))) {
      const ni = xaAirMkInst(
        xaAirInstDsts(ins),
        "l.eq",
        [[sym("imm-i"), 1n], [sym("imm-i"), 0n]],
        null,
        xaAirInstSrc(ins),
        xaAirInstAttrs(ins)
      );
      return xaAirR4scFwdIv(iv, al_wrap((i + 1n)), n, b, cm, idom, nb, bm, subM, cons(ni, acc), true);
    } else {
      return xaAirR4scFwdIv(iv, al_wrap((i + 1n)), n, b, cm, idom, nb, bm, subM, cons(ins, acc), chg);
    }
  }
}

// local
function xaAirR4scFwdRpo(rpo: unknown, blocks: readonly unknown[], cm: unknown, idom: unknown, nb: bigint, bm: unknown, subM: unknown, edits: unknown, chg: unknown): unknown {
  if ((rpo === null)) {
    return [edits, subM, chg];
  } else {
    const b = head(rpo);
    const blk = al_vec_ref(blocks, b);
    const iv = xaAirBlkInsts(blk);
    const r = xaAirR4scFwdIv(iv, 0n, al_len(iv), b, cm, idom, nb, bm, subM, null, null);
    const ed1 = (
      al_truthy(nth(3n, r))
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
    return xaAirR4scFwdRpo(tail(rpo), blocks, cm, idom, nb, nth(1n, r), nth(2n, r), ed1, (al_truthy(chg) ? chg : nth(3n, r)));
  }
}

/**
 * Delete dead non-escaping `cons` allocation 4-tuples (`uc[v] == 0` and `uc[p] == 3`).
 * In Alien AIR-L (matching `xa_air_opt_licm.aln` & `xa_air_opt_ipa.aln`), `l.alloc` is a pure GC heap allocation whose
 * OOM aborts the process rather than raising a catchable exception, so dead non-escaping `l.alloc` tuples are pure DCE.
 */
// local
function xaAirR4scDceIv(iv: readonly unknown[], i: bigint, n: bigint, deadP: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return cons((al_truthy(chg) ? xaAirListToVec(reverse(acc)) : iv), chg);
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const d = xaAirR4OneDst(ins);
    if (((al_wrap((i + 4n)) <= n) && al_equal(op, "l.alloc") && (!(d === null)) && deadP.has(d))) {
      return xaAirR4scDceIv(iv, al_wrap((i + 4n)), n, deadP, acc, true);
    } else {
      return xaAirR4scDceIv(iv, al_wrap((i + 1n)), n, deadP, cons(ins, acc), chg);
    }
  }
}

// local
function xaAirR4scDceBlks(blocks: readonly unknown[], b: bigint, nb: bigint, deadP: unknown, acc: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return cons((al_truthy(chg) ? xaAirListToVec(reverse(acc)) : blocks), chg);
  } else {
    const blk = al_vec_ref(blocks, b);
    const iv = xaAirBlkInsts(blk);
    const r = xaAirR4scDceIv(iv, 0n, al_len(iv), deadP, null, null);
    if (al_truthy(tail(r))) {
      return xaAirR4scDceBlks(blocks, al_wrap((b + 1n)), nb, deadP, cons(
        xaAirMkBlk(
          b,
          xaAirBlkName(blk),
          xaAirBlkParams(blk),
          head(r),
          xaAirBlkTerm(blk),
          xaAirBlkAttrs(blk)
        ),
        acc
      ), true);
    } else {
      return xaAirR4scDceBlks(blocks, al_wrap((b + 1n)), nb, deadP, cons(blk, acc), chg);
    }
  }
}

// local
function xaAirR4scDeadPs(ks: unknown, cm: unknown, ucM: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const v = head(ks);
    const e = (cm.get(v) ?? null);
    const vc = (ucM.get(v) ?? null);
    return xaAirR4scDeadPs(tail(ks), cm, ucM, (((vc === null) || (vc === 0n)) ? mapPut(acc, nth(1n, e), true) : acc));
  }
}

// local
function xaAirR4scRounds(fn: unknown, rem: bigint): unknown {
  if ((rem <= 0n)) {
    return fn;
  } else {
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    if (((nb < 1n) || (!(al_truthy(xaAirR4NoRegP(blks, 0n, nb)))))) {
      return fn;
    } else {
      const bi = xaAirFnBlkidx(fn);
      const pri = xaAirOptBlksPri(blks, bi);
      const rpo = nth(1n, pri);
      const idom = nth(2n, pri);
      if ((!(xaListLen(rpo) === nb))) {
        return fn;
      } else {
        const sc = xaAirR4scScanBlks(blks, 0n, nb, new Map(), new Map(), null, new Map(), new Map(), new Map(), new Map());
        const ucM = nth(0n, sc);
        const stM = nth(1n, sc);
        const impure = nth(2n, sc);
        const rawCm = nth(3n, sc);
        const escV = xaAirR4scPropVb(mapKeys(nth(5n, sc)), nth(5n, sc), nth(6n, sc), nth(4n, sc));
        const cmPs = xaAirR4scCmPSet(mapKeys(rawCm), rawCm, ucM, new Map());
        const pureFn = ((!al_truthy(impure)) ? xaAirR4scAllInitStoresP(mapKeys(stM), cmPs) : null);
        const cm = xaAirR4scFilter(mapKeys(rawCm), rawCm, ucM, escV, pureFn, new Map());
        if ((al_len(cm) === 0n)) {
          return fn;
        } else {
          const fw = xaAirR4scFwdRpo(rpo, blks, cm, idom, nb, new Map(), new Map(), new Map(), null);
          const subM = nth(1n, fw);
          const f1 = ((!(al_truthy(nth(2n, fw)))) ? fn : (((al_len(subM) > 0n) && (!(al_truthy(xaAirR2uFactsCleanP(fn, blks, subM))))) ? fn : (() => {
            const b1 = xaAirR2ApplyEdits(blks, 0n, nb, nth(0n, fw), null);
            const b2 = ((al_len(subM) === 0n) ? b1 : xaAirR4ssSubBlks(b1, 0n, nb, subM, null));
            return xaAirOptLFnCore(xaAirOptLCfgDce(xaAirOptRebuildFn(fn, b2)));
          })()));
          const blks1 = xaAirFnBlocks(f1);
          const nb1 = al_len(blks1);
          const sc1 = xaAirR4scScanBlks(blks1, 0n, nb1, new Map(), new Map(), null, new Map(), new Map(), new Map(), new Map());
          const uc1 = nth(0n, sc1);
          const raw1 = nth(3n, sc1);
          const esc1 = xaAirR4scPropVb(mapKeys(nth(5n, sc1)), nth(5n, sc1), nth(6n, sc1), nth(4n, sc1));
          const cm1Ps = xaAirR4scCmPSet(mapKeys(raw1), raw1, uc1, new Map());
          const pure1 = ((!(al_truthy(nth(2n, sc1)))) ? xaAirR4scAllInitStoresP(mapKeys(nth(1n, sc1)), cm1Ps) : null);
          const cm1 = xaAirR4scFilter(mapKeys(raw1), raw1, uc1, esc1, pure1, new Map());
          const deadP = xaAirR4scDeadPs(mapKeys(cm1), cm1, uc1, new Map());
          const dr = (
            (al_len(deadP) === 0n)
              ? cons(blks1, null)
              : xaAirR4scDceBlks(blks1, 0n, nb1, deadP, null, null)
          );
          const f2 = (al_truthy(tail(dr)) ? xaAirOptLFnCore(xaAirOptRebuildFn(f1, head(dr))) : f1);
          if (al_eq(f2, fn)) {
            return fn;
          } else {
            return xaAirR4scRounds(f2, al_wrap((rem - 1n)));
          }
        }
      }
    }
  }
}

export function xaAirOptR4SroaConsFn(fn: unknown): unknown {
  const at = xaAirFnAttrs(fn);
  if (((!al_truthy(xaAirOptLoopEnabledP(fn))) ||
    al_truthy(xaAirVHasAttrP(at, "ffi-export")) ||
    al_truthy(xaAirVHasAttrP(at, "wproof-body")))) {
    return fn;
  } else {
    return xaAirR4scRounds(fn, 4n);
  }
}

/**
 * Clone `fn` specialized to constant `(l1 = ka, l2 = kb)` and simplify with `fn-core + cfg-dce + sroa-cons`!
 * Returns the simplified specialized `air-fn` (with all blocks renamed by `sfx`), or nil if too large.
 */
// local
function xaAirR4enDelParams(ps: unknown, m: unknown): unknown {
  if ((ps === null)) {
    return m;
  } else {
    return xaAirR4enDelParams(tail(ps), mapDel(m, xaAirVParamName(head(ps))));
  }
}

// local
function xaAirR4enSpecCase(fn: unknown, l1Nm: unknown, l2Nm: unknown, ka: bigint, kb: bigint, baseSfx: unknown, vt: unknown, bi: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const b0 = al_vec_ref(blocks, 0n);
  const iv0 = xaAirBlkInsts(b0);
  const iv0b = xaAirR4enSubB0(iv0, 0n, al_len(iv0), l1Nm, l2Nm, ka, kb, null);
  const nb0 = xaAirMkBlk(0n, xaAirBlkName(b0), xaAirBlkParams(b0), iv0b, xaAirBlkTerm(b0), xaAirBlkAttrs(b0));
  const b1 = xaAirR2ApplyEdits(blocks, 0n, nb, mapPut(new Map(), 0n, nb0), null);
  const f0 = xaAirOptLFnCore(xaAirOptLCfgDce(xaAirOptRebuildFn(fn, b1)));
  const f1 = xaAirOptLFnCore(xaAirOptR4SroaConsFn(xaAirR2jLoop(f0, 48n)));
  const blks2 = xaAirFnBlocks(f1);
  const nb2 = al_len(blks2);
  if ((nb2 > 28n)) {
    return null;
  } else {
    const bids = xaAirR4enRange(0n, nb2, null);
    const ds = xaAirR2eqDset(bids, blks2, new Map(), new Map());
    const dset = xaAirR4enDelParams(xaAirBlkParams(al_vec_ref(blks2, 0n)), head(ds));
    const bsetN = tail(ds);
    const sfx = xaAirR2PickSfx(baseSfx, mapKeys(dset), mapKeys(bsetN), vt, bi, 0n);
    const vren = xaAirR2uBuildVren(mapKeys(dset), sfx, new Map());
    return xaAirR4enRenBlks(blks2, 0n, nb2, vren, bsetN, sfx, null);
  }
}

// local
function xaAirR4enRange(i: bigint, n: bigint, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    return xaAirR4enRange(al_wrap((i + 1n)), n, cons(i, acc));
  }
}

// local
function xaAirR4enSubB0(iv: readonly unknown[], i: bigint, n: bigint, l1: unknown, l2: unknown, ka: bigint, kb: bigint, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const ins = al_vec_ref(iv, i);
    const d = xaAirR4OneDst(ins);
    if (al_equal(d, l1)) {
      return xaAirR4enSubB0(iv, al_wrap((i + 1n)), n, l1, l2, ka, kb, cons(
        xaAirMkInst([[l1, "i64"]], "l.add", [[sym("imm-i"), ka], [sym("imm-i"), 0n]], null, null, null),
        acc
      ));
    } else if (al_equal(d, l2)) {
      return xaAirR4enSubB0(iv, al_wrap((i + 1n)), n, l1, l2, ka, kb, cons(
        xaAirMkInst([[l2, "i64"]], "l.add", [[sym("imm-i"), kb], [sym("imm-i"), 0n]], null, null, null),
        acc
      ));
    } else {
      return xaAirR4enSubB0(iv, al_wrap((i + 1n)), n, l1, l2, ka, kb, cons(ins, acc));
    }
  }
}

// local
function xaAirR4enRenBlks(blks: readonly unknown[], b: bigint, nb: bigint, vren: unknown, bsetN: unknown, sfx: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return reverse(acc);
  } else {
    const blk = al_vec_ref(blks, b);
    const bnm = (al_str(xaAirBlkName(blk)) + sfx);
    const ps1 = ((b === 0n) ? null : xaAirR4mlRenParams(xaAirBlkParams(blk), vren, null));
    const iv1 = xaAirR2uRenInsts(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), vren, bsetN, "", "", sfx, null);
    const tm = xaAirBlkTerm(blk);
    const tm1 = xaAirMkTerm(
      xaAirTermOp(tm),
      xaAirR2uRenOps(xaAirTermArgs(tm), vren, bsetN, "", "", sfx, null),
      xaAirTermSrc(tm),
      xaAirTermAttrs(tm)
    );
    return xaAirR4enRenBlks(blks, al_wrap((b + 1n)), nb, vren, bsetN, sfx, cons(xaAirMkBlk(-1n, bnm, ps1, iv1, tm1, xaAirBlkAttrs(blk)), acc));
  }
}

// local
function xaAirR4enCallFreeP(blks: readonly unknown[], b: bigint, nb: bigint): unknown {
  if ((b >= nb)) {
    return true;
  } else {
    const blk = al_vec_ref(blks, b);
    const at = xaAirBlkAttrs(blk);
    const iv = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
    if ((al_truthy(xaAirVHasAttrP(at, "loop-header")) ||
      al_truthy(xaAirVHasAttrP(at, "handler")) ||
      al_equal(top, "tailcall") ||
      al_equal(top, "tailcall.ind") ||
      (!(al_truthy(xaAirR4mlInstsOk(iv, 0n, al_len(iv))))))) {
      return null;
    } else {
      return xaAirR4enCallFreeP(blks, al_wrap((b + 1n)), nb);
    }
  }
}

/**
 * Specialize a call-free, loop-free function whose `b0` (with 0 preds) begins with `l1=(l.val.bits p0),
 * l2=(l.val.bits p1), l3=(l.add l1 l2), l5=(l.sub (i 24) l3)` onto the 6 permutation pairs with exact fallback.
 */
export function xaAirOptR4SplitEnumFn(fn: unknown): unknown {
  const blks = xaAirFnBlocks(fn);
  const nb = al_len(blks);
  const b0 = al_vec_ref(blks, 0n);
  const iv0 = xaAirBlkInsts(b0);
  const bi = xaAirFnBlkidx(fn);
  const vt = xaAirFnValtbl(fn);
  const pri = xaAirOptBlksPri(blks, bi);
  const predsM = nth(0n, pri);
  const it = xaAirDbpInstTgtsBlks(blks, 0n, nb, new Map());
  if (((!al_truthy(xaAirOptLoopEnabledP(fn))) ||
    (nb < 12n) ||
    (nb > 96n) ||
    (al_len(iv0) < 4n) ||
    pairp((predsM.get(0n) ?? null)) ||
    it.has(al_str(xaAirBlkName(b0))) ||
    (!(al_truthy(xaAirR4NoRegP(blks, 0n, nb)))) ||
    (!(al_truthy(xaAirR4enCallFreeP(blks, 0n, nb)))))) {
    return fn;
  } else {
    const i0 = al_vec_ref(iv0, 0n);
    const i1 = al_vec_ref(iv0, 1n);
    const i2 = al_vec_ref(iv0, 2n);
    const i3 = al_vec_ref(iv0, 3n);
    const l1 = xaAirR4OneDst(i0);
    const l2 = xaAirR4OneDst(i1);
    const l3 = xaAirR4OneDst(i2);
    const l5 = xaAirR4OneDst(i3);
    if ((!((!(l1 === null)) &&
      (!(l2 === null)) &&
      (!(l3 === null)) &&
      (!(l5 === null)) &&
      (xaAirInstFacts(i0) === null) &&
      (xaAirInstFacts(i1) === null) &&
      al_equal(al_str(xaAirInstOp(i0)), "l.val.bits") &&
      al_equal(al_str(xaAirInstOp(i1)), "l.val.bits") &&
      al_equal(al_str(xaAirInstOp(i2)), "l.add") &&
      al_equal(al_str(xaAirInstOp(i3)), "l.sub") &&
      (xaListLen(xaAirInstArgs(i2)) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, xaAirInstArgs(i2))), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, xaAirInstArgs(i2))), l1) &&
      al_eq(xaAirVOpTag(nth(1n, xaAirInstArgs(i2))), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(1n, xaAirInstArgs(i2))), l2) &&
      (xaListLen(xaAirInstArgs(i3)) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, xaAirInstArgs(i3))), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(0n, xaAirInstArgs(i3))), 24n) &&
      al_eq(xaAirVOpTag(nth(1n, xaAirInstArgs(i3))), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(1n, xaAirInstArgs(i3))), l3)))) {
      return fn;
    } else {
      const c01 = xaAirR4enSpecCase(fn, l1, l2, 0n, 8n, "_e01_", vt, bi);
      const c02 = ((c01 === null) ? null : xaAirR4enSpecCase(fn, l1, l2, 0n, 16n, "_e02_", vt, bi));
      const c10 = ((c02 === null) ? null : xaAirR4enSpecCase(fn, l1, l2, 8n, 0n, "_e10_", vt, bi));
      const c12 = ((c10 === null) ? null : xaAirR4enSpecCase(fn, l1, l2, 8n, 16n, "_e12_", vt, bi));
      const c20 = ((c12 === null) ? null : xaAirR4enSpecCase(fn, l1, l2, 16n, 0n, "_e20_", vt, bi));
      const c21 = ((c20 === null) ? null : xaAirR4enSpecCase(fn, l1, l2, 16n, 8n, "_e21_", vt, bi));
      if ((c21 === null)) {
        return fn;
      } else {
        const fbNm = xaAirOptLoopFreshBlk("_r4efb_", "", 0n, bi, new Map());
        const tk0 = mapPut(new Map(), fbNm, true);
        const d0Nm = xaAirOptLoopFreshBlk("_r4ed0_", "", 0n, bi, tk0);
        const tk1 = mapPut(tk0, d0Nm, true);
        const d1Nm = xaAirOptLoopFreshBlk("_r4ed1_", "", 0n, bi, tk1);
        const tk2 = mapPut(tk1, d1Nm, true);
        const d2Nm = xaAirOptLoopFreshBlk("_r4ed2_", "", 0n, bi, tk2);
        const tk3 = mapPut(tk2, d2Nm, true);
        const d1bNm = xaAirOptLoopFreshBlk("_r4ed1b_", "", 0n, bi, tk3);
        const tk4 = mapPut(tk3, d1bNm, true);
        const d2bNm = xaAirOptLoopFreshBlk("_r4ed2b_", "", 0n, bi, tk4);
        const tk5 = mapPut(tk4, d2bNm, true);
        const d2cNm = xaAirOptLoopFreshBlk("_r4ed2c_", "", 0n, bi, tk5);
        const tk6 = mapPut(tk5, d2cNm, true);
        const d3cNm = xaAirOptLoopFreshBlk("_r4ed3c_", "", 0n, bi, tk6);
        const tk7 = mapPut(tk6, d3cNm, true);
        const d4cNm = xaAirOptLoopFreshBlk("_r4ed4c_", "", 0n, bi, tk7);
        const k0 = xaAirOptLoopFreshBlk("_r4ek_", "", 0n, vt, new Map());
        const vk0 = mapPut(new Map(), k0, true);
        const k1 = xaAirOptLoopFreshBlk("_r4ek_", "", 1n, vt, vk0);
        const vk1 = mapPut(vk0, k1, true);
        const k2 = xaAirOptLoopFreshBlk("_r4ek_", "", 2n, vt, vk1);
        const vk2 = mapPut(vk1, k2, true);
        const k3 = xaAirOptLoopFreshBlk("_r4ek_", "", 3n, vt, vk2);
        const vk3 = mapPut(vk2, k3, true);
        const k4 = xaAirOptLoopFreshBlk("_r4ek_", "", 4n, vt, vk3);
        const vk4 = mapPut(vk3, k4, true);
        const k5 = xaAirOptLoopFreshBlk("_r4ek_", "", 5n, vt, vk4);
        const vk5 = mapPut(vk4, k5, true);
        const k6 = xaAirOptLoopFreshBlk("_r4ek_", "", 6n, vt, vk5);
        const vk6 = mapPut(vk5, k6, true);
        const k7 = xaAirOptLoopFreshBlk("_r4ek_", "", 7n, vt, vk6);
        const vk7 = mapPut(vk6, k7, true);
        const k8 = xaAirOptLoopFreshBlk("_r4ek_", "", 8n, vt, vk7);
        const fbIv = xaAirR1VecSlice(iv0, 2n, al_len(iv0), null);
        const fbBlk = xaAirMkBlk(-1n, fbNm, null, fbIv, xaAirBlkTerm(b0), ["cold"]);
        const b0New = xaAirMkBlk(
          0n,
          xaAirBlkName(b0),
          xaAirBlkParams(b0),
          xaAirListToVec(
            [
              i0,
              i1,
              xaAirMkInst([[k0, "b1"]], "l.eq", [[sym("var"), l1], [sym("imm-i"), 0n]], null, null, null)
            ]
          ),
          xaAirMkTerm(
            "br",
            [[sym("var"), k0], [sym("blk-ref"), d0Nm, null], [sym("blk-ref"), d1Nm, null]],
            null,
            null
          ),
          xaAirBlkAttrs(b0)
        );
        const e01 = al_str(xaAirBlkName(head(c01)));
        const e02 = al_str(xaAirBlkName(head(c02)));
        const e10 = al_str(xaAirBlkName(head(c10)));
        const e12 = al_str(xaAirBlkName(head(c12)));
        const e20 = al_str(xaAirBlkName(head(c20)));
        const e21 = al_str(xaAirBlkName(head(c21)));
        const bd0 = xaAirMkBlk(
          -1n,
          d0Nm,
          null,
          xaAirListToVec([xaAirMkInst([[k1, "b1"]], "l.eq", [[sym("var"), l2], [sym("imm-i"), 8n]], null, null, null)]),
          xaAirMkTerm(
            "br",
            [[sym("var"), k1], [sym("blk-ref"), e01, null], [sym("blk-ref"), d1bNm, null]],
            null,
            null
          ),
          null
        );
        const bd1b = xaAirMkBlk(
          -1n,
          d1bNm,
          null,
          xaAirListToVec([xaAirMkInst([[k2, "b1"]], "l.eq", [[sym("var"), l2], [sym("imm-i"), 16n]], null, null, null)]),
          xaAirMkTerm(
            "br",
            [[sym("var"), k2], [sym("blk-ref"), e02, null], [sym("blk-ref"), fbNm, null]],
            null,
            null
          ),
          null
        );
        const bd1 = xaAirMkBlk(
          -1n,
          d1Nm,
          null,
          xaAirListToVec([xaAirMkInst([[k3, "b1"]], "l.eq", [[sym("var"), l1], [sym("imm-i"), 8n]], null, null, null)]),
          xaAirMkTerm(
            "br",
            [[sym("var"), k3], [sym("blk-ref"), d2Nm, null], [sym("blk-ref"), d2bNm, null]],
            null,
            null
          ),
          null
        );
        const bd2 = xaAirMkBlk(
          -1n,
          d2Nm,
          null,
          xaAirListToVec([xaAirMkInst([[k4, "b1"]], "l.eq", [[sym("var"), l2], [sym("imm-i"), 0n]], null, null, null)]),
          xaAirMkTerm(
            "br",
            [[sym("var"), k4], [sym("blk-ref"), e10, null], [sym("blk-ref"), d2cNm, null]],
            null,
            null
          ),
          null
        );
        const bd2c = xaAirMkBlk(
          -1n,
          d2cNm,
          null,
          xaAirListToVec([xaAirMkInst([[k5, "b1"]], "l.eq", [[sym("var"), l2], [sym("imm-i"), 16n]], null, null, null)]),
          xaAirMkTerm(
            "br",
            [[sym("var"), k5], [sym("blk-ref"), e12, null], [sym("blk-ref"), fbNm, null]],
            null,
            null
          ),
          null
        );
        const bd2b = xaAirMkBlk(
          -1n,
          d2bNm,
          null,
          xaAirListToVec([xaAirMkInst([[k6, "b1"]], "l.eq", [[sym("var"), l1], [sym("imm-i"), 16n]], null, null, null)]),
          xaAirMkTerm(
            "br",
            [[sym("var"), k6], [sym("blk-ref"), d3cNm, null], [sym("blk-ref"), fbNm, null]],
            null,
            null
          ),
          null
        );
        const bd3c = xaAirMkBlk(
          -1n,
          d3cNm,
          null,
          xaAirListToVec([xaAirMkInst([[k7, "b1"]], "l.eq", [[sym("var"), l2], [sym("imm-i"), 0n]], null, null, null)]),
          xaAirMkTerm(
            "br",
            [[sym("var"), k7], [sym("blk-ref"), e20, null], [sym("blk-ref"), d4cNm, null]],
            null,
            null
          ),
          null
        );
        const bd4c = xaAirMkBlk(
          -1n,
          d4cNm,
          null,
          xaAirListToVec([xaAirMkInst([[k8, "b1"]], "l.eq", [[sym("var"), l2], [sym("imm-i"), 8n]], null, null, null)]),
          xaAirMkTerm(
            "br",
            [[sym("var"), k8], [sym("blk-ref"), e21, null], [sym("blk-ref"), fbNm, null]],
            null,
            null
          ),
          null
        );
        const origTail = xaAirR1VecSlice(blks, 1n, nb, null);
        const allExtra = xaAppendFast(
          [bd0, bd1b, bd1, bd2, bd2c, bd2b, bd3c, bd4c],
          xaAppendFast(
            c01,
            xaAppendFast(
              c02,
              xaAppendFast(c10, xaAppendFast(c12, xaAppendFast(c20, xaAppendFast(c21, [fbBlk]))))
            )
          )
        );
        const bAll = xaAirListToVec(
          cons(
            b0New,
            xaAppendFast(allExtra, reverse(xaAirOptGvnPrefix(origTail, 0n, al_len(origTail), null)))
          )
        );
        return xaAirOptLFnCore(xaAirOptRebuildFn(fn, bAll));
      }
    }
  }
}

// local
function xaAirR4dpHasAbiP(attrs: unknown): unknown {
  if ((attrs === null)) {
    return null;
  } else if ((pairp(head(attrs)) && al_equal(al_str(head(head(attrs))), "abi"))) {
    return true;
  } else {
    return xaAirR4dpHasAbiP(tail(attrs));
  }
}

// local
function xaAirR4dpFindDeadParam(fn: unknown, ps: unknown, blks: readonly unknown[], nb: bigint, idx: bigint): unknown {
  if ((ps === null)) {
    return -1n;
  } else {
    const p = head(ps);
    const pnm = xaAirVParamName(p);
    if (((idx > 0n) &&
      (!(al_truthy(xaAirR4jpUsesInP(xaAirR4enRange(0n, nb, null), blks, pnm)))) &&
      al_truthy(xaAirR2uFactsCleanP(fn, blks, mapPut(new Map(), pnm, true))))) {
      return idx;
    } else {
      return xaAirR4dpFindDeadParam(fn, tail(ps), blks, nb, al_wrap((idx + 1n)));
    }
  }
}

/** Verify EVERY `call` and `tailcall` across `fns` to `nm` has exact arity `np` (and optionally var arg at `req-var-idx`). */
// local
function xaAirR4dpCallersArityOk(fns: unknown, nm: unknown, np: bigint, reqVarIdx: bigint, skipNm: unknown): unknown {
  if ((fns === null)) {
    return true;
  } else {
    const fn = head(fns);
    const blks = xaAirFnBlocks(fn);
    if (((!(skipNm === null)) && al_equal(al_str(xaAirFnName(fn)), skipNm))) {
      return xaAirR4dpCallersArityOk(tail(fns), nm, np, reqVarIdx, skipNm);
    } else if (al_truthy(xaAirR4dpBlksArityOk(blks, 0n, al_len(blks), nm, np, reqVarIdx))) {
      return xaAirR4dpCallersArityOk(tail(fns), nm, np, reqVarIdx, skipNm);
    } else {
      return null;
    }
  }
}

// local
function xaAirR4dpBlksArityOk(blks: readonly unknown[], b: bigint, nb: bigint, nm: unknown, np: bigint, reqVarIdx: bigint): unknown {
  if ((b >= nb)) {
    return true;
  } else {
    const blk = al_vec_ref(blks, b);
    const iv = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const tmOk = (
      ((!(tm === null)) &&
        al_equal(al_str(xaAirTermOp(tm)), "tailcall") &&
        pairp(xaAirTermArgs(tm)) &&
        al_eq(xaAirVOpTag(head(xaAirTermArgs(tm))), sym("imm-sym")) &&
        al_equal(al_str(xaAirVOpArg1(head(xaAirTermArgs(tm)))), nm))
        ? (() => {
          const as = tail(xaAirTermArgs(tm));
          return (
            al_bool((xaListLen(as) === np)) &&
            (al_bool((reqVarIdx < 0n)) || al_eq(xaAirVOpTag(nth(reqVarIdx, as)), sym("var")))
          );
        })()
        : true
    );
    if ((al_truthy(tmOk) && al_truthy(xaAirR4dpIvArityOk(iv, 0n, al_len(iv), nm, np, reqVarIdx)))) {
      return xaAirR4dpBlksArityOk(blks, al_wrap((b + 1n)), nb, nm, np, reqVarIdx);
    } else {
      return null;
    }
  }
}

// local
function xaAirR4dpIvArityOk(iv: readonly unknown[], i: bigint, n: bigint, nm: unknown, np: bigint, reqVarIdx: bigint): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    if ((al_equal(op, "call") &&
      pairp(as) &&
      al_eq(xaAirVOpTag(head(as)), sym("imm-sym")) &&
      al_equal(al_str(xaAirVOpArg1(head(as))), nm))) {
      const cargs = tail(as);
      if (((xaListLen(cargs) === np) &&
        ((reqVarIdx < 0n) || al_eq(xaAirVOpTag(nth(reqVarIdx, cargs)), sym("var"))))) {
        return xaAirR4dpIvArityOk(iv, al_wrap((i + 1n)), n, nm, np, reqVarIdx);
      } else {
        return null;
      }
    } else {
      return xaAirR4dpIvArityOk(iv, al_wrap((i + 1n)), n, nm, np, reqVarIdx);
    }
  }
}

// local
function xaAirR4dpCollect(allFns: unknown, fns: unknown, ptwM: unknown, badM: unknown, dpM: unknown): unknown {
  if ((fns === null)) {
    return dpM;
  } else {
    const fn = head(fns);
    const nm = al_str(xaAirFnName(fn));
    const at = xaAirFnAttrs(fn);
    const ps = xaAirFnParams(fn);
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    if (((!ptwM.has(nm)) ||
      badM.has(nm) ||
      (!al_truthy(xaAirOptLoopEnabledP(fn))) ||
      al_truthy(xaAirVHasAttrP(at, "raw-mv")) ||
      al_truthy(xaAirVHasAttrP(at, "ffi-export")) ||
      al_truthy(xaAirR4dpHasAbiP(at)) ||
      (!(xaListLen(xaAirFnRets(fn)) === 1n)) ||
      (xaListLen(ps) < 2n))) {
      return xaAirR4dpCollect(allFns, tail(fns), ptwM, badM, dpM);
    } else {
      const bi = xaAirFnBlkidx(fn);
      const predsM = nth(0n, xaAirOptBlksPri(blks, bi));
      const it = xaAirDbpInstTgtsBlks(blks, 0n, nb, new Map());
      const b0Ok = (
        al_bool(((predsM.get(0n) ?? null) === null)) &&
        al_bool((!(it.has(al_str(xaAirBlkName(al_vec_ref(blks, 0n)))))))
      );
      const di = (al_truthy(b0Ok) ? xaAirR4dpFindDeadParam(fn, ps, blks, nb, 0n) : -1n);
      const dp1 = (
        ((di > 0n) && al_truthy(xaAirR4dpCallersArityOk(allFns, nm, xaListLen(ps), -1n, null)))
          ? mapPut(dpM, nm, cons(di, xaListLen(ps)))
          : dpM
      );
      return xaAirR4dpCollect(allFns, tail(fns), ptwM, badM, dp1);
    }
  }
}

// local
function xaAirR4dpRwIv(iv: readonly unknown[], i: bigint, n: bigint, dpM: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return cons((al_truthy(chg) ? xaAirListToVec(reverse(acc)) : iv), chg);
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    if ((al_equal(op, "call") && pairp(as) && al_eq(xaAirVOpTag(head(as)), sym("imm-sym")))) {
      const cnm = al_str(xaAirVOpArg1(head(as)));
      const dp = (dpM.get(cnm) ?? null);
      const cargs = tail(as);
      const hitDp = (al_bool((!(dp === null))) && al_bool((xaListLen(cargs) === tail(dp))));
      const ins1 = (
        al_truthy(hitDp)
          ? xaAirMkInst(
            xaAirInstDsts(ins),
            op,
            cons(head(as), xaAirR4d2DropNth(cargs, head(dp), 0n, null)),
            xaAirInstFacts(ins),
            xaAirInstSrc(ins),
            xaAirInstAttrs(ins)
          )
          : ins
      );
      return xaAirR4dpRwIv(iv, al_wrap((i + 1n)), n, dpM, cons(ins1, acc), (al_truthy(chg) ? chg : hitDp));
    } else {
      return xaAirR4dpRwIv(iv, al_wrap((i + 1n)), n, dpM, cons(ins, acc), chg);
    }
  }
}

// local
function xaAirR4dpRwBlks(blks: readonly unknown[], b: bigint, nb: bigint, dpM: unknown, acc: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return cons((al_truthy(chg) ? xaAirListToVec(reverse(acc)) : blks), chg);
  } else {
    const blk = al_vec_ref(blks, b);
    const tm = xaAirBlkTerm(blk);
    const r = xaAirR4dpRwIv(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), dpM, null, null);
    const tHit = (
      (!(tm === null))
        ? (
          al_equal(al_str(xaAirTermOp(tm)), "tailcall")
            ? (
              pairp(xaAirTermArgs(tm))
                ? (
                  al_eq(xaAirVOpTag(head(xaAirTermArgs(tm))), sym("imm-sym"))
                    ? (() => {
                      const cnm = al_str(xaAirVOpArg1(head(xaAirTermArgs(tm))));
                      const dp = (dpM.get(cnm) ?? null);
                      return (al_bool((!(dp === null))) && al_bool((xaListLen(tail(xaAirTermArgs(tm))) === tail(dp))));
                    })()
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
    const tm1 = (
      al_truthy(tHit)
        ? (() => {
          const tas = xaAirTermArgs(tm);
          const dp = (dpM.get(al_str(xaAirVOpArg1(head(tas)))) ?? null);
          return xaAirMkTerm(
            "tailcall",
            cons(head(tas), xaAirR4d2DropNth(tail(tas), head(dp), 0n, null)),
            xaAirTermSrc(tm),
            xaAirTermAttrs(tm)
          );
        })()
        : tm
    );
    const bchg = al_or(tail(r), () => tHit);
    const nbk = (
      al_truthy(bchg)
        ? xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), head(r), tm1, xaAirBlkAttrs(blk))
        : blk
    );
    return xaAirR4dpRwBlks(blks, al_wrap((b + 1n)), nb, dpM, cons(nbk, acc), (al_truthy(chg) ? chg : bchg));
  }
}

// local
function xaAirR4dpRwFn(fn: unknown, dpM: unknown): unknown {
  const nm = al_str(xaAirFnName(fn));
  const dp = (dpM.get(nm) ?? null);
  const blks = xaAirFnBlocks(fn);
  const nb = al_len(blks);
  const r = xaAirR4dpRwBlks(blks, 0n, nb, dpM, null, null);
  const b1 = head(r);
  const ps1 = ((!(dp === null)) ? xaAirR4d2DropNth(xaAirFnParams(fn), head(dp), 0n, null) : xaAirFnParams(fn));
  const b2 = (
    (!(dp === null))
      ? (() => {
        const e0 = al_vec_ref(b1, 0n);
        const ne0 = xaAirMkBlk(0n, xaAirBlkName(e0), ps1, xaAirBlkInsts(e0), xaAirBlkTerm(e0), xaAirBlkAttrs(e0));
        return xaAirR2ApplyEdits(b1, 0n, nb, mapPut(new Map(), 0n, ne0), null);
      })()
      : b1
  );
  if (((dp === null) && (!al_truthy(tail(r))))) {
    return fn;
  } else {
    const f1 = xaAirMkFn(
      xaAirFnName(fn),
      ps1,
      xaAirFnRets(fn),
      xaAirFnEffects(fn),
      xaAirFnCaps(fn),
      b2,
      new Map(),
      null,
      new Map(),
      xaAirFnAttrs(fn)
    );
    return xaAirOptLFnCore(xaAirOptRebuildFn(f1, b2));
  }
}

// local
function xaAirR4dpMapFns(fns: unknown, dpM: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    return xaAirR4dpMapFns(tail(fns), dpM, cons(xaAirR4dpRwFn(head(fns), dpM), acc));
  }
}

/** Collect every function symbol appearing anywhere other than as the direct callee of a `call`/`tailcall` (fail-closed!). */
// local
function xaAirR4dpBadOps(ops: unknown, wl: unknown, m: unknown): unknown {
  if ((ops === null)) {
    if ((wl === null)) {
      return m;
    } else {
      return xaAirR4dpBadOps(head(wl), tail(wl), m);
    }
  } else {
    const a = head(ops);
    const tg = xaAirVOpTag(a);
    if (al_eq(tg, sym("imm-sym"))) {
      return xaAirR4dpBadOps(tail(ops), wl, mapPut(m, al_str(xaAirVOpArg1(a)), true));
    } else if (al_eq(tg, sym("blk-ref"))) {
      return xaAirR4dpBadOps(xaAirVOpArg2(a), cons(tail(ops), wl), m);
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirR4dpBadOps([nth(2n, a)], cons(tail(ops), wl), m);
    } else {
      return xaAirR4dpBadOps(tail(ops), wl, m);
    }
  }
}

// local
function xaAirR4dpBadIv(iv: readonly unknown[], i: bigint, n: bigint, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const ops = (
      (al_equal(op, "call") && pairp(as) && al_eq(xaAirVOpTag(head(as)), sym("imm-sym")))
        ? tail(as)
        : as
    );
    return xaAirR4dpBadIv(iv, al_wrap((i + 1n)), n, xaAirR4dpBadOps(ops, null, m));
  }
}

// local
function xaAirR4dpBadBlks(blks: readonly unknown[], b: bigint, nb: bigint, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    const blk = al_vec_ref(blks, b);
    const tm = xaAirBlkTerm(blk);
    const m1 = xaAirR4dpBadIv(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), m);
    const tops = (
      (tm === null)
        ? null
        : (() => {
          const as = xaAirTermArgs(tm);
          if ((al_equal(al_str(xaAirTermOp(tm)), "tailcall") &&
            pairp(as) &&
            al_eq(xaAirVOpTag(head(as)), sym("imm-sym")))) {
            return tail(as);
          } else {
            return as;
          }
        })()
    );
    return xaAirR4dpBadBlks(blks, al_wrap((b + 1n)), nb, xaAirR4dpBadOps(tops, null, m1));
  }
}

// local
function xaAirR4dpCollectBad(fns: unknown, m: unknown): unknown {
  if ((fns === null)) {
    return m;
  } else {
    const blks = xaAirFnBlocks(head(fns));
    return xaAirR4dpCollectBad(tail(fns), xaAirR4dpBadBlks(blks, 0n, al_len(blks), m));
  }
}

export function xaAirOptR4PtwDeadRetFns(fns: unknown): unknown {
  const ptwM = xaAirR3PtwTwinsMap(fns);
  const badM = xaAirR4dpCollectBad(fns, new Map());
  const dpM = xaAirR4dpCollect(fns, fns, ptwM, badM, new Map());
  if ((al_len(dpM) === 0n)) {
    return fns;
  } else {
    return xaAirR4dpMapFns(fns, dpM, null);
  }
}

export function xaAirOptR4PostFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    const f0 = xaAirOptR4SinkB0CmpFn(fn);
    const f1 = xaAirOptR4PushJparamFn(f0);
    const f2 = xaAirOptR4RecMvLeafFn(f1);
    const f3 = xaAirOptR4SimpSelectStoreFn(f2);
    const f4 = xaAirOptR4PromoteLoopSlotFn(f3);
    const f5 = xaAirOptR4I32Sar3Fn(f4);
    const f6 = xaAirOptR4SroaConsFn(f5);
    return xaAirOptR5PostFn(f6);
  }
}

// local
function xaAirR4ufParamSafeFixP(p: unknown): unknown {
  if (((!(al_equal(al_str(xaAirVParamType(p)), "val"))) || (xaListLen(p) < 3n))) {
    return null;
  } else {
    return xaAirR4ufFactsOk(nth(2n, p), null, null);
  }
}

// local
function xaAirR4ufFactsOk(fs: unknown, hasFix: unknown, hasRng: unknown): unknown {
  if ((fs === null)) {
    return (al_truthy(hasFix) ? hasRng : null);
  } else if (al_equal(al_str(head(fs)), "fix")) {
    return xaAirR4ufFactsOk(tail(fs), true, hasRng);
  } else if ((pairp(head(fs)) &&
    al_equal(al_str(head(head(fs))), "range") &&
    (xaListLen(head(fs)) === 3n) &&
    al_truthy(xaAirS3FixnumP(nth(1n, head(fs)))) &&
    al_truthy(xaAirS3FixnumP(nth(2n, head(fs)))) &&
    (nth(1n, head(fs)) >= -1000000000000000n) &&
    (nth(2n, head(fs)) <= 1000000000000000n))) {
    return xaAirR4ufFactsOk(tail(fs), hasFix, true);
  } else {
    return xaAirR4ufFactsOk(tail(fs), hasFix, hasRng);
  }
}

// local
function xaAirR4ufCmpOpP(op: string): unknown {
  return (
    al_equal(op, "l.ge") ||
    (
      al_equal(op, "l.lt") ||
      (
        al_equal(op, "l.le") ||
        (al_equal(op, "l.gt") || (al_equal(op, "l.eq") || al_equal(op, "l.ne")))
      )
    )
  );
}

/**
 * Check every instruction & terminator in `fn`: verify `vb` is used ONLY in `l.sar vb 3`, `cmp vb 8*m`, or `l.add vb 8*m`,
 * `add` result ONLY in `l.fix.word`, `fix.word` ONLY as arg `pidx` of self-call to `fname`, AND EVERY self-call in `fn`
 * has exact arity `np` with arg `pidx` in `fw-m` and ZERO self-`tailcall`s!
 */
// local
function xaAirR4ufAllSelfCallsOk(blks: readonly unknown[], b: bigint, nb: bigint, fname: unknown, pidx: bigint, np: bigint, fwM: unknown): unknown {
  if ((b >= nb)) {
    return true;
  } else {
    const blk = al_vec_ref(blks, b);
    const tm = xaAirBlkTerm(blk);
    const selfTc = (
      al_bool((!(tm === null))) &&
      (
        al_equal(al_str(xaAirTermOp(tm)), "tailcall") &&
        (
          pairp(xaAirTermArgs(tm)) &&
          (
            al_eq(xaAirVOpTag(head(xaAirTermArgs(tm))), sym("imm-sym")) &&
            al_equal(al_str(xaAirVOpArg1(head(xaAirTermArgs(tm)))), fname)
          )
        )
      )
    );
    if ((al_truthy(selfTc) ||
      (!(al_truthy(xaAirR4ufIvSelfCallsOk(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), fname, pidx, np, fwM)))))) {
      return null;
    } else {
      return xaAirR4ufAllSelfCallsOk(blks, al_wrap((b + 1n)), nb, fname, pidx, np, fwM);
    }
  }
}

// local
function xaAirR4ufIvSelfCallsOk(iv: readonly unknown[], i: bigint, n: bigint, fname: unknown, pidx: bigint, np: bigint, fwM: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    if ((al_equal(op, "call") &&
      pairp(as) &&
      al_eq(xaAirVOpTag(head(as)), sym("imm-sym")) &&
      al_equal(al_str(xaAirVOpArg1(head(as))), fname))) {
      const cargs = tail(as);
      if (((xaListLen(cargs) === np) &&
        al_eq(xaAirVOpTag(nth(pidx, cargs)), sym("var")) &&
        fwM.has(xaAirVOpArg1(nth(pidx, cargs))))) {
        return xaAirR4ufIvSelfCallsOk(iv, al_wrap((i + 1n)), n, fname, pidx, np, fwM);
      } else {
        return null;
      }
    } else {
      return xaAirR4ufIvSelfCallsOk(iv, al_wrap((i + 1n)), n, fname, pidx, np, fwM);
    }
  }
}

// local
function xaAirR4ufCheckVb(fn: unknown, blks: readonly unknown[], nb: bigint, fname: unknown, pidx: bigint, np: bigint, vb: unknown): unknown {
  const aRes = xaAirR4ufScanVb(blks, 0n, nb, vb, new Map(), new Map(), true);
  if (((!(al_truthy(nth(0n, aRes)))) || (!(al_truthy(xaAirR2uFactsCleanP(fn, blks, nth(2n, aRes))))))) {
    return null;
  } else {
    const addM = nth(1n, aRes);
    const fRes = xaAirR4ufScanAdds(blks, 0n, nb, addM, new Map(), true);
    if ((!al_truthy(head(fRes)))) {
      return null;
    } else {
      const fwM = tail(fRes);
      if ((al_truthy(xaAirR4ufScanFws(blks, 0n, nb, fname, pidx, fwM)) &&
        al_truthy(xaAirR4ufAllSelfCallsOk(blks, 0n, nb, fname, pidx, np, fwM)) &&
        al_truthy(xaAirR2uFactsCleanP(fn, blks, fwM)))) {
        return [addM, fwM];
      } else {
        return null;
      }
    }
  }
}

// local
function xaAirR4ufScanVb(blks: readonly unknown[], b: bigint, nb: bigint, vb: unknown, addM: unknown, sarM: unknown, ok: unknown): unknown {
  if (((!al_truthy(ok)) || (b >= nb))) {
    return [ok, addM, sarM];
  } else {
    const blk = al_vec_ref(blks, b);
    const tm = xaAirBlkTerm(blk);
    if (((!(tm === null)) && (xaAirR4CollectVarsOps(xaAirTermArgs(tm), new Map())).has(vb))) {
      return [null, addM, sarM];
    } else {
      const r = xaAirR4ufScanVbIv(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), vb, addM, sarM);
      return xaAirR4ufScanVb(blks, al_wrap((b + 1n)), nb, vb, nth(1n, r), nth(2n, r), nth(0n, r));
    }
  }
}

// local
function xaAirR4ufScanVbIv(iv: readonly unknown[], i: bigint, n: bigint, vb: unknown, addM: unknown, sarM: unknown): unknown {
  if ((i >= n)) {
    return [true, addM, sarM];
  } else {
    const ins = al_vec_ref(iv, i);
    const vs = xaAirR4InstVars(ins, new Map());
    if ((!vs.has(vb))) {
      return xaAirR4ufScanVbIv(iv, al_wrap((i + 1n)), n, vb, addM, sarM);
    } else {
      const op = al_str(xaAirInstOp(ins));
      const as = xaAirInstArgs(ins);
      const d = xaAirR4OneDst(ins);
      if ((al_equal(op, "l.sar") &&
        (!(d === null)) &&
        (xaAirInstFacts(ins) === null) &&
        (xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
        al_equal(xaAirVOpArg1(nth(0n, as)), vb) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
        al_equal(xaAirVOpArg1(nth(1n, as)), 3n))) {
        return xaAirR4ufScanVbIv(iv, al_wrap((i + 1n)), n, vb, addM, mapPut(sarM, d, true));
      } else if ((al_truthy(xaAirR4ufCmpOpP(op)) &&
        (!(d === null)) &&
        (xaAirInstFacts(ins) === null) &&
        (xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
        al_equal(xaAirVOpArg1(nth(0n, as)), vb) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))) &&
        al_truthy((() => {
          const m = xaAirVOpArg1(nth(1n, as));
          return (
            al_bool((m >= -1000000000000000n)) &&
            (al_bool((m <= 1000000000000000n)) && al_bool(((m & 7n) === 0n)))
          );
        })()))) {
        return xaAirR4ufScanVbIv(iv, al_wrap((i + 1n)), n, vb, addM, sarM);
      } else if ((al_equal(op, "l.add") &&
        (!(d === null)) &&
        (xaAirInstFacts(ins) === null) &&
        (xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
        al_equal(xaAirVOpArg1(nth(0n, as)), vb) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))) &&
        al_truthy((() => {
          const m = xaAirVOpArg1(nth(1n, as));
          return (al_bool((m >= -8192n)) && (al_bool((m <= 8192n)) && al_bool(((m & 7n) === 0n))));
        })()))) {
        return xaAirR4ufScanVbIv(iv, al_wrap((i + 1n)), n, vb, mapPut(addM, d, al_div(xaAirVOpArg1(nth(1n, as)), 8n)), sarM);
      } else {
        return [null, addM, sarM];
      }
    }
  }
}

// local
function xaAirR4ufScanAdds(blks: readonly unknown[], b: bigint, nb: bigint, addM: unknown, fwM: unknown, ok: unknown): unknown {
  if (((!al_truthy(ok)) || (b >= nb))) {
    return cons(ok, fwM);
  } else {
    const blk = al_vec_ref(blks, b);
    const tm = xaAirBlkTerm(blk);
    if (((!(tm === null)) &&
      al_truthy(xaAirR4jtOverlapP(mapKeys(addM), xaAirR4CollectVarsOps(xaAirTermArgs(tm), new Map()))))) {
      return cons(null, fwM);
    } else {
      const r = xaAirR4ufScanAddsIv(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), addM, fwM);
      return xaAirR4ufScanAdds(blks, al_wrap((b + 1n)), nb, addM, tail(r), head(r));
    }
  }
}

// local
function xaAirR4ufScanAddsIv(iv: readonly unknown[], i: bigint, n: bigint, addM: unknown, fwM: unknown): unknown {
  if ((i >= n)) {
    return cons(true, fwM);
  } else {
    const ins = al_vec_ref(iv, i);
    const vs = xaAirR4InstVars(ins, new Map());
    if ((!(al_truthy(xaAirR4jtOverlapP(mapKeys(addM), vs))))) {
      return xaAirR4ufScanAddsIv(iv, al_wrap((i + 1n)), n, addM, fwM);
    } else {
      const op = al_str(xaAirInstOp(ins));
      const as = xaAirInstArgs(ins);
      const d = xaAirR4OneDst(ins);
      if ((al_equal(op, "l.fix.word") &&
        (!(d === null)) &&
        (xaAirInstFacts(ins) === null) &&
        (xaListLen(as) === 1n) &&
        al_eq(xaAirVOpTag(head(as)), sym("var")) &&
        addM.has(xaAirVOpArg1(head(as))))) {
        return xaAirR4ufScanAddsIv(iv, al_wrap((i + 1n)), n, addM, mapPut(fwM, d, xaAirVOpArg1(head(as))));
      } else {
        return cons(null, fwM);
      }
    }
  }
}

// local
function xaAirR4ufScanFws(blks: readonly unknown[], b: bigint, nb: bigint, fname: unknown, pidx: bigint, fwM: unknown): unknown {
  if ((b >= nb)) {
    return true;
  } else {
    const blk = al_vec_ref(blks, b);
    const tm = xaAirBlkTerm(blk);
    if (((!(tm === null)) &&
      al_truthy(xaAirR4jtOverlapP(mapKeys(fwM), xaAirR4CollectVarsOps(xaAirTermArgs(tm), new Map()))))) {
      return null;
    } else if (al_truthy(xaAirR4ufScanFwsIv(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), fname, pidx, fwM))) {
      return xaAirR4ufScanFws(blks, al_wrap((b + 1n)), nb, fname, pidx, fwM);
    } else {
      return null;
    }
  }
}

// local
function xaAirR4ufScanFwsIv(iv: readonly unknown[], i: bigint, n: bigint, fname: unknown, pidx: bigint, fwM: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const ins = al_vec_ref(iv, i);
    const vs = xaAirR4InstVars(ins, new Map());
    if ((!(al_truthy(xaAirR4jtOverlapP(mapKeys(fwM), vs))))) {
      return xaAirR4ufScanFwsIv(iv, al_wrap((i + 1n)), n, fname, pidx, fwM);
    } else {
      const op = al_str(xaAirInstOp(ins));
      const as = xaAirInstArgs(ins);
      if ((al_equal(op, "call") &&
        pairp(as) &&
        al_eq(xaAirVOpTag(head(as)), sym("imm-sym")) &&
        al_equal(al_str(xaAirVOpArg1(head(as))), fname) &&
        (xaListLen(tail(as)) > pidx) &&
        al_eq(xaAirVOpTag(nth(pidx, tail(as))), sym("var")) &&
        fwM.has(xaAirVOpArg1(nth(pidx, tail(as)))) &&
        (!(al_truthy(xaAirR4jtOverlapP(mapKeys(fwM), xaAirR4CollectVarsOps(xaAirR4d2DropNth(tail(as), pidx, 0n, null), new Map()))))))) {
        return xaAirR4ufScanFwsIv(iv, al_wrap((i + 1n)), n, fname, pidx, fwM);
      } else {
        return null;
      }
    }
  }
}

// local
function xaAirR4ufMatchFn(allFns: unknown, fn: unknown, ptwM: unknown, badM: unknown): unknown {
  const nm = al_str(xaAirFnName(fn));
  const at = xaAirFnAttrs(fn);
  const ps = xaAirFnParams(fn);
  const np = xaListLen(ps);
  const blks = xaAirFnBlocks(fn);
  const nb = al_len(blks);
  if (((!ptwM.has(nm)) ||
    badM.has(nm) ||
    (!al_truthy(xaAirOptLoopEnabledP(fn))) ||
    al_truthy(xaAirVHasAttrP(at, "raw-mv")) ||
    al_truthy(xaAirVHasAttrP(at, "ffi-export")) ||
    al_truthy(xaAirR4dpHasAbiP(at)) ||
    (np < 2n) ||
    (!(al_truthy(xaAirR4NoRegP(blks, 0n, nb)))))) {
    return null;
  } else {
    const b0 = al_vec_ref(blks, 0n);
    const iv0 = xaAirBlkInsts(b0);
    const tm0 = xaAirBlkTerm(b0);
    const bi = xaAirFnBlkidx(fn);
    const predsM = nth(0n, xaAirOptBlksPri(blks, bi));
    const it = xaAirDbpInstTgtsBlks(blks, 0n, nb, new Map());
    const i0 = ((al_len(iv0) > 0n) ? al_vec_ref(iv0, 0n) : null);
    if (((i0 === null) ||
      pairp((predsM.get(0n) ?? null)) ||
      it.has(al_str(xaAirBlkName(b0))) ||
      (!(al_equal(al_str(xaAirInstOp(i0)), "l.val.bits"))) ||
      (!(xaAirInstFacts(i0) === null)) ||
      (!(xaListLen(xaAirInstArgs(i0)) === 1n)) ||
      (!(al_eq(xaAirVOpTag(head(xaAirInstArgs(i0))), sym("var")))))) {
      return null;
    } else {
      const pnm = xaAirVOpArg1(head(xaAirInstArgs(i0)));
      const vb = xaAirR4OneDst(i0);
      const pidx = xaAirR4spFindIvPos(ps, pnm, 0n);
      if (((pidx <= 0n) ||
        (vb === null) ||
        (!(al_truthy(xaAirR4ufParamSafeFixP(nth(pidx, ps))))) ||
        al_truthy(xaAirR4jpUsesOutsideP(blks, 0n, nb, 0n, new Map(), pnm)) ||
        al_truthy(xaAirR4jpIvUses(iv0, 1n, al_len(iv0), pnm)) ||
        ((!(tm0 === null)) && (xaAirR4CollectVarsOps(xaAirTermArgs(tm0), new Map())).has(pnm)) ||
        (!(al_truthy(xaAirR2uFactsCleanP(fn, blks, mapPut(mapPut(new Map(), pnm, true), vb, true))))) ||
        (!(al_truthy(xaAirR4dpCallersArityOk(allFns, nm, np, pidx, nm)))))) {
        return null;
      } else {
        const chk = xaAirR4ufCheckVb(fn, blks, nb, nm, pidx, np, vb);
        if (((chk === null) || (al_len(nth(1n, chk)) === 0n))) {
          return null;
        } else {
          return [pidx, pnm, vb, nth(0n, chk), nth(1n, chk), np];
        }
      }
    }
  }
}

/**
 * Rewrite `F` itself: change param `pidx` to `(pnm i64)`, drop `l.val.bits pnm`, replace `l.sar vb 3 -> pnm`,
 * `cmp vb 8*m -> cmp pnm m`, `l.add vb 8*m -> l.add pnm m`, drop `l.fix.word`, pass `add` dst directly in self-call!
 */
// local
function xaAirR4ufRwSelfIv(iv: readonly unknown[], i: bigint, n: bigint, fname: unknown, pidx: bigint, pnm: unknown, vb: unknown, addM: unknown, fwM: unknown, subM: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return cons(xaAirListToVec(reverse(acc)), subM);
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const d = xaAirR4OneDst(ins);
    if ((al_equal(op, "l.val.bits") && al_equal(d, vb))) {
      return xaAirR4ufRwSelfIv(iv, al_wrap((i + 1n)), n, fname, pidx, pnm, vb, addM, fwM, subM, acc);
    } else if ((al_equal(op, "l.sar") &&
      (!(d === null)) &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, as)), vb))) {
      return xaAirR4ufRwSelfIv(iv, al_wrap((i + 1n)), n, fname, pidx, pnm, vb, addM, fwM, mapPut(subM, d, [sym("var"), pnm]), acc);
    } else if ((al_truthy(xaAirR4ufCmpOpP(op)) &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, as)), vb))) {
      const ni = xaAirMkInst(
        xaAirInstDsts(ins),
        op,
        [[sym("var"), pnm], [sym("imm-i"), al_div(xaAirVOpArg1(nth(1n, as)), 8n)]],
        null,
        xaAirInstSrc(ins),
        xaAirInstAttrs(ins)
      );
      return xaAirR4ufRwSelfIv(iv, al_wrap((i + 1n)), n, fname, pidx, pnm, vb, addM, fwM, subM, cons(ni, acc));
    } else if ((al_equal(op, "l.add") && (!(d === null)) && addM.has(d))) {
      const ni = xaAirMkInst(
        xaAirInstDsts(ins),
        "l.add",
        [[sym("var"), pnm], [sym("imm-i"), (addM.get(d) ?? null)]],
        null,
        xaAirInstSrc(ins),
        xaAirInstAttrs(ins)
      );
      return xaAirR4ufRwSelfIv(iv, al_wrap((i + 1n)), n, fname, pidx, pnm, vb, addM, fwM, subM, cons(ni, acc));
    } else if ((al_equal(op, "l.fix.word") && (!(d === null)) && fwM.has(d))) {
      return xaAirR4ufRwSelfIv(iv, al_wrap((i + 1n)), n, fname, pidx, pnm, vb, addM, fwM, subM, acc);
    } else if ((al_equal(op, "call") &&
      pairp(as) &&
      al_eq(xaAirVOpTag(head(as)), sym("imm-sym")) &&
      al_equal(al_str(xaAirVOpArg1(head(as))), fname) &&
      (xaListLen(tail(as)) > pidx) &&
      al_eq(xaAirVOpTag(nth(pidx, tail(as))), sym("var")) &&
      fwM.has(xaAirVOpArg1(nth(pidx, tail(as)))))) {
      const aNm = (fwM.get(xaAirVOpArg1(nth(pidx, tail(as)))) ?? null);
      const cargs1 = xaAirR4ufSetNth(tail(as), pidx, [sym("var"), aNm], 0n, null);
      const ni = xaAirMkInst(
        xaAirInstDsts(ins),
        op,
        cons(head(as), cargs1),
        xaAirInstFacts(ins),
        xaAirInstSrc(ins),
        xaAirInstAttrs(ins)
      );
      return xaAirR4ufRwSelfIv(iv, al_wrap((i + 1n)), n, fname, pidx, pnm, vb, addM, fwM, subM, cons(ni, acc));
    } else {
      return xaAirR4ufRwSelfIv(iv, al_wrap((i + 1n)), n, fname, pidx, pnm, vb, addM, fwM, subM, cons(ins, acc));
    }
  }
}

// local
function xaAirR4ufSetNth(xs: unknown, k: bigint, nv: unknown, i: bigint, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((i === k)) {
    return xaAirR4ufSetNth(tail(xs), k, nv, al_wrap((i + 1n)), cons(nv, acc));
  } else {
    return xaAirR4ufSetNth(tail(xs), k, nv, al_wrap((i + 1n)), cons(head(xs), acc));
  }
}

// local
function xaAirR4ufRwSelfBlks(blks: readonly unknown[], b: bigint, nb: bigint, fname: unknown, pidx: bigint, pnm: unknown, vb: unknown, addM: unknown, fwM: unknown, ps1: unknown, subM: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return cons(xaAirListToVec(reverse(acc)), subM);
  } else {
    const blk = al_vec_ref(blks, b);
    const r = xaAirR4ufRwSelfIv(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), fname, pidx, pnm, vb, addM, fwM, subM, null);
    const ps = ((b === 0n) ? ps1 : xaAirBlkParams(blk));
    return xaAirR4ufRwSelfBlks(blks, al_wrap((b + 1n)), nb, fname, pidx, pnm, vb, addM, fwM, ps1, tail(r), cons(xaAirMkBlk(b, xaAirBlkName(blk), ps, head(r), xaAirBlkTerm(blk), xaAirBlkAttrs(blk)), acc));
  }
}

/** Rewrite external callers of `uf-m`: unbox arg `pidx` via `l.val.bits + l.sar 3` right before `call`/`tailcall`! */
// local
function xaAirR4ufRwCallerIv(iv: readonly unknown[], i: bigint, n: bigint, ufM: unknown, selfNm: unknown, vt: unknown, taken: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [(al_truthy(chg) ? xaAirListToVec(reverse(acc)) : iv), taken, chg];
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    if ((al_equal(op, "call") &&
      pairp(as) &&
      al_eq(xaAirVOpTag(head(as)), sym("imm-sym")) &&
      al_truthy((() => {
        const cnm = al_str(xaAirVOpArg1(head(as)));
        const sp = (ufM.get(cnm) ?? null);
        return (
          al_bool((!(sp === null))) &&
          (al_bool((!(al_equal(cnm, selfNm)))) && al_bool((xaListLen(tail(as)) === nth(5n, sp))))
        );
      })()))) {
      const sp = (ufM.get(al_str(xaAirVOpArg1(head(as)))) ?? null);
      const pidx = nth(0n, sp);
      const ak = nth(pidx, tail(as));
      const vb = xaAirOptLoopFreshBlk("_r4ufb_", "", i, vt, taken);
      const us = xaAirOptLoopFreshBlk("_r4ufs_", "", i, vt, mapPut(taken, vb, true));
      const iVb = xaAirMkInst([[vb, "i64"]], "l.val.bits", [ak], null, null, null);
      const iUs = xaAirMkInst([[us, "i64"]], "l.sar", [[sym("var"), vb], [sym("imm-i"), 3n]], null, null, null);
      const ni = xaAirMkInst(
        xaAirInstDsts(ins),
        op,
        cons(head(as), xaAirR4ufSetNth(tail(as), pidx, [sym("var"), us], 0n, null)),
        xaAirInstFacts(ins),
        xaAirInstSrc(ins),
        xaAirInstAttrs(ins)
      );
      return xaAirR4ufRwCallerIv(iv, al_wrap((i + 1n)), n, ufM, selfNm, vt, mapPut(mapPut(taken, vb, true), us, true), cons(ni, cons(iUs, cons(iVb, acc))), true);
    } else {
      return xaAirR4ufRwCallerIv(iv, al_wrap((i + 1n)), n, ufM, selfNm, vt, taken, cons(ins, acc), chg);
    }
  }
}

// local
function xaAirR4ufRwCallerBlks(blks: readonly unknown[], b: bigint, nb: bigint, ufM: unknown, selfNm: unknown, vt: unknown, taken: unknown, acc: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return cons((al_truthy(chg) ? xaAirListToVec(reverse(acc)) : blks), chg);
  } else {
    const blk = al_vec_ref(blks, b);
    const tm = xaAirBlkTerm(blk);
    const r = xaAirR4ufRwCallerIv(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), ufM, selfNm, vt, taken, null, null);
    const tHit = (
      (!(tm === null))
        ? (
          al_equal(al_str(xaAirTermOp(tm)), "tailcall")
            ? (
              pairp(xaAirTermArgs(tm))
                ? (
                  al_eq(xaAirVOpTag(head(xaAirTermArgs(tm))), sym("imm-sym"))
                    ? (() => {
                      const cnm = al_str(xaAirVOpArg1(head(xaAirTermArgs(tm))));
                      const sp = (ufM.get(cnm) ?? null);
                      return (
                        al_bool((!(sp === null))) &&
                        (
                          al_bool((!(al_equal(cnm, selfNm)))) &&
                          al_bool((xaListLen(tail(xaAirTermArgs(tm))) === nth(5n, sp)))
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
    if ((!al_truthy(tHit))) {
      return xaAirR4ufRwCallerBlks(blks, al_wrap((b + 1n)), nb, ufM, selfNm, vt, nth(1n, r), cons(
        (
          al_truthy(nth(2n, r))
            ? xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), nth(0n, r), tm, xaAirBlkAttrs(blk))
            : blk
        ),
        acc
      ), (al_truthy(chg) ? chg : nth(2n, r)));
    } else {
      const tas = xaAirTermArgs(tm);
      const sp = (ufM.get(al_str(xaAirVOpArg1(head(tas)))) ?? null);
      const pidx = nth(0n, sp);
      const ak = nth(pidx, tail(tas));
      const tk1 = nth(1n, r);
      const vb = xaAirOptLoopFreshBlk("_r4ufb_", "", al_wrap((b + 1000n)), vt, tk1);
      const us = xaAirOptLoopFreshBlk("_r4ufs_", "", al_wrap((b + 1000n)), vt, mapPut(tk1, vb, true));
      const iVb = xaAirMkInst([[vb, "i64"]], "l.val.bits", [ak], null, null, null);
      const iUs = xaAirMkInst([[us, "i64"]], "l.sar", [[sym("var"), vb], [sym("imm-i"), 3n]], null, null, null);
      const iv1 = xaAirListToVec(xaAppendFast(reverse(xaAirOptGvnPrefix(nth(0n, r), 0n, al_len(nth(0n, r)), null)), [iVb, iUs]));
      const tm1 = xaAirMkTerm(
        "tailcall",
        cons(head(tas), xaAirR4ufSetNth(tail(tas), pidx, [sym("var"), us], 0n, null)),
        xaAirTermSrc(tm),
        xaAirTermAttrs(tm)
      );
      return xaAirR4ufRwCallerBlks(blks, al_wrap((b + 1n)), nb, ufM, selfNm, vt, mapPut(mapPut(tk1, vb, true), us, true), cons(xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), iv1, tm1, xaAirBlkAttrs(blk)), acc), true);
    }
  }
}

// local
function xaAirR4ufCollect(allFns: unknown, fns: unknown, ptwM: unknown, badM: unknown, m: unknown): unknown {
  if ((fns === null)) {
    return m;
  } else {
    const fn = head(fns);
    const sp = xaAirR4ufMatchFn(allFns, fn, ptwM, badM);
    return xaAirR4ufCollect(allFns, tail(fns), ptwM, badM, ((sp === null) ? m : mapPut(m, al_str(xaAirFnName(fn)), sp)));
  }
}

// local
function xaAirR4ufMapFns(fns: unknown, ufM: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    const fn = head(fns);
    const nm = al_str(xaAirFnName(fn));
    const sp = (ufM.get(nm) ?? null);
    const f1 = (
      (sp === null)
        ? fn
        : (() => {
          const pidx = nth(0n, sp);
          const pnm = nth(1n, sp);
          const vb = nth(2n, sp);
          const addM = nth(3n, sp);
          const fwM = nth(4n, sp);
          const ps1 = xaAirR4ufSetNth(xaAirFnParams(fn), pidx, [pnm, "i64"], 0n, null);
          const blks = xaAirFnBlocks(fn);
          const nb = al_len(blks);
          const r = xaAirR4ufRwSelfBlks(blks, 0n, nb, nm, pidx, pnm, vb, addM, fwM, ps1, new Map(), null);
          const b1 = head(r);
          const subM = tail(r);
          const b2 = ((al_len(subM) === 0n) ? b1 : xaAirR4ssSubBlks(b1, 0n, nb, subM, null));
          const nf = xaAirMkFn(
            xaAirFnName(fn),
            ps1,
            xaAirFnRets(fn),
            xaAirFnEffects(fn),
            xaAirFnCaps(fn),
            b2,
            new Map(),
            null,
            new Map(),
            xaAirFnAttrs(fn)
          );
          return xaAirOptLFnCore(xaAirOptRebuildFn(nf, b2));
        })()
    );
    const blks2 = xaAirFnBlocks(f1);
    const cr = xaAirR4ufRwCallerBlks(blks2, 0n, al_len(blks2), ufM, nm, xaAirFnValtbl(f1), new Map(), null, null);
    const f2 = (al_truthy(tail(cr)) ? xaAirOptLFnCore(xaAirOptRebuildFn(f1, head(cr))) : f1);
    return xaAirR4ufMapFns(tail(fns), ufM, cons(f2, acc));
  }
}

export function xaAirOptR4UnboxFixParamFns(fns: unknown): unknown {
  const ptwM = xaAirR3PtwTwinsMap(fns);
  const badM = xaAirR4dpCollectBad(fns, new Map());
  const ufM = xaAirR4ufCollect(fns, fns, ptwM, badM, new Map());
  if ((al_len(ufM) === 0n)) {
    return fns;
  } else {
    return xaAirR4ufMapFns(fns, ufM, null);
  }
}

export function xaAirOptR4PostMod(fns: unknown): unknown {
  return xaAirOptR5PostMod(xaAirOptR4UnboxFixParamFns(xaAirOptR4PtwDeadRetFns(xaAirOptR4SpecRecD2Fns(fns))));
}

/** True when block `b` is tagged `cold` or `pwf-cold`, or is dominated inside the loop (below `h`) by such a block. */
export function xaAirOptLoopLsrColdDomP(b: bigint, h: bigint, blocks: unknown, idom: unknown, fuel: bigint): unknown {
  const at = xaAirBlkAttrs(al_vec_ref(blocks, b));
  const p = (idom.get(b) ?? null);
  if ((al_truthy(xaAirOptLicmTagP(at, "cold")) || al_truthy(xaAirOptLicmTagP(at, "pwf-cold")))) {
    return true;
  } else if (((b === h) || (fuel <= 0n) || (p === null) || (p === b))) {
    return null;
  } else {
    return xaAirOptLoopLsrColdDomP(p, h, blocks, idom, al_wrap((fuel - 1n)));
  }
}

/** Block/inst scan rejecting `handler` blocks and `h.catch.enter`/`h.arena.{enter,exit}` ops (disables cold safepoints). */
export function xaAirOptLoopLsrCspScan(blocks: unknown, b: bigint, nb: bigint, i: bigint, insts: unknown, ni: bigint): unknown {
  if ((i < ni)) {
    const op = xaAirOptLicmOpstr(xaAirInstOp(al_vec_ref(insts, i)));
    return (
      (!(al_equal(op, "h.catch.enter") || al_equal(op, "h.arena.enter") || al_equal(op, "h.arena.exit")))
        ? xaAirOptLoopLsrCspScan(blocks, b, nb, al_wrap((i + 1n)), insts, ni)
        : null
    );
  } else if ((b >= nb)) {
    return true;
  } else {
    const blk = al_vec_ref(blocks, b);
    const is = xaAirBlkInsts(blk);
    return (
      (!(al_truthy(xaAirOptLicmTagP(xaAirBlkAttrs(blk), "handler"))))
        ? xaAirOptLoopLsrCspScan(blocks, al_wrap((b + 1n)), nb, 0n, is, al_len(is))
        : null
    );
  }
}

/** Bit position (bits 0..7) of one x86-64 caller-saved GPR in `rax/rcx/rdx/rsi/rdi/r8/r9/r10`, or 0 for non-GPR/reserved. */
// local
function xaAirOptLoopLsrRegBit(r: unknown): bigint {
  if (al_equal(r, "rax")) {
    return 1n;
  } else if (al_equal(r, "rcx")) {
    return 2n;
  } else if (al_equal(r, "rdx")) {
    return 4n;
  } else if (al_equal(r, "rsi")) {
    return 8n;
  } else if (al_equal(r, "rdi")) {
    return 16n;
  } else if (al_equal(r, "r8")) {
    return 32n;
  } else if (al_equal(r, "r9")) {
    return 64n;
  } else if (al_equal(r, "r10")) {
    return 128n;
  } else {
    return 0n;
  }
}

/** Union bitmask (0..255) of caller-saved GPRs in register list `rs` (`'all` means all 8 caller-saved GPRs). */
// local
function xaAirOptLoopLsrRegsMask(rs: unknown, m: bigint): bigint {
  if (al_eq(rs, sym("all"))) {
    return 255n;
  } else if (((rs === null) || (m === 255n))) {
    return m;
  } else {
    return xaAirOptLoopLsrRegsMask(tail(rs), (m | xaAirOptLoopLsrRegBit(head(rs))));
  }
}

/** Popcount of an 8-bit caller-saved GPR clobber bitmask (0..8). */
// local
function xaAirOptLoopLsrPop8(m: bigint, acc: bigint): bigint {
  if ((m === 0n)) {
    return acc;
  } else {
    return xaAirOptLoopLsrPop8((m & al_wrap((m - 1n))), al_wrap((acc + 1n)));
  }
}

/**
 * Caller-saved GPR clobber bitmask (0..255) for `ins` derived from x86-64 backend constraints; `csp-here` applies
 * only in `cold` blocks of CSP-eligible functions.
 */
export function xaAirOptLoopLsrInstClobMask(ins: unknown, cspHere: unknown): bigint {
  const op = xaAirOptLicmOpstr(xaAirInstOp(ins));
  const ln = al_len(op);
  const c0 = ((ln > 0n) ? al_at(op, 0n) : 0n);
  if ((c0 === 108n)) {
    const c2 = ((ln > 2n) ? al_at(op, 2n) : 0n);
    if (((c2 === 105n) &&
      al_equal(op, "l.isa") &&
      al_truthy((() => {
        const ka = xaAirVGetAttr(xaAirInstAttrs(ins), "isa");
        return (pairp(ka) && (al_equal(tail(ka), "a64-hvc0") || al_equal(tail(ka), "a64-smc0")));
      })()))) {
      return 255n;
    } else {
      return xaAirOptLoopLsrRegsMask(xaBeX64MirLClobbers(op, c2, xaAirInstArgs(ins), sym("all")), 0n);
    }
  } else if ((c0 === 118n)) {
    return 0n;
  } else if ((c0 === 104n)) {
    const info = xaAirOpInfo(op);
    if (((info === null) || (!((nth(5n, info) & 497n) === 0n)))) {
      return 255n;
    } else {
      return 0n;
    }
  } else if ((c0 === 99n)) {
    if ((al_equal(op, "call.ext") || al_equal(op, "call.ext.raw") || al_equal(op, "call.clo"))) {
      return 255n;
    } else if (al_equal(op, "call.rt")) {
      const as = xaAirInstArgs(ins);
      const nm = xaAirVCalleeName(as);
      const na = xaListLen(as);
      const nd = xaListLen(xaAirInstDsts(ins));
      if ((al_equal(nm, "rt_w1d_hash_seed") && (na === 1n) && (nd === 1n))) {
        return 0n;
      } else if (((al_equal(nm, "rt_w1d_in_nursery") || al_equal(nm, "rt_w1d_vec_writable")) &&
        (na === 2n) &&
        (nd === 1n))) {
        return 128n;
      } else if ((al_truthy(cspHere) &&
        (!(stringp(nm) && al_truthy(xaBeX64RtNogcP(nm)))) &&
        (!(al_truthy(xaAirOptLDpNogcCallP(op, xaAirInstAttrs(ins))))))) {
        return 0n;
      } else {
        return 255n;
      }
    } else if ((al_truthy(cspHere) && (al_equal(op, "call") || al_equal(op, "call.u")))) {
      return 0n;
    } else {
      return 255n;
    }
  } else {
    return 255n;
  }
}

/** Distinct caller-saved GPR clobber count (0..8) from the union of clobbered registers across `bids`. */
export function xaAirOptLoopLsrClob(bids: unknown, fn: unknown, blocks: unknown, csp: unknown, mask: bigint, i: bigint, insts: unknown, ni: bigint, cspHere: unknown): bigint {
  if ((mask === 255n)) {
    return 8n;
  } else if ((i < ni)) {
    return xaAirOptLoopLsrClob(bids, fn, blocks, csp, (mask | xaAirOptLoopLsrInstClobMask(al_vec_ref(insts, i), cspHere)), al_wrap((i + 1n)), insts, ni, cspHere);
  } else if ((bids === null)) {
    return xaAirOptLoopLsrPop8(mask, 0n);
  } else {
    const blk = al_vec_ref(blocks, head(bids));
    const dc = xaAirOptLicmTagP(xaAirBlkAttrs(blk), "cold");
    const fa = xaAirFnAttrs(fn);
    const is = xaAirBlkInsts(blk);
    const csp1 = (
      (al_truthy(dc) && al_eq(csp, sym("unk")))
        ? (
          (!(al_truthy(xaAirOptLicmTagP(fa, "isr"))))
            ? (
              (!(al_truthy(xaAirOptLicmTagP(fa, "acr-preempt"))))
                ? xaAirOptLoopLsrCspScan(blocks, 0n, al_len(blocks), 0n, null, 0n)
                : null
            )
            : null
        )
        : csp
    );
    return xaAirOptLoopLsrClob(tail(bids), fn, blocks, csp1, mask, 0n, is, al_len(is), (al_truthy(dc) ? csp1 : null));
  }
}

/** Number of `'gp`-class header parameters in `ps` (excludes FP, SIMD, and `b1`). */
export function xaAirOptLoopLsrHdrGp(ps: unknown, n: bigint): bigint {
  if ((ps === null)) {
    return n;
  } else {
    return xaAirOptLoopLsrHdrGp(tail(ps), (al_eq(xaAirOptLicmRclass(nth(1n, head(ps))), sym("gp")) ? al_wrap((n + 1n)) : n));
  }
}

/** Unwraps free copy/re-tag/refine aliases (`l.val.bits`, `l.fix.word`, `l.copy`, `h.refine`) up to 8 hops. */
export function xaAirOptLoopLsrCanonVar(vn: unknown, fx_2: unknown, d: bigint): unknown {
  const ins = ((d >= 8n) ? null : xaAirOptLoopDef(vn, fx_2));
  if ((ins === null)) {
    return vn;
  } else {
    const op = xaAirOptLicmOpstr(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    if ((pairp(as) &&
      al_truthy(xaAirOptLicmVarP(head(as))) &&
      (al_equal(op, "l.val.bits") ||
        al_equal(op, "l.fix.word") ||
        al_equal(op, "l.copy") ||
        al_equal(op, "h.refine")))) {
      return xaAirOptLoopLsrCanonVar(nth(1n, head(as)), fx_2, al_wrap((d + 1n)));
    } else {
      return vn;
    }
  }
}

/** True when `ins` defines a cheap rematerializable constant that does not permanently pin an invariant GPR. */
export function xaAirOptLoopLsrRematP(ins: unknown): unknown {
  return (
    (!(ins === null))
      ? (() => {
        const op = xaAirOptLicmOpstr(xaAirInstOp(ins));
        const as = xaAirInstArgs(ins);
        return al_or(
          (
            al_equal(op, "h.const")
              ? (
                pairp(as)
                  ? (
                    pairp(head(as))
                      ? (() => {
                        const tg = head(head(as));
                        return (
                          al_eq(tg, sym("imm-nil")) ||
                          (
                            al_eq(tg, sym("imm-t")) ||
                            (
                              al_eq(tg, sym("imm-i")) &&
                              (
                                numberp(nth(1n, head(as))) &&
                                (al_bool((nth(1n, head(as)) >= -268435456n)) && al_bool((nth(1n, head(as)) < 268435456n)))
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
          ),
          () => (al_equal(op, "l.add") ? xaAirOptLicmNoVarsP(as) : null)
        );
      })()
      : null
  );
}

/** Collects successor block IDs referenced by `ops` (`blk-ref` and `sw-arm` targets) into `(seen . acc)`. */
// local
function xaAirOptLoopLsrSuccsOps(ops: unknown, blkidx: unknown, seen: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return cons(seen, acc);
  } else {
    const a = head(ops);
    const bn = ((pairp(a) && al_eq(head(a), sym("blk-ref"))) ? nth(1n, a) : ((pairp(a) &&
      al_eq(head(a), sym("sw-arm")) &&
      pairp(nth(2n, a)) &&
      al_eq(head(nth(2n, a)), sym("blk-ref"))) ? nth(1n, nth(2n, a)) : null));
    const tid = ((bn === null) ? null : (blkidx.get(bn) ?? null));
    if ((numberp(tid) && (!seen.has(tid)))) {
      return xaAirOptLoopLsrSuccsOps(tail(ops), blkidx, mapPut(seen, tid, true), cons(tid, acc));
    } else {
      return xaAirOptLoopLsrSuccsOps(tail(ops), blkidx, seen, acc);
    }
  }
}

/** Collects all CFG successor IDs of block `blk` (both terminator targets and abnormal instruction `blk-ref` targets). */
// local
function xaAirOptLoopLsrBlkSuccs(blk: unknown, blkidx: unknown, i: bigint, insts: readonly unknown[], ni: bigint, seen: unknown, acc: unknown): unknown {
  if ((i < ni)) {
    const r = xaAirOptLoopLsrSuccsOps(xaAirInstArgs(al_vec_ref(insts, i)), blkidx, seen, acc);
    return xaAirOptLoopLsrBlkSuccs(blk, blkidx, al_wrap((i + 1n)), insts, ni, head(r), tail(r));
  } else {
    const tm = xaAirBlkTerm(blk);
    if ((tm === null)) {
      return acc;
    } else {
      return tail(xaAirOptLoopLsrSuccsOps(xaAirTermArgs(tm), blkidx, seen, acc));
    }
  }
}

/** Prepends unvisited successors `ss` to `wl` and marks them in `reach`, returning `(wl . reach)`. */
// local
function xaAirOptLoopLsrAddUnseen(ss: unknown, wl: unknown, reach: unknown): unknown {
  if ((ss === null)) {
    return cons(wl, reach);
  } else if (reach.has(head(ss))) {
    return xaAirOptLoopLsrAddUnseen(tail(ss), wl, reach);
  } else {
    return xaAirOptLoopLsrAddUnseen(tail(ss), cons(head(ss), wl), mapPut(reach, head(ss), true));
  }
}

/** Collects blocks reachable from header `h` up to `cap`, returning `(reach . succ-m)` or nil on cap overflow. */
// local
function xaAirOptLoopLsrReach(wl: unknown, blocks: unknown, blkidx: unknown, reach: unknown, succM: unknown, cap: bigint): unknown {
  if ((al_len(reach) > cap)) {
    return null;
  } else if ((wl === null)) {
    return cons(reach, succM);
  } else {
    const b = head(wl);
    const blk = al_vec_ref(blocks, b);
    const is = xaAirBlkInsts(blk);
    const ss = xaAirOptLoopLsrBlkSuccs(blk, blkidx, 0n, is, al_len(is), new Map(), null);
    const pr = xaAirOptLoopLsrAddUnseen(ss, tail(wl), reach);
    return xaAirOptLoopLsrReach(head(pr), blocks, blkidx, tail(pr), mapPut(succM, b, ss), cap);
  }
}

/** Filters `rpo` to blocks in `reach`, reversing into reverse-RPO order. */
// local
function xaAirOptLoopLsrRevReach(rpo: unknown, reach: unknown, acc: unknown): unknown {
  if ((rpo === null)) {
    return acc;
  } else if (reach.has(head(rpo))) {
    return xaAirOptLoopLsrRevReach(tail(rpo), reach, cons(head(rpo), acc));
  } else {
    return xaAirOptLoopLsrRevReach(tail(rpo), reach, acc);
  }
}

/** Records upward-exposed `'var` reads from `ops` (including `blk-ref`/`sw-arm` edge args) not in `defs`. */
// local
function xaAirOptLoopLsrOpsUses(ops: unknown, defs: unknown, uses: unknown): unknown {
  if ((ops === null)) {
    return uses;
  } else {
    const a = head(ops);
    if (al_truthy(xaAirOptLicmVarP(a))) {
      const vn = nth(1n, a);
      return xaAirOptLoopLsrOpsUses(tail(ops), defs, ((defs.has(vn) || uses.has(vn)) ? uses : mapPut(uses, vn, true)));
    } else if ((pairp(a) && al_eq(head(a), sym("blk-ref")))) {
      return xaAirOptLoopLsrOpsUses(xaAppendFast(nth(2n, a), tail(ops)), defs, uses);
    } else if ((pairp(a) &&
      al_eq(head(a), sym("sw-arm")) &&
      pairp(nth(2n, a)) &&
      al_eq(head(nth(2n, a)), sym("blk-ref")))) {
      return xaAirOptLoopLsrOpsUses(xaAppendFast(nth(2n, nth(2n, a)), tail(ops)), defs, uses);
    } else {
      return xaAirOptLoopLsrOpsUses(tail(ops), defs, uses);
    }
  }
}

/** Scans `insts[i..ni)` forward, recording upward-exposed reads in `uses` and definitions in `defs`. */
// local
function xaAirOptLoopLsrBlkUd(insts: readonly unknown[], i: bigint, ni: bigint, uses: unknown, defs: unknown): unknown {
  if ((i >= ni)) {
    return cons(uses, defs);
  } else {
    const ins = al_vec_ref(insts, i);
    const u1 = xaAirOptLoopLsrOpsUses(xaAirInstArgs(ins), defs, uses);
    const d1 = xaAirOptLicmNameSet(xaAirOptLicmDstList(xaAirInstDsts(ins), null), defs);
    return xaAirOptLoopLsrBlkUd(insts, al_wrap((i + 1n)), ni, u1, d1);
  }
}

/** Builds `(uses . defs)` map for every block in `rbids` (params in `defs`, terminator/exit edge args in `uses`). */
// local
function xaAirOptLoopLsrUdMap(rbids: unknown, blocks: unknown, acc: unknown): unknown {
  if ((rbids === null)) {
    return acc;
  } else {
    const b = head(rbids);
    const blk = al_vec_ref(blocks, b);
    const is = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const pd = xaAirOptLicmNameSet(xaAirOptLicmDstList(xaAirBlkParams(blk), null), new Map());
    const ud = xaAirOptLoopLsrBlkUd(is, 0n, al_len(is), new Map(), pd);
    const u2 = ((tm === null) ? head(ud) : xaAirOptLoopLsrOpsUses(xaAirTermArgs(tm), tail(ud), head(ud)));
    return xaAirOptLoopLsrUdMap(tail(rbids), blocks, mapPut(acc, b, cons(u2, tail(ud))));
  }
}

/** Unions `lin[s] \ defs` for every successor `s` in `ss` into `acc`. */
// local
function xaAirOptLoopLsrSuccsIn(ss: unknown, lin: unknown, defs: unknown, acc: unknown): unknown {
  if ((ss === null)) {
    return acc;
  } else {
    const li = (lin.get(head(ss)) ?? null);
    return xaAirOptLoopLsrSuccsIn(tail(ss), lin, defs, ((li === null) ? acc : xaAirOptLicmLvUnion(mapKeys(li), li, defs, acc)));
  }
}

/** One backward CFG liveness pass over `rbids`: `lin[b] = uses[b] U ((U_{s in succs[b]} lin[s]) \ defs[b])`. */
// local
function xaAirOptLoopLsrLivePass(rbids: unknown, udM: unknown, succM: unknown, lin: unknown, chg: unknown): unknown {
  if ((rbids === null)) {
    return cons(lin, chg);
  } else {
    const b = head(rbids);
    const ud = (udM.get(b) ?? null);
    const old = (lin.get(b) ?? null);
    const in1 = xaAirOptLoopLsrSuccsIn((succM.get(b) ?? null), lin, tail(ud), head(ud));
    const grew = (al_bool((old === null)) || al_bool((!(al_len(in1) === al_len(old)))));
    return xaAirOptLoopLsrLivePass(tail(rbids), udM, succM, mapPut(lin, b, in1), (al_truthy(chg) ? chg : grew));
  }
}

/** Iterates backward CFG liveness to a fixpoint over `rbids` (returns nil if cap `lim` is exceeded). */
// local
function xaAirOptLoopLsrLiveFix(rbids: unknown, udM: unknown, succM: unknown, lin: unknown, k: bigint, lim: bigint): unknown {
  const r = xaAirOptLoopLsrLivePass(rbids, udM, succM, lin, null);
  if ((!al_truthy(tail(r)))) {
    return head(r);
  } else if ((k >= lim)) {
    return null;
  } else {
    return xaAirOptLoopLsrLiveFix(rbids, udM, succM, head(r), al_wrap((k + 1n)), lim);
  }
}

/** Counts distinct canonicalized non-rematerializable `'gp` values in `ks` defined outside loop `lp`. */
// local
function xaAirOptLoopLsrCountGp(ks: unknown, lp: unknown, fx_2: unknown, inv: unknown): bigint {
  if ((ks === null)) {
    return al_len(inv);
  } else {
    const u = xaAirOptLoopLsrCanonVar(head(ks), fx_2, 0n);
    const vt = al_vec_ref(fx_2, 2n);
    const st = (
      ((!inv.has(u)) && al_eq(xaAirOptLicmRclass(xaAirOptLicmTypeOf(u, vt)), sym("gp")))
        ? xaAirOptLicmSite(u, vt, al_vec_ref(fx_2, 0n))
        : null
    );
    const add = (
      pairp(st) &&
      (
        al_bool((!((al_vec_ref(lp, 1n)).has(nth(0n, st))))) &&
        al_bool((!(al_truthy(xaAirOptLoopLsrRematP(nth(1n, st))))))
      )
    );
    return xaAirOptLoopLsrCountGp(tail(ks), lp, fx_2, (al_truthy(add) ? mapPut(inv, u, true) : inv));
  }
}

/**
 * Counts distinct meaningful `'gp` values live-through loop `lp` (live-in at header `h` via CFG liveness).
 * Fails closed to 8 if the reachable CFG exceeds the liveness budget.
 */
export function xaAirOptLoopLsrInvGp(lp: unknown, fx_2: unknown): bigint {
  const h = al_vec_ref(lp, 0n);
  const blocks = al_vec_ref(fx_2, 0n);
  const blkidx = al_vec_ref(fx_2, 1n);
  const rr = xaAirOptLoopLsrReach([h], blocks, blkidx, mapPut(new Map(), h, true), new Map(), 512n);
  if ((rr === null)) {
    return 8n;
  } else {
    const rb0 = xaAirOptLoopLsrRevReach(al_vec_ref(fx_2, 4n), head(rr), null);
    const rbids = ((xaListLen(rb0) === al_len(head(rr))) ? rb0 : mapKeys(head(rr)));
    const udM = xaAirOptLoopLsrUdMap(rbids, blocks, new Map());
    const lin = xaAirOptLoopLsrLiveFix(rbids, udM, tail(rr), new Map(), 0n, 32n);
    if ((lin === null)) {
      return 8n;
    } else {
      const lh = (lin.get(h) ?? null);
      if ((lh === null)) {
        return 0n;
      } else {
        return xaAirOptLoopLsrCountGp(mapKeys(lh), lp, fx_2, new Map());
      }
    }
  }
}

/** Applies `xa-air-m4b-opt-l-fn-pre` to each function in `fns` (used by `xa-air-opt-ptw-order-dump`). */
// local
function xaAirOptR4M4bPreLoop(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    return xaAirOptR4M4bPreLoop(tail(fns), cons(xaAirM4bOptLFnPre(head(fns)), acc));
  }
}

/** Applies `xa-air-m4b-opt-l-fn-post-ro` to each function in `fns` (used by `xa-air-opt-ptw-order-dump`). */
// local
function xaAirOptR4M4bPostLoop(fns: unknown, roFns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    return xaAirOptR4M4bPostLoop(tail(fns), roFns, cons(xaAirM4bOptLFnPostRo(head(fns), roFns), acc));
  }
}

/**
 * Debugging entry (`alien-compiler --call xa-air-opt-ptw-order-dump --file-arg f.air`): dumps `(std-pre m4b-pre std-post m4b-post)`
 * printed AIR-L strings to verify shift-factoring pass order and parity across both the standard and M4b pipelines.
 */
export function xaAirOptPtwOrderDump(src: unknown): unknown {
  const pr = xaAirParseStr(src);
  if (al_truthy(xaAirErrP(pr))) {
    return tail(pr);
  } else {
    const m = tail(pr);
    const nm = xaAirModName(m);
    const md = xaAirModData(m);
    const at = xaAirModAttrs(m);
    const fns0 = xaAirOptKdModPass(xaAirModFuncs(m), md);
    const sp = xaAirOptLFnsPreLoop(fns0, null);
    const mp = xaAirOptR4M4bPreLoop(fns0, null);
    const so = xaAirPtwPostFnsData(xaAirPtwModPassSafe(sp, md), md);
    const m0 = xaAirIpaSvnmPromoteX64(xaAirOptLInlineRoLoopFns(xaAirIpaLenRangeLMod(xaAirPtwModPassSafe(mp, md), md)));
    const mo = xaAirOptR2PostMod(xaAirOptLInlineStraightMod(xaAirOptR4M4bPostLoop(m0, xaAirPwfRoFns(m0, new Map()), null)));
    return [
      xaAirPrintMod(xaAirMkMod(nm, md, sp, at)),
      xaAirPrintMod(xaAirMkMod(nm, md, mp, at)),
      xaAirPrintMod(xaAirMkMod(nm, md, so, at)),
      xaAirPrintMod(xaAirMkMod(nm, md, mo, at))
    ];
  }
}

