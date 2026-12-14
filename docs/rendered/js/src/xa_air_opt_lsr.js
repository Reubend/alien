// [Alien pure view (js) | 260 fns, 0 structs | 0 effectful]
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
function al_at(v, i) { // at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
  if (v === null) return null;
  const b = typeof v === "string" ? al_bytes(v) : v; // strings are byte strings (UTF-8)
  const k = i < 0 ? b.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= b.length) throw new Error("Index out of bounds");
  return (b instanceof Uint8Array || b instanceof Int32Array) ? BigInt(b[k]) : b[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_len(v) { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
function al_sub(s, i, j) { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
}
function al_vec_ref(v, i) { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_map_fold(fn, init, m) { // unordered fold calling fn(acc, k, v) for each entry
  if (typeof fn !== "function") throw new TypeError("map-fold: expected function");
  if (!(m instanceof Map)) throw new TypeError("map-fold: expected map");
  let acc = init;
  for (const [k, v] of m.entries()) acc = fn(acc, k, v);
  return acc;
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

/** True when block `b` is tagged `cold` or `pwf-cold`, or is dominated inside the loop (below `h`) by such a block. */
/** @param {bigint} b @param {bigint} h @param {bigint} fuel */
function xaAirOptLoopLsrColdDomP(b, h, blocks, idom, fuel) {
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
/** @param {bigint} b @param {bigint} nb @param {bigint} i @param {bigint} ni */
function xaAirOptLoopLsrCspScan(blocks, b, nb, i, insts, ni) {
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
/** @returns {bigint} */
function xaAirOptLoopLsrRegBit(r) {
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
/** @param {bigint} m @returns {bigint} */
function xaAirOptLoopLsrRegsMask(rs, m) {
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
/** @param {bigint} m @param {bigint} acc @returns {bigint} */
function xaAirOptLoopLsrPop8(m, acc) {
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
/** @returns {bigint} */
function xaAirOptLoopLsrInstClobMask(ins, cspHere) {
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
/** @param {bigint} mask @param {bigint} i @param {bigint} ni @returns {bigint} */
function xaAirOptLoopLsrClob(bids, fn, blocks, csp, mask, i, insts, ni, cspHere) {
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
function xaAirOptLoopLsrGpTyP(ty) {
  return (al_eq(xaAirOptLicmRclass(ty), sym("gp")) || al_equal(ty, "b1"));
}

/** Number of GPR-occupying header parameters in `ps` (includes materialized `b1`; excludes FP and SIMD). */
/** @param {bigint} n @returns {bigint} */
function xaAirOptLoopLsrHdrGp(ps, n) {
  if ((ps === null)) {
    return n;
  } else {
    return xaAirOptLoopLsrHdrGp(tail(ps), (al_truthy(xaAirOptLoopLsrGpTyP(nth(1n, head(ps)))) ? al_wrap((n + 1n)) : n));
  }
}

/** Unwraps free copy/re-tag/refine aliases (`l.val.bits`, `l.fix.word`, `l.copy`, `h.refine`) up to 8 hops. */
/** @param {bigint} d */
function xaAirOptLoopLsrCanonVar(vn, fx_2, d) {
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
function xaAirOptLoopLsrRematP(ins) {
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
function xaAirOptLoopLsrSuccsOps(ops, blkidx, seen, acc) {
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
/** @param {bigint} i @param {readonly unknown[]} insts @param {bigint} ni */
function xaAirOptLoopLsrBlkSuccs(blk, blkidx, i, insts, ni, seen, acc) {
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
function xaAirOptLoopLsrAddUnseen(ss, wl, reach) {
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
/** @param {bigint} cap */
function xaAirOptLoopLsrReach(wl, blocks, blkidx, reach, succM, cap) {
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
function xaAirOptLoopLsrRevReach(rpo, reach, acc) {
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
function xaAirOptLoopLsrOpsUses(ops, defs, uses) {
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
/** @param {readonly unknown[]} insts @param {bigint} i @param {bigint} ni */
function xaAirOptLoopLsrBlkUd(insts, i, ni, uses, defs) {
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
function xaAirOptLoopLsrUdMap(rbids, blocks, acc) {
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
function xaAirOptLoopLsrSuccsIn(ss, lin, defs, acc) {
  if ((ss === null)) {
    return acc;
  } else {
    const li = (lin.get(head(ss)) ?? null);
    return xaAirOptLoopLsrSuccsIn(tail(ss), lin, defs, ((li === null) ? acc : xaAirOptLicmLvUnion(mapKeys(li), li, defs, acc)));
  }
}

/** One backward CFG liveness pass over `rbids`: `lin[b] = uses[b] U ((U_{s in succs[b]} lin[s]) \ defs[b])`. */
// local
function xaAirOptLoopLsrLivePass(rbids, udM, succM, lin, chg) {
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
/** @param {bigint} k @param {bigint} lim */
function xaAirOptLoopLsrLiveFix(rbids, udM, succM, lin, k, lim) {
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
/** @returns {bigint} */
function xaAirOptLoopLsrCountGp(ks, lp, fx_2, inv) {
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
/** @returns {bigint} */
function xaAirOptLoopLsrInvGp(lp, fx_2) {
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
function xaAirOptR4M4bPreLoop(fns, acc) {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    return xaAirOptR4M4bPreLoop(tail(fns), cons(xaAirM4bOptLFnPre(head(fns)), acc));
  }
}

/** Applies `xa-air-m4b-opt-l-fn-post-ro` to each function in `fns` (used by `xa-air-opt-ptw-order-dump`). */
// local
function xaAirOptR4M4bPostLoop(fns, roFns, acc) {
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
function xaAirOptPtwOrderDump(src) {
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
/** @param {bigint} i @param {bigint} n */
function xaAirNosb2ScanInsts(insts, i, n, sbM, cmpM) {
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
/** @param {bigint} b @param {bigint} nb */
function xaAirNosb2ScanBlks(blks, b, nb, sbM, cmpM) {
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
/** @param {bigint} i @param {bigint} n */
function xaAirNosb2RwInsts(insts, i, n, cmpM, acc, chg) {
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
function xaAirNosb2RwTerm(tm, cmpM) {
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
/** @param {bigint} b @param {bigint} nb */
function xaAirNosb2RwBlks(blks, b, nb, cmpM, acc, chg) {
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
function xaAirOptNoSb2Fn(fn) {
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
function xaAirOptNoSb2Fns(fns, acc) {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    return xaAirOptNoSb2Fns(tail(fns), cons(xaAirOptNoSb2Fn(head(fns)), acc));
  }
}

/** Public entry: fold unreachable `sandbox == 2` checks across a non-JIT, non-sandbox AIR-L module. */
function xaAirOptNoSb2Mod(lmod) {
  return xaAirMkMod(
    xaAirModName(lmod),
    xaAirModData(lmod),
    xaAirOptNoSb2Fns(xaAirModFuncs(lmod), null),
    xaAirModAttrs(lmod)
  );
}

/** O(nb) incoming-edge argument collector (`blk-name -> (arg-list ...)`), replacing O(nb^2) all-block scans in `m8` & `r11ss`. */
// local
function xaAirR5IncOps(ops, m) {
  if ((ops === null)) {
    return m;
  } else {
    const o = head(ops);
    const tg = xaAirVOpTag(o);
    if (al_eq(tg, sym("blk-ref"))) {
      const tnm = al_str(xaAirVOpArg1(o));
      return xaAirR5IncOps(tail(ops), mapPut(m, tnm, cons(xaAirVOpArg2(o), (m.get(tnm) ?? null))));
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirR5IncOps(cons(nth(2n, o), tail(ops)), m);
    } else {
      return xaAirR5IncOps(tail(ops), m);
    }
  }
}

/** @param {readonly unknown[]} blks @param {bigint} b @param {bigint} nb */
function xaAirR5CollectIncArgs(blks, b, nb, m) {
  if ((b >= nb)) {
    return m;
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blks, b));
    return xaAirR5CollectIncArgs(blks, al_wrap((b + 1n)), nb, ((tm === null) ? m : xaAirR5IncOps(xaAirTermArgs(tm), m)));
  }
}

/** Build `idom[b] -> ascending list of direct dom-tree children` in O(nb) for fast dominated-subtree walks. */
/** @param {bigint} b */
function xaAirR5DomChildren(b, idom, m) {
  if ((b <= 0n)) {
    return m;
  } else {
    const p = (idom.get(b) ?? null);
    return xaAirR5DomChildren(al_wrap((b - 1n)), idom, ((p === null) ? m : mapPut(m, p, cons(b, (m.get(p) ?? null)))));
  }
}

/** O(deg_in) check whether any predecessor of `b` in `preds-m` is non-cold (`not cold` and `not pwf-cold`). */
/** @param {readonly unknown[]} blks @returns {boolean} */
function xaAirR5HasHotPredM(blks, ps) {
  if ((ps === null)) {
    return null;
  } else {
    const at = xaAirBlkAttrs(al_vec_ref(blks, head(ps)));
    if (((!(al_truthy(xaAirVHasAttrP(at, "cold")))) && (!(al_truthy(xaAirVHasAttrP(at, "pwf-cold")))))) {
      return true;
    } else {
      return xaAirR5HasHotPredM(blks, tail(ps));
    }
  }
}

/** O(|m|) unordered `map-fold` collecting already-used `"ll<N>#"` prefixes from `blkidx` or `valtbl`. */
function xaAirR5LlUsedPfx(m, acc) {
  return al_map_fold(((u, k, _v) => {
    const s = (stringp(k) ? k : al_str(k));
    if (((al_len(s) >= 4n) && al_truthy(stringEqAt(s, 0n, "ll")))) {
      const p = stringFind(s, "#", 2n);
      if ((p >= 2n)) {
        return mapPut(u, al_sub(s, 0n, al_wrap((p + 1n))), true);
      } else {
        return u;
      }
    } else {
      return u;
    }
  }), acc, m);
}

/** O(nb) `jump`/`br`-only incoming edge collector: maps `bname -> 'bad` on self-edge or non-jump/br ref, else list of edge arg-lists. */
// local
function xaAirR5JbMarkBad(ops, m) {
  if ((ops === null)) {
    return m;
  } else {
    const o = head(ops);
    const tg = xaAirVOpTag(o);
    if (al_eq(tg, sym("blk-ref"))) {
      return xaAirR5JbMarkBad(tail(ops), mapPut(m, al_str(xaAirVOpArg1(o)), sym("bad")));
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirR5JbMarkBad(cons(nth(2n, o), tail(ops)), m);
    } else {
      return xaAirR5JbMarkBad(tail(ops), m);
    }
  }
}

// local
/** @param {string} bnm */
function xaAirR5JbAddRef(ref, bnm, m) {
  if ((!(al_eq(xaAirVOpTag(ref), sym("blk-ref"))))) {
    return m;
  } else {
    const tnm = al_str(xaAirVOpArg1(ref));
    if (al_equal(tnm, bnm)) {
      return mapPut(m, tnm, sym("bad"));
    } else if (al_eq((m.get(tnm) ?? null), sym("bad"))) {
      return m;
    } else {
      return mapPut(m, tnm, cons(xaAirVOpArg2(ref), (m.get(tnm) ?? null)));
    }
  }
}

/** @param {readonly unknown[]} blks @param {bigint} b @param {bigint} nb */
function xaAirR5CollectJbInc(blks, b, nb, m) {
  if ((b >= nb)) {
    return m;
  } else {
    const blk = al_vec_ref(blks, b);
    const tm = xaAirBlkTerm(blk);
    if ((tm === null)) {
      return xaAirR5CollectJbInc(blks, al_wrap((b + 1n)), nb, m);
    } else {
      const bnm = al_str(xaAirBlkName(blk));
      const top = al_str(xaAirTermOp(tm));
      const tas = xaAirTermArgs(tm);
      return xaAirR5CollectJbInc(blks, al_wrap((b + 1n)), nb, ((al_equal(top, "jump") && (xaListLen(tas) === 1n)) ? xaAirR5JbAddRef(nth(0n, tas), bnm, m) : ((al_equal(top, "br") && (xaListLen(tas) === 3n)) ? xaAirR5JbAddRef(nth(2n, tas), bnm, xaAirR5JbAddRef(nth(1n, tas), bnm, m)) : xaAirR5JbMarkBad(tas, m))));
    }
  }
}

/** True when any block in `blks[b..nb)` carries the `"loop-header"` attribute (shared R3/R5 fast guard). */
/** @param {readonly unknown[]} blks @param {bigint} b @param {bigint} nb @returns {boolean} */
function xaAirR5HasLhP(blks, b, nb) {
  if ((b >= nb)) {
    return null;
  } else if (al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(blks, b)), "loop-header"))) {
    return true;
  } else {
    return xaAirR5HasLhP(blks, al_wrap((b + 1n)), nb);
  }
}

/** Allocation-free tail-recursive check whether operand list `ops` references SSA variable `pnm`. */
/** @returns {boolean} */
function xaAirR5ubOpsHasVar(ops, pnm) {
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
/** @param {readonly unknown[]} iv @param {bigint} i @param {bigint} n @returns {boolean} */
function xaAirR5IvHasLenloadP(iv, i, n) {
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
/** @param {readonly unknown[]} blks @param {bigint} b @param {bigint} nb @returns {boolean} */
function xaAirR5HasLenloadP(blks, b, nb) {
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
/** @param {readonly unknown[]} iv @param {bigint} i @param {bigint} n @param {bigint} fl @returns {bigint} */
function xaAirR5ScanIv(iv, i, n, fl) {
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
/** @param {readonly unknown[]} blks @param {bigint} b @param {bigint} nb @param {bigint} fl @returns {bigint} */
function xaAirR5ScanFlags(blks, b, nb, fl) {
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
/** @param {readonly unknown[]} iv @param {bigint} i @param {bigint} n @returns {boolean} */
function xaAirR3dbIvOkP(iv, i, n, mode) {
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
function xaAirR3dbTargs(as, bi, wl) {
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
/** @param {readonly unknown[]} blocks @returns {boolean} */
function xaAirR3dbReachOkP(wl, seen, blocks, bi, mode) {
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
/** @param {readonly unknown[]} blocks @param {bigint} d @param {bigint} nb */
function xaAirR3dbScan(blocks, d, nb, bi, acc, chg) {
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

/**
 * Propagate `nn-m` exclusive upper bounds `0 <= v < C` into non-entry, non-handler, non-inst-target `i64` block
 * parameters `p` when EVERY incoming edge `pred -> b` passes either `p` itself (inductive self-copy), an immediate
 * in `[0, 67108863]`, or a var `v` proven `< C_e` on `pred -> b` (via `xa-air-r17sf-edge-ult-lim`), with >= 1 non-self edge.
 * Return `-1` on unproven or unrecognized edge, `-2` if all refs to `tbnm` in `ops` were self-copies, or `hi > 0`.
 * Starts with `best = -3` ("not yet seen") so any listed predecessor with no recognized ref to `tbnm` fails closed (`-1`).
 */
// local
/** @param {bigint} p @param {bigint} tb @param {string} tbnm @param {bigint} j @param {string} pnm @param {readonly unknown[]} blks @param {bigint} nb @returns {bigint} */
function xaAirR19nnEdgeLim(p, tb, tbnm, j, pnm, blks, bi, defM, m, idom, nb) {
  const tm = xaAirBlkTerm(al_vec_ref(blks, p));
  const tas = ((tm === null) ? null : xaAirTermArgs(tm));
  return xaAirR19nnOpsLim(tas, p, tb, tbnm, j, pnm, blks, bi, defM, m, idom, nb, -3n);
}

// local
/** @param {bigint} p @param {bigint} tb @param {string} tbnm @param {bigint} j @param {string} pnm @param {readonly unknown[]} blks @param {bigint} nb @param {bigint} best @returns {bigint} */
function xaAirR19nnOpsLim(ops, p, tb, tbnm, j, pnm, blks, bi, defM, m, idom, nb, best) {
  if ((ops === null)) {
    if ((best === -3n)) {
      return -1n;
    } else {
      return best;
    }
  } else {
    const a = head(ops);
    const tg = xaAirVOpTag(a);
    if ((al_eq(tg, sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(a)), tbnm))) {
      const as = xaAirVOpArg2(a);
      if ((!(j < xaListLen(as)))) {
        return -1n;
      } else {
        const op = nth(j, as);
        const ot = xaAirVOpTag(op);
        const el = ((al_eq(ot, sym("var")) && al_equal(xaAirVOpArg1(op), pnm)) ? -2n : ((al_eq(ot, sym("imm-i")) &&
          al_truthy(xaAirS3FixnumP(xaAirVOpArg1(op))) &&
          (xaAirVOpArg1(op) >= 0n) &&
          (xaAirVOpArg1(op) < 67108864n)) ? al_wrap((xaAirVOpArg1(op) + 1n)) : (al_eq(ot, sym("var")) ? xaAirR17sfEdgeUltLim(p, tb, xaAirVOpArg1(op), blks, bi, defM, m, idom, nb) : -1n)));
        if ((el === -1n)) {
          return -1n;
        } else if ((el === -2n)) {
          return xaAirR19nnOpsLim(tail(ops), p, tb, tbnm, j, pnm, blks, bi, defM, m, idom, nb, ((best === -3n) ? -2n : best));
        } else {
          return xaAirR19nnOpsLim(tail(ops), p, tb, tbnm, j, pnm, blks, bi, defM, m, idom, nb, ((el > best) ? el : best));
        }
      }
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirR19nnOpsLim(cons(nth(2n, a), tail(ops)), p, tb, tbnm, j, pnm, blks, bi, defM, m, idom, nb, best);
    } else {
      return xaAirR19nnOpsLim(tail(ops), p, tb, tbnm, j, pnm, blks, bi, defM, m, idom, nb, best);
    }
  }
}

// local
/** @param {bigint} tb @param {string} tbnm @param {bigint} j @param {string} pnm @param {readonly unknown[]} blks @param {bigint} nb @param {bigint} hi @returns {bigint} */
function xaAirR19nnPredsLim(ps, tb, tbnm, j, pnm, blks, bi, defM, m, idom, nb, hi) {
  if ((ps === null)) {
    return hi;
  } else {
    const el = xaAirR19nnEdgeLim(head(ps), tb, tbnm, j, pnm, blks, bi, defM, m, idom, nb);
    if ((el === -1n)) {
      return -1n;
    } else if ((el === -2n)) {
      return xaAirR19nnPredsLim(tail(ps), tb, tbnm, j, pnm, blks, bi, defM, m, idom, nb, hi);
    } else {
      return xaAirR19nnPredsLim(tail(ps), tb, tbnm, j, pnm, blks, bi, defM, m, idom, nb, ((el > hi) ? el : hi));
    }
  }
}

// local
/** @param {bigint} j @param {bigint} b @param {string} bnm @param {readonly unknown[]} blks @param {bigint} nb */
function xaAirR19nnPs(ps, j, b, bnm, preds, blks, bi, defM, idom, nb, m, chg) {
  if ((ps === null)) {
    return cons(m, chg);
  } else {
    const p = head(ps);
    const pnm = xaAirVParamName(p);
    const pty = al_str(xaAirVParamType(p));
    if (((!(al_equal(pty, "i64"))) || m.has(pnm))) {
      return xaAirR19nnPs(tail(ps), al_wrap((j + 1n)), b, bnm, preds, blks, bi, defM, idom, nb, m, chg);
    } else {
      const hl = xaAirR19nnPredsLim(preds, b, bnm, j, pnm, blks, bi, defM, m, idom, nb, -2n);
      if ((hl > 0n)) {
        return xaAirR19nnPs(tail(ps), al_wrap((j + 1n)), b, bnm, preds, blks, bi, defM, idom, nb, mapPut(m, pnm, cons(cons(b, hl), (m.get(pnm) ?? null))), true);
      } else {
        return xaAirR19nnPs(tail(ps), al_wrap((j + 1n)), b, bnm, preds, blks, bi, defM, idom, nb, m, chg);
      }
    }
  }
}

// local
/** @param {readonly unknown[]} blks @param {bigint} b @param {bigint} nb */
function xaAirR19nnBlks(blks, b, nb, bi, predsM, defM, idom, it, m, chg) {
  if ((b >= nb)) {
    return cons(m, chg);
  } else {
    const blk = al_vec_ref(blks, b);
    const bnm = al_str(xaAirBlkName(blk));
    const ps = xaAirBlkParams(blk);
    const pr = (predsM.get(b) ?? null);
    if (((b === 0n) ||
      (ps === null) ||
      (pr === null) ||
      it.has(bnm) ||
      al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")))) {
      return xaAirR19nnBlks(blks, al_wrap((b + 1n)), nb, bi, predsM, defM, idom, it, m, chg);
    } else {
      const r = xaAirR19nnPs(ps, 0n, b, bnm, pr, blks, bi, defM, idom, nb, m, chg);
      return xaAirR19nnBlks(blks, al_wrap((b + 1n)), nb, bi, predsM, defM, idom, it, head(r), tail(r));
    }
  }
}

/** @param {readonly unknown[]} blks @param {bigint} nb @param {bigint} rem */
function xaAirR19NnBparams(blks, nb, bi, predsM, defM, idom, m, rem) {
  if ((rem <= 0n)) {
    return m;
  } else {
    const it = xaAirDbpInstTgtsBlks(blks, 0n, nb, new Map());
    const r = xaAirR19nnBlks(blks, 1n, nb, bi, predsM, defM, idom, it, m, null);
    if (al_truthy(tail(r))) {
      return xaAirR19NnBparams(blks, nb, bi, predsM, defM, idom, head(r), al_wrap((rem - 1n)));
    } else {
      return head(r);
    }
  }
}

/** Public entry: drop duplicate BCE-free loop clones left behind when post-IPA dominator propagation clears the fallback loop. */
function xaAirOptR3DropDupBceFn(fn) {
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

// local
/** @param {bigint} s @param {bigint} n @returns {boolean} */
function xaAirR19sbU64GeP(s, n) {
  return (al_bool((n > 0n)) && (al_bool((s < 0n)) || al_bool((s >= n))));
}

/** Match `(l.eq v (i S))` or `(l.ne v (i S))` (either arg order) -> `(is-ne v-nm S)` or nil. */
// local
function xaAirR19sbMatchCmp(ins) {
  if (((ins === null) || (!(xaAirInstFacts(ins) === null)))) {
    return null;
  } else {
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    if (((al_equal(op, "l.eq") || al_equal(op, "l.ne")) && (xaListLen(as) === 2n))) {
      const a0 = nth(0n, as);
      const a1 = nth(1n, as);
      const ne = al_equal(op, "l.ne");
      if ((al_eq(xaAirVOpTag(a0), sym("var")) &&
        al_eq(xaAirVOpTag(a1), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(a1))))) {
        return [ne, xaAirVOpArg1(a0), xaAirVOpArg1(a1)];
      } else if ((al_eq(xaAirVOpTag(a1), sym("var")) &&
        al_eq(xaAirVOpTag(a0), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(a0))))) {
        return [ne, xaAirVOpArg1(a1), xaAirVOpArg1(a0)];
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Check whether all var args in `ops` are strictly defined in blocks dominating `hbid` (`db != hbid`). */
// local
/** @param {bigint} hbid @param {bigint} nb @returns {boolean} */
function xaAirR19sbOpsSdomP(ops, hbid, vt, idom, nb) {
  if ((ops === null)) {
    return true;
  } else {
    const op = head(ops);
    const tg = xaAirVOpTag(op);
    if ((!(al_eq(tg, sym("var"))))) {
      return xaAirR19sbOpsSdomP(tail(ops), hbid, vt, idom, nb);
    } else {
      const ve = (vt.get(xaAirVOpArg1(op)) ?? null);
      const db = ((ve === null) ? -1n : nth(3n, ve));
      if ((numberp(db) && (db >= 0n) && (!(db === hbid)) && al_truthy(xaAirR1DomP(db, hbid, idom, nb)))) {
        return xaAirR19sbOpsSdomP(tail(ops), hbid, vt, idom, nb);
      } else {
        return null;
      }
    }
  }
}

/** Find param index of `xnm` in `ps` (directly if `i64`, or via `l.val.bits p` if `val`!) -> `(pidx . is-val)` or nil. */
// local
/** @param {string} xnm @param {bigint} j */
function xaAirR19sbFindXp(ps, xnm, defM, j) {
  const ins = (defM.get(xnm) ?? null);
  const vbP = (
    al_bool((!(ins === null))) &&
    (
      al_equal(al_str(xaAirInstOp(ins)), "l.val.bits") &&
      (pairp(xaAirInstArgs(ins)) && al_eq(xaAirVOpTag(head(xaAirInstArgs(ins))), sym("var")))
    )
  );
  const tgt = (al_truthy(vbP) ? xaAirVOpArg1(head(xaAirInstArgs(ins))) : xnm);
  return xaAirR19sbPidxL(ps, tgt, vbP, j);
}

// local
/** @param {string} tgt @param {bigint} j */
function xaAirR19sbPidxL(ps, tgt, vbP, j) {
  if ((ps === null)) {
    return null;
  } else {
    const p = head(ps);
    if ((al_equal(xaAirVParamName(p), tgt) &&
      al_equal(al_str(xaAirVParamType(p)), (al_truthy(vbP) ? "val" : "i64")))) {
      return cons(j, vbP);
    } else {
      return xaAirR19sbPidxL(tail(ps), tgt, vbP, al_wrap((j + 1n)));
    }
  }
}

/**
 * Extract `i64` var compared against `S` corresponding to edge argument `a-op` (either `a-op` itself if `i64`,
 * or `w` if `a-op = (l.fix.word w)` with explicit `(attr tag0 t)` when `vb-p`!).
 */
// local
function xaAirR19sbEdgeVnm(aOp, vbP, defM) {
  if ((!(al_eq(xaAirVOpTag(aOp), sym("var"))))) {
    return null;
  } else {
    const vn = xaAirVOpArg1(aOp);
    if ((!al_truthy(vbP))) {
      return vn;
    } else {
      const ins = (defM.get(vn) ?? null);
      if (((!(ins === null)) &&
        al_truthy(xaAirOptR16FixwordTag0P(ins)) &&
        pairp(xaAirInstArgs(ins)) &&
        al_eq(xaAirVOpTag(head(xaAirInstArgs(ins))), sym("var")))) {
        return xaAirVOpArg1(head(xaAirInstArgs(ins)));
      } else {
        return null;
      }
    }
  }
}

/**
 * Inspect predecessor `pb` of `hnm` (multi-param header, checked arg at `pidx`):
 * return `('guard pb s e-ref h-ref)` or `('maybe pb a-op vnm)` or nil.
 */
// local
/** @param {bigint} pb @param {readonly unknown[]} blks @param {string} hnm @param {bigint} pidx @param {bigint} n */
function xaAirR19sbChkPred(pb, blks, hnm, pidx, vbP, n, defM) {
  const blk = al_vec_ref(blks, pb);
  const tm = xaAirBlkTerm(blk);
  const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
  const tas = ((tm === null) ? null : xaAirTermArgs(tm));
  if ((al_equal(top, "br") &&
    (xaListLen(tas) === 3n) &&
    (xaAirTermAttrs(tm) === null) &&
    al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")))) {
    const r1 = nth(1n, tas);
    const r2 = nth(2n, tas);
    const t1 = (al_eq(xaAirVOpTag(r1), sym("blk-ref")) ? al_str(xaAirVOpArg1(r1)) : "");
    const t2 = (al_eq(xaAirVOpTag(r2), sym("blk-ref")) ? al_str(xaAirVOpArg1(r2)) : "");
    const in1 = al_equal(t1, hnm);
    const in2 = al_equal(t2, hnm);
    if (((al_truthy(in1) && al_truthy(in2)) || ((!al_truthy(in1)) && (!al_truthy(in2))))) {
      return null;
    } else {
      const href = (al_truthy(in1) ? r1 : r2);
      const eref = (al_truthy(in1) ? r2 : r1);
      const has = xaAirVOpArg2(href);
      const a0 = ((pidx < xaListLen(has)) ? nth(pidx, has) : null);
      const vnm = ((a0 === null) ? null : xaAirR19sbEdgeVnm(a0, vbP, defM));
      const cm = xaAirR19sbMatchCmp((defM.get(xaAirVOpArg1(nth(0n, tas))) ?? null));
      if (((!(vnm === null)) &&
        (!(cm === null)) &&
        al_equal(nth(1n, cm), vnm) &&
        al_eq(nth(0n, cm), in1) &&
        al_truthy(xaAirR19sbU64GeP(nth(2n, cm), n)))) {
        return [sym("guard"), pb, nth(2n, cm), eref, href];
      } else if ((!(a0 === null))) {
        return [sym("maybe"), pb, a0, vnm];
      } else {
        return null;
      }
    }
  } else if ((al_equal(top, "jump") &&
    (xaListLen(tas) === 1n) &&
    (xaAirTermAttrs(tm) === null) &&
    al_eq(xaAirVOpTag(head(tas)), sym("blk-ref")) &&
    al_equal(al_str(xaAirVOpArg1(head(tas))), hnm))) {
    const has = xaAirVOpArg2(head(tas));
    if ((pidx < xaListLen(has))) {
      const a0 = nth(pidx, has);
      return [sym("maybe"), pb, a0, xaAirR19sbEdgeVnm(a0, vbP, defM)];
    } else {
      return null;
    }
  } else {
    return null;
  }
}

// local
/** @param {readonly unknown[]} blks @param {string} hnm @param {bigint} pidx @param {bigint} n */
function xaAirR19sbAllPreds(ps, blks, hnm, pidx, vbP, n, defM, sCur, eCur, gs, ms) {
  if ((ps === null)) {
    if (((gs === null) || (eCur === null))) {
      return null;
    } else {
      return [sCur, eCur, gs, ms];
    }
  } else {
    const r = xaAirR19sbChkPred(head(ps), blks, hnm, pidx, vbP, n, defM);
    if ((r === null)) {
      return null;
    } else if (al_eq(head(r), sym("guard"))) {
      const sv = nth(2n, r);
      const er = nth(3n, r);
      if (((eCur === null) || ((sv === sCur) && al_equal(er, eCur)))) {
        return xaAirR19sbAllPreds(tail(ps), blks, hnm, pidx, vbP, n, defM, sv, er, cons(r, gs), ms);
      } else {
        return null;
      }
    } else {
      return xaAirR19sbAllPreds(tail(ps), blks, hnm, pidx, vbP, n, defM, sCur, eCur, gs, cons(r, ms));
    }
  }
}

/** Verify every non-sentinel-guarded predecessor's argument `a0` / `vnm` provably satisfies `!= s`. */
// local
/** @param {bigint} s @param {bigint} nb @returns {boolean} */
function xaAirR19sbMaybesOkP(ms, s, nnM, idom, nb) {
  if ((ms === null)) {
    return true;
  } else {
    const m = head(ms);
    const pb = nth(1n, m);
    const a0 = nth(2n, m);
    const vnm = nth(3n, m);
    const tg = xaAirVOpTag(a0);
    if ((al_eq(tg, sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(a0))) &&
      (!(xaAirVOpArg1(a0) === s)))) {
      return xaAirR19sbMaybesOkP(tail(ms), s, nnM, idom, nb);
    } else if ((!(vnm === null))) {
      const du = xaAirR17sfDomUb((nnM.get(vnm) ?? null), pb, idom, nb, -1n);
      if (((du >= 0n) && ((s < 0n) || (s > du)))) {
        return xaAirR19sbMaybesOkP(tail(ms), s, nnM, idom, nb);
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

// local
/** @param {readonly unknown[]} blks */
function xaAirR19sbApplyGuards(gs, blks, edits) {
  if ((gs === null)) {
    return edits;
  } else {
    const g = head(gs);
    const pb = nth(1n, g);
    const href = nth(4n, g);
    const blk = al_vec_ref(blks, pb);
    const tm = xaAirBlkTerm(blk);
    return xaAirR19sbApplyGuards(tail(gs), blks, mapPut(edits, pb, xaAirMkBlk(
      pb,
      xaAirBlkName(blk),
      xaAirBlkParams(blk),
      xaAirBlkInsts(blk),
      xaAirMkTerm("jump", [href], xaAirTermSrc(tm), null),
      xaAirBlkAttrs(blk)
    )));
  }
}

/**
 * True when NO sentinel-guarded predecessor `pb` in `gs` loses dominance over exit block `ebid` when edges
 * move to `b -> CheckSent -> ebid` (if `pb` already dominates `b`, it still dominates `ebid` through `b`!).
 */
// local
/** @param {bigint} b @param {bigint} ebid @param {bigint} nb @returns {boolean} */
function xaAirR19sbNoGdomP(gs, b, ebid, idom, nb) {
  if ((gs === null)) {
    return true;
  } else {
    const pb = nth(1n, head(gs));
    if ((al_truthy(xaAirR1DomP(pb, ebid, idom, nb)) && (!(al_truthy(xaAirR1DomP(pb, b, idom, nb)))))) {
      return null;
    } else {
      return xaAirR19sbNoGdomP(tail(gs), b, ebid, idom, nb);
    }
  }
}

/**
 * True when `H`'s parameter facts remain sound once sentinel `v == S` enters `H` (forbids facts on `ps[pidx]`
 * other than `fix` for `vb-p`, and forbids `(range ...)` facts on any other parameter of `H`).
 */
// local
/** @param {bigint} j @param {bigint} pidx @returns {boolean} */
function xaAirR19sbPsSafeP(ps, j, pidx, vbP) {
  if ((ps === null)) {
    return true;
  } else {
    const fs = xaAirVParamFacts(head(ps));
    if (al_truthy((
      (j === pidx)
        ? (
          (fs === null)
            ? true
            : (al_truthy(vbP) ? (al_bool((tail(fs) === null)) && al_equal(al_str(head(fs)), "fix")) : null)
        )
        : al_bool((!(al_truthy(xaAirVHasFactP(fs, "range")))))
    ))) {
      return xaAirR19sbPsSafeP(tail(ps), al_wrap((j + 1n)), pidx, vbP);
    } else {
      return null;
    }
  }
}

/** Try sentinel-fused BCE on non-entry multi-pred block `b > 0` (`block 0` receives external caller args!). */
// local
/** @param {bigint} b @param {readonly unknown[]} blks @param {bigint} nb @param {bigint} seq */
function xaAirR19sbTryHdr(b, blks, nb, predsM, vt, bi, defM, nnM, idom, it, seq) {
  const blk = al_vec_ref(blks, b);
  const at = xaAirBlkAttrs(blk);
  const ps = xaAirBlkParams(blk);
  const iv = xaAirBlkInsts(blk);
  const k = al_len(iv);
  const tm = xaAirBlkTerm(blk);
  const hnm = al_str(xaAirBlkName(blk));
  const pr = (predsM.get(b) ?? null);
  if ((!((b > 0n) &&
    (!(al_truthy(xaAirVHasAttrP(at, "handler")))) &&
    (!it.has(hnm)) &&
    pairp(ps) &&
    pairp(pr) &&
    pairp(tail(pr)) &&
    (k >= 1n) &&
    (k <= 8n) &&
    al_truthy(xaAirR19sbPurePreP(iv, 0n, al_wrap((k - 1n)))) &&
    (!(tm === null)) &&
    al_equal(al_str(xaAirTermOp(tm)), "br") &&
    (xaAirTermAttrs(tm) === null) &&
    (xaListLen(xaAirTermArgs(tm)) === 3n)))) {
    return null;
  } else {
    const ins = al_vec_ref(iv, al_wrap((k - 1n)));
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    const tas = xaAirTermArgs(tm);
    const cOp = nth(0n, tas);
    const tRef = nth(1n, tas);
    const fRef = nth(2n, tas);
    if ((!(al_equal(op, "l.ult") &&
      (xaListLen(as) === 2n) &&
      pairp(ds) &&
      (tail(ds) === null) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))) &&
      (xaAirVOpArg1(nth(1n, as)) > 0n) &&
      al_eq(xaAirVOpTag(cOp), sym("var")) &&
      al_equal(xaAirVOpArg1(cOp), xaAirVDstName(head(ds))) &&
      al_eq(xaAirVOpTag(fRef), sym("blk-ref"))))) {
      return null;
    } else {
      const xnm = xaAirVOpArg1(nth(0n, as));
      const xp = xaAirR19sbFindXp(ps, xnm, defM, 0n);
      if ((xp === null)) {
        return null;
      } else {
        const pidx = head(xp);
        const vbP = tail(xp);
        const n = xaAirVOpArg1(nth(1n, as));
        const ar = xaAirR19sbAllPreds(pr, blks, hnm, pidx, vbP, n, defM, 0n, null, null, null);
        const ebid = (
          ((!(ar === null)) && al_eq(xaAirVOpTag(nth(1n, ar)), sym("blk-ref")))
            ? (bi.get(al_str(xaAirVOpArg1(nth(1n, ar)))) ?? null)
            : null
        );
        if (((ar === null) ||
          (ebid === null) ||
          (!(al_truthy(xaAirR19sbPsSafeP(ps, 0n, pidx, vbP)))) ||
          (!(al_truthy(xaAirR19sbNoGdomP(nth(2n, ar), b, ebid, idom, nb)))) ||
          (!(al_truthy(xaAirR19sbMaybesOkP(nth(3n, ar), nth(0n, ar), nnM, idom, nb)))) ||
          (!(al_truthy(xaAirR19sbOpsSdomP(xaAirVOpArg2(nth(1n, ar)), b, vt, idom, nb)))))) {
          return null;
        } else {
          const sv = nth(0n, ar);
          const eref = nth(1n, ar);
          const gs = nth(2n, ar);
          const csBnm = ("_r19sb_chk_" + al_str(seq));
          const csVnm = ("_r19sb_eq_" + al_str(seq));
          if ((vt.has(csVnm) || bi.has(csBnm))) {
            return null;
          } else {
            const csBlk = xaAirMkBlk(
              -1n,
              csBnm,
              null,
              [
                xaAirMkInst(
                  [[csVnm, "b1"]],
                  "l.eq",
                  [[sym("var"), xnm], [sym("imm-i"), sv]],
                  null,
                  xaAirInstSrc(ins),
                  null
                )
              ],
              xaAirMkTerm("br", [[sym("var"), csVnm], eref, fRef], xaAirTermSrc(tm), null),
              ["cold"]
            );
            const nhBlk = xaAirMkBlk(
              b,
              hnm,
              ps,
              iv,
              xaAirMkTerm("br", [cOp, tRef, [sym("blk-ref"), csBnm, null]], xaAirTermSrc(tm), null),
              at
            );
            const ed0 = xaAirR19sbApplyGuards(gs, blks, mapPut(new Map(), b, nhBlk));
            return cons(ed0, csBlk);
          }
        }
      }
    }
  }
}

// local
/** @param {readonly unknown[]} iv @param {bigint} i @param {bigint} n @returns {boolean} */
function xaAirR19sbPurePreP(iv, i, n) {
  if ((i >= n)) {
    return true;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const ds = xaAirInstDsts(ins);
    if ((pairp(ds) &&
      (tail(ds) === null) &&
      (xaAirInstFacts(ins) === null) &&
      (al_equal(op, "l.add") ||
        al_equal(op, "l.sub") ||
        al_equal(op, "l.shl") ||
        al_equal(op, "l.sar") ||
        al_equal(op, "l.shr") ||
        al_equal(op, "l.and") ||
        al_equal(op, "l.or") ||
        al_equal(op, "l.xor") ||
        al_equal(op, "l.val.bits") ||
        al_equal(op, "l.fix.word") ||
        al_equal(op, "h.const")))) {
      return xaAirR19sbPurePreP(iv, al_wrap((i + 1n)), n);
    } else {
      return null;
    }
  }
}

/**
 * Sound return-fact coverage for leaf-loop inlining: if `cfn` is proven header-safe / non-resizing (`allow-fbip-p = t`)
 * and a `ret` returns param 0 (`p0nm`), its inlined result IS caller's `arg0` with unmodified `(kind K)` & `(len-is N)`!
 */
// local
function xaAirR19llLkFacts(fs, acc) {
  if ((fs === null)) {
    return acc;
  } else {
    const f = head(fs);
    return xaAirR19llLkFacts(tail(fs), (
      (pairp(f) && (al_equal(al_str(head(f)), "kind") || al_equal(al_str(head(f)), "len-is")))
        ? cons(f, acc)
        : acc
    ));
  }
}

// local
/** @param {readonly unknown[]} cblks @param {bigint} b @param {bigint} nb @param {string} p0nm @returns {boolean} */
function xaAirR19llRetsLoop(cblks, b, nb, cvaltbl, p0nm, a0Lk, needFacts) {
  if ((b >= nb)) {
    return true;
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(cblks, b));
    if (((!(tm === null)) && al_equal(xaAirOptLicmOpstr(xaAirTermOp(tm)), "ret"))) {
      const rv = head(xaAirTermArgs(tm));
      const hf0 = xaAirOptLlArgFacts(rv, cvaltbl, cblks);
      const hf = (
        (pairp(a0Lk) && al_eq(xaAirVOpTag(rv), sym("var")) && al_equal(xaAirVOpArg1(rv), p0nm))
          ? xaAppendFast(a0Lk, hf0)
          : hf0
      );
      if (al_truthy(xaAirOptLlFactsCoverP(needFacts, hf))) {
        return xaAirR19llRetsLoop(cblks, al_wrap((b + 1n)), nb, cvaltbl, p0nm, a0Lk, needFacts);
      } else {
        return null;
      }
    } else {
      return xaAirR19llRetsLoop(cblks, al_wrap((b + 1n)), nb, cvaltbl, p0nm, a0Lk, needFacts);
    }
  }
}

/** True when every incoming edge to callee block 0 passes param 0 (`p0nm`) unchanged. */
// local
/** @param {string} p0nm @returns {boolean} */
function xaAirR19llP0EdgesSelfP(eds, p0nm) {
  if ((eds === null)) {
    return true;
  } else {
    const op = tail(head(eds));
    if ((al_eq(xaAirVOpTag(op), sym("var")) && al_equal(xaAirVOpArg1(op), p0nm))) {
      return xaAirR19llP0EdgesSelfP(tail(eds), p0nm);
    } else {
      return null;
    }
  }
}

/** @param {readonly unknown[]} cblks @returns {boolean} */
function xaAirR19llRetsCoverP(cfn, cblks, cargs, callerVt, callerBlks, needFacts) {
  if ((needFacts === null)) {
    return true;
  } else {
    const cnb = al_len(cblks);
    const cps = xaAirFnParams(cfn);
    const p0nm = (pairp(cps) ? xaAirVParamName(head(cps)) : "");
    const a0Lk = (
      (pairp(cargs) &&
        (al_len(p0nm) > 0n) &&
        al_truthy(xaAirR19llP0EdgesSelfP(xaAirUivInEdges(cblks, 0n, cnb, al_str(xaAirBlkName(al_vec_ref(cblks, 0n))), 0n, null), p0nm)) &&
        al_truthy(xaAirR18lpHdrSafePEx(cfn, cblks, cnb, new Map(), true)))
        ? xaAirR19llLkFacts(xaAirOptLlArgFacts(head(cargs), callerVt, callerBlks), null)
        : null
    );
    return xaAirR19llRetsLoop(cblks, 0n, cnb, xaAirFnValtbl(cfn), p0nm, a0Lk, needFacts);
  }
}

/** True when no block reachable from `tbid` (without passing through `bid`) references any param name in `bp-m`. */
// local
/** @param {bigint} tbid @param {bigint} bid @param {readonly unknown[]} blks @returns {boolean} */
function xaAirR19sbTbidNoBpsP(tbid, bid, blks, bi, bpM) {
  return xaAirR19sbBfsNobp([tbid], bid, blks, bi, bpM, new Map());
}

// local
/** @param {bigint} bid @param {readonly unknown[]} blks @returns {boolean} */
function xaAirR19sbBfsNobp(wl, bid, blks, bi, bpM, seen) {
  if ((wl === null)) {
    return true;
  } else {
    const cur = head(wl);
    if (((cur === bid) || seen.has(cur))) {
      return xaAirR19sbBfsNobp(tail(wl), bid, blks, bi, bpM, seen);
    } else {
      const blk = al_vec_ref(blks, cur);
      const iv = xaAirBlkInsts(blk);
      const tm = xaAirBlkTerm(blk);
      if ((al_truthy(xaAirR19veIvNoForbP(iv, 0n, al_len(iv), bpM)) &&
        ((tm === null) || al_truthy(xaAirR19veOpsNoForbP(xaAirTermArgs(tm), bpM))))) {
        return xaAirR19sbBfsNobp(((tm === null) ? tail(wl) : xaAirR3dbTargs(xaAirTermArgs(tm), bi, tail(wl))), bid, blks, bi, bpM, mapPut(seen, cur, true));
      } else {
        return null;
      }
    }
  }
}

/** Build `bps[i] -> bargs[i]` substitution map when lengths match, else nil. */
// local
function xaAirR19sbBpSm(bps, bargs, sm) {
  if (((bps === null) && (bargs === null))) {
    return sm;
  } else if (((bps === null) || (bargs === null))) {
    return null;
  } else {
    return xaAirR19sbBpSm(tail(bps), tail(bargs), mapPut(sm, xaAirVParamName(head(bps)), head(bargs)));
  }
}

/**
 * Header-first sentinel-fused BCE: `H` checks `(l.eq x (i S)) -> br c E (B bargs...)` (or `l.ne -> B E`),
 * and `B` (0 or more params, pure ALU prefix + last inst `(l.ult x (i N))`) checks `(l.ult x (i N)) -> br u Body Slow`
 * with `N > 0 && (S < 0 || S >= N)`.
 * - If `B` has 0 params and 1 pred (`H`): moves `B`'s prefix + `l.ult` into `H`, moves `l.eq` into cold `B`.
 * - Otherwise (`bk == 1`, `B` does NOT dominate `Body` when `B` has params so `Body` cannot directly reference
 *   `B`'s params!): clones `l.ult` into `H` -> `br cu Body[bps->bargs] CheckSent`, where cold `CheckSent` does
 *   `(l.eq x (i S)) -> br c E (B bargs...)` (preserving `B` & `Slow` dominance 100%!).
 */
// local
/** @param {bigint} b @param {readonly unknown[]} blks @param {bigint} nb @param {bigint} seq */
function xaAirR19sbTryHfirst(b, blks, nb, predsM, vt, bi, ucM, idom, it, seq) {
  const blk = al_vec_ref(blks, b);
  const at = xaAirBlkAttrs(blk);
  const iv = xaAirBlkInsts(blk);
  const k = al_len(iv);
  const tm = xaAirBlkTerm(blk);
  const hnm = al_str(xaAirBlkName(blk));
  if ((!(al_truthy(xaAirVHasAttrP(at, "loop-header")) &&
    (!(al_truthy(xaAirVHasAttrP(at, "handler")))) &&
    (!it.has(hnm)) &&
    (k >= 1n) &&
    (!(tm === null)) &&
    al_equal(al_str(xaAirTermOp(tm)), "br") &&
    (xaAirTermAttrs(tm) === null) &&
    (xaListLen(xaAirTermArgs(tm)) === 3n)))) {
    return null;
  } else {
    const ci = al_vec_ref(iv, al_wrap((k - 1n)));
    const cds = xaAirInstDsts(ci);
    const cm = xaAirR19sbMatchCmp(ci);
    const tas = xaAirTermArgs(tm);
    const cdnm = ((pairp(cds) && (tail(cds) === null)) ? xaAirVDstName(head(cds)) : "");
    if ((!((!(cm === null)) &&
      (al_len(cdnm) > 0n) &&
      al_equal((ucM.get(cdnm) ?? null), 1n) &&
      al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, tas)), cdnm)))) {
      return null;
    } else {
      const isNe = nth(0n, cm);
      const xnm = nth(1n, cm);
      const sv = nth(2n, cm);
      const eref = (al_truthy(isNe) ? nth(2n, tas) : nth(1n, tas));
      const bref = (al_truthy(isNe) ? nth(1n, tas) : nth(2n, tas));
      const bnm = (al_eq(xaAirVOpTag(bref), sym("blk-ref")) ? al_str(xaAirVOpArg1(bref)) : "");
      const bargs = (al_eq(xaAirVOpTag(bref), sym("blk-ref")) ? xaAirVOpArg2(bref) : null);
      const bid = ((al_len(bnm) > 0n) ? (bi.get(bnm) ?? null) : null);
      if (((bid === null) ||
        (bid === b) ||
        it.has(bnm) ||
        (al_eq(xaAirVOpTag(eref), sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(eref)), bnm)))) {
        return null;
      } else {
        const bblk = al_vec_ref(blks, bid);
        const bat = xaAirBlkAttrs(bblk);
        const bps = xaAirBlkParams(bblk);
        const biv = xaAirBlkInsts(bblk);
        const bk = al_len(biv);
        const btm = xaAirBlkTerm(bblk);
        const onePred = (
          al_bool((bps === null)) &&
          (
            al_bool((xaListLen((predsM.get(bid) ?? null)) === 1n)) &&
            al_bool((!(al_truthy(xaAirVHasAttrP(bat, "loop-header")))))
          )
        );
        const bpSm = ((bps === null) ? new Map() : xaAirR19sbBpSm(bps, bargs, new Map()));
        if ((!((!(bpSm === null)) &&
          (!(al_truthy(xaAirVHasAttrP(bat, "handler")))) &&
          (bk >= 1n) &&
          (bk <= 8n) &&
          (al_truthy(onePred) || (bk === 1n)) &&
          al_truthy(xaAirR19sbPurePreP(biv, 0n, al_wrap((bk - 1n)))) &&
          (!(btm === null)) &&
          al_equal(al_str(xaAirTermOp(btm)), "br") &&
          (xaAirTermAttrs(btm) === null) &&
          (xaListLen(xaAirTermArgs(btm)) === 3n)))) {
          return null;
        } else {
          const ui = al_vec_ref(biv, al_wrap((bk - 1n)));
          const uas = xaAirInstArgs(ui);
          const uds = xaAirInstDsts(ui);
          const btas = xaAirTermArgs(btm);
          const tref0 = nth(1n, btas);
          const tbid = (
            al_eq(xaAirVOpTag(tref0), sym("blk-ref"))
              ? (bi.get(al_str(xaAirVOpArg1(tref0))) ?? null)
              : null
          );
          const udnm = ((pairp(uds) && (tail(uds) === null)) ? xaAirVDstName(head(uds)) : "");
          if ((!(al_equal(al_str(xaAirInstOp(ui)), "l.ult") &&
            (xaListLen(uas) === 2n) &&
            (al_len(udnm) > 0n) &&
            al_equal((ucM.get(udnm) ?? null), 1n) &&
            al_eq(xaAirVOpTag(nth(0n, uas)), sym("var")) &&
            al_equal(xaAirVOpArg1(nth(0n, uas)), xnm) &&
            al_eq(xaAirVOpTag(nth(1n, uas)), sym("imm-i")) &&
            al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, uas)))) &&
            al_truthy(xaAirR19sbU64GeP(sv, xaAirVOpArg1(nth(1n, uas)))) &&
            al_eq(xaAirVOpTag(nth(0n, btas)), sym("var")) &&
            al_equal(xaAirVOpArg1(nth(0n, btas)), udnm) &&
            (!(tbid === null)) &&
            (!(tbid === bid)) &&
            ((bps === null) ||
              ((!((xaAirR18alPnames(bps, new Map())).has(xnm))) &&
                ((!(al_truthy(xaAirR1DomP(bid, tbid, idom, nb)))) ||
                  al_truthy(xaAirR19sbTbidNoBpsP(tbid, bid, blks, bi, xaAirR18alPnames(bps, new Map()))))))))) {
            return null;
          } else if (al_truthy(onePred)) {
            const hivPre = xaAirOptLlVecSlice(iv, 0n, al_wrap((k - 1n)), null);
            const nhIv = xaAirOptLicmVecAppend(hivPre, 0n, al_len(hivPre), xaAirVecToList(biv, 0n, bk, null), null);
            const nhBlk = xaAirMkBlk(
              b,
              hnm,
              xaAirBlkParams(blk),
              nhIv,
              xaAirMkTerm("br", [nth(0n, btas), tref0, [sym("blk-ref"), bnm, null]], xaAirTermSrc(tm), null),
              at
            );
            const nbAt = (al_truthy(xaAirVHasAttrP(bat, "cold")) ? bat : cons("cold", bat));
            const nbBlk = xaAirMkBlk(
              bid,
              bnm,
              null,
              [ci],
              xaAirMkTerm(
                "br",
                [nth(0n, tas), (al_truthy(isNe) ? nth(2n, btas) : eref), (al_truthy(isNe) ? eref : nth(2n, btas))],
                xaAirTermSrc(btm),
                null
              ),
              nbAt
            );
            return cons(mapPut(mapPut(new Map(), b, nhBlk), bid, nbBlk), null);
          } else {
            const csBnm = ("_r19sb_hf_" + al_str(seq));
            const cuVnm = ("_r19sb_hu_" + al_str(seq));
            const tref1 = (
              (bps === null)
                ? tref0
                : [sym("blk-ref"), xaAirVOpArg1(tref0), xaAirOptSubstOps(xaAirVOpArg2(tref0), bpSm, null)]
            );
            const fTgt = ((bps === null) ? nth(2n, btas) : bref);
            if ((vt.has(cuVnm) || bi.has(csBnm))) {
              return null;
            } else {
              const nui = xaAirMkInst([[cuVnm, "b1"]], "l.ult", uas, null, xaAirInstSrc(ui), null);
              const hivPre = xaAirOptLlVecSlice(iv, 0n, al_wrap((k - 1n)), null);
              const nhIv = xaAirOptLicmVecAppend(hivPre, 0n, al_len(hivPre), [nui], null);
              const nhBlk = xaAirMkBlk(
                b,
                hnm,
                xaAirBlkParams(blk),
                nhIv,
                xaAirMkTerm(
                  "br",
                  [[sym("var"), cuVnm], tref1, [sym("blk-ref"), csBnm, null]],
                  xaAirTermSrc(tm),
                  null
                ),
                at
              );
              const csBlk = xaAirMkBlk(
                -1n,
                csBnm,
                null,
                [ci],
                xaAirMkTerm(
                  "br",
                  [nth(0n, tas), (al_truthy(isNe) ? fTgt : eref), (al_truthy(isNe) ? eref : fTgt)],
                  xaAirTermSrc(btm),
                  null
                ),
                ["cold"]
              );
              return cons(mapPut(new Map(), b, nhBlk), csBlk);
            }
          }
        }
      }
    }
  }
}

// local
/** @param {readonly unknown[]} v @param {bigint} i @param {bigint} n */
function xaAirVecToList(v, i, n, acc) {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    return xaAirVecToList(v, al_wrap((i + 1n)), n, cons(al_vec_ref(v, i), acc));
  }
}

// local
/** @param {readonly unknown[]} blks @param {bigint} b @param {bigint} nb @param {bigint} seq */
function xaAirR19sbScan(blks, b, nb, predsM, vt, bi, ucM, defM, nnM, idom, it, seq) {
  if ((b >= nb)) {
    return null;
  } else {
    const h0 = xaAirR19sbTryHfirst(b, blks, nb, predsM, vt, bi, ucM, idom, it, seq);
    const hit = (
      (!(h0 === null))
        ? h0
        : xaAirR19sbTryHdr(b, blks, nb, predsM, vt, bi, defM, nnM, idom, it, seq)
    );
    if ((!(hit === null))) {
      return hit;
    } else {
      return xaAirR19sbScan(blks, al_wrap((b + 1n)), nb, predsM, vt, bi, ucM, defM, nnM, idom, it, al_wrap((seq + 1n)));
    }
  }
}

// local
/** @param {bigint} rem */
function xaAirR19sbRounds(fn, rem) {
  if ((rem <= 0n)) {
    return fn;
  } else {
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    const vt = xaAirFnValtbl(fn);
    const bi = xaAirFnBlkidx(fn);
    const pri = xaAirOptBlksPri(blks, bi);
    const predsM = nth(0n, pri);
    const rpo = nth(1n, pri);
    const idom = nth(2n, pri);
    if ((!(xaListLen(rpo) === nb))) {
      return fn;
    } else {
      const defM = nth(0n, xaAirR1ScanBlks(blks, 0n, nb, new Map(), new Map(), new Map(), new Map()));
      const ucM = xaAirOptCountUsesBlks(blks, 0n, nb, new Map());
      const nn0 = xaAirR17sfScanNn(blks, 0n, nb, bi, predsM, defM, xaAirR17sfParamNn(xaAirFnParams(fn), new Map()));
      const nnM = xaAirR17sfScanNnJoins(blks, 0n, nb, bi, predsM, defM, idom, nn0);
      const it = xaAirDbpInstTgtsBlks(blks, 0n, nb, new Map());
      const hit = xaAirR19sbScan(blks, 0n, nb, predsM, vt, bi, ucM, defM, nnM, idom, it, 0n);
      if ((hit === null)) {
        return fn;
      } else {
        const bv1 = xaAirR2ApplyEdits(blks, 0n, nb, head(hit), null);
        const bv2 = ((tail(hit) === null) ? bv1 : xaAirOptLicmVecAppend(bv1, 0n, al_len(bv1), [tail(hit)], null));
        const nf = xaAirOptLCfgDce(xaAirOptRebuildFn(fn, bv2));
        if (al_truthy(xaAirOptLoopFnOkP(nf))) {
          return xaAirR19sbRounds(nf, al_wrap((rem - 1n)));
        } else {
          return fn;
        }
      }
    }
  }
}

function xaAirOptR19SentinelBceFn(fn) {
  if (((!al_truthy(xaAirOptLoopEnabledP(fn))) ||
    al_truthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "opt-size")) ||
    al_truthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "wproof-body")))) {
    return fn;
  } else {
    return xaAirR19sbRounds(fn, 4n);
  }
}

// local
/** @param {string} op @returns {boolean} */
function xaAirR19veSeedOpP(op) {
  return (
    al_equal(op, "l.sar") ||
    (
      al_equal(op, "l.shl") ||
      (
        al_equal(op, "l.add") ||
        (
          al_equal(op, "l.sub") ||
          (
            al_equal(op, "l.mul") ||
            (
              al_equal(op, "l.cvt.f64.i64") ||
              (
                al_equal(op, "l.fadd") ||
                (
                  al_equal(op, "l.fsub") ||
                  (
                    al_equal(op, "l.fmul") ||
                    (
                      al_equal(op, "l.fdiv") ||
                      (al_equal(op, "l.bitcast") || (al_equal(op, "h.const") || al_equal(op, "l.val.bits")))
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
/** @param {string} op @returns {boolean} */
function xaAirR19veInOpP(op) {
  return (
    al_equal(op, "l.fadd") ||
    (al_equal(op, "l.fsub") || (al_equal(op, "l.fmul") || al_equal(op, "l.bitcast")))
  );
}

// local
/** @param {string} op @returns {boolean} */
function xaAirR19vePostOpP(op) {
  return (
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
              al_equal(op, "l.shl") ||
              (
                al_equal(op, "l.sar") ||
                (
                  al_equal(op, "l.shr") ||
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
                                  (al_equal(op, "l.ge") || (al_equal(op, "l.select") || al_equal(op, "h.const")))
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
/** @param {readonly unknown[]} iv @param {bigint} i @param {bigint} n @returns {boolean} */
function xaAirR19veIvOkP(iv, i, n, kind) {
  if ((i >= n)) {
    return true;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const ds = xaAirInstDsts(ins);
    if ((pairp(ds) &&
      (tail(ds) === null) &&
      al_truthy((al_eq(kind, sym("seed")) ? xaAirR19veSeedOpP(op) : (al_eq(kind, sym("in")) ? (al_truthy(xaAirR19veInOpP(op)) ? al_equal(al_str(xaAirVDstType(head(ds))), "f64") : null) : xaAirR19vePostOpP(op)))))) {
      return xaAirR19veIvOkP(iv, al_wrap((i + 1n)), n, kind);
    } else {
      return null;
    }
  }
}

// local
function xaAirR19veBlkDefset(blk, m) {
  const m1 = xaAirR18alPnames(xaAirBlkParams(blk), m);
  const iv = xaAirBlkInsts(blk);
  return xaAirR19veIvDefset(iv, 0n, al_len(iv), m1);
}

// local
/** @param {readonly unknown[]} iv @param {bigint} i @param {bigint} n */
function xaAirR19veIvDefset(iv, i, n, m) {
  if ((i >= n)) {
    return m;
  } else {
    const ds = xaAirInstDsts(al_vec_ref(iv, i));
    return xaAirR19veIvDefset(iv, al_wrap((i + 1n)), n, (pairp(ds) ? mapPut(m, xaAirVDstName(head(ds)), true) : m));
  }
}

/** Match constant-exit block (`lim_exit` or `esc_exit`): returns `(const-inst . arg-op)` or nil. */
// local
/** @param {string} postNm */
function xaAirR19veConstExit(blk, postNm) {
  const iv = xaAirBlkInsts(blk);
  const k = al_len(iv);
  const tm = xaAirBlkTerm(blk);
  const tas = ((tm === null) ? null : xaAirTermArgs(tm));
  if ((!((xaAirBlkParams(blk) === null) &&
    (!(tm === null)) &&
    al_equal(al_str(xaAirTermOp(tm)), "jump") &&
    (xaAirTermAttrs(tm) === null) &&
    (xaListLen(tas) === 1n) &&
    al_eq(xaAirVOpTag(head(tas)), sym("blk-ref")) &&
    al_equal(al_str(xaAirVOpArg1(head(tas))), postNm) &&
    (xaListLen(xaAirVOpArg2(head(tas))) === 1n)))) {
    return null;
  } else {
    const rv = head(xaAirVOpArg2(head(tas)));
    if (((k === 0n) && al_eq(xaAirVOpTag(rv), sym("imm-i")))) {
      return cons(null, rv);
    } else if (((k === 1n) &&
      al_equal(al_str(xaAirInstOp(al_vec_ref(iv, 0n))), "h.const") &&
      al_eq(xaAirVOpTag(rv), sym("var")) &&
      al_equal(xaAirVDstName(head(xaAirInstDsts(al_vec_ref(iv, 0n)))), xaAirVOpArg1(rv)))) {
      return cons(al_vec_ref(iv, 0n), rv);
    } else {
      return null;
    }
  }
}

/** Find `iv_idx` (the single `i64` param in `h_in`, with all other params `f64`) -> `iv_idx` or `-1`. */
// local
/** @param {bigint} j @param {bigint} ivI @returns {bigint} */
function xaAirR19veHinIvIdx(ps, j, ivI) {
  if ((ps === null)) {
    return ivI;
  } else {
    const ty = al_str(xaAirVParamType(head(ps)));
    if (al_equal(ty, "f64")) {
      return xaAirR19veHinIvIdx(tail(ps), al_wrap((j + 1n)), ivI);
    } else if ((al_equal(ty, "i64") && (ivI < 0n))) {
      return xaAirR19veHinIvIdx(tail(ps), al_wrap((j + 1n)), j);
    } else {
      return -1n;
    }
  }
}

/** Collect post-body DAG block indices starting from `wl` (stopping at `h_out`), verifying acyclicity and purity. */
// local
/** @param {readonly unknown[]} blks @param {bigint} hOut */
function xaAirR19vePostDag(wl, blks, bi, hOut, forbM, seen, ord) {
  if ((wl === null)) {
    return reverse(ord);
  } else {
    const b = head(wl);
    if ((b === hOut)) {
      return xaAirR19vePostDag(tail(wl), blks, bi, hOut, forbM, seen, ord);
    } else if (forbM.has(b)) {
      return null;
    } else if (seen.has(b)) {
      return xaAirR19vePostDag(tail(wl), blks, bi, hOut, forbM, seen, ord);
    } else if ((xaListLen(ord) >= 16n)) {
      return null;
    } else {
      const blk = al_vec_ref(blks, b);
      const at = xaAirBlkAttrs(blk);
      const iv = xaAirBlkInsts(blk);
      const tm = xaAirBlkTerm(blk);
      const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
      if ((al_truthy(xaAirVHasAttrP(at, "loop-header")) ||
        al_truthy(xaAirVHasAttrP(at, "handler")) ||
        (!(al_truthy(xaAirR19veIvOkP(iv, 0n, al_len(iv), sym("post"))))) ||
        (!(al_equal(top, "jump") || al_equal(top, "br"))) ||
        (!(xaAirTermAttrs(tm) === null)))) {
        return null;
      } else {
        const nxt = xaAirR3dbTargs(xaAirTermArgs(tm), bi, tail(wl));
        return xaAirR19vePostDag(nxt, blks, bi, hOut, forbM, mapPut(seen, b, true), cons(b, ord));
      }
    }
  }
}

/** Verify post-body DAG has no internal cycles (3-color DFS on small <=16-node DAG) and no extra block params. */
// local
/** @param {readonly unknown[]} blks @param {bigint} hOut @param {bigint} postB @returns {boolean} */
function xaAirR19vePostAcycP(pBlks, blks, bi, hOut, postB) {
  return xaAirR19vePostAcycL(pBlks, blks, bi, hOut, postB, new Map());
}

// local
/** @param {readonly unknown[]} blks @param {bigint} hOut @param {bigint} postB @returns {boolean} */
function xaAirR19vePostAcycL(rem, blks, bi, hOut, postB, st) {
  if ((rem === null)) {
    return true;
  } else {
    const b = head(rem);
    if (((!(b === postB)) && pairp(xaAirBlkParams(al_vec_ref(blks, b))))) {
      return null;
    } else {
      const s1 = xaAirR19veDfs(b, blks, bi, hOut, st);
      if ((s1 === null)) {
        return null;
      } else {
        return xaAirR19vePostAcycL(tail(rem), blks, bi, hOut, postB, s1);
      }
    }
  }
}

// local
/** @param {bigint} b @param {readonly unknown[]} blks @param {bigint} hOut */
function xaAirR19veDfs(b, blks, bi, hOut, st) {
  if ((b === hOut)) {
    return st;
  } else if (al_eq((st.get(b) ?? null), sym("done"))) {
    return st;
  } else if (al_eq((st.get(b) ?? null), sym("gray"))) {
    return null;
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blks, b));
    const ts = xaAirR3dbTargs(xaAirTermArgs(tm), bi, null);
    const s1 = xaAirR19veDfsList(ts, blks, bi, hOut, mapPut(st, b, sym("gray")));
    if ((s1 === null)) {
      return null;
    } else {
      return mapPut(s1, b, sym("done"));
    }
  }
}

// local
/** @param {readonly unknown[]} blks @param {bigint} hOut */
function xaAirR19veDfsList(ts, blks, bi, hOut, st) {
  if ((ts === null)) {
    return st;
  } else {
    const s1 = xaAirR19veDfs(head(ts), blks, bi, hOut, st);
    if ((s1 === null)) {
      return null;
    } else {
      return xaAirR19veDfsList(tail(ts), blks, bi, hOut, s1);
    }
  }
}

/**
 * Check whether operand `op` in post-body equals `x_var + step` (or `l.fix.word(x_var + step)` if `x-val-p`).
 * Returns `step > 0`, `0` if outer-invariant, or `-1` if unknown.
 */
// local
/** @param {string} xnm @returns {bigint} */
function xaAirR19veNextXStep(op, xnm, xValP, defM, invM) {
  if ((!(al_eq(xaAirVOpTag(op), sym("var"))))) {
    return -1n;
  } else {
    const vn = xaAirVOpArg1(op);
    if (invM.has(vn)) {
      return 0n;
    } else {
      const ins0 = (defM.get(vn) ?? null);
      const ins = (
        (al_truthy(xValP) &&
          (!(ins0 === null)) &&
          al_equal(al_str(xaAirInstOp(ins0)), "l.fix.word") &&
          pairp(xaAirInstArgs(ins0)) &&
          al_eq(xaAirVOpTag(head(xaAirInstArgs(ins0))), sym("var")))
          ? (defM.get(xaAirVOpArg1(head(xaAirInstArgs(ins0)))) ?? null)
          : ins0
      );
      if (((!(ins === null)) &&
        al_equal(al_str(xaAirInstOp(ins)), "l.add") &&
        (xaListLen(xaAirInstArgs(ins)) === 2n))) {
        const a0 = nth(0n, xaAirInstArgs(ins));
        const a1 = nth(1n, xaAirInstArgs(ins));
        if ((al_eq(xaAirVOpTag(a0), sym("var")) &&
          al_equal(xaAirVOpArg1(a0), xnm) &&
          al_eq(xaAirVOpTag(a1), sym("imm-i")) &&
          al_truthy(xaAirS3FixnumP(xaAirVOpArg1(a1))) &&
          (xaAirVOpArg1(a1) > 0n))) {
          return xaAirVOpArg1(a1);
        } else if ((al_eq(xaAirVOpTag(a1), sym("var")) &&
          al_equal(xaAirVOpArg1(a1), xnm) &&
          al_eq(xaAirVOpTag(a0), sym("imm-i")) &&
          al_truthy(xaAirS3FixnumP(xaAirVOpArg1(a0))) &&
          (xaAirVOpArg1(a0) > 0n))) {
          return xaAirVOpArg1(a0);
        } else {
          return -1n;
        }
      } else {
        return -1n;
      }
    }
  }
}

/** Check all `H_out` jump edges from `p-blks`: return uniform `step > 0` or `-1`. */
// local
/** @param {readonly unknown[]} blks @param {string} hnm @param {string} xnm @param {bigint} st @returns {bigint} */
function xaAirR19vePostStep(pBlks, blks, hnm, xnm, xValP, defM, invM, st) {
  if ((pBlks === null)) {
    return st;
  } else {
    const blk = al_vec_ref(blks, head(pBlks));
    const tm = xaAirBlkTerm(blk);
    const top = al_str(xaAirTermOp(tm));
    const tas = xaAirTermArgs(tm);
    if ((!(al_equal(top, "jump")))) {
      if (al_truthy(xaAirR19veBrNoHoutP(tas, hnm))) {
        return xaAirR19vePostStep(tail(pBlks), blks, hnm, xnm, xValP, defM, invM, st);
      } else {
        return -1n;
      }
    } else {
      const ref = head(tas);
      if ((!(al_equal(al_str(xaAirVOpArg1(ref)), hnm)))) {
        return xaAirR19vePostStep(tail(pBlks), blks, hnm, xnm, xValP, defM, invM, st);
      } else {
        const as = xaAirVOpArg2(ref);
        const k = (pairp(as) ? xaAirR19veNextXStep(head(as), xnm, xValP, defM, invM) : -1n);
        if ((k < 0n)) {
          return -1n;
        } else if ((k === 0n)) {
          return xaAirR19vePostStep(tail(pBlks), blks, hnm, xnm, xValP, defM, invM, st);
        } else if (((st <= 0n) || (st === k))) {
          return xaAirR19vePostStep(tail(pBlks), blks, hnm, xnm, xValP, defM, invM, k);
        } else {
          return -1n;
        }
      }
    }
  }
}

// local
/** @param {string} hnm @returns {boolean} */
function xaAirR19veBrNoHoutP(tas, hnm) {
  return (
    al_bool((!(al_equal(al_str(xaAirVOpArg1(nth(1n, tas))), hnm)))) &&
    al_bool((!(al_equal(al_str(xaAirVOpArg1(nth(2n, tas))), hnm))))
  );
}

/** Verify no block in `p-blks` references any variable in `forb-vars` (inner-loop/seed defs). */
// local
/** @returns {boolean} */
function xaAirR19veOpsNoForbP(ops, forbVars) {
  if ((ops === null)) {
    return true;
  } else {
    const a = head(ops);
    const tg = xaAirVOpTag(a);
    if (al_eq(tg, sym("var"))) {
      if (forbVars.has(xaAirVOpArg1(a))) {
        return null;
      } else {
        return xaAirR19veOpsNoForbP(tail(ops), forbVars);
      }
    } else if (al_eq(tg, sym("blk-ref"))) {
      return xaAirR19veOpsNoForbP(xaAppendFast(xaAirVOpArg2(a), tail(ops)), forbVars);
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirR19veOpsNoForbP(cons(nth(2n, a), tail(ops)), forbVars);
    } else {
      return xaAirR19veOpsNoForbP(tail(ops), forbVars);
    }
  }
}

// local
/** @param {readonly unknown[]} blks @returns {boolean} */
function xaAirR19vePostVarsOkP(pBlks, blks, forbVars) {
  if ((pBlks === null)) {
    return true;
  } else {
    const blk = al_vec_ref(blks, head(pBlks));
    const iv = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    if ((al_truthy(xaAirR19veIvNoForbP(iv, 0n, al_len(iv), forbVars)) &&
      al_truthy(xaAirR19veOpsNoForbP(xaAirTermArgs(tm), forbVars)))) {
      return xaAirR19vePostVarsOkP(tail(pBlks), blks, forbVars);
    } else {
      return null;
    }
  }
}

// local
/** @param {readonly unknown[]} iv @param {bigint} i @param {bigint} n @returns {boolean} */
function xaAirR19veIvNoForbP(iv, i, n, forbVars) {
  if ((i >= n)) {
    return true;
  } else if (al_truthy(xaAirR19veOpsNoForbP(xaAirInstArgs(al_vec_ref(iv, i)), forbVars))) {
    return xaAirR19veIvNoForbP(iv, al_wrap((i + 1n)), n, forbVars);
  } else {
    return null;
  }
}

/** Verify `seed-b` insts depend only on `inv-m` + `xnm` + `seed-b`-local defs; collect x-tainted set. */
// local
/** @param {readonly unknown[]} iv @param {bigint} i @param {bigint} n @param {string} xnm */
function xaAirR19veSeedTaint(iv, i, n, xnm, invM, locM, tntM) {
  if ((i >= n)) {
    return tntM;
  } else {
    const ins = al_vec_ref(iv, i);
    const as = xaAirInstArgs(ins);
    const dnm = xaAirVDstName(head(xaAirInstDsts(ins)));
    if ((!(al_truthy(xaAirR19veOpsInP(as, invM, locM, xnm))))) {
      return null;
    } else {
      const tnt = xaAirR19veOpsTntP(as, xnm, tntM);
      return xaAirR19veSeedTaint(iv, al_wrap((i + 1n)), n, xnm, invM, mapPut(locM, dnm, true), (al_truthy(tnt) ? mapPut(tntM, dnm, true) : tntM));
    }
  }
}

// local
/** @param {string} xnm @returns {boolean} */
function xaAirR19veOpsInP(ops, invM, locM, xnm) {
  if ((ops === null)) {
    return true;
  } else {
    const a = head(ops);
    if (((!(al_eq(xaAirVOpTag(a), sym("var")))) ||
      al_truthy((() => {
        const vn = xaAirVOpArg1(a);
        return (al_equal(vn, xnm) || (al_bool(invM.has(vn)) || al_bool(locM.has(vn))));
      })()))) {
      return xaAirR19veOpsInP(tail(ops), invM, locM, xnm);
    } else {
      return null;
    }
  }
}

// local
/** @param {string} xnm @returns {boolean} */
function xaAirR19veOpsTntP(ops, xnm, tntM) {
  if ((ops === null)) {
    return null;
  } else {
    const a = head(ops);
    if ((al_eq(xaAirVOpTag(a), sym("var")) &&
      al_truthy((() => {
        const vn = xaAirVOpArg1(a);
        return (al_equal(vn, xnm) || al_bool(tntM.has(vn)));
      })()))) {
      return true;
    } else {
      return xaAirR19veOpsTntP(tail(ops), xnm, tntM);
    }
  }
}

/** Collect ALL external `f64` vars referenced by `in-body` & `h-in` init args: `(seed-var . inv-f64-list)` or nil. */
// local
function xaAirR19veInExtOps(ops, locM, tntM, vt, sdV, invAcc) {
  if ((ops === null)) {
    return cons(sdV, invAcc);
  } else {
    const a = head(ops);
    if ((!(al_eq(xaAirVOpTag(a), sym("var"))))) {
      return xaAirR19veInExtOps(tail(ops), locM, tntM, vt, sdV, invAcc);
    } else {
      const vn = xaAirVOpArg1(a);
      if (locM.has(vn)) {
        return xaAirR19veInExtOps(tail(ops), locM, tntM, vt, sdV, invAcc);
      } else if ((!(al_equal(al_str(xaAirVOpType(a, vt)), "f64")))) {
        return null;
      } else if (tntM.has(vn)) {
        if (((sdV === null) || al_equal(sdV, vn))) {
          return xaAirR19veInExtOps(tail(ops), locM, tntM, vt, vn, invAcc);
        } else {
          return null;
        }
      } else {
        return xaAirR19veInExtOps(tail(ops), locM, tntM, vt, sdV, (al_truthy(xaAirR19veMemStrP(vn, invAcc)) ? invAcc : cons(vn, invAcc)));
      }
    }
  }
}

// local
/** @param {string} s @returns {boolean} */
function xaAirR19veMemStrP(s, xs) {
  if ((xs === null)) {
    return null;
  } else if (al_equal(head(xs), s)) {
    return true;
  } else {
    return xaAirR19veMemStrP(s, tail(xs));
  }
}

// local
/** @param {readonly unknown[]} iv @param {bigint} i @param {bigint} n */
function xaAirR19veInExtIv(iv, i, n, locM, tntM, vt, sdV, invAcc) {
  if ((i >= n)) {
    return cons(sdV, invAcc);
  } else {
    const ins = al_vec_ref(iv, i);
    const dnm = xaAirVDstName(head(xaAirInstDsts(ins)));
    const r = xaAirR19veInExtOps(xaAirInstArgs(ins), locM, tntM, vt, sdV, invAcc);
    if ((r === null)) {
      return null;
    } else {
      return xaAirR19veInExtIv(iv, al_wrap((i + 1n)), n, mapPut(locM, dnm, true), tntM, vt, head(r), tail(r));
    }
  }
}

/** Rename & clone `seed-b` x-tainted insts for lane `j`. */
// local
/** @param {readonly unknown[]} iv @param {bigint} i @param {bigint} n @param {string} sfx */
function xaAirR19veCloneSeed(iv, i, n, sfx, tntM, sm, acc) {
  if ((i >= n)) {
    return cons(reverse(acc), sm);
  } else {
    const ins = al_vec_ref(iv, i);
    const d0 = head(xaAirInstDsts(ins));
    const dnm = xaAirVDstName(d0);
    if ((!tntM.has(dnm))) {
      return xaAirR19veCloneSeed(iv, al_wrap((i + 1n)), n, sfx, tntM, sm, acc);
    } else {
      const nnm = ("_r19s" + sfx + "_" + dnm);
      const nas = xaAirOptSubstOps(xaAirInstArgs(ins), sm, null);
      const ni = xaAirMkInst([[nnm, xaAirVDstType(d0)]], xaAirInstOp(ins), nas, null, xaAirInstSrc(ins), null);
      return xaAirR19veCloneSeed(iv, al_wrap((i + 1n)), n, sfx, tntM, mapPut(sm, dnm, [sym("var"), nnm]), cons(ni, acc));
    }
  }
}

/** Collect pure constant/bitcast `f64` insts from `seed-b` and optional `in-pre` into `v_pre`. */
// local
/** @param {readonly unknown[]} iv @param {bigint} i @param {bigint} n */
function xaAirR19veCollectConsts(iv, i, n, tntM, needM, sm, acc) {
  if ((i >= n)) {
    return cons(acc, sm);
  } else {
    const ins = al_vec_ref(iv, i);
    const d0 = head(xaAirInstDsts(ins));
    const dnm = xaAirVDstName(d0);
    if ((tntM.has(dnm) || (!needM.has(dnm)))) {
      return xaAirR19veCollectConsts(iv, al_wrap((i + 1n)), n, tntM, needM, sm, acc);
    } else {
      const nnm = ("_r19c_" + dnm);
      const ni = xaAirMkInst(
        [[nnm, xaAirVDstType(d0)]],
        xaAirInstOp(ins),
        xaAirOptSubstOps(xaAirInstArgs(ins), sm, null),
        null,
        xaAirInstSrc(ins),
        null
      );
      return xaAirR19veCollectConsts(iv, al_wrap((i + 1n)), n, tntM, needM, mapPut(sm, dnm, [sym("var"), nnm]), cons(ni, acc));
    }
  }
}

/**
 * Reverse-pass complete transitive backward dependency closure over straight-line block `iv[k..0]`:
 * any untainted inst whose dst is in `m` pulls ALL its var operands into `m`, preserving exact SSA dominance!
 */
// local
/** @param {readonly unknown[]} iv @param {bigint} k */
function xaAirR19veNeedClosure(iv, k, tntM, m) {
  if ((k < 0n)) {
    return m;
  } else {
    const ins = al_vec_ref(iv, k);
    const dnm = xaAirVDstName(head(xaAirInstDsts(ins)));
    return xaAirR19veNeedClosure(iv, al_wrap((k - 1n)), tntM, ((tntM.has(dnm) || m.has(dnm)) ? xaAirR19veOpsVarset(xaAirInstArgs(ins), m) : m));
  }
}

// local
function xaAirR19veOpsVarset(ops, m) {
  if ((ops === null)) {
    return m;
  } else {
    const a = head(ops);
    return xaAirR19veOpsVarset(tail(ops), (al_eq(xaAirVOpTag(a), sym("var")) ? mapPut(m, xaAirVOpArg1(a), true) : m));
  }
}

/** Emit `(v.broadcast (type (vec f64 4)) v)` for every var in `inv-f64s` -> `(insts-rev . vmap)`. */
// local
function xaAirR19veBcastInvs(invs, csm, vmap, acc) {
  if ((invs === null)) {
    return cons(acc, vmap);
  } else {
    const vn = head(invs);
    const srcOp = (() => {
      const m = (csm.get(vn) ?? null);
      if ((m === null)) {
        return [sym("var"), vn];
      } else {
        return m;
      }
    })();
    const bnm = ("_r19b_" + vn);
    const v4 = [sym("vec"), "f64", 4n];
    const bi = xaAirMkInst([[bnm, v4]], "v.broadcast", [[sym("imm-type"), v4], srcOp], null, null, null);
    return xaAirR19veBcastInvs(tail(invs), csm, mapPut(vmap, vn, [sym("var"), bnm]), cons(bi, acc));
  }
}

/** Vectorize `in-body` insts `0..n-2` (`l.fadd->v.add`, `l.fsub->v.sub`, `l.fmul->v.mul`, `l.bitcast->v.broadcast`). */
// local
/** @param {readonly unknown[]} iv @param {bigint} i @param {bigint} n */
function xaAirR19veVecBody(iv, i, n, vmap, acc) {
  if ((i >= n)) {
    return cons(reverse(acc), vmap);
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const dnm = xaAirVDstName(head(xaAirInstDsts(ins)));
    const v4 = [sym("vec"), "f64", 4n];
    const vnm = ("_r19v_" + dnm);
    if (al_equal(op, "l.bitcast")) {
      const snm = ("_r19vs_" + dnm);
      const i0 = xaAirMkInst([[snm, "f64"]], "l.bitcast", xaAirInstArgs(ins), null, xaAirInstSrc(ins), null);
      const i1 = xaAirMkInst(
        [[vnm, v4]],
        "v.broadcast",
        [[sym("imm-type"), v4], [sym("var"), snm]],
        null,
        xaAirInstSrc(ins),
        null
      );
      return xaAirR19veVecBody(iv, al_wrap((i + 1n)), n, mapPut(vmap, dnm, [sym("var"), vnm]), cons(i1, cons(i0, acc)));
    } else {
      const vop = (al_equal(op, "l.fadd") ? "v.add" : (al_equal(op, "l.fsub") ? "v.sub" : "v.mul"));
      const nas = xaAirOptSubstOps(xaAirInstArgs(ins), vmap, null);
      const vi = xaAirMkInst([[vnm, v4]], vop, nas, null, xaAirInstSrc(ins), null);
      return xaAirR19veVecBody(iv, al_wrap((i + 1n)), n, mapPut(vmap, dnm, [sym("var"), vnm]), cons(vi, acc));
    }
  }
}

// local
/** @param {bigint} j @param {bigint} ivI */
function xaAirR19veHinVparams(ps, inArgs, j, ivI, vmap, pAcc, aAcc) {
  if ((ps === null)) {
    return [reverse(pAcc), vmap, reverse(aAcc)];
  } else if ((j === ivI)) {
    return xaAirR19veHinVparams(tail(ps), tail(inArgs), al_wrap((j + 1n)), ivI, vmap, pAcc, aAcc);
  } else {
    const pnm = xaAirVParamName(head(ps));
    const vnm = ("_r19vp_" + pnm);
    const ia = head(inArgs);
    const iva = (vmap.get(xaAirVOpArg1(ia)) ?? null);
    return xaAirR19veHinVparams(tail(ps), tail(inArgs), al_wrap((j + 1n)), ivI, mapPut(vmap, pnm, [sym("var"), vnm]), cons([vnm, [sym("vec"), "f64", 4n]], pAcc), cons(iva, aAcc));
  }
}

// local
/** @param {bigint} j @param {bigint} ivI */
function xaAirR19veLatchVargs(origArgs, j, ivI, vmap, acc) {
  if ((origArgs === null)) {
    return reverse(acc);
  } else if ((j === ivI)) {
    return xaAirR19veLatchVargs(tail(origArgs), al_wrap((j + 1n)), ivI, vmap, acc);
  } else {
    return xaAirR19veLatchVargs(tail(origArgs), al_wrap((j + 1n)), ivI, vmap, cons(head(xaAirOptSubstOps([head(origArgs)], vmap, null)), acc));
  }
}

// local
/** @param {string} sfx */
function xaAirR19veClonePPs(ps, sfx, sm, acc) {
  if ((ps === null)) {
    return cons(reverse(acc), sm);
  } else {
    const p = head(ps);
    const nm = xaAirVParamName(p);
    const nnm = (sfx + nm);
    const ty = xaAirVParamType(p);
    const fs = xaAirVParamFacts(p);
    const np = ((fs === null) ? [nnm, ty] : [nnm, ty, fs]);
    return xaAirR19veClonePPs(tail(ps), sfx, mapPut(sm, nm, [sym("var"), nnm]), cons(np, acc));
  }
}

// local
/** @param {readonly unknown[]} blks @param {string} sfx */
function xaAirR19veClonePMaps(pBlks, blks, sfx, vren, bren) {
  if ((pBlks === null)) {
    return cons(vren, bren);
  } else {
    const blk = al_vec_ref(blks, head(pBlks));
    const bnm = al_str(xaAirBlkName(blk));
    const iv = xaAirBlkInsts(blk);
    const v1 = xaAirR19veClonePIvM(iv, 0n, al_len(iv), sfx, vren);
    return xaAirR19veClonePMaps(tail(pBlks), blks, sfx, v1, mapPut(bren, bnm, (sfx + bnm)));
  }
}

// local
/** @param {readonly unknown[]} iv @param {bigint} i @param {bigint} n @param {string} sfx */
function xaAirR19veClonePIvM(iv, i, n, sfx, vren) {
  if ((i >= n)) {
    return vren;
  } else {
    const dnm = xaAirVDstName(head(xaAirInstDsts(al_vec_ref(iv, i))));
    return xaAirR19veClonePIvM(iv, al_wrap((i + 1n)), n, sfx, mapPut(vren, dnm, [sym("var"), (sfx + dnm)]));
  }
}

// local
/** @param {bigint} pb @param {bigint} postB @param {readonly unknown[]} blks @param {string} hnm @param {string} xnm @param {bigint} j @param {string} nextTgt @param {string} vtosNm */
function xaAirR19veClonePBlk(pb, postB, blks, hnm, xnm, xValP, defM, invM, j, pEntryPs, vren, bren, nextTgt, vtosNm) {
  const blk = al_vec_ref(blks, pb);
  const bnm = al_str(xaAirBlkName(blk));
  const iv = xaAirBlkInsts(blk);
  const tm = xaAirBlkTerm(blk);
  const top = al_str(xaAirTermOp(tm));
  const tas = xaAirTermArgs(tm);
  const niv = xaAirOptBwRenInsts(iv, 0n, vren, bren, null);
  const ntm = (
    (al_equal(top, "jump") && al_equal(al_str(xaAirVOpArg1(head(tas))), hnm))
      ? (() => {
        const oas = xaAirVOpArg2(head(tas));
        const isStep = al_bool((xaAirR19veNextXStep(head(oas), xnm, xValP, defM, invM) > 0n));
        const ras = xaAirOptSubstOps(oas, vren, null);
        if (al_truthy(isStep)) {
          return xaAirMkTerm(
            "jump",
            [[sym("blk-ref"), nextTgt, ((j < 3n) ? tail(ras) : ras)]],
            xaAirTermSrc(tm),
            null
          );
        } else {
          return xaAirMkTerm("jump", [[sym("blk-ref"), vtosNm, ras]], xaAirTermSrc(tm), null);
        }
      })()
      : xaAirOptBwRenTerm(tm, vren, bren, "", null)
  );
  return xaAirMkBlk(-1n, (bren.get(bnm) ?? null), ((pb === postB) ? pEntryPs : null), niv, ntm, null);
}

// local
/** @param {bigint} postB @param {readonly unknown[]} blks @param {string} hnm @param {string} xnm @param {bigint} j @param {string} nextTgt @param {string} vtosNm */
function xaAirR19veClonePLane(pBlks, postB, blks, hnm, xnm, xValP, defM, invM, j, pEntryPs, vren, bren, nextTgt, vtosNm, acc) {
  if ((pBlks === null)) {
    return reverse(acc);
  } else {
    return xaAirR19veClonePLane(tail(pBlks), postB, blks, hnm, xnm, xValP, defM, invM, j, pEntryPs, vren, bren, nextTgt, vtosNm, cons(
      xaAirR19veClonePBlk(head(pBlks), postB, blks, hnm, xnm, xValP, defM, invM, j, pEntryPs, vren, bren, nextTgt, vtosNm),
      acc
    ));
  }
}

// local
/** @param {bigint} j @param {string} mfin @param {string} rTy */
function xaAirR19veEmitLaneRes(j, mfin, rTy, cEsc, cLim, acc) {
  const sn = ("_r19m_s" + al_str(j));
  const an = ("_r19m_a" + al_str(j));
  const cn = ("_r19m_c" + al_str(j));
  const rn = ("_r19m_r" + al_str(j));
  const i0 = (
    (j === 0n)
      ? null
      : xaAirMkInst([[sn, "i64"]], "l.shr", [[sym("var"), mfin], [sym("imm-i"), j]], null, null, null)
  );
  const a0 = ((j === 0n) ? [sym("var"), mfin] : [sym("var"), sn]);
  const i1 = xaAirMkInst([[an, "i64"]], "l.and", [a0, [sym("imm-i"), 1n]], null, null, null);
  const i2 = xaAirMkInst([[cn, "b1"]], "l.ne", [[sym("var"), an], [sym("imm-i"), 0n]], null, null, null);
  const i3 = xaAirMkInst([[rn, rTy]], "l.select", [[sym("var"), cn], cEsc, cLim], null, null, null);
  const a1 = ((i0 === null) ? acc : cons(i0, acc));
  return cons(rn, cons(i3, cons(i2, cons(i1, a1))));
}

// local
function xaAirR19veStrset(xs, m) {
  if ((xs === null)) {
    return m;
  } else {
    return xaAirR19veStrset(tail(xs), mapPut(m, head(xs), true));
  }
}

// local
/** @param {bigint} j @param {bigint} postB @param {readonly unknown[]} blks @param {string} hnm @param {string} xnm @param {string} p0Nm @param {string} pRnm @param {string} xjNm @param {string} xjVnm @param {string} rjNm @param {string} nextTgt @param {string} vtosNm */
function xaAirR19veBuildPl(j, pBlks, postB, blks, hnm, xnm, p0Nm, pRnm, stPs, xValP, defM, invM, xjNm, xjVnm, rjNm, nextTgt, vtosNm) {
  const sfx = ("_r19p" + al_str(j) + "_");
  const pr = xaAirR19veClonePPs(stPs, sfx, new Map(), null);
  const v0 = mapPut(mapPut(mapPut(tail(pr), xnm, [sym("var"), xjNm]), p0Nm, [sym("var"), xjVnm]), pRnm, [sym("var"), rjNm]);
  const ms = xaAirR19veClonePMaps(pBlks, blks, sfx, v0, new Map());
  return xaAirR19veClonePLane(pBlks, postB, blks, hnm, xnm, xValP, defM, invM, j, head(pr), head(ms), tail(ms), nextTgt, vtosNm, null);
}

// local
/** @param {readonly unknown[]} blks */
function xaAirR19veEmitPre(blks, m) {
  const preB = nth(0n, m);
  const hOut = nth(1n, m);
  const seedB = nth(2n, m);
  const inPre = nth(3n, m);
  const limV = nth(13n, m);
  const step = nth(14n, m);
  const invF64s = nth(23n, m);
  const tntM = nth(24n, m);
  const bPre = al_vec_ref(blks, preB);
  const bHout = al_vec_ref(blks, hOut);
  const bSeed = al_vec_ref(blks, seedB);
  const siv = xaAirBlkInsts(bSeed);
  const sn = al_len(siv);
  const preRef = head(xaAirTermArgs(xaAirBlkTerm(bPre)));
  const initArgs = xaAirVOpArg2(preRef);
  const ipIv = ((inPre >= 0n) ? xaAirBlkInsts(al_vec_ref(blks, inPre)) : null);
  const need1 = (
    (ipIv === null)
      ? xaAirR19veStrset(invF64s, new Map())
      : xaAirR19veNeedClosure(ipIv, al_wrap((al_len(ipIv) - 1n)), new Map(), xaAirR19veStrset(invF64s, new Map()))
  );
  const need0 = xaAirR19veNeedClosure(siv, al_wrap((sn - 1n)), tntM, need1);
  const c0 = xaAirR19veCollectConsts(siv, 0n, sn, tntM, need0, new Map(), null);
  const c1 = (
    (ipIv === null)
      ? c0
      : xaAirR19veCollectConsts(ipIv, 0n, al_len(ipIv), new Map(), need0, tail(c0), head(c0))
  );
  const bc = xaAirR19veBcastInvs(invF64s, tail(c1), new Map(), head(c1));
  const step4 = al_wrap((4n * step));
  const vpreIv = xaAirListToVec(
    reverse(
      cons(
        xaAirMkInst(
          [["_r19v_lim", "i64"]],
          "l.sub",
          [[sym("var"), limV], [sym("imm-i"), step4]],
          null,
          null,
          null
        ),
        head(bc)
      )
    )
  );
  const bVpre = xaAirMkBlk(
    -1n,
    "_r19v_pre",
    null,
    vpreIv,
    xaAirMkTerm("jump", [[sym("blk-ref"), "_r19v_hdr", initArgs]], null, null),
    null
  );
  const bSel = xaAirMkBlk(
    -1n,
    "_r19v_sel",
    null,
    [xaAirMkInst([["_r19v_hx", "b1"]], "l.cpu.has", [[sym("imm-sym"), "avx2-fma"]], null, null, null)],
    xaAirMkTerm(
      "br",
      [[sym("var"), "_r19v_hx"], [sym("blk-ref"), "_r19v_grd", null], preRef],
      null,
      null
    ),
    ["lv-avx2"]
  );
  const bVgrd = xaAirMkBlk(
    -1n,
    "_r19v_grd",
    null,
    [
      xaAirMkInst(
        [["_r19v_gv", "b1"]],
        "l.ge",
        [[sym("var"), limV], [sym("imm-i"), step4]],
        null,
        null,
        null
      )
    ],
    xaAirMkTerm(
      "br",
      [[sym("var"), "_r19v_gv"], [sym("blk-ref"), "_r19v_pre", null], preRef],
      null,
      null
    ),
    null
  );
  const bPre1 = xaAirMkBlk(
    preB,
    xaAirBlkName(bPre),
    xaAirBlkParams(bPre),
    xaAirBlkInsts(bPre),
    xaAirMkTerm("jump", [[sym("blk-ref"), "_r19v_sel", null]], xaAirTermSrc(xaAirBlkTerm(bPre)), null),
    xaAirBlkAttrs(bPre)
  );
  return [bPre1, bSel, bVgrd, bVpre, tail(c1), tail(bc), bHout];
}

/** Emit the complete `lv-avx2` 4-wide lockstep vectorized function from verified match record `m`. */
// local
/** @param {readonly unknown[]} blks @param {bigint} nb */
function xaAirR19veEmit(fn, blks, nb, m) {
  const ep = xaAirR19veEmitPre(blks, m);
  const bPre1 = nth(0n, ep);
  const bSel = nth(1n, ep);
  const bVgrd = nth(2n, ep);
  const bVpre = nth(3n, ep);
  const csm = nth(4n, ep);
  const bmap = nth(5n, ep);
  const bHout = nth(6n, ep);
  const preB = nth(0n, m);
  const seedB = nth(2n, m);
  const inPre = nth(3n, m);
  const hIn = nth(4n, m);
  const inBody = nth(5n, m);
  const inLatch = nth(6n, m);
  const limEx = nth(7n, m);
  const escEx = nth(8n, m);
  const postB = nth(9n, m);
  const pBlks = nth(10n, m);
  const xnm = nth(11n, m);
  const xValP = nth(12n, m);
  const step = nth(14n, m);
  const ivI = nth(15n, m);
  const iv0 = nth(16n, m);
  const ivLim = nth(17n, m);
  const ivStep = nth(18n, m);
  const cmpOp = nth(19n, m);
  const cmpL = nth(20n, m);
  const cmpR = nth(21n, m);
  const sdV = nth(22n, m);
  const tntM = nth(24n, m);
  const defM = nth(25n, m);
  const invM = nth(26n, m);
  const bSeed = al_vec_ref(blks, seedB);
  const bHin = al_vec_ref(blks, hIn);
  const bIb = al_vec_ref(blks, inBody);
  const bIl = al_vec_ref(blks, inLatch);
  const bPost = al_vec_ref(blks, postB);
  const hnm = al_str(xaAirBlkName(bHout));
  const psOut = xaAirBlkParams(bHout);
  const p0Nm = xaAirVParamName(head(psOut));
  const vhPr = xaAirR19veClonePPs(psOut, "_r19vh_", new Map(), null);
  const vhPs = head(vhPr);
  const vhP0 = xaAirVParamName(head(vhPs));
  const vhPvars = xaAirR16a4Pvars(vhPs, null);
  const vl0Nm = (al_truthy(xValP) ? "_r19vh_l0" : vhP0);
  const vhIv = (
    al_truthy(xValP)
      ? [
        xaAirMkInst([[vl0Nm, "i64"]], "l.val.bits", [[sym("var"), vhP0]], null, null, null),
        xaAirMkInst(
          [["_r19vh_ok", "b1"]],
          "l.le",
          [[sym("var"), vl0Nm], [sym("var"), "_r19v_lim"]],
          null,
          null,
          null
        )
      ]
      : [
        xaAirMkInst(
          [["_r19vh_ok", "b1"]],
          "l.le",
          [[sym("var"), vl0Nm], [sym("var"), "_r19v_lim"]],
          null,
          null,
          null
        )
      ]
  );
  const bVh = xaAirMkBlk(
    -1n,
    "_r19v_hdr",
    vhPs,
    vhIv,
    xaAirMkTerm(
      "br",
      [
        [sym("var"), "_r19vh_ok"],
        [sym("blk-ref"), "_r19v_bdy", null],
        [sym("blk-ref"), "_r19v_tos", vhPvars]
      ],
      null,
      null
    ),
    ["loop-header"]
  );
  const vtPr = xaAirR19veClonePPs(psOut, "_r19vt_", new Map(), null);
  const bVtos = xaAirMkBlk(
    -1n,
    "_r19v_tos",
    head(vtPr),
    [xaAirMkInst(null, "v.zeroupper", null, null, null, null)],
    xaAirMkTerm("jump", [[sym("blk-ref"), hnm, xaAirR16a4Pvars(head(vtPr), null)]], null, null),
    null
  );
  const xi1 = xaAirMkInst(
    [["_r19v_x1", "i64"]],
    "l.add",
    [[sym("var"), vl0Nm], [sym("imm-i"), step]],
    null,
    null,
    null
  );
  const xi2 = xaAirMkInst(
    [["_r19v_x2", "i64"]],
    "l.add",
    [[sym("var"), vl0Nm], [sym("imm-i"), al_wrap((2n * step))]],
    null,
    null,
    null
  );
  const xi3 = xaAirMkInst(
    [["_r19v_x3", "i64"]],
    "l.add",
    [[sym("var"), vl0Nm], [sym("imm-i"), al_wrap((3n * step))]],
    null,
    null,
    null
  );
  const siv = xaAirBlkInsts(bSeed);
  const sn = al_len(siv);
  const sd0 = xaAirR19veCloneSeed(siv, 0n, sn, "0", tntM, mapPut(csm, xnm, [sym("var"), vl0Nm]), null);
  const sd1 = xaAirR19veCloneSeed(siv, 0n, sn, "1", tntM, mapPut(csm, xnm, [sym("var"), "_r19v_x1"]), null);
  const sd2 = xaAirR19veCloneSeed(siv, 0n, sn, "2", tntM, mapPut(csm, xnm, [sym("var"), "_r19v_x2"]), null);
  const sd3 = xaAirR19veCloneSeed(siv, 0n, sn, "3", tntM, mapPut(csm, xnm, [sym("var"), "_r19v_x3"]), null);
  const v2 = [sym("vec"), "f64", 2n];
  const v4 = [sym("vec"), "f64", 4n];
  const pkIs = [
    xaAirMkInst(
      [["_r19v_plo", v2]],
      "v.pack",
      [[sym("imm-type"), v2], (tail(sd0).get(sdV) ?? null), (tail(sd1).get(sdV) ?? null)],
      null,
      null,
      null
    ),
    xaAirMkInst(
      [["_r19v_phi", v2]],
      "v.pack",
      [[sym("imm-type"), v2], (tail(sd2).get(sdV) ?? null), (tail(sd3).get(sdV) ?? null)],
      null,
      null,
      null
    ),
    xaAirMkInst(
      [["_r19v_sd", v4]],
      "v.pack",
      [[sym("imm-type"), v4], [sym("var"), "_r19v_plo"], [sym("var"), "_r19v_phi"]],
      null,
      null,
      null
    )
  ];
  const inPreBlk = ((inPre >= 0n) ? al_vec_ref(blks, inPre) : bSeed);
  const hinInitArgs = xaAirVOpArg2(head(xaAirTermArgs(xaAirBlkTerm(inPreBlk))));
  const vpR = xaAirR19veHinVparams(xaAirBlkParams(bHin), hinInitArgs, 0n, ivI, mapPut(bmap, sdV, [sym("var"), "_r19v_sd"]), null, null);
  const vbIs = xaAppendFast(
    [xi1, xi2, xi3],
    xaAppendFast(
      head(sd0),
      xaAppendFast(head(sd1), xaAppendFast(head(sd2), xaAppendFast(head(sd3), pkIs)))
    )
  );
  const bVb = xaAirMkBlk(
    -1n,
    "_r19v_bdy",
    null,
    xaAirListToVec(vbIs),
    xaAirMkTerm(
      "jump",
      [[sym("blk-ref"), "_r19v_inh", xaAppendFast(nth(2n, vpR), [[sym("imm-i"), iv0], [sym("imm-i"), 0n]])]],
      null,
      null
    ),
    null
  );
  const vinhPs = xaAppendFast(nth(0n, vpR), [["_r19v_iv", "i64"], ["_r19v_mk", "i64"]]);
  const bVinh = xaAirMkBlk(
    -1n,
    "_r19v_inh",
    vinhPs,
    [
      xaAirMkInst(
        [["_r19v_ic", "b1"]],
        "l.ge",
        [[sym("var"), "_r19v_iv"], [sym("imm-i"), ivLim]],
        null,
        null,
        null
      )
    ],
    xaAirMkTerm(
      "br",
      [
        [sym("var"), "_r19v_ic"],
        [sym("blk-ref"), "_r19v_ind", [[sym("var"), "_r19v_mk"]]],
        [sym("blk-ref"), "_r19v_inb", null]
      ],
      null,
      null
    ),
    ["loop-header"]
  );
  const ibIv = xaAirBlkInsts(bIb);
  const ibN = al_wrap((al_len(ibIv) - 1n));
  const vbr = xaAirR19veVecBody(ibIv, 0n, ibN, nth(1n, vpR), null);
  const vm2 = tail(vbr);
  const vlOp = head(xaAirOptSubstOps([cmpL], vm2, null));
  const vrOp = head(xaAirOptSubstOps([cmpR], vm2, null));
  const cmpAs = (al_equal(cmpOp, "ogt") ? [vlOp, vrOp] : [vrOp, vlOp]);
  const tailIs = [
    xaAirMkInst([["_r19v_gt", v4]], "v.cmpgt", cmpAs, null, null, null),
    xaAirMkInst(
      [["_r19v_cm", "i64"]],
      "v.movemask",
      [[sym("imm-type"), v4], [sym("var"), "_r19v_gt"]],
      null,
      null,
      null
    ),
    xaAirMkInst(
      [["_r19v_am", "i64"]],
      "l.or",
      [[sym("var"), "_r19v_mk"], [sym("var"), "_r19v_cm"]],
      null,
      null,
      null
    ),
    xaAirMkInst(
      [["_r19v_a15", "b1"]],
      "l.eq",
      [[sym("var"), "_r19v_am"], [sym("imm-i"), 15n]],
      null,
      null,
      null
    )
  ];
  const bVinb = xaAirMkBlk(
    -1n,
    "_r19v_inb",
    null,
    xaAirListToVec(xaAppendFast(head(vbr), tailIs)),
    xaAirMkTerm(
      "br",
      [
        [sym("var"), "_r19v_a15"],
        [sym("blk-ref"), "_r19v_ind", [[sym("var"), "_r19v_am"]]],
        [sym("blk-ref"), "_r19v_inl", null]
      ],
      null,
      null
    ),
    null
  );
  const ilArgs = xaAirVOpArg2(head(xaAirTermArgs(xaAirBlkTerm(bIl))));
  const bVinl = xaAirMkBlk(
    -1n,
    "_r19v_inl",
    null,
    [
      xaAirMkInst(
        [["_r19v_iv1", "i64"]],
        "l.add",
        [[sym("var"), "_r19v_iv"], [sym("imm-i"), ivStep]],
        null,
        null,
        null
      )
    ],
    xaAirMkTerm(
      "jump",
      [
        [
          sym("blk-ref"),
          "_r19v_inh",
          xaAppendFast(
            xaAirR19veLatchVargs(ilArgs, 0n, ivI, vm2, null),
            [[sym("var"), "_r19v_iv1"], [sym("var"), "_r19v_am"]]
          )
        ]
      ],
      null,
      null
    ),
    null
  );
  const pParam = head(xaAirBlkParams(bPost));
  const pRnm = xaAirVParamName(pParam);
  const pRty = al_str(xaAirVParamType(pParam));
  const ceI = head(escEx);
  const clI = head(limEx);
  const ceOp = ((ceI === null) ? tail(escEx) : [sym("var"), "_r19v_ce"]);
  const clOp = ((clI === null) ? tail(limEx) : [sym("var"), "_r19v_cl"]);
  const di0 = (() => {
    const a0 = (
      (ceI === null)
        ? null
        : [xaAirMkInst([["_r19v_ce", pRty]], "h.const", xaAirInstArgs(ceI), xaAirInstFacts(ceI), null, null)]
    );
    const a1 = (
      (clI === null)
        ? a0
        : cons(
          xaAirMkInst([["_r19v_cl", pRty]], "h.const", xaAirInstArgs(clI), xaAirInstFacts(clI), null, null),
          a0
        )
    );
    if (al_truthy(xValP)) {
      return cons(
        xaAirMkInst(
          [["_r19v_x3v", "val"]],
          "l.fix.word",
          [[sym("var"), "_r19v_x3"]],
          null,
          null,
          [["tag0", true]]
        ),
        cons(
          xaAirMkInst(
            [["_r19v_x2v", "val"]],
            "l.fix.word",
            [[sym("var"), "_r19v_x2"]],
            null,
            null,
            [["tag0", true]]
          ),
          cons(
            xaAirMkInst(
              [["_r19v_x1v", "val"]],
              "l.fix.word",
              [[sym("var"), "_r19v_x1"]],
              null,
              null,
              [["tag0", true]]
            ),
            a1
          )
        )
      );
    } else {
      return a1;
    }
  })();
  const lr0 = xaAirR19veEmitLaneRes(0n, "_r19v_mf", pRty, ceOp, clOp, di0);
  const lr1 = xaAirR19veEmitLaneRes(1n, "_r19v_mf", pRty, ceOp, clOp, tail(lr0));
  const lr2 = xaAirR19veEmitLaneRes(2n, "_r19v_mf", pRty, ceOp, clOp, tail(lr1));
  const lr3 = xaAirR19veEmitLaneRes(3n, "_r19v_mf", pRty, ceOp, clOp, tail(lr2));
  const postNm = al_str(xaAirBlkName(bPost));
  const bVind = xaAirMkBlk(
    -1n,
    "_r19v_ind",
    [["_r19v_mf", "i64"]],
    xaAirListToVec(reverse(tail(lr3))),
    xaAirMkTerm("jump", [[sym("blk-ref"), ("_r19p0_" + postNm), tail(vhPvars)]], null, null),
    null
  );
  const p0Blks = xaAirR19veBuildPl(0n, pBlks, postB, blks, hnm, xnm, p0Nm, pRnm, tail(psOut), xValP, defM, invM, vl0Nm, vhP0, head(lr0), ("_r19p1_" + postNm), "_r19v_tos");
  const p1Blks = xaAirR19veBuildPl(1n, pBlks, postB, blks, hnm, xnm, p0Nm, pRnm, tail(psOut), xValP, defM, invM, "_r19v_x1", (al_truthy(xValP) ? "_r19v_x1v" : "_r19v_x1"), head(lr1), ("_r19p2_" + postNm), "_r19v_tos");
  const p2Blks = xaAirR19veBuildPl(2n, pBlks, postB, blks, hnm, xnm, p0Nm, pRnm, tail(psOut), xValP, defM, invM, "_r19v_x2", (al_truthy(xValP) ? "_r19v_x2v" : "_r19v_x2"), head(lr2), ("_r19p3_" + postNm), "_r19v_tos");
  const p3Blks = xaAirR19veBuildPl(3n, pBlks, postB, blks, hnm, xnm, p0Nm, pRnm, tail(psOut), xValP, defM, invM, "_r19v_x3", (al_truthy(xValP) ? "_r19v_x3v" : "_r19v_x3"), head(lr3), "_r19v_hdr", "_r19v_tos");
  const bv0 = xaAirR2ApplyEdits(blks, 0n, nb, mapPut(new Map(), preB, bPre1), null);
  const extra = xaAppendFast(
    [bSel, bVgrd, bVpre, bVh, bVtos, bVb, bVinh, bVinb, bVinl, bVind],
    xaAppendFast(p0Blks, xaAppendFast(p1Blks, xaAppendFast(p2Blks, p3Blks)))
  );
  const bv1 = xaAirOptLicmVecAppend(bv0, 0n, al_len(bv0), extra, null);
  return xaAirOptLvAvx2Eff(xaAirOptRebuildFn(fn, bv1));
}

/** Structural matcher for R19-1 -> match list (27 elems) or nil. */
// local
/** @param {readonly unknown[]} blks @param {bigint} nb */
function xaAirR19veMatch(fn, blks, nb) {
  const vt = xaAirFnValtbl(fn);
  const bi = xaAirFnBlkidx(fn);
  const pri = xaAirOptBlksPri(blks, bi);
  const predsM = nth(0n, pri);
  const defM = nth(0n, xaAirR1ScanBlks(blks, 0n, nb, new Map(), new Map(), new Map(), new Map()));
  const b0 = al_vec_ref(blks, 0n);
  const t0 = xaAirBlkTerm(b0);
  if ((!((nb >= 8n) &&
    (xaListLen(nth(1n, pri)) === nb) &&
    (!(t0 === null)) &&
    al_equal(al_str(xaAirTermOp(t0)), "jump") &&
    (xaAirTermAttrs(t0) === null) &&
    (xaListLen(xaAirTermArgs(t0)) === 1n) &&
    al_eq(xaAirVOpTag(head(xaAirTermArgs(t0))), sym("blk-ref"))))) {
    return null;
  } else {
    const hOut = (bi.get(al_str(xaAirVOpArg1(head(xaAirTermArgs(t0))))) ?? null);
    if (((hOut === null) || (hOut === 0n))) {
      return null;
    } else {
      const bHout = al_vec_ref(blks, hOut);
      const psOut = xaAirBlkParams(bHout);
      const ivH = xaAirBlkInsts(bHout);
      const th = xaAirBlkTerm(bHout);
      const kh = al_len(ivH);
      const invM = xaAirR19veBlkDefset(b0, xaAirR18alPnames(xaAirFnParams(fn), new Map()));
      if ((!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(bHout), "loop-header")) &&
        pairp(psOut) &&
        pairp(tail(psOut)) &&
        (!(th === null)) &&
        al_equal(al_str(xaAirTermOp(th)), "br") &&
        (xaAirTermAttrs(th) === null) &&
        (xaListLen(xaAirTermArgs(th)) === 3n) &&
        ((kh === 1n) || (kh === 2n))))) {
        return null;
      } else {
        const p0Nm = xaAirVParamName(head(psOut));
        const p0Ty = al_str(xaAirVParamType(head(psOut)));
        const xValP = (
          al_bool((kh === 2n)) &&
          (
            al_equal(p0Ty, "val") &&
            (
              al_equal(al_str(xaAirInstOp(al_vec_ref(ivH, 0n))), "l.val.bits") &&
              (
                al_eq(xaAirVOpTag(head(xaAirInstArgs(al_vec_ref(ivH, 0n)))), sym("var")) &&
                al_equal(xaAirVOpArg1(head(xaAirInstArgs(al_vec_ref(ivH, 0n)))), p0Nm)
              )
            )
          )
        );
        const xnm = (al_truthy(xValP) ? xaAirVDstName(head(xaAirInstDsts(al_vec_ref(ivH, 0n)))) : (((kh === 1n) && al_equal(p0Ty, "i64")) ? p0Nm : ""));
        const ci = al_vec_ref(ivH, al_wrap((kh - 1n)));
        const cas = xaAirInstArgs(ci);
        const thas = xaAirTermArgs(th);
        const seedRef = nth(2n, thas);
        const exitRef = nth(1n, thas);
        if ((!((al_len(xnm) > 0n) &&
          al_equal(al_str(xaAirInstOp(ci)), "l.ge") &&
          (xaListLen(cas) === 2n) &&
          al_eq(xaAirVOpTag(nth(0n, cas)), sym("var")) &&
          al_equal(xaAirVOpArg1(nth(0n, cas)), xnm) &&
          al_eq(xaAirVOpTag(nth(1n, cas)), sym("var")) &&
          invM.has(xaAirVOpArg1(nth(1n, cas))) &&
          al_eq(xaAirVOpTag(nth(0n, thas)), sym("var")) &&
          al_equal(xaAirVOpArg1(nth(0n, thas)), xaAirVDstName(head(xaAirInstDsts(ci)))) &&
          (xaAirVOpArg2(exitRef) === null) &&
          (xaAirVOpArg2(seedRef) === null)))) {
          return null;
        } else {
          return xaAirR19veMatchInner(fn, blks, nb, vt, bi, predsM, defM, invM, hOut, (bi.get(al_str(xaAirVOpArg1(seedRef))) ?? null), xnm, xValP, xaAirVOpArg1(nth(1n, cas)));
        }
      }
    }
  }
}

// local
/** @param {readonly unknown[]} blks @param {bigint} nb @param {bigint} hOut @param {string} xnm @param {string} limV */
function xaAirR19veMatchInner(fn, blks, nb, vt, bi, predsM, defM, invM, hOut, seedB, xnm, xValP, limV) {
  if (((seedB === null) || (!(xaListLen((predsM.get(seedB) ?? null)) === 1n)))) {
    return null;
  } else {
    const bSeed = al_vec_ref(blks, seedB);
    const siv = xaAirBlkInsts(bSeed);
    const ts = xaAirBlkTerm(bSeed);
    if ((!((xaAirBlkParams(bSeed) === null) &&
      al_truthy(xaAirR19veIvOkP(siv, 0n, al_len(siv), sym("seed"))) &&
      (!(ts === null)) &&
      al_equal(al_str(xaAirTermOp(ts)), "jump") &&
      (xaAirTermAttrs(ts) === null)))) {
      return null;
    } else {
      const tntM = xaAirR19veSeedTaint(siv, 0n, al_len(siv), xnm, invM, new Map(), new Map());
      const nxt0 = (bi.get(al_str(xaAirVOpArg1(head(xaAirTermArgs(ts))))) ?? null);
      const isHin0 = (
        (!(nxt0 === null))
          ? xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(blks, nxt0)), "loop-header")
          : null
      );
      const inPre = (
        al_truthy(isHin0)
          ? -1n
          : (((!(nxt0 === null)) && (xaListLen((predsM.get(nxt0) ?? null)) === 1n)) ? nxt0 : -1n)
      );
      const hIn = (al_truthy(isHin0) ? nxt0 : ((inPre >= 0n) ? (() => {
        const tp = xaAirBlkTerm(al_vec_ref(blks, inPre));
        if (((!(tp === null)) &&
          al_equal(al_str(xaAirTermOp(tp)), "jump") &&
          (xaAirTermAttrs(tp) === null) &&
          al_truthy(xaAirR19veIvOkP(xaAirBlkInsts(al_vec_ref(blks, inPre)), 0n, al_len(xaAirBlkInsts(al_vec_ref(blks, inPre))), sym("seed"))))) {
          return (bi.get(al_str(xaAirVOpArg1(head(xaAirTermArgs(tp))))) ?? null);
        } else {
          return null;
        }
      })() : null));
      if (((tntM === null) || (hIn === null) || (!(xaListLen((predsM.get(hIn) ?? null)) === 2n)))) {
        return null;
      } else {
        const bHin = al_vec_ref(blks, hIn);
        const hps = xaAirBlkParams(bHin);
        const hiv = xaAirBlkInsts(bHin);
        const th = xaAirBlkTerm(bHin);
        const ivI = xaAirR19veHinIvIdx(hps, 0n, -1n);
        const inPreBlk = ((inPre >= 0n) ? al_vec_ref(blks, inPre) : bSeed);
        const hInits = xaAirVOpArg2(head(xaAirTermArgs(xaAirBlkTerm(inPreBlk))));
        const iv0Op = (((ivI >= 0n) && (xaListLen(hInits) === xaListLen(hps))) ? nth(ivI, hInits) : null);
        if ((!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(bHin), "loop-header")) &&
          (ivI >= 0n) &&
          (xaListLen(hps) >= 2n) &&
          (xaListLen(hps) <= 7n) &&
          (!(iv0Op === null)) &&
          al_eq(xaAirVOpTag(iv0Op), sym("imm-i")) &&
          al_truthy(xaAirS3FixnumP(xaAirVOpArg1(iv0Op))) &&
          (al_len(hiv) === 1n) &&
          al_equal(al_str(xaAirInstOp(al_vec_ref(hiv, 0n))), "l.ge") &&
          (!(th === null)) &&
          al_equal(al_str(xaAirTermOp(th)), "br") &&
          (xaAirTermAttrs(th) === null)))) {
          return null;
        } else {
          const ivNm = xaAirVParamName(nth(ivI, hps));
          const iv0 = xaAirVOpArg1(iv0Op);
          const hcas = xaAirInstArgs(al_vec_ref(hiv, 0n));
          const htas = xaAirTermArgs(th);
          const limExB = (bi.get(al_str(xaAirVOpArg1(nth(1n, htas)))) ?? null);
          const inBody = (bi.get(al_str(xaAirVOpArg1(nth(2n, htas)))) ?? null);
          if ((!(al_eq(xaAirVOpTag(nth(0n, hcas)), sym("var")) &&
            al_equal(xaAirVOpArg1(nth(0n, hcas)), ivNm) &&
            al_eq(xaAirVOpTag(nth(1n, hcas)), sym("imm-i")) &&
            al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, hcas)))) &&
            (xaAirVOpArg1(nth(1n, hcas)) > iv0) &&
            al_eq(xaAirVOpTag(nth(0n, htas)), sym("var")) &&
            al_equal(xaAirVOpArg1(nth(0n, htas)), xaAirVDstName(head(xaAirInstDsts(al_vec_ref(hiv, 0n))))) &&
            (!(limExB === null)) &&
            (!(inBody === null)) &&
            (xaListLen((predsM.get(limExB) ?? null)) === 1n) &&
            (xaListLen((predsM.get(inBody) ?? null)) === 1n)))) {
            return null;
          } else {
            return xaAirR19veMatchBody(fn, blks, nb, vt, bi, predsM, defM, invM, hOut, seedB, inPre, hIn, limExB, inBody, xnm, xValP, limV, ivI, ivNm, iv0, xaAirVOpArg1(nth(1n, hcas)), hInits, tntM);
          }
        }
      }
    }
  }
}

/** Verify every non-`iv` `h-in` init arg is a `'var` and every `in-pre` inst/init-arg avoids `in-pre`'s own params. */
// local
/** @returns {boolean} */
function xaAirR19veAllVarsP(ops) {
  if ((ops === null)) {
    return true;
  } else if (al_eq(xaAirVOpTag(head(ops)), sym("var"))) {
    return xaAirR19veAllVarsP(tail(ops));
  } else {
    return null;
  }
}

/**
 * Require every `l.bitcast` inside `in-body` to be strictly a constant `(l.bitcast (type f64) (i K))`
 * with ZERO variable operands (never lane-varying or referencing non-dominating scalar `H_in` params!).
 */
// local
/** @param {readonly unknown[]} iv @param {bigint} i @param {bigint} n @returns {boolean} */
function xaAirR19veBitcastImmOkP(iv, i, n) {
  if ((i >= n)) {
    return true;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    if ((al_equal(op, "l.bitcast") &&
      (!((xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
        al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "f64") &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")))))) {
      return null;
    } else {
      return xaAirR19veBitcastImmOkP(iv, al_wrap((i + 1n)), n);
    }
  }
}

// local
/** @param {readonly unknown[]} blks @param {bigint} inPre @returns {boolean} */
function xaAirR19veInpreCleanP(blks, inPre, hInits, invM, seedUntM) {
  const ipBlk = ((inPre >= 0n) ? al_vec_ref(blks, inPre) : null);
  const ipPs = ((ipBlk === null) ? new Map() : xaAirR18alPnames(xaAirBlkParams(ipBlk), new Map()));
  const iv = ((ipBlk === null) ? null : xaAirBlkInsts(ipBlk));
  return (
    al_truthy(((ipBlk === null) ? true : xaAirR19veIvNoForbP(iv, 0n, al_len(iv), ipPs)))
      ? (
        al_truthy(xaAirR19veOpsNoForbP(hInits, ipPs))
          ? ((ipBlk === null) ? true : xaAirR19veUntOpsOkP(iv, 0n, al_len(iv), invM, seedUntM))
          : null
      )
      : null
  );
}

// local
/** @param {readonly unknown[]} iv @param {bigint} i @param {bigint} n @returns {boolean} */
function xaAirR19veUntOpsOkP(iv, i, n, invM, locM) {
  if ((i >= n)) {
    return true;
  } else {
    const ins = al_vec_ref(iv, i);
    const dnm = xaAirVDstName(head(xaAirInstDsts(ins)));
    if (al_truthy(xaAirR19veOpsInP(xaAirInstArgs(ins), invM, locM, ""))) {
      return xaAirR19veUntOpsOkP(iv, al_wrap((i + 1n)), n, invM, mapPut(locM, dnm, true));
    } else {
      return null;
    }
  }
}

// local
/** @param {readonly unknown[]} iv @param {bigint} i @param {bigint} n */
function xaAirR19veUntSet(iv, i, n, tntM, m) {
  if ((i >= n)) {
    return m;
  } else {
    const dnm = xaAirVDstName(head(xaAirInstDsts(al_vec_ref(iv, i))));
    return xaAirR19veUntSet(iv, al_wrap((i + 1n)), n, tntM, (tntM.has(dnm) ? m : mapPut(m, dnm, true)));
  }
}

// local
/** @param {readonly unknown[]} blks @param {bigint} nb @param {bigint} hOut @param {bigint} seedB @param {bigint} inPre @param {bigint} hIn @param {bigint} limExB @param {bigint} inBody @param {string} xnm @param {string} limV @param {bigint} ivI @param {string} ivNm @param {bigint} iv0 @param {bigint} ivLim */
function xaAirR19veMatchBody(fn, blks, nb, vt, bi, predsM, defM, invM, hOut, seedB, inPre, hIn, limExB, inBody, xnm, xValP, limV, ivI, ivNm, iv0, ivLim, hInits, tntM) {
  const bIb = al_vec_ref(blks, inBody);
  const ibv = xaAirBlkInsts(bIb);
  const ibk = al_len(ibv);
  const tib = xaAirBlkTerm(bIb);
  if ((!((xaAirBlkParams(bIb) === null) &&
    (ibk >= 2n) &&
    (ibk <= 24n) &&
    al_truthy(xaAirR19veIvOkP(ibv, 0n, al_wrap((ibk - 1n)), sym("in"))) &&
    al_truthy(xaAirR19veBitcastImmOkP(ibv, 0n, al_wrap((ibk - 1n)))) &&
    (!(tib === null)) &&
    al_equal(al_str(xaAirTermOp(tib)), "br") &&
    (xaAirTermAttrs(tib) === null)))) {
    return null;
  } else {
    const fci = al_vec_ref(ibv, al_wrap((ibk - 1n)));
    const fcas = xaAirInstArgs(fci);
    const fcOk = (
      al_equal(al_str(xaAirInstOp(fci)), "l.fcmp") &&
      (
        al_bool((xaListLen(fcas) === 3n)) &&
        (
          al_eq(xaAirVOpTag(nth(0n, fcas)), sym("imm-sym")) &&
          (
            (
              al_equal(al_str(xaAirVOpArg1(nth(0n, fcas))), "ogt") ||
              al_equal(al_str(xaAirVOpArg1(nth(0n, fcas))), "olt")
            ) &&
            (
              al_eq(xaAirVOpTag(nth(1n, fcas)), sym("var")) &&
              (
                al_eq(xaAirVOpTag(nth(2n, fcas)), sym("var")) &&
                (
                  al_equal(al_str(xaAirVOpType(nth(1n, fcas), vt)), "f64") &&
                  (
                    al_equal(al_str(xaAirVOpType(nth(2n, fcas), vt)), "f64") &&
                    (
                      al_eq(xaAirVOpTag(nth(0n, xaAirTermArgs(tib))), sym("var")) &&
                      al_equal(xaAirVOpArg1(nth(0n, xaAirTermArgs(tib))), xaAirVDstName(head(xaAirInstDsts(fci))))
                    )
                  )
                )
              )
            )
          )
        )
      )
    );
    const escExB = (al_truthy(fcOk) ? (bi.get(al_str(xaAirVOpArg1(nth(1n, xaAirTermArgs(tib))))) ?? null) : null);
    const inLatch = (al_truthy(fcOk) ? (bi.get(al_str(xaAirVOpArg1(nth(2n, xaAirTermArgs(tib))))) ?? null) : null);
    if (((escExB === null) ||
      (inLatch === null) ||
      (!(xaListLen((predsM.get(escExB) ?? null)) === 1n)) ||
      (!(xaListLen((predsM.get(inLatch) ?? null)) === 1n)))) {
      return null;
    } else {
      const bIl = al_vec_ref(blks, inLatch);
      const ilv = xaAirBlkInsts(bIl);
      const til = xaAirBlkTerm(bIl);
      const ilAs = (
        ((xaAirBlkParams(bIl) === null) &&
          (al_len(ilv) === 1n) &&
          (!(til === null)) &&
          al_equal(al_str(xaAirTermOp(til)), "jump") &&
          (xaAirTermAttrs(til) === null) &&
          al_equal(al_str(xaAirVOpArg1(head(xaAirTermArgs(til)))), al_str(xaAirBlkName(al_vec_ref(blks, hIn)))))
          ? xaAirVOpArg2(head(xaAirTermArgs(til)))
          : null
      );
      const ivStep = (pairp(ilAs) ? xaAirR19veNextXStep(nth(ivI, ilAs), ivNm, null, defM, new Map()) : -1n);
      const tLex = xaAirBlkTerm(al_vec_ref(blks, limExB));
      const postB = (
        ((!(tLex === null)) && al_equal(al_str(xaAirTermOp(tLex)), "jump"))
          ? (bi.get(al_str(xaAirVOpArg1(head(xaAirTermArgs(tLex))))) ?? null)
          : null
      );
      const postNm = ((postB === null) ? "" : al_str(xaAirBlkName(al_vec_ref(blks, postB))));
      const limEx = ((postB === null) ? null : xaAirR19veConstExit(al_vec_ref(blks, limExB), postNm));
      const escEx = ((postB === null) ? null : xaAirR19veConstExit(al_vec_ref(blks, escExB), postNm));
      if (((ivStep <= 0n) ||
        (ivStep > 65536n) ||
        (iv0 < -1048576n) ||
        (ivLim > 1048576n) ||
        (limEx === null) ||
        (escEx === null) ||
        (!(xaListLen(xaAirBlkParams(al_vec_ref(blks, postB))) === 1n)) ||
        (!(xaListLen((predsM.get(postB) ?? null)) === 2n)))) {
        return null;
      } else {
        const hinLoc = xaAirR18alPnames(xaAirBlkParams(al_vec_ref(blks, hIn)), new Map());
        const ibLoc = xaAirR19veIvDefset(ibv, 0n, al_wrap((ibk - 1n)), hinLoc);
        const sInits = xaAirR19veDropNth(hInits, 0n, ivI, null);
        const sLatch = xaAirR19veDropNth(ilAs, 0n, ivI, null);
        const seedUnt = xaAirR19veUntSet(xaAirBlkInsts(al_vec_ref(blks, seedB)), 0n, al_len(xaAirBlkInsts(al_vec_ref(blks, seedB))), tntM, new Map());
        const e0 = (
          (al_truthy(xaAirR19veAllVarsP(sInits)) &&
            al_truthy(xaAirR19veAllVarsP(sLatch)) &&
            al_truthy(xaAirR19veInpreCleanP(blks, inPre, sInits, invM, seedUnt)))
            ? xaAirR19veInExtIv(ibv, 0n, al_wrap((ibk - 1n)), hinLoc, tntM, vt, null, null)
            : null
        );
        const e1 = (
          (e0 === null)
            ? null
            : xaAirR19veInExtOps([nth(1n, fcas), nth(2n, fcas)], ibLoc, tntM, vt, head(e0), tail(e0))
        );
        const e1b = ((e1 === null) ? null : xaAirR19veInExtOps(sLatch, ibLoc, tntM, vt, head(e1), tail(e1)));
        const e2 = ((e1b === null) ? null : xaAirR19veInExtOps(sInits, new Map(), tntM, vt, head(e1b), tail(e1b)));
        const forbB = mapPut(mapPut(mapPut(mapPut(mapPut(mapPut(mapPut(mapPut(new Map(), 0n, true), seedB, true), inPre, true), hIn, true), inBody, true), inLatch, true), limExB, true), escExB, true);
        const pBlks = (
          ((e2 === null) || (head(e2) === null))
            ? null
            : xaAirR19vePostDag([postB], blks, bi, hOut, forbB, new Map(), null)
        );
        const forbV = xaAirR19veForbVars(blks, [seedB, hIn, inBody, inLatch, limExB, escExB], ((inPre >= 0n) ? xaAirR19veBlkDefset(al_vec_ref(blks, inPre), new Map()) : new Map()));
        const p0Fix = (
          (!al_truthy(xValP))
            ? true
            : xaAirVHasFactP(xaAirVParamFacts(head(xaAirBlkParams(al_vec_ref(blks, hOut)))), "fix")
        );
        const step = (
          (al_truthy(p0Fix) &&
            pairp(pBlks) &&
            al_truthy(xaAirR19vePostAcycP(pBlks, blks, bi, hOut, postB)) &&
            al_truthy(xaAirR19vePostVarsOkP(pBlks, blks, forbV)))
            ? xaAirR19vePostStep(pBlks, blks, al_str(xaAirBlkName(al_vec_ref(blks, hOut))), xnm, xValP, defM, invM, 0n)
            : -1n
        );
        if (((step <= 0n) || (step > 65536n) || (al_truthy(xValP) && (!((step & 7n) === 0n))))) {
          return null;
        } else {
          return [
            0n,
            hOut,
            seedB,
            inPre,
            hIn,
            inBody,
            inLatch,
            limEx,
            escEx,
            postB,
            pBlks,
            xnm,
            xValP,
            limV,
            step,
            ivI,
            iv0,
            ivLim,
            ivStep,
            al_str(xaAirVOpArg1(nth(0n, fcas))),
            nth(1n, fcas),
            nth(2n, fcas),
            head(e2),
            tail(e2),
            tntM,
            defM,
            invM
          ];
        }
      }
    }
  }
}

// local
/** @param {bigint} j @param {bigint} skip */
function xaAirR19veDropNth(xs, j, skip, acc) {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaAirR19veDropNth(tail(xs), al_wrap((j + 1n)), skip, ((j === skip) ? acc : cons(head(xs), acc)));
  }
}

// local
/** @param {readonly unknown[]} blks */
function xaAirR19veForbVars(blks, bs, m) {
  if ((bs === null)) {
    return m;
  } else {
    return xaAirR19veForbVars(blks, tail(bs), xaAirR19veBlkDefset(al_vec_ref(blks, head(bs)), m));
  }
}

function xaAirOptR19SimdEarlyExitFn(fn) {
  const at = xaAirFnAttrs(fn);
  const blks = xaAirFnBlocks(fn);
  const nb = al_len(blks);
  const bi = xaAirFnBlkidx(fn);
  const vt = xaAirFnValtbl(fn);
  if (((!al_truthy(xaAirOptLoopEnabledP(fn))) ||
    (nb < 8n) ||
    (nb > 48n) ||
    al_truthy(xaAirVHasAttrP(at, "opt-size")) ||
    al_truthy(xaAirVHasAttrP(at, "wproof-body")) ||
    al_truthy(xaAirVHasAttrP(at, "ffi-export")) ||
    al_truthy(xaAirOptLvAvx2P(fn)) ||
    al_truthy(xaAirOptHasHandlerP(blks, 0n, nb)) ||
    (!(al_truthy(xaAirOptBwPfxFreeM(bi, "_r19")))) ||
    (!(al_truthy(xaAirOptBwPfxFreeM(vt, "_r19")))))) {
    return fn;
  } else {
    const m = xaAirR19veMatch(fn, blks, nb);
    if ((m === null)) {
      return fn;
    } else {
      const out = xaAirOptLCfgDce(xaAirR19veEmit(fn, blks, nb, m));
      if (al_truthy(xaAirOptLoopFnOkP(out))) {
        return out;
      } else {
        return fn;
      }
    }
  }
}

// local
function xaAirR20AddNnBuild(ks, defM, m) {
  if ((ks === null)) {
    return m;
  } else {
    const r = head(ks);
    const ins = (defM.get(r) ?? null);
    const op = ((ins === null) ? "" : al_str(xaAirInstOp(ins)));
    const as = ((ins === null) ? null : xaAirInstArgs(ins));
    if ((al_equal(op, "l.add") && (xaListLen(as) === 2n))) {
      const a0 = nth(0n, as);
      const a1 = nth(1n, as);
      const pr = ((al_eq(xaAirVOpTag(a0), sym("var")) &&
        al_eq(xaAirVOpTag(a1), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(a1))) &&
        (xaAirVOpArg1(a1) > 0n) &&
        (xaAirVOpArg1(a1) <= 65536n)) ? cons(xaAirVOpArg1(a0), xaAirVOpArg1(a1)) : ((al_eq(xaAirVOpTag(a1), sym("var")) &&
        al_eq(xaAirVOpTag(a0), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(a0))) &&
        (xaAirVOpArg1(a0) > 0n) &&
        (xaAirVOpArg1(a0) <= 65536n)) ? cons(xaAirVOpArg1(a1), xaAirVOpArg1(a0)) : null));
      if ((pr === null)) {
        return xaAirR20AddNnBuild(tail(ks), defM, m);
      } else {
        const k = (head(pr) + (":" + al_str(tail(pr))));
        const prev = (m.get(k) ?? null);
        return xaAirR20AddNnBuild(tail(ks), defM, mapPut(m, k, cons(r, prev)));
      }
    } else {
      return xaAirR20AddNnBuild(tail(ks), defM, m);
    }
  }
}

function xaAirR20AddNnMap(nnM, defM) {
  return xaAirR20AddNnBuild(mapKeys(nnM), defM, new Map());
}

// local
/** @param {bigint} b @param {bigint} nb @param {bigint} endB @returns {boolean} */
function xaAirR20AddNnCheck(rs, b, nnM, idom, nb, endB) {
  if ((rs === null)) {
    return null;
  } else {
    const r = head(rs);
    const ub = xaAirR17sfDomUb((nnM.get(r) ?? null), b, idom, nb, -1n);
    if (((ub >= 0n) &&
      (ub <= 268435456n) &&
      (al_wrap((11n + al_wrap((al_wrap((4n * ub)) + 4n)))) <= endB))) {
      return true;
    } else {
      return xaAirR20AddNnCheck(tail(rs), b, nnM, idom, nb, endB);
    }
  }
}

/** @param {string} idx @param {bigint} xo @param {bigint} b @param {bigint} endB @param {bigint} nb @returns {boolean} */
function xaAirR20AddNnInboundsP(idx, xo, b, endB, nnM, addNnM, idom, nb) {
  if (((xo <= 11n) || (!((al_wrap((xo - 11n)) & 3n) === 0n)))) {
    return null;
  } else {
    const c = (al_wrap((xo - 11n)) >> 2n);
    const rs = (addNnM.get((idx + (":" + al_str(c)))) ?? null);
    if ((rs === null)) {
      return null;
    } else {
      return xaAirR20AddNnCheck(rs, b, nnM, idom, nb, endB);
    }
  }
}

// local
/** @param {string} op @returns {boolean} */
function xaAirR20ddPureLdP(op) {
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
                      al_equal(op, "l.shr") ||
                      (
                        al_equal(op, "l.lshr") ||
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
                                                    (al_equal(op, "l.ugt") || (al_equal(op, "l.uge") || al_equal(op, "l.select")))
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

// local
/** @param {readonly unknown[]} iv @param {bigint} i @param {bigint} n */
function xaAirR20ddIvInfo(iv, i, n, hasLd, hasSt) {
  if ((i >= n)) {
    return cons(hasLd, hasSt);
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    if ((!al_truthy(xaAirR20ddPureLdP(op)))) {
      return null;
    } else {
      return xaAirR20ddIvInfo(iv, al_wrap((i + 1n)), n, (al_truthy(hasLd) ? hasLd : (al_equal(op, "l.load") || al_equal(op, "l.loadx"))), (al_truthy(hasSt) ? hasSt : null));
    }
  }
}

// local
/** @param {readonly unknown[]} iv @param {bigint} i @param {bigint} n @returns {boolean} */
function xaAirR20ddHasStP(iv, i, n) {
  if ((i >= n)) {
    return null;
  } else {
    const op = al_str(xaAirInstOp(al_vec_ref(iv, i)));
    if ((al_equal(op, "l.store") || al_equal(op, "l.storex"))) {
      return true;
    } else {
      return xaAirR20ddHasStP(iv, al_wrap((i + 1n)), n);
    }
  }
}

// local
/** @param {readonly unknown[]} iv @param {bigint} i @param {bigint} n */
function xaAirR20ddCollectDefs(ps, iv, i, n, m) {
  if (pairp(ps)) {
    return xaAirR20ddCollectDefs(tail(ps), iv, i, n, mapPut(m, xaAirVParamName(head(ps)), true));
  } else if ((i >= n)) {
    return m;
  } else {
    const ds = xaAirInstDsts(al_vec_ref(iv, i));
    return xaAirR20ddCollectDefs(null, iv, al_wrap((i + 1n)), n, (pairp(ds) ? mapPut(m, xaAirVDstName(head(ds)), true) : m));
  }
}

// local
/** @returns {boolean} */
function xaAirR20ddOpsNoDefP(ops, dm) {
  if ((ops === null)) {
    return true;
  } else {
    const a = head(ops);
    const tg = xaAirVOpTag(a);
    if ((al_eq(tg, sym("var")) && dm.has(xaAirVOpArg1(a)))) {
      return null;
    } else if (al_eq(tg, sym("blk-ref"))) {
      return xaAirR20ddOpsNoDefP(xaAppendFast(xaAirVOpArg2(a), tail(ops)), dm);
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirR20ddOpsNoDefP(cons(nth(2n, a), tail(ops)), dm);
    } else {
      return xaAirR20ddOpsNoDefP(tail(ops), dm);
    }
  }
}

/** True when no `("len-of" v)` fact in `fs` references a variable in `dm`. */
// local
/** @returns {boolean} */
function xaAirR20ddFactsNoDefP(fs, dm) {
  if ((fs === null)) {
    return true;
  } else if ((pairp(head(fs)) &&
    al_equal(head(head(fs)), "len-of") &&
    pairp(tail(head(fs))) &&
    dm.has(nth(1n, head(fs))))) {
    return null;
  } else {
    return xaAirR20ddFactsNoDefP(tail(fs), dm);
  }
}

/** True when no block parameter in `ps` carries a `("len-of" v)` fact referencing `dm`. */
// local
/** @returns {boolean} */
function xaAirR20ddParamsNoDefP(ps, dm) {
  if ((ps === null)) {
    return true;
  } else if (al_truthy(xaAirR20ddFactsNoDefP(xaAirVParamFacts(head(ps)), dm))) {
    return xaAirR20ddParamsNoDefP(tail(ps), dm);
  } else {
    return null;
  }
}

// local
/** @param {readonly unknown[]} iv @param {bigint} i @param {bigint} n @returns {boolean} */
function xaAirR20ddIvNoDefP(iv, i, n, dm) {
  if ((i >= n)) {
    return true;
  } else {
    const ins = al_vec_ref(iv, i);
    if ((al_truthy(xaAirR20ddOpsNoDefP(xaAirInstArgs(ins), dm)) &&
      al_truthy(xaAirR20ddFactsNoDefP(xaAirInstFacts(ins), dm)))) {
      return xaAirR20ddIvNoDefP(iv, al_wrap((i + 1n)), n, dm);
    } else {
      return null;
    }
  }
}

// local
/** @param {readonly unknown[]} blks @param {bigint} b @param {bigint} nb @param {bigint} d1 @param {bigint} d2 @returns {boolean} */
function xaAirR20ddDefsLocalP(blks, b, nb, d1, d2, dm) {
  if ((b >= nb)) {
    return true;
  } else if (((b === d1) || (b === d2))) {
    return xaAirR20ddDefsLocalP(blks, al_wrap((b + 1n)), nb, d1, d2, dm);
  } else {
    const blk = al_vec_ref(blks, b);
    const iv = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    if ((al_truthy(xaAirR20ddParamsNoDefP(xaAirBlkParams(blk), dm)) &&
      al_truthy(xaAirR20ddIvNoDefP(iv, 0n, al_len(iv), dm)) &&
      ((tm === null) || al_truthy(xaAirR20ddOpsNoDefP(xaAirTermArgs(tm), dm))))) {
      return xaAirR20ddDefsLocalP(blks, al_wrap((b + 1n)), nb, d1, d2, dm);
    } else {
      return null;
    }
  }
}

/**
 * Find the unique SSA def of `D` used outside `D` (returning `'none` if 0, var-name str if 1 used ONLY inside
 * sole-pred successor `d2` and NOT in `D`'s other branch args, or `'many` if >= 2 or used outside `d2`).
 */
// local
function xaAirR20ddOpsExtDef(ops, dm, found) {
  if ((ops === null)) {
    return found;
  } else {
    const a = head(ops);
    const tg = xaAirVOpTag(a);
    if ((al_eq(tg, sym("var")) && dm.has(xaAirVOpArg1(a)))) {
      const v = xaAirVOpArg1(a);
      if (al_eq(found, sym("none"))) {
        return xaAirR20ddOpsExtDef(tail(ops), dm, v);
      } else if ((stringp(found) && al_equal(found, v))) {
        return xaAirR20ddOpsExtDef(tail(ops), dm, found);
      } else {
        return sym("many");
      }
    } else if (al_eq(tg, sym("blk-ref"))) {
      return xaAirR20ddOpsExtDef(xaAppendFast(xaAirVOpArg2(a), tail(ops)), dm, found);
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirR20ddOpsExtDef(cons(nth(2n, a), tail(ops)), dm, found);
    } else {
      return xaAirR20ddOpsExtDef(tail(ops), dm, found);
    }
  }
}

/** Track any `("len-of" v)` fact referent in `dm` into the unique-external-def lattice (`'none`, var-str, `'many`). */
// local
function xaAirR20ddFactsExtDef(fs, dm, found) {
  if ((fs === null)) {
    return found;
  } else {
    const f = head(fs);
    if ((pairp(f) && al_equal(head(f), "len-of") && pairp(tail(f)) && dm.has(nth(1n, f)))) {
      const v = nth(1n, f);
      if (al_eq(found, sym("none"))) {
        return xaAirR20ddFactsExtDef(tail(fs), dm, v);
      } else if ((stringp(found) && al_equal(found, v))) {
        return xaAirR20ddFactsExtDef(tail(fs), dm, found);
      } else {
        return sym("many");
      }
    } else {
      return xaAirR20ddFactsExtDef(tail(fs), dm, found);
    }
  }
}

// local
/** @param {readonly unknown[]} iv @param {bigint} i @param {bigint} n */
function xaAirR20ddIvExtDef(iv, i, n, dm, found) {
  if ((i >= n)) {
    return found;
  } else {
    const ins = al_vec_ref(iv, i);
    const f1 = xaAirR20ddOpsExtDef(xaAirInstArgs(ins), dm, found);
    const f2 = (al_eq(f1, sym("many")) ? sym("many") : xaAirR20ddFactsExtDef(xaAirInstFacts(ins), dm, f1));
    if (al_eq(f2, sym("many"))) {
      return sym("many");
    } else {
      return xaAirR20ddIvExtDef(iv, al_wrap((i + 1n)), n, dm, f2);
    }
  }
}

// local
function xaAirR20ddBlkExtDef(blk, dm, found) {
  const iv = xaAirBlkInsts(blk);
  const tm = xaAirBlkTerm(blk);
  const f1 = xaAirR20ddIvExtDef(iv, 0n, al_len(iv), dm, found);
  if ((al_eq(f1, sym("many")) || (tm === null))) {
    return f1;
  } else {
    return xaAirR20ddOpsExtDef(xaAirTermArgs(tm), dm, f1);
  }
}

// local
/** @param {bigint} cand @param {bigint} d1 @param {readonly unknown[]} blks @param {bigint} nb */
function xaAirR20ddTryD2Param(cand, d1, blks, nb, predsM, it, dm1, otherRef) {
  if (((cand === null) || (cand <= 0n) || (cand === d1))) {
    return null;
  } else {
    const blk = al_vec_ref(blks, cand);
    const at = xaAirBlkAttrs(blk);
    const ps = (predsM.get(cand) ?? null);
    if ((pairp(ps) &&
      (tail(ps) === null) &&
      (head(ps) === d1) &&
      (xaAirBlkParams(blk) === null) &&
      (!(al_truthy(xaAirVHasAttrP(at, "handler")))) &&
      (!(al_truthy(xaAirVHasAttrP(at, "cold")))) &&
      (!it.has(al_str(xaAirBlkName(blk)))) &&
      al_truthy(xaAirR20ddDefsLocalP(blks, 0n, nb, d1, cand, dm1)) &&
      al_truthy(xaAirR20ddOpsNoDefP(xaAirVOpArg2(otherRef), dm1)))) {
      const v = xaAirR20ddBlkExtDef(blk, dm1, sym("none"));
      if (stringp(v)) {
        return cons(cand, v);
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

// local
/** @param {bigint} d1 @param {bigint} d2 @param {string} d1nm @param {readonly unknown[]} blks */
function xaAirR20ddFindStPreds(ps, d1, d2, d1nm, blks, acc) {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const p = head(ps);
    const blk = al_vec_ref(blks, p);
    const at = xaAirBlkAttrs(blk);
    const tm = xaAirBlkTerm(blk);
    const tas = ((tm === null) ? null : xaAirTermArgs(tm));
    const ok = (
      (!(p === d1))
        ? (
          (!(p === d2))
            ? (
              (!(al_truthy(xaAirVHasAttrP(at, "cold"))))
                ? (
                  (!(al_truthy(xaAirVHasAttrP(at, "handler"))))
                    ? (
                      (!(tm === null))
                        ? (
                          al_equal(al_str(xaAirTermOp(tm)), "jump")
                            ? (
                              (xaAirTermAttrs(tm) === null)
                                ? (
                                  (xaListLen(tas) === 1n)
                                    ? (
                                      al_eq(xaAirVOpTag(head(tas)), sym("blk-ref"))
                                        ? (
                                          al_equal(al_str(xaAirVOpArg1(head(tas))), d1nm)
                                            ? xaAirR20ddHasStP(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)))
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
    return xaAirR20ddFindStPreds(tail(ps), d1, d2, d1nm, blks, (al_truthy(ok) ? cons(p, acc) : acc));
  }
}

// local
/** @param {readonly unknown[]} blks @param {bigint} b @param {bigint} nb */
function xaAirR20ddFindCand(blks, b, nb, bi, predsM, it) {
  if ((b >= nb)) {
    return null;
  } else {
    const blk = al_vec_ref(blks, b);
    const at = xaAirBlkAttrs(blk);
    const iv = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const tas = ((tm === null) ? null : xaAirTermArgs(tm));
    const bnm = al_str(xaAirBlkName(blk));
    const ps = (predsM.get(b) ?? null);
    if ((!((b > 0n) &&
      pairp(ps) &&
      pairp(tail(ps)) &&
      (xaListLen(ps) <= 64n) &&
      (al_len(iv) >= 1n) &&
      (al_len(iv) <= 8n) &&
      (!(al_truthy(xaAirVHasAttrP(at, "handler")))) &&
      (!(al_truthy(xaAirVHasAttrP(at, "cold")))) &&
      (!it.has(bnm)) &&
      (!(tm === null)) &&
      al_equal(al_str(xaAirTermOp(tm)), "br") &&
      (xaAirTermAttrs(tm) === null) &&
      (xaListLen(tas) === 3n) &&
      al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")) &&
      al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref"))))) {
      return xaAirR20ddFindCand(blks, al_wrap((b + 1n)), nb, bi, predsM, it);
    } else {
      const ii = xaAirR20ddIvInfo(iv, 0n, al_len(iv), null, null);
      if (((ii === null) || (!al_truthy(head(ii))))) {
        return xaAirR20ddFindCand(blks, al_wrap((b + 1n)), nb, bi, predsM, it);
      } else {
        const dm1 = xaAirR20ddCollectDefs(xaAirBlkParams(blk), iv, 0n, al_len(iv), new Map());
        const loc0 = xaAirR20ddDefsLocalP(blks, 0n, nb, b, -1n, dm1);
        const d2p = (
          al_truthy(loc0)
            ? null
            : (() => {
              const t1 = (bi.get(al_str(xaAirVOpArg1(nth(1n, tas)))) ?? null);
              const t2 = (bi.get(al_str(xaAirVOpArg1(nth(2n, tas)))) ?? null);
              const diffP = (al_bool((!(t1 === null))) && (al_bool((!(t2 === null))) && al_bool((!(t1 === t2)))));
              const r1 = (al_truthy(diffP) ? xaAirR20ddTryD2Param(t1, b, blks, nb, predsM, it, dm1, nth(2n, tas)) : null);
              if ((!(r1 === null))) {
                return r1;
              } else if (al_truthy(diffP)) {
                return xaAirR20ddTryD2Param(t2, b, blks, nb, predsM, it, dm1, nth(1n, tas));
              } else {
                return null;
              }
            })()
        );
        const d2 = ((d2p === null) ? -1n : head(d2p));
        const vout = ((d2p === null) ? "" : tail(d2p));
        const locOk = (al_truthy(loc0) ? loc0 : al_bool((!(d2p === null))));
        const sps = (al_truthy(locOk) ? xaAirR20ddFindStPreds(ps, b, d2, bnm, blks, null) : null);
        if ((al_truthy(locOk) && pairp(sps) && (xaListLen(sps) <= 48n))) {
          return [b, d2, vout, sps];
        } else {
          return xaAirR20ddFindCand(blks, al_wrap((b + 1n)), nb, bi, predsM, it);
        }
      }
    }
  }
}

// local
function xaAirR20ddBindPs(ps, args, sm) {
  if (((ps === null) || (args === null))) {
    return sm;
  } else {
    return xaAirR20ddBindPs(tail(ps), tail(args), mapPut(sm, xaAirVParamName(head(ps)), head(args)));
  }
}

// local
/** @param {readonly unknown[]} iv @param {bigint} i @param {bigint} n @param {string} pfx */
function xaAirR20ddCloneIv(iv, i, n, sm, pfx, acc) {
  if ((i >= n)) {
    return cons(reverse(acc), sm);
  } else {
    const ins = al_vec_ref(iv, i);
    const ds = xaAirInstDsts(ins);
    const nargs = xaAirOptSubstOps(xaAirInstArgs(ins), sm, null);
    const fs = xaAirInstFacts(ins);
    const nfacts = (
      (pairp(fs) && al_truthy(xaAirOptSubstFactsNeedP(fs, sm)))
        ? xaAirOptSubstFacts(fs, sm, null)
        : fs
    );
    const dr = (
      pairp(ds)
        ? (() => {
          const onm = xaAirVDstName(head(ds));
          const nnm = (pfx + onm);
          return cons([[nnm, xaAirVDstType(head(ds))]], mapPut(sm, onm, [sym("var"), nnm]));
        })()
        : cons(ds, sm)
    );
    const nins = xaAirMkInst(head(dr), xaAirInstOp(ins), nargs, nfacts, xaAirInstSrc(ins), xaAirInstAttrs(ins));
    return xaAirR20ddCloneIv(iv, al_wrap((i + 1n)), n, tail(dr), pfx, cons(nins, acc));
  }
}

// local
/** @param {string} d2nm @param {string} vout */
function xaAirR20ddRwBrRef(ref, d2nm, vout, sm) {
  const tnm = al_str(xaAirVOpArg1(ref));
  const nargs0 = xaAirOptSubstOps(xaAirVOpArg2(ref), sm, null);
  const nargs = (
    ((!(al_equal(d2nm, ""))) && al_equal(tnm, d2nm) && (!(al_equal(vout, ""))))
      ? (() => {
        const vop = head(xaAirOptSubstOps([[sym("var"), vout]], sm, null));
        return xaAppendFast(nargs0, [vop]);
      })()
      : nargs0
  );
  return [sym("blk-ref"), tnm, nargs];
}

// local
/** @param {bigint} d1 @param {string} d2nm @param {string} vout @param {readonly unknown[]} blks @param {bigint} rd @param {bigint} k */
function xaAirR20ddApplyPreds(sps, d1, d2nm, vout, blks, rd, k, edits) {
  if ((sps === null)) {
    return edits;
  } else {
    const p = head(sps);
    const pblk = al_vec_ref(blks, p);
    const piv = xaAirBlkInsts(pblk);
    const d1blk = al_vec_ref(blks, d1);
    const d1iv = xaAirBlkInsts(d1blk);
    const d1tm = xaAirBlkTerm(d1blk);
    const jargs = xaAirVOpArg2(head(xaAirTermArgs(xaAirBlkTerm(pblk))));
    const sm0 = xaAirR20ddBindPs(xaAirBlkParams(d1blk), jargs, new Map());
    const pfx = ("_r20d" + (al_str(rd) + ("x" + (al_str(k) + "_"))));
    const c1 = xaAirR20ddCloneIv(d1iv, 0n, al_len(d1iv), sm0, pfx, null);
    const sm1 = tail(c1);
    const d1tas = xaAirTermArgs(d1tm);
    const nc1 = head(xaAirOptSubstOps([nth(0n, d1tas)], sm1, null));
    const ntm1 = xaAirMkTerm(
      "br",
      [
        nc1,
        xaAirR20ddRwBrRef(nth(1n, d1tas), d2nm, vout, sm1),
        xaAirR20ddRwBrRef(nth(2n, d1tas), d2nm, vout, sm1)
      ],
      xaAirTermSrc(d1tm),
      null
    );
    const niv1 = xaAirListToVec(xaAppendFast(reverse(xaAirOptGvnPrefix(piv, 0n, al_len(piv), null)), head(c1)));
    const npblk = xaAirMkBlk(p, xaAirBlkName(pblk), xaAirBlkParams(pblk), niv1, ntm1, xaAirBlkAttrs(pblk));
    return xaAirR20ddApplyPreds(tail(sps), d1, d2nm, vout, blks, rd, al_wrap((k + 1n)), mapPut(edits, p, npblk));
  }
}

// local
/** @param {bigint} rd */
function xaAirR20ddOne(fn, rd) {
  const at = xaAirFnAttrs(fn);
  const blks = xaAirFnBlocks(fn);
  const nb = al_len(blks);
  const bi = xaAirFnBlkidx(fn);
  const vt = xaAirFnValtbl(fn);
  const p0 = ("_r20d" + (al_str(rd) + "x"));
  if (((!al_truthy(xaAirOptLoopEnabledP(fn))) ||
    (nb < 6n) ||
    al_truthy(xaAirVHasAttrP(at, "opt-size")))) {
    return fn;
  } else {
    const predsM = nth(0n, xaAirOptBlksPri(blks, bi));
    const it = xaAirDbpInstTgtsBlks(blks, 0n, nb, new Map());
    const hit = xaAirR20ddFindCand(blks, 1n, nb, bi, predsM, it);
    if (((hit === null) ||
      (!(al_truthy(xaAirOptBwPfxFreeM(bi, p0)))) ||
      (!(al_truthy(xaAirOptBwPfxFreeM(vt, p0)))))) {
      return fn;
    } else {
      const d1 = nth(0n, hit);
      const d2 = nth(1n, hit);
      const vout = nth(2n, hit);
      const sps = nth(3n, hit);
      const d2nm = ((d2 >= 0n) ? al_str(xaAirBlkName(al_vec_ref(blks, d2))) : "");
      const ed0 = xaAirR20ddApplyPreds(sps, d1, d2nm, vout, blks, rd, 0n, new Map());
      const ed1 = (
        (d2 < 0n)
          ? ed0
          : (() => {
            const d1blk = al_vec_ref(blks, d1);
            const d1tm = xaAirBlkTerm(d1blk);
            const d1tas = xaAirTermArgs(d1tm);
            const ntm1 = xaAirMkTerm(
              "br",
              [
                nth(0n, d1tas),
                xaAirR20ddRwBrRef(nth(1n, d1tas), d2nm, vout, new Map()),
                xaAirR20ddRwBrRef(nth(2n, d1tas), d2nm, vout, new Map())
              ],
              xaAirTermSrc(d1tm),
              xaAirTermAttrs(d1tm)
            );
            const nd1 = xaAirMkBlk(
              d1,
              xaAirBlkName(d1blk),
              xaAirBlkParams(d1blk),
              xaAirBlkInsts(d1blk),
              ntm1,
              xaAirBlkAttrs(d1blk)
            );
            const d2blk = al_vec_ref(blks, d2);
            const vpnm = (p0 + "_p");
            const vty = xaAirVOpType([sym("var"), vout], vt);
            const d2ps = xaAppendFast(xaAirBlkParams(d2blk), [[vpnm, vty]]);
            const d2sm = mapPut(new Map(), vout, [sym("var"), vpnm]);
            const nd2 = al_vec_ref(xaAirOptApplySubstBlks(
              xaAirListToVec([xaAirMkBlk(d2, d2nm, d2ps, xaAirBlkInsts(d2blk), xaAirBlkTerm(d2blk), xaAirBlkAttrs(d2blk))]),
              0n,
              1n,
              d2sm,
              null
            ), 0n);
            return mapPut(mapPut(ed0, d1, nd1), d2, nd2);
          })()
      );
      const b1 = xaAirR2ApplyEdits(blks, 0n, nb, ed1, null);
      const out = xaAirOptLCfgDce(xaAirOptRebuildFn(fn, b1));
      if (al_truthy(xaAirOptLoopFnOkP(out))) {
        return out;
      } else {
        return fn;
      }
    }
  }
}

// local
/** @param {bigint} rd @param {bigint} rem */
function xaAirR20ddRounds(fn, rd, rem) {
  if ((rem <= 0n)) {
    return fn;
  } else {
    const nfn = xaAirR20ddOne(fn, rd);
    if (al_eq(nfn, fn)) {
      return fn;
    } else {
      return xaAirR20ddRounds(nfn, al_wrap((rd + 1n)), al_wrap((rem - 1n)));
    }
  }
}

function xaAirOptR20DupDispFn(fn) {
  return xaAirR20ddRounds(fn, 0n, 3n);
}

// local
/** @param {bigint} lo @param {bigint} hi */
function xaAirR20rfIsect(old, lo, hi) {
  const l1 = (pairp(old) ? ((head(old) > lo) ? head(old) : lo) : lo);
  const h1 = (pairp(old) ? ((tail(old) < hi) ? tail(old) : hi) : hi);
  if ((l1 <= h1)) {
    return cons(l1, h1);
  } else {
    return old;
  }
}

/** True when any operand in `ops` is a `blk-ref` targeting `bnm` (e.g. `h.catch.enter (blk h)`). */
// local
/** @param {string} bnm @returns {boolean} */
function xaAirR20rfOpsHasBlkP(ops, bnm) {
  if ((ops === null)) {
    return null;
  } else if ((al_eq(xaAirVOpTag(head(ops)), sym("blk-ref")) &&
    al_equal(al_str(xaAirVOpArg1(head(ops))), bnm))) {
    return true;
  } else {
    return xaAirR20rfOpsHasBlkP(tail(ops), bnm);
  }
}

/** True when any instruction in `iv` carries an instruction-level branch/unwind edge to `bnm`. */
// local
/** @param {readonly unknown[]} iv @param {bigint} i @param {bigint} n @param {string} bnm @returns {boolean} */
function xaAirR20rfInstHasBlkP(iv, i, n, bnm) {
  if ((i >= n)) {
    return null;
  } else if (al_truthy(xaAirR20rfOpsHasBlkP(xaAirInstArgs(al_vec_ref(iv, i)), bnm))) {
    return true;
  } else {
    return xaAirR20rfInstHasBlkP(iv, al_wrap((i + 1n)), n, bnm);
  }
}

/** @param {bigint} b @param {readonly unknown[]} blks */
function xaAirR20RfEdgeRm(b, blks, bi, predsM, defM, vt, outRmM, idom) {
  const idb = (idom.get(b) ?? null);
  const rm0 = (((b > 0n) && (!(idb === null)) && outRmM.has(idb)) ? (outRmM.get(idb) ?? null) : new Map());
  const ps = (predsM.get(b) ?? null);
  const bblk = ((b > 0n) ? al_vec_ref(blks, b) : null);
  if ((!((b > 0n) &&
    pairp(ps) &&
    (tail(ps) === null) &&
    (!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(bblk), "handler"))))))) {
    return rm0;
  } else {
    const p = head(ps);
    const pblk = al_vec_ref(blks, p);
    const tm = xaAirBlkTerm(pblk);
    const tas = ((tm === null) ? null : xaAirTermArgs(tm));
    if ((!((!(tm === null)) &&
      al_equal(al_str(xaAirTermOp(tm)), "br") &&
      (xaListLen(tas) === 3n) &&
      al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")) &&
      al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref"))))) {
      return rm0;
    } else {
      const tb = (bi.get(al_str(xaAirVOpArg1(nth(1n, tas)))) ?? null);
      const fb = (bi.get(al_str(xaAirVOpArg1(nth(2n, tas)))) ?? null);
      const piv = xaAirBlkInsts(pblk);
      if (((tb === null) ||
        (fb === null) ||
        (tb === fb) ||
        ((!(b === tb)) && (!(b === fb))) ||
        al_truthy(xaAirR20rfInstHasBlkP(piv, 0n, al_len(piv), al_str(xaAirBlkName(bblk)))))) {
        return rm0;
      } else {
        const isT = al_bool((b === tb));
        const ci = (defM.get(xaAirVOpArg1(nth(0n, tas))) ?? null);
        const cop = ((ci === null) ? "" : al_str(xaAirInstOp(ci)));
        const cas = ((ci === null) ? null : xaAirInstArgs(ci));
        if ((!((xaListLen(cas) === 2n) &&
          al_eq(xaAirVOpTag(nth(0n, cas)), sym("var")) &&
          al_equal(al_str(xaAirVOpType(nth(0n, cas), vt)), "i64") &&
          al_eq(xaAirVOpTag(nth(1n, cas)), sym("imm-i")) &&
          al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, cas))))))) {
          return rm0;
        } else {
          const x = xaAirVOpArg1(nth(0n, cas));
          const k = xaAirVOpArg1(nth(1n, cas));
          const old = (rm0.get(x) ?? null);
          const nr = ((al_equal(cop, "l.ult") && al_truthy(isT) && (k > 0n)) ? cons(0n, al_wrap((k - 1n))) : ((al_equal(cop, "l.ule") && al_truthy(isT) && (k >= 0n)) ? cons(0n, k) : ((al_equal(cop, "l.eq") && al_truthy(isT)) ? cons(k, k) : ((!pairp(old)) ? null : ((al_equal(cop, "l.lt") && al_truthy(isT) && (k > head(old))) ? cons(head(old), al_wrap((k - 1n))) : ((al_equal(cop, "l.lt") && (!al_truthy(isT))) ? cons(k, tail(old)) : ((al_equal(cop, "l.le") && al_truthy(isT)) ? cons(head(old), k) : ((al_equal(cop, "l.le") && (!al_truthy(isT)) && (k < tail(old))) ? cons(al_wrap((k + 1n)), tail(old)) : ((al_equal(cop, "l.ge") && al_truthy(isT)) ? cons(k, tail(old)) : ((al_equal(cop, "l.ge") && (!al_truthy(isT)) && (k > head(old))) ? cons(head(old), al_wrap((k - 1n))) : ((al_equal(cop, "l.gt") && al_truthy(isT) && (k < tail(old))) ? cons(al_wrap((k + 1n)), tail(old)) : ((al_equal(cop, "l.gt") && (!al_truthy(isT))) ? cons(head(old), k) : null))))))))))));
          if ((nr === null)) {
            return rm0;
          } else {
            return mapPut(rm0, x, xaAirR20rfIsect(old, head(nr), tail(nr)));
          }
        }
      }
    }
  }
}

/** Direct AIR-L text wrapper for `xa-air-opt-r16-inl-leaf-pwf-fns` (tags functions `mod-local` and runs full AIR verifier). */
/** @param {string} txt @returns {string} */
function xaAirR19InlPwfText(txt) {
  const pr = xaAirParseStr(txt);
  if ((head(pr) === null)) {
    throw new Error(tail(pr));
  } else {
    const m = tail(pr);
    const fns = xaAirR7mTagMl(xaAirModFuncs(m), null);
    const out = xaAirOptR16InlLeafPwfFns(fns, xaAirR3PtwTwinsMap(fns));
    const nm = xaAirMkMod(xaAirModName(m), xaAirModData(m), out, xaAirModAttrs(m));
    const vr = xaAirVerifyMod(nm);
    if (al_truthy(head(vr))) {
      return xaAirPrintMod(nm);
    } else {
      throw new Error(xaAirDrvJoinErrs(nth(1n, vr), ""));
    }
  }
}

/** Fail-closed AIR-L module verifier wrapper for unit tests: returns `"OK"` iff `txt` parses and passes `xa-air-verify-mod`. */
/** @param {string} txt @returns {string} */
function xaAirR19VerifyText(txt) {
  const pr = xaAirParseStr(txt);
  if ((head(pr) === null)) {
    return ("PARSE-ERR:" + al_str(tail(pr)));
  } else {
    const vr = xaAirVerifyMod(tail(pr));
    if (al_truthy(head(vr))) {
      return "OK";
    } else {
      return ("VERIFY-ERR:" + xaAirDrvJoinErrs(nth(1n, vr), ""));
    }
  }
}

/**
 * Division rewrite record `(op t u32-p a_hi d-or-nil names-ok)` for `xa-air-opt-kd-div-rw`: d is the constant
 * divisor when interval `rb` is a point, and names-ok is true when none of the multiply-high temporaries
 * `_kdu_q_<dn>`, `_kdu_h_<dn>`, `_kdu_p_<dn>` already names a value in `valtbl` (distinct prefixes and the unique
 * destination `dn` keep the temporaries of different rewrites apart).
 */
function xaAirOptKdDrw(opstr, u32P, ra, rb, dn, valtbl) {
  const sdn = al_str(dn);
  return [
    opstr,
    true,
    u32P,
    tail(ra),
    ((head(rb) === tail(rb)) ? head(rb) : null),
    (
      al_bool((!(valtbl === null))) &&
      al_bool((!(valtbl.has(("_kdu_q_" + sdn)) ||
        valtbl.has(("_kdu_h_" + sdn)) ||
        valtbl.has(("_kdu_p_" + sdn)))))
    )
  ];
}

/**
 * Range-aware remainder step for `xa-air-opt-kd-step-inst` (state vec: rng loc fold cmp vbits div mul div-rw): a
 * truncating `l.srem`/`l.urem` of a dividend in [0, a_hi] by a divisor in [b_lo >= 1, b_hi] equals the unsigned
 * remainder and lies in [0, min(a_hi, b_hi - 1)], so record that interval (folding the floor sign fix) and mark the
 * instruction for `xa-air-opt-kd-div-rw` (`xa-air-opt-kd-drw`).
 */
function xaAirOptKdRemSt(st, dn, opstr, ra, rb, valtbl) {
  if ((pairp(ra) && pairp(rb) && (head(ra) >= 0n) && (head(rb) >= 1n))) {
    const bm1 = (tail(rb) - 1n);
    const rr = cons(0n, ((tail(ra) < bm1) ? tail(ra) : bm1));
    return [
      mapPut(al_vec_ref(st, 0n), dn, rr),
      mapPut(al_vec_ref(st, 1n), dn, rr),
      al_vec_ref(st, 2n),
      al_vec_ref(st, 3n),
      al_vec_ref(st, 4n),
      al_vec_ref(st, 5n),
      al_vec_ref(st, 6n),
      mapPut(al_vec_ref(st, 7n), dn, xaAirOptKdDrw(opstr, null, ra, rb, dn, valtbl))
    ];
  } else {
    return st;
  }
}

/**
 * Smallest shift s in [s, 63] whose magic m = ceil(2^(64+s)/d) fits 64 bits and satisfies x' * (m*d - 2^(64+s)) <
 * 2^(64+s) (`p` = 2^(64+s)) for x' = (floor(xmax/d) + 1)*d - 1 >= xmax, as `(s . m)`, else nil. Then floor(x*m / 2^(64+s))
 * = floor(x/d) for every x in [0, x']: with x = q*d + r and e = m*d - 2^(64+s), x*m / 2^(64+s) = q + (r + x*e / 2^(64+s)) / d
 * and r + x*e / 2^(64+s) < d. Using x' (not xmax) matches the leaf C-ABI check `xa-be-leaf-iv-gm-ineq` exactly.
 */
/** @param {bigint} s */
function xaAirOptKdUmagic(d, xmax, s, p) {
  if ((s > 63n)) {
    return null;
  } else {
    const m = (al_div(p, d) + ((al_mod(p, d) === 0n) ? 0n : 1n));
    const e = ((m * d) - p);
    const xr = (((al_div(xmax, d) + 1n) * d) - 1n);
    if ((m >= 18446744073709551616n)) {
      return null;
    } else if (((xr * e) < p)) {
      return cons(s, m);
    } else {
      return xaAirOptKdUmagic(d, xmax, al_wrap((s + 1n)), (p * 2n));
    }
  }
}

/**
 * Rewrite one range-proven division `ins` for `xa-air-opt-kd-rw-insts` from `drw` (`xa-air-opt-kd-drw`). A constant
 * non-power-of-two divisor d >= 3 with a bounded magic and free temporary names becomes q = umulh(a, m) [>> s]
 * (rem: a - q*d), returned as a reversed instruction list (no add/shift fixup and no sign fix: the dividend is proven
 * in [0, a_hi]). Otherwise `l.udiv`/`l.urem` with `nz` (plus `u32` for 32-bit quotient operands), or nil if unchanged.
 */
function xaAirOptKdDivRw(ins, opstr, drw) {
  const dsts = xaAirInstDsts(ins);
  const args = xaAirInstArgs(ins);
  const src = xaAirInstSrc(ins);
  const attrs0 = xaAirInstAttrs(ins);
  const remP = (al_equal(opstr, "l.srem") || al_equal(opstr, "l.urem"));
  const xmax = nth(3n, drw);
  const d = nth(4n, drw);
  const mg = (
    (al_truthy(nth(5n, drw)) &&
      numberp(d) &&
      (!f64p(d)) &&
      (d >= 3n) &&
      (xaAirOptU64Pow2Exp(d) < 1n) &&
      numberp(xmax) &&
      (!f64p(xmax)) &&
      (xmax >= d))
      ? xaAirOptKdUmagic(d, xmax, 0n, 18446744073709551616n)
      : null
  );
  if ((numberp(d) &&
    (!f64p(d)) &&
    (d >= 1n) &&
    numberp(xmax) &&
    (!f64p(xmax)) &&
    (xmax >= 0n) &&
    (xmax < d))) {
    return xaAirMkInst(
      dsts,
      "l.add",
      [(al_truthy(remP) ? nth(0n, args) : [sym("imm-i"), 0n]), [sym("imm-i"), 0n]],
      xaAirInstFacts(ins),
      src,
      null
    );
  } else if ((!(mg === null))) {
    const dn = al_str(xaAirVDstName(head(dsts)));
    const a0 = nth(0n, args);
    const s = head(mg);
    const fa = xaAirOptAttrsDel(xaAirOptAttrsDel(attrs0, "nz"), "u32");
    const qn = (al_truthy(remP) ? ("_kdu_q_" + dn) : null);
    const qDsts = (al_truthy(remP) ? [[qn, "i64"]] : dsts);
    const hn = ("_kdu_h_" + dn);
    const qi = (
      (s === 0n)
        ? [
          xaAirMkInst(
            qDsts,
            "l.umulh",
            [a0, [sym("imm-i"), xaAirOptI64Wrap(tail(mg))]],
            (al_truthy(remP) ? null : xaAirInstFacts(ins)),
            src,
            (al_truthy(remP) ? null : fa)
          )
        ]
        : [
          xaAirMkInst(
            qDsts,
            "l.shr",
            [[sym("var"), hn], [sym("imm-i"), s]],
            (al_truthy(remP) ? null : xaAirInstFacts(ins)),
            src,
            (al_truthy(remP) ? null : fa)
          ),
          xaAirMkInst(
            [[hn, "i64"]],
            "l.umulh",
            [a0, [sym("imm-i"), xaAirOptI64Wrap(tail(mg))]],
            null,
            src,
            null
          )
        ]
    );
    if ((!al_truthy(remP))) {
      return qi;
    } else {
      const pn = ("_kdu_p_" + dn);
      return cons(
        xaAirMkInst(dsts, "l.sub", [a0, [sym("var"), pn]], xaAirInstFacts(ins), src, fa),
        cons(
          xaAirMkInst([[pn, "i64"]], "l.mul", [[sym("var"), qn], [sym("imm-i"), d]], null, src, null),
          qi
        )
      );
    }
  } else {
    const u32P = nth(2n, drw);
    const hasNz = xaAirOptTagsHasP(attrs0, "nz");
    const hasU32 = xaAirOptTagsHasP(attrs0, "u32");
    if ((al_equal(opstr, "l.sdiv") ||
      al_equal(opstr, "l.srem") ||
      (!al_truthy(hasNz)) ||
      (al_truthy(u32P) && (!al_truthy(hasU32))))) {
      const a1 = (al_truthy(hasNz) ? attrs0 : xaAirOptAttrsSet(attrs0, "nz", true));
      const a2 = ((al_truthy(u32P) && (!al_truthy(hasU32))) ? xaAirOptAttrsSet(a1, "u32", true) : a1);
      return xaAirMkInst(dsts, (al_truthy(remP) ? "l.urem" : "l.udiv"), args, xaAirInstFacts(ins), src, a2);
    } else {
      return null;
    }
  }
}

/** Count of `op` instructions in function `f` of optimized module `m`, or -1 when optimization failed. */
// local
function xaAirOptKdRemStN(m, f, op) {
  if ((m === null)) {
    return -1n;
  } else {
    return xaAirOptLoopStN(m, f, op);
  }
}

/** True when `xa-air-opt-kd-umagic` finds a magic for (d, xmax) and floor(x*m / 2^(64+s)) = floor(x/d) at each x in xs. */
// local
function xaAirOptKdUmagicOk(d, xmax, xs) {
  const mg = xaAirOptKdUmagic(d, xmax, 0n, 18446744073709551616n);
  return (
    (!(mg === null))
      ? xaAirOptKdUmagicPts(d, tail(mg), xaAirOptKbPow2(al_wrap((64n + head(mg)))), xs)
      : null
  );
}

/** True when floor(x*m / p) = floor(x/d) for every x in xs. */
// local
function xaAirOptKdUmagicPts(d, m, p, xs) {
  return (
    (xs === null)
      ? true
      : (
        (al_div((head(xs) * m), p) === al_div(head(xs), d))
          ? xaAirOptKdUmagicPts(d, m, p, tail(xs))
          : null
      )
  );
}

/**
 * AIR-L self-test for range-proven remainder narrowing and bounded-dividend magic (`xa-air-opt-kd-rem-st`,
 * `xa-air-opt-kd-div-rw`): non-negative `l.srem` by a positive variable divisor becomes `l.urem` with its floor sign
 * fix folded; constant divisors become a fixup-free `l.umulh` sequence; unbounded or negative-divisor forms stay signed.
 */
function xaAirOptKdRemSelftest() {
  const src = ("(air-module kr_st\n" + "  (func kr_rem_var ((x i64) (y i64)) -> (i64) (attrs (effects div trap) loop-opt)\n" + "    (block e ((x i64) (y i64)) (= (m i64) (l.and x (i 4095))) (= (b i64) (l.and y (i 255)))\n" + "      (= (d i64) (l.add b (i 1))) (= (r i64) (l.srem m d)) (= (a i64) (l.sar r (i 63)))\n" + "      (= (o i64) (l.add r a)) (ret o)))\n" + "  (func kr_rem_const ((x i64)) -> (i64) (attrs (effects div trap) loop-opt)\n" + "    (block e ((x i64)) (= (m i64) (l.and x (i 4095))) (= (r i64) (l.srem m (i 100)))\n" + "      (= (a i64) (l.sar r (i 63))) (= (k i64) (l.and a (i 100))) (= (o i64) (l.add r k)) (ret o)))\n" + "  (func kr_div_wide ((x i64)) -> (i64) (attrs (effects div trap) loop-opt)\n" + "    (block e ((x i64)) (= (m i64) (l.and x (i 1152921504606846975))) (= (q i64) (l.sdiv m (i 7))) (ret q)))\n" + "  (func kr_rem_signed ((x i64)) -> (i64) (attrs (effects div trap) loop-opt)\n" + "    (block e ((x i64)) (= (r i64) (l.srem x (i 100))) (ret r)))\n" + "  (func kr_rem_negd ((x i64)) -> (i64) (attrs (effects div trap) loop-opt)\n" + "    (block e ((x i64)) (= (m i64) (l.and x (i 4095))) (= (r i64) (l.srem m (i -7))) (ret r)))\n" + "  (func kr_small ((x i64)) -> (i64) (attrs (effects div trap) loop-opt)\n" + "    (block e ((x i64)) (= (m i64) (l.and x (i 63))) (= (r i64) (l.srem m (i 100))) (= (q i64) (l.sdiv m (i 100)))\n" + "      (= (o i64) (l.add r q)) (ret o)))\n" + "  (func kr_name_clash ((x i64) (_kdu_q_r i64)) -> (i64) (attrs (effects div trap) loop-opt)\n" + "    (block e ((x i64) (_kdu_q_r i64)) (= (m i64) (l.and x (i 4095))) (= (r i64) (l.srem m (i 100)))\n" + "      (= (o i64) (l.add r _kdu_q_r)) (ret o))))\n");
  const pr = xaAirParseStr(src);
  if (al_truthy(xaAirErrP(pr))) {
    return [("kr-parse: " + al_str(tail(pr)))];
  } else {
    const m0 = tail(pr);
    const lo = xaAirOptLMod(m0);
    const m = (al_truthy(xaAirErrP(lo)) ? null : tail(lo));
    const v1 = ((m === null) ? [null, null] : xaAirVerifyModOpts(m, true));
    return xaAirOptLicmStFails(
      [
        xaAirOptLicmStCheck(al_bool((!(head(v1) === null))), "kr-out-verify"),
        xaAirOptLicmStCheck(
          (
            al_bool((xaAirOptKdRemStN(m, "kr_rem_var", "l.urem") === 1n)) &&
            (
              al_bool((xaAirOptKdRemStN(m, "kr_rem_var", "l.srem") === 0n)) &&
              al_bool((xaAirOptKdRemStN(m, "kr_rem_var", "l.sar") === 0n))
            )
          ),
          "kr-rem-var-urem-floor-fix-folded"
        ),
        xaAirOptLicmStCheck(
          (
            al_bool((xaAirOptKdRemStN(m, "kr_rem_const", "l.umulh") === 1n)) &&
            (
              al_bool((xaAirOptKdRemStN(m, "kr_rem_const", "l.srem") === 0n)) &&
              (
                al_bool((xaAirOptKdRemStN(m, "kr_rem_const", "l.urem") === 0n)) &&
                (
                  al_bool((xaAirOptKdRemStN(m, "kr_rem_const", "l.mulh") === 0n)) &&
                  (
                    al_bool((xaAirOptKdRemStN(m, "kr_rem_const", "l.sar") === 0n)) &&
                    al_bool((xaAirOptKdRemStN(m, "kr_rem_const", "l.shr") === 0n))
                  )
                )
              )
            )
          ),
          "kr-rem-const-bounded-magic"
        ),
        xaAirOptLicmStCheck(
          (
            al_bool((xaAirOptKdRemStN(m, "kr_div_wide", "l.umulh") === 1n)) &&
            (
              al_bool((xaAirOptKdRemStN(m, "kr_div_wide", "l.sdiv") === 0n)) &&
              (
                al_bool((xaAirOptKdRemStN(m, "kr_div_wide", "l.udiv") === 0n)) &&
                (
                  al_bool((xaAirOptKdRemStN(m, "kr_div_wide", "l.sub") === 0n)) &&
                  al_bool((xaAirOptKdRemStN(m, "kr_div_wide", "l.add") === 0n))
                )
              )
            )
          ),
          "kr-div-wide-fixup-free-magic"
        ),
        xaAirOptLicmStCheck(
          (
            al_bool((xaAirOptKdRemStN(m, "kr_rem_signed", "l.umulh") === 0n)) &&
            al_bool((xaAirOptKdRemStN(m, "kr_rem_signed", "l.urem") === 0n))
          ),
          "kr-rem-unbounded-stays-signed"
        ),
        xaAirOptLicmStCheck(
          (
            (xaAirOptKdRemStN(m, "kr_name_clash", "l.srem") === 0n)
              ? (
                (xaAirOptKdRemStN(m, "kr_name_clash", "l.shr") >= 1n)
                  ? (
                    (!(xaAirOptKdDrw("l.srem", null, cons(0n, 9n), cons(100n, 100n), "r", mapPut(new Map(), "_kdu_q_r", true)) === null))
                      ? (
                        (nth(
                          5n,
                          xaAirOptKdDrw("l.srem", null, cons(0n, 9n), cons(100n, 100n), "r", mapPut(new Map(), "_kdu_q_r", true))
                        ) === null)
                          ? nth(
                            5n,
                            xaAirOptKdDrw("l.srem", null, cons(0n, 9n), cons(100n, 100n), "r", mapPut(new Map(), "x", true))
                          )
                          : null
                      )
                      : null
                  )
                  : null
              )
              : null
          ),
          "kr-temp-name-clash-falls-back"
        ),
        xaAirOptLicmStCheck(
          (
            al_bool((xaAirOptKdRemStN(m, "kr_small", "l.umulh") === 0n)) &&
            (
              al_bool((xaAirOptKdRemStN(m, "kr_small", "l.mulh") === 0n)) &&
              (
                al_bool((xaAirOptKdRemStN(m, "kr_small", "l.srem") === 0n)) &&
                (
                  al_bool((xaAirOptKdRemStN(m, "kr_small", "l.sdiv") === 0n)) &&
                  (
                    al_bool((xaAirOptKdRemStN(m, "kr_small", "l.urem") === 0n)) &&
                    al_bool((xaAirOptKdRemStN(m, "kr_small", "l.udiv") === 0n))
                  )
                )
              )
            )
          ),
          "kr-dividend-below-divisor-folds"
        ),
        xaAirOptLicmStCheck(
          (() => {
            const w63 = 9223372036854775807n;
            return (
              al_equal(head(xaAirOptKdUmagic(100n, 1023n, 0n, 18446744073709551616n)), 0n)
                ? (
                  al_truthy(xaAirOptKdUmagicOk(100n, 1023n, [0n, 99n, 100n, 101n, 1023n]))
                    ? (
                      al_truthy(xaAirOptKdUmagicOk(7n, 1152921504606846975n, [0n, 6n, 7n, 8n, 1152921504606846975n]))
                        ? (
                          al_truthy(xaAirOptKdUmagicOk(100n, w63, [0n, 99n, 100n, (w63 - 1n), w63]))
                            ? (
                              (xaAirOptKdUmagic((w63 - 1n), w63, 0n, 18446744073709551616n) === null)
                                ? (
                                  al_truthy(xaAirOptKdUmagicOk(3n, w63, [0n, 2n, 3n, (w63 - 1n), w63]))
                                    ? al_bool((tail(xaAirOptKdUmagic(100n, w63, 0n, 18446744073709551616n)) >= 9223372036854775808n))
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
          })(),
          "kr-umagic-exact-at-bounds"
        ),
        xaAirOptLicmStCheck(
          (
            al_bool((xaAirOptKdRemStN(m, "kr_rem_negd", "l.umulh") === 0n)) &&
            al_bool((xaAirOptKdRemStN(m, "kr_rem_negd", "l.urem") === 0n))
          ),
          "kr-rem-neg-divisor-stays-signed"
        )
      ],
      null
    );
  }
}

/** Phi-translation helpers for R17-2 `xa-air-r17sf-blks-rpo` (drops stale entries naming rebound target params). */
// local
/** @param {string} bnm */
function xaAirR17sfEdgeArgs(ops, bnm) {
  if ((ops === null)) {
    return null;
  } else if ((al_eq(xaAirVOpTag(head(ops)), sym("blk-ref")) &&
    al_equal(al_str(xaAirVOpArg1(head(ops))), bnm))) {
    return xaAirVOpArg2(head(ops));
  } else if (al_eq(xaAirVOpTag(head(ops)), sym("sw-arm"))) {
    return xaAirR17sfEdgeArgs(cons(nth(2n, head(ops)), tail(ops)), bnm);
  } else {
    return xaAirR17sfEdgeArgs(tail(ops), bnm);
  }
}

// local
function xaAirR17sfEdgeMap(ps, args, m) {
  if (((ps === null) || (args === null))) {
    return m;
  } else {
    return xaAirR17sfEdgeMap(tail(ps), tail(args), (
      al_eq(xaAirVOpTag(head(args)), sym("var"))
        ? mapPut(m, xaAirVOpArg1(head(args)), xaAirVParamName(head(ps)))
        : m
    ));
  }
}

// local
function xaAirR17sfXlatNm(x, em, bps) {
  if ((!stringp(x))) {
    return x;
  } else if (em.has(x)) {
    return (em.get(x) ?? null);
  } else if ((xaAirR17spFindPidx(bps, x, 0n) >= 0n)) {
    return sym("stale");
  } else {
    return x;
  }
}

// local
/** @returns {boolean} */
function xaAirR17sfBpP(x, bps) {
  return (stringp(x) && al_bool((xaAirR17spFindPidx(bps, x, 0n) >= 0n)));
}

// local
function xaAirR17sfXlatEnts(ents, em, bps, acc) {
  if ((ents === null)) {
    return reverse(acc);
  } else {
    const e = head(ents);
    const ev = nth(3n, e);
    const vv = al_eq(xaAirVOpTag(ev), sym("var"));
    const vn = (al_truthy(vv) ? xaAirVOpArg1(ev) : null);
    const eb1 = xaAirR17sfXlatNm(nth(0n, e), em, bps);
    const ei1 = xaAirR17sfXlatNm(nth(1n, e), em, bps);
    const ev1 = (al_truthy(vv) ? xaAirR17sfXlatNm(vn, em, bps) : null);
    const ne = [eb1, ei1, nth(2n, e), (al_truthy(vv) ? [sym("var"), ev1] : ev)];
    const a1 = (
      (al_eq(eb1, sym("stale")) || al_eq(ei1, sym("stale")) || al_eq(ev1, sym("stale")))
        ? acc
        : cons(ne, acc)
    );
    const oOk = al_bool((!(al_equal(ne, e) ||
      al_truthy(xaAirR17sfBpP(nth(0n, e), bps)) ||
      al_truthy(xaAirR17sfBpP(nth(1n, e), bps)) ||
      al_truthy(xaAirR17sfBpP(vn, bps)))));
    return xaAirR17sfXlatEnts(tail(ents), em, bps, (al_truthy(oOk) ? cons(e, a1) : a1));
  }
}

// local
/** @param {string} bnm @param {bigint} k @returns {bigint} */
function xaAirR17sfEdgeCnt(ops, bnm, k) {
  if ((ops === null)) {
    return k;
  } else if ((al_eq(xaAirVOpTag(head(ops)), sym("blk-ref")) &&
    al_equal(al_str(xaAirVOpArg1(head(ops))), bnm))) {
    return xaAirR17sfEdgeCnt(tail(ops), bnm, al_wrap((k + 1n)));
  } else if (al_eq(xaAirVOpTag(head(ops)), sym("sw-arm"))) {
    return xaAirR17sfEdgeCnt(cons(nth(2n, head(ops)), tail(ops)), bnm, k);
  } else {
    return xaAirR17sfEdgeCnt(tail(ops), bnm, k);
  }
}

/** @param {bigint} p @param {readonly unknown[]} blks @param {string} bnm */
function xaAirR17sfPredEnts(p, blks, bnm, bps, outM) {
  const pe = (outM.get(p) ?? null);
  if (((pe === null) || (bps === null))) {
    return pe;
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blks, p));
    const tas = ((tm === null) ? null : xaAirTermArgs(tm));
    if ((!(xaAirR17sfEdgeCnt(tas, bnm, 0n) === 1n))) {
      return null;
    } else {
      return xaAirR17sfXlatEnts(pe, xaAirR17sfEdgeMap(bps, xaAirR17sfEdgeArgs(tas, bnm), new Map()), bps, null);
    }
  }
}

/** R17-6: Small Constant-Trip-Count (2..4) Counted-Loop Full Unroller (`xa-air-opt-r17-unroll-const-fn`). */
// local
/** @param {readonly unknown[]} iv @param {bigint} i @param {bigint} n @returns {boolean} */
function xaAirR17cuInstsOkP(iv, i, n) {
  if ((i >= n)) {
    return true;
  } else {
    const op = al_str(xaAirInstOp(al_vec_ref(iv, i)));
    if ((al_equal(op, "call") ||
      al_equal(op, "call.u") ||
      al_equal(op, "call.clo") ||
      al_equal(op, "call.ext") ||
      al_equal(op, "call.ext.raw") ||
      al_equal(op, "tailcall"))) {
      return null;
    } else {
      return xaAirR17cuInstsOkP(iv, al_wrap((i + 1n)), n);
    }
  }
}

/** BFS interior loop body `B` from `body-b`, stopping at `hbid` (<= 24 blocks, <= 80 insts, call-free). */
// local
/** @param {readonly unknown[]} blks @param {bigint} hbid @param {bigint} exitB @param {bigint} nbIn @param {bigint} ni */
function xaAirR17cuBfs(wl, blks, bi, hbid, exitB, bset, nbIn, ni) {
  if ((wl === null)) {
    return [bset, ni];
  } else {
    const b = head(wl);
    if (((b === hbid) || bset.has(b))) {
      return xaAirR17cuBfs(tail(wl), blks, bi, hbid, exitB, bset, nbIn, ni);
    } else if (((b === 0n) || (b === exitB) || (nbIn >= 24n))) {
      return null;
    } else {
      const blk = al_vec_ref(blks, b);
      const at = xaAirBlkAttrs(blk);
      const iv = xaAirBlkInsts(blk);
      const n1 = al_wrap((ni + al_len(iv)));
      const tm = xaAirBlkTerm(blk);
      const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
      if (((n1 > 80n) ||
        al_truthy(xaAirVHasAttrP(at, "handler")) ||
        al_truthy(xaAirVHasAttrP(at, "loop-header")) ||
        (!(al_truthy(xaAirR17cuInstsOkP(iv, 0n, al_len(iv))))) ||
        (!(al_equal(top, "jump") ||
          al_equal(top, "br") ||
          al_equal(top, "switch") ||
          al_equal(top, "trap") ||
          al_equal(top, "unreachable"))))) {
        return null;
      } else {
        return xaAirR17cuBfs(xaRevPrepend(xaAirR3dbTargs(xaAirTermArgs(tm), bi, null), tail(wl)), blks, bi, hbid, exitB, mapPut(bset, b, true), al_wrap((nbIn + 1n)), n1);
      }
    }
  }
}

/** Inspect terminator edges of block `b` targeting `hnm`, `body-b`, or `bset`; returns `(list lo lbid largs)` or nil. */
// local
/** @param {bigint} b @param {string} hnm @param {bigint} bodyB */
function xaAirR17cuScanOps(ops, b, inB, hnm, bodyB, bset, bi, lo, lbid, largs) {
  if ((ops === null)) {
    return [lo, lbid, largs];
  } else {
    const a = head(ops);
    if (al_eq(xaAirVOpTag(a), sym("sw-arm"))) {
      return xaAirR17cuScanOps(cons(nth(2n, a), tail(ops)), b, inB, hnm, bodyB, bset, bi, lo, lbid, largs);
    } else if (al_eq(xaAirVOpTag(a), sym("blk-ref"))) {
      const tnm = al_str(xaAirVOpArg1(a));
      const tid = (bi.get(tnm) ?? null);
      const ea = xaAirVOpArg2(a);
      if ((((!al_truthy(inB)) && (!(tid === null)) && bset.has(tid)) ||
        (al_truthy(inB) && (!(tid === null)) && (tid === bodyB)))) {
        return null;
      } else if ((!(al_equal(tnm, hnm)))) {
        return xaAirR17cuScanOps(tail(ops), b, inB, hnm, bodyB, bset, bi, lo, lbid, largs);
      } else if (al_truthy(inB)) {
        if (((lbid >= 0n) || (ea === null))) {
          return null;
        } else {
          return xaAirR17cuScanOps(tail(ops), b, inB, hnm, bodyB, bset, bi, lo, b, ea);
        }
      } else if ((pairp(ea) &&
        al_eq(xaAirVOpTag(head(ea)), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(head(ea)))) &&
        (xaAirVOpArg1(head(ea)) >= -1048576n) &&
        (xaAirVOpArg1(head(ea)) <= 1048576n) &&
        ((lo === null) || (lo === xaAirVOpArg1(head(ea)))))) {
        return xaAirR17cuScanOps(tail(ops), b, inB, hnm, bodyB, bset, bi, xaAirVOpArg1(head(ea)), lbid, largs);
      } else {
        return null;
      }
    } else {
      return xaAirR17cuScanOps(tail(ops), b, inB, hnm, bodyB, bset, bi, lo, lbid, largs);
    }
  }
}

// local
/** @param {readonly unknown[]} blks @param {bigint} b @param {bigint} nb @param {bigint} hbid @param {string} hnm @param {bigint} bodyB */
function xaAirR17cuScanEdges(blks, b, nb, hbid, hnm, bodyB, bset, bi, lo, lbid, largs) {
  if ((b >= nb)) {
    return [lo, lbid, largs];
  } else if ((b === hbid)) {
    return xaAirR17cuScanEdges(blks, al_wrap((b + 1n)), nb, hbid, hnm, bodyB, bset, bi, lo, lbid, largs);
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blks, b));
    const inB = al_bool(bset.has(b));
    const r = (
      (tm === null)
        ? [lo, lbid, largs]
        : xaAirR17cuScanOps(xaAirTermArgs(tm), b, inB, hnm, bodyB, bset, bi, lo, lbid, largs)
    );
    if ((r === null)) {
      return null;
    } else {
      return xaAirR17cuScanEdges(blks, al_wrap((b + 1n)), nb, hbid, hnm, bodyB, bset, bi, nth(0n, r), nth(1n, r), nth(2n, r));
    }
  }
}

// local
function xaAirR17cuAddPs(ps, m) {
  if ((ps === null)) {
    return m;
  } else {
    return xaAirR17cuAddPs(tail(ps), mapPut(m, xaAirVParamName(head(ps)), true));
  }
}

// local
function xaAirR17cuAddDs(ds, m) {
  if ((ds === null)) {
    return m;
  } else {
    return xaAirR17cuAddDs(tail(ds), mapPut(m, xaAirVDstName(head(ds)), true));
  }
}

// local
/** @param {readonly unknown[]} iv @param {bigint} i @param {bigint} n */
function xaAirR17cuAddIv(iv, i, n, m) {
  if ((i >= n)) {
    return m;
  } else {
    return xaAirR17cuAddIv(iv, al_wrap((i + 1n)), n, xaAirR17cuAddDs(xaAirInstDsts(al_vec_ref(iv, i)), m));
  }
}

// local
/** @param {readonly unknown[]} blks */
function xaAirR17cuBodyDefs(blks, ks, m) {
  if ((ks === null)) {
    return m;
  } else {
    const blk = al_vec_ref(blks, head(ks));
    const m1 = xaAirR17cuAddPs(xaAirBlkParams(blk), m);
    return xaAirR17cuBodyDefs(blks, tail(ks), xaAirR17cuAddIv(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), m1));
  }
}

// local
/** @returns {boolean} */
function xaAirR17cuOpsFreeP(ops, badM) {
  if ((ops === null)) {
    return true;
  } else {
    const a = head(ops);
    const tg = xaAirVOpTag(a);
    if (al_eq(tg, sym("var"))) {
      if (badM.has(xaAirVOpArg1(a))) {
        return null;
      } else {
        return xaAirR17cuOpsFreeP(tail(ops), badM);
      }
    } else if (al_eq(tg, sym("blk-ref"))) {
      return xaAirR17cuOpsFreeP(xaAppendFast(xaAirVOpArg2(a), tail(ops)), badM);
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirR17cuOpsFreeP(cons(nth(2n, a), tail(ops)), badM);
    } else {
      return xaAirR17cuOpsFreeP(tail(ops), badM);
    }
  }
}

// local
/** @param {readonly unknown[]} iv @param {bigint} i @param {bigint} n @returns {boolean} */
function xaAirR17cuIvFreeP(iv, i, n, badM) {
  if ((i >= n)) {
    return true;
  } else if (al_truthy(xaAirR17cuOpsFreeP(xaAirInstArgs(al_vec_ref(iv, i)), badM))) {
    return xaAirR17cuIvFreeP(iv, al_wrap((i + 1n)), n, badM);
  } else {
    return null;
  }
}

// local
/** @param {readonly unknown[]} blks @param {bigint} b @param {bigint} nb @param {bigint} hbid @returns {boolean} */
function xaAirR17cuExtCleanP(blks, b, nb, hbid, bset, badM) {
  if ((b >= nb)) {
    return true;
  } else if (((b === hbid) || bset.has(b))) {
    return xaAirR17cuExtCleanP(blks, al_wrap((b + 1n)), nb, hbid, bset, badM);
  } else {
    const blk = al_vec_ref(blks, b);
    const iv = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    if ((al_truthy(xaAirR17cuIvFreeP(iv, 0n, al_len(iv), badM)) &&
      ((tm === null) || al_truthy(xaAirR17cuOpsFreeP(xaAirTermArgs(tm), badM))))) {
      return xaAirR17cuExtCleanP(blks, al_wrap((b + 1n)), nb, hbid, bset, badM);
    } else {
      return null;
    }
  }
}

// local
/** @param {string} pfx */
function xaAirR17cuMapHps(ps, pfx, vm) {
  if ((ps === null)) {
    return vm;
  } else {
    const nm = xaAirVParamName(head(ps));
    return xaAirR17cuMapHps(tail(ps), pfx, mapPut(vm, nm, [sym("var"), (pfx + nm)]));
  }
}

// local
/** @param {string} pfx */
function xaAirR17cuMapDs(ds, pfx, vm) {
  if ((ds === null)) {
    return vm;
  } else {
    const nm = xaAirVDstName(head(ds));
    return xaAirR17cuMapDs(tail(ds), pfx, mapPut(vm, nm, [sym("var"), (pfx + nm)]));
  }
}

// local
/** @param {readonly unknown[]} iv @param {bigint} i @param {bigint} n @param {string} pfx */
function xaAirR17cuMapIv(iv, i, n, pfx, vm) {
  if ((i >= n)) {
    return vm;
  } else {
    return xaAirR17cuMapIv(iv, al_wrap((i + 1n)), n, pfx, xaAirR17cuMapDs(xaAirInstDsts(al_vec_ref(iv, i)), pfx, vm));
  }
}

// local
/** @param {readonly unknown[]} blks @param {string} pfx */
function xaAirR17cuMapBlks(blks, ks, pfx, vm, bm) {
  if ((ks === null)) {
    return cons(vm, bm);
  } else {
    const blk = al_vec_ref(blks, head(ks));
    const bnm = al_str(xaAirBlkName(blk));
    const vm2 = xaAirR17cuMapIv(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), pfx, xaAirR17cuMapHps(xaAirBlkParams(blk), pfx, vm));
    return xaAirR17cuMapBlks(blks, tail(ks), pfx, vm2, mapPut(bm, bnm, (pfx + bnm)));
  }
}

// local
/** @param {readonly unknown[]} blks @param {string} pfx @param {string} p0 @param {bigint} ivVal */
function xaAirR17cuIterMaps(blks, ks, pfx, p0, ivVal, hpsRest, vmap, bmap) {
  return xaAirR17cuMapBlks(blks, ks, pfx, xaAirR17cuMapHps(hpsRest, pfx, mapPut(vmap, p0, [sym("imm-i"), ivVal])), bmap);
}

// local
/** @param {string} pfx */
function xaAirR17cuRenPs(ps, pfx, vm, acc) {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const p = head(ps);
    const nm = (pfx + xaAirVParamName(p));
    const ty = nth(1n, p);
    const np = ((xaListLen(p) >= 3n) ? [nm, ty, xaAirOptSubstFacts(nth(2n, p), vm, null)] : [nm, ty]);
    return xaAirR17cuRenPs(tail(ps), pfx, vm, cons(np, acc));
  }
}

// local
/** @param {string} pfx */
function xaAirR17cuRenDs(ds, pfx, acc) {
  if ((ds === null)) {
    return reverse(acc);
  } else {
    const d = head(ds);
    return xaAirR17cuRenDs(tail(ds), pfx, cons([(pfx + xaAirVDstName(d)), nth(1n, d)], acc));
  }
}

// local
/** @param {readonly unknown[]} iv @param {bigint} i @param {bigint} n @param {string} pfx */
function xaAirR17cuRenIv(iv, i, n, pfx, vm, acc) {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const s = xaAirOptSubstInst(al_vec_ref(iv, i), vm);
    return xaAirR17cuRenIv(iv, al_wrap((i + 1n)), n, pfx, vm, cons(
      xaAirMkInst(
        xaAirR17cuRenDs(xaAirInstDsts(s), pfx, null),
        xaAirInstOp(s),
        xaAirInstArgs(s),
        xaAirInstFacts(s),
        xaAirInstSrc(s),
        xaAirInstAttrs(s)
      ),
      acc
    ));
  }
}

// local
/** @param {string} hnm @param {string} nextTgt */
function xaAirR17cuRenRef(a, bm, hnm, nextTgt, finalIv) {
  const tnm = al_str(xaAirVOpArg1(a));
  const ea = xaAirVOpArg2(a);
  if (al_equal(tnm, hnm)) {
    return [sym("blk-ref"), nextTgt, ((finalIv === null) ? tail(ea) : cons([sym("imm-i"), finalIv], tail(ea)))];
  } else if (bm.has(tnm)) {
    return [sym("blk-ref"), (bm.get(tnm) ?? null), ea];
  } else {
    return a;
  }
}

// local
/** @param {string} hnm @param {string} nextTgt */
function xaAirR17cuRenOps(ops, bm, hnm, nextTgt, finalIv, acc) {
  if ((ops === null)) {
    return reverse(acc);
  } else {
    const a = head(ops);
    if (al_eq(xaAirVOpTag(a), sym("sw-arm"))) {
      return xaAirR17cuRenOps(tail(ops), bm, hnm, nextTgt, finalIv, cons([sym("sw-arm"), nth(1n, a), xaAirR17cuRenRef(nth(2n, a), bm, hnm, nextTgt, finalIv)], acc));
    } else if (al_eq(xaAirVOpTag(a), sym("blk-ref"))) {
      return xaAirR17cuRenOps(tail(ops), bm, hnm, nextTgt, finalIv, cons(xaAirR17cuRenRef(a, bm, hnm, nextTgt, finalIv), acc));
    } else {
      return xaAirR17cuRenOps(tail(ops), bm, hnm, nextTgt, finalIv, cons(a, acc));
    }
  }
}

// local
/** @param {readonly unknown[]} blks @param {bigint} bodyB @param {string} pfx @param {string} hnm @param {string} nextTgt */
function xaAirR17cuCloneIter(blks, ks, bodyB, hpsRest, pfx, vm, bm, hnm, nextTgt, finalIv, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    const b = head(ks);
    const blk = al_vec_ref(blks, b);
    const bnm = (bm.get(al_str(xaAirBlkName(blk))) ?? null);
    const ps = xaAirR17cuRenPs(((b === bodyB) ? hpsRest : xaAirBlkParams(blk)), pfx, vm, null);
    const niv = xaAirR17cuRenIv(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), pfx, vm, null);
    const tm0 = xaAirOptSubstTerm(xaAirBlkTerm(blk), vm);
    const ntm = xaAirMkTerm(
      xaAirTermOp(tm0),
      xaAirR17cuRenOps(xaAirTermArgs(tm0), bm, hnm, nextTgt, finalIv, null),
      xaAirTermSrc(tm0),
      xaAirTermAttrs(tm0)
    );
    return xaAirR17cuCloneIter(blks, tail(ks), bodyB, hpsRest, pfx, vm, bm, hnm, nextTgt, finalIv, cons(xaAirMkBlk(0n, bnm, ps, niv, ntm, xaAirBlkAttrs(blk)), acc));
  }
}

// local
/** @param {readonly unknown[]} blks @param {bigint} bodyB @param {string} bodyNm @param {string} p0 @param {bigint} lo @param {bigint} step @param {bigint} k @param {bigint} trip @param {string} hnm @param {string} basePfx */
function xaAirR17cuCloneAll(blks, ks, bodyB, bodyNm, p0, hpsRest, lo, step, k, trip, hnm, basePfx, acc) {
  if ((k >= trip)) {
    return reverse(acc);
  } else {
    const pfx = (basePfx + (al_str(k) + "_"));
    const mps = xaAirR17cuIterMaps(blks, ks, pfx, p0, al_wrap((lo + al_wrap((k * step)))), hpsRest, new Map(), new Map());
    const lastP = al_bool((al_wrap((k + 1n)) === trip));
    const nextTgt = (al_truthy(lastP) ? hnm : (basePfx + (al_str(al_wrap((k + 1n))) + ("_" + bodyNm))));
    const finalIv = (al_truthy(lastP) ? al_wrap((lo + al_wrap((trip * step)))) : null);
    return xaAirR17cuCloneAll(blks, ks, bodyB, bodyNm, p0, hpsRest, lo, step, al_wrap((k + 1n)), trip, hnm, basePfx, xaAirR17cuCloneIter(blks, ks, bodyB, hpsRest, pfx, head(mps), tail(mps), hnm, nextTgt, finalIv, acc));
  }
}

// local
function xaAirR17cuDropLh(at, acc) {
  if ((at === null)) {
    return reverse(acc);
  } else if (al_equal(al_str(head(at)), "loop-header")) {
    return xaAirR17cuDropLh(tail(at), acc);
  } else {
    return xaAirR17cuDropLh(tail(at), cons(head(at), acc));
  }
}

// local
/** @param {readonly unknown[]} blks @param {bigint} b @param {bigint} nb @param {bigint} hbid @param {string} hnm @param {string} b0Nm */
function xaAirR17cuRwOuter(blks, b, nb, hbid, hnm, bset, exitRef, b0Nm, acc) {
  if ((b >= nb)) {
    return reverse(acc);
  } else {
    if (bset.has(b)) {
      return xaAirR17cuRwOuter(blks, al_wrap((b + 1n)), nb, hbid, hnm, bset, exitRef, b0Nm, acc);
    } else if ((b === hbid)) {
      const blk = al_vec_ref(blks, b);
      return xaAirR17cuRwOuter(blks, al_wrap((b + 1n)), nb, hbid, hnm, bset, exitRef, b0Nm, cons(
        xaAirMkBlk(
          0n,
          xaAirBlkName(blk),
          xaAirBlkParams(blk),
          [],
          xaAirMkTerm("jump", [exitRef], null, null),
          xaAirR17cuDropLh(xaAirBlkAttrs(blk), null)
        ),
        acc
      ));
    } else {
      const blk = al_vec_ref(blks, b);
      const tm = xaAirBlkTerm(blk);
      const ntm = (
        (tm === null)
          ? null
          : xaAirMkTerm(
            xaAirTermOp(tm),
            xaAirR17cuRenOps(xaAirTermArgs(tm), new Map(), hnm, b0Nm, null, null),
            xaAirTermSrc(tm),
            xaAirTermAttrs(tm)
          )
      );
      return xaAirR17cuRwOuter(blks, al_wrap((b + 1n)), nb, hbid, hnm, bset, exitRef, b0Nm, cons(
        xaAirMkBlk(0n, xaAirBlkName(blk), xaAirBlkParams(blk), xaAirBlkInsts(blk), ntm, xaAirBlkAttrs(blk)),
        acc
      ));
    }
  }
}

/** Find first unrollable small constant-trip-count (2..4) loop header in `b..nb-1` and unroll it, or return `fn`. */
// local
/** @param {readonly unknown[]} blks @param {bigint} b @param {bigint} nb @param {bigint} uid */
function xaAirR17cuTryBlks(fn, blks, b, nb, bi, defM, uid) {
  if ((b >= nb)) {
    return fn;
  } else {
    const blk = al_vec_ref(blks, b);
    const at = xaAirBlkAttrs(blk);
    const hps = xaAirBlkParams(blk);
    const hiv = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const tas = ((tm === null) ? null : xaAirTermArgs(tm));
    if (((b === 0n) ||
      (!(al_truthy(xaAirVHasAttrP(at, "loop-header")))) ||
      al_truthy(xaAirVHasAttrP(at, "handler")) ||
      al_truthy(xaAirVHasAttrP(at, "cold")) ||
      (hps === null) ||
      (!(al_len(hiv) === 1n)) ||
      (tm === null) ||
      (!(al_equal(al_str(xaAirTermOp(tm)), "br"))) ||
      (!(xaListLen(tas) === 3n)) ||
      (!(al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")))) ||
      (!(al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")))) ||
      (!(al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref")))))) {
      return xaAirR17cuTryBlks(fn, blks, al_wrap((b + 1n)), nb, bi, defM, uid);
    } else {
      const p0 = xaAirVParamName(head(hps));
      const p0Ty = al_str(nth(1n, head(hps)));
      const cins = al_vec_ref(hiv, 0n);
      const cop = al_str(xaAirInstOp(cins));
      const cas = xaAirInstArgs(cins);
      const cds = xaAirInstDsts(cins);
      const cnm = (pairp(cds) ? xaAirVDstName(head(cds)) : "");
      const isGe = al_equal(cop, "l.ge");
      const isLt = al_equal(cop, "l.lt");
      const cmpOk = (
        al_equal(p0Ty, "i64")
          ? (
            al_truthy((al_truthy(isGe) ? isGe : isLt))
              ? (
                al_equal(cnm, xaAirVOpArg1(nth(0n, tas)))
                  ? (
                    (xaListLen(cas) === 2n)
                      ? (
                        al_eq(xaAirVOpTag(nth(0n, cas)), sym("var"))
                          ? (
                            al_equal(xaAirVOpArg1(nth(0n, cas)), p0)
                              ? (
                                al_eq(xaAirVOpTag(nth(1n, cas)), sym("imm-i"))
                                  ? (
                                    al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, cas))))
                                      ? al_bool((xaAirVOpArg1(nth(1n, cas)) <= 1048576n))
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
      if ((!al_truthy(cmpOk))) {
        return xaAirR17cuTryBlks(fn, blks, al_wrap((b + 1n)), nb, bi, defM, uid);
      } else {
        const hi = xaAirVOpArg1(nth(1n, cas));
        const hnm = al_str(xaAirBlkName(blk));
        const exitRef = (al_truthy(isGe) ? nth(1n, tas) : nth(2n, tas));
        const bodyRef = (al_truthy(isGe) ? nth(2n, tas) : nth(1n, tas));
        const exitB = (bi.get(al_str(xaAirVOpArg1(exitRef))) ?? null);
        const bodyB = (bi.get(al_str(xaAirVOpArg1(bodyRef))) ?? null);
        const okT = (
          (!(exitB === null))
            ? (
              (!(bodyB === null))
                ? (
                  (!(exitB === b))
                    ? (
                      (!(bodyB === b))
                        ? (
                          (!(exitB === bodyB))
                            ? (
                              (xaAirVOpArg2(bodyRef) === null)
                                ? (
                                  (xaAirBlkParams(al_vec_ref(blks, bodyB)) === null)
                                    ? xaAirR17cuOpsFreeP([exitRef], mapPut(new Map(), cnm, true))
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
        const bf = (al_truthy(okT) ? xaAirR17cuBfs([bodyB], blks, bi, b, exitB, new Map(), 0n, 0n) : null);
        if ((bf === null)) {
          return xaAirR17cuTryBlks(fn, blks, al_wrap((b + 1n)), nb, bi, defM, uid);
        } else {
          const bset = nth(0n, bf);
          const er = xaAirR17cuScanEdges(blks, 0n, nb, b, hnm, bodyB, bset, bi, null, -1n, null);
          const lo = ((er === null) ? null : nth(0n, er));
          const lbid = ((er === null) ? -1n : nth(1n, er));
          const largs = ((er === null) ? null : nth(2n, er));
          const step = (
            ((!(lo === null)) &&
              (lbid >= 0n) &&
              al_equal(al_str(xaAirTermOp(xaAirBlkTerm(al_vec_ref(blks, lbid)))), "jump") &&
              (xaListLen(largs) === xaListLen(hps)) &&
              al_eq(xaAirVOpTag(head(largs)), sym("var")))
              ? (() => {
                const sins = (defM.get(xaAirVOpArg1(head(largs))) ?? null);
                const sop = ((sins === null) ? "" : al_str(xaAirInstOp(sins)));
                const sas = ((sins === null) ? null : xaAirInstArgs(sins));
                if ((al_equal(sop, "l.add") &&
                  (xaListLen(sas) === 2n) &&
                  al_eq(xaAirVOpTag(nth(0n, sas)), sym("var")) &&
                  al_equal(xaAirVOpArg1(nth(0n, sas)), p0) &&
                  al_eq(xaAirVOpTag(nth(1n, sas)), sym("imm-i")) &&
                  al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, sas)))))) {
                  return xaAirVOpArg1(nth(1n, sas));
                } else if ((al_equal(sop, "l.add") &&
                  (xaListLen(sas) === 2n) &&
                  al_eq(xaAirVOpTag(nth(1n, sas)), sym("var")) &&
                  al_equal(xaAirVOpArg1(nth(1n, sas)), p0) &&
                  al_eq(xaAirVOpTag(nth(0n, sas)), sym("imm-i")) &&
                  al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(0n, sas)))))) {
                  return xaAirVOpArg1(nth(0n, sas));
                } else {
                  return 0n;
                }
              })()
              : 0n
          );
          const trip = (
            ((step > 0n) && (step <= 64n) && (lo < hi))
              ? al_wrap((al_div(al_wrap((al_wrap((hi - lo)) - 1n)), step) + 1n))
              : 0n
          );
          const ks = mapKeys(bset);
          const bdefs = (
            ((trip >= 2n) && (trip <= 4n))
              ? xaAirR17cuBodyDefs(blks, ks, mapPut(new Map(), cnm, true))
              : null
          );
          if (((bdefs === null) ||
            (!(al_truthy(xaAirR17cuExtCleanP(blks, 0n, nb, b, bset, bdefs)))) ||
            (!(al_truthy(xaAirR17cuExtCleanP(blks, 0n, nb, b, new Map(), mapPut(new Map(), cnm, true))))) ||
            (!(al_truthy(xaAirR2uFactsCleanP(fn, blks, mapPut(new Map(), p0, [sym("imm-i"), lo]))))))) {
            return xaAirR17cuTryBlks(fn, blks, al_wrap((b + 1n)), nb, bi, defM, uid);
          } else {
            const bodyNm = al_str(xaAirBlkName(al_vec_ref(blks, bodyB)));
            const basePfx = xaAirR17cuFreshPfx(("_cu" + al_str(uid) + "_"), bodyNm, bi, xaAirFnValtbl(fn), 0n);
            const clones = xaAirR17cuCloneAll(blks, ks, bodyB, bodyNm, p0, tail(hps), lo, step, 0n, trip, hnm, basePfx, null);
            const outer = xaAirR17cuRwOuter(blks, 0n, nb, b, hnm, bset, exitRef, (basePfx + ("0_" + bodyNm)), null);
            return xaAirOptLCfgDce(xaAirOptRebuildFn(fn, xaAirListToVec(xaAppendFast(outer, clones))));
          }
        }
      }
    }
  }
}

// local
/** @param {string} stem @param {string} bodyNm @param {bigint} k @returns {string} */
function xaAirR17cuFreshPfx(stem, bodyNm, bi, vt, k) {
  const pfx = (stem + (al_str(k) + "_"));
  const probe = (pfx + ("0_" + bodyNm));
  if ((bi.has(probe) || vt.has(probe))) {
    return xaAirR17cuFreshPfx(stem, bodyNm, bi, vt, al_wrap((k + 1n)));
  } else {
    return pfx;
  }
}

// local
/** @param {bigint} rem @param {bigint} uid */
function xaAirR17cuRounds(fn, rem, uid) {
  if ((rem <= 0n)) {
    return fn;
  } else {
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    const f1 = xaAirR17cuTryBlks(fn, blks, 1n, nb, xaAirFnBlkidx(fn), nth(0n, xaAirR1ScanBlks(blks, 0n, nb, new Map(), new Map(), new Map(), new Map())), uid);
    if (al_eq(f1, fn)) {
      return fn;
    } else {
      return xaAirR17cuRounds(f1, al_wrap((rem - 1n)), al_wrap((uid + 1n)));
    }
  }
}

/** Unroll up to 8 small constant-trip-count (`2..4`) counted loops in `fn` (skipped on `opt-size`). */
function xaAirOptR17UnrollConstFn(fn) {
  if (((!al_truthy(xaAirOptLoopEnabledP(fn))) ||
    al_truthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "opt-size")))) {
    return fn;
  } else {
    return xaAirR17cuRounds(fn, 8n, 0n);
  }
}

/** Extract the known tagged-fixnum `i64` bit word of `val` operand `op` via `def-m`, or nil. */
// local
function xaAirR17usFixWord(op, defM) {
  if ((!(al_eq(xaAirVOpTag(op), sym("var"))))) {
    return null;
  } else {
    const ins = (defM.get(xaAirVOpArg1(op)) ?? null);
    const iop = ((ins === null) ? "" : al_str(xaAirInstOp(ins)));
    const ias = ((ins === null) ? null : xaAirInstArgs(ins));
    if ((al_equal(iop, "l.fix.word") && (xaListLen(ias) === 1n))) {
      return nth(0n, ias);
    } else if ((al_equal(iop, "h.const") &&
      (xaListLen(ias) === 1n) &&
      al_eq(xaAirVOpTag(nth(0n, ias)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(0n, ias)))) &&
      (xaAirVOpArg1(nth(0n, ias)) >= -1048576n) &&
      (xaAirVOpArg1(nth(0n, ias)) <= 1048576n))) {
      return [sym("imm-i"), al_wrap((xaAirVOpArg1(nth(0n, ias)) << 3n))];
    } else {
      return null;
    }
  }
}

/** Step 1: hoist untagged `i64` select alongside `val` `(l.select c a b)` and map `(l.val.bits v_sel) -> _r17us_`. */
// local
/** @param {readonly unknown[]} iv @param {bigint} i @param {bigint} n */
function xaAirR17usHoistIv(iv, i, n, defM, vt, selW, subM, acc, chg) {
  if ((i >= n)) {
    return [(al_truthy(chg) ? xaAirListToVec(reverse(acc)) : iv), selW, subM, chg];
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    if ((al_equal(op, "l.select") &&
      (xaListLen(as) === 3n) &&
      pairp(ds) &&
      (tail(ds) === null) &&
      al_equal(al_str(nth(1n, head(ds))), "val") &&
      (xaAirInstAttrs(ins) === null))) {
      const wa = xaAirR17usFixWord(nth(1n, as), defM);
      const wb = ((wa === null) ? null : xaAirR17usFixWord(nth(2n, as), defM));
      const dnm = xaAirVDstName(head(ds));
      if (((wb === null) || selW.has(dnm))) {
        return xaAirR17usHoistIv(iv, al_wrap((i + 1n)), n, defM, vt, selW, subM, cons(ins, acc), chg);
      } else {
        const wnm = xaAirOptLoopFreshBlk("_r17us_", dnm, 0n, vt, new Map());
        const wins = xaAirMkInst([[wnm, "i64"]], "l.select", [nth(0n, as), wa, wb], null, null, null);
        return xaAirR17usHoistIv(iv, al_wrap((i + 1n)), n, defM, vt, mapPut(selW, dnm, wnm), subM, cons(wins, cons(ins, acc)), true);
      }
    } else if ((al_equal(op, "l.val.bits") &&
      (xaListLen(as) === 1n) &&
      pairp(ds) &&
      (tail(ds) === null) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      (xaAirInstFacts(ins) === null) &&
      (xaAirInstAttrs(ins) === null))) {
      const v = xaAirVOpArg1(nth(0n, as));
      const fw = (selW.has(v) ? [sym("var"), (selW.get(v) ?? null)] : xaAirR17usFixWord(nth(0n, as), defM));
      if ((fw === null)) {
        return xaAirR17usHoistIv(iv, al_wrap((i + 1n)), n, defM, vt, selW, subM, cons(ins, acc), chg);
      } else {
        return xaAirR17usHoistIv(iv, al_wrap((i + 1n)), n, defM, vt, selW, mapPut(subM, xaAirVDstName(head(ds)), fw), acc, true);
      }
    } else {
      return xaAirR17usHoistIv(iv, al_wrap((i + 1n)), n, defM, vt, selW, subM, cons(ins, acc), chg);
    }
  }
}

// local
/** @param {readonly unknown[]} blks */
function xaAirR17usHoistBlks(rpo, blks, defM, vt, selW, subM, edits, chg) {
  if ((rpo === null)) {
    return [xaAirR2ApplyEdits(blks, 0n, al_len(blks), edits, null), subM, chg];
  } else {
    const b = head(rpo);
    const blk = al_vec_ref(blks, b);
    const iv = xaAirBlkInsts(blk);
    const r = xaAirR17usHoistIv(iv, 0n, al_len(iv), defM, vt, selW, new Map(), null, null);
    const bchg = nth(3n, r);
    const edits1 = (
      al_truthy(bchg)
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
    const sm1 = ((al_len(nth(2n, r)) === 0n) ? subM : xaAirR2mMergeMap(mapKeys(nth(2n, r)), nth(2n, r), subM));
    return xaAirR17usHoistBlks(tail(rpo), blks, defM, vt, nth(1n, r), sm1, edits1, (al_truthy(chg) ? chg : bchg));
  }
}

/** Helper: match `(var v)` mapped in `unsc-m` (`v -> (unscaled-var . (lo . hi))`) OR `(imm-i 8*K)`. */
// local
function xaAirR17usUnscOp(op, unscM) {
  if ((al_eq(xaAirVOpTag(op), sym("imm-i")) &&
    al_truthy(xaAirS3FixnumP(xaAirVOpArg1(op))) &&
    ((xaAirVOpArg1(op) & 7n) === 0n) &&
    (xaAirVOpArg1(op) >= -8388608n) &&
    (xaAirVOpArg1(op) <= 8388608n))) {
    const k = (xaAirVOpArg1(op) >> 3n);
    return [[sym("imm-i"), k], k, k];
  } else if ((al_eq(xaAirVOpTag(op), sym("var")) && unscM.has(xaAirVOpArg1(op)))) {
    return (unscM.get(xaAirVOpArg1(op)) ?? null);
  } else {
    return null;
  }
}

/**
 * Step 2: unscale `shl 3` chains (`l.add 8*D`, `l.gt 8*C`, `l.select 8*K`, `l.sar 3`), CSE duplicate `l.select`,
 * and track exact `[lo, hi]` intervals to fold provably-true `l.ge _ -2^31` & `sext(trunc(v)) == v` branches.
 */
// local
/** @param {readonly unknown[]} iv @param {bigint} i @param {bigint} n */
function xaAirR17usUnscIv(iv, i, n, vt, unscM, rngM, gtM, truM, selM, subM, acc, chg) {
  if ((i >= n)) {
    return [(al_truthy(chg) ? xaAirListToVec(reverse(acc)) : iv), unscM, rngM, gtM, truM, selM, subM, chg];
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    const dnm = ((pairp(ds) && (tail(ds) === null)) ? xaAirVDstName(head(ds)) : "");
    const d64 = (al_bool((!(al_equal(dnm, "")))) && al_equal(al_str(nth(1n, head(ds))), "i64"));
    if ((al_equal(op, "l.sext") &&
      (xaListLen(as) === 2n) &&
      al_truthy(d64) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i64") &&
      al_equal(al_str(xaAirVOpType(nth(1n, as), vt)), "i32"))) {
      const rm1 = mapPut(rngM, dnm, cons(-2147483648n, 2147483647n));
      const rm2 = (
        (al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) && rngM.has(("tr:" + xaAirVOpArg1(nth(1n, as)))))
          ? mapPut(rm1, ("sx:" + dnm), (rngM.get(("tr:" + xaAirVOpArg1(nth(1n, as)))) ?? null))
          : rm1
      );
      return xaAirR17usUnscIv(iv, al_wrap((i + 1n)), n, vt, unscM, rm2, gtM, truM, selM, subM, cons(ins, acc), chg);
    } else if ((al_equal(op, "l.shl") &&
      (xaListLen(as) === 2n) &&
      al_truthy(d64) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), 3n) &&
      rngM.has(xaAirVOpArg1(nth(0n, as))) &&
      al_truthy((() => {
        const rg = (rngM.get(xaAirVOpArg1(nth(0n, as))) ?? null);
        return (al_bool((head(rg) >= -1152921504606846976n)) && al_bool((tail(rg) <= 1152921504606846975n)));
      })()))) {
      const rg = (rngM.get(xaAirVOpArg1(nth(0n, as))) ?? null);
      const lo = head(rg);
      const hi = tail(rg);
      const rm1 = (
        ((lo >= 0n) && (hi <= 67108864n))
          ? mapPut(rngM, dnm, cons(al_wrap((lo << 3n)), al_wrap((hi << 3n))))
          : rngM
      );
      return xaAirR17usUnscIv(iv, al_wrap((i + 1n)), n, vt, mapPut(unscM, dnm, [nth(0n, as), lo, hi]), rm1, gtM, truM, selM, subM, cons(ins, acc), chg);
    } else if ((al_equal(op, "l.shl") &&
      (xaListLen(as) === 2n) &&
      al_truthy(d64) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), 6n) &&
      (xaAirInstFacts(ins) === null) &&
      rngM.has(xaAirVOpArg1(nth(0n, as))) &&
      (head((rngM.get(xaAirVOpArg1(nth(0n, as))) ?? null)) >= -2147483648n) &&
      (tail((rngM.get(xaAirVOpArg1(nth(0n, as))) ?? null)) <= 2147483647n))) {
      const s3 = xaAirOptLoopFreshBlk("_r17s3_", dnm, 0n, vt, new Map());
      const i3 = xaAirMkInst([[s3, "i64"]], "l.shl", [nth(0n, as), [sym("imm-i"), 3n]], null, null, null);
      const v0 = xaAirVOpArg1(nth(0n, as));
      const rg = (rngM.get(v0) ?? null);
      const lo3 = al_wrap((head(rg) << 3n));
      const hi3 = al_wrap((tail(rg) << 3n));
      return xaAirR17usUnscIv(iv, al_wrap((i + 1n)), n, vt, mapPut(unscM, dnm, [[sym("var"), s3], lo3, hi3]), mapPut(rngM, s3, cons(lo3, hi3)), gtM, truM, selM, subM, cons(ins, cons(i3, acc)), true);
    } else if ((al_equal(op, "l.add") &&
      (xaListLen(as) === 2n) &&
      al_truthy(d64) &&
      (xaAirInstFacts(ins) === null) &&
      ((al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
          unscM.has(xaAirVOpArg1(nth(0n, as))) &&
          al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i"))) ||
        (al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
          unscM.has(xaAirVOpArg1(nth(1n, as))) &&
          al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-i")))))) {
      const v0p = al_eq(xaAirVOpTag(nth(0n, as)), sym("var"));
      const vnm = xaAirVOpArg1((al_truthy(v0p) ? nth(0n, as) : nth(1n, as)));
      const k8 = xaAirVOpArg1((al_truthy(v0p) ? nth(1n, as) : nth(0n, as)));
      const ui = (unscM.get(vnm) ?? null);
      if ((al_truthy(xaAirS3FixnumP(k8)) &&
        ((k8 & 7n) === 0n) &&
        (k8 >= -8192n) &&
        (k8 <= 8192n) &&
        (nth(1n, ui) >= -1099511627776n) &&
        (nth(2n, ui) <= 1099511627776n))) {
        const d = (k8 >> 3n);
        const lo1 = (nth(1n, ui) + d);
        const hi1 = (nth(2n, ui) + d);
        const unm = xaAirOptLoopFreshBlk("_r17ua_", dnm, 0n, vt, new Map());
        const uins = xaAirMkInst([[unm, "i64"]], "l.add", [nth(0n, ui), [sym("imm-i"), d]], null, null, null);
        return xaAirR17usUnscIv(iv, al_wrap((i + 1n)), n, vt, mapPut(unscM, dnm, [[sym("var"), unm], lo1, hi1]), mapPut(rngM, unm, cons(lo1, hi1)), gtM, truM, selM, subM, cons(ins, cons(uins, acc)), true);
      } else {
        return xaAirR17usUnscIv(iv, al_wrap((i + 1n)), n, vt, unscM, rngM, gtM, truM, selM, subM, cons(ins, acc), chg);
      }
    } else if ((al_equal(op, "l.add") &&
      (xaListLen(as) === 2n) &&
      al_truthy(d64) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      rngM.has(xaAirVOpArg1(nth(0n, as))) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))) &&
      (xaAirVOpArg1(nth(1n, as)) >= -1024n) &&
      (xaAirVOpArg1(nth(1n, as)) <= 1024n) &&
      al_truthy((() => {
        const rg = (rngM.get(xaAirVOpArg1(nth(0n, as))) ?? null);
        return (al_bool((head(rg) >= -4611686018427387904n)) && al_bool((tail(rg) <= 4611686018427387903n)));
      })()))) {
      const rg = (rngM.get(xaAirVOpArg1(nth(0n, as))) ?? null);
      const d = xaAirVOpArg1(nth(1n, as));
      return xaAirR17usUnscIv(iv, al_wrap((i + 1n)), n, vt, unscM, mapPut(rngM, dnm, cons((head(rg) + d), (tail(rg) + d))), gtM, truM, selM, subM, cons(ins, acc), chg);
    } else if ((al_equal(op, "l.gt") &&
      (xaListLen(as) === 2n) &&
      (!(al_equal(dnm, ""))) &&
      (xaAirInstFacts(ins) === null) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_equal(al_str(xaAirVOpType(nth(0n, as), vt)), "i64") &&
      unscM.has(xaAirVOpArg1(nth(0n, as))) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))) &&
      ((xaAirVOpArg1(nth(1n, as)) & 7n) === 0n) &&
      (xaAirVOpArg1(nth(1n, as)) >= -8388608n) &&
      (xaAirVOpArg1(nth(1n, as)) <= 8388608n))) {
      const vnm = xaAirVOpArg1(nth(0n, as));
      const ui = (unscM.get(vnm) ?? null);
      const c = (xaAirVOpArg1(nth(1n, as)) >> 3n);
      const nins = xaAirMkInst(ds, "l.gt", [nth(0n, ui), [sym("imm-i"), c]], null, xaAirInstSrc(ins), null);
      const unm = (al_eq(xaAirVOpTag(nth(0n, ui)), sym("var")) ? xaAirVOpArg1(nth(0n, ui)) : vnm);
      return xaAirR17usUnscIv(iv, al_wrap((i + 1n)), n, vt, unscM, rngM, mapPut(mapPut(gtM, dnm, cons(vnm, c)), ("u:" + dnm), cons(unm, c)), truM, selM, subM, cons(nins, acc), true);
    } else if ((al_equal(op, "l.select") &&
      (xaListLen(as) === 3n) &&
      al_truthy(d64) &&
      (xaAirInstFacts(ins) === null))) {
      const ua = xaAirR17usUnscOp(nth(1n, as), unscM);
      const ub = xaAirR17usUnscOp(nth(2n, as), unscM);
      const aOp = (
        (al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) && subM.has(xaAirVOpArg1(nth(1n, as))))
          ? (subM.get(xaAirVOpArg1(nth(1n, as))) ?? null)
          : nth(1n, as)
      );
      const bOp = (
        (al_eq(xaAirVOpTag(nth(2n, as)), sym("var")) && subM.has(xaAirVOpArg1(nth(2n, as))))
          ? (subM.get(xaAirVOpArg1(nth(2n, as))) ?? null)
          : nth(2n, as)
      );
      const ckey = [nth(0n, as), aOp, bOp];
      if (selM.has(ckey)) {
        const hit = (selM.get(ckey) ?? null);
        const hn = head(hit);
        const hr = tail(hit);
        return xaAirR17usUnscIv(iv, al_wrap((i + 1n)), n, vt, unscM, ((hr === null) ? rngM : mapPut(rngM, dnm, hr)), gtM, truM, selM, mapPut(subM, dnm, [sym("var"), hn]), acc, true);
      } else if (((!(ua === null)) && (!(ub === null)))) {
        const gi = (
          al_eq(xaAirVOpTag(nth(0n, as)), sym("var"))
            ? (gtM.get(xaAirVOpArg1(nth(0n, as))) ?? null)
            : null
        );
        const bHi = (
          ((!(gi === null)) &&
            al_eq(xaAirVOpTag(nth(2n, as)), sym("var")) &&
            al_equal(head(gi), xaAirVOpArg1(nth(2n, as))) &&
            (tail(gi) < nth(2n, ub)))
            ? tail(gi)
            : nth(2n, ub)
        );
        const lo = ((nth(1n, ua) < nth(1n, ub)) ? nth(1n, ua) : nth(1n, ub));
        const hi = ((nth(2n, ua) > bHi) ? nth(2n, ua) : bHi);
        const unm = xaAirOptLoopFreshBlk("_r17ue_", dnm, 0n, vt, new Map());
        const ukey = [nth(0n, as), nth(0n, ua), nth(0n, ub)];
        const uins = xaAirMkInst([[unm, "i64"]], "l.select", [nth(0n, as), nth(0n, ua), nth(0n, ub)], null, null, null);
        return xaAirR17usUnscIv(iv, al_wrap((i + 1n)), n, vt, mapPut(unscM, dnm, [[sym("var"), unm], lo, hi]), mapPut(rngM, unm, cons(lo, hi)), gtM, truM, mapPut(selM, ukey, cons(unm, cons(lo, hi))), subM, cons(ins, cons(uins, acc)), true);
      } else if ((al_eq(xaAirVOpTag(aOp), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(aOp))) &&
        al_eq(xaAirVOpTag(bOp), sym("var")) &&
        rngM.has(xaAirVOpArg1(bOp)))) {
        const ka = xaAirVOpArg1(aOp);
        const bn = xaAirVOpArg1(bOp);
        const br = (rngM.get(bn) ?? null);
        const gi = (
          al_eq(xaAirVOpTag(nth(0n, as)), sym("var"))
            ? (gtM.get(("u:" + xaAirVOpArg1(nth(0n, as)))) ?? null)
            : null
        );
        const bHi = (((!(gi === null)) && al_equal(head(gi), bn) && (tail(gi) < tail(br))) ? tail(gi) : tail(br));
        const lo = ((ka < head(br)) ? ka : head(br));
        const hi = ((ka > bHi) ? ka : bHi);
        return xaAirR17usUnscIv(iv, al_wrap((i + 1n)), n, vt, unscM, mapPut(rngM, dnm, cons(lo, hi)), gtM, truM, mapPut(selM, ckey, cons(dnm, cons(lo, hi))), subM, cons(ins, acc), chg);
      } else {
        return xaAirR17usUnscIv(iv, al_wrap((i + 1n)), n, vt, unscM, rngM, gtM, truM, selM, subM, cons(ins, acc), chg);
      }
    } else if ((al_equal(op, "l.sar") &&
      (xaListLen(as) === 2n) &&
      al_truthy(d64) &&
      (xaAirInstFacts(ins) === null) &&
      (xaAirInstAttrs(ins) === null) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      unscM.has(xaAirVOpArg1(nth(0n, as))) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), 3n))) {
      const ui = (unscM.get(xaAirVOpArg1(nth(0n, as))) ?? null);
      return xaAirR17usUnscIv(iv, al_wrap((i + 1n)), n, vt, unscM, mapPut(rngM, dnm, cons(nth(1n, ui), nth(2n, ui))), gtM, truM, selM, mapPut(subM, dnm, nth(0n, ui)), acc, true);
    } else if ((al_equal(op, "l.ult") &&
      (xaListLen(as) === 2n) &&
      (!(al_equal(dnm, ""))) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_equal(al_str(xaAirVOpType(nth(0n, as), vt)), "i64") &&
      rngM.has(xaAirVOpArg1(nth(0n, as))) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))) &&
      (xaAirVOpArg1(nth(1n, as)) > 0n) &&
      al_truthy((() => {
        const rg = (rngM.get(xaAirVOpArg1(nth(0n, as))) ?? null);
        return (al_bool((head(rg) >= 0n)) && al_bool((tail(rg) < xaAirVOpArg1(nth(1n, as)))));
      })()))) {
      return xaAirR17usUnscIv(iv, al_wrap((i + 1n)), n, vt, unscM, rngM, gtM, mapPut(truM, dnm, true), selM, subM, cons(ins, acc), chg);
    } else if ((al_equal(op, "l.ge") &&
      (xaListLen(as) === 2n) &&
      (!(al_equal(dnm, ""))) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_equal(al_str(xaAirVOpType(nth(0n, as), vt)), "i64") &&
      rngM.has(xaAirVOpArg1(nth(0n, as))) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), -2147483648n) &&
      (head((rngM.get(xaAirVOpArg1(nth(0n, as))) ?? null)) >= -2147483648n))) {
      return xaAirR17usUnscIv(iv, al_wrap((i + 1n)), n, vt, unscM, rngM, gtM, mapPut(truM, dnm, true), selM, subM, cons(ins, acc), chg);
    } else if ((al_equal(op, "l.trunc") &&
      (xaListLen(as) === 2n) &&
      (!(al_equal(dnm, ""))) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i32") &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_equal(al_str(xaAirVOpType(nth(1n, as), vt)), "i64") &&
      rngM.has(xaAirVOpArg1(nth(1n, as))) &&
      (head((rngM.get(xaAirVOpArg1(nth(1n, as))) ?? null)) >= -2147483648n) &&
      (tail((rngM.get(xaAirVOpArg1(nth(1n, as))) ?? null)) <= 2147483647n))) {
      return xaAirR17usUnscIv(iv, al_wrap((i + 1n)), n, vt, unscM, mapPut(rngM, ("tr:" + dnm), xaAirVOpArg1(nth(1n, as))), gtM, truM, selM, subM, cons(ins, acc), chg);
    } else if ((al_equal(op, "l.eq") &&
      (xaListLen(as) === 2n) &&
      (!(al_equal(dnm, ""))) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_truthy((() => {
        const s0 = (rngM.get(("sx:" + xaAirVOpArg1(nth(0n, as)))) ?? null);
        const s1 = (rngM.get(("sx:" + xaAirVOpArg1(nth(1n, as)))) ?? null);
        return (
          (al_bool((!(s0 === null))) && al_equal(s0, xaAirVOpArg1(nth(1n, as)))) ||
          (al_bool((!(s1 === null))) && al_equal(s1, xaAirVOpArg1(nth(0n, as))))
        );
      })()))) {
      return xaAirR17usUnscIv(iv, al_wrap((i + 1n)), n, vt, unscM, rngM, gtM, mapPut(truM, dnm, true), selM, subM, cons(ins, acc), chg);
    } else {
      return xaAirR17usUnscIv(iv, al_wrap((i + 1n)), n, vt, unscM, rngM, gtM, truM, selM, subM, cons(ins, acc), chg);
    }
  }
}

/** Seed `rng-m` at block `b` from its immediate-dominator's `br (l.ult x:i64 C) b _` edge (`0 <= x <= C - 1`) when `b` has sole pred `sp`. */
// local
/** @param {bigint} b @param {bigint} sp @param {readonly unknown[]} blks */
function xaAirR17usSeedBrRng(b, sp, blks, bi, predsM, defM, vt, ir) {
  const ps = (predsM.get(b) ?? null);
  if ((!((sp >= 0n) && pairp(ps) && (tail(ps) === null) && (head(ps) === sp)))) {
    return ir;
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blks, sp));
    const tas = ((tm === null) ? null : xaAirTermArgs(tm));
    if (((tm === null) ||
      (!(al_equal(al_str(xaAirTermOp(tm)), "br"))) ||
      (!(xaListLen(tas) === 3n)) ||
      (!(al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")))) ||
      (!(al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")))) ||
      (!(al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref")))))) {
      return ir;
    } else {
      const tb = (bi.get(al_str(xaAirVOpArg1(nth(1n, tas)))) ?? null);
      const fb = (bi.get(al_str(xaAirVOpArg1(nth(2n, tas)))) ?? null);
      const cins = (defM.get(xaAirVOpArg1(nth(0n, tas))) ?? null);
      const cop = ((cins === null) ? "" : al_str(xaAirInstOp(cins)));
      const cas = ((cins === null) ? null : xaAirInstArgs(cins));
      if ((al_equal(cop, "l.ult") &&
        (xaListLen(cas) === 2n) &&
        (!(tb === null)) &&
        (tb === b) &&
        (!(al_equal(tb, fb))) &&
        al_eq(xaAirVOpTag(nth(0n, cas)), sym("var")) &&
        al_equal(al_str(xaAirVOpType(nth(0n, cas), vt)), "i64") &&
        al_eq(xaAirVOpTag(nth(1n, cas)), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, cas)))) &&
        (xaAirVOpArg1(nth(1n, cas)) > 0n) &&
        (xaAirVOpArg1(nth(1n, cas)) <= 67108864n))) {
        return mapPut(ir, xaAirVOpArg1(nth(0n, cas)), cons(0n, al_wrap((xaAirVOpArg1(nth(1n, cas)) - 1n))));
      } else {
        return ir;
      }
    }
  }
}

// local
/** @param {readonly unknown[]} blks */
function xaAirR17usUnscBlks(rpo, blks, bi, predsM, idom, defM, vt, outU, outR, outG, outT, outS, subM, edits, chg) {
  if ((rpo === null)) {
    return [xaAirR2ApplyEdits(blks, 0n, al_len(blks), edits, null), subM, chg];
  } else {
    const b = head(rpo);
    const blk = al_vec_ref(blks, b);
    const iv = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const sp = (((b > 0n) && idom.has(b)) ? (idom.get(b) ?? null) : -1n);
    const iu = (((sp >= 0n) && outU.has(sp)) ? (outU.get(sp) ?? null) : new Map());
    const ir0 = (((sp >= 0n) && outR.has(sp)) ? (outR.get(sp) ?? null) : new Map());
    const ir = xaAirR17usSeedBrRng(b, sp, blks, bi, predsM, defM, vt, ir0);
    const ig = (((sp >= 0n) && outG.has(sp)) ? (outG.get(sp) ?? null) : new Map());
    const it = (((sp >= 0n) && outT.has(sp)) ? (outT.get(sp) ?? null) : new Map());
    const is = (((sp >= 0n) && outS.has(sp)) ? (outS.get(sp) ?? null) : new Map());
    const r = xaAirR17usUnscIv(iv, 0n, al_len(iv), vt, iu, ir, ig, it, is, new Map(), null, null);
    const tM = nth(4n, r);
    const tas = ((tm === null) ? null : xaAirTermArgs(tm));
    const foldBr = (
      al_bool((!(tm === null))) &&
      (
        al_equal(al_str(xaAirTermOp(tm)), "br") &&
        (
          al_bool((xaListLen(tas) === 3n)) &&
          (al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")) && al_bool(tM.has(xaAirVOpArg1(nth(0n, tas)))))
        )
      )
    );
    const ntm = (
      al_truthy(foldBr)
        ? xaAirMkTerm("jump", [nth(1n, tas)], xaAirTermSrc(tm), xaAirTermAttrs(tm))
        : tm
    );
    const bchg = al_or(nth(7n, r), () => foldBr);
    const edits1 = (
      al_truthy(bchg)
        ? mapPut(edits, b, xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), nth(0n, r), ntm, xaAirBlkAttrs(blk)))
        : edits
    );
    const sm1 = ((al_len(nth(6n, r)) === 0n) ? subM : xaAirR2mMergeMap(mapKeys(nth(6n, r)), nth(6n, r), subM));
    return xaAirR17usUnscBlks(tail(rpo), blks, bi, predsM, idom, defM, vt, mapPut(outU, b, nth(1n, r)), mapPut(outR, b, nth(2n, r)), mapPut(outG, b, nth(3n, r)), mapPut(outT, b, tM), mapPut(outS, b, nth(5n, r)), sm1, edits1, (al_truthy(chg) ? chg : bchg));
  }
}

/** Apply R17-7 tagged-fixnum `l.select` unboxing + unscaled `i32` range-check elision to `fn`. */
function xaAirOptR17UntagSelectFn(fn) {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    const vt = xaAirFnValtbl(fn);
    const bi = xaAirFnBlkidx(fn);
    const pri = xaAirOptBlksPri(blks, bi);
    const rpo = nth(1n, pri);
    const defM = nth(0n, xaAirR1ScanBlks(blks, 0n, nb, new Map(), new Map(), new Map(), new Map()));
    const r1 = (
      (xaListLen(rpo) === nb)
        ? xaAirR17usHoistBlks(rpo, blks, defM, vt, new Map(), new Map(), new Map(), null)
        : null
    );
    const f1 = (
      ((r1 === null) || (!(al_truthy(nth(2n, r1)))))
        ? fn
        : (() => {
          const sm0 = nth(1n, r1);
          const n0 = al_len(sm0);
          const sm = ((n0 === 0n) ? sm0 : xaAirR2mFlatten(mapKeys(sm0), sm0, al_wrap((n0 + 2n)), new Map()));
          if (((sm === null) || ((al_len(sm) > 0n) && (!(al_truthy(xaAirR2uFactsCleanP(fn, blks, sm))))))) {
            return fn;
          } else {
            const b2 = ((al_len(sm) === 0n) ? nth(0n, r1) : xaAirOptApplySubstBlks(nth(0n, r1), 0n, nb, sm, null));
            return xaAirOptLCfgDce(xaAirOptRebuildFn(fn, b2));
          }
        })()
    );
    const blks2 = xaAirFnBlocks(f1);
    const nb2 = al_len(blks2);
    const vt2 = xaAirFnValtbl(f1);
    const bi2 = xaAirFnBlkidx(f1);
    const pri2 = xaAirOptBlksPri(blks2, bi2);
    const rpo2 = nth(1n, pri2);
    const defM2 = nth(0n, xaAirR1ScanBlks(blks2, 0n, nb2, new Map(), new Map(), new Map(), new Map()));
    const r2 = (
      (xaListLen(rpo2) === nb2)
        ? xaAirR17usUnscBlks(rpo2, blks2, bi2, nth(0n, pri2), nth(2n, pri2), defM2, vt2, new Map(), new Map(), new Map(), new Map(), new Map(), new Map(), new Map(), null)
        : null
    );
    if (((r2 === null) || (!(al_truthy(nth(2n, r2)))))) {
      return f1;
    } else {
      const sm0 = nth(1n, r2);
      const n0 = al_len(sm0);
      const sm = ((n0 === 0n) ? sm0 : xaAirR2mFlatten(mapKeys(sm0), sm0, al_wrap((n0 + 2n)), new Map()));
      if (((sm === null) || ((al_len(sm) > 0n) && (!(al_truthy(xaAirR2uFactsCleanP(f1, blks2, sm))))))) {
        return f1;
      } else {
        const b2 = ((al_len(sm) === 0n) ? nth(0n, r2) : xaAirOptApplySubstBlks(nth(0n, r2), 0n, nb2, sm, null));
        return xaAirOptLCfgDce(xaAirOptRebuildFn(f1, b2));
      }
    }
  }
}

/** R17-8: Disjoint-Store Reordering for Cross-Edge STLF (`xa-air-opt-r17-stlf-sink-fn`). */
// local
/** @param {readonly unknown[]} iv @param {bigint} i @param {bigint} n */
function xaAirR17ssHdrLoad(iv, i, n) {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    if ((al_equal(op, "l.loadx") &&
      (xaListLen(as) === 5n) &&
      (xaAirInstAttrs(ins) === null) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i32") &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(2n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(3n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(3n, as)), 4n) &&
      al_eq(xaAirVOpTag(nth(4n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(4n, as)))))) {
      return [xaAirVOpArg1(nth(1n, as)), xaAirVOpArg1(nth(2n, as)), xaAirVOpArg1(nth(4n, as))];
    } else if (al_truthy(xaAirR17spPureOpP(op))) {
      return xaAirR17ssHdrLoad(iv, al_wrap((i + 1n)), n);
    } else {
      return null;
    }
  }
}

// local
/** @param {readonly unknown[]} iv @param {bigint} i @param {bigint} n @param {string} base @param {string} idx @param {bigint} off @param {bigint} best @returns {bigint} */
function xaAirR17ssFindStx(iv, i, n, base, idx, off, best) {
  if ((i >= n)) {
    return best;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const hit = (
      al_equal(op, "l.storex") &&
      (
        al_bool((xaListLen(as) === 6n)) &&
        (
          al_bool((xaAirInstAttrs(ins) === null)) &&
          (
            al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
            (
              al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i32") &&
              (
                al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
                (
                  al_equal(xaAirVOpArg1(nth(1n, as)), base) &&
                  (
                    al_eq(xaAirVOpTag(nth(2n, as)), sym("var")) &&
                    (
                      al_equal(xaAirVOpArg1(nth(2n, as)), idx) &&
                      (
                        al_eq(xaAirVOpTag(nth(3n, as)), sym("imm-i")) &&
                        (
                          al_equal(xaAirVOpArg1(nth(3n, as)), 4n) &&
                          (al_eq(xaAirVOpTag(nth(4n, as)), sym("imm-i")) && al_equal(xaAirVOpArg1(nth(4n, as)), off))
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
    return xaAirR17ssFindStx(iv, al_wrap((i + 1n)), n, base, idx, off, (al_truthy(hit) ? i : best));
  }
}

// local
/** @param {readonly unknown[]} iv @param {bigint} i @param {bigint} n @param {string} base @param {string} idx @param {bigint} off @param {readonly unknown[]} blks @param {bigint} nb @returns {boolean} */
function xaAirR17ssTailOkP(iv, i, n, base, idx, off, defM, blks, nb) {
  if ((i >= n)) {
    return true;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    if (al_truthy(xaAirR17spPureOpP(op))) {
      return xaAirR17ssTailOkP(iv, al_wrap((i + 1n)), n, base, idx, off, defM, blks, nb);
    } else if ((al_equal(op, "l.store") &&
      (xaListLen(as) === 4n) &&
      (xaAirInstAttrs(ins) === null) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i32") &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), base) &&
      al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(2n, as)))) &&
      al_truthy(xaAirR17spStrideDisjP(idx, off, xaAirVOpArg1(nth(2n, as)), defM, blks, nb)))) {
      return xaAirR17ssTailOkP(iv, al_wrap((i + 1n)), n, base, idx, off, defM, blks, nb);
    } else {
      return null;
    }
  }
}

// local
/** @param {readonly unknown[]} iv @param {bigint} i @param {bigint} n @param {bigint} k */
function xaAirR17ssMoveEnd(iv, i, n, k, acc) {
  if ((i >= n)) {
    return xaAirListToVec(reverse(cons(al_vec_ref(iv, k), acc)));
  } else {
    return xaAirR17ssMoveEnd(iv, al_wrap((i + 1n)), n, k, ((i === k) ? acc : cons(al_vec_ref(iv, i), acc)));
  }
}

// local
/** @param {readonly unknown[]} blks @param {bigint} b @param {bigint} nb */
function xaAirR17ssScanBlks(blks, b, nb, bi, defM, acc, chg) {
  if ((b >= nb)) {
    return cons((al_truthy(chg) ? xaAirListToVec(reverse(acc)) : blks), chg);
  } else {
    const blk = al_vec_ref(blks, b);
    const at = xaAirBlkAttrs(blk);
    const tm = xaAirBlkTerm(blk);
    const tas = ((tm === null) ? null : xaAirTermArgs(tm));
    const nblk = (
      (al_truthy(xaAirVHasAttrP(at, "cold")) ||
        (tm === null) ||
        (!(al_equal(al_str(xaAirTermOp(tm)), "jump"))) ||
        (!(xaListLen(tas) === 1n)) ||
        (!(al_eq(xaAirVOpTag(head(tas)), sym("blk-ref")))))
        ? blk
        : (() => {
          const ti = (bi.get(al_str(xaAirVOpArg1(head(tas)))) ?? null);
          const targs = xaAirVOpArg2(head(tas));
          const hblk = ((ti === null) ? null : al_vec_ref(blks, ti));
          const hl = (
            (hblk === null)
              ? null
              : xaAirR17ssHdrLoad(xaAirBlkInsts(hblk), 0n, al_len(xaAirBlkInsts(hblk)))
          );
          const pk = ((hl === null) ? -1n : xaAirR17spFindPidx(xaAirBlkParams(hblk), nth(1n, hl), 0n));
          const aop = (((pk >= 0n) && (pk < xaListLen(targs))) ? nth(pk, targs) : null);
          if (((aop === null) || (!(al_eq(xaAirVOpTag(aop), sym("var")))))) {
            return blk;
          } else {
            const iv = xaAirBlkInsts(blk);
            const ni = al_len(iv);
            const base = nth(0n, hl);
            const idx = xaAirVOpArg1(aop);
            const off = nth(2n, hl);
            const k = xaAirR17ssFindStx(iv, 0n, ni, base, idx, off, -1n);
            if (((k >= 0n) &&
              (k < al_wrap((ni - 1n))) &&
              al_truthy(xaAirR17ssTailOkP(iv, al_wrap((k + 1n)), ni, base, idx, off, defM, blks, nb)))) {
              return xaAirMkBlk(
                b,
                xaAirBlkName(blk),
                xaAirBlkParams(blk),
                xaAirR17ssMoveEnd(iv, 0n, ni, k, null),
                tm,
                at
              );
            } else {
              return blk;
            }
          }
        })()
    );
    return xaAirR17ssScanBlks(blks, al_wrap((b + 1n)), nb, bi, defM, cons(nblk, acc), (al_truthy(chg) ? chg : al_bool((!(al_eq(nblk, blk))))));
  }
}

/** Sink proven-disjoint `l.storex` to block end before `jump H` when `H` leads with matching `l.loadx`. */
function xaAirOptR17StlfSinkFn(fn) {
  if (((!al_truthy(xaAirOptLoopEnabledP(fn))) || (al_len(xaAirFnBlocks(fn)) < 3n))) {
    return fn;
  } else {
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    const r = xaAirR17ssScanBlks(blks, 0n, nb, xaAirFnBlkidx(fn), nth(0n, xaAirR1ScanBlks(blks, 0n, nb, new Map(), new Map(), new Map(), new Map())), null, null);
    if (al_truthy(tail(r))) {
      return xaAirOptRebuildFn(fn, head(r));
    } else {
      return fn;
    }
  }
}

/** True when `b -> (tb, fb)` is an `r3-win-guard` fast/slow split so `r13-scale-guard` may route `false` straight to `fb`. */
/** @param {readonly unknown[]} blks @param {bigint} b @param {bigint} tb @param {bigint} fb @returns {boolean} */
function xaAirR13sgWgDirectP(blks, b, tb, fb, pc) {
  return (
    al_equal((pc.get(fb) ?? null), 1n)
      ? (
        al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(blks, b)), "r3wg-done"))
          ? (
            (!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(blks, tb)), "cold"))))
              ? (
                al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(blks, fb)), "r3wg-done"))
                  ? xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(blks, fb)), "cold")
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
}

/** Prepend `ains` onto sole-pred slow block `fb` in `ed` when `direct-f` drops `_r13sg_c` and `fb` still uses `anm`. */
/** @param {readonly unknown[]} blks @param {bigint} fb */
function xaAirR13sgSinkAFb(ed, blks, fb, ains) {
  const fblk = al_vec_ref(blks, fb);
  const fiv = xaAirBlkInsts(fblk);
  return mapPut(ed, fb, xaAirMkBlk(
    fb,
    xaAirBlkName(fblk),
    xaAirBlkParams(fblk),
    xaAirListToVec(cons(ains, reverse(xaAirOptGvnPrefix(fiv, 0n, al_len(fiv), null)))),
    xaAirBlkTerm(fblk),
    xaAirBlkAttrs(fblk)
  ));
}

/** R17-9: Greatest-Fixed-Point Loop-Invariant Block-Parameter Elimination (`xa-air-opt-r17-inv-bparam-fn`). */
// local
/** @returns {boolean} */
function xaAirR17ipFactInP(f, fs) {
  if ((fs === null)) {
    return null;
  } else if (al_equal(head(fs), f)) {
    return true;
  } else {
    return xaAirR17ipFactInP(f, tail(fs));
  }
}

// local
/** @returns {boolean} */
function xaAirR17ipFactsCoverP(pfs, rfs) {
  if ((pfs === null)) {
    return true;
  } else if (al_truthy(xaAirR17ipFactInP(head(pfs), rfs))) {
    return xaAirR17ipFactsCoverP(tail(pfs), rfs);
  } else {
    return null;
  }
}

// local
/** @param {string} rty */
function xaAirR17ipSeedPs(ps, rty, rfs, vt, eqM) {
  if ((ps === null)) {
    return eqM;
  } else {
    const p = head(ps);
    const pnm = xaAirVParamName(p);
    const pfs = xaAirVValFacts(pnm, vt);
    const ok = (
      al_equal(al_str(nth(1n, p)), rty)
        ? ((!(al_truthy(xaAirVHasFactP(pfs, "unique")))) ? xaAirR17ipFactsCoverP(pfs, rfs) : null)
        : null
    );
    return xaAirR17ipSeedPs(tail(ps), rty, rfs, vt, (al_truthy(ok) ? mapPut(eqM, pnm, true) : eqM));
  }
}

// local
/** @param {readonly unknown[]} blks @param {bigint} b @param {bigint} nb @param {string} rty */
function xaAirR17ipSeedBlks(blks, b, nb, rty, rfs, vt, it, eqM) {
  if ((b >= nb)) {
    return eqM;
  } else {
    const blk = al_vec_ref(blks, b);
    const eq1 = (
      (al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) || it.has(al_str(xaAirBlkName(blk))))
        ? eqM
        : xaAirR17ipSeedPs(xaAirBlkParams(blk), rty, rfs, vt, eqM)
    );
    return xaAirR17ipSeedBlks(blks, al_wrap((b + 1n)), nb, rty, rfs, vt, it, eq1);
  }
}

// local
function xaAirR17ipDropArgs(ps, args, eqM, chg) {
  if (((ps === null) || (args === null))) {
    return cons(eqM, chg);
  } else {
    const pnm = xaAirVParamName(head(ps));
    const a = head(args);
    if ((eqM.has(pnm) && (!(al_eq(xaAirVOpTag(a), sym("var")) && eqM.has(xaAirVOpArg1(a)))))) {
      return xaAirR17ipDropArgs(tail(ps), tail(args), mapDel(eqM, pnm), true);
    } else {
      return xaAirR17ipDropArgs(tail(ps), tail(args), eqM, chg);
    }
  }
}

// local
/** @param {readonly unknown[]} blks */
function xaAirR17ipDropOps(ops, blks, bi, eqM, chg) {
  if ((ops === null)) {
    return cons(eqM, chg);
  } else {
    const a = head(ops);
    if (al_eq(xaAirVOpTag(a), sym("blk-ref"))) {
      const tid = (bi.get(al_str(xaAirVOpArg1(a))) ?? null);
      const r = (
        (tid === null)
          ? cons(eqM, chg)
          : xaAirR17ipDropArgs(xaAirBlkParams(al_vec_ref(blks, tid)), xaAirVOpArg2(a), eqM, chg)
      );
      return xaAirR17ipDropOps(tail(ops), blks, bi, head(r), tail(r));
    } else if (al_eq(xaAirVOpTag(a), sym("sw-arm"))) {
      return xaAirR17ipDropOps(cons(nth(2n, a), tail(ops)), blks, bi, eqM, chg);
    } else {
      return xaAirR17ipDropOps(tail(ops), blks, bi, eqM, chg);
    }
  }
}

// local
/** @param {readonly unknown[]} blks @param {bigint} b @param {bigint} nb */
function xaAirR17ipFpRound(blks, b, nb, bi, eqM, chg) {
  if ((b >= nb)) {
    return cons(eqM, chg);
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blks, b));
    const r = ((tm === null) ? cons(eqM, chg) : xaAirR17ipDropOps(xaAirTermArgs(tm), blks, bi, eqM, chg));
    return xaAirR17ipFpRound(blks, al_wrap((b + 1n)), nb, bi, head(r), tail(r));
  }
}

// local
/** @param {readonly unknown[]} blks @param {bigint} nb @param {bigint} rem */
function xaAirR17ipFp(blks, nb, bi, eqM, rem) {
  if ((rem <= 0n)) {
    return new Map();
  } else {
    const r = xaAirR17ipFpRound(blks, 0n, nb, bi, eqM, null);
    if ((!al_truthy(tail(r)))) {
      return head(r);
    } else {
      return xaAirR17ipFp(blks, nb, bi, head(r), al_wrap((rem - 1n)));
    }
  }
}

// local
/** @param {string} root */
function xaAirR17ipFilterPs(ps, eqM, root, acc) {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const pnm = xaAirVParamName(head(ps));
    return xaAirR17ipFilterPs(tail(ps), eqM, root, ((eqM.has(pnm) && (!(al_equal(pnm, root)))) ? acc : cons(head(ps), acc)));
  }
}

// local
/** @param {string} root */
function xaAirR17ipFilterArgs(ps, args, eqM, root, acc) {
  if (((ps === null) || (args === null))) {
    return reverse(acc);
  } else {
    const pnm = xaAirVParamName(head(ps));
    return xaAirR17ipFilterArgs(tail(ps), tail(args), eqM, root, ((eqM.has(pnm) && (!(al_equal(pnm, root)))) ? acc : cons(head(args), acc)));
  }
}

// local
/** @param {readonly unknown[]} blks @param {string} root */
function xaAirR17ipRwOps(ops, blks, bi, eqM, root, acc) {
  if ((ops === null)) {
    return reverse(acc);
  } else {
    const a = head(ops);
    if (al_eq(xaAirVOpTag(a), sym("blk-ref"))) {
      const tid = (bi.get(al_str(xaAirVOpArg1(a))) ?? null);
      const na = (
        ((tid === null) || (tid === 0n))
          ? a
          : [
            sym("blk-ref"),
            xaAirVOpArg1(a),
            xaAirR17ipFilterArgs(xaAirBlkParams(al_vec_ref(blks, tid)), xaAirVOpArg2(a), eqM, root, null)
          ]
      );
      return xaAirR17ipRwOps(tail(ops), blks, bi, eqM, root, cons(na, acc));
    } else if ((al_eq(xaAirVOpTag(a), sym("sw-arm")) && al_eq(xaAirVOpTag(nth(2n, a)), sym("blk-ref")))) {
      const r = nth(2n, a);
      const tid = (bi.get(al_str(xaAirVOpArg1(r))) ?? null);
      const nr = (
        ((tid === null) || (tid === 0n))
          ? r
          : [
            sym("blk-ref"),
            xaAirVOpArg1(r),
            xaAirR17ipFilterArgs(xaAirBlkParams(al_vec_ref(blks, tid)), xaAirVOpArg2(r), eqM, root, null)
          ]
      );
      return xaAirR17ipRwOps(tail(ops), blks, bi, eqM, root, cons([sym("sw-arm"), nth(1n, a), nr], acc));
    } else {
      return xaAirR17ipRwOps(tail(ops), blks, bi, eqM, root, cons(a, acc));
    }
  }
}

// local
/** @param {readonly unknown[]} blks @param {bigint} b @param {bigint} nb @param {string} root */
function xaAirR17ipRwBlks(blks, b, nb, bi, eqM, root, acc) {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blks, b);
    const tm = xaAirBlkTerm(blk);
    const nps = ((b === 0n) ? xaAirBlkParams(blk) : xaAirR17ipFilterPs(xaAirBlkParams(blk), eqM, root, null));
    const ntm = (
      (tm === null)
        ? null
        : xaAirMkTerm(
          xaAirTermOp(tm),
          xaAirR17ipRwOps(xaAirTermArgs(tm), blks, bi, eqM, root, null),
          xaAirTermSrc(tm),
          xaAirTermAttrs(tm)
        )
    );
    return xaAirR17ipRwBlks(blks, al_wrap((b + 1n)), nb, bi, eqM, root, cons(xaAirMkBlk(b, xaAirBlkName(blk), nps, xaAirBlkInsts(blk), ntm, xaAirBlkAttrs(blk)), acc));
  }
}

// local
/** @param {string} root */
function xaAirR17ipMkSub(ks, root, m) {
  if ((ks === null)) {
    return m;
  } else {
    return xaAirR17ipMkSub(tail(ks), root, (al_equal(head(ks), root) ? m : mapPut(m, head(ks), [sym("var"), root])));
  }
}

// local
/** @param {bigint} pidx */
function xaAirR17ipTryRoots(fn, roots, pidx) {
  if ((roots === null)) {
    return fn;
  } else {
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    const bi = xaAirFnBlkidx(fn);
    const vt = xaAirFnValtbl(fn);
    const b0nm = al_str(xaAirBlkName(al_vec_ref(blks, 0n)));
    const p = head(roots);
    const root = xaAirVParamName(p);
    const rty = al_str(nth(1n, p));
    const rfs = xaAirVValFacts(root, vt);
    const it = xaAirDbpInstTgtsBlks(blks, 0n, nb, new Map());
    const eq0 = (
      (al_equal(rty, "val") &&
        (!(al_truthy(xaAirVHasFactP(rfs, "fix")))) &&
        (!(rfs === null)) &&
        al_truthy(xaAirR17rpB0InvP(blks, 0n, nb, b0nm, pidx, root)))
        ? xaAirR17ipSeedBlks(blks, 1n, nb, rty, rfs, vt, it, mapPut(new Map(), root, true))
        : new Map()
    );
    const eq1 = ((al_len(eq0) <= 1n) ? eq0 : xaAirR17ipFp(blks, nb, bi, eq0, 16n));
    const sm = ((al_len(eq1) <= 1n) ? new Map() : xaAirR17ipMkSub(mapKeys(eq1), root, new Map()));
    if ((al_len(sm) === 0n)) {
      return xaAirR17ipTryRoots(fn, tail(roots), al_wrap((pidx + 1n)));
    } else {
      return xaAirR17ipTryRoots(xaAirOptRebuildFn(
        fn,
        xaAirOptApplySubstBlks(xaAirR17ipRwBlks(blks, 0n, nb, bi, eq1, root, null), 0n, nb, sm, null)
      ), tail(roots), al_wrap((pidx + 1n)));
    }
  }
}

/** True when `blks` contains at least one backedge (`tid <= b`) (acyclic DAGs use `l-dead-bparam`). */
// local
/** @param {bigint} b @returns {boolean} */
function xaAirR17ipOpsBackP(ops, b, bi) {
  if ((ops === null)) {
    return null;
  } else {
    const a = head(ops);
    if (al_eq(xaAirVOpTag(a), sym("blk-ref"))) {
      const tid = (bi.get(al_str(xaAirVOpArg1(a))) ?? null);
      if (((!(tid === null)) && (tid <= b))) {
        return true;
      } else {
        return xaAirR17ipOpsBackP(tail(ops), b, bi);
      }
    } else if (al_eq(xaAirVOpTag(a), sym("sw-arm"))) {
      return xaAirR17ipOpsBackP(cons(nth(2n, a), tail(ops)), b, bi);
    } else {
      return xaAirR17ipOpsBackP(tail(ops), b, bi);
    }
  }
}

// local
/** @param {readonly unknown[]} blks @param {bigint} b @param {bigint} nb @returns {boolean} */
function xaAirR17ipHasLoopP(blks, b, nb, bi) {
  if ((b >= nb)) {
    return null;
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blks, b));
    if (((!(tm === null)) && al_truthy(xaAirR17ipOpsBackP(xaAirTermArgs(tm), b, bi)))) {
      return true;
    } else {
      return xaAirR17ipHasLoopP(blks, al_wrap((b + 1n)), nb, bi);
    }
  }
}

/** Collapse loop-invariant non-fix typed `val` container block-parameter cycles back to entry params. */
function xaAirOptR17InvBparamFn(fn) {
  const blks = xaAirFnBlocks(fn);
  const nb = al_len(blks);
  if (((!al_truthy(xaAirOptLoopEnabledP(fn))) ||
    (nb < 3n) ||
    (!(al_truthy(xaAirR17ipHasLoopP(blks, 0n, nb, xaAirFnBlkidx(fn))))))) {
    return fn;
  } else {
    return xaAirR17ipTryRoots(fn, xaAirBlkParams(al_vec_ref(blks, 0n)), 0n);
  }
}

/** R17-10: No-Alloc Leaf Return-Parameter Propagation (`xa-air-opt-r17-ret-param-fns`). */
// local
/** @param {readonly unknown[]} iv @param {bigint} i @param {bigint} n @returns {boolean} */
function xaAirR17rpNoallocIv(iv, i, n) {
  if ((i >= n)) {
    return true;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    if (al_equal(op, "call.rt")) {
      if (((xaListLen(as) === 1n) &&
        al_eq(xaAirVOpTag(head(as)), sym("imm-sym")) &&
        al_truthy((() => {
          const sn = al_str(xaAirVOpArg1(head(as)));
          return (
            al_equal(sn, "rt_err_i32_rng") ||
            (al_equal(sn, "rt_err_u8_rng") || (al_equal(sn, "rt_prim_oob") || al_equal(sn, "rt_div_zero")))
          );
        })()))) {
        return xaAirR17rpNoallocIv(iv, al_wrap((i + 1n)), n);
      } else {
        return null;
      }
    } else if ((al_truthy(stringEqAt(op, 0n, "call")) ||
      al_truthy(stringEqAt(op, 0n, "l.alloc")) ||
      (al_truthy(stringEqAt(op, 0n, "h.")) && (!(al_equal(op, "h.const")))))) {
      return null;
    } else {
      return xaAirR17rpNoallocIv(iv, al_wrap((i + 1n)), n);
    }
  }
}

// local
/** @param {readonly unknown[]} blks @param {bigint} b @param {bigint} nb @param {bigint} cur @returns {bigint} */
function xaAirR17rpFnK(blks, b, nb, pmap, cur) {
  if ((b >= nb)) {
    return cur;
  } else {
    const blk = al_vec_ref(blks, b);
    const iv = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
    const tas = ((tm === null) ? null : xaAirTermArgs(tm));
    if (((!(al_truthy(xaAirR17rpNoallocIv(iv, 0n, al_len(iv))))) || al_truthy(xaAirVTailcallOpP(top)))) {
      return -1n;
    } else if (al_equal(top, "ret")) {
      if (((xaListLen(tas) === 1n) &&
        al_eq(xaAirVOpTag(head(tas)), sym("var")) &&
        pmap.has(xaAirVOpArg1(head(tas))))) {
        const k = (pmap.get(xaAirVOpArg1(head(tas))) ?? null);
        if (((cur < 0n) || (cur === k))) {
          return xaAirR17rpFnK(blks, al_wrap((b + 1n)), nb, pmap, k);
        } else {
          return -1n;
        }
      } else {
        return -1n;
      }
    } else {
      return xaAirR17rpFnK(blks, al_wrap((b + 1n)), nb, pmap, cur);
    }
  }
}

// local
/** @param {bigint} k */
function xaAirR17rpPmap(ps, k, m) {
  if ((ps === null)) {
    return m;
  } else {
    return xaAirR17rpPmap(tail(ps), al_wrap((k + 1n)), mapPut(m, xaAirVParamName(head(ps)), k));
  }
}

// local
/** @param {string} b0nm @param {bigint} k @param {string} pnm @returns {boolean} */
function xaAirR17rpB0OpsInvP(ops, b0nm, k, pnm) {
  if ((ops === null)) {
    return true;
  } else {
    const a = head(ops);
    if ((al_eq(xaAirVOpTag(a), sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(a)), b0nm))) {
      const ea = xaAirVOpArg2(a);
      if (((k < xaListLen(ea)) && al_equal(nth(k, ea), [sym("var"), pnm]))) {
        return xaAirR17rpB0OpsInvP(tail(ops), b0nm, k, pnm);
      } else {
        return null;
      }
    } else if (al_eq(xaAirVOpTag(a), sym("sw-arm"))) {
      return xaAirR17rpB0OpsInvP(cons(nth(2n, a), tail(ops)), b0nm, k, pnm);
    } else {
      return xaAirR17rpB0OpsInvP(tail(ops), b0nm, k, pnm);
    }
  }
}

// local
/** @param {readonly unknown[]} blks @param {bigint} b @param {bigint} nb @param {string} b0nm @param {bigint} k @param {string} pnm @returns {boolean} */
function xaAirR17rpB0InvP(blks, b, nb, b0nm, k, pnm) {
  if ((b >= nb)) {
    return true;
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blks, b));
    if (((tm === null) || al_truthy(xaAirR17rpB0OpsInvP(xaAirTermArgs(tm), b0nm, k, pnm)))) {
      return xaAirR17rpB0InvP(blks, al_wrap((b + 1n)), nb, b0nm, k, pnm);
    } else {
      return null;
    }
  }
}

// local
function xaAirR17rpScanFns(fns, m) {
  if ((fns === null)) {
    return m;
  } else {
    const fn = head(fns);
    const at = xaAirFnAttrs(fn);
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    const ps = xaAirFnParams(fn);
    const ok = (
      al_truthy(xaAirVHasAttrP(at, "sv-nomv"))
        ? (
          al_bool((!(al_truthy(xaAirVHasAttrP(at, "ffi-export"))))) &&
          (
            al_bool((!(al_truthy(xaAirVHasAttrP(at, "wproof-body"))))) &&
            (al_bool((xaListLen(xaAirFnRets(fn)) === 1n)) && al_bool((nb >= 1n)))
          )
        )
        : null
    );
    const k0 = (al_truthy(ok) ? xaAirR17rpFnK(blks, 0n, nb, xaAirR17rpPmap(ps, 0n, new Map()), -1n) : -1n);
    const k = (
      ((k0 >= 0n) &&
        (k0 < xaListLen(ps)) &&
        al_truthy(xaAirR17rpB0InvP(blks, 0n, nb, al_str(xaAirBlkName(al_vec_ref(blks, 0n))), k0, xaAirVParamName(nth(k0, ps)))))
        ? k0
        : -1n
    );
    return xaAirR17rpScanFns(tail(fns), ((k >= 0n) ? mapPut(m, al_str(xaAirFnName(fn)), k) : m));
  }
}

// local
/** @param {readonly unknown[]} iv @param {bigint} i @param {bigint} n */
function xaAirR17rpSubIv(iv, i, n, rpM, vt, sm) {
  if ((i >= n)) {
    return sm;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    if (((al_equal(op, "call") || al_equal(op, "call.u")) &&
      pairp(ds) &&
      (tail(ds) === null) &&
      pairp(as) &&
      al_eq(xaAirVOpTag(head(as)), sym("imm-sym")) &&
      rpM.has(al_str(xaAirVOpArg1(head(as)))))) {
      const k = (rpM.get(al_str(xaAirVOpArg1(head(as)))) ?? null);
      const cargs = tail(as);
      const a = ((k < xaListLen(cargs)) ? nth(k, cargs) : null);
      const dnm = xaAirVDstName(head(ds));
      const dty = al_str(nth(1n, head(ds)));
      if (((!(a === null)) &&
        al_eq(xaAirVOpTag(a), sym("var")) &&
        al_truthy((() => {
          const v = xaAirVOpArg1(a);
          const dfs = xaAirVValFacts(dnm, vt);
          const vfs = xaAirVValFacts(v, vt);
          return (
            (!(al_equal(v, dnm)))
              ? (
                al_equal(al_str(xaAirVOpType(a, vt)), dty)
                  ? (
                    (!(al_truthy(xaAirVHasFactP(vfs, "unique"))))
                      ? ((!(al_truthy(xaAirVHasFactP(dfs, "unique")))) ? xaAirR17ipFactsCoverP(dfs, vfs) : null)
                      : null
                  )
                  : null
              )
              : null
          );
        })()))) {
        return xaAirR17rpSubIv(iv, al_wrap((i + 1n)), n, rpM, vt, mapPut(sm, dnm, a));
      } else {
        return xaAirR17rpSubIv(iv, al_wrap((i + 1n)), n, rpM, vt, sm);
      }
    } else {
      return xaAirR17rpSubIv(iv, al_wrap((i + 1n)), n, rpM, vt, sm);
    }
  }
}

// local
/** @param {readonly unknown[]} blks @param {bigint} b @param {bigint} nb */
function xaAirR17rpSubBlks(blks, b, nb, rpM, vt, sm) {
  if ((b >= nb)) {
    return sm;
  } else {
    const iv = xaAirBlkInsts(al_vec_ref(blks, b));
    return xaAirR17rpSubBlks(blks, al_wrap((b + 1n)), nb, rpM, vt, xaAirR17rpSubIv(iv, 0n, al_len(iv), rpM, vt, sm));
  }
}

// local
function xaAirR17rpApplyFns(fns, rpM, acc) {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    const fn = head(fns);
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    const sm0 = (
      al_truthy(xaAirOptLoopEnabledP(fn))
        ? xaAirR17rpSubBlks(blks, 0n, nb, rpM, xaAirFnValtbl(fn), new Map())
        : new Map()
    );
    const n0 = al_len(sm0);
    const sm = ((n0 === 0n) ? sm0 : xaAirR2mFlatten(mapKeys(sm0), sm0, al_wrap((n0 + 2n)), new Map()));
    const fn1 = (
      ((sm === null) || (al_len(sm) === 0n))
        ? fn
        : xaAirOptR17InvBparamFn(xaAirOptRebuildFn(fn, xaAirOptApplySubstBlks(blks, 0n, nb, sm, null)))
    );
    return xaAirR17rpApplyFns(tail(fns), rpM, cons(fn1, acc));
  }
}

/** Substitute uses of `d = (call g a0..ak..)` with `a_k` for no-alloc `sv-nomv` leaves always returning invariant param `k`. */
function xaAirOptR17RetParamFns(fns) {
  const rpM = xaAirR17rpScanFns(fns, new Map());
  if ((al_len(rpM) === 0n)) {
    return fns;
  } else {
    return xaAirR17rpApplyFns(fns, rpM, null);
  }
}

