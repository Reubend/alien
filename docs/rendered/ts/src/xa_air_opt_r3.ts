// [Alien pure view (ts) | 305 fns, 0 structs | 0 effectful]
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
function al_div(a: any, b: any): any { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
}
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

// local
function xaAirR3uConstFix(op: unknown, defM: unknown, vt: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(op), sym("var"))))) {
    return null;
  } else {
    const vn = xaAirVOpArg1(op);
    const ins = (defM.get(vn) ?? null);
    if (((!(ins === null)) &&
      al_equal(al_str(xaAirInstOp(ins)), "h.const") &&
      pairp(xaAirInstArgs(ins)) &&
      al_eq(xaAirVOpTag(head(xaAirInstArgs(ins))), sym("imm-i")))) {
      const k = xaAirVOpArg1(head(xaAirInstArgs(ins)));
      if ((al_truthy(xaAirS3FixnumP(k)) && (k >= -1000000000n) && (k <= 1000000000n))) {
        return k;
      } else {
        return null;
      }
    } else {
      const fs = xaAirVValFacts(vn, vt);
      const rg = (al_truthy(xaAirOptTagsHasP(fs, "fix")) ? xaAirOptBwRangeFact(fs) : null);
      if (((!(rg === null)) &&
        al_truthy(xaAirS3FixnumP(head(rg))) &&
        al_equal(head(rg), tail(rg)) &&
        (head(rg) >= -1000000000n) &&
        (head(rg) <= 1000000000n))) {
        return head(rg);
      } else {
        return null;
      }
    }
  }
}

// local
function xaAirR3uPartEdges(eds: unknown, hbid: bigint, idom: unknown, nb: bigint, defM: unknown, vt: unknown, exts: unknown, backs: unknown): unknown {
  if ((eds === null)) {
    if (((exts === null) || (backs === null))) {
      return null;
    } else {
      return cons(exts, backs);
    }
  } else {
    const e = head(eds);
    const pb = head(e);
    const op = tail(e);
    if (al_truthy(xaAirR1DomP(hbid, pb, idom, nb))) {
      return xaAirR3uPartEdges(tail(eds), hbid, idom, nb, defM, vt, exts, cons(e, backs));
    } else {
      const k = xaAirR3uConstFix(op, defM, vt);
      if ((k === null)) {
        return null;
      } else {
        return xaAirR3uPartEdges(tail(eds), hbid, idom, nb, defM, vt, cons(cons(pb, k), exts), backs);
      }
    }
  }
}

// local
function xaAirR3uMatchBacks(backs: unknown, ivBits: unknown, defM: unknown, ucntM: unknown, fwM: unknown, addM: unknown): unknown {
  if ((backs === null)) {
    return cons(fwM, addM);
  } else {
    const op = tail(head(backs));
    if ((!(al_eq(xaAirVOpTag(op), sym("var"))))) {
      return null;
    } else {
      const bv = xaAirVOpArg1(op);
      const fi = (defM.get(bv) ?? null);
      const fas = (
        ((!(fi === null)) &&
          al_equal(al_str(xaAirInstOp(fi)), "l.fix.word") &&
          (xaAirInstFacts(fi) === null))
          ? xaAirInstArgs(fi)
          : null
      );
      const av = (
        (pairp(fas) && (tail(fas) === null) && al_eq(xaAirVOpTag(head(fas)), sym("var")))
          ? xaAirVOpArg1(head(fas))
          : null
      );
      const ai = (((!(av === null)) && al_equal((ucntM.get(av) ?? null), 1n)) ? (defM.get(av) ?? null) : null);
      const aas = (
        ((!(ai === null)) &&
          al_equal(al_str(xaAirInstOp(ai)), "l.add") &&
          (xaAirInstFacts(ai) === null) &&
          al_truthy(xaAirR2jtAttrsOkP(xaAirInstAttrs(ai))))
          ? xaAirInstArgs(ai)
          : null
      );
      const st8 = (
        ((xaListLen(aas) === 2n) &&
          al_eq(xaAirVOpTag(nth(0n, aas)), sym("var")) &&
          al_equal(xaAirVOpArg1(nth(0n, aas)), ivBits) &&
          al_eq(xaAirVOpTag(nth(1n, aas)), sym("imm-i")) &&
          al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, aas)))))
          ? xaAirVOpArg1(nth(1n, aas))
          : -1n
      );
      const stp = (((st8 > 0n) && (st8 <= 8192n) && ((st8 & 7n) === 0n)) ? (st8 >> 3n) : -1n);
      if ((stp <= 0n)) {
        return null;
      } else {
        return xaAirR3uMatchBacks(tail(backs), ivBits, defM, ucntM, mapPut(fwM, bv, av), mapPut(addM, av, stp));
      }
    }
  }
}

// local
function xaAirR3uHdrBoundOk(hblk: unknown, ivBits: unknown, hbid: bigint, blocks: unknown, blkidx: unknown, idom: unknown, nb: bigint): unknown {
  const tm = xaAirBlkTerm(hblk);
  const is = xaAirBlkInsts(hblk);
  if (((tm === null) || (!(al_equal(al_str(xaAirTermOp(tm)), "br"))) || (al_len(is) < 2n))) {
    return null;
  } else {
    const tas = xaAirTermArgs(tm);
    const ci = al_vec_ref(is, al_wrap((al_len(is) - 1n)));
    const cop = al_str(xaAirInstOp(ci));
    const cas = xaAirInstArgs(ci);
    const cds = xaAirInstDsts(ci);
    const ok = (
      (al_equal(cop, "l.gt") || al_equal(cop, "l.ge"))
        ? (
          pairp(cds)
            ? (
              (tail(cds) === null)
                ? (
                  (xaListLen(cas) === 2n)
                    ? (
                      al_eq(xaAirVOpTag(nth(0n, cas)), sym("var"))
                        ? (
                          al_equal(xaAirVOpArg1(nth(0n, cas)), ivBits)
                            ? (
                              al_eq(xaAirVOpTag(nth(1n, cas)), sym("imm-i"))
                                ? (
                                  al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, cas))))
                                    ? (
                                      al_bool((xaAirVOpArg1(nth(1n, cas)) >= 0n)) &&
                                      (
                                        al_bool((xaAirVOpArg1(nth(1n, cas)) <= 8000000000n)) &&
                                        (
                                          al_bool(((xaAirVOpArg1(nth(1n, cas)) & 7n) === 0n)) &&
                                          (
                                            al_bool((xaListLen(tas) >= 3n)) &&
                                            (
                                              al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")) &&
                                              (
                                                al_equal(xaAirVOpArg1(nth(0n, tas)), xaAirVDstName(head(cds))) &&
                                                al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref"))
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
    const ebid = (al_truthy(ok) ? (blkidx.get(al_str(xaAirVOpArg1(nth(1n, tas)))) ?? null) : null);
    const etm = ((ebid === null) ? null : xaAirBlkTerm(al_vec_ref(blocks, ebid)));
    return (al_bool((!(etm === null))) && al_equal(al_str(xaAirTermOp(etm)), "ret"));
  }
}

// local
function xaAirR3uChkInsts(insts: readonly unknown[], i: bigint, n: bigint, iv: unknown, ivBits: unknown, fwM: unknown, addM: unknown, ucntM: unknown, sarM: unknown, offM: unknown, cmpM: unknown): unknown {
  if ((i >= n)) {
    return [sarM, offM, cmpM];
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    const one = (pairp(ds) && al_bool((tail(ds) === null)));
    const dn = (al_truthy(one) ? xaAirVDstName(head(ds)) : "");
    const useIv = al_bool((!(al_truthy(xaAirR2uNoEscOps(as, mapPut(new Map(), iv, true))))));
    const useVb = al_bool((!(al_truthy(xaAirR2uNoEscOps(as, mapPut(new Map(), ivBits, true))))));
    const useFw = al_bool((!(al_truthy(xaAirR2uNoEscOps(as, fwM)))));
    if (al_truthy(useFw)) {
      return null;
    } else if (al_truthy(useIv)) {
      if ((al_truthy(one) && al_equal(op, "l.val.bits") && al_equal(dn, ivBits))) {
        return xaAirR3uChkInsts(insts, al_wrap((i + 1n)), n, iv, ivBits, fwM, addM, ucntM, sarM, offM, cmpM);
      } else {
        return null;
      }
    } else if ((!al_truthy(useVb))) {
      return xaAirR3uChkInsts(insts, al_wrap((i + 1n)), n, iv, ivBits, fwM, addM, ucntM, sarM, offM, cmpM);
    } else if (addM.has(dn)) {
      return xaAirR3uChkInsts(insts, al_wrap((i + 1n)), n, iv, ivBits, fwM, addM, ucntM, sarM, offM, cmpM);
    } else if ((al_truthy(one) &&
      al_equal(op, "l.sar") &&
      (xaAirInstFacts(ins) === null) &&
      (xaAirInstAttrs(ins) === null) &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, as)), ivBits) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), 3n))) {
      return xaAirR3uChkInsts(insts, al_wrap((i + 1n)), n, iv, ivBits, fwM, addM, ucntM, mapPut(sarM, dn, true), offM, cmpM);
    } else if ((al_truthy(one) &&
      (al_equal(op, "l.add") || al_equal(op, "l.sub")) &&
      (xaAirInstFacts(ins) === null) &&
      (xaAirInstAttrs(ins) === null) &&
      al_equal((ucntM.get(dn) ?? null), 1n) &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, as)), ivBits) &&
      ((al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
          al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))) &&
          (xaAirVOpArg1(nth(1n, as)) >= -8000000000n) &&
          (xaAirVOpArg1(nth(1n, as)) <= 8000000000n) &&
          ((xaAirVOpArg1(nth(1n, as)) & 7n) === 0n)) ||
        (al_equal(op, "l.add") &&
          al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
          al_equal(xaAirVOpArg1(nth(1n, as)), ivBits))))) {
      const kind = (
        al_eq(xaAirVOpTag(nth(1n, as)), sym("var"))
          ? sym("dbl")
          : cons(op, al_div(xaAirVOpArg1(nth(1n, as)), 8n))
      );
      return xaAirR3uChkInsts(insts, al_wrap((i + 1n)), n, iv, ivBits, fwM, addM, ucntM, sarM, mapPut(offM, dn, kind), cmpM);
    } else if ((al_truthy(one) &&
      (al_equal(op, "l.gt") ||
        al_equal(op, "l.ge") ||
        al_equal(op, "l.lt") ||
        al_equal(op, "l.le") ||
        al_equal(op, "l.eq") ||
        al_equal(op, "l.ne")) &&
      (xaAirInstFacts(ins) === null) &&
      al_truthy(xaAirR2jtAttrsOkP(xaAirInstAttrs(ins))) &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, as)), ivBits) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))) &&
      (xaAirVOpArg1(nth(1n, as)) >= -8000000000n) &&
      (xaAirVOpArg1(nth(1n, as)) <= 8000000000n) &&
      ((xaAirVOpArg1(nth(1n, as)) & 7n) === 0n))) {
      return xaAirR3uChkInsts(insts, al_wrap((i + 1n)), n, iv, ivBits, fwM, addM, ucntM, sarM, offM, mapPut(cmpM, dn, cons(op, al_div(xaAirVOpArg1(nth(1n, as)), 8n))));
    } else {
      return null;
    }
  }
}

// local
function xaAirR3uChkBlks(blocks: readonly unknown[], b: bigint, nb: bigint, hname: unknown, pos: bigint, iv: unknown, ivBits: unknown, fwM: unknown, addM: unknown, ucntM: unknown, sarM: unknown, offM: unknown, cmpM: unknown): unknown {
  if ((b >= nb)) {
    return [sarM, offM, cmpM];
  } else {
    const blk = al_vec_ref(blocks, b);
    const iv0 = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const r = xaAirR3uChkInsts(iv0, 0n, al_len(iv0), iv, ivBits, fwM, addM, ucntM, sarM, offM, cmpM);
    const tmOk = (
      (!(r === null))
        ? ((tm === null) ? true : xaAirR3uTermOk(xaAirTermArgs(tm), hname, pos, iv, ivBits, fwM))
        : null
    );
    if ((!al_truthy(tmOk))) {
      return null;
    } else {
      return xaAirR3uChkBlks(blocks, al_wrap((b + 1n)), nb, hname, pos, iv, ivBits, fwM, addM, ucntM, nth(0n, r), nth(1n, r), nth(2n, r));
    }
  }
}

/** Verify every argument at index != `skip-pos` on a `blk-ref` to `hname` never references `iv`, `iv-bits`, or `fw-m`. */
// local
function xaAirR3uBrefOtherOk(as: unknown, i: bigint, skipPos: bigint, iv: unknown, ivBits: unknown, fwM: unknown): unknown {
  if ((as === null)) {
    return true;
  } else if ((i === skipPos)) {
    return xaAirR3uBrefOtherOk(tail(as), al_wrap((i + 1n)), skipPos, iv, ivBits, fwM);
  } else {
    const a = head(as);
    if ((al_eq(xaAirVOpTag(a), sym("var")) &&
      al_truthy((() => {
        const v = xaAirVOpArg1(a);
        return (al_equal(v, iv) || (al_equal(v, ivBits) || al_bool(fwM.has(v))));
      })()))) {
      return null;
    } else {
      return xaAirR3uBrefOtherOk(tail(as), al_wrap((i + 1n)), skipPos, iv, ivBits, fwM);
    }
  }
}

// local
function xaAirR3uTermOk(ops: unknown, hname: unknown, pos: bigint, iv: unknown, ivBits: unknown, fwM: unknown): unknown {
  if ((ops === null)) {
    return true;
  } else {
    const o = head(ops);
    const tg = xaAirVOpTag(o);
    if (al_eq(tg, sym("var"))) {
      const v = xaAirVOpArg1(o);
      if ((al_equal(v, iv) || al_equal(v, ivBits) || fwM.has(v))) {
        return null;
      } else {
        return xaAirR3uTermOk(tail(ops), hname, pos, iv, ivBits, fwM);
      }
    } else if (al_eq(tg, sym("blk-ref"))) {
      if (al_equal(al_str(xaAirVOpArg1(o)), hname)) {
        if (al_truthy(xaAirR3uBrefOtherOk(nth(2n, o), 0n, pos, iv, ivBits, fwM))) {
          return xaAirR3uTermOk(tail(ops), hname, pos, iv, ivBits, fwM);
        } else {
          return null;
        }
      } else if ((al_truthy(xaAirR2uNoEscOps(nth(2n, o), mapPut(mapPut(new Map(), iv, true), ivBits, true))) &&
        al_truthy(xaAirR2uNoEscOps(nth(2n, o), fwM)))) {
        return xaAirR3uTermOk(tail(ops), hname, pos, iv, ivBits, fwM);
      } else {
        return null;
      }
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirR3uTermOk(cons(nth(2n, o), tail(ops)), hname, pos, iv, ivBits, fwM);
    } else {
      return xaAirR3uTermOk(tail(ops), hname, pos, iv, ivBits, fwM);
    }
  }
}

// local
function xaAirR3uChkOffs(blocks: readonly unknown[], b: bigint, nb: bigint, offM: unknown, offSarM: unknown): unknown {
  if ((b >= nb)) {
    return offSarM;
  } else {
    const blk = al_vec_ref(blocks, b);
    const iv0 = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const tmOk = ((tm === null) ? true : xaAirR2uNoEscOps(xaAirTermArgs(tm), offM));
    if ((!al_truthy(tmOk))) {
      return null;
    } else {
      const r = xaAirR3uCoInsts(iv0, 0n, al_len(iv0), offM, offSarM);
      if ((r === null)) {
        return null;
      } else {
        return xaAirR3uChkOffs(blocks, al_wrap((b + 1n)), nb, offM, r);
      }
    }
  }
}

// local
function xaAirR3uCoInsts(insts: readonly unknown[], i: bigint, n: bigint, offM: unknown, offSarM: unknown): unknown {
  if ((i >= n)) {
    return offSarM;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    const usesO = al_bool((!(al_truthy(xaAirR2uNoEscOps(as, offM)))));
    if ((!al_truthy(usesO))) {
      return xaAirR3uCoInsts(insts, al_wrap((i + 1n)), n, offM, offSarM);
    } else if ((al_equal(op, "l.sar") &&
      pairp(ds) &&
      (tail(ds) === null) &&
      (xaAirInstFacts(ins) === null) &&
      (xaAirInstAttrs(ins) === null) &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      offM.has(xaAirVOpArg1(nth(0n, as))) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), 3n))) {
      return xaAirR3uCoInsts(insts, al_wrap((i + 1n)), n, offM, mapPut(offSarM, xaAirVDstName(head(ds)), xaAirVOpArg1(nth(0n, as))));
    } else {
      return null;
    }
  }
}

// local
function xaAirR3uRwInsts(insts: readonly unknown[], i: bigint, n: bigint, ivBits: unknown, ivU: unknown, fwM: unknown, addM: unknown, sarM: unknown, offM: unknown, offSarM: unknown, cmpM: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const ins = al_vec_ref(insts, i);
    const ds = xaAirInstDsts(ins);
    const one = (pairp(ds) && al_bool((tail(ds) === null)));
    const dn = (al_truthy(one) ? xaAirVDstName(head(ds)) : "");
    if ((al_equal(dn, ivBits) || fwM.has(dn) || sarM.has(dn) || offSarM.has(dn))) {
      return xaAirR3uRwInsts(insts, al_wrap((i + 1n)), n, ivBits, ivU, fwM, addM, sarM, offM, offSarM, cmpM, acc);
    } else if (addM.has(dn)) {
      const ni = xaAirMkInst(
        ds,
        "l.add",
        [[sym("var"), ivU], [sym("imm-i"), (addM.get(dn) ?? null)]],
        null,
        xaAirInstSrc(ins),
        null
      );
      return xaAirR3uRwInsts(insts, al_wrap((i + 1n)), n, ivBits, ivU, fwM, addM, sarM, offM, offSarM, cmpM, cons(ni, acc));
    } else if (offM.has(dn)) {
      const k = (offM.get(dn) ?? null);
      const ni = (
        al_eq(k, sym("dbl"))
          ? xaAirMkInst(ds, "l.add", [[sym("var"), ivU], [sym("var"), ivU]], null, xaAirInstSrc(ins), null)
          : xaAirMkInst(
            ds,
            head(k),
            [[sym("var"), ivU], [sym("imm-i"), tail(k)]],
            null,
            xaAirInstSrc(ins),
            null
          )
      );
      return xaAirR3uRwInsts(insts, al_wrap((i + 1n)), n, ivBits, ivU, fwM, addM, sarM, offM, offSarM, cmpM, cons(ni, acc));
    } else if (cmpM.has(dn)) {
      const c = (cmpM.get(dn) ?? null);
      const ni = xaAirMkInst(
        ds,
        head(c),
        [[sym("var"), ivU], [sym("imm-i"), tail(c)]],
        null,
        xaAirInstSrc(ins),
        null
      );
      return xaAirR3uRwInsts(insts, al_wrap((i + 1n)), n, ivBits, ivU, fwM, addM, sarM, offM, offSarM, cmpM, cons(ni, acc));
    } else {
      return xaAirR3uRwInsts(insts, al_wrap((i + 1n)), n, ivBits, ivU, fwM, addM, sarM, offM, offSarM, cmpM, cons(ins, acc));
    }
  }
}

// local
function xaAirR3uRwTerm(tm: unknown, hname: unknown, pos: bigint, b: bigint, extM: unknown, fwM: unknown): unknown {
  if ((tm === null)) {
    return tm;
  } else {
    return xaAirMkTerm(
      xaAirTermOp(tm),
      xaAirR3uRwTops(xaAirTermArgs(tm), hname, pos, b, extM, fwM, null),
      xaAirTermSrc(tm),
      xaAirTermAttrs(tm)
    );
  }
}

// local
function xaAirR3uRwBref(o: unknown, hname: unknown, pos: bigint, b: bigint, extM: unknown, fwM: unknown): unknown {
  if ((al_eq(xaAirVOpTag(o), sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(o)), hname))) {
    const as = nth(2n, o);
    const a = nth(pos, as);
    const na = (extM.has(b) ? [sym("imm-i"), (extM.get(b) ?? null)] : ((al_eq(xaAirVOpTag(a), sym("var")) && fwM.has(xaAirVOpArg1(a))) ? [sym("var"), (fwM.get(xaAirVOpArg1(a)) ?? null)] : a));
    return [sym("blk-ref"), xaAirVOpArg1(o), xaAirUivSetNth(as, pos, na, null)];
  } else {
    return o;
  }
}

// local
function xaAirR3uRwTops(ops: unknown, hname: unknown, pos: bigint, b: bigint, extM: unknown, fwM: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return reverse(acc);
  } else {
    const o = head(ops);
    const tg = xaAirVOpTag(o);
    const no = (al_eq(tg, sym("blk-ref")) ? xaAirR3uRwBref(o, hname, pos, b, extM, fwM) : (al_eq(tg, sym("sw-arm")) ? [sym("sw-arm"), nth(1n, o), xaAirR3uRwBref(nth(2n, o), hname, pos, b, extM, fwM)] : o));
    return xaAirR3uRwTops(tail(ops), hname, pos, b, extM, fwM, cons(no, acc));
  }
}

// local
function xaAirR3uBuildSm(ks: unknown, ivU: unknown, offSarM: unknown, sm: unknown): unknown {
  if ((ks === null)) {
    return sm;
  } else {
    return xaAirR3uBuildSm(tail(ks), ivU, offSarM, mapPut(sm, head(ks), [sym("var"), ((offSarM === null) ? ivU : (offSarM.get(head(ks)) ?? null))]));
  }
}

/** Returns nil if the same predecessor block `pb` carries two conflicting external init constants. */
// local
function xaAirR3uPutPairs(ps: unknown, m: unknown): unknown {
  if ((ps === null)) {
    return m;
  } else {
    const pb = head(head(ps));
    const kv = tail(head(ps));
    if ((m.has(pb) && (!(al_equal((m.get(pb) ?? null), kv))))) {
      return null;
    } else {
      return xaAirR3uPutPairs(tail(ps), mapPut(m, pb, kv));
    }
  }
}

// local
function xaAirR3uRwBlks(blocks: readonly unknown[], b: bigint, nb: bigint, hbid: bigint, hname: unknown, pos: bigint, ivBits: unknown, ivU: unknown, extM: unknown, fwM: unknown, addM: unknown, sarM: unknown, offM: unknown, offSarM: unknown, cmpM: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blocks, b);
    const nps = (
      (b === hbid)
        ? xaAirUivSetNth(xaAirBlkParams(blk), pos, [ivU, "i64", null], null)
        : xaAirBlkParams(blk)
    );
    const nis = xaAirR3uRwInsts(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), ivBits, ivU, fwM, addM, sarM, offM, offSarM, cmpM, null);
    const ntm = xaAirR3uRwTerm(xaAirBlkTerm(blk), hname, pos, b, extM, fwM);
    return xaAirR3uRwBlks(blocks, al_wrap((b + 1n)), nb, hbid, hname, pos, ivBits, ivU, extM, fwM, addM, sarM, offM, offSarM, cmpM, cons(xaAirMkBlk(b, xaAirBlkName(blk), nps, nis, ntm, xaAirBlkAttrs(blk)), acc));
  }
}

// local
function xaAirR3uTryParam(fn: unknown, blocks: readonly unknown[], hbid: bigint, pos: bigint, idom: unknown, blkidx: unknown, vt: unknown, defM: unknown, ucntM: unknown): unknown {
  const nb = al_len(blocks);
  const hblk = al_vec_ref(blocks, hbid);
  const hname = al_str(xaAirBlkName(hblk));
  const p = nth(pos, xaAirBlkParams(hblk));
  const iv = xaAirVParamName(p);
  const ivFs = xaAirVParamFacts(p);
  if ((!(al_equal(al_str(xaAirVParamType(p)), "val") && al_truthy(xaAirVHasFactP(ivFs, "fix"))))) {
    return null;
  } else {
    const ivBits = xaAirUivFindVbits(xaAirBlkInsts(hblk), 0n, al_len(xaAirBlkInsts(hblk)), iv);
    if (((ivBits === null) ||
      (!(al_truthy(xaAirR3uHdrBoundOk(hblk, ivBits, hbid, blocks, blkidx, idom, nb)))))) {
      return null;
    } else {
      const eds = xaAirUivInEdges(blocks, 0n, nb, hname, pos, null);
      const pe = ((xaListLen(eds) >= 2n) ? xaAirR3uPartEdges(eds, hbid, idom, nb, defM, vt, null, null) : null);
      if ((pe === null)) {
        return null;
      } else {
        const extM0 = xaAirR3uPutPairs(head(pe), new Map());
        const bm = (
          (extM0 === null)
            ? null
            : xaAirR3uMatchBacks(tail(pe), ivBits, defM, ucntM, new Map(), new Map())
        );
        if ((bm === null)) {
          return null;
        } else {
          const fwM = head(bm);
          const addM = tail(bm);
          const cr = xaAirR3uChkBlks(blocks, 0n, nb, hname, pos, iv, ivBits, fwM, addM, ucntM, new Map(), new Map(), new Map());
          if ((cr === null)) {
            return null;
          } else {
            const sarM = nth(0n, cr);
            const offM = nth(1n, cr);
            const cmpM = nth(2n, cr);
            const offSarM = ((al_len(offM) === 0n) ? new Map() : xaAirR3uChkOffs(blocks, 0n, nb, offM, new Map()));
            if (((offSarM === null) ||
              (!(al_len(offSarM) === al_len(offM))) ||
              ((al_len(sarM) === 0n) && (al_len(offM) === 0n)))) {
              return null;
            } else {
              const killM = xaAirR2mMergeMap(
                mapKeys(offM),
                offM,
                xaAirR2mMergeMap(
                  mapKeys(addM),
                  addM,
                  xaAirR2mMergeMap(
                    mapKeys(offSarM),
                    offSarM,
                    xaAirR2mMergeMap(
                      mapKeys(sarM),
                      sarM,
                      xaAirR2mMergeMap(mapKeys(fwM), fwM, mapPut(mapPut(new Map(), iv, true), ivBits, true))
                    )
                  )
                )
              );
              if ((!(al_truthy(xaAirR2uFactsCleanP(fn, blocks, killM))))) {
                return null;
              } else {
                const ivU = xaAirOptLoopFreshBlk(("_r3u_" + iv), "", hbid, vt, new Map());
                const extM = extM0;
                const b1 = xaAirR3uRwBlks(blocks, 0n, nb, hbid, hname, pos, ivBits, ivU, extM, fwM, addM, sarM, offM, offSarM, cmpM, null);
                const sm0 = xaAirR3uBuildSm(mapKeys(sarM), ivU, null, new Map());
                const sm = xaAirR3uBuildSm(mapKeys(offSarM), ivU, offSarM, sm0);
                const b2 = ((al_len(sm) === 0n) ? b1 : xaAirOptApplySubstBlks(b1, 0n, nb, sm, null));
                return xaAirOptLCfgDce(xaAirOptRebuildFn(fn, b2));
              }
            }
          }
        }
      }
    }
  }
}

// local
function xaAirR3uScanPs(fn: unknown, blocks: readonly unknown[], hbid: bigint, p: bigint, np: bigint, idom: unknown, blkidx: unknown, vt: unknown, defM: unknown, ucntM: unknown): unknown {
  if ((p >= np)) {
    return null;
  } else {
    const r = xaAirR3uTryParam(fn, blocks, hbid, p, idom, blkidx, vt, defM, ucntM);
    if ((!(r === null))) {
      return r;
    } else {
      return xaAirR3uScanPs(fn, blocks, hbid, al_wrap((p + 1n)), np, idom, blkidx, vt, defM, ucntM);
    }
  }
}

// local
function xaAirR3uScanBlks(fn: unknown, blocks: readonly unknown[], b: bigint, nb: bigint, idom: unknown, blkidx: unknown, vt: unknown, instTgts: unknown, defM: unknown, ucntM: unknown): unknown {
  if ((b >= nb)) {
    return fn;
  } else {
    const blk = al_vec_ref(blocks, b);
    const at = xaAirBlkAttrs(blk);
    if ((al_truthy(xaAirVHasAttrP(at, "loop-header")) &&
      (!(al_truthy(xaAirVHasAttrP(at, "handler")))) &&
      (!instTgts.has(al_str(xaAirBlkName(blk)))))) {
      const r = xaAirR3uScanPs(fn, blocks, b, 0n, xaListLen(xaAirBlkParams(blk)), idom, blkidx, vt, defM, ucntM);
      if ((!(r === null))) {
        return r;
      } else {
        return xaAirR3uScanBlks(fn, blocks, al_wrap((b + 1n)), nb, idom, blkidx, vt, instTgts, defM, ucntM);
      }
    } else {
      return xaAirR3uScanBlks(fn, blocks, al_wrap((b + 1n)), nb, idom, blkidx, vt, instTgts, defM, ucntM);
    }
  }
}

// local
function xaAirR3uRounds(fn: unknown, rem: bigint): unknown {
  if ((rem <= 0n)) {
    return fn;
  } else {
    const blocks = xaAirFnBlocks(fn);
    const nb = al_len(blocks);
    if ((nb < 3n)) {
      return fn;
    } else {
      const bi = xaAirFnBlkidx(fn);
      const vt = xaAirFnValtbl(fn);
      const idom = nth(2n, xaAirOptBlksPri(blocks, bi));
      const it = xaAirDbpInstTgtsBlks(blocks, 0n, nb, new Map());
      const sc = xaAirR1ScanBlks(blocks, 0n, nb, new Map(), new Map(), new Map(), new Map());
      const ur = xaAirR1UcntBlks(blocks, 0n, nb, new Map(), new Map());
      const fn1 = xaAirR3uScanBlks(fn, blocks, 1n, nb, idom, bi, vt, it, nth(0n, sc), head(ur));
      if (al_eq(fn1, fn)) {
        return fn;
      } else {
        return xaAirR3uRounds(fn1, al_wrap((rem - 1n)));
      }
    }
  }
}

/** Public R3-W1A entry: post-splice multi-backedge constant-bounded tagged-IV unboxer. */
export function xaAirOptR3UnboxCboundIvFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    return xaAirR3uRounds(fn, 4n);
  }
}

/** Nearest Common Dominator (NCA) of blocks `a` and `b` in dominator tree `idom`. */
// local
function xaAirR3sdDomAnc(x: bigint, idom: unknown, m: unknown, fuel: bigint): unknown {
  if (((x < 0n) || (fuel <= 0n))) {
    return m;
  } else {
    const p = (idom.get(x) ?? null);
    if (((p === null) || (p === x))) {
      return mapPut(m, x, true);
    } else {
      return xaAirR3sdDomAnc(p, idom, mapPut(m, x, true), al_wrap((fuel - 1n)));
    }
  }
}

// local
function xaAirR3sdClimb(y: bigint, idom: unknown, am: unknown, fuel: bigint): unknown {
  if (((y < 0n) || (fuel <= 0n))) {
    return -1n;
  } else if (am.has(y)) {
    return y;
  } else {
    const p = (idom.get(y) ?? null);
    if (((p === null) || (p === y))) {
      return -1n;
    } else {
      return xaAirR3sdClimb(p, idom, am, al_wrap((fuel - 1n)));
    }
  }
}

// local
function xaAirR3sdNca(a: bigint, b: bigint, idom: unknown): bigint {
  if ((a === b)) {
    return a;
  } else if (((a < 0n) || (b < 0n))) {
    return -1n;
  } else {
    return xaAirR3sdClimb(b, idom, xaAirR3sdDomAnc(a, idom, new Map(), 64n), 64n);
  }
}

// local
function xaAirR3sdMarkOps(ops: unknown, b: bigint, idom: unknown, um: unknown): unknown {
  if ((ops === null)) {
    return um;
  } else {
    const o = head(ops);
    const tg = xaAirVOpTag(o);
    if (al_eq(tg, sym("var"))) {
      const v = xaAirVOpArg1(o);
      const cur = (um.get(v) ?? null);
      const nv = ((cur === null) ? b : ((cur === b) ? b : xaAirR3sdNca(cur, b, idom)));
      return xaAirR3sdMarkOps(tail(ops), b, idom, mapPut(um, v, nv));
    } else if (al_eq(tg, sym("blk-ref"))) {
      return xaAirR3sdMarkOps(xaAppendFast(nth(2n, o), tail(ops)), b, idom, um);
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirR3sdMarkOps(cons(nth(2n, o), tail(ops)), b, idom, um);
    } else {
      return xaAirR3sdMarkOps(tail(ops), b, idom, um);
    }
  }
}

// local
function xaAirR3sdUblks(blocks: readonly unknown[], b: bigint, nb: bigint, idom: unknown, um: unknown): unknown {
  if ((b >= nb)) {
    return um;
  } else {
    const blk = al_vec_ref(blocks, b);
    const iv = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const u1 = xaAirR3sdUinsts(iv, 0n, al_len(iv), b, idom, um);
    const u2 = ((tm === null) ? u1 : xaAirR3sdMarkOps(xaAirTermArgs(tm), b, idom, u1));
    return xaAirR3sdUblks(blocks, al_wrap((b + 1n)), nb, idom, u2);
  }
}

/** Mark every SSA var referenced in a pinned op's operands or `imm-fact` payload as un-sinkable (`-1`). */
// local
function xaAirR3sdPinFact(stk: unknown, um: unknown): unknown {
  if ((stk === null)) {
    return um;
  } else {
    const x = head(stk);
    const tl = tail(stk);
    if (pairp(x)) {
      return xaAirR3sdPinFact(cons(head(x), cons(tail(x), tl)), um);
    } else if (stringp(x)) {
      return xaAirR3sdPinFact(tl, mapPut(um, x, -1n));
    } else if (symbolp(x)) {
      return xaAirR3sdPinFact(tl, mapPut(um, al_str(x), -1n));
    } else {
      return xaAirR3sdPinFact(tl, um);
    }
  }
}

/** Mark all operands of a pinned instruction (`h.refine`) as un-sinkable (`-1`) so defs never sink past it. */
// local
function xaAirR3sdPinOps(ops: unknown, um: unknown): unknown {
  if ((ops === null)) {
    return um;
  } else {
    const o = head(ops);
    const tg = xaAirVOpTag(o);
    if (al_eq(tg, sym("var"))) {
      return xaAirR3sdPinOps(tail(ops), mapPut(um, xaAirVOpArg1(o), -1n));
    } else if (al_eq(tg, sym("imm-fact"))) {
      return xaAirR3sdPinOps(tail(ops), xaAirR3sdPinFact([xaAirVOpArg1(o)], um));
    } else {
      return xaAirR3sdPinOps(tail(ops), um);
    }
  }
}

// local
function xaAirR3sdUinsts(iv: readonly unknown[], i: bigint, n: bigint, b: bigint, idom: unknown, um: unknown): unknown {
  if ((i >= n)) {
    return um;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const info = xaAirOpInfo(op);
    const pinned = (
      al_equal(op, "h.refine") ||
      (al_bool((!(info === null))) && al_bool((!((nth(5n, info) & 4n) === 0n))))
    );
    const u1 = (
      al_truthy(pinned)
        ? xaAirR3sdPinOps(xaAirInstArgs(ins), um)
        : xaAirR3sdMarkOps(xaAirInstArgs(ins), b, idom, um)
    );
    return xaAirR3sdUinsts(iv, al_wrap((i + 1n)), n, b, idom, u1);
  }
}

// local
function xaAirR3sdPathOk(cur: bigint, src: bigint, blocks: unknown, idom: unknown, instTgts: unknown, fuel: bigint): unknown {
  if ((cur === src)) {
    return true;
  } else if (((cur <= 0n) || (fuel <= 0n))) {
    return null;
  } else {
    const blk = al_vec_ref(blocks, cur);
    const at = xaAirBlkAttrs(blk);
    if ((al_truthy(xaAirVHasAttrP(at, "loop-header")) ||
      al_truthy(xaAirVHasAttrP(at, "handler")) ||
      instTgts.has(al_str(xaAirBlkName(blk))))) {
      return null;
    } else {
      const p = (idom.get(cur) ?? null);
      if (((p === null) || (p === cur))) {
        return null;
      } else {
        return xaAirR3sdPathOk(p, src, blocks, idom, instTgts, al_wrap((fuel - 1n)));
      }
    }
  }
}

/** True when operand list `ops` references any variable present in map `m`. */
export function xaAirR3sdOpsInP(ops: unknown, m: unknown): unknown {
  if ((ops === null)) {
    return null;
  } else if ((al_eq(xaAirVOpTag(head(ops)), sym("var")) && m.has(xaAirVOpArg1(head(ops))))) {
    return true;
  } else {
    return xaAirR3sdOpsInP(tail(ops), m);
  }
}

/** Mark any block parameter of type `ptr` into `m`. */
// local
function xaAirR3sdRawPs(ps: unknown, m: unknown): unknown {
  if ((ps === null)) {
    return m;
  } else {
    const p = head(ps);
    return xaAirR3sdRawPs(tail(ps), (al_equal(al_str(xaAirVParamType(p)), "ptr") ? mapPut(m, xaAirVParamName(p), true) : m));
  }
}

/** Mark dsts of `iv[i..n)` that are `ptr`, `l.val.bits` of a non-fixnum `val`, or `i64` derived from `m`. */
// local
function xaAirR3sdRawIs(iv: readonly unknown[], i: bigint, n: bigint, vt: unknown, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const ds = xaAirInstDsts(ins);
    const as = xaAirInstArgs(ins);
    const one = (pairp(ds) && al_bool((tail(ds) === null)));
    const dn = (al_truthy(one) ? xaAirVDstName(head(ds)) : null);
    const dty = (al_truthy(one) ? al_str(xaAirVDstType(head(ds))) : "");
    const bad = (
      al_truthy(one)
        ? (
          al_equal(dty, "ptr")
            ? true
            : (
              (al_equal(op, "l.val.bits") &&
                (!(pairp(as) &&
                  al_eq(xaAirVOpTag(head(as)), sym("var")) &&
                  al_truthy(xaAirOptLicmTagP(xaAirVValFacts(xaAirVOpArg1(head(as)), vt), "fix")))))
                ? true
                : (al_equal(dty, "i64") ? xaAirR3sdOpsInP(as, m) : null)
            )
        )
        : null
    );
    return xaAirR3sdRawIs(iv, al_wrap((i + 1n)), n, vt, (al_truthy(bad) ? mapPut(m, dn, true) : m));
  }
}

/** Collect variables holding raw heap pointers or non-fixnum `l.val.bits` (never sink their consumers across safepoints). */
export function xaAirR3sdRawBlks(rpo: unknown, blocks: readonly unknown[], vt: unknown, m: unknown): unknown {
  if ((rpo === null)) {
    return m;
  } else {
    const blk = al_vec_ref(blocks, head(rpo));
    const m1 = xaAirR3sdRawPs(xaAirBlkParams(blk), m);
    const iv = xaAirBlkInsts(blk);
    return xaAirR3sdRawBlks(tail(rpo), blocks, vt, xaAirR3sdRawIs(iv, 0n, al_len(iv), vt, m1));
  }
}

// local
function xaAirR3sdScanBlk(iv: readonly unknown[], i: bigint, n: bigint, src: bigint, blocks: unknown, idom: unknown, instTgts: unknown, um: unknown, frefs: unknown, rawM: unknown, kept: unknown, movedM: unknown): unknown {
  if ((i >= n)) {
    return cons(xaAirListToVec(reverse(kept)), movedM);
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const ds = xaAirInstDsts(ins);
    const one = (pairp(ds) && al_bool((tail(ds) === null)));
    const dn = (al_truthy(one) ? xaAirVDstName(head(ds)) : "");
    const dty = (al_truthy(one) ? al_str(xaAirVDstType(head(ds))) : "");
    const tgt = (al_truthy(one) ? (um.get(dn) ?? null) : null);
    const ok = (
      al_truthy(one)
        ? (
          (!(tgt === null))
            ? (
              (tgt >= 0n)
                ? (
                  (!(tgt === src))
                    ? (
                      al_truthy(xaAirR2ssPureSinkP(op, dty))
                        ? (
                          (xaAirInstFacts(ins) === null)
                            ? (
                              (xaAirInstAttrs(ins) === null)
                                ? (
                                  (!frefs.has(dn))
                                    ? (
                                      (!(al_truthy(xaAirR1BlkPinnedUsesP(blocks, tgt, dn))))
                                        ? (
                                          (!(al_truthy(xaAirR3sdOpsInP(xaAirInstArgs(ins), rawM))))
                                            ? xaAirR3sdPathOk(tgt, src, blocks, idom, instTgts, 16n)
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
    if (al_truthy(ok)) {
      return xaAirR3sdScanBlk(iv, al_wrap((i + 1n)), n, src, blocks, idom, instTgts, um, frefs, rawM, kept, mapPut(movedM, tgt, cons(ins, (movedM.get(tgt) ?? null))));
    } else {
      return xaAirR3sdScanBlk(iv, al_wrap((i + 1n)), n, src, blocks, idom, instTgts, um, frefs, rawM, cons(ins, kept), movedM);
    }
  }
}

// local
function xaAirR3sdPass(rpo: unknown, blocks: readonly unknown[], idom: unknown, instTgts: unknown, um: unknown, frefs: unknown, rawM: unknown, stripM: unknown, movedM: unknown, chg: unknown): unknown {
  if ((rpo === null)) {
    return [stripM, movedM, chg];
  } else {
    const b = head(rpo);
    const blk = al_vec_ref(blocks, b);
    const at = xaAirBlkAttrs(blk);
    if ((al_truthy(xaAirVHasAttrP(at, "handler")) || instTgts.has(al_str(xaAirBlkName(blk))))) {
      return xaAirR3sdPass(tail(rpo), blocks, idom, instTgts, um, frefs, rawM, stripM, movedM, chg);
    } else {
      const iv = xaAirBlkInsts(blk);
      const r = xaAirR3sdScanBlk(iv, 0n, al_len(iv), b, blocks, idom, instTgts, um, frefs, rawM, null, movedM);
      const bchg = al_bool((!(al_len(head(r)) === al_len(iv))));
      return xaAirR3sdPass(tail(rpo), blocks, idom, instTgts, um, frefs, rawM, (al_truthy(bchg) ? mapPut(stripM, b, head(r)) : stripM), tail(r), (al_truthy(chg) ? chg : bchg));
    }
  }
}

/** True when no block in `blocks[b..nb)` contains an arena/catch region op (prevents sinking across `h.arena.exit`). */
// local
function xaAirR3sdNoRegBlks(blocks: readonly unknown[], b: bigint, nb: bigint): unknown {
  if ((b >= nb)) {
    return true;
  } else {
    const iv = xaAirBlkInsts(al_vec_ref(blocks, b));
    if (al_truthy(xaAirR2rlNoRegP(iv, 0n, al_len(iv)))) {
      return xaAirR3sdNoRegBlks(blocks, al_wrap((b + 1n)), nb);
    } else {
      return null;
    }
  }
}

// local
function xaAirR3sdRebuild(blocks: readonly unknown[], b: bigint, nb: bigint, stripM: unknown, movedM: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blocks, b);
    const iv0 = (stripM.has(b) ? (stripM.get(b) ?? null) : xaAirBlkInsts(blk));
    const mv = (movedM.get(b) ?? null);
    const iv1 = ((mv === null) ? iv0 : xaAirR1PrependVec(reverse(mv), iv0, 0n, al_len(iv0), null));
    const nbk = (
      ((!stripM.has(b)) && (mv === null))
        ? blk
        : xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), iv1, xaAirBlkTerm(blk), xaAirBlkAttrs(blk))
    );
    return xaAirR3sdRebuild(blocks, al_wrap((b + 1n)), nb, stripM, movedM, cons(nbk, acc));
  }
}

/** Public R3-W1B entry (3 rounds in RPO order so chains `a -> b -> c` sink in exact topological dominance order!). */
// local
function xaAirR3sdRounds(fn: unknown, rem: bigint): unknown {
  if ((rem <= 0n)) {
    return fn;
  } else {
    const blocks = xaAirFnBlocks(fn);
    const nb = al_len(blocks);
    if ((nb < 3n)) {
      return fn;
    } else {
      const bi = xaAirFnBlkidx(fn);
      const pri = xaAirOptBlksPri(blocks, bi);
      const rpo = nth(1n, pri);
      const idom = nth(2n, pri);
      if ((!(xaListLen(rpo) === nb))) {
        return fn;
      } else {
        const it = xaAirDbpInstTgtsBlks(blocks, 0n, nb, new Map());
        const um = xaAirR3sdUblks(blocks, 0n, nb, idom, new Map());
        const frefs = xaAirUivFactRefs(fn, blocks, 0n, nb, xaAirDbpMarkPfacts(xaAirFnParams(fn), new Map()));
        const rawM = xaAirR3sdRawBlks(rpo, blocks, xaAirFnValtbl(fn), new Map());
        const pr = xaAirR3sdPass(rpo, blocks, idom, it, um, frefs, rawM, new Map(), new Map(), null);
        if ((!(al_truthy(nth(2n, pr))))) {
          return fn;
        } else {
          return xaAirR3sdRounds(xaAirOptRebuildFn(fn, xaAirR3sdRebuild(blocks, 0n, nb, nth(0n, pr), nth(1n, pr), null)), al_wrap((rem - 1n)));
        }
      }
    }
  }
}

// local
function xaAirR3olTinyLatchP(blk: unknown, blocks: unknown, blkidx: unknown): unknown {
  const tm = xaAirBlkTerm(blk);
  const at = xaAirBlkAttrs(blk);
  return (
    (xaAirBlkParams(blk) === null)
      ? (
        (al_len(xaAirBlkInsts(blk)) <= 2n)
          ? (
            (!(al_truthy(xaAirVHasAttrP(at, "handler"))))
              ? (
                (!(al_truthy(xaAirVHasAttrP(at, "loop-header"))))
                  ? (
                    (!(tm === null))
                      ? (
                        al_equal(al_str(xaAirTermOp(tm)), "jump")
                          ? (() => {
                            const as = xaAirTermArgs(tm);
                            const tid = (
                              (pairp(as) && al_eq(xaAirVOpTag(head(as)), sym("blk-ref")))
                                ? (blkidx.get(al_str(xaAirVOpArg1(head(as)))) ?? null)
                                : null
                            );
                            return (
                              (!(tid === null))
                                ? xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(blocks, tid)), "loop-header")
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
  );
}

// local
function xaAirR3olFind(blocks: readonly unknown[], b: bigint, nb: bigint, blkidx: unknown, predCnt: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const blk = al_vec_ref(blocks, b);
    const tm = xaAirBlkTerm(blk);
    if (((tm === null) || (!(al_equal(al_str(xaAirTermOp(tm)), "br"))))) {
      return xaAirR3olFind(blocks, al_wrap((b + 1n)), nb, blkidx, predCnt);
    } else {
      const tas = xaAirTermArgs(tm);
      const tid = (
        ((xaListLen(tas) >= 3n) && al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")))
          ? (blkidx.get(al_str(xaAirVOpArg1(nth(1n, tas)))) ?? null)
          : null
      );
      const fid = (
        ((xaListLen(tas) >= 3n) && al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref")))
          ? (blkidx.get(al_str(xaAirVOpArg1(nth(2n, tas)))) ?? null)
          : null
      );
      if (((!(tid === null)) &&
        (!(fid === null)) &&
        (!(fid === al_wrap((b + 1n)))) &&
        (fid > 0n) &&
        al_equal((predCnt.get(fid) ?? null), 1n) &&
        al_truthy(xaAirR3olTinyLatchP(al_vec_ref(blocks, fid), blocks, blkidx)) &&
        (!(al_truthy(xaAirR3olTinyLatchP(al_vec_ref(blocks, tid), blocks, blkidx)))))) {
        return cons(b, fid);
      } else {
        return xaAirR3olFind(blocks, al_wrap((b + 1n)), nb, blkidx, predCnt);
      }
    }
  }
}

// local
function xaAirR3olReorder(blocks: readonly unknown[], i: bigint, nb: bigint, after: bigint, mv: bigint, acc: unknown): unknown {
  if ((i >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else if ((i === mv)) {
    return xaAirR3olReorder(blocks, al_wrap((i + 1n)), nb, after, mv, acc);
  } else if ((i === after)) {
    return xaAirR3olReorder(blocks, al_wrap((i + 1n)), nb, after, mv, cons(al_vec_ref(blocks, mv), cons(al_vec_ref(blocks, i), acc)));
  } else {
    return xaAirR3olReorder(blocks, al_wrap((i + 1n)), nb, after, mv, cons(al_vec_ref(blocks, i), acc));
  }
}

export function xaAirOptR3OrderLatchFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    const blocks = xaAirFnBlocks(fn);
    const nb = al_len(blocks);
    if ((nb < 4n)) {
      return fn;
    } else {
      const bi = xaAirFnBlkidx(fn);
      const pc = xaAirOptLDpPredCounts(blocks, 0n, nb, bi, new Map());
      const hit = xaAirR3olFind(blocks, 1n, nb, bi, pc);
      if ((hit === null)) {
        return fn;
      } else {
        return xaAirOptRebuildFn(fn, xaAirR3olReorder(blocks, 0n, nb, head(hit), tail(hit), null));
      }
    }
  }
}

/**
 * Collect compiler-generated PTW fast twins `<base>__pwf` in `fns`: a function `nm` is verified as a compiler-generated
 * PTW twin ONLY when either (a) it carries `(ipa-owner base)` or (b) the same module `fns` defines the matching wrapper
 * `base` whose entry block 0 is the compiler-reserved `ptw_sb` stub tailcalling `nm`. User functions named `*__pwf`
 * never have a matching `ptw_sb` wrapper, so name collisions are impossible.
 */
// local
function xaAirR3PtwSbTargets(blks: readonly unknown[], twinNm: unknown): unknown {
  if ((al_len(blks) < 1n)) {
    return null;
  } else {
    const b0 = al_vec_ref(blks, 0n);
    const tm = xaAirBlkTerm(b0);
    return (
      al_equal(al_str(xaAirBlkName(b0)), "ptw_sb")
        ? (
          (!(tm === null))
            ? (() => {
              const top = al_str(xaAirTermOp(tm));
              const tas = xaAirTermArgs(tm);
              return (
                ((al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) &&
                  pairp(tas) &&
                  al_eq(xaAirVOpTag(head(tas)), sym("imm-sym")) &&
                  al_equal(al_str(xaAirVOpArg1(head(tas))), twinNm))
                  ? true
                  : xaAirR3PtwBlkTcP(blks, 1n, al_len(blks), twinNm)
              );
            })()
            : null
        )
        : null
    );
  }
}

// local
function xaAirR3PtwBlkTcP(blks: readonly unknown[], b: bigint, nb: bigint, twinNm: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blks, b));
    const ok = (
      al_bool((!(tm === null))) &&
      (
        (
          al_equal(al_str(xaAirTermOp(tm)), "tailcall") ||
          al_equal(al_str(xaAirTermOp(tm)), "tailcall.u")
        ) &&
        (
          pairp(xaAirTermArgs(tm)) &&
          (
            al_eq(xaAirVOpTag(head(xaAirTermArgs(tm))), sym("imm-sym")) &&
            al_equal(al_str(xaAirVOpArg1(head(xaAirTermArgs(tm)))), twinNm)
          )
        )
      )
    );
    if (al_truthy(ok)) {
      return true;
    } else {
      return xaAirR3PtwBlkTcP(blks, al_wrap((b + 1n)), nb, twinNm);
    }
  }
}

// local
function xaAirR3PtwWrapMap(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return acc;
  } else {
    const fn = head(fns);
    const blks = xaAirFnBlocks(fn);
    return xaAirR3PtwWrapMap(tail(fns), (
      ((al_len(blks) >= 1n) && al_equal(al_str(xaAirBlkName(al_vec_ref(blks, 0n))), "ptw_sb"))
        ? mapPut(acc, xaAirFnName(fn), blks)
        : acc
    ));
  }
}

/**
 * Collect compiler-generated PTW fast twins `<base>__pwf` in `fns`: a function `nm` is admitted ONLY when:
 * 1) it carries verifier-backed module-private visibility (`mod-local` or `closed-world`, non-`entry`, non-`ffi-export`), AND
 * 2) the same module `fns` defines the matching `ptw_sb` wrapper `<base>` tailcalling `nm`.
 * Because `xa-air-ptw-twin-attrs` stamps `mod-local` on every compiler-generated twin (never externally exported),
 * no externally linkable XAO/`--lib` function can spoof visibility even with a crafted `ptw_sb` block.
 */
// local
function xaAirR3PtwTwinsLoop(fns: unknown, wm: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return acc;
  } else {
    const fn = head(fns);
    const nm = xaAirFnName(fn);
    const at = xaAirFnAttrs(fn);
    const n = al_len(nm);
    const visOk = (
      al_truthy(al_or(xaAirVHasAttrP(at, "mod-local"), () => xaAirVHasAttrP(at, "closed-world")))
        ? (
          al_bool((!(al_truthy(xaAirVHasAttrP(at, "entry"))))) &&
          al_bool((!(al_truthy(xaAirVHasAttrP(at, "ffi-export")))))
        )
        : null
    );
    const ok = (
      al_truthy(visOk)
        ? (
          (n > 5n)
            ? (
              al_truthy(stringEqAt(nm, al_wrap((n - 5n)), "__pwf"))
                ? (() => {
                  const wblks = (wm.get(al_sub(nm, 0n, al_wrap((n - 5n)))) ?? null);
                  return ((!(wblks === null)) ? xaAirR3PtwSbTargets(wblks, nm) : null);
                })()
                : null
            )
            : null
        )
        : null
    );
    return xaAirR3PtwTwinsLoop(tail(fns), wm, (al_truthy(ok) ? mapPut(acc, nm, true) : acc));
  }
}

export function xaAirR3PtwTwinsMap(fns: unknown): unknown {
  return xaAirR3PtwTwinsLoop(fns, xaAirR3PtwWrapMap(fns, new Map()), new Map());
}

export function xaAirR3ipPwfNameP(nm: unknown): unknown {
  const n = al_len(nm);
  return ((n >= 5n) ? stringEqAt(nm, al_wrap((n - 5n)), "__pwf") : null);
}

// local
function xaAirR3ipInstsOk(iv: readonly unknown[], i: bigint, n: bigint, top: string): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const info = xaAirOpInfo(op);
    const as = xaAirInstArgs(ins);
    if (((al_equal(op, "call.rt") &&
        (i === al_wrap((n - 1n))) &&
        al_equal(top, "unreachable") &&
        (xaAirInstDsts(ins) === null) &&
        (xaListLen(as) === 1n) &&
        al_eq(xaAirVOpTag(head(as)), sym("imm-sym")) &&
        al_truthy((() => {
          const sn = al_str(xaAirVOpArg1(head(as)));
          return (
            al_equal(sn, "rt_err_i32_rng") ||
            (al_equal(sn, "rt_err_u8_rng") || (al_equal(sn, "rt_prim_oob") || al_equal(sn, "rt_div_zero")))
          );
        })())) ||
      ((!(info === null)) &&
        (!al_truthy(xaAirVAnyCallOpP(op))) &&
        (!(al_equal(op, "l.alloc"))) &&
        (!(al_equal(op, "h.alloc"))) &&
        ((nth(4n, info) & 156n) === 0n)))) {
      return xaAirR3ipInstsOk(iv, al_wrap((i + 1n)), n, top);
    } else {
      return null;
    }
  }
}

export function xaAirR3ipBlksOk(blocks: readonly unknown[], b: bigint, nb: bigint, vt: unknown, blkidx: unknown, ni: bigint): bigint {
  if ((b >= nb)) {
    return ni;
  } else {
    const blk = al_vec_ref(blocks, b);
    const iv = xaAirBlkInsts(blk);
    const k = al_len(iv);
    const ni1 = al_wrap((ni + k));
    const at = xaAirBlkAttrs(blk);
    const tm = xaAirBlkTerm(blk);
    const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
    const tas = ((tm === null) ? null : xaAirTermArgs(tm));
    const tmOk = (
      (!(tm === null))
        ? (
          (xaAirTermAttrs(tm) === null)
            ? (
              al_truthy(xaAirOptHInlineTermRefsValidP(tas, blkidx))
                ? (
                  al_equal(top, "jump")
                    ? true
                    : (
                      al_equal(top, "br")
                        ? true
                        : (
                          al_equal(top, "unreachable")
                            ? true
                            : al_or(
                              xaAirOptNonuserTrapP(top, tas),
                              () => (al_equal(top, "ret") ? ((xaListLen(tas) === 1n) ? xaAirOptLicmVarP(head(tas)) : null) : null)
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
    if (((ni1 <= 480n) &&
      al_truthy(tmOk) &&
      (!(al_truthy(xaAirVHasAttrP(at, "handler")))) &&
      al_truthy(xaAirOptHInlineParamsOkP(xaAirBlkParams(blk), vt)) &&
      al_truthy(xaAirOptLlParamsOkP(xaAirBlkParams(blk))) &&
      al_truthy(xaAirR3ipInstsOk(iv, 0n, k, top)))) {
      return xaAirR3ipBlksOk(blocks, al_wrap((b + 1n)), nb, vt, blkidx, ni1);
    } else {
      return -1n;
    }
  }
}

// local
function xaAirR3ipCands(fns: unknown, ptwM: unknown, badM: unknown, acc: unknown): unknown {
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
                                al_bool((xaListLen(xaAirBlkParams(al_vec_ref(blocks, 0n))) === xaAirFnParamsLen(fn)))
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
    return xaAirR3ipCands(tail(fns), ptwM, badM, ((ni >= 0n) ? mapPut(acc, nm, cons(fn, ni)) : acc));
  }
}

// local
function xaAirFnParamsLen(fn: unknown): bigint {
  return xaListLen(xaAirFnParams(fn));
}

// local
function xaAirR3ipMap(fns: unknown, ptwM: unknown, cands: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    const fn = head(fns);
    const nm = xaAirFnName(fn);
    const at = xaAirFnAttrs(fn);
    const blocks = xaAirFnBlocks(fn);
    const nfn = (
      (ptwM.has(nm) &&
        al_truthy(xaAirOptLicmTagP(at, "loop-opt")) &&
        (!(al_truthy(xaAirVHasAttrP(at, "wproof-body")))) &&
        (!(al_truthy(xaAirVHasAttrP(at, "acr-preempt")))) &&
        (!(al_truthy(xaAirOptHasHandlerP(blocks, 0n, al_len(blocks))))))
        ? xaAirOptLlFnLoop(fn, cands, 8n, 600n)
        : fn
    );
    return xaAirR3ipMap(tail(fns), ptwM, cands, cons(nfn, acc));
  }
}

// local
function xaAirR3UnrollMod(fns: unknown, ptwM: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    const f = head(fns);
    const isP = (al_truthy(xaAirOptLoopEnabledP(f)) ? al_bool(ptwM.has(xaAirFnName(f))) : null);
    const fj = (al_truthy(isP) ? xaAirR2jLoop(f, 64n) : f);
    const f0 = (al_eq(fj, f) ? f : xaAirOptLFnCore(fj));
    const f1 = (al_truthy(isP) ? xaAirR2uRounds(f0, 10n) : f0);
    const f2 = (al_eq(f1, f0) ? f0 : xaAirOptLFnCore(xaAirR2jLoop(f1, 64n)));
    return xaAirR3UnrollMod(tail(fns), ptwM, cons(f2, acc));
  }
}

export function xaAirOptR3InlPwfFns(fns: unknown): unknown {
  const ptwM = xaAirR3PtwTwinsMap(fns);
  const f0 = ((al_len(ptwM) === 0n) ? fns : xaAirR3UnrollMod(fns, ptwM, null));
  const bad0 = ((al_len(ptwM) === 0n) ? new Map() : tail(xaAirR3lpScanCFns(f0, new Map(), new Map())));
  const c1 = ((al_len(ptwM) === 0n) ? new Map() : xaAirR3ipCands(f0, ptwM, bad0, new Map()));
  const f1 = ((al_len(c1) === 0n) ? f0 : xaAirR3ipMap(f0, ptwM, c1, null));
  const f1u = (al_eq(f1, f0) ? f1 : xaAirR3UnrollMod(f1, ptwM, null));
  const bad1 = (al_eq(f1u, f0) ? bad0 : tail(xaAirR3lpScanCFns(f1u, new Map(), new Map())));
  const c2 = (al_eq(f1u, f0) ? new Map() : xaAirR3ipCands(f1u, ptwM, bad1, new Map()));
  const f2 = ((al_len(c2) === 0n) ? f1u : xaAirR3ipMap(f1u, ptwM, c2, null));
  if (al_eq(f2, f1u)) {
    return f2;
  } else {
    return xaAirR3UnrollMod(f2, ptwM, null);
  }
}

/** Public R2/R3 post-splice module pass driver (relocated from `xa_air_fmt` to keep it < 3000 LOC). */
export function xaAirOptR2PostFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    const f0a = xaAirOptR2RecTcPeelFn(fn);
    const f0b = xaAirOptR2RecLeafFn(f0a);
    const f0c = xaAirOptR2SplitDomEqFn(f0b);
    const f0 = xaAirOptR3SplitDomUleFn(f0c);
    const f1 = xaAirR2uRounds(f0, 10n);
    const f1b0 = (al_eq(f1, f0) ? f1 : xaAirR2jLoop(f1, 64n));
    const f1b = xaAirOptR3FixI32ParamFn(f1b0);
    const f1s = xaAirOptR1Sar3FnEx(f1b, true);
    const f1c0 = ((al_eq(f1b, f0) && al_eq(f1s, f1b)) ? f1s : xaAirOptLFnCore(f1s));
    const f1d = xaAirOptR3DomSar3Fn(f1c0);
    const f1c = xaAirOptR3WinGuardFn((al_eq(f1b, f0) ? f1d : xaAirOptBwFn(f1d)));
    const f2a = xaAirOptR3DropDupBceFn(xaAirOptR3WrapCseFn(xaAirOptR3FoldI32CmpFn(xaAirOptR2PostDomFn(f1c))));
    const f2m = xaAirOptR3PredStFwdFn(f2a);
    const f2 = xaAirOptR16F64DivsqrtSlpFn(xaAirOptR3DeadStorexFn(xaAirOptR2MemfwdFn(xaAirOptR2Slp2Fn(f2m))));
    const f2u = xaAirOptR2UnswitchLeafFn(f2);
    const f2u2 = (al_eq(f2u, f2) ? f2u : xaAirR2uRounds(f2u, 4n));
    const f2j = xaAirOptR2JthreadFn(f2u2);
    const f2s = xaAirOptR3SinkDomFn(f2j);
    const f2b = xaAirOptR2SchedSelFn(f2s);
    const f3 = xaAirOptR2ConstHoistFn(f2b);
    const f3u0 = xaAirOptUnboxTagIvFn(f3);
    const f3u = xaAirOptR3UnboxCboundIvFn(f3u0);
    const f4 = xaAirOptR2Unroll2StridedFn(f3u);
    const f4s = (al_eq(f4, f3u) ? f4 : xaAirOptR1Sar3FnEx(f4, true));
    const f5 = xaAirOptR3MlLoopFn(f4s);
    const f5b = xaAirOptR4PostFn(f5);
    const f6 = xaAirOptR3OrderLatchFn(f5b);
    if (al_eq(f6, fn)) {
      return fn;
    } else {
      return xaAirOptLCseImm64Fn(xaAirOptLHoistImm64Fn(f6));
    }
  }
}

/** Run R2/R3/R4/R5/R9/R10 post-splice module passes with `mod-data` escape tracking. */
export function xaAirOptR2PostModData(fns: unknown, modData: unknown): unknown {
  const f1 = xaAirOptR3InlPwfFns(fns);
  const f2 = xaAirOptR3PropLenRetFnsData(xaAirOptR3IpaI32PwfFnsData(f1, modData), modData);
  return xaAirOptR4PostModData(xaAirOptR2PostModLoop(f2, null), modData);
}

/** Legacy 1-arg wrapper forwarding `nil` `mod-data`. */
export function xaAirOptR2PostMod(fns: unknown): unknown {
  return xaAirOptR2PostModData(fns, null);
}

// local
function xaAirOptR2PostModLoop(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    return xaAirOptR2PostModLoop(tail(fns), cons(xaAirOptR2PostFn(head(fns)), acc));
  }
}

export function xaAirOptR3SinkDomFn(fn: unknown): unknown {
  if (((!al_truthy(xaAirOptLoopEnabledP(fn))) ||
    al_truthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "ffi-export")) ||
    al_truthy((() => {
      const blks = xaAirFnBlocks(fn);
      return al_bool((!(al_truthy(xaAirR3sdNoRegBlks(blks, 0n, al_len(blks))))));
    })()))) {
    return fn;
  } else {
    return xaAirR3sdRounds(fn, 3n);
  }
}

/**
 * R3-W5A: Dominating `l.ule x K` Short-Circuit Join Splitting (`and_5 -> els_3` where `0 <= x <= K` is proven!).
 * When `P` ends in `br (l.ule x (i K)) A J` and `A` (1-pred) branches to `J` (`pred-cnt[J] == 2`, `<= 14` non-loop
 * reachable blocks in `J`'s region containing `(l.gt x K)` or `(l.lt x 0)`), clone `J`'s region for `A -> J`
 * folding `(l.gt x K) -> 0` and `(l.lt x 0) -> 0` (100% sound: `x <=u K` implies `0 <= x <= K`!).
 */
// local
function xaAirR3ulHasCmp(iv: readonly unknown[], i: bigint, n: bigint, x: unknown, k: bigint): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    if (((xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, as)), x) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      ((al_equal(op, "l.gt") && al_equal(xaAirVOpArg1(nth(1n, as)), k)) ||
        (al_equal(op, "l.lt") && al_equal(xaAirVOpArg1(nth(1n, as)), 0n))))) {
      return true;
    } else {
      return xaAirR3ulHasCmp(iv, al_wrap((i + 1n)), n, x, k);
    }
  }
}

// local
function xaAirR3ulFoldIs(iv: readonly unknown[], i: bigint, n: bigint, x: unknown, k: bigint, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    const hit = (
      pairp(ds) &&
      (
        al_bool((tail(ds) === null)) &&
        (
          al_bool((xaListLen(as) === 2n)) &&
          (
            al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
            (
              al_equal(xaAirVOpArg1(nth(0n, as)), x) &&
              (
                al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
                (
                  (al_equal(op, "l.gt") && al_equal(xaAirVOpArg1(nth(1n, as)), k)) ||
                  (al_equal(op, "l.lt") && al_equal(xaAirVOpArg1(nth(1n, as)), 0n))
                )
              )
            )
          )
        )
      )
    );
    const nins = (
      al_truthy(hit)
        ? xaAirMkInst(
          ds,
          "l.eq",
          [[sym("imm-i"), 0n], [sym("imm-i"), 1n]],
          xaAirInstFacts(ins),
          xaAirInstSrc(ins),
          xaAirInstAttrs(ins)
        )
        : ins
    );
    return xaAirR3ulFoldIs(iv, al_wrap((i + 1n)), n, x, k, cons(nins, acc));
  }
}

// local
function xaAirR3ulReach(wl: unknown, blocks: unknown, bi: unknown, jbid: bigint, seen: unknown, lim: bigint): unknown {
  if ((wl === null)) {
    return seen;
  } else if ((lim <= 0n)) {
    return null;
  } else {
    const b = head(wl);
    if (seen.has(b)) {
      return xaAirR3ulReach(tail(wl), blocks, bi, jbid, seen, lim);
    } else {
      const blk = al_vec_ref(blocks, b);
      const at = xaAirBlkAttrs(blk);
      if ((al_truthy(xaAirVHasAttrP(at, "handler")) || al_truthy(xaAirVHasAttrP(at, "loop-header")))) {
        if ((b === jbid)) {
          return null;
        } else {
          return xaAirR3ulReach(tail(wl), blocks, bi, jbid, seen, lim);
        }
      } else {
        const tm = xaAirBlkTerm(blk);
        const nx = ((tm === null) ? null : xaAirR2eqTargs(xaAirTermArgs(tm), bi, null));
        return xaAirR3ulReach(xaRevPrepend(nx, tail(wl)), blocks, bi, jbid, mapPut(seen, b, true), al_wrap((lim - 1n)));
      }
    }
  }
}

// local
function xaAirR3ulClone(bids: unknown, blocks: unknown, vren: unknown, bsetN: unknown, sfx: unknown, x: unknown, k: bigint, acc: unknown): unknown {
  if ((bids === null)) {
    return reverse(acc);
  } else {
    const blk = al_vec_ref(blocks, head(bids));
    const bn = (al_str(xaAirBlkName(blk)) + sfx);
    const nps = xaAirR2uRenDsts(xaAirBlkParams(blk), vren, null);
    const iv0 = xaAirR3ulFoldIs(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), x, k, null);
    const nis = xaAirR2uRenInsts(iv0, 0n, al_len(iv0), vren, bsetN, "", "", sfx, null);
    const tm = xaAirBlkTerm(blk);
    const ntm = (
      (tm === null)
        ? null
        : xaAirMkTerm(
          xaAirTermOp(tm),
          xaAirR2uRenOps(xaAirTermArgs(tm), vren, bsetN, "", "", sfx, null),
          xaAirTermSrc(tm),
          xaAirTermAttrs(tm)
        )
    );
    return xaAirR3ulClone(tail(bids), blocks, vren, bsetN, sfx, x, k, cons(xaAirMkBlk(-1n, bn, nps, nis, ntm, xaAirBlkAttrs(blk)), acc));
  }
}

// local
function xaAirR3ulScan(blocks: readonly unknown[], b: bigint, nb: bigint, bi: unknown, predCnt: unknown, defM: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const blk = al_vec_ref(blocks, b);
    const tm = xaAirBlkTerm(blk);
    if (((tm === null) ||
      (!(al_equal(al_str(xaAirTermOp(tm)), "br"))) ||
      (!(xaAirTermAttrs(tm) === null)))) {
      return xaAirR3ulScan(blocks, al_wrap((b + 1n)), nb, bi, predCnt, defM);
    } else {
      const tas = xaAirTermArgs(tm);
      const ci = (
        ((xaListLen(tas) >= 3n) && al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")))
          ? (defM.get(xaAirVOpArg1(nth(0n, tas))) ?? null)
          : null
      );
      const cas = (((!(ci === null)) && al_equal(al_str(xaAirInstOp(ci)), "l.ule")) ? xaAirInstArgs(ci) : null);
      const abid = (
        ((xaListLen(cas) === 2n) &&
          al_eq(xaAirVOpTag(nth(0n, cas)), sym("var")) &&
          al_eq(xaAirVOpTag(nth(1n, cas)), sym("imm-i")) &&
          al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, cas)))) &&
          (xaAirVOpArg1(nth(1n, cas)) >= 0n) &&
          al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")) &&
          (nth(2n, nth(1n, tas)) === null) &&
          al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref")) &&
          (nth(2n, nth(2n, tas)) === null))
          ? (bi.get(al_str(xaAirVOpArg1(nth(1n, tas)))) ?? null)
          : null
      );
      const jbid = ((abid === null) ? null : (bi.get(al_str(xaAirVOpArg1(nth(2n, tas)))) ?? null));
      const ablk = (
        ((!(abid === null)) &&
          (!(jbid === null)) &&
          (!(abid === jbid)) &&
          al_equal((predCnt.get(abid) ?? null), 1n) &&
          al_equal((predCnt.get(jbid) ?? null), 2n))
          ? al_vec_ref(blocks, abid)
          : null
      );
      const atm = ((ablk === null) ? null : xaAirBlkTerm(ablk));
      const atas = (
        ((!(atm === null)) &&
          al_equal(al_str(xaAirTermOp(atm)), "br") &&
          (xaAirTermAttrs(atm) === null))
          ? xaAirTermArgs(atm)
          : null
      );
      const jnm = ((jbid === null) ? "" : al_str(xaAirBlkName(al_vec_ref(blocks, jbid))));
      const aToJ = (
        al_bool((xaListLen(atas) >= 3n)) &&
        (
          al_eq(xaAirVOpTag(nth(2n, atas)), sym("blk-ref")) &&
          (
            al_equal(al_str(xaAirVOpArg1(nth(2n, atas))), jnm) &&
            al_bool((nth(2n, nth(2n, atas)) === null))
          )
        )
      );
      const x = (al_truthy(aToJ) ? xaAirVOpArg1(nth(0n, cas)) : null);
      const k = (al_truthy(aToJ) ? xaAirVOpArg1(nth(1n, cas)) : 0n);
      const rset = (
        (al_truthy(aToJ) &&
          al_truthy(xaAirR3ulHasCmp(xaAirBlkInsts(al_vec_ref(blocks, jbid)), 0n, al_len(xaAirBlkInsts(al_vec_ref(blocks, jbid))), x, k)))
          ? xaAirR3ulReach([jbid], blocks, bi, jbid, new Map(), 18n)
          : null
      );
      if ((!(rset === null))) {
        return [abid, jbid, x, k, rset, mapKeys(rset)];
      } else {
        return xaAirR3ulScan(blocks, al_wrap((b + 1n)), nb, bi, predCnt, defM);
      }
    }
  }
}

// local
function xaAirR3ulFindClamp(iv: readonly unknown[], i: bigint, n: bigint, gtM: unknown, ltM: unknown, nsel: bigint, b0Dset: unknown, skipX: unknown): unknown {
  if ((i >= n)) {
    if ((nsel < 4n)) {
      return null;
    } else {
      return xaAirR3ulMatchClamp(mapKeys(gtM), gtM, ltM);
    }
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const ns1 = (al_equal(op, "l.select") ? al_wrap((nsel + 1n)) : nsel);
    const two = (
      al_bool((xaListLen(as) === 2n)) &&
      (al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) && al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")))
    );
    const x = (al_truthy(two) ? xaAirVOpArg1(nth(0n, as)) : null);
    const k = (al_truthy(two) ? xaAirVOpArg1(nth(1n, as)) : 0n);
    const okx = (
      al_truthy(two)
        ? ((!(al_equal(x, skipX))) ? ((!b0Dset.has(x)) ? xaAirS3FixnumP(k) : null) : null)
        : null
    );
    const gm1 = ((al_truthy(okx) && al_equal(op, "l.gt") && (k > 0n)) ? mapPut(gtM, x, k) : gtM);
    const lm1 = ((al_truthy(okx) && al_equal(op, "l.lt") && (k === 0n)) ? mapPut(ltM, x, true) : ltM);
    return xaAirR3ulFindClamp(iv, al_wrap((i + 1n)), n, gm1, lm1, ns1, b0Dset, skipX);
  }
}

// local
function xaAirR3ulMatchClamp(ks: unknown, gtM: unknown, ltM: unknown): unknown {
  if ((ks === null)) {
    return null;
  } else if (ltM.has(head(ks))) {
    return cons(head(ks), (gtM.get(head(ks)) ?? null));
  } else {
    return xaAirR3ulMatchClamp(tail(ks), gtM, ltM);
  }
}

// local
function xaAirR3ulAddDsts(ds: unknown, acc: unknown): unknown {
  if ((ds === null)) {
    return acc;
  } else {
    return xaAirR3ulAddDsts(tail(ds), mapPut(acc, xaAirVParamName(head(ds)), true));
  }
}

// local
function xaAirR3ulBlkDset(iv: readonly unknown[], i: bigint, n: bigint, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    return xaAirR3ulBlkDset(iv, al_wrap((i + 1n)), n, xaAirR3ulAddDsts(xaAirInstDsts(al_vec_ref(iv, i)), acc));
  }
}

// local
function xaAirR3ulGuardScan(blocks: readonly unknown[], b: bigint, nb: bigint, bi: unknown, pc: unknown, skipX: unknown, origJnm: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const blk = al_vec_ref(blocks, b);
    const at = xaAirBlkAttrs(blk);
    const iv = xaAirBlkInsts(blk);
    const ok0 = (
      al_bool((b > 0n)) &&
      (
        al_equal(al_str(xaAirBlkName(blk)), origJnm) &&
        (
          al_bool((xaAirBlkParams(blk) === null)) &&
          (
            al_equal((pc.get(b) ?? null), 1n) &&
            (
              al_bool((!(al_truthy(xaAirVHasAttrP(at, "handler"))))) &&
              (
                al_bool((!(al_truthy(xaAirVHasAttrP(at, "loop-header"))))) &&
                (al_bool((!(al_truthy(xaAirVHasAttrP(at, "cold"))))) && al_bool((al_len(iv) >= 8n)))
              )
            )
          )
        )
      )
    );
    const bd = (al_truthy(ok0) ? xaAirR3ulBlkDset(iv, 0n, al_len(iv), new Map()) : null);
    const cl = (
      al_truthy(ok0)
        ? xaAirR3ulFindClamp(iv, 0n, al_len(iv), new Map(), new Map(), 0n, bd, skipX)
        : null
    );
    const rset = ((!(cl === null)) ? xaAirR3ulReach([b], blocks, bi, b, new Map(), 18n) : null);
    if ((!(rset === null))) {
      return [b, head(cl), tail(cl), rset, mapKeys(rset)];
    } else {
      return xaAirR3ulGuardScan(blocks, al_wrap((b + 1n)), nb, bi, pc, skipX, origJnm);
    }
  }
}

// local
function xaAirR3ulPickVnm(pfx: unknown, vt: unknown, k: bigint): unknown {
  const c = (pfx + al_str(k));
  if (vt.has(c)) {
    return xaAirR3ulPickVnm(pfx, vt, al_wrap((k + 1n)));
  } else {
    return c;
  }
}

// local
function xaAirR3ulPickBnm(pfx: unknown, bi: unknown, k: bigint): unknown {
  const c = (pfx + al_str(k));
  if (bi.has(c)) {
    return xaAirR3ulPickBnm(pfx, bi, al_wrap((k + 1n)));
  } else {
    return c;
  }
}

/**
 * On the FALSE branch of `l.ule x K` (`K >= 0`), `x` is NOT in `[0, K]`, so `(l.gt x K)` is equivalent to `(l.ge x 0)`
 * and `(l.select (l.lt x 0) a (l.select (l.gt x K) b c))` becomes `(l.select (l.lt x 0) a b)` (`c` dead!).
 */
// local
function xaAirR3ulFoldOobIs(iv: readonly unknown[], i: bigint, n: bigint, x: unknown, k: bigint, ltV: unknown, gtV: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    const dnm = ((pairp(ds) && (tail(ds) === null)) ? xaAirVParamName(head(ds)) : null);
    const isGt = (
      al_bool((!(dnm === null))) &&
      (
        al_equal(op, "l.gt") &&
        (
          al_bool((xaListLen(as) === 2n)) &&
          (
            al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
            (
              al_equal(xaAirVOpArg1(nth(0n, as)), x) &&
              (al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) && al_equal(xaAirVOpArg1(nth(1n, as)), k))
            )
          )
        )
      )
    );
    const isLt = (
      al_bool((!(dnm === null))) &&
      (
        al_equal(op, "l.lt") &&
        (
          al_bool((xaListLen(as) === 2n)) &&
          (
            al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
            (
              al_equal(xaAirVOpArg1(nth(0n, as)), x) &&
              (al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) && al_equal(xaAirVOpArg1(nth(1n, as)), 0n))
            )
          )
        )
      )
    );
    const gt1 = (al_truthy(isGt) ? dnm : gtV);
    const lt1 = (al_truthy(isLt) ? dnm : ltV);
    const nins = (
      al_truthy(isGt)
        ? xaAirMkInst(
          ds,
          "l.ge",
          [[sym("var"), x], [sym("imm-i"), 0n]],
          xaAirInstFacts(ins),
          xaAirInstSrc(ins),
          xaAirInstAttrs(ins)
        )
        : ins
    );
    return xaAirR3ulFoldOobIs(iv, al_wrap((i + 1n)), n, x, k, lt1, gt1, cons(nins, acc));
  }
}

// local
function xaAirR3ulSimpOobSel(iv: readonly unknown[], i: bigint, n: bigint, ltV: unknown, gtV: unknown, ltSel: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    const dnm = ((pairp(ds) && (tail(ds) === null)) ? xaAirVParamName(head(ds)) : null);
    const isLs = (
      al_bool((!(ltV === null))) &&
      (
        al_bool((!(dnm === null))) &&
        (
          al_equal(op, "l.select") &&
          (
            al_bool((xaListLen(as) === 3n)) &&
            (al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) && al_equal(xaAirVOpArg1(nth(0n, as)), ltV))
          )
        )
      )
    );
    const ls1 = (al_truthy(isLs) ? mapPut(ltSel, dnm, nth(1n, as)) : ltSel);
    const isGs = (
      al_bool((!(gtV === null))) &&
      (
        al_equal(op, "l.select") &&
        (
          al_bool((xaListLen(as) === 3n)) &&
          (
            al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
            (
              al_equal(xaAirVOpArg1(nth(0n, as)), gtV) &&
              (al_eq(xaAirVOpTag(nth(2n, as)), sym("var")) && al_bool(ls1.has(xaAirVOpArg1(nth(2n, as)))))
            )
          )
        )
      )
    );
    const nins = (
      al_truthy(isGs)
        ? xaAirMkInst(
          ds,
          "l.select",
          [nth(0n, as), nth(1n, as), (ls1.get(xaAirVOpArg1(nth(2n, as))) ?? null)],
          xaAirInstFacts(ins),
          xaAirInstSrc(ins),
          xaAirInstAttrs(ins)
        )
        : ins
    );
    return xaAirR3ulSimpOobSel(iv, al_wrap((i + 1n)), n, ltV, gtV, ls1, cons(nins, acc));
  }
}

// local
function xaAirR3ulFindV(iv: readonly unknown[], i: bigint, n: bigint, opS: unknown, x: unknown, k: bigint): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    if ((pairp(ds) &&
      (tail(ds) === null) &&
      al_equal(op, opS) &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, as)), x) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), k))) {
      return xaAirVParamName(head(ds));
    } else {
      return xaAirR3ulFindV(iv, al_wrap((i + 1n)), n, opS, x, k);
    }
  }
}

// local
function xaAirR3ulOobBlk(blk: unknown, x: unknown, k: bigint): unknown {
  const iv = xaAirBlkInsts(blk);
  const n = al_len(iv);
  const ltV = xaAirR3ulFindV(iv, 0n, n, "l.lt", x, 0n);
  const gtV = xaAirR3ulFindV(iv, 0n, n, "l.gt", x, k);
  if (((ltV === null) || (gtV === null))) {
    return blk;
  } else {
    const iv1 = xaAirR3ulFoldOobIs(iv, 0n, n, x, k, null, null, null);
    const iv2 = xaAirR3ulSimpOobSel(iv1, 0n, al_len(iv1), ltV, gtV, new Map(), null);
    return xaAirMkBlk(
      xaAirBlkId(blk),
      xaAirBlkName(blk),
      xaAirBlkParams(blk),
      iv2,
      xaAirBlkTerm(blk),
      xaAirBlkAttrs(blk)
    );
  }
}

// local
function xaAirR3ulGuardFn(fn: unknown, skipX: unknown, skipK: bigint, origJnm: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const at = xaAirFnAttrs(fn);
  if (((!al_truthy(xaAirOptLoopEnabledP(fn))) ||
    al_truthy(xaAirVHasAttrP(at, "opt-size")) ||
    al_truthy(xaAirVHasAttrP(at, "wproof-body")) ||
    (nb < 4n) ||
    (nb > 64n) ||
    al_truthy(xaAirOptHasHandlerP(blocks, 0n, nb)))) {
    return fn;
  } else {
    const bi = xaAirFnBlkidx(fn);
    const vt = xaAirFnValtbl(fn);
    const pc = xaAirOptLDpPredCounts(blocks, 0n, nb, bi, new Map());
    const it = xaAirDbpInstTgtsBlks(blocks, 0n, nb, new Map());
    const hit = xaAirR3ulGuardScan(blocks, 0n, nb, bi, pc, skipX, origJnm);
    if ((hit === null)) {
      return fn;
    } else {
      const jbid = nth(0n, hit);
      const x = nth(1n, hit);
      const k = nth(2n, hit);
      const rset = nth(3n, hit);
      const rbids = nth(4n, hit);
      const db = xaAirR2eqDset(rbids, blocks, new Map(), new Map());
      if (((!(al_truthy(xaAirR2eqNoTgtsP(mapKeys(tail(db)), it)))) ||
        (!(al_truthy(xaAirR2uNoEsc(blocks, 0n, nb, rset, head(db))))) ||
        (!(al_truthy(xaAirR2uFactsCleanP(fn, blocks, mapPut(head(db), x, true))))))) {
        return fn;
      } else {
        const sfx = xaAirR2PickSfx("_ug", mapKeys(head(db)), mapKeys(tail(db)), vt, bi, 1n);
        const cnm = xaAirR3ulPickVnm("_ugc", vt, 1n);
        const onm = xaAirR3ulPickBnm((al_str(xaAirBlkName(al_vec_ref(blocks, jbid))) + "_uo"), bi, 1n);
        const vren = xaAirR2uBuildVren(mapKeys(head(db)), sfx, new Map());
        const jblk0 = xaAirR3ulOobBlk(al_vec_ref(blocks, jbid), skipX, skipK);
        const blks0 = xaAirR2ApplyEdits(blocks, 0n, nb, mapPut(new Map(), jbid, jblk0), null);
        const clones = xaAirR3ulClone(rbids, blks0, vren, tail(db), sfx, x, k, null);
        const jnm = al_str(xaAirBlkName(jblk0));
        const inNm = (jnm + sfx);
        const gblk = xaAirMkBlk(
          jbid,
          jnm,
          null,
          xaAirListToVec([xaAirMkInst([[cnm, "b1"]], "l.ule", [[sym("var"), x], [sym("imm-i"), k]], null, null, null)]),
          xaAirMkTerm(
            "br",
            [[sym("var"), cnm], [sym("blk-ref"), inNm, null], [sym("blk-ref"), onm, null]],
            null,
            null
          ),
          xaAirBlkAttrs(jblk0)
        );
        const oblk = xaAirMkBlk(
          -1n,
          onm,
          null,
          xaAirBlkInsts(jblk0),
          xaAirBlkTerm(jblk0),
          cons("cold", xaAirBlkAttrs(jblk0))
        );
        const blks1 = xaAirR2ApplyEdits(blks0, 0n, nb, mapPut(new Map(), jbid, gblk), null);
        return xaAirOptLFnCore(xaAirOptRebuildFn(fn, xaAirOptLAppendBlks(blks1, 0n, nb, cons(oblk, clones), null)));
      }
    }
  }
}

// local
function xaAirR3ulMapOob(blks: unknown, jcnm: unknown, x: unknown, k: bigint, acc: unknown): unknown {
  if ((blks === null)) {
    return reverse(acc);
  } else {
    const b = head(blks);
    return xaAirR3ulMapOob(tail(blks), jcnm, x, k, cons((al_equal(al_str(xaAirBlkName(b)), jcnm) ? xaAirR3ulOobBlk(b, x, k) : b), acc));
  }
}

export function xaAirOptR3SplitDomUleFn(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const at = xaAirFnAttrs(fn);
  if (((!al_truthy(xaAirOptLoopEnabledP(fn))) ||
    al_truthy(xaAirVHasAttrP(at, "opt-size")) ||
    al_truthy(xaAirVHasAttrP(at, "wproof-body")) ||
    (nb < 5n) ||
    (nb > 48n) ||
    al_truthy(xaAirOptHasHandlerP(blocks, 0n, nb)))) {
    return fn;
  } else {
    const bi = xaAirFnBlkidx(fn);
    const vt = xaAirFnValtbl(fn);
    const pc = xaAirOptLDpPredCounts(blocks, 0n, nb, bi, new Map());
    const defM = nth(0n, xaAirR1ScanBlks(blocks, 0n, nb, new Map(), new Map(), new Map(), new Map()));
    const it = xaAirDbpInstTgtsBlks(blocks, 0n, nb, new Map());
    const hit = xaAirR3ulScan(blocks, 0n, nb, bi, pc, defM);
    if ((hit === null)) {
      return fn;
    } else {
      const abid = nth(0n, hit);
      const jbid = nth(1n, hit);
      const x = nth(2n, hit);
      const k = nth(3n, hit);
      const rset = nth(4n, hit);
      const rbids = nth(5n, hit);
      const db = xaAirR2eqDset(rbids, blocks, new Map(), new Map());
      if (((!(al_truthy(xaAirR2eqNoTgtsP(mapKeys(tail(db)), it)))) ||
        (!(al_truthy(xaAirR2uNoEsc(blocks, 0n, nb, rset, head(db))))) ||
        (!(al_truthy(xaAirR2uFactsCleanP(fn, blocks, mapPut(head(db), x, true))))))) {
        return fn;
      } else {
        const sfx = xaAirR2PickSfx("_ul", mapKeys(head(db)), mapKeys(tail(db)), vt, bi, 1n);
        const vren = xaAirR2uBuildVren(mapKeys(head(db)), sfx, new Map());
        const ablk = al_vec_ref(blocks, abid);
        const atm = xaAirBlkTerm(ablk);
        const atas = xaAirTermArgs(atm);
        const aci = (
          al_eq(xaAirVOpTag(nth(0n, atas)), sym("var"))
            ? (defM.get(xaAirVOpArg1(nth(0n, atas))) ?? null)
            : null
        );
        const acas = (((!(aci === null)) && al_equal(al_str(xaAirInstOp(aci)), "l.ule")) ? xaAirInstArgs(aci) : null);
        const hasY = (
          (xaListLen(acas) === 2n)
            ? (
              al_eq(xaAirVOpTag(nth(0n, acas)), sym("var"))
                ? (
                  al_eq(xaAirVOpTag(nth(1n, acas)), sym("imm-i"))
                    ? (
                      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, acas))))
                        ? al_bool((xaAirVOpArg1(nth(1n, acas)) >= 0n))
                        : null
                    )
                    : null
                )
                : null
            )
            : null
        );
        const clones0 = xaAirR3ulClone(rbids, blocks, vren, tail(db), sfx, x, k, null);
        const jcnm = (al_str(xaAirBlkName(al_vec_ref(blocks, jbid))) + sfx);
        const clones = (
          al_truthy(hasY)
            ? xaAirR3ulMapOob(clones0, jcnm, xaAirVOpArg1(nth(0n, acas)), xaAirVOpArg1(nth(1n, acas)), null)
            : clones0
        );
        const jref = nth(2n, atas);
        const nablk = xaAirMkBlk(
          abid,
          xaAirBlkName(ablk),
          xaAirBlkParams(ablk),
          xaAirBlkInsts(ablk),
          xaAirMkTerm(
            "br",
            [nth(0n, atas), nth(1n, atas), [sym("blk-ref"), (al_str(xaAirVOpArg1(jref)) + sfx), nth(2n, jref)]],
            xaAirTermSrc(atm),
            null
          ),
          xaAirBlkAttrs(ablk)
        );
        const blks1 = xaAirR2ApplyEdits(blocks, 0n, nb, mapPut(new Map(), abid, nablk), null);
        return xaAirR3ulGuardFn(xaAirOptLFnCore(xaAirOptRebuildFn(fn, xaAirOptLAppendBlks(blks1, 0n, nb, clones, null))), x, k, al_str(xaAirBlkName(al_vec_ref(blocks, jbid))));
      }
    }
  }
}

/** Collect block params that only ever receive `p0nm` (directly or across loop-header phis). */
// local
function xaAirR3lpRecArgs(ps: unknown, as: unknown, pm: unknown): unknown {
  if (((ps === null) || (as === null))) {
    return pm;
  } else {
    const pn = xaAirVParamName(head(ps));
    const a = head(as);
    const v = (al_eq(xaAirVOpTag(a), sym("var")) ? xaAirVOpArg1(a) : null);
    const cur = (pm.get(pn) ?? null);
    return xaAirR3lpRecArgs(tail(ps), tail(as), mapPut(pm, pn, ((v === null) ? sym("bad") : (al_eq(cur, sym("bad")) ? sym("bad") : cons(v, cur)))));
  }
}

/** Scan terminator block-ref arguments for non-entry, non-handler, non-inst-target blocks into `pm`. */
// local
function xaAirR3lpScanTargs(tas: unknown, bi: unknown, blks: unknown, it: unknown, pm: unknown): unknown {
  if ((tas === null)) {
    return pm;
  } else {
    const op = head(tas);
    const tg = xaAirVOpTag(op);
    if (al_eq(tg, sym("blk-ref"))) {
      const bnm = al_str(xaAirVOpArg1(op));
      const bid = (bi.get(bnm) ?? null);
      const blk = (((!(bid === null)) && (bid > 0n) && (!it.has(bnm))) ? al_vec_ref(blks, bid) : null);
      const ok = (
        al_bool((!(blk === null))) &&
        al_bool((!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")))))
      );
      return xaAirR3lpScanTargs(tail(tas), bi, blks, it, (al_truthy(ok) ? xaAirR3lpRecArgs(xaAirBlkParams(blk), nth(2n, op), pm) : pm));
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirR3lpScanTargs(cons(nth(2n, op), tail(tas)), bi, blks, it, pm);
    } else {
      return xaAirR3lpScanTargs(tail(tas), bi, blks, it, pm);
    }
  }
}

/** Accumulate incoming terminator arguments per non-entry block param using precomputed `it` inst-target set. */
// local
function xaAirR3lpScanBlksIt(blks: readonly unknown[], b: bigint, nb: bigint, bi: unknown, it: unknown, pm: unknown): unknown {
  if ((b >= nb)) {
    return pm;
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blks, b));
    return xaAirR3lpScanBlksIt(blks, al_wrap((b + 1n)), nb, bi, it, ((tm === null) ? pm : xaAirR3lpScanTargs(xaAirTermArgs(tm), bi, blks, it, pm)));
  }
}

/** Collect incoming terminator args for non-entry, non-handler, non-inst-target block params across `blks`. */
// local
function xaAirR3lpScanBlks(blks: readonly unknown[], b: bigint, nb: bigint, bi: unknown, pm: unknown): unknown {
  return xaAirR3lpScanBlksIt(blks, b, nb, bi, xaAirDbpInstTgtsBlks(blks, 0n, nb, new Map()), pm);
}

// local
function xaAirR3lpInEqP(vs: unknown, eqm: unknown, pn: unknown): unknown {
  if ((vs === null)) {
    return true;
  } else if ((al_equal(head(vs), pn) || eqm.has(head(vs)))) {
    return xaAirR3lpInEqP(tail(vs), eqm, pn);
  } else {
    return null;
  }
}

// local
function xaAirR3lpEqStep(ks: unknown, pm: unknown, eqm: unknown, chg: unknown): unknown {
  if ((ks === null)) {
    return cons(eqm, chg);
  } else {
    const k = head(ks);
    const vs = (pm.get(k) ?? null);
    if ((eqm.has(k) ||
      al_eq(vs, sym("bad")) ||
      (vs === null) ||
      (!(al_truthy(xaAirR3lpInEqP(vs, eqm, k)))))) {
      return xaAirR3lpEqStep(tail(ks), pm, eqm, chg);
    } else {
      return xaAirR3lpEqStep(tail(ks), pm, mapPut(eqm, k, true), true);
    }
  }
}

/** Injective length-prefixed pair key `(base, idx)`: collision-free for all SSA identifier strings. */
// local
function xaAirR3lpPairKey(a: unknown, b: unknown): unknown {
  return (al_str(al_len(a)) + ":" + a + ":" + b);
}

/**
 * Resolve the canonical vector base whose length is represented by `len-op`:
 * `(l.load (type i64) base (i 3))` where `base` has `(kind *-vec)` -> `base`; or nil.
 */
// local
function xaAirR3lpLenBase(lenOp: unknown, defM: unknown, vt: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(lenOp), sym("var"))))) {
    return null;
  } else {
    const ins = (defM.get(xaAirVOpArg1(lenOp)) ?? null);
    if ((ins === null)) {
      return null;
    } else {
      const iop = al_str(xaAirInstOp(ins));
      const as = xaAirInstArgs(ins);
      if ((al_equal(iop, "l.load") &&
        (xaListLen(as) === 3n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
        al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i64") &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
        al_truthy(xaAirDpVecKindP(xaAirVValFacts(xaAirVOpArg1(nth(1n, as)), vt))) &&
        al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i")) &&
        al_equal(xaAirVOpArg1(nth(2n, as)), 3n))) {
        return xaAirVOpArg1(nth(1n, as));
      } else {
        return null;
      }
    }
  }
}

/** True when `base` has `(len-is L)` (`L > 0`) and constant `k` satisfies `0 <= k < L`. */
// local
function xaAirR3lpConstInBaseP(base: unknown, k: bigint, vt: unknown): unknown {
  const lf = xaAirR3lpLenFact(xaAirVValFacts(base, vt));
  return (
    pairp(lf)
      ? (
        pairp(tail(lf))
          ? (
            al_truthy(xaAirS3FixnumP(head(tail(lf))))
              ? (al_bool((k >= 0n)) && al_bool((k < head(tail(lf)))))
              : null
          )
          : null
      )
      : null
  );
}

/** True when `(base, idx-op)` is proven strictly in-bounds of `base`'s own element payload `[0, len(base))`! */
// local
function xaAirR3lpIdxSafeP(base: unknown, idxOp: unknown, vt: unknown, nnM: unknown): unknown {
  const tg = xaAirVOpTag(idxOp);
  if (al_eq(tg, sym("imm-i"))) {
    const k = xaAirVOpArg1(idxOp);
    return (al_truthy(xaAirS3FixnumP(k)) ? xaAirR3lpConstInBaseP(base, k, vt) : null);
  } else if (al_eq(tg, sym("var"))) {
    const v = xaAirVOpArg1(idxOp);
    const rg = xaAirOptBwRangeFact(xaAirVValFacts(v, vt));
    const lf = xaAirR3lpLenFact(xaAirVValFacts(base, vt));
    return (
      nnM.has(xaAirR3lpPairKey(base, ("v:" + v)))
        ? true
        : (
          (!(rg === null))
            ? (
              pairp(lf)
                ? (
                  pairp(tail(lf))
                    ? (
                      al_truthy(xaAirS3FixnumP(head(rg)))
                        ? (
                          al_truthy(xaAirS3FixnumP(tail(rg)))
                            ? (
                              al_truthy(xaAirS3FixnumP(head(tail(lf))))
                                ? (al_bool((head(rg) >= 0n)) && al_bool((tail(rg) < head(tail(lf)))))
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
  } else {
    return null;
  }
}

// local
function xaAirR3lpKindIsP(fs: unknown, k: unknown): unknown {
  if ((fs === null)) {
    return null;
  } else if ((pairp(head(fs)) &&
    al_equal(al_str(head(head(fs))), "kind") &&
    pairp(tail(head(fs))) &&
    al_equal(al_str(head(tail(head(fs)))), k))) {
    return true;
  } else {
    return xaAirR3lpKindIsP(tail(fs), k);
  }
}

// local
function xaAirR3lpElemSz(fs: unknown, tyS: unknown): bigint {
  if ((al_equal(tyS, "i32") && al_truthy(xaAirR3lpKindIsP(fs, "i32-vec")))) {
    return 4n;
  } else if ((al_equal(tyS, "i64") && al_truthy(xaAirR3lpKindIsP(fs, "i64-vec")))) {
    return 8n;
  } else if ((al_equal(tyS, "f64") && al_truthy(xaAirR3lpKindIsP(fs, "f64-vec")))) {
    return 8n;
  } else if ((al_equal(tyS, "i8") && al_truthy(xaAirR3lpKindIsP(fs, "u8-vec")))) {
    return 1n;
  } else if ((al_equal(tyS, "val") && al_truthy(xaAirR3lpKindIsP(fs, "vec")))) {
    return 8n;
  } else {
    return -1n;
  }
}

/**
 * Optional inductive `l1` map (`var -> (len-is L)`) proven solely via entry facts + header-safe `lp-m` ret0 calls + phis.
 * By strong induction on execution step `t`, verifying every store in `fn` lies strictly in `[11, 11+L*esz)` under `l1`
 * proves zero headers are ever mutated, establishing `len(v) == L` for all `v in l1` at every step `t`!
 */
// local
function xaAirR3lpHdrSafeOpP(op: unknown, as: unknown, vt: unknown, nnM: unknown, l1: unknown, m8: unknown): unknown {
  if ((al_truthy(xaAirR3dsPureOpP(op)) ||
    al_equal(op, "l.fadd") ||
    al_equal(op, "l.fsub") ||
    al_equal(op, "l.fmul") ||
    al_equal(op, "l.fdiv") ||
    al_equal(op, "l.fsqrt") ||
    al_equal(op, "l.ffloor") ||
    al_equal(op, "l.fceil") ||
    al_equal(op, "l.ftrunc") ||
    al_equal(op, "l.bitcast") ||
    al_equal(op, "l.tag") ||
    al_equal(op, "l.sdiv") ||
    al_equal(op, "l.srem") ||
    al_equal(op, "l.udiv") ||
    al_equal(op, "l.urem") ||
    al_equal(op, "l.umulh") ||
    al_equal(op, "l.shr") ||
    al_equal(op, "l.lshr") ||
    al_equal(op, "l.fneg") ||
    al_equal(op, "l.fabs") ||
    al_equal(op, "l.i2f") ||
    al_equal(op, "l.f2i") ||
    al_equal(op, "l.feq") ||
    al_equal(op, "l.flt") ||
    al_equal(op, "l.fle") ||
    al_equal(op, "l.fgt") ||
    al_equal(op, "l.fge") ||
    al_equal(op, "v.load") ||
    al_equal(op, "v.add") ||
    al_equal(op, "v.sub") ||
    al_equal(op, "v.mul") ||
    al_equal(op, "v.div") ||
    al_equal(op, "v.sqrt") ||
    al_equal(op, "v.broadcast") ||
    al_equal(op, "v.pack") ||
    al_equal(op, "v.packh") ||
    al_equal(op, "v.extract"))) {
    return true;
  } else if ((al_equal(op, "l.store") &&
    (xaListLen(as) >= 3n) &&
    al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
    al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i")) &&
    al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(2n, as)))))) {
    const base = xaAirVOpArg1(nth(1n, as));
    const fs = xaAirVValFacts(base, vt);
    const esz = xaAirR3lpElemSz(fs, al_str(xaAirVOpArg1(nth(0n, as))));
    const d = xaAirVOpArg1(nth(2n, as));
    return (
      (esz > 0n)
        ? (
          (d >= 11n)
            ? (
              (al_wrap((d - 11n)) === al_wrap((al_div(al_wrap((d - 11n)), esz) * esz)))
                ? (() => {
                  const k = al_div(al_wrap((d - 11n)), esz);
                  return al_or(
                    xaAirR3lpConstInBaseP(base, k, vt),
                    () => al_or(
                      xaAirR6R3lpL1InBaseP(base, k, l1),
                      () => (
                        nnM.has(xaAirR3lpPairKey(base, ("i:" + al_str(k))))
                          ? true
                          : (() => {
                            const ml = (nnM.get(("ml:" + base)) ?? null);
                            return (al_bool((!(ml === null))) && al_bool((k < ml)));
                          })()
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
  } else if ((al_equal(op, "l.storex") &&
    (xaListLen(as) >= 5n) &&
    al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
    al_eq(xaAirVOpTag(nth(3n, as)), sym("imm-i")) &&
    al_eq(xaAirVOpTag(nth(4n, as)), sym("imm-i")) &&
    al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(4n, as)))))) {
    const base = xaAirVOpArg1(nth(1n, as));
    const fs = xaAirVValFacts(base, vt);
    const esz = xaAirR3lpElemSz(fs, al_str(xaAirVOpArg1(nth(0n, as))));
    const disp = xaAirVOpArg1(nth(4n, as));
    return (
      (esz > 0n)
        ? (
          al_equal(xaAirVOpArg1(nth(3n, as)), esz)
            ? (
              (disp >= 11n)
                ? (
                  (al_wrap((disp - 11n)) === al_wrap((al_div(al_wrap((disp - 11n)), esz) * esz)))
                    ? (() => {
                      const c = al_div(al_wrap((disp - 11n)), esz);
                      if ((c === 0n)) {
                        return xaAirR3lpIdxSafeP(base, nth(2n, as), vt, nnM);
                      } else {
                        return xaAirR6R3lpStorexOffOk(base, nth(2n, as), c, fs, nnM, l1, m8);
                      }
                    })()
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
  } else {
    return null;
  }
}

// local
function xaAirR3lpInstsLenSafeP(iv: readonly unknown[], i: bigint, n: bigint, lpM: unknown, vt: unknown, nnM: unknown, l1: unknown, m8: unknown): unknown {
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
        return xaAirR3lpInstsLenSafeP(iv, al_wrap((i + 1n)), n, lpM, vt, nnM, l1, m8);
      } else {
        return null;
      }
    } else if ((al_equal(op, "call.rt") &&
      pairp(as) &&
      al_eq(xaAirVOpTag(head(as)), sym("imm-sym")) &&
      al_truthy(xaBeX64NoreturnRtP(al_str(xaAirVOpArg1(head(as))))))) {
      return xaAirR3lpInstsLenSafeP(iv, al_wrap((i + 1n)), n, lpM, vt, nnM, l1, m8);
    } else if (al_truthy(xaAirR3lpHdrSafeOpP(op, as, vt, nnM, l1, m8))) {
      return xaAirR3lpInstsLenSafeP(iv, al_wrap((i + 1n)), n, lpM, vt, nnM, l1, m8);
    } else {
      return null;
    }
  }
}

/** Extract list of `(base . idx-key)` facts from `(l.ult idx len_base)`: */
// local
function xaAirR3lpBrUltPair(cOp: unknown, defM: unknown, vt: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(cOp), sym("var"))))) {
    return null;
  } else {
    const ci = (defM.get(xaAirVOpArg1(cOp)) ?? null);
    const cas = (((!(ci === null)) && al_equal(al_str(xaAirInstOp(ci)), "l.ult")) ? xaAirInstArgs(ci) : null);
    const base = ((xaListLen(cas) === 2n) ? xaAirR3lpLenBase(nth(1n, cas), defM, vt) : null);
    if ((base === null)) {
      return null;
    } else {
      const a0 = nth(0n, cas);
      if (al_eq(xaAirVOpTag(a0), sym("var"))) {
        return cons(base, ("v:" + xaAirVOpArg1(a0)));
      } else if ((al_eq(xaAirVOpTag(a0), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(a0))) &&
        (xaAirVOpArg1(a0) >= 0n))) {
        return cons(base, ("i:" + al_str(xaAirVOpArg1(a0))));
      } else {
        return null;
      }
    }
  }
}

/** `xa-air-r3lp-nn-edge` and `xa-air-r3lp-nn-add-ps` live in `src/xa_air_opt_r5.aln` (keeps `r3.aln` <= 3,000 LOC). */
// local
function xaAirR3lpHdrDfs(wl: unknown, blks: readonly unknown[], nb: bigint, kids: unknown, idom: unknown, pc: unknown, defM: unknown, lpM: unknown, vt: unknown, l1: unknown, m8: unknown): unknown {
  if ((wl === null)) {
    return true;
  } else {
    const e = head(wl);
    const b = head(e);
    const nn0 = tail(e);
    const blk = al_vec_ref(blks, b);
    const nn1 = (
      (b > 0n)
        ? xaAirR3lpNnAddPs(
          xaAirBlkParams(blk),
          0n,
          blks,
          nb,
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
    if ((!(al_truthy(xaAirR3lpInstsLenSafeP(iv, 0n, al_len(iv), lpM, vt, nn1, l1, m8))))) {
      return null;
    } else {
      return xaAirR3lpHdrDfs(xaAirR3lpHdrPush((kids.get(b) ?? null), b, blks, pc, defM, vt, nn1, l1, tail(wl)), blks, nb, kids, idom, pc, defM, lpM, vt, l1, m8);
    }
  }
}

// local
function xaAirR3lpHdrPush(ks: unknown, p: bigint, blks: readonly unknown[], pc: unknown, defM: unknown, vt: unknown, nnM: unknown, l1: unknown, wl: unknown): unknown {
  if ((ks === null)) {
    return wl;
  } else {
    const k = head(ks);
    const nn1 = xaAirR3lpNnEdge(p, k, blks, pc, defM, vt, nnM, l1);
    return xaAirR3lpHdrPush(tail(ks), p, blks, pc, defM, vt, nnM, l1, cons(cons(k, nn1), wl));
  }
}

export function xaAirR3lpFnHdrSafePEx(fn: unknown, blks: readonly unknown[], nb: bigint, lpM: unknown, l1: unknown): unknown {
  const bi = xaAirFnBlkidx(fn);
  const vt = xaAirFnValtbl(fn);
  const pri = xaAirOptBlksPri(blks, bi);
  const rpo = nth(1n, pri);
  const idom = nth(2n, pri);
  if ((!(xaListLen(rpo) === nb))) {
    return null;
  } else {
    const pc = xaAirOptLDpPredCounts(blks, 0n, nb, bi, new Map());
    const kids = xaAirR3icBuildKids(1n, nb, idom, new Map());
    const defM = nth(0n, xaAirR1ScanBlks(blks, 0n, nb, new Map(), new Map(), new Map(), new Map()));
    const m8M = xaAirR6R3lpCollectM8(blks, nb, defM, vt);
    return xaAirR3lpHdrDfs([cons(0n, new Map())], blks, nb, kids, idom, pc, defM, lpM, vt, l1, m8M);
  }
}

// local
function xaAirR3lpFnHdrSafeP(fn: unknown, blks: readonly unknown[], nb: bigint, lpM: unknown): unknown {
  return xaAirR3lpFnHdrSafePEx(fn, blks, nb, lpM, null);
}

/** Seed `eqm` with `p0nm` + dsts of direct calls to `lp-m` functions whose arg 0 is in `eqm`, plus phis of `eqm`. */
// local
function xaAirR3lpEqCalls(blks: readonly unknown[], b: bigint, nb: bigint, lpM: unknown, eqm: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return cons(eqm, chg);
  } else {
    const r = xaAirR3lpEqCis(xaAirBlkInsts(al_vec_ref(blks, b)), 0n, al_len(xaAirBlkInsts(al_vec_ref(blks, b))), lpM, eqm, chg);
    return xaAirR3lpEqCalls(blks, al_wrap((b + 1n)), nb, lpM, head(r), tail(r));
  }
}

// local
function xaAirR3lpEqCis(iv: readonly unknown[], i: bigint, n: bigint, lpM: unknown, eqm: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return cons(eqm, chg);
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    const dnm = (
      ((al_equal(op, "call") || al_equal(op, "call.u")) &&
        pairp(ds) &&
        (tail(ds) === null) &&
        (xaListLen(as) >= 2n) &&
        al_eq(xaAirVOpTag(head(as)), sym("imm-sym")) &&
        lpM.has(al_str(xaAirVOpArg1(head(as)))) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
        eqm.has(xaAirVOpArg1(nth(1n, as))))
        ? xaAirVParamName(head(ds))
        : null
    );
    if (((dnm === null) || eqm.has(dnm))) {
      return xaAirR3lpEqCis(iv, al_wrap((i + 1n)), n, lpM, eqm, chg);
    } else {
      return xaAirR3lpEqCis(iv, al_wrap((i + 1n)), n, lpM, mapPut(eqm, dnm, true), true);
    }
  }
}

// local
function xaAirR3lpEqFix(blks: unknown, nb: bigint, lpM: unknown, ks: unknown, pm: unknown, eqm: unknown, rem: bigint): unknown {
  if ((rem <= 0n)) {
    return eqm;
  } else {
    const r1 = xaAirR3lpEqCalls(blks, 0n, nb, lpM, eqm, null);
    const r2 = xaAirR3lpEqStep(ks, pm, head(r1), tail(r1));
    if (al_truthy(tail(r2))) {
      return xaAirR3lpEqFix(blks, nb, lpM, ks, pm, head(r2), al_wrap((rem - 1n)));
    } else {
      return head(r2);
    }
  }
}

/** True when every `ret` returns a value in `eqm` and every `tailcall` targets `self-nm` or a callee in `lp-m` with arg 0 in `eqm`. */
// local
function xaAirR3lpBlksRet0P(blocks: readonly unknown[], b: bigint, nb: bigint, selfNm: unknown, lpM: unknown, eqm: unknown): unknown {
  if ((b >= nb)) {
    return true;
  } else {
    const blk = al_vec_ref(blocks, b);
    const tm = xaAirBlkTerm(blk);
    const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
    if (al_equal(top, "ret")) {
      const as = xaAirTermArgs(tm);
      if ((pairp(as) &&
        (tail(as) === null) &&
        al_eq(xaAirVOpTag(head(as)), sym("var")) &&
        eqm.has(xaAirVOpArg1(head(as))))) {
        return xaAirR3lpBlksRet0P(blocks, al_wrap((b + 1n)), nb, selfNm, lpM, eqm);
      } else {
        return null;
      }
    } else if ((al_equal(top, "tailcall") || al_equal(top, "tailcall.u"))) {
      const as = xaAirTermArgs(tm);
      if (((xaListLen(as) >= 2n) &&
        al_eq(xaAirVOpTag(head(as)), sym("imm-sym")) &&
        al_truthy((() => {
          const cnm = al_str(xaAirVOpArg1(head(as)));
          return (al_equal(cnm, selfNm) || al_bool(lpM.has(cnm)));
        })()) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
        eqm.has(xaAirVOpArg1(nth(1n, as))))) {
        return xaAirR3lpBlksRet0P(blocks, al_wrap((b + 1n)), nb, selfNm, lpM, eqm);
      } else {
        return null;
      }
    } else if ((al_equal(top, "tailcall.ind") || al_equal(top, "tailcall.rt"))) {
      return null;
    } else {
      return xaAirR3lpBlksRet0P(blocks, al_wrap((b + 1n)), nb, selfNm, lpM, eqm);
    }
  }
}

// local
function xaAirR3lpCollectStep(fns: unknown, ptwM: unknown, badM: unknown, lpM: unknown, chg: unknown): unknown {
  if ((fns === null)) {
    return cons(lpM, chg);
  } else {
    const fn = head(fns);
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
                ? ((!(p0nm === null)) ? xaAirR3lpFnHdrSafeP(fn, blks, nb, lpM) : null)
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
    const ok = (
      al_truthy(ok0)
        ? (al_truthy(b0Ok) ? xaAirR3lpBlksRet0P(blks, 0n, nb, nm, lpM, eqm) : null)
        : null
    );
    return xaAirR3lpCollectStep(tail(fns), ptwM, badM, (al_truthy(ok) ? mapPut(lpM, nm, true) : lpM), (al_truthy(chg) ? chg : ok));
  }
}

// local
function xaAirR3lpCollect(fns: unknown, ptwM: unknown, badM: unknown, lpM: unknown, rem: bigint): unknown {
  if ((rem <= 0n)) {
    return lpM;
  } else {
    const r = xaAirR3lpCollectStep(fns, ptwM, badM, lpM, null);
    if (al_truthy(tail(r))) {
      return xaAirR3lpCollect(fns, ptwM, badM, head(r), al_wrap((rem - 1n)));
    } else {
      return head(r);
    }
  }
}

// local
function xaAirR3lpLenFact(fs: unknown): unknown {
  if ((fs === null)) {
    return null;
  } else if ((pairp(head(fs)) && al_equal(al_str(head(head(fs))), "len-is"))) {
    return head(fs);
  } else {
    return xaAirR3lpLenFact(tail(fs));
  }
}

// local
function xaAirR3lpAddFacts(vs: unknown, fs: unknown): unknown {
  if ((vs === null)) {
    return fs;
  } else {
    const v = head(vs);
    const vfs = xaAirVParamFacts(v);
    const lf = (al_truthy(xaAirDpVecKindP(vfs)) ? xaAirR3lpLenFact(vfs) : null);
    return xaAirR3lpAddFacts(tail(vs), ((lf === null) ? fs : mapPut(fs, xaAirVParamName(v), lf)));
  }
}

// local
function xaAirR3lpInitBlks(blks: readonly unknown[], b: bigint, nb: bigint, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    const blk = al_vec_ref(blks, b);
    const a1 = xaAirR3lpAddFacts(xaAirBlkParams(blk), acc);
    return xaAirR3lpInitBlks(blks, al_wrap((b + 1n)), nb, xaAirR3lpInitIs(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), a1));
  }
}

// local
function xaAirR3lpInitIs(iv: readonly unknown[], i: bigint, n: bigint, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const ins = al_vec_ref(iv, i);
    const ds = xaAirInstDsts(ins);
    const ifs = xaAirInstFacts(ins);
    const lf = (al_truthy(xaAirDpVecKindP(ifs)) ? xaAirR3lpLenFact(ifs) : null);
    return xaAirR3lpInitIs(iv, al_wrap((i + 1n)), n, (
      (pairp(ds) && (tail(ds) === null) && (!(lf === null)))
        ? mapPut(acc, xaAirVParamName(head(ds)), lf)
        : acc
    ));
  }
}

// local
function xaAirR3lpEdgeLen(vs: unknown, lmap: unknown, pn: unknown, cur: unknown): unknown {
  if ((vs === null)) {
    return cur;
  } else if (al_equal(head(vs), pn)) {
    return xaAirR3lpEdgeLen(tail(vs), lmap, pn, cur);
  } else {
    const lf = (lmap.get(head(vs)) ?? null);
    if ((lf === null)) {
      return null;
    } else if ((cur === null)) {
      return xaAirR3lpEdgeLen(tail(vs), lmap, pn, lf);
    } else if (al_equal(cur, lf)) {
      return xaAirR3lpEdgeLen(tail(vs), lmap, pn, cur);
    } else {
      return null;
    }
  }
}

// local
function xaAirR3lpPropCalls(blks: readonly unknown[], b: bigint, nb: bigint, lpM: unknown, lmap: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return cons(lmap, chg);
  } else {
    const r = xaAirR3lpPropCis(xaAirBlkInsts(al_vec_ref(blks, b)), 0n, al_len(xaAirBlkInsts(al_vec_ref(blks, b))), lpM, lmap, chg);
    return xaAirR3lpPropCalls(blks, al_wrap((b + 1n)), nb, lpM, head(r), tail(r));
  }
}

// local
function xaAirR3lpPropCis(iv: readonly unknown[], i: bigint, n: bigint, lpM: unknown, lmap: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return cons(lmap, chg);
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    const dnm = (
      ((al_equal(op, "call") || al_equal(op, "call.u")) &&
        pairp(ds) &&
        (tail(ds) === null) &&
        (xaListLen(as) >= 2n) &&
        al_eq(xaAirVOpTag(head(as)), sym("imm-sym")) &&
        lpM.has(al_str(xaAirVOpArg1(head(as)))) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("var")))
        ? xaAirVParamName(head(ds))
        : null
    );
    const lf = (((!(dnm === null)) && (!lmap.has(dnm))) ? (lmap.get(xaAirVOpArg1(nth(1n, as))) ?? null) : null);
    if ((lf === null)) {
      return xaAirR3lpPropCis(iv, al_wrap((i + 1n)), n, lpM, lmap, chg);
    } else {
      return xaAirR3lpPropCis(iv, al_wrap((i + 1n)), n, lpM, mapPut(lmap, dnm, lf), true);
    }
  }
}

// local
function xaAirR3lpPropPs(ks: unknown, pm: unknown, lmap: unknown, chg: unknown): unknown {
  if ((ks === null)) {
    return cons(lmap, chg);
  } else {
    const k = head(ks);
    const vs = (pm.get(k) ?? null);
    if ((lmap.has(k) || al_eq(vs, sym("bad")) || (vs === null))) {
      return xaAirR3lpPropPs(tail(ks), pm, lmap, chg);
    } else {
      const lf = xaAirR3lpEdgeLen(vs, lmap, k, null);
      if ((lf === null)) {
        return xaAirR3lpPropPs(tail(ks), pm, lmap, chg);
      } else {
        return xaAirR3lpPropPs(tail(ks), pm, mapPut(lmap, k, lf), true);
      }
    }
  }
}

/** Mark every parameter in `ps` as `'bad` in `pm` so intraprocedural CFG-edge propagation never stamps them. */
// local
function xaAirR3lpMarkPsBad(ps: unknown, pm: unknown): unknown {
  if ((ps === null)) {
    return pm;
  } else {
    return xaAirR3lpMarkPsBad(tail(ps), mapPut(pm, xaAirVParamName(head(ps)), sym("bad")));
  }
}

/** Exclude block-0 entry parameters (which receive caller arguments) and `handler` parameters from phi fact inference. */
// local
function xaAirR3lpMaskUnsafePm(blks: readonly unknown[], b: bigint, nb: bigint, pm: unknown): unknown {
  if ((b >= nb)) {
    return pm;
  } else {
    const blk = al_vec_ref(blks, b);
    const pm1 = (
      ((b === 0n) || al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")))
        ? xaAirR3lpMarkPsBad(xaAirBlkParams(blk), pm)
        : pm
    );
    return xaAirR3lpMaskUnsafePm(blks, al_wrap((b + 1n)), nb, pm1);
  }
}

/** Bounded fixpoint loop propagating `(len-is K)` / `(kind K)` across `lp-m` call sites and non-entry CFG phis. */
// local
function xaAirR3lpFixLoop(blks: unknown, nb: bigint, lpM: unknown, pm: unknown, ks: unknown, lmap: unknown, rem: bigint): unknown {
  if ((rem <= 0n)) {
    return lmap;
  } else {
    const r1 = xaAirR3lpPropCalls(blks, 0n, nb, lpM, lmap, null);
    const r2 = xaAirR3lpPropPs(ks, pm, head(r1), tail(r1));
    if (al_truthy(tail(r2))) {
      return xaAirR3lpFixLoop(blks, nb, lpM, pm, ks, head(r2), al_wrap((rem - 1n)));
    } else {
      return head(r2);
    }
  }
}

/** Run bounded intraprocedural fact fixpoint after masking entry and handler parameters in `pm`. */
// local
function xaAirR3lpFix(blks: unknown, nb: bigint, lpM: unknown, pm: unknown, ks: unknown, lmap: unknown, rem: bigint): unknown {
  return xaAirR3lpFixLoop(blks, nb, lpM, xaAirR3lpMaskUnsafePm(blks, 0n, nb, pm), ks, lmap, rem);
}

// local
function xaAirR3lpRwPs(ps: unknown, lmap: unknown, acc: unknown, chg: unknown): unknown {
  if ((ps === null)) {
    return cons(reverse(acc), chg);
  } else {
    const p = head(ps);
    const pn = xaAirVParamName(p);
    const lf = (lmap.get(pn) ?? null);
    if (((lf === null) || (!(xaAirR3lpLenFact(xaAirVParamFacts(p)) === null)))) {
      return xaAirR3lpRwPs(tail(ps), lmap, cons(p, acc), chg);
    } else {
      return xaAirR3lpRwPs(tail(ps), lmap, cons([pn, xaAirVParamType(p), cons(lf, xaAirVParamFacts(p))], acc), true);
    }
  }
}

// local
function xaAirR3lpRwIs(iv: readonly unknown[], i: bigint, n: bigint, lmap: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return cons((al_truthy(chg) ? xaAirListToVec(reverse(acc)) : iv), chg);
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    const isLl = (
      al_equal(op, "l.load") &&
      (
        pairp(ds) &&
        (
          al_bool((tail(ds) === null)) &&
          (
            al_bool((xaListLen(as) === 3n)) &&
            (
              al_bool((xaAirInstAttrs(ins) === null)) &&
              (
                al_bool((xaAirInstFacts(ins) === null)) &&
                (
                  al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
                  (
                    al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i64") &&
                    (
                      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
                      (al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i")) && al_equal(xaAirVOpArg1(nth(2n, as)), 3n))
                    )
                  )
                )
              )
            )
          )
        )
      )
    );
    const llf = (al_truthy(isLl) ? (lmap.get(xaAirVOpArg1(nth(1n, as))) ?? null) : null);
    const llk = (
      (pairp(llf) && pairp(tail(llf)) && al_truthy(xaAirS3FixnumP(head(tail(llf)))))
        ? head(tail(llf))
        : null
    );
    if ((!(llk === null))) {
      return xaAirR3lpRwIs(iv, al_wrap((i + 1n)), n, lmap, cons(
        xaAirMkInst(ds, "l.add", [[sym("imm-i"), llk], [sym("imm-i"), 0n]], null, xaAirInstSrc(ins), null),
        acc
      ), true);
    } else {
      const dnm = (
        (pairp(ds) && (tail(ds) === null) && (xaAirR3lpLenFact(xaAirInstFacts(ins)) === null))
          ? xaAirVParamName(head(ds))
          : null
      );
      const lf = ((dnm === null) ? null : (lmap.get(dnm) ?? null));
      if ((lf === null)) {
        return xaAirR3lpRwIs(iv, al_wrap((i + 1n)), n, lmap, cons(ins, acc), chg);
      } else {
        return xaAirR3lpRwIs(iv, al_wrap((i + 1n)), n, lmap, cons(
          xaAirMkInst(
            ds,
            xaAirInstOp(ins),
            as,
            cons(lf, xaAirInstFacts(ins)),
            xaAirInstSrc(ins),
            xaAirInstAttrs(ins)
          ),
          acc
        ), true);
      }
    }
  }
}

// local
function xaAirR3lpRwFn(fn: unknown, lpM: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    const l0 = xaAirR3lpInitBlks(blks, 0n, nb, new Map());
    if (((al_len(l0) === 0n) || (!(al_truthy(xaAirR3lpFnHdrSafeP(fn, blks, nb, lpM)))))) {
      return fn;
    } else {
      const pm = xaAirR3lpScanBlks(blks, 0n, nb, xaAirFnBlkidx(fn), new Map());
      const l1 = xaAirR3lpFix(blks, nb, lpM, pm, mapKeys(pm), l0, 8n);
      const r = xaAirR3lpRwBlks(blks, 0n, nb, l1, null, null);
      if (al_truthy(tail(r))) {
        return xaAirOptLFnPostRo(xaAirOptLFnCore(xaAirOptRebuildFn(fn, head(r))), null);
      } else {
        return fn;
      }
    }
  }
}

// local
function xaAirR3lpRwBlks(blks: readonly unknown[], b: bigint, nb: bigint, lmap: unknown, acc: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return cons(xaAirListToVec(reverse(acc)), chg);
  } else {
    const blk = al_vec_ref(blks, b);
    const rp = (
      (b === 0n)
        ? cons(xaAirBlkParams(blk), null)
        : xaAirR3lpRwPs(xaAirBlkParams(blk), lmap, null, null)
    );
    const ri = xaAirR3lpRwIs(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), lmap, null, null);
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
    return xaAirR3lpRwBlks(blks, al_wrap((b + 1n)), nb, lmap, cons(nbk, acc), (al_truthy(chg) ? chg : c1));
  }
}

// local
function xaAirR3lpMarkSyms(ops: unknown, badM: unknown): unknown {
  if ((ops === null)) {
    return badM;
  } else {
    const o = head(ops);
    const tg = xaAirVOpTag(o);
    if (al_eq(tg, sym("imm-sym"))) {
      return xaAirR3lpMarkSyms(tail(ops), mapPut(badM, al_str(xaAirVOpArg1(o)), true));
    } else if (al_eq(tg, sym("blk-ref"))) {
      return xaAirR3lpMarkSyms(xaAppendFast(nth(2n, o), tail(ops)), badM);
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirR3lpMarkSyms(cons(nth(2n, o), tail(ops)), badM);
    } else {
      return xaAirR3lpMarkSyms(tail(ops), badM);
    }
  }
}

// local
function xaAirR3lpCallLenAdd(cnm: unknown, as: unknown, selfNm: unknown, p0nm: unknown, vt: unknown, csM: unknown): unknown {
  if (((as === null) || (!(al_eq(xaAirVOpTag(head(as)), sym("var")))))) {
    return mapPut(csM, cnm, sym("bad"));
  } else {
    const anm = xaAirVOpArg1(head(as));
    if ((al_equal(cnm, selfNm) && al_equal(anm, p0nm))) {
      return csM;
    } else {
      const lf = xaAirR3lpLenFact(xaAirVValFacts(anm, vt));
      const cur = (csM.get(cnm) ?? null);
      if ((lf === null)) {
        return mapPut(csM, cnm, sym("bad"));
      } else if (al_eq(cur, sym("bad"))) {
        return csM;
      } else if ((cur === null)) {
        return mapPut(csM, cnm, lf);
      } else if (al_equal(cur, lf)) {
        return csM;
      } else {
        return mapPut(csM, cnm, sym("bad"));
      }
    }
  }
}

// local
function xaAirR3lpScanCIs(iv: readonly unknown[], i: bigint, n: bigint, selfNm: unknown, p0nm: unknown, vt: unknown, csM: unknown, badM: unknown): unknown {
  if ((i >= n)) {
    return cons(csM, badM);
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const isC = (
      (al_equal(op, "call") || al_equal(op, "call.u")) &&
      (pairp(as) && al_eq(xaAirVOpTag(head(as)), sym("imm-sym")))
    );
    const cs1 = (
      al_truthy(isC)
        ? xaAirR3lpCallLenAdd(al_str(xaAirVOpArg1(head(as))), tail(as), selfNm, p0nm, vt, csM)
        : csM
    );
    const bm1 = xaAirR3lpMarkSyms((al_truthy(isC) ? tail(as) : as), badM);
    return xaAirR3lpScanCIs(iv, al_wrap((i + 1n)), n, selfNm, p0nm, vt, cs1, bm1);
  }
}

// local
function xaAirR3lpScanCBlks(blks: readonly unknown[], b: bigint, nb: bigint, selfNm: unknown, p0nm: unknown, vt: unknown, csM: unknown, badM: unknown): unknown {
  if ((b >= nb)) {
    return cons(csM, badM);
  } else {
    const blk = al_vec_ref(blks, b);
    const r = xaAirR3lpScanCIs(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), selfNm, p0nm, vt, csM, badM);
    const tm = xaAirBlkTerm(blk);
    const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
    const tas = ((tm === null) ? null : xaAirTermArgs(tm));
    const isTc = (
      (al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) &&
      (pairp(tas) && al_eq(xaAirVOpTag(head(tas)), sym("imm-sym")))
    );
    const cs1 = (
      al_truthy(isTc)
        ? xaAirR3lpCallLenAdd(al_str(xaAirVOpArg1(head(tas))), tail(tas), selfNm, p0nm, vt, head(r))
        : head(r)
    );
    const bm1 = xaAirR3lpMarkSyms((al_truthy(isTc) ? tail(tas) : tas), tail(r));
    return xaAirR3lpScanCBlks(blks, al_wrap((b + 1n)), nb, selfNm, p0nm, vt, cs1, bm1);
  }
}

// local
function xaAirR3lpScanCFns(fns: unknown, csM: unknown, badM: unknown): unknown {
  if ((fns === null)) {
    return cons(csM, badM);
  } else {
    const fn = head(fns);
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    const ps0 = ((nb >= 1n) ? xaAirBlkParams(al_vec_ref(blks, 0n)) : null);
    const p0nm = (pairp(ps0) ? xaAirVParamName(head(ps0)) : "");
    const r = xaAirR3lpScanCBlks(blks, 0n, nb, xaAirFnName(fn), p0nm, xaAirFnValtbl(fn), csM, badM);
    return xaAirR3lpScanCFns(tail(fns), head(r), tail(r));
  }
}

/** Verify every internal back-edge targeting `b0` passes a value proven equivalent in length to `p0nm` (in `eqm`). */
// local
function xaAirR3lpB0InOkP(fn: unknown, blks: readonly unknown[], nb: bigint, bi: unknown, b0nm: unknown, p0nm: unknown, lpM: unknown): unknown {
  const eds = xaAirUivInEdges(blks, 0n, nb, b0nm, 0n, null);
  if ((eds === null)) {
    return true;
  } else if ((!(al_truthy(xaAirR3lpFnHdrSafeP(fn, blks, nb, lpM))))) {
    return null;
  } else {
    const pm = xaAirR3lpScanBlks(blks, 0n, nb, bi, new Map());
    const eqm = xaAirR3lpEqFix(blks, nb, lpM, mapKeys(pm), pm, mapPut(new Map(), p0nm, true), 8n);
    return xaAirR3lpEdsInEqmP(eds, eqm);
  }
}

// local
function xaAirR3lpEdsInEqmP(eds: unknown, eqm: unknown): unknown {
  if ((eds === null)) {
    return true;
  } else {
    const o = tail(head(eds));
    if ((al_eq(xaAirVOpTag(o), sym("var")) && eqm.has(xaAirVOpArg1(o)))) {
      return xaAirR3lpEdsInEqmP(tail(eds), eqm);
    } else {
      return null;
    }
  }
}

// local
function xaAirR3lpAddP0Fns(fns: unknown, ptwM: unknown, csM: unknown, badM: unknown, lpM: unknown, acc: unknown, chg: unknown): unknown {
  if ((fns === null)) {
    return cons((al_truthy(chg) ? reverse(acc) : null), chg);
  } else {
    const fn = head(fns);
    const nm = xaAirFnName(fn);
    const at = xaAirFnAttrs(fn);
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    const lf = (csM.get(nm) ?? null);
    const ps0 = ((nb >= 1n) ? xaAirBlkParams(al_vec_ref(blks, 0n)) : null);
    const ok = (
      (!(lf === null))
        ? (
          (!(al_eq(lf, sym("bad"))))
            ? (
              (!badM.has(nm))
                ? (
                  al_truthy((
                    ptwM.has(nm)
                      ? true
                      : al_or(xaAirVHasAttrP(at, "mod-local"), () => xaAirVHasAttrP(at, "closed-world"))
                  ))
                    ? (
                      al_truthy(xaAirOptLoopEnabledP(fn))
                        ? (
                          pairp(ps0)
                            ? (
                              (!(al_truthy(xaAirVHasAttrP(at, "entry"))))
                                ? (
                                  (!(al_truthy(xaAirVHasAttrP(at, "ffi-export"))))
                                    ? (
                                      (!(al_truthy(xaAirVHasAttrP(at, "wproof-body"))))
                                        ? (
                                          al_truthy(xaAirDpVecKindP(xaAirVParamFacts(head(ps0))))
                                            ? (
                                              (xaAirR3lpLenFact(xaAirVParamFacts(head(ps0))) === null)
                                                ? xaAirR3lpB0InOkP(fn, blks, nb, xaAirFnBlkidx(fn), al_str(xaAirBlkName(al_vec_ref(blks, 0n))), xaAirVParamName(head(ps0)), lpM)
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
    if ((!al_truthy(ok))) {
      return xaAirR3lpAddP0Fns(tail(fns), ptwM, csM, badM, lpM, cons(fn, acc), chg);
    } else {
      const b0 = al_vec_ref(blks, 0n);
      const p0 = head(ps0);
      const np0 = [xaAirVParamName(p0), xaAirVParamType(p0), cons(lf, xaAirVParamFacts(p0))];
      const nps0 = cons(np0, tail(ps0));
      const nb0 = xaAirMkBlk(0n, xaAirBlkName(b0), nps0, xaAirBlkInsts(b0), xaAirBlkTerm(b0), xaAirBlkAttrs(b0));
      const nblks = xaAirR2ApplyEdits(blks, 0n, nb, mapPut(new Map(), 0n, nb0), null);
      const fn1 = xaAirMkFn(
        nm,
        nps0,
        xaAirFnRets(fn),
        xaAirFnEffects(fn),
        xaAirFnCaps(fn),
        nblks,
        xaAirFnValtbl(fn),
        xaAirFnValord(fn),
        xaAirFnBlkidx(fn),
        at
      );
      const nfn = xaAirOptLFnPostRo(xaAirOptRebuildFn(fn1, nblks), null);
      return xaAirR3lpAddP0Fns(tail(fns), ptwM, csM, badM, lpM, cons(nfn, acc), true);
    }
  }
}

// local
function xaAirR3lpRounds(fns: unknown, ptwM: unknown, lpM: unknown, dref: unknown, rem: bigint): unknown {
  if ((rem <= 0n)) {
    return fns;
  } else {
    const sc = xaAirR3lpScanCFns(fns, new Map(), dref);
    const r1 = xaAirR3lpAddP0Fns(fns, ptwM, head(sc), tail(sc), lpM, null, null);
    const f1 = (al_truthy(tail(r1)) ? head(r1) : fns);
    const r2 = ((al_len(lpM) === 0n) ? cons(f1, null) : xaAirR3lpMapFns(f1, lpM, null, null));
    if (((!al_truthy(tail(r1))) && (!al_truthy(tail(r2))))) {
      return f1;
    } else {
      return xaAirR3lpRounds((al_truthy(tail(r2)) ? head(r2) : f1), ptwM, lpM, dref, al_wrap((rem - 1n)));
    }
  }
}

export function xaAirOptR3PropLenRetFnsData(fns: unknown, modData: unknown): unknown {
  const dref = ((modData === null) ? new Map() : xaAirIpa2ScanData(modData, new Map()));
  const ptwM = xaAirR3PtwTwinsMap(fns);
  const bad0 = tail(xaAirR3lpScanCFns(fns, new Map(), dref));
  return xaAirR3lpRounds(fns, ptwM, xaAirR3lpCollect(fns, ptwM, bad0, new Map(), 6n), dref, 6n);
}

export function xaAirOptR3PropLenRetFns(fns: unknown): unknown {
  return xaAirOptR3PropLenRetFnsData(fns, null);
}

// local
function xaAirR3lpMapFns(fns: unknown, lpM: unknown, acc: unknown, chg: unknown): unknown {
  if ((fns === null)) {
    return cons((al_truthy(chg) ? reverse(acc) : null), chg);
  } else {
    const f0 = head(fns);
    const f1 = xaAirR3lpRwFn(f0, lpM);
    return xaAirR3lpMapFns(tail(fns), lpM, cons(f1, acc), (al_truthy(chg) ? chg : al_bool((!(al_eq(f1, f0))))));
  }
}

/**
 * R3-W5C: Intra-block & dominating redundant `l.storex` elimination: when `(l.storex (type i32) base idx 4 off v)`
 * stores back the exact `i32` value already loaded from `(base, idx, 4, off)` with zero intervening aliasing writes,
 * drop the no-op store (e.g. `Bounce` `x`-only bounce storing unchanged `yv` back to `b[idx+3]`).
 * Uses injective length-prefixed keys `(len(base):base:len(idx):idx:off)` and stores `(list base idx off dnm)`.
 */
// local
function xaAirR3dsKey(base: unknown, idx: unknown, off: bigint): unknown {
  return (al_str(al_len(base)) + ":" + base + ":" + al_str(al_len(idx)) + ":" + idx + ":" + al_str(off));
}

/**
 * Retain ONLY entries with the EXACT same SSA `base` AND EXACT same SSA `idx` AND disjoint offset (`|e.off - off| >= 4`);
 * ALL entries with any different SSA base, any different SSA index, or overlapping offset are conservatively dropped!
 */
// local
function xaAirR3dsKillBase(lm: unknown, base: unknown, idx: unknown, off: bigint, sameIdxP: unknown): unknown {
  if ((!al_truthy(sameIdxP))) {
    return new Map();
  } else {
    return xaAirR3dsKillK(mapKeys(lm), lm, base, idx, off, new Map());
  }
}

// local
function xaAirR3dsKillK(ks: unknown, lm: unknown, base: unknown, idx: unknown, off: bigint, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    const e = (lm.get(k) ?? null);
    const keep = (
      al_equal(nth(0n, e), base) &&
      (
        al_equal(nth(1n, e), idx) &&
        (al_bool((al_wrap((nth(2n, e) - off)) >= 4n)) || al_bool((al_wrap((off - nth(2n, e))) >= 4n)))
      )
    );
    return xaAirR3dsKillK(tail(ks), lm, base, idx, off, (al_truthy(keep) ? mapPut(acc, k, e) : acc));
  }
}

// local
function xaAirR3dsPureOpP(op: unknown): unknown {
  return (
    al_equal(op, "l.load") ||
    (
      al_equal(op, "l.loadx") ||
      (
        al_equal(op, "l.val.bits") ||
        (
          al_equal(op, "l.fix.word") ||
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
                                                  (al_equal(op, "l.uge") || (al_equal(op, "l.select") || al_equal(op, "h.const")))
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
function xaAirR3dsScanIs(iv: readonly unknown[], i: bigint, n: bigint, lm: unknown, sxM: unknown, trM: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return cons((al_truthy(chg) ? xaAirListToVec(reverse(acc)) : iv), chg);
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    const dnm = ((pairp(ds) && (tail(ds) === null)) ? xaAirVParamName(head(ds)) : null);
    if ((al_equal(op, "l.loadx") &&
      (!(dnm === null)) &&
      (xaListLen(as) === 5n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i32") &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(2n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(3n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(3n, as)), 4n) &&
      al_eq(xaAirVOpTag(nth(4n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(4n, as)))))) {
      const b = xaAirVOpArg1(nth(1n, as));
      const idx = xaAirVOpArg1(nth(2n, as));
      const off = xaAirVOpArg1(nth(4n, as));
      const k = xaAirR3dsKey(b, idx, off);
      return xaAirR3dsScanIs(iv, al_wrap((i + 1n)), n, mapPut(lm, k, [b, idx, off, dnm]), sxM, trM, cons(ins, acc), chg);
    } else if ((al_equal(op, "l.sext") &&
      (!(dnm === null)) &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")))) {
      return xaAirR3dsScanIs(iv, al_wrap((i + 1n)), n, lm, mapPut(sxM, dnm, xaAirVOpArg1(nth(1n, as))), trM, cons(ins, acc), chg);
    } else if ((al_equal(op, "l.trunc") &&
      (!(dnm === null)) &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i32") &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")))) {
      const src = xaAirVOpArg1(nth(1n, as));
      const orig = (sxM.get(src) ?? null);
      return xaAirR3dsScanIs(iv, al_wrap((i + 1n)), n, lm, sxM, ((orig === null) ? trM : mapPut(trM, dnm, orig)), cons(ins, acc), chg);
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
      al_eq(xaAirVOpTag(nth(5n, as)), sym("var")))) {
      const b = xaAirVOpArg1(nth(1n, as));
      const idx = xaAirVOpArg1(nth(2n, as));
      const off = xaAirVOpArg1(nth(4n, as));
      const v = xaAirVOpArg1(nth(5n, as));
      const orig = (() => {
        const t0 = (trM.get(v) ?? null);
        if ((t0 === null)) {
          return v;
        } else {
          return t0;
        }
      })();
      const e = (lm.get(xaAirR3dsKey(b, idx, off)) ?? null);
      if (((!(e === null)) && al_equal(nth(3n, e), orig))) {
        return xaAirR3dsScanIs(iv, al_wrap((i + 1n)), n, lm, sxM, trM, acc, true);
      } else {
        return xaAirR3dsScanIs(iv, al_wrap((i + 1n)), n, xaAirR3dsKillBase(lm, b, idx, off, true), sxM, trM, cons(ins, acc), chg);
      }
    } else if (al_truthy(xaAirR3dsPureOpP(op))) {
      return xaAirR3dsScanIs(iv, al_wrap((i + 1n)), n, lm, sxM, trM, cons(ins, acc), chg);
    } else {
      return xaAirR3dsScanIs(iv, al_wrap((i + 1n)), n, new Map(), sxM, trM, cons(ins, acc), chg);
    }
  }
}

// local
function xaAirR3dsDomChain(b: bigint, idom: unknown, predCnt: unknown, rem: bigint, acc: unknown): unknown {
  const p = (idom.get(b) ?? null);
  if (((rem <= 0n) || (p === null) || (p < 0n) || (p === b))) {
    return acc;
  } else {
    const a1 = cons(p, acc);
    if (al_equal((predCnt.get(p) ?? null), 1n)) {
      return xaAirR3dsDomChain(p, idom, predCnt, al_wrap((rem - 1n)), a1);
    } else {
      return a1;
    }
  }
}

// local
function xaAirR3dsDomFold(ps: unknown, blks: readonly unknown[], lm: unknown, sxM: unknown, trM: unknown): unknown {
  if ((ps === null)) {
    return [lm, sxM, trM];
  } else {
    const piv = xaAirBlkInsts(al_vec_ref(blks, head(ps)));
    const st = xaAirR3dsCollectBlk(piv, 0n, al_len(piv), lm, sxM, trM);
    return xaAirR3dsDomFold(tail(ps), blks, nth(0n, st), nth(1n, st), nth(2n, st));
  }
}

// local
function xaAirR3dsDomIn(blks: readonly unknown[], b: bigint, idom: unknown, predCnt: unknown): unknown {
  return xaAirR3dsDomFold(xaAirR3dsDomChain(b, idom, predCnt, 4n, null), blks, new Map(), new Map(), new Map());
}

// local
function xaAirR3dsCollectBlk(iv: readonly unknown[], i: bigint, n: bigint, lm: unknown, sxM: unknown, trM: unknown): unknown {
  if ((i >= n)) {
    return [lm, sxM, trM];
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    const dnm = ((pairp(ds) && (tail(ds) === null)) ? xaAirVParamName(head(ds)) : null);
    if ((al_equal(op, "l.loadx") &&
      (!(dnm === null)) &&
      (xaListLen(as) === 5n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i32") &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(2n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(3n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(3n, as)), 4n) &&
      al_eq(xaAirVOpTag(nth(4n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(4n, as)))))) {
      const b = xaAirVOpArg1(nth(1n, as));
      const idx = xaAirVOpArg1(nth(2n, as));
      const off = xaAirVOpArg1(nth(4n, as));
      const k = xaAirR3dsKey(b, idx, off);
      return xaAirR3dsCollectBlk(iv, al_wrap((i + 1n)), n, mapPut(lm, k, [b, idx, off, dnm]), sxM, trM);
    } else if ((al_equal(op, "l.sext") &&
      (!(dnm === null)) &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")))) {
      return xaAirR3dsCollectBlk(iv, al_wrap((i + 1n)), n, lm, mapPut(sxM, dnm, xaAirVOpArg1(nth(1n, as))), trM);
    } else if (al_truthy(xaAirR3dsPureOpP(op))) {
      return xaAirR3dsCollectBlk(iv, al_wrap((i + 1n)), n, lm, sxM, trM);
    } else {
      return xaAirR3dsCollectBlk(iv, al_wrap((i + 1n)), n, new Map(), sxM, trM);
    }
  }
}

// local
function xaAirR3dsBlks(blks: readonly unknown[], b: bigint, nb: bigint, idom: unknown, predCnt: unknown, acc: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return cons((al_truthy(chg) ? xaAirListToVec(reverse(acc)) : blks), chg);
  } else {
    const blk = al_vec_ref(blks, b);
    const iv = xaAirBlkInsts(blk);
    const st = (
      ((b > 0n) && al_equal((predCnt.get(b) ?? null), 1n))
        ? xaAirR3dsDomIn(blks, b, idom, predCnt)
        : [new Map(), new Map(), new Map()]
    );
    const r = xaAirR3dsScanIs(iv, 0n, al_len(iv), nth(0n, st), nth(1n, st), nth(2n, st), null, null);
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
    return xaAirR3dsBlks(blks, al_wrap((b + 1n)), nb, idom, predCnt, cons(nbk, acc), (al_truthy(chg) ? chg : tail(r)));
  }
}

export function xaAirOptR3DeadStorexFn(fn: unknown): unknown {
  const blks = xaAirFnBlocks(fn);
  const nb = al_len(blks);
  if (((!al_truthy(xaAirOptLoopEnabledP(fn))) ||
    (nb < 2n) ||
    (nb > 128n) ||
    al_truthy(xaAirOptHasHandlerP(blks, 0n, nb)))) {
    return fn;
  } else {
    const bi = xaAirFnBlkidx(fn);
    const pc = xaAirOptLDpPredCounts(blks, 0n, nb, bi, new Map());
    const idom = nth(2n, xaAirOptBlksPri(blks, bi));
    const r = xaAirR3dsBlks(blks, 0n, nb, idom, pc, null, null);
    if (al_truthy(tail(r))) {
      return xaAirOptLFnCore(xaAirOptRebuildFn(fn, head(r)));
    } else {
      return fn;
    }
  }
}

/**
 * R3-W5D: Dominator-tree exact `i32`-range closure (`[-2^31, 2^31-1]`): folds `l.ge x -2^31`, `l.le x 2^31-1`,
 * `l.lt x -2^31`, `l.gt x 2^31-1` for sign-extended `i32`/`i16`/`i8`, zero-extended `i16`/`i8`/`b1`, `l.sar`,
 * bitwise `l.and`/`l.or`/`l.xor` of `i32` operands, and `l.select` of `i32` operands (eliminates ~180 overflow checks in Richards!).
 */
// local
function xaAirR3icOpOkP(op: unknown, i32m: unknown): unknown {
  const t0 = xaAirVOpTag(op);
  if (al_eq(t0, sym("var"))) {
    return al_bool(i32m.has(xaAirVOpArg1(op)));
  } else if (al_eq(t0, sym("imm-i"))) {
    const k = xaAirVOpArg1(op);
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
function xaAirR3icDstOkP(op: unknown, as: unknown, vt: unknown, i32m: unknown): unknown {
  if ((al_equal(op, "l.sext") &&
    (xaListLen(as) === 2n) &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("var")))) {
    const st = al_str(xaAirVValType(xaAirVOpArg1(nth(1n, as)), vt));
    return (al_equal(st, "i32") || (al_equal(st, "i16") || al_equal(st, "i8")));
  } else if ((al_equal(op, "l.zext") &&
    (xaListLen(as) === 2n) &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("var")))) {
    const st = al_str(xaAirVValType(xaAirVOpArg1(nth(1n, as)), vt));
    return (al_equal(st, "i16") || (al_equal(st, "i8") || al_equal(st, "b1")));
  } else if ((al_equal(op, "l.sar") &&
    (xaListLen(as) === 2n) &&
    al_truthy(xaAirR3icOpOkP(nth(0n, as), i32m)) &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
    al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))) &&
    (xaAirVOpArg1(nth(1n, as)) >= 0n) &&
    (xaAirVOpArg1(nth(1n, as)) <= 63n))) {
    return true;
  } else if (((al_equal(op, "l.or") || al_equal(op, "l.and") || al_equal(op, "l.xor")) &&
    (xaListLen(as) === 2n))) {
    return (al_truthy(xaAirR3icOpOkP(nth(0n, as), i32m)) ? xaAirR3icOpOkP(nth(1n, as), i32m) : null);
  } else if ((al_equal(op, "l.select") && (xaListLen(as) === 3n))) {
    return (al_truthy(xaAirR3icOpOkP(nth(1n, as), i32m)) ? xaAirR3icOpOkP(nth(2n, as), i32m) : null);
  } else {
    return null;
  }
}

// local
function xaAirR3icFoldCmp(op: unknown, as: unknown, i32m: unknown): unknown {
  if (((xaListLen(as) === 2n) &&
    al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
    i32m.has(xaAirVOpArg1(nth(0n, as))) &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
    al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))))) {
    const k = xaAirVOpArg1(nth(1n, as));
    if ((al_equal(op, "l.ge") && (k <= -2147483648n))) {
      return 1n;
    } else if ((al_equal(op, "l.le") && (k >= 2147483647n))) {
      return 1n;
    } else if ((al_equal(op, "l.lt") && (k <= -2147483648n))) {
      return 0n;
    } else if ((al_equal(op, "l.gt") && (k >= 2147483647n))) {
      return 0n;
    } else {
      return -1n;
    }
  } else {
    return -1n;
  }
}

// local
function xaAirR3icInsts(iv: readonly unknown[], i: bigint, n: bigint, i32m: unknown, vt: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [(al_truthy(chg) ? xaAirListToVec(reverse(acc)) : iv), chg, i32m];
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    const dnm = ((pairp(ds) && (tail(ds) === null)) ? xaAirVParamName(head(ds)) : null);
    const i32m1 = (
      ((!(dnm === null)) && al_truthy(xaAirR3icDstOkP(op, as, vt, i32m)))
        ? mapPut(i32m, dnm, true)
        : i32m
    );
    const fv = (
      (pairp(ds) && (tail(ds) === null) && (xaAirInstFacts(ins) === null))
        ? xaAirR3icFoldCmp(op, as, i32m1)
        : -1n
    );
    if ((fv >= 0n)) {
      const ni = xaAirMkInst(
        ds,
        "l.eq",
        [[sym("imm-i"), 0n], [sym("imm-i"), ((fv === 1n) ? 0n : 1n)]],
        null,
        xaAirInstSrc(ins),
        null
      );
      return xaAirR3icInsts(iv, al_wrap((i + 1n)), n, i32m1, vt, cons(ni, acc), true);
    } else {
      return xaAirR3icInsts(iv, al_wrap((i + 1n)), n, i32m1, vt, cons(ins, acc), chg);
    }
  }
}

// local
function xaAirR3icBuildKids(b: bigint, nb: bigint, idom: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    const p = (idom.get(b) ?? null);
    return xaAirR3icBuildKids(al_wrap((b + 1n)), nb, idom, (((!(p === null)) && (!(p === b))) ? mapPut(acc, p, cons(b, (acc.get(p) ?? null))) : acc));
  }
}

// local
function xaAirR3icPush(ks: unknown, i32m: unknown, wl: unknown): unknown {
  if ((ks === null)) {
    return wl;
  } else {
    return xaAirR3icPush(tail(ks), i32m, cons(cons(head(ks), i32m), wl));
  }
}

// local
function xaAirR3icDfs(wl: unknown, blks: readonly unknown[], kids: unknown, vt: unknown, edits: unknown, chg: unknown): unknown {
  if ((wl === null)) {
    return cons(edits, chg);
  } else {
    const e = head(wl);
    const b = head(e);
    const i32m0 = tail(e);
    const blk = al_vec_ref(blks, b);
    const iv = xaAirBlkInsts(blk);
    const r = xaAirR3icInsts(iv, 0n, al_len(iv), i32m0, vt, null, null);
    const chg1 = (al_truthy(chg) ? chg : nth(1n, r));
    const ed1 = (
      al_truthy(nth(1n, r))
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
    return xaAirR3icDfs(xaAirR3icPush((kids.get(b) ?? null), nth(2n, r), tail(wl)), blks, kids, vt, ed1, chg1);
  }
}

export function xaAirOptR3FoldI32CmpFn(fn: unknown): unknown {
  const blks = xaAirFnBlocks(fn);
  const nb = al_len(blks);
  const at = xaAirFnAttrs(fn);
  if (((!al_truthy(xaAirOptLoopEnabledP(fn))) ||
    al_truthy(xaAirVHasAttrP(at, "wproof-body")) ||
    (nb < 2n))) {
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
      const kids = xaAirR3icBuildKids(1n, nb, idom, new Map());
      const r = xaAirR3icDfs([cons(0n, new Map())], blks, kids, vt, new Map(), null);
      if ((!al_truthy(tail(r)))) {
        return fn;
      } else {
        return xaAirOptLFnCore(xaAirOptRebuildFn(fn, xaAirR2ApplyEdits(blks, 0n, nb, head(r), null)));
      }
    }
  }
}

/**
 * R3-W5E: Predecessor-Store -> Merge-Block-Load Phi Forwarding (partial `jump` fallback, up to 4 rounds).
 * When merge block `M` (`pred-cnt >= 2`, non-loop-header, non-handler, non-inst-tgt) starts with
 * `(= (d i32) (l.load (type i32) base (i off)))`, every predecessor `P` ending in `(l.store (type i32) base_P (i off) v_P)`
 * (zero intervening memory writes) passes `v_P` directly as a new `i32` block param on `M`; any remaining unconditional
 * `jump` predecessor `Q` materializes the exact same `l.load` right before `(jump M ...)` (0 speculative loads!).
 */
// local
function xaAirR3pfParamIdx(ps: unknown, nm: unknown, idx: bigint): unknown {
  if ((ps === null)) {
    return -1n;
  } else if (al_equal(xaAirVParamName(head(ps)), nm)) {
    return idx;
  } else {
    return xaAirR3pfParamIdx(tail(ps), nm, al_wrap((idx + 1n)));
  }
}

// local
function xaAirR3pfFindSt(iv: readonly unknown[], i: bigint, bnm: unknown, off: bigint): unknown {
  if ((i < 0n)) {
    return null;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    if ((al_equal(op, "l.store") &&
      (xaListLen(as) === 4n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i32") &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), bnm) &&
      al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(2n, as)), off))) {
      return nth(3n, as);
    } else if (al_truthy(xaAirR3dsPureOpP(op))) {
      return xaAirR3pfFindSt(iv, al_wrap((i - 1n)), bnm, off);
    } else {
      return null;
    }
  }
}

// local
function xaAirR3pfEdgeBase(as: unknown, pidx: bigint, bnm: unknown): unknown {
  if ((pidx >= 0n)) {
    if (((pidx < xaListLen(as)) && al_eq(xaAirVOpTag(nth(pidx, as)), sym("var")))) {
      return xaAirVOpArg1(nth(pidx, as));
    } else {
      return null;
    }
  } else {
    return bnm;
  }
}

// local
function xaAirR3pfEdgeVal(blk: readonly unknown[], as: unknown, pidx: bigint, bnm: unknown, off: bigint, vt: unknown): unknown {
  const eb = xaAirR3pfEdgeBase(as, pidx, bnm);
  const v = ((eb === null) ? null : xaAirR3pfFindSt(blk, al_wrap((al_len(blk) - 1n)), eb, off));
  if (((!(v === null)) &&
    ((al_eq(xaAirVOpTag(v), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(v))) &&
        (xaAirVOpArg1(v) >= -2147483648n) &&
        (xaAirVOpArg1(v) <= 2147483647n)) ||
      al_equal(al_str(xaAirVOpType(v, vt)), "i32")))) {
    return v;
  } else {
    return null;
  }
}

/** Returns `(cons hits misses)` or `nil` if any predecessor targeting `mnm` cannot safely supply the value. */
// local
function xaAirR3pfCheckPreds(blks: readonly unknown[], b: bigint, nb: bigint, mbid: bigint, mnm: unknown, pidx: bigint, bnm: unknown, off: bigint, vt: unknown, hits: bigint, miss: bigint): unknown {
  if ((b >= nb)) {
    if (((hits >= 2n) && (hits >= miss))) {
      return cons(hits, miss);
    } else {
      return null;
    }
  } else {
    const blk = al_vec_ref(blks, b);
    const tm = xaAirBlkTerm(blk);
    if ((tm === null)) {
      return xaAirR3pfCheckPreds(blks, al_wrap((b + 1n)), nb, mbid, mnm, pidx, bnm, off, vt, hits, miss);
    } else {
      const r = xaAirR3pfCheckTargs(xaAirTermArgs(tm), al_str(xaAirTermOp(tm)), al_bool((b === mbid)), mnm, xaAirBlkInsts(blk), pidx, bnm, off, vt, hits, miss);
      if ((r === null)) {
        return null;
      } else {
        return xaAirR3pfCheckPreds(blks, al_wrap((b + 1n)), nb, mbid, mnm, pidx, bnm, off, vt, head(r), tail(r));
      }
    }
  }
}

// local
function xaAirR3pfCheckTargs(tas: unknown, top: unknown, selfP: unknown, mnm: unknown, iv: readonly unknown[], pidx: bigint, bnm: unknown, off: bigint, vt: unknown, hits: bigint, miss: bigint): unknown {
  if ((tas === null)) {
    return cons(hits, miss);
  } else {
    const o = head(tas);
    const tg = xaAirVOpTag(o);
    if ((al_eq(tg, sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(o)), mnm))) {
      if (al_truthy(selfP)) {
        return null;
      } else {
        const v = xaAirR3pfEdgeVal(iv, nth(2n, o), pidx, bnm, off, vt);
        if ((!(v === null))) {
          return xaAirR3pfCheckTargs(tail(tas), top, selfP, mnm, iv, pidx, bnm, off, vt, al_wrap((hits + 1n)), miss);
        } else if ((al_equal(top, "jump") && (!(xaAirR3pfEdgeBase(nth(2n, o), pidx, bnm) === null)))) {
          return xaAirR3pfCheckTargs(tail(tas), top, selfP, mnm, iv, pidx, bnm, off, vt, hits, al_wrap((miss + 1n)));
        } else {
          return null;
        }
      }
    } else if ((al_eq(tg, sym("sw-arm")) &&
      al_truthy((() => {
        const br = nth(2n, o);
        return (al_eq(xaAirVOpTag(br), sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(br)), mnm));
      })()))) {
      return null;
    } else {
      return xaAirR3pfCheckTargs(tail(tas), top, selfP, mnm, iv, pidx, bnm, off, vt, hits, miss);
    }
  }
}

// local
function xaAirR3pfScan(blks: readonly unknown[], b: bigint, nb: bigint, pc: unknown, it: unknown, vt: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const blk = al_vec_ref(blks, b);
    const at = xaAirBlkAttrs(blk);
    const iv = xaAirBlkInsts(blk);
    const mnm = al_str(xaAirBlkName(blk));
    const ok0 = (
      al_bool((b > 0n)) &&
      (
        al_bool(((() => {
          const c = (pc.get(b) ?? null);
          if ((c === null)) {
            return 0n;
          } else {
            return c;
          }
        })() >= 2n)) &&
        (
          al_bool((!it.has(mnm))) &&
          (
            al_bool((!(al_truthy(xaAirVHasAttrP(at, "loop-header"))))) &&
            (al_bool((!(al_truthy(xaAirVHasAttrP(at, "handler"))))) && al_bool((al_len(iv) >= 1n)))
          )
        )
      )
    );
    if ((!al_truthy(ok0))) {
      return xaAirR3pfScan(blks, al_wrap((b + 1n)), nb, pc, it, vt);
    } else {
      const ins0 = al_vec_ref(iv, 0n);
      const op = al_str(xaAirInstOp(ins0));
      const as = xaAirInstArgs(ins0);
      const ds = xaAirInstDsts(ins0);
      const ok1 = (
        al_equal(op, "l.load")
          ? (
            pairp(ds)
              ? (
                (tail(ds) === null)
                  ? (
                    (xaListLen(as) === 3n)
                      ? (
                        (xaAirInstAttrs(ins0) === null)
                          ? (
                            (xaAirInstFacts(ins0) === null)
                              ? (
                                al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type"))
                                  ? (
                                    al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i32")
                                      ? (
                                        al_eq(xaAirVOpTag(nth(1n, as)), sym("var"))
                                          ? (
                                            al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i"))
                                              ? xaAirS3FixnumP(xaAirVOpArg1(nth(2n, as)))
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
      if ((!al_truthy(ok1))) {
        return xaAirR3pfScan(blks, al_wrap((b + 1n)), nb, pc, it, vt);
      } else {
        const bnm = xaAirVOpArg1(nth(1n, as));
        const off = xaAirVOpArg1(nth(2n, as));
        const pidx = xaAirR3pfParamIdx(xaAirBlkParams(blk), bnm, 0n);
        if ((!(xaAirR3pfCheckPreds(blks, 0n, nb, b, mnm, pidx, bnm, off, vt, 0n, 0n) === null))) {
          return [b, mnm, pidx, bnm, off, head(ds), xaAirInstSrc(ins0)];
        } else {
          return xaAirR3pfScan(blks, al_wrap((b + 1n)), nb, pc, it, vt);
        }
      }
    }
  }
}

// local
function xaAirR3pfRwTargs(tas: unknown, mnm: unknown, iv: readonly unknown[], pidx: bigint, bnm: unknown, off: bigint, vt: unknown, lsrc: unknown, b: bigint, acc: unknown, chg: unknown, extra: unknown): unknown {
  if ((tas === null)) {
    return [reverse(acc), chg, extra];
  } else {
    const o = head(tas);
    if ((al_eq(xaAirVOpTag(o), sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(o)), mnm))) {
      const v = xaAirR3pfEdgeVal(iv, nth(2n, o), pidx, bnm, off, vt);
      if ((!(v === null))) {
        return xaAirR3pfRwTargs(tail(tas), mnm, iv, pidx, bnm, off, vt, lsrc, b, cons([sym("blk-ref"), xaAirVOpArg1(o), xaAppendFast(nth(2n, o), [v])], acc), true, extra);
      } else {
        const eb = xaAirR3pfEdgeBase(nth(2n, o), pidx, bnm);
        const ldn = xaAirR3ulPickVnm(("_pf" + al_str(b) + "_"), vt, 1n);
        const ldi = xaAirMkInst(
          [[ldn, "i32"]],
          "l.load",
          [[sym("imm-type"), "i32"], [sym("var"), eb], [sym("imm-i"), off]],
          null,
          lsrc,
          null
        );
        return xaAirR3pfRwTargs(tail(tas), mnm, iv, pidx, bnm, off, vt, lsrc, b, cons([sym("blk-ref"), xaAirVOpArg1(o), xaAppendFast(nth(2n, o), [[sym("var"), ldn]])], acc), true, cons(ldi, extra));
      }
    } else {
      return xaAirR3pfRwTargs(tail(tas), mnm, iv, pidx, bnm, off, vt, lsrc, b, cons(o, acc), chg, extra);
    }
  }
}

// local
function xaAirR3pfApplyBlks(blks: readonly unknown[], b: bigint, nb: bigint, mbid: bigint, mnm: unknown, pidx: bigint, bnm: unknown, off: bigint, ndst: unknown, lsrc: unknown, vt: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blks, b);
    const iv = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const rt = (
      (tm === null)
        ? [null, null, null]
        : xaAirR3pfRwTargs(xaAirTermArgs(tm), mnm, iv, pidx, bnm, off, vt, lsrc, b, null, null, null)
    );
    const ntm = (
      al_truthy(nth(1n, rt))
        ? xaAirMkTerm(xaAirTermOp(tm), nth(0n, rt), xaAirTermSrc(tm), xaAirTermAttrs(tm))
        : tm
    );
    const niv = (
      (nth(2n, rt) === null)
        ? iv
        : xaAirOptLicmVecAppend(iv, 0n, al_len(iv), reverse(nth(2n, rt)), null)
    );
    const nbk = ((b === mbid) ? xaAirMkBlk(
      b,
      xaAirBlkName(blk),
      xaAppendFast(xaAirBlkParams(blk), [ndst]),
      xaAirR1VecSlice(iv, 1n, al_len(iv), null),
      ntm,
      xaAirBlkAttrs(blk)
    ) : (al_truthy(nth(1n, rt)) ? xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), niv, ntm, xaAirBlkAttrs(blk)) : blk));
    return xaAirR3pfApplyBlks(blks, al_wrap((b + 1n)), nb, mbid, mnm, pidx, bnm, off, ndst, lsrc, vt, cons(nbk, acc));
  }
}

// local
function xaAirR3pfRounds(fn: unknown, rem: bigint): unknown {
  const blks = xaAirFnBlocks(fn);
  const nb = al_len(blks);
  const at = xaAirFnAttrs(fn);
  if (((rem <= 0n) ||
    (!al_truthy(xaAirOptLoopEnabledP(fn))) ||
    al_truthy(xaAirVHasAttrP(at, "wproof-body")) ||
    (nb < 3n) ||
    al_truthy(xaAirOptHasHandlerP(blks, 0n, nb)))) {
    return fn;
  } else {
    const bi = xaAirFnBlkidx(fn);
    const vt = xaAirFnValtbl(fn);
    const rpo = nth(1n, xaAirOptBlksPri(blks, bi));
    if ((!(xaListLen(rpo) === nb))) {
      return fn;
    } else {
      const pc = xaAirOptLDpPredCounts(blks, 0n, nb, bi, new Map());
      const it = xaAirDbpInstTgtsBlks(blks, 0n, nb, new Map());
      const h = xaAirR3pfScan(blks, 0n, nb, pc, it, vt);
      if ((h === null)) {
        return fn;
      } else {
        const nblks = xaAirR3pfApplyBlks(blks, 0n, nb, nth(0n, h), nth(1n, h), nth(2n, h), nth(3n, h), nth(4n, h), nth(5n, h), nth(6n, h), vt, null);
        const fn1 = xaAirOptLFnCore(xaAirOptRebuildFn(fn, nblks));
        return xaAirR3pfRounds(fn1, al_wrap((rem - 1n)));
      }
    }
  }
}

export function xaAirOptR3PredStFwdFn(fn: unknown): unknown {
  return xaAirR3pfRounds(fn, 12n);
}

/**
 * R3-W6A: Dominated-`l.ult` Exact `sar 3` Distribution (`DeltaBlue` 98% of runtime!).
 * When `s = (l.sar x (i 3))` is guarded by a dominating `(br (l.ult s len) T F)` (where `len` is a vector header length
 * `< 2^56` or non-negative `imm-i < 2^56`) and `x` is provably divisible by 8 (`x & 7 == 0`), then on every block
 * dominated by `T`, `0 <= x < 2^59`, so `(l.sar (l.add x (i 8*K)) (i 3))` (`|K| <= 128`) cannot overflow 64-bit signed
 * and equals `(l.add s (i K))` bit-for-bit, immediately unlocking `bw-fn` and `r3-win-guard` across all struct fields!
 */
// local
function xaAirR3ds3Mul8P(v: unknown, defM: unknown, vt: unknown, fuel: bigint): unknown {
  if ((fuel <= 0n)) {
    return null;
  } else {
    const ins = (defM.get(v) ?? null);
    if ((ins === null)) {
      return null;
    } else {
      const op = al_str(xaAirInstOp(ins));
      const as = xaAirInstArgs(ins);
      if ((al_equal(op, "l.val.bits") &&
        (xaListLen(as) === 1n) &&
        al_eq(xaAirVOpTag(head(as)), sym("var")))) {
        return xaAirVHasFactP(xaAirVValFacts(xaAirVOpArg1(head(as)), vt), "fix");
      } else if ((al_equal(op, "l.shl") &&
        (xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))) &&
        (xaAirVOpArg1(nth(1n, as)) >= 3n))) {
        return true;
      } else if (((al_equal(op, "l.add") || al_equal(op, "l.sub")) && (xaListLen(as) === 2n))) {
        return (
          al_truthy(xaAirR3ds3OpMul8P(nth(0n, as), defM, vt, al_wrap((fuel - 1n))))
            ? xaAirR3ds3OpMul8P(nth(1n, as), defM, vt, al_wrap((fuel - 1n)))
            : null
        );
      } else {
        return null;
      }
    }
  }
}

// local
function xaAirR3ds3OpMul8P(op: unknown, defM: unknown, vt: unknown, fuel: bigint): unknown {
  const t0 = xaAirVOpTag(op);
  if (al_eq(t0, sym("var"))) {
    return xaAirR3ds3Mul8P(xaAirVOpArg1(op), defM, vt, fuel);
  } else if (al_eq(t0, sym("imm-i"))) {
    return (al_truthy(xaAirS3FixnumP(xaAirVOpArg1(op))) ? al_bool(((xaAirVOpArg1(op) & 7n) === 0n)) : null);
  } else {
    return null;
  }
}

// local
function xaAirR3ds3LenOkP(op: unknown, defM: unknown, vt: unknown): unknown {
  const t0 = xaAirVOpTag(op);
  if (al_eq(t0, sym("imm-i"))) {
    return (
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(op)))
        ? (al_bool((xaAirVOpArg1(op) >= 0n)) && al_bool((xaAirVOpArg1(op) < 72057594037927936n)))
        : null
    );
  } else if (al_eq(t0, sym("var"))) {
    const ins = (defM.get(xaAirVOpArg1(op)) ?? null);
    if ((ins === null)) {
      return null;
    } else {
      const iop = al_str(xaAirInstOp(ins));
      const as = xaAirInstArgs(ins);
      return (
        al_equal(iop, "l.load")
          ? (
            (xaListLen(as) === 3n)
              ? (
                al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type"))
                  ? (
                    al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i64")
                      ? (
                        al_eq(xaAirVOpTag(nth(1n, as)), sym("var"))
                          ? (
                            al_truthy(xaAirDpVecKindP(xaAirVValFacts(xaAirVOpArg1(nth(1n, as)), vt)))
                              ? (al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i")) && al_equal(xaAirVOpArg1(nth(2n, as)), 3n))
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
  } else {
    return null;
  }
}

/** True when `wbid` is a single-pred wrap-check block `(br (l.ult (l.add s len) len) k _)` proving `-len <= s < 0` on `wbid -> k`. */
// local
function xaAirR3ds3WrapOkP(wbid: bigint, knm: unknown, s: unknown, lenOp: unknown, blks: readonly unknown[], defM: unknown, pc: unknown): unknown {
  if ((!(al_equal((pc.get(wbid) ?? null), 1n)))) {
    return null;
  } else {
    const wblk = al_vec_ref(blks, wbid);
    const tm = xaAirBlkTerm(wblk);
    if (((tm === null) || (!(al_equal(al_str(xaAirTermOp(tm)), "br"))))) {
      return null;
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
      const ci = (
        (al_truthy(isT) && al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")))
          ? (defM.get(xaAirVOpArg1(nth(0n, tas))) ?? null)
          : null
      );
      const cas = (((!(ci === null)) && al_equal(al_str(xaAirInstOp(ci)), "l.ult")) ? xaAirInstArgs(ci) : null);
      const ai = (
        ((xaListLen(cas) === 2n) &&
          al_eq(xaAirVOpTag(nth(0n, cas)), sym("var")) &&
          al_equal(nth(1n, cas), lenOp))
          ? (defM.get(xaAirVOpArg1(nth(0n, cas))) ?? null)
          : null
      );
      const aas = (((!(ai === null)) && al_equal(al_str(xaAirInstOp(ai)), "l.add")) ? xaAirInstArgs(ai) : null);
      return (
        al_bool((xaListLen(aas) === 2n)) &&
        (
          (
            al_eq(xaAirVOpTag(nth(0n, aas)), sym("var")) &&
            (al_equal(xaAirVOpArg1(nth(0n, aas)), s) && al_equal(nth(1n, aas), lenOp))
          ) ||
          (
            al_eq(xaAirVOpTag(nth(1n, aas)), sym("var")) &&
            (al_equal(xaAirVOpArg1(nth(1n, aas)), s) && al_equal(nth(0n, aas), lenOp))
          )
        )
      );
    }
  }
}

// local
function xaAirR3ds3EdgeAdd(p: bigint, k: bigint, blks: readonly unknown[], bi: unknown, pc: unknown, defM: unknown, vt: unknown, x2s: unknown): unknown {
  const pblk = al_vec_ref(blks, p);
  const tm = xaAirBlkTerm(pblk);
  const knm = al_str(xaAirBlkName(al_vec_ref(blks, k)));
  const kpc = (pc.get(k) ?? null);
  if (((tm === null) ||
    (!(al_equal(al_str(xaAirTermOp(tm)), "br"))) ||
    (!(al_equal(kpc, 1n) || al_equal(kpc, 2n))))) {
    return x2s;
  } else {
    const tas = xaAirTermArgs(tm);
    const isT = (
      al_bool((xaListLen(tas) >= 3n)) &&
      (
        al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")) &&
        (
          al_equal(al_str(xaAirVOpArg1(nth(1n, tas))), knm) &&
          (
            al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref")) &&
            al_bool((!(al_equal(al_str(xaAirVOpArg1(nth(2n, tas))), knm))))
          )
        )
      )
    );
    const ci = (
      (al_truthy(isT) && al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")))
        ? (defM.get(xaAirVOpArg1(nth(0n, tas))) ?? null)
        : null
    );
    const cas = (((!(ci === null)) && al_equal(al_str(xaAirInstOp(ci)), "l.ult")) ? xaAirInstArgs(ci) : null);
    const s = (
      ((xaListLen(cas) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, cas)), sym("var")) &&
        al_truthy(xaAirR3ds3LenOkP(nth(1n, cas), defM, vt)))
        ? xaAirVOpArg1(nth(0n, cas))
        : null
    );
    const fbid = (
      ((!(s === null)) && al_equal(kpc, 2n))
        ? (bi.get(al_str(xaAirVOpArg1(nth(2n, tas)))) ?? null)
        : null
    );
    const edgeOk = (
      (!(s === null))
        ? (
          al_equal(kpc, 1n)
            ? true
            : ((!(fbid === null)) ? xaAirR3ds3WrapOkP(fbid, knm, s, nth(1n, cas), blks, defM, pc) : null)
        )
        : null
    );
    const si = (al_truthy(edgeOk) ? (defM.get(s) ?? null) : null);
    const sas = (((!(si === null)) && al_equal(al_str(xaAirInstOp(si)), "l.sar")) ? xaAirInstArgs(si) : null);
    const x = (
      ((xaListLen(sas) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, sas)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, sas)), sym("imm-i")) &&
        al_equal(xaAirVOpArg1(nth(1n, sas)), 3n) &&
        al_truthy(xaAirR3ds3Mul8P(xaAirVOpArg1(nth(0n, sas)), defM, vt, 5n)))
        ? xaAirVOpArg1(nth(0n, sas))
        : null
    );
    if ((x === null)) {
      return x2s;
    } else {
      return mapPut(x2s, x, s);
    }
  }
}

// local
function xaAirR3ds3RwIs(iv: readonly unknown[], i: bigint, n: bigint, x2s: unknown, defM: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return cons((al_truthy(chg) ? xaAirListToVec(reverse(acc)) : iv), chg);
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    const ai = (
      (al_equal(op, "l.sar") &&
        pairp(ds) &&
        (tail(ds) === null) &&
        (xaAirInstFacts(ins) === null) &&
        (xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
        al_equal(xaAirVOpArg1(nth(1n, as)), 3n))
        ? (defM.get(xaAirVOpArg1(nth(0n, as))) ?? null)
        : null
    );
    const aas = (
      ((!(ai === null)) &&
        al_equal(al_str(xaAirInstOp(ai)), "l.add") &&
        (xaListLen(xaAirInstArgs(ai)) === 2n))
        ? xaAirInstArgs(ai)
        : null
    );
    const hit = ((aas === null) ? null : ((al_eq(xaAirVOpTag(nth(0n, aas)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, aas)), sym("imm-i")) &&
      x2s.has(xaAirVOpArg1(nth(0n, aas))) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, aas)))) &&
      ((xaAirVOpArg1(nth(1n, aas)) & 7n) === 0n) &&
      (xaAirVOpArg1(nth(1n, aas)) >= -1024n) &&
      (xaAirVOpArg1(nth(1n, aas)) <= 1024n)) ? cons((x2s.get(xaAirVOpArg1(nth(0n, aas))) ?? null), al_div(xaAirVOpArg1(nth(1n, aas)), 8n)) : ((al_eq(xaAirVOpTag(nth(1n, aas)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(0n, aas)), sym("imm-i")) &&
      x2s.has(xaAirVOpArg1(nth(1n, aas))) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(0n, aas)))) &&
      ((xaAirVOpArg1(nth(0n, aas)) & 7n) === 0n) &&
      (xaAirVOpArg1(nth(0n, aas)) >= -1024n) &&
      (xaAirVOpArg1(nth(0n, aas)) <= 1024n)) ? cons((x2s.get(xaAirVOpArg1(nth(1n, aas))) ?? null), al_div(xaAirVOpArg1(nth(0n, aas)), 8n)) : null)));
    if ((hit === null)) {
      return xaAirR3ds3RwIs(iv, al_wrap((i + 1n)), n, x2s, defM, cons(ins, acc), chg);
    } else {
      return xaAirR3ds3RwIs(iv, al_wrap((i + 1n)), n, x2s, defM, cons(
        xaAirMkInst(
          ds,
          "l.add",
          [[sym("var"), head(hit)], [sym("imm-i"), tail(hit)]],
          null,
          xaAirInstSrc(ins),
          xaAirInstAttrs(ins)
        ),
        acc
      ), true);
    }
  }
}

// local
function xaAirR3ds3Push(ks: unknown, p: bigint, blks: readonly unknown[], bi: unknown, pc: unknown, defM: unknown, vt: unknown, x2s: unknown, wl: unknown): unknown {
  if ((ks === null)) {
    return wl;
  } else {
    const k = head(ks);
    const m1 = xaAirR3ds3EdgeAdd(p, k, blks, bi, pc, defM, vt, x2s);
    return xaAirR3ds3Push(tail(ks), p, blks, bi, pc, defM, vt, x2s, cons(cons(k, m1), wl));
  }
}

// local
function xaAirR3ds3Dfs(wl: unknown, blks: readonly unknown[], kids: unknown, bi: unknown, pc: unknown, defM: unknown, vt: unknown, edits: unknown, chg: unknown): unknown {
  if ((wl === null)) {
    return cons(edits, chg);
  } else {
    const e = head(wl);
    const b = head(e);
    const x2s = tail(e);
    const blk = al_vec_ref(blks, b);
    const iv = xaAirBlkInsts(blk);
    const r = (
      (al_len(x2s) === 0n)
        ? cons(iv, null)
        : xaAirR3ds3RwIs(iv, 0n, al_len(iv), x2s, defM, null, null)
    );
    const ed1 = (
      al_truthy(tail(r))
        ? mapPut(edits, b, xaAirMkBlk(
          b,
          xaAirBlkName(blk),
          xaAirBlkParams(blk),
          head(r),
          xaAirBlkTerm(blk),
          xaAirBlkAttrs(blk)
        ))
        : edits
    );
    return xaAirR3ds3Dfs(xaAirR3ds3Push((kids.get(b) ?? null), b, blks, bi, pc, defM, vt, x2s, tail(wl)), blks, kids, bi, pc, defM, vt, ed1, (al_truthy(chg) ? chg : tail(r)));
  }
}

// local
function xaAirR3ds3NoCallsIs(iv: readonly unknown[], i: bigint, n: bigint): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const op = al_str(xaAirInstOp(al_vec_ref(iv, i)));
    if ((al_equal(op, "call") || al_equal(op, "call.u") || al_equal(op, "call.ind"))) {
      return null;
    } else {
      return xaAirR3ds3NoCallsIs(iv, al_wrap((i + 1n)), n);
    }
  }
}

// local
function xaAirR3ds3NoCallsBlks(blks: readonly unknown[], b: bigint, nb: bigint): unknown {
  if ((b >= nb)) {
    return true;
  } else {
    const iv = xaAirBlkInsts(al_vec_ref(blks, b));
    if (al_truthy(xaAirR3ds3NoCallsIs(iv, 0n, al_len(iv)))) {
      return xaAirR3ds3NoCallsBlks(blks, al_wrap((b + 1n)), nb);
    } else {
      return null;
    }
  }
}

export function xaAirOptR3DomSar3Fn(fn: unknown): unknown {
  const blks = xaAirFnBlocks(fn);
  const nb = al_len(blks);
  const at = xaAirFnAttrs(fn);
  if (((!al_truthy(xaAirOptLoopEnabledP(fn))) ||
    al_truthy(xaAirVHasAttrP(at, "wproof-body")) ||
    (nb < 3n) ||
    (!(al_truthy(xaAirR3ds3NoCallsBlks(blks, 0n, nb)))))) {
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
      const pc = xaAirOptLDpPredCounts(blks, 0n, nb, bi, new Map());
      const kids = xaAirR3icBuildKids(1n, nb, idom, new Map());
      const defM = nth(0n, xaAirR1ScanBlks(blks, 0n, nb, new Map(), new Map(), new Map(), new Map()));
      const r = xaAirR3ds3Dfs([cons(0n, new Map())], blks, kids, bi, pc, defM, vt, new Map(), null);
      if ((!al_truthy(tail(r)))) {
        return fn;
      } else {
        return xaAirOptLFnCore(xaAirOptRebuildFn(fn, xaAirR2ApplyEdits(blks, 0n, nb, head(r), null)));
      }
    }
  }
}

// local
function xaAirR3wcLimKey(lim: unknown, lenM: unknown): unknown {
  if ((al_eq(xaAirVOpTag(lim), sym("var")) && lenM.has(xaAirVOpArg1(lim)))) {
    return ("v:" + xaAirVOpArg1(lim));
  } else if ((al_eq(xaAirVOpTag(lim), sym("imm-i")) &&
    al_truthy(xaAirS3FixnumP(xaAirVOpArg1(lim))) &&
    (xaAirVOpArg1(lim) > 0n) &&
    (xaAirVOpArg1(lim) < 72057594037927936n))) {
    return ("i:" + numberToString(xaAirVOpArg1(lim)));
  } else {
    return null;
  }
}

/** Match wrap-diamond starting at block `b`: returns `(list key jid jnm p0 wid)` or nil. */
// local
function xaAirR3wcMatch(b: bigint, blocks: unknown, blkidx: unknown, predCnt: unknown, defM: unknown, lenM: unknown, instTgts: unknown): unknown {
  const blk = al_vec_ref(blocks, b);
  const tm = xaAirBlkTerm(blk);
  if (((tm === null) ||
    (!(al_equal(al_str(xaAirTermOp(tm)), "br"))) ||
    (!(xaAirTermAttrs(tm) === null)))) {
    return null;
  } else {
    const tas = xaAirTermArgs(tm);
    if (((xaListLen(tas) < 3n) ||
      (!(al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")))) ||
      (!(al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")))) ||
      (!(al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref")))) ||
      (!(nth(2n, nth(2n, tas)) === null)))) {
      return null;
    } else {
      const ci = (defM.get(xaAirVOpArg1(nth(0n, tas))) ?? null);
      const cas = (((!(ci === null)) && al_equal(al_str(xaAirInstOp(ci)), "l.ult")) ? xaAirInstArgs(ci) : null);
      const jnm = al_str(xaAirVOpArg1(nth(1n, tas)));
      const wnm = al_str(xaAirVOpArg1(nth(2n, tas)));
      const jid = (blkidx.get(jnm) ?? null);
      const wid = (blkidx.get(wnm) ?? null);
      const jas = nth(2n, nth(1n, tas));
      if (((jid === null) ||
        (wid === null) ||
        (jid === b) ||
        (wid === b) ||
        (jid === wid) ||
        (!(xaListLen(cas) === 2n)) ||
        (!(al_eq(xaAirVOpTag(nth(0n, cas)), sym("var")))) ||
        (!pairp(jas)) ||
        pairp(tail(jas)) ||
        (!(al_equal(head(jas), nth(0n, cas)))) ||
        (!(al_equal((predCnt.get(wid) ?? null), 1n))) ||
        instTgts.has(wnm) ||
        instTgts.has(jnm))) {
        return null;
      } else {
        const idx = xaAirVOpArg1(nth(0n, cas));
        const lim = nth(1n, cas);
        const lk = xaAirR3wcLimKey(lim, lenM);
        const wblk = al_vec_ref(blocks, wid);
        const wis = xaAirBlkInsts(wblk);
        const wtm = xaAirBlkTerm(wblk);
        const jblk = al_vec_ref(blocks, jid);
        const jps = xaAirBlkParams(jblk);
        const jat = xaAirBlkAttrs(jblk);
        const wat = xaAirBlkAttrs(wblk);
        if (((lk === null) ||
          (jid === 0n) ||
          al_truthy(xaAirVHasAttrP(wat, "handler")) ||
          al_truthy(xaAirVHasAttrP(wat, "loop-header")) ||
          al_truthy(xaAirVHasAttrP(jat, "handler")) ||
          al_truthy(xaAirVHasAttrP(jat, "loop-header")) ||
          (!(xaAirBlkParams(wblk) === null)) ||
          (!(al_len(wis) === 2n)) ||
          (wtm === null) ||
          (!(al_equal(al_str(xaAirTermOp(wtm)), "br"))) ||
          (!(xaAirTermAttrs(wtm) === null)) ||
          (!pairp(jps)) ||
          pairp(tail(jps)) ||
          (!(al_equal(al_str(xaAirVParamType(head(jps))), "i64"))))) {
          return null;
        } else {
          const wi0 = al_vec_ref(wis, 0n);
          const wi1 = al_vec_ref(wis, 1n);
          const wa0 = xaAirInstArgs(wi0);
          const wa1 = xaAirInstArgs(wi1);
          const wd0 = xaAirInstDsts(wi0);
          const wd1 = xaAirInstDsts(wi1);
          const wtas = xaAirTermArgs(wtm);
          const wOk = (
            al_equal(al_str(xaAirInstOp(wi0)), "l.add")
              ? (
                pairp(wd0)
                  ? (
                    (tail(wd0) === null)
                      ? (
                        (xaListLen(wa0) === 2n)
                          ? (
                            ((al_equal(nth(0n, wa0), nth(0n, cas)) && al_equal(nth(1n, wa0), lim)) ||
                              (al_equal(nth(1n, wa0), nth(0n, cas)) && al_equal(nth(0n, wa0), lim)))
                              ? (
                                al_equal(al_str(xaAirInstOp(wi1)), "l.ult")
                                  ? (
                                    pairp(wd1)
                                      ? (
                                        (tail(wd1) === null)
                                          ? (
                                            (xaListLen(wa1) === 2n)
                                              ? (
                                                al_eq(xaAirVOpTag(nth(0n, wa1)), sym("var"))
                                                  ? (
                                                    al_equal(xaAirVOpArg1(nth(0n, wa1)), xaAirVDstName(head(wd0)))
                                                      ? (
                                                        al_equal(nth(1n, wa1), lim)
                                                          ? (
                                                            (xaListLen(wtas) >= 3n)
                                                              ? (
                                                                al_eq(xaAirVOpTag(nth(0n, wtas)), sym("var"))
                                                                  ? (
                                                                    al_equal(xaAirVOpArg1(nth(0n, wtas)), xaAirVDstName(head(wd1)))
                                                                      ? (
                                                                        al_eq(xaAirVOpTag(nth(1n, wtas)), sym("blk-ref"))
                                                                          ? (
                                                                            al_equal(al_str(xaAirVOpArg1(nth(1n, wtas))), jnm)
                                                                              ? (
                                                                                pairp(nth(2n, nth(1n, wtas)))
                                                                                  ? (
                                                                                    (tail(nth(2n, nth(1n, wtas))) === null)
                                                                                      ? (
                                                                                        al_eq(xaAirVOpTag(head(nth(2n, nth(1n, wtas)))), sym("var"))
                                                                                          ? (
                                                                                            al_equal(xaAirVOpArg1(head(nth(2n, nth(1n, wtas)))), xaAirVDstName(head(wd0)))
                                                                                              ? (
                                                                                                al_eq(xaAirVOpTag(nth(2n, wtas)), sym("blk-ref"))
                                                                                                  ? (() => {
                                                                                                    const tbid = (blkidx.get(al_str(xaAirVOpArg1(nth(2n, wtas)))) ?? null);
                                                                                                    return ((!(tbid === null)) ? xaAirR2rlColdTrapP(al_vec_ref(blocks, tbid)) : null);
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
          if (al_truthy(wOk)) {
            return [xaAirR3lpPairKey(idx, lk), jid, jnm, xaAirVParamName(head(jps)), wid];
          } else {
            return null;
          }
        }
      }
    }
  }
}

/** RPO dominator walk recording `key -> p0` at `J` and rewriting any dominated duplicate wrap diamond `B2` to `(jump (J2 p0))`! */
// local
function xaAirR3wcWalk(rpo: unknown, blocks: unknown, blkidx: unknown, idom: unknown, predCnt: unknown, defM: unknown, lenM: unknown, instTgts: unknown, jInM: unknown, exM: unknown, edits: unknown, chg: unknown): unknown {
  if ((rpo === null)) {
    return cons(edits, chg);
  } else {
    const b = head(rpo);
    const blk = al_vec_ref(blocks, b);
    const isH = al_or(
      xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler"),
      () => al_bool(instTgts.has(al_str(xaAirBlkName(blk))))
    );
    const pid = (((b === 0n) || al_truthy(isH)) ? null : (idom.get(b) ?? null));
    const wm0 = (
      (pid === null)
        ? new Map()
        : (() => {
          const s = (exM.get(pid) ?? null);
          if ((s === null)) {
            return new Map();
          } else {
            return s;
          }
        })()
    );
    const jadd = (jInM.get(b) ?? null);
    const wm = ((jadd === null) ? wm0 : mapPut(wm0, head(jadd), tail(jadd)));
    const m = (al_truthy(isH) ? null : xaAirR3wcMatch(b, blocks, blkidx, predCnt, defM, lenM, instTgts));
    if ((m === null)) {
      return xaAirR3wcWalk(tail(rpo), blocks, blkidx, idom, predCnt, defM, lenM, instTgts, jInM, mapPut(exM, b, wm), edits, chg);
    } else if (wm.has(nth(0n, m))) {
      const p0 = (wm.get(nth(0n, m)) ?? null);
      const jnm = nth(2n, m);
      const tm = xaAirBlkTerm(blk);
      const nbk = xaAirMkBlk(
        b,
        xaAirBlkName(blk),
        xaAirBlkParams(blk),
        xaAirBlkInsts(blk),
        xaAirMkTerm("jump", [[sym("blk-ref"), jnm, [[sym("var"), p0]]]], xaAirTermSrc(tm), null),
        xaAirBlkAttrs(blk)
      );
      return xaAirR3wcWalk(tail(rpo), blocks, blkidx, idom, predCnt, defM, lenM, instTgts, jInM, mapPut(exM, b, wm), mapPut(edits, b, nbk), true);
    } else {
      const j1 = (
        al_equal((predCnt.get(nth(1n, m)) ?? null), 2n)
          ? mapPut(jInM, nth(1n, m), cons(nth(0n, m), nth(3n, m)))
          : jInM
      );
      return xaAirR3wcWalk(tail(rpo), blocks, blkidx, idom, predCnt, defM, lenM, instTgts, j1, mapPut(exM, b, wm), edits, chg);
    }
  }
}

export function xaAirOptR3WrapCseFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    const blocks = xaAirFnBlocks(fn);
    const nb = al_len(blocks);
    if ((nb < 5n)) {
      return fn;
    } else {
      const bi = xaAirFnBlkidx(fn);
      const vt = xaAirFnValtbl(fn);
      const pri = xaAirOptBlksPri(blocks, bi);
      if ((!(xaListLen(nth(1n, pri)) === nb))) {
        return fn;
      } else {
        const lenM = xaAirBpObjlenDefBlk(blocks, 0n, nb, vt, new Map());
        const defM = nth(0n, xaAirR1ScanBlks(blocks, 0n, nb, new Map(), new Map(), new Map(), new Map()));
        const pc = xaAirOptLDpPredCounts(blocks, 0n, nb, bi, new Map());
        const it = xaAirDbpInstTgtsBlks(blocks, 0n, nb, new Map());
        const wr = xaAirR3wcWalk(nth(1n, pri), blocks, bi, nth(2n, pri), pc, defM, lenM, it, new Map(), new Map(), new Map(), null);
        if ((!al_truthy(tail(wr)))) {
          return fn;
        } else {
          return xaAirOptLFnCore(xaAirOptRebuildFn(fn, xaAirR2ApplyEdits(blocks, 0n, nb, head(wr), null)));
        }
      }
    }
  }
}

/** SLP load-pairing helpers (relocated from `xa_air_lower_h2l` to keep it < 3000 LOC). */
export function xaAirR2vF64LimScan(fs: unknown, ln: bigint, hasK: unknown): bigint {
  if ((fs === null)) {
    if ((al_truthy(hasK) && (ln > 0n))) {
      return al_wrap((11n + al_wrap((8n * ln))));
    } else {
      return -1n;
    }
  } else {
    const f = head(fs);
    if ((pairp(f) &&
      al_equal(al_str(head(f)), "len-is") &&
      pairp(tail(f)) &&
      numberp(head(tail(f))) &&
      al_truthy(xaAirS3FixnumP(head(tail(f)))))) {
      return xaAirR2vF64LimScan(tail(fs), head(tail(f)), hasK);
    } else if ((pairp(f) &&
      al_equal(al_str(head(f)), "kind") &&
      pairp(tail(f)) &&
      al_equal(al_str(head(tail(f))), "f64-vec"))) {
      return xaAirR2vF64LimScan(tail(fs), ln, true);
    } else {
      return xaAirR2vF64LimScan(tail(fs), ln, hasK);
    }
  }
}

// local
function xaAirR2vNoStoreP(insts: readonly unknown[], i: bigint, end: bigint, base: unknown, blim: bigint): unknown {
  if ((i >= end)) {
    return true;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const ok = al_or(
      xaAirR2vRoPureP(op),
      () => (
        (blim > 0n)
          ? (
            al_equal(op, "l.load")
              ? (
                (xaListLen(as) === 3n)
                  ? (
                    al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type"))
                      ? (
                        al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "f64")
                          ? (
                            al_eq(xaAirVOpTag(nth(1n, as)), sym("var"))
                              ? (
                                al_equal(xaAirVOpArg1(nth(1n, as)), base)
                                  ? (
                                    al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i"))
                                      ? (
                                        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(2n, as))))
                                          ? (
                                            al_bool((xaAirVOpArg1(nth(2n, as)) >= 11n)) &&
                                            al_bool((al_wrap((xaAirVOpArg1(nth(2n, as)) + 8n)) <= blim))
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
    );
    if (al_truthy(ok)) {
      return xaAirR2vNoStoreP(insts, al_wrap((i + 1n)), end, base, blim);
    } else {
      return null;
    }
  }
}

export function xaAirR2vBuildLdMaps(ks: unknown, wantLd: unknown, posM: unknown, insts: unknown, vt: unknown, p0M: unknown, p1M: unknown): unknown {
  if ((ks === null)) {
    return cons(p0M, p1M);
  } else {
    const pr = (wantLd.get(head(ks)) ?? null);
    const p0 = head(pr);
    const p1 = tail(pr);
    const i0 = (posM.get(p0) ?? null);
    const i1 = (posM.get(p1) ?? null);
    const a0 = ((i0 === null) ? null : xaAirInstArgs(al_vec_ref(insts, i0)));
    const base = ((a0 === null) ? "" : xaAirVOpArg1(nth(1n, a0)));
    const d0 = ((a0 === null) ? -1n : xaAirVOpArg1(nth(2n, a0)));
    const blim0 = ((a0 === null) ? -1n : xaAirR2vF64LimScan(xaAirVValFacts(base, vt), -1n, null));
    const blim = (((blim0 > 0n) && (d0 >= 11n) && (al_wrap((d0 + 16n)) <= blim0)) ? blim0 : -1n);
    const ok = (
      (!(i0 === null))
        ? (
          (!(i1 === null))
            ? (
              (i0 < i1)
                ? (
                  (!p0M.has(p0))
                    ? (
                      (!p1M.has(p0))
                        ? (
                          (!p0M.has(p1))
                            ? ((!p1M.has(p1)) ? xaAirR2vNoStoreP(insts, al_wrap((i0 + 1n)), i1, base, blim) : null)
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
    return xaAirR2vBuildLdMaps(tail(ks), wantLd, posM, insts, vt, (al_truthy(ok) ? mapPut(p0M, p0, p1) : p0M), (al_truthy(ok) ? mapPut(p1M, p1, true) : p1M));
  }
}

// local
function xaAirR3i32OpOkP(op: unknown, pnm: unknown, defM: unknown, vt: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(op), sym("var"))))) {
    return null;
  } else if (al_equal(xaAirVOpArg1(op), pnm)) {
    return true;
  } else {
    const vn = xaAirVOpArg1(op);
    const fs = xaAirVValFacts(vn, vt);
    const rg = (al_truthy(xaAirOptTagsHasP(fs, "fix")) ? xaAirOptBwRangeFact(fs) : null);
    if (((!(rg === null)) &&
      al_truthy(xaAirS3FixnumP(head(rg))) &&
      al_truthy(xaAirS3FixnumP(tail(rg))) &&
      (head(rg) >= -2147483648n) &&
      (tail(rg) <= 2147483647n))) {
      return true;
    } else {
      const ins = (defM.get(vn) ?? null);
      if ((ins === null)) {
        return null;
      } else {
        const iop = al_str(xaAirInstOp(ins));
        const ias = xaAirInstArgs(ins);
        if ((al_equal(iop, "h.const") &&
          pairp(ias) &&
          al_eq(xaAirVOpTag(head(ias)), sym("imm-i")) &&
          al_truthy(xaAirS3FixnumP(xaAirVOpArg1(head(ias)))) &&
          (xaAirVOpArg1(head(ias)) >= -2147483648n) &&
          (xaAirVOpArg1(head(ias)) <= 2147483647n))) {
          return true;
        } else if ((al_equal(iop, "l.fix.word") &&
          pairp(ias) &&
          al_eq(xaAirVOpTag(head(ias)), sym("imm-i")) &&
          al_truthy(xaAirS3FixnumP(xaAirVOpArg1(head(ias)))) &&
          ((xaAirVOpArg1(head(ias)) & 7n) === 0n) &&
          (al_div(xaAirVOpArg1(head(ias)), 8n) >= -2147483648n) &&
          (al_div(xaAirVOpArg1(head(ias)), 8n) <= 2147483647n))) {
          return true;
        } else if ((al_equal(iop, "l.fix.word") && pairp(ias) && al_eq(xaAirVOpTag(head(ias)), sym("var")))) {
          const sins = (defM.get(xaAirVOpArg1(head(ias))) ?? null);
          const sas = (
            ((!(sins === null)) && al_equal(al_str(xaAirInstOp(sins)), "l.shl"))
              ? xaAirInstArgs(sins)
              : null
          );
          const xins = (
            ((xaListLen(sas) === 2n) &&
              al_eq(xaAirVOpTag(nth(0n, sas)), sym("var")) &&
              al_eq(xaAirVOpTag(nth(1n, sas)), sym("imm-i")) &&
              al_equal(xaAirVOpArg1(nth(1n, sas)), 3n))
              ? (defM.get(xaAirVOpArg1(nth(0n, sas))) ?? null)
              : null
          );
          return (
            (!(xins === null))
              ? (
                al_equal(al_str(xaAirInstOp(xins)), "l.sext")
                  ? (
                    (xaListLen(xaAirInstArgs(xins)) === 2n)
                      ? (
                        al_eq(xaAirVOpTag(nth(1n, xaAirInstArgs(xins))), sym("var"))
                          ? (() => {
                            const st = al_str(xaAirVValType(xaAirVOpArg1(nth(1n, xaAirInstArgs(xins))), vt));
                            return (al_equal(st, "i32") || (al_equal(st, "i16") || al_equal(st, "i8")));
                          })()
                          : null
                      )
                      : null
                  )
                  : null
              )
              : null
          );
        } else {
          return null;
        }
      }
    }
  }
}

// local
function xaAirR3i32AllEdsOk(eds: unknown, pnm: unknown, defM: unknown, vt: unknown): unknown {
  if ((eds === null)) {
    return true;
  } else if (al_truthy(xaAirR3i32OpOkP(tail(head(eds)), pnm, defM, vt))) {
    return xaAirR3i32AllEdsOk(tail(eds), pnm, defM, vt);
  } else {
    return null;
  }
}

// local
function xaAirR3i32RwParams(ps: unknown, pos: bigint, hname: unknown, blocks: readonly unknown[], defM: unknown, vt: unknown, acc: unknown, chg: unknown): unknown {
  if ((ps === null)) {
    return cons(reverse(acc), chg);
  } else {
    const p = head(ps);
    const pn = xaAirVParamName(p);
    const pt = al_str(xaAirVParamType(p));
    const fs = xaAirVParamFacts(p);
    const need = (
      al_equal(pt, "val")
        ? (al_truthy(xaAirVHasFactP(fs, "fix")) ? al_bool((xaAirOptBwRangeFact(fs) === null)) : null)
        : null
    );
    const eds = (al_truthy(need) ? xaAirUivInEdges(blocks, 0n, al_len(blocks), hname, pos, null) : null);
    const ok = (al_truthy(need) ? (pairp(eds) ? xaAirR3i32AllEdsOk(eds, pn, defM, vt) : null) : null);
    const np = (al_truthy(ok) ? [pn, xaAirVParamType(p), cons(["range", -2147483648n, 2147483647n], fs)] : p);
    return xaAirR3i32RwParams(tail(ps), al_wrap((pos + 1n)), hname, blocks, defM, vt, cons(np, acc), (al_truthy(chg) ? chg : ok));
  }
}

// local
function xaAirR3i32Blks(blocks: readonly unknown[], b: bigint, nb: bigint, instTgts: unknown, defM: unknown, vt: unknown, acc: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return cons(xaAirListToVec(reverse(acc)), chg);
  } else {
    const blk = al_vec_ref(blocks, b);
    const at = xaAirBlkAttrs(blk);
    const bn = al_str(xaAirBlkName(blk));
    if (((b > 0n) &&
      al_truthy(xaAirVHasAttrP(at, "loop-header")) &&
      (!(al_truthy(xaAirVHasAttrP(at, "handler")))) &&
      (!instTgts.has(bn)) &&
      pairp(xaAirBlkParams(blk)))) {
      const pr = xaAirR3i32RwParams(xaAirBlkParams(blk), 0n, bn, blocks, defM, vt, null, null);
      const nbk = (
        al_truthy(tail(pr))
          ? xaAirMkBlk(b, xaAirBlkName(blk), head(pr), xaAirBlkInsts(blk), xaAirBlkTerm(blk), at)
          : blk
      );
      return xaAirR3i32Blks(blocks, al_wrap((b + 1n)), nb, instTgts, defM, vt, cons(nbk, acc), (al_truthy(chg) ? chg : tail(pr)));
    } else {
      return xaAirR3i32Blks(blocks, al_wrap((b + 1n)), nb, instTgts, defM, vt, cons(blk, acc), chg);
    }
  }
}

export function xaAirOptR3FixI32ParamFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    const blocks = xaAirFnBlocks(fn);
    const nb = al_len(blocks);
    if ((nb < 2n)) {
      return fn;
    } else {
      const vt = xaAirFnValtbl(fn);
      const it = xaAirDbpInstTgtsBlks(blocks, 0n, nb, new Map());
      const defM = nth(0n, xaAirR1ScanBlks(blocks, 0n, nb, new Map(), new Map(), new Map(), new Map()));
      const r = xaAirR3i32Blks(blocks, 0n, nb, it, defM, vt, null, null);
      if (al_truthy(tail(r))) {
        return xaAirOptRebuildFn(fn, head(r));
      } else {
        return fn;
      }
    }
  }
}

/** Relocated from `xa_comp_rec_ty` to keep it < 3000 LOC. */
export function xaAirR1ShlImmAddP(op: unknown, as: unknown, ctx: unknown): unknown {
  return (
    (al_equal(op, "l.add") || al_equal(op, "l.sub"))
      ? (
        (xaListLen(as) === 2n)
          ? (() => {
            const a0 = nth(0n, as);
            const a1 = nth(1n, as);
            const swp = (
              al_equal(op, "l.add") &&
              (al_eq(xaAirVOpTag(a0), sym("imm-i")) && al_eq(xaAirVOpTag(a1), sym("var")))
            );
            const vo = (al_truthy(swp) ? a1 : a0);
            const io = (al_truthy(swp) ? a0 : a1);
            return (
              al_eq(xaAirVOpTag(vo), sym("var"))
                ? (
                  al_eq(xaAirVOpTag(io), sym("imm-i"))
                    ? (
                      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(io)))
                        ? (
                          ((xaAirVOpArg1(io) & 7n) === 0n)
                            ? (() => {
                              const di = ((al_vec_ref(ctx, 0n)).get(xaAirVOpArg1(vo)) ?? null);
                              return (
                                (!(di === null))
                                  ? (
                                    al_equal(al_str(xaAirInstOp(di)), "l.shl")
                                      ? (
                                        (xaListLen(xaAirInstArgs(di)) === 2n)
                                          ? (
                                            al_eq(xaAirVOpTag(nth(0n, xaAirInstArgs(di))), sym("var"))
                                              ? (
                                                al_eq(xaAirVOpTag(nth(1n, xaAirInstArgs(di))), sym("imm-i"))
                                                  ? (
                                                    al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, xaAirInstArgs(di)))))
                                                      ? (() => {
                                                        const s = xaAirVOpArg1(nth(1n, xaAirInstArgs(di)));
                                                        const wx = xaAirR1OpSw(nth(0n, xaAirInstArgs(di)), al_vec_ref(ctx, 1n));
                                                        return (al_bool((s >= 3n)) && (al_bool((s <= 12n)) && al_bool((al_wrap((wx + s)) <= 62n))));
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
          })()
          : null
      )
      : null
  );
}

/** Recursively mark any `imm-sym` (including inside `blk-ref` args and `sw-arm` targets) as address-taken. */
// local
function xaAirR3ip32CollectOps(ops: unknown, fnm: unknown, badM: unknown): unknown {
  return xaAirR3lpMarkSyms(ops, badM);
}

// local
function xaAirR3ip32ScanInsts(iv: readonly unknown[], i: bigint, n: bigint, defM: unknown, vt: unknown, callsM: unknown, badM: unknown): unknown {
  if ((i >= n)) {
    return cons(callsM, badM);
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    if (((al_equal(op, "call") || al_equal(op, "call.u")) &&
      pairp(as) &&
      al_eq(xaAirVOpTag(head(as)), sym("imm-sym")))) {
      const cnm = al_str(xaAirVOpArg1(head(as)));
      const b1 = xaAirR3ip32CollectOps(tail(as), cnm, badM);
      const c1 = mapPut(callsM, cnm, cons([tail(as), defM, vt], (callsM.get(cnm) ?? null)));
      return xaAirR3ip32ScanInsts(iv, al_wrap((i + 1n)), n, defM, vt, c1, b1);
    } else {
      return xaAirR3ip32ScanInsts(iv, al_wrap((i + 1n)), n, defM, vt, callsM, xaAirR3ip32CollectOps(as, "", badM));
    }
  }
}

// local
function xaAirR3ip32ScanBlks(blocks: readonly unknown[], b: bigint, nb: bigint, defM: unknown, vt: unknown, callsM: unknown, badM: unknown): unknown {
  if ((b >= nb)) {
    return cons(callsM, badM);
  } else {
    const blk = al_vec_ref(blocks, b);
    const iv = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const r1 = xaAirR3ip32ScanInsts(iv, 0n, al_len(iv), defM, vt, callsM, badM);
    const cm1 = head(r1);
    const bm1 = tail(r1);
    if ((tm === null)) {
      return xaAirR3ip32ScanBlks(blocks, al_wrap((b + 1n)), nb, defM, vt, cm1, bm1);
    } else {
      const top = al_str(xaAirTermOp(tm));
      const tas = xaAirTermArgs(tm);
      if (((al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) &&
        pairp(tas) &&
        al_eq(xaAirVOpTag(head(tas)), sym("imm-sym")))) {
        const cnm = al_str(xaAirVOpArg1(head(tas)));
        const bm2 = xaAirR3ip32CollectOps(tail(tas), cnm, bm1);
        const cm2 = mapPut(cm1, cnm, cons([tail(tas), defM, vt], (cm1.get(cnm) ?? null)));
        return xaAirR3ip32ScanBlks(blocks, al_wrap((b + 1n)), nb, defM, vt, cm2, bm2);
      } else {
        return xaAirR3ip32ScanBlks(blocks, al_wrap((b + 1n)), nb, defM, vt, cm1, xaAirR3ip32CollectOps(tas, "", bm1));
      }
    }
  }
}

// local
function xaAirR3ip32ScanFns(fns: unknown, deadM: unknown, callsM: unknown, badM: unknown): unknown {
  if ((fns === null)) {
    return cons(callsM, badM);
  } else {
    const fn = head(fns);
    const nm = xaAirFnName(fn);
    if (deadM.has(nm)) {
      return xaAirR3ip32ScanFns(tail(fns), deadM, callsM, badM);
    } else {
      const blocks = xaAirFnBlocks(fn);
      const nb = al_len(blocks);
      const defM = nth(0n, xaAirR1ScanBlks(blocks, 0n, nb, new Map(), new Map(), new Map(), new Map()));
      const r = xaAirR3ip32ScanBlks(blocks, 0n, nb, defM, xaAirFnValtbl(fn), callsM, badM);
      return xaAirR3ip32ScanFns(tail(fns), deadM, head(r), tail(r));
    }
  }
}

// local
function xaAirR3ip32SitesOk(sites: unknown, pos: bigint, np: bigint): unknown {
  if ((sites === null)) {
    return true;
  } else {
    const s = head(sites);
    const cargs = nth(0n, s);
    if (((xaListLen(cargs) === np) &&
      al_truthy(xaAirR3i32OpOkP(nth(pos, cargs), "", nth(1n, s), nth(2n, s))))) {
      return xaAirR3ip32SitesOk(tail(sites), pos, np);
    } else {
      return null;
    }
  }
}

// local
function xaAirR3ip32RwPs(ps: unknown, pos: bigint, np: bigint, b0name: unknown, blocks: readonly unknown[], sites: unknown, defM: unknown, vt: unknown, acc: unknown, chg: unknown): unknown {
  if ((ps === null)) {
    return cons(reverse(acc), chg);
  } else {
    const p = head(ps);
    const pn = xaAirVParamName(p);
    const pt = al_str(xaAirVParamType(p));
    const fs = xaAirVParamFacts(p);
    const need = (
      al_equal(pt, "val")
        ? (al_truthy(xaAirVHasFactP(fs, "fix")) ? al_bool((xaAirOptBwRangeFact(fs) === null)) : null)
        : null
    );
    const eds = (al_truthy(need) ? xaAirUivInEdges(blocks, 0n, al_len(blocks), b0name, pos, null) : null);
    const ok = (
      al_truthy(need)
        ? (
          al_truthy(xaAirR3ip32SitesOk(sites, pos, np))
            ? ((eds === null) ? true : xaAirR3i32AllEdsOk(eds, pn, defM, vt))
            : null
        )
        : null
    );
    const np1 = (al_truthy(ok) ? [pn, xaAirVParamType(p), cons(["range", -2147483648n, 2147483647n], fs)] : p);
    return xaAirR3ip32RwPs(tail(ps), al_wrap((pos + 1n)), np, b0name, blocks, sites, defM, vt, cons(np1, acc), (al_truthy(chg) ? chg : ok));
  }
}

// local
function xaAirR3ip32ApplyFns(fns: unknown, ptwM: unknown, callsM: unknown, badM: unknown, acc: unknown, chg: unknown): unknown {
  if ((fns === null)) {
    return cons(reverse(acc), chg);
  } else {
    const fn = head(fns);
    const nm = xaAirFnName(fn);
    const at = xaAirFnAttrs(fn);
    const sites = (callsM.get(nm) ?? null);
    const ok0 = (
      ptwM.has(nm)
        ? (
          al_truthy(xaAirOptLoopEnabledP(fn))
            ? (
              pairp(sites) &&
              (
                al_bool((!badM.has(nm))) &&
                (
                  al_bool((!(al_truthy(xaAirVHasAttrP(at, "entry"))))) &&
                  (
                    al_bool((!(al_truthy(xaAirVHasAttrP(at, "ffi-export"))))) &&
                    al_bool((!(al_truthy(xaAirVHasAttrP(at, "wproof-body")))))
                  )
                )
              )
            )
            : null
        )
        : null
    );
    const nfn = (
      (!al_truthy(ok0))
        ? fn
        : (() => {
          const blocks = xaAirFnBlocks(fn);
          const nb = al_len(blocks);
          if ((nb < 1n)) {
            return fn;
          } else {
            const b0 = al_vec_ref(blocks, 0n);
            const fps = xaAirFnParams(fn);
            const bps = xaAirBlkParams(b0);
            if ((!(xaListLen(fps) === xaListLen(bps)))) {
              return fn;
            } else {
              const defM = nth(0n, xaAirR1ScanBlks(blocks, 0n, nb, new Map(), new Map(), new Map(), new Map()));
              const pr = xaAirR3ip32RwPs(bps, 0n, xaListLen(bps), al_str(xaAirBlkName(b0)), blocks, sites, defM, xaAirFnValtbl(fn), null, null);
              if ((!al_truthy(tail(pr)))) {
                return fn;
              } else {
                const nb0 = xaAirMkBlk(0n, xaAirBlkName(b0), head(pr), xaAirBlkInsts(b0), xaAirBlkTerm(b0), xaAirBlkAttrs(b0));
                const nblks = xaAirR2ApplyEdits(blocks, 0n, nb, mapPut(new Map(), 0n, nb0), null);
                const fn1 = xaAirMkFn(
                  nm,
                  head(pr),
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
            }
          }
        })()
    );
    return xaAirR3ip32ApplyFns(tail(fns), ptwM, callsM, badM, cons(nfn, acc), (al_truthy(chg) ? chg : al_bool((!(al_eq(nfn, fn))))));
  }
}

// local
function xaAirR3ip32Rounds(fns: unknown, ptwM: unknown, deadM: unknown, rem: bigint): unknown {
  if (((rem <= 0n) || (al_len(ptwM) === 0n))) {
    return fns;
  } else {
    const sr = xaAirR3ip32ScanFns(fns, deadM, new Map(), new Map());
    if ((al_len(head(sr)) === 0n)) {
      return fns;
    } else {
      const r = xaAirR3ip32ApplyFns(fns, ptwM, head(sr), tail(sr), null, null);
      if ((!al_truthy(tail(r)))) {
        return fns;
      } else {
        return xaAirR3ip32Rounds(head(r), ptwM, deadM, al_wrap((rem - 1n)));
      }
    }
  }
}

export function xaAirOptR3IpaI32PwfFnsData(fns: unknown, modData: unknown): unknown {
  const ptwM = xaAirR3PtwTwinsMap(fns);
  const deadM = xaAirR7mDeadPtwMapData(fns, ptwM, modData);
  return xaAirR3ip32Rounds(fns, ptwM, deadM, 4n);
}

export function xaAirOptR3IpaI32PwfFns(fns: unknown): unknown {
  return xaAirOptR3IpaI32PwfFnsData(fns, null);
}

/** R3-W4D: Struct-in-Array Bounds-Check Window Fast-Path Guarding (`(base+k_min) <u (L-span)` ==> `(base+k) <u L` in Z/2^64Z). */
// local
function xaAirR3wgBaseOff(v: unknown, defM: unknown): unknown {
  const ins = (defM.get(v) ?? null);
  if (((!(ins === null)) && al_equal(al_str(xaAirInstOp(ins)), "l.add"))) {
    const as = xaAirInstArgs(ins);
    if (((xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))) &&
      (xaAirVOpArg1(nth(1n, as)) >= 0n) &&
      (xaAirVOpArg1(nth(1n, as)) <= 64n))) {
      return cons(xaAirVOpArg1(nth(0n, as)), xaAirVOpArg1(nth(1n, as)));
    } else if (((xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(0n, as)))) &&
      (xaAirVOpArg1(nth(0n, as)) >= 0n) &&
      (xaAirVOpArg1(nth(0n, as)) <= 64n))) {
      return cons(xaAirVOpArg1(nth(1n, as)), xaAirVOpArg1(nth(0n, as)));
    } else {
      return cons(v, 0n);
    }
  } else {
    return cons(v, 0n);
  }
}

/** Scan all `l.ult` sites in `blocks[b..nb)` belonging to `dset` matching `(base, lk)`; returns `(list cnt kmin kmax)`. */
// local
function xaAirR3wgScanDom(blocks: readonly unknown[], b: bigint, nb: bigint, dset: unknown, base: unknown, lk: unknown, defM: unknown, lenM: unknown, cnt: bigint, kmin: bigint, kmax: bigint): unknown {
  if ((b >= nb)) {
    return [cnt, kmin, kmax];
  } else if (((!dset.has(b)) || al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(blocks, b)), "cold")))) {
    return xaAirR3wgScanDom(blocks, al_wrap((b + 1n)), nb, dset, base, lk, defM, lenM, cnt, kmin, kmax);
  } else {
    const iv = xaAirBlkInsts(al_vec_ref(blocks, b));
    const r = xaAirR3wgScanIs(iv, 0n, al_len(iv), base, lk, defM, lenM, cnt, kmin, kmax);
    return xaAirR3wgScanDom(blocks, al_wrap((b + 1n)), nb, dset, base, lk, defM, lenM, nth(0n, r), nth(1n, r), nth(2n, r));
  }
}

// local
function xaAirR3wgScanIs(iv: readonly unknown[], i: bigint, n: bigint, base: unknown, lk: unknown, defM: unknown, lenM: unknown, cnt: bigint, kmin: bigint, kmax: bigint): unknown {
  if ((i >= n)) {
    return [cnt, kmin, kmax];
  } else {
    const ins = al_vec_ref(iv, i);
    const as = xaAirInstArgs(ins);
    const hit = (
      al_equal(al_str(xaAirInstOp(ins)), "l.ult") &&
      (
        al_bool((xaListLen(as) === 2n)) &&
        (
          al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
          al_equal(xaAirR3wcLimKey(nth(1n, as), lenM), lk)
        )
      )
    );
    const bo = (al_truthy(hit) ? xaAirR3wgBaseOff(xaAirVOpArg1(nth(0n, as)), defM) : null);
    if ((al_truthy(hit) && al_equal(head(bo), base))) {
      const k = tail(bo);
      return xaAirR3wgScanIs(iv, al_wrap((i + 1n)), n, base, lk, defM, lenM, al_wrap((cnt + 1n)), (((cnt === 0n) || (k < kmin)) ? k : kmin), (((cnt === 0n) || (k > kmax)) ? k : kmax));
    } else {
      return xaAirR3wgScanIs(iv, al_wrap((i + 1n)), n, base, lk, defM, lenM, cnt, kmin, kmax);
    }
  }
}

/**
 * Collect `dset` (all blocks dominated by `b0`) and verify no handler/inst-tgts inside `dset` and <= 900 blocks.
 * Inner `loop-header`s strictly dominated by `b0` have all their back-edges inside `dset` and rename cleanly in `bset-n`.
 */
// local
function xaAirR3wgDomSet(blocks: readonly unknown[], b: bigint, nb: bigint, b0: bigint, idom: unknown, instTgts: unknown, acc: unknown, n: bigint): unknown {
  if ((n > 1500n)) {
    return null;
  } else if ((b >= nb)) {
    return cons(acc, n);
  } else if ((!(al_truthy(xaAirR1DomP(b0, b, idom, nb))))) {
    return xaAirR3wgDomSet(blocks, al_wrap((b + 1n)), nb, b0, idom, instTgts, acc, n);
  } else {
    const blk = al_vec_ref(blocks, b);
    const at = xaAirBlkAttrs(blk);
    if ((al_truthy(xaAirVHasAttrP(at, "handler")) || instTgts.has(al_str(xaAirBlkName(blk))))) {
      return null;
    } else {
      return xaAirR3wgDomSet(blocks, al_wrap((b + 1n)), nb, b0, idom, instTgts, mapPut(acc, b, true), al_wrap((n + 1n)));
    }
  }
}

/** Collect all SSA defs & block names in `bids`, excluding `b0`'s prefix `0..split-idx-1` and `b0`'s params. */
// local
function xaAirR3wgDset(bids: unknown, b0: bigint, sp: bigint, blocks: unknown, dset: unknown, bsetN: unknown): unknown {
  if ((bids === null)) {
    return cons(dset, bsetN);
  } else {
    const b = head(bids);
    const blk = al_vec_ref(blocks, b);
    const iv = xaAirBlkInsts(blk);
    const d1 = (
      (b === b0)
        ? xaAirOptLoopDsetInsts(iv, sp, al_len(iv), dset)
        : xaAirOptLoopDset(xaAirBlkParams(blk), xaAirOptLoopDsetInsts(iv, 0n, al_len(iv), dset))
    );
    return xaAirR3wgDset(tail(bids), b0, sp, blocks, d1, mapPut(bsetN, al_str(xaAirBlkName(blk)), true));
  }
}

/** Find first `l.ult` in `b0` on `(base, lim)` where `base` & `lim` are defined strictly before `idx` (or in strict dominator of `b0`). */
// local
function xaAirR3wgB0Ult(iv: readonly unknown[], i: bigint, n: bigint, b0: bigint, dposM: unknown, idom: unknown, nb: bigint, defM: unknown, lenM: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(iv, i);
    const as = xaAirInstArgs(ins);
    const ok = (
      al_equal(al_str(xaAirInstOp(ins)), "l.ult") &&
      (al_bool((xaListLen(as) === 2n)) && al_eq(xaAirVOpTag(nth(0n, as)), sym("var")))
    );
    const lk = (al_truthy(ok) ? xaAirR3wcLimKey(nth(1n, as), lenM) : null);
    if ((lk === null)) {
      return xaAirR3wgB0Ult(iv, al_wrap((i + 1n)), n, b0, dposM, idom, nb, defM, lenM);
    } else {
      const bo = xaAirR3wgBaseOff(xaAirVOpArg1(nth(0n, as)), defM);
      const base = head(bo);
      const lim = nth(1n, as);
      const bp = (dposM.get(base) ?? null);
      const bAvail = (
        (bp === null)
          ? true
          : (
            ((head(bp) === b0) && (tail(bp) < i))
              ? true
              : ((!(head(bp) === b0)) ? xaAirR1DomP(head(bp), b0, idom, nb) : null)
          )
      );
      const lp = (al_eq(xaAirVOpTag(lim), sym("var")) ? (dposM.get(xaAirVOpArg1(lim)) ?? null) : null);
      const lAvail = (
        (!(al_eq(xaAirVOpTag(lim), sym("var"))))
          ? true
          : (
            (lp === null)
              ? true
              : (
                ((head(lp) === b0) && (tail(lp) < i))
                  ? true
                  : ((!(head(lp) === b0)) ? xaAirR1DomP(head(lp), b0, idom, nb) : null)
              )
          )
      );
      if ((al_truthy(bAvail) && al_truthy(lAvail))) {
        const bDom = ((bp === null) ? true : ((!(head(bp) === b0)) ? xaAirR1DomP(head(bp), b0, idom, nb) : null));
        const lDom = (
          (!(al_eq(xaAirVOpTag(lim), sym("var"))))
            ? true
            : ((lp === null) ? true : ((!(head(lp) === b0)) ? xaAirR1DomP(head(lp), b0, idom, nb) : null))
        );
        const pfx = xaAirOptLicmSinkPfx(iv, 0n, n);
        return [((al_truthy(bDom) && al_truthy(lDom)) ? pfx : i), base, lim, lk];
      } else {
        return xaAirR3wgB0Ult(iv, al_wrap((i + 1n)), n, b0, dposM, idom, nb, defM, lenM);
      }
    }
  }
}

/** Find best candidate `(list b0 sp base lim lk kmin kmax dset cnt)` in RPO order (`cnt >= 3`, or `cnt >= 2` for const `L` / `span <= 8`). */
// local
function xaAirR3wgPick(rpo: unknown, fn: unknown, blocks: unknown, idom: unknown, instTgts: unknown, dposM: unknown, defM: unknown, lenM: unknown, best: unknown): unknown {
  if ((rpo === null)) {
    return best;
  } else {
    const b0 = head(rpo);
    const blk = al_vec_ref(blocks, b0);
    const at = xaAirBlkAttrs(blk);
    const nb = al_len(blocks);
    if (((b0 === 0n) ||
      al_truthy(xaAirVHasAttrP(at, "loop-header")) ||
      al_truthy(xaAirVHasAttrP(at, "handler")) ||
      al_truthy(xaAirVHasAttrP(at, "cold")) ||
      al_truthy(xaAirVHasAttrP(at, "r3wg-done")) ||
      instTgts.has(al_str(xaAirBlkName(blk))))) {
      return xaAirR3wgPick(tail(rpo), fn, blocks, idom, instTgts, dposM, defM, lenM, best);
    } else {
      const iv = xaAirBlkInsts(blk);
      const u = xaAirR3wgB0Ult(iv, 0n, al_len(iv), b0, dposM, idom, nb, defM, lenM);
      if ((u === null)) {
        return xaAirR3wgPick(tail(rpo), fn, blocks, idom, instTgts, dposM, defM, lenM, best);
      } else {
        const sp = nth(0n, u);
        const base = nth(1n, u);
        const lim = nth(2n, u);
        const lk = nth(3n, u);
        const dsr = xaAirR3wgDomSet(blocks, 0n, nb, b0, idom, instTgts, new Map(), 0n);
        const sc = (
          (dsr === null)
            ? null
            : xaAirR3wgScanDom(blocks, 0n, nb, head(dsr), base, lk, defM, lenM, 0n, 0n, 0n)
        );
        const cnt = ((sc === null) ? 0n : nth(0n, sc));
        const kmin = ((sc === null) ? 0n : nth(1n, sc));
        const kmax = ((sc === null) ? 0n : nth(2n, sc));
        const span = al_wrap((kmax - kmin));
        const limOk = (al_bool((!(al_eq(xaAirVOpTag(lim), sym("imm-i"))))) || al_bool((xaAirVOpArg1(lim) > span)));
        const minCnt = (((!(dsr === null)) && (tail(dsr) > 400n)) ? 8n : (((!(dsr === null)) && (tail(dsr) > 120n)) ? 4n : 3n));
        const db = (
          (al_truthy(limOk) && (cnt >= minCnt) && (span <= 32n))
            ? xaAirR3wgDset(mapKeys(head(dsr)), b0, sp, blocks, new Map(), new Map())
            : null
        );
        const ok = (
          (!(db === null))
            ? (
              al_truthy(xaAirR2uNoEsc(blocks, 0n, nb, head(dsr), head(db)))
                ? xaAirR2uFactsCleanP(fn, blocks, head(db))
                : null
            )
            : null
        );
        const nbest = (
          (al_truthy(ok) && ((best === null) || (cnt > nth(8n, best))))
            ? [b0, sp, base, lim, lk, kmin, kmax, head(dsr), cnt, head(db), tail(db)]
            : best
        );
        return xaAirR3wgPick(tail(rpo), fn, blocks, idom, instTgts, dposM, defM, lenM, nbest);
      }
    }
  }
}

/** Rewrite instructions in a cloned fast block: fold any `(l.ult (base + k) L)` with `kmin <= k <= kmax` to `(l.eq 0 0)`! */
// local
function xaAirR3wgFoldIs(iv: readonly unknown[], i: bigint, n: bigint, base: unknown, lk: unknown, kmin: bigint, kmax: bigint, defM: unknown, lenM: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const ins = al_vec_ref(iv, i);
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    const hit = (
      al_equal(al_str(xaAirInstOp(ins)), "l.ult") &&
      (
        pairp(ds) &&
        (
          al_bool((tail(ds) === null)) &&
          (
            al_bool((xaListLen(as) === 2n)) &&
            (
              al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
              al_equal(xaAirR3wcLimKey(nth(1n, as), lenM), lk)
            )
          )
        )
      )
    );
    const bo = (al_truthy(hit) ? xaAirR3wgBaseOff(xaAirVOpArg1(nth(0n, as)), defM) : null);
    const fold = (
      al_truthy(hit)
        ? (al_equal(head(bo), base) && (al_bool((tail(bo) >= kmin)) && al_bool((tail(bo) <= kmax))))
        : null
    );
    const nins = (
      al_truthy(fold)
        ? xaAirMkInst(
          ds,
          "l.eq",
          [[sym("imm-i"), 0n], [sym("imm-i"), 0n]],
          xaAirInstFacts(ins),
          xaAirInstSrc(ins),
          xaAirInstAttrs(ins)
        )
        : ins
    );
    return xaAirR3wgFoldIs(iv, al_wrap((i + 1n)), n, base, lk, kmin, kmax, defM, lenM, cons(nins, acc));
  }
}

// local
function xaAirR3wgCloneBlks(bids: unknown, b0: bigint, sp: bigint, blocks: unknown, vren: unknown, bsetN: unknown, sfx: unknown, base: unknown, lk: unknown, kmin: bigint, kmax: bigint, defM: unknown, lenM: unknown, acc: unknown): unknown {
  if ((bids === null)) {
    return reverse(acc);
  } else {
    const b = head(bids);
    const blk = al_vec_ref(blocks, b);
    const iv0 = xaAirBlkInsts(blk);
    const iv1 = ((b === b0) ? xaAirR1VecSlice(iv0, sp, al_len(iv0), null) : iv0);
    const iv2 = xaAirR3wgFoldIs(iv1, 0n, al_len(iv1), base, lk, kmin, kmax, defM, lenM, null);
    const nis = xaAirR2uRenInsts(iv2, 0n, al_len(iv2), vren, bsetN, "", "", sfx, null);
    const nps = ((b === b0) ? null : xaAirR2uRenDsts(xaAirBlkParams(blk), vren, null));
    const tm = xaAirBlkTerm(blk);
    const ntm = (
      (tm === null)
        ? null
        : xaAirMkTerm(
          xaAirTermOp(tm),
          xaAirR2uRenOps(xaAirTermArgs(tm), vren, bsetN, "", "", sfx, null),
          xaAirTermSrc(tm),
          xaAirTermAttrs(tm)
        )
    );
    const nat = ((b === b0) ? cons("r3wg-done", xaAirBlkAttrs(blk)) : xaAirBlkAttrs(blk));
    return xaAirR3wgCloneBlks(tail(bids), b0, sp, blocks, vren, bsetN, sfx, base, lk, kmin, kmax, defM, lenM, cons(xaAirMkBlk(-1n, (al_str(xaAirBlkName(blk)) + sfx), nps, nis, ntm, nat), acc));
  }
}

// local
function xaAirR3wgMarkCold(blocks: readonly unknown[], b: bigint, nb: bigint, b0: bigint, hb: bigint, hIs: unknown, dset: unknown, nb0: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blocks, b);
    const nblk = ((b === b0) ? nb0 : ((b === hb) ? (() => {
      const iv = xaAirBlkInsts(blk);
      return xaAirMkBlk(
        b,
        xaAirBlkName(blk),
        xaAirBlkParams(blk),
        xaAirOptLicmVecAppend(iv, 0n, al_len(iv), hIs, null),
        xaAirBlkTerm(blk),
        xaAirBlkAttrs(blk)
      );
    })() : (dset.has(b) ? (() => {
      const at = xaAirBlkAttrs(blk);
      return xaAirMkBlk(
        b,
        xaAirBlkName(blk),
        xaAirBlkParams(blk),
        xaAirBlkInsts(blk),
        xaAirBlkTerm(blk),
        (al_truthy(xaAirVHasAttrP(at, "cold")) ? at : cons("cold", at))
      );
    })() : blk)));
    return xaAirR3wgMarkCold(blocks, al_wrap((b + 1n)), nb, b0, hb, hIs, dset, nb0, cons(nblk, acc));
  }
}

// local
function xaAirR3wgOnce(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const at = xaAirFnAttrs(fn);
  if (((!al_truthy(xaAirOptLoopEnabledP(fn))) ||
    al_truthy(xaAirVHasAttrP(at, "opt-size")) ||
    al_truthy(xaAirVHasAttrP(at, "wproof-body")) ||
    (nb < 6n) ||
    (nb > 2400n) ||
    al_truthy(xaAirOptHasHandlerP(blocks, 0n, nb)))) {
    return fn;
  } else {
    const bi = xaAirFnBlkidx(fn);
    const vt = xaAirFnValtbl(fn);
    const pri = xaAirOptBlksPri(blocks, bi);
    const rpo = nth(1n, pri);
    const idom = nth(2n, pri);
    if ((!(xaListLen(rpo) === nb))) {
      return fn;
    } else {
      const it = xaAirDbpInstTgtsBlks(blocks, 0n, nb, new Map());
      const sc = xaAirR1ScanBlks(blocks, 0n, nb, new Map(), new Map(), new Map(), new Map());
      const lenM = xaAirBpObjlenDefBlk(blocks, 0n, nb, vt, new Map());
      const hit = xaAirR3wgPick(rpo, fn, blocks, idom, it, nth(1n, sc), nth(0n, sc), lenM, null);
      if ((hit === null)) {
        return fn;
      } else {
        const b0 = nth(0n, hit);
        const sp = nth(1n, hit);
        const base = nth(2n, hit);
        const lim = nth(3n, hit);
        const lk = nth(4n, hit);
        const kmin = nth(5n, hit);
        const kmax = nth(6n, hit);
        const dset = nth(7n, hit);
        const defset = nth(9n, hit);
        const bsetN = nth(10n, hit);
        const span = al_wrap((kmax - kmin));
        const blk0 = al_vec_ref(blocks, b0);
        const b0nm = al_str(xaAirBlkName(blk0));
        const iv0 = xaAirBlkInsts(blk0);
        const snm = xaAirOptLoopFreshBlk((b0nm + "_wgs"), "", b0, bi, new Map());
        const anm = xaAirOptLoopFreshBlk("_wg_a", "", b0, vt, new Map());
        const gnm = xaAirOptLoopFreshBlk("_wg_g", "", b0, vt, mapPut(new Map(), anm, true));
        const dnm = xaAirOptLoopFreshBlk("_wg_d", "", b0, vt, mapPut(mapPut(new Map(), anm, true), gnm, true));
        const lnm = xaAirOptLoopFreshBlk(
          "_wg_l",
          "",
          b0,
          vt,
          mapPut(mapPut(mapPut(new Map(), anm, true), gnm, true), dnm, true)
        );
        const cnm = xaAirOptLoopFreshBlk(
          "_wg_c",
          "",
          b0,
          vt,
          mapPut(mapPut(mapPut(mapPut(new Map(), anm, true), gnm, true), dnm, true), lnm, true)
        );
        const vt1 = mapPut(mapPut(mapPut(mapPut(mapPut(vt, anm, true), gnm, true), dnm, true), lnm, true), cnm, true);
        const bi1 = mapPut(bi, snm, true);
        const sfx = xaAirR2PickSfx("_wgf", mapKeys(defset), mapKeys(bsetN), vt1, bi1, 0n);
        const vren = xaAirR2uBuildVren(mapKeys(defset), sfx, new Map());
        const fnm = (b0nm + sfx);
        const aOp = ((kmin === 0n) ? [sym("var"), base] : [sym("var"), anm]);
        const aIs = (
          (kmin === 0n)
            ? null
            : [xaAirMkInst([[anm, "i64"]], "l.add", [[sym("var"), base], [sym("imm-i"), kmin]], null, null, null)]
        );
        const isImm = al_eq(xaAirVOpTag(lim), sym("imm-i"));
        const lOp = (al_truthy(isImm) ? [sym("imm-i"), ((xaAirVOpArg1(lim) >= span) ? al_wrap((xaAirVOpArg1(lim) - span)) : 0n)] : ((span === 0n) ? lim : [sym("var"), lnm]));
        const lIs = (
          (al_truthy(isImm) || (span === 0n))
            ? null
            : [
              xaAirMkInst([[gnm, "b1"]], "l.uge", [lim, [sym("imm-i"), span]], null, null, null),
              xaAirMkInst([[dnm, "i64"]], "l.sub", [lim, [sym("imm-i"), span]], null, null, null),
              xaAirMkInst(
                [[lnm, "i64"]],
                "l.select",
                [[sym("var"), gnm], [sym("var"), dnm], [sym("imm-i"), 0n]],
                null,
                null,
                null
              )
            ]
        );
        const lp = (
          ((!(lIs === null)) && al_eq(xaAirVOpTag(lim), sym("var")))
            ? ((nth(1n, sc)).get(xaAirVOpArg1(lim)) ?? null)
            : null
        );
        const hb = (
          ((!(lp === null)) &&
            (!(head(lp) === b0)) &&
            (!dset.has(head(lp))) &&
            al_truthy(xaAirR1DomP(head(lp), b0, idom, nb)))
            ? head(lp)
            : -1n
        );
        const b0Lis = ((hb >= 0n) ? null : lIs);
        const cIs = [xaAirMkInst([[cnm, "b1"]], "l.ult", [aOp, lOp], null, null, null)];
        const preIs = reverse(xaAirOptGvnPrefix(iv0, 0n, sp, null));
        const nb0 = xaAirMkBlk(
          b0,
          xaAirBlkName(blk0),
          xaAirBlkParams(blk0),
          xaAirListToVec(xaAppendFast(preIs, xaAppendFast(aIs, xaAppendFast(b0Lis, cIs)))),
          xaAirMkTerm(
            "br",
            [[sym("var"), cnm], [sym("blk-ref"), fnm, null], [sym("blk-ref"), snm, null]],
            null,
            null
          ),
          cons("r3wg-done", xaAirBlkAttrs(blk0))
        );
        const sblk = xaAirMkBlk(
          -1n,
          snm,
          null,
          xaAirR1VecSlice(iv0, sp, al_len(iv0), null),
          xaAirBlkTerm(blk0),
          cons("cold", cons("r3wg-done", xaAirBlkAttrs(blk0)))
        );
        const fblks = xaAirR3wgCloneBlks(mapKeys(dset), b0, sp, blocks, vren, bsetN, sfx, base, lk, kmin, kmax, nth(0n, sc), lenM, null);
        const blks1 = xaAirR3wgMarkCold(blocks, 0n, nb, b0, hb, lIs, dset, nb0, null);
        const blks2 = xaAirOptLAppendBlks(blks1, 0n, nb, cons(sblk, fblks), null);
        return xaAirOptLFnCore(xaAirOptRebuildFn(fn, blks2));
      }
    }
  }
}

// local
function xaAirR3wgRounds(fn: unknown, rem: bigint): unknown {
  if ((rem <= 0n)) {
    return fn;
  } else {
    const f1 = xaAirR3wgOnce(fn);
    if (al_eq(f1, fn)) {
      return fn;
    } else {
      return xaAirR3wgRounds(f1, al_wrap((rem - 1n)));
    }
  }
}

export function xaAirOptR3WinGuardFn(fn: unknown): unknown {
  return xaAirR3wgRounds(fn, 8n);
}

/**
 * Multi-latch fixnum unbox, state-split, monotone-IV/arena BCE, and len-sub hoist.
 * Collect `var -> (dom-bid ...)` where dominating `l.ult`/`l.ule` on `len-m` proves `|var| < 2^56`.
 */
// local
function xaAirR3usDomw(blocks: readonly unknown[], b: bigint, nb: bigint, bi: unknown, pc: unknown, defM: unknown, lenM: unknown, dm: unknown): unknown {
  if ((b >= nb)) {
    return dm;
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blocks, b));
    const tas = ((tm === null) ? null : xaAirTermArgs(tm));
    const okb = (
      al_bool((!(tm === null))) &&
      (
        al_equal(al_str(xaAirTermOp(tm)), "br") &&
        (
          al_bool((xaListLen(tas) >= 3n)) &&
          (
            al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")) &&
            (
              al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")) &&
              al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref"))
            )
          )
        )
      )
    );
    const ci = (al_truthy(okb) ? (defM.get(xaAirVOpArg1(nth(0n, tas))) ?? null) : null);
    const cop = ((ci === null) ? "" : al_str(xaAirInstOp(ci)));
    const cas = ((al_equal(cop, "l.ult") || al_equal(cop, "l.ule")) ? xaAirInstArgs(ci) : null);
    const ok = (
      al_bool((xaListLen(cas) === 2n)) &&
      (
        al_eq(xaAirVOpTag(nth(0n, cas)), sym("var")) &&
        (al_eq(xaAirVOpTag(nth(1n, cas)), sym("var")) && al_bool(lenM.has(xaAirVOpArg1(nth(1n, cas)))))
      )
    );
    const tid = (al_truthy(ok) ? (bi.get(al_str(xaAirVOpArg1(nth(1n, tas)))) ?? null) : null);
    const xv = (al_truthy(ok) ? xaAirVOpArg1(nth(0n, cas)) : "");
    const tpc = ((tid === null) ? 0n : (pc.get(tid) ?? null));
    const hit = (
      al_truthy(ok)
        ? (
          al_bool((!(tid === null))) &&
          (
            al_equal(tpc, 1n) ||
            (
              al_equal(cop, "l.ult") &&
              (
                al_equal(tpc, 2n) &&
                al_bool((!(xaAirR3wcMatch(b, blocks, bi, pc, defM, lenM, new Map()) === null)))
              )
            )
          )
        )
        : null
    );
    return xaAirR3usDomw(blocks, al_wrap((b + 1n)), nb, bi, pc, defM, lenM, (al_truthy(hit) ? mapPut(dm, xv, cons(tid, (dm.get(xv) ?? null))) : dm));
  }
}

/** Propagate `dom-w` backward from `l.add/l.sub x (imm-i c)` (`|c| <= 1024`) and `(l.sar (l.add/l.sub b0_fix (l.shl x 3)) 3)` (only when `sw0[x] <= 61`). */
// local
function xaAirR3usDomwAdd(ks: unknown, dm0: unknown, defM: unknown, shlM: unknown, sw0: unknown, vt: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    const ins = (defM.get(k) ?? null);
    const op = ((ins === null) ? "" : al_str(xaAirInstOp(ins)));
    const as = ((ins === null) ? null : xaAirInstArgs(ins));
    const x0 = (((al_equal(op, "l.add") || al_equal(op, "l.sub")) &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))) &&
      (xaAirVOpArg1(nth(1n, as)) >= -1024n) &&
      (xaAirVOpArg1(nth(1n, as)) <= 1024n)) ? xaAirVOpArg1(nth(0n, as)) : ((al_equal(op, "l.sar") &&
      (xaListLen(as) === 2n) &&
      al_equal(nth(1n, as), [sym("imm-i"), 3n]) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var"))) ? (() => {
      const ai = (defM.get(xaAirVOpArg1(nth(0n, as))) ?? null);
      const aop = ((ai === null) ? "" : al_str(xaAirInstOp(ai)));
      const aas = ((ai === null) ? null : xaAirInstArgs(ai));
      if ((!((al_equal(aop, "l.add") || al_equal(aop, "l.sub")) &&
        (xaListLen(aas) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, aas)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, aas)), sym("var"))))) {
        return null;
      } else {
        const v0 = xaAirVOpArg1(nth(0n, aas));
        const v1 = xaAirVOpArg1(nth(1n, aas));
        const s0 = (shlM.get(v0) ?? null);
        const s1 = (shlM.get(v1) ?? null);
        const cand = (((!(s1 === null)) && al_truthy(xaAirR3usB54P(v0, defM, vt))) ? s1 : (((!(s0 === null)) && al_truthy(xaAirR3usB54P(v1, defM, vt))) ? s0 : null));
        const cw = ((cand === null) ? null : (sw0.get(cand) ?? null));
        if (((!(cw === null)) && (cw <= 61n))) {
          return cand;
        } else {
          return null;
        }
      }
    })() : null));
    return xaAirR3usDomwAdd(tail(ks), dm0, defM, shlM, sw0, vt, (
      (!(x0 === null))
        ? mapPut(acc, x0, xaAppendFast((dm0.get(k) ?? null), (acc.get(x0) ?? null)))
        : acc
    ));
  }
}

/** True when `v` is `(l.val.bits p)` for a fixnum `p` with range in `[-2^54, 2^54 - 1]`. */
// local
function xaAirR3usB54P(v: unknown, defM: unknown, vt: unknown): unknown {
  const ins = (defM.get(v) ?? null);
  const as = (
    ((!(ins === null)) && al_equal(al_str(xaAirInstOp(ins)), "l.val.bits"))
      ? xaAirInstArgs(ins)
      : null
  );
  return (
    (xaListLen(as) === 1n)
      ? (
        al_eq(xaAirVOpTag(head(as)), sym("var"))
          ? (() => {
            const fs = xaAirVValFacts(xaAirVOpArg1(head(as)), vt);
            const rg = (al_truthy(xaAirVHasFactP(fs, "fix")) ? xaAirOptBwRangeFact(fs) : null);
            return (
              pairp(rg) &&
              (al_bool((head(rg) >= -18014398509481984n)) && al_bool((tail(rg) <= 18014398509481983n)))
            );
          })()
          : null
      )
      : null
  );
}

/** True if any block id in `bs` dominates `b`. */
// local
function xaAirR3usAnyDomP(bs: unknown, b: bigint, idom: unknown, nb: bigint): unknown {
  if ((bs === null)) {
    return null;
  } else if (al_truthy(xaAirR1DomP(head(bs), b, idom, nb))) {
    return true;
  } else {
    return xaAirR3usAnyDomP(tail(bs), b, idom, nb);
  }
}

/** Signed bit-width of operand `op` at block `b` (`<= 58` means `|op| < 2^57`). */
// local
function xaAirR3usSwAt(op: unknown, b: bigint, swM: unknown, domW: unknown, idom: unknown, nb: bigint): bigint {
  const tg = xaAirVOpTag(op);
  if (al_eq(tg, sym("imm-i"))) {
    const k = xaAirVOpArg1(op);
    if ((!(numberp(k) && (!f64p(k))))) {
      return 64n;
    } else if (((k >= -2147483648n) && (k <= 2147483647n))) {
      return 32n;
    } else if (((k >= -72057594037927936n) && (k <= 72057594037927935n))) {
      return 57n;
    } else if (((k >= -576460752303423488n) && (k <= 576460752303423487n))) {
      return 61n;
    } else {
      return 64n;
    }
  } else if (al_eq(tg, sym("var"))) {
    const vn = xaAirVOpArg1(op);
    const w0 = (swM.get(vn) ?? null);
    const w1 = ((w0 === null) ? 64n : w0);
    if (((w1 > 57n) && al_truthy(xaAirR3usAnyDomP((domW.get(vn) ?? null), b, idom, nb)))) {
      return 57n;
    } else {
      return w1;
    }
  } else {
    return 64n;
  }
}

/** Signed bit-width of instruction `ins` at block `b`. */
// local
function xaAirR3usInstSw(ins: unknown, b: bigint, swM: unknown, domW: unknown, idom: unknown, nb: bigint, defM: unknown, lenM: unknown, vt: unknown): bigint {
  const op = al_str(xaAirInstOp(ins));
  const as = xaAirInstArgs(ins);
  const ds = xaAirInstDsts(ins);
  if ((pairp(ds) && lenM.has(xaAirVDstName(head(ds))))) {
    return 57n;
  } else if ((al_equal(op, "l.sext") &&
    (xaListLen(as) === 2n) &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("var")))) {
    const st = al_str(xaAirVValType(xaAirVOpArg1(nth(1n, as)), vt));
    if ((al_equal(st, "i32") || al_equal(st, "i16") || al_equal(st, "i8"))) {
      return 32n;
    } else {
      return 64n;
    }
  } else if ((al_equal(op, "l.zext") &&
    (xaListLen(as) === 2n) &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("var")))) {
    const st = al_str(xaAirVValType(xaAirVOpArg1(nth(1n, as)), vt));
    if ((al_equal(st, "i16") || al_equal(st, "i8"))) {
      return 17n;
    } else {
      return 64n;
    }
  } else if ((al_equal(op, "l.sar") &&
    (xaListLen(as) === 2n) &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")))) {
    const s = xaAirVOpArg1(nth(1n, as));
    if ((al_equal(s, 3n) && al_eq(xaAirVOpTag(nth(0n, as)), sym("var")))) {
      const vi = (defM.get(xaAirVOpArg1(nth(0n, as))) ?? null);
      const vop = ((vi === null) ? "" : al_str(xaAirInstOp(vi)));
      const vas = ((vi === null) ? null : xaAirInstArgs(vi));
      if ((al_equal(vop, "l.val.bits") && pairp(vas) && al_eq(xaAirVOpTag(head(vas)), sym("var")))) {
        const rg = xaAirOptBwRangeFact(xaAirVValFacts(xaAirVOpArg1(head(vas)), vt));
        if ((pairp(rg) && (head(rg) >= -18014398509481984n) && (tail(rg) <= 18014398509481983n))) {
          return 55n;
        } else {
          return 61n;
        }
      } else if (((al_equal(vop, "l.add") || al_equal(vop, "l.sub")) &&
        (xaListLen(vas) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, vas)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, vas)), sym("imm-i")))) {
        const si = (defM.get(xaAirVOpArg1(nth(0n, vas))) ?? null);
        const sas = (((!(si === null)) && al_equal(al_str(xaAirInstOp(si)), "l.shl")) ? xaAirInstArgs(si) : null);
        const c8 = xaAirVOpArg1(nth(1n, vas));
        if (((xaListLen(sas) === 2n) &&
          al_equal(nth(1n, sas), [sym("imm-i"), 3n]) &&
          al_truthy(xaAirS3FixnumP(c8)) &&
          (c8 >= -8192n) &&
          (c8 <= 8192n) &&
          (xaAirR3usSwAt(nth(0n, sas), b, swM, domW, idom, nb) <= 57n))) {
          return 58n;
        } else {
          return 61n;
        }
      } else {
        return 61n;
      }
    } else if ((al_truthy(xaAirS3FixnumP(s)) && (s >= 3n) && (s <= 60n))) {
      return al_wrap((64n - s));
    } else if ((al_truthy(xaAirS3FixnumP(s)) && (s >= 1n) && (s <= 2n))) {
      const w0 = xaAirR3usSwAt(nth(0n, as), b, swM, domW, idom, nb);
      if ((w0 <= s)) {
        return 1n;
      } else {
        return al_wrap((w0 - s));
      }
    } else {
      return 64n;
    }
  } else if ((al_equal(op, "l.and") &&
    (xaListLen(as) === 2n) &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")))) {
    const m = xaAirVOpArg1(nth(1n, as));
    if ((numberp(m) && (!f64p(m)) && (m >= 0n) && (m <= 2147483647n))) {
      return 32n;
    } else if ((numberp(m) && (!f64p(m)) && (m >= 0n) && (m <= 1152921504606846975n))) {
      return 61n;
    } else if (al_equal(m, -8n)) {
      return xaAirR3usSwAt(nth(0n, as), b, swM, domW, idom, nb);
    } else {
      return 64n;
    }
  } else if (((al_equal(op, "l.xor") || al_equal(op, "l.or")) && (xaListLen(as) === 2n))) {
    const w0 = xaAirR3usSwAt(nth(0n, as), b, swM, domW, idom, nb);
    const w1 = xaAirR3usSwAt(nth(1n, as), b, swM, domW, idom, nb);
    if ((w0 > w1)) {
      return w0;
    } else {
      return w1;
    }
  } else if (((al_equal(op, "l.add") || al_equal(op, "l.sub")) && (xaListLen(as) === 2n))) {
    const w0 = xaAirR3usSwAt(nth(0n, as), b, swM, domW, idom, nb);
    const w1 = xaAirR3usSwAt(nth(1n, as), b, swM, domW, idom, nb);
    const wm = ((w0 > w1) ? w0 : w1);
    if ((wm >= 63n)) {
      return 64n;
    } else {
      return al_wrap((wm + 1n));
    }
  } else if ((al_equal(op, "l.shl") &&
    (xaListLen(as) === 2n) &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
    al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))) &&
    (xaAirVOpArg1(nth(1n, as)) >= 0n) &&
    (xaAirVOpArg1(nth(1n, as)) <= 60n))) {
    const w = al_wrap((xaAirR3usSwAt(nth(0n, as), b, swM, domW, idom, nb) + xaAirVOpArg1(nth(1n, as))));
    if ((w > 64n)) {
      return 64n;
    } else {
      return w;
    }
  } else {
    return 64n;
  }
}

/** Propagate signed bit-widths across all block params and instructions. */
// local
function xaAirR3usSwPass(blocks: readonly unknown[], b: bigint, nb: bigint, swM: unknown, domW: unknown, idom: unknown, defM: unknown, lenM: unknown, vt: unknown): unknown {
  if ((b >= nb)) {
    return swM;
  } else {
    const blk = al_vec_ref(blocks, b);
    const iv = xaAirBlkInsts(blk);
    const s1 = (
      (b === 0n)
        ? swM
        : xaAirR3usSwPs(xaAirBlkParams(blk), 0n, al_str(xaAirBlkName(blk)), blocks, nb, swM, domW, idom)
    );
    return xaAirR3usSwPass(blocks, al_wrap((b + 1n)), nb, xaAirR3usSwIs(iv, 0n, al_len(iv), b, s1, domW, idom, nb, defM, lenM, vt), domW, idom, defM, lenM, vt);
  }
}

/** Update `sw-m` for `i64` block params of `bname`. */
// local
function xaAirR3usSwPs(ps: unknown, j: bigint, bname: unknown, blocks: readonly unknown[], nb: bigint, swM: unknown, domW: unknown, idom: unknown): unknown {
  if ((ps === null)) {
    return swM;
  } else {
    const p = head(ps);
    const pn = xaAirVParamName(p);
    const w = (
      al_equal(al_str(xaAirVParamType(p)), "i64")
        ? xaAirR3usEdsMaxw(xaAirUiv2Edges(blocks, 0n, nb, bname, j, null), pn, swM, domW, idom, nb, 1n, null)
        : 64n
    );
    return xaAirR3usSwPs(tail(ps), al_wrap((j + 1n)), bname, blocks, nb, ((w < 64n) ? mapPut(swM, pn, w) : swM), domW, idom);
  }
}

/** Max signed width across non-self incoming edges to `pn`. */
// local
function xaAirR3usEdsMaxw(eds: unknown, pn: unknown, swM: unknown, domW: unknown, idom: unknown, nb: bigint, mw: bigint, got: unknown): unknown {
  if ((eds === null)) {
    if (al_truthy(got)) {
      return mw;
    } else {
      return 64n;
    }
  } else if ((al_eq(xaAirVOpTag(tail(head(eds))), sym("var")) && al_equal(xaAirVOpArg1(tail(head(eds))), pn))) {
    return xaAirR3usEdsMaxw(tail(eds), pn, swM, domW, idom, nb, mw, got);
  } else {
    const w = xaAirR3usSwAt(tail(head(eds)), head(head(eds)), swM, domW, idom, nb);
    return xaAirR3usEdsMaxw(tail(eds), pn, swM, domW, idom, nb, ((w > mw) ? w : mw), true);
  }
}

/** Update `sw-m` for `i64` instructions in block `b`. */
// local
function xaAirR3usSwIs(iv: readonly unknown[], i: bigint, n: bigint, b: bigint, swM: unknown, domW: unknown, idom: unknown, nb: bigint, defM: unknown, lenM: unknown, vt: unknown): unknown {
  if ((i >= n)) {
    return swM;
  } else {
    const ins = al_vec_ref(iv, i);
    const ds = xaAirInstDsts(ins);
    const w = (
      (pairp(ds) && (tail(ds) === null) && al_equal(al_str(xaAirVDstType(head(ds))), "i64"))
        ? xaAirR3usInstSw(ins, b, swM, domW, idom, nb, defM, lenM, vt)
        : 64n
    );
    return xaAirR3usSwIs(iv, al_wrap((i + 1n)), n, b, ((w < 64n) ? mapPut(swM, xaAirVDstName(head(ds)), w) : swM), domW, idom, nb, defM, lenM, vt);
  }
}

/** Collect `d -> x` for every `(= d (l.shl (var x) (i 3)))` across `blocks`. */
// local
function xaAirR3usShl3(blocks: readonly unknown[], b: bigint, nb: bigint, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    return xaAirR3usShl3(blocks, al_wrap((b + 1n)), nb, xaAirR3usShl3Is(xaAirBlkInsts(al_vec_ref(blocks, b)), 0n, al_len(xaAirBlkInsts(al_vec_ref(blocks, b))), "l.shl", null, m));
  }
}

/** Scan `iv[i..n)` for `(want (var x) (i 3))` (`rev` maps `x -> d`, else `d -> x`). */
// local
function xaAirR3usShl3Is(iv: readonly unknown[], i: bigint, n: bigint, want: unknown, rev: unknown, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const ins = al_vec_ref(iv, i);
    const ds = xaAirInstDsts(ins);
    const as = xaAirInstArgs(ins);
    const ok = (
      al_equal(al_str(xaAirInstOp(ins)), want) &&
      (
        pairp(ds) &&
        (
          al_bool((tail(ds) === null)) &&
          (
            al_bool((xaListLen(as) === 2n)) &&
            (al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) && al_equal(nth(1n, as), [sym("imm-i"), 3n]))
          )
        )
      )
    );
    return xaAirR3usShl3Is(iv, al_wrap((i + 1n)), n, want, rev, (
      al_truthy(ok)
        ? (
          al_truthy(rev)
            ? mapPut(m, xaAirVOpArg1(nth(0n, as)), xaAirVDstName(head(ds)))
            : mapPut(m, xaAirVDstName(head(ds)), xaAirVOpArg1(nth(0n, as)))
        )
        : m
    ));
  }
}

/** Seed entry-invariant `(l.sar v (i 3))` right after `v` in non-loop block 0 (reusing only an immediately adjacent `l.sar`). */
// local
function xaAirR3usB0Seed(iv: readonly unknown[], i: bigint, n: bigint, defM: unknown, vt: unknown, tid: bigint, shlM: unknown, swM: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return [xaAirListToVec(reverse(acc)), shlM, swM, tid];
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const ds = xaAirInstDsts(ins);
    const as = xaAirInstArgs(ins);
    const one = (pairp(ds) && al_bool((tail(ds) === null)));
    const dn = (al_truthy(one) ? xaAirVDstName(head(ds)) : "");
    const w = ((!al_truthy(one)) ? 64n : ((al_equal(op, "l.and") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i"))) ? (() => {
      const m = xaAirVOpArg1(nth(1n, as));
      if ((numberp(m) && (!f64p(m)) && (m >= 0n) && (m <= 2147483640n) && (al_mod(m, 8n) === 0n))) {
        return 29n;
      } else if ((al_equal(m, -8n) && al_eq(xaAirVOpTag(nth(0n, as)), sym("var")))) {
        const ai = (defM.get(xaAirVOpArg1(nth(0n, as))) ?? null);
        const aas = (((!(ai === null)) && al_equal(al_str(xaAirInstOp(ai)), "l.sar")) ? xaAirInstArgs(ai) : null);
        const s = (
          ((xaListLen(aas) === 2n) && al_eq(xaAirVOpTag(nth(1n, aas)), sym("imm-i")))
            ? xaAirVOpArg1(nth(1n, aas))
            : 0n
        );
        if ((al_truthy(xaAirS3FixnumP(s)) && (s >= 10n) && (s <= 56n))) {
          return al_wrap((61n - s));
        } else {
          return 64n;
        }
      } else {
        return 64n;
      }
    })() : ((al_equal(op, "l.val.bits") &&
      (xaListLen(as) === 1n) &&
      al_eq(xaAirVOpTag(head(as)), sym("var")) &&
      al_truthy(xaAirR3usB54P(dn, defM, vt))) ? 55n : 64n)));
    const nx = (((w <= 55n) && (al_wrap((i + 1n)) < n)) ? al_vec_ref(iv, al_wrap((i + 1n))) : null);
    const nxDs = ((nx === null) ? null : xaAirInstDsts(nx));
    const adj = (
      ((!(nx === null)) &&
        al_equal(al_str(xaAirInstOp(nx)), "l.sar") &&
        pairp(nxDs) &&
        (tail(nxDs) === null) &&
        al_equal(xaAirInstArgs(nx), [[sym("var"), dn], [sym("imm-i"), 3n]]))
        ? xaAirVDstName(head(nxDs))
        : null
    );
    if ((w > 55n)) {
      return xaAirR3usB0Seed(iv, al_wrap((i + 1n)), n, defM, vt, tid, shlM, swM, cons(ins, acc));
    } else if ((!(adj === null))) {
      return xaAirR3usB0Seed(iv, al_wrap((i + 1n)), n, defM, vt, tid, mapPut(shlM, dn, adj), mapPut(swM, adj, w), cons(ins, acc));
    } else {
      const fv = xaAirOptFreshVar("_us0_", tid, vt);
      const un = head(fv);
      return xaAirR3usB0Seed(iv, al_wrap((i + 1n)), n, defM, mapPut(vt, un, true), tail(fv), mapPut(shlM, dn, un), mapPut(swM, un, w), cons(
        xaAirMkInst(
          [[un, "i64"]],
          "l.sar",
          [[sym("var"), dn], [sym("imm-i"), 3n]],
          null,
          xaAirInstSrc(ins),
          null
        ),
        cons(ins, acc)
      ));
    }
  }
}

/** Unwrap `shl3`-tagged operand `op` to `(untagged-op . is-shl3-var)` when signed width at `b` is `<= maxw`. */
// local
function xaAirR3usUnwrap(op: unknown, b: bigint, maxw: bigint, shl3M: unknown, swM: unknown, domW: unknown, idom: unknown, nb: bigint): unknown {
  const tg = xaAirVOpTag(op);
  if (al_eq(tg, sym("var"))) {
    const x = (shl3M.get(xaAirVOpArg1(op)) ?? null);
    if (((!(x === null)) && (xaAirR3usSwAt([sym("var"), x], b, swM, domW, idom, nb) <= maxw))) {
      return cons([sym("var"), x], true);
    } else {
      return null;
    }
  } else if (al_eq(tg, sym("imm-i"))) {
    const k8 = xaAirVOpArg1(op);
    if ((numberp(k8) &&
      (!f64p(k8)) &&
      (al_mod(k8, 8n) === 0n) &&
      (k8 >= -4611686018427387904n) &&
      (k8 <= 4611686018427387903n))) {
      const k = al_div(k8, 8n);
      if (((maxw >= 61n) || ((k >= -72057594037927936n) && (k <= 72057594037927935n)))) {
        return cons([sym("imm-i"), k], null);
      } else {
        return null;
      }
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Rewrite `shl3`-wrapped `l.sar 3`, singleton `(range k k)` unbox, `l.and`, and compares (never emitting new `l.shl 3`). */
// local
function xaAirR3usRwIs(iv: readonly unknown[], i: bigint, n: bigint, b: bigint, shl3M: unknown, defM: unknown, swM: unknown, domW: unknown, idom: unknown, nb: bigint, vt: unknown, tid: bigint, sm: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [xaAirListToVec(reverse(acc)), sm, tid, chg];
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    const one = (pairp(ds) && (al_bool((tail(ds) === null)) && al_bool((xaAirInstFacts(ins) === null))));
    const dn = (al_truthy(one) ? xaAirVDstName(head(ds)) : "");
    const src = xaAirInstSrc(ins);
    if ((al_truthy(one) &&
      al_equal(op, "l.sar") &&
      (xaListLen(as) === 2n) &&
      al_equal(nth(1n, as), [sym("imm-i"), 3n]) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")))) {
      const v = xaAirVOpArg1(nth(0n, as));
      const ux = xaAirR3usUnwrap(nth(0n, as), b, 61n, shl3M, swM, domW, idom, nb);
      if (((!(ux === null)) && al_truthy(tail(ux)) && (!(al_equal(xaAirVOpArg1(head(ux)), dn))))) {
        return xaAirR3usRwIs(iv, al_wrap((i + 1n)), n, b, shl3M, defM, swM, domW, idom, nb, vt, tid, mapPut(sm, dn, head(ux)), acc, true);
      } else {
        const di = (defM.get(v) ?? null);
        const dop = ((di === null) ? "" : al_str(xaAirInstOp(di)));
        const das = ((di === null) ? null : xaAirInstArgs(di));
        if ((al_equal(dop, "l.val.bits") &&
          pairp(das) &&
          al_eq(xaAirVOpTag(head(das)), sym("var")) &&
          al_truthy((() => {
            const fs = xaAirVValFacts(xaAirVOpArg1(head(das)), vt);
            const rg = (al_truthy(xaAirVHasFactP(fs, "fix")) ? xaAirOptBwRangeFact(fs) : null);
            return (pairp(rg) ? (al_equal(head(rg), tail(rg)) ? xaAirS3FixnumP(head(rg)) : null) : null);
          })()))) {
          return xaAirR3usRwIs(iv, al_wrap((i + 1n)), n, b, shl3M, defM, swM, domW, idom, nb, vt, tid, mapPut(sm, dn, [sym("imm-i"), head(xaAirOptBwRangeFact(xaAirVValFacts(xaAirVOpArg1(head(das)), vt)))]), acc, true);
        } else if ((al_equal(dop, "l.and") &&
          (xaListLen(das) === 2n) &&
          al_eq(xaAirVOpTag(nth(0n, das)), sym("var")) &&
          shl3M.has(xaAirVOpArg1(nth(0n, das))) &&
          al_eq(xaAirVOpTag(nth(1n, das)), sym("imm-i")) &&
          al_truthy((() => {
            const m = xaAirVOpArg1(nth(1n, das));
            return (
              numberp(m) &&
              (
                al_bool((!f64p(m))) &&
                (
                  al_bool((m >= 0n)) &&
                  (al_bool((m <= 1152921504606846975n)) && al_bool((al_mod(m, 8n) === 0n)))
                )
              )
            );
          })()))) {
          return xaAirR3usRwIs(iv, al_wrap((i + 1n)), n, b, shl3M, defM, swM, domW, idom, nb, vt, tid, sm, cons(
            xaAirMkInst(
              ds,
              "l.and",
              [
                [sym("var"), (shl3M.get(xaAirVOpArg1(nth(0n, das))) ?? null)],
                [sym("imm-i"), al_div(xaAirVOpArg1(nth(1n, das)), 8n)]
              ],
              null,
              src,
              null
            ),
            acc
          ), true);
        } else if (((al_equal(dop, "l.add") || al_equal(dop, "l.sub")) && (xaListLen(das) === 2n))) {
          const u0 = xaAirR3usUnwrap(nth(0n, das), b, 58n, shl3M, swM, domW, idom, nb);
          const u1 = xaAirR3usUnwrap(nth(1n, das), b, 58n, shl3M, swM, domW, idom, nb);
          if (((!(u0 === null)) && (!(u1 === null)) && (al_truthy(tail(u0)) || al_truthy(tail(u1))))) {
            return xaAirR3usRwIs(iv, al_wrap((i + 1n)), n, b, shl3M, defM, swM, domW, idom, nb, vt, tid, sm, cons(xaAirMkInst(ds, dop, [head(u0), head(u1)], null, src, null), acc), true);
          } else {
            return xaAirR3usRwIs(iv, al_wrap((i + 1n)), n, b, shl3M, defM, swM, domW, idom, nb, vt, tid, sm, cons(ins, acc), chg);
          }
        } else {
          return xaAirR3usRwIs(iv, al_wrap((i + 1n)), n, b, shl3M, defM, swM, domW, idom, nb, vt, tid, sm, cons(ins, acc), chg);
        }
      }
    } else if ((al_truthy(one) &&
      (al_equal(op, "l.eq") ||
        al_equal(op, "l.ne") ||
        al_equal(op, "l.lt") ||
        al_equal(op, "l.le") ||
        al_equal(op, "l.gt") ||
        al_equal(op, "l.ge")) &&
      (xaListLen(as) === 2n))) {
      const u0 = xaAirR3usUnwrap(nth(0n, as), b, 61n, shl3M, swM, domW, idom, nb);
      const u1 = xaAirR3usUnwrap(nth(1n, as), b, 61n, shl3M, swM, domW, idom, nb);
      if (((!(u0 === null)) && (!(u1 === null)) && (al_truthy(tail(u0)) || al_truthy(tail(u1))))) {
        return xaAirR3usRwIs(iv, al_wrap((i + 1n)), n, b, shl3M, defM, swM, domW, idom, nb, vt, tid, sm, cons(xaAirMkInst(ds, op, [head(u0), head(u1)], null, src, null), acc), true);
      } else {
        const di = (
          ((!(u1 === null)) && al_eq(xaAirVOpTag(nth(0n, as)), sym("var")))
            ? (defM.get(xaAirVOpArg1(nth(0n, as))) ?? null)
            : null
        );
        const dop = ((di === null) ? "" : al_str(xaAirInstOp(di)));
        const das = ((di === null) ? null : xaAirInstArgs(di));
        const a0u = (
          ((al_equal(dop, "l.add") || al_equal(dop, "l.sub")) && (xaListLen(das) === 2n))
            ? xaAirR3usUnwrap(nth(0n, das), b, 58n, shl3M, swM, domW, idom, nb)
            : null
        );
        const a1u = ((!(a0u === null)) ? xaAirR3usUnwrap(nth(1n, das), b, 58n, shl3M, swM, domW, idom, nb) : null);
        if (((!(a0u === null)) && (!(a1u === null)) && (al_truthy(tail(a0u)) || al_truthy(tail(a1u))))) {
          const f1 = xaAirOptFreshVar("_us_", tid, vt);
          const tn = head(f1);
          return xaAirR3usRwIs(iv, al_wrap((i + 1n)), n, b, shl3M, defM, swM, domW, idom, nb, mapPut(vt, tn, true), tail(f1), sm, cons(
            xaAirMkInst(ds, op, [[sym("var"), tn], head(u1)], null, src, null),
            cons(xaAirMkInst([[tn, "i64"]], dop, [head(a0u), head(a1u)], null, src, null), acc)
          ), true);
        } else {
          return xaAirR3usRwIs(iv, al_wrap((i + 1n)), n, b, shl3M, defM, swM, domW, idom, nb, vt, tid, sm, cons(ins, acc), chg);
        }
      }
    } else {
      return xaAirR3usRwIs(iv, al_wrap((i + 1n)), n, b, shl3M, defM, swM, domW, idom, nb, vt, tid, sm, cons(ins, acc), chg);
    }
  }
}

/** Apply `xa-air-r3us-rw-is` across all blocks of `fn`. */
// local
function xaAirR3usRwBlks(blocks: readonly unknown[], b: bigint, nb: bigint, shl3M: unknown, defM: unknown, swM: unknown, domW: unknown, idom: unknown, vt: unknown, tid: bigint, sm: unknown, acc: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return [xaAirListToVec(reverse(acc)), sm, chg];
  } else {
    const blk = al_vec_ref(blocks, b);
    const iv = xaAirBlkInsts(blk);
    const r = xaAirR3usRwIs(iv, 0n, al_len(iv), b, shl3M, defM, swM, domW, idom, nb, vt, tid, sm, null, null);
    return xaAirR3usRwBlks(blocks, al_wrap((b + 1n)), nb, shl3M, defM, swM, domW, idom, vt, nth(2n, r), nth(1n, r), cons(
      (
        al_truthy(nth(3n, r))
          ? xaAirMkBlk(
            b,
            xaAirBlkName(blk),
            xaAirBlkParams(blk),
            nth(0n, r),
            xaAirBlkTerm(blk),
            xaAirBlkAttrs(blk)
          )
          : blk
      ),
      acc
    ), (al_truthy(chg) ? chg : nth(3n, r)));
  }
}

/** Run `rem` rounds of 61-bit signed-width-aware `shl3` unwrapping. */
// local
function xaAirR3usRounds(fn: unknown, rem: bigint): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const vt = xaAirFnValtbl(fn);
  if (((rem <= 0n) || (nb < 2n))) {
    return fn;
  } else {
    const bi = xaAirFnBlkidx(fn);
    const idom = nth(2n, xaAirOptBlksPri(blocks, bi));
    const pc = xaAirOptLDpPredCounts(blocks, 0n, nb, bi, new Map());
    const defM = nth(0n, xaAirR1ScanBlks(blocks, 0n, nb, new Map(), new Map(), new Map(), new Map()));
    const lenM = xaAirBpObjlenDefBlk(blocks, 0n, nb, vt, new Map());
    const shl0 = xaAirR3usShl3(blocks, 0n, nb, new Map());
    const dm0 = xaAirR3usDomw(blocks, 0n, nb, bi, pc, defM, lenM, new Map());
    const sw0 = xaAirR3usSwPass(blocks, 0n, nb, xaAirR3usSwPass(blocks, 0n, nb, new Map(), dm0, idom, defM, lenM, vt), dm0, idom, defM, lenM, vt);
    const dm1 = xaAirR3usDomwAdd(mapKeys(dm0), dm0, defM, shl0, sw0, vt, dm0);
    const sw1 = xaAirR3usSwPass(blocks, 0n, nb, new Map(), dm1, idom, defM, lenM, vt);
    const sw3 = xaAirR3usSwPass(blocks, 0n, nb, xaAirR3usSwPass(blocks, 0n, nb, sw1, dm1, idom, defM, lenM, vt), dm1, idom, defM, lenM, vt);
    const b0 = al_vec_ref(blocks, 0n);
    const b0iv = xaAirBlkInsts(b0);
    const b0sr = (
      al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(b0), "loop-header"))
        ? [b0iv, shl0, sw3, 0n]
        : xaAirR3usB0Seed(b0iv, 0n, al_len(b0iv), defM, vt, 0n, shl0, sw3, null)
    );
    const blocks0 = (
      (al_len(nth(0n, b0sr)) === al_len(b0iv))
        ? blocks
        : xaAirR2ApplyEdits(
          blocks,
          0n,
          nb,
          mapPut(new Map(), 0n, xaAirMkBlk(
            0n,
            xaAirBlkName(b0),
            xaAirBlkParams(b0),
            nth(0n, b0sr),
            xaAirBlkTerm(b0),
            xaAirBlkAttrs(b0)
          )),
          null
        )
    );
    const r = xaAirR3usRwBlks(blocks0, 0n, nb, nth(1n, b0sr), defM, nth(2n, b0sr), dm1, idom, vt, nth(3n, b0sr), new Map(), null, null);
    if ((!(al_truthy(nth(2n, r))))) {
      return fn;
    } else {
      const b1 = nth(0n, r);
      const sm = nth(1n, r);
      const f1 = xaAirOptLCfgDce(xaAirOptRebuildFn(fn, ((al_len(sm) === 0n) ? b1 : xaAirOptApplySubstBlks(b1, 0n, nb, sm, null))));
      if (al_truthy(xaAirOptLoopFnOkP(f1))) {
        return xaAirR3usRounds(f1, al_wrap((rem - 1n)));
      } else {
        return fn;
      }
    }
  }
}

/** Hoist/CSE `(l.val.bits p)` strictly inside pure loop bodies `body` (never across exit calls or safepoints). */
// local
function xaAirR3usHoistVbFn(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const bi = xaAirFnBlkidx(fn);
  if (((nb < 3n) || al_truthy(xaAirOptHasHandlerP(blocks, 0n, nb)))) {
    return fn;
  } else {
    const pri = xaAirOptBlksPri(blocks, bi);
    const predsM = nth(0n, pri);
    const rpo = nth(1n, pri);
    const idom = nth(2n, pri);
    if (((!(xaListLen(rpo) === nb)) || al_truthy(xaAirOptRpoHasHcaseP(rpo, blocks)))) {
      return fn;
    } else {
      const hm = xaAirOptLicmBackedges(rpo, blocks, bi, idom, new Map());
      const rn = xaAirOptBuildRpoNum(rpo, 0n, new Map());
      const it = xaAirDbpInstTgtsBlks(blocks, 0n, nb, new Map());
      const r = xaAirR3usHvbBlks(blocks, 0n, nb, predsM, hm, idom, rn, it, new Map(), new Map(), new Map(), null);
      if ((!(al_truthy(nth(3n, r))))) {
        return fn;
      } else {
        const nfn = xaAirOptRebuildFn(
          fn,
          xaAirOptApplySubstBlks(
            xaAirR3usHvbApply(blocks, 0n, nb, nth(0n, r), nth(1n, r), nth(2n, r), null),
            0n,
            nb,
            nth(1n, r),
            null
          )
        );
        if (al_truthy(xaAirOptLoopFnOkP(nfn))) {
          return nfn;
        } else {
          return fn;
        }
      }
    }
  }
}

/** Scan pure `loop-header` blocks and collect safepoint-free hoisted/CSE'd `(l.val.bits p)` defs. */
// local
function xaAirR3usHvbBlks(blocks: readonly unknown[], h: bigint, nb: bigint, predsM: unknown, hm: unknown, idom: unknown, rn: unknown, it: unknown, prepM: unknown, subM: unknown, dropM: unknown, chg: unknown): unknown {
  if ((h >= nb)) {
    return [prepM, subM, dropM, chg];
  } else {
    const blk = al_vec_ref(blocks, h);
    const at = xaAirBlkAttrs(blk);
    const backs = (hm.get(h) ?? null);
    const body = (
      ((h > 0n) &&
        pairp(backs) &&
        al_truthy(xaAirVHasAttrP(at, "loop-header")) &&
        (!(al_truthy(xaAirVHasAttrP(at, "handler")))) &&
        (!it.has(al_str(xaAirBlkName(blk)))) &&
        pairp(xaAirBlkParams(blk)))
        ? xaAirOptLicmBodyWl(backs, mapPut(new Map(), h, true), predsM, rn)
        : null
    );
    if (((body === null) || (!(al_truthy(xaAirR3mbPureBodyP(mapKeys(body), blocks)))))) {
      return xaAirR3usHvbBlks(blocks, al_wrap((h + 1n)), nb, predsM, hm, idom, rn, it, prepM, subM, dropM, chg);
    } else {
      const r = xaAirR3usHvbPs(xaAirBlkParams(blk), h, body, blocks, nb, idom, prepM, subM, dropM, chg);
      return xaAirR3usHvbBlks(blocks, al_wrap((h + 1n)), nb, predsM, hm, idom, rn, it, nth(0n, r), nth(1n, r), nth(2n, r), nth(3n, r));
    }
  }
}

/** Collect hoist/CSE entries for each `val (fix)` param of pure header `h` (requires `>= 1` occurrence in `body`). */
// local
function xaAirR3usHvbPs(ps: unknown, h: bigint, body: unknown, blocks: readonly unknown[], nb: bigint, idom: unknown, prepM: unknown, subM: unknown, dropM: unknown, chg: unknown): unknown {
  if ((ps === null)) {
    return [prepM, subM, dropM, chg];
  } else {
    const p = head(ps);
    const pn = xaAirVParamName(p);
    const ok = (
      al_equal(al_str(xaAirVParamType(p)), "val")
        ? xaAirVHasFactP(xaAirVParamFacts(p), "fix")
        : null
    );
    const dr = (al_truthy(ok) ? xaAirR3usHvbFind(blocks, 0n, nb, h, body, pn, idom, null, null) : null);
    const ds = ((dr === null) ? null : head(dr));
    if (((ds === null) || (!al_truthy(tail(dr))) || ((tail(ds) === null) && (head(head(ds)) === h)))) {
      return xaAirR3usHvbPs(tail(ps), h, body, blocks, nb, idom, prepM, subM, dropM, chg);
    } else {
      const hn = xaAirR3usHvbPick(ds, h, head(ds));
      const kn = head(tail(hn));
      const hoist = al_bool((!(head(hn) === h)));
      return xaAirR3usHvbPs(tail(ps), h, body, blocks, nb, idom, (al_truthy(hoist) ? mapPut(prepM, h, cons(tail(tail(hn)), (prepM.get(h) ?? null))) : prepM), xaAirR3usHvbSubs(ds, kn, subM), (al_truthy(hoist) ? mapPut(dropM, kn, true) : dropM), true);
    }
  }
}

/** Find `(l.val.bits pn)` defs strictly inside pure loop `body` blocks dominated by `h`, returning `(defs . any-in-body)`. */
// local
function xaAirR3usHvbFind(blocks: readonly unknown[], b: bigint, nb: bigint, h: bigint, body: unknown, pn: unknown, idom: unknown, acc: unknown, inB: unknown): unknown {
  if ((b >= nb)) {
    return cons(acc, inB);
  } else {
    const ok = (body.has(b) ? xaAirR1DomP(h, b, idom, nb) : null);
    const a1 = (
      al_truthy(ok)
        ? xaAirR3usHvbIs(xaAirBlkInsts(al_vec_ref(blocks, b)), 0n, al_len(xaAirBlkInsts(al_vec_ref(blocks, b))), b, pn, acc)
        : acc
    );
    return xaAirR3usHvbFind(blocks, al_wrap((b + 1n)), nb, h, body, pn, idom, a1, (al_truthy(inB) ? inB : al_bool((!(al_eq(a1, acc))))));
  }
}

/** Scan instructions for metadata-free `(l.val.bits pn)`. */
// local
function xaAirR3usHvbIs(iv: readonly unknown[], i: bigint, n: bigint, b: bigint, pn: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const ins = al_vec_ref(iv, i);
    const ds = xaAirInstDsts(ins);
    const hit = (
      al_equal(al_str(xaAirInstOp(ins)), "l.val.bits") &&
      (
        pairp(ds) &&
        (
          al_bool((tail(ds) === null)) &&
          (
            al_bool((xaAirInstFacts(ins) === null)) &&
            (al_bool((xaAirInstAttrs(ins) === null)) && al_equal(xaAirInstArgs(ins), [[sym("var"), pn]]))
          )
        )
      )
    );
    return xaAirR3usHvbIs(iv, al_wrap((i + 1n)), n, b, pn, (al_truthy(hit) ? cons(cons(b, cons(xaAirVDstName(head(ds)), ins)), acc) : acc));
  }
}

/** Pick `h`'s earliest `(l.val.bits p)` def if present (last match in `ds` since `hvb-is` prepends), else `best`. */
// local
function xaAirR3usHvbPick(ds: unknown, h: bigint, best: unknown): unknown {
  if ((ds === null)) {
    return best;
  } else if ((head(head(ds)) === h)) {
    return xaAirR3usHvbPick(tail(ds), h, head(ds));
  } else {
    return xaAirR3usHvbPick(tail(ds), h, best);
  }
}

/** Map redundant `(l.val.bits p)` dsts in `ds` to `kn`. */
// local
function xaAirR3usHvbSubs(ds: unknown, kn: unknown, subM: unknown): unknown {
  if ((ds === null)) {
    return subM;
  } else {
    const dn = head(tail(head(ds)));
    return xaAirR3usHvbSubs(tail(ds), kn, (al_equal(dn, kn) ? subM : mapPut(subM, dn, [sym("var"), kn])));
  }
}

/** Apply hoisted/CSE'd `(l.val.bits p)` edits across `blocks`. */
// local
function xaAirR3usHvbApply(blocks: readonly unknown[], b: bigint, nb: bigint, prepM: unknown, subM: unknown, dropM: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blocks, b);
    const iv = xaAirBlkInsts(blk);
    const pr = (prepM.get(b) ?? null);
    const kept = xaAirR3usHvbFlt(iv, 0n, al_len(iv), subM, dropM, null);
    return xaAirR3usHvbApply(blocks, al_wrap((b + 1n)), nb, prepM, subM, dropM, cons(
      xaAirMkBlk(
        b,
        xaAirBlkName(blk),
        xaAirBlkParams(blk),
        xaAirListToVec(((pr === null) ? kept : xaAppendFast(reverse(pr), kept))),
        xaAirBlkTerm(blk),
        xaAirBlkAttrs(blk)
      ),
      acc
    ));
  }
}

/** Filter out hoisted or CSE'd `(l.val.bits p)` instructions. */
// local
function xaAirR3usHvbFlt(iv: readonly unknown[], i: bigint, n: bigint, subM: unknown, dropM: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    const ins = al_vec_ref(iv, i);
    const ds = xaAirInstDsts(ins);
    const dn = ((pairp(ds) && (tail(ds) === null)) ? xaAirVDstName(head(ds)) : "");
    return xaAirR3usHvbFlt(iv, al_wrap((i + 1n)), n, subM, dropM, ((subM.has(dn) || dropM.has(dn)) ? acc : cons(ins, acc)));
  }
}

/** Public Pass 1 entry: safepoint-free `l.val.bits` hoist, multi-latch `uiv2` (skipping `call.rt` rebox `uiv2xv_`), and `shl3` unwrap. */
export function xaAirOptR3MlUnboxIvFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    const f1 = xaAirR3usHoistVbFn(fn);
    const f2a = head(xaAirOptUiv2FnEx(f1));
    const f2 = (
      (al_eq(f2a, f1) ||
        (xaAirR3mlScanBlks(xaAirFnBlocks(f2a), 0n, al_len(xaAirFnBlocks(f2a)), sym("uivx"), 0n) > 0n))
        ? f1
        : f2a
    );
    return xaAirR3usRounds((al_eq(f2, f1) ? f1 : xaAirOptLFnCore(f2)), 3n);
  }
}

/** Shared cold-marker + preheader replacement for `r3ss-peel-entry` and `r3mb-ver`. */
// local
function xaAirR3mlMarkCold(blocks: readonly unknown[], b: bigint, nb: bigint, h: bigint, flag: unknown, pre: bigint, npre: unknown, dset: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blocks, b);
    const at = xaAirBlkAttrs(blk);
    const cat1 = (al_truthy(xaAirVHasAttrP(at, "cold")) ? at : cons("cold", at));
    const nbk = ((b === pre) ? npre : ((b === h) ? xaAirMkBlk(
      b,
      xaAirBlkName(blk),
      xaAirBlkParams(blk),
      xaAirBlkInsts(blk),
      xaAirBlkTerm(blk),
      cons(flag, cat1)
    ) : (dset.has(b) ? xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), xaAirBlkInsts(blk), xaAirBlkTerm(blk), cat1) : blk)));
    return xaAirR3mlMarkCold(blocks, al_wrap((b + 1n)), nb, h, flag, pre, npre, dset, cons(nbk, acc));
  }
}

/** Shared `dset` cloner for `r3ss-peel-entry` (`sp = nil`) and `r3mb-ver` (folds strictly inside `body`). */
// local
function xaAirR3mlClone(bids: unknown, h: bigint, flag: unknown, blocks: readonly unknown[], vren: unknown, bsetN: unknown, sfx: unknown, sp: unknown, body: unknown, idom: unknown, nb: bigint, defM: unknown, acc: unknown): unknown {
  if ((bids === null)) {
    return reverse(acc);
  } else {
    const b = head(bids);
    const blk = al_vec_ref(blocks, b);
    const iv0 = xaAirBlkInsts(blk);
    const iv1 = (
      ((!(sp === null)) && body.has(b))
        ? xaAirR3mbFoldIs(iv0, 0n, al_len(iv0), b, sp, idom, nb, defM, null)
        : iv0
    );
    const nis = xaAirR2uRenInsts(iv1, 0n, al_len(iv1), vren, bsetN, "", "", sfx, null);
    const nps = xaAirR2uRenDsts(xaAirBlkParams(blk), vren, null);
    const tm = xaAirBlkTerm(blk);
    const ntm = (
      (tm === null)
        ? null
        : xaAirMkTerm(
          xaAirTermOp(tm),
          xaAirR2uRenOps(xaAirTermArgs(tm), vren, bsetN, "", "", sfx, null),
          xaAirTermSrc(tm),
          xaAirTermAttrs(tm)
        )
    );
    const nat = ((b === h) ? cons(flag, xaAirBlkAttrs(blk)) : xaAirBlkAttrs(blk));
    return xaAirR3mlClone(tail(bids), h, flag, blocks, vren, bsetN, sfx, sp, body, idom, nb, defM, cons(xaAirMkBlk(-1n, (al_str(xaAirBlkName(blk)) + sfx), nps, nis, ntm, nat), acc));
  }
}

/** Drop block params whose non-self incoming edges all carry the same dominating operand. */
// local
function xaAirR3ssElimInv(fn: unknown, rem: bigint): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const bi = xaAirFnBlkidx(fn);
  const vt = xaAirFnValtbl(fn);
  if (((rem <= 0n) || (nb < 3n))) {
    return fn;
  } else {
    const idom = nth(2n, xaAirOptBlksPri(blocks, bi));
    const it = xaAirDbpInstTgtsBlks(blocks, 0n, nb, new Map());
    const frefs = xaAirUivFactRefs(fn, blocks, 0n, nb, xaAirDbpMarkPfacts(xaAirFnParams(fn), new Map()));
    const f1 = xaAirR3ssEiScan(fn, blocks, 1n, nb, idom, it, frefs, vt);
    if (al_eq(f1, fn)) {
      return fn;
    } else {
      return xaAirR3ssElimInv(f1, al_wrap((rem - 1n)));
    }
  }
}

/** Scan blocks `b..nb-1` for invariant block params and substitute them out. */
// local
function xaAirR3ssEiScan(fn: unknown, blocks: readonly unknown[], b: bigint, nb: bigint, idom: unknown, it: unknown, frefs: unknown, vt: unknown): unknown {
  if ((b >= nb)) {
    return fn;
  } else {
    const blk = al_vec_ref(blocks, b);
    const bn = al_str(xaAirBlkName(blk));
    const ps = xaAirBlkParams(blk);
    const at = xaAirBlkAttrs(blk);
    if (((ps === null) || al_truthy(xaAirVHasAttrP(at, "handler")) || it.has(bn))) {
      return xaAirR3ssEiScan(fn, blocks, al_wrap((b + 1n)), nb, idom, it, frefs, vt);
    } else {
      const r = xaAirR3ssEiPart(ps, 0n, b, bn, blocks, nb, idom, frefs, vt, new Map(), new Map(), null);
      if ((al_len(nth(0n, r)) === 0n)) {
        return xaAirR3ssEiScan(fn, blocks, al_wrap((b + 1n)), nb, idom, it, frefs, vt);
      } else {
        const nbk = xaAirMkBlk(b, xaAirBlkName(blk), nth(2n, r), xaAirBlkInsts(blk), xaAirBlkTerm(blk), at);
        const b1 = xaAirR3ssDropEdges(xaAirR2ApplyEdits(blocks, 0n, nb, mapPut(new Map(), b, nbk), null), 0n, nb, bn, nth(0n, r), null);
        const nfn = xaAirOptLCfgDce(xaAirOptRebuildFn(fn, xaAirOptApplySubstBlks(b1, 0n, nb, nth(1n, r), null)));
        if (al_truthy(xaAirOptLoopFnOkP(nfn))) {
          return nfn;
        } else {
          return xaAirR3ssEiScan(fn, blocks, al_wrap((b + 1n)), nb, idom, it, frefs, vt);
        }
      }
    }
  }
}

/** Partition `ps` into `(list drop-idx-m sub-m kept-ps)`. */
// local
function xaAirR3ssEiPart(ps: unknown, j: bigint, b: bigint, bn: unknown, blocks: readonly unknown[], nb: bigint, idom: unknown, frefs: unknown, vt: unknown, dm: unknown, sm: unknown, kept: unknown): unknown {
  if ((ps === null)) {
    return [dm, sm, reverse(kept)];
  } else {
    const p = head(ps);
    const pn = xaAirVParamName(p);
    const v = (frefs.has(pn) ? null : xaAirR3ssEiSame(xaAirUiv2Edges(blocks, 0n, nb, bn, j, null), pn, null));
    const ok = (
      (!(v === null))
        ? (
          al_eq(xaAirVOpTag(v), sym("imm-i"))
            ? true
            : (
              al_eq(xaAirVOpTag(v), sym("var"))
                ? (() => {
                  const db = nth(3n, xaAirVValEntry(xaAirVOpArg1(v), vt));
                  return (
                    (!(db === null))
                      ? ((db < 0n) ? true : ((!(db === b)) ? xaAirR1DomP(db, b, idom, nb) : null))
                      : null
                  );
                })()
                : null
            )
        )
        : null
    );
    return xaAirR3ssEiPart(tail(ps), al_wrap((j + 1n)), b, bn, blocks, nb, idom, frefs, vt, (al_truthy(ok) ? mapPut(dm, j, true) : dm), (al_truthy(ok) ? mapPut(sm, pn, v) : sm), (al_truthy(ok) ? kept : cons(p, kept)));
  }
}

/** Return the single non-self operand shared by all edges in `eds`, or nil. */
// local
function xaAirR3ssEiSame(eds: unknown, pn: unknown, cur: unknown): unknown {
  if ((eds === null)) {
    return cur;
  } else {
    const a = tail(head(eds));
    if ((al_eq(xaAirVOpTag(a), sym("var")) && al_equal(xaAirVOpArg1(a), pn))) {
      return xaAirR3ssEiSame(tail(eds), pn, cur);
    } else if (((cur === null) || al_equal(a, cur))) {
      return xaAirR3ssEiSame(tail(eds), pn, a);
    } else {
      return null;
    }
  }
}

/** Drop arg indices in `dm` from every `blk-ref` to `bn`. */
// local
function xaAirR3ssDropEdges(blocks: readonly unknown[], b: bigint, nb: bigint, bn: unknown, dm: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blocks, b);
    const tm = xaAirBlkTerm(blk);
    const ntm = (
      (tm === null)
        ? null
        : xaAirMkTerm(
          xaAirTermOp(tm),
          xaAirR3ssDropOps(xaAirTermArgs(tm), bn, dm, null),
          xaAirTermSrc(tm),
          xaAirTermAttrs(tm)
        )
    );
    return xaAirR3ssDropEdges(blocks, al_wrap((b + 1n)), nb, bn, dm, cons(
      xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), xaAirBlkInsts(blk), ntm, xaAirBlkAttrs(blk)),
      acc
    ));
  }
}

/** Rewrite `blk-ref`/`sw-arm` args targeting `bn` by dropping indices in `dm`. */
// local
function xaAirR3ssDropOps(ops: unknown, bn: unknown, dm: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return reverse(acc);
  } else {
    const o = head(ops);
    const tg = xaAirVOpTag(o);
    const no = ((al_eq(tg, sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(o)), bn)) ? [sym("blk-ref"), xaAirVOpArg1(o), xaAirR3ssFlt(nth(2n, o), 0n, dm, true, null)] : ((al_eq(tg, sym("sw-arm")) && al_equal(al_str(xaAirVOpArg1(nth(2n, o))), bn)) ? [
      sym("sw-arm"),
      nth(1n, o),
      [sym("blk-ref"), xaAirVOpArg1(nth(2n, o)), xaAirR3ssFlt(nth(2n, nth(2n, o)), 0n, dm, true, null)]
    ] : o));
    return xaAirR3ssDropOps(tail(ops), bn, dm, cons(no, acc));
  }
}

/** Keep elements of `xs` where `(has m j)` matches `(not neg)`. */
// local
function xaAirR3ssFlt(xs: unknown, j: bigint, m: unknown, neg: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaAirR3ssFlt(tail(xs), al_wrap((j + 1n)), m, neg, (
      al_truthy((al_truthy(neg) ? al_bool((!m.has(j))) : al_bool(m.has(j))))
        ? cons(head(xs), acc)
        : acc
    ));
  }
}

/** Map `H`'s param names to indices (nil if any param is referenced in a fact). */
// local
function xaAirR3ssPidx(ps: unknown, j: bigint, frefs: unknown, m: unknown): unknown {
  if ((ps === null)) {
    return m;
  } else {
    const pn = xaAirVParamName(head(ps));
    if (frefs.has(pn)) {
      return null;
    } else {
      return xaAirR3ssPidx(tail(ps), al_wrap((j + 1n)), frefs, mapPut(m, pn, j));
    }
  }
}

/** Verify every use of `p-idx` keys outside `h` lies in `dom_t` or `dom_f`, returning `(lt-m . lf-m)` or nil. */
// local
function xaAirR3ssChkUses(blocks: readonly unknown[], b: bigint, nb: bigint, h: bigint, pIdx: unknown, dt: unknown, df: unknown, lt: unknown, lf: unknown): unknown {
  if ((b >= nb)) {
    return cons(lt, lf);
  } else if ((b === h)) {
    return xaAirR3ssChkUses(blocks, al_wrap((b + 1n)), nb, h, pIdx, dt, df, lt, lf);
  } else {
    const blk = al_vec_ref(blocks, b);
    const iv = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const r1 = xaAirR3ssCuIs(iv, 0n, al_len(iv), pIdx, al_bool(dt.has(b)), al_bool(df.has(b)), lt, lf);
    const r2 = (
      ((r1 === null) || (tm === null))
        ? r1
        : xaAirR3ssCuOps(xaAirTermArgs(tm), pIdx, al_bool(dt.has(b)), al_bool(df.has(b)), head(r1), tail(r1))
    );
    if ((r2 === null)) {
      return null;
    } else {
      return xaAirR3ssChkUses(blocks, al_wrap((b + 1n)), nb, h, pIdx, dt, df, head(r2), tail(r2));
    }
  }
}

/** Check instruction args in one block for `xa-air-r3ss-chk-uses`. */
// local
function xaAirR3ssCuIs(iv: readonly unknown[], i: bigint, n: bigint, pIdx: unknown, inT: unknown, inF: unknown, lt: unknown, lf: unknown): unknown {
  if ((i >= n)) {
    return cons(lt, lf);
  } else {
    const r = xaAirR3ssCuOps(xaAirInstArgs(al_vec_ref(iv, i)), pIdx, inT, inF, lt, lf);
    if ((r === null)) {
      return null;
    } else {
      return xaAirR3ssCuIs(iv, al_wrap((i + 1n)), n, pIdx, inT, inF, head(r), tail(r));
    }
  }
}

/** Record `lt`/`lf` liveness of `p-idx` keys across operand list `ops`. */
// local
function xaAirR3ssCuOps(ops: unknown, pIdx: unknown, inT: unknown, inF: unknown, lt: unknown, lf: unknown): unknown {
  if ((ops === null)) {
    return cons(lt, lf);
  } else {
    const o = head(ops);
    const tg = xaAirVOpTag(o);
    if (al_eq(tg, sym("var"))) {
      const idx = (pIdx.get(xaAirVOpArg1(o)) ?? null);
      if (((idx === null) || (idx < 0n))) {
        if (((!(idx === null)) && (!al_truthy(inT)) && (!al_truthy(inF)))) {
          return null;
        } else {
          return xaAirR3ssCuOps(tail(ops), pIdx, inT, inF, lt, lf);
        }
      } else if (((!al_truthy(inT)) && (!al_truthy(inF)))) {
        return null;
      } else {
        return xaAirR3ssCuOps(tail(ops), pIdx, inT, inF, (al_truthy(inT) ? mapPut(lt, idx, true) : lt), (al_truthy(inF) ? mapPut(lf, idx, true) : lf));
      }
    } else if (al_eq(tg, sym("blk-ref"))) {
      return xaAirR3ssCuOps(xaAppendFast(nth(2n, o), tail(ops)), pIdx, inT, inF, lt, lf);
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirR3ssCuOps(cons(nth(2n, o), tail(ops)), pIdx, inT, inF, lt, lf);
    } else {
      return xaAirR3ssCuOps(tail(ops), pIdx, inT, inF, lt, lf);
    }
  }
}

/** Build renamed params + subst-map for one split arm (`lm`). */
// local
function xaAirR3ssMkArmPs(hps: unknown, j: bigint, lm: unknown, sfx: unknown, vt: unknown, ps: unknown, sm: unknown): unknown {
  if ((hps === null)) {
    return cons(reverse(ps), sm);
  } else if ((!lm.has(j))) {
    return xaAirR3ssMkArmPs(tail(hps), al_wrap((j + 1n)), lm, sfx, vt, ps, sm);
  } else {
    const p = head(hps);
    const pn = xaAirVParamName(p);
    const nn = xaAirOptLoopFreshBlk((pn + sfx), "", j, vt, new Map());
    return xaAirR3ssMkArmPs(tail(hps), al_wrap((j + 1n)), lm, sfx, mapPut(vt, nn, true), cons([nn, xaAirVParamType(p), xaAirVParamFacts(p)], ps), mapPut(sm, pn, [sym("var"), nn]));
  }
}

/** Static arm `'t`, `'f`, or `'u` for edge from `pb` passing `arg` to dispatch `(cmp pd k)`. */
// local
function xaAirR3ssEdgeDir(arg: unknown, pb: bigint, cmp: unknown, pd: unknown, k: unknown, dt: unknown, df: unknown, defM: unknown, swM: unknown, dm: unknown, idom: unknown, nb: bigint): unknown {
  if ((al_eq(xaAirVOpTag(arg), sym("imm-i")) && al_truthy(xaAirS3FixnumP(xaAirVOpArg1(arg))))) {
    const v = xaAirVOpArg1(arg);
    if (al_truthy((al_equal(cmp, "l.eq") ? al_bool((v === k)) : (al_equal(cmp, "l.ne") ? al_bool((!(v === k))) : (al_equal(cmp, "l.lt") ? al_bool((v < k)) : (al_equal(cmp, "l.le") ? al_bool((v <= k)) : (al_equal(cmp, "l.gt") ? al_bool((v > k)) : (al_equal(cmp, "l.ge") ? al_bool((v >= k)) : null)))))))) {
      return true;
    } else {
      return sym("f");
    }
  } else if ((al_eq(xaAirVOpTag(arg), sym("var")) && al_equal(xaAirVOpArg1(arg), pd))) {
    if (dt.has(pb)) {
      return true;
    } else if (df.has(pb)) {
      return sym("f");
    } else {
      return sym("u");
    }
  } else if ((al_eq(xaAirVOpTag(arg), sym("var")) &&
    (xaAirR3usSwAt([sym("var"), pd], pb, swM, dm, idom, nb) <= 61n))) {
    const ins = (defM.get(xaAirVOpArg1(arg)) ?? null);
    const iop = ((ins === null) ? "" : al_str(xaAirInstOp(ins)));
    const as = ((ins === null) ? null : xaAirInstArgs(ins));
    const d = (
      ((al_equal(iop, "l.add") || al_equal(iop, "l.sub")) &&
        (xaListLen(as) === 2n) &&
        al_equal(nth(0n, as), [sym("var"), pd]) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))) &&
        (xaAirVOpArg1(nth(1n, as)) >= -16n) &&
        (xaAirVOpArg1(nth(1n, as)) <= 16n))
        ? (al_equal(iop, "l.sub") ? al_wrap((0n - xaAirVOpArg1(nth(1n, as)))) : xaAirVOpArg1(nth(1n, as)))
        : 0n
    );
    if (((d > 0n) && dt.has(pb) && (al_equal(cmp, "l.gt") || al_equal(cmp, "l.ge")))) {
      return true;
    } else if (((d > 0n) && df.has(pb) && (al_equal(cmp, "l.lt") || al_equal(cmp, "l.le")))) {
      return sym("f");
    } else if (((d < 0n) && dt.has(pb) && (al_equal(cmp, "l.lt") || al_equal(cmp, "l.le")))) {
      return true;
    } else if (((d < 0n) && df.has(pb) && (al_equal(cmp, "l.gt") || al_equal(cmp, "l.ge")))) {
      return sym("f");
    } else {
      return sym("u");
    }
  } else {
    return sym("u");
  }
}

/** Redirect one `blk-ref` targeting `H` in block `pb`, returning `(list new-op ht-ed hf-ed)`. */
// local
function xaAirR3ssRwOne(o: unknown, pb: bigint, st: unknown, htEd: unknown, hfEd: unknown): unknown {
  if ((al_eq(xaAirVOpTag(o), sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(o)), al_vec_ref(st, 1n)))) {
    const as = nth(2n, o);
    const dir = xaAirR3ssEdgeDir(nth(al_vec_ref(st, 6n), as), pb, al_vec_ref(st, 7n), al_vec_ref(st, 8n), al_vec_ref(st, 9n), al_vec_ref(st, 10n), al_vec_ref(st, 11n), al_vec_ref(st, 18n), al_vec_ref(st, 19n), al_vec_ref(st, 20n), al_vec_ref(st, 21n), al_vec_ref(st, 22n));
    if (al_eq(dir, true)) {
      return [
        [sym("blk-ref"), al_vec_ref(st, 3n), xaAirR3ssFlt(as, 0n, al_vec_ref(st, 12n), null, null)],
        true,
        hfEd
      ];
    } else if (al_eq(dir, sym("f"))) {
      return [
        [sym("blk-ref"), al_vec_ref(st, 5n), xaAirR3ssFlt(as, 0n, al_vec_ref(st, 13n), null, null)],
        htEd,
        true
      ];
    } else {
      return [o, htEd, hfEd];
    }
  } else {
    return [o, htEd, hfEd];
  }
}

/** Redirect `blk-ref` edges to `H` in block `pb`, returning `(list ops ht-ed hf-ed)`. */
// local
function xaAirR3ssRwOps(ops: unknown, pb: bigint, st: unknown, htEd: unknown, hfEd: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return [reverse(acc), htEd, hfEd];
  } else {
    const o = head(ops);
    const r = (
      al_eq(xaAirVOpTag(o), sym("sw-arm"))
        ? (() => {
          const r1 = xaAirR3ssRwOne(nth(2n, o), pb, st, htEd, hfEd);
          return [[sym("sw-arm"), nth(1n, o), nth(0n, r1)], nth(1n, r1), nth(2n, r1)];
        })()
        : xaAirR3ssRwOne(o, pb, st, htEd, hfEd)
    );
    return xaAirR3ssRwOps(tail(ops), pb, st, nth(1n, r), nth(2n, r), cons(nth(0n, r), acc));
  }
}

/** True when prefix insts `iv[i..end)` are pure metadata-free scalar ops not in `frefs`/`skip`. */
// local
function xaAirR3ssPfxOk(iv: readonly unknown[], i: bigint, end: bigint, frefs: unknown, skip: unknown): unknown {
  if ((i >= end)) {
    return true;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const ds = xaAirInstDsts(ins);
    if ((pairp(ds) &&
      (tail(ds) === null) &&
      (xaAirInstFacts(ins) === null) &&
      (xaAirInstAttrs(ins) === null) &&
      (!frefs.has(xaAirVDstName(head(ds)))) &&
      (!(al_equal(xaAirVDstName(head(ds)), skip))) &&
      (al_equal(op, "l.shl") ||
        al_equal(op, "l.sar") ||
        al_equal(op, "l.and") ||
        al_equal(op, "l.or") ||
        al_equal(op, "l.xor") ||
        al_equal(op, "l.add") ||
        al_equal(op, "l.sub") ||
        al_equal(op, "l.val.bits")))) {
      return xaAirR3ssPfxOk(iv, al_wrap((i + 1n)), end, frefs, skip);
    } else {
      return null;
    }
  }
}

/** Clone prefix insts `iv[i..end)` with fresh dsts for one split arm, updating `sm`. */
// local
function xaAirR3ssClonePfx(iv: readonly unknown[], i: bigint, end: bigint, sfx: unknown, vt: unknown, sm: unknown, acc: unknown): unknown {
  if ((i >= end)) {
    return cons(reverse(acc), sm);
  } else {
    const ins = al_vec_ref(iv, i);
    const d0 = head(xaAirInstDsts(ins));
    const dn = xaAirVDstName(d0);
    const ndn = xaAirOptLoopFreshBlk((dn + sfx), "", i, vt, new Map());
    return xaAirR3ssClonePfx(iv, al_wrap((i + 1n)), end, sfx, mapPut(vt, ndn, true), mapPut(sm, dn, [sym("var"), ndn]), cons(
      xaAirMkInst(
        [[ndn, xaAirVDstType(d0)]],
        xaAirInstOp(ins),
        xaAirOptSubstOps(xaAirInstArgs(ins), sm, null),
        null,
        xaAirInstSrc(ins),
        null
      ),
      acc
    ));
  }
}

/** Add prefix dsts (`-1`) into `p-idx` or mark prefix-referenced header params live in `m`. */
// local
function xaAirR3ssPfxScan(iv: readonly unknown[], i: bigint, end: bigint, pIdx: unknown, mode: unknown, m: unknown): unknown {
  if ((i >= end)) {
    return m;
  } else {
    return xaAirR3ssPfxScan(iv, al_wrap((i + 1n)), end, pIdx, mode, (
      al_eq(mode, sym("idx"))
        ? mapPut(m, xaAirVDstName(head(xaAirInstDsts(al_vec_ref(iv, i)))), -1n)
        : head(xaAirR3ssCuOps(xaAirInstArgs(al_vec_ref(iv, i)), pIdx, true, null, m, m))
    ));
  }
}

/** Rewrite all blocks for one dispatch state-split of header `h`. */
// local
function xaAirR3ssRwBlks(blocks: readonly unknown[], b: bigint, nb: bigint, st: unknown, htEd: unknown, hfEd: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return [xaAirListToVec(reverse(acc)), htEd, hfEd];
  } else {
    const blk = al_vec_ref(blocks, b);
    const iv0 = xaAirBlkInsts(blk);
    const tm0 = xaAirBlkTerm(blk);
    const h = al_vec_ref(st, 0n);
    const bt = al_vec_ref(st, 2n);
    const bf = al_vec_ref(st, 4n);
    const lsm = ((al_vec_ref(st, 10n)).has(b) ? al_vec_ref(st, 16n) : ((al_vec_ref(st, 11n)).has(b) ? al_vec_ref(st, 17n) : null));
    const iv0b = ((b === h) ? xaAirListToVec([al_vec_ref(iv0, al_wrap((al_len(iv0) - 1n)))]) : (((b === bt) && pairp(al_vec_ref(st, 23n))) ? xaAirListToVec(xaAppendFast(al_vec_ref(st, 23n), reverse(xaAirOptGvnPrefix(iv0, 0n, al_len(iv0), null)))) : (((b === bf) && pairp(al_vec_ref(st, 24n))) ? xaAirListToVec(xaAppendFast(al_vec_ref(st, 24n), reverse(xaAirOptGvnPrefix(iv0, 0n, al_len(iv0), null)))) : iv0)));
    const iv1 = ((lsm === null) ? iv0b : xaAirOptSubstInstsIfChanged(iv0b, 0n, al_len(iv0b), lsm));
    const tm1 = (((tm0 === null) || (lsm === null)) ? tm0 : xaAirOptSubstTerm(tm0, lsm));
    const tr = ((b === h) ? (() => {
      const hvs = xaAirOptLoopParamVars(xaAirBlkParams(blk), null);
      return [
        xaAirMkTerm(
          "br",
          [
            head(xaAirTermArgs(tm0)),
            [sym("blk-ref"), al_vec_ref(st, 3n), xaAirR3ssFlt(hvs, 0n, al_vec_ref(st, 12n), null, null)],
            [sym("blk-ref"), al_vec_ref(st, 5n), xaAirR3ssFlt(hvs, 0n, al_vec_ref(st, 13n), null, null)]
          ],
          xaAirTermSrc(tm0),
          xaAirTermAttrs(tm0)
        ),
        htEd,
        hfEd
      ];
    })() : ((tm1 === null) ? [null, htEd, hfEd] : (() => {
      const rr = xaAirR3ssRwOps(xaAirTermArgs(tm1), b, st, htEd, hfEd, null);
      return [
        xaAirMkTerm(xaAirTermOp(tm1), nth(0n, rr), xaAirTermSrc(tm1), xaAirTermAttrs(tm1)),
        nth(1n, rr),
        nth(2n, rr)
      ];
    })()));
    const nps = ((b === bt) ? al_vec_ref(st, 14n) : ((b === bf) ? al_vec_ref(st, 15n) : xaAirBlkParams(blk)));
    const at0 = xaAirBlkAttrs(blk);
    const nat = (
      (((b === bt) || (b === bf)) && (!(al_truthy(xaAirVHasAttrP(at0, "loop-header")))))
        ? cons("loop-header", at0)
        : at0
    );
    return xaAirR3ssRwBlks(blocks, al_wrap((b + 1n)), nb, st, nth(1n, tr), nth(2n, tr), cons(xaAirMkBlk(b, xaAirBlkName(blk), nps, iv1, nth(0n, tr), nat), acc));
  }
}

/** Strip `"loop-header"` from split arms that received zero redirected edges. */
// local
function xaAirR3ssFixLh(blocks: readonly unknown[], bt: bigint, htEd: unknown, bf: bigint, hfEd: unknown): unknown {
  const e0 = (
    al_truthy(htEd)
      ? new Map()
      : (() => {
        const bk = al_vec_ref(blocks, bt);
        return mapPut(new Map(), bt, xaAirMkBlk(
          bt,
          xaAirBlkName(bk),
          xaAirBlkParams(bk),
          xaAirBlkInsts(bk),
          xaAirBlkTerm(bk),
          xaAirR3ssRmLh(xaAirBlkAttrs(bk), null)
        ));
      })()
  );
  const e1 = (
    al_truthy(hfEd)
      ? e0
      : (() => {
        const bk = al_vec_ref(blocks, bf);
        return mapPut(e0, bf, xaAirMkBlk(
          bf,
          xaAirBlkName(bk),
          xaAirBlkParams(bk),
          xaAirBlkInsts(bk),
          xaAirBlkTerm(bk),
          xaAirR3ssRmLh(xaAirBlkAttrs(bk), null)
        ));
      })()
  );
  if ((al_len(e1) === 0n)) {
    return blocks;
  } else {
    return xaAirR2ApplyEdits(blocks, 0n, al_len(blocks), e1, null);
  }
}

/** Remove `"loop-header"` from an attribute list. */
// local
function xaAirR3ssRmLh(at: unknown, acc: unknown): unknown {
  if ((at === null)) {
    return reverse(acc);
  } else if (al_equal(head(at), "loop-header")) {
    return xaAirR3ssRmLh(tail(at), acc);
  } else {
    return xaAirR3ssRmLh(tail(at), cons(head(at), acc));
  }
}

/** Count back-edges in `eds` passing constant `(i k)`. */
// local
function xaAirR3ssCntEqT(eds: unknown, body: unknown, k: unknown, nt: bigint): bigint {
  if ((eds === null)) {
    return nt;
  } else {
    const e = head(eds);
    return xaAirR3ssCntEqT(tail(eds), body, k, (
      (body.has(head(e)) &&
        al_eq(xaAirVOpTag(tail(e)), sym("imm-i")) &&
        al_equal(xaAirVOpArg1(tail(e)), k))
        ? al_wrap((nt + 1n))
        : nt
    ));
  }
}

/** Preheader dispatch specialization for unknown-entry `pre -> H` when `>= 2` back-edges pass `(i k)`. */
// local
function xaAirR3ssPeelEntry(fn: unknown, blocks: readonly unknown[], nb: bigint, h: bigint, hnm: unknown, dp: bigint, k: unknown, predsM: unknown, hm: unknown, bi: unknown, idom: unknown, rn: unknown, it: unknown, vt: unknown): unknown {
  const hb = al_vec_ref(blocks, h);
  const hat = xaAirBlkAttrs(hb);
  const fat = xaAirFnAttrs(fn);
  const body = xaAirOptLicmBodyWl((hm.get(h) ?? null), mapPut(new Map(), h, true), predsM, rn);
  const outs = xaAirOptLicmOutsidePreds((predsM.get(h) ?? null), body, null);
  const pre = (
    (pairp(outs) &&
      (tail(outs) === null) &&
      (!(head(outs) === h)) &&
      (!(al_truthy(xaAirVHasAttrP(hat, "r3ss-peeled")))) &&
      (!(al_truthy(xaAirVHasAttrP(hat, "cold")))) &&
      (!(al_truthy(xaAirVHasAttrP(fat, "opt-size")))) &&
      (!(al_truthy(xaAirVHasAttrP(fat, "wproof-body")))) &&
      (nb <= 800n))
      ? head(outs)
      : -1n
  );
  const preEa = ((pre >= 0n) ? xaAirOptLoopEdgeArgs(al_vec_ref(blocks, pre), hnm) : sym("no"));
  const need = (
    al_bool((pre >= 0n)) &&
    (
      pairp(preEa) &&
      (
        al_bool((!(nth(dp, preEa) === null))) &&
        (
          al_bool((!(al_eq(xaAirVOpTag(nth(dp, preEa)), sym("imm-i"))))) &&
          al_bool((xaAirR3ssCntEqT(xaAirUiv2Edges(blocks, 0n, nb, hnm, dp, null), body, k, 0n) >= 2n))
        )
      )
    )
  );
  const dsr = (al_truthy(need) ? xaAirR3wgDomSet(blocks, 0n, nb, h, idom, it, new Map(), 0n) : null);
  const dset = (((!(dsr === null)) && (tail(dsr) <= 500n)) ? head(dsr) : null);
  const dks = ((dset === null) ? null : mapKeys(dset));
  const db = ((dset === null) ? null : xaAirR3wgDset(dks, -1n, 0n, blocks, new Map(), new Map()));
  const ok = (
    (!(db === null))
      ? (
        al_truthy(xaAirR2uNoEsc(blocks, 0n, nb, dset, head(db)))
          ? xaAirR2uFactsCleanP(fn, blocks, head(db))
          : null
      )
      : null
  );
  if ((!al_truthy(ok))) {
    return null;
  } else {
    const sfx = xaAirR2PickSfx("_sp", mapKeys(head(db)), mapKeys(tail(db)), vt, bi, 0n);
    const vren = xaAirR2uBuildVren(mapKeys(head(db)), sfx, new Map());
    const dpNm = xaAirOptLoopFreshBlk((hnm + "_spd"), "", h, bi, new Map());
    const dps = head(xaAirR3ssMkArmPs(xaAirBlkParams(hb), 0n, xaAirR3mbAllSlots(xaAirBlkParams(hb), 0n, new Map()), "_sdp", vt, null, new Map()));
    const dpvs = xaAirOptLoopParamVars(dps, null);
    const cnm = head(xaAirOptFreshVar("_spc_", 0n, vt));
    const dblk = xaAirMkBlk(
      -1n,
      dpNm,
      dps,
      xaAirListToVec([xaAirMkInst([[cnm, "b1"]], "l.eq", [nth(dp, dpvs), [sym("imm-i"), k]], null, null, null)]),
      xaAirMkTerm(
        "br",
        [
          [sym("var"), cnm],
          [sym("blk-ref"), (hnm + sfx), xaAirUivSetNth(dpvs, dp, [sym("imm-i"), k], null)],
          [sym("blk-ref"), hnm, dpvs]
        ],
        null,
        null
      ),
      null
    );
    const fblks = xaAirR3mlClone(dks, h, "r3ss-peeled", blocks, vren, tail(db), sfx, null, null, null, nb, null, null);
    const npre = xaAirOptLoopRetarget(al_vec_ref(blocks, pre), mapPut(new Map(), hnm, dpNm), null, null);
    const f1 = xaAirOptLFnCore(
      xaAirOptRebuildFn(
        fn,
        xaAirOptLAppendBlks(
          xaAirR3mlMarkCold(blocks, 0n, nb, h, "r3ss-peeled", pre, npre, dset, null),
          0n,
          nb,
          cons(dblk, fblks),
          null
        )
      )
    );
    if (al_truthy(xaAirOptLoopFnOkP(f1))) {
      return f1;
    } else {
      return null;
    }
  }
}

/** Try state-splitting the first eligible dispatch loop-header in `hdrs`. */
// local
function xaAirR3ssScan(hdrs: unknown, fn: unknown, blocks: readonly unknown[], nb: bigint, predsM: unknown, hm: unknown, bi: unknown, idom: unknown, pc: unknown, rn: unknown, it: unknown, frefs: unknown, defM: unknown, ucntM: unknown, swM: unknown, dm: unknown, vt: unknown): unknown {
  if ((hdrs === null)) {
    return null;
  } else {
    const h = head(hdrs);
    const hb = al_vec_ref(blocks, h);
    const hat = xaAirBlkAttrs(hb);
    const hnm = al_str(xaAirBlkName(hb));
    const his = xaAirBlkInsts(hb);
    const ni = al_len(his);
    const htm = xaAirBlkTerm(hb);
    const hps = xaAirBlkParams(hb);
    const ok0 = (
      (h > 0n)
        ? (
          al_truthy(xaAirVHasAttrP(hat, "loop-header"))
            ? (
              al_bool((!(al_truthy(xaAirVHasAttrP(hat, "lv-bce-fh"))))) &&
              (
                al_bool((!(al_truthy(xaAirVHasAttrP(hat, "handler"))))) &&
                (
                  al_bool((!(al_truthy(xaAirVHasAttrP(hat, "cold"))))) &&
                  (
                    al_bool((!it.has(hnm))) &&
                    (
                      al_bool((ni >= 1n)) &&
                      (
                        al_bool((ni <= 5n)) &&
                        (
                          pairp(hps) &&
                          (
                            al_bool((!(htm === null))) &&
                            (al_equal(al_str(xaAirTermOp(htm)), "br") && al_bool((xaAirTermAttrs(htm) === null)))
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
    );
    if ((!al_truthy(ok0))) {
      return xaAirR3ssScan(tail(hdrs), fn, blocks, nb, predsM, hm, bi, idom, pc, rn, it, frefs, defM, ucntM, swM, dm, vt);
    } else {
      const ci = al_vec_ref(his, al_wrap((ni - 1n)));
      const cmp = al_str(xaAirInstOp(ci));
      const cas = xaAirInstArgs(ci);
      const cds = xaAirInstDsts(ci);
      const tas = xaAirTermArgs(htm);
      const pIdx0 = xaAirR3ssPidx(hps, 0n, frefs, new Map());
      const ok1 = (
        (!(pIdx0 === null))
          ? (
            pairp(cds)
              ? (
                (tail(cds) === null)
                  ? (
                    al_equal((ucntM.get(xaAirVDstName(head(cds))) ?? null), 1n)
                      ? (
                        (al_equal(cmp, "l.eq") ||
                          al_equal(cmp, "l.ne") ||
                          al_equal(cmp, "l.lt") ||
                          al_equal(cmp, "l.le") ||
                          al_equal(cmp, "l.gt") ||
                          al_equal(cmp, "l.ge"))
                          ? (
                            (xaListLen(cas) === 2n)
                              ? (
                                al_eq(xaAirVOpTag(nth(0n, cas)), sym("var"))
                                  ? (
                                    pIdx0.has(xaAirVOpArg1(nth(0n, cas)))
                                      ? (
                                        al_eq(xaAirVOpTag(nth(1n, cas)), sym("imm-i"))
                                          ? (
                                            al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, cas))))
                                              ? (
                                                al_truthy(xaAirR3ssPfxOk(his, 0n, al_wrap((ni - 1n)), frefs, xaAirVOpArg1(nth(0n, cas))))
                                                  ? (
                                                    al_bool((xaListLen(tas) === 3n)) &&
                                                    (
                                                      al_equal(nth(0n, tas), [sym("var"), xaAirVDstName(head(cds))]) &&
                                                      (
                                                        al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")) &&
                                                        (
                                                          al_bool((nth(2n, nth(1n, tas)) === null)) &&
                                                          (al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref")) && al_bool((nth(2n, nth(2n, tas)) === null)))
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
      const btnm = (al_truthy(ok1) ? al_str(xaAirVOpArg1(nth(1n, tas))) : "");
      const bfnm = (al_truthy(ok1) ? al_str(xaAirVOpArg1(nth(2n, tas))) : "");
      const bt = (al_truthy(ok1) ? (bi.get(btnm) ?? null) : null);
      const bf = (al_truthy(ok1) ? (bi.get(bfnm) ?? null) : null);
      const ok2 = (
        al_truthy(ok1)
          ? (
            al_bool((!(bt === null))) &&
            (
              al_bool((!(bf === null))) &&
              (
                al_bool((!(bt === h))) &&
                (
                  al_bool((!(bf === h))) &&
                  (
                    al_bool((!(bt === bf))) &&
                    (
                      al_equal((pc.get(bt) ?? null), 1n) &&
                      (
                        al_equal((pc.get(bf) ?? null), 1n) &&
                        (
                          al_bool((xaAirBlkParams(al_vec_ref(blocks, bt)) === null)) &&
                          (
                            al_bool((xaAirBlkParams(al_vec_ref(blocks, bf)) === null)) &&
                            (
                              al_bool((!it.has(btnm))) &&
                              (
                                al_bool((!it.has(bfnm))) &&
                                (
                                  al_bool((!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(blocks, bt)), "handler"))))) &&
                                  (
                                    al_bool((!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(blocks, bf)), "handler"))))) &&
                                    (
                                      al_bool((!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(blocks, bt)), "loop-header"))))) &&
                                      al_bool((!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(blocks, bf)), "loop-header")))))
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
          : null
      );
      const dt = (al_truthy(ok2) ? head(xaAirR3wgDomSet(blocks, 0n, nb, bt, idom, it, new Map(), 0n)) : null);
      const df = (al_truthy(ok2) ? head(xaAirR3wgDomSet(blocks, 0n, nb, bf, idom, it, new Map(), 0n)) : null);
      const cu = (
        ((!(dt === null)) && (!(df === null)))
          ? xaAirR3ssChkUses(blocks, 0n, nb, h, xaAirR3ssPfxScan(his, 0n, al_wrap((ni - 1n)), pIdx0, sym("idx"), pIdx0), dt, df, new Map(), new Map())
          : null
      );
      if ((cu === null)) {
        return xaAirR3ssScan(tail(hdrs), fn, blocks, nb, predsM, hm, bi, idom, pc, rn, it, frefs, defM, ucntM, swM, dm, vt);
      } else {
        const pd = xaAirVOpArg1(nth(0n, cas));
        const dp = (pIdx0.get(pd) ?? null);
        const kv = xaAirVOpArg1(nth(1n, cas));
        const peeled = (
          al_equal(cmp, "l.eq")
            ? xaAirR3ssPeelEntry(fn, blocks, nb, h, hnm, dp, kv, predsM, hm, bi, idom, rn, it, vt)
            : null
        );
        if ((!(peeled === null))) {
          return peeled;
        } else {
          const lt = xaAirR3ssPfxScan(his, 0n, al_wrap((ni - 1n)), pIdx0, sym("live"), head(cu));
          const lf = xaAirR3ssPfxScan(his, 0n, al_wrap((ni - 1n)), pIdx0, sym("live"), tail(cu));
          const tp = xaAirR3ssMkArmPs(hps, 0n, lt, "_st", vt, null, new Map());
          const fp = xaAirR3ssMkArmPs(hps, 0n, lf, "_sf", vt, null, new Map());
          const pt = xaAirR3ssClonePfx(his, 0n, al_wrap((ni - 1n)), "_pst", vt, tail(tp), null);
          const pf = xaAirR3ssClonePfx(his, 0n, al_wrap((ni - 1n)), "_psf", vt, tail(fp), null);
          const rw = xaAirR3ssRwBlks(blocks, 0n, nb, [
            h,
            hnm,
            bt,
            btnm,
            bf,
            bfnm,
            dp,
            cmp,
            pd,
            kv,
            dt,
            df,
            lt,
            lf,
            head(tp),
            head(fp),
            tail(pt),
            tail(pf),
            defM,
            swM,
            dm,
            idom,
            nb,
            head(pt),
            head(pf)
          ], null, null, null);
          if (((!(al_truthy(nth(1n, rw)))) && (!(al_truthy(nth(2n, rw)))))) {
            return xaAirR3ssScan(tail(hdrs), fn, blocks, nb, predsM, hm, bi, idom, pc, rn, it, frefs, defM, ucntM, swM, dm, vt);
          } else {
            const f1 = xaAirOptLCfgDce(xaAirOptRebuildFn(fn, xaAirR3ssFixLh(nth(0n, rw), bt, nth(1n, rw), bf, nth(2n, rw))));
            if (al_truthy(xaAirOptLoopFnOkP(f1))) {
              return f1;
            } else {
              return xaAirR3ssScan(tail(hdrs), fn, blocks, nb, predsM, hm, bi, idom, pc, rn, it, frefs, defM, ucntM, swM, dm, vt);
            }
          }
        }
      }
    }
  }
}

/** Run `rem` rounds of state-machine loop-header splitting + invariant param elimination. */
// local
function xaAirR3ssRounds(fn: unknown, rem: bigint): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  if (((rem <= 0n) || (nb < 4n) || al_truthy(xaAirOptHasHandlerP(blocks, 0n, nb)))) {
    return fn;
  } else {
    const bi = xaAirFnBlkidx(fn);
    const vt = xaAirFnValtbl(fn);
    const pri = xaAirOptBlksPri(blocks, bi);
    const predsM = nth(0n, pri);
    const rpo = nth(1n, pri);
    const idom = nth(2n, pri);
    if (((!(xaListLen(rpo) === nb)) || al_truthy(xaAirOptRpoHasHcaseP(rpo, blocks)))) {
      return fn;
    } else {
      const hm = xaAirOptLicmBackedges(rpo, blocks, bi, idom, new Map());
      const hdrs = xaAirOptLicmHeaders(rpo, hm, null);
      const pc = xaAirOptLDpPredCounts(blocks, 0n, nb, bi, new Map());
      const rn = xaAirOptBuildRpoNum(rpo, 0n, new Map());
      const it = xaAirDbpInstTgtsBlks(blocks, 0n, nb, new Map());
      const frefs = xaAirUivFactRefs(fn, blocks, 0n, nb, xaAirDbpMarkPfacts(xaAirFnParams(fn), new Map()));
      const defM = nth(0n, xaAirR1ScanBlks(blocks, 0n, nb, new Map(), new Map(), new Map(), new Map()));
      const ucntM = head(xaAirR1UcntBlks(blocks, 0n, nb, new Map(), new Map()));
      const lenM = xaAirBpObjlenDefBlk(blocks, 0n, nb, vt, new Map());
      const dm = xaAirR3usDomw(blocks, 0n, nb, bi, pc, defM, lenM, new Map());
      const sw2 = xaAirR3usSwPass(blocks, 0n, nb, xaAirR3usSwPass(blocks, 0n, nb, new Map(), dm, idom, defM, lenM, vt), dm, idom, defM, lenM, vt);
      const hit = xaAirR3ssScan(hdrs, fn, blocks, nb, predsM, hm, bi, idom, pc, rn, it, frefs, defM, ucntM, sw2, dm, vt);
      if ((hit === null)) {
        return fn;
      } else {
        return xaAirR3ssRounds(xaAirR3ssElimInv(hit, 4n), al_wrap((rem - 1n)));
      }
    }
  }
}

/** Public Pass 2 entry: state-machine loop-header dispatch splitting. */
export function xaAirOptR3StateSplitFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    return xaAirR3ssRounds(xaAirR3ssElimInv(fn, 4n), 4n);
  }
}

/** True when every block in `bids` has zero calls, allocs, resizes, or `< 11`-offset stores. */
// local
function xaAirR3mbPureBodyP(bids: unknown, blocks: readonly unknown[]): unknown {
  if ((bids === null)) {
    return true;
  } else if (al_truthy(xaAirR3mbPureIvP(xaAirBlkInsts(al_vec_ref(blocks, head(bids))), 0n, al_len(xaAirBlkInsts(al_vec_ref(blocks, head(bids))))))) {
    return xaAirR3mbPureBodyP(tail(bids), blocks);
  } else {
    return null;
  }
}

/** True when `iv[i..n)` contains no call, alloc, safepoint, barrier, volatile/atomic op, or `< 11`-offset store. */
// local
function xaAirR3mbPureIvP(iv: readonly unknown[], i: bigint, n: bigint): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const info = xaAirOpInfo(op);
    const rem = ((pairp(as) && al_eq(xaAirVOpTag(head(as)), sym("imm-type"))) ? tail(as) : as);
    const bad = (
      (info === null)
        ? true
        : al_or(
          xaAirVAnyCallOpP(op),
          () => (
            al_bool((!((nth(5n, info) & 481n) === 0n))) ||
            (
              al_bool((!((nth(4n, info) & 156n) === 0n))) ||
              (
                al_equal(op, "l.memcpy") ||
                (
                  al_equal(op, "l.memset") ||
                  (
                    al_equal(op, "l.tc.store") ||
                    (
                      al_equal(op, "l.store.wb") ||
                      (
                        (
                          (al_equal(op, "l.store") || al_equal(op, "v.store")) &&
                          (
                            al_bool((xaListLen(rem) < 2n)) ||
                            (
                              al_bool((!(al_eq(xaAirVOpTag(nth(1n, rem)), sym("imm-i"))))) ||
                              (
                                al_bool((!(al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, rem))))))) ||
                                al_bool((xaAirVOpArg1(nth(1n, rem)) < 11n))
                              )
                            )
                          )
                        ) ||
                        (
                          al_equal(op, "l.storex") &&
                          (
                            al_bool((xaListLen(rem) < 5n)) ||
                            (
                              al_bool((!(al_eq(xaAirVOpTag(nth(3n, rem)), sym("imm-i"))))) ||
                              (
                                al_bool((!(al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(3n, rem))))))) ||
                                al_bool((xaAirVOpArg1(nth(3n, rem)) < 11n))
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
    if (al_truthy(bad)) {
      return null;
    } else {
      return xaAirR3mbPureIvP(iv, al_wrap((i + 1n)), n);
    }
  }
}

/** Mode 3A: collect dominating `L >= kmin` facts for `len-m` vars. */
// local
function xaAirR3mbDaScan(blocks: readonly unknown[], b: bigint, nb: bigint, h: bigint, bi: unknown, idom: unknown, pc: unknown, defM: unknown, lenM: unknown, km: unknown): unknown {
  if ((b >= nb)) {
    return km;
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blocks, b));
    const tas = ((tm === null) ? null : xaAirTermArgs(tm));
    const okb = (
      al_bool((!(tm === null))) &&
      (
        al_equal(al_str(xaAirTermOp(tm)), "br") &&
        (
          al_bool((xaListLen(tas) >= 3n)) &&
          (
            al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")) &&
            (
              al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")) &&
              al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref"))
            )
          )
        )
      )
    );
    const ci = (al_truthy(okb) ? (defM.get(xaAirVOpArg1(nth(0n, tas))) ?? null) : null);
    const cop = ((ci === null) ? "" : al_str(xaAirInstOp(ci)));
    const cas = ((ci === null) ? null : xaAirInstArgs(ci));
    const tid = (al_truthy(okb) ? (bi.get(al_str(xaAirVOpArg1(nth(1n, tas)))) ?? null) : null);
    const fid = (al_truthy(okb) ? (bi.get(al_str(xaAirVOpArg1(nth(2n, tas)))) ?? null) : null);
    const k1 = (
      ((!(tid === null)) &&
        al_equal((pc.get(tid) ?? null), 1n) &&
        al_truthy(xaAirR1DomP(tid, h, idom, nb)))
        ? xaAirR3mbDaAdd(cop, cas, true, lenM, km)
        : km
    );
    const k2 = (
      ((!(fid === null)) &&
        al_equal((pc.get(fid) ?? null), 1n) &&
        al_truthy(xaAirR1DomP(fid, h, idom, nb)))
        ? xaAirR3mbDaAdd(cop, cas, null, lenM, k1)
        : k1
    );
    return xaAirR3mbDaScan(blocks, al_wrap((b + 1n)), nb, h, bi, idom, pc, defM, lenM, k2);
  }
}

/** Record a dominating `L >= lo` bound from one comparison edge. */
// local
function xaAirR3mbDaAdd(cop: unknown, cas: unknown, onT: unknown, lenM: unknown, km: unknown): unknown {
  if ((!((xaListLen(cas) === 2n) &&
    al_eq(xaAirVOpTag(nth(0n, cas)), sym("var")) &&
    lenM.has(xaAirVOpArg1(nth(0n, cas))) &&
    al_eq(xaAirVOpTag(nth(1n, cas)), sym("imm-i")) &&
    al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, cas))))))) {
    return km;
  } else {
    const lv = xaAirVOpArg1(nth(0n, cas));
    const k = xaAirVOpArg1(nth(1n, cas));
    const old = (km.get(lv) ?? null);
    const lo = ((al_truthy(onT) && (al_equal(cop, "l.gt") || al_equal(cop, "l.ugt")) && (k >= 0n)) ? al_wrap((k + 1n)) : ((al_truthy(onT) && (al_equal(cop, "l.ge") || al_equal(cop, "l.uge")) && (k >= 1n)) ? k : (((!al_truthy(onT)) && (al_equal(cop, "l.lt") || al_equal(cop, "l.ult")) && (k >= 1n)) ? k : (((!al_truthy(onT)) && (al_equal(cop, "l.le") || al_equal(cop, "l.ule")) && (k >= 0n)) ? al_wrap((k + 1n)) : 0n))));
    if (((lo > 0n) && ((old === null) || (lo > old)))) {
      return mapPut(km, lv, lo);
    } else {
      return km;
    }
  }
}

/** Fold proven constant/masked `l.ult` checks across pure loop blocks (Mode 3A). */
// local
function xaAirR3mbDaBlks(bids: unknown, blocks: readonly unknown[], km: unknown, defM: unknown, edits: unknown, chg: unknown): unknown {
  if ((bids === null)) {
    return cons(edits, chg);
  } else {
    const b = head(bids);
    const blk = (edits.has(b) ? (edits.get(b) ?? null) : al_vec_ref(blocks, b));
    const r = xaAirR3mbDaFoldIs(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), km, defM, null, null);
    return xaAirR3mbDaBlks(tail(bids), blocks, km, defM, (
      al_truthy(tail(r))
        ? mapPut(edits, b, xaAirMkBlk(
          b,
          xaAirBlkName(blk),
          xaAirBlkParams(blk),
          head(r),
          xaAirBlkTerm(blk),
          xaAirBlkAttrs(blk)
        ))
        : edits
    ), (al_truthy(chg) ? chg : tail(r)));
  }
}

/** Fold `(l.ult C L)`, `(l.ult (l.and _ M) L)`, `(l.ult (l.sar (l.and _ M8) 3) L)`, and `(l.ult (l.add (l.and _ M) O) L)`. */
// local
function xaAirR3mbDaFoldIs(iv: readonly unknown[], i: bigint, n: bigint, km: unknown, defM: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return cons(xaAirListToVec(reverse(acc)), chg);
  } else {
    const ins = al_vec_ref(iv, i);
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    const lo = (
      (al_equal(al_str(xaAirInstOp(ins)), "l.ult") &&
        pairp(ds) &&
        (tail(ds) === null) &&
        (xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("var")))
        ? (km.get(xaAirVOpArg1(nth(1n, as))) ?? null)
        : null
    );
    const hit = (
      (lo === null)
        ? null
        : (() => {
          const a0 = nth(0n, as);
          if ((al_eq(xaAirVOpTag(a0), sym("imm-i")) && al_truthy(xaAirS3FixnumP(xaAirVOpArg1(a0))))) {
            return (al_bool((xaAirVOpArg1(a0) >= 0n)) && al_bool((xaAirVOpArg1(a0) < lo)));
          } else if (al_eq(xaAirVOpTag(a0), sym("var"))) {
            const di = (defM.get(xaAirVOpArg1(a0)) ?? null);
            const dop = ((di === null) ? "" : al_str(xaAirInstOp(di)));
            const das = ((di === null) ? null : xaAirInstArgs(di));
            if ((al_equal(dop, "l.and") &&
              (xaListLen(das) === 2n) &&
              al_eq(xaAirVOpTag(nth(1n, das)), sym("imm-i")) &&
              al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, das)))))) {
              return (al_bool((xaAirVOpArg1(nth(1n, das)) >= 0n)) && al_bool((xaAirVOpArg1(nth(1n, das)) < lo)));
            } else if ((al_equal(dop, "l.sar") &&
              (xaListLen(das) === 2n) &&
              al_eq(xaAirVOpTag(nth(0n, das)), sym("var")) &&
              al_equal(nth(1n, das), [sym("imm-i"), 3n]))) {
              const ai = (defM.get(xaAirVOpArg1(nth(0n, das))) ?? null);
              const aas = (((!(ai === null)) && al_equal(al_str(xaAirInstOp(ai)), "l.and")) ? xaAirInstArgs(ai) : null);
              return (
                (xaListLen(aas) === 2n)
                  ? (
                    al_eq(xaAirVOpTag(nth(1n, aas)), sym("imm-i"))
                      ? (
                        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, aas))))
                          ? (
                            al_bool((xaAirVOpArg1(nth(1n, aas)) >= 0n)) &&
                            al_bool(((xaAirVOpArg1(nth(1n, aas)) >> 3n) < lo))
                          )
                          : null
                      )
                      : null
                  )
                  : null
              );
            } else if ((al_equal(dop, "l.add") &&
              (xaListLen(das) === 2n) &&
              al_eq(xaAirVOpTag(nth(0n, das)), sym("var")) &&
              al_eq(xaAirVOpTag(nth(1n, das)), sym("imm-i")) &&
              al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, das)))) &&
              (xaAirVOpArg1(nth(1n, das)) >= 0n) &&
              (xaAirVOpArg1(nth(1n, das)) <= 1024n))) {
              const ai = (defM.get(xaAirVOpArg1(nth(0n, das))) ?? null);
              const aas = (((!(ai === null)) && al_equal(al_str(xaAirInstOp(ai)), "l.and")) ? xaAirInstArgs(ai) : null);
              return (
                (xaListLen(aas) === 2n)
                  ? (
                    al_eq(xaAirVOpTag(nth(1n, aas)), sym("imm-i"))
                      ? (
                        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, aas))))
                          ? (() => {
                            const m = xaAirVOpArg1(nth(1n, aas));
                            const o = xaAirVOpArg1(nth(1n, das));
                            return (al_bool((m >= 0n)) && (al_bool((m < lo)) && al_bool((o < al_wrap((lo - m))))));
                          })()
                          : null
                      )
                      : null
                  )
                  : null
              );
            } else {
              return null;
            }
          } else {
            return null;
          }
        })()
    );
    return xaAirR3mbDaFoldIs(iv, al_wrap((i + 1n)), n, km, defM, cons(
      (
        al_truthy(hit)
          ? xaAirMkInst(
            ds,
            "l.eq",
            [[sym("imm-i"), 0n], [sym("imm-i"), 0n]],
            xaAirInstFacts(ins),
            xaAirInstSrc(ins),
            xaAirInstAttrs(ins)
          )
          : ins
      ),
      acc
    ), (al_truthy(chg) ? chg : hit));
  }
}

/** Mode 3A driver: zero-cloning dominating-fact arena BCE across pure loops. */
// local
function xaAirR3mbDomArena(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const bi = xaAirFnBlkidx(fn);
  const vt = xaAirFnValtbl(fn);
  if (((nb < 3n) || al_truthy(xaAirOptHasHandlerP(blocks, 0n, nb)))) {
    return fn;
  } else {
    const pri = xaAirOptBlksPri(blocks, bi);
    const predsM = nth(0n, pri);
    const rpo = nth(1n, pri);
    const idom = nth(2n, pri);
    if (((!(xaListLen(rpo) === nb)) || al_truthy(xaAirOptRpoHasHcaseP(rpo, blocks)))) {
      return fn;
    } else {
      const hm = xaAirOptLicmBackedges(rpo, blocks, bi, idom, new Map());
      const hdrs = xaAirOptLicmHeaders(rpo, hm, null);
      const pc = xaAirOptLDpPredCounts(blocks, 0n, nb, bi, new Map());
      const rn = xaAirOptBuildRpoNum(rpo, 0n, new Map());
      const defM = nth(0n, xaAirR1ScanBlks(blocks, 0n, nb, new Map(), new Map(), new Map(), new Map()));
      const lenM = xaAirBpObjlenDefBlk(blocks, 0n, nb, vt, new Map());
      const r = xaAirR3mbDaHdrs(hdrs, blocks, nb, predsM, hm, bi, idom, pc, rn, defM, lenM, new Map(), null);
      if ((!al_truthy(tail(r)))) {
        return fn;
      } else {
        const f1 = xaAirOptLFnCore(xaAirOptRebuildFn(fn, xaAirR2ApplyEdits(blocks, 0n, nb, head(r), null)));
        if (al_truthy(xaAirOptLoopFnOkP(f1))) {
          return f1;
        } else {
          return fn;
        }
      }
    }
  }
}

/** Walk loop headers for Mode 3A dominating-arena BCE. */
// local
function xaAirR3mbDaHdrs(hdrs: unknown, blocks: readonly unknown[], nb: bigint, predsM: unknown, hm: unknown, bi: unknown, idom: unknown, pc: unknown, rn: unknown, defM: unknown, lenM: unknown, edits: unknown, chg: unknown): unknown {
  if ((hdrs === null)) {
    return cons(edits, chg);
  } else {
    const h = head(hdrs);
    const km = xaAirR3mbDaScan(blocks, 0n, nb, h, bi, idom, pc, defM, lenM, new Map());
    const bks = (
      (al_len(km) === 0n)
        ? null
        : mapKeys(xaAirOptLicmBodyWl((hm.get(h) ?? null), mapPut(new Map(), h, true), predsM, rn))
    );
    if (((bks === null) || (!(al_truthy(xaAirR3mbPureBodyP(bks, blocks)))))) {
      return xaAirR3mbDaHdrs(tail(hdrs), blocks, nb, predsM, hm, bi, idom, pc, rn, defM, lenM, edits, chg);
    } else {
      const r = xaAirR3mbDaBlks(bks, blocks, km, defM, edits, chg);
      return xaAirR3mbDaHdrs(tail(hdrs), blocks, nb, predsM, hm, bi, idom, pc, rn, defM, lenM, head(r), tail(r));
    }
  }
}

/** Constant step `k` (`-2..2`) if `op` is `p`, `p +/- k`, or `(l.sar (l.add/sub (l.shl p 3) 8*k) 3)`, else `99`. */
// local
function xaAirR3mbStep(op: unknown, p: unknown, defM: unknown): bigint {
  if ((!(al_eq(xaAirVOpTag(op), sym("var"))))) {
    return 99n;
  } else if (al_equal(xaAirVOpArg1(op), p)) {
    return 0n;
  } else {
    const ins = (defM.get(xaAirVOpArg1(op)) ?? null);
    const iop = ((ins === null) ? "" : al_str(xaAirInstOp(ins)));
    const as = ((ins === null) ? null : xaAirInstArgs(ins));
    if (((al_equal(iop, "l.add") || al_equal(iop, "l.sub")) &&
      (xaListLen(as) === 2n) &&
      al_equal(nth(0n, as), [sym("var"), p]) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))) &&
      (xaAirVOpArg1(nth(1n, as)) >= -2n) &&
      (xaAirVOpArg1(nth(1n, as)) <= 2n))) {
      if (al_equal(iop, "l.sub")) {
        return al_wrap((0n - xaAirVOpArg1(nth(1n, as))));
      } else {
        return xaAirVOpArg1(nth(1n, as));
      }
    } else if ((al_equal(iop, "l.sar") &&
      (xaListLen(as) === 2n) &&
      al_equal(nth(1n, as), [sym("imm-i"), 3n]) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")))) {
      const ai = (defM.get(xaAirVOpArg1(nth(0n, as))) ?? null);
      const aop = ((ai === null) ? "" : al_str(xaAirInstOp(ai)));
      const aas = ((ai === null) ? null : xaAirInstArgs(ai));
      if (((al_equal(aop, "l.add") || al_equal(aop, "l.sub")) &&
        (xaListLen(aas) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, aas)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, aas)), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, aas)))) &&
        ((xaAirVOpArg1(nth(1n, aas)) & 7n) === 0n) &&
        (xaAirVOpArg1(nth(1n, aas)) >= -16n) &&
        (xaAirVOpArg1(nth(1n, aas)) <= 16n) &&
        al_truthy((() => {
          const si = (defM.get(xaAirVOpArg1(nth(0n, aas))) ?? null);
          return (
            al_bool((!(si === null))) &&
            (
              al_equal(al_str(xaAirInstOp(si)), "l.shl") &&
              al_equal(xaAirInstArgs(si), [[sym("var"), p], [sym("imm-i"), 3n]])
            )
          );
        })()))) {
        const k = (xaAirVOpArg1(nth(1n, aas)) >> 3n);
        if (al_equal(aop, "l.sub")) {
          return al_wrap((0n - k));
        } else {
          return k;
        }
      } else {
        return 99n;
      }
    } else {
      return 99n;
    }
  }
}

/** Match header `h` guard on `i64` param `idx` (`'up` or `'down`), accepting `nz-d` (`idx == 0`) strictly on `'up` for `idx`. */
// local
function xaAirR3mbHdrGuard(h: bigint, blocks: readonly unknown[], bi: unknown, body: unknown, defM: unknown): unknown {
  const hb = al_vec_ref(blocks, h);
  const his = xaAirBlkInsts(hb);
  const tm = xaAirBlkTerm(hb);
  const hps = xaAirBlkParams(hb);
  if (((tm === null) ||
    (!(al_equal(al_str(xaAirTermOp(tm)), "br"))) ||
    (hps === null) ||
    (al_len(his) === 0n))) {
    return null;
  } else {
    const tas = xaAirTermArgs(tm);
    const c0 = (
      ((xaListLen(tas) >= 3n) && al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")))
        ? xaAirVOpArg1(nth(0n, tas))
        : ""
    );
    const ci = (defM.get(c0) ?? null);
    const cop = ((ci === null) ? "" : al_str(xaAirInstOp(ci)));
    const cas = ((ci === null) ? null : xaAirInstArgs(ci));
    const f0 = (
      ((xaListLen(tas) >= 3n) && al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref")))
        ? (bi.get(al_str(xaAirVOpArg1(nth(2n, tas)))) ?? null)
        : null
    );
    if ((al_equal(cop, "l.eq") &&
      (xaListLen(cas) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, cas)), sym("var")) &&
      al_equal(nth(1n, cas), [sym("imm-i"), 0n]) &&
      (!(f0 === null)) &&
      (!(f0 === h)) &&
      (xaAirBlkParams(al_vec_ref(blocks, f0)) === null))) {
      const g = xaAirR3mbCmpBlk(f0, hps, blocks, bi, body, defM);
      if (((g === null) ||
        (!(al_eq(head(g), sym("up")))) ||
        (!(al_equal(nth(0n, cas), [sym("var"), nth(1n, g)]))))) {
        return null;
      } else {
        return xaAppendFast(g, [c0]);
      }
    } else {
      const g = xaAirR3mbCmpBlk(h, hps, blocks, bi, body, defM);
      if ((g === null)) {
        return null;
      } else {
        return xaAppendFast(g, [null]);
      }
    }
  }
}

/** Index of `i64` param `pn` in `ps`, or `-1`. */
// local
function xaAirR3mbPpos(ps: unknown, pn: unknown, j: bigint): bigint {
  if ((ps === null)) {
    return -1n;
  } else if ((al_equal(xaAirVParamName(head(ps)), pn) && al_equal(al_str(xaAirVParamType(head(ps))), "i64"))) {
    return j;
  } else {
    return xaAirR3mbPpos(tail(ps), pn, al_wrap((j + 1n)));
  }
}

/** Match `'up` (`idx [+1] < lim`) or `'down` (`idx >= lo`) loop exit compare in block `b` using `body` membership. */
// local
function xaAirR3mbCmpBlk(b: bigint, hps: unknown, blocks: readonly unknown[], bi: unknown, body: unknown, defM: unknown): unknown {
  const tm = xaAirBlkTerm(al_vec_ref(blocks, b));
  const tas = ((tm === null) ? null : xaAirTermArgs(tm));
  if (((tm === null) ||
    (!(al_equal(al_str(xaAirTermOp(tm)), "br"))) ||
    (xaListLen(tas) < 3n) ||
    (!(al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")))) ||
    (!(al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")))) ||
    (!(al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref")))))) {
    return null;
  } else {
    const ci = (defM.get(xaAirVOpArg1(nth(0n, tas))) ?? null);
    const cop = ((ci === null) ? "" : al_str(xaAirInstOp(ci)));
    const cas = ((ci === null) ? null : xaAirInstArgs(ci));
    const tid = (bi.get(al_str(xaAirVOpArg1(nth(1n, tas)))) ?? null);
    const fid = (bi.get(al_str(xaAirVOpArg1(nth(2n, tas)))) ?? null);
    if (((tid === null) || (fid === null) || (!(xaListLen(cas) === 2n)))) {
      return null;
    } else {
      const a0 = nth(0n, cas);
      const a1 = nth(1n, cas);
      const tIn = al_bool(body.has(tid));
      const fIn = al_bool(body.has(fid));
      const iv0 = ((!(al_eq(xaAirVOpTag(a0), sym("var")))) ? null : ((xaAirR3mbPpos(hps, xaAirVOpArg1(a0), 0n) >= 0n) ? cons(xaAirVOpArg1(a0), 0n) : (() => {
        const ai = (defM.get(xaAirVOpArg1(a0)) ?? null);
        const aas = (((!(ai === null)) && al_equal(al_str(xaAirInstOp(ai)), "l.add")) ? xaAirInstArgs(ai) : null);
        if (((xaListLen(aas) === 2n) &&
          al_eq(xaAirVOpTag(nth(0n, aas)), sym("var")) &&
          al_equal(nth(1n, aas), [sym("imm-i"), 1n]) &&
          (xaAirR3mbPpos(hps, xaAirVOpArg1(nth(0n, aas)), 0n) >= 0n))) {
          return cons(xaAirVOpArg1(nth(0n, aas)), 1n);
        } else {
          return null;
        }
      })()));
      if ((iv0 === null)) {
        return null;
      } else {
        const idx = head(iv0);
        const off = tail(iv0);
        const ip = xaAirR3mbPpos(hps, idx, 0n);
        const lp = (al_eq(xaAirVOpTag(a1), sym("var")) ? xaAirR3mbPpos(hps, xaAirVOpArg1(a1), 0n) : -1n);
        const loOk = (
          al_eq(xaAirVOpTag(a1), sym("var"))
            ? true
            : (
              al_eq(xaAirVOpTag(a1), sym("imm-i"))
                ? (al_truthy(xaAirS3FixnumP(xaAirVOpArg1(a1))) ? al_bool((xaAirVOpArg1(a1) >= 0n)) : null)
                : null
            )
        );
        if ((al_equal(cop, "l.ge") &&
          (off === 0n) &&
          al_truthy(fIn) &&
          ((lp >= 0n) || al_eq(xaAirVOpTag(a1), sym("var"))))) {
          return [sym("up"), idx, ip, a1, lp, 0n, fid];
        } else if ((al_equal(cop, "l.lt") && al_truthy(tIn) && ((lp >= 0n) || al_eq(xaAirVOpTag(a1), sym("var"))))) {
          return [sym("up"), idx, ip, a1, lp, off, tid];
        } else if ((al_equal(cop, "l.lt") && (off === 0n) && al_truthy(fIn) && al_truthy(loOk))) {
          return [sym("down"), idx, ip, a1, lp, 0n, fid];
        } else if ((al_equal(cop, "l.ge") && (off === 0n) && al_truthy(tIn) && al_truthy(loOk))) {
          return [sym("down"), idx, ip, a1, lp, 0n, tid];
        } else {
          return null;
        }
      }
    }
  }
}

/** Verify every back-edge advances `idx` (and optional `lim`) monotonically inside `tbid` (never both `ks > 0` and `ls < 0`). */
// local
function xaAirR3mbAllBacks(backs: unknown, h: bigint, hnm: unknown, dir: unknown, idx: unknown, ip: bigint, lim: unknown, lp: bigint, tbid: bigint, blocks: readonly unknown[], idom: unknown, nb: bigint, defM: unknown, s: bigint, ld: bigint): unknown {
  if ((backs === null)) {
    if ((s === 0n)) {
      return null;
    } else {
      return cons(s, ld);
    }
  } else {
    const pb = head(backs);
    const ea = xaAirOptLoopEdgeArgs(al_vec_ref(blocks, pb), hnm);
    if ((!pairp(ea))) {
      return null;
    } else {
      const ks = xaAirR3mbStep(nth(ip, ea), idx, defM);
      const ls = ((lp >= 0n) ? xaAirR3mbStep(nth(lp, ea), xaAirVOpArg1(lim), defM) : 0n);
      const inT = xaAirR1DomP(tbid, pb, idom, nb);
      const ok = (al_eq(dir, sym("up")) ? (
        al_truthy(((ks === 0n) ? true : (al_truthy(inT) ? (al_bool((ks === 1n)) || al_bool((ks === 2n))) : null)))
          ? (
            al_truthy(((ls === 0n) ? true : (al_truthy(inT) ? al_bool((ls === -2n)) : null)))
              ? (
                al_bool((!((ks > 0n) && (ls < 0n)))) &&
                (al_bool((ks === 0n)) || (al_bool((s === 0n)) || al_bool((ks === s))))
              )
              : null
          )
          : null
      ) : (al_eq(dir, sym("down")) ? (
        al_truthy(((ks === 0n) ? true : (al_truthy(inT) ? al_bool((ks === -1n)) : null)))
          ? al_bool((ls === 0n))
          : null
      ) : null));
      if ((!al_truthy(ok))) {
        return null;
      } else {
        return xaAirR3mbAllBacks(tail(backs), h, hnm, dir, idx, ip, lim, lp, tbid, blocks, idom, nb, defM, ((ks === 0n) ? s : ks), ((ls === 0n) ? ld : ls));
      }
    }
  }
}

/** True when `a0` of `(l.ult a0 L)` inside `tbid` is guaranteed `<u L` by Mode-3B spec `sp` (`lim - 2` requires `s == 2` or `off == 1`). */
// local
function xaAirR3mbUltHitP(a0: unknown, b: bigint, sp: unknown, idom: unknown, nb: bigint, defM: unknown): unknown {
  if ((!(al_truthy(xaAirR1DomP(al_vec_ref(sp, 6n), b, idom, nb))))) {
    return null;
  } else {
    const dir = al_vec_ref(sp, 0n);
    const idx = al_vec_ref(sp, 1n);
    const lim = al_vec_ref(sp, 2n);
    const s = al_vec_ref(sp, 3n);
    const ld = al_vec_ref(sp, 4n);
    const base = al_vec_ref(sp, 7n);
    if (al_eq(dir, sym("up"))) {
      const ki = xaAirR3mbStep(a0, idx, defM);
      const kl = (al_eq(xaAirVOpTag(lim), sym("var")) ? xaAirR3mbStep(a0, xaAirVOpArg1(lim), defM) : 99n);
      return (
        al_bool((ki === 0n)) ||
        (
          (al_bool((s === 2n)) && al_bool((ki === 1n))) ||
          (
            al_bool((ld === -2n)) &&
            (
              al_bool((kl === -1n)) ||
              (al_bool((kl === -2n)) && (al_bool((s === 2n)) || al_bool((al_vec_ref(sp, 5n) === 1n))))
            )
          )
        )
      );
    } else if (al_eq(dir, sym("down"))) {
      if ((base === null)) {
        return al_bool((xaAirR3mbStep(a0, idx, defM) === 0n));
      } else {
        return (
          al_eq(xaAirVOpTag(a0), sym("var"))
            ? (() => {
              const di = (defM.get(xaAirVOpArg1(a0)) ?? null);
              const as = (((!(di === null)) && al_equal(al_str(xaAirInstOp(di)), "l.add")) ? xaAirInstArgs(di) : null);
              return (
                al_bool((xaListLen(as) === 2n)) &&
                (
                  (al_equal(nth(0n, as), [sym("var"), base]) && al_equal(nth(1n, as), [sym("var"), idx])) ||
                  (al_equal(nth(1n, as), [sym("var"), base]) && al_equal(nth(0n, as), [sym("var"), idx]))
                )
              );
            })()
            : null
        );
      }
    } else {
      return null;
    }
  }
}

/** Count foldable `l.ult` sites in `bids` (or locate optional `'down` invariant `base` when `sp` is nil). */
// local
function xaAirR3mbScanHits(bids: unknown, blocks: readonly unknown[], sp: unknown, idx: unknown, lv: unknown, idom: unknown, nb: bigint, defM: unknown, acc: unknown): unknown {
  if ((bids === null)) {
    return acc;
  } else {
    const b = head(bids);
    const iv = xaAirBlkInsts(al_vec_ref(blocks, b));
    const r = xaAirR3mbScanIs(iv, 0n, al_len(iv), b, sp, idx, lv, idom, nb, defM, acc);
    if (((sp === null) && (!(r === null)))) {
      return r;
    } else {
      return xaAirR3mbScanHits(tail(bids), blocks, sp, idx, lv, idom, nb, defM, r);
    }
  }
}

/** Instruction scan helper for `xa-air-r3mb-scan-hits`. */
// local
function xaAirR3mbScanIs(iv: readonly unknown[], i: bigint, n: bigint, b: bigint, sp: unknown, idx: unknown, lv: unknown, idom: unknown, nb: bigint, defM: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const ins = al_vec_ref(iv, i);
    const as = xaAirInstArgs(ins);
    const ok = (
      al_equal(al_str(xaAirInstOp(ins)), "l.ult") &&
      (
        al_bool((xaListLen(as) === 2n)) &&
        al_equal(nth(1n, as), [sym("var"), ((sp === null) ? lv : al_vec_ref(sp, 8n))])
      )
    );
    if ((!(sp === null))) {
      return xaAirR3mbScanIs(iv, al_wrap((i + 1n)), n, b, sp, idx, lv, idom, nb, defM, (
        (al_truthy(ok) && al_truthy(xaAirR3mbUltHitP(nth(0n, as), b, sp, idom, nb, defM)))
          ? al_wrap((acc + 1n))
          : acc
      ));
    } else {
      const di = (
        (al_truthy(ok) && al_eq(xaAirVOpTag(nth(0n, as)), sym("var")))
          ? (defM.get(xaAirVOpArg1(nth(0n, as))) ?? null)
          : null
      );
      const das = (((!(di === null)) && al_equal(al_str(xaAirInstOp(di)), "l.add")) ? xaAirInstArgs(di) : null);
      const b0 = (((xaListLen(das) === 2n) &&
        al_equal(nth(1n, das), [sym("var"), idx]) &&
        al_eq(xaAirVOpTag(nth(0n, das)), sym("var"))) ? xaAirVOpArg1(nth(0n, das)) : (((xaListLen(das) === 2n) &&
        al_equal(nth(0n, das), [sym("var"), idx]) &&
        al_eq(xaAirVOpTag(nth(1n, das)), sym("var"))) ? xaAirVOpArg1(nth(1n, das)) : null));
      if ((!(b0 === null))) {
        return b0;
      } else {
        return xaAirR3mbScanIs(iv, al_wrap((i + 1n)), n, b, sp, idx, lv, idom, nb, defM, acc);
      }
    }
  }
}

/** Pick first dominating `len-m` var `L` with `>= 1` foldable `l.ult` site in `bks`. */
// local
function xaAirR3mbPickLen(lks: unknown, bks: unknown, h: bigint, blocks: readonly unknown[], dir: unknown, idx: unknown, lim: unknown, s: bigint, ld: bigint, off: bigint, tbid: bigint, nzD: unknown, idom: unknown, nb: bigint, defM: unknown, lenM: unknown, vt: unknown): unknown {
  if ((lks === null)) {
    return null;
  } else {
    const lv = head(lks);
    const lb = (lenM.get(lv) ?? null);
    if (((lb === null) || (lb === h) || (!(al_truthy(xaAirR1DomP(lb, h, idom, nb)))))) {
      return xaAirR3mbPickLen(tail(lks), bks, h, blocks, dir, idx, lim, s, ld, off, tbid, nzD, idom, nb, defM, lenM, vt);
    } else {
      const sp0 = [dir, idx, lim, s, ld, off, tbid, null, lv, nzD];
      if ((xaAirR3mbScanHits(bks, blocks, sp0, idx, lv, idom, nb, defM, 0n) > 0n)) {
        return sp0;
      } else {
        const bs = (
          al_eq(dir, sym("down"))
            ? xaAirR3mbScanHits(bks, blocks, null, idx, lv, idom, nb, defM, null)
            : null
        );
        const bdb = ((bs === null) ? null : nth(3n, xaAirVValEntry(bs, vt)));
        const sp1 = (
          ((!(bs === null)) &&
            (!(bdb === null)) &&
            ((bdb < 0n) || ((!(bdb === h)) && al_truthy(xaAirR1DomP(bdb, h, idom, nb)))))
            ? [dir, idx, lim, s, ld, off, tbid, bs, lv, nzD]
            : null
        );
        if (((!(sp1 === null)) && (xaAirR3mbScanHits(bks, blocks, sp1, idx, lv, idom, nb, defM, 0n) > 0n))) {
          return sp1;
        } else {
          return xaAirR3mbPickLen(tail(lks), bks, h, blocks, dir, idx, lim, s, ld, off, tbid, nzD, idom, nb, defM, lenM, vt);
        }
      }
    }
  }
}

/** Fold proven `l.ult`, `nz-d`, and nowrap `shl3`-step `l.sar 3` on `idx` (and `'up` `lim`) inside cloned fast `body` blocks. */
// local
function xaAirR3mbFoldIs(iv: readonly unknown[], i: bigint, n: bigint, b: bigint, sp: unknown, idom: unknown, nb: bigint, defM: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    const one = (pairp(ds) && al_bool((tail(ds) === null)));
    const dn = (al_truthy(one) ? xaAirVDstName(head(ds)) : "");
    const nzD = al_vec_ref(sp, 9n);
    const idx = al_vec_ref(sp, 1n);
    const isS3 = (
      al_truthy(one)
        ? (
          al_equal(op, "l.sar") &&
          (
            al_bool((xaListLen(as) === 2n)) &&
            (al_equal(nth(1n, as), [sym("imm-i"), 3n]) && al_eq(xaAirVOpTag(nth(0n, as)), sym("var")))
          )
        )
        : null
    );
    const ki = (al_truthy(isS3) ? xaAirR3mbStep([sym("var"), dn], idx, defM) : 99n);
    const kl = (
      (al_eq(al_vec_ref(sp, 0n), sym("up")) &&
        al_truthy(isS3) &&
        (ki === 99n) &&
        al_eq(xaAirVOpTag(al_vec_ref(sp, 2n)), sym("var")))
        ? xaAirR3mbStep([sym("var"), dn], xaAirVOpArg1(al_vec_ref(sp, 2n)), defM)
        : 99n
    );
    const ni = (((!(nzD === null)) && al_equal(dn, nzD)) ? xaAirMkInst(
      ds,
      "l.eq",
      [[sym("imm-i"), 0n], [sym("imm-i"), 1n]],
      xaAirInstFacts(ins),
      xaAirInstSrc(ins),
      xaAirInstAttrs(ins)
    ) : ((al_truthy(one) &&
      al_equal(op, "l.ult") &&
      (xaListLen(as) === 2n) &&
      al_equal(nth(1n, as), [sym("var"), al_vec_ref(sp, 8n)]) &&
      al_truthy(xaAirR3mbUltHitP(nth(0n, as), b, sp, idom, nb, defM))) ? xaAirMkInst(
      ds,
      "l.eq",
      [[sym("imm-i"), 0n], [sym("imm-i"), 0n]],
      xaAirInstFacts(ins),
      xaAirInstSrc(ins),
      xaAirInstAttrs(ins)
    ) : (((ki >= -2n) && (ki <= 2n) && (!(ki === 0n))) ? xaAirMkInst(ds, "l.add", [[sym("var"), idx], [sym("imm-i"), ki]], null, xaAirInstSrc(ins), null) : (((kl >= -2n) && (kl <= 2n) && (!(kl === 0n))) ? xaAirMkInst(ds, "l.add", [al_vec_ref(sp, 2n), [sym("imm-i"), kl]], null, xaAirInstSrc(ins), null) : ins))));
    return xaAirR3mbFoldIs(iv, al_wrap((i + 1n)), n, b, sp, idom, nb, defM, cons(ni, acc));
  }
}

/** Chain dispatch guard clauses (`(insts . b1-var)`) into `br` blocks targeting `fast-ref` or `slow-ref`. */
// local
function xaAirR3mbChain(cls: unknown, k: bigint, dpNm: unknown, dps: unknown, slowRef: unknown, fastRef: unknown, acc: unknown): unknown {
  const cl = head(cls);
  const nm = ((k === 0n) ? dpNm : (dpNm + "_d" + al_str(k)));
  const tref = (
    (tail(cls) === null)
      ? fastRef
      : [sym("blk-ref"), (dpNm + "_d" + al_str(al_wrap((k + 1n)))), null]
  );
  const blk = xaAirMkBlk(
    -1n,
    nm,
    ((k === 0n) ? dps : null),
    xaAirListToVec(head(cl)),
    xaAirMkTerm("br", [[sym("var"), tail(cl)], tref, slowRef], null, null),
    null
  );
  if ((tail(cls) === null)) {
    return reverse(cons(blk, acc));
  } else {
    return xaAirR3mbChain(tail(cls), al_wrap((k + 1n)), dpNm, dps, slowRef, fastRef, cons(blk, acc));
  }
}

/** Build Mode-3B preheader dispatch blocks checking all overflow-free entry bounds. */
// local
function xaAirR3mbDisp(dpNm: unknown, hnm: unknown, fnm: unknown, hps: unknown, ip: bigint, lp: bigint, sp: unknown, vt: unknown): unknown {
  const dps = head(xaAirR3ssMkArmPs(hps, 0n, xaAirR3mbAllSlots(hps, 0n, new Map()), "_mbd", vt, null, new Map()));
  const dpvs = xaAirOptLoopParamVars(dps, null);
  const io = nth(ip, dpvs);
  const lo = ((lp >= 0n) ? nth(lp, dpvs) : al_vec_ref(sp, 2n));
  const lv = [sym("var"), al_vec_ref(sp, 8n)];
  const f0 = xaAirOptFreshVar("_mbc_", 0n, vt);
  const f1 = xaAirOptFreshVar("_mbc_", tail(f0), vt);
  const f2 = xaAirOptFreshVar("_mbc_", tail(f1), vt);
  const f3 = xaAirOptFreshVar("_mbc_", tail(f2), vt);
  const f4 = xaAirOptFreshVar("_mbc_", tail(f3), vt);
  const f5 = xaAirOptFreshVar("_mbc_", tail(f4), vt);
  const c0 = head(f0);
  const c1 = head(f1);
  const c2 = head(f2);
  const c3 = head(f3);
  const c4 = head(f4);
  const c5 = head(f5);
  const cls = (
    al_eq(al_vec_ref(sp, 0n), sym("up"))
      ? (() => {
        const cl0 = [
          cons(
            [
              xaAirMkInst(
                [[c0, "b1"]],
                "l.ge",
                [io, [sym("imm-i"), ((al_vec_ref(sp, 9n) === null) ? 0n : 1n)]],
                null,
                null,
                null
              )
            ],
            c0
          ),
          cons([xaAirMkInst([[c1, "b1"]], "l.ule", [io, lo], null, null, null)], c1),
          cons([xaAirMkInst([[c2, "b1"]], "l.ule", [lo, lv], null, null, null)], c2)
        ];
        if (((al_vec_ref(sp, 3n) === 2n) && (al_vec_ref(sp, 5n) === 0n))) {
          return xaAppendFast(
            cl0,
            [
              cons(
                [
                  xaAirMkInst([[c3, "i64"]], "l.xor", [io, lo], null, null, null),
                  xaAirMkInst([[c4, "i64"]], "l.and", [[sym("var"), c3], [sym("imm-i"), 1n]], null, null, null),
                  xaAirMkInst([[c5, "b1"]], "l.eq", [[sym("var"), c4], [sym("imm-i"), 0n]], null, null, null)
                ],
                c5
              )
            ]
          );
        } else {
          return cl0;
        }
      })()
      : (() => {
        const bs = al_vec_ref(sp, 7n);
        const cl0 = (
          al_eq(xaAirVOpTag(lo), sym("imm-i"))
            ? null
            : [cons([xaAirMkInst([[c0, "b1"]], "l.ge", [lo, [sym("imm-i"), 0n]], null, null, null)], c0)]
        );
        if ((bs === null)) {
          return xaAppendFast(cl0, [cons([xaAirMkInst([[c1, "b1"]], "l.ult", [io, lv], null, null, null)], c1)]);
        } else {
          return xaAppendFast(
            cl0,
            [
              cons([xaAirMkInst([[c1, "b1"]], "l.ge", [io, [sym("imm-i"), 0n]], null, null, null)], c1),
              cons([xaAirMkInst([[c2, "b1"]], "l.ult", [[sym("var"), bs], lv], null, null, null)], c2),
              cons(
                [
                  xaAirMkInst([[c3, "i64"]], "l.add", [[sym("var"), bs], io], null, null, null),
                  xaAirMkInst([[c4, "b1"]], "l.ult", [[sym("var"), c3], lv], null, null, null)
                ],
                c4
              )
            ]
          );
        }
      })()
  );
  return xaAirR3mbChain(cls, 0n, dpNm, dps, [sym("blk-ref"), hnm, dpvs], [sym("blk-ref"), fnm, dpvs], null);
}

/** Build a full index map `0..len(ps)-1 -> t`. */
// local
function xaAirR3mbAllSlots(ps: unknown, j: bigint, m: unknown): unknown {
  if ((ps === null)) {
    return m;
  } else {
    return xaAirR3mbAllSlots(tail(ps), al_wrap((j + 1n)), mapPut(m, j, true));
  }
}

/** Try Mode-3B preheader-versioned multi-latch BCE on the first eligible loop header in `hdrs` (`ml-only` prioritizes outer/multi-latch). */
// local
function xaAirR3mbVerHdrs(hdrs: unknown, fn: unknown, blocks: readonly unknown[], nb: bigint, predsM: unknown, hm: unknown, bi: unknown, idom: unknown, pc: unknown, rn: unknown, it: unknown, defM: unknown, lenM: unknown, lks: unknown, vt: unknown, mlOnly: unknown): unknown {
  if ((hdrs === null)) {
    return null;
  } else {
    const h = head(hdrs);
    const hb = al_vec_ref(blocks, h);
    const hnm = al_str(xaAirBlkName(hb));
    const hat = xaAirBlkAttrs(hb);
    const backs = (hm.get(h) ?? null);
    const body = xaAirOptLicmBodyWl(backs, mapPut(new Map(), h, true), predsM, rn);
    const bks = mapKeys(body);
    const outs = xaAirOptLicmOutsidePreds((predsM.get(h) ?? null), body, null);
    const pre = (
      ((h > 0n) &&
        ((!al_truthy(mlOnly)) || pairp(tail(backs))) &&
        pairp(outs) &&
        (tail(outs) === null) &&
        (!(head(outs) === h)) &&
        al_truthy(xaAirVHasAttrP(hat, "loop-header")) &&
        (!(al_truthy(xaAirVHasAttrP(hat, "r3mlb-done")))) &&
        (!(al_truthy(xaAirVHasAttrP(hat, "cold")))) &&
        (!(al_truthy(xaAirVHasAttrP(hat, "handler")))) &&
        (!it.has(hnm)) &&
        al_truthy(xaAirR3mbPureBodyP(bks, blocks)))
        ? head(outs)
        : -1n
    );
    const gd = ((pre >= 0n) ? xaAirR3mbHdrGuard(h, blocks, bi, body, defM) : null);
    const br = (
      (gd === null)
        ? null
        : xaAirR3mbAllBacks(backs, h, hnm, nth(0n, gd), nth(1n, gd), nth(2n, gd), nth(3n, gd), nth(4n, gd), nth(6n, gd), blocks, idom, nb, defM, 0n, 0n)
    );
    const limOk = (
      (!(br === null))
        ? (
          (nth(4n, gd) >= 0n)
            ? true
            : (
              al_eq(xaAirVOpTag(nth(3n, gd)), sym("imm-i"))
                ? true
                : (() => {
                  const ldb = nth(3n, xaAirVValEntry(xaAirVOpArg1(nth(3n, gd)), vt));
                  return (
                    (!(ldb === null))
                      ? ((ldb < 0n) ? true : ((!(ldb === h)) ? xaAirR1DomP(ldb, h, idom, nb) : null))
                      : null
                  );
                })()
            )
        )
        : null
    );
    const sp = (
      al_truthy(limOk)
        ? xaAirR3mbPickLen(lks, bks, h, blocks, nth(0n, gd), nth(1n, gd), nth(3n, gd), head(br), tail(br), nth(5n, gd), nth(6n, gd), nth(7n, gd), idom, nb, defM, lenM, vt)
        : null
    );
    const dsr = ((sp === null) ? null : xaAirR3wgDomSet(blocks, 0n, nb, h, idom, it, new Map(), 0n));
    const dset = (((!(dsr === null)) && (tail(dsr) <= 900n)) ? head(dsr) : null);
    const dks = ((dset === null) ? null : mapKeys(dset));
    const db = ((dset === null) ? null : xaAirR3wgDset(dks, -1n, 0n, blocks, new Map(), new Map()));
    const ok = (
      (!(db === null))
        ? (
          al_truthy(xaAirR2uNoEsc(blocks, 0n, nb, dset, head(db)))
            ? xaAirR2uFactsCleanP(fn, blocks, head(db))
            : null
        )
        : null
    );
    if ((!al_truthy(ok))) {
      return xaAirR3mbVerHdrs(tail(hdrs), fn, blocks, nb, predsM, hm, bi, idom, pc, rn, it, defM, lenM, lks, vt, mlOnly);
    } else {
      const sfx = xaAirR2PickSfx("_mlf", mapKeys(head(db)), mapKeys(tail(db)), vt, bi, 0n);
      const vren = xaAirR2uBuildVren(mapKeys(head(db)), sfx, new Map());
      const dpNm = xaAirOptLoopFreshBlk((hnm + "_mld"), "", h, bi, new Map());
      const dblks = xaAirR3mbDisp(dpNm, hnm, (hnm + sfx), xaAirBlkParams(hb), nth(2n, gd), nth(4n, gd), sp, vt);
      const fblks = xaAirR3mlClone(dks, h, "r3mlb-done", blocks, vren, tail(db), sfx, sp, body, idom, nb, defM, null);
      const npre = xaAirOptLoopRetarget(al_vec_ref(blocks, pre), mapPut(new Map(), hnm, dpNm), null, null);
      const f1 = xaAirOptLFnCore(
        xaAirOptRebuildFn(
          fn,
          xaAirOptLAppendBlks(
            xaAirR3mlMarkCold(blocks, 0n, nb, h, "r3mlb-done", pre, npre, dset, null),
            0n,
            nb,
            xaAppendFast(dblks, fblks),
            null
          )
        )
      );
      if (al_truthy(xaAirOptLoopFnOkP(f1))) {
        return f1;
      } else {
        return xaAirR3mbVerHdrs(tail(hdrs), fn, blocks, nb, predsM, hm, bi, idom, pc, rn, it, defM, lenM, lks, vt, mlOnly);
      }
    }
  }
}

/** Run `rem` rounds of Mode-3B preheader-versioned multi-latch BCE (multi-latch headers before inner single-latch). */
// local
function xaAirR3mbVerRounds(fn: unknown, rem: bigint): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const at = xaAirFnAttrs(fn);
  if (((rem <= 0n) ||
    (nb < 4n) ||
    (nb > 1600n) ||
    al_truthy(xaAirVHasAttrP(at, "opt-size")) ||
    al_truthy(xaAirVHasAttrP(at, "wproof-body")) ||
    al_truthy(xaAirOptHasHandlerP(blocks, 0n, nb)))) {
    return fn;
  } else {
    const bi = xaAirFnBlkidx(fn);
    const vt = xaAirFnValtbl(fn);
    const pri = xaAirOptBlksPri(blocks, bi);
    const predsM = nth(0n, pri);
    const rpo = nth(1n, pri);
    const idom = nth(2n, pri);
    if (((!(xaListLen(rpo) === nb)) || al_truthy(xaAirOptRpoHasHcaseP(rpo, blocks)))) {
      return fn;
    } else {
      const hm = xaAirOptLicmBackedges(rpo, blocks, bi, idom, new Map());
      const hdrs = xaAirOptLicmHeaders(rpo, hm, null);
      const pc = xaAirOptLDpPredCounts(blocks, 0n, nb, bi, new Map());
      const rn = xaAirOptBuildRpoNum(rpo, 0n, new Map());
      const it = xaAirDbpInstTgtsBlks(blocks, 0n, nb, new Map());
      const defM = nth(0n, xaAirR1ScanBlks(blocks, 0n, nb, new Map(), new Map(), new Map(), new Map()));
      const lenM = xaAirBpObjlenDefBlk(blocks, 0n, nb, vt, new Map());
      const lks = mapKeys(lenM);
      const hit = (() => {
        const h0 = xaAirR3mbVerHdrs(hdrs, fn, blocks, nb, predsM, hm, bi, idom, pc, rn, it, defM, lenM, lks, vt, true);
        if ((!(h0 === null))) {
          return h0;
        } else {
          return xaAirR3mbVerHdrs(hdrs, fn, blocks, nb, predsM, hm, bi, idom, pc, rn, it, defM, lenM, lks, vt, null);
        }
      })();
      if ((hit === null)) {
        return fn;
      } else {
        return xaAirR3mbVerRounds(hit, al_wrap((rem - 1n)));
      }
    }
  }
}

/** Public Pass 3 entry: dominating-arena BCE (Mode 3A) + multi-latch monotone-IV BCE (Mode 3B). */
export function xaAirOptR3MlBceFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    return xaAirR3mbVerRounds(xaAirR3mbDomArena(fn), 6n);
  }
}

/** Pass 4: scan instructions for invariant `(l.uge L k); (l.sub L k); (l.select g d 0)` triples to hoist/CSE. */
// local
function xaAirR3hlScan(iv: readonly unknown[], i: bigint, n: bigint, b: bigint, lenM: unknown, idom: unknown, nb: bigint, ucntM: unknown, seen: unknown, hm: unknown, sm: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [xaAirListToVec(reverse(acc)), seen, hm, sm, chg];
  } else {
    const i0 = al_vec_ref(iv, i);
    const as0 = xaAirInstArgs(i0);
    const ds0 = xaAirInstDsts(i0);
    const ok0 = (
      (al_wrap((i + 3n)) <= n)
        ? (
          al_equal(al_str(xaAirInstOp(i0)), "l.uge")
            ? (
              pairp(ds0)
                ? (
                  (tail(ds0) === null)
                    ? (
                      (xaListLen(as0) === 2n)
                        ? (
                          al_eq(xaAirVOpTag(nth(0n, as0)), sym("var"))
                            ? (
                              al_eq(xaAirVOpTag(nth(1n, as0)), sym("imm-i"))
                                ? (
                                  al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as0))))
                                    ? (() => {
                                      const lb = (lenM.get(xaAirVOpArg1(nth(0n, as0))) ?? null);
                                      return ((!(lb === null)) ? ((!(lb === b)) ? xaAirR1DomP(lb, b, idom, nb) : null) : null);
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
    const i1 = (al_truthy(ok0) ? al_vec_ref(iv, al_wrap((i + 1n))) : null);
    const i2 = (al_truthy(ok0) ? al_vec_ref(iv, al_wrap((i + 2n))) : null);
    const gn = (al_truthy(ok0) ? xaAirVDstName(head(ds0)) : "");
    const dn = ((al_truthy(ok0) && pairp(xaAirInstDsts(i1))) ? xaAirVDstName(head(xaAirInstDsts(i1))) : "");
    const ok = (
      al_truthy(ok0)
        ? (
          al_equal(al_str(xaAirInstOp(i1)), "l.sub") &&
          (
            al_equal(xaAirInstArgs(i1), as0) &&
            (
              al_equal(al_str(xaAirInstOp(i2)), "l.select") &&
              (
                pairp(xaAirInstDsts(i2)) &&
                (
                  al_equal(xaAirInstArgs(i2), [[sym("var"), gn], [sym("var"), dn], [sym("imm-i"), 0n]]) &&
                  (al_equal((ucntM.get(gn) ?? null), 1n) && al_equal((ucntM.get(dn) ?? null), 1n))
                )
              )
            )
          )
        )
        : null
    );
    if ((!al_truthy(ok))) {
      return xaAirR3hlScan(iv, al_wrap((i + 1n)), n, b, lenM, idom, nb, ucntM, seen, hm, sm, cons(i0, acc), chg);
    } else {
      const lv = xaAirVOpArg1(nth(0n, as0));
      const lb = (lenM.get(lv) ?? null);
      const key = (lv + ":" + al_str(xaAirVOpArg1(nth(1n, as0))));
      const ln = xaAirVDstName(head(xaAirInstDsts(i2)));
      const ex = (seen.get(key) ?? null);
      if ((!(ex === null))) {
        return xaAirR3hlScan(iv, al_wrap((i + 3n)), n, b, lenM, idom, nb, ucntM, seen, hm, mapPut(sm, ln, [sym("var"), ex]), acc, true);
      } else {
        return xaAirR3hlScan(iv, al_wrap((i + 3n)), n, b, lenM, idom, nb, ucntM, mapPut(seen, key, ln), mapPut(hm, lb, cons(i2, cons(i1, cons(i0, (hm.get(lb) ?? null))))), sm, acc, true);
      }
    }
  }
}

/** Scan all blocks for `xa-air-opt-r3-hoist-len-sub-fn`. */
// local
function xaAirR3hlBlks(blocks: readonly unknown[], b: bigint, nb: bigint, lenM: unknown, idom: unknown, ucntM: unknown, seen: unknown, hm: unknown, sm: unknown, acc: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return [xaAirListToVec(reverse(acc)), hm, sm, chg];
  } else {
    const blk = al_vec_ref(blocks, b);
    const iv = xaAirBlkInsts(blk);
    const r = xaAirR3hlScan(iv, 0n, al_len(iv), b, lenM, idom, nb, ucntM, seen, hm, sm, null, null);
    return xaAirR3hlBlks(blocks, al_wrap((b + 1n)), nb, lenM, idom, ucntM, nth(1n, r), nth(2n, r), nth(3n, r), cons(
      (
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
      ),
      acc
    ), (al_truthy(chg) ? chg : nth(4n, r)));
  }
}

/** Append hoisted `(l.uge; l.sub; l.select)` triples into their dominating defining blocks. */
// local
function xaAirR3hlIns(blocks: readonly unknown[], b: bigint, nb: bigint, hm: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blocks, b);
    const hi = (hm.get(b) ?? null);
    const iv = xaAirBlkInsts(blk);
    return xaAirR3hlIns(blocks, al_wrap((b + 1n)), nb, hm, cons(
      (
        (hi === null)
          ? blk
          : xaAirMkBlk(
            b,
            xaAirBlkName(blk),
            xaAirBlkParams(blk),
            xaAirOptLicmVecAppend(iv, 0n, al_len(iv), reverse(hi), null),
            xaAirBlkTerm(blk),
            xaAirBlkAttrs(blk)
          )
      ),
      acc
    ));
  }
}

/** Public Pass 4 entry: hoist & CSE loop-invariant clamped `L - k` window-guard triples. */
export function xaAirOptR3HoistLenSubFn(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const vt = xaAirFnValtbl(fn);
  if (((!al_truthy(xaAirOptLoopEnabledP(fn))) ||
    (nb < 3n) ||
    al_truthy(xaAirOptHasHandlerP(blocks, 0n, nb)))) {
    return fn;
  } else {
    const idom = nth(2n, xaAirOptBlksPri(blocks, xaAirFnBlkidx(fn)));
    const lenM = xaAirBpObjlenDefBlk(blocks, 0n, nb, vt, new Map());
    const r = (
      (al_len(lenM) === 0n)
        ? [blocks, new Map(), new Map(), null]
        : xaAirR3hlBlks(blocks, 0n, nb, lenM, idom, head(xaAirR1UcntBlks(blocks, 0n, nb, new Map(), new Map())), new Map(), new Map(), new Map(), null, null)
    );
    if ((!(al_truthy(nth(3n, r))))) {
      return fn;
    } else {
      const nfn = xaAirOptRebuildFn(
        fn,
        xaAirOptApplySubstBlks(xaAirR3hlIns(nth(0n, r), 0n, nb, nth(1n, r), null), 0n, nb, nth(2n, r), null)
      );
      if (al_truthy(xaAirOptLoopFnOkP(nfn))) {
        return nfn;
      } else {
        return fn;
      }
    }
  }
}

/** True when operand list `as` references any `uiv2xv_` reboxed exit var. */
// local
function xaAirR3mlOpsUivxP(as: unknown): unknown {
  if ((as === null)) {
    return null;
  } else if ((al_eq(xaAirVOpTag(head(as)), sym("var")) &&
    al_truthy((() => {
      const s = xaAirVOpArg1(head(as));
      return (al_bool((al_len(s) >= 7n)) && al_equal(al_sub(s, 0n, 7n), "uiv2xv_"));
    })()))) {
    return true;
  } else {
    return xaAirR3mlOpsUivxP(tail(as));
  }
}

/** Scan `blocks` for pre-PTW `rt_fbip_*` (`'fbip`), `call.rt` `uiv2xv_` (`'uivx`), hot `(l.shl _ (i 3))` (`'shl3`), or hot `l.ult` (`'ult`). */
// local
function xaAirR3mlScanBlks(blocks: readonly unknown[], b: bigint, nb: bigint, mode: unknown, acc: bigint): bigint {
  if ((b >= nb)) {
    return acc;
  } else {
    const blk = al_vec_ref(blocks, b);
    const at = xaAirBlkAttrs(blk);
    const iv = xaAirBlkInsts(blk);
    const hot = (al_eq(mode, sym("shl3")) || al_eq(mode, sym("ult")));
    const n1 = (
      (al_truthy(hot) &&
        (al_truthy(xaAirVHasAttrP(at, "cold")) || al_truthy(xaAirVHasAttrP(at, "pwf-cold"))))
        ? acc
        : xaAirR3mlScanIv(iv, 0n, al_len(iv), mode, acc)
    );
    if (((!al_truthy(hot)) && (n1 > 0n))) {
      return 1n;
    } else {
      return xaAirR3mlScanBlks(blocks, al_wrap((b + 1n)), nb, mode, n1);
    }
  }
}

/** Instruction scan helper for `xa-air-r3ml-scan-blks`. */
// local
function xaAirR3mlScanIv(iv: readonly unknown[], i: bigint, n: bigint, mode: unknown, acc: bigint): bigint {
  if ((i >= n)) {
    return acc;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const hit = (al_eq(mode, sym("fbip")) ? (
      al_equal(op, "call.rt")
        ? (
          pairp(as)
            ? (
              al_eq(xaAirVOpTag(head(as)), sym("imm-sym"))
                ? (() => {
                  const s = al_str(xaAirVOpArg1(head(as)));
                  return (al_bool((al_len(s) >= 8n)) && al_equal(al_sub(s, 0n, 8n), "rt_fbip_"));
                })()
                : null
            )
            : null
        )
        : null
    ) : (al_eq(mode, sym("uivx")) ? (al_equal(op, "call.rt") ? (pairp(as) ? xaAirR3mlOpsUivxP(tail(as)) : null) : null) : (al_eq(mode, sym("ult")) ? al_equal(op, "l.ult") : (
      al_equal(op, "l.shl") &&
      (al_bool((xaListLen(as) === 2n)) && al_equal(nth(1n, as), [sym("imm-i"), 3n]))
    ))));
    return xaAirR3mlScanIv(iv, al_wrap((i + 1n)), n, mode, (al_truthy(hit) ? al_wrap((acc + 1n)) : acc));
  }
}

/** True when `hs` contains a pure (call/alloc/safepoint-free) multi-latch loop header (`>= 2` back-edges). */
// local
function xaAirR3mlAnyMlP(hs: unknown, hm: unknown, predsM: unknown, rn: unknown, blocks: readonly unknown[]): unknown {
  if ((hs === null)) {
    return null;
  } else {
    const h = head(hs);
    const backs = (hm.get(h) ?? null);
    const ok = (
      pairp(tail(backs))
        ? xaAirR3mbPureBodyP(mapKeys(xaAirOptLicmBodyWl(backs, mapPut(new Map(), h, true), predsM, rn)), blocks)
        : null
    );
    if (al_truthy(ok)) {
      return true;
    } else {
      return xaAirR3mlAnyMlP(tail(hs), hm, predsM, rn, blocks);
    }
  }
}

/** True when `fn` contains a pure multi-latch loop header (avoids perturbing single-latch AVX2 and call-containing loops). */
// local
function xaAirR3mlHasMlP(fn: unknown, blocks: readonly unknown[], nb: bigint): unknown {
  const bi = xaAirFnBlkidx(fn);
  const pri = xaAirOptBlksPri(blocks, bi);
  const rpo = nth(1n, pri);
  if ((!(xaListLen(rpo) === nb))) {
    return null;
  } else {
    const hm = xaAirOptLicmBackedges(rpo, blocks, bi, nth(2n, pri), new Map());
    return xaAirR3mlAnyMlP(mapKeys(hm), hm, nth(0n, pri), xaAirOptBuildRpoNum(rpo, 0n, new Map()), blocks);
  }
}

/** Public combined multi-latch loop driver called from `xa-air-opt-loop-fn` (`m4b` + all targets) and `xa-air-opt-r2-post-fn`. */
export function xaAirOptR3MlLoopFn(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = (vecp(blocks) ? al_len(blocks) : 0n);
  if (((!al_truthy(xaAirOptLoopEnabledP(fn))) ||
    (nb < 3n) ||
    (xaAirR3mlScanBlks(blocks, 0n, nb, sym("fbip"), 0n) > 0n))) {
    return fn;
  } else if ((!(al_truthy(xaAirR3mlHasMlP(fn, blocks, nb))))) {
    const f1 = xaAirOptR3HoistLenSubFn(xaAirR3mbDomArena(fn));
    if (al_eq(f1, fn)) {
      return fn;
    } else {
      return xaAirOptLFnCore(f1);
    }
  } else {
    const f0 = xaAirOptR3MlUnboxIvFn(fn);
    const f1 = (al_eq(f0, fn) ? fn : xaAirOptR3SinkDomFn(f0));
    const f2 = xaAirOptR3StateSplitFn(f1);
    const f2b = (al_eq(f2, f1) ? f2 : xaAirOptR3SinkDomFn(xaAirR3usRounds(xaAirOptLFnCore(f2), 3n)));
    const f3 = xaAirOptR3MlBceFn(f2b);
    const f3b = (al_eq(f3, f2b) ? f3 : xaAirR3usRounds(f3, 3n));
    const f4 = xaAirOptR3HoistLenSubFn(f3b);
    if (al_eq(f4, fn)) {
      return fn;
    } else {
      const didBce = al_bool((!(al_eq(f3, f2b))));
      const didBig = (al_truthy(didBce) ? didBce : (al_bool((!(al_eq(f2, f1)))) || al_bool((!(al_eq(f4, f3b))))));
      const f5 = (
        (!al_truthy(didBig))
          ? f4
          : xaAirOptR3DeadStorexFn(xaAirOptR2MemfwdFn(xaAirOptR3WrapCseFn(xaAirOptR3FoldI32CmpFn(xaAirOptR3DomSar3Fn(f4)))))
      );
      const out = xaAirOptR3SinkDomFn(xaAirOptR1Sar3FnEx(xaAirR2jLoop(xaAirOptLFnCore(f5), 64n), true));
      const ob = xaAirFnBlocks(out);
      const onb = al_len(ob);
      if ((al_truthy(didBce) ||
        (xaAirR3mlScanBlks(ob, 0n, onb, sym("ult"), 0n) < xaAirR3mlScanBlks(blocks, 0n, nb, sym("ult"), 0n)) ||
        (xaAirR3mlScanBlks(ob, 0n, onb, sym("shl3"), 0n) <= xaAirR3mlScanBlks(blocks, 0n, nb, sym("shl3"), 0n)))) {
        return out;
      } else {
        return fn;
      }
    }
  }
}

/** Checks `iv[i..n)` for redundant-BCE collapse: `'slow` requires read-only pure non-trapping non-`l.ult` non-SIMD ops; `'fast` forbids `v.*` ops. */
// local
function xaAirR3dbIvOkP(iv: readonly unknown[], i: bigint, n: bigint, mode: unknown): boolean {
  if ((i >= n)) {
    return true;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    if (((al_len(op) >= 2n) && al_equal(al_sub(op, 0n, 2n), "v."))) {
      return null;
    } else if (al_eq(mode, sym("fast"))) {
      return xaAirR3dbIvOkP(iv, al_wrap((i + 1n)), n, mode);
    } else {
      const info = xaAirOpInfo(op);
      if (((info === null) ||
        al_truthy(xaAirVAnyCallOpP(op)) ||
        al_equal(op, "l.ult") ||
        (!((nth(4n, info) & 510n) === 0n)) ||
        (!((nth(5n, info) & 2031n) === 0n)))) {
        return null;
      } else {
        return xaAirR3dbIvOkP(iv, al_wrap((i + 1n)), n, mode);
      }
    }
  }
}

/** Pushes target block indices from terminator operand list `as` onto `wl`. */
// local
function xaAirR3dbTargs(as: unknown, bi: unknown, wl: unknown): unknown {
  if ((as === null)) {
    return wl;
  } else if ((pairp(head(as)) && al_eq(head(head(as)), sym("blk-ref")))) {
    const ti = (bi.get(nth(1n, head(as))) ?? null);
    return xaAirR3dbTargs(tail(as), bi, ((ti === null) ? wl : cons(ti, wl)));
  } else if ((pairp(head(as)) && al_eq(head(head(as)), sym("sw-arm")))) {
    return xaAirR3dbTargs(cons(nth(2n, head(as)), tail(as)), bi, wl);
  } else {
    return xaAirR3dbTargs(tail(as), bi, wl);
  }
}

/** Verifies every block reachable from `wl` satisfies `mode` (`'slow` forbids traps/calls/side-effects/`l.ult`/SIMD; `'fast` forbids SIMD). */
// local
function xaAirR3dbReachOkP(wl: unknown, seen: unknown, blocks: readonly unknown[], bi: unknown, mode: unknown): boolean {
  if ((wl === null)) {
    return true;
  } else if (seen.has(head(wl))) {
    return xaAirR3dbReachOkP(tail(wl), seen, blocks, bi, mode);
  } else {
    const b = head(wl);
    const blk = al_vec_ref(blocks, b);
    const iv = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
    if ((!(al_truthy(xaAirR3dbIvOkP(iv, 0n, al_len(iv), mode))))) {
      return null;
    } else if ((al_equal(top, "jump") || al_equal(top, "br") || al_equal(top, "switch"))) {
      return xaAirR3dbReachOkP(xaAirR3dbTargs(xaAirTermArgs(tm), bi, tail(wl)), mapPut(seen, b, true), blocks, bi, mode);
    } else if ((al_equal(top, "ret") ||
      al_equal(top, "tailcall") ||
      al_equal(top, "tailcall.u") ||
      (al_eq(mode, sym("fast")) && (al_equal(top, "trap") || al_equal(top, "unreachable"))))) {
      return xaAirR3dbReachOkP(tail(wl), mapPut(seen, b, true), blocks, bi, mode);
    } else {
      return null;
    }
  }
}

/** Collapses redundant BCE-versioning dispatches whose slow fallback loop is already trap-free and `l.ult`-free. */
// local
function xaAirR3dbScan(blocks: readonly unknown[], d: bigint, nb: bigint, bi: unknown, acc: unknown, chg: unknown): unknown {
  if ((d >= nb)) {
    return cons((al_truthy(chg) ? xaAirListToVec(reverse(acc)) : blocks), chg);
  } else {
    const blk = al_vec_ref(blocks, d);
    const tm = xaAirBlkTerm(blk);
    const tas = ((tm === null) ? null : xaAirTermArgs(tm));
    const r1 = (
      ((!(tm === null)) &&
        al_equal(al_str(xaAirTermOp(tm)), "br") &&
        (xaListLen(tas) === 3n) &&
        (xaAirTermAttrs(tm) === null))
        ? nth(1n, tas)
        : null
    );
    const r2 = ((r1 === null) ? null : nth(2n, tas));
    const si = ((pairp(r1) && al_eq(head(r1), sym("blk-ref"))) ? (bi.get(nth(1n, r1)) ?? null) : null);
    const ti = (
      (pairp(r2) && al_eq(head(r2), sym("blk-ref")) && (nth(2n, r2) === null))
        ? (bi.get(nth(1n, r2)) ?? null)
        : null
    );
    const tb = (
      ((!(si === null)) && (!(ti === null)) && (!(ti === d)) && (!(si === d)) && (!(ti === si)))
        ? al_vec_ref(blocks, ti)
        : null
    );
    const ttm = (
      ((!(tb === null)) &&
        (xaAirBlkParams(tb) === null) &&
        (!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(tb), "lv-wdisp")))) &&
        al_truthy(xaAirR3dbIvOkP(xaAirBlkInsts(tb), 0n, al_len(xaAirBlkInsts(tb)), sym("slow"))))
        ? xaAirBlkTerm(tb)
        : null
    );
    const ttas = (
      ((!(ttm === null)) &&
        al_equal(al_str(xaAirTermOp(ttm)), "br") &&
        (xaListLen(xaAirTermArgs(ttm)) === 3n) &&
        (xaAirTermAttrs(ttm) === null))
        ? xaAirTermArgs(ttm)
        : null
    );
    const fr = ((ttas === null) ? null : nth(1n, ttas));
    const sr2 = ((ttas === null) ? null : nth(2n, ttas));
    const fi = (
      (pairp(fr) &&
        al_eq(head(fr), sym("blk-ref")) &&
        pairp(sr2) &&
        al_eq(head(sr2), sym("blk-ref")) &&
        al_equal(nth(1n, sr2), nth(1n, r1)) &&
        al_equal(nth(2n, sr2), nth(2n, r1)) &&
        al_equal(nth(2n, fr), nth(2n, r1)))
        ? (bi.get(nth(1n, fr)) ?? null)
        : null
    );
    const fb = (
      ((!(fi === null)) && (!(fi === si)) && (!(fi === ti)) && (!(fi === d)))
        ? al_vec_ref(blocks, fi)
        : null
    );
    const hit = (
      (!(fb === null))
        ? (
          al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(fb), "lv-bce-fh"))
            ? (
              (!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(fb), "lv-wfh"))))
                ? (
                  al_truthy(xaAirR3dbReachOkP([si], new Map(), blocks, bi, sym("slow")))
                    ? xaAirR3dbReachOkP([fi], new Map(), blocks, bi, sym("fast"))
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
    const nbk = (
      al_truthy(hit)
        ? xaAirMkBlk(
          d,
          xaAirBlkName(blk),
          xaAirBlkParams(blk),
          xaAirBlkInsts(blk),
          xaAirMkTerm("jump", [r1], xaAirTermSrc(tm), null),
          xaAirBlkAttrs(blk)
        )
        : blk
    );
    return xaAirR3dbScan(blocks, al_wrap((d + 1n)), nb, bi, cons(nbk, acc), (al_truthy(chg) ? chg : hit));
  }
}

/** Public entry: drop duplicate BCE-free loop clones left behind when post-IPA dominator propagation clears the fallback loop. */
export function xaAirOptR3DropDupBceFn(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = (vecp(blocks) ? al_len(blocks) : 0n);
  if (((!al_truthy(xaAirOptLoopEnabledP(fn))) ||
    (nb < 4n) ||
    al_truthy(xaAirOptHasHandlerP(blocks, 0n, nb)))) {
    return fn;
  } else {
    const r = xaAirR3dbScan(blocks, 0n, nb, xaAirFnBlkidx(fn), null, null);
    if ((!al_truthy(tail(r)))) {
      return fn;
    } else {
      const out = xaAirOptLFnCore(xaAirOptRebuildFn(fn, head(r)));
      if (al_truthy(xaAirOptLoopFnOkP(out))) {
        return out;
      } else {
        return fn;
      }
    }
  }
}

