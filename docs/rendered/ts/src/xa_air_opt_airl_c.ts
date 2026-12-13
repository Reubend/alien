// [Alien pure view (ts) | 194 fns, 0 structs | 0 effectful]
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
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Mask limit 2^58 (strictly inside 61-bit positive fixnums so all mask ops stay fixnum-exact). */
// local
function xaAirOptLDmLim(): unknown {
  return 288230376151711744n;
}

/**
 * Trailing-zero bitmask `(2^k - 1)` for non-negative `i64` constant `c` (`0 < c < 2^58`); 0 for odd, `2^58 - 1` for 0.
 * True when `v` is an unboxed Alien fixnum integer (never an f64 or bignum, safe for `fx*` ops).
 */
// local
function xaAirOptLDmFxP(v: unknown): unknown {
  return (numberp(v) ? ((!f64p(v)) ? xaAirLFixnumFits(v) : null) : null);
}

/** Bitmask of guaranteed trailing zeros of constant `c` within `[0, 2^58)`, or `0` otherwise. */
// local
function xaAirOptLDmTzm(c: unknown): unknown {
  if ((!al_truthy(xaAirOptLDmFxP(c)))) {
    return 0n;
  } else if ((c === 0n)) {
    return al_wrap((xaAirOptLDmLim() - 1n));
  } else if (((c < 0n) || (c >= xaAirOptLDmLim()))) {
    return 0n;
  } else {
    return al_wrap(((c & al_wrap((0n - c))) - 1n));
  }
}

/** Fill all bits below MSB of positive mask `m < 2^58` -> `(2^(msb(m)+1) - 1)`, or `'all` if outside range. */
// local
function xaAirOptLDmFillLow(m: unknown): unknown {
  if (al_eq(m, sym("all"))) {
    return sym("all");
  } else if ((m === 0n)) {
    return 0n;
  } else if (((m < 0n) || (m >= xaAirOptLDmLim()))) {
    return sym("all");
  } else {
    const x1 = (m | (m >> 1n));
    const x2 = (x1 | (x1 >> 2n));
    const x3 = (x2 | (x2 >> 4n));
    const x4 = (x3 | (x3 >> 8n));
    const x5 = (x4 | (x4 >> 16n));
    return (x5 | (x5 >> 32n));
  }
}

/** Trailing-zero mask of operand `opnd` from `lzm`, or 0. */
// local
function xaAirOptLDmOpLz(opnd: unknown, lzm: unknown): unknown {
  const tg = xaAirVOpTag(opnd);
  if (al_eq(tg, sym("imm-i"))) {
    return xaAirOptLDmTzm(xaAirVOpArg1(opnd));
  } else if (al_eq(tg, sym("var"))) {
    const z = (lzm.get(xaAirVOpArg1(opnd)) ?? null);
    if (numberp(z)) {
      return z;
    } else {
      return 0n;
    }
  } else {
    return 0n;
  }
}

/** True when fact list `fl` contains any `(range ...)` fact (so narrow demand must not drop high-bit masks). */
// local
function xaAirOptLDmHasRangeP(fl: unknown): unknown {
  if ((fl === null)) {
    return null;
  } else if ((pairp(head(fl)) && al_equal(head(head(fl)), "range"))) {
    return true;
  } else {
    return xaAirOptLDmHasRangeP(tail(fl));
  }
}

/** Forward pass over instructions `i..n-1` recording guaranteed trailing-zero masks in `lzm`. */
// local
function xaAirOptLDmLzInsts(insts: unknown, i: unknown, n: unknown, valtbl: unknown, lzm: unknown): unknown {
  if ((i >= n)) {
    return lzm;
  } else {
    const ins = al_vec_ref(insts, i);
    const dsts = xaAirInstDsts(ins);
    const op0 = xaAirInstOp(ins);
    const op = (stringp(op0) ? op0 : al_str(op0));
    const args = xaAirInstArgs(ins);
    const d0 = ((pairp(dsts) && (tail(dsts) === null)) ? head(dsts) : null);
    const dnm = ((d0 === null) ? null : xaAirVDstName(d0));
    const dty = ((d0 === null) ? "" : al_str(xaAirVDstType(d0)));
    const z = ((dnm === null) ? 0n : ((al_equal(op, "l.fix.word") && al_equal(dty, "val") && pairp(args)) ? (xaAirOptLDmOpLz(head(args), lzm) | 7n) : ((al_equal(op, "l.select") &&
      (al_equal(dty, "i64") || al_equal(dty, "val")) &&
      pairp(args) &&
      pairp(tail(args)) &&
      pairp(tail(tail(args)))) ? (xaAirOptLDmOpLz(nth(1n, args), lzm) & xaAirOptLDmOpLz(nth(2n, args), lzm)) : ((!(al_equal(dty, "i64"))) ? 0n : ((al_equal(op, "l.val.bits") && pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("var"))) ? (() => {
      const z0 = xaAirOptLDmOpLz(head(args), lzm);
      const fxp = xaAirVHasFactP(xaAirVValFacts(xaAirVOpArg1(head(args)), valtbl), "fix");
      if (al_truthy(fxp)) {
        return (z0 | 7n);
      } else {
        return z0;
      }
    })() : (((al_equal(op, "l.add") ||
        al_equal(op, "l.sub") ||
        al_equal(op, "l.or") ||
        al_equal(op, "l.xor")) &&
      pairp(args) &&
      pairp(tail(args))) ? (xaAirOptLDmOpLz(nth(0n, args), lzm) & xaAirOptLDmOpLz(nth(1n, args), lzm)) : ((al_equal(op, "l.mul") && pairp(args) && pairp(tail(args))) ? (xaAirOptLDmOpLz(nth(0n, args), lzm) | xaAirOptLDmOpLz(nth(1n, args), lzm)) : ((al_equal(op, "l.and") && pairp(args) && pairp(tail(args))) ? (xaAirOptLDmOpLz(nth(0n, args), lzm) | xaAirOptLDmOpLz(nth(1n, args), lzm)) : ((al_equal(op, "l.shl") &&
      pairp(args) &&
      pairp(tail(args)) &&
      al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i"))) ? (() => {
      const k = xaAirVOpArg1(nth(1n, args));
      if ((al_truthy(xaAirOptLDmFxP(k)) && (k >= 0n) && (k < 57n))) {
        const lim1 = al_wrap((xaAirOptLDmLim() - 1n));
        const z0 = xaAirOptLDmOpLz(nth(0n, args), lzm);
        const low = al_wrap((al_wrap((1n << (k & 63n))) - 1n));
        const hi = al_wrap(((z0 & (lim1 >> (k & 63n))) << (k & 63n)));
        return (low | hi);
      } else {
        return 0n;
      }
    })() : 0n)))))))));
    return xaAirOptLDmLzInsts(insts, al_wrap((i + 1n)), n, valtbl, ((z > 0n) ? mapPut(lzm, dnm, z) : lzm));
  }
}

/** If block `blk` ends in a fixnum entry-guard (`l.and x 7 == 0` branching to `next` vs `trap`), record `x -> 7` in `lzm`. */
// local
function xaAirOptLDmLzGuard(blk: unknown, blocks: unknown, blkidx: unknown, lzm: unknown): unknown {
  const g = xaAirOptLSlFixGuard(blk, blocks, blkidx);
  if ((g === null)) {
    return lzm;
  } else {
    const d0 = head(xaAirInstDsts(nth(2n, g)));
    return mapPut(lzm, xaAirVDstName(d0), 7n);
  }
}

/** Compute forward trailing-zero map across all blocks `b..nb-1`. */
// local
function xaAirOptLDmLzBlks(blocks: unknown, b: unknown, nb: unknown, blkidx: unknown, valtbl: unknown, lzm: unknown): unknown {
  if ((b >= nb)) {
    return lzm;
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const __th_1 = lzm;
    const __th_2 = xaAirOptLDmLzInsts(insts, 0n, al_len(insts), valtbl, __th_1);
    const __th_3 = xaAirOptLDmLzGuard(blk, blocks, blkidx, __th_2);
    return xaAirOptLDmLzBlks(blocks, al_wrap((b + 1n)), nb, blkidx, valtbl, __th_3);
  }
}

/** Merge demand `d` into demand map `dm` for SSA var `nm` (`'all` dominates); returns `(dm . changed)`. */
// local
function xaAirOptLDmAdd(dm: unknown, nm: unknown, d: unknown, chg: unknown): unknown {
  const cur = (dm.get(nm) ?? null);
  if (al_eq(cur, sym("all"))) {
    return cons(dm, chg);
  } else if (al_eq(d, sym("all"))) {
    return cons(mapPut(dm, nm, sym("all")), true);
  } else if ((d === 0n)) {
    return cons(dm, chg);
  } else if ((cur === null)) {
    return cons(mapPut(dm, nm, d), true);
  } else {
    const nv = (cur | d);
    if ((nv === cur)) {
      return cons(dm, chg);
    } else {
      return cons(mapPut(dm, nm, nv), true);
    }
  }
}

/** Merge demand `d` onto a flat list of `'var` operands `vs` (used inside `'blk-ref` args). */
// local
function xaAirOptLDmMarkVars(vs: unknown, d: unknown, dm: unknown, chg: unknown): unknown {
  if ((vs === null)) {
    return cons(dm, chg);
  } else {
    const o = head(vs);
    if (al_eq(xaAirVOpTag(o), sym("var"))) {
      const r = xaAirOptLDmAdd(dm, xaAirVOpArg1(o), d, chg);
      return xaAirOptLDmMarkVars(tail(vs), d, head(r), tail(r));
    } else {
      return xaAirOptLDmMarkVars(tail(vs), d, dm, chg);
    }
  }
}

/** Merge demand `d` onto all `'var` operands in `ops`; returns `(dm . changed)`. */
// local
function xaAirOptLDmMarkOps(ops: unknown, d: unknown, dm: unknown, chg: unknown): unknown {
  if ((ops === null)) {
    return cons(dm, chg);
  } else {
    const o = head(ops);
    const tg = xaAirVOpTag(o);
    if (al_eq(tg, sym("var"))) {
      const r = xaAirOptLDmAdd(dm, xaAirVOpArg1(o), d, chg);
      return xaAirOptLDmMarkOps(tail(ops), d, head(r), tail(r));
    } else if (al_eq(tg, sym("blk-ref"))) {
      const r = xaAirOptLDmMarkVars(nth(2n, o), d, dm, chg);
      return xaAirOptLDmMarkOps(tail(ops), d, head(r), tail(r));
    } else if ((al_eq(tg, sym("sw-arm")) && pairp(nth(2n, o)) && al_eq(head(nth(2n, o)), sym("blk-ref")))) {
      const r = xaAirOptLDmMarkVars(nth(2n, nth(2n, o)), d, dm, chg);
      return xaAirOptLDmMarkOps(tail(ops), d, head(r), tail(r));
    } else {
      return xaAirOptLDmMarkOps(tail(ops), d, dm, chg);
    }
  }
}

/** Propagate backward bit demand across one instruction `ins`; returns `(dm . changed)`. */
// local
function xaAirOptLDmBackInst(ins: unknown, valtbl: unknown, dm: unknown, chg: unknown): unknown {
  const dsts = xaAirInstDsts(ins);
  const op0 = xaAirInstOp(ins);
  const op = (stringp(op0) ? op0 : al_str(op0));
  const args = xaAirInstArgs(ins);
  const d0 = ((pairp(dsts) && (tail(dsts) === null)) ? head(dsts) : null);
  const dnm = ((d0 === null) ? null : xaAirVDstName(d0));
  const dty = ((d0 === null) ? "" : al_str(xaAirVDstType(d0)));
  const od0 = (
    (dnm === null)
      ? sym("all")
      : (() => {
        const v = (dm.get(dnm) ?? null);
        if ((v === null)) {
          return 0n;
        } else {
          return v;
        }
      })()
  );
  const od = (
    (stringp(dnm) && al_truthy(xaAirOptLDmHasRangeP(xaAirVValFacts(dnm, valtbl))))
      ? sym("all")
      : od0
  );
  if ((dnm === null)) {
    return xaAirOptLDmMarkOps(args, sym("all"), dm, chg);
  } else if ((al_equal(op, "l.fix.word") && al_equal(dty, "val") && pairp(args))) {
    const nd = (numberp(od) ? (od | 7n) : sym("all"));
    return xaAirOptLDmMarkOps([nth(0n, args)], nd, dm, chg);
  } else if ((al_equal(op, "l.val.bits") && al_equal(dty, "i64") && pairp(args))) {
    return xaAirOptLDmMarkOps([nth(0n, args)], od, dm, chg);
  } else if ((al_equal(op, "l.select") &&
    (al_equal(dty, "i64") || al_equal(dty, "val")) &&
    pairp(args) &&
    pairp(tail(args)) &&
    pairp(tail(tail(args))))) {
    const r1 = xaAirOptLDmMarkOps([nth(0n, args)], sym("all"), dm, chg);
    return xaAirOptLDmMarkOps(tail(args), od, head(r1), tail(r1));
  } else if ((!(al_equal(dty, "i64")))) {
    return xaAirOptLDmMarkOps(args, sym("all"), dm, chg);
  } else if ((al_equal(op, "l.and") &&
    pairp(args) &&
    pairp(tail(args)) &&
    al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i")))) {
    const c = xaAirVOpArg1(nth(1n, args));
    if ((al_truthy(xaAirOptLDmFxP(c)) && (c >= 0n) && (c < xaAirOptLDmLim()))) {
      const nd = (al_eq(od, sym("all")) ? c : (od & c));
      return xaAirOptLDmMarkOps([nth(0n, args)], nd, dm, chg);
    } else {
      return xaAirOptLDmMarkOps(args, sym("all"), dm, chg);
    }
  } else if (((al_equal(op, "l.or") || al_equal(op, "l.xor")) && pairp(args) && pairp(tail(args)))) {
    return xaAirOptLDmMarkOps(args, od, dm, chg);
  } else if (((al_equal(op, "l.add") ||
      al_equal(op, "l.sub") ||
      al_equal(op, "l.mul") ||
      al_equal(op, "l.neg")) &&
    pairp(args))) {
    return xaAirOptLDmMarkOps(args, xaAirOptLDmFillLow(od), dm, chg);
  } else if ((al_equal(op, "l.shl") &&
    pairp(args) &&
    pairp(tail(args)) &&
    al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i")))) {
    const k = xaAirVOpArg1(nth(1n, args));
    if ((al_truthy(xaAirOptLDmFxP(k)) && (k >= 0n) && (k < 58n) && numberp(od))) {
      return xaAirOptLDmMarkOps([nth(0n, args)], (od >> (k & 63n)), dm, chg);
    } else {
      return xaAirOptLDmMarkOps(args, sym("all"), dm, chg);
    }
  } else {
    return xaAirOptLDmMarkOps(args, sym("all"), dm, chg);
  }
}

/** Backward pass over instructions `i` down to `0`; returns `(dm . changed)`. */
// local
function xaAirOptLDmBackInsts(insts: unknown, i: unknown, valtbl: unknown, dm: unknown, chg: unknown): unknown {
  if ((i < 0n)) {
    return cons(dm, chg);
  } else {
    const r = xaAirOptLDmBackInst(al_vec_ref(insts, i), valtbl, dm, chg);
    return xaAirOptLDmBackInsts(insts, al_wrap((i - 1n)), valtbl, head(r), tail(r));
  }
}

/** Backward pass over blocks `b` down to `0`; returns `(dm . changed)`. */
// local
function xaAirOptLDmBackBlks(blocks: unknown, b: unknown, valtbl: unknown, dm: unknown, chg: unknown): unknown {
  if ((b < 0n)) {
    return cons(dm, chg);
  } else {
    const blk = al_vec_ref(blocks, b);
    const tm = xaAirBlkTerm(blk);
    const r1 = ((tm === null) ? cons(dm, chg) : xaAirOptLDmMarkOps(xaAirTermArgs(tm), sym("all"), dm, chg));
    const insts = xaAirBlkInsts(blk);
    const r2 = xaAirOptLDmBackInsts(insts, al_wrap((al_len(insts) - 1n)), valtbl, head(r1), tail(r1));
    return xaAirOptLDmBackBlks(blocks, al_wrap((b - 1n)), valtbl, head(r2), tail(r2));
  }
}

/** Run backward demand propagation to fixpoint (up to `left` sweeps); returns converged map or nil if unconverged. */
// local
function xaAirOptLDmBackFix(blocks: unknown, nb: unknown, valtbl: unknown, dm: unknown, left: unknown): unknown {
  if ((left <= 0n)) {
    return null;
  } else {
    const r = xaAirOptLDmBackBlks(blocks, al_wrap((nb - 1n)), valtbl, dm, null);
    if ((tail(r) === null)) {
      return head(r);
    } else {
      return xaAirOptLDmBackFix(blocks, nb, valtbl, head(r), al_wrap((left - 1n)));
    }
  }
}

/**
 * Find the FIRST redundant `(= (v i64) (l.and x (i M)))` in `insts[i..n-1]`; returns `(cons vnm x-op)` or nil.
 * Committing one mask removal per sweep and recomputing `lzm`/`dm` prevents simultaneous removals from invalidating each other.
 */
// local
function xaAirOptLDmFindOneInsts(insts: unknown, i: unknown, n: unknown, lzm: unknown, dm: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(insts, i);
    const dsts = xaAirInstDsts(ins);
    const op0 = xaAirInstOp(ins);
    const op = (stringp(op0) ? op0 : al_str(op0));
    const args = xaAirInstArgs(ins);
    if ((al_equal(op, "l.and") &&
      pairp(dsts) &&
      (tail(dsts) === null) &&
      al_equal(al_str(xaAirVDstType(head(dsts))), "i64") &&
      pairp(args) &&
      pairp(tail(args)) &&
      al_eq(xaAirVOpTag(nth(0n, args)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i")))) {
      const vnm = xaAirVDstName(head(dsts));
      const m = xaAirVOpArg1(nth(1n, args));
      const d = (dm.get(vnm) ?? null);
      if ((al_truthy(xaAirOptLDmFxP(m)) &&
        (m > 0n) &&
        (m < xaAirOptLDmLim()) &&
        numberp(d) &&
        (d > 0n) &&
        (d < xaAirOptLDmLim()))) {
        const cleared = al_wrap((d - (d & m)));
        const lzx = xaAirOptLDmOpLz(nth(0n, args), lzm);
        if (((cleared & lzx) === cleared)) {
          return cons(vnm, nth(0n, args));
        } else {
          return xaAirOptLDmFindOneInsts(insts, al_wrap((i + 1n)), n, lzm, dm);
        }
      } else {
        return xaAirOptLDmFindOneInsts(insts, al_wrap((i + 1n)), n, lzm, dm);
      }
    } else {
      return xaAirOptLDmFindOneInsts(insts, al_wrap((i + 1n)), n, lzm, dm);
    }
  }
}

/** Find the FIRST redundant mask across blocks `b..nb-1`; returns `(cons vnm x-op)` or nil. */
// local
function xaAirOptLDmFindOneBlks(blocks: unknown, b: unknown, nb: unknown, lzm: unknown, dm: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    const hit = xaAirOptLDmFindOneInsts(insts, 0n, al_len(insts), lzm, dm);
    if ((!(hit === null))) {
      return hit;
    } else {
      return xaAirOptLDmFindOneBlks(blocks, al_wrap((b + 1n)), nb, lzm, dm);
    }
  }
}

/** Drop the single dead `(= (vnm ...) ...)` definition across blocks `b..nb-1` immediately after substituting `vnm -> x`. */
// local
function xaAirOptLDmDropDefInsts(insts: unknown, i: unknown, n: unknown, vnm: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const ins = al_vec_ref(insts, i);
    const dsts = xaAirInstDsts(ins);
    const matchP = (pairp(dsts) && (al_bool((tail(dsts) === null)) && al_equal(xaAirVDstName(head(dsts)), vnm)));
    return xaAirOptLDmDropDefInsts(insts, al_wrap((i + 1n)), n, vnm, (al_truthy(matchP) ? acc : cons(ins, acc)));
  }
}

// local
function xaAirOptLDmDropDefBlks(blocks: unknown, b: unknown, nb: unknown, vnm: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blocks, b);
    const ni = xaAirOptLDmDropDefInsts(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), vnm, null);
    return xaAirOptLDmDropDefBlks(blocks, al_wrap((b + 1n)), nb, vnm, cons(
      xaAirMkBlk(
        xaAirBlkId(blk),
        xaAirBlkName(blk),
        xaAirBlkParams(blk),
        ni,
        xaAirBlkTerm(blk),
        xaAirBlkAttrs(blk)
      ),
      acc
    ));
  }
}

/** Iterate single-mask removals up to `rem` sweeps, recomputing `lzm` and `dm` fresh after every removal. */
// local
function xaAirOptLDmElimIter(blocks: unknown, nb: unknown, blkidx: unknown, vt: unknown, rem: unknown, chg: unknown): unknown {
  if ((rem <= 0n)) {
    return cons(blocks, chg);
  } else {
    const lzm = xaAirOptLDmLzBlks(blocks, 0n, nb, blkidx, vt, new Map());
    const dm1 = xaAirOptLDmBackFix(blocks, nb, vt, new Map(), 8n);
    const hit = ((dm1 === null) ? null : xaAirOptLDmFindOneBlks(blocks, 0n, nb, lzm, dm1));
    if ((hit === null)) {
      return cons(blocks, chg);
    } else {
      const rep = mapPut(new Map(), head(hit), tail(hit));
      const b1 = xaAirOptLSlApplySm(blocks, 0n, nb, rep, null);
      const b2 = xaAirOptLDmDropDefBlks(b1, 0n, nb, head(hit), null);
      return xaAirOptLDmElimIter(b2, nb, blkidx, vt, al_wrap((rem - 1n)), true);
    }
  }
}

/** Stamp `(attr tag0 t)` onto any `(l.fix.word x)` lacking `tag0` whose input `x` has proven `lz >= 7` in `lzm`. */
// local
function xaAirOptLDmTag0Insts(insts: unknown, i: unknown, n: unknown, lzm: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return cons((al_truthy(chg) ? xaAirListToVec(reverse(acc)) : insts), chg);
  } else {
    const ins = al_vec_ref(insts, i);
    const op0 = xaAirInstOp(ins);
    const op = (stringp(op0) ? op0 : al_str(op0));
    const args = xaAirInstArgs(ins);
    const at = xaAirInstAttrs(ins);
    const addT0 = (
      al_equal(op, "l.fix.word") &&
      (
        pairp(args) &&
        (
          al_bool((!(al_truthy(xaAirVHasAttrP(at, "tag0"))))) &&
          al_bool(((xaAirOptLDmOpLz(head(args), lzm) & 7n) === 7n))
        )
      )
    );
    const nins = (
      al_truthy(addT0)
        ? xaAirMkInst(
          xaAirInstDsts(ins),
          op0,
          args,
          xaAirInstFacts(ins),
          xaAirInstSrc(ins),
          cons(["tag0", true], at)
        )
        : ins
    );
    return xaAirOptLDmTag0Insts(insts, al_wrap((i + 1n)), n, lzm, cons(nins, acc), (al_truthy(chg) ? chg : addT0));
  }
}

/** Apply `xa-air-opt-l-dm-tag0-insts` across blocks `b..nb-1`; returns `(blocks1 . changed)`. */
// local
function xaAirOptLDmTag0Blks(blocks: unknown, b: unknown, nb: unknown, lzm: unknown, acc: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return cons((al_truthy(chg) ? xaAirListToVec(reverse(acc)) : blocks), chg);
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const r = xaAirOptLDmTag0Insts(insts, 0n, al_len(insts), lzm, null, null);
    const nblk = (
      al_truthy(tail(r))
        ? xaAirMkBlk(
          xaAirBlkId(blk),
          xaAirBlkName(blk),
          xaAirBlkParams(blk),
          head(r),
          xaAirBlkTerm(blk),
          xaAirBlkAttrs(blk)
        )
        : blk
    );
    return xaAirOptLDmTag0Blks(blocks, al_wrap((b + 1n)), nb, lzm, cons(nblk, acc), (al_truthy(chg) ? chg : tail(r)));
  }
}

/**
 * Public AIR-L pass: eliminate `i64` `l.and x (i M)` masks one-at-a-time with fresh demand/known-zero recomputation,
 * then compute fresh `lzm` on the rewritten IR before re-stamping proven `(attr tag0 t)` on `l.fix.word`.
 */
export function xaAirOptLDemandedMaskFn(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  if ((nb <= 0n)) {
    return fn;
  } else {
    const vt = xaAirFnValtbl(fn);
    const bi = xaAirFnBlkidx(fn);
    const er = xaAirOptLDmElimIter(blocks, nb, bi, vt, 64n, null);
    const b1 = head(er);
    const lzmFinal = xaAirOptLDmLzBlks(b1, 0n, nb, bi, vt, new Map());
    const t0r = xaAirOptLDmTag0Blks(b1, 0n, nb, lzmFinal, null, null);
    if (((tail(er) === null) && (tail(t0r) === null))) {
      return fn;
    } else {
      return xaAirOptDceFn(xaAirOptRebuildFnBi(fn, head(t0r), bi));
    }
  }
}

/**
 * Check if block `blk` is a pure 3-inst fixnum type-guard (`l.val.bits p; l.and 7; l.eq 0; br c next trap`).
 * Returns `(list pnm next-id bits-inst m1-nm c2-nm)` or nil.
 */
export function xaAirOptLSlFixGuard(blk: unknown, blks: unknown, blkidx: unknown): unknown {
  const insts = xaAirBlkInsts(blk);
  const tm = xaAirBlkTerm(blk);
  if (((!(al_len(insts) === 3n)) ||
    (tm === null) ||
    al_truthy(xaAirOptTagsHasP(xaAirBlkAttrs(blk), "handler")) ||
    (!(al_equal(al_str(xaAirTermOp(tm)), "br"))))) {
    return null;
  } else {
    const i0 = al_vec_ref(insts, 0n);
    const i1 = al_vec_ref(insts, 1n);
    const i2 = al_vec_ref(insts, 2n);
    const targs = xaAirTermArgs(tm);
    if ((al_equal(al_str(xaAirInstOp(i0)), "l.val.bits") &&
      al_equal(al_str(xaAirInstOp(i1)), "l.and") &&
      al_equal(al_str(xaAirInstOp(i2)), "l.eq") &&
      (xaListLen(targs) === 3n) &&
      al_eq(xaAirVOpTag(nth(1n, targs)), sym("blk-ref")) &&
      (nth(2n, nth(1n, targs)) === null) &&
      al_eq(xaAirVOpTag(nth(2n, targs)), sym("blk-ref")) &&
      (nth(2n, nth(2n, targs)) === null) &&
      pairp(xaAirInstArgs(i0)) &&
      al_eq(xaAirVOpTag(head(xaAirInstArgs(i0))), sym("var")))) {
      const b0 = xaAirVDstName(head(xaAirInstDsts(i0)));
      const a1 = xaAirInstArgs(i1);
      const m1 = xaAirVDstName(head(xaAirInstDsts(i1)));
      const a2 = xaAirInstArgs(i2);
      const c2 = xaAirVDstName(head(xaAirInstDsts(i2)));
      const tid = (blkidx.get(nth(1n, nth(1n, targs))) ?? null);
      const fid = (blkidx.get(nth(1n, nth(2n, targs))) ?? null);
      if ((pairp(a1) &&
        pairp(tail(a1)) &&
        al_equal(nth(0n, a1), [sym("var"), b0]) &&
        al_equal(nth(1n, a1), [sym("imm-i"), 7n]) &&
        pairp(a2) &&
        pairp(tail(a2)) &&
        al_equal(nth(0n, a2), [sym("var"), m1]) &&
        al_equal(nth(1n, a2), [sym("imm-i"), 0n]) &&
        al_equal(nth(0n, targs), [sym("var"), c2]) &&
        numberp(tid) &&
        numberp(fid) &&
        al_truthy((() => {
          const fb = al_vec_ref(blks, fid);
          const ft = xaAirBlkTerm(fb);
          return (
            al_bool((al_len(xaAirBlkInsts(fb)) === 0n)) &&
            (al_bool((!(ft === null))) && al_equal(al_str(xaAirTermOp(ft)), "trap"))
          );
        })()))) {
        return [xaAirVOpArg1(head(xaAirInstArgs(i0))), tid, i0, m1, c2];
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** True when none of the dropped peeled-guard temporary SSA names in `drops` are referenced by `insts` or `rv`. */
// local
function xaAirOptLSlDropsUnusedP(drops: unknown, insts: unknown, rv: unknown): unknown {
  if ((drops === null)) {
    return true;
  } else if ((al_truthy(xaAirOptLIcOpsUseP([rv], head(drops))) ||
    al_truthy(xaAirOptLIcVecUsesP(insts, 0n, al_len(insts), head(drops))))) {
    return null;
  } else {
    return xaAirOptLSlDropsUnusedP(tail(drops), insts, rv);
  }
}

/**
 * Walk linear fixnum entry-guard blocks from `bid` to a single pure straight-line body block.
 * Returns `(list body-blk guarded-pnames-set hoisted-bits-insts-fwd)` or nil.
 */
// local
function xaAirOptLSlPeelGuards(bid: unknown, blks: unknown, blkidx: unknown, left: unknown, gpM: unknown, bitsAcc: unknown, drops: unknown): unknown {
  if ((left <= 0n)) {
    return null;
  } else {
    const blk = al_vec_ref(blks, bid);
    const rv = xaAirOptLIcRet1(blk);
    if ((!(rv === null))) {
      const insts = xaAirBlkInsts(blk);
      if (((al_len(insts) <= 280n) &&
        al_eq(xaAirVOpTag(rv), sym("var")) &&
        (!(al_truthy(xaAirOptTagsHasP(xaAirBlkAttrs(blk), "handler")))) &&
        al_truthy(xaAirOptLIcArmOkP(insts, 0n, al_len(insts))) &&
        al_truthy(xaAirOptLSlDropsUnusedP(drops, insts, rv)))) {
        return [blk, gpM, reverse(bitsAcc)];
      } else {
        return null;
      }
    } else {
      const g = xaAirOptLSlFixGuard(blk, blks, blkidx);
      if ((g === null)) {
        return null;
      } else {
        return xaAirOptLSlPeelGuards(nth(1n, g), blks, blkidx, al_wrap((left - 1n)), mapPut(gpM, nth(0n, g), true), cons(nth(2n, g), bitsAcc), cons(nth(3n, g), cons(nth(4n, g), drops)));
      }
    }
  }
}

/**
 * True when fact list `fs` contains only `"fix"` and/or `("range" lo hi)` facts (never var-referencing facts like `len-of`).
 * Allow `"fix"`, `(range lo hi)`, `(len-is K)`, and `(kind T)` facts on loop-splice candidates.
 */
// local
function xaAirOptLSlFactsOkP(fs: unknown): unknown {
  if ((fs === null)) {
    return true;
  } else if (al_equal(al_str(head(fs)), "fix")) {
    return xaAirOptLSlFactsOkP(tail(fs));
  } else if ((pairp(head(fs)) &&
    al_equal(al_str(head(head(fs))), "range") &&
    pairp(tail(head(fs))) &&
    pairp(tail(tail(head(fs)))) &&
    numberp(nth(1n, head(fs))) &&
    numberp(nth(2n, head(fs))))) {
    return xaAirOptLSlFactsOkP(tail(fs));
  } else if ((pairp(head(fs)) &&
    al_equal(al_str(head(head(fs))), "len-is") &&
    pairp(tail(head(fs))) &&
    (tail(tail(head(fs))) === null) &&
    numberp(nth(1n, head(fs))))) {
    return xaAirOptLSlFactsOkP(tail(fs));
  } else if ((pairp(head(fs)) &&
    al_equal(al_str(head(head(fs))), "kind") &&
    pairp(tail(head(fs))) &&
    (tail(tail(head(fs))) === null))) {
    return xaAirOptLSlFactsOkP(tail(fs));
  } else {
    return null;
  }
}

/** Seed `gp-m` with every parameter in `ps` that carries `"fix"`, returning `'reject` on any non-fix/non-range fact. */
// local
function xaAirOptLSlSeedParamFix(ps: unknown, gpM: unknown): unknown {
  if ((ps === null)) {
    return gpM;
  } else {
    const p = head(ps);
    const fs = xaAirVParamFacts(p);
    if ((fs === null)) {
      return xaAirOptLSlSeedParamFix(tail(ps), gpM);
    } else if (al_truthy(xaAirOptLSlFactsOkP(fs))) {
      return xaAirOptLSlSeedParamFix(tail(ps), (al_truthy(xaAirVHasFactP(fs, "fix")) ? mapPut(gpM, xaAirVParamName(p), true) : gpM));
    } else {
      return sym("reject");
    }
  }
}

/** True when every parameter in `ps` carries only plain, `(fix)`, or `(range lo hi)` facts. */
// local
function xaAirOptLSlParamsFixOnlyP(ps: unknown): unknown {
  return al_bool((!(al_eq(xaAirOptLSlSeedParamFix(ps, new Map()), sym("reject")))));
}

/** Collect `l.fix.word` and fixnum `h.const` definitions across `insts[i..n-1]` into `gp`. */
// local
function xaAirOptLSlFixInsts(insts: unknown, i: unknown, n: unknown, gp: unknown): unknown {
  if ((i >= n)) {
    return gp;
  } else {
    const ins = al_vec_ref(insts, i);
    const op0 = xaAirInstOp(ins);
    const op = (stringp(op0) ? op0 : al_str(op0));
    const dsts = xaAirInstDsts(ins);
    const args = xaAirInstArgs(ins);
    const d0 = ((pairp(dsts) && (tail(dsts) === null)) ? head(dsts) : null);
    const dnm = ((d0 === null) ? null : xaAirVDstName(d0));
    const isFx = (
      stringp(dnm)
        ? (
          al_equal(op, "l.fix.word")
            ? true
            : (
              al_equal(op, "h.const")
                ? (
                  pairp(args)
                    ? (
                      al_eq(xaAirVOpTag(head(args)), sym("imm-i"))
                        ? (numberp(xaAirVOpArg1(head(args))) ? xaAirLFixnumFits(xaAirVOpArg1(head(args))) : null)
                        : null
                    )
                    : null
                )
                : null
            )
        )
        : null
    );
    return xaAirOptLSlFixInsts(insts, al_wrap((i + 1n)), n, (al_truthy(isFx) ? mapPut(gp, dnm, true) : gp));
  }
}

/** Collect `l.fix.word` and fixnum `h.const` definitions across `blks[b..nb-1]` into `gp`. */
// local
function xaAirOptLSlFixBlks(blks: unknown, b: unknown, nb: unknown, gp: unknown): unknown {
  if ((b >= nb)) {
    return gp;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blks, b));
    return xaAirOptLSlFixBlks(blks, al_wrap((b + 1n)), nb, xaAirOptLSlFixInsts(insts, 0n, al_len(insts), gp));
  }
}

/** Candidate descriptor `(list fn body-blk gp-m bits-insts)` for a straight-line pure helper, or nil. */
// local
function xaAirOptLSlCandDesc(fn: unknown): unknown {
  const blks = xaAirFnBlocks(fn);
  const nb = al_len(blks);
  const vt = xaAirFnValtbl(fn);
  if (((nb <= 0n) ||
    (!mapp(xaAirFnBlkidx(fn))) ||
    (!mapp(vt)) ||
    (!(al_equal(xaAirFnCaps(fn), 0n))) ||
    al_truthy(xaAirOptHInlineFnForbiddenAttrP(fn)) ||
    (!(al_truthy(xaAirOptHInlineParamsOkP(xaAirFnParams(fn), vt)))) ||
    (!(xaListLen(xaAirFnRets(fn)) === 1n)))) {
    return null;
  } else {
    const ep = xaAirBlkParams(al_vec_ref(blks, 0n));
    const bps = ((ep === null) ? xaAirFnParams(fn) : ep);
    const gp0 = xaAirOptLSlSeedParamFix(bps, new Map());
    if (al_eq(gp0, sym("reject"))) {
      return null;
    } else {
      const r = xaAirOptLSlPeelGuards(0n, blks, xaAirFnBlkidx(fn), 8n, gp0, null, null);
      if ((r === null)) {
        return null;
      } else {
        return [fn, nth(0n, r), nth(1n, r), nth(2n, r)];
      }
    }
  }
}

/** Index pure straight-line helpers (incl. guarded `ffi-export` helpers) by function name. */
// local
function xaAirOptLSlCollect(fns: unknown, m: unknown): unknown {
  if ((fns === null)) {
    return m;
  } else {
    const d = xaAirOptLSlCandDesc(head(fns));
    return xaAirOptLSlCollect(tail(fns), ((d === null) ? m : mapPut(m, al_str(xaAirFnName(head(fns))), d)));
  }
}

/** Check that every caller argument's type in `caller-vt` matches its corresponding callee parameter type. */
// local
function xaAirOptLSlArgsTyOkP(ps: unknown, args: unknown, callerVt: unknown): unknown {
  if (((ps === null) && (args === null))) {
    return true;
  } else if (((ps === null) || (args === null))) {
    return null;
  } else {
    const aty = xaAirVOpType(head(args), callerVt);
    if (((!(aty === null)) && al_equal(al_str(aty), al_str(xaAirVParamType(head(ps)))))) {
      return xaAirOptLSlArgsTyOkP(tail(ps), tail(args), callerVt);
    } else {
      return null;
    }
  }
}

/** Walk linear single-pred entry fixnum guards of a caller function to collect entry-proved fixnum params. */
// local
function xaAirOptLSlEntryFixWalk(bid: unknown, blks: unknown, blkidx: unknown, ic: unknown, seen: unknown, left: unknown, fm: unknown): unknown {
  if (((left <= 0n) || seen.has(bid))) {
    return fm;
  } else {
    const g = xaAirOptLSlFixGuard(al_vec_ref(blks, bid), blks, blkidx);
    if ((g === null)) {
      return fm;
    } else {
      const nid = nth(1n, g);
      if (((nid === 0n) || (!((ic.get(nid) ?? null) === 1n)))) {
        return fm;
      } else {
        return xaAirOptLSlEntryFixWalk(nid, blks, blkidx, ic, mapPut(seen, bid, true), al_wrap((left - 1n)), mapPut(fm, nth(0n, g), true));
      }
    }
  }
}

/** Collect vars in `insts[i..n-1]` statically known to hold tagged fixnums (`l.fix.word`, integer `h.const`, or `l.select`). */
// local
function xaAirOptLSlInstsFix(insts: unknown, i: unknown, n: unknown, fm: unknown): unknown {
  if ((i >= n)) {
    return fm;
  } else {
    const ins = al_vec_ref(insts, i);
    const dsts = xaAirInstDsts(ins);
    if ((!(pairp(dsts) && (tail(dsts) === null)))) {
      return xaAirOptLSlInstsFix(insts, al_wrap((i + 1n)), n, fm);
    } else {
      const dn = xaAirVDstName(head(dsts));
      const op0 = xaAirInstOp(ins);
      const op = (stringp(op0) ? op0 : al_str(op0));
      const args = xaAirInstArgs(ins);
      const isFx = (al_equal(op, "l.fix.word") ? true : ((al_equal(op, "h.const") &&
        pairp(args) &&
        al_eq(xaAirVOpTag(head(args)), sym("imm-i")) &&
        al_truthy((() => {
          const k = xaAirVOpArg1(head(args));
          return (
            numberp(k) &&
            (
              al_bool((!f64p(k))) &&
              (al_bool((k >= -1152921504606846976n)) && al_bool((k <= 1152921504606846975n)))
            )
          );
        })())) ? true : ((al_equal(op, "l.select") &&
        (xaListLen(args) === 3n) &&
        al_eq(xaAirVOpTag(nth(1n, args)), sym("var")) &&
        fm.has(xaAirVOpArg1(nth(1n, args))) &&
        al_eq(xaAirVOpTag(nth(2n, args)), sym("var")) &&
        fm.has(xaAirVOpArg1(nth(2n, args)))) ? true : null)));
      return xaAirOptLSlInstsFix(insts, al_wrap((i + 1n)), n, (al_truthy(isFx) ? mapPut(fm, dn, true) : fm));
    }
  }
}

/** Sweep all blocks `b..nb-1` to collect known-fixnum SSA vars into `fm`. */
// local
function xaAirOptLSlBlksFix(blks: unknown, b: unknown, nb: unknown, fm: unknown): unknown {
  if ((b >= nb)) {
    return fm;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blks, b));
    return xaAirOptLSlBlksFix(blks, al_wrap((b + 1n)), nb, xaAirOptLSlInstsFix(insts, 0n, al_len(insts), fm));
  }
}

/**
 * Build caller known-fixnum var map (entry-guarded params when no catch handler exists + `l.fix.word` + int `h.const` + `l.select`).
 * Note: `xa-air-opt-l-sl-fix-guard` requires every failure edge to be an empty 0-inst `(trap ...)` block with 0 successors,
 * and each peeled guard block has strictly 3 pure ALU ops (0 calls), so every call in `fn` is strictly dominated by all peeled guards.
 */
// local
function xaAirOptLSlCallerFixMap(fn: unknown, blks: unknown, nb: unknown): unknown {
  const bi = xaAirFnBlkidx(fn);
  const ic = xaAirOptLIcIncnts(blks, 0n, nb, bi, new Map());
  const __th_1 = (
    ((nb > 0n) && (!(al_truthy(xaAirOptHasHandlerP(blks, 0n, nb)))))
      ? xaAirOptLSlEntryFixWalk(0n, blks, bi, ic, new Map(), 8n, new Map())
      : new Map()
  );
  const __th_2 = xaAirOptLSlBlksFix(blks, 0n, nb, __th_1);
  return xaAirOptLSlBlksFix(blks, 0n, nb, __th_2);
}

/** Check that every guarded or `(fix)`-annotated parameter in `gp-m` receives a caller argument proven `fix` in `caller-vt` or `caller-fm`. */
// local
function xaAirOptLSlArgsFixP(ps: unknown, args: unknown, gpM: unknown, callerVt: unknown, callerFm: unknown): unknown {
  if (((ps === null) || (args === null))) {
    return true;
  } else if (gpM.has(xaAirVParamName(head(ps)))) {
    if ((al_eq(xaAirVOpTag(head(args)), sym("var")) &&
      al_truthy((() => {
        const an = xaAirVOpArg1(head(args));
        return (callerFm.has(an) ? true : xaAirVHasFactP(xaAirVValFacts(an, callerVt), "fix"));
      })()))) {
      return xaAirOptLSlArgsFixP(tail(ps), tail(args), gpM, callerVt, callerFm);
    } else {
      return null;
    }
  } else {
    return xaAirOptLSlArgsFixP(tail(ps), tail(args), gpM, callerVt, callerFm);
  }
}

/** Substitute one AIR operand through var-replacement map `sm` (var-name -> operand). */
// local
function xaAirOptLSlSubOp(o: unknown, sm: unknown): unknown {
  const tg = xaAirVOpTag(o);
  if (al_eq(tg, sym("var"))) {
    const h = (sm.get(xaAirVOpArg1(o)) ?? null);
    if ((h === null)) {
      return o;
    } else {
      return h;
    }
  } else if (al_eq(tg, sym("blk-ref"))) {
    return [sym("blk-ref"), nth(1n, o), xaAirOptLSlSubOps(nth(2n, o), sm, null)];
  } else if ((al_eq(tg, sym("sw-arm")) && pairp(nth(2n, o)) && al_eq(head(nth(2n, o)), sym("blk-ref")))) {
    const br = nth(2n, o);
    return [sym("sw-arm"), nth(1n, o), [sym("blk-ref"), nth(1n, br), xaAirOptLSlSubOps(nth(2n, br), sm, null)]];
  } else {
    return o;
  }
}

/** Substitute an operand list through `sm`. */
// local
function xaAirOptLSlSubOps(ops: unknown, sm: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return reverse(acc);
  } else {
    return xaAirOptLSlSubOps(tail(ops), sm, cons(xaAirOptLSlSubOp(head(ops), sm), acc));
  }
}

/** Seed parameter substitution map `p_i -> arg_i`. */
// local
function xaAirOptLSlBindParams(ps: unknown, args: unknown, sm: unknown): unknown {
  if (((ps === null) || (args === null))) {
    return sm;
  } else {
    return xaAirOptLSlBindParams(tail(ps), tail(args), mapPut(sm, xaAirVParamName(head(ps)), head(args)));
  }
}

/** Splice renamed callee instructions `i..n-1` onto `acc`, extending local rename map `lm`. */
// local
function xaAirOptLSlSplice(cinsts: unknown, i: unknown, n: unknown, pfx: unknown, lm: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return cons(acc, lm);
  } else {
    const ins = al_vec_ref(cinsts, i);
    const d0 = head(xaAirInstDsts(ins));
    const onm = xaAirVDstName(d0);
    const nnm = (pfx + onm);
    const nargs = xaAirOptLSlSubOps(xaAirInstArgs(ins), lm, null);
    const nins = xaAirMkInst(
      [[nnm, xaAirVDstType(d0)]],
      xaAirInstOp(ins),
      nargs,
      xaAirInstFacts(ins),
      xaAirInstSrc(ins),
      xaAirInstAttrs(ins)
    );
    return xaAirOptLSlSplice(cinsts, al_wrap((i + 1n)), n, pfx, mapPut(lm, onm, [sym("var"), nnm]), cons(nins, acc));
  }
}

/** Splice renamed callee list instructions onto `acc`, extending local rename map `lm`. */
// local
function xaAirOptLSlSpliceList(xs: unknown, pfx: unknown, lm: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(acc, lm);
  } else {
    const ins = head(xs);
    const d0 = head(xaAirInstDsts(ins));
    const onm = xaAirVDstName(d0);
    const nnm = (pfx + onm);
    const nargs = xaAirOptLSlSubOps(xaAirInstArgs(ins), lm, null);
    const nins = xaAirMkInst(
      [[nnm, xaAirVDstType(d0)]],
      xaAirInstOp(ins),
      nargs,
      xaAirInstFacts(ins),
      xaAirInstSrc(ins),
      xaAirInstAttrs(ins)
    );
    return xaAirOptLSlSpliceList(tail(xs), pfx, mapPut(lm, onm, [sym("var"), nnm]), cons(nins, acc));
  }
}

/** True when no key in `ks` starts with string prefix `pfx`. */
// local
function xaAirOptLSlPfxFreeKeysP(ks: unknown, pfx: unknown, plen: unknown): unknown {
  if ((ks === null)) {
    return true;
  } else if (al_truthy((() => {
    const k = head(ks);
    return (stringp(k) ? ((al_len(k) >= plen) ? stringEqAt(k, 0n, pfx) : null) : null);
  })())) {
    return null;
  } else {
    return xaAirOptLSlPfxFreeKeysP(tail(ks), pfx, plen);
  }
}

/** Choose a fresh prefix `<base><k>_` guaranteed unused as a prefix of any SSA var or block label in `fn`. */
// local
function xaAirOptLSlFreshPfx(base: unknown, vks: unknown, bks: unknown, k: unknown): unknown {
  const pfx = (base + (al_str(k) + "_"));
  if ((al_truthy(xaAirOptLSlPfxFreeKeysP(vks, pfx, al_len(pfx))) &&
    al_truthy(xaAirOptLSlPfxFreeKeysP(bks, pfx, al_len(pfx))))) {
    return pfx;
  } else {
    return xaAirOptLSlFreshPfx(base, vks, bks, al_wrap((k + 1n)));
  }
}

/**
 * True when a direct `call`/`call.u` instruction has no attributes or ownership facts blocking AIR-L splicing
 * (a `(ret-guard "fix")` attr is allowed iff the callee's return value is independently proved `"fix"` at the splice site).
 */
// local
function xaAirOptLSlCallAttrsOkP(ins: unknown, callerVt: unknown): unknown {
  const attrs = xaAirInstAttrs(ins);
  const facts = xaAirInstFacts(ins);
  const rg = xaAirVGetAttr(attrs, "ret-guard");
  return (
    al_bool((!(al_truthy(xaAirVHasAttrP(attrs, "noinline"))))) &&
    (
      al_bool((!(al_truthy(xaAirVHasAttrP(attrs, "cap"))))) &&
      (
        al_bool((!(al_truthy(xaAirVHasAttrP(attrs, "caps"))))) &&
        (
          al_bool((!(al_truthy(xaAirVHasAttrP(attrs, "abi"))))) &&
          (
            al_bool((!(al_truthy(xaAirVHasAttrP(attrs, "handler"))))) &&
            (
              al_bool((!(al_truthy(xaAirVHasAttrP(attrs, "safepoint"))))) &&
              (
                (al_bool((rg === null)) || al_equal(tail(rg), "fix")) &&
                (
                  al_bool((!(al_truthy(xaAirVHasFactP(facts, "unique"))))) &&
                  (
                    al_bool((!(al_truthy(xaAirVHasFactP(facts, "consuming"))))) &&
                    al_bool((!(al_truthy(xaAirOptHInlineDstsUniqueP(xaAirInstDsts(ins), callerVt)))))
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

/** True when any parameter in `ps` carries declared AIR facts that caller arguments must cover. */
// local
function xaAirOptLSlParamsHaveFactsP(ps: unknown): unknown {
  if ((ps === null)) {
    return null;
  } else if ((!(xaAirVParamFacts(head(ps)) === null))) {
    return true;
  } else {
    return xaAirOptLSlParamsHaveFactsP(tail(ps));
  }
}

/** Tighten `[lo . hi]` range `r` of var `vn` using dominating single-pred branch bounds `(lo-m . hi-m)` in `dom-b`. */
// local
function xaAirOptLSlApplyDomB(vn: unknown, r: unknown, domB: unknown): unknown {
  if (((r === null) || (domB === null))) {
    return r;
  } else {
    const loM = head(domB);
    const hiM = tail(domB);
    const lo0 = head(r);
    const hi0 = tail(r);
    const lo1 = (
      loM.has(vn)
        ? (() => {
          const dl = (loM.get(vn) ?? null);
          if ((dl > lo0)) {
            return dl;
          } else {
            return lo0;
          }
        })()
        : lo0
    );
    const hi1 = (
      hiM.has(vn)
        ? (() => {
          const dh = (hiM.get(vn) ?? null);
          if ((dh < hi0)) {
            return dh;
          } else {
            return hi0;
          }
        })()
        : hi0
    );
    if ((lo1 <= hi1)) {
      return cons(lo1, hi1);
    } else {
      return r;
    }
  }
}

/** Extract proven `[lo . hi]` untagged fixnum range from a leaf `i64` bits operand (`l.val.bits` or `imm-i` mult-of-8). */
// local
function xaAirOptLSlBitsLeaf(opnd: unknown, valtbl: unknown, blocks: unknown, domB: unknown): unknown {
  const tg = xaAirVOpTag(opnd);
  if (al_eq(tg, sym("imm-i"))) {
    const k = xaAirVOpArg1(opnd);
    if ((numberp(k) && (!f64p(k)) && (al_mod(k, 8n) === 0n) && al_truthy(xaAirOptLAfS60P(k)))) {
      return cons(al_div(k, 8n), al_div(k, 8n));
    } else {
      return null;
    }
  } else if (al_eq(tg, sym("var"))) {
    const ve = xaAirVValEntry(xaAirVOpArg1(opnd), valtbl);
    const b = ((ve === null) ? -1n : nth(3n, ve));
    const idx = ((ve === null) ? -1n : nth(4n, ve));
    if ((!(numberp(b) && (b >= 0n) && numberp(idx) && (idx >= 0n)))) {
      return null;
    } else {
      const ins = al_vec_ref(xaAirBlkInsts(al_vec_ref(blocks, b)), idx);
      const op = al_str(xaAirInstOp(ins));
      const as = xaAirInstArgs(ins);
      if ((al_equal(op, "l.val.bits") && pairp(as) && al_eq(xaAirVOpTag(head(as)), sym("var")))) {
        const vn = xaAirVOpArg1(head(as));
        return xaAirOptLSlApplyDomB(vn, xaAirOptKbParamRng(xaAirVValFacts(vn, valtbl)), domB);
      } else {
        return null;
      }
    }
  } else {
    return null;
  }
}

/** Extract proven `[lo . hi]` untagged fixnum range from a leaf or `l.add`/`l.sub` of two leaf `i64` bits operands. */
// local
function xaAirOptLSlBitsRange(opnd: unknown, valtbl: unknown, blocks: unknown, domB: unknown): unknown {
  const r0 = xaAirOptLSlBitsLeaf(opnd, valtbl, blocks, domB);
  if (pairp(r0)) {
    return r0;
  } else if ((!(al_eq(xaAirVOpTag(opnd), sym("var"))))) {
    return null;
  } else {
    const ve = xaAirVValEntry(xaAirVOpArg1(opnd), valtbl);
    const b = ((ve === null) ? -1n : nth(3n, ve));
    const idx = ((ve === null) ? -1n : nth(4n, ve));
    if ((!(numberp(b) && (b >= 0n) && numberp(idx) && (idx >= 0n)))) {
      return null;
    } else {
      const ins = al_vec_ref(xaAirBlkInsts(al_vec_ref(blocks, b)), idx);
      const op = al_str(xaAirInstOp(ins));
      const as = xaAirInstArgs(ins);
      if (((al_equal(op, "l.add") || al_equal(op, "l.sub")) && (xaListLen(as) === 2n))) {
        const r1 = xaAirOptLSlBitsLeaf(nth(0n, as), valtbl, blocks, domB);
        const r2 = xaAirOptLSlBitsLeaf(nth(1n, as), valtbl, blocks, domB);
        if ((pairp(r1) && pairp(r2))) {
          const nlo = (al_equal(op, "l.add") ? (head(r1) + head(r2)) : (head(r1) - tail(r2)));
          const nhi = (al_equal(op, "l.add") ? (tail(r1) + tail(r2)) : (tail(r1) - head(r2)));
          if ((al_truthy(xaAirOptLAfS60P(nlo)) && al_truthy(xaAirOptLAfS60P(nhi)))) {
            return cons(nlo, nhi);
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
  }
}

/**
 * Extract proven `[lo . hi]` fixnum range from constant `h.const`/`imm-i`, `l.fix.word (l.and _ (i 8*m))`,
 * or `l.fix.word` of ranged `l.val.bits` / `l.add`/`l.sub` expression (tightened by `dom-b`), or nil.
 */
// local
function xaAirOptLSlArgRangeLeaf(a: unknown, valtbl: unknown, blocks: unknown, domB: unknown): unknown {
  if ((al_eq(xaAirVOpTag(a), sym("imm-i")) && al_truthy(xaAirOptLAfS60P(xaAirVOpArg1(a))))) {
    return cons(xaAirVOpArg1(a), xaAirVOpArg1(a));
  } else if (al_eq(xaAirVOpTag(a), sym("var"))) {
    const an = xaAirVOpArg1(a);
    const pr = xaAirOptLSlApplyDomB(an, xaAirOptKbParamRng(xaAirVValFacts(an, valtbl)), domB);
    if (pairp(pr)) {
      return pr;
    } else {
      const ve = xaAirVValEntry(an, valtbl);
      const b = ((ve === null) ? -1n : nth(3n, ve));
      const idx = ((ve === null) ? -1n : nth(4n, ve));
      if ((numberp(b) && (b >= 0n) && numberp(idx) && (idx >= 0n))) {
        const ins = al_vec_ref(xaAirBlkInsts(al_vec_ref(blocks, b)), idx);
        const op = al_str(xaAirInstOp(ins));
        const as = xaAirInstArgs(ins);
        if ((al_equal(op, "h.const") &&
          pairp(as) &&
          al_eq(xaAirVOpTag(head(as)), sym("imm-i")) &&
          al_truthy(xaAirOptLAfS60P(xaAirVOpArg1(head(as)))))) {
          return cons(xaAirVOpArg1(head(as)), xaAirVOpArg1(head(as)));
        } else if ((al_equal(op, "l.fix.word") && pairp(as) && al_eq(xaAirVOpTag(head(as)), sym("var")))) {
          const br = xaAirOptLSlBitsRange(head(as), valtbl, blocks, domB);
          if (pairp(br)) {
            return br;
          } else {
            const ve2 = xaAirVValEntry(xaAirVOpArg1(head(as)), valtbl);
            const b2 = ((ve2 === null) ? -1n : nth(3n, ve2));
            const i2 = ((ve2 === null) ? -1n : nth(4n, ve2));
            if ((numberp(b2) && (b2 >= 0n) && numberp(i2) && (i2 >= 0n))) {
              const in2 = al_vec_ref(xaAirBlkInsts(al_vec_ref(blocks, b2)), i2);
              const vi = (al_equal(al_str(xaAirInstOp(in2)), "l.and") ? xaAirOptLAfVarImm(xaAirInstArgs(in2)) : null);
              if (((!(vi === null)) && al_truthy(xaAirOptLAfU60P(tail(vi))) && (al_mod(tail(vi), 8n) === 0n))) {
                return cons(0n, al_div(tail(vi), 8n));
              } else {
                return null;
              }
            } else {
              return null;
            }
          }
        } else {
          return null;
        }
      } else {
        return null;
      }
    }
  } else {
    return null;
  }
}

/** Extend `xa-air-opt-l-sl-arg-range-leaf` by one `l.select` join (`min(lo1, lo2) .. max(hi1, hi2)`). */
// local
function xaAirOptLSlArgRangeDh(a: unknown, valtbl: unknown, blocks: unknown, domHi: unknown): unknown {
  const r0 = xaAirOptLSlArgRangeLeaf(a, valtbl, blocks, domHi);
  if ((!(r0 === null))) {
    return r0;
  } else if ((!(al_eq(xaAirVOpTag(a), sym("var"))))) {
    return null;
  } else {
    const ve = xaAirVValEntry(xaAirVOpArg1(a), valtbl);
    const b = ((ve === null) ? -1n : nth(3n, ve));
    const idx = ((ve === null) ? -1n : nth(4n, ve));
    if ((!(numberp(b) && (b >= 0n) && numberp(idx) && (idx >= 0n)))) {
      return null;
    } else {
      const ins = al_vec_ref(xaAirBlkInsts(al_vec_ref(blocks, b)), idx);
      const as = xaAirInstArgs(ins);
      if ((al_equal(al_str(xaAirInstOp(ins)), "l.select") && (xaListLen(as) === 3n))) {
        const r1 = xaAirOptLSlArgRangeLeaf(nth(1n, as), valtbl, blocks, domHi);
        const r2 = xaAirOptLSlArgRangeLeaf(nth(2n, as), valtbl, blocks, domHi);
        if (((!(r1 === null)) && (!(r2 === null)))) {
          return cons(((head(r1) < head(r2)) ? head(r1) : head(r2)), ((tail(r1) > tail(r2)) ? tail(r1) : tail(r2)));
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
function xaAirOptLSlArgRange(a: unknown, valtbl: unknown, blocks: unknown): unknown {
  return xaAirOptLSlArgRangeDh(a, valtbl, blocks, null);
}

/** True when every fact in `need` is covered by `caller-fm` (`"fix"`), proven range `cr` (`(range lo hi)`/`"fix"`), or `caller-vt`. */
// local
function xaAirOptLSlNeedCoveredP(need: unknown, a: unknown, bp: unknown, callerVt: unknown, callerBlks: unknown, callerFm: unknown, cr: unknown): unknown {
  if ((need === null)) {
    return true;
  } else {
    const f = head(need);
    if (((al_equal(f, "fix") &&
        ((!(cr === null)) || (al_eq(xaAirVOpTag(a), sym("var")) && callerFm.has(xaAirVOpArg1(a))))) ||
      ((!(cr === null)) &&
        pairp(f) &&
        al_equal(al_str(head(f)), "range") &&
        (xaListLen(f) === 3n) &&
        numberp(nth(1n, f)) &&
        numberp(nth(2n, f)) &&
        (head(cr) >= nth(1n, f)) &&
        (tail(cr) <= nth(2n, f))) ||
      (al_eq(xaAirVOpTag(a), sym("var")) &&
        al_truthy(xaAirOptLicmFactsSubP([f], xaAirVValFacts(xaAirVOpArg1(a), callerVt)))))) {
      return xaAirOptLSlNeedCoveredP(tail(need), a, bp, callerVt, callerBlks, callerFm, cr);
    } else {
      return null;
    }
  }
}

/** Verify caller arguments cover callee parameter facts (with optional dominating-guard `dom-hi` range tightening). */
// local
function xaAirOptLSlArgsFactsOkDh(cargs: unknown, bps: unknown, callerVt: unknown, callerBlks: unknown, callerFm: unknown, domHi: unknown): unknown {
  if (((cargs === null) || (bps === null))) {
    return (al_bool((cargs === null)) && al_bool((bps === null)));
  } else {
    const a = head(cargs);
    const bp = head(bps);
    const need = xaAirVParamFacts(bp);
    const aty = xaAirVOpType(a, callerVt);
    const pty = xaAirVParamType(bp);
    const cr = ((need === null) ? null : xaAirOptLSlArgRangeDh(a, callerVt, callerBlks, domHi));
    if (((!(aty === null)) &&
      al_truthy(xaAirTypeEqP(aty, pty)) &&
      ((need === null) ||
        al_truthy(xaAirOptLlArgsOkP([a], [bp], callerVt, callerBlks)) ||
        al_truthy(xaAirOptLSlNeedCoveredP(need, a, bp, callerVt, callerBlks, callerFm, cr))))) {
      return xaAirOptLSlArgsFactsOkDh(tail(cargs), tail(bps), callerVt, callerBlks, callerFm, domHi);
    } else {
      return null;
    }
  }
}

// local
function xaAirOptLSlArgsFactsOkP(cargs: unknown, bps: unknown, callerVt: unknown, callerBlks: unknown, callerFm: unknown): unknown {
  return xaAirOptLSlArgsFactsOkDh(cargs, bps, callerVt, callerBlks, callerFm, null);
}

/** Verify caller arguments cover callee parameter facts (when any parameter declares facts). */
// local
function xaAirOptLSlPfsOkP(bps: unknown, cargs: unknown, callerVt: unknown, callerBlks: unknown, callerFm: unknown): unknown {
  if ((!al_truthy(xaAirOptLSlParamsHaveFactsP(bps)))) {
    return true;
  } else {
    return xaAirOptLSlArgsFactsOkP(cargs, bps, callerVt, callerBlks, callerFm);
  }
}

/** True when `need` destination facts on a call are covered by the callee's return operand or its substituted caller var. */
// local
function xaAirOptLSlRetFactsOkP(need: unknown, rvCal: unknown, rvSub: unknown, callee: unknown, callerVt: unknown): unknown {
  const calleeVt = xaAirFnValtbl(callee);
  const cblks = xaAirFnBlocks(callee);
  if ((need === null)) {
    return true;
  } else if ((al_eq(xaAirVOpTag(rvCal), sym("var")) &&
    al_truthy(xaAirOptLSlNeedCoveredP(need, rvCal, null, calleeVt, cblks, xaAirOptLSlCallerFixMap(callee, cblks, al_len(cblks)), xaAirOptLSlArgRange(rvCal, calleeVt, cblks))))) {
    return true;
  } else if ((al_eq(xaAirVOpTag(rvSub), sym("var")) &&
    al_truthy(xaAirOptLicmFactsSubP(need, xaAirVValFacts(xaAirVOpArg1(rvSub), callerVt))))) {
    return true;
  } else {
    return null;
  }
}

/** Scan one block's instructions `i..n-1`, splicing calls to straight-line pure helpers in `cands`. */
// local
function xaAirOptLSlBlkInsts(insts: unknown, i: unknown, n: unknown, cands: unknown, selfNm: unknown, callerVt: unknown, callerBlks: unknown, callerFm: unknown, maxSz: unknown, pfx0: unknown, sm: unknown, cnt: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [xaAirListToVec(reverse(acc)), sm, cnt, chg, callerFm];
  } else {
    const ins = al_vec_ref(insts, i);
    const op0 = xaAirInstOp(ins);
    const op = (stringp(op0) ? op0 : al_str(op0));
    const dsts = xaAirInstDsts(ins);
    const args = xaAirInstArgs(ins);
    const calNm = (
      ((al_equal(op, "call") || al_equal(op, "call.u")) &&
        pairp(dsts) &&
        (tail(dsts) === null) &&
        pairp(args) &&
        al_truthy(xaAirOptLSlCallAttrsOkP(ins, callerVt)))
        ? xaAirVCalleeName(args)
        : null
    );
    const desc = ((stringp(calNm) && (!(al_equal(calNm, selfNm)))) ? (cands.get(calNm) ?? null) : null);
    const callee = ((desc === null) ? null : nth(0n, desc));
    const cargs = ((desc === null) ? null : xaAirOptLSlSubOps(tail(args), sm, null));
    const bps = (
      (desc === null)
        ? null
        : (() => {
          const cb0 = al_vec_ref(xaAirFnBlocks(callee), 0n);
          const ep = xaAirBlkParams(cb0);
          if ((ep === null)) {
            return xaAirFnParams(callee);
          } else {
            return ep;
          }
        })()
    );
    const bodyB = ((desc === null) ? null : nth(1n, desc));
    const rv0 = ((bodyB === null) ? null : xaAirOptLIcRet1(bodyB));
    const needF0 = xaAirInstFacts(ins);
    const needF = (
      ((!(xaAirVGetAttr(xaAirInstAttrs(ins), "ret-guard") === null)) &&
        (!(al_truthy(xaAirVHasFactP(needF0, "fix")))))
        ? cons("fix", needF0)
        : needF0
    );
    if (((!(desc === null)) &&
      (al_len(xaAirBlkInsts(nth(1n, desc))) <= maxSz) &&
      (xaListLen(cargs) === xaListLen(bps)) &&
      al_equal(al_str(xaAirVDstType(head(dsts))), al_str(head(xaAirFnRets(callee)))) &&
      al_truthy(xaAirOptLSlArgsTyOkP(bps, tail(args), callerVt)) &&
      al_truthy(xaAirOptLSlArgsFixP(bps, cargs, nth(2n, desc), callerVt, callerFm)) &&
      al_truthy(xaAirOptLSlPfsOkP(bps, cargs, callerVt, callerBlks, callerFm)) &&
      al_truthy(xaAirOptLSlRetFactsOkP(needF, rv0, xaAirOptLSlSubOp(rv0, xaAirOptLSlBindParams(bps, cargs, new Map())), callee, callerVt)))) {
      const lm0 = xaAirOptLSlBindParams(bps, cargs, new Map());
      const pfx = (pfx0 + (al_str(cnt) + "_"));
      const sp0 = xaAirOptLSlSpliceList(nth(3n, desc), pfx, lm0, acc);
      const sp = xaAirOptLSlSplice(xaAirBlkInsts(bodyB), 0n, al_len(xaAirBlkInsts(bodyB)), pfx, tail(sp0), head(sp0));
      const rv = xaAirOptLSlSubOp(rv0, tail(sp));
      if (al_eq(xaAirVOpTag(rv), sym("var"))) {
        const fm1 = (
          al_truthy(xaAirOptLSlRetFactsOkP(["fix"], rv0, xaAirOptLSlSubOp(rv0, lm0), callee, callerVt))
            ? mapPut(callerFm, xaAirVOpArg1(rv), true)
            : callerFm
        );
        return xaAirOptLSlBlkInsts(insts, al_wrap((i + 1n)), n, cands, selfNm, callerVt, callerBlks, fm1, maxSz, pfx0, mapPut(sm, xaAirVDstName(head(dsts)), rv), al_wrap((cnt + 1n)), head(sp), true);
      } else {
        const nins = (
          (al_len(sm) === 0n)
            ? ins
            : xaAirMkInst(
              dsts,
              op0,
              xaAirOptLSlSubOps(args, sm, null),
              needF0,
              xaAirInstSrc(ins),
              xaAirInstAttrs(ins)
            )
        );
        return xaAirOptLSlBlkInsts(insts, al_wrap((i + 1n)), n, cands, selfNm, callerVt, callerBlks, callerFm, maxSz, pfx0, sm, cnt, cons(nins, acc), chg);
      }
    } else {
      const nins = (
        (al_len(sm) === 0n)
          ? ins
          : xaAirMkInst(
            dsts,
            op0,
            xaAirOptLSlSubOps(args, sm, null),
            needF0,
            xaAirInstSrc(ins),
            xaAirInstAttrs(ins)
          )
      );
      return xaAirOptLSlBlkInsts(insts, al_wrap((i + 1n)), n, cands, selfNm, callerVt, callerBlks, callerFm, maxSz, pfx0, sm, cnt, cons(nins, acc), chg);
    }
  }
}

/** Apply accumulated substitution `sm` across all blocks of `fn` when any splice occurred. */
// local
function xaAirOptLSlApplySm(blocks: unknown, b: unknown, nb: unknown, sm: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const ni = al_len(insts);
    const ninsts = xaAirOptLSlApplyInsts(insts, 0n, ni, sm, null);
    const tm = xaAirBlkTerm(blk);
    const ntm = (
      (tm === null)
        ? null
        : xaAirMkTerm(
          xaAirTermOp(tm),
          xaAirOptLSlSubOps(xaAirTermArgs(tm), sm, null),
          xaAirTermSrc(tm),
          xaAirTermAttrs(tm)
        )
    );
    return xaAirOptLSlApplySm(blocks, al_wrap((b + 1n)), nb, sm, cons(
      xaAirMkBlk(xaAirBlkId(blk), xaAirBlkName(blk), xaAirBlkParams(blk), ninsts, ntm, xaAirBlkAttrs(blk)),
      acc
    ));
  }
}

/** Helper for `xa-air-opt-l-sl-apply-sm` over one block's instructions. */
// local
function xaAirOptLSlApplyInsts(insts: unknown, i: unknown, n: unknown, sm: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const ins = al_vec_ref(insts, i);
    return xaAirOptLSlApplyInsts(insts, al_wrap((i + 1n)), n, sm, cons(
      xaAirMkInst(
        xaAirInstDsts(ins),
        xaAirInstOp(ins),
        xaAirOptLSlSubOps(xaAirInstArgs(ins), sm, null),
        xaAirInstFacts(ins),
        xaAirInstSrc(ins),
        xaAirInstAttrs(ins)
      ),
      acc
    ));
  }
}

/** Inline a plain `tailcall`/`tailcall.u` terminator (no `ret-guard`/ABI/handler attrs) into `blk` if its callee is in `cands`. */
// local
function xaAirOptLSlTryTail(blk: unknown, cands: unknown, selfNm: unknown, callerVt: unknown, callerBlks: unknown, callerFm: unknown, maxSz: unknown, callerRet: unknown, pfx0: unknown, sm: unknown, cnt: unknown): unknown {
  const tm = xaAirBlkTerm(blk);
  const top = (
    (tm === null)
      ? ""
      : (() => {
        const o = xaAirTermOp(tm);
        if (stringp(o)) {
          return o;
        } else {
          return al_str(o);
        }
      })()
  );
  const targs = ((tm === null) ? null : xaAirTermArgs(tm));
  if ((!((al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) &&
    (xaAirTermAttrs(tm) === null) &&
    pairp(targs) &&
    stringp(callerRet)))) {
    return null;
  } else {
    const calNm = xaAirVCalleeName(targs);
    const desc = ((stringp(calNm) && (!(al_equal(calNm, selfNm)))) ? (cands.get(calNm) ?? null) : null);
    const callee = ((desc === null) ? null : nth(0n, desc));
    const cargs = ((desc === null) ? null : xaAirOptLSlSubOps(tail(targs), sm, null));
    const bps = (
      (desc === null)
        ? null
        : (() => {
          const cb0 = al_vec_ref(xaAirFnBlocks(callee), 0n);
          const ep = xaAirBlkParams(cb0);
          if ((ep === null)) {
            return xaAirFnParams(callee);
          } else {
            return ep;
          }
        })()
    );
    if (((!(desc === null)) &&
      (al_len(xaAirBlkInsts(nth(1n, desc))) <= maxSz) &&
      (xaListLen(cargs) === xaListLen(bps)) &&
      al_equal(callerRet, al_str(head(xaAirFnRets(callee)))) &&
      al_truthy(xaAirOptLSlArgsTyOkP(bps, tail(targs), callerVt)) &&
      al_truthy(xaAirOptLSlArgsFixP(bps, cargs, nth(2n, desc), callerVt, callerFm)) &&
      al_truthy(xaAirOptLSlPfsOkP(bps, cargs, callerVt, callerBlks, callerFm)))) {
      const bodyB = nth(1n, desc);
      const lm0 = xaAirOptLSlBindParams(bps, cargs, new Map());
      const pfx = (pfx0 + (al_str(cnt) + "_"));
      const curI = xaAirBlkInsts(blk);
      const acc0 = xaAirOptLIcPushVec(curI, 0n, al_len(curI), null);
      const sp0 = xaAirOptLSlSpliceList(nth(3n, desc), pfx, lm0, acc0);
      const sp = xaAirOptLSlSplice(xaAirBlkInsts(bodyB), 0n, al_len(xaAirBlkInsts(bodyB)), pfx, tail(sp0), head(sp0));
      const rv = xaAirOptLSlSubOp(xaAirOptLIcRet1(bodyB), tail(sp));
      const nblk = xaAirMkBlk(
        xaAirBlkId(blk),
        xaAirBlkName(blk),
        xaAirBlkParams(blk),
        xaAirListToVec(reverse(head(sp))),
        xaAirMkTerm("ret", [rv], xaAirTermSrc(tm), null),
        xaAirBlkAttrs(blk)
      );
      return [nblk, al_wrap((cnt + 1n)), true];
    } else {
      return null;
    }
  }
}

/** Transitively resolve variable substitution chain `sm` (so out-of-order block vectors `[entry, use, def]` never leave dangling deleted defs). */
// local
function xaAirOptLSlResOp(o: unknown, sm: unknown, left: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(o), sym("var"))))) {
    return o;
  } else {
    const h = (sm.get(xaAirVOpArg1(o)) ?? null);
    if ((h === null)) {
      return o;
    } else if ((left <= 0n)) {
      return null;
    } else {
      return xaAirOptLSlResOp(h, sm, al_wrap((left - 1n)));
    }
  }
}

/** Flatten `sm` so every mapped key resolves directly to its final non-deleted operand. */
// local
function xaAirOptLSlFlattenSm(ks: unknown, sm: unknown, lim: unknown, out: unknown): unknown {
  if ((ks === null)) {
    return out;
  } else {
    const rv = xaAirOptLSlResOp((sm.get(head(ks)) ?? null), sm, lim);
    if ((rv === null)) {
      return null;
    } else {
      return xaAirOptLSlFlattenSm(tail(ks), sm, lim, mapPut(out, head(ks), rv));
    }
  }
}

/** Inline straight-line pure-ALU helpers across one caller function, then run ifconv + algebraic + demanded-mask cleanup. */
// local
function xaAirOptLSlInlineFn(fn: unknown, cands: unknown): unknown {
  if (((!(al_truthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "loop-opt")))) ||
    (!mapp(xaAirFnValtbl(fn))) ||
    (!mapp(xaAirFnBlkidx(fn))))) {
    return fn;
  } else {
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    const selfNm = al_str(xaAirFnName(fn));
    const callerVt = xaAirFnValtbl(fn);
    const callerBi = xaAirFnBlkidx(fn);
    const callerFm = xaAirOptLSlCallerFixMap(fn, blks, nb);
    const maxSz = (al_truthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "wasm-compact")) ? 240n : 280n);
    const rets = xaAirFnRets(fn);
    const callerRet = ((pairp(rets) && (tail(rets) === null)) ? al_str(head(rets)) : null);
    const pfx0 = xaAirOptLSlFreshPfx("_sl", mapKeys(callerVt), mapKeys(callerBi), 0n);
    const r = xaAirOptLSlBlks(blks, 0n, nb, cands, selfNm, callerVt, callerFm, maxSz, callerRet, pfx0, new Map(), 0n, null, null);
    if ((nth(2n, r) === null)) {
      return fn;
    } else {
      const b1 = xaAirListToVec(reverse(nth(0n, r)));
      const sm0 = nth(1n, r);
      const smN = al_len(sm0);
      const sm1 = ((smN === 0n) ? sm0 : xaAirOptLSlFlattenSm(mapKeys(sm0), sm0, al_wrap((smN + 1n)), new Map()));
      if ((sm1 === null)) {
        return fn;
      } else {
        const b2 = ((smN === 0n) ? b1 : xaAirOptLSlApplySm(b1, 0n, nb, sm1, null));
        return xaAirOptLDemandedMaskFn(xaAirOptLAlgFoldFn(xaAirOptLIfconvFn(xaAirOptLFnCore(xaAirOptRebuildFnBi(fn, b2, callerBi)))));
      }
    }
  }
}

/** Loop over blocks `b..nb-1` splicing calls and tailcalls to straight-line pure helpers. */
// local
function xaAirOptLSlBlks(blks: unknown, b: unknown, nb: unknown, cands: unknown, selfNm: unknown, callerVt: unknown, callerFm: unknown, maxSz: unknown, callerRet: unknown, pfx0: unknown, sm: unknown, cnt: unknown, acc: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return [acc, sm, chg];
  } else {
    const blk = al_vec_ref(blks, b);
    const r = xaAirOptLSlBlkInsts(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), cands, selfNm, callerVt, blks, callerFm, maxSz, pfx0, sm, cnt, null, null);
    const nblk0 = xaAirMkBlk(
      xaAirBlkId(blk),
      xaAirBlkName(blk),
      xaAirBlkParams(blk),
      nth(0n, r),
      xaAirBlkTerm(blk),
      xaAirBlkAttrs(blk)
    );
    const tr = xaAirOptLSlTryTail(nblk0, cands, selfNm, callerVt, blks, nth(4n, r), maxSz, callerRet, pfx0, nth(1n, r), nth(2n, r));
    const nblk = ((tr === null) ? nblk0 : nth(0n, tr));
    const cnt1 = ((tr === null) ? nth(2n, r) : nth(1n, tr));
    const chg1 = (al_truthy(chg) ? chg : al_or(nth(3n, r), () => al_bool((!(tr === null)))));
    return xaAirOptLSlBlks(blks, al_wrap((b + 1n)), nb, cands, selfNm, callerVt, nth(4n, r), maxSz, callerRet, pfx0, nth(1n, r), cnt1, cons(nblk, acc), chg1);
  }
}

/** One sweep of straight-line pure-ALU helper inlining across `fns`; returns `(fns1 . changed)`. */
// local
function xaAirOptLSlModSweep(fns: unknown, cands: unknown, acc: unknown, chg: unknown): unknown {
  if ((fns === null)) {
    return cons(reverse(acc), chg);
  } else {
    const f0 = head(fns);
    const f1 = xaAirOptLSlInlineFn(f0, cands);
    return xaAirOptLSlModSweep(tail(fns), cands, cons(f1, acc), (al_truthy(chg) ? chg : al_bool((!(al_eq(f1, f0))))));
  }
}

/** True when AIR-L opcode string `op` is a safe `nogc` memory/FP/ALU op allowed inside spliced loops. */
// local
function xaAirOptLSlMemOpP(op: unknown): unknown {
  return (
    al_equal(op, "l.load") ||
    (
      al_equal(op, "l.loadx") ||
      (
        al_equal(op, "l.store") ||
        (
          al_equal(op, "l.storex") ||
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
                      al_equal(op, "l.ffloor") ||
                      (
                        al_equal(op, "l.fceil") ||
                        (
                          al_equal(op, "l.ftrunc") ||
                          (
                            al_equal(op, "l.fma") ||
                            (
                              al_equal(op, "l.fmsub") ||
                              (
                                al_equal(op, "l.fmin") ||
                                (
                                  al_equal(op, "l.fmax") ||
                                  (
                                    al_equal(op, "l.fcmp") ||
                                    (
                                      al_equal(op, "l.bitcast") ||
                                      (
                                        al_equal(op, "l.cvt.f64.i64") ||
                                        (
                                          al_equal(op, "l.cvt.i64.f64") ||
                                          (
                                            al_equal(op, "l.add.ovf") ||
                                            (al_equal(op, "l.sub.ovf") || (al_equal(op, "l.umulh") || al_equal(op, "l.mulh")))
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
 * Build unique-predecessor map `tid -> pred-bid` (or `-1` if multi-pred) for dominating-guard range tightening.
 * Sound because callers with handlers or catch/arena regions are rejected by `xa-air-opt-l-sl-tail-loop-fn`.
 */
// local
function xaAirOptLSlPredOps(ops: unknown, b: unknown, blkidx: unknown, pm: unknown): unknown {
  if ((ops === null)) {
    return pm;
  } else {
    const o = head(ops);
    const tg = xaAirVOpTag(o);
    if (al_eq(tg, sym("blk-ref"))) {
      const tid = (blkidx.get(nth(1n, o)) ?? null);
      return xaAirOptLSlPredOps(tail(ops), b, blkidx, ((tid === null) ? pm : mapPut(pm, tid, (pm.has(tid) ? -1n : b))));
    } else if ((al_eq(tg, sym("sw-arm")) && pairp(nth(2n, o)))) {
      return xaAirOptLSlPredOps(cons(nth(2n, o), tail(ops)), b, blkidx, pm);
    } else {
      return xaAirOptLSlPredOps(tail(ops), b, blkidx, pm);
    }
  }
}

/** Map each block ID in `blks[b..nb-1]` to its unique CFG predecessor block ID, or `-1` if multi-pred. */
// local
function xaAirOptLSlUniqPreds(blks: unknown, b: unknown, nb: unknown, blkidx: unknown, pm: unknown): unknown {
  if ((b >= nb)) {
    return pm;
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blks, b));
    return xaAirOptLSlUniqPreds(blks, al_wrap((b + 1n)), nb, blkidx, ((tm === null) ? pm : xaAirOptLSlPredOps(xaAirTermArgs(tm), b, blkidx, pm)));
  }
}

/** Extract `(list dir var-name bound)` (`'hi` or `'lo`) proved on the false edge of `br c other child`. */
// local
function xaAirOptLSlBrFalseBnd(pblk: unknown, childNm: unknown, blks: unknown, valtbl: unknown): unknown {
  const tm = xaAirBlkTerm(pblk);
  const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
  const ta = ((tm === null) ? null : xaAirTermArgs(tm));
  if ((!(al_equal(top, "br") &&
    (xaListLen(ta) === 3n) &&
    al_eq(xaAirVOpTag(nth(0n, ta)), sym("var")) &&
    al_eq(xaAirVOpTag(nth(2n, ta)), sym("blk-ref")) &&
    al_equal(al_str(nth(1n, nth(2n, ta))), childNm)))) {
    return null;
  } else {
    const ve = xaAirVValEntry(xaAirVOpArg1(nth(0n, ta)), valtbl);
    const cb = ((ve === null) ? -1n : nth(3n, ve));
    const ci = ((ve === null) ? -1n : nth(4n, ve));
    if ((!(numberp(cb) && (cb >= 0n) && numberp(ci) && (ci >= 0n)))) {
      return null;
    } else {
      const cins = al_vec_ref(xaAirBlkInsts(al_vec_ref(blks, cb)), ci);
      const cop = al_str(xaAirInstOp(cins));
      const cas = xaAirInstArgs(cins);
      if ((!((al_equal(cop, "l.gt") ||
          al_equal(cop, "l.ge") ||
          al_equal(cop, "l.eq") ||
          al_equal(cop, "l.lt") ||
          al_equal(cop, "l.le")) &&
        (xaListLen(cas) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, cas)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, cas)), sym("imm-i"))))) {
        return null;
      } else {
        const k = xaAirVOpArg1(nth(1n, cas));
        if ((!(al_truthy(xaAirOptLAfS60P(k)) && (al_mod(k, 8n) === 0n)))) {
          return null;
        } else {
          const ve2 = xaAirVValEntry(xaAirVOpArg1(nth(0n, cas)), valtbl);
          const b2 = ((ve2 === null) ? -1n : nth(3n, ve2));
          const i2 = ((ve2 === null) ? -1n : nth(4n, ve2));
          if ((!(numberp(b2) && (b2 >= 0n) && numberp(i2) && (i2 >= 0n)))) {
            return null;
          } else {
            const bi = al_vec_ref(xaAirBlkInsts(al_vec_ref(blks, b2)), i2);
            const bas = xaAirInstArgs(bi);
            if ((!(al_equal(al_str(xaAirInstOp(bi)), "l.val.bits") &&
              pairp(bas) &&
              al_eq(xaAirVOpTag(head(bas)), sym("var"))))) {
              return null;
            } else {
              const vn = xaAirVOpArg1(head(bas));
              const qk = al_div(k, 8n);
              if (al_equal(cop, "l.gt")) {
                return [sym("hi"), vn, qk];
              } else if (al_equal(cop, "l.ge")) {
                return [sym("hi"), vn, (qk - 1n)];
              } else if (al_equal(cop, "l.lt")) {
                return [sym("lo"), vn, qk];
              } else if (al_equal(cop, "l.le")) {
                return [sym("lo"), vn, (qk + 1n)];
              } else if (al_equal(cop, "l.eq")) {
                const pr = xaAirOptKbParamRng(xaAirVValFacts(vn, valtbl));
                if ((pairp(pr) && (head(pr) === qk))) {
                  return [sym("lo"), vn, (qk + 1n)];
                } else if ((pairp(pr) && (tail(pr) === qk))) {
                  return [sym("hi"), vn, (qk - 1n)];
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
  }
}

/** Walk up single-pred chain (up to `left` hops) from block `bid`, accumulating `(lo-m . hi-m)` dominating bounds. */
// local
function xaAirOptLSlDomHiWalk(bid: unknown, blks: unknown, upred: unknown, valtbl: unknown, left: unknown, bnds: unknown): unknown {
  if (((left <= 0n) || (bid <= 0n))) {
    return bnds;
  } else {
    const pb = (upred.get(bid) ?? null);
    if (((pb === null) || (pb < 0n))) {
      return bnds;
    } else {
      const h = xaAirOptLSlBrFalseBnd(al_vec_ref(blks, pb), al_str(xaAirBlkName(al_vec_ref(blks, bid))), blks, valtbl);
      const loM = head(bnds);
      const hiM = tail(bnds);
      const bnds1 = ((h === null) ? bnds : (al_eq(nth(0n, h), sym("hi")) ? (() => {
        const old = (hiM.get(nth(1n, h)) ?? null);
        return cons(loM, (((old === null) || (nth(2n, h) < old)) ? mapPut(hiM, nth(1n, h), nth(2n, h)) : hiM));
      })() : (() => {
        const old = (loM.get(nth(1n, h)) ?? null);
        return cons((((old === null) || (nth(2n, h) > old)) ? mapPut(loM, nth(1n, h), nth(2n, h)) : loM), hiM);
      })()));
      return xaAirOptLSlDomHiWalk(pb, blks, upred, valtbl, al_wrap((left - 1n)), bnds1);
    }
  }
}

/**
 * Verify all instructions in `insts[i..n-1]` are safe `nogc` ALU/mem/FP ops (or optional mutual call to `mut-cal`).
 * Returns `(cons ok-p mut-callee-name-or-nil)` where `mut-callee` is `'none` (no calls), a string (1 target), or `'bad`.
 */
// local
function xaAirOptLSlMemInstsOkP(insts: unknown, i: unknown, n: unknown, allowMutP: unknown, mutTgt: unknown): unknown {
  if ((i >= n)) {
    return cons(true, mutTgt);
  } else {
    const ins = al_vec_ref(insts, i);
    const op0 = xaAirInstOp(ins);
    const op = (stringp(op0) ? op0 : al_str(op0));
    if ((al_truthy(xaAirOptLIcOpOkP(op)) || al_truthy(xaAirOptLSlMemOpP(op)))) {
      return xaAirOptLSlMemInstsOkP(insts, al_wrap((i + 1n)), n, allowMutP, mutTgt);
    } else if ((al_truthy(allowMutP) &&
      (al_equal(op, "call") || al_equal(op, "call.u")) &&
      pairp(xaAirInstArgs(ins)))) {
      const cnm = xaAirVCalleeName(xaAirInstArgs(ins));
      if ((stringp(cnm) && (al_eq(mutTgt, sym("none")) || al_equal(mutTgt, cnm)))) {
        return xaAirOptLSlMemInstsOkP(insts, al_wrap((i + 1n)), n, allowMutP, cnm);
      } else {
        return cons(null, sym("bad"));
      }
    } else {
      return cons(null, sym("bad"));
    }
  }
}

/**
 * Verify all blocks `bi..nb-1` of a loop candidate contain only allowed ops, safe param facts, and valid terms.
 * Returns `(cons ok-p mut-tgt)` (`'none` = 0 calls; string = tail-only mutual call target).
 */
// local
function xaAirOptLSlLoopBlksOkP(blks: unknown, bi: unknown, nb: unknown, tot: unknown, maxIns: unknown, allowMemP: unknown, mutTgt: unknown): unknown {
  if ((bi >= nb)) {
    return cons(al_bool((tot <= maxIns)), mutTgt);
  } else {
    const blk = al_vec_ref(blks, bi);
    const insts = xaAirBlkInsts(blk);
    const ni = al_len(insts);
    const tm = xaAirBlkTerm(blk);
    const top = (
      (tm === null)
        ? ""
        : (() => {
          const o = xaAirTermOp(tm);
          if (stringp(o)) {
            return o;
          } else {
            return al_str(o);
          }
        })()
    );
    const targs = ((tm === null) ? null : xaAirTermArgs(tm));
    const tok = (
      (al_equal(top, "ret") && pairp(targs) && (tail(targs) === null))
        ? true
        : (
          (al_equal(top, "jump") &&
            pairp(targs) &&
            (tail(targs) === null) &&
            al_eq(xaAirVOpTag(head(targs)), sym("blk-ref")))
            ? true
            : (
              (al_equal(top, "br") &&
                (xaListLen(targs) === 3n) &&
                al_eq(xaAirVOpTag(nth(1n, targs)), sym("blk-ref")) &&
                al_eq(xaAirVOpTag(nth(2n, targs)), sym("blk-ref")))
                ? true
                : (
                  al_truthy(allowMemP)
                    ? al_or(xaAirOptNonuserTrapP(top, targs), () => al_equal(top, "unreachable"))
                    : null
                )
            )
        )
    );
    const ir = (
      al_truthy(allowMemP)
        ? xaAirOptLSlMemInstsOkP(insts, 0n, ni, true, mutTgt)
        : cons(xaAirOptLIcArmOkP(insts, 0n, ni), sym("none"))
    );
    if ((al_truthy(tok) &&
      al_truthy(head(ir)) &&
      al_truthy(xaAirOptLSlParamsFixOnlyP(xaAirBlkParams(blk))) &&
      al_truthy((() => {
        const ba = xaAirBlkAttrs(blk);
        return al_bool((!(al_truthy(xaAirOptTagsHasP(ba, "handler")) ||
          al_truthy(xaAirOptTagsHasP(ba, "lv-wfh")) ||
          al_truthy(xaAirOptTagsHasP(ba, "lv-wdisp")))));
      })()))) {
      return xaAirOptLSlLoopBlksOkP(blks, al_wrap((bi + 1n)), nb, al_wrap((tot + ni)), maxIns, allowMemP, tail(ir));
    } else {
      return cons(null, sym("bad"));
    }
  }
}

/** Increment call-site count for `nm` in `cm`. */
// local
function xaAirOptLSlCcInc(cm: unknown, nm: unknown): unknown {
  if ((!stringp(nm))) {
    return cm;
  } else {
    const v = (cm.get(nm) ?? null);
    return mapPut(cm, nm, ((v === null) ? 1n : al_wrap((v + 1n))));
  }
}

/** Count direct calls across `insts[i..n-1]`. */
// local
function xaAirOptLSlCcInsts(insts: unknown, i: unknown, n: unknown, cm: unknown): unknown {
  if ((i >= n)) {
    return cm;
  } else {
    const ins = al_vec_ref(insts, i);
    const op0 = xaAirInstOp(ins);
    const op = (stringp(op0) ? op0 : al_str(op0));
    const cm1 = (
      (al_equal(op, "call") || al_equal(op, "call.u"))
        ? xaAirOptLSlCcInc(cm, xaAirVCalleeName(xaAirInstArgs(ins)))
        : cm
    );
    return xaAirOptLSlCcInsts(insts, al_wrap((i + 1n)), n, cm1);
  }
}

/** Count direct calls and tailcalls across `blks[b..nb-1]`. */
// local
function xaAirOptLSlCcBlks(blks: unknown, b: unknown, nb: unknown, cm: unknown): unknown {
  if ((b >= nb)) {
    return cm;
  } else {
    const blk = al_vec_ref(blks, b);
    const insts = xaAirBlkInsts(blk);
    const cm1 = xaAirOptLSlCcInsts(insts, 0n, al_len(insts), cm);
    const tm = xaAirBlkTerm(blk);
    const top = (
      (tm === null)
        ? ""
        : (() => {
          const o = xaAirTermOp(tm);
          if (stringp(o)) {
            return o;
          } else {
            return al_str(o);
          }
        })()
    );
    const cm2 = (
      (al_equal(top, "tailcall") || al_equal(top, "tailcall.u"))
        ? xaAirOptLSlCcInc(cm1, xaAirVCalleeName(xaAirTermArgs(tm)))
        : cm1
    );
    return xaAirOptLSlCcBlks(blks, al_wrap((b + 1n)), nb, cm2);
  }
}

/** Count total direct call/tailcall sites per callee across `fns`. */
// local
function xaAirOptLSlCallCounts(fns: unknown, cm: unknown): unknown {
  if ((fns === null)) {
    return cm;
  } else {
    const blks = xaAirFnBlocks(head(fns));
    return xaAirOptLSlCallCounts(tail(fns), xaAirOptLSlCcBlks(blks, 0n, al_len(blks), cm));
  }
}

/** True when `nm` ends in `"__pwf"` (PTW fast twin whose sole extra site is the wrapper tailcall). */
// local
function xaAirOptLSlPwfNameP(nm: unknown): unknown {
  return (
    stringp(nm)
      ? ((al_len(nm) >= 5n) ? stringEqAt(nm, al_wrap((al_len(nm) - 5n)), "__pwf") : null)
      : null
  );
}

/**
 * Structural `nogc` proof for a function `fn` in mutual pair `{self-nm, partner-nm}`:
 * verifies every block contains zero allocations, zero GC runtime calls (only cold `rt_err_*`/`rt_prim_*` before
 * `unreachable`), and zero calls/tailcalls outside `{self-nm, partner-nm}`.
 */
// local
function xaAirOptLSlInstsNogcP(insts: unknown, i: unknown, n: unknown, selfNm: unknown, partnerNm: unknown, termUnreachP: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    if ((al_truthy(xaAirOptLIcOpOkP(op)) || al_truthy(xaAirOptLSlMemOpP(op)))) {
      return xaAirOptLSlInstsNogcP(insts, al_wrap((i + 1n)), n, selfNm, partnerNm, termUnreachP);
    } else if (((al_equal(op, "call") || al_equal(op, "call.u")) && pairp(as))) {
      const cnm = xaAirVCalleeName(as);
      if ((stringp(cnm) && (al_equal(cnm, selfNm) || al_equal(cnm, partnerNm)))) {
        return xaAirOptLSlInstsNogcP(insts, al_wrap((i + 1n)), n, selfNm, partnerNm, termUnreachP);
      } else {
        return null;
      }
    } else if ((al_truthy(termUnreachP) && al_equal(op, "call.rt") && (al_wrap((i + 1n)) === n) && pairp(as))) {
      const rtn = xaAirVCalleeName(as);
      return (
        stringp(rtn)
          ? al_or(stringEqAt(rtn, 0n, "rt_err_"), () => stringEqAt(rtn, 0n, "rt_prim_"))
          : null
      );
    } else {
      return null;
    }
  }
}

// local
function xaAirOptLSlBlksNogcP(blks: unknown, bi: unknown, nb: unknown, selfNm: unknown, partnerNm: unknown): unknown {
  if ((bi >= nb)) {
    return true;
  } else {
    const blk = al_vec_ref(blks, bi);
    const insts = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
    const targs = ((tm === null) ? null : xaAirTermArgs(tm));
    const tok = ((al_equal(top, "ret") ||
      al_equal(top, "jump") ||
      al_equal(top, "br") ||
      al_equal(top, "trap") ||
      al_equal(top, "unreachable")) ? true : (((al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) && pairp(targs)) ? (() => {
      const cnm = xaAirVCalleeName(targs);
      return (stringp(cnm) && (al_equal(cnm, selfNm) || al_equal(cnm, partnerNm)));
    })() : null));
    if ((al_truthy(tok) &&
      (!(al_truthy(xaAirOptTagsHasP(xaAirBlkAttrs(blk), "handler")))) &&
      al_truthy(xaAirOptLSlInstsNogcP(insts, 0n, al_len(insts), selfNm, partnerNm, al_equal(top, "unreachable"))))) {
      return xaAirOptLSlBlksNogcP(blks, al_wrap((bi + 1n)), nb, selfNm, partnerNm);
    } else {
      return null;
    }
  }
}

// local
function xaAirOptLSlFnNogcP(fn: unknown, selfNm: unknown, partnerNm: unknown): unknown {
  const blks = xaAirFnBlocks(fn);
  return xaAirOptLSlBlksNogcP(blks, 0n, al_len(blks), selfNm, partnerNm);
}

/**
 * Collect pure-scalar & structurally verified `nogc` memory-loop helpers for tail/single-site splicing.
 * Note: splicing clones the callee without deleting it; `pwf-twin-p` (`__pwf`, `cnt == 2`) keeps the wrapper's tailcall intact.
 */
// local
function xaAirOptLSlLoopCollect(fns: unknown, cc: unknown, m: unknown): unknown {
  if ((fns === null)) {
    return m;
  } else {
    const f = head(fns);
    const nm = al_str(xaAirFnName(f));
    const blks = xaAirFnBlocks(f);
    const nb = al_len(blks);
    const at = xaAirFnAttrs(f);
    const vt = xaAirFnValtbl(f);
    const cnt = (() => {
      const v = (cc.get(nm) ?? null);
      if ((v === null)) {
        return 0n;
      } else {
        return v;
      }
    })();
    const singleP = al_bool((cnt === 1n));
    const pwfTwinP = (al_truthy(xaAirOptLSlPwfNameP(nm)) ? al_bool((cnt === 2n)) : null);
    const memP = (al_truthy(singleP) ? singleP : pwfTwinP);
    const maxB = (al_truthy(memP) ? 20n : 16n);
    const maxI = (al_truthy(memP) ? 160n : 140n);
    const bps = ((nb <= 0n) ? null : xaAirOptLSlCalleeBps(f));
    const gpM = ((nb >= 2n) ? xaAirOptLSlSeedParamFix(bps, new Map()) : sym("reject"));
    const br = (
      ((nb >= 2n) &&
        (nb <= maxB) &&
        mapp(vt) &&
        (!(al_eq(gpM, sym("reject")))) &&
        al_equal(xaAirFnCaps(f), 0n) &&
        (!al_truthy(xaAirOptHInlineFnForbiddenAttrP(f))) &&
        (!(al_truthy(xaAirVHasAttrP(at, "ffi-export")))) &&
        al_truthy(xaAirOptHInlineParamsOkP(xaAirFnParams(f), vt)) &&
        (xaListLen(xaAirFnRets(f)) === 1n))
        ? xaAirOptLSlLoopBlksOkP(blks, 0n, nb, 0n, maxI, memP, sym("none"))
        : cons(null, sym("bad"))
    );
    const ok = (
      al_truthy(head(br))
        ? (al_eq(tail(br), sym("none")) || (stringp(tail(br)) && al_bool((!(al_equal(tail(br), nm))))))
        : null
    );
    return xaAirOptLSlLoopCollect(tail(fns), cc, (
      al_truthy(ok)
        ? mapPut(m, nm, [f, (al_truthy(memP) ? al_eq(tail(br), sym("none")) : null), bps, gpM, tail(br)])
        : m
    ));
  }
}

/** Prefix block-ref target names (with disjoint `"b_"` namespace) and SSA var names across an operand for loop splicing. */
// local
function xaAirOptLSlRenOp(o: unknown, pfx: unknown): unknown {
  const tg = xaAirVOpTag(o);
  if (al_eq(tg, sym("var"))) {
    return [sym("var"), (pfx + xaAirVOpArg1(o))];
  } else if (al_eq(tg, sym("blk-ref"))) {
    return [sym("blk-ref"), (pfx + ("b_" + nth(1n, o))), xaAirOptLSlRenOps(nth(2n, o), pfx, null)];
  } else {
    return o;
  }
}

/** Prefix all operands in `ops` with `pfx`. */
// local
function xaAirOptLSlRenOps(ops: unknown, pfx: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return reverse(acc);
  } else {
    return xaAirOptLSlRenOps(tail(ops), pfx, cons(xaAirOptLSlRenOp(head(ops), pfx), acc));
  }
}

/** Filter param facts keeping verified `"fix"`, `(len-is K)`, and `(kind T)` (dropping `(range ...)`). */
// local
function xaAirOptLSlKeepFacts(fs: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return reverse(acc);
  } else {
    const f = head(fs);
    return xaAirOptLSlKeepFacts(tail(fs), (
      (al_equal(al_str(f), "fix") ||
        (pairp(f) && (al_equal(al_str(head(f)), "len-is") || al_equal(al_str(head(f)), "kind"))))
        ? cons(f, acc)
        : acc
    ));
  }
}

/** Prefix all parameter names in `ps` with `pfx`, preserving only verified `"fix"` / `(len-is K)` / `(kind T)` facts. */
// local
function xaAirOptLSlRenParams(ps: unknown, pfx: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const p = head(ps);
    const nnm = (pfx + xaAirVParamName(p));
    const ty = xaAirVParamType(p);
    const kfs = xaAirOptLSlKeepFacts(xaAirVParamFacts(p), null);
    const np = ((kfs === null) ? [nnm, ty] : [nnm, ty, kfs]);
    return xaAirOptLSlRenParams(tail(ps), pfx, cons(np, acc));
  }
}

/** Prefix every dst descriptor in `ds` (handles 0-dst stores, 1-dst ops, and 2-dst `l.*.ovf`). */
// local
function xaAirOptLSlRenDsts(ds: unknown, pfx: unknown, acc: unknown): unknown {
  if ((ds === null)) {
    return reverse(acc);
  } else {
    const d = head(ds);
    return xaAirOptLSlRenDsts(tail(ds), pfx, cons([(pfx + xaAirVDstName(d)), xaAirVDstType(d)], acc));
  }
}

/** Prefix dst names and operand names across `insts[i..n-1]`. */
// local
function xaAirOptLSlRenInsts(insts: unknown, i: unknown, n: unknown, pfx: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const ins = al_vec_ref(insts, i);
    const ndsts = xaAirOptLSlRenDsts(xaAirInstDsts(ins), pfx, null);
    const nins = xaAirMkInst(
      ndsts,
      xaAirInstOp(ins),
      xaAirOptLSlRenOps(xaAirInstArgs(ins), pfx, null),
      xaAirInstFacts(ins),
      xaAirInstSrc(ins),
      xaAirInstAttrs(ins)
    );
    return xaAirOptLSlRenInsts(insts, al_wrap((i + 1n)), n, pfx, cons(nins, acc));
  }
}

/** Clone callee blocks `bi..nb-1` with prefix `pfx` and IDs from `next-id`; if `ret-cont` is non-nil, rewrite `ret v` -> `jump ret-cont v`. */
// local
function xaAirOptLSlCloneLoopBlks(cblks: unknown, bi: unknown, nb: unknown, pfx: unknown, fnPs: unknown, retCont: unknown, nextId: unknown, acc: unknown): unknown {
  if ((bi >= nb)) {
    return reverse(acc);
  } else {
    const b = al_vec_ref(cblks, bi);
    const bps0 = (((bi === 0n) && (xaAirBlkParams(b) === null)) ? fnPs : xaAirBlkParams(b));
    const nbps = xaAirOptLSlRenParams(bps0, pfx, null);
    const ninsts = xaAirOptLSlRenInsts(xaAirBlkInsts(b), 0n, al_len(xaAirBlkInsts(b)), pfx, null);
    const tm = xaAirBlkTerm(b);
    const top0 = xaAirTermOp(tm);
    const top = (stringp(top0) ? top0 : al_str(top0));
    const rargs = xaAirOptLSlRenOps(xaAirTermArgs(tm), pfx, null);
    const ntm = (
      (stringp(retCont) && al_equal(top, "ret"))
        ? xaAirMkTerm("jump", [[sym("blk-ref"), retCont, rargs]], xaAirTermSrc(tm), null)
        : xaAirMkTerm(top0, rargs, xaAirTermSrc(tm), xaAirTermAttrs(tm))
    );
    const nb1 = xaAirMkBlk(nextId, (pfx + ("b_" + xaAirBlkName(b))), nbps, ninsts, ntm, xaAirBlkAttrs(b));
    return xaAirOptLSlCloneLoopBlks(cblks, al_wrap((bi + 1n)), nb, pfx, fnPs, retCont, al_wrap((nextId + 1n)), cons(nb1, acc));
  }
}

/** Copy slice `insts[i..end-1]` into a vector. */
// local
function xaAirOptLSlSliceInsts(insts: unknown, i: unknown, end: unknown, acc: unknown): unknown {
  if ((i >= end)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaAirOptLSlSliceInsts(insts, al_wrap((i + 1n)), end, cons(al_vec_ref(insts, i), acc));
  }
}

/** True when any instruction in `insts[i..n-1]` opens/closes a catch/arena region or is an `h.case`. */
// local
function xaAirOptLSlInstsRegionP(insts: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_truthy((() => {
    const o = xaAirInstOp(al_vec_ref(insts, i));
    const s = (stringp(o) ? o : al_str(o));
    return (
      al_equal(s, "h.case")
        ? true
        : al_or(stringEqAt(s, 0n, "h.catch"), () => stringEqAt(s, 0n, "h.arena"))
    );
  })())) {
    return true;
  } else {
    return xaAirOptLSlInstsRegionP(insts, al_wrap((i + 1n)), n);
  }
}

/** True when any block in `blks[b..nb-1]` contains a catch/arena region or `h.case` instruction. */
// local
function xaAirOptLSlHasRegionP(blks: unknown, b: unknown, nb: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blks, b));
    if (al_truthy(xaAirOptLSlInstsRegionP(insts, 0n, al_len(insts)))) {
      return true;
    } else {
      return xaAirOptLSlHasRegionP(blks, al_wrap((b + 1n)), nb);
    }
  }
}

/** Return entry block parameters of `callee`, falling back to function-level parameters when entry block omits them. */
// local
function xaAirOptLSlCalleeBps(callee: unknown): unknown {
  const ep = xaAirBlkParams(al_vec_ref(xaAirFnBlocks(callee), 0n));
  if ((ep === null)) {
    return xaAirFnParams(callee);
  } else {
    return ep;
  }
}

/** Verify every `ret` operand across `cblks[bi..cnb-1]` covers `need` facts after `ren-params` cloning. */
// local
function xaAirOptLSlLoopRetsOkP(cblks: unknown, bi: unknown, cnb: unknown, calleeVt: unknown, need: unknown): unknown {
  if (((need === null) || (bi >= cnb))) {
    return true;
  } else {
    const rv = xaAirOptLIcRet1(al_vec_ref(cblks, bi));
    if ((rv === null)) {
      return xaAirOptLSlLoopRetsOkP(cblks, al_wrap((bi + 1n)), cnb, calleeVt, need);
    } else if (al_eq(xaAirVOpTag(rv), sym("var"))) {
      const ve = xaAirVValEntry(xaAirVOpArg1(rv), calleeVt);
      const fs = ((ve === null) ? null : nth(2n, ve));
      const idx = ((ve === null) ? -1n : nth(4n, ve));
      const pfs = ((numberp(idx) && (idx >= 0n)) ? fs : xaAirOptLSlKeepFacts(fs, null));
      if (al_truthy(xaAirOptLicmFactsSubP(need, pfs))) {
        return xaAirOptLSlLoopRetsOkP(cblks, al_wrap((bi + 1n)), cnb, calleeVt, need);
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Find the first non-tail `(call (sym single-site-loop) ...)` in `insts[i..n-1]`; returns `(list i callee dst args facts)` or nil. */
// local
function xaAirOptLSlFindNtLoop(insts: unknown, i: unknown, n: unknown, lcands: unknown, selfNm: unknown, callerVt: unknown, callerBlks: unknown, callerFm: unknown, domHi: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(insts, i);
    const op0 = xaAirInstOp(ins);
    const op = (stringp(op0) ? op0 : al_str(op0));
    const dsts = xaAirInstDsts(ins);
    const args = xaAirInstArgs(ins);
    if (((al_equal(op, "call") || al_equal(op, "call.u")) &&
      pairp(dsts) &&
      (tail(dsts) === null) &&
      pairp(args) &&
      al_truthy(xaAirOptLSlCallAttrsOkP(ins, callerVt)))) {
      const cnm = xaAirVCalleeName(args);
      const ent = ((stringp(cnm) && (!(al_equal(cnm, selfNm)))) ? (lcands.get(cnm) ?? null) : null);
      const d0 = head(dsts);
      if ((pairp(ent) &&
        (!(nth(1n, ent) === null)) &&
        al_truthy((() => {
          const cfn = nth(0n, ent);
          const bps = nth(2n, ent);
          const gpM = nth(3n, ent);
          const cblks = xaAirFnBlocks(cfn);
          return (
            (xaListLen(tail(args)) === xaListLen(bps))
              ? (
                al_equal(al_str(xaAirVDstType(d0)), al_str(head(xaAirFnRets(cfn))))
                  ? (
                    al_truthy(xaAirOptLSlArgsTyOkP(bps, tail(args), callerVt))
                      ? (
                        al_truthy(xaAirOptLSlArgsFixP(bps, tail(args), gpM, callerVt, callerFm))
                          ? (
                            al_truthy(xaAirOptLSlArgsFactsOkDh(tail(args), bps, callerVt, callerBlks, callerFm, domHi))
                              ? xaAirOptLSlLoopRetsOkP(cblks, 0n, al_len(cblks), xaAirFnValtbl(cfn), xaAirInstFacts(ins))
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
        return [i, nth(0n, ent), d0, tail(args), xaAirInstFacts(ins)];
      } else {
        return xaAirOptLSlFindNtLoop(insts, al_wrap((i + 1n)), n, lcands, selfNm, callerVt, callerBlks, callerFm, domHi);
      }
    } else {
      return xaAirOptLSlFindNtLoop(insts, al_wrap((i + 1n)), n, lcands, selfNm, callerVt, callerBlks, callerFm, domHi);
    }
  }
}

/** Merge effects of all spliced cyclic callees in `cfns` onto `fn` (including `div` bit 64 unless `fn` is `total`). */
// local
function xaAirOptLSlMergeEffs(fn: unknown, cfns: unknown): unknown {
  if ((cfns === null)) {
    return fn;
  } else {
    return xaAirOptLSlMergeEffs(xaAirOptLlMergeEff(fn, head(cfns)), tail(cfns));
  }
}

/** Splice pure-scalar / single-site `nogc` memory-loop tailcalls and non-tail loop calls into `fn`. */
// local
function xaAirOptLSlTailLoopFn(fn: unknown, lcands: unknown): unknown {
  const blks = xaAirFnBlocks(fn);
  const nb = al_len(blks);
  if (((!(al_truthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "loop-opt")))) ||
    al_truthy(xaAirIpaTopInitP(fn)) ||
    (!mapp(xaAirFnValtbl(fn))) ||
    (!mapp(xaAirFnBlkidx(fn))) ||
    (nb > 56n) ||
    al_truthy(xaAirOptHasHandlerP(blks, 0n, nb)) ||
    al_truthy(xaAirOptLSlHasRegionP(blks, 0n, nb)))) {
    return fn;
  } else {
    const selfNm = al_str(xaAirFnName(fn));
    const callerVt = xaAirFnValtbl(fn);
    const callerBi = xaAirFnBlkidx(fn);
    const callerFm = xaAirOptLSlCallerFixMap(fn, blks, nb);
    const upred = xaAirOptLSlUniqPreds(blks, 0n, nb, callerBi, new Map());
    const rets = xaAirFnRets(fn);
    const cret = ((pairp(rets) && (tail(rets) === null)) ? al_str(head(rets)) : null);
    const pfx0 = xaAirOptLSlFreshPfx("_lp", mapKeys(callerVt), mapKeys(callerBi), 0n);
    const r = xaAirOptLSlTlScan(fn, blks, 0n, nb, lcands, selfNm, callerVt, callerFm, upred, cret, pfx0, nb, 0n, null, null, null, null);
    if ((nth(2n, r) === null)) {
      return fn;
    } else {
      const allB = xaAirListToVec(xaAppendFast(reverse(nth(0n, r)), nth(1n, r)));
      const fn1 = xaAirOptLSlMergeEffs(xaAirOptRebuildFn(fn, allB), nth(2n, r));
      const fn2 = xaAirOptLFnCore(fn1);
      const fn3 = (al_truthy(nth(3n, r)) ? fn2 : xaAirOptLicmFn(fn2));
      return xaAirOptUnboxTagIvFn(xaAirOptLDemandedMaskFn(xaAirOptLAlgFoldFn(fn3)));
    }
  }
}

/** Scan blocks `b..nb-1` for single-site non-tail loop calls or plain/mutual tailcall loops; returns `(list upd-rev app-fwd cfns has-mut-call)`. */
// local
function xaAirOptLSlTlScan(callerFn: unknown, blks: unknown, b: unknown, nb: unknown, lcands: unknown, selfNm: unknown, callerVt: unknown, callerFm: unknown, upred: unknown, cret: unknown, pfx0: unknown, nextId: unknown, cnt: unknown, bacc: unknown, appAcc: unknown, cfns: unknown, hasMut: unknown): unknown {
  if ((b >= nb)) {
    return [bacc, appAcc, cfns, hasMut];
  } else {
    const blk = al_vec_ref(blks, b);
    const insts = xaAirBlkInsts(blk);
    const ni = al_len(insts);
    const domHi = xaAirOptLSlDomHiWalk(b, blks, upred, callerVt, 4n, cons(new Map(), new Map()));
    const nt = (
      (nextId < 60n)
        ? xaAirOptLSlFindNtLoop(insts, 0n, ni, lcands, selfNm, callerVt, blks, callerFm, domHi)
        : null
    );
    if ((!(nt === null))) {
      const ci = nth(0n, nt);
      const callee = nth(1n, nt);
      const d0 = nth(2n, nt);
      const cargs = nth(3n, nt);
      const dfacts = nth(4n, nt);
      const cblks = xaAirFnBlocks(callee);
      const cnb = al_len(cblks);
      const pfx = (pfx0 + (al_str(cnt) + "_"));
      const contNm = (pfx + "_cont");
      const cloned = xaAirOptLSlCloneLoopBlks(cblks, 0n, cnb, pfx, xaAirFnParams(callee), contNm, nextId, null);
      const b0Nm = (pfx + ("b_" + xaAirBlkName(al_vec_ref(cblks, 0n))));
      const bPre = xaAirMkBlk(
        xaAirBlkId(blk),
        xaAirBlkName(blk),
        xaAirBlkParams(blk),
        xaAirOptLSlSliceInsts(insts, 0n, ci, null),
        xaAirMkTerm("jump", [[sym("blk-ref"), b0Nm, cargs]], null, null),
        xaAirBlkAttrs(blk)
      );
      const cparam = (
        (dfacts === null)
          ? [xaAirVDstName(d0), xaAirVDstType(d0)]
          : [xaAirVDstName(d0), xaAirVDstType(d0), dfacts]
      );
      const bCont = xaAirMkBlk(
        al_wrap((nextId + cnb)),
        contNm,
        [cparam],
        xaAirOptLSlSliceInsts(insts, al_wrap((ci + 1n)), ni, null),
        xaAirBlkTerm(blk),
        null
      );
      return xaAirOptLSlTlScan(callerFn, blks, al_wrap((b + 1n)), nb, lcands, selfNm, callerVt, callerFm, upred, cret, pfx0, al_wrap((al_wrap((nextId + cnb)) + 1n)), al_wrap((cnt + 1n)), cons(bPre, bacc), xaAppendFast(appAcc, xaAppendFast(cloned, [bCont])), cons(callee, cfns), hasMut);
    } else {
      const tm = xaAirBlkTerm(blk);
      const top = (
        (tm === null)
          ? ""
          : (() => {
            const o = xaAirTermOp(tm);
            if (stringp(o)) {
              return o;
            } else {
              return al_str(o);
            }
          })()
      );
      const targs = ((tm === null) ? null : xaAirTermArgs(tm));
      const calNm = (
        ((al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) &&
          (xaAirTermAttrs(tm) === null) &&
          pairp(targs) &&
          stringp(cret))
          ? xaAirVCalleeName(targs)
          : null
      );
      const ent = (
        (stringp(calNm) && (!(al_equal(calNm, selfNm))) && (nextId < 60n))
          ? (lcands.get(calNm) ?? null)
          : null
      );
      const callee = (pairp(ent) ? nth(0n, ent) : null);
      const bps = (pairp(ent) ? nth(2n, ent) : null);
      const gpM = (pairp(ent) ? nth(3n, ent) : null);
      const mutTgt = (pairp(ent) ? nth(4n, ent) : sym("bad"));
      const mutOk = (
        al_eq(mutTgt, sym("none"))
          ? true
          : (
            al_equal(mutTgt, selfNm)
              ? (
                al_truthy(xaAirOptLSlFnNogcP(callerFn, selfNm, calNm))
                  ? xaAirOptLSlFnNogcP(callee, calNm, selfNm)
                  : null
              )
              : null
          )
      );
      if (((!(callee === null)) &&
        al_truthy(mutOk) &&
        (xaListLen(tail(targs)) === xaListLen(bps)) &&
        al_equal(cret, al_str(head(xaAirFnRets(callee)))) &&
        al_truthy(xaAirOptLSlArgsTyOkP(bps, tail(targs), callerVt)) &&
        al_truthy(xaAirOptLSlArgsFixP(bps, tail(targs), gpM, callerVt, callerFm)) &&
        al_truthy(xaAirOptLSlArgsFactsOkDh(tail(targs), bps, callerVt, blks, callerFm, domHi)))) {
        const cblks = xaAirFnBlocks(callee);
        const cnb = al_len(cblks);
        const pfx = (pfx0 + (al_str(cnt) + "_"));
        const cloned = xaAirOptLSlCloneLoopBlks(cblks, 0n, cnb, pfx, xaAirFnParams(callee), null, nextId, null);
        const b0Nm = (pfx + ("b_" + xaAirBlkName(al_vec_ref(cblks, 0n))));
        const nblk = xaAirMkBlk(
          xaAirBlkId(blk),
          xaAirBlkName(blk),
          xaAirBlkParams(blk),
          insts,
          xaAirMkTerm("jump", [[sym("blk-ref"), b0Nm, tail(targs)]], xaAirTermSrc(tm), null),
          xaAirBlkAttrs(blk)
        );
        return xaAirOptLSlTlScan(callerFn, blks, al_wrap((b + 1n)), nb, lcands, selfNm, callerVt, callerFm, upred, cret, pfx0, al_wrap((nextId + cnb)), al_wrap((cnt + 1n)), cons(nblk, bacc), xaAppendFast(appAcc, cloned), cons(callee, cfns), (al_truthy(hasMut) ? hasMut : al_bool((!(al_eq(mutTgt, sym("none")))))));
      } else {
        return xaAirOptLSlTlScan(callerFn, blks, al_wrap((b + 1n)), nb, lcands, selfNm, callerVt, callerFm, upred, cret, pfx0, nextId, cnt, cons(blk, bacc), appAcc, cfns, hasMut);
      }
    }
  }
}

/** One sweep of loop splicing across `fns`. */
// local
function xaAirOptLSlTlSweep(fns: unknown, lcands: unknown, acc: unknown, chg: unknown): unknown {
  if ((fns === null)) {
    return cons(reverse(acc), chg);
  } else {
    const f0 = head(fns);
    const f1 = xaAirOptLSlTailLoopFn(f0, lcands);
    return xaAirOptLSlTlSweep(tail(fns), lcands, cons(f1, acc), (al_truthy(chg) ? chg : al_bool((!(al_eq(f1, f0))))));
  }
}

/** Bounded loop splice fixpoint (up to `rem` sweeps so nested pure loops collapse into their entry export). */
// local
function xaAirOptLSlTlIter(fns: unknown, rem: unknown): unknown {
  if ((rem <= 0n)) {
    return fns;
  } else {
    const cc = xaAirOptLSlCallCounts(fns, new Map());
    const lc = xaAirOptLSlLoopCollect(fns, cc, new Map());
    if ((al_len(lc) === 0n)) {
      return fns;
    } else {
      const r = xaAirOptLSlTlSweep(fns, lc, null, null);
      if ((tail(r) === null)) {
        return head(r);
      } else {
        return xaAirOptLSlTlIter(head(r), al_wrap((rem - 1n)));
      }
    }
  }
}

/** Bounded straight-line inlining fixpoint (up to `rem` sweeps so 3-4 level pure-ALU helper chains collapse completely). */
// local
function xaAirOptLSlModIter(fns: unknown, rem: unknown): unknown {
  if ((rem <= 0n)) {
    return fns;
  } else {
    const cands = xaAirOptLSlCollect(fns, new Map());
    if ((al_len(cands) === 0n)) {
      return fns;
    } else {
      const s = xaAirOptLSlModSweep(fns, cands, null, null);
      if ((tail(s) === null)) {
        return head(s);
      } else {
        return xaAirOptLSlModIter(head(s), al_wrap((rem - 1n)));
      }
    }
  }
}

/** Post-PTW/loop-versioning/splice algebraic fold + unbox-tag-iv pass over `fns`. */
// local
function xaAirOptLSlPostAlg(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    const f0 = head(fns);
    const f1 = xaAirOptLAlgFoldFn(f0);
    const f2 = xaAirOptUnboxTagIvFn(f1);
    const f3 = (al_eq(f2, f1) ? f2 : xaAirOptLAlgFoldFn(f2));
    return xaAirOptLSlPostAlg(tail(fns), cons(f3, acc));
  }
}

/** Pre-splice tagged-IV unboxing pass over `fns` so loop callees unbox while retaining IPA `(range ...)` facts. */
// local
function xaAirOptLSlPreUiv(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    return xaAirOptLSlPreUiv(tail(fns), cons(xaAirOptUnboxTagIvFn(head(fns)), acc));
  }
}

/** Module pass: inline pure-ALU straight-line helpers, pre-unbox tagged IVs, splice loops, and run post-LV/PTW algebraic folds. */
export function xaAirOptLInlineStraightMod(fns: unknown): unknown {
  return xaAirOptLSlPostAlg(xaAirOptLSlTlIter(xaAirOptLSlPreUiv(xaAirOptLSlModIter(fns, 4n), null), 4n), null);
}

/** Whitelist of pure, trap-free, cheap scalar ALU opcodes safe to speculate across a branch into `l.select`. */
// local
function xaAirOptLIcOpOkP(op: unknown): unknown {
  return (
    al_equal(op, "h.const") ||
    (
      al_equal(op, "l.val.bits") ||
      (
        al_equal(op, "l.fix.word") ||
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
                              al_equal(op, "l.neg") ||
                              (
                                al_equal(op, "l.not") ||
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
                                                    (al_equal(op, "l.zext") || (al_equal(op, "l.sext") || al_equal(op, "l.trunc")))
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

/** Scalar value types accepted by `l.select` across x86-64, AArch64, and Wasm32 backends. */
// local
function xaAirOptLIcSelTyP(ty: unknown): unknown {
  const ts = (stringp(ty) ? ty : al_str(ty));
  return (
    al_equal(ts, "i64") ||
    (
      al_equal(ts, "i32") ||
      (
        al_equal(ts, "i16") ||
        (
          al_equal(ts, "i8") ||
          (
            al_equal(ts, "b1") ||
            (al_equal(ts, "val") || (al_equal(ts, "ptr") || (al_equal(ts, "f64") || al_equal(ts, "f32"))))
          )
        )
      )
    )
  );
}

/** True when `op` is an integer comparison whose output fuses with an immediately following `l.select`. */
// local
function xaAirOptLIcCmpOpP(op: unknown): unknown {
  return (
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
  );
}

/** Verify all instructions `i..n-1` of a candidate arm are pure, single-dst, trap-free scalar ALU ops. */
// local
function xaAirOptLIcArmOkP(insts: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const ins = al_vec_ref(insts, i);
    const op0 = xaAirInstOp(ins);
    const op = (stringp(op0) ? op0 : al_str(op0));
    const dsts = xaAirInstDsts(ins);
    const args = xaAirInstArgs(ins);
    if ((!(pairp(dsts) && (tail(dsts) === null)))) {
      return null;
    } else if ((!al_truthy(xaAirOptLIcOpOkP(op)))) {
      return null;
    } else if (al_equal(op, "h.const")) {
      const a0 = (pairp(args) ? head(args) : null);
      if ((pairp(a0) &&
        (al_eq(head(a0), sym("imm-i")) ||
          al_eq(head(a0), sym("imm-nil")) ||
          al_eq(head(a0), sym("imm-t"))))) {
        return xaAirOptLIcArmOkP(insts, al_wrap((i + 1n)), n);
      } else {
        return null;
      }
    } else if ((al_equal(op, "l.shl") || al_equal(op, "l.shr") || al_equal(op, "l.sar"))) {
      const a1 = ((pairp(args) && pairp(tail(args))) ? nth(1n, args) : null);
      if ((pairp(a1) &&
        al_eq(head(a1), sym("imm-i")) &&
        al_truthy(xaAirOptLDmFxP(nth(1n, a1))) &&
        (nth(1n, a1) >= 0n) &&
        (nth(1n, a1) < 64n))) {
        return xaAirOptLIcArmOkP(insts, al_wrap((i + 1n)), n);
      } else {
        return null;
      }
    } else {
      return xaAirOptLIcArmOkP(insts, al_wrap((i + 1n)), n);
    }
  }
}

/** Strip branch-predicated facts/attrs from hoisted instructions (except unconditional `h.const` facts). */
// local
function xaAirOptLIcStripInst(ins: unknown): unknown {
  const op0 = xaAirInstOp(ins);
  const op = (stringp(op0) ? op0 : al_str(op0));
  if (al_equal(op, "h.const")) {
    return ins;
  } else {
    return xaAirMkInst(xaAirInstDsts(ins), op0, xaAirInstArgs(ins), null, xaAirInstSrc(ins), null);
  }
}

/** True when any operand in `ops` is `(var nm)`. */
// local
function xaAirOptLIcOpsUseP(ops: unknown, nm: unknown): unknown {
  if ((ops === null)) {
    return null;
  } else if ((al_eq(xaAirVOpTag(head(ops)), sym("var")) && al_equal(xaAirVOpArg1(head(ops)), nm))) {
    return true;
  } else {
    return xaAirOptLIcOpsUseP(tail(ops), nm);
  }
}

/** True when any instruction in `insts[i..n-1]` uses `(var nm)`. */
// local
function xaAirOptLIcVecUsesP(insts: unknown, i: unknown, n: unknown, nm: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_truthy(xaAirOptLIcOpsUseP(xaAirInstArgs(al_vec_ref(insts, i)), nm))) {
    return true;
  } else {
    return xaAirOptLIcVecUsesP(insts, al_wrap((i + 1n)), n, nm);
  }
}

/** Collect single-dst type bindings from an arm instruction vector into `tm`. */
// local
function xaAirOptLIcArmTypes(insts: unknown, i: unknown, n: unknown, tm: unknown): unknown {
  if ((i >= n)) {
    return tm;
  } else {
    const d0 = head(xaAirInstDsts(al_vec_ref(insts, i)));
    return xaAirOptLIcArmTypes(insts, al_wrap((i + 1n)), n, mapPut(tm, xaAirVDstName(d0), al_str(xaAirVDstType(d0))));
  }
}

/** Resolve type string of `'var` operand `opnd` from `valtbl` or hoisted-arm type map `tm`, else nil. */
// local
function xaAirOptLIcVarTy(opnd: unknown, valtbl: unknown, tm: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(opnd), sym("var"))))) {
    return null;
  } else {
    const nm = xaAirVOpArg1(opnd);
    const t0 = (tm.get(nm) ?? null);
    if (stringp(t0)) {
      return t0;
    } else {
      const ty = xaAirVOpType(opnd, valtbl);
      if ((ty === null)) {
        return null;
      } else if (stringp(ty)) {
        return ty;
      } else {
        return al_str(ty);
      }
    }
  }
}

/** First fresh SSA name `ic_s_<n>` absent from `valtbl`, `blkidx`, and `used`. */
// local
function xaAirOptLIcFresh(n: unknown, valtbl: unknown, blkidx: unknown, used: unknown): unknown {
  const nm = ("ic_s_" + al_str(n));
  if (((!((valtbl.get(nm) ?? null) === null)) ||
    (!((blkidx.get(nm) ?? null) === null)) ||
    used.has(nm))) {
    return xaAirOptLIcFresh(al_wrap((n + 1n)), valtbl, blkidx, used);
  } else {
    return cons(nm, al_wrap((n + 1n)));
  }
}

/** True when `opnd` is proven `fix` in `valtbl` or `fm` (from `l.fix.word` / integer `h.const`). */
// local
function xaAirOptLIcFixP(opnd: unknown, valtbl: unknown, fm: unknown): unknown {
  return (
    al_eq(xaAirVOpTag(opnd), sym("var"))
      ? (() => {
        const nm = xaAirVOpArg1(opnd);
        return (fm.has(nm) ? true : xaAirVHasFactP(xaAirVValFacts(nm, valtbl), "fix"));
      })()
      : null
  );
}

/** Collect proven-`fix` dst names from pure arm instructions `i..n-1` into `fm`. */
// local
function xaAirOptLIcArmFix(insts: unknown, i: unknown, n: unknown, valtbl: unknown, fm: unknown): unknown {
  if ((i >= n)) {
    return fm;
  } else {
    const ins = al_vec_ref(insts, i);
    const op0 = xaAirInstOp(ins);
    const op = (stringp(op0) ? op0 : al_str(op0));
    const dnm = xaAirVDstName(head(xaAirInstDsts(ins)));
    const args = xaAirInstArgs(ins);
    const isFx = (
      al_equal(op, "l.fix.word")
        ? true
        : al_or(
          (
            al_equal(op, "h.const")
              ? (
                pairp(args)
                  ? (
                    al_eq(xaAirVOpTag(head(args)), sym("imm-i"))
                      ? xaAirLFixnumFits(xaAirVOpArg1(head(args)))
                      : null
                  )
                  : null
              )
              : null
          ),
          () => (
            al_equal(op, "l.select")
              ? (
                pairp(args)
                  ? (
                    pairp(tail(args))
                      ? (
                        pairp(tail(tail(args)))
                          ? (
                            al_truthy(xaAirOptLIcFixP(nth(1n, args), valtbl, fm))
                              ? xaAirOptLIcFixP(nth(2n, args), valtbl, fm)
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
        )
    );
    return xaAirOptLIcArmFix(insts, al_wrap((i + 1n)), n, valtbl, (al_truthy(isFx) ? mapPut(fm, dnm, true) : fm));
  }
}

/**
 * Build select instructions and final arg list for join parameters `jps`, true-args `tas`, false-args `fas`.
 * Returns `(list sel-insts-fwd final-args next-n used1)` or nil if any operand pair is incompatible.
 */
// local
function xaAirOptLIcBuildSels(cOp: unknown, jps: unknown, tas: unknown, fas: unknown, src: unknown, valtbl: unknown, blkidx: unknown, tm: unknown, fm: unknown, n: unknown, used: unknown, sels: unknown, args: unknown): unknown {
  if ((jps === null)) {
    return [reverse(sels), reverse(args), n, used];
  } else if (((tas === null) || (fas === null))) {
    return null;
  } else {
    const ta = head(tas);
    const fa = head(fas);
    const pty = (stringp(head(jps)) ? head(jps) : al_str(xaAirVParamType(head(jps))));
    if (al_equal(ta, fa)) {
      return xaAirOptLIcBuildSels(cOp, tail(jps), tail(tas), tail(fas), src, valtbl, blkidx, tm, fm, n, used, sels, cons(ta, args));
    } else {
      const tt = xaAirOptLIcVarTy(ta, valtbl, tm);
      const ft = xaAirOptLIcVarTy(fa, valtbl, tm);
      if ((stringp(tt) &&
        stringp(ft) &&
        al_equal(tt, pty) &&
        al_equal(ft, pty) &&
        al_truthy(xaAirOptLIcSelTyP(pty)))) {
        const fr = xaAirOptLIcFresh(n, valtbl, blkidx, used);
        const snm = head(fr);
        const fcts = (
          (al_equal(pty, "val") &&
            al_truthy(xaAirOptLIcFixP(ta, valtbl, fm)) &&
            al_truthy(xaAirOptLIcFixP(fa, valtbl, fm)))
            ? ["fix"]
            : null
        );
        const si = xaAirMkInst([[snm, pty]], "l.select", [cOp, ta, fa], fcts, src, null);
        return xaAirOptLIcBuildSels(cOp, tail(jps), tail(tas), tail(fas), src, valtbl, blkidx, tm, (pairp(fcts) ? mapPut(fm, snm, true) : fm), tail(fr), mapPut(used, snm, true), cons(si, sels), cons([sym("var"), snm], args));
      } else {
        return null;
      }
    }
  }
}

/** Append stripped instructions from `vec[i..n-1]` onto reversed accumulator `acc`. */
// local
function xaAirOptLIcPushArm(v: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    return xaAirOptLIcPushArm(v, al_wrap((i + 1n)), n, cons(xaAirOptLIcStripInst(al_vec_ref(v, i)), acc));
  }
}

/** Push list `xs` in order onto reversed accumulator `acc`. */
// local
function xaAirOptLIcPushList(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaAirOptLIcPushList(tail(xs), cons(head(xs), acc));
  }
}

/** Push vector slice `v[i..n-1]` verbatim onto reversed accumulator `acc`. */
export function xaAirOptLIcPushVec(v: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    return xaAirOptLIcPushVec(v, al_wrap((i + 1n)), n, cons(al_vec_ref(v, i), acc));
  }
}

/**
 * Combine `p-insts` with hoisted `t-insts`/`e-insts` and `sel-insts`, placing arms before a trailing `c = l.<cmp>`
 * when neither arm references `c` so backends fuse `cmp` + `cmovcc`/`csel` directly.
 */
// local
function xaAirOptLIcSpliceInsts(pInsts: unknown, cName: unknown, tInsts: unknown, eInsts: unknown, selInsts: unknown): unknown {
  const np = al_len(pInsts);
  const nt = ((tInsts === null) ? 0n : al_len(tInsts));
  const ne = ((eInsts === null) ? 0n : al_len(eInsts));
  const lastI = ((np > 0n) ? al_vec_ref(pInsts, al_wrap((np - 1n))) : null);
  const lDsts = ((lastI === null) ? null : xaAirInstDsts(lastI));
  const lOp = (
    (lastI === null)
      ? ""
      : (() => {
        const o = xaAirInstOp(lastI);
        if (stringp(o)) {
          return o;
        } else {
          return al_str(o);
        }
      })()
  );
  const hoistBeforeCmp = (
    (np > 0n)
      ? (
        pairp(lDsts)
          ? (
            (tail(lDsts) === null)
              ? (
                al_equal(xaAirVDstName(head(lDsts)), cName)
                  ? (
                    al_truthy(xaAirOptLIcCmpOpP(lOp))
                      ? (
                        (al_bool((nt === 0n)) || al_bool((!(al_truthy(xaAirOptLIcVecUsesP(tInsts, 0n, nt, cName)))))) &&
                        (al_bool((ne === 0n)) || al_bool((!(al_truthy(xaAirOptLIcVecUsesP(eInsts, 0n, ne, cName))))))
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
  if (al_truthy(hoistBeforeCmp)) {
    const a0 = xaAirOptLIcPushVec(pInsts, 0n, al_wrap((np - 1n)), null);
    const a1 = ((nt === 0n) ? a0 : xaAirOptLIcPushArm(tInsts, 0n, nt, a0));
    const __th_1 = ((ne === 0n) ? a1 : xaAirOptLIcPushArm(eInsts, 0n, ne, a1));
    const __th_2 = cons(lastI, __th_1);
    const __th_3 = xaAirOptLIcPushList(selInsts, __th_2);
    const __th_4 = reverse(__th_3);
    return xaAirListToVec(__th_4);
  } else {
    const a0 = xaAirOptLIcPushVec(pInsts, 0n, np, null);
    const a1 = ((nt === 0n) ? a0 : xaAirOptLIcPushArm(tInsts, 0n, nt, a0));
    const __th_1 = ((ne === 0n) ? a1 : xaAirOptLIcPushArm(eInsts, 0n, ne, a1));
    const __th_2 = xaAirOptLIcPushList(selInsts, __th_1);
    const __th_3 = reverse(__th_2);
    return xaAirListToVec(__th_3);
  }
}

/** True when block `blk` (id `bid`) is a valid single-predecessor pure-ALU arm (`<= 5` insts, no params/attrs). */
// local
function xaAirOptLIcValidArmP(blk: unknown, bid: unknown, pId: unknown, ic: unknown, dead: unknown, modM: unknown): unknown {
  return (
    (!(bid === pId))
      ? (
        (!(bid === 0n))
          ? (
            (!dead.has(bid))
              ? (
                (!modM.has(bid))
                  ? (
                    al_equal((ic.get(bid) ?? null), 1n)
                      ? (
                        (xaAirBlkParams(blk) === null)
                          ? (
                            al_truthy(xaAirOptLFdPlainBlkP(blk))
                              ? (() => {
                                const ni = al_len(xaAirBlkInsts(blk));
                                return ((ni <= 18n) ? xaAirOptLIcArmOkP(xaAirBlkInsts(blk), 0n, ni) : null);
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
  );
}

/**
 * If `blk` is a shared (`ic > 1`) plain 0-param block whose sole instruction is `(= (d val) (h.const (i K)))`
 * ending in `(ret d)`, clone that single const instruction with a fresh SSA name; returns `(list insts-vec ret-op next-n used1)` or nil.
 */
// local
function xaAirOptLIcSharedCret(blk: unknown, bid: unknown, pId: unknown, dead: unknown, modM: unknown, valtbl: unknown, blkidx: unknown, n: unknown, used: unknown): unknown {
  if (((bid === pId) ||
    (bid === 0n) ||
    dead.has(bid) ||
    modM.has(bid) ||
    (!(xaAirBlkParams(blk) === null)) ||
    (!al_truthy(xaAirOptLFdPlainBlkP(blk))))) {
    return null;
  } else {
    const rv = xaAirOptLIcRet1(blk);
    const insts = xaAirBlkInsts(blk);
    if (((!(rv === null)) && al_eq(xaAirVOpTag(rv), sym("var")) && (al_len(insts) === 1n))) {
      const ins = al_vec_ref(insts, 0n);
      const dsts = xaAirInstDsts(ins);
      const op0 = xaAirInstOp(ins);
      const op = (stringp(op0) ? op0 : al_str(op0));
      const args = xaAirInstArgs(ins);
      if ((al_equal(op, "h.const") &&
        pairp(dsts) &&
        (tail(dsts) === null) &&
        al_equal(xaAirVDstName(head(dsts)), xaAirVOpArg1(rv)) &&
        pairp(args) &&
        al_eq(head(head(args)), sym("imm-i")))) {
        const fr = xaAirOptLIcFresh(n, valtbl, blkidx, used);
        const fnm = head(fr);
        const nins = xaAirMkInst(
          [[fnm, xaAirVDstType(head(dsts))]],
          xaAirInstOp(ins),
          args,
          xaAirInstFacts(ins),
          xaAirInstSrc(ins),
          xaAirInstAttrs(ins)
        );
        return [xaAirListToVec([nins]), [sym("var"), fnm], tail(fr), mapPut(used, fnm, true)];
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Handle 2-ret if-conversion where at least one arm is a shared 1-inst `h.const` ret block (cloned with a fresh SSA name). */
// local
function xaAirOptLIcTryRet2Shared(blk: unknown, b: unknown, bt: unknown, be: unknown, tId: unknown, eId: unknown, tOk: unknown, eOk: unknown, cOp: unknown, cName: unknown, src: unknown, valtbl: unknown, blkidx: unknown, dead: unknown, modM: unknown, n: unknown, used: unknown): unknown {
  const vt0 = (al_truthy(tOk) ? xaAirOptLIcRet1(bt) : null);
  const ve0 = (al_truthy(eOk) ? xaAirOptLIcRet1(be) : null);
  const ct = (
    (!(vt0 === null))
      ? null
      : xaAirOptLIcSharedCret(bt, tId, b, dead, modM, valtbl, blkidx, n, used)
  );
  const n1 = ((ct === null) ? n : nth(2n, ct));
  const u1 = ((ct === null) ? used : nth(3n, ct));
  const ce = (
    (!(ve0 === null))
      ? null
      : xaAirOptLIcSharedCret(be, eId, b, dead, modM, valtbl, blkidx, n1, u1)
  );
  if (((tId === eId) || ((vt0 === null) && (ct === null)) || ((ve0 === null) && (ce === null)))) {
    return null;
  } else {
    const ti = ((ct === null) ? xaAirBlkInsts(bt) : nth(0n, ct));
    const ei = ((ce === null) ? xaAirBlkInsts(be) : nth(0n, ce));
    const vt = ((ct === null) ? vt0 : nth(1n, ct));
    const ve = ((ce === null) ? ve0 : nth(1n, ce));
    const n2 = ((ce === null) ? n1 : nth(2n, ce));
    const u2 = ((ce === null) ? u1 : nth(3n, ce));
    const dids = xaAppendFast(((ct === null) ? [tId] : null), ((ce === null) ? [eId] : null));
    if ((al_wrap((al_len(ti) + al_len(ei))) > 28n)) {
      return null;
    } else {
      const tm1 = xaAirOptLIcArmTypes(ei, 0n, al_len(ei), xaAirOptLIcArmTypes(ti, 0n, al_len(ti), new Map()));
      const fm1 = xaAirOptLIcArmFix(ei, 0n, al_len(ei), valtbl, xaAirOptLIcArmFix(ti, 0n, al_len(ti), valtbl, new Map()));
      const rty = xaAirOptLIcVarTy(vt, valtbl, tm1);
      const sr = (
        stringp(rty)
          ? xaAirOptLIcBuildSels(cOp, [rty], [vt], [ve], src, valtbl, blkidx, tm1, fm1, n2, u2, null, null)
          : null
      );
      if ((sr === null)) {
        return null;
      } else {
        const ninsts = xaAirOptLIcSpliceInsts(xaAirBlkInsts(blk), cName, ti, ei, nth(0n, sr));
        const nterm = xaAirMkTerm("ret", nth(1n, sr), src, null);
        return [
          xaAirMkBlk(
            xaAirBlkId(blk),
            xaAirBlkName(blk),
            xaAirBlkParams(blk),
            ninsts,
            nterm,
            xaAirBlkAttrs(blk)
          ),
          dids,
          nth(2n, sr),
          nth(3n, sr)
        ];
      }
    }
  }
}

/** Single-value `ret` operand of `blk`, or nil. */
// local
function xaAirOptLIcRet1(blk: unknown): unknown {
  const tm = xaAirBlkTerm(blk);
  const op = (
    (tm === null)
      ? ""
      : (() => {
        const o = xaAirTermOp(tm);
        if (stringp(o)) {
          return o;
        } else {
          return al_str(o);
        }
      })()
  );
  const args = ((tm === null) ? null : xaAirTermArgs(tm));
  if ((al_equal(op, "ret") && pairp(args) && (tail(args) === null))) {
    return head(args);
  } else {
    return null;
  }
}

/**
 * Attempt to if-convert block `b` into straight-line `l.select` (diamond to J, triangle to J, or 2-ret diamond).
 * Returns `(list new-blk dead-ids next-n used1)` or nil.
 */
// local
function xaAirOptLIcTryBlk(blk: unknown, b: unknown, blocks: unknown, blkidx: unknown, valtbl: unknown, ic: unknown, dead: unknown, modM: unknown, n: unknown, used: unknown): unknown {
  const tm = xaAirBlkTerm(blk);
  const op = (
    (tm === null)
      ? ""
      : (() => {
        const o = xaAirTermOp(tm);
        if (stringp(o)) {
          return o;
        } else {
          return al_str(o);
        }
      })()
  );
  const targs = (al_equal(op, "br") ? xaAirTermArgs(tm) : null);
  if ((!(pairp(targs) &&
    (xaListLen(targs) === 3n) &&
    al_eq(xaAirVOpTag(nth(0n, targs)), sym("var")) &&
    al_eq(xaAirVOpTag(nth(1n, targs)), sym("blk-ref")) &&
    al_eq(xaAirVOpTag(nth(2n, targs)), sym("blk-ref"))))) {
    return null;
  } else {
    const cOp = nth(0n, targs);
    const cName = xaAirVOpArg1(cOp);
    const tRef = nth(1n, targs);
    const eRef = nth(2n, targs);
    const tId = (blkidx.get(nth(1n, tRef)) ?? null);
    const eId = (blkidx.get(nth(1n, eRef)) ?? null);
    const tEa = nth(2n, tRef);
    const eEa = nth(2n, eRef);
    const src = xaAirTermSrc(tm);
    if (((tId === null) || (eId === null) || (tId === b) || (eId === b))) {
      return null;
    } else {
      const bt = al_vec_ref(blocks, tId);
      const be = al_vec_ref(blocks, eId);
      const tOk = ((tEa === null) ? xaAirOptLIcValidArmP(bt, tId, b, ic, dead, modM) : null);
      const eOk = ((eEa === null) ? xaAirOptLIcValidArmP(be, eId, b, ic, dead, modM) : null);
      const tj = (al_truthy(tOk) ? xaAirOptLFdJump(bt, blkidx) : null);
      const ej = (al_truthy(eOk) ? xaAirOptLFdJump(be, blkidx) : null);
      if ((al_truthy(tOk) &&
        al_truthy(eOk) &&
        (!(tId === eId)) &&
        (!(tj === null)) &&
        (!(ej === null)) &&
        (head(tj) === head(ej)))) {
        const jId = head(tj);
        const bj = al_vec_ref(blocks, jId);
        const jps = xaAirBlkParams(bj);
        const ti = xaAirBlkInsts(bt);
        const ei = xaAirBlkInsts(be);
        if (((!(jId === b)) &&
          (!(jId === 0n)) &&
          (!(jId === tId)) &&
          (!(jId === eId)) &&
          pairp(jps) &&
          (xaListLen(jps) <= 2n) &&
          (al_wrap((al_len(ti) + al_len(ei))) <= 14n))) {
          const tm1 = xaAirOptLIcArmTypes(ei, 0n, al_len(ei), xaAirOptLIcArmTypes(ti, 0n, al_len(ti), new Map()));
          const fm1 = xaAirOptLIcArmFix(ei, 0n, al_len(ei), valtbl, xaAirOptLIcArmFix(ti, 0n, al_len(ti), valtbl, new Map()));
          const sr = xaAirOptLIcBuildSels(cOp, jps, tail(tj), tail(ej), src, valtbl, blkidx, tm1, fm1, n, used, null, null);
          if ((sr === null)) {
            return null;
          } else {
            const ninsts = xaAirOptLIcSpliceInsts(xaAirBlkInsts(blk), cName, ti, ei, nth(0n, sr));
            const nterm = xaAirMkTerm("jump", [[sym("blk-ref"), xaAirBlkName(bj), nth(1n, sr)]], src, null);
            return [
              xaAirMkBlk(
                xaAirBlkId(blk),
                xaAirBlkName(blk),
                xaAirBlkParams(blk),
                ninsts,
                nterm,
                xaAirBlkAttrs(blk)
              ),
              [tId, eId],
              nth(2n, sr),
              nth(3n, sr)
            ];
          }
        } else {
          return null;
        }
      } else if (((tEa === null) &&
        (eEa === null) &&
        (!(tId === eId)) &&
        (!(xaAirOptLIcRet1(bt) === null)) &&
        (!(xaAirOptLIcRet1(be) === null)))) {
        return xaAirOptLIcTryRet2Shared(blk, b, bt, be, tId, eId, tOk, eOk, cOp, cName, src, valtbl, blkidx, dead, modM, n, used);
      } else if ((al_truthy(tOk) && (!(tj === null)) && (head(tj) === eId) && (!(eId === 0n)))) {
        const bj = be;
        const jps = xaAirBlkParams(bj);
        const ti = xaAirBlkInsts(bt);
        if ((pairp(jps) && (xaListLen(jps) <= 2n))) {
          const tm1 = xaAirOptLIcArmTypes(ti, 0n, al_len(ti), new Map());
          const fm1 = xaAirOptLIcArmFix(ti, 0n, al_len(ti), valtbl, new Map());
          const sr = xaAirOptLIcBuildSels(cOp, jps, tail(tj), eEa, src, valtbl, blkidx, tm1, fm1, n, used, null, null);
          if ((sr === null)) {
            return null;
          } else {
            const ninsts = xaAirOptLIcSpliceInsts(xaAirBlkInsts(blk), cName, ti, null, nth(0n, sr));
            const nterm = xaAirMkTerm("jump", [[sym("blk-ref"), xaAirBlkName(bj), nth(1n, sr)]], src, null);
            return [
              xaAirMkBlk(
                xaAirBlkId(blk),
                xaAirBlkName(blk),
                xaAirBlkParams(blk),
                ninsts,
                nterm,
                xaAirBlkAttrs(blk)
              ),
              [tId],
              nth(2n, sr),
              nth(3n, sr)
            ];
          }
        } else {
          return null;
        }
      } else if ((al_truthy(eOk) && (!(ej === null)) && (head(ej) === tId) && (!(tId === 0n)))) {
        const bj = bt;
        const jps = xaAirBlkParams(bj);
        const ei = xaAirBlkInsts(be);
        if ((pairp(jps) && (xaListLen(jps) <= 2n))) {
          const tm1 = xaAirOptLIcArmTypes(ei, 0n, al_len(ei), new Map());
          const fm1 = xaAirOptLIcArmFix(ei, 0n, al_len(ei), valtbl, new Map());
          const sr = xaAirOptLIcBuildSels(cOp, jps, tEa, tail(ej), src, valtbl, blkidx, tm1, fm1, n, used, null, null);
          if ((sr === null)) {
            return null;
          } else {
            const ninsts = xaAirOptLIcSpliceInsts(xaAirBlkInsts(blk), cName, null, ei, nth(0n, sr));
            const nterm = xaAirMkTerm("jump", [[sym("blk-ref"), xaAirBlkName(bj), nth(1n, sr)]], src, null);
            return [
              xaAirMkBlk(
                xaAirBlkId(blk),
                xaAirBlkName(blk),
                xaAirBlkParams(blk),
                ninsts,
                nterm,
                xaAirBlkAttrs(blk)
              ),
              [eId],
              nth(2n, sr),
              nth(3n, sr)
            ];
          }
        } else {
          return null;
        }
      } else if (((tId === eId) && (!(tId === 0n)))) {
        const bj = bt;
        const jps = xaAirBlkParams(bj);
        if ((pairp(jps) && (xaListLen(jps) <= 2n))) {
          const sr = xaAirOptLIcBuildSels(cOp, jps, tEa, eEa, src, valtbl, blkidx, new Map(), new Map(), n, used, null, null);
          if ((sr === null)) {
            return null;
          } else {
            const ninsts = xaAirOptLIcSpliceInsts(xaAirBlkInsts(blk), cName, null, null, nth(0n, sr));
            const nterm = xaAirMkTerm("jump", [[sym("blk-ref"), xaAirBlkName(bj), nth(1n, sr)]], src, null);
            return [
              xaAirMkBlk(
                xaAirBlkId(blk),
                xaAirBlkName(blk),
                xaAirBlkParams(blk),
                ninsts,
                nterm,
                xaAirBlkAttrs(blk)
              ),
              null,
              nth(2n, sr),
              nth(3n, sr)
            ];
          }
        } else {
          return null;
        }
      } else {
        return null;
      }
    }
  }
}

/** Add block IDs in `ids` to map `m`. */
// local
function xaAirOptLIcMarkDead(ids: unknown, m: unknown): unknown {
  if ((ids === null)) {
    return m;
  } else {
    return xaAirOptLIcMarkDead(tail(ids), mapPut(m, head(ids), true));
  }
}

/** Compute incoming edge count map across all blocks `b..nb-1`. */
export function xaAirOptLIcIncnts(blocks: unknown, b: unknown, nb: unknown, blkidx: unknown, ic: unknown): unknown {
  if ((b >= nb)) {
    return ic;
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blocks, b));
    return xaAirOptLIcIncnts(blocks, al_wrap((b + 1n)), nb, blkidx, ((tm === null) ? ic : xaAirOptLFdIncntOps(xaAirTermArgs(tm), blkidx, ic)));
  }
}

/** Scan all blocks for one if-conversion pass: `(list blks-m changed)`. */
// local
function xaAirOptLIcScan(blocks: unknown, b: unknown, nb: unknown, blkidx: unknown, valtbl: unknown, ic: unknown, dead: unknown, modM: unknown, n: unknown, used: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return cons(modM, chg);
  } else if (dead.has(b)) {
    return xaAirOptLIcScan(blocks, al_wrap((b + 1n)), nb, blkidx, valtbl, ic, dead, modM, n, used, chg);
  } else {
    const r = xaAirOptLIcTryBlk(al_vec_ref(blocks, b), b, blocks, blkidx, valtbl, ic, dead, modM, n, used);
    if ((r === null)) {
      return xaAirOptLIcScan(blocks, al_wrap((b + 1n)), nb, blkidx, valtbl, ic, dead, modM, n, used, chg);
    } else {
      return xaAirOptLIcScan(blocks, al_wrap((b + 1n)), nb, blkidx, valtbl, ic, xaAirOptLIcMarkDead(nth(1n, r), dead), mapPut(modM, b, nth(0n, r)), nth(2n, r), nth(3n, r), true);
    }
  }
}

/**
 * One bounded fixpoint iteration of pure-ALU diamond/triangle/2-ret if-conversion on `fn`.
 * True when any block in `blocks[b..nb-1]` contains an `h.case` body-edge instruction.
 */
// local
function xaAirOptLIcInstsHcaseP(insts: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_truthy((() => {
    const o = xaAirInstOp(al_vec_ref(insts, i));
    return al_equal((stringp(o) ? o : al_str(o)), "h.case");
  })())) {
    return true;
  } else {
    return xaAirOptLIcInstsHcaseP(insts, al_wrap((i + 1n)), n);
  }
}

export function xaAirOptLIcHasHcaseP(blocks: unknown, b: unknown, nb: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    if (al_truthy(xaAirOptLIcInstsHcaseP(insts, 0n, al_len(insts)))) {
      return true;
    } else {
      return xaAirOptLIcHasHcaseP(blocks, al_wrap((b + 1n)), nb);
    }
  }
}

// local
function xaAirOptLIfconvIter(fn: unknown, left: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  if (((left <= 0n) ||
    (nb < 3n) ||
    al_truthy(xaAirOptHasHandlerP(blocks, 0n, nb)) ||
    al_truthy(xaAirOptLIcHasHcaseP(blocks, 0n, nb)))) {
    return fn;
  } else {
    const blkidx = xaAirFnBlkidx(fn);
    const valtbl = xaAirFnValtbl(fn);
    const ic = xaAirOptLIcIncnts(blocks, 0n, nb, blkidx, new Map());
    const r = xaAirOptLIcScan(blocks, 0n, nb, blkidx, valtbl, ic, new Map(), new Map(), 0n, new Map(), null);
    if ((tail(r) === null)) {
      return fn;
    } else {
      const nblks = xaAirOptLFdRebuild(blocks, 0n, nb, head(r), null);
      const fn1 = xaAirOptLFnCore(xaAirOptPruneUnreachable(xaAirOptRebuildFnBi(fn, nblks, blkidx)));
      return xaAirOptLIfconvIter(fn1, al_wrap((left - 1n)));
    }
  }
}

/** Public AIR-L pass: convert small pure-ALU diamonds, triangles, and 2-ret diamonds into branchless `l.select`. */
export function xaAirOptLIfconvFn(fn: unknown): unknown {
  if ((!(al_truthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "loop-opt"))))) {
    return fn;
  } else {
    return xaAirOptLIfconvIter(fn, 6n);
  }
}

/** Self-test Cycle 3 AIR-L straight-line/loop-splice guards: forged `(fix)` param facts and immediate-return identity calls stay sound. */
export function xaAirOptLC3Selftest(): unknown {
  const s1 = ("(air-module c3_sl_fix\n" + "  (func h_fix ((x val (fix))) -> (val) (attrs loop-opt)\n" + "    (block e ((x val (fix))) (= (b i64) (l.val.bits x)) (= (r val) (l.fix.word b) (attr tag0 t)) (ret r)))\n" + "  (func id_i ((x i64)) -> (i64) (attrs loop-opt)\n" + "    (block e ((x i64)) (ret x)))\n" + "  (func lp_fix ((x val (fix)) (n i64)) -> (val) (attrs (effects div) loop-opt)\n" + "    (block e ((x val (fix)) (n i64)) (jump (h x n)))\n" + "    (block h ((px val (fix)) (pn i64)) (attrs loop-header) (= (c b1) (l.le pn (i 0))) (br c d s))\n" + "    (block s () (= (nn i64) (l.sub pn (i 1))) (jump (h px nn)))\n" + "    (block d () (ret px)))\n" + "  (func caller ((v val) (c b1) (y i64) (n i64)) -> (val) (attrs (effects trap div) loop-opt)\n" + "    (block e ((v val) (c b1) (y i64) (n i64))\n" + "      (= (a val) (call (sym h_fix) v))\n" + "      (= (k i64) (call (sym id_i) (i 42)))\n" + "      (= (z i64) (l.select c k y))\n" + "      (= (b val) (call (sym lp_fix) a z))\n" + "      (ret b))))\n");
  const p1 = xaAirParseStr(s1);
  const fns1 = (al_truthy(xaAirErrP(p1)) ? null : xaAirOptLInlineStraightMod(xaAirModFuncs(tail(p1))));
  const fc = ((fns1 === null) ? null : xaAirOptStFindFnLoop(fns1, "caller"));
  const vr = ((fns1 === null) ? null : xaAirVerifyMod(xaAirMkMod("c3_sl_fix", null, fns1, null)));
  const ok = (
    al_bool((!(fc === null))) &&
    (
      al_bool((!(vr === null))) &&
      (
        al_bool((!(head(vr) === null))) &&
        (
          al_bool((xaAirOptStCountCallee(fc, "h_fix") === 1n)) &&
          (
            al_bool((xaAirOptStCountCallee(fc, "id_i") === 1n)) &&
            al_bool((xaAirOptStCountCallee(fc, "lp_fix") === 1n))
          )
        )
      )
    )
  );
  return append(
    xaAirOptLicmStFails([xaAirOptLicmStCheck(ok, "c3-sl-fix-imm-loop-guards")], null),
    xaAirOptR2Selftest()
  );
}

/** True when `v` is a non-negative 60-bit fixnum safe for `fxand`/`fxor` (bitwise OR) without sign/bignum overflow. */
// local
function xaAirOptLAfU60P(v: unknown): unknown {
  return (
    numberp(v) &&
    (al_bool((!f64p(v))) && (al_bool((v >= 0n)) && al_bool((v <= 1152921504606846975n))))
  );
}

/** True when `v` is a signed 60-bit fixnum. */
export function xaAirOptLAfS60P(v: unknown): unknown {
  return (
    numberp(v) &&
    (
      al_bool((!f64p(v))) &&
      (al_bool((v >= -1152921504606846976n)) && al_bool((v <= 1152921504606846975n)))
    )
  );
}

/** True when `m` is an exact power of two in `[1, 2^60 - 1]`. */
// local
function xaAirOptLAfPow2P(m: unknown): unknown {
  return (
    al_truthy(xaAirOptLAfU60P(m))
      ? (al_bool((m > 0n)) && al_bool(((m & al_wrap((m - 1n))) === 0n)))
      : null
  );
}

/** Shift non-negative 60-bit mask `m` left by `sh` bits (`0 < sh < 60`), returning nil on overflow past bit 59. */
// local
function xaAirOptLAfShlU60(m: unknown, sh: unknown): unknown {
  if (((!al_truthy(xaAirOptLAfU60P(m))) || (!numberp(sh)) || f64p(sh) || (sh <= 0n) || (sh >= 60n))) {
    return null;
  } else if ((m <= (1152921504606846975n >> (sh & 63n)))) {
    return al_wrap((m << (sh & 63n)));
  } else {
    return null;
  }
}

/** Allocate a fresh SSA name `_af_<k>` absent from `valtbl` and `used`. Returns `(list name next-k used1)`. */
// local
function xaAirOptLAfFresh(pfx: unknown, k: unknown, valtbl: unknown, used: unknown): unknown {
  const nm = (pfx + al_str(k));
  if ((valtbl.has(nm) || used.has(nm))) {
    return xaAirOptLAfFresh(pfx, al_wrap((k + 1n)), valtbl, used);
  } else {
    return [nm, al_wrap((k + 1n)), mapPut(used, nm, true)];
  }
}

/** Build function-wide single-dst SSA definition map `var-name -> inst` across blocks `b..nb-1`. */
// local
function xaAirOptLAfFdefInsts(insts: unknown, i: unknown, n: unknown, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const ins = al_vec_ref(insts, i);
    const dsts = xaAirInstDsts(ins);
    return xaAirOptLAfFdefInsts(insts, al_wrap((i + 1n)), n, ((pairp(dsts) && (tail(dsts) === null)) ? mapPut(m, xaAirVDstName(head(dsts)), ins) : m));
  }
}

export function xaAirOptLAfFdefBlks(blks: unknown, b: unknown, nb: unknown, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blks, b));
    return xaAirOptLAfFdefBlks(blks, al_wrap((b + 1n)), nb, xaAirOptLAfFdefInsts(insts, 0n, al_len(insts), m));
  }
}

/** Match `(var, imm-i)` in either order of binary `args`; returns `(cons var-name imm-val)` or nil. */
export function xaAirOptLAfVarImm(args: unknown): unknown {
  if ((!(pairp(args) && pairp(tail(args)) && (tail(tail(args)) === null)))) {
    return null;
  } else {
    const a0 = nth(0n, args);
    const a1 = nth(1n, args);
    if ((al_eq(xaAirVOpTag(a0), sym("var")) && al_eq(xaAirVOpTag(a1), sym("imm-i")))) {
      return cons(xaAirVOpArg1(a0), xaAirVOpArg1(a1));
    } else if ((al_eq(xaAirVOpTag(a1), sym("var")) && al_eq(xaAirVOpTag(a0), sym("imm-i")))) {
      return cons(xaAirVOpArg1(a1), xaAirVOpArg1(a0));
    } else {
      return null;
    }
  }
}

/** Tail-recursively decompose `opnd` into `(list base-var mask-bits const-bits)` over `l.and`/`l.or` with u60 masks. */
// local
function xaAirOptLAfOrDecompWl(wl: unknown, fdef: unknown, xAcc: unknown, mAcc: unknown, kAcc: unknown, rem: unknown): unknown {
  if ((wl === null)) {
    return [xAcc, mAcc, kAcc];
  } else if ((rem <= 0n)) {
    return null;
  } else {
    const opnd = head(wl);
    const rest = tail(wl);
    const tg = xaAirVOpTag(opnd);
    if (al_eq(tg, sym("imm-i"))) {
      const k = xaAirVOpArg1(opnd);
      if (al_truthy(xaAirOptLAfU60P(k))) {
        return xaAirOptLAfOrDecompWl(rest, fdef, xAcc, mAcc, (kAcc | k), al_wrap((rem - 1n)));
      } else {
        return null;
      }
    } else if (al_eq(tg, sym("var"))) {
      const di = (fdef.get(xaAirVOpArg1(opnd)) ?? null);
      if ((di === null)) {
        return null;
      } else {
        const op0 = xaAirInstOp(di);
        const op = (stringp(op0) ? op0 : al_str(op0));
        const as = xaAirInstArgs(di);
        if (al_equal(op, "l.and")) {
          const vi = xaAirOptLAfVarImm(as);
          if (((!(vi === null)) &&
            al_truthy(xaAirOptLAfU60P(tail(vi))) &&
            ((xAcc === null) || al_equal(xAcc, head(vi))))) {
            return xaAirOptLAfOrDecompWl(rest, fdef, head(vi), (mAcc | tail(vi)), kAcc, al_wrap((rem - 1n)));
          } else {
            return null;
          }
        } else if ((al_equal(op, "l.or") && (xaListLen(as) === 2n))) {
          return xaAirOptLAfOrDecompWl(cons(nth(0n, as), cons(nth(1n, as), rest)), fdef, xAcc, mAcc, kAcc, al_wrap((rem - 1n)));
        } else {
          return null;
        }
      }
    } else {
      return null;
    }
  }
}

// local
function xaAirOptLAfOrDecomp(opnd: unknown, fdef: unknown, depth: unknown): unknown {
  return xaAirOptLAfOrDecompWl([opnd], fdef, null, 0n, 0n, al_wrap((depth * 4n)));
}

/** Try 4A.1 OR-mask merge on `ins`; returns `(list rev-new-insts next-k used1)` or nil. */
// local
function xaAirOptLAfTryOrMask(ins: unknown, d0: unknown, fdef: unknown, valtbl: unknown, k: unknown, used: unknown): unknown {
  const as = xaAirInstArgs(ins);
  if ((!(al_equal(al_str(xaAirVDstType(d0)), "i64") && (xaListLen(as) === 2n)))) {
    return null;
  } else {
    const r0 = xaAirOptLAfOrDecomp(nth(0n, as), fdef, 10n);
    if ((r0 === null)) {
      return null;
    } else {
      const r1 = xaAirOptLAfOrDecomp(nth(1n, as), fdef, 10n);
      if ((r1 === null)) {
        return null;
      } else {
        const x0 = nth(0n, r0);
        const x1 = nth(0n, r1);
        const x = ((x0 === null) ? x1 : x0);
        if (((x === null) || ((!(x0 === null)) && (!(x1 === null)) && (!(al_equal(x0, x1)))))) {
          return null;
        } else {
          const mRaw = (nth(1n, r0) | nth(1n, r1));
          const k0 = nth(2n, r0);
          const k1 = nth(2n, r1);
          const kRaw = (k0 | k1);
          const mEff = al_wrap((mRaw - (mRaw & kRaw)));
          const worth = (
            (al_bool((!(x0 === null))) && al_bool((!(x1 === null)))) ||
            (al_bool((!((mRaw & kRaw) === 0n))) || (al_bool((!(k0 === 0n))) && al_bool((!(k1 === 0n)))))
          );
          const src = xaAirInstSrc(ins);
          const dsts = xaAirInstDsts(ins);
          if ((!al_truthy(worth))) {
            return null;
          } else if ((mEff === 0n)) {
            return [[xaAirMkInst(dsts, "l.or", [[sym("imm-i"), kRaw], [sym("imm-i"), 0n]], null, src, null)], k, used];
          } else if ((kRaw === 0n)) {
            return [[xaAirMkInst(dsts, "l.and", [[sym("var"), x], [sym("imm-i"), mEff]], null, src, null)], k, used];
          } else {
            const fr = xaAirOptLAfFresh("_af_", k, valtbl, used);
            const i1 = xaAirMkInst(
              [[nth(0n, fr), "i64"]],
              "l.and",
              [[sym("var"), x], [sym("imm-i"), mEff]],
              null,
              src,
              null
            );
            const i2 = xaAirMkInst(dsts, "l.or", [[sym("var"), nth(0n, fr)], [sym("imm-i"), kRaw]], null, src, null);
            return [[i2, i1], nth(1n, fr), nth(2n, fr)];
          }
        }
      }
    }
  }
}

/** Try 4A.2 shifted single-bit equality fold `((x >> sh) & m) == {0, m}` -> `(x & (m << sh)) {==, !=} 0`. */
// local
function xaAirOptLAfTryShbit(ins: unknown, op: unknown, d0: unknown, fdef: unknown, valtbl: unknown, k: unknown, used: unknown): unknown {
  const vi = xaAirOptLAfVarImm(xaAirInstArgs(ins));
  if (((vi === null) || (!(al_equal(al_str(xaAirVDstType(d0)), "b1"))))) {
    return null;
  } else {
    const kv = tail(vi);
    const ai = (fdef.get(head(vi)) ?? null);
    const aop = (
      (ai === null)
        ? ""
        : (() => {
          const o = xaAirInstOp(ai);
          if (stringp(o)) {
            return o;
          } else {
            return al_str(o);
          }
        })()
    );
    if ((!(al_equal(aop, "l.and")))) {
      return null;
    } else {
      const avi = xaAirOptLAfVarImm(xaAirInstArgs(ai));
      if (((avi === null) ||
        (!al_truthy(xaAirOptLAfPow2P(tail(avi)))) ||
        (!((kv === 0n) || (kv === tail(avi)))))) {
        return null;
      } else {
        const m = tail(avi);
        const si = (fdef.get(head(avi)) ?? null);
        const sop = (
          (si === null)
            ? ""
            : (() => {
              const o = xaAirInstOp(si);
              if (stringp(o)) {
                return o;
              } else {
                return al_str(o);
              }
            })()
        );
        const sas = ((si === null) ? null : xaAirInstArgs(si));
        if ((!((al_equal(sop, "l.sar") || al_equal(sop, "l.shr")) &&
          (xaListLen(sas) === 2n) &&
          al_eq(xaAirVOpTag(nth(0n, sas)), sym("var")) &&
          al_eq(xaAirVOpTag(nth(1n, sas)), sym("imm-i"))))) {
          return null;
        } else {
          const xv = xaAirVOpArg1(nth(0n, sas));
          const sh = xaAirVOpArg1(nth(1n, sas));
          const m2 = (al_equal(al_str(xaAirVOpType(nth(0n, sas), valtbl)), "i64") ? xaAirOptLAfShlU60(m, sh) : null);
          if ((m2 === null)) {
            return null;
          } else {
            const fr = xaAirOptLAfFresh("_af_", k, valtbl, used);
            const src = xaAirInstSrc(ins);
            const nop = ((kv === 0n) ? op : (al_equal(op, "l.eq") ? "l.ne" : "l.eq"));
            const i1 = xaAirMkInst(
              [[nth(0n, fr), "i64"]],
              "l.and",
              [[sym("var"), xv], [sym("imm-i"), m2]],
              null,
              src,
              null
            );
            const i2 = xaAirMkInst(
              xaAirInstDsts(ins),
              nop,
              [[sym("var"), nth(0n, fr)], [sym("imm-i"), 0n]],
              null,
              src,
              null
            );
            return [[i2, i1], nth(1n, fr), nth(2n, fr)];
          }
        }
      }
    }
  }
}

/** Match a constant `0` or `1` operand of type `val` (`h.const (i 0|1)`) or `i64` (`imm-i 0|1`). */
// local
function xaAirOptLAfConst01(opnd: unknown, ty: unknown, fdef: unknown): unknown {
  if (al_equal(ty, "i64")) {
    if ((al_eq(xaAirVOpTag(opnd), sym("imm-i")) &&
      ((xaAirVOpArg1(opnd) === 0n) || (xaAirVOpArg1(opnd) === 1n)))) {
      return xaAirVOpArg1(opnd);
    } else {
      return null;
    }
  } else if ((al_equal(ty, "val") && al_eq(xaAirVOpTag(opnd), sym("var")))) {
    const di = (fdef.get(xaAirVOpArg1(opnd)) ?? null);
    if (((!(di === null)) &&
      al_equal(al_str(xaAirInstOp(di)), "h.const") &&
      pairp(xaAirInstArgs(di)) &&
      al_eq(xaAirVOpTag(head(xaAirInstArgs(di))), sym("imm-i")))) {
      const v = xaAirVOpArg1(head(xaAirInstArgs(di)));
      if (((v === 0n) || (v === 1n))) {
        return v;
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

/**
 * Walk a conjunction `l.select` chain rooted at `ins` returning `{1, 0}` of type `ty` (`val` or `i64`).
 * Returns reversed list of `b1` condition var-names (len >= 2) or nil.
 */
// local
function xaAirOptLAfSelChain(ins: unknown, ty: unknown, bdef: unknown, acc: unknown, depth: unknown): unknown {
  if (((ins === null) || (depth <= 0n))) {
    return null;
  } else {
    const op0 = xaAirInstOp(ins);
    const op = (stringp(op0) ? op0 : al_str(op0));
    const as = xaAirInstArgs(ins);
    if ((!(al_equal(op, "l.select") &&
      (xaListLen(as) === 3n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var"))))) {
      return null;
    } else {
      const cn = xaAirVOpArg1(nth(0n, as));
      const ta = nth(1n, as);
      const fa = nth(2n, as);
      if ((!(al_equal(xaAirOptLAfConst01(fa, ty, bdef), 0n)))) {
        return null;
      } else {
        const tv = xaAirOptLAfConst01(ta, ty, bdef);
        if (al_equal(tv, 1n)) {
          if (pairp(acc)) {
            return cons(cn, acc);
          } else {
            return null;
          }
        } else if (al_eq(xaAirVOpTag(ta), sym("var"))) {
          return xaAirOptLAfSelChain((bdef.get(xaAirVOpArg1(ta)) ?? null), ty, bdef, cons(cn, acc), al_wrap((depth - 1n)));
        } else {
          return null;
        }
      }
    }
  }
}

/** Collect inner `l.select` var names consumed by another `l.select` in the same block so only chain roots rewrite. */
// local
function xaAirOptLAfSelInner(insts: unknown, i: unknown, n: unknown, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const ins = al_vec_ref(insts, i);
    const op0 = xaAirInstOp(ins);
    const op = (stringp(op0) ? op0 : al_str(op0));
    const as = xaAirInstArgs(ins);
    return xaAirOptLAfSelInner(insts, al_wrap((i + 1n)), n, (
      (al_equal(op, "l.select") &&
        (xaListLen(as) === 3n) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("var")))
        ? mapPut(m, xaAirVOpArg1(nth(1n, as)), true)
        : m
    ));
  }
}

/** Match `c = (l.ge (var x) (imm-i 0))` or `(l.le (imm-i 0) (var x))` on `i64` `x`; returns `x` or nil. */
// local
function xaAirOptLAfGe0Var(cn: unknown, fdef: unknown, valtbl: unknown): unknown {
  const di = (fdef.get(cn) ?? null);
  if ((di === null)) {
    return null;
  } else {
    const op0 = xaAirInstOp(di);
    const op = (stringp(op0) ? op0 : al_str(op0));
    const as = xaAirInstArgs(di);
    if ((al_equal(op, "l.ge") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_equal(nth(1n, as), [sym("imm-i"), 0n]) &&
      al_equal(al_str(xaAirVOpType(nth(0n, as), valtbl)), "i64"))) {
      return xaAirVOpArg1(nth(0n, as));
    } else if ((al_equal(op, "l.le") &&
      (xaListLen(as) === 2n) &&
      al_equal(nth(0n, as), [sym("imm-i"), 0n]) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_equal(al_str(xaAirVOpType(nth(1n, as), valtbl)), "i64"))) {
      return xaAirVOpArg1(nth(1n, as));
    } else {
      return null;
    }
  }
}

/** Partition condition vars `cs` into `(cons ge0-xs other-cs)`. */
// local
function xaAirOptLAfPartGe0(cs: unknown, fdef: unknown, valtbl: unknown, gx: unknown, oc: unknown): unknown {
  if ((cs === null)) {
    return cons(reverse(gx), reverse(oc));
  } else {
    const x = xaAirOptLAfGe0Var(head(cs), fdef, valtbl);
    if ((x === null)) {
      return xaAirOptLAfPartGe0(tail(cs), fdef, valtbl, gx, cons(head(cs), oc));
    } else {
      return xaAirOptLAfPartGe0(tail(cs), fdef, valtbl, cons(x, gx), oc);
    }
  }
}

/** Emit `l.or` chain over `xs` (`len >= 2`) onto `acc`; returns `(list res-var rev-acc next-k used1)`. */
// local
function xaAirOptLAfEmitOrXs(cur: unknown, xs: unknown, src: unknown, valtbl: unknown, k: unknown, used: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return [cur, acc, k, used];
  } else {
    const fr = xaAirOptLAfFresh("_af_", k, valtbl, used);
    const ni = xaAirMkInst(
      [[nth(0n, fr), "i64"]],
      "l.or",
      [[sym("var"), cur], [sym("var"), head(xs)]],
      null,
      src,
      null
    );
    return xaAirOptLAfEmitOrXs(nth(0n, fr), tail(xs), src, valtbl, nth(1n, fr), nth(2n, fr), cons(ni, acc));
  }
}

/** Emit `l.zext b1 -> i64` + `l.and` conjunction over `cs` (`len >= 1`); returns `(list res-var rev-acc next-k used1)`. */
// local
function xaAirOptLAfEmitAndCs(cur: unknown, cs: unknown, src: unknown, valtbl: unknown, k: unknown, used: unknown, acc: unknown): unknown {
  if ((cs === null)) {
    return [cur, acc, k, used];
  } else {
    const f1 = xaAirOptLAfFresh("_af_", k, valtbl, used);
    const iz = xaAirMkInst(
      [[nth(0n, f1), "i64"]],
      "l.zext",
      [[sym("imm-type"), "i64"], [sym("var"), head(cs)]],
      null,
      src,
      null
    );
    if ((cur === null)) {
      return xaAirOptLAfEmitAndCs(nth(0n, f1), tail(cs), src, valtbl, nth(1n, f1), nth(2n, f1), cons(iz, acc));
    } else {
      const f2 = xaAirOptLAfFresh("_af_", nth(1n, f1), valtbl, nth(2n, f1));
      const ia = xaAirMkInst(
        [[nth(0n, f2), "i64"]],
        "l.and",
        [[sym("var"), cur], [sym("var"), nth(0n, f1)]],
        null,
        src,
        null
      );
      return xaAirOptLAfEmitAndCs(nth(0n, f2), tail(cs), src, valtbl, nth(1n, f2), nth(2n, f2), cons(ia, cons(iz, acc)));
    }
  }
}

/** Try 4A.4 boolean `l.select` conjunction + sign-bit OR fold on root `ins`. */
// local
function xaAirOptLAfTryBoolSel(ins: unknown, d0: unknown, bdef: unknown, fdef: unknown, inner: unknown, valtbl: unknown, k: unknown, used: unknown): unknown {
  const dn = xaAirVDstName(d0);
  const ty = al_str(xaAirVDstType(d0));
  if ((inner.has(dn) || (!(al_equal(ty, "val") || al_equal(ty, "i64"))))) {
    return null;
  } else {
    const cs = xaAirOptLAfSelChain(ins, ty, bdef, null, 16n);
    if (((cs === null) || (xaListLen(cs) < 2n))) {
      return null;
    } else {
      const pt = xaAirOptLAfPartGe0(cs, fdef, valtbl, null, null);
      const gx = head(pt);
      const oc = tail(pt);
      const src = xaAirInstSrc(ins);
      const rGe = (
        (xaListLen(gx) >= 2n)
          ? (() => {
            const ro = xaAirOptLAfEmitOrXs(head(gx), tail(gx), src, valtbl, k, used, null);
            const fc = xaAirOptLAfFresh("_af_", nth(2n, ro), valtbl, nth(3n, ro));
            const ic = xaAirMkInst(
              [[nth(0n, fc), "b1"]],
              "l.ge",
              [[sym("var"), nth(0n, ro)], [sym("imm-i"), 0n]],
              null,
              src,
              null
            );
            return [cons(nth(0n, fc), oc), cons(ic, nth(1n, ro)), nth(1n, fc), nth(2n, fc)];
          })()
          : [cs, null, k, used]
      );
      const ra = xaAirOptLAfEmitAndCs(null, nth(0n, rGe), src, valtbl, nth(2n, rGe), nth(3n, rGe), nth(1n, rGe));
      if (al_equal(ty, "i64")) {
        const icp = xaAirMkInst(
          xaAirInstDsts(ins),
          "l.or",
          [[sym("var"), nth(0n, ra)], [sym("imm-i"), 0n]],
          null,
          src,
          null
        );
        return [cons(icp, nth(1n, ra)), nth(2n, ra), nth(3n, ra)];
      } else {
        const fsh = xaAirOptLAfFresh("_af_", nth(2n, ra), valtbl, nth(3n, ra));
        const ish = xaAirMkInst(
          [[nth(0n, fsh), "i64"]],
          "l.shl",
          [[sym("var"), nth(0n, ra)], [sym("imm-i"), 3n]],
          null,
          src,
          null
        );
        const ifx = xaAirMkInst(
          xaAirInstDsts(ins),
          "l.fix.word",
          [[sym("var"), nth(0n, fsh)]],
          ["fix"],
          src,
          [["tag0", true]]
        );
        return [cons(ifx, cons(ish, nth(1n, ra))), nth(1n, fsh), nth(2n, fsh)];
      }
    }
  }
}

/** Try B2.1 two-constant `l.add.ovf`/`l.sub.ovf` fold (s60 operands guarantee zero 64-bit signed overflow). */
// local
function xaAirOptLAfTryConstOvf(ins: unknown, op: unknown, dsts: unknown, k: unknown, used: unknown): unknown {
  const as = xaAirInstArgs(ins);
  if ((!((al_equal(op, "l.add.ovf") || al_equal(op, "l.sub.ovf")) &&
    (xaListLen(dsts) === 2n) &&
    (xaListLen(as) === 2n) &&
    (xaAirInstFacts(ins) === null) &&
    (xaAirInstAttrs(ins) === null) &&
    al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-i")) &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
    al_equal(al_str(xaAirVDstType(nth(0n, dsts))), "i64") &&
    al_equal(al_str(xaAirVDstType(nth(1n, dsts))), "b1")))) {
    return null;
  } else {
    const a = xaAirVOpArg1(nth(0n, as));
    const b = xaAirVOpArg1(nth(1n, as));
    if ((!(al_truthy(xaAirOptLAfS60P(a)) && al_truthy(xaAirOptLAfS60P(b))))) {
      return null;
    } else {
      const res = (al_equal(op, "l.add.ovf") ? (a + b) : (a - b));
      const src = xaAirInstSrc(ins);
      const i1 = xaAirMkInst([nth(0n, dsts)], "l.or", [[sym("imm-i"), res], [sym("imm-i"), 0n]], null, src, null);
      const i2 = xaAirMkInst([nth(1n, dsts)], "l.ne", [[sym("imm-i"), 0n], [sym("imm-i"), 0n]], null, src, null);
      return [[i2, i1], k, used];
    }
  }
}

/** True when `vn` is defined by `(l.sext (type i64) i32_var)` (strictly `[-2^31, 2^31-1]`). */
// local
function xaAirOptLAfSext32P(vn: unknown, fdef: unknown, valtbl: unknown): unknown {
  const di = (fdef.get(vn) ?? null);
  return (
    (!(di === null))
      ? (
        al_equal(al_str(xaAirInstOp(di)), "l.sext")
          ? (() => {
            const as = xaAirInstArgs(di);
            return (
              al_bool((xaListLen(as) === 2n)) &&
              (
                al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
                al_equal(al_str(xaAirVOpType(nth(1n, as), valtbl)), "i32")
              )
            );
          })()
          : null
      )
      : null
  );
}

/**
 * Strictly tail-recursive worklist check that every var in `wl` lies in `[-2^32, 2^32]`
 * (`sext i32`, `add`/`sub` of two `sext i32`, negated, or `l.select` of two).
 */
// local
function xaAirOptLAfS32xWl(wl: unknown, fdef: unknown, valtbl: unknown, rem: unknown): unknown {
  if ((wl === null)) {
    return true;
  } else if ((rem <= 0n)) {
    return null;
  } else if (al_truthy(xaAirOptLAfSext32P(head(wl), fdef, valtbl))) {
    return xaAirOptLAfS32xWl(tail(wl), fdef, valtbl, al_wrap((rem - 1n)));
  } else {
    const di = (fdef.get(head(wl)) ?? null);
    if ((di === null)) {
      return null;
    } else {
      const op = al_str(xaAirInstOp(di));
      const as = xaAirInstArgs(di);
      if (((al_equal(op, "l.add") || al_equal(op, "l.sub")) &&
        (xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
        al_truthy(xaAirOptLAfSext32P(xaAirVOpArg1(nth(0n, as)), fdef, valtbl)) &&
        al_truthy(xaAirOptLAfSext32P(xaAirVOpArg1(nth(1n, as)), fdef, valtbl)))) {
        return xaAirOptLAfS32xWl(tail(wl), fdef, valtbl, al_wrap((rem - 1n)));
      } else if ((al_equal(op, "l.sub") &&
        (xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-i")) &&
        (xaAirVOpArg1(nth(0n, as)) === 0n) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("var")))) {
        return xaAirOptLAfS32xWl(cons(xaAirVOpArg1(nth(1n, as)), tail(wl)), fdef, valtbl, al_wrap((rem - 1n)));
      } else if ((al_equal(op, "l.select") &&
        (xaListLen(as) === 3n) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(2n, as)), sym("var")))) {
        return xaAirOptLAfS32xWl(cons(xaAirVOpArg1(nth(1n, as)), cons(xaAirVOpArg1(nth(2n, as)), tail(wl))), fdef, valtbl, al_wrap((rem - 1n)));
      } else {
        return null;
      }
    }
  }
}

// local
function xaAirOptLAfS32xP(vn: unknown, fdef: unknown, valtbl: unknown): unknown {
  return xaAirOptLAfS32xWl([vn], fdef, valtbl, 16n);
}

/** If `vn` is `(l.shl src (i 3))` with `s32x` `src`, return `src` var name; else nil. */
// local
function xaAirOptLAfShl3S32x(vn: unknown, fdef: unknown, valtbl: unknown): unknown {
  const di = (fdef.get(vn) ?? null);
  if ((di === null)) {
    return null;
  } else {
    const op = al_str(xaAirInstOp(di));
    const as = xaAirInstArgs(di);
    if ((al_equal(op, "l.shl") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      (xaAirVOpArg1(nth(1n, as)) === 3n) &&
      al_truthy(xaAirOptLAfS32xP(xaAirVOpArg1(nth(0n, as)), fdef, valtbl)))) {
      return xaAirVOpArg1(nth(0n, as));
    } else {
      return null;
    }
  }
}

/** Try B2.3 `sext i32` + `l.shl _ 3` shift cancellation (`add`/`sub 0`/`select`/`sar`/`cmp`). */
// local
function xaAirOptLAfTryShl3(ins: unknown, op: unknown, d0: unknown, fdef: unknown, valtbl: unknown, k: unknown, used: unknown): unknown {
  const as = xaAirInstArgs(ins);
  const src = xaAirInstSrc(ins);
  const dsts = xaAirInstDsts(ins);
  if ((al_equal(op, "l.add") &&
    al_equal(al_str(xaAirVDstType(d0)), "i64") &&
    (xaListLen(as) === 2n) &&
    al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("var")))) {
    const a = xaAirOptLAfShl3S32x(xaAirVOpArg1(nth(0n, as)), fdef, valtbl);
    const b = xaAirOptLAfShl3S32x(xaAirVOpArg1(nth(1n, as)), fdef, valtbl);
    if (((!(a === null)) &&
      (!(b === null)) &&
      al_truthy(xaAirOptLAfSext32P(a, fdef, valtbl)) &&
      al_truthy(xaAirOptLAfSext32P(b, fdef, valtbl)))) {
      const fr = xaAirOptLAfFresh("_af_", k, valtbl, used);
      const i1 = xaAirMkInst([[nth(0n, fr), "i64"]], "l.add", [[sym("var"), a], [sym("var"), b]], null, src, null);
      const i2 = xaAirMkInst(dsts, "l.shl", [[sym("var"), nth(0n, fr)], [sym("imm-i"), 3n]], null, src, null);
      return [[i2, i1], nth(1n, fr), nth(2n, fr)];
    } else {
      return null;
    }
  } else if ((al_equal(op, "l.sub") &&
    al_equal(al_str(xaAirVDstType(d0)), "i64") &&
    (xaListLen(as) === 2n) &&
    al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-i")) &&
    (xaAirVOpArg1(nth(0n, as)) === 0n) &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("var")))) {
    const a = xaAirOptLAfShl3S32x(xaAirVOpArg1(nth(1n, as)), fdef, valtbl);
    if ((a === null)) {
      return null;
    } else {
      const fr = xaAirOptLAfFresh("_af_", k, valtbl, used);
      const i1 = xaAirMkInst([[nth(0n, fr), "i64"]], "l.sub", [[sym("imm-i"), 0n], [sym("var"), a]], null, src, null);
      const i2 = xaAirMkInst(dsts, "l.shl", [[sym("var"), nth(0n, fr)], [sym("imm-i"), 3n]], null, src, null);
      return [[i2, i1], nth(1n, fr), nth(2n, fr)];
    }
  } else if ((al_equal(op, "l.select") &&
    al_equal(al_str(xaAirVDstType(d0)), "i64") &&
    (xaListLen(as) === 3n) &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
    al_eq(xaAirVOpTag(nth(2n, as)), sym("var")))) {
    const a = xaAirOptLAfShl3S32x(xaAirVOpArg1(nth(1n, as)), fdef, valtbl);
    const b = xaAirOptLAfShl3S32x(xaAirVOpArg1(nth(2n, as)), fdef, valtbl);
    if (((!(a === null)) && (!(b === null)))) {
      const fr = xaAirOptLAfFresh("_af_", k, valtbl, used);
      const i1 = xaAirMkInst(
        [[nth(0n, fr), "i64"]],
        "l.select",
        [nth(0n, as), [sym("var"), a], [sym("var"), b]],
        null,
        src,
        null
      );
      const i2 = xaAirMkInst(dsts, "l.shl", [[sym("var"), nth(0n, fr)], [sym("imm-i"), 3n]], null, src, null);
      return [[i2, i1], nth(1n, fr), nth(2n, fr)];
    } else {
      return null;
    }
  } else if ((al_equal(op, "l.sar") &&
    al_equal(al_str(xaAirVDstType(d0)), "i64") &&
    (xaListLen(as) === 2n) &&
    al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
    (xaAirVOpArg1(nth(1n, as)) === 3n))) {
    const a = xaAirOptLAfShl3S32x(xaAirVOpArg1(nth(0n, as)), fdef, valtbl);
    if ((a === null)) {
      return null;
    } else {
      return [[xaAirMkInst(dsts, "l.or", [[sym("var"), a], [sym("imm-i"), 0n]], null, src, null)], k, used];
    }
  } else if ((al_equal(al_str(xaAirVDstType(d0)), "b1") &&
    (xaListLen(as) === 2n) &&
    (al_equal(op, "l.ge") ||
      al_equal(op, "l.le") ||
      al_equal(op, "l.gt") ||
      al_equal(op, "l.lt") ||
      al_equal(op, "l.eq") ||
      al_equal(op, "l.ne") ||
      al_equal(op, "l.ule") ||
      al_equal(op, "l.ult")) &&
    al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")))) {
    const a = xaAirOptLAfShl3S32x(xaAirVOpArg1(nth(0n, as)), fdef, valtbl);
    const kv = xaAirVOpArg1(nth(1n, as));
    if (((!(a === null)) &&
      al_truthy(xaAirOptLAfS60P(kv)) &&
      (al_mod(kv, 8n) === 0n) &&
      ((!(al_equal(op, "l.ule") || al_equal(op, "l.ult"))) || (kv >= 0n)))) {
      return [
        [xaAirMkInst(dsts, op, [[sym("var"), a], [sym("imm-i"), al_div(kv, 8n)]], null, src, null)],
        k,
        used
      ];
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Rewrite instructions `i..n-1` of one block with 4A.1 (OR-mask), 4A.2 (shifted bit cmp), 4A.4 (bool select),
 * B2.1 (two-const `l.add.ovf`/`l.sub.ovf`), and B2.3 (`sext i32` + `l.shl 3` cancellation).
 */
// local
function xaAirOptLAfRwInsts(insts: unknown, i: unknown, n: unknown, bdef: unknown, fdef: unknown, inner: unknown, valtbl: unknown, k: unknown, used: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [xaAirListToVec(reverse(acc)), fdef, k, used, chg];
  } else {
    const ins = al_vec_ref(insts, i);
    const dsts = xaAirInstDsts(ins);
    const one = (pairp(dsts) && al_bool((tail(dsts) === null)));
    const d0 = (al_truthy(one) ? head(dsts) : null);
    const op0 = xaAirInstOp(ins);
    const op = (stringp(op0) ? op0 : al_str(op0));
    const rw = ((!al_truthy(one)) ? xaAirOptLAfTryConstOvf(ins, op, dsts, k, used) : (al_equal(op, "l.or") ? xaAirOptLAfTryOrMask(ins, d0, fdef, valtbl, k, used) : ((al_equal(op, "l.eq") || al_equal(op, "l.ne")) ? al_or(
      xaAirOptLAfTryShbit(ins, op, d0, fdef, valtbl, k, used),
      () => xaAirOptLAfTryShl3(ins, op, d0, fdef, valtbl, k, used)
    ) : (al_equal(op, "l.select") ? al_or(
      xaAirOptLAfTryBoolSel(ins, d0, bdef, fdef, inner, valtbl, k, used),
      () => xaAirOptLAfTryShl3(ins, op, d0, fdef, valtbl, k, used)
    ) : ((al_equal(op, "l.add") ||
      al_equal(op, "l.sub") ||
      al_equal(op, "l.sar") ||
      al_equal(op, "l.ge") ||
      al_equal(op, "l.le") ||
      al_equal(op, "l.gt") ||
      al_equal(op, "l.lt") ||
      al_equal(op, "l.ule") ||
      al_equal(op, "l.ult")) ? xaAirOptLAfTryShl3(ins, op, d0, fdef, valtbl, k, used) : null)))));
    if ((rw === null)) {
      return xaAirOptLAfRwInsts(insts, al_wrap((i + 1n)), n, bdef, fdef, inner, valtbl, k, used, cons(ins, acc), chg);
    } else {
      const rnew = nth(0n, rw);
      const fdef1 = xaAirOptLAfFdefList(rnew, fdef);
      return xaAirOptLAfRwInsts(insts, al_wrap((i + 1n)), n, bdef, fdef1, inner, valtbl, nth(1n, rw), nth(2n, rw), xaAppendFast(rnew, acc), true);
    }
  }
}

/** Add newly generated instructions in list `xs` to `fdef`. */
// local
function xaAirOptLAfFdefList(xs: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else {
    const ins = head(xs);
    const dsts = xaAirInstDsts(ins);
    return xaAirOptLAfFdefList(tail(xs), ((pairp(dsts) && (tail(dsts) === null)) ? mapPut(m, xaAirVDstName(head(dsts)), ins) : m));
  }
}

/** Sweep all blocks `b..nb-1` for algebraic instruction folds (4A.1, 4A.2, 4A.4). */
// local
function xaAirOptLAfInstBlks(blks: unknown, b: unknown, nb: unknown, fdef: unknown, valtbl: unknown, k: unknown, used: unknown, acc: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return [xaAirListToVec(reverse(acc)), chg];
  } else {
    const blk = al_vec_ref(blks, b);
    const insts = xaAirBlkInsts(blk);
    const ni = al_len(insts);
    const bdef = xaAirOptLAfFdefInsts(insts, 0n, ni, new Map());
    const inner = xaAirOptLAfSelInner(insts, 0n, ni, new Map());
    const r = xaAirOptLAfRwInsts(insts, 0n, ni, bdef, fdef, inner, valtbl, k, used, null, null);
    const nblk = (
      al_truthy(nth(4n, r))
        ? xaAirMkBlk(
          xaAirBlkId(blk),
          xaAirBlkName(blk),
          xaAirBlkParams(blk),
          nth(0n, r),
          xaAirBlkTerm(blk),
          xaAirBlkAttrs(blk)
        )
        : blk
    );
    return xaAirOptLAfInstBlks(blks, al_wrap((b + 1n)), nb, nth(1n, r), valtbl, nth(2n, r), nth(3n, r), cons(nblk, acc), (al_truthy(chg) ? chg : nth(4n, r)));
  }
}

/** Count references to SSA var names inside operand list `ops` (strictly tail-recursive over `blk-ref`/`sw-arm`). */
// local
function xaAirOptLAfAddOpUses(ops: unknown, bid: unknown, m: unknown): unknown {
  if ((ops === null)) {
    return m;
  } else {
    const o = head(ops);
    const tg = xaAirVOpTag(o);
    if (al_eq(tg, sym("var"))) {
      const vn = xaAirVOpArg1(o);
      const old = (m.get(vn) ?? null);
      return xaAirOptLAfAddOpUses(tail(ops), bid, mapPut(m, vn, ((old === null) ? bid : ((old === bid) ? bid : -1n))));
    } else if (al_eq(tg, sym("blk-ref"))) {
      return xaAirOptLAfAddOpUses(xaAppendFast(nth(2n, o), tail(ops)), bid, m);
    } else if ((al_eq(tg, sym("sw-arm")) && pairp(nth(2n, o)) && al_eq(head(nth(2n, o)), sym("blk-ref")))) {
      return xaAirOptLAfAddOpUses(xaAppendFast(nth(2n, nth(2n, o)), tail(ops)), bid, m);
    } else {
      return xaAirOptLAfAddOpUses(tail(ops), bid, m);
    }
  }
}

// local
function xaAirOptLAfBlkUsesI(insts: unknown, i: unknown, n: unknown, bid: unknown, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    return xaAirOptLAfBlkUsesI(insts, al_wrap((i + 1n)), n, bid, xaAirOptLAfAddOpUses(xaAirInstArgs(al_vec_ref(insts, i)), bid, m));
  }
}

/** Map each used var to its sole using block index, or `-1` if used in multiple blocks. */
export function xaAirOptLAfVarUblk(blks: unknown, b: unknown, nb: unknown, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    const blk = al_vec_ref(blks, b);
    const insts = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const m1 = xaAirOptLAfBlkUsesI(insts, 0n, al_len(insts), b, m);
    const m2 = ((tm === null) ? m1 : xaAirOptLAfAddOpUses(xaAirTermArgs(tm), b, m1));
    return xaAirOptLAfVarUblk(blks, al_wrap((b + 1n)), nb, m2);
  }
}

/** Verify all instructions in block `bid` are pure bit-test ops whose defs are never used outside `bid`. */
// local
function xaAirOptLAfPureLocalP(insts: unknown, i: unknown, n: unknown, bid: unknown, ublk: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const ins = al_vec_ref(insts, i);
    const op0 = xaAirInstOp(ins);
    const op = (stringp(op0) ? op0 : al_str(op0));
    const dsts = xaAirInstDsts(ins);
    if (((al_equal(op, "l.and") ||
        al_equal(op, "l.eq") ||
        al_equal(op, "l.ne") ||
        al_equal(op, "l.val.bits")) &&
      pairp(dsts) &&
      (tail(dsts) === null) &&
      al_truthy((() => {
        const u = (ublk.get(xaAirVDstName(head(dsts))) ?? null);
        return (al_bool((u === null)) || al_bool((u === bid)));
      })()))) {
      return xaAirOptLAfPureLocalP(insts, al_wrap((i + 1n)), n, bid, ublk);
    } else {
      return null;
    }
  }
}

/**
 * Extract normalized bit-test `(list x m k)` meaning `jump-target iff (x & m) != k`, for condition `cn`
 * with `jump-on-true-p`. Supports `(x & m) != k`, `(x & m) == k` (flipped), and single-bit `(x & m) == 0`.
 */
// local
function xaAirOptLAfBittestOf(cn: unknown, jumpOnTrueP: unknown, fdef: unknown, valtbl: unknown): unknown {
  const ci = (fdef.get(cn) ?? null);
  if ((ci === null)) {
    return null;
  } else {
    const op0 = xaAirInstOp(ci);
    const op = (stringp(op0) ? op0 : al_str(op0));
    const vi = ((al_equal(op, "l.eq") || al_equal(op, "l.ne")) ? xaAirOptLAfVarImm(xaAirInstArgs(ci)) : null);
    if (((vi === null) || (!al_truthy(xaAirOptLAfU60P(tail(vi)))))) {
      return null;
    } else {
      const ai = (fdef.get(head(vi)) ?? null);
      const aop = (
        (ai === null)
          ? ""
          : (() => {
            const o = xaAirInstOp(ai);
            if (stringp(o)) {
              return o;
            } else {
              return al_str(o);
            }
          })()
      );
      const avi = (al_equal(aop, "l.and") ? xaAirOptLAfVarImm(xaAirInstArgs(ai)) : null);
      if (((avi === null) ||
        (!al_truthy(xaAirOptLAfU60P(tail(avi)))) ||
        (!(al_equal(al_str(xaAirVOpType([sym("var"), head(avi)], valtbl)), "i64"))))) {
        return null;
      } else {
        const x = head(avi);
        const m = tail(avi);
        const kv = tail(vi);
        const neJump = (al_truthy(jumpOnTrueP) ? al_equal(op, "l.ne") : al_equal(op, "l.eq"));
        if ((al_truthy(neJump) && ((kv & m) === kv))) {
          return [x, m, kv];
        } else if (((!al_truthy(neJump)) && (kv === 0n) && al_truthy(xaAirOptLAfPow2P(m)))) {
          return [x, m, m];
        } else if (((!al_truthy(neJump)) && (kv === m) && al_truthy(xaAirOptLAfPow2P(m)))) {
          return [x, m, 0n];
        } else {
          return null;
        }
      }
    }
  }
}

/** Try 4A.3 disjoint bit-test branch fusion on block `b`. Returns `(list new-blk dead-nid next-k used1)` or nil. */
// local
function xaAirOptLAfTryBtbr(blk: unknown, b: unknown, blks: unknown, blkidx: unknown, ic: unknown, ublk: unknown, fdef: unknown, valtbl: unknown, dead: unknown, k: unknown, used: unknown): unknown {
  const tm = xaAirBlkTerm(blk);
  const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
  const ta = ((tm === null) ? null : xaAirTermArgs(tm));
  if ((!(al_equal(top, "br") &&
    (xaListLen(ta) === 3n) &&
    al_eq(xaAirVOpTag(nth(0n, ta)), sym("var")) &&
    al_eq(xaAirVOpTag(nth(1n, ta)), sym("blk-ref")) &&
    al_eq(xaAirVOpTag(nth(2n, ta)), sym("blk-ref"))))) {
    return null;
  } else {
    const cn1 = xaAirVOpArg1(nth(0n, ta));
    const tref = nth(1n, ta);
    const eref = nth(2n, ta);
    return al_or(
      xaAirOptLAfBtbrDir(blk, b, cn1, true, tref, eref, blks, blkidx, ic, ublk, fdef, valtbl, dead, k, used),
      () => xaAirOptLAfBtbrDir(blk, b, cn1, null, eref, tref, blks, blkidx, ic, ublk, fdef, valtbl, dead, k, used)
    );
  }
}

/** Directional helper for 4A.3: `b` jumps to `tref` when `cn1 == jtrue1`, else falls to single-pred `nref`. */
// local
function xaAirOptLAfBtbrDir(blk: unknown, b: unknown, cn1: unknown, jtrue1: unknown, tref: unknown, nref: unknown, blks: unknown, blkidx: unknown, ic: unknown, ublk: unknown, fdef: unknown, valtbl: unknown, dead: unknown, k: unknown, used: unknown): unknown {
  if ((!(nth(2n, nref) === null))) {
    return null;
  } else {
    const nid = (blkidx.get(nth(1n, nref)) ?? null);
    if (((nid === null) ||
      (nid === b) ||
      (nid === 0n) ||
      dead.has(nid) ||
      (!((ic.get(nid) ?? null) === 1n)))) {
      return null;
    } else {
      const nb = al_vec_ref(blks, nid);
      const ninsts = xaAirBlkInsts(nb);
      const ntm = xaAirBlkTerm(nb);
      const ntop = ((ntm === null) ? "" : al_str(xaAirTermOp(ntm)));
      const nta = ((ntm === null) ? null : xaAirTermArgs(ntm));
      if ((!((xaAirBlkParams(nb) === null) &&
        al_equal(ntop, "br") &&
        (xaListLen(nta) === 3n) &&
        al_eq(xaAirVOpTag(nth(0n, nta)), sym("var")) &&
        al_truthy(xaAirOptLAfPureLocalP(ninsts, 0n, al_len(ninsts), nid, ublk))))) {
        return null;
      } else {
        const bt1 = xaAirOptLAfBittestOf(cn1, jtrue1, fdef, valtbl);
        const nt1 = nth(1n, nta);
        const ne1 = nth(2n, nta);
        const mTrue = al_equal(nt1, tref);
        const mFalse = (al_bool((!al_truthy(mTrue))) && al_equal(ne1, tref));
        if (((bt1 === null) || ((!al_truthy(mTrue)) && (!al_truthy(mFalse))))) {
          return null;
        } else {
          const bt2 = xaAirOptLAfBittestOf(xaAirVOpArg1(nth(0n, nta)), mTrue, fdef, valtbl);
          const finRef = (al_truthy(mTrue) ? ne1 : nt1);
          if (((bt2 === null) ||
            (!(nth(2n, finRef) === null)) ||
            (!(nth(2n, tref) === null)) ||
            (!(al_equal(nth(0n, bt1), nth(0n, bt2)))) ||
            (!((nth(1n, bt1) & nth(1n, bt2)) === 0n)) ||
            al_equal(nth(1n, finRef), xaAirBlkName(nb)))) {
            return null;
          } else {
            const f1 = xaAirOptLAfFresh("_af_", k, valtbl, used);
            const f2 = xaAirOptLAfFresh("_af_", nth(1n, f1), valtbl, nth(2n, f1));
            const src = xaAirTermSrc(xaAirBlkTerm(blk));
            const ia = xaAirMkInst(
              [[nth(0n, f1), "i64"]],
              "l.and",
              [[sym("var"), nth(0n, bt1)], [sym("imm-i"), (nth(1n, bt1) | nth(1n, bt2))]],
              null,
              src,
              null
            );
            const icm = xaAirMkInst(
              [[nth(0n, f2), "b1"]],
              "l.ne",
              [[sym("var"), nth(0n, f1)], [sym("imm-i"), (nth(2n, bt1) | nth(2n, bt2))]],
              null,
              src,
              null
            );
            const bi = xaAirBlkInsts(blk);
            const nvec = xaAirListToVec(reverse(cons(icm, cons(ia, xaAirOptLIcPushVec(bi, 0n, al_len(bi), null)))));
            const nterm = xaAirMkTerm("br", [[sym("var"), nth(0n, f2)], tref, finRef], src, null);
            return [
              xaAirMkBlk(xaAirBlkId(blk), xaAirBlkName(blk), xaAirBlkParams(blk), nvec, nterm, xaAirBlkAttrs(blk)),
              nid,
              nth(1n, f2),
              nth(2n, f2)
            ];
          }
        }
      }
    }
  }
}

/** Try B2.2 signed-range unsigned compare fusion `(x >= 0) && (x <= K)` -> `(l.ule x (i K))` (or `< K` -> `l.ult`). */
// local
function xaAirOptLAfTryRngbr(blk: unknown, b: unknown, blks: unknown, blkidx: unknown, ic: unknown, ublk: unknown, fdef: unknown, valtbl: unknown, dead: unknown, k: unknown, used: unknown): unknown {
  const tm = xaAirBlkTerm(blk);
  const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
  const ta = ((tm === null) ? null : xaAirTermArgs(tm));
  if ((!(al_equal(top, "br") &&
    (xaListLen(ta) === 3n) &&
    al_eq(xaAirVOpTag(nth(0n, ta)), sym("var")) &&
    al_eq(xaAirVOpTag(nth(1n, ta)), sym("blk-ref")) &&
    al_eq(xaAirVOpTag(nth(2n, ta)), sym("blk-ref")) &&
    (nth(2n, nth(1n, ta)) === null)))) {
    return null;
  } else {
    const cn1 = xaAirVOpArg1(nth(0n, ta));
    const nref = nth(1n, ta);
    const fref = nth(2n, ta);
    const ci1 = (fdef.get(cn1) ?? null);
    const nid = (blkidx.get(nth(1n, nref)) ?? null);
    if (((ci1 === null) ||
      (nid === null) ||
      (nid === b) ||
      (nid === 0n) ||
      dead.has(nid) ||
      (!((ic.get(nid) ?? null) === 1n)))) {
      return null;
    } else {
      const op1 = al_str(xaAirInstOp(ci1));
      const as1 = xaAirInstArgs(ci1);
      const x = ((al_equal(op1, "l.ge") &&
        (xaListLen(as1) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, as1)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, as1)), sym("imm-i")) &&
        (xaAirVOpArg1(nth(1n, as1)) === 0n)) ? xaAirVOpArg1(nth(0n, as1)) : ((al_equal(op1, "l.gt") &&
        (xaListLen(as1) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, as1)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, as1)), sym("imm-i")) &&
        (xaAirVOpArg1(nth(1n, as1)) === -1n)) ? xaAirVOpArg1(nth(0n, as1)) : null));
      const nb = al_vec_ref(blks, nid);
      const ninsts = xaAirBlkInsts(nb);
      const ntm = xaAirBlkTerm(nb);
      const ntop = ((ntm === null) ? "" : al_str(xaAirTermOp(ntm)));
      const nta = ((ntm === null) ? null : xaAirTermArgs(ntm));
      if (((x === null) ||
        (!(al_equal(al_str(xaAirVOpType([sym("var"), x], valtbl)), "i64"))) ||
        (!(xaAirBlkParams(nb) === null)) ||
        (!(xaAirBlkAttrs(nb) === null)) ||
        (!(al_len(ninsts) === 1n)) ||
        (!(al_equal(ntop, "br"))) ||
        (!(xaListLen(nta) === 3n)) ||
        (!(al_eq(xaAirVOpTag(nth(0n, nta)), sym("var")))) ||
        (!(al_eq(xaAirVOpTag(nth(1n, nta)), sym("blk-ref")))) ||
        (!(nth(2n, nth(1n, nta)) === null)) ||
        (!(nth(2n, fref) === null)) ||
        (!(al_equal(nth(2n, nta), fref))) ||
        al_equal(nth(1n, nth(1n, nta)), xaAirBlkName(nb)))) {
        return null;
      } else {
        const ci2 = al_vec_ref(ninsts, 0n);
        const ds2 = xaAirInstDsts(ci2);
        const cn2 = xaAirVOpArg1(nth(0n, nta));
        const op2 = al_str(xaAirInstOp(ci2));
        const as2 = xaAirInstArgs(ci2);
        if ((!(pairp(ds2) &&
          (tail(ds2) === null) &&
          al_equal(xaAirVDstName(head(ds2)), cn2) &&
          al_truthy((() => {
            const u = (ublk.get(cn2) ?? null);
            return (al_bool((u === null)) || al_bool((u === nid)));
          })()) &&
          (al_equal(op2, "l.le") || al_equal(op2, "l.lt")) &&
          (xaListLen(as2) === 2n) &&
          al_eq(xaAirVOpTag(nth(0n, as2)), sym("var")) &&
          al_equal(xaAirVOpArg1(nth(0n, as2)), x) &&
          al_eq(xaAirVOpTag(nth(1n, as2)), sym("imm-i"))))) {
          return null;
        } else {
          const kv = xaAirVOpArg1(nth(1n, as2));
          if ((!(al_truthy(xaAirOptLAfS60P(kv)) &&
            al_truthy((al_equal(op2, "l.le") ? al_bool((kv >= 0n)) : al_bool((kv > 0n))))))) {
            return null;
          } else {
            const fr = xaAirOptLAfFresh("_af_", k, valtbl, used);
            const src = xaAirTermSrc(tm);
            const uop = (al_equal(op2, "l.le") ? "l.ule" : "l.ult");
            const icm = xaAirMkInst([[nth(0n, fr), "b1"]], uop, [[sym("var"), x], [sym("imm-i"), kv]], null, src, null);
            const bi = xaAirBlkInsts(blk);
            const nvec = xaAirListToVec(reverse(cons(icm, xaAirOptLIcPushVec(bi, 0n, al_len(bi), null))));
            const nterm = xaAirMkTerm("br", [[sym("var"), nth(0n, fr)], nth(1n, nta), fref], src, null);
            return [
              xaAirMkBlk(xaAirBlkId(blk), xaAirBlkName(blk), xaAirBlkParams(blk), nvec, nterm, xaAirBlkAttrs(blk)),
              nid,
              nth(1n, fr),
              nth(2n, fr)
            ];
          }
        }
      }
    }
  }
}

/** One pass of 4A.3 disjoint bit-test branch fusion + B2.2 signed-range unsigned fusion across `blks[b..nb-1]`. */
// local
function xaAirOptLAfBtbrScan(blks: unknown, b: unknown, nb: unknown, blkidx: unknown, ic: unknown, ublk: unknown, fdef: unknown, valtbl: unknown, dead: unknown, modM: unknown, k: unknown, used: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return cons(modM, chg);
  } else if (dead.has(b)) {
    return xaAirOptLAfBtbrScan(blks, al_wrap((b + 1n)), nb, blkidx, ic, ublk, fdef, valtbl, dead, modM, k, used, chg);
  } else {
    const r = al_or(
      xaAirOptLAfTryBtbr(al_vec_ref(blks, b), b, blks, blkidx, ic, ublk, fdef, valtbl, dead, k, used),
      () => xaAirOptLAfTryRngbr(al_vec_ref(blks, b), b, blks, blkidx, ic, ublk, fdef, valtbl, dead, k, used)
    );
    if ((r === null)) {
      return xaAirOptLAfBtbrScan(blks, al_wrap((b + 1n)), nb, blkidx, ic, ublk, fdef, valtbl, dead, modM, k, used, chg);
    } else {
      return xaAirOptLAfBtbrScan(blks, al_wrap((b + 1n)), nb, blkidx, ic, ublk, fdef, valtbl, mapPut(dead, nth(1n, r), true), mapPut(modM, b, nth(0n, r)), nth(2n, r), nth(3n, r), true);
    }
  }
}

// local
function xaAirOptLAfBtbrIter(fn: unknown, left: unknown): unknown {
  const blks = xaAirFnBlocks(fn);
  const nb = al_len(blks);
  if (((left <= 0n) || (nb < 3n))) {
    return fn;
  } else {
    const bi = xaAirFnBlkidx(fn);
    const vt = xaAirFnValtbl(fn);
    const ic = xaAirOptLIcIncnts(blks, 0n, nb, bi, new Map());
    const ub = xaAirOptLAfVarUblk(blks, 0n, nb, new Map());
    const fdef = xaAirOptLAfFdefBlks(blks, 0n, nb, new Map());
    const r = xaAirOptLAfBtbrScan(blks, 0n, nb, bi, ic, ub, fdef, vt, new Map(), new Map(), 0n, new Map(), null);
    if ((tail(r) === null)) {
      return fn;
    } else {
      const nblks = xaAirOptLFdRebuild(blks, 0n, nb, head(r), null);
      const fn1 = xaAirOptDceFn(xaAirOptPruneUnreachable(xaAirOptRebuildFnBi(fn, nblks, bi)));
      return xaAirOptLAfBtbrIter(fn1, al_wrap((left - 1n)));
    }
  }
}

/** Match a block's final `br` as `(list scrut-var key-imm arm-ref next-ref cond-name)` for 4A.5, or nil. */
// local
function xaAirOptLAfEqBr(blk: unknown, b: unknown, fdef: unknown, valtbl: unknown, ublk: unknown, singleInstP: unknown): unknown {
  const insts = xaAirBlkInsts(blk);
  const ni = al_len(insts);
  const tm = xaAirBlkTerm(blk);
  const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
  const ta = ((tm === null) ? null : xaAirTermArgs(tm));
  if ((!(al_equal(top, "br") &&
    (xaListLen(ta) === 3n) &&
    al_eq(xaAirVOpTag(nth(0n, ta)), sym("var")) &&
    al_eq(xaAirVOpTag(nth(1n, ta)), sym("blk-ref")) &&
    al_eq(xaAirVOpTag(nth(2n, ta)), sym("blk-ref")) &&
    al_truthy((al_truthy(singleInstP) ? al_bool((ni === 1n)) : al_bool((ni >= 1n))))))) {
    return null;
  } else {
    const cn = xaAirVOpArg1(nth(0n, ta));
    const ci = (al_truthy(singleInstP) ? al_vec_ref(insts, 0n) : (fdef.get(cn) ?? null));
    const cop = (
      (ci === null)
        ? ""
        : (() => {
          const o = xaAirInstOp(ci);
          if (stringp(o)) {
            return o;
          } else {
            return al_str(o);
          }
        })()
    );
    const vi = ((al_equal(cop, "l.eq") || al_equal(cop, "l.ne")) ? xaAirOptLAfVarImm(xaAirInstArgs(ci)) : null);
    if (((vi === null) ||
      (!al_truthy(xaAirOptLAfS60P(tail(vi)))) ||
      (!(al_equal(al_str(xaAirVOpType([sym("var"), head(vi)], valtbl)), "i64"))) ||
      (al_truthy(singleInstP) &&
        al_truthy((() => {
          const ds = xaAirInstDsts(ci);
          return al_bool((!(pairp(ds) &&
            (tail(ds) === null) &&
            al_equal(xaAirVDstName(head(ds)), cn) &&
            al_truthy((() => {
              const u = (ublk.get(cn) ?? null);
              return (al_bool((u === null)) || al_bool((u === b)));
            })()))));
        })())))) {
      return null;
    } else if (al_equal(cop, "l.eq")) {
      return [head(vi), tail(vi), nth(1n, ta), nth(2n, ta), cn];
    } else {
      return [head(vi), tail(vi), nth(2n, ta), nth(1n, ta), cn];
    }
  }
}

/** Walk linear `l.eq` chain from `nid` collecting `(arms-rev chain-ids-map default-ref)`. */
// local
function xaAirOptLAfEqWalk(nid: unknown, scrut: unknown, blks: unknown, blkidx: unknown, ic: unknown, fdef: unknown, valtbl: unknown, ublk: unknown, keys: unknown, arms: unknown, cids: unknown): unknown {
  const blk = al_vec_ref(blks, nid);
  if (((nid === 0n) ||
    cids.has(nid) ||
    (!((ic.get(nid) ?? null) === 1n)) ||
    (!(xaAirBlkParams(blk) === null)))) {
    return [arms, cids, [sym("blk-ref"), xaAirBlkName(blk), null]];
  } else {
    const eb = xaAirOptLAfEqBr(blk, nid, fdef, valtbl, ublk, true);
    if (((eb === null) ||
      (!(al_equal(nth(0n, eb), scrut))) ||
      keys.has(nth(1n, eb)) ||
      (!(nth(2n, nth(2n, eb)) === null)) ||
      (!(nth(2n, nth(3n, eb)) === null)))) {
      return [arms, cids, [sym("blk-ref"), xaAirBlkName(blk), null]];
    } else {
      const nref = nth(3n, eb);
      const arms1 = cons(cons(nth(1n, eb), nth(2n, eb)), arms);
      const cids1 = mapPut(cids, nid, true);
      const keys1 = mapPut(keys, nth(1n, eb), true);
      const nxt = (blkidx.get(nth(1n, nref)) ?? null);
      if ((nxt === null)) {
        return [arms1, cids1, nref];
      } else {
        return xaAirOptLAfEqWalk(nxt, scrut, blks, blkidx, ic, fdef, valtbl, ublk, keys1, arms1, cids1);
      }
    }
  }
}

/** Tail-recursive insertion-sort for `(key . arm-ref)` pairs in ascending `key` order. */
// local
function xaAirOptLAfInsArm(item: unknown, xs: unknown, pref: unknown): unknown {
  if ((xs === null)) {
    return xaRevPrepend(pref, [item]);
  } else if ((head(item) < head(head(xs)))) {
    return xaRevPrepend(pref, cons(item, xs));
  } else {
    return xaAirOptLAfInsArm(item, tail(xs), cons(head(xs), pref));
  }
}

export function xaAirOptLAfSortArms(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaAirOptLAfSortArms(tail(xs), xaAirOptLAfInsArm(head(xs), acc, null));
  }
}

/** Verify no arm or default target jumps back into any consumed chain block in `cids`. */
export function xaAirOptLAfTargetsSafeP(arms: unknown, dref: unknown, cids: unknown, blkidx: unknown): unknown {
  if ((arms === null)) {
    const id = (blkidx.get(nth(1n, dref)) ?? null);
    return (al_bool((id === null)) || al_bool((!cids.has(id))));
  } else {
    const id = (blkidx.get(nth(1n, tail(head(arms)))) ?? null);
    if (((!(id === null)) && cids.has(id))) {
      return null;
    } else {
      return xaAirOptLAfTargetsSafeP(tail(arms), dref, cids, blkidx);
    }
  }
}

/** Allocate a fresh block name `_afb_<k>` absent from `blkidx` and `bused`. */
// local
function xaAirOptLAfFreshBlk(k: unknown, blkidx: unknown, bused: unknown): unknown {
  const nm = ("_afb_" + al_str(k));
  if ((blkidx.has(nm) || bused.has(nm))) {
    return xaAirOptLAfFreshBlk(al_wrap((k + 1n)), blkidx, bused);
  } else {
    return [nm, al_wrap((k + 1n)), mapPut(bused, nm, true)];
  }
}

/** Split list `xs` at index `n` into `(cons prefix suffix)`. */
// local
function xaAirOptLAfSplitN(xs: unknown, n: unknown, acc: unknown): unknown {
  if (((n <= 0n) || (xs === null))) {
    return cons(reverse(acc), xs);
  } else {
    return xaAirOptLAfSplitN(tail(xs), al_wrap((n - 1n)), cons(head(xs), acc));
  }
}

/**
 * Tail-recursive worklist builder for balanced binary decision tree over sorted `arms` (`len >= 1`).
 * Each work item is `(list is-root bid bnm sub-arms)`. Returns `(list root-insts root-term new-blks-rev)`.
 */
// local
function xaAirOptLAfBtWl(wl: unknown, scrut: unknown, dref: unknown, src: unknown, nbid: unknown, vk: unknown, bk: unknown, vt: unknown, blkidx: unknown, vused: unknown, bused: unknown, rInsts: unknown, rTerm: unknown, blksAcc: unknown): unknown {
  if ((wl === null)) {
    return [rInsts, rTerm, blksAcc];
  } else {
    const it = head(wl);
    const rest = tail(wl);
    const isRoot = nth(0n, it);
    const bid = nth(1n, it);
    const bnm = nth(2n, it);
    const arms = nth(3n, it);
    const lenA = xaListLen(arms);
    if ((lenA === 1n)) {
      const fc = xaAirOptLAfFresh("_af_", vk, vt, vused);
      const ic = xaAirMkInst(
        [[nth(0n, fc), "b1"]],
        "l.eq",
        [[sym("var"), scrut], [sym("imm-i"), head(head(arms))]],
        null,
        src,
        null
      );
      const tm = xaAirMkTerm("br", [[sym("var"), nth(0n, fc)], tail(head(arms)), dref], src, null);
      if (al_truthy(isRoot)) {
        return xaAirOptLAfBtWl(rest, scrut, dref, src, nbid, nth(1n, fc), bk, vt, blkidx, nth(2n, fc), bused, [ic], tm, blksAcc);
      } else {
        const nb = xaAirMkBlk(bid, bnm, null, xaAirListToVec([ic]), tm, null);
        return xaAirOptLAfBtWl(rest, scrut, dref, src, nbid, nth(1n, fc), bk, vt, blkidx, nth(2n, fc), bused, rInsts, rTerm, cons(nb, blksAcc));
      }
    } else if ((lenA === 2n)) {
      const rb = xaAirOptLAfFreshBlk(bk, blkidx, bused);
      const rnm = nth(0n, rb);
      const rid = nbid;
      const fc = xaAirOptLAfFresh("_af_", vk, vt, vused);
      const ic = xaAirMkInst(
        [[nth(0n, fc), "b1"]],
        "l.eq",
        [[sym("var"), scrut], [sym("imm-i"), head(head(arms))]],
        null,
        src,
        null
      );
      const tm = xaAirMkTerm(
        "br",
        [[sym("var"), nth(0n, fc)], tail(head(arms)), [sym("blk-ref"), rnm, null]],
        src,
        null
      );
      const wl1 = cons([null, rid, rnm, tail(arms)], rest);
      if (al_truthy(isRoot)) {
        return xaAirOptLAfBtWl(wl1, scrut, dref, src, al_wrap((nbid + 1n)), nth(1n, fc), nth(1n, rb), vt, blkidx, nth(2n, fc), nth(2n, rb), [ic], tm, blksAcc);
      } else {
        const nb = xaAirMkBlk(bid, bnm, null, xaAirListToVec([ic]), tm, null);
        return xaAirOptLAfBtWl(wl1, scrut, dref, src, al_wrap((nbid + 1n)), nth(1n, fc), nth(1n, rb), vt, blkidx, nth(2n, fc), nth(2n, rb), rInsts, rTerm, cons(nb, blksAcc));
      }
    } else {
      const sp = xaAirOptLAfSplitN(arms, al_wrap(al_div(lenA, 2n)), null);
      const lArms = head(sp);
      const rArms = tail(sp);
      const piv = head(head(rArms));
      const lb = xaAirOptLAfFreshBlk(bk, blkidx, bused);
      const rb = xaAirOptLAfFreshBlk(nth(1n, lb), blkidx, nth(2n, lb));
      const lnm = nth(0n, lb);
      const rnm = nth(0n, rb);
      const lid = nbid;
      const rid = al_wrap((nbid + 1n));
      const fc = xaAirOptLAfFresh("_af_", vk, vt, vused);
      const ic = xaAirMkInst(
        [[nth(0n, fc), "b1"]],
        "l.lt",
        [[sym("var"), scrut], [sym("imm-i"), piv]],
        null,
        src,
        null
      );
      const tm = xaAirMkTerm(
        "br",
        [[sym("var"), nth(0n, fc)], [sym("blk-ref"), lnm, null], [sym("blk-ref"), rnm, null]],
        src,
        null
      );
      const wl1 = cons([null, lid, lnm, lArms], cons([null, rid, rnm, rArms], rest));
      if (al_truthy(isRoot)) {
        return xaAirOptLAfBtWl(wl1, scrut, dref, src, al_wrap((nbid + 2n)), nth(1n, fc), nth(1n, rb), vt, blkidx, nth(2n, fc), nth(2n, rb), [ic], tm, blksAcc);
      } else {
        const nb = xaAirMkBlk(bid, bnm, null, xaAirListToVec([ic]), tm, null);
        return xaAirOptLAfBtWl(wl1, scrut, dref, src, al_wrap((nbid + 2n)), nth(1n, fc), nth(1n, rb), vt, blkidx, nth(2n, fc), nth(2n, rb), rInsts, rTerm, cons(nb, blksAcc));
      }
    }
  }
}

/** Try 4A.5 balanced binary search tree conversion on linear `>= 5`-arm `l.eq` chain rooted at `b`. */
// local
function xaAirOptLAfBsearchScan(blks: unknown, b: unknown, nb: unknown, blkidx: unknown, ic: unknown, fdef: unknown, vt: unknown, ublk: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const blk = al_vec_ref(blks, b);
    const eb = xaAirOptLAfEqBr(blk, b, fdef, vt, ublk, null);
    if (((eb === null) || (!(nth(2n, nth(2n, eb)) === null)) || (!(nth(2n, nth(3n, eb)) === null)))) {
      return xaAirOptLAfBsearchScan(blks, al_wrap((b + 1n)), nb, blkidx, ic, fdef, vt, ublk);
    } else {
      const nid = (blkidx.get(nth(1n, nth(3n, eb))) ?? null);
      if ((nid === null)) {
        return xaAirOptLAfBsearchScan(blks, al_wrap((b + 1n)), nb, blkidx, ic, fdef, vt, ublk);
      } else {
        const wk = xaAirOptLAfEqWalk(nid, nth(0n, eb), blks, blkidx, ic, fdef, vt, ublk, mapPut(new Map(), nth(1n, eb), true), [cons(nth(1n, eb), nth(2n, eb))], mapPut(new Map(), b, true));
        const arms = nth(0n, wk);
        const cids = nth(1n, wk);
        const dref = nth(2n, wk);
        if (((xaListLen(arms) >= 5n) && al_truthy(xaAirOptLAfTargetsSafeP(arms, dref, cids, blkidx)))) {
          return [b, nth(0n, eb), xaAirOptLAfSortArms(arms, null), dref];
        } else {
          return xaAirOptLAfBsearchScan(blks, al_wrap((b + 1n)), nb, blkidx, ic, fdef, vt, ublk);
        }
      }
    }
  }
}

// local
function xaAirOptLAfBsearchFn(fn: unknown): unknown {
  const blks = xaAirFnBlocks(fn);
  const nb = al_len(blks);
  if ((nb < 6n)) {
    return fn;
  } else {
    const bi = xaAirFnBlkidx(fn);
    const vt = xaAirFnValtbl(fn);
    const ic = xaAirOptLIcIncnts(blks, 0n, nb, bi, new Map());
    const fdef = xaAirOptLAfFdefBlks(blks, 0n, nb, new Map());
    const ub = xaAirOptLAfVarUblk(blks, 0n, nb, new Map());
    const hit = xaAirOptLAfBsearchScan(blks, 0n, nb, bi, ic, fdef, vt, ub);
    if ((hit === null)) {
      return fn;
    } else {
      const b0 = nth(0n, hit);
      const blk = al_vec_ref(blks, b0);
      const bt = xaAirOptLAfBtWl([[true, b0, xaAirBlkName(blk), nth(2n, hit)]], nth(1n, hit), nth(3n, hit), xaAirTermSrc(xaAirBlkTerm(blk)), nb, 0n, 0n, vt, bi, new Map(), new Map(), null, null, null);
      const bi0 = xaAirBlkInsts(blk);
      const ni0 = xaAirListToVec(xaAppendFast(reverse(xaAirOptLIcPushVec(bi0, 0n, al_len(bi0), null)), nth(0n, bt)));
      const nblk0 = xaAirMkBlk(
        xaAirBlkId(blk),
        xaAirBlkName(blk),
        xaAirBlkParams(blk),
        ni0,
        nth(1n, bt),
        xaAirBlkAttrs(blk)
      );
      const base = xaAirOptLFdRebuild(blks, 0n, nb, mapPut(new Map(), b0, nblk0), null);
      const allB = xaAirListToVec(xaAppendFast(reverse(xaAirOptLIcPushVec(base, 0n, al_len(base), null)), reverse(nth(2n, bt))));
      return xaAirOptDceFn(xaAirOptPruneUnreachable(xaAirOptRebuildFn(fn, allB)));
    }
  }
}

/** Sink single-use `br` comparison `cn` to the end of `blk` past pure intervening instructions (restores cmp+jcc fusion). */
// local
function xaAirOptLAfSinkBrcmpBlk(blk: unknown): unknown {
  const insts = xaAirBlkInsts(blk);
  const ni = al_len(insts);
  const tm = xaAirBlkTerm(blk);
  const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
  const ta = ((tm === null) ? null : xaAirTermArgs(tm));
  if ((!((ni >= 2n) &&
    al_equal(top, "br") &&
    (xaListLen(ta) === 3n) &&
    al_eq(xaAirVOpTag(nth(0n, ta)), sym("var"))))) {
    return null;
  } else {
    const cn = xaAirVOpArg1(nth(0n, ta));
    const lastI = al_vec_ref(insts, al_wrap((ni - 1n)));
    const lds = xaAirInstDsts(lastI);
    if ((pairp(lds) && (tail(lds) === null) && al_equal(xaAirVDstName(head(lds)), cn))) {
      return null;
    } else {
      const ci = xaAirOptLAfFindCmpIdx(insts, 0n, al_wrap((ni - 1n)), cn);
      if (((ci < 0n) || (!(al_truthy(xaAirOptLAfTailPureNoUseP(insts, al_wrap((ci + 1n)), ni, cn)))))) {
        return null;
      } else {
        const cins = al_vec_ref(insts, ci);
        const pre = xaAirOptLIcPushVec(insts, 0n, ci, null);
        const mid = xaAirOptLIcPushVec(insts, al_wrap((ci + 1n)), ni, pre);
        const nvec = xaAirListToVec(reverse(cons(cins, mid)));
        return xaAirMkBlk(xaAirBlkId(blk), xaAirBlkName(blk), xaAirBlkParams(blk), nvec, tm, xaAirBlkAttrs(blk));
      }
    }
  }
}

// local
function xaAirOptLAfFindCmpIdx(insts: unknown, i: unknown, lim: unknown, cn: unknown): unknown {
  if ((i >= lim)) {
    return -1n;
  } else {
    const ins = al_vec_ref(insts, i);
    const ds = xaAirInstDsts(ins);
    if ((pairp(ds) &&
      (tail(ds) === null) &&
      al_equal(xaAirVDstName(head(ds)), cn) &&
      al_truthy(xaAirOptLCmpOpP(al_str(xaAirInstOp(ins)))))) {
      return i;
    } else {
      return xaAirOptLAfFindCmpIdx(insts, al_wrap((i + 1n)), lim, cn);
    }
  }
}

// local
function xaAirOptLAfTailPureNoUseP(insts: unknown, i: unknown, n: unknown, cn: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    if ((al_truthy(xaAirOptLIcOpOkP(op)) &&
      (!(al_truthy(xaAirUivOpsMentionP(xaAirInstArgs(ins), cn, "__none__")))))) {
      return xaAirOptLAfTailPureNoUseP(insts, al_wrap((i + 1n)), n, cn);
    } else {
      return null;
    }
  }
}

// local
function xaAirOptLAfSinkBlks(blks: unknown, b: unknown, nb: unknown, acc: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return cons(xaAirListToVec(reverse(acc)), chg);
  } else {
    const blk = al_vec_ref(blks, b);
    const nb1 = xaAirOptLAfSinkBrcmpBlk(blk);
    return xaAirOptLAfSinkBlks(blks, al_wrap((b + 1n)), nb, cons(((nb1 === null) ? blk : nb1), acc), (al_truthy(chg) ? chg : al_bool((!(nb1 === null)))));
  }
}

/**
 * Public AIR-L pass: algebraic folds (OR-mask merge, shifted bit-test, bool select + sign-bit OR,
 * two-const `l.*.ovf`, `sext i32` + `l.shl 3` cancellation, disjoint bit-test & signed-range branch fusion,
 * balanced binary search for dense `l.eq` chains, and branch-compare sinking).
 */
export function xaAirOptLAlgFoldFn(fn: unknown): unknown {
  const blks = xaAirFnBlocks(fn);
  const nb = al_len(blks);
  if (((!(al_truthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "loop-opt")))) ||
    (nb <= 0n) ||
    al_truthy(xaAirOptHasHandlerP(blks, 0n, nb)) ||
    al_truthy(xaAirOptLIcHasHcaseP(blks, 0n, nb)))) {
    return fn;
  } else {
    const fdef = xaAirOptLAfFdefBlks(blks, 0n, nb, new Map());
    const vt = xaAirFnValtbl(fn);
    const r1 = xaAirOptLAfInstBlks(blks, 0n, nb, fdef, vt, 0n, new Map(), null, null);
    const fn1 = (
      al_truthy(nth(1n, r1))
        ? xaAirOptDceFn(xaAirOptRebuildFnBi(fn, nth(0n, r1), xaAirFnBlkidx(fn)))
        : fn
    );
    const fn2 = xaAirOptLAfBtbrIter(fn1, 4n);
    const fn3 = xaAirOptLAfBsearchFn(fn2);
    const fn4 = ((al_eq(fn1, fn) && al_eq(fn2, fn1) && al_eq(fn3, fn2)) ? fn : xaAirOptLFnCore(fn3));
    const b4 = xaAirFnBlocks(fn4);
    const sr = xaAirOptLAfSinkBlks(b4, 0n, al_len(b4), null, null);
    if (al_truthy(tail(sr))) {
      return xaAirOptRebuildFnBi(fn4, head(sr), xaAirFnBlkidx(fn4));
    } else {
      return fn4;
    }
  }
}

/** Rewrite the cloned `l.eq`/`l.ne` loop guard instruction `cn` to `l.uge`/`l.ult` with IV `xn` on the left. */
// local
function xaAirOptLoopEq2uInsts(insts: unknown, i: bigint, n: bigint, cn: unknown, xn: unknown, eop: unknown, nop: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const ins = al_vec_ref(insts, i);
    const ds = xaAirInstDsts(ins);
    const d0 = ((pairp(ds) && (tail(ds) === null)) ? xaAirVDstName(head(ds)) : null);
    const op = (al_equal(d0, cn) ? xaAirOptLicmOpstr(xaAirInstOp(ins)) : null);
    const as = (al_equal(op, eop) ? xaAirInstArgs(ins) : null);
    const nins = (((xaListLen(as) === 2n) &&
      al_truthy(xaAirOptLicmVarP(nth(0n, as))) &&
      al_equal(nth(1n, nth(0n, as)), xn)) ? xaAirMkInst(ds, nop, as, xaAirInstFacts(ins), xaAirInstSrc(ins), null) : (((xaListLen(as) === 2n) &&
      al_truthy(xaAirOptLicmVarP(nth(1n, as))) &&
      al_equal(nth(1n, nth(1n, as)), xn)) ? xaAirMkInst(ds, nop, [nth(1n, as), nth(0n, as)], xaAirInstFacts(ins), xaAirInstSrc(ins), null) : ins));
    return xaAirOptLoopEq2uInsts(insts, al_wrap((i + 1n)), n, cn, xn, eop, nop, cons(nins, acc));
  }
}

/** Walk fast-clone blocks `blks` to rewrite guard block `gbn`'s `l.eq`/`l.ne` guard to `l.uge`/`l.ult`. */
// local
function xaAirOptLoopEq2uBlks(blks: unknown, gbn: unknown, cn: unknown, xn: unknown, eop: unknown, nop: unknown, acc: unknown): unknown {
  if ((blks === null)) {
    return reverse(acc);
  } else {
    const b = head(blks);
    const b1 = (
      al_equal(xaAirBlkName(b), gbn)
        ? (() => {
          const is = xaAirBlkInsts(b);
          return xaAirMkBlk(
            xaAirBlkId(b),
            xaAirBlkName(b),
            xaAirBlkParams(b),
            xaAirOptLoopEq2uInsts(is, 0n, al_len(is), cn, xn, eop, nop, null),
            xaAirBlkTerm(b),
            xaAirBlkAttrs(b)
          );
        })()
        : b
    );
    return xaAirOptLoopEq2uBlks(tail(blks), gbn, cn, xn, eop, nop, cons(b1, acc));
  }
}

/**
 * Rewrite the cloned `l.eq`/`l.ne` loop guard in `cblks` to `l.uge`/`l.ult` once the BCE dispatch proved
 * `0 <= b0 < lim`, `lim + c > lim`, and `(lim - b0) & (c - 1) = 0`, exposing `0 <=u iv <u lim` to AIR-L/MIR CT checks.
 */
export function xaAirOptLoopEqToU(cblks: unknown, lp: unknown, iv: unknown, dk: unknown, fx_2: unknown, blocks: unknown, bmap: unknown, vmap: unknown): unknown {
  const gbn = (
    (al_truthy(al_vec_ref(iv, 15n)) &&
      (al_vec_ref(iv, 13n) === null) &&
      (al_vec_ref(iv, 14n) === 0n))
      ? (bmap.get(xaAirBlkName(al_vec_ref(blocks, al_vec_ref(iv, 12n)))) ?? null)
      : null
  );
  const cv = ((gbn === null) ? null : (vmap.get(al_vec_ref(iv, 10n)) ?? null));
  const cn = (al_truthy(xaAirOptLicmVarP(cv)) ? nth(1n, cv) : null);
  const x = al_vec_ref(iv, 3n);
  const xn = (
    ((!(cn === null)) && al_truthy(xaAirOptLicmVarP(x)))
      ? (() => {
        const rx = (vmap.get(nth(1n, x)) ?? null);
        if (al_truthy(xaAirOptLicmVarP(rx))) {
          return nth(1n, rx);
        } else {
          return nth(1n, x);
        }
      })()
      : null
  );
  if ((xn === null)) {
    return cblks;
  } else {
    const inv = al_vec_ref(iv, 11n);
    return xaAirOptLoopEq2uBlks(cblks, gbn, cn, xn, (al_truthy(inv) ? "l.eq" : "l.ne"), (al_truthy(inv) ? "l.uge" : "l.ult"), null);
  }
}

