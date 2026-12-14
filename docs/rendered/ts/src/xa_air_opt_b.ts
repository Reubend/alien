// [Alien pure view (ts) | 202 fns, 0 structs | 0 effectful]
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

/** Checks if any fact on a value is provably disjoint from a queried kind to fold h.is to false. */
export function xaAirOptHFactsDisjointP(flist: unknown, kind: unknown): unknown {
  if ((flist === null)) {
    return null;
  } else if (al_truthy(xaAirOptHFactDisjointP(head(flist), kind))) {
    return true;
  } else {
    return xaAirOptHFactsDisjointP(tail(flist), kind);
  }
}

/** Checks whether a fact list proves tag 7 (nil), allowing h.null? to fold to true. */
export function xaAirOptHFactsIsNilP(flist: unknown): unknown {
  return al_bool((xaAirOptHFactsKnownTag(flist) === 7n));
}

/** Checks whether a fact list proves a concrete non-7 tag or internal non-nil fact, allowing h.null? to fold to false. */
export function xaAirOptHFactsNonNilP(flist: unknown): unknown {
  return al_or(
    xaAirOptListHasEqP(flist, "non-nil"),
    () => (() => {
      const tg = xaAirOptHFactsKnownTag(flist);
      return (al_bool((tg >= 0n)) && al_bool((!(tg === 7n))));
    })()
  );
}

/**
 * Records the branch-condition descriptors the AIR-H fact pass reads from `cond-m`, keyed by each result's SSA name:
 * `h.eq` as `('eq a b)` (its true edge shares the operands' facts), and the raw low-tag chain of the `case` type
 * dispatch, `(l.val.bits x)` as `('bits x-op)` and `(l.and bits 7)` as `('lowtag x-op)`, so a test of that tag folds.
 */
export function xaAirOptHNoteCondSrc(condM: unknown, opstr: unknown, d0: unknown, args: unknown): unknown {
  if ((!(stringp(d0) && pairp(args)))) {
    return condM;
  } else {
    const n = al_len(opstr);
    if (((n === 4n) &&
      al_equal(opstr, "h.eq") &&
      pairp(tail(args)) &&
      (al_eq(xaAirVOpTag(nth(0n, args)), sym("var")) || al_eq(xaAirVOpTag(nth(1n, args)), sym("var"))))) {
      return mapPut(condM, d0, [sym("eq"), nth(0n, args), nth(1n, args)]);
    } else if (((n === 10n) && al_equal(opstr, "l.val.bits") && (tail(args) === null))) {
      return mapPut(condM, d0, [sym("bits"), head(args)]);
    } else if (((n === 5n) && al_equal(opstr, "l.and"))) {
      const vk = xaAirOptLKgfVarImm(args);
      const src = ((pairp(vk) && al_equal(tail(vk), 7n)) ? (condM.get(head(vk)) ?? null) : null);
      if ((pairp(src) && al_eq(head(src), sym("bits")))) {
        return mapPut(condM, d0, [sym("lowtag"), nth(1n, src)]);
      } else {
        return condM;
      }
    } else {
      return condM;
    }
  }
}

/** `(x-op . k)` for an `l.eq` / `l.ne` comparing the low tag recorded for `x-op` with the constant `k`, else nil. */
export function xaAirOptHLowtagTest(condM: unknown, args: unknown): unknown {
  const vk = xaAirOptLKgfVarImm(args);
  const src = (pairp(vk) ? (condM.get(head(vk)) ?? null) : null);
  if ((pairp(src) && al_eq(head(src), sym("lowtag")))) {
    return cons(nth(1n, src), tail(vk));
  } else {
    return null;
  }
}

/**
 * Classifies the tests the AIR-H fact pass can decide, only when their operand spines support the specialized
 * paths: `h.check`, `h.is`, `h.null?`, and a raw low-tag `l.eq` / `l.ne` (xa-air-opt-h-lowtag-test).
 */
export function xaAirOptHFactsInstClass(opstr: unknown, dsts: unknown, args: unknown, condM: unknown): unknown {
  if ((!(pairp(dsts) && pairp(args)))) {
    return null;
  } else if ((al_equal(opstr, "h.check") && pairp(tail(args)))) {
    return sym("check");
  } else if ((al_equal(opstr, "h.is") && pairp(tail(args)))) {
    return sym("is");
  } else if (al_equal(opstr, "h.null?")) {
    return sym("null");
  } else if (((al_equal(opstr, "l.eq") || al_equal(opstr, "l.ne")) &&
    pairp(xaAirOptHLowtagTest(condM, args)))) {
    return sym("lowtag");
  } else {
    return null;
  }
}

/**
 * `(x-op . kind)` of a classified test: the tested operand with the queried kind (`h.is`), nil (`h.null?`), or for a
 * raw low-tag test the pair `(k . eq-p)` of the constant compared against and whether the test is an `l.eq`.
 */
export function xaAirOptHFactsTestSpec(class_: unknown, opstr: unknown, args: unknown, condM: unknown): unknown {
  if (al_eq(class_, sym("is"))) {
    return cons(nth(1n, args), xaAirVOpArg1(nth(0n, args)));
  } else if (al_eq(class_, sym("lowtag"))) {
    const lt = xaAirOptHLowtagTest(condM, args);
    return cons(head(lt), cons(tail(lt), al_equal(opstr, "l.eq")));
  } else {
    return cons(nth(0n, args), null);
  }
}

/**
 * Returns a predicate's proven boolean result, or 'unknown when the facts cannot fold it. A raw low-tag test folds
 * either way once the facts name the operand's tag (xa-air-opt-h-facts-known-tag), as a decided `h.is` does.
 */
export function xaAirOptHFactsTestTruth(class_: unknown, xf: unknown, kind: unknown): unknown {
  if (al_eq(class_, sym("is"))) {
    if (al_truthy(xaAirOptHFactsSatisfyP(xf, kind))) {
      return true;
    } else if (al_truthy(xaAirOptHFactsDisjointP(xf, kind))) {
      return null;
    } else {
      return sym("unknown");
    }
  } else if (al_eq(class_, sym("lowtag"))) {
    const tg = xaAirOptHFactsKnownTag(xf);
    if ((tg < 0n)) {
      return sym("unknown");
    } else if (al_truthy(tail(kind))) {
      return al_equal(tg, head(kind));
    } else {
      return al_bool((!(al_equal(tg, head(kind)))));
    }
  } else if (al_truthy(xaAirOptHFactsIsNilP(xf))) {
    return true;
  } else if (al_truthy(xaAirOptHFactsNonNilP(xf))) {
    return null;
  } else {
    return sym("unknown");
  }
}

/**
 * Records the variable tested by an unfolded `h.is` or `h.null?` so its outgoing edges can learn different facts; an
 * unfolded raw low-tag test records nothing.
 */
export function xaAirOptHFactsTestSource(class_: unknown, condM: unknown, d0: unknown, xOp: unknown, kind: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(xOp), sym("var"))))) {
    return condM;
  } else if (al_eq(class_, sym("is"))) {
    return mapPut(condM, d0, [sym("is"), kind, xaAirVOpArg1(xOp)]);
  } else if (al_eq(class_, sym("null"))) {
    return mapPut(condM, d0, [sym("null"), xaAirVOpArg1(xOp)]);
  } else {
    return condM;
  }
}

/** Single-pass reverse-RPO use-count DCE (max 2 passes if loop-carried; reuses updated uses-m) */
export function xaAirOptDceRpoLoopU(blocks: unknown, revRpo: unknown, usesM: unknown, remIters: unknown, anyChanged: unknown): unknown {
  if ((remIters <= 0n)) {
    return cons(blocks, anyChanged);
  } else {
    const nb = al_len(blocks);
    const res = xaAirOptDceRevRpoBlks(revRpo, blocks, usesM, new Map(), null);
    const blksM = nth(0n, res);
    const uses1 = nth(1n, res);
    const chg = nth(2n, res);
    if ((chg === null)) {
      return cons(blocks, anyChanged);
    } else {
      const nblocks = xaAirOptHMergeBlks(blocks, 0n, nb, blksM, null);
      if (((nb <= 1n) || (remIters <= 1n))) {
        return cons(nblocks, true);
      } else {
        return xaAirOptDceRpoLoopU(nblocks, revRpo, uses1, al_wrap((remIters - 1n)), true);
      }
    }
  }
}

/** Counts initial uses and runs the bounded reverse-RPO DCE fixpoint loop. */
export function xaAirOptDceRpoLoop(blocks: unknown, revRpo: unknown, remIters: unknown, anyChanged: unknown): unknown {
  if ((remIters <= 0n)) {
    return cons(blocks, anyChanged);
  } else {
    const usesM = xaAirOptCountUsesBlks(blocks, 0n, al_len(blocks), new Map());
    return xaAirOptDceRpoLoopU(blocks, revRpo, usesM, remIters, anyChanged);
  }
}

/**
 * Runs single-pass reverse-RPO effect-safe DCE, using `!map` `xa-air-opt-dce-live-blks` only when all blocks are
 * reachable with neither handler blocks nor `h.case` instructions (preserving exact use-count semantics on exceptional CFGs).
 */
export function xaAirOptDceWithRpo(blocks: unknown, blkidx: unknown, rpoOpt: unknown): unknown {
  const nb = al_len(blocks);
  if ((nb <= 0n)) {
    return cons(blocks, null);
  } else {
    const rpo = ((nb === 1n) ? [0n] : ((!(rpoOpt === null)) ? rpoOpt : head(xaAirOptBlksRpo(blocks, blkidx))));
    const revRpo = ((nb === 1n) ? rpo : reverse(rpo));
    if (((xaListLen(rpo) === nb) &&
      (!(al_truthy(xaAirOptHasHandlerP(blocks, 0n, nb)))) &&
      (!(al_truthy(xaAirOptRpoHasHcaseP(rpo, blocks)))))) {
      return xaAirOptDceLiveBlks(revRpo, blocks);
    } else {
      const dr = xaAirOptDceRpoLoop(blocks, revRpo, 1n, null);
      if ((tail(dr) === null)) {
        return cons(blocks, null);
      } else {
        return cons(head(dr), true);
      }
    }
  }
}

/** Mark operands of a retained instruction or terminator in the reverse-SSA sweep. The set is local to this sweep. */
// local
/** @unique live: !map, -> !map */
function xaAirOptDceLiveOps(wl: unknown, live: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((wl === null)) {
    return live;
  } else {
    const op = head(wl);
    const rem = tail(wl);
    if ((!pairp(op))) {
      return xaAirOptDceLiveOps(rem, live);
    } else {
      const tag = head(op);
      if (al_eq(tag, sym("var"))) {
        return xaAirOptDceLiveOps(rem, mapPut(live, head(tail(op)), 1n));
      } else if (al_eq(tag, sym("blk-ref"))) {
        const args = nth(2n, op);
        return xaAirOptDceLiveOps(((rem === null) ? args : xaRevPrepend(args, rem)), live);
      } else if (al_eq(tag, sym("sw-arm"))) {
        const bref = nth(2n, op);
        if ((pairp(bref) && al_eq(head(bref), sym("blk-ref")))) {
          const args = nth(2n, bref);
          return xaAirOptDceLiveOps(((rem === null) ? args : xaRevPrepend(args, rem)), live);
        } else {
          return xaAirOptDceLiveOps(rem, live);
        }
      } else {
        return xaAirOptDceLiveOps(rem, live);
      }
    }
  }
}

/**
 * Sweep one block backwards, retaining a unique mark set across both instructions and block boundaries.
 * In reverse RPO of reachable SSA, all uses of a result have already been seen at its def, including edge arguments.
 */
// local
/** @unique live: !map */
function xaAirOptDceLiveSweep(blocks: unknown, todo: unknown, live: ReadonlyMap<unknown, unknown>, edits: unknown, b: unknown, insts: unknown, i: unknown, acc: unknown, changed: unknown, dstTail: unknown): unknown {
  if ((i >= 0n)) {
    const ins = al_vec_ref(insts, i);
    const first = al_eq(dstTail, sym("start"));
    const dsts = (al_truthy(first) ? xaAirInstDsts(ins) : dstTail);
    const unused = (pairp(dsts) && al_bool((!live.has(head(head(dsts))))));
    if ((al_truthy(unused) && pairp(tail(dsts)))) {
      return xaAirOptDceLiveSweep(blocks, todo, live, edits, b, insts, i, acc, changed, tail(dsts));
    } else if ((al_truthy(unused) && al_truthy(xaAirOptDceDeadEffectsP(ins, first)))) {
      return xaAirOptDceLiveSweep(blocks, todo, live, edits, b, insts, al_wrap((i - 1n)), (
        al_truthy(changed)
          ? acc
          : xaAirOptDceCopySuffix(insts, al_wrap((i + 1n)), al_wrap((al_len(insts) - 1n)), null)
      ), true, sym("start"));
    } else {
      return xaAirOptDceLiveSweep(blocks, todo, xaAirOptDceLiveOps(xaAirInstArgs(ins), live), edits, b, insts, al_wrap((i - 1n)), (al_truthy(changed) ? cons(ins, acc) : null), changed, sym("start"));
    }
  } else {
    const nextEdits = (
      al_truthy(changed)
        ? (() => {
          const blk = al_vec_ref(blocks, b);
          return mapPut(edits, b, xaAirMkBlk(
            xaAirBlkId(blk),
            xaAirBlkName(blk),
            xaAirBlkParams(blk),
            xaAirListToVec(acc),
            xaAirBlkTerm(blk),
            xaAirBlkAttrs(blk)
          ));
        })()
        : edits
    );
    if ((todo === null)) {
      if ((al_len(nextEdits) === 0n)) {
        return cons(blocks, null);
      } else {
        return cons(xaAirOptHMergeBlks(blocks, 0n, al_len(blocks), nextEdits, null), true);
      }
    } else {
      const nextB = head(todo);
      const blk = al_vec_ref(blocks, nextB);
      const nextInsts = xaAirBlkInsts(blk);
      const term = xaAirBlkTerm(blk);
      return xaAirOptDceLiveSweep(blocks, tail(todo), ((term === null) ? live : xaAirOptDceLiveOps(xaAirTermArgs(term), live)), nextEdits, nextB, nextInsts, al_wrap((al_len(nextInsts) - 1n)), null, null, sym("start"));
    }
  }
}

/** Start the reverse SSA sweep with no open block and a private mark set. */
// local
function xaAirOptDceLiveBlks(revRpo: unknown, blocks: unknown): unknown {
  return xaAirOptDceLiveSweep(blocks, revRpo, new Map(), new Map(), -1n, null, -1n, null, null, sym("start"));
}

/** DCE after unreachable pruning. Keep use-count semantics on exceptional CFGs, or if no full RPO is available. */
export function xaAirOptDceAfterPrune(pr: unknown, exceptional: unknown): unknown {
  const blocks = nth(0n, pr);
  const nb = al_len(blocks);
  const rpo = nth(3n, pr);
  if (((!al_truthy(exceptional)) && (nb === 1n))) {
    return xaAirOptDceLiveBlks([0n], blocks);
  } else if (((!al_truthy(exceptional)) && pairp(rpo) && (xaListLen(rpo) === nb))) {
    return xaAirOptDceLiveBlks(reverse(rpo), blocks);
  } else {
    return xaAirOptDceWithRpo(blocks, nth(1n, pr), rpo);
  }
}

/** Runs reverse-RPO effect-safe DCE without a cached RPO, returning `(blocks . changed-p)`. */
export function xaAirOptDceCore(blocks: unknown, blkidx: unknown): unknown {
  return xaAirOptDceWithRpo(blocks, blkidx, null);
}

/** Standalone reverse-RPO effect-safe DCE pass on an AIR function, rebuilding metadata if modified. */
export function xaAirOptDceFn(fn: unknown): unknown {
  const dr = xaAirOptDceCore(xaAirFnBlocks(fn), xaAirFnBlkidx(fn));
  if ((tail(dr) === null)) {
    return fn;
  } else {
    return xaAirOptRebuildFn(fn, head(dr));
  }
}

/** Canonical ordered strict predicate of an `l.fcmp` operand list, "olt" or "ogt" (aliases included), else nil. */
export function xaAirOptLFmmPred(args: unknown): unknown {
  const p = (
    (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-sym")))
      ? al_str(xaAirVOpArg1(head(args)))
      : ""
  );
  if ((al_equal(p, "olt") || al_equal(p, "lt") || al_equal(p, "<"))) {
    return "olt";
  } else if ((al_equal(p, "ogt") || al_equal(p, "gt") || al_equal(p, ">"))) {
    return "ogt";
  } else {
    return null;
  }
}

/** The `l.fcmp` instruction of `insts` that defines `c` (scanning back from index `i`), or nil. */
export function xaAirOptLFmmDef(insts: unknown, i: bigint, c: unknown): unknown {
  if ((i < 0n)) {
    return null;
  } else {
    const ins = al_vec_ref(insts, i);
    const ds = xaAirInstDsts(ins);
    if ((pairp(ds) && al_equal(al_str(head(head(ds))), al_str(c)))) {
      if (al_equal(al_str(xaAirInstOp(ins)), "l.fcmp")) {
        return ins;
      } else {
        return null;
      }
    } else {
      return xaAirOptLFmmDef(insts, al_wrap((i - 1n)), c);
    }
  }
}

/** Index of the only position where operand lists `xs` and `ys` (equal length) differ, else -1. */
export function xaAirOptLFmmDiff(xs: unknown, ys: unknown, i: bigint, k: bigint): bigint {
  if (((xs === null) && (ys === null))) {
    return k;
  } else if (((xs === null) || (ys === null))) {
    return -1n;
  } else if (al_equal(head(xs), head(ys))) {
    return xaAirOptLFmmDiff(tail(xs), tail(ys), al_wrap((i + 1n)), k);
  } else if ((k >= 0n)) {
    return -1n;
  } else {
    return xaAirOptLFmmDiff(tail(xs), tail(ys), al_wrap((i + 1n)), i);
  }
}

/** `(op p q)` computing what a `br` on `l.fcmp pred x y` passes (`tv` when true, `fv` when false), or nil. */
export function xaAirOptLFmmSel(pred: unknown, x: unknown, y: unknown, tv: unknown, fv: unknown): unknown {
  if ((al_equal(tv, x) && al_equal(fv, y))) {
    return [(al_equal(pred, "olt") ? "l.fmin" : "l.fmax"), x, y];
  } else if ((al_equal(tv, y) && al_equal(fv, x))) {
    return [(al_equal(pred, "olt") ? "l.fmax" : "l.fmin"), y, x];
  } else {
    return null;
  }
}

/** Copy of operand list `xs` with position `k` replaced by `op`. */
export function xaAirOptLFmmPut(xs: unknown, k: bigint, op: unknown, i: bigint, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaAirOptLFmmPut(tail(xs), k, op, al_wrap((i + 1n)), cons(((i === k) ? op : head(xs)), acc));
  }
}

/**
 * `(args k1 k2)` locating the one differing operand of two operand lists: top-level position k1 (k2 = -1), or
 * position k2 inside the `blk-ref` both lists hold at k1 (same target). Nil unless exactly one operand differs.
 */
export function xaAirOptLFmmPath(xs: unknown, ys: unknown): unknown {
  const k1 = xaAirOptLFmmDiff(xs, ys, 0n, -1n);
  if ((k1 < 0n)) {
    return null;
  } else {
    const a = nth(k1, xs);
    const b = nth(k1, ys);
    if ((al_eq(xaAirVOpTag(a), sym("blk-ref")) &&
      al_eq(xaAirVOpTag(b), sym("blk-ref")) &&
      al_equal(xaAirVOpArg1(a), xaAirVOpArg1(b)))) {
      const k2 = xaAirOptLFmmDiff(xaAirVOpArg2(a), xaAirVOpArg2(b), 0n, -1n);
      if ((k2 < 0n)) {
        return null;
      } else {
        return [xs, k1, k2];
      }
    } else {
      return [xs, k1, -1n];
    }
  }
}

/** The operand at path `p` (xa-air-opt-l-fmm-path) of operand list `xs`. */
export function xaAirOptLFmmAt(xs: unknown, p: unknown): unknown {
  if ((nth(2n, p) < 0n)) {
    return nth(nth(1n, p), xs);
  } else {
    return nth(nth(2n, p), xaAirVOpArg2(nth(nth(1n, p), xs)));
  }
}

/** Operand list `xs` with the operand at path `p` replaced by `op`. */
export function xaAirOptLFmmSet(xs: unknown, p: unknown, op: unknown): unknown {
  const k1 = nth(1n, p);
  const k2 = nth(2n, p);
  if ((k2 < 0n)) {
    return xaAirOptLFmmPut(xs, k1, op, 0n, null);
  } else {
    const r = nth(k1, xs);
    return xaAirOptLFmmPut(xs, k1, [sym("blk-ref"), xaAirVOpArg1(r), xaAirOptLFmmPut(xaAirVOpArg2(r), k2, op, 0n, null)], 0n, null);
  }
}

/** The empty, parameterless and attribute-free block the argument-free target `r` names, or nil. */
export function xaAirOptLFmmArm(r: unknown, blocks: unknown, blkidx: unknown): unknown {
  const bi = ((xaAirVOpArg2(r) === null) ? (blkidx.get(xaAirVOpArg1(r)) ?? null) : null);
  if ((bi === null)) {
    return null;
  } else {
    const b = al_vec_ref(blocks, bi);
    if (((xaAirBlkParams(b) === null) &&
      (al_len(xaAirBlkInsts(b)) === 0n) &&
      (xaAirBlkAttrs(b) === null) &&
      (!(xaAirBlkTerm(b) === null)))) {
      return b;
    } else {
      return null;
    }
  }
}

/**
 * `(term-op attrs src t-args f-args path)` of the select a `br` with targets `r1` / `r2` performs (see the section
 * comment), or nil: one block J reached with different arguments, or two empty arms with matching terminators.
 */
export function xaAirOptLFmmShape(r1: unknown, r2: unknown, term: unknown, blocks: unknown, blkidx: unknown): unknown {
  if (al_equal(xaAirVOpArg1(r1), xaAirVOpArg1(r2))) {
    const p = xaAirOptLFmmPath([r1], [r2]);
    if ((p === null)) {
      return null;
    } else {
      return ["jump", null, xaAirTermSrc(term), [r1], [r2], p];
    }
  } else {
    const b1 = xaAirOptLFmmArm(r1, blocks, blkidx);
    const b2 = ((b1 === null) ? null : xaAirOptLFmmArm(r2, blocks, blkidx));
    const t1 = ((b2 === null) ? null : xaAirBlkTerm(b1));
    const t2 = ((b2 === null) ? null : xaAirBlkTerm(b2));
    const op = ((b2 === null) ? "" : al_str(xaAirTermOp(t1)));
    if (((!(b2 === null)) &&
      al_equal(op, al_str(xaAirTermOp(t2))) &&
      (al_equal(op, "ret") ||
        al_equal(op, "jump") ||
        al_equal(op, "tailcall") ||
        al_equal(op, "tailcall.u")) &&
      al_equal(xaAirTermAttrs(t1), xaAirTermAttrs(t2)))) {
      const p = xaAirOptLFmmPath(xaAirTermArgs(t1), xaAirTermArgs(t2));
      if ((p === null)) {
        return null;
      } else {
        return [op, xaAirTermAttrs(t1), xaAirTermSrc(t1), xaAirTermArgs(t1), xaAirTermArgs(t2), p];
      }
    } else {
      return null;
    }
  }
}

/**
 * Name of the block parameter receiving the selected value at path `p` of operand list `xs` (the parameter of the
 * `blk-ref` target at the inner position), or nil when the value leaves through a `ret` / `tailcall` operand.
 */
export function xaAirOptLFmmDest(xs: unknown, p: unknown, blocks: unknown, blkidx: unknown): unknown {
  if ((nth(2n, p) < 0n)) {
    return null;
  } else {
    const bi = (blkidx.get(xaAirVOpArg1(nth(nth(1n, p), xs))) ?? null);
    if ((bi === null)) {
      return null;
    } else {
      return xaAirVParamName(nth(nth(2n, p), xaAirBlkParams(al_vec_ref(blocks, bi))));
    }
  }
}

/** Pushes onto `acc` the names of the parameters of `tparams` that edge arguments `as` pass `(var n)` to. */
export function xaAirOptLFmmFlowArgs(as: unknown, tparams: unknown, n: unknown, acc: unknown): unknown {
  if (((!pairp(as)) || (!pairp(tparams)))) {
    return acc;
  } else {
    return xaAirOptLFmmFlowArgs(tail(as), tail(tparams), n, (
      (al_eq(xaAirVOpTag(head(as)), sym("var")) && al_equal(xaAirVOpArg1(head(as)), n))
        ? cons(xaAirVParamName(head(tparams)), acc)
        : acc
    ));
  }
}

/** Pushes onto `acc` the parameters that the `blk-ref` operands among `ops` pass `(var n)` to. */
export function xaAirOptLFmmFlowRefs(ops: unknown, n: unknown, blocks: unknown, blkidx: unknown, acc: unknown): unknown {
  if ((!pairp(ops))) {
    return acc;
  } else {
    const o = head(ops);
    const bi = (al_eq(xaAirVOpTag(o), sym("blk-ref")) ? (blkidx.get(xaAirVOpArg1(o)) ?? null) : null);
    return xaAirOptLFmmFlowRefs(tail(ops), n, blocks, blkidx, (
      (bi === null)
        ? acc
        : xaAirOptLFmmFlowArgs(xaAirVOpArg2(o), xaAirBlkParams(al_vec_ref(blocks, bi)), n, acc)
    ));
  }
}

/** Pushes onto `acc` every block parameter some terminator of blocks b..nb-1 passes `(var n)` to. */
export function xaAirOptLFmmFlows(blocks: unknown, b: bigint, nb: bigint, n: unknown, blkidx: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blocks, b));
    return xaAirOptLFmmFlows(blocks, al_wrap((b + 1n)), nb, n, blkidx, ((tm === null) ? acc : xaAirOptLFmmFlowRefs(xaAirTermArgs(tm), n, blocks, blkidx, acc)));
  }
}

/**
 * True when a name of worklist `wl` reaches, through block-parameter edges, operand name `xn` or `yn`: the select is
 * a loop-carried reduction. A walk past `fuel` names counts as one (keeping the branch is always correct).
 */
export function xaAirOptLFmmCarriedP(wl: unknown, seen: unknown, blocks: unknown, blkidx: unknown, xn: unknown, yn: unknown, fuel: bigint): unknown {
  if ((wl === null)) {
    return null;
  } else if (seen.has(head(wl))) {
    return xaAirOptLFmmCarriedP(tail(wl), seen, blocks, blkidx, xn, yn, fuel);
  } else if ((al_equal(head(wl), xn) || al_equal(head(wl), yn) || (fuel <= 0n))) {
    return true;
  } else {
    return xaAirOptLFmmCarriedP(xaAirOptLFmmFlows(blocks, 0n, al_len(blocks), head(wl), blkidx, tail(wl)), mapPut(seen, head(wl), true), blocks, blkidx, xn, yn, al_wrap((fuel - 1n)));
  }
}

/**
 * Set of the names worklist `wl` reaches through block-parameter edges (at most `fuel` names): where the selected
 * value travels once its `br` becomes a select.
 */
export function xaAirOptLFmmReach(wl: unknown, seen: unknown, blocks: unknown, blkidx: unknown, fuel: bigint): unknown {
  if (((wl === null) || (fuel <= 0n))) {
    return seen;
  } else if (seen.has(head(wl))) {
    return xaAirOptLFmmReach(tail(wl), seen, blocks, blkidx, fuel);
  } else {
    return xaAirOptLFmmReach(xaAirOptLFmmFlows(blocks, 0n, al_len(blocks), head(wl), blkidx, tail(wl)), mapPut(seen, head(wl), true), blocks, blkidx, al_wrap((fuel - 1n)));
  }
}

/**
 * The instruction defining SSA name `n` according to `valtbl` (checked against `blocks`), or nil for a block
 * parameter, an unknown name or a stale entry.
 */
export function xaAirOptLFmmDefInst(n: unknown, blocks: unknown, valtbl: unknown): unknown {
  const ve = (valtbl.get(n) ?? null);
  const bi = (pairp(ve) ? nth(3n, ve) : null);
  const ii = (pairp(ve) ? nth(4n, ve) : null);
  const insts = (
    (numberp(bi) && numberp(ii) && (bi >= 0n) && (bi < al_len(blocks)) && (ii >= 0n))
      ? xaAirBlkInsts(al_vec_ref(blocks, bi))
      : null
  );
  const ins = (((!(insts === null)) && (ii < al_len(insts))) ? al_vec_ref(insts, ii) : null);
  const ds = ((ins === null) ? null : xaAirInstDsts(ins));
  if ((pairp(ds) && al_equal(al_str(head(head(ds))), al_str(n)))) {
    return ins;
  } else {
    return null;
  }
}

/** Base name `n` with `h.refine` / `l.copy` renamings peeled (at most `k` steps), so one vector has one name. */
export function xaAirOptLFmmBase(n: unknown, blocks: unknown, valtbl: unknown, k: bigint): unknown {
  const ins = ((k > 0n) ? xaAirOptLFmmDefInst(n, blocks, valtbl) : null);
  const op = ((ins === null) ? "" : al_str(xaAirInstOp(ins)));
  const a = ((ins === null) ? null : xaAirInstArgs(ins));
  if (((al_equal(op, "h.refine") || al_equal(op, "l.copy")) &&
    pairp(a) &&
    al_eq(xaAirVOpTag(head(a)), sym("var")))) {
    return xaAirOptLFmmBase(xaAirVOpArg1(head(a)), blocks, valtbl, al_wrap((k - 1n)));
  } else {
    return n;
  }
}

/**
 * Integer of immediate operand `op` when its magnitude is below 2^28, or nil: with every affine coefficient and
 * constant also kept below 2^28 (xa-air-opt-l-fmm-lin-ok), no product of two of them reaches the 61-bit fixnum range.
 */
export function xaAirOptLFmmImm(op: unknown): unknown {
  const v = ((pairp(op) && al_eq(xaAirVOpTag(op), sym("imm-i"))) ? xaAirVOpArg1(op) : null);
  if ((numberp(v) && (v < 268435456n) && (v > -268435456n))) {
    return v;
  } else {
    return null;
  }
}

/**
 * Affine form `(root k c)` of integer operand `op`: its word is `k * U(root) + c`, U(root) the integer of a fixnum val
 * root (word `8 * U`) or the word of an i64 root, through `l.val.bits`, `l.fix.word`, `h.refine`, `l.add` / `l.sub`,
 * constant `l.mul` / `l.shl`, exact `l.sar`, and join parameters (xa-air-opt-l-fmm-lin-param). `(nil 0 c)` is a
 * constant, nil unknown (past `fuel` levels or terms beyond 2^28). One query memoizes every name it reaches
 * (xa-air-opt-l-fmm-lin-m), so a shared operand DAG costs time linear in its size.
 */
export function xaAirOptLFmmLin(op: unknown, blocks: unknown, blkidx: unknown, valtbl: unknown, fuel: bigint): unknown {
  return head(xaAirOptLFmmLinM(op, blocks, blkidx, valtbl, fuel, new Map()));
}

/**
 * xa-air-opt-l-fmm-lin as `(form . memo)`, where `memo` maps each SSA name already analyzed to its form ('none for
 * unknown).
 */
export function xaAirOptLFmmLinM(op: unknown, blocks: unknown, blkidx: unknown, valtbl: unknown, fuel: bigint, memo: unknown): unknown {
  const c = xaAirOptLFmmImm(op);
  if ((!(c === null))) {
    return cons([null, 0n, c], memo);
  } else if (((fuel <= 0n) || (!pairp(op)) || (!(al_eq(xaAirVOpTag(op), sym("var")))))) {
    return cons(null, memo);
  } else {
    return xaAirOptLFmmLinMemo(xaAirVOpArg1(op), blocks, blkidx, valtbl, fuel, memo);
  }
}

/**
 * `(form . memo)` of SSA name `n`: its memo entry, or xa-air-opt-l-fmm-lin-name's result recorded under `n`. The name
 * is marked 'none while it is being analyzed, so a cycle through join parameters reads it as unknown.
 */
export function xaAirOptLFmmLinMemo(n: unknown, blocks: unknown, blkidx: unknown, valtbl: unknown, fuel: bigint, memo: unknown): unknown {
  const hit = (memo.get(n) ?? null);
  if ((!(hit === null))) {
    return cons((al_eq(hit, sym("none")) ? null : hit), memo);
  } else {
    const r = xaAirOptLFmmLinName(n, blocks, blkidx, valtbl, al_wrap((fuel - 1n)), mapPut(memo, n, sym("none")));
    return cons(head(r), mapPut(tail(r), n, ((head(r) === null) ? sym("none") : head(r))));
  }
}

/** `(form . memo)` of SSA name `n` from its defining instruction, or as a block parameter (xa-air-opt-l-fmm-lin-param). */
export function xaAirOptLFmmLinName(n: unknown, blocks: unknown, blkidx: unknown, valtbl: unknown, fuel: bigint, memo: unknown): unknown {
  const ins = xaAirOptLFmmDefInst(n, blocks, valtbl);
  const o = ((ins === null) ? "" : al_str(xaAirInstOp(ins)));
  const a = ((ins === null) ? null : xaAirInstArgs(ins));
  if ((ins === null)) {
    return xaAirOptLFmmLinParam(n, blocks, blkidx, valtbl, fuel, memo);
  } else if ((al_equal(o, "l.val.bits") ||
    al_equal(o, "l.fix.word") ||
    al_equal(o, "h.refine") ||
    al_equal(o, "l.copy"))) {
    return xaAirOptLFmmLinM(head(a), blocks, blkidx, valtbl, fuel, memo);
  } else if (al_equal(o, "h.const")) {
    const k = xaAirOptLFmmImm(head(a));
    return cons(((k === null) ? null : xaAirOptLFmmLinOk([null, 0n, al_wrap((8n * k))])), memo);
  } else if ((al_equal(o, "l.add") ||
    al_equal(o, "l.sub") ||
    al_equal(o, "l.mul") ||
    al_equal(o, "l.shl") ||
    al_equal(o, "l.sar"))) {
    return xaAirOptLFmmLinBin(o, a, blocks, blkidx, valtbl, fuel, memo);
  } else {
    return cons(null, memo);
  }
}

/** `(form . memo)` of binary AIR-L integer op `o` on operand list `a` (xa-air-opt-l-fmm-lin-arith of both forms). */
export function xaAirOptLFmmLinBin(o: unknown, a: unknown, blocks: unknown, blkidx: unknown, valtbl: unknown, fuel: bigint, memo: unknown): unknown {
  const p = xaAirOptLFmmLinM(head(a), blocks, blkidx, valtbl, fuel, memo);
  const q = xaAirOptLFmmLinM(nth(1n, a), blocks, blkidx, valtbl, fuel, tail(p));
  return cons(xaAirOptLFmmLinOk(xaAirOptLFmmLinArith(o, head(p), head(q))), tail(q));
}

/**
 * Affine form `l` when its coefficient and constant stay below 2^28 (so a product of two terms stays below 2^56),
 * else nil.
 */
export function xaAirOptLFmmLinOk(l: unknown): unknown {
  if ((pairp(l) &&
    (nth(1n, l) < 268435456n) &&
    (nth(1n, l) > -268435456n) &&
    (nth(2n, l) < 268435456n) &&
    (nth(2n, l) > -268435456n))) {
    return l;
  } else {
    return null;
  }
}

/**
 * Affine form of AIR-L integer op `o` (l.add, l.sub, l.mul, l.shl, l.sar) of affine operands `p` and `q`, or nil:
 * products and shifts need a constant factor (shifts by at most 28), and a right shift only applies when it divides
 * both terms exactly.
 */
export function xaAirOptLFmmLinArith(o: unknown, p: unknown, q: unknown): unknown {
  if (((p === null) || (q === null))) {
    return null;
  } else if (al_equal(o, "l.add")) {
    return xaAirOptLFmmLinSum(p, q, 1n);
  } else if (al_equal(o, "l.sub")) {
    return xaAirOptLFmmLinSum(p, q, -1n);
  } else if ((al_equal(o, "l.mul") && (head(q) === null))) {
    return [head(p), al_wrap((nth(1n, p) * nth(2n, q))), al_wrap((nth(2n, p) * nth(2n, q)))];
  } else if ((al_equal(o, "l.mul") && (head(p) === null))) {
    return [head(q), al_wrap((nth(1n, q) * nth(2n, p))), al_wrap((nth(2n, q) * nth(2n, p)))];
  } else if (((!(head(q) === null)) || (nth(2n, q) < 0n) || (nth(2n, q) > 28n))) {
    return null;
  } else if (al_equal(o, "l.shl")) {
    return [
      head(p),
      al_wrap((nth(1n, p) * al_wrap((1n << (nth(2n, q) & 63n))))),
      al_wrap((nth(2n, p) * al_wrap((1n << (nth(2n, q) & 63n)))))
    ];
  } else if ((al_equal(o, "l.sar") &&
    (al_mod(nth(1n, p), al_wrap((1n << (nth(2n, q) & 63n)))) === 0n) &&
    (al_mod(nth(2n, p), al_wrap((1n << (nth(2n, q) & 63n)))) === 0n))) {
    return [
      head(p),
      al_wrap(al_div(nth(1n, p), al_wrap((1n << (nth(2n, q) & 63n))))),
      al_wrap(al_div(nth(2n, p), al_wrap((1n << (nth(2n, q) & 63n)))))
    ];
  } else {
    return null;
  }
}

/** Affine `p + s * q` (s = 1 or -1) when the operands share their root or one is a constant, else nil. */
export function xaAirOptLFmmLinSum(p: unknown, q: unknown, s: bigint): unknown {
  if ((head(q) === null)) {
    return [head(p), nth(1n, p), al_wrap((nth(2n, p) + al_wrap((s * nth(2n, q)))))];
  } else if ((head(p) === null)) {
    return [head(q), al_wrap((s * nth(1n, q))), al_wrap((nth(2n, p) + al_wrap((s * nth(2n, q)))))];
  } else if (al_equal(head(p), head(q))) {
    const k = al_wrap((nth(1n, p) + al_wrap((s * nth(1n, q)))));
    return [((k === 0n) ? null : head(p)), k, al_wrap((nth(2n, p) + al_wrap((s * nth(2n, q)))))];
  } else {
    return null;
  }
}

/**
 * `(form . memo)` of block parameter `n`: itself as a root (`k` 8 for a val, 1 for an i64) in a loop header, an entry
 * block or when its incoming values disagree, else the common form of the values its non-cold predecessors pass.
 */
export function xaAirOptLFmmLinParam(n: unknown, blocks: unknown, blkidx: unknown, valtbl: unknown, fuel: bigint, memo: unknown): unknown {
  const ve = (valtbl.get(n) ?? null);
  const bi = (pairp(ve) ? nth(3n, ve) : null);
  const root = [n, ((pairp(ve) && al_truthy(xaAirVTypeIsP(nth(1n, ve), "val"))) ? 8n : 1n), 0n];
  const tb = ((numberp(bi) && (bi >= 0n) && (bi < al_len(blocks))) ? al_vec_ref(blocks, bi) : null);
  if (((tb === null) || al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(tb), "loop-header")))) {
    return cons(root, memo);
  } else {
    const u = xaAirOptLFmmLinIn(blocks, 0n, al_len(blocks), tb, n, blkidx, valtbl, fuel, cons(sym("none"), memo));
    return cons(((al_eq(head(u), sym("none")) || al_eq(head(u), sym("mixed"))) ? root : head(u)), tail(u));
  }
}

/**
 * Unifies the affine forms of the values the terminators of the non-cold blocks b..nb-1 pass to parameter `n` of
 * block `tb`, from state `st` = `(acc . memo)`: `acc` is `'none` before any value, then their common form, or `'mixed`
 * once one differs.
 */
export function xaAirOptLFmmLinIn(blocks: unknown, b: bigint, nb: bigint, tb: unknown, n: unknown, blkidx: unknown, valtbl: unknown, fuel: bigint, st: unknown): unknown {
  if (((b >= nb) || al_eq(head(st), sym("mixed")))) {
    return st;
  } else {
    const blk = al_vec_ref(blocks, b);
    const tm = xaAirBlkTerm(blk);
    const ops = (
      ((tm === null) || al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold")))
        ? null
        : xaAirOptLFmmEdgeArgs(xaAirTermArgs(tm), xaAirBlkName(tb), xaAirOptLFmmParamPos(xaAirBlkParams(tb), n, 0n), null)
    );
    return xaAirOptLFmmLinIn(blocks, al_wrap((b + 1n)), nb, tb, n, blkidx, valtbl, fuel, xaAirOptLFmmLinJoin(ops, blocks, blkidx, valtbl, fuel, st));
  }
}

/** Folds the affine forms of operands `ops` into unification state `st` (see xa-air-opt-l-fmm-lin-in). */
export function xaAirOptLFmmLinJoin(ops: unknown, blocks: unknown, blkidx: unknown, valtbl: unknown, fuel: bigint, st: unknown): unknown {
  if (((!pairp(ops)) || al_eq(head(st), sym("mixed")))) {
    return st;
  } else {
    const r = xaAirOptLFmmLinM(head(ops), blocks, blkidx, valtbl, fuel, tail(st));
    const l = head(r);
    const acc = head(st);
    return xaAirOptLFmmLinJoin(tail(ops), blocks, blkidx, valtbl, fuel, cons(
      ((l === null) ? sym("mixed") : (al_eq(acc, sym("none")) ? l : (al_equal(acc, l) ? acc : sym("mixed")))),
      tail(r)
    ));
  }
}

/** Index of the parameter named `n` in block parameter list `ps` (from `i`), or -1. */
export function xaAirOptLFmmParamPos(ps: unknown, n: unknown, i: bigint): bigint {
  if ((!pairp(ps))) {
    return -1n;
  } else if (al_equal(xaAirVParamName(head(ps)), n)) {
    return i;
  } else {
    return xaAirOptLFmmParamPos(tail(ps), n, al_wrap((i + 1n)));
  }
}

/** Pushes onto `acc` the operand at position `k` of every `blk-ref` to block `name` among terminator operands `ops`. */
export function xaAirOptLFmmEdgeArgs(ops: unknown, name: unknown, k: bigint, acc: unknown): unknown {
  if (((!pairp(ops)) || (k < 0n))) {
    return acc;
  } else if ((al_eq(xaAirVOpTag(head(ops)), sym("blk-ref")) &&
    al_equal(xaAirVOpArg1(head(ops)), name) &&
    (k < xaListLen(xaAirVOpArg2(head(ops)))))) {
    return xaAirOptLFmmEdgeArgs(tail(ops), name, k, cons(nth(k, xaAirVOpArg2(head(ops))), acc));
  } else {
    return xaAirOptLFmmEdgeArgs(tail(ops), name, k, acc);
  }
}

/**
 * Per-iteration step of induction root `r` in U(r) units: the common `c / k0` of the incoming values of `r` affine in
 * `r` itself (`(r k0 c)`, a latch's update), or nil when there is none, they differ or the step is 0.
 */
export function xaAirOptLFmmIvStep(r: unknown, k0: bigint, blocks: unknown, blkidx: unknown, valtbl: unknown): unknown {
  const ve = (valtbl.get(r) ?? null);
  const bi = (pairp(ve) ? nth(3n, ve) : null);
  const tb = ((numberp(bi) && (bi >= 0n) && (bi < al_len(blocks))) ? al_vec_ref(blocks, bi) : null);
  const pos = ((tb === null) ? -1n : xaAirOptLFmmParamPos(xaAirBlkParams(tb), r, 0n));
  const ins = ((pos < 0n) ? null : xaAirOptLFmmAllIn(blocks, 0n, al_len(blocks), xaAirBlkName(tb), pos, null));
  const st = xaAirOptLFmmSteps(ins, r, k0, blocks, blkidx, valtbl, sym("none"));
  if ((al_eq(st, sym("none")) || al_eq(st, sym("mixed")) || (st === 0n))) {
    return null;
  } else {
    return st;
  }
}

/** Every operand the terminators of blocks b..nb-1 pass at position `k` to block `name`. */
export function xaAirOptLFmmAllIn(blocks: unknown, b: bigint, nb: bigint, name: unknown, k: bigint, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blocks, b));
    return xaAirOptLFmmAllIn(blocks, al_wrap((b + 1n)), nb, name, k, ((tm === null) ? acc : xaAirOptLFmmEdgeArgs(xaAirTermArgs(tm), name, k, acc)));
  }
}

/** Folds the steps of the incoming values `ops` of root `r` (xa-air-opt-l-fmm-iv-step) into `acc`. */
export function xaAirOptLFmmSteps(ops: unknown, r: unknown, k0: bigint, blocks: unknown, blkidx: unknown, valtbl: unknown, acc: unknown): unknown {
  if (((!pairp(ops)) || al_eq(acc, sym("mixed")))) {
    return acc;
  } else {
    const l = xaAirOptLFmmLin(head(ops), blocks, blkidx, valtbl, 24n);
    return xaAirOptLFmmSteps(tail(ops), r, k0, blocks, blkidx, valtbl, (((l === null) || (!(al_equal(head(l), r)))) ? acc : (((!(nth(1n, l) === k0)) || (!(al_mod(nth(2n, l), k0) === 0n))) ? sym("mixed") : ((al_eq(acc, sym("none")) || (acc === al_wrap(al_div(nth(2n, l), k0)))) ? al_wrap(al_div(nth(2n, l), k0)) : sym("mixed")))));
  }
}

/**
 * Affine byte offset `(root k c)` of memory instruction `ins` (`disp` for l.load / l.store, `idx * scale + disp` for
 * l.loadx / l.storex), or nil.
 */
export function xaAirOptLFmmAddr(ins: unknown, blocks: unknown, blkidx: unknown, valtbl: unknown): unknown {
  const o = al_str(xaAirInstOp(ins));
  const a = xaAirInstArgs(ins);
  if (((al_equal(o, "l.load") || al_equal(o, "l.store")) && (!(xaAirOptLFmmImm(nth(2n, a)) === null)))) {
    return [null, 0n, xaAirOptLFmmImm(nth(2n, a))];
  } else if ((al_equal(o, "l.loadx") || al_equal(o, "l.storex"))) {
    const l = xaAirOptLFmmLin(nth(2n, a), blocks, blkidx, valtbl, 24n);
    const s = xaAirOptLFmmImm(nth(3n, a));
    const d = xaAirOptLFmmImm(nth(4n, a));
    if (((l === null) || (s === null) || (d === null))) {
      return null;
    } else {
      return xaAirOptLFmmLinOk([head(l), al_wrap((nth(1n, l) * s)), al_wrap((al_wrap((nth(2n, l) * s)) + d))]);
    }
  } else {
    return null;
  }
}

/**
 * Pushes onto `acc` `(base addr)` (canonical base, xa-air-opt-l-fmm-addr) for every `l.store` / `l.storex` of `insts`
 * from index `i` whose stored value (its last operand) is a name of set `vals`.
 */
export function xaAirOptLFmmBlkStores(insts: readonly unknown[], i: bigint, blocks: unknown, blkidx: unknown, vals: unknown, valtbl: unknown, acc: unknown): unknown {
  if ((i >= al_len(insts))) {
    return acc;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const a = xaAirInstArgs(ins);
    const v = (
      ((al_equal(op, "l.store") || al_equal(op, "l.storex")) && pairp(a) && pairp(tail(a)))
        ? head(reverse(a))
        : null
    );
    return xaAirOptLFmmBlkStores(insts, al_wrap((i + 1n)), blocks, blkidx, vals, valtbl, (
      ((!(v === null)) &&
        al_eq(xaAirVOpTag(v), sym("var")) &&
        vals.has(xaAirVOpArg1(v)) &&
        al_eq(xaAirVOpTag(nth(1n, a)), sym("var")))
        ? cons(
          [
            xaAirOptLFmmBase(xaAirVOpArg1(nth(1n, a)), blocks, valtbl, 8n),
            xaAirOptLFmmAddr(ins, blocks, blkidx, valtbl)
          ],
          acc
        )
        : acc
    ));
  }
}

/** xa-air-opt-l-fmm-blk-stores over blocks b..nb-1. */
export function xaAirOptLFmmMemScan(blocks: unknown, b: bigint, nb: bigint, blkidx: unknown, vals: unknown, valtbl: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    return xaAirOptLFmmMemScan(blocks, al_wrap((b + 1n)), nb, blkidx, vals, valtbl, xaAirOptLFmmBlkStores(xaAirBlkInsts(al_vec_ref(blocks, b)), 0n, blocks, blkidx, vals, valtbl, acc));
  }
}

/**
 * `(base addr)` of every `l.load` / `l.loadx` that names of worklist `wl` are, or are computed from through
 * instruction operands (at most `fuel` names, block parameters ending a path), pushed onto `acc`.
 */
export function xaAirOptLFmmLoads(wl: unknown, seen: unknown, blocks: unknown, blkidx: unknown, valtbl: unknown, fuel: bigint, acc: unknown): unknown {
  if (((wl === null) || (fuel <= 0n))) {
    return acc;
  } else if (((head(wl) === null) || seen.has(head(wl)))) {
    return xaAirOptLFmmLoads(tail(wl), seen, blocks, blkidx, valtbl, fuel, acc);
  } else {
    const ins = xaAirOptLFmmDefInst(head(wl), blocks, valtbl);
    const op = ((ins === null) ? "" : al_str(xaAirInstOp(ins)));
    const a = ((ins === null) ? null : xaAirInstArgs(ins));
    const ld = (
      (al_equal(op, "l.load") || al_equal(op, "l.loadx")) &&
      (pairp(tail(a)) && al_eq(xaAirVOpTag(nth(1n, a)), sym("var")))
    );
    return xaAirOptLFmmLoads(xaAirOptLFmmVarNames(a, tail(wl)), mapPut(seen, head(wl), true), blocks, blkidx, valtbl, al_wrap((fuel - 1n)), (
      al_truthy(ld)
        ? cons(
          [
            xaAirOptLFmmBase(xaAirVOpArg1(nth(1n, a)), blocks, valtbl, 8n),
            xaAirOptLFmmAddr(ins, blocks, blkidx, valtbl)
          ],
          acc
        )
        : acc
    ));
  }
}

/** Pushes onto `acc` the names of the `(var n)` operands of operand list `ops`. */
export function xaAirOptLFmmVarNames(ops: unknown, acc: unknown): unknown {
  if ((!pairp(ops))) {
    return acc;
  } else if (al_eq(xaAirVOpTag(head(ops)), sym("var"))) {
    return xaAirOptLFmmVarNames(tail(ops), cons(xaAirVOpArg1(head(ops)), acc));
  } else {
    return xaAirOptLFmmVarNames(tail(ops), acc);
  }
}

/**
 * True when load `ld` reads, a whole positive number of iterations later, the element store `st` writes (both
 * `(base addr)`): one base and root, one nonzero coefficient `k`, and `(c_st - c_ld) / (k * step)` an integer >= 1.
 */
export function xaAirOptLFmmLagP(st: unknown, ld: unknown, blocks: unknown, blkidx: unknown, valtbl: unknown): unknown {
  const sa = nth(1n, st);
  const la = nth(1n, ld);
  const r = (pairp(sa) ? head(sa) : null);
  const k = (pairp(sa) ? nth(1n, sa) : 0n);
  const ve = ((r === null) ? null : (valtbl.get(r) ?? null));
  const dlt = (
    ((!(r === null)) &&
      al_equal(head(st), head(ld)) &&
      pairp(la) &&
      al_equal(head(la), r) &&
      (nth(1n, la) === k) &&
      (!(k === 0n)))
      ? xaAirOptLFmmIvStep(r, ((pairp(ve) && al_truthy(xaAirVTypeIsP(nth(1n, ve), "val"))) ? 8n : 1n), blocks, blkidx, valtbl)
      : null
  );
  const u = ((dlt === null) ? 0n : al_wrap((k * dlt)));
  const d = ((dlt === null) ? 0n : al_wrap((nth(2n, sa) - nth(2n, la))));
  return (
    al_bool((!(u === 0n))) &&
    (al_bool((al_mod(d, u) === 0n)) && al_bool((al_wrap(al_div(d, u)) >= 1n)))
  );
}

/** True when some store of `sts` and load of `lds` satisfy xa-air-opt-l-fmm-lag-p. */
export function xaAirOptLFmmAnyLagP(sts: unknown, lds: unknown, allLds: unknown, blocks: unknown, blkidx: unknown, valtbl: unknown): unknown {
  if ((!pairp(sts))) {
    return null;
  } else if ((!pairp(lds))) {
    return xaAirOptLFmmAnyLagP(tail(sts), allLds, allLds, blocks, blkidx, valtbl);
  } else if (al_truthy(xaAirOptLFmmLagP(head(sts), head(lds), blocks, blkidx, valtbl))) {
    return true;
  } else {
    return xaAirOptLFmmAnyLagP(sts, tail(lds), allLds, blocks, blkidx, valtbl);
  }
}

/**
 * True when the select is carried through memory: a value it reaches (xa-air-opt-l-fmm-reach from `dst`) is stored to
 * an element that a load feeding operand `x` or `y` reads on a later iteration of the store's induction variable
 * (xa-air-opt-l-fmm-lag-p: a projected Gauss-Seidel sweep reads v[i-1] after writing v[i] = max(...) on the iteration
 * before). A select would put its latency on that recurrence every iteration, while a predicted branch whose taken arm
 * is a fresh load breaks the chain; an in-place v[i] = min(v[i], d) or a store to other elements keeps its select.
 */
export function xaAirOptLFmmMemCarriedP(blocks: unknown, blkidx: unknown, valtbl: unknown, dst: unknown, x: unknown, y: unknown): unknown {
  const vals = xaAirOptLFmmReach([dst], new Map(), blocks, blkidx, 64n);
  const sts = xaAirOptLFmmMemScan(blocks, 0n, al_len(blocks), blkidx, vals, valtbl, null);
  const lds = (
    pairp(sts)
      ? xaAirOptLFmmLoads(xaAirOptLFmmVarNames([x, y], null), new Map(), blocks, blkidx, valtbl, 96n, null)
      : null
  );
  return xaAirOptLFmmAnyLagP(sts, lds, lds, blocks, blkidx, valtbl);
}

/** `(sel shape fcmp-inst)` when block `blk` ends in a fusable min/max `br` (see the section comment), else nil. */
export function xaAirOptLFmmMatch(blk: unknown, blocks: unknown, blkidx: unknown, valtbl: unknown): unknown {
  const term = xaAirBlkTerm(blk);
  const targs = (((!(term === null)) && al_equal(al_str(xaAirTermOp(term)), "br")) ? xaAirTermArgs(term) : null);
  const shp = (
    (pairp(targs) &&
      (xaListLen(targs) === 3n) &&
      al_eq(xaAirVOpTag(nth(0n, targs)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, targs)), sym("blk-ref")) &&
      al_eq(xaAirVOpTag(nth(2n, targs)), sym("blk-ref")))
      ? xaAirOptLFmmShape(nth(1n, targs), nth(2n, targs), term, blocks, blkidx)
      : null
  );
  const insts = xaAirBlkInsts(blk);
  const ci = (
    (shp === null)
      ? null
      : xaAirOptLFmmDef(insts, al_wrap((al_len(insts) - 1n)), xaAirVOpArg1(nth(0n, targs)))
  );
  const cargs = ((ci === null) ? null : xaAirInstArgs(ci));
  const pred = (((ci === null) || (!(xaListLen(cargs) === 3n))) ? null : xaAirOptLFmmPred(cargs));
  const tv = ((pred === null) ? null : xaAirOptLFmmAt(nth(3n, shp), nth(5n, shp)));
  const fv = ((pred === null) ? null : xaAirOptLFmmAt(nth(4n, shp), nth(5n, shp)));
  if (((!(pred === null)) &&
    al_eq(xaAirVOpTag(tv), sym("var")) &&
    al_eq(xaAirVOpTag(fv), sym("var")) &&
    al_truthy(xaAirVTypeIsP(xaAirVOpType(tv, valtbl), "f64")) &&
    al_truthy(xaAirVTypeIsP(xaAirVOpType(fv, valtbl), "f64")))) {
    const sel = xaAirOptLFmmSel(pred, nth(1n, cargs), nth(2n, cargs), tv, fv);
    const dst = ((sel === null) ? null : xaAirOptLFmmDest(nth(3n, shp), nth(5n, shp), blocks, blkidx));
    if ((sel === null)) {
      return null;
    } else if (((!(dst === null)) &&
      al_truthy(xaAirOptLFmmCarriedP([dst], new Map(), blocks, blkidx, xaAirVOpArg1(nth(1n, cargs)), xaAirVOpArg1(nth(2n, cargs)), 64n)))) {
      return null;
    } else if (((!(dst === null)) &&
      al_truthy(xaAirOptLFmmMemCarriedP(blocks, blkidx, valtbl, dst, nth(1n, cargs), nth(2n, cargs))))) {
      return null;
    } else {
      return [sel, shp, ci];
    }
  } else {
    return null;
  }
}

/**
 * Block `blk` rewritten for match `m` (xa-air-opt-l-fmm-match): the select appended as `(= (nm f64) (op p q))` and
 * the `br` replaced by the arms' common terminator taking `nm` at the differing operand.
 */
export function xaAirOptLFmmRewrite(blk: unknown, m: unknown, nm: unknown): unknown {
  const sel = nth(0n, m);
  const shp = nth(1n, m);
  const insts = xaAirBlkInsts(blk);
  const si = xaAirMkInst(
    [[nm, "f64"]],
    nth(0n, sel),
    [nth(1n, sel), nth(2n, sel)],
    null,
    xaAirInstSrc(nth(2n, m)),
    null
  );
  return xaAirMkBlk(
    xaAirBlkId(blk),
    xaAirBlkName(blk),
    xaAirBlkParams(blk),
    xaAirOptLicmVecAppend(insts, 0n, al_len(insts), [si], null),
    xaAirMkTerm(
      nth(0n, shp),
      xaAirOptLFmmSet(nth(3n, shp), nth(5n, shp), [sym("var"), nm]),
      nth(2n, shp),
      nth(1n, shp)
    ),
    xaAirBlkAttrs(blk)
  );
}

/** First `(name . n)` with name `fmm_<n>` (n counting up) unused by the value table and the block index. */
export function xaAirOptLFmmFresh(n: bigint, valtbl: unknown, blkidx: unknown): unknown {
  const nm = ("fmm_" + al_str(n));
  if (((!((valtbl.get(nm) ?? null) === null)) || (!((blkidx.get(nm) ?? null) === null)))) {
    return xaAirOptLFmmFresh(al_wrap((n + 1n)), valtbl, blkidx);
  } else {
    return cons(nm, n);
  }
}

/** Rewrites every fusable block from index `b` on: `(blocks-in-order . changed)`. */
export function xaAirOptLFmmScan(blocks: unknown, b: bigint, nb: bigint, valtbl: unknown, blkidx: unknown, n: bigint, acc: unknown, changed: unknown): unknown {
  if ((b >= nb)) {
    return cons(reverse(acc), changed);
  } else {
    const blk = al_vec_ref(blocks, b);
    const m = xaAirOptLFmmMatch(blk, blocks, blkidx, valtbl);
    if ((m === null)) {
      return xaAirOptLFmmScan(blocks, al_wrap((b + 1n)), nb, valtbl, blkidx, n, cons(blk, acc), changed);
    } else {
      const nr = xaAirOptLFmmFresh(n, valtbl, blkidx);
      return xaAirOptLFmmScan(blocks, al_wrap((b + 1n)), nb, valtbl, blkidx, al_wrap((tail(nr) + 1n)), cons(xaAirOptLFmmRewrite(blk, m, head(nr)), acc), true);
    }
  }
}

/**
 * Fuses every branchy f64 min/max `br` of `fn` into l.fmin / l.fmax. It runs on the cleaned CFG (after
 * xa-air-opt-l-fn-core: threaded joins, no dead arm code); a rewrite only drops edges (a duplicate one, or the edges to
 * two arms the block replicates), so block ids stay valid. Arms left without a predecessor are pruned, and DCE drops
 * each `l.fcmp` the `br` was its only use of.
 */
export function xaAirOptLFminmaxFn(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  if ((al_len(blocks) <= 1n)) {
    return fn;
  } else {
    const r = xaAirOptLFmmScan(blocks, 0n, al_len(blocks), xaAirFnValtbl(fn), xaAirFnBlkidx(fn), 0n, null, null);
    if ((tail(r) === null)) {
      return fn;
    } else {
      return xaAirOptDceFn(xaAirOptPruneUnreachable(xaAirOptRebuildFnBi(fn, xaAirListToVec(head(r)), xaAirFnBlkidx(fn))));
    }
  }
}

/** Counts incoming edges into `!map` `pm` for every `blk-ref` operand in `args`, including the target each `sw-arm` wraps. */
/** @unique pm: !map, -> !map */
export function xaAirOptLDpCountOps(args: unknown, blkidx: unknown, pm: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((!pairp(args))) {
    return pm;
  } else {
    const o = head(args);
    const tag = xaAirVOpTag(o);
    const bref = (al_eq(tag, sym("sw-arm")) ? xaAirVOpArg2(o) : o);
    const tname = ((pairp(bref) && al_eq(xaAirVOpTag(bref), sym("blk-ref"))) ? xaAirVOpArg1(bref) : null);
    const tid = ((tname === null) ? null : (blkidx.get(tname) ?? null));
    return xaAirOptLDpCountOps(tail(args), blkidx, (
      (tid === null)
        ? pm
        : (() => {
          const c = (pm.get(tid) ?? null);
          return mapPut(pm, tid, al_wrap((((c === null) ? 0n : c) + 1n)));
        })()
    ));
  }
}

/** Scans instructions i..n-1 of a block to count abnormal edges (`h.case`/`h.catch.enter`) into `!map` `pm`. */
/** @unique pm: !map, -> !map */
export function xaAirOptLDpCountInsts(insts: readonly unknown[], i: bigint, n: bigint, blkidx: unknown, pm: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((i >= n)) {
    return pm;
  } else {
    const ins = al_vec_ref(insts, i);
    const op0 = xaAirInstOp(ins);
    const op = (stringp(op0) ? op0 : al_str(op0));
    return xaAirOptLDpCountInsts(insts, al_wrap((i + 1n)), n, blkidx, (
      ((al_len(op) > 1n) &&
        (al_at(op, 0n) === 104n) &&
        (al_equal(op, "h.case") || al_equal(op, "h.catch.enter")))
        ? xaAirOptLDpCountOps(xaAirInstArgs(ins), blkidx, pm)
        : pm
    ));
  }
}

/** Terminator-only incoming edge counter when caller already knows no handler/`h.case` inst targets exist. */
/** @unique pm: !map, -> !map */
export function xaAirOptLDpPredCountsNoh(blocks: readonly unknown[], b: bigint, nb: bigint, blkidx: unknown, pm: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((b >= nb)) {
    return pm;
  } else {
    const blk = al_vec_ref(blocks, b);
    const tm = xaAirBlkTerm(blk);
    const pm1: ReadonlyMap<unknown, unknown> = ((b === 0n) ? mapPut(pm, 0n, 2n) : pm); // !unique
    return xaAirOptLDpPredCountsNoh(blocks, al_wrap((b + 1n)), nb, blkidx, ((tm === null) ? pm1 : xaAirOptLDpCountOps(xaAirTermArgs(tm), blkidx, pm1)));
  }
}

/** Counts all incoming CFG edges for blocks b..nb-1 into `!map` `pm`; entry (0) and handler blocks are pinned to >= 2. */
/** @unique pm: !map, -> !map */
export function xaAirOptLDpPredCounts(blocks: readonly unknown[], b: bigint, nb: bigint, blkidx: unknown, pm: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((b >= nb)) {
    return pm;
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const pm1: ReadonlyMap<unknown, unknown> = xaAirOptLDpCountInsts(insts, 0n, al_len(insts), blkidx, (
      ((b === 0n) || al_truthy(xaAirOptTagsHasP(xaAirBlkAttrs(blk), "handler")))
        ? mapPut(pm, b, 2n)
        : pm
    )); // !unique
    return xaAirOptLDpPredCounts(blocks, al_wrap((b + 1n)), nb, blkidx, ((tm === null) ? pm1 : xaAirOptLDpCountOps(xaAirTermArgs(tm), blkidx, pm1)));
  }
}

/** True when SSA var `vx` is defined strictly after `vy` in RPO/instruction order (so `vy` dominates `vx`). */
export function xaAirOptLDpAfterP(vx: unknown, vy: unknown, valtbl: unknown, rpoPos: unknown): unknown {
  const ex = xaAirVValEntry(vx, valtbl);
  const ey = xaAirVValEntry(vy, valtbl);
  if (((ex === null) || (ey === null))) {
    return null;
  } else {
    const rx = xaAirOptRnGet(rpoPos, nth(3n, ex));
    const ry = xaAirOptRnGet(rpoPos, nth(3n, ey));
    return (
      al_bool((!(rx === null))) &&
      (
        al_bool((!(ry === null))) &&
        (al_bool((rx > ry)) || (al_bool((rx === ry)) && al_bool((nth(4n, ex) > nth(4n, ey)))))
      )
    );
  }
}

/** True when SSA var `v` has plain `i64` type and no special refinement facts. */
export function xaAirOptLDpPlainI64P(v: unknown, valtbl: unknown): unknown {
  const e = xaAirVValEntry(v, valtbl);
  return (
    (!(e === null))
      ? (al_truthy(xaAirVTypeIsP(nth(1n, e), "i64")) ? al_bool((nth(2n, e) === null)) : null)
      : null
  );
}

/** Chooses `(from-var . rep-opnd)` for an `a == b` branch predicate on plain `i64` operands, else nil. */
export function xaAirOptLDpEqPair(a: unknown, b: unknown, valtbl: unknown, rpoPos: unknown): unknown {
  const ta = xaAirVOpTag(a);
  const tb = xaAirVOpTag(b);
  if ((al_eq(ta, sym("var")) &&
    al_eq(tb, sym("imm-i")) &&
    al_truthy((() => {
      const k = xaAirVOpArg1(b);
      return (numberp(k) ? ((!f64p(k)) ? xaAirLFixnumFits(k) : null) : null);
    })()) &&
    al_truthy(xaAirOptLDpPlainI64P(xaAirVOpArg1(a), valtbl)))) {
    return cons(xaAirVOpArg1(a), b);
  } else if ((al_eq(tb, sym("var")) &&
    al_eq(ta, sym("imm-i")) &&
    al_truthy((() => {
      const k = xaAirVOpArg1(a);
      return (numberp(k) ? ((!f64p(k)) ? xaAirLFixnumFits(k) : null) : null);
    })()) &&
    al_truthy(xaAirOptLDpPlainI64P(xaAirVOpArg1(b), valtbl)))) {
    return cons(xaAirVOpArg1(b), a);
  } else if ((al_eq(ta, sym("var")) &&
    al_eq(tb, sym("var")) &&
    al_truthy((() => {
      const va = xaAirVOpArg1(a);
      const vb = xaAirVOpArg1(b);
      return (
        (!(al_equal(va, vb)))
          ? (al_truthy(xaAirOptLDpPlainI64P(va, valtbl)) ? xaAirOptLDpPlainI64P(vb, valtbl) : null)
          : null
      );
    })()))) {
    const va = xaAirVOpArg1(a);
    const vb = xaAirVOpArg1(b);
    if (al_truthy(xaAirOptLDpAfterP(va, vb, valtbl, rpoPos))) {
      return cons(va, b);
    } else if (al_truthy(xaAirOptLDpAfterP(vb, va, valtbl, rpoPos))) {
      return cons(vb, a);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** True when instruction `(op attrs)` is an AIR-L/SIMD non-call op that cannot trigger GC (plain ALU, load, store, etc.). */
export function xaAirOptLDpNoncallNogcP(op: unknown, attrs: unknown): unknown {
  return (
    al_equal(op, "h.refine")
      ? true
      : (
        (!al_truthy(xaAirOptGvnSpecialAttrsP(attrs)))
          ? (
            (al_len(op) >= 3n)
              ? (
                ((al_at(op, 0n) === 108n) || (al_at(op, 0n) === 118n))
                  ? (
                    (al_at(op, 1n) === 46n)
                      ? (() => {
                        const info = xaAirOpInfo(op);
                        return (
                          al_bool((!(info === null))) &&
                          (
                            al_equal(nth(0n, info), "l") &&
                            (
                              al_bool(((nth(4n, info) & 156n) === 0n)) &&
                              (
                                al_bool(((nth(5n, info) & 193n) === 0n)) &&
                                (
                                  al_bool((!(al_equal(op, "l.gc.check")))) &&
                                  (al_bool((!(al_equal(op, "l.store.wb")))) && al_bool((!(al_equal(op, "l.sys")))))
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
  );
}

/** True when `call.rt` has explicit `("nogc" t)`, zero GC/alloc/io effects, and no safepoint attribute. */
export function xaAirOptLDpNogcCallP(op: unknown, attrs: unknown): unknown {
  return (
    al_equal(op, "call.rt")
      ? (
        pairp(attrs)
          ? (
            al_truthy((() => {
              const ng = xaAirVGetAttr(attrs, "nogc");
              return (al_bool((!(ng === null))) && al_bool((!(tail(ng) === null))));
            })())
              ? (
                al_bool(((tail(xaAirVAttrEffMask(attrs, 0n, null)) & 28n) === 0n)) &&
                al_bool((!(al_truthy(xaAirVHasAttrP(attrs, "safepoint")))))
              )
              : null
          )
          : null
      )
      : null
  );
}

/** Key for pure `l.ptr.add` (base var + offset var/imm) or nil. */
export function xaAirOptLDpPtrKey(args: unknown): unknown {
  if ((!(pairp(args) && pairp(tail(args))))) {
    return null;
  } else {
    const a = head(args);
    const b = nth(1n, args);
    if ((!(al_eq(xaAirVOpTag(a), sym("var"))))) {
      return null;
    } else {
      const bn = xaAirVOpArg1(a);
      const tb = xaAirVOpTag(b);
      if (al_eq(tb, sym("var"))) {
        return ("v" + al_str(al_len(bn)) + ":" + bn + xaAirVOpArg1(b));
      } else if (al_eq(tb, sym("imm-i"))) {
        return ("i" + al_str(xaAirVOpArg1(b)) + ":" + bn);
      } else {
        return null;
      }
    }
  }
}

/** Key for pure `l.add` of an `i64` var and a small integer immediate, else nil. */
export function xaAirOptLDpAddKey(args: unknown): unknown {
  if ((!(pairp(args) && pairp(tail(args))))) {
    return null;
  } else {
    const a = head(args);
    const b = nth(1n, args);
    if ((al_eq(xaAirVOpTag(a), sym("var")) &&
      al_eq(xaAirVOpTag(b), sym("imm-i")) &&
      numberp(xaAirVOpArg1(b)) &&
      (!f64p(xaAirVOpArg1(b))))) {
      return (al_str(xaAirVOpArg1(b)) + ":" + xaAirVOpArg1(a));
    } else if ((al_eq(xaAirVOpTag(b), sym("var")) &&
      al_eq(xaAirVOpTag(a), sym("imm-i")) &&
      numberp(xaAirVOpArg1(a)) &&
      (!f64p(xaAirVOpArg1(a))))) {
      return (al_str(xaAirVOpArg1(a)) + ":" + xaAirVOpArg1(b));
    } else {
      return null;
    }
  }
}

/** Applies both global CSE substitutions (`gsubst`) and local path-conditioned substitutions (`lsubst`) to `ins`. */
export function xaAirOptLDpSubstInst(ins: unknown, gsubst: unknown, lsubst: unknown): unknown {
  const i1 = ((al_len(gsubst) === 0n) ? ins : xaAirOptSubstInst(ins, gsubst));
  if ((al_len(lsubst) === 0n)) {
    return i1;
  } else {
    return xaAirOptSubstInst(i1, lsubst);
  }
}

/** Applies both `gsubst` and `lsubst` to terminator `term`. */
export function xaAirOptLDpSubstTerm(term: unknown, gsubst: unknown, lsubst: unknown): unknown {
  const t1 = ((al_len(gsubst) === 0n) ? term : xaAirOptSubstTerm(term, gsubst));
  if ((al_len(lsubst) === 0n)) {
    return t1;
  } else {
    return xaAirOptSubstTerm(t1, lsubst);
  }
}

/** Records `ubnd` and `add1-of-zext32` metadata for a kept `l.add` instruction on `i64`. */
export function xaAirOptLDpAddMeta(d0: unknown, args: unknown, ubnd: unknown, zext32: unknown, add1: unknown): unknown {
  const a = head(args);
  const b = nth(1n, args);
  const av = (al_eq(xaAirVOpTag(a), sym("var")) ? xaAirVOpArg1(a) : null);
  const bv = (al_eq(xaAirVOpTag(b), sym("var")) ? xaAirVOpArg1(b) : null);
  const ai = (al_eq(xaAirVOpTag(a), sym("imm-i")) ? xaAirVOpArg1(a) : null);
  const bi = (al_eq(xaAirVOpTag(b), sym("imm-i")) ? xaAirVOpArg1(b) : null);
  const baseV = (((!(av === null)) && numberp(bi) && (!f64p(bi))) ? av : (((!(bv === null)) && numberp(ai) && (!f64p(ai))) ? bv : null));
  const cImm = (((!(av === null)) && numberp(bi) && (!f64p(bi))) ? bi : (((!(bv === null)) && numberp(ai) && (!f64p(ai))) ? ai : null));
  const ub0 = ((baseV === null) ? null : (ubnd.get(baseV) ?? null));
  const ubnd1 = (
    ((!(ub0 === null)) && (cImm >= 0n) && ((ub0 + cImm) <= 4294967295n))
      ? mapPut(ubnd, d0, (ub0 + cImm))
      : ubnd
  );
  const add11 = (((!(baseV === null)) && (cImm === 1n) && zext32.has(baseV)) ? mapPut(add1, d0, baseV) : add1);
  return cons(ubnd1, add11);
}

/** True when `(op args)` produces a value proven in `[0, 4294967295]` (u32-bounded). */
export function xaAirOptLDpU32OpP(op: unknown, args: unknown, valtbl: unknown): unknown {
  return al_or(
    (
      al_equal(op, "l.zext")
        ? (
          pairp(args)
            ? (
              pairp(tail(args))
                ? (() => {
                  const sty = al_str(xaAirVOpType(nth(1n, args), valtbl));
                  return (al_equal(sty, "i32") || (al_equal(sty, "i16") || (al_equal(sty, "i8") || al_equal(sty, "b1"))));
                })()
                : null
            )
            : null
        )
        : null
    ),
    () => (
      al_equal(op, "l.and")
        ? (
          pairp(args)
            ? (
              pairp(tail(args))
                ? (() => {
                  const b = nth(1n, args);
                  return (
                    al_eq(xaAirVOpTag(b), sym("imm-i")) &&
                    (
                      numberp(xaAirVOpArg1(b)) &&
                      (
                        al_bool((!f64p(xaAirVOpArg1(b)))) &&
                        (al_bool((xaAirVOpArg1(b) >= 0n)) && al_bool((xaAirVOpArg1(b) <= 4294967295n)))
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
  );
}

/** Empty 8-slot dom-prop state `#(lsubst ubnd zext32 add1 ptr-m add-m cmp-m srng)`. */
// local
function xaAirOptLDpEmptySt(): unknown {
  return [new Map(), new Map(), new Map(), new Map(), new Map(), new Map(), new Map(), new Map()];
}

/** True when no instruction in `insts[i..n)` can trigger GC or a safepoint (allows preserving `ptr-m` across `idom`). */
// local
function xaAirOptLDpBlkNogcP(insts: readonly unknown[], i: bigint, n: bigint): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const attrs = xaAirInstAttrs(ins);
    if ((al_truthy(xaAirOptLDpNoncallNogcP(op, attrs)) || al_truthy(xaAirOptLDpNogcCallP(op, attrs)))) {
      return xaAirOptLDpBlkNogcP(insts, al_wrap((i + 1n)), n);
    } else {
      return null;
    }
  }
}

/** True when every block in `blocks[b..nb)` is completely GC-free (no safepoints, allocs, or GC calls). */
// local
function xaAirOptLDpFnNogcP(blocks: readonly unknown[], b: bigint, nb: bigint): unknown {
  if ((b >= nb)) {
    return true;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    if (al_truthy(xaAirOptLDpBlkNogcP(insts, 0n, al_len(insts)))) {
      return xaAirOptLDpFnNogcP(blocks, al_wrap((b + 1n)), nb);
    } else {
      return null;
    }
  }
}

/**
 * Strips mutable CSE maps from `st`; keeps pure `ptr-m`/`add-m` across `idom`/loops in GC-free `no-tc` functions
 * and preserves immutable `s104:`/`ref:`/`vl:` facts across all dominator merges.
 */
// local
function xaAirOptLDpPureSt(st: unknown, nogcNotcP: unknown): unknown {
  const pm = al_at(st, 4n);
  const am = al_at(st, 5n);
  const pm1 = (al_truthy(nogcNotcP) ? pm : ((al_len(pm) === 0n) ? pm : xaAirOptDpKeepPtrInv2(pm)));
  const am1 = (al_truthy(nogcNotcP) ? am : ((al_len(am) === 0n) ? am : xaAirOptDpKeepVl(am)));
  return [al_at(st, 0n), al_at(st, 1n), al_at(st, 2n), al_at(st, 3n), pm1, am1, al_at(st, 6n), al_at(st, 7n)];
}

/** True when `opnd` is an `i64` SSA variable or signed 64-bit integer immediate. */
export function xaAirOptLDpI64OpP(opnd: unknown, valtbl: unknown): unknown {
  const tg = xaAirVOpTag(opnd);
  if (al_eq(tg, sym("imm-i"))) {
    return xaAirOptKbWordP(xaAirVOpArg1(opnd));
  } else if (al_eq(tg, sym("var"))) {
    return xaAirVTypeIsP(xaAirVValType(xaAirVOpArg1(opnd), valtbl), "i64");
  } else {
    return null;
  }
}

/** Signed interval `(lo . hi)` (nil = unbounded) for an `i64` operand under `srng`, else nil. */
export function xaAirOptLDpOpSrng(opnd: unknown, srng: unknown): unknown {
  const tg = xaAirVOpTag(opnd);
  if (al_eq(tg, sym("imm-i"))) {
    const k = xaAirVOpArg1(opnd);
    if (al_truthy(xaAirOptKbWordP(k))) {
      return cons(k, k);
    } else {
      return null;
    }
  } else if (al_eq(tg, sym("var"))) {
    return (srng.get(xaAirVOpArg1(opnd)) ?? null);
  } else {
    return null;
  }
}

/** Intersects `[nlo, nhi]` into `srng[vn]` (ignoring contradictory intervals where `lo > hi` and skipping no-op puts). */
export function xaAirOptLDpSrngTighten(srng: unknown, vn: unknown, nlo: unknown, nhi: unknown): unknown {
  if (((nlo === null) && (nhi === null))) {
    return srng;
  } else {
    const old = (srng.get(vn) ?? null);
    const olo = ((old === null) ? null : head(old));
    const ohi = ((old === null) ? null : tail(old));
    const lo = ((olo === null) ? nlo : ((nlo === null) ? olo : ((nlo > olo) ? nlo : olo)));
    const hi = ((ohi === null) ? nhi : ((nhi === null) ? ohi : ((nhi < ohi) ? nhi : ohi)));
    if (((!(lo === null)) && (!(hi === null)) && (lo > hi))) {
      return srng;
    } else if (((!(old === null)) && al_equal(lo, olo) && al_equal(hi, ohi))) {
      return srng;
    } else {
      return mapPut(srng, vn, cons(lo, hi));
    }
  }
}

/**
 * Wrapping-safe signed interval shift by constant `delta` (`var + delta` on 64-bit signed i64).
 * Pre-checks operand bounds before adding so intermediate sums never exceed signed 64-bit range.
 */
// local
function xaAirOptLDpSrngShift(old: unknown, delta: unknown): unknown {
  if (((old === null) || (!al_truthy(xaAirOptKbWordP(delta))))) {
    return null;
  } else {
    const olo = head(old);
    const ohi = tail(old);
    if ((((!(olo === null)) && (!al_truthy(xaAirOptKbWordP(olo)))) ||
      ((!(ohi === null)) && (!al_truthy(xaAirOptKbWordP(ohi)))) ||
      ((!(olo === null)) && (!(ohi === null)) && (olo > ohi)))) {
      return null;
    } else if ((delta === 0n)) {
      return old;
    } else if ((delta < 0n)) {
      if (((!(olo === null)) && (olo >= (-9223372036854775808n - delta)))) {
        const lo = (olo + delta);
        const hi = ((ohi === null) ? (9223372036854775807n + delta) : (ohi + delta));
        if ((lo <= hi)) {
          return cons(lo, hi);
        } else {
          return null;
        }
      } else {
        return null;
      }
    } else {
      if (((!(ohi === null)) && (ohi <= (9223372036854775807n - delta)))) {
        const lo = ((olo === null) ? (-9223372036854775808n + delta) : (olo + delta));
        const hi = (ohi + delta);
        if ((lo <= hi)) {
          return cons(lo, hi);
        } else {
          return null;
        }
      } else {
        return null;
      }
    }
  }
}

/** Updates `srng` for one `i64`-producing instruction (`l.add`/`l.sub`/`l.and`/`l.zext`/`l.shl`/`l.shr`/`l.ctz`/`l.clz`/`l.popcnt`). */
export function xaAirOptLDpSrngInst(d0: unknown, op: unknown, args: unknown, valtbl: unknown, srng: unknown): unknown {
  const c2 = (
    ((al_len(op) >= 5n) && (al_at(op, 0n) === 108n) && (al_at(op, 1n) === 46n))
      ? al_at(op, 2n)
      : 0n
  );
  if ((!((c2 === 97n) ||
    (c2 === 115n) ||
    (c2 === 122n) ||
    (c2 === 99n) ||
    (c2 === 112n) ||
    (c2 === 110n) ||
    (c2 === 118n)))) {
    return srng;
  } else if (al_equal(op, "l.val.bits")) {
    if ((pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("var")))) {
      const vn = xaAirVOpArg1(head(args));
      const fs = xaAirVValFacts(vn, valtbl);
      const rg = (al_truthy(xaAirVHasFactP(fs, "fix")) ? xaAirOptKbParamRng(fs) : null);
      if (((!(rg === null)) &&
        ((head(rg) * 8n) >= -9223372036854775808n) &&
        ((tail(rg) * 8n) <= 9223372036854775807n))) {
        return mapPut(srng, d0, cons((head(rg) * 8n), (tail(rg) * 8n)));
      } else {
        return srng;
      }
    } else {
      return srng;
    }
  } else if ((al_equal(op, "l.ctz") || al_equal(op, "l.clz") || al_equal(op, "l.popcnt"))) {
    return mapPut(srng, d0, cons(0n, 64n));
  } else if ((al_equal(op, "l.neg") && pairp(args))) {
    const old = xaAirOptLDpOpSrng(head(args), srng);
    if (((!(old === null)) &&
      (!(head(old) === null)) &&
      (!(tail(old) === null)) &&
      (head(old) > -9223372036854775808n))) {
      return mapPut(srng, d0, cons((0n - tail(old)), (0n - head(old))));
    } else {
      return srng;
    }
  } else if ((!(pairp(args) && pairp(tail(args))))) {
    return srng;
  } else if ((al_equal(op, "l.add") || al_equal(op, "l.sub"))) {
    const a = head(args);
    const b = nth(1n, args);
    const subP = al_equal(op, "l.sub");
    const ta = xaAirVOpTag(a);
    const tb = xaAirVOpTag(b);
    if ((al_eq(ta, sym("imm-i")) &&
      al_eq(tb, sym("imm-i")) &&
      al_truthy(xaAirOptKbWordP(xaAirVOpArg1(a))) &&
      al_truthy(xaAirOptKbWordP(xaAirVOpArg1(b))))) {
      const v = xaAirOptKbWrap((al_truthy(subP) ? (xaAirVOpArg1(a) - xaAirVOpArg1(b)) : (xaAirVOpArg1(a) + xaAirVOpArg1(b))));
      return mapPut(srng, d0, cons(v, v));
    } else if ((al_eq(ta, sym("var")) &&
      al_eq(tb, sym("imm-i")) &&
      al_truthy(xaAirOptKbWordP(xaAirVOpArg1(b))))) {
      const k = xaAirVOpArg1(b);
      const r = (
        (al_truthy(subP) && (k === -9223372036854775808n))
          ? null
          : xaAirOptLDpSrngShift((srng.get(xaAirVOpArg1(a)) ?? null), (al_truthy(subP) ? (0n - k) : k))
      );
      if ((r === null)) {
        return srng;
      } else {
        return mapPut(srng, d0, r);
      }
    } else if (((!al_truthy(subP)) &&
      al_eq(tb, sym("var")) &&
      al_eq(ta, sym("imm-i")) &&
      al_truthy(xaAirOptKbWordP(xaAirVOpArg1(a))))) {
      const r = xaAirOptLDpSrngShift((srng.get(xaAirVOpArg1(b)) ?? null), xaAirVOpArg1(a));
      if ((r === null)) {
        return srng;
      } else {
        return mapPut(srng, d0, r);
      }
    } else if ((al_eq(ta, sym("var")) && al_eq(tb, sym("var")))) {
      const r = xaAirOptLDpSrngBinop(subP, (srng.get(xaAirVOpArg1(a)) ?? null), (srng.get(xaAirVOpArg1(b)) ?? null));
      if ((r === null)) {
        return srng;
      } else {
        return mapPut(srng, d0, r);
      }
    } else {
      return srng;
    }
  } else if (al_equal(op, "l.and")) {
    const a = head(args);
    const b = nth(1n, args);
    const k = ((al_eq(xaAirVOpTag(b), sym("imm-i")) &&
      al_truthy(xaAirOptKbWordP(xaAirVOpArg1(b))) &&
      (xaAirVOpArg1(b) >= 0n)) ? xaAirVOpArg1(b) : ((al_eq(xaAirVOpTag(a), sym("imm-i")) &&
      al_truthy(xaAirOptKbWordP(xaAirVOpArg1(a))) &&
      (xaAirVOpArg1(a) >= 0n)) ? xaAirVOpArg1(a) : null));
    if ((k === null)) {
      return srng;
    } else {
      return mapPut(srng, d0, cons(0n, k));
    }
  } else if (al_equal(op, "l.zext")) {
    const w = xaAirOptKbWidth(xaAirVOpType(nth(1n, args), valtbl));
    if ((w > 0n)) {
      return mapPut(srng, d0, cons(0n, (xaAirOptKbPow2(w) - 1n)));
    } else {
      return srng;
    }
  } else if (al_equal(op, "l.sext")) {
    const w = xaAirOptKbWidth(xaAirVOpType(nth(1n, args), valtbl));
    if ((w > 0n)) {
      const h = xaAirOptKbPow2(al_wrap((w - 1n)));
      return mapPut(srng, d0, cons((0n - h), (h - 1n)));
    } else {
      return srng;
    }
  } else if ((al_equal(op, "l.shl") &&
    al_eq(xaAirVOpTag(head(args)), sym("var")) &&
    al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i")) &&
    al_truthy(xaAirOptKbWordP(xaAirVOpArg1(nth(1n, args)))))) {
    const k = xaAirOptKbShcount(xaAirVOpArg1(nth(1n, args)));
    const old = (srng.get(xaAirVOpArg1(head(args))) ?? null);
    if (((!(old === null)) && (!(head(old) === null)) && (!(tail(old) === null)) && (k <= 62n))) {
      const p2 = xaAirOptKbPow2(k);
      const lo = (head(old) * p2);
      const hi = (tail(old) * p2);
      if (((lo >= -9223372036854775808n) && (hi <= 9223372036854775807n))) {
        return mapPut(srng, d0, cons(lo, hi));
      } else {
        return srng;
      }
    } else {
      return srng;
    }
  } else if ((al_equal(op, "l.sar") &&
    al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i")) &&
    al_truthy(xaAirOptKbWordP(xaAirVOpArg1(nth(1n, args)))))) {
    const k = xaAirOptKbShcount(xaAirVOpArg1(nth(1n, args)));
    const old = xaAirOptLDpOpSrng(head(args), srng);
    const lo0 = (((!(old === null)) && (!(head(old) === null))) ? head(old) : -9223372036854775808n);
    const hi0 = (((!(old === null)) && (!(tail(old) === null))) ? tail(old) : 9223372036854775807n);
    return mapPut(srng, d0, cons(xaAirDpSarExact(lo0, k), xaAirDpSarExact(hi0, k)));
  } else if ((al_equal(op, "l.shr") &&
    al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i")) &&
    al_truthy(xaAirOptKbWordP(xaAirVOpArg1(nth(1n, args)))))) {
    const k = xaAirOptKbShcount(xaAirVOpArg1(nth(1n, args)));
    if ((k >= 1n)) {
      const old = xaAirOptLDpOpSrng(head(args), srng);
      const nn = (al_bool((!(old === null))) && (al_bool((!(head(old) === null))) && al_bool((head(old) >= 0n))));
      const nlo = (al_truthy(nn) ? xaAirOptKbShr(head(old), k) : 0n);
      const nhi = (
        (al_truthy(nn) && (!(tail(old) === null)))
          ? xaAirOptKbShr(tail(old), k)
          : (xaAirOptKbPow2(al_wrap((64n - k))) - 1n)
      );
      return mapPut(srng, d0, cons(nlo, nhi));
    } else {
      return srng;
    }
  } else {
    return srng;
  }
}

/** Evaluates an `i64` comparison `op` on intervals `ra`/`rb`; returns `'true`, `'false`, or nil. */
export function xaAirOptLDpEvalSrngCmp(op: unknown, a: unknown, b: unknown, srng: unknown): unknown {
  const ra = xaAirOptLDpOpSrng(a, srng);
  const rb = xaAirOptLDpOpSrng(b, srng);
  if (((ra === null) && (rb === null))) {
    return null;
  } else {
    const alo = ((ra === null) ? null : head(ra));
    const ahi = ((ra === null) ? null : tail(ra));
    const blo = ((rb === null) ? null : head(rb));
    const bhi = ((rb === null) ? null : tail(rb));
    const nn = (
      al_bool((!(alo === null))) &&
      (al_bool((alo >= 0n)) && (al_bool((!(blo === null))) && al_bool((blo >= 0n))))
    );
    const sop = ((al_truthy(nn) && al_equal(op, "l.ult")) ? "l.lt" : ((al_truthy(nn) && al_equal(op, "l.ule")) ? "l.le" : ((al_truthy(nn) && al_equal(op, "l.ugt")) ? "l.gt" : ((al_truthy(nn) && al_equal(op, "l.uge")) ? "l.ge" : op))));
    if (al_equal(sop, "l.lt")) {
      if (((!(ahi === null)) && (!(blo === null)) && (ahi < blo))) {
        return sym("true");
      } else if (((!(alo === null)) && (!(bhi === null)) && (alo >= bhi))) {
        return sym("false");
      } else {
        return null;
      }
    } else if (al_equal(sop, "l.le")) {
      if (((!(ahi === null)) && (!(blo === null)) && (ahi <= blo))) {
        return sym("true");
      } else if (((!(alo === null)) && (!(bhi === null)) && (alo > bhi))) {
        return sym("false");
      } else {
        return null;
      }
    } else if (al_equal(sop, "l.gt")) {
      if (((!(alo === null)) && (!(bhi === null)) && (alo > bhi))) {
        return sym("true");
      } else if (((!(ahi === null)) && (!(blo === null)) && (ahi <= blo))) {
        return sym("false");
      } else {
        return null;
      }
    } else if (al_equal(sop, "l.ge")) {
      if (((!(alo === null)) && (!(bhi === null)) && (alo >= bhi))) {
        return sym("true");
      } else if (((!(ahi === null)) && (!(blo === null)) && (ahi < blo))) {
        return sym("false");
      } else {
        return null;
      }
    } else if ((al_equal(sop, "l.eq") || al_equal(sop, "l.ne"))) {
      const eqp = al_equal(sop, "l.eq");
      if (((!(alo === null)) &&
        (!(ahi === null)) &&
        (!(blo === null)) &&
        (!(bhi === null)) &&
        (alo === ahi) &&
        (blo === bhi) &&
        (alo === blo))) {
        if (al_truthy(eqp)) {
          return sym("true");
        } else {
          return sym("false");
        }
      } else if ((((!(ahi === null)) && (!(blo === null)) && (ahi < blo)) ||
        ((!(bhi === null)) && (!(alo === null)) && (bhi < alo)))) {
        if (al_truthy(eqp)) {
          return sym("false");
        } else {
          return sym("true");
        }
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Logical negation of a comparison opcode string for false-edge refinement. */
export function xaAirOptLDpNegCmp(op: unknown): unknown {
  if (al_equal(op, "l.lt")) {
    return "l.ge";
  } else if (al_equal(op, "l.ge")) {
    return "l.lt";
  } else if (al_equal(op, "l.le")) {
    return "l.gt";
  } else if (al_equal(op, "l.gt")) {
    return "l.le";
  } else if (al_equal(op, "l.ult")) {
    return "l.uge";
  } else if (al_equal(op, "l.uge")) {
    return "l.ult";
  } else if (al_equal(op, "l.ule")) {
    return "l.ugt";
  } else if (al_equal(op, "l.ugt")) {
    return "l.ule";
  } else if (al_equal(op, "l.eq")) {
    return "l.ne";
  } else if (al_equal(op, "l.ne")) {
    return "l.eq";
  } else {
    return "";
  }
}

/** Refines `srng` from an `i64` comparison `(op a b)` holding with polarity `pol`. */
export function xaAirOptLDpSrngEdge(cinfo: unknown, pol: unknown, valtbl: unknown, srng: unknown): unknown {
  const a = nth(1n, cinfo);
  const b = nth(2n, cinfo);
  const ra = xaAirOptLDpOpSrng(a, srng);
  const rb = xaAirOptLDpOpSrng(b, srng);
  if ((((ra === null) && (rb === null)) ||
    (!(al_truthy(xaAirOptLDpI64OpP(a, valtbl)) && al_truthy(xaAirOptLDpI64OpP(b, valtbl)))))) {
    return srng;
  } else {
    const op0 = head(cinfo);
    const op = (al_truthy(pol) ? op0 : xaAirOptLDpNegCmp(op0));
    const av = (
      (al_eq(xaAirVOpTag(a), sym("var")) && al_truthy(xaAirOptLDpPlainI64P(xaAirVOpArg1(a), valtbl)))
        ? xaAirVOpArg1(a)
        : null
    );
    const bv = (
      (al_eq(xaAirVOpTag(b), sym("var")) && al_truthy(xaAirOptLDpPlainI64P(xaAirVOpArg1(b), valtbl)))
        ? xaAirVOpArg1(b)
        : null
    );
    const alo = ((ra === null) ? null : head(ra));
    const ahi = ((ra === null) ? null : tail(ra));
    const blo = ((rb === null) ? null : head(rb));
    const bhi = ((rb === null) ? null : tail(rb));
    if (al_equal(op, "l.lt")) {
      const s1 = (
        (al_truthy(av) && (!(bhi === null)) && (bhi > -9223372036854775808n))
          ? xaAirOptLDpSrngTighten(srng, av, null, (bhi - 1n))
          : srng
      );
      if ((al_truthy(bv) && (!(alo === null)) && (alo < 9223372036854775807n))) {
        return xaAirOptLDpSrngTighten(s1, bv, (alo + 1n), null);
      } else {
        return s1;
      }
    } else if (al_equal(op, "l.le")) {
      const s1 = ((al_truthy(av) && (!(bhi === null))) ? xaAirOptLDpSrngTighten(srng, av, null, bhi) : srng);
      if ((al_truthy(bv) && (!(alo === null)))) {
        return xaAirOptLDpSrngTighten(s1, bv, alo, null);
      } else {
        return s1;
      }
    } else if (al_equal(op, "l.gt")) {
      return xaAirOptLDpSrngEdge(["l.lt", b, a], true, valtbl, srng);
    } else if (al_equal(op, "l.ge")) {
      return xaAirOptLDpSrngEdge(["l.le", b, a], true, valtbl, srng);
    } else if (al_equal(op, "l.ult")) {
      const s1 = (
        (al_truthy(av) &&
          (!(blo === null)) &&
          (blo >= 0n) &&
          (!(bhi === null)) &&
          (bhi >= 1n) &&
          (bhi <= 9223372036854775807n))
          ? xaAirOptLDpSrngTighten(srng, av, 0n, (bhi - 1n))
          : srng
      );
      if ((al_truthy(bv) &&
        (!(alo === null)) &&
        (alo >= 0n) &&
        (!(blo === null)) &&
        (blo >= 0n) &&
        (alo < 9223372036854775807n))) {
        return xaAirOptLDpSrngTighten(s1, bv, (alo + 1n), null);
      } else {
        return s1;
      }
    } else if (al_equal(op, "l.ule")) {
      const s1 = (
        (al_truthy(av) &&
          (!(blo === null)) &&
          (blo >= 0n) &&
          (!(bhi === null)) &&
          (bhi >= 0n) &&
          (bhi <= 9223372036854775807n))
          ? xaAirOptLDpSrngTighten(srng, av, 0n, bhi)
          : srng
      );
      if ((al_truthy(bv) && (!(alo === null)) && (alo >= 0n) && (!(blo === null)) && (blo >= 0n))) {
        return xaAirOptLDpSrngTighten(s1, bv, alo, null);
      } else {
        return s1;
      }
    } else if (al_equal(op, "l.ugt")) {
      const s1 = (
        (al_truthy(bv) &&
          (!(alo === null)) &&
          (alo >= 0n) &&
          (!(ahi === null)) &&
          (ahi >= 1n) &&
          (ahi <= 9223372036854775807n))
          ? xaAirOptLDpSrngTighten(srng, bv, 0n, (ahi - 1n))
          : srng
      );
      if ((al_truthy(av) &&
        (!(alo === null)) &&
        (alo >= 0n) &&
        (!(blo === null)) &&
        (blo >= 0n) &&
        (blo < 9223372036854775807n))) {
        return xaAirOptLDpSrngTighten(s1, av, (blo + 1n), null);
      } else {
        return s1;
      }
    } else if (al_equal(op, "l.uge")) {
      const s1 = (
        (al_truthy(bv) &&
          (!(alo === null)) &&
          (alo >= 0n) &&
          (!(ahi === null)) &&
          (ahi >= 0n) &&
          (ahi <= 9223372036854775807n))
          ? xaAirOptLDpSrngTighten(srng, bv, 0n, ahi)
          : srng
      );
      if ((al_truthy(av) && (!(alo === null)) && (alo >= 0n) && (!(blo === null)) && (blo >= 0n))) {
        return xaAirOptLDpSrngTighten(s1, av, blo, null);
      } else {
        return s1;
      }
    } else if (al_equal(op, "l.eq")) {
      const s1 = ((al_truthy(av) && (!(rb === null))) ? xaAirOptLDpSrngTighten(srng, av, blo, bhi) : srng);
      if ((al_truthy(bv) && (!(ra === null)))) {
        return xaAirOptLDpSrngTighten(s1, bv, alo, ahi);
      } else {
        return s1;
      }
    } else {
      return srng;
    }
  }
}

/** Key for pure `l.add`/`l.sub` of an `i64` var and an integer immediate, normalized to `delta:var`. */
// local
function xaAirOptLDpSubKey(args: unknown): unknown {
  if ((pairp(args) &&
    pairp(tail(args)) &&
    al_eq(xaAirVOpTag(head(args)), sym("var")) &&
    al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i")))) {
    const k = xaAirVOpArg1(nth(1n, args));
    if ((al_truthy(xaAirOptKbWordP(k)) && (k > -9223372036854775808n))) {
      return (al_str((0n - k)) + ":" + xaAirVOpArg1(head(args)));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** True when every predecessor of `tid` in `ps` is either `from-b` or dominated by `tid` (backedge). */
// local
function xaAirOptLDpAllEntryOrBeP(ps: unknown, fromB: unknown, tid: unknown, idom: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if (((head(ps) === fromB) || al_truthy(xaAirVDomP(tid, head(ps), idom)))) {
    return xaAirOptLDpAllEntryOrBeP(tail(ps), fromB, tid, idom);
  } else {
    return null;
  }
}

/** True when `from-b -> tid` is the unique non-backedge entry into natural loop header `tid`. */
export function xaAirOptLDpLoopEntryP(fromB: unknown, tid: unknown, predsM: unknown, idom: unknown): unknown {
  return (
    al_equal((idom.get(tid) ?? null), fromB)
      ? (() => {
        const ps = (predsM.get(tid) ?? null);
        return (
          pairp(ps)
            ? (
              (!(al_truthy(xaAirVDomP(tid, fromB, idom))))
                ? xaAirOptLDpAllEntryOrBeP(ps, fromB, tid, idom)
                : null
            )
            : null
        );
      })()
      : null
  );
}

/**
 * Walks instructions i..n-1 of one block updating local state `st = #(lsubst ubnd zext32 add1 ptr-m add-m cmp-m srng)`
 * and global CSE map `gsubst`. Returns `(new-insts st1 gsubst1 chg)`.
 */
export function xaAirOptLDpInsts(insts: readonly unknown[], i: bigint, n: bigint, st: unknown, gsubst: unknown, valtbl: unknown, noTcP: unknown, blocks: unknown, shl3Bad: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [(al_truthy(chg) ? xaAirListToVec(reverse(acc)) : insts), st, gsubst, chg, shl3Bad];
  } else {
    const lsubst = al_at(st, 0n);
    const ubnd = al_at(st, 1n);
    const zext32 = al_at(st, 2n);
    const add1 = al_at(st, 3n);
    const ptrM = al_at(st, 4n);
    const addM = al_at(st, 5n);
    const cmpM = al_at(st, 6n);
    const srng = al_at(st, 7n);
    const orig = al_vec_ref(insts, i);
    const ins = xaAirOptLDpSubstInst(orig, gsubst, lsubst);
    const subChg = (al_truthy(chg) ? chg : al_bool((!(al_eq(orig, ins)))));
    const dsts = xaAirInstDsts(ins);
    const one = (pairp(dsts) && al_bool((tail(dsts) === null)));
    const d0 = (al_truthy(one) ? xaAirVDstName(head(dsts)) : null);
    const dty0 = (al_truthy(one) ? xaAirVParamType(head(dsts)) : "");
    const dty = (stringp(dty0) ? dty0 : al_str(dty0));
    const op0 = xaAirInstOp(ins);
    const op = (stringp(op0) ? op0 : al_str(op0));
    const args = xaAirInstArgs(ins);
    const attrs = xaAirInstAttrs(ins);
    const facts = xaAirInstFacts(ins);
    const hasPtr = al_bool((al_len(ptrM) > 0n));
    const hasAdd = al_bool((al_len(addM) > 0n));
    const keepPtr = ((al_truthy(hasPtr) || al_truthy(hasAdd)) ? xaAirOptLDpNoncallNogcP(op, attrs) : true);
    const keepAdd = (al_truthy(keepPtr) ? keepPtr : (al_truthy(noTcP) ? xaAirOptLDpNogcCallP(op, attrs) : null));
    const ptrM0a = (((!al_truthy(hasPtr)) || al_truthy(keepPtr)) ? ptrM : xaAirOptDpKeepPtrInv2(ptrM));
    const refSrc = ((al_truthy(one) &&
      al_equal(op, "h.refine") &&
      pairp(args) &&
      al_eq(xaAirVOpTag(head(args)), sym("var"))) ? xaAirVOpArg1(head(args)) : ((al_truthy(one) &&
      al_equal(dty, "val") &&
      al_equal(op, "call.rt") &&
      pairp(tail(args)) &&
      al_eq(xaAirVOpTag(nth(1n, args)), sym("var")) &&
      al_truthy((() => {
        const rtn = xaAirVCalleeName(args);
        return al_or(
          xaAirOptDpLenPresRtP(rtn),
          () => (
            (al_equal(rtn, "rt_fbip_vec_set") || al_equal(rtn, "rt_b_vec_set")) &&
            al_bool(ptrM0a.has(("s104:" + xaAirOptDpRefGet(xaAirVOpArg1(nth(1n, args)), ptrM0a))))
          )
        );
      })())) ? xaAirVOpArg1(nth(1n, args)) : null));
    const ptrM0 = (
      (refSrc === null)
        ? ptrM0a
        : (() => {
          const p0 = mapPut(ptrM0a, ("ref:" + d0), xaAirOptDpRefGet(refSrc, ptrM0a));
          const lb = (al_equal(op, "h.refine") ? (ptrM0a.get(("lbv:" + refSrc)) ?? null) : null);
          if ((lb === null)) {
            return p0;
          } else {
            return mapPut(p0, ("lbv:" + d0), lb);
          }
        })()
    );
    const addM0 = (((!al_truthy(hasAdd)) || al_truthy(keepAdd)) ? addM : xaAirOptDpKeepVl(addM));
    const srng1 = (
      (al_truthy(one) && al_equal(dty, "i64"))
        ? xaAirOptLDpSrngInst(d0, op, args, valtbl, srng)
        : srng
    );
    const dpEx = (
      (al_truthy(one) && al_equal(dty, "i64"))
        ? xaAirOptDpTrackI64(d0, op, args, valtbl, ptrM0, srng1)
        : null
    );
    const ptrM1a = ((dpEx === null) ? ptrM0 : head(dpEx));
    const ptrM1 = (al_truthy(one) ? xaAirOptDpTrackRel(d0, dty, op, args, valtbl, ptrM1a) : ptrM1a);
    const srng2 = ((dpEx === null) ? srng1 : tail(dpEx));
    const fsub = xaAirOptDpFastSub(one, op, dty, args, facts, attrs, valtbl, ptrM1, addM0);
    const keepAcc = (al_truthy(chg) ? cons(ins, acc) : (al_truthy(subChg) ? cons(ins, xaAirOptGvnPrefix(insts, 0n, i, null)) : null));
    if ((!(fsub === null))) {
      const ft = head(fsub);
      const fv = tail(fsub);
      if (al_eq(ft, sym("imm"))) {
        return xaAirOptLDpInsts(insts, al_wrap((i + 1n)), n, [lsubst, ubnd, zext32, add1, ptrM1, addM0, cmpM, mapPut(srng2, d0, cons(fv, fv))], mapPut(gsubst, d0, [sym("imm-i"), fv]), valtbl, noTcP, blocks, shl3Bad, (al_truthy(chg) ? acc : xaAirOptGvnPrefix(insts, 0n, i, null)), true);
      } else if (al_eq(ft, sym("hit"))) {
        return xaAirOptLDpInsts(insts, al_wrap((i + 1n)), n, [lsubst, ubnd, zext32, add1, ptrM1, addM0, cmpM, srng2], mapPut(gsubst, d0, [sym("var"), fv]), valtbl, noTcP, blocks, shl3Bad, (al_truthy(chg) ? acc : xaAirOptGvnPrefix(insts, 0n, i, null)), true);
      } else {
        return xaAirOptLDpInsts(insts, al_wrap((i + 1n)), n, [lsubst, ubnd, zext32, add1, ptrM1, mapPut(addM0, fv, d0), cmpM, srng2], gsubst, valtbl, noTcP, blocks, shl3Bad, keepAcc, subChg);
      }
    } else if ((al_truthy(one) &&
      al_equal(op, "l.i64.to.ptr") &&
      al_equal(dty, "ptr") &&
      (facts === null) &&
      (attrs === null) &&
      pairp(args) &&
      al_eq(xaAirVOpTag(head(args)), sym("var")))) {
      const pk = ("pfi:" + xaAirVOpArg1(head(args)));
      const hit = (ptrM1.get(pk) ?? null);
      if ((!(hit === null))) {
        return xaAirOptLDpInsts(insts, al_wrap((i + 1n)), n, [lsubst, ubnd, zext32, add1, ptrM1, addM0, cmpM, srng], mapPut(gsubst, d0, [sym("var"), hit]), valtbl, noTcP, blocks, shl3Bad, (al_truthy(chg) ? acc : xaAirOptGvnPrefix(insts, 0n, i, null)), true);
      } else {
        return xaAirOptLDpInsts(insts, al_wrap((i + 1n)), n, [lsubst, ubnd, zext32, add1, mapPut(ptrM1, pk, d0), addM0, cmpM, srng], gsubst, valtbl, noTcP, blocks, shl3Bad, keepAcc, subChg);
      }
    } else if ((al_truthy(one) &&
      al_equal(op, "l.ptr.add") &&
      al_equal(dty, "ptr") &&
      (facts === null) &&
      (attrs === null))) {
      const pk = xaAirOptLDpPtrKey(args);
      const hit = ((pk === null) ? null : (ptrM1.get(pk) ?? null));
      if ((!(hit === null))) {
        return xaAirOptLDpInsts(insts, al_wrap((i + 1n)), n, [lsubst, ubnd, zext32, add1, ptrM1, addM0, cmpM, srng], mapPut(gsubst, d0, [sym("var"), hit]), valtbl, noTcP, blocks, shl3Bad, (al_truthy(chg) ? acc : xaAirOptGvnPrefix(insts, 0n, i, null)), true);
      } else {
        return xaAirOptLDpInsts(insts, al_wrap((i + 1n)), n, [lsubst, ubnd, zext32, add1, ((pk === null) ? ptrM1 : mapPut(ptrM1, pk, d0)), addM0, cmpM, srng], gsubst, valtbl, noTcP, blocks, shl3Bad, keepAcc, subChg);
      }
    } else if ((al_truthy(one) &&
      (al_equal(op, "l.add") || al_equal(op, "l.sub")) &&
      al_equal(dty, "i64") &&
      (facts === null) &&
      (attrs === null))) {
      const ak = (al_equal(op, "l.add") ? xaAirOptLDpAddKey(args) : xaAirOptLDpSubKey(args));
      const hit = ((ak === null) ? null : (addM0.get(ak) ?? null));
      if ((!(hit === null))) {
        return xaAirOptLDpInsts(insts, al_wrap((i + 1n)), n, [lsubst, ubnd, zext32, add1, ptrM1, addM0, cmpM, srng2], mapPut(gsubst, d0, [sym("var"), hit]), valtbl, noTcP, blocks, shl3Bad, (al_truthy(chg) ? acc : xaAirOptGvnPrefix(insts, 0n, i, null)), true);
      } else {
        const am = (al_equal(op, "l.add") ? xaAirOptLDpAddMeta(d0, args, ubnd, zext32, add1) : cons(ubnd, add1));
        return xaAirOptLDpInsts(insts, al_wrap((i + 1n)), n, [
          lsubst,
          head(am),
          zext32,
          tail(am),
          ptrM1,
          ((ak === null) ? addM0 : mapPut(addM0, ak, d0)),
          cmpM,
          srng2
        ], gsubst, valtbl, noTcP, blocks, shl3Bad, keepAcc, subChg);
      }
    } else if ((al_truthy(one) && al_equal(dty, "i64") && al_truthy(xaAirOptLDpU32OpP(op, args, valtbl)))) {
      return xaAirOptLDpInsts(insts, al_wrap((i + 1n)), n, [lsubst, ubnd, mapPut(zext32, d0, true), add1, ptrM1, addM0, cmpM, srng2], gsubst, valtbl, noTcP, blocks, shl3Bad, keepAcc, subChg);
    } else if ((al_truthy(one) && al_equal(dty, "b1") && pairp(args) && pairp(tail(args)))) {
      const a0 = head(args);
      const a1 = nth(1n, args);
      const ubHit = (
        (al_len(ubnd) > 0n)
          ? (
            (al_equal(op, "l.ugt") || al_equal(op, "l.ule"))
              ? (
                al_eq(xaAirVOpTag(a0), sym("var"))
                  ? (
                    al_eq(xaAirVOpTag(a1), sym("imm-i"))
                      ? (() => {
                        const u = (ubnd.get(xaAirVOpArg1(a0)) ?? null);
                        const m = xaAirVOpArg1(a1);
                        return (al_bool((!(u === null))) && (numberp(m) && (al_bool((!f64p(m))) && al_bool((m >= u)))));
                      })()
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      );
      const i64Cmp = (
        (!al_truthy(ubHit))
          ? (
            al_truthy(xaAirOptLSrCmpAttrsOkP(attrs))
              ? (
                al_truthy(xaAirOptLCmpOpP(op))
                  ? (al_truthy(xaAirOptLDpI64OpP(a0, valtbl)) ? xaAirOptLDpI64OpP(a1, valtbl) : null)
                  : null
              )
              : null
          )
          : null
      );
      const sev0 = (
        (al_truthy(i64Cmp) &&
          ((al_len(srng) > 0n) ||
            (al_eq(xaAirVOpTag(a0), sym("imm-i")) && al_eq(xaAirVOpTag(a1), sym("imm-i")))))
          ? xaAirOptLDpEvalSrngCmp(op, a0, a1, srng)
          : null
      );
      const sev = ((!(sev0 === null)) ? sev0 : ((al_truthy(i64Cmp) && al_equal(op, "l.ult") && al_truthy(xaAirOptDpEvalRelUlt(a0, a1, ptrM1))) ? sym("true") : ((al_truthy(i64Cmp) &&
        al_equal(op, "l.ult") &&
        (al_len(srng) > 0n) &&
        al_truthy(xaAirDpUltNonnegAddP(a0, a1, srng, blocks, valtbl))) ? sym("false") : null)));
      const shl3P = (
        (al_truthy(ubHit) || (!(sev === null)))
          ? cons(shl3Bad, null)
          : xaAirOptDpCmpShl3Lazy(op, a0, a1, attrs, ptrM1, blocks, shl3Bad)
      );
      const shl3Bad1 = head(shl3P);
      const shl3Rw = tail(shl3P);
      if (al_truthy(ubHit)) {
        const truth = al_equal(op, "l.ule");
        const nins = xaAirOptLB1FoldInst(dsts, xaAirInstSrc(ins), attrs, truth);
        return xaAirOptLDpInsts(insts, al_wrap((i + 1n)), n, [lsubst, ubnd, zext32, add1, ptrM1, addM0, mapPut(cmpM, d0, cons(sym("const"), truth)), srng], gsubst, valtbl, noTcP, blocks, shl3Bad1, cons(nins, (al_truthy(chg) ? acc : xaAirOptGvnPrefix(insts, 0n, i, null))), true);
      } else if ((!(sev === null))) {
        const truth = al_eq(sev, sym("true"));
        const nins = xaAirOptLB1FoldInst(dsts, xaAirInstSrc(ins), attrs, truth);
        return xaAirOptLDpInsts(insts, al_wrap((i + 1n)), n, [lsubst, ubnd, zext32, add1, ptrM1, addM0, mapPut(cmpM, d0, cons(sym("const"), truth)), srng], gsubst, valtbl, noTcP, blocks, shl3Bad1, cons(nins, (al_truthy(chg) ? acc : xaAirOptGvnPrefix(insts, 0n, i, null))), true);
      } else if ((!(shl3Rw === null))) {
        const nins = xaAirMkInst(
          dsts,
          nth(0n, shl3Rw),
          [nth(1n, shl3Rw), nth(2n, shl3Rw)],
          facts,
          xaAirInstSrc(ins),
          null
        );
        return xaAirOptLDpInsts(insts, al_wrap((i + 1n)), n, [lsubst, ubnd, zext32, add1, ptrM1, addM0, mapPut(cmpM, d0, shl3Rw), srng], gsubst, valtbl, noTcP, blocks, shl3Bad1, cons(nins, (al_truthy(chg) ? acc : xaAirOptGvnPrefix(insts, 0n, i, null))), true);
      } else if (((al_len(add1) > 0n) &&
        (al_equal(op, "l.ge") || al_equal(op, "l.lt")) &&
        (attrs === null) &&
        al_eq(xaAirVOpTag(a1), sym("var")) &&
        add1.has(xaAirVOpArg1(a1)))) {
        const yv = (add1.get(xaAirVOpArg1(a1)) ?? null);
        const nop = (al_equal(op, "l.ge") ? "l.gt" : "l.le");
        const nins = xaAirMkInst(dsts, nop, [a0, [sym("var"), yv]], facts, xaAirInstSrc(ins), attrs);
        return xaAirOptLDpInsts(insts, al_wrap((i + 1n)), n, [lsubst, ubnd, zext32, add1, ptrM1, addM0, mapPut(cmpM, d0, [nop, a0, [sym("var"), yv]]), srng], gsubst, valtbl, noTcP, blocks, shl3Bad1, cons(nins, (al_truthy(chg) ? acc : xaAirOptGvnPrefix(insts, 0n, i, null))), true);
      } else if (al_truthy(i64Cmp)) {
        return xaAirOptLDpInsts(insts, al_wrap((i + 1n)), n, [lsubst, ubnd, zext32, add1, ptrM1, addM0, mapPut(cmpM, d0, [op, a0, a1]), srng], gsubst, valtbl, noTcP, blocks, shl3Bad1, keepAcc, subChg);
      } else {
        const st1 = (
          (al_eq(ptrM1, ptrM) && al_eq(addM0, addM) && al_eq(srng2, srng))
            ? st
            : [lsubst, ubnd, zext32, add1, ptrM1, addM0, cmpM, srng2]
        );
        return xaAirOptLDpInsts(insts, al_wrap((i + 1n)), n, st1, gsubst, valtbl, noTcP, blocks, shl3Bad1, keepAcc, subChg);
      }
    } else {
      const st1 = (
        (al_eq(ptrM1, ptrM) && al_eq(addM0, addM) && al_eq(srng2, srng))
          ? st
          : [lsubst, ubnd, zext32, add1, ptrM1, addM0, cmpM, srng2]
      );
      return xaAirOptLDpInsts(insts, al_wrap((i + 1n)), n, st1, gsubst, valtbl, noTcP, blocks, shl3Bad, keepAcc, subChg);
    }
  }
}

/** Substitutes `(var from) -> rep` inside one `blk-ref` operand's edge arguments. */
export function xaAirOptLDpSubstBref(bref: unknown, from: unknown, rep: unknown): unknown {
  if (((from === null) ||
    (!(al_eq(xaAirVOpTag(bref), sym("blk-ref")))) ||
    (xaAirVOpArg2(bref) === null))) {
    return bref;
  } else {
    const sm = mapPut(new Map(), from, rep);
    const oargs = xaAirVOpArg2(bref);
    const nargs = xaAirOptSubstOps(oargs, sm, null);
    if (al_equal(nargs, oargs)) {
      return bref;
    } else {
      return [sym("blk-ref"), xaAirVOpArg1(bref), nargs];
    }
  }
}

/**
 * Records edge-refined state for target `bref` when its target has 1 pred (binding param intervals from edge args),
 * or is a natural loop header whose sole non-backedge pred is `from-b` (seeding proven inductive IV intervals).
 */
export function xaAirOptLDpPushEdge(fromB: unknown, bref: unknown, cfg: unknown, st: unknown, inM: unknown): unknown {
  const blocks = al_at(cfg, 0n);
  const blkidx = al_at(cfg, 1n);
  const predCnt = al_at(cfg, 2n);
  const predsM = al_at(cfg, 3n);
  const idom = al_at(cfg, 4n);
  const hasHnd = al_at(cfg, 7n);
  const tname = xaAirVOpArg1(bref);
  const tid = (blkidx.get(tname) ?? null);
  const pc = ((tid === null) ? null : (predCnt.get(tid) ?? null));
  if (((!(pc === null)) &&
    (pc === 1n) &&
    (!(al_truthy(xaAirOptTagsHasP(xaAirBlkAttrs(al_vec_ref(blocks, tid)), "handler")))))) {
    const ps = xaAirBlkParams(al_vec_ref(blocks, tid));
    const ea = xaAirVOpArg2(bref);
    const st1 = (
      (pairp(ps) && pairp(ea))
        ? (() => {
          const pm1 = xaAirOptDpBindRel(ps, ea, 0n, null, tname, blocks, al_at(st, 4n), al_at(st, 4n));
          const sr1 = xaAirOptLDpBindParams(ps, ea, al_at(st, 7n), al_at(st, 7n));
          return vecSet((al_eq(pm1, al_at(st, 4n)) ? st : vecSet(st, 4n, pm1)), 7n, sr1);
        })()
        : st
    );
    return mapPut(inM, tid, st1);
  } else if (((!al_truthy(hasHnd)) &&
    (!(tid === null)) &&
    (tid > 0n) &&
    (!(al_truthy(xaAirOptTagsHasP(xaAirBlkAttrs(al_vec_ref(blocks, tid)), "handler")))) &&
    al_truthy(xaAirOptLDpLoopEntryP(fromB, tid, predsM, idom)))) {
    const pst = xaAirOptLDpPureSt(st, al_at(cfg, 9n));
    const ps = xaAirBlkParams(al_vec_ref(blocks, tid));
    const ea = xaAirVOpArg2(bref);
    const bps = xaAirOptLDpBackPreds((predsM.get(tid) ?? null), fromB, null);
    const pm1 = (
      (pairp(ps) && pairp(ea) && pairp(bps))
        ? xaAirOptDpBindRel(ps, ea, 0n, bps, tname, blocks, al_at(pst, 4n), al_at(pst, 4n))
        : al_at(pst, 4n)
    );
    const lsrng = xaAirOptLDpLoopSrng(fromB, tid, cfg, al_at(pst, 7n), al_at(pst, 6n));
    return mapPut(inM, tid, vecSet((al_eq(pm1, al_at(pst, 4n)) ? pst : vecSet(pst, 4n, pm1)), 7n, lsrng));
  } else {
    return inM;
  }
}

/** O(1) pre-check: true when `xa-air-opt-l-dp-push-edge` will consume refined edge state for `from-b -> bref`. */
// local
function xaAirOptLDpEdgeWantsP(fromB: unknown, bref: unknown, cfg: unknown): boolean {
  const tid = ((al_at(cfg, 1n)).get(xaAirVOpArg1(bref)) ?? null);
  const pc = ((tid === null) ? null : ((al_at(cfg, 2n)).get(tid) ?? null));
  return (
    al_bool((!(tid === null))) &&
    (
      al_bool((!(al_truthy(xaAirOptTagsHasP(xaAirBlkAttrs(al_vec_ref(al_at(cfg, 0n), tid)), "handler"))))) &&
      (
        (al_bool((!(pc === null))) && al_bool((pc === 1n))) ||
        (
          al_bool((!(al_truthy(al_at(cfg, 7n))))) &&
          (al_bool((tid > 0n)) && al_equal(((al_at(cfg, 4n)).get(tid) ?? null), fromB))
        )
      )
    )
  );
}

/**
 * Applies branch predicate facts to `term` (folding constant branches, substituting equalities into edge args,
 * and pushing refined states to single-entry successors). Returns `(nterm in-m1 term-chg)`.
 */
export function xaAirOptLDpTerm(fromB: unknown, term0: unknown, st: unknown, gsubst: unknown, cfg: unknown, inM: unknown): unknown {
  if ((term0 === null)) {
    return [term0, inM, null];
  } else {
    const lsubst = al_at(st, 0n);
    const srng = al_at(st, 7n);
    const valtbl = al_at(cfg, 5n);
    const rpoPos = al_at(cfg, 6n);
    const term = xaAirOptLDpSubstTerm(term0, gsubst, lsubst);
    const op = al_str(xaAirTermOp(term));
    const args = xaAirTermArgs(term);
    const tchg0 = al_bool((!(al_eq(term, term0))));
    if ((al_equal(op, "jump") && pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("blk-ref")))) {
      return [term, xaAirOptLDpPushEdge(fromB, head(args), cfg, st, inM), tchg0];
    } else if ((al_equal(op, "br") &&
      pairp(args) &&
      pairp(tail(args)) &&
      pairp(tail(tail(args))) &&
      al_eq(xaAirVOpTag(head(args)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, args)), sym("blk-ref")) &&
      al_eq(xaAirVOpTag(nth(2n, args)), sym("blk-ref")))) {
      const cn = xaAirVOpArg1(head(args));
      const cinfo = ((al_at(st, 6n)).get(cn) ?? null);
      const tref = nth(1n, args);
      const fref = nth(2n, args);
      const tn = xaAirVOpArg1(tref);
      const fn = xaAirVOpArg1(fref);
      if ((pairp(cinfo) && al_eq(head(cinfo), sym("const")))) {
        const picked = (al_truthy(tail(cinfo)) ? tref : fref);
        const nt = xaAirMkTerm("jump", [picked], xaAirTermSrc(term), xaAirTermAttrs(term));
        return [nt, xaAirOptLDpPushEdge(fromB, picked, cfg, st, inM), true];
      } else if (al_equal(tn, fn)) {
        if (al_equal(xaAirVOpArg2(tref), xaAirVOpArg2(fref))) {
          const nt = xaAirMkTerm("jump", [tref], xaAirTermSrc(term), xaAirTermAttrs(term));
          return [nt, xaAirOptLDpPushEdge(fromB, tref, cfg, st, inM), true];
        } else {
          return [term, xaAirOptLDpPushEdge(fromB, [sym("blk-ref"), tn, null], cfg, st, inM), tchg0];
        }
      } else if ((pairp(cinfo) && (al_equal(head(cinfo), "l.eq") || al_equal(head(cinfo), "l.ne")))) {
        const eqOnTrue = al_equal(head(cinfo), "l.eq");
        const ep = xaAirOptLDpEqPair(nth(1n, cinfo), nth(2n, cinfo), valtbl, rpoPos);
        const ntref = (
          (al_truthy(eqOnTrue) && (!(ep === null)))
            ? xaAirOptLDpSubstBref(tref, head(ep), tail(ep))
            : tref
        );
        const nfref = (
          ((!al_truthy(eqOnTrue)) && (!(ep === null)))
            ? xaAirOptLDpSubstBref(fref, head(ep), tail(ep))
            : fref
        );
        const nt = (
          (al_eq(ntref, tref) && al_eq(nfref, fref))
            ? term
            : xaAirMkTerm("br", [head(args), ntref, nfref], xaAirTermSrc(term), xaAirTermAttrs(term))
        );
        const wt = xaAirOptLDpEdgeWantsP(fromB, ntref, cfg);
        const wf = xaAirOptLDpEdgeWantsP(fromB, nfref, cfg);
        const pm104 = (
          ((al_truthy(wt) && al_truthy(eqOnTrue)) || (al_truthy(wf) && (!al_truthy(eqOnTrue))))
            ? xaAirOptDpSub104Edge(cinfo, al_at(st, 4n))
            : al_at(st, 4n)
        );
        const in1 = (
          (!al_truthy(wt))
            ? inM
            : (() => {
              const srT = xaAirOptLDpSrngEdgeShl(cinfo, true, valtbl, al_at(st, 4n), srng);
              const s0 = vecSet(vecSet(st, 6n, mapPut(al_at(st, 6n), cn, cons(sym("const"), true))), 7n, srT);
              const stT0 = ((al_truthy(eqOnTrue) && (!(al_eq(pm104, al_at(st, 4n))))) ? vecSet(s0, 4n, pm104) : s0);
              const stT = (
                (al_truthy(eqOnTrue) && (!(ep === null)))
                  ? vecSet(stT0, 0n, mapPut(lsubst, head(ep), tail(ep)))
                  : stT0
              );
              return xaAirOptLDpPushEdge(fromB, ntref, cfg, stT, inM);
            })()
        );
        const in2 = (
          (!al_truthy(wf))
            ? in1
            : (() => {
              const srF = xaAirOptLDpSrngEdgeShl(cinfo, null, valtbl, al_at(st, 4n), srng);
              const s0 = vecSet(vecSet(st, 6n, mapPut(al_at(st, 6n), cn, cons(sym("const"), null))), 7n, srF);
              const stF0 = (((!al_truthy(eqOnTrue)) && (!(al_eq(pm104, al_at(st, 4n))))) ? vecSet(s0, 4n, pm104) : s0);
              const stF = (
                ((!al_truthy(eqOnTrue)) && (!(ep === null)))
                  ? vecSet(stF0, 0n, mapPut(lsubst, head(ep), tail(ep)))
                  : stF0
              );
              return xaAirOptLDpPushEdge(fromB, nfref, cfg, stF, in1);
            })()
        );
        return [nt, in2, (al_truthy(tchg0) ? tchg0 : al_bool((!(al_eq(nt, term)))))];
      } else if (pairp(cinfo)) {
        const wt = xaAirOptLDpEdgeWantsP(fromB, tref, cfg);
        const wf = xaAirOptLDpEdgeWantsP(fromB, fref, cfg);
        const in1 = (
          (!al_truthy(wt))
            ? inM
            : (() => {
              const srT = xaAirOptLDpSrngEdgeShl(cinfo, true, valtbl, al_at(st, 4n), srng);
              const pmT = xaAirOptDpRelEdge(cinfo, true, al_at(st, 4n), srT);
              const ubT = (
                ((al_equal(head(cinfo), "l.ult") || al_equal(head(cinfo), "l.ule")) &&
                  al_eq(xaAirVOpTag(nth(1n, cinfo)), sym("var")) &&
                  al_eq(xaAirVOpTag(nth(2n, cinfo)), sym("imm-i")) &&
                  al_truthy(xaAirOptLDpPlainI64P(xaAirVOpArg1(nth(1n, cinfo)), valtbl)))
                  ? (() => {
                    const vn = xaAirVOpArg1(nth(1n, cinfo));
                    const k = xaAirVOpArg1(nth(2n, cinfo));
                    const u = ((al_equal(head(cinfo), "l.ult") && numberp(k) && (!f64p(k)) && (k >= 1n) && (k <= 4294967295n)) ? (k - 1n) : ((al_equal(head(cinfo), "l.ule") && numberp(k) && (!f64p(k)) && (k >= 0n) && (k <= 4294967294n)) ? k : -1n));
                    if ((u >= 0n)) {
                      return mapPut(al_at(st, 1n), vn, u);
                    } else {
                      return al_at(st, 1n);
                    }
                  })()
                  : al_at(st, 1n)
              );
              const stT = [
                al_at(st, 0n),
                ubT,
                al_at(st, 2n),
                al_at(st, 3n),
                pmT,
                al_at(st, 5n),
                mapPut(al_at(st, 6n), cn, cons(sym("const"), true)),
                srT
              ];
              return xaAirOptLDpPushEdge(fromB, tref, cfg, stT, inM);
            })()
        );
        const in2 = (
          (!al_truthy(wf))
            ? in1
            : (() => {
              const srF = xaAirOptLDpSrngEdgeShl(cinfo, null, valtbl, al_at(st, 4n), srng);
              const pmF = xaAirOptDpRelEdge(cinfo, null, al_at(st, 4n), srF);
              const stF = [
                al_at(st, 0n),
                al_at(st, 1n),
                al_at(st, 2n),
                al_at(st, 3n),
                pmF,
                al_at(st, 5n),
                mapPut(al_at(st, 6n), cn, cons(sym("const"), null)),
                srF
              ];
              return xaAirOptLDpPushEdge(fromB, fref, cfg, stF, in1);
            })()
        );
        return [term, in2, tchg0];
      } else {
        const in1 = (
          (!(al_truthy(xaAirOptLDpEdgeWantsP(fromB, tref, cfg))))
            ? inM
            : xaAirOptLDpPushEdge(fromB, tref, cfg, vecSet(st, 6n, mapPut(al_at(st, 6n), cn, cons(sym("const"), true))), inM)
        );
        const in2 = (
          (!(al_truthy(xaAirOptLDpEdgeWantsP(fromB, fref, cfg))))
            ? in1
            : xaAirOptLDpPushEdge(fromB, fref, cfg, vecSet(st, 6n, mapPut(al_at(st, 6n), cn, cons(sym("const"), null))), in1)
        );
        return [term, in2, tchg0];
      }
    } else {
      return [term, inM, tchg0];
    }
  }
}

/** RPO block walk for `xa-air-opt-l-dom-prop-fn` with dominator-tree (`idom`) pure-fact inheritance & lazy `shl3-bad`. */
export function xaAirOptLDpRpo(rpo: unknown, cfg: unknown, inM: unknown, exitM: unknown, pureM: unknown, gsubst: unknown, edits: unknown, cfgChg: unknown, shl3Bad: unknown): unknown {
  if ((rpo === null)) {
    return [edits, cfgChg];
  } else {
    const b = head(rpo);
    const blocks = al_at(cfg, 0n);
    const idom = al_at(cfg, 4n);
    const valtbl = al_at(cfg, 5n);
    const noTcP = al_at(cfg, 8n);
    const blk = al_vec_ref(blocks, b);
    const st00 = (inM.get(b) ?? null);
    const id0 = (
      ((st00 === null) &&
        (b > 0n) &&
        (!(al_truthy(al_at(cfg, 7n)))) &&
        (!(al_truthy(xaAirOptTagsHasP(xaAirBlkAttrs(blk), "handler")))))
        ? (idom.get(b) ?? null)
        : null
    );
    const pst = ((id0 === null) ? null : (exitM.get(id0) ?? null));
    const stP0 = ((pst === null) ? null : (pureM.get(id0) ?? null));
    const stP = (((pst === null) || (!(stP0 === null))) ? stP0 : xaAirOptLDpPureSt(pst, al_at(cfg, 9n)));
    const pureM1 = (((!(pst === null)) && (stP0 === null)) ? mapPut(pureM, id0, stP) : pureM);
    const st0 = ((!(st00 === null)) ? st00 : ((!(stP === null)) ? (() => {
      const bps = xaAirBlkParams(blk);
      const ps = ((bps === null) ? null : ((al_at(cfg, 3n)).get(b) ?? null));
      const pc = ((ps === null) ? null : ((al_at(cfg, 2n)).get(b) ?? null));
      const pm1 = (
        (pairp(bps) && pairp(ps) && (!(pc === null)) && (pc === xaListLen(ps)))
          ? xaAirOptDpJoinRefs(bps, 0n, ps, xaAirBlkName(blk), blocks, exitM, al_at(stP, 4n), al_at(stP, 5n))
          : al_at(stP, 4n)
      );
      if (al_eq(pm1, al_at(stP, 4n))) {
        return stP;
      } else {
        return vecSet(stP, 4n, pm1);
      }
    })() : xaAirOptLDpEmptySt()));
    const insts = xaAirBlkInsts(blk);
    const ir = xaAirOptLDpInsts(insts, 0n, al_len(insts), st0, gsubst, valtbl, noTcP, blocks, shl3Bad, null, null);
    const st1 = nth(1n, ir);
    const gsubst1 = nth(2n, ir);
    const tr = xaAirOptLDpTerm(b, xaAirBlkTerm(blk), st1, gsubst1, cfg, inM);
    const bchg = al_or(nth(3n, ir), () => nth(2n, tr));
    const nt = nth(0n, tr);
    const fc = (
      al_bool((!(xaAirBlkTerm(blk) === null))) &&
      al_bool((!(al_equal(al_str(xaAirTermOp(xaAirBlkTerm(blk))), al_str(xaAirTermOp(nt))))))
    );
    const nedits = (
      al_truthy(bchg)
        ? mapPut(edits, b, xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), nth(0n, ir), nt, xaAirBlkAttrs(blk)))
        : edits
    );
    return xaAirOptLDpRpo(tail(rpo), cfg, nth(1n, tr), mapPut(exitM, b, st1), pureM1, gsubst1, nedits, (al_truthy(cfgChg) ? cfgChg : fc), nth(4n, ir));
  }
}

/** AIR-L dominating predicated value propagation, signed/unsigned interval folding, and pure CSE with optional `rel-seed`. */
export function xaAirOptLDomPropCoreRel(fn: unknown, relSeed: unknown): unknown {
  const attrs = xaAirFnAttrs(fn);
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  if (((nb === 0n) ||
    ((nb === 1n) && (al_len(xaAirBlkInsts(al_vec_ref(blocks, 0n))) < 2n)) ||
    (!(al_truthy(xaAirVHasAttrP(attrs, "loop-opt")) ||
      al_truthy(xaAirVHasAttrP(attrs, "no-tc")) ||
      al_truthy(xaAirVHasAttrP(attrs, "noguard")))))) {
    return fn;
  } else {
    const blkidx = xaAirFnBlkidx(fn);
    const valtbl = xaAirFnValtbl(fn);
    const hasHnd = ((nb <= 1n) ? null : xaAirOptHasHandlerP(blocks, 0n, nb));
    const pri = ((nb <= 1n) ? [new Map(), [0n], mapPut(new Map(), 0n, 0n)] : xaAirOptBlksPri(blocks, blkidx));
    const predsM = nth(0n, pri);
    const rpo = nth(1n, pri);
    const idom = nth(2n, pri);
    const rpoPos = xaAirOptBuildRpoNum(rpo, 0n, new Map());
    const predCnt = xaAirOptLDpPredCounts(blocks, 0n, nb, blkidx, new Map());
    const noTcP = xaAirVHasAttrP(attrs, "no-tc");
    const nogcNotcP = (al_truthy(noTcP) ? xaAirOptLDpFnNogcP(blocks, 0n, nb) : null);
    const cfg = [blocks, blkidx, predCnt, predsM, idom, valtbl, rpoPos, hasHnd, noTcP, nogcNotcP];
    const in0 = (
      (relSeed === null)
        ? new Map()
        : mapPut(new Map(), 0n, vecSet(xaAirOptLDpEmptySt(), 4n, relSeed))
    );
    const res = xaAirOptLDpRpo(rpo, cfg, in0, new Map(), new Map(), new Map(), new Map(), null, sym("unset"));
    const edits = nth(0n, res);
    if ((al_len(edits) === 0n)) {
      return fn;
    } else {
      const nfn = xaAirOptRebuildFnBi(fn, xaAirOptHMergeBlks(blocks, 0n, nb, edits, null), blkidx);
      if (al_truthy(nth(1n, res))) {
        return xaAirOptLCfgDce(nfn);
      } else {
        return nfn;
      }
    }
  }
}

/** AIR-L dominating predicated value propagation, signed/unsigned interval folding, and pure CSE (`-O2`/`no-tc`/`noguard`). */
export function xaAirOptLDomPropCore(fn: unknown): unknown {
  return xaAirOptLDomPropCoreRel(fn, null);
}

/** (Wrapped entry point: runs normalized-index domination right after `xa-air-opt-l-dom-prop-core`.) */
export function xaAirOptLDomPropFn(fn: unknown): unknown {
  return xaAirOptLNormIdxFn(xaAirOptLDomPropCore(fn));
}

/**
 * True when integer operand `y` has proven 3 trailing zero bits (multiple of 8: `l.val.bits` of a proven `(fix)` val,
 * `l.shl` by >= 3, or `l.and` with a mask divisible by 8).
 */
export function xaAirOptTag0I64P(y: unknown, fx_2: unknown): unknown {
  if ((!al_truthy(xaAirOptLicmVarP(y)))) {
    return null;
  } else {
    const op = xaAirOptLoopDefOp(y, fx_2);
    const as = xaAirOptLoopDefArgs(y, fx_2);
    const n = xaListLen(as);
    if ((al_equal(op, "l.val.bits") && (n === 1n) && al_truthy(xaAirOptLicmVarP(nth(0n, as))))) {
      return xaAirOptTagsHasP(xaAirOptLicmFactsOf(nth(1n, nth(0n, as)), al_vec_ref(fx_2, 2n)), "fix");
    } else if ((al_equal(op, "l.shl") && (n === 2n))) {
      const k = xaAirOptLoopImm(nth(1n, as));
      return (numberp(k) && (al_bool((k >= 3n)) && al_bool((k <= 60n))));
    } else if ((al_equal(op, "l.and") && (n === 2n))) {
      const k1 = xaAirOptLoopImm(nth(1n, as));
      const k0 = xaAirOptLoopImm(nth(0n, as));
      return (
        (numberp(k1) && al_bool((al_mod(k1, 8n) === 0n))) ||
        (numberp(k0) && al_bool((al_mod(k0, 8n) === 0n)))
      );
    } else {
      return null;
    }
  }
}

/** Exact low 20 bits of integer `m` (fixnum or BigInt) in `[0, 1048576)` for two's-complement bit-disjointness checks. */
export function xaAirOptLow20(m: unknown): unknown {
  const r = al_mod(m, 1048576n);
  if ((r < 0n)) {
    return (r + 1048576n);
  } else {
    return r;
  }
}

/**
 * True when integer operand `x` has proven 0 bits wherever non-negative constant `c` (< 2^20) has 1 bits
 * (`x = l.shl y s` with `c < 2^(s + (3 if y is multiple of 8))`, or `x = l.and _ m` with `(m & c) == 0`),
 * so `(l.or x c) === (l.add x c)` with zero carry or overflow.
 */
export function xaAirOptOrDisjointP(x: unknown, c: unknown, fx_2: unknown): unknown {
  if (((!numberp(c)) || (c < 0n) || (c >= 1048576n) || (!al_truthy(xaAirOptLicmVarP(x))))) {
    return null;
  } else {
    const op = xaAirOptLoopDefOp(x, fx_2);
    const args = xaAirOptLoopDefArgs(x, fx_2);
    const n = xaListLen(args);
    const k1 = ((n === 2n) ? xaAirOptLoopImm(nth(1n, args)) : null);
    const k0 = ((n === 2n) ? xaAirOptLoopImm(nth(0n, args)) : null);
    if ((al_equal(op, "l.shl") && numberp(k1) && (k1 >= 1n) && (k1 <= 20n))) {
      const extra = (al_truthy(xaAirOptTag0I64P(nth(0n, args), fx_2)) ? 3n : 0n);
      const tz = al_wrap((k1 + extra));
      return al_bool((c < al_wrap((1n << (((tz > 20n) ? 20n : tz) & 63n)))));
    } else if ((al_equal(op, "l.and") && numberp(k1))) {
      return al_bool(((xaAirOptLow20(k1) & c) === 0n));
    } else if ((al_equal(op, "l.and") && numberp(k0))) {
      return al_bool(((xaAirOptLow20(k0) & c) === 0n));
    } else {
      return null;
    }
  }
}

/** True when terminator `term` is a direct `tailcall` targeting a candidate in `cands` other than `caller-nm`. */
export function xaAirIpaFixTermSiteP(term: unknown, cands: unknown, callerNm: unknown): unknown {
  return (
    (!(term === null))
      ? (
        al_equal(al_str(xaAirTermOp(term)), "tailcall")
          ? (() => {
            const targs = xaAirTermArgs(term);
            return (
              pairp(targs)
                ? (
                  al_eq(xaAirVOpTag(head(targs)), sym("imm-sym"))
                    ? (() => {
                      const cn = al_str(xaAirVOpArg1(head(targs)));
                      return (al_bool((!(al_equal(cn, callerNm)))) && al_bool(cands.has(cn)));
                    })()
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

/** Rewrite an eligible direct `tailcall` terminator to target its `"fix"`-specialized clone; returns `(list nterm nst chg)`. */
export function xaAirIpaFixRwTerm(term: unknown, callerNm: unknown, blks: unknown, vt: unknown, incM: unknown, cands: unknown, st: unknown): unknown {
  if (((term === null) || (!(al_equal(al_str(xaAirTermOp(term)), "tailcall"))))) {
    return [term, st, null];
  } else {
    const args = xaAirTermArgs(term);
    const attrs = xaAirTermAttrs(term);
    const cn = (
      (pairp(args) &&
        al_eq(xaAirVOpTag(head(args)), sym("imm-sym")) &&
        (!(al_truthy(xaAirVHasAttrP(attrs, "noinline")))) &&
        (!(al_truthy(xaAirVHasAttrP(attrs, "ret-guard")))) &&
        (!(al_truthy(xaAirVHasAttrP(attrs, "unique")))))
        ? al_str(xaAirVOpArg1(head(args)))
        : null
    );
    const ent = (((cn === null) || al_equal(cn, callerNm)) ? null : (cands.get(cn) ?? null));
    if (((!(ent === null)) &&
      (xaListLen(tail(args)) === xaListLen(xaAirFnParams(head(ent)))) &&
      al_truthy(xaAirIpaFixArgsOkP(tail(args), 0n, tail(ent), blks, vt, incM)))) {
      const clM = nth(0n, st);
      const fm = nth(1n, st);
      const clones = nth(2n, st);
      const cnt = nth(3n, st);
      const existing = (clM.get(cn) ?? null);
      if ((!(existing === null))) {
        return [
          xaAirMkTerm("tailcall", cons([sym("imm-sym"), existing], tail(args)), xaAirTermSrc(term), attrs),
          st,
          true
        ];
      } else if ((cnt >= 64n)) {
        return [term, st, null];
      } else {
        const newNm = xaAirIpaFixFreshName(cn, 0n, fm);
        const cfn = xaAirIpaFixMakeClone(head(ent), tail(ent), newNm);
        const nst = [mapPut(clM, cn, newNm), mapPut(fm, newNm, cfn), cons(cfn, clones), al_wrap((cnt + 1n))];
        return [
          xaAirMkTerm("tailcall", cons([sym("imm-sym"), newNm], tail(args)), xaAirTermSrc(term), attrs),
          nst,
          true
        ];
      }
    } else {
      return [term, st, null];
    }
  }
}

/** Validate blocks `b..nb-1` of a small acyclic mutual-tailcall trampoline `B`, collecting non-self tailcall targets. */
// local
function xaAirOptMtcBlksOk(blocks: readonly unknown[], b: bigint, nb: bigint, valtbl: unknown, blkidx: unknown, dk: unknown, cname: unknown, ni: bigint, tcs: unknown): unknown {
  if ((b >= nb)) {
    if (pairp(tcs)) {
      return cons(ni, tcs);
    } else {
      return null;
    }
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const k = al_len(insts);
    const ni1 = al_wrap((ni + k));
    const tm = xaAirBlkTerm(blk);
    const top = ((tm === null) ? "" : xaAirOptLicmOpstr(xaAirTermOp(tm)));
    const tas = ((tm === null) ? null : xaAirTermArgs(tm));
    const tcP = (
      (al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) &&
      (
        pairp(tas) &&
        (
          al_eq(xaAirVOpTag(head(tas)), sym("imm-sym")) &&
          al_bool((!(al_equal(al_str(xaAirVOpArg1(head(tas))), cname))))
        )
      )
    );
    const tmOk = (
      (!(tm === null))
        ? (
          al_truthy(xaAirOptHInlineDataOkP(tas, dk))
            ? (
              al_truthy(xaAirOptHInlineTermRefsValidP(tas, blkidx))
                ? (
                  (xaAirTermAttrs(tm) === null)
                    ? (
                      al_equal(top, "jump")
                        ? true
                        : (
                          al_equal(top, "br")
                            ? true
                            : (
                              al_equal(top, "switch")
                                ? true
                                : al_or(
                                  xaAirOptNonuserTrapP(top, tas),
                                  () => (
                                    al_truthy(tcP)
                                      ? tcP
                                      : (al_equal(top, "ret") ? ((xaListLen(tas) === 1n) ? xaAirOptLicmVarP(head(tas)) : null) : null)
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
    if (((ni1 <= 16n) &&
      al_truthy(tmOk) &&
      (!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")))) &&
      al_truthy(xaAirOptHInlineParamsOkP(xaAirBlkParams(blk), valtbl)) &&
      al_truthy(xaAirOptLlParamsOkP(xaAirBlkParams(blk))) &&
      al_truthy(xaAirOptLlInstsOkP(insts, 0n, k, valtbl, dk, cname, true)))) {
      return xaAirOptMtcBlksOk(blocks, al_wrap((b + 1n)), nb, valtbl, blkidx, dk, cname, ni1, (al_truthy(tcP) ? cons(cons(b, al_str(xaAirVOpArg1(head(tas)))), tcs) : tcs));
    } else {
      return null;
    }
  }
}

/** Collect small acyclic pure mutual-tailcall trampoline candidates `B -> (fn . tc-list)` (`<= 4` blocks, `<= 16` insts). */
// local
function xaAirOptMtcCands(fns: unknown, dk: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return acc;
  } else {
    const fn = head(fns);
    const nm = xaAirFnName(fn);
    const attrs = xaAirFnAttrs(fn);
    const blocks = xaAirFnBlocks(fn);
    const nb = al_len(blocks);
    const sizeP = al_or(xaAirVHasAttrP(attrs, "opt-size"), () => xaAirVHasAttrP(attrs, "wasm-compact"));
    const ok0 = (
      (!al_truthy(sizeP))
        ? (
          al_truthy(xaAirOptLicmTagP(attrs, "loop-opt"))
            ? (
              (!(al_truthy(xaAirVHasAttrP(attrs, "wproof-body"))))
                ? (
                  (!(al_truthy(xaAirVHasAttrP(attrs, "entry"))))
                    ? (
                      (!(al_truthy(xaAirVHasAttrP(attrs, "ffi-export"))))
                        ? (
                          (!al_truthy(xaAirOptHInlineFnForbiddenAttrP(fn)))
                            ? (
                              al_equal(xaAirFnCaps(fn), 0n)
                                ? (
                                  (nb >= 2n)
                                    ? (
                                      (nb <= 4n)
                                        ? (
                                          (xaListLen(xaAirBlkParams(al_vec_ref(blocks, 0n))) === xaListLen(xaAirFnParams(fn)))
                                            ? xaAirOptHInlineAcyclicP(blocks, xaAirFnBlkidx(fn))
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
    const r = (
      al_truthy(ok0)
        ? xaAirOptMtcBlksOk(blocks, 0n, nb, xaAirFnValtbl(fn), xaAirFnBlkidx(fn), dk, nm, 0n, null)
        : null
    );
    return xaAirOptMtcCands(tail(fns), dk, ((r === null) ? acc : mapPut(acc, nm, cons(fn, tail(r)))));
  }
}

/** True when every `tailcall (sym caller-nm)` in `bfn` covers `caller`'s entry param types/facts, and at least one exists. */
// local
function xaAirOptMtcBackOkP(tcs: unknown, callerNm: unknown, callerParams: unknown, bblocks: unknown, bvt: unknown, hit: unknown): unknown {
  if ((tcs === null)) {
    return hit;
  } else {
    const e = head(tcs);
    if (al_equal(tail(e), callerNm)) {
      const tas = xaAirTermArgs(xaAirBlkTerm(al_vec_ref(bblocks, head(e))));
      if (al_truthy(xaAirOptLlArgsOkP(tail(tas), callerParams, bvt, bblocks))) {
        return xaAirOptMtcBackOkP(tail(tcs), callerNm, callerParams, bblocks, bvt, true);
      } else {
        return null;
      }
    } else {
      return xaAirOptMtcBackOkP(tail(tcs), callerNm, callerParams, bblocks, bvt, hit);
    }
  }
}

/** Clone trampoline `B`'s blocks `b..nb-1`, rewriting `tailcall (sym caller-nm)` into `jump (hdr-nm args...)`. */
// local
function xaAirOptMtcCloneBlks(cblocks: readonly unknown[], b: bigint, nb: bigint, vren: unknown, bren: unknown, callerNm: unknown, hdrNm: unknown, callerParams: unknown, pfx: unknown, callSrc: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return reverse(acc);
  } else {
    const blk = al_vec_ref(cblocks, b);
    const tm = xaAirBlkTerm(blk);
    const top = xaAirOptLicmOpstr(xaAirTermOp(tm));
    const tas = xaAirTermArgs(tm);
    const tsrc = (() => {
      const s = xaAirTermSrc(tm);
      if ((s === null)) {
        return callSrc;
      } else {
        return s;
      }
    })();
    const insts0 = xaAirOptBwRenInsts(xaAirBlkInsts(blk), 0n, vren, bren, null);
    const backP = (
      (al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) &&
      (
        pairp(tas) &&
        (
          al_eq(xaAirVOpTag(head(tas)), sym("imm-sym")) &&
          al_equal(al_str(xaAirVOpArg1(head(tas))), callerNm)
        )
      )
    );
    if (al_truthy(backP)) {
      const rargs = xaAirOptBwRenOps(tail(tas), vren, bren, null);
      const pa = xaAirOptLlPrepArgs(rargs, callerParams, (pfx + ("b" + al_str(b))), 0n, tsrc, null, null);
      const insts1 = (
        (tail(pa) === null)
          ? insts0
          : xaAirOptLicmVecAppend(insts0, 0n, al_len(insts0), tail(pa), null)
      );
      const ntm = xaAirMkTerm("jump", [[sym("blk-ref"), hdrNm, head(pa)]], tsrc, null);
      const nblk = xaAirMkBlk(
        -1n,
        (bren.get(xaAirBlkName(blk)) ?? null),
        xaAirOptBwRenDefs(xaAirBlkParams(blk), vren, null),
        insts1,
        ntm,
        xaAirBlkAttrs(blk)
      );
      return xaAirOptMtcCloneBlks(cblocks, al_wrap((b + 1n)), nb, vren, bren, callerNm, hdrNm, callerParams, pfx, callSrc, cons(nblk, acc));
    } else {
      const ntm = xaAirOptBwRenTerm(tm, vren, bren, "", null);
      const nblk = xaAirMkBlk(
        -1n,
        (bren.get(xaAirBlkName(blk)) ?? null),
        xaAirOptBwRenDefs(xaAirBlkParams(blk), vren, null),
        insts0,
        ntm,
        xaAirBlkAttrs(blk)
      );
      return xaAirOptMtcCloneBlks(cblocks, al_wrap((b + 1n)), nb, vren, bren, callerNm, hdrNm, callerParams, pfx, callSrc, cons(nblk, acc));
    }
  }
}

/** Find first block in `A` ending in `tailcall (sym B)` whose partner `B` in `cands` tail-calls back to `A`. */
// local
function xaAirOptMtcFindSite(b: bigint, nb: bigint, anm: unknown, arets: unknown, aparams: unknown, blocks: readonly unknown[], vt: unknown, cands: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const blk = al_vec_ref(blocks, b);
    const tm = xaAirBlkTerm(blk);
    const top = (((tm === null) || (!(xaAirTermAttrs(tm) === null))) ? "" : xaAirOptLicmOpstr(xaAirTermOp(tm)));
    const tas = ((tm === null) ? null : xaAirTermArgs(tm));
    if (((al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) &&
      pairp(tas) &&
      al_eq(xaAirVOpTag(head(tas)), sym("imm-sym")))) {
      const bnm = al_str(xaAirVOpArg1(head(tas)));
      const ent = (al_equal(bnm, anm) ? null : (cands.get(bnm) ?? null));
      const bfn = ((ent === null) ? null : head(ent));
      if (((!(bfn === null)) &&
        al_equal(arets, xaAirFnRets(bfn)) &&
        (al_wrap((nb + al_len(xaAirFnBlocks(bfn)))) <= 160n) &&
        al_truthy(xaAirOptLlArgsOkP(tail(tas), xaAirFnParams(bfn), vt, blocks)) &&
        al_truthy(xaAirOptMtcBackOkP(tail(ent), anm, aparams, xaAirFnBlocks(bfn), xaAirFnValtbl(bfn), null)))) {
        return cons(b, bfn);
      } else {
        return xaAirOptMtcFindSite(al_wrap((b + 1n)), nb, anm, arets, aparams, blocks, vt, cands);
      }
    } else {
      return xaAirOptMtcFindSite(al_wrap((b + 1n)), nb, anm, arets, aparams, blocks, vt, cands);
    }
  }
}

/** Fuse mutual-tailcall trampoline `bfn` into `fn` at block `b`, prepending a parameter-preserving entry preheader. */
// local
function xaAirOptMtcApply(fn: unknown, b: bigint, bfn: unknown): unknown {
  const blocks0 = xaAirFnBlocks(fn);
  const nb0 = al_len(blocks0);
  const fnPre = xaAirOptRebuildFn(
    fn,
    xaAirListToVec(
      xaAirOptLicmEntryPre(
        xaAirOptLicmVecToList(blocks0, al_wrap((nb0 - 1n)), null),
        null,
        xaAirFnBlkidx(fn),
        xaAirFnValtbl(fn)
      )
    )
  );
  const blocks = xaAirFnBlocks(fnPre);
  const nb = al_len(blocks);
  const b1 = al_wrap((b + 1n));
  const hdrNm = xaAirBlkName(al_vec_ref(blocks, 1n));
  const pfx = xaAirOptLlPickPfx(0n, xaAirFnBlkidx(fnPre), xaAirFnValtbl(fnPre));
  const blk = al_vec_ref(blocks, b1);
  const insts = xaAirBlkInsts(blk);
  const tm = xaAirBlkTerm(blk);
  const tsrc = xaAirTermSrc(tm);
  const cblocks = xaAirFnBlocks(bfn);
  const cnb = al_len(cblocks);
  const rm = xaAirOptLlRenMaps(cblocks, 0n, cnb, pfx, new Map(), new Map());
  const vren = head(rm);
  const bren = tail(rm);
  const centry = (bren.get(xaAirBlkName(al_vec_ref(cblocks, 0n))) ?? null);
  const pa = xaAirOptLlPrepArgs(tail(xaAirTermArgs(tm)), xaAirFnParams(bfn), pfx, 0n, tsrc, null, null);
  const ninsts = ((tail(pa) === null) ? insts : xaAirOptLicmVecAppend(insts, 0n, al_len(insts), tail(pa), null));
  const ntm = xaAirMkTerm("jump", [[sym("blk-ref"), centry, head(pa)]], tsrc, null);
  const nblk = xaAirMkBlk(-1n, xaAirBlkName(blk), xaAirBlkParams(blk), ninsts, ntm, xaAirBlkAttrs(blk));
  const cblks = xaAirOptMtcCloneBlks(cblocks, 0n, cnb, vren, bren, xaAirFnName(fn), hdrNm, xaAirFnParams(fn), pfx, tsrc, null);
  return xaAirOptLlMergeEff(
    xaAirOptRebuildFn(fnPre, xaAirOptLlSpliceBlks(blocks, 0n, nb, b1, nblk, cblks, null)),
    bfn
  );
}

/** Fuse mutual-tailcall trampolines into pure `-O2` callers across `fns`. */
// local
function xaAirOptMtcMapFns(fns: unknown, cands: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    const fn = head(fns);
    const attrs = xaAirFnAttrs(fn);
    const blocks = xaAirFnBlocks(fn);
    const nb = al_len(blocks);
    const sizeP = al_or(xaAirVHasAttrP(attrs, "opt-size"), () => xaAirVHasAttrP(attrs, "wasm-compact"));
    const hit = (
      ((!al_truthy(sizeP)) &&
        al_truthy(xaAirOptLicmTagP(attrs, "loop-opt")) &&
        al_equal(xaAirFnCaps(fn), 0n) &&
        (!(al_truthy(xaAirVHasAttrP(attrs, "wproof-body")))) &&
        (!(al_truthy(xaAirOptHasHandlerP(blocks, 0n, nb)))) &&
        (xaListLen(xaAirBlkParams(al_vec_ref(blocks, 0n))) === xaListLen(xaAirFnParams(fn))))
        ? xaAirOptMtcFindSite(0n, nb, xaAirFnName(fn), xaAirFnRets(fn), xaAirFnParams(fn), blocks, xaAirFnValtbl(fn), cands)
        : null
    );
    return xaAirOptMtcMapFns(tail(fns), cands, cons(((hit === null) ? fn : xaAirOptMtcApply(fn, head(hit), tail(hit))), acc));
  }
}

/** Fuse small acyclic mutual-tailcall trampolines (`outer <-> inner`) into single nested self-loops. */
export function xaAirOptHFuseMutualTcFns(fns: unknown, dataKinds: unknown): unknown {
  const dk = mapPut(mapPut(dataKinds, sym("trap-ok"), true), sym("rt-ok"), true);
  const cands = xaAirOptMtcCands(fns, dk, new Map());
  if ((al_len(cands) === 0n)) {
    return fns;
  } else {
    return xaAirOptMtcMapFns(fns, cands, null);
  }
}

/** True when string `s` contains substring `"_lf"` (marking a BCE-versioned fast loop block). */
// local
function xaAirLvFsHasLfP(s: unknown, i: bigint, n: bigint): unknown {
  if ((al_wrap((i + 3n)) > n)) {
    return null;
  } else if (((al_at(s, i) === 95n) &&
    (al_at(s, al_wrap((i + 1n))) === 108n) &&
    (al_at(s, al_wrap((i + 2n))) === 102n))) {
    return true;
  } else {
    return xaAirLvFsHasLfP(s, al_wrap((i + 1n)), n);
  }
}

/** Map scalar `f64` AIR-L op name to its `(vec f64 2)` vector op name, or nil if unsupported. */
// local
function xaAirLvFsVop(op: unknown): unknown {
  if (al_equal(op, "l.fadd")) {
    return "v.add";
  } else if (al_equal(op, "l.fsub")) {
    return "v.sub";
  } else if (al_equal(op, "l.fmul")) {
    return "v.mul";
  } else if (al_equal(op, "l.fdiv")) {
    return "v.div";
  } else if (al_equal(op, "l.fmin")) {
    return "v.min";
  } else if (al_equal(op, "l.fmax")) {
    return "v.max";
  } else if (al_equal(op, "l.fsqrt")) {
    return "v.sqrt";
  } else {
    return null;
  }
}

/** Return `(idx . param-name)` if variable `vnm` is in parameter list `ps[i..]`, else nil. */
// local
function xaAirLvFsPidx(ps: unknown, vnm: unknown, i: bigint): unknown {
  if ((ps === null)) {
    return null;
  } else if (al_equal(xaAirVParamName(head(ps)), vnm)) {
    return i;
  } else {
    return xaAirLvFsPidx(tail(ps), vnm, al_wrap((i + 1n)));
  }
}

/** True when every remaining header param `ps[i..]` matches the exact var in `sargs[i..]` (loop-invariant). */
// local
function xaAirLvFsInvsOkP(ps: unknown, sargs: unknown): unknown {
  if (((ps === null) && (sargs === null))) {
    return true;
  } else if (((ps === null) || (sargs === null))) {
    return null;
  } else if ((al_eq(xaAirVOpTag(head(sargs)), sym("var")) &&
    al_equal(xaAirVOpArg1(head(sargs)), xaAirVParamName(head(ps))))) {
    return xaAirLvFsInvsOkP(tail(ps), tail(sargs));
  } else {
    return null;
  }
}

/** Record variable `vnm` in `invs` (if not in `bdefs`/`hset` and typed `f64`), returning updated `(invs . inv-ord)` or nil. */
// local
function xaAirLvFsCheckF64(opnd: unknown, bdefs: unknown, hset: unknown, vt: unknown, invs: unknown, invOrd: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(opnd), sym("var"))))) {
    return null;
  } else {
    const nm = xaAirVOpArg1(opnd);
    if ((!((bdefs.get(nm) ?? null) === null))) {
      return cons(invs, invOrd);
    } else if ((!((hset.get(nm) ?? null) === null))) {
      return null;
    } else if ((!(al_equal(al_str(xaAirVOpType(opnd, vt)), "f64")))) {
      return null;
    } else if ((!((invs.get(nm) ?? null) === null))) {
      return cons(invs, invOrd);
    } else {
      return cons(mapPut(invs, nm, true), cons(nm, invOrd));
    }
  }
}

/**
 * Validate `body` instructions `i..n-1` as a pure unit-stride `f64` search DAG ending in `l.fcmp` (`olt`/`ogt`/`oeq`).
 * Returns `(list inv-ord cmp-dst cmp-pred cmp-a cmp-b)` or nil.
 */
// local
function xaAirLvFsScanBody(insts: readonly unknown[], i: bigint, n: bigint, ivBits: unknown, bdefs: unknown, vt: unknown, hset: unknown, invs: unknown, invOrd: unknown, nlds: bigint): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    if (((ds === null) || pairp(tail(ds)))) {
      return null;
    } else {
      const dn = xaAirVDstName(head(ds));
      const dt = al_str(xaAirVParamType(head(ds)));
      if ((i === al_wrap((n - 1n)))) {
        if ((al_equal(op, "l.fcmp") &&
          (nlds >= 1n) &&
          (xaListLen(as) === 3n) &&
          al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-sym")))) {
          const pr = al_str(xaAirVOpArg1(nth(0n, as)));
          const r1 = (
            (al_equal(pr, "olt") || al_equal(pr, "ogt") || al_equal(pr, "oeq"))
              ? xaAirLvFsCheckF64(nth(1n, as), bdefs, hset, vt, invs, invOrd)
              : null
          );
          const r2 = ((r1 === null) ? null : xaAirLvFsCheckF64(nth(2n, as), bdefs, hset, vt, head(r1), tail(r1)));
          if ((r2 === null)) {
            return null;
          } else {
            return [reverse(tail(r2)), dn, pr, nth(1n, as), nth(2n, as)];
          }
        } else {
          return null;
        }
      } else if ((al_equal(op, "l.loadx") &&
        al_equal(dt, "f64") &&
        (xaListLen(as) === 5n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
        al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "f64") &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
        ((hset.get(xaAirVOpArg1(nth(1n, as))) ?? null) === null) &&
        ((bdefs.get(xaAirVOpArg1(nth(1n, as))) ?? null) === null) &&
        al_eq(xaAirVOpTag(nth(2n, as)), sym("var")) &&
        al_equal(xaAirVOpArg1(nth(2n, as)), ivBits) &&
        al_eq(xaAirVOpTag(nth(3n, as)), sym("imm-i")) &&
        al_equal(xaAirVOpArg1(nth(3n, as)), 1n) &&
        al_eq(xaAirVOpTag(nth(4n, as)), sym("imm-i")) &&
        al_equal(xaAirVOpArg1(nth(4n, as)), 11n))) {
        return xaAirLvFsScanBody(insts, al_wrap((i + 1n)), n, ivBits, mapPut(bdefs, dn, true), vt, hset, invs, invOrd, al_wrap((nlds + 1n)));
      } else if ((al_equal(dt, "f64") && (!(xaAirLvFsVop(op) === null)))) {
        const r1 = (pairp(as) ? xaAirLvFsCheckF64(nth(0n, as), bdefs, hset, vt, invs, invOrd) : null);
        const r2 = ((r1 === null) ? null : (al_equal(op, "l.fsqrt") ? ((tail(as) === null) ? r1 : null) : ((pairp(tail(as)) && (tail(tail(as)) === null)) ? xaAirLvFsCheckF64(nth(1n, as), bdefs, hset, vt, head(r1), tail(r1)) : null)));
        if ((r2 === null)) {
          return null;
        } else {
          return xaAirLvFsScanBody(insts, al_wrap((i + 1n)), n, ivBits, mapPut(bdefs, dn, true), vt, hset, head(r2), tail(r2), nlds);
        }
      } else {
        return null;
      }
    }
  }
}

/** Count all blocks `b..nb-1` whose terminator references block name `tgt` (excluding `skip-bi`); return `(cnt . last-bi)`. */
// local
function xaAirLvFsFindPreds(blocks: readonly unknown[], b: bigint, nb: bigint, tgt: unknown, skipBi: bigint, cnt: bigint, last: bigint): unknown {
  if ((b >= nb)) {
    return cons(cnt, last);
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blocks, b));
    const hit = (
      (!(b === skipBi))
        ? ((!(tm === null)) ? xaAirPwfNamesBlkP(xaAirTermArgs(tm), tgt) : null)
        : null
    );
    return xaAirLvFsFindPreds(blocks, al_wrap((b + 1n)), nb, tgt, skipBi, (al_truthy(hit) ? al_wrap((cnt + 1n)) : cnt), (al_truthy(hit) ? b : last));
  }
}

/** Validate step block `sblk`: `add iv-bits 8; fix.word -> jump (hdr v_next invs...)`. */
// local
function xaAirLvFsStepOkP(sblk: unknown, hdrNm: unknown, hps: unknown, ivBits: unknown): unknown {
  const sis = xaAirBlkInsts(sblk);
  const stm = xaAirBlkTerm(sblk);
  if ((pairp(xaAirBlkParams(sblk)) ||
    (!(al_len(sis) === 2n)) ||
    (stm === null) ||
    (!(al_equal(al_str(xaAirTermOp(stm)), "jump"))))) {
    return null;
  } else {
    const i0 = al_vec_ref(sis, 0n);
    const i1 = al_vec_ref(sis, 1n);
    const d0 = (pairp(xaAirInstDsts(i0)) ? xaAirVDstName(head(xaAirInstDsts(i0))) : null);
    const d1 = (pairp(xaAirInstDsts(i1)) ? xaAirVDstName(head(xaAirInstDsts(i1))) : null);
    const a0 = xaAirInstArgs(i0);
    const a1 = xaAirInstArgs(i1);
    const bref = head(xaAirTermArgs(stm));
    const bargs = xaAirVOpArg2(bref);
    return (
      al_equal(al_str(xaAirInstOp(i0)), "l.add")
        ? (
          (xaListLen(a0) === 2n)
            ? (
              al_eq(xaAirVOpTag(nth(0n, a0)), sym("var"))
                ? (
                  al_equal(xaAirVOpArg1(nth(0n, a0)), ivBits)
                    ? (
                      al_eq(xaAirVOpTag(nth(1n, a0)), sym("imm-i"))
                        ? (
                          al_equal(xaAirVOpArg1(nth(1n, a0)), 8n)
                            ? (
                              al_equal(al_str(xaAirInstOp(i1)), "l.fix.word")
                                ? (
                                  (xaListLen(a1) === 1n)
                                    ? (
                                      al_eq(xaAirVOpTag(nth(0n, a1)), sym("var"))
                                        ? (
                                          al_equal(xaAirVOpArg1(nth(0n, a1)), d0)
                                            ? (
                                              al_equal(xaAirVOpArg1(bref), hdrNm)
                                                ? (
                                                  pairp(bargs)
                                                    ? (
                                                      al_eq(xaAirVOpTag(head(bargs)), sym("var"))
                                                        ? (al_equal(xaAirVOpArg1(head(bargs)), d1) ? xaAirLvFsInvsOkP(tail(hps), tail(bargs)) : null)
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
}

/** Match a single versioned fast loop header `hbi`; returns spec list or nil. */
// local
function xaAirLvFsMatchHdr(blocks: readonly unknown[], hbi: bigint, nb: bigint, blkidx: unknown, vt: unknown): unknown {
  const hblk = al_vec_ref(blocks, hbi);
  const hnm = xaAirBlkName(hblk);
  const hps = xaAirBlkParams(hblk);
  const his = xaAirBlkInsts(hblk);
  const htm = xaAirBlkTerm(hblk);
  if (((!(al_truthy(xaAirLvFsHasLfP(hnm, 0n, al_len(hnm))))) ||
    (hps === null) ||
    (!(al_truthy(xaAirVHasFactP(xaAirVParamFacts(head(hps)), "fix")))) ||
    (htm === null) ||
    (!(al_equal(al_str(xaAirTermOp(htm)), "br"))) ||
    (al_len(his) < 2n) ||
    (al_len(his) > 3n))) {
    return null;
  } else {
    const ivNm = xaAirVParamName(head(hps));
    const hi0 = al_vec_ref(his, 0n);
    const hiLast = al_vec_ref(his, al_wrap((al_len(his) - 1n)));
    const ivBits = (
      (al_equal(al_str(xaAirInstOp(hi0)), "l.val.bits") &&
        pairp(xaAirInstDsts(hi0)) &&
        pairp(xaAirInstArgs(hi0)) &&
        al_eq(xaAirVOpTag(head(xaAirInstArgs(hi0))), sym("var")) &&
        al_equal(xaAirVOpArg1(head(xaAirInstArgs(hi0))), ivNm))
        ? xaAirVDstName(head(xaAirInstDsts(hi0)))
        : null
    );
    const limPair = (
      (al_len(his) === 3n)
        ? (() => {
          const hi1 = al_vec_ref(his, 1n);
          if ((al_equal(al_str(xaAirInstOp(hi1)), "l.val.bits") &&
            pairp(xaAirInstDsts(hi1)) &&
            pairp(xaAirInstArgs(hi1)) &&
            al_eq(xaAirVOpTag(head(xaAirInstArgs(hi1))), sym("var")))) {
            const pidx = xaAirLvFsPidx(hps, xaAirVOpArg1(head(xaAirInstArgs(hi1))), 0n);
            if (numberp(pidx)) {
              return cons(xaAirVDstName(head(xaAirInstDsts(hi1))), pidx);
            } else {
              return cons(xaAirVDstName(head(xaAirInstDsts(hi1))), head(xaAirInstArgs(hi1)));
            }
          } else {
            return null;
          }
        })()
        : cons(null, null)
    );
    const la = xaAirInstArgs(hiLast);
    const cNm = (pairp(xaAirInstDsts(hiLast)) ? xaAirVDstName(head(xaAirInstDsts(hiLast))) : null);
    const hta = xaAirTermArgs(htm);
    const ltOk = (
      al_bool((!(ivBits === null))) &&
      (
        al_bool((!(limPair === null))) &&
        (
          al_equal(al_str(xaAirInstOp(hiLast)), "l.lt") &&
          (
            al_bool((xaListLen(la) === 2n)) &&
            (
              al_eq(xaAirVOpTag(nth(0n, la)), sym("var")) &&
              (
                al_equal(xaAirVOpArg1(nth(0n, la)), ivBits) &&
                (
                  al_eq(xaAirVOpTag(nth(1n, la)), sym("var")) &&
                  (
                    (al_bool((head(limPair) === null)) || al_equal(xaAirVOpArg1(nth(1n, la)), head(limPair))) &&
                    (
                      al_eq(xaAirVOpTag(nth(0n, hta)), sym("var")) &&
                      (al_equal(xaAirVOpArg1(nth(0n, hta)), cNm) && al_bool((xaAirVOpArg2(nth(1n, hta)) === null)))
                    )
                  )
                )
              )
            )
          )
        )
      )
    );
    if ((!al_truthy(ltOk))) {
      return null;
    } else {
      const bbi = (blkidx.get(xaAirVOpArg1(nth(1n, hta))) ?? null);
      const bblk = ((bbi === null) ? null : al_vec_ref(blocks, bbi));
      const btm = ((bblk === null) ? null : xaAirBlkTerm(bblk));
      const hset = xaAirOptLlRenPs(hps, "", new Map());
      if (((bblk === null) ||
        pairp(xaAirBlkParams(bblk)) ||
        (btm === null) ||
        (!(al_equal(al_str(xaAirTermOp(btm)), "br"))) ||
        (al_len(xaAirBlkInsts(bblk)) > 24n))) {
        return null;
      } else {
        const bta = xaAirTermArgs(btm);
        const tbi = (blkidx.get(xaAirVOpArg1(nth(1n, bta))) ?? null);
        const fbi = (blkidx.get(xaAirVOpArg1(nth(2n, bta))) ?? null);
        const tStep = (
          (!(tbi === null))
            ? (
              (xaAirVOpArg2(nth(1n, bta)) === null)
                ? xaAirLvFsStepOkP(al_vec_ref(blocks, tbi), hnm, hps, ivBits)
                : null
            )
            : null
        );
        const fStep = (
          (!(fbi === null))
            ? (
              (xaAirVOpArg2(nth(2n, bta)) === null)
                ? xaAirLvFsStepOkP(al_vec_ref(blocks, fbi), hnm, hps, ivBits)
                : null
            )
            : null
        );
        const sbi = ((al_truthy(fStep) && (!al_truthy(tStep))) ? fbi : ((al_truthy(tStep) && (!al_truthy(fStep))) ? tbi : -1n));
        const exitOnTrue = (al_truthy(fStep) ? al_bool((!al_truthy(tStep))) : null);
        if ((sbi < 0n)) {
          return null;
        } else {
          const pr = xaAirLvFsFindPreds(blocks, 0n, nb, hnm, sbi, 0n, -1n);
          const sc = (
            (head(pr) === 1n)
              ? xaAirLvFsScanBody(xaAirBlkInsts(bblk), 0n, al_len(xaAirBlkInsts(bblk)), ivBits, new Map(), vt, hset, new Map(), null, 0n)
              : null
          );
          if (((!(sc === null)) &&
            al_eq(xaAirVOpTag(nth(0n, bta)), sym("var")) &&
            al_equal(xaAirVOpArg1(nth(0n, bta)), nth(1n, sc)))) {
            const hitBi = (al_truthy(exitOnTrue) ? tbi : fbi);
            const hitBlk = ((hitBi === null) ? null : al_vec_ref(blocks, hitBi));
            const hitTm = ((hitBlk === null) ? null : xaAirBlkTerm(hitBlk));
            const dirRet = (
              al_bool((!(hitBlk === null))) &&
              (
                al_bool((xaAirBlkParams(hitBlk) === null)) &&
                (
                  al_bool((al_len(xaAirBlkInsts(hitBlk)) === 0n)) &&
                  (
                    al_bool((!(hitTm === null))) &&
                    (
                      al_equal(al_str(xaAirTermOp(hitTm)), "ret") &&
                      (
                        al_bool((xaAirTermAttrs(hitTm) === null)) &&
                        (
                          al_bool((xaListLen(xaAirTermArgs(hitTm)) === 1n)) &&
                          (
                            al_eq(xaAirVOpTag(head(xaAirTermArgs(hitTm))), sym("var")) &&
                            al_equal(xaAirVOpArg1(head(xaAirTermArgs(hitTm))), ivNm)
                          )
                        )
                      )
                    )
                  )
                )
              )
            );
            return [hbi, bbi, tail(pr), nth(1n, la), tail(limPair), exitOnTrue, sc, dirRet];
          } else {
            return null;
          }
        }
      }
    }
  }
}

/** Emit `v.broadcast` instructions for invariant `f64` list `invs`, returning `(rev-insts . vmap)`. */
// local
function xaAirLvFsEmitBcasts(invs: unknown, pfx: unknown, k: bigint, acc: unknown, vm: unknown): unknown {
  if ((invs === null)) {
    return cons(acc, vm);
  } else {
    const nm = head(invs);
    const vn = (pfx + ("bc" + al_str(k)));
    const vty = [sym("vec"), "f64", 2n];
    const ins = xaAirMkInst(
      [[vn, vty]],
      "v.broadcast",
      [[sym("imm-type"), vty], [sym("var"), nm]],
      null,
      null,
      null
    );
    return xaAirLvFsEmitBcasts(tail(invs), pfx, al_wrap((k + 1n)), cons(ins, acc), mapPut(vm, nm, [sym("var"), vn]));
  }
}

/** Emit vectorized `(vec f64 2)` body instructions for `binsts[i..n-1)`, returning reversed instruction list + mask var. */
// local
function xaAirLvFsEmitVbody(binsts: readonly unknown[], i: bigint, n: bigint, pfx: unknown, offNm: unknown, vm: unknown, acc: unknown): unknown {
  const ins = al_vec_ref(binsts, i);
  const op = al_str(xaAirInstOp(ins));
  const as = xaAirInstArgs(ins);
  const vty = [sym("vec"), "f64", 2n];
  if ((i === al_wrap((n - 1n)))) {
    const pr = al_str(xaAirVOpArg1(nth(0n, as)));
    const va = (vm.get(xaAirVOpArg1(nth(1n, as))) ?? null);
    const vb = (vm.get(xaAirVOpArg1(nth(2n, as))) ?? null);
    const mnm = (pfx + "vm");
    const cmp = (al_equal(pr, "olt") ? xaAirMkInst([[mnm, vty]], "v.cmpgt", [vb, va], null, null, null) : (al_equal(pr, "ogt") ? xaAirMkInst([[mnm, vty]], "v.cmpgt", [va, vb], null, null, null) : xaAirMkInst([[mnm, vty]], "v.cmpeq", [va, vb], null, null, null)));
    return cons(cons(cmp, acc), mnm);
  } else {
    const dn = xaAirVDstName(head(xaAirInstDsts(ins)));
    const vn = (pfx + ("v" + al_str(i)));
    const nins = (
      al_equal(op, "l.loadx")
        ? xaAirMkInst(
          [[vn, vty]],
          "v.load",
          [[sym("imm-type"), vty], nth(1n, as), [sym("var"), offNm]],
          null,
          null,
          null
        )
        : (() => {
          const vop = xaAirLvFsVop(op);
          const va = (vm.get(xaAirVOpArg1(nth(0n, as))) ?? null);
          return xaAirMkInst(
            [[vn, vty]],
            vop,
            (al_equal(op, "l.fsqrt") ? [va] : [va, (vm.get(xaAirVOpArg1(nth(1n, as))) ?? null)]),
            null,
            null,
            null
          );
        })()
    );
    return xaAirLvFsEmitVbody(binsts, al_wrap((i + 1n)), n, pfx, offNm, mapPut(vm, dn, [sym("var"), vn]), cons(nins, acc));
  }
}

/** Redirect `blk-ref` target `old-nm` -> `new-nm` inside terminator operand list `ops`. */
// local
function xaAirLvFsRedirOps(ops: unknown, oldNm: unknown, newNm: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return reverse(acc);
  } else {
    const o = head(ops);
    return xaAirLvFsRedirOps(tail(ops), oldNm, newNm, cons(
      (
        (al_eq(xaAirVOpTag(o), sym("blk-ref")) && al_equal(xaAirVOpArg1(o), oldNm))
          ? [sym("blk-ref"), newNm, xaAirVOpArg2(o)]
          : o
      ),
      acc
    ));
  }
}

/** Build fresh renamed parameter definitions and corresponding `(var ...)` operand list from `hps`. */
// local
function xaAirLvFsClonePs(hps: unknown, pfx: unknown, i: bigint, pacc: unknown, vacc: unknown): unknown {
  if ((hps === null)) {
    return cons(reverse(pacc), reverse(vacc));
  } else {
    const p = head(hps);
    const nm = (pfx + al_str(i));
    const fs = xaAirVParamFacts(p);
    const pd = ((fs === null) ? [nm, xaAirVParamType(p)] : [nm, xaAirVParamType(p), fs]);
    return xaAirLvFsClonePs(tail(hps), pfx, al_wrap((i + 1n)), cons(pd, pacc), cons([sym("var"), nm], vacc));
  }
}

/** Check whether two AIR block-param lists share exact arity and parameter types. */
// local
function xaAirLvFsPtysMatchP(ps1: unknown, ps2: unknown): unknown {
  if (((ps1 === null) && (ps2 === null))) {
    return true;
  } else if (((ps1 === null) || (ps2 === null))) {
    return null;
  } else if (al_equal(xaAirVParamType(head(ps1)), xaAirVParamType(head(ps2)))) {
    return xaAirLvFsPtysMatchP(tail(ps1), tail(ps2));
  } else {
    return null;
  }
}

/** Apply 2-wide `(vec f64 2)` early-exit search vectorization to matched loop `spec` in `fn`. */
// local
function xaAirLvFsApply(fn: unknown, spec: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const hbi = nth(0n, spec);
  const bbi = nth(1n, spec);
  const pbi = nth(2n, spec);
  const limOp = nth(3n, spec);
  const limPidx = nth(4n, spec);
  const exitOnTrue = nth(5n, spec);
  const sc = nth(6n, spec);
  const dirRet = nth(7n, spec);
  const hblk = al_vec_ref(blocks, hbi);
  const hnm = xaAirBlkName(hblk);
  const hps = xaAirBlkParams(hblk);
  const binsts = xaAirBlkInsts(al_vec_ref(blocks, bbi));
  const pblk = al_vec_ref(blocks, pbi);
  const ptm = xaAirBlkTerm(pblk);
  const tailNm = (
    (al_truthy(dirRet) &&
      al_equal(al_str(xaAirTermOp(ptm)), "br") &&
      (xaListLen(xaAirTermArgs(ptm)) === 3n))
      ? (() => {
        const ta1 = nth(1n, xaAirTermArgs(ptm));
        const ta2 = nth(2n, xaAirTermArgs(ptm));
        const alt = (al_equal(xaAirVOpArg1(ta1), hnm) ? ta2 : ta1);
        const anm = (al_eq(xaAirVOpTag(alt), sym("blk-ref")) ? xaAirVOpArg1(alt) : null);
        const abi = ((anm === null) ? null : (xaAirFnBlkidx(fn).get(anm) ?? null));
        const ablk = ((abi === null) ? null : al_vec_ref(blocks, abi));
        if (((!(ablk === null)) &&
          al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(ablk), "loop-header")) &&
          al_equal(xaAirVOpArg2(ta1), xaAirVOpArg2(ta2)) &&
          al_truthy(xaAirLvFsPtysMatchP(xaAirBlkParams(ablk), hps)))) {
          return anm;
        } else {
          return hnm;
        }
      })()
      : hnm
  );
  const pfx = xaAirOptLlPickPfx(0n, xaAirFnBlkidx(fn), xaAirFnValtbl(fn));
  const preNm = (pfx + "pre");
  const vhNm = (pfx + "vh");
  const vbNm = (pfx + "vb");
  const vsNm = (pfx + "vs");
  const vhitNm = (pfx + "hit");
  const pp = xaAirLvFsClonePs(hps, (pfx + "pp"), 0n, null, null);
  const vp = xaAirLvFsClonePs(hps, (pfx + "vp"), 0n, null, null);
  const limBNm = (pfx + "lb");
  const lim2Nm = (pfx + "l2");
  const preI0 = (numberp(limPidx) ? [xaAirMkInst([[limBNm, "i64"]], "l.val.bits", [nth(limPidx, tail(pp))], null, null, null)] : (pairp(limPidx) ? [xaAirMkInst([[limBNm, "i64"]], "l.val.bits", [limPidx], null, null, null)] : null));
  const limSrc = ((!(limPidx === null)) ? [sym("var"), limBNm] : limOp);
  const preI1 = cons(xaAirMkInst([[lim2Nm, "i64"]], "l.sub", [limSrc, [sym("imm-i"), 8n]], null, null, null), preI0);
  const bc = xaAirLvFsEmitBcasts(nth(0n, sc), pfx, 0n, preI1, new Map());
  const preBlk = xaAirMkBlk(
    -1n,
    preNm,
    head(pp),
    xaAirListToVec(reverse(head(bc))),
    xaAirMkTerm("jump", [[sym("blk-ref"), vhNm, tail(pp)]], null, null),
    null
  );
  const viNm = (pfx + "vi");
  const vcNm = (pfx + "vc");
  const vhBlk = xaAirMkBlk(
    -1n,
    vhNm,
    head(vp),
    xaAirListToVec(
      [
        xaAirMkInst([[viNm, "i64"]], "l.val.bits", [head(tail(vp))], null, null, null),
        xaAirMkInst([[vcNm, "b1"]], "l.lt", [[sym("var"), viNm], [sym("var"), lim2Nm]], null, null, null)
      ]
    ),
    xaAirMkTerm(
      "br",
      [[sym("var"), vcNm], [sym("blk-ref"), vbNm, null], [sym("blk-ref"), tailNm, tail(vp)]],
      null,
      null
    ),
    ["loop-header"]
  );
  const offNm = (pfx + "of");
  const mskNm = (pfx + "mk");
  const hitNm = (pfx + "ht");
  const vb0 = [xaAirMkInst([[offNm, "i64"]], "l.add", [[sym("var"), viNm], [sym("imm-i"), 11n]], null, null, null)];
  const vbr = xaAirLvFsEmitVbody(binsts, 0n, al_len(binsts), pfx, offNm, tail(bc), vb0);
  const vbIs = reverse(
    cons(
      xaAirMkInst(
        [[hitNm, "b1"]],
        "l.ne",
        [[sym("var"), mskNm], [sym("imm-i"), (al_truthy(exitOnTrue) ? 0n : 3n)]],
        null,
        null,
        null
      ),
      cons(
        xaAirMkInst(
          [[mskNm, "i64"]],
          "v.movemask",
          [[sym("imm-type"), [sym("vec"), "f64", 2n]], [sym("var"), tail(vbr)]],
          null,
          null,
          null
        ),
        head(vbr)
      )
    )
  );
  const hitTgt = (al_truthy(dirRet) ? [sym("blk-ref"), vhitNm, null] : [sym("blk-ref"), hnm, tail(vp)]);
  const vbBlk = xaAirMkBlk(
    -1n,
    vbNm,
    null,
    xaAirListToVec(vbIs),
    xaAirMkTerm("br", [[sym("var"), hitNm], hitTgt, [sym("blk-ref"), vsNm, null]], null, null),
    null
  );
  const vnNm = (pfx + "vn");
  const vnvNm = (pfx + "nv");
  const vsBlk = xaAirMkBlk(
    -1n,
    vsNm,
    null,
    xaAirListToVec(
      [
        xaAirMkInst([[vnNm, "i64"]], "l.add", [[sym("var"), viNm], [sym("imm-i"), 16n]], null, null, null),
        xaAirMkInst([[vnvNm, "val"]], "l.fix.word", [[sym("var"), vnNm]], ["fix"], null, [["tag0", true]])
      ]
    ),
    xaAirMkTerm("jump", [[sym("blk-ref"), vhNm, cons([sym("var"), vnvNm], tail(tail(vp)))]], null, null),
    null
  );
  const hl0Nm = (pfx + "h0");
  const his0Nm = (pfx + "hc");
  const hdNm = (pfx + "hd");
  const hrNm = (pfx + "hr");
  const hrvNm = (pfx + "hv");
  const vhitBlk = (
    (!al_truthy(dirRet))
      ? null
      : xaAirMkBlk(
        -1n,
        vhitNm,
        null,
        xaAirListToVec(
          [
            xaAirMkInst([[hl0Nm, "i64"]], "l.and", [[sym("var"), mskNm], [sym("imm-i"), 1n]], null, null, null),
            xaAirMkInst(
              [[his0Nm, "b1"]],
              "l.ne",
              [[sym("var"), hl0Nm], [sym("imm-i"), (al_truthy(exitOnTrue) ? 0n : 1n)]],
              null,
              null,
              null
            ),
            xaAirMkInst(
              [[hdNm, "i64"]],
              "l.select",
              [[sym("var"), his0Nm], [sym("imm-i"), 0n], [sym("imm-i"), 8n]],
              null,
              null,
              null
            ),
            xaAirMkInst([[hrNm, "i64"]], "l.add", [[sym("var"), viNm], [sym("var"), hdNm]], null, null, null),
            xaAirMkInst([[hrvNm, "val"]], "l.fix.word", [[sym("var"), hrNm]], ["fix"], null, [["tag0", true]])
          ]
        ),
        xaAirMkTerm("ret", [[sym("var"), hrvNm]], null, null),
        null
      )
  );
  const npblk = xaAirMkBlk(
    -1n,
    xaAirBlkName(pblk),
    xaAirBlkParams(pblk),
    xaAirBlkInsts(pblk),
    xaAirMkTerm(
      xaAirTermOp(ptm),
      xaAirLvFsRedirOps(xaAirTermArgs(ptm), hnm, preNm, null),
      xaAirTermSrc(ptm),
      xaAirTermAttrs(ptm)
    ),
    xaAirBlkAttrs(pblk)
  );
  const extra = (al_truthy(dirRet) ? [preBlk, vhBlk, vbBlk, vsBlk, vhitBlk] : [preBlk, vhBlk, vbBlk, vsBlk]);
  const nfn = xaAirOptRebuildFn(fn, xaAirOptLlSpliceBlks(blocks, 0n, nb, pbi, npblk, extra, null));
  if (al_truthy(xaAirOptLoopFnOkP(nfn))) {
    if (al_truthy(dirRet)) {
      return xaAirOptLCfgDce(nfn);
    } else {
      return nfn;
    }
  } else {
    return fn;
  }
}

/** Scan `blocks[i..nb)` for the first eligible `_lf` early-exit `f64` search loop and vectorize it. */
// local
function xaAirLvFsScan(blocks: readonly unknown[], i: bigint, nb: bigint, blkidx: unknown, vt: unknown): unknown {
  if ((i >= nb)) {
    return null;
  } else {
    const sp = xaAirLvFsMatchHdr(blocks, i, nb, blkidx, vt);
    if ((!(sp === null))) {
      return sp;
    } else {
      return xaAirLvFsScan(blocks, al_wrap((i + 1n)), nb, blkidx, vt);
    }
  }
}

/** Public 2-wide `(vec f64 2)` early-exit search loop vectorization pass for `-O2` AIR-L functions. */
export function xaAirOptLvF64SearchFn(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = (vecp(blocks) ? al_len(blocks) : 0n);
  if ((nb < 4n)) {
    return fn;
  } else {
    const sp = xaAirLvFsScan(blocks, 0n, nb, xaAirFnBlkidx(fn), xaAirFnValtbl(fn));
    if ((sp === null)) {
      return fn;
    } else {
      return xaAirLvFsApply(fn, sp);
    }
  }
}

/** Combined SIMD vectorization phase: runs `xa-air-opt-loop-vec-phase` plus 2-wide `f64` early-exit search vectorization. */
export function xaAirOptLoopVecPhaseAll(fn: unknown, done: unknown, cnt: unknown, lim: unknown): unknown {
  const pv0 = xaAirOptLoopVecPhase(fn, done, cnt, lim);
  if (al_truthy(xaAirOptLicmTagP(xaAirFnAttrs(nth(0n, pv0)), "acr-preempt"))) {
    return pv0;
  } else {
    const fs = xaAirOptLvF64SearchFn(nth(0n, pv0));
    if (al_eq(fs, nth(0n, pv0))) {
      return pv0;
    } else {
      return [fs, nth(1n, pv0), al_wrap((nth(2n, pv0) + 1n))];
    }
  }
}

/**
 * True when every instruction in AIR-L block `insts[i..n)` is call-free, allocation/write-free, and scalar
 * (keeping call-free SIMD loops outlined preserves full XMM/v128 register availability in JIT callers with cold calls).
 */
// local
function xaAirLInlInstsOkP(insts: readonly unknown[], i: bigint, n: bigint, vt: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const info = xaAirOpInfo(op);
    if (((!(info === null)) &&
      (!al_truthy(xaAirVAnyCallOpP(op))) &&
      (!((al_len(op) >= 2n) && (al_at(op, 0n) === 118n) && (al_at(op, 1n) === 46n))) &&
      (!(al_equal(op, "l.alloca"))) &&
      (!(al_equal(op, "l.clo.self"))) &&
      ((nth(4n, info) & 158n) === 0n) &&
      ((nth(5n, info) & 193n) === 0n) &&
      (!(al_truthy(xaAirVHasFactP(xaAirInstFacts(ins), "unique")))) &&
      (!(al_truthy(xaAirOptHInlineDstsUniqueP(xaAirInstDsts(ins), vt)))))) {
      return xaAirLInlInstsOkP(insts, al_wrap((i + 1n)), n, vt);
    } else {
      return null;
    }
  }
}

/** Validate blocks `b..nb-1` of a post-loop single-caller pure read-only AIR-L leaf loop; return total insts or -1. */
// local
function xaAirLInlBlksOk(blocks: readonly unknown[], b: bigint, nb: bigint, vt: unknown, blkidx: unknown, ni: bigint, nret: bigint): unknown {
  if ((b >= nb)) {
    if ((nret >= 1n)) {
      return ni;
    } else {
      return -1n;
    }
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const k = al_len(insts);
    const ni1 = al_wrap((ni + k));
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
                          al_equal(top, "switch")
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
    if (((ni1 <= 120n) &&
      al_truthy(tmOk) &&
      (!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")))) &&
      al_truthy(xaAirOptHInlineParamsOkP(xaAirBlkParams(blk), vt)) &&
      al_truthy(xaAirOptLlParamsOkP(xaAirBlkParams(blk))) &&
      al_truthy(xaAirLInlInstsOkP(insts, 0n, k, vt)))) {
      return xaAirLInlBlksOk(blocks, al_wrap((b + 1n)), nb, vt, blkidx, ni1, (al_equal(top, "ret") ? al_wrap((nret + 1n)) : nret));
    } else {
      return -1n;
    }
  }
}

/**
 * Collect eligible post-loop single-caller pure read-only AIR-L leaf-loop candidates `nm -> (fn . ninsts)`.
 * Note: relies on per-instruction `xa-air-l-inl-blks-ok` (zero calls/allocs/writes) rather than stale pre-fixpoint `effects`.
 */
// local
function xaAirLInlCands(fns: unknown, cnts: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return acc;
  } else {
    const fn = head(fns);
    const nm = xaAirFnName(fn);
    const attrs = xaAirFnAttrs(fn);
    const blocks = xaAirFnBlocks(fn);
    const nb = al_len(blocks);
    const sites = (() => {
      const c = (cnts.get(nm) ?? null);
      if ((c === null)) {
        return 0n;
      } else {
        return c;
      }
    })();
    const ok0 = (
      ((sites === 1n) || ((sites === 2n) && (nb <= 8n)))
        ? (
          al_equal(xaAirFnCaps(fn), 0n)
            ? (
              al_truthy(xaAirOptLicmTagP(attrs, "loop-opt"))
                ? (
                  al_bool((!(al_truthy(xaAirVHasAttrP(attrs, "opt-size"))))) &&
                  (
                    al_bool((!(al_truthy(xaAirVHasAttrP(attrs, "wasm-compact"))))) &&
                    (
                      al_bool((!(al_truthy(xaAirVHasAttrP(attrs, "wproof-body"))))) &&
                      (
                        al_bool((!(al_truthy(xaAirVHasAttrP(attrs, "entry"))))) &&
                        (
                          al_bool((!(al_truthy(xaAirVHasAttrP(attrs, "ffi-export"))))) &&
                          (
                            al_bool((!al_truthy(xaAirOptHInlineFnForbiddenAttrP(fn)))) &&
                            (
                              al_bool((xaListLen(xaAirFnRets(fn)) === 1n)) &&
                              (
                                al_bool((nb >= 2n)) &&
                                (
                                  al_bool((nb <= 24n)) &&
                                  (
                                    al_bool((xaListLen(xaAirBlkParams(al_vec_ref(blocks, 0n))) === xaListLen(xaAirFnParams(fn)))) &&
                                    al_bool((!(al_truthy(xaAirOptHInlineAcyclicP(blocks, xaAirFnBlkidx(fn))))))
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
            )
            : null
        )
        : null
    );
    const ni = (
      al_truthy(ok0)
        ? xaAirLInlBlksOk(blocks, 0n, nb, xaAirFnValtbl(fn), xaAirFnBlkidx(fn), 0n, 0n)
        : -1n
    );
    return xaAirLInlCands(tail(fns), cnts, (((ni >= 0n) && ((sites === 1n) || (ni <= 40n))) ? mapPut(acc, nm, cons(fn, ni)) : acc));
  }
}

/** Inline single-caller pure read-only AIR-L leaf loops into `-O2` callers right before PWF. */
export function xaAirOptLInlineRoLoopFns(fns: unknown): unknown {
  const cnts = xaAirOptLlCntFns(fns, new Map());
  const cands = xaAirLInlCands(fns, cnts, new Map());
  if ((al_len(cands) === 0n)) {
    return fns;
  } else {
    return xaAirOptLlMapFns(fns, cands, null);
  }
}

/** True when block params `ps` (all fact-free) match edge args `args` in exact 1-to-1 `(var p)` order; returns reversed param names or nil. */
export function xaAirOptLFwdIdNames(ps: unknown, args: unknown, acc: unknown): unknown {
  if (((ps === null) && (args === null))) {
    return acc;
  } else if (((ps === null) || (args === null))) {
    return null;
  } else if (((xaAirVParamFacts(head(ps)) === null) &&
    al_eq(xaAirVOpTag(head(args)), sym("var")) &&
    al_equal(xaAirVOpArg1(head(args)), xaAirVParamName(head(ps))))) {
    return xaAirOptLFwdIdNames(tail(ps), tail(args), cons(xaAirVParamName(head(ps)), acc));
  } else {
    return null;
  }
}

/**
 * Detects an empty non-entry/non-handler/non-loop-header block forwarding its `k >= 1` fact-free params verbatim to `T`,
 * returning `(cons (cons 'fwd-id (cons k T)) param-names)` for single-use checking, else nil.
 */
export function xaAirOptLFwdIdCand(blk: unknown): unknown {
  const bparams = xaAirBlkParams(blk);
  const binsts = xaAirBlkInsts(blk);
  if (((xaAirBlkId(blk) === 0n) || (bparams === null) || (!(al_len(binsts) === 0n)))) {
    return null;
  } else {
    const term = xaAirBlkTerm(blk);
    const battrs = xaAirBlkAttrs(blk);
    const targs = ((term === null) ? null : xaAirTermArgs(term));
    if (((!(term === null)) &&
      (xaAirTermAttrs(term) === null) &&
      al_truthy((() => {
        const top = xaAirTermOp(term);
        return al_equal((stringp(top) ? top : al_str(top)), "jump");
      })()) &&
      pairp(targs) &&
      (tail(targs) === null) &&
      (!(al_truthy(xaAirOptTagsHasP(battrs, "handler")))) &&
      (!(al_truthy(xaAirOptTagsHasP(battrs, "loop-header")))))) {
      const tgt = head(targs);
      if ((al_eq(xaAirVOpTag(tgt), sym("blk-ref")) && (!(al_equal(xaAirVOpArg1(tgt), xaAirBlkName(blk)))))) {
        const pns = xaAirOptLFwdIdNames(bparams, xaAirVOpArg2(tgt), null);
        if ((pns === null)) {
          return null;
        } else {
          return cons(cons(sym("fwd-id"), cons(xaListLen(pns), xaAirVOpArg1(tgt))), pns);
        }
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Finds a branch-join shape and its required single-use names before scanning any uses. */
export function xaAirOptLCbrCandidate(blk: unknown): unknown {
  const bparams = xaAirBlkParams(blk);
  const insts = xaAirBlkInsts(blk);
  if (((xaAirBlkId(blk) === 0n) || (!pairp(bparams)) || pairp(tail(bparams)) || (al_len(insts) > 2n))) {
    return null;
  } else {
    const bname = xaAirBlkName(blk);
    const battrs = xaAirBlkAttrs(blk);
    const term = xaAirBlkTerm(blk);
    if (((!(term === null)) &&
      al_truthy((() => {
        const top = xaAirTermOp(term);
        return al_equal((stringp(top) ? top : al_str(top)), "br");
      })()) &&
      pairp(xaAirTermArgs(term)) &&
      pairp(tail(xaAirTermArgs(term))) &&
      pairp(tail(tail(xaAirTermArgs(term)))) &&
      (!(al_truthy(xaAirOptTagsHasP(battrs, "handler")))) &&
      (!(al_truthy(xaAirOptTagsHasP(battrs, "loop-header")))))) {
      const targs = xaAirTermArgs(term);
      const cOp = nth(0n, targs);
      const tRef = nth(1n, targs);
      const fRef = nth(2n, targs);
      if ((al_eq(xaAirVOpTag(cOp), sym("var")) &&
        al_eq(xaAirVOpTag(tRef), sym("blk-ref")) &&
        al_eq(xaAirVOpTag(fRef), sym("blk-ref")) &&
        (!(al_equal(xaAirVOpArg1(tRef), bname))) &&
        (!(al_equal(xaAirVOpArg1(fRef), bname))))) {
        const p = xaAirVParamName(head(bparams));
        const pty = al_str(xaAirVParamType(head(bparams)));
        const cname = xaAirVOpArg1(cOp);
        const ni = al_len(insts);
        if (((ni === 0n) && al_equal(pty, "b1") && al_equal(cname, p))) {
          return cons([sym("b1-direct"), tRef, fRef], [p]);
        } else if (((ni === 2n) && al_equal(pty, "val"))) {
          const i0 = al_vec_ref(insts, 0n);
          const i1 = al_vec_ref(insts, 1n);
          const d0s = xaAirInstDsts(i0);
          const d1s = xaAirInstDsts(i1);
          if ((al_equal(al_str(xaAirInstOp(i0)), "l.val.bits") &&
            pairp(d0s) &&
            (tail(d0s) === null) &&
            al_equal(al_str(xaAirVParamType(head(d0s))), "i64") &&
            al_equal(xaAirInstArgs(i0), [[sym("var"), p]]) &&
            pairp(d1s) &&
            (tail(d1s) === null) &&
            al_equal(xaAirVDstName(head(d1s)), cname))) {
            const v1 = xaAirVDstName(head(d0s));
            const op1 = al_str(xaAirInstOp(i1));
            const eq7v = xaAirOptMatchEq7Var(op1, xaAirInstArgs(i1));
            if (al_equal(eq7v, v1)) {
              return cons([(al_equal(op1, "l.eq") ? sym("val-is-nil") : sym("val-not-nil")), tRef, fRef], [p, v1, cname]);
            } else {
              return null;
            }
          } else {
            return null;
          }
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

/** Tests only the SSA names whose single-use status matters for a threading candidate. */
export function xaAirOptLCbrSingleUsesP(names: unknown, usesM: unknown): unknown {
  return (
    (names === null)
      ? true
      : (
        al_equal((usesM.get(head(names)) ?? null), 1n)
          ? xaAirOptLCbrSingleUsesP(tail(names), usesM)
          : null
      )
  );
}

/** True when an AIR fact list proves a static vector lookup-table kind (`vec` or packed typed vector). */
// local
function xaAirOptLicmVecKindP(facts: unknown): unknown {
  if ((facts === null)) {
    return null;
  } else if ((pairp(head(facts)) &&
    al_equal(head(head(facts)), "kind") &&
    pairp(tail(head(facts))) &&
    al_equal(nth(1n, head(facts)), "vec"))) {
    return true;
  } else {
    return xaAirOptLicmVecKindP(tail(facts));
  }
}

/**
 * True for a static data-section string or vector LUT constant `(h.const (data sym))` (2 insns on x86-64, 3 on AArch64);
 * never matches boxed `f64` data constants so branchless `fabs` and cold-path box-sinking patterns stay intact.
 */
export function xaAirOptLicmDconstP(ins: unknown): unknown {
  const dsts = xaAirInstDsts(ins);
  const args = xaAirInstArgs(ins);
  const facts = xaAirInstFacts(ins);
  return (
    pairp(dsts)
      ? (
        al_equal(nth(1n, head(dsts)), "val")
          ? (
            al_equal(xaAirOptLicmOpstr(xaAirInstOp(ins)), "h.const")
              ? (
                pairp(args)
                  ? (
                    (tail(args) === null)
                      ? (
                        al_eq(xaAirVOpTag(head(args)), sym("imm-data"))
                          ? al_or(
                            xaAirOptLicmStrKindP(facts),
                            () => al_or(xaAirOptLicmVecKindP(facts), () => xaAirOptLicmPvecKindP(facts))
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

/** True when `ins` is a static lookup-table string (`(attr slen N)` with `N >= 128`) worth hoisting past cold safepoints. */
// local
function xaAirOptLicmLutStrP(ins: unknown): unknown {
  const sl = xaAirOptKbAttrInt(xaAirInstAttrs(ins), "slen");
  return (al_bool((!(sl === null))) && al_bool((sl >= 128n)));
}

/** True when candidate `c` in a non-cold block is worth hoisting on its own under the register-pressure budget. */
export function xaAirOptLicmWantP(c: unknown, skipP: unknown, cx: unknown): unknown {
  return (
    (!(c === null))
      ? (
        (!al_truthy(skipP))
          ? al_or(
            (
              (!(al_truthy(al_vec_ref(cx, 5n))))
                ? ((!(al_truthy(al_vec_ref(cx, 10n)))) ? xaAirOptLicmFconstP(c) : null)
                : null
            ),
            () => (
              al_truthy(xaAirOptLicmDconstP(c))
                ? (
                  ((!(al_truthy(al_vec_ref(cx, 5n)))) && (!(al_truthy(al_vec_ref(cx, 10n)))))
                    ? true
                    : xaAirOptLicmLutStrP(c)
                )
                : null
            )
          )
          : null
      )
      : null
  );
}

/** Counts non-cold blocks/insts and total blocks against LICM's small-loop pressure-measurement bound. */
export function xaAirOptLicmSmallHotP(bids: unknown, bm: unknown, blocks: unknown, nb: bigint, ni: bigint): unknown {
  return xaAirOptLicmSmallHotLoop(bids, bm, blocks, nb, ni, 0n);
}

/** Tail-recursive bound check: hot_blks <= 64, hot_insts <= 700, total_blks <= 220 (covers unrolled LUT loops like base64). */
// local
function xaAirOptLicmSmallHotLoop(bids: unknown, bm: unknown, blocks: unknown, nb: bigint, ni: bigint, tot: bigint): unknown {
  if (((nb > 64n) || (ni > 700n) || (tot > 220n))) {
    return null;
  } else if ((bids === null)) {
    return true;
  } else if (al_truthy(xaAirOptLicmTagP(xaAirBlkAttrs(al_vec_ref(blocks, head(bids))), "cold"))) {
    return xaAirOptLicmSmallHotLoop(tail(bids), bm, blocks, nb, ni, al_wrap((tot + 1n)));
  } else {
    return xaAirOptLicmSmallHotLoop(tail(bids), bm, blocks, al_wrap((nb + 1n)), al_wrap((ni + al_len((bm.get(head(bids)) ?? null)))), al_wrap((tot + 1n)));
  }
}

/** Records zero-cost `l.val.bits` and `l.fix.word` copy aliases of one block's staying instructions into `amap`. */
// local
function xaAirOptLicmAliasInsts(insts: readonly unknown[], i: bigint, n: bigint, hs: unknown, amap: unknown): unknown {
  if ((i >= n)) {
    return amap;
  } else {
    const ins = al_vec_ref(insts, i);
    const dsts = xaAirInstDsts(ins);
    const args = xaAirInstArgs(ins);
    const op = xaAirOptLicmOpstr(xaAirInstOp(ins));
    const ok = (
      (!(al_truthy(xaAirOptLicmMovedP(ins, hs))))
        ? (
          pairp(dsts)
            ? (
              (tail(dsts) === null)
                ? (
                  (al_equal(op, "l.val.bits") || al_equal(op, "l.fix.word"))
                    ? (pairp(args) ? ((tail(args) === null) ? xaAirOptLicmVarP(head(args)) : null) : null)
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
    if ((!al_truthy(ok))) {
      return xaAirOptLicmAliasInsts(insts, al_wrap((i + 1n)), n, hs, amap);
    } else {
      const dn = nth(0n, head(dsts));
      const sn = nth(1n, head(args));
      return xaAirOptLicmAliasInsts(insts, al_wrap((i + 1n)), n, hs, ((al_equal(dn, sn) || amap.has(dn)) ? amap : mapPut(amap, dn, [sym("var"), sn])));
    }
  }
}

/** Builds a pressure-estimation alias map layering zero-cost `val.bits`/`fix.word` copies onto `msub`. */
export function xaAirOptLicmAliasMap(bids: unknown, bm: unknown, blocks: unknown, hs: unknown, msub: unknown): unknown {
  if ((bids === null)) {
    return msub;
  } else {
    const b = head(bids);
    return xaAirOptLicmAliasMap(tail(bids), bm, blocks, hs, (
      al_truthy(xaAirOptLicmTagP(xaAirBlkAttrs(al_vec_ref(blocks, b)), "cold"))
        ? msub
        : (() => {
          const iv = (bm.get(b) ?? null);
          return xaAirOptLicmAliasInsts(iv, 0n, al_len(iv), hs, msub);
        })()
    ));
  }
}

/** True when any instruction in `insts[i..n)` reads SSA variable `dn` (resolved through `msub`). */
// local
function xaAirOptLicmInstsReadP(insts: readonly unknown[], i: bigint, n: bigint, dn: unknown, msub: unknown): boolean {
  if ((i >= n)) {
    return null;
  } else if (al_truthy(xaAirOptLicmVarsHasP(xaAirOptLicmTermVars(xaAirInstArgs(al_vec_ref(insts, i)), null), dn, msub))) {
    return true;
  } else {
    return xaAirOptLicmInstsReadP(insts, al_wrap((i + 1n)), n, dn, msub);
  }
}

/** True when any name in `vs` resolves through `msub` to `dn`. */
// local
function xaAirOptLicmVarsHasP(vs: unknown, dn: unknown, msub: unknown): boolean {
  if ((vs === null)) {
    return null;
  } else if (al_equal(xaAirOptLicmResolve(head(vs), msub, 0n), dn)) {
    return true;
  } else {
    return xaAirOptLicmVarsHasP(tail(vs), dn, msub);
  }
}

/** Counts distinct non-cold loop blocks reading `dn` (capped at 3). */
// local
function xaAirOptLicmUseBlks(dn: unknown, bids: unknown, bm: unknown, blocks: unknown, msub: unknown, cnt: bigint): bigint {
  if (((bids === null) || (cnt >= 3n))) {
    return cnt;
  } else {
    const b = head(bids);
    const blk = al_vec_ref(blocks, b);
    if (al_truthy(xaAirOptLicmTagP(xaAirBlkAttrs(blk), "cold"))) {
      return xaAirOptLicmUseBlks(dn, tail(bids), bm, blocks, msub, cnt);
    } else {
      const iv = (bm.get(b) ?? null);
      const tm = xaAirBlkTerm(blk);
      const hit = al_or(
        xaAirOptLicmInstsReadP(iv, 0n, al_len(iv), dn, msub),
        () => (
          (!(tm === null))
            ? xaAirOptLicmVarsHasP(xaAirOptLicmTermVars(xaAirTermArgs(tm), null), dn, msub)
            : null
        )
      );
      return xaAirOptLicmUseBlks(dn, tail(bids), bm, blocks, msub, (al_truthy(hit) ? al_wrap((cnt + 1n)) : cnt));
    }
  }
}

/** Promotes optional length loads that either merge >= 2 duplicate loads or are already live across >= 3 non-cold blocks. */
export function xaAirOptLicmTrimOpt(us: unknown, groups: unknown, subst: unknown, opt: unknown, bids: unknown, bm: unknown, cx: unknown): unknown {
  if ((al_len(opt) === 0n)) {
    return opt;
  } else {
    return xaAirOptLicmTrimOptLoop(us, groups, xaAirOptLicmMergeSubst(subst, al_vec_ref(cx, 8n)), opt, bids, bm, al_vec_ref(cx, 4n));
  }
}

/** Counts total operand references to `dn` (resolved through `msub`) in `insts[i..n)` up to cap `lim`. */
// local
function xaAirOptLicmInstsRcnt(insts: readonly unknown[], i: bigint, n: bigint, dn: unknown, msub: unknown, cnt: bigint, lim: bigint): bigint {
  if (((i >= n) || (cnt >= lim))) {
    return cnt;
  } else {
    return xaAirOptLicmInstsRcnt(insts, al_wrap((i + 1n)), n, dn, msub, xaAirOptLicmVarsCnt(xaAirOptLicmTermVars(xaAirInstArgs(al_vec_ref(insts, i)), null), dn, msub, cnt, lim), lim);
  }
}

/** Counts names in `vs` resolving through `msub` to `dn`, stopping at `lim`. */
// local
function xaAirOptLicmVarsCnt(vs: unknown, dn: unknown, msub: unknown, cnt: bigint, lim: bigint): bigint {
  if (((vs === null) || (cnt >= lim))) {
    return cnt;
  } else if (al_equal(xaAirOptLicmResolve(head(vs), msub, 0n), dn)) {
    return xaAirOptLicmVarsCnt(tail(vs), dn, msub, al_wrap((cnt + 1n)), lim);
  } else {
    return xaAirOptLicmVarsCnt(tail(vs), dn, msub, cnt, lim);
  }
}

/** Counts total non-cold loop reads of `dn` up to cap `lim`. */
// local
function xaAirOptLicmUseCnt(dn: unknown, bids: unknown, bm: unknown, blocks: unknown, msub: unknown, cnt: bigint, lim: bigint): bigint {
  if (((bids === null) || (cnt >= lim))) {
    return cnt;
  } else {
    const b = head(bids);
    const blk = al_vec_ref(blocks, b);
    if (al_truthy(xaAirOptLicmTagP(xaAirBlkAttrs(blk), "cold"))) {
      return xaAirOptLicmUseCnt(dn, tail(bids), bm, blocks, msub, cnt, lim);
    } else {
      const iv = (bm.get(b) ?? null);
      return xaAirOptLicmUseCnt(dn, tail(bids), bm, blocks, msub, xaAirOptLicmInstsRcnt(iv, 0n, al_len(iv), dn, msub, cnt, lim), lim);
    }
  }
}

/** Tail-recursive walk backing `xa-air-opt-licm-trim-opt`. */
// local
function xaAirOptLicmTrimOptLoop(us: unknown, groups: unknown, msub: unknown, opt: unknown, bids: unknown, bm: unknown, blocks: unknown): unknown {
  if (((us === null) || (al_len(opt) === 0n))) {
    return opt;
  } else {
    const ins = head(us);
    const dn = nth(0n, head(xaAirInstDsts(ins)));
    const inOpt = al_bool(opt.has(dn));
    const ldP = (
      al_truthy(inOpt)
        ? al_eq(xaAirOptLicmOpClass(xaAirOptLicmOpstr(xaAirInstOp(ins))), sym("load"))
        : null
    );
    const lutP = (
      al_truthy(inOpt)
        ? (
          (!al_truthy(ldP))
            ? (al_truthy(xaAirOptLicmDconstP(ins)) ? xaAirOptLicmLutStrP(ins) : null)
            : null
        )
        : null
    );
    const promo = al_or(
      (
        al_truthy(ldP)
          ? (
            pairp((groups.get(dn) ?? null)) ||
            al_bool((xaAirOptLicmUseBlks(dn, bids, bm, blocks, msub, 0n) >= 3n))
          )
          : null
      ),
      () => (
        al_truthy(lutP)
          ? al_bool((xaAirOptLicmUseCnt(dn, bids, bm, blocks, msub, 0n, 4n) >= 4n))
          : null
      )
    );
    return xaAirOptLicmTrimOptLoop(tail(us), groups, msub, (al_truthy(promo) ? mapDel(opt, dn) : opt), bids, bm, blocks);
  }
}

/** True when `xnm` is a provably narrow `i64` (`|x| <= 2^50`) so `(x << 3) + 8*k` (|8*k| <= 2^40) never wraps `i64`. */
// local
function xaAirOptLNarrow50P(xnm: unknown, valtbl: unknown, blocks: unknown, depth: bigint): boolean {
  if ((depth >= 3n)) {
    return null;
  } else {
    const ent = (valtbl.get(xnm) ?? null);
    const dty = ((pairp(ent) && (!(nth(1n, ent) === null))) ? al_str(nth(1n, ent)) : "");
    const dop = ((pairp(ent) && (!(nth(5n, ent) === null))) ? al_str(nth(5n, ent)) : "");
    if ((!(al_equal(dty, "i64")))) {
      return null;
    } else if ((al_equal(dop, "l.sext") || al_equal(dop, "l.zext"))) {
      const site = xaAirOptLicmSite(xnm, valtbl, blocks);
      const sargs = (((!(site === null)) && (!(nth(1n, site) === null))) ? xaAirInstArgs(nth(1n, site)) : null);
      const srcOp = ((pairp(sargs) && al_eq(xaAirVOpTag(head(sargs)), sym("imm-type")) && pairp(tail(sargs))) ? nth(1n, sargs) : (pairp(sargs) ? head(sargs) : null));
      const sw = ((srcOp === null) ? 0n : xaAirOptKbWidth(xaAirVOpType(srcOp, valtbl)));
      return (al_bool((sw > 0n)) && al_bool((sw <= 32n)));
    } else if (al_equal(dop, "l.and")) {
      const site = xaAirOptLicmSite(xnm, valtbl, blocks);
      const sargs = (((!(site === null)) && (!(nth(1n, site) === null))) ? xaAirInstArgs(nth(1n, site)) : null);
      return (
        pairp(sargs) &&
        (
          pairp(tail(sargs)) &&
          (
            (
              al_eq(xaAirVOpTag(nth(0n, sargs)), sym("imm-i")) &&
              (
                al_bool((xaAirVOpArg1(nth(0n, sargs)) >= 0n)) &&
                al_bool((xaAirVOpArg1(nth(0n, sargs)) <= 1125899906842624n))
              )
            ) ||
            (
              al_eq(xaAirVOpTag(nth(1n, sargs)), sym("imm-i")) &&
              (
                al_bool((xaAirVOpArg1(nth(1n, sargs)) >= 0n)) &&
                al_bool((xaAirVOpArg1(nth(1n, sargs)) <= 1125899906842624n))
              )
            )
          )
        )
      );
    } else if (al_equal(dop, "l.sar")) {
      const site = xaAirOptLicmSite(xnm, valtbl, blocks);
      const sargs = (((!(site === null)) && (!(nth(1n, site) === null))) ? xaAirInstArgs(nth(1n, site)) : null);
      return (
        pairp(sargs)
          ? (
            pairp(tail(sargs))
              ? al_or(
                (
                  al_eq(xaAirVOpTag(nth(1n, sargs)), sym("imm-i"))
                    ? (
                      al_truthy(xaAirLFixnumFits(xaAirVOpArg1(nth(1n, sargs))))
                        ? al_bool(((xaAirVOpArg1(nth(1n, sargs)) & 63n) >= 13n))
                        : null
                    )
                    : null
                ),
                () => (
                  al_eq(xaAirVOpTag(nth(0n, sargs)), sym("var"))
                    ? xaAirOptLNarrow50P(xaAirVOpArg1(nth(0n, sargs)), valtbl, blocks, al_wrap((depth + 1n)))
                    : null
                )
              )
              : null
          )
          : null
      );
    } else if (al_equal(dop, "l.shr")) {
      const site = xaAirOptLicmSite(xnm, valtbl, blocks);
      const sargs = (((!(site === null)) && (!(nth(1n, site) === null))) ? xaAirInstArgs(nth(1n, site)) : null);
      return (
        pairp(sargs)
          ? (
            pairp(tail(sargs))
              ? (
                al_eq(xaAirVOpTag(nth(1n, sargs)), sym("imm-i"))
                  ? (
                    al_truthy(xaAirLFixnumFits(xaAirVOpArg1(nth(1n, sargs))))
                      ? al_bool(((xaAirVOpArg1(nth(1n, sargs)) & 63n) >= 14n))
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

/** Extended `(l.sar (l.add (l.shl x 3) 8*k) 3)` -> `(l.add x k)` matcher for narrow50 `x` (sext/zext, masked, shifted). */
export function xaAirOptLMatchSar3AddExt(a0: unknown, defM: unknown, valtbl: unknown, blocks: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(a0), sym("var"))))) {
    return null;
  } else {
    const da = (defM.get(xaAirVOpArg1(a0)) ?? null);
    if ((!(pairp(da) && al_eq(head(da), sym("add-imm")) && al_eq(xaAirVOpTag(nth(1n, da)), sym("var"))))) {
      return null;
    } else {
      const k8 = nth(2n, da);
      const ds = (defM.get(xaAirVOpArg1(nth(1n, da))) ?? null);
      if ((numberp(k8) &&
        (!f64p(k8)) &&
        (al_mod(k8, 8n) === 0n) &&
        (k8 >= -1099511627776n) &&
        (k8 <= 1099511627775n) &&
        pairp(ds) &&
        al_eq(head(ds), sym("shl")) &&
        (nth(2n, ds) === 3n) &&
        al_eq(xaAirVOpTag(nth(1n, ds)), sym("var")) &&
        al_truthy(xaAirOptLNarrow50P(xaAirVOpArg1(nth(1n, ds)), valtbl, blocks, 0n)))) {
        return cons(nth(1n, ds), al_div(k8, 8n));
      } else {
        return null;
      }
    }
  }
}

/** True when `op` is a shift-factorable modular `i64` binary op (`l.or`/`l.and`/`l.xor`/`l.add`/`l.sub`). */
// local
function xaAirOptSfOpP(op: unknown): boolean {
  return (
    al_equal(op, "l.or") ||
    (
      al_equal(op, "l.and") ||
      (al_equal(op, "l.xor") || (al_equal(op, "l.add") || al_equal(op, "l.sub")))
    )
  );
}

/** Returns true when any block in `blocks[b..nb)` has an `l.shl` instruction (cross-block factoring candidate). */
// local
function xaAirOptSfHasCandP(blocks: readonly unknown[], b: bigint, nb: bigint): boolean {
  if ((b >= nb)) {
    return null;
  } else if (al_truthy((() => {
    const iv = xaAirBlkInsts(al_vec_ref(blocks, b));
    return xaAirOptSfHasShlIs(iv, 0n, al_len(iv));
  })())) {
    return true;
  } else {
    return xaAirOptSfHasCandP(blocks, al_wrap((b + 1n)), nb);
  }
}

// local
function xaAirOptSfHasShlIs(insts: readonly unknown[], i: bigint, n: bigint): boolean {
  if ((i >= n)) {
    return null;
  } else if (al_equal(xaAirOptLicmOpstr(xaAirInstOp(al_vec_ref(insts, i))), "l.shl")) {
    return true;
  } else {
    return xaAirOptSfHasShlIs(insts, al_wrap((i + 1n)), n);
  }
}

/** Collect SSA vars that feed a `l.sar _ 3` (directly or through pure `sf-op` chains) in reverse-RPO. */
// local
function xaAirOptSfSar3Uses(rrpo: unknown, blocks: readonly unknown[], acc: unknown): unknown {
  if ((rrpo === null)) {
    return acc;
  } else {
    const iv = xaAirBlkInsts(al_vec_ref(blocks, head(rrpo)));
    return xaAirOptSfSar3Uses(tail(rrpo), blocks, xaAirOptSfSar3Is(iv, al_wrap((al_len(iv) - 1n)), acc));
  }
}

/** Counts direct `(l.sar v 3)` uses and propagates transitive shift-factor demand backward over one block. */
// local
function xaAirOptSfSar3Is(insts: readonly unknown[], i: bigint, acc: unknown): unknown {
  if ((i < 0n)) {
    return acc;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = xaAirOptLicmOpstr(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const dsts = xaAirInstDsts(ins);
    const d0 = ((pairp(dsts) && (tail(dsts) === null)) ? xaAirVDstName(head(dsts)) : null);
    const acc1 = ((al_equal(op, "l.sar") &&
      pairp(args) &&
      pairp(tail(args)) &&
      al_eq(xaAirVOpTag(nth(0n, args)), sym("var")) &&
      al_equal(nth(1n, args), [sym("imm-i"), 3n])) ? (() => {
      const vn = xaAirVOpArg1(nth(0n, args));
      const c = (acc.get(vn) ?? null);
      return mapPut(acc, vn, (numberp(c) ? al_wrap((c + 1n)) : 1n));
    })() : (((!(d0 === null)) &&
      acc.has(d0) &&
      al_truthy(xaAirOptSfOpP(op)) &&
      pairp(args) &&
      pairp(tail(args))) ? (() => {
      const a0 = nth(0n, args);
      const a1 = nth(1n, args);
      const m1 = (al_eq(xaAirVOpTag(a0), sym("var")) ? mapPut(acc, xaAirVOpArg1(a0), true) : acc);
      if (al_eq(xaAirVOpTag(a1), sym("var"))) {
        return mapPut(m1, xaAirVOpArg1(a1), true);
      } else {
        return m1;
      }
    })() : acc));
    return xaAirOptSfSar3Is(insts, al_wrap((i - 1n)), acc1);
  }
}

/** Looks up an SSA variable's whole-function use count, returning 0 when absent. */
// local
function xaAirOptSfUses(usesM: unknown, vn: unknown): bigint {
  const c = (usesM.get(vn) ?? null);
  if ((c === null)) {
    return 0n;
  } else {
    return c;
  }
}

/** Updates `fit61-m` (and `fit60-m` via 2nd map) for one `i64` instruction whose output provably fits signed 61 bits (or ±2^58). */
// local
function xaAirOptSfTrackFit61(d0: unknown, op: unknown, args: unknown, valtbl: unknown, fit61M: unknown, fit60M: unknown, ltM: unknown, ge0M: unknown): unknown {
  const f61 = ((al_equal(op, "l.ctz") || al_equal(op, "l.clz") || al_equal(op, "l.popcnt")) ? mapPut(fit61M, d0, true) : (al_equal(op, "l.zext") ? (() => {
    const s = ((pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type"))) ? nth(1n, args) : head(args));
    const sty = ((s === null) ? "" : al_str(xaAirVOpType(s, valtbl)));
    if ((al_equal(sty, "b1") || al_equal(sty, "i8") || al_equal(sty, "i16") || al_equal(sty, "i32"))) {
      return mapPut(fit61M, d0, true);
    } else {
      return fit61M;
    }
  })() : (al_equal(op, "l.sext") ? (() => {
    const s = ((pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type"))) ? nth(1n, args) : head(args));
    const sty = ((s === null) ? "" : al_str(xaAirVOpType(s, valtbl)));
    if ((al_equal(sty, "i8") || al_equal(sty, "i16") || al_equal(sty, "i32"))) {
      return mapPut(fit61M, d0, true);
    } else {
      return fit61M;
    }
  })() : ((al_equal(op, "l.sar") && pairp(args) && pairp(tail(args))) ? (() => {
    const a0 = nth(0n, args);
    const a1 = nth(1n, args);
    if (((al_eq(xaAirVOpTag(a1), sym("imm-i")) &&
        al_truthy(xaAirLFixnumFits(xaAirVOpArg1(a1))) &&
        ((xaAirVOpArg1(a1) & 63n) >= 3n)) ||
      al_truthy(xaAirOptLOpFit61P(a0, fit61M, valtbl)))) {
      return mapPut(fit61M, d0, true);
    } else {
      return fit61M;
    }
  })() : ((al_equal(op, "l.shr") &&
    pairp(args) &&
    pairp(tail(args)) &&
    al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i")) &&
    al_truthy(xaAirLFixnumFits(xaAirVOpArg1(nth(1n, args)))) &&
    ((xaAirVOpArg1(nth(1n, args)) & 63n) >= 4n)) ? mapPut(fit61M, d0, true) : ((al_equal(op, "l.and") && pairp(args) && pairp(tail(args))) ? (() => {
    const a0 = nth(0n, args);
    const a1 = nth(1n, args);
    if (((al_eq(xaAirVOpTag(a0), sym("imm-i")) &&
        (xaAirVOpArg1(a0) >= 0n) &&
        (xaAirVOpArg1(a0) <= 1152921504606846975n)) ||
      (al_eq(xaAirVOpTag(a1), sym("imm-i")) &&
        (xaAirVOpArg1(a1) >= 0n) &&
        (xaAirVOpArg1(a1) <= 1152921504606846975n)) ||
      (al_truthy(xaAirOptLOpFit61P(a0, fit61M, valtbl)) &&
        al_truthy(xaAirOptLOpFit61P(a1, fit61M, valtbl))))) {
      return mapPut(fit61M, d0, true);
    } else {
      return fit61M;
    }
  })() : (((al_equal(op, "l.or") || al_equal(op, "l.xor")) &&
    pairp(args) &&
    pairp(tail(args)) &&
    al_truthy(xaAirOptLOpFit61P(nth(0n, args), fit61M, valtbl)) &&
    al_truthy(xaAirOptLOpFit61P(nth(1n, args), fit61M, valtbl))) ? mapPut(fit61M, d0, true) : (((al_equal(op, "l.add") || al_equal(op, "l.sub")) && pairp(args) && pairp(tail(args))) ? (() => {
    const a0 = nth(0n, args);
    const a1 = nth(1n, args);
    const sp = al_equal(op, "l.sub");
    const v = (al_eq(xaAirVOpTag(a0), sym("var")) ? xaAirVOpArg1(a0) : null);
    const k = (
      (al_eq(xaAirVOpTag(a1), sym("imm-i")) && al_truthy(xaAirOptKbWordP(xaAirVOpArg1(a1))))
        ? xaAirVOpArg1(a1)
        : null
    );
    if (((!(v === null)) && (!(k === null)) && fit60M.has(v) && (k >= -1048576n) && (k <= 1048576n))) {
      return mapPut(fit61M, d0, true);
    } else if (((!al_truthy(sp)) &&
      (!(v === null)) &&
      (!(k === null)) &&
      (k >= 1n) &&
      al_truthy((() => {
        const lm = (ltM.get(v) ?? null);
        return (numberp(lm) && al_bool((k <= lm)));
      })()))) {
      return mapPut(fit61M, d0, true);
    } else if ((al_truthy(sp) && (!(v === null)) && (!(k === null)) && (k >= 1n) && (k <= 64n) && ge0M.has(v))) {
      return mapPut(fit61M, d0, true);
    } else {
      return fit61M;
    }
  })() : fit61M))))))));
  const f60 = ((al_equal(op, "l.ctz") ||
    al_equal(op, "l.clz") ||
    al_equal(op, "l.popcnt") ||
    al_equal(op, "l.sext") ||
    al_equal(op, "l.zext")) ? (f61.has(d0) ? mapPut(fit60M, d0, true) : fit60M) : ((al_equal(op, "l.and") &&
    pairp(args) &&
    pairp(tail(args)) &&
    ((al_eq(xaAirVOpTag(nth(0n, args)), sym("imm-i")) &&
        (xaAirVOpArg1(nth(0n, args)) >= 0n) &&
        (xaAirVOpArg1(nth(0n, args)) <= 288230376151711743n)) ||
      (al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i")) &&
        (xaAirVOpArg1(nth(1n, args)) >= 0n) &&
        (xaAirVOpArg1(nth(1n, args)) <= 288230376151711743n)))) ? mapPut(fit60M, d0, true) : ((al_equal(op, "l.sar") &&
    pairp(args) &&
    pairp(tail(args)) &&
    al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i")) &&
    al_truthy(xaAirLFixnumFits(xaAirVOpArg1(nth(1n, args)))) &&
    ((xaAirVOpArg1(nth(1n, args)) & 63n) >= 6n)) ? mapPut(fit60M, d0, true) : fit60M)));
  return cons(f61, f60);
}

/**
 * True when `d0` (result of factoring an immediate across `l.shl _ k`) reaches a same-block cancellation (`l.sar 3`,
 * `l.eq`/`l.ne 0`, `l.loadx` for `k=2,3`, or a shifted binary combine), preventing no-op rewrites like `(x<<3)-8 -> (x-1)<<3`.
 */
// local
function xaAirOptSfImmPaysP(insts: readonly unknown[], i: bigint, n: bigint, d0: unknown, k: bigint): boolean {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = xaAirOptLicmOpstr(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const attrs = xaAirInstAttrs(ins);
    if ((!(al_truthy(xaAirOptLDpNoncallNogcP(op, attrs))))) {
      return null;
    } else if ((al_equal(op, "l.sar") &&
      (k === 3n) &&
      pairp(args) &&
      pairp(tail(args)) &&
      al_eq(xaAirVOpTag(nth(0n, args)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, args)), d0) &&
      al_equal(nth(1n, args), [sym("imm-i"), 3n]))) {
      return true;
    } else if (((al_equal(op, "l.eq") || al_equal(op, "l.ne")) &&
      (k === 3n) &&
      pairp(args) &&
      pairp(tail(args)) &&
      ((al_eq(xaAirVOpTag(nth(0n, args)), sym("var")) &&
          al_equal(xaAirVOpArg1(nth(0n, args)), d0) &&
          al_equal(nth(1n, args), [sym("imm-i"), 0n])) ||
        (al_eq(xaAirVOpTag(nth(1n, args)), sym("var")) &&
          al_equal(xaAirVOpArg1(nth(1n, args)), d0) &&
          al_equal(nth(0n, args), [sym("imm-i"), 0n]))))) {
      return true;
    } else if ((al_equal(op, "l.loadx") &&
      ((k === 2n) || (k === 3n)) &&
      (xaListLen(args) >= 4n) &&
      al_eq(xaAirVOpTag(nth(2n, args)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(2n, args)), d0) &&
      al_equal(nth(3n, args), [sym("imm-i"), 1n]))) {
      return true;
    } else if ((al_truthy(xaAirOptSfOpP(op)) &&
      (attrs === null) &&
      pairp(args) &&
      pairp(tail(args)) &&
      ((al_eq(xaAirVOpTag(nth(0n, args)), sym("var")) && al_equal(xaAirVOpArg1(nth(0n, args)), d0)) ||
        (al_eq(xaAirVOpTag(nth(1n, args)), sym("var")) && al_equal(xaAirVOpArg1(nth(1n, args)), d0))))) {
      const dsts = xaAirInstDsts(ins);
      if ((pairp(dsts) && (tail(dsts) === null))) {
        const a0 = nth(0n, args);
        const a1 = nth(1n, args);
        if ((al_eq(xaAirVOpTag(a0), sym("var")) && al_eq(xaAirVOpTag(a1), sym("var")))) {
          return xaAirOptSfDefShlKP(insts, 0n, n, xaAirVOpArg1((al_equal(xaAirVOpArg1(a0), d0) ? a1 : a0)), k);
        } else {
          return xaAirOptSfImmPaysP(insts, al_wrap((i + 1n)), n, xaAirVDstName(head(dsts)), k);
        }
      } else {
        return null;
      }
    } else {
      return xaAirOptSfImmPaysP(insts, al_wrap((i + 1n)), n, d0, k);
    }
  }
}

/**
 * True when `o` is defined in `insts[i..n)` by `(l.shl _ (i k))`: only a genuinely shifted partner makes a combine pay
 * (a combine with a tagged word would reassociate `(x<<k) - c` into a form whose tag0 result no checker can prove).
 */
// local
function xaAirOptSfDefShlKP(insts: readonly unknown[], i: bigint, n: bigint, o: unknown, k: bigint): boolean {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(insts, i);
    const ds = xaAirInstDsts(ins);
    const as = xaAirInstArgs(ins);
    if ((pairp(ds) && (tail(ds) === null) && al_equal(xaAirVDstName(head(ds)), o))) {
      return (
        al_equal(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.shl") &&
        (pairp(as) && (pairp(tail(as)) && al_equal(nth(1n, as), [sym("imm-i"), k])))
      );
    } else {
      return xaAirOptSfDefShlKP(insts, al_wrap((i + 1n)), n, o, k);
    }
  }
}

/** Matches `(= (d0 i64) (op a0 a1))` for shift factoring: returns `('bin x y k)` or `('imm-r x c2 k)` or `('imm-l c2 y k)` or nil. */
// local
function xaAirOptSfMatchBit(d0: unknown, op: unknown, a0: unknown, a1: unknown, usesM: unknown, shlM: unknown, sar3M: unknown, insts: unknown, i: bigint, n: bigint): unknown {
  const t0 = xaAirVOpTag(a0);
  const t1 = xaAirVOpTag(a1);
  const v0 = (al_eq(t0, sym("var")) ? xaAirVOpArg1(a0) : null);
  const v1 = (al_eq(t1, sym("var")) ? xaAirVOpArg1(a1) : null);
  const s0 = ((v0 === null) ? null : (shlM.get(v0) ?? null));
  const s1 = ((v1 === null) ? null : (shlM.get(v1) ?? null));
  const ud = xaAirOptSfUses(usesM, d0);
  const sc = (sar3M.get(d0) ?? null);
  const allSar3 = (al_bool((ud >= 1n)) && (numberp(sc) && al_bool((sc === ud))));
  if (((!(s0 === null)) && (!(s1 === null)) && (tail(s0) === tail(s1)))) {
    const u0 = xaAirOptSfUses(usesM, v0);
    const u1 = xaAirOptSfUses(usesM, v1);
    if ((((u0 <= 1n) && (u1 <= 1n)) ||
      (((u0 <= 1n) || (u1 <= 1n)) && (ud <= 1n)) ||
      ((tail(s0) === 3n) && al_truthy(allSar3)))) {
      return [sym("bin"), head(s0), head(s1), tail(s0)];
    } else {
      return null;
    }
  } else if (((!(s0 === null)) &&
    al_eq(t1, sym("imm-i")) &&
    (((tail(s0) === 3n) && (al_truthy(allSar3) || ((ud <= 1n) && sar3M.has(d0)))) ||
      ((ud <= 1n) &&
        (xaAirOptSfUses(usesM, v0) <= 1n) &&
        al_truthy(xaAirOptSfImmPaysP(insts, al_wrap((i + 1n)), n, d0, tail(s0))))))) {
    const c = xaAirVOpArg1(a1);
    const k = tail(s0);
    if ((al_truthy(xaAirOptKbWordP(c)) && (al_mod(c, xaAirOptKbPow2(k)) === 0n))) {
      return [sym("imm-r"), head(s0), xaAirDpSarExact(c, k), k];
    } else {
      return null;
    }
  } else if (((!(s1 === null)) &&
    al_eq(t0, sym("imm-i")) &&
    (((tail(s1) === 3n) && (al_truthy(allSar3) || ((ud <= 1n) && sar3M.has(d0)))) ||
      ((ud <= 1n) &&
        (xaAirOptSfUses(usesM, v1) <= 1n) &&
        al_truthy(xaAirOptSfImmPaysP(insts, al_wrap((i + 1n)), n, d0, tail(s1))))))) {
    const c = xaAirVOpArg1(a0);
    const k = tail(s1);
    if ((al_truthy(xaAirOptKbWordP(c)) && (al_mod(c, xaAirOptKbPow2(k)) === 0n))) {
      return [sym("imm-l"), xaAirDpSarExact(c, k), head(s1), k];
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** True when `l.sext`/`l.zext` extends a strictly sub-64-bit source (`i8`/`i16`/`i32`, plus `b1` for `l.zext`). */
// local
function xaAirOptSfNarrowExtP(op: unknown, args: unknown, valtbl: unknown): unknown {
  const s = ((pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type"))) ? nth(1n, args) : (pairp(args) ? head(args) : null));
  const sty = ((s === null) ? "" : al_str(xaAirVOpType(s, valtbl)));
  if (al_equal(op, "l.sext")) {
    return (al_equal(sty, "i8") || (al_equal(sty, "i16") || al_equal(sty, "i32")));
  } else if (al_equal(op, "l.zext")) {
    return (al_equal(sty, "b1") || (al_equal(sty, "i8") || (al_equal(sty, "i16") || al_equal(sty, "i32"))));
  } else {
    return null;
  }
}

/** True when `i64` word `w` (shifted by 3 for `l.fix.word`) satisfies `w >> 3 in [-2^58, 2^58 - 1]`. */
// local
function xaAirOptSfW60P(w: unknown, blocks: unknown, valtbl: unknown): unknown {
  const st = xaAirOptLicmSite(w, valtbl, blocks);
  const ins = (pairp(st) ? nth(1n, st) : null);
  const op = ((ins === null) ? "" : xaAirOptLicmOpstr(xaAirInstOp(ins)));
  const as = ((ins === null) ? null : xaAirInstArgs(ins));
  if ((al_equal(op, "l.and") &&
    pairp(as) &&
    pairp(tail(as)) &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")))) {
    const m = xaAirVOpArg1(nth(1n, as));
    return (
      al_truthy(xaAirOptKbWordP(m))
        ? (al_bool((m >= 0n)) && al_bool((m <= 2305843009213693951n)))
        : null
    );
  } else if ((al_equal(op, "l.shl") &&
    pairp(as) &&
    pairp(tail(as)) &&
    al_equal(nth(1n, as), [sym("imm-i"), 3n]) &&
    al_eq(xaAirVOpTag(nth(0n, as)), sym("var")))) {
    const st3 = xaAirOptLicmSite(xaAirVOpArg1(nth(0n, as)), valtbl, blocks);
    const i3 = (pairp(st3) ? nth(1n, st3) : null);
    const op3 = ((i3 === null) ? "" : xaAirOptLicmOpstr(xaAirInstOp(i3)));
    const a3 = ((i3 === null) ? null : xaAirInstArgs(i3));
    return al_or(
      xaAirOptSfNarrowExtP(op3, a3, valtbl),
      () => (
        al_equal(op3, "l.ctz")
          ? true
          : (
            al_equal(op3, "l.clz")
              ? true
              : (
                al_equal(op3, "l.popcnt")
                  ? true
                  : al_or(
                    (
                      al_equal(op3, "l.and")
                        ? (
                          pairp(a3)
                            ? (
                              pairp(tail(a3))
                                ? (
                                  al_eq(xaAirVOpTag(nth(1n, a3)), sym("imm-i"))
                                    ? (
                                      al_truthy(xaAirOptKbWordP(xaAirVOpArg1(nth(1n, a3))))
                                        ? (
                                          al_bool((xaAirVOpArg1(nth(1n, a3)) >= 0n)) &&
                                          al_bool((xaAirVOpArg1(nth(1n, a3)) <= 288230376151711743n))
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
                    ),
                    () => (
                      al_equal(op3, "l.sar")
                        ? (
                          pairp(a3)
                            ? (
                              pairp(tail(a3))
                                ? (
                                  al_eq(xaAirVOpTag(nth(1n, a3)), sym("imm-i"))
                                    ? (
                                      al_truthy(xaAirLFixnumFits(xaAirVOpArg1(nth(1n, a3))))
                                        ? al_bool(((xaAirVOpArg1(nth(1n, a3)) & 63n) >= 6n))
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
              )
          )
      )
    );
  } else {
    return null;
  }
}

/** True when `val (fix)` var `q` is provably in `[-2^58, 2^58 - 1]` (via `(range)` fact or join of `l.fix.word(w60)` edges). */
// local
function xaAirOptSfVfix60P(q: unknown, blocks: unknown, nb: unknown, valtbl: unknown, instTgts: unknown, incM: unknown): unknown {
  const rg = xaAirOptKbParamRng(xaAirVValFacts(q, valtbl));
  if ((pairp(rg) && (head(rg) >= -288230376151711744n) && (tail(rg) <= 288230376151711743n))) {
    return true;
  } else {
    const st = xaAirOptLicmSite(q, valtbl, blocks);
    if ((st === null)) {
      return null;
    } else if ((!(nth(1n, st) === null))) {
      const ins = nth(1n, st);
      const as = xaAirInstArgs(ins);
      return (
        al_equal(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.fix.word")
          ? (
            pairp(as)
              ? (
                al_eq(xaAirVOpTag(head(as)), sym("var"))
                  ? xaAirOptSfW60P(xaAirVOpArg1(head(as)), blocks, valtbl)
                  : null
              )
              : null
          )
          : null
      );
    } else if ((nth(0n, st) > 0n)) {
      const blk = al_vec_ref(blocks, nth(0n, st));
      const bn = al_str(xaAirBlkName(blk));
      const bad = al_or(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler"), () => al_bool(instTgts.has(bn)));
      const pos = (al_truthy(bad) ? -1n : xaAirOptSfParamPos(xaAirBlkParams(blk), q, 0n));
      const eds = ((pos >= 0n) ? xaAirSroaIncPos((incM.get(bn) ?? null), pos, null) : null);
      return (pairp(eds) ? xaAirOptSfVfix60EdsOk(eds, q, blocks, valtbl) : null);
    } else {
      return null;
    }
  }
}

/** Returns the 0-based parameter slot index of `q` in `ps`, or -1 when absent. */
export function xaAirOptSfParamPos(ps: unknown, q: unknown, j: bigint): unknown {
  if ((ps === null)) {
    return -1n;
  } else if (al_equal(xaAirVParamName(head(ps)), q)) {
    return j;
  } else {
    return xaAirOptSfParamPos(tail(ps), q, al_wrap((j + 1n)));
  }
}

/** Verifies every non-self incoming edge of a `val (fix)` join param satisfies the `[-2^58, 2^58-1]` bound. */
// local
function xaAirOptSfVfix60EdsOk(eds: unknown, q: unknown, blocks: unknown, valtbl: unknown): unknown {
  if ((eds === null)) {
    return true;
  } else {
    const a = tail(head(eds));
    const av = (al_eq(xaAirVOpTag(a), sym("var")) ? xaAirVOpArg1(a) : null);
    if ((av === null)) {
      return null;
    } else if (al_equal(av, q)) {
      return xaAirOptSfVfix60EdsOk(tail(eds), q, blocks, valtbl);
    } else {
      const rg = xaAirOptKbParamRng(xaAirVValFacts(av, valtbl));
      const ok = (
        (pairp(rg) && (head(rg) >= -288230376151711744n) && (tail(rg) <= 288230376151711743n))
          ? true
          : (() => {
            const st = xaAirOptLicmSite(av, valtbl, blocks);
            const ins = (pairp(st) ? nth(1n, st) : null);
            const as = ((ins === null) ? null : xaAirInstArgs(ins));
            return (
              (!(ins === null))
                ? (
                  al_equal(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.fix.word")
                    ? (
                      pairp(as)
                        ? (
                          al_eq(xaAirVOpTag(head(as)), sym("var"))
                            ? xaAirOptSfW60P(xaAirVOpArg1(head(as)), blocks, valtbl)
                            : null
                        )
                        : null
                    )
                    : null
                )
                : null
            );
          })()
      );
      return (al_truthy(ok) ? xaAirOptSfVfix60EdsOk(tail(eds), q, blocks, valtbl) : null);
    }
  }
}

/** Check whether every incoming edge arg to `(bn, pos)` (ignoring self-id `pn`) is `fit61` (`mode=0`) or `fit60` (`mode=1`). */
// local
function xaAirOptSfBpFitP(eds: unknown, pn: unknown, blocks: readonly unknown[], nb: bigint, valtbl: unknown, instTgts: unknown, incM: unknown, mode: bigint): unknown {
  return (pairp(eds) ? xaAirOptSfBpEdsOk(eds, pn, blocks, nb, valtbl, instTgts, incM, mode) : null);
}

/** Verifies every non-self incoming edge of an `i64` block param satisfies `fit61` (`mode=0`) or `fit60` (`mode=1`). */
// local
function xaAirOptSfBpEdsOk(eds: unknown, pn: unknown, blocks: unknown, nb: bigint, valtbl: unknown, instTgts: unknown, incM: unknown, mode: bigint): unknown {
  if ((eds === null)) {
    return true;
  } else {
    const a = tail(head(eds));
    const tg = xaAirVOpTag(a);
    if ((al_eq(tg, sym("var")) && al_equal(xaAirVOpArg1(a), pn))) {
      return xaAirOptSfBpEdsOk(tail(eds), pn, blocks, nb, valtbl, instTgts, incM, mode);
    } else if (al_eq(tg, sym("imm-i"))) {
      const k = xaAirVOpArg1(a);
      return (
        al_truthy(xaAirOptKbWordP(k))
          ? (
            al_truthy((
              (mode === 0n)
                ? (al_bool((k >= -1152921504606846976n)) && al_bool((k <= 1152921504606846975n)))
                : (al_bool((k >= -288230376151711744n)) && al_bool((k <= 288230376151711743n)))
            ))
              ? xaAirOptSfBpEdsOk(tail(eds), pn, blocks, nb, valtbl, instTgts, incM, mode)
              : null
          )
          : null
      );
    } else if (al_eq(tg, sym("var"))) {
      const st = xaAirOptLicmSite(xaAirVOpArg1(a), valtbl, blocks);
      const ins = (pairp(st) ? nth(1n, st) : null);
      const op = ((ins === null) ? "" : xaAirOptLicmOpstr(xaAirInstOp(ins)));
      const as = ((ins === null) ? null : xaAirInstArgs(ins));
      const ok = ((al_equal(op, "l.sar") &&
        pairp(as) &&
        pairp(tail(as)) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i"))) ? (() => {
        const k = xaAirVOpArg1(nth(1n, as));
        return (
          al_truthy(xaAirLFixnumFits(k))
            ? (
              (mode === 0n)
                ? al_bool(((k & 63n) >= 3n))
                : (
                  ((k & 63n) >= 6n)
                    ? true
                    : (
                      ((k & 63n) >= 3n)
                        ? (
                          al_eq(xaAirVOpTag(nth(0n, as)), sym("var"))
                            ? (() => {
                              const wn = xaAirVOpArg1(nth(0n, as));
                              const st2 = xaAirOptLicmSite(wn, valtbl, blocks);
                              const i2 = (pairp(st2) ? nth(1n, st2) : null);
                              const op2 = ((i2 === null) ? "" : xaAirOptLicmOpstr(xaAirInstOp(i2)));
                              const a2 = ((i2 === null) ? null : xaAirInstArgs(i2));
                              return al_or(
                                xaAirOptSfW60P(wn, blocks, valtbl),
                                () => (
                                  al_equal(op2, "l.val.bits")
                                    ? (
                                      pairp(a2)
                                        ? (
                                          al_eq(xaAirVOpTag(head(a2)), sym("var"))
                                            ? xaAirOptSfVfix60P(xaAirVOpArg1(head(a2)), blocks, nb, valtbl, instTgts, incM)
                                            : null
                                        )
                                        : null
                                    )
                                    : null
                                )
                              );
                            })()
                            : null
                        )
                        : null
                    )
                )
            )
            : null
        );
      })() : (al_truthy(xaAirOptSfNarrowExtP(op, as, valtbl)) ? true : ((al_equal(op, "l.and") &&
        pairp(as) &&
        pairp(tail(as)) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i"))) ? (() => {
        const m = xaAirVOpArg1(nth(1n, as));
        return (
          al_truthy(xaAirOptKbWordP(m))
            ? (
              al_bool((m >= 0n)) &&
              al_bool((m <= ((mode === 0n) ? 1152921504606846975n : 288230376151711743n)))
            )
            : null
        );
      })() : null)));
      return (
        al_truthy(ok)
          ? xaAirOptSfBpEdsOk(tail(eds), pn, blocks, nb, valtbl, instTgts, incM, mode)
          : null
      );
    } else {
      return null;
    }
  }
}

/** Seed `fit61-m` and `fit60-m` for `i64` block params of block `blk`. */
// local
function xaAirOptSfSeedBps(bn: unknown, bps: unknown, j: bigint, blocks: unknown, nb: unknown, valtbl: unknown, instTgts: unknown, incM: unknown, f61: unknown, f60: unknown): unknown {
  if ((bps === null)) {
    return cons(f61, f60);
  } else {
    const p = head(bps);
    const pn = xaAirVParamName(p);
    const pty = al_str(xaAirVParamType(p));
    const eds = (al_equal(pty, "i64") ? xaAirSroaIncPos((incM.get(bn) ?? null), j, null) : null);
    const ok61 = (
      al_equal(pty, "i64")
        ? xaAirOptSfBpFitP(eds, pn, blocks, nb, valtbl, instTgts, incM, 0n)
        : null
    );
    const ok60 = (al_truthy(ok61) ? xaAirOptSfBpFitP(eds, pn, blocks, nb, valtbl, instTgts, incM, 1n) : null);
    return xaAirOptSfSeedBps(bn, tail(bps), al_wrap((j + 1n)), blocks, nb, valtbl, instTgts, incM, (al_truthy(ok61) ? mapPut(f61, pn, true) : f61), (al_truthy(ok60) ? mapPut(f60, pn, true) : f60));
  }
}

/** Factors `(l.shl _ k)` through `l.or`/`l.and`/`l.xor`/`l.add`/`l.sub`, cancels `(l.sar (l.shl fit61 3) 3)`, and untags `shl3` cmps. */
// local
function xaAirOptSfInsts(insts: readonly unknown[], i: bigint, n: bigint, valtbl: unknown, usesM: unknown, sar3M: unknown, shlM: unknown, fit61M: unknown, fit60M: unknown, ltM: unknown, ge0M: unknown, cmM: unknown, lenM: unknown, akM: unknown, subst: unknown, tid: bigint, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [
      (al_truthy(chg) ? xaAirListToVec(reverse(acc)) : insts),
      subst,
      tid,
      chg,
      shlM,
      fit61M,
      fit60M,
      ltM,
      ge0M,
      cmM,
      lenM,
      akM
    ];
  } else {
    const orig = al_vec_ref(insts, i);
    const ins = ((al_len(subst) === 0n) ? orig : xaAirOptSubstInst(orig, subst));
    const schg = (al_truthy(chg) ? chg : al_bool((!(al_eq(orig, ins)))));
    const op = xaAirOptLicmOpstr(xaAirInstOp(ins));
    const dsts = xaAirInstDsts(ins);
    const args = xaAirInstArgs(ins);
    const attrs = xaAirInstAttrs(ins);
    const facts = xaAirInstFacts(ins);
    const one = (pairp(dsts) && al_bool((tail(dsts) === null)));
    const d0 = (al_truthy(one) ? xaAirVDstName(head(dsts)) : null);
    const dty = (al_truthy(one) ? al_str(xaAirVParamType(head(dsts))) : "");
    const shl0 = shlM;
    const fp = (
      (al_truthy(one) && al_equal(dty, "i64"))
        ? xaAirOptSfTrackFit61(d0, op, args, valtbl, fit61M, fit60M, ltM, ge0M)
        : cons(fit61M, fit60M)
    );
    const fit1 = head(fp);
    const fit01 = tail(fp);
    const len1 = (
      (al_truthy(one) &&
        al_equal(dty, "i64") &&
        al_equal(op, "l.load") &&
        al_truthy(xaAirOptLicmVecLenArgsP(args, valtbl)))
        ? mapPut(lenM, d0, true)
        : lenM
    );
    const ak1 = (
      (al_truthy(one) &&
        al_equal(dty, "i64") &&
        al_equal(op, "l.add") &&
        pairp(args) &&
        pairp(tail(args)) &&
        al_eq(xaAirVOpTag(nth(0n, args)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i")) &&
        al_truthy(xaAirOptKbWordP(xaAirVOpArg1(nth(1n, args)))) &&
        (xaAirVOpArg1(nth(1n, args)) >= 1n) &&
        (xaAirVOpArg1(nth(1n, args)) <= 64n))
        ? mapPut(akM, d0, cons(xaAirVOpArg1(nth(0n, args)), xaAirVOpArg1(nth(1n, args))))
        : akM
    );
    const kacc = (al_truthy(chg) ? cons(ins, acc) : (al_truthy(schg) ? cons(ins, xaAirOptGvnPrefix(insts, 0n, i, null)) : null));
    if ((al_truthy(one) &&
      al_equal(dty, "i64") &&
      (attrs === null) &&
      (facts === null) &&
      al_equal(op, "l.shl") &&
      pairp(args) &&
      pairp(tail(args)) &&
      al_eq(xaAirVOpTag(nth(0n, args)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i")) &&
      al_equal(al_str(xaAirVOpType(nth(0n, args), valtbl)), "i64") &&
      al_truthy((() => {
        const k = xaAirVOpArg1(nth(1n, args));
        return (numberp(k) && (al_bool((!f64p(k))) && (al_bool((k >= 1n)) && al_bool((k <= 62n)))));
      })()))) {
      return xaAirOptSfInsts(insts, al_wrap((i + 1n)), n, valtbl, usesM, sar3M, mapPut(shl0, d0, cons(nth(0n, args), xaAirVOpArg1(nth(1n, args)))), fit1, fit01, ltM, ge0M, cmM, len1, ak1, subst, tid, kacc, schg);
    } else if ((al_truthy(one) &&
      al_equal(dty, "i64") &&
      (attrs === null) &&
      (facts === null) &&
      (al_len(shl0) > 0n) &&
      al_truthy(xaAirOptSfOpP(op)) &&
      pairp(args) &&
      pairp(tail(args)))) {
      const m = xaAirOptSfMatchBit(d0, op, nth(0n, args), nth(1n, args), usesM, shl0, sar3M, insts, i, n);
      if ((m === null)) {
        return xaAirOptSfInsts(insts, al_wrap((i + 1n)), n, valtbl, usesM, sar3M, shl0, fit1, fit01, ltM, ge0M, cmM, len1, ak1, subst, tid, kacc, schg);
      } else {
        const fr = xaAirOptFreshVar("_sf_", tid, valtbl);
        const tv = head(fr);
        const mk = head(m);
        const xOp = (al_eq(mk, sym("imm-l")) ? [sym("imm-i"), nth(1n, m)] : nth(1n, m));
        const yOp = (al_eq(mk, sym("imm-r")) ? [sym("imm-i"), nth(2n, m)] : nth(2n, m));
        const k = nth(3n, m);
        const fp2 = xaAirOptSfTrackFit61(tv, op, [xOp, yOp], valtbl, fit1, fit01, ltM, ge0M);
        const needF61 = (al_bool((k === 3n)) && (al_equal(op, "l.add") || al_equal(op, "l.sub")));
        if ((al_truthy(needF61) && (!head(fp2).has(tv)))) {
          return xaAirOptSfInsts(insts, al_wrap((i + 1n)), n, valtbl, usesM, sar3M, shl0, fit1, fit01, ltM, ge0M, cmM, len1, ak1, subst, tid, kacc, schg);
        } else {
          const src = xaAirInstSrc(ins);
          const i1 = xaAirMkInst([[tv, "i64"]], op, [xOp, yOp], null, src, null);
          const i2 = xaAirMkInst(dsts, "l.shl", [[sym("var"), tv], [sym("imm-i"), k]], null, src, null);
          const ak2 = (
            (al_equal(op, "l.add") &&
              al_eq(xaAirVOpTag(xOp), sym("var")) &&
              al_eq(xaAirVOpTag(yOp), sym("imm-i")) &&
              (xaAirVOpArg1(yOp) >= 1n) &&
              (xaAirVOpArg1(yOp) <= 64n))
              ? mapPut(ak1, tv, cons(xaAirVOpArg1(xOp), xaAirVOpArg1(yOp)))
              : ak1
          );
          const acc0 = (al_truthy(chg) ? acc : xaAirOptGvnPrefix(insts, 0n, i, null));
          return xaAirOptSfInsts(insts, al_wrap((i + 1n)), n, valtbl, usesM, sar3M, mapPut(shl0, d0, cons([sym("var"), tv], k)), head(fp2), tail(fp2), ltM, ge0M, cmM, len1, ak2, subst, tail(fr), cons(i2, cons(i1, acc0)), true);
        }
      }
    } else if ((al_truthy(one) &&
      al_equal(dty, "i64") &&
      (attrs === null) &&
      (facts === null) &&
      (al_len(shl0) > 0n) &&
      al_equal(op, "l.sar") &&
      pairp(args) &&
      pairp(tail(args)) &&
      al_eq(xaAirVOpTag(nth(0n, args)), sym("var")) &&
      al_equal(nth(1n, args), [sym("imm-i"), 3n]))) {
      const s0 = (shl0.get(xaAirVOpArg1(nth(0n, args))) ?? null);
      if (((!(s0 === null)) && (tail(s0) === 3n) && al_truthy(xaAirOptLOpFit61P(head(s0), fit1, valtbl)))) {
        return xaAirOptSfInsts(insts, al_wrap((i + 1n)), n, valtbl, usesM, sar3M, shl0, fit1, fit01, ltM, ge0M, cmM, len1, ak1, mapPut(subst, d0, head(s0)), tid, (al_truthy(chg) ? acc : xaAirOptGvnPrefix(insts, 0n, i, null)), true);
      } else {
        return xaAirOptSfInsts(insts, al_wrap((i + 1n)), n, valtbl, usesM, sar3M, shl0, fit1, fit01, ltM, ge0M, cmM, len1, ak1, subst, tid, kacc, schg);
      }
    } else if ((al_truthy(one) &&
      al_equal(dty, "b1") &&
      al_truthy(xaAirOptLSrCmpAttrsOkP(attrs)) &&
      pairp(args) &&
      pairp(tail(args)) &&
      (al_equal(op, "l.eq") ||
        al_equal(op, "l.ne") ||
        al_equal(op, "l.lt") ||
        al_equal(op, "l.le") ||
        al_equal(op, "l.gt") ||
        al_equal(op, "l.ge") ||
        al_equal(op, "l.ult")))) {
      const a0 = nth(0n, args);
      const a1 = nth(1n, args);
      const s0 = (
        ((!(al_equal(op, "l.ult"))) && al_eq(xaAirVOpTag(a0), sym("var")))
          ? (shl0.get(xaAirVOpArg1(a0)) ?? null)
          : null
      );
      const s1 = (
        ((!(al_equal(op, "l.ult"))) && al_eq(xaAirVOpTag(a1), sym("var")))
          ? (shl0.get(xaAirVOpArg1(a1)) ?? null)
          : null
      );
      const ok0 = (
        (!(s0 === null))
          ? ((tail(s0) === 3n) ? xaAirOptLOpFit61P(head(s0), fit1, valtbl) : null)
          : null
      );
      const ok1 = (
        (!(s1 === null))
          ? ((tail(s1) === 3n) ? xaAirOptLOpFit61P(head(s1), fit1, valtbl) : null)
          : null
      );
      const nargs = ((al_truthy(ok0) && al_truthy(ok1)) ? [head(s0), head(s1)] : ((al_truthy(ok0) &&
        al_eq(xaAirVOpTag(a1), sym("imm-i")) &&
        al_truthy(xaAirOptKbWordP(xaAirVOpArg1(a1))) &&
        (al_mod(xaAirVOpArg1(a1), 8n) === 0n)) ? [head(s0), [sym("imm-i"), xaAirDpSarExact(xaAirVOpArg1(a1), 3n)]] : ((al_truthy(ok1) &&
        al_eq(xaAirVOpTag(a0), sym("imm-i")) &&
        al_truthy(xaAirOptKbWordP(xaAirVOpArg1(a0))) &&
        (al_mod(xaAirVOpArg1(a0), 8n) === 0n)) ? [[sym("imm-i"), xaAirDpSarExact(xaAirVOpArg1(a0), 3n)], head(s1)] : null)));
      const cm1 = mapPut(cmM, d0, [op, ((nargs === null) ? a0 : nth(0n, nargs)), ((nargs === null) ? a1 : nth(1n, nargs))]);
      if ((!(nargs === null))) {
        const nins = xaAirMkInst(dsts, op, nargs, facts, xaAirInstSrc(ins), null);
        return xaAirOptSfInsts(insts, al_wrap((i + 1n)), n, valtbl, usesM, sar3M, shl0, fit1, fit01, ltM, ge0M, cm1, len1, ak1, subst, tid, cons(nins, (al_truthy(chg) ? acc : xaAirOptGvnPrefix(insts, 0n, i, null))), true);
      } else {
        return xaAirOptSfInsts(insts, al_wrap((i + 1n)), n, valtbl, usesM, sar3M, shl0, fit1, fit01, ltM, ge0M, cm1, len1, ak1, subst, tid, kacc, schg);
      }
    } else {
      return xaAirOptSfInsts(insts, al_wrap((i + 1n)), n, valtbl, usesM, sar3M, shl0, fit1, fit01, ltM, ge0M, cmM, len1, ak1, subst, tid, kacc, schg);
    }
  }
}

/** Derive `(lt-m . ge0-m)` refinements along single-pred edge `from -> tgt` of `br c T F`. */
// local
function xaAirOptSfEdgeLt(ci: unknown, pol: unknown, ltM: unknown, ge0M: unknown, f61: unknown, lenM: unknown, akM: unknown): unknown {
  if ((!pairp(ci))) {
    return cons(ltM, ge0M);
  } else {
    const op0 = nth(0n, ci);
    const op = (al_truthy(pol) ? op0 : xaAirOptLDpNegCmp(op0));
    const a = nth(1n, ci);
    const b = nth(2n, ci);
    const av = (al_eq(xaAirVOpTag(a), sym("var")) ? xaAirVOpArg1(a) : null);
    const bv = (al_eq(xaAirVOpTag(b), sym("var")) ? xaAirVOpArg1(b) : null);
    if ((al_equal(op, "l.lt") && (!(av === null)) && (!(bv === null)) && f61.has(av) && f61.has(bv))) {
      const lt1 = ((ltM.has(av) && ((ltM.get(av) ?? null) >= 1n)) ? ltM : mapPut(ltM, av, 1n));
      const g1 = (ge0M.has(av) ? mapPut(ge0M, bv, true) : ge0M);
      return cons(lt1, g1);
    } else if ((al_equal(op, "l.gt") && (!(av === null)) && (!(bv === null)) && f61.has(av) && f61.has(bv))) {
      const lt1 = ((ltM.has(bv) && ((ltM.get(bv) ?? null) >= 1n)) ? ltM : mapPut(ltM, bv, 1n));
      const g1 = (ge0M.has(bv) ? mapPut(ge0M, av, true) : ge0M);
      return cons(lt1, g1);
    } else if ((al_equal(op, "l.ult") && (!(av === null)) && (!(bv === null)) && lenM.has(bv))) {
      const lt1 = ((ltM.has(av) && ((ltM.get(av) ?? null) >= 1n)) ? ltM : mapPut(ltM, av, 1n));
      const g1 = mapPut(ge0M, av, true);
      const ak = (akM.get(av) ?? null);
      if ((pairp(ak) && f61.has(head(ak)))) {
        const mx = al_wrap((tail(ak) + 1n));
        return cons(
          ((lt1.has(head(ak)) && ((lt1.get(head(ak)) ?? null) >= mx)) ? lt1 : mapPut(lt1, head(ak), mx)),
          g1
        );
      } else {
        return cons(lt1, g1);
      }
    } else {
      return cons(ltM, ge0M);
    }
  }
}

/** Dominator-tree RPO walk applying cross-block shift factoring and collecting edits + deferred substitutions. */
// local
function xaAirOptSfRpo(rpo: unknown, blocks: readonly unknown[], blkidx: unknown, idom: unknown, predCnt: unknown, valtbl: unknown, usesM: unknown, sar3M: unknown, f60Seed: unknown, nomv: unknown, instTgts: unknown, incM: unknown, stEm: unknown, edgeM: unknown, subst: unknown, tid: bigint, edits: unknown): unknown {
  if ((rpo === null)) {
    return [edits, subst];
  } else {
    const b = head(rpo);
    const blk = al_vec_ref(blocks, b);
    const iv = xaAirBlkInsts(blk);
    const nb = al_len(blocks);
    const bn = al_str(xaAirBlkName(blk));
    const hnd = al_or(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler"), () => al_bool(instTgts.has(bn)));
    const d = (((b > 0n) && (!al_truthy(hnd))) ? (idom.get(b) ?? null) : null);
    const inh = (al_truthy(hnd) ? null : (edgeM.has(b) ? (edgeM.get(b) ?? null) : ((!(d === null)) ? (stEm.get(d) ?? null) : null)));
    const shlOk = (al_truthy(nomv) ? nomv : al_equal((predCnt.get(b) ?? null), 1n));
    const shl0 = ((al_truthy(shlOk) && pairp(inh)) ? nth(0n, inh) : new Map());
    const f61a = (pairp(inh) ? nth(1n, inh) : f60Seed);
    const f60a = (pairp(inh) ? nth(2n, inh) : f60Seed);
    const lt0 = (pairp(inh) ? nth(3n, inh) : new Map());
    const ge0 = (pairp(inh) ? nth(4n, inh) : new Map());
    const len0 = (pairp(inh) ? nth(5n, inh) : new Map());
    const ak0 = (pairp(inh) ? nth(6n, inh) : new Map());
    const bf = (
      ((b > 0n) && (!al_truthy(hnd)) && pairp(xaAirBlkParams(blk)))
        ? xaAirOptSfSeedBps(bn, xaAirBlkParams(blk), 0n, blocks, nb, valtbl, instTgts, incM, f61a, f60a)
        : cons(f61a, f60a)
    );
    const r = xaAirOptSfInsts(iv, 0n, al_len(iv), valtbl, usesM, sar3M, shl0, head(bf), tail(bf), lt0, ge0, new Map(), len0, ak0, subst, tid, null, null);
    const nsubst = nth(1n, r);
    const tm0 = xaAirBlkTerm(blk);
    const ntm = ((al_len(nsubst) === 0n) ? tm0 : xaAirOptSubstTerm(tm0, nsubst));
    const bchg = al_or(nth(3n, r), () => al_bool((!(al_eq(ntm, tm0)))));
    const ned = (
      al_truthy(bchg)
        ? mapPut(edits, b, xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), nth(0n, r), ntm, xaAirBlkAttrs(blk)))
        : edits
    );
    const ex = [nth(4n, r), nth(5n, r), nth(6n, r), nth(7n, r), nth(8n, r), nth(10n, r), nth(11n, r)];
    const em1 = (
      ((!(ntm === null)) &&
        al_equal(xaAirOptLicmOpstr(xaAirTermOp(ntm)), "br") &&
        pairp(xaAirTermArgs(ntm)) &&
        pairp(tail(xaAirTermArgs(ntm))) &&
        pairp(tail(tail(xaAirTermArgs(ntm)))) &&
        al_eq(xaAirVOpTag(nth(0n, xaAirTermArgs(ntm))), sym("var")))
        ? (() => {
          const tas = xaAirTermArgs(ntm);
          const ci = ((nth(9n, r)).get(xaAirVOpArg1(nth(0n, tas))) ?? null);
          const tbn = (al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")) ? al_str(xaAirVOpArg1(nth(1n, tas))) : null);
          const fbn = (al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref")) ? al_str(xaAirVOpArg1(nth(2n, tas))) : null);
          const tbi = ((tbn === null) ? null : (blkidx.get(tbn) ?? null));
          const fbi = ((fbn === null) ? null : (blkidx.get(fbn) ?? null));
          const pt = xaAirOptSfEdgeLt(ci, true, nth(7n, r), nth(8n, r), nth(5n, r), nth(10n, r), nth(11n, r));
          const pf = xaAirOptSfEdgeLt(ci, null, nth(7n, r), nth(8n, r), nth(5n, r), nth(10n, r), nth(11n, r));
          const tNegOk = (
            (!(tbi === null))
              ? (
                (!(fbi === null))
                  ? (
                    al_equal((predCnt.get(tbi) ?? null), 2n)
                      ? (
                        al_equal((predCnt.get(fbi) ?? null), 1n)
                          ? (
                            pairp(ci)
                              ? (
                                al_equal(nth(0n, ci), "l.ult")
                                  ? (
                                    al_eq(xaAirVOpTag(nth(1n, ci)), sym("var"))
                                      ? (
                                        al_eq(xaAirVOpTag(nth(2n, ci)), sym("var"))
                                          ? xaAirNiNegStepP(
                                            al_vec_ref(blocks, fbi),
                                            xaAirVOpArg1(nth(1n, ci)),
                                            xaAirVOpArg1(nth(2n, ci)),
                                            tbn,
                                            valtbl,
                                            blocks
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
          const e1 = (((!(tbi === null)) && al_equal((predCnt.get(tbi) ?? null), 1n)) ? mapPut(edgeM, tbi, [nth(4n, r), nth(5n, r), nth(6n, r), head(pt), tail(pt), nth(10n, r), nth(11n, r)]) : (al_truthy(tNegOk) ? mapPut(edgeM, tbi, [nth(4n, r), nth(5n, r), nth(6n, r), head(pt), nth(8n, r), nth(10n, r), nth(11n, r)]) : edgeM));
          if (((!(fbi === null)) && al_equal((predCnt.get(fbi) ?? null), 1n))) {
            return mapPut(e1, fbi, [nth(4n, r), nth(5n, r), nth(6n, r), head(pf), tail(pf), nth(10n, r), nth(11n, r)]);
          } else {
            return e1;
          }
        })()
        : edgeM
    );
    return xaAirOptSfRpo(tail(rpo), blocks, blkidx, idom, predCnt, valtbl, usesM, sar3M, f60Seed, nomv, instTgts, incM, mapPut(stEm, b, ex), em1, nsubst, nth(2n, r), ned);
  }
}

/** Core cross-block shift-factoring pass with explicit `f60-seed` map (proven `[-2^58, 2^58 - 1]` unboxed params). */
export function xaAirOptLShlFactorCoreEx(fn: unknown, f60Seed: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = (vecp(blocks) ? al_len(blocks) : 0n);
  if (((nb === 0n) ||
    (!al_truthy(xaAirOptLoopEnabledP(fn))) ||
    (!(al_truthy(xaAirOptSfHasCandP(blocks, 0n, nb)))))) {
    return fn;
  } else {
    const valtbl = xaAirFnValtbl(fn);
    const blkidx = xaAirFnBlkidx(fn);
    const nomv = xaAirVHasAttrP(xaAirFnAttrs(fn), "sv-nomv");
    const pri = ((nb <= 1n) ? [new Map(), [0n], mapPut(new Map(), 0n, 0n)] : xaAirOptBlksPri(blocks, blkidx));
    const rpo = nth(1n, pri);
    const idom = nth(2n, pri);
    const predCnt = xaAirOptLDpPredCounts(blocks, 0n, nb, blkidx, new Map());
    const usesM = xaAirOptCountUsesBlks(blocks, 0n, nb, new Map());
    const sar3M = xaAirOptSfSar3Uses(reverse(rpo), blocks, new Map());
    const it = xaAirDbpInstTgtsBlks(blocks, 0n, nb, new Map());
    const incM = xaAirSroaIncSrc(blocks, 0n, nb, new Map());
    const r = xaAirOptSfRpo(rpo, blocks, blkidx, idom, predCnt, valtbl, usesM, sar3M, f60Seed, nomv, it, incM, new Map(), new Map(), new Map(), 0n, new Map());
    const ed = nth(0n, r);
    const sub = nth(1n, r);
    if ((al_len(ed) === 0n)) {
      return fn;
    } else {
      const b0 = xaAirOptHMergeBlks(blocks, 0n, nb, ed, null);
      const b1 = ((al_len(sub) === 0n) ? b0 : xaAirOptApplySubstBlks(b0, 0n, nb, sub, null));
      return xaAirOptDceFn(xaAirOptRebuildFnBi(fn, b1, blkidx));
    }
  }
}

export function xaAirOptLShlFactorCore(fn: unknown): unknown {
  return xaAirOptLShlFactorCoreEx(fn, new Map());
}

/** Pre-PTW `-O2` post-cleanup (defers shift factoring/`uiv2`/`cold-sink` until post-PTW so IPA, PTW, and twin LSR see unfactored AIR). */
export function xaAirOptLO2PostPre(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    return xaAirOptLDemandedMaskFn(xaAirOptLIdxDispFn(xaAirOptLOvfCseFn(xaAirOptLNormIdxFn(fn))));
  }
}

/** Weighted loop-body cost (`3 * tag/shift ops + total insts` in non-cold blocks with `depth > 0`) for `uiv2` rollback guard. */
// local
function xaAirOptSfLoopCost(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = (vecp(blocks) ? al_len(blocks) : 0n);
  if ((nb < 3n)) {
    return 0n;
  } else {
    const blkidx = xaAirFnBlkidx(fn);
    const pri = xaAirOptBlksPri(blocks, blkidx);
    const rpo = nth(1n, pri);
    const idom = nth(2n, pri);
    const beM = xaAirCsBackEdges(rpo, blocks, blkidx, idom, new Map());
    const dm = xaAirCsLoopDepths(mapKeys(beM), beM, nth(0n, pri), new Map());
    return xaAirOptSfLcostBlks(rpo, blocks, dm, 0n);
  }
}

/** Accumulates depth-weighted non-cold loop-body cost across reachable blocks for the `uiv2` rollback guard. */
// local
function xaAirOptSfLcostBlks(rpo: unknown, blocks: readonly unknown[], dm: unknown, acc: bigint): unknown {
  if ((rpo === null)) {
    return acc;
  } else {
    const b = head(rpo);
    const d = (() => {
      const v = (dm.get(b) ?? null);
      if ((v === null)) {
        return 0n;
      } else {
        return v;
      }
    })();
    const blk = al_vec_ref(blocks, b);
    const cold = al_or(
      xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold"),
      () => xaAirVHasAttrP(xaAirBlkAttrs(blk), "pwf-cold")
    );
    const mul = ((d <= 0n) ? 0n : ((d === 1n) ? 1n : ((d === 2n) ? 10n : 50n)));
    return xaAirOptSfLcostBlks(tail(rpo), blocks, dm, (
      ((mul === 0n) || al_truthy(cold))
        ? acc
        : al_wrap((acc + al_wrap((mul * xaAirOptSfLcostIs(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), 0n)))))
    ));
  }
}

/** Scores instructions in one hot loop block: real shifts (`l.shl`/`l.sar`) weight 64, casts (`l.fix.word`/`l.val.bits`) weight 1, others 2. */
// local
function xaAirOptSfLcostIs(iv: readonly unknown[], i: bigint, n: bigint, acc: bigint): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const op = xaAirOptLicmOpstr(xaAirInstOp(al_vec_ref(iv, i)));
    const w = ((al_equal(op, "l.shl") || al_equal(op, "l.sar")) ? 64n : ((al_equal(op, "l.fix.word") || al_equal(op, "l.val.bits")) ? 1n : 2n));
    return xaAirOptSfLcostIs(iv, al_wrap((i + 1n)), n, al_wrap((acc + w)));
  }
}

/** Run round-1 `shl-factor-core-ex`, `cold-sink`, then round-2 `shl-factor-core-ex` (cancels any `shl/sar` pairs brought together by sinking). */
// local
function xaAirOptSfClean(fn: unknown, f60Seed: unknown): unknown {
  const f1 = xaAirOptLShlFactorCoreEx(xaAirOptDceFn(fn), f60Seed);
  const f2 = xaAirOptLColdSinkFn(f1);
  if ((al_eq(f1, fn) && al_eq(f2, f1))) {
    return f2;
  } else {
    return xaAirOptLShlFactorCoreEx(f2, f60Seed);
  }
}

/** O(nb) pre-check: true when any block has a `"val"` param at slot `p` (avoids wasted `uiv2-rounds` on empty slots). */
// local
function xaAirOptSfHasValSlotP(blocks: readonly unknown[], b: bigint, nb: bigint, p: bigint): boolean {
  if ((b >= nb)) {
    return null;
  } else {
    const ps = xaAirBlkParams(al_vec_ref(blocks, b));
    if (((p < xaListLen(ps)) && al_equal(al_str(xaAirVParamType(nth(p, ps))), "val"))) {
      return true;
    } else {
      return xaAirOptSfHasValSlotP(blocks, al_wrap((b + 1n)), nb, p);
    }
  }
}

/** Try unboxing single param slots `p..np-1` greedily, keeping each slot iff it strictly reduces loop-body cost. */
// local
function xaAirOptSfUivGreedy(fn: unknown, f60M: unknown, p: bigint, np: bigint, bestC: bigint): unknown {
  if ((p >= np)) {
    return fn;
  } else {
    const blks = xaAirFnBlocks(fn);
    if ((!(al_truthy(xaAirOptSfHasValSlotP(blks, 0n, al_len(blks), p))))) {
      return xaAirOptSfUivGreedy(fn, f60M, al_wrap((p + 1n)), np, bestC);
    } else {
      const ur = xaAirOptUiv2OneFnEx(fn, p, f60M);
      const fu = head(ur);
      const f601 = tail(ur);
      if (al_eq(fu, fn)) {
        return xaAirOptSfUivGreedy(fn, f60M, al_wrap((p + 1n)), np, bestC);
      } else {
        const fc = xaAirOptSfClean(fu, f601);
        const nc = xaAirOptSfLoopCost(fc);
        if ((nc < bestC)) {
          return xaAirOptSfUivGreedy(fc, f601, al_wrap((p + 1n)), np, nc);
        } else {
          return xaAirOptSfUivGreedy(fn, f60M, al_wrap((p + 1n)), np, bestC);
        }
      }
    }
  }
}

/** `-O2` post-PTW AIR-L cost-guarded `val (fix)` loop-header unboxing + 2-round cross-block shift factoring + pure cold/exit code sinking. */
export function xaAirOptLShlFactorFn(fn0: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn0)))) {
    return fn0;
  } else {
    const fBase0 = xaAirOptLShlFactorCore(fn0);
    const fBase1 = xaAirOptLColdSinkFn(fBase0);
    const fBase = ((al_eq(fBase0, fn0) && al_eq(fBase1, fBase0)) ? fBase1 : xaAirOptLShlFactorCore(fBase1));
    const ur = xaAirOptUiv2FnEx(fBase);
    const fu = head(ur);
    const f60All = tail(ur);
    if (al_eq(fu, fBase)) {
      return fBase;
    } else {
      const cBase = xaAirOptSfLoopCost(fBase);
      const fc = xaAirOptSfClean(fu, f60All);
      const cAll = xaAirOptSfLoopCost(fc);
      if ((cAll < cBase)) {
        return fc;
      } else {
        return xaAirOptSfUivGreedy(fBase, new Map(), 0n, 6n, cBase);
      }
    }
  }
}

/** Selects up to 4 invariant LUT groups with >= 2 checks each (requiring >= 3 total checks across groups). */
export function xaAirOptLLutPickGroups(ks: unknown, grp: unknown, acc: unknown, ng: bigint, tot: bigint): unknown {
  if (((ks === null) || (ng >= 4n))) {
    if ((tot >= 3n)) {
      return reverse(acc);
    } else {
      return null;
    }
  } else {
    const e = (grp.get(head(ks)) ?? null);
    const n = xaListLen(nth(3n, e));
    if ((n >= 2n)) {
      return xaAirOptLLutPickGroups(tail(ks), grp, cons(e, acc), al_wrap((ng + 1n)), al_wrap((tot + n)));
    } else {
      return xaAirOptLLutPickGroups(tail(ks), grp, acc, ng, tot);
    }
  }
}

/** Concatenates all bounds-check block IDs from selected LUT groups `gs`. */
export function xaAirOptLLutAllBids(gs: unknown, acc: unknown): unknown {
  if ((gs === null)) {
    return acc;
  } else {
    return xaAirOptLLutAllBids(tail(gs), xaAppendFast(nth(3n, head(gs)), acc));
  }
}

/** Emits combined preheader LUT guard `AND_i (umax_i <u len(v_i))`, returning `(ok-op . ms)`. */
export function xaAirOptLLutEmitConds(gs: unknown, am: unknown, ms: unknown, accOk: unknown, fx_2: unknown): unknown {
  if ((gs === null)) {
    return cons(accOk, ms);
  } else {
    const g = head(gs);
    const v = nth(0n, g);
    const form = nth(1n, g);
    const umax = nth(2n, g);
    const vop = (am.has(v) ? (am.get(v) ?? null) : [sym("var"), v]);
    const l0 = xaAirOptLoopEmit(
      ms,
      "lut_l",
      "i64",
      "l.load",
      [[sym("imm-type"), "i64"], vop, [sym("imm-i"), (al_eq(form, sym("str6")) ? 6n : 3n)]],
      fx_2
    );
    const l1 = (
      al_eq(form, sym("pvec3s"))
        ? xaAirOptLoopEmit(tail(l0), "lut_s", "i64", "l.shl", [head(l0), [sym("imm-i"), 3n]], fx_2)
        : l0
    );
    const ok = xaAirOptLoopEmit(tail(l1), "lut_ok", "b1", "l.ult", [[sym("imm-i"), umax], head(l1)], fx_2);
    if ((accOk === null)) {
      return xaAirOptLLutEmitConds(tail(gs), am, tail(ok), head(ok), fx_2);
    } else {
      const z0 = xaAirOptLoopEmit(tail(ok), "lut_z", "i64", "l.zext", [[sym("imm-type"), "i64"], accOk], fx_2);
      const z1 = xaAirOptLoopEmit(tail(z0), "lut_z", "i64", "l.zext", [[sym("imm-type"), "i64"], head(ok)], fx_2);
      const ad = xaAirOptLoopEmit(tail(z1), "lut_a", "i64", "l.and", [head(z0), head(z1)], fx_2);
      const cb = xaAirOptLoopEmit(tail(ad), "lut_c", "b1", "l.ne", [head(ad), [sym("imm-i"), 0n]], fx_2);
      return xaAirOptLLutEmitConds(tail(gs), am, tail(cb), head(cb), fx_2);
    }
  }
}

/** Clears `lb1` across GC/arena barriers in `xa-air-opt-gvn-insts`, otherwise returns `lb1` unchanged. */
export function xaAirOptGvnLb1Next(op: unknown, attrs: unknown, lb1: unknown): unknown {
  if (((al_len(lb1) === 0n) ||
    ((!(al_equal(op, "h.arena.exit"))) && (!(al_truthy(xaAirOptGvnBarrierP(op, attrs))))))) {
    return lb1;
  } else {
    return new Map();
  }
}

/** Branch descriptor for GVN edge propagation: delegates to `xa-air-opt-gvn-branch` with block-local `lb1` fallback. */
export function xaAirOptGvnBranchEx(term: unknown, av: unknown, tests: unknown, lb1: unknown): unknown {
  const b0 = xaAirOptGvnBranch(term, av, tests);
  if ((!(b0 === null))) {
    return b0;
  } else {
    return xaAirOptGvnBranchLb1(term, av, tests, lb1);
  }
}

/** Describes a branch on a block-local non-CSE'd AIR-L comparison whose key is still live in `av`. */
export function xaAirOptGvnBranchLb1(term: unknown, av: unknown, tests: unknown, lb1: unknown): unknown {
  if (((!(term === null)) &&
    al_equal(al_str(xaAirTermOp(term)), "br") &&
    (al_len(lb1) > 0n) &&
    (al_len(al_vec_ref(av, 0n)) > 0n))) {
    const args = xaAirTermArgs(term);
    const c = head(args);
    const name = (al_eq(xaAirVOpTag(c), sym("var")) ? xaAirVOpArg1(c) : null);
    const key = (((!(name === null)) && lb1.has(name)) ? (tests.get(name) ?? null) : null);
    const tn = xaAirVOpArg1(nth(1n, args));
    const fn = xaAirVOpArg1(nth(2n, args));
    if ((stringp(key) && (!(al_equal(tn, fn))) && pairp(((al_vec_ref(av, 0n)).get(key) ?? null)))) {
      return [key, tn, fn];
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * True when every variable link from `op` through single-pred params / `h.check` / `h.refine` to its defining box
 * has `use-cnt == 1` and is not `rt_b_f64` (which returns an existing boxed `f64` input unchanged), ensuring no
 * sibling return slot, closure, or data structure observes the box's `eq` identity.
 */
// local
function xaAirIpaChainUniqP(op: unknown, vt: unknown, blocks: unknown, inc1: unknown, uc: unknown, fuel: bigint): boolean {
  if (((uc === null) || (fuel <= 0n) || (!(al_eq(xaAirVOpTag(op), sym("var")))))) {
    return null;
  } else {
    const nm = xaAirVOpArg1(op);
    const ve = (vt.get(nm) ?? null);
    const dop = ((pairp(ve) && (!(nth(5n, ve) === null))) ? al_str(nth(5n, ve)) : "");
    if ((!(xaAirIpaGetCnt(uc, nm) === 1n))) {
      return null;
    } else if (al_equal(dop, "param")) {
      const blk = al_vec_ref(blocks, nth(3n, ve));
      const args = (inc1.get(xaAirBlkName(blk)) ?? null);
      const j = ((args === null) ? -1n : xaAirOptSfParamPos(xaAirBlkParams(blk), nm, 0n));
      if (((j < 0n) || (j >= xaListLen(args)))) {
        return null;
      } else {
        return xaAirIpaChainUniqP(nth(j, args), vt, blocks, inc1, uc, al_wrap((fuel - 1n)));
      }
    } else if ((al_equal(dop, "h.check") || al_equal(dop, "h.refine"))) {
      const ins = xaAirIpaDefInst(nm, vt, blocks);
      const args = ((ins === null) ? null : xaAirInstArgs(ins));
      const src = (al_equal(dop, "h.check") ? nth(1n, args) : head(args));
      if ((src === null)) {
        return null;
      } else {
        return xaAirIpaChainUniqP(src, vt, blocks, inc1, uc, al_wrap((fuel - 1n)));
      }
    } else if (al_equal(dop, "call.rt")) {
      const ins = xaAirIpaDefInst(nm, vt, blocks);
      const args = ((ins === null) ? null : xaAirInstArgs(ins));
      return al_bool((!(pairp(args) &&
        al_eq(xaAirVOpTag(head(args)), sym("imm-sym")) &&
        (al_equal(al_str(xaAirVOpArg1(head(args))), "rt_b_f64") ||
          al_equal(al_str(xaAirVOpArg1(head(args))), "rt_b_f64_i64")))));
    } else {
      return true;
    }
  }
}

/** Classifies a freshly allocated `f64` box operand as `'fresh` only when its entire use chain is single-use, else `'f64`. */
export function xaAirIpaFreshCls(op: unknown, ctx: unknown): unknown {
  const uc = nth(4n, ctx);
  if (((uc === null) ||
    al_truthy(xaAirIpaChainUniqP(op, nth(0n, ctx), nth(1n, ctx), nth(2n, ctx), uc, 16n)))) {
    return sym("fresh");
  } else {
    return sym("f64");
  }
}

/** True when no subsequent `h.refine` in `insts[i..n)` would remain pinned after folding an earlier `h.refine` to `h.const`. */
export function xaAirOptHRefinePrefixOkP(insts: unknown, i: unknown, n: unknown, cvalM: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = xaAirInstOp(ins);
    const opstr = (stringp(op) ? op : al_str(op));
    if ((!(al_equal(opstr, "h.refine")))) {
      return true;
    } else {
      const dsts = xaAirInstDsts(ins);
      const d0 = (pairp(dsts) ? xaAirVDstName(head(dsts)) : null);
      const args = xaAirInstArgs(ins);
      const cv = ((stringp(d0) && pairp(args)) ? xaAirOptHResolveCval(head(args), cvalM) : null);
      if ((pairp(cv) && al_eq(head(cv), sym("fix")) && (xaAirInstAttrs(ins) === null))) {
        return xaAirOptHRefinePrefixOkP(insts, al_wrap((i + 1n)), n, mapPut(cvalM, d0, cv));
      } else {
        return null;
      }
    }
  }
}

