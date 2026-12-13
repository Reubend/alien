// [Alien pure view (ts) | 46 fns, 0 structs | 0 effectful]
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
function al_sub(s: any, i: any, j: any): any { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
}
function al_vec_ref(v: any, i: any): any { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** True when block `b` is tagged `cold` or `pwf-cold`, or is dominated inside the loop (below `h`) by such a block. */
export function xaAirOptLoopLsrColdDomP(b: bigint, h: bigint, blocks: unknown, idom: unknown, fuel: bigint): unknown {
  const at = xaAirBlkAttrs(al_vec_ref(blocks, b));
  const p = (idom.get(b) ?? null);
  if ((al_truthy(xaAirOptLicmTagP(at, "cold")) || al_truthy(xaAirOptLicmTagP(at, "pwf-cold")))) {
    return true;
  } else if (((b === h) || (fuel <= 0n) || (p === null) || (p === b))) {
    return null;
  } else {
    return xaAirOptLoopLsrColdDomP(p, h, blocks, idom, al_wrap((fuel - 1n)));
  }
}

/** Block/inst scan rejecting `handler` blocks and `h.catch.enter`/`h.arena.{enter,exit}` ops (disables cold safepoints). */
export function xaAirOptLoopLsrCspScan(blocks: unknown, b: bigint, nb: bigint, i: bigint, insts: unknown, ni: bigint): unknown {
  if ((i < ni)) {
    const op = xaAirOptLicmOpstr(xaAirInstOp(al_vec_ref(insts, i)));
    return (
      (!(al_equal(op, "h.catch.enter") || al_equal(op, "h.arena.enter") || al_equal(op, "h.arena.exit")))
        ? xaAirOptLoopLsrCspScan(blocks, b, nb, al_wrap((i + 1n)), insts, ni)
        : null
    );
  } else if ((b >= nb)) {
    return true;
  } else {
    const blk = al_vec_ref(blocks, b);
    const is = xaAirBlkInsts(blk);
    return (
      (!(al_truthy(xaAirOptLicmTagP(xaAirBlkAttrs(blk), "handler"))))
        ? xaAirOptLoopLsrCspScan(blocks, al_wrap((b + 1n)), nb, 0n, is, al_len(is))
        : null
    );
  }
}

/** Bit position (bits 0..7) of one x86-64 caller-saved GPR in `rax/rcx/rdx/rsi/rdi/r8/r9/r10`, or 0 for non-GPR/reserved. */
// local
function xaAirOptLoopLsrRegBit(r: unknown): bigint {
  if (al_equal(r, "rax")) {
    return 1n;
  } else if (al_equal(r, "rcx")) {
    return 2n;
  } else if (al_equal(r, "rdx")) {
    return 4n;
  } else if (al_equal(r, "rsi")) {
    return 8n;
  } else if (al_equal(r, "rdi")) {
    return 16n;
  } else if (al_equal(r, "r8")) {
    return 32n;
  } else if (al_equal(r, "r9")) {
    return 64n;
  } else if (al_equal(r, "r10")) {
    return 128n;
  } else {
    return 0n;
  }
}

/** Union bitmask (0..255) of caller-saved GPRs in register list `rs` (`'all` means all 8 caller-saved GPRs). */
// local
function xaAirOptLoopLsrRegsMask(rs: unknown, m: bigint): bigint {
  if (al_eq(rs, sym("all"))) {
    return 255n;
  } else if (((rs === null) || (m === 255n))) {
    return m;
  } else {
    return xaAirOptLoopLsrRegsMask(tail(rs), (m | xaAirOptLoopLsrRegBit(head(rs))));
  }
}

/** Popcount of an 8-bit caller-saved GPR clobber bitmask (0..8). */
// local
function xaAirOptLoopLsrPop8(m: bigint, acc: bigint): bigint {
  if ((m === 0n)) {
    return acc;
  } else {
    return xaAirOptLoopLsrPop8((m & al_wrap((m - 1n))), al_wrap((acc + 1n)));
  }
}

/**
 * Caller-saved GPR clobber bitmask (0..255) for `ins` derived from x86-64 backend constraints; `csp-here` applies
 * only in `cold` blocks of CSP-eligible functions.
 */
export function xaAirOptLoopLsrInstClobMask(ins: unknown, cspHere: unknown): bigint {
  const op = xaAirOptLicmOpstr(xaAirInstOp(ins));
  const ln = al_len(op);
  const c0 = ((ln > 0n) ? al_at(op, 0n) : 0n);
  if ((c0 === 108n)) {
    const c2 = ((ln > 2n) ? al_at(op, 2n) : 0n);
    if (((c2 === 105n) &&
      al_equal(op, "l.isa") &&
      al_truthy((() => {
        const ka = xaAirVGetAttr(xaAirInstAttrs(ins), "isa");
        return (pairp(ka) && (al_equal(tail(ka), "a64-hvc0") || al_equal(tail(ka), "a64-smc0")));
      })()))) {
      return 255n;
    } else {
      return xaAirOptLoopLsrRegsMask(xaBeX64MirLClobbers(op, c2, xaAirInstArgs(ins), sym("all")), 0n);
    }
  } else if ((c0 === 118n)) {
    return 0n;
  } else if ((c0 === 104n)) {
    const info = xaAirOpInfo(op);
    if (((info === null) || (!((nth(5n, info) & 497n) === 0n)))) {
      return 255n;
    } else {
      return 0n;
    }
  } else if ((c0 === 99n)) {
    if ((al_equal(op, "call.ext") || al_equal(op, "call.ext.raw") || al_equal(op, "call.clo"))) {
      return 255n;
    } else if (al_equal(op, "call.rt")) {
      const as = xaAirInstArgs(ins);
      const nm = xaAirVCalleeName(as);
      const na = xaListLen(as);
      const nd = xaListLen(xaAirInstDsts(ins));
      if ((al_equal(nm, "rt_w1d_hash_seed") && (na === 1n) && (nd === 1n))) {
        return 0n;
      } else if (((al_equal(nm, "rt_w1d_in_nursery") || al_equal(nm, "rt_w1d_vec_writable")) &&
        (na === 2n) &&
        (nd === 1n))) {
        return 128n;
      } else if ((al_truthy(cspHere) &&
        (!(stringp(nm) && al_truthy(xaBeX64RtNogcP(nm)))) &&
        (!(al_truthy(xaAirOptLDpNogcCallP(op, xaAirInstAttrs(ins))))))) {
        return 0n;
      } else {
        return 255n;
      }
    } else if ((al_truthy(cspHere) && (al_equal(op, "call") || al_equal(op, "call.u")))) {
      return 0n;
    } else {
      return 255n;
    }
  } else {
    return 255n;
  }
}

/** Distinct caller-saved GPR clobber count (0..8) from the union of clobbered registers across `bids`. */
export function xaAirOptLoopLsrClob(bids: unknown, fn: unknown, blocks: unknown, csp: unknown, mask: bigint, i: bigint, insts: unknown, ni: bigint, cspHere: unknown): bigint {
  if ((mask === 255n)) {
    return 8n;
  } else if ((i < ni)) {
    return xaAirOptLoopLsrClob(bids, fn, blocks, csp, (mask | xaAirOptLoopLsrInstClobMask(al_vec_ref(insts, i), cspHere)), al_wrap((i + 1n)), insts, ni, cspHere);
  } else if ((bids === null)) {
    return xaAirOptLoopLsrPop8(mask, 0n);
  } else {
    const blk = al_vec_ref(blocks, head(bids));
    const dc = xaAirOptLicmTagP(xaAirBlkAttrs(blk), "cold");
    const fa = xaAirFnAttrs(fn);
    const is = xaAirBlkInsts(blk);
    const csp1 = (
      (al_truthy(dc) && al_eq(csp, sym("unk")))
        ? (
          (!(al_truthy(xaAirOptLicmTagP(fa, "isr"))))
            ? (
              (!(al_truthy(xaAirOptLicmTagP(fa, "acr-preempt"))))
                ? xaAirOptLoopLsrCspScan(blocks, 0n, al_len(blocks), 0n, null, 0n)
                : null
            )
            : null
        )
        : csp
    );
    return xaAirOptLoopLsrClob(tail(bids), fn, blocks, csp1, mask, 0n, is, al_len(is), (al_truthy(dc) ? csp1 : null));
  }
}

/** True when AIR type `ty` occupies a GPR (`'gp` class or materialized `b1`; excludes FP and SIMD). */
// local
function xaAirOptLoopLsrGpTyP(ty: unknown): unknown {
  return (al_eq(xaAirOptLicmRclass(ty), sym("gp")) || al_equal(ty, "b1"));
}

/** Number of GPR-occupying header parameters in `ps` (includes materialized `b1`; excludes FP and SIMD). */
export function xaAirOptLoopLsrHdrGp(ps: unknown, n: bigint): bigint {
  if ((ps === null)) {
    return n;
  } else {
    return xaAirOptLoopLsrHdrGp(tail(ps), (al_truthy(xaAirOptLoopLsrGpTyP(nth(1n, head(ps)))) ? al_wrap((n + 1n)) : n));
  }
}

/** Unwraps free copy/re-tag/refine aliases (`l.val.bits`, `l.fix.word`, `l.copy`, `h.refine`) up to 8 hops. */
export function xaAirOptLoopLsrCanonVar(vn: unknown, fx_2: unknown, d: bigint): unknown {
  const ins = ((d >= 8n) ? null : xaAirOptLoopDef(vn, fx_2));
  if ((ins === null)) {
    return vn;
  } else {
    const op = xaAirOptLicmOpstr(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    if ((pairp(as) &&
      al_truthy(xaAirOptLicmVarP(head(as))) &&
      (al_equal(op, "l.val.bits") ||
        al_equal(op, "l.fix.word") ||
        al_equal(op, "l.copy") ||
        al_equal(op, "h.refine")))) {
      return xaAirOptLoopLsrCanonVar(nth(1n, head(as)), fx_2, al_wrap((d + 1n)));
    } else {
      return vn;
    }
  }
}

/** True when `ins` defines a cheap rematerializable constant that does not permanently pin an invariant GPR. */
export function xaAirOptLoopLsrRematP(ins: unknown): unknown {
  return (
    (!(ins === null))
      ? (() => {
        const op = xaAirOptLicmOpstr(xaAirInstOp(ins));
        const as = xaAirInstArgs(ins);
        return al_or(
          (
            al_equal(op, "h.const")
              ? (
                pairp(as)
                  ? (
                    pairp(head(as))
                      ? (() => {
                        const tg = head(head(as));
                        return (
                          al_eq(tg, sym("imm-nil")) ||
                          (
                            al_eq(tg, sym("imm-t")) ||
                            (
                              al_eq(tg, sym("imm-i")) &&
                              (
                                numberp(nth(1n, head(as))) &&
                                (al_bool((nth(1n, head(as)) >= -268435456n)) && al_bool((nth(1n, head(as)) < 268435456n)))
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
          ),
          () => (al_equal(op, "l.add") ? xaAirOptLicmNoVarsP(as) : null)
        );
      })()
      : null
  );
}

/** Collects successor block IDs referenced by `ops` (`blk-ref` and `sw-arm` targets) into `(seen . acc)`. */
// local
function xaAirOptLoopLsrSuccsOps(ops: unknown, blkidx: unknown, seen: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return cons(seen, acc);
  } else {
    const a = head(ops);
    const bn = ((pairp(a) && al_eq(head(a), sym("blk-ref"))) ? nth(1n, a) : ((pairp(a) &&
      al_eq(head(a), sym("sw-arm")) &&
      pairp(nth(2n, a)) &&
      al_eq(head(nth(2n, a)), sym("blk-ref"))) ? nth(1n, nth(2n, a)) : null));
    const tid = ((bn === null) ? null : (blkidx.get(bn) ?? null));
    if ((numberp(tid) && (!seen.has(tid)))) {
      return xaAirOptLoopLsrSuccsOps(tail(ops), blkidx, mapPut(seen, tid, true), cons(tid, acc));
    } else {
      return xaAirOptLoopLsrSuccsOps(tail(ops), blkidx, seen, acc);
    }
  }
}

/** Collects all CFG successor IDs of block `blk` (both terminator targets and abnormal instruction `blk-ref` targets). */
// local
function xaAirOptLoopLsrBlkSuccs(blk: unknown, blkidx: unknown, i: bigint, insts: readonly unknown[], ni: bigint, seen: unknown, acc: unknown): unknown {
  if ((i < ni)) {
    const r = xaAirOptLoopLsrSuccsOps(xaAirInstArgs(al_vec_ref(insts, i)), blkidx, seen, acc);
    return xaAirOptLoopLsrBlkSuccs(blk, blkidx, al_wrap((i + 1n)), insts, ni, head(r), tail(r));
  } else {
    const tm = xaAirBlkTerm(blk);
    if ((tm === null)) {
      return acc;
    } else {
      return tail(xaAirOptLoopLsrSuccsOps(xaAirTermArgs(tm), blkidx, seen, acc));
    }
  }
}

/** Prepends unvisited successors `ss` to `wl` and marks them in `reach`, returning `(wl . reach)`. */
// local
function xaAirOptLoopLsrAddUnseen(ss: unknown, wl: unknown, reach: unknown): unknown {
  if ((ss === null)) {
    return cons(wl, reach);
  } else if (reach.has(head(ss))) {
    return xaAirOptLoopLsrAddUnseen(tail(ss), wl, reach);
  } else {
    return xaAirOptLoopLsrAddUnseen(tail(ss), cons(head(ss), wl), mapPut(reach, head(ss), true));
  }
}

/** Collects blocks reachable from header `h` up to `cap`, returning `(reach . succ-m)` or nil on cap overflow. */
// local
function xaAirOptLoopLsrReach(wl: unknown, blocks: unknown, blkidx: unknown, reach: unknown, succM: unknown, cap: bigint): unknown {
  if ((al_len(reach) > cap)) {
    return null;
  } else if ((wl === null)) {
    return cons(reach, succM);
  } else {
    const b = head(wl);
    const blk = al_vec_ref(blocks, b);
    const is = xaAirBlkInsts(blk);
    const ss = xaAirOptLoopLsrBlkSuccs(blk, blkidx, 0n, is, al_len(is), new Map(), null);
    const pr = xaAirOptLoopLsrAddUnseen(ss, tail(wl), reach);
    return xaAirOptLoopLsrReach(head(pr), blocks, blkidx, tail(pr), mapPut(succM, b, ss), cap);
  }
}

/** Filters `rpo` to blocks in `reach`, reversing into reverse-RPO order. */
// local
function xaAirOptLoopLsrRevReach(rpo: unknown, reach: unknown, acc: unknown): unknown {
  if ((rpo === null)) {
    return acc;
  } else if (reach.has(head(rpo))) {
    return xaAirOptLoopLsrRevReach(tail(rpo), reach, cons(head(rpo), acc));
  } else {
    return xaAirOptLoopLsrRevReach(tail(rpo), reach, acc);
  }
}

/** Records upward-exposed `'var` reads from `ops` (including `blk-ref`/`sw-arm` edge args) not in `defs`. */
// local
function xaAirOptLoopLsrOpsUses(ops: unknown, defs: unknown, uses: unknown): unknown {
  if ((ops === null)) {
    return uses;
  } else {
    const a = head(ops);
    if (al_truthy(xaAirOptLicmVarP(a))) {
      const vn = nth(1n, a);
      return xaAirOptLoopLsrOpsUses(tail(ops), defs, ((defs.has(vn) || uses.has(vn)) ? uses : mapPut(uses, vn, true)));
    } else if ((pairp(a) && al_eq(head(a), sym("blk-ref")))) {
      return xaAirOptLoopLsrOpsUses(xaAppendFast(nth(2n, a), tail(ops)), defs, uses);
    } else if ((pairp(a) &&
      al_eq(head(a), sym("sw-arm")) &&
      pairp(nth(2n, a)) &&
      al_eq(head(nth(2n, a)), sym("blk-ref")))) {
      return xaAirOptLoopLsrOpsUses(xaAppendFast(nth(2n, nth(2n, a)), tail(ops)), defs, uses);
    } else {
      return xaAirOptLoopLsrOpsUses(tail(ops), defs, uses);
    }
  }
}

/** Scans `insts[i..ni)` forward, recording upward-exposed reads in `uses` and definitions in `defs`. */
// local
function xaAirOptLoopLsrBlkUd(insts: readonly unknown[], i: bigint, ni: bigint, uses: unknown, defs: unknown): unknown {
  if ((i >= ni)) {
    return cons(uses, defs);
  } else {
    const ins = al_vec_ref(insts, i);
    const u1 = xaAirOptLoopLsrOpsUses(xaAirInstArgs(ins), defs, uses);
    const d1 = xaAirOptLicmNameSet(xaAirOptLicmDstList(xaAirInstDsts(ins), null), defs);
    return xaAirOptLoopLsrBlkUd(insts, al_wrap((i + 1n)), ni, u1, d1);
  }
}

/** Builds `(uses . defs)` map for every block in `rbids` (params in `defs`, terminator/exit edge args in `uses`). */
// local
function xaAirOptLoopLsrUdMap(rbids: unknown, blocks: unknown, acc: unknown): unknown {
  if ((rbids === null)) {
    return acc;
  } else {
    const b = head(rbids);
    const blk = al_vec_ref(blocks, b);
    const is = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const pd = xaAirOptLicmNameSet(xaAirOptLicmDstList(xaAirBlkParams(blk), null), new Map());
    const ud = xaAirOptLoopLsrBlkUd(is, 0n, al_len(is), new Map(), pd);
    const u2 = ((tm === null) ? head(ud) : xaAirOptLoopLsrOpsUses(xaAirTermArgs(tm), tail(ud), head(ud)));
    return xaAirOptLoopLsrUdMap(tail(rbids), blocks, mapPut(acc, b, cons(u2, tail(ud))));
  }
}

/** Unions `lin[s] \ defs` for every successor `s` in `ss` into `acc`. */
// local
function xaAirOptLoopLsrSuccsIn(ss: unknown, lin: unknown, defs: unknown, acc: unknown): unknown {
  if ((ss === null)) {
    return acc;
  } else {
    const li = (lin.get(head(ss)) ?? null);
    return xaAirOptLoopLsrSuccsIn(tail(ss), lin, defs, ((li === null) ? acc : xaAirOptLicmLvUnion(mapKeys(li), li, defs, acc)));
  }
}

/** One backward CFG liveness pass over `rbids`: `lin[b] = uses[b] U ((U_{s in succs[b]} lin[s]) \ defs[b])`. */
// local
function xaAirOptLoopLsrLivePass(rbids: unknown, udM: unknown, succM: unknown, lin: unknown, chg: unknown): unknown {
  if ((rbids === null)) {
    return cons(lin, chg);
  } else {
    const b = head(rbids);
    const ud = (udM.get(b) ?? null);
    const old = (lin.get(b) ?? null);
    const in1 = xaAirOptLoopLsrSuccsIn((succM.get(b) ?? null), lin, tail(ud), head(ud));
    const grew = (al_bool((old === null)) || al_bool((!(al_len(in1) === al_len(old)))));
    return xaAirOptLoopLsrLivePass(tail(rbids), udM, succM, mapPut(lin, b, in1), (al_truthy(chg) ? chg : grew));
  }
}

/** Iterates backward CFG liveness to a fixpoint over `rbids` (returns nil if cap `lim` is exceeded). */
// local
function xaAirOptLoopLsrLiveFix(rbids: unknown, udM: unknown, succM: unknown, lin: unknown, k: bigint, lim: bigint): unknown {
  const r = xaAirOptLoopLsrLivePass(rbids, udM, succM, lin, null);
  if ((!al_truthy(tail(r)))) {
    return head(r);
  } else if ((k >= lim)) {
    return null;
  } else {
    return xaAirOptLoopLsrLiveFix(rbids, udM, succM, head(r), al_wrap((k + 1n)), lim);
  }
}

/**
 * Counts distinct canonicalized non-rematerializable GPR values in `ks` defined outside loop `lp`.
 * Materialized `b1` values occupy `raw-int` GPRs across the loop (only intra-block flag-resident compares stay in
 * RFLAGS, and those are defined inside `lp` rather than crossing from outside `lp` into header `h`).
 */
// local
function xaAirOptLoopLsrCountGp(ks: unknown, lp: unknown, fx_2: unknown, inv: unknown): bigint {
  if ((ks === null)) {
    return al_len(inv);
  } else {
    const u = xaAirOptLoopLsrCanonVar(head(ks), fx_2, 0n);
    const vt = al_vec_ref(fx_2, 2n);
    const st = (
      ((!inv.has(u)) && al_truthy(xaAirOptLoopLsrGpTyP(xaAirOptLicmTypeOf(u, vt))))
        ? xaAirOptLicmSite(u, vt, al_vec_ref(fx_2, 0n))
        : null
    );
    const add = (
      pairp(st) &&
      (
        al_bool((!((al_vec_ref(lp, 1n)).has(nth(0n, st))))) &&
        al_bool((!(al_truthy(xaAirOptLoopLsrRematP(nth(1n, st))))))
      )
    );
    return xaAirOptLoopLsrCountGp(tail(ks), lp, fx_2, (al_truthy(add) ? mapPut(inv, u, true) : inv));
  }
}

/**
 * Counts distinct meaningful `'gp` values live-through loop `lp` (live-in at header `h` via CFG liveness).
 * Fails closed to 8 if the reachable CFG exceeds the liveness budget.
 */
export function xaAirOptLoopLsrInvGp(lp: unknown, fx_2: unknown): bigint {
  const h = al_vec_ref(lp, 0n);
  const blocks = al_vec_ref(fx_2, 0n);
  const blkidx = al_vec_ref(fx_2, 1n);
  const rr = xaAirOptLoopLsrReach([h], blocks, blkidx, mapPut(new Map(), h, true), new Map(), 512n);
  if ((rr === null)) {
    return 8n;
  } else {
    const rb0 = xaAirOptLoopLsrRevReach(al_vec_ref(fx_2, 4n), head(rr), null);
    const rbids = ((xaListLen(rb0) === al_len(head(rr))) ? rb0 : mapKeys(head(rr)));
    const udM = xaAirOptLoopLsrUdMap(rbids, blocks, new Map());
    const lin = xaAirOptLoopLsrLiveFix(rbids, udM, tail(rr), new Map(), 0n, 32n);
    if ((lin === null)) {
      return 8n;
    } else {
      const lh = (lin.get(h) ?? null);
      if ((lh === null)) {
        return 0n;
      } else {
        return xaAirOptLoopLsrCountGp(mapKeys(lh), lp, fx_2, new Map());
      }
    }
  }
}

/** Applies `xa-air-m4b-opt-l-fn-pre` to each function in `fns` (used by `xa-air-opt-ptw-order-dump`). */
// local
function xaAirOptR4M4bPreLoop(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    return xaAirOptR4M4bPreLoop(tail(fns), cons(xaAirM4bOptLFnPre(head(fns)), acc));
  }
}

/** Applies `xa-air-m4b-opt-l-fn-post-ro` to each function in `fns` (used by `xa-air-opt-ptw-order-dump`). */
// local
function xaAirOptR4M4bPostLoop(fns: unknown, roFns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    return xaAirOptR4M4bPostLoop(tail(fns), roFns, cons(xaAirM4bOptLFnPostRo(head(fns), roFns), acc));
  }
}

/**
 * Debugging entry (`alien-compiler --call xa-air-opt-ptw-order-dump --file-arg f.air`): dumps `(std-pre m4b-pre std-post m4b-post)`
 * printed AIR-L strings to verify shift-factoring pass order and parity across both the standard and M4b pipelines.
 */
export function xaAirOptPtwOrderDump(src: unknown): unknown {
  const pr = xaAirParseStr(src);
  if (al_truthy(xaAirErrP(pr))) {
    return tail(pr);
  } else {
    const m = tail(pr);
    const nm = xaAirModName(m);
    const md = xaAirModData(m);
    const at = xaAirModAttrs(m);
    const fns0 = xaAirOptKdModPass(xaAirModFuncs(m), md);
    const sp = xaAirOptLFnsPreLoop(fns0, null);
    const mp = xaAirOptR4M4bPreLoop(fns0, null);
    const so = xaAirPtwPostFnsData(xaAirPtwModPassSafe(sp, md), md);
    const m0 = xaAirIpaSvnmPromoteX64(xaAirOptLInlineRoLoopFns(xaAirIpaLenRangeLMod(xaAirPtwModPassSafe(mp, md), md)));
    const mo = xaAirOptR2PostModData(
      xaAirOptLInlineStraightMod(xaAirOptR4M4bPostLoop(m0, xaAirPwfRoFns(m0, new Map()), null)),
      md
    );
    return [
      xaAirPrintMod(xaAirMkMod(nm, md, sp, at)),
      xaAirPrintMod(xaAirMkMod(nm, md, mp, at)),
      xaAirPrintMod(xaAirMkMod(nm, md, so, at)),
      xaAirPrintMod(xaAirMkMod(nm, md, mo, at))
    ];
  }
}

/** Collect `sb-m` (`var -> t` for `(l.tc.load (type i64) (sym sandbox))`) and `cmp-m` (`var -> 'f|'t` for `==2` / `!=2`). */
// local
function xaAirNosb2ScanInsts(insts: unknown, i: bigint, n: bigint, sbM: unknown, cmpM: unknown): unknown {
  if ((i >= n)) {
    return cons(sbM, cmpM);
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const ds = xaAirInstDsts(ins);
    const as = xaAirInstArgs(ins);
    if ((pairp(ds) && (tail(ds) === null) && al_truthy(xaAirOptLicmSandboxTcP(op, as)))) {
      return xaAirNosb2ScanInsts(insts, al_wrap((i + 1n)), n, mapPut(sbM, xaAirVDstName(head(ds)), true), cmpM);
    } else if ((pairp(ds) &&
      (tail(ds) === null) &&
      (al_equal(op, "l.eq") || al_equal(op, "l.ne")) &&
      pairp(as) &&
      pairp(tail(as)) &&
      (tail(tail(as)) === null) &&
      al_truthy((() => {
        const a0 = nth(0n, as);
        const a1 = nth(1n, as);
        return (
          (
            al_eq(xaAirVOpTag(a0), sym("var")) &&
            (
              al_bool(sbM.has(xaAirVOpArg1(a0))) &&
              (al_eq(xaAirVOpTag(a1), sym("imm-i")) && al_equal(xaAirVOpArg1(a1), 2n))
            )
          ) ||
          (
            al_eq(xaAirVOpTag(a1), sym("var")) &&
            (
              al_bool(sbM.has(xaAirVOpArg1(a1))) &&
              (al_eq(xaAirVOpTag(a0), sym("imm-i")) && al_equal(xaAirVOpArg1(a0), 2n))
            )
          )
        );
      })()))) {
      return xaAirNosb2ScanInsts(insts, al_wrap((i + 1n)), n, sbM, mapPut(cmpM, xaAirVDstName(head(ds)), (al_equal(op, "l.eq") ? sym("f") : true)));
    } else {
      return xaAirNosb2ScanInsts(insts, al_wrap((i + 1n)), n, sbM, cmpM);
    }
  }
}

/** Scan all blocks of a function for `sandbox == 2` / `sandbox != 2` comparisons (two passes handle reverse block order). */
// local
function xaAirNosb2ScanBlks(blks: unknown, b: bigint, nb: bigint, sbM: unknown, cmpM: unknown): unknown {
  if ((b >= nb)) {
    return cons(sbM, cmpM);
  } else {
    const is = xaAirBlkInsts(al_vec_ref(blks, b));
    const r = xaAirNosb2ScanInsts(is, 0n, al_len(is), sbM, cmpM);
    return xaAirNosb2ScanBlks(blks, al_wrap((b + 1n)), nb, head(r), tail(r));
  }
}

/** Rewrite `l.eq/l.ne sb 2` instructions to constant comparisons (`0 == 1` / `0 == 0`) for any non-branch uses (e.g. `l.select`). */
// local
function xaAirNosb2RwInsts(insts: unknown, i: bigint, n: bigint, cmpM: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return cons(xaAirListToVec(reverse(acc)), chg);
  } else {
    const ins = al_vec_ref(insts, i);
    const ds = xaAirInstDsts(ins);
    const k = ((pairp(ds) && (tail(ds) === null)) ? (cmpM.get(xaAirVDstName(head(ds))) ?? null) : null);
    if ((k === null)) {
      return xaAirNosb2RwInsts(insts, al_wrap((i + 1n)), n, cmpM, cons(ins, acc), chg);
    } else {
      const nins = xaAirMkInst(
        ds,
        "l.eq",
        [[sym("imm-i"), 0n], [sym("imm-i"), (al_eq(k, true) ? 0n : 1n)]],
        xaAirInstFacts(ins),
        xaAirInstSrc(ins),
        xaAirInstAttrs(ins)
      );
      return xaAirNosb2RwInsts(insts, al_wrap((i + 1n)), n, cmpM, cons(nins, acc), true);
    }
  }
}

/** Rewrite `(br c t-tgt f-tgt)` to `(jump f-tgt)` / `(jump t-tgt)` when `c` is in `cmp-m` (strict 3-arg `br` arity check). */
// local
function xaAirNosb2RwTerm(tm: unknown, cmpM: unknown): unknown {
  if (((tm === null) || (!(al_equal(al_str(xaAirTermOp(tm)), "br"))))) {
    return cons(tm, null);
  } else {
    const as = xaAirTermArgs(tm);
    const ok3 = (
      pairp(as) &&
      (pairp(tail(as)) && (pairp(tail(tail(as))) && al_bool((tail(tail(tail(as))) === null))))
    );
    const c = (al_truthy(ok3) ? head(as) : null);
    const k = (
      ((!(c === null)) && al_eq(xaAirVOpTag(c), sym("var")))
        ? (cmpM.get(xaAirVOpArg1(c)) ?? null)
        : null
    );
    if ((k === null)) {
      return cons(tm, null);
    } else {
      return cons(
        xaAirMkTerm(
          "jump",
          [(al_eq(k, true) ? nth(1n, as) : nth(2n, as))],
          xaAirTermSrc(tm),
          xaAirTermAttrs(tm)
        ),
        true
      );
    }
  }
}

/** Rewrite all blocks of `fn` using `cmp-m`. */
// local
function xaAirNosb2RwBlks(blks: unknown, b: bigint, nb: bigint, cmpM: unknown, acc: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return cons(xaAirListToVec(reverse(acc)), chg);
  } else {
    const blk = al_vec_ref(blks, b);
    const is = xaAirBlkInsts(blk);
    const ri = xaAirNosb2RwInsts(is, 0n, al_len(is), cmpM, null, null);
    const rt = xaAirNosb2RwTerm(xaAirBlkTerm(blk), cmpM);
    const c1 = al_or(tail(ri), () => tail(rt));
    const nb1 = (
      al_truthy(c1)
        ? xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), head(ri), head(rt), xaAirBlkAttrs(blk))
        : blk
    );
    return xaAirNosb2RwBlks(blks, al_wrap((b + 1n)), nb, cmpM, cons(nb1, acc), (al_truthy(chg) ? chg : c1));
  }
}

/** Fold `(l.tc.load sandbox) == 2` -> false in one AIR-L function, then clean up CFG & dead code. */
export function xaAirOptNoSb2Fn(fn: unknown): unknown {
  const blks = xaAirFnBlocks(fn);
  const nb = al_len(blks);
  const s0 = xaAirNosb2ScanBlks(blks, 0n, nb, new Map(), new Map());
  const s1 = ((al_len(head(s0)) === 0n) ? s0 : xaAirNosb2ScanBlks(blks, 0n, nb, head(s0), tail(s0)));
  const cmpM = tail(s1);
  if ((al_len(cmpM) === 0n)) {
    return fn;
  } else {
    const rw = xaAirNosb2RwBlks(blks, 0n, nb, cmpM, null, null);
    if ((!al_truthy(tail(rw)))) {
      return fn;
    } else {
      return xaAirOptLCfgDce(xaAirOptRebuildFn(fn, head(rw)));
    }
  }
}

/** Fold `(l.tc.load sandbox) == 2` -> false across a list of AIR-L functions. */
export function xaAirOptNoSb2Fns(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    return xaAirOptNoSb2Fns(tail(fns), cons(xaAirOptNoSb2Fn(head(fns)), acc));
  }
}

/** Public entry: fold unreachable `sandbox == 2` checks across a non-JIT, non-sandbox AIR-L module. */
export function xaAirOptNoSb2Mod(lmod: unknown): unknown {
  return xaAirMkMod(
    xaAirModName(lmod),
    xaAirModData(lmod),
    xaAirOptNoSb2Fns(xaAirModFuncs(lmod), null),
    xaAirModAttrs(lmod)
  );
}

/** True when any block in `blks[b..nb)` carries the `"loop-header"` attribute (shared R3/R5 fast guard). */
export function xaAirR5HasLhP(blks: readonly unknown[], b: bigint, nb: bigint): boolean {
  if ((b >= nb)) {
    return null;
  } else if (al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(blks, b)), "loop-header"))) {
    return true;
  } else {
    return xaAirR5HasLhP(blks, al_wrap((b + 1n)), nb);
  }
}

/** Allocation-free tail-recursive check whether operand list `ops` references SSA variable `pnm`. */
export function xaAirR5ubOpsHasVar(ops: unknown, pnm: unknown): boolean {
  if ((ops === null)) {
    return null;
  } else {
    const a = head(ops);
    const tg = xaAirVOpTag(a);
    if ((al_eq(tg, sym("var")) && al_equal(xaAirVOpArg1(a), pnm))) {
      return true;
    } else if (al_eq(tg, sym("blk-ref"))) {
      return xaAirR5ubOpsHasVar(xaAppendFast(xaAirVOpArg2(a), tail(ops)), pnm);
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirR5ubOpsHasVar(cons(nth(2n, a), tail(ops)), pnm);
    } else {
      return xaAirR5ubOpsHasVar(tail(ops), pnm);
    }
  }
}

/** True when `iv[i..n)` contains an `(l.load (type i64) _ (i 3))` vector-length load. */
// local
function xaAirR5IvHasLenloadP(iv: readonly unknown[], i: bigint, n: bigint): boolean {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(iv, i);
    const as = xaAirInstArgs(ins);
    if ((al_equal(al_str(xaAirInstOp(ins)), "l.load") &&
      (xaListLen(as) === 3n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i64") &&
      al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(2n, as)), 3n))) {
      return true;
    } else {
      return xaAirR5IvHasLenloadP(iv, al_wrap((i + 1n)), n);
    }
  }
}

/** True when any block in `blks[b..nb)` contains an `(l.load (type i64) _ (i 3))` vector-length load. */
export function xaAirR5HasLenloadP(blks: readonly unknown[], b: bigint, nb: bigint): boolean {
  if ((b >= nb)) {
    return null;
  } else {
    const iv = xaAirBlkInsts(al_vec_ref(blks, b));
    if (al_truthy(xaAirR5IvHasLenloadP(iv, 0n, al_len(iv)))) {
      return true;
    } else {
      return xaAirR5HasLenloadP(blks, al_wrap((b + 1n)), nb);
    }
  }
}

/**
 * Single-pass opcode bitmask scan for `xa-air-opt-r5-post-fn` fast-path guards (zero map allocations).
 * Bits: 1=loop-header, 2=l.load i64 3, 4=l.sar, 8=l.shl, 16=l.ult, 32=l.ge -2^31, 64=trunc/sext/loadx/storex, 128=cold.
 */
// local
function xaAirR5ScanIv(iv: readonly unknown[], i: bigint, n: bigint, fl: bigint): bigint {
  if (((i >= n) || ((fl & 126n) === 126n))) {
    return fl;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const f1 = (al_equal(op, "l.sar") ? (fl | 4n) : (al_equal(op, "l.shl") ? (fl | 8n) : (al_equal(op, "l.ult") ? (fl | 16n) : ((al_equal(op, "l.trunc") ||
      al_equal(op, "l.sext") ||
      al_equal(op, "l.loadx") ||
      al_equal(op, "l.storex")) ? (fl | 64n) : ((al_equal(op, "l.load") &&
      (xaListLen(as) === 3n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i64") &&
      al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(2n, as)), 3n)) ? (fl | 2n) : ((al_equal(op, "l.ge") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), -2147483648n)) ? (fl | 32n) : fl))))));
    return xaAirR5ScanIv(iv, al_wrap((i + 1n)), n, f1);
  }
}

/** Accumulate `xa-air-r5-scan-iv` bits plus `"loop-header"` (1) and `"cold"` (128) across `blks[b..nb)`. */
export function xaAirR5ScanFlags(blks: readonly unknown[], b: bigint, nb: bigint, fl: bigint): bigint {
  if (((b >= nb) || (fl === 255n))) {
    return fl;
  } else {
    const blk = al_vec_ref(blks, b);
    const at = xaAirBlkAttrs(blk);
    const iv = xaAirBlkInsts(blk);
    const f1 = (al_truthy(xaAirVHasAttrP(at, "loop-header")) ? (fl | 1n) : fl);
    const f2 = (al_truthy(xaAirVHasAttrP(at, "cold")) ? (f1 | 128n) : f1);
    return xaAirR5ScanFlags(blks, al_wrap((b + 1n)), nb, xaAirR5ScanIv(iv, 0n, al_len(iv), f2));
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

