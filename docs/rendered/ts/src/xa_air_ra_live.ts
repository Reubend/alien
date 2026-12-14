// [Alien pure view (ts) | 234 fns, 0 structs | 0 effectful]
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

/** Extracts all vreg IDs from a MIR operand list for per-block use/def scanning. */
export function xaAirRaLivOpndsVids(opnds: unknown, acc: unknown): unknown {
  if ((opnds === null)) {
    return acc;
  } else {
    return xaAirRaLivOpndsVids(tail(opnds), cons(al_vec_ref(head(opnds), 1n), acc));
  }
}

/** Records upward-exposed uses directly from MIR use operands without allocating an intermediate vid list. */
export function xaAirRaLivScanUseOpnds(opnds: unknown, defM: unknown, useM: unknown, useAcc: unknown): unknown {
  if ((opnds === null)) {
    return cons(useM, useAcc);
  } else {
    const v = al_vec_ref(head(opnds), 1n);
    if (((!defM.has(v)) && (!useM.has(v)))) {
      return xaAirRaLivScanUseOpnds(tail(opnds), defM, mapPut(useM, v, true), cons(v, useAcc));
    } else {
      return xaAirRaLivScanUseOpnds(tail(opnds), defM, useM, useAcc);
    }
  }
}

/** Records block definitions directly from MIR def operands without allocating an intermediate vid list. */
export function xaAirRaLivScanDefOpnds(opnds: unknown, defM: unknown, defAcc: unknown): unknown {
  if ((opnds === null)) {
    return cons(defM, defAcc);
  } else {
    const v = al_vec_ref(head(opnds), 1n);
    if ((!defM.has(v))) {
      return xaAirRaLivScanDefOpnds(tail(opnds), mapPut(defM, v, true), cons(v, defAcc));
    } else {
      return xaAirRaLivScanDefOpnds(tail(opnds), defM, defAcc);
    }
  }
}

/** Computes a block's sorted `(use-set . def-set)` summary by scanning its MIR instructions forward. */
export function xaAirRaLivBlkUdInsts(minsts: unknown, i: unknown, n: unknown, useM: unknown, defM: unknown, useAcc: unknown, defAcc: unknown): unknown {
  if ((i >= n)) {
    return cons(xaAirRaIsetFromList(useAcc), xaAirRaIsetFromList(defAcc));
  } else {
    const mi = al_vec_ref(minsts, i);
    const r1 = xaAirRaLivScanUseOpnds(al_vec_ref(mi, 1n), defM, useM, useAcc);
    const r2 = xaAirRaLivScanDefOpnds(al_vec_ref(mi, 2n), defM, defAcc);
    return xaAirRaLivBlkUdInsts(minsts, al_wrap((i + 1n)), n, head(r1), head(r2), tail(r1), tail(r2));
  }
}

/** Prepends the use operands of `opnds` not defined earlier in the block (`defs`, a plain list) to `acc`. */
export function xaAirRaLivSmallUses(opnds: unknown, defs: unknown, acc: unknown): unknown {
  if ((opnds === null)) {
    return acc;
  } else {
    const v = al_vec_ref(head(opnds), 1n);
    return xaAirRaLivSmallUses(tail(opnds), defs, (al_truthy(xaAirLDualHasIxP(v, defs)) ? acc : cons(v, acc)));
  }
}

/**
 * Small-block form of xa-air-ra-liv-blk-ud-insts with plain lists for the def set (a short block's linear membership
 * test beats map updates); the final sorted sets are identical.
 */
export function xaAirRaLivSmallUdInsts(minsts: unknown, i: unknown, n: unknown, useAcc: unknown, defAcc: unknown): unknown {
  if ((i >= n)) {
    return cons(xaAirRaIsetFromList(useAcc), xaAirRaIsetFromList(defAcc));
  } else {
    const mi = al_vec_ref(minsts, i);
    return xaAirRaLivSmallUdInsts(minsts, al_wrap((i + 1n)), n, xaAirRaLivSmallUses(al_vec_ref(mi, 1n), defAcc, useAcc), xaAirRaLivOpndsVids(al_vec_ref(mi, 2n), defAcc));
  }
}

/**
 * Bitset form of xa-air-ra-liv-scan-use-opnds over vreg ids `0..lim-1` (`use-s` / `def-s`: block sets, see
 * xa-air-ra-bset-has); returns `(use-s . use-acc)`, or nil at an operand id that is not a fixnum in range.
 */
export function xaAirRaLivBsScanUses(opnds: unknown, lim: unknown, defS: unknown, useS: unknown, useAcc: unknown): unknown {
  if ((opnds === null)) {
    return cons(useS, useAcc);
  } else {
    const v = al_vec_ref(head(opnds), 1n);
    if (((!numberp(v)) || (v < 0n) || (v >= lim))) {
      return null;
    } else if ((al_truthy(xaAirRaBsetHas(defS, v)) || al_truthy(xaAirRaBsetHas(useS, v)))) {
      return xaAirRaLivBsScanUses(tail(opnds), lim, defS, useS, useAcc);
    } else {
      return xaAirRaLivBsScanUses(tail(opnds), lim, defS, xaAirRaBsetAdd(useS, v), cons(v, useAcc));
    }
  }
}

/** Bitset form of xa-air-ra-liv-scan-def-opnds; returns `(def-s . def-acc)`, or nil at an out-of-range operand id. */
export function xaAirRaLivBsScanDefs(opnds: unknown, lim: unknown, defS: unknown, defAcc: unknown): unknown {
  if ((opnds === null)) {
    return cons(defS, defAcc);
  } else {
    const v = al_vec_ref(head(opnds), 1n);
    if (((!numberp(v)) || (v < 0n) || (v >= lim))) {
      return null;
    } else if (al_truthy(xaAirRaBsetHas(defS, v))) {
      return xaAirRaLivBsScanDefs(tail(opnds), lim, defS, defAcc);
    } else {
      return xaAirRaLivBsScanDefs(tail(opnds), lim, xaAirRaBsetAdd(defS, v), cons(v, defAcc));
    }
  }
}

/**
 * Bitset form of xa-air-ra-liv-blk-ud-insts (a set update copies lim/32 words instead of a map path); nil when an
 * operand id falls outside `0..lim-1`.
 */
export function xaAirRaLivBsUdInsts(minsts: unknown, i: unknown, n: unknown, lim: unknown, useS: unknown, defS: unknown, useAcc: unknown, defAcc: unknown): unknown {
  if ((i >= n)) {
    return cons(xaAirRaIsetFromList(useAcc), xaAirRaIsetFromList(defAcc));
  } else {
    const mi = al_vec_ref(minsts, i);
    const r1 = xaAirRaLivBsScanUses(al_vec_ref(mi, 1n), lim, defS, useS, useAcc);
    if ((r1 === null)) {
      return null;
    } else {
      const r2 = xaAirRaLivBsScanDefs(al_vec_ref(mi, 2n), lim, defS, defAcc);
      if ((r2 === null)) {
        return null;
      } else {
        return xaAirRaLivBsUdInsts(minsts, al_wrap((i + 1n)), n, lim, head(r1), head(r2), tail(r1), tail(r2));
      }
    }
  }
}

/**
 * A block's sorted `(use-set . def-set)`: lists for blocks of at most 12 instructions, beyond them block sets over the
 * vreg ids `0..lim-1` when `lim` is positive and every operand id is in range, else maps.
 */
export function xaAirRaLivBlkUd(minsts: unknown, lim: unknown): unknown {
  const n = al_len(minsts);
  if ((n <= 12n)) {
    return xaAirRaLivSmallUdInsts(minsts, 0n, n, null, null);
  } else {
    const r = (
      (lim > 0n)
        ? xaAirRaLivBsUdInsts(minsts, 0n, n, lim, xaAirRaBsetNew(lim), xaAirRaBsetNew(lim), null, null)
        : null
    );
    if ((r === null)) {
      return xaAirRaLivBlkUdInsts(minsts, 0n, n, new Map(), new Map(), null, null);
    } else {
      return r;
    }
  }
}

/** Collects source vreg IDs read by outgoing SSA edge copies on a single CFG edge. */
export function xaAirRaLivEcSrcs(pairs: unknown, acc: unknown): unknown {
  if ((pairs === null)) {
    return acc;
  } else {
    return xaAirRaLivEcSrcs(tail(pairs), cons(tail(head(pairs)), acc));
  }
}

/** Value of integer key `k` in association list `al`, or nil. */
export function xaAirRaAlistGetInt(k: unknown, al: unknown): unknown {
  if ((al === null)) {
    return null;
  } else if ((head(head(al)) === k)) {
    return tail(head(al));
  } else {
    return xaAirRaAlistGetInt(k, tail(al));
  }
}

/** Association list `al` with integer key `k` bound to `v` (an existing binding is replaced where it stands). */
export function xaAirRaAlistPutInt(k: unknown, v: unknown, al: unknown, acc: unknown): unknown {
  if ((al === null)) {
    return cons(cons(k, v), reverse(acc));
  } else if ((head(head(al)) === k)) {
    return xaRevPrepend(acc, cons(cons(k, v), tail(al)));
  } else {
    return xaAirRaAlistPutInt(k, v, tail(al), cons(head(al), acc));
  }
}

/**
 * Builds a per-successor association list of sorted edge-copy source vreg sets for a block (a block has few
 * successors, so a list beats a map).
 */
export function xaAirRaLivEcMapLoop(ecs: unknown, ecMap: unknown): unknown {
  if ((ecs === null)) {
    return ecMap;
  } else {
    const e = head(ecs);
    const sbid = nth(0n, e);
    const srcs = xaAirRaIsetFromList(xaAirRaLivEcSrcs(nth(1n, e), null));
    const prev = xaAirRaAlistGetInt(sbid, ecMap);
    const merged = ((prev === null) ? srcs : xaAirRaIsetUnion(prev, srcs));
    return xaAirRaLivEcMapLoop(tail(ecs), xaAirRaAlistPutInt(sbid, merged, ecMap, null));
  }
}

/** Total length of the successor lists of blocks `i..n-1`: an upper bound on the predecessor entries. */
export function xaAirRaLpNsucc(blks: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    return xaAirRaLpNsucc(blks, al_wrap((i + 1n)), n, al_wrap((acc + xaListLen(al_vec_ref(al_vec_ref(blks, i), 5n)))));
  }
}

/** Counts block `b1 - 1` once in `pv[s]` for each in-range successor `s` of `succs`. */
// local
/** @unique pv: !i64-vec, -> !i64-vec */
function xaAirRaLpCountSuccs(succs: unknown, b1: unknown, n: unknown, pv: bigint[]): bigint[] {
  if ((succs === null)) {
    return pv;
  } else {
    const s = head(succs);
    if (((s >= 0n) && (s < n) && (!(al_vec_ref(pv, al_wrap((n + s))) === b1)))) {
      return xaAirRaLpCountSuccs(tail(succs), b1, n, i64VecSet(i64VecSet(pv, s, al_wrap((al_vec_ref(pv, s) + 1n))), al_wrap((n + s)), b1));
    } else {
      return xaAirRaLpCountSuccs(tail(succs), b1, n, pv);
    }
  }
}

/** Predecessor counts from the successor lists of blocks `i..n-1`. */
// local
/** @unique pv: !i64-vec, -> !i64-vec */
function xaAirRaLpCount(blks: unknown, i: unknown, n: unknown, pv: bigint[]): bigint[] {
  if ((i >= n)) {
    return pv;
  } else {
    return xaAirRaLpCount(blks, al_wrap((i + 1n)), n, xaAirRaLpCountSuccs(al_vec_ref(al_vec_ref(blks, i), 5n), al_wrap((i + 1n)), n, pv));
  }
}

/** Replaces the counts of blocks `i..n-1` by their first entry index (`acc`: the running total), clearing the scratch. */
// local
/** @unique pv: !i64-vec, -> !i64-vec */
function xaAirRaLpStarts(pv: bigint[], i: unknown, n: unknown, acc: unknown): bigint[] {
  if ((i >= n)) {
    return pv;
  } else {
    const c = al_vec_ref(pv, i);
    return xaAirRaLpStarts(i64VecSet(i64VecSet(pv, i, acc), al_wrap((n + i)), 0n), al_wrap((i + 1n)), n, al_wrap((acc + c)));
  }
}

/** Appends block `b1 - 1` to the entries of each in-range successor `s` of `succs` (`pv[s]`: its next free entry). */
// local
/** @unique pv: !i64-vec, -> !i64-vec */
function xaAirRaLpFillSuccs(succs: unknown, b1: unknown, n: unknown, pv: bigint[]): bigint[] {
  if ((succs === null)) {
    return pv;
  } else {
    const s = head(succs);
    if (((s >= 0n) && (s < n) && (!(al_vec_ref(pv, al_wrap((n + s))) === b1)))) {
      const k = al_vec_ref(pv, s);
      return xaAirRaLpFillSuccs(tail(succs), b1, n, i64VecSet(
        i64VecSet(i64VecSet(pv, al_wrap((al_wrap((2n * n)) + k)), al_wrap((b1 - 1n))), s, al_wrap((k + 1n))),
        al_wrap((n + s)),
        b1
      ));
    } else {
      return xaAirRaLpFillSuccs(tail(succs), b1, n, pv);
    }
  }
}

/** Fills the predecessor entries from the successor lists of blocks `i..n-1`. */
// local
/** @unique pv: !i64-vec, -> !i64-vec */
function xaAirRaLpFill(blks: unknown, i: unknown, n: unknown, pv: bigint[]): bigint[] {
  if ((i >= n)) {
    return pv;
  } else {
    return xaAirRaLpFill(blks, al_wrap((i + 1n)), n, xaAirRaLpFillSuccs(al_vec_ref(al_vec_ref(blks, i), 5n), al_wrap((i + 1n)), n, pv));
  }
}

/**
 * Prepends `(s . b)` for each in-range successor `s` of `succs` (block `b`) not already listed earlier in `succs`
 * (`seen`: the successors emitted for `b` so far).
 */
export function xaAirRaLpEdgesSuccs(succs: unknown, b: unknown, n: unknown, seen: unknown, acc: unknown): unknown {
  if ((succs === null)) {
    return acc;
  } else {
    const s = head(succs);
    if (((s >= 0n) && (s < n) && (!(al_truthy(xaAirLDualHasIxP(s, seen)))))) {
      return xaAirRaLpEdgesSuccs(tail(succs), b, n, cons(s, seen), cons(cons(s, b), acc));
    } else {
      return xaAirRaLpEdgesSuccs(tail(succs), b, n, seen, acc);
    }
  }
}

/** The `(succ . pred)` CFG edges of blocks `i..n-1` in ascending predecessor order (reversed in `acc` until done). */
export function xaAirRaLpEdges(blks: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    return xaAirRaLpEdges(blks, al_wrap((i + 1n)), n, xaAirRaLpEdgesSuccs(al_vec_ref(al_vec_ref(blks, i), 5n), i, n, null, acc));
  }
}

/** Predecessors of the edges `es` (sorted by successor), in order, consed onto `tail`. */
export function xaAirRaLpDat(es: unknown, acc: unknown, tail_2: unknown): unknown {
  if ((es === null)) {
    return xaRevPrepend(acc, tail_2);
  } else {
    return xaAirRaLpDat(tail(es), cons(tail(head(es)), acc), tail_2);
  }
}

/**
 * Entry end offsets of blocks `s..n-1` from the edges `es` sorted by successor (`k`: the running end, `acc`: the reversed
 * ends so far), consed onto `tail`.
 */
export function xaAirRaLpEnds(es: unknown, s: unknown, n: unknown, k: unknown, acc: unknown, tail_2: unknown): unknown {
  if ((s >= n)) {
    return xaRevPrepend(acc, tail_2);
  } else if ((pairp(es) && (head(head(es)) === s))) {
    return xaAirRaLpEnds(tail(es), s, n, al_wrap((k + 1n)), acc, tail_2);
  } else {
    return xaAirRaLpEnds(es, al_wrap((s + 1n)), n, k, cons(k, acc), tail_2);
  }
}

/** Predecessor table of the `n` blocks of `blks` (see the section comment). */
export function xaAirRaLivPredsPv(blks: unknown, n: unknown): unknown {
  const nsucc = xaAirRaLpNsucc(blks, 0n, n, 0n);
  if (((nsucc > 6n) && (al_wrap((al_wrap((2n * n)) + nsucc)) <= 4000n))) {
    return xaAirRaLpFill(blks, 0n, n, xaAirRaLpStarts(xaAirRaLpCount(blks, 0n, n, new Array(al_idx(al_wrap((al_wrap((2n * n)) + nsucc)))).fill(0n)), 0n, n, 0n));
  } else {
    const es = xaAirRaSortCar(xaAirRaLpEdges(blks, 0n, n, null));
    return [...xaAirRaLpEnds(es, 0n, n, 0n, null, xaAirRaPaRep(0n, n, xaAirRaLpDat(es, null, null)))];
  }
}

/** Index (relative to `2 * nblks`) of the first predecessor entry of block `b` in table `pv`. */
export function xaAirRaLpStart(pv: unknown, b: unknown): unknown {
  if ((b === 0n)) {
    return 0n;
  } else {
    return al_vec_ref(pv, al_wrap((b - 1n)));
  }
}

/** In-place fill of a fresh block-set word vector with the blocks of `bs` (the word form of xa-air-ra-bset-add). */
// local
/** @unique w: !i64-vec, -> !i64-vec */
function xaAirRaBsetFill(bs: unknown, w: bigint[]): bigint[] {
  if ((bs === null)) {
    return w;
  } else {
    const b = head(bs);
    const k = (b >> 5n);
    return xaAirRaBsetFill(tail(bs), i64VecSet(w, k, (al_vec_ref(w, k) | al_wrap((1n << ((b & 31n) & 63n))))));
  }
}

/**
 * Persistent block-indexed arrays of the general liveness solver: a vector of 32-slot chunk vectors, so an update
 * copies one chunk and the chunk vector instead of a map path. `n` nil entries, all chunks sharing one empty chunk.
 */
export function xaAirRaPaNew(n: unknown): unknown {
  return xaAirListToVec(xaAirRaPaRep(xaAirListToVec(xaAirW13bNNils(32n, null)), (al_wrap((n + 31n)) >> 5n), null));
}

/** `k` copies of `x` consed onto `acc`. */
export function xaAirRaPaRep(x: unknown, k: unknown, acc: unknown): unknown {
  if ((k <= 0n)) {
    return acc;
  } else {
    return xaAirRaPaRep(x, al_wrap((k - 1n)), cons(x, acc));
  }
}

/** Entry `i` of persistent array `pa`. */
export function xaAirRaPaRef(pa: unknown, i: unknown): unknown {
  return al_vec_ref(al_vec_ref(pa, (i >> 5n)), (i & 31n));
}

/** Persistent array `pa` with entry `i` set to `v`. */
export function xaAirRaPaSet(pa: unknown, i: unknown, v: unknown): unknown {
  const c = (i >> 5n);
  return vecSet(pa, c, vecSet(al_vec_ref(pa, c), (i & 31n), v));
}

/** Block-indexed vector of the entries `[i, n)` of persistent array `pa`. */
export function xaAirRaPaToVec(pa: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaAirRaPaToVec(pa, al_wrap((i + 1n)), n, cons(xaAirRaPaRef(pa, i), acc));
  }
}

/**
 * Precomputes per-block use, def, param and edge-copy tables before the general liveness worklist (`lim`: the vreg id
 * bound of the block-set use/def scan, 0 for maps).
 */
export function xaAirRaLivPrecomputeLoop(blks: unknown, i: unknown, nblks: unknown, lim: unknown, useAcc: unknown, defAcc: unknown, paramAcc: unknown, ecAcc: unknown): unknown {
  if ((i >= nblks)) {
    return [
      xaAirListToVec(reverse(useAcc)),
      xaAirListToVec(reverse(defAcc)),
      xaAirListToVec(reverse(paramAcc)),
      xaAirListToVec(reverse(ecAcc))
    ];
  } else {
    const blk = al_vec_ref(blks, i);
    const minsts = al_vec_ref(blk, 4n);
    const ud = xaAirRaLivBlkUd(minsts, lim);
    const pIset = xaAirRaIsetFromList(al_vec_ref(blk, 3n));
    const ecMap = xaAirRaLivEcMapLoop(al_vec_ref(blk, 6n), null);
    return xaAirRaLivPrecomputeLoop(blks, al_wrap((i + 1n)), nblks, lim, cons(head(ud), useAcc), cons(tail(ud), defAcc), cons(pIset, paramAcc), cons(ecMap, ecAcc));
  }
}

/**
 * Initial queued-block set of the liveness worklists holding the blocks of `bs`: a fixnum bitmask for at most 60
 * blocks, else a block-set word vector (xa-air-ra-bset-has).
 */
export function xaAirRaLivWlInit(bs: unknown, nblks: unknown): unknown {
  if ((nblks <= 60n)) {
    return xaAirRaBmFromListLoop(bs, 0n);
  } else {
    return xaAirRaBsetFill(bs, new Array(al_idx(al_wrap(((nblks >> 5n) + 1n)))).fill(0n));
  }
}

/**
 * Enqueues the predecessor entries `pv[base + k]` (`k` in [k, e)) not already in the queued-block set `in-wl`; returns
 * `(cons q in-wl)`.
 */
export function xaAirRaLivQPushPv(pv: unknown, base: unknown, k: unknown, e: unknown, q: unknown, inWl: unknown): unknown {
  if ((k >= e)) {
    return cons(q, inWl);
  } else {
    const b = al_vec_ref(pv, al_wrap((base + k)));
    if (al_truthy(xaAirRaBsetHas(inWl, b))) {
      return xaAirRaLivQPushPv(pv, base, al_wrap((k + 1n)), e, q, inWl);
    } else {
      return xaAirRaLivQPushPv(pv, base, al_wrap((k + 1n)), e, xaAirRaQPush(b, q), xaAirRaBsetAdd(inWl, b));
    }
  }
}

/**
 * Evaluates `live-out(B) = U_{S in succs(B)} ((live-in(S) \ params(S)) U ec-srcs(B->S))` on sorted integer sets
 * (`live-in`: a persistent array, xa-air-ra-pa-ref).
 */
export function xaAirRaLivComputeOut(succs: unknown, nblks: unknown, liveIn: unknown, paramVec: unknown, ecMap: unknown, acc: unknown): unknown {
  if ((succs === null)) {
    return acc;
  } else {
    const s = head(succs);
    if (((s >= 0n) && (s < nblks))) {
      const sIn = xaAirRaPaRef(liveIn, s);
      const ecSrcs = xaAirRaAlistGetInt(s, ecMap);
      const acc1 = ((sIn === null) ? acc : xaAirRaIsetUnionDiff(acc, sIn, al_vec_ref(paramVec, s)));
      return xaAirRaLivComputeOut(tail(succs), nblks, liveIn, paramVec, ecMap, ((ecSrcs === null) ? acc1 : xaAirRaIsetUnion(acc1, ecSrcs)));
    } else {
      return xaAirRaLivComputeOut(tail(succs), nblks, liveIn, paramVec, ecMap, acc);
    }
  }
}

/**
 * Backward chaotic worklist computing sorted-set `live-in`/`live-out` fixpoints (persistent arrays) with an iteration
 * cap against DoS; predecessors come from the table `pv`, queued blocks are the block set `in-wl`.
 */
export function xaAirRaLivWlLoop(q: unknown, inWl: unknown, blks: unknown, nblks: unknown, useVec: unknown, defVec: unknown, paramVec: unknown, ecVec: unknown, pv: unknown, liveIn: unknown, liveOut: unknown, iters: unknown, maxIters: unknown): unknown {
  if (al_truthy(xaAirRaQEmptyP(q))) {
    return [liveIn, liveOut, iters, null];
  } else if (((maxIters > 0n) && (iters >= maxIters))) {
    return [liveIn, liveOut, iters, true];
  } else {
    const pop = xaAirRaQPop(q);
    const bid = head(pop);
    const q1 = tail(pop);
    const inWl1 = xaAirRaBsetDel(inWl, bid);
    const blk = al_vec_ref(blks, bid);
    const newOut = xaAirRaLivComputeOut(al_vec_ref(blk, 5n), nblks, liveIn, paramVec, al_vec_ref(ecVec, bid), null);
    const oldIn = xaAirRaPaRef(liveIn, bid);
    const oldOut = xaAirRaPaRef(liveOut, bid);
    const outSame = xaAirRaIsetEqP(oldOut, newOut);
    const keepIn = (al_truthy(outSame) ? al_bool((!(oldIn === null))) : null);
    const newIn = (
      al_truthy(keepIn)
        ? oldIn
        : xaAirRaIsetUnionDiff(al_vec_ref(useVec, bid), newOut, al_vec_ref(defVec, bid))
    );
    const liveOut1 = (al_truthy(outSame) ? liveOut : xaAirRaPaSet(liveOut, bid, newOut));
    if ((al_truthy(keepIn) || al_truthy(xaAirRaIsetEqP(oldIn, newIn)))) {
      return xaAirRaLivWlLoop(q1, inWl1, blks, nblks, useVec, defVec, paramVec, ecVec, pv, liveIn, liveOut1, al_wrap((iters + 1n)), maxIters);
    } else {
      const pr = xaAirRaLivQPushPv(pv, al_wrap((2n * nblks)), xaAirRaLpStart(pv, bid), al_vec_ref(pv, bid), q1, inWl1);
      return xaAirRaLivWlLoop(head(pr), tail(pr), blks, nblks, useVec, defVec, paramVec, ecVec, pv, xaAirRaPaSet(liveIn, bid, newIn), liveOut1, al_wrap((iters + 1n)), maxIters);
    }
  }
}

/** Accumulates upward-exposed uses into a 60-bit bitmask, returning `-1` on out-of-range vreg IDs. */
export function xaAirRaLivBmScanUses(opnds: unknown, defBm: unknown, useBm: unknown): unknown {
  if ((opnds === null)) {
    return useBm;
  } else if ((useBm < 0n)) {
    return -1n;
  } else {
    const v = al_vec_ref(head(opnds), 1n);
    if (((!numberp(v)) || (v < 0n) || (v >= 60n))) {
      return -1n;
    } else {
      const bit = al_wrap((1n << (v & 63n)));
      if (((defBm & bit) === 0n)) {
        return xaAirRaLivBmScanUses(tail(opnds), defBm, (useBm | bit));
      } else {
        return xaAirRaLivBmScanUses(tail(opnds), defBm, useBm);
      }
    }
  }
}

/** Accumulates block definitions into a 60-bit bitmask, returning `-1` on out-of-range vreg IDs. */
export function xaAirRaLivBmScanDefs(opnds: unknown, defBm: unknown): unknown {
  if ((opnds === null)) {
    return defBm;
  } else {
    const v = al_vec_ref(head(opnds), 1n);
    if (((!numberp(v)) || (v < 0n) || (v >= 60n))) {
      return -1n;
    } else {
      return xaAirRaLivBmScanDefs(tail(opnds), (defBm | al_wrap((1n << (v & 63n)))));
    }
  }
}

/** Scans one block's instructions into `(use-bm def-bm has-arena)` bitmasks, returning `nil` if any vreg ID >= 60. */
export function xaAirRaLivBmBlkUdInsts(minsts: unknown, i: unknown, n: unknown, useBm: unknown, defBm: unknown, hasA: unknown): unknown {
  if ((i >= n)) {
    return [useBm, defBm, hasA];
  } else {
    const mi = al_vec_ref(minsts, i);
    const ha = (al_truthy(hasA) ? hasA : al_bool((!((al_vec_ref(mi, 4n) & 16n) === 0n))));
    const ubm = xaAirRaLivBmScanUses(al_vec_ref(mi, 1n), defBm, useBm);
    if ((ubm < 0n)) {
      return null;
    } else {
      const dbm = xaAirRaLivBmScanDefs(al_vec_ref(mi, 2n), defBm);
      if ((dbm < 0n)) {
        return null;
      } else {
        return xaAirRaLivBmBlkUdInsts(minsts, al_wrap((i + 1n)), n, ubm, dbm, ha);
      }
    }
  }
}

/** Encodes outgoing edge-copy source vregs into a 60-bit bitmask for the fast liveness path. */
export function xaAirRaLivBmEcSrcs(pairs: unknown, acc: unknown): unknown {
  if ((pairs === null)) {
    return acc;
  } else {
    const v = tail(head(pairs));
    if (((!numberp(v)) || (v < 0n) || (v >= 60n))) {
      return -1n;
    } else {
      return xaAirRaLivBmEcSrcs(tail(pairs), (acc | al_wrap((1n << (v & 63n)))));
    }
  }
}

/**
 * Builds a per-successor association list of edge-copy source bitmasks (`(vec)` when the block has no edge copies),
 * returning `nil` if fallback to general sets is needed.
 */
export function xaAirRaLivBmEcMapLoop(ecs: unknown, ecMap: unknown): unknown {
  if ((ecs === null)) {
    if ((ecMap === null)) {
      return [];
    } else {
      return ecMap;
    }
  } else {
    const e = head(ecs);
    const sbid = nth(0n, e);
    const srcs = xaAirRaLivBmEcSrcs(nth(1n, e), 0n);
    if ((srcs < 0n)) {
      return null;
    } else {
      const prev = (vecp(ecMap) ? null : xaAirRaAlistGetInt(sbid, ecMap));
      const merged = ((prev === null) ? srcs : (prev | srcs));
      return xaAirRaLivBmEcMapLoop(tail(ecs), xaAirRaAlistPutInt(sbid, merged, (vecp(ecMap) ? null : ecMap), null));
    }
  }
}

/**
 * Precomputes bitmask use/def/param/edge-copy tables and arena presence for small-vreg functions; returns
 * `(use-vec def-vec param-vec ec-vec has-arena)` or nil when an id needs the general solver.
 */
export function xaAirRaLivBmPrecomputeLoop(blks: unknown, i: unknown, nblks: unknown, useAcc: unknown, defAcc: unknown, paramAcc: unknown, ecAcc: unknown, hasA: unknown): unknown {
  if ((i >= nblks)) {
    return [
      xaAirListToVec(reverse(useAcc)),
      xaAirListToVec(reverse(defAcc)),
      xaAirListToVec(reverse(paramAcc)),
      xaAirListToVec(reverse(ecAcc)),
      hasA
    ];
  } else {
    const blk = al_vec_ref(blks, i);
    const minsts = al_vec_ref(blk, 4n);
    const ud = xaAirRaLivBmBlkUdInsts(minsts, 0n, al_len(minsts), 0n, 0n, hasA);
    if ((ud === null)) {
      return null;
    } else {
      const pBm = xaAirRaBmFromListLoop(al_vec_ref(blk, 3n), 0n);
      if ((pBm < 0n)) {
        return null;
      } else {
        const ecMap = xaAirRaLivBmEcMapLoop(al_vec_ref(blk, 6n), null);
        if ((ecMap === null)) {
          return null;
        } else {
          return xaAirRaLivBmPrecomputeLoop(blks, al_wrap((i + 1n)), nblks, cons(nth(0n, ud), useAcc), cons(nth(1n, ud), defAcc), cons(pBm, paramAcc), cons(ecMap, ecAcc), nth(2n, ud));
        }
      }
    }
  }
}

/** Initial bitmask-solver state: `2W*n + n + W` zeros with the queued flags of `bs` set when `wl` is -1. */
// local
/** @unique -> !i64-vec */
function xaAirRaLivStNew(bs: unknown, wl: unknown, w: unknown, n: unknown): bigint[] {
  const st: bigint[] = new Array(al_idx(al_wrap((al_wrap((al_wrap((al_wrap((2n * w)) * n)) + n)) + w)))).fill(0n); // !unique
  if ((wl < 0n)) {
    return xaAirRaLivStFlags(bs, al_wrap((al_wrap((2n * w)) * n)), st);
  } else {
    return st;
  }
}

/** Sets the queued flags (base slot `base`) of the blocks of `bs`. */
// local
/** @unique st: !i64-vec, -> !i64-vec */
function xaAirRaLivStFlags(bs: unknown, base: unknown, st: bigint[]): bigint[] {
  if ((bs === null)) {
    return st;
  } else {
    return xaAirRaLivStFlags(tail(bs), base, i64VecSet(st, al_wrap((base + head(bs))), 1n));
  }
}

/** Initial queued set `wl` of a bitmask solver: the fixnum mask of `bs` for at most 60 blocks, else -1 (flags in `st`). */
export function xaAirRaLivStWl(bs: unknown, nblks: unknown): unknown {
  if ((nblks <= 60n)) {
    const b0 = xaAirRaBmFromListLoop(bs, 0n);
    if ((b0 < 0n)) {
      return -1n;
    } else {
      return b0;
    }
  } else {
    return -1n;
  }
}

/**
 * 60-bit live-out of a block: ORs `(live-in(S) & ~params(S)) | ec-srcs(B->S)` over its successors `succs` into the
 * scratch slot `st[3n]`.
 */
// local
/** @unique st: !i64-vec, -> !i64-vec */
function xaAirRaLivBmOut(succs: unknown, n: unknown, paramVec: unknown, ecMap: unknown, acc: unknown, st: bigint[]): bigint[] {
  if ((succs === null)) {
    return i64VecSet(st, al_wrap((3n * n)), acc);
  } else {
    const s = head(succs);
    if (((s >= 0n) && (s < n))) {
      const ec0 = (vecp(ecMap) ? null : xaAirRaAlistGetInt(s, ecMap));
      const edgeLive = (xaAirRaBmAndnot(al_vec_ref(st, s), al_vec_ref(paramVec, s)) | ((ec0 === null) ? 0n : ec0));
      return xaAirRaLivBmOut(tail(succs), n, paramVec, ecMap, (acc | edgeLive), st);
    } else {
      return xaAirRaLivBmOut(tail(succs), n, paramVec, ecMap, acc, st);
    }
  }
}

/** 60-bit worklist (see the section comment): one state read per successor and at most two writes per work item. */
// local
/** @unique st: !i64-vec */
function xaAirRaLivBmWlLoop(q: unknown, wl: unknown, k: unknown, e: unknown, blks: unknown, n: unknown, useVec: unknown, defVec: unknown, paramVec: unknown, ecVec: unknown, pv: unknown, st: bigint[], iters: unknown, maxIters: unknown): unknown {
  if ((k < e)) {
    const b = al_vec_ref(pv, al_wrap((al_wrap((2n * n)) + k)));
    if ((wl >= 0n)) {
      const bit = al_wrap((1n << (b & 63n)));
      if (((wl & bit) === 0n)) {
        return xaAirRaLivBmWlLoop(xaAirRaQPush(b, q), (wl | bit), al_wrap((k + 1n)), e, blks, n, useVec, defVec, paramVec, ecVec, pv, st, iters, maxIters);
      } else {
        return xaAirRaLivBmWlLoop(q, wl, al_wrap((k + 1n)), e, blks, n, useVec, defVec, paramVec, ecVec, pv, st, iters, maxIters);
      }
    } else if ((al_vec_ref(st, al_wrap((al_wrap((2n * n)) + b))) === 0n)) {
      return xaAirRaLivBmWlLoop(xaAirRaQPush(b, q), wl, al_wrap((k + 1n)), e, blks, n, useVec, defVec, paramVec, ecVec, pv, i64VecSet(st, al_wrap((al_wrap((2n * n)) + b)), 1n), iters, maxIters);
    } else {
      return xaAirRaLivBmWlLoop(q, wl, al_wrap((k + 1n)), e, blks, n, useVec, defVec, paramVec, ecVec, pv, st, iters, maxIters);
    }
  } else if (al_truthy(xaAirRaQEmptyP(q))) {
    return [st, iters, null];
  } else if (((maxIters > 0n) && (iters >= maxIters))) {
    return [st, iters, true];
  } else {
    const pop = xaAirRaQPop(q);
    const bid = head(pop);
    const q1 = tail(pop);
    const st1: bigint[] = ((wl < 0n) ? i64VecSet(st, al_wrap((al_wrap((2n * n)) + bid)), 0n) : st); // !unique
    const st2: bigint[] = xaAirRaLivBmOut(al_vec_ref(al_vec_ref(blks, bid), 5n), n, paramVec, al_vec_ref(ecVec, bid), 0n, st1); // !unique
    const newOut = al_vec_ref(st2, al_wrap((3n * n)));
    const newIn = (al_vec_ref(useVec, bid) | xaAirRaBmAndnot(newOut, al_vec_ref(defVec, bid)));
    const sameIn = al_bool((newIn === al_vec_ref(st2, bid)));
    const st3: bigint[] = (
      (al_truthy(sameIn) && (newOut === al_vec_ref(st2, al_wrap((n + bid)))))
        ? st2
        : i64VecSet(i64VecSet(st2, bid, newIn), al_wrap((n + bid)), newOut)
    ); // !unique
    const wl1 = ((wl < 0n) ? wl : xaAirRaBmAndnot(wl, al_wrap((1n << (bid & 63n)))));
    if (al_truthy(sameIn)) {
      return xaAirRaLivBmWlLoop(q1, wl1, 0n, 0n, blks, n, useVec, defVec, paramVec, ecVec, pv, st3, al_wrap((iters + 1n)), maxIters);
    } else {
      return xaAirRaLivBmWlLoop(q1, wl1, xaAirRaLpStart(pv, bid), al_vec_ref(pv, bid), blks, n, useVec, defVec, paramVec, ecVec, pv, st3, al_wrap((iters + 1n)), maxIters);
    }
  }
}

/** Decodes the live-in and live-out masks of blocks [i, n) of a 60-bit solver state `st` in one pass. */
export function xaAirRaLivBmDecode(i: unknown, n: unknown, st: unknown, ins: unknown, outs: unknown): unknown {
  if ((i >= n)) {
    return cons(xaAirListToVec(reverse(ins)), xaAirListToVec(reverse(outs)));
  } else {
    return xaAirRaLivBmDecode(al_wrap((i + 1n)), n, st, cons(xaAirRaBmToList(al_vec_ref(st, i)), ins), cons(xaAirRaBmToList(al_vec_ref(st, al_wrap((n + i)))), outs));
  }
}

/** General unbounded-vreg backward liveness solver using sorted integer sets and a bounded FIFO worklist. */
export function xaAirRaLivenessGeneral(mfn: unknown, order: unknown, maxIters: unknown): unknown {
  const blks = al_vec_ref(mfn, 3n);
  const nblks = al_len(blks);
  const vregs = al_vec_ref(mfn, 2n);
  const nv = al_len(vregs);
  const lim = (((nv <= 1024n) && al_truthy(xaAirRaLivVregsLimOkP(vregs, 0n, nv, nv))) ? nv : 0n);
  const pre = xaAirRaLivPrecomputeLoop(blks, 0n, nblks, lim, null, null, null, null);
  const initFront = reverse(order);
  const effMax = ((numberp(maxIters) && (maxIters > 0n)) ? maxIters : al_wrap((nblks * 32n)));
  const res = xaAirRaLivWlLoop(cons(initFront, null), xaAirRaLivWlInit(initFront, nblks), blks, nblks, nth(0n, pre), nth(1n, pre), nth(2n, pre), nth(3n, pre), xaAirRaLivPredsPv(blks, nblks), xaAirRaPaNew(nblks), xaAirRaPaNew(nblks), 0n, effMax);
  return [
    xaAirRaPaToVec(nth(0n, res), 0n, nblks, null),
    xaAirRaPaToVec(nth(1n, res), 0n, nblks, null),
    nth(2n, res),
    nth(3n, res),
    true
  ];
}

/** Checks whether all vregs carry valid IDs in `0..lim-1` so a fixed-width bitmask liveness solver applies. */
export function xaAirRaLivVregsLimOkP(vregs: unknown, i: unknown, n: unknown, lim: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const vid = al_vec_ref(al_vec_ref(vregs, i), 0n);
    if ((numberp(vid) && (vid >= 0n) && (vid < lim))) {
      return xaAirRaLivVregsLimOkP(vregs, al_wrap((i + 1n)), n, lim);
    } else {
      return null;
    }
  }
}

/**
 * 2-word (120-bit) bitmask liveness helpers for functions with 61..120 vregs.
 * Scans instruction use operands into a 2-word `(lo . hi)` use bitmask, skipping vregs already defined in the block.
 */
export function xaAirRaLivBm2ScanUses(opnds: unknown, d0: unknown, d1: unknown, u0: unknown, u1: unknown): unknown {
  if ((opnds === null)) {
    return cons(u0, u1);
  } else {
    const v = al_vec_ref(head(opnds), 1n);
    if (((!numberp(v)) || (v < 0n) || (v >= 120n))) {
      return null;
    } else if ((v < 60n)) {
      const bit = al_wrap((1n << (v & 63n)));
      return xaAirRaLivBm2ScanUses(tail(opnds), d0, d1, (((d0 & bit) === 0n) ? (u0 | bit) : u0), u1);
    } else {
      const bit = al_wrap((1n << (al_wrap((v - 60n)) & 63n)));
      return xaAirRaLivBm2ScanUses(tail(opnds), d0, d1, u0, (((d1 & bit) === 0n) ? (u1 | bit) : u1));
    }
  }
}

/** Scans instruction def operands into a 2-word `(lo . hi)` def bitmask. */
export function xaAirRaLivBm2ScanDefs(opnds: unknown, d0: unknown, d1: unknown): unknown {
  if ((opnds === null)) {
    return cons(d0, d1);
  } else {
    const v = al_vec_ref(head(opnds), 1n);
    if (((!numberp(v)) || (v < 0n) || (v >= 120n))) {
      return null;
    } else if ((v < 60n)) {
      return xaAirRaLivBm2ScanDefs(tail(opnds), (d0 | al_wrap((1n << (v & 63n)))), d1);
    } else {
      return xaAirRaLivBm2ScanDefs(tail(opnds), d0, (d1 | al_wrap((1n << (al_wrap((v - 60n)) & 63n)))));
    }
  }
}

/** Computes 2-word `(use-pair def-pair has-arena)` for one block's instructions. */
export function xaAirRaLivBm2BlkUd(minsts: unknown, i: unknown, n: unknown, u0: unknown, u1: unknown, d0: unknown, d1: unknown, hasA: unknown): unknown {
  if ((i >= n)) {
    return [cons(u0, u1), cons(d0, d1), hasA];
  } else {
    const mi = al_vec_ref(minsts, i);
    const ha = (al_truthy(hasA) ? hasA : al_bool((!((al_vec_ref(mi, 4n) & 16n) === 0n))));
    const ur = xaAirRaLivBm2ScanUses(al_vec_ref(mi, 1n), d0, d1, u0, u1);
    if ((ur === null)) {
      return null;
    } else {
      const dr = xaAirRaLivBm2ScanDefs(al_vec_ref(mi, 2n), d0, d1);
      if ((dr === null)) {
        return null;
      } else {
        return xaAirRaLivBm2BlkUd(minsts, al_wrap((i + 1n)), n, head(ur), tail(ur), head(dr), tail(dr), ha);
      }
    }
  }
}

/** Encodes a list of vreg IDs in `0..119` into a 2-word `(lo . hi)` bitmask, or nil on out-of-range. */
export function xaAirRaBm2FromList(xs: unknown, w0: unknown, w1: unknown): unknown {
  if ((xs === null)) {
    return cons(w0, w1);
  } else {
    const v = head(xs);
    if (((!numberp(v)) || (v < 0n) || (v >= 120n))) {
      return null;
    } else if ((v < 60n)) {
      return xaAirRaBm2FromList(tail(xs), (w0 | al_wrap((1n << (v & 63n)))), w1);
    } else {
      return xaAirRaBm2FromList(tail(xs), w0, (w1 | al_wrap((1n << (al_wrap((v - 60n)) & 63n)))));
    }
  }
}

/** Encodes edge-copy source vreg IDs in `0..119` into a 2-word `(lo . hi)` bitmask, or nil on out-of-range. */
export function xaAirRaLivBm2EcSrcs(pairs: unknown, w0: unknown, w1: unknown): unknown {
  if ((pairs === null)) {
    return cons(w0, w1);
  } else {
    const v = tail(head(pairs));
    if (((!numberp(v)) || (v < 0n) || (v >= 120n))) {
      return null;
    } else if ((v < 60n)) {
      return xaAirRaLivBm2EcSrcs(tail(pairs), (w0 | al_wrap((1n << (v & 63n)))), w1);
    } else {
      return xaAirRaLivBm2EcSrcs(tail(pairs), w0, (w1 | al_wrap((1n << (al_wrap((v - 60n)) & 63n)))));
    }
  }
}

/** Builds a per-successor assoc list of 2-word edge-copy source bitmasks, or nil if out-of-range. */
export function xaAirRaLivBm2EcMap(ecs: unknown, ecMap: unknown): unknown {
  if ((ecs === null)) {
    if ((ecMap === null)) {
      return [];
    } else {
      return ecMap;
    }
  } else {
    const e = head(ecs);
    const sbid = nth(0n, e);
    const srcs = xaAirRaLivBm2EcSrcs(nth(1n, e), 0n, 0n);
    if ((srcs === null)) {
      return null;
    } else {
      const prev = (vecp(ecMap) ? null : xaAirRaAlistGetInt(sbid, ecMap));
      const merged = ((prev === null) ? srcs : cons((head(prev) | head(srcs)), (tail(prev) | tail(srcs))));
      return xaAirRaLivBm2EcMap(tail(ecs), xaAirRaAlistPutInt(sbid, merged, (vecp(ecMap) ? null : ecMap), null));
    }
  }
}

/**
 * Precomputes 2-word bitmask tables and arena presence across all blocks; returns
 * `(use-vec def-vec param-vec ec-vec has-arena)` or nil.
 */
export function xaAirRaLivBm2Precompute(blks: unknown, i: unknown, nblks: unknown, useAcc: unknown, defAcc: unknown, paramAcc: unknown, ecAcc: unknown, hasA: unknown): unknown {
  if ((i >= nblks)) {
    return [
      xaAirListToVec(reverse(useAcc)),
      xaAirListToVec(reverse(defAcc)),
      xaAirListToVec(reverse(paramAcc)),
      xaAirListToVec(reverse(ecAcc)),
      hasA
    ];
  } else {
    const blk = al_vec_ref(blks, i);
    const minsts = al_vec_ref(blk, 4n);
    const ud = xaAirRaLivBm2BlkUd(minsts, 0n, al_len(minsts), 0n, 0n, 0n, 0n, hasA);
    if ((ud === null)) {
      return null;
    } else {
      const pBm = xaAirRaBm2FromList(al_vec_ref(blk, 3n), 0n, 0n);
      if ((pBm === null)) {
        return null;
      } else {
        const ecMap = xaAirRaLivBm2EcMap(al_vec_ref(blk, 6n), null);
        if ((ecMap === null)) {
          return null;
        } else {
          return xaAirRaLivBm2Precompute(blks, al_wrap((i + 1n)), nblks, cons(nth(0n, ud), useAcc), cons(nth(1n, ud), defAcc), cons(pBm, paramAcc), cons(ecMap, ecAcc), nth(2n, ud));
        }
      }
    }
  }
}

/**
 * 120-bit live-out of a block over its successors `succs` (live-in words `st[2s]`, `st[2s+1]`) into the scratch
 * slots `st[5n]`, `st[5n+1]`.
 */
// local
/** @unique st: !i64-vec, -> !i64-vec */
function xaAirRaLivBm2Out(succs: unknown, n: unknown, paramVec: unknown, ecMap: unknown, a0: unknown, a1: unknown, st: bigint[]): bigint[] {
  if ((succs === null)) {
    return i64VecSet(i64VecSet(st, al_wrap((5n * n)), a0), al_wrap((al_wrap((5n * n)) + 1n)), a1);
  } else {
    const s = head(succs);
    if (((s >= 0n) && (s < n))) {
      const sp = al_vec_ref(paramVec, s);
      const ec = (vecp(ecMap) ? null : xaAirRaAlistGetInt(s, ecMap));
      const e0 = (xaAirRaBmAndnot(al_vec_ref(st, al_wrap((2n * s))), head(sp)) | ((ec === null) ? 0n : head(ec)));
      const e1 = (xaAirRaBmAndnot(al_vec_ref(st, al_wrap((al_wrap((2n * s)) + 1n))), tail(sp)) | ((ec === null) ? 0n : tail(ec)));
      return xaAirRaLivBm2Out(tail(succs), n, paramVec, ecMap, (a0 | e0), (a1 | e1), st);
    } else {
      return xaAirRaLivBm2Out(tail(succs), n, paramVec, ecMap, a0, a1, st);
    }
  }
}

/** 120-bit worklist (see the bitmask solver section comment, W = 2). */
// local
/** @unique st: !i64-vec */
function xaAirRaLivBm2WlLoop(q: unknown, wl: unknown, k: unknown, e: unknown, blks: unknown, n: unknown, useVec: unknown, defVec: unknown, paramVec: unknown, ecVec: unknown, pv: unknown, st: bigint[], iters: unknown, maxIters: unknown): unknown {
  if ((k < e)) {
    const b = al_vec_ref(pv, al_wrap((al_wrap((2n * n)) + k)));
    if ((wl >= 0n)) {
      const bit = al_wrap((1n << (b & 63n)));
      if (((wl & bit) === 0n)) {
        return xaAirRaLivBm2WlLoop(xaAirRaQPush(b, q), (wl | bit), al_wrap((k + 1n)), e, blks, n, useVec, defVec, paramVec, ecVec, pv, st, iters, maxIters);
      } else {
        return xaAirRaLivBm2WlLoop(q, wl, al_wrap((k + 1n)), e, blks, n, useVec, defVec, paramVec, ecVec, pv, st, iters, maxIters);
      }
    } else if ((al_vec_ref(st, al_wrap((al_wrap((4n * n)) + b))) === 0n)) {
      return xaAirRaLivBm2WlLoop(xaAirRaQPush(b, q), wl, al_wrap((k + 1n)), e, blks, n, useVec, defVec, paramVec, ecVec, pv, i64VecSet(st, al_wrap((al_wrap((4n * n)) + b)), 1n), iters, maxIters);
    } else {
      return xaAirRaLivBm2WlLoop(q, wl, al_wrap((k + 1n)), e, blks, n, useVec, defVec, paramVec, ecVec, pv, st, iters, maxIters);
    }
  } else if (al_truthy(xaAirRaQEmptyP(q))) {
    return [st, iters, null];
  } else if (((maxIters > 0n) && (iters >= maxIters))) {
    return [st, iters, true];
  } else {
    const pop = xaAirRaQPop(q);
    const bid = head(pop);
    const q1 = tail(pop);
    const st1: bigint[] = ((wl < 0n) ? i64VecSet(st, al_wrap((al_wrap((4n * n)) + bid)), 0n) : st); // !unique
    const st2: bigint[] = xaAirRaLivBm2Out(al_vec_ref(al_vec_ref(blks, bid), 5n), n, paramVec, al_vec_ref(ecVec, bid), 0n, 0n, st1); // !unique
    const no0 = al_vec_ref(st2, al_wrap((5n * n)));
    const no1 = al_vec_ref(st2, al_wrap((al_wrap((5n * n)) + 1n)));
    const uv = al_vec_ref(useVec, bid);
    const dv = al_vec_ref(defVec, bid);
    const ni0 = (head(uv) | xaAirRaBmAndnot(no0, head(dv)));
    const ni1 = (tail(uv) | xaAirRaBmAndnot(no1, tail(dv)));
    const ib = al_wrap((2n * bid));
    const ob = al_wrap((al_wrap((2n * n)) + ib));
    const inSame = (
      al_bool((ni0 === al_vec_ref(st2, ib))) &&
      al_bool((ni1 === al_vec_ref(st2, al_wrap((ib + 1n)))))
    );
    const outSame = (
      al_bool((no0 === al_vec_ref(st2, ob))) &&
      al_bool((no1 === al_vec_ref(st2, al_wrap((ob + 1n)))))
    );
    const st3: bigint[] = (al_truthy(outSame) ? st2 : i64VecSet(i64VecSet(st2, ob, no0), al_wrap((ob + 1n)), no1)); // !unique
    const st4: bigint[] = (al_truthy(inSame) ? st3 : i64VecSet(i64VecSet(st3, ib, ni0), al_wrap((ib + 1n)), ni1)); // !unique
    const wl1 = ((wl < 0n) ? wl : xaAirRaBmAndnot(wl, al_wrap((1n << (bid & 63n)))));
    if (al_truthy(inSame)) {
      return xaAirRaLivBm2WlLoop(q1, wl1, 0n, 0n, blks, n, useVec, defVec, paramVec, ecVec, pv, st4, al_wrap((iters + 1n)), maxIters);
    } else {
      return xaAirRaLivBm2WlLoop(q1, wl1, xaAirRaLpStart(pv, bid), al_vec_ref(pv, bid), blks, n, useVec, defVec, paramVec, ecVec, pv, st4, al_wrap((iters + 1n)), maxIters);
    }
  }
}

/**
 * Decodes the 2-word sets of blocks [i, n) at word base `base` of a 120-bit solver state `st` into canonical
 * ascending integer-set lists (a block vector).
 */
export function xaAirRaLivBm2Decode(st: unknown, base: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const k = al_wrap((base + al_wrap((2n * i))));
    return xaAirRaLivBm2Decode(st, base, al_wrap((i + 1n)), n, cons(
      reverse(
        xaAirRaBmToListRev(
          al_vec_ref(st, al_wrap((k + 1n))),
          60n,
          xaAirRaBmToListRev(al_vec_ref(st, k), 0n, null)
        )
      ),
      acc
    ));
  }
}

/**
 * 4-word (240-bit) bitmask liveness helpers for functions with 121..240 vregs (zero inner loops).
 * Scans use operands into a 4-word `(vec u0 u1 u2 u3)` bitmask, skipping vregs already defined in the block.
 */
export function xaAirRaLivBm4ScanUses(opnds: unknown, d0: unknown, d1: unknown, d2: unknown, d3: unknown, u0: unknown, u1: unknown, u2: unknown, u3: unknown): unknown {
  if ((opnds === null)) {
    return [u0, u1, u2, u3];
  } else {
    const v = al_vec_ref(head(opnds), 1n);
    if (((!numberp(v)) || (v < 0n) || (v >= 240n))) {
      return null;
    } else if ((v < 120n)) {
      if ((v < 60n)) {
        const bit = al_wrap((1n << (v & 63n)));
        return xaAirRaLivBm4ScanUses(tail(opnds), d0, d1, d2, d3, (((d0 & bit) === 0n) ? (u0 | bit) : u0), u1, u2, u3);
      } else {
        const bit = al_wrap((1n << (al_wrap((v - 60n)) & 63n)));
        return xaAirRaLivBm4ScanUses(tail(opnds), d0, d1, d2, d3, u0, (((d1 & bit) === 0n) ? (u1 | bit) : u1), u2, u3);
      }
    } else if ((v < 180n)) {
      const bit = al_wrap((1n << (al_wrap((v - 120n)) & 63n)));
      return xaAirRaLivBm4ScanUses(tail(opnds), d0, d1, d2, d3, u0, u1, (((d2 & bit) === 0n) ? (u2 | bit) : u2), u3);
    } else {
      const bit = al_wrap((1n << (al_wrap((v - 180n)) & 63n)));
      return xaAirRaLivBm4ScanUses(tail(opnds), d0, d1, d2, d3, u0, u1, u2, (((d3 & bit) === 0n) ? (u3 | bit) : u3));
    }
  }
}

/** Scans def operands into a 4-word `(vec d0 d1 d2 d3)` bitmask. */
export function xaAirRaLivBm4ScanDefs(opnds: unknown, d0: unknown, d1: unknown, d2: unknown, d3: unknown): unknown {
  if ((opnds === null)) {
    return [d0, d1, d2, d3];
  } else {
    const v = al_vec_ref(head(opnds), 1n);
    if (((!numberp(v)) || (v < 0n) || (v >= 240n))) {
      return null;
    } else if ((v < 120n)) {
      if ((v < 60n)) {
        return xaAirRaLivBm4ScanDefs(tail(opnds), (d0 | al_wrap((1n << (v & 63n)))), d1, d2, d3);
      } else {
        return xaAirRaLivBm4ScanDefs(tail(opnds), d0, (d1 | al_wrap((1n << (al_wrap((v - 60n)) & 63n)))), d2, d3);
      }
    } else if ((v < 180n)) {
      return xaAirRaLivBm4ScanDefs(tail(opnds), d0, d1, (d2 | al_wrap((1n << (al_wrap((v - 120n)) & 63n)))), d3);
    } else {
      return xaAirRaLivBm4ScanDefs(tail(opnds), d0, d1, d2, (d3 | al_wrap((1n << (al_wrap((v - 180n)) & 63n)))));
    }
  }
}

/** Computes 4-word `(use-vec def-vec has-arena)` for one block's instructions. */
export function xaAirRaLivBm4BlkUd(minsts: unknown, i: unknown, n: unknown, u0: unknown, u1: unknown, u2: unknown, u3: unknown, d0: unknown, d1: unknown, d2: unknown, d3: unknown, hasA: unknown): unknown {
  if ((i >= n)) {
    return [[u0, u1, u2, u3], [d0, d1, d2, d3], hasA];
  } else {
    const mi = al_vec_ref(minsts, i);
    const ha = (al_truthy(hasA) ? hasA : al_bool((!((al_vec_ref(mi, 4n) & 16n) === 0n))));
    const ur = xaAirRaLivBm4ScanUses(al_vec_ref(mi, 1n), d0, d1, d2, d3, u0, u1, u2, u3);
    if ((ur === null)) {
      return null;
    } else {
      const dr = xaAirRaLivBm4ScanDefs(al_vec_ref(mi, 2n), d0, d1, d2, d3);
      if ((dr === null)) {
        return null;
      } else {
        return xaAirRaLivBm4BlkUd(minsts, al_wrap((i + 1n)), n, al_vec_ref(ur, 0n), al_vec_ref(ur, 1n), al_vec_ref(ur, 2n), al_vec_ref(ur, 3n), al_vec_ref(dr, 0n), al_vec_ref(dr, 1n), al_vec_ref(dr, 2n), al_vec_ref(dr, 3n), ha);
      }
    }
  }
}

/** Encodes integer IDs in `0..239` into a 4-word vector bitmask, or nil on out-of-range. */
export function xaAirRaBm4FromList(xs: unknown, w0: unknown, w1: unknown, w2: unknown, w3: unknown): unknown {
  if ((xs === null)) {
    return [w0, w1, w2, w3];
  } else {
    const v = head(xs);
    if (((!numberp(v)) || (v < 0n) || (v >= 240n))) {
      return null;
    } else if ((v < 120n)) {
      if ((v < 60n)) {
        return xaAirRaBm4FromList(tail(xs), (w0 | al_wrap((1n << (v & 63n)))), w1, w2, w3);
      } else {
        return xaAirRaBm4FromList(tail(xs), w0, (w1 | al_wrap((1n << (al_wrap((v - 60n)) & 63n)))), w2, w3);
      }
    } else if ((v < 180n)) {
      return xaAirRaBm4FromList(tail(xs), w0, w1, (w2 | al_wrap((1n << (al_wrap((v - 120n)) & 63n)))), w3);
    } else {
      return xaAirRaBm4FromList(tail(xs), w0, w1, w2, (w3 | al_wrap((1n << (al_wrap((v - 180n)) & 63n)))));
    }
  }
}

/** Encodes edge-copy source vreg IDs in `0..239` into a 4-word vector bitmask, or nil on out-of-range. */
export function xaAirRaLivBm4EcSrcs(pairs: unknown, w0: unknown, w1: unknown, w2: unknown, w3: unknown): unknown {
  if ((pairs === null)) {
    return [w0, w1, w2, w3];
  } else {
    const v = tail(head(pairs));
    if (((!numberp(v)) || (v < 0n) || (v >= 240n))) {
      return null;
    } else if ((v < 120n)) {
      if ((v < 60n)) {
        return xaAirRaLivBm4EcSrcs(tail(pairs), (w0 | al_wrap((1n << (v & 63n)))), w1, w2, w3);
      } else {
        return xaAirRaLivBm4EcSrcs(tail(pairs), w0, (w1 | al_wrap((1n << (al_wrap((v - 60n)) & 63n)))), w2, w3);
      }
    } else if ((v < 180n)) {
      return xaAirRaLivBm4EcSrcs(tail(pairs), w0, w1, (w2 | al_wrap((1n << (al_wrap((v - 120n)) & 63n)))), w3);
    } else {
      return xaAirRaLivBm4EcSrcs(tail(pairs), w0, w1, w2, (w3 | al_wrap((1n << (al_wrap((v - 180n)) & 63n)))));
    }
  }
}

/** Builds a per-successor assoc list of 4-word edge-copy source bitmasks, or nil if out-of-range. */
export function xaAirRaLivBm4EcMap(ecs: unknown, ecMap: unknown): unknown {
  if ((ecs === null)) {
    if ((ecMap === null)) {
      return [];
    } else {
      return ecMap;
    }
  } else {
    const e = head(ecs);
    const sbid = nth(0n, e);
    const srcs = xaAirRaLivBm4EcSrcs(nth(1n, e), 0n, 0n, 0n, 0n);
    if ((srcs === null)) {
      return null;
    } else {
      const prev = (vecp(ecMap) ? null : xaAirRaAlistGetInt(sbid, ecMap));
      const merged = (
        (prev === null)
          ? srcs
          : [
            (al_vec_ref(prev, 0n) | al_vec_ref(srcs, 0n)),
            (al_vec_ref(prev, 1n) | al_vec_ref(srcs, 1n)),
            (al_vec_ref(prev, 2n) | al_vec_ref(srcs, 2n)),
            (al_vec_ref(prev, 3n) | al_vec_ref(srcs, 3n))
          ]
      );
      return xaAirRaLivBm4EcMap(tail(ecs), xaAirRaAlistPutInt(sbid, merged, (vecp(ecMap) ? null : ecMap), null));
    }
  }
}

/**
 * Precomputes 4-word bitmask tables and arena presence across all blocks; returns
 * `(use-vec def-vec param-vec ec-vec has-arena)` or nil.
 */
export function xaAirRaLivBm4Precompute(blks: unknown, i: unknown, nblks: unknown, useAcc: unknown, defAcc: unknown, paramAcc: unknown, ecAcc: unknown, hasA: unknown): unknown {
  if ((i >= nblks)) {
    return [
      xaAirListToVec(reverse(useAcc)),
      xaAirListToVec(reverse(defAcc)),
      xaAirListToVec(reverse(paramAcc)),
      xaAirListToVec(reverse(ecAcc)),
      hasA
    ];
  } else {
    const blk = al_vec_ref(blks, i);
    const minsts = al_vec_ref(blk, 4n);
    const ud = xaAirRaLivBm4BlkUd(minsts, 0n, al_len(minsts), 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, hasA);
    if ((ud === null)) {
      return null;
    } else {
      const pBm = xaAirRaBm4FromList(al_vec_ref(blk, 3n), 0n, 0n, 0n, 0n);
      if ((pBm === null)) {
        return null;
      } else {
        const ecMap = xaAirRaLivBm4EcMap(al_vec_ref(blk, 6n), null);
        if ((ecMap === null)) {
          return null;
        } else {
          return xaAirRaLivBm4Precompute(blks, al_wrap((i + 1n)), nblks, cons(nth(0n, ud), useAcc), cons(nth(1n, ud), defAcc), cons(pBm, paramAcc), cons(ecMap, ecAcc), nth(2n, ud));
        }
      }
    }
  }
}

/**
 * 240-bit live-out of a block over its successors `succs` (live-in words `st[4s..4s+3]`) into the scratch slots
 * `st[9n..9n+3]`.
 */
// local
/** @unique st: !i64-vec, -> !i64-vec */
function xaAirRaLivBm4Out(succs: unknown, n: unknown, paramVec: unknown, ecMap: unknown, a0: unknown, a1: unknown, a2: unknown, a3: unknown, st: bigint[]): bigint[] {
  if ((succs === null)) {
    const x = al_wrap((9n * n));
    return i64VecSet(
      i64VecSet(i64VecSet(i64VecSet(st, x, a0), al_wrap((x + 1n)), a1), al_wrap((x + 2n)), a2),
      al_wrap((x + 3n)),
      a3
    );
  } else {
    const s = head(succs);
    if (((s >= 0n) && (s < n))) {
      const sp = al_vec_ref(paramVec, s);
      const ec = (vecp(ecMap) ? null : xaAirRaAlistGetInt(s, ecMap));
      const b = al_wrap((4n * s));
      const e0 = (xaAirRaBmAndnot(al_vec_ref(st, b), al_vec_ref(sp, 0n)) | ((ec === null) ? 0n : al_vec_ref(ec, 0n)));
      const e1 = (xaAirRaBmAndnot(al_vec_ref(st, al_wrap((b + 1n))), al_vec_ref(sp, 1n)) | ((ec === null) ? 0n : al_vec_ref(ec, 1n)));
      const e2 = (xaAirRaBmAndnot(al_vec_ref(st, al_wrap((b + 2n))), al_vec_ref(sp, 2n)) | ((ec === null) ? 0n : al_vec_ref(ec, 2n)));
      const e3 = (xaAirRaBmAndnot(al_vec_ref(st, al_wrap((b + 3n))), al_vec_ref(sp, 3n)) | ((ec === null) ? 0n : al_vec_ref(ec, 3n)));
      return xaAirRaLivBm4Out(tail(succs), n, paramVec, ecMap, (a0 | e0), (a1 | e1), (a2 | e2), (a3 | e3), st);
    } else {
      return xaAirRaLivBm4Out(tail(succs), n, paramVec, ecMap, a0, a1, a2, a3, st);
    }
  }
}

/** 240-bit worklist (see the bitmask solver section comment, W = 4). */
// local
/** @unique st: !i64-vec */
function xaAirRaLivBm4WlLoop(q: unknown, wl: unknown, k: unknown, e: unknown, blks: unknown, n: unknown, useVec: unknown, defVec: unknown, paramVec: unknown, ecVec: unknown, pv: unknown, st: bigint[], iters: unknown, maxIters: unknown): unknown {
  if ((k < e)) {
    const b = al_vec_ref(pv, al_wrap((al_wrap((2n * n)) + k)));
    if ((wl >= 0n)) {
      const bit = al_wrap((1n << (b & 63n)));
      if (((wl & bit) === 0n)) {
        return xaAirRaLivBm4WlLoop(xaAirRaQPush(b, q), (wl | bit), al_wrap((k + 1n)), e, blks, n, useVec, defVec, paramVec, ecVec, pv, st, iters, maxIters);
      } else {
        return xaAirRaLivBm4WlLoop(q, wl, al_wrap((k + 1n)), e, blks, n, useVec, defVec, paramVec, ecVec, pv, st, iters, maxIters);
      }
    } else if ((al_vec_ref(st, al_wrap((al_wrap((8n * n)) + b))) === 0n)) {
      return xaAirRaLivBm4WlLoop(xaAirRaQPush(b, q), wl, al_wrap((k + 1n)), e, blks, n, useVec, defVec, paramVec, ecVec, pv, i64VecSet(st, al_wrap((al_wrap((8n * n)) + b)), 1n), iters, maxIters);
    } else {
      return xaAirRaLivBm4WlLoop(q, wl, al_wrap((k + 1n)), e, blks, n, useVec, defVec, paramVec, ecVec, pv, st, iters, maxIters);
    }
  } else if (al_truthy(xaAirRaQEmptyP(q))) {
    return [st, iters, null];
  } else if (((maxIters > 0n) && (iters >= maxIters))) {
    return [st, iters, true];
  } else {
    const pop = xaAirRaQPop(q);
    const bid = head(pop);
    const q1 = tail(pop);
    const st1: bigint[] = ((wl < 0n) ? i64VecSet(st, al_wrap((al_wrap((8n * n)) + bid)), 0n) : st); // !unique
    const st2: bigint[] = xaAirRaLivBm4Out(al_vec_ref(al_vec_ref(blks, bid), 5n), n, paramVec, al_vec_ref(ecVec, bid), 0n, 0n, 0n, 0n, st1); // !unique
    const x = al_wrap((9n * n));
    const no0 = al_vec_ref(st2, x);
    const no1 = al_vec_ref(st2, al_wrap((x + 1n)));
    const no2 = al_vec_ref(st2, al_wrap((x + 2n)));
    const no3 = al_vec_ref(st2, al_wrap((x + 3n)));
    const uv = al_vec_ref(useVec, bid);
    const dv = al_vec_ref(defVec, bid);
    const ni0 = (al_vec_ref(uv, 0n) | xaAirRaBmAndnot(no0, al_vec_ref(dv, 0n)));
    const ni1 = (al_vec_ref(uv, 1n) | xaAirRaBmAndnot(no1, al_vec_ref(dv, 1n)));
    const ni2 = (al_vec_ref(uv, 2n) | xaAirRaBmAndnot(no2, al_vec_ref(dv, 2n)));
    const ni3 = (al_vec_ref(uv, 3n) | xaAirRaBmAndnot(no3, al_vec_ref(dv, 3n)));
    const ib = al_wrap((4n * bid));
    const ob = al_wrap((al_wrap((4n * n)) + ib));
    const inSame = (
      al_bool((ni0 === al_vec_ref(st2, ib))) &&
      (
        al_bool((ni1 === al_vec_ref(st2, al_wrap((ib + 1n))))) &&
        (
          al_bool((ni2 === al_vec_ref(st2, al_wrap((ib + 2n))))) &&
          al_bool((ni3 === al_vec_ref(st2, al_wrap((ib + 3n)))))
        )
      )
    );
    const outSame = (
      al_bool((no0 === al_vec_ref(st2, ob))) &&
      (
        al_bool((no1 === al_vec_ref(st2, al_wrap((ob + 1n))))) &&
        (
          al_bool((no2 === al_vec_ref(st2, al_wrap((ob + 2n))))) &&
          al_bool((no3 === al_vec_ref(st2, al_wrap((ob + 3n)))))
        )
      )
    );
    const st3: bigint[] = (
      al_truthy(outSame)
        ? st2
        : i64VecSet(
          i64VecSet(i64VecSet(i64VecSet(st2, ob, no0), al_wrap((ob + 1n)), no1), al_wrap((ob + 2n)), no2),
          al_wrap((ob + 3n)),
          no3
        )
    ); // !unique
    const st4: bigint[] = (
      al_truthy(inSame)
        ? st3
        : i64VecSet(
          i64VecSet(i64VecSet(i64VecSet(st3, ib, ni0), al_wrap((ib + 1n)), ni1), al_wrap((ib + 2n)), ni2),
          al_wrap((ib + 3n)),
          ni3
        )
    ); // !unique
    const wl1 = ((wl < 0n) ? wl : xaAirRaBmAndnot(wl, al_wrap((1n << (bid & 63n)))));
    if (al_truthy(inSame)) {
      return xaAirRaLivBm4WlLoop(q1, wl1, 0n, 0n, blks, n, useVec, defVec, paramVec, ecVec, pv, st4, al_wrap((iters + 1n)), maxIters);
    } else {
      return xaAirRaLivBm4WlLoop(q1, wl1, xaAirRaLpStart(pv, bid), al_vec_ref(pv, bid), blks, n, useVec, defVec, paramVec, ecVec, pv, st4, al_wrap((iters + 1n)), maxIters);
    }
  }
}

/**
 * Decodes the 4-word sets of blocks [i, n) at word base `base` of a 240-bit solver state `st` into canonical
 * ascending integer-set lists (a block vector).
 */
export function xaAirRaLivBm4Decode(st: unknown, base: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const k = al_wrap((base + al_wrap((4n * i))));
    return xaAirRaLivBm4Decode(st, base, al_wrap((i + 1n)), n, cons(
      reverse(
        xaAirRaBmToListRev(
          al_vec_ref(st, al_wrap((k + 3n))),
          180n,
          xaAirRaBmToListRev(
            al_vec_ref(st, al_wrap((k + 2n))),
            120n,
            xaAirRaBmToListRev(
              al_vec_ref(st, al_wrap((k + 1n))),
              60n,
              xaAirRaBmToListRev(al_vec_ref(st, k), 0n, null)
            )
          )
        )
      ),
      acc
    ));
  }
}

/**
 * General-solver liveness of `mfn` reporting the arena presence `has-a` found by a bitmask precompute (the fallback of
 * the bitmask solvers for functions whose state vector would exceed the in-place size cap).
 */
export function xaAirRaLivenessGeneralHa(mfn: unknown, order: unknown, maxIters: unknown, hasA: unknown): unknown {
  const g = xaAirRaLivenessGeneral(mfn, order, maxIters);
  return [nth(0n, g), nth(1n, g), nth(2n, g), nth(3n, g), hasA];
}

/** Stage-0 macro expanding one fixed-width (W = 2/4 words) bitmask liveness branch with zero indirection. */
// macro
export function xaAirRaLivBmDispatch(w: unknown, maxBlks: unknown, preFn: unknown, wlFn: unknown, decFn: unknown): unknown {
  const pre = sym("pre#");
  const front = sym("front#");
  const wl = sym("wl#");
  const eff = sym("eff#");
  const res = sym("res#");
  const st = sym("st#");
  return [sym("let"), [[pre, [preFn, sym("blks"), 0n, sym("nblks"), null, null, null, null, null]]], [sym("cond"), [[sym("null"), pre], [sym("xa-air-ra-liveness-general"), sym("mfn"), sym("order"), sym("max-iters")]], [[sym("fx>"), sym("nblks"), maxBlks], [sym("xa-air-ra-liveness-general-ha"), sym("mfn"), sym("order"), sym("max-iters"), [sym("nth"), 4n, pre]]], [true, [sym("let*"), [[front, [sym("reverse"), sym("order")]], [wl, [sym("xa-air-ra-liv-st-wl"), front, sym("nblks")]], [eff, [sym("if"), [sym("and"), [sym("numberp"), sym("max-iters")], [sym("fx>"), sym("max-iters"), 0n]], sym("max-iters"), [sym("fx*"), sym("nblks"), 32n]]], [res, [wlFn, [sym("cons"), front, null], wl, 0n, 0n, sym("blks"), sym("nblks"), [sym("nth"), 0n, pre], [sym("nth"), 1n, pre], [sym("nth"), 2n, pre], [sym("nth"), 3n, pre], [sym("xa-air-ra-liv-preds-pv"), sym("blks"), sym("nblks")], [sym("xa-air-ra-liv-st-new"), front, wl, w, sym("nblks")], 0n, eff]], [st, [sym("nth"), 0n, res]]], [sym("list"), [decFn, st, 0n, 0n, sym("nblks"), null], [decFn, st, [sym("fx*"), w, sym("nblks")], 0n, sym("nblks"), null], [sym("nth"), 1n, res], [sym("nth"), 2n, res], [sym("nth"), 4n, pre]]]]]];
}

/** Sets bit `v` in `(nw+1)`-word `!i64-vec` `bv` (slot `nw` marks out-of-range); returns updated `bv`. */
// local
/** @unique bv: !i64-vec, -> !i64-vec */
function xaAirRaBmnSet(bv: bigint[], v: unknown, nw: bigint, lim: bigint): bigint[] {
  if (((!numberp(v)) || (v < 0n) || (v >= lim))) {
    return i64VecSet(bv, nw, 1n);
  } else {
    const w = al_wrap(al_div(v, 60n));
    const b = al_wrap((v - al_wrap((w * 60n))));
    return i64VecSet(bv, w, (al_vec_ref(bv, w) | al_wrap((1n << (b & 63n)))));
  }
}

/** Fused single-function `!i64-vec` block use/def scanner (keeps both `uv` and `dv` uniquely owned without borrows). */
// local
/** @unique uv: !i64-vec, dv: !i64-vec */
function xaAirRaLivBmnBlkUd(minsts: unknown, i: bigint, n: bigint, nw: bigint, lim: bigint, uops: unknown, dops: unknown, uv: bigint[], dv: bigint[], hasA: unknown): unknown {
  if (pairp(uops)) {
    const v = al_vec_ref(head(uops), 1n);
    if (((!numberp(v)) || (v < 0n) || (v >= lim))) {
      return xaAirRaLivBmnBlkUd(minsts, i, n, nw, lim, tail(uops), dops, i64VecSet(uv, nw, 1n), dv, hasA);
    } else {
      const w = al_wrap(al_div(v, 60n));
      const bit = al_wrap((1n << (al_wrap((v - al_wrap((w * 60n)))) & 63n)));
      return xaAirRaLivBmnBlkUd(minsts, i, n, nw, lim, tail(uops), dops, (((al_vec_ref(dv, w) & bit) === 0n) ? i64VecSet(uv, w, (al_vec_ref(uv, w) | bit)) : uv), dv, hasA);
    }
  } else if (pairp(dops)) {
    return xaAirRaLivBmnBlkUd(minsts, i, n, nw, lim, null, tail(dops), uv, xaAirRaBmnSet(dv, al_vec_ref(head(dops), 1n), nw, lim), hasA);
  } else if ((i >= n)) {
    if (((al_vec_ref(uv, nw) === 0n) && (al_vec_ref(dv, nw) === 0n))) {
      return [uv, dv, hasA];
    } else {
      return null;
    }
  } else {
    const mi = al_vec_ref(minsts, i);
    return xaAirRaLivBmnBlkUd(minsts, al_wrap((i + 1n)), n, nw, lim, al_vec_ref(mi, 1n), al_vec_ref(mi, 2n), uv, dv, (al_truthy(hasA) ? hasA : al_bool((!((al_vec_ref(mi, 4n) & 16n) === 0n)))));
  }
}

/** Encodes vreg list `xs` into an `(nw+1)`-word `!i64-vec` (slot `nw` flags OOB). */
// local
/** @unique bv: !i64-vec, -> !i64-vec */
function xaAirRaBmnFromList(xs: unknown, nw: bigint, lim: bigint, bv: bigint[]): bigint[] {
  if ((xs === null)) {
    return bv;
  } else {
    return xaAirRaBmnFromList(tail(xs), nw, lim, xaAirRaBmnSet(bv, head(xs), nw, lim));
  }
}

/** Encodes edge-copy source vreg IDs into `(nw+1)`-word `!i64-vec` `bv` (slot `nw` flags OOB). */
// local
/** @unique bv: !i64-vec, -> !i64-vec */
function xaAirRaLivBmnEcSrcs(pairs: unknown, nw: bigint, lim: bigint, bv: bigint[]): bigint[] {
  if ((pairs === null)) {
    return bv;
  } else {
    return xaAirRaLivBmnEcSrcs(tail(pairs), nw, lim, xaAirRaBmnSet(bv, tail(head(pairs)), nw, lim));
  }
}

/** Bitwise-ORs `nw` words of `b` into `!i64-vec` `a`. */
// local
/** @unique a: !i64-vec, -> !i64-vec */
function xaAirRaBmnOrInto(w: bigint, nw: bigint, a: bigint[], b: unknown): bigint[] {
  if ((w >= nw)) {
    return a;
  } else {
    return xaAirRaBmnOrInto(al_wrap((w + 1n)), nw, i64VecSet(a, w, (al_vec_ref(a, w) | al_vec_ref(b, w))), b);
  }
}

/** Builds a per-successor assoc list of `nw`-word edge-copy source `i64-vec`s, or nil on out-of-range. */
// local
function xaAirRaLivBmnEcMap(ecs: unknown, nw: bigint, lim: bigint, ecMap: unknown): unknown {
  if ((ecs === null)) {
    if ((ecMap === null)) {
      return [];
    } else {
      return ecMap;
    }
  } else {
    const e = head(ecs);
    const sbid = nth(0n, e);
    const srcs: bigint[] = xaAirRaLivBmnEcSrcs(nth(1n, e), nw, lim, new Array(al_idx(al_wrap((nw + 1n)))).fill(0n)); // !unique
    if ((!(al_vec_ref(srcs, nw) === 0n))) {
      return null;
    } else {
      const prev = (vecp(ecMap) ? null : xaAirRaAlistGetInt(sbid, ecMap));
      const merged = ((prev === null) ? srcs : xaAirRaBmnOrInto(0n, nw, srcs, prev));
      return xaAirRaLivBmnEcMap(tail(ecs), nw, lim, xaAirRaAlistPutInt(sbid, merged, (vecp(ecMap) ? null : ecMap), null));
    }
  }
}

/** Precomputes `nw`-word bitmask tables and arena presence across all blocks. */
// local
function xaAirRaLivBmnPre(blks: unknown, i: bigint, nblks: bigint, nw: bigint, lim: bigint, useAcc: unknown, defAcc: unknown, paramAcc: unknown, ecAcc: unknown, hasA: unknown): unknown {
  if ((i >= nblks)) {
    return [
      xaAirListToVec(reverse(useAcc)),
      xaAirListToVec(reverse(defAcc)),
      xaAirListToVec(reverse(paramAcc)),
      xaAirListToVec(reverse(ecAcc)),
      hasA
    ];
  } else {
    const blk = al_vec_ref(blks, i);
    const minsts = al_vec_ref(blk, 4n);
    const ud = xaAirRaLivBmnBlkUd(minsts, 0n, al_len(minsts), nw, lim, null, null, new Array(al_idx(al_wrap((nw + 1n)))).fill(0n), new Array(al_idx(al_wrap((nw + 1n)))).fill(0n), hasA);
    if ((ud === null)) {
      return null;
    } else {
      const pBm = xaAirRaBmnFromList(al_vec_ref(blk, 3n), nw, lim, new Array(al_idx(al_wrap((nw + 1n)))).fill(0n));
      if ((!(al_vec_ref(pBm, nw) === 0n))) {
        return null;
      } else {
        const ecMap = xaAirRaLivBmnEcMap(al_vec_ref(blk, 6n), nw, lim, null);
        if ((ecMap === null)) {
          return null;
        } else {
          return xaAirRaLivBmnPre(blks, al_wrap((i + 1n)), nblks, nw, lim, cons(nth(0n, ud), useAcc), cons(nth(1n, ud), defAcc), cons(pBm, paramAcc), cons(ecMap, ecAcc), nth(2n, ud));
        }
      }
    }
  }
}

/** Zeros `nw` scratch words starting at `scr` in `!i64-vec` `st`. */
// local
/** @unique st: !i64-vec, -> !i64-vec */
function xaAirRaLivBmnZero(j: bigint, nw: bigint, scr: bigint, st: bigint[]): bigint[] {
  if ((j >= nw)) {
    return st;
  } else {
    return xaAirRaLivBmnZero(al_wrap((j + 1n)), nw, scr, i64VecSet(st, al_wrap((scr + j)), 0n));
  }
}

/** ORs one successor's `(live-in(s) & ~param(s)) | ec(b->s)` into scratch `[scr, scr + nw)`. */
// local
/** @unique st: !i64-vec, -> !i64-vec */
function xaAirRaLivBmnOrSucc(j: bigint, nw: bigint, sbase: bigint, scr: bigint, sp: unknown, ec: unknown, st: bigint[]): bigint[] {
  if ((j >= nw)) {
    return st;
  } else {
    const e = (xaAirRaBmAndnot(al_vec_ref(st, al_wrap((sbase + j))), al_vec_ref(sp, j)) | ((ec === null) ? 0n : al_vec_ref(ec, j)));
    const cur = al_vec_ref(st, al_wrap((scr + j)));
    const nv = (cur | e);
    return xaAirRaLivBmnOrSucc(al_wrap((j + 1n)), nw, sbase, scr, sp, ec, ((nv === cur) ? st : i64VecSet(st, al_wrap((scr + j)), nv)));
  }
}

/** Accumulates `nw`-word live-out over successors `succs` into scratch `[scr, scr + nw)`. */
// local
/** @unique st: !i64-vec, -> !i64-vec */
function xaAirRaLivBmnOut(succs: unknown, n: bigint, nw: bigint, scr: bigint, paramVec: unknown, ecMap: unknown, st: bigint[]): bigint[] {
  if ((succs === null)) {
    return st;
  } else {
    const s = head(succs);
    if (((s >= 0n) && (s < n))) {
      const sp = al_vec_ref(paramVec, s);
      const ec = (vecp(ecMap) ? null : xaAirRaAlistGetInt(s, ecMap));
      return xaAirRaLivBmnOut(tail(succs), n, nw, scr, paramVec, ecMap, xaAirRaLivBmnOrSucc(0n, nw, al_wrap((nw * s)), scr, sp, ec, st));
    } else {
      return xaAirRaLivBmnOut(tail(succs), n, nw, scr, paramVec, ecMap, st);
    }
  }
}

/** Commits scratch live-out and recomputes live-in for block `bid`, setting `st[scr]` to 1 iff live-in changed. */
// local
/** @unique st: !i64-vec, -> !i64-vec */
function xaAirRaLivBmnCommit(j: bigint, nw: bigint, ib: bigint, ob: bigint, scr: bigint, uv: unknown, dv: unknown, chg: bigint, st: bigint[]): bigint[] {
  if ((j >= nw)) {
    return i64VecSet(st, scr, chg);
  } else {
    const no = al_vec_ref(st, al_wrap((scr + j)));
    const ni = (al_vec_ref(uv, j) | xaAirRaBmAndnot(no, al_vec_ref(dv, j)));
    const oi = al_vec_ref(st, al_wrap((ib + j)));
    const oo = al_vec_ref(st, al_wrap((ob + j)));
    const st1: bigint[] = ((no === oo) ? st : i64VecSet(st, al_wrap((ob + j)), no)); // !unique
    const st2: bigint[] = ((ni === oi) ? st1 : i64VecSet(st1, al_wrap((ib + j)), ni)); // !unique
    return xaAirRaLivBmnCommit(al_wrap((j + 1n)), nw, ib, ob, scr, uv, dv, ((ni === oi) ? chg : 1n), st2);
  }
}

/** General `nw`-word FIFO worklist liveness solver (same termination/truncation contract as 60/120/240-bit solvers). */
// local
/** @unique st: !i64-vec */
function xaAirRaLivBmnWl(q: unknown, wl: unknown, k: bigint, e: bigint, cx: unknown, st: bigint[], iters: bigint): unknown {
  const blks = al_vec_ref(cx, 0n);
  const n = al_vec_ref(cx, 1n);
  const nw = al_vec_ref(cx, 2n);
  const fbase = al_vec_ref(cx, 3n);
  const scr = al_vec_ref(cx, 4n);
  const pv = al_vec_ref(cx, 9n);
  const maxIters = al_vec_ref(cx, 10n);
  if ((k < e)) {
    const b = al_vec_ref(pv, al_wrap((al_wrap((2n * n)) + k)));
    if ((wl >= 0n)) {
      const bit = al_wrap((1n << (b & 63n)));
      if (((wl & bit) === 0n)) {
        return xaAirRaLivBmnWl(xaAirRaQPush(b, q), (wl | bit), al_wrap((k + 1n)), e, cx, st, iters);
      } else {
        return xaAirRaLivBmnWl(q, wl, al_wrap((k + 1n)), e, cx, st, iters);
      }
    } else if ((al_vec_ref(st, al_wrap((fbase + b))) === 0n)) {
      return xaAirRaLivBmnWl(xaAirRaQPush(b, q), wl, al_wrap((k + 1n)), e, cx, i64VecSet(st, al_wrap((fbase + b)), 1n), iters);
    } else {
      return xaAirRaLivBmnWl(q, wl, al_wrap((k + 1n)), e, cx, st, iters);
    }
  } else if (al_truthy(xaAirRaQEmptyP(q))) {
    return [st, iters, null];
  } else if (((maxIters > 0n) && (iters >= maxIters))) {
    return [st, iters, true];
  } else {
    const pop = xaAirRaQPop(q);
    const bid = head(pop);
    const q1 = tail(pop);
    const st1: bigint[] = ((wl < 0n) ? i64VecSet(st, al_wrap((fbase + bid)), 0n) : st); // !unique
    const st2: bigint[] = xaAirRaLivBmnOut(al_vec_ref(al_vec_ref(blks, bid), 5n), n, nw, scr, al_vec_ref(cx, 7n), al_vec_ref(al_vec_ref(cx, 8n), bid), xaAirRaLivBmnZero(0n, nw, scr, st1)); // !unique
    const ib = al_wrap((nw * bid));
    const ob = al_wrap((al_wrap((nw * n)) + ib));
    const st3: bigint[] = xaAirRaLivBmnCommit(0n, nw, ib, ob, scr, al_vec_ref(al_vec_ref(cx, 5n), bid), al_vec_ref(al_vec_ref(cx, 6n), bid), 0n, st2); // !unique
    const chg = al_vec_ref(st3, scr);
    const wl1 = ((wl < 0n) ? wl : xaAirRaBmAndnot(wl, al_wrap((1n << (bid & 63n)))));
    if ((chg === 0n)) {
      return xaAirRaLivBmnWl(q1, wl1, 0n, 0n, cx, st3, al_wrap((iters + 1n)));
    } else {
      return xaAirRaLivBmnWl(q1, wl1, xaAirRaLpStart(pv, bid), al_vec_ref(pv, bid), cx, st3, al_wrap((iters + 1n)));
    }
  }
}

/** Decodes `nw` words at `[k, k + nw)` into a reversed ascending integer list. */
// local
function xaAirRaLivBmnDecWords(st: unknown, k: bigint, w: bigint, nw: bigint, acc: unknown): unknown {
  if ((w >= nw)) {
    return acc;
  } else {
    return xaAirRaLivBmnDecWords(st, k, al_wrap((w + 1n)), nw, xaAirRaBmToListRev(al_vec_ref(st, al_wrap((k + w))), al_wrap((60n * w)), acc));
  }
}

/** Decodes `nw`-word sets of blocks `[i, n)` at word base `base` into canonical ascending integer-set lists. */
// local
function xaAirRaLivBmnDecode(st: unknown, base: bigint, nw: bigint, i: bigint, n: bigint, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaAirRaLivBmnDecode(st, base, nw, al_wrap((i + 1n)), n, cons(reverse(xaAirRaLivBmnDecWords(st, al_wrap((base + al_wrap((nw * i)))), 0n, nw, null)), acc));
  }
}

/** General `nw`-word bitmask liveness driver for `240 < nv <= 2400` when state size fits within 4000 slots. */
// local
function xaAirRaLivenessBmn(mfn: unknown, blks: unknown, nblks: bigint, nw: bigint, order: unknown, maxIters: unknown): unknown {
  const lim = al_wrap((60n * nw));
  const pre = xaAirRaLivBmnPre(blks, 0n, nblks, nw, lim, null, null, null, null, null);
  if ((pre === null)) {
    return xaAirRaLivenessGeneral(mfn, order, maxIters);
  } else {
    const front = reverse(order);
    const wl = xaAirRaLivStWl(front, nblks);
    const eff = ((numberp(maxIters) && (maxIters > 0n)) ? maxIters : al_wrap((nblks * 32n)));
    const fbase = al_wrap((al_wrap((2n * nw)) * nblks));
    const cx = [
      blks,
      nblks,
      nw,
      fbase,
      al_wrap((fbase + nblks)),
      nth(0n, pre),
      nth(1n, pre),
      nth(2n, pre),
      nth(3n, pre),
      xaAirRaLivPredsPv(blks, nblks),
      eff
    ];
    const res = xaAirRaLivBmnWl(cons(front, null), wl, 0n, 0n, cx, xaAirRaLivStNew(front, wl, nw, nblks), 0n);
    const st = nth(0n, res);
    return [
      xaAirRaLivBmnDecode(st, 0n, nw, 0n, nblks, null),
      xaAirRaLivBmnDecode(st, al_wrap((nw * nblks)), nw, 0n, nblks, null),
      nth(1n, res),
      nth(2n, res),
      nth(4n, pre)
    ];
  }
}

/**
 * Top-level liveness entry point dispatching to 60-bit, 120-bit, 240-bit, or general W-word bitmask solvers before
 * falling back to sorted integer sets; returns `(live-in live-out iters truncated-p has-arena-p)`.
 */
export function xaAirRaLiveness(mfn: unknown, order: unknown, maxIters: unknown): unknown {
  const blks = al_vec_ref(mfn, 3n);
  const nblks = al_len(blks);
  const vregs = al_vec_ref(mfn, 2n);
  const nv = al_len(vregs);
  if ((nblks === 0n)) {
    return [[], [], 0n, null, null];
  } else if (((nv <= 60n) && al_truthy(xaAirRaLivVregsLimOkP(vregs, 0n, nv, 60n)))) {
    const pre = xaAirRaLivBmPrecomputeLoop(blks, 0n, nblks, null, null, null, null, null);
    if ((pre === null)) {
      return xaAirRaLivenessGeneral(mfn, order, maxIters);
    } else if ((nblks > 1333n)) {
      return xaAirRaLivenessGeneralHa(mfn, order, maxIters, nth(4n, pre));
    } else {
      const initFront = reverse(order);
      const wl = xaAirRaLivStWl(initFront, nblks);
      const effMax = ((numberp(maxIters) && (maxIters > 0n)) ? maxIters : al_wrap((nblks * 32n)));
      const res = xaAirRaLivBmWlLoop(cons(initFront, null), wl, 0n, 0n, blks, nblks, nth(0n, pre), nth(1n, pre), nth(2n, pre), nth(3n, pre), xaAirRaLivPredsPv(blks, nblks), xaAirRaLivStNew(initFront, wl, 1n, nblks), 0n, effMax);
      const sets = xaAirRaLivBmDecode(0n, nblks, nth(0n, res), null, null);
      return [head(sets), tail(sets), nth(1n, res), nth(2n, res), nth(4n, pre)];
    }
  } else if (((nv <= 120n) && al_truthy(xaAirRaLivVregsLimOkP(vregs, 0n, nv, 120n)))) {
    return xaAirRaLivBmDispatch(2n, 799n, xaAirRaLivBm2Precompute, xaAirRaLivBm2WlLoop, xaAirRaLivBm2Decode);
  } else if (((nv <= 240n) && al_truthy(xaAirRaLivVregsLimOkP(vregs, 0n, nv, 240n)))) {
    return xaAirRaLivBmDispatch(4n, 443n, xaAirRaLivBm4Precompute, xaAirRaLivBm4WlLoop, xaAirRaLivBm4Decode);
  } else if (((nv <= 2400n) &&
    al_truthy((() => {
      const nw = al_wrap(al_div(al_wrap((nv + 59n)), 60n));
      return (
        (al_wrap((al_wrap((al_wrap((al_wrap((2n * nw)) * nblks)) + nblks)) + nw)) <= 4000n)
          ? xaAirRaLivVregsLimOkP(vregs, 0n, nv, al_wrap((60n * nw)))
          : null
      );
    })()))) {
    return xaAirRaLivenessBmn(mfn, blks, nblks, al_wrap(al_div(al_wrap((nv + 59n)), 60n)), order, maxIters);
  } else {
    return xaAirRaLivenessGeneral(mfn, order, maxIters);
  }
}

/** Accessor for the virtual register ID of a live interval. */
export function xaAirRaIvVid(iv: unknown): unknown {
  return al_vec_ref(iv, 0n);
}

/** Accessor for the first linear program position where the interval is live (`-1` if unreferenced). */
export function xaAirRaIvStart(iv: unknown): unknown {
  return al_vec_ref(iv, 2n);
}

/**
 * Accessor for crossed call, safepoint and clobber positions. Checked intervals carry a list; allocator records
 * carry nil, `crossed` or `csp` (includes a cold safepoint); `span` means only the linear span is known.
 */
export function xaAirRaIvXp(iv: unknown): unknown {
  if ((al_len(iv) > 11n)) {
    return al_vec_ref(iv, 11n);
  } else {
    return sym("span");
  }
}

/** Accessor for the vregs edge-copied into this interval's block parameter (its copy sources), or nil. */
export function xaAirRaIvEin(iv: unknown): unknown {
  if ((al_len(iv) > 12n)) {
    return al_vec_ref(iv, 12n);
  } else {
    return null;
  }
}

/** Accessor for the block parameters this interval's vreg is edge-copied into, or nil. */
export function xaAirRaIvEout(iv: unknown): unknown {
  if ((al_len(iv) > 13n)) {
    return al_vec_ref(iv, 13n);
  } else {
    return null;
  }
}

/**
 * Accessor for the exact live ranges `((lo . hi) ...)` (ascending, disjoint, closed), or the single span range when the
 * record carries none (single-block and fast-allocator intervals).
 */
export function xaAirRaIvRanges(iv: unknown): unknown {
  const rs = ((al_len(iv) > 14n) ? al_vec_ref(iv, 14n) : null);
  if ((rs === null)) {
    return [cons(al_vec_ref(iv, 2n), al_vec_ref(iv, 3n))];
  } else {
    return rs;
  }
}

/** Accessor for the copy-class root: the single-def vreg whose bits this pure re-typing copy holds, or nil. */
export function xaAirRaIvCroot(iv: unknown): unknown {
  if ((al_len(iv) > 15n)) {
    return al_vec_ref(iv, 15n);
  } else {
    return null;
  }
}

/**
 * Secondary tie of an interval (x86-64 commutative ops): the second operand, whose register the destination takes
 * when the first operand's is busy (the backend then operates on it in place), or nil.
 */
export function xaAirRaIvTied2(iv: unknown): unknown {
  if ((al_len(iv) > 17n)) {
    return al_vec_ref(iv, 17n);
  } else {
    return null;
  }
}

/** Copy-class identity of an interval: its class root when it is a pure copy, else its own vreg ID. */
export function xaAirRaIvClass(iv: unknown): unknown {
  const r = xaAirRaIvCroot(iv);
  if ((r === null)) {
    return al_vec_ref(iv, 0n);
  } else {
    return r;
  }
}

/** Accessor for the list of all built live intervals inside an `ra-ivinfo` bundle. */
export function xaAirRaIvinfoIvs(info: unknown): unknown {
  return al_vec_ref(info, 1n);
}

/** Accessor for the list of `(start . end)` hardware condition-flag live ranges. */
export function xaAirRaIvinfoFlagRanges(info: unknown): unknown {
  return al_vec_ref(info, 2n);
}

/** Accessor for the ordered list of linear safepoint instruction positions. */
export function xaAirRaIvinfoSafepoints(info: unknown): unknown {
  return al_vec_ref(info, 3n);
}

/** Accessor for the ordered list of linear non-tail call instruction positions. */
export function xaAirRaIvinfoCalls(info: unknown): unknown {
  return al_vec_ref(info, 4n);
}

/** Accessor for explicit `(pos . reg-list)` clobber records collected during interval numbering. */
export function xaAirRaIvinfoClobbers(info: unknown): unknown {
  return al_vec_ref(info, 5n);
}

/** Accessor for `(ae-pos res-vids closing-rid)` descriptors driving arena-exit root scrubbing. */
export function xaAirRaIvinfoArenaExits(info: unknown): unknown {
  return al_vec_ref(info, 6n);
}

/** Accessor for the map from block ID to `(blk-start . blk-end)` linear position bounds. */
export function xaAirRaIvinfoBlkSpans(info: unknown): unknown {
  return al_vec_ref(info, 7n);
}

/** Accessor for linear positions where a MIR op illegally clobbers live hardware flags. */
export function xaAirRaIvinfoFlagClobs(info: unknown): unknown {
  return al_vec_ref(info, 9n);
}

/** Accessor for the ascending cold-safepoint positions (nil for bundles built before the full interval walk). */
export function xaAirRaIvinfoCsps(info: unknown): unknown {
  if ((al_len(info) > 10n)) {
    return al_vec_ref(info, 10n);
  } else {
    return null;
  }
}

/**
 * Accessor for the soft fixed-operand uses `(reg pos . vid)` of non-call instructions, latest first (nil for bundles
 * built without the interval walk).
 */
export function xaAirRaIvinfoSoft(info: unknown): unknown {
  if ((al_len(info) > 11n)) {
    return al_vec_ref(info, 11n);
  } else {
    return null;
  }
}

/**
 * Accessor for the clobber structure built with the intervals for a target (records in compact crossing form with
 * clobber masks), or nil for the checker's bundles.
 */
export function xaAirRaIvinfoClobMap(info: unknown): unknown {
  if ((al_len(info) > 12n)) {
    return al_vec_ref(info, 12n);
  } else {
    return null;
  }
}

/**
 * Assign unique deterministic integer region IDs (1, 2, ...) to each arena-enter site (bid . idx)
 * Packs a `(bid, inst-idx)` arena-enter coordinate into a unique integer map key.
 */
export function xaAirRaArenaIdKey(bid: unknown, idx: unknown): unknown {
  return al_wrap((al_wrap((bid * 65536n)) + idx));
}

/** Scans one block's instructions and assigns sequential positive region IDs to each `h.arena.enter` site. */
export function xaAirRaAssignArenaIdsInsts(minsts: unknown, i: unknown, n: unknown, bid: unknown, nextRid: unknown, idMap: unknown): unknown {
  if ((i >= n)) {
    return cons(nextRid, idMap);
  } else {
    const fl = al_vec_ref(al_vec_ref(minsts, i), 4n);
    if ((!((fl & 16n) === 0n))) {
      return xaAirRaAssignArenaIdsInsts(minsts, al_wrap((i + 1n)), n, bid, al_wrap((nextRid + 1n)), mapPut(idMap, xaAirRaArenaIdKey(bid, i), nextRid));
    } else {
      return xaAirRaAssignArenaIdsInsts(minsts, al_wrap((i + 1n)), n, bid, nextRid, idMap);
    }
  }
}

/** Assigns deterministic integer arena region IDs across all blocks of a MIR function. */
export function xaAirRaAssignArenaIdsBlks(blks: unknown, i: unknown, n: unknown, nextRid: unknown, idMap: unknown): unknown {
  if ((i >= n)) {
    return idMap;
  } else {
    const blk = al_vec_ref(blks, i);
    const minsts = al_vec_ref(blk, 4n);
    const r = xaAirRaAssignArenaIdsInsts(minsts, 0n, al_len(minsts), i, nextRid, idMap);
    return xaAirRaAssignArenaIdsBlks(blks, al_wrap((i + 1n)), n, head(r), tail(r));
  }
}

/**
 * Forward CFG propagation of explicit arena region stack (list of enclosing rid ints, innermost at car).
 * Steps enclosing arena and catch stacks through a block's instructions, snapshotting `(hid astk cstk)` at each
 * `h.catch.enter` site (`ce-rem`: ascending `(inst-idx . handler-bid)`); returns `(vec astk cstk snapshots)`.
 */
export function xaAirRaArenaBlkStep(minsts: unknown, i: unknown, n: unknown, bid: unknown, idMap: unknown, astk: unknown, cstk: unknown, ceRem: unknown, hAcc: unknown): unknown {
  if ((i >= n)) {
    return [astk, cstk, reverse(hAcc)];
  } else {
    const fl = xaAirRaMinstFlags(al_vec_ref(minsts, i));
    const ceHit = (pairp(ceRem) && al_bool((head(head(ceRem)) === i)));
    const ceNext = (al_truthy(ceHit) ? tail(ceRem) : ceRem);
    const hAcc1 = (al_truthy(ceHit) ? cons([tail(head(ceRem)), astk, cstk], hAcc) : hAcc);
    const cstk1 = (al_truthy(ceHit) ? cons(tail(head(ceRem)), cstk) : ((!((fl & 128n) === 0n)) ? (pairp(cstk) ? tail(cstk) : null) : cstk));
    const astk1 = ((!((fl & 16n) === 0n)) ? (() => {
      const rid0 = (idMap.get(xaAirRaArenaIdKey(bid, i)) ?? null);
      const rid = ((rid0 === null) ? 1n : rid0);
      return cons(rid, astk);
    })() : ((!((fl & 32n) === 0n)) ? (pairp(astk) ? tail(astk) : null) : astk));
    return xaAirRaArenaBlkStep(minsts, al_wrap((i + 1n)), n, bid, idMap, astk1, cstk1, ceNext, hAcc1);
  }
}

/** Propagates handler entry arena and catch stacks captured at `h.catch.enter` sites to unvisited handlers. */
export function xaAirRaArenaPropHandlers(hEdges: unknown, nblks: unknown, arenaIn: unknown, cstkIn: unknown, q: unknown, vis: unknown): unknown {
  if ((hEdges === null)) {
    return [arenaIn, cstkIn, q, vis];
  } else {
    const he = head(hEdges);
    const s = nth(0n, he);
    const hAstk = nth(1n, he);
    const hCstk = nth(2n, he);
    if (((s >= 0n) && (s < nblks) && (!vis.has(s)))) {
      return xaAirRaArenaPropHandlers(tail(hEdges), nblks, mapPut(arenaIn, s, hAstk), mapPut(cstkIn, s, hCstk), xaAirRaQPush(s, q), mapPut(vis, s, true));
    } else {
      return xaAirRaArenaPropHandlers(tail(hEdges), nblks, arenaIn, cstkIn, q, vis);
    }
  }
}

/**
 * Propagates a block's exit arena and catch stacks to unvisited normal CFG successors on the BFS queue. Its
 * abnormal catch edges are not among them: their handlers enter with the snapshot of their own `h.catch.enter`.
 */
export function xaAirRaArenaPropSuccs(succs: unknown, outAstk: unknown, outCstk: unknown, nblks: unknown, arenaIn: unknown, cstkIn: unknown, q: unknown, vis: unknown): unknown {
  if ((succs === null)) {
    return [arenaIn, cstkIn, q, vis];
  } else {
    const s = head(succs);
    if (((s >= 0n) && (s < nblks) && (!vis.has(s)))) {
      return xaAirRaArenaPropSuccs(tail(succs), outAstk, outCstk, nblks, mapPut(arenaIn, s, outAstk), mapPut(cstkIn, s, outCstk), xaAirRaQPush(s, q), mapPut(vis, s, true));
    } else {
      return xaAirRaArenaPropSuccs(tail(succs), outAstk, outCstk, nblks, arenaIn, cstkIn, q, vis);
    }
  }
}

/** Forward CFG BFS computing each reachable block's entry arena region stack and active catch stack. */
export function xaAirRaArenaWlLoop(q: unknown, vis: unknown, blks: unknown, nblks: unknown, idMap: unknown, arenaIn: unknown, cstkIn: unknown): unknown {
  if (al_truthy(xaAirRaQEmptyP(q))) {
    return cons(arenaIn, cstkIn);
  } else {
    const pop = xaAirRaQPop(q);
    const bid = head(pop);
    const q1 = tail(pop);
    const blk = al_vec_ref(blks, bid);
    const inAstk = (arenaIn.get(bid) ?? null);
    const inCstk = (cstkIn.get(bid) ?? null);
    const minsts = xaAirRaMblkMinsts(blk);
    const step = xaAirRaArenaBlkStep(minsts, 0n, al_len(minsts), bid, idMap, inAstk, inCstk, xaAirRaMblkCatchEnters(blk), null);
    const r1 = xaAirRaArenaPropHandlers(al_vec_ref(step, 2n), nblks, arenaIn, cstkIn, q1, vis);
    const res = xaAirRaArenaPropSuccs(xaAirRaMblkNormSuccs(blk), al_vec_ref(step, 0n), al_vec_ref(step, 1n), nblks, al_vec_ref(r1, 0n), al_vec_ref(r1, 1n), al_vec_ref(r1, 2n), al_vec_ref(r1, 3n));
    return xaAirRaArenaWlLoop(al_vec_ref(res, 2n), al_vec_ref(res, 3n), blks, nblks, idMap, al_vec_ref(res, 0n), al_vec_ref(res, 1n));
  }
}

/** True when two arena region stacks are the same list of region ids. */
export function xaAirRaArenaStkEqP(a: unknown, b: unknown): unknown {
  if ((a === null)) {
    return al_bool((b === null));
  } else if ((b === null)) {
    return null;
  } else if ((!(head(a) === head(b)))) {
    return null;
  } else {
    return xaAirRaArenaStkEqP(tail(a), tail(b));
  }
}

/**
 * True when target block `s` is in range and was either never reached by the forward pass or reached with a
 * different region stack than `stk`, leaving its entry region undetermined.
 */
export function xaAirRaArenaSnapConflictP(s: unknown, stk: unknown, nblks: unknown, arenaIn: unknown): unknown {
  return (
    al_bool((s >= 0n)) &&
    (
      al_bool((s < nblks)) &&
      (
        al_bool((!arenaIn.has(s))) ||
        al_bool((!(al_truthy(xaAirRaArenaStkEqP((arenaIn.get(s) ?? null), stk)))))
      )
    )
  );
}

/** Returns the first handler block id whose `h.catch.enter` snapshot disagrees with its recorded entry stack, or nil. */
export function xaAirRaArenaHsnapConflictBlk(hsnaps: unknown, nblks: unknown, arenaIn: unknown): unknown {
  if ((hsnaps === null)) {
    return null;
  } else {
    const he = head(hsnaps);
    const s = nth(0n, he);
    if (al_truthy(xaAirRaArenaSnapConflictP(s, nth(1n, he), nblks, arenaIn))) {
      return s;
    } else {
      return xaAirRaArenaHsnapConflictBlk(tail(hsnaps), nblks, arenaIn);
    }
  }
}

/**
 * Returns the first normal successor block id whose recorded entry stack is missing or disagrees with `stk`, or nil.
 * A jump, branch or back edge into a handler is checked like any other edge; an abnormal catch edge is not in the
 * list, since its unwind leaves from inside the block and xa-air-ra-arena-hsnap-conflict-blk settles its snapshot.
 */
export function xaAirRaArenaSuccConflictBlk(succs: unknown, stk: unknown, nblks: unknown, arenaIn: unknown): unknown {
  if ((succs === null)) {
    return null;
  } else {
    const s = head(succs);
    if (((s < 0n) || (s >= nblks))) {
      return xaAirRaArenaSuccConflictBlk(tail(succs), stk, nblks, arenaIn);
    } else if (((!arenaIn.has(s)) || (!(al_truthy(xaAirRaArenaStkEqP((arenaIn.get(s) ?? null), stk)))))) {
      return s;
    } else {
      return xaAirRaArenaSuccConflictBlk(tail(succs), stk, nblks, arenaIn);
    }
  }
}

/**
 * Returns the target block id of the first merge reached with two different arena region stacks, else nil.
 * Checks `h.catch.enter` snapshots and normal edges (xa-air-ra-mblk-norm-succs) strictly over reached blocks, so an
 * unreachable `h.catch.enter` exempts nothing and no normal edge into a handler is skipped.
 */
export function xaAirRaArenaConflictBlk(blks: unknown, i: unknown, nblks: unknown, idMap: unknown, arenaIn: unknown, cstkIn: unknown): unknown {
  if ((i >= nblks)) {
    return null;
  } else if ((!arenaIn.has(i))) {
    return xaAirRaArenaConflictBlk(blks, al_wrap((i + 1n)), nblks, idMap, arenaIn, cstkIn);
  } else {
    const blk = al_vec_ref(blks, i);
    const minsts = xaAirRaMblkMinsts(blk);
    const step = xaAirRaArenaBlkStep(minsts, 0n, al_len(minsts), i, idMap, (arenaIn.get(i) ?? null), (cstkIn.get(i) ?? null), xaAirRaMblkCatchEnters(blk), null);
    const hc = xaAirRaArenaHsnapConflictBlk(al_vec_ref(step, 2n), nblks, arenaIn);
    if ((!(hc === null))) {
      return hc;
    } else {
      const sc = xaAirRaArenaSuccConflictBlk(xaAirRaMblkNormSuccs(blk), al_vec_ref(step, 0n), nblks, arenaIn);
      if ((!(sc === null))) {
        return sc;
      } else {
        return xaAirRaArenaConflictBlk(blks, al_wrap((i + 1n)), nblks, idMap, arenaIn, cstkIn);
      }
    }
  }
}

/**
 * Runs the forward region pass over a MIR block vector and returns `(id-map arena-in conflict-bid cstk-in)` without
 * refusing anything, so the allocator can raise the refusal while self-tests and checkers inspect conflicts cleanly.
 */
export function xaAirRaArenaCfgProbe(blks: unknown): unknown {
  const nblks = al_len(blks);
  if ((nblks === 0n)) {
    return [new Map(), new Map(), null, new Map()];
  } else {
    const idMap = xaAirRaAssignArenaIdsBlks(blks, 0n, nblks, 1n, new Map());
    if ((al_len(idMap) === 0n)) {
      return [idMap, new Map(), null, new Map()];
    } else {
      const initQ = xaAirRaQPush(0n, cons(null, null));
      const initVis = mapPut(new Map(), 0n, true);
      const wl = xaAirRaArenaWlLoop(initQ, initVis, blks, nblks, idMap, mapPut(new Map(), 0n, null), mapPut(new Map(), 0n, null));
      const arenaIn = head(wl);
      const cstkIn = tail(wl);
      return [idMap, arenaIn, xaAirRaArenaConflictBlk(blks, 0n, nblks, idMap, arenaIn, cstkIn), cstkIn];
    }
  }
}

/**
 * Builds the `(id-map . arena-in)` arena region context needed to tag arena-born vregs and exit sites, raising
 * when an edge disagrees about its target's stack. Guessing the first stack seen leaves dead roots of the other
 * region rooted into rewound memory, and widening every region into one lets the fast allocator zero live values.
 */
export function xaAirRaComputeArenaCfg(blks: unknown, order: unknown): unknown {
  const pr = xaAirRaArenaCfgProbe(blks);
  const bid = nth(2n, pr);
  if ((bid === null)) {
    return cons(nth(0n, pr), nth(1n, pr));
  } else {
    throw new Error(("air-ra: ambiguous arena region stack at block " + (al_str(bid) + (" (" + (al_str(xaAirRaMblkName(al_vec_ref(blks, bid))) + "): it is reached with two different enclosing with-arena regions")))));
  }
}

/** Marks non-parameter vregs live-in to any catch handler block as must-spill so unwinding restores them safely. */
export function xaAirRaComputeMustSpillLoop(blks: unknown, ord: unknown, liveIn: unknown, m: unknown): unknown {
  if ((ord === null)) {
    return m;
  } else {
    const bid = head(ord);
    const blk = al_vec_ref(blks, bid);
    if (al_truthy(al_vec_ref(blk, 7n))) {
      const lin = al_vec_ref(liveIn, bid);
      const ps = xaAirRaIsetFromList(al_vec_ref(blk, 3n));
      const nonp = xaAirRaIsetDiff(lin, ps);
      return xaAirRaComputeMustSpillLoop(blks, tail(ord), liveIn, xaAirRaWlSetLoop(nonp, m));
    } else {
      return xaAirRaComputeMustSpillLoop(blks, tail(ord), liveIn, m);
    }
  }
}

/** Widens a vreg's `[start, end]` linear span to include `pos`, initializing it if first seen. */
export function xaAirRaIvExtendSpan(vid: bigint, pos: bigint, spans: XaAirRaSpanMap): XaAirRaSpanMap {
  const sp = (spans.get(vid) ?? null);
  if ((sp === null)) {
    return mapPut(spans, vid, cons(pos, pos));
  } else {
    const s0 = head(sp);
    const e0 = tail(sp);
    if (((pos >= s0) && (pos <= e0))) {
      return spans;
    } else {
      return mapPut(spans, vid, cons(xaAirRaMin2(s0, pos), xaAirRaMax2(e0, pos)));
    }
  }
}

/**
 * Records a vreg's span start at its first sighting; the forward interval walk visits positions in non-decreasing
 * order, so the first sighting is the minimum (span ends are found by the reverse pass `xa-air-ra-iv-rev-blks`).
 */
export function xaAirRaIvNoteStart(vid: bigint, pos: bigint, starts: XaAirRaIntMap): XaAirRaIntMap {
  if (starts.has(vid)) {
    return starts;
  } else {
    return mapPut(starts, vid, pos);
  }
}

/**
 * Start update for an early-clobber def at `ipos`: the only event that can sit below an already-recorded start,
 * namely a normal def (`ipos+1`) of the same vreg listed earlier in the same instruction; keeps the minimum.
 */
export function xaAirRaIvNoteStartMin(vid: unknown, pos: unknown, starts: unknown): unknown {
  const cur = (starts.get(vid) ?? null);
  if (((cur === null) || (pos < cur))) {
    return mapPut(starts, vid, pos);
  } else {
    return starts;
  }
}

/** Records span starts for every vreg ID in a list (such as block live-in or live-out sets) at `pos`. */
export function xaAirRaIvNoteStartVids(vids: XaAirRaIset, pos: bigint, starts: XaAirRaIntMap): XaAirRaIntMap {
  if ((vids === null)) {
    return starts;
  } else {
    return xaAirRaIvNoteStartVids(tail(vids), pos, xaAirRaIvNoteStart(head(vids), pos, starts));
  }
}

/**
 * Records span starts (when `st-p`) for an instruction's use operands at `ipos` and prepends a `(vid . reg)` event
 * to `fixed-ev` per fixed-register use (the first one per vreg in program order becomes its preference).
 */
export function xaAirRaIvExtendUses(uses: unknown, ipos: unknown, stP: unknown, spans: unknown, fixedEv: unknown): unknown {
  if ((uses === null)) {
    return cons(spans, fixedEv);
  } else {
    const u = head(uses);
    const vid = al_vec_ref(u, 1n);
    const con = al_vec_ref(u, 2n);
    const sp1 = (al_truthy(stP) ? xaAirRaIvNoteStart(vid, ipos, spans) : spans);
    const fe1 = (
      (pairp(con) && al_eq(head(con), sym("fixed")))
        ? cons(cons(vid, nth(1n, con)), fixedEv)
        : fixedEv
    );
    return xaAirRaIvExtendUses(tail(uses), ipos, stP, sp1, fe1);
  }
}

/**
 * Records span starts (when `st-p`) for def operands (at `ipos` for early-clobber, `ipos+1` otherwise), fixed and
 * tied hint events (`(vid . reg)`, `(vid . src)`), and arena metadata.
 */
export function xaAirRaIvExtendDefs(defs: unknown, uses: unknown, ipos: unknown, curRid: unknown, stP: unknown, spans: unknown, fixedEv: unknown, tiedEv: unknown, arenaM: unknown): unknown {
  if ((defs === null)) {
    return [spans, fixedEv, tiedEv, arenaM];
  } else {
    const d = head(defs);
    const vid = al_vec_ref(d, 1n);
    const con = al_vec_ref(d, 2n);
    const dpos = (al_eq(con, sym("early")) ? ipos : al_wrap((ipos + 1n)));
    const sp1 = ((!al_truthy(stP)) ? spans : (al_eq(con, sym("early")) ? xaAirRaIvNoteStartMin(vid, dpos, spans) : xaAirRaIvNoteStart(vid, dpos, spans)));
    const fm1 = (
      (pairp(con) && al_eq(head(con), sym("fixed")))
        ? cons(cons(vid, nth(1n, con)), fixedEv)
        : fixedEv
    );
    const tm1 = (
      (pairp(con) && al_eq(head(con), sym("tied")) && pairp(tail(con)))
        ? (() => {
          const uidx = nth(1n, con);
          if ((numberp(uidx) && (uidx >= 0n) && (uidx < xaListLen(uses)))) {
            return cons(cons(vid, al_vec_ref(nth(uidx, uses), 1n)), tiedEv);
          } else {
            return tiedEv;
          }
        })()
        : tiedEv
    );
    const am1 = ((!(curRid === null)) ? mapPut(arenaM, vid, curRid) : arenaM);
    return xaAirRaIvExtendDefs(tail(defs), uses, ipos, curRid, stP, sp1, fm1, tm1, am1);
  }
}

/** Tags a block's formal parameter vregs with the innermost enclosing arena region ID active on block entry. */
export function xaAirRaIvMarkVidsArena(vids: unknown, rid: unknown, arenaM: unknown): unknown {
  if (((vids === null) || (rid === null))) {
    return arenaM;
  } else {
    return xaAirRaIvMarkVidsArena(tail(vids), rid, mapPut(arenaM, head(vids), rid));
  }
}

/**
 * True when no operand of `opnds` carries a pair constraint (`(fixed r)` / `(tied k)`), so the interval walk has no
 * hint to record for them.
 */
export function xaAirRaOpndsPlainP(opnds: unknown): unknown {
  if ((opnds === null)) {
    return true;
  } else if (pairp(al_vec_ref(head(opnds), 2n))) {
    return null;
  } else {
    return xaAirRaOpndsPlainP(tail(opnds));
  }
}

/**
 * Prepends `(reg pos . vid)` for every fixed-register use among `uses` at `ipos` (soft fixed-operand clobbers of a
 * non-call instruction, see xa-air-ra-clob-map-with-soft).
 */
export function xaAirRaWalkSoftUses(uses: unknown, ipos: unknown, acc: unknown): unknown {
  if ((uses === null)) {
    return acc;
  } else {
    const u = head(uses);
    const con = al_vec_ref(u, 2n);
    return xaAirRaWalkSoftUses(tail(uses), ipos, (
      (pairp(con) && al_eq(head(con), sym("fixed")))
        ? cons(cons(nth(1n, con), cons(ipos, al_vec_ref(u, 1n))), acc)
        : acc
    ));
  }
}

/**
 * Linearly numbers one block's instructions (2 slots per inst) while tracking spans, fixed/tied hint events (newest
 * first), flag ranges/clobbers, safepoints, calls, arena exits, and (fused into the same pass) cold-safepoint positions
 * `csp-acc`, soft fixed-operand uses `soft-acc`, defined vregs `dlist` and the candidate pure copies `cand-l`.
 */
// local
function xaAirRaIvWalkInsts(minsts: readonly unknown[], i: bigint, n: bigint, blkStart: bigint, bid: bigint, idMap: unknown, astk: unknown, stP: unknown, spans: unknown, fixedEv: unknown, tiedEv: unknown, arenaM: unknown, cand: unknown, flagOpen: unknown, frAcc: unknown, spAcc: unknown, callAcc: unknown, clobAcc: unknown, aeAcc: unknown, fclobAcc: unknown, cspAcc: unknown, softAcc: unknown, dlist: unknown, candL: unknown, x64P: unknown, coldP: unknown, tied2Ev: unknown): unknown {
  if ((i >= n)) {
    const blkEnd = al_wrap((blkStart + al_wrap((2n * al_wrap((n + 1n))))));
    const frAcc1 = ((flagOpen === null) ? frAcc : cons(cons(flagOpen, blkEnd), frAcc));
    return [
      blkEnd,
      spans,
      fixedEv,
      tiedEv,
      arenaM,
      frAcc1,
      spAcc,
      callAcc,
      clobAcc,
      aeAcc,
      fclobAcc,
      cand,
      cspAcc,
      softAcc,
      dlist,
      candL,
      tied2Ev
    ];
  } else {
    const mi = al_vec_ref(minsts, i);
    const clobs = al_vec_ref(mi, 3n);
    const fl = al_vec_ref(mi, 4n);
    if (((fl === 0n) && (clobs === null) && (astk === null))) {
      const ipos = al_wrap((blkStart + al_wrap((2n * al_wrap((i + 1n))))));
      const uses = al_vec_ref(mi, 1n);
      const defs = al_vec_ref(mi, 2n);
      const ur = (
        ((uses === null) ||
          ((!al_truthy(stP)) &&
            al_truthy((
              (tail(uses) === null)
                ? al_bool((!(pairp(al_vec_ref(head(uses), 2n)))))
                : xaAirRaOpndsPlainP(uses)
            ))))
          ? null
          : xaAirRaIvExtendUses(uses, ipos, stP, spans, fixedEv)
      );
      const sp1 = ((ur === null) ? spans : head(ur));
      const fm1 = (((ur === null) || al_truthy(coldP)) ? fixedEv : tail(ur));
      const dr = (
        ((defs === null) ||
          ((!al_truthy(stP)) &&
            al_truthy((
              (tail(defs) === null)
                ? al_bool((!(pairp(al_vec_ref(head(defs), 2n)))))
                : xaAirRaOpndsPlainP(defs)
            ))))
          ? null
          : xaAirRaIvExtendDefs(defs, uses, ipos, null, stP, sp1, fm1, tiedEv, arenaM)
      );
      const oneDef = (pairp(defs) && al_bool((tail(defs) === null)));
      const ohk = (
        (al_truthy(oneDef) && pairp(uses))
          ? xaAirRaOpHintKind(al_vec_ref(mi, 0n), x64P, al_bool((tail(uses) === null)))
          : 0n
      );
      const copyP = al_bool((ohk === 4n));
      const hk0 = (al_truthy(copyP) ? 0n : ohk);
      const hk = ((hk0 === 0n) ? 0n : ((!(pairp(al_vec_ref(head(defs), 2n)))) ? hk0 : (((hk0 === 2n) && pairp(tail(uses))) ? 2n : 0n)));
      const tm1 = ((dr === null) ? tiedEv : al_vec_ref(dr, 2n));
      const tm2 = ((al_truthy(copyP) || (hk === 1n) || (hk === 3n)) ? xaAirRaIvCopyHint(uses, defs, tm1) : tm1);
      const t2e = (
        ((hk >= 2n) &&
          pairp(tail(uses)) &&
          (!(al_vec_ref(head(uses), 1n) === al_vec_ref(head(tail(uses)), 1n))))
          ? cons(cons(al_vec_ref(head(defs), 1n), al_vec_ref(head(tail(uses)), 1n)), tied2Ev)
          : tied2Ev
      );
      const candNewP = (
        al_truthy(copyP)
          ? al_bool((!(al_vec_ref(head(defs), 1n) === al_vec_ref(head(uses), 1n))))
          : null
      );
      return xaAirRaIvWalkInsts(minsts, al_wrap((i + 1n)), n, blkStart, bid, idMap, astk, stP, ((dr === null) ? sp1 : al_vec_ref(dr, 0n)), ((dr === null) ? fm1 : al_vec_ref(dr, 1n)), tm2, ((dr === null) ? arenaM : al_vec_ref(dr, 3n)), (
        al_truthy(candNewP)
          ? mapPut(cand, al_vec_ref(head(defs), 1n), al_vec_ref(head(uses), 1n))
          : cand
      ), flagOpen, frAcc, spAcc, callAcc, clobAcc, aeAcc, fclobAcc, cspAcc, ((ur === null) ? softAcc : xaAirRaWalkSoftUses(uses, ipos, softAcc)), ((defs === null) ? dlist : (al_truthy(oneDef) ? cons(al_vec_ref(head(defs), 1n), dlist) : xaAirRaLivOpndsVids(defs, dlist))), (al_truthy(candNewP) ? cons(al_vec_ref(head(defs), 1n), candL) : candL), x64P, coldP, t2e);
    } else {
      return xaAirRaIvWalkInstFull(minsts, i, n, blkStart, bid, idMap, astk, stP, spans, fixedEv, tiedEv, arenaM, cand, flagOpen, frAcc, spAcc, callAcc, clobAcc, aeAcc, fclobAcc, cspAcc, softAcc, dlist, candL, x64P, coldP, tied2Ev);
    }
  }
}

/**
 * Slow path of xa-air-ra-iv-walk-insts for an instruction with flags, clobbers or an open arena: also tracks calls,
 * safepoints, flag ranges, flag clobbers, arena regions and arena exits, then continues the walk at the next instruction.
 */
// local
function xaAirRaIvWalkInstFull(minsts: readonly unknown[], i: bigint, n: bigint, blkStart: bigint, bid: bigint, idMap: unknown, astk: unknown, stP: unknown, spans: unknown, fixedEv: unknown, tiedEv: unknown, arenaM: unknown, cand: unknown, flagOpen: unknown, frAcc: unknown, spAcc: unknown, callAcc: unknown, clobAcc: unknown, aeAcc: unknown, fclobAcc: unknown, cspAcc: unknown, softAcc: unknown, dlist: unknown, candL: unknown, x64P: unknown, coldP: unknown, tied2Ev: unknown): unknown {
  const mi = al_vec_ref(minsts, i);
  const clobs = al_vec_ref(mi, 3n);
  const fl = al_vec_ref(mi, 4n);
  const ipos = al_wrap((blkStart + al_wrap((2n * al_wrap((i + 1n))))));
  const uses = al_vec_ref(mi, 1n);
  const defs = al_vec_ref(mi, 2n);
  const tcallP = (((fl & 3n) === 0n) ? null : xaAirVTailcallOpP(al_vec_ref(mi, 0n)));
  const spP = (
    al_bool((!al_truthy(tcallP))) &&
    (al_bool((!((fl & 1n) === 0n))) && al_bool(((fl & 256n) === 0n)))
  );
  const rcallP = (al_bool((!al_truthy(tcallP))) && al_bool((!((fl & 2n) === 0n))));
  const callP = (al_truthy(rcallP) ? al_bool(((fl & 256n) === 0n)) : null);
  const fdefP = al_bool((!((fl & 4n) === 0n)));
  const fuseP = al_bool((!((fl & 8n) === 0n)));
  const aenterP = al_bool((!((fl & 16n) === 0n)));
  const aexitP = al_bool((!((fl & 32n) === 0n)));
  const fclobAcc1 = (
    ((!(flagOpen === null)) &&
      (!al_truthy(fuseP)) &&
      (al_truthy(fdefP) ||
        al_truthy(rcallP) ||
        (pairp(clobs) && al_truthy(xaAirRaInListP("flags", clobs)))))
      ? cons(ipos, fclobAcc)
      : fclobAcc
  );
  const frAcc1 = ((al_truthy(fuseP) && (!(flagOpen === null))) ? cons(cons(flagOpen, ipos), frAcc) : frAcc);
  const flagOpen1 = (al_truthy(fdefP) ? ipos : (al_truthy(fuseP) ? null : flagOpen));
  const closingRid = ((al_truthy(aexitP) && pairp(astk)) ? head(astk) : null);
  const astkAfterExit = ((al_truthy(aexitP) && pairp(astk)) ? tail(astk) : astk);
  const defRid = (pairp(astkAfterExit) ? head(astkAfterExit) : null);
  const ur = (
    ((uses === null) ||
      ((!al_truthy(stP)) &&
        ((al_truthy(coldP) && (!((fl & 2n) === 0n))) ||
          al_truthy((
            (tail(uses) === null)
              ? al_bool((!(pairp(al_vec_ref(head(uses), 2n)))))
              : xaAirRaOpndsPlainP(uses)
          )))))
      ? null
      : xaAirRaIvExtendUses(uses, ipos, stP, spans, fixedEv)
  );
  const sp1 = ((ur === null) ? spans : head(ur));
  const fm1 = (((ur === null) || al_truthy(coldP)) ? fixedEv : tail(ur));
  const dr = (
    ((defs === null) ||
      ((!al_truthy(stP)) &&
        (defRid === null) &&
        al_truthy((
          (tail(defs) === null)
            ? al_bool((!(pairp(al_vec_ref(head(defs), 2n)))))
            : xaAirRaOpndsPlainP(defs)
        ))))
      ? null
      : xaAirRaIvExtendDefs(defs, uses, ipos, defRid, stP, sp1, fm1, tiedEv, arenaM)
  );
  const oneDef = (pairp(defs) && al_bool((tail(defs) === null)));
  const ohk = (
    (al_truthy(oneDef) && pairp(uses))
      ? xaAirRaOpHintKind(al_vec_ref(mi, 0n), x64P, al_bool((tail(uses) === null)))
      : 0n
  );
  const copyP = al_bool((ohk === 4n));
  const hk0 = (al_truthy(copyP) ? 0n : ohk);
  const hk = ((hk0 === 0n) ? 0n : ((!(pairp(al_vec_ref(head(defs), 2n)))) ? hk0 : (((hk0 === 2n) && pairp(tail(uses))) ? 2n : 0n)));
  const sp2 = ((dr === null) ? sp1 : al_vec_ref(dr, 0n));
  const fm2 = ((dr === null) ? fm1 : al_vec_ref(dr, 1n));
  const tm1 = ((dr === null) ? tiedEv : al_vec_ref(dr, 2n));
  const tm2 = ((al_truthy(copyP) || (hk === 1n) || (hk === 3n)) ? xaAirRaIvCopyHint(uses, defs, tm1) : tm1);
  const t2e = (
    ((hk >= 2n) &&
      pairp(tail(uses)) &&
      (!(al_vec_ref(head(uses), 1n) === al_vec_ref(head(tail(uses)), 1n))))
      ? cons(cons(al_vec_ref(head(defs), 1n), al_vec_ref(head(tail(uses)), 1n)), tied2Ev)
      : tied2Ev
  );
  const candNewP = (
    al_truthy(copyP)
      ? al_bool((!(al_vec_ref(head(defs), 1n) === al_vec_ref(head(uses), 1n))))
      : null
  );
  const cand1 = (
    al_truthy(candNewP)
      ? mapPut(cand, al_vec_ref(head(defs), 1n), al_vec_ref(head(uses), 1n))
      : cand
  );
  const am2 = ((dr === null) ? arenaM : al_vec_ref(dr, 3n));
  const astkNext = (
    al_truthy(aenterP)
      ? (() => {
        const rid0 = (idMap.get(xaAirRaArenaIdKey(bid, i)) ?? null);
        const rid = ((rid0 === null) ? 1n : rid0);
        return cons(rid, astkAfterExit);
      })()
      : astkAfterExit
  );
  const spAcc1 = (al_truthy(spP) ? cons(ipos, spAcc) : spAcc);
  const callAcc1 = (al_truthy(callP) ? cons(ipos, callAcc) : callAcc);
  const clobAcc1 = ((clobs === null) ? clobAcc : cons(cons(ipos, clobs), clobAcc));
  const aeAcc1 = (al_truthy(aexitP) ? cons([ipos, xaAirRaLivOpndsVids(defs, null), closingRid], aeAcc) : aeAcc);
  const cspAcc1 = (((fl & 256n) === 0n) ? cspAcc : cons(ipos, cspAcc));
  const softAcc1 = (((!((fl & 2n) === 0n)) || (ur === null)) ? softAcc : xaAirRaWalkSoftUses(uses, ipos, softAcc));
  const dlist1 = ((defs === null) ? dlist : (al_truthy(oneDef) ? cons(al_vec_ref(head(defs), 1n), dlist) : xaAirRaLivOpndsVids(defs, dlist)));
  return xaAirRaIvWalkInsts(minsts, al_wrap((i + 1n)), n, blkStart, bid, idMap, astkNext, stP, sp2, fm2, tm2, am2, cand1, flagOpen1, frAcc1, spAcc1, callAcc1, clobAcc1, aeAcc1, fclobAcc1, cspAcc1, softAcc1, dlist1, (al_truthy(candNewP) ? cons(al_vec_ref(head(defs), 1n), candL) : candL), x64P, coldP, t2e);
}

/**
 * Fused single-dispatch hint classification for a single-def instruction: 4 for pure re-typing copies (when 1 use),
 * 1 for `l.fix.word` (a move or an in-place tag mask on both targets) and x86-64 unary in-place ops, the AArch64
 * preferences of xa-air-ra-a64-hint-kind, 2 for x86-64 commutative ALU ops, 3 for x86-64 l.mul, else 0.
 */
export function xaAirRaOpHintKind(op: unknown, x64P: unknown, oneUseP: unknown): unknown {
  const n = al_len(op);
  if (((n < 4n) || (!(al_at(op, 0n) === 108n)) || (!(al_at(op, 1n) === 46n)))) {
    return 0n;
  } else {
    const c = al_at(op, 2n);
    if ((al_truthy(oneUseP) &&
      (n >= 10n) &&
      (((c === 118n) && (al_equal(op, "l.val.bits") || al_equal(op, "l.val.from.i64"))) ||
        ((c === 102n) && al_equal(op, "l.fix.word.t0")) ||
        ((c === 105n) && al_equal(op, "l.i64.to.ptr")) ||
        ((c === 112n) && al_equal(op, "l.ptr.to.i64"))))) {
      return 4n;
    } else if ((al_truthy(oneUseP) && (c === 102n) && al_equal(op, "l.fix.word"))) {
      return 1n;
    } else if ((!al_truthy(x64P))) {
      return xaAirRaA64HintKind(op, c);
    } else if ((c === 97n)) {
      if ((al_equal(op, "l.add") || al_equal(op, "l.and"))) {
        return 2n;
      } else {
        return 0n;
      }
    } else if ((c === 111n)) {
      if (al_equal(op, "l.or")) {
        return 2n;
      } else {
        return 0n;
      }
    } else if ((c === 120n)) {
      if (al_equal(op, "l.xor")) {
        return 2n;
      } else {
        return 0n;
      }
    } else if ((c === 109n)) {
      if (al_equal(op, "l.mul")) {
        return 3n;
      } else {
        return 0n;
      }
    } else if ((c === 110n)) {
      if ((al_equal(op, "l.not") || al_equal(op, "l.neg"))) {
        return 1n;
      } else {
        return 0n;
      }
    } else if ((c === 98n)) {
      if (al_equal(op, "l.bswap")) {
        return 1n;
      } else {
        return 0n;
      }
    } else {
      return 0n;
    }
  }
}

/** Returns true for AIR-L ops that only re-type a register (the backend lowers them to a move or nothing). */
export function xaAirRaCopyOpP(op: unknown): unknown {
  return (
    al_bool((al_len(op) >= 10n)) &&
    (
      al_bool((al_at(op, 0n) === 108n)) &&
      (
        al_equal(op, "l.i64.to.ptr") ||
        (
          al_equal(op, "l.ptr.to.i64") ||
          (
            al_equal(op, "l.val.bits") ||
            (al_equal(op, "l.val.from.i64") || al_equal(op, "l.fix.word.t0"))
          )
        )
      )
    )
  );
}

/**
 * Records a coalescing preference for a re-typing op with one def and one use: the def prefers the source's
 * register, which linear scan can reuse when the source's interval ends at this instruction (no move). Prepends a
 * `(dv uv)` event, which applies only while the def has no tied hint yet (see xa-air-ra-ev-tied).
 */
export function xaAirRaIvCopyHint(uses: unknown, defs: unknown, tiedEv: unknown): unknown {
  const dv = al_vec_ref(head(defs), 1n);
  const uv = al_vec_ref(head(uses), 1n);
  if ((numberp(dv) && numberp(uv) && (uv >= 0n))) {
    return cons(cons(dv, [uv]), tiedEv);
  } else {
    return tiedEv;
  }
}

/**
 * Walks blocks in RPO order to assign linear positions and accumulate span starts (when `st-p`), instruction
 * metadata, the candidate pure copies `cand` (`d -> u`, see xa-air-ra-cc-roots; `cand-l` lists their defs), cold
 * safepoints, soft fixed-operand uses, the defined vregs (parameters included) for copy-class def counting and, for
 * x86-64 (`x64-p`), two-address hints (secondary ties in `tied2-ev`).
 */
export function xaAirRaIvWalkBlks(ord: unknown, blks: unknown, liveIn: unknown, liveOut: unknown, idMap: unknown, arenaIn: unknown, curPos: unknown, stP: unknown, spans: unknown, fixedEv: unknown, tiedEv: unknown, arenaM: unknown, cand: unknown, frAcc: unknown, spAcc: unknown, callAcc: unknown, clobAcc: unknown, aeAcc: unknown, fclobAcc: unknown, blkSpans: unknown, cspAcc: unknown, softAcc: unknown, dlist: unknown, candL: unknown, x64P: unknown, tied2Ev: unknown): unknown {
  if ((ord === null)) {
    return [
      spans,
      fixedEv,
      tiedEv,
      arenaM,
      reverse(frAcc),
      reverse(spAcc),
      reverse(callAcc),
      reverse(clobAcc),
      reverse(aeAcc),
      reverse(fclobAcc),
      blkSpans,
      cand,
      reverse(cspAcc),
      softAcc,
      dlist,
      candL,
      curPos,
      tied2Ev
    ];
  } else {
    const bid = head(ord);
    const blk = al_vec_ref(blks, bid);
    const blkStart = curPos;
    const params = al_vec_ref(blk, 3n);
    const minsts = al_vec_ref(blk, 4n);
    const astk = ((al_len(arenaIn) === 0n) ? null : (arenaIn.get(bid) ?? null));
    const inRid = (pairp(astk) ? head(astk) : null);
    const sp1 = (
      al_truthy(stP)
        ? xaAirRaIvNoteStartVids(params, blkStart, xaAirRaIvNoteStartVids(al_vec_ref(liveIn, bid), blkStart, spans))
        : spans
    );
    const am0 = xaAirRaIvMarkVidsArena(params, inRid, arenaM);
    const wres = xaAirRaIvWalkInsts(minsts, 0n, al_len(minsts), blkStart, bid, idMap, astk, stP, sp1, fixedEv, tiedEv, am0, cand, null, frAcc, spAcc, callAcc, clobAcc, aeAcc, fclobAcc, cspAcc, softAcc, xaRevPrepend(params, dlist), candL, x64P, al_vec_ref(blk, 2n), tied2Ev);
    const blkEnd = al_vec_ref(wres, 0n);
    const sp2 = (
      al_truthy(stP)
        ? xaAirRaIvNoteStartVids(al_vec_ref(liveOut, bid), blkEnd, al_vec_ref(wres, 1n))
        : al_vec_ref(wres, 1n)
    );
    const bs1 = mapPut(blkSpans, bid, cons(blkStart, blkEnd));
    return xaAirRaIvWalkBlks(tail(ord), blks, liveIn, liveOut, idMap, arenaIn, blkEnd, stP, sp2, al_vec_ref(wres, 2n), al_vec_ref(wres, 3n), al_vec_ref(wres, 4n), al_vec_ref(wres, 11n), al_vec_ref(wres, 5n), al_vec_ref(wres, 6n), al_vec_ref(wres, 7n), al_vec_ref(wres, 8n), al_vec_ref(wres, 9n), al_vec_ref(wres, 10n), bs1, al_vec_ref(wres, 12n), al_vec_ref(wres, 13n), al_vec_ref(wres, 14n), al_vec_ref(wres, 15n), x64P, al_vec_ref(wres, 16n));
  }
}

/** Records a vreg's final `(start . end)` span at its first sighting in the reverse walk (= its last forward position). */
export function xaAirRaIvNoteEnd(vid: unknown, pos: unknown, starts: unknown, spans: unknown): unknown {
  if (spans.has(vid)) {
    return spans;
  } else {
    return mapPut(spans, vid, cons((starts.get(vid) ?? null), pos));
  }
}

/** Reverse-walk span ends for every vreg ID in a list at `pos`. */
export function xaAirRaIvNoteEndVids(vids: unknown, pos: unknown, starts: unknown, spans: unknown): unknown {
  if ((vids === null)) {
    return spans;
  } else {
    return xaAirRaIvNoteEndVids(tail(vids), pos, starts, xaAirRaIvNoteEnd(head(vids), pos, starts, spans));
  }
}

/** Reverse-walk span ends for MIR operands sitting at `pos` (instruction uses). */
export function xaAirRaIvNoteEndUses(uses: unknown, pos: unknown, starts: unknown, spans: unknown): unknown {
  if ((uses === null)) {
    return spans;
  } else {
    return xaAirRaIvNoteEndUses(tail(uses), pos, starts, xaAirRaIvNoteEnd(al_vec_ref(head(uses), 1n), pos, starts, spans));
  }
}

/**
 * Reverse-walk end update for a normal def at `ipos+1`: the only event that can sit above an already-recorded end,
 * namely an early-clobber def (`ipos`) of the same vreg listed earlier in the same instruction; keeps the maximum.
 */
export function xaAirRaIvNoteEndMax(vid: unknown, pos: unknown, starts: unknown, spans: unknown): unknown {
  const cur = (spans.get(vid) ?? null);
  if ((cur === null)) {
    return mapPut(spans, vid, cons((starts.get(vid) ?? null), pos));
  } else if ((tail(cur) < pos)) {
    return mapPut(spans, vid, cons(head(cur), pos));
  } else {
    return spans;
  }
}

/** Reverse-walk span ends for def operands (`ipos` for early-clobber, `ipos+1` otherwise). */
export function xaAirRaIvNoteEndDefs(defs: unknown, ipos: unknown, starts: unknown, spans: unknown): unknown {
  if ((defs === null)) {
    return spans;
  } else {
    const d = head(defs);
    return xaAirRaIvNoteEndDefs(tail(defs), ipos, starts, (
      al_eq(al_vec_ref(d, 2n), sym("early"))
        ? xaAirRaIvNoteEnd(al_vec_ref(d, 1n), ipos, starts, spans)
        : xaAirRaIvNoteEndMax(al_vec_ref(d, 1n), al_wrap((ipos + 1n)), starts, spans)
    ));
  }
}

/** Visits one block's instructions last-to-first (defs before uses) recording span ends. */
export function xaAirRaIvRevInsts(minsts: unknown, i: unknown, blkStart: unknown, starts: unknown, spans: unknown): unknown {
  if ((i < 0n)) {
    return spans;
  } else {
    const ipos = al_wrap((blkStart + al_wrap((2n * al_wrap((i + 1n))))));
    const mi = al_vec_ref(minsts, i);
    const s1 = xaAirRaIvNoteEndDefs(al_vec_ref(mi, 2n), ipos, starts, spans);
    return xaAirRaIvRevInsts(minsts, al_wrap((i - 1n)), blkStart, starts, xaAirRaIvNoteEndUses(al_vec_ref(mi, 1n), ipos, starts, s1));
  }
}

/**
 * Reverse of the forward interval walk over `rord` (reversed block order): live-out, instructions, params
 * (`blk-start+1`), live-in; yields each vreg's `(min . max)` position span with one map insert per vreg.
 */
export function xaAirRaIvRevBlks(rord: unknown, blks: unknown, liveIn: unknown, liveOut: unknown, blkSpans: unknown, starts: unknown, spans: unknown): unknown {
  if ((rord === null)) {
    return spans;
  } else {
    const bid = head(rord);
    const blk = al_vec_ref(blks, bid);
    const bs = (blkSpans.get(bid) ?? null);
    const blkStart = head(bs);
    const minsts = al_vec_ref(blk, 4n);
    const s1 = xaAirRaIvNoteEndVids(al_vec_ref(liveOut, bid), tail(bs), starts, spans);
    const s2 = xaAirRaIvRevInsts(minsts, al_wrap((al_len(minsts) - 1n)), blkStart, starts, s1);
    const s3 = xaAirRaIvNoteEndVids(al_vec_ref(blk, 3n), al_wrap((blkStart + 1n)), starts, s2);
    return xaAirRaIvRevBlks(tail(rord), blks, liveIn, liveOut, blkSpans, starts, xaAirRaIvNoteEndVids(al_vec_ref(liveIn, bid), blkStart, starts, s3));
  }
}

/** Sorted, deduplicated positions of every instruction that is a call, a safepoint or declares register clobbers. */
export function xaAirRaXpPositions(spList: unknown, callList: unknown, clobList: unknown): unknown {
  return xaAirRaIsetUnion(
    xaAirRaIsetUnion(xaAirRaEnsureIset(spList), xaAirRaEnsureIset(callList)),
    xaAirRaEnsureIset(xaAirWproofTermIdxs(clobList, null))
  );
}

/**
 * Merges position kinds: bit 0 is a safepoint, bit 1 a call, bit 2 a cold safepoint, and bit 3 any crossing.
 * The last bit preserves explicit-clobber-only positions in the compact interval record.
 */
export function xaAirRaXpKinds(ips: unknown, sps: unknown, calls: unknown, csps: unknown, acc: unknown): unknown {
  if ((ips === null)) {
    return reverse(acc);
  } else {
    const p = head(ips);
    const s1 = xaMachoAdvInts(sps, p);
    const c1 = xaMachoAdvInts(calls, p);
    const k1 = xaMachoAdvInts(csps, p);
    return xaAirRaXpKinds(tail(ips), s1, c1, k1, cons(
      ((((pairp(s1) && (head(s1) === p)) ? 9n : 8n) | ((pairp(c1) && (head(c1) === p)) ? 2n : 0n)) | ((pairp(k1) && (head(k1) === p)) ? 4n : 0n)),
      acc
    ));
  }
}

/** Collects the positions ipv[k..] below `hi`, OR-ing their kind bits; returns `(bits . positions-reversed)`. */
export function xaAirRaXpRangeScan(hi: unknown, ipv: unknown, kv: unknown, k: unknown, n: unknown, bits: unknown, acc: unknown): unknown {
  if (((k >= n) || (al_vec_ref(ipv, k) >= hi))) {
    return cons(bits, acc);
  } else {
    return xaAirRaXpRangeScan(hi, ipv, kv, al_wrap((k + 1n)), n, (bits | al_vec_ref(kv, k)), cons(al_vec_ref(ipv, k), acc));
  }
}

/**
 * Crossing scan of one vreg over its ascending live ranges `rs`: the interesting positions strictly inside a range.
 * Returns `(kind-bits . positions)`, positions ascending.
 */
export function xaAirRaXpRanges(rs: unknown, ipv: unknown, kv: unknown, n: unknown, bits: unknown, acc: unknown): unknown {
  if ((rs === null)) {
    return cons(bits, reverse(acc));
  } else {
    const r = xaAirRaXpRangeScan(tail(head(rs)), ipv, kv, xaAirRaVecFirstGt(ipv, head(head(rs)), 0n, n), n, bits, acc);
    return xaAirRaXpRanges(tail(rs), ipv, kv, n, head(r), tail(r));
  }
}

/**
 * Builds the crossing context `(vec ipv kv)` (interesting positions and their kind bits) from the interval walk
 * results, or nil when the function has no call, safepoint or clobbering instruction. Cold-safepoint positions
 * (`csp-list`) get kind bit 4.
 */
export function xaAirRaXpContext(spList: unknown, callList: unknown, clobList: unknown, cspList: unknown): unknown {
  const sps = xaAirRaEnsureIset(spList);
  const calls = xaAirRaEnsureIset(callList);
  const csps = xaAirRaEnsureIset(cspList);
  const ips = xaAirRaIsetUnion(xaAirRaXpPositions(sps, calls, clobList), csps);
  if ((ips === null)) {
    return null;
  } else {
    return [xaAirListToVec(ips), xaAirListToVec(xaAirRaXpKinds(ips, sps, calls, csps, null))];
  }
}

/**
 * Linear positions of the cold-safepoint instructions (MIR flag 256: GC and caller-saved clobbers only on an
 * out-of-line slow path whose live caller-saved registers the backend saves per the RA save plan), ascending.
 */
export function xaAirRaCspPositions(ord: unknown, blks: unknown, blkSpans: unknown, acc: unknown): unknown {
  if ((ord === null)) {
    return reverse(acc);
  } else {
    const bid = head(ord);
    const bs = (blkSpans.get(bid) ?? null);
    const minsts = al_vec_ref(al_vec_ref(blks, bid), 4n);
    return xaAirRaCspPositions(tail(ord), blks, blkSpans, ((bs === null) ? acc : xaAirRaCspInsts(minsts, 0n, al_len(minsts), head(bs), acc)));
  }
}

/** Prepends the positions of one block's cold-safepoint instructions (reversed accumulation). */
export function xaAirRaCspInsts(minsts: unknown, i: unknown, n: unknown, blkStart: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    return xaAirRaCspInsts(minsts, al_wrap((i + 1n)), n, blkStart, (
      ((al_vec_ref(al_vec_ref(minsts, i), 4n) & 256n) === 0n)
        ? acc
        : cons(al_wrap((blkStart + al_wrap((2n * al_wrap((i + 1n)))))), acc)
    ));
  }
}

/**
 * Whether `val` spills may take GC slots: only when the frame is counted anyway, exactly the frame finalizer's test
 * minus its own GC-slot term. Cold safepoints are left out: a GC-capable one already sets the MIR has-safepoint flag,
 * and a nogc one keeps the frame uncounted, so a GC-slot spill there would force a counted frame on an `r12`/`r13`
 * unlocked no-heap-regs function.
 */
export function xaAirRaAllowGcSpillP(mfn: unknown, catchP: unknown, sps: unknown): unknown {
  return (
    (!(al_vec_ref(mfn, 4n) === null))
      ? true
      : al_or(
        (al_truthy(catchP) ? al_bool((!(al_vec_ref(mfn, 5n) === null))) : null),
        () => al_bool((!(sps === null)))
      )
  );
}

/**
 * Prepends the partner events of one edge-copy list (`(dst . src)` to `ein`, `(src . dst)` to `eout`; self-copies
 * skipped).
 */
export function xaAirRaEcPartnerPairs(pairs: unknown, ein: unknown, eout: unknown): unknown {
  if ((pairs === null)) {
    return cons(ein, eout);
  } else {
    const d = head(head(pairs));
    const sv = tail(head(pairs));
    if ((d === sv)) {
      return xaAirRaEcPartnerPairs(tail(pairs), ein, eout);
    } else {
      return xaAirRaEcPartnerPairs(tail(pairs), cons(cons(d, sv), ein), cons(cons(sv, d), eout));
    }
  }
}

/** Prepends the partner events of every pair of one block's outgoing edge-copy lists. */
export function xaAirRaEcPartnerEcs(ecs: unknown, ein: unknown, eout: unknown): unknown {
  if ((ecs === null)) {
    return cons(ein, eout);
  } else {
    const r = xaAirRaEcPartnerPairs(nth(1n, head(ecs)), ein, eout);
    return xaAirRaEcPartnerEcs(tail(ecs), head(r), tail(r));
  }
}

/**
 * Edge-copy partner events over the block order, each list sorted by vid (program order kept per vid): `(ein . eout)`
 * with `(param . vreg copied into it)` and `(vreg . param it is copied into)` events (copy-coalescing hints for linear
 * scan, folded per vreg by xa-air-ra-ev-uniq).
 */
export function xaAirRaEcPartnerMaps(ord: unknown, blks: unknown, ein: unknown, eout: unknown): unknown {
  if ((ord === null)) {
    return cons(xaAirRaSortCar(reverse(ein)), xaAirRaSortCar(reverse(eout)));
  } else {
    const r = xaAirRaEcPartnerEcs(al_vec_ref(al_vec_ref(blks, head(ord)), 6n), ein, eout);
    return xaAirRaEcPartnerMaps(tail(ord), blks, head(r), tail(r));
  }
}

/** Prepends range [lo, hi] to the ascending ranges `rest` (all after it), merging when the first one starts at hi+1. */
export function xaAirRaRngAdd(lo: unknown, hi: unknown, rest: unknown): unknown {
  if ((pairp(rest) && (al_wrap((hi + 1n)) >= head(head(rest))))) {
    return cons(cons(lo, xaAirRaMax2(hi, tail(head(rest)))), tail(rest));
  } else {
    return cons(cons(lo, hi), rest);
  }
}

/** Opens a run of `vid` ending at `hi` (its last position in the current block). */
export function xaAirRaRngOpen(vid: unknown, hi: unknown, rng: unknown): unknown {
  const ent = (rng.get(vid) ?? null);
  if ((ent === null)) {
    return mapPut(rng, vid, [true, hi, null, hi]);
  } else if (al_truthy(al_vec_ref(ent, 0n))) {
    return rng;
  } else {
    return mapPut(rng, vid, [true, hi, al_vec_ref(ent, 2n), al_vec_ref(ent, 3n)]);
  }
}

/** Closes `vid`'s open run at `lo`; with no open run, adds [lo, hi0] (a dead def or parameter) unless already covered. */
export function xaAirRaRngClose(vid: unknown, lo: unknown, hi0: unknown, rng: unknown): unknown {
  const ent = (rng.get(vid) ?? null);
  if ((ent === null)) {
    return mapPut(rng, vid, [null, 0n, [cons(lo, hi0)], hi0]);
  } else if (al_truthy(al_vec_ref(ent, 0n))) {
    return mapPut(rng, vid, [null, 0n, xaAirRaRngAdd(lo, al_vec_ref(ent, 1n), al_vec_ref(ent, 2n)), al_vec_ref(ent, 3n)]);
  } else if ((pairp(al_vec_ref(ent, 2n)) &&
    (head(head(al_vec_ref(ent, 2n))) <= lo) &&
    (hi0 <= tail(head(al_vec_ref(ent, 2n)))))) {
    return rng;
  } else {
    return mapPut(rng, vid, [null, 0n, xaAirRaRngAdd(lo, hi0, al_vec_ref(ent, 2n)), al_vec_ref(ent, 3n)]);
  }
}

/** Removes key `k` from a small association list `al` (preserving order of remaining entries). */
export function xaAirRaAlistDelInt(k: unknown, al: unknown, acc: unknown): unknown {
  if ((al === null)) {
    return reverse(acc);
  } else if ((head(head(al)) === k)) {
    return xaRevPrepend(acc, tail(al));
  } else {
    return xaAirRaAlistDelInt(k, tail(al), cons(head(al), acc));
  }
}

/** Looks up `vid` in hybrid block-local map `lm` (nil, small assoc list, or map). */
export function xaAirRaLmGet(lm: unknown, vid: unknown): unknown {
  if ((lm === null)) {
    return null;
  } else if (pairp(lm)) {
    return xaAirRaAlistGetInt(vid, lm);
  } else {
    return (lm.get(vid) ?? null);
  }
}

/** Inserts absent `vid -> pos` into hybrid block-local map `lm` (promoting to map past 16 entries). */
export function xaAirRaLmPut(lm: unknown, nlm: unknown, vid: unknown, pos: unknown): unknown {
  if (((lm === null) || pairp(lm))) {
    if ((nlm < 16n)) {
      return cons(cons(vid, pos), lm);
    } else {
      return mapPut(xaBeLeafUtAlMap(lm, new Map()), vid, pos);
    }
  } else {
    return mapPut(lm, vid, pos);
  }
}

/** Deletes `vid` from hybrid block-local map `lm`. */
export function xaAirRaLmDel(lm: unknown, vid: unknown): unknown {
  if ((lm === null)) {
    return null;
  } else if (pairp(lm)) {
    return xaAirRaAlistDelInt(vid, lm, null);
  } else {
    return mapDel(lm, vid);
  }
}

/** Returns all keys currently held in hybrid block-local map `lm`. */
export function xaAirRaLmKeys(lm: unknown): unknown {
  if ((lm === null)) {
    return null;
  } else if (pairp(lm)) {
    return xaFfiCstrSavedRegs(lm, null);
  } else {
    return mapKeys(lm);
  }
}

/**
 * Backward walk over one block, closing defs before opening uses at each instruction. Keep both
 * operand cursors to load each MIR instruction once. `i` counts instructions not yet loaded.
 */
// local
function xaAirRaRnglInsts(minsts: readonly unknown[], i: bigint, defs: unknown, uses: unknown, ipos: bigint, rng: unknown, lm: unknown, nlm: unknown, lout: unknown): unknown {
  if (pairp(defs)) {
    const d = head(defs);
    const vid = al_vec_ref(d, 1n);
    const p = (al_eq(al_vec_ref(d, 2n), sym("early")) ? ipos : al_wrap((ipos + 1n)));
    const h = ((nlm === 0n) ? null : xaAirRaLmGet(lm, vid));
    if ((h === null)) {
      return xaAirRaRnglInsts(minsts, i, tail(defs), uses, ipos, xaAirRaRngClose(vid, p, p, rng), lm, nlm, lout);
    } else {
      return xaAirRaRnglInsts(minsts, i, tail(defs), uses, ipos, rng, xaAirRaLmDel(lm, vid), al_wrap((nlm - 1n)), cons(cons(vid, cons(p, h)), lout));
    }
  } else if (pairp(uses)) {
    const vid = al_vec_ref(head(uses), 1n);
    if (((nlm > 0n) && (!(xaAirRaLmGet(lm, vid) === null)))) {
      return xaAirRaRnglInsts(minsts, i, null, tail(uses), ipos, rng, lm, nlm, lout);
    } else {
      const ent = (rng.get(vid) ?? null);
      if (((!(ent === null)) && al_truthy(al_vec_ref(ent, 0n)))) {
        return xaAirRaRnglInsts(minsts, i, null, tail(uses), ipos, rng, lm, nlm, lout);
      } else {
        return xaAirRaRnglInsts(minsts, i, null, tail(uses), ipos, rng, xaAirRaLmPut(lm, nlm, vid, ipos), al_wrap((nlm + 1n)), lout);
      }
    }
  } else if ((i <= 0n)) {
    return [rng, lm, nlm, lout];
  } else {
    const j = al_wrap((i - 1n));
    const mi = al_vec_ref(minsts, j);
    return xaAirRaRnglInsts(minsts, j, al_vec_ref(mi, 2n), al_vec_ref(mi, 1n), al_wrap((ipos - 2n)), rng, lm, nlm, lout);
  }
}

/**
 * Closes the runs of the block parameters `ps` at block start `bs` (a never-sighted one covers [bs, bs+1]); returns
 * `(vec rng lm nlm lout)`.
 */
export function xaAirRaRnglParams(ps: unknown, bs: unknown, rng: unknown, lm: unknown, nlm: unknown, lout: unknown): unknown {
  if ((ps === null)) {
    return [rng, lm, nlm, lout];
  } else {
    const v = head(ps);
    const h = ((nlm === 0n) ? null : xaAirRaLmGet(lm, v));
    if ((h === null)) {
      return xaAirRaRnglParams(tail(ps), bs, xaAirRaRngClose(v, bs, al_wrap((bs + 1n)), rng), lm, nlm, lout);
    } else {
      return xaAirRaRnglParams(tail(ps), bs, rng, xaAirRaLmDel(lm, v), al_wrap((nlm - 1n)), cons(cons(v, cons(bs, h)), lout));
    }
  }
}

/** Moves the local run of `vid` opened at `h` into `rng` (it continues into the previous block). */
export function xaAirRaRnglTransfer(vid: unknown, h: unknown, rng: unknown): unknown {
  const ent = (rng.get(vid) ?? null);
  if ((ent === null)) {
    return mapPut(rng, vid, [true, h, null, h]);
  } else {
    return mapPut(rng, vid, [true, h, al_vec_ref(ent, 2n), xaAirRaMax2(h, al_vec_ref(ent, 3n))]);
  }
}

/**
 * Closes at `bs` the runs of the live-in vregs `a` that are not live out of the previous block (local runs emit a
 * segment; parameters are already closed); returns `(vec rng lout nloc)`, `nloc` counting the local runs closed.
 */
export function xaAirRaRnglCloseIns(a: unknown, bs: unknown, params: unknown, rng: unknown, lm: unknown, lout: unknown, nloc: unknown): unknown {
  if ((a === null)) {
    return [rng, lout, nloc];
  } else {
    const v = head(a);
    const h = ((lm === null) ? null : xaAirRaLmGet(lm, v));
    if ((!(h === null))) {
      return xaAirRaRnglCloseIns(tail(a), bs, params, rng, lm, cons(cons(v, cons(bs, h)), lout), al_wrap((nloc + 1n)));
    } else if (((!(params === null)) && al_truthy(xaAirLDualHasIxP(v, params)))) {
      return xaAirRaRnglCloseIns(tail(a), bs, params, rng, lm, lout, nloc);
    } else {
      return xaAirRaRnglCloseIns(tail(a), bs, params, xaAirRaRngClose(v, bs, bs, rng), lm, lout, nloc);
    }
  }
}

/** Opens runs for every vreg of `vids` at `hi`. */
export function xaAirRaRngOpenVids(vids: unknown, hi: unknown, rng: unknown): unknown {
  if ((vids === null)) {
    return rng;
  } else {
    return xaAirRaRngOpenVids(tail(vids), hi, xaAirRaRngOpen(head(vids), hi, rng));
  }
}

/** Fast-path block boundary when `lm` is empty and the block has no parameters (zero `lm` or `params` checks). */
export function xaAirRaRnglBoundaryFast(a: unknown, b: unknown, bs: unknown, hi: unknown, rng: unknown): unknown {
  if ((a === null)) {
    return xaAirRaRngOpenVids(b, hi, rng);
  } else if ((b === null)) {
    return xaAirRaRnglCloseInsFast(a, bs, rng);
  } else if ((head(a) === head(b))) {
    return xaAirRaRnglBoundaryFast(tail(a), tail(b), bs, hi, rng);
  } else if ((head(a) < head(b))) {
    return xaAirRaRnglBoundaryFast(tail(a), b, bs, hi, xaAirRaRngClose(head(a), bs, bs, rng));
  } else {
    return xaAirRaRnglBoundaryFast(a, tail(b), bs, hi, xaAirRaRngOpen(head(b), hi, rng));
  }
}

/** Fast-path close of live-in vregs `a` at `bs` when `lm` and `params` are both empty. */
export function xaAirRaRnglCloseInsFast(a: unknown, bs: unknown, rng: unknown): unknown {
  if ((a === null)) {
    return rng;
  } else {
    return xaAirRaRnglCloseInsFast(tail(a), bs, xaAirRaRngClose(head(a), bs, bs, rng));
  }
}

/**
 * Block boundary at `bs`: merges the sorted live-in set `a` of the block starting there (local runs `lm`) with the
 * sorted live-out set `b` of the block before it (ending at `hi` + 1). A run in both stays open (a local one moves into
 * `rng`), one only live-in closes at `bs`, a vreg only live-out opens a run at `hi`. Returns `(vec rng lout nloc)`.
 */
export function xaAirRaRnglBoundary(a: unknown, b: unknown, bs: unknown, hi: unknown, params: unknown, rng: unknown, lm: unknown, lout: unknown, nloc: unknown): unknown {
  if ((a === null)) {
    return [xaAirRaRngOpenVids(b, hi, rng), lout, nloc];
  } else if ((b === null)) {
    return xaAirRaRnglCloseIns(a, bs, params, rng, lm, lout, nloc);
  } else if ((head(a) === head(b))) {
    const v = head(a);
    const h = ((lm === null) ? null : xaAirRaLmGet(lm, v));
    if ((!(h === null))) {
      return xaAirRaRnglBoundary(tail(a), tail(b), bs, hi, params, xaAirRaRnglTransfer(v, h, rng), lm, lout, al_wrap((nloc + 1n)));
    } else if (((!(params === null)) && al_truthy(xaAirLDualHasIxP(v, params)))) {
      return xaAirRaRnglBoundary(tail(a), tail(b), bs, hi, params, xaAirRaRngOpen(v, hi, rng), lm, lout, nloc);
    } else {
      return xaAirRaRnglBoundary(tail(a), tail(b), bs, hi, params, rng, lm, lout, nloc);
    }
  } else if ((head(a) < head(b))) {
    const v = head(a);
    const h = ((lm === null) ? null : xaAirRaLmGet(lm, v));
    if ((!(h === null))) {
      return xaAirRaRnglBoundary(tail(a), b, bs, hi, params, rng, lm, cons(cons(v, cons(bs, h)), lout), al_wrap((nloc + 1n)));
    } else if (((!(params === null)) && al_truthy(xaAirLDualHasIxP(v, params)))) {
      return xaAirRaRnglBoundary(tail(a), b, bs, hi, params, rng, lm, lout, nloc);
    } else {
      return xaAirRaRnglBoundary(tail(a), b, bs, hi, params, xaAirRaRngClose(v, bs, bs, rng), lm, lout, nloc);
    }
  } else {
    return xaAirRaRnglBoundary(a, tail(b), bs, hi, params, xaAirRaRngOpen(head(b), hi, rng), lm, lout, nloc);
  }
}

/**
 * Local runs of `ks` (keys of `lm`) not in the sorted live-in set `ins` (only with inconsistent liveness): they stay
 * open into the previous block (moved into `rng`), or close at position 0 after the entry block (`entry-p`, segments).
 */
export function xaAirRaRnglLeftovers(ks: unknown, ins: unknown, lm: unknown, entryP: unknown, rng: unknown, lout: unknown): unknown {
  if ((ks === null)) {
    return cons(rng, lout);
  } else if (al_truthy(xaAirLDualHasIxP(head(ks), ins))) {
    return xaAirRaRnglLeftovers(tail(ks), ins, lm, entryP, rng, lout);
  } else if (al_truthy(entryP)) {
    return xaAirRaRnglLeftovers(tail(ks), ins, lm, entryP, rng, cons(cons(head(ks), cons(0n, xaAirRaLmGet(lm, head(ks)))), lout));
  } else {
    return xaAirRaRnglLeftovers(tail(ks), ins, lm, entryP, xaAirRaRnglTransfer(head(ks), xaAirRaLmGet(lm, head(ks)), rng), lout);
  }
}

/**
 * Walks `rord`, the reversed linear block order (instructions, parameters, then the boundary with the block before),
 * threading the range map `rng` and the local segments `lout`; returns `(rng . lout)`.
 */
export function xaAirRaRngBlks(rord: unknown, blks: unknown, liveIn: unknown, liveOut: unknown, blkSpans: unknown, rng: unknown, lout: unknown): unknown {
  if ((rord === null)) {
    return cons(rng, lout);
  } else {
    const bid = head(rord);
    const bs = head((blkSpans.get(bid) ?? null));
    const blk = al_vec_ref(blks, bid);
    const minsts = al_vec_ref(blk, 4n);
    const n = al_len(minsts);
    const params = al_vec_ref(blk, 3n);
    const r1 = (
      (n === 0n)
        ? [rng, null, 0n, lout]
        : xaAirRaRnglInsts(minsts, n, null, null, al_wrap((bs + al_wrap((2n * al_wrap((n + 1n)))))), rng, null, 0n, lout)
    );
    const r2 = (
      (params === null)
        ? r1
        : xaAirRaRnglParams(params, bs, al_vec_ref(r1, 0n), al_vec_ref(r1, 1n), al_vec_ref(r1, 2n), al_vec_ref(r1, 3n))
    );
    const rng2 = al_vec_ref(r2, 0n);
    const lm = al_vec_ref(r2, 1n);
    const nlm = al_vec_ref(r2, 2n);
    const lout2 = al_vec_ref(r2, 3n);
    const ins = al_vec_ref(liveIn, bid);
    const nxt = tail(rord);
    if (((nlm === 0n) && (params === null))) {
      const rng3 = (
        (nxt === null)
          ? xaAirRaRnglCloseInsFast(ins, bs, rng2)
          : xaAirRaRnglBoundaryFast(ins, al_vec_ref(liveOut, head(nxt)), bs, al_wrap((bs - 1n)), rng2)
      );
      return xaAirRaRngBlks(nxt, blks, liveIn, liveOut, blkSpans, rng3, lout2);
    } else {
      const r3 = (
        (nxt === null)
          ? xaAirRaRnglCloseIns(ins, bs, params, rng2, lm, lout2, 0n)
          : xaAirRaRnglBoundary(ins, al_vec_ref(liveOut, head(nxt)), bs, al_wrap((bs - 1n)), params, rng2, lm, lout2, 0n)
      );
      const r4 = (
        (al_vec_ref(r3, 2n) < nlm)
          ? xaAirRaRnglLeftovers(xaAirRaLmKeys(lm), ins, lm, al_bool((nxt === null)), al_vec_ref(r3, 0n), al_vec_ref(r3, 1n))
          : cons(al_vec_ref(r3, 0n), al_vec_ref(r3, 1n))
      );
      return xaAirRaRngBlks(nxt, blks, liveIn, liveOut, blkSpans, head(r4), tail(r4));
    }
  }
}

/**
 * Live ranges of a multi-block function (see the section comment): `(rng . segs)`, the range map of the runs crossing
 * a block boundary and the block-local segments `(vid lo . hi)` sorted by vid (ascending positions per vid).
 */
export function xaAirRaRngBuild(rord: unknown, blks: unknown, liveIn: unknown, liveOut: unknown, blkSpans: unknown): unknown {
  const b0 = head(rord);
  const r = xaAirRaRngBlks(rord, blks, liveIn, liveOut, blkSpans, xaAirRaRngOpenVids(al_vec_ref(liveOut, b0), al_wrap((tail((blkSpans.get(b0) ?? null)) - 1n)), new Map()), null);
  return cons(head(r), xaAirRaSortCar(tail(r)));
}

/** Opens runs in `rh` for every vreg of `vids` at `hi`, initializing `emax` (`rh[nv+v]`) if not yet higher. */
// local
/** @unique rh: !i64-vec, -> !i64-vec */
function xaAirRaRngdOpenVids(vids: unknown, hi: bigint, nv: bigint, rh: bigint[]): bigint[] {
  if ((vids === null)) {
    return rh;
  } else {
    const v = head(vids);
    if ((al_vec_ref(rh, v) >= 0n)) {
      return xaAirRaRngdOpenVids(tail(vids), hi, nv, rh);
    } else {
      const rh1: bigint[] = i64VecSet(rh, v, hi); // !unique
      const ek = al_wrap((nv + v));
      return xaAirRaRngdOpenVids(tail(vids), hi, nv, ((al_vec_ref(rh1, ek) < hi) ? i64VecSet(rh1, ek, hi) : rh1));
    }
  }
}

/** Closes live-in vregs `a` at `bs` (entry boundary, skipping `params` already closed by `xa-air-ra-rngd-params`). */
// local
/** @unique rh: !i64-vec, rr: !vec */
function xaAirRaRngdCloseIns(a: unknown, bs: bigint, params: unknown, nv: bigint, nxt: unknown, ctx: unknown, rh: bigint[], rr: readonly unknown[]): unknown {
  if ((a === null)) {
    return xaAirRaRngdBlks(nxt, nv, ctx, rh, rr);
  } else {
    const v = head(a);
    if (((!(params === null)) && al_truthy(xaAirLDualHasIxP(v, params)))) {
      return xaAirRaRngdCloseIns(tail(a), bs, params, nv, nxt, ctx, rh, rr);
    } else {
      const oh = al_vec_ref(rh, v);
      if ((oh >= 0n)) {
        return xaAirRaRngdCloseIns(tail(a), bs, params, nv, nxt, ctx, i64VecSet(rh, v, -1n), vecSet(rr, v, xaAirRaRngAdd(bs, oh, al_vec_ref(rr, v))));
      } else {
        const rs = al_vec_ref(rr, v);
        if ((pairp(rs) && (head(head(rs)) <= bs) && (bs <= tail(head(rs))))) {
          return xaAirRaRngdCloseIns(tail(a), bs, params, nv, nxt, ctx, rh, rr);
        } else {
          const ek = al_wrap((nv + v));
          return xaAirRaRngdCloseIns(tail(a), bs, params, nv, nxt, ctx, ((al_vec_ref(rh, ek) < bs) ? i64VecSet(rh, ek, bs) : rh), vecSet(rr, v, xaAirRaRngAdd(bs, bs, rs)));
        }
      }
    }
  }
}

/** Merges sorted live-in `a` and predecessor live-out `b` at block boundary `bs` (previous block ends at `hi = bs - 1`). */
// local
/** @unique rh: !i64-vec, rr: !vec */
function xaAirRaRngdBoundary(a: unknown, b: unknown, bs: bigint, hi: bigint, params: unknown, nv: bigint, nxt: unknown, ctx: unknown, rh: bigint[], rr: readonly unknown[]): unknown {
  if ((a === null)) {
    return xaAirRaRngdBlks(nxt, nv, ctx, xaAirRaRngdOpenVids(b, hi, nv, rh), rr);
  } else if ((b === null)) {
    return xaAirRaRngdCloseIns(a, bs, params, nv, nxt, ctx, rh, rr);
  } else if ((head(a) === head(b))) {
    const v = head(a);
    if (((!(params === null)) && al_truthy(xaAirLDualHasIxP(v, params)) && (al_vec_ref(rh, v) < 0n))) {
      const rh1: bigint[] = i64VecSet(rh, v, hi); // !unique
      const ek = al_wrap((nv + v));
      return xaAirRaRngdBoundary(tail(a), tail(b), bs, hi, params, nv, nxt, ctx, ((al_vec_ref(rh1, ek) < hi) ? i64VecSet(rh1, ek, hi) : rh1), rr);
    } else {
      return xaAirRaRngdBoundary(tail(a), tail(b), bs, hi, params, nv, nxt, ctx, rh, rr);
    }
  } else if ((head(a) < head(b))) {
    const v = head(a);
    if (((!(params === null)) && al_truthy(xaAirLDualHasIxP(v, params)))) {
      return xaAirRaRngdBoundary(tail(a), b, bs, hi, params, nv, nxt, ctx, rh, rr);
    } else {
      const oh = al_vec_ref(rh, v);
      if ((oh >= 0n)) {
        return xaAirRaRngdBoundary(tail(a), b, bs, hi, params, nv, nxt, ctx, i64VecSet(rh, v, -1n), vecSet(rr, v, xaAirRaRngAdd(bs, oh, al_vec_ref(rr, v))));
      } else {
        const rs = al_vec_ref(rr, v);
        if ((pairp(rs) && (head(head(rs)) <= bs) && (bs <= tail(head(rs))))) {
          return xaAirRaRngdBoundary(tail(a), b, bs, hi, params, nv, nxt, ctx, rh, rr);
        } else {
          const ek = al_wrap((nv + v));
          return xaAirRaRngdBoundary(tail(a), b, bs, hi, params, nv, nxt, ctx, ((al_vec_ref(rh, ek) < bs) ? i64VecSet(rh, ek, bs) : rh), vecSet(rr, v, xaAirRaRngAdd(bs, bs, rs)));
        }
      }
    }
  } else {
    const v = head(b);
    if ((al_vec_ref(rh, v) >= 0n)) {
      return xaAirRaRngdBoundary(a, tail(b), bs, hi, params, nv, nxt, ctx, rh, rr);
    } else {
      const rh1: bigint[] = i64VecSet(rh, v, hi); // !unique
      const ek = al_wrap((nv + v));
      return xaAirRaRngdBoundary(a, tail(b), bs, hi, params, nv, nxt, ctx, ((al_vec_ref(rh1, ek) < hi) ? i64VecSet(rh1, ek, hi) : rh1), rr);
    }
  }
}

/** Dispatches to entry close-ins or inter-block boundary after closing block parameters. */
// local
/** @unique rh: !i64-vec, rr: !vec */
function xaAirRaRngdAfterParams(nv: bigint, bctx: unknown, ctx: unknown, rh: bigint[], rr: readonly unknown[]): unknown {
  const bs = al_vec_ref(bctx, 0n);
  const params = al_vec_ref(bctx, 1n);
  const nxt = al_vec_ref(bctx, 2n);
  const ins = al_vec_ref(al_vec_ref(ctx, 1n), al_vec_ref(bctx, 3n));
  if ((nxt === null)) {
    return xaAirRaRngdCloseIns(ins, bs, params, nv, nxt, ctx, rh, rr);
  } else {
    return xaAirRaRngdBoundary(ins, al_vec_ref(al_vec_ref(ctx, 2n), head(nxt)), bs, al_wrap((bs - 1n)), params, nv, nxt, ctx, rh, rr);
  }
}

/** Closes block parameters `ps` at `[bs, bs+1]` in `rh`/`rr` and continues to the block boundary. */
// local
/** @unique rh: !i64-vec, rr: !vec */
function xaAirRaRngdParams(ps: unknown, bs: bigint, nv: bigint, bctx: unknown, ctx: unknown, rh: bigint[], rr: readonly unknown[]): unknown {
  if ((ps === null)) {
    return xaAirRaRngdAfterParams(nv, bctx, ctx, rh, rr);
  } else {
    const v = head(ps);
    const oh = al_vec_ref(rh, v);
    if ((oh >= 0n)) {
      return xaAirRaRngdParams(tail(ps), bs, nv, bctx, ctx, i64VecSet(rh, v, -1n), vecSet(rr, v, xaAirRaRngAdd(bs, oh, al_vec_ref(rr, v))));
    } else {
      const rs = al_vec_ref(rr, v);
      const hi0 = al_wrap((bs + 1n));
      if ((pairp(rs) && (head(head(rs)) <= bs) && (hi0 <= tail(head(rs))))) {
        return xaAirRaRngdParams(tail(ps), bs, nv, bctx, ctx, rh, rr);
      } else {
        const ek = al_wrap((nv + v));
        return xaAirRaRngdParams(tail(ps), bs, nv, bctx, ctx, ((al_vec_ref(rh, ek) < hi0) ? i64VecSet(rh, ek, hi0) : rh), vecSet(rr, v, xaAirRaRngAdd(bs, hi0, rs)));
      }
    }
  }
}

/** Walks one block's instructions backward, updating `rh` and `rr` directly in place (zero HAMT or local-map churn). */
// local
/** @unique rh: !i64-vec, rr: !vec */
function xaAirRaRngdInsts(minsts: readonly unknown[], i: bigint, defs: unknown, uses: unknown, ipos: bigint, nv: bigint, bctx: unknown, ctx: unknown, rh: bigint[], rr: readonly unknown[]): unknown {
  if (pairp(defs)) {
    const d = head(defs);
    const vid = al_vec_ref(d, 1n);
    const p = (al_eq(al_vec_ref(d, 2n), sym("early")) ? ipos : al_wrap((ipos + 1n)));
    const oh = al_vec_ref(rh, vid);
    if ((oh >= 0n)) {
      return xaAirRaRngdInsts(minsts, i, tail(defs), uses, ipos, nv, bctx, ctx, i64VecSet(rh, vid, -1n), vecSet(rr, vid, xaAirRaRngAdd(p, oh, al_vec_ref(rr, vid))));
    } else {
      const rs = al_vec_ref(rr, vid);
      if ((pairp(rs) && (head(head(rs)) <= p) && (p <= tail(head(rs))))) {
        return xaAirRaRngdInsts(minsts, i, tail(defs), uses, ipos, nv, bctx, ctx, rh, rr);
      } else {
        const ek = al_wrap((nv + vid));
        return xaAirRaRngdInsts(minsts, i, tail(defs), uses, ipos, nv, bctx, ctx, ((al_vec_ref(rh, ek) < p) ? i64VecSet(rh, ek, p) : rh), vecSet(rr, vid, xaAirRaRngAdd(p, p, rs)));
      }
    }
  } else if (pairp(uses)) {
    const vid = al_vec_ref(head(uses), 1n);
    if ((al_vec_ref(rh, vid) >= 0n)) {
      return xaAirRaRngdInsts(minsts, i, null, tail(uses), ipos, nv, bctx, ctx, rh, rr);
    } else {
      const rh1: bigint[] = i64VecSet(rh, vid, ipos); // !unique
      const ek = al_wrap((nv + vid));
      return xaAirRaRngdInsts(minsts, i, null, tail(uses), ipos, nv, bctx, ctx, ((al_vec_ref(rh1, ek) < ipos) ? i64VecSet(rh1, ek, ipos) : rh1), rr);
    }
  } else if ((i <= 0n)) {
    const params = al_vec_ref(bctx, 1n);
    if ((params === null)) {
      return xaAirRaRngdAfterParams(nv, bctx, ctx, rh, rr);
    } else {
      return xaAirRaRngdParams(params, al_vec_ref(bctx, 0n), nv, bctx, ctx, rh, rr);
    }
  } else {
    const j = al_wrap((i - 1n));
    const mi = al_vec_ref(minsts, j);
    return xaAirRaRngdInsts(minsts, j, al_vec_ref(mi, 2n), al_vec_ref(mi, 1n), al_wrap((ipos - 2n)), nv, bctx, ctx, rh, rr);
  }
}

/** Walks reversed block order `rord` threading in-place `rh` (`!i64-vec`) and `rr` (`!vec`); returns `(vec 'dense nv rh rr)`. */
// local
/** @unique rh: !i64-vec, rr: !vec */
function xaAirRaRngdBlks(rord: unknown, nv: bigint, ctx: unknown, rh: bigint[], rr: readonly unknown[]): unknown {
  if ((rord === null)) {
    return [sym("dense"), nv, rh, rr];
  } else {
    const bid = head(rord);
    const nxt = tail(rord);
    const bs = head(((al_vec_ref(ctx, 3n)).get(bid) ?? null));
    const blk = al_vec_ref(al_vec_ref(ctx, 0n), bid);
    const minsts = al_vec_ref(blk, 4n);
    const n = al_len(minsts);
    const params = al_vec_ref(blk, 3n);
    const bctx = [bs, params, nxt, bid];
    if ((n > 0n)) {
      return xaAirRaRngdInsts(minsts, n, null, null, al_wrap((bs + al_wrap((2n * al_wrap((n + 1n)))))), nv, bctx, ctx, rh, rr);
    } else if ((params === null)) {
      return xaAirRaRngdAfterParams(nv, bctx, ctx, rh, rr);
    } else {
      return xaAirRaRngdParams(params, bs, nv, bctx, ctx, rh, rr);
    }
  }
}

/** Dense live-range builder for functions with `nv <= 4000` dense vreg IDs: returns `((vec 'dense nv rh rr) . nil)`. */
export function xaAirRaRngdBuild(rord: unknown, blks: unknown, liveIn: unknown, liveOut: unknown, blkSpans: unknown, nv: unknown): unknown {
  const b0 = head(rord);
  const ctx = [blks, liveIn, liveOut, blkSpans];
  const rh0: bigint[] = xaAirRaRngdOpenVids(al_vec_ref(liveOut, b0), al_wrap((tail((blkSpans.get(b0) ?? null)) - 1n)), nv, new Array(al_idx(al_wrap((2n * nv)))).fill(-1n)); // !unique
  return cons(xaAirRaRngdBlks(rord, nv, ctx, rh0, vec(...(xaAirW13bNNils(nv, null)))), null);
}

/** Dense equivalent of `xa-air-ra-rng-join` reading directly from `(vec 'dense nv rh rr)` in O(1). */
export function xaAirRaRngJoinDense(dr: unknown, vid: unknown): unknown {
  const nv = al_vec_ref(dr, 1n);
  const rh = al_vec_ref(dr, 2n);
  const em = al_vec_ref(rh, al_wrap((nv + vid)));
  if ((em < 0n)) {
    return null;
  } else {
    const oh = al_vec_ref(rh, vid);
    const rs = al_vec_ref(al_vec_ref(dr, 3n), vid);
    return cons(((oh >= 0n) ? xaAirRaRngAdd(0n, oh, rs) : rs), em);
  }
}

/** Union of two ascending range lists, merging overlapping or adjacent (hi + 1 >= lo) ranges. */
export function xaAirRaRngUnion(a: unknown, b: unknown, acc: unknown): unknown {
  if (((a === null) && (b === null))) {
    return reverse(acc);
  } else {
    const takeA = (al_bool((b === null)) || (pairp(a) && al_bool((head(head(a)) <= head(head(b))))));
    const r = (al_truthy(takeA) ? head(a) : head(b));
    return xaAirRaRngUnion((al_truthy(takeA) ? tail(a) : a), (al_truthy(takeA) ? b : tail(b)), (
      (pairp(acc) && (al_wrap((tail(head(acc)) + 1n)) >= head(r)))
        ? cons(cons(head(head(acc)), xaAirRaMax2(tail(head(acc)), tail(r))), tail(acc))
        : cons(r, acc)
    ));
  }
}

/** The leading local segments of `vid` in `segs` as an ascending range list (in reverse in `acc` until done). */
export function xaAirRaLsegTake(segs: unknown, vid: unknown, acc: unknown): unknown {
  if ((pairp(segs) && (head(head(segs)) === vid))) {
    return xaAirRaLsegTake(tail(segs), vid, cons(tail(head(segs)), acc));
  } else {
    return reverse(acc);
  }
}

/** Largest end of the ranges `rs`, at least `m`. */
export function xaAirRaRangesMaxHi(rs: unknown, m: unknown): unknown {
  if ((rs === null)) {
    return m;
  } else {
    return xaAirRaRangesMaxHi(tail(rs), xaAirRaMax2(m, tail(head(rs))));
  }
}

/**
 * Ranges and last position `(rs . emax)` of a vreg from its range map entry `rent` (or nil) and its block-local
 * segments `locs` (an ascending range list, or nil).
 */
export function xaAirRaRngJoin(rent: unknown, locs: unknown): unknown {
  if ((locs === null)) {
    if ((rent === null)) {
      return null;
    } else {
      return cons(xaAirRaRngFinal(rent), al_vec_ref(rent, 3n));
    }
  } else if ((rent === null)) {
    if ((tail(locs) === null)) {
      return cons(locs, tail(head(locs)));
    } else {
      const u = xaAirRaRngUnion(locs, null, null);
      return cons(u, xaAirRaRangesMaxHi(u, -1n));
    }
  } else {
    return cons(
      xaAirRaRngUnion(xaAirRaRngFinal(rent), locs, null),
      xaAirRaRangesMaxHi(locs, al_vec_ref(rent, 3n))
    );
  }
}

/** Final ascending ranges of a range map entry (a still-open run closes at position 0). */
export function xaAirRaRngFinal(ent: unknown): unknown {
  if (al_truthy(al_vec_ref(ent, 0n))) {
    return xaAirRaRngAdd(0n, al_vec_ref(ent, 1n), al_vec_ref(ent, 2n));
  } else {
    return al_vec_ref(ent, 2n);
  }
}

/** True when some range of `rs` holds position `p` strictly inside it (the vreg is live across an instruction at `p`). */
export function xaAirRaRangesAcrossP(rs: unknown, p: unknown): unknown {
  if ((rs === null)) {
    return null;
  } else if ((head(head(rs)) >= p)) {
    return null;
  } else if ((tail(head(rs)) > p)) {
    return true;
  } else {
    return xaAirRaRangesAcrossP(tail(rs), p);
  }
}

/** Initializes zero counts for both ends of every candidate copy in `ds` so `cc-count-list` uses one lookup per def. */
export function xaAirRaCcWant(ds: unknown, cand: unknown, m: unknown): unknown {
  if ((ds === null)) {
    return m;
  } else {
    return xaAirRaCcWant(tail(ds), cand, mapPut(mapPut(m, head(ds), 0n), (cand.get(head(ds)) ?? null), 0n));
  }
}

/** Definition counts of the tracked vregs (pre-seeded to 0 in `cnt`) among the defined vregs `dlist`. */
export function xaAirRaCcCountList(dlist: unknown, cnt: unknown): unknown {
  if ((dlist === null)) {
    return cnt;
  } else {
    const v = head(dlist);
    const c = (cnt.get(v) ?? null);
    return xaAirRaCcCountList(tail(dlist), ((c === null) ? cnt : mapPut(cnt, v, al_wrap((c + 1n)))));
  }
}

/** Definition count of tracked vreg `v` in `cnt`, a map or a dense i64-vec (-1 for an untracked id); nil if untracked. */
export function xaAirRaCcCnt(cnt: unknown, v: unknown): unknown {
  if (Array.isArray(cnt)) {
    const c = al_vec_ref(cnt, v);
    if ((c < 0n)) {
      return null;
    } else {
      return c;
    }
  } else {
    return (cnt.get(v) ?? null);
  }
}

/** True when candidate `d` is a qualifying pure copy: it and its source are each defined exactly once. */
export function xaAirRaCcValidP(d: unknown, cand: unknown, cnt: unknown): unknown {
  const u = (cand.get(d) ?? null);
  return (
    al_bool((!(u === null))) &&
    (al_equal(xaAirRaCcCnt(cnt, d), 1n) && al_equal(xaAirRaCcCnt(cnt, u), 1n))
  );
}

/**
 * Class root of qualifying copy `v`: follows copy sources while they qualify, at most `k` hops (the checker's
 * xa-air-ra-chk-cc-follow bound); nil when the chain is longer, which leaves the copy a class of its own.
 */
export function xaAirRaCcFollow(v: unknown, cand: unknown, cnt: unknown, k: unknown): unknown {
  if ((!(al_truthy(xaAirRaCcValidP(v, cand, cnt))))) {
    return v;
  } else if ((k <= 0n)) {
    return null;
  } else {
    return xaAirRaCcFollow((cand.get(v) ?? null), cand, cnt, al_wrap((k - 1n)));
  }
}

/**
 * Prepends root events `(d . root)` for the qualifying copies among `ds` (copies whose root lies more than 64 hops away
 * get none).
 */
export function xaAirRaCcRootsLoop(ds: unknown, cand: unknown, cnt: unknown, acc: unknown): unknown {
  if ((ds === null)) {
    return acc;
  } else if (al_truthy(xaAirRaCcValidP(head(ds), cand, cnt))) {
    const r = xaAirRaCcFollow(head(ds), cand, cnt, 64n);
    return xaAirRaCcRootsLoop(tail(ds), cand, cnt, ((r === null) ? acc : cons(cons(head(ds), r), acc)));
  } else {
    return xaAirRaCcRootsLoop(tail(ds), cand, cnt, acc);
  }
}

/**
 * True when every candidate copy def of `ds` and its source (`cand`) is a fixnum vreg id in `0..n-1`, so the
 * definition counts fit a dense vector.
 */
export function xaAirRaCcdOkP(ds: unknown, cand: unknown, n: unknown): unknown {
  if ((ds === null)) {
    return true;
  } else {
    const d = head(ds);
    const u = (cand.get(head(ds)) ?? null);
    if ((numberp(d) && (d >= 0n) && (d < n) && numberp(u) && (u >= 0n) && (u < n))) {
      return xaAirRaCcdOkP(tail(ds), cand, n);
    } else {
      return null;
    }
  }
}

/** Dense xa-air-ra-cc-want: seeds the counts of both ends of every candidate copy of `ds` to 0 (untracked ids hold -1). */
// local
/** @unique cnt: !i64-vec, -> !i64-vec */
function xaAirRaCcdWant(ds: unknown, cand: unknown, cnt: bigint[]): bigint[] {
  if ((ds === null)) {
    return cnt;
  } else {
    return xaAirRaCcdWant(tail(ds), cand, i64VecSet(i64VecSet(cnt, head(ds), 0n), (cand.get(head(ds)) ?? null), 0n));
  }
}

/** Dense xa-air-ra-cc-count-list: counts the definitions in `dlist` of the tracked vreg ids below `n`, in place. */
// local
/** @unique cnt: !i64-vec, -> !i64-vec */
function xaAirRaCcdCount(dlist: unknown, n: unknown, cnt: bigint[]): bigint[] {
  if ((dlist === null)) {
    return cnt;
  } else {
    const v = head(dlist);
    if ((numberp(v) && (v >= 0n) && (v < n) && (al_vec_ref(cnt, v) >= 0n))) {
      return xaAirRaCcdCount(tail(dlist), n, i64VecSet(cnt, v, al_wrap((al_vec_ref(cnt, v) + 1n))));
    } else {
      return xaAirRaCcdCount(tail(dlist), n, cnt);
    }
  }
}

/** Materializes only the single-definition copy links. Subsequent walks need no map lookups or count checks. */
// local
/** @unique links: !i64-vec, -> !i64-vec */
function xaAirRaCcdLinks(ds: unknown, cand: unknown, cnt: bigint[], links: bigint[]): bigint[] {
  if ((ds === null)) {
    return links;
  } else {
    const d = head(ds);
    const u = (cand.get(d) ?? null);
    return xaAirRaCcdLinks(tail(ds), cand, cnt, (((al_vec_ref(cnt, d) === 1n) && (al_vec_ref(cnt, u) === 1n)) ? i64VecSet(links, d, u) : links));
  }
}

/** Same 64-hop cutoff as the checker, including cycles and exactly-64-hop paths to a terminal root. */
// local
function xaAirRaCcdFollow(v: bigint, links: bigint[], k: bigint): bigint {
  const u = al_vec_ref(links, v);
  if ((u < 0n)) {
    return v;
  } else if ((k <= 0n)) {
    return -1n;
  } else {
    return xaAirRaCcdFollow(u, links, al_wrap((k - 1n)));
  }
}

/** Looks up qualifying copy roots in the dense link table; emits events in the same order as the sparse walk. */
// local
function xaAirRaCcdRoots(ds: unknown, links: bigint[], acc: unknown): unknown {
  if ((ds === null)) {
    return acc;
  } else {
    const d = head(ds);
    const u = al_vec_ref(links, d);
    const r = ((u < 0n) ? -1n : xaAirRaCcdFollow(u, links, 63n));
    return xaAirRaCcdRoots(tail(ds), links, ((r < 0n) ? acc : cons(cons(d, r), acc)));
  }
}

/**
 * Unsorted dense copy-class root events of the candidate copies `ds` (sources in `cand`, defined vregs `defs`, ids
 * below `n`); the entry point the dense-vs-sparse parity self-test uses to reach the private dense walkers.
 */
export function xaAirRaCcdDenseRoots(cand: unknown, ds: unknown, defs: unknown, n: unknown): unknown {
  const cnt = xaAirRaCcdCount(defs, n, xaAirRaCcdWant(ds, cand, new Array(al_idx(n)).fill(-1n)));
  return xaAirRaCcdRoots(ds, xaAirRaCcdLinks(ds, cand, cnt, new Array(al_idx(n)).fill(-1n)), null);
}

/**
 * Copy-class roots as vid-sorted `(vid . root)` events from the candidate copies `cand` (`d -> u`: a copy op with one
 * def and one use, collected by the interval walk with their defs in `cand-l`). Use dense tables only for in-range IDs
 * and sufficiently many candidates to amortize initialization; preserve the sparse walk for all other cases.
 */
export function xaAirRaCcRoots(cand: unknown, candL: unknown, dlist: unknown, n: unknown): unknown {
  if ((candL === null)) {
    return null;
  } else {
    return xaAirRaSortCar(
      (
        ((n <= 4000n) && al_truthy(xaAirRaCcdOkP(candL, cand, n)))
          ? (() => {
            const cnt = xaAirRaCcdCount(dlist, n, xaAirRaCcdWant(candL, cand, new Array(al_idx(n)).fill(-1n)));
            if (pairp(tail(tail(tail(tail(candL)))))) {
              return xaAirRaCcdRoots(candL, xaAirRaCcdLinks(candL, cand, cnt, new Array(al_idx(n)).fill(-1n)), null);
            } else {
              return xaAirRaCcRootsLoop(candL, cand, cnt, null);
            }
          })()
          : xaAirRaCcRootsLoop(candL, cand, xaAirRaCcCountList(dlist, xaAirRaCcWant(candL, cand, new Map())), null)
      )
    );
  }
}

/** Next sparse-table level from `v`: `w[i] = v[i] | v[i + half]` for i in [0, n - half). */
export function xaAirRaStLevel(v: unknown, half: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((al_wrap((i + half)) >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaAirRaStLevel(v, half, al_wrap((i + 1n)), n, cons((al_vec_ref(v, i) | al_vec_ref(v, al_wrap((i + half)))), acc));
  }
}

/** Remaining levels from `prev` (level j-1, `half` = 2^(j-1)) while the next one is non-empty. */
export function xaAirRaStBuildLoop(prev: unknown, half: unknown, acc: unknown): unknown {
  if ((half >= al_len(prev))) {
    return reverse(acc);
  } else {
    const w = xaAirRaStLevel(prev, half, 0n, al_len(prev), null);
    return xaAirRaStBuildLoop(w, al_wrap((half * 2n)), cons(w, acc));
  }
}

/** Range-OR sparse table of fixnum vector `v`: a vector of levels, level j holding the OR of each window of 2^j elements. */
export function xaAirRaStBuild(v: unknown): unknown {
  return xaAirListToVec(xaAirRaStBuildLoop(v, 1n, [v]));
}

/** floor(log2 n) for n >= 1. */
export function xaAirRaIlog2(n: unknown, acc: unknown): unknown {
  if ((n <= 1n)) {
    return acc;
  } else {
    return xaAirRaIlog2((n >> 1n), al_wrap((acc + 1n)));
  }
}

/**
 * OR of the table's base elements [lo, hi) (lo < hi) from two overlapping power-of-two windows,
 * fast-pathing lengths 1 and 2 without computing ilog2.
 */
export function xaAirRaStQuery(st: unknown, lo: unknown, hi: unknown): unknown {
  const d = al_wrap((hi - lo));
  if ((d === 1n)) {
    return al_vec_ref(al_vec_ref(st, 0n), lo);
  } else if ((d === 2n)) {
    const lv0 = al_vec_ref(st, 0n);
    return (al_vec_ref(lv0, lo) | al_vec_ref(lv0, al_wrap((lo + 1n))));
  } else {
    const j = xaAirRaIlog2(d, 0n);
    const lv = al_vec_ref(st, j);
    return (al_vec_ref(lv, lo) | al_vec_ref(lv, al_wrap((hi - al_wrap((1n << (j & 63n)))))));
  }
}

/** Packs kind bits (low 4 bits) and clobber register mask (bits 4..) per interesting position into one 61-bit fixnum. */
export function xaAirRaXqPackedVals(ipv: unknown, kv: unknown, k: unknown, n: unknown, cspV: unknown, posMask: unknown, caller: unknown, acc: unknown): unknown {
  if ((k >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const p = al_vec_ref(ipv, k);
    const m0 = (al_truthy(xaAirRaVecHasP(cspV, p)) ? caller : 0n);
    const pm = ((posMask === null) ? null : (posMask.get(p) ?? null));
    const mk = ((pm === null) ? m0 : (m0 | pm));
    return xaAirRaXqPackedVals(ipv, kv, al_wrap((k + 1n)), n, cspV, posMask, caller, cons((al_wrap((mk << 4n)) | al_vec_ref(kv, k)), acc));
  }
}

/**
 * Clobber masks of the interesting positions `ipv[k..n)`: every caller-saved register at a call or default safepoint
 * (`csp-v`), plus the registers explicitly clobbered there (`pos-mask`, nil when none).
 */
export function xaAirRaXqPosMasks(ipv: unknown, k: unknown, n: unknown, cspV: unknown, posMask: unknown, caller: unknown, acc: unknown): unknown {
  if ((k >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const p = al_vec_ref(ipv, k);
    const m0 = (al_truthy(xaAirRaVecHasP(cspV, p)) ? caller : 0n);
    const pm = ((posMask === null) ? null : (posMask.get(p) ?? null));
    return xaAirRaXqPosMasks(ipv, al_wrap((k + 1n)), n, cspV, posMask, caller, cons(((pm === null) ? m0 : (m0 | pm)), acc));
  }
}

/**
 * Fills the next-position table in place for positions `p..maxp`: `nv[p]` is the index of the first interesting
 * position of `ipv` above `p`.
 */
// local
/** @unique nv: !i64-vec, -> !i64-vec */
function xaAirRaXqNextFill(nv: bigint[], ipv: unknown, n: unknown, k: unknown, p: unknown, maxp: unknown): bigint[] {
  if ((p > maxp)) {
    return nv;
  } else if (((k < n) && (al_vec_ref(ipv, k) <= p))) {
    return xaAirRaXqNextFill(nv, ipv, n, al_wrap((k + 1n)), p, maxp);
  } else {
    return xaAirRaXqNextFill(i64VecSet(nv, p, k), ipv, n, k, al_wrap((p + 1n)), maxp);
  }
}

/**
 * Compact crossing context `(vec ipv n table-a table-b nil next-v)`, `next-v` an i64-vec: when the target has <= 56
 * numbered registers (both x86-64 and AArch64), packs `(mask << 4) | kind` into one sparse table (`table-b = nil`) to
 * halve build/query work.
 */
export function xaAirRaXqContext(xpc: unknown, clobMap: unknown, target: unknown, maxp: unknown): unknown {
  const ipv = al_vec_ref(xpc, 0n);
  const kv = al_vec_ref(xpc, 1n);
  const n = al_len(ipv);
  const expM = al_vec_ref(clobMap, 2n);
  const posMask = (
    (al_len(expM) === 0n)
      ? null
      : xaAirRaLxPosMasks(mapKeys(expM), expM, xaAirRaTgtRegIdxMap(target), new Map())
  );
  const cspV = al_vec_ref(clobMap, 1n);
  const caller = xaAirRaTgtCallerMask(target);
  const nextV = xaAirRaXqNextFill(new Array(al_idx(((maxp < 0n) ? 0n : al_wrap((maxp + 1n))))).fill(0n), ipv, n, 0n, 0n, maxp);
  if ((al_len(xaAirRaTgtRegNames(target)) <= 56n)) {
    return [
      ipv,
      n,
      xaAirRaStBuild(xaAirRaXqPackedVals(ipv, kv, 0n, n, cspV, posMask, caller, null)),
      null,
      null,
      nextV
    ];
  } else {
    return [
      ipv,
      n,
      xaAirRaStBuild(kv),
      xaAirRaStBuild(xaAirRaXqPosMasks(ipv, 0n, n, cspV, posMask, caller, null)),
      null,
      nextV
    ];
  }
}

/** Queries the packed `(mask << 4) | kind` sparse table over ascending live ranges, accumulating OR in `acc`. */
export function xaAirRaXqRangesPacked(rs: unknown, nv: unknown, pt: unknown, acc: unknown): unknown {
  if ((rs === null)) {
    if ((acc === 0n)) {
      return null;
    } else {
      return cons((acc & 15n), (acc >> 4n));
    }
  } else {
    const r0 = head(rs);
    const lo = head(r0);
    const hi = tail(r0);
    if ((al_wrap((hi - lo)) < 2n)) {
      return xaAirRaXqRangesPacked(tail(rs), nv, pt, acc);
    } else {
      const k0 = al_vec_ref(nv, lo);
      const k1 = al_vec_ref(nv, al_wrap((hi - 1n)));
      return xaAirRaXqRangesPacked(tail(rs), nv, pt, ((k0 < k1) ? (acc | xaAirRaStQuery(pt, k0, k1)) : acc));
    }
  }
}

/**
 * Queries the kinds and clobber mask strictly inside the live ranges; returns `(bits . mask)` or nil.
 * When `mt` is nil, `kt` is a single packed `(mask << 4) | kind` sparse table.
 */
export function xaAirRaXqRanges(rs: unknown, nv: unknown, kt: unknown, mt: unknown, bits: unknown, mask: unknown): unknown {
  if ((mt === null)) {
    if ((pairp(rs) && (tail(rs) === null))) {
      const r0 = head(rs);
      const lo = head(r0);
      const hi = tail(r0);
      if ((al_wrap((hi - lo)) < 2n)) {
        return null;
      } else {
        const k0 = al_vec_ref(nv, lo);
        const k1 = al_vec_ref(nv, al_wrap((hi - 1n)));
        if ((k0 < k1)) {
          const pv = xaAirRaStQuery(kt, k0, k1);
          if ((pv === 0n)) {
            return null;
          } else {
            return cons((pv & 15n), (pv >> 4n));
          }
        } else {
          return null;
        }
      }
    } else {
      return xaAirRaXqRangesPacked(rs, nv, kt, 0n);
    }
  } else if ((rs === null)) {
    if ((bits === 0n)) {
      return null;
    } else {
      return cons(bits, mask);
    }
  } else {
    const lo = head(head(rs));
    const hi = tail(head(rs));
    if ((al_wrap((hi - lo)) < 2n)) {
      return xaAirRaXqRanges(tail(rs), nv, kt, mt, bits, mask);
    } else {
      const k0 = al_vec_ref(nv, lo);
      const k1 = al_vec_ref(nv, al_wrap((hi - 1n)));
      if ((k0 < k1)) {
        return xaAirRaXqRanges(tail(rs), nv, kt, mt, (bits | xaAirRaStQuery(kt, k0, k1)), (mask | xaAirRaStQuery(mt, k0, k1)));
      } else {
        return xaAirRaXqRanges(tail(rs), nv, kt, mt, bits, mask);
      }
    }
  }
}

/** Cold-safepoint positions of the sorted vector `cv` strictly inside the ascending ranges `rs`, ascending. */
export function xaAirRaXqCsps(rs: unknown, cv: unknown, acc: unknown): unknown {
  if ((rs === null)) {
    return reverse(acc);
  } else {
    return xaAirRaXqCsps(tail(rs), cv, xaAirRaXqCspsScan(cv, xaAirRaVecFirstGt(cv, head(head(rs)), 0n, al_len(cv)), tail(head(rs)), acc));
  }
}

/** Prepends the positions `cv[k..]` below `hi`. */
export function xaAirRaXqCspsScan(cv: unknown, k: unknown, hi: unknown, acc: unknown): unknown {
  if (((k >= al_len(cv)) || (al_vec_ref(cv, k) >= hi))) {
    return acc;
  } else {
    return xaAirRaXqCspsScan(cv, al_wrap((k + 1n)), hi, cons(al_vec_ref(cv, k), acc));
  }
}

/** True when the interval is live across some call, safepoint or clobbering instruction (compact, list or span form). */
export function xaAirRaIvCrossesAnyP(iv: unknown): unknown {
  return al_bool((!(xaAirRaIvXp(iv) === null)));
}

/**
 * Folds vid-sorted hint events into a map `vid -> hint` (`kind`: 'first, 'tied, 'uniq or 'segs; the fallback for vregs
 * whose ids are not their indices).
 */
export function xaAirRaEvToMap(evs: unknown, kind: unknown, m: unknown): unknown {
  if ((evs === null)) {
    return m;
  } else {
    const vid = head(head(evs));
    const v = (al_eq(kind, sym("tied")) ? xaAirRaEvTied(evs, vid, null) : (al_eq(kind, sym("uniq")) ? xaAirRaEvUniq(evs, vid, null) : (al_eq(kind, sym("segs")) ? xaAirRaLsegTake(evs, vid, null) : xaAirRaEvFirst(evs, vid))));
    return xaAirRaEvToMap(xaAirRaEvDropEq(evs, vid), kind, ((v === null) ? m : mapPut(m, vid, v)));
  }
}

/**
 * Materializes the final list of interval records with hole-aware safepoint/call crossing flags and crossed positions
 * (compact form with a clobber mask when `xq-mode` is set: `xq` the compact context, or nil without interesting
 * positions; such records also carry the secondary tie in slot 17). The fixed/tied/edge-copy/copy-root/secondary-tie
 * hints `fe te ie oe ce t2e` and the local range segments `le` are vid-sorted event lists zipped in vreg order while
 * `zip-p` (returning 'restart at the first vreg whose id is not its index), else maps of the folded hints.
 */
// local
function xaAirRaIvBuildListLoop(vregs: readonly unknown[], i: bigint, n: bigint, spans: unknown, arenaM: unknown, mustSpillM: unknown, xpc: unknown, rng: unknown, hasArena: unknown, hasMs: unknown, xqMode: unknown, xq: unknown, zipP: unknown, fe: unknown, te: unknown, ie: unknown, oe: unknown, ce: unknown, le: unknown, t2e: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    const vr = al_vec_ref(vregs, i);
    const vid = al_vec_ref(vr, 0n);
    const rep = al_vec_ref(vr, 2n);
    const lP = (al_truthy(zipP) ? (pairp(le) && al_bool((head(head(le)) === vid))) : null);
    const locs = (al_truthy(lP) ? xaAirRaLsegTake(le, vid, null) : (al_truthy(zipP) ? null : (le.get(vid) ?? null)));
    const rj = ((rng === null) ? null : (vecp(rng) ? xaAirRaRngJoinDense(rng, vid) : xaAirRaRngJoin((rng.get(vid) ?? null), locs)));
    const rr = ((rj === null) ? null : head(rj));
    const sph = ((rng === null) ? (spans.get(vid) ?? null) : null);
    const s = (pairp(rr) ? head(head(rr)) : ((sph === null) ? -1n : head(sph)));
    const e = (pairp(rr) ? tail(rj) : ((sph === null) ? -1n : tail(sph)));
    const rs = (pairp(rr) ? rr : ((s < 0n) ? null : [cons(s, e)]));
    const xr = (al_truthy(xqMode) ? (
      ((xq === null) || (s < 0n))
        ? null
        : xaAirRaXqRanges(rs, al_vec_ref(xq, 5n), al_vec_ref(xq, 2n), al_vec_ref(xq, 3n), 0n, 0n)
    ) : (((xpc === null) || (s < 0n)) ? cons(0n, null) : (() => {
      const ipv = al_vec_ref(xpc, 0n);
      return xaAirRaXpRanges(rs, ipv, al_vec_ref(xpc, 1n), al_len(ipv), 0n, null);
    })()));
    const kbits = ((xr === null) ? 0n : head(xr));
    const crossSp = al_bool((!((kbits & 1n) === 0n)));
    const crossCall = (
      al_bool((!((kbits & 2n) === 0n))) ||
      (al_bool((!((kbits & 4n) === 0n))) && al_eq(xaAirRaRepKind(rep), sym("simd")))
    );
    const xp = (
      al_truthy(xqMode)
        ? ((xr === null) ? null : (((kbits & 4n) === 0n) ? sym("crossed") : sym("csp")))
        : tail(xr)
    );
    const fP = (al_truthy(zipP) ? (pairp(fe) && al_bool((head(head(fe)) === vid))) : null);
    const tP = (al_truthy(zipP) ? (pairp(te) && al_bool((head(head(te)) === vid))) : null);
    const iP = (al_truthy(zipP) ? (pairp(ie) && al_bool((head(head(ie)) === vid))) : null);
    const oP = (al_truthy(zipP) ? (pairp(oe) && al_bool((head(head(oe)) === vid))) : null);
    const cP = (al_truthy(zipP) ? (pairp(ce) && al_bool((head(head(ce)) === vid))) : null);
    const fh = (al_truthy(fP) ? tail(head(fe)) : (al_truthy(zipP) ? null : (fe.get(vid) ?? null)));
    const th = (al_truthy(tP) ? xaAirRaEvTied(te, vid, null) : (al_truthy(zipP) ? null : (te.get(vid) ?? null)));
    const ah = (al_truthy(hasArena) ? (arenaM.get(vid) ?? null) : null);
    const msh = (al_truthy(hasMs) ? al_bool(mustSpillM.has(vid)) : null);
    const ein = (al_truthy(iP) ? xaAirRaEvUniq(ie, vid, null) : (al_truthy(zipP) ? null : (ie.get(vid) ?? null)));
    const eout = (al_truthy(oP) ? xaAirRaEvUniq(oe, vid, null) : (al_truthy(zipP) ? null : (oe.get(vid) ?? null)));
    const cr = (al_truthy(cP) ? tail(head(ce)) : (al_truthy(zipP) ? null : (ce.get(vid) ?? null)));
    const t2P = (al_truthy(zipP) ? (pairp(t2e) && al_bool((head(head(t2e)) === vid))) : null);
    const t2 = (al_truthy(t2P) ? tail(head(t2e)) : (al_truthy(zipP) ? null : (t2e.get(vid) ?? null)));
    if ((al_truthy(zipP) && (!(vid === i)))) {
      return sym("restart");
    } else {
      return xaAirRaIvBuildListLoop(vregs, al_wrap((i + 1n)), n, spans, arenaM, mustSpillM, xpc, rng, hasArena, hasMs, xqMode, xq, zipP, (al_truthy(fP) ? xaAirRaEvDropEq(tail(fe), vid) : fe), (al_truthy(tP) ? xaAirRaEvDropEq(tail(te), vid) : te), (al_truthy(iP) ? xaAirRaEvDropEq(tail(ie), vid) : ie), (al_truthy(oP) ? xaAirRaEvDropEq(tail(oe), vid) : oe), (al_truthy(cP) ? xaAirRaEvDropEq(tail(ce), vid) : ce), (al_truthy(lP) ? xaAirRaEvDropEq(tail(le), vid) : le), (al_truthy(t2P) ? xaAirRaEvDropEq(tail(t2e), vid) : t2e), cons(
        (
          al_truthy(xqMode)
            ? [
              vid,
              rep,
              s,
              e,
              crossSp,
              crossCall,
              fh,
              th,
              ah,
              msh,
              null,
              xp,
              ein,
              eout,
              rs,
              cr,
              ((xr === null) ? 0n : tail(xr)),
              t2
            ]
            : [vid, rep, s, e, crossSp, crossCall, fh, th, ah, msh, null, xp, ein, eout, rs, cr]
        ),
        acc
      ));
    }
  }
}

/** Builds full `ra-ivinfo` (intervals, flag ranges, safepoints, calls, clobbers, arena exits), with a fast single-block bypass. */
export function xaAirRaBuildIntervalsCore(mfn: unknown, order: unknown, liveIn: unknown, liveOut: unknown, singleBlkP: unknown): unknown {
  return xaAirRaBuildIntervalsTgt(mfn, order, liveIn, liveOut, singleBlkP, null);
}

/**
 * xa-air-ra-build-intervals-core for the allocator of `target` (nil: the checker's explicit records): the records get
 * the compact crossing form with clobber masks and the bundle carries the clobber structure (slot 12).
 * When `has-arena-p` is nil, skips the whole-function arena-CFG scan.
 */
export function xaAirRaBuildIntervalsTgtOpt(mfn: unknown, order: unknown, liveIn: unknown, liveOut: unknown, singleBlkP: unknown, target: unknown, hasArenaP: unknown): unknown {
  const vregs = al_vec_ref(mfn, 2n);
  const nv = al_len(vregs);
  const blks = al_vec_ref(mfn, 3n);
  const acfg = ((!al_truthy(hasArenaP)) ? cons(new Map(), new Map()) : (al_truthy(singleBlkP) ? (() => {
    const minsts0 = al_vec_ref(al_vec_ref(blks, 0n), 4n);
    return cons(tail(xaAirRaAssignArenaIdsInsts(minsts0, 0n, al_len(minsts0), 0n, 1n, new Map())), new Map());
  })() : xaAirRaComputeArenaCfg(blks, order)));
  const idMap = head(acfg);
  const arenaIn = tail(acfg);
  const mustSpillM = (
    (al_truthy(singleBlkP) || (al_vec_ref(mfn, 5n) === null))
      ? new Map()
      : xaAirRaComputeMustSpillLoop(blks, order, liveIn, new Map())
  );
  const x64P = (al_bool((!(target === null))) && al_equal(xaAirRaTgtName(target), "x86-64"));
  const wres = xaAirRaIvWalkBlks(order, blks, liveIn, liveOut, idMap, arenaIn, 0n, singleBlkP, new Map(), null, null, new Map(), new Map(), null, null, null, null, null, null, new Map(), null, null, null, null, x64P, null);
  const arenaM = al_vec_ref(wres, 3n);
  const frList = al_vec_ref(wres, 4n);
  const spList = al_vec_ref(wres, 5n);
  const callList = al_vec_ref(wres, 6n);
  const clobList = al_vec_ref(wres, 7n);
  const aeList = al_vec_ref(wres, 8n);
  const fclobList = al_vec_ref(wres, 9n);
  const blkSpans = al_vec_ref(wres, 10n);
  const rngs = (al_truthy(singleBlkP) ? null : (((!(target === null)) &&
    (nv > 0n) &&
    (nv <= 4000n) &&
    al_truthy(xaAirRaLivVregsLimOkP(vregs, 0n, nv, nv))) ? xaAirRaRngdBuild(reverse(order), blks, liveIn, liveOut, blkSpans, nv) : xaAirRaRngBuild(reverse(order), blks, liveIn, liveOut, blkSpans)));
  const rng = (al_truthy(singleBlkP) ? null : head(rngs));
  const segs = (al_truthy(singleBlkP) ? null : tail(rngs));
  const spans1 = (
    al_truthy(singleBlkP)
      ? xaAirRaIvRevBlks(reverse(order), blks, liveIn, liveOut, blkSpans, al_vec_ref(wres, 0n), new Map())
      : null
  );
  const cspList = al_vec_ref(wres, 12n);
  const xpc = xaAirRaXpContext(spList, callList, clobList, cspList);
  const clobMap = ((target === null) ? null : xaAirRaBuildClobMap(target, spList, callList, clobList));
  const xq = (
    ((target === null) || (xpc === null))
      ? null
      : xaAirRaXqContext(xpc, clobMap, target, al_vec_ref(wres, 16n))
  );
  const ecp = (al_truthy(singleBlkP) ? cons(null, null) : xaAirRaEcPartnerMaps(order, blks, null, null));
  const fixedEv = xaAirRaSortCar(reverse(al_vec_ref(wres, 1n)));
  const tiedEv = xaAirRaSortCar(reverse(al_vec_ref(wres, 2n)));
  const tied2Ev = xaAirRaSortCar(reverse(al_vec_ref(wres, 17n)));
  const croots = xaAirRaCcRoots(al_vec_ref(wres, 11n), al_vec_ref(wres, 15n), al_vec_ref(wres, 14n), nv);
  const hasArena = al_bool((al_len(arenaM) > 0n));
  const hasMs = al_bool((al_len(mustSpillM) > 0n));
  const ivs0 = xaAirRaIvBuildListLoop(vregs, 0n, nv, spans1, arenaM, mustSpillM, xpc, rng, hasArena, hasMs, al_bool((!(target === null))), xq, true, fixedEv, tiedEv, head(ecp), tail(ecp), croots, segs, tied2Ev, null);
  const ivs = (
    al_eq(ivs0, sym("restart"))
      ? xaAirRaIvBuildListLoop(vregs, 0n, nv, spans1, arenaM, mustSpillM, xpc, rng, hasArena, hasMs, al_bool((!(target === null))), xq, null, xaAirRaEvToMap(fixedEv, sym("first"), new Map()), xaAirRaEvToMap(tiedEv, sym("tied"), new Map()), xaAirRaEvToMap(head(ecp), sym("uniq"), new Map()), xaAirRaEvToMap(tail(ecp), sym("uniq"), new Map()), xaAirRaEvToMap(croots, sym("first"), new Map()), xaAirRaEvToMap(segs, sym("segs"), new Map()), xaAirRaEvToMap(tied2Ev, sym("first"), new Map()), null)
      : ivs0
  );
  return [
    sym("ra-ivinfo"),
    ivs,
    frList,
    spList,
    callList,
    clobList,
    aeList,
    blkSpans,
    mustSpillM,
    fclobList,
    cspList,
    al_vec_ref(wres, 13n),
    clobMap
  ];
}

/** Compatibility wrapper for `xa-air-ra-build-intervals-tgt-opt` with arena scanning enabled. */
export function xaAirRaBuildIntervalsTgt(mfn: unknown, order: unknown, liveIn: unknown, liveOut: unknown, singleBlkP: unknown, target: unknown): unknown {
  return xaAirRaBuildIntervalsTgtOpt(mfn, order, liveIn, liveOut, singleBlkP, target, true);
}

/** Multi-block interval-construction entry point wrapping `xa-air-ra-build-intervals-core`. */
export function xaAirRaBuildIntervals(mfn: unknown, order: unknown, liveIn: unknown, liveOut: unknown): unknown {
  return xaAirRaBuildIntervalsCore(mfn, order, liveIn, liveOut, null);
}

/** Active positions of ascending ranges `rs` within [from-s, lim], ignoring cold-tail positions past `lim` for hot values. */
// local
function xaAirRaRangesLenLim(rs: unknown, fromS: bigint, lim: bigint, acc: bigint): bigint {
  if ((rs === null)) {
    return acc;
  } else {
    const r = head(rs);
    const lo0 = head(r);
    const hi0 = tail(r);
    if ((lo0 > lim)) {
      return acc;
    } else if ((hi0 < fromS)) {
      return xaAirRaRangesLenLim(tail(rs), fromS, lim, acc);
    } else {
      const lo = ((lo0 < fromS) ? fromS : lo0);
      const hi = ((hi0 > lim) ? lim : hi0);
      return xaAirRaRangesLenLim(tail(rs), fromS, lim, al_wrap((acc + al_wrap((al_wrap((hi - lo)) + 1n)))));
    }
  }
}

/** Hot active register-time of `rs` from `from-s` onward: clamps at `hot-end` for hot intervals, full length for cold ones. */
export function xaAirRaRangesLenHot(rs: unknown, fromS: bigint, hotEnd: bigint): bigint {
  if (((hotEnd >= 0n) && (fromS <= hotEnd))) {
    return xaAirRaRangesLenLim(rs, fromS, hotEnd, 0n);
  } else {
    return xaAirRaRangesLenFrom(rs, fromS, 0n);
  }
}

/** Collects all unexpired occupancy records in `occ` whose live ranges intersect `rs`. */
export function xaAirRaLxConflicts(occ: unknown, rs: unknown, s: bigint, acc: unknown): unknown {
  if ((occ === null)) {
    return acc;
  } else if (((head(head(occ)) >= s) && al_truthy(xaAirRaRangesMeetP(head(tail(head(occ))), rs)))) {
    return xaAirRaLxConflicts(tail(occ), rs, s, cons(head(occ), acc));
  } else {
    return xaAirRaLxConflicts(tail(occ), rs, s, acc);
  }
}

/** Sums weight, hot active length from `s`, max span end, and `ptr`/safepoint-crossing flag across conflicts in `occ`. */
// local
function xaAirRaEvictManyLoop(occ: unknown, rs: unknown, s: bigint, hotEnd: bigint, weightM: unknown, wsum: bigint, lsum: bigint, mend: bigint, keep: unknown): unknown {
  if ((occ === null)) {
    return [wsum, lsum, mend, keep];
  } else if (((head(head(occ)) >= s) && al_truthy(xaAirRaRangesMeetP(head(tail(head(occ))), rs)))) {
    const ent = head(occ);
    const other = tail(tail(ent));
    const w = xaAirRaIvWeight(al_vec_ref(other, 0n), weightM);
    const rl = xaAirRaRangesLenHot(head(tail(ent)), s, hotEnd);
    const k1 = (
      al_truthy(keep)
        ? keep
        : al_or(
          ((al_len(other) > 4n) ? al_vec_ref(other, 4n) : null),
          () => (
            al_equal(al_vec_ref(other, 1n), "ptr") ||
            al_bool((!(al_eq(xaAirRaRepKind(al_vec_ref(other, 1n)), sym("raw-int")))))
          )
        )
    );
    return xaAirRaEvictManyLoop(tail(occ), rs, s, hotEnd, weightM, al_wrap((wsum + w)), al_wrap((lsum + rl)), xaAirRaMax2(mend, head(ent)), k1);
  } else {
    return xaAirRaEvictManyLoop(tail(occ), rs, s, hotEnd, weightM, wsum, lsum, mend, keep);
  }
}

/** Multi-occupant eviction score for `occ` (only called on `'many` conflicts); returns `(density . max-end)` or nil. */
export function xaAirRaEvictMany(occ: unknown, rs: unknown, s: bigint, hotEnd: bigint, ivD: bigint, ivW: bigint, weightM: unknown): unknown {
  const sm = xaAirRaEvictManyLoop(occ, rs, s, hotEnd, weightM, 0n, 0n, -1n, null);
  const ws = al_vec_ref(sm, 0n);
  const ow = xaAirRaDensityLen(ws, al_vec_ref(sm, 1n));
  if ((((ws < 100n) && (ivW >= 100n) && (!(al_truthy(al_vec_ref(sm, 3n))))) ||
    ((ws < ivW) && (ow < ivD)))) {
    return cons(ow, al_vec_ref(sm, 2n));
  } else {
    return null;
  }
}

/** Fallback step of `xa-air-ra-lx-find-evict` checking `'many` conflicts before advancing to `(cdr cands)`. */
// local
function xaAirRaLxFindEvictRest(ent: unknown, i: unknown, cands: unknown, active: unknown, rs: unknown, s: unknown, cm: unknown, hotEnd: unknown, ivLen: unknown, ivD: unknown, ivW: unknown, weightM: unknown, best: unknown, bestW: unknown, bestEnd: unknown): unknown {
  const sc = (
    al_eq(ent, sym("many"))
      ? xaAirRaEvictMany(al_vec_ref(active, i), rs, s, hotEnd, ivD, ivW, weightM)
      : null
  );
  if (((!(sc === null)) &&
    ((best < 0n) || (head(sc) < bestW) || ((head(sc) === bestW) && (tail(sc) > bestEnd))))) {
    return xaAirRaLxFindEvict(
      tail(cands),
      active,
      rs,
      s,
      cm,
      hotEnd,
      ivLen,
      ivD,
      ivW,
      weightM,
      i,
      head(sc),
      tail(sc)
    );
  } else {
    return xaAirRaLxFindEvict(
      tail(cands),
      active,
      rs,
      s,
      cm,
      hotEnd,
      ivLen,
      ivD,
      ivW,
      weightM,
      best,
      bestW,
      bestEnd
    );
  }
}

/** Removes all conflicting occupancy records `confs` from `loc-map` and `occ` and prepends their intervals to `spills`. */
export function xaAirRaLxEvictDrop(confs: unknown, locMap: unknown, occ: unknown, spills: unknown): unknown {
  if ((confs === null)) {
    return [locMap, occ, spills];
  } else {
    const ent = head(confs);
    const other = tail(tail(ent));
    return xaAirRaLxEvictDrop(tail(confs), mapDel(locMap, al_vec_ref(other, 0n)), xaAirRaOccDrop(occ, ent, null), cons(other, spills));
  }
}

/**
 * Attempts to relocate an un-coalesced lone occupant of fixed register `fi` into a free caller-saved or already-used
 * register (zero new callee saves); returns `(list fi ent r)` or nil.
 */
export function xaAirRaLxRelocFixed(fi: bigint, rs: unknown, s: bigint, cx: unknown, active: unknown, pm: unknown, used: bigint): unknown {
  const ent = xaAirRaLxConflict(al_vec_ref(active, fi), rs, s, null);
  if ((!pairp(ent))) {
    return null;
  } else {
    const v = tail(tail(ent));
    if (((al_vec_ref(v, 2n) <= 0n) ||
      (!(al_vec_ref(v, 6n) === null)) ||
      (!(xaAirRaIvEin(v) === null)) ||
      (!(xaAirRaIvEout(v) === null)) ||
      (!(xaAirRaIvCroot(v) === null)))) {
      return null;
    } else {
      const code = xaAirRaLxCandCode(v, al_vec_ref(cx, 3n));
      if ((code === null)) {
        return null;
      } else {
        const vc = al_vec_ref(al_vec_ref(cx, 6n), code);
        const vrs = head(tail(ent));
        const vcm = (
          ((code === 1n) && (al_vec_ref(cx, 13n)).has(xaAirRaIvClass(v)))
            ? (xaAirRaLxClobMask(v, cx) | al_vec_ref(al_vec_ref(cx, 7n), 0n))
            : xaAirRaLxClobMask(v, cx)
        );
        const r = xaAirRaLxRelocPick(vc, fi, v, vrs, vcm, active, pm, (used | al_vec_ref(cx, 10n)), true);
        if ((r >= 0n)) {
          return [fi, ent, r];
        } else {
          return null;
        }
      }
    }
  }
}

/** Runs post-scan edge-copy recoalescing when eviction did not run, using only already-used registers. */
export function xaAirRaLxRecoalOnly(sortedIvs: unknown, cx: unknown, st: unknown): unknown {
  const n = al_len(al_vec_ref(cx, 4n));
  const occ = xaAirRaLxRefillOcc(
    sortedIvs,
    al_vec_ref(st, 0n),
    al_vec_ref(cx, 5n),
    xaAirListToVec(xaAirW13bNNils(n, null))
  );
  const lm1 = xaAirRaLxRecoalLoop(sortedIvs, cx, al_vec_ref(st, 0n), occ, al_vec_ref(st, 4n));
  return [
    lm1,
    al_vec_ref(st, 1n),
    al_vec_ref(st, 2n),
    al_vec_ref(st, 3n),
    al_vec_ref(st, 4n),
    al_vec_ref(st, 5n)
  ];
}

/** Prepends the intervals of untried refill pairs to the remaining-spill list `rem`. */
export function xaAirRaLxRefillRest(pairs: unknown, rem: unknown): unknown {
  if ((pairs === null)) {
    return rem;
  } else {
    return xaAirRaLxRefillRest(tail(pairs), cons(tail(head(pairs)), rem));
  }
}

