// [Alien pure view (ts) | 135 fns, 0 structs | 0 effectful]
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
function al_div(a: any, b: any): any { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Transitive operand lookup in `sub-m` (prevents multi-hop chains to deleted SSA defs). */
// local
function xaAirR5ResolveSub(op: unknown, subM: unknown, fuel: bigint): unknown {
  if (((fuel <= 0n) || (!(al_eq(xaAirVOpTag(op), sym("var")))))) {
    return op;
  } else {
    const v = xaAirVOpArg1(op);
    if (subM.has(v)) {
      return xaAirR5ResolveSub((subM.get(v) ?? null), subM, al_wrap((fuel - 1n)));
    } else {
      return op;
    }
  }
}

/** Apply `sub-m` across all instructions and terminators of `blocks`. */
// local
function xaAirR5SubBlks(blocks: readonly unknown[], b: bigint, nb: bigint, subM: unknown, acc: unknown): unknown {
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
    return xaAirR5SubBlks(blocks, al_wrap((b + 1n)), nb, subM, cons(xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), iv1, tm1, xaAirBlkAttrs(blk)), acc));
  }
}

// local
function xaAirR5caScanIv(vt: unknown, iv: readonly unknown[], i: bigint, n: bigint, sxM: unknown, trM: unknown, acM: unknown): unknown {
  if ((i >= n)) {
    return [sxM, trM, acM];
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const d = xaAirR4OneDst(ins);
    if ((d === null)) {
      return xaAirR5caScanIv(vt, iv, al_wrap((i + 1n)), n, sxM, trM, acM);
    } else {
      const sx1 = (
        (al_equal(op, "l.sext") &&
          (xaListLen(as) === 2n) &&
          al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
          al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i64") &&
          al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
          al_equal(al_str(xaAirVOpType(nth(1n, as), vt)), "i32"))
          ? mapPut(sxM, d, xaAirVOpArg1(nth(1n, as)))
          : sxM
      );
      const tr1 = (
        (al_equal(op, "l.trunc") &&
          (xaListLen(as) === 2n) &&
          al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
          al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i32") &&
          al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
          al_equal(al_str(xaAirVOpType(nth(1n, as), vt)), "i64"))
          ? mapPut(trM, d, xaAirVOpArg1(nth(1n, as)))
          : trM
      );
      const ac1 = (
        (al_equal(op, "l.add") &&
          (xaListLen(as) === 2n) &&
          al_equal(al_str(xaAirVDstType(head(xaAirInstDsts(ins)))), "i64"))
          ? (() => {
            const p0 = nth(0n, as);
            const p1 = nth(1n, as);
            if ((al_eq(xaAirVOpTag(p0), sym("var")) &&
              al_eq(xaAirVOpTag(p1), sym("imm-i")) &&
              al_truthy(xaAirS3FixnumP(xaAirVOpArg1(p1))) &&
              (xaAirVOpArg1(p1) >= -262144n) &&
              (xaAirVOpArg1(p1) <= 262144n))) {
              return mapPut(acM, d, cons(xaAirVOpArg1(p0), xaAirVOpArg1(p1)));
            } else if ((al_eq(xaAirVOpTag(p1), sym("var")) &&
              al_eq(xaAirVOpTag(p0), sym("imm-i")) &&
              al_truthy(xaAirS3FixnumP(xaAirVOpArg1(p0))) &&
              (xaAirVOpArg1(p0) >= -262144n) &&
              (xaAirVOpArg1(p0) <= 262144n))) {
              return mapPut(acM, d, cons(xaAirVOpArg1(p1), xaAirVOpArg1(p0)));
            } else {
              return acM;
            }
          })()
          : acM
      );
      return xaAirR5caScanIv(vt, iv, al_wrap((i + 1n)), n, sx1, tr1, ac1);
    }
  }
}

// local
function xaAirR5caScanRpo(rpo: unknown, blocks: readonly unknown[], vt: unknown, sxM: unknown, trM: unknown, acM: unknown): unknown {
  if ((rpo === null)) {
    return [sxM, trM, acM];
  } else {
    const iv = xaAirBlkInsts(al_vec_ref(blocks, head(rpo)));
    const r = xaAirR5caScanIv(vt, iv, 0n, al_len(iv), sxM, trM, acM);
    return xaAirR5caScanRpo(tail(rpo), blocks, vt, nth(0n, r), nth(1n, r), nth(2n, r));
  }
}

/** Count uses of every SSA var across `blocks`. */
// local
function xaAirR5UcBlks(blks: readonly unknown[], b: bigint, nb: bigint, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    const blk = al_vec_ref(blks, b);
    const iv = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const m1 = xaAirR5UcIv(iv, 0n, al_len(iv), m);
    const m2 = ((tm === null) ? m1 : xaAirR4scCountOps(xaAirTermArgs(tm), m1));
    return xaAirR5UcBlks(blks, al_wrap((b + 1n)), nb, m2);
  }
}

// local
function xaAirR5UcIv(iv: readonly unknown[], i: bigint, n: bigint, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    return xaAirR5UcIv(iv, al_wrap((i + 1n)), n, xaAirR4scCountOps(xaAirInstArgs(al_vec_ref(iv, i)), m));
  }
}

/**
 * Reverse-unfold `(l.storex ty b s 4 (11+4*C) v)` -> `(l.storex ty b a 4 11 v)` when `a = (l.add s (i C))`
 * dominates and `s` has ONLY 2 uses (`a` and this `l.storex`), killing `s` at `a` so `add $C` runs in-place!
 */
// local
function xaAirR5caAddcByBase(iv: readonly unknown[], i: bigint, n: bigint, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const d = xaAirR4OneDst(ins);
    if (((!(d === null)) && al_equal(op, "l.add") && (xaListLen(as) === 2n))) {
      const p0 = nth(0n, as);
      const p1 = nth(1n, as);
      if ((al_eq(xaAirVOpTag(p0), sym("var")) &&
        al_eq(xaAirVOpTag(p1), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(p1))) &&
        (xaAirVOpArg1(p1) > 0n) &&
        (xaAirVOpArg1(p1) <= 1024n))) {
        return xaAirR5caAddcByBase(iv, al_wrap((i + 1n)), n, mapPut(m, (xaAirVOpArg1(p0) + ":" + al_str(xaAirVOpArg1(p1))), cons(d, xaAirVOpArg1(p0))));
      } else if ((al_eq(xaAirVOpTag(p1), sym("var")) &&
        al_eq(xaAirVOpTag(p0), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(p0))) &&
        (xaAirVOpArg1(p0) > 0n) &&
        (xaAirVOpArg1(p0) <= 1024n))) {
        return xaAirR5caAddcByBase(iv, al_wrap((i + 1n)), n, mapPut(m, (xaAirVOpArg1(p1) + ":" + al_str(xaAirVOpArg1(p0))), cons(d, xaAirVOpArg1(p1))));
      } else {
        return xaAirR5caAddcByBase(iv, al_wrap((i + 1n)), n, m);
      }
    } else {
      return xaAirR5caAddcByBase(iv, al_wrap((i + 1n)), n, m);
    }
  }
}

// local
function xaAirR5caDefBlks(blks: readonly unknown[], b: bigint, nb: bigint, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    return xaAirR5caDefBlks(blks, al_wrap((b + 1n)), nb, xaAirR5caDbIv(xaAirBlkInsts(al_vec_ref(blks, b)), 0n, al_len(xaAirBlkInsts(al_vec_ref(blks, b))), b, m));
  }
}

// local
function xaAirR5caDbIv(iv: readonly unknown[], i: bigint, n: bigint, b: bigint, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const d = xaAirR4OneDst(al_vec_ref(iv, i));
    return xaAirR5caDbIv(iv, al_wrap((i + 1n)), n, b, ((d === null) ? m : mapPut(m, d, b)));
  }
}

// local
function xaAirR5caScanAddb(rpo: unknown, blks: readonly unknown[], m: unknown): unknown {
  if ((rpo === null)) {
    return m;
  } else {
    const iv = xaAirBlkInsts(al_vec_ref(blks, head(rpo)));
    return xaAirR5caScanAddb(tail(rpo), blks, xaAirR5caAddcByBase(iv, 0n, al_len(iv), m));
  }
}

/**
 * Rewrite block `iv` in RPO:
 *  (1) `d = l.trunc i32 (l.sext i64 x32)` -> sub `d -> x32`
 *  (2) `d = l.sext i64 (l.trunc i32 (l.sext i64 x32))` -> sub `d -> sext`
 *  (3) `l.loadx / l.storex ty b (l.add base c) scale off` -> `base, off + scale*c` ONLY when `uc[idx] == 1`
 *  (4) `l.storex i32 b s 4 (11 + 4*c) v` -> `l.storex i32 b a 4 11 v` when dominating `a = (l.add s c)` exists and `uc[s] == 2`!
 */
// local
function xaAirR5caRwIv(iv: readonly unknown[], i: bigint, n: bigint, b: bigint, idom: unknown, nb: bigint, sxM: unknown, trM: unknown, acM: unknown, abM: unknown, dbM: unknown, ucM: unknown, subM: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [(al_truthy(chg) ? xaAirListToVec(reverse(acc)) : iv), subM, chg];
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const d = xaAirR4OneDst(ins);
    if ((al_equal(op, "l.trunc") &&
      (!(d === null)) &&
      (xaAirInstFacts(ins) === null) &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i32") &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      sxM.has(xaAirVOpArg1(nth(1n, as))))) {
      const rep = xaAirR5ResolveSub([sym("var"), (sxM.get(xaAirVOpArg1(nth(1n, as))) ?? null)], subM, 16n);
      return xaAirR5caRwIv(iv, al_wrap((i + 1n)), n, b, idom, nb, sxM, trM, acM, abM, dbM, ucM, mapPut(subM, d, rep), acc, true);
    } else if ((al_equal(op, "l.sext") &&
      (!(d === null)) &&
      (xaAirInstFacts(ins) === null) &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i64") &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      trM.has(xaAirVOpArg1(nth(1n, as))) &&
      sxM.has((trM.get(xaAirVOpArg1(nth(1n, as))) ?? null)))) {
      const rep = xaAirR5ResolveSub([sym("var"), (trM.get(xaAirVOpArg1(nth(1n, as))) ?? null)], subM, 16n);
      return xaAirR5caRwIv(iv, al_wrap((i + 1n)), n, b, idom, nb, sxM, trM, acM, abM, dbM, ucM, mapPut(subM, d, rep), acc, true);
    } else if ((al_equal(op, "l.storex") &&
      (xaAirInstAttrs(ins) === null) &&
      (xaListLen(as) === 6n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i32") &&
      al_eq(xaAirVOpTag(nth(2n, as)), sym("var")) &&
      al_equal((ucM.get(xaAirVOpArg1(nth(2n, as))) ?? null), 2n) &&
      al_eq(xaAirVOpTag(nth(3n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(3n, as)), 4n) &&
      al_eq(xaAirVOpTag(nth(4n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(4n, as)))) &&
      (xaAirVOpArg1(nth(4n, as)) > 11n) &&
      ((al_wrap((xaAirVOpArg1(nth(4n, as)) - 11n)) & 3n) === 0n) &&
      al_truthy((() => {
        const sv = xaAirVOpArg1(nth(2n, as));
        const c = al_div(al_wrap((xaAirVOpArg1(nth(4n, as)) - 11n)), 4n);
        const hit = (abM.get((sv + ":" + al_str(c))) ?? null);
        return (
          (!(hit === null))
            ? (() => {
              const adb = (dbM.get(head(hit)) ?? null);
              return ((!(adb === null)) ? ((!(adb === b)) ? xaAirR1DomP(adb, b, idom, nb) : null) : null);
            })()
            : null
        );
      })()))) {
      const sv = xaAirVOpArg1(nth(2n, as));
      const c = al_div(al_wrap((xaAirVOpArg1(nth(4n, as)) - 11n)), 4n);
      const anm = head((abM.get((sv + ":" + al_str(c))) ?? null));
      const ni = xaAirMkInst(
        null,
        "l.storex",
        [nth(0n, as), nth(1n, as), [sym("var"), anm], nth(3n, as), [sym("imm-i"), 11n], nth(5n, as)],
        null,
        xaAirInstSrc(ins),
        null
      );
      return xaAirR5caRwIv(iv, al_wrap((i + 1n)), n, b, idom, nb, sxM, trM, acM, abM, dbM, ucM, subM, cons(ni, acc), true);
    } else if (((al_equal(op, "l.loadx") || al_equal(op, "l.storex")) &&
      (xaAirInstAttrs(ins) === null) &&
      (xaListLen(as) >= 5n) &&
      al_eq(xaAirVOpTag(nth(2n, as)), sym("var")) &&
      acM.has(xaAirVOpArg1(nth(2n, as))) &&
      al_equal((ucM.get(xaAirVOpArg1(nth(2n, as))) ?? null), 1n) &&
      al_eq(xaAirVOpTag(nth(3n, as)), sym("imm-i")) &&
      al_eq(xaAirVOpTag(nth(4n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(3n, as)))) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(4n, as)))))) {
      const sc = xaAirVOpArg1(nth(3n, as));
      const off = xaAirVOpArg1(nth(4n, as));
      const pr = (acM.get(xaAirVOpArg1(nth(2n, as))) ?? null);
      const c = tail(pr);
      const scOk = (
        al_bool((sc === 1n)) ||
        (al_bool((sc === 2n)) || (al_bool((sc === 4n)) || al_bool((sc === 8n))))
      );
      const off2 = (
        (al_truthy(scOk) && (off >= -1048576n) && (off <= 1048576n))
          ? al_wrap((off + al_wrap((sc * c))))
          : -1n
      );
      if ((al_truthy(scOk) && (off2 >= 11n) && (off2 <= 1048576n))) {
        const as1 = (
          al_equal(op, "l.loadx")
            ? [nth(0n, as), nth(1n, as), [sym("var"), head(pr)], nth(3n, as), [sym("imm-i"), off2]]
            : [nth(0n, as), nth(1n, as), [sym("var"), head(pr)], nth(3n, as), [sym("imm-i"), off2], nth(5n, as)]
        );
        const ni = xaAirMkInst(
          xaAirInstDsts(ins),
          op,
          as1,
          xaAirInstFacts(ins),
          xaAirInstSrc(ins),
          xaAirInstAttrs(ins)
        );
        return xaAirR5caRwIv(iv, al_wrap((i + 1n)), n, b, idom, nb, sxM, trM, acM, abM, dbM, ucM, subM, cons(ni, acc), true);
      } else {
        return xaAirR5caRwIv(iv, al_wrap((i + 1n)), n, b, idom, nb, sxM, trM, acM, abM, dbM, ucM, subM, cons(ins, acc), chg);
      }
    } else {
      return xaAirR5caRwIv(iv, al_wrap((i + 1n)), n, b, idom, nb, sxM, trM, acM, abM, dbM, ucM, subM, cons(ins, acc), chg);
    }
  }
}

// local
function xaAirR5caRpoLoop(rpo: unknown, blocks: readonly unknown[], idom: unknown, nb: bigint, sxM: unknown, trM: unknown, acM: unknown, abM: unknown, dbM: unknown, ucM: unknown, subM: unknown, edits: unknown, chg: unknown): unknown {
  if ((rpo === null)) {
    return [edits, subM, chg];
  } else {
    const b = head(rpo);
    const blk = al_vec_ref(blocks, b);
    const iv = xaAirBlkInsts(blk);
    const r = xaAirR5caRwIv(iv, 0n, al_len(iv), b, idom, nb, sxM, trM, acM, abM, dbM, ucM, subM, null, null);
    const ed1 = (
      al_truthy(nth(2n, r))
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
    return xaAirR5caRpoLoop(tail(rpo), blocks, idom, nb, sxM, trM, acM, abM, dbM, ucM, nth(1n, r), ed1, (al_truthy(chg) ? chg : nth(2n, r)));
  }
}

export function xaAirOptR5CastAddrFn(fn: unknown): unknown {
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
      const rpo = nth(1n, pri);
      const idom = nth(2n, pri);
      if ((!(xaListLen(rpo) === nb))) {
        return fn;
      } else {
        const sc = xaAirR5caScanRpo(rpo, blks, vt, new Map(), new Map(), new Map());
        const abM = xaAirR5caScanAddb(rpo, blks, new Map());
        const dbM = xaAirR5caDefBlks(blks, 0n, nb, new Map());
        const ucM = xaAirR5UcBlks(blks, 0n, nb, new Map());
        const rw = xaAirR5caRpoLoop(rpo, blks, idom, nb, nth(0n, sc), nth(1n, sc), nth(2n, sc), abM, dbM, ucM, new Map(), new Map(), null);
        if ((!(al_truthy(nth(2n, rw))))) {
          return fn;
        } else {
          const subM = nth(1n, rw);
          if (((al_len(subM) > 0n) && (!(al_truthy(xaAirR2uFactsCleanP(fn, blks, subM)))))) {
            return fn;
          } else {
            const b1 = xaAirR2ApplyEdits(blks, 0n, nb, nth(0n, rw), null);
            const b2 = ((al_len(subM) === 0n) ? b1 : xaAirR5SubBlks(b1, 0n, nb, subM, null));
            return xaAirOptLCfgDce(xaAirOptRebuildFn(fn, b2));
          }
        }
      }
    }
  }
}

/** True when param `p` carries `(fix)` and `(range lo hi)` with `|lo|, |hi| <= 2^45`. */
// local
function xaAirR5uaRangedFixP(p: unknown): unknown {
  if (((!(al_equal(al_str(xaAirVParamType(p)), "val"))) || (xaListLen(p) < 3n))) {
    return null;
  } else {
    return xaAirR5uaRfFacts(nth(2n, p), null, null);
  }
}

// local
function xaAirR5uaRfFacts(fs: unknown, hf: unknown, hr: unknown): unknown {
  if ((fs === null)) {
    return (al_truthy(hf) ? hr : null);
  } else if (al_equal(al_str(head(fs)), "fix")) {
    return xaAirR5uaRfFacts(tail(fs), true, hr);
  } else if ((pairp(head(fs)) &&
    al_equal(al_str(head(head(fs))), "range") &&
    (xaListLen(head(fs)) === 3n) &&
    al_truthy(xaAirS3FixnumP(nth(1n, head(fs)))) &&
    al_truthy(xaAirS3FixnumP(nth(2n, head(fs)))) &&
    (nth(1n, head(fs)) >= -35184372088832n) &&
    (nth(2n, head(fs)) <= 35184372088832n))) {
    return xaAirR5uaRfFacts(tail(fs), hf, true);
  } else {
    return xaAirR5uaRfFacts(tail(fs), hf, hr);
  }
}

/** True when block `tbid`'s param `pnm` at index `pidx` is passed ONLY `init-var` or `pnm` itself on every edge into `tbid`! */
// local
function xaAirR5uaParamAliasOf(blks: readonly unknown[], b: bigint, nb: bigint, tnm: unknown, pidx: bigint, pnm: unknown, initVar: unknown): unknown {
  if ((b >= nb)) {
    return true;
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blks, b));
    if (((tm === null) || al_truthy(xaAirR5uaOpsAliasP(xaAirTermArgs(tm), tnm, pidx, pnm, initVar)))) {
      return xaAirR5uaParamAliasOf(blks, al_wrap((b + 1n)), nb, tnm, pidx, pnm, initVar);
    } else {
      return null;
    }
  }
}

// local
function xaAirR5uaOpsAliasP(ops: unknown, tnm: unknown, pidx: bigint, pnm: unknown, initVar: unknown): unknown {
  if ((ops === null)) {
    return true;
  } else {
    const a = head(ops);
    const tg = xaAirVOpTag(a);
    if ((al_eq(tg, sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(a)), tnm))) {
      const as = xaAirVOpArg2(a);
      if (((pidx < xaListLen(as)) &&
        al_eq(xaAirVOpTag(nth(pidx, as)), sym("var")) &&
        (al_equal(xaAirVOpArg1(nth(pidx, as)), pnm) || al_equal(xaAirVOpArg1(nth(pidx, as)), initVar)))) {
        return xaAirR5uaOpsAliasP(tail(ops), tnm, pidx, pnm, initVar);
      } else {
        return null;
      }
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirR5uaOpsAliasP(cons(nth(2n, a), tail(ops)), tnm, pidx, pnm, initVar);
    } else {
      return xaAirR5uaOpsAliasP(tail(ops), tnm, pidx, pnm, initVar);
    }
  }
}

/**
 * Collect map `inv-rf`: `vnm -> entry-param-name` for every loop-invariant ranged-fix entry param AND every
 * loop-header block param proven identical to a loop-invariant ranged-fix entry param!
 */
// local
function xaAirR5uaCollectInv(blks: readonly unknown[], nb: bigint, predsM: unknown, it: unknown): unknown {
  const b0 = al_vec_ref(blks, 0n);
  const b0nm = al_str(xaAirBlkName(b0));
  const b0Np = al_bool(((predsM.get(0n) ?? null) === null));
  const m0 = xaAirR5uaB0Inv(xaAirBlkParams(b0), 0n, blks, nb, b0nm, b0Np, new Map());
  return xaAirR5uaLhInv(blks, 1n, nb, it, m0);
}

// local
function xaAirR5uaB0Inv(ps: unknown, idx: bigint, blks: readonly unknown[], nb: bigint, b0nm: unknown, b0Np: unknown, m: unknown): unknown {
  if ((ps === null)) {
    return m;
  } else {
    const p = head(ps);
    const pnm = xaAirVParamName(p);
    const m1 = (
      (al_truthy(xaAirR5uaRangedFixP(p)) &&
        (al_truthy(b0Np) || al_truthy(xaAirR5uaParamAliasOf(blks, 0n, nb, b0nm, idx, pnm, pnm))))
        ? mapPut(m, pnm, pnm)
        : m
    );
    return xaAirR5uaB0Inv(tail(ps), al_wrap((idx + 1n)), blks, nb, b0nm, b0Np, m1);
  }
}

// local
function xaAirR5uaLhInv(blks: readonly unknown[], b: bigint, nb: bigint, it: unknown, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    const blk = al_vec_ref(blks, b);
    const bnm = al_str(xaAirBlkName(blk));
    if ((al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) || it.has(bnm))) {
      return xaAirR5uaLhInv(blks, al_wrap((b + 1n)), nb, it, m);
    } else {
      return xaAirR5uaLhInv(blks, al_wrap((b + 1n)), nb, it, xaAirR5uaLhPs(xaAirBlkParams(blk), 0n, blks, nb, bnm, m));
    }
  }
}

/** Check whether block param `pnm` at `pidx` of `bnm` has all incoming args either `pnm` or one `ep` in `m`. */
// local
function xaAirR5uaFindEp(blks: readonly unknown[], b: bigint, nb: bigint, bnm: unknown, pidx: bigint, pnm: unknown, m: unknown, found: unknown): unknown {
  if ((b >= nb)) {
    return found;
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blks, b));
    if ((tm === null)) {
      return xaAirR5uaFindEp(blks, al_wrap((b + 1n)), nb, bnm, pidx, pnm, m, found);
    } else {
      const r = xaAirR5uaFepOps(xaAirTermArgs(tm), bnm, pidx, pnm, m, found);
      if (al_eq(r, sym("bad"))) {
        return sym("bad");
      } else {
        return xaAirR5uaFindEp(blks, al_wrap((b + 1n)), nb, bnm, pidx, pnm, m, r);
      }
    }
  }
}

// local
function xaAirR5uaFepOps(ops: unknown, bnm: unknown, pidx: bigint, pnm: unknown, m: unknown, found: unknown): unknown {
  if ((ops === null)) {
    return found;
  } else {
    const a = head(ops);
    const tg = xaAirVOpTag(a);
    if ((al_eq(tg, sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(a)), bnm))) {
      const as = xaAirVOpArg2(a);
      if (((pidx >= xaListLen(as)) || (!(al_eq(xaAirVOpTag(nth(pidx, as)), sym("var")))))) {
        return sym("bad");
      } else {
        const vn = xaAirVOpArg1(nth(pidx, as));
        if (al_equal(vn, pnm)) {
          return xaAirR5uaFepOps(tail(ops), bnm, pidx, pnm, m, found);
        } else if (m.has(vn)) {
          const ep = (m.get(vn) ?? null);
          if (((found === null) || al_equal(found, ep))) {
            return xaAirR5uaFepOps(tail(ops), bnm, pidx, pnm, m, ep);
          } else {
            return sym("bad");
          }
        } else {
          return sym("bad");
        }
      }
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirR5uaFepOps(cons(nth(2n, a), tail(ops)), bnm, pidx, pnm, m, found);
    } else {
      return xaAirR5uaFepOps(tail(ops), bnm, pidx, pnm, m, found);
    }
  }
}

// local
function xaAirR5uaLhPs(ps: unknown, idx: bigint, blks: readonly unknown[], nb: bigint, bnm: unknown, m: unknown): unknown {
  if ((ps === null)) {
    return m;
  } else {
    const p = head(ps);
    const pnm = xaAirVParamName(p);
    const ep = (
      al_equal(al_str(xaAirVParamType(p)), "val")
        ? xaAirR5uaFindEp(blks, 0n, nb, bnm, idx, pnm, m, null)
        : null
    );
    const m1 = (((!(ep === null)) && (!(al_eq(ep, sym("bad"))))) ? mapPut(m, pnm, ep) : m);
    return xaAirR5uaLhPs(tail(ps), al_wrap((idx + 1n)), blks, nb, bnm, m1);
  }
}

/**
 * Collect unboxed `i64` block params whose EVERY incoming arg is either `pnm`, `sext(i32)`, `sar (l.val.bits ranged-fix) 3`,
 * or an `i32`-range immediate -> proven signed width `<= 49` (or `<= 32` if `[-2^31, 2^31-1]`)!
 */
// local
function xaAirR5uaI32Bparams(blks: readonly unknown[], nb: bigint, it: unknown, swM: unknown): unknown {
  return xaAirR5uaIbpLoop(blks, 1n, nb, it, swM);
}

// local
function xaAirR5uaIbpLoop(blks: readonly unknown[], b: bigint, nb: bigint, it: unknown, swM: unknown): unknown {
  if ((b >= nb)) {
    return swM;
  } else {
    const blk = al_vec_ref(blks, b);
    const bnm = al_str(xaAirBlkName(blk));
    if ((al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) || it.has(bnm))) {
      return xaAirR5uaIbpLoop(blks, al_wrap((b + 1n)), nb, it, swM);
    } else {
      return xaAirR5uaIbpLoop(blks, al_wrap((b + 1n)), nb, it, xaAirR5uaIbpPs(xaAirBlkParams(blk), 0n, blks, nb, bnm, swM));
    }
  }
}

// local
function xaAirR5uaIbpPs(ps: unknown, idx: bigint, blks: readonly unknown[], nb: bigint, bnm: unknown, swM: unknown): unknown {
  if ((ps === null)) {
    return swM;
  } else {
    const p = head(ps);
    const pnm = xaAirVParamName(p);
    const w = (
      al_equal(al_str(xaAirVParamType(p)), "i64")
        ? xaAirR5uaIbpWidth(blks, 0n, nb, bnm, idx, pnm, swM, 0n)
        : -1n
    );
    const sw1 = (((w > 0n) && (w <= 36n)) ? mapPut(swM, pnm, w) : swM);
    return xaAirR5uaIbpPs(tail(ps), al_wrap((idx + 1n)), blks, nb, bnm, sw1);
  }
}

// local
function xaAirR5uaIbpWidth(blks: readonly unknown[], b: bigint, nb: bigint, bnm: unknown, pidx: bigint, pnm: unknown, swM: unknown, mx: bigint): unknown {
  if (((mx < 0n) || (b >= nb))) {
    return mx;
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blks, b));
    if ((tm === null)) {
      return xaAirR5uaIbpWidth(blks, al_wrap((b + 1n)), nb, bnm, pidx, pnm, swM, mx);
    } else {
      const r = xaAirR5uaIbpOps(xaAirTermArgs(tm), bnm, pidx, pnm, swM, mx);
      return xaAirR5uaIbpWidth(blks, al_wrap((b + 1n)), nb, bnm, pidx, pnm, swM, r);
    }
  }
}

// local
function xaAirR5uaIbpOps(ops: unknown, bnm: unknown, pidx: bigint, pnm: unknown, swM: unknown, mx: bigint): unknown {
  if (((mx < 0n) || (ops === null))) {
    return mx;
  } else {
    const a = head(ops);
    const tg = xaAirVOpTag(a);
    if ((al_eq(tg, sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(a)), bnm))) {
      const as = xaAirVOpArg2(a);
      if ((pidx >= xaListLen(as))) {
        return -1n;
      } else {
        const op = nth(pidx, as);
        const otg = xaAirVOpTag(op);
        const w = ((al_eq(otg, sym("var")) && al_equal(xaAirVOpArg1(op), pnm)) ? 1n : (al_eq(otg, sym("var")) ? (() => {
          const vw = (swM.get(xaAirVOpArg1(op)) ?? null);
          if ((vw === null)) {
            return -1n;
          } else {
            return vw;
          }
        })() : (al_eq(otg, sym("imm-i")) ? (() => {
          const v = xaAirVOpArg1(op);
          if ((al_truthy(xaAirS3FixnumP(v)) && (v >= -2147483648n) && (v <= 2147483647n))) {
            return 32n;
          } else {
            return -1n;
          }
        })() : -1n)));
        if ((w < 0n)) {
          return -1n;
        } else {
          return xaAirR5uaIbpOps(tail(ops), bnm, pidx, pnm, swM, ((w > mx) ? w : mx));
        }
      }
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirR5uaIbpOps(cons(nth(2n, a), tail(ops)), bnm, pidx, pnm, swM, mx);
    } else {
      return xaAirR5uaIbpOps(tail(ops), bnm, pidx, pnm, swM, mx);
    }
  }
}

/** Check whether an operand `op` has a ZERO-COST / HOISTED untagged representation in `ut-m` (`'imm`, `'shl`, `'vb-inv`, `'bin`)! */
// local
function xaAirR5uaOpUt(op: unknown, swM: unknown, utM: unknown): unknown {
  const tg = xaAirVOpTag(op);
  if (al_eq(tg, sym("var"))) {
    const v = xaAirVOpArg1(op);
    if (utM.has(v)) {
      return cons((swM.get(v) ?? null), (utM.get(v) ?? null));
    } else {
      return null;
    }
  } else if (al_eq(tg, sym("imm-i"))) {
    const c = xaAirVOpArg1(op);
    if ((al_truthy(xaAirS3FixnumP(c)) && (c >= -1073741824n) && (c <= 1073741824n) && ((c & 7n) === 0n))) {
      return cons(32n, [sym("imm"), al_div(c, 8n)]);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** True when param `p` carries `(fix)` and `(range lo hi)` with `-2^31 <= lo <= hi <= 2^31-1`. */
// local
function xaAirR5uaI32FixP(p: unknown): unknown {
  if (((!(al_equal(al_str(xaAirVParamType(p)), "val"))) || (xaListLen(p) < 3n))) {
    return null;
  } else {
    return xaAirR5uaI32fFacts(nth(2n, p), null, null);
  }
}

// local
function xaAirR5uaI32fFacts(fs: unknown, hf: unknown, hr: unknown): unknown {
  if ((fs === null)) {
    return (al_truthy(hf) ? hr : null);
  } else if (al_equal(al_str(head(fs)), "fix")) {
    return xaAirR5uaI32fFacts(tail(fs), true, hr);
  } else if ((pairp(head(fs)) &&
    al_equal(al_str(head(head(fs))), "range") &&
    (xaListLen(head(fs)) === 3n) &&
    al_truthy(xaAirS3FixnumP(nth(1n, head(fs)))) &&
    al_truthy(xaAirS3FixnumP(nth(2n, head(fs)))) &&
    (nth(1n, head(fs)) >= -2147483648n) &&
    (nth(2n, head(fs)) <= 2147483647n))) {
    return xaAirR5uaI32fFacts(tail(fs), hf, true);
  } else {
    return xaAirR5uaI32fFacts(tail(fs), hf, hr);
  }
}

// local
function xaAirR5uaCollectI32f(blks: readonly unknown[], b: bigint, nb: bigint, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    return xaAirR5uaCollectI32f(blks, al_wrap((b + 1n)), nb, xaAirR5uaCi32Ps(xaAirBlkParams(al_vec_ref(blks, b)), m));
  }
}

// local
function xaAirR5uaCi32Ps(ps: unknown, m: unknown): unknown {
  if ((ps === null)) {
    return m;
  } else {
    const p = head(ps);
    const m1 = (al_truthy(xaAirR5uaI32FixP(p)) ? mapPut(m, xaAirVParamName(p), true) : m);
    return xaAirR5uaCi32Ps(tail(ps), m1);
  }
}

// local
function xaAirR5uaScanIv(vt: unknown, iv: readonly unknown[], i: bigint, n: bigint, invRf: unknown, i32fM: unknown, swM: unknown, utM: unknown): unknown {
  if ((i >= n)) {
    return [swM, utM];
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const d = xaAirR4OneDst(ins);
    const isI64 = (al_bool((!(d === null))) && al_equal(al_str(xaAirVDstType(head(xaAirInstDsts(ins)))), "i64"));
    if ((!al_truthy(isI64))) {
      return xaAirR5uaScanIv(vt, iv, al_wrap((i + 1n)), n, invRf, i32fM, swM, utM);
    } else {
      if ((al_equal(op, "l.sext") &&
        (xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
        al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i64") &&
        al_truthy((() => {
          const sty = al_str(xaAirVOpType(nth(1n, as), vt));
          return (al_equal(sty, "i32") || (al_equal(sty, "i16") || (al_equal(sty, "i8") || al_equal(sty, "b1"))));
        })()))) {
        return xaAirR5uaScanIv(vt, iv, al_wrap((i + 1n)), n, invRf, i32fM, mapPut(swM, d, 32n), utM);
      } else if ((al_equal(op, "l.sar") &&
        (xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
        al_equal(xaAirVOpArg1(nth(1n, as)), 3n) &&
        al_truthy((() => {
          const w0 = (swM.get(xaAirVOpArg1(nth(0n, as))) ?? null);
          return (al_bool((!(w0 === null))) && (al_bool((w0 > 3n)) && al_bool((w0 <= 39n))));
        })()))) {
        return xaAirR5uaScanIv(vt, iv, al_wrap((i + 1n)), n, invRf, i32fM, mapPut(swM, d, al_wrap(((swM.get(xaAirVOpArg1(nth(0n, as))) ?? null) - 3n))), utM);
      } else if ((al_equal(op, "l.val.bits") &&
        (xaListLen(as) === 1n) &&
        al_eq(xaAirVOpTag(head(as)), sym("var")) &&
        invRf.has(xaAirVOpArg1(head(as))))) {
        const ep = (invRf.get(xaAirVOpArg1(head(as))) ?? null);
        return xaAirR5uaScanIv(vt, iv, al_wrap((i + 1n)), n, invRf, i32fM, mapPut(swM, d, 49n), mapPut(utM, d, [sym("vb"), ep]));
      } else if ((al_equal(op, "l.val.bits") &&
        (xaListLen(as) === 1n) &&
        al_eq(xaAirVOpTag(head(as)), sym("var")) &&
        i32fM.has(xaAirVOpArg1(head(as))))) {
        return xaAirR5uaScanIv(vt, iv, al_wrap((i + 1n)), n, invRf, i32fM, mapPut(swM, d, 35n), utM);
      } else if ((al_equal(op, "l.shl") &&
        (xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))))) {
        const x = xaAirVOpArg1(nth(0n, as));
        const k = xaAirVOpArg1(nth(1n, as));
        const wx = (swM.get(x) ?? null);
        if (((!(wx === null)) && (wx > 0n) && (wx <= 36n) && (k >= 3n) && (k <= 16n))) {
          return xaAirR5uaScanIv(vt, iv, al_wrap((i + 1n)), n, invRf, i32fM, mapPut(swM, d, al_wrap((wx + k))), mapPut(utM, d, [sym("shl"), x, k]));
        } else {
          return xaAirR5uaScanIv(vt, iv, al_wrap((i + 1n)), n, invRf, i32fM, swM, utM);
        }
      } else if (((al_equal(op, "l.add") || al_equal(op, "l.sub")) && (xaListLen(as) === 2n))) {
        const u0 = xaAirR5uaOpUt(nth(0n, as), swM, utM);
        const u1 = xaAirR5uaOpUt(nth(1n, as), swM, utM);
        if (((!(u0 === null)) && (!(u1 === null)) && (head(u0) <= 56n) && (head(u1) <= 56n))) {
          const mx = ((head(u0) > head(u1)) ? head(u0) : head(u1));
          return xaAirR5uaScanIv(vt, iv, al_wrap((i + 1n)), n, invRf, i32fM, mapPut(swM, d, al_wrap((mx + 1n))), mapPut(utM, d, [sym("bin"), op, tail(u0), tail(u1)]));
        } else {
          return xaAirR5uaScanIv(vt, iv, al_wrap((i + 1n)), n, invRf, i32fM, swM, utM);
        }
      } else {
        return xaAirR5uaScanIv(vt, iv, al_wrap((i + 1n)), n, invRf, i32fM, swM, utM);
      }
    }
  }
}

// local
function xaAirR5uaScanRpo(rpo: unknown, blocks: readonly unknown[], vt: unknown, invRf: unknown, i32fM: unknown, swM: unknown, utM: unknown): unknown {
  if ((rpo === null)) {
    return [swM, utM];
  } else {
    const iv = xaAirBlkInsts(al_vec_ref(blocks, head(rpo)));
    const r = xaAirR5uaScanIv(vt, iv, 0n, al_len(iv), invRf, i32fM, swM, utM);
    return xaAirR5uaScanRpo(tail(rpo), blocks, vt, invRf, i32fM, nth(0n, r), nth(1n, r));
  }
}

// local
function xaAirR5uaEmitLeaf(node: unknown, vt: unknown, taken: unknown, hoistM: unknown): unknown {
  const tg = head(node);
  if (al_eq(tg, sym("imm"))) {
    return [[sym("imm-i"), nth(1n, node)], null, taken, hoistM];
  } else if (al_eq(tg, sym("shl"))) {
    const x = nth(1n, node);
    const k = nth(2n, node);
    if ((k === 3n)) {
      return [[sym("var"), x], null, taken, hoistM];
    } else {
      const tn = xaAirOptLoopFreshBlk("_r5us_", "", al_len(taken), vt, taken);
      const ins = xaAirMkInst(
        [[tn, "i64"]],
        "l.shl",
        [[sym("var"), x], [sym("imm-i"), al_wrap((k - 3n))]],
        null,
        null,
        null
      );
      return [[sym("var"), tn], [ins], mapPut(taken, tn, true), hoistM];
    }
  } else if (al_eq(tg, sym("vb"))) {
    const ep = nth(1n, node);
    if (hoistM.has(ep)) {
      return [[sym("var"), nth(1n, (hoistM.get(ep) ?? null))], null, taken, hoistM];
    } else {
      const hv = xaAirOptLoopFreshBlk("_r5hb_", "", al_len(taken), vt, taken);
      const tk1 = mapPut(taken, hv, true);
      const hs = xaAirOptLoopFreshBlk("_r5hs_", "", al_len(tk1), vt, tk1);
      const tk2 = mapPut(tk1, hs, true);
      return [[sym("var"), hs], null, tk2, mapPut(hoistM, ep, [hv, hs])];
    }
  } else {
    return null;
  }
}

// local
function xaAirR5uaEmitSub(node: unknown, vt: unknown, taken: unknown, hoistM: unknown): unknown {
  if ((!(al_eq(head(node), sym("bin"))))) {
    return xaAirR5uaEmitLeaf(node, vt, taken, hoistM);
  } else {
    const r0 = xaAirR5uaEmitLeaf(nth(2n, node), vt, taken, hoistM);
    if ((r0 === null)) {
      return null;
    } else {
      const r1 = xaAirR5uaEmitLeaf(nth(3n, node), vt, nth(2n, r0), nth(3n, r0));
      if ((r1 === null)) {
        return null;
      } else {
        const tn = xaAirOptLoopFreshBlk("_r5ua_", "", al_len(nth(2n, r1)), vt, nth(2n, r1));
        const ins = xaAirMkInst([[tn, "i64"]], nth(1n, node), [nth(0n, r0), nth(0n, r1)], null, null, null);
        return [
          [sym("var"), tn],
          cons(ins, xaAppendFast(nth(1n, r1), nth(1n, r0))),
          mapPut(nth(2n, r1), tn, true),
          nth(3n, r1)
        ];
      }
    }
  }
}

/**
 * First pass on `blks`: fold `(l.ge (l.add d (i K)) (i 0))` (`0 <= K <= 1048576`) to TRUE when `d` is proven `sw <= 58`
 * and a dominating single-pred true-edge checked `(l.ult s L)` where `s = (l.sar d 3)` (`0 <= s < L <= 2^58 => d >= 0`)!
 */
// local
function xaAirR5uaCollectSar3(blks: readonly unknown[], b: bigint, nb: bigint, swM: unknown, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    return xaAirR5uaCollectSar3(blks, al_wrap((b + 1n)), nb, swM, xaAirR5uaCs3Iv(xaAirBlkInsts(al_vec_ref(blks, b)), 0n, al_len(xaAirBlkInsts(al_vec_ref(blks, b))), swM, m));
  }
}

// local
function xaAirR5uaCs3Iv(iv: readonly unknown[], i: bigint, n: bigint, swM: unknown, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const d = xaAirR4OneDst(ins);
    if (((!(d === null)) &&
      al_equal(op, "l.sar") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), 3n) &&
      al_truthy((() => {
        const w = (swM.get(xaAirVOpArg1(nth(0n, as))) ?? null);
        return (al_bool((!(w === null))) && al_bool((w <= 58n)));
      })()))) {
      return xaAirR5uaCs3Iv(iv, al_wrap((i + 1n)), n, swM, mapPut(m, d, xaAirVOpArg1(nth(0n, as))));
    } else {
      return xaAirR5uaCs3Iv(iv, al_wrap((i + 1n)), n, swM, m);
    }
  }
}

/**
 * Collect set of `i64` vars proven to be `0 <= L <= 2^60`: vector lengths `(l.load i64 i32vec 3)` and
 * `(l.select cond (l.sub len K) 0)` ONLY when `cond` is literally `(l.uge len (i K))` for the exact same `(len, K)`!
 */
// local
function xaAirR5uaCollectPosLim(fn: unknown, rpo: unknown, blks: readonly unknown[], ivSet: unknown, lset: unknown): unknown {
  if ((rpo === null)) {
    return lset;
  } else {
    return xaAirR5uaCollectPosLim(fn, tail(rpo), blks, ivSet, xaAirR5uaCplIv(xaAirBlkInsts(al_vec_ref(blks, head(rpo))), 0n, al_len(xaAirBlkInsts(al_vec_ref(blks, head(rpo)))), ivSet, lset, new Map(), new Map()));
  }
}

// local
function xaAirR5uaI32vecParams(ps: unknown, m: unknown): unknown {
  if ((ps === null)) {
    return m;
  } else {
    const p = head(ps);
    const pnm = xaAirVParamName(p);
    const ok = ((xaListLen(p) >= 3n) ? head(xaAirR4PvecFacts(nth(2n, p), null, -1n)) : null);
    return xaAirR5uaI32vecParams(tail(ps), (al_truthy(ok) ? mapPut(m, pnm, true) : m));
  }
}

// local
function xaAirR5uaCplIv(iv: readonly unknown[], i: bigint, n: bigint, ivSet: unknown, lset: unknown, subM: unknown, ugeM: unknown): unknown {
  if ((i >= n)) {
    return lset;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const d = xaAirR4OneDst(ins);
    if (((!(d === null)) &&
      al_equal(op, "l.load") &&
      (xaListLen(as) === 3n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i64") &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      ivSet.has(xaAirVOpArg1(nth(1n, as))) &&
      al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(2n, as)), 3n))) {
      return xaAirR5uaCplIv(iv, al_wrap((i + 1n)), n, ivSet, mapPut(lset, d, true), subM, ugeM);
    } else if (((!(d === null)) &&
      al_equal(op, "l.uge") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      lset.has(xaAirVOpArg1(nth(0n, as))) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))) &&
      (xaAirVOpArg1(nth(1n, as)) >= 0n) &&
      (xaAirVOpArg1(nth(1n, as)) <= 1048576n))) {
      return xaAirR5uaCplIv(iv, al_wrap((i + 1n)), n, ivSet, lset, subM, mapPut(ugeM, d, cons(xaAirVOpArg1(nth(0n, as)), xaAirVOpArg1(nth(1n, as)))));
    } else if (((!(d === null)) &&
      al_equal(op, "l.sub") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      lset.has(xaAirVOpArg1(nth(0n, as))) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))) &&
      (xaAirVOpArg1(nth(1n, as)) >= 0n) &&
      (xaAirVOpArg1(nth(1n, as)) <= 1048576n))) {
      return xaAirR5uaCplIv(iv, al_wrap((i + 1n)), n, ivSet, lset, mapPut(subM, d, cons(xaAirVOpArg1(nth(0n, as)), xaAirVOpArg1(nth(1n, as)))), ugeM);
    } else if (((!(d === null)) &&
      al_equal(op, "l.select") &&
      (xaListLen(as) === 3n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      ugeM.has(xaAirVOpArg1(nth(0n, as))) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      subM.has(xaAirVOpArg1(nth(1n, as))) &&
      al_equal((ugeM.get(xaAirVOpArg1(nth(0n, as))) ?? null), (subM.get(xaAirVOpArg1(nth(1n, as))) ?? null)) &&
      al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(2n, as)), 0n))) {
      return xaAirR5uaCplIv(iv, al_wrap((i + 1n)), n, ivSet, mapPut(lset, d, true), subM, ugeM);
    } else {
      return xaAirR5uaCplIv(iv, al_wrap((i + 1n)), n, ivSet, lset, subM, ugeM);
    }
  }
}

/** Collect `c -> d` for `(c = l.ult s L)` where `s = (l.sar d 3)`, `d` has `sw <= 58`, and `0 <= L < 2^63`! */
// local
function xaAirR5uaCollectUltD(blks: readonly unknown[], b: bigint, nb: bigint, sar3M: unknown, posLim: unknown, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    return xaAirR5uaCollectUltD(blks, al_wrap((b + 1n)), nb, sar3M, posLim, xaAirR5uaCudIv(xaAirBlkInsts(al_vec_ref(blks, b)), 0n, al_len(xaAirBlkInsts(al_vec_ref(blks, b))), sar3M, posLim, m));
  }
}

// local
function xaAirR5uaCudIv(iv: readonly unknown[], i: bigint, n: bigint, sar3M: unknown, posLim: unknown, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const d = xaAirR4OneDst(ins);
    if (((!(d === null)) &&
      al_equal(op, "l.ult") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      sar3M.has(xaAirVOpArg1(nth(0n, as))) &&
      al_truthy((() => {
        const op1 = nth(1n, as);
        return (
          (al_eq(xaAirVOpTag(op1), sym("var")) && posLim.has(xaAirVOpArg1(op1)))
            ? true
            : (
              al_eq(xaAirVOpTag(op1), sym("imm-i"))
                ? (al_truthy(xaAirS3FixnumP(xaAirVOpArg1(op1))) ? al_bool((xaAirVOpArg1(op1) >= 0n)) : null)
                : null
            )
        );
      })()))) {
      return xaAirR5uaCudIv(iv, al_wrap((i + 1n)), n, sar3M, posLim, mapPut(m, d, (sar3M.get(xaAirVOpArg1(nth(0n, as))) ?? null)));
    } else {
      return xaAirR5uaCudIv(iv, al_wrap((i + 1n)), n, sar3M, posLim, m);
    }
  }
}

// local
function xaAirR5uaDomNonnegP(b: bigint, blocks: readonly unknown[], idom: unknown, pc: unknown, it: unknown, ultD: unknown, dnm: unknown, fuel: bigint): unknown {
  if (((b <= 0n) || (fuel <= 0n))) {
    return null;
  } else {
    const p = (vecp(idom) ? al_vec_ref(idom, b) : (idom.get(b) ?? null));
    if (((p === null) || (p < 0n) || (p === b))) {
      return null;
    } else {
      const pblk = al_vec_ref(blocks, p);
      const ptm = xaAirBlkTerm(pblk);
      const bnm = al_str(xaAirBlkName(al_vec_ref(blocks, b)));
      const hit = (
        al_equal((pc.get(b) ?? null), 1n) &&
        (
          al_bool((!it.has(bnm))) &&
          (
            al_bool((!(ptm === null))) &&
            (
              al_equal(al_str(xaAirTermOp(ptm)), "br") &&
              (
                al_bool((xaListLen(xaAirTermArgs(ptm)) >= 3n)) &&
                (
                  al_eq(xaAirVOpTag(nth(0n, xaAirTermArgs(ptm))), sym("var")) &&
                  (
                    al_equal((ultD.get(xaAirVOpArg1(nth(0n, xaAirTermArgs(ptm)))) ?? null), dnm) &&
                    (
                      al_eq(xaAirVOpTag(nth(1n, xaAirTermArgs(ptm))), sym("blk-ref")) &&
                      (
                        al_equal(al_str(xaAirVOpArg1(nth(1n, xaAirTermArgs(ptm)))), bnm) &&
                        (
                          al_eq(xaAirVOpTag(nth(2n, xaAirTermArgs(ptm))), sym("blk-ref")) &&
                          al_bool((!(al_equal(al_str(xaAirVOpArg1(nth(2n, xaAirTermArgs(ptm)))), bnm))))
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
      if (al_truthy(hit)) {
        return true;
      } else {
        return xaAirR5uaDomNonnegP(p, blocks, idom, pc, it, ultD, dnm, al_wrap((fuel - 1n)));
      }
    }
  }
}

/** Fold `(l.ge (l.add d (i K)) (i 0))` (`0 <= K <= 1048576`) when `d` is proven `0 <= d <= 2^58` by dominating `l.ult (d>>3) L`! */
// local
function xaAirR5uaFoldGe0Iv(iv: readonly unknown[], i: bigint, n: bigint, b: bigint, blocks: readonly unknown[], idom: unknown, pc: unknown, it: unknown, ultD: unknown, addM: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return cons((al_truthy(chg) ? xaAirListToVec(reverse(acc)) : iv), chg);
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const d = xaAirR4OneDst(ins);
    const add1 = (
      ((!(d === null)) &&
        al_equal(op, "l.add") &&
        (xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))) &&
        (xaAirVOpArg1(nth(1n, as)) >= 0n) &&
        (xaAirVOpArg1(nth(1n, as)) <= 1048576n))
        ? mapPut(addM, d, xaAirVOpArg1(nth(0n, as)))
        : addM
    );
    if (((!(d === null)) &&
      (xaAirInstFacts(ins) === null) &&
      al_equal(op, "l.ge") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), 0n) &&
      add1.has(xaAirVOpArg1(nth(0n, as))) &&
      al_truthy(xaAirR5uaDomNonnegP(b, blocks, idom, pc, it, ultD, (add1.get(xaAirVOpArg1(nth(0n, as))) ?? null), 24n)))) {
      const ni = xaAirMkInst(
        xaAirInstDsts(ins),
        "l.eq",
        [[sym("imm-i"), 0n], [sym("imm-i"), 0n]],
        null,
        xaAirInstSrc(ins),
        xaAirInstAttrs(ins)
      );
      return xaAirR5uaFoldGe0Iv(iv, al_wrap((i + 1n)), n, b, blocks, idom, pc, it, ultD, add1, cons(ni, acc), true);
    } else {
      return xaAirR5uaFoldGe0Iv(iv, al_wrap((i + 1n)), n, b, blocks, idom, pc, it, ultD, add1, cons(ins, acc), chg);
    }
  }
}

// local
function xaAirR5uaFoldGe0Blks(blks: readonly unknown[], b: bigint, nb: bigint, idom: unknown, pc: unknown, it: unknown, ultD: unknown, acc: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return cons((al_truthy(chg) ? xaAirListToVec(reverse(acc)) : blks), chg);
  } else {
    const blk = al_vec_ref(blks, b);
    const iv = xaAirBlkInsts(blk);
    const r = xaAirR5uaFoldGe0Iv(iv, 0n, al_len(iv), b, blks, idom, pc, it, ultD, new Map(), null, null);
    if (al_truthy(tail(r))) {
      return xaAirR5uaFoldGe0Blks(blks, al_wrap((b + 1n)), nb, idom, pc, it, ultD, cons(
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
      return xaAirR5uaFoldGe0Blks(blks, al_wrap((b + 1n)), nb, idom, pc, it, ultD, cons(blk, acc), chg);
    }
  }
}

/**
 * Count non-cold uses of every SSA var (and map `d -> s` for `s = l.sar d 3` so cold-block uses of `d` can be
 * rematerialized as `(l.shl s 3)` right inside the cold block, completely killing `d` on the hot path!).
 */
// local
function xaAirR5uaHotUc(blks: readonly unknown[], b: bigint, nb: bigint, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    const blk = al_vec_ref(blks, b);
    if (al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold"))) {
      return xaAirR5uaHotUc(blks, al_wrap((b + 1n)), nb, m);
    } else {
      const iv = xaAirBlkInsts(blk);
      const tm = xaAirBlkTerm(blk);
      const m1 = xaAirR5UcIv(iv, 0n, al_len(iv), m);
      const m2 = ((tm === null) ? m1 : xaAirR4scCountOps(xaAirTermArgs(tm), m1));
      return xaAirR5uaHotUc(blks, al_wrap((b + 1n)), nb, m2);
    }
  }
}

/** Verify every cold use of `d` lies in a block dominated by `s-blk` (so `(l.shl s 3)` is 100% SSA-valid!). */
// local
function xaAirR5uaColdDomOk(blks: readonly unknown[], b: bigint, nb: bigint, sBlk: bigint, idom: unknown, d: unknown): unknown {
  if ((b >= nb)) {
    return true;
  } else {
    const blk = al_vec_ref(blks, b);
    if ((al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold")) &&
      al_truthy(xaAirR4jpUsesInP([b], blks, d)) &&
      (!(al_truthy(xaAirR1DomP(sBlk, b, idom, nb)))))) {
      return null;
    } else {
      return xaAirR5uaColdDomOk(blks, al_wrap((b + 1n)), nb, sBlk, idom, d);
    }
  }
}

/** Rematerialize `d` as `(l.shl s 3)` at top of each cold block that uses `d` (for every `(d -> s)` in `remat-m`)! */
// local
function xaAirR5uaRematCold(blks: readonly unknown[], b: bigint, nb: bigint, rematM: unknown, vt: unknown, taken: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blks, b);
    if ((!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold"))))) {
      return xaAirR5uaRematCold(blks, al_wrap((b + 1n)), nb, rematM, vt, taken, cons(blk, acc));
    } else {
      const rr = xaAirR5uaRematOneBlk(mapKeys(rematM), blk, b, rematM, vt, taken, new Map(), null);
      if ((nth(2n, rr) === null)) {
        return xaAirR5uaRematCold(blks, al_wrap((b + 1n)), nb, rematM, vt, nth(0n, rr), cons(blk, acc));
      } else {
        const sm = nth(1n, rr);
        const iv0 = xaAirBlkInsts(blk);
        const tm0 = xaAirBlkTerm(blk);
        const iv1 = xaAirR2rlSubInsts(iv0, sm);
        const tm1 = (
          (tm0 === null)
            ? null
            : xaAirMkTerm(
              xaAirTermOp(tm0),
              xaAirOptSubstOps(xaAirTermArgs(tm0), sm, null),
              xaAirTermSrc(tm0),
              xaAirTermAttrs(tm0)
            )
        );
        const iv2 = xaAirListToVec(xaAppendFast(reverse(nth(2n, rr)), reverse(xaAirOptGvnPrefix(iv1, 0n, al_len(iv1), null))));
        const nbk = xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), iv2, tm1, xaAirBlkAttrs(blk));
        return xaAirR5uaRematCold(blks, al_wrap((b + 1n)), nb, rematM, vt, nth(0n, rr), cons(nbk, acc));
      }
    }
  }
}

// local
function xaAirR5uaRematOneBlk(ks: unknown, blk: unknown, b: bigint, rematM: unknown, vt: unknown, taken: unknown, sm: unknown, insAcc: unknown): unknown {
  if ((ks === null)) {
    return [taken, sm, insAcc];
  } else {
    const d = head(ks);
    const s = (rematM.get(d) ?? null);
    const iv = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const used = al_or(
      xaAirR4jpIvUses(iv, 0n, al_len(iv), d),
      () => (
        al_bool((!(tm === null))) &&
        al_bool((xaAirR4CollectVarsOps(xaAirTermArgs(tm), new Map())).has(d))
      )
    );
    if ((!al_truthy(used))) {
      return xaAirR5uaRematOneBlk(tail(ks), blk, b, rematM, vt, taken, sm, insAcc);
    } else {
      const tn = xaAirOptLoopFreshBlk("_r5rm_", "", al_wrap((b + al_len(taken))), vt, taken);
      const sh = xaAirMkInst([[tn, "i64"]], "l.shl", [[sym("var"), s], [sym("imm-i"), 3n]], null, null, null);
      return xaAirR5uaRematOneBlk(tail(ks), blk, b, rematM, vt, mapPut(taken, tn, true), mapPut(sm, d, [sym("var"), tn]), cons(sh, insAcc));
    }
  }
}

/**
 * Rewrite `(l.sar x 3)` when `x` is a `'bin` node in `ut-m` AND either `uc[x] == 1` OR `hot-uc[x] == 1` with all cold
 * uses dominated by `b` (rematerializing `x = s << 3` inside cold blocks so `x` dies 100% on the hot path!).
 */
// local
function xaAirR5uaRwIv(iv: readonly unknown[], i: bigint, n: bigint, b: bigint, blks: readonly unknown[], nb: bigint, idom: unknown, utM: unknown, ucM: unknown, hucM: unknown, vt: unknown, taken: unknown, hoistM: unknown, rematM: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [(al_truthy(chg) ? xaAirListToVec(reverse(acc)) : iv), taken, hoistM, rematM, chg];
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const d = xaAirR4OneDst(ins);
    const x = (
      (al_equal(op, "l.sar") &&
        (!(d === null)) &&
        (xaAirInstFacts(ins) === null) &&
        al_equal(al_str(xaAirVDstType(head(xaAirInstDsts(ins)))), "i64") &&
        (xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
        al_equal(xaAirVOpArg1(nth(1n, as)), 3n) &&
        utM.has(xaAirVOpArg1(nth(0n, as))) &&
        al_eq(head((utM.get(xaAirVOpArg1(nth(0n, as))) ?? null)), sym("bin")))
        ? xaAirVOpArg1(nth(0n, as))
        : null
    );
    const allOne = (al_bool((!(x === null))) && al_equal((ucM.get(x) ?? null), 1n));
    const coldOk = (
      (!(x === null))
        ? (
          (!al_truthy(allOne))
            ? (
              (!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(blks, b)), "cold"))))
                ? (
                  al_equal((hucM.get(x) ?? null), 1n)
                    ? ((!rematM.has(x)) ? xaAirR5uaColdDomOk(blks, 0n, nb, b, idom, x) : null)
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
    if ((!(al_truthy(allOne) || al_truthy(coldOk)))) {
      return xaAirR5uaRwIv(iv, al_wrap((i + 1n)), n, b, blks, nb, idom, utM, ucM, hucM, vt, taken, hoistM, rematM, cons(ins, acc), chg);
    } else {
      const node = (utM.get(x) ?? null);
      const r0 = xaAirR5uaEmitSub(nth(2n, node), vt, taken, hoistM);
      const r1 = ((r0 === null) ? null : xaAirR5uaEmitSub(nth(3n, node), vt, nth(2n, r0), nth(3n, r0)));
      if ((r1 === null)) {
        return xaAirR5uaRwIv(iv, al_wrap((i + 1n)), n, b, blks, nb, idom, utM, ucM, hucM, vt, taken, hoistM, rematM, cons(ins, acc), chg);
      } else {
        const ni = xaAirMkInst(
          xaAirInstDsts(ins),
          nth(1n, node),
          [nth(0n, r0), nth(0n, r1)],
          null,
          xaAirInstSrc(ins),
          xaAirInstAttrs(ins)
        );
        const a1 = xaAppendFast(nth(1n, r0), acc);
        const a2 = xaAppendFast(nth(1n, r1), a1);
        const rm1 = (al_truthy(coldOk) ? mapPut(rematM, x, d) : rematM);
        return xaAirR5uaRwIv(iv, al_wrap((i + 1n)), n, b, blks, nb, idom, utM, ucM, hucM, vt, nth(2n, r1), nth(3n, r1), rm1, cons(ni, a2), true);
      }
    }
  }
}

// local
function xaAirR5uaRwBlks(blks: readonly unknown[], b: bigint, nb: bigint, idom: unknown, utM: unknown, ucM: unknown, hucM: unknown, vt: unknown, taken: unknown, hoistM: unknown, rematM: unknown, acc: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return [(al_truthy(chg) ? xaAirListToVec(reverse(acc)) : blks), hoistM, rematM, chg];
  } else {
    const blk = al_vec_ref(blks, b);
    const iv = xaAirBlkInsts(blk);
    const r = xaAirR5uaRwIv(iv, 0n, al_len(iv), b, blks, nb, idom, utM, ucM, hucM, vt, taken, hoistM, rematM, null, null);
    if (al_truthy(nth(4n, r))) {
      return xaAirR5uaRwBlks(blks, al_wrap((b + 1n)), nb, idom, utM, ucM, hucM, vt, nth(1n, r), nth(2n, r), nth(3n, r), cons(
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
      return xaAirR5uaRwBlks(blks, al_wrap((b + 1n)), nb, idom, utM, ucM, hucM, vt, nth(1n, r), nth(2n, r), nth(3n, r), cons(blk, acc), chg);
    }
  }
}

// local
function xaAirR5uaHoistInsts(ks: unknown, hoistM: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return reverse(acc);
  } else {
    const pnm = head(ks);
    const pr = (hoistM.get(pnm) ?? null);
    const hv = nth(0n, pr);
    const hs = nth(1n, pr);
    const i1 = xaAirMkInst([[hv, "i64"]], "l.val.bits", [[sym("var"), pnm]], null, null, null);
    const i2 = xaAirMkInst([[hs, "i64"]], "l.sar", [[sym("var"), hv], [sym("imm-i"), 3n]], null, null, null);
    return xaAirR5uaHoistInsts(tail(ks), hoistM, cons(i2, cons(i1, acc)));
  }
}

// local
function xaAirR5uaPrefixEnd(iv: readonly unknown[], i: bigint, n: bigint): unknown {
  if ((i >= n)) {
    return i;
  } else {
    const op = al_str(xaAirInstOp(al_vec_ref(iv, i)));
    if ((al_equal(op, "h.refine") || al_equal(op, "h.arena.enter") || al_equal(op, "h.arena.exit"))) {
      return xaAirR5uaPrefixEnd(iv, al_wrap((i + 1n)), n);
    } else {
      return i;
    }
  }
}

// local
function xaAirR5uaRound(fn: unknown, rem: bigint): unknown {
  if ((rem <= 0n)) {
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
      const idom = nth(2n, pri);
      if ((!(xaListLen(rpo) === nb))) {
        return fn;
      } else {
        const it = xaAirDbpInstTgtsBlks(blks, 0n, nb, new Map());
        const pc = xaAirOptLDpPredCounts(blks, 0n, nb, bi, new Map());
        const invRf = xaAirR5uaCollectInv(blks, nb, predsM, it);
        const i32fM = xaAirR5uaCollectI32f(blks, 0n, nb, new Map());
        const sc0 = xaAirR5uaScanRpo(rpo, blks, vt, invRf, i32fM, new Map(), new Map());
        const sw1 = xaAirR5uaI32Bparams(blks, nb, it, nth(0n, sc0));
        const sc1 = xaAirR5uaScanRpo(rpo, blks, vt, invRf, i32fM, sw1, new Map());
        const ivSet = xaAirR5uaI32vecParams(xaAirFnParams(fn), new Map());
        const posLim = xaAirR5uaCollectPosLim(fn, rpo, blks, ivSet, new Map());
        const sar3M = xaAirR5uaCollectSar3(blks, 0n, nb, nth(0n, sc1), new Map());
        const ultD = xaAirR5uaCollectUltD(blks, 0n, nb, sar3M, posLim, new Map());
        const gr = xaAirR5uaFoldGe0Blks(blks, 0n, nb, idom, pc, it, ultD, null, null);
        const fMid = (al_truthy(tail(gr)) ? xaAirOptLFnCore(xaAirOptLCfgDce(xaAirOptRebuildFn(fn, head(gr)))) : fn);
        const blks1 = xaAirFnBlocks(fMid);
        const nb1 = al_len(blks1);
        const bi1 = xaAirFnBlkidx(fMid);
        const vt1 = xaAirFnValtbl(fMid);
        const pri1 = xaAirOptBlksPri(blks1, bi1);
        const preds1 = nth(0n, pri1);
        const rpo1 = nth(1n, pri1);
        const idom1 = nth(2n, pri1);
        if ((!(xaListLen(rpo1) === nb1))) {
          return fMid;
        } else {
          const it1 = xaAirDbpInstTgtsBlks(blks1, 0n, nb1, new Map());
          const inv1 = xaAirR5uaCollectInv(blks1, nb1, preds1, it1);
          const i32f1 = xaAirR5uaCollectI32f(blks1, 0n, nb1, new Map());
          const sc2 = xaAirR5uaScanRpo(rpo1, blks1, vt1, inv1, i32f1, new Map(), new Map());
          const sw2 = xaAirR5uaI32Bparams(blks1, nb1, it1, nth(0n, sc2));
          const sc3 = xaAirR5uaScanRpo(rpo1, blks1, vt1, inv1, i32f1, sw2, new Map());
          const ucM = xaAirR5UcBlks(blks1, 0n, nb1, new Map());
          const hucM = xaAirR5uaHotUc(blks1, 0n, nb1, new Map());
          const rw = xaAirR5uaRwBlks(blks1, 0n, nb1, idom1, nth(1n, sc3), ucM, hucM, vt1, new Map(), new Map(), new Map(), null, null);
          if ((!(al_truthy(nth(3n, rw))))) {
            return fMid;
          } else {
            const b1 = nth(0n, rw);
            const hm = nth(1n, rw);
            const rm = nth(2n, rw);
            const b1b = ((al_len(rm) === 0n) ? b1 : xaAirR5uaRematCold(b1, 0n, nb1, rm, vt1, new Map(), null));
            const b2 = (
              (al_len(hm) === 0n)
                ? b1b
                : (() => {
                  const e0 = al_vec_ref(b1b, 0n);
                  const iv0 = xaAirBlkInsts(e0);
                  const n0 = al_len(iv0);
                  const pe = xaAirR5uaPrefixEnd(iv0, 0n, n0);
                  const pre = reverse(xaAirOptGvnPrefix(iv0, 0n, pe, null));
                  const his = xaAirR5uaHoistInsts(mapKeys(hm), hm, null);
                  const tail_2 = reverse(xaAirOptGvnPrefix(iv0, pe, n0, null));
                  const iv1 = xaAirListToVec(xaAppendFast(pre, xaAppendFast(his, tail_2)));
                  const ne0 = xaAirMkBlk(0n, xaAirBlkName(e0), xaAirBlkParams(e0), iv1, xaAirBlkTerm(e0), xaAirBlkAttrs(e0));
                  return xaAirR2ApplyEdits(b1b, 0n, nb1, mapPut(new Map(), 0n, ne0), null);
                })()
            );
            const fNext = xaAirOptLFnCore(xaAirOptRebuildFn(fMid, b2));
            return xaAirR5uaRound(fNext, al_wrap((rem - 1n)));
          }
        }
      }
    }
  }
}

export function xaAirOptR5UntagAffineFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    return xaAirR5uaRound(fn, 2n);
  }
}

// local
function xaAirR5rfMatch(blks: readonly unknown[], b: bigint, nb: bigint, bi: unknown, pc: unknown, it: unknown, fn: unknown, vt: unknown): unknown {
  const blk = al_vec_ref(blks, b);
  const iv = xaAirBlkInsts(blk);
  const n = al_len(iv);
  const tm = xaAirBlkTerm(blk);
  if (((n < 1n) ||
    (tm === null) ||
    (!(al_equal(al_str(xaAirTermOp(tm)), "br"))) ||
    (!(xaAirTermAttrs(tm) === null)))) {
    return null;
  } else {
    const ci = al_vec_ref(iv, al_wrap((n - 1n)));
    const cd = xaAirR4OneDst(ci);
    const cas = xaAirInstArgs(ci);
    const tas = xaAirTermArgs(tm);
    if ((!((!(cd === null)) &&
      (xaAirInstFacts(ci) === null) &&
      al_equal(al_str(xaAirInstOp(ci)), "l.ge") &&
      (xaListLen(cas) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, cas)), sym("var")) &&
      al_equal(al_str(xaAirVOpType(nth(0n, cas), vt)), "i64") &&
      al_eq(xaAirVOpTag(nth(1n, cas)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, cas)), -2147483648n) &&
      (xaListLen(tas) >= 3n) &&
      al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, tas)), cd) &&
      al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")) &&
      (xaAirVOpArg2(nth(1n, tas)) === null) &&
      al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref"))))) {
      return null;
    } else {
      const x = xaAirVOpArg1(nth(0n, cas));
      const b2id = (bi.get(al_str(xaAirVOpArg1(nth(1n, tas)))) ?? null);
      const failRef = nth(2n, tas);
      if (((b2id === null) ||
        (b2id === b) ||
        (b2id === 0n) ||
        (!(al_equal((pc.get(b2id) ?? null), 1n))) ||
        it.has(al_str(xaAirBlkName(al_vec_ref(blks, b2id)))))) {
        return null;
      } else {
        const b2 = al_vec_ref(blks, b2id);
        const iv2 = xaAirBlkInsts(b2);
        const tm2 = xaAirBlkTerm(b2);
        if ((pairp(xaAirBlkParams(b2)) ||
          (!(al_len(iv2) === 1n)) ||
          al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(b2), "handler")) ||
          al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(b2), "loop-header")) ||
          (tm2 === null) ||
          (!(al_equal(al_str(xaAirTermOp(tm2)), "br"))) ||
          (!(xaAirTermAttrs(tm2) === null)))) {
          return null;
        } else {
          const ci2 = al_vec_ref(iv2, 0n);
          const cd2 = xaAirR4OneDst(ci2);
          const cas2 = xaAirInstArgs(ci2);
          const tas2 = xaAirTermArgs(tm2);
          if (((!(cd2 === null)) &&
            (xaAirInstFacts(ci2) === null) &&
            al_equal(al_str(xaAirInstOp(ci2)), "l.le") &&
            (xaListLen(cas2) === 2n) &&
            al_eq(xaAirVOpTag(nth(0n, cas2)), sym("var")) &&
            al_equal(xaAirVOpArg1(nth(0n, cas2)), x) &&
            al_eq(xaAirVOpTag(nth(1n, cas2)), sym("imm-i")) &&
            al_equal(xaAirVOpArg1(nth(1n, cas2)), 2147483647n) &&
            (xaListLen(tas2) >= 3n) &&
            al_eq(xaAirVOpTag(nth(0n, tas2)), sym("var")) &&
            al_equal(xaAirVOpArg1(nth(0n, tas2)), cd2) &&
            al_eq(xaAirVOpTag(nth(1n, tas2)), sym("blk-ref")) &&
            al_equal(nth(2n, tas2), failRef) &&
            (!((xaAirR4CollectVarsOps(xaAirVOpArg2(nth(1n, tas2)), new Map())).has(cd2))) &&
            (!((xaAirR4CollectVarsOps(xaAirVOpArg2(nth(2n, tas2)), new Map())).has(cd2))) &&
            (!((xaAirR4CollectVarsOps(xaAirVOpArg2(failRef), new Map())).has(cd))) &&
            al_truthy(xaAirR4jtNoEsc(blks, 0n, nb, b, mapPut(new Map(), cd, true))) &&
            al_truthy(xaAirR4jtNoEsc(blks, 0n, nb, b2id, mapPut(new Map(), cd2, true))) &&
            al_truthy(xaAirR2uFactsCleanP(fn, blks, mapPut(mapPut(new Map(), cd, true), cd2, true))))) {
            return [x, nth(1n, tas2), failRef];
          } else {
            return null;
          }
        }
      }
    }
  }
}

// local
function xaAirR5rfScan(fn: unknown, blks: readonly unknown[], b: bigint, nb: bigint, bi: unknown, pc: unknown, it: unknown, vt: unknown, taken: unknown, acc: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return cons((al_truthy(chg) ? xaAirListToVec(reverse(acc)) : blks), chg);
  } else {
    const hit = xaAirR5rfMatch(blks, b, nb, bi, pc, it, fn, vt);
    if ((hit === null)) {
      return xaAirR5rfScan(fn, blks, al_wrap((b + 1n)), nb, bi, pc, it, vt, taken, cons(al_vec_ref(blks, b), acc), chg);
    } else {
      const blk = al_vec_ref(blks, b);
      const iv = xaAirBlkInsts(blk);
      const n = al_len(iv);
      const x = nth(0n, hit);
      const okRef = nth(1n, hit);
      const failRef = nth(2n, hit);
      const tn = xaAirOptLoopFreshBlk("_r5rt_", "", b, vt, taken);
      const tk1 = mapPut(taken, tn, true);
      const sn = xaAirOptLoopFreshBlk("_r5rs_", "", b, vt, tk1);
      const tk2 = mapPut(tk1, sn, true);
      const cn = xaAirOptLoopFreshBlk("_r5rc_", "", b, vt, tk2);
      const tk3 = mapPut(tk2, cn, true);
      const pre = reverse(xaAirOptGvnPrefix(iv, 0n, al_wrap((n - 1n)), null));
      const iTr = xaAirMkInst([[tn, "i32"]], "l.trunc", [[sym("imm-type"), "i32"], [sym("var"), x]], null, null, null);
      const iSx = xaAirMkInst([[sn, "i64"]], "l.sext", [[sym("imm-type"), "i64"], [sym("var"), tn]], null, null, null);
      const iEq = xaAirMkInst([[cn, "b1"]], "l.eq", [[sym("var"), sn], [sym("var"), x]], null, null, null);
      const iv1 = xaAirListToVec(xaAppendFast(pre, [iTr, iSx, iEq]));
      const tm1 = xaAirMkTerm("br", [[sym("var"), cn], okRef, failRef], xaAirTermSrc(xaAirBlkTerm(blk)), null);
      const nbk = xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), iv1, tm1, xaAirBlkAttrs(blk));
      return xaAirR5rfScan(fn, blks, al_wrap((b + 1n)), nb, bi, pc, it, vt, tk3, cons(nbk, acc), true);
    }
  }
}

export function xaAirOptR5I32RangeFuseFn(fn: unknown): unknown {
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
      const pc = xaAirOptLDpPredCounts(blks, 0n, nb, bi, new Map());
      const it = xaAirDbpInstTgtsBlks(blks, 0n, nb, new Map());
      const r = xaAirR5rfScan(fn, blks, 0n, nb, bi, pc, it, vt, new Map(), null, null);
      if (al_truthy(tail(r))) {
        return xaAirOptLCfgDce(xaAirOptRebuildFn(fn, head(r)));
      } else {
        return fn;
      }
    }
  }
}

/**
 * Scan `blocks` for:
 *  - `sh-m`: `s -> M` (`M = 2^k`) for `s = (l.shl x k)` (`1 <= k <= 6`) OR `s = (l.val.bits p)` where `p` has `(fix)` (`M = 8`)!
 *  - `ac-m`: `a -> (cons s c)` for `a = (l.add s (i c))` (`s in sh-m`, `0 <= c <= 1048576`)
 *  - `ul-m`: `cd -> (list s c L)` for `cd = (l.ult (l.add s c) (i L))`
 *  - `ne-m`: `cd -> (cons s K)` for `cd = (l.eq s (i K))` / `(l.ne s (i K))` (`('eq s K)` / `('ne s K)`)
 */
// local
function xaAirR5sbFixParams(blks: readonly unknown[], b: bigint, nb: bigint, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    return xaAirR5sbFixParams(blks, al_wrap((b + 1n)), nb, xaAirR5sbFpPs(xaAirBlkParams(al_vec_ref(blks, b)), m));
  }
}

// local
function xaAirR5sbFpPs(ps: unknown, m: unknown): unknown {
  if ((ps === null)) {
    return m;
  } else {
    const p = head(ps);
    const pnm = xaAirVParamName(p);
    const isFix = (
      al_equal(al_str(xaAirVParamType(p)), "val")
        ? ((xaListLen(p) >= 3n) ? xaAirR5sbHasFixP(nth(2n, p)) : null)
        : null
    );
    return xaAirR5sbFpPs(tail(ps), (al_truthy(isFix) ? mapPut(m, pnm, true) : m));
  }
}

// local
function xaAirR5sbHasFixP(fs: unknown): unknown {
  if ((fs === null)) {
    return null;
  } else if (al_equal(al_str(head(fs)), "fix")) {
    return true;
  } else {
    return xaAirR5sbHasFixP(tail(fs));
  }
}

// local
function xaAirR5sbScanIv(iv: readonly unknown[], i: bigint, n: bigint, fixM: unknown, shM: unknown, acM: unknown, ulM: unknown, eqM: unknown): unknown {
  if ((i >= n)) {
    return [shM, acM, ulM, eqM];
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const d = xaAirR4OneDst(ins);
    if ((d === null)) {
      return xaAirR5sbScanIv(iv, al_wrap((i + 1n)), n, fixM, shM, acM, ulM, eqM);
    } else {
      if ((al_equal(op, "l.val.bits") &&
        (xaListLen(as) === 1n) &&
        al_eq(xaAirVOpTag(head(as)), sym("var")) &&
        fixM.has(xaAirVOpArg1(head(as))))) {
        return xaAirR5sbScanIv(iv, al_wrap((i + 1n)), n, fixM, mapPut(shM, d, 8n), acM, ulM, eqM);
      } else if ((al_equal(op, "l.shl") &&
        (xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))) &&
        (xaAirVOpArg1(nth(1n, as)) >= 1n) &&
        (xaAirVOpArg1(nth(1n, as)) <= 6n))) {
        return xaAirR5sbScanIv(iv, al_wrap((i + 1n)), n, fixM, mapPut(shM, d, al_wrap((1n << (xaAirVOpArg1(nth(1n, as)) & 63n)))), acM, ulM, eqM);
      } else if ((al_equal(op, "l.add") && (xaListLen(as) === 2n))) {
        const p0 = nth(0n, as);
        const p1 = nth(1n, as);
        if ((al_eq(xaAirVOpTag(p0), sym("var")) &&
          shM.has(xaAirVOpArg1(p0)) &&
          al_eq(xaAirVOpTag(p1), sym("imm-i")) &&
          al_truthy(xaAirS3FixnumP(xaAirVOpArg1(p1))) &&
          (xaAirVOpArg1(p1) >= 0n) &&
          (xaAirVOpArg1(p1) <= 1048576n))) {
          return xaAirR5sbScanIv(iv, al_wrap((i + 1n)), n, fixM, shM, mapPut(acM, d, cons(xaAirVOpArg1(p0), xaAirVOpArg1(p1))), ulM, eqM);
        } else if ((al_eq(xaAirVOpTag(p1), sym("var")) &&
          shM.has(xaAirVOpArg1(p1)) &&
          al_eq(xaAirVOpTag(p0), sym("imm-i")) &&
          al_truthy(xaAirS3FixnumP(xaAirVOpArg1(p0))) &&
          (xaAirVOpArg1(p0) >= 0n) &&
          (xaAirVOpArg1(p0) <= 1048576n))) {
          return xaAirR5sbScanIv(iv, al_wrap((i + 1n)), n, fixM, shM, mapPut(acM, d, cons(xaAirVOpArg1(p1), xaAirVOpArg1(p0))), ulM, eqM);
        } else {
          return xaAirR5sbScanIv(iv, al_wrap((i + 1n)), n, fixM, shM, acM, ulM, eqM);
        }
      } else if ((al_equal(op, "l.ult") &&
        (xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
        acM.has(xaAirVOpArg1(nth(0n, as))) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))) &&
        (xaAirVOpArg1(nth(1n, as)) > 0n) &&
        (xaAirVOpArg1(nth(1n, as)) <= 1048576n))) {
        const pr = (acM.get(xaAirVOpArg1(nth(0n, as))) ?? null);
        const lv = xaAirVOpArg1(nth(1n, as));
        if ((tail(pr) < lv)) {
          return xaAirR5sbScanIv(iv, al_wrap((i + 1n)), n, fixM, shM, acM, mapPut(ulM, d, [head(pr), tail(pr), lv]), eqM);
        } else {
          return xaAirR5sbScanIv(iv, al_wrap((i + 1n)), n, fixM, shM, acM, ulM, eqM);
        }
      } else if (((al_equal(op, "l.eq") || al_equal(op, "l.ne")) &&
        (xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))))) {
        return xaAirR5sbScanIv(iv, al_wrap((i + 1n)), n, fixM, shM, acM, ulM, mapPut(eqM, d, [al_equal(op, "l.eq"), xaAirVOpArg1(nth(0n, as)), xaAirVOpArg1(nth(1n, as))]));
      } else {
        return xaAirR5sbScanIv(iv, al_wrap((i + 1n)), n, fixM, shM, acM, ulM, eqM);
      }
    }
  }
}

// local
function xaAirR5sbScanRpo(rpo: unknown, blocks: readonly unknown[], fixM: unknown, shM: unknown, acM: unknown, ulM: unknown, eqM: unknown): unknown {
  if ((rpo === null)) {
    return [shM, acM, ulM, eqM];
  } else {
    const iv = xaAirBlkInsts(al_vec_ref(blocks, head(rpo)));
    const r = xaAirR5sbScanIv(iv, 0n, al_len(iv), fixM, shM, acM, ulM, eqM);
    return xaAirR5sbScanRpo(tail(rpo), blocks, fixM, nth(0n, r), nth(1n, r), nth(2n, r), nth(3n, r));
  }
}

// local
function xaAirR5sbDomCoveredP(b: bigint, blocks: readonly unknown[], idom: unknown, pc: unknown, it: unknown, ulM: unknown, s: unknown, c2: bigint, lv: bigint, m: bigint, fuel: bigint): unknown {
  if (((b <= 0n) || (fuel <= 0n))) {
    return null;
  } else {
    const p = (vecp(idom) ? al_vec_ref(idom, b) : (idom.get(b) ?? null));
    if (((p === null) || (p < 0n) || (p === b))) {
      return null;
    } else {
      const pblk = al_vec_ref(blocks, p);
      const ptm = xaAirBlkTerm(pblk);
      const bnm = al_str(xaAirBlkName(al_vec_ref(blocks, b)));
      const hit = (
        al_equal((pc.get(b) ?? null), 1n)
          ? (
            (!it.has(bnm))
              ? (
                (!(ptm === null))
                  ? (
                    al_equal(al_str(xaAirTermOp(ptm)), "br")
                      ? (
                        (xaListLen(xaAirTermArgs(ptm)) >= 3n)
                          ? (
                            al_eq(xaAirVOpTag(nth(0n, xaAirTermArgs(ptm))), sym("var"))
                              ? (
                                al_eq(xaAirVOpTag(nth(1n, xaAirTermArgs(ptm))), sym("blk-ref"))
                                  ? (
                                    al_equal(al_str(xaAirVOpArg1(nth(1n, xaAirTermArgs(ptm)))), bnm)
                                      ? (
                                        al_eq(xaAirVOpTag(nth(2n, xaAirTermArgs(ptm))), sym("blk-ref"))
                                          ? (
                                            (!(al_equal(al_str(xaAirVOpArg1(nth(2n, xaAirTermArgs(ptm)))), bnm)))
                                              ? (() => {
                                                const u = (ulM.get(xaAirVOpArg1(nth(0n, xaAirTermArgs(ptm)))) ?? null);
                                                return (
                                                  al_bool((!(u === null))) &&
                                                  (
                                                    al_equal(nth(0n, u), s) &&
                                                    (
                                                      al_bool((nth(2n, u) === lv)) &&
                                                      (
                                                        al_bool((nth(1n, u) <= c2)) &&
                                                        al_bool((al_div(al_wrap((al_wrap((lv - 1n)) - nth(1n, u))), m) === al_div(al_wrap((al_wrap((lv - 1n)) - c2)), m)))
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
              )
              : null
          )
          : null
      );
      if (al_truthy(hit)) {
        return true;
      } else {
        return xaAirR5sbDomCoveredP(p, blocks, idom, pc, it, ulM, s, c2, lv, m, al_wrap((fuel - 1n)));
      }
    }
  }
}

/** True when a dominating single-pred branch proves `s != kval`! */
// local
function xaAirR5sbDomNeP(b: bigint, blocks: readonly unknown[], idom: unknown, pc: unknown, it: unknown, eqM: unknown, s: unknown, kval: bigint, fuel: bigint): unknown {
  if (((b <= 0n) || (fuel <= 0n))) {
    return null;
  } else {
    const p = (vecp(idom) ? al_vec_ref(idom, b) : (idom.get(b) ?? null));
    if (((p === null) || (p < 0n) || (p === b))) {
      return null;
    } else {
      const pblk = al_vec_ref(blocks, p);
      const ptm = xaAirBlkTerm(pblk);
      const bnm = al_str(xaAirBlkName(al_vec_ref(blocks, b)));
      const hit = (
        al_equal((pc.get(b) ?? null), 1n)
          ? (
            (!it.has(bnm))
              ? (
                (!(ptm === null))
                  ? (
                    al_equal(al_str(xaAirTermOp(ptm)), "br")
                      ? (
                        (xaListLen(xaAirTermArgs(ptm)) >= 3n)
                          ? (
                            al_eq(xaAirVOpTag(nth(0n, xaAirTermArgs(ptm))), sym("var"))
                              ? (
                                al_eq(xaAirVOpTag(nth(1n, xaAirTermArgs(ptm))), sym("blk-ref"))
                                  ? (
                                    al_eq(xaAirVOpTag(nth(2n, xaAirTermArgs(ptm))), sym("blk-ref"))
                                      ? (() => {
                                        const tNm = al_str(xaAirVOpArg1(nth(1n, xaAirTermArgs(ptm))));
                                        const fNm = al_str(xaAirVOpArg1(nth(2n, xaAirTermArgs(ptm))));
                                        const isT = (al_equal(tNm, bnm) && al_bool((!(al_equal(fNm, bnm)))));
                                        const isF = (al_equal(fNm, bnm) && al_bool((!(al_equal(tNm, bnm)))));
                                        const eqi = (eqM.get(xaAirVOpArg1(nth(0n, xaAirTermArgs(ptm)))) ?? null);
                                        return (
                                          (!(eqi === null))
                                            ? (
                                              al_equal(nth(1n, eqi), s)
                                                ? (
                                                  al_equal(nth(2n, eqi), kval)
                                                    ? al_or((al_truthy(nth(0n, eqi)) ? isF : null), () => ((!(al_truthy(nth(0n, eqi)))) ? isT : null))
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
                      )
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      );
      if (al_truthy(hit)) {
        return true;
      } else {
        return xaAirR5sbDomNeP(p, blocks, idom, pc, it, eqM, s, kval, al_wrap((fuel - 1n)));
      }
    }
  }
}

/**
 * Rewrite `(l.ult (l.add s c) (i L))`:
 *   (R5-5) dominated same-bucket stride BCE -> `(l.eq (i 0) (i 0))` (TRUE)
 *   (R5-6) `0 < c <= M` and (`c < M` or `s != -M` dominates) -> `(l.ult s (i (L - c)))` (drops `lea c(s)`!)
 */
// local
function xaAirR5sbRwIv(iv: readonly unknown[], i: bigint, n: bigint, b: bigint, blocks: readonly unknown[], idom: unknown, pc: unknown, it: unknown, shM: unknown, ulM: unknown, eqM: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return cons((al_truthy(chg) ? xaAirListToVec(reverse(acc)) : iv), chg);
  } else {
    const ins = al_vec_ref(iv, i);
    const d = xaAirR4OneDst(ins);
    const u = ((d === null) ? null : (ulM.get(d) ?? null));
    if (((u === null) || (!(xaAirInstFacts(ins) === null)))) {
      return xaAirR5sbRwIv(iv, al_wrap((i + 1n)), n, b, blocks, idom, pc, it, shM, ulM, eqM, cons(ins, acc), chg);
    } else {
      const s = nth(0n, u);
      const c = nth(1n, u);
      const lv = nth(2n, u);
      const m = (shM.get(s) ?? null);
      if (al_truthy(xaAirR5sbDomCoveredP(b, blocks, idom, pc, it, ulM, s, c, lv, m, 28n))) {
        const ni = xaAirMkInst(
          xaAirInstDsts(ins),
          "l.eq",
          [[sym("imm-i"), 0n], [sym("imm-i"), 0n]],
          null,
          xaAirInstSrc(ins),
          xaAirInstAttrs(ins)
        );
        return xaAirR5sbRwIv(iv, al_wrap((i + 1n)), n, b, blocks, idom, pc, it, shM, ulM, eqM, cons(ni, acc), true);
      } else if (((c > 0n) &&
        (c <= m) &&
        (c < lv) &&
        ((c < m) || al_truthy(xaAirR5sbDomNeP(b, blocks, idom, pc, it, eqM, s, al_wrap((0n - m)), 24n))))) {
        const ni = xaAirMkInst(
          xaAirInstDsts(ins),
          "l.ult",
          [[sym("var"), s], [sym("imm-i"), al_wrap((lv - c))]],
          null,
          xaAirInstSrc(ins),
          xaAirInstAttrs(ins)
        );
        return xaAirR5sbRwIv(iv, al_wrap((i + 1n)), n, b, blocks, idom, pc, it, shM, ulM, eqM, cons(ni, acc), true);
      } else {
        return xaAirR5sbRwIv(iv, al_wrap((i + 1n)), n, b, blocks, idom, pc, it, shM, ulM, eqM, cons(ins, acc), chg);
      }
    }
  }
}

// local
function xaAirR5sbRwBlks(blks: readonly unknown[], b: bigint, nb: bigint, idom: unknown, pc: unknown, it: unknown, shM: unknown, ulM: unknown, eqM: unknown, acc: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return cons((al_truthy(chg) ? xaAirListToVec(reverse(acc)) : blks), chg);
  } else {
    const blk = al_vec_ref(blks, b);
    const iv = xaAirBlkInsts(blk);
    const r = xaAirR5sbRwIv(iv, 0n, al_len(iv), b, blks, idom, pc, it, shM, ulM, eqM, null, null);
    if (al_truthy(tail(r))) {
      return xaAirR5sbRwBlks(blks, al_wrap((b + 1n)), nb, idom, pc, it, shM, ulM, eqM, cons(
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
      return xaAirR5sbRwBlks(blks, al_wrap((b + 1n)), nb, idom, pc, it, shM, ulM, eqM, cons(blk, acc), chg);
    }
  }
}

export function xaAirOptR5StrideBceFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    if (((nb < 3n) || (!(al_truthy(xaAirR4NoRegP(blks, 0n, nb)))))) {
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
        const it = xaAirDbpInstTgtsBlks(blks, 0n, nb, new Map());
        const fixM = xaAirR5sbFixParams(blks, 0n, nb, new Map());
        const sc = xaAirR5sbScanRpo(rpo, blks, fixM, new Map(), new Map(), new Map(), new Map());
        const r = xaAirR5sbRwBlks(blks, 0n, nb, idom, pc, it, nth(0n, sc), nth(2n, sc), nth(3n, sc), null, null);
        if (al_truthy(tail(r))) {
          return xaAirOptLFnCore(xaAirOptLCfgDce(xaAirOptRebuildFn(fn, head(r))));
        } else {
          return fn;
        }
      }
    }
  }
}

/** Collect `v -> w` for every `v = (l.fix.word w)` carrying `(attr tag0 t)` (where `l.val.bits(v) == w` identically!). */
// local
function xaAirR5ubTag0Fws(blks: readonly unknown[], b: bigint, nb: bigint, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    return xaAirR5ubTag0Fws(blks, al_wrap((b + 1n)), nb, xaAirR5ubT0Iv(xaAirBlkInsts(al_vec_ref(blks, b)), 0n, al_len(xaAirBlkInsts(al_vec_ref(blks, b))), m));
  }
}

/** Verify `(attr tag0 t)` explicitly (reject `(attr tag0 nil)`!). */
// local
function xaAirR5ubTag0TrueP(attrs: unknown): unknown {
  if ((attrs === null)) {
    return null;
  } else if ((pairp(head(attrs)) &&
    al_equal(al_str(head(head(attrs))), "tag0") &&
    pairp(tail(head(attrs))) &&
    al_eq(head(tail(head(attrs))), true))) {
    return true;
  } else {
    return xaAirR5ubTag0TrueP(tail(attrs));
  }
}

// local
function xaAirR5ubT0Iv(iv: readonly unknown[], i: bigint, n: bigint, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const ins = al_vec_ref(iv, i);
    const d = xaAirR4OneDst(ins);
    const as = xaAirInstArgs(ins);
    if (((!(d === null)) &&
      al_equal(al_str(xaAirInstOp(ins)), "l.fix.word") &&
      (xaListLen(as) === 1n) &&
      al_eq(xaAirVOpTag(head(as)), sym("var")) &&
      al_truthy(xaAirR5ubTag0TrueP(xaAirInstAttrs(ins))))) {
      return xaAirR5ubT0Iv(iv, al_wrap((i + 1n)), n, mapPut(m, d, xaAirVOpArg1(head(as))));
    } else {
      return xaAirR5ubT0Iv(iv, al_wrap((i + 1n)), n, m);
    }
  }
}

/**
 * Check every edge targeting `hnm` at param index `k`: every arg must be a `var`; backedges (dominated by `hbid`)
 * MUST pass a `tag0` `l.fix.word` var (so zero `l.val.bits` is ever inserted inside the loop!).
 */
// local
function xaAirR5ubEdgesOk(blks: readonly unknown[], b: bigint, nb: bigint, hbid: bigint, hnm: unknown, k: bigint, idom: unknown, t0M: unknown): unknown {
  if ((b >= nb)) {
    return true;
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blks, b));
    if (((tm === null) || al_truthy(xaAirR5ubOpsOk(xaAirTermArgs(tm), b, hbid, hnm, k, idom, nb, t0M)))) {
      return xaAirR5ubEdgesOk(blks, al_wrap((b + 1n)), nb, hbid, hnm, k, idom, t0M);
    } else {
      return null;
    }
  }
}

// local
function xaAirR5ubOpsOk(ops: unknown, b: bigint, hbid: bigint, hnm: unknown, k: bigint, idom: unknown, nb: bigint, t0M: unknown): unknown {
  if ((ops === null)) {
    return true;
  } else {
    const a = head(ops);
    const tg = xaAirVOpTag(a);
    if ((al_eq(tg, sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(a)), hnm))) {
      const as = xaAirVOpArg2(a);
      if (((k >= xaListLen(as)) || (!(al_eq(xaAirVOpTag(nth(k, as)), sym("var")))))) {
        return null;
      } else {
        const vn = xaAirVOpArg1(nth(k, as));
        if ((al_truthy(xaAirR1DomP(hbid, b, idom, nb)) && (!t0M.has(vn)))) {
          return null;
        } else {
          return xaAirR5ubOpsOk(tail(ops), b, hbid, hnm, k, idom, nb, t0M);
        }
      }
    } else if (al_eq(tg, sym("sw-arm"))) {
      return null;
    } else {
      return xaAirR5ubOpsOk(tail(ops), b, hbid, hnm, k, idom, nb, t0M);
    }
  }
}

/** Find `(list vb-idx vb-nm)` if `iv` of `H` contains `vb = (l.val.bits pnm)` with `null facts/attrs`, else nil. */
// local
function xaAirR5ubFindVb(iv: readonly unknown[], i: bigint, n: bigint, pnm: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(iv, i);
    const d = xaAirR4OneDst(ins);
    const as = xaAirInstArgs(ins);
    if (((!(d === null)) &&
      (xaAirInstFacts(ins) === null) &&
      (xaAirInstAttrs(ins) === null) &&
      al_equal(al_str(xaAirInstOp(ins)), "l.val.bits") &&
      (xaListLen(as) === 1n) &&
      al_eq(xaAirVOpTag(head(as)), sym("var")) &&
      al_equal(xaAirVOpArg1(head(as)), pnm))) {
      return [i, d];
    } else {
      return xaAirR5ubFindVb(iv, al_wrap((i + 1n)), n, pnm);
    }
  }
}

/**
 * Check if `hbid`'s `k`-th param `pnm` is loop-invariant: every backedge passes `pnm` itself, and a single non-backedge
 * preheader `pre-id` passes a `var` `init-var` (so `pnm` can be dropped from `H` and `vbnm = (l.val.bits init-var)`
 * hoisted directly into `pre-id`, eliminating loop-header parallel copies and exposing `vbnm` to `R5-8B`!).
 */
// local
function xaAirR5ubInvPre(blks: readonly unknown[], b: bigint, nb: bigint, hbid: bigint, hnm: unknown, k: bigint, pnm: unknown, idom: unknown, found: unknown): unknown {
  if ((b >= nb)) {
    return found;
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blks, b));
    if ((tm === null)) {
      return xaAirR5ubInvPre(blks, al_wrap((b + 1n)), nb, hbid, hnm, k, pnm, idom, found);
    } else {
      const r = xaAirR5ubIpOps(xaAirTermArgs(tm), b, hbid, hnm, k, pnm, idom, nb, found);
      if (al_eq(r, sym("bad"))) {
        return sym("bad");
      } else {
        return xaAirR5ubInvPre(blks, al_wrap((b + 1n)), nb, hbid, hnm, k, pnm, idom, r);
      }
    }
  }
}

// local
function xaAirR5ubIpOps(ops: unknown, b: bigint, hbid: bigint, hnm: unknown, k: bigint, pnm: unknown, idom: unknown, nb: bigint, found: unknown): unknown {
  if ((ops === null)) {
    return found;
  } else {
    const a = head(ops);
    const tg = xaAirVOpTag(a);
    if ((al_eq(tg, sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(a)), hnm))) {
      const as = xaAirVOpArg2(a);
      if (((k >= xaListLen(as)) || (!(al_eq(xaAirVOpTag(nth(k, as)), sym("var")))))) {
        return sym("bad");
      } else {
        const vn = xaAirVOpArg1(nth(k, as));
        if (al_truthy(xaAirR1DomP(hbid, b, idom, nb))) {
          if (al_equal(vn, pnm)) {
            return xaAirR5ubIpOps(tail(ops), b, hbid, hnm, k, pnm, idom, nb, found);
          } else {
            return sym("bad");
          }
        } else if ((!(found === null))) {
          return sym("bad");
        } else {
          return xaAirR5ubIpOps(tail(ops), b, hbid, hnm, k, pnm, idom, nb, cons(b, vn));
        }
      }
    } else if (al_eq(tg, sym("sw-arm"))) {
      return sym("bad");
    } else {
      return xaAirR5ubIpOps(tail(ops), b, hbid, hnm, k, pnm, idom, nb, found);
    }
  }
}

/** Drop `k`-th arg on every `blk-ref` targeting `hnm`. */
// local
function xaAirR5ubDropKOps(ops: unknown, hnm: unknown, k: bigint, acc: unknown): unknown {
  if ((ops === null)) {
    return reverse(acc);
  } else {
    const a = head(ops);
    const tg = xaAirVOpTag(a);
    if ((al_eq(tg, sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(a)), hnm))) {
      return xaAirR5ubDropKOps(tail(ops), hnm, k, cons([sym("blk-ref"), hnm, xaAirR4d2DropNth(xaAirVOpArg2(a), k, 0n, null)], acc));
    } else {
      return xaAirR5ubDropKOps(tail(ops), hnm, k, cons(a, acc));
    }
  }
}

// local
function xaAirR5ubHoistInvBlks(blks: readonly unknown[], b: bigint, nb: bigint, hbid: bigint, hnm: unknown, k: bigint, vbI: bigint, preId: bigint, preIns: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blks, b);
    const iv0 = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const iv1 = ((b === hbid) ? xaAirR5ubDropIdx(iv0, 0n, al_len(iv0), vbI, null) : ((b === preId) ? xaAirListToVec(xaAppendFast(reverse(xaAirOptGvnPrefix(iv0, 0n, al_len(iv0), null)), [preIns])) : iv0));
    const ps1 = ((b === hbid) ? xaAirR4d2DropNth(xaAirBlkParams(blk), k, 0n, null) : xaAirBlkParams(blk));
    const tm1 = (
      (tm === null)
        ? null
        : xaAirMkTerm(
          xaAirTermOp(tm),
          xaAirR5ubDropKOps(xaAirTermArgs(tm), hnm, k, null),
          xaAirTermSrc(tm),
          xaAirTermAttrs(tm)
        )
    );
    return xaAirR5ubHoistInvBlks(blks, al_wrap((b + 1n)), nb, hbid, hnm, k, vbI, preId, preIns, cons(xaAirMkBlk(b, xaAirBlkName(blk), ps1, iv1, tm1, xaAirBlkAttrs(blk)), acc));
  }
}

/**
 * Find a qualifying `(list hbid k pnm vb-idx vb-nm inv-pre-or-nil)` on a loop-header block!
 * Matches BOTH:
 *  (a) loop-invariant `val` param (`hbid > 0`, `pre-id` dominates `hbid`, `pnm` passed unchanged on all backedges -> hoisted!), AND
 *  (b) `tag0` `l.fix.word` loop-varying `val` param (unboxed in-place to `i64`!).
 */
// local
function xaAirR5ubFind(fn: unknown, blks: readonly unknown[], b: bigint, nb: bigint, idom: unknown, it: unknown, ucM: unknown, t0M: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const blk = al_vec_ref(blks, b);
    const at = xaAirBlkAttrs(blk);
    const bnm = al_str(xaAirBlkName(blk));
    if ((((b === 0n) && al_truthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "raw-mv"))) ||
      (!(al_truthy(xaAirVHasAttrP(at, "loop-header")))) ||
      al_truthy(xaAirVHasAttrP(at, "handler")) ||
      it.has(bnm))) {
      return xaAirR5ubFind(fn, blks, al_wrap((b + 1n)), nb, idom, it, ucM, t0M);
    } else {
      const hit = xaAirR5ubFindPs(fn, blks, b, nb, bnm, xaAirBlkParams(blk), 0n, xaAirBlkInsts(blk), idom, ucM, t0M);
      if ((!(hit === null))) {
        return hit;
      } else {
        return xaAirR5ubFind(fn, blks, al_wrap((b + 1n)), nb, idom, it, ucM, t0M);
      }
    }
  }
}

/**
 * True when any backedge to `hnm` at param `k` passes a `l.fix.word` wrapping `(l.add ...)` (counting IV at `b0`
 * belongs to x86-64's AVX2 u64 loop vectorizer, so `R5-8A` leaves `b0` counting IVs intact while unboxing pointer/list IVs!).
 */
// local
function xaAirR5ubIsAddVarP(blks: readonly unknown[], b: bigint, nb: bigint, vnm: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else if (al_truthy(xaAirR5ubIvIsAdd(xaAirBlkInsts(al_vec_ref(blks, b)), 0n, al_len(xaAirBlkInsts(al_vec_ref(blks, b))), vnm))) {
    return true;
  } else {
    return xaAirR5ubIsAddVarP(blks, al_wrap((b + 1n)), nb, vnm);
  }
}

// local
function xaAirR5ubIvIsAdd(iv: readonly unknown[], i: bigint, n: bigint, vnm: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(iv, i);
    const d = xaAirR4OneDst(ins);
    if ((al_equal(d, vnm) &&
      (al_equal(al_str(xaAirInstOp(ins)), "l.add") || al_equal(al_str(xaAirInstOp(ins)), "l.sub")))) {
      return true;
    } else {
      return xaAirR5ubIvIsAdd(iv, al_wrap((i + 1n)), n, vnm);
    }
  }
}

// local
function xaAirR5ubB0CountingP(blks: readonly unknown[], b: bigint, nb: bigint, hnm: unknown, k: bigint, t0M: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blks, b));
    if (((!(tm === null)) && al_truthy(xaAirR5ubOpsCntP(xaAirTermArgs(tm), blks, nb, hnm, k, t0M)))) {
      return true;
    } else {
      return xaAirR5ubB0CountingP(blks, al_wrap((b + 1n)), nb, hnm, k, t0M);
    }
  }
}

// local
function xaAirR5ubOpsCntP(ops: unknown, blks: readonly unknown[], nb: bigint, hnm: unknown, k: bigint, t0M: unknown): unknown {
  if ((ops === null)) {
    return null;
  } else {
    const a = head(ops);
    const tg = xaAirVOpTag(a);
    if ((al_eq(tg, sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(a)), hnm))) {
      const as = xaAirVOpArg2(a);
      const vn = xaAirVOpArg1(nth(k, as));
      if ((t0M.has(vn) && al_truthy(xaAirR5ubIsAddVarP(blks, 0n, nb, (t0M.get(vn) ?? null))))) {
        return true;
      } else {
        return xaAirR5ubOpsCntP(tail(ops), blks, nb, hnm, k, t0M);
      }
    } else {
      return xaAirR5ubOpsCntP(tail(ops), blks, nb, hnm, k, t0M);
    }
  }
}

/**
 * True when `fn` contains `l.shr` (unsigned 64-bit shift used by x86-64 AVX2 u64 loop vectorizer Mode 1/2,
 * which expects its counting `val (fix)` IV at `+8` to stay intact for `add $0xc0, jo` lowering).
 */
// local
function xaAirR5ubHasUshrP(blks: readonly unknown[], b: bigint, nb: bigint): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const iv = xaAirBlkInsts(al_vec_ref(blks, b));
    if (al_truthy(xaAirR5ubIvHasUshr(iv, 0n, al_len(iv)))) {
      return true;
    } else {
      return xaAirR5ubHasUshrP(blks, al_wrap((b + 1n)), nb);
    }
  }
}

// local
function xaAirR5ubIvHasUshr(iv: readonly unknown[], i: bigint, n: bigint): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_equal(al_str(xaAirInstOp(al_vec_ref(iv, i))), "l.shr")) {
    return true;
  } else {
    return xaAirR5ubIvHasUshr(iv, al_wrap((i + 1n)), n);
  }
}

/**
 * Verify EVERY use of `pnm` across ALL instructions & terminators in `blks` is ONLY:
 *  (1) instruction `vb-i` in `hbid` (`vb = (l.val.bits pnm)`), OR
 *  (2) arg index `k` of a `(blk-ref hnm ...)` targeting `hnm` (never any other inst, arg index, or non-`hnm` target!).
 */
// local
function xaAirR5ubInvUsesOk(blks: readonly unknown[], b: bigint, nb: bigint, hbid: bigint, hnm: unknown, k: bigint, vbI: bigint, pnm: unknown): unknown {
  if ((b >= nb)) {
    return true;
  } else {
    const blk = al_vec_ref(blks, b);
    const iv = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    if ((al_truthy(xaAirR5ubIuIv(iv, 0n, al_len(iv), al_bool((b === hbid)), vbI, pnm)) &&
      ((tm === null) || al_truthy(xaAirR5ubIuOps(xaAirTermArgs(tm), hnm, k, pnm))))) {
      return xaAirR5ubInvUsesOk(blks, al_wrap((b + 1n)), nb, hbid, hnm, k, vbI, pnm);
    } else {
      return null;
    }
  }
}

// local
function xaAirR5ubIuIv(iv: readonly unknown[], i: bigint, n: bigint, isH: unknown, vbI: bigint, pnm: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else if ((al_truthy(isH) && (i === vbI))) {
    return xaAirR5ubIuIv(iv, al_wrap((i + 1n)), n, isH, vbI, pnm);
  } else if ((xaAirR4InstVars(al_vec_ref(iv, i), new Map())).has(pnm)) {
    return null;
  } else {
    return xaAirR5ubIuIv(iv, al_wrap((i + 1n)), n, isH, vbI, pnm);
  }
}

// local
function xaAirR5ubIuOps(ops: unknown, hnm: unknown, k: bigint, pnm: unknown): unknown {
  if ((ops === null)) {
    return true;
  } else {
    const a = head(ops);
    const tg = xaAirVOpTag(a);
    if ((al_eq(tg, sym("var")) && al_equal(xaAirVOpArg1(a), pnm))) {
      return null;
    } else if ((al_eq(tg, sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(a)), hnm))) {
      if (al_truthy(xaAirR5ubIuBargs(xaAirVOpArg2(a), 0n, k, pnm))) {
        return xaAirR5ubIuOps(tail(ops), hnm, k, pnm);
      } else {
        return null;
      }
    } else if (al_eq(tg, sym("blk-ref"))) {
      if ((xaAirR4CollectVarsOps(xaAirVOpArg2(a), new Map())).has(pnm)) {
        return null;
      } else {
        return xaAirR5ubIuOps(tail(ops), hnm, k, pnm);
      }
    } else if (al_eq(tg, sym("sw-arm"))) {
      return null;
    } else {
      return xaAirR5ubIuOps(tail(ops), hnm, k, pnm);
    }
  }
}

// local
function xaAirR5ubIuBargs(as: unknown, i: bigint, k: bigint, pnm: unknown): unknown {
  if ((as === null)) {
    return true;
  } else if (((!(i === k)) &&
    al_eq(xaAirVOpTag(head(as)), sym("var")) &&
    al_equal(xaAirVOpArg1(head(as)), pnm))) {
    return null;
  } else {
    return xaAirR5ubIuBargs(tail(as), al_wrap((i + 1n)), k, pnm);
  }
}

// local
function xaAirR5ubFindPs(fn: unknown, blks: readonly unknown[], b: bigint, nb: bigint, bnm: unknown, ps: unknown, k: bigint, iv: readonly unknown[], idom: unknown, ucM: unknown, t0M: unknown): unknown {
  if ((ps === null)) {
    return null;
  } else {
    const p = head(ps);
    const pnm = xaAirVParamName(p);
    const ty = al_str(xaAirVParamType(p));
    const isFix = (al_equal(ty, "val") ? ((xaListLen(p) >= 3n) ? xaAirR5sbHasFixP(nth(2n, p)) : null) : null);
    if ((al_truthy(isFix) && al_truthy(xaAirR2uFactsCleanP(fn, blks, mapPut(new Map(), pnm, true))))) {
      const vb = xaAirR5ubFindVb(iv, 0n, al_len(iv), pnm);
      if ((vb === null)) {
        return xaAirR5ubFindPs(fn, blks, b, nb, bnm, tail(ps), al_wrap((k + 1n)), iv, idom, ucM, t0M);
      } else {
        const ip = (
          ((b > 0n) && al_truthy(xaAirR5ubInvUsesOk(blks, 0n, nb, b, bnm, k, nth(0n, vb), pnm)))
            ? xaAirR5ubInvPre(blks, 0n, nb, b, bnm, k, pnm, idom, null)
            : sym("bad")
        );
        if (((!(ip === null)) &&
          (!(al_eq(ip, sym("bad")))) &&
          al_truthy(xaAirR1DomP(head(ip), b, idom, nb)))) {
          return [b, k, pnm, nth(0n, vb), nth(1n, vb), ip];
        } else if ((al_equal((ucM.get(pnm) ?? null), 1n) &&
          al_truthy(xaAirR5ubEdgesOk(blks, 0n, nb, b, bnm, k, idom, t0M)) &&
          ((!(al_truthy(xaAirR5ubB0CountingP(blks, 0n, nb, bnm, k, t0M)))) ||
            ((b > 0n) && (!(al_truthy(xaAirR5ubHasUshrP(blks, 0n, nb)))))))) {
          return [b, k, pnm, nth(0n, vb), nth(1n, vb), null];
        } else {
          return xaAirR5ubFindPs(fn, blks, b, nb, bnm, tail(ps), al_wrap((k + 1n)), iv, idom, ucM, t0M);
        }
      }
    } else {
      return xaAirR5ubFindPs(fn, blks, b, nb, bnm, tail(ps), al_wrap((k + 1n)), iv, idom, ucM, t0M);
    }
  }
}

/** Rewrite edges targeting `hnm` at param `k`: `tag0` `l.fix.word` passes `w` directly; preheader `val` inserts `l.val.bits`! */
// local
function xaAirR5ubRwOps(ops: unknown, hnm: unknown, k: bigint, t0M: unknown, vt: unknown, taken: unknown, insAcc: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return [reverse(acc), reverse(insAcc), taken];
  } else {
    const a = head(ops);
    const tg = xaAirVOpTag(a);
    if ((al_eq(tg, sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(a)), hnm))) {
      const as = xaAirVOpArg2(a);
      const vn = xaAirVOpArg1(nth(k, as));
      if (t0M.has(vn)) {
        return xaAirR5ubRwOps(tail(ops), hnm, k, t0M, vt, taken, insAcc, cons(
          [sym("blk-ref"), hnm, xaAirR4ufSetNth(as, k, [sym("var"), (t0M.get(vn) ?? null)], 0n, null)],
          acc
        ));
      } else {
        const bn = xaAirOptLoopFreshBlk("_r5ub_", "", al_len(taken), vt, taken);
        const bi = xaAirMkInst([[bn, "i64"]], "l.val.bits", [[sym("var"), vn]], null, null, null);
        return xaAirR5ubRwOps(tail(ops), hnm, k, t0M, vt, mapPut(taken, bn, true), cons(bi, insAcc), cons([sym("blk-ref"), hnm, xaAirR4ufSetNth(as, k, [sym("var"), bn], 0n, null)], acc));
      }
    } else {
      return xaAirR5ubRwOps(tail(ops), hnm, k, t0M, vt, taken, insAcc, cons(a, acc));
    }
  }
}

// local
function xaAirR5ubDropIdx(iv: readonly unknown[], i: bigint, n: bigint, dropI: bigint, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaAirR5ubDropIdx(iv, al_wrap((i + 1n)), n, dropI, ((i === dropI) ? acc : cons(al_vec_ref(iv, i), acc)));
  }
}

// local
function xaAirR5ubRwBlks(blks: readonly unknown[], b: bigint, nb: bigint, hbid: bigint, hnm: unknown, k: bigint, vbI: bigint, vbnm: unknown, t0M: unknown, vt: unknown, taken: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blks, b);
    const iv0 = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const iv1 = ((b === hbid) ? xaAirR5ubDropIdx(iv0, 0n, al_len(iv0), vbI, null) : iv0);
    const ps1 = (
      (b === hbid)
        ? xaAirR4ufSetNth(xaAirBlkParams(blk), k, [vbnm, "i64"], 0n, null)
        : xaAirBlkParams(blk)
    );
    const rr = (
      (tm === null)
        ? [null, null, taken]
        : xaAirR5ubRwOps(xaAirTermArgs(tm), hnm, k, t0M, vt, taken, null, null)
    );
    const iv2 = (
      (nth(1n, rr) === null)
        ? iv1
        : xaAirListToVec(xaAppendFast(reverse(xaAirOptGvnPrefix(iv1, 0n, al_len(iv1), null)), nth(1n, rr)))
    );
    const tm1 = (
      (tm === null)
        ? null
        : xaAirMkTerm(xaAirTermOp(tm), nth(0n, rr), xaAirTermSrc(tm), xaAirTermAttrs(tm))
    );
    const nbk = xaAirMkBlk(b, xaAirBlkName(blk), ps1, iv2, tm1, xaAirBlkAttrs(blk));
    return xaAirR5ubRwBlks(blks, al_wrap((b + 1n)), nb, hbid, hnm, k, vbI, vbnm, t0M, vt, nth(2n, rr), cons(nbk, acc));
  }
}

// local
function xaAirR5ubParamVars(ps: unknown, k: bigint, i: bigint, repOp: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    return xaAirR5ubParamVars(tail(ps), k, al_wrap((i + 1n)), repOp, cons(((i === k) ? repOp : [sym("var"), xaAirVParamName(head(ps))]), acc));
  }
}

// local
function xaAirR5ubFreshPs(ps: unknown, k: bigint, i: bigint, vbnm: unknown, vt: unknown, taken: unknown, psAcc: unknown, subM: unknown): unknown {
  if ((ps === null)) {
    return [reverse(psAcc), subM, taken];
  } else {
    const p = head(ps);
    const nm = xaAirVParamName(p);
    if ((i === k)) {
      return xaAirR5ubFreshPs(tail(ps), k, al_wrap((i + 1n)), vbnm, vt, taken, cons([vbnm, "i64"], psAcc), subM);
    } else {
      const nn = xaAirOptLoopFreshBlk("_r5lp_", "", i, vt, taken);
      const np = ((xaListLen(p) >= 3n) ? [nn, nth(1n, p), nth(2n, p)] : [nn, nth(1n, p)]);
      return xaAirR5ubFreshPs(tail(ps), k, al_wrap((i + 1n)), vbnm, vt, mapPut(taken, nn, true), cons(np, psAcc), mapPut(subM, nm, [sym("var"), nn]));
    }
  }
}

/**
 * If `hbid == 0`, split a tiny entry preheader `pre0(fn-params) -> jump loop0(..., l.val.bits(p_k), ...)` and give
 * `loop0` fresh block-param names (updating all uses in `loop0..end` via `sub-m`, zero duplicate SSA defs!).
 */
// local
function xaAirR5ubApply(fn: unknown, blks: readonly unknown[], nb: bigint, hit: unknown, t0M: unknown): unknown {
  const hbid = nth(0n, hit);
  const k = nth(1n, hit);
  const pnm = nth(2n, hit);
  const vbI = nth(3n, hit);
  const vbnm = nth(4n, hit);
  const ip = nth(5n, hit);
  const vt = xaAirFnValtbl(fn);
  const bi = xaAirFnBlkidx(fn);
  const hnm = al_str(xaAirBlkName(al_vec_ref(blks, hbid)));
  if ((!(ip === null))) {
    const preIns = xaAirMkInst([[vbnm, "i64"]], "l.val.bits", [[sym("var"), tail(ip)]], null, null, null);
    return xaAirOptLFnCore(
      xaAirOptRebuildFn(
        fn,
        xaAirR5ubHoistInvBlks(blks, 0n, nb, hbid, hnm, k, vbI, head(ip), preIns, null)
      )
    );
  } else if ((hbid > 0n)) {
    return xaAirOptLFnCore(
      xaAirOptRebuildFn(
        fn,
        xaAirR5ubRwBlks(blks, 0n, nb, hbid, hnm, k, vbI, vbnm, t0M, vt, new Map(), null)
      )
    );
  } else {
    const b0 = al_vec_ref(blks, 0n);
    const ps0 = xaAirBlkParams(b0);
    const fp = xaAirR5ubFreshPs(ps0, k, 0n, vbnm, vt, new Map(), null, new Map());
    const lpPs = nth(0n, fp);
    const subM = nth(1n, fp);
    const tk0 = nth(2n, fp);
    if (((al_len(subM) > 0n) && (!(al_truthy(xaAirR2uFactsCleanP(fn, blks, subM)))))) {
      return fn;
    } else {
      const preNm = xaAirOptLoopFreshBlk("_r5pre_", "", 0n, bi, new Map());
      const pbNm = xaAirOptLoopFreshBlk("_r5pb_", "", 0n, vt, tk0);
      const preI = xaAirMkInst([[pbNm, "i64"]], "l.val.bits", [[sym("var"), pnm]], null, null, null);
      const preArgs = xaAirR5ubParamVars(ps0, k, 0n, [sym("var"), pbNm], null);
      const preBlk = xaAirMkBlk(
        0n,
        preNm,
        ps0,
        xaAirListToVec([preI]),
        xaAirMkTerm("jump", [[sym("blk-ref"), hnm, preArgs]], null, null),
        null
      );
      const b1 = xaAirR5ubRwBlks(blks, 0n, nb, 0n, hnm, k, vbI, vbnm, t0M, vt, mapPut(tk0, pbNm, true), null);
      const b1s = ((al_len(subM) === 0n) ? b1 : xaAirR5SubBlks(b1, 0n, nb, subM, null));
      const h0 = al_vec_ref(b1s, 0n);
      const nh0 = xaAirMkBlk(0n, xaAirBlkName(h0), lpPs, xaAirBlkInsts(h0), xaAirBlkTerm(h0), xaAirBlkAttrs(h0));
      const b2 = xaAirR2ApplyEdits(b1s, 0n, nb, mapPut(new Map(), 0n, nh0), null);
      const all = xaAirListToVec(cons(preBlk, reverse(xaAirOptGvnPrefix(b2, 0n, nb, null))));
      return xaAirOptLFnCore(xaAirOptRebuildFn(fn, all));
    }
  }
}

// local
function xaAirR5ubRounds(fn: unknown, rem: bigint): unknown {
  if ((rem <= 0n)) {
    return fn;
  } else {
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    if (((nb < 2n) || (!(al_truthy(xaAirR4NoRegP(blks, 0n, nb)))))) {
      return fn;
    } else {
      const bi = xaAirFnBlkidx(fn);
      const pri = xaAirOptBlksPri(blks, bi);
      const rpo = nth(1n, pri);
      const idom = nth(2n, pri);
      if ((!(xaListLen(rpo) === nb))) {
        return fn;
      } else {
        const it = xaAirDbpInstTgtsBlks(blks, 0n, nb, new Map());
        const ucM = xaAirR5UcBlks(blks, 0n, nb, new Map());
        const t0M = xaAirR5ubTag0Fws(blks, 0n, nb, new Map());
        const hit = xaAirR5ubFind(fn, blks, 0n, nb, idom, it, ucM, t0M);
        if ((hit === null)) {
          return fn;
        } else {
          const f1 = xaAirR5ubApply(fn, blks, nb, hit, t0M);
          if (al_eq(f1, fn)) {
            return fn;
          } else {
            return xaAirR5ubRounds(f1, al_wrap((rem - 1n)));
          }
        }
      }
    }
  }
}

export function xaAirOptR5UnboxBitsLhFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    return xaAirR5ubRounds(fn, 4n);
  }
}

// local
function xaAirR5aiFindUses(blks: readonly unknown[], b: bigint, nb: bigint, ivnm: unknown, addM: unknown, cmpM: unknown, incM: unknown, bad: unknown): unknown {
  if ((al_truthy(bad) || (b >= nb))) {
    return [al_bool((!al_truthy(bad))), addM, cmpM, incM];
  } else {
    const blk = al_vec_ref(blks, b);
    const tm = xaAirBlkTerm(blk);
    const tbad = (
      al_bool((!(tm === null))) &&
      al_bool((xaAirR4CollectVarsOps(xaAirTermArgs(tm), new Map())).has(ivnm))
    );
    if (al_truthy(tbad)) {
      return [null, addM, cmpM, incM];
    } else {
      const r = xaAirR5aiIvUses(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), ivnm, addM, cmpM, incM);
      return xaAirR5aiFindUses(blks, al_wrap((b + 1n)), nb, ivnm, nth(1n, r), nth(2n, r), nth(3n, r), al_bool((!(al_truthy(nth(0n, r))))));
    }
  }
}

// local
function xaAirR5aiIvUses(iv: readonly unknown[], i: bigint, n: bigint, ivnm: unknown, addM: unknown, cmpM: unknown, incM: unknown): unknown {
  if ((i >= n)) {
    return [true, addM, cmpM, incM];
  } else {
    const ins = al_vec_ref(iv, i);
    const vs = xaAirR4InstVars(ins, new Map());
    if ((!vs.has(ivnm))) {
      return xaAirR5aiIvUses(iv, al_wrap((i + 1n)), n, ivnm, addM, cmpM, incM);
    } else {
      const op = al_str(xaAirInstOp(ins));
      const as = xaAirInstArgs(ins);
      const d = xaAirR4OneDst(ins);
      if ((al_equal(op, "l.ge") &&
        (!(d === null)) &&
        (xaAirInstFacts(ins) === null) &&
        (xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
        al_equal(xaAirVOpArg1(nth(0n, as)), ivnm) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("var")))) {
        return xaAirR5aiIvUses(iv, al_wrap((i + 1n)), n, ivnm, addM, mapPut(cmpM, d, xaAirVOpArg1(nth(1n, as))), incM);
      } else if ((al_equal(op, "l.add") &&
        (!(d === null)) &&
        (xaAirInstFacts(ins) === null) &&
        (xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
        al_equal(xaAirVOpArg1(nth(0n, as)), ivnm) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
        al_equal(xaAirVOpArg1(nth(1n, as)), 8n))) {
        return xaAirR5aiIvUses(iv, al_wrap((i + 1n)), n, ivnm, addM, cmpM, mapPut(incM, d, true));
      } else if ((al_equal(op, "l.add") &&
        (!(d === null)) &&
        (xaAirInstFacts(ins) === null) &&
        (xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
        (al_equal(xaAirVOpArg1(nth(0n, as)), ivnm) || al_equal(xaAirVOpArg1(nth(1n, as)), ivnm)))) {
        const other = (
          al_equal(xaAirVOpArg1(nth(0n, as)), ivnm)
            ? xaAirVOpArg1(nth(1n, as))
            : xaAirVOpArg1(nth(0n, as))
        );
        return xaAirR5aiIvUses(iv, al_wrap((i + 1n)), n, ivnm, mapPut(addM, d, other), cmpM, incM);
      } else {
        return [null, addM, cmpM, incM];
      }
    }
  }
}

/**
 * Verify every var `a` in `add-m` has `uc[a] == 1` and its sole use is `(l.sar a 3)` (collecting `sar-m: sar-dst -> a`),
 * AND every var in `inc-m` is ONLY passed as backedge arg `k` to `H`, AND all `add-m` share one `base-vb`, all `cmp-m` share one `lim-vb`!
 */
// local
function xaAirR5aiSameVal(ks: unknown, m: unknown, val: unknown): unknown {
  if ((ks === null)) {
    return val;
  } else if ((val === null)) {
    return xaAirR5aiSameVal(tail(ks), m, (m.get(head(ks)) ?? null));
  } else if (al_equal((m.get(head(ks)) ?? null), val)) {
    return xaAirR5aiSameVal(tail(ks), m, val);
  } else {
    return null;
  }
}

// local
function xaAirR5aiScanSars(blks: readonly unknown[], b: bigint, nb: bigint, addM: unknown, ucM: unknown, sars: unknown): unknown {
  if ((b >= nb)) {
    return sars;
  } else {
    return xaAirR5aiScanSars(blks, al_wrap((b + 1n)), nb, addM, ucM, xaAirR5aiSsIv(xaAirBlkInsts(al_vec_ref(blks, b)), 0n, al_len(xaAirBlkInsts(al_vec_ref(blks, b))), addM, ucM, sars));
  }
}

// local
function xaAirR5aiSsIv(iv: readonly unknown[], i: bigint, n: bigint, addM: unknown, ucM: unknown, sars: unknown): unknown {
  if ((i >= n)) {
    return sars;
  } else {
    const ins = al_vec_ref(iv, i);
    const d = xaAirR4OneDst(ins);
    const as = xaAirInstArgs(ins);
    if (((!(d === null)) &&
      (xaAirInstFacts(ins) === null) &&
      al_equal(al_str(xaAirInstOp(ins)), "l.sar") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      addM.has(xaAirVOpArg1(nth(0n, as))) &&
      al_equal((ucM.get(xaAirVOpArg1(nth(0n, as))) ?? null), 1n) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), 3n))) {
      return xaAirR5aiSsIv(iv, al_wrap((i + 1n)), n, addM, ucM, mapPut(sars, d, xaAirVOpArg1(nth(0n, as))));
    } else {
      return xaAirR5aiSsIv(iv, al_wrap((i + 1n)), n, addM, ucM, sars);
    }
  }
}

/**
 * Verify EVERY edge into `H` is either: (a) a backedge (dominated by `H`) passing a var in `inc-m` (with `uc == 1`),
 * OR (b) the single non-backedge preheader `pre` passing a `var` `init-vb` (proven ranged-fix `l.val.bits`)!
 */
// local
function xaAirR5aiCheckEdges(blks: readonly unknown[], b: bigint, nb: bigint, hbid: bigint, hnm: unknown, k: bigint, idom: unknown, incM: unknown, ucM: unknown, preAcc: unknown): unknown {
  if ((b >= nb)) {
    return preAcc;
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blks, b));
    if ((tm === null)) {
      return xaAirR5aiCheckEdges(blks, al_wrap((b + 1n)), nb, hbid, hnm, k, idom, incM, ucM, preAcc);
    } else {
      const r = xaAirR5aiCeOps(xaAirTermArgs(tm), b, hbid, hnm, k, idom, nb, incM, ucM, preAcc);
      if (al_eq(r, sym("bad"))) {
        return sym("bad");
      } else {
        return xaAirR5aiCheckEdges(blks, al_wrap((b + 1n)), nb, hbid, hnm, k, idom, incM, ucM, r);
      }
    }
  }
}

// local
function xaAirR5aiCeOps(ops: unknown, b: bigint, hbid: bigint, hnm: unknown, k: bigint, idom: unknown, nb: bigint, incM: unknown, ucM: unknown, preAcc: unknown): unknown {
  if ((ops === null)) {
    return preAcc;
  } else {
    const a = head(ops);
    const tg = xaAirVOpTag(a);
    if ((al_eq(tg, sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(a)), hnm))) {
      const as = xaAirVOpArg2(a);
      if ((k >= xaListLen(as))) {
        return sym("bad");
      } else {
        const op = nth(k, as);
        const otg = xaAirVOpTag(op);
        if (al_truthy(xaAirR1DomP(hbid, b, idom, nb))) {
          if ((al_eq(otg, sym("var")) &&
            incM.has(xaAirVOpArg1(op)) &&
            al_equal((ucM.get(xaAirVOpArg1(op)) ?? null), 1n))) {
            return xaAirR5aiCeOps(tail(ops), b, hbid, hnm, k, idom, nb, incM, ucM, preAcc);
          } else {
            return sym("bad");
          }
        } else if (((!(preAcc === null)) ||
          (!(al_eq(otg, sym("var")) ||
            (al_eq(otg, sym("imm-i")) &&
              al_truthy(xaAirS3FixnumP(xaAirVOpArg1(op))) &&
              (xaAirVOpArg1(op) >= -17179869184n) &&
              (xaAirVOpArg1(op) <= 17179869184n) &&
              ((xaAirVOpArg1(op) & 7n) === 0n)))))) {
          return sym("bad");
        } else {
          return xaAirR5aiCeOps(tail(ops), b, hbid, hnm, k, idom, nb, incM, ucM, cons(b, op));
        }
      }
    } else if (al_eq(tg, sym("sw-arm"))) {
      return sym("bad");
    } else {
      return xaAirR5aiCeOps(tail(ops), b, hbid, hnm, k, idom, nb, incM, ucM, preAcc);
    }
  }
}

/** Map `vb -> t` for every `vb = (l.val.bits p)` where `p` is a ranged-fix `[-2^31, 2^31-1]` param (in `i32f-m`)! */
// local
function xaAirR5aiRfixVbs(blks: readonly unknown[], b: bigint, nb: bigint, i32fM: unknown, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    return xaAirR5aiRfixVbs(blks, al_wrap((b + 1n)), nb, i32fM, xaAirR5aiRfvIv(xaAirBlkInsts(al_vec_ref(blks, b)), 0n, al_len(xaAirBlkInsts(al_vec_ref(blks, b))), i32fM, m));
  }
}

// local
function xaAirR5aiRfvIv(iv: readonly unknown[], i: bigint, n: bigint, i32fM: unknown, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const ins = al_vec_ref(iv, i);
    const d = xaAirR4OneDst(ins);
    const as = xaAirInstArgs(ins);
    if (((!(d === null)) &&
      al_equal(al_str(xaAirInstOp(ins)), "l.val.bits") &&
      (xaListLen(as) === 1n) &&
      al_eq(xaAirVOpTag(head(as)), sym("var")) &&
      i32fM.has(xaAirVOpArg1(head(as))))) {
      return xaAirR5aiRfvIv(iv, al_wrap((i + 1n)), n, i32fM, mapPut(m, d, true));
    } else {
      return xaAirR5aiRfvIv(iv, al_wrap((i + 1n)), n, i32fM, m);
    }
  }
}

/**
 * Verify `hblk` exits on `(l.ge ivnm lim-vb)` and its false successor `body-id` (sole pred `hbid`, `body != exit`)
 * dominates EVERY block defining an increment in `inc-m` (proves `ivnm < lim-vb <= 2^48` before EVERY `ivnm + 8`,
 * so `ivnm + 8` can NEVER wrap signed 64-bit on any reachable backedge!).
 */
// local
function xaAirR5aiIncsDomBy(ks: unknown, dbM: unknown, bodyId: bigint, idom: unknown, nb: bigint): unknown {
  if ((ks === null)) {
    return true;
  } else {
    const db = (dbM.get(head(ks)) ?? null);
    if (((!(db === null)) && al_truthy(xaAirR1DomP(bodyId, db, idom, nb)))) {
      return xaAirR5aiIncsDomBy(tail(ks), dbM, bodyId, idom, nb);
    } else {
      return null;
    }
  }
}

// local
function xaAirR5aiGuardOk(hblk: unknown, hbid: bigint, cmpM: unknown, incM: unknown, bi: unknown, pc: unknown, it: unknown, dbM: unknown, idom: unknown, nb: bigint): unknown {
  const tm = xaAirBlkTerm(hblk);
  if (((tm === null) ||
    (!(al_equal(al_str(xaAirTermOp(tm)), "br"))) ||
    (!(xaAirTermAttrs(tm) === null)))) {
    return null;
  } else {
    const tas = xaAirTermArgs(tm);
    const cOk = (
      al_bool((xaListLen(tas) >= 3n)) &&
      (
        al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")) &&
        (
          al_bool(cmpM.has(xaAirVOpArg1(nth(0n, tas)))) &&
          (
            al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")) &&
            al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref"))
          )
        )
      )
    );
    const eid = (al_truthy(cOk) ? (bi.get(al_str(xaAirVOpArg1(nth(1n, tas)))) ?? null) : null);
    const bid = (al_truthy(cOk) ? (bi.get(al_str(xaAirVOpArg1(nth(2n, tas)))) ?? null) : null);
    return (
      (!(eid === null))
        ? (
          (!(bid === null))
            ? (
              (!(bid === eid))
                ? (
                  (!(bid === hbid))
                    ? (
                      al_equal((pc.get(bid) ?? null), 1n)
                        ? (
                          (!(it.has(al_str(xaAirVOpArg1(nth(2n, tas))))))
                            ? xaAirR5aiIncsDomBy(mapKeys(incM), dbM, bid, idom, nb)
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
}

/**
 * Require strict `ranged-fix` (`[-2^45, 2^45]`) for `base-vb`, `lim-vb`, and `init-vb` (never relaxes to full 61-bit fix!),
 * plus guard domination proving `ivnm < lim-vb <= 2^48` before every `ivnm + 8` (zero 64-bit wrap ever!).
 */
// local
function xaAirR5aiFind(fn: unknown, blks: readonly unknown[], b: bigint, nb: bigint, bi: unknown, pc: unknown, idom: unknown, it: unknown, ucM: unknown, dbM: unknown, rfvM: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const blk = al_vec_ref(blks, b);
    const at = xaAirBlkAttrs(blk);
    const bnm = al_str(xaAirBlkName(blk));
    if (((b === 0n) ||
      (!(al_truthy(xaAirVHasAttrP(at, "loop-header")))) ||
      al_truthy(xaAirVHasAttrP(at, "handler")) ||
      it.has(bnm))) {
      return xaAirR5aiFind(fn, blks, al_wrap((b + 1n)), nb, bi, pc, idom, it, ucM, dbM, rfvM);
    } else {
      const hit = xaAirR5aiTryPs(fn, blks, b, nb, bnm, xaAirBlkParams(blk), 0n, bi, pc, idom, it, ucM, dbM, rfvM);
      if ((!(hit === null))) {
        return hit;
      } else {
        return xaAirR5aiFind(fn, blks, al_wrap((b + 1n)), nb, bi, pc, idom, it, ucM, dbM, rfvM);
      }
    }
  }
}

// local
function xaAirR5aiTryPs(fn: unknown, blks: readonly unknown[], b: bigint, nb: bigint, bnm: unknown, ps: unknown, k: bigint, bi: unknown, pc: unknown, idom: unknown, it: unknown, ucM: unknown, dbM: unknown, rfvM: unknown): unknown {
  if ((ps === null)) {
    return null;
  } else {
    const p = head(ps);
    const pnm = xaAirVParamName(p);
    const ty = al_str(xaAirVParamType(p));
    if (((!(al_equal(ty, "i64"))) || (xaListLen(p) >= 3n))) {
      return xaAirR5aiTryPs(fn, blks, b, nb, bnm, tail(ps), al_wrap((k + 1n)), bi, pc, idom, it, ucM, dbM, rfvM);
    } else {
      const us = xaAirR5aiFindUses(blks, 0n, nb, pnm, new Map(), new Map(), new Map(), null);
      const addM = nth(1n, us);
      const cmpM = nth(2n, us);
      const incM = nth(3n, us);
      const baseVb = (
        (al_truthy(nth(0n, us)) && (al_len(addM) > 0n) && (al_len(cmpM) > 0n) && (al_len(incM) > 0n))
          ? xaAirR5aiSameVal(mapKeys(addM), addM, null)
          : null
      );
      const limVb = ((baseVb === null) ? null : xaAirR5aiSameVal(mapKeys(cmpM), cmpM, null));
      const sars = ((limVb === null) ? new Map() : xaAirR5aiScanSars(blks, 0n, nb, addM, ucM, new Map()));
      const pre = (
        ((!(limVb === null)) && (al_len(sars) === al_len(addM)) && rfvM.has(baseVb) && rfvM.has(limVb))
          ? xaAirR5aiCheckEdges(blks, 0n, nb, b, bnm, k, idom, incM, ucM, null)
          : sym("bad")
      );
      if (((!(pre === null)) &&
        (!(al_eq(pre, sym("bad")))) &&
        al_truthy((() => {
          const iop = tail(pre);
          return (al_eq(xaAirVOpTag(iop), sym("imm-i")) || al_bool(rfvM.has(xaAirVOpArg1(iop))));
        })()) &&
        al_truthy((() => {
          const bdb = (dbM.get(baseVb) ?? null);
          const ldb = (dbM.get(limVb) ?? null);
          return (
            (!(bdb === null))
              ? (
                (!(ldb === null))
                  ? (
                    al_truthy(xaAirR1DomP(bdb, head(pre), idom, nb))
                      ? xaAirR1DomP(ldb, head(pre), idom, nb)
                      : null
                  )
                  : null
              )
              : null
          );
        })()) &&
        al_truthy(xaAirR5aiGuardOk(al_vec_ref(blks, b), b, cmpM, incM, bi, pc, it, dbM, idom, nb)) &&
        al_truthy(xaAirR2uFactsCleanP(fn, blks, mapPut(new Map(), pnm, true))) &&
        al_truthy(xaAirR2uFactsCleanP(fn, blks, incM)) &&
        al_truthy(xaAirR2uFactsCleanP(fn, blks, sars)) &&
        al_truthy(xaAirR2uFactsCleanP(fn, blks, addM)))) {
        return [b, k, pnm, head(pre), tail(pre), baseVb, limVb, addM, cmpM, incM, sars];
      } else {
        return xaAirR5aiTryPs(fn, blks, b, nb, bnm, tail(ps), al_wrap((k + 1n)), bi, pc, idom, it, ucM, dbM, rfvM);
      }
    }
  }
}

// local
function xaAirR5aiRwIv(iv: readonly unknown[], i: bigint, n: bigint, ivnm: unknown, limNew: unknown, addM: unknown, cmpM: unknown, incM: unknown, sars: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const ins = al_vec_ref(iv, i);
    const d = xaAirR4OneDst(ins);
    if (((!(d === null)) && (addM.has(d) || sars.has(d)))) {
      return xaAirR5aiRwIv(iv, al_wrap((i + 1n)), n, ivnm, limNew, addM, cmpM, incM, sars, acc);
    } else if (((!(d === null)) && incM.has(d))) {
      const ni = xaAirMkInst(
        xaAirInstDsts(ins),
        "l.add",
        [[sym("var"), ivnm], [sym("imm-i"), 1n]],
        null,
        xaAirInstSrc(ins),
        xaAirInstAttrs(ins)
      );
      return xaAirR5aiRwIv(iv, al_wrap((i + 1n)), n, ivnm, limNew, addM, cmpM, incM, sars, cons(ni, acc));
    } else if (((!(d === null)) && cmpM.has(d))) {
      const ni = xaAirMkInst(
        xaAirInstDsts(ins),
        xaAirInstOp(ins),
        [[sym("var"), ivnm], [sym("var"), limNew]],
        null,
        xaAirInstSrc(ins),
        null
      );
      return xaAirR5aiRwIv(iv, al_wrap((i + 1n)), n, ivnm, limNew, addM, cmpM, incM, sars, cons(ni, acc));
    } else {
      return xaAirR5aiRwIv(iv, al_wrap((i + 1n)), n, ivnm, limNew, addM, cmpM, incM, sars, cons(ins, acc));
    }
  }
}

// local
function xaAirR5aiRwPreOps(ops: unknown, hnm: unknown, k: bigint, initNew: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return reverse(acc);
  } else {
    const a = head(ops);
    const tg = xaAirVOpTag(a);
    if ((al_eq(tg, sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(a)), hnm))) {
      return xaAirR5aiRwPreOps(tail(ops), hnm, k, initNew, cons(
        [sym("blk-ref"), hnm, xaAirR4ufSetNth(xaAirVOpArg2(a), k, [sym("var"), initNew], 0n, null)],
        acc
      ));
    } else {
      return xaAirR5aiRwPreOps(tail(ops), hnm, k, initNew, cons(a, acc));
    }
  }
}

// local
function xaAirR5aiBuildSub(ks: unknown, ivnm: unknown, m: unknown): unknown {
  if ((ks === null)) {
    return m;
  } else {
    return xaAirR5aiBuildSub(tail(ks), ivnm, mapPut(m, head(ks), [sym("var"), ivnm]));
  }
}

// local
function xaAirR5aiApply(fn: unknown, blks: readonly unknown[], nb: bigint, hit: unknown): unknown {
  const hbid = nth(0n, hit);
  const k = nth(1n, hit);
  const ivnm = nth(2n, hit);
  const preId = nth(3n, hit);
  const initVb = nth(4n, hit);
  const baseVb = nth(5n, hit);
  const limVb = nth(6n, hit);
  const addM = nth(7n, hit);
  const cmpM = nth(8n, hit);
  const incM = nth(9n, hit);
  const sars = nth(10n, hit);
  const vt = xaAirFnValtbl(fn);
  const hnm = al_str(xaAirBlkName(al_vec_ref(blks, hbid)));
  const bs = xaAirOptLoopFreshBlk("_r5ab_", "", 0n, vt, new Map());
  const tk1 = mapPut(new Map(), bs, true);
  const is = xaAirOptLoopFreshBlk("_r5ai_", "", 0n, vt, tk1);
  const tk2 = mapPut(tk1, is, true);
  const ls = xaAirOptLoopFreshBlk("_r5al_", "", 0n, vt, tk2);
  const tk3 = mapPut(tk2, ls, true);
  const in_ = xaAirOptLoopFreshBlk("_r5a0_", "", 0n, vt, tk3);
  const tk4 = mapPut(tk3, in_, true);
  const ln = xaAirOptLoopFreshBlk("_r5an_", "", 0n, vt, tk4);
  const preIs = (
    al_eq(xaAirVOpTag(initVb), sym("imm-i"))
      ? [
        xaAirMkInst([[bs, "i64"]], "l.sar", [[sym("var"), baseVb], [sym("imm-i"), 3n]], null, null, null),
        xaAirMkInst([[ls, "i64"]], "l.sar", [[sym("var"), limVb], [sym("imm-i"), 3n]], null, null, null),
        xaAirMkInst(
          [[in_, "i64"]],
          "l.add",
          [[sym("var"), bs], [sym("imm-i"), al_div(xaAirVOpArg1(initVb), 8n)]],
          null,
          null,
          null
        ),
        xaAirMkInst([[ln, "i64"]], "l.add", [[sym("var"), bs], [sym("var"), ls]], null, null, null)
      ]
      : [
        xaAirMkInst([[bs, "i64"]], "l.sar", [[sym("var"), baseVb], [sym("imm-i"), 3n]], null, null, null),
        xaAirMkInst([[is, "i64"]], "l.sar", [initVb, [sym("imm-i"), 3n]], null, null, null),
        xaAirMkInst([[ls, "i64"]], "l.sar", [[sym("var"), limVb], [sym("imm-i"), 3n]], null, null, null),
        xaAirMkInst([[in_, "i64"]], "l.add", [[sym("var"), bs], [sym("var"), is]], null, null, null),
        xaAirMkInst([[ln, "i64"]], "l.add", [[sym("var"), bs], [sym("var"), ls]], null, null, null)
      ]
  );
  const b1 = xaAirR5aiRwBlks(blks, 0n, nb, preId, hnm, k, ivnm, in_, ln, preIs, addM, cmpM, incM, sars, null);
  const subM = xaAirR5aiBuildSub(mapKeys(sars), ivnm, new Map());
  const b2 = xaAirR5SubBlks(b1, 0n, nb, subM, null);
  return xaAirOptLFnCore(xaAirOptRebuildFn(fn, b2));
}

// local
function xaAirR5aiRwBlks(blks: readonly unknown[], b: bigint, nb: bigint, preId: bigint, hnm: unknown, k: bigint, ivnm: unknown, in_: unknown, ln: unknown, preIs: unknown, addM: unknown, cmpM: unknown, incM: unknown, sars: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blks, b);
    const tm = xaAirBlkTerm(blk);
    const iv1 = xaAirR5aiRwIv(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), ivnm, ln, addM, cmpM, incM, sars, null);
    const iv2 = (
      (b === preId)
        ? xaAirListToVec(xaAppendFast(reverse(xaAirOptGvnPrefix(iv1, 0n, al_len(iv1), null)), preIs))
        : iv1
    );
    const tm1 = (
      ((b === preId) && (!(tm === null)))
        ? xaAirMkTerm(
          xaAirTermOp(tm),
          xaAirR5aiRwPreOps(xaAirTermArgs(tm), hnm, k, in_, null),
          xaAirTermSrc(tm),
          xaAirTermAttrs(tm)
        )
        : tm
    );
    return xaAirR5aiRwBlks(blks, al_wrap((b + 1n)), nb, preId, hnm, k, ivnm, in_, ln, preIs, addM, cmpM, incM, sars, cons(xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), iv2, tm1, xaAirBlkAttrs(blk)), acc));
  }
}

/** Collect all entry & block params carrying `(fix)` + `(range lo hi)` within `[-2^45, 2^45]` (safe under `8*(base+lim)`!). */
// local
function xaAirR5aiCollectRfix(blks: readonly unknown[], b: bigint, nb: bigint, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    return xaAirR5aiCollectRfix(blks, al_wrap((b + 1n)), nb, xaAirR5aiCrfPs(xaAirBlkParams(al_vec_ref(blks, b)), m));
  }
}

// local
function xaAirR5aiCrfPs(ps: unknown, m: unknown): unknown {
  if ((ps === null)) {
    return m;
  } else {
    const p = head(ps);
    const m1 = (al_truthy(xaAirR5uaRangedFixP(p)) ? mapPut(m, xaAirVParamName(p), true) : m);
    return xaAirR5aiCrfPs(tail(ps), m1);
  }
}

// local
function xaAirR5aiRounds(fn: unknown, rem: bigint): unknown {
  if ((rem <= 0n)) {
    return fn;
  } else {
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    if (((nb < 3n) || (!(al_truthy(xaAirR4NoRegP(blks, 0n, nb)))))) {
      return fn;
    } else {
      const bi = xaAirFnBlkidx(fn);
      const pri = xaAirOptBlksPri(blks, bi);
      const rpo = nth(1n, pri);
      const idom = nth(2n, pri);
      if ((!(xaListLen(rpo) === nb))) {
        return fn;
      } else {
        const it = xaAirDbpInstTgtsBlks(blks, 0n, nb, new Map());
        const pc = xaAirOptLDpPredCounts(blks, 0n, nb, bi, new Map());
        const ucM = xaAirR5UcBlks(blks, 0n, nb, new Map());
        const dbM = xaAirR5caDefBlks(blks, 0n, nb, new Map());
        const rfixM = xaAirR5aiCollectRfix(blks, 0n, nb, new Map());
        const rfvM = xaAirR5aiRfixVbs(blks, 0n, nb, rfixM, new Map());
        const hit = xaAirR5aiFind(fn, blks, 0n, nb, bi, pc, idom, it, ucM, dbM, rfvM);
        if ((hit === null)) {
          return fn;
        } else {
          return xaAirR5aiRounds(xaAirR5aiApply(fn, blks, nb, hit), al_wrap((rem - 1n)));
        }
      }
    }
  }
}

export function xaAirOptR5UnboxAffineIvFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    return xaAirR5aiRounds(fn, 2n);
  }
}

// local
function xaAirR5scuPureOpP(op: string): unknown {
  return (
    al_equal(op, "l.shl") ||
    (
      al_equal(op, "l.shr") ||
      (
        al_equal(op, "l.sar") ||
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
                  (
                    al_equal(op, "l.sext") ||
                    (
                      al_equal(op, "l.zext") ||
                      (al_equal(op, "l.trunc") || (al_equal(op, "l.select") || al_equal(op, "h.const")))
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

/** Collect `v -> blk-id` (or `'multi` if used in > 1 block) across all blocks & terminators. */
// local
function xaAirR5scuUseBlks(blks: readonly unknown[], b: bigint, nb: bigint, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    const blk = al_vec_ref(blks, b);
    const iv = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const vs = xaAirR4jtBlkVars(
      iv,
      0n,
      al_len(iv),
      ((tm === null) ? new Map() : xaAirR4CollectVarsOps(xaAirTermArgs(tm), new Map()))
    );
    return xaAirR5scuUseBlks(blks, al_wrap((b + 1n)), nb, xaAirR5scuMarkVs(mapKeys(vs), b, m));
  }
}

/** Collect `v -> list of blk-ids` (up to 4) where `v` is used across all blocks & terminators (or `'many`). */
// local
function xaAirR5scuMarkVs(ks: unknown, b: bigint, m: unknown): unknown {
  if ((ks === null)) {
    return m;
  } else {
    const v = head(ks);
    const old = (m.get(v) ?? null);
    const nw = (al_eq(old, sym("many")) ? sym("many") : ((old === null) ? [b] : ((xaListLen(old) >= 4n) ? sym("many") : cons(b, old))));
    return xaAirR5scuMarkVs(tail(ks), b, mapPut(m, v, nw));
  }
}

// local
function xaAirR5scuAllColdDom(tbs: unknown, b: bigint, blks: readonly unknown[], nb: bigint, idom: unknown): unknown {
  if ((tbs === null)) {
    return true;
  } else {
    const tb = head(tbs);
    const tblk = al_vec_ref(blks, tb);
    const tiv = xaAirBlkInsts(tblk);
    if (((!(tb === b)) &&
      al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(tblk), "cold")) &&
      (!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(tblk), "handler")))) &&
      (xaAirR5uaPrefixEnd(tiv, 0n, al_len(tiv)) === 0n) &&
      al_truthy(xaAirR1DomP(b, tb, idom, nb)))) {
      return xaAirR5scuAllColdDom(tail(tbs), b, blks, nb, idom);
    } else {
      return null;
    }
  }
}

/** Add `(cons orig-dst ins)` into `sink-m[tb]` for every cold block `tb` in `tbs`. */
// local
function xaAirR5scuAddSinks(tbs: unknown, ins: unknown, d: unknown, sinkM: unknown): unknown {
  if ((tbs === null)) {
    return sinkM;
  } else {
    const tb = head(tbs);
    const prev = (sinkM.get(tb) ?? null);
    return xaAirR5scuAddSinks(tail(tbs), ins, d, mapPut(sinkM, tb, cons(cons(d, ins), ((prev === null) ? null : prev))));
  }
}

// local
function xaAirR5scuScanIv(iv: readonly unknown[], i: bigint, n: bigint, b: bigint, blks: readonly unknown[], nb: bigint, idom: unknown, ubM: unknown, fn: unknown, sinkM: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [(al_truthy(chg) ? xaAirListToVec(reverse(acc)) : iv), sinkM, chg];
  } else {
    const ins = al_vec_ref(iv, i);
    const d = xaAirR4OneDst(ins);
    const tbs = (
      ((!(d === null)) &&
        (xaAirInstFacts(ins) === null) &&
        (xaAirInstAttrs(ins) === null) &&
        al_truthy(xaAirR5scuPureOpP(al_str(xaAirInstOp(ins)))))
        ? (ubM.get(d) ?? null)
        : null
    );
    const ok = (
      pairp(tbs)
        ? (
          (!(al_eq(tbs, sym("many"))))
            ? (
              al_truthy(xaAirR5scuAllColdDom(tbs, b, blks, nb, idom))
                ? xaAirR2uFactsCleanP(fn, blks, mapPut(new Map(), d, true))
                : null
            )
            : null
        )
        : null
    );
    if ((!al_truthy(ok))) {
      return xaAirR5scuScanIv(iv, al_wrap((i + 1n)), n, b, blks, nb, idom, ubM, fn, sinkM, cons(ins, acc), chg);
    } else {
      return xaAirR5scuScanIv(iv, al_wrap((i + 1n)), n, b, blks, nb, idom, ubM, fn, xaAirR5scuAddSinks(tbs, ins, d, sinkM), acc, true);
    }
  }
}

// local
function xaAirR5scuRpo(rpo: unknown, blks: readonly unknown[], nb: bigint, idom: unknown, ubM: unknown, fn: unknown, edits: unknown, sinkM: unknown, chg: unknown): unknown {
  if ((rpo === null)) {
    return [edits, sinkM, chg];
  } else {
    const b = head(rpo);
    const blk = al_vec_ref(blks, b);
    if (al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold"))) {
      return xaAirR5scuRpo(tail(rpo), blks, nb, idom, ubM, fn, edits, sinkM, chg);
    } else {
      const iv = xaAirBlkInsts(blk);
      const r = xaAirR5scuScanIv(iv, 0n, al_len(iv), b, blks, nb, idom, ubM, fn, sinkM, null, null);
      const ed1 = (
        al_truthy(nth(2n, r))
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
      return xaAirR5scuRpo(tail(rpo), blks, nb, idom, ubM, fn, ed1, nth(1n, r), (al_truthy(chg) ? chg : nth(2n, r)));
    }
  }
}

/** Instantiate sunk instructions into cold block `b` with fresh SSA destination names (zero duplicate SSA defs across blocks!). */
// local
function xaAirR5scuInstSinks(sk: unknown, b: bigint, vt: unknown, taken: unknown, sm: unknown, acc: unknown): unknown {
  if ((sk === null)) {
    return [reverse(acc), sm, taken];
  } else {
    const pr = head(sk);
    const od = head(pr);
    const ins = tail(pr);
    const dty = xaAirVDstType(head(xaAirInstDsts(ins)));
    const nd = xaAirOptLoopFreshBlk("_r5sc_", "", al_wrap((al_wrap((b * 64n)) + al_len(taken))), vt, taken);
    const as1 = xaAirOptSubstOps(xaAirInstArgs(ins), sm, null);
    const ni = xaAirMkInst([[nd, dty]], xaAirInstOp(ins), as1, null, xaAirInstSrc(ins), null);
    return xaAirR5scuInstSinks(tail(sk), b, vt, mapPut(taken, nd, true), mapPut(sm, od, [sym("var"), nd]), cons(ni, acc));
  }
}

// local
function xaAirR5scuApplySinks(blks: readonly unknown[], b: bigint, nb: bigint, sinkM: unknown, vt: unknown, taken: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blks, b);
    const sk = (sinkM.get(b) ?? null);
    if ((sk === null)) {
      return xaAirR5scuApplySinks(blks, al_wrap((b + 1n)), nb, sinkM, vt, taken, cons(blk, acc));
    } else {
      const ir = xaAirR5scuInstSinks(reverse(sk), b, vt, taken, new Map(), null);
      const sis = nth(0n, ir);
      const sm = nth(1n, ir);
      const tk1 = nth(2n, ir);
      const iv0 = xaAirR2rlSubInsts(xaAirBlkInsts(blk), sm);
      const n0 = al_len(iv0);
      const tm0 = xaAirBlkTerm(blk);
      const tm1 = (
        (tm0 === null)
          ? null
          : xaAirMkTerm(
            xaAirTermOp(tm0),
            xaAirOptSubstOps(xaAirTermArgs(tm0), sm, null),
            xaAirTermSrc(tm0),
            xaAirTermAttrs(tm0)
          )
      );
      const pe = xaAirR5uaPrefixEnd(iv0, 0n, n0);
      const pre = reverse(xaAirOptGvnPrefix(iv0, 0n, pe, null));
      const tail_2 = reverse(xaAirOptGvnPrefix(iv0, pe, n0, null));
      const iv1 = xaAirListToVec(xaAppendFast(pre, xaAppendFast(sis, tail_2)));
      const nbk = xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), iv1, tm1, xaAirBlkAttrs(blk));
      return xaAirR5scuApplySinks(blks, al_wrap((b + 1n)), nb, sinkM, vt, tk1, cons(nbk, acc));
    }
  }
}

// local
function xaAirR5scuRounds(fn: unknown, rem: bigint): unknown {
  if ((rem <= 0n)) {
    return fn;
  } else {
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    if (((nb < 2n) || (!(al_truthy(xaAirR4NoRegP(blks, 0n, nb)))))) {
      return fn;
    } else {
      const bi = xaAirFnBlkidx(fn);
      const vt = xaAirFnValtbl(fn);
      const pri = xaAirOptBlksPri(blks, bi);
      const rpo = nth(1n, pri);
      const idom = nth(2n, pri);
      if ((!(xaListLen(rpo) === nb))) {
        return fn;
      } else {
        const ubM = xaAirR5scuUseBlks(blks, 0n, nb, new Map());
        const r = xaAirR5scuRpo(rpo, blks, nb, idom, ubM, fn, new Map(), new Map(), null);
        if ((!(al_truthy(nth(2n, r))))) {
          return fn;
        } else {
          const b1 = xaAirR2ApplyEdits(blks, 0n, nb, nth(0n, r), null);
          const b2 = xaAirR5scuApplySinks(b1, 0n, nb, nth(1n, r), vt, new Map(), null);
          return xaAirR5scuRounds(xaAirOptRebuildFn(fn, b2), al_wrap((rem - 1n)));
        }
      }
    }
  }
}

export function xaAirOptR5SinkColdUseFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    return xaAirR5scuRounds(fn, 3n);
  }
}

export function xaAirOptR5PostFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    const f1 = xaAirOptR5UntagAffineFn(fn);
    const f1b = (al_eq(f1, fn) ? f1 : xaAirOptR4I32Sar3Fn(xaAirR2jLoop(f1, 16n)));
    const f2 = xaAirOptR5StrideBceFn(f1b);
    const f3 = xaAirOptR5UnboxBitsLhFn(f2);
    const f4 = xaAirOptR5UnboxAffineIvFn(f3);
    const f5 = xaAirOptR5I32RangeFuseFn(f4);
    const f6 = xaAirOptR5CastAddrFn(f5);
    const f7 = xaAirOptR5SinkColdUseFn(f6);
    return f7;
  }
}

export function xaAirOptR5PostMod(fns: unknown): unknown {
  return fns;
}

