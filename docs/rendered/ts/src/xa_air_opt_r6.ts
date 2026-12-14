// [Alien pure view (ts) | 217 fns, 0 structs | 0 effectful]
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

// local
function xaAirR9bmChk(r: bigint, m: bigint, lut: bigint, c: bigint, th: bigint, isUge: unknown): unknown {
  if ((r > m)) {
    return true;
  } else {
    const want = al_bool((!(((lut >> (r & 63n)) & 1n) === 0n)));
    const u = (r ^ c);
    const got = (al_truthy(isUge) ? al_bool((u >= th)) : al_bool((u < th)));
    if (al_eq(want, got)) {
      return xaAirR9bmChk(al_wrap((r + 1n)), m, lut, c, th, isUge);
    } else {
      return null;
    }
  }
}

// local
function xaAirR9bmPop(r: bigint, m: bigint, lut: bigint, acc: bigint): bigint {
  if ((r > m)) {
    return acc;
  } else {
    return xaAirR9bmPop(al_wrap((r + 1n)), m, lut, ((!(((lut >> (r & 63n)) & 1n) === 0n)) ? al_wrap((acc + 1n)) : acc));
  }
}

// local
function xaAirR9bmFindC(c: bigint, m: bigint, lut: bigint, pop: bigint): unknown {
  if ((c > m)) {
    return null;
  } else {
    const thGe = al_wrap((al_wrap((m + 1n)) - pop));
    if (((thGe >= 1n) && (thGe <= m) && al_truthy(xaAirR9bmChk(0n, m, lut, c, thGe, true)))) {
      return [c, thGe, true];
    } else if (((pop >= 1n) && (pop <= m) && al_truthy(xaAirR9bmChk(0n, m, lut, c, pop, null)))) {
      return [c, pop, null];
    } else {
      return xaAirR9bmFindC(al_wrap((c + 1n)), m, lut, pop);
    }
  }
}

/** Returns `(cons nc add-is)` emitting either XOR-threshold (2-3 insts) or general shift-LUT (4 insts). */
export function xaAirR9bmEmit(x: unknown, mAll: bigint, lut: bigint, vt: unknown): unknown {
  const pow2m1 = (
    al_bool((mAll >= 1n)) &&
    (al_bool((mAll <= 30n)) && al_bool(((mAll & al_wrap((mAll + 1n))) === 0n)))
  );
  const pop = (al_truthy(pow2m1) ? xaAirR9bmPop(0n, mAll, lut, 0n) : 0n);
  const hit = (
    (al_truthy(pow2m1) && (pop >= 1n) && (pop <= mAll))
      ? xaAirR9bmFindC(0n, mAll, lut, pop)
      : null
  );
  const n1 = xaAirOptLoopFreshBlk("_r7bm_i_", "", 0n, vt, new Map());
  const tk1 = mapPut(new Map(), n1, true);
  if ((!(hit === null))) {
    const c = nth(0n, hit);
    const th = nth(1n, hit);
    const isUge = nth(2n, hit);
    const cop = (al_truthy(isUge) ? "l.uge" : "l.ult");
    if ((c === 0n)) {
      const nc = xaAirOptLoopFreshBlk("_r7bm_c_", "", 0n, vt, tk1);
      return cons(
        nc,
        [
          xaAirMkInst([[n1, "i64"]], "l.and", [[sym("var"), x], [sym("imm-i"), mAll]], null, null, null),
          xaAirMkInst([[nc, "b1"]], cop, [[sym("var"), n1], [sym("imm-i"), th]], null, null, null)
        ]
      );
    } else {
      const nx = xaAirOptLoopFreshBlk("_r7bm_x_", "", 0n, vt, tk1);
      const nc = xaAirOptLoopFreshBlk("_r7bm_c_", "", 0n, vt, mapPut(tk1, nx, true));
      return cons(
        nc,
        [
          xaAirMkInst([[n1, "i64"]], "l.and", [[sym("var"), x], [sym("imm-i"), mAll]], null, null, null),
          xaAirMkInst([[nx, "i64"]], "l.xor", [[sym("var"), n1], [sym("imm-i"), c]], null, null, null),
          xaAirMkInst([[nc, "b1"]], cop, [[sym("var"), nx], [sym("imm-i"), th]], null, null, null)
        ]
      );
    }
  } else {
    const n2 = xaAirOptLoopFreshBlk("_r7bm_s_", "", 0n, vt, tk1);
    const tk2 = mapPut(tk1, n2, true);
    const n3 = xaAirOptLoopFreshBlk("_r7bm_b_", "", 0n, vt, tk2);
    const tk3 = mapPut(tk2, n3, true);
    const nc = xaAirOptLoopFreshBlk("_r7bm_c_", "", 0n, vt, tk3);
    return cons(
      nc,
      [
        xaAirMkInst([[n1, "i64"]], "l.and", [[sym("var"), x], [sym("imm-i"), mAll]], null, null, null),
        xaAirMkInst([[n2, "i64"]], "l.shr", [[sym("imm-i"), lut], [sym("var"), n1]], null, null, null),
        xaAirMkInst([[n3, "i64"]], "l.and", [[sym("var"), n2], [sym("imm-i"), 1n]], null, null, null),
        xaAirMkInst([[nc, "b1"]], "l.ne", [[sym("var"), n3], [sym("imm-i"), 0n]], null, null, null)
      ]
    );
  }
}

// local
function xaAirR9tdPureOpP(op: unknown): unknown {
  return (
    al_equal(op, "l.add") ||
    (
      al_equal(op, "l.sub") ||
      (
        al_equal(op, "l.shl") ||
        (
          al_equal(op, "l.shr") ||
          (
            al_equal(op, "l.sar") ||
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
                      (
                        al_equal(op, "l.trunc") ||
                        (
                          al_equal(op, "l.val.bits") ||
                          (
                            al_equal(op, "l.fix.word") ||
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
                                            (al_equal(op, "l.ugt") || (al_equal(op, "l.uge") || al_equal(op, "l.select")))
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
function xaAirR9tdInstsOkP(iv: readonly unknown[], i: bigint, n: bigint): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const ds = xaAirInstDsts(ins);
    if ((al_truthy(xaAirR9tdPureOpP(op)) && pairp(ds) && (tail(ds) === null))) {
      return xaAirR9tdInstsOkP(iv, al_wrap((i + 1n)), n);
    } else {
      return null;
    }
  }
}

// local
function xaAirR9tdMarkExtArgs(as: unknown, b: bigint, dbM: unknown, extM: unknown): unknown {
  if ((as === null)) {
    return extM;
  } else {
    const a = head(as);
    const tg = xaAirVOpTag(a);
    if (al_eq(tg, sym("var"))) {
      const db = (dbM.get(xaAirVOpArg1(a)) ?? null);
      return xaAirR9tdMarkExtArgs(tail(as), b, dbM, (((!(db === null)) && (!(db === b))) ? mapPut(extM, db, true) : extM));
    } else if (al_eq(tg, sym("blk-ref"))) {
      return xaAirR9tdMarkExtArgs(xaAppendFast(xaAirVOpArg2(a), tail(as)), b, dbM, extM);
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirR9tdMarkExtArgs(cons(nth(2n, a), tail(as)), b, dbM, extM);
    } else {
      return xaAirR9tdMarkExtArgs(tail(as), b, dbM, extM);
    }
  }
}

/** Mark defining blocks of any SSA names referenced inside fact S-exprs (`len-of`, `len-lin`, etc.) when `db != b`. */
// local
function xaAirR9tdMarkExtFacts(stk: unknown, b: bigint, dbM: unknown, extM: unknown): unknown {
  if ((stk === null)) {
    return extM;
  } else {
    const x = head(stk);
    const r = tail(stk);
    if ((stringp(x) || (symbolp(x) && (!(x === null))))) {
      const db = (dbM.get((stringp(x) ? x : al_str(x))) ?? null);
      return xaAirR9tdMarkExtFacts(r, b, dbM, (((!(db === null)) && (!(db === b))) ? mapPut(extM, db, true) : extM));
    } else if (pairp(x)) {
      return xaAirR9tdMarkExtFacts(cons(head(x), cons(tail(x), r)), b, dbM, extM);
    } else {
      return xaAirR9tdMarkExtFacts(r, b, dbM, extM);
    }
  }
}

/** Mark defining blocks of any SSA names referenced inside block-parameter facts of block `b`. */
// local
function xaAirR9tdMarkExtPfacts(ps: unknown, b: bigint, dbM: unknown, extM: unknown): unknown {
  if ((ps === null)) {
    return extM;
  } else {
    return xaAirR9tdMarkExtPfacts(tail(ps), b, dbM, xaAirR9tdMarkExtFacts(xaAirVParamFacts(head(ps)), b, dbM, extM));
  }
}

// local
function xaAirR9tdMarkExtIv(iv: readonly unknown[], i: bigint, n: bigint, b: bigint, dbM: unknown, extM: unknown): unknown {
  if ((i >= n)) {
    return extM;
  } else {
    const ins = al_vec_ref(iv, i);
    const e1 = xaAirR9tdMarkExtArgs(xaAirInstArgs(ins), b, dbM, extM);
    const e2 = xaAirR9tdMarkExtFacts(xaAirInstFacts(ins), b, dbM, e1);
    return xaAirR9tdMarkExtIv(iv, al_wrap((i + 1n)), n, b, dbM, e2);
  }
}

// local
function xaAirR9tdExtBlks(blks: readonly unknown[], b: bigint, nb: bigint, dbM: unknown, extM: unknown): unknown {
  if ((b >= nb)) {
    return extM;
  } else {
    const blk = al_vec_ref(blks, b);
    const iv = xaAirBlkInsts(blk);
    const e0 = xaAirR9tdMarkExtPfacts(xaAirBlkParams(blk), b, dbM, extM);
    const e1 = xaAirR9tdMarkExtIv(iv, 0n, al_len(iv), b, dbM, e0);
    const tm = xaAirBlkTerm(blk);
    const e2 = ((tm === null) ? e1 : xaAirR9tdMarkExtArgs(xaAirTermArgs(tm), b, dbM, e1));
    return xaAirR9tdExtBlks(blks, al_wrap((b + 1n)), nb, dbM, e2);
  }
}

// local
function xaAirR9tdRpoPos(rpo: unknown, k: bigint, m: unknown): unknown {
  if ((rpo === null)) {
    return m;
  } else {
    return xaAirR9tdRpoPos(tail(rpo), al_wrap((k + 1n)), mapPut(m, head(rpo), k));
  }
}

// local
function xaAirR9tdLhRefP(ref: unknown, m: bigint, bi: unknown, blks: readonly unknown[], rpM: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(ref), sym("blk-ref"))))) {
    return null;
  } else {
    const ti = (bi.get(al_str(xaAirVOpArg1(ref))) ?? null);
    return (
      (!(ti === null))
        ? (
          (!(ti === m))
            ? al_or(
              xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(blks, ti)), "loop-header"),
              () => (
                al_bool(rpM.has(ti)) &&
                (al_bool(rpM.has(m)) && al_bool(((rpM.get(ti) ?? null) <= (rpM.get(m) ?? null))))
              )
            )
            : null
        )
        : null
    );
  }
}

// local
function xaAirR9tdTermOkP(tm: unknown, m: bigint, bi: unknown, blks: readonly unknown[], rpM: unknown): unknown {
  if ((tm === null)) {
    return null;
  } else {
    const top = al_str(xaAirTermOp(tm));
    const tas = xaAirTermArgs(tm);
    if ((al_equal(top, "jump") && (xaListLen(tas) === 1n))) {
      return xaAirR9tdLhRefP(nth(0n, tas), m, bi, blks, rpM);
    } else if ((al_equal(top, "br") &&
      (xaListLen(tas) === 3n) &&
      al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")) &&
      al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref")))) {
      const t1 = (bi.get(al_str(xaAirVOpArg1(nth(1n, tas)))) ?? null);
      const t2 = (bi.get(al_str(xaAirVOpArg1(nth(2n, tas)))) ?? null);
      return (
        (!(t1 === null))
          ? (
            (!(t2 === null))
              ? (
                (!(t1 === m))
                  ? (
                    (!(t2 === m))
                      ? al_or(
                        xaAirR9tdLhRefP(nth(1n, tas), m, bi, blks, rpM),
                        () => xaAirR9tdLhRefP(nth(2n, tas), m, bi, blks, rpM)
                      )
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      );
    } else if (al_equal(top, "ret")) {
      return true;
    } else {
      return null;
    }
  }
}

/** True when no block parameter name in `ps` is referenced by any relational fact in `frefs`. */
// local
function xaAirR9tdPsCleanP(ps: unknown, frefs: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if (frefs.has(xaAirVParamName(head(ps)))) {
    return null;
  } else {
    return xaAirR9tdPsCleanP(tail(ps), frefs);
  }
}

/** True when no single-dst instruction in `iv[i..n-1]` is referenced by any relational fact in `frefs`. */
// local
function xaAirR9tdIvCleanP(iv: readonly unknown[], i: bigint, n: bigint, frefs: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const d = xaAirR4OneDst(al_vec_ref(iv, i));
    if (((!(d === null)) && frefs.has(d))) {
      return null;
    } else {
      return xaAirR9tdIvCleanP(iv, al_wrap((i + 1n)), n, frefs);
    }
  }
}

// local
function xaAirR9tdBlkOkP(blks: readonly unknown[], b: bigint, bi: unknown, pc: unknown, it: unknown, extM: unknown, rpM: unknown, frefs: unknown): unknown {
  const blk = al_vec_ref(blks, b);
  const ats = xaAirBlkAttrs(blk);
  const iv = xaAirBlkInsts(blk);
  const ni = al_len(iv);
  const bnm = al_str(xaAirBlkName(blk));
  const pv = (pc.get(b) ?? null);
  return (
    (b > 0n)
      ? (
        (!(pv === null))
          ? (
            (pv >= 2n)
              ? (
                (!it.has(bnm))
                  ? (
                    (!extM.has(b))
                      ? (
                        (!(al_truthy(xaAirVHasAttrP(ats, "cold"))))
                          ? (
                            (!(al_truthy(xaAirVHasAttrP(ats, "pwf-cold"))))
                              ? (
                                (!(al_truthy(xaAirVHasAttrP(ats, "handler"))))
                                  ? (
                                    (!(al_truthy(xaAirVHasAttrP(ats, "loop-header"))))
                                      ? (
                                        (!(al_truthy(xaAirVHasAttrP(ats, "lv-avx2"))))
                                          ? (
                                            (!(al_truthy(xaAirVHasAttrP(ats, "lv-wdisp"))))
                                              ? (
                                                (!(al_truthy(xaAirVHasAttrP(ats, "lv-wfh"))))
                                                  ? (
                                                    (ni <= 3n)
                                                      ? (
                                                        al_truthy(xaAirR9tdPsCleanP(xaAirBlkParams(blk), frefs))
                                                          ? (
                                                            al_truthy(xaAirR9tdIvCleanP(iv, 0n, ni, frefs))
                                                              ? (
                                                                al_truthy(xaAirR9tdInstsOkP(iv, 0n, ni))
                                                                  ? xaAirR9tdTermOkP(xaAirBlkTerm(blk), b, bi, blks, rpM)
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

// local
function xaAirR9tdCollectPreds(blks: readonly unknown[], p: bigint, nb: bigint, m: bigint, mnm: string, np: bigint, bi: unknown, acc: unknown): unknown {
  if ((p >= nb)) {
    return reverse(acc);
  } else {
    const blk = al_vec_ref(blks, p);
    const ats = xaAirBlkAttrs(blk);
    const tm = xaAirBlkTerm(blk);
    if (((!(p === m)) &&
      (!(tm === null)) &&
      (!(al_truthy(xaAirVHasAttrP(ats, "cold")))) &&
      (!(al_truthy(xaAirVHasAttrP(ats, "pwf-cold")))) &&
      (!(al_truthy(xaAirVHasAttrP(ats, "handler")))) &&
      al_equal(al_str(xaAirTermOp(tm)), "jump") &&
      (xaListLen(xaAirTermArgs(tm)) === 1n) &&
      al_truthy((() => {
        const ref = head(xaAirTermArgs(tm));
        return (
          al_eq(xaAirVOpTag(ref), sym("blk-ref")) &&
          (al_equal(al_str(xaAirVOpArg1(ref)), mnm) && al_bool((xaListLen(xaAirVOpArg2(ref)) === np)))
        );
      })()))) {
      return xaAirR9tdCollectPreds(blks, al_wrap((p + 1n)), nb, m, mnm, np, bi, cons(p, acc));
    } else {
      return xaAirR9tdCollectPreds(blks, al_wrap((p + 1n)), nb, m, mnm, np, bi, acc);
    }
  }
}

// local
function xaAirR9tdBindPs(ps: unknown, args: unknown, sub: unknown): unknown {
  if (((ps === null) || (args === null))) {
    return sub;
  } else {
    return xaAirR9tdBindPs(tail(ps), tail(args), mapPut(sub, xaAirVParamName(head(ps)), head(args)));
  }
}

// local
function xaAirR9tdCloneIv(iv: readonly unknown[], i: bigint, n: bigint, pfx: string, sub: unknown, vt: unknown, tk: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return [reverse(acc), sub, tk];
  } else {
    const ins = al_vec_ref(iv, i);
    const d0 = head(xaAirInstDsts(ins));
    const dnm = xaAirVParamName(d0);
    const op = al_str(xaAirInstOp(ins));
    const nnm = xaAirOptLoopFreshBlk(pfx, dnm, 0n, vt, tk);
    const tk1 = mapPut(tk, nnm, true);
    const nas = xaAirOptSubstOps(xaAirInstArgs(ins), sub, null);
    const nats = (al_equal(op, "l.fix.word") ? xaAirInstAttrs(ins) : null);
    const ni = xaAirMkInst([[nnm, xaAirVDstType(d0)]], op, nas, null, xaAirInstSrc(ins), nats);
    return xaAirR9tdCloneIv(iv, al_wrap((i + 1n)), n, pfx, mapPut(sub, dnm, [sym("var"), nnm]), vt, tk1, cons(ni, acc));
  }
}

// local
function xaAirR9tdDupPreds(preds: unknown, blks: readonly unknown[], mblk: unknown, vt: unknown, tk: unknown, edits: unknown): unknown {
  if ((preds === null)) {
    return cons(edits, tk);
  } else {
    const p = head(preds);
    const pblk = al_vec_ref(blks, p);
    const ptm = xaAirBlkTerm(pblk);
    const jargs = xaAirVOpArg2(head(xaAirTermArgs(ptm)));
    const sub0 = xaAirR9tdBindPs(xaAirBlkParams(mblk), jargs, new Map());
    const miv = xaAirBlkInsts(mblk);
    const pfx = ("_r9td" + al_str(p) + "_");
    const cl = xaAirR9tdCloneIv(miv, 0n, al_len(miv), pfx, sub0, vt, tk, null);
    const cis = nth(0n, cl);
    const sub1 = nth(1n, cl);
    const tk1 = nth(2n, cl);
    const mtm = xaAirBlkTerm(mblk);
    const ntm = xaAirMkTerm(
      xaAirTermOp(mtm),
      xaAirOptSubstOps(xaAirTermArgs(mtm), sub1, null),
      xaAirTermSrc(mtm),
      xaAirTermAttrs(mtm)
    );
    const piv = xaAirBlkInsts(pblk);
    const niv = xaAirListToVec(xaAppendFast(reverse(xaAirOptGvnPrefix(piv, 0n, al_len(piv), null)), cis));
    const npblk = xaAirMkBlk(p, xaAirBlkName(pblk), xaAirBlkParams(pblk), niv, ntm, xaAirBlkAttrs(pblk));
    return xaAirR9tdDupPreds(tail(preds), blks, mblk, vt, tk1, mapPut(edits, p, npblk));
  }
}

// local
function xaAirR9tdFind(blks: readonly unknown[], b: bigint, nb: bigint, bi: unknown, pc: unknown, it: unknown, extM: unknown, rpM: unknown, frefs: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else if ((!(al_truthy(xaAirR9tdBlkOkP(blks, b, bi, pc, it, extM, rpM, frefs))))) {
    return xaAirR9tdFind(blks, al_wrap((b + 1n)), nb, bi, pc, it, extM, rpM, frefs);
  } else {
    const mblk = al_vec_ref(blks, b);
    const mnm = al_str(xaAirBlkName(mblk));
    const np = xaListLen(xaAirBlkParams(mblk));
    const preds = xaAirR9tdCollectPreds(blks, 0n, nb, b, mnm, np, bi, null);
    const k = xaListLen(preds);
    if (((k >= 2n) && (k <= 36n))) {
      return [b, preds];
    } else {
      return xaAirR9tdFind(blks, al_wrap((b + 1n)), nb, bi, pc, it, extM, rpM, frefs);
    }
  }
}

// local
function xaAirR9tdRounds(fn: unknown, rem: bigint): unknown {
  if ((rem <= 0n)) {
    return fn;
  } else {
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    if (((nb < 4n) || (!(al_truthy(xaAirR4NoRegP(blks, 0n, nb)))))) {
      return fn;
    } else {
      const bi = xaAirFnBlkidx(fn);
      const vt = xaAirFnValtbl(fn);
      const pri = xaAirOptBlksPri(blks, bi);
      const rpo = nth(1n, pri);
      const rpM = xaAirR9tdRpoPos(rpo, 0n, new Map());
      const pc = xaAirOptLDpPredCounts(blks, 0n, nb, bi, new Map());
      const it = xaAirDbpInstTgtsBlks(blks, 0n, nb, new Map());
      const dbM = xaAirR5caDefBlks(blks, 0n, nb, new Map());
      const extM = xaAirR9tdExtBlks(blks, 0n, nb, dbM, new Map());
      const frefs = xaAirUivFactRefs(fn, blks, 0n, nb, xaAirDbpMarkPfacts(xaAirFnParams(fn), new Map()));
      const hit = xaAirR9tdFind(blks, 1n, nb, bi, pc, it, extM, rpM, frefs);
      if ((hit === null)) {
        return fn;
      } else {
        const m = nth(0n, hit);
        const preds = nth(1n, hit);
        const mblk = al_vec_ref(blks, m);
        const dr = xaAirR9tdDupPreds(preds, blks, mblk, vt, new Map(), new Map());
        const nblks = xaAirR2ApplyEdits(blks, 0n, nb, head(dr), null);
        const f1 = xaAirOptLCfgDce(xaAirOptLFnCore(xaAirOptRebuildFn(fn, nblks)));
        return xaAirR9tdRounds(f1, al_wrap((rem - 1n)));
      }
    }
  }
}

export function xaAirOptR9TailDupFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    const f1 = xaAirR9tdRounds(fn, 4n);
    if (al_eq(f1, fn)) {
      return fn;
    } else {
      const __th_1 = f1;
      const __th_2 = xaAirOptR5UntagAffineFn(__th_1);
      const __th_3 = xaAirOptR4I32Sar3Fn(__th_2);
      const __th_4 = xaAirOptR5CastAddrFn(__th_3);
      return xaAirOptLCfgDce(__th_4);
    }
  }
}

// local
function xaAirR9umSimpleLeafP(node: unknown): unknown {
  return (al_eq(head(node), sym("imm")) || al_eq(head(node), sym("shl")));
}

// local
function xaAirR9umSimpleNodeP(node: unknown): unknown {
  if (al_eq(head(node), sym("imm"))) {
    return true;
  } else if (al_eq(head(node), sym("shl"))) {
    return true;
  } else if (al_eq(head(node), sym("bin"))) {
    return (al_truthy(xaAirR9umSimpleLeafP(nth(2n, node))) ? xaAirR9umSimpleLeafP(nth(3n, node)) : null);
  } else {
    return null;
  }
}

// local
function xaAirR9umArgOkP(a: unknown, swM: unknown, utM: unknown): unknown {
  const tg = xaAirVOpTag(a);
  if (al_eq(tg, sym("imm-i"))) {
    const k = xaAirVOpArg1(a);
    return (al_truthy(xaAirS3FixnumP(k)) ? al_bool(((k & 7n) === 0n)) : null);
  } else if (al_eq(tg, sym("var"))) {
    const v = xaAirVOpArg1(a);
    const w = (swM.get(v) ?? null);
    const nd = (utM.get(v) ?? null);
    return (
      (!(w === null))
        ? ((w <= 56n) ? ((!(nd === null)) ? xaAirR9umSimpleNodeP(nd) : null) : null)
        : null
    );
  } else {
    return null;
  }
}

// local
function xaAirR9umEmitLeaf(node: unknown, vt: unknown, tk: unknown): unknown {
  if (al_eq(head(node), sym("imm"))) {
    return [[sym("imm-i"), nth(1n, node)], null, tk];
  } else {
    const x = nth(1n, node);
    const k = nth(2n, node);
    if ((k === 3n)) {
      return [[sym("var"), x], null, tk];
    } else {
      const nv = xaAirOptLoopFreshBlk("_r9um_s_", "", 0n, vt, tk);
      const ins = xaAirMkInst(
        [[nv, "i64"]],
        "l.shl",
        [[sym("var"), x], [sym("imm-i"), al_wrap((k - 3n))]],
        null,
        null,
        null
      );
      return [[sym("var"), nv], [ins], mapPut(tk, nv, true)];
    }
  }
}

// local
function xaAirR9umEmitArg(a: unknown, utM: unknown, vt: unknown, tk: unknown): unknown {
  if (al_eq(xaAirVOpTag(a), sym("imm-i"))) {
    return [[sym("imm-i"), al_div(xaAirVOpArg1(a), 8n)], null, tk];
  } else {
    const nd = (utM.get(xaAirVOpArg1(a)) ?? null);
    if ((!(al_eq(head(nd), sym("bin"))))) {
      return xaAirR9umEmitLeaf(nd, vt, tk);
    } else {
      const e0 = xaAirR9umEmitLeaf(nth(2n, nd), vt, tk);
      const e1 = xaAirR9umEmitLeaf(nth(3n, nd), vt, nth(2n, e0));
      const nv = xaAirOptLoopFreshBlk("_r9um_b_", "", 0n, vt, nth(2n, e1));
      const ins = xaAirMkInst([[nv, "i64"]], nth(1n, nd), [nth(0n, e0), nth(0n, e1)], null, null, null);
      return [
        [sym("var"), nv],
        xaAppendFast(nth(1n, e0), xaAppendFast(nth(1n, e1), [ins])),
        mapPut(nth(2n, e1), nv, true)
      ];
    }
  }
}

// local
function xaAirR9umArgUsesP(as: unknown, pnm: string): unknown {
  if ((as === null)) {
    return null;
  } else {
    const a = head(as);
    const tg = xaAirVOpTag(a);
    if ((al_eq(tg, sym("var")) && al_equal(xaAirVOpArg1(a), pnm))) {
      return true;
    } else if (al_eq(tg, sym("blk-ref"))) {
      return xaAirR9umArgUsesP(xaAppendFast(xaAirVOpArg2(a), tail(as)), pnm);
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirR9umArgUsesP(cons(nth(2n, a), tail(as)), pnm);
    } else {
      return xaAirR9umArgUsesP(tail(as), pnm);
    }
  }
}

/** Scan all uses of `pnm`: returns `(list ok sar-cnt cold-blks-map)`. */
// local
function xaAirR9umScanUsesIv(iv: readonly unknown[], i: bigint, n: bigint, b: bigint, coldP: unknown, pnm: string, sc: bigint, cbM: unknown, frefs: unknown): unknown {
  if ((i >= n)) {
    return [true, sc, cbM];
  } else {
    const ins = al_vec_ref(iv, i);
    const as = xaAirInstArgs(ins);
    if ((!(al_truthy(xaAirR9umArgUsesP(as, pnm))))) {
      return xaAirR9umScanUsesIv(iv, al_wrap((i + 1n)), n, b, coldP, pnm, sc, cbM, frefs);
    } else {
      const op = al_str(xaAirInstOp(ins));
      const d = xaAirR4OneDst(ins);
      if ((al_equal(op, "l.sar") &&
        (xaListLen(as) === 2n) &&
        (!(d === null)) &&
        (xaAirInstFacts(ins) === null) &&
        (!frefs.has(d)) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
        al_equal(xaAirVOpArg1(nth(0n, as)), pnm) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
        al_equal(xaAirVOpArg1(nth(1n, as)), 3n))) {
        return xaAirR9umScanUsesIv(iv, al_wrap((i + 1n)), n, b, coldP, pnm, al_wrap((sc + 1n)), cbM, frefs);
      } else if ((al_truthy(coldP) &&
        (!(al_equal(op, "l.sar") &&
          (xaListLen(as) === 2n) &&
          (!(d === null)) &&
          (xaAirInstFacts(ins) === null) &&
          al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
          al_equal(xaAirVOpArg1(nth(0n, as)), pnm) &&
          al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
          al_equal(xaAirVOpArg1(nth(1n, as)), 3n))))) {
        return xaAirR9umScanUsesIv(iv, al_wrap((i + 1n)), n, b, coldP, pnm, sc, mapPut(cbM, b, true), frefs);
      } else {
        return [null, 0n, cbM];
      }
    }
  }
}

// local
function xaAirR9umScanUsesBlks(blks: readonly unknown[], b: bigint, nb: bigint, pnm: string, sc: bigint, cbM: unknown, frefs: unknown): unknown {
  if ((b >= nb)) {
    return [true, sc, cbM];
  } else {
    const blk = al_vec_ref(blks, b);
    const ats = xaAirBlkAttrs(blk);
    const coldP = al_or(xaAirVHasAttrP(ats, "cold"), () => xaAirVHasAttrP(ats, "pwf-cold"));
    const iv = xaAirBlkInsts(blk);
    const r = xaAirR9umScanUsesIv(iv, 0n, al_len(iv), b, coldP, pnm, sc, cbM, frefs);
    if ((!(al_truthy(nth(0n, r))))) {
      return r;
    } else {
      const tm = xaAirBlkTerm(blk);
      const tHit = ((!(tm === null)) ? xaAirR9umArgUsesP(xaAirTermArgs(tm), pnm) : null);
      if ((al_truthy(tHit) && (!al_truthy(coldP)))) {
        return [null, 0n, cbM];
      } else {
        return xaAirR9umScanUsesBlks(blks, al_wrap((b + 1n)), nb, pnm, nth(1n, r), (al_truthy(tHit) ? mapPut(nth(2n, r), b, true) : nth(2n, r)), frefs);
      }
    }
  }
}

// local
function xaAirR9umCheckRef(ref: unknown, mnm: string, pidx: bigint, swM: unknown, utM: unknown, ec: bigint): bigint {
  if ((al_eq(xaAirVOpTag(ref), sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(ref)), mnm))) {
    const jargs = xaAirVOpArg2(ref);
    if (((pidx < xaListLen(jargs)) && al_truthy(xaAirR9umArgOkP(nth(pidx, jargs), swM, utM)))) {
      return al_wrap((ec + 1n));
    } else {
      return -1n;
    }
  } else {
    return ec;
  }
}

// local
function xaAirR9umRefsBlkP(as: unknown, mnm: string): unknown {
  if ((as === null)) {
    return null;
  } else {
    const a = head(as);
    const tg = xaAirVOpTag(a);
    if ((al_eq(tg, sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(a)), mnm))) {
      return true;
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirR9umRefsBlkP(cons(nth(2n, a), tail(as)), mnm);
    } else {
      return xaAirR9umRefsBlkP(tail(as), mnm);
    }
  }
}

/**
 * Check ALL incoming edges to `mnm` across `blks`: returns edge count (> 0) if all OK, else -1.
 * Rejects self-edges (`b == mb`) and any non-jump/br terminator that mentions `mnm`.
 */
// local
function xaAirR9umCheckEdges(blks: readonly unknown[], b: bigint, nb: bigint, mb: bigint, mnm: string, pidx: bigint, swM: unknown, utM: unknown, ec: bigint): bigint {
  if ((b >= nb)) {
    return ec;
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blks, b));
    if ((tm === null)) {
      return xaAirR9umCheckEdges(blks, al_wrap((b + 1n)), nb, mb, mnm, pidx, swM, utM, ec);
    } else {
      const top = al_str(xaAirTermOp(tm));
      const tas = xaAirTermArgs(tm);
      if (((b === mb) && al_truthy(xaAirR9umRefsBlkP(tas, mnm)))) {
        return -1n;
      } else if ((al_equal(top, "jump") && (xaListLen(tas) === 1n))) {
        const e1 = xaAirR9umCheckRef(nth(0n, tas), mnm, pidx, swM, utM, ec);
        if ((e1 < 0n)) {
          return -1n;
        } else {
          return xaAirR9umCheckEdges(blks, al_wrap((b + 1n)), nb, mb, mnm, pidx, swM, utM, e1);
        }
      } else if ((al_equal(top, "br") && (xaListLen(tas) === 3n))) {
        const e1 = xaAirR9umCheckRef(nth(1n, tas), mnm, pidx, swM, utM, ec);
        const e2 = ((e1 < 0n) ? -1n : xaAirR9umCheckRef(nth(2n, tas), mnm, pidx, swM, utM, e1));
        if ((e2 < 0n)) {
          return -1n;
        } else {
          return xaAirR9umCheckEdges(blks, al_wrap((b + 1n)), nb, mb, mnm, pidx, swM, utM, e2);
        }
      } else if (al_truthy(xaAirR9umRefsBlkP(tas, mnm))) {
        return -1n;
      } else {
        return xaAirR9umCheckEdges(blks, al_wrap((b + 1n)), nb, mb, mnm, pidx, swM, utM, ec);
      }
    }
  }
}

// local
function xaAirR9umFindParam(ps: unknown, idx: bigint, b: bigint, mnm: string, blks: readonly unknown[], nb: bigint, swM: unknown, utM: unknown, frefs: unknown): unknown {
  if ((ps === null)) {
    return null;
  } else {
    const p = head(ps);
    const pnm = xaAirVParamName(p);
    const pty = al_str(xaAirVParamType(p));
    const pfs = xaAirVParamFacts(p);
    if ((al_equal(pty, "i64") && (pfs === null) && (!frefs.has(pnm)))) {
      const ec = xaAirR9umCheckEdges(blks, 0n, nb, b, mnm, idx, swM, utM, 0n);
      if ((ec >= 2n)) {
        const ur = xaAirR9umScanUsesBlks(blks, 0n, nb, pnm, 0n, new Map(), frefs);
        if ((al_truthy(nth(0n, ur)) && (nth(1n, ur) >= 1n))) {
          return [b, mnm, idx, pnm, nth(2n, ur)];
        } else {
          return xaAirR9umFindParam(tail(ps), al_wrap((idx + 1n)), b, mnm, blks, nb, swM, utM, frefs);
        }
      } else {
        return xaAirR9umFindParam(tail(ps), al_wrap((idx + 1n)), b, mnm, blks, nb, swM, utM, frefs);
      }
    } else {
      return xaAirR9umFindParam(tail(ps), al_wrap((idx + 1n)), b, mnm, blks, nb, swM, utM, frefs);
    }
  }
}

// local
function xaAirR9umFind(blks: readonly unknown[], b: bigint, nb: bigint, pc: unknown, it: unknown, swM: unknown, utM: unknown, frefs: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const blk = al_vec_ref(blks, b);
    const ats = xaAirBlkAttrs(blk);
    const bnm = al_str(xaAirBlkName(blk));
    const pv = (pc.get(b) ?? null);
    if (((b > 0n) &&
      (!(pv === null)) &&
      (pv >= 2n) &&
      (!it.has(bnm)) &&
      (!(al_truthy(xaAirVHasAttrP(ats, "handler")))) &&
      (!(al_truthy(xaAirVHasAttrP(ats, "loop-header")))) &&
      pairp(xaAirBlkParams(blk)))) {
      const hit = xaAirR9umFindParam(xaAirBlkParams(blk), 0n, b, bnm, blks, nb, swM, utM, frefs);
      if ((!(hit === null))) {
        return hit;
      } else {
        return xaAirR9umFind(blks, al_wrap((b + 1n)), nb, pc, it, swM, utM, frefs);
      }
    } else {
      return xaAirR9umFind(blks, al_wrap((b + 1n)), nb, pc, it, swM, utM, frefs);
    }
  }
}

// local
function xaAirR9umSetNth(xs: unknown, i: bigint, nv: unknown, k: bigint, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaAirR9umSetNth(tail(xs), i, nv, al_wrap((k + 1n)), cons(((k === i) ? nv : head(xs)), acc));
  }
}

// local
function xaAirR9umRwRef(ref: unknown, mnm: string, pidx: bigint, utM: unknown, vt: unknown, tk: unknown): unknown {
  if ((al_eq(xaAirVOpTag(ref), sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(ref)), mnm))) {
    const jargs = xaAirVOpArg2(ref);
    const em = xaAirR9umEmitArg(nth(pidx, jargs), utM, vt, tk);
    const nj = xaAirR9umSetNth(jargs, pidx, nth(0n, em), 0n, null);
    return [[sym("blk-ref"), xaAirVOpArg1(ref), nj], nth(1n, em), nth(2n, em)];
  } else {
    return [ref, null, tk];
  }
}

// local
function xaAirR9umRwSarIv(iv: readonly unknown[], i: bigint, n: bigint, pnm: string, subM: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return cons(xaAirListToVec(reverse(acc)), subM);
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const d = xaAirR4OneDst(ins);
    if (((!(d === null)) &&
      (xaAirInstFacts(ins) === null) &&
      al_equal(op, "l.sar") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, as)), pnm) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), 3n))) {
      return xaAirR9umRwSarIv(iv, al_wrap((i + 1n)), n, pnm, mapPut(subM, d, [sym("var"), pnm]), acc);
    } else {
      return xaAirR9umRwSarIv(iv, al_wrap((i + 1n)), n, pnm, subM, cons(ins, acc));
    }
  }
}

// local
function xaAirR9umRwBlks(blks: readonly unknown[], b: bigint, nb: bigint, mnm: string, pidx: bigint, pnm: string, cbM: unknown, utM: unknown, vt: unknown, tk: unknown, subM: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return cons(xaAirListToVec(reverse(acc)), subM);
  } else {
    const blk = al_vec_ref(blks, b);
    const iv0 = xaAirBlkInsts(blk);
    const sr = xaAirR9umRwSarIv(iv0, 0n, al_len(iv0), pnm, subM, null);
    const iv1 = head(sr);
    const sub1 = tail(sr);
    const tm0 = xaAirBlkTerm(blk);
    const er = (
      (tm0 === null)
        ? [tm0, null, tk]
        : (() => {
          const top = al_str(xaAirTermOp(tm0));
          const tas = xaAirTermArgs(tm0);
          if ((al_equal(top, "jump") && (xaListLen(tas) === 1n))) {
            const r0 = xaAirR9umRwRef(nth(0n, tas), mnm, pidx, utM, vt, tk);
            return [xaAirMkTerm(top, [nth(0n, r0)], xaAirTermSrc(tm0), xaAirTermAttrs(tm0)), nth(1n, r0), nth(2n, r0)];
          } else if ((al_equal(top, "br") && (xaListLen(tas) === 3n))) {
            const r1 = xaAirR9umRwRef(nth(1n, tas), mnm, pidx, utM, vt, tk);
            const r2 = xaAirR9umRwRef(nth(2n, tas), mnm, pidx, utM, vt, nth(2n, r1));
            return [
              xaAirMkTerm(top, [nth(0n, tas), nth(0n, r1), nth(0n, r2)], xaAirTermSrc(tm0), xaAirTermAttrs(tm0)),
              xaAppendFast(nth(1n, r1), nth(1n, r2)),
              nth(2n, r2)
            ];
          } else {
            return [tm0, null, tk];
          }
        })()
    );
    const tm1 = nth(0n, er);
    const addEnd = nth(1n, er);
    const tk1 = nth(2n, er);
    const iv2 = (
      (addEnd === null)
        ? iv1
        : xaAirListToVec(xaAppendFast(reverse(xaAirOptGvnPrefix(iv1, 0n, al_len(iv1), null)), addEnd))
    );
    if ((!cbM.has(b))) {
      return xaAirR9umRwBlks(blks, al_wrap((b + 1n)), nb, mnm, pidx, pnm, cbM, utM, vt, tk1, sub1, cons(xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), iv2, tm1, xaAirBlkAttrs(blk)), acc));
    } else {
      const rt = xaAirOptLoopFreshBlk("_r9um_rt_", "", 0n, vt, tk1);
      const tk2 = mapPut(tk1, rt, true);
      const csub = mapPut(new Map(), pnm, [sym("var"), rt]);
      const rti = xaAirMkInst([[rt, "i64"]], "l.shl", [[sym("var"), pnm], [sym("imm-i"), 3n]], null, null, null);
      const iv3 = xaAirR2rlSubInsts(iv2, csub);
      const iv4 = xaAirListToVec(cons(rti, reverse(xaAirOptGvnPrefix(iv3, 0n, al_len(iv3), null))));
      const tm2 = (
        (tm1 === null)
          ? null
          : xaAirMkTerm(
            xaAirTermOp(tm1),
            xaAirOptSubstOps(xaAirTermArgs(tm1), csub, null),
            xaAirTermSrc(tm1),
            xaAirTermAttrs(tm1)
          )
      );
      return xaAirR9umRwBlks(blks, al_wrap((b + 1n)), nb, mnm, pidx, pnm, cbM, utM, vt, tk2, sub1, cons(xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), iv4, tm2, xaAirBlkAttrs(blk)), acc));
    }
  }
}

// local
function xaAirR9umRounds(fn: unknown, rem: bigint): unknown {
  if ((rem <= 0n)) {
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
      const rpo = nth(1n, pri);
      if ((!(xaListLen(rpo) === nb))) {
        return fn;
      } else {
        const pc = xaAirOptLDpPredCounts(blks, 0n, nb, bi, new Map());
        const it = xaAirDbpInstTgtsBlks(blks, 0n, nb, new Map());
        const sc = xaAirR5uaScanRpo(rpo, blks, vt, new Map(), new Map(), new Map(), new Map());
        const swM = nth(0n, sc);
        const utM = nth(1n, sc);
        const frefs = xaAirUivFactRefs(fn, blks, 0n, nb, xaAirDbpMarkPfacts(xaAirFnParams(fn), new Map()));
        const hit = xaAirR9umFind(blks, 1n, nb, pc, it, swM, utM, frefs);
        if ((hit === null)) {
          return fn;
        } else {
          const mnm = nth(1n, hit);
          const pidx = nth(2n, hit);
          const pnm = nth(3n, hit);
          const cbM = nth(4n, hit);
          const rr = xaAirR9umRwBlks(blks, 0n, nb, mnm, pidx, pnm, cbM, utM, vt, new Map(), new Map(), null);
          const b1 = head(rr);
          const subM = tail(rr);
          const b2 = ((al_len(subM) === 0n) ? b1 : xaAirR5SubBlks(b1, 0n, nb, subM, null));
          const f1 = xaAirOptLCfgDce(xaAirOptLFnCore(xaAirOptRebuildFn(fn, b2)));
          return xaAirR9umRounds(f1, al_wrap((rem - 1n)));
        }
      }
    }
  }
}

export function xaAirOptR9UntagMparamFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    return xaAirR9umRounds(fn, 6n);
  }
}

// local
function xaAirR9lfScanAddIv(iv: readonly unknown[], i: bigint, n: bigint, am: unknown): unknown {
  if ((i >= n)) {
    return am;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const d = xaAirR4OneDst(ins);
    if (((!(d === null)) && al_equal(op, "l.add") && (xaListLen(as) === 2n))) {
      const a0 = nth(0n, as);
      const a1 = nth(1n, as);
      const k = ((al_eq(xaAirVOpTag(a0), sym("var")) &&
        al_eq(xaAirVOpTag(a1), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(a1)))) ? xaAirVOpArg1(a1) : ((al_eq(xaAirVOpTag(a1), sym("var")) &&
        al_eq(xaAirVOpTag(a0), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(a0)))) ? xaAirVOpArg1(a0) : 0n));
      return xaAirR9lfScanAddIv(iv, al_wrap((i + 1n)), n, (((!(k === 0n)) && (k >= -268435456n) && (k <= 268435455n)) ? mapPut(am, d, k) : am));
    } else {
      return xaAirR9lfScanAddIv(iv, al_wrap((i + 1n)), n, am);
    }
  }
}

// local
function xaAirR9lfScanAddBlks(blks: readonly unknown[], b: bigint, nb: bigint, am: unknown): unknown {
  if ((b >= nb)) {
    return am;
  } else {
    const iv = xaAirBlkInsts(al_vec_ref(blks, b));
    return xaAirR9lfScanAddBlks(blks, al_wrap((b + 1n)), nb, xaAirR9lfScanAddIv(iv, 0n, al_len(iv), am));
  }
}

// local
function xaAirR9lfFind(blks: readonly unknown[], b: bigint, nb: bigint, bi: unknown, pc: unknown, it: unknown, ucM: unknown, am: unknown, frefs: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const blk = al_vec_ref(blks, b);
    const bats = xaAirBlkAttrs(blk);
    const tm = xaAirBlkTerm(blk);
    if (((tm === null) ||
      al_truthy(xaAirVHasAttrP(bats, "cold")) ||
      al_truthy(xaAirVHasAttrP(bats, "pwf-cold")) ||
      (!(al_equal(al_str(xaAirTermOp(tm)), "br"))) ||
      (!(xaListLen(xaAirTermArgs(tm)) === 3n)))) {
      return xaAirR9lfFind(blks, al_wrap((b + 1n)), nb, bi, pc, it, ucM, am, frefs);
    } else {
      const tas = xaAirTermArgs(tm);
      const tr = nth(1n, tas);
      const fr = nth(2n, tas);
      if ((!(al_eq(xaAirVOpTag(tr), sym("blk-ref")) &&
        al_eq(xaAirVOpTag(fr), sym("blk-ref")) &&
        (xaListLen(xaAirVOpArg2(tr)) === 1n) &&
        (xaAirVOpArg2(fr) === null)))) {
        return xaAirR9lfFind(blks, al_wrap((b + 1n)), nb, bi, pc, it, ucM, am, frefs);
      } else {
        const idxOp = head(xaAirVOpArg2(tr));
        const fnm = al_str(xaAirVOpArg1(tr));
        const snm = al_str(xaAirVOpArg1(fr));
        const fi = (bi.get(fnm) ?? null);
        const si = (bi.get(snm) ?? null);
        if (((!(al_eq(xaAirVOpTag(idxOp), sym("var")))) ||
          (!am.has(xaAirVOpArg1(idxOp))) ||
          (fi === null) ||
          (si === null) ||
          (!(si === al_wrap((b + 1n)))) ||
          (!(fi === al_wrap((b + 2n)))) ||
          (!(al_equal((pc.get(fi) ?? null), 2n))) ||
          (!(al_equal((pc.get(si) ?? null), 1n))) ||
          it.has(fnm) ||
          it.has(snm))) {
          return xaAirR9lfFind(blks, al_wrap((b + 1n)), nb, bi, pc, it, ucM, am, frefs);
        } else {
          const fblk = al_vec_ref(blks, fi);
          const sblk = al_vec_ref(blks, si);
          const fats = xaAirBlkAttrs(fblk);
          const sats = xaAirBlkAttrs(sblk);
          const fps = xaAirBlkParams(fblk);
          const fiv = xaAirBlkInsts(fblk);
          const stm = xaAirBlkTerm(sblk);
          if ((al_truthy(xaAirVHasAttrP(sats, "cold")) &&
            (!(al_truthy(xaAirVHasAttrP(fats, "cold")))) &&
            (!(al_truthy(xaAirVHasAttrP(fats, "pwf-cold")))) &&
            (!(al_truthy(xaAirVHasAttrP(fats, "loop-header")))) &&
            (!(al_truthy(xaAirVHasAttrP(fats, "handler")))) &&
            (!(al_truthy(xaAirVHasAttrP(fats, "lv-avx2")))) &&
            (!(al_truthy(xaAirVHasAttrP(fats, "lv-wdisp")))) &&
            (!(al_truthy(xaAirVHasAttrP(fats, "lv-wfh")))) &&
            (!(al_truthy(xaAirVHasAttrP(sats, "handler")))) &&
            (xaListLen(fps) === 1n) &&
            al_equal(al_str(xaAirVParamType(head(fps))), "i64") &&
            (xaAirVParamFacts(head(fps)) === null) &&
            (!frefs.has(xaAirVParamName(head(fps)))) &&
            (al_len(fiv) >= 1n) &&
            (!(stm === null)) &&
            al_equal(al_str(xaAirTermOp(stm)), "br") &&
            (xaListLen(xaAirTermArgs(stm)) === 3n) &&
            al_truthy((() => {
              const str1 = nth(1n, xaAirTermArgs(stm));
              const str2 = nth(2n, xaAirTermArgs(stm));
              return (
                al_eq(xaAirVOpTag(str1), sym("blk-ref")) &&
                (
                  al_equal(al_str(xaAirVOpArg1(str1)), fnm) &&
                  (
                    al_bool((xaListLen(xaAirVOpArg2(str1)) === 1n)) &&
                    al_bool((!(al_eq(xaAirVOpTag(str2), sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(str2)), fnm))))
                  )
                )
              );
            })()) &&
            al_truthy((() => {
              const pnm = xaAirVParamName(head(fps));
              const ld = al_vec_ref(fiv, 0n);
              const las = xaAirInstArgs(ld);
              const ldst = xaAirR4OneDst(ld);
              return (
                (!(ldst === null))
                  ? (
                    (xaAirInstFacts(ld) === null)
                      ? (
                        al_equal(al_str(xaAirInstOp(ld)), "l.loadx")
                          ? (
                            (xaListLen(las) === 5n)
                              ? (
                                al_equal((ucM.get(pnm) ?? null), 1n)
                                  ? (
                                    al_eq(xaAirVOpTag(nth(2n, las)), sym("var"))
                                      ? (
                                        al_equal(xaAirVOpArg1(nth(2n, las)), pnm)
                                          ? (
                                            (!(al_eq(xaAirVOpTag(nth(1n, las)), sym("var")) && al_equal(xaAirVOpArg1(nth(1n, las)), pnm)))
                                              ? (
                                                al_eq(xaAirVOpTag(nth(3n, las)), sym("imm-i"))
                                                  ? (
                                                    al_eq(xaAirVOpTag(nth(4n, las)), sym("imm-i"))
                                                      ? (() => {
                                                        const sc = xaAirVOpArg1(nth(3n, las));
                                                        const d0 = xaAirVOpArg1(nth(4n, las));
                                                        const k = (am.get(xaAirVOpArg1(idxOp)) ?? null);
                                                        const d2 = al_wrap((d0 + al_wrap((k * sc))));
                                                        return (
                                                          (
                                                            al_bool((sc === 1n)) ||
                                                            (al_bool((sc === 2n)) || (al_bool((sc === 4n)) || al_bool((sc === 8n))))
                                                          ) &&
                                                          (al_bool((d2 >= -2147483648n)) && al_bool((d2 <= 2147483647n)))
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
            })()))) {
            const ld = al_vec_ref(fiv, 0n);
            const ldst = xaAirR4OneDst(ld);
            const hasSx = (
              (al_len(fiv) >= 2n)
                ? (
                  al_equal((ucM.get(ldst) ?? null), 1n)
                    ? (
                      (!frefs.has(ldst))
                        ? (() => {
                          const s1 = al_vec_ref(fiv, 1n);
                          const sas = xaAirInstArgs(s1);
                          return (
                            al_bool((!(xaAirR4OneDst(s1) === null))) &&
                            (
                              al_bool((xaAirInstFacts(s1) === null)) &&
                              (
                                (al_equal(al_str(xaAirInstOp(s1)), "l.sext") || al_equal(al_str(xaAirInstOp(s1)), "l.zext")) &&
                                (
                                  al_bool((xaListLen(sas) === 2n)) &&
                                  (al_eq(xaAirVOpTag(nth(1n, sas)), sym("var")) && al_equal(xaAirVOpArg1(nth(1n, sas)), ldst))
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
            );
            return [b, fi, si, idxOp, hasSx];
          } else {
            return xaAirR9lfFind(blks, al_wrap((b + 1n)), nb, bi, pc, it, ucM, am, frefs);
          }
        }
      }
    }
  }
}

// local
function xaAirR9lfRounds(fn: unknown, rem: bigint): unknown {
  if ((rem <= 0n)) {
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
      const ucM = xaAirR5UcBlks(blks, 0n, nb, new Map());
      const am = xaAirR9lfScanAddBlks(blks, 0n, nb, new Map());
      const frefs = xaAirUivFactRefs(fn, blks, 0n, nb, xaAirDbpMarkPfacts(xaAirFnParams(fn), new Map()));
      const hit = xaAirR9lfFind(blks, 0n, nb, bi, pc, it, ucM, am, frefs);
      if ((hit === null)) {
        return fn;
      } else {
        const b = nth(0n, hit);
        const fi = nth(1n, hit);
        const si = nth(2n, hit);
        const idxOp = nth(3n, hit);
        const hasSx = nth(4n, hit);
        const bblk = al_vec_ref(blks, b);
        const fblk = al_vec_ref(blks, fi);
        const sblk = al_vec_ref(blks, si);
        const fnm = al_str(xaAirBlkName(fblk));
        const fiv = xaAirBlkInsts(fblk);
        const ld = al_vec_ref(fiv, 0n);
        const ld0 = head(xaAirInstDsts(ld));
        const vty0 = xaAirVDstType(ld0);
        const las = xaAirInstArgs(ld);
        const sx = (al_truthy(hasSx) ? al_vec_ref(fiv, 1n) : null);
        const outD0 = (al_truthy(hasSx) ? head(xaAirInstDsts(sx)) : ld0);
        const outNm = xaAirVParamName(outD0);
        const outTy = xaAirVDstType(outD0);
        const stm = xaAirBlkTerm(sblk);
        const stas = xaAirTermArgs(stm);
        const idx2Op = head(xaAirVOpArg2(nth(1n, stas)));
        const btm = xaAirBlkTerm(bblk);
        const btas = xaAirTermArgs(btm);
        const ffnm = xaAirOptLoopFreshBlk("_r9lf_f_", fnm, 0n, bi, new Map());
        const sonm = xaAirOptLoopFreshBlk("_r9lf_s_", fnm, 0n, bi, mapPut(new Map(), ffnm, true));
        const vf = xaAirOptLoopFreshBlk("_r9lv_f_", "", 0n, vt, new Map());
        const tk1 = mapPut(new Map(), vf, true);
        const vs = xaAirOptLoopFreshBlk("_r9lv_s_", "", 0n, vt, tk1);
        const tk2 = mapPut(tk1, vs, true);
        const xf = (al_truthy(hasSx) ? xaAirOptLoopFreshBlk("_r9lx_f_", "", 0n, vt, tk2) : vf);
        const tk3 = (al_truthy(hasSx) ? mapPut(tk2, xf, true) : tk2);
        const xs = (al_truthy(hasSx) ? xaAirOptLoopFreshBlk("_r9lx_s_", "", 0n, vt, tk3) : vs);
        const ldf = xaAirMkInst(
          [[vf, vty0]],
          "l.loadx",
          [nth(0n, las), nth(1n, las), idxOp, nth(3n, las), nth(4n, las)],
          null,
          xaAirInstSrc(ld),
          xaAirInstAttrs(ld)
        );
        const lds = xaAirMkInst(
          [[vs, vty0]],
          "l.loadx",
          [nth(0n, las), nth(1n, las), idx2Op, nth(3n, las), nth(4n, las)],
          null,
          xaAirInstSrc(ld),
          xaAirInstAttrs(ld)
        );
        const ffIs = (
          al_truthy(hasSx)
            ? [
              ldf,
              xaAirMkInst(
                [[xf, outTy]],
                xaAirInstOp(sx),
                [nth(0n, xaAirInstArgs(sx)), [sym("var"), vf]],
                null,
                xaAirInstSrc(sx),
                xaAirInstAttrs(sx)
              )
            ]
            : [ldf]
        );
        const soIs = (
          al_truthy(hasSx)
            ? [
              lds,
              xaAirMkInst(
                [[xs, outTy]],
                xaAirInstOp(sx),
                [nth(0n, xaAirInstArgs(sx)), [sym("var"), vs]],
                null,
                xaAirInstSrc(sx),
                xaAirInstAttrs(sx)
              )
            ]
            : [lds]
        );
        const nbtm = xaAirMkTerm(
          "br",
          [nth(0n, btas), [sym("blk-ref"), ffnm, null], nth(2n, btas)],
          xaAirTermSrc(btm),
          xaAirTermAttrs(btm)
        );
        const nstm = xaAirMkTerm(
          "br",
          [nth(0n, stas), [sym("blk-ref"), sonm, null], nth(2n, stas)],
          xaAirTermSrc(stm),
          xaAirTermAttrs(stm)
        );
        const nbblk = xaAirMkBlk(
          b,
          xaAirBlkName(bblk),
          xaAirBlkParams(bblk),
          xaAirBlkInsts(bblk),
          nbtm,
          xaAirBlkAttrs(bblk)
        );
        const nsblk = xaAirMkBlk(
          nb,
          xaAirBlkName(sblk),
          xaAirBlkParams(sblk),
          xaAirBlkInsts(sblk),
          nstm,
          xaAirBlkAttrs(sblk)
        );
        const dropK = (al_truthy(hasSx) ? 2n : 1n);
        const nfiv = xaAirListToVec(reverse(xaAirOptGvnPrefix(fiv, dropK, al_len(fiv), null)));
        const nfblk = xaAirMkBlk(
          fi,
          xaAirBlkName(fblk),
          [[outNm, outTy, null]],
          nfiv,
          xaAirBlkTerm(fblk),
          xaAirBlkAttrs(fblk)
        );
        const ffblk = xaAirMkBlk(
          si,
          ffnm,
          null,
          xaAirListToVec(ffIs),
          xaAirMkTerm("jump", [[sym("blk-ref"), fnm, [[sym("var"), xf]]]], xaAirInstSrc(ld), null),
          null
        );
        const soblk = xaAirMkBlk(
          al_wrap((nb + 1n)),
          sonm,
          null,
          xaAirListToVec(soIs),
          xaAirMkTerm("jump", [[sym("blk-ref"), fnm, [[sym("var"), xs]]]], xaAirInstSrc(ld), null),
          xaAirBlkAttrs(sblk)
        );
        const eds = mapPut(mapPut(mapPut(new Map(), b, nbblk), fi, nfblk), si, ffblk);
        const b1 = xaAirR2ApplyEdits(blks, 0n, nb, eds, null);
        const b2 = xaAirListToVec(xaAppendFast(reverse(xaAirOptGvnPrefix(b1, 0n, nb, null)), [nsblk, soblk]));
        return xaAirR9lfRounds(xaAirOptRebuildFn(fn, b2), al_wrap((rem - 1n)));
      }
    }
  }
}

export function xaAirOptR9LoadxFastFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    return xaAirR9lfRounds(fn, 64n);
  }
}

// local
function xaAirR9alEscOps(ops: unknown, skip0: unknown, m: unknown): unknown {
  if ((ops === null)) {
    return m;
  } else {
    const a = head(ops);
    const tg = xaAirVOpTag(a);
    if (al_truthy(skip0)) {
      return xaAirR9alEscOps(tail(ops), null, m);
    } else if (al_eq(tg, sym("imm-sym"))) {
      const s = al_str(xaAirVOpArg1(a));
      const pt = xaAirWproofPartner(s);
      const m1 = mapPut(m, s, true);
      return xaAirR9alEscOps(tail(ops), null, ((pt === null) ? m1 : mapPut(m1, pt, true)));
    } else if (al_eq(tg, sym("blk-ref"))) {
      return xaAirR9alEscOps(xaAppendFast(xaAirVOpArg2(a), tail(ops)), null, m);
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirR9alEscOps(cons(nth(2n, a), tail(ops)), null, m);
    } else {
      return xaAirR9alEscOps(tail(ops), null, m);
    }
  }
}

// local
function xaAirR9alEscIv(iv: readonly unknown[], i: bigint, n: bigint, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const isDc = (al_equal(op, "call") && (pairp(as) && al_eq(xaAirVOpTag(head(as)), sym("imm-sym"))));
    return xaAirR9alEscIv(iv, al_wrap((i + 1n)), n, xaAirR9alEscOps(as, isDc, m));
  }
}

// local
function xaAirR9alEscBlks(blks: readonly unknown[], b: bigint, nb: bigint, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    const blk = al_vec_ref(blks, b);
    const iv = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const m1 = xaAirR9alEscIv(iv, 0n, al_len(iv), m);
    const m2 = (
      (tm === null)
        ? m1
        : (() => {
          const top = al_str(xaAirTermOp(tm));
          const tas = xaAirTermArgs(tm);
          const isDt = (al_equal(top, "tailcall") && (pairp(tas) && al_eq(xaAirVOpTag(head(tas)), sym("imm-sym"))));
          return xaAirR9alEscOps(tas, isDt, m1);
        })()
    );
    return xaAirR9alEscBlks(blks, al_wrap((b + 1n)), nb, m2);
  }
}

// local
function xaAirR9alEscFns(fns: unknown, m: unknown): unknown {
  if ((fns === null)) {
    return m;
  } else {
    const fn = head(fns);
    const blks = xaAirFnBlocks(fn);
    return xaAirR9alEscFns(tail(fns), xaAirR9alEscBlks(blks, 0n, al_len(blks), m));
  }
}

/** Extract integer `N` (`0 <= N <= 1048576`) from `(len-is N)` in fact list `fs`, else `-1`. */
// local
function xaAirR9alLenVal(fs: unknown): bigint {
  if ((fs === null)) {
    return -1n;
  } else if ((pairp(head(fs)) &&
    al_equal(al_str(head(head(fs))), "len-is") &&
    pairp(tail(head(fs))) &&
    al_truthy(xaAirS3FixnumP(nth(1n, head(fs)))) &&
    (nth(1n, head(fs)) >= 0n) &&
    (nth(1n, head(fs)) <= 1048576n))) {
    return nth(1n, head(fs));
  } else {
    return xaAirR9alLenVal(tail(fs));
  }
}

// local
function xaAirR9alMerge(accM: unknown, cnm: string, lv: bigint): unknown {
  const old = (accM.get(cnm) ?? null);
  if ((old === null)) {
    return mapPut(accM, cnm, ((lv >= 0n) ? lv : -2n));
  } else if ((old < 0n)) {
    return accM;
  } else if ((old === lv)) {
    return accM;
  } else {
    return mapPut(accM, cnm, -2n);
  }
}

// local
function xaAirR9alScanCall(caller: string, p0nm: string, as: unknown, vt: unknown, accM: unknown): unknown {
  if (((as === null) || (!(al_eq(xaAirVOpTag(head(as)), sym("imm-sym")))) || (tail(as) === null))) {
    return accM;
  } else {
    const cnm = al_str(xaAirVOpArg1(head(as)));
    const a0 = nth(1n, as);
    if ((al_equal(cnm, caller) &&
      al_eq(xaAirVOpTag(a0), sym("var")) &&
      al_equal(xaAirVOpArg1(a0), p0nm))) {
      return accM;
    } else {
      const lv = (
        al_eq(xaAirVOpTag(a0), sym("var"))
          ? xaAirR9alLenVal(xaAirVValFacts(xaAirVOpArg1(a0), vt))
          : -1n
      );
      return xaAirR9alMerge(accM, cnm, lv);
    }
  }
}

// local
function xaAirR9alScanIv(iv: readonly unknown[], i: bigint, n: bigint, caller: string, p0nm: string, vt: unknown, accM: unknown): unknown {
  if ((i >= n)) {
    return accM;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    return xaAirR9alScanIv(iv, al_wrap((i + 1n)), n, caller, p0nm, vt, (al_equal(op, "call") ? xaAirR9alScanCall(caller, p0nm, xaAirInstArgs(ins), vt, accM) : accM));
  }
}

// local
function xaAirR9alScanBlks(blks: readonly unknown[], b: bigint, nb: bigint, caller: string, p0nm: string, vt: unknown, accM: unknown): unknown {
  if ((b >= nb)) {
    return accM;
  } else {
    const blk = al_vec_ref(blks, b);
    const iv = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const m1 = xaAirR9alScanIv(iv, 0n, al_len(iv), caller, p0nm, vt, accM);
    const m2 = (
      ((!(tm === null)) && al_equal(al_str(xaAirTermOp(tm)), "tailcall"))
        ? xaAirR9alScanCall(caller, p0nm, xaAirTermArgs(tm), vt, m1)
        : m1
    );
    return xaAirR9alScanBlks(blks, al_wrap((b + 1n)), nb, caller, p0nm, vt, m2);
  }
}

// local
function xaAirR9alScanFns(fns: unknown, deadM: unknown, accM: unknown): unknown {
  if ((fns === null)) {
    return accM;
  } else {
    const fn = head(fns);
    const nm = al_str(xaAirFnName(fn));
    if (deadM.has(nm)) {
      return xaAirR9alScanFns(tail(fns), deadM, accM);
    } else {
      const ps = xaAirFnParams(fn);
      const p0nm = (pairp(ps) ? xaAirVParamName(head(ps)) : "");
      const blks = xaAirFnBlocks(fn);
      return xaAirR9alScanFns(tail(fns), deadM, xaAirR9alScanBlks(blks, 0n, al_len(blks), nm, p0nm, xaAirFnValtbl(fn), accM));
    }
  }
}

/**
 * Eligible callee: `__pwf` twin in `ptw-m` (`xa-air-r3-ptw-twins-map` maps `<base>__pwf -> t` ONLY for
 * verifier-backed `mod-local`/`closed-world` non-`entry` non-`ffi-export` twins) OR `private`/`mod-local`/`closed-world`
 * non-`entry` non-`ffi-export`, NOT escaped, param 0 has typed-vec `kind` fact and no existing `len-is` fact, and `b0`
 * has 0 incoming CFG edges (`pc[0] <= 2`) or param 0 is unchanged across every backedge to `b0`.
 */
// local
function xaAirR9alApplyFn(fn: unknown, lv: bigint): unknown {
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
      const pc = xaAirOptLDpPredCounts(blks, 0n, nb, xaAirFnBlkidx(fn), new Map());
      const it = xaAirDbpInstTgtsBlks(blks, 0n, nb, new Map());
      const b0nm = al_str(xaAirBlkName(b0));
      const p0nm = xaAirVParamName(p0);
      if ((it.has(b0nm) ||
        (((() => {
            const c = (pc.get(0n) ?? null);
            if ((c === null)) {
              return 0n;
            } else {
              return c;
            }
          })() > 2n) &&
          (!(al_truthy(xaAirR5uaParamAliasOf(blks, 0n, nb, b0nm, 0n, p0nm, p0nm))))))) {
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
        const nblks = xaAirR2ApplyEdits(blks, 0n, nb, mapPut(new Map(), 0n, nb0), null);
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
        return xaAirOptLCfgDce(xaAirOptR5StrideBceFn(xaAirOptR6VecLenOptFn(nf1)));
      }
    }
  }
}

// local
function xaAirR9alVisOkP(at: unknown, pwfM: unknown, nm: string): unknown {
  return (
    (!(al_truthy(xaAirVHasAttrP(at, "entry"))))
      ? (
        (!(al_truthy(xaAirVHasAttrP(at, "ffi-export"))))
          ? (
            (!(al_truthy(xaAirVHasAttrP(at, "wproof-body"))))
              ? (
                (!(al_truthy(xaAirVHasAttrP(at, "isr"))))
                  ? (
                    (!(al_truthy(xaAirVHasAttrP(at, "no-tc"))))
                      ? (
                        (!(al_truthy(xaAirVHasAttrP(at, "noguard"))))
                          ? (
                            pwfM.has(nm)
                              ? true
                              : al_or(
                                xaAirVHasAttrP(at, "private"),
                                () => al_or(xaAirVHasAttrP(at, "mod-local"), () => xaAirVHasAttrP(at, "closed-world"))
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
          : null
      )
      : null
  );
}

// local
function xaAirR9alMapFns(fns: unknown, pwfM: unknown, escM: unknown, lenM: unknown, acc: unknown, chg: unknown): unknown {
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
    const nfn = (al_truthy(ok) ? xaAirR9alApplyFn(fn, lv) : fn);
    return xaAirR9alMapFns(tail(fns), pwfM, escM, lenM, cons(nfn, acc), (al_truthy(chg) ? chg : al_bool((!(al_eq(nfn, fn))))));
  }
}

// local
function xaAirR9alRounds(fns: unknown, pwfM: unknown, escM: unknown, deadM: unknown, rem: bigint): unknown {
  if ((rem <= 0n)) {
    return fns;
  } else {
    const lenM = xaAirR9alScanFns(fns, deadM, new Map());
    if ((al_len(lenM) === 0n)) {
      return fns;
    } else {
      const r = xaAirR9alMapFns(fns, pwfM, escM, lenM, null, null);
      if ((!al_truthy(tail(r)))) {
        return fns;
      } else {
        return xaAirR9alRounds(head(r), pwfM, escM, deadM, al_wrap((rem - 1n)));
      }
    }
  }
}

// local
function xaAirR9alDeadPriv(fns: unknown, pwfM: unknown, refM: unknown, deadM: unknown): unknown {
  if ((fns === null)) {
    return deadM;
  } else {
    const fn = head(fns);
    const nm = al_str(xaAirFnName(fn));
    const d1 = (
      ((!deadM.has(nm)) &&
        (!refM.has(nm)) &&
        (!(al_equal(nm, "main"))) &&
        al_truthy(xaAirR9alVisOkP(xaAirFnAttrs(fn), pwfM, nm)))
        ? mapPut(deadM, nm, true)
        : deadM
    );
    return xaAirR9alDeadPriv(tail(fns), pwfM, refM, d1);
  }
}

/** Propagate uniform `(len-is N)` to non-escaped module-local callees, seeding escapes/refs from `mod-data`. */
export function xaAirOptR9PropArgLenFnsData(fns: unknown, ptwM: unknown, deadM: unknown, modData: unknown): unknown {
  const dref = ((modData === null) ? new Map() : xaAirIpa2ScanData(modData, new Map()));
  const escM = xaAirR9alEscFns(fns, dref);
  const dead2 = xaAirR9alDeadPriv(fns, ptwM, xaAirR7mRefFns(fns, dref), deadM);
  return xaAirR9alRounds(fns, ptwM, escM, dead2, 4n);
}

/** Legacy 3-arg wrapper forwarding `nil` `mod-data` for callers without module data payloads. */
export function xaAirOptR9PropArgLenFns(fns: unknown, ptwM: unknown, deadM: unknown): unknown {
  return xaAirOptR9PropArgLenFnsData(fns, ptwM, deadM, null);
}

/** Collect dead uncalled PTW wrapper names, seeding live references from `mod-data`. */
export function xaAirR7mDeadPtwMapData(fns: unknown, ptwM: unknown, modData: unknown): unknown {
  if ((al_len(ptwM) === 0n)) {
    return new Map();
  } else {
    const wrM = xaAirR7mPtwWrappers(mapKeys(ptwM), ptwM, new Map());
    const dref = ((modData === null) ? new Map() : xaAirIpa2ScanData(modData, new Map()));
    const refM = xaAirR7mRefFns(fns, dref);
    return xaAirR7mDeadWrappers(fns, wrM, refM, new Map());
  }
}

/** Legacy 2-arg wrapper forwarding `nil` `mod-data`. */
export function xaAirR7mDeadPtwMap(fns: unknown, ptwM: unknown): unknown {
  return xaAirR7mDeadPtwMapData(fns, ptwM, null);
}

/** Module-wide R5/R9/R10 post-pass pipeline honoring `mod-data` symbol escapes and references. */
export function xaAirOptR5PostModData(fns: unknown, modData: unknown): unknown {
  const dref = ((modData === null) ? new Map() : xaAirIpa2ScanData(modData, new Map()));
  const ptwM0 = xaAirR3PtwTwinsMap(fns);
  const fns0 = xaAirOptR16InlLeafPwfFns(fns, ptwM0);
  const ptwM = (al_eq(fns0, fns) ? ptwM0 : xaAirR3PtwTwinsMap(fns0));
  const bad0 = tail(xaAirR3lpScanCFns(fns0, new Map(), dref));
  const lpM = xaAirR18lpCollect(fns0, ptwM, bad0, new Map(), 8n);
  const deadM = xaAirR7mDeadPtwMapData(fns0, ptwM, modData);
  const f1a = ((al_len(lpM) === 0n) ? fns0 : xaAirR6mRoundsData(fns0, ptwM, lpM, deadM, dref, 4n));
  const ptw1 = (al_eq(f1a, fns0) ? ptwM : xaAirR3PtwTwinsMap(f1a));
  const f1 = xaAirOptR16InlLeafPwfFns(f1a, ptw1);
  const f2 = xaAirOptR18PropArgLenFnsData(
    f1,
    (al_eq(f1, f1a) ? ptw1 : xaAirR3PtwTwinsMap(f1)),
    lpM,
    deadM,
    modData
  );
  return xaAirOptR18PostR10LenData(xaAirOptR10PostModFns(xaAirOptR17RetParamFns(f2), null), modData);
}

/** Legacy 1-arg wrapper forwarding `nil` `mod-data`. */
export function xaAirOptR5PostMod(fns: unknown): unknown {
  return xaAirOptR5PostModData(fns, null);
}

/** Map `v -> u` for every `v = (l.fix.word x)` (`tag0`) where `x = (l.shl u 3)` and `u` has `sw-m[u] <= 36`. */
// local
function xaAirR10fmScanShlIv(iv: readonly unknown[], i: bigint, n: bigint, swM: unknown, sm: unknown): unknown {
  if ((i >= n)) {
    return sm;
  } else {
    const ins = al_vec_ref(iv, i);
    const d = xaAirR4OneDst(ins);
    const as = xaAirInstArgs(ins);
    if (((!(d === null)) &&
      al_equal(al_str(xaAirInstOp(ins)), "l.shl") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), 3n))) {
      const u = xaAirVOpArg1(nth(0n, as));
      const wu = (swM.get(u) ?? null);
      return xaAirR10fmScanShlIv(iv, al_wrap((i + 1n)), n, swM, (((!(wu === null)) && (wu > 0n) && (wu <= 36n)) ? mapPut(sm, d, u) : sm));
    } else {
      return xaAirR10fmScanShlIv(iv, al_wrap((i + 1n)), n, swM, sm);
    }
  }
}

// local
function xaAirR10fmScanShlBlks(blks: readonly unknown[], b: bigint, nb: bigint, swM: unknown, sm: unknown): unknown {
  if ((b >= nb)) {
    return sm;
  } else {
    const iv = xaAirBlkInsts(al_vec_ref(blks, b));
    return xaAirR10fmScanShlBlks(blks, al_wrap((b + 1n)), nb, swM, xaAirR10fmScanShlIv(iv, 0n, al_len(iv), swM, sm));
  }
}

/**
 * Map `v -> u` for every `v = (l.fix.word x)` (`tag0`) where `x = (l.shl u 3)` and `u` has `sw-m[u] <= 36`,
 * AND also map `v -> (imm K)` for every `v = (h.const (i K))` with `K` in signed `i32` (`[-2^31, 2^31-1]`).
 */
// local
function xaAirR10fmScanFwIv(iv: readonly unknown[], i: bigint, n: bigint, shlM: unknown, fm: unknown): unknown {
  if ((i >= n)) {
    return fm;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const d = xaAirR4OneDst(ins);
    const as = xaAirInstArgs(ins);
    if (((!(d === null)) &&
      al_equal(op, "l.fix.word") &&
      (xaListLen(as) === 1n) &&
      al_eq(xaAirVOpTag(head(as)), sym("var")) &&
      al_truthy(xaAirOptKdAttrTrueP(xaAirInstAttrs(ins), "tag0")) &&
      shlM.has(xaAirVOpArg1(head(as))))) {
      return xaAirR10fmScanFwIv(iv, al_wrap((i + 1n)), n, shlM, mapPut(fm, d, [sym("var"), (shlM.get(xaAirVOpArg1(head(as))) ?? null)]));
    } else if (((!(d === null)) &&
      al_equal(op, "h.const") &&
      (xaListLen(as) === 1n) &&
      al_eq(xaAirVOpTag(head(as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(head(as)))) &&
      (xaAirVOpArg1(head(as)) >= -2147483648n) &&
      (xaAirVOpArg1(head(as)) <= 2147483647n))) {
      return xaAirR10fmScanFwIv(iv, al_wrap((i + 1n)), n, shlM, mapPut(fm, d, [sym("imm-i"), xaAirVOpArg1(head(as))]));
    } else {
      return xaAirR10fmScanFwIv(iv, al_wrap((i + 1n)), n, shlM, fm);
    }
  }
}

// local
function xaAirR10fmScanFwBlks(blks: readonly unknown[], b: bigint, nb: bigint, shlM: unknown, fm: unknown): unknown {
  if ((b >= nb)) {
    return fm;
  } else {
    const iv = xaAirBlkInsts(al_vec_ref(blks, b));
    return xaAirR10fmScanFwBlks(blks, al_wrap((b + 1n)), nb, shlM, xaAirR10fmScanFwIv(iv, 0n, al_len(iv), shlM, fm));
  }
}

// local
function xaAirR10fmCheckRef(ref: unknown, mnm: string, pidx: bigint, fwM: unknown, cnt: bigint): unknown {
  if ((!(al_eq(xaAirVOpTag(ref), sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(ref)), mnm)))) {
    return cnt;
  } else {
    const as = xaAirVOpArg2(ref);
    if ((pidx >= xaListLen(as))) {
      return -1n;
    } else {
      const a = nth(pidx, as);
      if ((al_eq(xaAirVOpTag(a), sym("var")) && fwM.has(xaAirVOpArg1(a)))) {
        return al_wrap((cnt + 1n));
      } else {
        return -1n;
      }
    }
  }
}

// local
function xaAirR10fmCheckEdges(blks: readonly unknown[], b: bigint, nb: bigint, mb: bigint, mnm: string, pidx: bigint, fwM: unknown, cnt: bigint): unknown {
  if ((cnt < 0n)) {
    return -1n;
  } else if ((b >= nb)) {
    return cnt;
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blks, b));
    if ((tm === null)) {
      return xaAirR10fmCheckEdges(blks, al_wrap((b + 1n)), nb, mb, mnm, pidx, fwM, cnt);
    } else {
      const top = al_str(xaAirTermOp(tm));
      const tas = xaAirTermArgs(tm);
      if ((al_equal(top, "jump") && (xaListLen(tas) === 1n))) {
        const r0 = nth(0n, tas);
        const hits = (al_eq(xaAirVOpTag(r0), sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(r0)), mnm));
        if ((al_truthy(hits) && (b === mb))) {
          return -1n;
        } else {
          return xaAirR10fmCheckEdges(blks, al_wrap((b + 1n)), nb, mb, mnm, pidx, fwM, xaAirR10fmCheckRef(r0, mnm, pidx, fwM, cnt));
        }
      } else if ((al_equal(top, "br") && (xaListLen(tas) === 3n))) {
        const r1 = nth(1n, tas);
        const r2 = nth(2n, tas);
        const h1 = (al_eq(xaAirVOpTag(r1), sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(r1)), mnm));
        const h2 = (al_eq(xaAirVOpTag(r2), sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(r2)), mnm));
        if (((al_truthy(h1) || al_truthy(h2)) && (b === mb))) {
          return -1n;
        } else {
          const c1 = xaAirR10fmCheckRef(r1, mnm, pidx, fwM, cnt);
          const c2 = ((c1 < 0n) ? -1n : xaAirR10fmCheckRef(r2, mnm, pidx, fwM, c1));
          return xaAirR10fmCheckEdges(blks, al_wrap((b + 1n)), nb, mb, mnm, pidx, fwM, c2);
        }
      } else {
        if (al_truthy(xaAirR9umRefsBlkP(tas, mnm))) {
          return -1n;
        } else {
          return xaAirR10fmCheckEdges(blks, al_wrap((b + 1n)), nb, mb, mnm, pidx, fwM, cnt);
        }
      }
    }
  }
}

/**
 * Check whether `pnm` has at least one facts-clean `(l.val.bits pnm)` use, and whether any OTHER use exists!
 * Returns `(cons has-vb has-other)`.
 */
// local
function xaAirR10fmUsesIv(fn: unknown, blks: readonly unknown[], iv: readonly unknown[], i: bigint, n: bigint, pnm: string, hvb: unknown, hot: unknown): unknown {
  if ((i >= n)) {
    return cons(hvb, hot);
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const d = xaAirR4OneDst(ins);
    if (((!(d === null)) &&
      al_equal(op, "l.val.bits") &&
      (xaListLen(as) === 1n) &&
      al_eq(xaAirVOpTag(head(as)), sym("var")) &&
      al_equal(xaAirVOpArg1(head(as)), pnm) &&
      (xaAirInstFacts(ins) === null) &&
      al_truthy(xaAirR2uFactsCleanP(fn, blks, mapPut(new Map(), d, true))))) {
      return xaAirR10fmUsesIv(fn, blks, iv, al_wrap((i + 1n)), n, pnm, true, hot);
    } else {
      const u = al_bool((xaAirR4CollectVarsOps(as, new Map())).has(pnm));
      return xaAirR10fmUsesIv(fn, blks, iv, al_wrap((i + 1n)), n, pnm, hvb, (al_truthy(hot) ? hot : u));
    }
  }
}

// local
function xaAirR10fmUsesBlks(fn: unknown, blks: readonly unknown[], b: bigint, nb: bigint, pnm: string, hvb: unknown, hot: unknown): unknown {
  if ((b >= nb)) {
    return cons(hvb, hot);
  } else {
    const blk = al_vec_ref(blks, b);
    const iv = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const r = xaAirR10fmUsesIv(fn, blks, iv, 0n, al_len(iv), pnm, hvb, hot);
    const tu = ((tm === null) ? null : al_bool((xaAirR4CollectVarsOps(xaAirTermArgs(tm), new Map())).has(pnm)));
    return xaAirR10fmUsesBlks(fn, blks, al_wrap((b + 1n)), nb, pnm, head(r), al_or(tail(r), () => tu));
  }
}

// local
function xaAirR10fmFindPs(fn: unknown, blks: readonly unknown[], nb: bigint, mb: bigint, mnm: string, ps: unknown, pidx: bigint, fwM: unknown): unknown {
  if ((ps === null)) {
    return null;
  } else {
    const p = head(ps);
    const pnm = xaAirVParamName(p);
    if ((al_equal(al_str(xaAirVParamType(p)), "val") &&
      (xaAirVParamFacts(p) === null) &&
      al_truthy(xaAirR2uFactsCleanP(fn, blks, mapPut(new Map(), pnm, true))) &&
      (xaAirR10fmCheckEdges(blks, 0n, nb, mb, mnm, pidx, fwM, 0n) >= 2n))) {
      const ur = xaAirR10fmUsesBlks(fn, blks, 0n, nb, pnm, null, null);
      if (al_truthy(head(ur))) {
        return [mb, mnm, pidx, pnm, tail(ur)];
      } else {
        return xaAirR10fmFindPs(fn, blks, nb, mb, mnm, tail(ps), al_wrap((pidx + 1n)), fwM);
      }
    } else {
      return xaAirR10fmFindPs(fn, blks, nb, mb, mnm, tail(ps), al_wrap((pidx + 1n)), fwM);
    }
  }
}

// local
function xaAirR10fmFind(fn: unknown, blks: readonly unknown[], b: bigint, nb: bigint, pc: unknown, it: unknown, fwM: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const blk = al_vec_ref(blks, b);
    const bnm = al_str(xaAirBlkName(blk));
    const at = xaAirBlkAttrs(blk);
    const ps = xaAirBlkParams(blk);
    const k = (() => {
      const c = (pc.get(b) ?? null);
      if ((c === null)) {
        return 0n;
      } else {
        return c;
      }
    })();
    if (((ps === null) ||
      (k < 2n) ||
      al_truthy(xaAirVHasAttrP(at, "loop-header")) ||
      al_truthy(xaAirVHasAttrP(at, "handler")) ||
      it.has(bnm))) {
      return xaAirR10fmFind(fn, blks, al_wrap((b + 1n)), nb, pc, it, fwM);
    } else {
      const hit = xaAirR10fmFindPs(fn, blks, nb, b, bnm, ps, 0n, fwM);
      if ((!(hit === null))) {
        return hit;
      } else {
        return xaAirR10fmFind(fn, blks, al_wrap((b + 1n)), nb, pc, it, fwM);
      }
    }
  }
}

// local
function xaAirR10fmRwRef(ref: unknown, mnm: string, pidx: bigint, fwM: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(ref), sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(ref)), mnm)))) {
    return ref;
  } else {
    const as = xaAirVOpArg2(ref);
    const v = xaAirVOpArg1(nth(pidx, as));
    return [sym("blk-ref"), xaAirVOpArg1(ref), xaAirR9umSetNth(as, pidx, (fwM.get(v) ?? null), 0n, null)];
  }
}

// local
function xaAirR10fmRwVbIv(fn: unknown, blks: readonly unknown[], iv: readonly unknown[], i: bigint, n: bigint, pnm: string, psh: string, subM: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return cons(xaAirListToVec(reverse(acc)), subM);
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const d = xaAirR4OneDst(ins);
    if (((!(d === null)) &&
      al_equal(op, "l.val.bits") &&
      (xaListLen(as) === 1n) &&
      al_eq(xaAirVOpTag(head(as)), sym("var")) &&
      al_equal(xaAirVOpArg1(head(as)), pnm) &&
      (xaAirInstFacts(ins) === null) &&
      al_truthy(xaAirR2uFactsCleanP(fn, blks, mapPut(new Map(), d, true))))) {
      return xaAirR10fmRwVbIv(fn, blks, iv, al_wrap((i + 1n)), n, pnm, psh, mapPut(subM, d, [sym("var"), psh]), acc);
    } else {
      return xaAirR10fmRwVbIv(fn, blks, iv, al_wrap((i + 1n)), n, pnm, psh, subM, cons(ins, acc));
    }
  }
}

// local
function xaAirR10fmRwBlks(fn: unknown, blks: readonly unknown[], b: bigint, nb: bigint, mb: bigint, mnm: string, pidx: bigint, pnm: string, pu: string, psh: string, needFw: unknown, fwM: unknown, subM: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return cons(xaAirListToVec(reverse(acc)), subM);
  } else {
    const blk = al_vec_ref(blks, b);
    const iv0 = xaAirBlkInsts(blk);
    const vr = xaAirR10fmRwVbIv(fn, blks, iv0, 0n, al_len(iv0), pnm, psh, subM, null);
    const iv1 = head(vr);
    const sub1 = tail(vr);
    const nps = (
      (b === mb)
        ? xaAirR9umSetNth(xaAirBlkParams(blk), pidx, [pu, "i64"], 0n, null)
        : xaAirBlkParams(blk)
    );
    const iv2 = (
      (!(b === mb))
        ? iv1
        : (() => {
          const shI = xaAirMkInst([[psh, "i64"]], "l.shl", [[sym("var"), pu], [sym("imm-i"), 3n]], null, null, null);
          const hdr = (
            al_truthy(needFw)
              ? [shI, xaAirMkInst([[pnm, "val"]], "l.fix.word", [[sym("var"), psh]], null, null, [["tag0", true]])]
              : [shI]
          );
          return xaAirListToVec(xaAppendFast(hdr, reverse(xaAirOptGvnPrefix(iv1, 0n, al_len(iv1), null))));
        })()
    );
    const tm0 = xaAirBlkTerm(blk);
    const tm1 = (
      (tm0 === null)
        ? null
        : (() => {
          const top = al_str(xaAirTermOp(tm0));
          const tas = xaAirTermArgs(tm0);
          if ((al_equal(top, "jump") && (xaListLen(tas) === 1n))) {
            return xaAirMkTerm(
              top,
              [xaAirR10fmRwRef(nth(0n, tas), mnm, pidx, fwM)],
              xaAirTermSrc(tm0),
              xaAirTermAttrs(tm0)
            );
          } else if ((al_equal(top, "br") && (xaListLen(tas) === 3n))) {
            return xaAirMkTerm(
              top,
              [
                nth(0n, tas),
                xaAirR10fmRwRef(nth(1n, tas), mnm, pidx, fwM),
                xaAirR10fmRwRef(nth(2n, tas), mnm, pidx, fwM)
              ],
              xaAirTermSrc(tm0),
              xaAirTermAttrs(tm0)
            );
          } else {
            return tm0;
          }
        })()
    );
    return xaAirR10fmRwBlks(fn, blks, al_wrap((b + 1n)), nb, mb, mnm, pidx, pnm, pu, psh, needFw, fwM, sub1, cons(xaAirMkBlk(b, xaAirBlkName(blk), nps, iv2, tm1, xaAirBlkAttrs(blk)), acc));
  }
}

// local
function xaAirR10fmRounds(fn: unknown, rem: bigint, chg: unknown): unknown {
  if ((rem <= 0n)) {
    return cons(fn, chg);
  } else {
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    if (((nb < 3n) || (!(al_truthy(xaAirR4NoRegP(blks, 0n, nb)))))) {
      return cons(fn, chg);
    } else {
      const bi = xaAirFnBlkidx(fn);
      const vt = xaAirFnValtbl(fn);
      const pri = xaAirOptBlksPri(blks, bi);
      const rpo = nth(1n, pri);
      if ((!(xaListLen(rpo) === nb))) {
        return cons(fn, chg);
      } else {
        const pc = xaAirOptLDpPredCounts(blks, 0n, nb, bi, new Map());
        const it = xaAirDbpInstTgtsBlks(blks, 0n, nb, new Map());
        const swM = nth(0n, xaAirR5uaScanRpo(rpo, blks, vt, new Map(), new Map(), new Map(), new Map()));
        const i32fM = xaAirR11ssCollectI32f(blks, 0n, nb, new Map());
        const i32M = head(xaAirR11ssFix(blks, nb, it, vt, i32fM, new Map(), new Map(), 4n));
        const sw2 = xaAirR12fsI32ToSw(mapKeys(i32M), swM);
        const shlM = xaAirR10fmScanShlBlks(blks, 0n, nb, sw2, new Map());
        const fwM = ((al_len(shlM) === 0n) ? new Map() : xaAirR10fmScanFwBlks(blks, 0n, nb, shlM, new Map()));
        const hit = ((al_len(fwM) === 0n) ? null : xaAirR10fmFind(fn, blks, 1n, nb, pc, it, fwM));
        if ((hit === null)) {
          return cons(fn, chg);
        } else {
          const pu = xaAirOptLoopFreshBlk("_r10fm_u_", "", 0n, vt, new Map());
          const psh = xaAirOptLoopFreshBlk("_r10fm_s_", "", 0n, vt, mapPut(new Map(), pu, true));
          const rr = xaAirR10fmRwBlks(fn, blks, 0n, nb, nth(0n, hit), nth(1n, hit), nth(2n, hit), nth(3n, hit), pu, psh, nth(4n, hit), fwM, new Map(), null);
          const b1 = head(rr);
          const subM = tail(rr);
          const b2 = ((al_len(subM) === 0n) ? b1 : xaAirR5SubBlks(b1, 0n, nb, subM, null));
          const f1 = xaAirOptLCfgDce(xaAirOptLFnCore(xaAirOptRebuildFn(fn, b2)));
          return xaAirR10fmRounds(f1, al_wrap((rem - 1n)), true);
        }
      }
    }
  }
}

export function xaAirOptR10UnboxFixMparamFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    const r = xaAirR10fmRounds(fn, 8n, null);
    if ((!al_truthy(tail(r)))) {
      return fn;
    } else {
      return xaAirOptLCfgDce(xaAirOptR5CastAddrFn(xaAirOptR4I32Sar3Fn(xaAirOptR5UntagAffineFn(head(r)))));
    }
  }
}

// local
function xaAirR10tuUltIv(iv: readonly unknown[], i: bigint, n: bigint, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const ins = al_vec_ref(iv, i);
    const d = xaAirR4OneDst(ins);
    const as = xaAirInstArgs(ins);
    return xaAirR10tuUltIv(iv, al_wrap((i + 1n)), n, (
      ((!(d === null)) && al_equal(al_str(xaAirInstOp(ins)), "l.ult") && (xaListLen(as) === 2n))
        ? mapPut(m, d, as)
        : m
    ));
  }
}

// local
function xaAirR10tuUltBlks(blks: readonly unknown[], b: bigint, nb: bigint, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    const iv = xaAirBlkInsts(al_vec_ref(blks, b));
    return xaAirR10tuUltBlks(blks, al_wrap((b + 1n)), nb, xaAirR10tuUltIv(iv, 0n, al_len(iv), m));
  }
}

/** True when none of `ps` parameter names appear in `frefs`. */
// local
function xaAirR10tuPsFcleanP(ps: unknown, frefs: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if (frefs.has(xaAirVParamName(head(ps)))) {
    return null;
  } else {
    return xaAirR10tuPsFcleanP(tail(ps), frefs);
  }
}

/** True when none of instruction destinations in `iv[i..n)` appear in `frefs`. */
// local
function xaAirR10tuIvFcleanP(iv: readonly unknown[], i: bigint, n: bigint, frefs: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const d = xaAirR4OneDst(al_vec_ref(iv, i));
    if (((!(d === null)) && frefs.has(d))) {
      return null;
    } else {
      return xaAirR10tuIvFcleanP(iv, al_wrap((i + 1n)), n, frefs);
    }
  }
}

/**
 * If block `ti` has `0` params, `pc[ti] == 1`, not handler/inst-tgt, and contains ONLY `c2 = (l.ult a0 a1)`
 * (`uc[c2] == 1`, facts-clean, exact same `(a0, a1)` as `ult-as`) followed by `(br c2 refT refF)`, return `refT` else `nil`.
 */
// local
function xaAirR10tuMatchRecheck(blks: readonly unknown[], ti: bigint, pc: unknown, it: unknown, ucM: unknown, frefs: unknown, ultAs: unknown): unknown {
  if (((ti <= 0n) || (!(al_equal((pc.get(ti) ?? null), 1n))))) {
    return null;
  } else {
    const blk = al_vec_ref(blks, ti);
    const bnm = al_str(xaAirBlkName(blk));
    const at = xaAirBlkAttrs(blk);
    const iv = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    if ((pairp(xaAirBlkParams(blk)) ||
      (!(al_len(iv) === 1n)) ||
      (tm === null) ||
      al_truthy(xaAirVHasAttrP(at, "handler")) ||
      it.has(bnm) ||
      (!(al_equal(al_str(xaAirTermOp(tm)), "br"))) ||
      (!(xaListLen(xaAirTermArgs(tm)) === 3n)))) {
      return null;
    } else {
      const ins = al_vec_ref(iv, 0n);
      const d = xaAirR4OneDst(ins);
      const tas = xaAirTermArgs(tm);
      if (((!(d === null)) &&
        al_equal((ucM.get(d) ?? null), 1n) &&
        (!frefs.has(d)) &&
        al_equal(al_str(xaAirInstOp(ins)), "l.ult") &&
        al_equal(xaAirInstArgs(ins), ultAs) &&
        al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")) &&
        al_equal(xaAirVOpArg1(nth(0n, tas)), d) &&
        al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")) &&
        (xaAirVOpArg2(nth(1n, tas)) === null))) {
        return nth(1n, tas);
      } else {
        return null;
      }
    }
  }
}

// local
function xaAirR10tuFind(blks: readonly unknown[], b: bigint, nb: bigint, bi: unknown, pc: unknown, it: unknown, extM: unknown, defM: unknown, ucM: unknown, frefs: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const blk = al_vec_ref(blks, b);
    const at = xaAirBlkAttrs(blk);
    const tm = xaAirBlkTerm(blk);
    if (((tm === null) ||
      al_truthy(xaAirVHasAttrP(at, "cold")) ||
      al_truthy(xaAirVHasAttrP(at, "pwf-cold")) ||
      (!(al_equal(al_str(xaAirTermOp(tm)), "br"))) ||
      (!(xaListLen(xaAirTermArgs(tm)) === 3n)))) {
      return xaAirR10tuFind(blks, al_wrap((b + 1n)), nb, bi, pc, it, extM, defM, ucM, frefs);
    } else {
      const tas = xaAirTermArgs(tm);
      const c0 = nth(0n, tas);
      const rh = nth(1n, tas);
      const rs = nth(2n, tas);
      const uas = (al_eq(xaAirVOpTag(c0), sym("var")) ? (defM.get(xaAirVOpArg1(c0)) ?? null) : null);
      const hi = (
        ((!(uas === null)) &&
          al_eq(xaAirVOpTag(rh), sym("blk-ref")) &&
          (xaAirVOpArg2(rh) === null) &&
          ((!(al_eq(xaAirVOpTag(rs), sym("blk-ref")))) ||
            (!(al_equal(al_str(xaAirVOpArg1(rh)), al_str(xaAirVOpArg1(rs)))))))
          ? (bi.get(al_str(xaAirVOpArg1(rh))) ?? null)
          : null
      );
      if (((hi === null) || (hi <= 0n) || (hi === b) || (!(al_equal((pc.get(hi) ?? null), 1n))))) {
        return xaAirR10tuFind(blks, al_wrap((b + 1n)), nb, bi, pc, it, extM, defM, ucM, frefs);
      } else {
        const hblk = al_vec_ref(blks, hi);
        const hat = xaAirBlkAttrs(hblk);
        const htm = xaAirBlkTerm(hblk);
        const hnm = al_str(xaAirBlkName(hblk));
        const mref = (
          ((!(htm === null)) &&
            (!(al_truthy(xaAirVHasAttrP(hat, "cold")))) &&
            (!(al_truthy(xaAirVHasAttrP(hat, "handler")))) &&
            (!it.has(hnm)) &&
            al_equal(al_str(xaAirTermOp(htm)), "jump") &&
            (xaListLen(xaAirTermArgs(htm)) === 1n) &&
            al_eq(xaAirVOpTag(head(xaAirTermArgs(htm))), sym("blk-ref")))
            ? head(xaAirTermArgs(htm))
            : null
        );
        const mi = ((mref === null) ? null : (bi.get(al_str(xaAirVOpArg1(mref))) ?? null));
        if (((mi === null) || (mi <= 0n) || (mi === hi) || (mi === b) || extM.has(mi))) {
          return xaAirR10tuFind(blks, al_wrap((b + 1n)), nb, bi, pc, it, extM, defM, ucM, frefs);
        } else {
          const mblk = al_vec_ref(blks, mi);
          const mat = xaAirBlkAttrs(mblk);
          const miv = xaAirBlkInsts(mblk);
          const mni = al_len(miv);
          const mtm = xaAirBlkTerm(mblk);
          const mnm = al_str(xaAirBlkName(mblk));
          const mpv = (() => {
            const c = (pc.get(mi) ?? null);
            if ((c === null)) {
              return 0n;
            } else {
              return c;
            }
          })();
          if (((mpv < 2n) ||
            (mni > 3n) ||
            (mtm === null) ||
            it.has(mnm) ||
            al_truthy(xaAirVHasAttrP(mat, "cold")) ||
            al_truthy(xaAirVHasAttrP(mat, "handler")) ||
            al_truthy(xaAirVHasAttrP(mat, "loop-header")) ||
            al_truthy(xaAirVHasAttrP(mat, "lv-avx2")) ||
            al_truthy(xaAirVHasAttrP(mat, "lv-wdisp")) ||
            al_truthy(xaAirVHasAttrP(mat, "lv-wfh")) ||
            (!(xaListLen(xaAirBlkParams(mblk)) === xaListLen(xaAirVOpArg2(mref)))) ||
            (!(al_truthy(xaAirR10tuPsFcleanP(xaAirBlkParams(mblk), frefs)))) ||
            (!(al_truthy(xaAirR10tuIvFcleanP(miv, 0n, mni, frefs)))) ||
            (!(al_truthy(xaAirR9tdInstsOkP(miv, 0n, mni)))) ||
            (!(al_equal(al_str(xaAirTermOp(mtm)), "br"))) ||
            (!(xaListLen(xaAirTermArgs(mtm)) === 3n)))) {
            return xaAirR10tuFind(blks, al_wrap((b + 1n)), nb, bi, pc, it, extM, defM, ucM, frefs);
          } else {
            const mtas = xaAirTermArgs(mtm);
            const rt = nth(1n, mtas);
            const rf = nth(2n, mtas);
            const ti = (
              (al_eq(xaAirVOpTag(rt), sym("blk-ref")) && (xaAirVOpArg2(rt) === null))
                ? (bi.get(al_str(xaAirVOpArg1(rt))) ?? null)
                : -1n
            );
            const fi = (
              (al_eq(xaAirVOpTag(rf), sym("blk-ref")) && (xaAirVOpArg2(rf) === null))
                ? (bi.get(al_str(xaAirVOpArg1(rf))) ?? null)
                : -1n
            );
            const t2 = ((ti > 0n) ? xaAirR10tuMatchRecheck(blks, ti, pc, it, ucM, frefs, uas) : null);
            const f2 = (
              ((t2 === null) && (fi > 0n))
                ? xaAirR10tuMatchRecheck(blks, fi, pc, it, ucM, frefs, uas)
                : null
            );
            if ((!(t2 === null))) {
              return [hi, mi, xaAirVOpArg2(mref), true, t2];
            } else if ((!(f2 === null))) {
              return [hi, mi, xaAirVOpArg2(mref), null, f2];
            } else {
              return xaAirR10tuFind(blks, al_wrap((b + 1n)), nb, bi, pc, it, extM, defM, ucM, frefs);
            }
          }
        }
      }
    }
  }
}

// local
function xaAirR10tuRounds(fn: unknown, rem: bigint): unknown {
  if ((rem <= 0n)) {
    return fn;
  } else {
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    if (((nb < 4n) || (!(al_truthy(xaAirR4NoRegP(blks, 0n, nb)))))) {
      return fn;
    } else {
      const bi = xaAirFnBlkidx(fn);
      const vt = xaAirFnValtbl(fn);
      const pc = xaAirOptLDpPredCounts(blks, 0n, nb, bi, new Map());
      const it = xaAirDbpInstTgtsBlks(blks, 0n, nb, new Map());
      const dbM = xaAirR5caDefBlks(blks, 0n, nb, new Map());
      const extM = xaAirR9tdExtBlks(blks, 0n, nb, dbM, new Map());
      const defM = xaAirR10tuUltBlks(blks, 0n, nb, new Map());
      const ucM = xaAirR5UcBlks(blks, 0n, nb, new Map());
      const frefs = xaAirUivFactRefs(fn, blks, 0n, nb, xaAirDbpMarkPfacts(xaAirFnParams(fn), new Map()));
      const hit = xaAirR10tuFind(blks, 0n, nb, bi, pc, it, extM, defM, ucM, frefs);
      if ((hit === null)) {
        return fn;
      } else {
        const hi = nth(0n, hit);
        const mi = nth(1n, hit);
        const margs = nth(2n, hit);
        const isT = nth(3n, hit);
        const nref = nth(4n, hit);
        const hblk = al_vec_ref(blks, hi);
        const mblk = al_vec_ref(blks, mi);
        const hiv = xaAirBlkInsts(hblk);
        const miv = xaAirBlkInsts(mblk);
        const mtm = xaAirBlkTerm(mblk);
        const sub0 = xaAirR9tdBindPs(xaAirBlkParams(mblk), margs, new Map());
        const cl = xaAirR9tdCloneIv(miv, 0n, al_len(miv), ("_r10tu_" + al_str(hi) + "_"), sub0, vt, new Map(), null);
        const sub1 = nth(1n, cl);
        const mtas = xaAirOptSubstOps(xaAirTermArgs(mtm), sub1, null);
        const nref1 = head(xaAirOptSubstOps([nref], sub1, null));
        const ntas = (al_truthy(isT) ? [nth(0n, mtas), nref1, nth(2n, mtas)] : [nth(0n, mtas), nth(1n, mtas), nref1]);
        const ntm = xaAirMkTerm("br", ntas, xaAirTermSrc(mtm), xaAirTermAttrs(mtm));
        const niv = xaAirListToVec(xaAppendFast(reverse(xaAirOptGvnPrefix(hiv, 0n, al_len(hiv), null)), nth(0n, cl)));
        const nhblk = xaAirMkBlk(hi, xaAirBlkName(hblk), xaAirBlkParams(hblk), niv, ntm, xaAirBlkAttrs(hblk));
        const b1 = xaAirR2ApplyEdits(blks, 0n, nb, mapPut(new Map(), hi, nhblk), null);
        const f1 = xaAirOptLCfgDce(xaAirOptRebuildFn(fn, b1));
        return xaAirR10tuRounds(f1, al_wrap((rem - 1n)));
      }
    }
  }
}

export function xaAirOptR10ThreadHotUltFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    return xaAirR10tuRounds(fn, 6n);
  }
}

// local
function xaAirR10seFindInst(iv: readonly unknown[], i: bigint, n: bigint, ucM: unknown, frefs: unknown, condNm: unknown, tVs: unknown, fVs: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const d = xaAirR4OneDst(ins);
    if (((!(d === null)) &&
      (xaAirInstFacts(ins) === null) &&
      al_equal((ucM.get(d) ?? null), 1n) &&
      (!frefs.has(d)) &&
      (al_equal(op, "l.shl") || al_equal(op, "l.add") || al_equal(op, "l.sub")) &&
      al_equal(al_str(xaAirVDstType(head(xaAirInstDsts(ins)))), "i64") &&
      (!(al_equal(d, condNm))))) {
      const inT = al_bool(tVs.has(d));
      const inF = al_bool(fVs.has(d));
      if ((al_truthy(inT) && (!al_truthy(inF)))) {
        return [i, d, true];
      } else if ((al_truthy(inF) && (!al_truthy(inT)))) {
        return [i, d, null];
      } else {
        return xaAirR10seFindInst(iv, al_wrap((i + 1n)), n, ucM, frefs, condNm, tVs, fVs);
      }
    } else {
      return xaAirR10seFindInst(iv, al_wrap((i + 1n)), n, ucM, frefs, condNm, tVs, fVs);
    }
  }
}

/** True when block `b` has at least one non-cold predecessor (so we never split cold-only blocks into hot code!). */
// local
function xaAirR10seHasHotPredP(blks: readonly unknown[], p: bigint, nb: bigint, bnm: string): unknown {
  if ((p >= nb)) {
    return null;
  } else {
    const blk = al_vec_ref(blks, p);
    const at = xaAirBlkAttrs(blk);
    const tm = xaAirBlkTerm(blk);
    if (((!(tm === null)) &&
      (!(al_truthy(xaAirVHasAttrP(at, "cold")))) &&
      (!(al_truthy(xaAirVHasAttrP(at, "pwf-cold")))) &&
      al_truthy(xaAirR9umRefsBlkP(xaAirTermArgs(tm), bnm)))) {
      return true;
    } else {
      return xaAirR10seHasHotPredP(blks, al_wrap((p + 1n)), nb, bnm);
    }
  }
}

// local
function xaAirR10seFind(blks: readonly unknown[], b: bigint, nb: bigint, bi: unknown, ucM: unknown, frefs: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const blk = al_vec_ref(blks, b);
    const at = xaAirBlkAttrs(blk);
    const tm = xaAirBlkTerm(blk);
    const bnm = al_str(xaAirBlkName(blk));
    if (((tm === null) ||
      al_truthy(xaAirVHasAttrP(at, "cold")) ||
      al_truthy(xaAirVHasAttrP(at, "pwf-cold")) ||
      ((b > 0n) && (!(al_truthy(xaAirR10seHasHotPredP(blks, 0n, nb, bnm))))) ||
      (!(al_equal(al_str(xaAirTermOp(tm)), "br"))) ||
      (!(xaListLen(xaAirTermArgs(tm)) === 3n)))) {
      return xaAirR10seFind(blks, al_wrap((b + 1n)), nb, bi, ucM, frefs);
    } else {
      const tas = xaAirTermArgs(tm);
      const c0 = nth(0n, tas);
      const rt = nth(1n, tas);
      const rf = nth(2n, tas);
      if (((!(al_eq(xaAirVOpTag(rt), sym("blk-ref")))) ||
        (!(al_eq(xaAirVOpTag(rf), sym("blk-ref")))) ||
        al_equal(al_str(xaAirVOpArg1(rt)), al_str(xaAirVOpArg1(rf))))) {
        return xaAirR10seFind(blks, al_wrap((b + 1n)), nb, bi, ucM, frefs);
      } else {
        const cnm = (al_eq(xaAirVOpTag(c0), sym("var")) ? xaAirVOpArg1(c0) : "");
        const tvs = xaAirR4CollectVarsOps(xaAirVOpArg2(rt), new Map());
        const fvs = xaAirR4CollectVarsOps(xaAirVOpArg2(rf), new Map());
        const iv = xaAirBlkInsts(blk);
        const ih = xaAirR10seFindInst(iv, 0n, al_len(iv), ucM, frefs, cnm, tvs, fvs);
        if ((ih === null)) {
          return xaAirR10seFind(blks, al_wrap((b + 1n)), nb, bi, ucM, frefs);
        } else {
          const isT = nth(2n, ih);
          const tgtNm = al_str(xaAirVOpArg1((al_truthy(isT) ? rt : rf)));
          const ti = (bi.get(tgtNm) ?? null);
          if (((!(ti === null)) &&
            al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(blks, ti)), "loop-header")))) {
            return [b, nth(0n, ih), isT];
          } else {
            return xaAirR10seFind(blks, al_wrap((b + 1n)), nb, bi, ucM, frefs);
          }
        }
      }
    }
  }
}

// local
function xaAirR10seInsAfter(blks: readonly unknown[], i: bigint, nb: bigint, at: bigint, nb1: unknown, nb2: unknown, acc: unknown): unknown {
  if ((i >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else if ((i === at)) {
    return xaAirR10seInsAfter(blks, al_wrap((i + 1n)), nb, at, nb1, nb2, cons(nb2, cons(nb1, acc)));
  } else {
    return xaAirR10seInsAfter(blks, al_wrap((i + 1n)), nb, at, nb1, nb2, cons(al_vec_ref(blks, i), acc));
  }
}

// local
function xaAirR10seDropI(iv: readonly unknown[], i: bigint, n: bigint, di: bigint, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaAirR10seDropI(iv, al_wrap((i + 1n)), n, di, ((i === di) ? acc : cons(al_vec_ref(iv, i), acc)));
  }
}

// local
function xaAirR10seRounds(fn: unknown, rem: bigint): unknown {
  if ((rem <= 0n)) {
    return fn;
  } else {
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    if (((nb < 2n) || (!(al_truthy(xaAirR4NoRegP(blks, 0n, nb)))))) {
      return fn;
    } else {
      const bi = xaAirFnBlkidx(fn);
      const ucM = xaAirR5UcBlks(blks, 0n, nb, new Map());
      const frefs = xaAirUivFactRefs(fn, blks, 0n, nb, xaAirDbpMarkPfacts(xaAirFnParams(fn), new Map()));
      const hit = xaAirR10seFind(blks, 0n, nb, bi, ucM, frefs);
      if ((hit === null)) {
        return fn;
      } else {
        const b = nth(0n, hit);
        const di = nth(1n, hit);
        const isT = nth(2n, hit);
        const blk = al_vec_ref(blks, b);
        const iv = xaAirBlkInsts(blk);
        const tm = xaAirBlkTerm(blk);
        const tas = xaAirTermArgs(tm);
        const sins = al_vec_ref(iv, di);
        const enm = xaAirOptLoopFreshBlk("_r10se_", al_str(b), 0n, bi, new Map());
        const eref = [sym("blk-ref"), enm, null];
        const tref = (al_truthy(isT) ? nth(1n, tas) : nth(2n, tas));
        const ntas = (al_truthy(isT) ? [nth(0n, tas), eref, nth(2n, tas)] : [nth(0n, tas), nth(1n, tas), eref]);
        const nb1 = xaAirMkBlk(
          b,
          xaAirBlkName(blk),
          xaAirBlkParams(blk),
          xaAirR10seDropI(iv, 0n, al_len(iv), di, null),
          xaAirMkTerm("br", ntas, xaAirTermSrc(tm), xaAirTermAttrs(tm)),
          xaAirBlkAttrs(blk)
        );
        const nb2 = xaAirMkBlk(
          -1n,
          enm,
          null,
          xaAirListToVec([sins]),
          xaAirMkTerm("jump", [tref], xaAirTermSrc(tm), null),
          null
        );
        const b1 = xaAirR10seInsAfter(blks, 0n, nb, b, nb1, nb2, null);
        return xaAirR10seRounds(xaAirOptRebuildFn(fn, b1), al_wrap((rem - 1n)));
      }
    }
  }
}

export function xaAirOptR10SinkEdgeAluFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    return xaAirR10seRounds(fn, 4n);
  }
}

// local
function xaAirR11ucCmpOpP(op: string): unknown {
  return (
    al_equal(op, "l.eq") ||
    (
      al_equal(op, "l.ne") ||
      (
        al_equal(op, "l.lt") ||
        (al_equal(op, "l.le") || (al_equal(op, "l.gt") || al_equal(op, "l.ge")))
      )
    )
  );
}

/** Collect entry-block `b0` params carrying `(fix)` that are unchanged across every backedge to `b0` (or `pc[0] <= 2`). */
// local
function xaAirR11ucInvFixPs(ps: unknown, idx: bigint, blks: readonly unknown[], nb: bigint, b0nm: string, b0Np: unknown, m: unknown): unknown {
  if ((ps === null)) {
    return m;
  } else {
    const p = head(ps);
    const pnm = xaAirVParamName(p);
    const ok = (
      al_equal(al_str(xaAirVParamType(p)), "val")
        ? (
          (xaListLen(p) >= 3n)
            ? (
              al_truthy(xaAirR5sbHasFixP(nth(2n, p)))
                ? (al_truthy(b0Np) ? b0Np : xaAirR5uaParamAliasOf(blks, 0n, nb, b0nm, idx, pnm, pnm))
                : null
            )
            : null
        )
        : null
    );
    return xaAirR11ucInvFixPs(tail(ps), al_wrap((idx + 1n)), blks, nb, b0nm, b0Np, (al_truthy(ok) ? mapPut(m, pnm, true) : m));
  }
}

/**
 * Scan `iv` for `i64` `d = (l.shl x 3)` (`x` also `i64` with `sw[x] <= 56`) -> `sh3-m[d] = x`,
 * and `d = (l.val.bits p)` (`p` in `inv-m`) -> `vb-m[d] = p`.
 */
// local
function xaAirR11ucScanIv(iv: readonly unknown[], i: bigint, n: bigint, vt: unknown, swM: unknown, invM: unknown, sh3M: unknown, vbM: unknown): unknown {
  if ((i >= n)) {
    return cons(sh3M, vbM);
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const d = xaAirR4OneDst(ins);
    if (((!(d === null)) &&
      al_equal(op, "l.shl") &&
      (xaListLen(as) === 2n) &&
      al_equal(al_str(xaAirVDstType(head(xaAirInstDsts(ins)))), "i64") &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_equal(al_str(xaAirVOpType(nth(0n, as), vt)), "i64") &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), 3n))) {
      const x = xaAirVOpArg1(nth(0n, as));
      const wx = (swM.get(x) ?? null);
      return xaAirR11ucScanIv(iv, al_wrap((i + 1n)), n, vt, swM, invM, (((!(wx === null)) && (wx > 0n) && (wx <= 56n)) ? mapPut(sh3M, d, x) : sh3M), vbM);
    } else if (((!(d === null)) &&
      al_equal(op, "l.val.bits") &&
      (xaListLen(as) === 1n) &&
      al_equal(al_str(xaAirVDstType(head(xaAirInstDsts(ins)))), "i64") &&
      al_eq(xaAirVOpTag(head(as)), sym("var")) &&
      invM.has(xaAirVOpArg1(head(as))))) {
      return xaAirR11ucScanIv(iv, al_wrap((i + 1n)), n, vt, swM, invM, sh3M, mapPut(vbM, d, xaAirVOpArg1(head(as))));
    } else {
      return xaAirR11ucScanIv(iv, al_wrap((i + 1n)), n, vt, swM, invM, sh3M, vbM);
    }
  }
}

// local
function xaAirR11ucScanBlks(blks: readonly unknown[], b: bigint, nb: bigint, vt: unknown, swM: unknown, invM: unknown, sh3M: unknown, vbM: unknown): unknown {
  if ((b >= nb)) {
    return cons(sh3M, vbM);
  } else {
    const iv = xaAirBlkInsts(al_vec_ref(blks, b));
    const r = xaAirR11ucScanIv(iv, 0n, al_len(iv), vt, swM, invM, sh3M, vbM);
    return xaAirR11ucScanBlks(blks, al_wrap((b + 1n)), nb, vt, swM, invM, head(r), tail(r));
  }
}

/**
 * Reuse any existing `(l.sar (l.val.bits p) 3)` already in `b0`, storing `(cons s3-var def-idx)` so uses in `b0`
 * only reuse it strictly after `def-idx` (guaranteeing SSA dominance in `b0` and across all `b >= 1`!).
 */
// local
function xaAirR11ucB0Exist(iv: readonly unknown[], i: bigint, n: bigint, invM: unknown, vb0M: unknown, exM: unknown): unknown {
  if ((i >= n)) {
    return exM;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const d = xaAirR4OneDst(ins);
    if (((!(d === null)) &&
      al_equal(op, "l.val.bits") &&
      (xaListLen(as) === 1n) &&
      al_eq(xaAirVOpTag(head(as)), sym("var")) &&
      invM.has(xaAirVOpArg1(head(as))))) {
      return xaAirR11ucB0Exist(iv, al_wrap((i + 1n)), n, invM, mapPut(vb0M, d, xaAirVOpArg1(head(as))), exM);
    } else if (((!(d === null)) &&
      al_equal(op, "l.sar") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      vb0M.has(xaAirVOpArg1(nth(0n, as))) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), 3n))) {
      const p = (vb0M.get(xaAirVOpArg1(nth(0n, as))) ?? null);
      return xaAirR11ucB0Exist(iv, al_wrap((i + 1n)), n, invM, vb0M, (exM.has(p) ? exM : mapPut(exM, p, cons(d, i))));
    } else {
      return xaAirR11ucB0Exist(iv, al_wrap((i + 1n)), n, invM, vb0M, exM);
    }
  }
}

// local
function xaAirR11ucGetS3(p: string, b: bigint, curI: bigint, exM: unknown, hoistM: unknown, vt: unknown, tk: unknown): unknown {
  const ex = (exM.get(p) ?? null);
  if (((!(ex === null)) && ((b > 0n) || (tail(ex) < curI)))) {
    return [head(ex), hoistM, tk];
  } else if (hoistM.has(p)) {
    return [nth(1n, (hoistM.get(p) ?? null)), hoistM, tk];
  } else {
    const hv = xaAirOptLoopFreshBlk("_r11cb_", "", al_len(tk), vt, tk);
    const tk1 = mapPut(tk, hv, true);
    const hs = xaAirOptLoopFreshBlk("_r11cs_", "", al_len(tk1), vt, tk1);
    const tk2 = mapPut(tk1, hs, true);
    return [hs, mapPut(hoistM, p, [hv, hs]), tk2];
  }
}

// local
function xaAirR11ucRwIv(iv: readonly unknown[], i: bigint, n: bigint, b: bigint, pe0: bigint, sh3M: unknown, vbM: unknown, exM: unknown, hoistM: unknown, vt: unknown, tk: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [(al_truthy(chg) ? xaAirListToVec(reverse(acc)) : iv), hoistM, tk, chg];
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const d = xaAirR4OneDst(ins);
    if ((!((!(d === null)) &&
      (xaAirInstFacts(ins) === null) &&
      al_truthy(xaAirR11ucCmpOpP(op)) &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var"))))) {
      return xaAirR11ucRwIv(iv, al_wrap((i + 1n)), n, b, pe0, sh3M, vbM, exM, hoistM, vt, tk, cons(ins, acc), chg);
    } else {
      const v0 = xaAirVOpArg1(nth(0n, as));
      const v1 = xaAirVOpArg1(nth(1n, as));
      const hoistOk = (al_bool((b > 0n)) || al_bool((i >= pe0)));
      if ((sh3M.has(v0) && sh3M.has(v1))) {
        const ni = xaAirMkInst(
          xaAirInstDsts(ins),
          op,
          [[sym("var"), (sh3M.get(v0) ?? null)], [sym("var"), (sh3M.get(v1) ?? null)]],
          null,
          xaAirInstSrc(ins),
          null
        );
        return xaAirR11ucRwIv(iv, al_wrap((i + 1n)), n, b, pe0, sh3M, vbM, exM, hoistM, vt, tk, cons(ni, acc), true);
      } else if ((al_truthy(hoistOk) && sh3M.has(v0) && vbM.has(v1))) {
        const sr = xaAirR11ucGetS3((vbM.get(v1) ?? null), b, i, exM, hoistM, vt, tk);
        const ni = xaAirMkInst(
          xaAirInstDsts(ins),
          op,
          [[sym("var"), (sh3M.get(v0) ?? null)], [sym("var"), nth(0n, sr)]],
          null,
          xaAirInstSrc(ins),
          null
        );
        return xaAirR11ucRwIv(iv, al_wrap((i + 1n)), n, b, pe0, sh3M, vbM, exM, nth(1n, sr), vt, nth(2n, sr), cons(ni, acc), true);
      } else if ((al_truthy(hoistOk) && vbM.has(v0) && sh3M.has(v1))) {
        const sr = xaAirR11ucGetS3((vbM.get(v0) ?? null), b, i, exM, hoistM, vt, tk);
        const ni = xaAirMkInst(
          xaAirInstDsts(ins),
          op,
          [[sym("var"), nth(0n, sr)], [sym("var"), (sh3M.get(v1) ?? null)]],
          null,
          xaAirInstSrc(ins),
          null
        );
        return xaAirR11ucRwIv(iv, al_wrap((i + 1n)), n, b, pe0, sh3M, vbM, exM, nth(1n, sr), vt, nth(2n, sr), cons(ni, acc), true);
      } else {
        return xaAirR11ucRwIv(iv, al_wrap((i + 1n)), n, b, pe0, sh3M, vbM, exM, hoistM, vt, tk, cons(ins, acc), chg);
      }
    }
  }
}

// local
function xaAirR11ucRwBlks(blks: readonly unknown[], b: bigint, nb: bigint, pe0: bigint, sh3M: unknown, vbM: unknown, exM: unknown, hoistM: unknown, vt: unknown, tk: unknown, acc: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return [(al_truthy(chg) ? xaAirListToVec(reverse(acc)) : blks), hoistM, chg];
  } else {
    const blk = al_vec_ref(blks, b);
    const iv = xaAirBlkInsts(blk);
    const r = xaAirR11ucRwIv(iv, 0n, al_len(iv), b, pe0, sh3M, vbM, exM, hoistM, vt, tk, null, null);
    if (al_truthy(nth(3n, r))) {
      return xaAirR11ucRwBlks(blks, al_wrap((b + 1n)), nb, pe0, sh3M, vbM, exM, nth(1n, r), vt, nth(2n, r), cons(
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
      return xaAirR11ucRwBlks(blks, al_wrap((b + 1n)), nb, pe0, sh3M, vbM, exM, nth(1n, r), vt, nth(2n, r), cons(blk, acc), chg);
    }
  }
}

// local
function xaAirR11ucHoistIs(ks: unknown, hoistM: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return reverse(acc);
  } else {
    const pnm = head(ks);
    const pr = (hoistM.get(pnm) ?? null);
    const hv = nth(0n, pr);
    const hs = nth(1n, pr);
    const i1 = xaAirMkInst([[hv, "i64"]], "l.val.bits", [[sym("var"), pnm]], null, null, null);
    const i2 = xaAirMkInst([[hs, "i64"]], "l.sar", [[sym("var"), hv], [sym("imm-i"), 3n]], null, null, null);
    return xaAirR11ucHoistIs(tail(ks), hoistM, cons(i2, cons(i1, acc)));
  }
}

// local
function xaAirR11ucPrefixEnd(iv: readonly unknown[], i: bigint, n: bigint): unknown {
  if ((i >= n)) {
    return i;
  } else {
    const op = al_str(xaAirInstOp(al_vec_ref(iv, i)));
    if ((al_equal(op, "h.refine") || al_equal(op, "h.arena.enter") || al_equal(op, "h.arena.exit"))) {
      return xaAirR11ucPrefixEnd(iv, al_wrap((i + 1n)), n);
    } else {
      return i;
    }
  }
}

export function xaAirOptR11UntagCmpFn(fn: unknown): unknown {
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
      if ((!(xaListLen(rpo) === nb))) {
        return fn;
      } else {
        const pc = xaAirOptLDpPredCounts(blks, 0n, nb, bi, new Map());
        const b0 = al_vec_ref(blks, 0n);
        const b0nm = al_str(xaAirBlkName(b0));
        const b0Np = al_bool(((() => {
          const c = (pc.get(0n) ?? null);
          if ((c === null)) {
            return 0n;
          } else {
            return c;
          }
        })() <= 2n));
        const invM = (
          al_truthy(b0Np)
            ? xaAirR11ucInvFixPs(xaAirBlkParams(b0), 0n, blks, nb, b0nm, true, new Map())
            : new Map()
        );
        const swM = nth(0n, xaAirR5uaScanRpo(rpo, blks, vt, new Map(), new Map(), new Map(), new Map()));
        const sr = xaAirR11ucScanBlks(blks, 0n, nb, vt, swM, invM, new Map(), new Map());
        const sh3M = head(sr);
        const vbM = tail(sr);
        if ((al_len(sh3M) === 0n)) {
          return fn;
        } else {
          const iv0 = xaAirBlkInsts(b0);
          const pe0 = xaAirR11ucPrefixEnd(iv0, 0n, al_len(iv0));
          const exM = xaAirR11ucB0Exist(iv0, 0n, al_len(iv0), invM, new Map(), new Map());
          const rr = xaAirR11ucRwBlks(blks, 0n, nb, pe0, sh3M, vbM, exM, new Map(), vt, new Map(), null, null);
          if ((!(al_truthy(nth(2n, rr))))) {
            return fn;
          } else {
            const b1 = nth(0n, rr);
            const hm = nth(1n, rr);
            const b2 = (
              (al_len(hm) === 0n)
                ? b1
                : (() => {
                  const nb0 = al_vec_ref(b1, 0n);
                  const niv0 = xaAirBlkInsts(nb0);
                  const pe = xaAirR11ucPrefixEnd(niv0, 0n, al_len(niv0));
                  const his = xaAirR11ucHoistIs(mapKeys(hm), hm, null);
                  const fiv = xaAirListToVec(
                    xaAppendFast(
                      reverse(xaAirOptGvnPrefix(niv0, 0n, pe, null)),
                      xaAppendFast(his, reverse(xaAirOptGvnPrefix(niv0, pe, al_len(niv0), null)))
                    )
                  );
                  return xaAirR2ApplyEdits(
                    b1,
                    0n,
                    nb,
                    mapPut(new Map(), 0n, xaAirMkBlk(0n, b0nm, xaAirBlkParams(nb0), fiv, xaAirBlkTerm(nb0), xaAirBlkAttrs(nb0))),
                    null
                  );
                })()
            );
            return xaAirOptLCfgDce(xaAirOptRebuildFn(fn, b2));
          }
        }
      }
    }
  }
}

// local
function xaAirR11ssI32OpP(op: unknown, i32M: unknown): unknown {
  const tg = xaAirVOpTag(op);
  if (al_eq(tg, sym("var"))) {
    return al_bool(i32M.has(xaAirVOpArg1(op)));
  } else if (al_eq(tg, sym("imm-i"))) {
    const v = xaAirVOpArg1(op);
    return (
      al_truthy(xaAirS3FixnumP(v))
        ? (al_bool((v >= -2147483648n)) && al_bool((v <= 2147483647n)))
        : null
    );
  } else {
    return null;
  }
}

// local
function xaAirR11ssX8OpP(op: unknown, x8M: unknown): unknown {
  const tg = xaAirVOpTag(op);
  if (al_eq(tg, sym("var"))) {
    return al_bool(x8M.has(xaAirVOpArg1(op)));
  } else if (al_eq(tg, sym("imm-i"))) {
    const v = xaAirVOpArg1(op);
    return (
      al_truthy(xaAirS3FixnumP(v))
        ? (al_bool(((v & 7n) === 0n)) && (al_bool((v >= -17179869184n)) && al_bool((v <= 17179869176n))))
        : null
    );
  } else {
    return null;
  }
}

// local
function xaAirR11ssI32fParamP(p: unknown): unknown {
  return (
    al_equal(al_str(xaAirVParamType(p)), "val")
      ? ((xaListLen(p) >= 3n) ? xaAirR11ssI32fFs(nth(2n, p), null, null) : null)
      : null
  );
}

// local
function xaAirR11ssI32fFs(fs: unknown, hf: unknown, hr: unknown): unknown {
  if ((fs === null)) {
    return (al_truthy(hf) ? hr : null);
  } else if (al_equal(al_str(head(fs)), "fix")) {
    return xaAirR11ssI32fFs(tail(fs), true, hr);
  } else if ((pairp(head(fs)) &&
    al_equal(al_str(head(head(fs))), "range") &&
    (xaListLen(head(fs)) === 3n) &&
    al_truthy(xaAirS3FixnumP(nth(1n, head(fs)))) &&
    al_truthy(xaAirS3FixnumP(nth(2n, head(fs)))) &&
    (nth(1n, head(fs)) >= -2147483648n) &&
    (nth(2n, head(fs)) <= 2147483647n))) {
    return xaAirR11ssI32fFs(tail(fs), hf, true);
  } else {
    return xaAirR11ssI32fFs(tail(fs), hf, hr);
  }
}

// local
function xaAirR11ssCollectI32f(blks: readonly unknown[], b: bigint, nb: bigint, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    return xaAirR11ssCollectI32f(blks, al_wrap((b + 1n)), nb, xaAirR11ssCi32fPs(xaAirBlkParams(al_vec_ref(blks, b)), m));
  }
}

// local
function xaAirR11ssCi32fPs(ps: unknown, m: unknown): unknown {
  if ((ps === null)) {
    return m;
  } else {
    const p = head(ps);
    return xaAirR11ssCi32fPs(tail(ps), (al_truthy(xaAirR11ssI32fParamP(p)) ? mapPut(m, xaAirVParamName(p), true) : m));
  }
}

// local
function xaAirR11ssScanIv(iv: readonly unknown[], i: bigint, n: bigint, vt: unknown, i32fM: unknown, i32M: unknown, x8M: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [i32M, x8M, chg];
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const d = xaAirR4OneDst(ins);
    if (((d === null) || (!(al_equal(al_str(xaAirVDstType(head(xaAirInstDsts(ins)))), "i64"))))) {
      return xaAirR11ssScanIv(iv, al_wrap((i + 1n)), n, vt, i32fM, i32M, x8M, chg);
    } else if (((!i32M.has(d)) &&
      al_equal(op, "l.sext") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i64") &&
      al_truthy((() => {
        const sty = al_str(xaAirVOpType(nth(1n, as), vt));
        return (al_equal(sty, "i32") || (al_equal(sty, "i16") || (al_equal(sty, "i8") || al_equal(sty, "b1"))));
      })()))) {
      return xaAirR11ssScanIv(iv, al_wrap((i + 1n)), n, vt, i32fM, mapPut(i32M, d, true), x8M, true);
    } else if (((!i32M.has(d)) &&
      al_equal(op, "l.zext") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i64") &&
      al_truthy((() => {
        const sty = al_str(xaAirVOpType(nth(1n, as), vt));
        return (al_equal(sty, "i16") || (al_equal(sty, "i8") || al_equal(sty, "b1")));
      })()))) {
      return xaAirR11ssScanIv(iv, al_wrap((i + 1n)), n, vt, i32fM, mapPut(i32M, d, true), x8M, true);
    } else if (((!i32M.has(d)) &&
      al_equal(op, "l.select") &&
      (xaListLen(as) === 3n) &&
      al_truthy(xaAirR11ssI32OpP(nth(1n, as), i32M)) &&
      al_truthy(xaAirR11ssI32OpP(nth(2n, as), i32M)))) {
      return xaAirR11ssScanIv(iv, al_wrap((i + 1n)), n, vt, i32fM, mapPut(i32M, d, true), x8M, true);
    } else if (((!i32M.has(d)) &&
      al_equal(op, "l.sar") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      x8M.has(xaAirVOpArg1(nth(0n, as))) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), 3n))) {
      return xaAirR11ssScanIv(iv, al_wrap((i + 1n)), n, vt, i32fM, mapPut(i32M, d, true), x8M, true);
    } else if (((!x8M.has(d)) &&
      al_equal(op, "l.val.bits") &&
      (xaListLen(as) === 1n) &&
      al_eq(xaAirVOpTag(head(as)), sym("var")) &&
      i32fM.has(xaAirVOpArg1(head(as))))) {
      return xaAirR11ssScanIv(iv, al_wrap((i + 1n)), n, vt, i32fM, i32M, mapPut(x8M, d, true), true);
    } else if (((!x8M.has(d)) &&
      al_equal(op, "l.shl") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      i32M.has(xaAirVOpArg1(nth(0n, as))) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), 3n))) {
      return xaAirR11ssScanIv(iv, al_wrap((i + 1n)), n, vt, i32fM, i32M, mapPut(x8M, d, true), true);
    } else {
      return xaAirR11ssScanIv(iv, al_wrap((i + 1n)), n, vt, i32fM, i32M, x8M, chg);
    }
  }
}

// local
function xaAirR11ssScanBlks(blks: readonly unknown[], b: bigint, nb: bigint, vt: unknown, i32fM: unknown, i32M: unknown, x8M: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return [i32M, x8M, chg];
  } else {
    const iv = xaAirBlkInsts(al_vec_ref(blks, b));
    const r = xaAirR11ssScanIv(iv, 0n, al_len(iv), vt, i32fM, i32M, x8M, chg);
    return xaAirR11ssScanBlks(blks, al_wrap((b + 1n)), nb, vt, i32fM, nth(0n, r), nth(1n, r), nth(2n, r));
  }
}

// local
function xaAirR11ssEdgesOk(blks: readonly unknown[], b: bigint, nb: bigint, tnm: string, pi: bigint, pn: string, m: unknown, isX8: unknown, seen: unknown): unknown {
  if (al_eq(seen, sym("bad"))) {
    return sym("bad");
  } else if ((b >= nb)) {
    return seen;
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blks, b));
    if ((tm === null)) {
      return xaAirR11ssEdgesOk(blks, al_wrap((b + 1n)), nb, tnm, pi, pn, m, isX8, seen);
    } else {
      const r = xaAirR11ssOpsOk(xaAirTermArgs(tm), tnm, pi, pn, m, isX8, seen);
      return xaAirR11ssEdgesOk(blks, al_wrap((b + 1n)), nb, tnm, pi, pn, m, isX8, r);
    }
  }
}

// local
function xaAirR11ssOpsOk(ops: unknown, tnm: string, pi: bigint, pn: string, m: unknown, isX8: unknown, seen: unknown): unknown {
  if ((al_eq(seen, sym("bad")) || (ops === null))) {
    return seen;
  } else {
    const o = head(ops);
    const tg = xaAirVOpTag(o);
    if ((al_eq(tg, sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(o)), tnm))) {
      const as = xaAirVOpArg2(o);
      if ((pi >= xaListLen(as))) {
        return sym("bad");
      } else {
        const a = nth(pi, as);
        if ((al_eq(xaAirVOpTag(a), sym("var")) && al_equal(xaAirVOpArg1(a), pn))) {
          return xaAirR11ssOpsOk(tail(ops), tnm, pi, pn, m, isX8, seen);
        } else if (al_truthy((al_truthy(isX8) ? xaAirR11ssX8OpP(a, m) : xaAirR11ssI32OpP(a, m)))) {
          return xaAirR11ssOpsOk(tail(ops), tnm, pi, pn, m, isX8, true);
        } else {
          return sym("bad");
        }
      }
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirR11ssOpsOk(cons(nth(2n, o), tail(ops)), tnm, pi, pn, m, isX8, seen);
    } else {
      return xaAirR11ssOpsOk(tail(ops), tnm, pi, pn, m, isX8, seen);
    }
  }
}

// local
function xaAirR11ssScanPs(ps: unknown, pi: bigint, blks: readonly unknown[], nb: bigint, tnm: string, i32M: unknown, x8M: unknown, chg: unknown): unknown {
  if ((ps === null)) {
    return [i32M, x8M, chg];
  } else {
    const p = head(ps);
    const pn = xaAirVParamName(p);
    if ((!(al_equal(al_str(xaAirVParamType(p)), "i64")))) {
      return xaAirR11ssScanPs(tail(ps), al_wrap((pi + 1n)), blks, nb, tnm, i32M, x8M, chg);
    } else {
      const ok32 = (
        al_bool((!i32M.has(pn))) &&
        al_eq(xaAirR11ssEdgesOk(blks, 0n, nb, tnm, pi, pn, i32M, null, null), true)
      );
      const okx8 = (
        al_bool((!x8M.has(pn))) &&
        al_eq(xaAirR11ssEdgesOk(blks, 0n, nb, tnm, pi, pn, x8M, true, null), true)
      );
      return xaAirR11ssScanPs(tail(ps), al_wrap((pi + 1n)), blks, nb, tnm, (al_truthy(ok32) ? mapPut(i32M, pn, true) : i32M), (al_truthy(okx8) ? mapPut(x8M, pn, true) : x8M), (al_truthy(chg) ? chg : (al_truthy(ok32) ? ok32 : okx8)));
    }
  }
}

// local
function xaAirR11ssScanPblks(blks: readonly unknown[], b: bigint, nb: bigint, it: unknown, i32M: unknown, x8M: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return [i32M, x8M, chg];
  } else {
    const blk = al_vec_ref(blks, b);
    const bnm = al_str(xaAirBlkName(blk));
    if ((al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) || it.has(bnm))) {
      return xaAirR11ssScanPblks(blks, al_wrap((b + 1n)), nb, it, i32M, x8M, chg);
    } else {
      const r = xaAirR11ssScanPs(xaAirBlkParams(blk), 0n, blks, nb, bnm, i32M, x8M, chg);
      return xaAirR11ssScanPblks(blks, al_wrap((b + 1n)), nb, it, nth(0n, r), nth(1n, r), nth(2n, r));
    }
  }
}

// local
function xaAirR11ssFix(blks: readonly unknown[], nb: bigint, it: unknown, vt: unknown, i32fM: unknown, i32M: unknown, x8M: unknown, rem: bigint): unknown {
  if ((rem <= 0n)) {
    return cons(i32M, x8M);
  } else {
    const r1 = xaAirR11ssScanBlks(blks, 0n, nb, vt, i32fM, i32M, x8M, null);
    const r2 = xaAirR11ssScanPblks(blks, 1n, nb, it, nth(0n, r1), nth(1n, r1), nth(2n, r1));
    if (al_truthy(nth(2n, r2))) {
      return xaAirR11ssFix(blks, nb, it, vt, i32fM, nth(0n, r2), nth(1n, r2), al_wrap((rem - 1n)));
    } else {
      return cons(nth(0n, r2), nth(1n, r2));
    }
  }
}

// local
function xaAirR11ssCollectMaps(blks: readonly unknown[], b: bigint, nb: bigint, i32M: unknown, m8: unknown, trM: unknown, srM: unknown): unknown {
  if ((b >= nb)) {
    return cons(trM, srM);
  } else {
    const iv = xaAirBlkInsts(al_vec_ref(blks, b));
    const r = xaAirR11ssCmIv(iv, 0n, al_len(iv), i32M, m8, trM, srM);
    return xaAirR11ssCollectMaps(blks, al_wrap((b + 1n)), nb, i32M, m8, head(r), tail(r));
  }
}

// local
function xaAirR11ssCmIv(iv: readonly unknown[], i: bigint, n: bigint, i32M: unknown, m8: unknown, trM: unknown, srM: unknown): unknown {
  if ((i >= n)) {
    return cons(trM, srM);
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const d = xaAirR4OneDst(ins);
    if (((!(d === null)) &&
      al_equal(op, "l.trunc") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i32") &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      i32M.has(xaAirVOpArg1(nth(1n, as))))) {
      return xaAirR11ssCmIv(iv, al_wrap((i + 1n)), n, i32M, m8, mapPut(trM, d, xaAirVOpArg1(nth(1n, as))), srM);
    } else if (((!(d === null)) &&
      al_equal(op, "l.sar") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      m8.has(xaAirVOpArg1(nth(0n, as))) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), 3n))) {
      return xaAirR11ssCmIv(iv, al_wrap((i + 1n)), n, i32M, m8, trM, mapPut(srM, d, xaAirVOpArg1(nth(0n, as))));
    } else {
      return xaAirR11ssCmIv(iv, al_wrap((i + 1n)), n, i32M, m8, trM, srM);
    }
  }
}

/**
 * Collect all rewrite candidates `d -> rep` without deleting yet, transitively resolve chains (`d2 -> d1 -> x`)
 * so NO surviving reference can ever name a deleted instruction, then drop only resolved keys and substitute!
 */
// local
function xaAirR11ssFindIv(fn: unknown, blks: readonly unknown[], iv: readonly unknown[], i: bigint, n: bigint, trM: unknown, srM: unknown, subM: unknown): unknown {
  if ((i >= n)) {
    return subM;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const d = xaAirR4OneDst(ins);
    const rep = (((!(d === null)) &&
      (xaAirInstFacts(ins) === null) &&
      al_equal(op, "l.sext") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i64") &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      trM.has(xaAirVOpArg1(nth(1n, as))) &&
      al_truthy(xaAirR2uFactsCleanP(fn, blks, mapPut(new Map(), d, true)))) ? (trM.get(xaAirVOpArg1(nth(1n, as))) ?? null) : (((!(d === null)) &&
      (xaAirInstFacts(ins) === null) &&
      al_equal(op, "l.shl") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      srM.has(xaAirVOpArg1(nth(0n, as))) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), 3n) &&
      al_truthy(xaAirR2uFactsCleanP(fn, blks, mapPut(new Map(), d, true)))) ? (srM.get(xaAirVOpArg1(nth(0n, as))) ?? null) : null));
    return xaAirR11ssFindIv(fn, blks, iv, al_wrap((i + 1n)), n, trM, srM, (((!(rep === null)) && (!(al_equal(rep, d)))) ? mapPut(subM, d, rep) : subM));
  }
}

// local
function xaAirR11ssFindBlks(fn: unknown, blks: readonly unknown[], b: bigint, nb: bigint, trM: unknown, srM: unknown, subM: unknown): unknown {
  if ((b >= nb)) {
    return subM;
  } else {
    const iv = xaAirBlkInsts(al_vec_ref(blks, b));
    return xaAirR11ssFindBlks(fn, blks, al_wrap((b + 1n)), nb, trM, srM, xaAirR11ssFindIv(fn, blks, iv, 0n, al_len(iv), trM, srM, subM));
  }
}

// local
function xaAirR11ssChase(v: unknown, rawM: unknown, fuel: bigint): unknown {
  if ((fuel <= 0n)) {
    return null;
  } else if (rawM.has(v)) {
    return xaAirR11ssChase((rawM.get(v) ?? null), rawM, al_wrap((fuel - 1n)));
  } else {
    return v;
  }
}

// local
function xaAirR11ssResolve(ks: unknown, rawM: unknown, outM: unknown): unknown {
  if ((ks === null)) {
    return outM;
  } else {
    const d = head(ks);
    const fin = xaAirR11ssChase((rawM.get(d) ?? null), rawM, 32n);
    return xaAirR11ssResolve(tail(ks), rawM, (((!(fin === null)) && (!(al_equal(fin, d)))) ? mapPut(outM, d, [sym("var"), fin]) : outM));
  }
}

// local
function xaAirR11ssDropIv(iv: readonly unknown[], i: bigint, n: bigint, dropM: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return cons((al_truthy(chg) ? xaAirListToVec(reverse(acc)) : iv), chg);
  } else {
    const ins = al_vec_ref(iv, i);
    const d = xaAirR4OneDst(ins);
    if (((!(d === null)) && dropM.has(d))) {
      return xaAirR11ssDropIv(iv, al_wrap((i + 1n)), n, dropM, acc, true);
    } else {
      return xaAirR11ssDropIv(iv, al_wrap((i + 1n)), n, dropM, cons(ins, acc), chg);
    }
  }
}

// local
function xaAirR11ssDropBlks(blks: readonly unknown[], b: bigint, nb: bigint, dropM: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blks, b);
    const iv = xaAirBlkInsts(blk);
    const r = xaAirR11ssDropIv(iv, 0n, al_len(iv), dropM, null, null);
    const nbk = (
      al_truthy(tail(r))
        ? xaAirMkBlk(
          b,
          xaAirBlkName(blk),
          xaAirBlkParams(blk),
          head(r),
          xaAirBlkTerm(blk),
          xaAirBlkAttrs(blk)
        )
        : blk
    );
    return xaAirR11ssDropBlks(blks, al_wrap((b + 1n)), nb, dropM, cons(nbk, acc));
  }
}

// local
function xaAirR11ssRounds(fn: unknown, rem: bigint): unknown {
  if ((rem <= 0n)) {
    return fn;
  } else {
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    if (((nb < 1n) || (!(al_truthy(xaAirR4NoRegP(blks, 0n, nb)))))) {
      return fn;
    } else {
      const vt = xaAirFnValtbl(fn);
      const it = xaAirDbpInstTgtsBlks(blks, 0n, nb, new Map());
      const i32fM = xaAirR11ssCollectI32f(blks, 0n, nb, new Map());
      const fx_2 = xaAirR11ssFix(blks, nb, it, vt, i32fM, new Map(), new Map(), 4n);
      const m8 = xaAirR6R3lpCollectM8(blks, nb, null, vt);
      const cm = xaAirR11ssCollectMaps(blks, 0n, nb, head(fx_2), m8, new Map(), new Map());
      if (((al_len(head(cm)) === 0n) && (al_len(tail(cm)) === 0n))) {
        return fn;
      } else {
        const rawM = xaAirR11ssFindBlks(fn, blks, 0n, nb, head(cm), tail(cm), new Map());
        const subM = ((al_len(rawM) === 0n) ? new Map() : xaAirR11ssResolve(mapKeys(rawM), rawM, new Map()));
        if ((al_len(subM) === 0n)) {
          return fn;
        } else {
          const b0 = xaAirR11ssDropBlks(blks, 0n, nb, subM, null);
          const b1 = xaAirR5SubBlks(b0, 0n, nb, subM, null);
          const f1 = xaAirOptLCfgDce(xaAirOptLFnCore(xaAirOptRebuildFn(fn, b1)));
          return xaAirR11ssRounds(f1, al_wrap((rem - 1n)));
        }
      }
    }
  }
}

export function xaAirOptR11I32SextShlFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    return xaAirR11ssRounds(fn, 3n);
  }
}

/** Map `v -> (untagged-i64-op)` for `(h.const (i K))` (`K` in `i32`) and `(l.fix.word (l.shl u 3)) (tag0)`. */
// local
function xaAirR12fsScanIv(iv: readonly unknown[], i: bigint, n: bigint, shlM: unknown, vm: unknown): unknown {
  if ((i >= n)) {
    return vm;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const d = xaAirR4OneDst(ins);
    const as = xaAirInstArgs(ins);
    if (((!(d === null)) &&
      al_equal(op, "h.const") &&
      (xaListLen(as) === 1n) &&
      al_eq(xaAirVOpTag(head(as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(head(as)))) &&
      (xaAirVOpArg1(head(as)) >= -2147483648n) &&
      (xaAirVOpArg1(head(as)) <= 2147483647n))) {
      return xaAirR12fsScanIv(iv, al_wrap((i + 1n)), n, shlM, mapPut(vm, d, [sym("imm-i"), xaAirVOpArg1(head(as))]));
    } else if (((!(d === null)) &&
      al_equal(op, "l.fix.word") &&
      (xaListLen(as) === 1n) &&
      al_eq(xaAirVOpTag(head(as)), sym("var")) &&
      al_truthy(xaAirOptKdAttrTrueP(xaAirInstAttrs(ins), "tag0")) &&
      shlM.has(xaAirVOpArg1(head(as))))) {
      return xaAirR12fsScanIv(iv, al_wrap((i + 1n)), n, shlM, mapPut(vm, d, [sym("var"), (shlM.get(xaAirVOpArg1(head(as))) ?? null)]));
    } else {
      return xaAirR12fsScanIv(iv, al_wrap((i + 1n)), n, shlM, vm);
    }
  }
}

// local
function xaAirR12fsScanBlks(blks: readonly unknown[], b: bigint, nb: bigint, shlM: unknown, vm: unknown): unknown {
  if ((b >= nb)) {
    return vm;
  } else {
    const iv = xaAirBlkInsts(al_vec_ref(blks, b));
    return xaAirR12fsScanBlks(blks, al_wrap((b + 1n)), nb, shlM, xaAirR12fsScanIv(iv, 0n, al_len(iv), shlM, vm));
  }
}

// local
function xaAirR12fsFactsOkP(fs: unknown): unknown {
  return (
    al_bool((fs === null)) ||
    (pairp(fs) && (al_bool((tail(fs) === null)) && al_equal(al_str(head(fs)), "fix")))
  );
}

// local
function xaAirR12fsRwIv(iv: readonly unknown[], i: bigint, n: bigint, vm: unknown, vt: unknown, tk: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [(al_truthy(chg) ? xaAirListToVec(reverse(acc)) : iv), tk, chg];
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const d = xaAirR4OneDst(ins);
    if (((!(d === null)) &&
      al_equal(op, "l.select") &&
      (xaListLen(as) === 3n) &&
      al_equal(al_str(xaAirVDstType(head(xaAirInstDsts(ins)))), "val") &&
      al_truthy(xaAirR12fsFactsOkP(xaAirInstFacts(ins))) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      vm.has(xaAirVOpArg1(nth(1n, as))) &&
      al_eq(xaAirVOpTag(nth(2n, as)), sym("var")) &&
      vm.has(xaAirVOpArg1(nth(2n, as))))) {
      const u0 = (vm.get(xaAirVOpArg1(nth(1n, as))) ?? null);
      const u1 = (vm.get(xaAirVOpArg1(nth(2n, as))) ?? null);
      const du = xaAirOptLoopFreshBlk("_r12fs_u_", "", al_len(tk), vt, tk);
      const tk1 = mapPut(tk, du, true);
      const ds = xaAirOptLoopFreshBlk("_r12fs_s_", "", al_len(tk1), vt, tk1);
      const tk2 = mapPut(tk1, ds, true);
      const iSel = xaAirMkInst([[du, "i64"]], "l.select", [nth(0n, as), u0, u1], null, xaAirInstSrc(ins), null);
      const iShl = xaAirMkInst(
        [[ds, "i64"]],
        "l.shl",
        [[sym("var"), du], [sym("imm-i"), 3n]],
        null,
        xaAirInstSrc(ins),
        null
      );
      const iFw = xaAirMkInst(
        xaAirInstDsts(ins),
        "l.fix.word",
        [[sym("var"), ds]],
        xaAirInstFacts(ins),
        xaAirInstSrc(ins),
        [["tag0", true]]
      );
      return xaAirR12fsRwIv(iv, al_wrap((i + 1n)), n, vm, vt, tk2, cons(iFw, cons(iShl, cons(iSel, acc))), true);
    } else {
      return xaAirR12fsRwIv(iv, al_wrap((i + 1n)), n, vm, vt, tk, cons(ins, acc), chg);
    }
  }
}

// local
function xaAirR12fsRwBlks(blks: readonly unknown[], b: bigint, nb: bigint, vm: unknown, vt: unknown, tk: unknown, acc: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return cons((al_truthy(chg) ? xaAirListToVec(reverse(acc)) : blks), chg);
  } else {
    const blk = al_vec_ref(blks, b);
    const iv = xaAirBlkInsts(blk);
    const r = xaAirR12fsRwIv(iv, 0n, al_len(iv), vm, vt, tk, null, null);
    if (al_truthy(nth(2n, r))) {
      return xaAirR12fsRwBlks(blks, al_wrap((b + 1n)), nb, vm, vt, nth(1n, r), cons(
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
      return xaAirR12fsRwBlks(blks, al_wrap((b + 1n)), nb, vm, vt, nth(1n, r), cons(blk, acc), chg);
    }
  }
}

// local
function xaAirR12fsRounds(fn: unknown, rem: bigint, chg: unknown): unknown {
  if ((rem <= 0n)) {
    return cons(fn, chg);
  } else {
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    if (((nb < 1n) || (!(al_truthy(xaAirR4NoRegP(blks, 0n, nb)))))) {
      return cons(fn, chg);
    } else {
      const vt = xaAirFnValtbl(fn);
      const it = xaAirDbpInstTgtsBlks(blks, 0n, nb, new Map());
      const i32fM = xaAirR11ssCollectI32f(blks, 0n, nb, new Map());
      const i32M = head(xaAirR11ssFix(blks, nb, it, vt, i32fM, new Map(), new Map(), 4n));
      const shlM = xaAirR10fmScanShlBlks(blks, 0n, nb, xaAirR12fsI32ToSw(mapKeys(i32M), new Map()), new Map());
      const vm = xaAirR12fsScanBlks(blks, 0n, nb, shlM, new Map());
      if ((al_len(vm) === 0n)) {
        return cons(fn, chg);
      } else {
        const rr = xaAirR12fsRwBlks(blks, 0n, nb, vm, vt, new Map(), null, null);
        if ((!al_truthy(tail(rr)))) {
          return cons(fn, chg);
        } else {
          const f1 = xaAirOptLCfgDce(xaAirOptLFnCore(xaAirOptRebuildFn(fn, head(rr))));
          return xaAirR12fsRounds(f1, al_wrap((rem - 1n)), true);
        }
      }
    }
  }
}

// local
function xaAirR12fsI32ToSw(ks: unknown, m: unknown): unknown {
  if ((ks === null)) {
    return m;
  } else {
    return xaAirR12fsI32ToSw(tail(ks), mapPut(m, head(ks), 32n));
  }
}

export function xaAirOptR12UnboxFixSelFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    return head(xaAirR12fsRounds(fn, 4n, null));
  }
}

/** Classify `h.const` vars by truthiness: `nil -> 0`, `t` or `(i K)` -> `1`! */
// local
function xaAirR12nmScanCIv(iv: readonly unknown[], i: bigint, n: bigint, cm: unknown): unknown {
  if ((i >= n)) {
    return cm;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const d = xaAirR4OneDst(ins);
    const as = xaAirInstArgs(ins);
    if (((!(d === null)) && al_equal(op, "h.const") && (xaListLen(as) === 1n))) {
      const a = head(as);
      const tg = xaAirVOpTag(a);
      if (al_eq(tg, sym("imm-nil"))) {
        return xaAirR12nmScanCIv(iv, al_wrap((i + 1n)), n, mapPut(cm, d, 0n));
      } else if ((al_eq(tg, sym("imm-t")) || al_eq(tg, sym("imm-i")))) {
        return xaAirR12nmScanCIv(iv, al_wrap((i + 1n)), n, mapPut(cm, d, 1n));
      } else {
        return xaAirR12nmScanCIv(iv, al_wrap((i + 1n)), n, cm);
      }
    } else {
      return xaAirR12nmScanCIv(iv, al_wrap((i + 1n)), n, cm);
    }
  }
}

// local
function xaAirR12nmScanCBlks(blks: readonly unknown[], b: bigint, nb: bigint, cm: unknown): unknown {
  if ((b >= nb)) {
    return cm;
  } else {
    const iv = xaAirBlkInsts(al_vec_ref(blks, b));
    return xaAirR12nmScanCBlks(blks, al_wrap((b + 1n)), nb, xaAirR12nmScanCIv(iv, 0n, al_len(iv), cm));
  }
}

/** Also classify `(l.select cond a b)` where `a, b` are in `cm` with opposite nilness -> `(list cond a-nil b-nil)`! */
// local
function xaAirR12nmScanSIv(iv: readonly unknown[], i: bigint, n: bigint, cm: unknown, sm: unknown): unknown {
  if ((i >= n)) {
    return sm;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const d = xaAirR4OneDst(ins);
    const as = xaAirInstArgs(ins);
    if (((!(d === null)) &&
      al_equal(op, "l.select") &&
      (xaListLen(as) === 3n) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      cm.has(xaAirVOpArg1(nth(1n, as))) &&
      al_eq(xaAirVOpTag(nth(2n, as)), sym("var")) &&
      cm.has(xaAirVOpArg1(nth(2n, as))))) {
      return xaAirR12nmScanSIv(iv, al_wrap((i + 1n)), n, cm, mapPut(sm, d, [
        nth(0n, as),
        (cm.get(xaAirVOpArg1(nth(1n, as))) ?? null),
        (cm.get(xaAirVOpArg1(nth(2n, as))) ?? null)
      ]));
    } else {
      return xaAirR12nmScanSIv(iv, al_wrap((i + 1n)), n, cm, sm);
    }
  }
}

// local
function xaAirR12nmScanSBlks(blks: readonly unknown[], b: bigint, nb: bigint, cm: unknown, sm: unknown): unknown {
  if ((b >= nb)) {
    return sm;
  } else {
    const iv = xaAirBlkInsts(al_vec_ref(blks, b));
    return xaAirR12nmScanSBlks(blks, al_wrap((b + 1n)), nb, cm, xaAirR12nmScanSIv(iv, 0n, al_len(iv), cm, sm));
  }
}

/** Verify `pnm` has `uc == 1` used ONLY in `vb = (l.val.bits pnm)` (`uc[vb] == 1`) used ONLY in `(l.eq|l.ne vb (i 7))`. */
// local
function xaAirR12nmFindVb(blks: readonly unknown[], b: bigint, nb: bigint, pnm: string): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const iv = xaAirBlkInsts(al_vec_ref(blks, b));
    const r = xaAirR12nmFvbIv(iv, 0n, al_len(iv), pnm);
    if ((!(r === null))) {
      return r;
    } else {
      return xaAirR12nmFindVb(blks, al_wrap((b + 1n)), nb, pnm);
    }
  }
}

// local
function xaAirR12nmFvbIv(iv: readonly unknown[], i: bigint, n: bigint, pnm: string): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(iv, i);
    const d = xaAirR4OneDst(ins);
    const as = xaAirInstArgs(ins);
    if (((!(d === null)) &&
      (xaAirInstFacts(ins) === null) &&
      al_equal(al_str(xaAirInstOp(ins)), "l.val.bits") &&
      (xaListLen(as) === 1n) &&
      al_eq(xaAirVOpTag(head(as)), sym("var")) &&
      al_equal(xaAirVOpArg1(head(as)), pnm))) {
      return d;
    } else {
      return xaAirR12nmFvbIv(iv, al_wrap((i + 1n)), n, pnm);
    }
  }
}

// local
function xaAirR12nmHasEq7Blks(blks: readonly unknown[], b: bigint, nb: bigint, vb: string): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const iv = xaAirBlkInsts(al_vec_ref(blks, b));
    if (al_truthy(xaAirR12nmHeq7Iv(iv, 0n, al_len(iv), vb))) {
      return true;
    } else {
      return xaAirR12nmHasEq7Blks(blks, al_wrap((b + 1n)), nb, vb);
    }
  }
}

// local
function xaAirR12nmHeq7Iv(iv: readonly unknown[], i: bigint, n: bigint, vb: string): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    if (((al_equal(op, "l.eq") || al_equal(op, "l.ne")) &&
      (xaListLen(as) === 2n) &&
      ((al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
          al_equal(xaAirVOpArg1(nth(0n, as)), vb) &&
          al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
          al_equal(xaAirVOpArg1(nth(1n, as)), 7n)) ||
        (al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
          al_equal(xaAirVOpArg1(nth(1n, as)), vb) &&
          al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-i")) &&
          al_equal(xaAirVOpArg1(nth(0n, as)), 7n))))) {
      return true;
    } else {
      return xaAirR12nmHeq7Iv(iv, al_wrap((i + 1n)), n, vb);
    }
  }
}

// local
function xaAirR12nmCheckRef(ref: unknown, mnm: string, pidx: bigint, cm: unknown, sm: unknown, cnt: bigint): unknown {
  if ((!(al_eq(xaAirVOpTag(ref), sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(ref)), mnm)))) {
    return cnt;
  } else {
    const as = xaAirVOpArg2(ref);
    if ((pidx >= xaListLen(as))) {
      return -1n;
    } else {
      const a = nth(pidx, as);
      if ((al_eq(xaAirVOpTag(a), sym("var")) && (cm.has(xaAirVOpArg1(a)) || sm.has(xaAirVOpArg1(a))))) {
        return al_wrap((cnt + 1n));
      } else {
        return -1n;
      }
    }
  }
}

// local
function xaAirR12nmCheckEdges(blks: readonly unknown[], b: bigint, nb: bigint, mb: bigint, mnm: string, pidx: bigint, cm: unknown, sm: unknown, cnt: bigint): unknown {
  if ((cnt < 0n)) {
    return -1n;
  } else if ((b >= nb)) {
    return cnt;
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blks, b));
    if ((tm === null)) {
      return xaAirR12nmCheckEdges(blks, al_wrap((b + 1n)), nb, mb, mnm, pidx, cm, sm, cnt);
    } else {
      const top = al_str(xaAirTermOp(tm));
      const tas = xaAirTermArgs(tm);
      if ((al_equal(top, "jump") && (xaListLen(tas) === 1n))) {
        const r0 = nth(0n, tas);
        const h = (al_eq(xaAirVOpTag(r0), sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(r0)), mnm));
        if ((al_truthy(h) && (b === mb))) {
          return -1n;
        } else {
          return xaAirR12nmCheckEdges(blks, al_wrap((b + 1n)), nb, mb, mnm, pidx, cm, sm, xaAirR12nmCheckRef(r0, mnm, pidx, cm, sm, cnt));
        }
      } else if ((al_equal(top, "br") && (xaListLen(tas) === 3n))) {
        const r1 = nth(1n, tas);
        const r2 = nth(2n, tas);
        const h1 = (al_eq(xaAirVOpTag(r1), sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(r1)), mnm));
        const h2 = (al_eq(xaAirVOpTag(r2), sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(r2)), mnm));
        if (((al_truthy(h1) || al_truthy(h2)) && (b === mb))) {
          return -1n;
        } else {
          const c1 = xaAirR12nmCheckRef(r1, mnm, pidx, cm, sm, cnt);
          const c2 = ((c1 < 0n) ? -1n : xaAirR12nmCheckRef(r2, mnm, pidx, cm, sm, c1));
          return xaAirR12nmCheckEdges(blks, al_wrap((b + 1n)), nb, mb, mnm, pidx, cm, sm, c2);
        }
      } else {
        if (al_truthy(xaAirR9umRefsBlkP(tas, mnm))) {
          return -1n;
        } else {
          return xaAirR12nmCheckEdges(blks, al_wrap((b + 1n)), nb, mb, mnm, pidx, cm, sm, cnt);
        }
      }
    }
  }
}

// local
function xaAirR12nmFindPs(fn: unknown, blks: readonly unknown[], nb: bigint, mb: bigint, mnm: string, ps: unknown, pidx: bigint, ucM: unknown, cm: unknown, sm: unknown): unknown {
  if ((ps === null)) {
    return null;
  } else {
    const p = head(ps);
    const pnm = xaAirVParamName(p);
    if ((al_equal(al_str(xaAirVParamType(p)), "val") &&
      (xaAirVParamFacts(p) === null) &&
      al_equal((ucM.get(pnm) ?? null), 1n) &&
      al_truthy(xaAirR2uFactsCleanP(fn, blks, mapPut(new Map(), pnm, true))) &&
      (xaAirR12nmCheckEdges(blks, 0n, nb, mb, mnm, pidx, cm, sm, 0n) >= 2n))) {
      const vb = xaAirR12nmFindVb(blks, 0n, nb, pnm);
      if (((!(vb === null)) &&
        al_equal((ucM.get(vb) ?? null), 1n) &&
        al_truthy(xaAirR2uFactsCleanP(fn, blks, mapPut(new Map(), vb, true))) &&
        al_truthy(xaAirR12nmHasEq7Blks(blks, 0n, nb, vb)))) {
        return [mb, mnm, pidx, pnm, vb];
      } else {
        return xaAirR12nmFindPs(fn, blks, nb, mb, mnm, tail(ps), al_wrap((pidx + 1n)), ucM, cm, sm);
      }
    } else {
      return xaAirR12nmFindPs(fn, blks, nb, mb, mnm, tail(ps), al_wrap((pidx + 1n)), ucM, cm, sm);
    }
  }
}

// local
function xaAirR12nmFind(fn: unknown, blks: readonly unknown[], b: bigint, nb: bigint, pc: unknown, it: unknown, ucM: unknown, cm: unknown, sm: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const blk = al_vec_ref(blks, b);
    const bnm = al_str(xaAirBlkName(blk));
    const at = xaAirBlkAttrs(blk);
    const ps = xaAirBlkParams(blk);
    const k = (() => {
      const c = (pc.get(b) ?? null);
      if ((c === null)) {
        return 0n;
      } else {
        return c;
      }
    })();
    if (((ps === null) ||
      (k < 2n) ||
      al_truthy(xaAirVHasAttrP(at, "loop-header")) ||
      al_truthy(xaAirVHasAttrP(at, "handler")) ||
      it.has(bnm))) {
      return xaAirR12nmFind(fn, blks, al_wrap((b + 1n)), nb, pc, it, ucM, cm, sm);
    } else {
      const hit = xaAirR12nmFindPs(fn, blks, nb, b, bnm, ps, 0n, ucM, cm, sm);
      if ((!(hit === null))) {
        return hit;
      } else {
        return xaAirR12nmFind(fn, blks, al_wrap((b + 1n)), nb, pc, it, ucM, cm, sm);
      }
    }
  }
}

// local
function xaAirR12nmRwRef(ref: unknown, mnm: string, pidx: bigint, cm: unknown, sm: unknown, vt: unknown, tk: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(ref), sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(ref)), mnm)))) {
    return [ref, null, tk];
  } else {
    const as = xaAirVOpArg2(ref);
    const v = xaAirVOpArg1(nth(pidx, as));
    if (cm.has(v)) {
      return [
        [
          sym("blk-ref"),
          xaAirVOpArg1(ref),
          xaAirR9umSetNth(as, pidx, [sym("imm-i"), (cm.get(v) ?? null)], 0n, null)
        ],
        null,
        tk
      ];
    } else {
      const sp = (sm.get(v) ?? null);
      const dn = xaAirOptLoopFreshBlk("_r12nm_s_", "", al_len(tk), vt, tk);
      const si = xaAirMkInst(
        [[dn, "i64"]],
        "l.select",
        [nth(0n, sp), [sym("imm-i"), nth(1n, sp)], [sym("imm-i"), nth(2n, sp)]],
        null,
        null,
        null
      );
      return [
        [sym("blk-ref"), xaAirVOpArg1(ref), xaAirR9umSetNth(as, pidx, [sym("var"), dn], 0n, null)],
        [si],
        mapPut(tk, dn, true)
      ];
    }
  }
}

// local
function xaAirR12nmRwIv(iv: readonly unknown[], i: bigint, n: bigint, vb: string, pn: string, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const d = xaAirR4OneDst(ins);
    if (((!(d === null)) && al_equal(d, vb))) {
      return xaAirR12nmRwIv(iv, al_wrap((i + 1n)), n, vb, pn, acc);
    } else if (((al_equal(op, "l.eq") || al_equal(op, "l.ne")) &&
      (xaListLen(as) === 2n) &&
      ((al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
          al_equal(xaAirVOpArg1(nth(0n, as)), vb) &&
          al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
          al_equal(xaAirVOpArg1(nth(1n, as)), 7n)) ||
        (al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
          al_equal(xaAirVOpArg1(nth(1n, as)), vb) &&
          al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-i")) &&
          al_equal(xaAirVOpArg1(nth(0n, as)), 7n))))) {
      const ni = xaAirMkInst(
        xaAirInstDsts(ins),
        op,
        [[sym("var"), pn], [sym("imm-i"), 0n]],
        xaAirInstFacts(ins),
        xaAirInstSrc(ins),
        null
      );
      return xaAirR12nmRwIv(iv, al_wrap((i + 1n)), n, vb, pn, cons(ni, acc));
    } else {
      return xaAirR12nmRwIv(iv, al_wrap((i + 1n)), n, vb, pn, cons(ins, acc));
    }
  }
}

// local
function xaAirR12nmRwBlks(blks: readonly unknown[], b: bigint, nb: bigint, mb: bigint, mnm: string, pidx: bigint, vb: string, pn: string, cm: unknown, sm: unknown, vt: unknown, tk: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blks, b);
    const iv1 = xaAirR12nmRwIv(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), vb, pn, null);
    const nps = (
      (b === mb)
        ? xaAirR9umSetNth(xaAirBlkParams(blk), pidx, [pn, "i64"], 0n, null)
        : xaAirBlkParams(blk)
    );
    const tm0 = xaAirBlkTerm(blk);
    const er = (
      (tm0 === null)
        ? [tm0, null, tk]
        : (() => {
          const top = al_str(xaAirTermOp(tm0));
          const tas = xaAirTermArgs(tm0);
          if ((al_equal(top, "jump") && (xaListLen(tas) === 1n))) {
            const r0 = xaAirR12nmRwRef(nth(0n, tas), mnm, pidx, cm, sm, vt, tk);
            return [xaAirMkTerm(top, [nth(0n, r0)], xaAirTermSrc(tm0), xaAirTermAttrs(tm0)), nth(1n, r0), nth(2n, r0)];
          } else if ((al_equal(top, "br") && (xaListLen(tas) === 3n))) {
            const r1 = xaAirR12nmRwRef(nth(1n, tas), mnm, pidx, cm, sm, vt, tk);
            const r2 = xaAirR12nmRwRef(nth(2n, tas), mnm, pidx, cm, sm, vt, nth(2n, r1));
            return [
              xaAirMkTerm(top, [nth(0n, tas), nth(0n, r1), nth(0n, r2)], xaAirTermSrc(tm0), xaAirTermAttrs(tm0)),
              xaAppendFast(nth(1n, r1), nth(1n, r2)),
              nth(2n, r2)
            ];
          } else {
            return [tm0, null, tk];
          }
        })()
    );
    const iv2 = (
      (nth(1n, er) === null)
        ? iv1
        : xaAirListToVec(xaAppendFast(reverse(xaAirOptGvnPrefix(iv1, 0n, al_len(iv1), null)), nth(1n, er)))
    );
    return xaAirR12nmRwBlks(blks, al_wrap((b + 1n)), nb, mb, mnm, pidx, vb, pn, cm, sm, vt, nth(2n, er), cons(xaAirMkBlk(b, xaAirBlkName(blk), nps, iv2, nth(0n, er), xaAirBlkAttrs(blk)), acc));
  }
}

/** Simplify `(l.select (l.eq pn 0) 0 1)` -> `pn` (and `(l.select (l.ne pn 0) 1 0)` -> `pn`) when `pn` is known in `{0, 1}`! */
// local
function xaAirR12nmFoldSelIv(fn: unknown, blks: readonly unknown[], iv: readonly unknown[], i: bigint, n: bigint, pn: string, eq0M: unknown, ne0M: unknown, subM: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [(al_truthy(chg) ? xaAirListToVec(reverse(acc)) : iv), eq0M, ne0M, subM, chg];
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const d = xaAirR4OneDst(ins);
    if (((!(d === null)) &&
      al_equal(op, "l.eq") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, as)), pn) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), 0n))) {
      return xaAirR12nmFoldSelIv(fn, blks, iv, al_wrap((i + 1n)), n, pn, mapPut(eq0M, d, true), ne0M, subM, cons(ins, acc), chg);
    } else if (((!(d === null)) &&
      al_equal(op, "l.ne") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, as)), pn) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), 0n))) {
      return xaAirR12nmFoldSelIv(fn, blks, iv, al_wrap((i + 1n)), n, pn, eq0M, mapPut(ne0M, d, true), subM, cons(ins, acc), chg);
    } else if (((!(d === null)) &&
      (xaAirInstFacts(ins) === null) &&
      al_equal(op, "l.select") &&
      (xaListLen(as) === 3n) &&
      al_equal(al_str(xaAirVDstType(head(xaAirInstDsts(ins)))), "i64") &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      ((eq0M.has(xaAirVOpArg1(nth(0n, as))) &&
          al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
          al_equal(xaAirVOpArg1(nth(1n, as)), 0n) &&
          al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i")) &&
          al_equal(xaAirVOpArg1(nth(2n, as)), 1n)) ||
        (ne0M.has(xaAirVOpArg1(nth(0n, as))) &&
          al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
          al_equal(xaAirVOpArg1(nth(1n, as)), 1n) &&
          al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i")) &&
          al_equal(xaAirVOpArg1(nth(2n, as)), 0n))) &&
      al_truthy(xaAirR2uFactsCleanP(fn, blks, mapPut(new Map(), d, true))))) {
      return xaAirR12nmFoldSelIv(fn, blks, iv, al_wrap((i + 1n)), n, pn, eq0M, ne0M, mapPut(subM, d, [sym("var"), pn]), acc, true);
    } else {
      return xaAirR12nmFoldSelIv(fn, blks, iv, al_wrap((i + 1n)), n, pn, eq0M, ne0M, subM, cons(ins, acc), chg);
    }
  }
}

// local
function xaAirR12nmFoldSelBlks(fn: unknown, blks: readonly unknown[], b: bigint, nb: bigint, pn: string, eq0M: unknown, ne0M: unknown, subM: unknown, acc: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return [(al_truthy(chg) ? xaAirListToVec(reverse(acc)) : blks), subM, chg];
  } else {
    const blk = al_vec_ref(blks, b);
    const iv = xaAirBlkInsts(blk);
    const r = xaAirR12nmFoldSelIv(fn, blks, iv, 0n, al_len(iv), pn, eq0M, ne0M, subM, null, null);
    const nbk = (
      al_truthy(nth(4n, r))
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
    return xaAirR12nmFoldSelBlks(fn, blks, al_wrap((b + 1n)), nb, pn, nth(1n, r), nth(2n, r), nth(3n, r), cons(nbk, acc), (al_truthy(chg) ? chg : nth(4n, r)));
  }
}

// local
function xaAirR12nmRounds(fn: unknown, rem: bigint): unknown {
  if ((rem <= 0n)) {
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
      const ucM = xaAirR5UcBlks(blks, 0n, nb, new Map());
      const cm = xaAirR12nmScanCBlks(blks, 0n, nb, new Map());
      const sm = ((al_len(cm) === 0n) ? new Map() : xaAirR12nmScanSBlks(blks, 0n, nb, cm, new Map()));
      const hit = ((al_len(cm) === 0n) ? null : xaAirR12nmFind(fn, blks, 1n, nb, pc, it, ucM, cm, sm));
      if ((hit === null)) {
        return fn;
      } else {
        const pn = xaAirOptLoopFreshBlk("_r12nm_p_", "", 0n, vt, new Map());
        const b1 = xaAirR12nmRwBlks(blks, 0n, nb, nth(0n, hit), nth(1n, hit), nth(2n, hit), nth(4n, hit), pn, cm, sm, vt, mapPut(new Map(), pn, true), null);
        const f1 = xaAirOptRebuildFn(fn, b1);
        const b1v = xaAirFnBlocks(f1);
        const fr = xaAirR12nmFoldSelBlks(f1, b1v, 0n, al_len(b1v), pn, new Map(), new Map(), new Map(), null, null);
        const b2 = (al_truthy(nth(2n, fr)) ? xaAirR5SubBlks(nth(0n, fr), 0n, al_len(b1v), nth(1n, fr), null) : b1v);
        const f2 = xaAirOptLCfgDce(xaAirOptLFnCore(xaAirOptRebuildFn(f1, b2)));
        return xaAirR12nmRounds(f2, al_wrap((rem - 1n)));
      }
    }
  }
}

export function xaAirOptR12UnboxNilMparamFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    return xaAirR12nmRounds(fn, 4n);
  }
}

// local
function xaAirR13IdomGet(idom: unknown, b: bigint): unknown {
  if (vecp(idom)) {
    return al_vec_ref(idom, b);
  } else {
    return (idom.get(b) ?? null);
  }
}

// local
function xaAirR13DomP(idom: unknown, a: bigint, b: bigint, fuel: bigint): unknown {
  if ((a === b)) {
    return true;
  } else if (((b <= 0n) || (fuel <= 0n))) {
    return null;
  } else {
    const p = xaAirR13IdomGet(idom, b);
    if (((p === null) || (p < 0n) || (p === b))) {
      return null;
    } else {
      return xaAirR13DomP(idom, a, p, al_wrap((fuel - 1n)));
    }
  }
}

/** Collect natural-loop body blocks by backward DFS from each backedge `p -> h` (`dom(h, p)`). */
// local
function xaAirR13LoopWalk(wl: unknown, h: bigint, predsM: unknown, seen: unknown): unknown {
  if ((wl === null)) {
    return seen;
  } else {
    const u = head(wl);
    if (((u === h) || seen.has(u))) {
      return xaAirR13LoopWalk(tail(wl), h, predsM, mapPut(seen, u, true));
    } else {
      return xaAirR13LoopWalk(xaAppendFast((predsM.get(u) ?? null), tail(wl)), h, predsM, mapPut(seen, u, true));
    }
  }
}

// local
function xaAirR13LoopSuccs(tas: unknown, b: bigint, bi: unknown, idom: unknown, nb: bigint, predsM: unknown, lm: unknown): unknown {
  if ((tas === null)) {
    return lm;
  } else {
    const op = head(tas);
    const tg = xaAirVOpTag(op);
    if (al_eq(tg, sym("sw-arm"))) {
      return xaAirR13LoopSuccs(cons(nth(2n, op), tail(tas)), b, bi, idom, nb, predsM, lm);
    } else if (al_eq(tg, sym("blk-ref"))) {
      const h = (bi.get(al_str(xaAirVOpArg1(op))) ?? null);
      return xaAirR13LoopSuccs(tail(tas), b, bi, idom, nb, predsM, (
        ((!(h === null)) && al_truthy(xaAirR13DomP(idom, h, b, nb)))
          ? xaAirR13LoopWalk([b], h, predsM, mapPut(lm, h, true))
          : lm
      ));
    } else {
      return xaAirR13LoopSuccs(tail(tas), b, bi, idom, nb, predsM, lm);
    }
  }
}

// local
function xaAirR13InLoopM(blks: readonly unknown[], b: bigint, nb: bigint, bi: unknown, idom: unknown, predsM: unknown, lm: unknown): unknown {
  if ((b >= nb)) {
    return lm;
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blks, b));
    return xaAirR13InLoopM(blks, al_wrap((b + 1n)), nb, bi, idom, predsM, ((tm === null) ? lm : xaAirR13LoopSuccs(xaAirTermArgs(tm), b, bi, idom, nb, predsM, lm)));
  }
}

// local
function xaAirR13OpsCnt(ops: unknown, nm: string, acc: bigint): unknown {
  if ((ops === null)) {
    return acc;
  } else {
    const op = head(ops);
    const tg = xaAirVOpTag(op);
    if ((al_eq(tg, sym("var")) && al_equal(xaAirVOpArg1(op), nm))) {
      return xaAirR13OpsCnt(tail(ops), nm, al_wrap((acc + 1n)));
    } else if (al_eq(tg, sym("blk-ref"))) {
      return xaAirR13OpsCnt(xaAppendFast(xaAirVOpArg2(op), tail(ops)), nm, acc);
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirR13OpsCnt(cons(nth(2n, op), tail(ops)), nm, acc);
    } else {
      return xaAirR13OpsCnt(tail(ops), nm, acc);
    }
  }
}

// local
function xaAirR13BlkUc(iv: readonly unknown[], i: bigint, n: bigint, nm: string, acc: bigint): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    return xaAirR13BlkUc(iv, al_wrap((i + 1n)), n, nm, xaAirR13OpsCnt(xaAirInstArgs(al_vec_ref(iv, i)), nm, acc));
  }
}

// local
function xaAirR13BlkUsesVarP(blk: unknown, nm: string): unknown {
  const iv = xaAirBlkInsts(blk);
  const tm = xaAirBlkTerm(blk);
  const c1 = xaAirR13BlkUc(iv, 0n, al_len(iv), nm, 0n);
  const c2 = ((tm === null) ? c1 : xaAirR13OpsCnt(xaAirTermArgs(tm), nm, c1));
  return al_bool((c2 > 0n));
}

// local
function xaAirR13UsesDomP(blks: readonly unknown[], k: bigint, nb: bigint, skipB: bigint, domB: bigint, nm: string, idom: unknown): unknown {
  if ((k >= nb)) {
    return true;
  } else if ((k === skipB)) {
    return xaAirR13UsesDomP(blks, al_wrap((k + 1n)), nb, skipB, domB, nm, idom);
  } else if ((al_truthy(xaAirR13BlkUsesVarP(al_vec_ref(blks, k), nm)) &&
    (!(al_truthy(xaAirR13DomP(idom, domB, k, nb)))))) {
    return null;
  } else {
    return xaAirR13UsesDomP(blks, al_wrap((k + 1n)), nb, skipB, domB, nm, idom);
  }
}

// local
function xaAirR13sgFindDef(iv: readonly unknown[], i: bigint, n: bigint, nm: string): unknown {
  if ((i >= n)) {
    return -1n;
  } else if (al_equal(xaAirR4OneDst(al_vec_ref(iv, i)), nm)) {
    return i;
  } else {
    return xaAirR13sgFindDef(iv, al_wrap((i + 1n)), n, nm);
  }
}

// local
function xaAirR13sgMatchChain(iv: readonly unknown[], n: bigint, cnm: string, vt: unknown): unknown {
  const ci = xaAirR13sgFindDef(iv, 0n, n, cnm);
  if ((ci < 0n)) {
    return null;
  } else {
    const cins = al_vec_ref(iv, ci);
    const cas = xaAirInstArgs(cins);
    if ((!(al_equal(al_str(xaAirInstOp(cins)), "l.ult") &&
      (xaAirInstFacts(cins) === null) &&
      (xaAirInstAttrs(cins) === null) &&
      (xaListLen(cas) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, cas)), sym("var"))))) {
      return null;
    } else {
      const anm = xaAirVOpArg1(nth(0n, cas));
      const nop = nth(1n, cas);
      const ai = xaAirR13sgFindDef(iv, 0n, ci, anm);
      if ((ai < 0n)) {
        return null;
      } else {
        const ains = al_vec_ref(iv, ai);
        const aas = xaAirInstArgs(ains);
        if ((!(al_equal(al_str(xaAirInstOp(ains)), "l.add") &&
          (xaAirInstFacts(ains) === null) &&
          (xaAirInstAttrs(ains) === null) &&
          (xaListLen(aas) === 2n)))) {
          return null;
        } else {
          const a0 = nth(0n, aas);
          const a1 = nth(1n, aas);
          const kp = ((al_eq(xaAirVOpTag(a0), sym("imm-i")) && al_eq(xaAirVOpTag(a1), sym("var"))) ? cons(a0, a1) : ((al_eq(xaAirVOpTag(a1), sym("imm-i")) && al_eq(xaAirVOpTag(a0), sym("var"))) ? cons(a1, a0) : null));
          if ((kp === null)) {
            return null;
          } else {
            const kv = xaAirVOpArg1(head(kp));
            const snm = xaAirVOpArg1(tail(kp));
            const si = (
              (al_truthy(xaAirS3FixnumP(kv)) && (kv >= 1n) && (kv <= 1048576n))
                ? xaAirR13sgFindDef(iv, 0n, ai, snm)
                : -1n
            );
            if ((si < 0n)) {
              return null;
            } else {
              const sins = al_vec_ref(iv, si);
              const sas = xaAirInstArgs(sins);
              if ((al_equal(al_str(xaAirInstOp(sins)), "l.shl") &&
                (xaAirInstFacts(sins) === null) &&
                (xaAirInstAttrs(sins) === null) &&
                (xaListLen(sas) === 2n) &&
                al_eq(xaAirVOpTag(nth(0n, sas)), sym("var")) &&
                al_equal(al_str(xaAirVOpType(nth(0n, sas), vt)), "i64") &&
                al_eq(xaAirVOpTag(nth(1n, sas)), sym("imm-i")) &&
                al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, sas)))) &&
                (xaAirVOpArg1(nth(1n, sas)) >= 1n) &&
                (xaAirVOpArg1(nth(1n, sas)) <= 16n))) {
                return [ci, ai, si, anm, snm, xaAirVOpArg1(nth(0n, sas)), xaAirVOpArg1(nth(1n, sas)), kv, nop];
              } else {
                return null;
              }
            }
          }
        }
      }
    }
  }
}

// local
function xaAirR13sgMatchBlk(fn: unknown, blks: readonly unknown[], b: bigint, nb: bigint, bi: unknown, vt: unknown, pc: unknown, it: unknown, ucM: unknown, dbM: unknown, idom: unknown, inLoopM: unknown, hoistM: unknown): unknown {
  const blk = al_vec_ref(blks, b);
  const at = xaAirBlkAttrs(blk);
  const tm = xaAirBlkTerm(blk);
  const bnm = al_str(xaAirBlkName(blk));
  if (((tm === null) ||
    it.has(bnm) ||
    al_truthy(xaAirVHasAttrP(at, "cold")) ||
    al_truthy(xaAirVHasAttrP(at, "pwf-cold")) ||
    ((b > 0n) && (!(al_truthy(xaAirR10seHasHotPredP(blks, 0n, nb, bnm))))) ||
    (!(al_equal(al_str(xaAirTermOp(tm)), "br"))) ||
    (!(xaListLen(xaAirTermArgs(tm)) === 3n)))) {
    return null;
  } else {
    const tas = xaAirTermArgs(tm);
    const c0 = nth(0n, tas);
    const rt = nth(1n, tas);
    const rf = nth(2n, tas);
    if (((!(al_eq(xaAirVOpTag(c0), sym("var")))) ||
      (!(al_eq(xaAirVOpTag(rt), sym("blk-ref")))) ||
      (!(al_eq(xaAirVOpTag(rf), sym("blk-ref")))) ||
      (!(xaAirVOpArg2(rt) === null)) ||
      (!(xaAirVOpArg2(rf) === null)))) {
      return null;
    } else {
      const tnm = al_str(xaAirVOpArg1(rt));
      const fnm = al_str(xaAirVOpArg1(rf));
      const tb = (bi.get(tnm) ?? null);
      const fb = (bi.get(fnm) ?? null);
      const cnm = xaAirVOpArg1(c0);
      const iv = xaAirBlkInsts(blk);
      const n = al_len(iv);
      if (((tb === null) ||
        (fb === null) ||
        (tb <= 0n) ||
        (fb <= 0n) ||
        (tb === fb) ||
        (tb === b) ||
        (fb === b) ||
        it.has(tnm) ||
        it.has(fnm) ||
        (!(xaAirBlkParams(al_vec_ref(blks, tb)) === null)) ||
        (!(xaAirBlkParams(al_vec_ref(blks, fb)) === null)) ||
        (!(al_equal((ucM.get(cnm) ?? null), 1n))))) {
        return null;
      } else {
        const ch = xaAirR13sgMatchChain(iv, n, cnm, vt);
        if ((ch === null)) {
          return null;
        } else {
          const ci = nth(0n, ch);
          const ai = nth(1n, ch);
          const si = nth(2n, ch);
          const anm = nth(3n, ch);
          const snm = nth(4n, ch);
          const vnm = nth(5n, ch);
          const sk = nth(6n, ch);
          const kv = nth(7n, ch);
          const nop = nth(8n, ch);
          const aucB = xaAirR13BlkUc(iv, 0n, n, anm, 0n);
          const aOk = (
            (aucB === 1n)
              ? (
                al_truthy(xaAirR2uFactsCleanP(fn, blks, mapPut(new Map(), anm, true)))
                  ? (
                    al_equal((ucM.get(anm) ?? null), 1n)
                      ? true
                      : (al_equal((pc.get(fb) ?? null), 1n) ? xaAirR13UsesDomP(blks, 0n, nb, b, fb, anm, idom) : null)
                  )
                  : null
              )
              : null
          );
          const sucB = xaAirR13BlkUc(iv, 0n, n, snm, 0n);
          const sinkS = (
            (sucB === 1n)
              ? (
                al_equal((pc.get(tb) ?? null), 1n)
                  ? (
                    al_truthy(xaAirR2uFactsCleanP(fn, blks, mapPut(new Map(), snm, true)))
                      ? xaAirR13UsesDomP(blks, 0n, nb, b, tb, snm, idom)
                      : null
                  )
                  : null
              )
              : null
          );
          const ntag = xaAirVOpTag(nop);
          if ((!al_truthy(aOk))) {
            return null;
          } else if ((al_eq(ntag, sym("imm-i")) &&
            al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nop))) &&
            (xaAirVOpArg1(nop) > kv))) {
            const lm = al_wrap(((al_wrap((al_wrap((xaAirVOpArg1(nop) - kv)) - 1n)) >> (sk & 63n)) + 1n));
            return [b, tb, fb, ci, ai, si, vnm, sk, kv, nop, [sym("imm-i"), lm], -1n, sinkS];
          } else if (al_eq(ntag, sym("var"))) {
            const nv = xaAirVOpArg1(nop);
            const db = (dbM.get(nv) ?? null);
            const hkey = (nv + "#" + al_str(kv) + "#" + al_str(sk));
            const exLm = (hoistM.get(hkey) ?? null);
            if (((!(exLm === null)) &&
              (!(db === null)) &&
              (!(db === b)) &&
              al_truthy(xaAirR13DomP(idom, db, b, nb)))) {
              return [b, tb, fb, ci, ai, si, vnm, sk, kv, nop, [sym("var"), exLm], -1n, sinkS];
            } else if (((!(db === null)) &&
              (!(db === b)) &&
              (!(it.has(al_str(xaAirBlkName(al_vec_ref(blks, db)))))) &&
              (!inLoopM.has(db)) &&
              inLoopM.has(b) &&
              al_truthy(xaAirR13DomP(idom, db, b, nb)))) {
              return [b, tb, fb, ci, ai, si, vnm, sk, kv, nop, null, db, sinkS];
            } else {
              return null;
            }
          } else {
            return null;
          }
        }
      }
    }
  }
}

// local
function xaAirR13sgFind(fn: unknown, blks: readonly unknown[], b: bigint, nb: bigint, bi: unknown, vt: unknown, pc: unknown, it: unknown, ucM: unknown, dbM: unknown, idom: unknown, inLoopM: unknown, hoistM: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const hit = xaAirR13sgMatchBlk(fn, blks, b, nb, bi, vt, pc, it, ucM, dbM, idom, inLoopM, hoistM);
    if ((!(hit === null))) {
      return hit;
    } else {
      return xaAirR13sgFind(fn, blks, al_wrap((b + 1n)), nb, bi, vt, pc, it, ucM, dbM, idom, inLoopM, hoistM);
    }
  }
}

// local
function xaAirR13sgRwIv(iv: readonly unknown[], i: bigint, n: bigint, ci: bigint, ai: bigint, si: bigint, sinkS: unknown, nc: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else if ((i === ai)) {
    return xaAirR13sgRwIv(iv, al_wrap((i + 1n)), n, ci, ai, si, sinkS, nc, acc);
  } else if ((al_truthy(sinkS) && (i === si))) {
    return xaAirR13sgRwIv(iv, al_wrap((i + 1n)), n, ci, ai, si, sinkS, nc, acc);
  } else if ((i === ci)) {
    return xaAirR13sgRwIv(iv, al_wrap((i + 1n)), n, ci, ai, si, sinkS, nc, cons(nc, acc));
  } else {
    return xaAirR13sgRwIv(iv, al_wrap((i + 1n)), n, ci, ai, si, sinkS, nc, cons(al_vec_ref(iv, i), acc));
  }
}

/** Collect `d -> t` for every `(= (d i64) (l.sext (type i64) x:i32))` (`-2^31 <= d <= 2^31 - 1`). */
// local
function xaAirR13sgSx32Iv(iv: readonly unknown[], i: bigint, n: bigint, vt: unknown, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const ins = al_vec_ref(iv, i);
    const d = xaAirR4OneDst(ins);
    const as = xaAirInstArgs(ins);
    const ok = (
      al_bool((!(d === null))) &&
      (
        al_equal(al_str(xaAirInstOp(ins)), "l.sext") &&
        (
          al_bool((xaListLen(as) === 2n)) &&
          (
            al_equal(al_str(xaAirVDstType(head(xaAirInstDsts(ins)))), "i64") &&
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
      )
    );
    return xaAirR13sgSx32Iv(iv, al_wrap((i + 1n)), n, vt, (al_truthy(ok) ? mapPut(m, d, true) : m));
  }
}

// local
function xaAirR13sgSx32Blks(blks: readonly unknown[], b: bigint, nb: bigint, vt: unknown, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    const iv = xaAirBlkInsts(al_vec_ref(blks, b));
    return xaAirR13sgSx32Blks(blks, al_wrap((b + 1n)), nb, vt, xaAirR13sgSx32Iv(iv, 0n, al_len(iv), vt, m));
  }
}

// local
function xaAirR13sgRounds(fn: unknown, rem: bigint, hoistM: unknown): unknown {
  if ((rem <= 0n)) {
    return fn;
  } else {
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    if (((nb < 4n) || (!(al_truthy(xaAirR4NoRegP(blks, 0n, nb)))))) {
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
        if ((al_len(it) > 0n)) {
          return fn;
        } else {
          const pc = xaAirOptLDpPredCounts(blks, 0n, nb, bi, new Map());
          const ucM = xaAirR5UcBlks(blks, 0n, nb, new Map());
          const dbM = xaAirR5caDefBlks(blks, 0n, nb, new Map());
          const inLoopM = xaAirR13InLoopM(blks, 0n, nb, bi, idom, predsM, new Map());
          const hit = xaAirR13sgFind(fn, blks, 0n, nb, bi, vt, pc, it, ucM, dbM, idom, inLoopM, hoistM);
          if ((hit === null)) {
            return fn;
          } else {
            const b = nth(0n, hit);
            const tb = nth(1n, hit);
            const fb = nth(2n, hit);
            const ci = nth(3n, hit);
            const ai = nth(4n, hit);
            const si = nth(5n, hit);
            const vnm = nth(6n, hit);
            const sk = nth(7n, hit);
            const kv = nth(8n, hit);
            const nop = nth(9n, hit);
            const limOp0 = nth(10n, hit);
            const hdb = nth(11n, hit);
            const sinkS = nth(12n, hit);
            const blk = al_vec_ref(blks, b);
            const iv = xaAirBlkInsts(blk);
            const tm = xaAirBlkTerm(blk);
            const cins = al_vec_ref(iv, ci);
            const ains = al_vec_ref(iv, ai);
            const sins = al_vec_ref(iv, si);
            const anm = xaAirR4OneDst(ains);
            const sx32M = xaAirR13sgSx32Blks(blks, 0n, nb, vt, new Map());
            const wgDf = xaAirR13sgWgDirectP(blks, b, tb, fb, pc);
            const sinkS_2 = ((al_truthy(wgDf) && (!(al_equal((ucM.get(anm) ?? null), 1n)))) ? null : nth(12n, hit));
            const directF = (
              al_truthy(wgDf)
                ? wgDf
                : (
                  sx32M.has(vnm)
                    ? (
                      al_equal((ucM.get(anm) ?? null), 1n)
                        ? (
                          (kv >= 1n)
                            ? (
                              (kv <= 1048576n)
                                ? (
                                  (sk >= 1n)
                                    ? (
                                      (sk <= 16n)
                                        ? (() => {
                                          const vlm = xaAirR13nnVlenBlks(blks, 0n, nb, vt, new Map());
                                          const cmpm = xaAirR13nnCmpBlks(blks, 0n, nb, new Map());
                                          const nno = nth(
                                            2n,
                                            xaAirR13nnRpo(rpo, blks, vt, idom, pc, it, cmpm, vlm, new Map(), new Map(), new Map(), null)
                                          );
                                          const nnb = (nno.get(b) ?? null);
                                          return (al_bool((!(nnb === null))) && al_bool(nnb.has(vnm)));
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
            );
            const src0 = xaAirInstSrc(cins);
            const tk0 = new Map();
            const hr = (
              (!(limOp0 === null))
                ? [limOp0, null, hoistM, tk0]
                : (() => {
                  const nv = xaAirVOpArg1(nop);
                  const gn = xaAirOptLoopFreshBlk("_r13sg_g_", "", 0n, vt, tk0);
                  const t1 = mapPut(tk0, gn, true);
                  const dn = xaAirOptLoopFreshBlk("_r13sg_d_", "", 0n, vt, t1);
                  const t2 = mapPut(t1, dn, true);
                  const qn = xaAirOptLoopFreshBlk("_r13sg_q_", "", 0n, vt, t2);
                  const t3 = mapPut(t2, qn, true);
                  const pn = xaAirOptLoopFreshBlk("_r13sg_p_", "", 0n, vt, t3);
                  const t4 = mapPut(t3, pn, true);
                  const ln = xaAirOptLoopFreshBlk("_r13sg_l_", "", 0n, vt, t4);
                  const t5 = mapPut(t4, ln, true);
                  const his = [
                    xaAirMkInst([[gn, "b1"]], "l.ult", [[sym("imm-i"), kv], nop], null, src0, null),
                    xaAirMkInst([[dn, "i64"]], "l.sub", [nop, [sym("imm-i"), al_wrap((kv + 1n))]], null, src0, null),
                    xaAirMkInst([[qn, "i64"]], "l.shr", [[sym("var"), dn], [sym("imm-i"), sk]], null, src0, null),
                    xaAirMkInst([[pn, "i64"]], "l.add", [[sym("var"), qn], [sym("imm-i"), 1n]], null, src0, null),
                    xaAirMkInst(
                      [[ln, "i64"]],
                      "l.select",
                      [[sym("var"), gn], [sym("var"), pn], [sym("imm-i"), 0n]],
                      null,
                      src0,
                      null
                    )
                  ];
                  const hkey = (nv + "#" + al_str(kv) + "#" + al_str(sk));
                  return [[sym("var"), ln], his, mapPut(hoistM, hkey, ln), t5];
                })()
            );
            const limOp = nth(0n, hr);
            const his = nth(1n, hr);
            const hm1 = nth(2n, hr);
            const tk1 = nth(3n, hr);
            const cnm = xaAirOptLoopFreshBlk("_r13sg_c_", "", 0n, bi, tk1);
            const tk2 = mapPut(tk1, cnm, true);
            const ccn = xaAirOptLoopFreshBlk("_r13sg_cc_", "", 0n, vt, tk2);
            const tk3 = mapPut(tk2, ccn, true);
            const scn = (al_truthy(sinkS_2) ? xaAirOptLoopFreshBlk("_r13sg_sc_", "", 0n, vt, tk3) : null);
            const tas = xaAirTermArgs(tm);
            const rt = nth(1n, tas);
            const rf = nth(2n, tas);
            const nc = xaAirMkInst(xaAirInstDsts(cins), "l.ult", [[sym("var"), vnm], limOp], null, src0, null);
            const niv = xaAirR13sgRwIv(iv, 0n, al_len(iv), ci, ai, si, sinkS_2, nc, null);
            const ntm = (
              al_truthy(directF)
                ? tm
                : xaAirMkTerm(
                  "br",
                  [nth(0n, tas), rt, [sym("blk-ref"), cnm, null]],
                  xaAirTermSrc(tm),
                  xaAirTermAttrs(tm)
                )
            );
            const nblk = xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), niv, ntm, xaAirBlkAttrs(blk));
            const cbIs = (
              al_truthy(directF)
                ? null
                : (
                  al_truthy(sinkS_2)
                    ? [
                      xaAirMkInst(
                        [[scn, "i64"]],
                        "l.shl",
                        [[sym("var"), vnm], [sym("imm-i"), sk]],
                        null,
                        xaAirInstSrc(sins),
                        null
                      ),
                      xaAirMkInst(
                        xaAirInstDsts(ains),
                        "l.add",
                        [[sym("imm-i"), kv], [sym("var"), scn]],
                        null,
                        xaAirInstSrc(ains),
                        null
                      ),
                      xaAirMkInst([[ccn, "b1"]], "l.ult", [[sym("var"), xaAirR4OneDst(ains)], nop], null, src0, null)
                    ]
                    : [
                      ains,
                      xaAirMkInst([[ccn, "b1"]], "l.ult", [[sym("var"), xaAirR4OneDst(ains)], nop], null, src0, null)
                    ]
                )
            );
            const cblk = (
              al_truthy(directF)
                ? null
                : xaAirMkBlk(
                  nb,
                  cnm,
                  null,
                  xaAirListToVec(cbIs),
                  xaAirMkTerm("br", [[sym("var"), ccn], rt, rf], src0, null),
                  ["cold"]
                )
            );
            const ed0 = (
              (al_truthy(directF) && (!(al_equal((ucM.get(anm) ?? null), 1n))))
                ? xaAirR13sgSinkAFb(mapPut(new Map(), b, nblk), blks, fb, ains)
                : mapPut(new Map(), b, nblk)
            );
            const ed1 = (
              (!al_truthy(sinkS_2))
                ? ed0
                : (() => {
                  const tblk = al_vec_ref(blks, tb);
                  const tiv = xaAirBlkInsts(tblk);
                  const ntiv = xaAirListToVec(cons(sins, reverse(xaAirOptGvnPrefix(tiv, 0n, al_len(tiv), null))));
                  return mapPut(ed0, tb, xaAirMkBlk(
                    tb,
                    xaAirBlkName(tblk),
                    xaAirBlkParams(tblk),
                    ntiv,
                    xaAirBlkTerm(tblk),
                    xaAirBlkAttrs(tblk)
                  ));
                })()
            );
            const ed2 = (
              ((hdb < 0n) || (his === null))
                ? ed1
                : (() => {
                  const dblk = al_vec_ref(blks, hdb);
                  const div = xaAirBlkInsts(dblk);
                  const ndiv = xaAirListToVec(xaAppendFast(reverse(xaAirOptGvnPrefix(div, 0n, al_len(div), null)), his));
                  return mapPut(ed1, hdb, xaAirMkBlk(
                    hdb,
                    xaAirBlkName(dblk),
                    xaAirBlkParams(dblk),
                    ndiv,
                    xaAirBlkTerm(dblk),
                    xaAirBlkAttrs(dblk)
                  ));
                })()
            );
            const b1 = xaAirR2ApplyEdits(blks, 0n, nb, ed2, null);
            const b2 = (
              al_truthy(directF)
                ? b1
                : xaAirListToVec(xaAppendFast(reverse(xaAirOptGvnPrefix(b1, 0n, nb, null)), [cblk]))
            );
            return xaAirR13sgRounds(xaAirOptRebuildFn(fn, b2), al_wrap((rem - 1n)), hm1);
          }
        }
      }
    }
  }
}

export function xaAirOptR13ScaleGuardFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    return xaAirR13sgRounds(fn, 24n, new Map());
  }
}

/**
 * Record `d` in `vlen-m` ONLY when `d = (l.load (type i64) base (i 3))` and `base` is a tagged `val` carrying an explicit
 * typed-vector `(kind i32-vec|i64-vec|f32-vec|f64-vec)` fact in `vt` (so offset 3 is the non-negative length < 2^50).
 */
// local
function xaAirR13nnScanVlen(iv: readonly unknown[], i: bigint, n: bigint, vt: unknown, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const ins = al_vec_ref(iv, i);
    const d = xaAirR4OneDst(ins);
    const as = xaAirInstArgs(ins);
    if (((!(d === null)) &&
      al_equal(al_str(xaAirInstOp(ins)), "l.load") &&
      (xaListLen(as) === 3n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i64") &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_equal(al_str(xaAirVOpType(nth(1n, as), vt)), "val") &&
      al_truthy((() => {
        const kf = xaAirR6mKindFact(xaAirVValFacts(xaAirVOpArg1(nth(1n, as)), vt));
        return (
          (!(kf === null))
            ? (() => {
              const ks = al_str(nth(1n, kf));
              return (
                al_equal(ks, "i32-vec") ||
                (al_equal(ks, "i64-vec") || (al_equal(ks, "f32-vec") || al_equal(ks, "f64-vec")))
              );
            })()
            : null
        );
      })()) &&
      al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(2n, as)), 3n))) {
      return xaAirR13nnScanVlen(iv, al_wrap((i + 1n)), n, vt, mapPut(m, d, true));
    } else {
      return xaAirR13nnScanVlen(iv, al_wrap((i + 1n)), n, vt, m);
    }
  }
}

// local
function xaAirR13nnVlenBlks(blks: readonly unknown[], b: bigint, nb: bigint, vt: unknown, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    const iv = xaAirBlkInsts(al_vec_ref(blks, b));
    return xaAirR13nnVlenBlks(blks, al_wrap((b + 1n)), nb, vt, xaAirR13nnScanVlen(iv, 0n, al_len(iv), vt, m));
  }
}

// local
function xaAirR13nnScanCmps(iv: readonly unknown[], i: bigint, n: bigint, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const ins = al_vec_ref(iv, i);
    const d = xaAirR4OneDst(ins);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    if (((!(d === null)) &&
      (xaListLen(as) === 2n) &&
      (al_equal(op, "l.ult") ||
        al_equal(op, "l.ule") ||
        al_equal(op, "l.uge") ||
        al_equal(op, "l.ge") ||
        al_equal(op, "l.lt") ||
        al_equal(op, "l.gt")))) {
      return xaAirR13nnScanCmps(iv, al_wrap((i + 1n)), n, mapPut(m, d, [op, nth(0n, as), nth(1n, as)]));
    } else {
      return xaAirR13nnScanCmps(iv, al_wrap((i + 1n)), n, m);
    }
  }
}

// local
function xaAirR13nnCmpBlks(blks: readonly unknown[], b: bigint, nb: bigint, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    const iv = xaAirBlkInsts(al_vec_ref(blks, b));
    return xaAirR13nnCmpBlks(blks, al_wrap((b + 1n)), nb, xaAirR13nnScanCmps(iv, 0n, al_len(iv), m));
  }
}

// local
function xaAirR13nnEdgeAdd(p: bigint, bnm: string, blks: readonly unknown[], vt: unknown, cmpM: unknown, vlenM: unknown, nn: unknown): unknown {
  const tm = xaAirBlkTerm(al_vec_ref(blks, p));
  if (((tm === null) ||
    (!(al_equal(al_str(xaAirTermOp(tm)), "br"))) ||
    (!(xaListLen(xaAirTermArgs(tm)) === 3n)))) {
    return nn;
  } else {
    const tas = xaAirTermArgs(tm);
    const c0 = nth(0n, tas);
    const rt = nth(1n, tas);
    const rf = nth(2n, tas);
    if (((!(al_eq(xaAirVOpTag(c0), sym("var")))) ||
      (!(al_eq(xaAirVOpTag(rt), sym("blk-ref")))) ||
      (!(al_eq(xaAirVOpTag(rf), sym("blk-ref")))) ||
      al_equal(al_str(xaAirVOpArg1(rt)), al_str(xaAirVOpArg1(rf))))) {
      return nn;
    } else {
      const ci = (cmpM.get(xaAirVOpArg1(c0)) ?? null);
      const isT = al_equal(al_str(xaAirVOpArg1(rt)), bnm);
      const isF = al_equal(al_str(xaAirVOpArg1(rf)), bnm);
      if ((ci === null)) {
        return nn;
      } else {
        const cop = nth(0n, ci);
        const a0 = nth(1n, ci);
        const a1 = nth(2n, ci);
        const a0I64 = (al_eq(xaAirVOpTag(a0), sym("var")) && al_equal(al_str(xaAirVOpType(a0, vt)), "i64"));
        if ((!al_truthy(a0I64))) {
          return nn;
        } else if (((al_truthy(isT) && al_equal(cop, "l.ult")) || (al_truthy(isF) && al_equal(cop, "l.uge")))) {
          if ((al_eq(xaAirVOpTag(a1), sym("imm-i")) &&
            al_truthy(xaAirS3FixnumP(xaAirVOpArg1(a1))) &&
            (xaAirVOpArg1(a1) > 0n) &&
            (xaAirVOpArg1(a1) <= 576460752303423488n))) {
            return mapPut(nn, xaAirVOpArg1(a0), xaAirVOpArg1(a1));
          } else if ((al_eq(xaAirVOpTag(a1), sym("var")) && vlenM.has(xaAirVOpArg1(a1)))) {
            return mapPut(nn, xaAirVOpArg1(a0), 1125899906842624n);
          } else {
            return nn;
          }
        } else if ((al_truthy(isT) &&
          al_equal(cop, "l.ule") &&
          al_eq(xaAirVOpTag(a1), sym("imm-i")) &&
          al_truthy(xaAirS3FixnumP(xaAirVOpArg1(a1))) &&
          (xaAirVOpArg1(a1) >= 0n) &&
          (xaAirVOpArg1(a1) < 576460752303423488n))) {
          return mapPut(nn, xaAirVOpArg1(a0), al_wrap((xaAirVOpArg1(a1) + 1n)));
        } else if ((al_truthy(isT) &&
          al_equal(cop, "l.ge") &&
          al_eq(xaAirVOpTag(a1), sym("imm-i")) &&
          al_equal(xaAirVOpArg1(a1), 0n))) {
          if (nn.has(xaAirVOpArg1(a0))) {
            return nn;
          } else {
            return mapPut(nn, xaAirVOpArg1(a0), 0n);
          }
        } else if ((al_truthy(isF) &&
          al_equal(cop, "l.lt") &&
          al_eq(xaAirVOpTag(a1), sym("imm-i")) &&
          al_equal(xaAirVOpArg1(a1), 0n))) {
          if (nn.has(xaAirVOpArg1(a0))) {
            return nn;
          } else {
            return mapPut(nn, xaAirVOpArg1(a0), 0n);
          }
        } else {
          return nn;
        }
      }
    }
  }
}

// local
function xaAirR13nnOpUb(op: unknown, nn: unknown): unknown {
  const tg = xaAirVOpTag(op);
  if (al_eq(tg, sym("var"))) {
    return (nn.get(xaAirVOpArg1(op)) ?? null);
  } else if ((al_eq(tg, sym("imm-i")) &&
    al_truthy(xaAirS3FixnumP(xaAirVOpArg1(op))) &&
    (xaAirVOpArg1(op) >= 0n))) {
    if ((xaAirVOpArg1(op) < 576460752303423488n)) {
      return al_wrap((xaAirVOpArg1(op) + 1n));
    } else {
      return 0n;
    }
  } else {
    return null;
  }
}

// local
function xaAirR13nnStepIv(iv: readonly unknown[], i: bigint, n: bigint, vt: unknown, nn: unknown, trM: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [(al_truthy(chg) ? xaAirListToVec(reverse(acc)) : iv), nn, trM, chg];
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const d = xaAirR4OneDst(ins);
    const dty = ((d === null) ? "" : al_str(xaAirVDstType(head(xaAirInstDsts(ins)))));
    if (((!(d === null)) &&
      (xaAirInstFacts(ins) === null) &&
      (al_equal(op, "l.ne") || al_equal(op, "l.eq")) &&
      (xaListLen(as) === 2n) &&
      ((al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
          al_equal(al_str(xaAirVOpType(nth(0n, as), vt)), "i64") &&
          nn.has(xaAirVOpArg1(nth(0n, as))) &&
          al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
          al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))) &&
          (xaAirVOpArg1(nth(1n, as)) < 0n)) ||
        (al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
          al_equal(al_str(xaAirVOpType(nth(1n, as), vt)), "i64") &&
          nn.has(xaAirVOpArg1(nth(1n, as))) &&
          al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-i")) &&
          al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(0n, as)))) &&
          (xaAirVOpArg1(nth(0n, as)) < 0n))))) {
      const ni = xaAirMkInst(
        xaAirInstDsts(ins),
        (al_equal(op, "l.ne") ? "l.eq" : "l.ne"),
        [[sym("imm-i"), 0n], [sym("imm-i"), 0n]],
        null,
        xaAirInstSrc(ins),
        null
      );
      return xaAirR13nnStepIv(iv, al_wrap((i + 1n)), n, vt, nn, trM, cons(ni, acc), true);
    } else if (((!(d === null)) &&
      (al_equal(op, "l.fix.word") || al_equal(op, "l.val.bits") || al_equal(op, "h.refine")) &&
      (al_equal(dty, "i64") || al_equal(dty, "val")) &&
      (xaListLen(as) === 1n) &&
      al_eq(xaAirVOpTag(head(as)), sym("var")) &&
      al_truthy((() => {
        const sty = al_str(xaAirVOpType(head(as), vt));
        return (al_equal(sty, "i64") || al_equal(sty, "val"));
      })()) &&
      nn.has(xaAirVOpArg1(head(as))))) {
      return xaAirR13nnStepIv(iv, al_wrap((i + 1n)), n, vt, mapPut(nn, d, (nn.get(xaAirVOpArg1(head(as))) ?? null)), trM, cons(ins, acc), chg);
    } else if (((!(d === null)) &&
      al_equal(op, "l.trunc") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i32") &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_equal(al_str(xaAirVOpType(nth(1n, as), vt)), "i64"))) {
      const ux = (nn.get(xaAirVOpArg1(nth(1n, as))) ?? null);
      return xaAirR13nnStepIv(iv, al_wrap((i + 1n)), n, vt, nn, (((!(ux === null)) && (ux > 0n) && (ux <= 2147483648n)) ? mapPut(trM, d, ux) : trM), cons(ins, acc), chg);
    } else if (((!(d === null)) &&
      al_equal(op, "l.sext") &&
      al_equal(dty, "i64") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i64") &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      trM.has(xaAirVOpArg1(nth(1n, as))))) {
      return xaAirR13nnStepIv(iv, al_wrap((i + 1n)), n, vt, mapPut(nn, d, (trM.get(xaAirVOpArg1(nth(1n, as))) ?? null)), trM, cons(ins, acc), chg);
    } else if (((!(d === null)) &&
      al_equal(op, "l.sar") &&
      al_equal(dty, "i64") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_equal(al_str(xaAirVOpType(nth(0n, as), vt)), "i64") &&
      nn.has(xaAirVOpArg1(nth(0n, as))) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))) &&
      (xaAirVOpArg1(nth(1n, as)) >= 0n) &&
      (xaAirVOpArg1(nth(1n, as)) <= 62n))) {
      const ux = (nn.get(xaAirVOpArg1(nth(0n, as))) ?? null);
      const k = xaAirVOpArg1(nth(1n, as));
      const u1 = ((ux > 0n) ? al_wrap(((al_wrap((ux - 1n)) >> (k & 63n)) + 1n)) : 0n);
      return xaAirR13nnStepIv(iv, al_wrap((i + 1n)), n, vt, mapPut(nn, d, u1), trM, cons(ins, acc), chg);
    } else if (((!(d === null)) &&
      al_equal(op, "l.shr") &&
      al_equal(dty, "i64") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))) &&
      (xaAirVOpArg1(nth(1n, as)) >= 1n) &&
      (xaAirVOpArg1(nth(1n, as)) <= 63n))) {
      const k = xaAirVOpArg1(nth(1n, as));
      const u1 = ((k >= 5n) ? al_wrap((1n << (al_wrap((64n - k)) & 63n))) : 0n);
      return xaAirR13nnStepIv(iv, al_wrap((i + 1n)), n, vt, mapPut(nn, d, u1), trM, cons(ins, acc), chg);
    } else if (((!(d === null)) &&
      al_equal(op, "l.shl") &&
      al_equal(dty, "i64") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_equal(al_str(xaAirVOpType(nth(0n, as), vt)), "i64") &&
      nn.has(xaAirVOpArg1(nth(0n, as))) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))) &&
      (xaAirVOpArg1(nth(1n, as)) >= 0n) &&
      (xaAirVOpArg1(nth(1n, as)) <= 16n))) {
      const ux = (nn.get(xaAirVOpArg1(nth(0n, as))) ?? null);
      const k = xaAirVOpArg1(nth(1n, as));
      return xaAirR13nnStepIv(iv, al_wrap((i + 1n)), n, vt, (
        ((ux > 0n) && (ux <= (576460752303423488n >> (k & 63n))))
          ? mapPut(nn, d, al_wrap((al_wrap((al_wrap((ux - 1n)) << (k & 63n))) + 1n)))
          : nn
      ), trM, cons(ins, acc), chg);
    } else if (((!(d === null)) && al_equal(op, "l.and") && al_equal(dty, "i64") && (xaListLen(as) === 2n))) {
      const m0 = ((al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))) &&
        (xaAirVOpArg1(nth(1n, as)) >= 0n) &&
        (xaAirVOpArg1(nth(1n, as)) <= 1073741824n)) ? xaAirVOpArg1(nth(1n, as)) : ((al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(0n, as)))) &&
        (xaAirVOpArg1(nth(0n, as)) >= 0n) &&
        (xaAirVOpArg1(nth(0n, as)) <= 1073741824n)) ? xaAirVOpArg1(nth(0n, as)) : -1n));
      return xaAirR13nnStepIv(iv, al_wrap((i + 1n)), n, vt, ((m0 >= 0n) ? mapPut(nn, d, al_wrap((m0 + 1n))) : nn), trM, cons(ins, acc), chg);
    } else if (((!(d === null)) && al_equal(op, "l.select") && al_equal(dty, "i64") && (xaListLen(as) === 3n))) {
      const ua = xaAirR13nnOpUb(nth(1n, as), nn);
      const ub = xaAirR13nnOpUb(nth(2n, as), nn);
      if (((!(ua === null)) && (!(ub === null)))) {
        const u1 = (((ua > 0n) && (ub > 0n)) ? ((ua > ub) ? ua : ub) : 0n);
        return xaAirR13nnStepIv(iv, al_wrap((i + 1n)), n, vt, mapPut(nn, d, u1), trM, cons(ins, acc), chg);
      } else {
        return xaAirR13nnStepIv(iv, al_wrap((i + 1n)), n, vt, nn, trM, cons(ins, acc), chg);
      }
    } else {
      return xaAirR13nnStepIv(iv, al_wrap((i + 1n)), n, vt, nn, trM, cons(ins, acc), chg);
    }
  }
}

// local
function xaAirR13nnRpo(rpo: unknown, blks: readonly unknown[], vt: unknown, idom: unknown, pc: unknown, it: unknown, cmpM: unknown, vlenM: unknown, nnOut: unknown, trOut: unknown, ed: unknown, chg: unknown): unknown {
  if ((rpo === null)) {
    return [ed, chg, nnOut];
  } else {
    const b = head(rpo);
    const blk = al_vec_ref(blks, b);
    const bnm = al_str(xaAirBlkName(blk));
    const p = ((b === 0n) ? -1n : xaAirR13IdomGet(idom, b));
    const itP = al_bool(it.has(bnm));
    const nn0 = (
      (al_truthy(itP) || (b <= 0n) || (p === null) || (p < 0n))
        ? new Map()
        : al_or((nnOut.get(p) ?? null), () => new Map())
    );
    const tr0 = (
      (al_truthy(itP) || (b <= 0n) || (p === null) || (p < 0n))
        ? new Map()
        : al_or((trOut.get(p) ?? null), () => new Map())
    );
    const nn1 = (
      ((!al_truthy(itP)) &&
        (b > 0n) &&
        (!(p === null)) &&
        (p >= 0n) &&
        al_equal((pc.get(b) ?? null), 1n))
        ? xaAirR13nnEdgeAdd(p, bnm, blks, vt, cmpM, vlenM, nn0)
        : nn0
    );
    const iv = xaAirBlkInsts(blk);
    const st = xaAirR13nnStepIv(iv, 0n, al_len(iv), vt, nn1, tr0, null, null);
    const bchg = nth(3n, st);
    const ed1 = (
      al_truthy(bchg)
        ? mapPut(ed, b, xaAirMkBlk(
          b,
          xaAirBlkName(blk),
          xaAirBlkParams(blk),
          nth(0n, st),
          xaAirBlkTerm(blk),
          xaAirBlkAttrs(blk)
        ))
        : ed
    );
    return xaAirR13nnRpo(tail(rpo), blks, vt, idom, pc, it, cmpM, vlenM, mapPut(nnOut, b, nth(1n, st)), mapPut(trOut, b, nth(2n, st)), ed1, (al_truthy(chg) ? chg : bchg));
  }
}

// local
function xaAirR13bpParamIdx(ps: unknown, nm: string, idx: bigint): unknown {
  if ((ps === null)) {
    return -1n;
  } else if (al_equal(xaAirVParamName(head(ps)), nm)) {
    return idx;
  } else {
    return xaAirR13bpParamIdx(tail(ps), nm, al_wrap((idx + 1n)));
  }
}

// local
function xaAirR13bpMatchHdr(blks: readonly unknown[], h: bigint, nb: bigint, bi: unknown, pc: unknown, ucM: unknown, it: unknown): unknown {
  const blk = al_vec_ref(blks, h);
  const hnm = al_str(xaAirBlkName(blk));
  const ats = xaAirBlkAttrs(blk);
  const ps = xaAirBlkParams(blk);
  const iv = xaAirBlkInsts(blk);
  const tm = xaAirBlkTerm(blk);
  if (((h <= 0n) ||
    (ps === null) ||
    (!(al_len(iv) === 1n)) ||
    (tm === null) ||
    it.has(hnm) ||
    al_truthy(xaAirVHasAttrP(ats, "cold")) ||
    al_truthy(xaAirVHasAttrP(ats, "pwf-cold")) ||
    al_truthy(xaAirVHasAttrP(ats, "handler")) ||
    (!(al_equal(al_str(xaAirTermOp(tm)), "br"))) ||
    (!(xaListLen(xaAirTermArgs(tm)) === 3n)))) {
    return null;
  } else {
    const ins = al_vec_ref(iv, 0n);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const cd = xaAirR4OneDst(ins);
    const tas = xaAirTermArgs(tm);
    const c0 = nth(0n, tas);
    const rt = nth(1n, tas);
    const rf = nth(2n, tas);
    if (((cd === null) ||
      (!(xaAirInstFacts(ins) === null)) ||
      (!(al_equal((ucM.get(cd) ?? null), 1n))) ||
      (!(al_eq(xaAirVOpTag(c0), sym("var")))) ||
      (!(al_equal(xaAirVOpArg1(c0), cd))) ||
      (!(al_eq(xaAirVOpTag(rt), sym("blk-ref")))) ||
      (!(al_eq(xaAirVOpTag(rf), sym("blk-ref")))) ||
      (!(xaAirVOpArg2(rt) === null)) ||
      (!(xaAirVOpArg2(rf) === null)) ||
      (!(xaListLen(as) === 2n)) ||
      (!(al_eq(xaAirVOpTag(nth(0n, as)), sym("var")))) ||
      (!(al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")))) ||
      (!(al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))))))) {
      return null;
    } else {
      const pidx = xaAirR13bpParamIdx(ps, xaAirVOpArg1(nth(0n, as)), 0n);
      const kv = xaAirVOpArg1(nth(1n, as));
      const tb = (bi.get(al_str(xaAirVOpArg1(rt))) ?? null);
      const fb = (bi.get(al_str(xaAirVOpArg1(rf))) ?? null);
      if (((pidx < 0n) ||
        (!(al_equal(al_str(xaAirVParamType(nth(pidx, ps))), "i64"))) ||
        (tb === null) ||
        (fb === null) ||
        (tb <= 0n) ||
        (fb <= 0n) ||
        (tb === fb) ||
        (tb === h) ||
        (fb === h))) {
        return null;
      } else {
        const spec = ((al_equal(op, "l.eq") && (kv < 0n)) ? [sym("nn"), fb, null, 0n] : ((al_equal(op, "l.ne") && (kv < 0n)) ? [sym("nn"), tb, true, 0n] : ((al_equal(op, "l.ult") && (kv > 0n) && (kv <= 576460752303423488n)) ? [sym("ult"), tb, true, kv] : null)));
        if ((spec === null)) {
          return null;
        } else {
          const bb = nth(1n, spec);
          const ob = (al_truthy(nth(2n, spec)) ? fb : tb);
          const bblk = al_vec_ref(blks, bb);
          const bbnm = al_str(xaAirBlkName(bblk));
          const bats = xaAirBlkAttrs(bblk);
          if ((al_equal((pc.get(bb) ?? null), 1n) &&
            (!it.has(bbnm)) &&
            (xaAirBlkParams(bblk) === null) &&
            (!(al_truthy(xaAirVHasAttrP(bats, "handler")))) &&
            (!(al_truthy(xaAirVHasAttrP(bats, "cold")))) &&
            (!(al_truthy(xaAirVHasAttrP(bats, "pwf-cold")))))) {
            return [h, bb, nth(0n, spec), nth(2n, spec), nth(3n, spec), pidx, ob];
          } else {
            return null;
          }
        }
      }
    }
  }
}

// local
function xaAirR13bpEdgeOkP(arg: unknown, kind: unknown, lim: bigint, nn: unknown): unknown {
  const ub = xaAirR13nnOpUb(arg, nn);
  if ((ub === null)) {
    return null;
  } else if (al_eq(kind, sym("nn"))) {
    return true;
  } else {
    return (al_bool((ub > 0n)) && al_bool((ub <= lim)));
  }
}

/** Only collect loop-backedge predecessors `p` strictly dominated by `h` so `h` stays reachable and dominating. */
// local
function xaAirR13bpCollectPreds(blks: readonly unknown[], p: bigint, nb: bigint, h: bigint, hnm: string, np: bigint, pidx: bigint, kind: unknown, lim: bigint, idom: unknown, nnOut: unknown, acc: unknown): unknown {
  if ((p >= nb)) {
    return reverse(acc);
  } else {
    const blk = al_vec_ref(blks, p);
    const tm = xaAirBlkTerm(blk);
    if (((!(p === h)) &&
      al_truthy(xaAirR13DomP(idom, h, p, nb)) &&
      (!(tm === null)) &&
      al_equal(al_str(xaAirTermOp(tm)), "jump") &&
      (xaListLen(xaAirTermArgs(tm)) === 1n) &&
      al_truthy((() => {
        const ref = head(xaAirTermArgs(tm));
        return (
          al_eq(xaAirVOpTag(ref), sym("blk-ref"))
            ? (
              al_equal(al_str(xaAirVOpArg1(ref)), hnm)
                ? (
                  (xaListLen(xaAirVOpArg2(ref)) === np)
                    ? xaAirR13bpEdgeOkP(nth(pidx, xaAirVOpArg2(ref)), kind, lim, al_or((nnOut.get(p) ?? null), () => new Map()))
                    : null
                )
                : null
            )
            : null
        );
      })()))) {
      return xaAirR13bpCollectPreds(blks, al_wrap((p + 1n)), nb, h, hnm, np, pidx, kind, lim, idom, nnOut, cons(p, acc));
    } else {
      return xaAirR13bpCollectPreds(blks, al_wrap((p + 1n)), nb, h, hnm, np, pidx, kind, lim, idom, nnOut, acc);
    }
  }
}

/**
 * Verify every use of `pnm` outside `h` is either dominated by `bb` (so renamed to `bb`'s fresh param) or dominated
 * by `ob` when `pc[ob] == 1` (sole pred `h`): since `ob` dominates `k` in the original CFG, no path from `bb` can
 * reach `k` without visiting `ob`, and `pc[ob] == 1` forces every visit to `ob` through `h` (binding fresh `h` params).
 */
// local
function xaAirR13bpVarUsesOkP(blks: readonly unknown[], k: bigint, nb: bigint, h: bigint, bb: bigint, ob: bigint, obSpP: unknown, pnm: string, idom: unknown): unknown {
  if ((k >= nb)) {
    return true;
  } else if ((k === h)) {
    return xaAirR13bpVarUsesOkP(blks, al_wrap((k + 1n)), nb, h, bb, ob, obSpP, pnm, idom);
  } else if ((!(al_truthy(xaAirR13BlkUsesVarP(al_vec_ref(blks, k), pnm))))) {
    return xaAirR13bpVarUsesOkP(blks, al_wrap((k + 1n)), nb, h, bb, ob, obSpP, pnm, idom);
  } else if ((al_truthy(xaAirR13DomP(idom, bb, k, nb)) ||
    (al_truthy(obSpP) && al_truthy(xaAirR13DomP(idom, ob, k, nb))))) {
    return xaAirR13bpVarUsesOkP(blks, al_wrap((k + 1n)), nb, h, bb, ob, obSpP, pnm, idom);
  } else {
    return null;
  }
}

// local
function xaAirR13bpPsUsesOkP(ps: unknown, blks: readonly unknown[], nb: bigint, h: bigint, bb: bigint, ob: bigint, obSpP: unknown, idom: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if (al_truthy(xaAirR13bpVarUsesOkP(blks, 0n, nb, h, bb, ob, obSpP, xaAirVParamName(head(ps)), idom))) {
    return xaAirR13bpPsUsesOkP(tail(ps), blks, nb, h, bb, ob, obSpP, idom);
  } else {
    return null;
  }
}

// local
function xaAirR13bpMkPs(ps: unknown, idx: bigint, vt: unknown, tk: unknown, nps: unknown, subM: unknown, vops: unknown): unknown {
  if ((ps === null)) {
    return [reverse(nps), subM, reverse(vops)];
  } else {
    const p = head(ps);
    const pnm = xaAirVParamName(p);
    const nnm = xaAirOptLoopFreshBlk("_r13bp_", (al_str(idx) + "_"), 0n, vt, tk);
    const np = ((xaListLen(p) >= 3n) ? [nnm, xaAirVParamType(p), nth(2n, p)] : [nnm, xaAirVParamType(p)]);
    return xaAirR13bpMkPs(tail(ps), al_wrap((idx + 1n)), vt, mapPut(tk, nnm, true), cons(np, nps), mapPut(subM, pnm, [sym("var"), nnm]), cons([sym("var"), pnm], vops));
  }
}

// local
function xaAirR13bpDomSubBlks(blks: readonly unknown[], b: bigint, nb: bigint, bb: bigint, idom: unknown, subM: unknown, ed: unknown): unknown {
  if ((b >= nb)) {
    return ed;
  } else if ((!(al_truthy(xaAirR13DomP(idom, bb, b, nb))))) {
    return xaAirR13bpDomSubBlks(blks, al_wrap((b + 1n)), nb, bb, idom, subM, ed);
  } else {
    const blk = (ed.has(b) ? (ed.get(b) ?? null) : al_vec_ref(blks, b));
    const iv = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const niv = xaAirR2rlSubInsts(iv, subM);
    const ntm = (
      (tm === null)
        ? null
        : xaAirMkTerm(
          xaAirTermOp(tm),
          xaAirOptSubstOps(xaAirTermArgs(tm), subM, null),
          xaAirTermSrc(tm),
          xaAirTermAttrs(tm)
        )
    );
    return xaAirR13bpDomSubBlks(blks, al_wrap((b + 1n)), nb, bb, idom, subM, mapPut(ed, b, xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), niv, ntm, xaAirBlkAttrs(blk))));
  }
}

// local
function xaAirR13bpRwPreds(preds: unknown, blks: readonly unknown[], bbnm: string, ed: unknown): unknown {
  if ((preds === null)) {
    return ed;
  } else {
    const p = head(preds);
    const blk = (ed.has(p) ? (ed.get(p) ?? null) : al_vec_ref(blks, p));
    const tm = xaAirBlkTerm(blk);
    const args = xaAirVOpArg2(head(xaAirTermArgs(tm)));
    const ntm = xaAirMkTerm("jump", [[sym("blk-ref"), bbnm, args]], xaAirTermSrc(tm), xaAirTermAttrs(tm));
    return xaAirR13bpRwPreds(tail(preds), blks, bbnm, mapPut(ed, p, xaAirMkBlk(p, xaAirBlkName(blk), xaAirBlkParams(blk), xaAirBlkInsts(blk), ntm, xaAirBlkAttrs(blk))));
  }
}

// local
function xaAirR13bpFind(blks: readonly unknown[], h: bigint, nb: bigint, bi: unknown, pc: unknown, ucM: unknown, it: unknown, idom: unknown, nnOut: unknown): unknown {
  if ((h >= nb)) {
    return null;
  } else {
    const hm = xaAirR13bpMatchHdr(blks, h, nb, bi, pc, ucM, it);
    if ((hm === null)) {
      return xaAirR13bpFind(blks, al_wrap((h + 1n)), nb, bi, pc, ucM, it, idom, nnOut);
    } else {
      const hblk = al_vec_ref(blks, h);
      const hnm = al_str(xaAirBlkName(hblk));
      const hps = xaAirBlkParams(hblk);
      const np = xaListLen(hps);
      const bb = nth(1n, hm);
      const ob = nth(6n, hm);
      const obSpP = al_equal((pc.get(ob) ?? null), 1n);
      const preds = (
        al_truthy(xaAirR13bpPsUsesOkP(hps, blks, nb, h, bb, ob, obSpP, idom))
          ? xaAirR13bpCollectPreds(blks, 0n, nb, h, hnm, np, nth(5n, hm), nth(2n, hm), nth(4n, hm), idom, nnOut, null)
          : null
      );
      if ((preds === null)) {
        return xaAirR13bpFind(blks, al_wrap((h + 1n)), nb, bi, pc, ucM, it, idom, nnOut);
      } else {
        return cons(hm, preds);
      }
    }
  }
}

// local
function xaAirR13bpRounds(fn: unknown, rem: bigint): unknown {
  if ((rem <= 0n)) {
    return fn;
  } else {
    const f0 = xaAirOptLCfgDce(fn);
    const blks = xaAirFnBlocks(f0);
    const nb = al_len(blks);
    if (((nb < 3n) || (!(al_truthy(xaAirR4NoRegP(blks, 0n, nb)))))) {
      return fn;
    } else {
      const bi = xaAirFnBlkidx(f0);
      const vt = xaAirFnValtbl(f0);
      const pri = xaAirOptBlksPri(blks, bi);
      const rpo = nth(1n, pri);
      const idom = nth(2n, pri);
      if ((!(xaListLen(rpo) === nb))) {
        return fn;
      } else {
        const it = xaAirDbpInstTgtsBlks(blks, 0n, nb, new Map());
        if ((al_len(it) > 0n)) {
          return fn;
        } else {
          const pc = xaAirOptLDpPredCounts(blks, 0n, nb, bi, new Map());
          const ucM = xaAirR5UcBlks(blks, 0n, nb, new Map());
          const vlenM = xaAirR13nnVlenBlks(blks, 0n, nb, vt, new Map());
          const cmpM = xaAirR13nnCmpBlks(blks, 0n, nb, new Map());
          const r0 = xaAirR13nnRpo(rpo, blks, vt, idom, pc, it, cmpM, vlenM, new Map(), new Map(), new Map(), null);
          const nnOut = nth(2n, r0);
          if (al_truthy(nth(1n, r0))) {
            return xaAirR13bpRounds(xaAirOptLFnCore(xaAirOptRebuildFn(f0, xaAirR2ApplyEdits(blks, 0n, nb, nth(0n, r0), null))), al_wrap((rem - 1n)));
          } else {
            const hit = xaAirR13bpFind(blks, 1n, nb, bi, pc, ucM, it, idom, nnOut);
            if ((hit === null)) {
              return fn;
            } else {
              const hm = head(hit);
              const preds = tail(hit);
              const h = nth(0n, hm);
              const bb = nth(1n, hm);
              const isT = nth(3n, hm);
              const hblk = al_vec_ref(blks, h);
              const bblk = al_vec_ref(blks, bb);
              const bbnm = al_str(xaAirBlkName(bblk));
              const hps = xaAirBlkParams(hblk);
              const pr = xaAirR13bpMkPs(hps, 0n, vt, new Map(), null, new Map(), null);
              const nps = nth(0n, pr);
              const subM = nth(1n, pr);
              const vops = nth(2n, pr);
              if ((!(al_truthy(xaAirR2uFactsCleanP(f0, blks, subM))))) {
                return fn;
              } else {
                const htm = xaAirBlkTerm(hblk);
                const htas = xaAirTermArgs(htm);
                const bref = [sym("blk-ref"), bbnm, vops];
                const nhtas = (al_truthy(isT) ? [nth(0n, htas), bref, nth(2n, htas)] : [nth(0n, htas), nth(1n, htas), bref]);
                const nhtm = xaAirMkTerm("br", nhtas, xaAirTermSrc(htm), xaAirTermAttrs(htm));
                const nhblk = xaAirMkBlk(h, xaAirBlkName(hblk), hps, xaAirBlkInsts(hblk), nhtm, xaAirBlkAttrs(hblk));
                const bats0 = xaAirBlkAttrs(bblk);
                const bats1 = (
                  (al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(hblk), "loop-header")) &&
                    (!(al_truthy(xaAirVHasAttrP(bats0, "loop-header")))))
                    ? cons("loop-header", bats0)
                    : bats0
                );
                const nbblk0 = xaAirMkBlk(bb, xaAirBlkName(bblk), nps, xaAirBlkInsts(bblk), xaAirBlkTerm(bblk), bats1);
                const ed0 = mapPut(mapPut(new Map(), h, nhblk), bb, nbblk0);
                const ed1 = xaAirR13bpRwPreds(preds, blks, bbnm, ed0);
                const ed2 = xaAirR13bpDomSubBlks(blks, 0n, nb, bb, idom, subM, ed1);
                const b1 = xaAirR2ApplyEdits(blks, 0n, nb, ed2, null);
                return xaAirR13bpRounds(xaAirOptLCfgDce(xaAirOptRebuildFn(f0, b1)), al_wrap((rem - 1n)));
              }
            }
          }
        }
      }
    }
  }
}

export function xaAirOptR13NonnegNeNegFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    return xaAirR13bpRounds(fn, 4n);
  }
}

export function xaAirOptR13NonnegNeNegText(src: string): unknown {
  const pr = xaAirParseStr(src);
  if ((head(pr) === null)) {
    throw new Error(tail(pr));
  } else {
    const m = tail(pr);
    const f = head(xaAirModFuncs(m));
    const f1 = xaAirOptR13NonnegNeNegFn(f);
    return xaAirPrintMod(xaAirMkMod(xaAirModName(m), xaAirModData(m), [f1], xaAirModAttrs(m)));
  }
}

// local
function xaAirR14duHasFixP(fs: unknown): unknown {
  if ((fs === null)) {
    return null;
  } else if (((!pairp(head(fs))) && al_equal(al_str(head(fs)), "fix"))) {
    return true;
  } else {
    return xaAirR14duHasFixP(tail(fs));
  }
}

// local
function xaAirR14duM8OpP(op: unknown, m8M: unknown): unknown {
  const tg = xaAirVOpTag(op);
  return (
    (al_eq(tg, sym("var")) && m8M.has(xaAirVOpArg1(op)))
      ? true
      : (
        al_eq(tg, sym("imm-i"))
          ? (al_truthy(xaAirS3FixnumP(xaAirVOpArg1(op))) ? al_bool(((xaAirVOpArg1(op) & 7n) === 0n)) : null)
          : null
      )
  );
}

// local
function xaAirR14duLimOkP(op: unknown, vlenM: unknown): unknown {
  const tg = xaAirVOpTag(op);
  return (
    (al_eq(tg, sym("var")) && vlenM.has(xaAirVOpArg1(op)))
      ? true
      : (
        al_eq(tg, sym("imm-i"))
          ? (
            al_truthy(xaAirS3FixnumP(xaAirVOpArg1(op)))
              ? (al_bool((xaAirVOpArg1(op) >= 0n)) && al_bool((xaAirVOpArg1(op) <= 72057594037927936n)))
              : null
          )
          : null
      )
  );
}

// local
function xaAirR14duScanIv(iv: readonly unknown[], i: bigint, n: bigint, vt: unknown, m8M: unknown, vlenM: unknown, ugeM: unknown, subM: unknown, sar3M: unknown, ultM: unknown, add8M: unknown, addlM: unknown, ult2M: unknown): unknown {
  if ((i >= n)) {
    return [m8M, vlenM, ugeM, subM, sar3M, ultM, add8M, addlM, ult2M];
  } else {
    const ins = al_vec_ref(iv, i);
    const d = xaAirR4OneDst(ins);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const dty = ((d === null) ? "" : al_str(xaAirVDstType(head(xaAirInstDsts(ins)))));
    if ((d === null)) {
      return xaAirR14duScanIv(iv, al_wrap((i + 1n)), n, vt, m8M, vlenM, ugeM, subM, sar3M, ultM, add8M, addlM, ult2M);
    } else if ((al_equal(op, "l.val.bits") &&
      al_equal(dty, "i64") &&
      (xaListLen(as) === 1n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_truthy(xaAirR14duHasFixP(xaAirVValFacts(xaAirVOpArg1(nth(0n, as)), vt))))) {
      return xaAirR14duScanIv(iv, al_wrap((i + 1n)), n, vt, mapPut(m8M, d, true), vlenM, ugeM, subM, sar3M, ultM, add8M, addlM, ult2M);
    } else if ((al_equal(op, "l.shl") &&
      al_equal(dty, "i64") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))) &&
      (xaAirVOpArg1(nth(1n, as)) >= 3n) &&
      (xaAirVOpArg1(nth(1n, as)) <= 63n))) {
      return xaAirR14duScanIv(iv, al_wrap((i + 1n)), n, vt, mapPut(m8M, d, true), vlenM, ugeM, subM, sar3M, ultM, add8M, addlM, ult2M);
    } else if (((al_equal(op, "l.add") || al_equal(op, "l.sub")) &&
      al_equal(dty, "i64") &&
      (xaListLen(as) === 2n))) {
      const a0 = nth(0n, as);
      const a1 = nth(1n, as);
      const m81 = (
        (al_truthy(xaAirR14duM8OpP(a0, m8M)) && al_truthy(xaAirR14duM8OpP(a1, m8M)))
          ? mapPut(m8M, d, true)
          : m8M
      );
      const sub1 = (
        (al_equal(op, "l.sub") &&
          al_eq(xaAirVOpTag(a0), sym("var")) &&
          vlenM.has(xaAirVOpArg1(a0)) &&
          al_eq(xaAirVOpTag(a1), sym("imm-i")) &&
          al_truthy(xaAirS3FixnumP(xaAirVOpArg1(a1))) &&
          (xaAirVOpArg1(a1) >= 0n) &&
          (xaAirVOpArg1(a1) <= 1048576n))
          ? mapPut(subM, d, cons(xaAirVOpArg1(a0), xaAirVOpArg1(a1)))
          : subM
      );
      const a81 = (
        al_equal(op, "l.add")
          ? ((al_eq(xaAirVOpTag(a0), sym("var")) &&
            m8M.has(xaAirVOpArg1(a0)) &&
            al_eq(xaAirVOpTag(a1), sym("imm-i")) &&
            al_truthy(xaAirS3FixnumP(xaAirVOpArg1(a1))) &&
            (xaAirVOpArg1(a1) >= 0n) &&
            (xaAirVOpArg1(a1) <= 8388608n) &&
            ((xaAirVOpArg1(a1) & 7n) === 0n)) ? mapPut(add8M, d, [xaAirVOpArg1(a0), (xaAirVOpArg1(a1) >> 3n)]) : ((al_eq(xaAirVOpTag(a1), sym("var")) &&
            m8M.has(xaAirVOpArg1(a1)) &&
            al_eq(xaAirVOpTag(a0), sym("imm-i")) &&
            al_truthy(xaAirS3FixnumP(xaAirVOpArg1(a0))) &&
            (xaAirVOpArg1(a0) >= 0n) &&
            (xaAirVOpArg1(a0) <= 8388608n) &&
            ((xaAirVOpArg1(a0) & 7n) === 0n)) ? mapPut(add8M, d, [xaAirVOpArg1(a1), (xaAirVOpArg1(a0) >> 3n)]) : add8M))
          : add8M
      );
      const al1 = (
        al_equal(op, "l.add")
          ? ((al_eq(xaAirVOpTag(a0), sym("var")) &&
            sar3M.has(xaAirVOpArg1(a0)) &&
            al_truthy(xaAirR14duLimOkP(a1, vlenM))) ? mapPut(addlM, d, [xaAirVOpArg1(a0), a1]) : ((al_eq(xaAirVOpTag(a1), sym("var")) &&
            sar3M.has(xaAirVOpArg1(a1)) &&
            al_truthy(xaAirR14duLimOkP(a0, vlenM))) ? mapPut(addlM, d, [xaAirVOpArg1(a1), a0]) : addlM))
          : addlM
      );
      return xaAirR14duScanIv(iv, al_wrap((i + 1n)), n, vt, m81, vlenM, ugeM, sub1, sar3M, ultM, a81, al1, ult2M);
    } else if ((al_equal(op, "l.uge") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      vlenM.has(xaAirVOpArg1(nth(0n, as))) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))) &&
      (xaAirVOpArg1(nth(1n, as)) >= 0n) &&
      (xaAirVOpArg1(nth(1n, as)) <= 1048576n))) {
      return xaAirR14duScanIv(iv, al_wrap((i + 1n)), n, vt, m8M, vlenM, mapPut(ugeM, d, cons(xaAirVOpArg1(nth(0n, as)), xaAirVOpArg1(nth(1n, as)))), subM, sar3M, ultM, add8M, addlM, ult2M);
    } else if ((al_equal(op, "l.select") &&
      al_equal(dty, "i64") &&
      (xaListLen(as) === 3n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      ugeM.has(xaAirVOpArg1(nth(0n, as))) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      subM.has(xaAirVOpArg1(nth(1n, as))) &&
      al_equal((ugeM.get(xaAirVOpArg1(nth(0n, as))) ?? null), (subM.get(xaAirVOpArg1(nth(1n, as))) ?? null)) &&
      al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(2n, as)), 0n))) {
      return xaAirR14duScanIv(iv, al_wrap((i + 1n)), n, vt, m8M, mapPut(vlenM, d, true), ugeM, subM, sar3M, ultM, add8M, addlM, ult2M);
    } else if ((al_equal(op, "l.sar") &&
      al_equal(dty, "i64") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      m8M.has(xaAirVOpArg1(nth(0n, as))) &&
      al_equal(al_str(xaAirVOpType(nth(0n, as), vt)), "i64") &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), 3n))) {
      return xaAirR14duScanIv(iv, al_wrap((i + 1n)), n, vt, m8M, vlenM, ugeM, subM, mapPut(sar3M, d, xaAirVOpArg1(nth(0n, as))), ultM, add8M, addlM, ult2M);
    } else if ((al_equal(op, "l.ult") && (xaListLen(as) === 2n) && al_eq(xaAirVOpTag(nth(0n, as)), sym("var")))) {
      const a0nm = xaAirVOpArg1(nth(0n, as));
      const o1 = nth(1n, as);
      const u1 = (
        (sar3M.has(a0nm) && al_truthy(xaAirR14duLimOkP(o1, vlenM)))
          ? mapPut(ultM, d, [(sar3M.get(a0nm) ?? null), a0nm, o1])
          : ultM
      );
      const al = (addlM.get(a0nm) ?? null);
      const u2 = (((!(al === null)) && al_equal(nth(1n, al), o1)) ? mapPut(ult2M, d, al) : ult2M);
      return xaAirR14duScanIv(iv, al_wrap((i + 1n)), n, vt, m8M, vlenM, ugeM, subM, sar3M, u1, add8M, addlM, u2);
    } else {
      return xaAirR14duScanIv(iv, al_wrap((i + 1n)), n, vt, m8M, vlenM, ugeM, subM, sar3M, ultM, add8M, addlM, ult2M);
    }
  }
}

// local
function xaAirR14duScanRpo(rpo: unknown, blks: readonly unknown[], vt: unknown, m8M: unknown, vlenM: unknown, ugeM: unknown, subM: unknown, sar3M: unknown, ultM: unknown, add8M: unknown, addlM: unknown, ult2M: unknown): unknown {
  if ((rpo === null)) {
    return [ultM, add8M, ult2M];
  } else {
    const iv = xaAirBlkInsts(al_vec_ref(blks, head(rpo)));
    const r = xaAirR14duScanIv(iv, 0n, al_len(iv), vt, m8M, vlenM, ugeM, subM, sar3M, ultM, add8M, addlM, ult2M);
    return xaAirR14duScanRpo(tail(rpo), blks, vt, nth(0n, r), nth(1n, r), nth(2n, r), nth(3n, r), nth(4n, r), nth(5n, r), nth(6n, r), nth(7n, r), nth(8n, r));
  }
}

/** Verify 2-pred negative-wrap diamond `p -> b` + `p -> neg -> b` proving `-L <= s < L <= 2^56` at `b`! */
// local
function xaAirR14duNegDiamondP(p: bigint, b: bigint, bnm: string, rf: unknown, blks: readonly unknown[], bi: unknown, pc: unknown, ult2M: unknown, snm: string, nop: unknown): unknown {
  const nnm = al_str(xaAirVOpArg1(rf));
  const neg = (bi.get(nnm) ?? null);
  if (((neg === null) ||
    (neg === b) ||
    (neg === p) ||
    (b === p) ||
    (!(al_equal((pc.get(neg) ?? null), 1n))) ||
    al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(blks, b)), "handler")) ||
    al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(blks, neg)), "handler")))) {
    return null;
  } else {
    const ntm = xaAirBlkTerm(al_vec_ref(blks, neg));
    if (((ntm === null) ||
      (!(al_equal(al_str(xaAirTermOp(ntm)), "br"))) ||
      (!(xaListLen(xaAirTermArgs(ntm)) === 3n)))) {
      return null;
    } else {
      const nas = xaAirTermArgs(ntm);
      const c2 = nth(0n, nas);
      const t2 = nth(1n, nas);
      const f2 = nth(2n, nas);
      return (
        al_eq(xaAirVOpTag(c2), sym("var")) &&
        (
          al_eq(xaAirVOpTag(t2), sym("blk-ref")) &&
          (
            al_eq(xaAirVOpTag(f2), sym("blk-ref")) &&
            (
              al_equal(al_str(xaAirVOpArg1(t2)), bnm) &&
              (
                al_bool((!(al_equal(al_str(xaAirVOpArg1(f2)), bnm)))) &&
                al_equal((ult2M.get(xaAirVOpArg1(c2)) ?? null), [snm, nop])
              )
            )
          )
        )
      );
    }
  }
}

// local
function xaAirR14duAddDom(dm: unknown, xnm: string, snm: string, add8M: unknown): unknown {
  const d1 = mapPut(dm, xnm, cons(snm, 0n));
  const ent = (add8M.get(xnm) ?? null);
  if (((ent === null) || d1.has(nth(0n, ent)))) {
    return d1;
  } else {
    return mapPut(d1, nth(0n, ent), cons(snm, nth(1n, ent)));
  }
}

// local
function xaAirR14duRwIv(iv: readonly unknown[], i: bigint, n: bigint, vt: unknown, nnM: unknown, bdM: unknown, add8M: unknown, frefs: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return cons((al_truthy(chg) ? xaAirListToVec(reverse(acc)) : iv), chg);
  } else {
    const ins = al_vec_ref(iv, i);
    const d = xaAirR4OneDst(ins);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const dty = ((d === null) ? "" : al_str(xaAirVDstType(head(xaAirInstDsts(ins)))));
    const clean = (
      al_bool((!(d === null))) &&
      (
        al_bool((xaAirInstFacts(ins) === null)) &&
        (al_bool((xaAirInstAttrs(ins) === null)) && al_bool((!frefs.has(d))))
      )
    );
    if ((al_truthy(clean) &&
      al_equal(op, "l.sar") &&
      al_equal(dty, "i64") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), 3n) &&
      al_truthy((() => {
        const ent = (add8M.get(xaAirVOpArg1(nth(0n, as))) ?? null);
        return (al_bool((!(ent === null))) && al_bool(bdM.has(nth(0n, ent))));
      })()))) {
      const ent = (add8M.get(xaAirVOpArg1(nth(0n, as))) ?? null);
      const pr = (bdM.get(nth(0n, ent)) ?? null);
      const s = head(pr);
      const dk = al_wrap((nth(1n, ent) - tail(pr)));
      const ni = xaAirMkInst(
        xaAirInstDsts(ins),
        "l.add",
        [[sym("var"), s], [sym("imm-i"), dk]],
        null,
        xaAirInstSrc(ins),
        null
      );
      return xaAirR14duRwIv(iv, al_wrap((i + 1n)), n, vt, nnM, bdM, add8M, frefs, cons(ni, acc), true);
    } else if ((al_truthy(clean) &&
      al_equal(op, "l.ge") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_equal(al_str(xaAirVOpType(nth(0n, as), vt)), "i64") &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), 0n) &&
      al_truthy((() => {
        const a = xaAirVOpArg1(nth(0n, as));
        const p0 = (nnM.get(a) ?? null);
        const ent = (add8M.get(a) ?? null);
        return (
          ((!(p0 === null)) && (tail(p0) === 0n))
            ? true
            : (
              (!(ent === null))
                ? (() => {
                  const px = (nnM.get(nth(0n, ent)) ?? null);
                  return (al_bool((!(px === null))) && al_bool((nth(1n, ent) >= tail(px))));
                })()
                : null
            )
        );
      })()))) {
      const ni = xaAirMkInst(
        xaAirInstDsts(ins),
        "l.eq",
        [[sym("imm-i"), 0n], [sym("imm-i"), 0n]],
        null,
        xaAirInstSrc(ins),
        null
      );
      return xaAirR14duRwIv(iv, al_wrap((i + 1n)), n, vt, nnM, bdM, add8M, frefs, cons(ni, acc), true);
    } else {
      return xaAirR14duRwIv(iv, al_wrap((i + 1n)), n, vt, nnM, bdM, add8M, frefs, cons(ins, acc), chg);
    }
  }
}

// local
function xaAirR14duWalkRpo(rpo: unknown, blks: readonly unknown[], bi: unknown, idom: unknown, pc: unknown, vt: unknown, ultM: unknown, ult2M: unknown, add8M: unknown, frefs: unknown, nnMs: unknown, bdMs: unknown, edits: unknown, chg: unknown): unknown {
  if ((rpo === null)) {
    return cons(edits, chg);
  } else {
    const b = head(rpo);
    const blk = al_vec_ref(blks, b);
    const bnm = al_str(xaAirBlkName(blk));
    const p = ((b === 0n) ? -1n : xaAirR13IdomGet(idom, b));
    const nn0 = (
      ((b === 0n) || (p === null) || (p < 0n))
        ? new Map()
        : (() => {
          const m = (nnMs.get(p) ?? null);
          if ((m === null)) {
            return new Map();
          } else {
            return m;
          }
        })()
    );
    const bd0 = (
      ((b === 0n) || (p === null) || (p < 0n))
        ? new Map()
        : (() => {
          const m = (bdMs.get(p) ?? null);
          if ((m === null)) {
            return new Map();
          } else {
            return m;
          }
        })()
    );
    const pbv = (pc.get(b) ?? null);
    const ptm = (
      ((b > 0n) && (!(p === null)) && (p >= 0n) && (al_equal(pbv, 1n) || al_equal(pbv, 2n)))
        ? xaAirBlkTerm(al_vec_ref(blks, p))
        : null
    );
    const hit = (
      ((!(ptm === null)) &&
        al_equal(al_str(xaAirTermOp(ptm)), "br") &&
        (xaListLen(xaAirTermArgs(ptm)) === 3n) &&
        al_eq(xaAirVOpTag(nth(0n, xaAirTermArgs(ptm))), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, xaAirTermArgs(ptm))), sym("blk-ref")) &&
        al_eq(xaAirVOpTag(nth(2n, xaAirTermArgs(ptm))), sym("blk-ref")) &&
        al_equal(al_str(xaAirVOpArg1(nth(1n, xaAirTermArgs(ptm)))), bnm) &&
        (!(al_equal(al_str(xaAirVOpArg1(nth(2n, xaAirTermArgs(ptm)))), bnm))))
        ? (ultM.get(xaAirVOpArg1(nth(0n, xaAirTermArgs(ptm)))) ?? null)
        : null
    );
    const nn1 = (
      ((!(hit === null)) &&
        al_equal(pbv, 1n) &&
        (!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")))))
        ? xaAirR14duAddDom(nn0, nth(0n, hit), nth(1n, hit), add8M)
        : nn0
    );
    const bd1 = (((!(hit === null)) &&
      al_equal(pbv, 1n) &&
      (!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler"))))) ? xaAirR14duAddDom(bd0, nth(0n, hit), nth(1n, hit), add8M) : (((!(hit === null)) &&
      al_equal(pbv, 2n) &&
      al_truthy(xaAirR14duNegDiamondP(p, b, bnm, nth(2n, xaAirTermArgs(ptm)), blks, bi, pc, ult2M, nth(1n, hit), nth(2n, hit)))) ? xaAirR14duAddDom(bd0, nth(0n, hit), nth(1n, hit), add8M) : bd0));
    const iv = xaAirBlkInsts(blk);
    const rr = (
      ((al_len(nn1) === 0n) && (al_len(bd1) === 0n))
        ? cons(iv, null)
        : xaAirR14duRwIv(iv, 0n, al_len(iv), vt, nn1, bd1, add8M, frefs, null, null)
    );
    const ed1 = (
      al_truthy(tail(rr))
        ? mapPut(edits, b, xaAirMkBlk(
          b,
          xaAirBlkName(blk),
          xaAirBlkParams(blk),
          head(rr),
          xaAirBlkTerm(blk),
          xaAirBlkAttrs(blk)
        ))
        : edits
    );
    return xaAirR14duWalkRpo(tail(rpo), blks, bi, idom, pc, vt, ultM, ult2M, add8M, frefs, mapPut(nnMs, b, nn1), mapPut(bdMs, b, bd1), ed1, (al_truthy(chg) ? chg : tail(rr)));
  }
}

export function xaAirOptR14DomUntagFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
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
        const it = xaAirDbpInstTgtsBlks(blks, 0n, nb, new Map());
        if ((al_len(it) > 0n)) {
          return fn;
        } else {
          const vl0 = xaAirR13nnVlenBlks(blks, 0n, nb, vt, new Map());
          const sc = xaAirR14duScanRpo(rpo, blks, vt, new Map(), vl0, new Map(), new Map(), new Map(), new Map(), new Map(), new Map(), new Map());
          const ultM = nth(0n, sc);
          const add8M = nth(1n, sc);
          const ult2M = nth(2n, sc);
          if ((al_len(ultM) === 0n)) {
            return fn;
          } else {
            const pc = xaAirOptLDpPredCounts(blks, 0n, nb, bi, new Map());
            const frefs = xaAirUivFactRefs(fn, blks, 0n, nb, xaAirDbpMarkPfacts(xaAirFnParams(fn), new Map()));
            const wr = xaAirR14duWalkRpo(rpo, blks, bi, idom, pc, vt, ultM, ult2M, add8M, frefs, new Map(), new Map(), new Map(), null);
            if ((!al_truthy(tail(wr)))) {
              return fn;
            } else {
              return xaAirOptLCfgDce(xaAirOptLFnCore(xaAirOptRebuildFn(fn, xaAirR2ApplyEdits(blks, 0n, nb, head(wr), null))));
            }
          }
        }
      }
    }
  }
}

/** Direct AIR-L text harness for R14-2 soundness unit tests. */
export function xaAirOptR14DomUntagText(src: string): unknown {
  const pr = xaAirParseStr(src);
  if ((head(pr) === null)) {
    throw new Error(tail(pr));
  } else {
    const m = tail(pr);
    const f = head(xaAirModFuncs(m));
    const f1 = xaAirOptR14DomUntagFn(f);
    return xaAirPrintMod(xaAirMkMod(xaAirModName(m), xaAirModData(m), [f1], xaAirModAttrs(m)));
  }
}

/** Direct AIR-L text harness for R13-1/R15-A scale-guard soundness unit tests. */
export function xaAirOptR13ScaleGuardText(src: string): unknown {
  const pr = xaAirParseStr(src);
  if ((head(pr) === null)) {
    throw new Error(tail(pr));
  } else {
    const m = tail(pr);
    const f = head(xaAirModFuncs(m));
    const f1 = xaAirOptR13ScaleGuardFn(f);
    return xaAirPrintMod(xaAirMkMod(xaAirModName(m), xaAirModData(m), [f1], xaAirModAttrs(m)));
  }
}

export function xaAirOptR6PostFn(fn: unknown): unknown {
  const fdu0 = xaAirOptR14DomUntagFn(fn);
  const fdu = (
    al_eq(fdu0, fn)
      ? fn
      : (() => {
        const u = xaAirOptR5UntagAffineFn(fdu0);
        return xaAirOptLCfgDce(xaAirOptR3WinGuardFn(xaAirOptR4I32Sar3Fn(xaAirR2jLoop(u, 16n))));
      })()
  );
  const f0a = xaAirOptR12UnboxFixSelFn(fdu);
  const f0b = xaAirOptR12UnboxNilMparamFn(f0a);
  const f0 = xaAirOptR11UntagCmpFn(f0b);
  const f1 = xaAirOptR10UnboxFixMparamFn(f0);
  const f2 = xaAirOptR9UntagMparamFn(f1);
  const f3 = xaAirOptR9TailDupFn(f2);
  const f3b = xaAirOptR11I32SextShlFn(f3);
  const f4 = xaAirOptR9LoadxFastFn(f3b);
  return f4;
}

/**
 * Post-module-IPA final CFG cleanup (`R10-B2` hot `l.ult` threading + `R10-B1` ALU sinking ->
 * `R11-1` untag-cmp -> `R13-1` scale-guard -> `R13-2` nonneg-ne-neg + loop-header guard bypass):
 * runs strictly AFTER `xa-air-r6m-rounds` so length-preservation proofs on single-pred store guards stay intact!
 */
export function xaAirOptR10PostModFns(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    const fn = head(fns);
    const f1 = xaAirOptR10SinkEdgeAluFn(xaAirOptR10ThreadHotUltFn(fn));
    const f1b = xaAirOptR11UntagCmpFn(f1);
    const f2 = xaAirOptR13ScaleGuardFn(f1b);
    const f3 = xaAirOptR17PostModFn(xaAirOptR13NonnegNeNegFn(f2));
    return xaAirOptR10PostModFns(tail(fns), cons(f3, acc));
  }
}

/** Post-`r4-unbox-fix-param` cleanup: re-run `untag-affine` + `i32-sar3` + `win-guard` on unboxed functions! */
export function xaAirOptR6PostR4ufFn(fn: unknown): unknown {
  const u = xaAirOptR5UntagAffineFn(fn);
  if (al_eq(u, fn)) {
    return fn;
  } else {
    return xaAirOptLCfgDce(xaAirOptR3WinGuardFn(xaAirOptR4I32Sar3Fn(xaAirR2jLoop(u, 16n))));
  }
}

/** Apply `xa-air-opt-r6-post-fn` to each function in `fns` (used by `xa-air-opt-r6-post-air-str`). */
// local
function xaAirOptR6PostFns(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    return xaAirOptR6PostFns(tail(fns), cons(xaAirOptR6PostFn(head(fns)), acc));
  }
}

/** Parse an AIR-L module string, run `xa-air-opt-r6-post-fn` on every function, and return the printed AIR-L text. */
export function xaAirOptR6PostAirStr(src: unknown): unknown {
  const pr = xaAirParseStr(src);
  if (al_truthy(xaAirErrP(pr))) {
    return ("ERR:" + al_str(tail(pr)));
  } else {
    const m = tail(pr);
    const fns1 = xaAirOptR6PostFns(xaAirModFuncs(m), null);
    return xaAirPrintMod(xaAirMkMod(xaAirModName(m), xaAirModData(m), fns1, xaAirModAttrs(m)));
  }
}

/** Parse an AIR-L module string, run `xa-air-opt-r10-post-mod-fns` on its functions, and return the printed AIR-L text. */
export function xaAirOptR10PostAirStr(src: unknown): unknown {
  const pr = xaAirParseStr(src);
  if (al_truthy(xaAirErrP(pr))) {
    return ("ERR:" + al_str(tail(pr)));
  } else {
    const m = tail(pr);
    const fns1 = xaAirOptR10PostModFns(xaAirModFuncs(m), null);
    return xaAirPrintMod(xaAirMkMod(xaAirModName(m), xaAirModData(m), fns1, xaAirModAttrs(m)));
  }
}

