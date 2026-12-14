// [Alien pure view (js) | 106 fns, 0 structs | 0 effectful]
// effects: pmap=1
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s) => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x) => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x) => (x ? true : null); // Alien predicates return true or null (nil)
const al_or = (a, b) => (al_truthy(a) ? a : b()); // Alien `or`: first non-nil operand
const al_eq = (a, b) => (a === b ? true : null); // eq: identity (numbers by value; returns true or null)
function al_equal(a, b) { // equal: structural (NaN != NaN even in shared containers); returns true or null
  if (a === null || typeof a !== "object") return a === b ? true : null;
  if (b === null || typeof b !== "object") return null;
  if (Array.isArray(a) !== Array.isArray(b)) return null;
  if (a instanceof Map && b instanceof Map) return (a.size === b.size && [...a].every(([k, v]) => b.has(k) && al_equal(k, k) === true && al_equal(v, b.get(k)) === true)) ? true : null;
  if (a.constructor !== b.constructor) return null;
  const ka = Object.keys(a), kb = Object.keys(b);
  return (ka.length === kb.length && ka.every((k) => Object.prototype.hasOwnProperty.call(b, k) && al_equal(a[k], b[k]) === true)) ? true : null;
}
function al_bytes(s) { // UTF-8 bytes of a string; a lone surrogate U+DC80..U+DCFF stands for the raw byte 0x80..0xFF
  const out = [];
  for (const ch of s) {
    const c = ch.codePointAt(0);
    if (c >= 0xDC80 && c <= 0xDCFF) out.push(c - 0xDC00);
    else for (const b of new TextEncoder().encode(ch)) out.push(b);
  }
  return Uint8Array.from(out);
}
function al_idx(i) { // integer index (BigInt) -> JS Number for array/string access; a float index is an error as in Alien
  if (typeof i !== "bigint") throw new TypeError("index must be an integer");
  return Number(i);
}
function al_len(v) { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
function al_vec_ref(v, i) { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_div(a, b) { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
}
function al_mod(a, b) { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Counts the number of active arena frames currently nested on a LIFO region stack. */
function xaAirVStackArenaDepth(rstk, acc) {
  if ((rstk === null)) {
    return acc;
  } else if (al_eq(head(rstk), sym("arena"))) {
    return xaAirVStackArenaDepth(tail(rstk), al_wrap((acc + 1n)));
  } else {
    return xaAirVStackArenaDepth(tail(rstk), acc);
  }
}

/** Returns the innermost active (catch hid blk idx) frame on a LIFO region stack, or nil. */
function xaAirVStackCatchFrame(rstk) {
  if ((rstk === null)) {
    return null;
  } else if ((pairp(head(rstk)) && al_eq(head(head(rstk)), sym("catch")))) {
    return head(rstk);
  } else {
    return xaAirVStackCatchFrame(tail(rstk));
  }
}

/** Returns the arena nesting depth strictly below the innermost active catch frame on `rstk`. */
function xaAirVStackCatchArenaDepth(rstk) {
  if ((rstk === null)) {
    return 0n;
  } else if ((pairp(head(rstk)) && al_eq(head(head(rstk)), sym("catch")))) {
    return xaAirVStackArenaDepth(tail(rstk), 0n);
  } else {
    return xaAirVStackCatchArenaDepth(tail(rstk));
  }
}

/** Rejects handler uses of SSA values defined in the same block at or after the h.catch.enter site. */
function xaAirVCheckLateCatchVars(vars, ceBlk, ceIdx, valtbl, fnName, blkName, src, errs) {
  if ((vars === null)) {
    return errs;
  } else {
    const vn = head(vars);
    const ve = xaAirVValEntry(vn, valtbl);
    if ((ve === null)) {
      return xaAirVCheckLateCatchVars(tail(vars), ceBlk, ceIdx, valtbl, fnName, blkName, src, errs);
    } else {
      const defBlk = nth(3n, ve);
      const defIdx = nth(4n, ve);
      if (((defBlk === ceBlk) && (defIdx >= ceIdx))) {
        return xaAirVCheckLateCatchVars(tail(vars), ceBlk, ceIdx, valtbl, fnName, blkName, src, xaAirVPushErr(
          errs,
          fnName,
          blkName,
          src,
          ("Catch handler uses value " + (al_str(vn) + " defined after h.catch.enter"))
        ));
      } else {
        return xaAirVCheckLateCatchVars(tail(vars), ceBlk, ceIdx, valtbl, fnName, blkName, src, errs);
      }
    }
  }
}

/** Audits all instruction and terminator uses in a handler block for post-h.catch.enter definitions. */
function xaAirVCheckLateHandlerBlk(hblk, ceBlk, ceIdx, valtbl, fnName, errs) {
  const bname = xaAirBlkName(hblk);
  const insts = xaAirBlkInsts(hblk);
  const n = xaAirVNinsts(insts);
  const e1 = xaAirVCheckLateHandlerInsts(insts, 0n, n, ceBlk, ceIdx, valtbl, fnName, bname, errs);
  const term = xaAirBlkTerm(hblk);
  if ((term === null)) {
    return e1;
  } else {
    return xaAirVCheckLateCatchVars(xaAirVTermVars(term), ceBlk, ceIdx, valtbl, fnName, bname, xaAirTermSrc(term), e1);
  }
}

/** Checks all instructions in a handler-reachable block for illegal late-catch variable uses. */
function xaAirVCheckLateHandlerInsts(insts, i, n, ceBlk, ceIdx, valtbl, fnName, blkName, errs) {
  if ((i >= n)) {
    return errs;
  } else {
    const inst = xaAirVInstAt(insts, i);
    return xaAirVCheckLateHandlerInsts(insts, al_wrap((i + 1n)), n, ceBlk, ceIdx, valtbl, fnName, blkName, xaAirVCheckLateCatchVars(xaAirVInstVars(inst), ceBlk, ceIdx, valtbl, fnName, blkName, xaAirInstSrc(inst), errs));
  }
}

/** Enqueues unvisited successor blocks onto a traversal worklist while updating the visited set. */
function xaAirVPushUnvisited(succs, wl, visited) {
  if ((succs === null)) {
    return cons(wl, visited);
  } else {
    const s = head(succs);
    if (al_truthy(xaSbHasP(s, visited))) {
      return xaAirVPushUnvisited(tail(succs), wl, visited);
    } else {
      return xaAirVPushUnvisited(tail(succs), cons(s, wl), xaSbPut(s, true, visited));
    }
  }
}

/** Worklist traversal checking all blocks reachable from a catch handler for post-h.catch.enter uses. */
function xaAirVCheckLateHandlerWl(wl, visited, ceBlk, ceIdx, blocks, succsM, valtbl, fnName, errs) {
  if ((wl === null)) {
    return errs;
  } else {
    const bid = head(wl);
    const rem = tail(wl);
    const blk = xaAirVBlkAt(blocks, bid);
    const e1 = xaAirVCheckLateHandlerBlk(blk, ceBlk, ceIdx, valtbl, fnName, errs);
    const succs = xaSbGetVal(bid, succsM);
    const pr = xaAirVPushUnvisited(succs, rem, visited);
    return xaAirVCheckLateHandlerWl(head(pr), tail(pr), ceBlk, ceIdx, blocks, succsM, valtbl, fnName, e1);
  }
}

/** Initiates handler reachability checking (excluding re-entry to the catch block) for late variable uses. */
function xaAirVCheckLateHandlerReach(hid, ceBlk, ceIdx, blocks, succsM, valtbl, fnName, errs) {
  if ((hid === ceBlk)) {
    return errs;
  } else {
    const vis = xaSbPut(hid, true, xaSbPut(ceBlk, true, new Map()));
    return xaAirVCheckLateHandlerWl([hid], vis, ceBlk, ceIdx, blocks, succsM, valtbl, fnName, errs);
  }
}

/** Abstractly executes catch/arena enter and exit ops on the LIFO region stack, flagging non-LIFO mismatches. */
function xaAirVStepRegionInsts(insts, i, n, b, rstk, blocks, blkidx, succsM, valtbl, fnName, blkName, errs, handlerTargets) {
  if ((i >= n)) {
    return [rstk, errs, reverse(handlerTargets)];
  } else {
    const inst = xaAirVInstAt(insts, i);
    const op = xaAirInstOp(inst);
    const opstr = al_str(op);
    const flags = xaAirVOpFlags(xaAirOpInfo(op));
    const src = xaAirInstSrc(inst);
    if (((!((flags & 128n) === 0n)) || al_equal(opstr, "h.catch.enter"))) {
      const hes = xaAirVInstHandlerEdgesArgs(xaAirInstArgs(inst), blkidx, null);
      const hid = (pairp(hes) ? head(head(hes)) : null);
      const e1 = ((hid === null) ? errs : ((succsM === null) ? xaAirVCheckLateHandlerBlk(xaAirVBlkAt(blocks, hid), b, i, valtbl, fnName, errs) : xaAirVCheckLateHandlerReach(hid, b, i, blocks, succsM, valtbl, fnName, errs)));
      const nht = ((hid === null) ? handlerTargets : cons([hid, rstk], handlerTargets));
      const nr = cons([sym("catch"), hid, b, i], rstk);
      return xaAirVStepRegionInsts(insts, al_wrap((i + 1n)), n, b, nr, blocks, blkidx, succsM, valtbl, fnName, blkName, e1, nht);
    } else if (((!((flags & 256n) === 0n)) || al_equal(opstr, "h.catch.exit"))) {
      if (((rstk === null) || (!(pairp(head(rstk)) && al_eq(head(head(rstk)), sym("catch")))))) {
        return xaAirVStepRegionInsts(insts, al_wrap((i + 1n)), n, b, rstk, blocks, blkidx, succsM, valtbl, fnName, blkName, xaAirVPushErr(
          errs,
          fnName,
          blkName,
          src,
          "h.catch.exit without matching active catch frame (non-LIFO)"
        ), handlerTargets);
      } else {
        return xaAirVStepRegionInsts(insts, al_wrap((i + 1n)), n, b, tail(rstk), blocks, blkidx, succsM, valtbl, fnName, blkName, errs, handlerTargets);
      }
    } else if (((!((flags & 32n) === 0n)) || al_equal(opstr, "h.arena.enter"))) {
      return xaAirVStepRegionInsts(insts, al_wrap((i + 1n)), n, b, cons(sym("arena"), rstk), blocks, blkidx, succsM, valtbl, fnName, blkName, errs, handlerTargets);
    } else if (((!((flags & 64n) === 0n)) || al_equal(opstr, "h.arena.exit"))) {
      if (((rstk === null) || (!(al_eq(head(rstk), sym("arena")))))) {
        return xaAirVStepRegionInsts(insts, al_wrap((i + 1n)), n, b, rstk, blocks, blkidx, succsM, valtbl, fnName, blkName, xaAirVPushErr(
          errs,
          fnName,
          blkName,
          src,
          "h.arena.exit without matching active arena frame (non-LIFO)"
        ), handlerTargets);
      } else {
        return xaAirVStepRegionInsts(insts, al_wrap((i + 1n)), n, b, tail(rstk), blocks, blkidx, succsM, valtbl, fnName, blkName, errs, handlerTargets);
      }
    } else {
      return xaAirVStepRegionInsts(insts, al_wrap((i + 1n)), n, b, rstk, blocks, blkidx, succsM, valtbl, fnName, blkName, errs, handlerTargets);
    }
  }
}

/** Propagates an exit region stack to successor blocks and flags stack mismatches at CFG merge points. */
function xaAirVPropRstackTargets(targets, rstk, blocks, rstackM, wl, inWl, fnName, src, errs) {
  if ((targets === null)) {
    return [rstackM, wl, inWl, errs];
  } else {
    const tb = head(targets);
    const rh = xaSbGet(tb, rstackM);
    if ((rh === null)) {
      const wp = xaAirVWlPush(tb, wl, inWl);
      return xaAirVPropRstackTargets(tail(targets), rstk, blocks, xaSbPut(tb, rstk, rstackM), head(wp), tail(wp), fnName, src, errs);
    } else if (al_equal(tail(rh), rstk)) {
      return xaAirVPropRstackTargets(tail(targets), rstk, blocks, rstackM, wl, inWl, fnName, src, errs);
    } else {
      const tbname = xaAirBlkName(xaAirVBlkAt(blocks, tb));
      return xaAirVPropRstackTargets(tail(targets), rstk, blocks, rstackM, wl, inWl, fnName, src, xaAirVPushErr(errs, fnName, tbname, src, ("Region stack mismatch at merge block " + al_str(tbname))));
    }
  }
}

/** Propagates the pre-catch region stack to each h.catch.enter handler target. */
function xaAirVPropRstackHandlers(hlist, blocks, rstackM, wl, inWl, fnName, errs) {
  if ((hlist === null)) {
    return [rstackM, wl, inWl, errs];
  } else {
    const h = head(hlist);
    const res = xaAirVPropRstackTargets([head(h)], nth(1n, h), blocks, rstackM, wl, inWl, fnName, null, errs);
    return xaAirVPropRstackHandlers(tail(hlist), blocks, head(res), nth(1n, res), nth(2n, res), fnName, nth(3n, res));
  }
}

/** Worklist pass verifying consistent LIFO catch/arena stacks across reachable blocks and empty stacks on exit. */
function xaAirVRegionDepthLoop(wl, inWl, blocks, blkidx, succsM, valtbl, rstackM, fnName, errs) {
  if ((wl === null)) {
    return cons(rstackM, errs);
  } else {
    const b = head(wl);
    const remWl = tail(wl);
    const remIwl = xaAirVSetDel(b, inWl);
    const rh = xaSbGet(b, rstackM);
    const rstk = tail(rh);
    const blk = xaAirVBlkAt(blocks, b);
    const bname = xaAirBlkName(blk);
    const insts = xaAirBlkInsts(blk);
    const sres = xaAirVStepRegionInsts(insts, 0n, xaAirVNinsts(insts), b, rstk, blocks, blkidx, succsM, valtbl, fnName, bname, errs, null);
    const orstk = head(sres);
    const e1 = nth(1n, sres);
    const htargets = nth(2n, sres);
    const term = xaAirBlkTerm(blk);
    const e2 = (
      (term === null)
        ? e1
        : (() => {
          const top = al_str(xaAirTermOp(term));
          const tsrc = xaAirTermSrc(term);
          if (al_equal(top, "ret")) {
            if ((orstk === null)) {
              return e1;
            } else {
              return xaAirVPushErr(e1, fnName, bname, tsrc, "ret with non-empty catch/arena region stack");
            }
          } else if (al_truthy(xaAirVTailcallOpP(top))) {
            if ((orstk === null)) {
              return e1;
            } else {
              return xaAirVPushErr(e1, fnName, bname, tsrc, (top + " illegal inside catch/arena region"));
            }
          } else {
            return e1;
          }
        })()
    );
    const tedges = ((term === null) ? null : xaAirVTermEdgesLoop(xaAirTermArgs(term), blkidx, null));
    const tsuccs = xaAirVEdgesToSuccs(tedges, null);
    const pres1 = xaAirVPropRstackTargets(tsuccs, orstk, blocks, rstackM, remWl, remIwl, fnName, ((term === null) ? null : xaAirTermSrc(term)), e2);
    const pres2 = xaAirVPropRstackHandlers(htargets, blocks, head(pres1), nth(1n, pres1), nth(2n, pres1), fnName, nth(3n, pres1));
    return xaAirVRegionDepthLoop(nth(1n, pres2), nth(2n, pres2), blocks, blkidx, succsM, valtbl, head(pres2), fnName, nth(3n, pres2));
  }
}

/** Moves arena-allocated SSA values deeper than the new arena depth from live avals into the killed set. */
function xaAirVKillArenaAbove(vnames, avals, killed, newAd) {
  if ((vnames === null)) {
    return cons(avals, killed);
  } else {
    const vn = head(vnames);
    const ad = xaSbGetVal(vn, avals);
    if (((!(ad === null)) && (ad > newAd))) {
      return xaAirVKillArenaAbove(tail(vnames), xaAirVSetDel(vn, avals), xaSbPut(vn, true, killed), newAd);
    } else {
      return xaAirVKillArenaAbove(tail(vnames), avals, killed, newAd);
    }
  }
}

/** Records newly defined val destinations at the current arena depth and clears them from the killed set. */
function xaAirVAddArenaDsts(dsts, ad, avals, killed) {
  if ((dsts === null)) {
    return cons(avals, killed);
  } else {
    const d = head(dsts);
    const nm = xaAirVDstName(d);
    const ty = xaAirVDstType(d);
    const k2 = xaAirVSetDel(nm, killed);
    const a2 = (((ad > 0n) && al_truthy(xaAirVTypeIsP(ty, "val"))) ? xaSbPut(nm, ad, avals) : avals);
    return xaAirVAddArenaDsts(tail(dsts), ad, a2, k2);
  }
}

/** Reports verifier errors whenever an instruction or terminator references an arena val killed by h.arena.exit. */
function xaAirVCheckKilledVars(vars, killed, emitP, fnName, blkName, src, errs) {
  if (((emitP === null) || (vars === null))) {
    return errs;
  } else {
    const vn = head(vars);
    if ((!(al_truthy(xaSbHasP(vn, killed))))) {
      return xaAirVCheckKilledVars(tail(vars), killed, emitP, fnName, blkName, src, errs);
    } else {
      return xaAirVCheckKilledVars(tail(vars), killed, emitP, fnName, blkName, src, xaAirVPushErr(
        errs,
        fnName,
        blkName,
        src,
        ("Use of killed arena val " + (al_str(vn) + " after h.arena.exit"))
      ));
    }
  }
}

/** Steps arena-lifetime tracking across a block, killing values on h.arena.exit and collecting handler snapshots. */
function xaAirVStepArenaInsts(insts, i, n, rstk, avals, killed, orderedVars, blkidx, emitP, fnName, blkName, errs, handlerOuts) {
  if ((i >= n)) {
    return [rstk, avals, killed, errs, handlerOuts];
  } else {
    const inst = xaAirVInstAt(insts, i);
    const op = xaAirInstOp(inst);
    const opstr = al_str(op);
    const flags = xaAirVOpFlags(xaAirOpInfo(op));
    const dsts = xaAirInstDsts(inst);
    const src = xaAirInstSrc(inst);
    const ad = xaAirVStackArenaDepth(rstk, 0n);
    const e1 = xaAirVCheckKilledVars(xaAirVInstVars(inst), killed, emitP, fnName, blkName, src, errs);
    const cf = xaAirVStackCatchFrame(rstk);
    const nh1 = (
      ((!(cf === null)) && (!(nth(1n, cf) === null)) && al_truthy(xaAirVAnyCallOpP(opstr)))
        ? (() => {
          const hid = nth(1n, cf);
          const hAd = xaAirVStackCatchArenaDepth(rstk);
          const akeys = (((avals === null) || (al_len(avals) === 0n)) ? null : mapKeys(avals));
          const kres = xaAirVKillArenaAbove(akeys, avals, killed, hAd);
          return cons([[[hid, null, true]], head(kres), tail(kres)], handlerOuts);
        })()
        : handlerOuts
    );
    if (((!((flags & 128n) === 0n)) || al_equal(opstr, "h.catch.enter"))) {
      const hedges = xaAirVInstHandlerEdgesArgs(xaAirInstArgs(inst), blkidx, null);
      const akeys = (((avals === null) || (al_len(avals) === 0n)) ? null : mapKeys(avals));
      const res = xaAirVKillArenaAbove(akeys, avals, killed, ad);
      const hout = [hedges, head(res), tail(res)];
      const dk = xaAirVAddArenaDsts(dsts, ad, avals, killed);
      const hid = (pairp(hedges) ? head(head(hedges)) : null);
      const nr = cons([sym("catch"), hid, 0n, 0n], rstk);
      return xaAirVStepArenaInsts(insts, al_wrap((i + 1n)), n, nr, head(dk), tail(dk), orderedVars, blkidx, emitP, fnName, blkName, e1, cons(hout, nh1));
    } else if (((!((flags & 256n) === 0n)) || al_equal(opstr, "h.catch.exit"))) {
      const nr = (
        (pairp(rstk) && pairp(head(rstk)) && al_eq(head(head(rstk)), sym("catch")))
          ? tail(rstk)
          : rstk
      );
      const nad = xaAirVStackArenaDepth(nr, 0n);
      const dk = xaAirVAddArenaDsts(dsts, nad, avals, killed);
      return xaAirVStepArenaInsts(insts, al_wrap((i + 1n)), n, nr, head(dk), tail(dk), orderedVars, blkidx, emitP, fnName, blkName, e1, nh1);
    } else if (((!((flags & 32n) === 0n)) || al_equal(opstr, "h.arena.enter"))) {
      const nr = cons(sym("arena"), rstk);
      const nad = al_wrap((ad + 1n));
      const dk = xaAirVAddArenaDsts(dsts, nad, avals, killed);
      return xaAirVStepArenaInsts(insts, al_wrap((i + 1n)), n, nr, head(dk), tail(dk), orderedVars, blkidx, emitP, fnName, blkName, e1, nh1);
    } else if (((!((flags & 64n) === 0n)) || al_equal(opstr, "h.arena.exit"))) {
      const nr = ((pairp(rstk) && al_eq(head(rstk), sym("arena"))) ? tail(rstk) : rstk);
      const nad = xaAirVStackArenaDepth(nr, 0n);
      const akeys = (((avals === null) || (al_len(avals) === 0n)) ? null : mapKeys(avals));
      const kres = xaAirVKillArenaAbove(akeys, avals, killed, nad);
      const dk = xaAirVAddArenaDsts(dsts, nad, head(kres), tail(kres));
      return xaAirVStepArenaInsts(insts, al_wrap((i + 1n)), n, nr, head(dk), tail(dk), orderedVars, blkidx, emitP, fnName, blkName, e1, nh1);
    } else {
      const dk = xaAirVAddArenaDsts(dsts, ad, avals, killed);
      return xaAirVStepArenaInsts(insts, al_wrap((i + 1n)), n, rstk, head(dk), tail(dk), orderedVars, blkidx, emitP, fnName, blkName, e1, nh1);
    }
  }
}

/** Joins two arena-depth maps at a merge point by taking the maximum (deepest) arena depth per value. */
function xaAirVMergeArenaValsLoop(keys, m1, m2, acc) {
  if ((keys === null)) {
    return acc;
  } else {
    const k = head(keys);
    const v1 = xaSbGetVal(k, m1);
    const v2 = xaSbGetVal(k, m2);
    if (((v1 === null) && (v2 === null))) {
      return xaAirVMergeArenaValsLoop(tail(keys), m1, m2, acc);
    } else if ((v1 === null)) {
      return xaAirVMergeArenaValsLoop(tail(keys), m1, m2, xaSbPut(k, v2, acc));
    } else if ((v2 === null)) {
      return xaAirVMergeArenaValsLoop(tail(keys), m1, m2, xaSbPut(k, v1, acc));
    } else {
      const v = ((v1 >= v2) ? v1 : v2);
      return xaAirVMergeArenaValsLoop(tail(keys), m1, m2, xaSbPut(k, v, acc));
    }
  }
}

/** Checks key-by-key depth equality between two arena-value depth maps of equal size. */
function xaAirVArenaValsEqLoop(keys, m1, m2) {
  if ((keys === null)) {
    return true;
  } else {
    const k = head(keys);
    const v1 = xaSbGetVal(k, m1);
    const v2 = xaSbGetVal(k, m2);
    if (((v1 === null) && (v2 === null))) {
      return xaAirVArenaValsEqLoop(tail(keys), m1, m2);
    } else if (((v1 === null) || (v2 === null))) {
      return null;
    } else if ((v1 === v2)) {
      return xaAirVArenaValsEqLoop(tail(keys), m1, m2);
    } else {
      return null;
    }
  }
}

/** Tests whether two arena-value depth maps are identical for dataflow fixpoint convergence. */
function xaAirVArenaValsEqP(m1, m2, orderedVars) {
  const n1 = ((m1 === null) ? 0n : al_len(m1));
  const n2 = ((m2 === null) ? 0n : al_len(m2));
  if ((!(n1 === n2))) {
    return null;
  } else if ((n1 === 0n)) {
    return true;
  } else {
    return xaAirVArenaValsEqLoop(mapKeys(m1), m1, m2);
  }
}

/** Transfers arena-depth and killed status from edge arguments to a successor block's parameters. */
function xaAirVArenaEdgeParams(argOps, params, tbAd, aout, kout, aacc, kacc) {
  if (((argOps === null) || (params === null))) {
    return cons(aacc, kacc);
  } else {
    const aop = head(argOps);
    const bp = head(params);
    const bnm = xaAirVParamName(bp);
    const bty = xaAirVParamType(bp);
    if (al_eq(xaAirVOpTag(aop), sym("var"))) {
      const anm = xaAirVOpArg1(aop);
      const k2 = ((!(al_truthy(xaSbHasP(anm, kout)))) ? kacc : xaSbPut(bnm, true, kacc));
      const ad = xaSbGetVal(anm, aout);
      const a2 = ((al_truthy(xaAirVTypeIsP(bty, "val")) && (!(ad === null))) ? xaSbPut(bnm, ad, aacc) : aacc);
      return xaAirVArenaEdgeParams(tail(argOps), tail(params), tbAd, aout, kout, a2, k2);
    } else {
      return xaAirVArenaEdgeParams(tail(argOps), tail(params), tbAd, aout, kout, aacc, kacc);
    }
  }
}

/** Propagates arena-value and killed sets across outgoing CFG edges, enqueuing successors on changes. */
function xaAirVPropArenaEdges(edges, aout, kout, blocks, rstackM, ainM, kinM, wl, inWl, orderedVars) {
  if ((edges === null)) {
    return [ainM, kinM, wl, inWl];
  } else {
    const ed = head(edges);
    const tb = head(ed);
    const argOps = nth(1n, ed);
    const tblk = xaAirVBlkAt(blocks, tb);
    const tparams = xaAirBlkParams(tblk);
    const rh = xaSbGet(tb, rstackM);
    const tbAd = ((rh === null) ? 0n : xaAirVStackArenaDepth(tail(rh), 0n));
    const aclean = xaAirVSetDelParams(tparams, aout);
    const kclean = xaAirVSetDelParams(tparams, kout);
    const ep = xaAirVArenaEdgeParams(argOps, tparams, tbAd, aout, kout, aclean, kclean);
    const edgeA = head(ep);
    const edgeK = tail(ep);
    const oldAh = xaSbGet(tb, ainM);
    const oldKh = xaSbGet(tb, kinM);
    const seenP = al_bool((!(oldAh === null)));
    const newA = ((seenP === null) ? edgeA : (((tail(oldAh) === null) || (al_len(tail(oldAh)) === 0n)) ? edgeA : (((edgeA === null) || (al_len(edgeA) === 0n)) ? tail(oldAh) : xaAirVMergeArenaValsLoop(mapKeys(edgeA), tail(oldAh), edgeA, tail(oldAh)))));
    const newK = ((seenP === null) ? edgeK : xaAirVSetUnion(tail(oldKh), edgeK, orderedVars));
    const changed = (
      (seenP === null)
        ? true
        : (
          (!(al_truthy(xaAirVArenaValsEqP(tail(oldAh), newA, orderedVars))))
            ? true
            : xaAirVSetGrewP(tail(oldKh), newK)
        )
    );
    const wp = (al_truthy(changed) ? xaAirVWlPush(tb, wl, inWl) : cons(wl, inWl));
    return xaAirVPropArenaEdges(tail(edges), aout, kout, blocks, rstackM, xaSbPut(tb, newA, ainM), xaSbPut(tb, newK, kinM), head(wp), tail(wp), orderedVars);
  }
}

/** Propagates mid-block catch/call arena snapshots to handler targets during arena dataflow. */
function xaAirVPropArenaHandlers(houts, blocks, rstackM, ainM, kinM, wl, inWl, orderedVars) {
  if ((houts === null)) {
    return [ainM, kinM, wl, inWl];
  } else {
    const ho = head(houts);
    const res = xaAirVPropArenaEdges(head(ho), nth(1n, ho), nth(2n, ho), blocks, rstackM, ainM, kinM, wl, inWl, orderedVars);
    return xaAirVPropArenaHandlers(tail(houts), blocks, rstackM, head(res), nth(1n, res), nth(2n, res), nth(3n, res), orderedVars);
  }
}

/** Forward fixpoint dataflow computing may-be-arena-allocated and may-be-killed value sets across blocks. */
function xaAirVArenaDfLoop(wl, inWl, blocks, blkidx, rstackM, ainM, kinM, orderedVars) {
  if ((wl === null)) {
    return cons(ainM, kinM);
  } else {
    const b = head(wl);
    const remWl = tail(wl);
    const remIwl = xaAirVSetDel(b, inWl);
    const rh = xaSbGet(b, rstackM);
    if ((rh === null)) {
      return xaAirVArenaDfLoop(remWl, remIwl, blocks, blkidx, rstackM, ainM, kinM, orderedVars);
    } else {
      const rstk = tail(rh);
      const blk = xaAirVBlkAt(blocks, b);
      const insts = xaAirBlkInsts(blk);
      const ai = (() => {
        const h = xaSbGet(b, ainM);
        if ((h === null)) {
          return new Map();
        } else {
          return tail(h);
        }
      })();
      const ki = (() => {
        const h = xaSbGet(b, kinM);
        if ((h === null)) {
          return new Map();
        } else {
          return tail(h);
        }
      })();
      const sres = xaAirVStepArenaInsts(insts, 0n, xaAirVNinsts(insts), rstk, ai, ki, orderedVars, blkidx, null, null, null, null, null);
      const orstk = head(sres);
      const aout = nth(1n, sres);
      const kout = nth(2n, sres);
      const houts0 = nth(4n, sres);
      const term = xaAirBlkTerm(blk);
      const cf = xaAirVStackCatchFrame(orstk);
      const houts = (
        ((!(term === null)) &&
          (!(cf === null)) &&
          (!(nth(1n, cf) === null)) &&
          al_equal(al_str(xaAirTermOp(term)), "h.catch-ret"))
          ? (() => {
            const hid = nth(1n, cf);
            const hAd = xaAirVStackCatchArenaDepth(orstk);
            const akeys = (((aout === null) || (al_len(aout) === 0n)) ? null : mapKeys(aout));
            const kres = xaAirVKillArenaAbove(akeys, aout, kout, hAd);
            return cons([[[hid, null, true]], head(kres), tail(kres)], houts0);
          })()
          : houts0
      );
      const tedges = ((term === null) ? null : xaAirVTermEdgesLoop(xaAirTermArgs(term), blkidx, null));
      const p1 = xaAirVPropArenaEdges(tedges, aout, kout, blocks, rstackM, ainM, kinM, remWl, remIwl, orderedVars);
      const p2 = xaAirVPropArenaHandlers(houts, blocks, rstackM, head(p1), nth(1n, p1), nth(2n, p1), nth(3n, p1), orderedVars);
      return xaAirVArenaDfLoop(nth(2n, p2), nth(3n, p2), blocks, blkidx, rstackM, head(p2), nth(1n, p2), orderedVars);
    }
  }
}

/** Emits final use-after-h.arena.exit diagnostics across all blocks using the converged arena dataflow result. */
function xaAirVArenaEmitBlks(blocks, b, nb, rstackM, ainM, kinM, orderedVars, blkidx, fnName, errs) {
  if ((b >= nb)) {
    return errs;
  } else {
    const rh = xaSbGet(b, rstackM);
    const rstk = ((rh === null) ? null : tail(rh));
    const blk = xaAirVBlkAt(blocks, b);
    const bname = xaAirBlkName(blk);
    const insts = xaAirBlkInsts(blk);
    const ai = (() => {
      const h = xaSbGet(b, ainM);
      if ((h === null)) {
        return new Map();
      } else {
        return tail(h);
      }
    })();
    const ki = (() => {
      const h = xaSbGet(b, kinM);
      if ((h === null)) {
        return new Map();
      } else {
        return tail(h);
      }
    })();
    const sres = xaAirVStepArenaInsts(insts, 0n, xaAirVNinsts(insts), rstk, ai, ki, orderedVars, blkidx, true, fnName, bname, errs, null);
    const kout = nth(2n, sres);
    const e1 = nth(3n, sres);
    const term = xaAirBlkTerm(blk);
    const e2 = (
      (term === null)
        ? e1
        : xaAirVCheckKilledVars(xaAirVTermVars(term), kout, true, fnName, bname, xaAirTermSrc(term), e1)
    );
    return xaAirVArenaEmitBlks(blocks, al_wrap((b + 1n)), nb, rstackM, ainM, kinM, orderedVars, blkidx, fnName, e2);
  }
}

/** Checks unreachable blocks in isolation for non-LIFO region ops and ret/tailcall with open regions. */
function xaAirVCheckUnreachRegions(blocks, b, nb, rstackM, blkidx, succsM, valtbl, fnName, errs) {
  if ((b >= nb)) {
    return errs;
  } else if (al_truthy(xaSbHasP(b, rstackM))) {
    return xaAirVCheckUnreachRegions(blocks, al_wrap((b + 1n)), nb, rstackM, blkidx, succsM, valtbl, fnName, errs);
  } else {
    const blk = xaAirVBlkAt(blocks, b);
    const bname = xaAirBlkName(blk);
    const insts = xaAirBlkInsts(blk);
    const sres = xaAirVStepRegionInsts(insts, 0n, xaAirVNinsts(insts), b, null, blocks, blkidx, succsM, valtbl, fnName, bname, errs, null);
    const orstk = head(sres);
    const e1 = nth(1n, sres);
    const term = xaAirBlkTerm(blk);
    const e2 = (
      (term === null)
        ? e1
        : (() => {
          const top = al_str(xaAirTermOp(term));
          const tsrc = xaAirTermSrc(term);
          if ((al_equal(top, "ret") && (!(orstk === null)))) {
            return xaAirVPushErr(e1, fnName, bname, tsrc, "ret with non-empty catch/arena region stack");
          } else if ((al_truthy(xaAirVTailcallOpP(top)) && (!(orstk === null)))) {
            return xaAirVPushErr(e1, fnName, bname, tsrc, (top + " illegal inside catch/arena region"));
          } else {
            return e1;
          }
        })()
    );
    return xaAirVCheckUnreachRegions(blocks, al_wrap((b + 1n)), nb, rstackM, blkidx, succsM, valtbl, fnName, e2);
  }
}

/** Orchestrates LIFO catch/arena stack verification and (when arena ops exist) arena lifetime kill checking. */
function xaAirVCheckRegionsCfg(fn, orderedVars, checkArenaP, succsM, errs) {
  const blocks = xaAirFnBlocks(fn);
  const nb = xaAirVNblks(blocks);
  const blkidx = xaAirFnBlkidx(fn);
  const valtbl = xaAirFnValtbl(fn);
  const fnName = xaAirFnName(fn);
  const dres = xaAirVRegionDepthLoop([0n], xaSbPut(0n, true, new Map()), blocks, blkidx, succsM, valtbl, xaSbPut(0n, null, new Map()), fnName, errs);
  const rstackM = head(dres);
  const e1 = tail(dres);
  const e2 = xaAirVCheckUnreachRegions(blocks, 0n, nb, rstackM, blkidx, succsM, valtbl, fnName, e1);
  if ((checkArenaP === null)) {
    return cons(rstackM, e2);
  } else {
    const ares = xaAirVArenaDfLoop([0n], xaSbPut(0n, true, new Map()), blocks, blkidx, rstackM, xaSbPut(0n, new Map(), new Map()), xaSbPut(0n, new Map(), new Map()), orderedVars);
    return cons(
      rstackM,
      xaAirVArenaEmitBlks(blocks, 0n, nb, rstackM, head(ares), tail(ares), orderedVars, blkidx, fnName, e2)
    );
  }
}

/** Builds the CFG and runs region verification with optional arena-kill checking. */
function xaAirVCheckRegionsExt(fn, orderedVars, checkArenaP, errs) {
  const blocks = xaAirFnBlocks(fn);
  const nb = xaAirVNblks(blocks);
  const blkidx = xaAirFnBlkidx(fn);
  const cfg = xaAirVBuildCfgLoop(blocks, 0n, nb, blkidx, new Map(), new Map(), new Map(), new Map(), new Map());
  return xaAirVCheckRegionsCfg(fn, orderedVars, checkArenaP, nth(1n, cfg), errs);
}

/** Runs full catch/arena region and arena-kill verification on a function. */
function xaAirVCheckRegions(fn, orderedVars, errs) {
  return xaAirVCheckRegionsExt(fn, orderedVars, true, errs);
}

/** Tests whether any var operand in an argument list is present in a taint or tracking map. */
function xaAirVArgsAnyInMapP(args, m) {
  if ((args === null)) {
    return null;
  } else {
    const a = head(args);
    if ((al_eq(xaAirVOpTag(a), sym("var")) && al_truthy(xaSbHasP(xaAirVOpArg1(a), m)))) {
      return true;
    } else {
      return xaAirVArgsAnyInMapP(tail(args), m);
    }
  }
}

/** Tests whether an instruction introduces or propagates a raw heap ptr (l.addr/l.alloc or tainted ptr input). */
function xaAirVInstDefinesHeapPtrP(inst, hptrs) {
  const dsts = xaAirInstDsts(inst);
  const opstr = al_str(xaAirInstOp(inst));
  if ((dsts === null)) {
    return null;
  } else if ((al_equal(opstr, "l.addr") || al_equal(opstr, "l.alloc") || al_equal(opstr, "l.alloc.fill"))) {
    return true;
  } else if (al_truthy(xaAirVTypeIsP(xaAirVDstType(head(dsts)), "ptr"))) {
    return xaAirVArgsAnyInMapP(xaAirInstArgs(inst), hptrs);
  } else {
    return null;
  }
}

/** Scans a block's instructions to taint newly defined heap-derived ptr SSA values. */
function xaAirVHeapPtrInsts(insts, i, n, m, changed) {
  if ((i >= n)) {
    return cons(m, changed);
  } else {
    const inst = xaAirVInstAt(insts, i);
    const dsts = xaAirInstDsts(inst);
    if ((pairp(dsts) && al_truthy(xaAirVInstDefinesHeapPtrP(inst, m)))) {
      const dnm = xaAirVDstName(head(dsts));
      if ((!(al_truthy(xaSbHasP(dnm, m))))) {
        return xaAirVHeapPtrInsts(insts, al_wrap((i + 1n)), n, xaSbPut(dnm, true, m), true);
      } else {
        return xaAirVHeapPtrInsts(insts, al_wrap((i + 1n)), n, m, changed);
      }
    } else {
      return xaAirVHeapPtrInsts(insts, al_wrap((i + 1n)), n, m, changed);
    }
  }
}

/** Propagates heap-pointer taint from CFG edge arguments into successor block parameters. */
function xaAirVHeapPtrEdgeParams(argOps, params, hptrs, changed) {
  if (((argOps === null) || (params === null))) {
    return cons(hptrs, changed);
  } else {
    const aop = head(argOps);
    const pname = xaAirVParamName(head(params));
    if ((al_eq(xaAirVOpTag(aop), sym("var")) &&
      al_truthy(xaSbHasP(xaAirVOpArg1(aop), hptrs)) &&
      (!(al_truthy(xaSbHasP(pname, hptrs)))))) {
      return xaAirVHeapPtrEdgeParams(tail(argOps), tail(params), xaSbPut(pname, true, hptrs), true);
    } else {
      return xaAirVHeapPtrEdgeParams(tail(argOps), tail(params), hptrs, changed);
    }
  }
}

/** Propagates heap-pointer taint along all outgoing CFG edges of a block. */
function xaAirVHeapPtrPropEdges(edges, blocks, hptrs, changed) {
  if ((edges === null)) {
    return cons(hptrs, changed);
  } else {
    const ed = head(edges);
    const tb = head(ed);
    const tparams = xaAirBlkParams(xaAirVBlkAt(blocks, tb));
    const res = xaAirVHeapPtrEdgeParams(nth(1n, ed), tparams, hptrs, changed);
    return xaAirVHeapPtrPropEdges(tail(edges), blocks, head(res), tail(res));
  }
}

/** Iterates heap-pointer taint propagation over all blocks and edges until fixpoint. */
function xaAirVHeapPtrFixpoint(blocks, b, nb, edgesM, hptrs, changed) {
  if ((b >= nb)) {
    if ((changed === null)) {
      return hptrs;
    } else {
      return xaAirVHeapPtrFixpoint(blocks, 0n, nb, edgesM, hptrs, null);
    }
  } else {
    const blk = xaAirVBlkAt(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const r1 = xaAirVHeapPtrInsts(insts, 0n, xaAirVNinsts(insts), hptrs, changed);
    const edges = xaSbGetVal(b, edgesM);
    const r2 = xaAirVHeapPtrPropEdges(edges, blocks, head(r1), tail(r1));
    return xaAirVHeapPtrFixpoint(blocks, al_wrap((b + 1n)), nb, edgesM, head(r2), tail(r2));
  }
}

/** Computes the set of all SSA ptr values that may point into the GC-managed heap. */
function xaAirVComputeHeapPtrs(blocks, edgesM) {
  return xaAirVHeapPtrFixpoint(blocks, 0n, xaAirVNblks(blocks), edgesM, new Map(), null);
}

/** Lists low-level store/atomic opcodes that bypass the GC write barrier and require a young base for val stores. */
function xaAirVWbOpP(opstr) {
  return (
    al_equal(opstr, "l.store") ||
    (
      al_equal(opstr, "l.store.vol") ||
      (
        al_equal(opstr, "l.storex") ||
        (
          al_equal(opstr, "l.store.rel") ||
          (
            al_equal(opstr, "l.store.sc") ||
            (al_equal(opstr, "l.cas") || (al_equal(opstr, "l.xchg") || al_equal(opstr, "v.store")))
          )
        )
      )
    )
  );
}

/** Extracts the stored value operand(s) from a barrier-less store, l.xchg, or l.cas instruction. */
function xaAirVWbValOps(opstr, args) {
  const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
  const rem = (al_truthy(hasTy) ? tail(args) : args);
  if ((al_equal(opstr, "l.store") ||
    al_equal(opstr, "l.store.vol") ||
    al_equal(opstr, "l.store.rel") ||
    al_equal(opstr, "l.store.sc") ||
    al_equal(opstr, "l.xchg"))) {
    if ((pairp(rem) && pairp(tail(tail(rem))))) {
      return [nth(2n, rem)];
    } else {
      return null;
    }
  } else if (al_equal(opstr, "l.cas")) {
    if ((pairp(rem) && pairp(tail(tail(tail(rem)))))) {
      return [nth(2n, rem), nth(3n, rem)];
    } else {
      return null;
    }
  } else if ((al_equal(opstr, "l.storex") || al_equal(opstr, "v.store"))) {
    if (pairp(rem)) {
      return [head(reverse(rem))];
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Tests whether any operand in a list has GC-managed val type. */
function xaAirVAnyOpIsValP(ops, valtbl) {
  if ((ops === null)) {
    return null;
  } else if (al_truthy(xaAirVTypeIsP(xaAirVOpType(head(ops), valtbl), "val"))) {
    return true;
  } else {
    return xaAirVAnyOpIsValP(tail(ops), valtbl);
  }
}

/** Rejects barrier-less val stores into a val or heap-ptr base not provably young (requiring l.store.wb). */
function xaAirVCheckWbInst(inst, valtbl, hptrs, yset, emitP, fnName, blkName, errs) {
  if ((emitP === null)) {
    return errs;
  } else {
    const opstr = al_str(xaAirInstOp(inst));
    if ((xaAirVWbOpP(opstr) === null)) {
      return errs;
    } else {
      const args = xaAirInstArgs(inst);
      const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
      const mty = (al_truthy(hasTy) ? xaAirVOpArg1(head(args)) : null);
      const rem = (al_truthy(hasTy) ? tail(args) : args);
      const baseOp = (pairp(rem) ? head(rem) : null);
      const valOps = xaAirVWbValOps(opstr, args);
      const isValStore = al_or(xaAirVTypeIsP(mty, "val"), () => xaAirVAnyOpIsValP(valOps, valtbl));
      if (((isValStore === null) || (!(al_eq(xaAirVOpTag(baseOp), sym("var")))))) {
        return errs;
      } else {
        const bname = xaAirVOpArg1(baseOp);
        const bty = xaAirVValType(bname, valtbl);
        const needsYoung = al_or(xaAirVTypeIsP(bty, "val"), () => xaSbHasP(bname, hptrs));
        if ((al_truthy(needsYoung) && (!(al_truthy(xaSbHasP(bname, yset)))))) {
          return xaAirVPushErr(
            errs,
            fnName,
            blkName,
            xaAirInstSrc(inst),
            xaCat4("Plain ", opstr, " of val into non-young base ", (al_str(bname) + " (requires l.store.wb)"))
          );
        } else {
          return errs;
        }
      }
    }
  }
}

/** Tests whether an h.refine operand list attempts to assert the young fact. */
function xaAirVArgsHaveYoungFactP(args) {
  if ((args === null)) {
    return null;
  } else {
    const a = head(args);
    if ((al_eq(xaAirVOpTag(a), sym("imm-fact")) && al_equal(al_str(xaAirVOpArg1(a)), "young"))) {
      return true;
    } else {
      return xaAirVArgsHaveYoungFactP(tail(args));
    }
  }
}

/** Rejects destinations carrying a young fact not backed by the verifier's recomputed young set. */
function xaAirVCheckYoungDsts(dsts, opstr, args, valtbl, instFacts, yset, emitP, fnName, blkName, src, errs) {
  if (((emitP === null) || (dsts === null))) {
    return errs;
  } else {
    const dname = xaAirVDstName(head(dsts));
    const vfacts = xaAirVValFacts(dname, valtbl);
    const hasY = al_or(
      xaAirVHasFactP(vfacts, "young"),
      () => al_or(
        xaAirVHasFactP(instFacts, "young"),
        () => (al_equal(opstr, "h.refine") ? xaAirVArgsHaveYoungFactP(args) : null)
      )
    );
    if ((al_truthy(hasY) && (!(al_truthy(xaSbHasP(dname, yset)))))) {
      return xaAirVCheckYoungDsts(tail(dsts), opstr, args, valtbl, instFacts, yset, emitP, fnName, blkName, src, xaAirVPushErr(
        errs,
        fnName,
        blkName,
        src,
        ("Value " + (al_str(dname) + " carries young fact but is not provably young"))
      ));
    } else {
      return xaAirVCheckYoungDsts(tail(dsts), opstr, args, valtbl, instFacts, yset, emitP, fnName, blkName, src, errs);
    }
  }
}

/** Recomputes provably young values through a block, killing at safepoints/arenas and birthing on small l.alloc. */
function xaAirVStepYoungInsts(insts, i, n, yset, valtbl, hptrs, fnMap, privP, emitP, fnName, blkName, errs) {
  if ((i >= n)) {
    return cons(yset, errs);
  } else {
    const inst = xaAirVInstAt(insts, i);
    const op = xaAirInstOp(inst);
    const opstr = al_str(op);
    const args = xaAirInstArgs(inst);
    const dsts = xaAirInstDsts(inst);
    const ifacts = xaAirInstFacts(inst);
    const src = xaAirInstSrc(inst);
    const flags = xaAirVOpFlags(xaAirOpInfo(op));
    const e1 = (
      al_truthy(privP)
        ? errs
        : xaAirVCheckWbInst(inst, valtbl, hptrs, yset, emitP, fnName, blkName, errs)
    );
    const killsY = al_or(
      xaAirVSafepointOpP(inst, opstr, flags, fnMap, privP),
      () => (
        al_bool((!((flags & 96n) === 0n))) ||
        (al_equal(opstr, "h.arena.enter") || al_equal(opstr, "h.arena.exit"))
      )
    );
    const y1 = (al_truthy(killsY) ? new Map() : yset);
    const y2 = ((al_equal(opstr, "l.alloc") || al_equal(opstr, "l.alloc.fill")) ? (
      (pairp(dsts) && pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-i")))
        ? (() => {
          const sz = xaAirVOpArg1(head(args));
          if (((sz > 0n) && (sz <= xaAirYoungMax()) && (al_mod(sz, 8n) === 0n))) {
            return xaSbPut(xaAirVDstName(head(dsts)), true, y1);
          } else {
            return y1;
          }
        })()
        : y1
    ) : (al_equal(opstr, "l.tag") ? (
      (pairp(dsts) &&
        pairp(args) &&
        al_eq(xaAirVOpTag(head(args)), sym("var")) &&
        al_truthy(xaSbHasP(xaAirVOpArg1(head(args)), y1)))
        ? xaSbPut(xaAirVDstName(head(dsts)), true, y1)
        : y1
    ) : xaAirVSetDelDsts(dsts, y1)));
    const e2 = xaAirVCheckYoungDsts(dsts, opstr, args, valtbl, ifacts, y2, emitP, fnName, blkName, src, e1);
    return xaAirVStepYoungInsts(insts, al_wrap((i + 1n)), n, y2, valtbl, hptrs, fnMap, privP, emitP, fnName, blkName, e2);
  }
}

/** Propagates provably young membership from CFG edge arguments to successor block parameters. */
function xaAirVYoungEdgeParams(argOps, params, yout, m) {
  if (((argOps === null) || (params === null))) {
    return m;
  } else {
    const aop = head(argOps);
    const pname = xaAirVParamName(head(params));
    if ((al_eq(xaAirVOpTag(aop), sym("var")) && al_truthy(xaSbHasP(xaAirVOpArg1(aop), yout)))) {
      return xaAirVYoungEdgeParams(tail(argOps), tail(params), yout, xaSbPut(pname, true, m));
    } else {
      return xaAirVYoungEdgeParams(tail(argOps), tail(params), yout, m);
    }
  }
}

/** Computes the must-be-young set at block entry by intersecting incoming edges (emptying on handler edges). */
function xaAirVYoungMeetIn(inEdges, bparams, youtM, orderedVars, acc, hasAny) {
  if ((inEdges === null)) {
    if (al_truthy(hasAny)) {
      return acc;
    } else {
      return new Map();
    }
  } else {
    const ed = head(inEdges);
    const pred = head(ed);
    const argOps = nth(1n, ed);
    const handlerP = nth(2n, ed);
    const ph = xaSbGet(pred, youtM);
    if ((ph === null)) {
      return xaAirVYoungMeetIn(tail(inEdges), bparams, youtM, orderedVars, acc, hasAny);
    } else if (al_truthy(handlerP)) {
      return new Map();
    } else {
      const py = tail(ph);
      const cleanPy = xaAirVSetDelParams(bparams, py);
      const edgeY = xaAirVYoungEdgeParams(argOps, bparams, py, cleanPy);
      if ((hasAny === null)) {
        return xaAirVYoungMeetIn(tail(inEdges), bparams, youtM, orderedVars, edgeY, true);
      } else {
        return xaAirVYoungMeetIn(tail(inEdges), bparams, youtM, orderedVars, xaAirVSetInter(acc, edgeY, orderedVars), true);
      }
    }
  }
}

/** Tests whether a block's instruction sequence contains any non-tail call instruction. */
function xaAirVBlkHasCatchCallP(insts, i, n) {
  if ((i >= n)) {
    return null;
  } else {
    const opstr = al_str(xaAirInstOp(xaAirVInstAt(insts, i)));
    if (al_truthy(xaAirVAnyCallOpP(opstr))) {
      return true;
    } else {
      return xaAirVBlkHasCatchCallP(insts, al_wrap((i + 1n)), n);
    }
  }
}

/** Forward must-analysis worklist computing provably young entry and exit sets across reachable blocks. */
function xaAirVYoungDfLoop(wl, inWl, blocks, succsM, inEdgesM, yinM, youtM, valtbl, hptrs, fnMap, privP, orderedVars) {
  if ((wl === null)) {
    return cons(yinM, youtM);
  } else {
    const b = head(wl);
    const remWl = tail(wl);
    const remIwl = xaAirVSetDel(b, inWl);
    const blk = xaAirVBlkAt(blocks, b);
    const bparams = xaAirBlkParams(blk);
    const newYin = (
      (b === 0n)
        ? new Map()
        : (() => {
          const ies = xaSbGetVal(b, inEdgesM);
          return xaAirVYoungMeetIn(ies, bparams, youtM, orderedVars, null, null);
        })()
    );
    const oldYinH = xaSbGet(b, yinM);
    const oldYoutH = xaSbGet(b, youtM);
    const needRun = (
      al_bool((oldYoutH === null)) ||
      (
        al_bool((oldYinH === null)) ||
        al_bool((!(al_truthy(xaAirVSetEqP(tail(oldYinH), newYin, orderedVars)))))
      )
    );
    if ((needRun === null)) {
      return xaAirVYoungDfLoop(remWl, remIwl, blocks, succsM, inEdgesM, yinM, youtM, valtbl, hptrs, fnMap, privP, orderedVars);
    } else {
      const insts = xaAirBlkInsts(blk);
      const sres = xaAirVStepYoungInsts(insts, 0n, xaAirVNinsts(insts), newYin, valtbl, hptrs, fnMap, privP, null, null, null, null);
      const newYout = head(sres);
      const succs = xaSbGetVal(b, succsM);
      const wp = (
        ((oldYoutH === null) || (!(al_truthy(xaAirVSetEqP(tail(oldYoutH), newYout, orderedVars)))))
          ? xaAirVWlPushList(succs, remWl, remIwl)
          : cons(remWl, remIwl)
      );
      return xaAirVYoungDfLoop(head(wp), tail(wp), blocks, succsM, inEdgesM, xaSbPut(b, newYin, yinM), xaSbPut(b, newYout, youtM), valtbl, hptrs, fnMap, privP, orderedVars);
    }
  }
}

/** Rejects block parameters carrying a young fact that does not hold on all incoming paths. */
function xaAirVCheckYoungBlkParams(params, yin, valtbl, fnName, blkName, errs) {
  if ((params === null)) {
    return errs;
  } else {
    const p = head(params);
    const nm = xaAirVParamName(p);
    const pfacts = xaAirVParamFacts(p);
    const vfacts = xaAirVValFacts(nm, valtbl);
    const hasY = al_or(xaAirVHasFactP(pfacts, "young"), () => xaAirVHasFactP(vfacts, "young"));
    if ((al_truthy(hasY) && (!(al_truthy(xaSbHasP(nm, yin)))))) {
      return xaAirVCheckYoungBlkParams(tail(params), yin, valtbl, fnName, blkName, xaAirVPushErr(
        errs,
        fnName,
        blkName,
        null,
        ("Parameter " + (al_str(nm) + " carries young fact but is not provably young on all paths"))
      ));
    } else {
      return xaAirVCheckYoungBlkParams(tail(params), yin, valtbl, fnName, blkName, errs);
    }
  }
}

/** Emits young-fact and write-barrier violations across all blocks using converged young entry sets. */
function xaAirVYoungEmitBlks(blocks, b, nb, rpoNum, yinM, valtbl, hptrs, fnMap, privP, fnName, errs) {
  if ((b >= nb)) {
    return errs;
  } else {
    const blk = xaAirVBlkAt(blocks, b);
    const bname = xaAirBlkName(blk);
    const yin = (
      (!(al_truthy(xaSbHasP(b, rpoNum))))
        ? new Map()
        : (() => {
          const h = xaSbGet(b, yinM);
          if ((h === null)) {
            return new Map();
          } else {
            return tail(h);
          }
        })()
    );
    const e1 = xaAirVCheckYoungBlkParams(xaAirBlkParams(blk), yin, valtbl, fnName, bname, errs);
    const insts = xaAirBlkInsts(blk);
    const sres = xaAirVStepYoungInsts(insts, 0n, xaAirVNinsts(insts), yin, valtbl, hptrs, fnMap, privP, true, fnName, bname, e1);
    return xaAirVYoungEmitBlks(blocks, al_wrap((b + 1n)), nb, rpoNum, yinM, valtbl, hptrs, fnMap, privP, fnName, tail(sres));
  }
}

/** Runs the young recomputation dataflow pass and checks young facts and write-barrier invariants. */
function xaAirVCheckYoungAndWb(fn, rpo, rpoNum, succsM, inEdgesM, hptrs, fnMap, privP, orderedVars, errs) {
  const blocks = xaAirFnBlocks(fn);
  const nb = xaAirVNblks(blocks);
  const valtbl = xaAirFnValtbl(fn);
  const fnName = xaAirFnName(fn);
  const winit = xaAirVWlInitLoop(rpo, null, new Map());
  const dfres = xaAirVYoungDfLoop(head(winit), tail(winit), blocks, succsM, inEdgesM, new Map(), new Map(), valtbl, hptrs, fnMap, privP, orderedVars);
  return xaAirVYoungEmitBlks(blocks, 0n, nb, rpoNum, head(dfres), valtbl, hptrs, fnMap, privP, fnName, errs);
}

/** Reports Rule P1 violations when an instruction or terminator reads a raw ptr poisoned by a safepoint. */
function xaAirVCheckP1Vars(vars, poisoned, emitP, fnName, blkName, src, errs) {
  if (((emitP === null) || (vars === null))) {
    return errs;
  } else {
    const vn = head(vars);
    if ((!(al_truthy(xaSbHasP(vn, poisoned))))) {
      return xaAirVCheckP1Vars(tail(vars), poisoned, emitP, fnName, blkName, src, errs);
    } else {
      return xaAirVCheckP1Vars(tail(vars), poisoned, emitP, fnName, blkName, src, xaAirVPushErr(
        errs,
        fnName,
        blkName,
        src,
        ("Rule P1 violation: ptr " + (al_str(vn) + " used after a safepoint"))
      ));
    }
  }
}

/** Reports Rule P1 violations when a live heap ptr is passed to a safepointing external or closure call. */
function xaAirVCheckP1CallPtrs(vars, defd, emitP, opstr, fnName, blkName, src, errs) {
  if (((emitP === null) || (vars === null))) {
    return errs;
  } else {
    const vn = head(vars);
    if ((!(al_truthy(xaSbHasP(vn, defd))))) {
      return xaAirVCheckP1CallPtrs(tail(vars), defd, emitP, opstr, fnName, blkName, src, errs);
    } else {
      return xaAirVCheckP1CallPtrs(tail(vars), defd, emitP, opstr, fnName, blkName, src, xaAirVPushErr(
        errs,
        fnName,
        blkName,
        src,
        xaCat4("Rule P1 violation: live heap ptr ", al_str(vn), " passed to safepointing ", opstr)
      ));
    }
  }
}

/** Marks all currently live ptr variables in defd as poisoned upon crossing a GC safepoint. */
function xaAirVPoisonAll(keys, defd, poisoned) {
  if ((keys === null)) {
    return poisoned;
  } else {
    const k = head(keys);
    if ((!(al_truthy(xaSbHasP(k, defd))))) {
      return xaAirVPoisonAll(tail(keys), defd, poisoned);
    } else {
      return xaAirVPoisonAll(tail(keys), defd, xaSbPut(k, true, poisoned));
    }
  }
}

/** Records newly defined ptr-typed instruction destinations into the live defd set. */
function xaAirVAddPtrDsts(dsts, defd) {
  if ((dsts === null)) {
    return defd;
  } else {
    const d = head(dsts);
    const nd = (
      al_truthy(xaAirVTypeIsP(xaAirVDstType(d), "ptr"))
        ? xaSbPut(xaAirVDstName(d), true, defd)
        : defd
    );
    return xaAirVAddPtrDsts(tail(dsts), nd);
  }
}

/** Propagates safepoint poisoning to ptr destinations derived from already-poisoned operands. */
function xaAirVPoisonPtrDsts(dsts, poisoned) {
  if ((dsts === null)) {
    return poisoned;
  } else {
    const d = head(dsts);
    const np = (
      al_truthy(xaAirVTypeIsP(xaAirVDstType(d), "ptr"))
        ? xaSbPut(xaAirVDstName(d), true, poisoned)
        : poisoned
    );
    return xaAirVPoisonPtrDsts(tail(dsts), np);
  }
}

/**
 * Rule P1 pseudo-root standing for every memory word that may hold a stored raw ptr: a safepoint poisons it like a
 * live SSA ptr, and a ptr reloaded from memory afterwards inherits that poison ("(mem)" is never an AIR SSA name).
 */
function xaAirVP1MemKey() {
  return "(mem)";
}

/** True when a store or atomic writes a live SSA ptr (a member of `defd`) into memory. */
function xaAirVP1StoresPtrP(opstr, args, defd) {
  return (
    al_truthy(xaAirVPtrMemStoreOpP(opstr))
      ? (() => {
        const v = xaAirVLastArg(args);
        return (al_eq(xaAirVOpTag(v), sym("var")) ? xaSbHasP(xaAirVOpArg1(v), defd) : null);
      })()
      : null
  );
}

/** True iff every block in vector `blks[i..n)` already holds vector-form instructions. */
// local
/** @param {bigint} i @param {bigint} n @returns {boolean} */
function xaAirVP1BlksVecP(blks, i, n) {
  if ((i >= n)) {
    return true;
  } else if ((!(vecp(xaAirBlkInsts(al_vec_ref(blks, i)))))) {
    return null;
  } else {
    return xaAirVP1BlksVecP(blks, al_wrap((i + 1n)), n);
  }
}

/** Normalizes list-form blocks and per-block instruction lists into flat vectors for dense P1 checking. */
// local
/** @param {bigint} i @param {bigint} n @returns {readonly unknown[]} */
function xaAirVP1Norm(src, i, n, acc) {
  if (al_truthy((vecp(src) ? al_bool((i >= n)) : al_bool((src === null))))) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = (vecp(src) ? al_vec_ref(src, i) : head(src));
    const is = xaAirBlkInsts(blk);
    const nb = (
      vecp(is)
        ? blk
        : xaAirMkBlk(
          xaAirBlkId(blk),
          xaAirBlkName(blk),
          xaAirBlkParams(blk),
          xaAirListToVec(is),
          xaAirBlkTerm(blk),
          xaAirBlkAttrs(blk)
        )
    );
    return xaAirVP1Norm((vecp(src) ? src : tail(src)), al_wrap((i + 1n)), n, cons(nb, acc));
  }
}

/** Runs Rule P1 verification on `fn` using dense bitsets (normalizing list-form AIR fixtures once if needed). */
function xaAirVP1Run(fn, rpoNum, rstackM, fnMap, privP, errs) {
  const raw = xaAirFnBlocks(fn);
  const blocks = (vecp(raw) ? (
    al_truthy(xaAirVP1BlksVecP(raw, 0n, al_len(raw)))
      ? raw
      : xaAirVP1Norm(raw, 0n, al_len(raw), null)
  ) : ((raw === null) ? [] : xaAirVP1Norm(raw, 0n, 0n, null)));
  const nb = al_len(blocks);
  const valtbl = xaAirFnValtbl(fn);
  if ((nb <= 0n)) {
    return errs;
  } else {
    const c1 = xaAirVP1ColAll(
      xaAirFnParams(fn),
      blocks,
      0n,
      nb,
      null,
      null,
      0n,
      null,
      0n,
      null,
      valtbl,
      new Map(),
      1n,
      null
    );
    if ((!(al_truthy(nth(2n, c1))))) {
      return errs;
    } else {
      const pmap = nth(0n, c1);
      const nbits = nth(1n, c1);
      const nw = al_wrap((al_wrap(al_div(al_wrap((nbits - 1n)), 58n)) + 1n));
      const zbs = ((nw === 1n) ? 0n : new Array(al_idx(nw)).fill(0n));
      const b0d0 = xaAirVP1BsSeed(xaAirFnParams(fn), valtbl, pmap, zbs, nw);
      const b0d = xaAirVP1BsSeed(xaAirBlkParams(al_vec_ref(blocks, 0n)), valtbl, pmap, b0d0, nw);
      const ctx = [pmap, nw, zbs, blocks, xaAirFnBlkidx(fn), fnMap, privP, rstackM, xaAirFnName(fn)];
      const df = xaAirVP1BsDf(
        [0n],
        ctx,
        vecSet(xaAirMkVecFill(nb, zbs), 0n, b0d),
        xaAirMkVecFill(nb, zbs),
        i64VecSet(new Array(al_idx(nb)).fill(0n), 0n, 1n),
        i64VecSet(new Array(al_idx(nb)).fill(0n), 0n, 1n)
      );
      return xaAirVP1BsEmit(blocks, 0n, nb, rpoNum, nth(0n, df), nth(1n, df), nth(2n, df), ctx, errs);
    }
  }
}

/** Transfers live and poisoned ptr status from CFG edge arguments to successor block parameters. */
function xaAirVP1EdgeParams(argOps, params, dout, pout, dacc, pacc) {
  if (((argOps === null) || (params === null))) {
    return cons(dacc, pacc);
  } else {
    const aop = head(argOps);
    const pname = xaAirVParamName(head(params));
    if (al_eq(xaAirVOpTag(aop), sym("var"))) {
      const anm = xaAirVOpArg1(aop);
      const d2 = ((!(al_truthy(xaSbHasP(anm, dout)))) ? dacc : xaSbPut(pname, true, dacc));
      const p2 = ((!(al_truthy(xaSbHasP(anm, pout)))) ? pacc : xaSbPut(pname, true, pacc));
      return xaAirVP1EdgeParams(tail(argOps), tail(params), dout, pout, d2, p2);
    } else {
      return xaAirVP1EdgeParams(tail(argOps), tail(params), dout, pout, dacc, pacc);
    }
  }
}

/** Propagates Rule P1 defd and poisoned sets along outgoing CFG edges, enqueuing successors on growth. */
function xaAirVP1PropEdges(edges, dout, pout, blocks, dinM, pinM, wl, inWl, orderedVars) {
  if ((edges === null)) {
    return [dinM, pinM, wl, inWl];
  } else {
    const ed = head(edges);
    const tb = head(ed);
    const argOps = nth(1n, ed);
    const tblk = xaAirVBlkAt(blocks, tb);
    const tparams = xaAirBlkParams(tblk);
    const dclean = xaAirVSetDelParams(tparams, dout);
    const pclean = xaAirVSetDelParams(tparams, pout);
    const ep = xaAirVP1EdgeParams(argOps, tparams, dout, pout, dclean, pclean);
    const edgeD = head(ep);
    const edgeP = tail(ep);
    const oldDh = xaSbGet(tb, dinM);
    const oldPh = xaSbGet(tb, pinM);
    const seenP = al_bool((!(oldDh === null)));
    const newD = ((seenP === null) ? edgeD : xaAirVSetUnion(tail(oldDh), edgeD, orderedVars));
    const newP = ((seenP === null) ? edgeP : xaAirVSetUnion(tail(oldPh), edgeP, orderedVars));
    const changed = (
      (seenP === null)
        ? true
        : al_or(xaAirVSetGrewP(tail(oldDh), newD), () => xaAirVSetGrewP(tail(oldPh), newP))
    );
    const wp = (al_truthy(changed) ? xaAirVWlPush(tb, wl, inWl) : cons(wl, inWl));
    return xaAirVP1PropEdges(tail(edges), dout, pout, blocks, xaSbPut(tb, newD, dinM), xaSbPut(tb, newP, pinM), head(wp), tail(wp), orderedVars);
  }
}

/** Propagates mid-block catch/call Rule P1 states (with live ptrs poisoned) to handler targets. */
function xaAirVP1PropHandlers(hstates, blkidx, blocks, dinM, pinM, wl, inWl, orderedVars) {
  if ((hstates === null)) {
    return [dinM, pinM, wl, inWl];
  } else {
    const hs = head(hstates);
    const raw = head(hs);
    const hedges = (
      (pairp(raw) && pairp(head(raw)) && numberp(head(head(raw))))
        ? raw
        : xaAirVInstHandlerEdgesArgs(raw, blkidx, null)
    );
    const res = xaAirVP1PropEdges(hedges, nth(1n, hs), nth(2n, hs), blocks, dinM, pinM, wl, inWl, orderedVars);
    return xaAirVP1PropHandlers(tail(hstates), blkidx, blocks, head(res), nth(1n, res), nth(2n, res), nth(3n, res), orderedVars);
  }
}

/** Determines whether a tailcall terminator may trigger GC, honoring callee effects and privileged nogc. */
function xaAirVTailcallSafepointP(term, fnMap, privP) {
  const opstr = al_str(xaAirTermOp(term));
  const args = xaAirTermArgs(term);
  const attrs = xaAirTermAttrs(term);
  if ((al_equal(opstr, "tailcall") || al_equal(opstr, "tailcall.u"))) {
    const cname = xaAirVCalleeName(args);
    if ((cname === null)) {
      return true;
    } else {
      const callee = xaSbGetVal(cname, fnMap);
      if ((callee === null)) {
        return true;
      } else {
        const ceff = xaAirFnEffects(callee);
        if ((ceff === null)) {
          return null;
        } else {
          return al_bool((!((ceff & 28n) === 0n)));
        }
      }
    }
  } else if (al_equal(opstr, "tailcall.clo")) {
    return true;
  } else if (al_equal(opstr, "tailcall.rt")) {
    const ng = xaAirVGetAttr(attrs, "nogc");
    const aeres = xaAirVAttrEffMask(attrs, 0n, null);
    if ((al_truthy(privP) && (!(ng === null)) && (!(tail(ng) === null)) && ((tail(aeres) & 28n) === 0n))) {
      return null;
    } else {
      return true;
    }
  } else {
    return null;
  }
}

/** Maps a numeric heap header kind byte (8, 16, 24, 32, 48, or default) to its 3-bit runtime pointer tag. */
function xaAirVHdrKindTag(kind) {
  if ((kind === 8n)) {
    return 1n;
  } else if ((kind === 16n)) {
    return 2n;
  } else if ((kind === 24n)) {
    return 3n;
  } else if ((kind === 32n)) {
    return 4n;
  } else if ((kind === 48n)) {
    return 6n;
  } else {
    return 5n;
  }
}

/** Validates that an allocation header's low kind byte matches a defined heap object kind. */
function xaAirVHdrKindValidP(kind) {
  return (
    al_bool((kind === 8n)) ||
    (
      al_bool((kind === 16n)) ||
      (
        al_bool((kind === 24n)) ||
        (
          al_bool((kind === 32n)) ||
          (
            al_bool((kind === 40n)) ||
            (
              al_bool((kind === 48n)) ||
              (
                al_bool((kind === 56n)) ||
                (
                  al_bool((kind === 72n)) ||
                  (
                    al_bool((kind === 88n)) ||
                    (
                      al_bool((kind === 104n)) ||
                      (
                        al_bool((kind === 120n)) ||
                        (
                          al_bool((kind === 136n)) ||
                          (
                            al_bool((kind === 152n)) ||
                            (
                              al_bool((kind === 168n)) ||
                              (
                                al_bool((kind === 176n)) ||
                                (
                                  al_bool((kind === 184n)) ||
                                  (
                                    al_bool((kind === 200n)) ||
                                    (
                                      al_bool((kind === 216n)) ||
                                      (al_bool((kind === 208n)) || (al_bool((kind === 232n)) || al_bool((kind === 248n))))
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

/** Identifies heap object header kinds that contain at least one GC-traced `val` field. */
function xaAirVHdrKindHasValP(kind) {
  return (
    al_bool((kind === 8n)) ||
    (
      al_bool((kind === 24n)) ||
      (
        al_bool((kind === 32n)) ||
        (
          al_bool((kind === 40n)) ||
          (
            al_bool((kind === 104n)) ||
            (
              al_bool((kind === 120n)) ||
              (
                al_bool((kind === 152n)) ||
                (
                  al_bool((kind === 168n)) ||
                  (al_bool((kind === 176n)) || (al_bool((kind === 200n)) || al_bool((kind === 232n))))
                )
              )
            )
          )
        )
      )
    )
  );
}

/** Validates that an allocation byte size satisfies the exact or minimum size rule for a heap header kind. */
function xaAirVHdrKindSizeOkP(kind, sz) {
  if ((kind === 8n)) {
    return al_bool((sz === 24n));
  } else if (((kind === 40n) || (kind === 72n) || (kind === 216n))) {
    return al_bool((sz === 16n));
  } else if (((kind === 168n) || (kind === 176n))) {
    return al_bool((sz === 24n));
  } else if (((kind === 24n) || (kind === 200n))) {
    return al_bool((sz === 32n));
  } else if ((kind === 48n)) {
    return al_bool((sz >= 24n));
  } else if ((kind === 32n)) {
    return al_bool((sz >= 40n));
  } else if ((kind === 208n)) {
    return al_bool((sz >= 56n));
  } else if (((kind === 16n) ||
    (kind === 56n) ||
    (kind === 88n) ||
    (kind === 104n) ||
    (kind === 120n) ||
    (kind === 136n) ||
    (kind === 152n) ||
    (kind === 184n) ||
    (kind === 232n) ||
    (kind === 248n))) {
    return al_bool((sz >= 16n));
  } else {
    return null;
  }
}

/** Identifies internal runtime header kinds whose allocation is restricted to privileged modules. */
function xaAirVHdrKindPrivAllocP(kind) {
  return (
    al_bool((kind === 24n)) ||
    (
      al_bool((kind === 32n)) ||
      (
        al_bool((kind === 168n)) ||
        (
          al_bool((kind === 176n)) ||
          (al_bool((kind === 200n)) || (al_bool((kind === 208n)) || al_bool((kind === 232n))))
        )
      )
    )
  );
}

/** Identifies header kinds with non-`val` payload fields that cannot be initialized solely via `l.alloc.fill`. */
function xaAirVHdrKindNoFillP(kind) {
  return al_or(
    xaAirVHdrKindPrivAllocP(kind),
    () => (al_bool((kind === 120n)) || al_bool((kind === 152n)))
  );
}

/** Checks whether a byte range `[off, off + width)` overlaps any GC-traced `val` field for a header kind and size. */
function xaAirVHdrRangeHitsValP(kind, hsz, off, width) {
  const end = (off + width);
  if ((kind === 8n)) {
    return (al_bool((off < 24n)) && al_bool((end > 8n)));
  } else if (((kind === 24n) ||
    (kind === 40n) ||
    (kind === 120n) ||
    (kind === 152n) ||
    (kind === 176n) ||
    (kind === 200n))) {
    return (al_bool((off < 16n)) && al_bool((end > 8n)));
  } else if ((kind === 168n)) {
    return (al_bool((off < 24n)) && al_bool((end > 16n)));
  } else if ((kind === 32n)) {
    return (al_bool((off < hsz)) && al_bool((end > 32n)));
  } else if (((kind === 104n) || (kind === 232n))) {
    return (al_bool((off < hsz)) && al_bool((end > 16n)));
  } else {
    return null;
  }
}

/** Extracts the destination base-pointer operand from bulk, indexed, vector, or atomic write ops, or nil. */
function xaAirVWriteBaseOp(opstr, args) {
  if ((al_equal(opstr, "l.memset") || al_equal(opstr, "l.memcpy"))) {
    if (pairp(args)) {
      return head(args);
    } else {
      return null;
    }
  } else if ((al_equal(opstr, "l.storex") ||
    al_equal(opstr, "v.store") ||
    al_equal(opstr, "l.cas") ||
    al_equal(opstr, "l.xadd") ||
    al_equal(opstr, "l.xchg"))) {
    const rem = ((pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type"))) ? tail(args) : args);
    if (pairp(rem)) {
      return head(rem);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Generates an 8-byte-stepped list of field byte offsets up to a size limit for init checking. */
function xaAirVSeqOffs(off, lim, acc) {
  if ((off >= lim)) {
    return reverse(acc);
  } else {
    return xaAirVSeqOffs(al_wrap((off + 8n)), lim, cons(off, acc));
  }
}

/** Computes required val field offsets to initialize before l.tag (or fill-only for large variable objects). */
function xaAirVReqInitOffsets(hdr) {
  if (((hdr === null) || (!numberp(hdr)) || (hdr < 0n) || (!(al_mod(hdr, 8n) === 0n)))) {
    return null;
  } else {
    const kind = al_mod(hdr, 256n);
    const sz = al_div((hdr - al_mod(hdr, 256n)), 256n);
    if ((kind === 8n)) {
      return [8n, 16n];
    } else if ((kind === 24n)) {
      return [8n];
    } else if ((kind === 40n)) {
      return [8n];
    } else if ((kind === 120n)) {
      return [8n];
    } else if ((kind === 152n)) {
      return [8n];
    } else if ((kind === 168n)) {
      return [16n];
    } else if ((kind === 176n)) {
      return [8n];
    } else if ((kind === 200n)) {
      return [8n];
    } else if ((kind === 32n)) {
      if ((sz > 4096n)) {
        return [sym("fill-only")];
      } else if ((sz >= 40n)) {
        return xaAirVSeqOffs(32n, sz, null);
      } else {
        return null;
      }
    } else if (((kind === 104n) || (kind === 232n))) {
      if ((sz > 4096n)) {
        return [sym("fill-only")];
      } else if ((sz >= 24n)) {
        return xaAirVSeqOffs(16n, sz, null);
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Verifies that every required val field offset of an l.alloc pointer was initialized before l.tag. */
function xaAirVCheckReqOffs(req, wmap, anyP, pname, fnName, blkName, src, errs) {
  if ((al_truthy(anyP) || (req === null))) {
    return errs;
  } else if (al_eq(head(req), sym("fill-only"))) {
    return xaAirVPushErr(
      errs,
      fnName,
      blkName,
      src,
      ("Large variable-size val allocation " + (al_str(pname) + " requires l.alloc.fill before l.tag"))
    );
  } else {
    const off = head(req);
    if ((!(al_truthy(xaSbHasP(off, wmap))))) {
      return xaAirVCheckReqOffs(tail(req), wmap, anyP, pname, fnName, blkName, src, xaAirVPushErr(
        errs,
        fnName,
        blkName,
        src,
        xaCat4(
          "l.alloc ptr ",
          al_str(pname),
          " missing val l.store init at offset ",
          xaCat3(al_str(off), " before l.tag", "")
        )
      ));
    } else {
      return xaAirVCheckReqOffs(tail(req), wmap, anyP, pname, fnName, blkName, src, errs);
    }
  }
}

/** Emits diagnostics for any l.alloc pointers left untagged at a safepoint, catch edge, or exit. */
function xaAirVEmitUntaggedErrs(keys, untagged, msgSfx, fnName, blkName, src, errs) {
  if ((keys === null)) {
    return errs;
  } else {
    const k = head(keys);
    if ((!(al_truthy(xaSbHasP(k, untagged))))) {
      return xaAirVEmitUntaggedErrs(tail(keys), untagged, msgSfx, fnName, blkName, src, errs);
    } else {
      return xaAirVEmitUntaggedErrs(tail(keys), untagged, msgSfx, fnName, blkName, src, xaAirVPushErr(errs, fnName, blkName, src, xaCat3("l.alloc result ", al_str(k), msgSfx)));
    }
  }
}

/** Validates constant l.alloc/l.alloc.fill size alignment, header kind validity, and header/size agreement. */
function xaAirVCheckAllocImmArgs(opstr, args, valtbl, dataMap, privP, fnName, blkName, src, errs) {
  const a0 = (pairp(args) ? nth(0n, args) : null);
  const a1 = ((pairp(args) && pairp(tail(args))) ? nth(1n, args) : null);
  const a2 = ((pairp(args) && pairp(tail(args)) && pairp(tail(tail(args)))) ? nth(2n, args) : null);
  const isFill = al_equal(opstr, "l.alloc.fill");
  const fillValP = (al_truthy(isFill) ? xaAirVOpIsValP(a2, valtbl, dataMap) : null);
  const hasSz = al_eq(xaAirVOpTag(a0), sym("imm-i"));
  const sz = (al_truthy(hasSz) ? xaAirVOpArg1(a0) : null);
  const e1 = (
    (al_truthy(hasSz) && ((sz < 8n) || (!(al_mod(sz, 8n) === 0n))))
      ? xaAirVPushErr(
        errs,
        fnName,
        blkName,
        src,
        (opstr + " constant size must be >= 8 and 8-byte aligned")
      )
      : errs
  );
  const hasHdr = al_eq(xaAirVOpTag(a1), sym("imm-i"));
  const hdr = (al_truthy(hasHdr) ? xaAirVOpArg1(a1) : null);
  if ((hasHdr === null)) {
    if ((privP === null)) {
      return xaAirVPushErr(e1, fnName, blkName, src, (opstr + " requires constant header in unprivileged mode"));
    } else {
      return e1;
    }
  } else if (((hdr < 0n) || (!(al_mod(hdr, 8n) === 0n)))) {
    return xaAirVPushErr(e1, fnName, blkName, src, (opstr + " constant header must be >= 0 and multiple of 8"));
  } else {
    const kind = al_mod(hdr, 256n);
    const hsz = al_div((hdr - kind), 256n);
    const ea = (
      al_truthy(xaAirVHdrKindValidP(kind))
        ? e1
        : xaAirVPushErr(e1, fnName, blkName, src, (opstr + (" unknown header kind " + al_str(kind))))
    );
    const ea2 = (
      (al_truthy(xaAirVHdrKindValidP(kind)) && (!(al_truthy(xaAirVHdrKindSizeOkP(kind, hsz)))))
        ? xaAirVPushErr(
          ea,
          fnName,
          blkName,
          src,
          xaCat4(opstr, " header kind ", al_str(kind), (" invalid size " + al_str(hsz)))
        )
        : ea
    );
    const eb = ((al_truthy(hasSz) && (!(hsz === sz))) ? xaAirVPushErr(
      ea2,
      fnName,
      blkName,
      src,
      xaCat4(opstr, " header size ", al_str(hsz), (" does not match alloc size " + al_str(sz)))
    ) : (((hasSz === null) && (privP === null)) ? xaAirVPushErr(
      ea2,
      fnName,
      blkName,
      src,
      (opstr + " with constant header requires matching constant size")
    ) : ea2));
    const ec = (((privP === null) && al_truthy(xaAirVHdrKindPrivAllocP(kind))) ? xaAirVPushErr(
      eb,
      fnName,
      blkName,
      src,
      xaCat4(opstr, " on header kind ", al_str(kind), " requires privileged module")
    ) : (((privP === null) && al_truthy(isFill) && al_truthy(xaAirVHdrKindNoFillP(kind))) ? xaAirVPushErr(
      eb,
      fnName,
      blkName,
      src,
      ("l.alloc.fill not allowed on mixed-layout header kind " + al_str(kind))
    ) : eb));
    if ((al_truthy(isFill) &&
      (!al_truthy(fillValP)) &&
      (al_truthy(xaAirVHdrKindHasValP(kind)) || (!(xaAirVReqInitOffsets(hdr) === null))))) {
      return xaAirVPushErr(
        ec,
        fnName,
        blkName,
        src,
        ("l.alloc.fill on GC-scanned header kind " + (al_str(kind) + " requires tagged val fill operand"))
      );
    } else if (((privP === null) &&
      al_truthy(isFill) &&
      al_truthy(fillValP) &&
      (!al_truthy(xaAirVHdrKindHasValP(kind))))) {
      return xaAirVPushErr(
        ec,
        fnName,
        blkName,
        src,
        ("l.alloc.fill with tagged val fill not allowed on raw header kind " + al_str(kind))
      );
    } else {
      return ec;
    }
  }
}

/** Validates writes to an untagged unprivileged allocation before `l.tag`, blocking header/OOB/raw-into-val stores. */
function xaAirVCheckUntaggedStore(opstr, args, st, valtbl, dataMap, privP, fnName, blkName, src, emitP, errs) {
  const mops = xaAirVMemOperands(args);
  const mty = nth(0n, mops);
  const offOp = nth(2n, mops);
  const valOp = nth(3n, mops);
  const vty = xaAirVOpType(valOp, valtbl);
  const valStoreOk = (
    al_truthy((al_equal(opstr, "l.store.wb") ? true : ((mty === null) ? true : xaAirVTypeIsP(mty, "val"))))
      ? xaAirVOpIsValP(valOp, valtbl, dataMap)
      : null
  );
  const hdr = head(st);
  const wmap = nth(1n, st);
  const pref = nth(2n, st);
  const hasHdr = (numberp(hdr) && (al_bool((hdr >= 0n)) && al_bool((al_mod(hdr, 8n) === 0n))));
  const kind = (al_truthy(hasHdr) ? al_mod(hdr, 256n) : -1n);
  const hsz = (al_truthy(hasHdr) ? al_div((hdr - kind), 256n) : 0n);
  const tb = ((!(mty === null)) ? xaAirTypeBytes(mty) : ((!(vty === null)) ? xaAirTypeBytes(vty) : 8n));
  const sw = ((tb > 0n) ? tb : 8n);
  if ((!(al_eq(xaAirVOpTag(offOp), sym("imm-i"))))) {
    const e1 = (
      (al_truthy(emitP) && (privP === null))
        ? xaAirVPushErr(
          errs,
          fnName,
          blkName,
          src,
          (opstr + " to untagged l.alloc ptr requires constant offset")
        )
        : errs
    );
    return cons(st, e1);
  } else {
    const off = xaAirVOpArg1(offOp);
    if (((privP === null) && al_truthy(hasHdr) && ((off < 8n) || ((off + sw) > hsz)))) {
      const e1 = (
        al_truthy(emitP)
          ? xaAirVPushErr(
            errs,
            fnName,
            blkName,
            src,
            xaCat4(opstr, " to untagged l.alloc ptr offset ", al_str(off), " out of payload bounds")
          )
          : errs
      );
      return cons(st, e1);
    } else if ((al_truthy(hasHdr) && al_truthy(xaAirVHdrRangeHitsValP(kind, hsz, off, sw)))) {
      if ((al_truthy(valStoreOk) && (sw === 8n) && (al_mod(off, 8n) === 0n))) {
        return cons([hdr, xaSbPut(off, true, wmap), pref], errs);
      } else {
        const e1 = (
          (al_truthy(emitP) && (privP === null))
            ? xaAirVPushErr(
              errs,
              fnName,
              blkName,
              src,
              xaCat4(
                opstr,
                " non-val or unaligned write to GC-scanned offset ",
                al_str(off),
                " of untagged l.alloc ptr"
              )
            )
            : errs
        );
        return cons([hdr, xaAirVSetDel(off, wmap), pref], e1);
      }
    } else if (((privP === null) && al_truthy(hasHdr) && (kind === 104n) && (off < 16n))) {
      if (((off === 8n) &&
        (sw === 8n) &&
        al_truthy(xaAirVTypeIsP(vty, "i64")) &&
        al_eq(xaAirVOpTag(valOp), sym("imm-i")) &&
        (xaAirVOpArg1(valOp) >= 0n) &&
        (xaAirVOpArg1(valOp) <= al_div((hsz - 16n), 8n)))) {
        return cons([hdr, xaSbPut(sym("vec-len-ok"), true, wmap), pref], errs);
      } else {
        const e1 = (
          al_truthy(emitP)
            ? xaAirVPushErr(
              errs,
              fnName,
              blkName,
              src,
              (opstr + " to untagged vec length at offset 8 must be constant i64 in 0..(sz-16)/8")
            )
            : errs
        );
        return cons([hdr, xaAirVSetDel(sym("vec-len-ok"), wmap), pref], e1);
      }
    } else if (al_truthy(valStoreOk)) {
      return cons([hdr, xaSbPut(off, true, wmap), pref], errs);
    } else {
      return cons(st, errs);
    }
  }
}

/** Steps through one block tracking untagged `l.alloc` pointers and checking pre-`l.tag` init and safepoint safety. */
function xaAirVStepAllocInsts(insts, i, n, rstk, untagged, valtbl, dataMap, fnMap, privP, orderedVars, emitP, fnName, blkName, errs) {
  if ((i >= n)) {
    return [rstk, untagged, errs];
  } else {
    const inst = xaAirVInstAt(insts, i);
    const op = xaAirInstOp(inst);
    const opstr = al_str(op);
    const args = xaAirInstArgs(inst);
    const dsts = xaAirInstDsts(inst);
    const src = xaAirInstSrc(inst);
    const flags = xaAirVOpFlags(xaAirOpInfo(op));
    const spP = xaAirVIsSafepointP(inst, fnMap, privP);
    if ((al_equal(opstr, "l.alloc") || al_equal(opstr, "l.alloc.fill"))) {
      const e0 = (
        al_truthy(emitP)
          ? xaAirVCheckAllocImmArgs(opstr, args, valtbl, dataMap, privP, fnName, blkName, src, errs)
          : errs
      );
      const e1 = (
        (al_truthy(emitP) && (al_len(untagged) > 0n))
          ? xaAirVEmitUntaggedErrs(orderedVars, untagged, " not tagged with l.tag before safepoint", fnName, blkName, src, e0)
          : e0
      );
      const u1 = (al_truthy(spP) ? new Map() : untagged);
      const hdr = (
        (pairp(args) && pairp(tail(args)) && al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i")))
          ? xaAirVOpArg1(nth(1n, args))
          : null
      );
      const prefilled = (
        al_equal(opstr, "l.alloc.fill")
          ? (
            pairp(args)
              ? (
                pairp(tail(args))
                  ? (pairp(tail(tail(args))) ? xaAirVOpIsValP(nth(2n, args), valtbl, dataMap) : null)
                  : null
              )
              : null
          )
          : null
      );
      const u2 = (pairp(dsts) ? xaSbPut(xaAirVDstName(head(dsts)), [hdr, new Map(), prefilled], u1) : u1);
      return xaAirVStepAllocInsts(insts, al_wrap((i + 1n)), n, rstk, u2, valtbl, dataMap, fnMap, privP, orderedVars, emitP, fnName, blkName, e1);
    } else if ((al_equal(opstr, "l.store") ||
      al_equal(opstr, "l.store.vol") ||
      al_equal(opstr, "l.store.rel") ||
      al_equal(opstr, "l.store.sc") ||
      al_equal(opstr, "l.store.wb"))) {
      const mops = xaAirVMemOperands(args);
      const baseOp = nth(1n, mops);
      const bnm = (al_eq(xaAirVOpTag(baseOp), sym("var")) ? xaAirVOpArg1(baseOp) : null);
      const st = ((bnm === null) ? null : xaSbGetVal(bnm, untagged));
      if ((st === null)) {
        return xaAirVStepAllocInsts(insts, al_wrap((i + 1n)), n, rstk, untagged, valtbl, dataMap, fnMap, privP, orderedVars, emitP, fnName, blkName, errs);
      } else {
        const sr = xaAirVCheckUntaggedStore(opstr, args, st, valtbl, dataMap, privP, fnName, blkName, src, emitP, errs);
        const u1 = xaSbPut(bnm, head(sr), untagged);
        return xaAirVStepAllocInsts(insts, al_wrap((i + 1n)), n, rstk, u1, valtbl, dataMap, fnMap, privP, orderedVars, emitP, fnName, blkName, tail(sr));
      }
    } else if (al_equal(opstr, "l.tag")) {
      const pOp = (pairp(args) ? head(args) : null);
      const tOp = ((pairp(args) && pairp(tail(args))) ? nth(1n, args) : null);
      const pname = (al_eq(xaAirVOpTag(pOp), sym("var")) ? xaAirVOpArg1(pOp) : null);
      const st = ((pname === null) ? null : xaSbGetVal(pname, untagged));
      const e1 = (
        ((emitP === null) || (st === null))
          ? errs
          : (() => {
            const hdr = head(st);
            const eTag = (
              (numberp(hdr) &&
                (hdr >= 0n) &&
                (al_mod(hdr, 8n) === 0n) &&
                al_eq(xaAirVOpTag(tOp), sym("imm-i")))
                ? (() => {
                  const kind = al_mod(hdr, 256n);
                  const expTg = xaAirVHdrKindTag(kind);
                  const gotTg = xaAirVOpArg1(tOp);
                  if ((gotTg === expTg)) {
                    return errs;
                  } else {
                    return xaAirVPushErr(
                      errs,
                      fnName,
                      blkName,
                      src,
                      xaCat5(
                        "l.tag tag ",
                        al_str(gotTg),
                        " does not match header kind ",
                        al_str(kind),
                        (" (expected " + (al_str(expTg) + ")"))
                      )
                    );
                  }
                })()
                : errs
            );
            const eVlen = (
              ((privP === null) &&
                numberp(hdr) &&
                (hdr >= 0n) &&
                (al_mod(hdr, 8n) === 0n) &&
                (al_mod(hdr, 256n) === 104n) &&
                (!(al_truthy(xaSbHasP(sym("vec-len-ok"), nth(1n, st))))))
                ? xaAirVPushErr(
                  eTag,
                  fnName,
                  blkName,
                  src,
                  ("vec allocation " + (al_str(pname) + " missing valid i64 length store at offset 8 before l.tag"))
                )
                : eTag
            );
            const req = (al_truthy(nth(2n, st)) ? null : xaAirVReqInitOffsets(hdr));
            return xaAirVCheckReqOffs(req, nth(1n, st), nth(2n, st), pname, fnName, blkName, src, eVlen);
          })()
      );
      const u1 = ((pname === null) ? untagged : xaAirVSetDel(pname, untagged));
      return xaAirVStepAllocInsts(insts, al_wrap((i + 1n)), n, rstk, u1, valtbl, dataMap, fnMap, privP, orderedVars, emitP, fnName, blkName, e1);
    } else {
      const wbase = ((al_truthy(emitP) && (privP === null)) ? xaAirVWriteBaseOp(opstr, args) : null);
      const e0 = (
        ((!(wbase === null)) &&
          al_eq(xaAirVOpTag(wbase), sym("var")) &&
          al_truthy(xaSbHasP(xaAirVOpArg1(wbase), untagged)))
          ? xaAirVPushErr(
            errs,
            fnName,
            blkName,
            src,
            xaCat3("Illegal ", opstr, " on untagged l.alloc ptr before l.tag")
          )
          : errs
      );
      const isCe = (al_bool((!((flags & 128n) === 0n))) || al_equal(opstr, "h.catch.enter"));
      const inCatch = al_bool((!(xaAirVStackCatchFrame(rstk) === null)));
      const isCatchCall = (al_truthy(inCatch) ? xaAirVAnyCallOpP(opstr) : null);
      const e1 = (
        (al_truthy(emitP) &&
          (al_truthy(spP) || al_truthy(isCe) || al_truthy(isCatchCall)) &&
          (al_len(untagged) > 0n))
          ? xaAirVEmitUntaggedErrs(orderedVars, untagged, (
            (al_truthy(isCe) || al_truthy(isCatchCall))
              ? " not tagged with l.tag before catch handler edge"
              : " not tagged with l.tag before safepoint"
          ), fnName, blkName, src, e0)
          : e0
      );
      const nr = (al_truthy(isCe) ? cons([sym("catch"), null, 0n, 0n], rstk) : (((!((flags & 256n) === 0n)) || al_equal(opstr, "h.catch.exit")) ? (
        (pairp(rstk) && pairp(head(rstk)) && al_eq(head(head(rstk)), sym("catch")))
          ? tail(rstk)
          : rstk
      ) : (((!((flags & 32n) === 0n)) || al_equal(opstr, "h.arena.enter")) ? cons(sym("arena"), rstk) : (((!((flags & 64n) === 0n)) || al_equal(opstr, "h.arena.exit")) ? ((pairp(rstk) && al_eq(head(rstk), sym("arena"))) ? tail(rstk) : rstk) : rstk))));
      const u1 = (al_truthy(spP) ? new Map() : xaAirVSetDelDsts(dsts, untagged));
      return xaAirVStepAllocInsts(insts, al_wrap((i + 1n)), n, nr, u1, valtbl, dataMap, fnMap, privP, orderedVars, emitP, fnName, blkName, e1);
    }
  }
}

/** Intersects two initialized-offset maps so only offsets written on all incoming paths stay proven. */
function xaAirVAllocMergeWmapLoop(offs, w1, w2, acc) {
  if ((offs === null)) {
    return acc;
  } else {
    const off = head(offs);
    if ((al_truthy(xaSbHasP(off, w1)) && al_truthy(xaSbHasP(off, w2)))) {
      return xaAirVAllocMergeWmapLoop(tail(offs), w1, w2, xaSbPut(off, true, acc));
    } else {
      return xaAirVAllocMergeWmapLoop(tail(offs), w1, w2, acc);
    }
  }
}

/** Tests equality between two initialized-offset sets for allocation dataflow convergence. */
function xaAirVAllocWmapEqP(w1, w2) {
  const n1 = al_len(w1);
  const n2 = al_len(w2);
  if ((!(n1 === n2))) {
    return null;
  } else if ((n1 === 0n)) {
    return true;
  } else {
    return al_bool((al_len(xaAirVAllocMergeWmapLoop(mapKeys(w1), w1, w2, new Map())) === n1));
  }
}

/** Merges two (hdr wmap prefilled) tracking records for the same untagged allocation at a CFG join. */
function xaAirVAllocMergeOne(st1, st2) {
  const hdr = (al_equal(head(st1), head(st2)) ? head(st1) : null);
  const w1 = nth(1n, st1);
  const w2 = nth(1n, st2);
  const w = xaAirVAllocMergeWmapLoop(mapKeys(w1), w1, w2, new Map());
  const anyp = (al_truthy(nth(2n, st1)) ? nth(2n, st2) : null);
  return [hdr, w, anyp];
}

/** Joins two untagged-allocation maps at a merge point, combining records for shared pointers. */
function xaAirVAllocMergeLoop(keys, u1, u2, acc) {
  if ((keys === null)) {
    return acc;
  } else {
    const k = head(keys);
    const s1 = xaSbGetVal(k, u1);
    const s2 = xaSbGetVal(k, u2);
    if (((s1 === null) && (s2 === null))) {
      return xaAirVAllocMergeLoop(tail(keys), u1, u2, acc);
    } else if ((s1 === null)) {
      return xaAirVAllocMergeLoop(tail(keys), u1, u2, xaSbPut(k, s2, acc));
    } else if ((s2 === null)) {
      return xaAirVAllocMergeLoop(tail(keys), u1, u2, xaSbPut(k, s1, acc));
    } else {
      return xaAirVAllocMergeLoop(tail(keys), u1, u2, xaSbPut(k, xaAirVAllocMergeOne(s1, s2), acc));
    }
  }
}

/** Checks key-by-key equality between two untagged-allocation tracking maps of equal size. */
function xaAirVAllocEqLoop(keys, u1, u2) {
  if ((keys === null)) {
    return true;
  } else {
    const k = head(keys);
    const s1 = xaSbGetVal(k, u1);
    const s2 = xaSbGetVal(k, u2);
    if (((s1 === null) && (s2 === null))) {
      return xaAirVAllocEqLoop(tail(keys), u1, u2);
    } else if (((s1 === null) || (s2 === null))) {
      return null;
    } else {
      if ((al_equal(head(s1), head(s2)) &&
        al_equal(nth(2n, s1), nth(2n, s2)) &&
        al_truthy(xaAirVAllocWmapEqP(nth(1n, s1), nth(1n, s2))))) {
        return xaAirVAllocEqLoop(tail(keys), u1, u2);
      } else {
        return null;
      }
    }
  }
}

/** Tests whether two untagged-allocation maps are identical for fixpoint termination. */
function xaAirVAllocEqP(u1, u2, orderedVars) {
  const n1 = ((u1 === null) ? 0n : al_len(u1));
  const n2 = ((u2 === null) ? 0n : al_len(u2));
  if ((!(n1 === n2))) {
    return null;
  } else if ((n1 === 0n)) {
    return true;
  } else {
    return xaAirVAllocEqLoop(mapKeys(u1), u1, u2);
  }
}

/** Transfers untagged-allocation tracking state from CFG edge arguments into successor block parameters. */
function xaAirVAllocEdgeParams(argOps, params, uout, acc) {
  if (((argOps === null) || (params === null))) {
    return acc;
  } else {
    const aop = head(argOps);
    const pname = xaAirVParamName(head(params));
    if (al_eq(xaAirVOpTag(aop), sym("var"))) {
      const st = xaSbGetVal(xaAirVOpArg1(aop), uout);
      if ((st === null)) {
        return xaAirVAllocEdgeParams(tail(argOps), tail(params), uout, acc);
      } else {
        return xaAirVAllocEdgeParams(tail(argOps), tail(params), uout, xaSbPut(pname, st, acc));
      }
    } else {
      return xaAirVAllocEdgeParams(tail(argOps), tail(params), uout, acc);
    }
  }
}

/** Propagates untagged-allocation tracking across outgoing CFG edges, enqueuing successors on changes. */
function xaAirVAllocPropEdges(edges, uout, blocks, uinM, wl, inWl, orderedVars) {
  if ((edges === null)) {
    return [uinM, wl, inWl];
  } else {
    const ed = head(edges);
    const tb = head(ed);
    const argOps = nth(1n, ed);
    const tparams = xaAirBlkParams(xaAirVBlkAt(blocks, tb));
    const uclean = xaAirVSetDelParams(tparams, uout);
    const edgeU = xaAirVAllocEdgeParams(argOps, tparams, uout, uclean);
    const oldH = xaSbGet(tb, uinM);
    const newU = ((oldH === null) ? edgeU : (((tail(oldH) === null) || (al_len(tail(oldH)) === 0n)) ? edgeU : (((edgeU === null) || (al_len(edgeU) === 0n)) ? tail(oldH) : xaAirVAllocMergeLoop(mapKeys(edgeU), tail(oldH), edgeU, tail(oldH)))));
    const changed = (
      al_bool((oldH === null)) ||
      al_bool((!(al_truthy(xaAirVAllocEqP(tail(oldH), newU, orderedVars)))))
    );
    const wp = (al_truthy(changed) ? xaAirVWlPush(tb, wl, inWl) : cons(wl, inWl));
    return xaAirVAllocPropEdges(tail(edges), uout, blocks, xaSbPut(tb, newU, uinM), head(wp), tail(wp), orderedVars);
  }
}

/** Forward fixpoint dataflow tracking untagged l.alloc pointers and initialized offsets across blocks. */
function xaAirVAllocDfLoop(wl, inWl, blocks, blkidx, rstackM, uinM, valtbl, dataMap, fnMap, privP, orderedVars) {
  if ((wl === null)) {
    return uinM;
  } else {
    const b = head(wl);
    const remWl = tail(wl);
    const remIwl = xaAirVSetDel(b, inWl);
    const rh = xaSbGet(b, rstackM);
    const rstk = ((rh === null) ? null : tail(rh));
    const blk = xaAirVBlkAt(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const ui = (() => {
      const h = xaSbGet(b, uinM);
      if ((h === null)) {
        return new Map();
      } else {
        return tail(h);
      }
    })();
    const sres = xaAirVStepAllocInsts(insts, 0n, xaAirVNinsts(insts), rstk, ui, valtbl, dataMap, fnMap, privP, orderedVars, null, null, null, null);
    const uout = nth(1n, sres);
    const term = xaAirBlkTerm(blk);
    const tedges = ((term === null) ? null : xaAirVTermEdgesLoop(xaAirTermArgs(term), blkidx, null));
    const r1 = xaAirVAllocPropEdges(tedges, uout, blocks, uinM, remWl, remIwl, orderedVars);
    return xaAirVAllocDfLoop(nth(1n, r1), nth(2n, r1), blocks, blkidx, rstackM, head(r1), valtbl, dataMap, fnMap, privP, orderedVars);
  }
}

/** Identifies function-exiting terminators (ret, trap, h.catch-ret, tailcalls) where untagged allocs are forbidden. */
function xaAirVAllocExitTermP(top) {
  return (
    al_equal(top, "ret")
      ? true
      : (al_equal(top, "trap") ? true : (al_equal(top, "h.catch-ret") ? true : xaAirVTailcallOpP(top)))
  );
}

/** Emits final allocation-initialization and untagged-pointer diagnostics across all blocks. */
function xaAirVAllocEmitBlks(blocks, b, nb, rpoNum, rstackM, uinM, valtbl, dataMap, fnMap, privP, orderedVars, fnName, errs) {
  if ((b >= nb)) {
    return errs;
  } else {
    const blk = xaAirVBlkAt(blocks, b);
    const bname = xaAirBlkName(blk);
    const insts = xaAirBlkInsts(blk);
    const rh = xaSbGet(b, rstackM);
    const rstk = ((rh === null) ? null : tail(rh));
    const ui = (
      (!(al_truthy(xaSbHasP(b, rpoNum))))
        ? new Map()
        : (() => {
          const h = xaSbGet(b, uinM);
          if ((h === null)) {
            return new Map();
          } else {
            return tail(h);
          }
        })()
    );
    const sres = xaAirVStepAllocInsts(insts, 0n, xaAirVNinsts(insts), rstk, ui, valtbl, dataMap, fnMap, privP, orderedVars, true, fnName, bname, errs);
    const uout = nth(1n, sres);
    const e1 = nth(2n, sres);
    const term = xaAirBlkTerm(blk);
    if (((!(term === null)) &&
      al_truthy(xaAirVAllocExitTermP(al_str(xaAirTermOp(term)))) &&
      (al_len(uout) > 0n))) {
      return xaAirVAllocEmitBlks(blocks, al_wrap((b + 1n)), nb, rpoNum, rstackM, uinM, valtbl, dataMap, fnMap, privP, orderedVars, fnName, xaAirVEmitUntaggedErrs(orderedVars, uout, (" not tagged with l.tag before " + al_str(xaAirTermOp(term))), fnName, bname, xaAirTermSrc(term), e1));
    } else {
      return xaAirVAllocEmitBlks(blocks, al_wrap((b + 1n)), nb, rpoNum, rstackM, uinM, valtbl, dataMap, fnMap, privP, orderedVars, fnName, e1);
    }
  }
}

/** Seeds the entry block's Rule P1 live-pointer set with any ptr-typed function or entry-block parameters. */
function xaAirVSeedPtrParams(params, valtbl, acc) {
  if ((params === null)) {
    return acc;
  } else {
    const p = head(params);
    const nm = xaAirVParamName(p);
    const ty = xaAirVParamType(p);
    const vty = xaAirVValType(nm, valtbl);
    const nacc = (
      (al_truthy(xaAirVTypeIsP(ty, "ptr")) || al_truthy(xaAirVTypeIsP(vty, "ptr")))
        ? xaSbPut(nm, true, acc)
        : acc
    );
    return xaAirVSeedPtrParams(tail(params), valtbl, nacc);
  }
}

/** Runs Rule P1 safepoint checking and/or l.alloc -> init -> l.tag verification as gated by flags. */
function xaAirVCheckP1AndAllocExt(fn, rpoNum, rstackM, dataMap, fnMap, privP, orderedVars, doP1, doAlloc, errs) {
  const blocks = xaAirFnBlocks(fn);
  const nb = xaAirVNblks(blocks);
  const blkidx = xaAirFnBlkidx(fn);
  const valtbl = xaAirFnValtbl(fn);
  const fnName = xaAirFnName(fn);
  const e1 = ((doP1 === null) ? errs : xaAirVP1Run(fn, rpoNum, rstackM, fnMap, privP, errs));
  if ((doAlloc === null)) {
    return e1;
  } else {
    const uinM = xaAirVAllocDfLoop([0n], xaSbPut(0n, true, new Map()), blocks, blkidx, rstackM, xaSbPut(0n, new Map(), new Map()), valtbl, dataMap, fnMap, privP, orderedVars);
    return xaAirVAllocEmitBlks(blocks, 0n, nb, rpoNum, rstackM, uinM, valtbl, dataMap, fnMap, privP, orderedVars, fnName, e1);
  }
}

/** Runs both Rule P1 and allocation-lifecycle verification unconditionally on a function. */
function xaAirVCheckP1AndAlloc(fn, rpoNum, rstackM, fnMap, privP, orderedVars, errs) {
  return xaAirVCheckP1AndAllocExt(fn, rpoNum, rstackM, new Map(), fnMap, privP, orderedVars, true, true, errs);
}

/** Tests whether an SSA variable or its h.refine root has been consumed by an in-place reuse op. */
function xaAirVVarConsumedP(vn, consumed, valtbl, blocks) {
  const root = xaAirVRefineRoot(vn, valtbl, blocks, new Map(), 0n);
  return al_or(xaSbHasP(vn, consumed), () => xaSbHasP(root, consumed));
}

/** Emits diagnostics when an instruction or terminator reads a value already consumed by a reuse op. */
function xaAirVCheckConsumedVars(vars, consumed, valtbl, blocks, emitP, fnName, blkName, src, errs) {
  if (((emitP === null) || (vars === null))) {
    return errs;
  } else {
    const vn = head(vars);
    if ((xaAirVVarConsumedP(vn, consumed, valtbl, blocks) === null)) {
      return xaAirVCheckConsumedVars(tail(vars), consumed, valtbl, blocks, emitP, fnName, blkName, src, errs);
    } else {
      return xaAirVCheckConsumedVars(tail(vars), consumed, valtbl, blocks, emitP, fnName, blkName, src, xaAirVPushErr(
        errs,
        fnName,
        blkName,
        src,
        ("Use of consumed value " + (al_str(vn) + " after reuse op"))
      ));
    }
  }
}

/** Increments root SSA use counts for each variable operand after resolving through h.refine chains. */
function xaAirVIncUseVars(vars, valtbl, blocks, usesM) {
  if ((vars === null)) {
    return usesM;
  } else {
    const root = xaAirVRefineRoot(head(vars), valtbl, blocks, new Map(), 0n);
    const cur = xaSbGetVal(root, usesM);
    const nuses = xaSbPut(root, ((cur === null) ? 1n : al_wrap((cur + 1n))), usesM);
    return xaAirVIncUseVars(tail(vars), valtbl, blocks, nuses);
  }
}

/** Tallies non-h.refine root SSA uses across all instructions in a block for single-use uniqueness checks. */
function xaAirVCountUsesInsts(insts, i, n, valtbl, blocks, usesM) {
  if ((i >= n)) {
    return usesM;
  } else {
    const inst = xaAirVInstAt(insts, i);
    const opstr = al_str(xaAirInstOp(inst));
    const nuses = (
      al_equal(opstr, "h.refine")
        ? usesM
        : xaAirVIncUseVars(xaAirVInstVars(inst), valtbl, blocks, usesM)
    );
    return xaAirVCountUsesInsts(insts, al_wrap((i + 1n)), n, valtbl, blocks, nuses);
  }
}

/** Computes total root SSA use counts across all blocks' instructions and terminators in a function. */
function xaAirVCountFnUses(blocks, b, nb, valtbl, usesM) {
  if ((b >= nb)) {
    return usesM;
  } else {
    const blk = xaAirVBlkAt(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const u1 = xaAirVCountUsesInsts(insts, 0n, xaAirVNinsts(insts), valtbl, blocks, usesM);
    const term = xaAirBlkTerm(blk);
    const u2 = ((term === null) ? u1 : xaAirVIncUseVars(xaAirVTermVars(term), valtbl, blocks, u1));
    return xaAirVCountFnUses(blocks, al_wrap((b + 1n)), nb, valtbl, u2);
  }
}

/** Verifies consuming reuse ops (unique non-constant single-use operand, no same-inst reuse) and tracks consumed roots. */
function xaAirVStepConsumeInsts(insts, i, n, rstk, consumed, valtbl, blocks, blkidx, usesM, emitP, fnName, blkName, errs, houts) {
  if ((i >= n)) {
    return [rstk, consumed, errs, houts];
  } else {
    const inst = xaAirVInstAt(insts, i);
    const op = xaAirInstOp(inst);
    const opstr = al_str(op);
    const flags = xaAirVOpFlags(xaAirOpInfo(op));
    const args = xaAirInstArgs(inst);
    const dsts = xaAirInstDsts(inst);
    const src = xaAirInstSrc(inst);
    const e1 = xaAirVCheckConsumedVars(xaAirVInstVars(inst), consumed, valtbl, blocks, emitP, fnName, blkName, src, errs);
    const isCons = xaAirVIsConsumingP(inst);
    const cargs = (
      ((al_equal(opstr, "call.rt") ||
          al_equal(opstr, "tailcall.rt") ||
          al_equal(opstr, "call") ||
          al_equal(opstr, "call.u") ||
          al_equal(opstr, "tailcall")) &&
        pairp(args) &&
        al_eq(xaAirVOpTag(head(args)), sym("imm-sym")))
        ? tail(args)
        : args
    );
    const e2 = (
      (al_truthy(emitP) && al_truthy(isCons))
        ? (
          (pairp(cargs) && al_eq(xaAirVOpTag(head(cargs)), sym("var")))
            ? (() => {
              const xnm = xaAirVOpArg1(head(cargs));
              const ea = (
                (al_truthy(xaAirVChainHasFactLoop(xnm, "unique", valtbl, blocks, new Map(), 0n)) &&
                  (xaAirVValConstOriginLoop(xnm, valtbl, blocks, new Map(), 0n) === null))
                  ? e1
                  : xaAirVPushErr(
                    e1,
                    fnName,
                    blkName,
                    src,
                    ("Consuming reuse op requires unique non-constant operand on " + al_str(xnm))
                  )
              );
              const restVars = xaAirVCollectVarsWl(tail(cargs), null);
              const eb = (
                al_truthy(xaAirVInListP(xnm, restVars))
                  ? xaAirVPushErr(
                    ea,
                    fnName,
                    blkName,
                    src,
                    ("Consumed value " + (al_str(xnm) + " reused in same instruction args"))
                  )
                  : ea
              );
              const root = xaAirVRefineRoot(xnm, valtbl, blocks, new Map(), 0n);
              const uc = (() => {
                const u = xaSbGetVal(root, usesM);
                if ((u === null)) {
                  return 0n;
                } else {
                  return u;
                }
              })();
              if ((uc > 1n)) {
                return xaAirVPushErr(
                  eb,
                  fnName,
                  blkName,
                  src,
                  ("Consuming reuse op requires single-use unique operand on " + (al_str(xnm) + (" (uses=" + (al_str(uc) + ")"))))
                );
              } else {
                return eb;
              }
            })()
            : xaAirVPushErr(e1, fnName, blkName, src, "Consuming reuse op requires var as first operand")
        )
        : e1
    );
    const c1 = xaAirVSetDelDsts(dsts, consumed);
    const c2 = (
      (al_truthy(isCons) && pairp(cargs) && al_eq(xaAirVOpTag(head(cargs)), sym("var")))
        ? (() => {
          const xnm = xaAirVOpArg1(head(cargs));
          const root = xaAirVRefineRoot(xnm, valtbl, blocks, new Map(), 0n);
          return xaSbPut(root, true, xaSbPut(xnm, true, c1));
        })()
        : c1
    );
    const cf = xaAirVStackCatchFrame(rstk);
    const nh1 = (
      ((!(cf === null)) && (!(nth(1n, cf) === null)) && al_truthy(xaAirVAnyCallOpP(opstr)))
        ? cons([[[nth(1n, cf), null, true]], c2], houts)
        : houts
    );
    if (((!((flags & 128n) === 0n)) || al_equal(opstr, "h.catch.enter"))) {
      const hes = xaAirVInstHandlerEdgesArgs(args, blkidx, null);
      const hid = (pairp(hes) ? head(head(hes)) : null);
      return xaAirVStepConsumeInsts(insts, al_wrap((i + 1n)), n, cons([sym("catch"), hid, 0n, 0n], rstk), c2, valtbl, blocks, blkidx, usesM, emitP, fnName, blkName, e2, cons([hes, c2], nh1));
    } else if (((!((flags & 256n) === 0n)) || al_equal(opstr, "h.catch.exit"))) {
      const nr = (
        (pairp(rstk) && pairp(head(rstk)) && al_eq(head(head(rstk)), sym("catch")))
          ? tail(rstk)
          : rstk
      );
      return xaAirVStepConsumeInsts(insts, al_wrap((i + 1n)), n, nr, c2, valtbl, blocks, blkidx, usesM, emitP, fnName, blkName, e2, nh1);
    } else if (((!((flags & 32n) === 0n)) || al_equal(opstr, "h.arena.enter"))) {
      return xaAirVStepConsumeInsts(insts, al_wrap((i + 1n)), n, cons(sym("arena"), rstk), c2, valtbl, blocks, blkidx, usesM, emitP, fnName, blkName, e2, nh1);
    } else if (((!((flags & 64n) === 0n)) || al_equal(opstr, "h.arena.exit"))) {
      const nr = ((pairp(rstk) && al_eq(head(rstk), sym("arena"))) ? tail(rstk) : rstk);
      return xaAirVStepConsumeInsts(insts, al_wrap((i + 1n)), n, nr, c2, valtbl, blocks, blkidx, usesM, emitP, fnName, blkName, e2, nh1);
    } else {
      return xaAirVStepConsumeInsts(insts, al_wrap((i + 1n)), n, rstk, c2, valtbl, blocks, blkidx, usesM, emitP, fnName, blkName, e2, nh1);
    }
  }
}

/** Propagates consumed-value status from CFG edge arguments to successor block parameters. */
function xaAirVConsumeEdgeParams(argOps, params, cout, valtbl, blocks, acc) {
  if (((argOps === null) || (params === null))) {
    return acc;
  } else {
    const aop = head(argOps);
    const pname = xaAirVParamName(head(params));
    if ((al_eq(xaAirVOpTag(aop), sym("var")) &&
      al_truthy(xaAirVVarConsumedP(xaAirVOpArg1(aop), cout, valtbl, blocks)))) {
      return xaAirVConsumeEdgeParams(tail(argOps), tail(params), cout, valtbl, blocks, xaSbPut(pname, true, acc));
    } else {
      return xaAirVConsumeEdgeParams(tail(argOps), tail(params), cout, valtbl, blocks, acc);
    }
  }
}

/** Propagates the may-be-consumed value set along outgoing CFG edges, enqueuing successors on growth. */
function xaAirVConsumeProp(edges, cout, blocks, cinM, wl, inWl, valtbl, orderedVars) {
  if ((edges === null)) {
    return [cinM, wl, inWl];
  } else {
    const ed = head(edges);
    const tb = head(ed);
    const argOps = nth(1n, ed);
    const tparams = xaAirBlkParams(xaAirVBlkAt(blocks, tb));
    const cclean = xaAirVSetDelParams(tparams, cout);
    const edgeC = xaAirVConsumeEdgeParams(argOps, tparams, cout, valtbl, blocks, cclean);
    const oldH = xaSbGet(tb, cinM);
    const newC = ((oldH === null) ? edgeC : xaAirVSetUnion(tail(oldH), edgeC, orderedVars));
    const changed = ((oldH === null) ? true : xaAirVSetGrewP(tail(oldH), newC));
    const wp = (al_truthy(changed) ? xaAirVWlPush(tb, wl, inWl) : cons(wl, inWl));
    return xaAirVConsumeProp(tail(edges), cout, blocks, xaSbPut(tb, newC, cinM), head(wp), tail(wp), valtbl, orderedVars);
  }
}

/** Propagates mid-block consumed sets to catch handler targets along exception edges. */
function xaAirVConsumePropHandlers(houts, blocks, cinM, wl, inWl, valtbl, orderedVars) {
  if ((houts === null)) {
    return [cinM, wl, inWl];
  } else {
    const ho = head(houts);
    const res = xaAirVConsumeProp(head(ho), nth(1n, ho), blocks, cinM, wl, inWl, valtbl, orderedVars);
    return xaAirVConsumePropHandlers(tail(houts), blocks, head(res), nth(1n, res), nth(2n, res), valtbl, orderedVars);
  }
}

/** Forward fixpoint dataflow computing may-be-consumed SSA values across all reachable blocks. */
function xaAirVConsumeDfLoop(wl, inWl, blocks, blkidx, rstackM, cinM, valtbl, orderedVars) {
  if ((wl === null)) {
    return cinM;
  } else {
    const b = head(wl);
    const remWl = tail(wl);
    const remIwl = xaAirVSetDel(b, inWl);
    const rh = xaSbGet(b, rstackM);
    const rstk = ((rh === null) ? null : tail(rh));
    const blk = xaAirVBlkAt(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const ci = (() => {
      const h = xaSbGet(b, cinM);
      if ((h === null)) {
        return new Map();
      } else {
        return tail(h);
      }
    })();
    const sres = xaAirVStepConsumeInsts(insts, 0n, xaAirVNinsts(insts), rstk, ci, valtbl, blocks, blkidx, null, null, null, null, null, null);
    const orstk = head(sres);
    const cout = nth(1n, sres);
    const houts0 = nth(3n, sres);
    const term = xaAirBlkTerm(blk);
    const cf = xaAirVStackCatchFrame(orstk);
    const houts = (
      ((!(term === null)) &&
        (!(cf === null)) &&
        (!(nth(1n, cf) === null)) &&
        al_equal(al_str(xaAirTermOp(term)), "h.catch-ret"))
        ? cons([[[nth(1n, cf), null, true]], cout], houts0)
        : houts0
    );
    const tedges = ((term === null) ? null : xaAirVTermEdgesLoop(xaAirTermArgs(term), blkidx, null));
    const p1 = xaAirVConsumeProp(tedges, cout, blocks, cinM, remWl, remIwl, valtbl, orderedVars);
    const p2 = xaAirVConsumePropHandlers(houts, blocks, head(p1), nth(1n, p1), nth(2n, p1), valtbl, orderedVars);
    return xaAirVConsumeDfLoop(nth(1n, p2), nth(2n, p2), blocks, blkidx, rstackM, head(p2), valtbl, orderedVars);
  }
}

/** Emits final use-after-consume and reuse-precondition diagnostics across all blocks. */
function xaAirVConsumeEmitBlks(blocks, b, nb, rpoNum, rstackM, cinM, valtbl, blkidx, usesM, fnName, errs) {
  if ((b >= nb)) {
    return errs;
  } else {
    const blk = xaAirVBlkAt(blocks, b);
    const bname = xaAirBlkName(blk);
    const insts = xaAirBlkInsts(blk);
    const rh = xaSbGet(b, rstackM);
    const rstk = ((rh === null) ? null : tail(rh));
    const ci = (
      (!(al_truthy(xaSbHasP(b, rpoNum))))
        ? new Map()
        : (() => {
          const h = xaSbGet(b, cinM);
          if ((h === null)) {
            return new Map();
          } else {
            return tail(h);
          }
        })()
    );
    const sres = xaAirVStepConsumeInsts(insts, 0n, xaAirVNinsts(insts), rstk, ci, valtbl, blocks, blkidx, usesM, true, fnName, bname, errs, null);
    const cout = nth(1n, sres);
    const e1 = nth(2n, sres);
    const term = xaAirBlkTerm(blk);
    const e2 = (
      (term === null)
        ? e1
        : xaAirVCheckConsumedVars(xaAirVTermVars(term), cout, valtbl, blocks, true, fnName, bname, xaAirTermSrc(term), e1)
    );
    return xaAirVConsumeEmitBlks(blocks, al_wrap((b + 1n)), nb, rpoNum, rstackM, cinM, valtbl, blkidx, usesM, fnName, e2);
  }
}

/** Runs consume-on-reuse dataflow and error emission using a precomputed root use-count map. */
function xaAirVCheckConsumeUses(fn, rpoNum, rstackM, orderedVars, usesM, errs) {
  const blocks = xaAirFnBlocks(fn);
  const nb = xaAirVNblks(blocks);
  const blkidx = xaAirFnBlkidx(fn);
  const valtbl = xaAirFnValtbl(fn);
  const fnName = xaAirFnName(fn);
  const cinM = xaAirVConsumeDfLoop([0n], xaSbPut(0n, true, new Map()), blocks, blkidx, rstackM, xaSbPut(0n, new Map(), new Map()), valtbl, orderedVars);
  return xaAirVConsumeEmitBlks(blocks, 0n, nb, rpoNum, rstackM, cinM, valtbl, blkidx, usesM, fnName, errs);
}

/** Counts root SSA uses and runs full consume-on-reuse verification on a function. */
function xaAirVCheckConsume(fn, rpoNum, rstackM, orderedVars, errs) {
  const blocks = xaAirFnBlocks(fn);
  const nb = xaAirVNblks(blocks);
  const valtbl = xaAirFnValtbl(fn);
  const usesM = xaAirVCountFnUses(blocks, 0n, nb, valtbl, new Map());
  return xaAirVCheckConsumeUses(fn, rpoNum, rstackM, orderedVars, usesM, errs);
}

