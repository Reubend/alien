// [Alien pure view (ts) | 177 fns, 0 structs | 0 effectful]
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** `(11 d k)` / `(12 d k)` add-ri/sub-ri arm. */
export function xaBeX64PeepArm1112(ins: unknown, op: unknown, r1: unknown, refM: unknown, safeSlotMin: unknown, hasJtblP: unknown, copyM: unknown, andM: unknown, slotM: unknown, constM: unknown, lastFlags: unknown, backM: unknown, edgeCm: unknown, acc: unknown): unknown {
  const d = head(tail(ins));
  const dRoot = (((copyM === null) || (d === 4n) || (d === 5n)) ? d : xaBeX64PeepCopyRoot(d, copyM, 4n));
  const disp0 = ((op === 11n) ? nth(2n, ins) : al_wrap((0n - nth(2n, ins))));
  if (((!(d === 4n)) &&
    (!(d === 5n)) &&
    pairp(r1) &&
    ((head(head(r1)) === 11n) || (head(head(r1)) === 12n)) &&
    (nth(1n, head(r1)) === d) &&
    al_truthy((() => {
      const op1 = head(head(r1));
      const d2 = ((op1 === 11n) ? nth(2n, head(r1)) : al_wrap((0n - nth(2n, head(r1)))));
      const delta = al_wrap((disp0 + d2));
      return (
        (delta >= -2147483647n)
          ? ((delta <= 2147483647n) ? xaBeX64PeepFlagsDeadNextP(tail(r1), tail(refM), 8n) : null)
          : null
      );
    })()))) {
    const op1 = head(head(r1));
    const d2 = ((op1 === 11n) ? nth(2n, head(r1)) : al_wrap((0n - nth(2n, head(r1)))));
    const delta = al_wrap((disp0 + d2));
    if ((delta === 0n)) {
      return xaBeX64PeepRunEx(
        tail(r1),
        refM,
        safeSlotMin,
        hasJtblP,
        copyM,
        andM,
        slotM,
        constM,
        null,
        backM,
        edgeCm,
        acc
      );
    } else {
      const folded = ((delta > 0n) ? [11n, d, delta] : [12n, d, al_wrap((0n - delta))]);
      return xaBeX64PeepRunEx(
        cons(folded, tail(r1)),
        refM,
        safeSlotMin,
        hasJtblP,
        copyM,
        andM,
        slotM,
        constM,
        null,
        backM,
        edgeCm,
        acc
      );
    }
  } else if (((!(dRoot === d)) &&
    (!(dRoot === 4n)) &&
    (!(dRoot === 5n)) &&
    (!(disp0 === 0n)) &&
    al_truthy(xaBeX64I32Fits(disp0)) &&
    al_truthy(xaBeX64PeepFlagsDeadNextP(r1, tail(refM), 8n)))) {
    const cmPost = ((copyM === null) ? null : xaBeX64PeepAlDelCopy(d, copyM, null));
    return xaBeX64PeepRunEx(
      cons([14n, d, dRoot, disp0], r1),
      refM,
      safeSlotMin,
      hasJtblP,
      cmPost,
      andM,
      slotM,
      constM,
      lastFlags,
      backM,
      edgeCm,
      acc
    );
  } else {
    const cm1 = ((copyM === null) ? null : xaBeX64PeepAlDelCopy(d, copyM, null));
    const am1 = ((andM === null) ? null : xaBeX64PeepAlDelAnd(d, andM, null));
    const sm1 = xaBeX64PeepAlXferSlotReg(d, copyM, slotM);
    const km1 = ((constM === null) ? null : xaBeX64PeepAlDelConst(d, constM, null));
    return xaBeX64PeepRunEx(
      r1,
      refM,
      safeSlotMin,
      hasJtblP,
      cm1,
      am1,
      sm1,
      km1,
      null,
      backM,
      edgeCm,
      cons(ins, acc)
    );
  }
}

/** Backwards-compatible 9-argument entry point for direct selftests and callers without an initial `const-m`. */
export function xaBeX64PeepRun(xs: unknown, refM: unknown, safeSlotMin: unknown, hasJtblP: unknown, copyM: unknown, andM: unknown, slotM: unknown, lastFlags: unknown, acc: unknown): unknown {
  return xaBeX64PeepRunEx(
    xs,
    refM,
    safeSlotMin,
    hasJtblP,
    copyM,
    andM,
    slotM,
    null,
    lastFlags,
    null,
    null,
    acc
  );
}

/** Scan all blocks of an AIR function and return `(has-switch-p . has-fp-get-p)` for peephole safety bounds. */
export function xaBeX64FnHasJtblOrFpP(blks: unknown, i: unknown, n: unknown, hasSw: unknown, hasFp: unknown): unknown {
  if ((i >= n)) {
    return cons(hasSw, hasFp);
  } else {
    const blk = xaAirVBlkAt(blks, i);
    const tm = xaAirBlkTerm(blk);
    const sw1 = (
      al_truthy(hasSw)
        ? hasSw
        : (al_bool((!(tm === null))) && al_equal(al_str(xaAirTermOp(tm)), "switch"))
    );
    const fp1 = (
      al_truthy(hasFp)
        ? hasFp
        : xaBeX64BlkHasFpGetP(xaAirBlkInsts(blk), 0n, xaAirVNinsts(xaAirBlkInsts(blk)))
    );
    return xaBeX64FnHasJtblOrFpP(blks, al_wrap((i + 1n)), n, sw1, fp1);
  }
}

/** Return true if any instruction in a block is `l.fp.get`, which may alias stack slots via raw frame pointers. */
export function xaBeX64BlkHasFpGetP(insts: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_truthy((() => {
    const op = xaAirInstOp(xaAirVInstAt(insts, i));
    return (al_eq(op, sym("l.fp.get")) || al_equal(op, "l.fp.get"));
  })())) {
    return true;
  } else {
    return xaBeX64BlkHasFpGetP(insts, al_wrap((i + 1n)), n);
  }
}

/** Collect `(47 lbl)` data-table relocation labels appended between `d-old` and `d-new` into `ref-m`. */
export function xaBeX64PeepCollectDataLbls(dNew: unknown, dOld: unknown, refM: unknown): unknown {
  if (((dNew === null) || al_eq(dNew, dOld))) {
    return refM;
  } else {
    const it = head(dNew);
    if ((pairp(it) && (head(it) === 47n))) {
      const l = nth(1n, it);
      return xaBeX64PeepCollectDataLbls(tail(dNew), dOld, (refM.has(l) ? refM : mapPut(refM, l, true)));
    } else {
      return xaBeX64PeepCollectDataLbls(tail(dNew), dOld, refM);
    }
  }
}

/** Scan a block's instructions for direct user calls and record `flbl -> declared-arity` (0..5) in `m`. */
export function xaBeX64CollectBlkArities(insts: unknown, i: unknown, n: unknown, fnLblMap: unknown, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op0 = xaAirInstOp(ins);
    const op = (stringp(op0) ? op0 : (symbolp(op0) ? symbolToString(op0) : al_str(op0)));
    if (((al_len(op) > 0n) &&
      (al_at(op, 0n) === 99n) &&
      (al_equal(op, "call") || al_equal(op, "call.u")))) {
      const cname = xaAirVCalleeName(xaAirInstArgs(ins));
      const h = (((cname === null) || (fnLblMap === null)) ? null : (fnLblMap.get(cname) ?? null));
      if (((!(h === null)) && numberp(nth(2n, h)) && (nth(2n, h) >= 0n) && (nth(2n, h) <= 5n))) {
        return xaBeX64CollectBlkArities(insts, al_wrap((i + 1n)), n, fnLblMap, mapPut(m, nth(0n, h), nth(2n, h)));
      } else {
        return xaBeX64CollectBlkArities(insts, al_wrap((i + 1n)), n, fnLblMap, m);
      }
    } else {
      return xaBeX64CollectBlkArities(insts, al_wrap((i + 1n)), n, fnLblMap, m);
    }
  }
}

/** Collect declared fixed arities (0..5) of direct user callees/tailcallees referenced by one function. */
export function xaBeX64CollectFnArities(blks: unknown, i: unknown, n: unknown, fnLblMap: unknown, m: unknown): unknown {
  if (((i >= n) || (fnLblMap === null))) {
    return m;
  } else {
    const blk = xaAirVBlkAt(blks, i);
    const insts = xaAirBlkInsts(blk);
    const m1 = xaBeX64CollectBlkArities(insts, 0n, xaAirVNinsts(insts), fnLblMap, m);
    const tm = xaAirBlkTerm(blk);
    if ((tm === null)) {
      return xaBeX64CollectFnArities(blks, al_wrap((i + 1n)), n, fnLblMap, m1);
    } else {
      const top0 = xaAirTermOp(tm);
      const top = (stringp(top0) ? top0 : (symbolp(top0) ? symbolToString(top0) : al_str(top0)));
      if (((al_len(top) > 0n) &&
        (al_at(top, 0n) === 116n) &&
        (al_equal(top, "tailcall") || al_equal(top, "tailcall.u")))) {
        const cname = xaAirVCalleeName(xaAirTermArgs(tm));
        const h = ((cname === null) ? null : (fnLblMap.get(cname) ?? null));
        if (((!(h === null)) && numberp(nth(2n, h)) && (nth(2n, h) >= 0n) && (nth(2n, h) <= 5n))) {
          return xaBeX64CollectFnArities(blks, al_wrap((i + 1n)), n, fnLblMap, mapPut(m1, nth(0n, h), nth(2n, h)));
        } else {
          return xaBeX64CollectFnArities(blks, al_wrap((i + 1n)), n, fnLblMap, m1);
        }
      } else {
        return xaBeX64CollectFnArities(blks, al_wrap((i + 1n)), n, fnLblMap, m1);
      }
    }
  }
}

/**
 * Frame facts `fr` for xa-air-ra-resolve-parcopy-fp: nil when the function has SIMD values (their 16-byte XMM moves
 * go through the frame scratch), else `(list "xmm15")` when the RA target reserves the free FP scratch `xmm15` (SysV
 * and Android x86-64), or `(list nil)` (Win64, where `xmm15` is callee-saved and only `r11` may break FP cycles).
 */
export function xaBeX64ParcopyFpo(fr: unknown): unknown {
  if (al_truthy(xaBeX64FrHasSimd(fr))) {
    return null;
  } else if (al_truthy(xaBeX64XmmFreeP(fr, 15n))) {
    return ["xmm15"];
  } else {
    return [null];
  }
}

/** Resolve x86-64 parallel-copy `pairs` using `fr`'s register scratch facts so cycles avoid frame scratch slots. */
export function xaBeX64ResolveParcopyFr(pairs: unknown, fr: unknown): unknown {
  return xaAirRaResolveParcopyFp(pairs, "r11", xaBeX64ParcopyFpo(fr));
}

/** Count all references (branches, jumps, calls, RIP-relative loads/stores, jump-table `.quad`) to each label. */
// local
function xaBeX64ExtLblRefs(xs: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((op === 5n) || (op === 6n) || (op === 15n) || (op === 16n) || (op === 180n))) {
      const l = nth(2n, ins);
      return xaBeX64ExtLblRefs(tail(xs), mapPut(m, l, al_wrap(((m.has(l) ? (m.get(l) ?? null) : 0n) + 1n))));
    } else if (((op === 7n) || (op === 8n) || (op === 9n) || (op === 17n) || (op === 47n))) {
      const l = nth(1n, ins);
      return xaBeX64ExtLblRefs(tail(xs), mapPut(m, l, al_wrap(((m.has(l) ? (m.get(l) ?? null) : 0n) + 1n))));
    } else {
      return xaBeX64ExtLblRefs(tail(xs), m);
    }
  }
}

/** True when `xs` contains an indirect register jump (`op 60` `jmp-r`), so CFG/label passes fail closed. */
// local
function xaBeX64ExtHasIndirectP(xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if ((head(head(xs)) === 60n)) {
    return true;
  } else {
    return xaBeX64ExtHasIndirectP(tail(xs));
  }
}

/** Convert unsigned 16-bit constant `k` (`0..65535`) to its sign-extended 64-bit value. */
// local
function xaBeX64ExtSext16(k: unknown): unknown {
  if ((k >= 32768n)) {
    return (k - 65536n);
  } else {
    return k;
  }
}

/** True when `ins` is a straight-line op that neither reads nor writes GPR `r` (safe inside a u16-skip prefix). */
// local
function xaBeX64ExtIndepInsP(ins: unknown, r: unknown): unknown {
  const op = head(ins);
  if (((op === 51n) || (op === 191n))) {
    return true;
  } else if (((op === 1n) ||
    (op === 2n) ||
    (op === 14n) ||
    (op === 22n) ||
    (op === 26n) ||
    (op === 28n) ||
    (op === 38n) ||
    (op === 135n) ||
    (op === 143n) ||
    (op === 245n) ||
    (op === 261n) ||
    (op === 263n))) {
    return (al_bool((!(head(tail(ins)) === r))) && al_bool((!(nth(2n, ins) === r))));
  } else if (((op === 4n) || (op === 10n) || (op === 31n) || (op === 141n))) {
    return al_bool((!(head(tail(ins)) === r)));
  } else if ((op === 140n)) {
    return al_bool((!(nth(2n, ins) === r)));
  } else {
    return null;
  }
}

/**
 * Skip an `r`-independent prefix before `(10 r K)` allowing forward join labels `(0 L)` whose every reference in
 * `lrc-m` originates inside the skipped prefix (zero external predecessors). Returns `(cons rev-prefix tail)` or nil.
 */
// local
function xaBeX64ExtSkipU16(r: unknown, xs: unknown, ltM: unknown, lrcM: unknown, inM: unknown, pendM: unknown, fuel: bigint, acc: unknown): unknown {
  if (((xs === null) || (fuel <= 0n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((op === 10n) && (head(tail(ins)) === r))) {
      if ((al_len(pendM) === 0n)) {
        return cons(acc, xs);
      } else {
        return null;
      }
    } else if ((op === 0n)) {
      const l = nth(1n, ins);
      if ((inM.has(l) && ((inM.get(l) ?? null) === (lrcM.has(l) ? (lrcM.get(l) ?? null) : 0n)))) {
        return xaBeX64ExtSkipU16(r, tail(xs), ltM, lrcM, inM, (pendM.has(l) ? mapDel(pendM, l) : pendM), al_wrap((fuel - 1n)), cons(ins, acc));
      } else {
        return null;
      }
    } else if (((op === 5n) || (op === 6n))) {
      const l = nth(2n, ins);
      const in1 = mapPut(inM, l, al_wrap(((inM.has(l) ? (inM.get(l) ?? null) : 0n) + 1n)));
      const deadP = xaBeX64PpDeadAtTgtP(r, l, ltM, true);
      const p1 = (al_truthy(deadP) ? pendM : mapPut(pendM, l, true));
      return xaBeX64ExtSkipU16(r, tail(xs), ltM, lrcM, in1, p1, al_wrap((fuel - 1n)), cons(ins, acc));
    } else if (al_truthy(xaBeX64ExtIndepInsP(ins, r))) {
      return xaBeX64ExtSkipU16(r, tail(xs), ltM, lrcM, inM, pendM, al_wrap((fuel - 1n)), cons(ins, acc));
    } else {
      return null;
    }
  }
}

/** Fold `(143 r b d) (31 r 65535)` across an internal-only join prefix into signed 16-bit equality `cmp`s. */
// local
function xaBeX64ExtTryU16Join(ins: unknown, r1: unknown, ltM: unknown, lrcM: unknown): unknown {
  const r = head(tail(ins));
  if (((r === 4n) ||
    (r === 5n) ||
    (r1 === null) ||
    (!(head(head(r1)) === 31n)) ||
    (!(head(tail(head(r1))) === r)) ||
    (!(al_equal(nth(2n, head(r1)), 65535n))) ||
    (tail(r1) === null) ||
    (!(al_truthy(xaBeX64PpFlagsDeadP(tail(r1), 16n)))))) {
    return null;
  } else {
    const sk = xaBeX64ExtSkipU16(r, tail(r1), ltM, lrcM, new Map(), new Map(), 28n, null);
    if ((sk === null)) {
      return null;
    } else {
      const preRev = head(sk);
      const c2 = tail(sk);
      const ci = head(c2);
      if ((!((head(ci) === 10n) &&
        (head(tail(ci)) === r) &&
        numberp(nth(2n, ci)) &&
        (nth(2n, ci) >= 0n) &&
        (nth(2n, ci) <= 65535n) &&
        pairp(tail(c2)) &&
        ((head(head(tail(c2))) === 5n) || (head(head(tail(c2))) === 6n)) &&
        (al_equal(head(tail(head(tail(c2)))), "e") || al_equal(head(tail(head(tail(c2)))), "ne")) &&
        al_truthy(xaBeX64PpDeadAtTgtP(r, nth(2n, head(tail(c2))), ltM, true)) &&
        al_truthy(xaBeX64PpFlagsDeadP((ltM.get(nth(2n, head(tail(c2)))) ?? null), 16n))))) {
        return null;
      } else {
        const sk1 = xaBeX64ExtSext16(nth(2n, ci));
        const j1 = head(tail(c2));
        const r3 = tail(tail(c2));
        const mid = xaAppendFast(preRev, [ins]);
        if ((al_truthy(xaBeX64PpOverwritesSoonP(r, r3, ltM, 12n)) &&
          al_truthy(xaBeX64PpFlagsDeadP(r3, 16n)))) {
          return cons(cons(j1, cons([10n, r, sk1], mid)), r3);
        } else if ((pairp(r3) &&
          (head(head(r3)) === 10n) &&
          (head(tail(head(r3))) === r) &&
          numberp(nth(2n, head(r3))) &&
          (nth(2n, head(r3)) >= 0n) &&
          (nth(2n, head(r3)) <= 65535n) &&
          pairp(tail(r3)) &&
          ((head(head(tail(r3))) === 5n) || (head(head(tail(r3))) === 6n)) &&
          (al_equal(head(tail(head(tail(r3)))), "e") || al_equal(head(tail(head(tail(r3)))), "ne")) &&
          al_truthy(xaBeX64PpDeadAtTgtP(r, nth(2n, head(tail(r3))), ltM, true)) &&
          al_truthy(xaBeX64PpFlagsDeadP((ltM.get(nth(2n, head(tail(r3)))) ?? null), 16n)) &&
          al_truthy(xaBeX64PpFlagsDeadP(tail(tail(r3)), 16n)) &&
          al_truthy(xaBeX64PpOverwritesSoonP(r, tail(tail(r3)), ltM, 16n)))) {
          return cons(
            cons(
              head(tail(r3)),
              cons([10n, r, xaBeX64ExtSext16(nth(2n, head(r3)))], cons(j1, cons([10n, r, sk1], mid)))
            ),
            tail(tail(r3))
          );
        } else {
          return null;
        }
      }
    }
  }
}

/**
 * Scan from `(143 r1 b1 d1) (31 r1 65535)` to a matching `(143 r2 b2 d2) (31 r2 65535) (22 r1/r2) (jcc e/ne)`
 * rewriting any intermediate `(10 r1 K) (140 e/ne t)` to signed `sext16(K)` and dropping both `and 0xffff` masks.
 */
// local
function xaBeX64ExtScanU16Pair(r1: unknown, xs: unknown, ltM: unknown, fuel: bigint, acc: unknown): unknown {
  if (((xs === null) || (fuel <= 0n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    const rest = tail(xs);
    if (((op === 143n) &&
      (!(head(tail(ins)) === r1)) &&
      (!(head(tail(ins)) === 4n)) &&
      (!(head(tail(ins)) === 5n)) &&
      (!(nth(2n, ins) === r1)) &&
      pairp(rest) &&
      (head(head(rest)) === 31n) &&
      (head(tail(head(rest))) === head(tail(ins))) &&
      al_equal(nth(2n, head(rest)), 65535n) &&
      pairp(tail(rest)) &&
      (head(head(tail(rest))) === 22n) &&
      pairp(tail(tail(rest))) &&
      ((head(head(tail(tail(rest)))) === 5n) || (head(head(tail(tail(rest)))) === 6n)) &&
      (al_equal(head(tail(head(tail(tail(rest))))), "e") ||
        al_equal(head(tail(head(tail(tail(rest))))), "ne")))) {
      const r2 = head(tail(ins));
      const cmpi = head(tail(rest));
      const jcc = head(tail(tail(rest)));
      const tail_2 = tail(tail(tail(rest)));
      const ca = head(tail(cmpi));
      const cb = nth(2n, cmpi);
      if (((((ca === r1) && (cb === r2)) || ((ca === r2) && (cb === r1))) &&
        al_truthy(xaBeX64PpFlagsDeadP(tail_2, 16n)) &&
        al_truthy(xaBeX64PpFlagsDeadP((ltM.get(nth(2n, jcc)) ?? null), 16n)) &&
        al_truthy(xaBeX64PpDeadAtTgtP(r1, nth(2n, jcc), ltM, true)) &&
        al_truthy(xaBeX64PpDeadAtTgtP(r2, nth(2n, jcc), ltM, true)) &&
        al_truthy(xaBeX64PpOverwritesSoonP(r1, tail_2, ltM, 16n)) &&
        al_truthy(xaBeX64PpOverwritesSoonP(r2, tail_2, ltM, 16n)))) {
        return cons(cons(jcc, cons(cmpi, cons(ins, acc))), tail_2);
      } else {
        return null;
      }
    } else if (((op === 10n) &&
      (head(tail(ins)) === r1) &&
      numberp(nth(2n, ins)) &&
      (nth(2n, ins) >= 0n) &&
      (nth(2n, ins) <= 65535n) &&
      pairp(rest) &&
      (head(head(rest)) === 140n) &&
      (al_equal(head(tail(head(rest))), "e") || al_equal(head(tail(head(rest))), "ne")) &&
      (!(nth(2n, head(rest)) === r1)) &&
      al_truthy(xaBeX64PpFlagsDeadP(tail(rest), 16n)))) {
      return xaBeX64ExtScanU16Pair(r1, tail(rest), ltM, al_wrap((fuel - 2n)), cons(head(rest), cons([10n, r1, xaBeX64ExtSext16(nth(2n, ins))], acc)));
    } else if ((((op === 5n) || (op === 6n)) && al_truthy(xaBeX64PpDeadAtTgtP(r1, nth(2n, ins), ltM, true)))) {
      return xaBeX64ExtScanU16Pair(r1, rest, ltM, al_wrap((fuel - 1n)), cons(ins, acc));
    } else if (al_truthy(xaBeX64ExtIndepInsP(ins, r1))) {
      return xaBeX64ExtScanU16Pair(r1, rest, ltM, al_wrap((fuel - 1n)), cons(ins, acc));
    } else {
      return null;
    }
  }
}

/** Try folding paired `movswq + and 65535` equality comparisons (`r1 == r2`) without either 65535 mask. */
// local
function xaBeX64ExtTryU16Pair(ins: unknown, r1: unknown, ltM: unknown): unknown {
  const r = head(tail(ins));
  if (((r === 4n) ||
    (r === 5n) ||
    (r1 === null) ||
    (!(head(head(r1)) === 31n)) ||
    (!(head(tail(head(r1))) === r)) ||
    (!(al_equal(nth(2n, head(r1)), 65535n))) ||
    (tail(r1) === null) ||
    (!(al_truthy(xaBeX64PpFlagsDeadP(tail(r1), 16n)))))) {
    return null;
  } else {
    return xaBeX64ExtScanU16Pair(r, tail(r1), ltM, 24n, [ins]);
  }
}

/** Fold `(148 tmp b i 0 d0)` (`lea [b+i+d0]`) into indexed 64-bit/8-bit load/store `(187/188/40/41)` when `tmp` dies. */
// local
function xaBeX64ExtTryLeaMem(ins: unknown, r1: unknown, ltM: unknown): unknown {
  if (((r1 === null) || (!(nth(4n, ins) === 0n)))) {
    return null;
  } else {
    const tmp = nth(1n, ins);
    const b = nth(2n, ins);
    const ix = nth(3n, ins);
    const d0 = nth(5n, ins);
    const i1 = head(r1);
    const op1 = head(i1);
    const r2 = tail(r1);
    if (((tmp === 4n) || (tmp === 5n) || (ix === 4n))) {
      return null;
    } else if (((op1 === 38n) &&
      (nth(2n, i1) === tmp) &&
      (!(tmp === b)) &&
      (!(tmp === ix)) &&
      (!(head(tail(i1)) === tmp)) &&
      (!(head(tail(i1)) === b)) &&
      (!(head(tail(i1)) === ix)) &&
      pairp(r2) &&
      (head(head(r2)) === 34n) &&
      (head(tail(head(r2))) === head(tail(i1))) &&
      pairp(tail(r2)) &&
      (head(head(tail(r2))) === 38n) &&
      (head(tail(head(tail(r2)))) === tmp) &&
      (nth(2n, head(tail(r2))) === tmp) &&
      al_truthy(xaBeX64I32Fits((d0 + nth(3n, i1)))) &&
      al_truthy(xaBeX64I32Fits((d0 + nth(3n, head(tail(r2)))))) &&
      (!((b === 5n) && (((d0 + nth(3n, i1)) < 0n) || ((d0 + nth(3n, head(tail(r2)))) < 0n)))))) {
      return cons(
        [
          [40n, tmp, b, ix, (d0 + nth(3n, head(tail(r2))))],
          head(r2),
          [40n, head(tail(i1)), b, ix, (d0 + nth(3n, i1))]
        ],
        tail(tail(r2))
      );
    } else if ((((op1 === 2n) || (op1 === 38n)) &&
      (nth(2n, i1) === tmp) &&
      al_truthy(xaBeX64I32Fits((d0 + nth(3n, i1)))) &&
      (!((b === 5n) && ((d0 + nth(3n, i1)) < 0n))) &&
      ((head(tail(i1)) === tmp) || al_truthy(xaBeX64PpOverwritesSoonP(tmp, r2, ltM, 12n))))) {
      return cons([[((op1 === 2n) ? 187n : 40n), head(tail(i1)), b, ix, (d0 + nth(3n, i1))]], r2);
    } else if ((((op1 === 3n) || (op1 === 39n)) &&
      (nth(1n, i1) === tmp) &&
      (!(nth(3n, i1) === tmp)) &&
      al_truthy(xaBeX64I32Fits((d0 + nth(2n, i1)))) &&
      (!((b === 5n) && ((d0 + nth(2n, i1)) < 0n))) &&
      al_truthy(xaBeX64PpOverwritesSoonP(tmp, r2, ltM, 12n)))) {
      return cons([[((op1 === 3n) ? 188n : 41n), b, ix, nth(3n, i1), (d0 + nth(2n, i1))]], r2);
    } else {
      return null;
    }
  }
}

/** Linear pass for extended u16-mask elision and `lea` + indexed load/store folding. */
// local
function xaBeX64ExtU16LeaLoop(xs: unknown, ltM: unknown, lrcM: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if (((op === 143n) && (!(xaBeX64ExtTryU16Join(ins, r1, ltM, lrcM) === null)))) {
      const m = xaBeX64ExtTryU16Join(ins, r1, ltM, lrcM);
      return xaBeX64ExtU16LeaLoop(tail(m), ltM, lrcM, append(head(m), acc));
    } else if (((op === 148n) && (!(xaBeX64ExtTryLeaMem(ins, r1, ltM) === null)))) {
      const m = xaBeX64ExtTryLeaMem(ins, r1, ltM);
      return xaBeX64ExtU16LeaLoop(tail(m), ltM, lrcM, append(head(m), acc));
    } else {
      return xaBeX64ExtU16LeaLoop(r1, ltM, lrcM, cons(ins, acc));
    }
  }
}

/** Second linear pass for paired `movswq + and 65535` equality comparisons (after internal-join u16 folding). */
// local
function xaBeX64ExtU16PairLoop(xs: unknown, ltM: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if (((op === 143n) && (!(xaBeX64ExtTryU16Pair(ins, r1, ltM) === null)))) {
      const m = xaBeX64ExtTryU16Pair(ins, r1, ltM);
      return xaBeX64ExtU16PairLoop(tail(m), ltM, append(head(m), acc));
    } else {
      return xaBeX64ExtU16PairLoop(r1, ltM, cons(ins, acc));
    }
  }
}

/** Bitmask of GPRs overwritten by `ins` (65535 for calls/unknown ops so range facts stay conservative). */
// local
function xaBeX64ExtDefMask(ins: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case 0n:
    case 3n:
    case 5n:
    case 6n:
    case 7n:
    case 8n:
    case 10n:
    case 13n:
    case 18n:
    case 20n:
    case 21n:
    case 22n:
    case 28n:
    case 263n:
    case 39n:
    case 41n:
    case 43n:
    case 45n:
    case 50n:
    case 51n:
    case 71n:
    case 75n:
    case 136n:
    case 142n:
    case 144n:
    case 186n:
    case 188n:
    case 190n:
    case 191n:
    case 210n:
    case 211n:
    case 248n:
    {
      return 0n;
    }
    case 17n:
    {
      return 2048n;
    }
    case 1n:
    case 2n:
    case 4n:
    case 11n:
    case 12n:
    case 14n:
    case 15n:
    case 16n:
    case 19n:
    case 23n:
    case 24n:
    case 25n:
    case 26n:
    case 27n:
    case 29n:
    case 30n:
    case 31n:
    case 32n:
    case 33n:
    case 34n:
    case 35n:
    case 36n:
    case 37n:
    case 38n:
    case 40n:
    case 42n:
    case 44n:
    case 56n:
    case 57n:
    case 58n:
    case 61n:
    case 62n:
    case 67n:
    case 69n:
    case 70n:
    case 77n:
    case 78n:
    case 80n:
    case 84n:
    case 93n:
    case 120n:
    case 132n:
    case 135n:
    case 137n:
    case 138n:
    case 207n:
    case 139n:
    case 141n:
    case 143n:
    case 148n:
    case 163n:
    case 183n:
    case 187n:
    case 189n:
    case 245n:
    case 246n:
    case 247n:
    case 261n:
    {
      return al_wrap((1n << (nth(1n, ins) & 63n)));
    }
    case 76n:
    case 140n:
    case 145n:
    {
      return al_wrap((1n << (nth(2n, ins) & 63n)));
    }
    case 52n:
    {
      return 4n;
    }
    case 63n:
    case 64n:
    case 65n:
    case 66n:
    case 238n:
    {
      return 5n;
    }
    default:
    {
      return 65535n;
    }
  }
}

/** Clear bit `r` from a 16-bit GPR mask. */
// local
function xaBeX64ExtClr(m: unknown, r: unknown): unknown {
  return (m & (65535n ^ al_wrap((1n << (r & 63n)))));
}

/** Update straight-line `(u8 . (u16 . lo))` value-range bitmasks across `ins` (reset at labels/calls). */
// local
function xaBeX64ExtStepU16m(ins: unknown, u8: unknown, u16: unknown, lo: unknown): unknown {
  const op = head(ins);
  if (((op === 0n) || (op === 9n) || (op === 59n) || (op === 60n))) {
    return [0n, 0n, 0n];
  } else if (((op === 38n) || (op === 40n))) {
    const b = al_wrap((1n << (head(tail(ins)) & 63n)));
    return [(u8 | b), (u16 | b), (lo | b)];
  } else if (((op === 31n) && numberp(nth(2n, ins)) && (nth(2n, ins) >= 0n) && (nth(2n, ins) <= 65535n))) {
    const d = head(tail(ins));
    const b = al_wrap((1n << (d & 63n)));
    const k = nth(2n, ins);
    return [
      ((k <= 255n) ? (u8 | b) : xaBeX64ExtClr(u8, d)),
      (u16 | b),
      ((k <= 60000n) ? (lo | b) : xaBeX64ExtClr(lo, d))
    ];
  } else if (((op === 34n) &&
    al_equal(nth(2n, ins), 8n) &&
    (!((u8 & al_wrap((1n << (head(tail(ins)) & 63n)))) === 0n)))) {
    const d = head(tail(ins));
    const b = al_wrap((1n << (d & 63n)));
    return [xaBeX64ExtClr(u8, d), (u16 | b), xaBeX64ExtClr(lo, d)];
  } else if (((op === 25n) &&
    (!((u16 & al_wrap((1n << (head(tail(ins)) & 63n)))) === 0n)) &&
    (!((u16 & al_wrap((1n << (nth(2n, ins) & 63n)))) === 0n)))) {
    const d = head(tail(ins));
    return [xaBeX64ExtClr(u8, d), (u16 | al_wrap((1n << (d & 63n)))), xaBeX64ExtClr(lo, d)];
  } else if (((op === 33n) &&
    al_equal(nth(2n, ins), 65535n) &&
    (!((u16 & al_wrap((1n << (head(tail(ins)) & 63n)))) === 0n)))) {
    const d = head(tail(ins));
    return [xaBeX64ExtClr(u8, d), (u16 | al_wrap((1n << (d & 63n)))), xaBeX64ExtClr(lo, d)];
  } else if (((op === 32n) &&
    numberp(nth(2n, ins)) &&
    (nth(2n, ins) >= 0n) &&
    (nth(2n, ins) <= 65535n) &&
    (!((u16 & al_wrap((1n << (head(tail(ins)) & 63n)))) === 0n)))) {
    const d = head(tail(ins));
    return [xaBeX64ExtClr(u8, d), (u16 | al_wrap((1n << (d & 63n)))), xaBeX64ExtClr(lo, d)];
  } else if ((op === 1n)) {
    const d = head(tail(ins));
    const s = nth(2n, ins);
    const bd = al_wrap((1n << (d & 63n)));
    const bs = al_wrap((1n << (s & 63n)));
    return [
      (((u8 & bs) === 0n) ? xaBeX64ExtClr(u8, d) : (u8 | bd)),
      (((u16 & bs) === 0n) ? xaBeX64ExtClr(u16, d) : (u16 | bd)),
      (((lo & bs) === 0n) ? xaBeX64ExtClr(lo, d) : (lo | bd))
    ];
  } else if (((op === 14n) &&
    numberp(nth(3n, ins)) &&
    (nth(3n, ins) >= 0n) &&
    (nth(3n, ins) <= 4096n) &&
    (!((lo & al_wrap((1n << (nth(2n, ins) & 63n)))) === 0n)))) {
    const d = head(tail(ins));
    const b = al_wrap((1n << (d & 63n)));
    return [xaBeX64ExtClr(u8, d), (u16 | b), xaBeX64ExtClr(lo, d)];
  } else {
    const km = (65535n ^ xaBeX64ExtDefMask(ins));
    return [(u8 & km), (u16 & km), (lo & km)];
  }
}

/** Fold 16-bit byte-swap `(shr v 8) | ((shl v 8) & 0xff00)` into `(1 a v) (138 a) (35 a 16)` when `v` is proven u16. */
// local
function xaBeX64ExtBs16Loop(xs: unknown, ltM: unknown, lrc: unknown, u8: unknown, u16: unknown, lo: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if (((op === 28n) &&
      (head(tail(ins)) === nth(2n, ins)) &&
      pairp(r1) &&
      ((head(head(r1)) === 5n) || (head(head(r1)) === 6n)) &&
      al_equal(head(tail(head(r1))), "s") &&
      pairp(tail(r1)) &&
      (head(head(tail(r1))) === 10n) &&
      (head(tail(head(tail(r1)))) === head(tail(ins))) &&
      numberp(nth(2n, head(tail(r1)))) &&
      (nth(2n, head(tail(r1))) >= 0n) &&
      (nth(2n, head(tail(r1))) <= 60000n) &&
      pairp(tail(tail(r1))) &&
      ((head(head(tail(tail(r1)))) === 5n) || (head(head(tail(tail(r1)))) === 6n)) &&
      al_equal(head(tail(head(tail(tail(r1))))), "g"))) {
      const b = al_wrap((1n << (head(tail(ins)) & 63n)));
      return xaBeX64ExtBs16Loop(tail(tail(tail(r1))), ltM, lrc, u8, (u16 | b), (lo | b), cons(head(tail(tail(r1))), cons(head(tail(r1)), cons(head(r1), cons(ins, acc)))));
    } else if (((op === 10n) &&
      numberp(nth(2n, ins)) &&
      (nth(2n, ins) >= 65535n) &&
      (!((u16 & al_wrap((1n << (head(tail(ins)) & 63n)))) === 0n)) &&
      pairp(r1) &&
      ((head(head(r1)) === 5n) || (head(head(r1)) === 6n)) &&
      al_equal(head(tail(head(r1))), "a") &&
      al_truthy(xaBeX64PpFlagsDeadP(tail(r1), 16n)))) {
      return xaBeX64ExtBs16Loop(tail(r1), ltM, lrc, u8, u16, lo, acc);
    } else if (((op === 56n) &&
      (!(head(tail(ins)) === nth(2n, ins))) &&
      (!(xaBeX64ExtMatchCsumFold(ins, r1, lrc) === null)))) {
      const mf = xaBeX64ExtMatchCsumFold(ins, r1, lrc);
      const res = nth(0n, mf);
      const oth = nth(1n, mf);
      const hasCl = nth(4n, mf);
      return xaBeX64ExtBs16Loop(nth(2n, mf), ltM, lrc, (al_truthy(hasCl) ? 0n : xaBeX64ExtClr(xaBeX64ExtClr(u8, res), oth)), (
        al_truthy(hasCl)
          ? al_wrap((1n << (res & 63n)))
          : (xaBeX64ExtClr(u16, oth) | al_wrap((1n << (res & 63n))))
      ), (al_truthy(hasCl) ? 0n : xaBeX64ExtClr(xaBeX64ExtClr(lo, res), oth)), append(nth(3n, mf), acc));
    } else if (((op === 1n) &&
      (!(head(tail(ins)) === nth(2n, ins))) &&
      (!(head(tail(ins)) === 4n)) &&
      (!(head(tail(ins)) === 5n)) &&
      (!((u16 & al_wrap((1n << (nth(2n, ins) & 63n)))) === 0n)) &&
      pairp(r1) &&
      al_equal(head(r1), [35n, head(tail(ins)), 8n]) &&
      pairp(tail(r1)) &&
      al_equal(head(tail(r1)), [34n, nth(2n, ins), 8n]) &&
      pairp(tail(tail(r1))) &&
      al_equal(head(tail(tail(r1))), [31n, nth(2n, ins), 65280n]) &&
      pairp(tail(tail(tail(r1)))) &&
      al_equal(head(tail(tail(tail(r1)))), [25n, head(tail(ins)), nth(2n, ins)]) &&
      al_truthy(xaBeX64PpOverwritesSoonP(nth(2n, ins), tail(tail(tail(tail(r1)))), ltM, 20n)) &&
      al_truthy(xaBeX64PpFlagsDeadP(tail(tail(tail(tail(r1)))), 16n)))) {
      const a = head(tail(ins));
      const v = nth(2n, ins);
      return xaBeX64ExtBs16Loop(tail(tail(tail(tail(r1)))), ltM, lrc, xaBeX64ExtClr(u8, a), (u16 | al_wrap((1n << (a & 63n)))), xaBeX64ExtClr(lo, a), cons([35n, a, 16n], cons([138n, a], cons([1n, a, v], acc))));
    } else if (((op === 1n) &&
      (!(head(tail(ins)) === nth(2n, ins))) &&
      (!(head(tail(ins)) === 4n)) &&
      (!(head(tail(ins)) === 5n)) &&
      (!((u16 & al_wrap((1n << (nth(2n, ins) & 63n)))) === 0n)) &&
      pairp(r1) &&
      al_equal(head(r1), [35n, head(tail(ins)), 8n]) &&
      pairp(tail(r1)) &&
      (head(head(tail(r1))) === 1n) &&
      (nth(2n, head(tail(r1))) === nth(2n, ins)) &&
      al_truthy((() => {
        const a = head(tail(ins));
        const v = nth(2n, ins);
        const b = head(tail(head(tail(r1))));
        const r3 = tail(tail(r1));
        return (
          (!(b === a))
            ? (
              (!(b === v))
                ? (
                  (!(b === 4n))
                    ? (
                      (!(b === 5n))
                        ? (
                          pairp(r3)
                            ? (
                              al_equal(head(r3), [34n, b, 8n])
                                ? (
                                  pairp(tail(r3))
                                    ? (
                                      al_equal(head(tail(r3)), [31n, b, 65280n])
                                        ? (
                                          pairp(tail(tail(r3)))
                                            ? (
                                              al_equal(head(tail(tail(r3))), [25n, a, b])
                                                ? (
                                                  al_truthy(xaBeX64PpOverwritesSoonP(b, tail(tail(tail(r3))), ltM, 20n))
                                                    ? xaBeX64PpFlagsDeadP(tail(tail(tail(r3))), 16n)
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
      })()))) {
      const a = head(tail(ins));
      const v = nth(2n, ins);
      const tail_2 = tail(tail(tail(tail(tail(r1)))));
      return xaBeX64ExtBs16Loop(tail_2, ltM, lrc, xaBeX64ExtClr(u8, a), (u16 | al_wrap((1n << (a & 63n)))), xaBeX64ExtClr(lo, a), cons([35n, a, 16n], cons([138n, a], cons([1n, a, v], acc))));
    } else {
      const st = xaBeX64ExtStepU16m(ins, u8, u16, lo);
      return xaBeX64ExtBs16Loop(r1, ltM, lrc, nth(0n, st), nth(1n, st), nth(2n, st), cons(ins, acc));
    }
  }
}

/** Match 4-instruction 16-bit fold step `(1 dst src) (31 dst 65535) (35 src 16) (23 dst src)`; returns `(rev-4 . tail)`. */
// local
function xaBeX64ExtMatchF16(xs: unknown, dst: unknown, src: unknown): unknown {
  if ((pairp(xs) &&
    al_equal(head(xs), [1n, dst, src]) &&
    pairp(tail(xs)) &&
    al_equal(head(tail(xs)), [31n, dst, 65535n]) &&
    pairp(tail(tail(xs))) &&
    al_equal(head(tail(tail(xs))), [35n, src, 16n]) &&
    pairp(tail(tail(tail(xs)))) &&
    al_equal(head(tail(tail(tail(xs)))), [23n, dst, src]))) {
    return cons(
      [head(tail(tail(tail(xs)))), head(tail(tail(xs))), head(tail(xs)), head(xs)],
      tail(tail(tail(tail(xs))))
    );
  } else {
    return null;
  }
}

/**
 * Match full 64->16-bit 1's-complement fold `(56 d s) (35 s 32) (23 d s)` + 3x `f16` steps (+ optional `xor 0xffff`
 * and single-reference `jne L; mov s, 65535; (0 L)` clamp). Returns `(list res other tail rev has-cl)` or nil.
 */
// local
function xaBeX64ExtMatchCsumFold(ins: unknown, r1: unknown, lrc: unknown): unknown {
  const d = head(tail(ins));
  const s = nth(2n, ins);
  if ((!(pairp(r1) &&
    al_equal(head(r1), [35n, s, 32n]) &&
    pairp(tail(r1)) &&
    al_equal(head(tail(r1)), [23n, d, s])))) {
    return null;
  } else {
    const p0 = [head(tail(r1)), head(r1), ins];
    const m1 = xaBeX64ExtMatchF16(tail(tail(r1)), s, d);
    if ((m1 === null)) {
      return null;
    } else {
      const m2 = xaBeX64ExtMatchF16(tail(m1), d, s);
      if ((m2 === null)) {
        return null;
      } else {
        const m3 = xaBeX64ExtMatchF16(tail(m2), s, d);
        if ((m3 === null)) {
          return null;
        } else {
          const acc0 = append(head(m3), append(head(m2), append(head(m1), p0)));
          const t0 = tail(m3);
          const hasX = (pairp(t0) && al_equal(head(t0), [33n, s, 65535n]));
          const acc1 = (al_truthy(hasX) ? cons(head(t0), acc0) : acc0);
          const t1 = (al_truthy(hasX) ? tail(t0) : t0);
          const hasCl = (
            al_truthy(hasX)
              ? (
                pairp(t1) &&
                (
                  (al_bool((head(head(t1)) === 5n)) || al_bool((head(head(t1)) === 6n))) &&
                  (
                    al_equal(head(tail(head(t1))), "ne") &&
                    (
                      pairp(tail(t1)) &&
                      (
                        al_equal(head(tail(t1)), [4n, s, 65535n]) &&
                        (
                          pairp(tail(tail(t1))) &&
                          (
                            al_equal(head(tail(tail(t1))), [0n, nth(2n, head(t1))]) &&
                            al_bool(((lrc.has(nth(2n, head(t1))) ? (lrc.get(nth(2n, head(t1))) ?? null) : 0n) === 1n))
                          )
                        )
                      )
                    )
                  )
                )
              )
              : null
          );
          if (al_truthy(hasCl)) {
            return [
              s,
              d,
              tail(tail(tail(t1))),
              cons(head(tail(tail(t1))), cons(head(tail(t1)), cons(head(t1), acc1))),
              true
            ];
          } else {
            return [s, d, t1, acc1, null];
          }
        }
      }
    }
  }
}

/**
 * Fold `(4 m 4294967295)` (`0xffffffff`) followed by 1..2 32-bit zero-extension masks (`(1 d s) (26 d m)` and/or
 * `(26 m s2)`) into zero-extending 32-bit `mov r32, r32` (`56`), dropping `(4 m 0xffffffff)` when `m` dies.
 */
// local
function xaBeX64ExtTryZext32(ins: unknown, r1: unknown, ltM: unknown): unknown {
  const m = head(tail(ins));
  if (((m === 4n) || (m === 5n) || (!(al_equal(nth(2n, ins), 4294967295n))) || (r1 === null))) {
    return null;
  } else {
    const i1 = head(r1);
    const r2 = tail(r1);
    if (((head(i1) === 1n) &&
      (!(head(tail(i1)) === m)) &&
      (!(nth(2n, i1) === m)) &&
      (!(head(tail(i1)) === 4n)) &&
      (!(head(tail(i1)) === 5n)) &&
      pairp(r2) &&
      (head(head(r2)) === 26n) &&
      (head(tail(head(r2))) === head(tail(i1))) &&
      (nth(2n, head(r2)) === m) &&
      al_truthy(xaBeX64PpFlagsDeadP(tail(r2), 16n)))) {
      const d = head(tail(i1));
      const s = nth(2n, i1);
      const tail_2 = tail(r2);
      const p2 = xaBeX64ExtScanZext32Second(m, tail_2, ltM, 4n, null);
      if ((!(p2 === null))) {
        return cons(xaAppendFast(head(p2), [[56n, d, s]]), tail(p2));
      } else if (al_truthy(xaBeX64PpOverwritesSoonP(m, tail_2, ltM, 12n))) {
        return cons([[56n, d, s]], tail_2);
      } else {
        return null;
      }
    } else if (((head(i1) === 26n) &&
      (head(tail(i1)) === m) &&
      (!(nth(2n, i1) === m)) &&
      al_truthy(xaBeX64PpFlagsDeadP(r2, 16n)))) {
      return cons([[56n, m, nth(2n, i1)]], r2);
    } else {
      return null;
    }
  }
}

/** Scan up to `fuel` `m`-free instructions for `(26 m s2)` (flags dead afterward) to replace with `(56 m s2)`. */
// local
function xaBeX64ExtScanZext32Second(m: unknown, xs: unknown, ltM: unknown, fuel: bigint, acc: unknown): unknown {
  if (((xs === null) || (fuel <= 0n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    const rest = tail(xs);
    if (((op === 26n) &&
      (head(tail(ins)) === m) &&
      (!(nth(2n, ins) === m)) &&
      al_truthy(xaBeX64PpFlagsDeadP(rest, 16n)))) {
      return cons(cons([56n, m, nth(2n, ins)], acc), rest);
    } else if ((((op === 35n) || (op === 34n) || (op === 36n) || (op === 11n) || (op === 12n)) &&
      (!(head(tail(ins)) === m)))) {
      return xaBeX64ExtScanZext32Second(m, rest, ltM, al_wrap((fuel - 1n)), cons(ins, acc));
    } else if ((((op === 23n) || (op === 24n) || (op === 25n) || (op === 27n) || (op === 1n)) &&
      (!(head(tail(ins)) === m)) &&
      (!(nth(2n, ins) === m)))) {
      return xaBeX64ExtScanZext32Second(m, rest, ltM, al_wrap((fuel - 1n)), cons(ins, acc));
    } else {
      return null;
    }
  }
}

/** Fold `(4 m 0xffffffff)` + `and` into `(56 d s)` and drop local duplicate `(22 a b) (5/6 cc trap)` bounds checks. */
// local
function xaBeX64ExtZextDupLoop(xs: unknown, ltM: unknown, pA: unknown, pB: unknown, pCc: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if (((op === 4n) && (!(xaBeX64ExtTryZext32(ins, r1, ltM) === null)))) {
      const m = xaBeX64ExtTryZext32(ins, r1, ltM);
      return xaBeX64ExtZextDupLoop(tail(m), ltM, -1n, -1n, "", append(head(m), acc));
    } else if (((op === 22n) &&
      pairp(r1) &&
      ((head(head(r1)) === 5n) || (head(head(r1)) === 6n)) &&
      al_truthy(xaBeX64SpTrapLblP(nth(2n, head(r1)), ltM)))) {
      const a = head(tail(ins));
      const b = nth(2n, ins);
      const cc = head(tail(head(r1)));
      if (((a === pA) && (b === pB) && al_equal(cc, pCc) && al_truthy(xaBeX64PpFlagsDeadP(tail(r1), 16n)))) {
        return xaBeX64ExtZextDupLoop(tail(r1), ltM, pA, pB, pCc, acc);
      } else {
        return xaBeX64ExtZextDupLoop(tail(r1), ltM, a, b, cc, cons(head(r1), cons(ins, acc)));
      }
    } else if (((op === 0n) ||
      (op === 5n) ||
      (op === 6n) ||
      (op === 7n) ||
      (op === 8n) ||
      (op === 9n) ||
      (op === 21n) ||
      (op === 59n) ||
      (op === 60n))) {
      return xaBeX64ExtZextDupLoop(r1, ltM, -1n, -1n, "", cons(ins, acc));
    } else {
      const dm = xaBeX64ExtDefMask(ins);
      const keep = (
        al_bool((pA >= 0n)) &&
        (
          al_bool(((dm & al_wrap((1n << (pA & 63n)))) === 0n)) &&
          al_bool(((dm & al_wrap((1n << (pB & 63n)))) === 0n))
        )
      );
      return xaBeX64ExtZextDupLoop(r1, ltM, (al_truthy(keep) ? pA : -1n), (al_truthy(keep) ? pB : -1n), (al_truthy(keep) ? pCc : ""), cons(ins, acc));
    }
  }
}

/**
 * Extended post-liveness micro-peepholes for `single-ret-p` functions (u16-join/pair, lea+mem, bs16, zext32, dup-cmp).
 * Fails closed if the function contains any indirect register jump (`op 60`).
 */
export function xaBeX64PpExtPass(ir: unknown): unknown {
  if (((ir === null) || al_truthy(xaBeX64ExtHasIndirectP(ir)))) {
    return ir;
  } else {
    const lt1 = xaBeX64PpLblTails(ir, new Map());
    const lrc1 = xaBeX64ExtLblRefs(ir, new Map());
    const ir1 = xaBeX64ExtU16LeaLoop(ir, lt1, lrc1, null);
    const lt2 = xaBeX64PpLblTails(ir1, new Map());
    const ir2 = xaBeX64ExtU16PairLoop(ir1, lt2, null);
    const lt3 = xaBeX64PpLblTails(ir2, new Map());
    const lrc3 = xaBeX64ExtLblRefs(ir2, new Map());
    const ir3 = xaBeX64ExtBs16Loop(ir2, lt3, lrc3, 0n, 0n, 0n, null);
    const lt4 = xaBeX64PpLblTails(ir3, new Map());
    return xaBeX64ExtZextDupLoop(ir3, lt4, -1n, -1n, "", null);
  }
}

/**
 * Mark every `[rbp+off]` slot touched by non-64-bit, address-taking, or overlapping accesses as ineligible.
 * Fails closed (`nil`) if any body op writes `rbp`/`rsp` or reads/escapes `rbp` (5) or `rsp` (4) outside epilogue.
 */
// local
function xaBeX64SpScanRbp(xs: unknown, badM: unknown, offsM: unknown): unknown {
  if ((xs === null)) {
    return cons(badM, offsM);
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((op === 2n) && (nth(2n, ins) === 5n))) {
      if (((head(tail(ins)) === 5n) || (head(tail(ins)) === 4n))) {
        return null;
      } else {
        const off = nth(3n, ins);
        return xaBeX64SpScanRbp(tail(xs), (((off >= -8n) || (!((off & 7n) === 0n))) ? mapPut(badM, off, true) : badM), mapPut(offsM, off, al_wrap(((offsM.has(off) ? (offsM.get(off) ?? null) : 0n) + 1n))));
      }
    } else if ((((op === 3n) || (op === 142n)) && (nth(1n, ins) === 5n))) {
      if (((op === 3n) && ((nth(3n, ins) === 5n) || (nth(3n, ins) === 4n)))) {
        return null;
      } else {
        const off = nth(2n, ins);
        return xaBeX64SpScanRbp(tail(xs), (((off >= -8n) || (!((off & 7n) === 0n))) ? mapPut(badM, off, true) : badM), mapPut(offsM, off, al_wrap(((offsM.has(off) ? (offsM.get(off) ?? null) : 0n) + 1n))));
      }
    } else if ((al_equal(ins, [18n, 5n]) ||
      al_equal(ins, [19n, 5n]) ||
      al_equal(ins, [1n, 5n, 4n]) ||
      al_equal(ins, [1n, 4n, 5n]))) {
      return xaBeX64SpScanRbp(tail(xs), badM, offsM);
    } else if ((al_truthy(xaBeX64SpMentionsRegP(ins, 5n)) || al_truthy(xaBeX64SpMentionsRegP(ins, 4n)))) {
      return null;
    } else {
      return xaBeX64SpScanRbp(tail(xs), badM, offsM);
    }
  }
}

/** True when `ins` uses GPR `r` in any explicit operand position (conservative `t` on unknown ops). */
// local
function xaBeX64SpMentionsRegP(ins: unknown, r: unknown): unknown {
  const op = head(ins);
  if (((op === 0n) ||
    (op === 5n) ||
    (op === 6n) ||
    (op === 7n) ||
    (op === 8n) ||
    (op === 9n) ||
    (op === 20n) ||
    (op === 21n) ||
    (op === 50n) ||
    (op === 51n) ||
    (op === 52n) ||
    (op === 75n) ||
    (op === 186n) ||
    (op === 191n))) {
    return null;
  } else if (((op === 1n) ||
    (op === 2n) ||
    (op === 14n) ||
    (op === 22n) ||
    (op === 23n) ||
    (op === 24n) ||
    (op === 25n) ||
    (op === 26n) ||
    (op === 27n) ||
    (op === 28n) ||
    (op === 29n) ||
    (op === 30n) ||
    (op === 37n) ||
    (op === 38n) ||
    (op === 56n) ||
    (op === 69n) ||
    (op === 77n) ||
    (op === 78n) ||
    (op === 135n) ||
    (op === 139n) ||
    (op === 143n) ||
    (op === 245n) ||
    (op === 261n) ||
    (op === 163n) ||
    (op === 189n))) {
    return (al_bool((nth(1n, ins) === r)) || al_bool((nth(2n, ins) === r)));
  } else if (((op === 3n) ||
    (op === 39n) ||
    (op === 72n) ||
    (op === 73n) ||
    (op === 74n) ||
    (op === 136n) ||
    (op === 144n))) {
    return (al_bool((nth(1n, ins) === r)) || al_bool((nth(3n, ins) === r)));
  } else if (((op === 4n) ||
    (op === 10n) ||
    (op === 11n) ||
    (op === 12n) ||
    (op === 13n) ||
    (op === 15n) ||
    (op === 16n) ||
    (op === 18n) ||
    (op === 19n) ||
    (op === 31n) ||
    (op === 32n) ||
    (op === 33n) ||
    (op === 34n) ||
    (op === 35n) ||
    (op === 36n) ||
    (op === 57n) ||
    (op === 58n) ||
    (op === 61n) ||
    (op === 62n) ||
    (op === 63n) ||
    (op === 64n) ||
    (op === 65n) ||
    (op === 66n) ||
    (op === 238n) ||
    (op === 67n) ||
    (op === 70n) ||
    (op === 137n) ||
    (op === 138n) ||
    (op === 207n) ||
    (op === 141n) ||
    (op === 142n) ||
    (op === 183n))) {
    return al_bool((nth(1n, ins) === r));
  } else if (((op === 40n) ||
    (op === 41n) ||
    (op === 42n) ||
    (op === 43n) ||
    (op === 44n) ||
    (op === 45n) ||
    (op === 120n) ||
    (op === 148n) ||
    (op === 187n) ||
    (op === 188n) ||
    (op === 190n) ||
    (op === 246n) ||
    (op === 247n) ||
    (op === 248n))) {
    return (
      al_bool((nth(1n, ins) === r)) ||
      (al_bool((nth(2n, ins) === r)) || al_bool((nth(3n, ins) === r)))
    );
  } else if (((op === 76n) || (op === 145n))) {
    return (al_bool((nth(2n, ins) === r)) || al_bool((nth(3n, ins) === r)));
  } else if (((op === 17n) || (op === 140n))) {
    return al_bool((nth(2n, ins) === r));
  } else {
    return true;
  }
}

/** Index instructions into a vector and map each local label `(0 L)` to its vector index. */
// local
function xaBeX64SpIndexIr(xs: unknown, idx: unknown, lblM: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(vec(...reverse(acc)), lblM);
  } else {
    const ins = head(xs);
    const lm1 = ((head(ins) === 0n) ? mapPut(lblM, nth(1n, ins), idx) : lblM);
    return xaBeX64SpIndexIr(tail(xs), al_wrap((idx + 1n)), lm1, cons(ins, acc));
  }
}

/** Count definitions of each callee-saved GPR (`3, 12, 13, 14, 15`) across `v` (outside prologue/epilogue saves and direct calls). */
// local
function xaBeX64SpCsDefs(v: unknown, i: unknown, n: unknown, saveOffM: unknown, cntM: unknown, idxM: unknown): unknown {
  if ((i >= n)) {
    return cons(cntM, idxM);
  } else {
    const ins = al_vec_ref(v, i);
    const op = head(ins);
    if (((op === 9n) || ((op === 2n) && (nth(2n, ins) === 5n) && saveOffM.has(nth(3n, ins))))) {
      return xaBeX64SpCsDefs(v, al_wrap((i + 1n)), n, saveOffM, cntM, idxM);
    } else {
      const dm = (xaBeX64ExtDefMask(ins) & 61448n);
      if ((dm === 0n)) {
        return xaBeX64SpCsDefs(v, al_wrap((i + 1n)), n, saveOffM, cntM, idxM);
      } else {
        const c1 = xaBeX64SpAddCsBits(dm, cntM, [3n, 12n, 13n, 14n, 15n]);
        const ix1 = xaBeX64SpSetCsIdx(dm, i, idxM, [3n, 12n, 13n, 14n, 15n]);
        return xaBeX64SpCsDefs(v, al_wrap((i + 1n)), n, saveOffM, c1, ix1);
      }
    }
  }
}

/** Increment def counts for callee-saved regs set in bitmask `dm`. */
// local
function xaBeX64SpAddCsBits(dm: unknown, m: unknown, rs: unknown): unknown {
  if ((rs === null)) {
    return m;
  } else {
    const r = head(rs);
    return xaBeX64SpAddCsBits(dm, (
      ((dm & al_wrap((1n << (r & 63n)))) === 0n)
        ? m
        : mapPut(m, r, al_wrap(((m.has(r) ? (m.get(r) ?? null) : 0n) + 1n)))
    ), tail(rs));
  }
}

/** Record instruction index `i` for callee-saved regs set in bitmask `dm`. */
// local
function xaBeX64SpSetCsIdx(dm: unknown, i: unknown, m: unknown, rs: unknown): unknown {
  if ((rs === null)) {
    return m;
  } else {
    const r = head(rs);
    return xaBeX64SpSetCsIdx(dm, i, (((dm & al_wrap((1n << (r & 63n)))) === 0n) ? m : mapPut(m, r, i)), tail(rs));
  }
}

/**
 * Exact 2-state `(idx . dirty)` BFS from `store-idx + 1` proving zero writes to callee-saved reg `xreg` occur on
 * any CFG path from `store-idx` to any load `(2 _ 5 off)` (stopping at re-definition `store-idx`, `ret`, or traps).
 */
// local
function xaBeX64SpXCleanP(v: unknown, n: unknown, lblM: unknown, storeIdx: unknown, off: unknown, xreg: unknown, work: unknown, vis: unknown): unknown {
  if ((work === null)) {
    return true;
  } else {
    const st = head(work);
    const i = head(st);
    const dirty = tail(st);
    const key = (al_wrap((i << 1n)) | dirty);
    const rest = tail(work);
    if (((i < 0n) || (i >= n) || (i === storeIdx) || vis.has(key))) {
      return xaBeX64SpXCleanP(v, n, lblM, storeIdx, off, xreg, rest, vis);
    } else {
      const vis1 = mapPut(vis, key, true);
      const ins = al_vec_ref(v, i);
      const op = head(ins);
      if (((dirty === 1n) && (op === 2n) && (nth(2n, ins) === 5n) && (nth(3n, ins) === off))) {
        return null;
      } else if (((op === 60n) || (op === 59n) || (op === 46n) || (op === 47n) || (op === 48n) || (op === 49n))) {
        return null;
      } else if ((op === 21n)) {
        return xaBeX64SpXCleanP(v, n, lblM, storeIdx, off, xreg, rest, vis1);
      } else if ((((op === 7n) || (op === 8n)) && al_truthy(xaBeX64NoreturnRtP(nth(1n, ins))))) {
        return xaBeX64SpXCleanP(v, n, lblM, storeIdx, off, xreg, rest, vis1);
      } else if (((op === 9n) && al_truthy(xaBeX64NoreturnRtP(nth(1n, ins))))) {
        return xaBeX64SpXCleanP(v, n, lblM, storeIdx, off, xreg, rest, vis1);
      } else if (((op === 7n) || (op === 8n))) {
        const tgt = (lblM.has(nth(1n, ins)) ? (lblM.get(nth(1n, ins)) ?? null) : -1n);
        if ((tgt < 0n)) {
          return null;
        } else {
          return xaBeX64SpXCleanP(v, n, lblM, storeIdx, off, xreg, cons(cons(tgt, dirty), rest), vis1);
        }
      } else if (((op === 5n) || (op === 6n))) {
        const tgt = nth(2n, ins);
        if (al_truthy(xaBeX64NoreturnRtP(tgt))) {
          return xaBeX64SpXCleanP(v, n, lblM, storeIdx, off, xreg, cons(cons(al_wrap((i + 1n)), dirty), rest), vis1);
        } else if (lblM.has(tgt)) {
          return xaBeX64SpXCleanP(v, n, lblM, storeIdx, off, xreg, cons(cons((lblM.get(tgt) ?? null), dirty), cons(cons(al_wrap((i + 1n)), dirty), rest)), vis1);
        } else {
          return null;
        }
      } else {
        const writesX = (
          al_bool((!(op === 9n))) &&
          al_bool((!((xaBeX64ExtDefMask(ins) & al_wrap((1n << (xreg & 63n)))) === 0n)))
        );
        const d1 = (al_truthy(writesX) ? 1n : dirty);
        return xaBeX64SpXCleanP(v, n, lblM, storeIdx, off, xreg, cons(cons(al_wrap((i + 1n)), d1), rest), vis1);
      }
    }
  }
}

/**
 * Inspect spill slot `off` in body vector `v`: returns `(list kind store-idx base-r x-r disp)` where `kind` is
 * `'remat` (delete store, emit `lea disp(base-r, x-r, 1)`) or `'fold` (fold `base-r` into store), or nil.
 */
// local
function xaBeX64SpCheckAddSlot(v: unknown, n: unknown, lblM: unknown, ltM: unknown, off: unknown, csCnt: unknown, csIdx: unknown): unknown {
  const st = xaBeX64SpScanSlotUses(v, 0n, n, ltM, off, -1n, 0n, -1n, 0n);
  if (((st === null) || (!(nth(1n, st) === 1n)) || (nth(3n, st) <= 0n) || (nth(2n, st) < 0n))) {
    return null;
  } else {
    const sidx = nth(0n, st);
    const baseR = nth(2n, st);
    if (((sidx <= 0n) ||
      (!((csCnt.has(baseR) ? (csCnt.get(baseR) ?? null) : 0n) === 1n)) ||
      ((csIdx.get(baseR) ?? null) >= sidx))) {
      return null;
    } else {
      const sins = al_vec_ref(v, sidx);
      const pins = al_vec_ref(v, al_wrap((sidx - 1n)));
      if ((!((head(sins) === 3n) &&
        (nth(1n, sins) === 5n) &&
        (nth(2n, sins) === off) &&
        (head(pins) === 14n) &&
        (head(tail(pins)) === nth(3n, sins)) &&
        (!(nth(2n, pins) === 4n)) &&
        (!(nth(2n, pins) === 5n)) &&
        (!(nth(2n, pins) === baseR)) &&
        (!(head(tail(pins)) === 4n)) &&
        (!(head(tail(pins)) === 5n)) &&
        al_truthy(xaBeX64I32Fits(nth(3n, pins))) &&
        al_truthy(xaBeX64PpOverwritesSoonP(
          nth(3n, sins),
          xaBeX64SpVecTail(v, al_wrap((sidx + 1n)), n, null),
          ltM,
          32n
        ))))) {
        return null;
      } else {
        const xr = nth(2n, pins);
        const disp = nth(3n, pins);
        if ((((xr === 3n) || (xr === 12n) || (xr === 13n) || (xr === 14n) || (xr === 15n)) &&
          al_truthy(xaBeX64SpXCleanP(v, n, lblM, sidx, off, xr, [cons(al_wrap((sidx + 1n)), 0n)], new Map())))) {
          return [sym("remat"), sidx, baseR, xr, disp];
        } else if (((nth(3n, st) >= 2n) &&
          al_truthy(xaBeX64SpXCleanP(v, n, lblM, sidx, off, baseR, [cons(al_wrap((sidx + 1n)), 0n)], new Map())))) {
          return [sym("fold"), sidx, baseR, xr, disp];
        } else {
          return null;
        }
      }
    }
  }
}

/** Build a short tail list of up to 40 instructions from `v` starting at `i` for dead-register/flag checks. */
// local
function xaBeX64SpVecTail(v: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if (((i >= n) || (xaListLen(acc) >= 40n))) {
    return reverse(acc);
  } else {
    return xaBeX64SpVecTail(v, al_wrap((i + 1n)), n, cons(al_vec_ref(v, i), acc));
  }
}

/** Scan all stores and loads of `[rbp+off]` in `v`, verifying every load is `(2 d 5 off) (23 d B)` with same `B`. */
// local
function xaBeX64SpScanSlotUses(v: unknown, i: unknown, n: unknown, ltM: unknown, off: unknown, sidx: unknown, scnt: unknown, baseR: unknown, lcnt: unknown): unknown {
  if ((i >= n)) {
    return [sidx, scnt, baseR, lcnt];
  } else {
    const ins = al_vec_ref(v, i);
    const op = head(ins);
    if (((op === 3n) && (nth(1n, ins) === 5n) && (nth(2n, ins) === off))) {
      return xaBeX64SpScanSlotUses(v, al_wrap((i + 1n)), n, ltM, off, i, al_wrap((scnt + 1n)), baseR, lcnt);
    } else if (((op === 142n) && (nth(1n, ins) === 5n) && (nth(2n, ins) === off))) {
      return null;
    } else if (((op === 2n) && (nth(2n, ins) === 5n) && (nth(3n, ins) === off))) {
      if ((al_wrap((i + 1n)) >= n)) {
        return null;
      } else {
        const nxt = al_vec_ref(v, al_wrap((i + 1n)));
        const d = head(tail(ins));
        const b = nth(2n, nxt);
        if (((head(nxt) === 23n) &&
          (head(tail(nxt)) === d) &&
          (!(b === d)) &&
          ((b === 3n) || (b === 12n) || (b === 13n) || (b === 14n) || (b === 15n)) &&
          ((baseR < 0n) || (baseR === b)) &&
          al_truthy(xaBeX64PpFlagsDeadP(xaBeX64SpVecTail(v, al_wrap((i + 2n)), n, null), 40n)))) {
          return xaBeX64SpScanSlotUses(v, al_wrap((i + 2n)), n, ltM, off, sidx, scnt, b, al_wrap((lcnt + 1n)));
        } else {
          return null;
        }
      }
    } else {
      return xaBeX64SpScanSlotUses(v, al_wrap((i + 1n)), n, ltM, off, sidx, scnt, baseR, lcnt);
    }
  }
}

/** Collect eligible `'remat` / `'fold` plans across candidate spill offsets `ks` (`off -> plan`). */
// local
function xaBeX64SpCollectAddPlans(ks: unknown, badM: unknown, csFloor: unknown, v: unknown, n: unknown, lblM: unknown, ltM: unknown, csCnt: unknown, csIdx: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const off = head(ks);
    if (((off >= csFloor) || badM.has(off))) {
      return xaBeX64SpCollectAddPlans(tail(ks), badM, csFloor, v, n, lblM, ltM, csCnt, csIdx, acc);
    } else {
      const pl = xaBeX64SpCheckAddSlot(v, n, lblM, ltM, off, csCnt, csIdx);
      return xaBeX64SpCollectAddPlans(tail(ks), badM, csFloor, v, n, lblM, ltM, csCnt, csIdx, ((pl === null) ? acc : mapPut(acc, off, pl)));
    }
  }
}

/** Apply `'remat` and `'fold` plans (`off -> (list kind sidx base-r xr disp)`) to `v`, returning rewritten IR list. */
// local
function xaBeX64SpApplyAddPlans(v: unknown, i: unknown, n: unknown, plans: unknown, sidxM: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    const ins = al_vec_ref(v, i);
    const op = head(ins);
    if (sidxM.has(al_wrap((i + 1n)))) {
      const pl = (sidxM.get(al_wrap((i + 1n))) ?? null);
      const kind = nth(0n, pl);
      const sins = al_vec_ref(v, al_wrap((i + 1n)));
      if (al_eq(kind, sym("remat"))) {
        return xaBeX64SpApplyAddPlans(v, al_wrap((i + 2n)), n, plans, sidxM, acc);
      } else {
        return xaBeX64SpApplyAddPlans(v, al_wrap((i + 2n)), n, plans, sidxM, cons(sins, cons([148n, head(tail(ins)), nth(2n, pl), nth(3n, pl), 0n, nth(4n, pl)], acc)));
      }
    } else if (((op === 2n) && (nth(2n, ins) === 5n) && plans.has(nth(3n, ins)))) {
      const pl = (plans.get(nth(3n, ins)) ?? null);
      const kind = nth(0n, pl);
      const d = head(tail(ins));
      if (al_eq(kind, sym("remat"))) {
        return xaBeX64SpApplyAddPlans(v, al_wrap((i + 2n)), n, plans, sidxM, cons([148n, d, nth(2n, pl), nth(3n, pl), 0n, nth(4n, pl)], acc));
      } else {
        return xaBeX64SpApplyAddPlans(v, al_wrap((i + 2n)), n, plans, sidxM, cons(ins, acc));
      }
    } else {
      return xaBeX64SpApplyAddPlans(v, al_wrap((i + 1n)), n, plans, sidxM, cons(ins, acc));
    }
  }
}

/** Index `plans` by `sidx -> plan` for O(1) lookup at `(sidx - 1)`. */
// local
function xaBeX64SpPlansBySidx(ks: unknown, plans: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const pl = (plans.get(head(ks)) ?? null);
    return xaBeX64SpPlansBySidx(tail(ks), plans, mapPut(acc, nth(1n, pl), pl));
  }
}

/** Rematerialize or base-fold single-def `[rbp+off]` spills whose every load immediately adds an entry-constant GPR. */
// local
function xaBeX64RematAddSpills(ir: unknown): unknown {
  const sp = xaBeX64FcsSplitPro(ir, null);
  if ((sp === null)) {
    return ir;
  } else {
    const saves = nth(1n, sp);
    const sm = xaBeX64FcsSaveMaps(saves, new Map(), new Map());
    const csFloor = xaBeX64SpMinOff(saves, -8n);
    const scan = xaBeX64SpScanRbp(nth(2n, sp), new Map(), new Map());
    if ((scan === null)) {
      return ir;
    } else {
      const ix = xaBeX64SpIndexIr(nth(2n, sp), 0n, new Map(), null);
      const v = head(ix);
      const lblM = tail(ix);
      const n = al_len(v);
      const ltM = xaBeX64PpLblTails(nth(2n, sp), new Map());
      const cd = xaBeX64SpCsDefs(v, 0n, n, tail(sm), new Map(), new Map());
      const plans = xaBeX64SpCollectAddPlans(mapKeys(tail(scan)), head(scan), csFloor, v, n, lblM, ltM, head(cd), tail(cd), new Map());
      if ((al_len(plans) === 0n)) {
        return ir;
      } else {
        const sidxM = xaBeX64SpPlansBySidx(mapKeys(plans), plans, new Map());
        const nb = xaBeX64SpApplyAddPlans(v, 0n, n, plans, sidxM, null);
        return xaRevPrepend(nth(0n, sp), nb);
      }
    }
  }
}

/** Minimum negative rbp offset among prologue `saves`, or `cur` when empty. */
// local
function xaBeX64SpMinOff(saves: unknown, cur: unknown): unknown {
  if ((saves === null)) {
    return cur;
  } else {
    const o = head(head(saves));
    return xaBeX64SpMinOff(tail(saves), ((o < cur) ? o : cur));
  }
}

/** Extract `(hdr . sub-k)` from reversed prologue prefix `pro-rev`, or nil when not an NHR `sub rsp, K` prologue. */
// local
function xaBeX64SpProNhrInfo(proRev: unknown, hdr: unknown, subK: unknown): unknown {
  if ((proRev === null)) {
    if ((numberp(hdr) && ((hdr & -256n) === 1515870720n) && numberp(subK) && (subK >= 48n))) {
      return cons(hdr, subK);
    } else {
      return null;
    }
  } else {
    const ins = head(proRev);
    const op = head(ins);
    if ((op === 20n)) {
      return xaBeX64SpProNhrInfo(tail(proRev), nth(1n, ins), subK);
    } else if (((op === 12n) && (nth(1n, ins) === 4n) && numberp(nth(2n, ins)))) {
      return xaBeX64SpProNhrInfo(tail(proRev), hdr, nth(2n, ins));
    } else {
      return xaBeX64SpProNhrInfo(tail(proRev), hdr, subK);
    }
  }
}

/**
 * Verify every `(21)` (`ret`) in framed body `xs` is directly preceded by `(1 4 5) (19 5)`, with zero indirect jumps
 * (`op 60`) and zero external non-noreturn `op 7`/`8` tail-jumps.
 */
// local
function xaBeX64SpAllFramedRetsP(xs: unknown, lblM: unknown, prev2: unknown, prev1: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((op === 60n)) {
      return null;
    } else if ((((op === 7n) || (op === 8n)) &&
      (!(lblM.has(nth(1n, ins)))) &&
      (!(al_truthy(xaBeX64NoreturnRtP(nth(1n, ins))))))) {
      return null;
    } else if (((op === 21n) && (!(al_equal(prev2, [1n, 4n, 5n]) && al_equal(prev1, [19n, 5n]))))) {
      return null;
    } else {
      return xaBeX64SpAllFramedRetsP(tail(xs), lblM, prev1, ins);
    }
  }
}

/**
 * BFS from index 0 proving zero load `(2 _ 5 off)` is reachable before a store `(3/142 5 off _)`.
 * Fails closed on indirect control flow (`op 59`/`60`) or inline data (`46..49`).
 */
// local
function xaBeX64SpDefBeforeUseP(v: unknown, n: unknown, lblM: unknown, off: unknown, work: unknown, vis: unknown): unknown {
  if ((work === null)) {
    return true;
  } else {
    const i = head(work);
    const rest = tail(work);
    if (((i < 0n) || (i >= n) || vis.has(i))) {
      return xaBeX64SpDefBeforeUseP(v, n, lblM, off, rest, vis);
    } else {
      const vis1 = mapPut(vis, i, true);
      const ins = al_vec_ref(v, i);
      const op = head(ins);
      if (((op === 2n) && (nth(2n, ins) === 5n) && (nth(3n, ins) === off))) {
        return null;
      } else if (((op === 60n) || (op === 59n) || (op === 46n) || (op === 47n) || (op === 48n) || (op === 49n))) {
        return null;
      } else if ((((op === 3n) || (op === 142n)) && (nth(1n, ins) === 5n) && (nth(2n, ins) === off))) {
        return xaBeX64SpDefBeforeUseP(v, n, lblM, off, rest, vis1);
      } else if ((op === 21n)) {
        return xaBeX64SpDefBeforeUseP(v, n, lblM, off, rest, vis1);
      } else if ((((op === 7n) || (op === 8n) || (op === 9n)) && al_truthy(xaBeX64NoreturnRtP(nth(1n, ins))))) {
        return xaBeX64SpDefBeforeUseP(v, n, lblM, off, rest, vis1);
      } else if (((op === 7n) || (op === 8n))) {
        const tgt = (lblM.has(nth(1n, ins)) ? (lblM.get(nth(1n, ins)) ?? null) : -1n);
        if ((tgt < 0n)) {
          return null;
        } else {
          return xaBeX64SpDefBeforeUseP(v, n, lblM, off, cons(tgt, rest), vis1);
        }
      } else if (((op === 5n) || (op === 6n))) {
        const tgt = nth(2n, ins);
        if (al_truthy(xaBeX64NoreturnRtP(tgt))) {
          return xaBeX64SpDefBeforeUseP(v, n, lblM, off, cons(al_wrap((i + 1n)), rest), vis1);
        } else if (lblM.has(tgt)) {
          return xaBeX64SpDefBeforeUseP(v, n, lblM, off, cons((lblM.get(tgt) ?? null), cons(al_wrap((i + 1n)), rest)), vis1);
        } else {
          return null;
        }
      } else {
        return xaBeX64SpDefBeforeUseP(v, n, lblM, off, cons(al_wrap((i + 1n)), rest), vis1);
      }
    }
  }
}

/** First unused 8-byte save slot in `(-16 -24 -32 -40 -48)` absent from `used-offs` and within `sub-k`. */
// local
function xaBeX64SpFreeSaveSlot(cands: unknown, usedOffs: unknown, minOff: unknown): unknown {
  if ((cands === null)) {
    return null;
  } else if (((head(cands) >= minOff) && (!usedOffs.has(head(cands))))) {
    return head(cands);
  } else {
    return xaBeX64SpFreeSaveSlot(tail(cands), usedOffs, minOff);
  }
}

/** Pick the highest-access clean spill slot `off < -48` with `>= 4` accesses and def-before-use proven. */
// local
function xaBeX64SpPickHotSlot(ks: unknown, badM: unknown, offsM: unknown, v: unknown, n: unknown, lblM: unknown, bestOff: unknown, bestCnt: unknown): unknown {
  if ((ks === null)) {
    return bestOff;
  } else {
    const off = head(ks);
    const cnt = (offsM.get(off) ?? null);
    if (((off < -48n) &&
      (!badM.has(off)) &&
      (cnt >= 4n) &&
      (cnt > bestCnt) &&
      al_truthy(xaBeX64SpDefBeforeUseP(v, n, lblM, off, [0n], new Map())))) {
      return xaBeX64SpPickHotSlot(tail(ks), badM, offsM, v, n, lblM, off, cnt);
    } else {
      return xaBeX64SpPickHotSlot(tail(ks), badM, offsM, v, n, lblM, bestOff, bestCnt);
    }
  }
}

/**
 * Rewrite body replacing `[rbp+off]` accesses with free callee-saved GPR `reg` and inserting `(2 reg 5 save-off)`
 * before every `(1 4 5) (19 5) (21)` epilogue.
 */
// local
function xaBeX64SpRewriteBody(xs: unknown, off: unknown, reg: unknown, saveOff: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((al_equal(ins, [1n, 4n, 5n]) &&
      pairp(tail(xs)) &&
      al_equal(head(tail(xs)), [19n, 5n]) &&
      pairp(tail(tail(xs))) &&
      al_equal(head(tail(tail(xs))), [21n]))) {
      return xaBeX64SpRewriteBody(tail(tail(tail(xs))), off, reg, saveOff, cons([21n], cons([19n, 5n], cons([1n, 4n, 5n], cons([2n, reg, 5n, saveOff], acc)))));
    } else if (((op === 2n) && (nth(2n, ins) === 5n) && (nth(3n, ins) === off))) {
      const d = head(tail(ins));
      return xaBeX64SpRewriteBody(tail(xs), off, reg, saveOff, ((d === reg) ? acc : cons([1n, d, reg], acc)));
    } else if (((op === 3n) && (nth(1n, ins) === 5n) && (nth(2n, ins) === off))) {
      const s = nth(3n, ins);
      return xaBeX64SpRewriteBody(tail(xs), off, reg, saveOff, ((s === reg) ? acc : cons([1n, reg, s], acc)));
    } else if (((op === 142n) && (nth(1n, ins) === 5n) && (nth(2n, ins) === off))) {
      const k = nth(3n, ins);
      return xaBeX64SpRewriteBody(tail(xs), off, reg, saveOff, cons(
        (
          (al_equal(k, 0n) && al_truthy(xaBeX64PpFlagsDeadP(tail(xs), 16n)))
            ? [163n, reg, reg]
            : [4n, reg, k]
        ),
        acc
      ));
    } else {
      return xaBeX64SpRewriteBody(tail(xs), off, reg, saveOff, cons(ins, acc));
    }
  }
}

/** Patch reversed prologue prefix updating `(20 hdr)` to `new-hdr` and appending `(3 5 save-off reg)`. */
// local
function xaBeX64SpPatchPro(proRev: unknown, newHdr: unknown, saveOff: unknown, reg: unknown, acc: unknown): unknown {
  if ((proRev === null)) {
    return cons([3n, 5n, saveOff, reg], reverse(acc));
  } else {
    const ins = head(proRev);
    return xaBeX64SpPatchPro(tail(proRev), newHdr, saveOff, reg, cons(((head(ins) === 20n) ? [20n, newHdr] : ins), acc));
  }
}

/** Map GPR id in `{3, 12, 13, 14, 15}` to its NHR name string. */
// local
function xaBeX64SpCsName(r: unknown): unknown {
  if ((r === 3n)) {
    return "rbx";
  } else if ((r === 12n)) {
    return "r12";
  } else if ((r === 13n)) {
    return "r13";
  } else if ((r === 14n)) {
    return "r14";
  } else if ((r === 15n)) {
    return "r15";
  } else {
    return null;
  }
}

/** Convert prologue `(off . r)` saves plus `(save-off . reg)` to `(reg-name . off)` pairs for `xa-be-x64-nhr-hdr-tag`. */
// local
function xaBeX64SpSavesToNamed(saves: unknown, acc: unknown): unknown {
  if ((saves === null)) {
    return acc;
  } else {
    const sv = head(saves);
    return xaBeX64SpSavesToNamed(tail(saves), cons(cons(xaBeX64SpCsName(tail(sv)), head(sv)), acc));
  }
}

/** Cleanup immediate register copies introduced by spill promotion into `reg` (e.g. `mov reg, r11; mov [b+d], r11`). */
// local
function xaBeX64SpCleanupReg(xs: unknown, reg: unknown, ltM: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if (((op === 2n) &&
      (!(head(tail(ins)) === reg)) &&
      (!(head(tail(ins)) === 4n)) &&
      (!(head(tail(ins)) === 5n)) &&
      pairp(r1) &&
      al_equal(head(r1), [1n, reg, head(tail(ins))]) &&
      al_truthy(xaBeX64PpOverwritesSoonP(head(tail(ins)), tail(r1), ltM, 12n)))) {
      return xaBeX64SpCleanupReg(tail(r1), reg, ltM, cons([2n, reg, nth(2n, ins), nth(3n, ins)], acc));
    } else if ((al_equal(ins, [1n, 11n, reg]) &&
      pairp(r1) &&
      (head(head(r1)) === 3n) &&
      (nth(3n, head(r1)) === 11n) &&
      (!(nth(1n, head(r1)) === 11n)) &&
      al_truthy(xaBeX64PpOverwritesSoonP(11n, tail(r1), ltM, 12n)))) {
      return xaBeX64SpCleanupReg(tail(r1), reg, ltM, cons([3n, nth(1n, head(r1)), nth(2n, head(r1)), reg], acc));
    } else if (((op === 1n) &&
      (nth(2n, ins) === reg) &&
      (!(head(tail(ins)) === reg)) &&
      (!(head(tail(ins)) === 4n)) &&
      (!(head(tail(ins)) === 5n)) &&
      pairp(r1) &&
      ((head(head(r1)) === 23n) || (head(head(r1)) === 11n)) &&
      (head(tail(head(r1))) === head(tail(ins))) &&
      ((head(head(r1)) === 11n) || (!(nth(2n, head(r1)) === head(tail(ins))))) &&
      pairp(tail(r1)) &&
      al_equal(head(tail(r1)), [1n, reg, head(tail(ins))]) &&
      al_truthy(xaBeX64PpOverwritesSoonP(head(tail(ins)), tail(tail(r1)), ltM, 12n)))) {
      return xaBeX64SpCleanupReg(tail(tail(r1)), reg, ltM, cons([head(head(r1)), reg, nth(2n, head(r1))], acc));
    } else {
      return xaBeX64SpCleanupReg(r1, reg, ltM, cons(ins, acc));
    }
  }
}

/** Find the first completely unused callee-saved GPR in `cands` absent from `used-mask`. */
// local
function xaBeX64SpFindFreeCs(cands: unknown, usedMask: unknown): unknown {
  if ((cands === null)) {
    return null;
  } else if (((usedMask & al_wrap((1n << (head(cands) & 63n)))) === 0n)) {
    return head(cands);
  } else {
    return xaBeX64SpFindFreeCs(tail(cands), usedMask);
  }
}

/** Collect bitmask of callee-saved GPRs referenced in framed body `xs` (ignoring frame-pointer push/pop/mov). */
// local
function xaBeX64SpUsedCsMask(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    const ins = head(xs);
    if ((al_equal(ins, [18n, 5n]) ||
      al_equal(ins, [19n, 5n]) ||
      al_equal(ins, [1n, 5n, 4n]) ||
      al_equal(ins, [1n, 4n, 5n]) ||
      (head(ins) === 20n))) {
      return xaBeX64SpUsedCsMask(tail(xs), acc);
    } else {
      return xaBeX64SpUsedCsMask(tail(xs), (acc | xaBeX64CrfInsCsMask(ins)));
    }
  }
}

/** Collect bitmask of callee-saved GPRs already saved in prologue `saves` (`(off . reg)` pairs). */
// local
function xaBeX64SpSavesMask(saves: unknown, acc: unknown): unknown {
  if ((saves === null)) {
    return acc;
  } else {
    return xaBeX64SpSavesMask(tail(saves), (acc | al_wrap((1n << (tail(head(saves)) & 63n)))));
  }
}

/** Promote the hottest clean def-before-use `[rbp+off]` spill slot into a completely unused NHR callee-saved GPR. */
// local
function xaBeX64PromoteOneSpill(ir: unknown): unknown {
  const sp = xaBeX64FcsSplitPro(ir, null);
  if ((sp === null)) {
    return ir;
  } else {
    const proRev = nth(0n, sp);
    const saves = nth(1n, sp);
    const body = nth(2n, sp);
    const nhrInfo = xaBeX64SpProNhrInfo(proRev, null, null);
    const ix = xaBeX64SpIndexIr(body, 0n, new Map(), null);
    if (((nhrInfo === null) || (!(al_truthy(xaBeX64SpAllFramedRetsP(body, tail(ix), null, null)))))) {
      return ir;
    } else {
      const usedCs = xaBeX64SpUsedCsMask(body, xaBeX64SpSavesMask(saves, 0n));
      const freeR = xaBeX64SpFindFreeCs([13n, 12n, 3n, 14n, 15n], usedCs);
      if ((freeR === null)) {
        return ir;
      } else {
        const scan = xaBeX64SpScanRbp(body, new Map(), new Map());
        if ((scan === null)) {
          return ir;
        } else {
          const sm = xaBeX64FcsSaveMaps(saves, new Map(), new Map());
          const usedOffs = xaBeX64SpMergeKeys(mapKeys(tail(scan)), tail(sm));
          const saveOff = xaBeX64SpFreeSaveSlot([-16n, -24n, -32n, -40n, -48n], usedOffs, al_wrap((-8n - tail(nhrInfo))));
          if ((saveOff === null)) {
            return ir;
          } else {
            const hotOff = xaBeX64SpPickHotSlot(mapKeys(tail(scan)), head(scan), tail(scan), head(ix), al_len(head(ix)), tail(ix), null, 0n);
            if ((hotOff === null)) {
              return ir;
            } else {
              const nsaves = cons(cons(saveOff, freeR), saves);
              const newHdr = xaBeX64NhrHdrTag(xaBeX64SpSavesToNamed(nsaves, null));
              const nproRev = xaBeX64SpPatchPro(proRev, newHdr, saveOff, freeR, null);
              const nb0 = xaBeX64SpRewriteBody(body, hotOff, freeR, saveOff, null);
              const nb1 = xaBeX64SpCleanupReg(nb0, freeR, xaBeX64PpLblTails(nb0, new Map()), null);
              return xaRevPrepend(nproRev, nb1);
            }
          }
        }
      }
    }
  }
}

/** Insert every key of list `ks` into map `m` with value `t`. */
// local
function xaBeX64SpMergeKeys(ks: unknown, m: unknown): unknown {
  if ((ks === null)) {
    return m;
  } else {
    return xaBeX64SpMergeKeys(tail(ks), mapPut(m, head(ks), true));
  }
}

/** Maximum numeric local label in `xs` (used to mint guaranteed-fresh local labels without `cmod`). */
// local
function xaBeX64SpMaxLbl(xs: unknown, cur: unknown): unknown {
  if ((xs === null)) {
    return cur;
  } else {
    const ins = head(xs);
    return xaBeX64SpMaxLbl(tail(xs), (((head(ins) === 0n) && numberp(nth(1n, ins)) && (nth(1n, ins) > cur)) ? nth(1n, ins) : cur));
  }
}

/**
 * True when `xs` starts with a straight-line noreturn trap jump/call `(5/6 "ne" L_trap)` where `L_trap` jumps
 * directly to a noreturn runtime trap (`rt_prim_oob`, etc.).
 */
// local
function xaBeX64SpTrapLblP(lbl: unknown, ltM: unknown): unknown {
  if (al_truthy(xaBeX64NoreturnRtP(lbl))) {
    return true;
  } else if ((!ltM.has(lbl))) {
    return null;
  } else {
    const tail_2 = (ltM.get(lbl) ?? null);
    return (
      pairp(tail_2)
        ? (
          ((head(head(tail_2)) === 7n) || (head(head(tail_2)) === 9n))
            ? xaBeX64NoreturnRtP(nth(1n, head(tail_2)))
            : null
        )
        : null
    );
  }
}

/** Bitmask of callee-saved GPRs in `rs` whose total non-epilogue def count in `cs-cnt` is exactly 1. */
// local
function xaBeX64SpSingleCsMask(csCnt: unknown, rs: unknown, acc: unknown): unknown {
  if ((rs === null)) {
    return acc;
  } else {
    const r = head(rs);
    return xaBeX64SpSingleCsMask(csCnt, tail(rs), ((csCnt.has(r) && ((csCnt.get(r) ?? null) === 1n)) ? (acc | al_wrap((1n << (r & 63n)))) : acc));
  }
}

/**
 * Collect `(cs . mask)` alignment checks `(13 r K) (5/6 "ne" L_trap)` proven in the straight-line entry block
 * ONLY after `cs`'s unique def (`single-m`) has already executed (`seen-def`), or via an unmodified `src -> cs` copy.
 */
// local
function xaBeX64SpEntryTests(xs: unknown, ltM: unknown, singleM: unknown, seenDef: unknown, srcOfCs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if ((op === 0n)) {
      return acc;
    } else if (((op === 1n) &&
      (!(head(tail(ins)) === nth(2n, ins))) &&
      (!((singleM & al_wrap((1n << (head(tail(ins)) & 63n)))) === 0n)))) {
      const cs = head(tail(ins));
      const src = nth(2n, ins);
      const cb = al_wrap((1n << (cs & 63n)));
      const sm1 = mapPut(xaBeX64SpDropSrcMap(mapKeys(srcOfCs), cb, srcOfCs), src, cs);
      return xaBeX64SpEntryTests(r1, ltM, singleM, (seenDef | cb), sm1, acc);
    } else if (((op === 13n) &&
      numberp(nth(2n, ins)) &&
      pairp(r1) &&
      ((head(head(r1)) === 5n) || (head(head(r1)) === 6n)) &&
      al_equal(head(tail(head(r1))), "ne") &&
      al_truthy(xaBeX64SpTrapLblP(nth(2n, head(r1)), ltM)))) {
      const r = head(tail(ins));
      const k = nth(2n, ins);
      const cs = ((!((seenDef & al_wrap((1n << (r & 63n)))) === 0n)) ? r : (srcOfCs.has(r) ? (srcOfCs.get(r) ?? null) : -1n));
      return xaBeX64SpEntryTests(tail(r1), ltM, singleM, seenDef, srcOfCs, ((cs >= 0n) ? mapPut(acc, cs, ((acc.has(cs) ? (acc.get(cs) ?? null) : 0n) | k)) : acc));
    } else if (((op === 7n) || (op === 8n) || (op === 9n) || (op === 21n) || (op === 59n) || (op === 60n))) {
      return acc;
    } else if ((((op === 5n) || (op === 6n)) && (!(al_truthy(xaBeX64SpTrapLblP(nth(2n, ins), ltM)))))) {
      return acc;
    } else {
      const dm = xaBeX64ExtDefMask(ins);
      return xaBeX64SpEntryTests(r1, ltM, singleM, (seenDef | (dm & singleM)), xaBeX64SpDropSrcMap(mapKeys(srcOfCs), dm, srcOfCs), acc);
    }
  }
}

/** Drop any `src -> cs` entry in `m` whose `src` register is overwritten by `dm`. */
// local
function xaBeX64SpDropSrcMap(ks: unknown, dm: unknown, m: unknown): unknown {
  if ((ks === null)) {
    return m;
  } else {
    const k = head(ks);
    return xaBeX64SpDropSrcMap(tail(ks), dm, (((dm & al_wrap((1n << (k & 63n)))) === 0n) ? m : mapDel(m, k)));
  }
}

/** Drop dominated redundant `(13 cs K) (5/6 "ne" L_trap)` alignment checks after entry when `(proven & K) == K`. */
// local
function xaBeX64SpDropDomTests(xs: unknown, ltM: unknown, proven: unknown, seenLbl: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if ((op === 0n)) {
      return xaBeX64SpDropDomTests(r1, ltM, proven, true, cons(ins, acc));
    } else if ((al_truthy(seenLbl) &&
      (op === 13n) &&
      proven.has(head(tail(ins))) &&
      numberp(nth(2n, ins)) &&
      (((proven.get(head(tail(ins))) ?? null) & nth(2n, ins)) === nth(2n, ins)) &&
      pairp(r1) &&
      ((head(head(r1)) === 5n) || (head(head(r1)) === 6n)) &&
      al_equal(head(tail(head(r1))), "ne") &&
      al_truthy(xaBeX64SpTrapLblP(nth(2n, head(r1)), ltM)) &&
      al_truthy(xaBeX64PpFlagsDeadP(tail(r1), 16n)))) {
      return xaBeX64SpDropDomTests(tail(r1), ltM, proven, seenLbl, acc);
    } else {
      return xaBeX64SpDropDomTests(r1, ltM, proven, seenLbl, cons(ins, acc));
    }
  }
}

/** Eliminate redundant post-entry `(test cs, K; jne trap)` checks already proved in the straight-line entry block. */
// local
function xaBeX64DropEntryDomTests(ir: unknown): unknown {
  const sp = xaBeX64FcsSplitPro(ir, null);
  if ((sp === null)) {
    return ir;
  } else {
    const body = nth(2n, sp);
    const sm = xaBeX64FcsSaveMaps(nth(1n, sp), new Map(), new Map());
    const ix = xaBeX64SpIndexIr(body, 0n, new Map(), null);
    const cd = xaBeX64SpCsDefs(head(ix), 0n, al_len(head(ix)), tail(sm), new Map(), new Map());
    const singleM = xaBeX64SpSingleCsMask(head(cd), [3n, 12n, 13n, 14n, 15n], 0n);
    const ltM = xaBeX64PpLblTails(body, new Map());
    const proven = xaBeX64SpEntryTests(body, ltM, singleM, 0n, new Map(), new Map());
    if ((al_len(proven) === 0n)) {
      return ir;
    } else {
      return xaRevPrepend(nth(0n, sp), xaBeX64SpDropDomTests(body, ltM, proven, null, null));
    }
  }
}

/** True when `(0 lbl)` appears somewhere ahead in `xs` (ensures forward-only diamond threading). */
// local
function xaBeX64SpLblAheadP(lbl: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (((head(head(xs)) === 0n) && al_equal(nth(1n, head(xs)), lbl))) {
    return true;
  } else {
    return xaBeX64SpLblAheadP(lbl, tail(xs));
  }
}

/** Thread a fast-path diamond branch past `L_join`'s identical re-test to a fresh label when `d2`, `tmp`, and flags die. */
// local
function xaBeX64SpThreadDiamond(xs: unknown, ltM: unknown, nextLbl: unknown, insM: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if (((op === 0n) && insM.has(nth(1n, ins)))) {
      const nlbl = (insM.get(nth(1n, ins)) ?? null);
      const i1 = head(r1);
      const i2 = head(tail(r1));
      const i3 = head(tail(tail(r1)));
      const i4 = head(tail(tail(tail(r1))));
      const i5 = head(tail(tail(tail(tail(r1)))));
      const i6 = head(tail(tail(tail(tail(tail(r1))))));
      const tail_2 = tail(tail(tail(tail(tail(tail(r1))))));
      return xaBeX64SpThreadDiamond(tail_2, ltM, nextLbl, mapDel(insM, nth(1n, ins)), cons([0n, nlbl], cons(i6, cons(i5, cons(i4, cons(i3, cons(i2, cons(i1, cons(ins, acc)))))))));
    } else if (((op === 1n) &&
      pairp(r1) &&
      (head(head(r1)) === 24n) &&
      (head(tail(head(r1))) === head(tail(ins))) &&
      pairp(tail(r1)) &&
      (head(head(tail(r1))) === 31n) &&
      (head(tail(head(tail(r1)))) === head(tail(ins))) &&
      pairp(tail(tail(r1))) &&
      (head(head(tail(tail(r1)))) === 3n) &&
      (nth(1n, head(tail(tail(r1)))) === 5n) &&
      (nth(3n, head(tail(tail(r1)))) === nth(2n, head(r1))) &&
      pairp(tail(tail(tail(r1)))) &&
      (head(head(tail(tail(tail(r1))))) === 10n) &&
      (head(tail(head(tail(tail(tail(r1)))))) === head(tail(ins))) &&
      pairp(tail(tail(tail(tail(r1))))) &&
      ((head(head(tail(tail(tail(tail(r1)))))) === 5n) ||
        (head(head(tail(tail(tail(tail(r1)))))) === 6n)) &&
      al_equal(head(tail(head(tail(tail(tail(tail(r1))))))), "l"))) {
      const a = nth(2n, ins);
      const b = nth(2n, head(r1));
      const m = nth(2n, head(tail(r1)));
      const off = nth(2n, head(tail(tail(r1))));
      const k = nth(2n, head(tail(tail(tail(r1)))));
      const jcc = head(tail(tail(tail(tail(r1)))));
      const ljoin = nth(2n, jcc);
      const jt = (
        ((!(a === b)) &&
          (!(a === head(tail(ins)))) &&
          (!(b === head(tail(ins)))) &&
          (!(a === 5n)) &&
          (!(b === 5n)) &&
          (!insM.has(ljoin)) &&
          ltM.has(ljoin) &&
          al_truthy(xaBeX64SpLblAheadP(ljoin, tail(tail(tail(tail(tail(r1))))))))
          ? (ltM.get(ljoin) ?? null)
          : null
      );
      if ((pairp(jt) &&
        pairp(tail(jt)) &&
        pairp(tail(tail(jt))) &&
        pairp(tail(tail(tail(jt)))) &&
        pairp(tail(tail(tail(tail(jt))))) &&
        pairp(tail(tail(tail(tail(tail(jt)))))) &&
        al_truthy((() => {
          const t1 = head(jt);
          const t2 = head(tail(jt));
          const t3 = head(tail(tail(jt)));
          const t4 = head(tail(tail(tail(jt))));
          const t5 = head(tail(tail(tail(tail(jt)))));
          const t6 = head(tail(tail(tail(tail(tail(jt))))));
          const after = tail(tail(tail(tail(tail(tail(jt))))));
          return (
            (head(t1) === 1n)
              ? (
                (nth(2n, t1) === a)
                  ? (
                    (head(t2) === 2n)
                      ? (
                        (nth(2n, t2) === 5n)
                          ? (
                            (nth(3n, t2) === off)
                              ? (
                                (!(head(tail(t2)) === head(tail(t1))))
                                  ? (
                                    (head(t3) === 24n)
                                      ? (
                                        (head(tail(t3)) === head(tail(t1)))
                                          ? (
                                            (nth(2n, t3) === head(tail(t2)))
                                              ? (
                                                (head(t4) === 31n)
                                                  ? (
                                                    (head(tail(t4)) === head(tail(t1)))
                                                      ? (
                                                        al_equal(nth(2n, t4), m)
                                                          ? (
                                                            (head(t5) === 10n)
                                                              ? (
                                                                (head(tail(t5)) === head(tail(t1)))
                                                                  ? (
                                                                    al_equal(nth(2n, t5), k)
                                                                      ? (
                                                                        ((head(t6) === 5n) || (head(t6) === 6n))
                                                                          ? (
                                                                            al_equal(head(tail(t6)), "ge")
                                                                              ? (
                                                                                al_truthy(xaBeX64PpOverwritesSoonP(head(tail(t1)), after, ltM, 16n))
                                                                                  ? (
                                                                                    al_truthy(xaBeX64PpOverwritesSoonP(head(tail(t2)), after, ltM, 16n))
                                                                                      ? xaBeX64PpFlagsDeadP(after, 16n)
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
        })()))) {
        const nlbl = nextLbl;
        return xaBeX64SpThreadDiamond(tail(tail(tail(tail(tail(r1))))), ltM, al_wrap((nextLbl + 1n)), mapPut(insM, ljoin, nlbl), cons(
          [5n, "l", nlbl],
          cons(
            head(tail(tail(tail(r1)))),
            cons(head(tail(tail(r1))), cons(head(tail(r1)), cons(head(r1), cons(ins, acc))))
          )
        ));
      } else {
        return xaBeX64SpThreadDiamond(r1, ltM, nextLbl, insM, cons(ins, acc));
      }
    } else {
      return xaBeX64SpThreadDiamond(r1, ltM, nextLbl, insM, cons(ins, acc));
    }
  }
}

/**
 * Exact CFG BFS proving GPR `r` is never read before being overwritten or returned from index `start` in `v`.
 * Fails closed on indirect control flow (`op 59`/`60`), inline data (`46..49`), and non-scratch regs at `ret`.
 */
// local
function xaBeX64SpRegDeadBfs(v: unknown, n: unknown, lblM: unknown, r: unknown, saveOffM: unknown, work: unknown, vis: unknown): unknown {
  if ((work === null)) {
    return true;
  } else {
    const i = head(work);
    const rest = tail(work);
    if (((i < 0n) || (i >= n) || vis.has(i))) {
      return xaBeX64SpRegDeadBfs(v, n, lblM, r, saveOffM, rest, vis);
    } else {
      const vis1 = mapPut(vis, i, true);
      const ins = al_vec_ref(v, i);
      const op = head(ins);
      if (((op === 60n) || (op === 59n) || (op === 46n) || (op === 47n) || (op === 48n) || (op === 49n))) {
        return null;
      } else if ((op === 21n)) {
        if (((r === 10n) || (r === 11n))) {
          return xaBeX64SpRegDeadBfs(v, n, lblM, r, saveOffM, rest, vis1);
        } else {
          return null;
        }
      } else if ((((op === 7n) || (op === 8n) || (op === 9n)) && al_truthy(xaBeX64NoreturnRtP(nth(1n, ins))))) {
        return xaBeX64SpRegDeadBfs(v, n, lblM, r, saveOffM, rest, vis1);
      } else if (((op === 7n) || (op === 8n))) {
        const tgt = (lblM.has(nth(1n, ins)) ? (lblM.get(nth(1n, ins)) ?? null) : -1n);
        if ((tgt < 0n)) {
          return null;
        } else {
          return xaBeX64SpRegDeadBfs(v, n, lblM, r, saveOffM, cons(tgt, rest), vis1);
        }
      } else if (((op === 5n) || (op === 6n))) {
        const tgt = nth(2n, ins);
        if (al_truthy(xaBeX64NoreturnRtP(tgt))) {
          return xaBeX64SpRegDeadBfs(v, n, lblM, r, saveOffM, cons(al_wrap((i + 1n)), rest), vis1);
        } else if (lblM.has(tgt)) {
          return xaBeX64SpRegDeadBfs(v, n, lblM, r, saveOffM, cons((lblM.get(tgt) ?? null), cons(al_wrap((i + 1n)), rest)), vis1);
        } else {
          return null;
        }
      } else if ((op === 9n)) {
        if (((r === 3n) || (r === 12n) || (r === 13n) || (r === 14n) || (r === 15n))) {
          return xaBeX64SpRegDeadBfs(v, n, lblM, r, saveOffM, cons(al_wrap((i + 1n)), rest), vis1);
        } else {
          return null;
        }
      } else if ((((op === 1n) ||
          (op === 2n) ||
          (op === 14n) ||
          (op === 38n) ||
          (op === 135n) ||
          (op === 143n) ||
          (op === 245n) ||
          (op === 261n)) &&
        (head(tail(ins)) === r) &&
        (!(nth(2n, ins) === r)))) {
        return xaBeX64SpRegDeadBfs(v, n, lblM, r, saveOffM, rest, vis1);
      } else if ((((op === 40n) ||
          (op === 42n) ||
          (op === 44n) ||
          (op === 120n) ||
          (op === 148n) ||
          (op === 187n) ||
          (op === 246n) ||
          (op === 247n)) &&
        (head(tail(ins)) === r) &&
        (!(nth(2n, ins) === r)) &&
        (!(nth(3n, ins) === r)))) {
        return xaBeX64SpRegDeadBfs(v, n, lblM, r, saveOffM, rest, vis1);
      } else if (((op === 4n) && (head(tail(ins)) === r))) {
        return xaBeX64SpRegDeadBfs(v, n, lblM, r, saveOffM, rest, vis1);
      } else if ((((op === 27n) || (op === 163n)) && (head(tail(ins)) === r) && (nth(2n, ins) === r))) {
        return xaBeX64SpRegDeadBfs(v, n, lblM, r, saveOffM, rest, vis1);
      } else if ((al_equal(ins, [1n, 4n, 5n]) || al_equal(ins, [19n, 5n]))) {
        return xaBeX64SpRegDeadBfs(v, n, lblM, r, saveOffM, cons(al_wrap((i + 1n)), rest), vis1);
      } else if ((!((xaBeX64CrfInsCsMask(ins) & al_wrap((1n << (r & 63n)))) === 0n))) {
        return null;
      } else {
        return xaBeX64SpRegDeadBfs(v, n, lblM, r, saveOffM, cons(al_wrap((i + 1n)), rest), vis1);
      }
    }
  }
}

/**
 * Fold dead-`X` LEA+store+add+LEA+store chains into `(136 r (D2-D1) c)`, plus local duplicate `[rbp+off]` reload and `add+lea` folding.
 * Clause (b) requires non-nil `bad-m` (proving zero `rbp`/`rsp` escapes) and `off` absent from `bad-m`.
 */
// local
function xaBeX64SpPostPolish(v: unknown, i: unknown, n: unknown, lblM: unknown, ltM: unknown, badM: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    const ins = al_vec_ref(v, i);
    const op = head(ins);
    if (((op === 148n) &&
      (nth(4n, ins) === 0n) &&
      (al_wrap((i + 5n)) < n) &&
      al_truthy((() => {
        const r = head(tail(ins));
        const b = nth(2n, ins);
        const x = nth(3n, ins);
        const d1 = nth(5n, ins);
        const st1 = al_vec_ref(v, al_wrap((i + 1n)));
        const addi = al_vec_ref(v, al_wrap((i + 2n)));
        const zro = al_vec_ref(v, al_wrap((i + 3n)));
        const lea2 = al_vec_ref(v, al_wrap((i + 4n)));
        const st2 = al_vec_ref(v, al_wrap((i + 5n)));
        return (
          (head(st1) === 142n)
            ? (
              (nth(1n, st1) === r)
                ? (
                  al_equal(nth(2n, st1), 0n)
                    ? (
                      (head(addi) === 11n)
                        ? (
                          (head(tail(addi)) === x)
                            ? (
                              (head(zro) === 163n)
                                ? (
                                  (head(tail(zro)) === nth(2n, zro))
                                    ? (
                                      (!(head(tail(zro)) === r))
                                        ? (
                                          (head(lea2) === 148n)
                                            ? (
                                              (head(tail(lea2)) === r)
                                                ? (
                                                  (nth(4n, lea2) === 0n)
                                                    ? (
                                                      al_equal(nth(5n, lea2), 0n)
                                                        ? (
                                                          (((nth(2n, lea2) === x) && (nth(3n, lea2) === b)) ||
                                                            ((nth(2n, lea2) === b) && (nth(3n, lea2) === x)))
                                                            ? (
                                                              (head(st2) === 136n)
                                                                ? (
                                                                  (nth(1n, st2) === r)
                                                                    ? (
                                                                      al_equal(nth(2n, st2), 0n)
                                                                        ? (
                                                                          (nth(3n, st2) === head(tail(zro)))
                                                                            ? (
                                                                              (!(r === b))
                                                                                ? (
                                                                                  (!(r === x))
                                                                                    ? (
                                                                                      ((x === 3n) || (x === 12n) || (x === 13n) || (x === 14n) || (x === 15n))
                                                                                        ? (
                                                                                          al_truthy(xaBeX64I32Fits((nth(2n, addi) - d1)))
                                                                                            ? (
                                                                                              al_truthy(xaBeX64SpRegDeadBfs(v, n, lblM, x, null, [al_wrap((i + 6n))], new Map()))
                                                                                                ? (() => {
                                                                                                  const tl = xaBeX64SpVecTail(v, al_wrap((i + 6n)), n, null);
                                                                                                  return (
                                                                                                    al_truthy((al_equal(nth(2n, addi), d1) ? true : xaBeX64PpOverwritesSoonP(r, tl, ltM, 32n)))
                                                                                                      ? xaBeX64PpFlagsDeadP(tl, 16n)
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
      })()))) {
      const r = head(tail(ins));
      const d1 = nth(5n, ins);
      const st1 = al_vec_ref(v, al_wrap((i + 1n)));
      const d2 = nth(2n, al_vec_ref(v, al_wrap((i + 2n))));
      const zro = al_vec_ref(v, al_wrap((i + 3n)));
      return xaBeX64SpPostPolish(v, al_wrap((i + 6n)), n, lblM, ltM, badM, cons([136n, r, (d2 - d1), head(tail(zro))], cons(zro, cons(st1, cons(ins, acc)))));
    } else if (((!(badM === null)) &&
      (op === 2n) &&
      (nth(2n, ins) === 5n) &&
      (al_wrap((i + 5n)) < n) &&
      al_truthy((() => {
        const d = head(tail(ins));
        const off = nth(3n, ins);
        const i1 = al_vec_ref(v, al_wrap((i + 1n)));
        const i2 = al_vec_ref(v, al_wrap((i + 2n)));
        const i3 = al_vec_ref(v, al_wrap((i + 3n)));
        const i4 = al_vec_ref(v, al_wrap((i + 4n)));
        const i5 = al_vec_ref(v, al_wrap((i + 5n)));
        return (
          (!badM.has(off))
            ? (
              (!(d === 11n))
                ? (
                  (!(d === 4n))
                    ? (
                      (!(d === 5n))
                        ? (
                          (head(i1) === 31n)
                            ? (
                              (head(tail(i1)) === d)
                                ? (
                                  (head(i2) === 2n)
                                    ? (
                                      (nth(2n, i2) === 5n)
                                        ? (
                                          (!(head(tail(i2)) === d))
                                            ? (
                                              (!(head(tail(i2)) === 11n))
                                                ? (
                                                  (head(i3) === 148n)
                                                    ? (
                                                      (head(tail(i3)) === 11n)
                                                        ? (
                                                          (nth(3n, i3) === d)
                                                            ? (
                                                              (!(nth(2n, i3) === d))
                                                                ? (
                                                                  (!(nth(2n, i3) === 4n))
                                                                    ? (
                                                                      (!(nth(2n, i3) === 5n))
                                                                        ? (
                                                                          (!(nth(2n, i3) === 11n))
                                                                            ? (
                                                                              (head(i4) === 144n)
                                                                                ? (
                                                                                  (nth(1n, i4) === 11n)
                                                                                    ? (
                                                                                      (nth(3n, i4) === head(tail(i2)))
                                                                                        ? (
                                                                                          al_equal(i5, ins)
                                                                                            ? xaBeX64PpFlagsDeadP(xaBeX64SpVecTail(v, al_wrap((i + 6n)), n, null), 16n)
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
      })()))) {
      const d = head(tail(ins));
      const i1 = al_vec_ref(v, al_wrap((i + 1n)));
      const i2 = al_vec_ref(v, al_wrap((i + 2n)));
      const i3 = al_vec_ref(v, al_wrap((i + 3n)));
      const i4 = al_vec_ref(v, al_wrap((i + 4n)));
      return xaBeX64SpPostPolish(v, al_wrap((i + 6n)), n, lblM, ltM, badM, cons(
        i4,
        cons(
          [148n, 11n, nth(2n, i3), 11n, nth(4n, i3), nth(5n, i3)],
          cons(i2, cons([31n, 11n, nth(2n, i1)], cons([1n, 11n, d], cons(ins, acc))))
        )
      ));
    } else if (((op === 11n) &&
      (!(head(tail(ins)) === 4n)) &&
      (!(head(tail(ins)) === 5n)) &&
      (!(xaBeX64SpTryAddLeaFold(v, i, n, ltM) === null)))) {
      const m = xaBeX64SpTryAddLeaFold(v, i, n, ltM);
      return xaBeX64SpPostPolish(v, tail(m), n, lblM, ltM, badM, append(head(m), acc));
    } else {
      return xaBeX64SpPostPolish(v, al_wrap((i + 1n)), n, lblM, ltM, badM, cons(ins, acc));
    }
  }
}

/** Scan up to 5 `r`-free ops after `(11 r imm1)` for `(148 r b r 0 imm2)` (folding `imm1` into the `lea` disp). */
// local
function xaBeX64SpTryAddLeaFold(v: unknown, i: unknown, n: unknown, ltM: unknown): unknown {
  const ins = al_vec_ref(v, i);
  const r = head(tail(ins));
  const imm1 = nth(2n, ins);
  if ((!(al_truthy(xaBeX64PpFlagsDeadP(xaBeX64SpVecTail(v, al_wrap((i + 1n)), n, null), 16n))))) {
    return null;
  } else {
    return xaBeX64SpScanAddLea(v, al_wrap((i + 1n)), n, r, imm1, ltM, 5n, null);
  }
}

/** Helper walk for `xa-be-x64-sp-try-add-lea-fold`. */
// local
function xaBeX64SpScanAddLea(v: unknown, j: unknown, n: unknown, r: unknown, imm1: unknown, ltM: unknown, fuel: bigint, acc: unknown): unknown {
  if (((j >= n) || (fuel <= 0n))) {
    return null;
  } else {
    const ins = al_vec_ref(v, j);
    const op = head(ins);
    if (((op === 148n) &&
      (head(tail(ins)) === r) &&
      (nth(4n, ins) === 0n) &&
      (((nth(3n, ins) === r) && (!(nth(2n, ins) === r))) ||
        ((nth(2n, ins) === r) && (!(nth(3n, ins) === r)))) &&
      al_truthy((() => {
        const b = ((nth(3n, ins) === r) ? nth(2n, ins) : nth(3n, ins));
        const d2 = (imm1 + nth(5n, ins));
        return (al_truthy(xaBeX64I32Fits(d2)) ? al_bool((!((b === 5n) && (d2 < 0n)))) : null);
      })()))) {
      const b = ((nth(3n, ins) === r) ? nth(2n, ins) : nth(3n, ins));
      return cons(cons([148n, r, b, r, 0n, (imm1 + nth(5n, ins))], acc), al_wrap((j + 1n)));
    } else if ((((op === 4n) || (op === 10n) || (op === 11n) || (op === 12n)) && (!(head(tail(ins)) === r)))) {
      return xaBeX64SpScanAddLea(v, al_wrap((j + 1n)), n, r, imm1, ltM, al_wrap((fuel - 1n)), cons(ins, acc));
    } else if (((op === 22n) && (!(head(tail(ins)) === r)) && (!(nth(2n, ins) === r)))) {
      return xaBeX64SpScanAddLea(v, al_wrap((j + 1n)), n, r, imm1, ltM, al_wrap((fuel - 1n)), cons(ins, acc));
    } else if ((((op === 5n) || (op === 6n)) && al_truthy(xaBeX64SpTrapLblP(nth(2n, ins), ltM)))) {
      return xaBeX64SpScanAddLea(v, al_wrap((j + 1n)), n, r, imm1, ltM, al_wrap((fuel - 1n)), cons(ins, acc));
    } else {
      return null;
    }
  }
}

/**
 * Framed `no-tc`+`noguard` spill optimization: base-add remat/fold, free NHR cs promotion, redundant diamond threading,
 * entry-dominated alignment-check elision, and post-polish (dead-cs lea-delta, dup-reload, add+lea).
 * Fails closed if `ir` contains any indirect register jump (`op 60`).
 */
export function xaBeX64FramedRawOpt(ir: unknown, allowP: unknown): unknown {
  if (((ir === null) || (!al_truthy(allowP)) || al_truthy(xaBeX64ExtHasIndirectP(ir)))) {
    return ir;
  } else {
    const ir1 = xaBeX64RematAddSpills(ir);
    const ir2 = xaBeX64PromoteOneSpill(ir1);
    const ir3 = xaBeX64DropEntryDomTests(ir2);
    const lt = xaBeX64PpLblTails(ir3, new Map());
    const mx = al_wrap((xaBeX64SpMaxLbl(ir3, 100000n) + 1n));
    const ir4 = xaBeX64SpThreadDiamond(ir3, lt, mx, new Map(), null);
    const sp4 = xaBeX64FcsSplitPro(ir4, null);
    const sc4 = ((sp4 === null) ? null : xaBeX64SpScanRbp(nth(2n, sp4), new Map(), new Map()));
    const bad4 = ((sc4 === null) ? null : head(sc4));
    const ix = xaBeX64SpIndexIr(ir4, 0n, new Map(), null);
    const lt4 = xaBeX64PpLblTails(ir4, new Map());
    return xaBeX64SpPostPolish(head(ix), 0n, al_len(head(ix)), tail(ix), lt4, bad4, null);
  }
}

/** Fold `(23 d s)` (`add d, s`) into a directly following `[d+disp]` load or store as a scale-1 SIB op when `d` and flags die. */
export function xaBeX64LvFoldAddSib(d: unknown, s: unknown, o0: unknown, l0: unknown): unknown {
  if (((d === 4n) || (d === 5n) || (s === 4n) || (s === 5n) || (!((l0 & 65536n) === 0n)))) {
    return null;
  } else {
    const op0 = head(o0);
    const dDead = al_bool(((l0 & al_wrap((1n << (d & 63n)))) === 0n));
    if ((((op0 === 11n) || (op0 === 12n)) &&
      (nth(1n, o0) === d) &&
      al_truthy((() => {
        const dp = ((op0 === 11n) ? nth(2n, o0) : al_wrap((0n - nth(2n, o0))));
        return xaBeX64I32Fits(dp);
      })()))) {
      return [148n, d, d, s, 0n, ((op0 === 11n) ? nth(2n, o0) : al_wrap((0n - nth(2n, o0))))];
    } else if (((op0 === 14n) &&
      (nth(2n, o0) === d) &&
      ((nth(1n, o0) === d) || al_truthy(dDead)) &&
      (!(nth(1n, o0) === 4n)) &&
      (!(nth(1n, o0) === 5n)) &&
      al_truthy(xaBeX64I32Fits(nth(3n, o0))))) {
      return [148n, nth(1n, o0), d, s, 0n, nth(3n, o0)];
    } else if ((((op0 === 2n) || (op0 === 38n)) &&
      (nth(2n, o0) === d) &&
      ((nth(1n, o0) === d) || al_truthy(dDead)) &&
      al_truthy(xaBeX64I32Fits(nth(3n, o0))))) {
      const nop = ((op0 === 2n) ? 187n : 40n);
      const dp = nth(3n, o0);
      if ((dp === 0n)) {
        return [nop, nth(1n, o0), d, s];
      } else {
        return [nop, nth(1n, o0), d, s, dp];
      }
    } else if ((((op0 === 3n) || (op0 === 39n)) &&
      (nth(1n, o0) === d) &&
      al_truthy(dDead) &&
      (!(nth(3n, o0) === d)) &&
      al_truthy(xaBeX64I32Fits(nth(2n, o0))))) {
      const nop = ((op0 === 3n) ? 188n : 41n);
      const dp = nth(2n, o0);
      if ((dp === 0n)) {
        return [nop, d, s, nth(3n, o0)];
      } else {
        return [nop, d, s, nth(3n, o0), dp];
      }
    } else {
      return null;
    }
  }
}

/** Fold `(34 a k)` (k in 1..3) into following `(23 d b)`, `(148 d b i 0 disp)`, or (k=3) `(187/188)` scaled SIB op. */
export function xaBeX64LvFoldShlAdd(a: unknown, k: unknown, o0: unknown, l0: unknown): unknown {
  if (((!numberp(k)) || (k < 1n) || (k > 3n) || (a === 4n) || (a === 5n) || (!((l0 & 65536n) === 0n)))) {
    return null;
  } else {
    const op0 = head(o0);
    const ad = al_bool(((l0 & al_wrap((1n << (a & 63n)))) === 0n));
    if ((op0 === 23n)) {
      const d = nth(1n, o0);
      const b = nth(2n, o0);
      if (((d === 4n) || (d === 5n) || (b === 4n) || (b === 5n) || (d === b))) {
        return null;
      } else if ((d === a)) {
        return [148n, a, b, a, k, 0n];
      } else if (((b === a) && al_truthy(ad))) {
        return [148n, d, d, a, k, 0n];
      } else {
        return null;
      }
    } else if (((op0 === 148n) && (nth(4n, o0) === 0n) && ((nth(1n, o0) === a) || al_truthy(ad)))) {
      const b = nth(2n, o0);
      const ix = nth(3n, o0);
      const other = (((ix === a) && (!(b === a))) ? b : (((b === a) && (!(ix === a))) ? ix : -1n));
      if (((other < 0n) || (other === 5n))) {
        return null;
      } else {
        return [148n, nth(1n, o0), other, a, k, nth(5n, o0)];
      }
    } else if (((k === 3n) && (op0 === 187n) && ((nth(1n, o0) === a) || al_truthy(ad)))) {
      const b = nth(2n, o0);
      const ix = nth(3n, o0);
      const dp = xaIdxDisp(o0);
      const other = (((ix === a) && (!(b === a))) ? b : (((b === a) && (!(ix === a))) ? ix : -1n));
      if (((other < 0n) || (other === 5n))) {
        return null;
      } else if ((dp === 0n)) {
        return [44n, nth(1n, o0), other, a];
      } else {
        return [44n, nth(1n, o0), other, a, dp];
      }
    } else if (((k === 3n) && (op0 === 188n) && al_truthy(ad) && (!(nth(3n, o0) === a)))) {
      const b = nth(1n, o0);
      const ix = nth(2n, o0);
      const dp = xaIdxDisp(o0);
      const other = (((ix === a) && (!(b === a))) ? b : (((b === a) && (!(ix === a))) ? ix : -1n));
      if (((other < 0n) || (other === 5n))) {
        return null;
      } else if ((dp === 0n)) {
        return [45n, other, a, nth(3n, o0)];
      } else {
        return [45n, other, a, nth(3n, o0), dp];
      }
    } else {
      return null;
    }
  }
}

/** Fold `(148 d b idx sc disp1)` into a directly following displacement add/lea or matching-scale SIB load/store. */
export function xaBeX64LvFoldLeasib(ins: unknown, o0: unknown, l0: unknown): unknown {
  const d = nth(1n, ins);
  const b = nth(2n, ins);
  const ix = nth(3n, ins);
  const sc = nth(4n, ins);
  const dp1 = nth(5n, ins);
  const op0 = head(o0);
  const dDead = al_bool(((l0 & al_wrap((1n << (d & 63n)))) === 0n));
  if (((b === 5n) || (ix === 4n) || (ix === 5n))) {
    return null;
  } else if ((((op0 === 11n) || (op0 === 12n)) && (nth(1n, o0) === d) && ((l0 & 65536n) === 0n))) {
    const sum_2 = (dp1 + ((op0 === 11n) ? nth(2n, o0) : al_wrap((0n - nth(2n, o0)))));
    if (al_truthy(xaBeX64I32Fits(sum_2))) {
      return [148n, d, b, ix, sc, sum_2];
    } else {
      return null;
    }
  } else if (((op0 === 14n) &&
    (nth(2n, o0) === d) &&
    ((nth(1n, o0) === d) || al_truthy(dDead)) &&
    (!(nth(1n, o0) === 4n)) &&
    (!(nth(1n, o0) === 5n)) &&
    al_truthy(xaBeX64I32Fits((dp1 + nth(3n, o0)))))) {
    return [148n, nth(1n, o0), b, ix, sc, (dp1 + nth(3n, o0))];
  } else if ((((op0 === 2n) || (op0 === 38n) || (op0 === 135n) || (op0 === 245n) || (op0 === 261n)) &&
    (nth(2n, o0) === d) &&
    ((nth(1n, o0) === d) || al_truthy(dDead)) &&
    al_truthy(xaBeX64I32Fits((dp1 + nth(3n, o0)))))) {
    const sum_2 = (dp1 + nth(3n, o0));
    const nop = (((op0 === 2n) && (sc === 3n)) ? 44n : (((op0 === 2n) && (sc === 0n)) ? 187n : (((op0 === 38n) && (sc === 0n)) ? 40n : (((op0 === 245n) && (sc === 0n)) ? 246n : (((op0 === 135n) && (sc === 2n)) ? 42n : (((op0 === 135n) && (sc === 0n)) ? 247n : (((op0 === 261n) && (sc === 2n)) ? 120n : 0n)))))));
    if ((nop === 0n)) {
      return null;
    } else if ((sum_2 === 0n)) {
      return [nop, nth(1n, o0), b, ix];
    } else {
      return [nop, nth(1n, o0), b, ix, sum_2];
    }
  } else if ((((op0 === 3n) || (op0 === 39n) || (op0 === 136n)) &&
    (nth(1n, o0) === d) &&
    al_truthy(dDead) &&
    (!(nth(3n, o0) === d)) &&
    al_truthy(xaBeX64I32Fits((dp1 + nth(2n, o0)))))) {
    const sum_2 = (dp1 + nth(2n, o0));
    const nop = (((op0 === 3n) && (sc === 3n)) ? 45n : (((op0 === 3n) && (sc === 0n)) ? 188n : (((op0 === 39n) && (sc === 0n)) ? 41n : (((op0 === 136n) && (sc === 2n)) ? 43n : (((op0 === 136n) && (sc === 0n)) ? 248n : 0n)))));
    if ((nop === 0n)) {
      return null;
    } else if ((sum_2 === 0n)) {
      return [nop, b, ix, nth(3n, o0)];
    } else {
      return [nop, b, ix, nth(3n, o0), sum_2];
    }
  } else {
    return null;
  }
}

/** Match 1..2 consecutive integer `jcc` ops whose targets keep `r` dead for `shl`+`cmp` chain elision. */
// local
function xaBeX64LvShlCmpJccs(r: unknown, xs: unknown, ls: unknown, lblToBid: unknown, liveInM: unknown, jn: unknown, acc: unknown): unknown {
  if (((jn > 0n) &&
    pairp(xs) &&
    al_truthy((() => {
      const x = head(xs);
      return (
        ((head(x) === 5n) || (head(x) === 6n))
          ? (
            al_truthy(xaBeX64InvertibleCcP(nth(1n, x)))
              ? (() => {
                const tin = xaBeX64LvTgtIn(nth(2n, x), lblToBid, liveInM);
                return (al_bool((tin >= 0n)) && al_bool(((tin & al_wrap((1n << (r & 63n)))) === 0n)));
              })()
              : null
          )
          : null
      );
    })()))) {
    return xaBeX64LvShlCmpJccs(r, tail(xs), tail(ls), lblToBid, liveInM, al_wrap((jn - 1n)), cons(head(xs), acc));
  } else {
    return [acc, xs, ls];
  }
}

/**
 * Match 1..8 `(10 r K_i)` + `jcc` comparisons right after zero-extended load + `shl r, k` (k in 1..3) with `r` dead at
 * every exit, returning `(list rev-rewritten live-after tail-out tail-lives)` or nil.
 */
export function xaBeX64LvShlCmpChain(r: unknown, k: unknown, mask: unknown, xs: unknown, ls: unknown, lblToBid: unknown, liveInM: unknown, n: unknown, acc: unknown): unknown {
  if (((n <= 0n) || (xs === null))) {
    return null;
  } else {
    const x = head(xs);
    const lx = head(ls);
    if (((head(x) === 10n) &&
      (nth(1n, x) === r) &&
      al_truthy((() => {
        const imm = nth(2n, x);
        return (numberp(imm) && (al_bool((imm >= 0n)) && al_bool(((imm & mask) === 0n))));
      })()))) {
      const ncmp = [10n, r, (nth(2n, x) >> (k & 63n))];
      if (((lx & al_wrap((1n << (r & 63n)))) === 0n)) {
        if (((tail(xs) === null) ||
          (!((head(head(tail(xs))) === 5n) || (head(head(tail(xs))) === 6n))) ||
          al_truthy(xaBeX64InvertibleCcP(nth(1n, head(tail(xs))))))) {
          return [cons(ncmp, acc), lx, tail(xs), tail(ls)];
        } else {
          return null;
        }
      } else {
        const jr = xaBeX64LvShlCmpJccs(r, tail(xs), tail(ls), lblToBid, liveInM, 2n, cons(ncmp, acc));
        if (al_eq(nth(1n, jr), tail(xs))) {
          return null;
        } else {
          return xaBeX64LvShlCmpChain(r, k, mask, nth(1n, jr), nth(2n, jr), lblToBid, liveInM, al_wrap((n - 1n)), nth(0n, jr));
        }
      }
    } else {
      return null;
    }
  }
}

/** Return written-GPR bitmask for pure store-free/call-free GPR op inside a cold negative-index stub, or -1 if disallowed. */
// local
function xaBeX64CcStubW(ins: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case 10n:
    case 22n:
    case 28n:
    case 263n:
    {
      return 0n;
    }
    case 1n:
    case 4n:
    case 11n:
    case 12n:
    case 14n:
    case 23n:
    case 24n:
    case 25n:
    case 26n:
    case 27n:
    case 31n:
    case 32n:
    case 33n:
    case 34n:
    case 35n:
    case 36n:
    case 141n:
    case 148n:
    case 163n:
    {
      return al_wrap((1n << (nth(1n, ins) & 63n)));
    }
    case 140n:
    {
      return al_wrap((1n << (nth(2n, ins) & 63n)));
    }
    default:
    {
      return -1n;
    }
  }
}

/** Walk at most `lim` pure ops after `(5/6 cc L_cold)` to find an immediate local label `(0 L_ret)` and return `(L_ret . wmask)`. */
// local
function xaBeX64CcBridge(xs: unknown, lim: unknown, wmask: unknown): unknown {
  if (((xs === null) || (lim < 0n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((op === 0n)) {
      if (al_truthy(xaBeX64PeepLocalLblP(head(tail(ins))))) {
        return cons(head(tail(ins)), wmask);
      } else {
        return null;
      }
    } else if ((lim === 0n)) {
      return null;
    } else {
      const w = xaBeX64CcStubW(ins);
      if ((w < 0n)) {
        return null;
      } else {
        return xaBeX64CcBridge(tail(xs), al_wrap((lim - 1n)), (wmask | w));
      }
    }
  }
}

/** Walk at most `lim` pure store-free/call-free ops from `(0 L_cold)` to its return jump `(5/6/7 ... L_ret)`. */
// local
function xaBeX64CcStubEnd(xs: unknown, lim: unknown, wmask: unknown): unknown {
  if (((xs === null) || (lim <= 0n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((((op === 5n) || (op === 6n)) && al_truthy(xaBeX64PeepLocalLblP(nth(2n, ins))))) {
      return cons(nth(2n, ins), wmask);
    } else if (((op === 7n) && al_truthy(xaBeX64PeepLocalLblP(head(tail(ins)))))) {
      return cons(head(tail(ins)), wmask);
    } else {
      const w = xaBeX64CcStubW(ins);
      if ((w < 0n)) {
        return null;
      } else {
        return xaBeX64CcStubEnd(tail(xs), al_wrap((lim - 1n)), (wmask | w));
      }
    }
  }
}

/** Single linear scan collecting label positions, no-fallthrough flags, jump counts, bridges, and pure cold stubs. */
// local
function xaBeX64CcScan(xs: unknown, idx: unknown, prevNf: unknown, posM: unknown, nfM: unknown, jcntM: unknown, badM: unknown, brM: unknown, stM: unknown): unknown {
  if ((xs === null)) {
    return [posM, nfM, jcntM, badM, brM, stM];
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if (((op === 60n) || (op === 46n))) {
      return null;
    } else if ((op === 0n)) {
      const lbl = head(tail(ins));
      const pm1 = mapPut(posM, lbl, idx);
      const nf1 = (al_truthy(prevNf) ? mapPut(nfM, lbl, true) : nfM);
      const st1 = (
        (al_truthy(prevNf) && al_truthy(xaBeX64PeepLocalLblP(lbl)))
          ? (() => {
            const se = xaBeX64CcStubEnd(r1, 8n, 0n);
            if ((se === null)) {
              return stM;
            } else {
              return mapPut(stM, lbl, se);
            }
          })()
          : stM
      );
      return xaBeX64CcScan(r1, al_wrap((idx + 1n)), null, pm1, nf1, jcntM, badM, brM, st1);
    } else if (((op === 5n) || (op === 6n))) {
      const tgt = nth(2n, ins);
      const jc1 = mapPut(jcntM, tgt, al_wrap(((jcntM.has(tgt) ? (jcntM.get(tgt) ?? null) : 0n) + 1n)));
      const br1 = (
        (al_truthy(xaBeX64PeepLocalLblP(tgt)) && (!brM.has(tgt)))
          ? (() => {
            const b = xaBeX64CcBridge(r1, 4n, 0n);
            if ((b === null)) {
              return brM;
            } else {
              return mapPut(brM, tgt, b);
            }
          })()
          : brM
      );
      return xaBeX64CcScan(r1, al_wrap((idx + 1n)), null, posM, nfM, jc1, badM, br1, stM);
    } else if ((op === 7n)) {
      const tgt = head(tail(ins));
      return xaBeX64CcScan(r1, al_wrap((idx + 1n)), true, posM, nfM, mapPut(jcntM, tgt, al_wrap(((jcntM.has(tgt) ? (jcntM.get(tgt) ?? null) : 0n) + 1n))), badM, brM, stM);
    } else if (((op === 8n) || (op === 9n) || (op === 17n) || (op === 47n))) {
      return xaBeX64CcScan(r1, al_wrap((idx + 1n)), al_bool((op === 8n)), posM, nfM, jcntM, mapPut(badM, head(tail(ins)), true), brM, stM);
    } else if (((op === 15n) || (op === 16n))) {
      return xaBeX64CcScan(r1, al_wrap((idx + 1n)), null, posM, nfM, jcntM, mapPut(badM, nth(2n, ins), true), brM, stM);
    } else {
      return xaBeX64CcScan(r1, al_wrap((idx + 1n)), al_bool((op === 21n)), posM, nfM, jcntM, badM, brM, stM);
    }
  }
}

/** Populate `pred-m` with `('cold-clob . mask)` for every cold-return diamond label `L_ret` proved store-free. */
// local
function xaBeX64CcFill(ks: unknown, posM: unknown, nfM: unknown, jcntM: unknown, badM: unknown, brM: unknown, stM: unknown, ref0: unknown, predM: unknown): unknown {
  if ((ks === null)) {
    return predM;
  } else {
    const lc = head(ks);
    const se = (stM.get(lc) ?? null);
    const lr = head(se);
    const br = (brM.get(lc) ?? null);
    if ((nfM.has(lc) &&
      al_equal((jcntM.get(lc) ?? null), 1n) &&
      (!badM.has(lc)) &&
      (!ref0.has(lc)) &&
      (!(br === null)) &&
      al_equal(head(br), lr) &&
      al_equal((jcntM.get(lr) ?? null), 1n) &&
      (!badM.has(lr)) &&
      (!ref0.has(lr)) &&
      posM.has(lr) &&
      posM.has(lc) &&
      ((posM.get(lr) ?? null) < (posM.get(lc) ?? null)))) {
      return xaBeX64CcFill(tail(ks), posM, nfM, jcntM, badM, brM, stM, ref0, mapPut(predM, lr, cons(sym("cold-clob"), (tail(se) | tail(br)))));
    } else {
      return xaBeX64CcFill(tail(ks), posM, nfM, jcntM, badM, brM, stM, ref0, predM);
    }
  }
}

/**
 * Record `('cold-clob . gpr-mask)` in `pred-m` for every bounds-check cold-return diamond so peep preserves
 * `slot-m` and `copy-m` across unmodified registers.
 */
export function xaBeX64PeepColdClobs(xs: unknown, ref0: unknown, predM: unknown): unknown {
  const r0 = ((ref0 === null) ? new Map() : ref0);
  const pm = ((predM === null) ? new Map() : predM);
  const sc = xaBeX64CcScan(xs, 0n, null, new Map(), new Map(), new Map(), new Map(), new Map(), new Map());
  if (((sc === null) || (al_len(al_vec_ref(sc, 5n)) === 0n))) {
    return pm;
  } else {
    return xaBeX64CcFill(mapKeys(al_vec_ref(sc, 5n)), al_vec_ref(sc, 0n), al_vec_ref(sc, 1n), al_vec_ref(sc, 2n), al_vec_ref(sc, 3n), al_vec_ref(sc, 4n), al_vec_ref(sc, 5n), r0, pm);
  }
}

/** Filter `copy-m` dropping any entry touching a GPR in `mask` (without relinking). */
// local
function xaBeX64PeepCmMask(mask: unknown, al: unknown, acc: unknown): unknown {
  if ((al === null)) {
    return acc;
  } else {
    const p = head(al);
    return xaBeX64PeepCmMask(mask, tail(al), (
      (((mask & al_wrap((1n << (head(p) & 63n)))) === 0n) &&
        ((mask & al_wrap((1n << (tail(p) & 63n)))) === 0n))
        ? cons(p, acc)
        : acc
    ));
  }
}

/** Filter `slot-m` dropping any entry cached in a GPR in `mask`. */
// local
function xaBeX64PeepSmMask(mask: unknown, al: unknown, acc: unknown): unknown {
  if ((al === null)) {
    return acc;
  } else {
    const p = head(al);
    return xaBeX64PeepSmMask(mask, tail(al), (((mask & al_wrap((1n << (tail(p) & 63n)))) === 0n) ? cons(p, acc) : acc));
  }
}

/** Drop every `copy-m` and `slot-m` entry mentioning any GPR bit set in `mask`, returning `(cm . sm)`. */
export function xaBeX64PeepKillMask(mask: unknown, cm: unknown, sm: unknown): unknown {
  if ((mask === 0n)) {
    return cons(cm, sm);
  } else {
    return cons(
      ((cm === null) ? null : xaBeX64PeepCmMask(mask, cm, null)),
      ((sm === null) ? null : xaBeX64PeepSmMask(mask, sm, null))
    );
  }
}

/**
 * True when `xs` has zero direct `jcc`/`jmp` edges targeting `"rt_prim_oob"` and every `(9 "rt_prim_oob")` call is
 * immediately followed by `(75)` (`pause` unreachable trap tail).
 */
export function xaBeX64TrapCallOnlyP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if ((((op === 5n) || (op === 6n)) && al_equal(nth(2n, ins), "rt_prim_oob"))) {
      return null;
    } else if ((((op === 7n) || (op === 8n)) && al_equal(nth(1n, ins), "rt_prim_oob"))) {
      return null;
    } else if (((op === 9n) && al_equal(nth(1n, ins), "rt_prim_oob"))) {
      if ((pairp(r1) && al_equal(head(r1), [75n]))) {
        return xaBeX64TrapCallOnlyP(tail(r1));
      } else {
        return null;
      }
    } else {
      return xaBeX64TrapCallOnlyP(r1);
    }
  }
}

/** Find maximum numeric local label in `xs` and detect whether `xs` establishes an `rbp` frame (`(18 5) (1 5 4)`). */
// local
function xaBeX64TrapScan(xs: unknown, mx: unknown, framed: unknown, prev: unknown): unknown {
  if ((xs === null)) {
    return cons(mx, framed);
  } else {
    const ins = head(xs);
    const op = head(ins);
    const mx1 = (((op === 0n) && numberp(nth(1n, ins)) && (nth(1n, ins) > mx)) ? nth(1n, ins) : mx);
    const fr1 = (al_truthy(framed) ? framed : (al_equal(ins, [1n, 5n, 4n]) && al_equal(prev, [18n, 5n])));
    return xaBeX64TrapScan(tail(xs), mx1, fr1, ins);
  }
}

/** Rewrite any collapsed `jcc`/`jmp "rt_prim_oob"` to target local stub label `stub-lbl`, tracking whether any matched. */
// local
function xaBeX64TrapRedir(xs: unknown, stubLbl: unknown, hit: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(reverse(acc), hit);
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((((op === 5n) || (op === 6n)) && al_equal(nth(2n, ins), "rt_prim_oob"))) {
      return xaBeX64TrapRedir(tail(xs), stubLbl, true, cons([op, nth(1n, ins), stubLbl], acc));
    } else if ((((op === 7n) || (op === 8n)) && al_equal(nth(1n, ins), "rt_prim_oob"))) {
      return xaBeX64TrapRedir(tail(xs), stubLbl, true, cons([op, stubLbl], acc));
    } else {
      return xaBeX64TrapRedir(tail(xs), stubLbl, hit, cons(ins, acc));
    }
  }
}

/**
 * Opt-in freestanding trap-call preservation (`keep-call-trap-p`, default `nil`): no-op on hosted builds so preassembled
 * templates stay byte-identical; when true, redirects any collapsed `jcc`/`jmp "rt_prim_oob"` through a local call stub.
 */
export function xaBeX64PeepKeepCallTrap(ir: unknown, keepCallTrapP: unknown): unknown {
  if (((keepCallTrapP === null) || al_truthy(xaBeX64TrapCallOnlyP(ir)))) {
    return ir;
  } else {
    const sc = xaBeX64TrapScan(ir, 10000n, null, null);
    const stubLbl = al_wrap((head(sc) + 1n));
    const framed = tail(sc);
    const rd = xaBeX64TrapRedir(ir, stubLbl, null, null);
    const stub = (
      al_truthy(framed)
        ? [[0n, stubLbl], [9n, "rt_prim_oob"], [75n]]
        : [[0n, stubLbl], [18n, 5n], [1n, 5n, 4n], [9n, "rt_prim_oob"], [75n]]
    );
    const out = (al_truthy(tail(rd)) ? xaAppendFast(head(rd), stub) : head(rd));
    if (al_truthy(xaBeX64TrapCallOnlyP(out))) {
      return out;
    } else {
      throw new Error("xa-be-x64-peep-keep-call-trap: call rt_prim_oob missing trailing (75) trap tail");
    }
  }
}

/** Emit a first-class 256-bit AVX2 packed 64-bit integer binop (`xor`/`add`/`sub`/`or`/`and`) on `(d, s1, s2)`. */
export function xaBeX64AvxV256Bin(op: unknown, d: unknown, s1: unknown, s2: unknown): unknown {
  switch (op) {
    case sym("xor"):
    {
      return [113n, d, s1, s2];
    }
    case sym("add"):
    {
      return [172n, d, s1, s2];
    }
    case sym("sub"):
    {
      return [249n, d, s1, s2];
    }
    case sym("or"):
    {
      return [174n, d, s1, s2];
    }
    default:
    {
      return [250n, d, s1, s2];
    }
  }
}

/** Emit a first-class 64-bit scalar GPR binop (`xor`/`add`/`sub`/`or`/`and`/`mul`) on `(d, s)`. */
export function xaBeX64AvxScBin(op: unknown, d: unknown, s: unknown): unknown {
  switch (op) {
    case sym("xor"):
    {
      return [27n, d, s];
    }
    case sym("add"):
    {
      return [23n, d, s];
    }
    case sym("sub"):
    {
      return [24n, d, s];
    }
    case sym("or"):
    {
      return [25n, d, s];
    }
    case sym("and"):
    {
      return [26n, d, s];
    }
    default:
    {
      return [37n, d, s];
    }
  }
}

/** Broadcast 64-bit GPR `r` into all four 64-bit lanes of `ymm_y` (`vmovq xmm_y, r; vpbroadcastq ymm_y, xmm_y`). */
export function xaBeX64AvxV256Bcast(y: unknown, r: unknown, acc: unknown): unknown {
  return cons([256n, y, y], cons([259n, y, r], acc));
}

/** Broadcast 64-bit immediate `k` into all four 64-bit lanes of `ymm_y` via scratch GPR `tmp`. */
export function xaBeX64AvxV256BcastImm(y: unknown, k: unknown, tmp: unknown, acc: unknown): unknown {
  return xaBeX64AvxV256Bcast(y, tmp, cons([4n, tmp, k], acc));
}

/** Insert integer `x` into ascending list `xs` (length <= 12). */
// local
function xaBeX64AvxInsInt(x: bigint, xs: unknown, revPfx: unknown): unknown {
  if (((xs === null) || (x <= head(xs)))) {
    return xaRevPrepend(revPfx, cons(x, xs));
  } else {
    return xaBeX64AvxInsInt(x, tail(xs), cons(head(xs), revPfx));
  }
}

/** Sort a short integer list `xs` into ascending order. */
// local
function xaBeX64AvxSortInts(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaBeX64AvxSortInts(tail(xs), xaBeX64AvxInsInt(head(xs), acc, null));
  }
}

/** True when two affine tuples `a` and `b` represent the same multiset sum `(base, pos, neg, imm)`. */
// local
function xaBeX64AvxAffEqP(a: unknown, b: unknown): unknown {
  return (
    al_equal(nth(0n, a), nth(0n, b)) &&
    (
      al_equal(nth(3n, a), nth(3n, b)) &&
      (
        al_equal(xaBeX64AvxSortInts(nth(1n, a), null), xaBeX64AvxSortInts(nth(1n, b), null)) &&
        al_equal(xaBeX64AvxSortInts(nth(2n, a), null), xaBeX64AvxSortInts(nth(2n, b), null))
      )
    )
  );
}

/** Halve a sorted register multiset `rs` when every element occurs in adjacent pairs, else `(cons nil nil)`. */
// local
function xaBeX64AvxHalfRs(rs: unknown, acc: unknown): unknown {
  if ((rs === null)) {
    return cons(true, reverse(acc));
  } else if (((tail(rs) === null) || (!(head(rs) === head(tail(rs)))))) {
    return cons(null, null);
  } else {
    return xaBeX64AvxHalfRs(tail(tail(rs)), cons(head(rs), acc));
  }
}

/** Compute `D / 2` for an invariant affine tuple `d = (nil pos neg imm)`, or nil if not structurally even. */
export function xaBeX64AvxAffHalf(d: unknown): unknown {
  if (((d === null) || (!(nth(0n, d) === null)) || (!((nth(3n, d) & 1n) === 0n)))) {
    return null;
  } else {
    const hp = xaBeX64AvxHalfRs(xaBeX64AvxSortInts(nth(1n, d), null), null);
    const hn = (
      al_truthy(head(hp))
        ? xaBeX64AvxHalfRs(xaBeX64AvxSortInts(nth(2n, d), null), null)
        : cons(null, null)
    );
    if (al_truthy(head(hn))) {
      const im = nth(3n, d);
      const him = ((im < 0n) ? al_wrap((0n - (al_wrap((0n - im)) >> 1n))) : (im >> 1n));
      return [null, tail(hp), tail(hn), him];
    } else {
      return null;
    }
  }
}

/** Return `step2 = D / 2` when `(o0, o1, o2, o3, D)` satisfies `o2 = o0+step2`, `o3 = o1+step2`, `D = 2*step2`, else nil. */
export function xaBeX64AvxStep2(o0: unknown, o1: unknown, o2: unknown, o3: unknown, d: unknown): unknown {
  const h = xaBeX64AvxAffHalf(d);
  if ((h === null)) {
    return null;
  } else {
    const c2 = xaBeX64AvxAffComb(o0, h, 1n);
    const c3 = xaBeX64AvxAffComb(o1, h, 1n);
    if (((!(c2 === null)) &&
      (!(c3 === null)) &&
      al_truthy(xaBeX64AvxAffEqP(c2, o2)) &&
      al_truthy(xaBeX64AvxAffEqP(c3, o3)))) {
      return h;
    } else {
      return null;
    }
  }
}

/** Scale 4-lane `ymm_y` (`y >= 2`) by small positive factor `k` (`1`, `2`, `3`, or `4`) using `vpaddq` and scratch `ymm0`. */
export function xaBeX64AvxScaleY(y: unknown, k: bigint, acc: unknown): unknown {
  switch (k) {
    case 2n:
    {
      return cons([172n, y, y, y], acc);
    }
    case 3n:
    {
      return cons([172n, y, y, 0n], cons([172n, 0n, y, y], acc));
    }
    case 4n:
    {
      return cons([172n, y, y, y], cons([172n, y, y, y], acc));
    }
    default:
    {
      return acc;
    }
  }
}

/** Prescan `xs`: fail closed on any XMM/YMM op, indirect jump (60), or data label (47); require a backward local jcc. */
// local
function xaBeX64AvxFnPrescan(xs: unknown, seen: unknown, hasBack: unknown): unknown {
  if ((xs === null)) {
    return hasBack;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((op === 60n) || (op === 47n))) {
      return null;
    } else if ((op === 0n)) {
      const l = nth(1n, ins);
      return xaBeX64AvxFnPrescan(tail(xs), (al_truthy(xaBeX64PeepLocalLblP(l)) ? mapPut(seen, l, true) : seen), hasBack);
    } else if (((op === 5n) || (op === 6n))) {
      const tgt = nth(2n, ins);
      return xaBeX64AvxFnPrescan(tail(xs), seen, (
        al_truthy(hasBack)
          ? hasBack
          : (al_truthy(xaBeX64PeepLocalLblP(tgt)) ? al_bool(seen.has(tgt)) : null)
      ));
    } else if (((!(op === 7n)) &&
      (!(op === 8n)) &&
      (!(op === 9n)) &&
      (!(op === 21n)) &&
      (!(xaBeX64XsClass(op) === 0n)))) {
      return null;
    } else {
      return xaBeX64AvxFnPrescan(tail(xs), seen, hasBack);
    }
  }
}

/** True when normalized rep string `rep` lives in an XMM/YMM register (`'fp` or `'simd`). */
// local
function xaBeX64AvxXmmRepP(rep: unknown): unknown {
  if ((rep === null)) {
    return null;
  } else {
    const rk = xaAirRaRepKind(rep);
    return (al_eq(rk, sym("fp")) || al_eq(rk, sym("simd")));
  }
}

/** True when any entry in rep vector `v[i..n)` lives in an XMM/YMM register. */
// local
function xaBeX64AvxVrepVecXmmP(v: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_truthy(xaBeX64AvxXmmRepP(al_vec_ref(v, i)))) {
    return true;
  } else {
    return xaBeX64AvxVrepVecXmmP(v, al_wrap((i + 1n)), n);
  }
}

/** True when any key in `ks` maps to an XMM/YMM rep in `m`. */
// local
function xaBeX64AvxVrepMapXmmP(m: unknown, ks: unknown): unknown {
  if ((ks === null)) {
    return null;
  } else if (al_truthy(xaBeX64AvxXmmRepP((m.get(head(ks)) ?? null)))) {
    return true;
  } else {
    return xaBeX64AvxVrepMapXmmP(m, tail(ks));
  }
}

/** True when any return type in `rets` lives in an XMM/YMM register. */
// local
function xaBeX64AvxRetsXmmP(rets: unknown): unknown {
  if ((rets === null)) {
    return null;
  } else if (al_truthy(xaBeX64AvxXmmRepP(xaAirRaNormRep(head(rets))))) {
    return true;
  } else {
    return xaBeX64AvxRetsXmmP(tail(rets));
  }
}

/** True when `air-fn` or `fr` carries any FP/SIMD parameter, return, or vreg that could stay live in XMM with zero XMM ops. */
// local
function xaBeX64AvxFnHasXmmP(airFn: unknown, fr: unknown): unknown {
  const vm = ((fr === null) ? null : xaBeX64FrVrepM(fr));
  return (
    (tail(xaBeX64CountParamsKinds(xaAirFnParams(airFn), 0n, 0n)) > 0n)
      ? true
      : al_or(
        xaBeX64AvxRetsXmmP(xaAirFnRets(airFn)),
        () => ((vm === null) ? null : (vecp(vm) ? xaBeX64AvxVrepVecXmmP(vm, 0n, al_len(vm)) : xaBeX64AvxVrepMapXmmP(vm, mapKeys(vm))))
      )
  );
}

/** True when `ir` is an eligible SysV non-runtime user function safe for Hybrid Scalar + SSE2/SSSE3 loop vectorization. */
export function xaBeX64AvxFnOkP(ir: unknown, airFn: unknown, fr: unknown, cmod: unknown): unknown {
  if (((ir === null) ||
    (airFn === null) ||
    (cmod === null) ||
    al_truthy(xaCmodSandboxP(cmod)) ||
    al_truthy(xaTgtWin64AbiP(xaCmodTargetDesc(cmod))) ||
    al_truthy(xaBeX64FrHasSimd(fr)) ||
    al_truthy(xaBeX64AvxFnHasXmmP(airFn, fr)) ||
    al_truthy(xaDwsIrMarkedP(ir)))) {
    return null;
  } else {
    const fname = xaAirFnName(airFn);
    const attrs = xaAirFnAttrs(airFn);
    if (((stringp(fname) && (al_len(fname) >= 3n) && al_truthy(stringEqAt(fname, 0n, "rt_"))) ||
      al_truthy(xaAirVHasAttrP(attrs, "no-tc")) ||
      al_truthy(xaAirVHasAttrP(attrs, "isr")) ||
      al_truthy(xaAirVHasAttrP(attrs, "opt-size")) ||
      al_truthy(xaAirVHasAttrP(attrs, "no-loop-vec")))) {
      return null;
    } else {
      return xaBeX64AvxFnPrescan(ir, new Map(), null);
    }
  }
}

/** True when `ins` mentions GPR `r` (only pure ALU ops appear in candidate loop bodies). */
// local
function xaBeX64AvxBodyUsesRP(ins: unknown, r: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case 1n:
    case 23n:
    case 24n:
    case 25n:
    case 26n:
    case 27n:
    case 37n:
    case 163n:
    {
      return (al_bool((nth(1n, ins) === r)) || al_bool((nth(2n, ins) === r)));
    }
    case 4n:
    case 11n:
    case 12n:
    case 31n:
    case 32n:
    case 33n:
    case 34n:
    case 35n:
    case 61n:
    case 62n:
    case 183n:
    {
      return al_bool((nth(1n, ins) === r));
    }
    case 14n:
    case 77n:
    {
      return (al_bool((nth(1n, ins) === r)) || al_bool((nth(2n, ins) === r)));
    }
    case 148n:
    {
      return (
        al_bool((nth(1n, ins) === r)) ||
        (al_bool((nth(2n, ins) === r)) || al_bool((nth(3n, ins) === r)))
      );
    }
    default:
    {
      return true;
    }
  }
}

/** True when any instruction in list `xs` mentions GPR `r` (conservative on unknown ops). */
// local
function xaBeX64AvxListUsesRP(xs: unknown, r: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_truthy(xaBeX64AvxBodyUsesRP(head(xs), r))) {
    return true;
  } else {
    return xaBeX64AvxListUsesRP(tail(xs), r);
  }
}

/**
 * Find a single `(11/14 cnt step)` (when `inc-p`) or `(12 cnt step)` (when not `inc-p`) within `fuel` ops of latch,
 * optionally allowing one trailing exit copy `(1 copy-r cnt)` after the increment.
 * Returns `(list step cleaned-rev-body copy-r)` or nil (`copy-r` is `-1` when absent).
 */
// local
function xaBeX64AvxFindCntStep(rev: unknown, cnt: unknown, incP: unknown, fuel: bigint, copyR: unknown, skipped: unknown): unknown {
  if (((rev === null) || (fuel <= 0n))) {
    return null;
  } else {
    const ins = head(rev);
    const op = head(ins);
    if ((al_truthy(incP) &&
      (op === 11n) &&
      (nth(1n, ins) === cnt) &&
      numberp(nth(2n, ins)) &&
      (nth(2n, ins) > 0n) &&
      (nth(2n, ins) <= 131072n))) {
      return [nth(2n, ins), xaRevPrepend(skipped, tail(rev)), copyR];
    } else if ((al_truthy(incP) &&
      (op === 14n) &&
      (nth(1n, ins) === cnt) &&
      (nth(2n, ins) === cnt) &&
      numberp(nth(3n, ins)) &&
      (nth(3n, ins) > 0n) &&
      (nth(3n, ins) <= 131072n))) {
      return [nth(3n, ins), xaRevPrepend(skipped, tail(rev)), copyR];
    } else if (((!al_truthy(incP)) &&
      (op === 12n) &&
      (nth(1n, ins) === cnt) &&
      numberp(nth(2n, ins)) &&
      (nth(2n, ins) > 0n) &&
      (nth(2n, ins) <= 131072n))) {
      return [nth(2n, ins), xaRevPrepend(skipped, tail(rev)), copyR];
    } else if (((!al_truthy(incP)) &&
      (op === 14n) &&
      (nth(1n, ins) === cnt) &&
      (nth(2n, ins) === cnt) &&
      numberp(nth(3n, ins)) &&
      (nth(3n, ins) < 0n) &&
      (nth(3n, ins) >= -131072n))) {
      return [al_wrap((0n - nth(3n, ins))), xaRevPrepend(skipped, tail(rev)), copyR];
    } else if (((copyR < 0n) &&
      (op === 1n) &&
      (nth(2n, ins) === cnt) &&
      (!(nth(1n, ins) === cnt)) &&
      (!(nth(1n, ins) === 4n)) &&
      (!(nth(1n, ins) === 5n)) &&
      (!(al_truthy(xaBeX64AvxListUsesRP(skipped, nth(1n, ins))))))) {
      return xaBeX64AvxFindCntStep(tail(rev), cnt, incP, al_wrap((fuel - 1n)), nth(1n, ins), skipped);
    } else if (al_truthy(xaBeX64AvxBodyUsesRP(ins, cnt))) {
      return null;
    } else {
      return xaBeX64AvxFindCntStep(tail(rev), cnt, incP, al_wrap((fuel - 1n)), copyR, cons(ins, skipped));
    }
  }
}

/**
 * Match a counted-loop latch ending in `jcc = (5/6 cc lbl)` on reversed loop instructions `rev-before-jcc`.
 * Returns `(list kind cnt step lim body-fwd copy-r)` where `kind` is `'js`, `'jl-r`, `'jl-m`, `'jl-i`, `'jg`, or `'jne1`,
 * and `copy-r` is `-1` or a GPR assigned `cnt` right after the counter step for the exit edge; else nil.
 */
export function xaBeX64AvxMatchLatch(revBeforeJcc: unknown, jcc: unknown): unknown {
  if ((revBeforeJcc === null)) {
    return null;
  } else {
    const cc = nth(1n, jcc);
    const i0 = head(revBeforeJcc);
    const op0 = head(i0);
    const r0 = tail(revBeforeJcc);
    if (al_equal(cc, "s")) {
      if (((op0 === 11n) &&
        (!(nth(1n, i0) === 4n)) &&
        (!(nth(1n, i0) === 5n)) &&
        numberp(nth(2n, i0)) &&
        (nth(2n, i0) > 0n) &&
        (nth(2n, i0) <= 131072n))) {
        return [sym("js"), nth(1n, i0), nth(2n, i0), null, reverse(r0), -1n];
      } else if (((op0 === 28n) &&
        (nth(1n, i0) === nth(2n, i0)) &&
        (!(nth(1n, i0) === 4n)) &&
        (!(nth(1n, i0) === 5n)))) {
        const f = xaBeX64AvxFindCntStep(r0, nth(1n, i0), true, 5n, -1n, null);
        if ((f === null)) {
          return null;
        } else {
          return [sym("js"), nth(1n, i0), nth(0n, f), null, reverse(nth(1n, f)), nth(2n, f)];
        }
      } else {
        return null;
      }
    } else if (al_equal(cc, "l")) {
      if (((op0 === 22n) &&
        (!(nth(1n, i0) === nth(2n, i0))) &&
        (!(nth(1n, i0) === 4n)) &&
        (!(nth(1n, i0) === 5n)) &&
        (!(nth(2n, i0) === 4n)) &&
        (!(nth(2n, i0) === 5n)))) {
        const cnt = nth(1n, i0);
        const lr = nth(2n, i0);
        const spLd = (
          pairp(r0) &&
          (
            al_bool((head(head(r0)) === 2n)) &&
            (
              al_bool((nth(1n, head(r0)) === lr)) &&
              (
                al_bool((nth(2n, head(r0)) === 5n)) &&
                (numberp(nth(3n, head(r0))) && al_bool((nth(3n, head(r0)) < 0n)))
              )
            )
          )
        );
        if (al_truthy(spLd)) {
          const f = xaBeX64AvxFindCntStep(tail(r0), cnt, true, 5n, -1n, null);
          if (((f === null) || (nth(2n, f) === lr))) {
            return null;
          } else {
            return [sym("jl-m"), cnt, nth(0n, f), cons(nth(3n, head(r0)), lr), reverse(nth(1n, f)), nth(2n, f)];
          }
        } else {
          const f = xaBeX64AvxFindCntStep(r0, cnt, true, 5n, -1n, null);
          if (((f === null) || (nth(2n, f) === lr))) {
            return null;
          } else {
            return [sym("jl-r"), cnt, nth(0n, f), lr, reverse(nth(1n, f)), nth(2n, f)];
          }
        }
      } else if (((op0 === 10n) &&
        (!(nth(1n, i0) === 4n)) &&
        (!(nth(1n, i0) === 5n)) &&
        numberp(nth(2n, i0)) &&
        al_truthy(xaBeX64I32Fits(nth(2n, i0))))) {
        const f = xaBeX64AvxFindCntStep(r0, nth(1n, i0), true, 5n, -1n, null);
        if ((f === null)) {
          return null;
        } else {
          return [sym("jl-i"), nth(1n, i0), nth(0n, f), nth(2n, i0), reverse(nth(1n, f)), nth(2n, f)];
        }
      } else {
        return null;
      }
    } else if ((al_equal(cc, "g") &&
      (op0 === 12n) &&
      (!(nth(1n, i0) === 4n)) &&
      (!(nth(1n, i0) === 5n)) &&
      numberp(nth(2n, i0)) &&
      (nth(2n, i0) > 0n) &&
      (nth(2n, i0) <= 131072n))) {
      return [sym("jg"), nth(1n, i0), nth(2n, i0), null, reverse(r0), -1n];
    } else if ((al_equal(cc, "ne") &&
      (op0 === 12n) &&
      (!(nth(1n, i0) === 4n)) &&
      (!(nth(1n, i0) === 5n)) &&
      al_equal(nth(2n, i0), 1n))) {
      return [sym("jne1"), nth(1n, i0), 1n, null, reverse(r0), -1n];
    } else {
      return null;
    }
  }
}

/** Hash-cons a symbolic DAG node `spec` into `(nodes-rev . (next-id . node-m))`, returning `(id . new-st)`. */
// local
function xaBeX64AvxIntern(spec: unknown, st: unknown): unknown {
  const nodes = head(st);
  const nid = head(tail(st));
  const nm = tail(tail(st));
  const hit = (nm.get(spec) ?? null);
  if ((!(hit === null))) {
    return cons(hit, st);
  } else {
    return cons(nid, cons(cons(spec, nodes), cons(al_wrap((nid + 1n)), mapPut(nm, spec, nid))));
  }
}

/** Initialize symbolic environment for GPRs `0..15` with nodes `(init 0)..(init 15)`. */
// local
function xaBeX64AvxInitSym(r: unknown, env: unknown, nodes: unknown, nm: unknown): unknown {
  if ((r >= 16n)) {
    return [xaAirListToVec(reverse(env)), cons(nodes, cons(16n, nm))];
  } else {
    const sp = [sym("init"), r];
    return xaBeX64AvxInitSym(al_wrap((r + 1n)), cons(r, env), cons(sp, nodes), mapPut(nm, sp, r));
  }
}

/** Record upward-exposed read of GPR `r` (only if not yet in `def-m`). */
// local
function xaBeX64AvxReadBit(r: unknown, defM: unknown, useM: unknown): unknown {
  const b = al_wrap((1n << (r & 63n)));
  if (((defM & b) === 0n)) {
    return (useM | b);
  } else {
    return useM;
  }
}

/** Symbolically execute one pure 64-bit integer instruction, returning `(list env st def-m use-m)` or nil. */
// local
function xaBeX64AvxSymStep(ins: unknown, env: unknown, st: unknown, defM: unknown, useM: unknown, cnt: unknown, limR: unknown): unknown {
  const op = head(ins);
  if (((op === 51n) || (op === 191n))) {
    return [env, st, defM, useM];
  } else {
    const d = nth(1n, ins);
    const badD = (
      al_bool((!numberp(d))) ||
      (
        al_bool((d < 0n)) ||
        (
          al_bool((d >= 16n)) ||
          (
            al_bool((d === 4n)) ||
            (al_bool((d === 5n)) || (al_bool((d === cnt)) || (numberp(limR) && al_bool((d === limR)))))
          )
        )
      )
    );
    if (al_truthy(badD)) {
      return null;
    } else {
      switch (op) {
        case 1n:
        {
          const s = nth(2n, ins);
          if (((s === 4n) || (s === 5n) || (s === cnt))) {
            return null;
          } else {
            const u1 = xaBeX64AvxReadBit(s, defM, useM);
            return [vecSet(env, d, al_vec_ref(env, s)), st, (defM | al_wrap((1n << (d & 63n)))), u1];
          }
        }
        case 4n:
        {
          const k = nth(2n, ins);
          if (((!numberp(k)) || f64p(k))) {
            return null;
          } else {
            const n = xaBeX64AvxIntern([sym("const"), k], st);
            return [vecSet(env, d, head(n)), tail(n), (defM | al_wrap((1n << (d & 63n)))), useM];
          }
        }
        case 163n:
        {
          if ((!(d === nth(2n, ins)))) {
            return null;
          } else {
            const n = xaBeX64AvxIntern([sym("const"), 0n], st);
            return [vecSet(env, d, head(n)), tail(n), (defM | al_wrap((1n << (d & 63n)))), useM];
          }
        }
        case 11n:
        case 12n:
        case 31n:
        case 32n:
        case 33n:
        {
          const k = nth(2n, ins);
          if (((!numberp(k)) || f64p(k))) {
            return null;
          } else {
            const u1 = xaBeX64AvxReadBit(d, defM, useM);
            const ck = xaBeX64AvxIntern([sym("const"), k], st);
            const kop = (() => {
              switch (op) {
                case 11n:
                {
                  return sym("add");
                }
                case 12n:
                {
                  return sym("sub");
                }
                case 31n:
                {
                  return sym("and");
                }
                case 32n:
                {
                  return sym("or");
                }
                default:
                {
                  return sym("xor");
                }
              }
            })();
            const n = xaBeX64AvxIntern([kop, al_vec_ref(env, d), head(ck)], tail(ck));
            return [vecSet(env, d, head(n)), tail(n), (defM | al_wrap((1n << (d & 63n)))), u1];
          }
        }
        case 34n:
        case 35n:
        case 183n:
        {
          const k = nth(2n, ins);
          if (((!numberp(k)) || (k < 0n) || (k > 63n))) {
            return null;
          } else {
            const u1 = xaBeX64AvxReadBit(d, defM, useM);
            const sop = (() => {
              switch (op) {
                case 34n:
                {
                  return sym("shl");
                }
                case 35n:
                {
                  return sym("shr");
                }
                default:
                {
                  return sym("ror");
                }
              }
            })();
            if ((k === 0n)) {
              return [env, st, (defM | al_wrap((1n << (d & 63n)))), u1];
            } else {
              const n = xaBeX64AvxIntern([sop, al_vec_ref(env, d), k], st);
              return [vecSet(env, d, head(n)), tail(n), (defM | al_wrap((1n << (d & 63n)))), u1];
            }
          }
        }
        case 61n:
        case 62n:
        {
          const u1 = xaBeX64AvxReadBit(d, defM, useM);
          const n = xaBeX64AvxIntern([((op === 61n) ? sym("neg") : sym("not")), al_vec_ref(env, d)], st);
          return [vecSet(env, d, head(n)), tail(n), (defM | al_wrap((1n << (d & 63n)))), u1];
        }
        case 23n:
        case 24n:
        case 25n:
        case 26n:
        case 27n:
        case 37n:
        {
          const s = nth(2n, ins);
          if (((s === 4n) || (s === 5n) || (s === cnt))) {
            return null;
          } else if (((op === 27n) && (d === s))) {
            const n = xaBeX64AvxIntern([sym("const"), 0n], st);
            return [vecSet(env, d, head(n)), tail(n), (defM | al_wrap((1n << (d & 63n)))), useM];
          } else {
            const u1 = xaBeX64AvxReadBit(s, defM, xaBeX64AvxReadBit(d, defM, useM));
            const bop = (() => {
              switch (op) {
                case 23n:
                {
                  return sym("add");
                }
                case 24n:
                {
                  return sym("sub");
                }
                case 25n:
                {
                  return sym("or");
                }
                case 26n:
                {
                  return sym("and");
                }
                case 27n:
                {
                  return sym("xor");
                }
                default:
                {
                  return sym("mul");
                }
              }
            })();
            const n = xaBeX64AvxIntern([bop, al_vec_ref(env, d), al_vec_ref(env, s)], st);
            return [vecSet(env, d, head(n)), tail(n), (defM | al_wrap((1n << (d & 63n)))), u1];
          }
        }
        case 14n:
        {
          const b = nth(2n, ins);
          const dp = nth(3n, ins);
          if (((b === 4n) || (b === 5n) || (b === cnt) || (!numberp(dp)) || f64p(dp))) {
            return null;
          } else {
            const u1 = xaBeX64AvxReadBit(b, defM, useM);
            if ((dp === 0n)) {
              return [vecSet(env, d, al_vec_ref(env, b)), st, (defM | al_wrap((1n << (d & 63n)))), u1];
            } else {
              const ck = xaBeX64AvxIntern([sym("const"), dp], st);
              const n = xaBeX64AvxIntern([sym("add"), al_vec_ref(env, b), head(ck)], tail(ck));
              return [vecSet(env, d, head(n)), tail(n), (defM | al_wrap((1n << (d & 63n)))), u1];
            }
          }
        }
        case 77n:
        {
          const s = nth(2n, ins);
          const k = nth(3n, ins);
          if (((s === 4n) || (s === 5n) || (s === cnt) || (!numberp(k)) || f64p(k))) {
            return null;
          } else {
            const u1 = xaBeX64AvxReadBit(s, defM, useM);
            const ck = xaBeX64AvxIntern([sym("const"), k], st);
            const n = xaBeX64AvxIntern([sym("mul"), al_vec_ref(env, s), head(ck)], tail(ck));
            return [vecSet(env, d, head(n)), tail(n), (defM | al_wrap((1n << (d & 63n)))), u1];
          }
        }
        case 148n:
        {
          const b = nth(2n, ins);
          const ix = nth(3n, ins);
          const sc = nth(4n, ins);
          const dp = nth(5n, ins);
          if (((b === 4n) ||
            (b === 5n) ||
            (b === cnt) ||
            (ix === 4n) ||
            (ix === 5n) ||
            (ix === cnt) ||
            (!numberp(sc)) ||
            (sc < 0n) ||
            (sc > 3n) ||
            (!numberp(dp)) ||
            f64p(dp))) {
            return null;
          } else {
            const u1 = xaBeX64AvxReadBit(ix, defM, xaBeX64AvxReadBit(b, defM, useM));
            const i1 = (
              (sc === 0n)
                ? cons(al_vec_ref(env, ix), st)
                : xaBeX64AvxIntern([sym("shl"), al_vec_ref(env, ix), sc], st)
            );
            const s1 = xaBeX64AvxIntern([sym("add"), al_vec_ref(env, b), head(i1)], tail(i1));
            const s2 = (
              (dp === 0n)
                ? s1
                : (() => {
                  const ck = xaBeX64AvxIntern([sym("const"), dp], tail(s1));
                  return xaBeX64AvxIntern([sym("add"), head(s1), head(ck)], tail(ck));
                })()
            );
            return [vecSet(env, d, head(s2)), tail(s2), (defM | al_wrap((1n << (d & 63n)))), u1];
          }
        }
        default:
        {
          return null;
        }
      }
    }
  }
}

/** Execute all body instructions symbolically; cap node count at 240; return `(list env nodes-vec def-m use-m)` or nil. */
// local
function xaBeX64AvxSymLoop(xs: unknown, env: unknown, st: unknown, defM: unknown, useM: unknown, cnt: unknown, limR: unknown): unknown {
  if ((xs === null)) {
    return [env, xaAirListToVec(reverse(head(st))), defM, useM];
  } else if ((head(tail(st)) > 240n)) {
    return null;
  } else {
    const r = xaBeX64AvxSymStep(head(xs), env, st, defM, useM, cnt, limR);
    if ((r === null)) {
      return null;
    } else {
      return xaBeX64AvxSymLoop(tail(xs), nth(0n, r), nth(1n, r), nth(2n, r), nth(3n, r), cnt, limR);
    }
  }
}

/** Compute 16-bit initial-register dependency bitmask bottom-up for every DAG node `0..n-1`. */
// local
function xaBeX64AvxRegMasks(nodes: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const sp = al_vec_ref(nodes, i);
    const op = head(sp);
    const m = (() => {
      switch (op) {
        case sym("init"):
        {
          return al_wrap((1n << (nth(1n, sp) & 63n)));
        }
        case sym("const"):
        {
          return 0n;
        }
        case sym("neg"):
        case sym("not"):
        case sym("shl"):
        case sym("shr"):
        case sym("ror"):
        {
          return nth(al_wrap((al_wrap((i - 1n)) - nth(1n, sp))), acc);
        }
        default:
        {
          return (nth(al_wrap((al_wrap((i - 1n)) - nth(1n, sp))), acc) | nth(al_wrap((al_wrap((i - 1n)) - nth(2n, sp))), acc));
        }
      }
    })();
    return xaBeX64AvxRegMasks(nodes, al_wrap((i + 1n)), n, cons(m, acc));
  }
}

/** Combine two affine expressions `a` and `b` (`sign = 1` for add, `-1` for sub) if i32-safe and <= 12 terms. */
export function xaBeX64AvxAffComb(a: unknown, b: unknown, sign: bigint): unknown {
  if (((a === null) || (b === null))) {
    return null;
  } else {
    const ba = nth(0n, a);
    const bb = nth(0n, b);
    if ((((sign < 0n) && (!(bb === null))) || ((!(ba === null)) && (!(bb === null))))) {
      return null;
    } else {
      const pa = nth(1n, a);
      const na = nth(2n, a);
      const ia = nth(3n, a);
      const pb = ((sign > 0n) ? nth(1n, b) : nth(2n, b));
      const nb = ((sign > 0n) ? nth(2n, b) : nth(1n, b));
      const ib = ((sign > 0n) ? nth(3n, b) : (0n - nth(3n, b)));
      const isum = (ia + ib);
      const p = xaAppendFast(pa, pb);
      const ng = xaAppendFast(na, nb);
      if ((al_truthy(xaBeX64I32Fits(isum)) && (al_wrap((xaListLen(p) + xaListLen(ng))) <= 12n))) {
        return [((ba === null) ? bb : ba), p, ng, isum];
      } else {
        return null;
      }
    }
  }
}

/** Compute bottom-up affine expression table `(list base pos neg imm)` (or nil) for every DAG node `0..n-1`. */
// local
function xaBeX64AvxAffTbl(nodes: unknown, i: unknown, n: unknown, invM: unknown, tbl: unknown): unknown {
  if ((i >= n)) {
    return tbl;
  } else {
    const sp = al_vec_ref(nodes, i);
    const op = head(sp);
    const v = (() => {
      switch (op) {
        case sym("init"):
        {
          const r = nth(1n, sp);
          if ((!((invM & al_wrap((1n << (r & 63n)))) === 0n))) {
            return [null, [r], null, 0n];
          } else {
            return [r, null, null, 0n];
          }
        }
        case sym("const"):
        {
          if (al_truthy(xaBeX64I32Fits(nth(1n, sp)))) {
            return [null, null, null, nth(1n, sp)];
          } else {
            return null;
          }
        }
        case sym("add"):
        {
          return xaBeX64AvxAffComb(al_vec_ref(tbl, nth(1n, sp)), al_vec_ref(tbl, nth(2n, sp)), 1n);
        }
        case sym("sub"):
        {
          return xaBeX64AvxAffComb(al_vec_ref(tbl, nth(1n, sp)), al_vec_ref(tbl, nth(2n, sp)), -1n);
        }
        default:
        {
          return null;
        }
      }
    })();
    return xaBeX64AvxAffTbl(nodes, al_wrap((i + 1n)), n, invM, vecSet(tbl, i, v));
  }
}

/** Peel an associative-commutative reduction spine of `rop` rooted at `nid` down to `(init r)`; returns terms or nil. */
// local
function xaBeX64AvxPeelRed(nid: unknown, r: unknown, rop: unknown, nodes: unknown, rmasks: unknown, terms: unknown): unknown {
  const sp = al_vec_ref(nodes, nid);
  const rbit = al_wrap((1n << (r & 63n)));
  if ((al_eq(head(sp), sym("init")) && (nth(1n, sp) === r))) {
    return terms;
  } else if ((!(al_eq(head(sp), rop)))) {
    return null;
  } else {
    const a = nth(1n, sp);
    const b = nth(2n, sp);
    const ha = al_bool((!((al_vec_ref(rmasks, a) & rbit) === 0n)));
    const hb = al_bool((!((al_vec_ref(rmasks, b) & rbit) === 0n)));
    if ((al_truthy(ha) && (!al_truthy(hb)))) {
      return xaBeX64AvxPeelRed(a, r, rop, nodes, rmasks, cons(b, terms));
    } else if ((al_truthy(hb) && (!al_truthy(ha)))) {
      return xaBeX64AvxPeelRed(b, r, rop, nodes, rmasks, cons(a, terms));
    } else {
      return null;
    }
  }
}

/** Verify no bit in `bad-m` appears in any DAG node id of `nids`. */
// local
function xaBeX64AvxNoBitsP(nids: unknown, rmasks: unknown, badM: unknown): unknown {
  if ((nids === null)) {
    return true;
  } else if ((!((al_vec_ref(rmasks, head(nids)) & badM) === 0n))) {
    return null;
  } else {
    return xaBeX64AvxNoBitsP(tail(nids), rmasks, badM);
  }
}

/** Partition `state-m` into affine IVs `((r . delta-aff) ...)` and associative reductions `((r rop terms) ...)`. */
// local
function xaBeX64AvxClassifyLoop(r: unknown, stateM: unknown, env: unknown, nodes: unknown, rmasks: unknown, affs: unknown, ivs: unknown, accs: unknown, accM: unknown, uWant: unknown): unknown {
  if ((r >= 16n)) {
    if (((ivs === null) || (accs === null) || (uWant < 1n))) {
      return null;
    } else {
      return [reverse(ivs), reverse(accs), accM, uWant];
    }
  } else if (((stateM & al_wrap((1n << (r & 63n)))) === 0n)) {
    return xaBeX64AvxClassifyLoop(al_wrap((r + 1n)), stateM, env, nodes, rmasks, affs, ivs, accs, accM, uWant);
  } else {
    const nid = al_vec_ref(env, r);
    const af = al_vec_ref(affs, nid);
    if (((!(af === null)) &&
      al_equal(nth(0n, af), r) &&
      (pairp(nth(1n, af)) || pairp(nth(2n, af)) || (!(nth(3n, af) === 0n))))) {
      return xaBeX64AvxClassifyLoop(al_wrap((r + 1n)), stateM, env, nodes, rmasks, affs, cons(cons(r, [null, nth(1n, af), nth(2n, af), nth(3n, af)]), ivs), accs, accM, uWant);
    } else {
      const rop = head(al_vec_ref(nodes, nid));
      if ((!(al_eq(rop, sym("xor")) ||
        al_eq(rop, sym("add")) ||
        al_eq(rop, sym("or")) ||
        al_eq(rop, sym("and"))))) {
        return null;
      } else {
        const ts = xaBeX64AvxPeelRed(nid, r, rop, nodes, rmasks, null);
        const nt = ((ts === null) ? 0n : xaListLen(ts));
        if (((!((nt === 1n) || (nt === 2n) || (nt === 4n))) || ((uWant > 0n) && (!(nt === uWant))))) {
          return null;
        } else {
          return xaBeX64AvxClassifyLoop(al_wrap((r + 1n)), stateM, env, nodes, rmasks, affs, ivs, cons([r, rop, ts], accs), (accM | al_wrap((1n << (r & 63n)))), nt);
        }
      }
    }
  }
}

/** Verify no reduction register in `acc-m` appears inside any reduction term across `accs`. */
// local
function xaBeX64AvxAccsCleanP(accs: unknown, rmasks: unknown, accM: unknown): unknown {
  if ((accs === null)) {
    return true;
  } else if ((!(al_truthy(xaBeX64AvxNoBitsP(nth(2n, head(accs)), rmasks, accM))))) {
    return null;
  } else {
    return xaBeX64AvxAccsCleanP(tail(accs), rmasks, accM);
  }
}

/** Look up affine delta of IV register `r` in alist `ivs`, or nil. */
// local
function xaBeX64AvxIvDelta(r: unknown, ivs: unknown): unknown {
  if ((ivs === null)) {
    return null;
  } else if ((head(head(ivs)) === r)) {
    return tail(head(ivs));
  } else {
    return xaBeX64AvxIvDelta(r, tail(ivs));
  }
}

/** Build a 4-lane `(iv-vec r o0 o1 o2 o3)` tuple from `u` (`1`, `2`, or `4`) affine nodes of IV `r`, or nil. */
// local
function xaBeX64AvxMakeIvKey(ts: unknown, u: unknown, affs: unknown, ivs: unknown): unknown {
  const a0 = al_vec_ref(affs, nth(0n, ts));
  const r = ((a0 === null) ? null : nth(0n, a0));
  const d = ((r === null) ? null : xaBeX64AvxIvDelta(r, ivs));
  if ((d === null)) {
    return null;
  } else {
    const o0 = [null, nth(1n, a0), nth(2n, a0), nth(3n, a0)];
    if ((u === 1n)) {
      const o1 = xaBeX64AvxAffComb(o0, d, 1n);
      const o2 = xaBeX64AvxAffComb(o1, d, 1n);
      const o3 = xaBeX64AvxAffComb(o2, d, 1n);
      if (((o1 === null) || (o2 === null) || (o3 === null))) {
        return null;
      } else {
        return [r, o0, o1, o2, o3];
      }
    } else if ((u === 2n)) {
      const a1 = al_vec_ref(affs, nth(1n, ts));
      if (((a1 === null) || (!(al_equal(nth(0n, a1), r))))) {
        return null;
      } else {
        const o1 = [null, nth(1n, a1), nth(2n, a1), nth(3n, a1)];
        const o2 = xaBeX64AvxAffComb(o0, d, 1n);
        const o3 = xaBeX64AvxAffComb(o1, d, 1n);
        if (((o2 === null) || (o3 === null))) {
          return null;
        } else {
          return [r, o0, o1, o2, o3];
        }
      }
    } else {
      const a1 = al_vec_ref(affs, nth(1n, ts));
      const a2 = al_vec_ref(affs, nth(2n, ts));
      const a3 = al_vec_ref(affs, nth(3n, ts));
      if (((a1 === null) ||
        (a2 === null) ||
        (a3 === null) ||
        (!(al_equal(nth(0n, a1), r))) ||
        (!(al_equal(nth(0n, a2), r))) ||
        (!(al_equal(nth(0n, a3), r))))) {
        return null;
      } else {
        return [
          r,
          o0,
          [null, nth(1n, a1), nth(2n, a1), nth(3n, a1)],
          [null, nth(1n, a2), nth(2n, a2), nth(3n, a2)],
          [null, nth(1n, a3), nth(2n, a3), nth(3n, a3)]
        ];
      }
    }
  }
}

/** True when all `u` nodes in `ts` share the same DAG op (and same shift/rot immediate for shifts). */
// local
function xaBeX64AvxSameOpP(ts: unknown, op: unknown, imm: unknown, nodes: unknown): unknown {
  if ((ts === null)) {
    return true;
  } else {
    const sp = al_vec_ref(nodes, head(ts));
    if ((al_eq(head(sp), op) && ((imm === null) || al_equal(nth(2n, sp), imm)))) {
      return xaBeX64AvxSameOpP(tail(ts), op, imm, nodes);
    } else {
      return null;
    }
  }
}

/**
 * Extract aligned `(lhs-tuple . rhs-tuple)` child operand tuples from binary nodes `ts`, swapping commutative pairs
 * to match lane 0's operand op tags.
 */
// local
function xaBeX64AvxBinChildren(ts: unknown, commP: unknown, nodes: unknown): unknown {
  const sp0 = al_vec_ref(nodes, head(ts));
  const a0 = nth(1n, sp0);
  const b0 = nth(2n, sp0);
  const opA0 = head(al_vec_ref(nodes, a0));
  const opB0 = head(al_vec_ref(nodes, b0));
  return xaBeX64AvxBinChLoop(tail(ts), commP, opA0, opB0, nodes, [a0], [b0]);
}

/** Align child operands across `ts`, swapping commutative pairs whose operand op tags match `(op-b0, op-a0)`. */
// local
function xaBeX64AvxBinChLoop(ts: unknown, commP: unknown, opA0: unknown, opB0: unknown, nodes: unknown, as: unknown, bs: unknown): unknown {
  if ((ts === null)) {
    return cons(reverse(as), reverse(bs));
  } else {
    const sp = al_vec_ref(nodes, head(ts));
    const a = nth(1n, sp);
    const b = nth(2n, sp);
    const swap = (
      al_truthy(commP)
        ? (
          al_bool((!(al_eq(head(al_vec_ref(nodes, a)), opA0)))) &&
          (al_eq(head(al_vec_ref(nodes, b)), opA0) && al_eq(head(al_vec_ref(nodes, a)), opB0))
        )
        : null
    );
    return xaBeX64AvxBinChLoop(tail(ts), commP, opA0, opB0, nodes, cons((al_truthy(swap) ? b : a), as), cons((al_truthy(swap) ? a : b), bs));
  }
}

/** True when every node id in `ts` equals `id0`. */
// local
function xaBeX64AvxAllEqP(ts: unknown, id0: unknown): unknown {
  if ((ts === null)) {
    return true;
  } else if ((head(ts) === id0)) {
    return xaBeX64AvxAllEqP(tail(ts), id0);
  } else {
    return null;
  }
}

/** Deduplicate `key` in `key-m` / `items-rev`: returns `(idx . (new-m . new-rev))`. */
// local
function xaBeX64AvxDedupItem(key: unknown, keyM: unknown, itemsRev: unknown): unknown {
  const hit = (keyM.get(key) ?? null);
  if ((!(hit === null))) {
    return cons(hit, cons(keyM, itemsRev));
  } else {
    const idx = al_len(keyM);
    return cons(idx, cons(mapPut(keyM, key, idx), cons(key, itemsRev)));
  }
}

/**
 * Iterative tail-recursive worklist unifier turning `u`-lane tuples into a shared 4-lane template DAG.
 * Stack items are either `(cons 'visit ts)` or `(cons 'build (list ts kind op imm c1 c2))`.
 */
// local
function xaBeX64AvxUnifyWl(stk: unknown, memo: unknown, tdagRev: unknown, ivM: unknown, ivRev: unknown, icM: unknown, icRev: unknown, u: unknown, nodes: unknown, rmasks: unknown, affs: unknown, ivs: unknown, stateM: unknown): unknown {
  if ((xaListLen(tdagRev) > 96n)) {
    return null;
  } else if ((stk === null)) {
    return [xaAirListToVec(reverse(tdagRev)), reverse(ivRev), reverse(icRev), memo];
  } else {
    const top = head(stk);
    const rest = tail(stk);
    if (al_eq(head(top), sym("build"))) {
      const b = tail(top);
      const ts = nth(0n, b);
      const kind = nth(1n, b);
      const op = nth(2n, b);
      const imm = nth(3n, b);
      const tid = xaListLen(tdagRev);
      const tnode = (al_eq(kind, sym("un")) ? [sym("un"), op, (memo.get(nth(4n, b)) ?? null)] : (al_eq(kind, sym("sh")) ? [sym("sh"), op, (memo.get(nth(4n, b)) ?? null), imm] : (() => {
        const la = (memo.get(nth(4n, b)) ?? null);
        const lb = (memo.get(nth(5n, b)) ?? null);
        return [sym("bin"), op, la, lb];
      })()));
      if (memo.has(ts)) {
        return xaBeX64AvxUnifyWl(rest, memo, tdagRev, ivM, ivRev, icM, icRev, u, nodes, rmasks, affs, ivs, stateM);
      } else {
        return xaBeX64AvxUnifyWl(rest, mapPut(memo, ts, tid), cons(tnode, tdagRev), ivM, ivRev, icM, icRev, u, nodes, rmasks, affs, ivs, stateM);
      }
    } else {
      const ts = tail(top);
      if (memo.has(ts)) {
        return xaBeX64AvxUnifyWl(rest, memo, tdagRev, ivM, ivRev, icM, icRev, u, nodes, rmasks, affs, ivs, stateM);
      } else {
        const id0 = head(ts);
        const sp0 = al_vec_ref(nodes, id0);
        const op0 = head(sp0);
        const tid = xaListLen(tdagRev);
        const invLeaf = (
          al_truthy(xaBeX64AvxAllEqP(tail(ts), id0))
            ? (
              al_bool(((al_vec_ref(rmasks, id0) & stateM) === 0n)) &&
              (al_eq(op0, sym("init")) || al_eq(op0, sym("const")))
            )
            : null
        );
        const ik = (al_truthy(invLeaf) ? null : xaBeX64AvxMakeIvKey(ts, u, affs, ivs));
        if (al_truthy(invLeaf)) {
          const ckey = (al_eq(op0, sym("init")) ? cons(sym("reg"), nth(1n, sp0)) : cons(sym("imm"), nth(1n, sp0)));
          const dd = xaBeX64AvxDedupItem(ckey, icM, icRev);
          const tnode = [sym("inv"), head(dd)];
          return xaBeX64AvxUnifyWl(rest, mapPut(memo, ts, tid), cons(tnode, tdagRev), ivM, ivRev, head(tail(dd)), tail(tail(dd)), u, nodes, rmasks, affs, ivs, stateM);
        } else if ((!(ik === null))) {
          const dd = xaBeX64AvxDedupItem(ik, ivM, ivRev);
          const tnode = [sym("iv"), head(dd)];
          return xaBeX64AvxUnifyWl(rest, mapPut(memo, ts, tid), cons(tnode, tdagRev), head(tail(dd)), tail(tail(dd)), icM, icRev, u, nodes, rmasks, affs, ivs, stateM);
        } else if (((al_eq(op0, sym("neg")) || al_eq(op0, sym("not"))) &&
          al_truthy(xaBeX64AvxSameOpP(tail(ts), op0, null, nodes)))) {
          const c1 = xaBeX64AvxNthChild(ts, 1n, nodes, null);
          return xaBeX64AvxUnifyWl(cons(cons(sym("visit"), c1), cons(cons(sym("build"), [ts, sym("un"), op0, null, c1, null]), rest)), memo, tdagRev, ivM, ivRev, icM, icRev, u, nodes, rmasks, affs, ivs, stateM);
        } else if (((al_eq(op0, sym("shl")) || al_eq(op0, sym("shr")) || al_eq(op0, sym("ror"))) &&
          al_truthy(xaBeX64AvxSameOpP(tail(ts), op0, nth(2n, sp0), nodes)))) {
          const c1 = xaBeX64AvxNthChild(ts, 1n, nodes, null);
          return xaBeX64AvxUnifyWl(cons(
            cons(sym("visit"), c1),
            cons(cons(sym("build"), [ts, sym("sh"), op0, nth(2n, sp0), c1, null]), rest)
          ), memo, tdagRev, ivM, ivRev, icM, icRev, u, nodes, rmasks, affs, ivs, stateM);
        } else if (((al_eq(op0, sym("add")) ||
            al_eq(op0, sym("sub")) ||
            al_eq(op0, sym("xor")) ||
            al_eq(op0, sym("or")) ||
            al_eq(op0, sym("and")) ||
            al_eq(op0, sym("mul"))) &&
          al_truthy(xaBeX64AvxSameOpP(tail(ts), op0, null, nodes)))) {
          const comm = al_bool((!(al_eq(op0, sym("sub")))));
          const ch = xaBeX64AvxBinChildren(ts, comm, nodes);
          return xaBeX64AvxUnifyWl(cons(
            cons(sym("visit"), head(ch)),
            cons(
              cons(sym("visit"), tail(ch)),
              cons(cons(sym("build"), [ts, sym("bin"), op0, null, head(ch), tail(ch)]), rest)
            )
          ), memo, tdagRev, ivM, ivRev, icM, icRev, u, nodes, rmasks, affs, ivs, stateM);
        } else {
          return null;
        }
      }
    }
  }
}

/** Extract operand `idx` from every DAG node in `ts`. */
// local
function xaBeX64AvxNthChild(ts: unknown, idx: unknown, nodes: unknown, acc: unknown): unknown {
  if ((ts === null)) {
    return reverse(acc);
  } else {
    return xaBeX64AvxNthChild(tail(ts), idx, nodes, cons(nth(idx, al_vec_ref(nodes, head(ts))), acc));
  }
}

/** True when every IV register in `ivs` appears as the base of at least one `iv-vec` in `iv-vecs`. */
// local
function xaBeX64AvxAllIvsUsedP(ivs: unknown, ivVecs: unknown): unknown {
  if ((ivs === null)) {
    return true;
  } else if (al_truthy(xaBeX64AvxIvInVecsP(head(head(ivs)), ivVecs))) {
    return xaBeX64AvxAllIvsUsedP(tail(ivs), ivVecs);
  } else {
    return null;
  }
}

/** True when GPR `r` appears as the base of any entry in `iv-vecs`. */
// local
function xaBeX64AvxIvInVecsP(r: unknown, ivVecs: unknown): unknown {
  if ((ivVecs === null)) {
    return null;
  } else if ((nth(0n, head(ivVecs)) === r)) {
    return true;
  } else {
    return xaBeX64AvxIvInVecsP(r, tail(ivVecs));
  }
}

/** Collect initial worklist `(visit ts)` for all reduction accumulators. */
// local
function xaBeX64AvxInitWl(accs: unknown, acc: unknown): unknown {
  if ((accs === null)) {
    return reverse(acc);
  } else {
    return xaBeX64AvxInitWl(tail(accs), cons(cons(sym("visit"), nth(2n, head(accs))), acc));
  }
}

/** Map each accumulator `(r rop ts)` to `(list r rop (get memo ts))`. */
// local
function xaBeX64AvxAccRoots(accs: unknown, memo: unknown, acc: unknown): unknown {
  if ((accs === null)) {
    return reverse(acc);
  } else {
    const a = head(accs);
    return xaBeX64AvxAccRoots(tail(accs), memo, cons([nth(0n, a), nth(1n, a), (memo.get(nth(2n, a)) ?? null)], acc));
  }
}

/** Allocate a `vec` of length `n` filled with `v` (Stage-0 safe). */
// local
function xaBeX64AvxMkvec(n: bigint, v: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return xaAirListToVec(acc);
  } else {
    return xaBeX64AvxMkvec(al_wrap((n - 1n)), v, cons(v, acc));
  }
}

/**
 * Analyze candidate counted loop `(latch, exit-live)` into a SIMD vectorization plan, or nil if ineligible.
 * Returns `(list tdag iv-vecs inv-consts acc-roots ivs u def-m use-m)`.
 */
export function xaBeX64AvxAnalyze(latch: unknown, exitLive: unknown): unknown {
  const kind = nth(0n, latch);
  const cnt = nth(1n, latch);
  const limR = (al_eq(kind, sym("jl-r")) ? nth(3n, latch) : null);
  const copyR = nth(5n, latch);
  const body = nth(4n, latch);
  const init = xaBeX64AvxInitSym(0n, null, null, new Map());
  const sym_2 = xaBeX64AvxSymLoop(body, nth(0n, init), nth(1n, init), 0n, 0n, cnt, limR);
  if ((sym_2 === null)) {
    return null;
  } else {
    const env = nth(0n, sym_2);
    const nodes = nth(1n, sym_2);
    const defM = nth(2n, sym_2);
    const useM = nth(3n, sym_2);
    const cBit = ((copyR >= 0n) ? al_wrap((1n << (copyR & 63n))) : 0n);
    const cBad = (al_bool((copyR >= 0n)) && al_bool((!((useM & cBit) === 0n))));
    const lmR = (al_eq(kind, sym("jl-m")) ? tail(nth(3n, latch)) : -1n);
    const lmBad = (
      al_bool((lmR >= 0n)) &&
      al_bool((!((((defM | useM) | (exitLive & 65535n)) & al_wrap((1n << (lmR & 63n)))) === 0n)))
    );
    const effExit = ((exitLive & 65535n) & (65535n ^ cBit));
    const stateM = (defM & (useM | effExit));
    const invM = (useM & (65535n ^ defM));
    const nn = al_len(nodes);
    if ((al_truthy(cBad) || al_truthy(lmBad) || (stateM === 0n) || (nn < 17n))) {
      return null;
    } else {
      const rmasks = xaBeX64AvxRegMasks(nodes, 0n, nn, null);
      const affs = xaBeX64AvxAffTbl(nodes, 0n, nn, invM, xaBeX64AvxMkvec(nn, null, null));
      const cls = xaBeX64AvxClassifyLoop(0n, stateM, env, nodes, rmasks, affs, null, null, 0n, 0n);
      if (((cls === null) || (!(al_truthy(xaBeX64AvxAccsCleanP(nth(1n, cls), rmasks, nth(2n, cls))))))) {
        return null;
      } else {
        const ivs = nth(0n, cls);
        const accs = nth(1n, cls);
        const u = nth(3n, cls);
        const uni = xaBeX64AvxUnifyWl(xaBeX64AvxInitWl(accs, null), new Map(), null, new Map(), null, new Map(), null, u, nodes, rmasks, affs, ivs, stateM);
        if (((uni === null) || (!(al_truthy(xaBeX64AvxAllIvsUsedP(ivs, nth(1n, uni))))))) {
          return null;
        } else {
          const tdag = nth(0n, uni);
          const ivVecs = nth(1n, uni);
          const invConsts = nth(2n, uni);
          const accRoots = xaBeX64AvxAccRoots(accs, nth(3n, uni), null);
          if ((al_len(tdag) < 2n)) {
            return null;
          } else {
            return [tdag, ivVecs, invConsts, accRoots, ivs, u, defM, useM];
          }
        }
      }
    }
  }
}

/** Count how many branches or label references (`5/6/7/8/9/15/16/47`) in `ir` target label `lh`. */
export function xaBeX64LfCountRefs(ir: unknown, lh: unknown, n: bigint): bigint {
  if ((ir === null)) {
    return n;
  } else {
    const ins = head(ir);
    const op = head(ins);
    const hit = (((op === 5n) || (op === 6n) || (op === 15n) || (op === 16n)) ? al_equal(nth(2n, ins), lh) : (((op === 7n) || (op === 8n) || (op === 9n) || (op === 47n)) ? al_equal(nth(1n, ins), lh) : null));
    return xaBeX64LfCountRefs(tail(ir), lh, (al_truthy(hit) ? al_wrap((n + 1n)) : n));
  }
}

/** True when reversed prefix `acc` immediately before `(0 lh)` defines `idx-r = cnt >> 3` via `(1 idx-r cnt) (36 idx-r 3)`. */
// local
function xaBeX64LfPreIdxOkP(acc: unknown, cnt: unknown, idxR: unknown): unknown {
  if ((acc === null)) {
    return null;
  } else {
    const ins = head(acc);
    const op = head(ins);
    if (((op === 51n) ||
      (op === 191n) ||
      (op === 5n) ||
      (op === 6n) ||
      (op === 10n) ||
      (op === 22n) ||
      (op === 28n) ||
      (op === 263n) ||
      (((op === 1n) || (op === 4n)) && (!(nth(1n, ins) === idxR)) && (!(nth(1n, ins) === cnt))))) {
      return xaBeX64LfPreIdxOkP(tail(acc), cnt, idxR);
    } else if (((op === 36n) && (nth(1n, ins) === idxR) && (nth(2n, ins) === 3n) && pairp(tail(acc)))) {
      const p = head(tail(acc));
      return (al_bool((head(p) === 1n)) && (al_bool((nth(1n, p) === idxR)) && al_bool((nth(2n, p) === cnt))));
    } else {
      return null;
    }
  }
}

/** Return `(cons read-mask write-mask)` for pure 64-bit register ALU instructions (forbidding rsp/rbp writes), else nil. */
// local
function xaBeX64LfAluRw(ins: unknown): unknown {
  const op = head(ins);
  if ((op === 1n)) {
    const d = nth(1n, ins);
    const s = nth(2n, ins);
    if (((d === 4n) || (d === 5n) || (s === 4n) || (s === 5n))) {
      return null;
    } else {
      return cons(al_wrap((1n << (s & 63n))), al_wrap((1n << (d & 63n))));
    }
  } else if ((op === 4n)) {
    const d = nth(1n, ins);
    if (((d === 4n) || (d === 5n))) {
      return null;
    } else {
      return cons(0n, al_wrap((1n << (d & 63n))));
    }
  } else if (((op === 11n) || (op === 12n) || (op === 34n) || (op === 35n) || (op === 36n) || (op === 183n))) {
    const d = nth(1n, ins);
    if (((d === 4n) || (d === 5n))) {
      return null;
    } else {
      return cons(al_wrap((1n << (d & 63n))), al_wrap((1n << (d & 63n))));
    }
  } else if ((op === 14n)) {
    const d = nth(1n, ins);
    const s = nth(2n, ins);
    if (((d === 4n) || (d === 5n) || (s === 4n) || (s === 5n))) {
      return null;
    } else {
      return cons(al_wrap((1n << (s & 63n))), al_wrap((1n << (d & 63n))));
    }
  } else if (((op === 23n) || (op === 24n) || (op === 25n) || (op === 26n) || (op === 27n) || (op === 37n))) {
    const d = nth(1n, ins);
    const s = nth(2n, ins);
    if (((d === 4n) || (d === 5n) || (s === 4n) || (s === 5n))) {
      return null;
    } else {
      return cons((al_wrap((1n << (d & 63n))) | al_wrap((1n << (s & 63n)))), al_wrap((1n << (d & 63n))));
    }
  } else if ((op === 148n)) {
    const d = nth(1n, ins);
    const b = nth(2n, ins);
    const x = nth(3n, ins);
    if (((d === 4n) || (d === 5n) || (b === 4n) || (b === 5n) || (x === 4n) || (x === 5n))) {
      return null;
    } else {
      return cons((al_wrap((1n << (b & 63n))) | al_wrap((1n << (x & 63n)))), al_wrap((1n << (d & 63n))));
    }
  } else if ((op === 163n)) {
    const d = nth(1n, ins);
    const s = nth(2n, ins);
    if (((d === 4n) || (d === 5n) || (s === 4n) || (s === 5n))) {
      return null;
    } else {
      return cons(
        ((d === s) ? 0n : (al_wrap((1n << (d & 63n))) | al_wrap((1n << (s & 63n))))),
        al_wrap((1n << (d & 63n)))
      );
    }
  } else {
    return null;
  }
}

/** Compute `(list live-in-mask read-mask write-mask)` for a pure-ALU sequence `xs`, or nil if any op is non-ALU. */
// local
function xaBeX64LfSeqRw(xs: unknown, lin: unknown, rm: unknown, wm: unknown): unknown {
  if ((xs === null)) {
    return [lin, rm, wm];
  } else {
    const rw = xaBeX64LfAluRw(head(xs));
    if ((rw === null)) {
      return null;
    } else {
      const r = head(rw);
      const w = tail(rw);
      return xaBeX64LfSeqRw(tail(xs), (lin | (r & (wm ^ -1n))), (rm | r), (wm | w));
    }
  }
}

/** Sink flag-free `lea d, [cnt + k]` past non-`lea` pure-ALU ops that neither read/write `d` nor write `cnt`. */
// local
function xaBeX64LfSink1(ins: unknown, xs: unknown, cnt: unknown, moved: unknown, acc: unknown): unknown {
  const d = nth(1n, ins);
  const dm = al_wrap((1n << (d & 63n)));
  const dwm = (dm | al_wrap((1n << (cnt & 63n))));
  if ((xs === null)) {
    return cons(moved, reverse(cons(ins, acc)));
  } else {
    const nxt = head(xs);
    const rw = ((head(nxt) === 14n) ? null : xaBeX64LfAluRw(nxt));
    if (((!(rw === null)) && ((head(rw) & dm) === 0n) && ((tail(rw) & dwm) === 0n))) {
      return xaBeX64LfSink1(ins, tail(xs), cnt, true, cons(nxt, acc));
    } else {
      return cons(moved, xaRevPrepend(cons(ins, acc), xs));
    }
  }
}

/** Re-pair scheduler-hoisted `lea d, [cnt + 64/128/192/256]` or `add cnt, 32/256` with adjacent `sar`/`187`/latch ops. */
// local
function xaBeX64LfNormLeas(xs: unknown, cnt: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    const hoistP = al_or(
      (
        (op === 14n)
          ? (
            (nth(2n, ins) === cnt)
              ? (() => {
                const d = nth(1n, ins);
                const k = nth(3n, ins);
                return (
                  (al_bool((d === cnt)) && (al_bool((k === 256n)) || al_bool((k === 32n)))) ||
                  (
                    al_bool((!(d === cnt))) &&
                    (al_bool((k === 64n)) || (al_bool((k === 128n)) || al_bool((k === 192n))))
                  )
                );
              })()
              : null
          )
          : null
      ),
      () => (
        al_bool((op === 11n)) &&
        (
          al_bool((nth(1n, ins) === cnt)) &&
          (numberp(nth(2n, ins)) && (al_bool((nth(2n, ins) === 256n)) || al_bool((nth(2n, ins) === 32n))))
        )
      )
    );
    if (al_truthy(hoistP)) {
      const sr = xaBeX64LfSink1(ins, r1, cnt, null, null);
      if (al_truthy(head(sr))) {
        return xaBeX64LfNormLeas(tail(sr), cnt, acc);
      } else {
        return xaBeX64LfNormLeas(r1, cnt, cons(ins, acc));
      }
    } else {
      return xaBeX64LfNormLeas(r1, cnt, cons(ins, acc));
    }
  }
}

/** Match a 4-lane load-fold latch at the tail of `orig-rev`: `(step) [untag] (cmp cnt lim) (5/6 "l" lh)`. */
// local
function xaBeX64LfMatchLatch(origRev: unknown, acc: unknown): unknown {
  const jcc = head(origRev);
  const r0 = tail(origRev);
  if (((r0 === null) ||
    (!(((head(jcc) === 5n) || (head(jcc) === 6n)) && al_equal(nth(1n, jcc), "l"))))) {
    return null;
  } else {
    const cmp = head(r0);
    const cop = head(cmp);
    const r1Raw = tail(r0);
    const cm = (((cop === 22n) &&
      (!(nth(1n, cmp) === nth(2n, cmp))) &&
      (!(nth(1n, cmp) === 4n)) &&
      (!(nth(1n, cmp) === 5n)) &&
      (!(nth(2n, cmp) === 4n)) &&
      (!(nth(2n, cmp) === 5n))) ? [sym("jl-r"), nth(1n, cmp), nth(2n, cmp)] : (((cop === 10n) && (!(nth(1n, cmp) === 4n)) && (!(nth(1n, cmp) === 5n))) ? [sym("jl-i"), nth(1n, cmp), nth(2n, cmp)] : null));
    if (((cm === null) || (r1Raw === null))) {
      return null;
    } else {
      const kind = nth(0n, cm);
      const cnt = nth(1n, cm);
      const lim = nth(2n, cm);
      const r1 = reverse(xaBeX64LfNormLeas(reverse(r1Raw), cnt, null));
      const i0 = head(r1);
      const hasU = (
        (head(i0) === 36n)
          ? (
            (nth(2n, i0) === 3n)
              ? (
                pairp(tail(r1))
                  ? (() => {
                    const p = head(tail(r1));
                    return (
                      al_bool((head(p) === 1n)) &&
                      (
                        al_bool((nth(1n, p) === nth(1n, i0))) &&
                        (
                          al_bool((nth(2n, p) === cnt)) &&
                          (
                            al_bool((!(nth(1n, i0) === cnt))) &&
                            (al_bool((!(nth(1n, i0) === 4n))) && al_bool((!(nth(1n, i0) === 5n))))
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
      const idxR = (al_truthy(hasU) ? nth(1n, i0) : -1n);
      const r2 = (al_truthy(hasU) ? tail(tail(r1)) : r1);
      if (((r2 === null) || (al_truthy(hasU) && (!(al_truthy(xaBeX64LfPreIdxOkP(acc, cnt, idxR))))))) {
        return null;
      } else {
        const st = head(r2);
        const sop = head(st);
        const step = (((sop === 14n) && (nth(1n, st) === cnt) && (nth(2n, st) === cnt)) ? nth(3n, st) : (((sop === 11n) && (nth(1n, st) === cnt)) ? nth(2n, st) : 0n));
        if (((step === 256n) || ((!al_truthy(hasU)) && (step === 32n)))) {
          return [kind, cnt, lim, idxR, step, reverse(tail(r2))];
        } else {
          return null;
        }
      }
    }
  }
}

/** Match the header load of lane `j` (`0..3`) at the front of `xs`, returning `(list dst base disp ix rest)` or nil. */
// local
function xaBeX64LfLaneHdr(xs: unknown, j: bigint, step: bigint, cnt: unknown, idxR: unknown): unknown {
  if ((pairp(xs) && ((head(head(xs)) === 51n) || (head(head(xs)) === 191n)))) {
    return xaBeX64LfLaneHdr(tail(xs), j, step, cnt, idxR);
  } else if ((step === 32n)) {
    if ((xs === null)) {
      return null;
    } else {
      const i0 = head(xs);
      if (((head(i0) === 187n) && (nth(3n, i0) === cnt))) {
        return [nth(1n, i0), nth(2n, i0), al_wrap((xaBeX64AvxImm4(i0) - al_wrap((8n * j)))), -1n, tail(xs)];
      } else {
        return null;
      }
    }
  } else if (((j === 0n) && (idxR >= 0n))) {
    if ((xs === null)) {
      return null;
    } else {
      const i0 = head(xs);
      if (((head(i0) === 187n) && (nth(3n, i0) === idxR))) {
        return [nth(1n, i0), nth(2n, i0), xaBeX64AvxImm4(i0), idxR, tail(xs)];
      } else {
        return null;
      }
    }
  } else if (((xs === null) || (tail(xs) === null) || (tail(tail(xs)) === null))) {
    return null;
  } else {
    const i0 = head(xs);
    const i1 = head(tail(xs));
    const i2 = nth(2n, xs);
    const o0 = head(i0);
    const ix = ((j === 0n) ? (((o0 === 1n) && (nth(2n, i0) === cnt)) ? nth(1n, i0) : -1n) : (((o0 === 14n) && (nth(2n, i0) === cnt) && (nth(3n, i0) === al_wrap((64n * j)))) ? nth(1n, i0) : -1n));
    if (((ix >= 0n) &&
      (!(ix === 4n)) &&
      (!(ix === 5n)) &&
      (!(ix === cnt)) &&
      (head(i1) === 36n) &&
      (nth(1n, i1) === ix) &&
      (nth(2n, i1) === 3n) &&
      (head(i2) === 187n) &&
      (nth(3n, i2) === ix))) {
      return [nth(1n, i2), nth(2n, i2), xaBeX64AvxImm4(i2), ix, tail(tail(tail(xs)))];
    } else {
      return null;
    }
  }
}

/** Return explicit 5th-operand displacement of `(187 dst base idx [disp])` (0 when omitted). */
// local
function xaBeX64AvxImm4(ins: unknown): unknown {
  if (pairp(tail(tail(tail(tail(ins)))))) {
    return nth(4n, ins);
  } else {
    return 0n;
  }
}

/** Scan forward in `xs` collecting one lane's instructions until the next lane header `j+1` (or end when `j=3`). */
// local
function xaBeX64LfTakeLane(xs: unknown, j: bigint, step: bigint, cnt: unknown, idxR: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    if ((j === 3n)) {
      return cons(reverse(acc), null);
    } else {
      return null;
    }
  } else if (((j < 3n) && (!(xaBeX64LfLaneHdr(xs, al_wrap((j + 1n)), step, cnt, idxR) === null)))) {
    return cons(reverse(acc), xs);
  } else if ((xaBeX64LfAluRw(head(xs)) === null)) {
    return null;
  } else {
    return xaBeX64LfTakeLane(tail(xs), j, step, cnt, idxR, cons(head(xs), acc));
  }
}

/** Split a 4-lane contiguous u64 load loop body into `(list dst base disp idx-mask lane0)` when all 4 lanes match. */
// local
function xaBeX64LfSplitLanes(body: unknown, step: bigint, cnt: unknown, idxR: unknown): unknown {
  const h0 = xaBeX64LfLaneHdr(body, 0n, step, cnt, idxR);
  if ((h0 === null)) {
    return null;
  } else {
    const dst = nth(0n, h0);
    const base = nth(1n, h0);
    const disp = nth(2n, h0);
    const ix0 = nth(3n, h0);
    const t0 = xaBeX64LfTakeLane(nth(4n, h0), 0n, step, cnt, idxR, null);
    if (((t0 === null) ||
      (base === 4n) ||
      (base === 5n) ||
      (base === cnt) ||
      (dst === 4n) ||
      (dst === 5n) ||
      (dst === base) ||
      (dst === cnt) ||
      (!al_truthy(xaBeX64I32Fits(disp))))) {
      return null;
    } else {
      const l0 = head(t0);
      const h1 = xaBeX64LfLaneHdr(tail(t0), 1n, step, cnt, idxR);
      const t1 = ((h1 === null) ? null : xaBeX64LfTakeLane(nth(4n, h1), 1n, step, cnt, idxR, null));
      const h2 = ((t1 === null) ? null : xaBeX64LfLaneHdr(tail(t1), 2n, step, cnt, idxR));
      const t2 = ((h2 === null) ? null : xaBeX64LfTakeLane(nth(4n, h2), 2n, step, cnt, idxR, null));
      const h3 = ((t2 === null) ? null : xaBeX64LfLaneHdr(tail(t2), 3n, step, cnt, idxR));
      const t3 = ((h3 === null) ? null : xaBeX64LfTakeLane(nth(4n, h3), 3n, step, cnt, idxR, null));
      if (((t3 === null) ||
        (!(tail(t3) === null)) ||
        (!((nth(0n, h1) === dst) && (nth(1n, h1) === base) && (nth(2n, h1) === disp))) ||
        (!((nth(0n, h2) === dst) && (nth(1n, h2) === base) && (nth(2n, h2) === disp))) ||
        (!((nth(0n, h3) === dst) && (nth(1n, h3) === base) && (nth(2n, h3) === disp))) ||
        (!(al_equal(l0, head(t1)) && al_equal(l0, head(t2)) && al_equal(l0, head(t3)))))) {
        return null;
      } else {
        const ixm = (((ix0 >= 0n) ? al_wrap((1n << (ix0 & 63n))) : 0n) | (((nth(3n, h1) >= 0n) ? al_wrap((1n << (nth(3n, h1) & 63n))) : 0n) | (((nth(3n, h2) >= 0n) ? al_wrap((1n << (nth(3n, h2) & 63n))) : 0n) | ((nth(3n, h3) >= 0n) ? al_wrap((1n << (nth(3n, h3) & 63n))) : 0n))));
        return [dst, base, disp, ixm, l0];
      }
    }
  }
}

/** Intern invariant `(tag . val)` into `inv-m`/`inv-rev` and append `('inv idx)` to reversed `nodes`. */
// local
function xaBeX64LfInv(ck: unknown, nodes: unknown, nn: unknown, invM: unknown, invRev: unknown): unknown {
  const hit = (invM.get(ck) ?? null);
  if ((!(hit === null))) {
    return [tail(hit), nodes, nn, invM, invRev];
  } else {
    const idx = al_len(invM);
    return [
      nn,
      cons([sym("inv"), idx], nodes),
      al_wrap((nn + 1n)),
      mapPut(invM, ck, cons(idx, nn)),
      cons(ck, invRev)
    ];
  }
}

/** Resolve source register `r` in `prep` DAG: either already computed in `env` or strictly loop-invariant (`not in lane-wmask`). */
// local
function xaBeX64LfSrc(r: unknown, env: unknown, laneWmask: unknown, nodes: unknown, nn: unknown, invM: unknown, invRev: unknown): unknown {
  if (env.has(r)) {
    return [(env.get(r) ?? null), nodes, nn, invM, invRev];
  } else if (((!(r === 4n)) && (!(r === 5n)) && ((laneWmask & al_wrap((1n << (r & 63n)))) === 0n))) {
    return xaBeX64LfInv(cons(sym("reg"), r), nodes, nn, invM, invRev);
  } else {
    return null;
  }
}

/** Build the longest pure-ALU `prep` DAG prefix of `lane`, stopping at the first loop-carried `fold` instruction. */
// local
function xaBeX64LfBuildPrep(xs: unknown, laneWmask: unknown, env: unknown, nodes: unknown, nn: unknown, invM: unknown, invRev: unknown, pwm: unknown, hasMul: unknown): unknown {
  if ((xs === null)) {
    return [null, env, nodes, invRev, pwm, hasMul];
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if ((op === 1n)) {
      const sr = xaBeX64LfSrc(nth(2n, ins), env, laneWmask, nodes, nn, invM, invRev);
      if ((sr === null)) {
        return [xs, env, nodes, invRev, pwm, hasMul];
      } else {
        return xaBeX64LfBuildPrep(r1, laneWmask, mapPut(env, nth(1n, ins), nth(0n, sr)), nth(1n, sr), nth(2n, sr), nth(3n, sr), nth(4n, sr), (pwm | al_wrap((1n << (nth(1n, ins) & 63n)))), hasMul);
      }
    } else if ((op === 4n)) {
      const k = nth(2n, ins);
      if ((!(numberp(k) && (!f64p(k))))) {
        return [xs, env, nodes, invRev, pwm, hasMul];
      } else {
        const ir = xaBeX64LfInv(cons(sym("imm"), k), nodes, nn, invM, invRev);
        return xaBeX64LfBuildPrep(r1, laneWmask, mapPut(env, nth(1n, ins), nth(0n, ir)), nth(1n, ir), nth(2n, ir), nth(3n, ir), nth(4n, ir), (pwm | al_wrap((1n << (nth(1n, ins) & 63n)))), hasMul);
      }
    } else if (((op === 163n) && (nth(1n, ins) === nth(2n, ins)))) {
      const ir = xaBeX64LfInv(cons(sym("imm"), 0n), nodes, nn, invM, invRev);
      return xaBeX64LfBuildPrep(r1, laneWmask, mapPut(env, nth(1n, ins), nth(0n, ir)), nth(1n, ir), nth(2n, ir), nth(3n, ir), nth(4n, ir), (pwm | al_wrap((1n << (nth(1n, ins) & 63n)))), hasMul);
    } else if (((op === 11n) || (op === 12n) || (op === 14n))) {
      const d = nth(1n, ins);
      const s = ((op === 14n) ? nth(2n, ins) : d);
      const k = ((op === 14n) ? nth(3n, ins) : nth(2n, ins));
      const sr = ((numberp(k) && (!f64p(k))) ? xaBeX64LfSrc(s, env, laneWmask, nodes, nn, invM, invRev) : null);
      if ((sr === null)) {
        return [xs, env, nodes, invRev, pwm, hasMul];
      } else if ((k === 0n)) {
        return xaBeX64LfBuildPrep(r1, laneWmask, mapPut(env, d, nth(0n, sr)), nth(1n, sr), nth(2n, sr), nth(3n, sr), nth(4n, sr), (pwm | al_wrap((1n << (d & 63n)))), hasMul);
      } else {
        const ir = xaBeX64LfInv(cons(sym("imm"), k), nth(1n, sr), nth(2n, sr), nth(3n, sr), nth(4n, sr));
        const bop = ((op === 12n) ? sym("sub") : sym("add"));
        const nd = [sym("bin"), bop, nth(0n, sr), nth(0n, ir)];
        return xaBeX64LfBuildPrep(r1, laneWmask, mapPut(env, d, nth(2n, ir)), cons(nd, nth(1n, ir)), al_wrap((nth(2n, ir) + 1n)), nth(3n, ir), nth(4n, ir), (pwm | al_wrap((1n << (d & 63n)))), hasMul);
      }
    } else if (((op === 34n) || (op === 35n) || (op === 183n))) {
      const d = nth(1n, ins);
      const k = nth(2n, ins);
      const sr = (((k >= 1n) && (k <= 63n)) ? xaBeX64LfSrc(d, env, laneWmask, nodes, nn, invM, invRev) : null);
      if ((sr === null)) {
        return [xs, env, nodes, invRev, pwm, hasMul];
      } else {
        const nd = [
          sym("sh"),
          (() => {
            switch (op) {
              case 34n:
              {
                return sym("shl");
              }
              case 35n:
              {
                return sym("shr");
              }
              default:
              {
                return sym("ror");
              }
            }
          })(),
          nth(0n, sr),
          k
        ];
        return xaBeX64LfBuildPrep(r1, laneWmask, mapPut(env, d, nth(2n, sr)), cons(nd, nth(1n, sr)), al_wrap((nth(2n, sr) + 1n)), nth(3n, sr), nth(4n, sr), (pwm | al_wrap((1n << (d & 63n)))), hasMul);
      }
    } else if (((op === 23n) || (op === 24n) || (op === 25n) || (op === 26n) || (op === 27n) || (op === 37n))) {
      const d = nth(1n, ins);
      const s = nth(2n, ins);
      const sa = xaBeX64LfSrc(d, env, laneWmask, nodes, nn, invM, invRev);
      const sb = (
        (sa === null)
          ? null
          : xaBeX64LfSrc(s, env, laneWmask, nth(1n, sa), nth(2n, sa), nth(3n, sa), nth(4n, sa))
      );
      if ((sb === null)) {
        return [xs, env, nodes, invRev, pwm, hasMul];
      } else {
        const nd = [
          sym("bin"),
          (() => {
            switch (op) {
              case 23n:
              {
                return sym("add");
              }
              case 24n:
              {
                return sym("sub");
              }
              case 25n:
              {
                return sym("or");
              }
              case 26n:
              {
                return sym("and");
              }
              case 27n:
              {
                return sym("xor");
              }
              default:
              {
                return sym("mul");
              }
            }
          })(),
          nth(0n, sa),
          nth(0n, sb)
        ];
        return xaBeX64LfBuildPrep(r1, laneWmask, mapPut(env, d, nth(2n, sb)), cons(nd, nth(1n, sb)), al_wrap((nth(2n, sb) + 1n)), nth(3n, sb), nth(4n, sb), (pwm | al_wrap((1n << (d & 63n)))), (al_truthy(hasMul) ? hasMul : al_bool((op === 37n))));
      }
    } else {
      return [xs, env, nodes, invRev, pwm, hasMul];
    }
  }
}

/** Return the sole bit index (`0..15`) when 16-bit mask `m` is a power of two, else `-1`. */
// local
function xaBeX64LfSingleBit(m: bigint, i: bigint): bigint {
  if (((m <= 0n) || (!((m & al_wrap((m - 1n))) === 0n)))) {
    return -1n;
  } else if ((!((m & al_wrap((1n << (i & 63n)))) === 0n))) {
    return i;
  } else {
    return xaBeX64LfSingleBit(m, al_wrap((i + 1n)));
  }
}

/** Analyze a single-block counted loop for 4-lane AVX2 u64 load-prep + serial scalar fold; returns plan list or nil. */
export function xaBeX64LfAnalyze(origRev: unknown, acc: unknown, entryLive: unknown, exitLive: unknown, refCnt: bigint): unknown {
  if (((!(refCnt === 1n)) || (!((entryLive & 65536n) === 0n)) || (!((exitLive & 65536n) === 0n)))) {
    return null;
  } else {
    const lm = xaBeX64LfMatchLatch(origRev, acc);
    if ((lm === null)) {
      return null;
    } else {
      const kind = nth(0n, lm);
      const cnt = nth(1n, lm);
      const lim = nth(2n, lm);
      const idxR = nth(3n, lm);
      const step = nth(4n, lm);
      const sp = xaBeX64LfSplitLanes(nth(5n, lm), step, cnt, idxR);
      if ((sp === null)) {
        return null;
      } else {
        const dst = nth(0n, sp);
        const base = nth(1n, sp);
        const disp = nth(2n, sp);
        const ixm = nth(3n, sp);
        const lane0 = nth(4n, sp);
        const lrw = xaBeX64LfSeqRw(lane0, 0n, 0n, 0n);
        if ((lrw === null)) {
          return null;
        } else {
          const laneWm = (nth(2n, lrw) | (ixm | al_wrap((1n << (dst & 63n)))));
          const limM = (al_eq(kind, sym("jl-r")) ? al_wrap((1n << (lim & 63n))) : 0n);
          const fixM = (al_wrap((1n << (base & 63n))) | (al_wrap((1n << (cnt & 63n))) | limM));
          if ((!((laneWm & fixM) === 0n))) {
            return null;
          } else {
            const nonInvWm = (laneWm | (al_wrap((1n << (cnt & 63n))) | ((idxR >= 0n) ? al_wrap((1n << (idxR & 63n))) : 0n)));
            const pr = xaBeX64LfBuildPrep(lane0, nonInvWm, mapPut(new Map(), dst, 0n), [[sym("ld")]], 1n, new Map(), null, (ixm | al_wrap((1n << (dst & 63n)))), null);
            const fold = nth(0n, pr);
            const env = nth(1n, pr);
            const nodesRev = nth(2n, pr);
            const invRev = nth(3n, pr);
            const pwm = nth(4n, pr);
            const hasMul = nth(5n, pr);
            const frw = (((!al_truthy(hasMul)) || (fold === null)) ? null : xaBeX64LfSeqRw(fold, 0n, 0n, 0n));
            if ((frw === null)) {
              return null;
            } else {
              const flin = nth(0n, frw);
              const fwm = nth(2n, frw);
              const kOut = xaBeX64LfSingleBit((pwm & flin), 0n);
              const deadPm = (pwm & ((((kOut >= 0n) ? al_wrap((1n << (kOut & 63n))) : 0n) | ((idxR >= 0n) ? al_wrap((1n << (idxR & 63n))) : 0n)) ^ -1n));
              const invConsts = reverse(invRev);
              const invRm = xaBeX64AvxInvRegMask(invConsts, 0n);
              if (((kOut < 0n) ||
                (!env.has(kOut)) ||
                (!((deadPm & exitLive) === 0n)) ||
                (!((fwm & invRm) === 0n)))) {
                return null;
              } else {
                return [
                  kind,
                  cnt,
                  lim,
                  idxR,
                  step,
                  base,
                  disp,
                  xaAirListToVec(reverse(nodesRev)),
                  invConsts,
                  kOut,
                  (env.get(kOut) ?? null),
                  fold,
                  laneWm,
                  nth(1n, lrw),
                  invRm,
                  dst,
                  lane0
                ];
              }
            }
          }
        }
      }
    }
  }
}

/** Validate arity, register bounds, and imm8/lane bounds for 256-bit AVX2 integer & VEX.128 vmovq MIR opcodes 249..260. */
export function xaBeX64ChkAvx2IntOk(op: unknown, ins: unknown): unknown {
  return (
    al_truthy(xaProperListP(ins))
      ? (
        (xaListLen(ins) === (() => {
          switch (op) {
            case 256n:
            case 259n:
            case 260n:
            {
              return 3n;
            }
            case 257n:
            {
              return 5n;
            }
            default:
            {
              return 4n;
            }
          }
        })())
          ? (
            al_truthy(xaBeX64ChkRegP(nth(1n, ins)))
              ? (
                al_truthy(xaBeX64ChkRegP(nth(2n, ins)))
                  ? (() => {
                    switch (op) {
                      case 249n:
                      case 250n:
                      case 251n:
                      case 252n:
                      case 264n:
                      {
                        return xaBeX64ChkRegP(nth(3n, ins));
                      }
                      case 253n:
                      case 254n:
                      case 255n:
                      case 265n:
                      {
                        return (
                          numberp(nth(3n, ins)) &&
                          (
                            al_bool((!(f64p(nth(3n, ins))))) &&
                            (al_bool((nth(3n, ins) >= 0n)) && al_bool((nth(3n, ins) <= 255n)))
                          )
                        );
                      }
                      case 257n:
                      {
                        return (
                          al_truthy(xaBeX64ChkRegP(nth(3n, ins)))
                            ? (
                              numberp(nth(4n, ins)) &&
                              (
                                al_bool((!(f64p(nth(4n, ins))))) &&
                                (al_bool((nth(4n, ins) === 0n)) || al_bool((nth(4n, ins) === 1n)))
                              )
                            )
                            : null
                        );
                      }
                      case 258n:
                      {
                        return (
                          numberp(nth(3n, ins)) &&
                          (
                            al_bool((!(f64p(nth(3n, ins))))) &&
                            (al_bool((nth(3n, ins) === 0n)) || al_bool((nth(3n, ins) === 1n)))
                          )
                        );
                      }
                      default:
                      {
                        return true;
                      }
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
}

/** Peel up to 2 trailing `cnt`-copy / `cnt>>3` setup ops from reversed latch tail `r`; returns `(list idx-r copy-r rem)`. */
// local
function xaBeX64StPeelTail(r: unknown, cnt: unknown, idxR: unknown, copyR: unknown, n: bigint): unknown {
  if (((r === null) || (n <= 0n))) {
    return [idxR, copyR, r];
  } else {
    const i0 = head(r);
    const op0 = head(i0);
    if (((idxR < 0n) &&
      (op0 === 36n) &&
      (nth(2n, i0) === 3n) &&
      pairp(tail(r)) &&
      al_truthy((() => {
        const p = head(tail(r));
        const ir = nth(1n, i0);
        return (
          al_bool((head(p) === 1n)) &&
          (
            al_bool((nth(1n, p) === ir)) &&
            (
              al_bool((!(ir === cnt))) &&
              (
                al_bool((!(ir === 4n))) &&
                (
                  al_bool((!(ir === 5n))) &&
                  (
                    al_bool((!(ir === copyR))) &&
                    (al_bool((nth(2n, p) === cnt)) || (al_bool((copyR >= 0n)) && al_bool((nth(2n, p) === copyR))))
                  )
                )
              )
            )
          )
        );
      })()))) {
      return xaBeX64StPeelTail(tail(tail(r)), cnt, nth(1n, i0), copyR, al_wrap((n - 1n)));
    } else if (((copyR < 0n) &&
      (op0 === 1n) &&
      (nth(2n, i0) === cnt) &&
      al_truthy((() => {
        const cr = nth(1n, i0);
        return (
          al_bool((!(cr === cnt))) &&
          (al_bool((!(cr === 4n))) && (al_bool((!(cr === 5n))) && al_bool((!(cr === idxR)))))
        );
      })()))) {
      return xaBeX64StPeelTail(tail(r), cnt, idxR, nth(1n, i0), al_wrap((n - 1n)));
    } else {
      return [idxR, copyR, r];
    }
  }
}

/** Verify reversed preheader `acc` immediately before `(0 lh)` defines `idx-r = cnt >> 3` and/or `copy-r = cnt`. */
// local
function xaBeX64StPreOkP(acc: unknown, cnt: unknown, idxR: unknown, copyR: unknown, limR: unknown): unknown {
  if (((idxR < 0n) && (copyR < 0n))) {
    return true;
  } else if ((acc === null)) {
    return null;
  } else {
    const i0 = head(acc);
    const op0 = head(i0);
    if ((al_truthy((() => {
        switch (op0) {
          case 5n:
          case 6n:
          case 10n:
          case 22n:
          case 28n:
          case 263n:
          case 51n:
          case 191n:
          {
            return true;
          }
          default:
          {
            return null;
          }
        }
      })()) ||
      ((limR >= 0n) && (op0 === 2n) && (nth(1n, i0) === limR) && (nth(2n, i0) === 5n)))) {
      return xaBeX64StPreOkP(tail(acc), cnt, idxR, copyR, limR);
    } else if (((idxR >= 0n) &&
      (op0 === 36n) &&
      (nth(1n, i0) === idxR) &&
      (nth(2n, i0) === 3n) &&
      pairp(tail(acc)) &&
      al_truthy((() => {
        const p = head(tail(acc));
        return (
          al_bool((head(p) === 1n)) &&
          (
            al_bool((nth(1n, p) === idxR)) &&
            (al_bool((nth(2n, p) === cnt)) || (al_bool((copyR >= 0n)) && al_bool((nth(2n, p) === copyR))))
          )
        );
      })()))) {
      return xaBeX64StPreOkP(tail(tail(acc)), cnt, -1n, copyR, limR);
    } else if (((copyR >= 0n) && (op0 === 1n) && (nth(1n, i0) === copyR) && (nth(2n, i0) === cnt))) {
      return xaBeX64StPreOkP(tail(acc), cnt, idxR, -1n, limR);
    } else {
      return null;
    }
  }
}

/** Match a bottom-tested `jl-r`/`jl-m`/`jl-i` latch for Mode 5; returns `(list kind cnt lim idx-r copy-r body-fwd)` or nil. */
// local
function xaBeX64StMatchLatch(origRev: unknown, acc: unknown): unknown {
  const jcc = head(origRev);
  const r0 = tail(origRev);
  if (((r0 === null) ||
    (!(((head(jcc) === 5n) || (head(jcc) === 6n)) && al_equal(nth(1n, jcc), "l"))))) {
    return null;
  } else {
    const cmp = head(r0);
    const cop = head(cmp);
    const r1 = tail(r0);
    const cm = (((cop === 22n) &&
      (!(nth(1n, cmp) === nth(2n, cmp))) &&
      (!(nth(1n, cmp) === 4n)) &&
      (!(nth(1n, cmp) === 5n)) &&
      (!(nth(2n, cmp) === 4n)) &&
      (!(nth(2n, cmp) === 5n))) ? (() => {
      const cnt = nth(1n, cmp);
      const lr = nth(2n, cmp);
      if ((pairp(r1) &&
        (head(head(r1)) === 2n) &&
        (nth(1n, head(r1)) === lr) &&
        (nth(2n, head(r1)) === 5n) &&
        numberp(nth(3n, head(r1))) &&
        (nth(3n, head(r1)) < 0n) &&
        (!(nth(3n, head(r1)) === -8n)))) {
        return [sym("jl-m"), cnt, cons(nth(3n, head(r1)), lr), tail(r1)];
      } else {
        return [sym("jl-r"), cnt, lr, r1];
      }
    })() : (((cop === 10n) &&
      (!(nth(1n, cmp) === 4n)) &&
      (!(nth(1n, cmp) === 5n)) &&
      numberp(nth(2n, cmp)) &&
      al_truthy(xaBeX64I32Fits(nth(2n, cmp)))) ? [sym("jl-i"), nth(1n, cmp), nth(2n, cmp), r1] : null));
    if ((cm === null)) {
      return null;
    } else {
      const kind = nth(0n, cm);
      const cnt = nth(1n, cm);
      const lim = nth(2n, cm);
      const limR = (al_eq(kind, sym("jl-m")) ? tail(lim) : -1n);
      const pt = xaBeX64StPeelTail(nth(3n, cm), cnt, -1n, -1n, 2n);
      const idxR = nth(0n, pt);
      const copyR = nth(1n, pt);
      if ((((limR < 0n) || ((!(limR === idxR)) && (!(limR === copyR)))) &&
        al_truthy(xaBeX64StPreOkP(acc, cnt, idxR, copyR, limR)))) {
        return [kind, cnt, lim, idxR, copyR, reverse(nth(2n, pt))];
      } else {
        return null;
      }
    }
  }
}

/** Fail-closed check proving raw scratch slot `off` is unconditionally overwritten in `xs` before any read/branch/call. */
// local
function xaBeX64StSlotDeadP(xs: unknown, off: unknown, fuel: bigint): unknown {
  if (((xs === null) || (fuel <= 0n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((op === 0n) || (op === 51n) || (op === 191n))) {
      return xaBeX64StSlotDeadP(tail(xs), off, al_wrap((fuel - 1n)));
    } else if ((((op === 3n) || (op === 142n)) && (nth(1n, ins) === 5n) && (nth(2n, ins) === off))) {
      return true;
    } else if (((op === 2n) &&
      (nth(2n, ins) === 5n) &&
      ((nth(3n, ins) >= al_wrap((off + 8n))) || (al_wrap((nth(3n, ins) + 8n)) <= off)))) {
      return xaBeX64StSlotDeadP(tail(xs), off, al_wrap((fuel - 1n)));
    } else if ((al_truthy((() => {
        switch (op) {
          case 1n:
          case 3n:
          case 4n:
          case 11n:
          case 12n:
          case 14n:
          case 23n:
          case 24n:
          case 25n:
          case 26n:
          case 27n:
          case 31n:
          case 32n:
          case 33n:
          case 34n:
          case 35n:
          case 36n:
          case 37n:
          case 61n:
          case 62n:
          case 77n:
          case 142n:
          case 148n:
          case 163n:
          case 183n:
          {
            return true;
          }
          default:
          {
            return null;
          }
        }
      })()) &&
      (!(((op === 1n) || (op === 14n)) && (nth(2n, ins) === 5n))) &&
      (!((op === 148n) && ((nth(2n, ins) === 5n) || (nth(3n, ins) === 5n)))))) {
      return xaBeX64StSlotDeadP(tail(xs), off, al_wrap((fuel - 1n)));
    } else {
      return null;
    }
  }
}

/** Verify all scratch slots in `ws` are overwritten in `after` or strictly dead raw spills outside loop `lh`. */
// local
function xaBeX64StSlotsDeadP(ws: unknown, after: unknown, irAll: unknown, lh: unknown, rawHi: bigint): unknown {
  if ((ws === null)) {
    return true;
  } else if ((al_truthy(xaBeX64StSlotDeadP(after, head(ws), 12n)) ||
    ((rawHi < 0n) && (head(ws) < rawHi) && al_truthy(xaBeX64StSlotOutOk(irAll, lh, head(ws), 0n))))) {
    return xaBeX64StSlotsDeadP(tail(ws), after, irAll, lh, rawHi);
  } else {
    return null;
  }
}

/** Copy length-`n` vector `v` into a fresh `vec`. */
// local
function xaBeX64AvxCopyVec(v: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaBeX64AvxCopyVec(v, al_wrap((i + 1n)), n, cons(al_vec_ref(v, i), acc));
  }
}

/** Symbolically execute one body instruction for Mode 5; state `s` = `(vec env st def-m use-m base tagged loads mid-env senv wslots)`. */
// local
function xaBeX64StSymStep(ins: unknown, s: unknown, cnt: unknown): unknown {
  const op = head(ins);
  const env = al_vec_ref(s, 0n);
  const st = al_vec_ref(s, 1n);
  const dm = al_vec_ref(s, 2n);
  const um = al_vec_ref(s, 3n);
  const base = al_vec_ref(s, 4n);
  const tgd = al_vec_ref(s, 5n);
  const lds = al_vec_ref(s, 6n);
  const menv = al_vec_ref(s, 7n);
  const senv = al_vec_ref(s, 8n);
  const wsl = al_vec_ref(s, 9n);
  const nodes = head(st);
  const nn = head(tail(st));
  if (((op === 51n) || (op === 191n))) {
    return s;
  } else if ((op === 1n)) {
    const d = nth(1n, ins);
    const sr = nth(2n, ins);
    if (((d === 4n) || (d === 5n) || (sr === 4n) || (sr === 5n))) {
      return null;
    } else {
      return [
        vecSet(env, d, al_vec_ref(env, sr)),
        st,
        (dm | al_wrap((1n << (d & 63n)))),
        xaBeX64AvxReadBit(sr, dm, um),
        base,
        tgd,
        lds,
        menv,
        senv,
        wsl
      ];
    }
  } else if ((op === 3n)) {
    const off = nth(2n, ins);
    const src = nth(3n, ins);
    if (((!(nth(1n, ins) === 5n)) ||
      (off >= 0n) ||
      (off === -8n) ||
      (!((off & 7n) === 0n)) ||
      (src === 4n) ||
      (src === 5n))) {
      return null;
    } else {
      return [
        env,
        st,
        dm,
        xaBeX64AvxReadBit(src, dm, um),
        base,
        tgd,
        lds,
        menv,
        mapPut(senv, off, al_vec_ref(env, src)),
        (senv.has(off) ? wsl : cons(off, wsl))
      ];
    }
  } else if ((op === 2n)) {
    const d = nth(1n, ins);
    const off = nth(3n, ins);
    if (((!(nth(2n, ins) === 5n)) || (d === 4n) || (d === 5n) || (!senv.has(off)))) {
      return null;
    } else {
      return [
        vecSet(env, d, (senv.get(off) ?? null)),
        st,
        (dm | al_wrap((1n << (d & 63n)))),
        um,
        base,
        tgd,
        lds,
        menv,
        senv,
        wsl
      ];
    }
  } else if ((op === 187n)) {
    const d = nth(1n, ins);
    const b = nth(2n, ins);
    const ix = nth(3n, ins);
    const nl = xaListLen(lds);
    const bsp = nth(al_wrap((al_wrap((nn - 1n)) - al_vec_ref(env, b))), nodes);
    const isp = nth(al_wrap((al_wrap((nn - 1n)) - al_vec_ref(env, ix))), nodes);
    if (((nl >= 8n) ||
      (d === 4n) ||
      (d === 5n) ||
      (b === 4n) ||
      (b === 5n) ||
      (b === cnt) ||
      (ix === 4n) ||
      (ix === 5n) ||
      (!(al_eq(head(bsp), sym("init")))) ||
      ((base >= 0n) && (!(base === nth(1n, bsp)))) ||
      (!(al_eq(head(isp), sym("bidx")) || al_eq(head(isp), sym("cnt")))))) {
      return null;
    } else {
      const isT = al_eq(head(isp), sym("bidx"));
      if (((nl > 0n) && (!(al_eq(isT, tgd))))) {
        return null;
      } else {
        const n = xaBeX64AvxIntern([sym("ld"), nl], st);
        const u1 = xaBeX64AvxReadBit(b, dm, xaBeX64AvxReadBit(ix, dm, um));
        return [
          vecSet(env, d, head(n)),
          tail(n),
          (dm | al_wrap((1n << (d & 63n)))),
          u1,
          nth(1n, bsp),
          isT,
          cons(cons((nth(1n, isp) + xaBeX64AvxImm4(ins)), head(n)), lds),
          ((nl === 4n) ? xaBeX64AvxCopyVec(env, 0n, 16n, null) : menv),
          senv,
          wsl
        ];
      }
    }
  } else if (((op === 11n) || (op === 12n) || (op === 14n))) {
    const d = nth(1n, ins);
    const sr = ((op === 14n) ? nth(2n, ins) : d);
    const k = ((op === 14n) ? nth(3n, ins) : nth(2n, ins));
    const ssp = (
      ((d === 4n) || (d === 5n) || (sr === 4n) || (sr === 5n) || (!numberp(k)) || f64p(k))
        ? null
        : nth(al_wrap((al_wrap((nn - 1n)) - al_vec_ref(env, sr))), nodes)
    );
    if ((ssp === null)) {
      return null;
    } else if ((al_eq(head(ssp), sym("cnt")) || al_eq(head(ssp), sym("bidx")))) {
      const nc = (nth(1n, ssp) + ((op === 12n) ? (0n - k) : k));
      if ((!al_truthy(xaBeX64I32Fits(nc)))) {
        return null;
      } else {
        const n = xaBeX64AvxIntern([head(ssp), nc], st);
        return [
          vecSet(env, d, head(n)),
          tail(n),
          (dm | al_wrap((1n << (d & 63n)))),
          xaBeX64AvxReadBit(sr, dm, um),
          base,
          tgd,
          lds,
          menv,
          senv,
          wsl
        ];
      }
    } else if ((d === cnt)) {
      return null;
    } else {
      const r = xaBeX64AvxSymStep(ins, env, st, dm, um, -1n, null);
      if ((r === null)) {
        return null;
      } else {
        return [nth(0n, r), nth(1n, r), nth(2n, r), nth(3n, r), base, tgd, lds, menv, senv, wsl];
      }
    }
  } else if (((op === 36n) &&
    al_equal(nth(2n, ins), 3n) &&
    (!(nth(1n, ins) === 4n)) &&
    (!(nth(1n, ins) === 5n)) &&
    (!(nth(1n, ins) === cnt)))) {
    const d = nth(1n, ins);
    const dsp = nth(al_wrap((al_wrap((nn - 1n)) - al_vec_ref(env, d))), nodes);
    if ((al_eq(head(dsp), sym("cnt")) && ((nth(1n, dsp) & 7n) === 0n))) {
      const n = xaBeX64AvxIntern([sym("bidx"), (nth(1n, dsp) >> 3n)], st);
      return [
        vecSet(env, d, head(n)),
        tail(n),
        (dm | al_wrap((1n << (d & 63n)))),
        xaBeX64AvxReadBit(d, dm, um),
        base,
        tgd,
        lds,
        menv,
        senv,
        wsl
      ];
    } else {
      return null;
    }
  } else {
    const r = xaBeX64AvxSymStep(ins, env, st, dm, um, cnt, null);
    if ((r === null)) {
      return null;
    } else {
      return [nth(0n, r), nth(1n, r), nth(2n, r), nth(3n, r), base, tgd, lds, menv, senv, wsl];
    }
  }
}

/** Run symbolic execution over all Mode 5 body instructions `xs`. */
// local
function xaBeX64StSymLoop(xs: unknown, s: unknown, cnt: unknown): unknown {
  if ((xs === null)) {
    return s;
  } else if ((head(tail(al_vec_ref(s, 1n))) > 240n)) {
    return null;
  } else {
    const s1 = xaBeX64StSymStep(head(xs), s, cnt);
    if ((s1 === null)) {
      return null;
    } else {
      return xaBeX64StSymLoop(tail(xs), s1, cnt);
    }
  }
}

/** Verify load offsets equal `d0 + 8*k` for `k = 0..n-1` and split load node IDs into `(cons ld0 ld1)`. */
// local
function xaBeX64StCheckLds(lds: unknown, d0: unknown, k: unknown, ld0: unknown, ld1: unknown): unknown {
  if ((lds === null)) {
    return cons(reverse(ld0), reverse(ld1));
  } else {
    const p = head(lds);
    if ((!(al_equal(head(p), (d0 + al_wrap((8n * k))))))) {
      return null;
    } else {
      return xaBeX64StCheckLds(tail(lds), d0, al_wrap((k + 1n)), ((k < 4n) ? cons(tail(p), ld0) : ld0), ((k >= 4n) ? cons(tail(p), ld1) : ld1));
    }
  }
}

/** Compute bottom-up `(reg-mask . ld-mask)` per node `0..n-1` (bit 16 of `reg-mask` marks `cnt`/`bidx` dependency). */
// local
function xaBeX64StMasks(nodes: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const sp = al_vec_ref(nodes, i);
    const op = head(sp);
    const m = (() => {
      switch (op) {
        case sym("init"):
        {
          return cons(al_wrap((1n << (nth(1n, sp) & 63n))), 0n);
        }
        case sym("cnt"):
        case sym("bidx"):
        {
          return cons(65536n, 0n);
        }
        case sym("const"):
        {
          return cons(0n, 0n);
        }
        case sym("ld"):
        {
          return cons(0n, al_wrap((1n << (nth(1n, sp) & 63n))));
        }
        case sym("neg"):
        case sym("not"):
        case sym("shl"):
        case sym("shr"):
        case sym("ror"):
        {
          return nth(al_wrap((al_wrap((i - 1n)) - nth(1n, sp))), acc);
        }
        default:
        {
          const a = nth(al_wrap((al_wrap((i - 1n)) - nth(1n, sp))), acc);
          const b = nth(al_wrap((al_wrap((i - 1n)) - nth(2n, sp))), acc);
          return cons((head(a) | head(b)), (tail(a) | tail(b)));
        }
      }
    })();
    return xaBeX64StMasks(nodes, al_wrap((i + 1n)), n, cons(m, acc));
  }
}

/** Order 4 independent accumulators in `state-m` by lane load index `0..3`, or nil. */
// local
function xaBeX64StOrderAccs(r: unknown, stateM: unknown, env0: unknown, masks: unknown, vvec: unknown): unknown {
  if ((r >= 16n)) {
    if (((al_vec_ref(vvec, 0n) >= 0n) &&
      (al_vec_ref(vvec, 1n) >= 0n) &&
      (al_vec_ref(vvec, 2n) >= 0n) &&
      (al_vec_ref(vvec, 3n) >= 0n))) {
      return [al_vec_ref(vvec, 0n), al_vec_ref(vvec, 1n), al_vec_ref(vvec, 2n), al_vec_ref(vvec, 3n)];
    } else {
      return null;
    }
  } else if (((stateM & al_wrap((1n << (r & 63n)))) === 0n)) {
    return xaBeX64StOrderAccs(al_wrap((r + 1n)), stateM, env0, masks, vvec);
  } else {
    const m = al_vec_ref(masks, al_vec_ref(env0, r));
    const k = xaBeX64LfSingleBit(tail(m), 0n);
    if (((k >= 0n) &&
      (k < 4n) &&
      (al_vec_ref(vvec, k) < 0n) &&
      ((head(m) & 65536n) === 0n) &&
      ((head(m) & stateM) === al_wrap((1n << (r & 63n)))))) {
      return xaBeX64StOrderAccs(al_wrap((r + 1n)), stateM, env0, masks, vecSet(vvec, k, r));
    } else {
      return null;
    }
  }
}

/** Iterative worklist unifier for 4 parallel stripe lanes into `(list tdag inv-consts root-tid)` (node 0 = `'ld`, 1 = `'acc`). */
// local
function xaBeX64StUnifyWl(stk: unknown, memo: unknown, tdagRev: unknown, icM: unknown, icRev: unknown, nodes: unknown, badRm: unknown, rts: unknown): unknown {
  if ((xaListLen(tdagRev) > 64n)) {
    return null;
  } else if ((stk === null)) {
    return [xaAirListToVec(reverse(tdagRev)), reverse(icRev), (memo.get(rts) ?? null)];
  } else {
    const top = head(stk);
    const rest = tail(stk);
    if (al_eq(head(top), sym("build"))) {
      const b = tail(top);
      const ts = nth(0n, b);
      const kind = nth(1n, b);
      const op = nth(2n, b);
      const tid = xaListLen(tdagRev);
      const tn = (al_eq(kind, sym("un")) ? [sym("un"), op, (memo.get(nth(4n, b)) ?? null)] : (al_eq(kind, sym("sh")) ? [sym("sh"), op, (memo.get(nth(4n, b)) ?? null), nth(3n, b)] : [sym("bin"), op, (memo.get(nth(4n, b)) ?? null), (memo.get(nth(5n, b)) ?? null)]));
      return xaBeX64StUnifyWl(rest, (memo.has(ts) ? memo : mapPut(memo, ts, tid)), (memo.has(ts) ? tdagRev : cons(tn, tdagRev)), icM, icRev, nodes, badRm, rts);
    } else {
      const ts = tail(top);
      if (memo.has(ts)) {
        return xaBeX64StUnifyWl(rest, memo, tdagRev, icM, icRev, nodes, badRm, rts);
      } else {
        const id0 = head(ts);
        const sp0 = al_vec_ref(nodes, id0);
        const op0 = head(sp0);
        const tid = xaListLen(tdagRev);
        if ((al_truthy(xaBeX64AvxAllEqP(tail(ts), id0)) &&
          (al_eq(op0, sym("const")) ||
            (al_eq(op0, sym("init")) && ((badRm & al_wrap((1n << (nth(1n, sp0) & 63n)))) === 0n))))) {
          const dd = xaBeX64AvxDedupItem(cons((al_eq(op0, sym("init")) ? sym("reg") : sym("imm")), nth(1n, sp0)), icM, icRev);
          return xaBeX64StUnifyWl(rest, mapPut(memo, ts, tid), cons([sym("inv"), head(dd)], tdagRev), head(tail(dd)), tail(tail(dd)), nodes, badRm, rts);
        } else if (al_truthy((() => {
          const isSh = (al_eq(op0, sym("shl")) || (al_eq(op0, sym("shr")) || al_eq(op0, sym("ror"))));
          return (
            al_truthy((al_truthy(isSh) ? isSh : (al_eq(op0, sym("neg")) || al_eq(op0, sym("not")))))
              ? xaBeX64AvxSameOpP(tail(ts), op0, (al_truthy(isSh) ? nth(2n, sp0) : null), nodes)
              : null
          );
        })())) {
          const isSh = (al_eq(op0, sym("shl")) || (al_eq(op0, sym("shr")) || al_eq(op0, sym("ror"))));
          const c1 = xaBeX64AvxNthChild(ts, 1n, nodes, null);
          return xaBeX64StUnifyWl(cons(
            cons(sym("visit"), c1),
            cons(
              cons(
                sym("build"),
                [
                  ts,
                  (al_truthy(isSh) ? sym("sh") : sym("un")),
                  op0,
                  (al_truthy(isSh) ? nth(2n, sp0) : null),
                  c1,
                  null
                ]
              ),
              rest
            )
          ), memo, tdagRev, icM, icRev, nodes, badRm, rts);
        } else if (((al_eq(op0, sym("add")) ||
            al_eq(op0, sym("sub")) ||
            al_eq(op0, sym("xor")) ||
            al_eq(op0, sym("or")) ||
            al_eq(op0, sym("and")) ||
            al_eq(op0, sym("mul"))) &&
          al_truthy(xaBeX64AvxSameOpP(tail(ts), op0, null, nodes)))) {
          const ch = xaBeX64AvxBinChildren(ts, al_bool((!(al_eq(op0, sym("sub"))))), nodes);
          return xaBeX64StUnifyWl(cons(
            cons(sym("visit"), head(ch)),
            cons(
              cons(sym("visit"), tail(ch)),
              cons(cons(sym("build"), [ts, sym("bin"), op0, null, head(ch), tail(ch)]), rest)
            )
          ), memo, tdagRev, icM, icRev, nodes, badRm, rts);
        } else {
          return null;
        }
      }
    }
  }
}

/** Compute per-node `(has-acc . has-ld)` and `(acc-mul . ld-mul)` over unified `tdag`. */
// local
function xaBeX64StDagFlags(tdag: unknown, i: unknown, n: unknown, ha: unknown, hl: unknown, am: unknown, lm: unknown): unknown {
  if ((i >= n)) {
    return [ha, hl, am, lm];
  } else {
    const nd = al_vec_ref(tdag, i);
    const tag = head(nd);
    if ((al_eq(tag, sym("ld")) || al_eq(tag, sym("acc")) || al_eq(tag, sym("inv")))) {
      return xaBeX64StDagFlags(tdag, al_wrap((i + 1n)), n, ha, hl, am, lm);
    } else if ((al_eq(tag, sym("un")) || al_eq(tag, sym("sh")))) {
      const a = nth(2n, nd);
      return xaBeX64StDagFlags(tdag, al_wrap((i + 1n)), n, vecSet(ha, i, al_vec_ref(ha, a)), vecSet(hl, i, al_vec_ref(hl, a)), am, lm);
    } else {
      const a = nth(2n, nd);
      const b = nth(3n, nd);
      const a1 = al_or(al_vec_ref(ha, a), () => al_vec_ref(ha, b));
      const l1 = al_or(al_vec_ref(hl, a), () => al_vec_ref(hl, b));
      const mp = al_eq(nth(1n, nd), sym("mul"));
      return xaBeX64StDagFlags(tdag, al_wrap((i + 1n)), n, vecSet(ha, i, a1), vecSet(hl, i, l1), (al_truthy(am) ? am : (al_truthy(mp) ? a1 : null)), (al_truthy(lm) ? lm : (al_truthy(mp) ? ((!al_truthy(a1)) ? l1 : null) : null)));
    }
  }
}

/** Extract linear scalar fold ops from `acc` (node 1) to `root`, returning `(list k-tid fold-ops)` or nil. */
// local
function xaBeX64StExtractFold(tdag: unknown, invs: unknown, ha: unknown, hl: unknown, i: unknown, n: unknown, cur: unknown, kTid: unknown, fops: unknown): unknown {
  if ((i >= n)) {
    if (((kTid >= 0n) && pairp(fops) && (cur === al_wrap((n - 1n))))) {
      return [kTid, reverse(fops)];
    } else {
      return null;
    }
  } else if ((!(al_truthy(al_vec_ref(ha, i))))) {
    return xaBeX64StExtractFold(tdag, invs, ha, hl, al_wrap((i + 1n)), n, cur, kTid, fops);
  } else {
    const nd = al_vec_ref(tdag, i);
    const tag = head(nd);
    if (((al_eq(tag, sym("un")) || al_eq(tag, sym("sh"))) && (nth(2n, nd) === cur))) {
      return xaBeX64StExtractFold(tdag, invs, ha, hl, al_wrap((i + 1n)), n, i, kTid, cons([nth(1n, nd), (al_eq(tag, sym("sh")) ? nth(3n, nd) : null)], fops));
    } else if (al_eq(tag, sym("bin"))) {
      const op = nth(1n, nd);
      const a = nth(2n, nd);
      const b = nth(3n, nd);
      const other = ((a === cur) ? b : (((b === cur) && (!(al_eq(op, sym("sub"))))) ? a : -1n));
      if ((other < 0n)) {
        return null;
      } else {
        const ond = al_vec_ref(tdag, other);
        if ((al_eq(head(ond), sym("inv")) &&
          al_truthy((() => {
            const ck = nth(nth(1n, ond), invs);
            return (
              al_eq(head(ck), sym("reg"))
                ? true
                : al_or(xaBeX64I32Fits(tail(ck)), () => al_bool((kTid >= 0n)))
            );
          })()))) {
          return xaBeX64StExtractFold(tdag, invs, ha, hl, al_wrap((i + 1n)), n, i, kTid, cons([op, nth(nth(1n, ond), invs)], fops));
        } else if ((al_truthy(al_vec_ref(hl, other)) && (kTid < 0n))) {
          return xaBeX64StExtractFold(tdag, invs, ha, hl, al_wrap((i + 1n)), n, i, other, cons([op, sym("k")], fops));
        } else {
          return null;
        }
      }
    } else {
      return null;
    }
  }
}

/** Rebuild a compact `prep` sub-DAG from nodes `0..k-tid` containing only `(ld)`, prep ops, and prep-only invariants. */
// local
function xaBeX64StPrunePrep(tdag: unknown, invs: unknown, i: unknown, kTid: unknown, idM: unknown, pRev: unknown, icM: unknown, icRev: unknown): unknown {
  if ((i > kTid)) {
    return [xaAirListToVec(reverse(pRev)), reverse(icRev), (idM.get(kTid) ?? null)];
  } else {
    const nd = al_vec_ref(tdag, i);
    const tag = head(nd);
    const nid = xaListLen(pRev);
    if (al_eq(tag, sym("ld"))) {
      return xaBeX64StPrunePrep(tdag, invs, al_wrap((i + 1n)), kTid, mapPut(idM, i, 0n), cons(nd, pRev), icM, icRev);
    } else if (al_eq(tag, sym("inv"))) {
      const dd = xaBeX64AvxDedupItem(nth(nth(1n, nd), invs), icM, icRev);
      return xaBeX64StPrunePrep(tdag, invs, al_wrap((i + 1n)), kTid, mapPut(idM, i, nid), cons([sym("inv"), head(dd)], pRev), head(tail(dd)), tail(tail(dd)));
    } else if (((al_eq(tag, sym("un")) || al_eq(tag, sym("sh"))) && idM.has(nth(2n, nd)))) {
      return xaBeX64StPrunePrep(tdag, invs, al_wrap((i + 1n)), kTid, mapPut(idM, i, nid), cons(
        (
          al_eq(tag, sym("un"))
            ? [sym("un"), nth(1n, nd), (idM.get(nth(2n, nd)) ?? null)]
            : [sym("sh"), nth(1n, nd), (idM.get(nth(2n, nd)) ?? null), nth(3n, nd)]
        ),
        pRev
      ), icM, icRev);
    } else if ((al_eq(tag, sym("bin")) && idM.has(nth(2n, nd)) && idM.has(nth(3n, nd)))) {
      return xaBeX64StPrunePrep(tdag, invs, al_wrap((i + 1n)), kTid, mapPut(idM, i, nid), cons(
        [sym("bin"), nth(1n, nd), (idM.get(nth(2n, nd)) ?? null), (idM.get(nth(3n, nd)) ?? null)],
        pRev
      ), icM, icRev);
    } else {
      return xaBeX64StPrunePrep(tdag, invs, al_wrap((i + 1n)), kTid, idM, pRev, icM, icRev);
    }
  }
}

/** Run Mode 5 symbolic execution over `body`, returning state vector `s` or nil. */
// local
function xaBeX64StRunSym(body: unknown, cnt: unknown, idxR: unknown, copyR: unknown): unknown {
  const init = xaBeX64AvxInitSym(0n, null, null, new Map());
  const n16 = xaBeX64AvxIntern([sym("cnt"), 0n], nth(1n, init));
  const n17 = xaBeX64AvxIntern([sym("bidx"), 0n], tail(n16));
  const e0 = vecSet(nth(0n, init), cnt, head(n16));
  const e1 = ((copyR >= 0n) ? vecSet(e0, copyR, head(n16)) : e0);
  return xaBeX64StSymLoop(body, [
    ((idxR >= 0n) ? vecSet(e1, idxR, head(n17)) : e1),
    tail(n17),
    0n,
    0n,
    -1n,
    null,
    null,
    null,
    new Map(),
    null
  ], cnt);
}

/** Build final Mode 5 plan (`pure` 5P or `hyb` 5H) from unified `(tdag invs rtid)`, or nil. */
// local
function xaBeX64StPickMode(u0: unknown): unknown {
  const tdag = nth(0n, u0);
  const invs = nth(1n, u0);
  const rtid = nth(2n, u0);
  const nt = al_len(tdag);
  const fl = xaBeX64StDagFlags(tdag, 2n, nt, vecSet(xaBeX64AvxMkvec(nt, null, null), 1n, true), vecSet(xaBeX64AvxMkvec(nt, null, null), 0n, true), null, null);
  if (((!(al_truthy(nth(2n, fl)))) && (nt >= 4n))) {
    return [sym("pure"), tdag, invs, rtid];
  } else if (al_truthy(nth(3n, fl))) {
    const ex = xaBeX64StExtractFold(tdag, invs, nth(0n, fl), nth(1n, fl), 2n, nt, 1n, -1n, null);
    if ((ex === null)) {
      return null;
    } else {
      const pr = xaBeX64StPrunePrep(tdag, invs, 0n, nth(0n, ex), new Map(), null, new Map(), null);
      return [sym("hyb"), nth(0n, pr), nth(1n, pr), nth(2n, pr), nth(1n, ex)];
    }
  } else {
    return null;
  }
}

/**
 * Analyze a single-block counted loop for Mode 5 (4-lane parallel stripe 256-bit AVX2, Pure 5P or Hybrid 5H),
 * optionally proving raw intra-loop scratch slots (`< raw-hi`) dead across `ir-all`; returns plan or nil.
 */
export function xaBeX64StAnalyzeX(origRev: unknown, afterJcc: unknown, acc: unknown, entryLive: unknown, exitLive: unknown, refCnt: bigint, irAll: unknown, lh: unknown, rawHi: bigint): unknown {
  const lm = (
    ((refCnt === 1n) && ((entryLive & 65536n) === 0n) && ((exitLive & 65536n) === 0n))
      ? xaBeX64StMatchLatch(origRev, acc)
      : null
  );
  if ((lm === null)) {
    return null;
  } else {
    const kind = nth(0n, lm);
    const cnt = nth(1n, lm);
    const lim = nth(2n, lm);
    const idxR = nth(3n, lm);
    const copyR = nth(4n, lm);
    const s = xaBeX64StRunSym(nth(5n, lm), cnt, idxR, copyR);
    if ((s === null)) {
      return null;
    } else {
      const env = al_vec_ref(s, 0n);
      const nodes = xaAirListToVec(reverse(head(al_vec_ref(s, 1n))));
      const nn = al_len(nodes);
      const dm = al_vec_ref(s, 2n);
      const um = al_vec_ref(s, 3n);
      const base = al_vec_ref(s, 4n);
      const tgd = al_vec_ref(s, 5n);
      const lds = reverse(al_vec_ref(s, 6n));
      const nl = xaListLen(lds);
      const menv = al_vec_ref(s, 7n);
      const csp = al_vec_ref(nodes, al_vec_ref(env, cnt));
      const wantSt = al_wrap(((al_truthy(tgd) ? 64n : 8n) * nl));
      const limR = (al_eq(kind, sym("jl-r")) ? lim : (al_eq(kind, sym("jl-m")) ? tail(lim) : -1n));
      const skipM = (48n | (al_wrap((1n << (cnt & 63n))) | (((copyR >= 0n) ? al_wrap((1n << (copyR & 63n))) : 0n) | (((idxR >= 0n) ? al_wrap((1n << (idxR & 63n))) : 0n) | ((limR >= 0n) ? al_wrap((1n << (limR & 63n))) : 0n)))));
      const stM = ((dm & (65535n ^ skipM)) & (um | (exitLive & 65535n)));
      const ldp = (((nl === 4n) || (nl === 8n)) ? xaBeX64StCheckLds(lds, head(head(lds)), 0n, null, null) : null);
      if (((ldp === null) ||
        (!(al_eq(head(csp), sym("cnt")))) ||
        (!(nth(1n, csp) === wantSt)) ||
        (base < 0n) ||
        (!((dm & al_wrap((1n << (base & 63n)))) === 0n)) ||
        (al_eq(kind, sym("jl-r")) && (!((dm & al_wrap((1n << (lim & 63n)))) === 0n))) ||
        (al_eq(kind, sym("jl-m")) && (!((um & al_wrap((1n << (limR & 63n)))) === 0n))) ||
        (!al_truthy(xaBeX64I32Fits(head(head(lds))))) ||
        ((nl === 8n) && (!(al_truthy(xaBeX64I32Fits((head(head(lds)) + 32n)))))) ||
        (!(al_truthy(xaBeX64StSlotsDeadP(al_vec_ref(s, 9n), afterJcc, irAll, lh, rawHi)))) ||
        (al_eq(kind, sym("jl-m")) && (al_vec_ref(s, 8n)).has(head(lim))))) {
        return null;
      } else {
        const vs = xaBeX64StOrderAccs(0n, stM, ((nl === 8n) ? menv : env), xaBeX64StMasks(nodes, 0n, nn, null), [-1n, -1n, -1n, -1n]);
        if ((vs === null)) {
          return null;
        } else {
          const ef = ((nl === 8n) ? menv : env);
          const badRm = (dm | skipM);
          const r0 = [
            al_vec_ref(ef, nth(0n, vs)),
            al_vec_ref(ef, nth(1n, vs)),
            al_vec_ref(ef, nth(2n, vs)),
            al_vec_ref(ef, nth(3n, vs))
          ];
          const u0 = xaBeX64StUnifyWl([cons(sym("visit"), r0)], mapPut(mapPut(new Map(), head(ldp), 0n), vs, 1n), [[sym("acc")], [sym("ld")]], new Map(), null, nodes, badRm, r0);
          const r1 = [
            al_vec_ref(env, nth(0n, vs)),
            al_vec_ref(env, nth(1n, vs)),
            al_vec_ref(env, nth(2n, vs)),
            al_vec_ref(env, nth(3n, vs))
          ];
          const u1 = (
            ((u0 === null) || (nl === 4n))
              ? u0
              : xaBeX64StUnifyWl([cons(sym("visit"), r1)], mapPut(mapPut(new Map(), tail(ldp), 0n), r0, 1n), [[sym("acc")], [sym("ld")]], new Map(), null, nodes, badRm, r1)
          );
          const mode = (((!(u1 === null)) && al_equal(u0, u1)) ? xaBeX64StPickMode(u0) : null);
          if ((mode === null)) {
            return null;
          } else {
            return [
              kind,
              cnt,
              lim,
              idxR,
              copyR,
              wantSt,
              tgd,
              ((nl === 8n) ? 2n : 1n),
              base,
              head(head(lds)),
              vs,
              mode,
              xaBeX64AvxInvRegMask(nth(1n, u0), 0n)
            ];
          }
        }
      }
    }
  }
}

/** 6-argument Mode 5 analyzer entrypoint (straight-line dead-slot check only). */
export function xaBeX64StAnalyze(origRev: unknown, afterJcc: unknown, acc: unknown, entryLive: unknown, exitLive: unknown, refCnt: bigint): unknown {
  return xaBeX64StAnalyzeX(origRev, afterJcc, acc, entryLive, exitLive, refCnt, null, null, 0n);
}

