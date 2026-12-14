// [Alien pure view (ts) | 95 fns, 0 structs | 0 effectful]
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
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Marks all vregs participating in a block's edge copies as cross-block so the fast allocator assigns them slots. */
export function xaAirRaFastMarkEcs(ecs: unknown, crossM: unknown): unknown {
  if ((ecs === null)) {
    return crossM;
  } else {
    const pairs = nth(1n, head(ecs));
    return xaAirRaFastMarkEcs(tail(ecs), xaAirRaFastMarkEcPairs(pairs, crossM));
  }
}

/** Adds both destination and source vregs of edge-copy pairs into the cross-block spill map. */
export function xaAirRaFastMarkEcPairs(pairs: unknown, crossM: unknown): unknown {
  if ((pairs === null)) {
    return crossM;
  } else {
    const p = head(pairs);
    const cm1 = mapPut(mapPut(crossM, tail(p), true), head(p), true);
    return xaAirRaFastMarkEcPairs(tail(pairs), cm1);
  }
}

/** Single-pass O(N) use scanner detecting cross-block, safepoint-crossing, and call-crossing vregs without liveness fixpoint. */
export function xaAirRaFastScanUses(uses: unknown, ipos: unknown, bid: unknown, spCnt: unknown, callCnt: unknown, defBlk: unknown, crossM: unknown, spCrossM: unknown, callCrossM: unknown, defSpM: unknown, defCallM: unknown, fixedM: unknown, spans: unknown): unknown {
  if ((uses === null)) {
    return [crossM, spCrossM, callCrossM, fixedM, spans];
  } else {
    const u = head(uses);
    const vid = al_vec_ref(u, 1n);
    const con = al_vec_ref(u, 2n);
    const db = (defBlk.get(vid) ?? null);
    const crossP = (al_bool((db === null)) || al_bool((!(db === bid))));
    const cm1 = (al_truthy(crossP) ? mapPut(crossM, vid, true) : crossM);
    const dsp = (defSpM.get(vid) ?? null);
    const dc = (defCallM.get(vid) ?? null);
    const spm1 = (((!(dsp === null)) && (spCnt > dsp)) ? mapPut(spCrossM, vid, true) : spCrossM);
    const clm1 = (((!(dc === null)) && (callCnt > dc)) ? mapPut(callCrossM, vid, true) : callCrossM);
    const fm1 = (
      (pairp(con) && al_eq(head(con), sym("fixed")) && (!fixedM.has(vid)))
        ? mapPut(fixedM, vid, nth(1n, con))
        : fixedM
    );
    const sp1 = xaAirRaIvExtendSpan(vid, ipos, spans);
    return xaAirRaFastScanUses(tail(uses), ipos, bid, spCnt, callCnt, defBlk, cm1, spm1, clm1, defSpM, defCallM, fm1, sp1);
  }
}

/** Single-pass O(N) def scanner recording defining block, safepoint/call counters, arena region, and non-SSA redefinitions. */
export function xaAirRaFastScanDefs(defs: unknown, ipos: unknown, bid: unknown, spCnt: unknown, callCnt: unknown, curRid: unknown, defBlk: unknown, crossM: unknown, defSpM: unknown, defCallM: unknown, arenaM: unknown, fixedM: unknown, spans: unknown): unknown {
  if ((defs === null)) {
    return [defBlk, crossM, defSpM, defCallM, arenaM, fixedM, spans];
  } else {
    const d = head(defs);
    const vid = al_vec_ref(d, 1n);
    const con = al_vec_ref(d, 2n);
    const dpos = (al_eq(con, sym("early")) ? ipos : al_wrap((ipos + 1n)));
    const cm1 = (defBlk.has(vid) ? mapPut(crossM, vid, true) : crossM);
    const db1 = mapPut(defBlk, vid, bid);
    const dsp1 = mapPut(defSpM, vid, spCnt);
    const dc1 = mapPut(defCallM, vid, callCnt);
    const am1 = ((!(curRid === null)) ? mapPut(arenaM, vid, curRid) : arenaM);
    const fm1 = (
      (pairp(con) && al_eq(head(con), sym("fixed")) && (!fixedM.has(vid)))
        ? mapPut(fixedM, vid, nth(1n, con))
        : fixedM
    );
    const sp1 = xaAirRaIvExtendSpan(vid, dpos, spans);
    return xaAirRaFastScanDefs(tail(defs), ipos, bid, spCnt, callCnt, curRid, db1, cm1, dsp1, dc1, am1, fm1, sp1);
  }
}

/** Scans one block's instructions in O(N) to gather spans, crossing flags, flag ranges, safepoints, calls, and arena exits. */
export function xaAirRaFastScanInsts(minsts: unknown, i: unknown, n: unknown, blkStart: unknown, bid: unknown, idMap: unknown, spCnt: unknown, callCnt: unknown, astk: unknown, flagOpen: unknown, defBlk: unknown, crossM: unknown, spCrossM: unknown, callCrossM: unknown, defSpM: unknown, defCallM: unknown, arenaM: unknown, fixedM: unknown, spans: unknown, frAcc: unknown, spAcc: unknown, callAcc: unknown, clobAcc: unknown, aeAcc: unknown, fclobAcc: unknown): unknown {
  if ((i >= n)) {
    const blkEnd = al_wrap((blkStart + al_wrap((2n * al_wrap((n + 1n))))));
    const frAcc1 = ((flagOpen === null) ? frAcc : cons(cons(flagOpen, blkEnd), frAcc));
    return [
      blkEnd,
      defBlk,
      crossM,
      spCrossM,
      callCrossM,
      defSpM,
      defCallM,
      arenaM,
      fixedM,
      spans,
      frAcc1,
      spAcc,
      callAcc,
      clobAcc,
      aeAcc,
      fclobAcc
    ];
  } else {
    const ipos = al_wrap((blkStart + al_wrap((2n * al_wrap((i + 1n))))));
    const mi = al_vec_ref(minsts, i);
    const uses = al_vec_ref(mi, 1n);
    const defs = al_vec_ref(mi, 2n);
    const clobs = al_vec_ref(mi, 3n);
    const fl = al_vec_ref(mi, 4n);
    const tcallP = (((fl & 3n) === 0n) ? null : xaAirVTailcallOpP(al_vec_ref(mi, 0n)));
    const spP = (al_bool((!al_truthy(tcallP))) && al_bool((!((fl & 1n) === 0n))));
    const callP = (al_bool((!al_truthy(tcallP))) && al_bool((!((fl & 2n) === 0n))));
    const fdefP = al_bool((!((fl & 4n) === 0n)));
    const fuseP = al_bool((!((fl & 8n) === 0n)));
    const aenterP = al_bool((!((fl & 16n) === 0n)));
    const aexitP = al_bool((!((fl & 32n) === 0n)));
    const fclobAcc1 = (
      ((!(flagOpen === null)) &&
        (!al_truthy(fuseP)) &&
        (al_truthy(fdefP) || al_truthy(callP) || al_truthy(xaAirRaInListP("flags", clobs))))
        ? cons(ipos, fclobAcc)
        : fclobAcc
    );
    const frAcc1 = ((al_truthy(fuseP) && (!(flagOpen === null))) ? cons(cons(flagOpen, ipos), frAcc) : frAcc);
    const flagOpen1 = (al_truthy(fdefP) ? ipos : (al_truthy(fuseP) ? null : flagOpen));
    const ur = xaAirRaFastScanUses(uses, ipos, bid, spCnt, callCnt, defBlk, crossM, spCrossM, callCrossM, defSpM, defCallM, fixedM, spans);
    const cross1 = nth(0n, ur);
    const spCross1 = nth(1n, ur);
    const callCross1 = nth(2n, ur);
    const fixed1 = nth(3n, ur);
    const spans1 = nth(4n, ur);
    const spCnt1 = (al_truthy(spP) ? al_wrap((spCnt + 1n)) : spCnt);
    const callCnt1 = (al_truthy(callP) ? al_wrap((callCnt + 1n)) : callCnt);
    const closingRid = ((al_truthy(aexitP) && pairp(astk)) ? head(astk) : null);
    const astkAfterExit = ((al_truthy(aexitP) && pairp(astk)) ? tail(astk) : astk);
    const defRid = (pairp(astkAfterExit) ? head(astkAfterExit) : null);
    const dr = xaAirRaFastScanDefs(defs, ipos, bid, spCnt1, callCnt1, defRid, defBlk, cross1, defSpM, defCallM, arenaM, fixed1, spans1);
    const defBlk1 = nth(0n, dr);
    const cross2 = nth(1n, dr);
    const defSp1 = nth(2n, dr);
    const defCall1 = nth(3n, dr);
    const arena1 = nth(4n, dr);
    const fixed2 = nth(5n, dr);
    const spans2 = nth(6n, dr);
    const astkNext = (
      al_truthy(aenterP)
        ? (() => {
          const rid0 = (idMap.get(xaAirRaArenaIdKey(bid, i)) ?? null);
          return cons(((rid0 === null) ? 1n : rid0), astkAfterExit);
        })()
        : astkAfterExit
    );
    const spAcc1 = (al_truthy(spP) ? cons(ipos, spAcc) : spAcc);
    const callAcc1 = (al_truthy(callP) ? cons(ipos, callAcc) : callAcc);
    const clobAcc1 = ((clobs === null) ? clobAcc : cons(cons(ipos, clobs), clobAcc));
    const aeAcc1 = (al_truthy(aexitP) ? cons([ipos, xaAirRaLivOpndsVids(defs, null), closingRid], aeAcc) : aeAcc);
    return xaAirRaFastScanInsts(minsts, al_wrap((i + 1n)), n, blkStart, bid, idMap, spCnt1, callCnt1, astkNext, flagOpen1, defBlk1, cross2, spCross1, callCross1, defSp1, defCall1, arena1, fixed2, spans2, frAcc1, spAcc1, callAcc1, clobAcc1, aeAcc1, fclobAcc1);
  }
}

/** Marks block parameters as cross-block (forcing dedicated slots) and records their entry spans and arena region. */
export function xaAirRaFastScanParams(params: unknown, bid: unknown, spCnt: unknown, callCnt: unknown, blkStart: unknown, inRid: unknown, defBlk: unknown, crossM: unknown, defSpM: unknown, defCallM: unknown, arenaM: unknown, spans: unknown): unknown {
  if ((params === null)) {
    return [defBlk, crossM, defSpM, defCallM, arenaM, spans];
  } else {
    const vid = head(params);
    const sp1 = xaAirRaIvExtendSpan(vid, blkStart, xaAirRaIvExtendSpan(vid, al_wrap((blkStart + 1n)), spans));
    return xaAirRaFastScanParams(tail(params), bid, spCnt, callCnt, blkStart, inRid, mapPut(defBlk, vid, bid), mapPut(crossM, vid, true), mapPut(defSpM, vid, spCnt), mapPut(defCallM, vid, callCnt), ((!(inRid === null)) ? mapPut(arenaM, vid, inRid) : arenaM), sp1);
  }
}

/** Walks blocks in RPO order to collect all single-pass metadata needed by the O(N) fast allocator. */
export function xaAirRaFastScanBlks(blks: unknown, ord: unknown, idMap: unknown, arenaIn: unknown, curPos: unknown, defBlk: unknown, crossM: unknown, spCrossM: unknown, callCrossM: unknown, defSpM: unknown, defCallM: unknown, arenaM: unknown, fixedM: unknown, spans: unknown, frAcc: unknown, spAcc: unknown, callAcc: unknown, clobAcc: unknown, aeAcc: unknown, fclobAcc: unknown, blkSpans: unknown): unknown {
  if ((ord === null)) {
    return [
      defBlk,
      crossM,
      spCrossM,
      callCrossM,
      arenaM,
      fixedM,
      spans,
      reverse(frAcc),
      reverse(spAcc),
      reverse(callAcc),
      reverse(clobAcc),
      reverse(aeAcc),
      reverse(fclobAcc),
      blkSpans
    ];
  } else {
    const bid = head(ord);
    const blk = al_vec_ref(blks, bid);
    const blkStart = curPos;
    const astk = (arenaIn.get(bid) ?? null);
    const inRid = (pairp(astk) ? head(astk) : null);
    const pr = xaAirRaFastScanParams(al_vec_ref(blk, 3n), bid, 0n, 0n, blkStart, inRid, defBlk, crossM, defSpM, defCallM, arenaM, spans);
    const cm1 = xaAirRaFastMarkEcs(al_vec_ref(blk, 6n), nth(1n, pr));
    const minsts = al_vec_ref(blk, 4n);
    const ir = xaAirRaFastScanInsts(minsts, 0n, al_len(minsts), blkStart, bid, idMap, 0n, 0n, astk, null, nth(0n, pr), cm1, spCrossM, callCrossM, nth(2n, pr), nth(3n, pr), nth(4n, pr), fixedM, nth(5n, pr), frAcc, spAcc, callAcc, clobAcc, aeAcc, fclobAcc);
    const blkEnd = nth(0n, ir);
    const bs1 = mapPut(blkSpans, bid, cons(blkStart, blkEnd));
    return xaAirRaFastScanBlks(blks, tail(ord), idMap, arenaIn, blkEnd, nth(1n, ir), nth(2n, ir), nth(3n, ir), nth(4n, ir), nth(5n, ir), nth(6n, ir), nth(7n, ir), nth(8n, ir), nth(9n, ir), nth(10n, ir), nth(11n, ir), nth(12n, ir), nth(13n, ir), nth(14n, ir), nth(15n, ir), bs1);
  }
}

/** Pops the next unclobbered local scratch/FP register from a block's per-block register pool. */
export function xaAirRaFastPickLocal(pool: unknown, s: unknown, e: unknown, clobMap: unknown): unknown {
  if ((pool === null)) {
    return null;
  } else {
    const r = head(pool);
    if (al_truthy(xaAirRaRegClobberedP(r, s, e, clobMap))) {
      return xaAirRaFastPickLocal(tail(pool), s, e, clobMap);
    } else {
      return cons(r, tail(pool));
    }
  }
}

/** Assigns dedicated spill slots to cross-block/safepoint/call vregs and unique per-block scratch/FP regs to block-local vregs. */
export function xaAirRaFastAssignSafe(vregs: unknown, i: unknown, n: unknown, target: unknown, crossM: unknown, spCrossM: unknown, callCrossM: unknown, arenaM: unknown, fixedM: unknown, spans: unknown, defBlk: unknown, clobMap: unknown, allowGcP: unknown, locMap: unknown, gcNext: unknown, rawNext: unknown, rawSizes: unknown, ivAcc: unknown, blkPools: unknown): unknown {
  if ((i >= n)) {
    return [locMap, gcNext, rawNext, rawSizes, reverse(ivAcc)];
  } else {
    const vr = al_vec_ref(vregs, i);
    const vid = al_vec_ref(vr, 0n);
    const rep = al_vec_ref(vr, 2n);
    const rk = xaAirRaRepKind(rep);
    const sph = (spans.get(vid) ?? null);
    const s = ((sph === null) ? -1n : head(sph));
    const e = ((sph === null) ? -1n : tail(sph));
    const crossBlkP = al_bool(crossM.has(vid));
    const crossSpP = (al_truthy(crossBlkP) ? crossBlkP : al_bool(spCrossM.has(vid)));
    const crossCallP = (al_truthy(crossBlkP) ? crossBlkP : al_bool(callCrossM.has(vid)));
    const abRid = (arenaM.get(vid) ?? null);
    const fixed = (fixedM.get(vid) ?? null);
    const iv = [vid, rep, s, e, crossSpP, crossCallP, fixed, null, abRid, crossBlkP, null, sym("span")];
    const myBlk0 = (defBlk.get(vid) ?? null);
    const myBlk = ((myBlk0 === null) ? -1n : myBlk0);
    const ph = (blkPools.get(myBlk) ?? null);
    const lscr = ((ph === null) ? xaAirRaTgtScratch(target) : head(ph));
    const lfp = ((ph === null) ? xaAirRaTgtFp(target) : tail(ph));
    if ((al_truthy(crossBlkP) || al_truthy(crossSpP) || al_truthy(crossCallP) || (s < 0n))) {
      if ((al_truthy(allowGcP) && al_eq(rk, sym("val")))) {
        return xaAirRaFastAssignSafe(vregs, al_wrap((i + 1n)), n, target, crossM, spCrossM, callCrossM, arenaM, fixedM, spans, defBlk, clobMap, allowGcP, mapPut(locMap, vid, [sym("gc-slot"), gcNext]), al_wrap((gcNext + 1n)), rawNext, rawSizes, cons(iv, ivAcc), blkPools);
      } else {
        const sz = (al_eq(rk, sym("simd")) ? 16n : 8n);
        return xaAirRaFastAssignSafe(vregs, al_wrap((i + 1n)), n, target, crossM, spCrossM, callCrossM, arenaM, fixedM, spans, defBlk, clobMap, allowGcP, mapPut(locMap, vid, [sym("raw-slot"), rawNext]), gcNext, al_wrap((rawNext + 1n)), mapPut(rawSizes, rawNext, sz), cons(iv, ivAcc), blkPools);
      }
    } else if ((al_eq(rk, sym("fp")) || al_eq(rk, sym("simd")))) {
      const pick = xaAirRaFastPickLocal(lfp, s, e, clobMap);
      if ((!(pick === null))) {
        return xaAirRaFastAssignSafe(vregs, al_wrap((i + 1n)), n, target, crossM, spCrossM, callCrossM, arenaM, fixedM, spans, defBlk, clobMap, allowGcP, mapPut(locMap, vid, head(pick)), gcNext, rawNext, rawSizes, cons(iv, ivAcc), mapPut(blkPools, myBlk, cons(lscr, tail(pick))));
      } else {
        const sz = (al_eq(rk, sym("simd")) ? 16n : 8n);
        return xaAirRaFastAssignSafe(vregs, al_wrap((i + 1n)), n, target, crossM, spCrossM, callCrossM, arenaM, fixedM, spans, defBlk, clobMap, allowGcP, mapPut(locMap, vid, [sym("raw-slot"), rawNext]), gcNext, al_wrap((rawNext + 1n)), mapPut(rawSizes, rawNext, sz), cons(iv, ivAcc), blkPools);
      }
    } else {
      const pick = xaAirRaFastPickLocal(lscr, s, e, clobMap);
      if ((!(pick === null))) {
        return xaAirRaFastAssignSafe(vregs, al_wrap((i + 1n)), n, target, crossM, spCrossM, callCrossM, arenaM, fixedM, spans, defBlk, clobMap, allowGcP, mapPut(locMap, vid, head(pick)), gcNext, rawNext, rawSizes, cons(iv, ivAcc), mapPut(blkPools, myBlk, cons(tail(pick), lfp)));
      } else if ((al_truthy(allowGcP) && al_eq(rk, sym("val")))) {
        return xaAirRaFastAssignSafe(vregs, al_wrap((i + 1n)), n, target, crossM, spCrossM, callCrossM, arenaM, fixedM, spans, defBlk, clobMap, allowGcP, mapPut(locMap, vid, [sym("gc-slot"), gcNext]), al_wrap((gcNext + 1n)), rawNext, rawSizes, cons(iv, ivAcc), blkPools);
      } else {
        return xaAirRaFastAssignSafe(vregs, al_wrap((i + 1n)), n, target, crossM, spCrossM, callCrossM, arenaM, fixedM, spans, defBlk, clobMap, allowGcP, mapPut(locMap, vid, [sym("raw-slot"), rawNext]), gcNext, al_wrap((rawNext + 1n)), mapPut(rawSizes, rawNext, 8n), cons(iv, ivAcc), blkPools);
      }
    }
  }
}

/** Strict O(N) fallback/sandbox register allocator requiring no backward liveness iteration while preserving all GC/ABI invariants. */
export function xaAirRaAllocateFastOpts(mfn: unknown, target: unknown, needMovesP: unknown): unknown {
  const blks = al_vec_ref(mfn, 3n);
  const vregs = al_vec_ref(mfn, 2n);
  const order = xaAirRaLinOrder(mfn);
  const acfg = xaAirRaComputeArenaCfg(blks, order);
  const idMap = head(acfg);
  const arenaIn = tail(acfg);
  const scan = xaAirRaFastScanBlks(blks, order, idMap, arenaIn, 0n, new Map(), new Map(), new Map(), new Map(), new Map(), new Map(), new Map(), new Map(), new Map(), null, null, null, null, null, null, new Map());
  const defBlk = nth(0n, scan);
  const crossM = nth(1n, scan);
  const spCrossM = nth(2n, scan);
  const callCrossM = nth(3n, scan);
  const arenaM = nth(4n, scan);
  const fixedM = nth(5n, scan);
  const spans = nth(6n, scan);
  const frList = nth(7n, scan);
  const spList = nth(8n, scan);
  const callList = nth(9n, scan);
  const clobList = nth(10n, scan);
  const aeList = nth(11n, scan);
  const fclobList = nth(12n, scan);
  const blkSpans = nth(13n, scan);
  const clobMap = xaAirRaBuildClobMap(target, spList, callList, clobList);
  const csps = xaAirRaCspPositions(order, blks, blkSpans, null);
  const allowGcP = xaAirRaAllowGcSpillP(mfn, true, spList);
  const ares = xaAirRaFastAssignSafe(vregs, 0n, al_len(vregs), target, crossM, spCrossM, callCrossM, arenaM, fixedM, spans, defBlk, clobMap, allowGcP, new Map(), 0n, 0n, new Map(), null, new Map());
  const ivs = nth(4n, ares);
  const ivinfo = [
    sym("ra-ivinfo"),
    ivs,
    frList,
    spList,
    callList,
    clobList,
    aeList,
    blkSpans,
    new Map(),
    fclobList,
    csps
  ];
  return xaAirRaFinalizeFrameAndResOpts(
    sym("fast"),
    mfn,
    target,
    order,
    ivinfo,
    ivs,
    nth(0n, ares),
    nth(1n, ares),
    nth(2n, ares),
    nth(3n, ares),
    null,
    needMovesP
  );
}

/** Fast O(N) sandbox register allocator entry point with move-list generation enabled. */
export function xaAirRaAllocateFast(mfn: unknown, target: unknown): unknown {
  return xaAirRaAllocateFastOpts(mfn, target, true);
}

/**
 * Note: val in raw-slot is ONLY permitted when (not counted-p) (leaf/noalloc with zero safepoints & zero catch)
 * Raw values (raw-int/fp/simd) crossing EITHER safepoint OR call may NEVER use scratch or fp!
 */
export function xaAirRaChkLocAllowedP(rk: unknown, crossSp: unknown, crossCall: unknown, countedP: unknown, loc: unknown, target: unknown): unknown {
  if (al_eq(rk, sym("val"))) {
    if (al_truthy(xaAirRaGcSlotP(loc))) {
      return countedP;
    } else if (al_truthy(xaAirRaRawSlotP(loc))) {
      return al_bool((!al_truthy(countedP)));
    } else if (stringp(loc)) {
      const cls = xaAirRaTgtRegClass(target, loc);
      if (al_eq(cls, sym("root"))) {
        return true;
      } else if (al_eq(cls, sym("scratch"))) {
        return (al_bool((!al_truthy(crossSp))) && al_bool((!al_truthy(crossCall))));
      } else {
        return null;
      }
    } else {
      return null;
    }
  } else if (al_eq(rk, sym("raw-int"))) {
    if (al_truthy(xaAirRaRawSlotP(loc))) {
      return true;
    } else if (al_truthy(xaAirRaGcSlotP(loc))) {
      return null;
    } else if (stringp(loc)) {
      const cls = xaAirRaTgtRegClass(target, loc);
      if (al_eq(cls, sym("rawsave"))) {
        return true;
      } else if (al_eq(cls, sym("root"))) {
        return al_bool((!al_truthy(countedP)));
      } else if (al_eq(cls, sym("scratch"))) {
        return (al_bool((!al_truthy(crossSp))) && al_bool((!al_truthy(crossCall))));
      } else {
        return null;
      }
    } else {
      return null;
    }
  } else if (al_eq(rk, sym("fp"))) {
    if (al_truthy(xaAirRaRawSlotP(loc))) {
      return true;
    } else if (al_truthy(xaAirRaGcSlotP(loc))) {
      return null;
    } else if (stringp(loc)) {
      const cls = xaAirRaTgtRegClass(target, loc);
      if (al_eq(cls, sym("fpsave"))) {
        return true;
      } else if (al_eq(cls, sym("fp"))) {
        return (al_bool((!al_truthy(crossSp))) && al_bool((!al_truthy(crossCall))));
      } else {
        return null;
      }
    } else {
      return null;
    }
  } else if (al_eq(rk, sym("simd"))) {
    if (al_truthy(xaAirRaRawSlotP(loc))) {
      return true;
    } else if (al_truthy(xaAirRaGcSlotP(loc))) {
      return null;
    } else if (stringp(loc)) {
      const cls = xaAirRaTgtRegClass(target, loc);
      return (al_eq(cls, sym("fp")) && (al_bool((!al_truthy(crossSp))) && al_bool((!al_truthy(crossCall)))));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Builds a set map of physical register names listed in `saved-roots` (unwrapping `(slot . reg)` pairs when counted). */
export function xaAirRaChkSavedRootsSet(savedRoots: unknown, countedP: unknown, m: unknown): unknown {
  if ((savedRoots === null)) {
    return m;
  } else {
    const it = head(savedRoots);
    const r = ((al_truthy(countedP) && pairp(it)) ? tail(it) : it);
    return xaAirRaChkSavedRootsSet(tail(savedRoots), countedP, mapPut(m, r, true));
  }
}

/** Verifies that every required callee-saved register (e.g. under `has-catch`) is present in the result's saved set. */
export function xaAirRaChkAllPresent(regs: unknown, savedM: unknown, label: unknown, errs: unknown): unknown {
  if ((regs === null)) {
    return errs;
  } else {
    const r = head(regs);
    if ((!savedM.has(r))) {
      return xaAirRaChkAllPresent(tail(regs), savedM, label, cons((label + (": missing saved reg " + r)), errs));
    } else {
      return xaAirRaChkAllPresent(tail(regs), savedM, label, errs);
    }
  }
}

/** Verifies exact element-by-element agreement between the result's `loc-vec` and `loc-map`. */
export function xaAirRaChkLocVec(vregs: unknown, i: unknown, n: unknown, locVec: unknown, locMap: unknown, errs: unknown): unknown {
  if ((i >= n)) {
    return errs;
  } else {
    const vid = al_vec_ref(al_vec_ref(vregs, i), 0n);
    const mloc = (locMap.get(vid) ?? null);
    const vloc = al_vec_ref(locVec, i);
    if (al_equal(mloc, vloc)) {
      return xaAirRaChkLocVec(vregs, al_wrap((i + 1n)), n, locVec, locMap, errs);
    } else {
      return xaAirRaChkLocVec(vregs, al_wrap((i + 1n)), n, locVec, locMap, cons(("loc-vec mismatch at index " + al_str(i)), errs));
    }
  }
}

/** Audits every interval for completeness, R1/R2 legality, must-spill, R4 callee-save/GC-slot bounds, clobbers, and overlap buckets. */
export function xaAirRaChkIvsLoop(ivs: unknown, locMap: unknown, target: unknown, countedP: unknown, kRoots: unknown, nGcSlots: unknown, savedRootM: unknown, savedRawM: unknown, savedFpM: unknown, clobMap: unknown, buckets: unknown, rawSizes: unknown, errs: unknown): unknown {
  if ((ivs === null)) {
    return [buckets, rawSizes, errs];
  } else {
    const iv = head(ivs);
    const vid = al_vec_ref(iv, 0n);
    const rk = xaAirRaRepKind(al_vec_ref(iv, 1n));
    const s = al_vec_ref(iv, 2n);
    const e = al_vec_ref(iv, 3n);
    const crossSp = al_vec_ref(iv, 4n);
    const crossCall = al_vec_ref(iv, 5n);
    const mustSpill = al_vec_ref(iv, 9n);
    const loc = (locMap.get(vid) ?? null);
    if ((loc === null)) {
      return xaAirRaChkIvsLoop(tail(ivs), locMap, target, countedP, kRoots, nGcSlots, savedRootM, savedRawM, savedFpM, clobMap, buckets, rawSizes, cons(("missing allocation for vreg " + al_str(vid)), errs));
    } else {
      const errs1 = (
        (stringp(loc) &&
          (al_truthy(xaAirRaTgtIsPinnedP(target, loc)) || al_truthy(xaAirRaTgtIsReservedP(target, loc))))
          ? cons(("pinned/reserved reg assigned to vreg " + (al_str(vid) + (": " + loc))), errs)
          : errs
      );
      const errs2 = (
        (!(al_truthy(xaAirRaChkLocAllowedP(rk, crossSp, crossCall, countedP, loc, target))))
          ? cons(("R1/R2 violation on vreg " + (al_str(vid) + (" loc=" + formatSexp(loc)))), errs1)
          : errs1
      );
      const errs3 = (
        (al_truthy(mustSpill) && (!al_truthy(xaAirRaAnySlotP(loc))))
          ? cons(("catch handler live-in not spilled for vreg " + al_str(vid)), errs2)
          : errs2
      );
      const errs4 = (
        stringp(loc)
          ? ((al_truthy(xaAirRaTgtIsRootP(target, loc)) && (!savedRootM.has(loc))) ? cons(("R4 violation: used root reg not in saved-roots: " + loc), errs3) : ((al_truthy(xaAirRaTgtIsRawsaveP(target, loc)) && (!savedRawM.has(loc))) ? cons(("used rawsave reg not in saved-rawsave: " + loc), errs3) : ((al_truthy(xaAirRaTgtIsFpsaveP(target, loc)) && (!savedFpM.has(loc))) ? cons(("used fpsave reg not in saved-fpsave: " + loc), errs3) : errs3)))
          : errs3
      );
      const errs5 = (
        (al_truthy(xaAirRaGcSlotP(loc)) &&
          ((!al_truthy(countedP)) || (nth(1n, loc) < kRoots) || (nth(1n, loc) >= nGcSlots)))
          ? cons(("R4 violation: gc-slot out of range or collides with saved-roots: " + formatSexp(loc)), errs4)
          : errs4
      );
      const errs6 = (
        (stringp(loc) && (s >= 0n) && al_truthy(xaAirRaIvClobberedP(loc, iv, clobMap)))
          ? cons(("clobber violation on vreg " + (al_str(vid) + (" reg=" + loc))), errs5)
          : errs5
      );
      const rawSizes1 = (
        al_truthy(xaAirRaRawSlotP(loc))
          ? (() => {
            const slot = nth(1n, loc);
            const sz = (al_eq(rk, sym("simd")) ? 16n : 8n);
            const prevSz0 = (rawSizes.get(slot) ?? null);
            const prevSz = ((prevSz0 === null) ? 0n : prevSz0);
            if ((sz > prevSz)) {
              return mapPut(rawSizes, slot, sz);
            } else {
              return rawSizes;
            }
          })()
          : rawSizes
      );
      const buckets1 = (
        ((s >= 0n) && (!stringp(loc)))
          ? (() => {
            const cur = (buckets.get(loc) ?? null);
            return mapPut(buckets, loc, cons(iv, cur));
          })()
          : buckets
      );
      return xaAirRaChkIvsLoop(tail(ivs), locMap, target, countedP, kRoots, nGcSlots, savedRootM, savedRawM, savedFpM, clobMap, buckets1, rawSizes1, errs6);
    }
  }
}

/** Filters `act` down to intervals still unexpired at `s` (`end >= s`, order unimportant for set-wise checks). */
// local
function xaAirRaChkActLive(act: unknown, s: bigint, acc: unknown): unknown {
  if ((act === null)) {
    return acc;
  } else if ((al_vec_ref(head(act), 3n) >= s)) {
    return xaAirRaChkActLive(tail(act), s, cons(head(act), acc));
  } else {
    return xaAirRaChkActLive(tail(act), s, acc);
  }
}

/** Checks `cur` (ranges `crs`) against every unexpired interval in `act` for exact range overlap on `loc`. */
// local
function xaAirRaChkActErrs(act: unknown, cur: unknown, crs: unknown, loc: unknown, adjM: unknown, ccm: unknown, errs: unknown): unknown {
  if ((act === null)) {
    return errs;
  } else {
    const p = head(act);
    const ov = (
      al_truthy(xaAirRaRangesMeetP(xaAirRaIvRanges(p), crs))
        ? (
          al_bool((!((al_vec_ref(cur, 2n) === al_vec_ref(p, 3n)) &&
            adjM.has(cons(al_vec_ref(cur, 0n), al_vec_ref(p, 0n)))))) &&
          al_bool((!((!(ccm === null)) &&
            (xaAirRaChkCls(al_vec_ref(cur, 0n), ccm) === xaAirRaChkCls(al_vec_ref(p, 0n), ccm)))))
        )
        : null
    );
    return xaAirRaChkActErrs(tail(act), cur, crs, loc, adjM, ccm, (
      al_truthy(ov)
        ? cons(
          ("overlap at loc " + (formatSexp(loc) + (" between vregs " + (al_str(al_vec_ref(p, 0n)) + (" and " + al_str(al_vec_ref(cur, 0n))))))),
          errs
        )
        : errs
    ));
  }
}

/** Checks a location's start-sorted interval list for exact live-range overlaps (tolerating edge-copy touches and copy classes). */
export function xaAirRaChkBucketSorted(sortedIvs: unknown, act: unknown, loc: unknown, adjM: unknown, ccm: unknown, errs: unknown): unknown {
  if ((sortedIvs === null)) {
    return errs;
  } else {
    const cur = head(sortedIvs);
    const act1 = xaAirRaChkActLive(act, al_vec_ref(cur, 2n), null);
    const errs1 = xaAirRaChkActErrs(act1, cur, xaAirRaIvRanges(cur), loc, adjM, ccm, errs);
    return xaAirRaChkBucketSorted(tail(sortedIvs), cons(cur, act1), loc, adjM, ccm, errs1);
  }
}

/** Collects `(param . source)` pairs of every block's edge copies (self-copies skipped). */
export function xaAirRaChkAdjPairs(pairs: unknown, m: unknown): unknown {
  if ((pairs === null)) {
    return m;
  } else if ((head(head(pairs)) === tail(head(pairs)))) {
    return xaAirRaChkAdjPairs(tail(pairs), m);
  } else {
    return xaAirRaChkAdjPairs(tail(pairs), mapPut(m, cons(head(head(pairs)), tail(head(pairs))), true));
  }
}

/** Builds the `(param . source)` edge-copy pair set over all blocks. */
export function xaAirRaChkAdjBlks(blks: unknown, i: unknown, n: unknown, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    return xaAirRaChkAdjBlks(blks, al_wrap((i + 1n)), n, xaAirRaChkAdjEcs(al_vec_ref(al_vec_ref(blks, i), 6n), m));
  }
}

/** Adds one block's edge-copy lists to the pair set. */
export function xaAirRaChkAdjEcs(ecs: unknown, m: unknown): unknown {
  if ((ecs === null)) {
    return m;
  } else {
    return xaAirRaChkAdjEcs(tail(ecs), xaAirRaChkAdjPairs(nth(1n, head(ecs)), m));
  }
}

/** Runs non-overlap verification across every physical register and stack slot bucket. */
export function xaAirRaChkAllBuckets(keys: unknown, buckets: unknown, adjM: unknown, ccm: unknown, errs: unknown): unknown {
  if ((keys === null)) {
    return errs;
  } else {
    const loc = head(keys);
    const sorted = xaAirRaSort((buckets.get(loc) ?? null), sym("iv-start"));
    return xaAirRaChkAllBuckets(tail(keys), buckets, adjM, ccm, xaAirRaChkBucketSorted(sorted, null, loc, adjM, ccm, errs));
  }
}

/** Verifies that counted-frame `saved-roots` occupy contiguous GC slot indices `0..k-1` in order. */
export function xaAirRaChkSavedRootSlotsOrder(savedRoots: unknown, idx: unknown, errs: unknown): unknown {
  if ((savedRoots === null)) {
    return errs;
  } else {
    const it = head(savedRoots);
    if ((pairp(it) && (head(it) === idx))) {
      return xaAirRaChkSavedRootSlotsOrder(tail(savedRoots), al_wrap((idx + 1n)), errs);
    } else {
      return xaAirRaChkSavedRootSlotsOrder(tail(savedRoots), al_wrap((idx + 1n)), cons(("R4 violation: saved-root slot mismatch at index " + al_str(idx)), errs));
    }
  }
}

/** Verifies that every pre/post move emitted inside a live hardware condition-flag range is marked `mov-noflags`. */
export function xaAirRaChkMovesFlags(moves: unknown, flagRanges: unknown, errs: unknown): unknown {
  if ((moves === null)) {
    return errs;
  } else {
    const mv = head(moves);
    const pos = nth(0n, mv);
    const kind = nth(2n, mv);
    const inFlFlag = nth(5n, mv);
    const flav = nth(6n, mv);
    const isPre = (al_eq(kind, sym("reload")) || (al_eq(kind, sym("fixup-in")) || al_eq(kind, sym("tied-copy"))));
    const needNoflags = (al_truthy(isPre) ? xaAirRaInFlagPreP(pos, flagRanges) : xaAirRaInFlagPostP(pos, flagRanges));
    if ((al_truthy(needNoflags) && ((!al_truthy(inFlFlag)) || (!(al_eq(flav, sym("mov-noflags"))))))) {
      return xaAirRaChkMovesFlags(tail(moves), flagRanges, cons(("flag-liveness violation at pos " + al_str(pos)), errs));
    } else {
      return xaAirRaChkMovesFlags(tail(moves), flagRanges, errs);
    }
  }
}

/** Reports any MIR instruction recorded as illegally clobbering hardware flags inside an open flag-live range. */
export function xaAirRaChkFlagClobs(fclobs: unknown, errs: unknown): unknown {
  if ((fclobs === null)) {
    return errs;
  } else {
    return xaAirRaChkFlagClobs(tail(fclobs), cons(("flag-clobbering MIR op inside flag-live range at pos " + al_str(head(fclobs))), errs));
  }
}

/** Index moves by (list pos vid kind) for O(1) lookup of fixup-in / fixup-out / tied-copy */
export function xaAirRaChkIndexMoves(moves: unknown, m: unknown): unknown {
  if ((moves === null)) {
    return m;
  } else {
    const mv = head(moves);
    const k = [nth(0n, mv), nth(1n, mv), nth(2n, mv)];
    return xaAirRaChkIndexMoves(tail(moves), mapPut(m, k, mv));
  }
}

/** Verifies that every fixed-register use constraint is either directly satisfied or backed by a matching `fixup-in` move. */
export function xaAirRaChkInstUsesCon(uses: unknown, ipos: unknown, locMap: unknown, mvMap: unknown, errs: unknown): unknown {
  if ((uses === null)) {
    return errs;
  } else {
    const u = head(uses);
    const vid = al_vec_ref(u, 1n);
    const con = al_vec_ref(u, 2n);
    if ((pairp(con) && al_eq(head(con), sym("fixed")))) {
      const preg = nth(1n, con);
      const loc = (locMap.get(vid) ?? null);
      if (al_equal(loc, preg)) {
        return xaAirRaChkInstUsesCon(tail(uses), ipos, locMap, mvMap, errs);
      } else {
        const mv = (mvMap.get([ipos, vid, sym("fixup-in")]) ?? null);
        if (((!(mv === null)) && al_equal(nth(3n, mv), preg) && al_equal(nth(4n, mv), loc))) {
          return xaAirRaChkInstUsesCon(tail(uses), ipos, locMap, mvMap, errs);
        } else {
          return xaAirRaChkInstUsesCon(tail(uses), ipos, locMap, mvMap, cons(
            ("fixed use constraint unlowered for vreg " + (al_str(vid) + (" at pos " + al_str(ipos)))),
            errs
          ));
        }
      }
    } else {
      return xaAirRaChkInstUsesCon(tail(uses), ipos, locMap, mvMap, errs);
    }
  }
}

/** Verifies that every fixed or tied def constraint is either directly satisfied or backed by a matching `fixup-out`/`tied-copy` move. */
export function xaAirRaChkInstDefsCon(defs: unknown, uses: unknown, ipos: unknown, locMap: unknown, mvMap: unknown, errs: unknown): unknown {
  if ((defs === null)) {
    return errs;
  } else {
    const d = head(defs);
    const dvid = al_vec_ref(d, 1n);
    const con = al_vec_ref(d, 2n);
    const dpos = (al_eq(con, sym("early")) ? ipos : al_wrap((ipos + 1n)));
    const dloc = (locMap.get(dvid) ?? null);
    if ((pairp(con) && al_eq(head(con), sym("fixed")))) {
      const preg = nth(1n, con);
      if (al_equal(dloc, preg)) {
        return xaAirRaChkInstDefsCon(tail(defs), uses, ipos, locMap, mvMap, errs);
      } else {
        const mv = (mvMap.get([dpos, dvid, sym("fixup-out")]) ?? null);
        if (((!(mv === null)) && al_equal(nth(3n, mv), dloc) && al_equal(nth(4n, mv), preg))) {
          return xaAirRaChkInstDefsCon(tail(defs), uses, ipos, locMap, mvMap, errs);
        } else {
          return xaAirRaChkInstDefsCon(tail(defs), uses, ipos, locMap, mvMap, cons(
            ("fixed def constraint unlowered for vreg " + (al_str(dvid) + (" at pos " + al_str(dpos)))),
            errs
          ));
        }
      }
    } else if ((pairp(con) && al_eq(head(con), sym("tied")) && pairp(tail(con)))) {
      const uidx = nth(1n, con);
      if ((numberp(uidx) && (uidx >= 0n) && (uidx < xaListLen(uses)))) {
        const uvid = al_vec_ref(nth(uidx, uses), 1n);
        const uloc = (locMap.get(uvid) ?? null);
        if (al_equal(dloc, uloc)) {
          return xaAirRaChkInstDefsCon(tail(defs), uses, ipos, locMap, mvMap, errs);
        } else {
          const mv = (mvMap.get([ipos, dvid, sym("tied-copy")]) ?? null);
          if (((!(mv === null)) && al_equal(nth(3n, mv), dloc) && al_equal(nth(4n, mv), uloc))) {
            return xaAirRaChkInstDefsCon(tail(defs), uses, ipos, locMap, mvMap, errs);
          } else {
            return xaAirRaChkInstDefsCon(tail(defs), uses, ipos, locMap, mvMap, cons(
              ("tied def constraint unlowered for vreg " + (al_str(dvid) + (" at pos " + al_str(ipos)))),
              errs
            ));
          }
        }
      } else {
        return xaAirRaChkInstDefsCon(tail(defs), uses, ipos, locMap, mvMap, errs);
      }
    } else {
      return xaAirRaChkInstDefsCon(tail(defs), uses, ipos, locMap, mvMap, errs);
    }
  }
}

/** Audits operand constraint satisfaction across every instruction in one basic block. */
export function xaAirRaChkConstraintsInsts(minsts: unknown, i: unknown, n: unknown, bstart: unknown, locMap: unknown, mvMap: unknown, errs: unknown): unknown {
  if ((i >= n)) {
    return errs;
  } else {
    const ipos = al_wrap((bstart + al_wrap((2n * al_wrap((i + 1n))))));
    const mi = al_vec_ref(minsts, i);
    const uses = al_vec_ref(mi, 1n);
    const defs = al_vec_ref(mi, 2n);
    const __th_1 = errs;
    const __th_2 = xaAirRaChkInstUsesCon(uses, ipos, locMap, mvMap, __th_1);
    const __th_3 = xaAirRaChkInstDefsCon(defs, uses, ipos, locMap, mvMap, __th_2);
    return xaAirRaChkConstraintsInsts(minsts, al_wrap((i + 1n)), n, bstart, locMap, mvMap, __th_3);
  }
}

/** Audits operand constraint lowering across all blocks in RPO order. */
export function xaAirRaChkConstraintsBlks(blks: unknown, ord: unknown, blkSpans: unknown, locMap: unknown, mvMap: unknown, errs: unknown): unknown {
  if ((ord === null)) {
    return errs;
  } else {
    const bid = head(ord);
    const blk = al_vec_ref(blks, bid);
    const bh = (blkSpans.get(bid) ?? null);
    const bstart = ((bh === null) ? 0n : head(bh));
    const minsts = al_vec_ref(blk, 4n);
    return xaAirRaChkConstraintsBlks(blks, tail(ord), blkSpans, locMap, mvMap, xaAirRaChkConstraintsInsts(minsts, 0n, al_len(minsts), bstart, locMap, mvMap, errs));
  }
}

/** Looks up the scrub-plan entry corresponding to an `h.arena.exit` linear position. */
export function xaAirRaChkAeFind(aePos: unknown, scrubPlan: unknown): unknown {
  if ((scrubPlan === null)) {
    return null;
  } else if ((nth(0n, head(scrubPlan)) === aePos)) {
    return head(scrubPlan);
  } else {
    return xaAirRaChkAeFind(aePos, tail(scrubPlan));
  }
}

/** Reports any dead arena-born root location omitted from an `h.arena.exit` scrub list. */
export function xaAirRaChkAeMissing(expected: unknown, scrubM: unknown, aePos: unknown, errs: unknown): unknown {
  if ((expected === null)) {
    return errs;
  } else {
    const loc = head(expected);
    if ((!scrubM.has(loc))) {
      return xaAirRaChkAeMissing(tail(expected), scrubM, aePos, cons(("arena-exit scrub missing loc " + (formatSexp(loc) + (" at pos " + al_str(aePos)))), errs));
    } else {
      return xaAirRaChkAeMissing(tail(expected), scrubM, aePos, errs);
    }
  }
}

/** Reports any `h.arena.exit` scrub entry that would erroneously overwrite a value still live across the exit. */
export function xaAirRaChkAeLive(scrubLocs: unknown, liveLocs: unknown, aePos: unknown, errs: unknown): unknown {
  if ((scrubLocs === null)) {
    return errs;
  } else {
    const loc = head(scrubLocs);
    if (liveLocs.has(loc)) {
      return xaAirRaChkAeLive(tail(scrubLocs), liveLocs, aePos, cons(
        ("arena-exit scrub overwrites live loc " + (formatSexp(loc) + (" at pos " + al_str(aePos)))),
        errs
      ));
    } else {
      return xaAirRaChkAeLive(tail(scrubLocs), liveLocs, aePos, errs);
    }
  }
}

/** Verifies each `h.catch.enter` handler edge from `bid` agrees with the handler block's entry arena stack. */
export function xaAirRaChkArenaHEdges(hEdges: unknown, bid: unknown, nblks: unknown, arenaIn: unknown, errs: unknown): unknown {
  if ((hEdges === null)) {
    return errs;
  } else {
    const he = head(hEdges);
    const hid = nth(0n, he);
    const hStk = nth(1n, he);
    if (((hid >= 0n) &&
      (hid < nblks) &&
      ((!arenaIn.has(hid)) || (!(al_equal((arenaIn.get(hid) ?? null), hStk)))))) {
      return xaAirRaChkArenaHEdges(tail(hEdges), bid, nblks, arenaIn, cons(
        ("arena-cfg handler stack mismatch from block " + (al_str(bid) + (" to " + al_str(hid)))),
        errs
      ));
    } else {
      return xaAirRaChkArenaHEdges(tail(hEdges), bid, nblks, arenaIn, errs);
    }
  }
}

/**
 * Verifies every normal successor edge from `bid` (xa-air-ra-mblk-norm-succs) agrees with `out-stk` on its target's
 * entry arena stack, a jump into a handler included; abnormal catch edges are left to xa-air-ra-chk-arena-h-edges.
 */
export function xaAirRaChkArenaSuccEdges(succs: unknown, bid: unknown, outStk: unknown, nblks: unknown, arenaIn: unknown, errs: unknown): unknown {
  if ((succs === null)) {
    return errs;
  } else {
    const s = head(succs);
    if (((s >= 0n) &&
      (s < nblks) &&
      ((!arenaIn.has(s)) || (!(al_equal((arenaIn.get(s) ?? null), outStk)))))) {
      return xaAirRaChkArenaSuccEdges(tail(succs), bid, outStk, nblks, arenaIn, cons(("arena-cfg edge stack mismatch from block " + (al_str(bid) + (" to " + al_str(s)))), errs));
    } else {
      return xaAirRaChkArenaSuccEdges(tail(succs), bid, outStk, nblks, arenaIn, errs);
    }
  }
}

/** Walks reachable blocks in `ord` to confirm every normal and `h.catch.enter` edge agrees on arena-region stacks. */
export function xaAirRaChkArenaCfgBlks(ord: unknown, blks: unknown, nblks: unknown, idMap: unknown, arenaIn: unknown, cstkIn: unknown, errs: unknown): unknown {
  if ((ord === null)) {
    return errs;
  } else {
    const bid = head(ord);
    if ((!arenaIn.has(bid))) {
      return xaAirRaChkArenaCfgBlks(tail(ord), blks, nblks, idMap, arenaIn, cstkIn, errs);
    } else {
      const blk = al_vec_ref(blks, bid);
      const minsts = xaAirRaMblkMinsts(blk);
      const step = xaAirRaArenaBlkStep(
        minsts,
        0n,
        al_len(minsts),
        bid,
        idMap,
        (arenaIn.get(bid) ?? null),
        (cstkIn.get(bid) ?? null),
        xaAirRaMblkCatchEnters(blk),
        null
      );
      const __th_1 = errs;
      const __th_2 = xaAirRaChkArenaHEdges(al_vec_ref(step, 2n), bid, nblks, arenaIn, __th_1);
      const __th_3 = xaAirRaChkArenaSuccEdges(xaAirRaMblkNormSuccs(blk), bid, al_vec_ref(step, 0n), nblks, arenaIn, __th_2);
      return xaAirRaChkArenaCfgBlks(tail(ord), blks, nblks, idMap, arenaIn, cstkIn, __th_3);
    }
  }
}

/**
 * Independent region-based scrub verification
 * Recomputes expected arena-exit scrub sets from the checker's precise live locations (`ae-m`: ae-pos -> locations of
 * val vregs live across it) and checks every exit for missing scrubs and live-value clobbers.
 */
export function xaAirRaChkArenaExits(aeList: unknown, scrubPlan: unknown, ivs: unknown, locMap: unknown, target: unknown, aeM: unknown, errs: unknown): unknown {
  if ((aeList === null)) {
    return errs;
  } else {
    const ae = head(aeList);
    const aePos = nth(0n, ae);
    const resVids = nth(1n, ae);
    const closingRid = nth(2n, ae);
    const lm0 = (aeM.get(aePos) ?? null);
    const liveLocs = ((lm0 === null) ? new Map() : lm0);
    const expected = xaAirRaScrubLocsForAe(ivs, closingRid, resVids, liveLocs, locMap, target, new Map(), null);
    const entry = xaAirRaChkAeFind(aePos, scrubPlan);
    if ((entry === null)) {
      return xaAirRaChkArenaExits(tail(aeList), scrubPlan, ivs, locMap, target, aeM, cons(("missing scrub-plan entry for arena-exit at pos " + al_str(aePos)), errs));
    } else {
      const slocs = nth(1n, entry);
      const sm = xaAirRaWlSetLoop(slocs, new Map());
      const __th_1 = errs;
      const __th_2 = xaAirRaChkAeMissing(expected, sm, aePos, __th_1);
      const __th_3 = xaAirRaChkAeLive(slocs, liveLocs, aePos, __th_2);
      return xaAirRaChkArenaExits(tail(aeList), scrubPlan, ivs, locMap, target, aeM, __th_3);
    }
  }
}

/** Verifies that a sequentialized parallel-copy move list contains zero illegal memory-to-memory moves. */
export function xaAirRaChkParcopyMovs(movs: unknown, errs: unknown): unknown {
  if ((movs === null)) {
    return errs;
  } else {
    const m = head(movs);
    if ((pairp(m) &&
      al_eq(head(m), sym("mov")) &&
      al_truthy(xaAirRaParcopySlotP(nth(1n, m))) &&
      al_truthy(xaAirRaParcopySlotP(nth(2n, m))))) {
      return xaAirRaChkParcopyMovs(tail(movs), cons("parcopy emitted illegal mem-to-mem mov", errs));
    } else {
      return xaAirRaChkParcopyMovs(tail(movs), errs);
    }
  }
}

/** Audits all resolved edge parallel copies for resolver errors and forbidden memory-to-memory moves. */
export function xaAirRaChkParcopies(pcs: unknown, errs: unknown): unknown {
  if ((pcs === null)) {
    return errs;
  } else {
    const movs = nth(2n, head(pcs));
    if ((pairp(movs) && al_eq(head(movs), sym("err")))) {
      return xaAirRaChkParcopies(tail(pcs), cons(("parcopy error: " + nth(1n, movs)), errs));
    } else {
      return xaAirRaChkParcopies(tail(pcs), xaAirRaChkParcopyMovs(movs, errs));
    }
  }
}

/** Tallies 16-byte SIMD vs 8-byte scalar raw slots observed by the checker to independently validate `raw-bytes`. */
export function xaAirRaChkSumRawSizes(keys: XaAirRaIset, rawSizes: XaAirRaIntMap, n16: bigint, n8: bigint): XaAirRaIntPair {
  if ((keys === null)) {
    return cons(n16, n8);
  } else {
    const sz = (rawSizes.get(head(keys)) ?? null);
    if ((sz > 8n)) {
      return xaAirRaChkSumRawSizes(tail(keys), rawSizes, al_wrap((n16 + 1n)), n8);
    } else {
      return xaAirRaChkSumRawSizes(tail(keys), rawSizes, n16, al_wrap((n8 + 1n)));
    }
  }
}

/** True when save-plan entries `ents` hold a `(loc save-loc rk)` pair saving register `loc` with kind `rk`. */
export function xaAirRaChkPlanHasP(ents: unknown, loc: unknown, rk: unknown): unknown {
  if ((ents === null)) {
    return null;
  } else if ((al_equal(nth(0n, head(ents)), loc) && al_eq(nth(2n, head(ents)), rk))) {
    return true;
  } else {
    return xaAirRaChkPlanHasP(tail(ents), loc, rk);
  }
}

/**
 * Checks the vregs live across one checker-visited instruction (independent of the interval builder): across a call
 * or safepoint they need a location legal there (R1/R2 rules with both crossing flags set); across a cold safepoint a
 * caller-saved register must be saved by the plan (never a SIMD value); and no clobbered register may hold them.
 */
export function xaAirRaChkPreciseVids(vids: unknown, defs: unknown, spP: unknown, callP: unknown, cspP: unknown, clobs: unknown, ents: unknown, locMap: unknown, vrepM: unknown, target: unknown, countedP: unknown, ipos: unknown, errs: unknown): unknown {
  if ((vids === null)) {
    return errs;
  } else {
    const vid = head(vids);
    const loc = (locMap.get(vid) ?? null);
    const rk = xaAirRaRepKind((vrepM.get(vid) ?? null));
    const csaveP = (
      al_truthy(cspP)
        ? (
          stringp(loc)
            ? al_or(xaAirRaTgtIsScratchP(target, loc), () => xaAirRaTgtIsFpP(target, loc))
            : null
        )
        : null
    );
    const errs1 = (((loc === null) || defs.has(vid)) ? errs : (((al_truthy(spP) || al_truthy(callP) || (al_truthy(cspP) && (!al_truthy(csaveP)))) &&
      (!(al_truthy(xaAirRaChkLocAllowedP(rk, (al_truthy(spP) ? spP : cspP), callP, countedP, loc, target))))) ? cons(
      ("live-across violation on vreg " + (al_str(vid) + (" loc=" + (formatSexp(loc) + (" at pos " + al_str(ipos)))))),
      errs
    ) : ((stringp(loc) && al_truthy(xaAirRaInListP(loc, clobs))) ? cons(
      ("live-across clobber of vreg " + (al_str(vid) + (" reg=" + (loc + (" at pos " + al_str(ipos)))))),
      errs
    ) : ((al_truthy(csaveP) &&
      (al_eq(rk, sym("simd")) || (!(al_truthy(xaAirRaChkPlanHasP(ents, loc, rk)))))) ? cons(
      ("cold-safepoint save missing for vreg " + (al_str(vid) + (" reg=" + (loc + (" at pos " + al_str(ipos)))))),
      errs
    ) : errs))));
    return xaAirRaChkPreciseVids(tail(vids), defs, spP, callP, cspP, clobs, ents, locMap, vrepM, target, countedP, ipos, errs1);
  }
}

/** Removes the vregs of `opnds` from the live set map. */
export function xaAirRaChkLiveKill(opnds: unknown, live: unknown): unknown {
  if ((opnds === null)) {
    return live;
  } else {
    return xaAirRaChkLiveKill(tail(opnds), mapDel(live, al_vec_ref(head(opnds), 1n)));
  }
}

/** Adds the vregs of `opnds` to the live set map. */
export function xaAirRaChkLiveGen(opnds: unknown, live: unknown): unknown {
  if ((opnds === null)) {
    return live;
  } else {
    return xaAirRaChkLiveGen(tail(opnds), mapPut(live, al_vec_ref(head(opnds), 1n), true));
  }
}

/** Checker definition counts: adds one definition to the count of every operand vreg in `opnds`. */
export function xaAirRaChkCcCountOpnds(opnds: unknown, m: unknown): unknown {
  if ((opnds === null)) {
    return m;
  } else {
    const v = al_vec_ref(head(opnds), 1n);
    const c = (m.get(v) ?? null);
    return xaAirRaChkCcCountOpnds(tail(opnds), mapPut(m, v, ((c === null) ? 1n : al_wrap((c + 1n)))));
  }
}

/** Adds one definition to the count of every vreg in `vids` (block parameters). */
export function xaAirRaChkCcCountVids(vids: unknown, m: unknown): unknown {
  if ((vids === null)) {
    return m;
  } else {
    const c = (m.get(head(vids)) ?? null);
    return xaAirRaChkCcCountVids(tail(vids), mapPut(m, head(vids), ((c === null) ? 1n : al_wrap((c + 1n)))));
  }
}

/** Definition counts of minsts[i..n). */
export function xaAirRaChkCcCountInsts(minsts: unknown, i: unknown, n: unknown, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    return xaAirRaChkCcCountInsts(minsts, al_wrap((i + 1n)), n, xaAirRaChkCcCountOpnds(al_vec_ref(al_vec_ref(minsts, i), 2n), m));
  }
}

/**
 * Checker copy classes, computed independently of the allocator: definition counts over the blocks of the linear
 * order `ord` (the blocks the allocator numbers).
 */
export function xaAirRaChkCcCount(ord: unknown, blks: unknown, m: unknown): unknown {
  if ((ord === null)) {
    return m;
  } else {
    const blk = al_vec_ref(blks, head(ord));
    return xaAirRaChkCcCount(tail(ord), blks, xaAirRaChkCcCountInsts(al_vec_ref(blk, 4n), 0n, al_len(al_vec_ref(blk, 4n)), xaAirRaChkCcCountVids(al_vec_ref(blk, 3n), m)));
  }
}

/** Direct sources `d -> u` of the pure copies (one def, one use, both vregs defined exactly once) in minsts[i..n). */
export function xaAirRaChkCcSrcInsts(minsts: unknown, i: unknown, n: unknown, cnt: unknown, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const mi = al_vec_ref(minsts, i);
    const defs = al_vec_ref(mi, 2n);
    const uses = al_vec_ref(mi, 1n);
    const d = ((pairp(defs) && (tail(defs) === null)) ? al_vec_ref(head(defs), 1n) : null);
    const u = ((pairp(uses) && (tail(uses) === null)) ? al_vec_ref(head(uses), 1n) : null);
    return xaAirRaChkCcSrcInsts(minsts, al_wrap((i + 1n)), n, cnt, (
      ((!(d === null)) &&
        (!(u === null)) &&
        (!(d === u)) &&
        al_equal((cnt.get(d) ?? null), 1n) &&
        al_equal((cnt.get(u) ?? null), 1n) &&
        al_truthy(xaAirRaCopyOpP(al_vec_ref(mi, 0n))))
        ? mapPut(m, d, u)
        : m
    ));
  }
}

/** Direct copy sources over the blocks of `ord`. */
export function xaAirRaChkCcSrc(ord: unknown, blks: unknown, cnt: unknown, m: unknown): unknown {
  if ((ord === null)) {
    return m;
  } else {
    const minsts = al_vec_ref(al_vec_ref(blks, head(ord)), 4n);
    return xaAirRaChkCcSrc(tail(ord), blks, cnt, xaAirRaChkCcSrcInsts(minsts, 0n, al_len(minsts), cnt, m));
  }
}

/** Follows copy sources from `v` to the class root (at most `k` hops; past that the copy `v0` is its own class). */
export function xaAirRaChkCcFollow(v0: unknown, v: unknown, src: unknown, k: unknown): unknown {
  const u = (src.get(v) ?? null);
  if ((u === null)) {
    return v;
  } else if ((k <= 0n)) {
    return v0;
  } else {
    return xaAirRaChkCcFollow(v0, u, src, al_wrap((k - 1n)));
  }
}

/** Root map `vid -> root` for every copy in `ds`. */
export function xaAirRaChkCcRootsLoop(ds: unknown, src: unknown, m: unknown): unknown {
  if ((ds === null)) {
    return m;
  } else {
    return xaAirRaChkCcRootsLoop(tail(ds), src, mapPut(m, head(ds), xaAirRaChkCcFollow(head(ds), head(ds), src, 64n)));
  }
}

/** The checker's copy-class root map of `mfn` over its linear block order `ord`. */
export function xaAirRaChkCcRoots(mfn: unknown, ord: unknown): unknown {
  const blks = al_vec_ref(mfn, 3n);
  const src = xaAirRaChkCcSrc(ord, blks, xaAirRaChkCcCount(ord, blks, new Map()), new Map());
  return xaAirRaChkCcRootsLoop(mapKeys(src), src, new Map());
}

/** Copy class of `v` (its root, or itself). */
export function xaAirRaChkCls(v: unknown, ccm: unknown): unknown {
  const r = (ccm.get(v) ?? null);
  if ((r === null)) {
    return v;
  } else {
    return r;
  }
}

/** A vreg among `ws` other than `v` that is live, not defined by the instruction and of another copy class, or nil. */
export function xaAirRaChkOccFoe(ws: unknown, v: unknown, cls: unknown, live: unknown, dset: unknown, ccm: unknown): unknown {
  if ((ws === null)) {
    return null;
  } else if (((!(head(ws) === v)) &&
    live.has(head(ws)) &&
    (!dset.has(head(ws))) &&
    (!(xaAirRaChkCls(head(ws), ccm) === cls)))) {
    return head(ws);
  } else {
    return xaAirRaChkOccFoe(tail(ws), v, cls, live, dset, ccm);
  }
}

/** Number of live vregs among `ws`. */
export function xaAirRaChkLiveCount(ws: unknown, live: unknown, k: unknown): unknown {
  if ((ws === null)) {
    return k;
  } else if (live.has(head(ws))) {
    return xaAirRaChkLiveCount(tail(ws), live, al_wrap((k + 1n)));
  } else {
    return xaAirRaChkLiveCount(tail(ws), live, k);
  }
}

/**
 * Reports defs whose location holds another vreg (of another copy class) live after the instruction, or another def's
 * location.
 */
export function xaAirRaChkDefInterf(defs: unknown, dset: unknown, live: unknown, occ: unknown, locMap: unknown, ccm: unknown, seen: unknown, ipos: unknown, errs: unknown): unknown {
  if ((defs === null)) {
    return errs;
  } else {
    const d = al_vec_ref(head(defs), 1n);
    const loc = (locMap.get(d) ?? null);
    const w = (
      (loc === null)
        ? null
        : xaAirRaChkOccFoe((occ.get(loc) ?? null), d, xaAirRaChkCls(d, ccm), live, dset, ccm)
    );
    const errs1 = ((loc === null) ? errs : (seen.has(loc) ? cons(("interference: two defs share " + (formatSexp(loc) + (" at pos " + al_str(ipos)))), errs) : ((!(w === null)) ? cons(
      ("interference: def of vreg " + (al_str(d) + (" overwrites live vreg " + (al_str(w) + (" in " + (formatSexp(loc) + (" at pos " + al_str(ipos)))))))),
      errs
    ) : errs)));
    return xaAirRaChkDefInterf(tail(defs), dset, live, occ, locMap, ccm, ((loc === null) ? seen : mapPut(seen, loc, true)), ipos, errs1);
  }
}

/** Reports an early-clobber def sharing the location of another vreg the same instruction reads. */
export function xaAirRaChkEarlyUses(d: unknown, dloc: unknown, uses: unknown, locMap: unknown, ipos: unknown, errs: unknown): unknown {
  if ((uses === null)) {
    return errs;
  } else if (((!(al_vec_ref(head(uses), 1n) === d)) &&
    al_equal((locMap.get(al_vec_ref(head(uses), 1n)) ?? null), dloc))) {
    return xaAirRaChkEarlyUses(d, dloc, tail(uses), locMap, ipos, cons(
      ("interference: early-clobber def of vreg " + (al_str(d) + (" shares a use location at pos " + al_str(ipos)))),
      errs
    ));
  } else {
    return xaAirRaChkEarlyUses(d, dloc, tail(uses), locMap, ipos, errs);
  }
}

/** Applies xa-air-ra-chk-early-uses to every early-clobber def. */
export function xaAirRaChkEarlyInterf(defs: unknown, uses: unknown, locMap: unknown, ipos: unknown, errs: unknown): unknown {
  if ((defs === null)) {
    return errs;
  } else {
    return xaAirRaChkEarlyInterf(tail(defs), uses, locMap, ipos, (
      (al_eq(al_vec_ref(head(defs), 2n), sym("early")) &&
        (!((locMap.get(al_vec_ref(head(defs), 1n)) ?? null) === null)))
        ? xaAirRaChkEarlyUses(al_vec_ref(head(defs), 1n), (locMap.get(al_vec_ref(head(defs), 1n)) ?? null), uses, locMap, ipos, errs)
        : errs
    ));
  }
}

/** List `ws` without `v`. */
export function xaAirRaChkListDrop(ws: unknown, v: unknown, acc: unknown): unknown {
  if ((ws === null)) {
    return acc;
  } else if ((head(ws) === v)) {
    return xaAirRaChkListDrop(tail(ws), v, acc);
  } else {
    return xaAirRaChkListDrop(tail(ws), v, cons(head(ws), acc));
  }
}

/** Removes defs from the location occupancy map (going backward a def ends its vreg's liveness). */
export function xaAirRaChkOccKill(defs: unknown, occ: unknown, locMap: unknown): unknown {
  if ((defs === null)) {
    return occ;
  } else {
    const d = al_vec_ref(head(defs), 1n);
    const loc = (locMap.get(d) ?? null);
    const ws = ((loc === null) ? null : (occ.get(loc) ?? null));
    return xaAirRaChkOccKill(tail(defs), (
      (ws === null)
        ? occ
        : (() => {
          const ws1 = xaAirRaChkListDrop(ws, d, null);
          if ((ws1 === null)) {
            return mapDel(occ, loc);
          } else {
            return mapPut(occ, loc, ws1);
          }
        })()
    ), locMap);
  }
}

/**
 * Adds the vregs of `vids` (now live) to the occupancy map, reporting a location already held by a live vreg of another
 * copy class; returns `(occ . errs)`.
 */
export function xaAirRaChkOccGen(vids: unknown, live: unknown, occ: unknown, locMap: unknown, ccm: unknown, ipos: unknown, errs: unknown): unknown {
  if ((vids === null)) {
    return cons(occ, errs);
  } else {
    const v = head(vids);
    const loc = (locMap.get(v) ?? null);
    if ((loc === null)) {
      return xaAirRaChkOccGen(tail(vids), live, occ, locMap, ccm, ipos, errs);
    } else {
      const ws = (occ.get(loc) ?? null);
      const w = xaAirRaChkOccFoe(ws, v, xaAirRaChkCls(v, ccm), live, new Map(), ccm);
      const occ1 = (al_truthy(xaAirRaInListP(v, ws)) ? occ : mapPut(occ, loc, cons(v, ws)));
      return xaAirRaChkOccGen(tail(vids), live, occ1, locMap, ccm, ipos, (
        (w === null)
          ? errs
          : cons(
            ("interference: live vregs " + (al_str(w) + (" and " + (al_str(v) + (" share " + (formatSexp(loc) + (" at pos " + al_str(ipos)))))))),
            errs
          )
      ));
    }
  }
}

/** Use-operand vreg IDs of `opnds`. */
export function xaAirRaChkOpndVids(opnds: unknown, acc: unknown): unknown {
  if ((opnds === null)) {
    return acc;
  } else {
    return xaAirRaChkOpndVids(tail(opnds), cons(al_vec_ref(head(opnds), 1n), acc));
  }
}

/** Reports block parameters sharing a location with each other or with another vreg live at the block start. */
export function xaAirRaChkParamInterf(params: unknown, live: unknown, occ: unknown, locMap: unknown, ccm: unknown, seen: unknown, bstart: unknown, errs: unknown): unknown {
  if ((params === null)) {
    return errs;
  } else {
    const p = head(params);
    const loc = (locMap.get(p) ?? null);
    const w = ((loc === null) ? null : xaAirRaChkOccFoe((occ.get(loc) ?? null), p, -1n, live, new Map(), ccm));
    const errs1 = ((loc === null) ? errs : (seen.has(loc) ? cons(
      ("interference: two block parameters share " + (formatSexp(loc) + (" at pos " + al_str(bstart)))),
      errs
    ) : ((!(w === null)) ? cons(
      ("interference: block parameter " + (al_str(p) + (" overwrites live vreg " + (al_str(w) + (" in " + (formatSexp(loc) + (" at pos " + al_str(bstart)))))))),
      errs
    ) : errs)));
    return xaAirRaChkParamInterf(tail(params), live, occ, locMap, ccm, ((loc === null) ? seen : mapPut(seen, loc, true)), bstart, errs1);
  }
}

/**
 * Reports locations holding two live vregs (pure copies of one value) across a call, safepoint, cold safepoint or
 * clobbering instruction, where save plans, scrubs and GC root updates assume one vreg per location.
 */
export function xaAirRaChkColoc(vids: unknown, live: unknown, occ: unknown, locMap: unknown, ipos: unknown, errs: unknown): unknown {
  if ((vids === null)) {
    return errs;
  } else {
    const loc = (locMap.get(head(vids)) ?? null);
    return xaAirRaChkColoc(tail(vids), live, occ, locMap, ipos, (
      ((!(loc === null)) && (xaAirRaChkLiveCount((occ.get(loc) ?? null), live, 0n) > 1n))
        ? cons(
          ("interference: co-located copies live across pos " + (al_str(ipos) + (" in " + formatSexp(loc)))),
          errs
        )
        : errs
    ));
  }
}

/**
 * Checks one cold safepoint's save entries `((reg save-loc rk) ...)`: each register saved once and holding exactly one
 * vreg live across the instruction (live after, not defined by it), of kind `rk`, so no save slot gets a stale value.
 */
export function xaAirRaChkPlanEnts(ents: unknown, dset: unknown, live: unknown, occ: unknown, vrepM: unknown, seen: unknown, ipos: unknown, errs: unknown): unknown {
  if ((ents === null)) {
    return errs;
  } else {
    const reg = nth(0n, head(ents));
    const rk = nth(2n, head(ents));
    const ws = (occ.get(reg) ?? null);
    const w = (pairp(ws) ? head(ws) : null);
    const bad = (seen.has(reg) ? "register saved twice" : (((w === null) || (!(tail(ws) === null)) || (!live.has(w)) || dset.has(w)) ? "saved register holds no single live-across vreg" : ((!(al_eq(xaAirRaRepKind((vrepM.get(w) ?? null)), rk))) ? "save kind differs from the live vreg's" : null)));
    return xaAirRaChkPlanEnts(tail(ents), dset, live, occ, vrepM, mapPut(seen, reg, true), ipos, (
      (bad === null)
        ? errs
        : cons(
          ("cold-safepoint plan: " + (bad + (" (" + (al_str(reg) + (") at pos " + al_str(ipos)))))),
          errs
        )
    ));
  }
}

/** Locations of the `val` vregs among `vids` that are not defined by the instruction (live across an arena exit). */
export function xaAirRaChkAeLiveLocs(vids: unknown, dset: unknown, locMap: unknown, vrepM: unknown, m: unknown): unknown {
  if ((vids === null)) {
    return m;
  } else {
    const v = head(vids);
    const loc = (locMap.get(v) ?? null);
    return xaAirRaChkAeLiveLocs(tail(vids), dset, locMap, vrepM, (
      ((!(loc === null)) &&
        (!dset.has(v)) &&
        al_eq(xaAirRaRepKind((vrepM.get(v) ?? null)), sym("val")))
        ? mapPut(m, loc, true)
        : m
    ));
  }
}

/**
 * Backward per-instruction liveness over one block from its live-out set, checking every vreg live across each
 * non-tail call, safepoint, cold safepoint or clobbering instruction (calls and default safepoints clobber every
 * caller-saved register; `plan-m` maps cold-safepoint positions to their save entries), precise interference, the
 * save entries, and recording `ae-pos -> live val locations` at arena exits (using `abn-ctx` for exact suffix
 * liveness when the block carries abnormal catch edges). Returns `(vec errs live occ ae-m)`.
 */
export function xaAirRaChkPreciseInsts(minsts: unknown, i: unknown, blkStart: unknown, live: unknown, occ: unknown, locMap: unknown, vrepM: unknown, target: unknown, countedP: unknown, allCaller: unknown, planM: unknown, ccm: unknown, aeM: unknown, abnCtx: unknown, errs: unknown): unknown {
  if ((i < 0n)) {
    return [errs, live, occ, aeM];
  } else {
    const mi = al_vec_ref(minsts, i);
    const ipos = al_wrap((blkStart + al_wrap((2n * al_wrap((i + 1n))))));
    const fl = al_vec_ref(mi, 4n);
    const tcallP = (((fl & 3n) === 0n) ? null : xaAirVTailcallOpP(al_vec_ref(mi, 0n)));
    const cspP = al_bool((!((fl & 256n) === 0n)));
    const spP = (
      al_bool((!al_truthy(tcallP))) &&
      (al_bool((!al_truthy(cspP))) && al_bool((!((fl & 1n) === 0n))))
    );
    const callP = (
      al_bool((!al_truthy(tcallP))) &&
      (al_bool((!al_truthy(cspP))) && al_bool((!((fl & 2n) === 0n))))
    );
    const clobs0 = al_vec_ref(mi, 3n);
    const clobs = ((al_truthy(callP) || (al_truthy(spP) && (clobs0 === null))) ? allCaller : clobs0);
    const defs = al_vec_ref(mi, 2n);
    const uses = al_vec_ref(mi, 1n);
    const dset = xaAirRaChkLiveGen(defs, new Map());
    const specialP = (
      (!(clobs === null))
        ? true
        : (
          al_truthy(spP)
            ? spP
            : (al_truthy(callP) ? callP : (al_truthy(cspP) ? cspP : al_bool((!((fl & 32n) === 0n)))))
        )
    );
    const colocP = (al_truthy(spP) ? spP : (al_truthy(cspP) ? cspP : al_bool((!((fl & 32n) === 0n)))));
    const errs1a = (
      (!al_truthy(specialP))
        ? errs
        : xaAirRaChkPreciseVids(mapKeys(live), dset, spP, callP, cspP, clobs, (al_truthy(cspP) ? (planM.get(ipos) ?? null) : null), locMap, vrepM, target, countedP, ipos, errs)
    );
    const errs1 = (
      (!al_truthy(colocP))
        ? errs1a
        : xaAirRaChkColoc(mapKeys(live), xaAirRaChkLiveKill(defs, live), occ, locMap, ipos, errs1a)
    );
    const errs2 = (() => {
      const __th_1 = errs1;
      const __th_2 = xaAirRaChkDefInterf(defs, dset, live, occ, locMap, ccm, new Map(), ipos, __th_1);
      return xaAirRaChkEarlyInterf(defs, uses, locMap, ipos, __th_2);
    })();
    const errs3 = (
      al_truthy(cspP)
        ? xaAirRaChkPlanEnts((planM.get(ipos) ?? null), dset, live, occ, vrepM, new Map(), ipos, errs2)
        : errs2
    );
    const aeM1 = (
      ((fl & 32n) === 0n)
        ? aeM
        : mapPut(aeM, ipos, (
          (!(abnCtx === null))
            ? xaAirRaAeExactLiveLocs(
              nth(0n, abnCtx),
              nth(1n, abnCtx),
              i,
              nth(2n, abnCtx),
              nth(3n, abnCtx),
              locMap,
              vrepM
            )
            : xaAirRaChkAeLiveLocs(mapKeys(live), dset, locMap, vrepM, new Map())
        ))
    );
    const live1 = xaAirRaChkLiveKill(defs, live);
    const live2 = xaAirRaChkLiveGen(uses, live1);
    const og = xaAirRaChkOccGen(xaAirRaChkOpndVids(uses, null), live2, xaAirRaChkOccKill(defs, occ, locMap), locMap, ccm, ipos, errs3);
    return xaAirRaChkPreciseInsts(minsts, al_wrap((i - 1n)), blkStart, live2, head(og), locMap, vrepM, target, countedP, allCaller, planM, ccm, aeM1, abnCtx, tail(og));
  }
}

/**
 * Independent hole-aware crossing and interference check over every block (live-in/live-out sets from the shared
 * liveness solver and `cstk-in` for exact post-arena-exit suffix liveness); returns `(errs . ae-m)`.
 */
export function xaAirRaChkPreciseBlks(ord: unknown, blks: unknown, blkSpans: unknown, liveIn: unknown, liveOut: unknown, cstkIn: unknown, locMap: unknown, vrepM: unknown, target: unknown, countedP: unknown, planM: unknown, ccm: unknown, aeM: unknown, errs: unknown): unknown {
  if ((ord === null)) {
    return cons(errs, aeM);
  } else {
    const bid = head(ord);
    const bs = (blkSpans.get(bid) ?? null);
    const blk = al_vec_ref(blks, bid);
    const minsts = al_vec_ref(blk, 4n);
    const lo = ((bid < al_len(liveOut)) ? al_vec_ref(liveOut, bid) : null);
    if ((bs === null)) {
      return xaAirRaChkPreciseBlks(tail(ord), blks, blkSpans, liveIn, liveOut, cstkIn, locMap, vrepM, target, countedP, planM, ccm, aeM, errs);
    } else {
      const live0 = xaAirRaWlSetLoop(lo, new Map());
      const og = xaAirRaChkOccGen(lo, live0, new Map(), locMap, ccm, tail(bs), errs);
      const abnCtx = (al_truthy(xaAirRaMblkHasNormSuccsP(blk)) ? [blks, bid, liveIn, cstkIn] : null);
      const r = xaAirRaChkPreciseInsts(minsts, al_wrap((al_len(minsts) - 1n)), head(bs), live0, head(og), locMap, vrepM, target, countedP, xaAirRaTgtAllCaller(target), planM, ccm, aeM, abnCtx, tail(og));
      const errs1 = xaAirRaChkParamInterf(al_vec_ref(blk, 3n), al_vec_ref(r, 1n), al_vec_ref(r, 2n), locMap, ccm, new Map(), head(bs), al_vec_ref(r, 0n));
      return xaAirRaChkPreciseBlks(tail(ord), blks, blkSpans, liveIn, liveOut, cstkIn, locMap, vrepM, target, countedP, planM, ccm, al_vec_ref(r, 3n), errs1);
    }
  }
}

/** Map each cold-safepoint instruction position in block `minsts` to `t` if GC-capable (bit 1 set) or `nil` if nogc. */
export function xaAirRaChkCspInsts(minsts: unknown, i: unknown, n: unknown, blkStart: unknown, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const fl = al_vec_ref(al_vec_ref(minsts, i), 4n);
    return xaAirRaChkCspInsts(minsts, al_wrap((i + 1n)), n, blkStart, (
      ((fl & 256n) === 0n)
        ? m
        : mapPut(m, al_wrap((blkStart + al_wrap((2n * al_wrap((i + 1n)))))), al_bool((!((fl & 1n) === 0n))))
    ));
  }
}

/** Build `pos -> gc-capable-p` map over all cold-safepoint instructions of `mfn`. */
export function xaAirRaChkCspMap(ord: unknown, blks: unknown, blkSpans: unknown, m: unknown): unknown {
  if ((ord === null)) {
    return m;
  } else {
    const bid = head(ord);
    const bs = (blkSpans.get(bid) ?? null);
    const minsts = al_vec_ref(al_vec_ref(blks, bid), 4n);
    return xaAirRaChkCspMap(tail(ord), blks, blkSpans, ((bs === null) ? m : xaAirRaChkCspInsts(minsts, 0n, al_len(minsts), head(bs), m)));
  }
}

/**
 * True when a cold safepoint at a position of `ps` may GC (`csp-m`, see xa-air-ra-chk-csp-map): it needs a counted
 * frame even when the MIR summary (mfn slot 4) misses it; a nogc one (flag 256 alone) does not.
 */
export function xaAirRaChkGcCspP(ps: unknown, cspM: unknown): unknown {
  if ((ps === null)) {
    return null;
  } else if (al_truthy((cspM.get(head(ps)) ?? null))) {
    return true;
  } else {
    return xaAirRaChkGcCspP(tail(ps), cspM);
  }
}

/**
 * Save plan sanity: positions ascending, unique and cold safepoints (`csp-m`), every save slot a dedicated location
 * (a GC slot at or above `gc-floor` and below `n-gc-slots`, or a non-negative raw slot no vreg owns) never shared by
 * two saves of one position, every saved register caller-saved.
 */
export function xaAirRaChkSavePlan(plan: unknown, prev: unknown, cspM: unknown, gcFloor: unknown, nGcSlots: unknown, ownedM: unknown, target: unknown, errs: unknown): unknown {
  if ((plan === null)) {
    return errs;
  } else {
    const ent = head(plan);
    const pos = head(ent);
    const gcCapP = (cspM.get(pos) ?? null);
    const __th_1 = ((pos <= prev) ? cons(("save plan position out of order: " + al_str(pos)), errs) : ((!cspM.has(pos)) ? cons(("save plan position is no cold safepoint: " + al_str(pos)), errs) : errs));
    const __th_2 = xaAirRaChkSaveSlots(tail(ent), gcFloor, nGcSlots, gcCapP, ownedM, target, new Map(), pos, __th_1);
    return xaAirRaChkSavePlan(tail(plan), pos, cspM, gcFloor, nGcSlots, ownedM, target, __th_2);
  }
}

/** Checks one position's `(reg save-loc rk)` pairs (see xa-air-ra-chk-save-plan). */
export function xaAirRaChkSaveSlots(pairs: unknown, gcFloor: unknown, nGcSlots: unknown, gcCapP: unknown, ownedM: unknown, target: unknown, seen: unknown, pos: unknown, errs: unknown): unknown {
  if ((pairs === null)) {
    return errs;
  } else {
    const reg = nth(0n, head(pairs));
    const sl = nth(1n, head(pairs));
    const rk = nth(2n, head(pairs));
    const bad = ((!(stringp(reg) &&
      (al_truthy(xaAirRaTgtIsScratchP(target, reg)) || al_truthy(xaAirRaTgtIsFpP(target, reg))))) ? "saved register not caller-saved" : (seen.has(sl) ? "shared save slot" : (ownedM.has(sl) ? "save slot owned by a vreg" : ((al_eq(rk, sym("val")) && (al_truthy(gcCapP) || (nGcSlots > 0n))) ? (
      (al_truthy(xaAirRaGcSlotP(sl)) && (nth(1n, sl) >= gcFloor) && (nth(1n, sl) < nGcSlots))
        ? null
        : "val save outside the GC save area"
    ) : ((al_truthy(xaAirRaRawSlotP(sl)) && (nth(1n, sl) >= 0n)) ? null : "raw save not in a raw slot")))));
    return xaAirRaChkSaveSlots(tail(pairs), gcFloor, nGcSlots, gcCapP, ownedM, target, mapPut(seen, sl, true), pos, ((bad === null) ? errs : cons((bad + (" at pos " + al_str(pos))), errs)));
  }
}

/**
 * Adds the raw save slots of a save plan (8 bytes each) to the checker's raw slot size map so the raw area must
 * cover them too.
 */
export function xaAirRaChkPlanRawSizes(plan: unknown, m: unknown): unknown {
  if ((plan === null)) {
    return m;
  } else {
    return xaAirRaChkPlanRawSizes(tail(plan), xaAirRaChkPairsRawSizes(tail(head(plan)), m));
  }
}

/** Adds one position's raw save slots to the raw slot size map (see xa-air-ra-chk-plan-raw-sizes). */
export function xaAirRaChkPairsRawSizes(pairs: unknown, m: unknown): unknown {
  if ((pairs === null)) {
    return m;
  } else if ((al_truthy(xaAirRaRawSlotP(nth(1n, head(pairs)))) && (!(m.has(nth(1n, nth(1n, head(pairs)))))))) {
    return xaAirRaChkPairsRawSizes(tail(pairs), mapPut(m, nth(1n, nth(1n, head(pairs))), 8n));
  } else {
    return xaAirRaChkPairsRawSizes(tail(pairs), m);
  }
}

/** Collects every stack slot location assigned to a vreg. */
export function xaAirRaChkOwnedSlots(vregs: unknown, i: unknown, n: unknown, locMap: unknown, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const loc = (locMap.get(al_vec_ref(al_vec_ref(vregs, i), 0n)) ?? null);
    return xaAirRaChkOwnedSlots(vregs, al_wrap((i + 1n)), n, locMap, (al_truthy(xaAirRaAnySlotP(loc)) ? mapPut(m, loc, true) : m));
  }
}

/** One past the highest GC slot index any vreg owns, and at least `floor` (the first free GC save slot index). */
export function xaAirRaChkGcFloor(vregs: unknown, i: unknown, n: unknown, locMap: unknown, floor: unknown): unknown {
  if ((i >= n)) {
    return floor;
  } else {
    const loc = (locMap.get(al_vec_ref(al_vec_ref(vregs, i), 0n)) ?? null);
    return xaAirRaChkGcFloor(vregs, al_wrap((i + 1n)), n, locMap, (
      (al_truthy(xaAirRaGcSlotP(loc)) && (nth(1n, loc) >= floor))
        ? al_wrap((nth(1n, loc) + 1n))
        : floor
    ));
  }
}

/** Indexes a save plan by position. */
export function xaAirRaChkPlanMap(plan: unknown, m: unknown): unknown {
  if ((plan === null)) {
    return m;
  } else {
    return xaAirRaChkPlanMap(tail(plan), mapPut(m, head(head(plan)), tail(head(plan))));
  }
}

/**
 * Independent post-allocation soundness verifier checking liveness, R1/R2/R4 invariants, overlaps, alignment, constraints, flags, parcopies, and scrubs.
 * Post-RA soundness checker entry point. The arena region pass refuses an ambiguous function by raising, which
 * must not escape a verifier whose contract is `(ok-p errs)`, so that case is reported here as an ordinary error.
 */
export function xaAirRaCheckResult(mfn: unknown, target: unknown, res: unknown): unknown {
  const pr = xaAirRaArenaCfgProbe(xaAirRaMfnBlks(mfn));
  const bid = nth(2n, pr);
  if ((bid === null)) {
    return xaAirRaCheckResultCore(mfn, target, res, pr);
  } else {
    return [null, [("arena-cfg ambiguous region stack at block " + al_str(bid))]];
  }
}

/** Full post-RA soundness check of one allocation, reached once the arena region CFG probe `pr` is unambiguous. */
export function xaAirRaCheckResultCore(mfn: unknown, target: unknown, res: unknown, pr: unknown): unknown {
  const order = xaAirRaLinOrder(mfn);
  const liv = xaAirRaLiveness(mfn, order, 0n);
  const errs0 = ((!(nth(3n, liv) === null)) ? ["liveness worklist truncated before fixpoint"] : null);
  const ivinfo = xaAirRaBuildIntervals(mfn, order, nth(0n, liv), nth(1n, liv));
  const ivs = xaAirRaIvinfoIvs(ivinfo);
  const clobMap = xaAirRaBuildClobMap(
    target,
    xaAirRaIvinfoSafepoints(ivinfo),
    xaAirRaIvinfoCalls(ivinfo),
    xaAirRaIvinfoClobbers(ivinfo)
  );
  const vregs = al_vec_ref(mfn, 2n);
  const nv = al_len(vregs);
  const locMap = xaAirRaResLocMap(res);
  const locVec = xaAirRaResLocVec(res);
  const countedP = xaAirRaResCountedP(res);
  const nGcSlots = xaAirRaResNGcSlots(res);
  const savedRoots = xaAirRaResSavedRoots(res);
  const savedRawsave = xaAirRaResSavedRawsave(res);
  const savedFpsave = xaAirRaResSavedFpsave(res);
  const kRoots = xaListLen(savedRoots);
  const savedRootM = xaAirRaChkSavedRootsSet(savedRoots, countedP, new Map());
  const savedRawM = xaAirRaWlSetLoop(savedRawsave, new Map());
  const savedFpM = xaAirRaWlSetLoop(savedFpsave, new Map());
  const rawBytes = xaAirRaResRawBytes(res);
  const totBytes = xaAirRaResTotalFrameBytes(res);
  const align = xaAirRaTgtStackAlign(target);
  const hasCatch = al_bool((!(al_vec_ref(mfn, 5n) === null)));
  const cspM = xaAirRaChkCspMap(order, al_vec_ref(mfn, 3n), xaAirRaIvinfoBlkSpans(ivinfo), new Map());
  const hasSp = (
    (!(al_vec_ref(mfn, 4n) === null))
      ? true
      : (
        (!(xaAirRaIvinfoSafepoints(ivinfo) === null))
          ? true
          : (al_truthy(hasCatch) ? hasCatch : xaAirRaChkGcCspP(mapKeys(cspM), cspM))
      )
  );
  const errs1 = (al_truthy(countedP) ? xaAirRaChkSavedRootSlotsOrder(savedRoots, 0n, errs0) : ((!(nGcSlots === 0n)) ? cons("uncounted frame must have n-gc-slots = 0", errs0) : errs0));
  const errs2 = (
    (al_truthy(hasSp) && (!al_truthy(countedP)))
      ? cons("safepointing/catch function must have counted frame", errs1)
      : errs1
  );
  const errs3 = (
    al_truthy(hasCatch)
      ? (() => {
        const __th_1 = errs2;
        const __th_2 = xaAirRaChkAllPresent(xaAirRaTgtRoot(target), savedRootM, "has-catch root", __th_1);
        const __th_3 = xaAirRaChkAllPresent(xaAirRaTgtRawsave(target), savedRawM, "has-catch rawsave", __th_2);
        return xaAirRaChkAllPresent(xaAirRaTgtFpsave(target), savedFpM, "has-catch fpsave", __th_3);
      })()
      : errs2
  );
  const errs4 = (
    ((!vecp(locVec)) || (!(al_len(locVec) === nv)))
      ? cons("loc-vec length mismatch", errs3)
      : xaAirRaChkLocVec(vregs, 0n, nv, locVec, locMap, errs3)
  );
  const chk = xaAirRaChkIvsLoop(ivs, locMap, target, countedP, kRoots, nGcSlots, savedRootM, savedRawM, savedFpM, clobMap, new Map(), new Map(), errs4);
  const buckets = nth(0n, chk);
  const rawSizes = xaAirRaChkPlanRawSizes(xaAirRaResSavePlan(res), nth(1n, chk));
  const errs5 = nth(2n, chk);
  const rstats = xaAirRaChkSumRawSizes(mapKeys(rawSizes), rawSizes, 0n, 0n);
  const n16 = head(rstats);
  const n8 = tail(rstats);
  const effAlign = ((n16 > 0n) ? xaAirRaMax2(16n, align) : align);
  const saveRawBytes = al_wrap((8n * al_wrap(((al_truthy(countedP) ? 0n : kRoots) + al_wrap((xaListLen(savedRawsave) + xaListLen(savedFpsave)))))));
  const reqRaw = xaAirRaAlignUp(
    al_wrap((al_wrap((16n * n16)) + al_wrap((al_wrap((8n * n8)) + saveRawBytes)))),
    effAlign
  );
  const hdrGcBytes = (al_truthy(countedP) ? al_wrap((8n * al_wrap((1n + nGcSlots)))) : 0n);
  const errs6 = (
    (!(al_mod(rawBytes, effAlign) === 0n))
      ? cons(("raw-bytes not aligned to " + al_str(effAlign)), errs5)
      : errs5
  );
  const errs7 = (
    (rawBytes < reqRaw)
      ? cons(("raw-bytes too small: " + (al_str(rawBytes) + (" < " + al_str(reqRaw)))), errs6)
      : errs6
  );
  const errs8 = (
    (totBytes < al_wrap((hdrGcBytes + rawBytes)))
      ? cons("total-frame-bytes smaller than hdr+gc+raw", errs7)
      : errs7
  );
  const errs9 = (
    ((align === 16n) && (!(al_mod(totBytes, 16n) === 0n)))
      ? cons("A64 total frame bytes not 16-byte aligned", errs8)
      : errs8
  );
  const errs10 = (
    ((align === 16n) && al_truthy(countedP) && (!(al_mod(hdrGcBytes, 16n) === 0n)))
      ? cons("A64 counted GC area not 16-byte aligned", errs9)
      : errs9
  );
  const errs11 = xaAirRaChkAllBuckets(mapKeys(buckets), buckets, xaAirRaChkAdjBlks(al_vec_ref(mfn, 3n), 0n, al_len(al_vec_ref(mfn, 3n)), new Map()), xaAirRaChkCcRoots(mfn, order), errs10);
  const errs12 = xaAirRaChkMovesFlags(xaAirRaResMoves(res), xaAirRaIvinfoFlagRanges(ivinfo), errs11);
  const errs13 = xaAirRaChkFlagClobs(xaAirRaIvinfoFlagClobs(ivinfo), errs12);
  const mvMap = xaAirRaChkIndexMoves(xaAirRaResMoves(res), new Map());
  const errs14 = xaAirRaChkConstraintsBlks(al_vec_ref(mfn, 3n), order, xaAirRaIvinfoBlkSpans(ivinfo), locMap, mvMap, errs13);
  const errs15 = xaAirRaChkParcopies(xaAirRaResParcopies(res), errs14);
  const plan = xaAirRaResSavePlan(res);
  const ownedM = xaAirRaChkOwnedSlots(vregs, 0n, nv, locMap, new Map());
  const gcFloor = xaAirRaChkGcFloor(vregs, 0n, nv, locMap, kRoots);
  const acfgIdMap = nth(0n, pr);
  const acfgArenaIn = nth(1n, pr);
  const acfgCstkIn = nth(3n, pr);
  const prec = xaAirRaChkPreciseBlks(order, al_vec_ref(mfn, 3n), xaAirRaIvinfoBlkSpans(ivinfo), nth(0n, liv), nth(1n, liv), acfgCstkIn, locMap, xaAirRaBuildVrepMap(vregs, 0n, nv, new Map()), target, countedP, xaAirRaChkPlanMap(plan, new Map()), xaAirRaChkCcRoots(mfn, order), new Map(), errs15);
  const errs16a = xaAirRaChkArenaExits(xaAirRaIvinfoArenaExits(ivinfo), xaAirRaResScrubPlan(res), ivs, locMap, target, tail(prec), head(prec));
  const errs16 = (
    (al_len(acfgIdMap) === 0n)
      ? errs16a
      : xaAirRaChkArenaCfgBlks(order, xaAirRaMfnBlks(mfn), al_len(xaAirRaMfnBlks(mfn)), acfgIdMap, acfgArenaIn, acfgCstkIn, errs16a)
  );
  const errs18 = xaAirRaChkSavePlan(plan, -1n, cspM, gcFloor, nGcSlots, ownedM, target, errs16);
  const errs19 = (
    al_equal(xaAirRaTgtName(target), "aarch64")
      ? xaAirRaChkA64CspBlks(al_vec_ref(mfn, 3n), 0n, al_len(al_vec_ref(mfn, 3n)), countedP, plan, errs18)
      : errs18
  );
  const finalErrs = reverse(errs19);
  return [al_bool((finalErrs === null)), finalErrs];
}

/**
 * AArch64 cold-safepoint kinds (W13-A): every MIR flag-256 instruction of blocks [i, n) is a flag-257 `l.alloc` or a
 * clobber-free `call` / `call.u` / `call.rt` that kept its safepoint and call bits (never `call.clo`, `call.ext*`, a
 * `nogc` or NHR-demoted call), and a plan holding a GC save slot needs a counted frame.
 */
export function xaAirRaChkA64CspBlks(blks: unknown, i: unknown, n: unknown, countedP: unknown, plan: unknown, errs: unknown): unknown {
  if ((i >= n)) {
    if (((!al_truthy(countedP)) && al_truthy(xaAirRaChkPlanHasGcP(plan)))) {
      return cons("A64 cold-safepoint save plan holds a GC save slot in an uncounted frame", errs);
    } else {
      return errs;
    }
  } else {
    const ms = al_vec_ref(al_vec_ref(blks, i), 4n);
    return xaAirRaChkA64CspBlks(blks, al_wrap((i + 1n)), n, countedP, plan, xaAirRaChkA64CspInsts(ms, 0n, al_len(ms), errs));
  }
}

/** Per-instruction body of xa-air-ra-chk-a64-csp-blks over minsts[i, n). */
export function xaAirRaChkA64CspInsts(ms: unknown, i: unknown, n: unknown, errs: unknown): unknown {
  if ((i >= n)) {
    return errs;
  } else {
    const mi = al_vec_ref(ms, i);
    const op = al_vec_ref(mi, 0n);
    const fl = al_vec_ref(mi, 4n);
    const bad = (
      al_bool((!((fl & 256n) === 0n))) &&
      al_bool((!(al_truthy((
        al_equal(op, "l.alloc")
          ? al_bool(((fl & 259n) === 257n))
          : (
            (al_equal(op, "call") || (al_equal(op, "call.u") || al_equal(op, "call.rt"))) &&
            (al_bool(((fl & 3n) === 3n)) && al_bool((al_vec_ref(mi, 3n) === null)))
          )
      )))))
    );
    return xaAirRaChkA64CspInsts(ms, al_wrap((i + 1n)), n, (
      al_truthy(bad)
        ? cons(("A64 cold safepoint on an ineligible instruction: " + al_str(op)), errs)
        : errs
    ));
  }
}

/** True when a save plan `((pos (reg save-loc rk) ...) ...)` uses a GC save slot. */
export function xaAirRaChkPlanHasGcP(plan: unknown): unknown {
  if ((plan === null)) {
    return null;
  } else if (al_truthy(xaAirRaChkEntsHaveGcP(tail(head(plan))))) {
    return true;
  } else {
    return xaAirRaChkPlanHasGcP(tail(plan));
  }
}

/** True when one position's save entries use a GC save slot. */
export function xaAirRaChkEntsHaveGcP(ents: unknown): unknown {
  if ((ents === null)) {
    return null;
  } else if (al_truthy(xaAirRaGcSlotP(nth(1n, head(ents))))) {
    return true;
  } else {
    return xaAirRaChkEntsHaveGcP(tail(ents));
  }
}

/** Removes the occupancy entry for `vid` from `occ`. */
// local
function xaAirRaOccDropVid(occ: unknown, vid: bigint, acc: unknown): unknown {
  if ((occ === null)) {
    return reverse(acc);
  } else if ((al_vec_ref(tail(tail(head(occ))), 0n) === vid)) {
    return xaRevPrepend(acc, tail(occ));
  } else {
    return xaAirRaOccDropVid(tail(occ), vid, cons(head(occ), acc));
  }
}

/** True when any vreg in `ps` is currently assigned register name `reg-s` in `loc-map`. */
// local
function xaAirRaRecoalHasRegP(ps: unknown, regS: unknown, locMap: unknown): unknown {
  if ((ps === null)) {
    return null;
  } else if (al_equal((locMap.get(head(ps)) ?? null), regS)) {
    return true;
  } else {
    return xaAirRaRecoalHasRegP(tail(ps), regS, locMap);
  }
}

/** Looks up total edge weight of register index `r` in `(idx . w)` list `ws` (0 if absent). */
// local
function xaAirRaRecoalRegW(ws: unknown, r: bigint): bigint {
  if ((ws === null)) {
    return 0n;
  } else if ((head(head(ws)) === r)) {
    return tail(head(ws));
  } else {
    return xaAirRaRecoalRegW(tail(ws), r);
  }
}

/** Picks the heaviest register `r != cur` from `(idx . w)` list `ws` beating `best-w` that fits `rs` without soft hit. */
// local
function xaAirRaRecoalBest(ws: unknown, cur: bigint, occ: unknown, rs: unknown, softv: unknown, vid: bigint, best: bigint, bestW: bigint): bigint {
  if ((ws === null)) {
    return best;
  } else {
    const r = head(head(ws));
    const w = tail(head(ws));
    if (((!(r === cur)) &&
      (w > bestW) &&
      al_truthy(xaAirRaLxFitsAllP(al_vec_ref(occ, r), rs)) &&
      ((softv === null) ||
        (al_vec_ref(softv, r) === null) ||
        (!(al_truthy(xaAirRaSoftHitP(al_vec_ref(softv, r), vid, rs))))))) {
      return xaAirRaRecoalBest(tail(ws), cur, occ, rs, softv, vid, r, w);
    } else {
      return xaAirRaRecoalBest(tail(ws), cur, occ, rs, softv, vid, best, bestW);
    }
  }
}

/**
 * Post-scan weighted edge-copy re-coalescing: moves non-fixed intervals (whose tie hints are unsatisfied and have no
 * coalesced tie-child) into an already-used `ein`/`eout` partner register strictly increasing total coalesced edge weight.
 */
export function xaAirRaLxRecoalLoop(ivs: unknown, cx: unknown, locMap: unknown, occ: unknown, used: bigint): unknown {
  if ((ivs === null)) {
    return locMap;
  } else {
    const iv = head(ivs);
    const vid = al_vec_ref(iv, 0n);
    const ein = xaAirRaIvEin(iv);
    const eout = xaAirRaIvEout(iv);
    const ecw = ((al_len(cx) > 14n) ? al_vec_ref(cx, 14n) : null);
    const curS = (
      ((!(ecw === null)) &&
        ((!(ein === null)) || (!(eout === null))) &&
        (al_vec_ref(iv, 2n) >= 0n) &&
        (al_vec_ref(iv, 6n) === null) &&
        (xaAirRaIvCroot(iv) === null))
        ? (locMap.get(vid) ?? null)
        : null
    );
    const t0 = al_vec_ref(iv, 7n);
    const t2 = xaAirRaIvTied2(iv);
    if (((!stringp(curS)) ||
      ((!(t0 === null)) && al_equal((locMap.get(t0) ?? null), curS)) ||
      ((!(t2 === null)) && al_equal((locMap.get(t2) ?? null), curS)) ||
      ((al_len(cx) > 16n) &&
        al_truthy(xaAirRaRecoalHasRegP(((al_vec_ref(cx, 16n)).get(vid) ?? null), curS, locMap))))) {
      return xaAirRaLxRecoalLoop(tail(ivs), cx, locMap, occ, used);
    } else {
      const code = xaAirRaLxCandCode(iv, al_vec_ref(cx, 3n));
      const cur = ((al_vec_ref(cx, 5n)).get(curS) ?? null);
      const pmask = al_vec_ref(cx, 7n);
      const cmask = ((code === null) ? 0n : (((code === 1n) && (al_vec_ref(cx, 13n)).has(xaAirRaIvClass(iv))) ? xaAirRaBmAndnot(al_vec_ref(pmask, 1n), al_vec_ref(pmask, 0n)) : al_vec_ref(pmask, code)));
      const elig = (
        ((code === null) || (cur === null))
          ? 0n
          : (xaAirRaBmAndnot(cmask, xaAirRaLxClobMask(iv, cx)) & used)
      );
      const rs = xaAirRaIvRanges(iv);
      const wmask = ((elig === 0n) ? 0n : (elig | al_wrap((1n << (cur & 63n)))));
      const ws = (
        (elig === 0n)
          ? null
          : xaAirRaPwAdd(
            eout,
            vid,
            null,
            locMap,
            al_vec_ref(cx, 5n),
            ecw,
            wmask,
            xaAirRaPwAdd(ein, vid, true, locMap, al_vec_ref(cx, 5n), ecw, wmask, null)
          )
      );
      const cw = ((ws === null) ? 0n : xaAirRaRecoalRegW(ws, cur));
      const r = ((ws === null) ? -1n : xaAirRaRecoalBest(ws, cur, occ, rs, al_vec_ref(cx, 11n), vid, -1n, cw));
      if ((r < 0n)) {
        return xaAirRaLxRecoalLoop(tail(ivs), cx, locMap, occ, used);
      } else {
        const occ1 = vecSet(occ, cur, xaAirRaOccDropVid(al_vec_ref(occ, cur), vid, null));
        const occ2 = vecSet(occ1, r, cons(cons(al_vec_ref(iv, 3n), cons(rs, iv)), al_vec_ref(occ1, r)));
        return xaAirRaLxRecoalLoop(tail(ivs), cx, mapPut(locMap, vid, al_vec_ref(al_vec_ref(cx, 4n), r)), occ2, used);
      }
    }
  }
}

/** True when MIR instruction `mi` defines `cv` as a branch-fusible compare, fcmp, or overflow/carry flag. */
// local
function xaAirRaFusedCmpDefP(mi: unknown, cv: bigint): boolean {
  const op = al_vec_ref(mi, 0n);
  const ds = al_vec_ref(mi, 2n);
  if ((pairp(ds) && (tail(ds) === null) && (al_vec_ref(head(ds), 1n) === cv))) {
    return (
      al_equal(op, "l.ult") ||
      (
        al_equal(op, "l.lt") ||
        (
          al_equal(op, "l.eq") ||
          (
            al_equal(op, "l.ne") ||
            (
              al_equal(op, "l.gt") ||
              (
                al_equal(op, "l.ge") ||
                (
                  al_equal(op, "l.le") ||
                  (
                    al_equal(op, "l.ule") ||
                    (al_equal(op, "l.ugt") || (al_equal(op, "l.uge") || al_equal(op, "l.fcmp")))
                  )
                )
              )
            )
          )
        )
      )
    );
  } else if ((pairp(ds) && pairp(tail(ds)) && (al_vec_ref(head(tail(ds)), 1n) === cv))) {
    return (
      al_equal(op, "l.add.ovf") ||
      (
        al_equal(op, "l.sub.ovf") ||
        (al_equal(op, "l.mul.ovf") || (al_equal(op, "l.add.c") || al_equal(op, "l.sub.c")))
      )
    );
  } else {
    return null;
  }
}

/** Discounts pure-immediate x86-64 `l.add` constants (`uses == nil`, weight <= 450) so live loop values beat remat constants. */
// local
/** @unique wm: !i64-vec, -> !i64-vec */
function xaAirRaWvConstInsts(minsts: unknown, i: bigint, n: bigint, wm: bigint[]): bigint[] {
  if ((i >= n)) {
    return wm;
  } else {
    const mi = al_vec_ref(minsts, i);
    const ds = al_vec_ref(mi, 2n);
    const v = (
      ((al_vec_ref(mi, 1n) === null) &&
        pairp(ds) &&
        (tail(ds) === null) &&
        al_equal(al_vec_ref(mi, 0n), "l.add"))
        ? al_vec_ref(head(ds), 1n)
        : -1n
    );
    const c = ((numberp(v) && (v >= 0n) && (v < al_len(wm))) ? al_vec_ref(wm, v) : 0n);
    return xaAirRaWvConstInsts(minsts, al_wrap((i + 1n)), n, (((c > 0n) && (c <= 450n)) ? i64VecSet(wm, v, xaAirRaMax2(1n, (c >> 4n))) : wm));
  }
}

/** Zeros spill weight for single-use branch-fused `b1` flags (`cmp/fcmp/ovf + br`) and discounts x86-64 `l.add` constants. */
// local
/** @unique wm: !i64-vec, -> !i64-vec */
function xaAirRaWvPostBlks(ord: unknown, blks: unknown, dv: unknown, x64P: unknown, wm: bigint[]): bigint[] {
  if ((ord === null)) {
    return wm;
  } else {
    const bid = head(ord);
    const blk = al_vec_ref(blks, bid);
    const ms = al_vec_ref(blk, 4n);
    const nm = al_len(ms);
    const bw = xaAirRaWBlkBw(blk, bid, dv);
    const w1: bigint[] = (al_truthy(x64P) ? xaAirRaWvConstInsts(ms, 0n, nm, wm) : wm); // !unique
    const tm = ((nm >= 2n) ? al_vec_ref(ms, al_wrap((nm - 1n))) : null);
    const tus = (((!(tm === null)) && al_equal(al_vec_ref(tm, 0n), "br")) ? al_vec_ref(tm, 1n) : null);
    const cv = ((pairp(tus) && (tail(tus) === null)) ? al_vec_ref(head(tus), 1n) : -1n);
    const zeroP = (
      numberp(cv)
        ? (
          (cv >= 0n)
            ? (
              (cv < al_len(w1))
                ? (
                  (al_vec_ref(w1, cv) === al_wrap((bw * 2n)))
                    ? xaAirRaFusedCmpDefP(al_vec_ref(ms, al_wrap((nm - 2n))), cv)
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
    return xaAirRaWvPostBlks(tail(ord), blks, dv, x64P, (al_truthy(zeroP) ? i64VecSet(w1, cv, 0n) : w1));
  }
}

/** Computes target-aware loop-depth spill weights (fused-`b1` zeroing and x86-64 const decay before `pwf_` downweight). */
export function xaAirRaComputeWeightsImpl(order: unknown, blks: unknown, vregs: unknown, target: unknown): unknown {
  const dv = xaAirRaLoopDepths(order, blks);
  const n = (vecp(vregs) ? xaAirRaWDenseLen(vregs, 0n, al_len(vregs), 0n) : -1n);
  if ((n < 0n)) {
    return xaAirRaWBlks(order, blks, dv, new Map());
  } else {
    return xaAirRaWvDepriPwf(
      vregs,
      0n,
      al_len(vregs),
      xaAirRaWvPostBlks(order, blks, dv, (al_bool((!(target === null))) && al_equal(xaAirRaTgtName(target), "x86-64")), xaAirRaWvBlks(order, blks, dv, new Array(al_idx(n)).fill(0n)))
    );
  }
}

