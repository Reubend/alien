// [Alien pure view (ts) | 229 fns, 0 structs | 0 effectful]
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
export function xaAirR5SubBlks(blocks: readonly unknown[], b: bigint, nb: bigint, subM: unknown, acc: unknown): unknown {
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
function xaAirR5caI32OpP(o: unknown, i32vM: unknown): unknown {
  const tg = xaAirVOpTag(o);
  if (al_eq(tg, sym("var"))) {
    return al_bool(i32vM.has(xaAirVOpArg1(o)));
  } else if (al_eq(tg, sym("imm-i"))) {
    const k = xaAirVOpArg1(o);
    return (
      al_truthy(xaAirS3FixnumP(k))
        ? (al_bool((k >= -2147483648n)) && al_bool((k <= 2147483647n)))
        : null
    );
  } else {
    return null;
  }
}

// local
function xaAirR5caI32fixP(fs: unknown): unknown {
  const rg = xaAirOptBwRangeFact(fs);
  return (
    al_truthy(xaAirR5sbHasFixP(fs))
      ? (
        (!(rg === null))
          ? (
            al_truthy(xaAirS3FixnumP(head(rg)))
              ? (
                al_truthy(xaAirS3FixnumP(tail(rg)))
                  ? (al_bool((head(rg) >= -2147483648n)) && al_bool((tail(rg) <= 2147483647n)))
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
function xaAirR5caScanIv(vt: unknown, iv: readonly unknown[], i: bigint, n: bigint, sxM: unknown, trM: unknown, acM: unknown, i32vM: unknown, vb32M: unknown): unknown {
  if ((i >= n)) {
    return [sxM, trM, acM, i32vM, vb32M];
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const d = xaAirR4OneDst(ins);
    if ((d === null)) {
      return xaAirR5caScanIv(vt, iv, al_wrap((i + 1n)), n, sxM, trM, acM, i32vM, vb32M);
    } else {
      const isSx = (
        al_equal(op, "l.sext") &&
        (
          al_bool((xaListLen(as) === 2n)) &&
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
      );
      const sx1 = (al_truthy(isSx) ? mapPut(sxM, d, xaAirVOpArg1(nth(1n, as))) : sxM);
      const vb1 = (
        (al_equal(op, "l.val.bits") &&
          (xaListLen(as) === 1n) &&
          al_eq(xaAirVOpTag(head(as)), sym("var")) &&
          al_truthy(xaAirR5caI32fixP(xaAirVValFacts(xaAirVOpArg1(head(as)), vt))))
          ? mapPut(vb32M, d, true)
          : vb32M
      );
      const isI32v = (
        al_truthy(isSx)
          ? isSx
          : al_or(
            (
              al_equal(op, "l.select")
                ? (
                  (xaListLen(as) === 3n)
                    ? (al_truthy(xaAirR5caI32OpP(nth(1n, as), i32vM)) ? xaAirR5caI32OpP(nth(2n, as), i32vM) : null)
                    : null
                )
                : null
            ),
            () => (
              al_equal(op, "l.sar")
                ? (
                  (xaListLen(as) === 2n)
                    ? (
                      al_eq(xaAirVOpTag(nth(0n, as)), sym("var"))
                        ? (
                          al_truthy((
                            vb32M.has(xaAirVOpArg1(nth(0n, as)))
                              ? true
                              : xaAirR5caI32fixP(xaAirVValFacts(xaAirVOpArg1(nth(0n, as)), vt))
                          ))
                            ? (al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) && al_equal(xaAirVOpArg1(nth(1n, as)), 3n))
                            : null
                        )
                        : null
                    )
                    : null
                )
                : null
            )
          )
      );
      const iv1 = (al_truthy(isI32v) ? mapPut(i32vM, d, true) : i32vM);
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
      return xaAirR5caScanIv(vt, iv, al_wrap((i + 1n)), n, sx1, tr1, ac1, iv1, vb1);
    }
  }
}

// local
function xaAirR5caScanRpo(rpo: unknown, blocks: readonly unknown[], vt: unknown, sxM: unknown, trM: unknown, acM: unknown, i32vM: unknown, vb32M: unknown): unknown {
  if ((rpo === null)) {
    return [sxM, trM, acM, i32vM, vb32M];
  } else {
    const iv = xaAirBlkInsts(al_vec_ref(blocks, head(rpo)));
    const r = xaAirR5caScanIv(vt, iv, 0n, al_len(iv), sxM, trM, acM, i32vM, vb32M);
    return xaAirR5caScanRpo(tail(rpo), blocks, vt, nth(0n, r), nth(1n, r), nth(2n, r), nth(3n, r), nth(4n, r));
  }
}

/** Count uses of every SSA var across `blocks`. */
export function xaAirR5UcBlks(blks: readonly unknown[], b: bigint, nb: bigint, m: unknown): unknown {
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
function xaAirR5caDbPs(ps: unknown, b: bigint, m: unknown): unknown {
  if ((ps === null)) {
    return m;
  } else {
    return xaAirR5caDbPs(tail(ps), b, mapPut(m, xaAirVParamName(head(ps)), b));
  }
}

export function xaAirR5caDefBlks(blks: readonly unknown[], b: bigint, nb: bigint, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    const blk = al_vec_ref(blks, b);
    const m1 = xaAirR5caDbPs(xaAirBlkParams(blk), b, m);
    return xaAirR5caDefBlks(blks, al_wrap((b + 1n)), nb, xaAirR5caDbIv(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), b, m1));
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
function xaAirR5caRwIv(iv: readonly unknown[], i: bigint, n: bigint, b: bigint, idom: unknown, nb: bigint, sxM: unknown, i32vM: unknown, trM: unknown, acM: unknown, abM: unknown, dbM: unknown, ucM: unknown, subM: unknown, acc: unknown, chg: unknown): unknown {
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
      return xaAirR5caRwIv(iv, al_wrap((i + 1n)), n, b, idom, nb, sxM, i32vM, trM, acM, abM, dbM, ucM, mapPut(subM, d, rep), acc, true);
    } else if ((al_equal(op, "l.sext") &&
      (!(d === null)) &&
      (xaAirInstFacts(ins) === null) &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i64") &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      trM.has(xaAirVOpArg1(nth(1n, as))) &&
      i32vM.has((trM.get(xaAirVOpArg1(nth(1n, as))) ?? null)))) {
      const rep = xaAirR5ResolveSub([sym("var"), (trM.get(xaAirVOpArg1(nth(1n, as))) ?? null)], subM, 16n);
      return xaAirR5caRwIv(iv, al_wrap((i + 1n)), n, b, idom, nb, sxM, i32vM, trM, acM, abM, dbM, ucM, mapPut(subM, d, rep), acc, true);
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
      return xaAirR5caRwIv(iv, al_wrap((i + 1n)), n, b, idom, nb, sxM, i32vM, trM, acM, abM, dbM, ucM, subM, cons(ni, acc), true);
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
        return xaAirR5caRwIv(iv, al_wrap((i + 1n)), n, b, idom, nb, sxM, i32vM, trM, acM, abM, dbM, ucM, subM, cons(ni, acc), true);
      } else {
        return xaAirR5caRwIv(iv, al_wrap((i + 1n)), n, b, idom, nb, sxM, i32vM, trM, acM, abM, dbM, ucM, subM, cons(ins, acc), chg);
      }
    } else {
      return xaAirR5caRwIv(iv, al_wrap((i + 1n)), n, b, idom, nb, sxM, i32vM, trM, acM, abM, dbM, ucM, subM, cons(ins, acc), chg);
    }
  }
}

// local
function xaAirR5caRpoLoop(rpo: unknown, blocks: readonly unknown[], idom: unknown, nb: bigint, sxM: unknown, i32vM: unknown, trM: unknown, acM: unknown, abM: unknown, dbM: unknown, ucM: unknown, subM: unknown, edits: unknown, chg: unknown): unknown {
  if ((rpo === null)) {
    return [edits, subM, chg];
  } else {
    const b = head(rpo);
    const blk = al_vec_ref(blocks, b);
    const iv = xaAirBlkInsts(blk);
    const r = xaAirR5caRwIv(iv, 0n, al_len(iv), b, idom, nb, sxM, i32vM, trM, acM, abM, dbM, ucM, subM, null, null);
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
    return xaAirR5caRpoLoop(tail(rpo), blocks, idom, nb, sxM, i32vM, trM, acM, abM, dbM, ucM, nth(1n, r), ed1, (al_truthy(chg) ? chg : nth(2n, r)));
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
        const sc = xaAirR5caScanRpo(rpo, blks, vt, new Map(), new Map(), new Map(), new Map(), new Map());
        const abM = xaAirR5caScanAddb(rpo, blks, new Map());
        const dbM = xaAirR5caDefBlks(blks, 0n, nb, new Map());
        const ucM = xaAirR5UcBlks(blks, 0n, nb, new Map());
        const rw = xaAirR5caRpoLoop(rpo, blks, idom, nb, nth(0n, sc), nth(3n, sc), nth(1n, sc), nth(2n, sc), abM, dbM, ucM, new Map(), new Map(), null);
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
export function xaAirR5uaParamAliasOf(blks: readonly unknown[], b: bigint, nb: bigint, tnm: unknown, pidx: bigint, pnm: unknown, initVar: unknown): unknown {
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
    } else if ((al_equal(op, "l.sext") &&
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
      const vn = xaAirVOpArg1(head(as));
      const ep = (invRf.get(vn) ?? null);
      const w = (i32fM.has(vn) ? 35n : 49n);
      return xaAirR5uaScanIv(vt, iv, al_wrap((i + 1n)), n, invRf, i32fM, mapPut(swM, d, w), mapPut(utM, d, [sym("vb"), ep]));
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

export function xaAirR5uaScanRpo(rpo: unknown, blocks: readonly unknown[], vt: unknown, invRf: unknown, i32fM: unknown, swM: unknown, utM: unknown): unknown {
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

/** Depth-1 or depth-2 non-recursive untagged expression emitter (handles `base + (x<<k)` AND `(base + (x<<k)) + K8`!). */
// local
function xaAirR5uaEmitD1(node: unknown, vt: unknown, taken: unknown, hoistM: unknown): unknown {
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

// local
function xaAirR5uaEmitSub(node: unknown, vt: unknown, taken: unknown, hoistM: unknown): unknown {
  if ((!(al_eq(head(node), sym("bin"))))) {
    return xaAirR5uaEmitLeaf(node, vt, taken, hoistM);
  } else {
    const r0 = xaAirR5uaEmitD1(nth(2n, node), vt, taken, hoistM);
    if ((r0 === null)) {
      return null;
    } else {
      const r1 = xaAirR5uaEmitD1(nth(3n, node), vt, nth(2n, r0), nth(3n, r0));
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
      al_truthy((() => {
        const a0 = xaAirVOpArg1(nth(0n, as));
        const bd = (add1.has(a0) ? (add1.get(a0) ?? null) : a0);
        return xaAirR5uaDomNonnegP(b, blocks, idom, pc, it, ultD, bd, 24n);
      })()))) {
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
function xaAirR8uaDistIv(iv: readonly unknown[], i: bigint, n: bigint, b: bigint, nb: bigint, idom: unknown, sdM: unknown, offM: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return cons((al_truthy(chg) ? xaAirListToVec(reverse(acc)) : iv), chg);
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const d = xaAirR4OneDst(ins);
    const ent = (
      ((!(d === null)) &&
        (xaAirInstFacts(ins) === null) &&
        al_equal(op, "l.sar") &&
        (xaListLen(as) === 2n) &&
        al_equal(al_str(xaAirVDstType(head(xaAirInstDsts(ins)))), "i64") &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
        al_equal(xaAirVOpArg1(nth(1n, as)), 3n))
        ? (offM.get(xaAirVOpArg1(nth(0n, as))) ?? null)
        : null
    );
    const sd = ((ent === null) ? null : (sdM.get(nth(1n, ent)) ?? null));
    const domOk = (
      (!(sd === null))
        ? (() => {
          const bs = nth(1n, sd);
          const is = nth(2n, sd);
          if ((bs === b)) {
            return al_bool((is < i));
          } else {
            return xaAirR1DomP(bs, b, idom, nb);
          }
        })()
        : null
    );
    if ((!al_truthy(domOk))) {
      return xaAirR8uaDistIv(iv, al_wrap((i + 1n)), n, b, nb, idom, sdM, offM, cons(ins, acc), chg);
    } else {
      const ni = xaAirMkInst(
        xaAirInstDsts(ins),
        nth(0n, ent),
        [[sym("var"), nth(0n, sd)], [sym("imm-i"), nth(2n, ent)]],
        null,
        xaAirInstSrc(ins),
        xaAirInstAttrs(ins)
      );
      return xaAirR8uaDistIv(iv, al_wrap((i + 1n)), n, b, nb, idom, sdM, offM, cons(ni, acc), true);
    }
  }
}

// local
function xaAirR8uaDistBlks(blks: readonly unknown[], b: bigint, nb: bigint, idom: unknown, sdM: unknown, offM: unknown, acc: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return cons((al_truthy(chg) ? xaAirListToVec(reverse(acc)) : blks), chg);
  } else {
    const blk = al_vec_ref(blks, b);
    const iv = xaAirBlkInsts(blk);
    const r = xaAirR8uaDistIv(iv, 0n, al_len(iv), b, nb, idom, sdM, offM, null, null);
    if (al_truthy(tail(r))) {
      return xaAirR8uaDistBlks(blks, al_wrap((b + 1n)), nb, idom, sdM, offM, cons(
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
      return xaAirR8uaDistBlks(blks, al_wrap((b + 1n)), nb, idom, sdM, offM, cons(blk, acc), chg);
    }
  }
}

// local
function xaAirR8uaDistPass(rpo: unknown, blks: readonly unknown[], nb: bigint, idom: unknown, vt: unknown, utM: unknown): unknown {
  const offM = xaAirR8uaScanOffBlks(blks, 0n, nb, utM, new Map());
  if ((al_len(offM) === 0n)) {
    return cons(blks, null);
  } else {
    const sd0 = xaAirR8uaScanSarsRpo(rpo, blks, utM, new Map());
    const cm = xaAirR8uaCntUsesBlks(blks, 0n, nb, idom, sd0, offM, new Map());
    const synM = xaAirR8uaMkSyn(mapKeys(cm), cm, sd0, vt, new Map(), new Map());
    const b1 = ((al_len(synM) === 0n) ? blks : xaAirR8uaInsSynBlks(blks, 0n, nb, synM, null));
    const sd1 = ((al_len(synM) === 0n) ? sd0 : xaAirR8uaScanSarsRpo(rpo, b1, utM, new Map()));
    if ((al_len(sd1) === 0n)) {
      return cons(blks, null);
    } else {
      const r = xaAirR8uaDistBlks(b1, 0n, nb, idom, sd1, offM, null, null);
      if (al_truthy(tail(r))) {
        return r;
      } else {
        return cons(blks, null);
      }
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
        const blks1 = (al_truthy(tail(gr)) ? xaAirFnBlocks(fMid) : blks);
        const nb1 = al_len(blks1);
        const bi1 = (al_truthy(tail(gr)) ? xaAirFnBlkidx(fMid) : bi);
        const vt1 = (al_truthy(tail(gr)) ? xaAirFnValtbl(fMid) : vt);
        const pri1 = (al_truthy(tail(gr)) ? xaAirOptBlksPri(blks1, bi1) : pri);
        const preds1 = nth(0n, pri1);
        const rpo1 = nth(1n, pri1);
        const idom1 = nth(2n, pri1);
        if ((!(xaListLen(rpo1) === nb1))) {
          return fMid;
        } else {
          const sc3 = (
            (!al_truthy(tail(gr)))
              ? sc1
              : (() => {
                const it1 = xaAirDbpInstTgtsBlks(blks1, 0n, nb1, new Map());
                const inv1 = xaAirR5uaCollectInv(blks1, nb1, preds1, it1);
                const i32f1 = xaAirR5uaCollectI32f(blks1, 0n, nb1, new Map());
                const sc2 = xaAirR5uaScanRpo(rpo1, blks1, vt1, inv1, i32f1, new Map(), new Map());
                const sw2 = xaAirR5uaI32Bparams(blks1, nb1, it1, nth(0n, sc2));
                return xaAirR5uaScanRpo(rpo1, blks1, vt1, inv1, i32f1, sw2, new Map());
              })()
          );
          if ((al_len(nth(1n, sc3)) === 0n)) {
            return fMid;
          } else {
            const dr = xaAirR8uaDistPass(rpo1, blks1, nb1, idom1, vt1, nth(1n, sc3));
            if (al_truthy(tail(dr))) {
              return xaAirR5uaRound(xaAirOptLCfgDce(xaAirOptLFnCore(xaAirOptRebuildFn(fMid, head(dr)))), al_wrap((rem - 1n)));
            } else {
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
                const fNext = xaAirOptLCfgDce(xaAirOptLFnCore(xaAirOptRebuildFn(fMid, b2)));
                return xaAirR5uaRound(fNext, al_wrap((rem - 1n)));
              }
            }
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
    return xaAirR5uaRound(fn, 4n);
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
    } else if ((al_equal(op, "l.val.bits") &&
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
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))) &&
      (xaAirVOpArg1(nth(1n, as)) > 0n) &&
      (xaAirVOpArg1(nth(1n, as)) <= 1048576n))) {
      const v0 = xaAirVOpArg1(nth(0n, as));
      const lv = xaAirVOpArg1(nth(1n, as));
      const pr = (acM.get(v0) ?? null);
      if (((!(pr === null)) && (tail(pr) < lv))) {
        return xaAirR5sbScanIv(iv, al_wrap((i + 1n)), n, fixM, shM, acM, mapPut(ulM, d, [head(pr), tail(pr), lv]), eqM);
      } else if ((pr === null)) {
        return xaAirR5sbScanIv(iv, al_wrap((i + 1n)), n, fixM, shM, acM, mapPut(ulM, d, [v0, 0n, lv]), eqM);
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
                                                  (!(u === null))
                                                    ? (
                                                      al_equal(nth(0n, u), s)
                                                        ? (() => {
                                                          const c1 = nth(1n, u);
                                                          const l1 = nth(2n, u);
                                                          return (
                                                            al_bool((c1 >= 0n)) &&
                                                            (
                                                              al_bool((c2 >= 0n)) &&
                                                              (
                                                                al_bool((c1 < l1)) &&
                                                                (
                                                                  al_bool((c2 < lv)) &&
                                                                  (
                                                                    (al_bool((c1 === 0n)) && al_bool((al_wrap((l1 + c2)) <= lv))) ||
                                                                    (
                                                                      (al_bool((c1 === c2)) && al_bool((l1 <= lv))) ||
                                                                      (
                                                                        (
                                                                          al_bool((m > 0n)) &&
                                                                          (
                                                                            al_bool((l1 <= lv)) &&
                                                                            (
                                                                              al_bool((c1 <= c2)) &&
                                                                              al_bool((al_div(al_wrap((al_wrap((l1 - 1n)) - c1)), m) <= al_div(al_wrap((al_wrap((lv - 1n)) - c2)), m)))
                                                                            )
                                                                          )
                                                                        ) ||
                                                                        (
                                                                          al_bool((m > 0n)) &&
                                                                          (al_bool((l1 <= lv)) && (al_bool((c2 <= c1)) && al_bool((al_div(c2, m) === al_div(c1, m)))))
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
      const m0 = (shM.get(s) ?? null);
      const m = ((m0 === null) ? 0n : m0);
      if (al_truthy(xaAirR5sbDomCoveredP(b, blocks, idom, pc, it, ulM, s, c, lv, m, 48n))) {
        const ni = xaAirMkInst(
          xaAirInstDsts(ins),
          "l.eq",
          [[sym("imm-i"), 0n], [sym("imm-i"), 0n]],
          null,
          xaAirInstSrc(ins),
          xaAirInstAttrs(ins)
        );
        return xaAirR5sbRwIv(iv, al_wrap((i + 1n)), n, b, blocks, idom, pc, it, shM, ulM, eqM, cons(ni, acc), true);
      } else if (((m > 0n) &&
        (c > 0n) &&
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
  } else if (al_truthy(xaAirR5ubOpsHasVar(xaAirInstArgs(al_vec_ref(iv, i)), pnm))) {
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
      if (al_truthy(xaAirR5ubOpsHasVar(xaAirVOpArg2(a), pnm))) {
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
    const vb = (al_truthy(isFix) ? xaAirR5ubFindVb(iv, 0n, al_len(iv), pnm) : null);
    if (((!(vb === null)) && al_truthy(xaAirR2uFactsCleanP(fn, blks, mapPut(new Map(), pnm, true))))) {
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
    return xaAirOptLCfgDce(
      xaAirOptRebuildFn(
        fn,
        xaAirR5ubHoistInvBlks(blks, 0n, nb, hbid, hnm, k, vbI, head(ip), preIns, null)
      )
    );
  } else if ((hbid > 0n)) {
    return xaAirOptLCfgDce(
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
      return xaAirOptLCfgDce(xaAirOptRebuildFn(fn, all));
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
    if (((nb < 2n) ||
      (!(al_truthy(xaAirR5HasLhP(blks, 0n, nb)))) ||
      (!(al_truthy(xaAirR4NoRegP(blks, 0n, nb)))))) {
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
    const f1 = xaAirR5ubRounds(fn, 4n);
    if (al_eq(f1, fn)) {
      return fn;
    } else {
      return xaAirOptLFnCore(f1);
    }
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
 * Also collects `be-incs` (the exact subset of `inc-m` consumed by backedges) so callers verify EVERY `(l.add iv 8)`
 * in `inc-m` is exclusively a backedge increment and never escapes to an early exit or side computation!
 */
// local
function xaAirR5aiCheckEdges(blks: readonly unknown[], b: bigint, nb: bigint, hbid: bigint, hnm: unknown, k: bigint, idom: unknown, incM: unknown, ucM: unknown, preAcc: unknown, beIncs: unknown): unknown {
  if ((b >= nb)) {
    return cons(preAcc, beIncs);
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blks, b));
    if ((tm === null)) {
      return xaAirR5aiCheckEdges(blks, al_wrap((b + 1n)), nb, hbid, hnm, k, idom, incM, ucM, preAcc, beIncs);
    } else {
      const r = xaAirR5aiCeOps(xaAirTermArgs(tm), b, hbid, hnm, k, idom, nb, incM, ucM, preAcc, beIncs);
      if (al_eq(r, sym("bad"))) {
        return sym("bad");
      } else {
        return xaAirR5aiCheckEdges(blks, al_wrap((b + 1n)), nb, hbid, hnm, k, idom, incM, ucM, head(r), tail(r));
      }
    }
  }
}

// local
function xaAirR5aiCeOps(ops: unknown, b: bigint, hbid: bigint, hnm: unknown, k: bigint, idom: unknown, nb: bigint, incM: unknown, ucM: unknown, preAcc: unknown, beIncs: unknown): unknown {
  if ((ops === null)) {
    return cons(preAcc, beIncs);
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
            return xaAirR5aiCeOps(tail(ops), b, hbid, hnm, k, idom, nb, incM, ucM, preAcc, mapPut(beIncs, xaAirVOpArg1(op), true));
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
          return xaAirR5aiCeOps(tail(ops), b, hbid, hnm, k, idom, nb, incM, ucM, cons(b, op), beIncs);
        }
      }
    } else if (al_eq(tg, sym("sw-arm"))) {
      return sym("bad");
    } else {
      return xaAirR5aiCeOps(tail(ops), b, hbid, hnm, k, idom, nb, incM, ucM, preAcc, beIncs);
    }
  }
}

/**
 * Map `vb -> t` for every `vb = (l.val.bits p)` where `p` is a ranged-fix `[-2^31, 2^31-1]` param (in `i32f-m`)!
 * Collect `i64` vars proven to be multiples of 8 (`low3 == 0`) strictly within `[-2^48, 2^48]` (so `base + lim`
 * and `iv + 8` NEVER wrap signed 64-bit!):
 *  (1) `(l.val.bits p)` for `ranged-fix` `p` in `[-2^45, 2^45]` (`[-2^48, 2^48]`),
 *  (2) `(l.shl x 3)` for `x` proven `sext/zext(i32)` (`[-2^31, 2^32-1]` -> `[-2^34, 2^35-8]`),
 *  (3) `(l.add/sub a b)` of two `s32x8` vars or `s32x8` + small mult-of-8 imm `|K8| <= 1048576` (`[-2^36, 2^36]`),
 *  (4) `(l.val.bits fw)` where `fw = (l.fix.word w) (attr tag0 t)` and `w` is already in `rfv-m`!
 */
// local
function xaAirR5aiRfixRpo(rpo: unknown, blks: readonly unknown[], vt: unknown, i32fM: unknown, s32M: unknown, sx8M: unknown, fwM: unknown, m: unknown): unknown {
  if ((rpo === null)) {
    return m;
  } else {
    const iv = xaAirBlkInsts(al_vec_ref(blks, head(rpo)));
    const r = xaAirR5aiRfvIv(iv, 0n, al_len(iv), vt, i32fM, s32M, sx8M, fwM, m);
    return xaAirR5aiRfixRpo(tail(rpo), blks, vt, i32fM, nth(0n, r), nth(1n, r), nth(2n, r), nth(3n, r));
  }
}

// local
function xaAirR5aiRfvIv(iv: readonly unknown[], i: bigint, n: bigint, vt: unknown, i32fM: unknown, s32M: unknown, sx8M: unknown, fwM: unknown, m: unknown): unknown {
  if ((i >= n)) {
    return [s32M, sx8M, fwM, m];
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const d = xaAirR4OneDst(ins);
    const as = xaAirInstArgs(ins);
    if ((d === null)) {
      return xaAirR5aiRfvIv(iv, al_wrap((i + 1n)), n, vt, i32fM, s32M, sx8M, fwM, m);
    } else if (((al_equal(op, "l.sext") || al_equal(op, "l.zext")) &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i64") &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_equal(al_str(xaAirVOpType(nth(1n, as), vt)), "i32"))) {
      return xaAirR5aiRfvIv(iv, al_wrap((i + 1n)), n, vt, i32fM, mapPut(s32M, d, true), sx8M, fwM, m);
    } else if ((al_equal(op, "l.shl") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      s32M.has(xaAirVOpArg1(nth(0n, as))) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), 3n))) {
      return xaAirR5aiRfvIv(iv, al_wrap((i + 1n)), n, vt, i32fM, s32M, mapPut(sx8M, d, true), fwM, mapPut(m, d, true));
    } else if (((al_equal(op, "l.add") || al_equal(op, "l.sub")) &&
      (xaListLen(as) === 2n) &&
      al_truthy((() => {
        const a0 = nth(0n, as);
        const a1 = nth(1n, as);
        return (
          (al_eq(xaAirVOpTag(a0), sym("var")) &&
            sx8M.has(xaAirVOpArg1(a0)) &&
            al_eq(xaAirVOpTag(a1), sym("var")) &&
            sx8M.has(xaAirVOpArg1(a1)))
            ? true
            : al_or(
              (
                al_eq(xaAirVOpTag(a0), sym("var"))
                  ? (
                    sx8M.has(xaAirVOpArg1(a0))
                      ? (
                        al_eq(xaAirVOpTag(a1), sym("imm-i"))
                          ? (
                            al_truthy(xaAirS3FixnumP(xaAirVOpArg1(a1)))
                              ? (
                                al_bool((xaAirVOpArg1(a1) >= -1048576n)) &&
                                (al_bool((xaAirVOpArg1(a1) <= 1048576n)) && al_bool(((xaAirVOpArg1(a1) & 7n) === 0n)))
                              )
                              : null
                          )
                          : null
                      )
                      : null
                  )
                  : null
              ),
              () => (
                al_eq(xaAirVOpTag(a1), sym("var"))
                  ? (
                    sx8M.has(xaAirVOpArg1(a1))
                      ? (
                        al_eq(xaAirVOpTag(a0), sym("imm-i"))
                          ? (
                            al_truthy(xaAirS3FixnumP(xaAirVOpArg1(a0)))
                              ? (
                                al_bool((xaAirVOpArg1(a0) >= -1048576n)) &&
                                (al_bool((xaAirVOpArg1(a0) <= 1048576n)) && al_bool(((xaAirVOpArg1(a0) & 7n) === 0n)))
                              )
                              : null
                          )
                          : null
                      )
                      : null
                  )
                  : null
              )
            )
        );
      })()))) {
      return xaAirR5aiRfvIv(iv, al_wrap((i + 1n)), n, vt, i32fM, s32M, sx8M, fwM, mapPut(m, d, true));
    } else if ((al_equal(op, "l.fix.word") &&
      (xaListLen(as) === 1n) &&
      al_eq(xaAirVOpTag(head(as)), sym("var")) &&
      m.has(xaAirVOpArg1(head(as))) &&
      al_truthy(xaAirR5ubTag0TrueP(xaAirInstAttrs(ins))))) {
      return xaAirR5aiRfvIv(iv, al_wrap((i + 1n)), n, vt, i32fM, s32M, sx8M, mapPut(fwM, d, true), m);
    } else if ((al_equal(op, "l.val.bits") &&
      (xaListLen(as) === 1n) &&
      al_eq(xaAirVOpTag(head(as)), sym("var")) &&
      (i32fM.has(xaAirVOpArg1(head(as))) || fwM.has(xaAirVOpArg1(head(as)))))) {
      return xaAirR5aiRfvIv(iv, al_wrap((i + 1n)), n, vt, i32fM, s32M, sx8M, fwM, mapPut(m, d, true));
    } else {
      return xaAirR5aiRfvIv(iv, al_wrap((i + 1n)), n, vt, i32fM, s32M, sx8M, fwM, m);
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
 * Verify an `lv-bce-fh` preheader `pblk` (branching on `lv_ok -> hnm`) explicitly checks at runtime:
 *  (1) `lim_vb + 8 > lim_vb` (so `lim_vb <= INT64_MAX - 8`, `iv + 8` can NEVER wrap while `iv < lim_vb`),
 *  (2) `(base_vb >> 3) >= 0` (so `0 <= base_vb >> 3 <= 2^60 - 1`, and `(base_vb >> 3) + (lim_vb >> 3) in [-2^60, 2^61-2]`),
 *  (3) `l.add.ovf (lim_vb - 1 - ((lim_vb - 1) & 7)) base_vb` has `ovf == 0` (so `base_vb + iv` NEVER overflows for any `0 <= iv < lim_vb`)!
 * When `init == 0` and both `base_vb, lim_vb` are `(l.val.bits fix)` (`low3 == 0`), this proves 100% wrap-free scaling!
 */
// local
function xaAirR5aiPreOvfOk(pblk: unknown, hnm: unknown, baseVb: unknown, limVb: unknown, iop: unknown): unknown {
  const tm = xaAirBlkTerm(pblk);
  if (((tm === null) ||
    (!(al_equal(al_str(xaAirTermOp(tm)), "br"))) ||
    (!(al_eq(xaAirVOpTag(iop), sym("imm-i")))) ||
    (!(al_equal(xaAirVOpArg1(iop), 0n))))) {
    return null;
  } else {
    const tas = xaAirTermArgs(tm);
    const okT = (
      al_bool((xaListLen(tas) >= 3n)) &&
      (
        al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")) &&
        (
          al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")) &&
          (
            al_equal(al_str(xaAirVOpArg1(nth(1n, tas))), hnm) &&
            (
              al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref")) &&
              al_bool((!(al_equal(al_str(xaAirVOpArg1(nth(2n, tas))), hnm))))
            )
          )
        )
      )
    );
    if ((!al_truthy(okT))) {
      return null;
    } else {
      const iv = xaAirBlkInsts(pblk);
      const st = xaAirR5aiPreScan(iv, 0n, al_len(iv), baseVb, limVb, new Map(), null, null, null, null, null, null, null, null);
      return xaAirR5aiPreConjOk(xaAirVOpArg1(nth(0n, tas)), st);
    }
  }
}

// local
function xaAirR5aiPreScan(iv: readonly unknown[], i: bigint, n: bigint, bvb: unknown, lvb: unknown, dm: unknown, lc: unknown, lm1: unknown, rm: unknown, xh: unknown, ovfZ: unknown, cGt: unknown, cGe: unknown, cNov: unknown): unknown {
  if ((i >= n)) {
    return [dm, cGt, cGe, cNov];
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    const d = xaAirR4OneDst(ins);
    const dm1 = ((d === null) ? dm : mapPut(dm, d, ins));
    if (((!(d === null)) &&
      al_equal(op, "l.add") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, as)), lvb) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), 8n))) {
      return xaAirR5aiPreScan(iv, al_wrap((i + 1n)), n, bvb, lvb, dm1, d, lm1, rm, xh, ovfZ, cGt, cGe, cNov);
    } else if (((!(d === null)) &&
      al_equal(op, "l.gt") &&
      (xaListLen(as) === 2n) &&
      (!(lc === null)) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, as)), lc) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), lvb))) {
      return xaAirR5aiPreScan(iv, al_wrap((i + 1n)), n, bvb, lvb, dm1, lc, lm1, rm, xh, ovfZ, d, cGe, cNov);
    } else if (((!(d === null)) &&
      al_equal(op, "l.sub") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, as)), lvb) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), 1n))) {
      return xaAirR5aiPreScan(iv, al_wrap((i + 1n)), n, bvb, lvb, dm1, lc, d, rm, xh, ovfZ, cGt, cGe, cNov);
    } else if (((!(d === null)) &&
      al_equal(op, "l.and") &&
      (xaListLen(as) === 2n) &&
      (!(lm1 === null)) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, as)), lm1) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), 7n))) {
      return xaAirR5aiPreScan(iv, al_wrap((i + 1n)), n, bvb, lvb, dm1, lc, lm1, d, xh, ovfZ, cGt, cGe, cNov);
    } else if (((!(d === null)) &&
      al_equal(op, "l.sub") &&
      (xaListLen(as) === 2n) &&
      (!(lm1 === null)) &&
      (!(rm === null)) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, as)), lm1) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), rm))) {
      return xaAirR5aiPreScan(iv, al_wrap((i + 1n)), n, bvb, lvb, dm1, lc, lm1, rm, d, ovfZ, cGt, cGe, cNov);
    } else if ((al_equal(op, "l.add.ovf") &&
      (xaListLen(ds) === 2n) &&
      (xaListLen(as) === 2n) &&
      (!(xh === null)) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      ((al_equal(xaAirVOpArg1(nth(0n, as)), xh) && al_equal(xaAirVOpArg1(nth(1n, as)), bvb)) ||
        (al_equal(xaAirVOpArg1(nth(0n, as)), bvb) && al_equal(xaAirVOpArg1(nth(1n, as)), xh))))) {
      return xaAirR5aiPreScan(iv, al_wrap((i + 1n)), n, bvb, lvb, dm1, lc, lm1, rm, xh, xaAirVParamName(nth(1n, ds)), cGt, cGe, cNov);
    } else if (((!(d === null)) &&
      al_equal(op, "l.zext") &&
      (xaListLen(as) === 2n) &&
      (!(ovfZ === null)) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), ovfZ))) {
      return xaAirR5aiPreScan(iv, al_wrap((i + 1n)), n, bvb, lvb, dm1, lc, lm1, rm, xh, d, cGt, cGe, cNov);
    } else if (((!(d === null)) &&
      al_equal(op, "l.eq") &&
      (xaListLen(as) === 2n) &&
      (!(ovfZ === null)) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, as)), ovfZ) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), 0n))) {
      return xaAirR5aiPreScan(iv, al_wrap((i + 1n)), n, bvb, lvb, dm1, lc, lm1, rm, xh, ovfZ, cGt, cGe, d);
    } else if (((!(d === null)) &&
      al_equal(op, "l.ge") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), 0n) &&
      al_truthy((() => {
        const si = (dm.get(xaAirVOpArg1(nth(0n, as))) ?? null);
        return (
          al_bool((!(si === null))) &&
          (
            al_equal(al_str(xaAirInstOp(si)), "l.sar") &&
            (
              al_bool((xaListLen(xaAirInstArgs(si)) === 2n)) &&
              (
                al_eq(xaAirVOpTag(nth(0n, xaAirInstArgs(si))), sym("var")) &&
                (
                  al_equal(xaAirVOpArg1(nth(0n, xaAirInstArgs(si))), bvb) &&
                  (
                    al_eq(xaAirVOpTag(nth(1n, xaAirInstArgs(si))), sym("imm-i")) &&
                    al_equal(xaAirVOpArg1(nth(1n, xaAirInstArgs(si))), 3n)
                  )
                )
              )
            )
          )
        );
      })()))) {
      return xaAirR5aiPreScan(iv, al_wrap((i + 1n)), n, bvb, lvb, dm1, lc, lm1, rm, xh, ovfZ, cGt, d, cNov);
    } else {
      return xaAirR5aiPreScan(iv, al_wrap((i + 1n)), n, bvb, lvb, dm1, lc, lm1, rm, xh, ovfZ, cGt, cGe, cNov);
    }
  }
}

/** Collect all boolean atoms conjoined via `l.ne _ 0` / `l.and` / `l.zext` into `cond-v` (tail-recursive worklist). */
// local
function xaAirR5aiConjWl(wl: unknown, dm: unknown, seen: unknown, fuel: bigint): unknown {
  if (((wl === null) || (fuel <= 0n))) {
    return seen;
  } else {
    const v = head(wl);
    const rest = tail(wl);
    if (seen.has(v)) {
      return xaAirR5aiConjWl(rest, dm, seen, al_wrap((fuel - 1n)));
    } else {
      const s1 = mapPut(seen, v, true);
      const ins = (dm.get(v) ?? null);
      if ((ins === null)) {
        return xaAirR5aiConjWl(rest, dm, s1, al_wrap((fuel - 1n)));
      } else {
        const op = al_str(xaAirInstOp(ins));
        const as = xaAirInstArgs(ins);
        if ((al_equal(op, "l.ne") &&
          (xaListLen(as) === 2n) &&
          al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
          al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
          al_equal(xaAirVOpArg1(nth(1n, as)), 0n))) {
          return xaAirR5aiConjWl(cons(xaAirVOpArg1(nth(0n, as)), rest), dm, s1, al_wrap((fuel - 1n)));
        } else if ((al_equal(op, "l.zext") &&
          (xaListLen(as) === 2n) &&
          al_eq(xaAirVOpTag(nth(1n, as)), sym("var")))) {
          return xaAirR5aiConjWl(cons(xaAirVOpArg1(nth(1n, as)), rest), dm, s1, al_wrap((fuel - 1n)));
        } else if ((al_equal(op, "l.and") &&
          (xaListLen(as) === 2n) &&
          al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
          al_eq(xaAirVOpTag(nth(1n, as)), sym("var")))) {
          return xaAirR5aiConjWl(cons(xaAirVOpArg1(nth(0n, as)), cons(xaAirVOpArg1(nth(1n, as)), rest)), dm, s1, al_wrap((fuel - 1n)));
        } else {
          return xaAirR5aiConjWl(rest, dm, s1, al_wrap((fuel - 1n)));
        }
      }
    }
  }
}

// local
function xaAirR5aiPreConjOk(condV: unknown, st: unknown): unknown {
  const dm = nth(0n, st);
  const cGt = nth(1n, st);
  const cGe = nth(2n, st);
  const cNov = nth(3n, st);
  if (((cGt === null) || (cGe === null) || (cNov === null))) {
    return null;
  } else {
    const atoms = xaAirR5aiConjWl([condV], dm, new Map(), 24n);
    return (al_bool(atoms.has(cGt)) && (al_bool(atoms.has(cGe)) && al_bool(atoms.has(cNov))));
  }
}

/**
 * Require EITHER strict `ranged-fix` (`[-2^48, 2^48]`) for `base-vb`, `lim-vb`, `init-vb`, OR an explicit
 * `lv-bce-fh` preheader checking `lim+8 > lim && base>>3 >= 0 && ovf(base + last_iv) == 0` with `init == 0`
 * and both `base-vb, lim-vb` proven `(l.val.bits fix)` (`low3 == 0`)!
 */
// local
function xaAirR5aiFind(fn: unknown, blks: readonly unknown[], b: bigint, nb: bigint, bi: unknown, pc: unknown, idom: unknown, it: unknown, ucM: unknown, dbM: unknown, rfvM: unknown, fixvM: unknown): unknown {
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
      return xaAirR5aiFind(fn, blks, al_wrap((b + 1n)), nb, bi, pc, idom, it, ucM, dbM, rfvM, fixvM);
    } else {
      const hit = xaAirR5aiTryPs(fn, blks, b, nb, bnm, xaAirBlkParams(blk), 0n, bi, pc, idom, it, ucM, dbM, rfvM, fixvM);
      if ((!(hit === null))) {
        return hit;
      } else {
        return xaAirR5aiFind(fn, blks, al_wrap((b + 1n)), nb, bi, pc, idom, it, ucM, dbM, rfvM, fixvM);
      }
    }
  }
}

// local
function xaAirR5aiTryPs(fn: unknown, blks: readonly unknown[], b: bigint, nb: bigint, bnm: unknown, ps: unknown, k: bigint, bi: unknown, pc: unknown, idom: unknown, it: unknown, ucM: unknown, dbM: unknown, rfvM: unknown, fixvM: unknown): unknown {
  if ((ps === null)) {
    return null;
  } else {
    const p = head(ps);
    const pnm = xaAirVParamName(p);
    const ty = al_str(xaAirVParamType(p));
    if (((!(al_equal(ty, "i64"))) || (xaListLen(p) >= 3n))) {
      return xaAirR5aiTryPs(fn, blks, b, nb, bnm, tail(ps), al_wrap((k + 1n)), bi, pc, idom, it, ucM, dbM, rfvM, fixvM);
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
      const rOk = (al_bool((!(limVb === null))) && (al_bool(rfvM.has(baseVb)) && al_bool(rfvM.has(limVb))));
      const fOk = (al_bool((!(limVb === null))) && (al_bool(fixvM.has(baseVb)) && al_bool(fixvM.has(limVb))));
      const cer = (
        ((!(limVb === null)) && (al_len(sars) === al_len(addM)) && (al_truthy(rOk) || al_truthy(fOk)))
          ? xaAirR5aiCheckEdges(blks, 0n, nb, b, bnm, k, idom, incM, ucM, null, new Map())
          : sym("bad")
      );
      const pre = ((al_eq(cer, sym("bad")) || (!(al_len(tail(cer)) === al_len(incM)))) ? sym("bad") : head(cer));
      if (((!(pre === null)) &&
        (!(al_eq(pre, sym("bad")))) &&
        al_truthy((() => {
          const iop = tail(pre);
          return al_or(
            (
              al_truthy(rOk)
                ? (al_eq(xaAirVOpTag(iop), sym("imm-i")) || al_bool(rfvM.has(xaAirVOpArg1(iop))))
                : null
            ),
            () => (
              al_truthy(fOk)
                ? xaAirR5aiPreOvfOk(al_vec_ref(blks, head(pre)), bnm, baseVb, limVb, iop)
                : null
            )
          );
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
        return xaAirR5aiTryPs(fn, blks, b, nb, bnm, tail(ps), al_wrap((k + 1n)), bi, pc, idom, it, ucM, dbM, rfvM, fixvM);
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
    if (((nb < 3n) ||
      (!(al_truthy(xaAirR5HasLhP(blks, 0n, nb)))) ||
      (!(al_truthy(xaAirR4NoRegP(blks, 0n, nb)))))) {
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
        const rfvM = xaAirR5aiRfixRpo(rpo, blks, xaAirFnValtbl(fn), rfixM, new Map(), new Map(), new Map(), new Map());
        const fixM = xaAirR5sbFixParams(blks, 0n, nb, new Map());
        const fixvM = xaAirR5aiRfixRpo(rpo, blks, xaAirFnValtbl(fn), fixM, new Map(), new Map(), new Map(), new Map());
        const hit = xaAirR5aiFind(fn, blks, 0n, nb, bi, pc, idom, it, ucM, dbM, rfvM, fixvM);
        if ((hit === null)) {
          return fn;
        } else {
          return xaAirR5aiRounds(xaAirR5aiApply(fn, blks, nb, hit), al_wrap((rem - 1n)));
        }
      }
    }
  }
}

/**
 * Hoist loop-invariant `i64` (factless) or `val` (non-owning, facts covered by `init`!) loop-header params:
 * requires `init != pnm`, `idb != b` (strictly defined outside `H`), `dom(idb, pre-id)`, `dom(pre-id, b)`, and `r2u-facts-clean-p`.
 */
// local
function xaAirR5aiInvValSafeP(p: unknown, init: unknown, vt: unknown): unknown {
  const pfs = xaAirVParamFacts(p);
  const ifs = xaAirVValFacts(init, vt);
  return (
    al_truthy(xaAirOptLlParamsOkP([p]))
      ? (al_truthy(xaAirOptLlParamsOkP([[init, "val", ifs]])) ? xaAirOptLlFactsCoverP(pfs, ifs) : null)
      : null
  );
}

// local
function xaAirR5aiInvFindPs(fn: unknown, blks: readonly unknown[], b: bigint, nb: bigint, bnm: unknown, ps: unknown, k: bigint, idom: unknown, dbM: unknown): unknown {
  if ((ps === null)) {
    return null;
  } else {
    const p = head(ps);
    const pnm = xaAirVParamName(p);
    const ty = al_str(xaAirVParamType(p));
    const vt = xaAirFnValtbl(fn);
    const tyOk = ((al_equal(ty, "i64") && al_bool((xaListLen(p) < 3n))) || al_equal(ty, "val"));
    if ((al_truthy(tyOk) && al_truthy(xaAirR2uFactsCleanP(fn, blks, mapPut(new Map(), pnm, true))))) {
      const ip = xaAirR5ubInvPre(blks, 0n, nb, b, bnm, k, pnm, idom, null);
      if (((!(ip === null)) &&
        (!(al_eq(ip, sym("bad")))) &&
        (!(al_equal(tail(ip), pnm))) &&
        al_equal(al_str(xaAirVOpType([sym("var"), tail(ip)], vt)), ty) &&
        (al_equal(ty, "i64") || al_truthy(xaAirR5aiInvValSafeP(p, tail(ip), vt))) &&
        al_truthy(xaAirR1DomP(head(ip), b, idom, nb)) &&
        al_truthy((() => {
          const idb = (dbM.get(tail(ip)) ?? null);
          return ((!(idb === null)) ? ((!(idb === b)) ? xaAirR1DomP(idb, head(ip), idom, nb) : null) : null);
        })()))) {
        return [b, k, pnm, tail(ip)];
      } else {
        return xaAirR5aiInvFindPs(fn, blks, b, nb, bnm, tail(ps), al_wrap((k + 1n)), idom, dbM);
      }
    } else {
      return xaAirR5aiInvFindPs(fn, blks, b, nb, bnm, tail(ps), al_wrap((k + 1n)), idom, dbM);
    }
  }
}

// local
function xaAirR5aiInvFind(fn: unknown, blks: readonly unknown[], b: bigint, nb: bigint, idom: unknown, it: unknown, dbM: unknown): unknown {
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
      return xaAirR5aiInvFind(fn, blks, al_wrap((b + 1n)), nb, idom, it, dbM);
    } else {
      const hit = xaAirR5aiInvFindPs(fn, blks, b, nb, bnm, xaAirBlkParams(blk), 0n, idom, dbM);
      if ((!(hit === null))) {
        return hit;
      } else {
        return xaAirR5aiInvFind(fn, blks, al_wrap((b + 1n)), nb, idom, it, dbM);
      }
    }
  }
}

// local
function xaAirR5aiInvDropBlks(blks: readonly unknown[], b: bigint, nb: bigint, hbid: bigint, hnm: unknown, k: bigint, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blks, b);
    const tm = xaAirBlkTerm(blk);
    const nps = ((b === hbid) ? xaAirR4d2DropNth(xaAirBlkParams(blk), k, 0n, null) : xaAirBlkParams(blk));
    const ntm = (
      (tm === null)
        ? null
        : xaAirMkTerm(
          xaAirTermOp(tm),
          xaAirR5ubDropKOps(xaAirTermArgs(tm), hnm, k, null),
          xaAirTermSrc(tm),
          xaAirTermAttrs(tm)
        )
    );
    return xaAirR5aiInvDropBlks(blks, al_wrap((b + 1n)), nb, hbid, hnm, k, cons(xaAirMkBlk(b, xaAirBlkName(blk), nps, xaAirBlkInsts(blk), ntm, xaAirBlkAttrs(blk)), acc));
  }
}

// local
function xaAirR5aiInvRounds(fn: unknown, rem: bigint): unknown {
  if ((rem <= 0n)) {
    return fn;
  } else {
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    if (((nb < 2n) ||
      (!(al_truthy(xaAirR5HasLhP(blks, 1n, nb)))) ||
      (!(al_truthy(xaAirR4NoRegP(blks, 0n, nb)))))) {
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
        const dbM = xaAirR5caDefBlks(blks, 0n, nb, new Map());
        const hit = xaAirR5aiInvFind(fn, blks, 0n, nb, idom, it, dbM);
        if ((hit === null)) {
          return fn;
        } else {
          const hbid = nth(0n, hit);
          const hnm = al_str(xaAirBlkName(al_vec_ref(blks, hbid)));
          const b1 = xaAirR5aiInvDropBlks(blks, 0n, nb, hbid, hnm, nth(1n, hit), null);
          const b2 = xaAirR5SubBlks(b1, 0n, nb, mapPut(new Map(), nth(2n, hit), [sym("var"), nth(3n, hit)]), null);
          return xaAirR5aiInvRounds(xaAirOptRebuildFn(fn, b2), al_wrap((rem - 1n)));
        }
      }
    }
  }
}

/**
 * Hoist & CSE `(l.val.bits p)` for `(fix)` entry params `p` (`b0` params with 0 backedges to `b0`!) into `b0`
 * (100% GC-safe because `(fix)` is a non-heap immediate!), guaranteeing identical SSA `base-vb`/`lim-vb` across preheader & loop!
 */
// local
function xaAirR5aiEbFixPs(ps: unknown, m: unknown): unknown {
  if ((ps === null)) {
    return m;
  } else {
    const p = head(ps);
    const pnm = xaAirVParamName(p);
    const ty = al_str(xaAirVParamType(p));
    const ok = (al_equal(ty, "val") ? ((xaListLen(p) >= 3n) ? xaAirR5sbHasFixP(nth(2n, p)) : null) : null);
    return xaAirR5aiEbFixPs(tail(ps), (al_truthy(ok) ? mapPut(m, pnm, true) : m));
  }
}

// local
function xaAirR5aiEbScanIv(iv: readonly unknown[], i: bigint, n: bigint, b: bigint, fpM: unknown, fn: unknown, blks: readonly unknown[], b0M: unknown, subM: unknown, dropM: unknown, needM: unknown): unknown {
  if ((i >= n)) {
    return [b0M, subM, dropM, needM];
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
      fpM.has(xaAirVOpArg1(head(as))))) {
      const pnm = xaAirVOpArg1(head(as));
      const b0d = (b0M.get(pnm) ?? null);
      if (((b === 0n) && (b0d === null))) {
        return xaAirR5aiEbScanIv(iv, al_wrap((i + 1n)), n, b, fpM, fn, blks, mapPut(b0M, pnm, d), subM, dropM, needM);
      } else if (((!(b0d === null)) && al_truthy(xaAirR2uFactsCleanP(fn, blks, mapPut(new Map(), d, true))))) {
        return xaAirR5aiEbScanIv(iv, al_wrap((i + 1n)), n, b, fpM, fn, blks, b0M, mapPut(subM, d, [sym("var"), b0d]), mapPut(dropM, d, true), needM);
      } else if (((b0d === null) &&
        (b > 0n) &&
        al_truthy(xaAirR2uFactsCleanP(fn, blks, mapPut(new Map(), d, true))))) {
        return xaAirR5aiEbScanIv(iv, al_wrap((i + 1n)), n, b, fpM, fn, blks, b0M, subM, dropM, mapPut(needM, pnm, cons(d, (needM.get(pnm) ?? null))));
      } else {
        return xaAirR5aiEbScanIv(iv, al_wrap((i + 1n)), n, b, fpM, fn, blks, b0M, subM, dropM, needM);
      }
    } else {
      return xaAirR5aiEbScanIv(iv, al_wrap((i + 1n)), n, b, fpM, fn, blks, b0M, subM, dropM, needM);
    }
  }
}

// local
function xaAirR5aiEbScanBlks(blks: readonly unknown[], b: bigint, nb: bigint, fpM: unknown, fn: unknown, b0M: unknown, subM: unknown, dropM: unknown, needM: unknown): unknown {
  if ((b >= nb)) {
    return [subM, dropM, needM];
  } else {
    const iv = xaAirBlkInsts(al_vec_ref(blks, b));
    const r = xaAirR5aiEbScanIv(iv, 0n, al_len(iv), b, fpM, fn, blks, b0M, subM, dropM, needM);
    return xaAirR5aiEbScanBlks(blks, al_wrap((b + 1n)), nb, fpM, fn, nth(0n, r), nth(1n, r), nth(2n, r), nth(3n, r));
  }
}

// local
function xaAirR5aiEbBindDs(ds: unknown, nv: unknown, subM: unknown, dropM: unknown): unknown {
  if ((ds === null)) {
    return cons(subM, dropM);
  } else {
    return xaAirR5aiEbBindDs(tail(ds), nv, mapPut(subM, head(ds), [sym("var"), nv]), mapPut(dropM, head(ds), true));
  }
}

// local
function xaAirR5aiEbAddNeed(ks: unknown, needM: unknown, vt: unknown, tk: unknown, subM: unknown, dropM: unknown, hIs: unknown): unknown {
  if ((ks === null)) {
    return [subM, dropM, reverse(hIs)];
  } else {
    const pnm = head(ks);
    const ds = (needM.get(pnm) ?? null);
    if (((ds === null) || (tail(ds) === null))) {
      return xaAirR5aiEbAddNeed(tail(ks), needM, vt, tk, subM, dropM, hIs);
    } else {
      const nv = xaAirOptLoopFreshBlk("_r6ev_", "", 0n, vt, tk);
      const ni = xaAirMkInst([[nv, "i64"]], "l.val.bits", [[sym("var"), pnm]], null, null, null);
      const r = xaAirR5aiEbBindDs(ds, nv, subM, dropM);
      return xaAirR5aiEbAddNeed(tail(ks), needM, vt, mapPut(tk, nv, true), head(r), tail(r), cons(ni, hIs));
    }
  }
}

// local
function xaAirR5aiHoistEbFn(fn: unknown): unknown {
  const blks = xaAirFnBlocks(fn);
  const nb = al_len(blks);
  if (((nb < 2n) || (!(al_truthy(xaAirR4NoRegP(blks, 0n, nb)))))) {
    return fn;
  } else {
    const b0 = al_vec_ref(blks, 0n);
    const b0nm = al_str(xaAirBlkName(b0));
    const pc = xaAirOptLDpPredCounts(blks, 0n, nb, xaAirFnBlkidx(fn), new Map());
    const fpM = (
      ((() => {
        const c = (pc.get(0n) ?? null);
        if ((c === null)) {
          return 0n;
        } else {
          return c;
        }
      })() > 2n)
        ? new Map()
        : xaAirR5aiEbFixPs(xaAirBlkParams(b0), new Map())
    );
    if ((al_len(fpM) === 0n)) {
      return fn;
    } else {
      const sc = xaAirR5aiEbScanBlks(blks, 0n, nb, fpM, fn, new Map(), new Map(), new Map(), new Map());
      const ad = xaAirR5aiEbAddNeed(mapKeys(nth(2n, sc)), nth(2n, sc), xaAirFnValtbl(fn), new Map(), nth(0n, sc), nth(1n, sc), null);
      const subM = nth(0n, ad);
      const dropM = nth(1n, ad);
      const hIs = nth(2n, ad);
      if ((al_len(dropM) === 0n)) {
        return fn;
      } else {
        const b1 = xaAirR6vlRwBlks(blks, 0n, nb, subM, dropM, null);
        const nb0 = al_vec_ref(b1, 0n);
        const iv0 = xaAirBlkInsts(nb0);
        const pe = xaAirR5uaPrefixEnd(iv0, 0n, al_len(iv0));
        const niv0 = (
          (hIs === null)
            ? iv0
            : xaAirListToVec(
              xaAppendFast(
                reverse(xaAirOptGvnPrefix(iv0, 0n, pe, null)),
                xaAppendFast(hIs, reverse(xaAirOptGvnPrefix(iv0, pe, al_len(iv0), null)))
              )
            )
        );
        const b2 = (
          (hIs === null)
            ? b1
            : xaAirR2ApplyEdits(
              b1,
              0n,
              nb,
              mapPut(new Map(), 0n, xaAirMkBlk(0n, b0nm, xaAirBlkParams(nb0), niv0, xaAirBlkTerm(nb0), xaAirBlkAttrs(nb0))),
              null
            )
        );
        return xaAirOptRebuildFn(fn, b2);
      }
    }
  }
}

export function xaAirOptR5UnboxAffineIvFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    return xaAirR5aiRounds(xaAirR5aiHoistEbFn(xaAirR5aiInvRounds(fn, 6n)), 2n);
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

// local
function xaAirR6vlFixedVecP(fs: unknown): unknown {
  if ((fs === null)) {
    return null;
  } else if ((pairp(head(fs)) &&
    al_equal(al_str(head(head(fs))), "kind") &&
    pairp(tail(head(fs))) &&
    al_truthy((() => {
      const k = al_str(nth(1n, head(fs)));
      return (
        al_equal(k, "i64-vec") ||
        (al_equal(k, "i32-vec") || (al_equal(k, "f64-vec") || al_equal(k, "f32-vec")))
      );
    })()))) {
    return true;
  } else {
    return xaAirR6vlFixedVecP(tail(fs));
  }
}

// local
function xaAirR6vlLenK(fs: unknown): unknown {
  const lf = xaAirR3lpLenFact(fs);
  if ((pairp(lf) &&
    pairp(tail(lf)) &&
    al_truthy(xaAirS3FixnumP(head(tail(lf)))) &&
    (head(tail(lf)) >= 0n))) {
    return head(tail(lf));
  } else {
    return null;
  }
}

// local
function xaAirR6vlScanIv(iv: readonly unknown[], i: bigint, n: bigint, b: bigint, vt: unknown, fn: unknown, blks: readonly unknown[], nb: bigint, idom: unknown, lenM: unknown, subM: unknown, dropM: unknown): unknown {
  if ((i >= n)) {
    return [lenM, subM, dropM];
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const d = xaAirR4OneDst(ins);
    if (((!(d === null)) &&
      (xaAirInstFacts(ins) === null) &&
      (xaAirInstAttrs(ins) === null) &&
      al_equal(op, "l.load") &&
      (xaListLen(as) === 3n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i64") &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(2n, as)), 3n))) {
      const v = xaAirVOpArg1(nth(1n, as));
      const fs = xaAirVValFacts(v, vt);
      const lk = (al_truthy(xaAirDpPackedVecKindP(fs)) ? xaAirR6vlLenK(fs) : null);
      const prev = (al_truthy(xaAirR6vlFixedVecP(fs)) ? (lenM.get(v) ?? null) : null);
      if (((!(lk === null)) && al_truthy(xaAirR2uFactsCleanP(fn, blks, mapPut(new Map(), d, true))))) {
        return xaAirR6vlScanIv(iv, al_wrap((i + 1n)), n, b, vt, fn, blks, nb, idom, lenM, mapPut(subM, d, [sym("imm-i"), lk]), mapPut(dropM, d, true));
      } else if (((!(prev === null)) &&
        al_truthy(xaAirR1DomP(head(prev), b, idom, nb)) &&
        al_truthy(xaAirR2uFactsCleanP(fn, blks, mapPut(new Map(), d, true))))) {
        return xaAirR6vlScanIv(iv, al_wrap((i + 1n)), n, b, vt, fn, blks, nb, idom, lenM, mapPut(subM, d, [sym("var"), tail(prev)]), mapPut(dropM, d, true));
      } else if (((prev === null) && al_truthy(xaAirR6vlFixedVecP(fs)))) {
        return xaAirR6vlScanIv(iv, al_wrap((i + 1n)), n, b, vt, fn, blks, nb, idom, mapPut(lenM, v, cons(b, d)), subM, dropM);
      } else {
        return xaAirR6vlScanIv(iv, al_wrap((i + 1n)), n, b, vt, fn, blks, nb, idom, lenM, subM, dropM);
      }
    } else {
      return xaAirR6vlScanIv(iv, al_wrap((i + 1n)), n, b, vt, fn, blks, nb, idom, lenM, subM, dropM);
    }
  }
}

// local
function xaAirR6vlScanRpo(rpo: unknown, blks: readonly unknown[], nb: bigint, vt: unknown, fn: unknown, idom: unknown, lenM: unknown, subM: unknown, dropM: unknown): unknown {
  if ((rpo === null)) {
    return cons(subM, dropM);
  } else {
    const b = head(rpo);
    const iv = xaAirBlkInsts(al_vec_ref(blks, b));
    const r = xaAirR6vlScanIv(iv, 0n, al_len(iv), b, vt, fn, blks, nb, idom, lenM, subM, dropM);
    return xaAirR6vlScanRpo(tail(rpo), blks, nb, vt, fn, idom, nth(0n, r), nth(1n, r), nth(2n, r));
  }
}

// local
function xaAirR6vlSubOp(o: unknown, subM: unknown): unknown {
  const tg = xaAirVOpTag(o);
  if ((al_eq(tg, sym("var")) && subM.has(xaAirVOpArg1(o)))) {
    return (subM.get(xaAirVOpArg1(o)) ?? null);
  } else if (al_eq(tg, sym("blk-ref"))) {
    return [sym("blk-ref"), xaAirVOpArg1(o), xaAirR6vlSubOps(xaAirVOpArg2(o), subM, null)];
  } else if (al_eq(tg, sym("sw-arm"))) {
    const a2 = xaAirVOpArg2(o);
    return [
      sym("sw-arm"),
      xaAirVOpArg1(o),
      (
        al_eq(xaAirVOpTag(a2), sym("blk-ref"))
          ? [sym("blk-ref"), xaAirVOpArg1(a2), xaAirR6vlSubOps(xaAirVOpArg2(a2), subM, null)]
          : a2
      )
    ];
  } else {
    return o;
  }
}

// local
function xaAirR6vlSubOps(ops: unknown, subM: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return reverse(acc);
  } else {
    return xaAirR6vlSubOps(tail(ops), subM, cons(xaAirR6vlSubOp(head(ops), subM), acc));
  }
}

// local
function xaAirR6vlFoldIns(ins: unknown): unknown {
  const op = al_str(xaAirInstOp(ins));
  const as = xaAirInstArgs(ins);
  const ds = xaAirInstDsts(ins);
  const d = xaAirR4OneDst(ins);
  if (((d === null) ||
    (!(xaAirInstFacts(ins) === null)) ||
    (!(xaListLen(as) === 2n)) ||
    (!(al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-i")))) ||
    (!(al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")))) ||
    (!(al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(0n, as)))))) ||
    (!(al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))))))) {
    return ins;
  } else if ((al_equal(op, "l.ult") &&
    (xaAirVOpArg1(nth(0n, as)) >= 0n) &&
    (xaAirVOpArg1(nth(1n, as)) >= 0n))) {
    const ok = al_bool((xaAirVOpArg1(nth(0n, as)) < xaAirVOpArg1(nth(1n, as))));
    return xaAirMkInst(
      ds,
      "l.eq",
      [[sym("imm-i"), (al_truthy(ok) ? 0n : 1n)], [sym("imm-i"), 0n]],
      null,
      xaAirInstSrc(ins),
      xaAirInstAttrs(ins)
    );
  } else if ((al_equal(op, "l.uge") &&
    (xaAirVOpArg1(nth(0n, as)) >= 0n) &&
    (xaAirVOpArg1(nth(1n, as)) >= 0n))) {
    const ok = al_bool((xaAirVOpArg1(nth(0n, as)) >= xaAirVOpArg1(nth(1n, as))));
    return xaAirMkInst(
      ds,
      "l.eq",
      [[sym("imm-i"), (al_truthy(ok) ? 0n : 1n)], [sym("imm-i"), 0n]],
      null,
      xaAirInstSrc(ins),
      xaAirInstAttrs(ins)
    );
  } else {
    return ins;
  }
}

// local
function xaAirR6vlRwIv(iv: readonly unknown[], i: bigint, n: bigint, subM: unknown, dropM: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const ins = al_vec_ref(iv, i);
    const d = xaAirR4OneDst(ins);
    if (((!(d === null)) && dropM.has(d))) {
      return xaAirR6vlRwIv(iv, al_wrap((i + 1n)), n, subM, dropM, acc);
    } else {
      const ni = xaAirR6vlFoldIns(xaAirMkInst(
        xaAirInstDsts(ins),
        xaAirInstOp(ins),
        xaAirR6vlSubOps(xaAirInstArgs(ins), subM, null),
        xaAirInstFacts(ins),
        xaAirInstSrc(ins),
        xaAirInstAttrs(ins)
      ));
      return xaAirR6vlRwIv(iv, al_wrap((i + 1n)), n, subM, dropM, cons(ni, acc));
    }
  }
}

// local
function xaAirR6vlRwBlks(blks: readonly unknown[], b: bigint, nb: bigint, subM: unknown, dropM: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blks, b);
    const iv = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const niv = xaAirR6vlRwIv(iv, 0n, al_len(iv), subM, dropM, null);
    const ntm = (
      (tm === null)
        ? null
        : xaAirMkTerm(
          xaAirTermOp(tm),
          xaAirR6vlSubOps(xaAirTermArgs(tm), subM, null),
          xaAirTermSrc(tm),
          xaAirTermAttrs(tm)
        )
    );
    return xaAirR6vlRwBlks(blks, al_wrap((b + 1n)), nb, subM, dropM, cons(xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), niv, ntm, xaAirBlkAttrs(blk)), acc));
  }
}

export function xaAirOptR6VecLenOptFnEx(fn: unknown, lpM: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    if (((nb < 1n) ||
      (!(al_truthy(xaAirR5HasLenloadP(blks, 0n, nb)))) ||
      (!(al_truthy(xaAirR4NoRegP(blks, 0n, nb)))) ||
      (!(al_truthy(xaAirR3lpFnHdrSafeP(fn, blks, nb, lpM)))))) {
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
        const r = xaAirR6vlScanRpo(rpo, blks, nb, vt, fn, idom, new Map(), new Map(), new Map());
        if ((al_len(tail(r)) === 0n)) {
          return fn;
        } else {
          return xaAirR2jLoop(
            xaAirOptLFnCore(xaAirOptRebuildFn(fn, xaAirR6vlRwBlks(blks, 0n, nb, head(r), tail(r), null))),
            16n
          );
        }
      }
    }
  }
}

export function xaAirOptR6VecLenOptFn(fn: unknown): unknown {
  return xaAirOptR6VecLenOptFnEx(fn, new Map());
}

// local
function xaAirR6usScanIv(iv: readonly unknown[], i: bigint, n: bigint, vt: unknown, s32M: unknown, sh3M: unknown, sh6M: unknown, add6M: unknown, sub3M: unknown, sub3kM: unknown): unknown {
  if ((i >= n)) {
    return [s32M, sh3M, sh6M, add6M, sub3M, sub3kM];
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const d = xaAirR4OneDst(ins);
    if ((d === null)) {
      return xaAirR6usScanIv(iv, al_wrap((i + 1n)), n, vt, s32M, sh3M, sh6M, add6M, sub3M, sub3kM);
    } else if (((al_equal(op, "l.sext") || al_equal(op, "l.zext")) &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i64") &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_equal(al_str(xaAirVOpType(nth(1n, as), vt)), "i32"))) {
      return xaAirR6usScanIv(iv, al_wrap((i + 1n)), n, vt, mapPut(s32M, d, true), sh3M, sh6M, add6M, sub3M, sub3kM);
    } else if ((al_equal(op, "l.shl") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      s32M.has(xaAirVOpArg1(nth(0n, as))) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")))) {
      const x = xaAirVOpArg1(nth(0n, as));
      const k = xaAirVOpArg1(nth(1n, as));
      if (al_equal(k, 3n)) {
        return xaAirR6usScanIv(iv, al_wrap((i + 1n)), n, vt, s32M, mapPut(sh3M, d, x), sh6M, add6M, sub3M, sub3kM);
      } else if (al_equal(k, 6n)) {
        return xaAirR6usScanIv(iv, al_wrap((i + 1n)), n, vt, s32M, sh3M, mapPut(sh6M, d, x), add6M, sub3M, sub3kM);
      } else {
        return xaAirR6usScanIv(iv, al_wrap((i + 1n)), n, vt, s32M, sh3M, sh6M, add6M, sub3M, sub3kM);
      }
    } else if (((al_equal(op, "l.add") || al_equal(op, "l.sub")) && (xaListLen(as) === 2n))) {
      const a0 = nth(0n, as);
      const a1 = nth(1n, as);
      if ((al_equal(op, "l.add") &&
        al_eq(xaAirVOpTag(a0), sym("var")) &&
        sh6M.has(xaAirVOpArg1(a0)) &&
        al_eq(xaAirVOpTag(a1), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(a1))) &&
        (xaAirVOpArg1(a1) >= -8388608n) &&
        (xaAirVOpArg1(a1) <= 8388608n) &&
        ((xaAirVOpArg1(a1) & 7n) === 0n))) {
        return xaAirR6usScanIv(iv, al_wrap((i + 1n)), n, vt, s32M, sh3M, sh6M, mapPut(add6M, d, cons((sh6M.get(xaAirVOpArg1(a0)) ?? null), al_div(xaAirVOpArg1(a1), 8n))), sub3M, sub3kM);
      } else if ((al_equal(op, "l.add") &&
        al_eq(xaAirVOpTag(a1), sym("var")) &&
        sh6M.has(xaAirVOpArg1(a1)) &&
        al_eq(xaAirVOpTag(a0), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(a0))) &&
        (xaAirVOpArg1(a0) >= -8388608n) &&
        (xaAirVOpArg1(a0) <= 8388608n) &&
        ((xaAirVOpArg1(a0) & 7n) === 0n))) {
        return xaAirR6usScanIv(iv, al_wrap((i + 1n)), n, vt, s32M, sh3M, sh6M, mapPut(add6M, d, cons((sh6M.get(xaAirVOpArg1(a1)) ?? null), al_div(xaAirVOpArg1(a0), 8n))), sub3M, sub3kM);
      } else if ((al_eq(xaAirVOpTag(a0), sym("var")) &&
        sh3M.has(xaAirVOpArg1(a0)) &&
        al_eq(xaAirVOpTag(a1), sym("var")) &&
        sh3M.has(xaAirVOpArg1(a1)))) {
        return xaAirR6usScanIv(iv, al_wrap((i + 1n)), n, vt, s32M, sh3M, sh6M, add6M, mapPut(sub3M, d, [op, (sh3M.get(xaAirVOpArg1(a0)) ?? null), (sh3M.get(xaAirVOpArg1(a1)) ?? null)]), sub3kM);
      } else if ((al_eq(xaAirVOpTag(a0), sym("var")) &&
        sh3M.has(xaAirVOpArg1(a0)) &&
        al_eq(xaAirVOpTag(a1), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(a1))) &&
        (xaAirVOpArg1(a1) >= -8388608n) &&
        (xaAirVOpArg1(a1) <= 8388608n) &&
        ((xaAirVOpArg1(a1) & 7n) === 0n))) {
        const k = al_div(xaAirVOpArg1(a1), 8n);
        return xaAirR6usScanIv(iv, al_wrap((i + 1n)), n, vt, s32M, sh3M, sh6M, add6M, sub3M, mapPut(sub3kM, d, cons((sh3M.get(xaAirVOpArg1(a0)) ?? null), (al_equal(op, "l.sub") ? k : al_wrap((0n - k))))));
      } else if ((al_equal(op, "l.add") &&
        al_eq(xaAirVOpTag(a1), sym("var")) &&
        sh3M.has(xaAirVOpArg1(a1)) &&
        al_eq(xaAirVOpTag(a0), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(a0))) &&
        (xaAirVOpArg1(a0) >= -8388608n) &&
        (xaAirVOpArg1(a0) <= 8388608n) &&
        ((xaAirVOpArg1(a0) & 7n) === 0n))) {
        return xaAirR6usScanIv(iv, al_wrap((i + 1n)), n, vt, s32M, sh3M, sh6M, add6M, sub3M, mapPut(sub3kM, d, cons((sh3M.get(xaAirVOpArg1(a1)) ?? null), al_wrap((0n - al_div(xaAirVOpArg1(a0), 8n))))));
      } else {
        return xaAirR6usScanIv(iv, al_wrap((i + 1n)), n, vt, s32M, sh3M, sh6M, add6M, sub3M, sub3kM);
      }
    } else {
      return xaAirR6usScanIv(iv, al_wrap((i + 1n)), n, vt, s32M, sh3M, sh6M, add6M, sub3M, sub3kM);
    }
  }
}

// local
function xaAirR6usScanRpo(rpo: unknown, blks: readonly unknown[], vt: unknown, s32M: unknown, sh3M: unknown, sh6M: unknown, add6M: unknown, sub3M: unknown, sub3kM: unknown): unknown {
  if ((rpo === null)) {
    return [add6M, sub3M, sub3kM];
  } else {
    const iv = xaAirBlkInsts(al_vec_ref(blks, head(rpo)));
    const r = xaAirR6usScanIv(iv, 0n, al_len(iv), vt, s32M, sh3M, sh6M, add6M, sub3M, sub3kM);
    return xaAirR6usScanRpo(tail(rpo), blks, vt, nth(0n, r), nth(1n, r), nth(2n, r), nth(3n, r), nth(4n, r), nth(5n, r));
  }
}

// local
function xaAirR6usRwIv(iv: readonly unknown[], i: bigint, n: bigint, b: bigint, nb: bigint, idom: unknown, dbM: unknown, vt: unknown, add6M: unknown, sub3M: unknown, sub3kM: unknown, tk: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [(al_truthy(chg) ? xaAirListToVec(reverse(acc)) : iv), tk, chg];
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const d = xaAirR4OneDst(ins);
    if (((d === null) || (!(xaAirInstFacts(ins) === null)) || (!(xaListLen(as) === 2n)))) {
      return xaAirR6usRwIv(iv, al_wrap((i + 1n)), n, b, nb, idom, dbM, vt, add6M, sub3M, sub3kM, tk, cons(ins, acc), chg);
    } else if ((al_equal(op, "l.sar") &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), 3n) &&
      add6M.has(xaAirVOpArg1(nth(0n, as))) &&
      al_truthy((() => {
        const pr = (add6M.get(xaAirVOpArg1(nth(0n, as))) ?? null);
        const xdb = (dbM.get(head(pr)) ?? null);
        return ((!(xdb === null)) ? xaAirR1DomP(xdb, b, idom, nb) : null);
      })()))) {
      const pr = (add6M.get(xaAirVOpArg1(nth(0n, as))) ?? null);
      const snm = xaAirOptLoopFreshBlk("_r6s3_", "", 0n, vt, tk);
      const si = xaAirMkInst([[snm, "i64"]], "l.shl", [[sym("var"), head(pr)], [sym("imm-i"), 3n]], null, null, null);
      const ai = xaAirMkInst(
        xaAirInstDsts(ins),
        "l.add",
        [[sym("var"), snm], [sym("imm-i"), tail(pr)]],
        null,
        xaAirInstSrc(ins),
        xaAirInstAttrs(ins)
      );
      return xaAirR6usRwIv(iv, al_wrap((i + 1n)), n, b, nb, idom, dbM, vt, add6M, sub3M, sub3kM, mapPut(tk, snm, true), cons(ai, cons(si, acc)), true);
    } else if ((al_equal(op, "l.sar") &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), 3n) &&
      sub3M.has(xaAirVOpArg1(nth(0n, as))) &&
      al_truthy((() => {
        const tr = (sub3M.get(xaAirVOpArg1(nth(0n, as))) ?? null);
        const da = (dbM.get(nth(1n, tr)) ?? null);
        const db = (dbM.get(nth(2n, tr)) ?? null);
        return (
          (!(da === null))
            ? (
              (!(db === null))
                ? (al_truthy(xaAirR1DomP(da, b, idom, nb)) ? xaAirR1DomP(db, b, idom, nb) : null)
                : null
            )
            : null
        );
      })()))) {
      const tr = (sub3M.get(xaAirVOpArg1(nth(0n, as))) ?? null);
      const ni = xaAirMkInst(
        xaAirInstDsts(ins),
        nth(0n, tr),
        [[sym("var"), nth(1n, tr)], [sym("var"), nth(2n, tr)]],
        null,
        xaAirInstSrc(ins),
        xaAirInstAttrs(ins)
      );
      return xaAirR6usRwIv(iv, al_wrap((i + 1n)), n, b, nb, idom, dbM, vt, add6M, sub3M, sub3kM, tk, cons(ni, acc), true);
    } else if (((al_equal(op, "l.eq") || al_equal(op, "l.ne")) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), 0n) &&
      sub3kM.has(xaAirVOpArg1(nth(0n, as))) &&
      al_truthy((() => {
        const pr = (sub3kM.get(xaAirVOpArg1(nth(0n, as))) ?? null);
        const xdb = (dbM.get(head(pr)) ?? null);
        return ((!(xdb === null)) ? xaAirR1DomP(xdb, b, idom, nb) : null);
      })()))) {
      const pr = (sub3kM.get(xaAirVOpArg1(nth(0n, as))) ?? null);
      const ni = xaAirMkInst(
        xaAirInstDsts(ins),
        op,
        [[sym("var"), head(pr)], [sym("imm-i"), tail(pr)]],
        null,
        xaAirInstSrc(ins),
        xaAirInstAttrs(ins)
      );
      return xaAirR6usRwIv(iv, al_wrap((i + 1n)), n, b, nb, idom, dbM, vt, add6M, sub3M, sub3kM, tk, cons(ni, acc), true);
    } else {
      return xaAirR6usRwIv(iv, al_wrap((i + 1n)), n, b, nb, idom, dbM, vt, add6M, sub3M, sub3kM, tk, cons(ins, acc), chg);
    }
  }
}

// local
function xaAirR6usRwBlks(blks: readonly unknown[], b: bigint, nb: bigint, idom: unknown, dbM: unknown, vt: unknown, add6M: unknown, sub3M: unknown, sub3kM: unknown, tk: unknown, acc: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return cons((al_truthy(chg) ? xaAirListToVec(reverse(acc)) : blks), chg);
  } else {
    const blk = al_vec_ref(blks, b);
    const iv = xaAirBlkInsts(blk);
    const r = xaAirR6usRwIv(iv, 0n, al_len(iv), b, nb, idom, dbM, vt, add6M, sub3M, sub3kM, tk, null, null);
    const nb1 = (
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
    return xaAirR6usRwBlks(blks, al_wrap((b + 1n)), nb, idom, dbM, vt, add6M, sub3M, sub3kM, nth(1n, r), cons(nb1, acc), (al_truthy(chg) ? chg : nth(2n, r)));
  }
}

export function xaAirOptR6UntagShlFn(fn: unknown): unknown {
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
        const dbM = xaAirR5caDefBlks(blks, 0n, nb, new Map());
        const sc = xaAirR6usScanRpo(rpo, blks, vt, new Map(), new Map(), new Map(), new Map(), new Map(), new Map());
        const r = xaAirR6usRwBlks(blks, 0n, nb, idom, dbM, vt, nth(0n, sc), nth(1n, sc), nth(2n, sc), new Map(), null, null);
        if ((!al_truthy(tail(r)))) {
          return fn;
        } else {
          return xaAirOptLFnCore(xaAirOptRebuildFn(fn, head(r)));
        }
      }
    }
  }
}

export function xaAirOptR5PostFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    const fn0 = xaAirR5aiInvRounds(xaAirOptLCfgDce(fn), 6n);
    const blks = xaAirFnBlocks(fn0);
    const nb = al_len(blks);
    const fl = xaAirR5ScanFlags(blks, 0n, nb, 0n);
    const f0 = ((!((fl & 2n) === 0n)) ? xaAirOptR6VecLenOptFn(fn0) : fn0);
    const f1 = (((!(al_eq(f0, fn0))) || (!((fl & 4n) === 0n))) ? xaAirOptR5UntagAffineFn(f0) : f0);
    const f1b = (
      al_eq(f1, f0)
        ? f1
        : xaAirOptLCfgDce(xaAirOptR3WinGuardFn(xaAirOptR4I32Sar3Fn(xaAirR2jLoop(f1, 16n))))
    );
    const f1c = (((!(al_eq(f1b, fn0))) || (!((fl & 8n) === 0n))) ? xaAirOptR6UntagShlFn(f1b) : f1b);
    const f2 = (
      ((!(al_eq(f1c, fn0))) || (!((fl & 16n) === 0n)))
        ? xaAirOptLCfgDce(xaAirOptR5StrideBceFn(f1c))
        : f1c
    );
    const f3 = (((!(al_eq(f2, fn0))) || (!((fl & 1n) === 0n))) ? xaAirOptR5UnboxBitsLhFn(f2) : f2);
    const f4 = xaAirOptR5UnboxAffineIvFn(f3);
    const f4b = (
      (al_eq(f4, f3) && al_eq(f3, f2))
        ? f4
        : (() => {
          const u = xaAirOptR5UntagAffineFn(f4);
          if (al_eq(u, f4)) {
            return f4;
          } else {
            return xaAirOptLCfgDce(xaAirOptR3WinGuardFn(xaAirOptR4I32Sar3Fn(xaAirR2jLoop(u, 16n))));
          }
        })()
    );
    const f5 = (((!(al_eq(f4b, fn0))) || (!((fl & 32n) === 0n))) ? xaAirOptR5I32RangeFuseFn(f4b) : f4b);
    const f6 = (((!(al_eq(f5, fn0))) || (!((fl & 64n) === 0n))) ? xaAirOptR5CastAddrFn(f5) : f5);
    const f7 = (((!(al_eq(f6, fn0))) || (!((fl & 128n) === 0n))) ? xaAirOptR5SinkColdUseFn(f6) : f6);
    const f8 = xaAirOptR7FuseBitmaskOrFn(f7);
    const f9 = xaAirOptR6PostFn(f8);
    return f9;
  }
}

/**
 * R6-4M: Post-inline module-wide fixed-typed-vector `(kind K)` & `(len-is N)` return-0 propagation!
 * Propagates `(kind i32-vec/i64-vec/f64-vec/f32-vec)` + `(len-is N)` across direct calls to proven
 * header-safe `ret0` module-local functions (`lp-m` from `xa-air-r3lp-collect`) AND across join-block phis
 * (fixing tailcall-inlined call dsts like `_tc_r44` and join phis like `mr_82` that lost `(kind i32-vec)` + `(len-is 128)`!),
 * then re-runs `vec-len-opt` + `stride-bce` on any updated function!
 */
export function xaAirR6mKindFact(fs: unknown): unknown {
  if ((fs === null)) {
    return null;
  } else if ((pairp(head(fs)) &&
    al_equal(al_str(head(head(fs))), "kind") &&
    pairp(tail(head(fs))) &&
    al_truthy((() => {
      const k = al_str(nth(1n, head(fs)));
      return (
        al_equal(k, "i64-vec") ||
        (al_equal(k, "i32-vec") || (al_equal(k, "f64-vec") || al_equal(k, "f32-vec")))
      );
    })()))) {
    return head(fs);
  } else {
    return xaAirR6mKindFact(tail(fs));
  }
}

// local
function xaAirR6mInitPs(ps: unknown, km: unknown): unknown {
  if ((ps === null)) {
    return km;
  } else {
    const p = head(ps);
    const kf = xaAirR6mKindFact(xaAirVParamFacts(p));
    return xaAirR6mInitPs(tail(ps), ((kf === null) ? km : mapPut(km, xaAirVParamName(p), kf)));
  }
}

// local
function xaAirR6mInitIs(iv: readonly unknown[], i: bigint, n: bigint, km: unknown): unknown {
  if ((i >= n)) {
    return km;
  } else {
    const ins = al_vec_ref(iv, i);
    const ds = xaAirInstDsts(ins);
    const kf = xaAirR6mKindFact(xaAirInstFacts(ins));
    return xaAirR6mInitIs(iv, al_wrap((i + 1n)), n, (
      (pairp(ds) && (tail(ds) === null) && (!(kf === null)))
        ? mapPut(km, xaAirVParamName(head(ds)), kf)
        : km
    ));
  }
}

// local
function xaAirR6mInitBlks(blks: readonly unknown[], b: bigint, nb: bigint, km: unknown): unknown {
  if ((b >= nb)) {
    return km;
  } else {
    const blk = al_vec_ref(blks, b);
    const k1 = xaAirR6mInitPs(xaAirBlkParams(blk), km);
    return xaAirR6mInitBlks(blks, al_wrap((b + 1n)), nb, xaAirR6mInitIs(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), k1));
  }
}

// local
function xaAirR6mRwPs(ps: unknown, km: unknown, acc: unknown, chg: unknown): unknown {
  if ((ps === null)) {
    return cons(reverse(acc), chg);
  } else {
    const p = head(ps);
    const pn = xaAirVParamName(p);
    const kf = (km.get(pn) ?? null);
    if (((kf === null) || (!(xaAirR6mKindFact(xaAirVParamFacts(p)) === null)))) {
      return xaAirR6mRwPs(tail(ps), km, cons(p, acc), chg);
    } else {
      return xaAirR6mRwPs(tail(ps), km, cons([pn, xaAirVParamType(p), cons(kf, xaAirVParamFacts(p))], acc), true);
    }
  }
}

// local
function xaAirR6mRwIs(iv: readonly unknown[], i: bigint, n: bigint, km: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return cons((al_truthy(chg) ? xaAirListToVec(reverse(acc)) : iv), chg);
  } else {
    const ins = al_vec_ref(iv, i);
    const ds = xaAirInstDsts(ins);
    const dnm = (
      (pairp(ds) && (tail(ds) === null) && (xaAirR6mKindFact(xaAirInstFacts(ins)) === null))
        ? xaAirVParamName(head(ds))
        : null
    );
    const kf = ((dnm === null) ? null : (km.get(dnm) ?? null));
    if ((kf === null)) {
      return xaAirR6mRwIs(iv, al_wrap((i + 1n)), n, km, cons(ins, acc), chg);
    } else {
      return xaAirR6mRwIs(iv, al_wrap((i + 1n)), n, km, cons(
        xaAirMkInst(
          ds,
          xaAirInstOp(ins),
          xaAirInstArgs(ins),
          cons(kf, xaAirInstFacts(ins)),
          xaAirInstSrc(ins),
          xaAirInstAttrs(ins)
        ),
        acc
      ), true);
    }
  }
}

// local
function xaAirR6mRwBlks(blks: readonly unknown[], b: bigint, nb: bigint, km: unknown, acc: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return cons((al_truthy(chg) ? xaAirListToVec(reverse(acc)) : blks), chg);
  } else {
    const blk = al_vec_ref(blks, b);
    const rp = (
      (b === 0n)
        ? cons(xaAirBlkParams(blk), null)
        : xaAirR6mRwPs(xaAirBlkParams(blk), km, null, null)
    );
    const ri = xaAirR6mRwIs(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), km, null, null);
    const c1 = al_or(tail(rp), () => tail(ri));
    const nbk = (
      al_truthy(c1)
        ? xaAirMkBlk(
          b,
          xaAirBlkName(blk),
          (al_truthy(tail(rp)) ? head(rp) : xaAirBlkParams(blk)),
          head(ri),
          xaAirBlkTerm(blk),
          xaAirBlkAttrs(blk)
        )
        : blk
    );
    return xaAirR6mRwBlks(blks, al_wrap((b + 1n)), nb, km, cons(nbk, acc), (al_truthy(chg) ? chg : c1));
  }
}

// local
function xaAirR6mSyncFn(fn: unknown, nblks: readonly unknown[]): unknown {
  const ps0 = xaAirBlkParams(al_vec_ref(nblks, 0n));
  const fn1 = xaAirMkFn(
    xaAirFnName(fn),
    ps0,
    xaAirFnRets(fn),
    xaAirFnEffects(fn),
    xaAirFnCaps(fn),
    nblks,
    xaAirFnValtbl(fn),
    xaAirFnValord(fn),
    xaAirFnBlkidx(fn),
    xaAirFnAttrs(fn)
  );
  return xaAirOptRebuildFn(fn1, nblks);
}

// local
function xaAirR6mPropKindFn(fn: unknown, lpM: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    const k0 = xaAirR6mInitBlks(blks, 0n, nb, new Map());
    if ((al_len(k0) === 0n)) {
      return fn;
    } else {
      const pm = xaAirR3lpScanBlks(blks, 0n, nb, xaAirFnBlkidx(fn), new Map());
      const k1 = xaAirR3lpFix(blks, nb, lpM, pm, mapKeys(pm), k0, 8n);
      const r = xaAirR6mRwBlks(blks, 0n, nb, k1, null, null);
      if (al_truthy(tail(r))) {
        return xaAirR6mSyncFn(fn, head(r));
      } else {
        return fn;
      }
    }
  }
}

// local
function xaAirR6mPropLenFn(fn: unknown, lpM: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    const fn0 = xaAirOptLCfgDce(fn);
    const blks = xaAirFnBlocks(fn0);
    const nb = al_len(blks);
    const l0 = xaAirR3lpInitBlks(blks, 0n, nb, new Map());
    if ((al_len(l0) === 0n)) {
      return fn;
    } else {
      const pm = xaAirR3lpScanBlks(blks, 0n, nb, xaAirFnBlkidx(fn0), new Map());
      const l1 = xaAirR3lpFix(blks, nb, lpM, pm, mapKeys(pm), l0, 8n);
      if ((!(al_truthy(xaAirR3lpFnHdrSafePEx(fn0, blks, nb, lpM, l1))))) {
        return fn;
      } else {
        const r = xaAirR3lpRwBlks(blks, 0n, nb, l1, null, null);
        if (al_truthy(tail(r))) {
          const sf = xaAirR6mSyncFn(fn0, head(r));
          if (al_truthy(xaAirPtwColdWrapP(sf))) {
            return sf;
          } else {
            return xaAirOptLCfgDce(xaAirOptLFnPostRo(xaAirR2jLoop(xaAirOptLFnCore(sf), 16n), null));
          }
        } else {
          return fn;
        }
      }
    }
  }
}

// local
function xaAirR6mMapOne(f0: unknown, lpM: unknown): unknown {
  const f1 = xaAirR6mPropKindFn(f0, lpM);
  const f2 = xaAirR6mPropLenFn(f1, lpM);
  if (((al_eq(f1, f0) && al_eq(f2, f1)) || al_truthy(xaAirPtwColdWrapP(f2)))) {
    return cons(f2, al_bool((!(al_eq(f2, f0)))));
  } else {
    const f3 = xaAirR2jLoop(
      xaAirOptR5CastAddrFn(xaAirOptR5StrideBceFn(xaAirOptR6VecLenOptFnEx(xaAirOptR3WinGuardFn(f2), lpM))),
      16n
    );
    return cons(f3, al_bool((!(al_eq(f3, f0)))));
  }
}

// local
function xaAirR6mParTask(t0: unknown): unknown {
  return xaAirR6mMapOne(head(t0), tail(t0));
}

// local
function xaAirR6mParMk(fns: unknown, lpM: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaAirR6mParMk(tail(fns), lpM, cons(cons(head(fns), lpM), acc));
  }
}

// local
function xaAirR6mParUnp(v: readonly unknown[], i: bigint, n: bigint, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return cons(reverse(acc), chg);
  } else {
    const p = al_vec_ref(v, i);
    return xaAirR6mParUnp(v, al_wrap((i + 1n)), n, cons(head(p), acc), (al_truthy(chg) ? chg : tail(p)));
  }
}

// local
function xaAirR6mMapFns(fns: unknown, lpM: unknown, acc: unknown, chg: unknown): unknown {
  if (((acc === null) && (xaListLen(fns) >= 8n))) {
    const rv = pmapVec(xaAirR6mParTask, xaAirR6mParMk(fns, lpM, null));
    return xaAirR6mParUnp(rv, 0n, al_len(rv), null, null);
  } else if ((fns === null)) {
    return cons(reverse(acc), chg);
  } else {
    const r = xaAirR6mMapOne(head(fns), lpM);
    return xaAirR6mMapFns(tail(fns), lpM, cons(head(r), acc), (al_truthy(chg) ? chg : tail(r)));
  }
}

/** Extract `(cons base-var c0)` from `a0 = (var v)` where `v = (l.add base-var (i c0))` (`c0 > 0`) or `(cons v 0)`! */
// local
function xaAirR6R3lpAddBaseC(v: unknown, defM: unknown): unknown {
  const di = (defM.get(v) ?? null);
  if (((di === null) ||
    (!(al_equal(al_str(xaAirInstOp(di)), "l.add"))) ||
    (!(xaListLen(xaAirInstArgs(di)) === 2n)))) {
    return cons(v, 0n);
  } else {
    const p0 = nth(0n, xaAirInstArgs(di));
    const p1 = nth(1n, xaAirInstArgs(di));
    if ((al_eq(xaAirVOpTag(p0), sym("var")) &&
      al_eq(xaAirVOpTag(p1), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(p1))) &&
      (xaAirVOpArg1(p1) > 0n) &&
      (xaAirVOpArg1(p1) <= 1048576n))) {
      return cons(xaAirVOpArg1(p0), xaAirVOpArg1(p1));
    } else if ((al_eq(xaAirVOpTag(p1), sym("var")) &&
      al_eq(xaAirVOpTag(p0), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(p0))) &&
      (xaAirVOpArg1(p0) > 0n) &&
      (xaAirVOpArg1(p0) <= 1048576n))) {
      return cons(xaAirVOpArg1(p1), xaAirVOpArg1(p0));
    } else {
      return cons(v, 0n);
    }
  }
}

/**
 * Record downward mod-8 bucket max `d:<len>:<vn>:<c1/8> -> c1` when `v = (l.add vn c1)` (`c1 >= 0`) and `vn` is
 * provably a multiple of 8 (`l.shl _ k` with `k >= 3` or `l.val.bits (fix)`): since `vn % 8 == 0`, `(u64)(vn + c1) < len`
 * proves `0 <= vn + c <= vn + c1 < len` for EVERY `0 <= c <= c1` with `floor(c/8) == floor(c1/8)`!
 */
export function xaAirR6R3lpAddMod8Hi(base: unknown, v: unknown, defM: unknown, vt: unknown, nnM: unknown): unknown {
  const bc = xaAirR6R3lpAddBaseC(v, defM);
  const vn = head(bc);
  const c1 = tail(bc);
  if ((c1 <= 0n)) {
    return nnM;
  } else {
    const si = (defM.get(vn) ?? null);
    const m8 = (
      (!(si === null))
        ? al_or(
          (
            al_equal(al_str(xaAirInstOp(si)), "l.shl")
              ? (
                (xaListLen(xaAirInstArgs(si)) === 2n)
                  ? (
                    al_eq(xaAirVOpTag(nth(1n, xaAirInstArgs(si))), sym("imm-i"))
                      ? (
                        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, xaAirInstArgs(si)))))
                          ? (
                            al_bool((xaAirVOpArg1(nth(1n, xaAirInstArgs(si))) >= 3n)) &&
                            al_bool((xaAirVOpArg1(nth(1n, xaAirInstArgs(si))) <= 6n))
                          )
                          : null
                      )
                      : null
                  )
                  : null
              )
              : null
          ),
          () => (
            al_equal(al_str(xaAirInstOp(si)), "l.val.bits")
              ? (
                (xaListLen(xaAirInstArgs(si)) === 1n)
                  ? (
                    al_eq(xaAirVOpTag(head(xaAirInstArgs(si))), sym("var"))
                      ? xaAirR5sbHasFixP(xaAirVValFacts(xaAirVOpArg1(head(xaAirInstArgs(si))), vt))
                      : null
                  )
                  : null
              )
              : null
          )
        )
        : null
    );
    if ((!al_truthy(m8))) {
      return nnM;
    } else {
      const dk = xaAirR3lpPairKey(base, ("d:" + al_str(al_len(vn)) + ":" + vn + ":" + al_str(al_div(c1, 8n))));
      const od = (nnM.get(dk) ?? null);
      if (((od === null) || (c1 > od))) {
        return mapPut(nnM, dk, c1);
      } else {
        return nnM;
      }
    }
  }
}

/** Relocated verbatim from `src/xa_air_opt_r3.aln` to keep `r3.aln` <= 3,000 LOC. */
export function xaAirR3lpPvkOf(vt: unknown, l1: unknown): unknown {
  return cons(
    sym("pvk"),
    al_map_fold(((acc, base, ent) => {
      const fs = nth(2n, ent);
      if ((al_truthy(xaAirDpPackedVecKindP(fs)) && (!(xaAirR6R3lpLenKEx(base, fs, l1) === null)))) {
        return cons(base, acc);
      } else {
        return acc;
      }
    }), null, vt)
  );
}

// local
function xaAirR3lpNnConstUlt(a0: unknown, kv: bigint, defM: unknown, vt: unknown, nnM: unknown, l1: unknown): unknown {
  const pv = (nnM.get("x00pvk") ?? null);
  const ks = (pairp(pv) ? tail(pv) : tail(xaAirR3lpPvkOf(vt, l1)));
  if ((ks === null)) {
    return nnM;
  } else {
    return xaAirR6R3lpAddConstUlt(ks, a0, (al_eq(xaAirVOpTag(a0), sym("var")) ? xaAirR6R3lpAddKey(xaAirVOpArg1(a0), defM) : null), kv, xaAirR6R3lpUltMinLen(a0, defM, vt), defM, vt, nnM, l1);
  }
}

export function xaAirR3lpNnEdge(p: bigint, k: bigint, blks: readonly unknown[], pc: unknown, defM: unknown, vt: unknown, nnM: unknown, l1: unknown): unknown {
  const pblk = al_vec_ref(blks, p);
  const tm = xaAirBlkTerm(pblk);
  const knm = al_str(xaAirBlkName(al_vec_ref(blks, k)));
  if (((tm === null) ||
    (!(al_equal(al_str(xaAirTermOp(tm)), "br"))) ||
    (!(al_equal((pc.get(k) ?? null), 1n))))) {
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

// local
function xaAirR3lpNnParamBase(preds: unknown, blks: readonly unknown[], knm: unknown, pi: bigint, idom: unknown, pc: unknown, defM: unknown, vt: unknown, nnM: unknown, candB: unknown): unknown {
  if ((preds === null)) {
    return candB;
  } else {
    const b = head(preds);
    const tm = xaAirBlkTerm(al_vec_ref(blks, b));
    if ((tm === null)) {
      return xaAirR3lpNnParamBase(tail(preds), blks, knm, pi, idom, pc, defM, vt, nnM, candB);
    } else {
      const top = al_str(xaAirTermOp(tm));
      const tas = xaAirTermArgs(tm);
      const bpr = (
        (al_equal(top, "br") && (xaListLen(tas) >= 3n))
          ? xaAirR3lpBrUltPair(nth(0n, tas), defM, vt)
          : null
      );
      const ppr = xaAirR6R3lpSolePredUlt(b, blks, idom, pc, defM, vt);
      const nb1 = xaAirR3lpNnTargs(tas, knm, pi, bpr, ppr, true, vt, nnM, candB);
      if (al_eq(nb1, sym("bad"))) {
        return sym("bad");
      } else {
        return xaAirR3lpNnParamBase(tail(preds), blks, knm, pi, idom, pc, defM, vt, nnM, nb1);
      }
    }
  }
}

// local
function xaAirR3lpNnTargs(tas: unknown, knm: unknown, pi: bigint, bpr: unknown, ppr: unknown, firstBrP: unknown, vt: unknown, nnM: unknown, candB: unknown): unknown {
  if ((tas === null)) {
    return candB;
  } else {
    const o = head(tas);
    const tg = xaAirVOpTag(o);
    if ((al_eq(tg, sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(o)), knm))) {
      const as = nth(2n, o);
      const a = ((pi < xaListLen(as)) ? nth(pi, as) : null);
      const eb = ((a === null) ? sym("bad") : ((al_truthy(firstBrP) &&
        (!(bpr === null)) &&
        al_eq(xaAirVOpTag(a), sym("var")) &&
        al_equal(("v:" + xaAirVOpArg1(a)), tail(bpr))) ? head(bpr) : (((!(ppr === null)) &&
        al_eq(xaAirVOpTag(a), sym("var")) &&
        al_equal(("v:" + xaAirVOpArg1(a)), tail(ppr))) ? head(ppr) : (((!(candB === null)) && al_truthy(xaAirR3lpIdxSafeP(candB, a, vt, nnM))) ? candB : sym("bad")))));
      if (al_eq(eb, sym("bad"))) {
        return sym("bad");
      } else if (((!(candB === null)) && (!(al_equal(candB, eb))))) {
        return sym("bad");
      } else {
        return xaAirR3lpNnTargs(tail(tas), knm, pi, bpr, ppr, null, vt, nnM, eb);
      }
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirR3lpNnTargs(cons(nth(2n, o), tail(tas)), knm, pi, null, ppr, null, vt, nnM, candB);
    } else {
      return xaAirR3lpNnTargs(tail(tas), knm, pi, bpr, ppr, (al_eq(tg, sym("blk-ref")) ? null : firstBrP), vt, nnM, candB);
    }
  }
}

export function xaAirR3lpNnAddPs(ps: unknown, pi: bigint, blks: readonly unknown[], preds: unknown, knm: unknown, idom: unknown, pc: unknown, defM: unknown, vt: unknown, nnM: unknown, l1: unknown): unknown {
  if (((ps === null) || (preds === null))) {
    return nnM;
  } else {
    const p = head(ps);
    const pn = xaAirVParamName(p);
    const isI64 = al_equal(al_str(xaAirVParamType(p)), "i64");
    const base = (
      al_truthy(isI64)
        ? xaAirR3lpNnParamBase(preds, blks, knm, pi, idom, pc, defM, vt, nnM, null)
        : sym("bad")
    );
    const nn1 = ((stringp(base) && (al_len(base) > 0n)) ? mapPut(nnM, xaAirR3lpPairKey(base, ("v:" + pn)), true) : (al_truthy(isI64) ? xaAirR6R3lpAddConstParam(pn, pi, preds, blks, knm, idom, pc, defM, vt, nnM, l1) : nnM));
    return xaAirR3lpNnAddPs(tail(ps), al_wrap((pi + 1n)), blks, preds, knm, idom, pc, defM, vt, nn1, l1);
  }
}

// local
function xaAirR6R3lpLenKEx(base: unknown, fs: unknown, l1: unknown): unknown {
  const k0 = xaAirR6vlLenK(fs);
  if ((!(k0 === null))) {
    return k0;
  } else if ((l1 === null)) {
    return null;
  } else {
    const lf = (l1.get(base) ?? null);
    if ((pairp(lf) &&
      pairp(tail(lf)) &&
      al_truthy(xaAirS3FixnumP(head(tail(lf)))) &&
      (head(tail(lf)) >= 0n))) {
      return head(tail(lf));
    } else {
      return null;
    }
  }
}

export function xaAirR6R3lpL1InBaseP(base: unknown, k: bigint, l1: unknown): unknown {
  if (((l1 === null) || (k < 0n))) {
    return null;
  } else {
    const lf = (l1.get(base) ?? null);
    return (
      pairp(lf)
        ? (
          pairp(tail(lf))
            ? (al_truthy(xaAirS3FixnumP(head(tail(lf)))) ? al_bool((k < head(tail(lf)))) : null)
            : null
        )
        : null
    );
  }
}

/**
 * Collect `i64` vars provably multiples of 8 (`vn % 8 == 0`):
 *  (1) `(l.shl _ k)` (`3 <= k <= 6`), `(l.val.bits (fix))`, `(l.add/sub a b)` of two mult-of-8 ops,
 *  (2) block params whose EVERY incoming edge passes a var already in `m8` (or a mult-of-8 `imm-i` or self)!
 */
// local
function xaAirR6R3lpM8OpP(o: unknown, m8: unknown): unknown {
  const tg = xaAirVOpTag(o);
  if (al_eq(tg, sym("var"))) {
    return al_bool(m8.has(xaAirVOpArg1(o)));
  } else if (al_eq(tg, sym("imm-i"))) {
    return (al_truthy(xaAirS3FixnumP(xaAirVOpArg1(o))) ? al_bool(((xaAirVOpArg1(o) & 7n) === 0n)) : null);
  } else {
    return null;
  }
}

// local
function xaAirR6R3lpM8Iv(iv: readonly unknown[], i: bigint, n: bigint, vt: unknown, m8: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return cons(m8, chg);
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const d = xaAirR4OneDst(ins);
    if (((d === null) || m8.has(d))) {
      return xaAirR6R3lpM8Iv(iv, al_wrap((i + 1n)), n, vt, m8, chg);
    } else {
      const ok = al_or(
        (
          al_equal(op, "l.shl")
            ? (
              (xaListLen(as) === 2n)
                ? (
                  al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i"))
                    ? (
                      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as))))
                        ? (al_bool((xaAirVOpArg1(nth(1n, as)) >= 3n)) && al_bool((xaAirVOpArg1(nth(1n, as)) <= 6n)))
                        : null
                    )
                    : null
                )
                : null
            )
            : null
        ),
        () => al_or(
          (
            al_equal(op, "l.val.bits")
              ? (
                (xaListLen(as) === 1n)
                  ? (
                    al_eq(xaAirVOpTag(head(as)), sym("var"))
                      ? xaAirR5sbHasFixP(xaAirVValFacts(xaAirVOpArg1(head(as)), vt))
                      : null
                  )
                  : null
              )
              : null
          ),
          () => (
            (al_equal(op, "l.add") || al_equal(op, "l.sub"))
              ? (
                (xaListLen(as) === 2n)
                  ? (al_truthy(xaAirR6R3lpM8OpP(nth(0n, as), m8)) ? xaAirR6R3lpM8OpP(nth(1n, as), m8) : null)
                  : null
              )
              : null
          )
        )
      );
      return xaAirR6R3lpM8Iv(iv, al_wrap((i + 1n)), n, vt, (al_truthy(ok) ? mapPut(m8, d, true) : m8), (al_truthy(chg) ? chg : ok));
    }
  }
}

// local
function xaAirR6R3lpM8Blks(blks: readonly unknown[], b: bigint, nb: bigint, vt: unknown, m8: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return cons(m8, chg);
  } else {
    const iv = xaAirBlkInsts(al_vec_ref(blks, b));
    const r = xaAirR6R3lpM8Iv(iv, 0n, al_len(iv), vt, m8, chg);
    return xaAirR6R3lpM8Blks(blks, al_wrap((b + 1n)), nb, vt, head(r), tail(r));
  }
}

// local
function xaAirR6R3lpM8ArgsOk(argss: unknown, pi: bigint, pn: unknown, m8: unknown, seen: unknown): unknown {
  if ((argss === null)) {
    return seen;
  } else {
    const as = head(argss);
    const a = ((pi < xaListLen(as)) ? nth(pi, as) : null);
    if ((a === null)) {
      return null;
    } else if ((al_eq(xaAirVOpTag(a), sym("var")) && al_equal(xaAirVOpArg1(a), pn))) {
      return xaAirR6R3lpM8ArgsOk(tail(argss), pi, pn, m8, seen);
    } else if (al_truthy(xaAirR6R3lpM8OpP(a, m8))) {
      return xaAirR6R3lpM8ArgsOk(tail(argss), pi, pn, m8, true);
    } else {
      return null;
    }
  }
}

// local
function xaAirR6R3lpM8Ps(ps: unknown, pi: bigint, argss: unknown, m8: unknown, chg: unknown): unknown {
  if (((ps === null) || (argss === null))) {
    return cons(m8, chg);
  } else {
    const p = head(ps);
    const pn = xaAirVParamName(p);
    if ((m8.has(pn) || (!(al_equal(al_str(xaAirVParamType(p)), "i64"))))) {
      return xaAirR6R3lpM8Ps(tail(ps), al_wrap((pi + 1n)), argss, m8, chg);
    } else {
      const ok = xaAirR6R3lpM8ArgsOk(argss, pi, pn, m8, null);
      return xaAirR6R3lpM8Ps(tail(ps), al_wrap((pi + 1n)), argss, (al_truthy(ok) ? mapPut(m8, pn, true) : m8), (al_truthy(chg) ? chg : ok));
    }
  }
}

// local
function xaAirR6R3lpM8Pblks(blks: readonly unknown[], b: bigint, nb: bigint, it: unknown, incM: unknown, m8: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return cons(m8, chg);
  } else {
    const blk = al_vec_ref(blks, b);
    const knm = al_str(xaAirBlkName(blk));
    if ((al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) || it.has(knm))) {
      return xaAirR6R3lpM8Pblks(blks, al_wrap((b + 1n)), nb, it, incM, m8, chg);
    } else {
      const r = xaAirR6R3lpM8Ps(xaAirBlkParams(blk), 0n, (incM.get(knm) ?? null), m8, chg);
      return xaAirR6R3lpM8Pblks(blks, al_wrap((b + 1n)), nb, it, incM, head(r), tail(r));
    }
  }
}

// local
function xaAirR6R3lpM8Fix(blks: readonly unknown[], nb: bigint, it: unknown, incM: unknown, vt: unknown, m8: unknown, rem: bigint): unknown {
  if ((rem <= 0n)) {
    return m8;
  } else {
    const r1 = xaAirR6R3lpM8Blks(blks, 0n, nb, vt, m8, null);
    const r2 = xaAirR6R3lpM8Pblks(blks, 1n, nb, it, incM, head(r1), tail(r1));
    if (al_truthy(tail(r2))) {
      return xaAirR6R3lpM8Fix(blks, nb, it, incM, vt, head(r2), al_wrap((rem - 1n)));
    } else {
      return head(r2);
    }
  }
}

export function xaAirR6R3lpCollectM8(blks: readonly unknown[], nb: bigint, defM: unknown, vt: unknown): unknown {
  return xaAirR6R3lpM8Fix(blks, nb, xaAirDbpInstTgtsBlks(blks, 0n, nb, new Map()), xaAirR5CollectIncArgs(blks, 0n, nb, new Map()), vt, new Map(), 4n);
}

/**
 * Relocated from `xa_air_opt_r3.aln`: verify offset-folded `(l.storex ... base idx esz (11 + c*esz))` (`c > 0`)
 * is strictly in-bounds of `base` via exact `a:`, downward mod-8 `d:`, window-guard `w:`, or `(len-is L)` `b:`
 * (including exact upward mod-8 bucket `vn % 8 == 0 && floor((kv-1-c0)/8) <= floor((L-1-c)/8)`!).
 */
export function xaAirR6R3lpStorexOffOk(base: unknown, idxOp: unknown, c: bigint, fs: unknown, nnM: unknown, l1: unknown, m8: unknown): unknown {
  return (
    al_eq(xaAirVOpTag(idxOp), sym("var"))
      ? (() => {
        const vn = xaAirVOpArg1(idxOp);
        return (
          nnM.has(xaAirR3lpPairKey(base, ("a:" + al_str(al_len(vn)) + ":" + vn + ":" + al_str(c))))
            ? true
            : al_or(
              (() => {
                const dc = (nnM.get(xaAirR3lpPairKey(base, ("d:" + al_str(al_len(vn)) + ":" + vn + ":" + al_str(al_div(c, 8n))))) ?? null);
                return (al_bool((!(dc === null))) && al_bool((c <= dc)));
              })(),
              () => al_or(
                (() => {
                  const wk = (nnM.get(xaAirR3lpPairKey(base, ("w:" + al_str(al_len(vn)) + ":" + vn))) ?? null);
                  return (
                    pairp(wk) &&
                    (
                      al_bool((head(wk) >= 0n)) &&
                      (
                        al_bool((tail(wk) >= 0n)) &&
                        (al_bool((c >= head(wk))) && al_bool((al_wrap((c - head(wk))) <= tail(wk))))
                      )
                    )
                  );
                })(),
                () => (() => {
                  const bk = (nnM.get(xaAirR3lpPairKey(base, ("b:" + al_str(al_len(vn)) + ":" + vn))) ?? null);
                  const lk = xaAirR6R3lpLenKEx(base, fs, l1);
                  return (
                    pairp(bk) &&
                    (
                      al_bool((!(lk === null))) &&
                      (
                        al_bool((head(bk) >= 0n)) &&
                        (
                          al_bool((tail(bk) > 0n)) &&
                          (
                            al_bool((head(bk) < tail(bk))) &&
                            (
                              al_bool((c < lk)) &&
                              (
                                (
                                  al_bool((c >= head(bk))) &&
                                  (al_bool((tail(bk) <= lk)) && al_bool((al_wrap((c - head(bk))) <= al_wrap((lk - tail(bk))))))
                                ) ||
                                (
                                  (
                                    al_bool((!(m8 === null))) &&
                                    (
                                      al_bool(m8.has(vn)) &&
                                      (
                                        al_bool((tail(bk) <= lk)) &&
                                        (
                                          al_bool((c >= head(bk))) &&
                                          al_bool((al_div(al_wrap((al_wrap((tail(bk) - 1n)) - head(bk))), 8n) <= al_div(al_wrap((al_wrap((lk - 1n)) - c)), 8n)))
                                        )
                                      )
                                    )
                                  ) ||
                                  (
                                    al_bool((!(m8 === null))) &&
                                    (
                                      al_bool(m8.has(vn)) &&
                                      (
                                        al_bool((tail(bk) <= lk)) &&
                                        (al_bool((c <= head(bk))) && al_bool((al_div(c, 8n) === al_div(head(bk), 8n))))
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
              )
            )
        );
      })()
      : null
  );
}

/**
 * Extract dominating `(base . "v:x")` from `b`'s sole predecessor `p = idom[b]` when `pc[b] == 1` and `p` ends in
 * `(br (l.ult x len(base)) b other)` (`other != b`), proving `0 <= x < len(base)` on every exit of `b`!
 */
export function xaAirR6R3lpSolePredUlt(b: bigint, blks: readonly unknown[], idom: unknown, pc: unknown, defM: unknown, vt: unknown): unknown {
  if (((b <= 0n) || (!(al_equal((pc.get(b) ?? null), 1n))))) {
    return null;
  } else {
    const p = (vecp(idom) ? al_vec_ref(idom, b) : (idom.get(b) ?? null));
    if (((p === null) || (p < 0n) || (p === b))) {
      return null;
    } else {
      const ptm = xaAirBlkTerm(al_vec_ref(blks, p));
      const bnm = al_str(xaAirBlkName(al_vec_ref(blks, b)));
      if (((ptm === null) || (!(al_equal(al_str(xaAirTermOp(ptm)), "br"))))) {
        return null;
      } else {
        const tas = xaAirTermArgs(ptm);
        if (((xaListLen(tas) >= 3n) &&
          al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")) &&
          al_equal(al_str(xaAirVOpArg1(nth(1n, tas))), bnm) &&
          ((!(al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref")))) ||
            (!(al_equal(al_str(xaAirVOpArg1(nth(2n, tas))), bnm)))))) {
          return xaAirR3lpBrUltPair(nth(0n, tas), defM, vt);
        } else {
          return null;
        }
      }
    }
  }
}

/** Constant-limit analog of `xa-air-r3lp-br-ult-pair`: matches `(l.ult (var x) (imm-i K))` (`K > 0`) -> `(cons x K)`. */
// local
function xaAirR6R3lpConstUltPair(cOp: unknown, defM: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(cOp), sym("var"))))) {
    return null;
  } else {
    const ci = (defM.get(xaAirVOpArg1(cOp)) ?? null);
    const cas = (((!(ci === null)) && al_equal(al_str(xaAirInstOp(ci)), "l.ult")) ? xaAirInstArgs(ci) : null);
    if (((xaListLen(cas) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, cas)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, cas)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, cas)))) &&
      (xaAirVOpArg1(nth(1n, cas)) > 0n))) {
      return cons(xaAirVOpArg1(nth(0n, cas)), xaAirVOpArg1(nth(1n, cas)));
    } else {
      return null;
    }
  }
}

// local
function xaAirR6R3lpSolePredCult(b: bigint, blks: readonly unknown[], idom: unknown, pc: unknown, defM: unknown): unknown {
  if (((b <= 0n) || (!(al_equal((pc.get(b) ?? null), 1n))))) {
    return null;
  } else {
    const p = (vecp(idom) ? al_vec_ref(idom, b) : (idom.get(b) ?? null));
    if (((p === null) || (p < 0n) || (p === b))) {
      return null;
    } else {
      const ptm = xaAirBlkTerm(al_vec_ref(blks, p));
      const bnm = al_str(xaAirBlkName(al_vec_ref(blks, b)));
      if (((ptm === null) || (!(al_equal(al_str(xaAirTermOp(ptm)), "br"))))) {
        return null;
      } else {
        const tas = xaAirTermArgs(ptm);
        if (((xaListLen(tas) >= 3n) &&
          al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")) &&
          al_equal(al_str(xaAirVOpArg1(nth(1n, tas))), bnm) &&
          ((!(al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref")))) ||
            (!(al_equal(al_str(xaAirVOpArg1(nth(2n, tas))), bnm)))))) {
          return xaAirR6R3lpConstUltPair(nth(0n, tas), defM);
        } else {
          return null;
        }
      }
    }
  }
}

/**
 * Compute tight constant upper bound `kmax` (> 0, or -1 if any incoming edge is unproven) across EVERY incoming
 * edge to block `knm` for param index `pi` (handling `(l.ult a (i K))` on true edges or sole-pred true edges!).
 */
// local
function xaAirR6R3lpCubTargs(tas: unknown, knm: unknown, pi: bigint, bpr: unknown, ppr: unknown, firstBrP: unknown, kmax: bigint): bigint {
  if ((tas === null)) {
    return kmax;
  } else {
    const o = head(tas);
    const tg = xaAirVOpTag(o);
    if ((al_eq(tg, sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(o)), knm))) {
      const as = nth(2n, o);
      const a = ((pi < xaListLen(as)) ? nth(pi, as) : null);
      const ek = ((a === null) ? -1n : ((al_truthy(firstBrP) &&
        (!(bpr === null)) &&
        al_eq(xaAirVOpTag(a), sym("var")) &&
        al_equal(xaAirVOpArg1(a), head(bpr))) ? tail(bpr) : (((!(ppr === null)) && al_eq(xaAirVOpTag(a), sym("var")) && al_equal(xaAirVOpArg1(a), head(ppr))) ? tail(ppr) : ((al_eq(xaAirVOpTag(a), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(a))) &&
        (xaAirVOpArg1(a) >= 0n)) ? al_wrap((xaAirVOpArg1(a) + 1n)) : -1n))));
      if ((ek <= 0n)) {
        return -1n;
      } else {
        return xaAirR6R3lpCubTargs(tail(tas), knm, pi, bpr, ppr, null, ((ek > kmax) ? ek : kmax));
      }
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirR6R3lpCubTargs(cons(nth(2n, o), tail(tas)), knm, pi, null, ppr, null, kmax);
    } else {
      return xaAirR6R3lpCubTargs(tail(tas), knm, pi, bpr, ppr, (al_eq(tg, sym("blk-ref")) ? null : firstBrP), kmax);
    }
  }
}

// local
function xaAirR6R3lpCubBlks(preds: unknown, blks: readonly unknown[], knm: unknown, pi: bigint, idom: unknown, pc: unknown, defM: unknown, kmax: bigint): bigint {
  if ((preds === null)) {
    return kmax;
  } else {
    const b = head(preds);
    const tm = xaAirBlkTerm(al_vec_ref(blks, b));
    if ((tm === null)) {
      return xaAirR6R3lpCubBlks(tail(preds), blks, knm, pi, idom, pc, defM, kmax);
    } else {
      const top = al_str(xaAirTermOp(tm));
      const tas = xaAirTermArgs(tm);
      const bpr = (
        (al_equal(top, "br") && (xaListLen(tas) >= 3n))
          ? xaAirR6R3lpConstUltPair(nth(0n, tas), defM)
          : null
      );
      const ppr = xaAirR6R3lpSolePredCult(b, blks, idom, pc, defM);
      const k1 = xaAirR6R3lpCubTargs(tas, knm, pi, bpr, ppr, true, kmax);
      if ((k1 < 0n)) {
        return -1n;
      } else {
        return xaAirR6R3lpCubBlks(tail(preds), blks, knm, pi, idom, pc, defM, k1);
      }
    }
  }
}

// local
function xaAirR6R3lpMarkConstP(ks: unknown, pn: unknown, kmax: bigint, vt: unknown, nnM: unknown, l1: unknown): unknown {
  if ((ks === null)) {
    return nnM;
  } else {
    const base = head(ks);
    const fs = xaAirVValFacts(base, vt);
    const lk = (al_truthy(xaAirDpPackedVecKindP(fs)) ? xaAirR6R3lpLenKEx(base, fs, l1) : null);
    return xaAirR6R3lpMarkConstP(tail(ks), pn, kmax, vt, (
      ((!(lk === null)) && (kmax <= lk))
        ? mapPut(nnM, xaAirR3lpPairKey(base, ("v:" + pn)), true)
        : nnM
    ), l1);
  }
}

export function xaAirR6R3lpAddConstParam(pn: unknown, pi: bigint, preds: unknown, blks: readonly unknown[], knm: unknown, idom: unknown, pc: unknown, defM: unknown, vt: unknown, nnM: unknown, l1: unknown): unknown {
  const pv = (nnM.get("x00pvk") ?? null);
  const ks = (pairp(pv) ? tail(pv) : tail(xaAirR3lpPvkOf(vt, l1)));
  const kmax = ((ks === null) ? 0n : xaAirR6R3lpCubBlks(preds, blks, knm, pi, idom, pc, defM, 0n));
  if ((kmax <= 0n)) {
    return nnM;
  } else {
    return xaAirR6R3lpMarkConstP(ks, pn, kmax, vt, nnM, l1);
  }
}

/**
 * Match window-guard limit `wg = (l.select (l.uge len W) (l.sub len W) 0)` (`0 < W <= 1048576`) where
 * `len = (l.load i64 base 3)` (`base` packed-vec): on true branch of `(l.ult a0 wg)`, `len >= W` and
 * `0 <= a0 < len - W`, proving `0 <= v + c < len` for EVERY `c0 <= c <= c0 + W`!
 */
export function xaAirR6R3lpAddWgUlt(a0: unknown, lenOp: unknown, defM: unknown, vt: unknown, nnM: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(lenOp), sym("var"))))) {
    return nnM;
  } else {
    const si = (defM.get(xaAirVOpArg1(lenOp)) ?? null);
    if (((si === null) ||
      (!(al_equal(al_str(xaAirInstOp(si)), "l.select"))) ||
      (!(xaListLen(xaAirInstArgs(si)) === 3n)))) {
      return nnM;
    } else {
      const sas = xaAirInstArgs(si);
      const ci = (
        al_eq(xaAirVOpTag(nth(0n, sas)), sym("var"))
          ? (defM.get(xaAirVOpArg1(nth(0n, sas))) ?? null)
          : null
      );
      const di = (
        al_eq(xaAirVOpTag(nth(1n, sas)), sym("var"))
          ? (defM.get(xaAirVOpArg1(nth(1n, sas))) ?? null)
          : null
      );
      const ok = (
        (!(ci === null))
          ? (
            (!(di === null))
              ? (
                al_equal(al_str(xaAirInstOp(ci)), "l.uge")
                  ? (
                    (xaListLen(xaAirInstArgs(ci)) === 2n)
                      ? (
                        al_equal(al_str(xaAirInstOp(di)), "l.sub")
                          ? (
                            (xaListLen(xaAirInstArgs(di)) === 2n)
                              ? (
                                al_eq(xaAirVOpTag(nth(2n, sas)), sym("imm-i"))
                                  ? (
                                    al_equal(xaAirVOpArg1(nth(2n, sas)), 0n)
                                      ? (
                                        al_equal(nth(0n, xaAirInstArgs(ci)), nth(0n, xaAirInstArgs(di)))
                                          ? (
                                            al_equal(nth(1n, xaAirInstArgs(ci)), nth(1n, xaAirInstArgs(di)))
                                              ? (
                                                al_eq(xaAirVOpTag(nth(1n, xaAirInstArgs(ci))), sym("imm-i"))
                                                  ? (
                                                    al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, xaAirInstArgs(ci)))))
                                                      ? (
                                                        al_bool((xaAirVOpArg1(nth(1n, xaAirInstArgs(ci))) > 0n)) &&
                                                        al_bool((xaAirVOpArg1(nth(1n, xaAirInstArgs(ci))) <= 1048576n))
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
      const base = (al_truthy(ok) ? xaAirR3lpLenBase(nth(0n, xaAirInstArgs(ci)), defM, vt) : null);
      if ((base === null)) {
        return nnM;
      } else {
        const w = xaAirVOpArg1(nth(1n, xaAirInstArgs(ci)));
        const ml = (() => {
          const m0 = xaAirR6R3lpUltMinLen(a0, defM, vt);
          if ((w > m0)) {
            return w;
          } else {
            return m0;
          }
        })();
        const oml = (nnM.get(("ml:" + base)) ?? null);
        const n1 = (((oml === null) || (ml > oml)) ? mapPut(nnM, ("ml:" + base), ml) : nnM);
        if ((!(al_eq(xaAirVOpTag(a0), sym("var"))))) {
          return n1;
        } else {
          const v = xaAirVOpArg1(a0);
          const n2 = mapPut(n1, xaAirR3lpPairKey(base, ("v:" + v)), true);
          const ak = xaAirR6R3lpAddKey(v, defM);
          const n3 = ((ak === null) ? n2 : mapPut(n2, xaAirR3lpPairKey(base, ak), true));
          const n4 = xaAirR6R3lpAddMod8Hi(base, v, defM, vt, n3);
          const bc = xaAirR6R3lpAddBaseC(v, defM);
          const vn = head(bc);
          const c0 = tail(bc);
          return mapPut(n4, xaAirR3lpPairKey(base, ("w:" + al_str(al_len(vn)) + ":" + vn)), cons(c0, w));
        }
      }
    }
  }
}

/**
 * Relocated helper for `xa-air-r3lp-nn-const-ult`: for every packed-vec var `base` in `vt` carrying `(len-is L)` with
 * `0 < kv <= L`, record `(l.ult a0 kv)` in `nn-m` (`v:<v>`, `a:<base>:<c>`, `i:<k>`, `ml:<base>`, and `b:<v> -> (c0 . kv)`
 * proving `0 <= v + c0 < kv <= L`, so any `c >= c0` with `kv + (c - c0) <= L` satisfies `0 <= v + c < L`!).
 */
export function xaAirR6R3lpAddConstUlt(ks: unknown, a0: unknown, ak: unknown, kv: bigint, ml: bigint, defM: unknown, vt: unknown, nnM: unknown, l1: unknown): unknown {
  if ((ks === null)) {
    return nnM;
  } else {
    const base = head(ks);
    const fs = xaAirVValFacts(base, vt);
    const lk = (al_truthy(xaAirDpPackedVecKindP(fs)) ? xaAirR6R3lpLenKEx(base, fs, l1) : null);
    if (((lk === null) || (kv > lk))) {
      return xaAirR6R3lpAddConstUlt(tail(ks), a0, ak, kv, ml, defM, vt, nnM, l1);
    } else {
      const k1 = (al_eq(xaAirVOpTag(a0), sym("var")) ? ("v:" + xaAirVOpArg1(a0)) : ((al_eq(xaAirVOpTag(a0), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(a0))) &&
        (xaAirVOpArg1(a0) >= 0n)) ? ("i:" + al_str(xaAirVOpArg1(a0))) : null));
      const n1 = ((k1 === null) ? nnM : mapPut(nnM, xaAirR3lpPairKey(base, k1), true));
      const n2 = ((ak === null) ? n1 : mapPut(n1, xaAirR3lpPairKey(base, ak), true));
      const oml = (n2.get(("ml:" + base)) ?? null);
      const n3 = (((ml > 0n) && ((oml === null) || (ml > oml))) ? mapPut(n2, ("ml:" + base), ml) : n2);
      const n3b = (
        al_eq(xaAirVOpTag(a0), sym("var"))
          ? xaAirR6R3lpAddMod8Hi(base, xaAirVOpArg1(a0), defM, vt, n3)
          : n3
      );
      const n4 = (
        al_eq(xaAirVOpTag(a0), sym("var"))
          ? (() => {
            const bc = xaAirR6R3lpAddBaseC(xaAirVOpArg1(a0), defM);
            const vn = head(bc);
            const c0 = tail(bc);
            const bk = xaAirR3lpPairKey(base, ("b:" + al_str(al_len(vn)) + ":" + vn));
            const ob = (n3b.get(bk) ?? null);
            if (((ob === null) || ((c0 <= head(ob)) && (al_wrap((kv - c0)) <= al_wrap((tail(ob) - head(ob))))))) {
              return mapPut(n3b, bk, cons(c0, kv));
            } else {
              return n3b;
            }
          })()
          : n3b
      );
      return xaAirR6R3lpAddConstUlt(tail(ks), a0, ak, kv, ml, defM, vt, n4, l1);
    }
  }
}

/**
 * Helpers relocated from `xa_air_opt_r3.aln` to keep it <= 3,000 LOC:
 * `xa-air-r6-r3lp-add-key`: extract injective offset-folded store key `"a:<len>:<base>:<c>"` from `v = (l.add base (i c))`.
 * `xa-air-r6-r3lp-ult-min-len`: extract proven minimum vector length `min-len > k` from `(l.ult a0 len(base))`.
 */
export function xaAirR6R3lpAddKey(v: unknown, defM: unknown): unknown {
  const di = (defM.get(v) ?? null);
  if (((di === null) || (!(al_equal(al_str(xaAirInstOp(di)), "l.add"))))) {
    return null;
  } else {
    const das = xaAirInstArgs(di);
    if ((!(xaListLen(das) === 2n))) {
      return null;
    } else {
      const p0 = nth(0n, das);
      const p1 = nth(1n, das);
      if ((al_eq(xaAirVOpTag(p0), sym("var")) &&
        al_eq(xaAirVOpTag(p1), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(p1))) &&
        (xaAirVOpArg1(p1) > 0n))) {
        const bn = xaAirVOpArg1(p0);
        return ("a:" + al_str(al_len(bn)) + ":" + bn + ":" + al_str(xaAirVOpArg1(p1)));
      } else if ((al_eq(xaAirVOpTag(p1), sym("var")) &&
        al_eq(xaAirVOpTag(p0), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(p0))) &&
        (xaAirVOpArg1(p0) > 0n))) {
        const bn = xaAirVOpArg1(p1);
        return ("a:" + al_str(al_len(bn)) + ":" + bn + ":" + al_str(xaAirVOpArg1(p0)));
      } else {
        return null;
      }
    }
  }
}

export function xaAirR6R3lpUltMinLen(a0: unknown, defM: unknown, vt: unknown): bigint {
  if ((al_eq(xaAirVOpTag(a0), sym("imm-i")) &&
    al_truthy(xaAirS3FixnumP(xaAirVOpArg1(a0))) &&
    (xaAirVOpArg1(a0) >= 0n))) {
    return al_wrap((xaAirVOpArg1(a0) + 1n));
  } else if (al_eq(xaAirVOpTag(a0), sym("var"))) {
    const di = (defM.get(xaAirVOpArg1(a0)) ?? null);
    if (((di === null) ||
      (!(al_equal(al_str(xaAirInstOp(di)), "l.add"))) ||
      (!(xaListLen(xaAirInstArgs(di)) === 2n)))) {
      return 0n;
    } else {
      const p0 = nth(0n, xaAirInstArgs(di));
      const p1 = nth(1n, xaAirInstArgs(di));
      const vp = ((al_eq(xaAirVOpTag(p0), sym("var")) && al_eq(xaAirVOpTag(p1), sym("imm-i"))) ? cons(xaAirVOpArg1(p0), xaAirVOpArg1(p1)) : ((al_eq(xaAirVOpTag(p1), sym("var")) && al_eq(xaAirVOpTag(p0), sym("imm-i"))) ? cons(xaAirVOpArg1(p1), xaAirVOpArg1(p0)) : null));
      const si = (
        ((!(vp === null)) && al_truthy(xaAirS3FixnumP(tail(vp))) && (tail(vp) >= 0n))
          ? (defM.get(head(vp)) ?? null)
          : null
      );
      const sh = (((!(si === null)) &&
        al_equal(al_str(xaAirInstOp(si)), "l.shl") &&
        (xaListLen(xaAirInstArgs(si)) === 2n) &&
        al_eq(xaAirVOpTag(nth(1n, xaAirInstArgs(si))), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, xaAirInstArgs(si))))) &&
        (xaAirVOpArg1(nth(1n, xaAirInstArgs(si))) >= 1n) &&
        (xaAirVOpArg1(nth(1n, xaAirInstArgs(si))) <= 6n)) ? xaAirVOpArg1(nth(1n, xaAirInstArgs(si))) : (((!(vp === null)) &&
        (!(si === null)) &&
        al_equal(al_str(xaAirInstOp(si)), "l.val.bits") &&
        (xaListLen(xaAirInstArgs(si)) === 1n) &&
        al_eq(xaAirVOpTag(head(xaAirInstArgs(si))), sym("var")) &&
        al_truthy(xaAirR5sbHasFixP(xaAirVValFacts(xaAirVOpArg1(head(xaAirInstArgs(si))), vt)))) ? 3n : (((!(vp === null)) && al_truthy(xaAirR5sbHasFixP(xaAirVValFacts(head(vp), vt)))) ? 3n : 0n)));
      if ((sh > 0n)) {
        return al_wrap(((tail(vp) & al_wrap((al_wrap((1n << (sh & 63n))) - 1n))) + 1n));
      } else {
        return 0n;
      }
    }
  } else {
    return 0n;
  }
}

/**
 * Collect set of dead uncalled module-local PTW wrapper names (`w = ptw-m[twin]` with 0 references in `fns`
 * and no `entry`/`ffi-export`/`wproof-body` attr) so unreachable wrappers never poison `(len-is K)` on live `__pwf` twins!
 */
// local
function xaAirR7mRefOps(ops: unknown, m: unknown): unknown {
  if ((ops === null)) {
    return m;
  } else {
    const o = head(ops);
    const tg = xaAirVOpTag(o);
    if (al_eq(tg, sym("imm-sym"))) {
      return xaAirR7mRefOps(tail(ops), mapPut(m, al_str(xaAirVOpArg1(o)), true));
    } else if (al_eq(tg, sym("blk-ref"))) {
      return xaAirR7mRefOps(xaAppendFast(nth(2n, o), tail(ops)), m);
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirR7mRefOps(cons(nth(2n, o), tail(ops)), m);
    } else {
      return xaAirR7mRefOps(tail(ops), m);
    }
  }
}

// local
function xaAirR7mRefIv(iv: readonly unknown[], i: bigint, n: bigint, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    return xaAirR7mRefIv(iv, al_wrap((i + 1n)), n, xaAirR7mRefOps(xaAirInstArgs(al_vec_ref(iv, i)), m));
  }
}

// local
function xaAirR7mRefBlks(blks: readonly unknown[], b: bigint, nb: bigint, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    const blk = al_vec_ref(blks, b);
    const tm = xaAirBlkTerm(blk);
    const m1 = xaAirR7mRefIv(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), m);
    return xaAirR7mRefBlks(blks, al_wrap((b + 1n)), nb, ((tm === null) ? m1 : xaAirR7mRefOps(xaAirTermArgs(tm), m1)));
  }
}

export function xaAirR7mRefFns(fns: unknown, m: unknown): unknown {
  if ((fns === null)) {
    return m;
  } else {
    const blks = xaAirFnBlocks(head(fns));
    return xaAirR7mRefFns(tail(fns), xaAirR7mRefBlks(blks, 0n, al_len(blks), m));
  }
}

export function xaAirR7mPtwWrappers(ks: unknown, ptwM: unknown, m: unknown): unknown {
  if ((ks === null)) {
    return m;
  } else {
    const k = head(ks);
    const v = (ptwM.get(k) ?? null);
    const wn = (stringp(v) ? v : ((stringp(k) && (al_len(k) > 5n) && al_truthy(stringEqAt(k, al_wrap((al_len(k) - 5n)), "__pwf"))) ? al_sub(k, 0n, al_wrap((al_len(k) - 5n))) : null));
    return xaAirR7mPtwWrappers(tail(ks), ptwM, ((wn === null) ? m : mapPut(m, wn, true)));
  }
}

export function xaAirR7mDeadWrappers(fns: unknown, wrM: unknown, refM: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return acc;
  } else {
    const fn = head(fns);
    const nm = xaAirFnName(fn);
    const at = xaAirFnAttrs(fn);
    const isDead = (
      wrM.has(nm)
        ? (
          (!refM.has(nm))
            ? (
              (!(al_equal(nm, "main")))
                ? (
                  al_truthy(al_or(xaAirVHasAttrP(at, "mod-local"), () => xaAirVHasAttrP(at, "closed-world")))
                    ? (
                      al_bool((!(al_truthy(xaAirVHasAttrP(at, "entry"))))) &&
                      (
                        al_bool((!(al_truthy(xaAirVHasAttrP(at, "ffi-export"))))) &&
                        (
                          al_bool((!(al_truthy(xaAirVHasAttrP(at, "wproof-body"))))) &&
                          (
                            al_bool((!(al_truthy(xaAirVHasAttrP(at, "isr"))))) &&
                            (
                              al_bool((!(al_truthy(xaAirVHasAttrP(at, "no-tc"))))) &&
                              al_bool((!(al_truthy(xaAirVHasAttrP(at, "noguard")))))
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
    return xaAirR7mDeadWrappers(tail(fns), wrM, refM, (al_truthy(isDead) ? mapPut(acc, nm, true) : acc));
  }
}

// local
function xaAirR7mScanLiveFns(fns: unknown, deadM: unknown, csM: unknown, badM: unknown): unknown {
  if ((fns === null)) {
    return cons(csM, badM);
  } else {
    const fn = head(fns);
    const nm = xaAirFnName(fn);
    if (deadM.has(nm)) {
      return xaAirR7mScanLiveFns(tail(fns), deadM, csM, badM);
    } else {
      const blks = xaAirFnBlocks(fn);
      const nb = al_len(blks);
      const ps0 = ((nb >= 1n) ? xaAirBlkParams(al_vec_ref(blks, 0n)) : null);
      const p0nm = (pairp(ps0) ? xaAirVParamName(head(ps0)) : "");
      const r = xaAirR3lpScanCBlks(blks, 0n, nb, nm, p0nm, xaAirFnValtbl(fn), csM, badM);
      return xaAirR7mScanLiveFns(tail(fns), deadM, head(r), tail(r));
    }
  }
}

export function xaAirR6mRoundsData(fns: unknown, ptwM: unknown, lpM: unknown, deadM: unknown, dref: unknown, rem: bigint): unknown {
  if ((rem <= 0n)) {
    return fns;
  } else {
    const sc = xaAirR7mScanLiveFns(fns, deadM, new Map(), dref);
    const r1 = xaAirR3lpAddP0Fns(fns, ptwM, head(sc), tail(sc), lpM, null, null);
    const f1 = (al_truthy(tail(r1)) ? head(r1) : fns);
    const r2 = xaAirR6mMapFns(f1, lpM, null, null);
    if (((!al_truthy(tail(r1))) && (!al_truthy(tail(r2))))) {
      return f1;
    } else {
      return xaAirR6mRoundsData((al_truthy(tail(r2)) ? head(r2) : f1), ptwM, lpM, deadM, dref, al_wrap((rem - 1n)));
    }
  }
}

export function xaAirR6mRounds(fns: unknown, ptwM: unknown, lpM: unknown, deadM: unknown, rem: bigint): unknown {
  return xaAirR6mRoundsData(fns, ptwM, lpM, deadM, new Map(), rem);
}

/** True when terminator `(top tas)` is a non-user trap (runtime guard, not an explicit `(error ...)` backtrace site). */
export function xaAirOptNonuserTrapP(top: unknown, tas: unknown): unknown {
  return (
    al_equal(top, "trap") &&
    al_bool((!(pairp(tas) && al_equal(al_str(xaAirVOpArg1(head(tas))), "user"))))
  );
}

// local
function xaAirOptLvImmSelAidx(hps: unknown, k: bigint, ivIdx: bigint, largs: unknown, found: bigint): bigint {
  if (((hps === null) || (largs === null))) {
    return found;
  } else if (((k === ivIdx) || al_equal(head(largs), [sym("var"), nth(0n, head(hps))]))) {
    return xaAirOptLvImmSelAidx(tail(hps), al_wrap((k + 1n)), ivIdx, tail(largs), found);
  } else if ((found >= 0n)) {
    return -1n;
  } else {
    return xaAirOptLvImmSelAidx(tail(hps), al_wrap((k + 1n)), ivIdx, tail(largs), k);
  }
}

/** Extracts integer compare `(cop c0 c1 x-val t-is-x acc-idx aval pn)` from an if-converted latch `l.select` in `cblk`. */
export function xaAirOptLvIntMmSel(cblk: unknown, lp: unknown, iv: unknown, fx_2: unknown): unknown {
  const blocks = al_vec_ref(fx_2, 0n);
  const lblk = al_vec_ref(blocks, al_vec_ref(lp, 3n));
  const cterm = xaAirBlkTerm(cblk);
  const hps = xaAirBlkParams(al_vec_ref(blocks, al_vec_ref(lp, 0n)));
  const aidx = (
    ((!(cterm === null)) &&
      al_equal(xaAirBlkName(cblk), xaAirBlkName(lblk)) &&
      al_equal(xaAirOptLicmOpstr(xaAirTermOp(cterm)), "jump"))
      ? xaAirOptLvImmSelAidx(hps, 0n, al_vec_ref(iv, 0n), al_vec_ref(lp, 6n), -1n)
      : -1n
  );
  if ((aidx < 0n)) {
    return null;
  } else {
    const p = nth(aidx, hps);
    const pn = nth(0n, p);
    const pty = nth(1n, p);
    const aval = al_equal(pty, "val");
    const la = nth(aidx, al_vec_ref(lp, 6n));
    const sa = (al_equal(xaAirOptLoopDefOp(la, fx_2), "l.select") ? xaAirOptLoopDefArgs(la, fx_2) : null);
    const cop = ((pairp(sa) && (xaListLen(sa) === 3n)) ? xaAirOptLoopDefOp(nth(0n, sa), fx_2) : "");
    const ca = ((al_len(cop) > 0n) ? xaAirOptLoopDefArgs(nth(0n, sa), fx_2) : null);
    const ta = (pairp(sa) ? nth(1n, sa) : null);
    const fa = ((pairp(sa) && (xaListLen(sa) === 3n)) ? nth(2n, sa) : null);
    const tIsA = al_equal(ta, [sym("var"), pn]);
    const fIsA = al_equal(fa, [sym("var"), pn]);
    if ((!((xaListLen(ca) === 2n) &&
      (al_equal(pty, "i64") || (al_truthy(aval) && al_truthy(xaAirOptLoopFixParamP(pn, lp, fx_2)))) &&
      ((al_truthy(tIsA) && (!al_truthy(fIsA))) || (al_truthy(fIsA) && (!al_truthy(tIsA))))))) {
      return null;
    } else {
      return [cop, nth(0n, ca), nth(1n, ca), (al_truthy(fIsA) ? ta : fa), fIsA, aidx, aval, pn];
    }
  }
}

