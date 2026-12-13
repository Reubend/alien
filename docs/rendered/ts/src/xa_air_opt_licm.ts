// [Alien pure view (ts) | 237 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
function mapPut(m: any, k: any, v: any): any { const out = new Map(m); out.set(k, v); return out; }
function mapDel(m: any, k: any): any { const out = new Map(m); out.delete(k); return out; }
function cons<A, B>(a: A, b: B): [A, B] { return [a, b]; }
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

/** Normalizes an AIR opcode (string or symbol) to its string spelling. */
export function xaAirOptLicmOpstr(op: unknown): unknown {
  if (stringp(op)) {
    return op;
  } else {
    return al_str(op);
  }
}

/** Linear string membership over a short constant list. */
export function xaAirOptLicmStrInP(s: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_equal(s, head(xs))) {
    return true;
  } else {
    return xaAirOptLicmStrInP(s, tail(xs));
  }
}

/** Total, effect-free, non-trapping opcodes whose speculative execution in a preheader is always safe. */
export function xaAirOptLicmPureOps(): unknown {
  return [
    "l.add",
    "l.sub",
    "l.mul",
    "l.and",
    "l.or",
    "l.xor",
    "l.shl",
    "l.shr",
    "l.sar",
    "l.neg",
    "l.not",
    "l.mulh",
    "l.umulh",
    "l.select",
    "l.zext",
    "l.sext",
    "l.trunc",
    "l.val.bits",
    "l.fix.word",
    "l.fadd",
    "l.fsub",
    "l.fmul",
    "l.fdiv",
    "l.fsqrt",
    "l.ffloor",
    "l.fceil",
    "l.ftrunc",
    "l.fma",
    "l.fmsub",
    "l.fmin",
    "l.fmax",
    "l.cvt.i64.f64",
    "l.cvt.f64.i64",
    "l.cvt.f32.f64",
    "l.cvt.f64.f32",
    "l.bitcast",
    "l.popcnt",
    "l.clz",
    "l.ctz",
    "l.bswap",
    "l.rotr32",
    "l.ptr.add",
    "l.ptr.from.i64",
    "l.i64.to.ptr",
    "l.ptr.to.i64",
    "l.sym.addr",
    "h.const"
  ];
}

/** True when an AIR fact list proves a packed typed vector kind (whose +8 length word is immutable forever). */
export function xaAirOptLicmPvecKindP(facts: unknown): unknown {
  if ((facts === null)) {
    return null;
  } else if ((pairp(head(facts)) && al_equal(head(head(facts)), "kind") && pairp(tail(head(facts))))) {
    const k = nth(1n, head(facts));
    if ((al_equal(k, "i64-vec") ||
      al_equal(k, "f64-vec") ||
      al_equal(k, "i32-vec") ||
      al_equal(k, "f32-vec") ||
      al_equal(k, "u8-vec"))) {
      return true;
    } else {
      return xaAirOptLicmPvecKindP(tail(facts));
    }
  } else {
    return xaAirOptLicmPvecKindP(tail(facts));
  }
}

/** True when `l.tc.load` reads the immutable process-wide `sandbox` slot. */
export function xaAirOptLicmSandboxTcP(op: unknown, args: unknown): unknown {
  return (
    al_equal(op, "l.tc.load") &&
    (
      pairp(args) &&
      (
        pairp(tail(args)) &&
        (
          al_eq(head(nth(1n, args)), sym("imm-sym")) &&
          al_equal(al_str(nth(1n, nth(1n, args))), "sandbox")
        )
      )
    )
  );
}

/**
 * True when `l.load` reads an immutable length word: offset 3 (+8 untagged) of a `val` with proven packed-vector
 * kind, or offset 6 (+8 under the string tag) of a `val` with proven string kind.
 */
export function xaAirOptLicmVecLenArgsP(args: unknown, valtbl: unknown): unknown {
  return (
    pairp(args)
      ? (
        pairp(tail(args))
          ? (
            pairp(tail(tail(args)))
              ? (
                al_eq(head(nth(0n, args)), sym("imm-type"))
                  ? (
                    al_equal(al_str(nth(1n, nth(0n, args))), "i64")
                      ? (
                        al_truthy(xaAirOptLicmVarP(nth(1n, args)))
                          ? (
                            al_eq(head(nth(2n, args)), sym("imm-i"))
                              ? (
                                numberp(nth(1n, nth(2n, args)))
                                  ? (() => {
                                    const off = nth(1n, nth(2n, args));
                                    const facts = xaAirOptLicmFactsOf(nth(1n, nth(1n, args)), valtbl);
                                    if (al_equal(off, 3n)) {
                                      return xaAirOptLicmPvecKindP(facts);
                                    } else if (al_equal(off, 6n)) {
                                      return xaAirOptLicmStrKindP(facts);
                                    } else {
                                      return null;
                                    }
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
}

/** True when an AIR fact list proves a string (whose +8 length word never changes once the object is a string). */
export function xaAirOptLicmStrKindP(facts: unknown): unknown {
  if ((facts === null)) {
    return null;
  } else if ((pairp(head(facts)) &&
    al_equal(head(head(facts)), "kind") &&
    pairp(tail(head(facts))) &&
    al_equal(nth(1n, head(facts)), "string"))) {
    return true;
  } else {
    return xaAirOptLicmStrKindP(tail(facts));
  }
}

/** Classifies an opcode as 'pure, 'div (traps only on a zero divisor), 'load (may fault), 'tc-load or nil. */
export function xaAirOptLicmOpClass(op: unknown): unknown {
  if (al_truthy(xaAirOptLicmStrInP(op, xaAirOptLicmPureOps()))) {
    return sym("pure");
  } else if ((al_equal(op, "l.sdiv") ||
    al_equal(op, "l.udiv") ||
    al_equal(op, "l.srem") ||
    al_equal(op, "l.urem"))) {
    return sym("div");
  } else if ((al_equal(op, "l.load") || al_equal(op, "l.load.imm"))) {
    return sym("load");
  } else if (al_equal(op, "l.tc.load")) {
    return sym("tc-load");
  } else {
    return null;
  }
}

/** Free re-tags that cost no machine work; like constants they move only to feed another hoisted instruction. */
export function xaAirOptLicmFreeOpP(op: unknown): unknown {
  return (al_equal(op, "h.const") || (al_equal(op, "l.val.bits") || al_equal(op, "l.fix.word")));
}

/** True when an operand is an SSA variable reference. */
export function xaAirOptLicmVarP(opnd: unknown): unknown {
  return (pairp(opnd) && al_eq(head(opnd), sym("var")));
}

/** True when an operand list holds no SSA variable reference (an all-immediate constant computation). */
export function xaAirOptLicmNoVarsP(args: unknown): unknown {
  if ((args === null)) {
    return true;
  } else if (al_truthy(xaAirOptLicmVarP(head(args)))) {
    return null;
  } else {
    return xaAirOptLicmNoVarsP(tail(args));
  }
}

/** Bit mask of an integer type narrower than 64 bits, 0 for `i64` (full width) and -1 for any other type. */
export function xaAirOptLicmWidthMask(dty: unknown): unknown {
  if (al_equal(dty, "i8")) {
    return 255n;
  } else if (al_equal(dty, "i16")) {
    return 65535n;
  } else if (al_equal(dty, "i32")) {
    return 4294967295n;
  } else if (al_equal(dty, "i64")) {
    return 0n;
  } else {
    return -1n;
  }
}

/**
 * True when the divisor operand of a `dty` division is an integer immediate that stays non-zero after truncation
 * to the `dty` width (so `(i 256)` divides an `i8` by zero and is rejected). Non-integer types, float immediates
 * and narrow-type immediates outside +-2^32 are conservatively rejected.
 */
export function xaAirOptLicmNonzeroImmP(opnd: unknown, dty: unknown): unknown {
  const mask = xaAirOptLicmWidthMask(dty);
  const n = ((pairp(opnd) && al_eq(head(opnd), sym("imm-i")) && pairp(tail(opnd))) ? nth(1n, opnd) : null);
  if (((!numberp(n)) || f64p(n) || (mask === -1n))) {
    return null;
  } else if ((mask === 0n)) {
    return al_bool((!(n === 0n)));
  } else if (((n < -4294967296n) || (n > 4294967296n))) {
    return null;
  } else {
    return al_bool((!((n & mask) === 0n)));
  }
}

/** True when an item list (attributes, facts) contains a bare or keyed entry named `key`. */
export function xaAirOptLicmTagP(items: unknown, key: unknown): unknown {
  if ((!pairp(items))) {
    return null;
  } else if (al_equal(al_str((pairp(head(items)) ? head(head(items)) : head(items))), key)) {
    return true;
  } else {
    return xaAirOptLicmTagP(tail(items), key);
  }
}

/** Fact list of an SSA value from the value table, or nil. */
export function xaAirOptLicmFactsOf(vn: unknown, valtbl: unknown): unknown {
  const e = ((valtbl === null) ? null : (valtbl.get(vn) ?? null));
  if (pairp(e)) {
    return nth(2n, e);
  } else {
    return null;
  }
}

/** Type of an SSA value from the value table, or nil. */
export function xaAirOptLicmTypeOf(vn: unknown, valtbl: unknown): unknown {
  const e = ((valtbl === null) ? null : (valtbl.get(vn) ?? null));
  if (pairp(e)) {
    return nth(1n, e);
  } else {
    return null;
  }
}

/** True when every fact of `need` also appears in `have` (structural equality). */
export function xaAirOptLicmFactsSubP(need: unknown, have: unknown): unknown {
  if ((need === null)) {
    return true;
  } else if (al_truthy(xaAirOptListHasEqP(have, head(need)))) {
    return xaAirOptLicmFactsSubP(tail(need), have);
  } else {
    return null;
  }
}

/** True when a fact list proves its value a non-pointer word (fixnum, or tag 0 / tag 7 immediate). */
export function xaAirOptLicmNonptrFactsP(facts: unknown): unknown {
  if ((facts === null)) {
    return null;
  } else if (al_equal(head(facts), "fix")) {
    return true;
  } else if (al_equal(head(facts), ["tag", 0n])) {
    return true;
  } else if (al_equal(head(facts), ["tag", 7n])) {
    return true;
  } else {
    return xaAirOptLicmNonptrFactsP(tail(facts));
  }
}

/** Fresh name `base` + `sfx` + n (n >= 0) not present in valtbl or the `taken` map. */
export function xaAirOptLicmFresh(base: unknown, sfx: unknown, n: bigint, valtbl: unknown, taken: unknown): unknown {
  const cand = (base + (sfx + numberToString(n)));
  if ((valtbl.has(cand) || taken.has(cand))) {
    return xaAirOptLicmFresh(base, sfx, al_wrap((n + 1n)), valtbl, taken);
  } else {
    return cand;
  }
}

/** Fresh block name `pfx` + n not present in the block-name index. */
export function xaAirOptLicmFreshBlk(pfx: unknown, n: bigint, blkidx: unknown): unknown {
  const cand = (pfx + numberToString(n));
  if (blkidx.has(cand)) {
    return xaAirOptLicmFreshBlk(pfx, al_wrap((n + 1n)), blkidx);
  } else {
    return cand;
  }
}

/**
 * True when an instruction defines a word that is never a heap pointer: `l.fix.word`, or `h.const` of an integer
 * or nil immediate.
 */
export function xaAirOptLicmNonptrDefP(op: unknown, args: unknown): unknown {
  if (al_equal(op, "l.fix.word")) {
    return true;
  } else if (al_equal(op, "h.const")) {
    const a = (pairp(args) ? head(args) : null);
    return (pairp(a) && (al_eq(head(a), sym("imm-i")) || al_eq(head(a), sym("imm-nil"))));
  } else {
    return null;
  }
}

/** True when some id in a successor list is at or before block `b` (every CFG cycle has such an edge). */
export function xaAirOptLicmAnyLeP(ss: unknown, b: bigint): unknown {
  if ((ss === null)) {
    return null;
  } else if ((head(ss) <= b)) {
    return true;
  } else {
    return xaAirOptLicmAnyLeP(tail(ss), b);
  }
}

/** Cheap necessary condition for a natural loop: some terminator edge retreats in block order. */
export function xaAirOptLicmHasRetreatP(blocks: unknown, b: bigint, nb: bigint, blkidx: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else if (al_truthy(xaAirOptLicmAnyLeP(xaAirOptBlkSuccsOpt(al_vec_ref(blocks, b), blkidx, null), b))) {
    return true;
  } else {
    return xaAirOptLicmHasRetreatP(blocks, al_wrap((b + 1n)), nb, blkidx);
  }
}

/** Adds the backedges `b -> s` (s dominates b) of one block to the header -> latches map. */
export function xaAirOptLicmBeSuccs(ss: unknown, b: unknown, idom: unknown, hm: unknown): unknown {
  if ((ss === null)) {
    return hm;
  } else if (al_truthy(xaAirVDomP(head(ss), b, idom))) {
    const h = head(ss);
    return xaAirOptLicmBeSuccs(tail(ss), b, idom, mapPut(hm, h, cons(b, (hm.get(h) ?? null))));
  } else {
    return xaAirOptLicmBeSuccs(tail(ss), b, idom, hm);
  }
}

/** Collects the header -> latches map over all reachable blocks in RPO. */
export function xaAirOptLicmBackedges(rpo: unknown, blocks: unknown, blkidx: unknown, idom: unknown, hm: unknown): unknown {
  if ((rpo === null)) {
    return hm;
  } else {
    const b = head(rpo);
    return xaAirOptLicmBackedges(tail(rpo), blocks, blkidx, idom, xaAirOptLicmBeSuccs(xaAirOptBlkSuccsOpt(al_vec_ref(blocks, b), blkidx, null), b, idom, hm));
  }
}

/** Loop headers in reverse RPO, so inner loops are processed before the loops that contain them. */
export function xaAirOptLicmHeaders(rpo: unknown, hm: unknown, acc: unknown): unknown {
  if ((rpo === null)) {
    return acc;
  } else if (hm.has(head(rpo))) {
    return xaAirOptLicmHeaders(tail(rpo), hm, cons(head(rpo), acc));
  } else {
    return xaAirOptLicmHeaders(tail(rpo), hm, acc);
  }
}

/** Pushes the reachable predecessors of a block onto a worklist. */
export function xaAirOptLicmPushPreds(ps: unknown, rn: unknown, wl: unknown): unknown {
  if ((ps === null)) {
    return wl;
  } else if (rn.has(head(ps))) {
    return xaAirOptLicmPushPreds(tail(ps), rn, cons(head(ps), wl));
  } else {
    return xaAirOptLicmPushPreds(tail(ps), rn, wl);
  }
}

/** Grows a loop body backwards from its latches, stopping at blocks already in the body (the header first). */
export function xaAirOptLicmBodyWl(wl: unknown, body: unknown, predsM: unknown, rn: unknown): unknown {
  if ((wl === null)) {
    return body;
  } else if (body.has(head(wl))) {
    return xaAirOptLicmBodyWl(tail(wl), body, predsM, rn);
  } else {
    const b = head(wl);
    return xaAirOptLicmBodyWl(xaAirOptLicmPushPreds((predsM.get(b) ?? null), rn, tail(wl)), mapPut(body, b, true), predsM, rn);
  }
}

/** Body blocks in RPO order. */
export function xaAirOptLicmBodyOrder(rpo: unknown, body: unknown, acc: unknown): unknown {
  if ((rpo === null)) {
    return reverse(acc);
  } else if (body.has(head(rpo))) {
    return xaAirOptLicmBodyOrder(tail(rpo), body, cons(head(rpo), acc));
  } else {
    return xaAirOptLicmBodyOrder(tail(rpo), body, acc);
  }
}

/** Predecessors of the header that lie outside the loop body (reachable or not). */
export function xaAirOptLicmOutsidePreds(ps: unknown, body: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else if (body.has(head(ps))) {
    return xaAirOptLicmOutsidePreds(tail(ps), body, acc);
  } else {
    return xaAirOptLicmOutsidePreds(tail(ps), body, cons(head(ps), acc));
  }
}

/**
 * Folds one opcode into a loop summary `(sp mem bar call)`: safepoint/alloc, memory write/call/volatile, region
 * barrier, and any call (including the safepoint-free raw C calls, which still clobber every caller-saved register).
 * A three-element summary (the counted-loop pass's) reads its missing `call` slot as nil.
 */
export function xaAirOptLicmSumOp(op: unknown, sum_2: unknown): unknown {
  const info = xaAirOpInfo(op);
  const call = al_or(
    nth(3n, sum_2),
    () => (
      al_bool((al_len(op) >= 4n)) &&
      (
        al_bool((al_at(op, 0n) === 99n)) &&
        (
          al_bool((al_at(op, 1n) === 97n)) &&
          (al_bool((al_at(op, 2n) === 108n)) && al_bool((al_at(op, 3n) === 108n)))
        )
      )
    )
  );
  if ((info === null)) {
    return [nth(0n, sum_2), nth(1n, sum_2), true, call];
  } else {
    const eff = nth(4n, info);
    const fl = nth(5n, info);
    const sp = (al_bool((!((fl & 1n) === 0n))) || al_bool((!((eff & 28n) === 0n))));
    const mem = (al_bool((!((eff & 130n) === 0n))) || al_bool((!((fl & 514n) === 0n))));
    const bar = al_bool((!((fl & 480n) === 0n)));
    return [
      (al_truthy(sp) ? sp : nth(0n, sum_2)),
      (al_truthy(mem) ? mem : nth(1n, sum_2)),
      (al_truthy(bar) ? bar : nth(2n, sum_2)),
      call
    ];
  }
}

/** Folds every instruction of one block into a loop summary (`rt_w1d_hash_seed` is an inline pure read). */
export function xaAirOptLicmSumInsts(insts: unknown, i: bigint, n: bigint, sum_2: unknown): unknown {
  if ((i >= n)) {
    return sum_2;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = xaAirOptLicmOpstr(xaAirInstOp(ins));
    return xaAirOptLicmSumInsts(insts, al_wrap((i + 1n)), n, (
      (al_equal(op, "call.rt") && al_equal(xaAirVCalleeName(xaAirInstArgs(ins)), "rt_w1d_hash_seed"))
        ? sum_2
        : xaAirOptLicmSumOp(op, sum_2)
    ));
  }
}

/**
 * Summary `(sp mem bar call hot-call)` of all loop body blocks; a terminator with effects counts as a barrier, and
 * `hot-call` marks a call outside the `cold` blocks (whose calls save the caller-saved registers around themselves).
 */
export function xaAirOptLicmSummary(bids: unknown, bm: unknown, blocks: unknown, sum_2: unknown): unknown {
  if ((bids === null)) {
    return sum_2;
  } else {
    const b = head(bids);
    const insts = (bm.get(b) ?? null);
    const blk = al_vec_ref(blocks, b);
    const term = xaAirBlkTerm(blk);
    const tinfo = ((term === null) ? null : xaAirOpInfo(xaAirOptLicmOpstr(xaAirTermOp(term))));
    const tbar = (al_bool((tinfo === null)) || al_bool((!(nth(4n, tinfo) === 0n))));
    const s1 = xaAirOptLicmSumInsts(insts, 0n, al_len(insts), [nth(0n, sum_2), nth(1n, sum_2), nth(2n, sum_2), null]);
    const hot = al_or(
      nth(4n, sum_2),
      () => (
        al_truthy(nth(3n, s1))
          ? al_bool((!(al_truthy(xaAirOptLicmTagP(xaAirBlkAttrs(blk), "cold")))))
          : null
      )
    );
    return xaAirOptLicmSummary(tail(bids), bm, blocks, [
      nth(0n, s1),
      nth(1n, s1),
      (al_truthy(tbar) ? tbar : nth(2n, s1)),
      al_or(nth(3n, sum_2), () => nth(3n, s1)),
      hot
    ]);
  }
}

/** Edge-argument lists of every `blk-ref` / `sw-arm` operand of a terminator that targets block `hname`. */
export function xaAirOptLicmRefsTo(args: unknown, hname: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return acc;
  } else {
    const a = head(args);
    const r = ((pairp(a) && al_eq(head(a), sym("blk-ref"))) ? a : ((pairp(a) && al_eq(head(a), sym("sw-arm"))) ? nth(2n, a) : null));
    if ((pairp(r) && al_eq(head(r), sym("blk-ref")) && al_equal(nth(1n, r), hname))) {
      return xaAirOptLicmRefsTo(tail(args), hname, cons(nth(2n, r), acc));
    } else {
      return xaAirOptLicmRefsTo(tail(args), hname, acc);
    }
  }
}

/** Edge-argument lists of every edge from the blocks `bids` into the header `hname`. */
export function xaAirOptLicmEdgeArgs(bids: unknown, blocks: unknown, hname: unknown, acc: unknown): unknown {
  if ((bids === null)) {
    return acc;
  } else {
    const term = xaAirBlkTerm(al_vec_ref(blocks, head(bids)));
    return xaAirOptLicmEdgeArgs(tail(bids), blocks, hname, ((term === null) ? acc : xaAirOptLicmRefsTo(xaAirTermArgs(term), hname, acc)));
  }
}

/** True when argument `k` of every edge-argument list is exactly the variable `pname`. */
export function xaAirOptLicmAllPassP(argLists: unknown, k: bigint, pname: unknown): unknown {
  if ((argLists === null)) {
    return true;
  } else if (al_equal(nth(k, head(argLists)), [sym("var"), pname])) {
    return xaAirOptLicmAllPassP(tail(argLists), k, pname);
  } else {
    return null;
  }
}

/** True when argument `k` of every edge-argument list equals the operand `x`. */
export function xaAirOptLicmAllSameP(argLists: unknown, k: bigint, x: unknown): unknown {
  if ((argLists === null)) {
    return true;
  } else if (al_equal(nth(k, head(argLists)), x)) {
    return xaAirOptLicmAllSameP(tail(argLists), k, x);
  } else {
    return null;
  }
}

/**
 * Maps each header parameter that every latch passes back unchanged to its preheader value: the variable on every
 * preheader edge (same type, facts holding at `pre`), or the parameter itself for a new entry preheader.
 */
export function xaAirOptLicmInvParams(params: unknown, k: bigint, latchArgs: unknown, preArgs: unknown, entryP: unknown, pre: unknown, blocks: unknown, blkidx: unknown, predsM: unknown, idom: unknown, valtbl: unknown, ps: unknown): unknown {
  if ((params === null)) {
    return ps;
  } else {
    const p = head(params);
    const pn = nth(0n, p);
    const pass = xaAirOptLicmAllPassP(latchArgs, k, pn);
    const x = ((!al_truthy(pass)) ? null : (al_truthy(entryP) ? [sym("var"), pn] : ((preArgs === null) ? null : nth(k, head(preArgs)))));
    const ok = (
      (!(x === null))
        ? (
          al_truthy(entryP)
            ? entryP
            : (
              al_truthy(xaAirOptLicmVarP(x))
                ? (
                  al_truthy(xaAirOptLicmAllSameP(preArgs, k, x))
                    ? (
                      al_equal(xaAirOptLicmTypeOf(nth(1n, x), valtbl), nth(1n, p))
                        ? xaAirOptLicmFactsAtPreP(nth(2n, p), nth(1n, x), pre, blocks, blkidx, predsM, idom, valtbl)
                        : null
                    )
                    : null
                )
                : null
            )
        )
        : null
    );
    return xaAirOptLicmInvParams(tail(params), al_wrap((k + 1n)), latchArgs, preArgs, entryP, pre, blocks, blkidx, predsM, idom, valtbl, (al_truthy(ok) ? mapPut(ps, pn, x) : ps));
  }
}

/**
 * Loop context: (vec body hoist-overrides param-subst valtbl blocks sp mem jump-p merged blkidx call hot-call), where
 * `merged` maps every hoisted duplicate merged so far (section 6b) to the operand of the copy that replaced it, `call`
 * marks a loop with any call and `hot-call` one with a call outside its `cold` blocks.
 * Loop context with optional immutable-string in-bounds context `cstr-cx` (`(cons ib-m slen-m)`).
 */
export function xaAirOptLicmMkCxEx(body: unknown, ovr: unknown, ps: unknown, valtbl: unknown, blocks: unknown, sp: unknown, mem: unknown, jumpP: unknown, merged: unknown, blkidx: unknown, call: unknown, hotCall: unknown, cstrCx: unknown): unknown {
  return [body, ovr, ps, valtbl, blocks, sp, mem, jumpP, merged, blkidx, call, hotCall, cstrCx];
}

export function xaAirOptLicmMkCx(body: unknown, ovr: unknown, ps: unknown, valtbl: unknown, blocks: unknown, sp: unknown, mem: unknown, jumpP: unknown, merged: unknown, blkidx: unknown, call: unknown, hotCall: unknown): unknown {
  return [body, ovr, ps, valtbl, blocks, sp, mem, jumpP, merged, blkidx, call, hotCall, null];
}

/** Name `vn` resolved through the merged-duplicate map (at most 64 hops, as xa-air-opt-subst-resolve). */
export function xaAirOptLicmResolve(vn: unknown, merged: unknown, k: bigint): unknown {
  if (((k >= 64n) || (!merged.has(vn)))) {
    return vn;
  } else {
    return xaAirOptLicmResolve(nth(1n, (merged.get(vn) ?? null)), merged, al_wrap((k + 1n)));
  }
}

/** True when a block parameter list declares `vn`. */
export function xaAirOptLicmParamHasP(params: unknown, vn: unknown): unknown {
  if ((params === null)) {
    return null;
  } else if (al_equal(nth(0n, head(params)), vn)) {
    return true;
  } else {
    return xaAirOptLicmParamHasP(tail(params), vn);
  }
}

/**
 * Validated definition site `(blk inst-or-nil)` of `vn`: the value-table coordinates, accepted only when the
 * parameter list or instruction found there in the original blocks really defines `vn`; nil otherwise.
 */
export function xaAirOptLicmSite(vn: unknown, valtbl: unknown, blocks: unknown): unknown {
  const e = ((valtbl === null) ? null : (valtbl.get(vn) ?? null));
  if ((!(pairp(e) &&
    numberp(nth(3n, e)) &&
    numberp(nth(4n, e)) &&
    (nth(3n, e) >= 0n) &&
    (nth(3n, e) < al_len(blocks))))) {
    return null;
  } else {
    const blk = al_vec_ref(blocks, nth(3n, e));
    const i = nth(4n, e);
    if ((i < 0n)) {
      if (al_truthy(xaAirOptLicmParamHasP(xaAirBlkParams(blk), vn))) {
        return [nth(3n, e), null];
      } else {
        return null;
      }
    } else if ((i >= al_len(xaAirBlkInsts(blk)))) {
      return null;
    } else {
      const ins = al_vec_ref(xaAirBlkInsts(blk), i);
      if (al_truthy(xaAirOptLicmParamHasP(xaAirInstDsts(ins), vn))) {
        return [nth(3n, e), ins];
      } else {
        return null;
      }
    }
  }
}

/** Defining block of `vn`: the preheader it was hoisted into, else its validated site, else nil (loop variant). */
export function xaAirOptLicmDblk(vn: unknown, cx: unknown): unknown {
  if ((al_vec_ref(cx, 1n)).has(vn)) {
    return ((al_vec_ref(cx, 1n)).get(vn) ?? null);
  } else {
    const site = xaAirOptLicmSite(vn, al_vec_ref(cx, 3n), al_vec_ref(cx, 4n));
    if ((site === null)) {
      return null;
    } else {
      return nth(0n, site);
    }
  }
}

/** True when `vn` is defined outside the loop body. */
export function xaAirOptLicmOutsideP(vn: unknown, cx: unknown): unknown {
  const db = xaAirOptLicmDblk(vn, cx);
  return (numberp(db) && al_bool((!((al_vec_ref(cx, 0n)).has(db)))));
}

/** True when the instruction defining `vn` yields a non-pointer word (see xa-air-opt-licm-nonptr-def-p). */
export function xaAirOptLicmNonptrVnP(vn: unknown, cx: unknown): unknown {
  const site = xaAirOptLicmSite(vn, al_vec_ref(cx, 3n), al_vec_ref(cx, 4n));
  const ins = ((site === null) ? null : nth(1n, site));
  return (
    (!(ins === null))
      ? xaAirOptLicmNonptrDefP(xaAirOptLicmOpstr(xaAirInstOp(ins)), xaAirInstArgs(ins))
      : null
  );
}

/**
 * Rewrites one operand through the merged-duplicate and invariant-parameter maps, or returns 'no when it is not
 * loop invariant.
 */
export function xaAirOptLicmMapOpnd(a: unknown, cx: unknown, sel: unknown): unknown {
  if ((!al_truthy(xaAirOptLicmVarP(a)))) {
    return a;
  } else {
    const vn0 = nth(1n, a);
    const merged = al_vec_ref(cx, 8n);
    const vn = ((al_len(merged) === 0n) ? vn0 : xaAirOptLicmResolve(vn0, merged, 0n));
    const a1 = (al_eq(vn, vn0) ? a : [sym("var"), vn]);
    const ps = al_vec_ref(cx, 2n);
    if (ps.has(vn)) {
      return (ps.get(vn) ?? null);
    } else if (sel.has(vn)) {
      return a1;
    } else if (al_truthy(xaAirOptLicmOutsideP(vn, cx))) {
      return a1;
    } else {
      return sym("no");
    }
  }
}

/** Rewrites an operand list for the preheader, or returns 'no when any operand varies inside the loop. */
export function xaAirOptLicmMapArgs(args: unknown, cx: unknown, sel: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return reverse(acc);
  } else {
    const m = xaAirOptLicmMapOpnd(head(args), cx, sel);
    if (al_eq(m, sym("no"))) {
      return sym("no");
    } else {
      return xaAirOptLicmMapArgs(tail(args), cx, sel, cons(m, acc));
    }
  }
}

/** True when every `len-of` fact names a value available in the preheader. */
export function xaAirOptLicmFactsOkP(facts: unknown, cx: unknown, sel: unknown): unknown {
  if ((facts === null)) {
    return true;
  } else if ((pairp(head(facts)) && al_equal(head(head(facts)), "len-of"))) {
    const vn = nth(1n, head(facts));
    if ((sel.has(vn) || (al_truthy(xaAirOptLicmOutsideP(vn, cx)) && (!((al_vec_ref(cx, 2n)).has(vn)))))) {
      return xaAirOptLicmFactsOkP(tail(facts), cx, sel);
    } else {
      return null;
    }
  } else {
    return xaAirOptLicmFactsOkP(tail(facts), cx, sel);
  }
}

/** True when an operand of type `val` is a proven non-pointer, so its raw bits survive a moving GC. */
export function xaAirOptLicmStableP(orig: unknown, mapped: unknown, cx: unknown): unknown {
  const valtbl = al_vec_ref(cx, 3n);
  return (
    (!al_truthy(xaAirOptLicmVarP(mapped)))
      ? true
      : (
        (!(al_equal(xaAirOptLicmTypeOf(nth(1n, mapped), valtbl), "val")))
          ? true
          : al_or(
            xaAirOptLicmNonptrVnP(nth(1n, mapped), cx),
            () => al_or(
              xaAirOptLicmNonptrVnP(nth(1n, orig), cx),
              () => al_or(
                xaAirOptLicmNonptrFactsP(xaAirOptLicmFactsOf(nth(1n, orig), valtbl)),
                () => xaAirOptLicmNonptrFactsP(xaAirOptLicmFactsOf(nth(1n, mapped), valtbl))
              )
            )
          )
      )
  );
}

/** True when every original/mapped operand pair is GC-stable (see xa-air-opt-licm-stable-p). */
export function xaAirOptLicmAllStableP(origs: unknown, mapped: unknown, cx: unknown): unknown {
  if ((origs === null)) {
    return true;
  } else if (al_truthy(xaAirOptLicmStableP(head(origs), head(mapped), cx))) {
    return xaAirOptLicmAllStableP(tail(origs), tail(mapped), cx);
  } else {
    return null;
  }
}

/** True when the opcode class and loop summary allow executing the instruction once in the preheader. */
export function xaAirOptLicmClassOkP(cls: unknown, args: unknown, dty: unknown, cx: unknown, prefixOk: unknown): unknown {
  if (al_eq(cls, sym("pure"))) {
    return true;
  } else if (al_eq(cls, sym("div"))) {
    return (pairp(args) ? (pairp(tail(args)) ? xaAirOptLicmNonzeroImmP(nth(1n, args), dty) : null) : null);
  } else if (al_eq(cls, sym("load"))) {
    return (
      al_truthy(prefixOk)
        ? (
          al_truthy(al_vec_ref(cx, 7n))
            ? (al_bool((!(al_truthy(al_vec_ref(cx, 5n))))) && al_bool((!(al_truthy(al_vec_ref(cx, 6n))))))
            : null
        )
        : null
    );
  } else {
    return null;
  }
}

/**
 * The preheader copy of a loop-invariant instruction (operands rewritten through invariant parameters), or nil.
 * The cheap destination test runs before the opcode classification.
 */
export function xaAirOptLicmCand(ins: unknown, cx: unknown, sel: unknown, prefixOk: unknown): unknown {
  const dsts = xaAirInstDsts(ins);
  const d0 = ((pairp(dsts) && (tail(dsts) === null)) ? head(dsts) : null);
  const dty = (pairp(d0) ? nth(1n, d0) : null);
  if (((!stringp(dty)) ||
    al_equal(dty, "b1") ||
    (al_equal(dty, "ptr") && al_truthy(al_vec_ref(cx, 5n))))) {
    return null;
  } else {
    return xaAirOptLicmCandOp(ins, dsts, dty, xaAirOptLicmOpstr(xaAirInstOp(ins)), cx, sel, prefixOk);
  }
}

/**
 * Second half of xa-air-opt-licm-cand for a single-result, non-`b1` instruction with opcode string `op`.
 * Also hoists `(l.tc.load i64 sandbox)` when the loop has no non-nogc calls (so sandbox mode cannot toggle),
 * and immutable length words (xa-air-opt-licm-vec-len-args-p) of invariant packed vectors and strings: from the
 * header's load prefix, or from any block of a loop without calls outside its cold blocks (across a hot call the
 * moved length would only trade the load from the object for a reload of its spill slot).
 */
export function xaAirOptLicmCandOp(ins: unknown, dsts: unknown, dty: unknown, op: unknown, cx: unknown, sel: unknown, prefixOk: unknown): unknown {
  const cls = xaAirOptLicmOpClass(op);
  const args = xaAirInstArgs(ins);
  const hsP = (
    al_equal(op, "call.rt") &&
    (
      al_equal(dty, "i64") &&
      (al_bool((xaListLen(args) === 1n)) && al_equal(xaAirVCalleeName(args), "rt_w1d_hash_seed"))
    )
  );
  const sbP = (
    (!(al_truthy(al_vec_ref(cx, 5n))))
      ? (al_eq(cls, sym("tc-load")) ? xaAirOptLicmSandboxTcP(op, args) : null)
      : null
  );
  const vlP = (
    al_equal(op, "l.load")
      ? (
        al_equal(dty, "i64")
          ? (
            al_truthy(xaAirOptLicmVecLenArgsP(args, al_vec_ref(cx, 3n)))
              ? (
                al_bool((!(al_truthy(al_vec_ref(cx, 11n))))) ||
                (
                  al_bool((xaListLen(args) === 3n)) &&
                  (al_eq(xaAirVOpTag(nth(2n, args)), sym("imm-i")) && al_equal(xaAirVOpArg1(nth(2n, args)), 6n))
                )
              )
              : null
          )
          : null
      )
      : null
  );
  const clxP = (
    al_equal(op, "l.loadx")
      ? (
        al_equal(dty, "i8")
          ? (
            (!(al_truthy(xaAirOptLicmTagP(xaAirInstAttrs(ins), "volatile"))))
              ? xaAirOptLicmCstrLoadxOkP(args, cx)
              : null
          )
          : null
      )
      : null
  );
  if ((((cls === null) && (!al_truthy(hsP)) && (!al_truthy(clxP))) ||
    ((!al_truthy(hsP)) &&
      (!al_truthy(sbP)) &&
      (!al_truthy(vlP)) &&
      (!al_truthy(clxP)) &&
      (!(al_truthy(xaAirOptLicmClassOkP(cls, args, dty, cx, prefixOk))))) ||
    (!(al_truthy(xaAirOptLicmFactsOkP(xaAirInstFacts(ins), cx, sel)))))) {
    return null;
  } else {
    const nargs = xaAirOptLicmMapArgs(args, cx, sel, null);
    if (al_eq(nargs, sym("no"))) {
      return null;
    } else if ((al_truthy(vlP) &&
      (!(al_truthy(xaAirOptLicmVecLenArgsP(nargs, al_vec_ref(cx, 3n))))) &&
      (!((al_vec_ref(cx, 2n)).has(nth(1n, nth(1n, args))))))) {
      return null;
    } else if (((!al_truthy(hsP)) &&
      (!al_truthy(sbP)) &&
      (!al_truthy(vlP)) &&
      (!al_truthy(clxP)) &&
      al_truthy(al_vec_ref(cx, 5n)) &&
      (!(al_equal(dty, "val"))) &&
      (!(al_truthy(xaAirOptLicmAllStableP(args, nargs, cx)))))) {
      return null;
    } else {
      return xaAirMkInst(
        dsts,
        xaAirInstOp(ins),
        nargs,
        xaAirInstFacts(ins),
        xaAirInstSrc(ins),
        xaAirInstAttrs(ins)
      );
    }
  }
}

/** True when an instruction cannot fault or have effects, so a later header load may still be hoisted past it. */
export function xaAirOptLicmPrefixSafeP(ins: unknown): unknown {
  const op = xaAirOptLicmOpstr(xaAirInstOp(ins));
  const info = xaAirOpInfo(op);
  return (
    al_bool((!(info === null))) &&
    (al_bool((nth(4n, info) === 0n)) && al_bool((!(al_eq(xaAirOptLicmOpClass(op), sym("load"))))))
  );
}

/**
 * Walks one body block's instructions, collecting preheader copies of invariant instructions in order.
 * State `st` is (list sel-rev sel-set want-set late-set); `skip-p` marks a cold block (only constant computations
 * considered). `want-set` collects the `f64` constants that move on their own (xa-air-opt-licm-fconst-p) out of a
 * non-cold block of a loop without calls or safepoints, `late-set` the length loads moved from outside the header's
 * load prefix; both kinds are optional under the register budget (xa-air-opt-licm-budget).
 */
export function xaAirOptLicmSelInsts(insts: unknown, i: bigint, n: bigint, cx: unknown, st: unknown, prefixOk: unknown, skipP: unknown): unknown {
  if ((i >= n)) {
    return st;
  } else {
    const ins = al_vec_ref(insts, i);
    const constP = xaAirOptLicmNoVarsP(xaAirInstArgs(ins));
    const c = (
      (al_truthy(skipP) && (!al_truthy(constP)))
        ? null
        : xaAirOptLicmCand(ins, cx, nth(1n, st), prefixOk)
    );
    const dn = ((c === null) ? null : nth(0n, head(xaAirInstDsts(ins))));
    const want = xaAirOptLicmWantP(c, skipP, cx);
    const late = (
      al_bool((!(c === null))) &&
      (
        al_bool((!al_truthy(prefixOk))) &&
        al_eq(xaAirOptLicmOpClass(xaAirOptLicmOpstr(xaAirInstOp(c))), sym("load"))
      )
    );
    const st1 = (
      (c === null)
        ? st
        : [
          cons(c, nth(0n, st)),
          mapPut(nth(1n, st), dn, true),
          (al_truthy(want) ? mapPut(nth(2n, st), dn, true) : nth(2n, st)),
          (al_truthy(late) ? mapPut(nth(3n, st), dn, true) : nth(3n, st))
        ]
    );
    const pok = (al_truthy(prefixOk) ? ((!(c === null)) ? true : xaAirOptLicmPrefixSafeP(ins)) : null);
    return xaAirOptLicmSelInsts(insts, al_wrap((i + 1n)), n, cx, st1, pok, skipP);
  }
}

/**
 * True for an `f64` constant materialization `(l.bitcast (type f64) (i bits))`: a two-instruction immediate load on
 * x86-64 (`movabs` + `movq`) that a loop repeats on every iteration unless it moves to the preheader.
 */
export function xaAirOptLicmFconstP(ins: unknown): unknown {
  const dsts = xaAirInstDsts(ins);
  return (
    pairp(dsts)
      ? (
        al_equal(nth(1n, head(dsts)), "f64")
          ? (
            al_equal(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.bitcast")
              ? xaAirOptLicmNoVarsP(xaAirInstArgs(ins))
              : null
          )
          : null
      )
      : null
  );
}

/** Walks the loop body in RPO; only the header starts with an open load prefix. */
export function xaAirOptLicmSelBlks(bids: unknown, hdr: unknown, bm: unknown, blocks: unknown, cx: unknown, st: unknown): unknown {
  if ((bids === null)) {
    return st;
  } else {
    const b = head(bids);
    const insts = (bm.get(b) ?? null);
    const cold = xaAirOptLicmTagP(xaAirBlkAttrs(al_vec_ref(blocks, b)), "cold");
    return xaAirOptLicmSelBlks(tail(bids), hdr, bm, blocks, cx, xaAirOptLicmSelInsts(insts, 0n, al_len(insts), cx, st, al_bool((b === hdr)), cold));
  }
}

/** Adds the variable operands of an instruction to a name set. */
export function xaAirOptLicmAddUses(args: unknown, need: unknown): unknown {
  if ((args === null)) {
    return need;
  } else if (al_truthy(xaAirOptLicmVarP(head(args)))) {
    return xaAirOptLicmAddUses(tail(args), mapPut(need, nth(1n, head(args)), true));
  } else {
    return xaAirOptLicmAddUses(tail(args), need);
  }
}

/** Adds the variables named by `len-of` facts to a name set (a hoisted fact must keep its referent dominating it). */
export function xaAirOptLicmAddFactUses(facts: unknown, need: unknown): unknown {
  if ((facts === null)) {
    return need;
  } else if ((pairp(head(facts)) && al_equal(head(head(facts)), "len-of") && pairp(tail(head(facts))))) {
    return xaAirOptLicmAddFactUses(tail(facts), mapPut(need, nth(1n, head(facts)), true));
  } else {
    return xaAirOptLicmAddFactUses(tail(facts), need);
  }
}

/**
 * Cost filter over the selection in reverse order (users before defs): constants and free re-tags stay only when a
 * kept instruction uses them as an operand or `len-of` fact, or when they are wanted on their own (`want`, see
 * xa-air-opt-licm-sel-insts). Loads are never free, since dropping one would let a later kept load move ahead of it.
 * Returns the kept instructions in original order.
 */
export function xaAirOptLicmKeep(selRev: unknown, need: unknown, acc: unknown, want: unknown): unknown {
  if ((selRev === null)) {
    return acc;
  } else {
    const ins = head(selRev);
    const args = xaAirInstArgs(ins);
    const op = xaAirOptLicmOpstr(xaAirInstOp(ins));
    const dn = nth(0n, head(xaAirInstDsts(ins)));
    const free = (
      (!(al_eq(xaAirOptLicmOpClass(op), sym("load"))))
        ? (
          (!(al_eq(xaAirOptLicmOpClass(op), sym("tc-load"))))
            ? (
              al_truthy(al_or(xaAirOptLicmNoVarsP(args), () => xaAirOptLicmFreeOpP(op)))
                ? al_bool((!want.has(dn)))
                : null
            )
            : null
        )
        : null
    );
    if ((al_truthy(free) && (!need.has(dn)))) {
      return xaAirOptLicmKeep(tail(selRev), need, acc, want);
    } else {
      return xaAirOptLicmKeep(tail(selRev), xaAirOptLicmAddFactUses(xaAirInstFacts(ins), xaAirOptLicmAddUses(args, need)), cons(ins, acc), want);
    }
  }
}

/** Copies the instructions of a block whose single destination is not in the hoisted set. */
export function xaAirOptLicmDropInsts(insts: unknown, i: bigint, n: bigint, hs: unknown, acc: unknown, changed: unknown): unknown {
  if ((i >= n)) {
    if (al_truthy(changed)) {
      return xaAirListToVec(reverse(acc));
    } else {
      return insts;
    }
  } else {
    const ins = al_vec_ref(insts, i);
    const dsts = xaAirInstDsts(ins);
    const hit = (pairp(dsts) && (al_bool((tail(dsts) === null)) && al_bool(hs.has(nth(0n, head(dsts))))));
    return xaAirOptLicmDropInsts(insts, al_wrap((i + 1n)), n, hs, (al_truthy(hit) ? acc : cons(ins, acc)), (al_truthy(changed) ? changed : hit));
  }
}

/** Removes hoisted instructions from every body block in the block -> instructions map. */
export function xaAirOptLicmDropBlks(bids: unknown, bm: unknown, hs: unknown): unknown {
  if ((bids === null)) {
    return bm;
  } else {
    const insts = (bm.get(head(bids)) ?? null);
    return xaAirOptLicmDropBlks(tail(bids), mapPut(bm, head(bids), xaAirOptLicmDropInsts(insts, 0n, al_len(insts), hs, null, null)), hs);
  }
}

/** Appends a list to the elements of a vector, returning a new vector. */
export function xaAirOptLicmVecAppend(v: unknown, i: bigint, n: bigint, tail_2: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(xaRevPrepend(acc, tail_2));
  } else {
    return xaAirOptLicmVecAppend(v, al_wrap((i + 1n)), n, tail_2, cons(al_vec_ref(v, i), acc));
  }
}

/** Loop analysis for header `h` (9-arg wrapper without dominator-guard fact recovery). */
export function xaAirOptLicmLoopInfo(h: unknown, hm: unknown, predsM: unknown, rn: unknown, rpo: unknown, bm: unknown, blocks: unknown, blkidx: unknown, valtbl: unknown): unknown {
  return xaAirOptLicmLoopInfoDom(h, hm, predsM, rn, rpo, null, bm, blocks, blkidx, valtbl);
}

/** Loop analysis for header `h` with dominator tree `idom`: `(body bids pre ps sp mem call hot-call)`. */
export function xaAirOptLicmLoopInfoDom(h: unknown, hm: unknown, predsM: unknown, rn: unknown, rpo: unknown, idom: unknown, bm: unknown, blocks: unknown, blkidx: unknown, valtbl: unknown): unknown {
  const body = xaAirOptLicmBodyWl((hm.get(h) ?? null), mapPut(new Map(), h, true), predsM, rn);
  const bids = xaAirOptLicmBodyOrder(rpo, body, null);
  const outs = xaAirOptLicmOutsidePreds((predsM.get(h) ?? null), body, null);
  const entryP = al_bool((h === 0n));
  const pre = (al_truthy(entryP) ? ((outs === null) ? sym("entry") : null) : ((pairp(outs) && (tail(outs) === null)) ? head(outs) : null));
  const sum_2 = xaAirOptLicmSummary(bids, bm, blocks, [null, null, null, null, null]);
  const hblk = al_vec_ref(blocks, h);
  const hname = xaAirBlkName(hblk);
  const latchArgs = xaAirOptLicmEdgeArgs((hm.get(h) ?? null), blocks, hname, null);
  const preArgs = (numberp(pre) ? xaAirOptLicmEdgeArgs([pre], blocks, hname, null) : null);
  const ps = (
    ((pre === null) || al_truthy(nth(2n, sum_2)))
      ? new Map()
      : xaAirOptLicmInvParams(xaAirBlkParams(hblk), 0n, latchArgs, preArgs, entryP, pre, blocks, blkidx, predsM, idom, valtbl, new Map())
  );
  return [
    body,
    bids,
    (al_truthy(nth(2n, sum_2)) ? null : pre),
    ps,
    nth(0n, sum_2),
    nth(1n, sum_2),
    nth(3n, sum_2),
    nth(4n, sum_2)
  ];
}

/** True when the preheader's terminator is an unconditional `jump` (so its only successor is the header). */
export function xaAirOptLicmPreJumpP(pre: unknown, blocks: unknown): unknown {
  if (al_eq(pre, sym("entry"))) {
    return true;
  } else {
    const term = xaAirBlkTerm(al_vec_ref(blocks, pre));
    return (al_bool((!(term === null))) && al_equal(xaAirOptLicmOpstr(xaAirTermOp(term)), "jump"));
  }
}

/** True when any instruction in list `xs` references SSA var `vn`. */
// local
function xaAirOptLicmListUsesP(xs: unknown, vn: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_truthy(xaAirOptLicmArgsUseP(xaAirInstArgs(head(xs)), vn))) {
    return true;
  } else {
    return xaAirOptLicmListUsesP(tail(xs), vn);
  }
}

/** True when operand list `args` mentions SSA var `vn`. */
// local
function xaAirOptLicmArgsUseP(args: unknown, vn: unknown): unknown {
  if ((args === null)) {
    return null;
  } else if ((al_truthy(xaAirOptLicmVarP(head(args))) && al_equal(nth(1n, head(args)), vn))) {
    return true;
  } else {
    return xaAirOptLicmArgsUseP(tail(args), vn);
  }
}

/**
 * Appends `kept` to preheader vector `pv`, placing it before a final `b1` compare that feeds `blk`'s `br` so
 * backend `cmp + br` fusion is never split by hoisted instructions.
 */
// local
function xaAirOptLicmAppendPre(pv: unknown, blk: unknown, kept: unknown): unknown {
  const n = al_len(pv);
  const tm = xaAirBlkTerm(blk);
  const brVar = (
    ((n > 0n) &&
      (!(tm === null)) &&
      al_equal(xaAirOptLicmOpstr(xaAirTermOp(tm)), "br") &&
      pairp(xaAirTermArgs(tm)) &&
      al_truthy(xaAirOptLicmVarP(head(xaAirTermArgs(tm)))))
      ? nth(1n, head(xaAirTermArgs(tm)))
      : null
  );
  const last = ((brVar === null) ? null : al_vec_ref(pv, al_wrap((n - 1n))));
  const ldsts = ((last === null) ? null : xaAirInstDsts(last));
  const keepLast = (
    al_bool((!(brVar === null))) &&
    (
      pairp(ldsts) &&
      (
        al_bool((tail(ldsts) === null)) &&
        (
          al_equal(nth(0n, head(ldsts)), brVar) &&
          (
            al_equal(al_str(nth(1n, head(ldsts))), "b1") &&
            al_bool((!(al_truthy(xaAirOptLicmListUsesP(kept, brVar)))))
          )
        )
      )
    )
  );
  if (al_truthy(keepLast)) {
    return xaAirOptLicmVecAppend(pv, 0n, al_wrap((n - 1n)), xaAppendFast(kept, [last]), null);
  } else {
    return xaAirOptLicmVecAppend(pv, 0n, n, kept, null);
  }
}

/** Processes one loop. State `gs` is (vec bm overrides entry-hoisted count merged); returns the updated state. */
export function xaAirOptLicmOne(h: unknown, hm: unknown, predsM: unknown, rn: unknown, rpo: unknown, idom: unknown, blocks: unknown, blkidx: unknown, valtbl: unknown, gs: unknown): unknown {
  const bm = al_vec_ref(gs, 0n);
  const dm = al_vec_ref(gs, 1n);
  const li = xaAirOptLicmLoopInfoDom(h, hm, predsM, rn, rpo, idom, bm, blocks, blkidx, valtbl);
  const pre = nth(2n, li);
  if ((pre === null)) {
    return gs;
  } else {
    const cstrCx = xaAirOptLicmCstrCtx(pre, nth(1n, li), predsM, blocks, bm);
    const cx = xaAirOptLicmMkCxEx(nth(0n, li), dm, nth(3n, li), valtbl, blocks, nth(4n, li), nth(5n, li), xaAirOptLicmPreJumpP(pre, blocks), al_vec_ref(gs, 4n), blkidx, nth(6n, li), nth(7n, li), cstrCx);
    const st = xaAirOptLicmSelBlks(nth(1n, li), h, bm, blocks, cx, [null, new Map(), new Map(), new Map()]);
    const kept = xaAirOptLicmKeep(nth(0n, st), new Map(), null, nth(2n, st));
    if ((kept === null)) {
      return gs;
    } else {
      const dd = xaAirOptLicmDedupe(kept, new Map(), new Map(), new Map(), null);
      const nomv = (
        (al_len(gs) > 5n)
          ? (al_truthy(al_vec_ref(gs, 5n)) ? al_bool((!(al_truthy(al_vec_ref(cx, 11n))))) : null)
          : null
      );
      const late1 = (
        al_truthy(nomv)
          ? xaAirOptLicmDropVlLate(nth(0n, dd), nth(3n, st), al_vec_ref(cx, 3n))
          : nth(3n, st)
      );
      return xaAirOptLicmCommit(pre, nth(1n, li), dd, xaAirOptLicmOptional(nth(0n, dd), nth(2n, st), late1), bm, cx, gs);
    }
  }
}

/** Removes immutable vector/string length loads from the optional `late` set in call-free `sv-nomv` loops. */
// local
function xaAirOptLicmDropVlLate(insts: unknown, late: unknown, valtbl: unknown): unknown {
  if (((insts === null) || (al_len(late) === 0n))) {
    return late;
  } else {
    const ins = head(insts);
    const ds = xaAirInstDsts(ins);
    const dn = (pairp(ds) ? nth(0n, head(ds)) : null);
    const isVl = (
      (!(dn === null))
        ? (
          late.has(dn)
            ? (
              al_equal(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.load")
                ? xaAirOptLicmVecLenArgsP(xaAirInstArgs(ins), valtbl)
                : null
            )
            : null
        )
        : null
    );
    return xaAirOptLicmDropVlLate(tail(insts), (al_truthy(isVl) ? mapDel(late, dn) : late), valtbl);
  }
}

/**
 * Names of the optional moves of a deduplicated kept list: the new-kind length loads (`late`) and the wanted `f64`
 * constants (`want`) that no other kept instruction reads (after merging, so a constant whose duplicate is read is
 * not optional), i.e. those the original cost model would have left in the loop.
 */
export function xaAirOptLicmOptional(kept: unknown, want: unknown, late: unknown): unknown {
  const need = xaAirOptLicmNeedSet(kept, new Map());
  return xaAirOptLicmOptionalLoop(mapKeys(want), need, ((al_len(late) === 0n) ? new Map() : xaAirOptLicmNameSet(mapKeys(late), new Map())));
}

/** Adds every wanted constant not in `need` to the optional set. */
export function xaAirOptLicmOptionalLoop(ws: unknown, need: unknown, opt: unknown): unknown {
  if ((ws === null)) {
    return opt;
  } else if (need.has(head(ws))) {
    return xaAirOptLicmOptionalLoop(tail(ws), need, opt);
  } else {
    return xaAirOptLicmOptionalLoop(tail(ws), need, mapPut(opt, head(ws), true));
  }
}

/** Names read (as operands or `len-of` facts) by the instructions of a list. */
export function xaAirOptLicmNeedSet(insts: unknown, need: unknown): unknown {
  if ((insts === null)) {
    return need;
  } else {
    return xaAirOptLicmNeedSet(tail(insts), xaAirOptLicmAddFactUses(xaAirInstFacts(head(insts)), xaAirOptLicmAddUses(xaAirInstArgs(head(insts)), need)));
  }
}

/**
 * Applies one loop's budgeted hoist (xa-air-opt-licm-budget over the merged list `dd` of xa-air-opt-licm-dedupe,
 * with the optional names `opt`): drops the moved instructions and their merged duplicates from the body, appends
 * the moved ones to the preheader (or records them for the new entry preheader), points their def-block overrides at
 * it and records the merges.
 */
export function xaAirOptLicmCommit(pre: unknown, bids: unknown, dd: unknown, opt: unknown, bm: unknown, cx: unknown, gs: unknown): unknown {
  const groups = nth(2n, dd);
  const opt1 = xaAirOptLicmTrimOpt(nth(0n, dd), groups, nth(1n, dd), opt, bids, bm, cx);
  const us = xaAirOptLicmBudget(nth(0n, dd), groups, nth(1n, dd), opt1, bids, bm, cx);
  if ((us === null)) {
    return gs;
  } else {
    const names = xaAirOptLicmDstNames(us, groups, null);
    const bm1 = xaAirOptLicmDropBlks(bids, bm, xaAirOptLicmNameSet(names, new Map()));
    const merged = xaAirOptLicmMergeKept(us, groups, al_vec_ref(gs, 4n));
    const cnt = al_wrap((al_vec_ref(gs, 3n) + xaListLen(names)));
    if (al_eq(pre, sym("entry"))) {
      return [bm1, al_vec_ref(gs, 1n), us, cnt, merged, ((al_len(gs) > 5n) ? al_vec_ref(gs, 5n) : null)];
    } else {
      const pv = (bm1.get(pre) ?? null);
      return [
        mapPut(bm1, pre, xaAirOptLicmAppendPre(pv, al_vec_ref(al_vec_ref(cx, 4n), pre), us)),
        xaAirOptLicmMoveNames(names, pre, al_vec_ref(gs, 1n)),
        al_vec_ref(gs, 2n),
        cnt,
        merged,
        ((al_len(gs) > 5n) ? al_vec_ref(gs, 5n) : null)
      ];
    }
  }
}

/** Runs xa-air-opt-licm-one over the headers (inner loops first, the entry loop last). */
export function xaAirOptLicmLoops(hdrs: unknown, hm: unknown, predsM: unknown, rn: unknown, rpo: unknown, idom: unknown, blocks: unknown, blkidx: unknown, valtbl: unknown, gs: unknown): unknown {
  if ((hdrs === null)) {
    return gs;
  } else {
    return xaAirOptLicmLoops(tail(hdrs), hm, predsM, rn, rpo, idom, blocks, blkidx, valtbl, xaAirOptLicmOne(head(hdrs), hm, predsM, rn, rpo, idom, blocks, blkidx, valtbl, gs));
  }
}

/** Initial block -> instructions map. */
/** @unique bm: !map, -> !map */
export function xaAirOptLicmBmInit(blocks: unknown, b: bigint, nb: bigint, bm: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((b >= nb)) {
    return bm;
  } else {
    return xaAirOptLicmBmInit(blocks, al_wrap((b + 1n)), nb, mapPut(bm, b, xaAirBlkInsts(al_vec_ref(blocks, b))));
  }
}

/** Rebuilds the block vector from the instruction map (blocks whose instructions did not change are reused). */
export function xaAirOptLicmBlksFromBm(blocks: unknown, b: bigint, nb: bigint, bm: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return reverse(acc);
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = (bm.get(b) ?? null);
    const nblk = (
      al_eq(insts, xaAirBlkInsts(blk))
        ? blk
        : xaAirMkBlk(
          xaAirBlkId(blk),
          xaAirBlkName(blk),
          xaAirBlkParams(blk),
          insts,
          xaAirBlkTerm(blk),
          xaAirBlkAttrs(blk)
        )
    );
    return xaAirOptLicmBlksFromBm(blocks, al_wrap((b + 1n)), nb, bm, cons(nblk, acc));
  }
}

/** Renames the old entry parameters to fresh names: returns `(new-params subst taken)`. */
export function xaAirOptLicmRenameParams(params: unknown, valtbl: unknown, taken: unknown, subst: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return [reverse(acc), subst, taken];
  } else {
    const p = head(params);
    const pn = nth(0n, p);
    const nn = xaAirOptLicmFresh(pn, "_lh", 0n, valtbl, taken);
    return xaAirOptLicmRenameParams(tail(params), valtbl, mapPut(taken, nn, true), mapPut(subst, pn, [sym("var"), nn]), cons(cons(nn, tail(p)), acc));
  }
}

/** Variable operands passing each entry parameter unchanged (the new preheader's jump arguments). */
export function xaAirOptLicmParamVars(params: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return reverse(acc);
  } else {
    return xaAirOptLicmParamVars(tail(params), cons([sym("var"), nth(0n, head(params))], acc));
  }
}

/**
 * Creates the entry preheader holding `kept`: the new block 0 takes the function parameters and jumps to the old
 * entry, whose parameters (and every use of them) are renamed. Returns the new block list.
 */
export function xaAirOptLicmEntryPre(blks: unknown, kept: unknown, blkidx: unknown, valtbl: unknown): unknown {
  const old = head(blks);
  const params = xaAirBlkParams(old);
  const rn = xaAirOptLicmRenameParams(params, valtbl, new Map(), new Map(), null);
  const renamed = xaAirMkBlk(
    xaAirBlkId(old),
    xaAirBlkName(old),
    nth(0n, rn),
    xaAirBlkInsts(old),
    xaAirBlkTerm(old),
    xaAirBlkAttrs(old)
  );
  const bv = xaAirListToVec(cons(renamed, tail(blks)));
  const sv = xaAirOptApplySubstBlks(bv, 0n, al_len(bv), nth(1n, rn), null);
  const pname = xaAirOptLicmFreshBlk("licm_pre", 0n, blkidx);
  const pterm = xaAirMkTerm(
    "jump",
    [[sym("blk-ref"), xaAirBlkName(old), xaAirOptLicmParamVars(params, null)]],
    null,
    null
  );
  const pblk = xaAirMkBlk(-1n, pname, params, xaAirListToVec(kept), pterm, null);
  return cons(pblk, xaAirOptLicmVecToList(sv, al_wrap((al_len(sv) - 1n)), null));
}

/** Converts a vector to a list. */
export function xaAirOptLicmVecToList(v: unknown, i: bigint, acc: unknown): unknown {
  if ((i < 0n)) {
    return acc;
  } else {
    return xaAirOptLicmVecToList(v, al_wrap((i - 1n)), cons(al_vec_ref(v, i), acc));
  }
}

/** Full analysis and rewrite of a multi-block function known to contain a retreating edge. */
export function xaAirOptLicmRun(fn: unknown, blocks: unknown, blkidx: unknown, valtbl: unknown): unknown {
  const nb = al_len(blocks);
  const pri = xaAirOptBlksPri(blocks, blkidx);
  const predsM = nth(0n, pri);
  const rpo = nth(1n, pri);
  const idom = nth(2n, pri);
  const hm = xaAirOptLicmBackedges(rpo, blocks, blkidx, idom, new Map());
  if ((al_len(hm) === 0n)) {
    return fn;
  } else {
    const rn = xaAirOptBuildRpoNum(rpo, 0n, new Map());
    const gs = xaAirOptLicmLoops(xaAirOptLicmHeaders(rpo, hm, null), hm, predsM, rn, rpo, idom, blocks, blkidx, valtbl, [
      xaAirOptLicmBmInit(blocks, 0n, nb, new Map()),
      new Map(),
      null,
      0n,
      new Map(),
      xaAirVHasAttrP(xaAirFnAttrs(fn), "sv-nomv")
    ]);
    if ((al_vec_ref(gs, 3n) === 0n)) {
      return fn;
    } else {
      const blks = xaAirOptLicmBlksFromBm(blocks, 0n, nb, al_vec_ref(gs, 0n), null);
      const blks2 = (
        (al_vec_ref(gs, 2n) === null)
          ? blks
          : xaAirOptLicmEntryPre(blks, al_vec_ref(gs, 2n), blkidx, valtbl)
      );
      const bv = xaAirListToVec(blks2);
      const merged = al_vec_ref(gs, 4n);
      return xaAirOptRebuildFn(
        fn,
        ((al_len(merged) === 0n) ? bv : xaAirOptApplySubstBlks(bv, 0n, al_len(bv), merged, null))
      );
    }
  }
}

/** Zero-alloc scan for `h.case` in one block's instruction vector. */
// local
function xaAirOptLicmInstsHcaseP(insts: readonly unknown[], i: bigint, n: bigint): boolean {
  if ((i >= n)) {
    return null;
  } else {
    const op = xaAirInstOp(al_vec_ref(insts, i));
    if ((al_equal(op, "h.case") || al_eq(op, sym("h.case")))) {
      return true;
    } else {
      return xaAirOptLicmInstsHcaseP(insts, al_wrap((i + 1n)), n);
    }
  }
}

/** Zero-alloc scan for `h.case` across blocks `b..nb-1` (avoids allocating `iota` list in `xa-air-opt-licm-fn`). */
// local
function xaAirOptLicmBlksHcaseP(blocks: readonly unknown[], b: bigint, nb: bigint): boolean {
  if ((b >= nb)) {
    return null;
  } else if (al_truthy((() => {
    const is = xaAirBlkInsts(al_vec_ref(blocks, b));
    return xaAirOptLicmInstsHcaseP(is, 0n, al_len(is));
  })())) {
    return true;
  } else {
    return xaAirOptLicmBlksHcaseP(blocks, al_wrap((b + 1n)), nb);
  }
}

/**
 * Public AIR-L LICM entry point: hoists loop-invariant, speculation-safe instructions into loop preheaders.
 * Returns the input function unchanged when nothing moves; skips handler and `h.case` functions entirely.
 */
export function xaAirOptLicmFn(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = (vecp(blocks) ? al_len(blocks) : 0n);
  const blkidx = xaAirFnBlkidx(fn);
  if ((nb <= 1n)) {
    return fn;
  } else if ((blkidx === null)) {
    return fn;
  } else if ((!(al_truthy(xaAirOptLicmHasRetreatP(blocks, 0n, nb, blkidx))))) {
    return fn;
  } else if (al_truthy(xaAirOptHasHandlerP(blocks, 0n, nb))) {
    return fn;
  } else if (al_truthy(xaAirOptLicmBlksHcaseP(blocks, 0n, nb))) {
    return fn;
  } else {
    return xaAirOptLicmRun(fn, blocks, blkidx, xaAirFnValtbl(fn));
  }
}

/** Block id list `[i, n)` in descending construction order (reversed back to ascending). */
export function xaAirOptLicmIota(i: bigint, n: bigint, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    return xaAirOptLicmIota(al_wrap((i + 1n)), n, cons(i, acc));
  }
}

/** Applies xa-air-opt-licm-fn to every function of an AIR-L module record (verification is the caller's job). */
export function xaAirOptLicmMod(lmod: unknown): unknown {
  return xaAirMkMod(
    xaAirModName(lmod),
    xaAirModData(lmod),
    xaAirOptLicmFns(xaAirModFuncs(lmod), null),
    xaAirModAttrs(lmod)
  );
}

/** Tail-recursive function-list loop backing xa-air-opt-licm-mod. */
export function xaAirOptLicmFns(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    return xaAirOptLicmFns(tail(fns), cons(xaAirOptLicmFn(head(fns)), acc));
  }
}

/**
 * Merge key of a hoisted instruction: opcode, preheader operands (GVN fragments, xa-air-opt-gvn-arith-key), result
 * type, facts and attributes; nil (never merged) when an operand is neither a variable nor a plain immediate.
 */
export function xaAirOptLicmDdKey(ins: unknown): unknown {
  const k = xaAirOptGvnArithKey(xaAirInstArgs(ins), (xaAirOptLicmOpstr(xaAirInstOp(ins)) + "|"));
  const ty = nth(1n, head(xaAirInstDsts(ins)));
  const facts = xaAirInstFacts(ins);
  const attrs = xaAirInstAttrs(ins);
  if ((k === null)) {
    return null;
  } else {
    return (k + "|" + (stringp(ty) ? ty : formatSexp(ty)) + "|" + ((facts === null) ? "" : formatSexp(facts)) + "|" + ((attrs === null) ? "" : formatSexp(attrs)));
  }
}

/**
 * Merges identical instructions of the kept list in order (operands first rewritten through the merges so far):
 * returns `(unique subst groups)`, where `subst` maps each merged duplicate to `(var first-copy)` and `groups` maps a
 * first copy to its duplicates. Both copies compute the same invariant value in the same preheader.
 */
export function xaAirOptLicmDedupe(kept: unknown, seen: unknown, subst: unknown, groups: unknown, acc: unknown): unknown {
  if ((kept === null)) {
    return [reverse(acc), subst, groups];
  } else {
    const ins = ((al_len(subst) === 0n) ? head(kept) : xaAirOptSubstInst(head(kept), subst));
    const dn = nth(0n, head(xaAirInstDsts(ins)));
    const key = xaAirOptLicmDdKey(ins);
    const first = ((key === null) ? null : (seen.get(key) ?? null));
    if ((first === null)) {
      return xaAirOptLicmDedupe(tail(kept), ((key === null) ? seen : mapPut(seen, key, dn)), subst, groups, cons(ins, acc));
    } else {
      return xaAirOptLicmDedupe(tail(kept), seen, mapPut(subst, dn, [sym("var"), first]), mapPut(groups, first, cons(dn, (groups.get(first) ?? null))), acc);
    }
  }
}

/** Destination names of the moved instructions `us` followed by their merged duplicates (from `groups`). */
export function xaAirOptLicmDstNames(us: unknown, groups: unknown, acc: unknown): unknown {
  if ((us === null)) {
    return acc;
  } else {
    const dn = nth(0n, head(xaAirInstDsts(head(us))));
    return xaAirOptLicmDstNames(tail(us), groups, cons(dn, xaAppendFast((groups.get(dn) ?? null), acc)));
  }
}

/** Name set of a list of names. */
export function xaAirOptLicmNameSet(names: unknown, m: unknown): unknown {
  if ((names === null)) {
    return m;
  } else {
    return xaAirOptLicmNameSet(tail(names), mapPut(m, head(names), true));
  }
}

/** Points the def-block overrides of every name at the preheader `pre`. */
export function xaAirOptLicmMoveNames(names: unknown, pre: unknown, dm: unknown): unknown {
  if ((names === null)) {
    return dm;
  } else {
    return xaAirOptLicmMoveNames(tail(names), pre, mapPut(dm, head(names), pre));
  }
}

/** Adds the duplicates of every moved instruction of `us` to the function-wide merge map (duplicate -> `(var copy)`). */
export function xaAirOptLicmMergeKept(us: unknown, groups: unknown, merged: unknown): unknown {
  if ((us === null)) {
    return merged;
  } else {
    const dn = nth(0n, head(xaAirInstDsts(head(us))));
    return xaAirOptLicmMergeKept(tail(us), groups, xaAirOptLicmMergeDups((groups.get(dn) ?? null), dn, merged));
  }
}

/** Maps each duplicate name to `(var dn)`. */
export function xaAirOptLicmMergeDups(dups: unknown, dn: unknown, merged: unknown): unknown {
  if ((dups === null)) {
    return merged;
  } else {
    return xaAirOptLicmMergeDups(tail(dups), dn, mapPut(merged, head(dups), [sym("var"), dn]));
  }
}

/**
 * Peak live-value caps of a loop for optional moves: x86-64 keeps hot-loop values in its 8 caller-saved GPRs (the
 * 3 callee-saved root registers serve values live across calls, and cold calls save caller-saved registers around
 * themselves), and has 15 SysV XMMs but only 6 on Win64, so both caps keep a margin on every target.
 */
export function xaAirOptLicmGpCap(): bigint {
  return 9n;
}

/** FP register cap (see xa-air-opt-licm-gp-cap). */
export function xaAirOptLicmFpCap(): bigint {
  return 8n;
}

/** Register class of a value type: 'fp for floats and SIMD vectors, nil for `b1` (flags) and unknown types, 'gp else. */
export function xaAirOptLicmRclass(ty: unknown): unknown {
  if (pairp(ty)) {
    return sym("fp");
  } else if ((!stringp(ty))) {
    return null;
  } else if ((al_equal(ty, "f64") || al_equal(ty, "f32"))) {
    return sym("fp");
  } else if (al_equal(ty, "b1")) {
    return null;
  } else {
    return sym("gp");
  }
}

/**
 * Variable names read by terminator operands: the condition and every edge argument (a worklist, so edge argument
 * lists are scanned without recursion).
 */
export function xaAirOptLicmTermVars(args: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return acc;
  } else {
    const a = head(args);
    if (al_truthy(xaAirOptLicmVarP(a))) {
      return xaAirOptLicmTermVars(tail(args), cons(nth(1n, a), acc));
    } else if ((pairp(a) && al_eq(head(a), sym("blk-ref")))) {
      return xaAirOptLicmTermVars(xaAppendFast(nth(2n, a), tail(args)), acc);
    } else if ((pairp(a) &&
      al_eq(head(a), sym("sw-arm")) &&
      pairp(nth(2n, a)) &&
      al_eq(head(nth(2n, a)), sym("blk-ref")))) {
      return xaAirOptLicmTermVars(xaAppendFast(nth(2n, nth(2n, a)), tail(args)), acc);
    } else {
      return xaAirOptLicmTermVars(tail(args), acc);
    }
  }
}

/** True when an instruction moves out of the loop (its single destination is in the hoisted set `hs`). */
export function xaAirOptLicmMovedP(ins: unknown, hs: unknown): unknown {
  const dsts = xaAirInstDsts(ins);
  return (pairp(dsts) && (al_bool((tail(dsts) === null)) && al_bool(hs.has(nth(0n, head(dsts))))));
}

/** Names of a destination or parameter list. */
export function xaAirOptLicmDstList(dsts: unknown, acc: unknown): unknown {
  if ((dsts === null)) {
    return acc;
  } else {
    return xaAirOptLicmDstList(tail(dsts), cons(nth(0n, head(dsts)), acc));
  }
}

/**
 * Forward scan of a block's staying instructions: names read before any definition in the block are added to
 * `uses` (resolved through the merge map `msub`), destinations to `defs`. Returns `(uses defs)`.
 */
export function xaAirOptLicmLvInsts(insts: unknown, i: bigint, n: bigint, hs: unknown, msub: unknown, uses: unknown, defs: unknown): unknown {
  if ((i >= n)) {
    return [uses, defs];
  } else {
    const ins = al_vec_ref(insts, i);
    if (al_truthy(xaAirOptLicmMovedP(ins, hs))) {
      return xaAirOptLicmLvInsts(insts, al_wrap((i + 1n)), n, hs, msub, uses, defs);
    } else {
      return xaAirOptLicmLvInsts(insts, al_wrap((i + 1n)), n, hs, msub, xaAirOptLicmLvAddUses(xaAirOptLicmTermVars(xaAirInstArgs(ins), null), msub, uses, defs), xaAirOptLicmNameSet(xaAirOptLicmDstList(xaAirInstDsts(ins), null), defs));
    }
  }
}

/** Adds the names of `vs` (resolved through `msub`) that `defs` does not define to `uses`. */
export function xaAirOptLicmLvAddUses(vs: unknown, msub: unknown, uses: unknown, defs: unknown): unknown {
  if ((vs === null)) {
    return uses;
  } else {
    const v = xaAirOptLicmResolve(head(vs), msub, 0n);
    return xaAirOptLicmLvAddUses(tail(vs), msub, (defs.has(v) ? uses : mapPut(uses, v, true)), defs);
  }
}

/**
 * Liveness summary `(vec uses defs succs exits)` of block `b` with the instructions of `hs` moved out: the names it
 * reads before defining them, its parameters and staying destinations, and its successor ids inside and outside the
 * loop `body`.
 */
export function xaAirOptLicmLvBlk(b: unknown, bm: unknown, blocks: unknown, blkidx: unknown, body: unknown, hs: unknown, msub: unknown): unknown {
  const blk = al_vec_ref(blocks, b);
  const insts = (bm.get(b) ?? null);
  const term = xaAirBlkTerm(blk);
  const r = xaAirOptLicmLvInsts(insts, 0n, al_len(insts), hs, msub, new Map(), xaAirOptLicmNameSet(xaAirOptLicmDstList(xaAirBlkParams(blk), null), new Map()));
  const uses = xaAirOptLicmLvAddUses(((term === null) ? null : xaAirOptLicmTermVars(xaAirTermArgs(term), null)), msub, nth(0n, r), nth(1n, r));
  const ss = xaAirOptBlkSuccsOpt(blk, blkidx, null);
  return [
    uses,
    nth(1n, r),
    xaAirOptLicmLvSplit(ss, body, true, null),
    xaAirOptLicmLvSplit(ss, body, null, null)
  ];
}

/** Successor ids inside (`in-p`) or outside the loop body. */
export function xaAirOptLicmLvSplit(ss: unknown, body: unknown, inP: unknown, acc: unknown): unknown {
  if ((ss === null)) {
    return acc;
  } else if (al_eq(al_bool(body.has(head(ss))), inP)) {
    return xaAirOptLicmLvSplit(tail(ss), body, inP, cons(head(ss), acc));
  } else {
    return xaAirOptLicmLvSplit(tail(ss), body, inP, acc);
  }
}

/**
 * Liveness summaries of the body blocks `bids` (map id -> summary), plus the exit blocks' read-before-definition
 * sets under 'exit keys (map id -> uses), one level of the code after the loop.
 */
export function xaAirOptLicmLvSums(bids: unknown, bm: unknown, blocks: unknown, blkidx: unknown, body: unknown, hs: unknown, msub: unknown, sums: unknown): unknown {
  if ((bids === null)) {
    return sums;
  } else {
    const s = xaAirOptLicmLvBlk(head(bids), bm, blocks, blkidx, body, hs, msub);
    return xaAirOptLicmLvSums(tail(bids), bm, blocks, blkidx, body, hs, msub, xaAirOptLicmLvExits(al_vec_ref(s, 3n), bm, blocks, blkidx, body, msub, mapPut(sums, head(bids), s)));
  }
}

/** Records the read-before-definition set of every exit block not yet summarized (negative key -1 - id). */
export function xaAirOptLicmLvExits(es: unknown, bm: unknown, blocks: unknown, blkidx: unknown, body: unknown, msub: unknown, sums: unknown): unknown {
  if ((es === null)) {
    return sums;
  } else if (sums.has(al_wrap((-1n - head(es))))) {
    return xaAirOptLicmLvExits(tail(es), bm, blocks, blkidx, body, msub, sums);
  } else {
    return xaAirOptLicmLvExits(tail(es), bm, blocks, blkidx, body, msub, mapPut(sums, al_wrap((-1n - head(es))), al_vec_ref(xaAirOptLicmLvBlk(head(es), bm, blocks, blkidx, body, new Map(), msub), 0n)));
  }
}

/** Adds every key of `src` to the set `dst` unless `minus` holds it. */
export function xaAirOptLicmLvUnion(ks: unknown, src: unknown, minus: unknown, dst: unknown): unknown {
  if ((ks === null)) {
    return dst;
  } else if ((minus.has(head(ks)) || dst.has(head(ks)))) {
    return xaAirOptLicmLvUnion(tail(ks), src, minus, dst);
  } else {
    return xaAirOptLicmLvUnion(tail(ks), src, minus, mapPut(dst, head(ks), true));
  }
}

/** Live-out set of a block: the live-in sets of its body successors and the uses of its exit blocks. */
export function xaAirOptLicmLvOut(succs: unknown, exits: unknown, sums: unknown, lin: unknown, acc: unknown): unknown {
  if ((!(succs === null))) {
    const li = (lin.get(head(succs)) ?? null);
    return xaAirOptLicmLvOut(tail(succs), exits, sums, lin, ((li === null) ? acc : xaAirOptLicmLvUnion(mapKeys(li), li, new Map(), acc)));
  } else if ((!(exits === null))) {
    const eu = (sums.get(al_wrap((-1n - head(exits)))) ?? null);
    return xaAirOptLicmLvOut(null, tail(exits), sums, lin, ((eu === null) ? acc : xaAirOptLicmLvUnion(mapKeys(eu), eu, new Map(), acc)));
  } else {
    return acc;
  }
}

/**
 * One backward pass over the body (`rbids`, reverse RPO): live-in = uses + (live-out - defs). Returns
 * `(lin changed)`; sets only grow, so a size change is a change.
 */
export function xaAirOptLicmLvPass(rbids: unknown, sums: unknown, lin: unknown, chg: unknown): unknown {
  if ((rbids === null)) {
    return [lin, chg];
  } else {
    const b = head(rbids);
    const s = (sums.get(b) ?? null);
    const old = (lin.get(b) ?? null);
    const out = xaAirOptLicmLvOut(al_vec_ref(s, 2n), al_vec_ref(s, 3n), sums, lin, new Map());
    const li = xaAirOptLicmLvUnion(mapKeys(out), out, al_vec_ref(s, 1n), xaAirOptLicmLvUnion(mapKeys(al_vec_ref(s, 0n)), al_vec_ref(s, 0n), new Map(), new Map()));
    const grew = (al_bool((old === null)) || al_bool((!(al_len(li) === al_len(old)))));
    return xaAirOptLicmLvPass(tail(rbids), sums, mapPut(lin, b, li), (al_truthy(chg) ? chg : grew));
  }
}

/** Iterates xa-air-opt-licm-lv-pass to a fixpoint (at most 24 passes). */
export function xaAirOptLicmLvFix(rbids: unknown, sums: unknown, lin: unknown, k: bigint): unknown {
  const r = xaAirOptLicmLvPass(rbids, sums, lin, null);
  if (((!(al_truthy(nth(1n, r)))) || (k >= 24n))) {
    return nth(0n, r);
  } else {
    return xaAirOptLicmLvFix(rbids, sums, nth(0n, r), al_wrap((k + 1n)));
  }
}

/** Pressure counters `(vec live gp fp gpk fpk)` after making the names `vs` (resolved through `msub`) live. */
export function xaAirOptLicmPkAdd(vs: unknown, msub: unknown, valtbl: unknown, pk: unknown): unknown {
  if ((vs === null)) {
    return pk;
  } else {
    const v = xaAirOptLicmResolve(head(vs), msub, 0n);
    return xaAirOptLicmPkAdd(tail(vs), msub, valtbl, (
      (al_vec_ref(pk, 0n)).has(v)
        ? pk
        : (() => {
          const c = xaAirOptLicmRclass(xaAirOptLicmTypeOf(v, valtbl));
          return [
            mapPut(al_vec_ref(pk, 0n), v, true),
            (al_eq(c, sym("gp")) ? al_wrap((al_vec_ref(pk, 1n) + 1n)) : al_vec_ref(pk, 1n)),
            (al_eq(c, sym("fp")) ? al_wrap((al_vec_ref(pk, 2n) + 1n)) : al_vec_ref(pk, 2n)),
            al_vec_ref(pk, 3n),
            al_vec_ref(pk, 4n)
          ];
        })()
    ));
  }
}

/** Pressure counters after killing the destinations `ds` (not live above their definition). */
export function xaAirOptLicmPkKill(ds: unknown, valtbl: unknown, pk: unknown): unknown {
  if ((ds === null)) {
    return pk;
  } else {
    return xaAirOptLicmPkKill(tail(ds), valtbl, (
      (!((al_vec_ref(pk, 0n)).has(head(ds))))
        ? pk
        : (() => {
          const c = xaAirOptLicmRclass(xaAirOptLicmTypeOf(head(ds), valtbl));
          return [
            mapDel(al_vec_ref(pk, 0n), head(ds)),
            (al_eq(c, sym("gp")) ? al_wrap((al_vec_ref(pk, 1n) - 1n)) : al_vec_ref(pk, 1n)),
            (al_eq(c, sym("fp")) ? al_wrap((al_vec_ref(pk, 2n) - 1n)) : al_vec_ref(pk, 2n)),
            al_vec_ref(pk, 3n),
            al_vec_ref(pk, 4n)
          ];
        })()
    ));
  }
}

/** Records the current counts in the peaks. */
export function xaAirOptLicmPkMark(pk: unknown): unknown {
  return [
    al_vec_ref(pk, 0n),
    al_vec_ref(pk, 1n),
    al_vec_ref(pk, 2n),
    ((al_vec_ref(pk, 1n) > al_vec_ref(pk, 3n)) ? al_vec_ref(pk, 1n) : al_vec_ref(pk, 3n)),
    ((al_vec_ref(pk, 2n) > al_vec_ref(pk, 4n)) ? al_vec_ref(pk, 2n) : al_vec_ref(pk, 4n))
  ];
}

/** Backward walk over a block's staying instructions from index `i`, measuring the live counts above each one. */
export function xaAirOptLicmPkBack(insts: unknown, i: bigint, hs: unknown, msub: unknown, valtbl: unknown, pk: unknown): unknown {
  if ((i < 0n)) {
    return pk;
  } else {
    const ins = al_vec_ref(insts, i);
    return xaAirOptLicmPkBack(insts, al_wrap((i - 1n)), hs, msub, valtbl, (
      al_truthy(xaAirOptLicmMovedP(ins, hs))
        ? pk
        : xaAirOptLicmPkMark(xaAirOptLicmPkAdd(xaAirOptLicmTermVars(xaAirInstArgs(ins), null), msub, valtbl, xaAirOptLicmPkKill(xaAirOptLicmDstList(xaAirInstDsts(ins), null), valtbl, pk)))
    ));
  }
}

/** Peak GP/FP live counts `(gp . fp)` over the non-cold body blocks, from each block's live-out set backwards. */
export function xaAirOptLicmPkBlks(bids: unknown, bm: unknown, blocks: unknown, sums: unknown, lin: unknown, hs: unknown, msub: unknown, valtbl: unknown, gpk: bigint, fpk: bigint): unknown {
  if ((bids === null)) {
    return cons(gpk, fpk);
  } else {
    const b = head(bids);
    const blk = al_vec_ref(blocks, b);
    if (al_truthy(xaAirOptLicmTagP(xaAirBlkAttrs(blk), "cold"))) {
      return xaAirOptLicmPkBlks(tail(bids), bm, blocks, sums, lin, hs, msub, valtbl, gpk, fpk);
    } else {
      const s = (sums.get(b) ?? null);
      const out = xaAirOptLicmLvOut(al_vec_ref(s, 2n), al_vec_ref(s, 3n), sums, lin, new Map());
      const term = xaAirBlkTerm(blk);
      const pk0 = xaAirOptLicmPkMark(xaAirOptLicmPkAdd(mapKeys(out), new Map(), valtbl, xaAirOptLicmPkAdd(((term === null) ? null : xaAirOptLicmTermVars(xaAirTermArgs(term), null)), msub, valtbl, [new Map(), 0n, 0n, 0n, 0n])));
      const insts = (bm.get(b) ?? null);
      const pk = xaAirOptLicmPkBack(insts, al_wrap((al_len(insts) - 1n)), hs, msub, valtbl, pk0);
      return xaAirOptLicmPkBlks(tail(bids), bm, blocks, sums, lin, hs, msub, valtbl, ((al_vec_ref(pk, 3n) > gpk) ? al_vec_ref(pk, 3n) : gpk), ((al_vec_ref(pk, 4n) > fpk) ? al_vec_ref(pk, 4n) : fpk));
    }
  }
}

/**
 * Peak register pressure `(gp . fp)` of a loop whose instructions named in `hs` move out: a backward liveness
 * fixpoint over the body (an invariant read anywhere in the loop is live around the whole cycle) and the largest
 * number of simultaneously live GP and FP values at any point of a non-cold block.
 */
export function xaAirOptLicmPressure(bids: unknown, bm: unknown, blocks: unknown, blkidx: unknown, body: unknown, hs: unknown, msub: unknown, valtbl: unknown): unknown {
  const amap = xaAirOptLicmAliasMap(bids, bm, blocks, hs, msub);
  const sums = xaAirOptLicmLvSums(bids, bm, blocks, blkidx, body, hs, amap, new Map());
  const lin = xaAirOptLicmLvFix(reverse(bids), sums, new Map(), 0n);
  return xaAirOptLicmPkBlks(bids, bm, blocks, sums, lin, hs, amap, valtbl, 0n, 0n);
}

/**
 * Indices (from the front) of the last `want` optional instructions of `rev` (the moved list reversed, `i` the index
 * of its head) whose register class is `cls` and whose value the loop still reads (`need`), latest first.
 */
export function xaAirOptLicmVictims(rev: unknown, i: bigint, cls: unknown, want: bigint, opt: unknown, need: unknown, valtbl: unknown, acc: unknown): unknown {
  if (((rev === null) || (want <= 0n))) {
    return acc;
  } else {
    const dn = nth(0n, head(xaAirInstDsts(head(rev))));
    const hit = (
      al_bool(opt.has(dn)) &&
      (al_bool(need.has(dn)) && al_eq(xaAirOptLicmRclass(xaAirOptLicmTypeOf(dn, valtbl)), cls))
    );
    return xaAirOptLicmVictims(tail(rev), al_wrap((i - 1n)), cls, (al_truthy(hit) ? al_wrap((want - 1n)) : want), opt, need, valtbl, (al_truthy(hit) ? mapPut(acc, i, true) : acc));
  }
}

/** True when an instruction reads a name of the set `dropped`. */
export function xaAirOptLicmReadsP(args: unknown, dropped: unknown): unknown {
  if ((args === null)) {
    return null;
  } else if ((al_truthy(xaAirOptLicmVarP(head(args))) && dropped.has(nth(1n, head(args))))) {
    return true;
  } else {
    return xaAirOptLicmReadsP(tail(args), dropped);
  }
}

/** True when a fact list carries a `(len-of vn)` naming a value in `dropped`. */
export function xaAirOptLicmFactsReadP(facts: unknown, dropped: unknown): unknown {
  if ((facts === null)) {
    return null;
  } else if ((pairp(head(facts)) &&
    al_equal(head(head(facts)), "len-of") &&
    pairp(tail(head(facts))) &&
    dropped.has(nth(1n, head(facts))))) {
    return true;
  } else {
    return xaAirOptLicmFactsReadP(tail(facts), dropped);
  }
}

/**
 * True when an instruction names a value in `dropped` as an operand or through a `len-of` fact: a moved
 * instruction must never name a value that stays in the loop, which would not dominate it.
 */
export function xaAirOptLicmUsesDroppedP(ins: unknown, dropped: unknown): unknown {
  return al_or(
    xaAirOptLicmReadsP(xaAirInstArgs(ins), dropped),
    () => xaAirOptLicmFactsReadP(xaAirInstFacts(ins), dropped)
  );
}

/**
 * The moved list without the instructions whose index is in `idx` and every later instruction that reads a dropped
 * value (an instruction can move only with all its moved operands).
 */
export function xaAirOptLicmDropIdx(us: unknown, i: bigint, idx: unknown, dropped: unknown, acc: unknown): unknown {
  if ((us === null)) {
    return reverse(acc);
  } else {
    const ins = head(us);
    const drop = (idx.has(i) ? true : xaAirOptLicmUsesDroppedP(ins, dropped));
    return xaAirOptLicmDropIdx(tail(us), al_wrap((i + 1n)), idx, (al_truthy(drop) ? mapPut(dropped, nth(0n, head(xaAirInstDsts(ins))), true) : dropped), (al_truthy(drop) ? acc : cons(ins, acc)));
  }
}

/**
 * Register-pressure budget over the merged hoist list `us`: the loop's peak GP and FP pressure with `us` and its
 * duplicates moved out (xa-air-opt-licm-pressure) is compared with the caps, and for each register over a cap the
 * latest optional move (`opt`: a new-kind length load or a constant moved on its own) of that class whose value the
 * loop reads stays in the loop instead (each one moved back frees a register around the whole cycle), together with
 * every later move reading it. The other moves always happen: an invariant chain moved out saves its work on every
 * iteration even when its result is spilled (one reload per use). Loops over the size bound
 * (xa-air-opt-licm-small-p) drop every optional move without measuring: their pressure is high and one saved load
 * is little next to their body. Returns the instructions to move, in order.
 */
export function xaAirOptLicmBudget(us: unknown, groups: unknown, subst: unknown, opt: unknown, bids: unknown, bm: unknown, cx: unknown): unknown {
  if (((us === null) || (al_len(opt) === 0n))) {
    return us;
  } else if ((!(al_truthy(xaAirOptLicmSmallHotP(bids, bm, al_vec_ref(cx, 4n), 0n, 0n))))) {
    return xaAirOptLicmDropOpt(us, opt, new Map(), null);
  } else {
    return xaAirOptLicmBudgetMeasure(us, groups, subst, opt, bids, bm, cx);
  }
}

/** True for a loop of at most 32 blocks and 320 instructions, the size the pressure liveness is computed for. */
export function xaAirOptLicmSmallP(bids: unknown, bm: unknown, nb: bigint, ni: bigint): unknown {
  if (((nb > 32n) || (ni > 320n))) {
    return null;
  } else if ((bids === null)) {
    return true;
  } else {
    return xaAirOptLicmSmallP(tail(bids), bm, al_wrap((nb + 1n)), al_wrap((ni + al_len((bm.get(head(bids)) ?? null)))));
  }
}

/** The moved list without optional instructions (retaining immutable `(kind string)` length loads) and their dependents. */
export function xaAirOptLicmDropOpt(us: unknown, opt: unknown, dropped: unknown, acc: unknown): unknown {
  if ((us === null)) {
    return reverse(acc);
  } else {
    const ins = head(us);
    const dn = nth(0n, head(xaAirInstDsts(ins)));
    const slenP = (
      al_equal(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.load")
        ? (() => {
          const as = xaAirInstArgs(ins);
          return (
            al_bool((xaListLen(as) === 3n)) &&
            (al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i")) && al_equal(xaAirVOpArg1(nth(2n, as)), 6n))
          );
        })()
        : null
    );
    const drop = ((opt.has(dn) && (!al_truthy(slenP))) ? true : xaAirOptLicmUsesDroppedP(ins, dropped));
    return xaAirOptLicmDropOpt(tail(us), opt, (al_truthy(drop) ? mapPut(dropped, dn, true) : dropped), (al_truthy(drop) ? acc : cons(ins, acc)));
  }
}

/** Measuring half of xa-air-opt-licm-budget for a small loop. */
export function xaAirOptLicmBudgetMeasure(us: unknown, groups: unknown, subst: unknown, opt: unknown, bids: unknown, bm: unknown, cx: unknown): unknown {
  const us0 = (
    (al_truthy(al_vec_ref(cx, 5n)) && (xaAirOptLicmCntOptDconst(us, opt, new Map()) > 2n))
      ? xaAirOptLicmDropOptDconst(us, opt, new Map(), null)
      : us
  );
  const valtbl = al_vec_ref(cx, 3n);
  const msub = xaAirOptLicmMergeSubst(subst, al_vec_ref(cx, 8n));
  const hs = xaAirOptLicmNameSet(xaAirOptLicmDstNames(us0, groups, null), new Map());
  const pk = xaAirOptLicmPressure(bids, bm, al_vec_ref(cx, 4n), al_vec_ref(cx, 9n), al_vec_ref(cx, 0n), hs, msub, valtbl);
  const gpx = al_wrap((head(pk) - xaAirOptLicmGpCap()));
  const fpx = al_wrap((tail(pk) - xaAirOptLicmFpCap()));
  if (((gpx <= 0n) && (fpx <= 0n))) {
    return us0;
  } else {
    const need = xaAirOptLicmLoopReads(bids, bm, hs, msub, al_vec_ref(cx, 4n), new Map());
    const rev = reverse(us0);
    const top = al_wrap((xaListLen(us0) - 1n));
    const vi = xaAirOptLicmVictims(rev, top, sym("fp"), fpx, opt, need, valtbl, xaAirOptLicmVictims(rev, top, sym("gp"), gpx, opt, need, valtbl, new Map()));
    if ((al_len(vi) === 0n)) {
      return us0;
    } else {
      return xaAirOptLicmDropIdx(us0, 0n, vi, new Map(), null);
    }
  }
}

/** Names read (resolved through `msub`) by the staying instructions and terminators of the non-cold body blocks. */
export function xaAirOptLicmLoopReads(bids: unknown, bm: unknown, hs: unknown, msub: unknown, blocks: unknown, acc: unknown): unknown {
  if ((bids === null)) {
    return acc;
  } else {
    const blk = al_vec_ref(blocks, head(bids));
    const insts = (bm.get(head(bids)) ?? null);
    const term = xaAirBlkTerm(blk);
    return xaAirOptLicmLoopReads(tail(bids), bm, hs, msub, blocks, (
      al_truthy(xaAirOptLicmTagP(xaAirBlkAttrs(blk), "cold"))
        ? acc
        : xaAirOptLicmLvAddUses(((term === null) ? null : xaAirOptLicmTermVars(xaAirTermArgs(term), null)), msub, xaAirOptLicmReadsInsts(insts, 0n, al_len(insts), hs, msub, acc), new Map())
    ));
  }
}

/** Adds the names read by a block's staying instructions to `acc`. */
export function xaAirOptLicmReadsInsts(insts: unknown, i: bigint, n: bigint, hs: unknown, msub: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const ins = al_vec_ref(insts, i);
    return xaAirOptLicmReadsInsts(insts, al_wrap((i + 1n)), n, hs, msub, (
      al_truthy(xaAirOptLicmMovedP(ins, hs))
        ? acc
        : xaAirOptLicmLvAddUses(xaAirOptLicmTermVars(xaAirInstArgs(ins), null), msub, acc, new Map())
    ));
  }
}

/** The merge map of this loop's duplicates (`subst`) layered over the function-wide one. */
export function xaAirOptLicmMergeSubst(subst: unknown, merged: unknown): unknown {
  if ((al_len(subst) === 0n)) {
    return merged;
  } else {
    return xaAirOptLicmMergeSubstLoop(mapKeys(subst), subst, merged);
  }
}

/** Tail-recursive key loop backing xa-air-opt-licm-merge-subst. */
export function xaAirOptLicmMergeSubstLoop(ks: unknown, subst: unknown, m: unknown): unknown {
  if ((ks === null)) {
    return m;
  } else {
    return xaAirOptLicmMergeSubstLoop(tail(ks), subst, mapPut(m, head(ks), (subst.get(head(ks)) ?? null)));
  }
}

/** True when an operand is `(var name)`. */
export function xaAirOptLicmSinkVarIsP(op: unknown, name: unknown): unknown {
  return (al_eq(xaAirVOpTag(op), sym("var")) && al_equal(xaAirVOpArg1(op), name));
}

/** True when an operand is the integer immediate `(i k)`. */
export function xaAirOptLicmSinkImmIsP(op: unknown, k: unknown): unknown {
  return (al_eq(xaAirVOpTag(op), sym("imm-i")) && al_equal(xaAirVOpArg1(op), k));
}

/** Single destination `(name type ...)` of an instruction, or nil. */
export function xaAirOptLicmSinkDst(ins: unknown): unknown {
  const ds = xaAirInstDsts(ins);
  if ((pairp(ds) && (tail(ds) === null))) {
    return head(ds);
  } else {
    return null;
  }
}

/** Box triple starting at insts[j] (see the section header): returns `(R . P)`, the box and its raw pointer, or nil. */
export function xaAirOptLicmSinkBoxAt(insts: readonly unknown[], j: bigint, n: bigint): unknown {
  const a = ((al_wrap((j + 3n)) > n) ? null : al_vec_ref(insts, j));
  const ad = ((a === null) ? null : xaAirOptLicmSinkDst(a));
  const aa = ((ad === null) ? null : xaAirInstArgs(a));
  if ((!((!(ad === null)) &&
    al_equal(xaAirOptLicmOpstr(xaAirInstOp(a)), "l.alloc") &&
    al_equal(al_str(xaAirVDstType(ad)), "ptr") &&
    (xaAirInstFacts(a) === null) &&
    (xaListLen(aa) === 2n) &&
    al_truthy(xaAirOptLicmSinkImmIsP(head(aa), 16n)) &&
    al_truthy(xaAirOptLicmSinkImmIsP(nth(1n, aa), 4312n))))) {
    return null;
  } else {
    const p = xaAirVDstName(ad);
    const s = al_vec_ref(insts, al_wrap((j + 1n)));
    const sa = xaAirInstArgs(s);
    const tg = al_vec_ref(insts, al_wrap((j + 2n)));
    const td = xaAirOptLicmSinkDst(tg);
    const ta = xaAirInstArgs(tg);
    if ((al_equal(xaAirOptLicmOpstr(xaAirInstOp(s)), "l.store") &&
      (xaAirInstDsts(s) === null) &&
      (xaListLen(sa) === 4n) &&
      al_eq(xaAirVOpTag(head(sa)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(head(sa))), "f64") &&
      al_truthy(xaAirOptLicmSinkVarIsP(nth(1n, sa), p)) &&
      al_truthy(xaAirOptLicmSinkImmIsP(nth(2n, sa), 8n)) &&
      (!(td === null)) &&
      al_equal(xaAirOptLicmOpstr(xaAirInstOp(tg)), "l.tag") &&
      al_equal(al_str(xaAirVDstType(td)), "val") &&
      (xaListLen(ta) === 2n) &&
      al_truthy(xaAirOptLicmSinkVarIsP(head(ta), p)) &&
      al_truthy(xaAirOptLicmSinkImmIsP(nth(1n, ta), 5n)))) {
      return cons(xaAirVDstName(td), p);
    } else {
      return null;
    }
  }
}

/** True for an op that opens, closes or dispatches a region the sinking pass must not cross (`h.case`, catch, arena). */
export function xaAirOptLicmSinkBadOpP(opstr: unknown): unknown {
  return al_or(
    stringEqAt(opstr, 0n, "h.case"),
    () => al_or(stringEqAt(opstr, 0n, "h.catch"), () => stringEqAt(opstr, 0n, "h.arena"))
  );
}

/** Adds every `ptr`-typed destination of dsts to pm (name -> defining block b). */
export function xaAirOptLicmSinkPdefs(dsts: unknown, b: bigint, pm: unknown): unknown {
  if ((!pairp(dsts))) {
    return pm;
  } else if (al_equal(al_str(xaAirVDstType(head(dsts))), "ptr")) {
    return xaAirOptLicmSinkPdefs(tail(dsts), b, mapPut(pm, xaAirVDstName(head(dsts)), b));
  } else {
    return xaAirOptLicmSinkPdefs(tail(dsts), b, pm);
  }
}

/**
 * Scan of insts[i..n) of block b; st = `(cands bad pm)`: prepends `(R P b j)` for each box triple to cands, records
 * `ptr` definitions in pm, and sets bad on a region op or a `young` fact.
 */
export function xaAirOptLicmSinkScanInsts(insts: readonly unknown[], i: bigint, n: bigint, b: bigint, st: unknown): unknown {
  if (((i >= n) || al_truthy(nth(1n, st)))) {
    return st;
  } else {
    const ins = al_vec_ref(insts, i);
    const opstr = xaAirOptLicmOpstr(xaAirInstOp(ins));
    const bx = (al_truthy(xaAirOptLicmSinkAllocOpP(opstr)) ? xaAirOptLicmSinkBoxAt(insts, i, n) : null);
    return xaAirOptLicmSinkScanInsts(insts, al_wrap((i + 1n)), n, b, [
      ((bx === null) ? nth(0n, st) : cons([head(bx), tail(bx), b, i], nth(0n, st))),
      al_or(
        (
          (al_len(opstr) > 2n)
            ? ((al_at(opstr, 0n) === 104n) ? xaAirOptLicmSinkBadOpP(opstr) : null)
            : null
        ),
        () => xaAirOptLicmTagP(xaAirInstFacts(ins), "young")
      ),
      xaAirOptLicmSinkPdefs(xaAirInstDsts(ins), b, nth(2n, st))
    ]);
  }
}

/** True for the `l.alloc` opcode, tested by length and third character before the string comparison. */
export function xaAirOptLicmSinkAllocOpP(opstr: unknown): unknown {
  return (
    al_bool((al_len(opstr) === 7n)) &&
    (al_bool((al_at(opstr, 2n) === 97n)) && al_equal(opstr, "l.alloc"))
  );
}

/** True when insts[i..n) hold a box triple (see xa-air-opt-licm-sink-box-at). */
export function xaAirOptLicmSinkHasBoxInstsP(insts: readonly unknown[], i: bigint, n: bigint): unknown {
  if ((i >= n)) {
    return null;
  } else if ((al_truthy(xaAirOptLicmSinkAllocOpP(xaAirOptLicmOpstr(xaAirInstOp(al_vec_ref(insts, i))))) &&
    (!(xaAirOptLicmSinkBoxAt(insts, i, n) === null)))) {
    return true;
  } else {
    return xaAirOptLicmSinkHasBoxInstsP(insts, al_wrap((i + 1n)), n);
  }
}

/** True when some block of blocks[b..nb) holds a box triple: the cheap gate before the full scan. */
export function xaAirOptLicmSinkHasBoxP(blocks: readonly unknown[], b: bigint, nb: bigint): unknown {
  if ((b >= nb)) {
    return null;
  } else if (al_truthy((() => {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    return xaAirOptLicmSinkHasBoxInstsP(insts, 0n, al_len(insts));
  })())) {
    return true;
  } else {
    return xaAirOptLicmSinkHasBoxP(blocks, al_wrap((b + 1n)), nb);
  }
}

/** True when a parameter list carries a `young` fact. */
export function xaAirOptLicmSinkYoungParamsP(ps: unknown): unknown {
  if ((ps === null)) {
    return null;
  } else if (al_truthy(xaAirOptLicmTagP(xaAirVParamFacts(head(ps)), "young"))) {
    return true;
  } else {
    return xaAirOptLicmSinkYoungParamsP(tail(ps));
  }
}

/**
 * Function-wide scan of blocks[b..nb) (see xa-air-opt-licm-sink-scan-insts); block parameters add `ptr`
 * definitions and `young` facts.
 */
export function xaAirOptLicmSinkScan(blocks: readonly unknown[], b: bigint, nb: bigint, st: unknown): unknown {
  if (((b >= nb) || al_truthy(nth(1n, st)))) {
    return st;
  } else {
    const blk = al_vec_ref(blocks, b);
    const ps = xaAirBlkParams(blk);
    const insts = xaAirBlkInsts(blk);
    const st1 = [nth(0n, st), xaAirOptLicmSinkYoungParamsP(ps), xaAirOptLicmSinkPdefs(ps, b, nth(2n, st))];
    return xaAirOptLicmSinkScan(blocks, al_wrap((b + 1n)), nb, xaAirOptLicmSinkScanInsts(insts, 0n, al_len(insts), b, st1));
  }
}

/** Operands naming the referents of the `len-of` facts of a fact list, prepended to acc. */
export function xaAirOptLicmSinkFactOps(facts: unknown, acc: unknown): unknown {
  if ((!pairp(facts))) {
    return acc;
  } else if ((pairp(head(facts)) &&
    al_equal(al_str(head(head(facts))), "len-of") &&
    pairp(tail(head(facts))))) {
    return xaAirOptLicmSinkFactOps(tail(facts), cons([sym("var"), nth(1n, head(facts))], acc));
  } else {
    return xaAirOptLicmSinkFactOps(tail(facts), acc);
  }
}

/**
 * Records the reads in block b of the names of `want` among operands ops (nested `blk-ref` and `sw-arm` arguments
 * included) into um (name -> list of reading blocks), and flags a `ptr` of pm read outside its defining block.
 * Returns `(um . bad)`.
 */
export function xaAirOptLicmSinkOps(ops: unknown, b: bigint, want: unknown, pm: unknown, um: unknown, bad: unknown): unknown {
  if ((ops === null)) {
    return cons(um, bad);
  } else {
    const op = head(ops);
    if ((!pairp(op))) {
      return xaAirOptLicmSinkOps(tail(ops), b, want, pm, um, bad);
    } else if (al_eq(head(op), sym("var"))) {
      const v = nth(1n, op);
      return xaAirOptLicmSinkOps(tail(ops), b, want, pm, (want.has(v) ? mapPut(um, v, cons(b, (um.get(v) ?? null))) : um), (al_truthy(bad) ? bad : (al_bool(pm.has(v)) && al_bool((!(al_equal((pm.get(v) ?? null), b)))))));
    } else if (al_eq(head(op), sym("blk-ref"))) {
      return xaAirOptLicmSinkOps(xaRevPrepend(nth(2n, op), tail(ops)), b, want, pm, um, bad);
    } else if (al_eq(head(op), sym("sw-arm"))) {
      return xaAirOptLicmSinkOps(cons(nth(2n, op), tail(ops)), b, want, pm, um, bad);
    } else {
      return xaAirOptLicmSinkOps(tail(ops), b, want, pm, um, bad);
    }
  }
}

/** xa-air-opt-licm-sink-ops over the operands and `len-of` facts of insts[i..n) of block b; st = `(um . bad)`. */
export function xaAirOptLicmSinkUseInsts(insts: readonly unknown[], i: bigint, n: bigint, b: bigint, want: unknown, pm: unknown, st: unknown): unknown {
  if (((i >= n) || al_truthy(tail(st)))) {
    return st;
  } else {
    const ins = al_vec_ref(insts, i);
    return xaAirOptLicmSinkUseInsts(insts, al_wrap((i + 1n)), n, b, want, pm, xaAirOptLicmSinkOps(xaAirOptLicmSinkFactOps(xaAirInstFacts(ins), xaAirInstArgs(ins)), b, want, pm, head(st), null));
  }
}

/** Reads of the `want` names over every block's parameter facts, instructions and terminator; st = `(um . bad)`. */
export function xaAirOptLicmSinkUses(blocks: readonly unknown[], b: bigint, nb: bigint, want: unknown, pm: unknown, st: unknown): unknown {
  if (((b >= nb) || al_truthy(tail(st)))) {
    return st;
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const term = xaAirBlkTerm(blk);
    const st1 = xaAirOptLicmSinkUseInsts(insts, 0n, al_len(insts), b, want, pm, xaAirOptLicmSinkOps(xaAirOptLicmSinkPfactOps(xaAirBlkParams(blk), null), b, want, pm, head(st), null));
    const st2 = (
      (al_truthy(tail(st1)) || (term === null))
        ? st1
        : xaAirOptLicmSinkOps(xaAirTermArgs(term), b, want, pm, head(st1), null)
    );
    return xaAirOptLicmSinkUses(blocks, al_wrap((b + 1n)), nb, want, pm, st2);
  }
}

/** Operands naming the `len-of` referents of a parameter list's facts, prepended to acc. */
export function xaAirOptLicmSinkPfactOps(ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else {
    return xaAirOptLicmSinkPfactOps(tail(ps), xaAirOptLicmSinkFactOps(xaAirVParamFacts(head(ps)), acc));
  }
}

/** Nearest common dominator of block d and the blocks of us (all reachable), or -1. */
export function xaAirOptLicmSinkNca(d: bigint, us: unknown, idom: unknown, rn: unknown, fuel: bigint): bigint {
  if (((us === null) || (d < 0n))) {
    return d;
  } else if ((xaAirOptRnGet(rn, head(us)) === null)) {
    return -1n;
  } else {
    return xaAirOptLicmSinkNca(xaAirOptJtIsect(d, head(us), idom, rn, fuel), tail(us), idom, rn, fuel);
  }
}

/**
 * True when a worklist walk over successors from wl reaches block d without entering block b: some cycle through d
 * avoids b.
 */
export function xaAirOptLicmSinkCycP(wl: unknown, d: bigint, b: bigint, seen: unknown, blocks: readonly unknown[], blkidx: unknown): unknown {
  if ((wl === null)) {
    return null;
  } else if ((head(wl) === d)) {
    return true;
  } else if (((head(wl) === b) || seen.has(head(wl)))) {
    return xaAirOptLicmSinkCycP(tail(wl), d, b, seen, blocks, blkidx);
  } else {
    return xaAirOptLicmSinkCycP(xaRevPrepend(xaAirOptBlkSuccsOpt(al_vec_ref(blocks, head(wl)), blkidx, null), tail(wl)), d, b, mapPut(seen, head(wl), true), blocks, blkidx);
  }
}

/**
 * Sink target of box candidate c = `(R P b j)` under the use map um: the nearest common dominator D of R's reading
 * blocks when P has exactly its store and tag reads, D lies strictly below b, D can take the box at its top (no raw
 * pointer bits live there: D is not in the set unsafe, see xa-air-pwf-gc-unsafe), some hot path from b avoids
 * D, and every cycle through D passes through b; else -1.
 */
export function xaAirOptLicmSinkTarget(c: unknown, um: unknown, idom: unknown, rn: unknown, blocks: readonly unknown[], blkidx: unknown, fuel: bigint, unsafe: unknown): bigint {
  const us = (um.get(nth(0n, c)) ?? null);
  const b = nth(2n, c);
  const d = (
    ((us === null) ||
      (!(al_truthy(xaAirOptLicmSinkPtrOkP(c, um)))) ||
      (xaAirOptRnGet(rn, head(us)) === null))
      ? -1n
      : xaAirOptLicmSinkNca(head(us), tail(us), idom, rn, fuel)
  );
  if (((d < 0n) || (d === b) || (xaAirOptRnGet(rn, b) === null) || unsafe.has(d))) {
    return -1n;
  } else if ((!(al_truthy(xaAirOptJtDomP(b, d, idom, fuel))))) {
    return -1n;
  } else if ((!(al_truthy(xaAirOptLicmSinkEntryOkP(al_vec_ref(blocks, d), nth(0n, c)))))) {
    return -1n;
  } else if ((!(al_truthy(xaAirOptLicmSinkAvoidP(xaAirOptBlkSuccsOpt(al_vec_ref(blocks, b), blkidx, null), d, b, new Map(), blocks, blkidx))))) {
    return -1n;
  } else if (al_truthy(xaAirOptLicmSinkCycP(xaAirOptBlkSuccsOpt(al_vec_ref(blocks, d), blkidx, null), d, b, new Map(), blocks, blkidx))) {
    return -1n;
  } else {
    return d;
  }
}

/** True when the raw pointer of candidate c has exactly its two reads (the store and the tag), both in c's block. */
export function xaAirOptLicmSinkPtrOkP(c: unknown, um: unknown): unknown {
  const pu = (um.get(nth(1n, c)) ?? null);
  return (
    al_bool((xaListLen(pu) === 2n)) &&
    (al_bool((head(pu) === nth(2n, c))) && al_bool((nth(1n, pu) === nth(2n, c))))
  );
}

/**
 * True when block blk can receive box r at its top: no parameter fact and no instruction of its pinned `h.refine`
 * prefix reads r (the triple goes after that prefix).
 */
export function xaAirOptLicmSinkEntryOkP(blk: unknown, r: unknown): unknown {
  const insts = xaAirBlkInsts(blk);
  const k = xaAirOptLicmSinkPfx(insts, 0n, al_len(insts));
  const w = mapPut(new Map(), r, true);
  return (
    al_bool((((head(xaAirOptLicmSinkOps(xaAirOptLicmSinkPfactOps(xaAirBlkParams(blk), null), 0n, w, new Map(), new Map(), null))).get(r) ?? null) === null)) &&
    al_bool((((head(xaAirOptLicmSinkUseInsts(insts, 0n, k, 0n, w, new Map(), cons(new Map(), null)))).get(r) ?? null) === null))
  );
}

/**
 * True when some hot path from the successors wl of block b avoids block d and either returns to b or leaves the
 * function through a `ret` or tail call: only then does moving b's box into d save allocations. `cold` blocks and
 * paths ending in a trap do not count, since they rarely run; when every hot path from b passes through d, the box
 * is still made on (nearly) every run of b, and moving it would only reorder the code.
 */
export function xaAirOptLicmSinkAvoidP(wl: unknown, d: bigint, b: bigint, seen: unknown, blocks: readonly unknown[], blkidx: unknown): unknown {
  if ((wl === null)) {
    return null;
  } else if ((head(wl) === b)) {
    return true;
  } else if (((head(wl) === d) || seen.has(head(wl)))) {
    return xaAirOptLicmSinkAvoidP(tail(wl), d, b, seen, blocks, blkidx);
  } else {
    const blk = al_vec_ref(blocks, head(wl));
    const ss = (
      al_truthy(xaAirOptLicmTagP(xaAirBlkAttrs(blk), "cold"))
        ? null
        : xaAirOptBlkSuccsOpt(blk, blkidx, null)
    );
    if (((ss === null) &&
      (!(al_truthy(xaAirOptLicmTagP(xaAirBlkAttrs(blk), "cold")))) &&
      al_truthy(xaAirOptLicmSinkRetP(blk)))) {
      return true;
    } else {
      return xaAirOptLicmSinkAvoidP(xaRevPrepend(ss, tail(wl)), d, b, mapPut(seen, head(wl), true), blocks, blkidx);
    }
  }
}

/** True when a block leaves the function normally (`ret` or a tail call), not through a trap. */
export function xaAirOptLicmSinkRetP(blk: unknown): unknown {
  const term = xaAirBlkTerm(blk);
  const top = ((term === null) ? "" : al_str(xaAirTermOp(term)));
  return (al_equal(top, "ret") ? true : stringEqAt(top, 0n, "tailcall"));
}

/** rm (block -> index -> count of instructions removed from that index) with n instructions removed at block b, index i. */
export function xaAirOptLicmSinkRmAdd(rm: unknown, b: bigint, i: bigint, n: bigint): unknown {
  return mapPut(rm, b, mapPut((() => {
    const bm = (rm.get(b) ?? null);
    if ((bm === null)) {
      return new Map();
    } else {
      return bm;
    }
  })(), i, n));
}

/**
 * Targets of the candidates, in order: `(c . d)` with d the block c's box moves to, -2 when the box is deleted (each
 * of its reads is a forwarded unboxing read, set fw, or it has none) and -1 when it stays.
 */
export function xaAirOptLicmSinkTargets(cands: unknown, um: unknown, fw: unknown, idom: unknown, rn: unknown, blocks: readonly unknown[], blkidx: unknown, fuel: bigint, unsafe: unknown, acc: unknown): unknown {
  if ((cands === null)) {
    return reverse(acc);
  } else {
    const c = head(cands);
    const r = nth(0n, c);
    const d = (((fw.has(r) || ((um.get(r) ?? null) === null)) && al_truthy(xaAirOptLicmSinkPtrOkP(c, um))) ? -2n : (fw.has(r) ? -1n : xaAirOptLicmSinkTarget(c, um, idom, rn, blocks, blkidx, fuel, unsafe)));
    return xaAirOptLicmSinkTargets(tail(cands), um, fw, idom, rn, blocks, blkidx, fuel, unsafe, cons(cons(c, d), acc));
  }
}

/**
 * Allocation index -> batch leader index of the coalesced allocation runs of insts (xa-air-opt-l-scan-coalesce): the
 * allocations of one batch share one heap-limit check. An allocation outside every batch has no entry.
 */
export function xaAirOptLicmSinkLeaders(insts: readonly unknown[]): unknown {
  const n = al_len(insts);
  return xaAirOptLicmSinkLeadersLoop(0n, n, xaAirOptLScanCoalesce(insts, 0n, n, -1n, null, 0n, null), -1n, new Map());
}

/** Tail-recursive walk backing xa-air-opt-licm-sink-leaders over the batch map bm (leader -> size, follower -> member). */
export function xaAirOptLicmSinkLeadersLoop(i: bigint, n: bigint, bm: unknown, ld: bigint, acc: unknown): unknown {
  const v = (((bm === null) || (i >= n)) ? null : (bm.get(i) ?? null));
  if ((i >= n)) {
    return acc;
  } else if ((v === null)) {
    return xaAirOptLicmSinkLeadersLoop(al_wrap((i + 1n)), n, bm, ld, acc);
  } else if (al_eq(v, sym("member"))) {
    return xaAirOptLicmSinkLeadersLoop(al_wrap((i + 1n)), n, bm, ld, mapPut(acc, i, ld));
  } else {
    return xaAirOptLicmSinkLeadersLoop(al_wrap((i + 1n)), n, bm, i, mapPut(acc, i, i));
  }
}

/**
 * Per-block maps of the targets tg: `(tm . lms)`, tm block -> allocation index -> target and lms block -> batch
 * leaders (xa-air-opt-licm-sink-leaders).
 */
export function xaAirOptLicmSinkTmaps(tg: unknown, blocks: readonly unknown[], tm: unknown, lms: unknown): unknown {
  if ((tg === null)) {
    return cons(tm, lms);
  } else {
    const c = head(head(tg));
    const b = nth(2n, c);
    const bm = (tm.get(b) ?? null);
    return xaAirOptLicmSinkTmaps(tail(tg), blocks, mapPut(tm, b, mapPut(((bm === null) ? new Map() : bm), nth(3n, c), tail(head(tg)))), (
      lms.has(b)
        ? lms
        : mapPut(lms, b, xaAirOptLicmSinkLeaders(xaAirBlkInsts(al_vec_ref(blocks, b))))
    ));
  }
}

/** Allocation indices among ks whose batch leader in lm is ld, prepended to acc. */
export function xaAirOptLicmSinkBatchOf(ks: unknown, lm: unknown, ld: bigint, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else if (((lm.get(head(ks)) ?? null) === ld)) {
    return xaAirOptLicmSinkBatchOf(tail(ks), lm, ld, cons(head(ks), acc));
  } else {
    return xaAirOptLicmSinkBatchOf(tail(ks), lm, ld, acc);
  }
}

/** True when every allocation index of ks is a candidate box that is deleted or also moves to d (index -> target map bt). */
export function xaAirOptLicmSinkBatchWithP(ks: unknown, d: bigint, bt: unknown): unknown {
  if ((ks === null)) {
    return true;
  } else if (al_truthy((() => {
    const x = (bt.get(head(ks)) ?? null);
    return (al_bool((!(x === null))) && (al_bool((x === d)) || al_bool((x === -2n))));
  })())) {
    return xaAirOptLicmSinkBatchWithP(tail(ks), d, bt);
  } else {
    return null;
  }
}

/**
 * True when block d surely runs less often than block b: d is `cold`, ends in a trap, or lies off every cycle while b
 * is on one (a loop exit; every cycle through d would pass through b).
 */
export function xaAirOptLicmSinkColderP(b: bigint, d: bigint, blocks: readonly unknown[], blkidx: unknown): unknown {
  const blk = al_vec_ref(blocks, d);
  return al_or(
    xaAirOptLicmTagP(xaAirBlkAttrs(blk), "cold"),
    () => (
      ((xaAirOptBlkSuccsOpt(blk, blkidx, null) === null) && (!al_truthy(xaAirOptLicmSinkRetP(blk))))
        ? true
        : (
          al_truthy(xaAirOptLicmSinkCycP(xaAirOptBlkSuccsOpt(al_vec_ref(blocks, b), blkidx, null), b, -1n, new Map(), blocks, blkidx))
            ? al_bool((!(al_truthy(xaAirOptLicmSinkCycP(xaAirOptBlkSuccsOpt(blk, blkidx, null), d, -1n, new Map(), blocks, blkidx)))))
            : null
        )
    )
  );
}

/**
 * Batch rule for moving candidate c's box to d: kept when the box is not coalesced with another allocation of its
 * block (leaders lm), when d surely runs less often (xa-air-opt-licm-sink-colder-p), or when its whole batch is deleted
 * or moves to d (block target map bt). Otherwise the move would split the batch: the block keeps its heap-limit check
 * and d pays a second one on each run that still takes it.
 */
export function xaAirOptLicmSinkBatchOkP(c: unknown, d: bigint, lm: unknown, bt: unknown, blocks: readonly unknown[], blkidx: unknown): unknown {
  const ld = (lm.get(nth(3n, c)) ?? null);
  const ks = ((ld === null) ? null : xaAirOptLicmSinkBatchOf(mapKeys(lm), lm, ld, null));
  return (
    (tail(ks) === null)
      ? true
      : al_or(
        xaAirOptLicmSinkColderP(nth(2n, c), d, blocks, blkidx),
        () => xaAirOptLicmSinkBatchWithP(ks, d, bt)
      )
  );
}

/**
 * Plan of the moves and deletions over the targets tg: `(rm . ins)`, rm removing each moved or deleted triple (see
 * xa-air-opt-licm-sink-rm-add) and ins mapping each target block to its reversed list of arriving triples (allocation
 * marks stripped), in candidate order; tms = `(tm . lms)` from xa-air-opt-licm-sink-tmaps.
 */
export function xaAirOptLicmSinkPlan(tg: unknown, tms: unknown, blocks: readonly unknown[], blkidx: unknown, rm: unknown, ins: unknown): unknown {
  if ((tg === null)) {
    return cons(rm, ins);
  } else {
    const c = head(head(tg));
    const d = tail(head(tg));
    const b = nth(2n, c);
    const j = nth(3n, c);
    if ((d === -2n)) {
      return xaAirOptLicmSinkPlan(tail(tg), tms, blocks, blkidx, xaAirOptLicmSinkRmAdd(rm, b, j, 3n), ins);
    } else if (((d < 0n) ||
      (!(al_truthy(xaAirOptLicmSinkBatchOkP(c, d, (tail(tms).get(b) ?? null), (head(tms).get(b) ?? null), blocks, blkidx)))))) {
      return xaAirOptLicmSinkPlan(tail(tg), tms, blocks, blkidx, rm, ins);
    } else {
      const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
      const tri = [
        xaAirOptLClearBatchInst(al_vec_ref(insts, j)),
        al_vec_ref(insts, al_wrap((j + 1n))),
        al_vec_ref(insts, al_wrap((j + 2n)))
      ];
      return xaAirOptLicmSinkPlan(tail(tg), tms, blocks, blkidx, xaAirOptLicmSinkRmAdd(rm, b, j, 3n), mapPut(ins, d, cons(tri, (ins.get(d) ?? null))));
    }
  }
}

/** Number of leading pinned instructions (such as `h.refine`) of insts[i..n). */
export function xaAirOptLicmSinkPfx(insts: readonly unknown[], i: bigint, n: bigint): bigint {
  if (((i < n) && al_truthy(xaAirR1PinnedInstP(al_vec_ref(insts, i))))) {
    return xaAirOptLicmSinkPfx(insts, al_wrap((i + 1n)), n);
  } else {
    return i;
  }
}

/**
 * insts[i..n), reversed onto acc, without the instructions bm (index -> count) removes and with the triples tris (in
 * order) placed at index k (after the refinement prefix). Allocation marks are stripped for recoalescing.
 */
export function xaAirOptLicmSinkRwInsts(insts: readonly unknown[], i: bigint, n: bigint, bm: unknown, k: bigint, tris: unknown, acc: unknown): unknown {
  const cnt = (((bm === null) || (i >= n)) ? null : (bm.get(i) ?? null));
  if ((i === k)) {
    return xaAirOptLicmSinkRwInsts(insts, i, n, bm, -1n, null, xaAirOptLicmSinkPushTris(tris, acc));
  } else if ((i >= n)) {
    return acc;
  } else if ((!(cnt === null))) {
    return xaAirOptLicmSinkRwInsts(insts, al_wrap((i + cnt)), n, bm, k, tris, acc);
  } else {
    return xaAirOptLicmSinkRwInsts(insts, al_wrap((i + 1n)), n, bm, k, tris, cons(xaAirOptLClearBatchInst(al_vec_ref(insts, i)), acc));
  }
}

/** Prepends the instructions of the triples tris, in order, to the reversed list acc. */
export function xaAirOptLicmSinkPushTris(tris: unknown, acc: unknown): unknown {
  if ((tris === null)) {
    return acc;
  } else {
    const t3 = head(tris);
    return xaAirOptLicmSinkPushTris(tail(tris), cons(nth(2n, t3), cons(nth(1n, t3), cons(nth(0n, t3), acc))));
  }
}

/**
 * Rewritten block: the instructions bm removes dropped, arriving triples placed after its refinement prefix, and its
 * allocation batches recomputed.
 */
export function xaAirOptLicmSinkRwBlk(blk: unknown, bm: unknown, tris: unknown): unknown {
  const insts = xaAirBlkInsts(blk);
  const n = al_len(insts);
  const k = ((tris === null) ? -1n : xaAirOptLicmSinkPfx(insts, 0n, n));
  const ni = xaAirListToVec(reverse(xaAirOptLicmSinkRwInsts(insts, 0n, n, bm, k, tris, null)));
  return head(xaAirOptLCoalesceBlk(
    xaAirMkBlk(
      xaAirBlkId(blk),
      xaAirBlkName(blk),
      xaAirBlkParams(blk),
      ni,
      xaAirBlkTerm(blk),
      xaAirBlkAttrs(blk)
    )
  ));
}

/** Applies `(rm . ins)` to blocks[b..nb): only the blocks losing or gaining instructions change. */
export function xaAirOptLicmSinkApply(blocks: readonly unknown[], b: bigint, nb: bigint, rm: unknown, ins: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blocks, b);
    const bm = (rm.get(b) ?? null);
    const tris = reverse((ins.get(b) ?? null));
    return xaAirOptLicmSinkApply(blocks, al_wrap((b + 1n)), nb, rm, ins, cons((((!(bm === null)) || (!(tris === null))) ? xaAirOptLicmSinkRwBlk(blk, bm, tris) : blk), acc));
  }
}

/** Name set of the boxes and raw pointers of the candidates. */
export function xaAirOptLicmSinkWant(cands: unknown, acc: unknown): unknown {
  if ((cands === null)) {
    return acc;
  } else {
    return xaAirOptLicmSinkWant(tail(cands), mapPut(mapPut(acc, nth(0n, head(cands)), true), nth(1n, head(cands)), true));
  }
}

/** Box -> raw payload operand map of the candidates whose stored value is an SSA variable. */
export function xaAirOptLicmSinkXmap(cands: unknown, blocks: readonly unknown[], acc: unknown): unknown {
  if ((cands === null)) {
    return acc;
  } else {
    const c = head(cands);
    const x = nth(
      3n,
      xaAirInstArgs(al_vec_ref(xaAirBlkInsts(al_vec_ref(blocks, nth(2n, c))), al_wrap((nth(3n, c) + 1n))))
    );
    return xaAirOptLicmSinkXmap(tail(cands), blocks, (al_eq(xaAirVOpTag(x), sym("var")) ? mapPut(acc, nth(0n, c), x) : acc));
  }
}

/** Box R of xm an instruction unboxes, `(= (U f64) (l.load (type f64) R (i 3)))` (or `l.load.imm`), or nil. */
export function xaAirOptLicmSinkUnboxOf(ins: unknown, xm: unknown): unknown {
  const ds = xaAirOptLicmSinkDst(ins);
  const args = ((ds === null) ? null : xaAirInstArgs(ins));
  const op = ((ds === null) ? "" : xaAirOptLicmOpstr(xaAirInstOp(ins)));
  if (((al_equal(op, "l.load") || al_equal(op, "l.load.imm")) &&
    al_equal(al_str(xaAirVDstType(ds)), "f64") &&
    (xaListLen(args) === 3n) &&
    al_eq(xaAirVOpTag(head(args)), sym("imm-type")) &&
    al_equal(al_str(xaAirVOpArg1(head(args))), "f64") &&
    al_eq(xaAirVOpTag(nth(1n, args)), sym("var")) &&
    al_truthy(xaAirOptLicmSinkImmIsP(nth(2n, args), 3n)) &&
    xm.has(xaAirVOpArg1(nth(1n, args))))) {
    return xaAirVOpArg1(nth(1n, args));
  } else {
    return null;
  }
}

/** Unboxing-read scan of insts[i..n) of block b: prepends `(R U b i)` to acc for each read U of a box R of xm. */
export function xaAirOptLicmSinkFwdInsts(insts: readonly unknown[], i: bigint, n: bigint, b: bigint, xm: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const ins = al_vec_ref(insts, i);
    const r = xaAirOptLicmSinkUnboxOf(ins, xm);
    return xaAirOptLicmSinkFwdInsts(insts, al_wrap((i + 1n)), n, b, xm, ((r === null) ? acc : cons([r, xaAirVDstName(xaAirOptLicmSinkDst(ins)), b, i], acc)));
  }
}

/** xa-air-opt-licm-sink-fwd-insts over blocks[b..nb). */
export function xaAirOptLicmSinkFwd(blocks: readonly unknown[], b: bigint, nb: bigint, xm: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    return xaAirOptLicmSinkFwd(blocks, al_wrap((b + 1n)), nb, xm, xaAirOptLicmSinkFwdInsts(insts, 0n, al_len(insts), b, xm, acc));
  }
}

/** Number of reads of each box among the unboxing reads rs, as a box -> count map. */
export function xaAirOptLicmSinkFwdCounts(rs: unknown, acc: unknown): unknown {
  if ((rs === null)) {
    return acc;
  } else {
    return xaAirOptLicmSinkFwdCounts(tail(rs), mapPut(acc, head(head(rs)), (() => {
      const k = (acc.get(head(head(rs))) ?? null);
      if ((k === null)) {
        return 1n;
      } else {
        return al_wrap((k + 1n));
      }
    })()));
  }
}

/**
 * Forwarding plan over the unboxing reads rs: `(fw subst rm)`. A box every read of which (per the use map um) is an
 * unboxing read joins fw; each of its reads is removed in rm and its result maps to the raw payload in subst (exact:
 * the box is immutable and holds those very bits), so the box itself becomes dead. A box with any other read keeps its
 * reads: forwarding them would only stretch the raw value's live range, across calls included.
 */
export function xaAirOptLicmSinkFwdPlan(rs: unknown, cnt: unknown, um: unknown, xm: unknown, st: unknown): unknown {
  if ((rs === null)) {
    return st;
  } else {
    const r = head(rs);
    const box = nth(0n, r);
    return xaAirOptLicmSinkFwdPlan(tail(rs), cnt, um, xm, (
      ((cnt.get(box) ?? null) === xaListLen((um.get(box) ?? null)))
        ? [
          mapPut(nth(0n, st), box, true),
          mapPut(nth(1n, st), nth(1n, r), (xm.get(box) ?? null)),
          xaAirOptLicmSinkRmAdd(nth(2n, st), nth(2n, r), nth(3n, r), 1n)
        ]
        : st
    ));
  }
}

/**
 * Candidates whose raw pointer has exactly its store and tag reads (xa-air-opt-licm-sink-ptr-ok-p) and whose payload
 * is not tainted: only such a box holds its payload for good and has no alias, so it may move, die or be forwarded.
 */
export function xaAirOptLicmSinkCleanCands(cands: unknown, um: unknown, tm: unknown, blocks: readonly unknown[], acc: unknown): unknown {
  if ((cands === null)) {
    return reverse(acc);
  } else {
    const c = head(cands);
    const x = nth(
      3n,
      xaAirInstArgs(al_vec_ref(xaAirBlkInsts(al_vec_ref(blocks, nth(2n, c))), al_wrap((nth(3n, c) + 1n))))
    );
    return xaAirOptLicmSinkCleanCands(tail(cands), um, tm, blocks, (
      (al_truthy(xaAirOptLicmSinkPtrOkP(c, um)) && (!(al_truthy(xaAirPwfGcTaintedOpndP(x, tm)))))
        ? cons(c, acc)
        : acc
    ));
  }
}

/**
 * Analysis and rewrite of a function with box candidates (see the section header). Only clean candidates count
 * (xa-air-opt-licm-sink-clean-cands); memo edges that need not carry a box pass nil (xa-air-pwf-memo-run), then
 * xa-air-opt-licm-sink-finish forwards, deletes and moves boxes. No new allocation lands where raw pointer bits are
 * live (xa-air-pwf-gc-unsafe).
 */
export function xaAirOptLicmSinkRun(fn: unknown, blocks0: readonly unknown[], nb: bigint, cands0: unknown, pm: unknown): unknown {
  const blkidx = xaAirFnBlkidx(fn);
  const us0 = xaAirOptLicmSinkUses(blocks0, 0n, nb, xaAirOptLicmSinkWant(cands0, new Map()), pm, cons(new Map(), null));
  if (al_truthy(tail(us0))) {
    return fn;
  } else {
    const valtbl = xaAirFnValtbl(fn);
    const pri = xaAirOptBlksPri(blocks0, blkidx);
    const tm = xaAirPwfGcTaint(
      blocks0,
      nb,
      xaAirPwfGcNpBlks(blocks0, 0n, nb, new Map()),
      valtbl,
      blkidx,
      new Map()
    );
    const unsafe = ((al_len(tm) === 0n) ? new Map() : xaAirPwfGcUnsafe(nth(1n, pri), blocks0, blkidx, tm));
    const cands = xaAirOptLicmSinkCleanCands(cands0, head(us0), tm, blocks0, null);
    const blocks = ((cands === null) ? blocks0 : xaAirPwfMemoRun(blocks0, nb, cands, blkidx, valtbl, unsafe));
    const us = (
      al_eq(blocks, blocks0)
        ? us0
        : xaAirOptLicmSinkUses(blocks, 0n, nb, xaAirOptLicmSinkWant(cands, new Map()), pm, cons(new Map(), null))
    );
    if (((cands === null) || al_truthy(tail(us)))) {
      return fn;
    } else {
      return xaAirOptLicmSinkFinish(fn, blocks, al_bool((!(al_eq(blocks, blocks0)))), nb, cands, head(us), pri, unsafe);
    }
  }
}

/**
 * Rewrite stage of xa-air-opt-licm-sink-run over blocks (memo edges already applied, memo-p when that changed
 * them) and the use map um: a box read only by unboxing reads is deleted with its reads forwarded to the raw payload
 * (xa-air-opt-licm-sink-fwd-plan), then the other boxes are deleted (no read) or moved. The rewrite is kept only when
 * every reachable use is still dominated by its definition (xa-air-opt-loop-fn-ok-p, a structural net).
 */
export function xaAirOptLicmSinkFinish(fn: unknown, blocks: readonly unknown[], memoP: unknown, nb: bigint, cands: unknown, um: unknown, pri: unknown, unsafe: unknown): unknown {
  const blkidx = xaAirFnBlkidx(fn);
  const xm = xaAirOptLicmSinkXmap(cands, blocks, new Map());
  const rs = xaAirOptLicmSinkFwd(blocks, 0n, nb, xm, null);
  const fp = xaAirOptLicmSinkFwdPlan(rs, xaAirOptLicmSinkFwdCounts(rs, new Map()), um, xm, [new Map(), new Map(), new Map()]);
  const rn = xaAirOptBuildRpoNum(nth(1n, pri), 0n, new Map());
  const tg = xaAirOptLicmSinkTargets(cands, um, nth(0n, fp), nth(2n, pri), rn, blocks, blkidx, al_wrap((nb + 2n)), unsafe, null);
  const pl = xaAirOptLicmSinkPlan(tg, xaAirOptLicmSinkTmaps(tg, blocks, new Map(), new Map()), blocks, blkidx, nth(2n, fp), new Map());
  if (((al_len(head(pl)) === 0n) && (!al_truthy(memoP)))) {
    return fn;
  } else {
    const nfn = xaAirOptRebuildFnBi(
      fn,
      xaAirOptApplySubstBlks(
        xaAirOptLicmSinkApply(blocks, 0n, nb, head(pl), tail(pl), null),
        0n,
        nb,
        nth(1n, fp),
        null
      ),
      blkidx
    );
    if (al_truthy(xaAirOptLoopFnOkP(nfn))) {
      return nfn;
    } else {
      return fn;
    }
  }
}

/**
 * Public cold-path `f64` box sinking over one function (see the section header): returns the rewritten function,
 * or fn itself when it is not `loop-opt`, has no box triple, or nothing changes.
 */
export function xaAirOptLicmSinkFn(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = (vecp(blocks) ? al_len(blocks) : 0n);
  const st = (
    ((nb <= 1n) ||
      (xaAirFnBlkidx(fn) === null) ||
      (!(al_truthy(xaAirOptLicmTagP(xaAirFnAttrs(fn), "loop-opt")))) ||
      (!(al_truthy(xaAirOptLicmSinkHasBoxP(blocks, 0n, nb)))))
      ? null
      : xaAirOptLicmSinkScan(blocks, 0n, nb, [null, null, new Map()])
  );
  if (((st === null) ||
    (nth(0n, st) === null) ||
    al_truthy(nth(1n, st)) ||
    al_truthy(xaAirOptHasHandlerP(blocks, 0n, nb)))) {
    return fn;
  } else {
    return xaAirOptLicmSinkRun(fn, blocks, nb, reverse(nth(0n, st)), nth(2n, st));
  }
}

/** Self-test assertion: nil on pass, the check name on failure. */
export function xaAirOptLicmStCheck(ok: unknown, name: unknown): unknown {
  if (al_truthy(ok)) {
    return null;
  } else {
    return name;
  }
}

/** Failing check names of a self-test result list, in order. */
export function xaAirOptLicmStFails(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((head(xs) === null)) {
    return xaAirOptLicmStFails(tail(xs), acc);
  } else {
    return xaAirOptLicmStFails(tail(xs), cons(head(xs), acc));
  }
}

/** Function record named `fname` in a module's function list, or nil. */
export function xaAirOptLicmStFindFnLoop(fns: unknown, fname: unknown): unknown {
  if ((fns === null)) {
    return null;
  } else if (al_equal(xaAirFnName(head(fns)), fname)) {
    return head(fns);
  } else {
    return xaAirOptLicmStFindFnLoop(tail(fns), fname);
  }
}

/** Function record named `fname` in an AIR module, or nil. */
export function xaAirOptLicmStFindFn(mod: unknown, fname: unknown): unknown {
  return xaAirOptLicmStFindFnLoop(xaAirModFuncs(mod), fname);
}

/** True when an instruction vector defines `dn`. */
export function xaAirOptLicmStInstsDefP(insts: unknown, i: bigint, n: bigint, dn: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_truthy(xaAirOptLicmParamHasP(xaAirInstDsts(al_vec_ref(insts, i)), dn))) {
    return true;
  } else {
    return xaAirOptLicmStInstsDefP(insts, al_wrap((i + 1n)), n, dn);
  }
}

/** Name of the block defining SSA value `dn` (parameter or instruction) among blocks `b..nb-1`, or nil. */
export function xaAirOptLicmStDefLoop(blocks: unknown, b: bigint, nb: bigint, dn: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    if ((al_truthy(xaAirOptLicmParamHasP(xaAirBlkParams(blk), dn)) ||
      al_truthy(xaAirOptLicmStInstsDefP(insts, 0n, al_len(insts), dn)))) {
      return xaAirBlkName(blk);
    } else {
      return xaAirOptLicmStDefLoop(blocks, al_wrap((b + 1n)), nb, dn);
    }
  }
}

/** Name of the block defining SSA value `dn` in a function, or nil. */
export function xaAirOptLicmStDefBlk(fn: unknown, dn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  return xaAirOptLicmStDefLoop(blocks, 0n, al_len(blocks), dn);
}

/** Positive fixtures: simple, entry-header, nested, constant-divisor, header-load and fixnum-bits hoisting. */
export function xaAirOptLicmStPosSrc(): unknown {
  return ("  (func licm_simple ((n i64) (k i64)) -> (i64)\n" + "    (attrs (effects trap div))\n" + "    (block entry ((n i64) (k i64))\n" + "      (= (k3 i64) (l.mul k (i 3)))\n" + "      (jump (hdr (i 0) (i 0))))\n" + "    (block hdr ((i i64) (acc i64)) (attrs loop-header)\n" + "      (= (kk i64) (l.mul k (i 7)))\n" + "      (= (c b1) (l.lt i n))\n" + "      (br c body done))\n" + "    (block body ()\n" + "      (= (t1 i64) (l.add kk k3))\n" + "      (= (q5 i64) (l.sdiv t1 (i 5)))\n" + "      (= (t2 i64) (l.add acc q5))\n" + "      (= (i2 i64) (l.add i (i 1)))\n" + "      (jump (hdr i2 t2)))\n" + "    (block done ()\n" + "      (ret acc)))\n" + "  (func licm_entry ((i i64) (n i64) (a i64) (acc i64)) -> (i64)\n" + "    (attrs (effects div))\n" + "    (block entry ((i i64) (n i64) (a i64) (acc i64)) (attrs loop-header)\n" + "      (= (c b1) (l.lt i n))\n" + "      (br c body done))\n" + "    (block body ()\n" + "      (= (a2 i64) (l.mul a a))\n" + "      (= (a3 i64) (l.add a2 (i 5)))\n" + "      (= (s i64) (l.add acc a3))\n" + "      (= (i2 i64) (l.add i (i 1)))\n" + "      (jump (entry i2 n a s)))\n" + "    (block done ()\n" + "      (ret acc)))\n" + "  (func licm_nested ((n i64) (m i64) (k i64)) -> (i64)\n" + "    (attrs (effects div))\n" + "    (block entry ((n i64) (m i64) (k i64))\n" + "      (jump (oh (i 0) (i 0))))\n" + "    (block oh ((i i64) (acc i64)) (attrs loop-header)\n" + "      (= (c b1) (l.lt i n))\n" + "      (br c opre done))\n" + "    (block opre ()\n" + "      (jump (ih (i 0) acc)))\n" + "    (block ih ((j i64) (acc2 i64)) (attrs loop-header)\n" + "      (= (c2 b1) (l.lt j m))\n" + "      (br c2 ibody olatch))\n" + "    (block ibody ()\n" + "      (= (kk i64) (l.mul k (i 9)))\n" + "      (= (ik i64) (l.mul i kk))\n" + "      (= (s i64) (l.add acc2 ik))\n" + "      (= (j2 i64) (l.add j (i 1)))\n" + "      (jump (ih j2 s)))\n" + "    (block olatch ()\n" + "      (= (i2 i64) (l.add i (i 1)))\n" + "      (jump (oh i2 acc2)))\n" + "    (block done ()\n" + "      (ret acc)))\n" + "  (func licm_load ((p ptr) (n i64)) -> (i64)\n" + "    (attrs (effects read div))\n" + "    (block entry ((p ptr) (n i64))\n" + "      (jump (hdr (i 0) (i 0))))\n" + "    (block hdr ((i i64) (acc i64)) (attrs loop-header)\n" + "      (= (ln i64) (l.load (type i64) p (i 8)))\n" + "      (= (q ptr) (l.ptr.add p (i 16)))\n" + "      (= (c b1) (l.lt i ln))\n" + "      (br c body done))\n" + "    (block body ()\n" + "      (= (w i64) (l.load (type i64) q (i 0)))\n" + "      (= (s i64) (l.add acc w))\n" + "      (= (i2 i64) (l.add i (i 1)))\n" + "      (jump (hdr i2 s)))\n" + "    (block done ()\n" + "      (ret acc)))\n");
}

/** Negative fixtures: guarded/zero division, loads across a store or call, missing preheader, GC-moved pointer bits. */
export function xaAirOptLicmStNegSrc(): unknown {
  return ("  (func helper ((x val)) -> (val) (attrs (effects alloc move hp) (caps))\n" + "    (block entry ((x val)) (= (c val) (h.cons x x)) (ret c)))\n" + "  (func licm_div ((n i64) (d i64)) -> (i64)\n" + "    (attrs (effects trap div))\n" + "    (block entry ((n i64) (d i64))\n" + "      (jump (hdr (i 0) (i 0))))\n" + "    (block hdr ((i i64) (acc i64)) (attrs loop-header)\n" + "      (= (c b1) (l.lt i n))\n" + "      (br c chk done))\n" + "    (block chk ()\n" + "      (= (nz b1) (l.ne d (i 0)))\n" + "      (br nz dv skip))\n" + "    (block dv ()\n" + "      (= (qd i64) (l.sdiv n d))\n" + "      (= (q0 i64) (l.sdiv n (i 0)))\n" + "      (= (s i64) (l.add qd q0))\n" + "      (jump (lt s)))\n" + "    (block skip ()\n" + "      (jump (lt acc)))\n" + "    (block lt ((a2 i64))\n" + "      (= (i2 i64) (l.add i (i 1)))\n" + "      (jump (hdr i2 a2)))\n" + "    (block done ()\n" + "      (ret acc)))\n" + "  (func licm_store ((p ptr) (n i64)) -> (i64)\n" + "    (attrs (effects read write div))\n" + "    (block entry ((p ptr) (n i64))\n" + "      (jump (hdr (i 0))))\n" + "    (block hdr ((i i64)) (attrs loop-header)\n" + "      (= (ln i64) (l.load (type i64) p (i 8)))\n" + "      (= (c b1) (l.lt i ln))\n" + "      (br c body done))\n" + "    (block body ()\n" + "      (l.store (type i64) p (i 8) i)\n" + "      (= (i2 i64) (l.add i (i 1)))\n" + "      (jump (hdr i2)))\n" + "    (block done ()\n" + "      (ret i)))\n" + "  (func licm_call ((x val) (fx val (fix)) (n i64)) -> (i64)\n" + "    (attrs (effects read alloc move hp trap div))\n" + "    (block entry ((x val) (fx val (fix)) (n i64))\n" + "      (jump (hdr (i 0) (i 0))))\n" + "    (block hdr ((i i64) (acc i64)) (attrs loop-header)\n" + "      (= (ln i64) (l.load (type i64) x (i 7)))\n" + "      (= (c b1) (l.lt i n))\n" + "      (br c body done))\n" + "    (block body ()\n" + "      (= (xb i64) (l.val.bits x))\n" + "      (= (xm i64) (l.and xb (i 4095)))\n" + "      (= (fb i64) (l.val.bits fx))\n" + "      (= (fm i64) (l.sar fb (i 3)))\n" + "      (= (r val) (call helper x))\n" + "      (= (s1 i64) (l.add acc xm))\n" + "      (= (s2 i64) (l.add s1 fm))\n" + "      (= (s i64) (l.add s2 ln))\n" + "      (= (i2 i64) (l.add i (i 1)))\n" + "      (jump (hdr i2 s)))\n" + "    (block done ()\n" + "      (ret acc)))\n" + "  (func licm_nopre ((n i64) (k i64) (f b1)) -> (i64)\n" + "    (attrs (effects div))\n" + "    (block entry ((n i64) (k i64) (f b1))\n" + "      (br f a b))\n" + "    (block a ()\n" + "      (jump (hdr (i 0))))\n" + "    (block b ()\n" + "      (jump (hdr (i 1))))\n" + "    (block hdr ((i i64)) (attrs loop-header)\n" + "      (= (kk i64) (l.mul k (i 7)))\n" + "      (= (i2 i64) (l.add i kk))\n" + "      (= (c b1) (l.lt i2 n))\n" + "      (br c (hdr i2) done))\n" + "    (block done ()\n" + "      (ret i)))\n");
}

/**
 * Round-2 regression fixtures: narrow divisors that truncate to zero, a hoisted `len-of` fact whose referent is a
 * free re-tag, and an all-immediate header load ahead of a variable header load.
 */
export function xaAirOptLicmStR2Src(): unknown {
  return ("  (func licm_divw ((x8 i8) (x16 i16) (x32 i32) (x64 i64) (n i64)) -> (i64)\n" + "    (attrs (effects trap div))\n" + "    (block entry ((x8 i8) (x16 i16) (x32 i32) (x64 i64) (n i64))\n" + "      (jump (hdr (i 0))))\n" + "    (block hdr ((i i64)) (attrs loop-header)\n" + "      (= (c b1) (l.lt i n))\n" + "      (br c body done))\n" + "    (block body ()\n" + "      (= (q8 i8) (l.sdiv x8 (i 256)))\n" + "      (= (q16 i16) (l.udiv x16 (i 65536)))\n" + "      (= (q32 i32) (l.srem x32 (i 4294967296)))\n" + "      (= (q8n i8) (l.urem x8 (i -256)))\n" + "      (= (q8ok i8) (l.sdiv x8 (i 3)))\n" + "      (= (q64ok i64) (l.sdiv x64 (i 4294967296)))\n" + "      (= (i2 i64) (l.add i (i 1)))\n" + "      (jump (hdr i2)))\n" + "    (block done ()\n" + "      (ret i)))\n" + "  (func licm_lenof ((x val) (k i64) (n i64)) -> (i64)\n" + "    (attrs (effects div))\n" + "    (block entry ((x val) (k i64) (n i64))\n" + "      (jump (hdr (i 0))))\n" + "    (block hdr ((i i64)) (attrs loop-header)\n" + "      (= (c b1) (l.lt i n))\n" + "      (br c body done))\n" + "    (block body ()\n" + "      (= (xb i64) (l.val.bits x))\n" + "      (= (y i64) (l.and k (i 7)) (facts (len-of xb)))\n" + "      (= (i2 i64) (l.add i y))\n" + "      (jump (hdr i2)))\n" + "    (block done ()\n" + "      (ret i)))\n" + "  (func licm_ldimm ((p ptr) (n i64)) -> (i64)\n" + "    (attrs (effects read div))\n" + "    (block entry ((p ptr) (n i64))\n" + "      (jump (hdr (i 0))))\n" + "    (block hdr ((i i64)) (attrs loop-header)\n" + "      (= (g i64) (l.load (type i64) (data licm_d) (i 0)))\n" + "      (= (ln i64) (l.load (type i64) p (i 8)))\n" + "      (= (c b1) (l.lt i ln))\n" + "      (br c body done))\n" + "    (block body ()\n" + "      (= (i2 i64) (l.add i (i 1)))\n" + "      (jump (hdr i2)))\n" + "    (block done ()\n" + "      (ret i)))\n");
}

/**
 * Round-3 fixtures: `f64` constants moved on their own (and kept in loops with calls), merged duplicates, length
 * words of packed vectors and strings moved from body blocks (kept across hot calls and for non-length offsets), and
 * a register-pressure-bound loop whose optional length load stays.
 */
export function xaAirOptLicmStR3Src(): unknown {
  return ("  (func licm_fc ((n i64) (x f64)) -> (f64)\n" + "    (attrs (effects div))\n" + "    (block entry ((n i64) (x f64))\n" + "      (jump (hdr (i 0) x)))\n" + "    (block hdr ((i i64) (acc f64)) (attrs loop-header)\n" + "      (= (c b1) (l.lt i n))\n" + "      (br c body done))\n" + "    (block body ()\n" + "      (= (k1 f64) (l.bitcast (type f64) (i 4609434218613702656)))\n" + "      (= (a1 f64) (l.fmul acc k1))\n" + "      (= (c2 b1) (l.lt i (i 7)))\n" + "      (br c2 two (lt a1)))\n" + "    (block two ()\n" + "      (= (k2 f64) (l.bitcast (type f64) (i 4609434218613702656)))\n" + "      (= (a2 f64) (l.fadd a1 k2))\n" + "      (jump (lt a2)))\n" + "    (block lt ((a3 f64))\n" + "      (= (i2 i64) (l.add i (i 1)))\n" + "      (jump (hdr i2 a3)))\n" + "    (block done ()\n" + "      (ret acc)))\n" + "  (func licm_fc_call ((n i64) (v val) (x f64)) -> (f64)\n" + "    (attrs (effects read alloc move hp trap div))\n" + "    (block entry ((n i64) (v val) (x f64))\n" + "      (jump (hdr (i 0) x)))\n" + "    (block hdr ((i i64) (acc f64)) (attrs loop-header)\n" + "      (= (c b1) (l.lt i n))\n" + "      (br c body done))\n" + "    (block body ()\n" + "      (= (kc f64) (l.bitcast (type f64) (i 4609434218613702656)))\n" + "      (= (a1 f64) (l.fmul acc kc))\n" + "      (= (r val) (call helper v))\n" + "      (= (i2 i64) (l.add i (i 1)))\n" + "      (jump (hdr i2 a1)))\n" + "    (block done ()\n" + "      (ret acc)))\n" + "  (func licm_len ((v val ((kind f64-vec))) (s val ((kind string))) (w val ((kind f64-vec))) (n i64)) -> (i64)\n" + "    (attrs (effects read div))\n" + "    (block entry ((v val ((kind f64-vec))) (s val ((kind string))) (w val ((kind f64-vec))) (n i64))\n" + "      (jump (hdr (i 0) (i 0))))\n" + "    (block hdr ((i i64) (acc i64)) (attrs loop-header)\n" + "      (= (c b1) (l.lt i n))\n" + "      (br c body done))\n" + "    (block body ()\n" + "      (= (lv i64) (l.load (type i64) v (i 3)))\n" + "      (= (ls i64) (l.load (type i64) s (i 6)))\n" + "      (= (dw i64) (l.load (type i64) w (i 11)))\n" + "      (= (t1 i64) (l.add lv ls))\n" + "      (= (t2 i64) (l.add t1 dw))\n" + "      (= (a2 i64) (l.add acc t2))\n" + "      (= (i2 i64) (l.add i (i 1)))\n" + "      (jump (hdr i2 a2)))\n" + "    (block done ()\n" + "      (ret acc)))\n" + "  (func licm_len_call ((v val ((kind f64-vec))) (n i64)) -> (i64)\n" + "    (attrs (effects read alloc move hp trap div))\n" + "    (block entry ((v val ((kind f64-vec))) (n i64))\n" + "      (jump (hdr (i 0) (i 0))))\n" + "    (block hdr ((i i64) (acc i64)) (attrs loop-header)\n" + "      (= (c b1) (l.lt i n))\n" + "      (br c body done))\n" + "    (block body ()\n" + "      (= (lc i64) (l.load (type i64) v (i 3)))\n" + "      (= (r val) (call helper v))\n" + "      (= (a2 i64) (l.add acc lc))\n" + "      (= (i2 i64) (l.add i (i 1)))\n" + "      (jump (hdr i2 a2)))\n" + "    (block done ()\n" + "      (ret acc)))\n" + xaAirOptLicmStPressSrc());
}

/**
 * A loop carrying nine `i64` values next to an invariant vector: its optional length load would push the GP pressure
 * past the cap (xa-air-opt-licm-gp-cap), so it stays in the body.
 */
export function xaAirOptLicmStPressSrc(): unknown {
  return ("  (func licm_press ((v val ((kind f64-vec))) (n i64)) -> (i64)\n" + "    (attrs (effects read div))\n" + "    (block entry ((v val ((kind f64-vec))) (n i64))\n" + "      (jump (hdr (i 0) (i 1) (i 2) (i 3) (i 4) (i 5) (i 6) (i 7) (i 8))))\n" + "    (block hdr ((i i64) (b i64) (c i64) (d i64) (e i64) (f i64) (g i64) (h i64) (j i64)) (attrs loop-header)\n" + "      (= (cc b1) (l.lt i n))\n" + "      (br cc body done))\n" + "    (block body ()\n" + "      (= (lp i64) (l.load (type i64) v (i 3)))\n" + "      (= (b2 i64) (l.add b lp))\n" + "      (= (c2 i64) (l.add c b))\n" + "      (= (d2 i64) (l.add d c))\n" + "      (= (e2 i64) (l.add e d))\n" + "      (= (f2 i64) (l.add f e))\n" + "      (= (g2 i64) (l.add g f))\n" + "      (= (h2 i64) (l.add h g))\n" + "      (= (j2 i64) (l.add j h))\n" + "      (= (i2 i64) (l.add i (i 1)))\n" + "      (jump (hdr i2 b2 c2 d2 e2 f2 g2 h2 j2)))\n" + "    (block done ()\n" + "      (ret j)))\n");
}

/** Round-3 checks over the transformed module `m`. */
export function xaAirOptLicmStR3Checks(m: unknown): unknown {
  const fc = xaAirOptLicmStFindFn(m, "licm_fc");
  return [
    xaAirOptLicmStCheck(xaAirOptLicmStAtP(m, "licm_fc", "k1", "entry"), "licm-fconst-hoisted"),
    xaAirOptLicmStCheck((al_bool((!(fc === null))) && al_bool((xaAirOptLicmStDefBlk(fc, "k2") === null))), "licm-fconst-merged"),
    xaAirOptLicmStCheck(xaAirOptLicmStAtP(m, "licm_fc_call", "kc", "body"), "licm-fconst-call-stays"),
    xaAirOptLicmStCheck(xaAirOptLicmStAtP(m, "licm_len", "lv", "entry"), "licm-vlen-late"),
    xaAirOptLicmStCheck(xaAirOptLicmStAtP(m, "licm_len", "ls", "entry"), "licm-slen-late"),
    xaAirOptLicmStCheck(xaAirOptLicmStAtP(m, "licm_len", "dw", "body"), "licm-vdata-stays"),
    xaAirOptLicmStCheck(xaAirOptLicmStAtP(m, "licm_len", "t1", "entry"), "licm-vlen-user"),
    xaAirOptLicmStCheck(xaAirOptLicmStAtP(m, "licm_len_call", "lc", "body"), "licm-vlen-hot-call"),
    xaAirOptLicmStCheck(xaAirOptLicmStAtP(m, "licm_press", "lp", "body"), "licm-budget-keeps")
  ];
}

/**
 * Round-4 fixtures (budget drops and `len-of` facts): a moved instruction whose only link to a length load the
 * budget leaves in the loop is a `(len-of ..)` fact, once under register pressure and once in a loop over the size
 * bound; and an `f64` constant whose merged duplicate a moved addition reads, under FP pressure.
 */
export function xaAirOptLicmStR4Src(): unknown {
  return ("  (func licm_press_lenof ((v val ((kind string))) (k i64) (n i64)) -> (i64)\n" + "    (attrs (effects read div))\n" + "    (block entry ((v val ((kind string))) (k i64) (n i64))\n" + "      (jump (hdr (i 0) (i 1) (i 2) (i 3) (i 4) (i 5) (i 6) (i 7) (i 8))))\n" + "    (block hdr ((i i64) (b i64) (c i64) (d i64) (e i64) (f i64) (g i64) (h i64) (j i64)) (attrs loop-header)\n" + "      (= (cc b1) (l.lt i n))\n" + "      (br cc body done))\n" + "    (block body ()\n" + "      (= (lp i64) (l.load (type i64) v (i 6)))\n" + "      (= (y i64) (l.add k (i 7)) (facts (len-of lp)))\n" + "      (= (b2 i64) (l.add b lp))\n" + "      (= (c2 i64) (l.add c y))\n" + "      (= (d2 i64) (l.add d c))\n" + "      (= (e2 i64) (l.add e d))\n" + "      (= (f2 i64) (l.add f e))\n" + "      (= (g2 i64) (l.add g f))\n" + "      (= (h2 i64) (l.add h g))\n" + "      (= (j2 i64) (l.add j h))\n" + "      (= (i2 i64) (l.add i (i 1)))\n" + "      (jump (hdr i2 b2 c2 d2 e2 f2 g2 h2 j2)))\n" + "    (block done ()\n" + "      (ret j)))\n" + "  (func licm_big_lenof ((v val ((kind f64-vec))) (k i64) (n i64)) -> (i64)\n" + "    (attrs (effects read div))\n" + "    (block entry ((v val ((kind f64-vec))) (k i64) (n i64))\n" + "      (jump (hdr (i 0) (i 0))))\n" + "    (block hdr ((i i64) (acc i64)) (attrs loop-header)\n" + "      (= (cc b1) (l.lt i n))\n" + "      (br cc body done))\n" + "    (block body ()\n" + "      (= (lq i64) (l.load (type i64) v (i 3)))\n" + "      (= (yq i64) (l.add k (i 7)) (facts (len-of lq)))\n" + "      (= (a2 i64) (l.add acc yq))\n" + "      (jump (c0)))\n" + xaAirOptLicmStChain(0n, 65n, "") + "    (block c65 ()\n" + "      (= (i2 i64) (l.add i (i 1)))\n" + "      (jump (hdr i2 a2)))\n" + "    (block done ()\n" + "      (ret acc)))\n" + xaAirOptLicmStFdupSrc());
}

/** Blocks `c<k>` .. `c<n-1>` of a straight chain, each jumping to the next (so `c<n>` closes it). */
export function xaAirOptLicmStChain(k: bigint, n: bigint, acc: unknown): unknown {
  if ((k >= n)) {
    return acc;
  } else {
    return xaAirOptLicmStChain(al_wrap((k + 1n)), n, (acc + "    (block c" + al_str(k) + " ()\n      (jump (c" + al_str(al_wrap((k + 1n))) + ")))\n"));
  }
}

/**
 * Nine `f64` values carried around a loop that reads a constant twice: once by itself, once through an invariant
 * addition; the merged constant is read by a moved instruction, so it is not an optional move.
 */
export function xaAirOptLicmStFdupSrc(): unknown {
  return ("  (func licm_fdup ((x f64) (n i64)) -> (f64)\n" + "    (attrs (effects div))\n" + "    (block entry ((x f64) (n i64))\n" + "      (jump (hdr (i 0) x x x x x x x x x)))\n" + "    (block hdr ((i i64) (p0 f64) (p1 f64) (p2 f64) (p3 f64) (p4 f64) (p5 f64) (p6 f64) (p7 f64) (p8 f64))\n" + "      (attrs loop-header)\n" + "      (= (cc b1) (l.lt i n))\n" + "      (br cc body done))\n" + "    (block body ()\n" + "      (= (k1 f64) (l.bitcast (type f64) (i 4609434218613702656)))\n" + "      (= (q0 f64) (l.fmul p0 k1))\n" + "      (= (k2 f64) (l.bitcast (type f64) (i 4609434218613702656)))\n" + "      (= (fa f64) (l.fadd x k2))\n" + "      (= (q1 f64) (l.fadd p1 fa))\n" + "      (= (q2 f64) (l.fadd p2 p1))\n" + "      (= (q3 f64) (l.fadd p3 p2))\n" + "      (= (q4 f64) (l.fadd p4 p3))\n" + "      (= (q5 f64) (l.fadd p5 p4))\n" + "      (= (q6 f64) (l.fadd p6 p5))\n" + "      (= (q7 f64) (l.fadd p7 p6))\n" + "      (= (q8 f64) (l.fadd p8 p7))\n" + "      (= (i2 i64) (l.add i (i 1)))\n" + "      (jump (hdr i2 q0 q1 q2 q3 q4 q5 q6 q7 q8)))\n" + "    (block done ()\n" + "      (ret p8)))\n" + xaAirOptLicmStCstrSrc());
}

/** Round-4 checks over the transformed module `m`. */
export function xaAirOptLicmStR4Checks(m: unknown): unknown {
  return [
    xaAirOptLicmStCheck(xaAirOptLicmStAtP(m, "licm_press_lenof", "lp", "body"), "licm-press-lenof-victim"),
    xaAirOptLicmStCheck(xaAirOptLicmStAtP(m, "licm_press_lenof", "y", "body"), "licm-press-lenof-fact"),
    xaAirOptLicmStCheck(xaAirOptLicmStAtP(m, "licm_big_lenof", "lq", "body"), "licm-big-lenof-stays"),
    xaAirOptLicmStCheck(xaAirOptLicmStAtP(m, "licm_big_lenof", "yq", "body"), "licm-big-lenof-fact"),
    xaAirOptLicmStCheck(xaAirOptLicmStAtP(m, "licm_fdup", "fa", "entry"), "licm-fdup-merged-need"),
    xaAirOptLicmStCheck(xaAirOptLicmStAtP(m, "licm_cstr_ok", "b", "pre"), "licm-cstr-ok-hoists"),
    xaAirOptLicmStCheck(xaAirOptLicmStAtP(m, "licm_cstr_both", "b", "body"), "licm-cstr-both-arms-stays"),
    xaAirOptLicmStCheck(xaAirOptLicmStAtP(m, "licm_cstr_pre0", "b", "body"), "licm-cstr-pre0-stays")
  ];
}

/**
 * AIR-L GVN fixtures for arithmetic: a duplicate untag in one block, a dominating add reused by a later block, a
 * duplicate kept across a call (raw bits die at a barrier), a pre-loop untag recomputed inside a loop and an untag a
 * `cold` block recomputes rather than stretching the hot one across the hot path.
 */
export function xaAirOptLicmStGvnSrc(): unknown {
  return ("(air-module licm_gvn_st (attrs privileged)\n" + "  (func helper ((x val)) -> (val) (attrs (effects alloc move hp) (caps))\n" + "    (block entry ((x val)) (= (c val) (h.cons x x)) (ret c)))\n" + "  (func g_dup ((x i64) (f b1)) -> (i64)\n" + "    (block entry ((x i64) (f b1))\n" + "      (= (s1 i64) (l.sar x (i 3)))\n" + "      (= (s2 i64) (l.sar x (i 3)))\n" + "      (= (a1 i64) (l.add x (i 8)))\n" + "      (= (m i64) (l.mul s1 s2))\n" + "      (br f yes no))\n" + "    (block yes ()\n" + "      (= (a2 i64) (l.add x (i 8)))\n" + "      (= (r1 i64) (l.add a2 m))\n" + "      (ret r1))\n" + "    (block no ()\n" + "      (= (r2 i64) (l.add a1 m))\n" + "      (ret r2)))\n" + "  (func g_call ((x i64) (v val)) -> (i64)\n" + "    (attrs (effects alloc move hp trap))\n" + "    (block entry ((x i64) (v val))\n" + "      (= (s1 i64) (l.shl x (i 3)))\n" + "      (= (r val) (call helper v))\n" + "      (= (s2 i64) (l.shl x (i 3)))\n" + "      (= (tt i64) (l.add s1 s2))\n" + "      (ret tt)))\n" + "  (func g_loop ((x i64) (n i64)) -> (i64)\n" + "    (attrs (effects div))\n" + "    (block entry ((x i64) (n i64))\n" + "      (= (s0 i64) (l.sar x (i 2)))\n" + "      (jump (hdr (i 0) s0)))\n" + "    (block hdr ((i i64) (acc i64)) (attrs loop-header)\n" + "      (= (c b1) (l.lt i n))\n" + "      (br c body done))\n" + "    (block body ()\n" + "      (= (s3 i64) (l.sar x (i 2)))\n" + "      (= (a2 i64) (l.xor acc s3))\n" + "      (= (i2 i64) (l.add i (i 1)))\n" + "      (jump (hdr i2 a2)))\n" + "    (block done ()\n" + "      (ret acc)))\n" + "  (func g_cold ((x i64) (f b1)) -> (i64)\n" + "    (block entry ((x i64) (f b1))\n" + "      (= (s1 i64) (l.sar x (i 3)))\n" + "      (= (n1 i64) (l.neg x))\n" + "      (= (f1 f64) (l.cvt.f64.i64 x))\n" + "      (br f hot slow))\n" + "    (block hot ()\n" + "      (= (h1 i64) (l.cvt.i64.f64 f1))\n" + "      (= (h2 i64) (l.add s1 n1))\n" + "      (= (h3 i64) (l.add h2 h1))\n" + "      (ret h3))\n" + "    (block slow () (attrs cold)\n" + "      (= (s2 i64) (l.sar x (i 3)))\n" + "      (= (n2 i64) (l.neg x))\n" + "      (= (f2 f64) (l.cvt.f64.i64 x))\n" + "      (= (k2 i64) (l.cvt.i64.f64 f2))\n" + "      (= (r1 i64) (l.add s2 n2))\n" + "      (= (r i64) (l.add r1 k2))\n" + "      (ret r))))\n");
}

/** Runs the GVN fixtures through the AIR-L pipeline: returns failing check names (nil on success). */
export function xaAirOptLicmGvnSelftest(): unknown {
  const pr = xaAirParseStr(xaAirOptLicmStGvnSrc());
  const lr = (al_truthy(xaAirErrP(pr)) ? pr : xaAirOptLMod(tail(pr)));
  const m = (al_truthy(xaAirErrP(lr)) ? null : tail(lr));
  const v = ((m === null) ? null : head(xaAirVerifyModOpts(m, true)));
  const fd = ((m === null) ? null : xaAirOptLicmStFindFn(m, "g_dup"));
  const fc = ((m === null) ? null : xaAirOptLicmStFindFn(m, "g_call"));
  const fl = ((m === null) ? null : xaAirOptLicmStFindFn(m, "g_loop"));
  const fk = ((m === null) ? null : xaAirOptLicmStFindFn(m, "g_cold"));
  if ((m === null)) {
    return ["gvn-arith-parse"];
  } else {
    return xaAirOptLicmStFails([
      xaAirOptLicmStCheck(al_bool((!(v === null))), "gvn-arith-verify"),
      xaAirOptLicmStCheck((al_bool((!(fd === null))) && al_bool((xaAirOptStCountOp(fd, "l.sar") === 1n))), "gvn-arith-same-blk"),
      xaAirOptLicmStCheck((al_bool((!(fd === null))) && al_bool((xaAirOptLicmStDefBlk(fd, "a2") === null))), "gvn-arith-dom"),
      xaAirOptLicmStCheck((al_bool((!(fc === null))) && al_bool((xaAirOptStCountOp(fc, "l.shl") === 2n))), "gvn-arith-barrier"),
      xaAirOptLicmStCheck((al_bool((!(fl === null))) && al_bool((xaAirOptStCountOp(fl, "l.sar") === 2n))), "gvn-arith-loop-hdr"),
      xaAirOptLicmStCheck((al_bool((!(fk === null))) && al_bool((xaAirOptStCountOp(fk, "l.sar") === 2n))), "gvn-arith-cold"),
      xaAirOptLicmStCheck((
        al_bool((!(fk === null))) &&
        (
          al_bool((xaAirOptStCountOp(fk, "l.neg") === 2n)) &&
          al_bool((xaAirOptStCountOp(fk, "l.cvt.f64.i64") === 2n))
        )
      ), "gvn-arith-cold-1arg")
    ], null);
  }
}

/** Parses, hoists and verifies the privileged fixture module, returning `(fn-or-nil verify-ok)` lookups by name. */
export function xaAirOptLicmStMod(): unknown {
  const src = ("(air-module licm_st (attrs privileged) (data licm_d string \"abcdefgh\")\n" + (xaAirOptLicmStPosSrc() + (xaAirOptLicmStNegSrc() + (xaAirOptLicmStR2Src() + (xaAirOptLicmStR3Src() + (xaAirOptLicmStR4Src() + ")\n"))))));
  const pr = xaAirParseStr(src);
  if (al_truthy(xaAirErrP(pr))) {
    return null;
  } else {
    const m = xaAirOptLicmMod(tail(pr));
    const v0 = xaAirVerifyModOpts(tail(pr), true);
    const v1 = xaAirVerifyModOpts(m, true);
    return [m, al_bool((!(head(v0) === null))), al_bool((!(head(v1) === null)))];
  }
}

/** True when SSA value `dn` of function `fname` is defined in a block named `bname` (nil `bname`: any block 0). */
export function xaAirOptLicmStAtP(m: unknown, fname: unknown, dn: unknown, bname: unknown): unknown {
  const fn = xaAirOptLicmStFindFn(m, fname);
  return (
    al_bool((!(fn === null))) &&
    al_equal(xaAirOptLicmStDefBlk(fn, dn), ((bname === null) ? xaAirBlkName(al_vec_ref(xaAirFnBlocks(fn), 0n)) : bname))
  );
}

/**
 * Round-2 checks over the transformed module `m`: truncated-zero divisors stay, non-zero ones move, a `len-of`
 * referent moves with its user, and an immediate header load stays ordered before the variable load it precedes.
 */
export function xaAirOptLicmStR2Checks(m: unknown): unknown {
  return [
    xaAirOptLicmStCheck(xaAirOptLicmStAtP(m, "licm_divw", "q8", "body"), "licm-div-i8-256"),
    xaAirOptLicmStCheck(xaAirOptLicmStAtP(m, "licm_divw", "q16", "body"), "licm-div-i16-65536"),
    xaAirOptLicmStCheck(xaAirOptLicmStAtP(m, "licm_divw", "q32", "body"), "licm-div-i32-2^32"),
    xaAirOptLicmStCheck(xaAirOptLicmStAtP(m, "licm_divw", "q8n", "body"), "licm-div-i8-neg256"),
    xaAirOptLicmStCheck(xaAirOptLicmStAtP(m, "licm_divw", "q8ok", "entry"), "licm-div-i8-3"),
    xaAirOptLicmStCheck(xaAirOptLicmStAtP(m, "licm_divw", "q64ok", "entry"), "licm-div-i64-2^32"),
    xaAirOptLicmStCheck(xaAirOptLicmStAtP(m, "licm_lenof", "y", "entry"), "licm-lenof-user"),
    xaAirOptLicmStCheck(xaAirOptLicmStAtP(m, "licm_lenof", "xb", "entry"), "licm-lenof-referent"),
    xaAirOptLicmStCheck(xaAirOptLicmStAtP(m, "licm_ldimm", "g", "entry"), "licm-ldimm-kept"),
    xaAirOptLicmStCheck(xaAirOptLicmStAtP(m, "licm_ldimm", "ln", "entry"), "licm-ldimm-next")
  ];
}

/**
 * Runs the LICM self-test: positive hoists land in the expected preheaders, every negative stays put, and the
 * transformed module passes the privileged AIR verifier. Returns nil on success or a list of failing check names.
 */
export function xaAirOptLicmSelftest(): unknown {
  const r = xaAirOptLicmStMod();
  if ((r === null)) {
    return ["licm-parse"];
  } else {
    const m = nth(0n, r);
    const entryFn = xaAirOptLicmStFindFn(m, "licm_entry");
    const checks = [
      xaAirOptLicmStCheck(nth(1n, r), "licm-fixture-verify"),
      xaAirOptLicmStCheck(nth(2n, r), "licm-out-verify"),
      xaAirOptLicmStCheck(xaAirOptLicmStAtP(m, "licm_simple", "kk", "entry"), "licm-simple-kk"),
      xaAirOptLicmStCheck(xaAirOptLicmStAtP(m, "licm_simple", "t1", "entry"), "licm-simple-t1"),
      xaAirOptLicmStCheck(xaAirOptLicmStAtP(m, "licm_simple", "q5", "entry"), "licm-simple-div5"),
      xaAirOptLicmStCheck(xaAirOptLicmStAtP(m, "licm_simple", "c", "hdr"), "licm-simple-b1-stays"),
      xaAirOptLicmStCheck(xaAirOptLicmStAtP(m, "licm_simple", "i2", "body"), "licm-simple-iv-stays"),
      xaAirOptLicmStCheck(xaAirOptLicmStAtP(m, "licm_entry", "a3", null), "licm-entry-a3"),
      xaAirOptLicmStCheck((
        al_bool((!(entryFn === null))) &&
        al_bool((!(al_equal(xaAirBlkName(al_vec_ref(xaAirFnBlocks(entryFn), 0n)), "entry"))))
      ), "licm-entry-preheader"),
      xaAirOptLicmStCheck(xaAirOptLicmStAtP(m, "licm_nested", "kk", "entry"), "licm-nested-outer"),
      xaAirOptLicmStCheck(xaAirOptLicmStAtP(m, "licm_nested", "ik", "opre"), "licm-nested-inner"),
      xaAirOptLicmStCheck(xaAirOptLicmStAtP(m, "licm_load", "ln", "entry"), "licm-load-hdr"),
      xaAirOptLicmStCheck(xaAirOptLicmStAtP(m, "licm_load", "q", "entry"), "licm-ptr-add"),
      xaAirOptLicmStCheck(xaAirOptLicmStAtP(m, "licm_load", "w", "body"), "licm-load-body-stays"),
      xaAirOptLicmStCheck(xaAirOptLicmStAtP(m, "licm_div", "qd", "dv"), "licm-div-guarded"),
      xaAirOptLicmStCheck(xaAirOptLicmStAtP(m, "licm_div", "q0", "dv"), "licm-div-zero"),
      xaAirOptLicmStCheck(xaAirOptLicmStAtP(m, "licm_store", "ln", "hdr"), "licm-load-store"),
      xaAirOptLicmStCheck(xaAirOptLicmStAtP(m, "licm_call", "ln", "hdr"), "licm-load-call"),
      xaAirOptLicmStCheck(xaAirOptLicmStAtP(m, "licm_call", "xm", "body"), "licm-gc-ptr-bits"),
      xaAirOptLicmStCheck(xaAirOptLicmStAtP(m, "licm_call", "fm", "entry"), "licm-gc-fix-bits"),
      xaAirOptLicmStCheck(xaAirOptLicmStAtP(m, "licm_nopre", "kk", "hdr"), "licm-no-preheader")
    ];
    return append(
      xaAirOptLicmStFails(append(
        checks,
        append(xaAirOptLicmStR2Checks(m), append(xaAirOptLicmStR3Checks(m), xaAirOptLicmStR4Checks(m)))
      ), null),
      append(xaAirOptLicmGvnSelftest(), xaAirOptLicmSinkSelftest())
    );
  }
}

/** True if every instruction in pure header `insts` is a single-dst trap-free scalar op safe to duplicate on entry. */
// local
function xaAirOptLHdrPureInstsP(insts: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const ds = xaAirInstDsts(ins);
    if ((pairp(ds) &&
      (tail(ds) === null) &&
      (al_equal(op, "l.val.bits") ||
        al_equal(op, "l.fix.word") ||
        al_equal(op, "h.const") ||
        al_equal(op, "l.add") ||
        al_equal(op, "l.sub") ||
        al_equal(op, "l.and") ||
        al_equal(op, "l.or") ||
        al_equal(op, "l.xor") ||
        al_equal(op, "l.shl") ||
        al_equal(op, "l.shr") ||
        al_equal(op, "l.sar") ||
        al_equal(op, "l.lt") ||
        al_equal(op, "l.le") ||
        al_equal(op, "l.gt") ||
        al_equal(op, "l.ge") ||
        al_equal(op, "l.eq") ||
        al_equal(op, "l.ne") ||
        al_equal(op, "l.ult") ||
        al_equal(op, "l.ule") ||
        al_equal(op, "l.ugt") ||
        al_equal(op, "l.uge")))) {
      return xaAirOptLHdrPureInstsP(insts, al_wrap((i + 1n)), n);
    } else {
      return null;
    }
  }
}

/** Clones pure header instructions with fresh SSA dst names and param/def substitution `sm`, returning `(vec . sm)`. */
// local
function xaAirOptLHdrCloneInsts(insts: unknown, i: unknown, n: unknown, dpfx: unknown, sm: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return cons(xaAirListToVec(reverse(acc)), sm);
  } else {
    const ins = al_vec_ref(insts, i);
    const d0 = head(xaAirInstDsts(ins));
    const onm = xaAirVDstName(d0);
    const nnm = (dpfx + al_str(i));
    const nargs = xaAirOptLFdSubstOps(xaAirInstArgs(ins), sm, null);
    const nins = xaAirMkInst(
      [[nnm, xaAirVDstType(d0)]],
      xaAirInstOp(ins),
      nargs,
      null,
      xaAirInstSrc(ins),
      xaAirInstAttrs(ins)
    );
    return xaAirOptLHdrCloneInsts(insts, al_wrap((i + 1n)), n, dpfx, mapPut(sm, onm, [sym("var"), nnm]), cons(nins, acc));
  }
}

/**
 * Checks if block `b-body` (with 0 params) ends with a Tier-1 sandbox guard `(tc.load sandbox == 2) -> trap`
 * preceded only by pure trap-free scalar ops (`xa-air-opt-l-hdr-pure-insts-p`).
 */
// local
function xaAirOptLHdrSbBodyP(blocks: unknown, blkidx: unknown, bBody: unknown): unknown {
  if (((bBody === null) || (bBody <= 0n))) {
    return null;
  } else {
    const blk = al_vec_ref(blocks, bBody);
    const insts = xaAirBlkInsts(blk);
    const ni = al_len(insts);
    const term = xaAirBlkTerm(blk);
    if (((!(xaAirBlkParams(blk) === null)) ||
      (ni < 2n) ||
      (ni > 8n) ||
      (term === null) ||
      (!(al_equal(al_str(xaAirTermOp(term)), "br"))) ||
      (!(al_truthy(xaAirOptLHdrPureInstsP(insts, 0n, al_wrap((ni - 2n)))))))) {
      return null;
    } else {
      const i0 = al_vec_ref(insts, al_wrap((ni - 2n)));
      const i1 = al_vec_ref(insts, al_wrap((ni - 1n)));
      const d0s = xaAirInstDsts(i0);
      const d1s = xaAirInstDsts(i1);
      const vsb = ((pairp(d0s) && (tail(d0s) === null)) ? xaAirVDstName(head(d0s)) : null);
      const veq = ((pairp(d1s) && (tail(d1s) === null)) ? xaAirVDstName(head(d1s)) : null);
      const ta = xaAirTermArgs(term);
      const c0 = nth(0n, ta);
      const bt = nth(1n, ta);
      const bf = nth(2n, ta);
      return (
        (!(vsb === null))
          ? (
            (!(veq === null))
              ? (
                al_truthy(xaAirOptLSbposTcSbP(al_str(xaAirInstOp(i0)), xaAirInstArgs(i0), xaAirInstAttrs(i0)))
                  ? (
                    al_equal(al_str(xaAirInstOp(i1)), "l.eq")
                      ? (
                        al_equal(xaAirOptLSbposVarImm(xaAirInstArgs(i1), 2n), vsb)
                          ? (
                            al_eq(xaAirVOpTag(c0), sym("var"))
                              ? (
                                al_equal(xaAirVOpArg1(c0), veq)
                                  ? (
                                    al_eq(xaAirVOpTag(bt), sym("blk-ref"))
                                      ? (
                                        al_eq(xaAirVOpTag(bf), sym("blk-ref"))
                                          ? xaAirOptLSbposIsSbtrapBlkP(blocks, (blkidx.get(xaAirVOpArg1(bt)) ?? null))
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
  }
}

/** True if `b-exit` is a 0-inst 0-param `(ret v)` block safe to clone onto the peeled 0-trip exit edge. */
// local
function xaAirOptLHdrSimpleRetP(blocks: unknown, bExit: unknown): unknown {
  if (((bExit === null) || (bExit <= 0n))) {
    return null;
  } else {
    const blk = al_vec_ref(blocks, bExit);
    const tm = xaAirBlkTerm(blk);
    return (
      al_bool((xaAirBlkParams(blk) === null)) &&
      (
        al_bool((al_len(xaAirBlkInsts(blk)) === 0n)) &&
        (
          al_bool((!(tm === null))) &&
          (al_equal(al_str(xaAirTermOp(tm)), "ret") && al_bool((xaListLen(xaAirTermArgs(tm)) === 1n)))
        )
      )
    );
  }
}

/**
 * W13B: 0-trip-safe 1-hop counted-loop sandbox peeling: when pure loop header `B_hdr` has mixed `sb=nil`/`sb=t`
 * preds and branches to a 0-inst `ret` exit vs a sandbox-checked loop body, peel `B_pre_hdr -> (ret | B_pre_sb -> B_hdr)`.
 */
export function xaAirOptLSbposTrySplitHdr(rpo: unknown, blocks: unknown, preds: unknown, inM: unknown, outM: unknown, blkidx: unknown, info: unknown, nb: unknown): unknown {
  if ((rpo === null)) {
    return null;
  } else {
    const b = head(rpo);
    const st = (inM.get(b) ?? null);
    const ps = (preds.get(b) ?? null);
    if (((b === 0n) ||
      (st === null) ||
      al_truthy(nth(0n, st)) ||
      al_eq(ps, sym("handler")) ||
      (!pairp(ps)) ||
      (!pairp(tail(ps))))) {
      return xaAirOptLSbposTrySplitHdr(tail(rpo), blocks, preds, inM, outM, blkidx, info, nb);
    } else {
      const blk = al_vec_ref(blocks, b);
      const bn = xaAirBlkName(blk);
      const insts = xaAirBlkInsts(blk);
      const ni = al_len(insts);
      const term = xaAirBlkTerm(blk);
      const hnm = ("__sbhdr_" + al_str(nb));
      const pnm = ("__sbpre_" + al_str(nb));
      const tnm = ("__sbtrp_" + al_str(nb));
      const enm = ("__sbex_" + al_str(nb));
      const hpfx = ("__sbh_" + al_str(nb) + "_");
      const ppfx = ("__sbp_" + al_str(nb) + "_");
      const dpfx = ("__sbd_" + al_str(nb) + "_");
      const vsb = ("__sbv_" + al_str(nb));
      const veq = ("__sbe_" + al_str(nb));
      if (((ni > 8n) ||
        (term === null) ||
        (!(al_equal(al_str(xaAirTermOp(term)), "br"))) ||
        blkidx.has(hnm) ||
        blkidx.has(pnm) ||
        blkidx.has(tnm) ||
        blkidx.has(enm) ||
        al_truthy(xaAirOptLSbposSsaClashP(blocks, 0n, nb, hpfx, al_len(hpfx), vsb, veq)) ||
        al_truthy(xaAirOptLSbposSsaClashP(blocks, 0n, nb, ppfx, al_len(ppfx), vsb, veq)) ||
        al_truthy(xaAirOptLSbposSsaClashP(blocks, 0n, nb, dpfx, al_len(dpfx), vsb, veq)) ||
        (!(al_truthy(xaAirOptLHdrPureInstsP(insts, 0n, ni)))) ||
        (xaAirOptLSbposPredSbMix(ps, b, blocks, outM, blkidx, info, null, null) === null))) {
        return xaAirOptLSbposTrySplitHdr(tail(rpo), blocks, preds, inM, outM, blkidx, info, nb);
      } else {
        const ta = xaAirTermArgs(term);
        const cOp = nth(0n, ta);
        const btOp = nth(1n, ta);
        const bfOp = nth(2n, ta);
        const bt = (al_eq(xaAirVOpTag(btOp), sym("blk-ref")) ? (blkidx.get(xaAirVOpArg1(btOp)) ?? null) : null);
        const bf = (al_eq(xaAirVOpTag(bfOp), sym("blk-ref")) ? (blkidx.get(xaAirVOpArg1(bfOp)) ?? null) : null);
        const bodyT = (
          (!(al_equal(bt, b)))
            ? (
              (!(al_equal(bf, b)))
                ? (
                  (!(al_equal(bt, bf)))
                    ? (
                      (xaAirVOpArg2(btOp) === null)
                        ? (
                          (xaAirVOpArg2(bfOp) === null)
                            ? (al_truthy(xaAirOptLHdrSbBodyP(blocks, blkidx, bt)) ? xaAirOptLHdrSimpleRetP(blocks, bf) : null)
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
        const bodyF = (
          (!al_truthy(bodyT))
            ? (
              (!(al_equal(bt, b)))
                ? (
                  (!(al_equal(bf, b)))
                    ? (
                      (!(al_equal(bt, bf)))
                        ? (
                          (xaAirVOpArg2(btOp) === null)
                            ? (
                              (xaAirVOpArg2(bfOp) === null)
                                ? (al_truthy(xaAirOptLHdrSbBodyP(blocks, blkidx, bf)) ? xaAirOptLHdrSimpleRetP(blocks, bt) : null)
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
        if ((!(al_truthy(bodyT) || al_truthy(bodyF)))) {
          return xaAirOptLSbposTrySplitHdr(tail(rpo), blocks, preds, inM, outM, blkidx, info, nb);
        } else {
          const bEx = (al_truthy(bodyT) ? bf : bt);
          const bps = xaAirBlkParams(blk);
          const hp = xaAirOptLSbposMkPreParams(bps, hpfx, 0n, null, null);
          const pp = xaAirOptLSbposMkPreParams(bps, ppfx, 0n, null, null);
          const sm0 = xaAirOptLFdSubstMap(bps, tail(hp), new Map());
          const cl = xaAirOptLHdrCloneInsts(insts, 0n, ni, dpfx, sm0, null);
          const cPre = xaAirOptSubstOp(cOp, tail(cl));
          const exTm = xaAirBlkTerm(al_vec_ref(blocks, bEx));
          const exRet = xaAirOptSubstOp(head(xaAirTermArgs(exTm)), tail(cl));
          const refSb = [sym("blk-ref"), pnm, tail(hp)];
          const refEx = [sym("blk-ref"), enm, null];
          const bPhdr = xaAirMkBlk(
            nb,
            hnm,
            head(hp),
            head(cl),
            xaAirMkTerm(
              "br",
              [cPre, (al_truthy(bodyT) ? refSb : refEx), (al_truthy(bodyT) ? refEx : refSb)],
              null,
              null
            ),
            null
          );
          const bPsb = xaAirMkBlk(
            al_wrap((nb + 1n)),
            pnm,
            head(pp),
            xaAirListToVec(
              [
                xaAirMkInst(
                  [[vsb, "i64"]],
                  "l.tc.load",
                  [[sym("imm-type"), "i64"], [sym("imm-sym"), "sandbox"]],
                  null,
                  null,
                  null
                ),
                xaAirMkInst([[veq, "b1"]], "l.eq", [[sym("var"), vsb], [sym("imm-i"), 2n]], null, null, null)
              ]
            ),
            xaAirMkTerm(
              "br",
              [[sym("var"), veq], [sym("blk-ref"), tnm, null], [sym("blk-ref"), bn, tail(pp)]],
              null,
              null
            ),
            null
          );
          const bTrp = xaAirMkBlk(
            al_wrap((nb + 2n)),
            tnm,
            null,
            xaAirListToVec(null),
            xaAirMkTerm("trap", [[sym("imm-sym"), "cap"]], null, null),
            ["cold"]
          );
          const bPex = xaAirMkBlk(
            al_wrap((nb + 3n)),
            enm,
            null,
            xaAirListToVec(null),
            xaAirMkTerm("ret", [exRet], xaAirTermSrc(exTm), xaAirTermAttrs(exTm)),
            null
          );
          const bm0 = xaAirOptLSbposRedirPreds(ps, b, hnm, blocks, outM, blkidx, info, new Map());
          const merged = xaAirOptHMergeBlks(blocks, 0n, nb, bm0, null);
          return xaAirOptLAppendBlks(merged, 0n, nb, [bPhdr, bPsb, bTrp, bPex], null);
        }
      }
    }
  }
}

/** Return `(idx . ln)` when variable `cn` is defined as `(l.ult (var idx) (var ln))`, else nil. */
// local
function xaAirNiUltPair(cn: unknown, valtbl: unknown, blocks: unknown): unknown {
  const site = xaAirOptLicmSite(cn, valtbl, blocks);
  if (((site === null) || (nth(1n, site) === null))) {
    return null;
  } else {
    const ins = nth(1n, site);
    const as = xaAirInstArgs(ins);
    if ((al_equal(al_str(xaAirInstOp(ins)), "l.ult") &&
      pairp(as) &&
      pairp(tail(as)) &&
      (tail(tail(as)) === null) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")))) {
      return cons(xaAirVOpArg1(nth(0n, as)), xaAirVOpArg1(nth(1n, as)));
    } else {
      return null;
    }
  }
}

/** True when `v` is defined in `blk` as `(l.add (var a) (var b))` (either order). */
// local
function xaAirNiDefAddInP(v: unknown, a: unknown, b: unknown, blk: unknown): unknown {
  const insts = xaAirBlkInsts(blk);
  const n = al_len(insts);
  return xaAirNiDefAddLoop(insts, 0n, n, v, a, b);
}

// local
function xaAirNiDefAddLoop(insts: readonly unknown[], i: bigint, n: bigint, v: unknown, a: unknown, b: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(insts, i);
    const ds = xaAirInstDsts(ins);
    const as = xaAirInstArgs(ins);
    if ((pairp(ds) &&
      (tail(ds) === null) &&
      al_equal(xaAirVDstName(head(ds)), v) &&
      al_equal(al_str(xaAirInstOp(ins)), "l.add") &&
      pairp(as) &&
      pairp(tail(as)) &&
      (tail(tail(as)) === null) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_truthy((() => {
        const x = xaAirVOpArg1(nth(0n, as));
        const y = xaAirVOpArg1(nth(1n, as));
        return ((al_equal(x, a) && al_equal(y, b)) || (al_equal(x, b) && al_equal(y, a)));
      })()))) {
      return true;
    } else {
      return xaAirNiDefAddLoop(insts, al_wrap((i + 1n)), n, v, a, b);
    }
  }
}

/**
 * True when block `p1` contains ONLY `idx2 = l.add idx ln` and `c1 = l.ult idx2 ln` (zero side effects)
 * and ends with `br c1 (jnm idx2) oob` (`oob != jnm`).
 */
// local
function xaAirNiNegStepP(p1: unknown, idx: unknown, ln: unknown, jnm: unknown, valtbl: unknown, blocks: unknown): unknown {
  const tm = xaAirBlkTerm(p1);
  const insts = xaAirBlkInsts(p1);
  if (((tm === null) || (!(al_equal(al_str(xaAirTermOp(tm)), "br"))) || (!(al_len(insts) === 2n)))) {
    return null;
  } else {
    const as = xaAirTermArgs(tm);
    if (((!pairp(as)) ||
      (!pairp(tail(as))) ||
      (!pairp(tail(tail(as)))) ||
      (!(al_eq(xaAirVOpTag(nth(0n, as)), sym("var")))))) {
      return null;
    } else {
      const cn = xaAirVOpArg1(nth(0n, as));
      const up = xaAirNiUltPair(cn, valtbl, blocks);
      const tr = nth(1n, as);
      const fr = nth(2n, as);
      const ta = (al_eq(xaAirVOpTag(tr), sym("blk-ref")) ? xaAirVOpArg2(tr) : null);
      const i0 = al_vec_ref(insts, 0n);
      const i1 = al_vec_ref(insts, 1n);
      const d0 = (() => {
        const ds = xaAirInstDsts(i0);
        if ((pairp(ds) && (tail(ds) === null))) {
          return xaAirVDstName(head(ds));
        } else {
          return null;
        }
      })();
      const d1 = (() => {
        const ds = xaAirInstDsts(i1);
        if ((pairp(ds) && (tail(ds) === null))) {
          return xaAirVDstName(head(ds));
        } else {
          return null;
        }
      })();
      return (
        (!(up === null))
          ? (
            al_equal(tail(up), ln)
              ? (
                al_eq(xaAirVOpTag(tr), sym("blk-ref"))
                  ? (
                    al_equal(xaAirVOpArg1(tr), jnm)
                      ? (
                        pairp(ta)
                          ? (
                            (tail(ta) === null)
                              ? (
                                al_eq(xaAirVOpTag(head(ta)), sym("var"))
                                  ? (
                                    al_equal(xaAirVOpArg1(head(ta)), head(up))
                                      ? (
                                        al_eq(xaAirVOpTag(fr), sym("blk-ref"))
                                          ? (
                                            (!(al_equal(xaAirVOpArg1(fr), jnm)))
                                              ? (
                                                ((al_equal(d0, head(up)) && al_equal(d1, cn)) || (al_equal(d1, head(up)) && al_equal(d0, cn)))
                                                  ? xaAirNiDefAddInP(head(up), idx, ln, p1)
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
  }
}

/** Check if `(p0, p1)` forms a normalized-index join into `jblk` (`((jidx i64))`); returns `(list idx ln jidx)` or nil. */
// local
function xaAirNiTryJoinPair(p0Id: unknown, p1Id: unknown, jblk: unknown, predCnt: unknown, blocks: unknown, blkidx: unknown, valtbl: unknown): unknown {
  const p0 = al_vec_ref(blocks, p0Id);
  const p1 = al_vec_ref(blocks, p1Id);
  const tm0 = xaAirBlkTerm(p0);
  const jnm = xaAirBlkName(jblk);
  const p1nm = xaAirBlkName(p1);
  if (((tm0 === null) ||
    (!(al_equal(al_str(xaAirTermOp(tm0)), "br"))) ||
    (!(al_equal((predCnt.get(p1Id) ?? null), 1n))))) {
    return null;
  } else {
    const as = xaAirTermArgs(tm0);
    if (((!pairp(as)) ||
      (!pairp(tail(as))) ||
      (!pairp(tail(tail(as)))) ||
      (!(al_eq(xaAirVOpTag(nth(0n, as)), sym("var")))))) {
      return null;
    } else {
      const up = xaAirNiUltPair(xaAirVOpArg1(nth(0n, as)), valtbl, blocks);
      const tr = nth(1n, as);
      const fr = nth(2n, as);
      const ta = (al_eq(xaAirVOpTag(tr), sym("blk-ref")) ? xaAirVOpArg2(tr) : null);
      if (((!(up === null)) &&
        al_eq(xaAirVOpTag(tr), sym("blk-ref")) &&
        al_equal(xaAirVOpArg1(tr), jnm) &&
        pairp(ta) &&
        (tail(ta) === null) &&
        al_eq(xaAirVOpTag(head(ta)), sym("var")) &&
        al_equal(xaAirVOpArg1(head(ta)), head(up)) &&
        al_eq(xaAirVOpTag(fr), sym("blk-ref")) &&
        al_equal(xaAirVOpArg1(fr), p1nm) &&
        (xaAirVOpArg2(fr) === null) &&
        al_truthy(xaAirNiNegStepP(p1, head(up), tail(up), jnm, valtbl, blocks)))) {
        return [head(up), tail(up), xaAirVDstName(head(xaAirBlkParams(jblk)))];
      } else {
        return null;
      }
    }
  }
}

/** Scan all blocks for 2-pred normalized-index joins `bid -> (list idx ln jidx)`. */
// local
function xaAirNiScanJoins(blocks: readonly unknown[], b: bigint, nb: bigint, predsM: unknown, predCnt: unknown, blkidx: unknown, valtbl: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    const blk = al_vec_ref(blocks, b);
    const ps = xaAirBlkParams(blk);
    const pr = (
      (pairp(ps) &&
        (tail(ps) === null) &&
        al_equal(al_str(xaAirVDstType(head(ps))), "i64") &&
        al_equal((predCnt.get(b) ?? null), 2n))
        ? (predsM.get(b) ?? null)
        : null
    );
    const hit = (
      (pairp(pr) && pairp(tail(pr)) && (tail(tail(pr)) === null))
        ? (() => {
          const h0 = xaAirNiTryJoinPair(nth(0n, pr), nth(1n, pr), blk, predCnt, blocks, blkidx, valtbl);
          if ((!(h0 === null))) {
            return h0;
          } else {
            return xaAirNiTryJoinPair(nth(1n, pr), nth(0n, pr), blk, predCnt, blocks, blkidx, valtbl);
          }
        })()
        : null
    );
    return xaAirNiScanJoins(blocks, al_wrap((b + 1n)), nb, predsM, predCnt, blkidx, valtbl, ((hit === null) ? acc : mapPut(acc, b, hit)));
  }
}

/** Return `(sar-src)` when `v` is defined as `(l.sar (var x) (i 3))`, else nil. */
// local
function xaAirNiSar3Src(v: unknown, valtbl: unknown, blocks: unknown): unknown {
  const site = xaAirOptLicmSite(v, valtbl, blocks);
  if (((site === null) || (nth(1n, site) === null))) {
    return null;
  } else {
    const ins = nth(1n, site);
    const as = xaAirInstArgs(ins);
    if ((al_equal(al_str(xaAirInstOp(ins)), "l.sar") &&
      pairp(as) &&
      pairp(tail(as)) &&
      (tail(tail(as)) === null) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), 3n))) {
      return xaAirVOpArg1(nth(0n, as));
    } else {
      return null;
    }
  }
}

/** True when `v` of type `T` (`"i32"`) is mathematically guaranteed to fit signed `i32`. */
// local
function xaAirNiValFitsP(v: unknown, ty: unknown, valtbl: unknown, blocks: unknown): unknown {
  const site = xaAirOptLicmSite(v, valtbl, blocks);
  if (((site === null) || (nth(1n, site) === null))) {
    return null;
  } else {
    const ins = nth(1n, site);
    const as = xaAirInstArgs(ins);
    if ((!(al_equal(al_str(xaAirInstOp(ins)), "l.trunc") &&
      pairp(as) &&
      pairp(tail(as)) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var"))))) {
      return null;
    } else {
      const src = xaAirVOpArg1(nth(1n, as));
      const ss = xaAirOptLicmSite(src, valtbl, blocks);
      const sins = (pairp(ss) ? nth(1n, ss) : null);
      if ((sins === null)) {
        return null;
      } else {
        const sop = al_str(xaAirInstOp(sins));
        const sas = xaAirInstArgs(sins);
        if (al_equal(ty, "i32")) {
          return al_or(
            (
              al_equal(sop, "l.sext")
                ? (
                  pairp(sas)
                    ? (
                      pairp(tail(sas))
                        ? (
                          al_eq(xaAirVOpTag(nth(1n, sas)), sym("var"))
                            ? (() => {
                              const st = xaAirVValType(xaAirVOpArg1(nth(1n, sas)), valtbl);
                              return al_or(
                                xaAirVTypeIsP(st, "i32"),
                                () => al_or(xaAirVTypeIsP(st, "i16"), () => xaAirVTypeIsP(st, "i8"))
                              );
                            })()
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
                al_equal(sop, "l.zext")
                  ? (
                    pairp(sas)
                      ? (
                        pairp(tail(sas))
                          ? (
                            al_eq(xaAirVOpTag(nth(1n, sas)), sym("var"))
                              ? (() => {
                                const st = xaAirVValType(xaAirVOpArg1(nth(1n, sas)), valtbl);
                                return al_or(xaAirVTypeIsP(st, "i16"), () => xaAirVTypeIsP(st, "i8"));
                              })()
                              : null
                          )
                          : null
                      )
                      : null
                  )
                  : null
              ),
              () => (
                al_equal(sop, "l.sar")
                  ? (
                    pairp(sas)
                      ? (
                        pairp(tail(sas))
                          ? (
                            al_eq(xaAirVOpTag(nth(0n, sas)), sym("var"))
                              ? (
                                al_eq(xaAirVOpTag(nth(1n, sas)), sym("imm-i"))
                                  ? (
                                    al_equal(xaAirVOpArg1(nth(1n, sas)), 3n)
                                      ? (() => {
                                        const ms = xaAirOptLicmSite(xaAirVOpArg1(nth(0n, sas)), valtbl, blocks);
                                        const mi = (pairp(ms) ? nth(1n, ms) : null);
                                        return (
                                          (!(mi === null))
                                            ? (
                                              al_equal(al_str(xaAirInstOp(mi)), "l.and")
                                                ? (
                                                  pairp(xaAirInstArgs(mi))
                                                    ? (
                                                      pairp(tail(xaAirInstArgs(mi)))
                                                        ? (
                                                          al_eq(xaAirVOpTag(nth(1n, xaAirInstArgs(mi))), sym("imm-i"))
                                                            ? (() => {
                                                              const m = xaAirVOpArg1(nth(1n, xaAirInstArgs(mi)));
                                                              return (numberp(m) && (al_bool((!f64p(m))) && (al_bool((m >= 0n)) && al_bool((m <= 2147483640n)))));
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
            )
          );
        } else {
          return null;
        }
      }
    }
  }
}

/** Canonical source key for a truncated value `v` (used to verify `B_fast` and `ptw_cv` store the exact same value). */
// local
function xaAirNiTruncKey(v: unknown, valtbl: unknown, blocks: unknown): unknown {
  const site = xaAirOptLicmSite(v, valtbl, blocks);
  if (((site === null) || (nth(1n, site) === null))) {
    return ("v:" + v);
  } else {
    const ins = nth(1n, site);
    const as = xaAirInstArgs(ins);
    if ((al_equal(al_str(xaAirInstOp(ins)), "l.trunc") &&
      pairp(as) &&
      pairp(tail(as)) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")))) {
      const src = xaAirVOpArg1(nth(1n, as));
      const s3 = xaAirNiSar3Src(src, valtbl, blocks);
      if ((s3 === null)) {
        return ("t:" + src);
      } else {
        return ("s3:" + s3);
      }
    } else {
      return ("v:" + v);
    }
  }
}

/** Extract `(base . k)` if `v` is defined by `(l.add (var base) (imm-i k))`, else nil. */
// local
function xaAirNiAddk(v: unknown, valtbl: unknown, blocks: unknown): unknown {
  const site = xaAirOptLicmSite(v, valtbl, blocks);
  if (((site === null) || (nth(1n, site) === null))) {
    return null;
  } else {
    const ins = nth(1n, site);
    const as = xaAirInstArgs(ins);
    if ((al_equal(al_str(xaAirInstOp(ins)), "l.add") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")))) {
      return cons(xaAirVOpArg1(nth(0n, as)), xaAirVOpArg1(nth(1n, as)));
    } else {
      return null;
    }
  }
}

/** True when `ci` and `idx` denote the exact same i64 index expression (same var, same `sar3`, or same `l.add base k`). */
// local
function xaAirNiSameIdxP(ci: unknown, idx: unknown, valtbl: unknown, blocks: unknown): unknown {
  return (
    al_equal(ci, idx)
      ? true
      : al_or(
        (() => {
          const s1 = xaAirNiSar3Src(ci, valtbl, blocks);
          const s2 = xaAirNiSar3Src(idx, valtbl, blocks);
          return (al_bool((!(s1 === null))) && al_equal(s1, s2));
        })(),
        () => (() => {
          const a1 = xaAirNiAddk(ci, valtbl, blocks);
          const a2 = xaAirNiAddk(idx, valtbl, blocks);
          return (al_bool((!(a1 === null))) && al_equal(a1, a2));
        })()
      )
  );
}

/** Inspect `B_fast` for a single pure `l.storex` using `idx` (or `idx = base + k` folded into `disp = disp0 + k*sc`). */
// local
function xaAirNiFastStore(blk: unknown, idx: unknown, valtbl: unknown, blocks: unknown): unknown {
  const insts = xaAirBlkInsts(blk);
  const ak = xaAirNiAddk(idx, valtbl, blocks);
  return xaAirNiFastStoreLoop(insts, 0n, al_len(insts), idx, ak, null);
}

// local
function xaAirNiFastStoreLoop(insts: readonly unknown[], i: bigint, n: bigint, idx: unknown, ak: unknown, found: unknown): unknown {
  if ((i >= n)) {
    return found;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    if (al_equal(op, "l.storex")) {
      if (((!(found === null)) ||
        (!(xaListLen(as) === 6n)) ||
        (!(al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")))) ||
        (!(al_eq(xaAirVOpTag(nth(1n, as)), sym("var")))) ||
        (!(al_eq(xaAirVOpTag(nth(2n, as)), sym("var")))) ||
        (!(al_eq(xaAirVOpTag(nth(3n, as)), sym("imm-i")))) ||
        (!(al_eq(xaAirVOpTag(nth(4n, as)), sym("imm-i")))) ||
        (!(al_eq(xaAirVOpTag(nth(5n, as)), sym("var")))))) {
        return null;
      } else {
        const iv = xaAirVOpArg1(nth(2n, as));
        const sc = xaAirVOpArg1(nth(3n, as));
        const dp = xaAirVOpArg1(nth(4n, as));
        const ndp = (al_equal(iv, idx) ? dp : ((pairp(ak) && al_equal(iv, head(ak)) && numberp(sc) && numberp(dp) && numberp(tail(ak))) ? (dp - (tail(ak) * sc)) : null));
        if ((ndp === null)) {
          return null;
        } else {
          return xaAirNiFastStoreLoop(insts, al_wrap((i + 1n)), n, idx, ak, [
            i,
            al_str(xaAirVOpArg1(nth(0n, as))),
            xaAirVOpArg1(nth(1n, as)),
            sc,
            ndp,
            xaAirVOpArg1(nth(5n, as))
          ]);
        }
      }
    } else if ((al_equal(op, "l.sar") ||
      al_equal(op, "l.trunc") ||
      al_equal(op, "l.and") ||
      al_equal(op, "l.val.bits"))) {
      if (al_truthy(xaAirNiOpsHasVarP(as, idx))) {
        return null;
      } else {
        return xaAirNiFastStoreLoop(insts, al_wrap((i + 1n)), n, idx, ak, found);
      }
    } else {
      return null;
    }
  }
}

// local
function xaAirNiOpsHasVarP(as: unknown, v: unknown): unknown {
  if ((as === null)) {
    return null;
  } else if ((al_eq(xaAirVOpTag(head(as)), sym("var")) && al_equal(xaAirVOpArg1(head(as)), v))) {
    return true;
  } else {
    return xaAirNiOpsHasVarP(tail(as), v);
  }
}

/** Verify `ptw_st` matches `B_fast`'s `(ty base sc disp val)` store and exact same terminator. */
// local
function xaAirNiCheckPtwSt(stBlk: unknown, biNm: unknown, fInfo: unknown, fTerm: unknown, valtbl: unknown, blocks: unknown): unknown {
  const insts = xaAirBlkInsts(stBlk);
  const tm = xaAirBlkTerm(stBlk);
  return (
    (al_len(insts) === 1n)
      ? (
        (!(tm === null))
          ? (
            (!(fTerm === null))
              ? (
                al_equal(al_str(xaAirTermOp(tm)), al_str(xaAirTermOp(fTerm)))
                  ? (
                    al_equal(xaAirTermArgs(tm), xaAirTermArgs(fTerm))
                      ? (() => {
                        const ins = al_vec_ref(insts, 0n);
                        const as = xaAirInstArgs(ins);
                        return (
                          al_equal(al_str(xaAirInstOp(ins)), "l.storex") &&
                          (
                            al_bool((xaListLen(as) === 6n)) &&
                            (
                              al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
                              (
                                al_equal(al_str(xaAirVOpArg1(nth(0n, as))), nth(1n, fInfo)) &&
                                (
                                  al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
                                  (
                                    al_equal(xaAirVOpArg1(nth(1n, as)), nth(2n, fInfo)) &&
                                    (
                                      al_eq(xaAirVOpTag(nth(2n, as)), sym("var")) &&
                                      (
                                        al_equal(xaAirVOpArg1(nth(2n, as)), biNm) &&
                                        (
                                          al_eq(xaAirVOpTag(nth(3n, as)), sym("imm-i")) &&
                                          (
                                            al_equal(xaAirVOpArg1(nth(3n, as)), nth(3n, fInfo)) &&
                                            (
                                              al_eq(xaAirVOpTag(nth(4n, as)), sym("imm-i")) &&
                                              (
                                                al_equal(xaAirVOpArg1(nth(4n, as)), nth(4n, fInfo)) &&
                                                (
                                                  al_eq(xaAirVOpTag(nth(5n, as)), sym("var")) &&
                                                  al_equal(xaAirNiTruncKey(xaAirVOpArg1(nth(5n, as)), valtbl, blocks), xaAirNiTruncKey(nth(5n, fInfo), valtbl, blocks))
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
              )
              : null
          )
          : null
      )
      : null
  );
}

/** True when every instruction in `blk` is strictly pure (zero memory/call/trap side effects). */
// local
function xaAirNiBlkPureP(blk: unknown): unknown {
  const insts = xaAirBlkInsts(blk);
  return xaAirNiBlkPureLoop(insts, 0n, al_len(insts));
}

// local
function xaAirNiBlkPureLoop(insts: readonly unknown[], i: bigint, n: bigint): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const op = al_str(xaAirInstOp(al_vec_ref(insts, i)));
    if ((al_equal(op, "l.sar") ||
      al_equal(op, "l.ult") ||
      al_equal(op, "l.lt") ||
      al_equal(op, "l.add") ||
      al_equal(op, "l.val.bits") ||
      al_equal(op, "l.trunc") ||
      al_equal(op, "l.sext") ||
      al_equal(op, "l.zext") ||
      al_equal(op, "l.eq"))) {
      return xaAirNiBlkPureLoop(insts, al_wrap((i + 1n)), n);
    } else {
      return null;
    }
  }
}

/** True when `ng-blk`'s branch condition `cn` is literally `(l.lt (var ci) (i 0))`. */
// local
function xaAirNiLt0P(cn: unknown, ci: unknown, valtbl: unknown, blocks: unknown): unknown {
  const site = xaAirOptLicmSite(cn, valtbl, blocks);
  if (((site === null) || (nth(1n, site) === null))) {
    return null;
  } else {
    const ins = nth(1n, site);
    const as = xaAirInstArgs(ins);
    return (
      al_equal(al_str(xaAirInstOp(ins)), "l.lt") &&
      (
        al_bool((xaListLen(as) === 2n)) &&
        (
          al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
          (
            al_equal(xaAirVOpArg1(nth(0n, as)), ci) &&
            (al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) && al_equal(xaAirVOpArg1(nth(1n, as)), 0n))
          )
        )
      )
    );
  }
}

/**
 * True when `cv-blk`'s branch condition `cn` is literally `(l.eq sx iv)` where `sx = (l.sext i64 tr)` and
 * `tr = (l.trunc i32 iv)` (exact i32 roundtrip range check on the stored value `st-val`).
 */
// local
function xaAirNiI32RokP(cn: unknown, stVal: unknown, valtbl: unknown, blocks: unknown): unknown {
  const site = xaAirOptLicmSite(cn, valtbl, blocks);
  if (((site === null) || (nth(1n, site) === null))) {
    return null;
  } else {
    const ins = nth(1n, site);
    const as = xaAirInstArgs(ins);
    if ((!(al_equal(al_str(xaAirInstOp(ins)), "l.eq") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var"))))) {
      return null;
    } else {
      const v0 = xaAirVOpArg1(nth(0n, as));
      const v1 = xaAirVOpArg1(nth(1n, as));
      const s0 = xaAirOptLicmSite(v0, valtbl, blocks);
      const i0 = (pairp(s0) ? nth(1n, s0) : null);
      const s1 = xaAirOptLicmSite(v1, valtbl, blocks);
      const i1 = (pairp(s1) ? nth(1n, s1) : null);
      const sxi = (((!(i0 === null)) && al_equal(al_str(xaAirInstOp(i0)), "l.sext")) ? cons(i0, v1) : (((!(i1 === null)) && al_equal(al_str(xaAirInstOp(i1)), "l.sext")) ? cons(i1, v0) : null));
      const sxAs = ((sxi === null) ? null : xaAirInstArgs(head(sxi)));
      const trNm = (
        (pairp(sxAs) && pairp(tail(sxAs)) && al_eq(xaAirVOpTag(nth(1n, sxAs)), sym("var")))
          ? xaAirVOpArg1(nth(1n, sxAs))
          : null
      );
      const ts = ((trNm === null) ? null : xaAirOptLicmSite(trNm, valtbl, blocks));
      const ti = (pairp(ts) ? nth(1n, ts) : null);
      const tas = ((ti === null) ? null : xaAirInstArgs(ti));
      return (
        al_bool((!(trNm === null))) &&
        (
          al_equal(trNm, stVal) &&
          (
            al_bool((!(ti === null))) &&
            (
              al_equal(al_str(xaAirInstOp(ti)), "l.trunc") &&
              (
                al_bool((xaListLen(tas) === 2n)) &&
                (
                  al_eq(xaAirVOpTag(nth(1n, tas)), sym("var")) &&
                  al_equal(xaAirVOpArg1(nth(1n, tas)), tail(sxi))
                )
              )
            )
          )
        )
      );
    }
  }
}

/** Verify `ptw_neg -> ptw_ng2 -> ptw_cv -> ptw_st` tail matches `B_fast` (shared by 2-hop `B_cold` and direct `ptw_neg`). */
// local
function xaAirNiPtwNegTailOkP(ngBlk: unknown, ci: unknown, ln: unknown, cvId0: unknown, fInfo: unknown, fTerm: unknown, blocks: unknown, blkidx: unknown, valtbl: unknown): unknown {
  const ngTm = xaAirBlkTerm(ngBlk);
  const ngAs = ((ngTm === null) ? null : xaAirTermArgs(ngTm));
  const ng2Id = (
    (al_truthy(xaAirNiBlkPureP(ngBlk)) &&
      (!(ngTm === null)) &&
      al_equal(al_str(xaAirTermOp(ngTm)), "br") &&
      pairp(ngAs) &&
      pairp(tail(ngAs)) &&
      al_eq(xaAirVOpTag(nth(0n, ngAs)), sym("var")) &&
      al_truthy(xaAirNiLt0P(xaAirVOpArg1(nth(0n, ngAs)), ci, valtbl, blocks)) &&
      al_eq(xaAirVOpTag(nth(1n, ngAs)), sym("blk-ref")))
      ? (blkidx.get(xaAirVOpArg1(nth(1n, ngAs))) ?? null)
      : null
  );
  const ng2Blk = ((ng2Id === null) ? null : al_vec_ref(blocks, ng2Id));
  const ng2Tm = ((ng2Blk === null) ? null : xaAirBlkTerm(ng2Blk));
  const ng2As = ((ng2Tm === null) ? null : xaAirTermArgs(ng2Tm));
  const cvId = ((!(cvId0 === null)) ? cvId0 : (((!(ng2Tm === null)) &&
    al_equal(al_str(xaAirTermOp(ng2Tm)), "br") &&
    pairp(ng2As) &&
    pairp(tail(ng2As)) &&
    al_eq(xaAirVOpTag(nth(1n, ng2As)), sym("blk-ref"))) ? (blkidx.get(xaAirVOpArg1(nth(1n, ng2As))) ?? null) : null));
  if (((ng2Blk === null) || (cvId === null))) {
    return null;
  } else {
    const cvBlk = al_vec_ref(blocks, cvId);
    const cvPs = xaAirBlkParams(cvBlk);
    const biNm = ((pairp(cvPs) && (tail(cvPs) === null)) ? xaAirVDstName(head(cvPs)) : null);
    const cvTm = xaAirBlkTerm(cvBlk);
    const cvOp = ((cvTm === null) ? "" : al_str(xaAirTermOp(cvTm)));
    const cvAs = ((cvTm === null) ? null : xaAirTermArgs(cvTm));
    const stId = ((al_equal(cvOp, "br") &&
      pairp(cvAs) &&
      pairp(tail(cvAs)) &&
      al_eq(xaAirVOpTag(nth(0n, cvAs)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, cvAs)), sym("blk-ref")) &&
      al_truthy(xaAirNiValFitsP(nth(5n, fInfo), nth(1n, fInfo), valtbl, blocks))) ? (blkidx.get(xaAirVOpArg1(nth(1n, cvAs))) ?? null) : ((al_equal(cvOp, "jump") && pairp(cvAs) && al_eq(xaAirVOpTag(nth(0n, cvAs)), sym("blk-ref"))) ? (blkidx.get(xaAirVOpArg1(nth(0n, cvAs))) ?? null) : null));
    const stBlk = ((stId === null) ? null : al_vec_ref(blocks, stId));
    return (
      (!(stBlk === null))
        ? (
          (!(biNm === null))
            ? (
              al_truthy(xaAirNiBlkPureP(cvBlk))
                ? (
                  al_truthy(xaAirNiNegStepP(ng2Blk, ci, ln, xaAirBlkName(cvBlk), valtbl, blocks))
                    ? (
                      al_truthy(xaAirNiCheckPtwSt(stBlk, biNm, fInfo, fTerm, valtbl, blocks))
                        ? (
                          al_equal(cvOp, "jump")
                            ? true
                            : (() => {
                              const stAs = xaAirInstArgs(al_vec_ref(xaAirBlkInsts(stBlk), 0n));
                              return xaAirNiI32RokP(xaAirVOpArg1(nth(0n, cvAs)), xaAirVOpArg1(nth(5n, stAs)), valtbl, blocks);
                            })()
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

/** Verify cold PTW fallback chain (`B_cold -> ptw_neg -> ...` OR direct `ptw_neg -> ...`) is strictly pure & matches `B_fast`. */
// local
function xaAirNiPtwColdOkP(cBlk: unknown, idx: unknown, ln: unknown, fInfo: unknown, fTerm: unknown, blocks: unknown, blkidx: unknown, valtbl: unknown): unknown {
  const tm = xaAirBlkTerm(cBlk);
  if (((tm === null) ||
    (!(al_equal(al_str(xaAirTermOp(tm)), "br"))) ||
    (!al_truthy(xaAirNiBlkPureP(cBlk))))) {
    return null;
  } else {
    const as = xaAirTermArgs(tm);
    if (((!pairp(as)) ||
      (!pairp(tail(as))) ||
      (!pairp(tail(tail(as)))) ||
      (!(al_eq(xaAirVOpTag(nth(0n, as)), sym("var")))))) {
      return null;
    } else {
      const cn = xaAirVOpArg1(nth(0n, as));
      const up = xaAirNiUltPair(cn, valtbl, blocks);
      if (((!(up === null)) &&
        al_equal(tail(up), ln) &&
        al_truthy(xaAirNiSameIdxP(head(up), idx, valtbl, blocks)) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("blk-ref")) &&
        al_eq(xaAirVOpTag(nth(2n, as)), sym("blk-ref")))) {
        const cvId = (blkidx.get(xaAirVOpArg1(nth(1n, as))) ?? null);
        const ngId = (blkidx.get(xaAirVOpArg1(nth(2n, as))) ?? null);
        return (
          (!(cvId === null))
            ? (
              (!(ngId === null))
                ? xaAirNiPtwNegTailOkP(al_vec_ref(blocks, ngId), head(up), ln, cvId, fInfo, fTerm, blocks, blkidx, valtbl)
                : null
            )
            : null
        );
      } else if (al_truthy(xaAirNiLt0P(cn, idx, valtbl, blocks))) {
        return xaAirNiPtwNegTailOkP(cBlk, idx, ln, null, fInfo, fTerm, blocks, blkidx, valtbl);
      } else {
        return null;
      }
    }
  }
}

/** Rewrite index (and canonical `disp`) of `l.storex` at `si` in `blk` to `jidx`. */
// local
function xaAirNiRwFastBlk(blk: unknown, si: bigint, jidx: unknown, disp: unknown): unknown {
  const insts = xaAirBlkInsts(blk);
  const ins = al_vec_ref(insts, si);
  const as = xaAirInstArgs(ins);
  const nas = [nth(0n, as), nth(1n, as), [sym("var"), jidx], nth(3n, as), [sym("imm-i"), disp], nth(5n, as)];
  const nins = xaAirMkInst(null, "l.storex", nas, xaAirInstFacts(ins), xaAirInstSrc(ins), xaAirInstAttrs(ins));
  const ninsts = xaAirListToVec(xaAirNiVecSetList(insts, 0n, al_len(insts), si, nins, null));
  return xaAirMkBlk(
    xaAirBlkId(blk),
    xaAirBlkName(blk),
    xaAirBlkParams(blk),
    ninsts,
    xaAirBlkTerm(blk),
    xaAirBlkAttrs(blk)
  );
}

// local
function xaAirNiVecSetList(v: readonly unknown[], i: bigint, n: bigint, si: bigint, nv: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    return xaAirNiVecSetList(v, al_wrap((i + 1n)), n, si, nv, cons(((i === si) ? nv : al_vec_ref(v, i)), acc));
  }
}

/** RPO dominator walk rewriting dominated `*-vec-ref` diamonds and `*-vec-set` fast+ptw_neg pairs. */
// local
function xaAirNiRpo(rpo: unknown, blocks: unknown, blkidx: unknown, predCnt: unknown, idom: unknown, valtbl: unknown, joinM: unknown, envM: unknown, edits: unknown): unknown {
  if ((rpo === null)) {
    return edits;
  } else {
    const b = head(rpo);
    const blk = (edits.has(b) ? (edits.get(b) ?? null) : al_vec_ref(blocks, b));
    const id = ((b > 0n) ? (idom.get(b) ?? null) : null);
    const env0 = (
      (id === null)
        ? new Map()
        : (() => {
          const ev = (envM.get(id) ?? null);
          if ((ev === null)) {
            return new Map();
          } else {
            return ev;
          }
        })()
    );
    const jh = (joinM.get(b) ?? null);
    const env = (
      (jh === null)
        ? env0
        : mapPut(env0, (numberToString(al_len(nth(0n, jh))) + ":" + nth(0n, jh) + ":" + nth(1n, jh)), nth(2n, jh))
    );
    const tm = xaAirBlkTerm(blk);
    const nedits = (
      ((al_len(env) === 0n) || (tm === null) || (!(al_equal(al_str(xaAirTermOp(tm)), "br"))))
        ? edits
        : (() => {
          const as = xaAirTermArgs(tm);
          if (((!pairp(as)) ||
            (!pairp(tail(as))) ||
            (!pairp(tail(tail(as)))) ||
            (!(al_eq(xaAirVOpTag(nth(0n, as)), sym("var")))))) {
            return edits;
          } else {
            const up = xaAirNiUltPair(xaAirVOpArg1(nth(0n, as)), valtbl, blocks);
            const jidx = (
              (up === null)
                ? null
                : (env.get((numberToString(al_len(head(up))) + ":" + head(up) + ":" + tail(up))) ?? null)
            );
            const tr = nth(1n, as);
            const fr = nth(2n, as);
            if ((jidx === null)) {
              return edits;
            } else if ((al_eq(xaAirVOpTag(tr), sym("blk-ref")) &&
              al_eq(xaAirVOpTag(fr), sym("blk-ref")) &&
              (xaAirVOpArg2(fr) === null) &&
              al_truthy((() => {
                const ta = xaAirVOpArg2(tr);
                const fid = (blkidx.get(xaAirVOpArg1(fr)) ?? null);
                return (
                  pairp(ta)
                    ? (
                      (tail(ta) === null)
                        ? (
                          al_eq(xaAirVOpTag(head(ta)), sym("var"))
                            ? (
                              al_equal(xaAirVOpArg1(head(ta)), head(up))
                                ? (
                                  (!(fid === null))
                                    ? (
                                      al_equal((predCnt.get(fid) ?? null), 1n)
                                        ? xaAirNiNegStepP(al_vec_ref(blocks, fid), head(up), tail(up), xaAirVOpArg1(tr), valtbl, blocks)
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
              const nt = xaAirMkTerm(
                "jump",
                [[sym("blk-ref"), xaAirVOpArg1(tr), [[sym("var"), jidx]]]],
                xaAirTermSrc(tm),
                xaAirTermAttrs(tm)
              );
              return mapPut(edits, b, xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), xaAirBlkInsts(blk), nt, xaAirBlkAttrs(blk)));
            } else if ((al_eq(xaAirVOpTag(tr), sym("blk-ref")) &&
              (xaAirVOpArg2(tr) === null) &&
              al_eq(xaAirVOpTag(fr), sym("blk-ref")) &&
              (xaAirVOpArg2(fr) === null))) {
              const tid = (blkidx.get(xaAirVOpArg1(tr)) ?? null);
              const fid = (blkidx.get(xaAirVOpArg1(fr)) ?? null);
              const fblk = (
                ((!(tid === null)) && al_equal((predCnt.get(tid) ?? null), 1n) && (!edits.has(tid)))
                  ? al_vec_ref(blocks, tid)
                  : null
              );
              const cblk = (
                ((!(fid === null)) && al_equal((predCnt.get(fid) ?? null), 1n))
                  ? al_vec_ref(blocks, fid)
                  : null
              );
              const finfo = (
                ((!(fblk === null)) && (!(cblk === null)))
                  ? xaAirNiFastStore(fblk, head(up), valtbl, blocks)
                  : null
              );
              if (((!(finfo === null)) &&
                al_truthy(xaAirNiPtwColdOkP(cblk, head(up), tail(up), finfo, xaAirBlkTerm(fblk), blocks, blkidx, valtbl)))) {
                const nt = xaAirMkTerm(
                  "jump",
                  [[sym("blk-ref"), xaAirVOpArg1(tr), null]],
                  xaAirTermSrc(tm),
                  xaAirTermAttrs(tm)
                );
                return mapPut(mapPut(edits, tid, xaAirNiRwFastBlk(fblk, nth(0n, finfo), jidx, nth(4n, finfo))), b, xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), xaAirBlkInsts(blk), nt, xaAirBlkAttrs(blk)));
              } else {
                return edits;
              }
            } else {
              return edits;
            }
          }
        })()
    );
    return xaAirNiRpo(tail(rpo), blocks, blkidx, predCnt, idom, valtbl, joinM, mapPut(envM, b, env), nedits);
  }
}

/** Public entry: Normalized-index domination over `-O2` functions. */
export function xaAirOptLNormIdxFn(fn: unknown): unknown {
  const attrs = xaAirFnAttrs(fn);
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  if (((nb < 4n) ||
    (!(al_truthy(xaAirVHasAttrP(attrs, "loop-opt")) ||
      al_truthy(xaAirVHasAttrP(attrs, "no-tc")) ||
      al_truthy(xaAirVHasAttrP(attrs, "noguard")))))) {
    return fn;
  } else {
    const blkidx = xaAirFnBlkidx(fn);
    const valtbl = xaAirFnValtbl(fn);
    const pri = xaAirOptBlksPri(blocks, blkidx);
    const predsM = nth(0n, pri);
    const rpo = nth(1n, pri);
    const idom = nth(2n, pri);
    const predCnt = xaAirOptLDpPredCounts(blocks, 0n, nb, blkidx, new Map());
    const joinM = xaAirNiScanJoins(blocks, 0n, nb, predsM, predCnt, blkidx, valtbl, new Map());
    if ((al_len(joinM) === 0n)) {
      return fn;
    } else {
      const edits = xaAirNiRpo(rpo, blocks, blkidx, predCnt, idom, valtbl, joinM, new Map(), new Map());
      if ((al_len(edits) === 0n)) {
        return fn;
      } else {
        return xaAirOptLCfgDce(xaAirOptRebuildFnBi(fn, xaAirOptHMergeBlks(blocks, 0n, nb, edits, null), blkidx));
      }
    }
  }
}

/** Stamp `"fix"` onto any `val` param whose closed-world KD seed is a singleton tagged-fixnum constant `(w . w)` with `(w & 7) == 0`. */
// local
function xaAirOptKdStampFixPs(ps: unknown, tup: unknown, acc: unknown, chg: unknown): unknown {
  if (((ps === null) || (tup === null))) {
    return cons(reverse(acc), chg);
  } else {
    const p = head(ps);
    const iv = head(tup);
    const fs = xaAirVParamFacts(p);
    const addP = (
      pairp(iv) &&
      (
        al_equal(al_str(xaAirVParamType(p)), "val") &&
        (
          al_bool((head(iv) === tail(iv))) &&
          (
            al_bool((xaAirOptKbAnd(head(iv), 7n) === 0n)) &&
            al_bool((!(al_truthy(xaAirVHasFactP(fs, "fix")))))
          )
        )
      )
    );
    const np = (al_truthy(addP) ? [xaAirVParamName(p), xaAirVParamType(p), cons("fix", fs)] : p);
    return xaAirOptKdStampFixPs(tail(ps), tail(tup), cons(np, acc), (al_truthy(chg) ? chg : addP));
  }
}

/** Sync proven singleton-fixnum KD entry seeds onto `fn` and entry-block params when entry has no internal predecessors. */
export function xaAirOptKdStampFixFn(fn: unknown, tup: unknown): unknown {
  const blks = xaAirFnBlocks(fn);
  const nb = al_len(blks);
  if (((nb === 0n) || al_truthy(xaAirOptHInlineEntryHasPredP(blks, 0n, nb, xaAirFnBlkidx(fn))))) {
    return fn;
  } else {
    const b0 = al_vec_ref(blks, 0n);
    const fp = xaAirOptKdStampFixPs(xaAirFnParams(fn), tup, null, null);
    const bp = xaAirOptKdStampFixPs(xaAirBlkParams(b0), tup, null, null);
    if (((!al_truthy(tail(fp))) && (!al_truthy(tail(bp))))) {
      return fn;
    } else {
      const nb0 = xaAirMkBlk(0n, xaAirBlkName(b0), head(bp), xaAirBlkInsts(b0), xaAirBlkTerm(b0), xaAirBlkAttrs(b0));
      const nblks = xaAirOptHMergeBlks(blks, 0n, nb, mapPut(new Map(), 0n, nb0), null);
      const fn1 = xaAirMkFn(
        xaAirFnName(fn),
        head(fp),
        xaAirFnRets(fn),
        xaAirFnEffects(fn),
        xaAirFnCaps(fn),
        nblks,
        new Map(),
        null,
        new Map(),
        xaAirFnAttrs(fn)
      );
      return xaAirOptRebuildFn(fn1, nblks);
    }
  }
}

