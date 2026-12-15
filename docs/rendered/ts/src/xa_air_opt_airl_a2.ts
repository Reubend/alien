// [Alien pure view (ts) | 206 fns, 0 structs | 0 effectful]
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
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * src/xa_air_opt_airl_a2.aln -- AIR-L Allocation Coalescing and Jump Threading (companion shard of src/xa_air_opt_airl_a.aln)
 * Allocation Coalescing (straight-line barrier-free runs, total <= YOUNG_MAX=32768)
 * Extracts the constant 8-byte-aligned size (8..YOUNG_MAX) of an l.alloc eligible for coalescing, or -1.
 */
export function xaAirOptLConstAllocSize(ins: unknown): unknown {
  const op = xaAirInstOp(ins);
  if (al_equal((stringp(op) ? op : al_str(op)), "l.alloc")) {
    const args = xaAirInstArgs(ins);
    if ((pairp(args) &&
      pairp(tail(args)) &&
      al_eq(xaAirVOpTag(nth(0n, args)), sym("imm-i")) &&
      al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i")))) {
      const sz = xaAirVOpArg1(nth(0n, args));
      if (((sz >= 8n) && (sz <= xaAirYoungMax()) && (al_mod(sz, 8n) === 0n))) {
        return sz;
      } else {
        return -1n;
      }
    } else {
      return -1n;
    }
  } else {
    return -1n;
  }
}

/** Identifies instructions that may GC, trap, call, or write-barrier, terminating an allocation-coalescing run. */
export function xaAirOptLCoalesceBarrierP(ins: unknown): unknown {
  const op = xaAirInstOp(ins);
  const opstr = al_str(op);
  const info = xaAirOpInfo(op);
  if ((info === null)) {
    return true;
  } else {
    const flags = xaAirVOpFlags(info);
    const eff = xaAirOptInstEffWithInfo(ins, info);
    return (
      (!((eff & 508n) === 0n))
        ? true
        : (
          (!((flags & 1001n) === 0n))
            ? true
            : al_or(
              xaAirVAnyCallOpP(opstr),
              () => (
                al_equal(opstr, "h.mv.call") ||
                (
                  al_equal(opstr, "l.alloc") ||
                  (
                    al_equal(opstr, "l.alloc.fill") ||
                    (
                      al_equal(opstr, "l.store.wb") ||
                      (
                        al_equal(opstr, "l.memcpy") ||
                        (
                          al_equal(opstr, "l.memset") ||
                          (
                            al_equal(opstr, "l.tc.store") ||
                            (
                              al_equal(opstr, "l.sys") ||
                              (
                                al_equal(opstr, "h.arena.enter") ||
                                (
                                  al_equal(opstr, "h.arena.exit") ||
                                  (
                                    al_equal(opstr, "h.catch.enter") ||
                                    (al_equal(opstr, "h.catch.exit") || al_equal(opstr, "h.fuel"))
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
}

/** Strips prior alloc-batch-total and alloc-batch-member attributes so coalescing annotation stays idempotent. */
export function xaAirOptLStripBatchAttrs(attrs: unknown): unknown {
  return xaAirOptAttrsDel(xaAirOptAttrsDel(attrs, "alloc-batch-total"), "alloc-batch-member");
}

/** Clears stale allocation-coalescing attributes from an l.alloc instruction before re-marking. */
export function xaAirOptLClearBatchInst(ins: unknown): unknown {
  if (al_equal(al_str(xaAirInstOp(ins)), "l.alloc")) {
    return xaAirMkInst(
      xaAirInstDsts(ins),
      xaAirInstOp(ins),
      xaAirInstArgs(ins),
      xaAirInstFacts(ins),
      xaAirInstSrc(ins),
      xaAirOptLStripBatchAttrs(xaAirInstAttrs(ins))
    );
  } else {
    return ins;
  }
}

/** Rewrites a block's instructions to stamp coalesced l.alloc leaders with alloc-batch-total and followers with alloc-batch-member. */
export function xaAirOptLMarkBatchInsts(insts: unknown, i: unknown, n: unknown, batchMap: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const ins = xaAirOptLClearBatchInst(al_vec_ref(insts, i));
    const bval = ((batchMap === null) ? null : (batchMap.get(i) ?? null));
    const nins = (
      (bval === null)
        ? ins
        : (() => {
          const nattrs = (
            al_eq(bval, sym("member"))
              ? xaAirOptAttrsSet(xaAirInstAttrs(ins), "alloc-batch-member", true)
              : xaAirOptAttrsSet(xaAirInstAttrs(ins), "alloc-batch-total", bval)
          );
          return xaAirMkInst(
            xaAirInstDsts(ins),
            xaAirInstOp(ins),
            xaAirInstArgs(ins),
            xaAirInstFacts(ins),
            xaAirInstSrc(ins),
            nattrs
          );
        })()
    );
    return xaAirOptLMarkBatchInsts(insts, al_wrap((i + 1n)), n, batchMap, cons(nins, acc));
  }
}

/** Records a completed run of 2+ barrier-free l.alloc instructions into the batch-annotation map. */
export function xaAirOptLFlushBatch(leaderIdx: unknown, members: unknown, total: unknown, batchMap: unknown): unknown {
  if (((leaderIdx < 0n) || (members === null))) {
    return batchMap;
  } else {
    return xaAirOptLFlushMembers(members, mapPut(((batchMap === null) ? new Map() : batchMap), leaderIdx, total));
  }
}

/** Marks every follower instruction index of a coalesced allocation batch as 'member. */
export function xaAirOptLFlushMembers(members: unknown, batchMap: unknown): unknown {
  if ((members === null)) {
    return batchMap;
  } else {
    return xaAirOptLFlushMembers(tail(members), mapPut(batchMap, head(members), sym("member")));
  }
}

/** Scans a block linearly to partition barrier-free constant l.alloc runs whose total size fits in YOUNG_MAX. */
export function xaAirOptLScanCoalesce(insts: unknown, i: unknown, n: unknown, leaderIdx: unknown, members: unknown, total: unknown, batchMap: unknown): unknown {
  if ((i >= n)) {
    return xaAirOptLFlushBatch(leaderIdx, members, total, batchMap);
  } else {
    const ins = al_vec_ref(insts, i);
    const sz = xaAirOptLConstAllocSize(ins);
    if ((sz > 0n)) {
      if (((leaderIdx >= 0n) && ((total + sz) <= xaAirYoungMax()))) {
        return xaAirOptLScanCoalesce(insts, al_wrap((i + 1n)), n, leaderIdx, cons(i, members), (total + sz), batchMap);
      } else {
        const bm1 = xaAirOptLFlushBatch(leaderIdx, members, total, batchMap);
        return xaAirOptLScanCoalesce(insts, al_wrap((i + 1n)), n, i, null, sz, bm1);
      }
    } else if (((leaderIdx >= 0n) && al_truthy(xaAirOptLCoalesceBarrierP(ins)))) {
      const bm1 = xaAirOptLFlushBatch(leaderIdx, members, total, batchMap);
      return xaAirOptLScanCoalesce(insts, al_wrap((i + 1n)), n, -1n, null, 0n, bm1);
    } else {
      return xaAirOptLScanCoalesce(insts, al_wrap((i + 1n)), n, leaderIdx, members, total, batchMap);
    }
  }
}

/** True when any l.alloc in insts[i..n) carries a prior alloc-batch-total or alloc-batch-member attribute. */
export function xaAirOptLHasBatchAttrP(insts: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(insts, i);
    if ((al_equal(al_str(xaAirInstOp(ins)), "l.alloc") &&
      al_truthy((() => {
        const at = xaAirInstAttrs(ins);
        return (
          pairp(at)
            ? al_or(xaAirVHasAttrP(at, "alloc-batch-total"), () => xaAirVHasAttrP(at, "alloc-batch-member"))
            : null
        );
      })()))) {
      return true;
    } else {
      return xaAirOptLHasBatchAttrP(insts, al_wrap((i + 1n)), n);
    }
  }
}

/** Annotates coalesced allocation batches within a single basic block, stripping any stale batch attributes. */
export function xaAirOptLCoalesceBlk(blk: unknown): unknown {
  const insts = xaAirBlkInsts(blk);
  const n = al_len(insts);
  const bm = ((n < 2n) ? null : xaAirOptLScanCoalesce(insts, 0n, n, -1n, null, 0n, null));
  if (((bm === null) && (!(al_truthy(xaAirOptLHasBatchAttrP(insts, 0n, n)))))) {
    return cons(blk, null);
  } else {
    const ninsts = xaAirOptLMarkBatchInsts(insts, 0n, n, bm, null);
    return cons(
      xaAirMkBlk(
        xaAirBlkId(blk),
        xaAirBlkName(blk),
        xaAirBlkParams(blk),
        ninsts,
        xaAirBlkTerm(blk),
        xaAirBlkAttrs(blk)
      ),
      true
    );
  }
}

/** Runs allocation-coalescing batch annotation across every block in a block vector. */
export function xaAirOptLCoalesceBlks(blocks: unknown, b: unknown, nb: unknown, acc: unknown, changed: unknown): unknown {
  if ((b >= nb)) {
    if ((changed === null)) {
      return cons(blocks, null);
    } else {
      return cons(xaAirListToVec(reverse(acc)), true);
    }
  } else {
    const br = xaAirOptLCoalesceBlk(al_vec_ref(blocks, b));
    return xaAirOptLCoalesceBlks(blocks, al_wrap((b + 1n)), nb, cons(head(br), acc), (al_truthy(changed) ? changed : tail(br)));
  }
}

/**
 * L-level Jump Threading, Unreachable Block Pruning & Effect-Safe DCE
 * Detects an empty, parameterless, non-entry/non-handler/non-loop-header jump-only block and returns its target 'blk-ref.
 */
export function xaAirOptLPassthruTarget(blk: unknown): unknown {
  const bparams = xaAirBlkParams(blk);
  const binsts = xaAirBlkInsts(blk);
  if (((xaAirBlkId(blk) === 0n) || pairp(bparams) || (!(al_len(binsts) === 0n)))) {
    return null;
  } else {
    const term = xaAirBlkTerm(blk);
    const battrs = xaAirBlkAttrs(blk);
    const targs = ((term === null) ? null : xaAirTermArgs(term));
    if (((!(term === null)) &&
      al_truthy((() => {
        const top = xaAirTermOp(term);
        return al_equal((stringp(top) ? top : al_str(top)), "jump");
      })()) &&
      pairp(targs) &&
      (!(al_truthy(xaAirOptTagsHasP(battrs, "handler")))) &&
      (!(al_truthy(xaAirOptTagsHasP(battrs, "loop-header")))))) {
      const tgt = head(targs);
      if ((al_eq(xaAirVOpTag(tgt), sym("blk-ref")) && (!(al_equal(xaAirVOpArg1(tgt), xaAirBlkName(blk)))))) {
        return tgt;
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Shares a whole-function use count lazily across the structurally eligible branch joins and identity forwarders. */
export function xaAirOptLBuildPtCbrMaps(blocks: unknown, b: unknown, nb: unknown, usesM: unknown, ptM: unknown, cbrM: unknown): unknown {
  if ((b >= nb)) {
    return cons(ptM, cbrM);
  } else {
    const blk = al_vec_ref(blocks, b);
    const bname = xaAirBlkName(blk);
    const pt = xaAirOptLPassthruTarget(blk);
    const fwd = ((pt === null) ? xaAirOptLFwdIdCand(blk) : null);
    const cand = (((pt === null) && (fwd === null)) ? xaAirOptLCbrCandidate(blk) : null);
    const nu = (
      (((!(fwd === null)) || (!(cand === null))) && (usesM === null))
        ? xaAirOptCountUsesBlks(blocks, 0n, nb, new Map())
        : usesM
    );
    const npt = ((!(pt === null)) ? mapPut(ptM, bname, pt) : (((!(fwd === null)) && al_truthy(xaAirOptLCbrSingleUsesP(tail(fwd), nu))) ? mapPut(ptM, bname, head(fwd)) : ptM));
    const ncbr = (
      ((!(cand === null)) && al_truthy(xaAirOptLCbrSingleUsesP(tail(cand), nu)))
        ? mapPut(cbrM, bname, head(cand))
        : cbrM
    );
    return xaAirOptLBuildPtCbrMaps(blocks, al_wrap((b + 1n)), nb, nu, npt, ncbr);
  }
}

/**
 * First pass of xa-air-opt-l-pt-cbr-maps: the passthrough map plus the threading/forwarder candidates in block order.
 * Returns `(pt-m cands-rev want nw)`.
 */
export function xaAirOptLPtCbrScan(blocks: unknown, b: unknown, nb: unknown, ptM: unknown, cands: unknown, want: unknown, nw: bigint): unknown {
  if ((b >= nb)) {
    return [ptM, cands, want, nw];
  } else {
    const blk = al_vec_ref(blocks, b);
    const bname = xaAirBlkName(blk);
    const pt = xaAirOptLPassthruTarget(blk);
    const fwd = ((pt === null) ? xaAirOptLFwdIdCand(blk) : null);
    const cand = (((pt === null) && (fwd === null)) ? xaAirOptLCbrCandidate(blk) : null);
    if ((!(pt === null))) {
      return xaAirOptLPtCbrScan(blocks, al_wrap((b + 1n)), nb, mapPut(ptM, bname, pt), cands, want, nw);
    } else if ((!(fwd === null))) {
      const wr = xaAirOptLCbrWantNames(tail(fwd), want, nw);
      return xaAirOptLPtCbrScan(blocks, al_wrap((b + 1n)), nb, ptM, cons(cons(bname, cons(sym("fwd-cand"), fwd)), cands), head(wr), tail(wr));
    } else if ((cand === null)) {
      return xaAirOptLPtCbrScan(blocks, al_wrap((b + 1n)), nb, ptM, cands, want, nw);
    } else {
      const wr = xaAirOptLCbrWantNames(tail(cand), want, nw);
      return xaAirOptLPtCbrScan(blocks, al_wrap((b + 1n)), nb, ptM, cons(cons(bname, cand), cands), head(wr), tail(wr));
    }
  }
}

/** Gives each not yet wanted name a fresh counter slot; returns `(want . nw)`. */
export function xaAirOptLCbrWantNames(names: unknown, want: unknown, nw: bigint): unknown {
  if ((names === null)) {
    return cons(want, nw);
  } else if (want.has(head(names))) {
    return xaAirOptLCbrWantNames(tail(names), want, nw);
  } else {
    return xaAirOptLCbrWantNames(tail(names), mapPut(want, head(names), nw), al_wrap((nw + 1n)));
  }
}

/**
 * Counts the uses of wanted names into their slots of `cnt` in place, walking operands exactly like
 * xa-air-opt-count-uses-ops (edge arguments of `blk-ref` and `sw-arm` operands included).
 */
// local
/** @unique cnt: !i64-vec, -> !i64-vec */
function xaAirOptLCbrCountOps(wl: unknown, want: unknown, cnt: bigint[]): bigint[] {
  if ((wl === null)) {
    return cnt;
  } else {
    const op = head(wl);
    const rem = tail(wl);
    if ((!pairp(op))) {
      return xaAirOptLCbrCountOps(rem, want, cnt);
    } else {
      const tag = head(op);
      if (al_eq(tag, sym("var"))) {
        const k = (want.get(head(tail(op))) ?? null);
        if ((k === null)) {
          return xaAirOptLCbrCountOps(rem, want, cnt);
        } else {
          return xaAirOptLCbrCountOps(rem, want, i64VecSet(cnt, k, al_wrap((al_vec_ref(cnt, k) + 1n))));
        }
      } else if (al_eq(tag, sym("blk-ref"))) {
        const args = nth(2n, op);
        return xaAirOptLCbrCountOps(((rem === null) ? args : xaRevPrepend(args, rem)), want, cnt);
      } else if (al_eq(tag, sym("sw-arm"))) {
        const bref = nth(2n, op);
        if ((pairp(bref) && al_eq(head(bref), sym("blk-ref")))) {
          const args = nth(2n, bref);
          return xaAirOptLCbrCountOps(((rem === null) ? args : xaRevPrepend(args, rem)), want, cnt);
        } else {
          return xaAirOptLCbrCountOps(rem, want, cnt);
        }
      } else {
        return xaAirOptLCbrCountOps(rem, want, cnt);
      }
    }
  }
}

/** Counts wanted-name uses over one block's instruction arguments. */
// local
/** @unique cnt: !i64-vec, -> !i64-vec */
function xaAirOptLCbrCountInsts(insts: unknown, i: bigint, n: bigint, want: unknown, cnt: bigint[]): bigint[] {
  if ((i >= n)) {
    return cnt;
  } else {
    return xaAirOptLCbrCountInsts(insts, al_wrap((i + 1n)), n, want, xaAirOptLCbrCountOps(xaAirInstArgs(al_vec_ref(insts, i)), want, cnt));
  }
}

/** Counts wanted-name uses over every block's instructions and terminator, like xa-air-opt-count-uses-blks. */
// local
/** @unique cnt: !i64-vec, -> !i64-vec */
function xaAirOptLCbrCountBlks(blocks: unknown, b: bigint, nb: bigint, want: unknown, cnt: bigint[]): bigint[] {
  if ((b >= nb)) {
    return cnt;
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const term = xaAirBlkTerm(blk);
    return xaAirOptLCbrCountBlks(blocks, al_wrap((b + 1n)), nb, want, xaAirOptLCbrCountOps(((term === null) ? null : xaAirTermArgs(term)), want, xaAirOptLCbrCountInsts(insts, 0n, al_len(insts), want, cnt)));
  }
}

/** True when every name of a candidate has exactly one use in the counter slots. */
export function xaAirOptLCbrSingleSlotsP(names: unknown, want: unknown, cnt: unknown): unknown {
  return (
    (names === null)
      ? true
      : (
        (al_vec_ref(cnt, (want.get(head(names)) ?? null)) === 1n)
          ? xaAirOptLCbrSingleSlotsP(tail(names), want, cnt)
          : null
      )
  );
}

/** Records each candidate whose names are all single-use into `(pt-m . cbr-m)`. */
export function xaAirOptLCbrCollectEx(candsRev: unknown, want: unknown, cnt: unknown, ptM: unknown, cbrM: unknown): unknown {
  if ((candsRev === null)) {
    return cons(ptM, cbrM);
  } else {
    const c = head(candsRev);
    if (al_eq(head(tail(c)), sym("fwd-cand"))) {
      const fc = tail(tail(c));
      return xaAirOptLCbrCollectEx(tail(candsRev), want, cnt, (
        al_truthy(xaAirOptLCbrSingleSlotsP(tail(fc), want, cnt))
          ? mapPut(ptM, head(c), head(fc))
          : ptM
      ), cbrM);
    } else {
      return xaAirOptLCbrCollectEx(tail(candsRev), want, cnt, ptM, (
        al_truthy(xaAirOptLCbrSingleSlotsP(tail(tail(c)), want, cnt))
          ? mapPut(cbrM, head(c), head(tail(c)))
          : cbrM
      ));
    }
  }
}

/**
 * Passthrough and boolean-select threading maps `(pt-m . cbr-m)`, equal to xa-air-opt-l-build-pt-cbr-maps' but counting
 * only the uses of the candidates' single-use names (in a dense counter vector) instead of every SSA name.
 */
export function xaAirOptLPtCbrMaps(blocks: unknown, nb: bigint): unknown {
  const sc = xaAirOptLPtCbrScan(blocks, 0n, nb, new Map(), null, new Map(), 0n);
  const cands = nth(1n, sc);
  const nw = nth(3n, sc);
  if ((cands === null)) {
    return cons(nth(0n, sc), new Map());
  } else if ((nw > xaAirOptDenseCap())) {
    return xaAirOptLBuildPtCbrMaps(blocks, 0n, nb, null, new Map(), new Map());
  } else {
    const cnt = xaAirOptLCbrCountBlks(blocks, 0n, nb, nth(2n, sc), new Array(al_idx(((nw === 0n) ? 1n : nw))).fill(0n));
    return xaAirOptLCbrCollectEx(cands, nth(2n, sc), cnt, nth(0n, sc), new Map());
  }
}

/** Scans a predecessor for selected booleans and local constants; resolves the truth of the given edge argument. */
export function xaAirOptLScanPredSelects(insts: unknown, i: unknown, n: unknown, defM: unknown, selM: unknown, argOp: unknown): unknown {
  if ((i >= n)) {
    const kind = xaAirOptValKind(argOp, defM);
    if (al_eq(kind, sym("k-nil"))) {
      return sym("nil-val");
    } else if (al_eq(kind, sym("k-non-nil"))) {
      return sym("non-nil-val");
    } else {
      return (selM.get(xaAirVOpArg1(argOp)) ?? null);
    }
  } else {
    const ins = al_vec_ref(insts, i);
    const op = xaAirInstOp(ins);
    const opstr = (stringp(op) ? op : al_str(op));
    const dsts = xaAirInstDsts(ins);
    const args = xaAirInstArgs(ins);
    const d0 = (pairp(dsts) ? xaAirVDstName(head(dsts)) : null);
    if ((!stringp(d0))) {
      return xaAirOptLScanPredSelects(insts, al_wrap((i + 1n)), n, defM, selM, argOp);
    } else if ((al_equal(opstr, "h.const") && pairp(args))) {
      const atag = xaAirVOpTag(nth(0n, args));
      if (al_eq(atag, sym("imm-nil"))) {
        return xaAirOptLScanPredSelects(insts, al_wrap((i + 1n)), n, mapPut(defM, d0, [sym("const-nil")]), selM, argOp);
      } else if ((al_eq(atag, sym("imm-t")) ||
        al_eq(atag, sym("imm-sym")) ||
        al_eq(atag, sym("imm-i")) ||
        al_eq(atag, sym("imm-f")) ||
        al_eq(atag, sym("imm-str")) ||
        al_eq(atag, sym("imm-data")))) {
        return xaAirOptLScanPredSelects(insts, al_wrap((i + 1n)), n, mapPut(defM, d0, [sym("const-non-nil")]), selM, argOp);
      } else {
        return xaAirOptLScanPredSelects(insts, al_wrap((i + 1n)), n, defM, selM, argOp);
      }
    } else if (al_equal(opstr, "l.tag")) {
      return xaAirOptLScanPredSelects(insts, al_wrap((i + 1n)), n, mapPut(defM, d0, [sym("const-non-nil")]), selM, argOp);
    } else if ((al_equal(opstr, "l.select") && pairp(args) && pairp(tail(args)) && pairp(tail(tail(args))))) {
      const cOp = nth(0n, args);
      const tk = xaAirOptValKind(nth(1n, args), defM);
      const fk = xaAirOptValKind(nth(2n, args), defM);
      const nsel = (
        (al_eq(xaAirVOpTag(cOp), sym("var")) &&
          (!(tk === null)) &&
          (!(fk === null)) &&
          (!(al_eq(tk, fk))))
          ? mapPut(selM, d0, [cOp, al_eq(tk, sym("k-non-nil"))])
          : selM
      );
      return xaAirOptLScanPredSelects(insts, al_wrap((i + 1n)), n, defM, nsel, argOp);
    } else {
      return xaAirOptLScanPredSelects(insts, al_wrap((i + 1n)), n, defM, selM, argOp);
    }
  }
}

/** Follows chains of parameterless and identity-forwarding passthrough-jump blocks (up to 32 hops, cycle-guarded). */
export function xaAirOptLResolveBlkref(bref: unknown, ptM: unknown, visited: unknown, steps: unknown): unknown {
  if (((steps >= 32n) || (!(pairp(bref) && al_eq(head(bref), sym("blk-ref")))))) {
    return bref;
  } else {
    const bname = nth(1n, bref);
    const bargs = nth(2n, bref);
    if (visited.has(bname)) {
      return bref;
    } else {
      const tgt = (ptM.get(bname) ?? null);
      if ((tgt === null)) {
        return bref;
      } else if (((bargs === null) && pairp(tgt) && al_eq(head(tgt), sym("blk-ref")))) {
        return xaAirOptLResolveBlkref(tgt, ptM, mapPut(visited, bname, true), al_wrap((steps + 1n)));
      } else if ((pairp(bargs) &&
        pairp(tgt) &&
        al_eq(head(tgt), sym("fwd-id")) &&
        (xaListLen(bargs) === head(tail(tgt))))) {
        return xaAirOptLResolveBlkref([sym("blk-ref"), tail(tail(tgt)), bargs], ptM, mapPut(visited, bname, true), al_wrap((steps + 1n)));
      } else {
        return bref;
      }
    }
  }
}

/** Threads passthrough targets inside a single 'blk-ref or 'sw-arm operand. */
export function xaAirOptLThreadOp(opnd: unknown, ptM: unknown): unknown {
  if ((!pairp(opnd))) {
    return cons(opnd, null);
  } else {
    const tag = head(opnd);
    if (al_eq(tag, sym("blk-ref"))) {
      const res = xaAirOptLResolveBlkref(opnd, ptM, new Map(), 0n);
      return cons(res, al_bool((!(al_eq(res, opnd)))));
    } else if (al_eq(tag, sym("sw-arm"))) {
      const bref = nth(2n, opnd);
      const res = xaAirOptLResolveBlkref(bref, ptM, new Map(), 0n);
      if (al_eq(res, bref)) {
        return cons(opnd, null);
      } else {
        return cons([sym("sw-arm"), nth(1n, opnd), res], true);
      }
    } else {
      return cons(opnd, null);
    }
  }
}

/** Threads passthrough targets across an operand list for terminators or h.case instructions. */
export function xaAirOptLThreadOps(ops: unknown, ptM: unknown, acc: unknown, chg: unknown): unknown {
  if ((ops === null)) {
    return cons(reverse(acc), chg);
  } else {
    const r = xaAirOptLThreadOp(head(ops), ptM);
    return xaAirOptLThreadOps(tail(ops), ptM, cons(head(r), acc), (al_truthy(chg) ? chg : tail(r)));
  }
}

/** Threads one `br` arm passing branch condition `cname` (known `truth-p` on this arm) into a `b1-direct` cbr block. */
export function xaAirOptLThreadBrArm(bref: unknown, cname: unknown, truthP: unknown, ptM: unknown, cbrM: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(bref), sym("blk-ref"))))) {
    return cons(bref, null);
  } else {
    const bname = xaAirVOpArg1(bref);
    const bargs = xaAirVOpArg2(bref);
    if ((pairp(bargs) &&
      (tail(bargs) === null) &&
      al_eq(xaAirVOpTag(head(bargs)), sym("var")) &&
      al_equal(xaAirVOpArg1(head(bargs)), cname))) {
      const cbr = (cbrM.get(bname) ?? null);
      if (((!(cbr === null)) && al_eq(nth(0n, cbr), sym("b1-direct")))) {
        const raw = (al_truthy(truthP) ? nth(1n, cbr) : nth(2n, cbr));
        const res = ((al_len(ptM) === 0n) ? raw : xaAirOptLResolveBlkref(raw, ptM, new Map(), 0n));
        return cons(res, true);
      } else {
        return cons(bref, null);
      }
    } else {
      return cons(bref, null);
    }
  }
}

/** Rewrites a jump passing a b1 or boolean-selected val, or a br arm passing its own condition, into a cbr-m join block. */
export function xaAirOptLThreadCbrTerm(term: unknown, insts: unknown, ptM: unknown, cbrM: unknown): unknown {
  if (((term === null) || (al_len(cbrM) === 0n))) {
    return cons(term, null);
  } else {
    const top = al_str(xaAirTermOp(term));
    const targs = xaAirTermArgs(term);
    if ((al_equal(top, "br") &&
      pairp(targs) &&
      pairp(tail(targs)) &&
      pairp(tail(tail(targs))) &&
      al_eq(xaAirVOpTag(nth(0n, targs)), sym("var")))) {
      const cname = xaAirVOpArg1(nth(0n, targs));
      const tr = xaAirOptLThreadBrArm(nth(1n, targs), cname, true, ptM, cbrM);
      const fr = xaAirOptLThreadBrArm(nth(2n, targs), cname, null, ptM, cbrM);
      if ((al_truthy(tail(tr)) || al_truthy(tail(fr)))) {
        return cons(
          xaAirMkTerm("br", [nth(0n, targs), head(tr), head(fr)], xaAirTermSrc(term), xaAirTermAttrs(term)),
          true
        );
      } else {
        return cons(term, null);
      }
    } else if ((!(al_equal(top, "jump") &&
      pairp(targs) &&
      (tail(targs) === null) &&
      al_eq(xaAirVOpTag(head(targs)), sym("blk-ref"))))) {
      return cons(term, null);
    } else {
      const bref0 = head(targs);
      const bref = ((al_len(ptM) === 0n) ? bref0 : xaAirOptLResolveBlkref(bref0, ptM, new Map(), 0n));
      const bname = xaAirVOpArg1(bref);
      const bargs = xaAirVOpArg2(bref);
      const cbr = ((pairp(bargs) && (tail(bargs) === null)) ? (cbrM.get(bname) ?? null) : null);
      if ((cbr === null)) {
        return cons(term, null);
      } else {
        const argOp = head(bargs);
        const ckind = nth(0n, cbr);
        const tRef0 = nth(1n, cbr);
        const fRef0 = nth(2n, cbr);
        const tRef = ((al_len(ptM) === 0n) ? tRef0 : xaAirOptLResolveBlkref(tRef0, ptM, new Map(), 0n));
        const fRef = ((al_len(ptM) === 0n) ? fRef0 : xaAirOptLResolveBlkref(fRef0, ptM, new Map(), 0n));
        if ((!(al_eq(xaAirVOpTag(argOp), sym("var"))))) {
          return cons(term, null);
        } else if (al_eq(ckind, sym("b1-direct"))) {
          return cons(xaAirMkTerm("br", [argOp, tRef, fRef], xaAirTermSrc(term), xaAirTermAttrs(term)), true);
        } else {
          const si = xaAirOptLScanPredSelects(insts, 0n, al_len(insts), new Map(), new Map(), argOp);
          const wantNonNilForT = al_eq(ckind, sym("val-not-nil"));
          if ((si === null)) {
            return cons(term, null);
          } else if ((al_eq(si, sym("nil-val")) || al_eq(si, sym("non-nil-val")))) {
            const target = (al_eq(al_eq(si, sym("non-nil-val")), wantNonNilForT) ? tRef : fRef);
            return cons(xaAirMkTerm("jump", [target], xaAirTermSrc(term), xaAirTermAttrs(term)), true);
          } else {
            const flagOp = nth(0n, si);
            const flagToT = al_eq(nth(1n, si), wantNonNilForT);
            return cons(
              xaAirMkTerm(
                "br",
                [flagOp, (al_truthy(flagToT) ? tRef : fRef), (al_truthy(flagToT) ? fRef : tRef)],
                xaAirTermSrc(term),
                xaAirTermAttrs(term)
              ),
              true
            );
          }
        }
      }
    }
  }
}

/** Applies conditional-branch threading first and falls back to passthrough threading on jump/br/switch terminators. */
export function xaAirOptLThreadTerm(term: unknown, insts: unknown, ptM: unknown, cbrM: unknown): unknown {
  if ((term === null)) {
    return cons(null, null);
  } else {
    const cr = xaAirOptLThreadCbrTerm(term, insts, ptM, cbrM);
    const t1 = head(cr);
    const cchg = tail(cr);
    if ((!(cchg === null))) {
      return cons(xaAirOptCollapseSameBr(t1), true);
    } else {
      const opstr = al_str(xaAirTermOp(t1));
      if (((al_len(ptM) > 0n) &&
        (al_equal(opstr, "jump") || al_equal(opstr, "br") || al_equal(opstr, "switch")))) {
        const r = xaAirOptLThreadOps(xaAirTermArgs(t1), ptM, null, null);
        if ((tail(r) === null)) {
          return cons(t1, null);
        } else {
          const nt = xaAirMkTerm(xaAirTermOp(t1), head(r), xaAirTermSrc(t1), xaAirTermAttrs(t1));
          return cons((al_equal(opstr, "br") ? xaAirOptCollapseSameBr(nt) : nt), true);
        }
      } else {
        return cons(t1, null);
      }
    }
  }
}

/** Threads passthrough block references embedded inside h.case instructions within a block. */
export function xaAirOptLThreadInsts(insts: unknown, i: unknown, n: unknown, ptM: unknown, acc: unknown, chg: unknown): unknown {
  if (((i >= n) || (al_len(ptM) === 0n))) {
    if (((chg === null) || (al_len(ptM) === 0n))) {
      return cons(insts, null);
    } else {
      return cons(xaAirListToVec(reverse(acc)), chg);
    }
  } else {
    const ins = al_vec_ref(insts, i);
    const op = xaAirInstOp(ins);
    const ir = (
      (al_equal(op, "h.case") || al_eq(op, sym("h.case")))
        ? (() => {
          const r = xaAirOptLThreadOps(xaAirInstArgs(ins), ptM, null, null);
          if ((tail(r) === null)) {
            return cons(ins, null);
          } else {
            return cons(
              xaAirMkInst(
                xaAirInstDsts(ins),
                op,
                head(r),
                xaAirInstFacts(ins),
                xaAirInstSrc(ins),
                xaAirInstAttrs(ins)
              ),
              true
            );
          }
        })()
        : cons(ins, null)
    );
    return xaAirOptLThreadInsts(insts, al_wrap((i + 1n)), n, ptM, cons(head(ir), acc), (al_truthy(chg) ? chg : tail(ir)));
  }
}

/** Applies instruction (optional h.case scan) and terminator jump threading across every block in a function. */
export function xaAirOptLThreadBlksOpt(blocks: unknown, b: unknown, nb: unknown, ptM: unknown, cbrM: unknown, scanInstsP: unknown, acc: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return cons(xaAirListToVec(reverse(acc)), chg);
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const ir = (
      al_truthy(scanInstsP)
        ? xaAirOptLThreadInsts(insts, 0n, al_len(insts), ptM, null, null)
        : cons(insts, null)
    );
    const tr = xaAirOptLThreadTerm(xaAirBlkTerm(blk), insts, ptM, cbrM);
    const bchg = al_or(tail(ir), () => tail(tr));
    const nblk = (
      (bchg === null)
        ? blk
        : xaAirMkBlk(
          xaAirBlkId(blk),
          xaAirBlkName(blk),
          xaAirBlkParams(blk),
          head(ir),
          head(tr),
          xaAirBlkAttrs(blk)
        )
    );
    return xaAirOptLThreadBlksOpt(blocks, al_wrap((b + 1n)), nb, ptM, cbrM, scanInstsP, cons(nblk, acc), (al_truthy(chg) ? chg : bchg));
  }
}

/** Orchestrates AIR-L passthrough and boolean-select conditional jump threading, optionally skipping h.case scans. */
export function xaAirOptLJumpThreadCoreOpt(blocks: unknown, scanInstsP: unknown): unknown {
  const nb = al_len(blocks);
  const maps = xaAirOptLPtCbrMaps(blocks, nb);
  const ptM = head(maps);
  const cbrM = tail(maps);
  if (((al_len(ptM) === 0n) && (al_len(cbrM) === 0n))) {
    return cons(blocks, null);
  } else {
    return xaAirOptLThreadBlksOpt(blocks, 0n, nb, ptM, cbrM, scanInstsP, null, null);
  }
}

/** Orchestrates AIR-L passthrough and boolean-select conditional jump threading over a block vector. */
export function xaAirOptLJumpThreadCore(blocks: unknown): unknown {
  return xaAirOptLJumpThreadCoreOpt(blocks, true);
}

/**
 * Combined AIR-L CFG cleanup pass: jump threading -> unreachable block pruning -> `!map` reverse-RPO DCE (reusing RPO & `blkidx`,
 * falling back to use-count DCE whenever handler blocks or `h.case` instructions exist).
 */
export function xaAirOptLCfgDce(fn: unknown): unknown {
  const blocks0 = xaAirFnBlocks(fn);
  const blkidx0 = xaAirFnBlkidx(fn);
  const tr = xaAirOptLJumpThreadCore(blocks0);
  const pr = xaAirOptPruneUnreachableWithRpo(head(tr), blkidx0, null);
  const pblks = nth(0n, pr);
  const exc = al_or(
    xaAirOptHasHandlerP(pblks, 0n, al_len(pblks)),
    () => xaAirOptRpoHasHcaseP(nth(3n, pr), pblks)
  );
  const dr = xaAirOptDceAfterPrune(pr, exc);
  if ((al_truthy(tail(tr)) || al_truthy(nth(2n, pr)) || al_truthy(tail(dr)))) {
    return xaAirOptRebuildFnBi(fn, head(dr), nth(1n, pr));
  } else {
    return fn;
  }
}

/**
 * Zero-live-range boolean constant folding for dominated `sandbox != 2` and `wp > 0` guards in AIR-L.
 * Every folded predicate becomes a compile-time b1 constant without extending any SSA live range (MIR Rule R1).
 * True for FFI runtime calls that enforce the Tier-1 `sandbox == 2` trap on entry and never mutate TC[sandbox].
 */
export function xaAirOptLSbposRtGatedP(rtn: unknown): unknown {
  return (
    al_equal(rtn, "rt_ffi_find_json_special") ||
    (
      al_equal(rtn, "rt_ffi_skip_json_ws") ||
      (
        al_equal(rtn, "rt_ffi_span_eq") ||
        (
          al_equal(rtn, "rt_ffi_memeq") ||
          (
            al_equal(rtn, "rt_ffi_copy_at") ||
            (
              al_equal(rtn, "rt_ffi_memcpy") ||
              (
                al_equal(rtn, "rt_ffi_memset") ||
                (
                  al_equal(rtn, "rt_ffi_read_u8") ||
                  (
                    al_equal(rtn, "rt_ffi_write_u8") ||
                    (
                      al_equal(rtn, "rt_ffi_read_i64") ||
                      (
                        al_equal(rtn, "rt_ffi_read_i64_fx") ||
                        (
                          al_equal(rtn, "rt_ffi_write_i64") ||
                          (
                            al_equal(rtn, "rt_ffi_read_i32") ||
                            (
                              al_equal(rtn, "rt_ffi_read_u32") ||
                              (
                                al_equal(rtn, "rt_ffi_write_i32") ||
                                (
                                  al_equal(rtn, "rt_ffi_read_u32_be") ||
                                  (
                                    al_equal(rtn, "rt_ffi_write_u32_be") ||
                                    (
                                      al_equal(rtn, "rt_ffi_read_u64_be") ||
                                      (
                                        al_equal(rtn, "rt_ffi_write_u64_be") ||
                                        (
                                          al_equal(rtn, "rt_ffi_read_f64") ||
                                          (
                                            al_equal(rtn, "rt_ffi_write_f64") ||
                                            (
                                              al_equal(rtn, "rt_ffi_read_f32") ||
                                              (
                                                al_equal(rtn, "rt_ffi_write_f32") ||
                                                (
                                                  al_equal(rtn, "rt_ffi_f64_dot_ptr_u") ||
                                                  (
                                                    al_equal(rtn, "rt_ffi_parse_f64_to") ||
                                                    (
                                                      al_equal(rtn, "rt_ffi_scan_copy_json_str") ||
                                                      (
                                                        al_equal(rtn, "rt_ffi_parse_i64_to") ||
                                                        (
                                                          al_equal(rtn, "rt_ffi_read_leb128_to") ||
                                                          (
                                                            al_equal(rtn, "rt_ffi_read_zigzag_to") ||
                                                            (
                                                              al_equal(rtn, "rt_ffi_read_zigzag_array") ||
                                                              (
                                                                al_equal(rtn, "rt_ffi_write_leb128") ||
                                                                (
                                                                  al_equal(rtn, "rt_ffi_write_zigzag") ||
                                                                  (
                                                                    al_equal(rtn, "rt_ffi_write_zigzag_from") ||
                                                                    (
                                                                      al_equal(rtn, "rt_ffi_write_zigzag_array") ||
                                                                      (al_equal(rtn, "rt_ffi_write_bytes") || al_equal(rtn, "rt_ffi_write_i64_dec"))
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
              )
            )
          )
        )
      )
    )
  );
}

/** True for verified call.rt targets that cannot mutate TC[sandbox] (Tier-1 FFI, read-only scan/string, pure numeric). */
export function xaAirOptLSbposRtPureP(rtn: unknown): unknown {
  return al_or(
    xaAirOptLSbposRtGatedP(rtn),
    () => (
      al_equal(rtn, "rt_b_bytes_find_json_special") ||
      (
        al_equal(rtn, "rt_b_bytes_skip_json_ws") ||
        (
          al_equal(rtn, "rt_b_bytes_find_byte") ||
          (
            al_equal(rtn, "rt_b_bytes_find_byte_in") ||
            (
              al_equal(rtn, "rt_b_bytes_find_html_special") ||
              (
                al_equal(rtn, "rt_b_bytes_u32_at") ||
                (
                  al_equal(rtn, "rt_b_string_eq_at") ||
                  (
                    al_equal(rtn, "rt_b_char_code_at") ||
                    (
                      al_equal(rtn, "rt_add2") ||
                      (
                        al_equal(rtn, "rt_sub2") ||
                        (
                          al_equal(rtn, "rt_mul2") ||
                          (
                            al_equal(rtn, "rt_add2_fold") ||
                            (
                              al_equal(rtn, "rt_sub2_fold") ||
                              (
                                al_equal(rtn, "rt_mul2_fold") ||
                                (
                                  al_equal(rtn, "rt_b_lt") ||
                                  (
                                    al_equal(rtn, "rt_b_le") ||
                                    (
                                      al_equal(rtn, "rt_b_gt") ||
                                      (al_equal(rtn, "rt_b_ge") || (al_equal(rtn, "rt_b_eq") || al_equal(rtn, "rt_f64_unbox")))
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

/** Allowlist of non-call AIR-L/AIR-H instructions that cannot mutate TC[sandbox] (all stores/calls clear by default). */
export function xaAirOptLSbposSafeOpP(op: unknown): unknown {
  if ((al_len(op) < 3n)) {
    return null;
  } else {
    const c0 = al_at(op, 0n);
    const c2 = al_at(op, 2n);
    if ((c0 === 104n)) {
      return (
        al_equal(op, "h.const") ||
        (
          al_equal(op, "h.refine") ||
          (al_equal(op, "h.check") || (al_equal(op, "h.is") || al_equal(op, "h.copy")))
        )
      );
    } else if ((!(c0 === 108n))) {
      return null;
    } else if ((c2 === 97n)) {
      return (al_equal(op, "l.add") || (al_equal(op, "l.add.ovf") || al_equal(op, "l.and")));
    } else if ((c2 === 98n)) {
      return (al_equal(op, "l.bits.f64") || (al_equal(op, "l.bitcast") || al_equal(op, "l.bswap")));
    } else if ((c2 === 99n)) {
      return (
        al_equal(op, "l.copy") ||
        (
          al_equal(op, "l.clz") ||
          (
            al_equal(op, "l.ctz") ||
            (
              al_equal(op, "l.cvt.f64.f32") ||
              (
                al_equal(op, "l.cvt.f32.f64") ||
                (al_equal(op, "l.cvt.f64.i64") || al_equal(op, "l.cvt.i64.f64"))
              )
            )
          )
        )
      );
    } else if ((c2 === 101n)) {
      return al_equal(op, "l.eq");
    } else if ((c2 === 102n)) {
      return (
        al_equal(op, "l.fix.word") ||
        (
          al_equal(op, "l.fadd") ||
          (
            al_equal(op, "l.fsub") ||
            (
              al_equal(op, "l.fmul") ||
              (
                al_equal(op, "l.fdiv") ||
                (
                  al_equal(op, "l.feq") ||
                  (
                    al_equal(op, "l.flt") ||
                    (
                      al_equal(op, "l.fle") ||
                      (
                        al_equal(op, "l.fgt") ||
                        (
                          al_equal(op, "l.fge") ||
                          (
                            al_equal(op, "l.fne") ||
                            (
                              al_equal(op, "l.f64.to.i64") ||
                              (
                                al_equal(op, "l.f64.bits") ||
                                (
                                  al_equal(op, "l.fmin") ||
                                  (
                                    al_equal(op, "l.fmax") ||
                                    (
                                      al_equal(op, "l.fcmp") ||
                                      (
                                        al_equal(op, "l.fsqrt") ||
                                        (
                                          al_equal(op, "l.ffloor") ||
                                          (
                                            al_equal(op, "l.fceil") ||
                                            (al_equal(op, "l.ftrunc") || (al_equal(op, "l.fma") || al_equal(op, "l.fmsub")))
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
    } else if ((c2 === 103n)) {
      return (al_equal(op, "l.gt") || al_equal(op, "l.ge"));
    } else if ((c2 === 105n)) {
      return (al_equal(op, "l.i64.to.ptr") || al_equal(op, "l.i64.to.f64"));
    } else if ((c2 === 108n)) {
      return (
        al_equal(op, "l.load") ||
        (
          al_equal(op, "l.loadx") ||
          (al_equal(op, "l.load.imm") || (al_equal(op, "l.lt") || al_equal(op, "l.le")))
        )
      );
    } else if ((c2 === 109n)) {
      return (al_equal(op, "l.mul") || (al_equal(op, "l.mul.ovf") || al_equal(op, "l.memcpy")));
    } else if ((c2 === 110n)) {
      return (
        al_equal(op, "l.ne") ||
        (al_equal(op, "l.neg") || (al_equal(op, "l.not") || al_equal(op, "l.nop")))
      );
    } else if ((c2 === 111n)) {
      return al_equal(op, "l.or");
    } else if ((c2 === 112n)) {
      return (al_equal(op, "l.ptr.to.i64") || al_equal(op, "l.popcnt"));
    } else if ((c2 === 115n)) {
      return (
        al_equal(op, "l.sub") ||
        (
          al_equal(op, "l.sub.ovf") ||
          (
            al_equal(op, "l.shl") ||
            (
              al_equal(op, "l.shr") ||
              (
                al_equal(op, "l.sar") ||
                (
                  al_equal(op, "l.select") ||
                  (al_equal(op, "l.sext") || (al_equal(op, "l.store") || al_equal(op, "l.storex")))
                )
              )
            )
          )
        )
      );
    } else if ((c2 === 116n)) {
      return (al_equal(op, "l.tag") || (al_equal(op, "l.tc.load") || al_equal(op, "l.trunc")));
    } else if ((c2 === 117n)) {
      return (
        al_equal(op, "l.untag") ||
        (
          al_equal(op, "l.ult") ||
          (al_equal(op, "l.ule") || (al_equal(op, "l.ugt") || al_equal(op, "l.uge")))
        )
      );
    } else if ((c2 === 118n)) {
      return al_equal(op, "l.val.bits");
    } else if ((c2 === 120n)) {
      return al_equal(op, "l.xor");
    } else if ((c2 === 122n)) {
      return al_equal(op, "l.zext");
    } else {
      return null;
    }
  }
}

/** True when an instruction is a canonical unindexed `(l.tc.load (type i64) (sym sandbox))` with no special attrs. */
export function xaAirOptLSbposTcSbP(op: unknown, args: unknown, attrs: unknown): unknown {
  return (
    al_equal(op, "l.tc.load") &&
    (
      al_bool((attrs === null)) &&
      (
        pairp(args) &&
        (
          pairp(tail(args)) &&
          (
            al_bool((tail(tail(args)) === null)) &&
            (
              al_eq(xaAirVOpTag(head(args)), sym("imm-type")) &&
              (
                al_equal(al_str(xaAirVOpArg1(head(args))), "i64") &&
                (
                  al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-sym")) &&
                  al_equal(al_str(xaAirVOpArg1(nth(1n, args))), "sandbox")
                )
              )
            )
          )
        )
      )
    )
  );
}

/** Returns the SSA var name when `args` holds one `'var` and one `(imm-i want)` in either order, else nil. */
export function xaAirOptLSbposVarImm(args: unknown, want: unknown): unknown {
  if ((pairp(args) && pairp(tail(args)) && (tail(tail(args)) === null))) {
    const a = head(args);
    const b = nth(1n, args);
    if ((al_eq(xaAirVOpTag(a), sym("var")) &&
      al_eq(xaAirVOpTag(b), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(b), want))) {
      return xaAirVOpArg1(a);
    } else if ((al_eq(xaAirVOpTag(b), sym("var")) &&
      al_eq(xaAirVOpTag(a), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(a), want))) {
      return xaAirVOpArg1(b);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Returns the SSA var name `v` for `(l.gt v (i 0))` or `(l.lt (i 0) v)`, else nil. */
export function xaAirOptLSbposGt0Var(op: unknown, args: unknown): unknown {
  if ((pairp(args) && pairp(tail(args)) && (tail(tail(args)) === null))) {
    const a = head(args);
    const b = nth(1n, args);
    if ((al_equal(op, "l.gt") &&
      al_eq(xaAirVOpTag(a), sym("var")) &&
      al_eq(xaAirVOpTag(b), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(b), 0n))) {
      return xaAirVOpArg1(a);
    } else if ((al_equal(op, "l.lt") &&
      al_eq(xaAirVOpTag(a), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(a), 0n) &&
      al_eq(xaAirVOpTag(b), sym("var")))) {
      return xaAirVOpArg1(b);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Extracts an SSA var name from `(nth k args)` when the operand is `'var`, else nil. Used to record proven
 * non-null pointer slots on return from verified FFI runtime calls.
 */
export function xaAirOptLSbposNthVarName(args: unknown, k: unknown): unknown {
  const n = xaListLen(args);
  if ((k < n)) {
    const a = nth(k, args);
    if (((!(a === null)) && al_eq(xaAirVOpTag(a), sym("var")))) {
      return xaAirVOpArg1(a);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Puts `v` into `m` when `v` is non-nil; returns `m` unchanged otherwise. */
export function xaAirOptLSbposMaybePut(m: unknown, v: unknown): unknown {
  if ((v === null)) {
    return m;
  } else {
    return mapPut(m, v, true);
  }
}

/** Records proven (val.bits p) > 0 on canonical user-space platforms (< 2^63); never populate with weaker !=0 facts pointer arguments guaranteed on normal return from verified FFI runtime calls. */
export function xaAirOptLSbposRtNzArgs(rtn: unknown, args: unknown, zeroM: unknown, nzM: unknown): unknown {
  const a1 = (pairp(tail(args)) ? nth(1n, args) : null);
  const p1 = (((!(a1 === null)) && al_eq(xaAirVOpTag(a1), sym("var"))) ? xaAirVOpArg1(a1) : null);
  if ((p1 === null)) {
    return nzM;
  } else if ((al_equal(rtn, "rt_ffi_find_json_special") ||
    al_equal(rtn, "rt_ffi_skip_json_ws") ||
    al_equal(rtn, "rt_ffi_span_eq") ||
    al_equal(rtn, "rt_ffi_memset"))) {
    return mapPut(nzM, p1, true);
  } else if (al_equal(rtn, "rt_ffi_memcpy")) {
    const m1 = mapPut(nzM, p1, true);
    const a2 = (pairp(tail(tail(args))) ? nth(2n, args) : null);
    if (((!(a2 === null)) && al_eq(xaAirVOpTag(a2), sym("var")))) {
      return mapPut(m1, xaAirVOpArg1(a2), true);
    } else {
      return m1;
    }
  } else if ((al_equal(rtn, "rt_ffi_copy_at") ||
    al_equal(rtn, "rt_ffi_memeq") ||
    al_equal(rtn, "rt_ffi_write_zigzag_from") ||
    al_equal(rtn, "rt_ffi_write_zigzag_array"))) {
    const m1 = mapPut(nzM, p1, true);
    const a3 = ((pairp(tail(tail(args))) && pairp(tail(tail(tail(args))))) ? nth(3n, args) : null);
    if (((!(a3 === null)) && al_eq(xaAirVOpTag(a3), sym("var")))) {
      return mapPut(m1, xaAirVOpArg1(a3), true);
    } else {
      return m1;
    }
  } else if ((al_equal(rtn, "rt_ffi_scan_copy_json_str") ||
    al_equal(rtn, "rt_ffi_parse_i64_to") ||
    al_equal(rtn, "rt_ffi_parse_f64_to") ||
    al_equal(rtn, "rt_ffi_read_leb128_to") ||
    al_equal(rtn, "rt_ffi_read_zigzag_to") ||
    al_equal(rtn, "rt_ffi_read_zigzag_array"))) {
    const m1 = mapPut(nzM, p1, true);
    return xaAirOptLSbposMaybePut(m1, xaAirOptLSbposNthVarName(args, 4n));
  } else if ((al_equal(rtn, "rt_ffi_read_u8") ||
    al_equal(rtn, "rt_ffi_write_u8") ||
    al_equal(rtn, "rt_ffi_read_i64") ||
    al_equal(rtn, "rt_ffi_read_i64_fx") ||
    al_equal(rtn, "rt_ffi_write_i64") ||
    al_equal(rtn, "rt_ffi_read_i32") ||
    al_equal(rtn, "rt_ffi_read_u32") ||
    al_equal(rtn, "rt_ffi_write_i32") ||
    al_equal(rtn, "rt_ffi_read_u32_be") ||
    al_equal(rtn, "rt_ffi_write_u32_be") ||
    al_equal(rtn, "rt_ffi_read_u64_be") ||
    al_equal(rtn, "rt_ffi_write_u64_be") ||
    al_equal(rtn, "rt_ffi_read_f64") ||
    al_equal(rtn, "rt_ffi_write_f64") ||
    al_equal(rtn, "rt_ffi_read_f32") ||
    al_equal(rtn, "rt_ffi_write_f32") ||
    al_equal(rtn, "rt_ffi_write_leb128") ||
    al_equal(rtn, "rt_ffi_write_zigzag") ||
    al_equal(rtn, "rt_ffi_write_bytes") ||
    al_equal(rtn, "rt_ffi_write_i64_dec") ||
    al_equal(rtn, "rt_ffi_ptr_add"))) {
    return mapPut(nzM, p1, true);
  } else {
    return nzM;
  }
}

/** True when a `call.rt` target is verified to return a tagged fixnum on every normal-return path. */
export function xaAirOptLSbposRtFixRetP(rtn: unknown): unknown {
  return (
    al_equal(rtn, "rt_ffi_read_u8") ||
    (
      al_equal(rtn, "rt_ffi_read_i64_fx") ||
      (
        al_equal(rtn, "rt_ffi_read_i32") ||
        (
          al_equal(rtn, "rt_ffi_read_u32") ||
          (
            al_equal(rtn, "rt_ffi_read_u32_be") ||
            (
              al_equal(rtn, "rt_ffi_scan_copy_json_str") ||
              (
                al_equal(rtn, "rt_ffi_parse_i64_to") ||
                (
                  al_equal(rtn, "rt_ffi_parse_f64_to") ||
                  (
                    al_equal(rtn, "rt_ffi_read_leb128_to") ||
                    (
                      al_equal(rtn, "rt_ffi_read_zigzag_to") ||
                      (
                        al_equal(rtn, "rt_ffi_read_zigzag_array") ||
                        (
                          al_equal(rtn, "rt_ffi_write_leb128") ||
                          (
                            al_equal(rtn, "rt_ffi_write_zigzag") ||
                            (
                              al_equal(rtn, "rt_ffi_write_zigzag_from") ||
                              (
                                al_equal(rtn, "rt_ffi_write_zigzag_array") ||
                                (
                                  al_equal(rtn, "rt_ffi_write_bytes") ||
                                  (
                                    al_equal(rtn, "rt_ffi_write_i64_dec") ||
                                    (al_equal(rtn, "rt_ffi_find_json_special") || al_equal(rtn, "rt_ffi_skip_json_ws"))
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
 * True when operand `opnd` is a proven fixnum SSA variable under `fix-v` (raw `'imm-i` immediates are never
 * treated as tagged `val` fixnums, preventing any unboxed-immediate confusion on `l.select` or block edges).
 */
export function xaAirOptLSbposOpIsFixP(opnd: unknown, ptype: unknown, fixV: unknown): unknown {
  return (al_eq(xaAirVOpTag(opnd), sym("var")) && al_bool(fixV.has(xaAirVOpArg1(opnd))));
}

/**
 * True for instruction forms that introduce a fresh provably-fix-tagged value: `l.fix.word`, any
 * instruction whose refinement facts already carry the "fix" bit, fixnum `h.const` / copy / refine / select,
 * or single-dst `call.rt` to a runtime routine proven to always return a tagged fixnum on normal return.
 */
export function xaAirOptLSbposDefAddsFixP(op: unknown, ins: unknown, fixV: unknown): unknown {
  if (al_equal(op, "l.fix.word")) {
    return true;
  } else if (al_truthy(xaAirVHasFactP(xaAirInstFacts(ins), "fix"))) {
    return true;
  } else if (al_equal(op, "h.const")) {
    const dsts = xaAirInstDsts(ins);
    const args = xaAirInstArgs(ins);
    return (
      pairp(dsts)
        ? (
          (tail(dsts) === null)
            ? (
              pairp(args)
                ? (
                  (tail(args) === null)
                    ? (
                      al_equal(al_str(xaAirVParamType(head(dsts))), "val")
                        ? (
                          al_eq(xaAirVOpTag(head(args)), sym("imm-i"))
                            ? xaAirLFixnumFits(xaAirVOpArg1(head(args)))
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
  } else if ((al_equal(op, "h.refine") || al_equal(op, "h.copy") || al_equal(op, "l.copy"))) {
    const args = xaAirInstArgs(ins);
    return (
      pairp(args) &&
      (al_eq(xaAirVOpTag(head(args)), sym("var")) && al_bool(fixV.has(xaAirVOpArg1(head(args)))))
    );
  } else if (al_equal(op, "l.select")) {
    const dsts = xaAirInstDsts(ins);
    const args = xaAirInstArgs(ins);
    return (
      pairp(dsts)
        ? (
          (tail(dsts) === null)
            ? (
              pairp(args)
                ? (
                  pairp(tail(args))
                    ? (
                      pairp(tail(tail(args)))
                        ? (() => {
                          const dty = xaAirVParamType(head(dsts));
                          return (
                            al_equal(al_str(dty), "val")
                              ? (
                                al_truthy(xaAirOptLSbposOpIsFixP(nth(1n, args), dty, fixV))
                                  ? xaAirOptLSbposOpIsFixP(nth(2n, args), dty, fixV)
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
    );
  } else if (al_equal(op, "call.rt")) {
    const args = xaAirInstArgs(ins);
    const a0 = (pairp(args) ? head(args) : null);
    return (
      (!(a0 === null))
        ? (
          al_eq(xaAirVOpTag(a0), sym("imm-sym"))
            ? xaAirOptLSbposRtFixRetP(al_str(xaAirVOpArg1(a0)))
            : null
        )
        : null
    );
  } else {
    return null;
  }
}

/**
 * Seeds the entry fix-v set from function parameters (block 0's params) that carry the "fix" refinement fact,
 * so closed-world guard-elided `i64`/fixnum params participate in the `(l.gt (l.val.bits p) 0)` fold.
 */
export function xaAirOptLSbposInitFixVParams(params: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return acc;
  } else {
    const p = head(params);
    return xaAirOptLSbposInitFixVParams(tail(params), (
      al_truthy(xaAirVHasFactP(xaAirVParamFacts(p), "fix"))
        ? mapPut(acc, xaAirVParamName(p), true)
        : acc
    ));
  }
}

/** Unified in-place `!map` prescan over reachable blocks in RPO order, tracking `has-cand` and `has-sb` (`l.tc.load sandbox`). */
// local
/** @unique zeroM: !map, vbM: !map, a7M: !map, fixM: !map, nfixM: !map, gt0M: !map */
function xaAirOptLSbposPrescanU(rpo: unknown, blocks: readonly unknown[], insts: unknown, i: bigint, ni: bigint, hasCand: unknown, hasSb: unknown, zeroM: ReadonlyMap<unknown, unknown>, vbM: ReadonlyMap<unknown, unknown>, a7M: ReadonlyMap<unknown, unknown>, fixM: ReadonlyMap<unknown, unknown>, nfixM: ReadonlyMap<unknown, unknown>, gt0M: ReadonlyMap<unknown, unknown>): unknown {
  if ((i < ni)) {
    const ins = al_vec_ref(insts, i);
    const op0 = xaAirInstOp(ins);
    const op = (stringp(op0) ? op0 : al_str(op0));
    const c0 = ((al_len(op) > 2n) ? al_at(op, 0n) : 0n);
    const c2 = ((al_len(op) > 2n) ? al_at(op, 2n) : 0n);
    if ((!(((c0 === 104n) && (c2 === 99n)) ||
      ((c0 === 108n) &&
        ((c2 === 118n) ||
          (c2 === 97n) ||
          (c2 === 101n) ||
          (c2 === 110n) ||
          (c2 === 103n) ||
          (c2 === 108n) ||
          (c2 === 116n)))))) {
      return xaAirOptLSbposPrescanU(rpo, blocks, insts, al_wrap((i + 1n)), ni, hasCand, hasSb, zeroM, vbM, a7M, fixM, nfixM, gt0M);
    } else {
      const dsts = xaAirInstDsts(ins);
      const d0 = ((pairp(dsts) && (tail(dsts) === null)) ? xaAirVDstName(head(dsts)) : null);
      const args = xaAirInstArgs(ins);
      const zHit = (
        al_bool((!(d0 === null))) &&
        (
          al_bool((c0 === 104n)) &&
          (
            al_equal(op, "h.const") &&
            (
              pairp(args) &&
              (
                al_bool((tail(args) === null)) &&
                (al_eq(xaAirVOpTag(head(args)), sym("imm-i")) && al_equal(xaAirVOpArg1(head(args)), 0n))
              )
            )
          )
        )
      );
      const vbHit = (
        al_bool((!(d0 === null))) &&
        (
          al_bool((c2 === 118n)) &&
          (
            al_equal(op, "l.val.bits") &&
            (pairp(args) && (al_bool((tail(args) === null)) && al_eq(xaAirVOpTag(head(args)), sym("var"))))
          )
        )
      );
      const vb1: ReadonlyMap<unknown, unknown> = (al_truthy(vbHit) ? mapPut(vbM, d0, xaAirVOpArg1(head(args))) : vbM); // !unique
      const a7v = (
        ((!(d0 === null)) && (c2 === 97n) && al_equal(op, "l.and"))
          ? xaAirOptLSbposVarImm(args, 7n)
          : null
      );
      const a71: ReadonlyMap<unknown, unknown> = (((!(a7v === null)) && vb1.has(a7v)) ? mapPut(a7M, d0, (vb1.get(a7v) ?? null)) : a7M); // !unique
      const eq0v = (
        ((!(d0 === null)) && (c2 === 101n) && al_equal(op, "l.eq"))
          ? xaAirOptLSbposVarImm(args, 0n)
          : null
      );
      const fixVal = ((!(eq0v === null)) ? (a71.get(eq0v) ?? null) : null);
      const fixHit = al_bool((!(fixVal === null)));
      const ne0v = (
        ((!(d0 === null)) && (c2 === 110n) && al_equal(op, "l.ne"))
          ? xaAirOptLSbposVarImm(args, 0n)
          : null
      );
      const nfixVal = ((!(ne0v === null)) ? (a71.get(ne0v) ?? null) : null);
      const nfixHit = al_bool((!(nfixVal === null)));
      const gtv = ((((c2 === 103n) || (c2 === 108n)) && (!(d0 === null))) ? xaAirOptLSbposGt0Var(op, args) : null);
      const sbHit = ((c2 === 116n) ? xaAirOptLSbposTcSbP(op, args, xaAirInstAttrs(ins)) : null);
      return xaAirOptLSbposPrescanU(rpo, blocks, insts, al_wrap((i + 1n)), ni, (
        al_truthy(hasCand)
          ? hasCand
          : (al_truthy(sbHit) ? sbHit : ((!(gtv === null)) ? true : (al_truthy(fixHit) ? fixHit : nfixHit)))
      ), (al_truthy(hasSb) ? hasSb : sbHit), (al_truthy(zHit) ? mapPut(zeroM, d0, true) : zeroM), vb1, a71, (al_truthy(fixHit) ? mapPut(fixM, d0, fixVal) : fixM), (al_truthy(nfixHit) ? mapPut(nfixM, d0, nfixVal) : nfixM), ((!(gtv === null)) ? mapPut(gt0M, d0, gtv) : gt0M));
    }
  } else if ((rpo === null)) {
    return [hasCand, zeroM, vbM, fixM, nfixM, gt0M, hasSb];
  } else {
    const nis = xaAirBlkInsts(al_vec_ref(blocks, head(rpo)));
    return xaAirOptLSbposPrescanU(tail(rpo), blocks, nis, 0n, al_len(nis), hasCand, hasSb, zeroM, vbM, a7M, fixM, nfixM, gt0M);
  }
}

/** Prescans all reachable blocks in RPO order using in-place `!map`s so every SSA def is seen before its uses. */
export function xaAirOptLSbposPrescanRpo(rpo: unknown, blocks: unknown, hasCand: unknown, zeroM: unknown, vbM: unknown, a7M: unknown, fixM: unknown, nfixM: unknown, gt0M: unknown): unknown {
  return xaAirOptLSbposPrescanU(rpo, blocks, null, 0n, 0n, hasCand, null, new Map(), new Map(), new Map(), new Map(), new Map(), new Map());
}

/**
 * Intersects keys of `ks` against `other`, accumulating matching entries into `acc`.
 * Unordered `map-fold` intersection of two boolean fact maps (order-independent, zero `map-keys` sort).
 */
// local
function xaAirOptLSbposMapInterFold(m1: unknown, other: unknown): unknown {
  return al_map_fold(((acc, k, _v) => {
    if (other.has(k)) {
      return mapPut(acc, k, true);
    } else {
      return acc;
    }
  }), new Map(), m1);
}

/**
 * Computes the key intersection of two boolean fact maps (every value is `t`): an operand contained in the other is
 * the result as is; otherwise the smaller map's keys are folded.
 */
export function xaAirOptLSbposMapInter(m1: unknown, m2: unknown): unknown {
  const n1 = al_len(m1);
  const n2 = al_len(m2);
  if (al_eq(m1, m2)) {
    return m1;
  } else if (((n1 === 0n) || (n2 === 0n))) {
    return new Map();
  } else if ((n1 <= n2)) {
    if (al_truthy(xaAirVSetKeysSubP(m1, m2))) {
      return m1;
    } else {
      return xaAirOptLSbposMapInterFold(m1, m2);
    }
  } else if (al_truthy(xaAirVSetKeysSubP(m2, m1))) {
    return m2;
  } else {
    return xaAirOptLSbposMapInterFold(m2, m1);
  }
}

/** True when two boolean fact maps contain the exact same key set. */
export function xaAirOptLSbposMapEqP(m1: unknown, m2: unknown): unknown {
  return ((al_len(m1) === al_len(m2)) ? xaAirVSetKeysSubP(m1, m2) : null);
}

/** Lattice meet of two dataflow states (`'top` is the identity element). */
export function xaAirOptLSbposMeet(s1: unknown, s2: unknown): unknown {
  if ((al_eq(s1, sym("top")) || al_eq(s1, s2))) {
    return s2;
  } else if (al_eq(s2, sym("top"))) {
    return s1;
  } else {
    return [
      (al_truthy(nth(0n, s1)) ? nth(0n, s2) : null),
      xaAirOptLSbposMapInter(nth(1n, s1), nth(1n, s2)),
      xaAirOptLSbposMapInter(nth(2n, s1), nth(2n, s2)),
      xaAirOptLSbposMapInter(nth(3n, s1), nth(3n, s2)),
      xaAirOptLSbposMapInter(nth(4n, s1), nth(4n, s2))
    ];
  }
}

/** Exact structural equality on two concrete dataflow states (for fixpoint convergence). */
export function xaAirOptLSbposStateEqP(s1: unknown, s2: unknown): unknown {
  if (al_eq(s1, s2)) {
    return true;
  } else if ((al_eq(s1, sym("top")) || al_eq(s2, sym("top")))) {
    return null;
  } else {
    return (
      al_eq(nth(0n, s1), nth(0n, s2))
        ? (
          al_truthy(xaAirOptLSbposMapEqP(nth(1n, s1), nth(1n, s2)))
            ? (
              al_truthy(xaAirOptLSbposMapEqP(nth(2n, s1), nth(2n, s2)))
                ? (
                  al_truthy(xaAirOptLSbposMapEqP(nth(3n, s1), nth(3n, s2)))
                    ? xaAirOptLSbposMapEqP(nth(4n, s1), nth(4n, s2))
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

/** Transfers `(sb-not2 pos-m pos-v nz-v fix-v)` plus intra-block `sb-loads`/`sb-eq2s` across one block's instructions. */
export function xaAirOptLSbposXferInsts(insts: unknown, i: unknown, n: unknown, sb: unknown, posM: unknown, posV: unknown, nzV: unknown, fixV: unknown, sbLoads: unknown, sbEq2s: unknown, zeroM: unknown): unknown {
  if ((i >= n)) {
    return cons([sb, posM, posV, nzV, fixV], sbEq2s);
  } else {
    const ins = al_vec_ref(insts, i);
    const op0 = xaAirInstOp(ins);
    const op = (stringp(op0) ? op0 : al_str(op0));
    const dsts = xaAirInstDsts(ins);
    const d0 = ((pairp(dsts) && (tail(dsts) === null)) ? xaAirVDstName(head(dsts)) : null);
    const args = xaAirInstArgs(ins);
    const attrs = xaAirInstAttrs(ins);
    const fixV_2 = (
      ((!(d0 === null)) && al_truthy(xaAirOptLSbposDefAddsFixP(op, ins, fixV)))
        ? mapPut(fixV, d0, true)
        : fixV
    );
    if (((!(d0 === null)) &&
      al_equal(op, "call.rt") &&
      pairp(args) &&
      al_eq(xaAirVOpTag(head(args)), sym("imm-sym")))) {
      const rtn = al_str(xaAirVOpArg1(head(args)));
      const nz1 = xaAirOptLSbposRtNzArgs(rtn, args, zeroM, nzV);
      if (al_truthy(xaAirOptLSbposRtGatedP(rtn))) {
        return xaAirOptLSbposXferInsts(insts, al_wrap((i + 1n)), n, true, posM, posV, nz1, fixV_2, sbLoads, sbEq2s, zeroM);
      } else if (al_truthy(xaAirOptLSbposRtPureP(rtn))) {
        return xaAirOptLSbposXferInsts(insts, al_wrap((i + 1n)), n, sb, posM, posV, nz1, fixV_2, sbLoads, sbEq2s, zeroM);
      } else {
        return xaAirOptLSbposXferInsts(insts, al_wrap((i + 1n)), n, null, posM, posV, nz1, fixV_2, new Map(), new Map(), zeroM);
      }
    } else if (((!(d0 === null)) && al_truthy(xaAirOptLSbposTcSbP(op, args, attrs)))) {
      return xaAirOptLSbposXferInsts(insts, al_wrap((i + 1n)), n, sb, posM, posV, nzV, fixV_2, mapPut(sbLoads, d0, true), sbEq2s, zeroM);
    } else if (((!(d0 === null)) && al_equal(op, "l.eq"))) {
      const sbm = xaAirOptLSbposVarImm(args, 2n);
      const eq1 = (((!(sbm === null)) && sbLoads.has(sbm)) ? mapPut(sbEq2s, d0, true) : sbEq2s);
      return xaAirOptLSbposXferInsts(insts, al_wrap((i + 1n)), n, sb, posM, posV, nzV, fixV_2, sbLoads, eq1, zeroM);
    } else if (al_truthy(xaAirOptLSbposSafeOpP(op))) {
      return xaAirOptLSbposXferInsts(insts, al_wrap((i + 1n)), n, sb, posM, posV, nzV, fixV_2, sbLoads, sbEq2s, zeroM);
    } else {
      return xaAirOptLSbposXferInsts(insts, al_wrap((i + 1n)), n, null, posM, posV, nzV, fixV_2, new Map(), new Map(), zeroM);
    }
  }
}

/** Removes all block-parameter names in `params` from `fix-v` (conservative fallback for unmatched/mismatched edges). */
export function xaAirOptLSbposDelParams(params: unknown, fixV: unknown): unknown {
  if ((params === null)) {
    return fixV;
  } else {
    const pn = xaAirVParamName(head(params));
    return xaAirOptLSbposDelParams(tail(params), (fixV.has(pn) ? mapDel(fixV, pn) : fixV));
  }
}

/**
 * Simultaneously binds `params` from incoming `eargs` against snapshot `old-fix`, setting proven-fix params and
 * clearing non-fix params so backedges cannot retain stale loop-header facts from prior fixpoint iterations.
 */
export function xaAirOptLSbposBindParamsLoop(params: unknown, eargs: unknown, oldFix: unknown, curFix: unknown): unknown {
  if ((params === null)) {
    return curFix;
  } else {
    const p = head(params);
    const pn = xaAirVParamName(p);
    const pt = xaAirVParamType(p);
    const ok = al_or(
      xaAirVHasFactP(xaAirVParamFacts(p), "fix"),
      () => xaAirOptLSbposOpIsFixP(head(eargs), pt, oldFix)
    );
    const nf = (al_truthy(ok) ? mapPut(curFix, pn, true) : (curFix.has(pn) ? mapDel(curFix, pn) : curFix));
    return xaAirOptLSbposBindParamsLoop(tail(params), tail(eargs), oldFix, nf);
  }
}

/** Applies incoming edge argument list `eargs` to target block parameters `bparams` on state `st`. */
export function xaAirOptLSbposWithEdgeParams(st: unknown, bparams: unknown, eargs: unknown): unknown {
  if ((bparams === null)) {
    return st;
  } else {
    const oldFx = nth(4n, st);
    const newFx = (
      (xaListLen(bparams) === xaListLen(eargs))
        ? xaAirOptLSbposBindParamsLoop(bparams, eargs, oldFx, oldFx)
        : xaAirOptLSbposDelParams(bparams, oldFx)
    );
    return [nth(0n, st), nth(1n, st), nth(2n, st), nth(3n, st), newFx];
  }
}

/** Conservatively clears all `bparams` from `st`'s `fix-v` when no matching edge-argument list is available. */
export function xaAirOptLSbposClearEdgeParams(st: unknown, bparams: unknown): unknown {
  if ((bparams === null)) {
    return st;
  } else {
    return [nth(0n, st), nth(1n, st), nth(2n, st), nth(3n, st), xaAirOptLSbposDelParams(bparams, nth(4n, st))];
  }
}

/** Refines a `br` predecessor's exit state for its true (`is-true-p=t`) or false arm when `bt != bf`. */
export function xaAirOptLSbposBrArmState(outPair: unknown, cOp: unknown, isTrueP: unknown, bt: unknown, bf: unknown, info: unknown): unknown {
  const st = head(outPair);
  const sbEq2s = tail(outPair);
  if (((!(al_eq(xaAirVOpTag(cOp), sym("var")))) || (bt === null) || (bf === null) || (bt === bf))) {
    return st;
  } else {
    const cn = xaAirVOpArg1(cOp);
    const sb = nth(0n, st);
    const posM = nth(1n, st);
    const posV = nth(2n, st);
    const nzV = nth(3n, st);
    const fixV = nth(4n, st);
    const vbM = nth(2n, info);
    const fixM = nth(3n, info);
    const gt0M = nth(5n, info);
    if ((!al_truthy(isTrueP))) {
      if (sbEq2s.has(cn)) {
        return [true, posM, posV, nzV, fixV];
      } else {
        return st;
      }
    } else {
      const gv = (gt0M.get(cn) ?? null);
      const gp = ((gv === null) ? null : (vbM.get(gv) ?? null));
      const pos1 = ((gv === null) ? posM : mapPut(posM, gv, true));
      const pv1 = ((gp === null) ? posV : mapPut(posV, gp, true));
      const nz1 = ((gp === null) ? nzV : mapPut(nzV, gp, true));
      const fp = (fixM.get(cn) ?? null);
      const fx1 = ((fp === null) ? fixV : mapPut(fixV, fp, true));
      return [sb, pos1, pv1, nz1, fx1];
    }
  }
}

/** Meets all `switch` outgoing arms targeting `dst-b` (with their edge argument lists) into `acc`, returning `(cons acc hit-p)`. */
export function xaAirOptLSbposMeetSwEdges(sargs: unknown, st: unknown, blkidx: unknown, dstB: unknown, bparams: unknown, acc: unknown, hitP: unknown): unknown {
  if ((sargs === null)) {
    return cons(acc, hitP);
  } else {
    const a = head(sargs);
    const tag = xaAirVOpTag(a);
    const bref = (al_eq(tag, sym("blk-ref")) ? a : (al_eq(tag, sym("sw-arm")) ? xaAirVOpArg2(a) : null));
    if (((!(bref === null)) &&
      al_eq(xaAirVOpTag(bref), sym("blk-ref")) &&
      al_equal((blkidx.get(xaAirVOpArg1(bref)) ?? null), dstB))) {
      return xaAirOptLSbposMeetSwEdges(tail(sargs), st, blkidx, dstB, bparams, xaAirOptLSbposMeet(acc, xaAirOptLSbposWithEdgeParams(st, bparams, xaAirVOpArg2(bref))), true);
    } else {
      return xaAirOptLSbposMeetSwEdges(tail(sargs), st, blkidx, dstB, bparams, acc, hitP);
    }
  }
}

/**
 * Meets every outgoing CFG edge from one predecessor `term` targeting `dst-b`, refining branch guards before
 * binding `bparams` from each edge's argument list (handling multi-edge `br`/`switch` joins soundly).
 */
export function xaAirOptLSbposMeetPredEdges(outPair: unknown, term: unknown, blkidx: unknown, info: unknown, dstB: unknown, bparams: unknown, acc: unknown): unknown {
  const st = head(outPair);
  const top = ((term === null) ? "" : al_str(xaAirTermOp(term)));
  const targs = ((term === null) ? null : xaAirTermArgs(term));
  if ((al_equal(top, "jump") &&
    pairp(targs) &&
    al_eq(xaAirVOpTag(head(targs)), sym("blk-ref")) &&
    al_equal((blkidx.get(xaAirVOpArg1(head(targs))) ?? null), dstB))) {
    return xaAirOptLSbposMeet(acc, xaAirOptLSbposWithEdgeParams(st, bparams, xaAirVOpArg2(head(targs))));
  } else if ((al_equal(top, "br") && pairp(targs) && pairp(tail(targs)) && pairp(tail(tail(targs))))) {
    const cOp = nth(0n, targs);
    const btOp = nth(1n, targs);
    const bfOp = nth(2n, targs);
    const bt = (al_eq(xaAirVOpTag(btOp), sym("blk-ref")) ? (blkidx.get(xaAirVOpArg1(btOp)) ?? null) : null);
    const bf = (al_eq(xaAirVOpTag(bfOp), sym("blk-ref")) ? (blkidx.get(xaAirVOpArg1(bfOp)) ?? null) : null);
    const hitT = al_equal(bt, dstB);
    const hitF = al_equal(bf, dstB);
    const acc1 = (
      al_truthy(hitT)
        ? xaAirOptLSbposMeet(acc, xaAirOptLSbposWithEdgeParams(xaAirOptLSbposBrArmState(outPair, cOp, true, bt, bf, info), bparams, xaAirVOpArg2(btOp)))
        : acc
    );
    const acc2 = (
      al_truthy(hitF)
        ? xaAirOptLSbposMeet(acc1, xaAirOptLSbposWithEdgeParams(xaAirOptLSbposBrArmState(outPair, cOp, null, bt, bf, info), bparams, xaAirVOpArg2(bfOp)))
        : acc1
    );
    if ((al_truthy(hitT) || al_truthy(hitF))) {
      return acc2;
    } else {
      return xaAirOptLSbposMeet(acc, xaAirOptLSbposClearEdgeParams(st, bparams));
    }
  } else if ((al_equal(top, "switch") && pairp(targs))) {
    const r = xaAirOptLSbposMeetSwEdges(tail(targs), st, blkidx, dstB, bparams, acc, null);
    if (al_truthy(tail(r))) {
      return head(r);
    } else {
      return xaAirOptLSbposMeet(acc, xaAirOptLSbposClearEdgeParams(st, bparams));
    }
  } else {
    return xaAirOptLSbposMeet(acc, xaAirOptLSbposClearEdgeParams(st, bparams));
  }
}

/** Meets incoming edge states from predecessor list `ps` into accumulator `acc` (`'top` until a visited pred is seen). */
export function xaAirOptLSbposMeetPreds(ps: unknown, dstB: unknown, bparams: unknown, blocks: unknown, outM: unknown, blkidx: unknown, info: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else {
    const p = head(ps);
    const op = (outM.get(p) ?? null);
    if ((op === null)) {
      return xaAirOptLSbposMeetPreds(tail(ps), dstB, bparams, blocks, outM, blkidx, info, acc);
    } else {
      return xaAirOptLSbposMeetPreds(tail(ps), dstB, bparams, blocks, outM, blkidx, info, xaAirOptLSbposMeetPredEdges(op, xaAirBlkTerm(al_vec_ref(blocks, p)), blkidx, info, dstB, bparams, acc));
    }
  }
}

/**
 * Entry/handler/unreachable fallback: carries the per-fn `init-fix-v` seeded from (facts fix) params so
 * immutable parameter facts hold on every reachable block including handlers.
 */
export function xaAirOptLSbposBotInit(initFixV: unknown): unknown {
  return [null, new Map(), new Map(), new Map(), initFixV];
}

/** Fast transfer over one block when `has-sb == nil` and `gt0-m` is empty: only tracks `fix-v` additions (zero map allocs). */
// local
function xaAirOptLSbposXferFixOnly(insts: unknown, i: bigint, n: bigint, fixV: unknown): unknown {
  if ((i >= n)) {
    return fixV;
  } else {
    const ins = al_vec_ref(insts, i);
    const dsts = xaAirInstDsts(ins);
    const d0 = ((pairp(dsts) && (tail(dsts) === null)) ? xaAirVDstName(head(dsts)) : null);
    if ((d0 === null)) {
      return xaAirOptLSbposXferFixOnly(insts, al_wrap((i + 1n)), n, fixV);
    } else {
      const op0 = xaAirInstOp(ins);
      const op = (stringp(op0) ? op0 : al_str(op0));
      return xaAirOptLSbposXferFixOnly(insts, al_wrap((i + 1n)), n, (al_truthy(xaAirOptLSbposDefAddsFixP(op, ins, fixV)) ? mapPut(fixV, d0, true) : fixV));
    }
  }
}

/** Fused `!map` (`in-m`) bounded optimistic fixpoint solver (up to `max-iter` RPO sweeps). */
// local
/** @unique inM: !map */
function xaAirOptLSbposFixU(iter: unknown, maxIter: unknown, fullRpo: unknown, rpo: unknown, blocks: unknown, preds: unknown, blkidx: unknown, info: unknown, initBot: unknown, inM: ReadonlyMap<unknown, unknown>, outM: unknown, chg: unknown): unknown {
  if ((rpo === null)) {
    if ((!al_truthy(chg))) {
      return cons(inM, outM);
    } else if ((al_wrap((iter + 1n)) >= maxIter)) {
      return null;
    } else {
      return xaAirOptLSbposFixU(al_wrap((iter + 1n)), maxIter, fullRpo, fullRpo, blocks, preds, blkidx, info, initBot, inM, outM, null);
    }
  } else {
    const b = head(rpo);
    const ps = (preds.get(b) ?? null);
    const bparams = ((b === 0n) ? null : xaAirBlkParams(al_vec_ref(blocks, b)));
    const stIn0 = (((b === 0n) || al_eq(ps, sym("handler")) || (ps === null)) ? initBot : (() => {
      const m = xaAirOptLSbposMeetPreds(ps, b, bparams, blocks, outM, blkidx, info, sym("top"));
      if (al_eq(m, sym("top"))) {
        return initBot;
      } else {
        return m;
      }
    })());
    const stIn = (
      (bparams === null)
        ? stIn0
        : [
          nth(0n, stIn0),
          nth(1n, stIn0),
          nth(2n, stIn0),
          nth(3n, stIn0),
          xaAirOptLSbposInitFixVParams(bparams, nth(4n, stIn0))
        ]
    );
    const prevIn = (inM.get(b) ?? null);
    const bchg = (al_bool((prevIn === null)) || al_bool((!(al_truthy(xaAirOptLSbposStateEqP(prevIn, stIn))))));
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    const fixOnly = (al_bool((!(al_truthy(nth(6n, info))))) && al_bool((al_len(nth(5n, info)) === 0n)));
    const outPair = (
      (al_truthy(bchg) || ((outM.get(b) ?? null) === null))
        ? (
          al_truthy(fixOnly)
            ? (() => {
              const fx1 = xaAirOptLSbposXferFixOnly(insts, 0n, al_len(insts), nth(4n, stIn));
              return cons(
                (al_eq(fx1, nth(4n, stIn)) ? stIn : [null, nth(1n, stIn), nth(2n, stIn), nth(3n, stIn), fx1]),
                new Map()
              );
            })()
            : xaAirOptLSbposXferInsts(insts, 0n, al_len(insts), nth(0n, stIn), nth(1n, stIn), nth(2n, stIn), nth(3n, stIn), nth(4n, stIn), new Map(), new Map(), nth(1n, info))
        )
        : (outM.get(b) ?? null)
    );
    return xaAirOptLSbposFixU(iter, maxIter, fullRpo, tail(rpo), blocks, preds, blkidx, info, initBot, (al_truthy(bchg) ? mapPut(inM, b, stIn) : inM), (al_truthy(bchg) ? mapPut(outM, b, outPair) : outM), (al_truthy(chg) ? chg : bchg));
  }
}

/** Bounded optimistic fixpoint solver (up to `max-iter` RPO sweeps); returns `(cons in-m out-m)` or nil. */
export function xaAirOptLSbposFixpoint(iter: unknown, maxIter: unknown, rpo: unknown, blocks: unknown, preds: unknown, blkidx: unknown, info: unknown, initBot: unknown, inM: unknown, outM: unknown): unknown {
  if ((iter >= maxIter)) {
    return null;
  } else {
    return xaAirOptLSbposFixU(iter, maxIter, rpo, rpo, blocks, preds, blkidx, info, initBot, ((al_len(inM) === 0n) ? new Map() : xaAirCopyToUmap(mapKeys(inM), inM, new Map())), outM, null);
  }
}

/** True when `(signed-i64 v) > 0` is guaranteed by `pos-m`, `pos-v`, or `nz-v` + `fix-v`. */
export function xaAirOptLSbposPosProvenP(v: unknown, posM: unknown, posV: unknown, nzV: unknown, fixV: unknown, vbM: unknown): unknown {
  if (posM.has(v)) {
    return true;
  } else {
    const p = (vbM.get(v) ?? null);
    if ((p === null)) {
      return null;
    } else {
      return (al_bool(posV.has(p)) || (al_bool(nzV.has(p)) && al_bool(fixV.has(p))));
    }
  }
}

/** Rewrites one block's instructions using the converged entry state, folding proven `sandbox == 2` and `v > 0` tests. */
export function xaAirOptLSbposRwInsts(insts: unknown, i: unknown, n: unknown, sb: unknown, posM: unknown, posV: unknown, nzV: unknown, fixV: unknown, sbLoads: unknown, info: unknown, foldedB1: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [(al_truthy(chg) ? xaAirListToVec(reverse(acc)) : insts), foldedB1, chg];
  } else {
    const ins = al_vec_ref(insts, i);
    const op0 = xaAirInstOp(ins);
    const op = (stringp(op0) ? op0 : al_str(op0));
    const dsts = xaAirInstDsts(ins);
    const d0 = ((pairp(dsts) && (tail(dsts) === null)) ? xaAirVDstName(head(dsts)) : null);
    const args = xaAirInstArgs(ins);
    const attrs = xaAirInstAttrs(ins);
    const zeroM = nth(1n, info);
    const vbM = nth(2n, info);
    const fixV_2 = (
      ((!(d0 === null)) && al_truthy(xaAirOptLSbposDefAddsFixP(op, ins, fixV)))
        ? mapPut(fixV, d0, true)
        : fixV
    );
    if (((!(d0 === null)) &&
      al_truthy(sb) &&
      al_equal(op, "l.eq") &&
      al_truthy((() => {
        const sbm = xaAirOptLSbposVarImm(args, 2n);
        return (al_bool((!(sbm === null))) && al_bool(sbLoads.has(sbm)));
      })()))) {
      const acc0 = (al_truthy(chg) ? acc : xaAirOptGvnPrefix(insts, 0n, i, null));
      const nins = xaAirOptLB1FoldInst(dsts, xaAirInstSrc(ins), attrs, null);
      return xaAirOptLSbposRwInsts(insts, al_wrap((i + 1n)), n, sb, posM, posV, nzV, fixV_2, sbLoads, info, mapPut(foldedB1, d0, sym("false")), cons(nins, acc0), true);
    } else if (((!(d0 === null)) &&
      al_truthy((() => {
        const gv = xaAirOptLSbposGt0Var(op, args);
        return ((!(gv === null)) ? xaAirOptLSbposPosProvenP(gv, posM, posV, nzV, fixV_2, vbM) : null);
      })()))) {
      const acc0 = (al_truthy(chg) ? acc : xaAirOptGvnPrefix(insts, 0n, i, null));
      const nins = xaAirOptLB1FoldInst(dsts, xaAirInstSrc(ins), attrs, true);
      return xaAirOptLSbposRwInsts(insts, al_wrap((i + 1n)), n, sb, posM, posV, nzV, fixV_2, sbLoads, info, mapPut(foldedB1, d0, sym("true")), cons(nins, acc0), true);
    } else if (((!(d0 === null)) &&
      al_truthy((() => {
        const fixM = nth(3n, info);
        const fv = (fixM.get(d0) ?? null);
        return (al_bool((!(fv === null))) && al_bool(fixV_2.has(fv)));
      })()))) {
      const acc0 = (al_truthy(chg) ? acc : xaAirOptGvnPrefix(insts, 0n, i, null));
      const nins = xaAirOptLB1FoldInst(dsts, xaAirInstSrc(ins), attrs, true);
      return xaAirOptLSbposRwInsts(insts, al_wrap((i + 1n)), n, sb, posM, posV, nzV, fixV_2, sbLoads, info, mapPut(foldedB1, d0, sym("true")), cons(nins, acc0), true);
    } else if (((!(d0 === null)) &&
      al_truthy((() => {
        const nfixM = nth(4n, info);
        const nfv = (nfixM.get(d0) ?? null);
        return (al_bool((!(nfv === null))) && al_bool(fixV_2.has(nfv)));
      })()))) {
      const acc0 = (al_truthy(chg) ? acc : xaAirOptGvnPrefix(insts, 0n, i, null));
      const nins = xaAirOptLB1FoldInst(dsts, xaAirInstSrc(ins), attrs, null);
      return xaAirOptLSbposRwInsts(insts, al_wrap((i + 1n)), n, sb, posM, posV, nzV, fixV_2, sbLoads, info, mapPut(foldedB1, d0, sym("false")), cons(nins, acc0), true);
    } else if (((!(d0 === null)) &&
      al_equal(op, "call.rt") &&
      pairp(args) &&
      al_eq(xaAirVOpTag(head(args)), sym("imm-sym")))) {
      const rtn = al_str(xaAirVOpArg1(head(args)));
      const nz1 = xaAirOptLSbposRtNzArgs(rtn, args, zeroM, nzV);
      const sb1 = (al_truthy(xaAirOptLSbposRtGatedP(rtn)) ? true : (al_truthy(xaAirOptLSbposRtPureP(rtn)) ? sb : null));
      const sl1 = (al_truthy(xaAirOptLSbposRtPureP(rtn)) ? sbLoads : new Map());
      return xaAirOptLSbposRwInsts(insts, al_wrap((i + 1n)), n, sb1, posM, posV, nz1, fixV_2, sl1, info, foldedB1, (al_truthy(chg) ? cons(ins, acc) : acc), chg);
    } else if (((!(d0 === null)) && al_truthy(xaAirOptLSbposTcSbP(op, args, attrs)))) {
      return xaAirOptLSbposRwInsts(insts, al_wrap((i + 1n)), n, sb, posM, posV, nzV, fixV_2, mapPut(sbLoads, d0, true), info, foldedB1, (al_truthy(chg) ? cons(ins, acc) : acc), chg);
    } else if (al_truthy(xaAirOptLSbposSafeOpP(op))) {
      return xaAirOptLSbposRwInsts(insts, al_wrap((i + 1n)), n, sb, posM, posV, nzV, fixV_2, sbLoads, info, foldedB1, (al_truthy(chg) ? cons(ins, acc) : acc), chg);
    } else {
      return xaAirOptLSbposRwInsts(insts, al_wrap((i + 1n)), n, null, posM, posV, nzV, fixV_2, new Map(), info, foldedB1, (al_truthy(chg) ? cons(ins, acc) : acc), chg);
    }
  }
}

/** Rewrites all reachable blocks in RPO order using the converged dataflow states and folds `br` on folded b1s. */
export function xaAirOptLSbposRwRpo(rpo: unknown, blocks: unknown, inM: unknown, info: unknown, foldedB1: unknown, blksM: unknown): unknown {
  if ((rpo === null)) {
    return blksM;
  } else {
    const b = head(rpo);
    const blk = al_vec_ref(blocks, b);
    const st = (inM.get(b) ?? null);
    const insts = xaAirBlkInsts(blk);
    const rr = xaAirOptLSbposRwInsts(insts, 0n, al_len(insts), nth(0n, st), nth(1n, st), nth(2n, st), nth(3n, st), nth(4n, st), new Map(), info, foldedB1, null, null);
    const ninsts = nth(0n, rr);
    const fb1 = nth(1n, rr);
    const ichg = nth(2n, rr);
    const term = xaAirBlkTerm(blk);
    const nterm = ((al_len(fb1) === 0n) ? term : xaAirOptCfoldTerm(term, fb1));
    const tchg = al_bool((!(al_eq(nterm, term))));
    const bm1 = (
      (al_truthy(ichg) || al_truthy(tchg))
        ? mapPut(blksM, b, xaAirMkBlk(
          xaAirBlkId(blk),
          xaAirBlkName(blk),
          xaAirBlkParams(blk),
          ninsts,
          nterm,
          xaAirBlkAttrs(blk)
        ))
        : blksM
    );
    return xaAirOptLSbposRwRpo(tail(rpo), blocks, inM, info, fb1, bm1);
  }
}

/** Copies `blocks[0..nb)` into a list with `extra` appended. */
export function xaAirOptLAppendBlks(blocks: unknown, i: unknown, nb: unknown, extra: unknown, acc: unknown): unknown {
  if ((i >= nb)) {
    return xaAirListToVec(xaAppendFast(reverse(acc), extra));
  } else {
    return xaAirOptLAppendBlks(blocks, al_wrap((i + 1n)), nb, extra, cons(al_vec_ref(blocks, i), acc));
  }
}

/** True when operand list `ops` references SSA name `v1` or `v2` (strictly tail-recursive worklist). */
export function xaAirOptLSbposOpsUse2P(ops: unknown, v1: unknown, v2: unknown): unknown {
  if ((ops === null)) {
    return null;
  } else {
    const o = head(ops);
    const tg = xaAirVOpTag(o);
    if ((al_eq(tg, sym("var")) &&
      al_truthy((() => {
        const nm = xaAirVOpArg1(o);
        return (al_equal(nm, v1) || al_equal(nm, v2));
      })()))) {
      return true;
    } else if (al_eq(tg, sym("blk-ref"))) {
      return xaAirOptLSbposOpsUse2P(xaAppendFast(xaAirVOpArg2(o), tail(ops)), v1, v2);
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirOptLSbposOpsUse2P(cons(xaAirVOpArg2(o), tail(ops)), v1, v2);
    } else {
      return xaAirOptLSbposOpsUse2P(tail(ops), v1, v2);
    }
  }
}

/** True when any instruction in `insts[i..n)` references SSA name `v1` or `v2`. */
// local
function xaAirOptLSbposInstsUse2P(insts: unknown, i: unknown, n: unknown, v1: unknown, v2: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_truthy(xaAirOptLSbposOpsUse2P(xaAirInstArgs(al_vec_ref(insts, i)), v1, v2))) {
    return true;
  } else {
    return xaAirOptLSbposInstsUse2P(insts, al_wrap((i + 1n)), n, v1, v2);
  }
}

/**
 * True when any name in `(name ...)` entry list `es` starts with `pfx` or equals `v1` or `v2` (allocation-free prefix
 * test: this scan runs over every SSA definition once per sandbox-peeling candidate header).
 */
// local
function xaAirOptLSbposEntriesHitP(es: unknown, pfx: unknown, pn: unknown, v1: unknown, v2: unknown): unknown {
  if ((es === null)) {
    return null;
  } else {
    const nm = head(head(es));
    if ((al_equal(nm, v1) ||
      al_equal(nm, v2) ||
      (stringp(nm) && (al_len(nm) >= pn) && al_truthy(stringEqAt(nm, 0n, pfx))))) {
      return true;
    } else {
      return xaAirOptLSbposEntriesHitP(tail(es), pfx, pn, v1, v2);
    }
  }
}

/** True when any instruction in `insts[i..n)` defines a name hitting `pfx`/`v1`/`v2`. */
// local
function xaAirOptLSbposInstsDefHitP(insts: unknown, i: unknown, n: unknown, pfx: unknown, pn: unknown, v1: unknown, v2: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_truthy(xaAirOptLSbposEntriesHitP(xaAirInstDsts(al_vec_ref(insts, i)), pfx, pn, v1, v2))) {
    return true;
  } else {
    return xaAirOptLSbposInstsDefHitP(insts, al_wrap((i + 1n)), n, pfx, pn, v1, v2);
  }
}

/** True when any block in `blocks[i..nb)` defines an SSA param/dst colliding with `pfx`/`v1`/`v2`. */
export function xaAirOptLSbposSsaClashP(blocks: unknown, i: unknown, nb: unknown, pfx: unknown, pn: unknown, v1: unknown, v2: unknown): unknown {
  if ((i >= nb)) {
    return null;
  } else {
    const blk = al_vec_ref(blocks, i);
    const insts = xaAirBlkInsts(blk);
    if ((al_truthy(xaAirOptLSbposEntriesHitP(xaAirBlkParams(blk), pfx, pn, v1, v2)) ||
      al_truthy(xaAirOptLSbposInstsDefHitP(insts, 0n, al_len(insts), pfx, pn, v1, v2)))) {
      return true;
    } else {
      return xaAirOptLSbposSsaClashP(blocks, al_wrap((i + 1n)), nb, pfx, pn, v1, v2);
    }
  }
}

/** True when any block other than `skip-b` references `v1` or `v2`. */
export function xaAirOptLSbposUsedOtherP(blocks: unknown, i: unknown, nb: unknown, skipB: unknown, v1: unknown, v2: unknown): unknown {
  if ((i >= nb)) {
    return null;
  } else if ((i === skipB)) {
    return xaAirOptLSbposUsedOtherP(blocks, al_wrap((i + 1n)), nb, skipB, v1, v2);
  } else {
    const blk = al_vec_ref(blocks, i);
    const insts = xaAirBlkInsts(blk);
    const term = xaAirBlkTerm(blk);
    if ((al_truthy(xaAirOptLSbposInstsUse2P(insts, 0n, al_len(insts), v1, v2)) ||
      ((!(term === null)) && al_truthy(xaAirOptLSbposOpsUse2P(xaAirTermArgs(term), v1, v2))))) {
      return true;
    } else {
      return xaAirOptLSbposUsedOtherP(blocks, al_wrap((i + 1n)), nb, skipB, v1, v2);
    }
  }
}

/** Scans `insts[i..n)` skipping pure ops (`xa-air-opt-l-sbpos-safe-op-p`) for a leading sandbox-gated `call.rt`. */
// local
function xaAirOptLSbposLeadGatedCallP(insts: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    if (((al_equal(op, "call.rt") || al_equal(op, "tailcall.rt")) &&
      pairp(args) &&
      al_eq(xaAirVOpTag(head(args)), sym("imm-sym")))) {
      return xaAirOptLSbposRtGatedP(al_str(xaAirVOpArg1(head(args))));
    } else if (al_truthy(xaAirOptLSbposSafeOpP(op))) {
      return xaAirOptLSbposLeadGatedCallP(insts, al_wrap((i + 1n)), n);
    } else {
      return null;
    }
  }
}

/** True when block `lt-idx` unconditionally raises a Tier-1 sandbox capability trap when `sandbox == 2`. */
export function xaAirOptLSbposIsSbtrapBlkP(blocks: unknown, ltIdx: unknown): unknown {
  if ((ltIdx === null)) {
    return null;
  } else {
    const blk = al_vec_ref(blocks, ltIdx);
    const insts = xaAirBlkInsts(blk);
    const n = al_len(insts);
    const term = xaAirBlkTerm(blk);
    if (((n === 0n) &&
      (!(term === null)) &&
      al_equal(al_str(xaAirTermOp(term)), "trap") &&
      pairp(xaAirTermArgs(term)) &&
      al_eq(xaAirVOpTag(head(xaAirTermArgs(term))), sym("imm-sym")) &&
      al_equal(al_str(xaAirVOpArg1(head(xaAirTermArgs(term)))), "cap"))) {
      return true;
    } else if ((n >= 1n)) {
      return xaAirOptLSbposLeadGatedCallP(insts, 0n, n);
    } else {
      return null;
    }
  }
}

/**
 * Inspects all incoming edges from `ps` into `dst-b`: returns `(cons has-t has-nil)` if every edge is `jump`/`br`
 * with computed exit state, else `nil`.
 */
export function xaAirOptLSbposPredSbMix(ps: unknown, dstB: unknown, blocks: unknown, outM: unknown, blkidx: unknown, info: unknown, hasT: unknown, hasNil: unknown): unknown {
  if ((ps === null)) {
    if ((al_truthy(hasT) && al_truthy(hasNil))) {
      return cons(hasT, hasNil);
    } else {
      return null;
    }
  } else {
    const p = head(ps);
    const op = (outM.get(p) ?? null);
    const term = xaAirBlkTerm(al_vec_ref(blocks, p));
    const top = ((term === null) ? "" : al_str(xaAirTermOp(term)));
    const targs = ((term === null) ? null : xaAirTermArgs(term));
    if ((op === null)) {
      return null;
    } else if ((al_equal(top, "jump") &&
      pairp(targs) &&
      al_eq(xaAirVOpTag(head(targs)), sym("blk-ref")) &&
      al_equal((blkidx.get(xaAirVOpArg1(head(targs))) ?? null), dstB))) {
      const sb = nth(0n, head(op));
      return xaAirOptLSbposPredSbMix(tail(ps), dstB, blocks, outM, blkidx, info, (al_truthy(hasT) ? hasT : sb), (al_truthy(hasNil) ? hasNil : al_bool((!al_truthy(sb)))));
    } else if ((al_equal(top, "br") && pairp(targs) && pairp(tail(targs)) && pairp(tail(tail(targs))))) {
      const cOp = nth(0n, targs);
      const bt = (
        al_eq(xaAirVOpTag(nth(1n, targs)), sym("blk-ref"))
          ? (blkidx.get(xaAirVOpArg1(nth(1n, targs))) ?? null)
          : null
      );
      const bf = (
        al_eq(xaAirVOpTag(nth(2n, targs)), sym("blk-ref"))
          ? (blkidx.get(xaAirVOpArg1(nth(2n, targs))) ?? null)
          : null
      );
      const ht = al_equal(bt, dstB);
      const hf = al_equal(bf, dstB);
      const sbt = (al_truthy(ht) ? nth(0n, xaAirOptLSbposBrArmState(op, cOp, true, bt, bf, info)) : null);
      const sbf = (al_truthy(hf) ? nth(0n, xaAirOptLSbposBrArmState(op, cOp, null, bt, bf, info)) : null);
      if ((!(al_truthy(ht) || al_truthy(hf)))) {
        return null;
      } else {
        return xaAirOptLSbposPredSbMix(tail(ps), dstB, blocks, outM, blkidx, info, (
          al_truthy(hasT)
            ? hasT
            : al_or((al_truthy(ht) ? sbt : null), () => (al_truthy(hf) ? sbf : null))
        ), (
          al_truthy(hasNil)
            ? hasNil
            : al_or(
              (al_truthy(ht) ? al_bool((!al_truthy(sbt))) : null),
              () => (al_truthy(hf) ? al_bool((!al_truthy(sbf))) : null)
            )
        ));
      }
    } else {
      return null;
    }
  }
}

/** Builds fresh pre-check block params and forwarding var args mirroring `bparams`. */
export function xaAirOptLSbposMkPreParams(bparams: unknown, pfx: unknown, k: unknown, pacc: unknown, aacc: unknown): unknown {
  if ((bparams === null)) {
    return cons(reverse(pacc), reverse(aacc));
  } else {
    const p = head(bparams);
    const qnm = (pfx + al_str(k));
    const pt = xaAirVParamType(p);
    const pf = xaAirVParamFacts(p);
    const qp = ((pf === null) ? [qnm, pt] : [qnm, pt, pf]);
    return xaAirOptLSbposMkPreParams(tail(bparams), pfx, al_wrap((k + 1n)), cons(qp, pacc), cons([sym("var"), qnm], aacc));
  }
}

/** Redirects `sb == nil` edges targeting `dst-b` inside predecessor `p` to `pre-name`. */
export function xaAirOptLSbposRedirPreds(ps: unknown, dstB: unknown, preName: unknown, blocks: unknown, outM: unknown, blkidx: unknown, info: unknown, blksM: unknown): unknown {
  if ((ps === null)) {
    return blksM;
  } else {
    const p = head(ps);
    const blk = (() => {
      const m = (blksM.get(p) ?? null);
      if ((m === null)) {
        return al_vec_ref(blocks, p);
      } else {
        return m;
      }
    })();
    const op = (outM.get(p) ?? null);
    const term = xaAirBlkTerm(blk);
    const top = al_str(xaAirTermOp(term));
    const targs = xaAirTermArgs(term);
    const nterm = (al_equal(top, "jump") ? (
      (al_truthy(nth(0n, head(op))) ||
        (!(pairp(targs) &&
          al_eq(xaAirVOpTag(head(targs)), sym("blk-ref")) &&
          al_equal((blkidx.get(xaAirVOpArg1(head(targs))) ?? null), dstB))))
        ? term
        : xaAirMkTerm(
          "jump",
          [[sym("blk-ref"), preName, xaAirVOpArg2(head(targs))]],
          xaAirTermSrc(term),
          xaAirTermAttrs(term)
        )
    ) : (al_equal(top, "br") ? (() => {
      const cOp = nth(0n, targs);
      const btOp = nth(1n, targs);
      const bfOp = nth(2n, targs);
      const bt = (blkidx.get(xaAirVOpArg1(btOp)) ?? null);
      const bf = (blkidx.get(xaAirVOpArg1(bfOp)) ?? null);
      const rt = (
        al_equal(bt, dstB) &&
        al_bool((!(al_truthy(nth(0n, xaAirOptLSbposBrArmState(op, cOp, true, bt, bf, info))))))
      );
      const rf = (
        al_equal(bf, dstB) &&
        al_bool((!(al_truthy(nth(0n, xaAirOptLSbposBrArmState(op, cOp, null, bt, bf, info))))))
      );
      if ((al_truthy(rt) || al_truthy(rf))) {
        return xaAirMkTerm(
          "br",
          [
            cOp,
            (al_truthy(rt) ? [sym("blk-ref"), preName, xaAirVOpArg2(btOp)] : btOp),
            (al_truthy(rf) ? [sym("blk-ref"), preName, xaAirVOpArg2(bfOp)] : bfOp)
          ],
          xaAirTermSrc(term),
          xaAirTermAttrs(term)
        );
      } else {
        return term;
      }
    })() : term));
    return xaAirOptLSbposRedirPreds(tail(ps), dstB, preName, blocks, outM, blkidx, info, (
      al_eq(nterm, term)
        ? blksM
        : mapPut(blksM, p, xaAirMkBlk(
          xaAirBlkId(blk),
          xaAirBlkName(blk),
          xaAirBlkParams(blk),
          xaAirBlkInsts(blk),
          nterm,
          xaAirBlkAttrs(blk)
        ))
    ));
  }
}

/**
 * Finds the first loop-header sandbox-check block with mixed `sb == nil` (entry) and `sb == t` (back-edge)
 * predecessors and peels a pre-check block on entry edges so back-edges skip `tc.load sandbox` (W12C).
 */
// local
function xaAirOptLSbposTrySplitLoop(rpo: unknown, blocks: unknown, preds: unknown, inM: unknown, outM: unknown, blkidx: unknown, info: unknown, nb: unknown): unknown {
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
      return xaAirOptLSbposTrySplitLoop(tail(rpo), blocks, preds, inM, outM, blkidx, info, nb);
    } else {
      const blk = al_vec_ref(blocks, b);
      const bn = xaAirBlkName(blk);
      const insts = xaAirBlkInsts(blk);
      const term = xaAirBlkTerm(blk);
      const preName = ("__sbpre_" + al_str(nb));
      const trpName = ("__sbtrp_" + al_str(nb));
      const ppfx = ("__sbp_" + al_str(nb) + "_");
      const vSb2 = ("__sbv_" + al_str(nb));
      const vEq2 = ("__sbe_" + al_str(nb));
      if (((!(al_len(insts) === 2n)) ||
        (term === null) ||
        (!(al_equal(al_str(xaAirTermOp(term)), "br"))) ||
        blkidx.has(preName) ||
        blkidx.has(trpName))) {
        return xaAirOptLSbposTrySplitLoop(tail(rpo), blocks, preds, inM, outM, blkidx, info, nb);
      } else {
        const i0 = al_vec_ref(insts, 0n);
        const i1 = al_vec_ref(insts, 1n);
        const d0s = xaAirInstDsts(i0);
        const d1s = xaAirInstDsts(i1);
        const vsb = ((pairp(d0s) && (tail(d0s) === null)) ? xaAirVDstName(head(d0s)) : null);
        const veq = ((pairp(d1s) && (tail(d1s) === null)) ? xaAirVDstName(head(d1s)) : null);
        const targs = xaAirTermArgs(term);
        const cOp = nth(0n, targs);
        const btOp = nth(1n, targs);
        const bfOp = nth(2n, targs);
        if (((!(vsb === null)) &&
          (!(veq === null)) &&
          al_truthy(xaAirOptLSbposTcSbP(al_str(xaAirInstOp(i0)), xaAirInstArgs(i0), xaAirInstAttrs(i0))) &&
          al_equal(al_str(xaAirInstOp(i1)), "l.eq") &&
          al_equal(xaAirOptLSbposVarImm(xaAirInstArgs(i1), 2n), vsb) &&
          al_eq(xaAirVOpTag(cOp), sym("var")) &&
          al_equal(xaAirVOpArg1(cOp), veq) &&
          al_eq(xaAirVOpTag(btOp), sym("blk-ref")) &&
          al_eq(xaAirVOpTag(bfOp), sym("blk-ref")) &&
          (!(al_equal(xaAirVOpArg1(btOp), bn))) &&
          (!(al_equal(xaAirVOpArg1(bfOp), bn))) &&
          (!(al_equal(xaAirVOpArg1(btOp), xaAirVOpArg1(bfOp)))) &&
          al_truthy(xaAirOptLSbposIsSbtrapBlkP(blocks, (blkidx.get(xaAirVOpArg1(btOp)) ?? null))) &&
          (!(al_truthy(xaAirOptLSbposOpsUse2P(xaAirVOpArg2(btOp), vsb, veq)))) &&
          (!(al_truthy(xaAirOptLSbposOpsUse2P(xaAirVOpArg2(bfOp), vsb, veq)))) &&
          (!(al_truthy(xaAirOptLSbposUsedOtherP(blocks, 0n, nb, b, vsb, veq)))) &&
          (!(xaAirOptLSbposPredSbMix(ps, b, blocks, outM, blkidx, info, null, null) === null)) &&
          (!(al_truthy(xaAirOptLSbposSsaClashP(blocks, 0n, nb, ppfx, al_len(ppfx), vSb2, vEq2)))))) {
          const pp = xaAirOptLSbposMkPreParams(xaAirBlkParams(blk), ppfx, 0n, null, null);
          const pi0 = xaAirMkInst(
            [[vSb2, "i64"]],
            "l.tc.load",
            [[sym("imm-type"), "i64"], [sym("imm-sym"), "sandbox"]],
            null,
            null,
            null
          );
          const pi1 = xaAirMkInst([[vEq2, "b1"]], "l.eq", [[sym("var"), vSb2], [sym("imm-i"), 2n]], null, null, null);
          const pterm = xaAirMkTerm(
            "br",
            [[sym("var"), vEq2], [sym("blk-ref"), trpName, null], [sym("blk-ref"), bn, tail(pp)]],
            null,
            null
          );
          const bPre = xaAirMkBlk(nb, preName, head(pp), xaAirListToVec([pi0, pi1]), pterm, null);
          const bTrp = xaAirMkBlk(
            al_wrap((nb + 1n)),
            trpName,
            null,
            xaAirListToVec(null),
            xaAirMkTerm("trap", [[sym("imm-sym"), "cap"]], null, null),
            ["cold"]
          );
          const bNew = xaAirMkBlk(
            xaAirBlkId(blk),
            bn,
            xaAirBlkParams(blk),
            xaAirListToVec(null),
            xaAirMkTerm("jump", [bfOp], xaAirTermSrc(term), xaAirTermAttrs(term)),
            xaAirBlkAttrs(blk)
          );
          const bm0 = xaAirOptLSbposRedirPreds(ps, b, preName, blocks, outM, blkidx, info, mapPut(new Map(), b, bNew));
          const merged = xaAirOptHMergeBlks(blocks, 0n, nb, bm0, null);
          return xaAirOptLAppendBlks(merged, 0n, nb, [bPre, bTrp], null);
        } else {
          return xaAirOptLSbposTrySplitLoop(tail(rpo), blocks, preds, inM, outM, blkidx, info, nb);
        }
      }
    }
  }
}

/**
 * Forward dataflow pass folding dominated `sandbox == 2` and `wp > 0` guards to compile-time b1 constants,
 * plus W12C loop-header sandbox pre-check peeling when entry has `sb=nil` and back-edges prove `sb=t`.
 */
export function xaAirOptLSbPosCore(blocks: unknown, blkidx: unknown, rrOpt: unknown, hasHnd: unknown, hasHcase: unknown): unknown {
  const nb = al_len(blocks);
  if (((nb <= 1n) || al_truthy(hasHcase))) {
    return cons(blocks, null);
  } else {
    const rr = ((rrOpt === null) ? xaAirOptBlksRpoOpt(blocks, blkidx, hasHnd) : rrOpt);
    const rpo = head(rr);
    const info = xaAirOptLSbposPrescanRpo(rpo, blocks, null, new Map(), new Map(), new Map(), new Map(), new Map(), new Map());
    if ((!(al_truthy(nth(0n, info))))) {
      return cons(blocks, null);
    } else {
      const preds = xaAirOptGvnPredsOpt(rpo, blocks, blkidx, new Map(), (al_truthy(hasHnd) ? hasHnd : hasHcase));
      if ((preds === null)) {
        return cons(blocks, null);
      } else {
        const initFixV = xaAirOptLSbposInitFixVParams(xaAirBlkParams(al_vec_ref(blocks, 0n)), new Map());
        const initBot = xaAirOptLSbposBotInit(initFixV);
        const fxp = xaAirOptLSbposFixpoint(0n, 12n, rpo, blocks, preds, blkidx, info, initBot, new Map(), new Map());
        if ((fxp === null)) {
          return cons(blocks, null);
        } else {
          const inM = head(fxp);
          const outM = tail(fxp);
          const blksM = xaAirOptLSbposRwRpo(rpo, blocks, inM, info, new Map(), new Map());
          if ((al_len(blksM) > 0n)) {
            return cons(xaAirOptHMergeBlks(blocks, 0n, nb, blksM, null), true);
          } else if ((!(al_truthy(nth(6n, info))))) {
            return cons(blocks, null);
          } else {
            const cands = xaAirOptLSbposSplitCands(rpo, blocks, preds, inM, outM, blkidx, info, null);
            const s1 = (
              (cands === null)
                ? null
                : xaAirOptLSbposTrySplitLoop(cands, blocks, preds, inM, outM, blkidx, info, nb)
            );
            const sblks = (
              (al_truthy(s1) || (cands === null))
                ? s1
                : xaAirOptLSbposTrySplitHdr(cands, blocks, preds, inM, outM, blkidx, info, nb)
            );
            if ((sblks === null)) {
              return cons(blocks, null);
            } else {
              return cons(sblks, true);
            }
          }
        }
      }
    }
  }
}

/** Push every incoming `'var` argument at slot `j` across `edges` onto `(wl . m)` when not yet visited. */
// local
function xaAirOptLScPushEdges(edges: unknown, j: unknown, wl: unknown, m: unknown): unknown {
  if ((edges === null)) {
    return cons(wl, m);
  } else {
    const ea = head(edges);
    const arg = ((j < xaListLen(ea)) ? nth(j, ea) : null);
    if (((!(arg === null)) && al_eq(xaAirVOpTag(arg), sym("var")))) {
      const an = xaAirVOpArg1(arg);
      if (m.has(an)) {
        return xaAirOptLScPushEdges(tail(edges), j, wl, m);
      } else {
        return xaAirOptLScPushEdges(tail(edges), j, cons(an, wl), mapPut(m, an, true));
      }
    } else {
      return xaAirOptLScPushEdges(tail(edges), j, wl, m);
    }
  }
}

/**
 * Full O(V+E) backward worklist closure from mutating base vars across both `h.refine` origins and CFG block-param
 * edges (`in-edges-m`), guaranteeing no single or composed substitution can feed an immutable value to `l.store.wb`,
 * `l.memcpy`, or `l.memset`.
 */
// local
function xaAirOptLScMutWl(wl: unknown, m: unknown, valtbl: unknown, origBlocks: unknown, inEdgesM: unknown): unknown {
  if ((wl === null)) {
    return m;
  } else {
    const vn = head(wl);
    const rest = tail(wl);
    const ri = xaAirVRefineInfo(vn, valtbl, origBlocks);
    const p1 = (
      ((!(ri === null)) && (!(head(ri) === null)) && (!m.has(head(ri))))
        ? cons(cons(head(ri), rest), mapPut(m, head(ri), true))
        : cons(rest, m)
    );
    const ve = (valtbl.get(vn) ?? null);
    if (((!(ve === null)) && al_equal(al_str(nth(5n, ve)), "param"))) {
      const b = nth(3n, ve);
      const edges = (inEdgesM.get(b) ?? null);
      const j = ((edges === null) ? -1n : xaAirH2lBparamPos(xaAirBlkParams(al_vec_ref(origBlocks, b)), vn, 0n));
      const p2 = ((j >= 0n) ? xaAirOptLScPushEdges(edges, j, head(p1), tail(p1)) : p1);
      return xaAirOptLScMutWl(head(p2), tail(p2), valtbl, origBlocks, inEdgesM);
    } else {
      return xaAirOptLScMutWl(head(p1), tail(p1), valtbl, origBlocks, inEdgesM);
    }
  }
}

/** Collect direct `'var` base operands of `l.store.wb`/`l.memcpy`/`l.memset` in instructions `[i, ni)` onto `(wl . m)`. */
// local
function xaAirOptLScSeedInsts(insts: unknown, i: unknown, ni: unknown, wl: unknown, m: unknown): unknown {
  if ((i >= ni)) {
    return cons(wl, m);
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const base = (al_equal(op, "l.store.wb") ? nth(1n, xaAirVMemOperands(args)) : ((al_equal(op, "l.memcpy") || al_equal(op, "l.memset")) ? (pairp(args) ? head(args) : null) : null));
    if (((!(base === null)) && al_eq(xaAirVOpTag(base), sym("var")))) {
      const bn = xaAirVOpArg1(base);
      if (m.has(bn)) {
        return xaAirOptLScSeedInsts(insts, al_wrap((i + 1n)), ni, wl, m);
      } else {
        return xaAirOptLScSeedInsts(insts, al_wrap((i + 1n)), ni, cons(bn, wl), mapPut(m, bn, true));
      }
    } else {
      return xaAirOptLScSeedInsts(insts, al_wrap((i + 1n)), ni, wl, m);
    }
  }
}

/** Scan all blocks `[b, nb)` once to collect initial mutating base seeds. */
// local
function xaAirOptLScSeedBlks(blocks: unknown, b: unknown, nb: unknown, wl: unknown, m: unknown): unknown {
  if ((b >= nb)) {
    return cons(wl, m);
  } else {
    const is = xaAirBlkInsts(al_vec_ref(blocks, b));
    const p = xaAirOptLScSeedInsts(is, 0n, al_len(is), wl, m);
    return xaAirOptLScSeedBlks(blocks, al_wrap((b + 1n)), nb, head(p), tail(p));
  }
}

/** Compute once per function the backward closure of all SSA vars that can reach `l.store.wb`/`l.memcpy`/`l.memset`. */
export function xaAirOptLScBuildMutSet(origBlocks: unknown, inEdgesM: unknown, valtbl: unknown): unknown {
  const seeds = xaAirOptLScSeedBlks(origBlocks, 0n, al_len(origBlocks), null, new Map());
  if ((head(seeds) === null)) {
    return tail(seeds);
  } else {
    return xaAirOptLScMutWl(head(seeds), tail(seeds), valtbl, origBlocks, inEdgesM);
  }
}

/**
 * True when substituting `pname` with `root-nm` preserves AIR verifier immutability rules: always true for non-immutable
 * values, and also true for immediate scalar constants (`fix`, `nil` tag 7, or `symbol` such as `t`) provided `pname`
 * is not in `mut-m`.
 */
export function xaAirOptLScImmOkP(pname: unknown, rootNm: unknown, ve: unknown, valtbl: unknown, origBlocks: unknown, mutM: unknown): unknown {
  if ((!(al_truthy(xaAirVValImmutableP(rootNm, valtbl, origBlocks))))) {
    return true;
  } else {
    return (
      (!mutM.has(pname))
        ? (() => {
          const vf = nth(2n, ve);
          return al_or(
            xaAirOptTagsHasP(vf, "fix"),
            () => al_or(
              (() => {
                const tf = xaAirVGetFact(vf, "tag");
                return (pairp(tf) && al_equal(tail(tf), 7n));
              })(),
              () => (() => {
                const kf = xaAirVGetFact(vf, "kind");
                return (pairp(kf) && al_equal(al_str(tail(kf)), "symbol"));
              })()
            )
          );
        })()
        : null
    );
  }
}

/**
 * Fold `(l.storex (type T) base (l.add idx (i k)) (i sc) [(i d)] val)` to `(l.storex (type T) base idx (i sc) (i k*sc+d) val)`.
 * Requires null `facts`/`attrs` so no index-dependent attribute can become stale.
 */
export function xaWordLFoldStorexAdd(args: unknown, facts: unknown, isrc: unknown, attrs: unknown, defM: unknown): unknown {
  const n = xaListLen(args);
  if (((!(facts === null)) ||
    (!(attrs === null)) ||
    (n < 5n) ||
    (n > 6n) ||
    (!(al_eq(xaAirVOpTag(nth(0n, args)), sym("imm-type")))) ||
    (!(al_eq(xaAirVOpTag(nth(2n, args)), sym("var")))) ||
    (!(al_eq(xaAirVOpTag(nth(3n, args)), sym("imm-i")))))) {
    return null;
  } else {
    const di = (defM.get(xaAirVOpArg1(nth(2n, args))) ?? null);
    if (((di === null) ||
      (!(al_eq(head(di), sym("add-imm")))) ||
      (!(al_eq(xaAirVOpTag(nth(1n, di)), sym("var")))))) {
      return null;
    } else {
      const k = nth(2n, di);
      const sc = xaAirVOpArg1(nth(3n, args));
      const d = (
        (n === 6n)
          ? (al_eq(xaAirVOpTag(nth(4n, args)), sym("imm-i")) ? xaAirVOpArg1(nth(4n, args)) : null)
          : 0n
      );
      const valOp = ((n === 6n) ? nth(5n, args) : nth(4n, args));
      if (((d === null) ||
        (!numberp(k)) ||
        f64p(k) ||
        (!al_truthy(xaAirS3FixnumP(sc))) ||
        (sc < 1n) ||
        (sc > 8n) ||
        (k < -268435456n) ||
        (k > 268435456n))) {
        return null;
      } else {
        const comb = ((k * sc) + d);
        if (((comb >= 0n) && (comb <= 2147483647n))) {
          return xaAirMkInst(
            null,
            "l.storex",
            [nth(0n, args), nth(1n, args), nth(1n, di), nth(3n, args), [sym("imm-i"), comb], valOp],
            facts,
            isrc,
            attrs
          );
        } else {
          return null;
        }
      }
    }
  }
}

/** Extract exact non-negative `(len-is K)` constant from a fact list, or nil. */
// local
function xaAirDpLenIsFact(fs: unknown): unknown {
  if ((fs === null)) {
    return null;
  } else if ((pairp(head(fs)) &&
    al_equal(al_str(head(head(fs))), "len-is") &&
    pairp(tail(head(fs))) &&
    numberp(nth(1n, head(fs))) &&
    (!(f64p(nth(1n, head(fs))))) &&
    (nth(1n, head(fs)) >= 0n) &&
    (nth(1n, head(fs)) <= 1125899906842623n))) {
    return nth(1n, head(fs));
  } else {
    return xaAirDpLenIsFact(tail(fs));
  }
}

/** True when `fs` proves a vector kind whose element count lives at tagged offset `+3`. */
// local
function xaAirDpVecKindP(fs: unknown): unknown {
  if ((fs === null)) {
    return null;
  } else if ((pairp(head(fs)) &&
    al_equal(al_str(head(head(fs))), "kind") &&
    pairp(tail(head(fs))) &&
    al_truthy((() => {
      const k = al_str(nth(1n, head(fs)));
      return (
        al_equal(k, "vec") ||
        (
          al_equal(k, "i64-vec") ||
          (
            al_equal(k, "i32-vec") ||
            (al_equal(k, "f64-vec") || (al_equal(k, "f32-vec") || al_equal(k, "u8-vec")))
          )
        )
      );
    })()))) {
    return true;
  } else {
    return xaAirDpVecKindP(tail(fs));
  }
}

/** True when `fs` proves a packed vector kind (excluding plain `vec` which admits raw structs 120/152) whose element count always lives at `+3`. */
// local
function xaAirDpPackedVecKindP(fs: unknown): unknown {
  if ((fs === null)) {
    return null;
  } else if ((pairp(head(fs)) &&
    al_equal(al_str(head(head(fs))), "kind") &&
    pairp(tail(head(fs))) &&
    al_truthy((() => {
      const k = al_str(nth(1n, head(fs)));
      return (
        al_equal(k, "i64-vec") ||
        (
          al_equal(k, "i32-vec") ||
          (al_equal(k, "f64-vec") || (al_equal(k, "f32-vec") || al_equal(k, "u8-vec")))
        )
      );
    })()))) {
    return true;
  } else {
    return xaAirDpPackedVecKindP(tail(fs));
  }
}

/** Largest power-of-two factor <= 2^16 dividing nonzero mask `m` (so every value matching `m` is a multiple of it). */
export function xaAirOptKbLowStep(m: unknown, step: bigint): unknown {
  if (((step >= 65536n) || (!(al_mod(m, al_wrap((step * 2n))) === 0n)))) {
    return step;
  } else {
    return xaAirOptKbLowStep(m, al_wrap((step * 2n)));
  }
}

/** Align non-negative `lo` up to the next multiple of `step` (`2^k >= 2`, dividing mask `m`). */
export function xaAirOptKbAlignLo(lo: unknown, step: unknown): unknown {
  if (((lo === null) || (lo < 0n) || (step <= 1n))) {
    return lo;
  } else {
    const r = al_mod(lo, step);
    if ((r === 0n)) {
      return lo;
    } else {
      return (lo + (step - r));
    }
  }
}

/** Align non-negative `hi` down to the previous multiple of `step` (`2^k >= 2`, dividing mask `m`). */
export function xaAirOptKbAlignHi(hi: unknown, step: unknown): unknown {
  if (((hi === null) || (hi < 0n) || (step <= 1n))) {
    return hi;
  } else {
    return (hi - al_mod(hi, step));
  }
}

/**
 * Fast-path dom-prop hook: folds fact-free `(l.load (type i64) vec 3)` -> `(imm . K)` for `(len-is K)` vectors,
 * CSEs immutable fixed-length vector length loads via `"vl:"`, scaled length shifts `(l.shl lv 3)` via `"s3:"`, and
 * pure `(l.val.bits fix_v)` within call-free regions via `"vb:"` (`(hit . prev)` / `(rec . key)`).
 */
export function xaAirOptDpFastSub(one: unknown, op: unknown, dty: unknown, args: unknown, facts: unknown, attrs: unknown, valtbl: unknown, ptrM: unknown, addM0: unknown): unknown {
  if ((!(al_truthy(one) && al_equal(dty, "i64") && (facts === null) && (attrs === null)))) {
    return null;
  } else if ((al_equal(op, "l.load") &&
    pairp(args) &&
    pairp(tail(args)) &&
    pairp(tail(tail(args))) &&
    al_eq(xaAirVOpTag(nth(0n, args)), sym("imm-type")) &&
    al_equal(al_str(xaAirVOpArg1(nth(0n, args))), "i64") &&
    al_eq(xaAirVOpTag(nth(1n, args)), sym("var")) &&
    al_eq(xaAirVOpTag(nth(2n, args)), sym("imm-i")) &&
    (xaAirVOpArg1(nth(2n, args)) === 3n))) {
    const vn = xaAirVOpArg1(nth(1n, args));
    const rv = (() => {
      const r = ((al_len(ptrM) > 0n) ? (ptrM.get(("ref:" + vn)) ?? null) : null);
      if ((r === null)) {
        return vn;
      } else {
        return r;
      }
    })();
    const fs = xaAirVValFacts(vn, valtbl);
    const rfs = (al_equal(rv, vn) ? fs : xaAirVValFacts(rv, valtbl));
    const k0 = (al_truthy(xaAirDpVecKindP(fs)) ? xaAirDpLenIsFact(fs) : null);
    const k = ((!(k0 === null)) ? k0 : (al_truthy(xaAirDpVecKindP(rfs)) ? xaAirDpLenIsFact(rfs) : null));
    if ((!(k === null))) {
      return cons(sym("imm"), k);
    } else if ((al_truthy(xaAirDpPackedVecKindP(fs)) ||
      al_truthy(xaAirDpPackedVecKindP(rfs)) ||
      ((al_len(ptrM) > 0n) &&
        (ptrM.has(("pv:" + vn)) ||
          ptrM.has(("pv:" + rv)) ||
          ptrM.has(("s104:" + vn)) ||
          ptrM.has(("s104:" + rv)))))) {
      const ck = ("vl:" + rv);
      const hit = (addM0.get(ck) ?? null);
      if ((hit === null)) {
        return cons(sym("rec"), ck);
      } else {
        return cons(sym("hit"), hit);
      }
    } else {
      return null;
    }
  } else if ((al_equal(op, "l.shl") &&
    pairp(args) &&
    pairp(tail(args)) &&
    al_eq(xaAirVOpTag(head(args)), sym("var")) &&
    al_equal(nth(1n, args), [sym("imm-i"), 3n]) &&
    (al_len(ptrM) > 0n) &&
    ptrM.has(("lv:" + xaAirVOpArg1(head(args)))))) {
    const k = ("s3:" + xaAirVOpArg1(head(args)));
    const hit = (addM0.get(k) ?? null);
    if ((hit === null)) {
      return cons(sym("rec"), k);
    } else {
      return cons(sym("hit"), hit);
    }
  } else if ((al_equal(op, "l.val.bits") && pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("var")))) {
    const vn = xaAirVOpArg1(head(args));
    const fs = xaAirVValFacts(vn, valtbl);
    if ((!(al_truthy(xaAirVHasFactP(fs, "fix"))))) {
      return null;
    } else {
      const k = ("vb:" + vn);
      const hit = (addM0.get(k) ?? null);
      if ((hit === null)) {
        return cons(sym("rec"), k);
      } else {
        return cons(sym("hit"), hit);
      }
    }
  } else {
    return xaAirOptR2DpBwMulSub(op, args, valtbl, addM0);
  }
}

/**
 * ---- Shared Closed-World Candidate & Escape Scanner (AIR-H and AIR-L) ----
 * Mark any `(sym name)` / `(imm-sym name)` / `(sym-addr name)` or closure/raw data payload name in `stk` as escaped.
 */
export function xaAirIpa2ScanData(stk: unknown, escM: unknown): unknown {
  if ((stk === null)) {
    return escM;
  } else {
    const x = head(stk);
    const r = tail(stk);
    if ((!pairp(x))) {
      return xaAirIpa2ScanData(r, escM);
    } else if (((al_eq(head(x), sym("sym")) ||
        al_eq(head(x), sym("imm-sym")) ||
        al_eq(head(x), sym("sym-addr"))) &&
      pairp(tail(x)))) {
      return xaAirIpa2ScanData(r, mapPut(escM, al_str(head(tail(x))), true));
    } else if ((pairp(tail(x)) &&
      pairp(tail(tail(x))) &&
      al_truthy((() => {
        const k = al_str(nth(1n, x));
        return (al_equal(k, "closure") || al_equal(k, "raw"));
      })()))) {
      return xaAirIpa2ScanData(r, xaAirDbpMarkFacts([nth(2n, x)], escM));
    } else {
      return xaAirIpa2ScanData(cons(head(x), cons(tail(x), r)), escM);
    }
  }
}

/** Mark any `imm-sym` (and its checked wproof partner, if a worker symbol) inside operand list `ops` as escaped. */
// local
function xaAirIpa2EscOps(ops: unknown, escM: unknown): unknown {
  if ((ops === null)) {
    return escM;
  } else {
    const op = head(ops);
    const tg = (pairp(op) ? head(op) : null);
    if (al_eq(tg, sym("imm-sym"))) {
      const s = al_str(nth(1n, op));
      const pt = xaAirWproofPartner(s);
      const e1 = mapPut(escM, s, true);
      return xaAirIpa2EscOps(tail(ops), ((pt === null) ? e1 : mapPut(e1, pt, true)));
    } else if (al_eq(tg, sym("blk-ref"))) {
      return xaAirIpa2EscOps(xaAppendFast(nth(2n, op), tail(ops)), escM);
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirIpa2EscOps(cons(nth(2n, op), tail(ops)), escM);
    } else {
      return xaAirIpa2EscOps(tail(ops), escM);
    }
  }
}

/** Scan instructions of one block for symbol escapes and direct call targets. */
// local
function xaAirIpa2ScanInsts(insts: unknown, i: bigint, n: bigint, escM: unknown, calledM: unknown): unknown {
  if ((i >= n)) {
    return cons(escM, calledM);
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    if (((al_equal(op, "call") || al_equal(op, "call.u")) &&
      pairp(args) &&
      al_eq(xaAirVOpTag(head(args)), sym("imm-sym")))) {
      const tgt = al_str(xaAirVOpArg1(head(args)));
      return xaAirIpa2ScanInsts(insts, al_wrap((i + 1n)), n, xaAirIpa2EscOps(tail(args), escM), mapPut(calledM, tgt, true));
    } else {
      return xaAirIpa2ScanInsts(insts, al_wrap((i + 1n)), n, xaAirIpa2EscOps(args, escM), calledM);
    }
  }
}

/** Scan all blocks of one function for symbol escapes and direct call/tailcall targets. */
// local
function xaAirIpa2ScanBlks(blks: unknown, b: bigint, nb: bigint, escM: unknown, calledM: unknown): unknown {
  if ((b >= nb)) {
    return cons(escM, calledM);
  } else {
    const blk = al_vec_ref(blks, b);
    const insts = xaAirBlkInsts(blk);
    const ir = xaAirIpa2ScanInsts(insts, 0n, al_len(insts), escM, calledM);
    const tm = xaAirBlkTerm(blk);
    const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
    const targs = ((tm === null) ? null : xaAirTermArgs(tm));
    if (((al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) &&
      pairp(targs) &&
      al_eq(xaAirVOpTag(head(targs)), sym("imm-sym")))) {
      const tgt = al_str(xaAirVOpArg1(head(targs)));
      return xaAirIpa2ScanBlks(blks, al_wrap((b + 1n)), nb, xaAirIpa2EscOps(tail(targs), head(ir)), mapPut(tail(ir), tgt, true));
    } else {
      return xaAirIpa2ScanBlks(blks, al_wrap((b + 1n)), nb, xaAirIpa2EscOps(targs, head(ir)), tail(ir));
    }
  }
}

/** Scan all functions for escapes and direct call targets. */
// local
function xaAirIpa2ScanFns(fns: unknown, escM: unknown, calledM: unknown): unknown {
  if ((fns === null)) {
    return cons(escM, calledM);
  } else {
    const blks = xaAirFnBlocks(head(fns));
    const r = xaAirIpa2ScanBlks(blks, 0n, al_len(blks), escM, calledM);
    return xaAirIpa2ScanFns(tail(fns), head(r), tail(r));
  }
}

/** True when `fn` is a non-escaping `mod-local` (or `ipa-owner` / PTW twin) candidate called directly. */
// local
function xaAirIpa2CandP(fn: unknown, escM: unknown, calledM: unknown): unknown {
  const nm = al_str(xaAirFnName(fn));
  const attrs = xaAirFnAttrs(fn);
  const blks = xaAirFnBlocks(fn);
  return (
    (al_len(blks) > 0n)
      ? (
        al_truthy(al_or(
          xaAirVHasAttrP(attrs, "mod-local"),
          () => al_bool((!(xaAirVGetAttr(attrs, "ipa-owner") === null)))
        ))
          ? (
            al_bool((!(al_truthy(xaAirVHasAttrP(attrs, "entry"))))) &&
            (
              al_bool((!(al_truthy(xaAirVHasAttrP(attrs, "ffi-export"))))) &&
              (
                al_bool((!(al_truthy(xaAirVHasAttrP(attrs, "isr"))))) &&
                (
                  al_bool((!(al_truthy(xaAirVHasAttrP(attrs, "no-tc"))))) &&
                  (
                    al_bool((!(al_truthy(xaAirVHasAttrP(attrs, "noguard"))))) &&
                    (al_bool((!escM.has(nm))) && al_bool(calledM.has(nm)))
                  )
                )
              )
            )
          )
          : null
      )
      : null
  );
}

/** Build map of eligible candidate function names -> fn. */
// local
function xaAirIpa2BuildCands(fns: unknown, escM: unknown, calledM: unknown, cands: unknown): unknown {
  if ((fns === null)) {
    return cands;
  } else {
    const fn = head(fns);
    return xaAirIpa2BuildCands(tail(fns), escM, calledM, (
      al_truthy(xaAirIpa2CandP(fn, escM, calledM))
        ? mapPut(cands, al_str(xaAirFnName(fn)), fn)
        : cands
    ));
  }
}

/**
 * ---- 1. Closed-World AIR-H Proper-List (`plist`) GFP ----
 * Seed optimistic `t` for candidate val params, candidate returns, and non-handler val block params.
 */
// local
function xaAirIpaPlSeedParams(ps: unknown, keyPfx: unknown, idx: bigint, pm: unknown): unknown {
  if ((ps === null)) {
    return pm;
  } else {
    const p = head(ps);
    return xaAirIpaPlSeedParams(tail(ps), keyPfx, al_wrap((idx + 1n)), (al_equal(al_str(xaAirVParamType(p)), "val") ? mapPut(pm, (keyPfx + al_str(idx)), true) : pm));
  }
}

/** Seed optimistic `bpl` entries for blocks `b..nb-1` of function `nm` (never handler or `h.case`/`inst-tgts` blocks). */
// local
function xaAirIpaPlSeedBlks(nm: unknown, blks: unknown, b: bigint, nb: bigint, instTgts: unknown, bpl: unknown): unknown {
  if ((b >= nb)) {
    return bpl;
  } else {
    const blk = al_vec_ref(blks, b);
    const bn = al_str(xaAirBlkName(blk));
    const nbpl = (
      ((b === 0n) || al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) || instTgts.has(bn))
        ? bpl
        : xaAirIpaPlSeedParams(xaAirBlkParams(blk), (nm + ":" + (bn + ":")), 0n, bpl)
    );
    return xaAirIpaPlSeedBlks(nm, blks, al_wrap((b + 1n)), nb, instTgts, nbpl);
  }
}

/** Seed initial optimistic `(param-pl ret-pl bpl)` across all functions, honoring `rpos` `(rpo . inst-tgts)` maps. */
// local
function xaAirIpaPlSeedFns(fns: unknown, rpos: unknown, cands: unknown, ppl: unknown, rpl: unknown, bpl: unknown): unknown {
  if ((fns === null)) {
    return [ppl, rpl, bpl];
  } else {
    const fn = head(fns);
    const nm = al_str(xaAirFnName(fn));
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    const ri = (rpos.get(nm) ?? null);
    const it = (pairp(ri) ? tail(ri) : new Map());
    const b0It = (al_bool((nb > 0n)) && al_bool(it.has(al_str(xaAirBlkName(al_vec_ref(blks, 0n))))));
    const isC = (al_bool(cands.has(nm)) && al_bool((!al_truthy(b0It))));
    const ppl1 = (al_truthy(isC) ? xaAirIpaPlSeedParams(xaAirFnParams(fn), (nm + ":"), 0n, ppl) : ppl);
    const rpl1 = (
      (al_truthy(isC) &&
        (xaListLen(xaAirFnRets(fn)) === 1n) &&
        al_equal(al_str(head(xaAirFnRets(fn))), "val"))
        ? mapPut(rpl, nm, true)
        : rpl
    );
    const bpl1 = xaAirIpaPlSeedBlks(nm, blks, 0n, nb, it, bpl);
    return xaAirIpaPlSeedFns(tail(fns), rpos, cands, ppl1, rpl1, bpl1);
  }
}

/** True when operand `op` is proven proper-list under local `lm`. */
// local
function xaAirIpaPlOpP(op: unknown, lm: unknown): unknown {
  const tg = xaAirVOpTag(op);
  if (al_eq(tg, sym("imm-nil"))) {
    return true;
  } else if (al_eq(tg, sym("var"))) {
    return al_bool((!((lm.get(xaAirVOpArg1(op)) ?? null) === null)));
  } else {
    return null;
  }
}

/** Load block `b`'s entry params into local `lm` from frozen `ppl`/`bpl`. */
// local
function xaAirIpaPlLoadBp(ps: unknown, keyPfx: unknown, idx: bigint, srcM: unknown, lm: unknown): unknown {
  if ((ps === null)) {
    return lm;
  } else {
    const p = head(ps);
    return xaAirIpaPlLoadBp(tail(ps), keyPfx, al_wrap((idx + 1n)), srcM, (
      (!((srcM.get((keyPfx + al_str(idx))) ?? null) === null))
        ? mapPut(lm, xaAirVParamName(p), true)
        : lm
    ));
  }
}

/** Prune target key-prefix entries for any arg in `args` not proven `plist` in `lm`. */
// local
function xaAirIpaPlCheckArgs(args: unknown, keyPfx: unknown, idx: bigint, arity: bigint, lm: unknown, m: unknown, chg: unknown): unknown {
  if ((idx >= arity)) {
    return cons(m, chg);
  } else {
    const k = (keyPfx + al_str(idx));
    const ok = (pairp(args) ? xaAirIpaPlOpP(head(args), lm) : null);
    const was = al_bool((!((m.get(k) ?? null) === null)));
    return xaAirIpaPlCheckArgs((pairp(args) ? tail(args) : null), keyPfx, al_wrap((idx + 1n)), arity, lm, ((al_truthy(was) && (!al_truthy(ok))) ? mapDel(m, k) : m), (al_truthy(chg) ? chg : (al_truthy(was) ? al_bool((!al_truthy(ok))) : null)));
  }
}

/** Prune `plist` param facts on candidate `tgt` and, for a W13-C worker symbol, its checked fallback partner. */
// local
function xaAirIpaPlCheckSite(tgt: unknown, args: unknown, cands: unknown, lm: unknown, nppl: unknown, chg: unknown): unknown {
  const cfn = (cands.get(tgt) ?? null);
  const pr1 = (
    (cfn === null)
      ? cons(nppl, chg)
      : xaAirIpaPlCheckArgs(args, (tgt + ":"), 0n, xaListLen(xaAirFnParams(cfn)), lm, nppl, chg)
  );
  const pt = xaAirWproofPartner(tgt);
  const pfn = ((pt === null) ? null : (cands.get(pt) ?? null));
  if ((pfn === null)) {
    return pr1;
  } else {
    return xaAirIpaPlCheckArgs(args, (pt + ":"), 0n, xaListLen(xaAirFnParams(pfn)), lm, head(pr1), tail(pr1));
  }
}

/** Transfer one block's instructions for `plist` GFP, pruning callee params in `nppl`. */
// local
function xaAirIpaPlInsts(insts: unknown, i: bigint, n: bigint, cands: unknown, rpl: unknown, lm: unknown, nppl: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [lm, nppl, chg];
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const dsts = xaAirInstDsts(ins);
    const one = (pairp(dsts) && al_bool((tail(dsts) === null)));
    const d0 = (al_truthy(one) ? xaAirVDstName(head(dsts)) : null);
    const isCall = (
      (al_equal(op, "call") || al_equal(op, "call.u")) &&
      (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-sym")))
    );
    const tgt = (al_truthy(isCall) ? al_str(xaAirVOpArg1(head(args))) : null);
    const cfn = ((tgt === null) ? null : (cands.get(tgt) ?? null));
    const pr = ((tgt === null) ? cons(nppl, chg) : xaAirIpaPlCheckSite(tgt, tail(args), cands, lm, nppl, chg));
    const isPl = ((!al_truthy(one)) ? null : ((al_equal(op, "h.const") && pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-nil"))) ? true : ((al_equal(op, "h.cons") && pairp(args) && pairp(tail(args))) ? xaAirIpaPlOpP(nth(1n, args), lm) : (((al_equal(op, "h.cdr") || al_equal(op, "h.refine")) && pairp(args)) ? xaAirIpaPlOpP(head(args), lm) : ((!(cfn === null)) ? al_bool((!((rpl.get(tgt) ?? null) === null))) : null)))));
    return xaAirIpaPlInsts(insts, al_wrap((i + 1n)), n, cands, rpl, (al_truthy(isPl) ? mapPut(lm, d0, true) : lm), head(pr), tail(pr));
  }
}

/** Prune `nppl` (for block-0 back-edges!) and `nbpl` across all `blk-ref`/`sw-arm` outgoing edges in `ops`. */
// local
function xaAirIpaPlTermEdges(nm: unknown, ops: unknown, blkidx: unknown, blks: unknown, lm: unknown, nppl: unknown, nbpl: unknown, chg: unknown): unknown {
  if ((ops === null)) {
    return [nppl, nbpl, chg];
  } else {
    const op = head(ops);
    const tg = xaAirVOpTag(op);
    if (al_eq(tg, sym("blk-ref"))) {
      const tbn = al_str(xaAirVOpArg1(op));
      const tbi = (blkidx.get(tbn) ?? null);
      const targs = nth(2n, op);
      if ((tbi === null)) {
        return xaAirIpaPlTermEdges(nm, tail(ops), blkidx, blks, lm, nppl, nbpl, chg);
      } else if ((tbi === 0n)) {
        const pr = xaAirIpaPlCheckArgs(targs, (nm + ":"), 0n, xaListLen(xaAirBlkParams(al_vec_ref(blks, 0n))), lm, nppl, chg);
        return xaAirIpaPlTermEdges(nm, tail(ops), blkidx, blks, lm, head(pr), nbpl, tail(pr));
      } else {
        const pr = xaAirIpaPlCheckArgs(targs, (nm + ":" + (tbn + ":")), 0n, xaListLen(xaAirBlkParams(al_vec_ref(blks, tbi))), lm, nbpl, chg);
        return xaAirIpaPlTermEdges(nm, tail(ops), blkidx, blks, lm, nppl, head(pr), tail(pr));
      }
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirIpaPlTermEdges(nm, cons(nth(2n, op), tail(ops)), blkidx, blks, lm, nppl, nbpl, chg);
    } else {
      return xaAirIpaPlTermEdges(nm, tail(ops), blkidx, blks, lm, nppl, nbpl, chg);
    }
  }
}

/** Transfer one block (and its terminator) during one `plist` GFP round. */
// local
function xaAirIpaPlBlk(fn: unknown, b: unknown, cands: unknown, ppl: unknown, rpl: unknown, bpl: unknown, nppl: unknown, nrpl: unknown, nbpl: unknown, chg: unknown, lm: unknown): unknown {
  const nm = al_str(xaAirFnName(fn));
  const blks = xaAirFnBlocks(fn);
  const blk = al_vec_ref(blks, b);
  const bp = xaAirBlkParams(blk);
  const pfx = ((b === 0n) ? (nm + ":") : (nm + ":" + (al_str(xaAirBlkName(blk)) + ":")));
  const lm0 = xaAirIpaPlLoadBp(bp, pfx, 0n, ((b === 0n) ? ppl : bpl), lm);
  const insts = xaAirBlkInsts(blk);
  const ir = xaAirIpaPlInsts(insts, 0n, al_len(insts), cands, rpl, lm0, nppl, chg);
  const lm1 = nth(0n, ir);
  const np1 = nth(1n, ir);
  const ch1 = nth(2n, ir);
  const tm = xaAirBlkTerm(blk);
  const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
  const targs = ((tm === null) ? null : xaAirTermArgs(tm));
  const er = xaAirIpaPlTermEdges(nm, targs, xaAirFnBlkidx(fn), blks, lm1, np1, nbpl, ch1);
  const np2 = nth(0n, er);
  const nb1 = nth(1n, er);
  const ch2 = nth(2n, er);
  const isTc = (
    (al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) &&
    (pairp(targs) && al_eq(xaAirVOpTag(head(targs)), sym("imm-sym")))
  );
  const tgt = (al_truthy(isTc) ? al_str(xaAirVOpArg1(head(targs))) : null);
  const cfn = ((tgt === null) ? null : (cands.get(tgt) ?? null));
  const tcPr = ((tgt === null) ? cons(np2, ch2) : xaAirIpaPlCheckSite(tgt, tail(targs), cands, lm1, np2, ch2));
  const wasR = al_bool((!((nrpl.get(nm) ?? null) === null)));
  const badR = (
    al_truthy(wasR)
      ? (al_equal(top, "ret") ? al_bool((!(pairp(targs) && (tail(targs) === null) && al_truthy(xaAirIpaPlOpP(head(targs), lm1))))) : (al_truthy(isTc) ? (al_bool((cfn === null)) || al_bool(((rpl.get(tgt) ?? null) === null))) : ((al_equal(top, "jump") ||
        al_equal(top, "br") ||
        al_equal(top, "switch") ||
        al_equal(top, "trap") ||
        al_equal(top, "unreachable") ||
        al_equal(top, "")) ? null : true)))
      : null
  );
  return [lm1, head(tcPr), (al_truthy(badR) ? mapDel(nrpl, nm) : nrpl), nb1, al_or(tail(tcPr), () => badR)];
}

/** Transfer all blocks of one function in RPO order for one `plist` GFP round. */
// local
function xaAirIpaPlFnRpo(fn: unknown, rpo: unknown, cands: unknown, ppl: unknown, rpl: unknown, bpl: unknown, nppl: unknown, nrpl: unknown, nbpl: unknown, chg: unknown, lm: unknown): unknown {
  if ((rpo === null)) {
    return [nppl, nrpl, nbpl, chg];
  } else {
    const r = xaAirIpaPlBlk(fn, head(rpo), cands, ppl, rpl, bpl, nppl, nrpl, nbpl, chg, lm);
    return xaAirIpaPlFnRpo(fn, tail(rpo), cands, ppl, rpl, bpl, nth(1n, r), nth(2n, r), nth(3n, r), nth(4n, r), nth(0n, r));
  }
}

/** One synchronous GFP round over all module functions. */
// local
function xaAirIpaPlRound(fns: unknown, rpos: unknown, cands: unknown, ppl: unknown, rpl: unknown, bpl: unknown, nppl: unknown, nrpl: unknown, nbpl: unknown, chg: unknown): unknown {
  if ((fns === null)) {
    return [nppl, nrpl, nbpl, chg];
  } else {
    const fn = head(fns);
    const nm = al_str(xaAirFnName(fn));
    const ri = (rpos.get(nm) ?? null);
    const rpo = (pairp(ri) ? head(ri) : null);
    const r = (
      (rpo === null)
        ? [nppl, nrpl, nbpl, chg]
        : xaAirIpaPlFnRpo(fn, rpo, cands, ppl, rpl, bpl, nppl, nrpl, nbpl, chg, new Map())
    );
    return xaAirIpaPlRound(tail(fns), rpos, cands, ppl, rpl, bpl, nth(0n, r), nth(1n, r), nth(2n, r), nth(3n, r));
  }
}

/** Build map `fn-name -> (rpo . inst-tgts)` (including handler AND `h.case`-reachable blocks!) once before the GFP loop. */
// local
function xaAirIpaPlRpos(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return acc;
  } else {
    const fn = head(fns);
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    return xaAirIpaPlRpos(tail(fns), (
      (nb === 0n)
        ? acc
        : (() => {
          const it = xaAirDbpInstTgtsBlks(blks, 0n, nb, new Map());
          const scanI = al_or(xaAirOptHasHandlerP(blks, 0n, nb), () => al_bool((al_len(it) > 0n)));
          return mapPut(acc, al_str(xaAirFnName(fn)), cons(head(xaAirOptBlksRpoOpt(blks, xaAirFnBlkidx(fn), scanI)), it));
        })()
    ));
  }
}

/** Run synchronous `plist` GFP up to 12 rounds; fail-closed returning nil if unconverged. */
// local
function xaAirIpaPlGfp(fns: unknown, rpos: unknown, cands: unknown, ppl: unknown, rpl: unknown, bpl: unknown, rem: bigint): unknown {
  if ((rem <= 0n)) {
    return null;
  } else {
    const r = xaAirIpaPlRound(fns, rpos, cands, ppl, rpl, bpl, ppl, rpl, bpl, null);
    if (al_truthy(nth(3n, r))) {
      return xaAirIpaPlGfp(fns, rpos, cands, nth(0n, r), nth(1n, r), nth(2n, r), al_wrap((rem - 1n)));
    } else {
      return [nth(0n, r), nth(1n, r), nth(2n, r)];
    }
  }
}

/** Add `(kind list)` fact to param list `ps` for indices marked in `src-m` under `key-pfx`. */
// local
function xaAirIpaPlStampPs(ps: unknown, keyPfx: unknown, idx: bigint, srcM: unknown, acc: unknown, chg: unknown): unknown {
  if ((ps === null)) {
    return cons(reverse(acc), chg);
  } else {
    const p = head(ps);
    const k = (keyPfx + al_str(idx));
    const fs = xaAirVParamFacts(p);
    const addP = (
      al_bool((!((srcM.get(k) ?? null) === null))) &&
      (
        al_bool((!(al_truthy(xaAirSbbHasKindP(fs, "list"))))) &&
        al_bool((!(al_truthy(xaAirSbbHasKindP(fs, "pair")))))
      )
    );
    return xaAirIpaPlStampPs(tail(ps), keyPfx, al_wrap((idx + 1n)), srcM, cons(
      (al_truthy(addP) ? [xaAirVParamName(p), xaAirVParamType(p), cons(["kind", "list"], fs)] : p),
      acc
    ), (al_truthy(chg) ? chg : addP));
  }
}

/** Stamp `(kind list)` on proven-`plist` `h.cdr` instructions in one block. */
// local
function xaAirIpaPlRwInsts(insts: unknown, i: bigint, n: bigint, cands: unknown, rpl: unknown, lm: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [lm, (al_truthy(chg) ? xaAirListToVec(reverse(acc)) : insts), chg];
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const dsts = xaAirInstDsts(ins);
    const one = (pairp(dsts) && al_bool((tail(dsts) === null)));
    const d0 = (al_truthy(one) ? xaAirVDstName(head(dsts)) : null);
    const isCall = (
      (al_equal(op, "call") || al_equal(op, "call.u")) &&
      (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-sym")))
    );
    const tgt = (al_truthy(isCall) ? al_str(xaAirVOpArg1(head(args))) : null);
    const isPl = ((!al_truthy(one)) ? null : ((al_equal(op, "h.const") && pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-nil"))) ? true : ((al_equal(op, "h.cons") && pairp(args) && pairp(tail(args))) ? xaAirIpaPlOpP(nth(1n, args), lm) : (((al_equal(op, "h.cdr") || al_equal(op, "h.refine")) && pairp(args)) ? xaAirIpaPlOpP(head(args), lm) : (((!(tgt === null)) && cands.has(tgt)) ? al_bool((!((rpl.get(tgt) ?? null) === null))) : null)))));
    const fs = xaAirInstFacts(ins);
    const stampP = (
      al_truthy(isPl)
        ? (
          al_equal(op, "h.cdr") &&
          (
            al_bool((!(al_truthy(xaAirSbbHasKindP(fs, "list"))))) &&
            al_bool((!(al_truthy(xaAirSbbHasKindP(fs, "pair")))))
          )
        )
        : null
    );
    const nins = (
      al_truthy(stampP)
        ? xaAirMkInst(
          dsts,
          xaAirInstOp(ins),
          args,
          cons(["kind", "list"], fs),
          xaAirInstSrc(ins),
          xaAirInstAttrs(ins)
        )
        : ins
    );
    const nacc = (al_truthy(chg) ? cons(nins, acc) : (al_truthy(stampP) ? cons(nins, xaAirOptGvnPrefix(insts, 0n, i, null)) : null));
    return xaAirIpaPlRwInsts(insts, al_wrap((i + 1n)), n, cands, rpl, (al_truthy(isPl) ? mapPut(lm, d0, true) : lm), nacc, (al_truthy(chg) ? chg : stampP));
  }
}

/** Rewrite all blocks of one function with converged `plist` facts. */
// local
function xaAirIpaPlRwFn(fn: unknown, rpo: unknown, cands: unknown, ppl: unknown, rpl: unknown, bpl: unknown): unknown {
  const nm = al_str(xaAirFnName(fn));
  const blks = xaAirFnBlocks(fn);
  const nb = al_len(blks);
  const fpR = (
    cands.has(nm)
      ? xaAirIpaPlStampPs(xaAirFnParams(fn), (nm + ":"), 0n, ppl, null, null)
      : cons(xaAirFnParams(fn), null)
  );
  const edits = xaAirIpaPlRwBlks(nm, blks, rpo, cands, ppl, rpl, bpl, new Map(), new Map(), null);
  if (((!al_truthy(tail(fpR))) && (al_len(head(edits)) === 0n))) {
    return fn;
  } else {
    const nblks = ((al_len(head(edits)) === 0n) ? blks : xaAirOptHMergeBlks(blks, 0n, nb, head(edits), null));
    const fn1 = xaAirMkFn(
      xaAirFnName(fn),
      head(fpR),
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

/** RPO rewrite loop over blocks of `nm`. */
// local
function xaAirIpaPlRwBlks(nm: unknown, blks: unknown, rpo: unknown, cands: unknown, ppl: unknown, rpl: unknown, bpl: unknown, lm: unknown, edits: unknown, chg: unknown): unknown {
  if ((rpo === null)) {
    return cons(edits, chg);
  } else {
    const b = head(rpo);
    const blk = al_vec_ref(blks, b);
    const pfx = ((b === 0n) ? (nm + ":") : (nm + ":" + (al_str(xaAirBlkName(blk)) + ":")));
    const srcM = ((b === 0n) ? ppl : bpl);
    const bpR = xaAirIpaPlStampPs(xaAirBlkParams(blk), pfx, 0n, srcM, null, null);
    const lm0 = xaAirIpaPlLoadBp(xaAirBlkParams(blk), pfx, 0n, srcM, lm);
    const insts = xaAirBlkInsts(blk);
    const ir = xaAirIpaPlRwInsts(insts, 0n, al_len(insts), cands, rpl, lm0, null, null);
    const bchg = al_or(tail(bpR), () => nth(2n, ir));
    const ned = (
      al_truthy(bchg)
        ? mapPut(edits, b, xaAirMkBlk(b, xaAirBlkName(blk), head(bpR), nth(1n, ir), xaAirBlkTerm(blk), xaAirBlkAttrs(blk)))
        : edits
    );
    return xaAirIpaPlRwBlks(nm, blks, tail(rpo), cands, ppl, rpl, bpl, nth(0n, ir), ned, (al_truthy(chg) ? chg : bchg));
  }
}

/** Apply `xa-air-ipa-pl-rw-fn` over all module functions. */
// local
function xaAirIpaPlApplyFns(fns: unknown, rpos: unknown, cands: unknown, ppl: unknown, rpl: unknown, bpl: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    const fn = head(fns);
    const ri = (rpos.get(al_str(xaAirFnName(fn))) ?? null);
    const rpo = (pairp(ri) ? head(ri) : null);
    return xaAirIpaPlApplyFns(tail(fns), rpos, cands, ppl, rpl, bpl, cons(((rpo === null) ? fn : xaAirIpaPlRwFn(fn, rpo, cands, ppl, rpl, bpl)), acc));
  }
}

/**
 * Whole-module AIR-H proper-list GFP pass: stamps `(kind list)` onto proven proper-list params and `h.cdr` results,
 * honoring module-data symbol escapes from `data-kinds` and abnormal `h.case`/handler control flow.
 */
export function xaAirIpaPlistMod(funcs: unknown, dataKinds: unknown): unknown {
  if ((funcs === null)) {
    return funcs;
  } else {
    const esc0 = (
      (dataKinds === null)
        ? new Map()
        : (() => {
          const de = (dataKinds.get(sym("data-esc")) ?? null);
          if ((de === null)) {
            return new Map();
          } else {
            return de;
          }
        })()
    );
    const sc = xaAirIpa2ScanFns(funcs, esc0, new Map());
    const cands = xaAirIpa2BuildCands(funcs, head(sc), tail(sc), new Map());
    if ((al_len(cands) === 0n)) {
      return funcs;
    } else {
      const rpos = xaAirIpaPlRpos(funcs, new Map());
      const sd = xaAirIpaPlSeedFns(funcs, rpos, cands, new Map(), new Map(), new Map());
      const fxp = xaAirIpaPlGfp(funcs, rpos, cands, nth(0n, sd), nth(1n, sd), nth(2n, sd), 12n);
      if ((fxp === null)) {
        return funcs;
      } else {
        return xaAirIpaPlApplyFns(funcs, rpos, cands, nth(0n, fxp), nth(1n, fxp), nth(2n, fxp), null);
      }
    }
  }
}

/**
 * ---- 2. Closed-World AIR-L Exact Vector Length `(len-is K)` + Interval `(range lo hi)` IPA ----
 * True when `rtn` is a runtime vector constructor taking length `n` as arg1.
 */
// local
function xaAirIpaLrMakeRtP(rtn: unknown): unknown {
  return (
    al_equal(rtn, "rt_b_vec_make") ||
    (
      al_equal(rtn, "rt_b_i64_vec_make") ||
      (
        al_equal(rtn, "rt_b_i32_vec_make") ||
        (
          al_equal(rtn, "rt_b_f64_vec_make") ||
          (al_equal(rtn, "rt_b_f32_vec_make") || al_equal(rtn, "rt_b_u8_vec_make"))
        )
      )
    )
  );
}

/** True when `rtn` is a runtime vector element setter/mutator preserving arg0's exact length. */
// local
function xaAirIpaLrSetRtP(rtn: unknown): unknown {
  return (
    al_equal(rtn, "rt_b_vec_set")
      ? true
      : (al_equal(rtn, "rt_fbip_vec_set") ? true : xaAirOptDpLenPresRtP(rtn))
  );
}

/** Meet two exact-length lattice values (`'top`, `(len . K)`, `'bot`). */
// local
function xaAirIpaLrLenMeet(a: unknown, b: unknown): unknown {
  if (((a === null) || al_eq(a, sym("top")))) {
    return b;
  } else if (((b === null) || al_eq(b, sym("top")))) {
    return a;
  } else if ((al_eq(a, sym("bot")) || al_eq(b, sym("bot")))) {
    return sym("bot");
  } else if ((pairp(a) && pairp(b) && (tail(a) === tail(b)))) {
    return a;
  } else {
    return sym("bot");
  }
}

/**
 * Join two half-bounded signed intervals (`'bot` = unseen, `(lo . hi)` where `nil` = `±∞`, `'top` = `(-∞, +∞)`).
 * Sound directional widening sends any moving bound directly to `nil` (`±∞`), never a fake finite cap.
 */
export function xaAirIpaLrRngJoin(a: unknown, b: unknown, widenP: boolean): unknown {
  if (((a === null) || al_eq(a, sym("bot")))) {
    return b;
  } else if (((b === null) || al_eq(b, sym("bot")))) {
    return a;
  } else if ((al_eq(a, sym("top")) || al_eq(b, sym("top")))) {
    return sym("top");
  } else {
    const lo1 = head(a);
    const hi1 = tail(a);
    const lo2 = head(b);
    const hi2 = tail(b);
    const loMoved = ((lo1 === null) ? null : ((lo2 === null) ? true : al_bool((lo2 < lo1))));
    const hiMoved = ((hi1 === null) ? null : ((hi2 === null) ? true : al_bool((hi2 > hi1))));
    if (((!al_truthy(loMoved)) && (!al_truthy(hiMoved)))) {
      return a;
    } else {
      const nlo = (((lo1 === null) || (lo2 === null)) ? null : (al_truthy(loMoved) ? (
        al_truthy(widenP)
          ? ((lo2 >= -1048576n) ? -1048576n : ((lo2 >= -2147483648n) ? -2147483648n : ((lo2 >= -1152921504606846976n) ? -1152921504606846976n : null)))
          : lo2
      ) : lo1));
      const nhi = (((hi1 === null) || (hi2 === null)) ? null : (al_truthy(hiMoved) ? (
        al_truthy(widenP)
          ? ((hi2 <= 1048576n) ? 1048576n : ((hi2 <= 2147483647n) ? 2147483647n : ((hi2 <= 1152921504606846975n) ? 1152921504606846975n : null)))
          : hi2
      ) : hi1));
      if (((nlo === null) && (nhi === null))) {
        return sym("top");
      } else {
        return cons(nlo, nhi);
      }
    }
  }
}

/** True when half-bounded interval `v` has finite `lo <= hi` (or at least one side unbounded). */
export function xaAirIpaLrRngOkP(lo: unknown, hi: unknown): unknown {
  return (
    al_bool((!((lo === null) && (hi === null)))) &&
    (al_bool((lo === null)) || (al_bool((hi === null)) || al_bool((lo <= hi))))
  );
}

/**
 * Shift a bounded interval `(lo . hi)` by constant `k`; returns nil (`'top`) if either input bound is `nil`
 * (unbounded) or either shifted bound leaves `±2^62`, preventing 64-bit wraparound from leaving a false half-bound.
 */
// local
function xaAirIpaLrShiftRng(r: unknown, k: unknown): unknown {
  if (((head(r) === null) || (tail(r) === null))) {
    return null;
  } else {
    const lo0 = (head(r) + k);
    const hi0 = (tail(r) + k);
    if (((lo0 >= -4611686018427387904n) && (hi0 <= 4611686018427387903n))) {
      return cons(lo0, hi0);
    } else {
      return null;
    }
  }
}

/** Intersect two half-bounded intervals `(lo0 . hi0)` and `(lo1 . hi1)`. */
// local
function xaAirIpaLrInterRng(v0: unknown, v1: unknown): unknown {
  const lo = ((head(v0) === null) ? head(v1) : ((head(v1) === null) ? head(v0) : ((head(v0) > head(v1)) ? head(v0) : head(v1))));
  const hi = ((tail(v0) === null) ? tail(v1) : ((tail(v1) === null) ? tail(v0) : ((tail(v0) < tail(v1)) ? tail(v0) : tail(v1))));
  if (al_truthy(xaAirIpaLrRngOkP(lo, hi))) {
    return cons(lo, hi);
  } else {
    return v0;
  }
}

/** Evaluate an `i64` operand's half-bounded signed interval under `rm` and `addk-m` (`'bot`, `(lo . hi)`, or `'top`). */
// local
function xaAirIpaLrI64Rng(op: unknown, rm: unknown, addkM: unknown): unknown {
  const tg = xaAirVOpTag(op);
  if (al_eq(tg, sym("imm-i"))) {
    const k = xaAirVOpArg1(op);
    if ((numberp(k) && (!f64p(k)))) {
      return cons(k, k);
    } else {
      return sym("top");
    }
  } else if (al_eq(tg, sym("var"))) {
    const vn = xaAirVOpArg1(op);
    const v0 = (rm.get(vn) ?? null);
    const ak = ((addkM === null) ? null : (addkM.get(vn) ?? null));
    const v1 = (
      (ak === null)
        ? null
        : (() => {
          const br = (rm.get(head(ak)) ?? null);
          if (al_eq(br, sym("bot"))) {
            return sym("bot");
          } else if (pairp(br)) {
            return xaAirIpaLrShiftRng(br, tail(ak));
          } else {
            return null;
          }
        })()
    );
    if ((al_eq(v0, sym("bot")) || al_eq(v1, sym("bot")))) {
      return sym("bot");
    } else if ((pairp(v0) && pairp(v1))) {
      return xaAirIpaLrInterRng(v0, v1);
    } else if (pairp(v1)) {
      return v1;
    } else if (pairp(v0)) {
      return v0;
    } else {
      return sym("top");
    }
  } else {
    return sym("top");
  }
}

/** Evaluate a `val` fixnum operand's half-bounded untagged integer interval (`'bot`, `(lo . hi)`, or `'top`) under `vrm`. */
export function xaAirIpaLrValRng(op: unknown, vrm: unknown): unknown {
  if (al_eq(xaAirVOpTag(op), sym("var"))) {
    const v = (vrm.get(xaAirVOpArg1(op)) ?? null);
    if (al_eq(v, sym("bot"))) {
      return sym("bot");
    } else if (pairp(v)) {
      return v;
    } else {
      return sym("top");
    }
  } else {
    return sym("top");
  }
}

/** Evaluate a `val` vector operand's exact length lattice value under `lm`. */
// local
function xaAirIpaLrValLen(op: unknown, lm: unknown): unknown {
  if (al_eq(xaAirVOpTag(op), sym("var"))) {
    const v = (lm.get(xaAirVOpArg1(op)) ?? null);
    if ((v === null)) {
      return sym("bot");
    } else {
      return v;
    }
  } else {
    return sym("bot");
  }
}

/**
 * Refine half-bounded interval `rm` along true (`pol=t`) or false (`pol=nil`) branch edge of `(op a b)`.
 * Never fabricates a finite bound on an unbounded (`nil`) side except from an explicit comparison bound.
 */
export function xaAirIpaLrEdgeRm(ci: unknown, pol: unknown, rm: unknown, addkM: unknown): unknown {
  if ((!pairp(ci))) {
    return rm;
  } else {
    const op0 = nth(0n, ci);
    const op = (al_truthy(pol) ? op0 : (al_equal(op0, "l.lt") ? "l.ge" : (al_equal(op0, "l.ge") ? "l.lt" : (al_equal(op0, "l.le") ? "l.gt" : (al_equal(op0, "l.gt") ? "l.le" : (al_equal(op0, "l.eq") ? "l.ne" : (al_equal(op0, "l.ne") ? "l.eq" : "")))))));
    const a = nth(1n, ci);
    const b = nth(2n, ci);
    const ra = xaAirIpaLrI64Rng(a, rm, addkM);
    const rb = xaAirIpaLrI64Rng(b, rm, addkM);
    const av = (al_eq(xaAirVOpTag(a), sym("var")) ? xaAirVOpArg1(a) : null);
    const bv = (al_eq(xaAirVOpTag(b), sym("var")) ? xaAirVOpArg1(b) : null);
    if ((al_equal(op, "") ||
      al_eq(ra, sym("bot")) ||
      al_eq(rb, sym("bot")) ||
      ((av === null) && (bv === null)))) {
      return rm;
    } else if (((!(av === null)) && pairp(rb))) {
      const lo0 = (pairp(ra) ? head(ra) : null);
      const hi0 = (pairp(ra) ? tail(ra) : null);
      const blo = head(rb);
      const bhi = tail(rb);
      const nlo = (((al_equal(op, "l.ge") || al_equal(op, "l.eq")) && (!(blo === null))) ? (((lo0 === null) || (blo > lo0)) ? blo : lo0) : ((al_equal(op, "l.gt") && (!(blo === null)) && (blo < 4611686018427387903n)) ? (() => {
        const tlo = (blo + 1n);
        if (((lo0 === null) || (tlo > lo0))) {
          return tlo;
        } else {
          return lo0;
        }
      })() : ((al_equal(op, "l.ne") &&
        (!(blo === null)) &&
        (!(bhi === null)) &&
        (blo === bhi) &&
        (!(lo0 === null)) &&
        (lo0 === blo)) ? (lo0 + 1n) : lo0)));
      const nhi = (((al_equal(op, "l.le") || al_equal(op, "l.eq")) && (!(bhi === null))) ? (((hi0 === null) || (bhi < hi0)) ? bhi : hi0) : ((al_equal(op, "l.lt") && (!(bhi === null)) && (bhi > -4611686018427387904n)) ? (() => {
        const thi = (bhi - 1n);
        if (((hi0 === null) || (thi < hi0))) {
          return thi;
        } else {
          return hi0;
        }
      })() : ((al_equal(op, "l.ne") &&
        (!(blo === null)) &&
        (!(bhi === null)) &&
        (blo === bhi) &&
        (!(hi0 === null)) &&
        (hi0 === bhi)) ? (hi0 - 1n) : hi0)));
      if (al_truthy(xaAirIpaLrRngOkP(nlo, nhi))) {
        return mapPut(rm, av, cons(nlo, nhi));
      } else {
        return rm;
      }
    } else if (((!(bv === null)) && pairp(ra))) {
      return xaAirIpaLrEdgeRm([
        (al_equal(op, "l.lt") ? "l.gt" : (al_equal(op, "l.le") ? "l.ge" : (al_equal(op, "l.gt") ? "l.lt" : (al_equal(op, "l.ge") ? "l.le" : op)))),
        b,
        a
      ], true, rm, addkM);
    } else {
      return rm;
    }
  }
}

/** Align finite endpoints of `l.val.bits(fix)` bounds in `rm` to multiples of 8 and propagate back to `vrm`. */
// local
function xaAirIpaLrSyncOne(an: unknown, rm: unknown, vbitsM: unknown, vrm: unknown): unknown {
  const v1 = ((an === null) ? null : (vbitsM.get(an) ?? null));
  const r1 = ((v1 === null) ? null : (rm.get(an) ?? null));
  if ((!((!(v1 === null)) && pairp(r1)))) {
    return cons(rm, vrm);
  } else {
    const lo = ((head(r1) === null) ? null : xaAirDpSarExact((head(r1) + 7n), 3n));
    const hi = ((tail(r1) === null) ? null : xaAirDpSarExact(tail(r1), 3n));
    if (al_truthy(xaAirIpaLrRngOkP(lo, hi))) {
      return cons(
        mapPut(rm, an, cons(((lo === null) ? null : (lo * 8n)), ((hi === null) ? null : (hi * 8n)))),
        mapPut(vrm, v1, cons(lo, hi))
      );
    } else {
      return cons(rm, vrm);
    }
  }
}

/** Sync both operands of comparison `ci` between `rm` and `vrm`, returning `(rm . vrm)`. */
// local
function xaAirIpaLrSyncVrm(ci: unknown, rm: unknown, vbitsM: unknown, vrm: unknown): unknown {
  if ((!pairp(ci))) {
    return cons(rm, vrm);
  } else {
    const a = nth(1n, ci);
    const b = nth(2n, ci);
    const an = (al_eq(xaAirVOpTag(a), sym("var")) ? xaAirVOpArg1(a) : null);
    const bn = (al_eq(xaAirVOpTag(b), sym("var")) ? xaAirVOpArg1(b) : null);
    const p1 = xaAirIpaLrSyncOne(an, rm, vbitsM, vrm);
    return xaAirIpaLrSyncOne(bn, head(p1), vbitsM, tail(p1));
  }
}

/** Load block 0 entry params from frozen `(plen-m prng-m)` into `(lm vrm)`; unseen candidate params stay `'top`/`'bot`. */
export function xaAirIpaLrLoadEntry(nm: unknown, isCand: unknown, ps: unknown, idx: bigint, plenM: unknown, prngM: unknown, lm: unknown, vrm: unknown): unknown {
  if ((ps === null)) {
    return cons(lm, vrm);
  } else {
    const p = head(ps);
    const pn = xaAirVParamName(p);
    const pfs = xaAirVParamFacts(p);
    const k = (nm + ":" + al_str(idx));
    const lv = (al_truthy(isCand) ? (plenM.get(k) ?? null) : null);
    const rv = (al_truthy(isCand) ? (prngM.get(k) ?? null) : null);
    const lm1 = ((pairp(lv) && al_eq(head(lv), sym("len"))) ? mapPut(lm, pn, lv) : ((al_truthy(isCand) &&
      ((lv === null) || al_eq(lv, sym("top"))) &&
      al_truthy(xaAirDpVecKindP(pfs))) ? mapPut(lm, pn, sym("top")) : ((!(xaAirDpLenIsFact(pfs) === null)) ? mapPut(lm, pn, cons(sym("len"), xaAirDpLenIsFact(pfs))) : lm)));
    const vrm1 = (pairp(rv) ? mapPut(vrm, pn, rv) : ((al_truthy(isCand) &&
      ((rv === null) || al_eq(rv, sym("bot"))) &&
      al_truthy(xaAirVHasFactP(pfs, "fix"))) ? mapPut(vrm, pn, sym("bot")) : (((!al_truthy(isCand)) &&
      al_truthy(xaAirVHasFactP(pfs, "fix")) &&
      pairp(xaAirOptKbParamRng(pfs))) ? mapPut(vrm, pn, xaAirOptKbParamRng(pfs)) : vrm)));
    return xaAirIpaLrLoadEntry(nm, isCand, tail(ps), al_wrap((idx + 1n)), plenM, prngM, lm1, vrm1);
  }
}

/** Load non-entry block params from `(blen-m brng-m)`; handler blocks ALWAYS load conservative `'bot`-len / `'top`-range! */
export function xaAirIpaLrLoadBp(pfx: unknown, isHandler: unknown, ps: unknown, idx: bigint, blenM: unknown, brngM: unknown, lm: unknown, vrm: unknown): unknown {
  if ((al_truthy(isHandler) || (ps === null))) {
    return cons(lm, vrm);
  } else {
    const p = head(ps);
    const pn = xaAirVParamName(p);
    const pty = al_str(xaAirVParamType(p));
    const pfs = xaAirVParamFacts(p);
    const k = (pfx + al_str(idx));
    const lv = (blenM.get(k) ?? null);
    const rv = (brngM.get(k) ?? null);
    const lm1 = ((pairp(lv) && al_eq(head(lv), sym("len"))) ? mapPut(lm, pn, lv) : ((((lv === null) || al_eq(lv, sym("top"))) && al_equal(pty, "val")) ? mapPut(lm, pn, sym("top")) : lm));
    const vrm1 = (pairp(rv) ? mapPut(vrm, pn, rv) : ((((rv === null) || al_eq(rv, sym("bot"))) && al_equal(pty, "val")) ? mapPut(vrm, pn, sym("bot")) : vrm));
    return xaAirIpaLrLoadBp(pfx, null, tail(ps), al_wrap((idx + 1n)), blenM, brngM, lm1, vrm1);
  }
}

/**
 * Merge one call (`blk-edge-p = nil`) or intra-function block edge (`blk-edge-p = t`) into `(nplen nprng chg)`.
 * `self-id` (`x := x`) is ONLY permitted on intra-function block edges (never across distinct functions!).
 */
export function xaAirIpaLrMergeCall(tgt: unknown, blkEdgeP: unknown, args: unknown, ps: unknown, idx: bigint, lm: unknown, vrm: unknown, nplen: unknown, nprng: unknown, widenP: unknown, chg: unknown): unknown {
  if ((ps === null)) {
    return [nplen, nprng, chg];
  } else {
    const p = head(ps);
    const pn = xaAirVParamName(p);
    const pty = al_str(xaAirVParamType(p));
    const pfs = xaAirVParamFacts(p);
    const k = (tgt + ":" + al_str(idx));
    const hasA = pairp(args);
    const a = (al_truthy(hasA) ? head(args) : null);
    const selfId = (
      al_truthy(blkEdgeP)
        ? (al_truthy(hasA) ? (al_eq(xaAirVOpTag(a), sym("var")) && al_equal(xaAirVOpArg1(a), pn)) : null)
        : null
    );
    const oldL = (nplen.get(k) ?? null);
    const newL = (al_truthy(selfId) ? oldL : (al_equal(pty, "val") ? xaAirIpaLrLenMeet(oldL, (al_truthy(hasA) ? xaAirIpaLrValLen(a, lm) : sym("bot"))) : sym("bot")));
    const lChg = al_bool((!(al_equal(oldL, newL))));
    const oldR = (nprng.get(k) ?? null);
    const newR = (al_truthy(selfId) ? oldR : ((al_equal(pty, "val") && (al_truthy(blkEdgeP) || al_truthy(xaAirVHasFactP(pfs, "fix")))) ? xaAirIpaLrRngJoin(oldR, (al_truthy(hasA) ? xaAirIpaLrValRng(a, vrm) : sym("top")), widenP) : sym("top")));
    const rChg = al_bool((!(al_equal(oldR, newR))));
    return xaAirIpaLrMergeCall(tgt, blkEdgeP, (al_truthy(hasA) ? tail(args) : null), tail(ps), al_wrap((idx + 1n)), lm, vrm, (al_truthy(lChg) ? mapPut(nplen, k, newL) : nplen), (al_truthy(rChg) ? mapPut(nprng, k, newR) : nprng), widenP, (al_truthy(chg) ? chg : (al_truthy(lChg) ? lChg : rChg)));
  }
}

/**
 * Merge call arguments into candidate `tgt` and, for a W13-C worker symbol, its checked fallback partner so any
 * later `xa-air-wproof-l-check` demotion cannot invalidate inferred `(len-is K)` or `(range lo hi)` facts.
 */
export function xaAirIpaLrMergeSite(tgt: unknown, args: unknown, cands: unknown, lm: unknown, vrm: unknown, nplen: unknown, nprng: unknown, widenP: unknown, chg: unknown): unknown {
  const cfn = (cands.get(tgt) ?? null);
  const mr1 = (
    (cfn === null)
      ? [nplen, nprng, chg]
      : xaAirIpaLrMergeCall(tgt, null, args, xaAirFnParams(cfn), 0n, lm, vrm, nplen, nprng, widenP, chg)
  );
  const pt = xaAirWproofPartner(tgt);
  const pfn = ((pt === null) ? null : (cands.get(pt) ?? null));
  if ((pfn === null)) {
    return mr1;
  } else {
    return xaAirIpaLrMergeCall(pt, null, args, xaAirFnParams(pfn), 0n, lm, vrm, nth(0n, mr1), nth(1n, mr1), widenP, nth(2n, mr1));
  }
}

/** Transfer instructions in one AIR-L block for `(len-is K)` + `(range lo hi)` IPA. */
// local
function xaAirIpaLrInsts(insts: unknown, i: bigint, n: bigint, valtbl: unknown, cands: unknown, lpres: unknown, rlenM: unknown, rrngM: unknown, lm: unknown, rm: unknown, vrm: unknown, vbitsM: unknown, addkM: unknown, cmpM: unknown, nplen: unknown, nprng: unknown, widenP: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [lm, rm, vrm, vbitsM, addkM, cmpM, nplen, nprng, chg];
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const dsts = xaAirInstDsts(ins);
    const one = (pairp(dsts) && al_bool((tail(dsts) === null)));
    const d0 = (al_truthy(one) ? xaAirVDstName(head(dsts)) : null);
    const isCall = (
      (al_equal(op, "call") || al_equal(op, "call.u")) &&
      (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-sym")))
    );
    const tgt = (al_truthy(isCall) ? al_str(xaAirVOpArg1(head(args))) : null);
    const cfn = ((tgt === null) ? null : (cands.get(tgt) ?? null));
    const mr = (
      (tgt === null)
        ? [nplen, nprng, chg]
        : xaAirIpaLrMergeSite(tgt, tail(args), cands, lm, vrm, nplen, nprng, widenP, chg)
    );
    const lm1 = ((!al_truthy(one)) ? lm : ((al_equal(op, "call.rt") && pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-sym"))) ? (() => {
      const rtn = al_str(xaAirVOpArg1(head(args)));
      if ((al_truthy(xaAirIpaLrMakeRtP(rtn)) && pairp(tail(args)))) {
        const nr = xaAirIpaLrValRng(nth(1n, args), vrm);
        if ((pairp(nr) &&
          (!(head(nr) === null)) &&
          (!(tail(nr) === null)) &&
          (head(nr) === tail(nr)) &&
          (head(nr) >= 0n) &&
          (head(nr) <= 1048576n))) {
          return mapPut(lm, d0, cons(sym("len"), head(nr)));
        } else {
          return lm;
        }
      } else if ((al_truthy(xaAirIpaLrSetRtP(rtn)) && pairp(tail(args)))) {
        const lv = xaAirIpaLrValLen(nth(1n, args), lm);
        if ((al_eq(lv, sym("top")) || (pairp(lv) && al_eq(head(lv), sym("len"))))) {
          return mapPut(lm, d0, lv);
        } else {
          return lm;
        }
      } else {
        return lm;
      }
    })() : ((al_equal(op, "h.refine") && pairp(args)) ? (() => {
      const lv = xaAirIpaLrValLen(head(args), lm);
      if ((al_eq(lv, sym("top")) || (pairp(lv) && al_eq(head(lv), sym("len"))))) {
        return mapPut(lm, d0, lv);
      } else {
        return lm;
      }
    })() : (((!(tgt === null)) && lpres.has(tgt) && pairp(tail(args))) ? (() => {
      const lv = xaAirIpaLrValLen(nth(1n, args), lm);
      if ((al_eq(lv, sym("top")) || (pairp(lv) && al_eq(head(lv), sym("len"))))) {
        return mapPut(lm, d0, lv);
      } else {
        return lm;
      }
    })() : ((!(cfn === null)) ? (() => {
      const rl = (rlenM.get(tgt) ?? null);
      if (((rl === null) || al_eq(rl, sym("top")))) {
        return mapPut(lm, d0, sym("top"));
      } else if ((pairp(rl) && al_eq(head(rl), sym("len")))) {
        return mapPut(lm, d0, rl);
      } else {
        return lm;
      }
    })() : lm)))));
    const vrm1 = ((!al_truthy(one)) ? vrm : ((al_equal(op, "h.const") && pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-i"))) ? (() => {
      const k = xaAirVOpArg1(head(args));
      if ((numberp(k) && (!f64p(k)) && (k >= -1152921504606846976n) && (k <= 1152921504606846975n))) {
        return mapPut(vrm, d0, cons(k, k));
      } else {
        return vrm;
      }
    })() : ((al_equal(op, "l.fix.word") && pairp(args)) ? (() => {
      const ir = xaAirIpaLrI64Rng(head(args), rm, addkM);
      if (al_eq(ir, sym("bot"))) {
        return mapPut(vrm, d0, sym("bot"));
      } else if (pairp(ir)) {
        const lo = ((head(ir) === null) ? null : xaAirDpSarExact(head(ir), 3n));
        const hi = ((tail(ir) === null) ? null : xaAirDpSarExact(tail(ir), 3n));
        const lo1 = (
          ((!(lo === null)) && (lo >= -1152921504606846976n) && (lo <= 1152921504606846975n))
            ? lo
            : null
        );
        const hi1 = (
          ((!(hi === null)) && (hi >= -1152921504606846976n) && (hi <= 1152921504606846975n))
            ? hi
            : null
        );
        if (al_truthy(xaAirIpaLrRngOkP(lo1, hi1))) {
          return mapPut(vrm, d0, cons(lo1, hi1));
        } else {
          return vrm;
        }
      } else {
        return vrm;
      }
    })() : ((al_equal(op, "h.refine") && pairp(args)) ? (() => {
      const vr = xaAirIpaLrValRng(head(args), vrm);
      if ((al_eq(vr, sym("bot")) || pairp(vr))) {
        return mapPut(vrm, d0, vr);
      } else {
        return vrm;
      }
    })() : ((al_equal(op, "l.select") && pairp(args) && pairp(tail(args)) && pairp(tail(tail(args)))) ? (() => {
      const vr = xaAirIpaLrRngJoin(xaAirIpaLrValRng(nth(1n, args), vrm), xaAirIpaLrValRng(nth(2n, args), vrm), null);
      if ((al_eq(vr, sym("bot")) || pairp(vr))) {
        return mapPut(vrm, d0, vr);
      } else {
        return vrm;
      }
    })() : ((!(cfn === null)) ? (() => {
      const rr = (rrngM.get(tgt) ?? null);
      if (((rr === null) || al_eq(rr, sym("bot")))) {
        return mapPut(vrm, d0, sym("bot"));
      } else if (pairp(rr)) {
        return mapPut(vrm, d0, rr);
      } else {
        return vrm;
      }
    })() : vrm))))));
    const vbits1 = (
      (al_truthy(one) &&
        al_equal(op, "l.val.bits") &&
        pairp(args) &&
        al_eq(xaAirVOpTag(head(args)), sym("var")) &&
        al_truthy(xaAirVHasFactP(xaAirVValFacts(xaAirVOpArg1(head(args)), valtbl), "fix")))
        ? mapPut(vbitsM, d0, xaAirVOpArg1(head(args)))
        : vbitsM
    );
    const addk1 = (
      (al_truthy(one) &&
        (al_equal(op, "l.add") || al_equal(op, "l.sub")) &&
        pairp(args) &&
        pairp(tail(args)))
        ? (() => {
          const a0 = nth(0n, args);
          const a1 = nth(1n, args);
          if ((al_eq(xaAirVOpTag(a0), sym("var")) &&
            al_eq(xaAirVOpTag(a1), sym("imm-i")) &&
            numberp(xaAirVOpArg1(a1)) &&
            (!f64p(xaAirVOpArg1(a1))))) {
            const k = xaAirVOpArg1(a1);
            return mapPut(addkM, d0, cons(xaAirVOpArg1(a0), (al_equal(op, "l.add") ? k : (0n - k))));
          } else if ((al_equal(op, "l.add") &&
            al_eq(xaAirVOpTag(a1), sym("var")) &&
            al_eq(xaAirVOpTag(a0), sym("imm-i")) &&
            numberp(xaAirVOpArg1(a0)) &&
            (!f64p(xaAirVOpArg1(a0))))) {
            return mapPut(addkM, d0, cons(xaAirVOpArg1(a1), xaAirVOpArg1(a0)));
          } else {
            return addkM;
          }
        })()
        : addkM
    );
    const rm1 = ((!al_truthy(one)) ? rm : ((al_equal(op, "l.val.bits") && pairp(args)) ? (() => {
      const vr = xaAirIpaLrValRng(head(args), vrm1);
      if (al_eq(vr, sym("bot"))) {
        return mapPut(rm, d0, sym("bot"));
      } else if (pairp(vr)) {
        const lo = ((head(vr) === null) ? null : (head(vr) * 8n));
        const hi = ((tail(vr) === null) ? null : (tail(vr) * 8n));
        if (al_truthy(xaAirIpaLrRngOkP(lo, hi))) {
          return mapPut(rm, d0, cons(lo, hi));
        } else {
          return rm;
        }
      } else {
        return rm;
      }
    })() : xaAirIpaLrI64Op(d0, op, args, valtbl, lm1, rm, addkM)));
    const cmp1 = (
      (al_truthy(one) &&
        pairp(args) &&
        pairp(tail(args)) &&
        (al_equal(op, "l.lt") ||
          al_equal(op, "l.le") ||
          al_equal(op, "l.gt") ||
          al_equal(op, "l.ge") ||
          al_equal(op, "l.eq") ||
          al_equal(op, "l.ne")))
        ? mapPut(cmpM, d0, [op, nth(0n, args), nth(1n, args)])
        : cmpM
    );
    return xaAirIpaLrInsts(insts, al_wrap((i + 1n)), n, valtbl, cands, lpres, rlenM, rrngM, lm1, rm1, vrm1, vbits1, addk1, cmp1, nth(0n, mr), nth(1n, mr), widenP, nth(2n, mr));
  }
}

/** Interval transfer for one `i64`-producing AIR-L instruction (load len, bitops, shifts, add/sub, sext/zext, select). */
// local
function xaAirIpaLrI64Op(d0: unknown, op: unknown, args: unknown, valtbl: unknown, lm1: unknown, rm: unknown, addkM: unknown): unknown {
  if ((al_equal(op, "l.load") &&
    (xaListLen(args) === 3n) &&
    al_eq(xaAirVOpTag(nth(0n, args)), sym("imm-type")) &&
    al_equal(al_str(xaAirVOpArg1(nth(0n, args))), "i64") &&
    al_eq(xaAirVOpTag(nth(2n, args)), sym("imm-i")))) {
    const off = xaAirVOpArg1(nth(2n, args));
    if ((off === 3n)) {
      const lv = xaAirIpaLrValLen(nth(1n, args), lm1);
      if (al_eq(lv, sym("top"))) {
        return mapPut(rm, d0, sym("bot"));
      } else if ((pairp(lv) && al_eq(head(lv), sym("len")))) {
        return mapPut(rm, d0, cons(tail(lv), tail(lv)));
      } else if (al_truthy(xaAirOptLicmVecLenArgsP(args, valtbl))) {
        return mapPut(rm, d0, cons(0n, 1152921504606846975n));
      } else {
        return rm;
      }
    } else if (((off === 6n) && al_truthy(xaAirOptLicmVecLenArgsP(args, valtbl)))) {
      return mapPut(rm, d0, cons(0n, 1152921504606846975n));
    } else {
      return rm;
    }
  } else if ((al_equal(op, "l.ctz") || al_equal(op, "l.clz") || al_equal(op, "l.popcnt"))) {
    return mapPut(rm, d0, cons(0n, 64n));
  } else if ((al_equal(op, "l.sext") || al_equal(op, "l.zext"))) {
    const s = ((pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type"))) ? nth(1n, args) : head(args));
    const sty = ((s === null) ? "" : al_str(xaAirVOpType(s, valtbl)));
    const sp = al_equal(op, "l.sext");
    if (((!al_truthy(sp)) && al_equal(sty, "b1"))) {
      return mapPut(rm, d0, cons(0n, 1n));
    } else if (al_equal(sty, "i8")) {
      return mapPut(rm, d0, (al_truthy(sp) ? cons(-128n, 127n) : cons(0n, 255n)));
    } else if (al_equal(sty, "i16")) {
      return mapPut(rm, d0, (al_truthy(sp) ? cons(-32768n, 32767n) : cons(0n, 65535n)));
    } else if (al_equal(sty, "i32")) {
      return mapPut(rm, d0, (al_truthy(sp) ? cons(-2147483648n, 2147483647n) : cons(0n, 4294967295n)));
    } else {
      return rm;
    }
  } else if ((al_equal(op, "l.and") && pairp(args) && pairp(tail(args)))) {
    const a0 = nth(0n, args);
    const a1 = nth(1n, args);
    const r0 = xaAirIpaLrI64Rng(a0, rm, addkM);
    const r1 = xaAirIpaLrI64Rng(a1, rm, addkM);
    const k = ((al_eq(xaAirVOpTag(a1), sym("imm-i")) &&
      al_truthy(xaAirOptKbWordP(xaAirVOpArg1(a1))) &&
      (xaAirVOpArg1(a1) >= 0n)) ? xaAirVOpArg1(a1) : ((al_eq(xaAirVOpTag(a0), sym("imm-i")) &&
      al_truthy(xaAirOptKbWordP(xaAirVOpArg1(a0))) &&
      (xaAirVOpArg1(a0) >= 0n)) ? xaAirVOpArg1(a0) : null));
    const nn0 = (pairp(r0) && (al_bool((!(head(r0) === null))) && al_bool((head(r0) >= 0n))));
    const nn1 = (pairp(r1) && (al_bool((!(head(r1) === null))) && al_bool((head(r1) >= 0n))));
    const nhi = (((!(k === null)) && al_truthy(nn0) && (!(tail(r0) === null))) ? ((tail(r0) < k) ? tail(r0) : k) : (((!(k === null)) && al_truthy(nn1) && (!(tail(r1) === null))) ? ((tail(r1) < k) ? tail(r1) : k) : ((!(k === null)) ? k : ((al_truthy(nn0) && (!(tail(r0) === null))) ? tail(r0) : ((al_truthy(nn1) && (!(tail(r1) === null))) ? tail(r1) : null)))));
    if (((!(nhi === null)) || al_truthy(nn0) || al_truthy(nn1))) {
      return mapPut(rm, d0, cons(0n, nhi));
    } else {
      return rm;
    }
  } else if ((al_equal(op, "l.sar") &&
    pairp(args) &&
    pairp(tail(args)) &&
    al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i")) &&
    al_truthy(xaAirOptKbWordP(xaAirVOpArg1(nth(1n, args)))))) {
    const ra = xaAirIpaLrI64Rng(nth(0n, args), rm, addkM);
    const k = xaAirOptKbShcount(xaAirVOpArg1(nth(1n, args)));
    if (al_eq(ra, sym("bot"))) {
      return mapPut(rm, d0, sym("bot"));
    } else if (pairp(ra)) {
      const lo0 = ((head(ra) === null) ? null : xaAirDpSarExact(head(ra), k));
      const hi0 = ((tail(ra) === null) ? null : xaAirDpSarExact(tail(ra), k));
      if (al_truthy(xaAirIpaLrRngOkP(lo0, hi0))) {
        return mapPut(rm, d0, cons(lo0, hi0));
      } else {
        return rm;
      }
    } else {
      return rm;
    }
  } else if ((al_equal(op, "l.shl") &&
    pairp(args) &&
    pairp(tail(args)) &&
    al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i")) &&
    (xaAirVOpArg1(nth(1n, args)) === 3n))) {
    const ra = xaAirIpaLrI64Rng(nth(0n, args), rm, addkM);
    if (al_eq(ra, sym("bot"))) {
      return mapPut(rm, d0, sym("bot"));
    } else if ((pairp(ra) && (!(head(ra) === null)) && (!(tail(ra) === null)))) {
      const lo0 = (head(ra) * 8n);
      const hi0 = (tail(ra) * 8n);
      if (((lo0 >= -9223372036854775808n) && (hi0 <= 9223372036854775807n))) {
        return mapPut(rm, d0, cons(lo0, hi0));
      } else {
        return rm;
      }
    } else {
      return rm;
    }
  } else if (((al_equal(op, "l.add") || al_equal(op, "l.sub")) && pairp(args) && pairp(tail(args)))) {
    const ra = xaAirIpaLrI64Rng(nth(0n, args), rm, addkM);
    const rb = xaAirIpaLrI64Rng(nth(1n, args), rm, addkM);
    if ((al_eq(ra, sym("bot")) || al_eq(rb, sym("bot")))) {
      return mapPut(rm, d0, sym("bot"));
    } else if ((pairp(ra) &&
      pairp(rb) &&
      (!(head(ra) === null)) &&
      (!(tail(ra) === null)) &&
      (!(head(rb) === null)) &&
      (!(tail(rb) === null)))) {
      const subP = al_equal(op, "l.sub");
      const lo0 = (al_truthy(subP) ? (head(ra) - tail(rb)) : (head(ra) + head(rb)));
      const hi0 = (al_truthy(subP) ? (tail(ra) - head(rb)) : (tail(ra) + tail(rb)));
      if (((lo0 >= -9223372036854775808n) && (hi0 <= 9223372036854775807n))) {
        return mapPut(rm, d0, cons(lo0, hi0));
      } else {
        return rm;
      }
    } else {
      return rm;
    }
  } else if ((al_equal(op, "l.select") && pairp(args) && pairp(tail(args)) && pairp(tail(tail(args))))) {
    const r = xaAirIpaLrRngJoin(xaAirIpaLrI64Rng(nth(1n, args), rm, addkM), xaAirIpaLrI64Rng(nth(2n, args), rm, addkM), null);
    if ((al_eq(r, sym("bot")) || pairp(r))) {
      return mapPut(rm, d0, r);
    } else {
      return rm;
    }
  } else {
    return rm;
  }
}

/**
 * Merge outgoing edge args into block-entry maps `(nplen nprng blen brng)` and per-block predecessor state `pred-st`.
 * Back-edges to block 0 (entry-block loop headers!) merge into `nplen`/`nprng` so entry params soundly include loop values.
 */
// local
function xaAirIpaLrPushEdge(nm: unknown, tref: unknown, blkidx: unknown, blks: unknown, lm: unknown, rm: unknown, vrm: unknown, vbitsM: unknown, addkM: unknown, nplen: unknown, nprng: unknown, blen: unknown, brng: unknown, predSt: unknown, widenP: unknown, chg: unknown): unknown {
  const tbn = al_str(xaAirVOpArg1(tref));
  const tbi = (blkidx.get(tbn) ?? null);
  const targs = nth(2n, tref);
  if ((tbi === null)) {
    return [nplen, nprng, blen, brng, predSt, chg];
  } else if ((tbi === 0n)) {
    const bps = xaAirBlkParams(al_vec_ref(blks, 0n));
    const mr = xaAirIpaLrMergeCall(nm, true, targs, bps, 0n, lm, vrm, nplen, nprng, widenP, chg);
    return [nth(0n, mr), nth(1n, mr), blen, brng, mapPut(predSt, 0n, sym("multi")), nth(2n, mr)];
  } else {
    const tblk = al_vec_ref(blks, tbi);
    const bps = xaAirBlkParams(tblk);
    const mr = (
      al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(tblk), "handler"))
        ? [blen, brng, chg]
        : xaAirIpaLrMergeCall((nm + ":" + tbn), true, targs, bps, 0n, lm, vrm, blen, brng, widenP, chg)
    );
    const ps1 = (() => {
      const old = (predSt.get(tbi) ?? null);
      if ((old === null)) {
        return mapPut(predSt, tbi, [lm, rm, vrm, vbitsM, addkM]);
      } else {
        return mapPut(predSt, tbi, sym("multi"));
      }
    })();
    return [nplen, nprng, nth(0n, mr), nth(1n, mr), ps1, nth(2n, mr)];
  }
}

/** Push all switch target edges in `ops` into `(nplen nprng blen brng pred-st chg)`. */
// local
function xaAirIpaLrPushSw(nm: unknown, ops: unknown, blkidx: unknown, blks: unknown, lm: unknown, rm: unknown, vrm: unknown, vbitsM: unknown, addkM: unknown, nplen: unknown, nprng: unknown, blen: unknown, brng: unknown, predSt: unknown, widenP: unknown, chg: unknown): unknown {
  if ((ops === null)) {
    return [nplen, nprng, blen, brng, predSt, chg];
  } else {
    const op = head(ops);
    const tg = xaAirVOpTag(op);
    if (al_eq(tg, sym("blk-ref"))) {
      const e = xaAirIpaLrPushEdge(nm, op, blkidx, blks, lm, rm, vrm, vbitsM, addkM, nplen, nprng, blen, brng, predSt, widenP, chg);
      return xaAirIpaLrPushSw(nm, tail(ops), blkidx, blks, lm, rm, vrm, vbitsM, addkM, nth(0n, e), nth(1n, e), nth(2n, e), nth(3n, e), nth(4n, e), widenP, nth(5n, e));
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirIpaLrPushSw(nm, cons(nth(2n, op), tail(ops)), blkidx, blks, lm, rm, vrm, vbitsM, addkM, nplen, nprng, blen, brng, predSt, widenP, chg);
    } else {
      return xaAirIpaLrPushSw(nm, tail(ops), blkidx, blks, lm, rm, vrm, vbitsM, addkM, nplen, nprng, blen, brng, predSt, widenP, chg);
    }
  }
}

/** Mark any target block `tbi` with `rpo-pos(b) >= rpo-pos(tbi)` as a back-edge target in `be-m`. */
// local
function xaAirIpaLrBeOps(ops: unknown, bPos: bigint, blkidx: unknown, rpoPos: unknown, beM: unknown): unknown {
  if ((ops === null)) {
    return beM;
  } else {
    const op = head(ops);
    const tg = xaAirVOpTag(op);
    if (al_eq(tg, sym("blk-ref"))) {
      const tbi = (blkidx.get(al_str(xaAirVOpArg1(op))) ?? null);
      const tpos = ((tbi === null) ? null : (rpoPos.get(tbi) ?? null));
      return xaAirIpaLrBeOps(tail(ops), bPos, blkidx, rpoPos, (((!(tpos === null)) && (bPos >= tpos)) ? mapPut(beM, tbi, true) : beM));
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirIpaLrBeOps(cons(nth(2n, op), tail(ops)), bPos, blkidx, rpoPos, beM);
    } else {
      return xaAirIpaLrBeOps(tail(ops), bPos, blkidx, rpoPos, beM);
    }
  }
}

/** Collect exact set of back-edge target block IDs in `blks` from RPO numbering (never trusting `loop-header` attrs). */
// local
function xaAirIpaLrBeScan(rpo: unknown, blks: unknown, blkidx: unknown, rpoPos: unknown, beM: unknown): unknown {
  if ((rpo === null)) {
    return beM;
  } else {
    const b = head(rpo);
    const tm = xaAirBlkTerm(al_vec_ref(blks, b));
    const bpos = (rpoPos.get(b) ?? null);
    return xaAirIpaLrBeScan(tail(rpo), blks, blkidx, rpoPos, (
      ((tm === null) || (bpos === null))
        ? beM
        : xaAirIpaLrBeOps(xaAirTermArgs(tm), bpos, blkidx, rpoPos, beM)
    ));
  }
}

/**
 * Transfer one AIR-L function in RPO during one IPA round (inheriting strict-dominator exit state at joins).
 * `pi = (rpo idom be-m inst-tgts)`; back-edge targets load frozen `blen`/`brng`, and handler/`inst-tgts` blocks stay top/bot.
 */
// local
function xaAirIpaLrFnRpo(fn: unknown, rpo: unknown, pi: unknown, cands: unknown, lpres: unknown, plen: unknown, rlen: unknown, blen: unknown, prng: unknown, brng: unknown, rrng: unknown, predSt: unknown, exitSt: unknown, nplen: unknown, nrlen: unknown, nblen: unknown, nprng: unknown, nbrng: unknown, nrrng: unknown, widenP: unknown, chg: unknown): unknown {
  if ((rpo === null)) {
    return [nplen, nrlen, nblen, nprng, nbrng, nrrng, chg];
  } else {
    const b = head(rpo);
    const nm = al_str(xaAirFnName(fn));
    const blks = xaAirFnBlocks(fn);
    const blk = al_vec_ref(blks, b);
    const blkidx = xaAirFnBlkidx(fn);
    const idom = nth(1n, pi);
    const beM = nth(2n, pi);
    const instTgts = nth(3n, pi);
    const bn = al_str(xaAirBlkName(blk));
    const pst0 = (predSt.get(b) ?? null);
    const isBe = al_bool(beM.has(b));
    const isHnd = al_or(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler"), () => al_bool(instTgts.has(bn)));
    const pst = (al_truthy(isHnd) ? null : (((!al_truthy(isBe)) && pairp(pst0)) ? pst0 : ((b > 0n) ? (() => {
      const d = (idom.get(b) ?? null);
      if ((d === null)) {
        return null;
      } else {
        return (exitSt.get(d) ?? null);
      }
    })() : null)));
    const lm0 = (pairp(pst) ? nth(0n, pst) : new Map());
    const rm0 = (pairp(pst) ? nth(1n, pst) : new Map());
    const vrm0 = (pairp(pst) ? nth(2n, pst) : new Map());
    const vb0 = (pairp(pst) ? nth(3n, pst) : new Map());
    const ak0 = (pairp(pst) ? nth(4n, pst) : new Map());
    const bpr = ((b === 0n) ? xaAirIpaLrLoadEntry(nm, (al_bool(cands.has(nm)) && al_bool((!al_truthy(isHnd)))), xaAirBlkParams(blk), 0n, plen, prng, lm0, vrm0) : (al_truthy(isBe) ? xaAirIpaLrLoadBp((nm + ":" + (bn + ":")), isHnd, xaAirBlkParams(blk), 0n, blen, brng, lm0, vrm0) : xaAirIpaLrLoadBp((nm + ":" + (bn + ":")), isHnd, xaAirBlkParams(blk), 0n, nblen, nbrng, lm0, vrm0)));
    const insts = xaAirBlkInsts(blk);
    const ir = xaAirIpaLrInsts(insts, 0n, al_len(insts), xaAirFnValtbl(fn), cands, lpres, rlen, rrng, head(bpr), rm0, tail(bpr), vb0, ak0, new Map(), nplen, nprng, widenP, chg);
    const lm1 = nth(0n, ir);
    const rm1 = nth(1n, ir);
    const vrm1 = nth(2n, ir);
    const vb1 = nth(3n, ir);
    const ak1 = nth(4n, ir);
    const cm1 = nth(5n, ir);
    const np1 = nth(6n, ir);
    const npr1 = nth(7n, ir);
    const ch1 = nth(8n, ir);
    const ex1 = mapPut(exitSt, b, [lm1, rm1, vrm1, vb1, ak1]);
    const tm = xaAirBlkTerm(blk);
    const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
    const targs = ((tm === null) ? null : xaAirTermArgs(tm));
    if ((al_equal(top, "br") && pairp(targs) && pairp(tail(targs)) && pairp(tail(tail(targs))))) {
      const cop = nth(0n, targs);
      const ci = (al_eq(xaAirVOpTag(cop), sym("var")) ? (cm1.get(xaAirVOpArg1(cop)) ?? null) : null);
      const pt = xaAirIpaLrSyncVrm(ci, xaAirIpaLrEdgeRm(ci, true, rm1, ak1), vb1, vrm1);
      const pf = xaAirIpaLrSyncVrm(ci, xaAirIpaLrEdgeRm(ci, null, rm1, ak1), vb1, vrm1);
      const e1 = xaAirIpaLrPushEdge(nm, nth(1n, targs), blkidx, blks, lm1, head(pt), tail(pt), vb1, ak1, np1, npr1, nblen, nbrng, predSt, widenP, ch1);
      const e2 = xaAirIpaLrPushEdge(nm, nth(2n, targs), blkidx, blks, lm1, head(pf), tail(pf), vb1, ak1, nth(0n, e1), nth(1n, e1), nth(2n, e1), nth(3n, e1), nth(4n, e1), widenP, nth(5n, e1));
      return xaAirIpaLrFnRpo(fn, tail(rpo), pi, cands, lpres, plen, rlen, blen, prng, brng, rrng, nth(4n, e2), ex1, nth(0n, e2), nrlen, nth(2n, e2), nth(1n, e2), nth(3n, e2), nrrng, widenP, nth(5n, e2));
    } else if ((al_equal(top, "jump") && pairp(targs))) {
      const e1 = xaAirIpaLrPushEdge(nm, head(targs), blkidx, blks, lm1, rm1, vrm1, vb1, ak1, np1, npr1, nblen, nbrng, predSt, widenP, ch1);
      return xaAirIpaLrFnRpo(fn, tail(rpo), pi, cands, lpres, plen, rlen, blen, prng, brng, rrng, nth(4n, e1), ex1, nth(0n, e1), nrlen, nth(2n, e1), nth(1n, e1), nth(3n, e1), nrrng, widenP, nth(5n, e1));
    } else if (al_equal(top, "switch")) {
      const e1 = xaAirIpaLrPushSw(nm, targs, blkidx, blks, lm1, rm1, vrm1, vb1, ak1, np1, npr1, nblen, nbrng, predSt, widenP, ch1);
      return xaAirIpaLrFnRpo(fn, tail(rpo), pi, cands, lpres, plen, rlen, blen, prng, brng, rrng, nth(4n, e1), ex1, nth(0n, e1), nrlen, nth(2n, e1), nth(1n, e1), nth(3n, e1), nrrng, widenP, nth(5n, e1));
    } else if (((al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) &&
      pairp(targs) &&
      al_eq(xaAirVOpTag(head(targs)), sym("imm-sym")))) {
      const tgt = al_str(xaAirVOpArg1(head(targs)));
      const cfn = (cands.get(tgt) ?? null);
      const mr = xaAirIpaLrMergeSite(tgt, tail(targs), cands, lm1, vrm1, np1, npr1, widenP, ch1);
      const oldRl = (nrlen.get(nm) ?? null);
      const newRl = (
        cands.has(nm)
          ? xaAirIpaLrLenMeet(oldRl, ((cfn === null) ? sym("bot") : (rlen.get(tgt) ?? null)))
          : sym("bot")
      );
      const rlChg = (al_bool(cands.has(nm)) && al_bool((!(al_equal(oldRl, newRl)))));
      const oldRr = (nrrng.get(nm) ?? null);
      const trr = (
        (cfn === null)
          ? sym("top")
          : (() => {
            const v = (rrng.get(tgt) ?? null);
            if ((v === null)) {
              return sym("bot");
            } else {
              return v;
            }
          })()
      );
      const newRr = (cands.has(nm) ? xaAirIpaLrRngJoin(oldRr, trr, widenP) : sym("top"));
      const rrChg = (al_bool(cands.has(nm)) && al_bool((!(al_equal(oldRr, newRr)))));
      return xaAirIpaLrFnRpo(fn, tail(rpo), pi, cands, lpres, plen, rlen, blen, prng, brng, rrng, predSt, ex1, nth(0n, mr), (al_truthy(rlChg) ? mapPut(nrlen, nm, newRl) : nrlen), nblen, nth(1n, mr), nbrng, (al_truthy(rrChg) ? mapPut(nrrng, nm, newRr) : nrrng), widenP, al_or(nth(2n, mr), () => (al_truthy(rlChg) ? rlChg : rrChg)));
    } else if (al_equal(top, "ret")) {
      const oldRl = (nrlen.get(nm) ?? null);
      const retL = ((pairp(targs) && (tail(targs) === null)) ? xaAirIpaLrValLen(head(targs), lm1) : sym("bot"));
      const newRl = (cands.has(nm) ? xaAirIpaLrLenMeet(oldRl, retL) : sym("bot"));
      const rlChg = (al_bool(cands.has(nm)) && al_bool((!(al_equal(oldRl, newRl)))));
      const oldRr = (nrrng.get(nm) ?? null);
      const retR = ((pairp(targs) && (tail(targs) === null)) ? xaAirIpaLrValRng(head(targs), vrm1) : sym("top"));
      const newRr = (cands.has(nm) ? xaAirIpaLrRngJoin(oldRr, retR, widenP) : sym("top"));
      const rrChg = (al_bool(cands.has(nm)) && al_bool((!(al_equal(oldRr, newRr)))));
      return xaAirIpaLrFnRpo(fn, tail(rpo), pi, cands, lpres, plen, rlen, blen, prng, brng, rrng, predSt, ex1, np1, (al_truthy(rlChg) ? mapPut(nrlen, nm, newRl) : nrlen), nblen, npr1, nbrng, (al_truthy(rrChg) ? mapPut(nrrng, nm, newRr) : nrrng), widenP, (al_truthy(ch1) ? ch1 : (al_truthy(rlChg) ? rlChg : rrChg)));
    } else {
      const oldRl = (nrlen.get(nm) ?? null);
      const badR = (
        al_bool(cands.has(nm)) &&
        al_bool((!(al_equal(top, "trap") || al_equal(top, "unreachable") || al_equal(top, ""))))
      );
      const rlChg = (al_truthy(badR) ? al_bool((!(al_eq(oldRl, sym("bot"))))) : null);
      const oldRr = (nrrng.get(nm) ?? null);
      const rrChg = (al_truthy(badR) ? al_bool((!(al_eq(oldRr, sym("top"))))) : null);
      return xaAirIpaLrFnRpo(fn, tail(rpo), pi, cands, lpres, plen, rlen, blen, prng, brng, rrng, predSt, ex1, np1, (al_truthy(rlChg) ? mapPut(nrlen, nm, sym("bot")) : nrlen), nblen, npr1, nbrng, (al_truthy(rrChg) ? mapPut(nrrng, nm, sym("top")) : nrrng), widenP, (al_truthy(ch1) ? ch1 : (al_truthy(rlChg) ? rlChg : rrChg)));
    }
  }
}

/**
 * Build map `fn-name -> (list rpo idom be-m inst-tgts)` once before the AIR-L IPA fixpoint loop.
 * Functions with non-handler `h.case` targets include all body-referenced blocks in `rpo` with empty conservative `idom`.
 * Compute `(fn-name . (list rpo idom be-m inst-tgts))` for one function (pure, order-independent).
 */
// local
function xaAirIpaLrPriOne(fn: unknown): unknown {
  const blks = xaAirFnBlocks(fn);
  const nb = al_len(blks);
  const blkidx = xaAirFnBlkidx(fn);
  if ((nb === 0n)) {
    return null;
  } else {
    const it = xaAirDbpInstTgtsBlks(blks, 0n, nb, new Map());
    const hasIt = al_bool((al_len(it) > 0n));
    const nm = al_str(xaAirFnName(fn));
    if ((nb === 1n)) {
      const rpo = [0n];
      const rpos = mapPut(new Map(), 0n, 0n);
      return cons(nm, [rpo, mapPut(new Map(), 0n, 0n), xaAirIpaLrBeScan(rpo, blks, blkidx, rpos, new Map()), it]);
    } else if ((al_truthy(hasIt) && (!(al_truthy(xaAirOptHasHandlerP(blks, 0n, nb)))))) {
      const rpo = head(xaAirOptBlksRpoOpt(blks, blkidx, true));
      const rpos = xaAirOptBuildRpoNum(rpo, 0n, new Map());
      return cons(nm, [rpo, new Map(), xaAirIpaLrBeScan(rpo, blks, blkidx, rpos, new Map()), it]);
    } else {
      const pri = xaAirOptBlksPri(blks, blkidx);
      const rpo = nth(1n, pri);
      const rpos = xaAirOptBuildRpoNum(rpo, 0n, new Map());
      return cons(nm, [rpo, nth(2n, pri), xaAirIpaLrBeScan(rpo, blks, blkidx, rpos, new Map()), it]);
    }
  }
}

// local
function xaAirIpaLrPrisPut(v: readonly unknown[], i: bigint, n: bigint, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const p = al_vec_ref(v, i);
    return xaAirIpaLrPrisPut(v, al_wrap((i + 1n)), n, ((p === null) ? acc : mapPut(acc, head(p), tail(p))));
  }
}

export function xaAirIpaLrPris(fns: unknown, acc: unknown): unknown {
  if (((al_len(acc) === 0n) && (xaListLen(fns) >= 8n))) {
    const rv = pmapVec(xaAirIpaLrPriOne, xaAirListToVec(fns));
    return xaAirIpaLrPrisPut(rv, 0n, al_len(rv), new Map());
  } else if ((fns === null)) {
    return acc;
  } else {
    const p = xaAirIpaLrPriOne(head(fns));
    return xaAirIpaLrPris(tail(fns), ((p === null) ? acc : mapPut(acc, head(p), tail(p))));
  }
}

/** True when no function name in `fns` contains `:` (guarantees first-`:` prefix slicing in `xa-air-ipa-lr-slice-by-fn` is injective). */
// local
function xaAirIpaLrNoColonFnsP(fns: unknown): boolean {
  if ((fns === null)) {
    return true;
  } else if ((stringFind(al_str(xaAirFnName(head(fns))), ":", 0n) >= 0n)) {
    return null;
  } else {
    return xaAirIpaLrNoColonFnsP(tail(fns));
  }
}

/**
 * Group `nm:bn:idx -> v` entries of `bm` by function-name prefix `nm` (before first `:`) in O(|bm|) once per round,
 * so each parallel `xa-air-ipa-lr-round-one` worker receives its exact seeded `nblen`/`nbrng` slice (100% sequential parity).
 */
// local
function xaAirIpaLrSliceByFn(bm: unknown): unknown {
  if ((al_len(bm) === 0n)) {
    return new Map();
  } else {
    return al_map_fold(((acc, k, v) => {
      const s = (stringp(k) ? k : al_str(k));
      const p = stringFind(s, ":", 0n);
      if ((p < 0n)) {
        return acc;
      } else {
        const fnm = al_sub(s, 0n, p);
        const old = (acc.get(fnm) ?? null);
        return mapPut(acc, fnm, mapPut(((old === null) ? new Map() : old), k, v));
      }
    }), new Map(), bm);
  }
}

/** Merge one worker's delta length/range maps into `(nplen nrlen nblen nprng nbrng nrrng chg)` deterministically. */
// local
function xaAirIpaLrMergeLenM(dm: unknown, acc: unknown, chg: unknown): unknown {
  return al_map_fold(((st, k, v) => {
    const m = head(st);
    const old = (m.get(k) ?? null);
    const nv = xaAirIpaLrLenMeet(old, v);
    if (al_equal(old, nv)) {
      return st;
    } else {
      return cons(mapPut(m, k, nv), true);
    }
  }), cons(acc, chg), dm);
}

// local
function xaAirIpaLrMergeRngM(dm: unknown, acc: unknown, widenP: unknown, chg: unknown): unknown {
  return al_map_fold(((st, k, v) => {
    const m = head(st);
    const old = (m.get(k) ?? null);
    const nv = xaAirIpaLrRngJoin(old, v, widenP);
    if (al_equal(old, nv)) {
      return st;
    } else {
      return cons(mapPut(m, k, nv), true);
    }
  }), cons(acc, chg), dm);
}

// local
function xaAirIpaLrRoundOne(t0: unknown): unknown {
  const fn = nth(0n, t0);
  const sh = nth(1n, t0);
  const nm = al_str(xaAirFnName(fn));
  const pi = ((nth(0n, sh)).get(nm) ?? null);
  if ((pi === null)) {
    return null;
  } else {
    const bl0 = (() => {
      const m = ((nth(10n, sh)).get(nm) ?? null);
      if ((m === null)) {
        return new Map();
      } else {
        return m;
      }
    })();
    const br0 = (() => {
      const m = ((nth(11n, sh)).get(nm) ?? null);
      if ((m === null)) {
        return new Map();
      } else {
        return m;
      }
    })();
    return xaAirIpaLrFnRpo(fn, nth(0n, pi), pi, nth(1n, sh), nth(2n, sh), nth(3n, sh), nth(4n, sh), nth(5n, sh), nth(6n, sh), nth(7n, sh), nth(8n, sh), new Map(), new Map(), new Map(), new Map(), bl0, new Map(), br0, new Map(), nth(9n, sh), null);
  }
}

// local
function xaAirIpaLrRoundMk(fns: unknown, sh: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaAirIpaLrRoundMk(tail(fns), sh, cons([head(fns), sh], acc));
  }
}

// local
function xaAirIpaLrRoundMerge(rv: readonly unknown[], i: bigint, n: bigint, nplen: unknown, nrlen: unknown, nblen: unknown, nprng: unknown, nbrng: unknown, nrrng: unknown, widenP: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [nplen, nrlen, nblen, nprng, nbrng, nrrng, chg];
  } else {
    const r = al_vec_ref(rv, i);
    if ((r === null)) {
      return xaAirIpaLrRoundMerge(rv, al_wrap((i + 1n)), n, nplen, nrlen, nblen, nprng, nbrng, nrrng, widenP, chg);
    } else {
      const p1 = xaAirIpaLrMergeLenM(nth(0n, r), nplen, chg);
      const p2 = xaAirIpaLrMergeLenM(nth(1n, r), nrlen, tail(p1));
      const p3 = xaAirIpaLrMergeLenM(nth(2n, r), nblen, tail(p2));
      const p4 = xaAirIpaLrMergeRngM(nth(3n, r), nprng, widenP, tail(p3));
      const p5 = xaAirIpaLrMergeRngM(nth(4n, r), nbrng, widenP, tail(p4));
      const p6 = xaAirIpaLrMergeRngM(nth(5n, r), nrrng, widenP, tail(p5));
      return xaAirIpaLrRoundMerge(rv, al_wrap((i + 1n)), n, head(p1), head(p2), head(p3), head(p4), head(p5), head(p6), widenP, tail(p6));
    }
  }
}

/** Sequential fallback loop for `xa-air-ipa-lr-round` (used on widening rounds, < 8 fns, or colon-bearing fn names). */
// local
function xaAirIpaLrRoundSeq(fns: unknown, pris: unknown, cands: unknown, lpres: unknown, plen: unknown, rlen: unknown, blen: unknown, prng: unknown, brng: unknown, rrng: unknown, nplen: unknown, nrlen: unknown, nblen: unknown, nprng: unknown, nbrng: unknown, nrrng: unknown, widenP: unknown, chg: unknown): unknown {
  if ((fns === null)) {
    return [nplen, nrlen, nblen, nprng, nbrng, nrrng, chg];
  } else {
    const fn = head(fns);
    const nm = al_str(xaAirFnName(fn));
    const pi = (pris.get(nm) ?? null);
    const r = (
      (pi === null)
        ? [nplen, nrlen, nblen, nprng, nbrng, nrrng, chg]
        : xaAirIpaLrFnRpo(fn, nth(0n, pi), pi, cands, lpres, plen, rlen, blen, prng, brng, rrng, new Map(), new Map(), nplen, nrlen, nblen, nprng, nbrng, nrrng, widenP, chg)
    );
    return xaAirIpaLrRoundSeq(tail(fns), pris, cands, lpres, plen, rlen, blen, prng, brng, rrng, nth(0n, r), nth(1n, r), nth(2n, r), nth(3n, r), nth(4n, r), nth(5n, r), widenP, nth(6n, r));
  }
}

/**
 * One synchronous IPA round over all module functions (exact parallel `pmap-vec` for `not widen-p` rounds >= 8 fns
 * with colon-free function names, pre-slicing `nblen`/`nbrng` per function for 100% sequential parity).
 */
export function xaAirIpaLrRound(fns: unknown, pris: unknown, cands: unknown, lpres: unknown, plen: unknown, rlen: unknown, blen: unknown, prng: unknown, brng: unknown, rrng: unknown, nplen: unknown, nrlen: unknown, nblen: unknown, nprng: unknown, nbrng: unknown, nrrng: unknown, widenP: unknown, chg: unknown): unknown {
  if (((!al_truthy(widenP)) && (xaListLen(fns) >= 8n) && al_truthy(xaAirIpaLrNoColonFnsP(fns)))) {
    const blBy = xaAirIpaLrSliceByFn(nblen);
    const brBy = xaAirIpaLrSliceByFn(nbrng);
    const sh = [pris, cands, lpres, plen, rlen, blen, prng, brng, rrng, null, blBy, brBy];
    const rv = pmapVec(xaAirIpaLrRoundOne, xaAirIpaLrRoundMk(fns, sh, null));
    return xaAirIpaLrRoundMerge(rv, 0n, al_len(rv), nplen, nrlen, nblen, nprng, nbrng, nrrng, null, chg);
  } else {
    return xaAirIpaLrRoundSeq(fns, pris, cands, lpres, plen, rlen, blen, prng, brng, rrng, nplen, nrlen, nblen, nprng, nbrng, nrrng, widenP, chg);
  }
}

/** Unordered `map-fold` Cousot narrowing intersection (exact equivalent of `xa-air-ipa-lr-narrow-inter`, zero `map-keys`). */
// local
function xaAirIpaLrNarrowInterFold(mOld: unknown, mNew: unknown): unknown {
  return al_map_fold(((out, k, ov) => {
    if ((out === null)) {
      return null;
    } else {
      const nv = (mNew.get(k) ?? null);
      if (((ov === null) || al_eq(ov, sym("bot")))) {
        return out;
      } else if (((nv === null) || al_eq(nv, sym("bot")) || al_eq(nv, sym("top")))) {
        return mapPut(out, k, ov);
      } else if (al_eq(ov, sym("top"))) {
        return mapPut(out, k, nv);
      } else if ((pairp(ov) && pairp(nv))) {
        const lo = ((head(ov) === null) ? head(nv) : ((head(nv) === null) ? head(ov) : ((head(nv) > head(ov)) ? head(nv) : head(ov))));
        const hi = ((tail(ov) === null) ? tail(nv) : ((tail(nv) === null) ? tail(ov) : ((tail(nv) < tail(ov)) ? tail(nv) : tail(ov))));
        if (al_truthy(xaAirIpaLrRngOkP(lo, hi))) {
          return mapPut(out, k, cons(lo, hi));
        } else {
          return null;
        }
      } else {
        return null;
      }
    }
  }), new Map(), mOld);
}

/** Sound Cousot narrowing loop (`rem` steps) `X_{k+1} = X_k ∩ F(X_k)` from verified post-fixpoint `X_0`. */
export function xaAirIpaLrNarrow(fns: unknown, pris: unknown, cands: unknown, lpres: unknown, plen: unknown, rlen: unknown, blen: unknown, prng: unknown, brng: unknown, rrng: unknown, rem: bigint): unknown {
  if ((rem <= 0n)) {
    return [plen, rlen, blen, prng, brng, rrng];
  } else {
    const nr = xaAirIpaLrRound(fns, pris, cands, lpres, plen, rlen, blen, prng, brng, rrng, plen, rlen, blen, new Map(), new Map(), new Map(), null, null);
    const pr1 = xaAirIpaLrNarrowInterFold(prng, nth(3n, nr));
    const br1 = ((pr1 === null) ? null : xaAirIpaLrNarrowInterFold(brng, nth(4n, nr)));
    const rr1 = ((br1 === null) ? null : xaAirIpaLrNarrowInterFold(rrng, nth(5n, nr)));
    if (((pr1 === null) || (br1 === null) || (rr1 === null))) {
      return [plen, rlen, blen, new Map(), new Map(), new Map()];
    } else if ((al_equal(pr1, prng) && al_equal(br1, brng) && al_equal(rr1, rrng))) {
      return [plen, rlen, blen, pr1, br1, rr1];
    } else {
      return xaAirIpaLrNarrow(fns, pris, cands, lpres, plen, rlen, blen, pr1, br1, rr1, al_wrap((rem - 1n)));
    }
  }
}

/** Iterate AIR-L IPA fixpoint (exact rounds 0..11, directional widening 12..35, then 8 Cousot narrowing steps). */
// local
function xaAirIpaLrFixpoint(fns: unknown, pris: unknown, cands: unknown, lpres: unknown, plen: unknown, rlen: unknown, blen: unknown, prng: unknown, brng: unknown, rrng: unknown, rnd: bigint): unknown {
  if ((rnd >= 36n)) {
    return null;
  } else {
    const widenP = al_bool((rnd >= 12n));
    const r = xaAirIpaLrRound(fns, pris, cands, lpres, plen, rlen, blen, prng, brng, rrng, plen, rlen, blen, prng, brng, rrng, widenP, null);
    if (al_truthy(nth(6n, r))) {
      return xaAirIpaLrFixpoint(fns, pris, cands, lpres, nth(0n, r), nth(1n, r), nth(2n, r), nth(3n, r), nth(4n, r), nth(5n, r), al_wrap((rnd + 1n)));
    } else {
      return xaAirIpaLrNarrow(fns, pris, cands, lpres, nth(0n, r), nth(1n, r), nth(2n, r), nth(3n, r), nth(4n, r), nth(5n, r), 8n);
    }
  }
}

/** Check whether length maps `(plen rlen blen)` stabilized between two rounds. */
// local
function xaAirIpaLrLenOnlyFp(fns: unknown, pris: unknown, cands: unknown, lpres: unknown, plen: unknown, rlen: unknown, blen: unknown, rnd: bigint): unknown {
  if ((rnd >= 18n)) {
    return null;
  } else {
    const r = xaAirIpaLrRound(fns, pris, cands, lpres, plen, rlen, blen, new Map(), new Map(), new Map(), plen, rlen, blen, new Map(), new Map(), new Map(), true, null);
    if ((al_equal(plen, nth(0n, r)) && al_equal(rlen, nth(1n, r)) && al_equal(blen, nth(2n, r)))) {
      return [nth(0n, r), nth(1n, r), nth(2n, r), new Map(), new Map(), new Map()];
    } else {
      return xaAirIpaLrLenOnlyFp(fns, pris, cands, lpres, nth(0n, r), nth(1n, r), nth(2n, r), al_wrap((rnd + 1n)));
    }
  }
}

/** Replace or insert `(range lo hi)` in fact list `fs`, returning `(fs1 . chg)` only if strictly tighter. */
// local
function xaAirIpaLrAddRng(fs: unknown, lo: unknown, hi: unknown): unknown {
  const old = xaAirOptKbParamRng(fs);
  if ((pairp(old) && (head(old) >= lo) && (tail(old) <= hi))) {
    return cons(fs, null);
  } else {
    const nlo = (pairp(old) ? ((lo > head(old)) ? lo : head(old)) : lo);
    const nhi = (pairp(old) ? ((hi < tail(old)) ? hi : tail(old)) : hi);
    if ((nlo > nhi)) {
      return cons(fs, null);
    } else {
      return cons(cons(["range", nlo, nhi], xaAirIpaLrDropRng(fs, null)), true);
    }
  }
}

/** Remove existing `(range ...)` facts from `fs`. */
export function xaAirIpaLrDropRng(fs: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return reverse(acc);
  } else if ((pairp(head(fs)) && al_equal(al_str(head(head(fs))), "range"))) {
    return xaAirIpaLrDropRng(tail(fs), acc);
  } else {
    return xaAirIpaLrDropRng(tail(fs), cons(head(fs), acc));
  }
}

/** Stamp converged `(len-is K)` and `(range lo hi)` onto param list `ps` under `key-pfx`. */
export function xaAirIpaLrStampPs(ps: unknown, keyPfx: unknown, idx: bigint, lenM: unknown, rngM: unknown, acc: unknown, chg: unknown): unknown {
  if ((ps === null)) {
    return cons(reverse(acc), chg);
  } else {
    const p = head(ps);
    const k = (keyPfx + ":" + al_str(idx));
    const fs0 = xaAirVParamFacts(p);
    const lv = (lenM.get(k) ?? null);
    const addL = (
      pairp(lv)
        ? (
          al_eq(head(lv), sym("len"))
            ? (al_truthy(xaAirDpVecKindP(fs0)) ? al_bool((xaAirDpLenIsFact(fs0) === null)) : null)
            : null
        )
        : null
    );
    const fs1 = (al_truthy(addL) ? cons(["len-is", tail(lv)], fs0) : fs0);
    const rv = (rngM.get(k) ?? null);
    const rr = (
      (pairp(rv) && al_truthy(xaAirVHasFactP(fs1, "fix")))
        ? (() => {
          const rlo = ((head(rv) === null) ? -1152921504606846976n : head(rv));
          const rhi = ((tail(rv) === null) ? 1152921504606846975n : tail(rv));
          if (((rlo <= rhi) && ((rlo > -1152921504606846976n) || (rhi < 1152921504606846975n)))) {
            return xaAirIpaLrAddRng(fs1, rlo, rhi);
          } else {
            return cons(fs1, null);
          }
        })()
        : cons(fs1, null)
    );
    const pchg = (al_truthy(addL) ? addL : tail(rr));
    return xaAirIpaLrStampPs(tail(ps), keyPfx, al_wrap((idx + 1n)), lenM, rngM, cons((al_truthy(pchg) ? [xaAirVParamName(p), xaAirVParamType(p), head(rr)] : p), acc), (al_truthy(chg) ? chg : pchg));
  }
}

/** Stamp converged facts onto non-entry, non-handler, non-`inst-tgts` blocks (params + call-result lengths/ranges) of `fn`. */
export function xaAirIpaLrStampBlks(nm: unknown, blks: unknown, b: bigint, nb: bigint, isCand: unknown, instTgts: unknown, rlen: unknown, rrng: unknown, blen: unknown, brng: unknown, edits: unknown): unknown {
  if ((b >= nb)) {
    return edits;
  } else {
    const blk = al_vec_ref(blks, b);
    const bn = al_str(xaAirBlkName(blk));
    const bps = xaAirBlkParams(blk);
    const bpR = (
      ((!al_truthy(isCand)) ||
        (bps === null) ||
        al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) ||
        instTgts.has(bn))
        ? cons(bps, null)
        : xaAirIpaLrStampPs(bps, (nm + ":" + bn), 0n, blen, brng, null, null)
    );
    const insts = xaAirBlkInsts(blk);
    const ir = xaAirIpaLrStampInsts(insts, 0n, al_len(insts), rlen, rrng, null, null);
    return xaAirIpaLrStampBlks(nm, blks, al_wrap((b + 1n)), nb, isCand, instTgts, rlen, rrng, blen, brng, (
      (al_truthy(tail(bpR)) || al_truthy(tail(ir)))
        ? mapPut(edits, b, xaAirMkBlk(b, xaAirBlkName(blk), head(bpR), head(ir), xaAirBlkTerm(blk), xaAirBlkAttrs(blk)))
        : edits
    ));
  }
}

/**
 * Stamp converged facts onto entry/loop params and call-result lengths/ranges, applying `rel-m` `len-sub` seeds via `dom-prop`.
 * Apply inferred IPA facts to one function (pure, order-preserving `pmap-vec` worker for >= 8 fns).
 */
// local
function xaAirIpaLrApplyOne(t0: unknown): unknown {
  const fn = head(t0);
  const sh = tail(t0);
  const pris = nth(0n, sh);
  const cands = nth(1n, sh);
  const plen = nth(2n, sh);
  const rlen = nth(3n, sh);
  const blen = nth(4n, sh);
  const prng = nth(5n, sh);
  const brng = nth(6n, sh);
  const rrng = nth(7n, sh);
  const relM = nth(8n, sh);
  const nm = al_str(xaAirFnName(fn));
  const isCand = al_bool(cands.has(nm));
  const pi = (pris.get(nm) ?? null);
  const instTgts = (pairp(pi) ? nth(3n, pi) : new Map());
  const blks = xaAirFnBlocks(fn);
  const nb = al_len(blks);
  if ((nb === 0n)) {
    return fn;
  } else {
    const b0 = al_vec_ref(blks, 0n);
    const b0Ok = (al_truthy(isCand) ? al_bool((!instTgts.has(al_str(xaAirBlkName(b0))))) : null);
    const rseed = (
      al_truthy(b0Ok)
        ? xaAirIpaLsubSeedPs(nm, xaAirBlkParams(b0), 0n, xaAirBlkParams(b0), relM, null, new Map())
        : new Map()
    );
    const hasRel = al_bool((al_len(rseed) > 0n));
    const fpR = (
      al_truthy(b0Ok)
        ? xaAirIpaLrStampPs(xaAirFnParams(fn), nm, 0n, plen, prng, null, null)
        : cons(xaAirFnParams(fn), null)
    );
    const bpR = (
      al_truthy(b0Ok)
        ? xaAirIpaLrStampPs(xaAirBlkParams(b0), nm, 0n, plen, prng, null, null)
        : cons(xaAirBlkParams(b0), null)
    );
    const i0 = xaAirBlkInsts(b0);
    const ir0 = xaAirIpaLrStampInsts(i0, 0n, al_len(i0), rlen, rrng, null, null);
    const ed0 = (
      (al_truthy(tail(bpR)) || al_truthy(tail(ir0)))
        ? mapPut(new Map(), 0n, xaAirMkBlk(0n, xaAirBlkName(b0), head(bpR), head(ir0), xaAirBlkTerm(b0), xaAirBlkAttrs(b0)))
        : new Map()
    );
    const edits = xaAirIpaLrStampBlks(nm, blks, 1n, nb, isCand, instTgts, rlen, rrng, blen, brng, ed0);
    if (((!al_truthy(tail(fpR))) && (al_len(edits) === 0n) && (!al_truthy(hasRel)))) {
      return fn;
    } else {
      const nblks = ((al_len(edits) === 0n) ? blks : xaAirOptHMergeBlks(blks, 0n, nb, edits, null));
      const fn1 = (
        ((!al_truthy(tail(fpR))) && (al_len(edits) === 0n))
          ? fn
          : xaAirOptRebuildFn(
            xaAirMkFn(
              xaAirFnName(fn),
              head(fpR),
              xaAirFnRets(fn),
              xaAirFnEffects(fn),
              xaAirFnCaps(fn),
              nblks,
              new Map(),
              null,
              new Map(),
              xaAirFnAttrs(fn)
            ),
            nblks
          )
      );
      const fn1r = (al_truthy(hasRel) ? xaAirOptLDomPropCoreRel(fn1, rseed) : fn1);
      if ((al_eq(fn1r, fn) && (!al_truthy(tail(fpR))) && (al_len(edits) === 0n))) {
        return fn;
      } else {
        return xaAirOptUnboxTagIvFn(xaAirOptDropDeadBpFn(xaAirOptLicmFn(xaAirOptLFnPre(fn1r))));
      }
    }
  }
}

// local
function xaAirIpaLrApplyFns(fns: unknown, pris: unknown, cands: unknown, plen: unknown, rlen: unknown, blen: unknown, prng: unknown, brng: unknown, rrng: unknown, relM: unknown, acc: unknown): unknown {
  const sh = [pris, cands, plen, rlen, blen, prng, brng, rrng, relM];
  if (((acc === null) && (xaListLen(fns) >= 8n))) {
    return xaBeX64VecToList(pmapVec(xaAirIpaLrApplyOne, xaAirOptParMkTasks(fns, sh, null)));
  } else if ((fns === null)) {
    return reverse(acc);
  } else {
    return xaAirIpaLrApplyFns(tail(fns), pris, cands, plen, rlen, blen, prng, brng, rrng, relM, cons(xaAirIpaLrApplyOne(cons(head(fns), sh)), acc));
  }
}

/** Whole-module AIR-L IPA pass inferring exact `(len-is K)`, `(range lo hi)`, and relational `len(s) - K` bounds. */
export function xaAirIpaLenRangeLMod(fns: unknown, modData: unknown): unknown {
  if ((fns === null)) {
    return fns;
  } else {
    const sc = xaAirIpa2ScanFns(fns, xaAirIpa2ScanData(modData, new Map()), new Map());
    const cands = xaAirIpa2BuildCands(fns, head(sc), tail(sc), new Map());
    if ((al_len(cands) === 0n)) {
      return fns;
    } else {
      const pris = xaAirIpaLrPris(fns, new Map());
      const lpres = xaAirIpaLrLpres(fns, pris, new Map());
      const fxp0 = xaAirIpaLrFixpoint(fns, pris, cands, lpres, new Map(), new Map(), new Map(), new Map(), new Map(), new Map(), 0n);
      const fxp = (
        (fxp0 === null)
          ? xaAirIpaLrLenOnlyFp(fns, pris, cands, lpres, new Map(), new Map(), new Map(), 0n)
          : fxp0
      );
      const relM = xaAirIpaLsubMod(fns, pris, cands);
      if (((fxp === null) && (al_len(relM) === 0n))) {
        return fns;
      } else {
        return xaAirIpaLrApplyFns(fns, pris, cands, ((fxp === null) ? new Map() : nth(0n, fxp)), ((fxp === null) ? new Map() : nth(1n, fxp)), ((fxp === null) ? new Map() : nth(2n, fxp)), ((fxp === null) ? new Map() : nth(3n, fxp)), ((fxp === null) ? new Map() : nth(4n, fxp)), ((fxp === null) ? new Map() : nth(5n, fxp)), relM, null);
      }
    }
  }
}

/**
 * ---- 5. Callee-Clean x86-64 `"sv-nomv"` Promotion ----
 * Audited single-value, non-closure runtime entries guaranteed never to write a non-zero `gs:[224]` MV marker.
 * Excludes all closure/HOF/JIT/try/parallel/unwind/MV entries (`rt_call_clo*`, `rt_apply*`, `rt_b_apply`,
 * `rt_b_funcall`, `rt_b_xa_*`, `rt_b_map_fold`, `rt_b_pvec_fold`, `rt_b_pmap*`, `rt_b_pfold*`, `rt_ffi_f64_dot_norm_ptr`,
 * `rt_unwind_return`, `rt_tail_guard`, `rt_w2s_*`, `rt_w2p_*`, `rt_pool_*`, `rt_acr_*`).
 */
// local
function xaAirIpaSvnmRtSet(xs: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else {
    return xaAirIpaSvnmRtSet(tail(xs), mapPut(m, head(xs), true));
  }
}

/** O(1) membership map of audited single-value non-closure runtime entries (built once per module pass). */
export function xaAirIpaSvnmX64RtMap(): unknown {
  return xaAirIpaSvnmRtSet([
    "rt_prim_oob",
    "rt_prim_oob_val",
    "rt_err_i32_rng",
    "rt_err_u8_rng",
    "rt_err_type",
    "rt_err_type_val",
    "rt_err_pair",
    "rt_err_pair_val",
    "rt_err_not_num",
    "rt_err_not_num_val",
    "rt_err_not_str",
    "rt_err_not_str_val",
    "rt_err_not_vec",
    "rt_err_arity",
    "rt_err_notfn",
    "rt_err_i64_val",
    "rt_err_len_type",
    "rt_err_str_big",
    "rt_div_zero",
    "rt_sb_stack_err",
    "rt_sb_cap_err",
    "rt_b_error",
    "rt_fatal_str",
    "rt_rem_slot",
    "rt_alloc",
    "rt_alloc_slow",
    "rt_alloc_clo",
    "rt_cons_slow",
    "rt_str_alloc",
    "rt_str_alloc_slow",
    "rt_vec_slow",
    "rt_f64_box",
    "rt_i64_to_val",
    "rt_val_to_i64",
    "rt_val_to_raw_i64",
    "rt_try_unbox_i64",
    "rt_w1d_vec_writable",
    "rt_w1d_in_nursery",
    "rt_arena_enter",
    "rt_arena_exit",
    "rt_b_car",
    "rt_b_cdr",
    "rt_b_list",
    "rt_b_length",
    "rt_b_len",
    "rt_b_nth",
    "rt_b_elt",
    "rt_b_append",
    "rt_b_member",
    "rt_b_assoc",
    "rt_b_vec",
    "rt_b_vec_len",
    "rt_b_vec_set",
    "rt_fbip_vec_set",
    "rt_b_list_to_vec",
    "rt_b_put",
    "rt_b_make_map",
    "rt_b_map_has",
    "rt_b_map_del",
    "rt_b_map_keys",
    "rt_b_map_len",
    "rt_fbip_map_put",
    "rt_b_string_length",
    "rt_b_string_append",
    "rt_b_string_join",
    "rt_b_string_ref",
    "rt_b_char_code",
    "rt_b_char_code_at",
    "rt_b_string_downcase",
    "rt_b_string_eq_at",
    "rt_b_string_find",
    "rt_b_symbol_to_string",
    "rt_b_string_to_symbol",
    "rt_b_number_to_string",
    "rt_b_string_to_number",
    "rt_b_int",
    "rt_b_str",
    "rt_b_sym",
    "rt_b_f64",
    "rt_b_format_sexp",
    "rt_b_format_program",
    "rt_b_parse_lisp",
    "rt_b_print",
    "rt_b_print_str",
    "rt_b_print_err",
    "rt_b_print_err_str",
    "rt_b_write_stdout",
    "rt_b_read_file",
    "rt_b_write_file",
    "rt_b_read_line",
    "rt_b_bytes_write_file",
    "rt_b_write_elf_raw",
    "rt_b_sys_time_ns",
    "rt_b_sys_wall_seconds",
    "rt_b_sys_argv",
    "rt_b_cli_args",
    "rt_b_sys_stat",
    "rt_b_sys_exec",
    "rt_b_add",
    "rt_b_sub",
    "rt_b_mul",
    "rt_b_lt",
    "rt_b_gt",
    "rt_b_le",
    "rt_b_ge",
    "rt_b_num_eq",
    "rt_b_numberp",
    "rt_b_null",
    "rt_b_not",
    "rt_b_pairp",
    "rt_b_symbolp",
    "rt_b_stringp",
    "rt_b_functionp",
    "rt_b_vecp",
    "rt_b_eq",
    "rt_b_fx_add",
    "rt_b_fx_sub",
    "rt_b_fx_mul",
    "rt_b_fx_div",
    "rt_b_fx_mod",
    "rt_b_fx_lt",
    "rt_b_fx_gt",
    "rt_b_fx_le",
    "rt_b_fx_ge",
    "rt_b_fx_eq",
    "rt_b_fxand",
    "rt_b_fxor",
    "rt_b_fxxor",
    "rt_b_fxshl",
    "rt_b_fxshr",
    "rt_b_fxmulhi",
    "rt_b_i64_vec_make",
    "rt_b_i64_vec_len",
    "rt_b_i64_vec_ref",
    "rt_b_i64_vec_set",
    "rt_fbip_i64_vec_set",
    "rt_b_i32_vec_make",
    "rt_b_i32_vec_len",
    "rt_b_i32_vec_ref",
    "rt_b_i32_vec_set",
    "rt_fbip_i32_vec_set",
    "rt_b_u8_vec_make",
    "rt_b_u8_vec_len",
    "rt_b_u8_vec_ref",
    "rt_b_u8_vec_set",
    "rt_fbip_u8_vec_set",
    "rt_b_u8_vec_copy",
    "rt_fbip_u8_vec_copy",
    "rt_b_f64_vec_make",
    "rt_b_f64_vec_len",
    "rt_b_f64_vec_ref",
    "rt_b_f64_vec_set",
    "rt_fbip_f64_vec_set",
    "rt_b_f32_vec_make",
    "rt_b_f32_vec_len",
    "rt_b_f32_vec_ref",
    "rt_b_f32_vec_set",
    "rt_fbip_f32_vec_set",
    "rt_b_strbuf_make",
    "rt_b_strbuf_push",
    "rt_b_strbuf_push_byte",
    "rt_b_strbuf_finish",
    "rt_fbip_strbuf_push",
    "rt_fbip_strbuf_push_byte",
    "rt_b_bytes_len",
    "rt_b_bytes_byte",
    "rt_b_bytes_concat",
    "rt_b_bytes_u32",
    "rt_b_bytes_u64",
    "rt_b_bytes_from_str",
    "rt_b_bytes_to_str",
    "rt_b_bytes_sub",
    "rt_b_pvec_make",
    "rt_b_pvec_len",
    "rt_b_pvec_get",
    "rt_b_pvec_set",
    "rt_b_pvec_push",
    "rt_b_slice_len",
    "rt_b_slice_ref",
    "rt_b_slice_to_string"
  ], new Map());
}

/** Strict O(1) allowlist check for runtime entries proven single-value and `gs:[224]`-neutral. */
// local
function xaAirIpaSvnmX64RtOkP(rtn: unknown, rtM: unknown): unknown {
  return al_or(xaBeX64PeepRtSvP(rtn), () => al_bool(rtM.has(rtn)));
}

/** Record callee `tgt` and, for a W13-C worker symbol, its checked fallback partner in `deps`. */
// local
function xaAirIpaSvnmAddDep(tgt: unknown, deps: unknown): unknown {
  const pt = xaAirWproofPartner(tgt);
  if ((pt === null)) {
    return cons(tgt, deps);
  } else {
    return cons(pt, cons(tgt, deps));
  }
}

/**
 * Strict positive allowlist for instructions guaranteed never to dirty `gs:[224]`:
 * non-TLS/non-syscall `l.*`, SIMD `v.*`, `h.const`, `h.refine`, direct `call`/`call.u`, and audited `call.rt`.
 */
// local
function xaAirIpaSvnmX64Insts(insts: unknown, i: bigint, n: bigint, rtM: unknown, deps: unknown): unknown {
  if ((al_eq(deps, sym("bad")) || (i >= n))) {
    return deps;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    if ((al_equal(op, "call") || al_equal(op, "call.u"))) {
      if ((pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-sym")))) {
        return xaAirIpaSvnmX64Insts(insts, al_wrap((i + 1n)), n, rtM, xaAirIpaSvnmAddDep(al_str(xaAirVOpArg1(head(args))), deps));
      } else {
        return sym("bad");
      }
    } else if (al_equal(op, "call.rt")) {
      const rtn = (
        (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-sym")))
          ? al_str(xaAirVOpArg1(head(args)))
          : null
      );
      if (((!(rtn === null)) && al_truthy(xaAirIpaSvnmX64RtOkP(rtn, rtM)))) {
        return xaAirIpaSvnmX64Insts(insts, al_wrap((i + 1n)), n, rtM, deps);
      } else {
        return sym("bad");
      }
    } else if ((al_equal(op, "h.const") ||
      al_equal(op, "h.refine") ||
      al_truthy(stringEqAt(op, 0n, "v.")) ||
      al_truthy((() => {
        const info = xaAirOpInfo(op);
        return (
          al_bool((!(info === null))) &&
          (
            al_equal(nth(0n, info), "l") &&
            (
              al_bool((!(al_equal(op, "l.tc.store")))) &&
              (al_bool((!(al_equal(op, "l.sys")))) && al_bool((!(al_equal(op, "l.arena.exit")))))
            )
          )
        );
      })()))) {
      return xaAirIpaSvnmX64Insts(insts, al_wrap((i + 1n)), n, rtM, deps);
    } else {
      return sym("bad");
    }
  }
}

/** Strict positive allowlist for blocks/terminators guaranteed never to dirty `gs:[224]`. */
// local
function xaAirIpaSvnmX64Blks(blks: unknown, b: bigint, nb: bigint, rawMvP: unknown, rtM: unknown, deps: unknown): unknown {
  if ((al_eq(deps, sym("bad")) || (b >= nb))) {
    return deps;
  } else {
    const blk = al_vec_ref(blks, b);
    const insts = xaAirBlkInsts(blk);
    const d1 = (
      al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler"))
        ? sym("bad")
        : xaAirIpaSvnmX64Insts(insts, 0n, al_len(insts), rtM, deps)
    );
    const tm = xaAirBlkTerm(blk);
    const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
    const targs = ((tm === null) ? null : xaAirTermArgs(tm));
    const d2 = (al_eq(d1, sym("bad")) ? sym("bad") : ((al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) ? (
      (pairp(targs) && al_eq(xaAirVOpTag(head(targs)), sym("imm-sym")))
        ? xaAirIpaSvnmAddDep(al_str(xaAirVOpArg1(head(targs))), d1)
        : sym("bad")
    ) : ((al_equal(top, "ret") && (xaListLen(targs) <= (al_truthy(rawMvP) ? 4n : 1n))) ? d1 : ((al_equal(top, "jump") ||
      al_equal(top, "br") ||
      al_equal(top, "switch") ||
      al_equal(top, "trap") ||
      al_equal(top, "unreachable")) ? d1 : sym("bad")))));
    return xaAirIpaSvnmX64Blks(blks, al_wrap((b + 1n)), nb, rawMvP, rtM, d2);
  }
}

/** Seed `(clean-m deps-al)` for all non-empty single-value (or `raw-mv` `<= 4` ret) functions whose direct body cannot dirty `gs:[224]`. */
// local
function xaAirIpaSvnmX64Seed(fns: unknown, rtM: unknown, cleanM: unknown, depsAl: unknown): unknown {
  if ((fns === null)) {
    return cons(cleanM, depsAl);
  } else {
    const fn = head(fns);
    const nm = al_str(xaAirFnName(fn));
    const attrs = xaAirFnAttrs(fn);
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    const rawMvP = xaAirVHasAttrP(attrs, "raw-mv");
    const svP = (
      (nb > 0n)
        ? (
          (!(al_truthy(xaAirVHasAttrP(attrs, "var-results"))))
            ? (
              al_truthy(rawMvP)
                ? al_bool((xaListLen(xaAirFnRets(fn)) <= 4n))
                : al_bool((xaListLen(xaAirFnRets(fn)) <= 1n))
            )
            : null
        )
        : null
    );
    const ds = (al_truthy(svP) ? xaAirIpaSvnmX64Blks(blks, 0n, nb, rawMvP, rtM, null) : sym("bad"));
    if (al_eq(ds, sym("bad"))) {
      return xaAirIpaSvnmX64Seed(tail(fns), rtM, cleanM, depsAl);
    } else {
      return xaAirIpaSvnmX64Seed(tail(fns), rtM, mapPut(cleanM, nm, true), ((ds === null) ? depsAl : cons(cons(nm, ds), depsAl)));
    }
  }
}

/** GFP prune of callee-clean functions that cannot leave a non-zero `gs:[224]` MV marker. */
// local
function xaAirIpaSvnmX64Prune(al: unknown, cleanM: unknown, keep: unknown, chg: unknown): unknown {
  if ((al === null)) {
    if (al_truthy(chg)) {
      return xaAirIpaSvnmX64Prune(keep, cleanM, null, null);
    } else {
      return cleanM;
    }
  } else {
    const nm = head(head(al));
    const ds = tail(head(al));
    if ((!cleanM.has(nm))) {
      return xaAirIpaSvnmX64Prune(tail(al), cleanM, keep, chg);
    } else if (al_truthy(xaAirPwfRoCsInP(ds, cleanM))) {
      return xaAirIpaSvnmX64Prune(tail(al), cleanM, cons(head(al), keep), chg);
    } else {
      return xaAirIpaSvnmX64Prune(tail(al), mapDel(cleanM, nm), keep, true);
    }
  }
}

/**
 * Promote `"sv-nomv-a64"` functions into x86-64 `"sv-nomv"` `ok-m` when every transitive callee is single-value
 * clean (so the function can never leave a non-zero `gs:[224]` marker and has zero MV callers).
 */
export function xaAirIpaSvnmX64Clean(fns: unknown, a64M: unknown, okM: unknown): unknown {
  return xaAirIpaSvnmX64Merge(mapKeys(a64M), xaAirIpaSvnmX64CleanMap(fns), okM);
}

/** Add every key of `a64-m` present in `clean-m` into `ok-m`. */
// local
function xaAirIpaSvnmX64Merge(ks: unknown, cleanM: unknown, okM: unknown): unknown {
  if ((ks === null)) {
    return okM;
  } else {
    const k = head(ks);
    return xaAirIpaSvnmX64Merge(tail(ks), cleanM, (cleanM.has(k) ? mapPut(okM, k, true) : okM));
  }
}

/** Replace `"sv-nomv-a64"` with `"sv-nomv"` in `attrs`. */
// local
function xaAirIpaSvnmUpgradeAttrs(attrs: unknown, acc: unknown): unknown {
  if ((attrs === null)) {
    return cons("sv-nomv", reverse(acc));
  } else if (al_equal(head(attrs), "sv-nomv-a64")) {
    return xaAirIpaSvnmUpgradeAttrs(tail(attrs), acc);
  } else {
    return xaAirIpaSvnmUpgradeAttrs(tail(attrs), cons(head(attrs), acc));
  }
}

/** Compute the greatest-fixpoint map of functions whose transitive call graph never writes a non-zero `gs:[224]`. */
export function xaAirIpaSvnmX64CleanMap(fns: unknown): unknown {
  const sd = xaAirIpaSvnmX64Seed(fns, xaAirIpaSvnmX64RtMap(), new Map(), null);
  return xaAirIpaSvnmX64Prune(tail(sd), head(sd), null, null);
}

/**
 * Post-PTW pass upgrading `"sv-nomv-a64"` functions (incl. freshly expanded `nogc` `__pwf` twins) to `"sv-nomv"`
 * once their transitive call graph is proven single-value clean.
 */
export function xaAirIpaSvnmPromoteX64(fns: unknown): unknown {
  return xaAirIpaSvnmPromoteLoop(fns, xaAirIpaSvnmX64CleanMap(fns), null);
}

/** Upgrade each `"sv-nomv-a64"` function proven single-value clean in `clean-m` to `"sv-nomv"`. */
// local
function xaAirIpaSvnmPromoteLoop(fns: unknown, cleanM: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    const fn = head(fns);
    const nm = al_str(xaAirFnName(fn));
    const attrs = xaAirFnAttrs(fn);
    const upP = (
      cleanM.has(nm)
        ? (
          al_truthy(xaAirVHasAttrP(attrs, "sv-nomv-a64"))
            ? al_bool((!(al_truthy(xaAirVHasAttrP(attrs, "sv-nomv")))))
            : null
        )
        : null
    );
    return xaAirIpaSvnmPromoteLoop(tail(fns), cleanM, cons(
      (
        al_truthy(upP)
          ? xaAirMkFn(
            xaAirFnName(fn),
            xaAirFnParams(fn),
            xaAirFnRets(fn),
            xaAirFnEffects(fn),
            xaAirFnCaps(fn),
            xaAirFnBlocks(fn),
            xaAirFnValtbl(fn),
            xaAirFnValord(fn),
            xaAirFnBlkidx(fn),
            xaAirIpaSvnmUpgradeAttrs(attrs, null)
          )
          : fn
      ),
      acc
    ));
  }
}

/**
 * Re-runs strength reduction, jump threading, and CFG/param simplification up to `rem` rounds on `-O2` functions
 * after `sc` merges single-pred blocks and exposes new local constant folds (such as `l.val.bits (h.const ...)`).
 */
export function xaAirOptLScSrCascade(blks: unknown, blkidx: unknown, valtbl: unknown, rr: unknown, hasHnd: unknown, hasHcase: unknown, chg: unknown, rem: unknown): unknown {
  if (((rem <= 0n) || (al_len(blks) <= 1n))) {
    return [blks, blkidx, chg, rr];
  } else {
    const vr0 = xaAirOptRebuildVtLoop(blks, 0n, al_len(blks), new Map(), null, 0n);
    const vt0 = ((vr0 === null) ? valtbl : nth(0n, vr0));
    const sr = xaAirOptLSrWithRpoOpt(blks, vt0, blkidx, hasHnd);
    const srBlks = nth(0n, sr);
    const srChg = nth(1n, sr);
    if ((!al_truthy(srChg))) {
      return [blks, blkidx, chg, rr];
    } else {
      const tr = xaAirOptLJumpThreadCoreOpt(srBlks, hasHcase);
      const sc = xaAirOptLSimpCfgCore(
        head(tr),
        blks,
        blkidx,
        vt0,
        null,
        (al_truthy(hasHnd) ? hasHnd : hasHcase),
        hasHcase
      );
      const scBlks = nth(0n, sc);
      const scBi = nth(1n, sc);
      const scChg = nth(2n, sc);
      const scRr = nth(3n, sc);
      if ((al_truthy(tail(tr)) || al_truthy(scChg))) {
        return xaAirOptLScSrCascade(scBlks, scBi, vt0, scRr, hasHnd, hasHcase, true, al_wrap((rem - 1n)));
      } else {
        return [scBlks, scBi, true, scRr];
      }
    }
  }
}

/** Collects vars consumed outside `(l.eq|l.ne X 0)` (car) and outside `(l.and X 7)` (cdr) across all blocks. */
export function xaAirR2u64TqBlks(blocks: readonly unknown[], b: bigint, nb: bigint, zq: unknown, aq: unknown): unknown {
  if ((b >= nb)) {
    return cons(zq, aq);
  } else {
    const blk = al_vec_ref(blocks, b);
    const iv = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const r = xaAirR2u64TqIs(iv, 0n, al_len(iv), zq, aq);
    const ta = ((tm === null) ? null : xaAirTermArgs(tm));
    return xaAirR2u64TqBlks(blocks, al_wrap((b + 1n)), nb, xaAirDbpMarkOps(ta, head(r)), xaAirDbpMarkOps(ta, tail(r)));
  }
}

/** Instruction loop for `xa-air-r2u64-tq-blks`. */
// local
function xaAirR2u64TqIs(iv: readonly unknown[], i: bigint, n: bigint, zq: unknown, aq: unknown): unknown {
  if ((i >= n)) {
    return cons(zq, aq);
  } else {
    const ins = al_vec_ref(iv, i);
    const op = xaAirOptLicmOpstr(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const two = al_bool((xaListLen(as) === 2n));
    const zt = (
      al_truthy(two)
        ? (
          (al_equal(op, "l.eq") || al_equal(op, "l.ne")) &&
          (al_equal(nth(0n, as), [sym("imm-i"), 0n]) || al_equal(nth(1n, as), [sym("imm-i"), 0n]))
        )
        : null
    );
    const at = (
      al_truthy(two)
        ? (
          al_equal(op, "l.and") &&
          (al_equal(nth(0n, as), [sym("imm-i"), 7n]) || al_equal(nth(1n, as), [sym("imm-i"), 7n]))
        )
        : null
    );
    return xaAirR2u64TqIs(iv, al_wrap((i + 1n)), n, (al_truthy(zt) ? zq : xaAirDbpMarkOps(as, zq)), (al_truthy(at) ? aq : xaAirDbpMarkOps(as, aq)));
  }
}

/** Marks web operands bad when a guard's tag word (or two-var `l.or`) feeds anything but a fixnum test. */
export function xaAirR2u64GdBad(ks: unknown, m: unknown, defM: unknown, vbM: unknown, wM: unknown, tq: unknown, two: bigint, badM: unknown): unknown {
  if ((ks === null)) {
    return badM;
  } else {
    const g = (m.get(head(ks)) ?? null);
    const andv = xaAirR2u64DefBin(defM, nth(0n, g), "l.eq", [sym("imm-i"), 0n]);
    const orv = ((two === 1n) ? nth(1n, g) : null);
    const ok = (
      al_bool((!(andv === null))) &&
      (al_bool((!head(tq).has(andv))) && (al_bool((orv === null)) || al_bool((!tail(tq).has(orv)))))
    );
    const vs = ((two === 1n) ? [nth(4n, g), nth(5n, g)] : [(vbM.get(nth(5n, g)) ?? null)]);
    return xaAirR2u64GdBad(tail(ks), m, defM, vbM, wM, tq, two, (al_truthy(ok) ? badM : xaAirR2u64GdMark(vs, wM, badM)));
  }
}

/** Puts every web member name of `vs` into `bad-m`. */
// local
function xaAirR2u64GdMark(vs: unknown, wM: unknown, badM: unknown): unknown {
  if ((vs === null)) {
    return badM;
  } else if (((!pairp(head(vs))) && (!(head(vs) === null)) && wM.has(head(vs)))) {
    return xaAirR2u64GdMark(tail(vs), wM, mapPut(badM, head(vs), true));
  } else {
    return xaAirR2u64GdMark(tail(vs), wM, badM);
  }
}

/** Canonical operand for arm equivalence: an `h.const` fixnum var becomes its immediate. */
// local
function xaAirR2u64Cq(op: unknown, hcM: unknown): unknown {
  if ((al_eq(xaAirVOpTag(op), sym("var")) && hcM.has(xaAirVOpArg1(op)))) {
    return [sym("imm-i"), (hcM.get(xaAirVOpArg1(op)) ?? null)];
  } else {
    return op;
  }
}

/** True when operand `op` is `(var vn)`. */
// local
function xaAirR2u64Isv(op: unknown, vn: unknown): unknown {
  return (
    al_bool((!(vn === null))) &&
    (al_eq(xaAirVOpTag(op), sym("var")) && al_equal(xaAirVOpArg1(op), vn))
  );
}

/**
 * Reversed `(dst a b)` selects of arm `iv` on condition `cv`, or 'bad when the arm holds unexpected ops or >1 store/call
 * (`mode`: 0=fast cmp, 1=slow cmp, 2=fast vec-set, 3=slow vec-set).
 */
// local
function xaAirR2u64ArmSels(iv: readonly unknown[], i: bigint, n: bigint, cv: unknown, stv: unknown, mode: bigint, seen: unknown, hcM: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = xaAirOptLicmOpstr(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    const d0 = ((pairp(ds) && (tail(ds) === null)) ? xaAirVDstName(head(ds)) : null);
    const na = xaListLen(as);
    const rn = (
      (pairp(as) && al_eq(xaAirVOpTag(head(as)), sym("imm-sym")))
        ? al_str(xaAirVOpArg1(head(as)))
        : ""
    );
    if (((mode < 2n) &&
      (!(d0 === null)) &&
      al_equal(op, "l.select") &&
      (na === 3n) &&
      al_truthy(xaAirR2u64Isv(nth(0n, as), cv)))) {
      return xaAirR2u64ArmSels(iv, al_wrap((i + 1n)), n, cv, stv, mode, seen, hcM, cons([d0, xaAirR2u64Cq(nth(1n, as), hcM), xaAirR2u64Cq(nth(2n, as), hcM)], acc));
    } else if (((!(d0 === null)) && al_truthy(xaAirR2u64PureOpP(op)))) {
      return xaAirR2u64ArmSels(iv, al_wrap((i + 1n)), n, cv, stv, mode, seen, hcM, acc);
    } else if (((mode === 2n) &&
      (!al_truthy(seen)) &&
      (al_equal(op, "l.storex") || al_equal(op, "l.store")) &&
      (na > 0n) &&
      al_truthy(xaAirR2u64Isv(nth(al_wrap((na - 1n)), as), stv)))) {
      return xaAirR2u64ArmSels(iv, al_wrap((i + 1n)), n, cv, stv, mode, true, hcM, acc);
    } else if (((!al_truthy(seen)) &&
      (!(d0 === null)) &&
      al_equal(op, "call.rt") &&
      (((mode === 1n) && (!(xaAirR2u64GenCmpOp(rn) === null))) ||
        ((mode === 3n) && (al_equal(rn, "rt_fbip_i64_vec_set") || al_equal(rn, "rt_b_i64_vec_set")))))) {
      return xaAirR2u64ArmSels(iv, al_wrap((i + 1n)), n, cv, stv, mode, true, hcM, acc);
    } else {
      return sym("bad");
    }
  }
}

/** Slow-arm boolean: dst of `(l.ne (l.val.bits r) (i 7))` over a generic-compare result `r`, else nil. */
// local
function xaAirR2u64SlowBool(iv: readonly unknown[], i: bigint, n: bigint, r: unknown, b: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = xaAirOptLicmOpstr(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    const d0 = ((pairp(ds) && (tail(ds) === null)) ? xaAirVDstName(head(ds)) : null);
    if (((!(d0 === null)) &&
      (r === null) &&
      al_equal(op, "call.rt") &&
      pairp(as) &&
      al_eq(xaAirVOpTag(head(as)), sym("imm-sym")) &&
      (!(xaAirR2u64GenCmpOp(al_str(xaAirVOpArg1(head(as)))) === null)))) {
      return xaAirR2u64SlowBool(iv, al_wrap((i + 1n)), n, d0, b);
    } else if (((!(d0 === null)) &&
      (b === null) &&
      al_equal(op, "l.val.bits") &&
      pairp(as) &&
      al_truthy(xaAirR2u64Isv(head(as), r)))) {
      return xaAirR2u64SlowBool(iv, al_wrap((i + 1n)), n, r, d0);
    } else if (((!(d0 === null)) &&
      al_equal(op, "l.ne") &&
      (xaListLen(as) === 2n) &&
      al_truthy(xaAirR2u64Isv(nth(0n, as), b)) &&
      al_equal(nth(1n, as), [sym("imm-i"), 7n]))) {
      return d0;
    } else {
      return xaAirR2u64SlowBool(iv, al_wrap((i + 1n)), n, r, b);
    }
  }
}

/** `(list dst vec idx)` of the first `rt_fbip_i64_vec_set` / `rt_b_i64_vec_set` call in `iv`, else nil. */
// local
function xaAirR2u64VsetCall(iv: readonly unknown[], i: bigint, n: bigint): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(iv, i);
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    if ((al_equal(xaAirOptLicmOpstr(xaAirInstOp(ins)), "call.rt") &&
      pairp(ds) &&
      (tail(ds) === null) &&
      (xaListLen(as) === 4n) &&
      al_eq(xaAirVOpTag(head(as)), sym("imm-sym")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(2n, as)), sym("var")) &&
      al_truthy((() => {
        const rn = al_str(xaAirVOpArg1(head(as)));
        return (al_equal(rn, "rt_fbip_i64_vec_set") || al_equal(rn, "rt_b_i64_vec_set"));
      })()))) {
      return [xaAirVDstName(head(ds)), xaAirVOpArg1(nth(1n, as)), xaAirVOpArg1(nth(2n, as))];
    } else {
      return xaAirR2u64VsetCall(iv, al_wrap((i + 1n)), n);
    }
  }
}

/** Pairs fast/slow selects position-wise (equal canonical arms) into `sp` (fast dst -> slow dst), or nil. */
// local
function xaAirR2u64PairSels(fs: unknown, ss: unknown, sp: unknown): unknown {
  if (((fs === null) && (ss === null))) {
    return sp;
  } else if (((fs === null) || (ss === null))) {
    return null;
  } else if ((al_equal(nth(1n, head(fs)), nth(1n, head(ss))) &&
    al_equal(nth(2n, head(fs)), nth(2n, head(ss))))) {
    return xaAirR2u64PairSels(tail(fs), tail(ss), mapPut(sp, nth(0n, head(fs)), nth(0n, head(ss))));
  } else {
    return null;
  }
}

/** Operand equality across arms: canonical equality, the arm conditions, paired selects, or vec-set result vs vector. */
// local
function xaAirR2u64OpEq(f: unknown, s: unknown, fc: unknown, sc: unknown, sp: unknown, vs: unknown): unknown {
  const fv = (al_eq(xaAirVOpTag(f), sym("var")) ? xaAirVOpArg1(f) : null);
  const sv = (al_eq(xaAirVOpTag(s), sym("var")) ? xaAirVOpArg1(s) : null);
  return (
    al_equal(f, s) ||
    (
      al_bool((!(fv === null))) &&
      (
        al_bool((!(sv === null))) &&
        (
          (al_bool((!(fc === null))) && (al_equal(fv, fc) && al_equal(sv, sc))) ||
          (
            (al_bool(sp.has(fv)) && al_equal((sp.get(fv) ?? null), sv)) ||
            (al_bool((!(vs === null))) && (al_equal(sv, head(vs)) && al_equal(fv, nth(1n, vs))))
          )
        )
      )
    )
  );
}

/** Edge args equal across arms; a slow `(i 0)` may feed a `pwf_` writable-flag param (a conservative flag). */
// local
function xaAirR2u64EargsEq(fa: unknown, sa: unknown, ps: unknown, fc: unknown, sc: unknown, sp: unknown, vs: unknown, hcM: unknown): unknown {
  if (((fa === null) && (sa === null))) {
    return true;
  } else if (((fa === null) || (sa === null))) {
    return null;
  } else if ((al_truthy(xaAirR2u64OpEq(xaAirR2u64Cq(head(fa), hcM), xaAirR2u64Cq(head(sa), hcM), fc, sc, sp, vs)) ||
    (al_equal(head(sa), [sym("imm-i"), 0n]) &&
      pairp(ps) &&
      al_truthy((() => {
        const pn = al_str(xaAirVParamName(head(ps)));
        return (al_bool((al_len(pn) > 4n)) && al_equal(al_sub(pn, 0n, 4n), "pwf_"));
      })())))) {
    return xaAirR2u64EargsEq(tail(fa), tail(sa), (pairp(ps) ? tail(ps) : null), fc, sc, sp, vs, hcM);
  } else {
    return null;
  }
}

/** Terminator operands equal across arms (same targets; see `xa-air-r2u64-eargs-eq` / `xa-air-r2u64-op-eq`). */
// local
function xaAirR2u64TmEq(fo: unknown, so: unknown, fc: unknown, sc: unknown, sp: unknown, vs: unknown, hcM: unknown, blkidx: unknown, blocks: readonly unknown[]): unknown {
  if (((fo === null) && (so === null))) {
    return true;
  } else if (((fo === null) || (so === null))) {
    return null;
  } else if (al_eq(xaAirVOpTag(head(fo)), sym("blk-ref"))) {
    const tb = (blkidx.get(al_str(xaAirVOpArg1(head(fo)))) ?? null);
    return (
      (!(tb === null))
        ? (
          al_eq(xaAirVOpTag(head(so)), sym("blk-ref"))
            ? (
              al_equal(al_str(xaAirVOpArg1(head(fo))), al_str(xaAirVOpArg1(head(so))))
                ? (
                  al_truthy(xaAirR2u64EargsEq(xaAirVOpArg2(head(fo)), xaAirVOpArg2(head(so)), xaAirBlkParams(al_vec_ref(blocks, tb)), fc, sc, sp, vs, hcM))
                    ? xaAirR2u64TmEq(tail(fo), tail(so), fc, sc, sp, vs, hcM, blkidx, blocks)
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
  } else if (al_truthy(xaAirR2u64OpEq(xaAirR2u64Cq(head(fo), hcM), xaAirR2u64Cq(head(so), hcM), fc, sc, sp, vs))) {
    return xaAirR2u64TmEq(tail(fo), tail(so), fc, sc, sp, vs, hcM, blkidx, blocks);
  } else {
    return null;
  }
}

/**
 * True when guard arms `fb` (fast compare `fc` / store of `stv`) and `sb` (runtime slow path) reach the same
 * continuation once the compare/store is exact, so the guard may fold to `jump fb` (path-specialized arms keep guard).
 */
// local
function xaAirR2u64ArmsEqP(blocks: readonly unknown[], blkidx: unknown, fb: bigint, sb: bigint, fc: unknown, stv: unknown, defM: unknown, vbM: unknown, hcM: unknown): unknown {
  const fbk = al_vec_ref(blocks, fb);
  const sbk = al_vec_ref(blocks, sb);
  const fiv = xaAirBlkInsts(fbk);
  const siv = xaAirBlkInsts(sbk);
  const sc = xaAirR2u64SlowBool(siv, 0n, al_len(siv), null, null);
  const vs = ((stv === null) ? null : xaAirR2u64VsetCall(siv, 0n, al_len(siv)));
  const fm = ((stv === null) ? 0n : 2n);
  const sm = ((stv === null) ? 1n : 3n);
  const fs = xaAirR2u64ArmSels(fiv, 0n, al_len(fiv), fc, stv, fm, null, hcM, null);
  const ss = xaAirR2u64ArmSels(siv, 0n, al_len(siv), sc, null, sm, null, hcM, null);
  const ft = xaAirBlkTerm(fbk);
  const st = xaAirBlkTerm(sbk);
  const sp = (
    (al_eq(fs, sym("bad")) || al_eq(ss, sym("bad")))
      ? null
      : xaAirR2u64PairSels(fs, ss, new Map())
  );
  return (
    (!(sp === null))
      ? (
        (!(ft === null))
          ? (
            (!(st === null))
              ? (
                al_equal(al_str(xaAirTermOp(ft)), al_str(xaAirTermOp(st)))
                  ? (
                    ((fc === null) || (!(sc === null)))
                      ? (
                        al_truthy((
                          (stv === null)
                            ? true
                            : (
                              (!(vs === null))
                                ? xaAirR2u64StoreMatchP(fiv, 0n, al_len(fiv), stv, nth(1n, vs), nth(2n, vs), defM, vbM, hcM)
                                : null
                            )
                        ))
                          ? xaAirR2u64TmEq(xaAirTermArgs(ft), xaAirTermArgs(st), fc, sc, sp, vs, hcM, blkidx, blocks)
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

/** Guard blocks whose arms are equivalent: `b -> fb name` over `m` entries (`iset` 1 = vec-set entries). */
export function xaAirR2u64Eqb(ks: unknown, m: unknown, iset: bigint, blocks: readonly unknown[], blkidx: unknown, defM: unknown, vbM: unknown, hcM: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const e = (m.get(head(ks)) ?? null);
    const bo = ((iset === 1n) ? 2n : 9n);
    const b = nth(bo, e);
    const fb = nth(al_wrap((bo + 1n)), e);
    const sb = nth(al_wrap((bo + 2n)), e);
    const ok = xaAirR2u64ArmsEqP(blocks, blkidx, fb, sb, ((iset === 1n) ? null : nth(6n, e)), ((iset === 1n) ? nth(1n, e) : null), defM, vbM, hcM);
    return xaAirR2u64Eqb(tail(ks), m, iset, blocks, blkidx, defM, vbM, hcM, (al_truthy(ok) ? mapPut(acc, b, al_str(xaAirBlkName(al_vec_ref(blocks, fb)))) : acc));
  }
}

/** True when generic-compare operand `v` is a raw web member or a proven fixnum. */
// local
function xaAirR2u64FxopP(v: unknown, rmap: unknown, valtbl: unknown, hcM: unknown): unknown {
  return (
    (!(v === null))
      ? ((!pairp(v)) ? (rmap.has(v) ? true : xaAirR2u64ValFixP([sym("var"), v], valtbl, hcM)) : null)
      : null
  );
}

/** Counts `(var x)` operand uses in `ops` (edge args and switch arms included) into `m`. */
export function xaAirR2u64UcntOps(ops: unknown, m: unknown): unknown {
  if ((ops === null)) {
    return m;
  } else {
    const op = head(ops);
    const tg = xaAirVOpTag(op);
    if (al_eq(tg, sym("var"))) {
      const vn = xaAirVOpArg1(op);
      const c = (m.get(vn) ?? null);
      return xaAirR2u64UcntOps(tail(ops), mapPut(m, vn, ((c === null) ? 1n : al_wrap((c + 1n)))));
    } else if (al_eq(tg, sym("blk-ref"))) {
      return xaAirR2u64UcntOps(xaAppendFast(nth(2n, op), tail(ops)), m);
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirR2u64UcntOps(cons(nth(2n, op), tail(ops)), m);
    } else {
      return xaAirR2u64UcntOps(tail(ops), m);
    }
  }
}

/** Operand use counts over all instructions and terminators of `blocks[b..nb)`. */
export function xaAirR2u64UcntBlks(blocks: readonly unknown[], b: bigint, nb: bigint, i: bigint, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else if ((i >= al_len(xaAirBlkInsts(al_vec_ref(blocks, b))))) {
    const tm = xaAirBlkTerm(al_vec_ref(blocks, b));
    return xaAirR2u64UcntBlks(blocks, al_wrap((b + 1n)), nb, 0n, ((tm === null) ? m : xaAirR2u64UcntOps(xaAirTermArgs(tm), m)));
  } else {
    return xaAirR2u64UcntBlks(blocks, b, nb, al_wrap((i + 1n)), xaAirR2u64UcntOps(xaAirInstArgs(al_vec_ref(xaAirBlkInsts(al_vec_ref(blocks, b)), i)), m));
  }
}

/** Equivalent-arm generic-compare sites per guard `eqv`. */
export function xaAirR2u64Gvc(ks: unknown, gcM: unknown, eqb: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const e = nth(0n, (gcM.get(head(ks)) ?? null));
    const c = (acc.get(e) ?? null);
    return xaAirR2u64Gvc(tail(ks), gcM, eqb, (eqb.has(head(ks)) ? mapPut(acc, e, ((c === null) ? 1n : al_wrap((c + 1n)))) : acc));
  }
}

/**
 * Guard plan over equivalent-arm compare guards: fold (`jf`: `b -> fb name`) when both operands are exact; else drop
 * the exact operand's tag from a two-var guard (`go`: orv -> kept bits var) when its chain feeds only such branches.
 */
export function xaAirR2u64Gplan(ks: unknown, gcM: unknown, eqb: unknown, rmap: unknown, valtbl: unknown, hcM: unknown, defM: unknown, ucnt: unknown, vc: unknown, jf: unknown, go: unknown): unknown {
  if ((ks === null)) {
    return cons(jf, go);
  } else {
    const b = head(ks);
    const e = (gcM.get(b) ?? null);
    const eqv = nth(0n, e);
    const orv = nth(1n, e);
    const f0 = xaAirR2u64FxopP(nth(4n, e), rmap, valtbl, hcM);
    const f1 = ((nth(3n, e) === null) ? true : xaAirR2u64FxopP(nth(5n, e), rmap, valtbl, hcM));
    const andv = xaAirR2u64DefBin(defM, eqv, "l.eq", [sym("imm-i"), 0n]);
    const solo = (
      al_bool((!(andv === null))) &&
      (
        al_bool((!(orv === null))) &&
        (
          al_equal((ucnt.get(eqv) ?? null), (vc.get(eqv) ?? null)) &&
          (al_equal((ucnt.get(andv) ?? null), 1n) && al_equal((ucnt.get(orv) ?? null), 1n))
        )
      )
    );
    return xaAirR2u64Gplan(tail(ks), gcM, eqb, rmap, valtbl, hcM, defM, ucnt, vc, ((eqb.has(b) && al_truthy(f0) && al_truthy(f1)) ? mapPut(jf, b, (eqb.get(b) ?? null)) : jf), (((!eqb.has(b)) || (al_truthy(f0) && al_truthy(f1)) || (!al_truthy(solo))) ? go : (rmap.has(nth(4n, e)) ? mapPut(go, orv, nth(3n, e)) : (rmap.has(nth(5n, e)) ? mapPut(go, orv, nth(2n, e)) : go))));
  }
}

