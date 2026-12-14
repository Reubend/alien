// [Alien pure view (ts) | 117 fns, 0 structs | 0 effectful]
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

/** Collect `(dst-param-loc . src-arg-loc)` parallel-copy pairs for variable arguments on a CFG edge. */
export function xaBeA64BrefVarPairs(bparams: unknown, argOps: unknown, vmap: unknown, locMap: unknown, vrepM: unknown, acc: unknown): unknown {
  if (((bparams === null) || (argOps === null))) {
    return reverse(acc);
  } else {
    const p = head(bparams);
    const aop = head(argOps);
    if ((!(al_eq(xaAirVOpTag(aop), sym("var"))))) {
      return xaBeA64BrefVarPairs(tail(bparams), tail(argOps), vmap, locMap, vrepM, acc);
    } else {
      const dvid = xaAirRaVmapGet(vmap, xaAirVParamName(p));
      const svid = xaAirRaVmapGet(vmap, xaAirVOpArg1(aop));
      if (((dvid === null) || (svid === null))) {
        return xaBeA64BrefVarPairs(tail(bparams), tail(argOps), vmap, locMap, vrepM, acc);
      } else {
        const dl = xaBeA64RaLoc(locMap, dvid);
        const sl = xaBeA64RaLoc(locMap, svid);
        if (((dl === null) || (sl === null))) {
          return xaBeA64BrefVarPairs(tail(bparams), tail(argOps), vmap, locMap, vrepM, acc);
        } else {
          return xaBeA64BrefVarPairs(tail(bparams), tail(argOps), vmap, locMap, vrepM, cons(cons(xaAirRaParcopyTagLoc(dvid, dl, vrepM), xaAirRaParcopyTagLoc(svid, sl, vrepM)), acc));
        }
      }
    }
  }
}

/** Resolve variable SSA block-argument transfers on a CFG edge into cycle-free moves using `x16` as cycle temp. */
export function xaBeA64BrefEdgeMovs(bref: unknown, airFn: unknown, ctx: unknown): unknown {
  const bname = xaAirVOpArg1(bref);
  const bargs = xaAirVOpArg2(bref);
  if ((bargs === null)) {
    return null;
  } else {
    const dstBid = ((al_at(ctx, 7n)).get(bname) ?? null);
    const dblk = xaAirVBlkAt(xaAirFnBlocks(airFn), dstBid);
    const locMap = al_at(ctx, 2n);
    const vmap = al_at(ctx, 3n);
    const vrepM = xaBeA64FrVrepM(al_at(ctx, 4n));
    const pairs = xaBeA64BrefVarPairs(xaAirBlkParams(dblk), bargs, vmap, locMap, vrepM, null);
    if ((pairs === null)) {
      return null;
    } else {
      const movs = xaBeA64ResolveParcopyFast(pairs);
      if ((pairp(movs) && al_eq(head(movs), sym("err")))) {
        throw new Error(("A64 edge parcopy error: " + nth(1n, movs)));
      } else {
        return movs;
      }
    }
  }
}

/** Materialize constant block arguments into target block-parameter locations on an outgoing edge. */
export function xaBeA64ConstEdgeArgs(bparams: unknown, argOps: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  if (((bparams === null) || (argOps === null))) {
    return st;
  } else {
    const p = head(bparams);
    const op = head(argOps);
    return xaBeA64ConstEdgeArgs(tail(bparams), tail(argOps), locMap, vmap, fr, dataMap, (
      al_eq(xaAirVOpTag(op), sym("var"))
        ? st
        : (() => {
          const dXloc = xaBeA64VregLoc(xaAirVParamName(p), locMap, vmap, fr);
          const boxP = al_equal(al_str(xaAirVParamType(p)), "val");
          return xaBeA64MoveOpToXloc(dXloc, op, locMap, vmap, fr, boxP, dataMap, st);
        })()
    ));
  }
}

/** Return true if a block reference carries any non-variable (constant) edge argument. */
export function xaBeA64EdgeHasConstP(argOps: unknown): unknown {
  if ((argOps === null)) {
    return null;
  } else if ((!(al_eq(xaAirVOpTag(head(argOps)), sym("var"))))) {
    return true;
  } else {
    return xaBeA64EdgeHasConstP(tail(argOps));
  }
}

/** Emit pre-resolved variable parcopies followed by constant edge argument materializations. */
export function xaBeA64EmitEdgeCopiesMovs(movs: unknown, bref: unknown, airFn: unknown, ctx: unknown, st: unknown): unknown {
  const fr = al_at(ctx, 4n);
  const locMap = al_at(ctx, 2n);
  const vmap = al_at(ctx, 3n);
  const dataMap = al_at(ctx, 1n);
  const bmap = al_at(ctx, 7n);
  const bname = xaAirVOpArg1(bref);
  const dstBid = (bmap.get(bname) ?? null);
  const bparams = xaAirBlkParams(xaAirVBlkAt(xaAirFnBlocks(airFn), dstBid));
  const __th_1 = st;
  const __th_2 = xaBeA64EmitParcopyMovs(movs, fr, __th_1);
  return xaBeA64ConstEdgeArgs(bparams, xaAirVOpArg2(bref), locMap, vmap, fr, dataMap, __th_2);
}

/** Resolve and emit all SSA block-argument transfers for one outgoing CFG edge. */
export function xaBeA64EmitEdgeCopies(srcBid: unknown, bref: unknown, airFn: unknown, ctx: unknown, st: unknown): unknown {
  return xaBeA64EmitEdgeCopiesMovs(xaBeA64BrefEdgeMovs(bref, airFn, ctx), bref, airFn, ctx, st);
}

/** Emit edge copies for a block reference and branch to it unless it falls through to `next-bid`. */
export function xaBeA64EmitJumpToBref(srcBid: unknown, bref0: unknown, nextBid: unknown, airFn: unknown, ctx: unknown, st: unknown): unknown {
  const bjoinM = al_at(ctx, 9n);
  const bref = ((bjoinM === null) ? bref0 : xaBeA64ResolveBref(bref0, bjoinM, 6n));
  const bmap = al_at(ctx, 7n);
  const blkLblMap = al_at(ctx, 6n);
  const dstBid = (bmap.get(xaAirVOpArg1(bref)) ?? null);
  const dstLbl = xaBeA64BlockLabel(blkLblMap, dstBid);
  const st1 = xaBeA64EmitEdgeCopies(srcBid, bref, airFn, ctx, st);
  if (((!(nextBid === null)) && (dstBid === nextBid))) {
    return st1;
  } else {
    return xaBeA64Emit([sym("b"), dstLbl], st1);
  }
}

/** Materialize typed immediate operands (GPR with optional boxing, or f32/f64 FPR) into target registers. */
export function xaBeA64LoadImmTypedArgs(items: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  if ((items === null)) {
    return st;
  } else {
    const it = head(items);
    const rname = nth(0n, it);
    const op = nth(1n, it);
    const boxP = nth(2n, it);
    const rk = nth(3n, it);
    const gid = xaBeA64GprId(rname);
    if ((gid >= 0n)) {
      return xaBeA64LoadImmTypedArgs(tail(items), locMap, vmap, fr, dataMap, xaBeA64LoadOpGpr(op, gid, locMap, vmap, fr, boxP, dataMap, st));
    } else {
      const fid = xaBeA64FprId(rname);
      return xaBeA64LoadImmTypedArgs(tail(items), locMap, vmap, fr, dataMap, xaBeA64LoadOpFprTyped(op, al_str(rk), fid, locMap, vmap, fr, dataMap, st));
    }
  }
}

/** Split `ret` operands into GPR return items and FP/SIMD return items while preserving vector types. */
export function xaBeA64PartitionRetArgs(args: unknown, rets: unknown, valtbl: unknown, gacc: unknown, facc: unknown): unknown {
  if ((args === null)) {
    return cons(reverse(gacc), reverse(facc));
  } else {
    const op = head(args);
    const rty = (pairp(rets) ? head(rets) : xaAirVOpType(op, valtbl));
    const nrets = (pairp(rets) ? tail(rets) : null);
    const rk = xaAirRaRepKind(xaAirRaNormRep(((rty === null) ? "val" : rty)));
    if ((al_eq(rk, sym("fp")) || al_eq(rk, sym("simd")))) {
      return xaBeA64PartitionRetArgs(tail(args), nrets, valtbl, gacc, cons(cons(op, rty), facc));
    } else {
      return xaBeA64PartitionRetArgs(tail(args), nrets, valtbl, cons(cons(op, rty), gacc), facc);
    }
  }
}

/** Separate typed operands into register parcopy pairs (for vregs) and immediate load descriptors. */
export function xaBeA64TypedRegPairs(items: unknown, regs: unknown, rkSimdP: unknown, vmap: unknown, locMap: unknown, regAcc: unknown, immAcc: unknown): unknown {
  if (((items === null) || (regs === null))) {
    return cons(reverse(regAcc), reverse(immAcc));
  } else {
    const it = head(items);
    const op = head(it);
    const ty = tail(it);
    const boxP = al_equal(al_str(ty), "val");
    const rk = xaAirRaRepKind(xaAirRaNormRep(((ty === null) ? "val" : ty)));
    const itemSimdP = (al_truthy(rkSimdP) ? al_eq(rk, sym("simd")) : null);
    const rname = head(regs);
    if (al_eq(xaAirVOpTag(op), sym("var"))) {
      const loc0 = xaBeA64RaLoc(locMap, xaAirRaVmapGet(vmap, xaAirVOpArg1(op)));
      const loc = (
        (al_truthy(itemSimdP) && al_truthy(xaAirRaRawSlotP(loc0)))
          ? [sym("simd-slot"), nth(1n, loc0)]
          : loc0
      );
      return xaBeA64TypedRegPairs(tail(items), tail(regs), rkSimdP, vmap, locMap, cons(cons(rname, loc), regAcc), immAcc);
    } else {
      return xaBeA64TypedRegPairs(tail(items), tail(regs), rkSimdP, vmap, locMap, regAcc, cons([rname, op, boxP, ty], immAcc));
    }
  }
}

/** Store multi-value GPR return values at indices 8..11 into thread-context mv-roots (`[x28 + 232..256]`). */
export function xaBeA64StoreMvExtraTyped(items: unknown, idx: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  if ((items === null)) {
    return st;
  } else if ((idx < 8n)) {
    return xaBeA64StoreMvExtraTyped(tail(items), al_wrap((idx + 1n)), locMap, vmap, fr, dataMap, st);
  } else if ((!al_truthy(xaBeA64MvOffOkP(idx)))) {
    throw new Error(("A64 MV return overflow: mv-roots max 4 qwords (TC 232..263), got idx " + al_str(idx)));
  } else {
    const it = head(items);
    const op = head(it);
    const boxP = al_equal(al_str(tail(it)), "val");
    const tcOff = al_wrap((232n + al_wrap((8n * al_wrap((idx - 8n))))));
    return xaBeA64StoreMvExtraTyped(tail(items), al_wrap((idx + 1n)), locMap, vmap, fr, dataMap, (() => {
      const __th_1 = st;
      const __th_2 = xaBeA64LoadOpGpr(op, 16n, locMap, vmap, fr, boxP, dataMap, __th_1);
      return xaBeA64EmitStoreOff(sym("x"), 16n, 28n, tcOff, 17n, __th_2);
    })());
  }
}

/**
 * Lower `ret`: populate `d0..d7` and `x0..x7` (setting `[x28+216]`/`[x28+224]` for MV returns
 * or sharing a single framed epilogue when multiple single-GPR 0-FP returns exist), run profiler exit + epilogue, and emit `ret`.
 */
export function xaBeA64EmitRet(bid: unknown, args: unknown, airFn: unknown, ctx: unknown, st: unknown): unknown {
  const fr = al_at(ctx, 4n);
  const locMap = al_at(ctx, 2n);
  const vmap = al_at(ctx, 3n);
  const dataMap = al_at(ctx, 1n);
  const valtbl = xaAirFnValtbl(airFn);
  const part = xaBeA64PartitionRetArgs(args, xaAirFnRets(airFn), valtbl, null, null);
  const gprItems = head(part);
  const fpItems = tail(part);
  const _fpChk = (
    al_truthy(xaBeA64FpRetCountOkP(xaListLen(fpItems)))
      ? null
      : (() => { throw new Error(("A64 ret FP overflow: max 8 FP/SIMD return regs, got " + al_str(xaListLen(fpItems)))); })()
  );
  const tfp = ["d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7"];
  const fpSp = (
    (fpItems === null)
      ? cons(null, null)
      : xaBeA64TypedRegPairs(fpItems, tfp, true, vmap, locMap, null, null)
  );
  const fpMovs = ((head(fpSp) === null) ? null : xaAirRaResolveParcopy(head(fpSp), "x16"));
  const stFp = (
    (pairp(fpMovs) && al_eq(head(fpMovs), sym("err")))
      ? (() => { throw new Error(("A64 ret FP parcopy error: " + nth(1n, fpMovs))); })()
      : (() => {
        const __th_1 = st;
        const __th_2 = xaBeA64EmitParcopyMovs(fpMovs, fr, __th_1);
        return xaBeA64LoadImmTypedArgs(tail(fpSp), locMap, vmap, fr, dataMap, __th_2);
      })()
  );
  const ng = xaListLen(gprItems);
  const noTcP = ((al_len(ctx) > 14n) ? al_at(ctx, 14n) : null);
  const rawMvP = xaAirIntFnRawMvP(airFn);
  const _rmvChk = (
    (al_truthy(rawMvP) && ((ng > 8n) || (al_wrap((ng + xaListLen(fpItems))) > 8n)))
      ? (() => { throw new Error(("A64 raw-mv ret overflow: ng=" + al_str(ng))); })()
      : null
  );
  const epiInfo = (
    ((!al_truthy(rawMvP)) && (fpItems === null) && (ng <= 1n) && (al_len(ctx) > 12n))
      ? al_at(ctx, 12n)
      : null
  );
  if ((ng === 0n)) {
    const s0 = xaBeA64Emit([sym("movz"), 0n, 7n, 0n], stFp);
    if (((!(epiInfo === null)) && (!(bid === nth(0n, epiInfo))) && (nth(2n, epiInfo)).has(bid))) {
      return xaBeA64Emit([sym("b"), nth(1n, epiInfo)], s0);
    } else {
      const s1 = (
        ((!(epiInfo === null)) && (bid === nth(0n, epiInfo)))
          ? xaBeA64Emit([sym("lbl"), nth(1n, epiInfo)], s0)
          : s0
      );
      const s2 = ((al_truthy(noTcP) || al_truthy(rawMvP)) ? s1 : xaBeA64Emit([sym("str-x"), 31n, 28n, 224n], s1));
      const __th_1 = s2;
      const __th_2 = xaBeA64EmitProfExit(fr, __th_1);
      const __th_3 = xaBeA64EmitEpilogue(fr, __th_2);
      return xaBeA64Emit([sym("ret")], __th_3);
    }
  } else if ((ng === 1n)) {
    const it0 = head(gprItems);
    const a0 = head(it0);
    const box0 = al_equal(al_str(tail(it0)), "val");
    const s0 = xaBeA64LoadOpGpr(a0, 0n, locMap, vmap, fr, box0, dataMap, stFp);
    if (((!(epiInfo === null)) && (!(bid === nth(0n, epiInfo))) && (nth(2n, epiInfo)).has(bid))) {
      return xaBeA64Emit([sym("b"), nth(1n, epiInfo)], s0);
    } else {
      const s1 = (
        ((!(epiInfo === null)) && (bid === nth(0n, epiInfo)))
          ? xaBeA64Emit([sym("lbl"), nth(1n, epiInfo)], s0)
          : s0
      );
      const s2 = ((al_truthy(noTcP) || al_truthy(rawMvP)) ? s1 : xaBeA64Emit([sym("str-x"), 31n, 28n, 224n], s1));
      const __th_1 = s2;
      const __th_2 = xaBeA64EmitProfExit(fr, __th_1);
      const __th_3 = xaBeA64EmitEpilogue(fr, __th_2);
      return xaBeA64Emit([sym("ret")], __th_3);
    }
  } else {
    const st1 = (
      al_truthy(rawMvP)
        ? stFp
        : xaBeA64StoreMvExtraTyped(gprItems, 0n, locMap, vmap, fr, dataMap, stFp)
    );
    const tret = ["x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"];
    const mvPairs = xaBeA64TypedRegPairs(gprItems, tret, null, vmap, locMap, null, null);
    const regPairs = head(mvPairs);
    const immItems = tail(mvPairs);
    const movs = ((regPairs === null) ? null : xaAirRaResolveParcopy(regPairs, "x16"));
    const st2 = (
      (pairp(movs) && al_eq(head(movs), sym("err")))
        ? (() => { throw new Error(("A64 ret MV parcopy error: " + nth(1n, movs))); })()
        : xaBeA64EmitParcopyMovs(movs, fr, st1)
    );
    const st3 = xaBeA64LoadImmTypedArgs(immItems, locMap, vmap, fr, dataMap, st2);
    const framelessP = xaBeA64FrFramelessP(fr);
    const st4 = ((al_truthy(noTcP) || al_truthy(rawMvP)) ? st3 : (al_truthy(framelessP) ? (() => {
      const __th_1 = st3;
      const __th_2 = xaBeA64EmitImm64(16n, ng, __th_1);
      const __th_3 = xaBeA64Emit([sym("str-x"), 16n, 28n, 216n], __th_2);
      return xaBeA64Emit([sym("str-x"), 29n, 28n, 224n], __th_3);
    })() : (() => {
      const __th_1 = st3;
      const __th_2 = xaBeA64EmitImm64(16n, ng, __th_1);
      const __th_3 = xaBeA64Emit([sym("str-x"), 16n, 28n, 216n], __th_2);
      const __th_4 = xaBeA64Emit([sym("ldr-x"), 16n, 29n, 0n], __th_3);
      return xaBeA64Emit([sym("str-x"), 16n, 28n, 224n], __th_4);
    })()));
    const __th_1 = st4;
    const __th_2 = xaBeA64EmitProfExit(fr, __th_1);
    const __th_3 = xaBeA64EmitEpilogue(fr, __th_2);
    return xaBeA64Emit([sym("ret")], __th_3);
  }
}

/** Store extra multi-value `h.catch-ret` operands (indices 8..11) into `[x28 + 232..256]`. */
export function xaBeA64StoreMvExtra(args: unknown, idx: unknown, boxP: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  if ((args === null)) {
    return st;
  } else if ((idx < 8n)) {
    return xaBeA64StoreMvExtra(tail(args), al_wrap((idx + 1n)), boxP, locMap, vmap, fr, dataMap, st);
  } else if ((!al_truthy(xaBeA64MvOffOkP(idx)))) {
    throw new Error(("A64 MV catch-ret overflow: mv-roots max 4 qwords (TC 232..263), got idx " + al_str(idx)));
  } else {
    const tcOff = al_wrap((232n + al_wrap((8n * al_wrap((idx - 8n))))));
    return xaBeA64StoreMvExtra(tail(args), al_wrap((idx + 1n)), boxP, locMap, vmap, fr, dataMap, (() => {
      const __th_1 = st;
      const __th_2 = xaBeA64LoadOpGpr(head(args), 16n, locMap, vmap, fr, boxP, dataMap, __th_1);
      return xaBeA64EmitStoreOff(sym("x"), 16n, 28n, tcOff, 17n, __th_2);
    })());
  }
}

/** Split operands for MV `h.catch-ret` or `l.sys` into fixed-register parcopy pairs and immediate items. */
export function xaBeA64MvRegPairsTyped(args: unknown, regs: unknown, boxP: unknown, locMap: unknown, vmap: unknown, regAcc: unknown, immAcc: unknown): unknown {
  if (((args === null) || (regs === null))) {
    return cons(reverse(regAcc), reverse(immAcc));
  } else {
    const op = head(args);
    const rname = head(regs);
    if (al_eq(xaAirVOpTag(op), sym("var"))) {
      const loc = xaBeA64RaLoc(locMap, xaAirRaVmapGet(vmap, xaAirVOpArg1(op)));
      return xaBeA64MvRegPairsTyped(tail(args), tail(regs), boxP, locMap, vmap, cons(cons(rname, loc), regAcc), immAcc);
    } else {
      return xaBeA64MvRegPairsTyped(tail(args), tail(regs), boxP, locMap, vmap, regAcc, cons([rname, op, boxP, "val"], immAcc));
    }
  }
}

/**
 * Forward an active multi-value return across a frame-retaining tailcall by updating `[x28+224]`
 * from `x29` to caller's saved `fp` (`[x29]`) before running epilogue and `ret`.
 */
export function xaBeA64EmitMvFwdEpilogue(fr: unknown, st: unknown): unknown {
  const lskipR = xaBeA64NewLbl(".Lmvfw_", st);
  const lskip = head(lskipR);
  const __th_1 = tail(lskipR);
  const __th_2 = xaBeA64Emit([sym("ldr-x"), 16n, 28n, 224n], __th_1);
  const __th_3 = xaBeA64Emit([sym("cmp-r"), 16n, 29n], __th_2);
  const __th_4 = xaBeA64Emit([sym("bcond"), "ne", lskip], __th_3);
  const __th_5 = xaBeA64Emit([sym("ldr-x"), 16n, 29n, 0n], __th_4);
  const __th_6 = xaBeA64Emit([sym("str-x"), 16n, 28n, 224n], __th_5);
  const __th_7 = xaBeA64Emit([sym("lbl"), lskip], __th_6);
  const __th_8 = xaBeA64EmitProfExit(fr, __th_7);
  const __th_9 = xaBeA64EmitEpilogue(fr, __th_8);
  return xaBeA64Emit([sym("ret")], __th_9);
}

/** Map an AIR tailcall `(attr ret-guard <kind>)` attribute to its AArch64 `rt_tail_guard` descriptor code (0..21), or nil. */
export function xaBeA64RetguardCode(attrs: unknown): unknown {
  const a = xaAirVGetAttr(attrs, "ret-guard");
  if ((a === null)) {
    return null;
  } else {
    const k = tail(a);
    if (al_equal(k, "any")) {
      return 0n;
    } else if (al_equal(k, "fix")) {
      return 1n;
    } else if (al_equal(k, "f64")) {
      return 2n;
    } else if ((al_equal(k, "string") || al_equal(k, "str"))) {
      return 3n;
    } else if ((al_equal(k, "symbol") || al_equal(k, "sym"))) {
      return 4n;
    } else if (al_equal(k, "pair")) {
      return 5n;
    } else if (al_equal(k, "list")) {
      return 6n;
    } else if (al_equal(k, "vec")) {
      return 7n;
    } else if (al_equal(k, "map")) {
      return 8n;
    } else if ((al_equal(k, "closure") || al_equal(k, "clo") || al_equal(k, "fn"))) {
      return 9n;
    } else if (al_equal(k, "slice")) {
      return 10n;
    } else if (al_equal(k, "pid")) {
      return 11n;
    } else if (al_equal(k, "i64-vec")) {
      return 12n;
    } else if (al_equal(k, "f64-vec")) {
      return 13n;
    } else if (al_equal(k, "f32-vec")) {
      return 14n;
    } else if (al_equal(k, "i32-vec")) {
      return 15n;
    } else if (al_equal(k, "u8-vec")) {
      return 16n;
    } else if (al_equal(k, "number")) {
      return 17n;
    } else if (al_equal(k, "bigint")) {
      return 18n;
    } else if (al_equal(k, "future")) {
      return 19n;
    } else if (al_equal(k, "raw-f64-struct")) {
      return 20n;
    } else if (al_equal(k, "raw-i64-struct")) {
      return 21n;
    } else if (al_equal(k, "ext-bytes")) {
      return 22n;
    } else if (al_equal(k, "mut-bytes")) {
      return 23n;
    } else {
      return null;
    }
  }
}

/**
 * Lower `tailcall.clo`: inline tag-4/arity check + true tail `br x16` (or `rt_tail_guard`) for matching closures,
 * falling back to GC-staged `rt_call_clo` + MV-forwarding or ret-guard epilogue for variadic or mismatched calls.
 */
export function xaBeA64EmitTailcallClo(args: unknown, attrs: unknown, airFn: unknown, ctx: unknown, st: unknown): unknown {
  const opClo = head(args);
  const cargs = tail(args);
  const argc = xaListLen(cargs);
  const fr = al_at(ctx, 4n);
  const locMap = al_at(ctx, 2n);
  const vmap = al_at(ctx, 3n);
  const dataMap = al_at(ctx, 1n);
  const valtbl = xaAirFnValtbl(airFn);
  const tg = xaBeA64RetguardCode(attrs);
  const lslowR = xaBeA64NewLbl(".Ltcslw_", st);
  const lslow = head(lslowR);
  const st1a = (() => {
    const __th_1 = tail(lslowR);
    const __th_2 = xaBeA64LoadOpGpr(opClo, 16n, locMap, vmap, fr, null, dataMap, __th_1);
    const __th_3 = xaBeA64Emit([sym("and-bm"), 17n, 16n, 0n, 2n], __th_2);
    const __th_4 = xaBeA64Emit([sym("cmp-i"), 17n, 4n], __th_3);
    const __th_5 = xaBeA64Emit([sym("bcond"), "ne", lslow], __th_4);
    return xaBeA64Emit([sym("ldur-x"), 17n, 16n, 12n], __th_5);
  })();
  const st1 = ((argc === 0n) ? xaBeA64Emit([sym("cbnz"), 17n, lslow], st1a) : ((argc <= 4095n) ? (() => {
    const __th_1 = st1a;
    const __th_2 = xaBeA64Emit([sym("cmp-i"), 17n, argc], __th_1);
    return xaBeA64Emit([sym("bcond"), "ne", lslow], __th_2);
  })() : (() => {
    const __th_1 = st1a;
    const __th_2 = xaBeA64EmitImm64(16n, argc, __th_1);
    const __th_3 = xaBeA64Emit([sym("cmp-r"), 17n, 16n], __th_2);
    return xaBeA64Emit([sym("bcond"), "ne", lslow], __th_3);
  })()));
  const cloPair = (
    al_eq(xaAirVOpTag(opClo), sym("var"))
      ? [cons("x9", xaBeA64RaLoc(locMap, xaAirRaVmapGet(vmap, xaAirVOpArg1(opClo))))]
      : null
  );
  const st2 = xaBeA64EmitFixedArgsSetup(cargs, cloPair, valtbl, locMap, vmap, fr, dataMap, st1);
  const st3 = (
    al_eq(xaAirVOpTag(opClo), sym("var"))
      ? st2
      : xaBeA64LoadOpGpr(opClo, 9n, locMap, vmap, fr, null, dataMap, st2)
  );
  const st4a = (() => {
    const __th_1 = st3;
    const __th_2 = xaBeA64EmitProfExit(fr, __th_1);
    return xaBeA64EmitEpilogue(fr, __th_2);
  })();
  const st4 = (
    (tg === null)
      ? (() => {
        const __th_1 = st4a;
        const __th_2 = xaBeA64Emit([sym("ldur-x"), 16n, 9n, 4n], __th_1);
        return xaBeA64Emit([sym("br"), 16n], __th_2);
      })()
      : (() => {
        const __th_1 = st4a;
        const __th_2 = xaBeA64Emit([sym("ldur-x"), 10n, 9n, 4n], __th_1);
        const __th_3 = xaBeA64Emit([sym("movz"), 11n, tg, 0n], __th_2);
        return xaBeA64Emit([sym("b"), "rt_tail_guard"], __th_3);
      })()
  );
  const st5 = (() => {
    const __th_1 = st4;
    const __th_2 = xaBeA64Emit([sym("lbl"), lslow], __th_1);
    const __th_3 = xaBeA64StageArgvLoop(cargs, 0n, argc, fr, locMap, vmap, dataMap, __th_2);
    const __th_4 = xaBeA64LoadOpGpr(opClo, 0n, locMap, vmap, fr, null, dataMap, __th_3);
    const __th_5 = xaBeA64EmitImm64(1n, argc, __th_4);
    const __th_6 = xaBeA64EmitArgvPtr(2n, argc, fr, __th_5);
    const __th_7 = xaBeA64Emit([sym("str-x"), 31n, 28n, 224n], __th_6);
    const __th_8 = xaBeA64Emit([sym("bl"), "rt_call_clo"], __th_7);
    return xaBeA64ScrubStageSlots(argc, fr, __th_8);
  })();
  if ((tg === null)) {
    return xaBeA64EmitMvFwdEpilogue(fr, st5);
  } else {
    const __th_1 = st5;
    const __th_2 = xaBeA64Emit([sym("movz"), 11n, tg, 0n], __th_1);
    const __th_3 = xaBeA64Emit([sym("bl"), "rt_tail_guard_chk"], __th_2);
    const __th_4 = xaBeA64EmitProfExit(fr, __th_3);
    const __th_5 = xaBeA64EmitEpilogue(fr, __th_4);
    return xaBeA64Emit([sym("ret")], __th_5);
  }
}

/** Lower a sparse `switch` terminator as a linear chain of `cmp` + `b.eq` arm checks. */
export function xaBeA64EmitSwitchArms(srcBid: unknown, opScrut: unknown, scrutValP: unknown, arms: unknown, defBref: unknown, nextBid: unknown, airFn: unknown, ctx: unknown, st: unknown): unknown {
  if ((arms === null)) {
    return xaBeA64EmitJumpToBref(srcBid, defBref, nextBid, airFn, ctx, st);
  } else {
    const arm = head(arms);
    const key = xaAirVOpArg1(arm);
    const bref = xaAirVOpArg2(arm);
    const bname = xaAirVOpArg1(bref);
    const dstBid = ((al_at(ctx, 7n)).get(bname) ?? null);
    const dstLbl = xaBeA64BlockLabel(al_at(ctx, 6n), dstBid);
    const fr = al_at(ctx, 4n);
    const locMap = al_at(ctx, 2n);
    const vmap = al_at(ctx, 3n);
    const dataMap = al_at(ctx, 1n);
    const keyOp = (stringp(key) ? [sym("imm-sym"), key] : [sym("imm-i"), key]);
    const sg = (
      al_eq(xaAirVOpTag(opScrut), sym("var"))
        ? xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opScrut), locMap, vmap, fr))
        : -1n
    );
    const movs = xaBeA64BrefEdgeMovs(bref, airFn, ctx);
    const hasEc = al_or(xaBeA64EdgeHasConstP(xaAirVOpArg2(bref)), () => pairp(movs));
    const stCmp = (((sg >= 0n) &&
      numberp(key) &&
      al_truthy((() => {
        const kval = (al_truthy(scrutValP) ? (al_truthy(xaBeA64FixnumFits(key)) ? (key * 8n) : null) : key);
        return (al_bool((!(kval === null))) && (al_bool((kval >= 0n)) && al_bool((kval <= 4095n))));
      })())) ? xaBeA64Emit([sym("cmp-i"), sg, (al_truthy(scrutValP) ? (key * 8n) : key)], st) : ((sg >= 0n) ? (() => {
      const __th_1 = st;
      const __th_2 = xaBeA64LoadConstReg(keyOp, 16n, scrutValP, dataMap, __th_1);
      return xaBeA64Emit([sym("cmp-r"), sg, 16n], __th_2);
    })() : (() => {
      const __th_1 = st;
      const __th_2 = xaBeA64LoadOpGpr(opScrut, 17n, locMap, vmap, fr, null, dataMap, __th_1);
      const __th_3 = xaBeA64LoadConstReg(keyOp, 16n, scrutValP, dataMap, __th_2);
      return xaBeA64Emit([sym("cmp-r"), 17n, 16n], __th_3);
    })()));
    if ((!al_truthy(hasEc))) {
      return xaBeA64EmitSwitchArms(srcBid, opScrut, scrutValP, tail(arms), defBref, nextBid, airFn, ctx, xaBeA64Emit([sym("bcond"), "eq", dstLbl], stCmp));
    } else {
      const lnxtR = xaBeA64NewLbl(".Lswn_", stCmp);
      const lnxt = head(lnxtR);
      const st2 = (() => {
        const __th_1 = tail(lnxtR);
        const __th_2 = xaBeA64Emit([sym("bcond"), "ne", lnxt], __th_1);
        const __th_3 = xaBeA64EmitEdgeCopiesMovs(movs, bref, airFn, ctx, __th_2);
        const __th_4 = xaBeA64Emit([sym("b"), dstLbl], __th_3);
        return xaBeA64Emit([sym("lbl"), lnxt], __th_4);
      })();
      return xaBeA64EmitSwitchArms(srcBid, opScrut, scrutValP, tail(arms), defBref, nextBid, airFn, ctx, st2);
    }
  }
}

/**
 * True when switch scrutinee `nm` is defined in block `bid` by `l.and` with a constant sign-safe mask in [0, span),
 * so the jump-table index is always in range and its bounds check is redundant.
 */
export function xaBeA64SwitchMaskedP(airFn: unknown, bid: unknown, nm: unknown, span: unknown): unknown {
  const insts = xaAirBlkInsts(xaAirVBlkAt(xaAirFnBlocks(airFn), bid));
  return xaBeA64SwitchMaskedLoop(insts, al_wrap((xaAirVNinsts(insts) - 1n)), nm, span);
}

/**
 * Scans a block backwards for the definition of `nm` (see xa-be-a64-switch-masked-p). Narrow results stay
 * sign-extended in their 64-bit register, so i8 masks must clear bit 7 (< 128); other integer types need < span.
 */
export function xaBeA64SwitchMaskedLoop(insts: unknown, i: unknown, nm: unknown, span: unknown): unknown {
  if ((i < 0n)) {
    return null;
  } else {
    const ins = xaAirVInstAt(insts, i);
    const dsts = xaAirInstDsts(ins);
    if ((pairp(dsts) && al_equal(xaAirVDstName(head(dsts)), nm))) {
      const args = xaAirInstArgs(ins);
      const a1 = ((pairp(args) && pairp(tail(args))) ? nth(1n, args) : null);
      const m = ((pairp(a1) && al_eq(xaAirVOpTag(a1), sym("imm-i"))) ? xaAirVOpArg1(a1) : null);
      const dty = al_str(xaAirVDstType(head(dsts)));
      const lim = ((al_equal(dty, "i64") || al_equal(dty, "i32") || al_equal(dty, "i16")) ? span : (al_equal(dty, "i8") ? ((span < 128n) ? span : 128n) : 0n));
      return (
        al_equal(al_str(xaAirInstOp(ins)), "l.and") &&
        (numberp(m) && (al_bool((m >= 0n)) && al_bool((m < lim))))
      );
    } else {
      return xaBeA64SwitchMaskedLoop(insts, al_wrap((i - 1n)), nm, span);
    }
  }
}

/** Assign direct block labels (when edge-copy-free) or trampoline labels for each distinct jump-table switch key. */
export function xaBeA64JtblPrepArms(srcBid: unknown, arms: unknown, kmap: unknown, tramps: unknown, airFn: unknown, ctx: unknown, st: unknown): unknown {
  if ((arms === null)) {
    return [kmap, reverse(tramps), st];
  } else {
    const arm = head(arms);
    const key = xaAirVOpArg1(arm);
    const bref0 = xaAirVOpArg2(arm);
    const bjoinM = al_at(ctx, 9n);
    const bref = ((bjoinM === null) ? bref0 : xaBeA64ResolveBref(bref0, bjoinM, 6n));
    if (kmap.has(key)) {
      return xaBeA64JtblPrepArms(srcBid, tail(arms), kmap, tramps, airFn, ctx, st);
    } else {
      const bname = xaAirVOpArg1(bref);
      const dstBid = ((al_at(ctx, 7n)).get(bname) ?? null);
      const dstLbl = xaBeA64BlockLabel(al_at(ctx, 6n), dstBid);
      const movs = xaBeA64BrefEdgeMovs(bref, airFn, ctx);
      const hasEc = al_or(xaBeA64EdgeHasConstP(xaAirVOpArg2(bref)), () => pairp(movs));
      const directLbl = (
        ((!al_truthy(hasEc)) && (al_len(ctx) > 11n) && (!(al_at(ctx, 11n) === null)))
          ? ((al_at(ctx, 11n)).get(dstBid) ?? null)
          : null
      );
      if ((!(directLbl === null))) {
        return xaBeA64JtblPrepArms(srcBid, tail(arms), mapPut(kmap, key, directLbl), tramps, airFn, ctx, st);
      } else {
        const lp = xaBeA64NewDataLbl("xjta_", st);
        const tlbl = head(lp);
        return xaBeA64JtblPrepArms(srcBid, tail(arms), mapPut(kmap, key, tlbl), cons([tlbl, bref, dstLbl], tramps), airFn, ctx, tail(lp));
      }
    }
  }
}

/** Emit contiguous 8-byte label address entries in `.data` for a dense switch jump table. */
export function xaBeA64EmitJtblData(cur: unknown, lim: unknown, kmap: unknown, defTarget: unknown, cm: unknown): unknown {
  if ((cur >= lim)) {
    return cm;
  } else {
    const hit = (kmap.get(cur) ?? null);
    return xaBeA64EmitJtblData((cur + 1n), lim, kmap, defTarget, xaCmodEmitData([47n, ((hit === null) ? defTarget : hit)], cm));
  }
}

/** Emit per-arm jump-table landing pads that run SSA edge copies before branching to the target block. */
export function xaBeA64EmitJtblTramps(srcBid: unknown, tramps: unknown, airFn: unknown, ctx: unknown, st: unknown): unknown {
  if ((tramps === null)) {
    return st;
  } else {
    const tr = head(tramps);
    const tlbl = nth(0n, tr);
    const bref = nth(1n, tr);
    const dstLbl = nth(2n, tr);
    const st1 = (() => {
      const __th_1 = st;
      const __th_2 = xaBeA64Emit([sym("lbl"), tlbl], __th_1);
      const __th_3 = xaBeA64EmitEdgeCopies(srcBid, bref, airFn, ctx, __th_2);
      return xaBeA64Emit([sym("b"), dstLbl], __th_3);
    })();
    return xaBeA64EmitJtblTramps(srcBid, tail(tramps), airFn, ctx, st1);
  }
}

/**
 * Lower a dense integer `switch` into an O(1) jump table (`adr-lbl`, `ldr-rx [x16, idx, lsl #3]`, `br x16`)
 * using direct register indexing, masked bounds elision, and zero-trampoline direct block labels where possible.
 */
export function xaBeA64EmitSwitchJtbl(srcBid: unknown, info: unknown, nextBid: unknown, airFn: unknown, ctx: unknown, st: unknown): unknown {
  const opScrut = nth(0n, info);
  const scrutValP = nth(1n, info);
  const mn = nth(2n, info);
  const span = nth(3n, info);
  const arms = nth(4n, info);
  const bjoinM = al_at(ctx, 9n);
  const defBref = ((bjoinM === null) ? nth(5n, info) : xaBeA64ResolveBref(nth(5n, info), bjoinM, 6n));
  const fr = al_at(ctx, 4n);
  const locMap = al_at(ctx, 2n);
  const vmap = al_at(ctx, 3n);
  const dataMap = al_at(ctx, 1n);
  const defBid = ((al_at(ctx, 7n)).get(xaAirVOpArg1(defBref)) ?? null);
  const defLocalLbl = xaBeA64BlockLabel(al_at(ctx, 6n), defBid);
  const defMovs = xaBeA64BrefEdgeMovs(defBref, airFn, ctx);
  const defHasEc = al_or(xaBeA64EdgeHasConstP(xaAirVOpArg2(defBref)), () => pairp(defMovs));
  const directDefLbl = (
    ((!al_truthy(defHasEc)) && (al_len(ctx) > 11n) && (!(al_at(ctx, 11n) === null)))
      ? ((al_at(ctx, 11n)).get(defBid) ?? null)
      : null
  );
  const dtR = ((!(directDefLbl === null)) ? cons(directDefLbl, st) : xaBeA64NewDataLbl("xjtd_", st));
  const defTarget = head(dtR);
  const defBrLbl = ((!(directDefLbl === null)) ? defLocalLbl : defTarget);
  const pr = xaBeA64JtblPrepArms(srcBid, arms, new Map(), null, airFn, ctx, tail(dtR));
  const kmap = nth(0n, pr);
  const tramps = nth(1n, pr);
  const st1 = nth(2n, pr);
  const jlp = xaBeA64NewDataLbl("xjtbl_", st1);
  const jtblLbl = head(jlp);
  const st2 = tail(jlp);
  const cm1 = (() => {
    const __th_1 = nth(2n, st2);
    const __th_2 = xaCmodEmitData([50n], __th_1);
    const __th_3 = xaCmodEmitData([0n, jtblLbl], __th_2);
    return xaBeA64EmitJtblData(mn, (mn + span), kmap, defTarget, __th_3);
  })();
  const st3 = [nth(0n, st2), nth(1n, st2), cm1];
  const sg = (
    al_eq(xaAirVOpTag(opScrut), sym("var"))
      ? xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opScrut), locMap, vmap, fr))
      : -1n
  );
  const st4 = (
    ((mn === 0n) &&
      (!al_truthy(scrutValP)) &&
      (sg >= 0n) &&
      (sg < 31n) &&
      (!(sg === 16n)) &&
      (!(sg === 17n)))
      ? (() => {
        const sChk = (
          al_truthy(xaBeA64SwitchMaskedP(airFn, srcBid, xaAirVOpArg1(opScrut), span))
            ? st3
            : (() => {
              const __th_1 = st3;
              const __th_2 = xaBeA64Emit([sym("cmp-i"), sg, span], __th_1);
              return xaBeA64Emit([sym("bcond"), "cs", defBrLbl], __th_2);
            })()
        );
        const __th_1 = sChk;
        const __th_2 = xaBeA64Emit([sym("adr-lbl"), 16n, jtblLbl], __th_1);
        const __th_3 = xaBeA64Emit([sym("ldr-rx"), 16n, 16n, sg, 1n], __th_2);
        return xaBeA64Emit([sym("br"), 16n], __th_3);
      })()
      : (() => {
        const sLd = xaBeA64LoadOpGpr(opScrut, 17n, locMap, vmap, fr, null, dataMap, st3);
        const sUn = (
          al_truthy(scrutValP)
            ? (() => {
              const __th_1 = sLd;
              const __th_2 = xaBeA64Emit([sym("tst-bm"), 17n, 0n, 2n], __th_1);
              const __th_3 = xaBeA64Emit([sym("bcond"), "ne", defBrLbl], __th_2);
              return xaBeA64Emit([sym("sbfm"), 17n, 17n, 3n, 63n], __th_3);
            })()
            : sLd
        );
        const sRb = (al_equal(mn, 0n) ? sUn : xaBeA64EmitAddOff(17n, 17n, (0n - mn), 16n, sUn));
        const __th_1 = sRb;
        const __th_2 = xaBeA64Emit([sym("cmp-i"), 17n, span], __th_1);
        const __th_3 = xaBeA64Emit([sym("bcond"), "cs", defBrLbl], __th_2);
        const __th_4 = xaBeA64Emit([sym("adr-lbl"), 16n, jtblLbl], __th_3);
        const __th_5 = xaBeA64Emit([sym("ldr-rx"), 16n, 16n, 17n, 1n], __th_4);
        return xaBeA64Emit([sym("br"), 16n], __th_5);
      })()
  );
  const st5 = xaBeA64EmitJtblTramps(srcBid, tramps, airFn, ctx, st4);
  if ((!(directDefLbl === null))) {
    return st5;
  } else {
    const __th_1 = st5;
    const __th_2 = xaBeA64Emit([sym("lbl"), defTarget], __th_1);
    return xaBeA64EmitJumpToBref(srcBid, defBref, nextBid, airFn, ctx, __th_2);
  }
}

/** Construct a `bcond`, `cbz`/`cbnz`, or `tbz`/`tbnz` branch instruction depending on `zreg`. */
export function xaBeA64MkCondBr(cc: unknown, zreg: unknown, lbl: unknown): unknown {
  if ((zreg === null)) {
    return [sym("bcond"), cc, lbl];
  } else if (pairp(zreg)) {
    return [(al_equal(cc, "eq") ? sym("tbz") : sym("tbnz")), head(zreg), tail(zreg), lbl];
  } else {
    return [(al_equal(cc, "eq") ? sym("cbz") : sym("cbnz")), zreg, lbl];
  }
}

/** Emit a conditional branch (`bcond`/`cbz`/`tbz`) with fallthrough optimization and minimal edge-copy blocks. */
export function xaBeA64EmitCondBrCore(cc: unknown, zreg: unknown, bid: unknown, tbref0: unknown, fbref0: unknown, nextBid: unknown, airFn: unknown, ctx: unknown, st: unknown): unknown {
  const blkLblMap = al_at(ctx, 6n);
  const bmap = al_at(ctx, 7n);
  const bjoinM = al_at(ctx, 9n);
  const tbref = ((bjoinM === null) ? tbref0 : xaBeA64ResolveBref(tbref0, bjoinM, 6n));
  const fbref = ((bjoinM === null) ? fbref0 : xaBeA64ResolveBref(fbref0, bjoinM, 6n));
  const tbid = (bmap.get(xaAirVOpArg1(tbref)) ?? null);
  const fbid = (bmap.get(xaAirVOpArg1(fbref)) ?? null);
  const tlbl = xaBeA64BlockLabel(blkLblMap, tbid);
  const flbl = xaBeA64BlockLabel(blkLblMap, fbid);
  const tmovs = xaBeA64BrefEdgeMovs(tbref, airFn, ctx);
  const fmovs = xaBeA64BrefEdgeMovs(fbref, airFn, ctx);
  const tecP = al_or(xaBeA64EdgeHasConstP(xaAirVOpArg2(tbref)), () => pairp(tmovs));
  const fecP = al_or(xaBeA64EdgeHasConstP(xaAirVOpArg2(fbref)), () => pairp(fmovs));
  const invCc = xaBeA64InvertCc(cc);
  if (((!al_truthy(tecP)) && (!al_truthy(fecP)))) {
    if (((!(nextBid === null)) && (fbid === nextBid))) {
      return xaBeA64Emit(xaBeA64MkCondBr(cc, zreg, tlbl), st);
    } else if (((!(nextBid === null)) && (tbid === nextBid))) {
      return xaBeA64Emit(xaBeA64MkCondBr(invCc, zreg, flbl), st);
    } else {
      const __th_1 = st;
      const __th_2 = xaBeA64Emit(xaBeA64MkCondBr(cc, zreg, tlbl), __th_1);
      return xaBeA64Emit([sym("b"), flbl], __th_2);
    }
  } else if ((al_truthy(tecP) && (!al_truthy(fecP)))) {
    const st1 = (() => {
      const __th_1 = st;
      const __th_2 = xaBeA64Emit(xaBeA64MkCondBr(invCc, zreg, flbl), __th_1);
      return xaBeA64EmitEdgeCopiesMovs(tmovs, tbref, airFn, ctx, __th_2);
    })();
    if (((!(nextBid === null)) && (tbid === nextBid))) {
      return st1;
    } else {
      return xaBeA64Emit([sym("b"), tlbl], st1);
    }
  } else if (((!al_truthy(tecP)) && al_truthy(fecP))) {
    const st1 = (() => {
      const __th_1 = st;
      const __th_2 = xaBeA64Emit(xaBeA64MkCondBr(cc, zreg, tlbl), __th_1);
      return xaBeA64EmitEdgeCopiesMovs(fmovs, fbref, airFn, ctx, __th_2);
    })();
    if (((!(nextBid === null)) && (fbid === nextBid))) {
      return st1;
    } else {
      return xaBeA64Emit([sym("b"), flbl], st1);
    }
  } else {
    const lfR = xaBeA64NewLbl(".Lbrf_", st);
    const lf = head(lfR);
    const st1 = (() => {
      const __th_1 = tail(lfR);
      const __th_2 = xaBeA64Emit(xaBeA64MkCondBr(invCc, zreg, lf), __th_1);
      const __th_3 = xaBeA64EmitEdgeCopiesMovs(tmovs, tbref, airFn, ctx, __th_2);
      const __th_4 = xaBeA64Emit([sym("b"), tlbl], __th_3);
      const __th_5 = xaBeA64Emit([sym("lbl"), lf], __th_4);
      return xaBeA64EmitEdgeCopiesMovs(fmovs, fbref, airFn, ctx, __th_5);
    })();
    if (((!(nextBid === null)) && (fbid === nextBid))) {
      return st1;
    } else {
      return xaBeA64Emit([sym("b"), flbl], st1);
    }
  }
}

/** Emit a flag-based conditional branch (`bcond`) with edge copies and fallthrough handling. */
export function xaBeA64EmitCcBr(cc: unknown, bid: unknown, tbref: unknown, fbref: unknown, nextBid: unknown, airFn: unknown, ctx: unknown, st: unknown): unknown {
  return xaBeA64EmitCondBrCore(cc, null, bid, tbref, fbref, nextBid, airFn, ctx, st);
}

/** Emit a zero-test (`cbz`/`cbnz`) or bit-test (`tbz`/`tbnz`) conditional branch with edge copies. */
export function xaBeA64EmitZBr(cc: unknown, zreg: unknown, bid: unknown, tbref: unknown, fbref: unknown, nextBid: unknown, airFn: unknown, ctx: unknown, st: unknown): unknown {
  return xaBeA64EmitCondBrCore(cc, zreg, bid, tbref, fbref, nextBid, airFn, ctx, st);
}

/** Emit the 2-branch NZCV sequence required for compound AArch64 float predicates (`ueq`, `one`) after `fcmp-d`. */
export function xaBeA64EmitFcmp2Br(pred: unknown, bid: unknown, tbref0: unknown, fbref0: unknown, nextBid: unknown, airFn: unknown, ctx: unknown, st: unknown): unknown {
  const blkLblMap = al_at(ctx, 6n);
  const bmap = al_at(ctx, 7n);
  const bjoinM = al_at(ctx, 9n);
  const tbref = ((bjoinM === null) ? tbref0 : xaBeA64ResolveBref(tbref0, bjoinM, 6n));
  const fbref = ((bjoinM === null) ? fbref0 : xaBeA64ResolveBref(fbref0, bjoinM, 6n));
  const tbid = (bmap.get(xaAirVOpArg1(tbref)) ?? null);
  const fbid = (bmap.get(xaAirVOpArg1(fbref)) ?? null);
  const tlbl = xaBeA64BlockLabel(blkLblMap, tbid);
  const flbl = xaBeA64BlockLabel(blkLblMap, fbid);
  const tmovs = xaBeA64BrefEdgeMovs(tbref, airFn, ctx);
  const fmovs = xaBeA64BrefEdgeMovs(fbref, airFn, ctx);
  const tecP = al_or(xaBeA64EdgeHasConstP(xaAirVOpArg2(tbref)), () => pairp(tmovs));
  const fecP = al_or(xaBeA64EdgeHasConstP(xaAirVOpArg2(fbref)), () => pairp(fmovs));
  const trR = (al_truthy(tecP) ? xaBeA64NewLbl(".Lft_", st) : cons(tlbl, st));
  const tEdge = head(trR);
  const frR = (al_truthy(fecP) ? xaBeA64NewLbl(".Lff_", tail(trR)) : cons(flbl, tail(trR)));
  const fEdge = head(frR);
  const s0 = tail(frR);
  const s1 = (
    al_equal(pred, "ueq")
      ? (() => {
        const __th_1 = s0;
        const __th_2 = xaBeA64Emit([sym("bcond"), "eq", tEdge], __th_1);
        const __th_3 = xaBeA64Emit([sym("bcond"), "vs", tEdge], __th_2);
        return xaBeA64Emit([sym("b"), fEdge], __th_3);
      })()
      : (() => {
        const __th_1 = s0;
        const __th_2 = xaBeA64Emit([sym("bcond"), "mi", tEdge], __th_1);
        const __th_3 = xaBeA64Emit([sym("bcond"), "gt", tEdge], __th_2);
        return xaBeA64Emit([sym("b"), fEdge], __th_3);
      })()
  );
  const s2 = (
    al_truthy(tecP)
      ? (() => {
        const st1 = (() => {
          const __th_1 = s1;
          const __th_2 = xaBeA64Emit([sym("lbl"), tEdge], __th_1);
          return xaBeA64EmitEdgeCopiesMovs(tmovs, tbref, airFn, ctx, __th_2);
        })();
        if (((!(nextBid === null)) && (tbid === nextBid) && (!al_truthy(fecP)))) {
          return st1;
        } else {
          return xaBeA64Emit([sym("b"), tlbl], st1);
        }
      })()
      : s1
  );
  if (al_truthy(fecP)) {
    const st2 = (() => {
      const __th_1 = s2;
      const __th_2 = xaBeA64Emit([sym("lbl"), fEdge], __th_1);
      return xaBeA64EmitEdgeCopiesMovs(fmovs, fbref, airFn, ctx, __th_2);
    })();
    if (((!(nextBid === null)) && (fbid === nextBid))) {
      return st2;
    } else {
      return xaBeA64Emit([sym("b"), flbl], st2);
    }
  } else {
    return s2;
  }
}

/** Count vreg uses inside a `blk-ref` or `sw-arm` argument list without worklist consing. */
// local
function xaBeA64CountBargs(ops: unknown, m: unknown): unknown {
  if ((ops === null)) {
    return m;
  } else {
    const op = head(ops);
    if (al_eq(xaAirVOpTag(op), sym("var"))) {
      const vn = xaAirVOpArg1(op);
      const cnt = (m.get(vn) ?? null);
      return xaBeA64CountBargs(tail(ops), mapPut(m, vn, ((cnt === null) ? 1n : al_wrap((cnt + 1n)))));
    } else {
      return xaBeA64CountBargs(tail(ops), m);
    }
  }
}

/** Direct traversal counting vreg uses across operands, block refs, and switch arms. */
export function xaBeA64CountOpsWl(wl: unknown, m: unknown): unknown {
  if ((wl === null)) {
    return m;
  } else {
    const op = head(wl);
    const rest = tail(wl);
    const tag = xaAirVOpTag(op);
    if (al_eq(tag, sym("var"))) {
      const vn = xaAirVOpArg1(op);
      const cnt = (m.get(vn) ?? null);
      return xaBeA64CountOpsWl(rest, mapPut(m, vn, ((cnt === null) ? 1n : al_wrap((cnt + 1n)))));
    } else if (al_eq(tag, sym("blk-ref"))) {
      return xaBeA64CountOpsWl(rest, xaBeA64CountBargs(xaAirVOpArg2(op), m));
    } else if (al_eq(tag, sym("sw-arm"))) {
      return xaBeA64CountOpsWl(rest, xaBeA64CountBargs(xaAirVOpArg2(xaAirVOpArg2(op)), m));
    } else {
      return xaBeA64CountOpsWl(rest, m);
    }
  }
}

/** Accumulate vreg use counts across all instructions in a block. */
export function xaBeA64CountInstsUses(insts: unknown, i: unknown, n: unknown, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const ins = xaAirVInstAt(insts, i);
    return xaBeA64CountInstsUses(insts, al_wrap((i + 1n)), n, xaBeA64CountOpsWl(xaAirInstArgs(ins), m));
  }
}

/** Compute per-vreg use counts across a function to enable `tbz`/`tst`/`cbz`/compare+branch fusion. */
export function xaBeA64CountFnUsesBlks(blks: unknown, i: unknown, n: unknown, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const blk = xaAirVBlkAt(blks, i);
    const insts = xaAirBlkInsts(blk);
    const m1 = xaBeA64CountInstsUses(insts, 0n, xaAirVNinsts(insts), m);
    const tm = xaAirBlkTerm(blk);
    const m2 = ((tm === null) ? m1 : xaBeA64CountOpsWl(xaAirTermArgs(tm), m1));
    return xaBeA64CountFnUsesBlks(blks, al_wrap((i + 1n)), n, m2);
  }
}

/** Find the bit index `k` of a power-of-two unsigned integer, or nil if not a single set bit. */
export function xaBeA64Pow2BitLoop(u: unknown, k: unknown): unknown {
  if ((k >= 64n)) {
    return null;
  } else if (al_equal(u, 1n)) {
    return k;
  } else if ((al_mod(u, 2n) === 1n)) {
    return null;
  } else {
    return xaBeA64Pow2BitLoop(al_div(u, 2n), al_wrap((k + 1n)));
  }
}

/** Return the bit position `0..63` if an integer constant is a single power of two (eligible for `tbz`/`tbnz`), else nil. */
export function xaBeA64Pow2Bit(val: unknown): unknown {
  if (((!numberp(val)) || f64p(val))) {
    return null;
  } else {
    const u = al_mod(val, 18446744073709551616n);
    if ((u <= 0n)) {
      return null;
    } else {
      return xaBeA64Pow2BitLoop(u, 0n);
    }
  }
}

/** Map an AIR integer type (`i8`/`i16`/`i32`/`i64`) to its bit width for masking and bit-test fusion guards. */
export function xaBeA64TypeBitWidth(ty: unknown): unknown {
  const s = al_str(ty);
  if (al_equal(s, "i8")) {
    return 8n;
  } else if (al_equal(s, "i16")) {
    return 16n;
  } else if (al_equal(s, "i32")) {
    return 32n;
  } else {
    return 64n;
  }
}

/** Pattern-match `m = l.and x, (1<<k); c = l.eq/ne m, (0|1<<k); br c` for 3-op fusion into a single `tbz`/`tbnz`. */
export function xaBeA64BrefVarCountLoop(cname: unknown, ops: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return acc;
  } else {
    const op = head(ops);
    return xaBeA64BrefVarCountLoop(cname, tail(ops), (
      (al_eq(xaAirVOpTag(op), sym("var")) && al_equal(xaAirVOpArg1(op), cname))
        ? al_wrap((acc + 1n))
        : acc
    ));
  }
}

/** Check that substituting an integer constant for `cname` in edge arguments never feeds a `val`-typed block parameter. */
export function xaBeA64BrefSubstSafeLoop(cname: unknown, bparams: unknown, ops: unknown): unknown {
  if (((bparams === null) || (ops === null))) {
    return true;
  } else if ((al_eq(xaAirVOpTag(head(ops)), sym("var")) &&
    al_equal(xaAirVOpArg1(head(ops)), cname) &&
    al_truthy(xaAirVTypeIsP(xaAirVParamType(head(bparams)), "val")))) {
    return null;
  } else {
    return xaBeA64BrefSubstSafeLoop(cname, tail(bparams), tail(ops));
  }
}

/** Check whether replacing condition variable `cname` with a boolean immediate in `bref` is type-safe for its target block. */
export function xaBeA64BrefSubstSafeP(cname: unknown, bref: unknown, airFn: unknown, bmap: unknown): unknown {
  const bname = xaAirVOpArg1(bref);
  const bargs = xaAirVOpArg2(bref);
  if ((bargs === null)) {
    return true;
  } else {
    const dstBid = (bmap.get(bname) ?? null);
    const dblk = xaAirVBlkAt(xaAirFnBlocks(airFn), dstBid);
    return xaBeA64BrefSubstSafeLoop(cname, xaAirBlkParams(dblk), bargs);
  }
}

/** Replace every variable reference to `cname` in an edge argument list with `(imm-i imm-val)`. */
export function xaBeA64BrefSubstArgs(cname: unknown, immVal: unknown, ops: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return reverse(acc);
  } else {
    const op = head(ops);
    return xaBeA64BrefSubstArgs(cname, immVal, tail(ops), cons(
      (
        (al_eq(xaAirVOpTag(op), sym("var")) && al_equal(xaAirVOpArg1(op), cname))
          ? [sym("imm-i"), immVal]
          : op
      ),
      acc
    ));
  }
}

/** Check whether `cname` appears anywhere in a block reference's argument list without allocating. */
// local
function xaBeA64BrefHasVarP(cname: unknown, ops: unknown): unknown {
  if ((ops === null)) {
    return null;
  } else if ((al_eq(xaAirVOpTag(head(ops)), sym("var")) && al_equal(xaAirVOpArg1(head(ops)), cname))) {
    return true;
  } else {
    return xaBeA64BrefHasVarP(cname, tail(ops));
  }
}

/** Substitute known branch condition value `imm-val` for `cname` inside a block reference's arguments. */
export function xaBeA64BrefSubst(cname: unknown, immVal: unknown, bref: unknown): unknown {
  const bargs = xaAirVOpArg2(bref);
  if (((bargs === null) || (!(al_truthy(xaBeA64BrefHasVarP(cname, bargs)))))) {
    return bref;
  } else {
    return [sym("blk-ref"), xaAirVOpArg1(bref), xaBeA64BrefSubstArgs(cname, immVal, bargs, null)];
  }
}

/** Verify that condition variable `cname` is consumed only by this `br` (plus type-safe edge-arg uses that can be substituted). */
export function xaBeA64BrCondOnlyInTermP(cname: unknown, targs: unknown, useCntM: unknown, airFn: unknown, bmap: unknown, fromBjoinP: unknown): unknown {
  const uc = xaBeA64UseCntGet(useCntM, cname);
  const tbref = nth(1n, targs);
  const fbref = nth(2n, targs);
  const nt = (al_truthy(fromBjoinP) ? 0n : xaBeA64BrefVarCountLoop(cname, xaAirVOpArg2(tbref), 0n));
  const nf = (al_truthy(fromBjoinP) ? 0n : xaBeA64BrefVarCountLoop(cname, xaAirVOpArg2(fbref), 0n));
  const ne = al_wrap((nt + nf));
  return (
    (!(uc === null))
      ? (
        (uc === al_wrap((1n + ne)))
          ? (
            (ne === 0n)
              ? true
              : (
                (!(airFn === null))
                  ? (
                    al_truthy(xaBeA64BrefSubstSafeP(cname, tbref, airFn, bmap))
                      ? xaBeA64BrefSubstSafeP(cname, fbref, airFn, bmap)
                      : null
                  )
                  : null
              )
          )
          : null
      )
      : null
  );
}

/** Pattern-match `l.and x, (1 << bit)` + `l.eq`/`l.ne 0|mask` + `br` for fusion into AArch64 `tbz`/`tbnz`, or nil. */
export function xaBeA64MatchTbzBrEx(insts: unknown, ni: unknown, term: unknown, useCntM: unknown, airFn: unknown, bmap: unknown, fromBjoinP: unknown): unknown {
  if (((ni < 2n) || (term === null) || (!(al_equal(xaBeA64OpStr(xaAirTermOp(term)), "br"))))) {
    return null;
  } else {
    const targs = xaAirTermArgs(term);
    if (((targs === null) || (!(al_eq(xaAirVOpTag(head(targs)), sym("var")))))) {
      return null;
    } else {
      const cname = xaAirVOpArg1(head(targs));
      const lastIns = xaAirVInstAt(insts, al_wrap((ni - 1n)));
      const lop = xaBeA64OpStr(xaAirInstOp(lastIns));
      const ldsts = xaAirInstDsts(lastIns);
      if (((!(al_equal(lop, "l.eq") || al_equal(lop, "l.ne"))) ||
        (!pairp(ldsts)) ||
        (!(tail(ldsts) === null)) ||
        (!(al_equal(xaAirVDstName(head(ldsts)), cname))) ||
        (!(al_truthy(xaBeA64BrCondOnlyInTermP(cname, targs, useCntM, airFn, bmap, fromBjoinP)))))) {
        return null;
      } else {
        const prevIns = xaAirVInstAt(insts, al_wrap((ni - 2n)));
        const pop = xaBeA64OpStr(xaAirInstOp(prevIns));
        const pdsts = xaAirInstDsts(prevIns);
        if (((!(al_equal(pop, "l.and"))) || (!pairp(pdsts)) || (!(tail(pdsts) === null)))) {
          return null;
        } else {
          const mname = xaAirVDstName(head(pdsts));
          const muc = xaBeA64UseCntGet(useCntM, mname);
          const largs = xaAirInstArgs(lastIns);
          const la0 = nth(0n, largs);
          const la1 = nth(1n, largs);
          const cmpVal = ((al_eq(xaAirVOpTag(la0), sym("var")) &&
            al_equal(xaAirVOpArg1(la0), mname) &&
            al_eq(xaAirVOpTag(la1), sym("imm-i"))) ? xaAirVOpArg1(la1) : ((al_eq(xaAirVOpTag(la1), sym("var")) &&
            al_equal(xaAirVOpArg1(la1), mname) &&
            al_eq(xaAirVOpTag(la0), sym("imm-i"))) ? xaAirVOpArg1(la0) : null));
          if (((muc === null) || (!(muc === 1n)) || (cmpVal === null) || (!numberp(cmpVal)) || f64p(cmpVal))) {
            return null;
          } else {
            const pargs = xaAirInstArgs(prevIns);
            const pa0 = nth(0n, pargs);
            const pa1 = nth(1n, pargs);
            const b0 = (al_eq(xaAirVOpTag(pa1), sym("imm-i")) ? xaBeA64Pow2Bit(xaAirVOpArg1(pa1)) : null);
            const b1 = (
              ((b0 === null) && al_eq(xaAirVOpTag(pa0), sym("imm-i")))
                ? xaBeA64Pow2Bit(xaAirVOpArg1(pa0))
                : null
            );
            const bit = ((!(b0 === null)) ? b0 : b1);
            const maskVal = ((!(b0 === null)) ? xaAirVOpArg1(pa1) : ((!(b1 === null)) ? xaAirVOpArg1(pa0) : null));
            const srcOp = ((!(b0 === null)) ? pa0 : pa1);
            const bw = xaBeA64TypeBitWidth(xaAirVDstType(head(pdsts)));
            if (((bit === null) || (bit >= bw))) {
              return null;
            } else {
              const wmod = (() => {
                switch (bw) {
                  case 8n:
                  {
                    return 256n;
                  }
                  case 16n:
                  {
                    return 65536n;
                  }
                  case 32n:
                  {
                    return 4294967296n;
                  }
                  default:
                  {
                    return 18446744073709551616n;
                  }
                }
              })();
              const ucmp = al_mod(cmpVal, wmod);
              const umsk = al_mod(maskVal, wmod);
              if (al_equal(ucmp, 0n)) {
                return [(al_equal(lop, "l.eq") ? "eq" : "ne"), srcOp, bit];
              } else if (al_equal(ucmp, umsk)) {
                return [(al_equal(lop, "l.eq") ? "ne" : "eq"), srcOp, bit];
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

/** Match a `tbz`/`tbnz`-fusible bit test and branch without edge-argument substitution context. */
export function xaBeA64MatchTbzBr(insts: unknown, ni: unknown, term: unknown, useCntM: unknown): unknown {
  return xaBeA64MatchTbzBrEx(insts, ni, term, useCntM, null, null, null);
}

/** Lower a matched single-bit mask+compare+branch directly into `tbz`/`tbnz`. */
export function xaBeA64LowerTbzBr(cc: unknown, srcOp: unknown, bit: unknown, bid: unknown, term: unknown, nextBid: unknown, airFn: unknown, ctx: unknown, st: unknown): unknown {
  const targs = xaAirTermArgs(term);
  const cname = xaAirVOpArg1(head(targs));
  const tbref = xaBeA64BrefSubst(cname, 1n, nth(1n, targs));
  const fbref = xaBeA64BrefSubst(cname, 0n, nth(2n, targs));
  const dataMap = al_at(ctx, 1n);
  const locMap = al_at(ctx, 2n);
  const vmap = al_at(ctx, 3n);
  const fr = al_at(ctx, 4n);
  const sg = (
    al_eq(xaAirVOpTag(srcOp), sym("var"))
      ? xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(srcOp), locMap, vmap, fr))
      : -1n
  );
  const treg = ((sg >= 0n) ? sg : 16n);
  const st1 = ((sg >= 0n) ? st : xaBeA64LoadOpGpr(srcOp, 16n, locMap, vmap, fr, null, dataMap, st));
  return xaBeA64EmitZBr(cc, cons(treg, bit), bid, tbref, fbref, nextBid, airFn, ctx, st1);
}

/** Pattern-match `m = l.and x, mask; c = l.eq/ne m, 0; br c` for fusion into `tst-bm`/`tst-r` + `bcond`. */
export function xaBeA64MatchTstBrEx(insts: unknown, ni: unknown, term: unknown, useCntM: unknown, ctx: unknown, airFn: unknown, fromBjoinP: unknown): unknown {
  if (((ni < 2n) || (term === null) || (!(al_equal(xaBeA64OpStr(xaAirTermOp(term)), "br"))))) {
    return null;
  } else {
    const targs = xaAirTermArgs(term);
    if (((targs === null) || (!(al_eq(xaAirVOpTag(head(targs)), sym("var")))))) {
      return null;
    } else {
      const cname = xaAirVOpArg1(head(targs));
      const lastIns = xaAirVInstAt(insts, al_wrap((ni - 1n)));
      const lop = xaBeA64OpStr(xaAirInstOp(lastIns));
      const ldsts = xaAirInstDsts(lastIns);
      if (((!(al_equal(lop, "l.eq") || al_equal(lop, "l.ne"))) ||
        (!pairp(ldsts)) ||
        (!(tail(ldsts) === null)) ||
        (!(al_equal(xaAirVDstName(head(ldsts)), cname))) ||
        (!(al_truthy(xaBeA64BrCondOnlyInTermP(cname, targs, useCntM, airFn, al_at(ctx, 7n), fromBjoinP)))))) {
        return null;
      } else {
        const prevIns = xaAirVInstAt(insts, al_wrap((ni - 2n)));
        const pop = xaBeA64OpStr(xaAirInstOp(prevIns));
        const pdsts = xaAirInstDsts(prevIns);
        if (((!(al_equal(pop, "l.and"))) || (!pairp(pdsts)) || (!(tail(pdsts) === null)))) {
          return null;
        } else {
          const mname = xaAirVDstName(head(pdsts));
          const muc = xaBeA64UseCntGet(useCntM, mname);
          const largs = xaAirInstArgs(lastIns);
          const la0 = nth(0n, largs);
          const la1 = nth(1n, largs);
          const zP = (
            (
              al_eq(xaAirVOpTag(la0), sym("var")) &&
              (
                al_equal(xaAirVOpArg1(la0), mname) &&
                (al_eq(xaAirVOpTag(la1), sym("imm-i")) && al_equal(xaAirVOpArg1(la1), 0n))
              )
            ) ||
            (
              al_eq(xaAirVOpTag(la1), sym("var")) &&
              (
                al_equal(xaAirVOpArg1(la1), mname) &&
                (al_eq(xaAirVOpTag(la0), sym("imm-i")) && al_equal(xaAirVOpArg1(la0), 0n))
              )
            )
          );
          if (((muc === null) || (!(muc === 1n)) || (!al_truthy(zP)))) {
            return null;
          } else {
            const pargs = xaAirInstArgs(prevIns);
            const pa0 = nth(0n, pargs);
            const pa1 = nth(1n, pargs);
            const cc = (al_equal(lop, "l.eq") ? "eq" : "ne");
            const bw = xaBeA64TypeBitWidth(xaAirVDstType(head(pdsts)));
            const wmod = (() => {
              switch (bw) {
                case 8n:
                {
                  return 256n;
                }
                case 16n:
                {
                  return 65536n;
                }
                case 32n:
                {
                  return 4294967296n;
                }
                default:
                {
                  return 18446744073709551616n;
                }
              }
            })();
            const i1P = (
              al_eq(xaAirVOpTag(pa1), sym("imm-i")) &&
              (numberp(xaAirVOpArg1(pa1)) && al_bool((!f64p(xaAirVOpArg1(pa1)))))
            );
            const i0P = (
              al_bool((!al_truthy(i1P))) &&
              (
                al_eq(xaAirVOpTag(pa0), sym("imm-i")) &&
                (numberp(xaAirVOpArg1(pa0)) && al_bool((!f64p(xaAirVOpArg1(pa0)))))
              )
            );
            const srcOp = (al_truthy(i1P) ? pa0 : (al_truthy(i0P) ? pa1 : null));
            const rawMask = (al_truthy(i1P) ? xaAirVOpArg1(pa1) : (al_truthy(i0P) ? xaAirVOpArg1(pa0) : null));
            const umsk = ((rawMask === null) ? null : al_mod(rawMask, wmod));
            const bm = (((umsk === null) || al_equal(umsk, 0n)) ? null : xaBeA64EncodeBitmask(umsk));
            if ((!(bm === null))) {
              return [sym("bm"), cc, srcOp, bm];
            } else if ((bw === 64n)) {
              const locMap = al_at(ctx, 2n);
              const vmap = al_at(ctx, 3n);
              const fr = al_at(ctx, 4n);
              const g0 = (
                al_eq(xaAirVOpTag(pa0), sym("var"))
                  ? xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(pa0), locMap, vmap, fr))
                  : -1n
              );
              const g1 = (
                al_eq(xaAirVOpTag(pa1), sym("var"))
                  ? xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(pa1), locMap, vmap, fr))
                  : -1n
              );
              if (((g0 >= 0n) || (g1 >= 0n) || al_truthy(i0P) || al_truthy(i1P))) {
                return [sym("rr"), cc, pa0, pa1, g0, g1];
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

/** Match a `tst-bm`/`tst-r`-fusible mask test and branch without edge-argument substitution context. */
export function xaBeA64MatchTstBr(insts: unknown, ni: unknown, term: unknown, useCntM: unknown, ctx: unknown): unknown {
  return xaBeA64MatchTstBrEx(insts, ni, term, useCntM, ctx, null, null);
}

/** Lower a matched bitmask-test+branch into `tst-bm`/`tst-bm0`/`tst-r` followed by conditional branch. */
export function xaBeA64LowerTstBr(m: unknown, bid: unknown, term: unknown, nextBid: unknown, airFn: unknown, ctx: unknown, st: unknown): unknown {
  const kind = nth(0n, m);
  const cc = nth(1n, m);
  const targs = xaAirTermArgs(term);
  const cname = xaAirVOpArg1(head(targs));
  const tbref = xaBeA64BrefSubst(cname, 1n, nth(1n, targs));
  const fbref = xaBeA64BrefSubst(cname, 0n, nth(2n, targs));
  const dataMap = al_at(ctx, 1n);
  const locMap = al_at(ctx, 2n);
  const vmap = al_at(ctx, 3n);
  const fr = al_at(ctx, 4n);
  if (al_eq(kind, sym("bm"))) {
    const srcOp = nth(2n, m);
    const bm = nth(3n, m);
    const sg = (
      al_eq(xaAirVOpTag(srcOp), sym("var"))
        ? xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(srcOp), locMap, vmap, fr))
        : -1n
    );
    const r0 = ((sg >= 0n) ? sg : 16n);
    const st1 = ((sg >= 0n) ? st : xaBeA64LoadOpGpr(srcOp, 16n, locMap, vmap, fr, null, dataMap, st));
    const top = ((nth(0n, bm) === 1n) ? sym("tst-bm") : sym("tst-bm0"));
    const st2 = xaBeA64Emit([top, r0, nth(1n, bm), nth(2n, bm)], st1);
    return xaBeA64EmitCcBr(cc, bid, tbref, fbref, nextBid, airFn, ctx, st2);
  } else {
    const pa0 = nth(2n, m);
    const pa1 = nth(3n, m);
    const g0 = nth(4n, m);
    const g1 = nth(5n, m);
    if ((g0 >= 0n)) {
      const r1 = ((g1 >= 0n) ? g1 : 17n);
      const __th_1 = ((g1 >= 0n) ? st : xaBeA64LoadOpGpr(pa1, 17n, locMap, vmap, fr, null, dataMap, st));
      const __th_2 = xaBeA64Emit([sym("tst-r"), g0, r1], __th_1);
      return xaBeA64EmitCcBr(cc, bid, tbref, fbref, nextBid, airFn, ctx, __th_2);
    } else if ((g1 >= 0n)) {
      const __th_1 = st;
      const __th_2 = xaBeA64LoadOpGpr(pa0, 16n, locMap, vmap, fr, null, dataMap, __th_1);
      const __th_3 = xaBeA64Emit([sym("tst-r"), 16n, g1], __th_2);
      return xaBeA64EmitCcBr(cc, bid, tbref, fbref, nextBid, airFn, ctx, __th_3);
    } else if (al_eq(xaAirVOpTag(pa1), sym("imm-i"))) {
      const __th_1 = st;
      const __th_2 = xaBeA64LoadOpGpr(pa0, 16n, locMap, vmap, fr, null, dataMap, __th_1);
      const __th_3 = xaBeA64LoadOpGpr(pa1, 17n, locMap, vmap, fr, null, dataMap, __th_2);
      const __th_4 = xaBeA64Emit([sym("tst-r"), 16n, 17n], __th_3);
      return xaBeA64EmitCcBr(cc, bid, tbref, fbref, nextBid, airFn, ctx, __th_4);
    } else {
      const __th_1 = st;
      const __th_2 = xaBeA64LoadOpGpr(pa1, 16n, locMap, vmap, fr, null, dataMap, __th_1);
      const __th_3 = xaBeA64LoadOpGpr(pa0, 17n, locMap, vmap, fr, null, dataMap, __th_2);
      const __th_4 = xaBeA64Emit([sym("tst-r"), 16n, 17n], __th_3);
      return xaBeA64EmitCcBr(cc, bid, tbref, fbref, nextBid, airFn, ctx, __th_4);
    }
  }
}

/** Check if a block's `br` consumes a single-use flag from the immediately preceding cmp/fcmp/ovf instruction. */
export function xaBeA64FusibleBrPEx(insts: unknown, ni: unknown, term: unknown, useCntM: unknown, airFn: unknown, bmap: unknown, fromBjoinP: unknown): unknown {
  if (((ni <= 0n) || (term === null) || (!(al_equal(xaBeA64OpStr(xaAirTermOp(term)), "br"))))) {
    return null;
  } else {
    const targs = xaAirTermArgs(term);
    if (((targs === null) || (!(al_eq(xaAirVOpTag(head(targs)), sym("var")))))) {
      return null;
    } else {
      const cname = xaAirVOpArg1(head(targs));
      const lastIns = xaAirVInstAt(insts, al_wrap((ni - 1n)));
      const lop = xaBeA64OpStr(xaAirInstOp(lastIns));
      const ldsts = xaAirInstDsts(lastIns);
      if ((al_truthy(xaBeA64CmpOpP(lop)) || al_equal(lop, "l.fcmp"))) {
        return (
          pairp(ldsts)
            ? (
              (tail(ldsts) === null)
                ? (
                  al_equal(xaAirVDstName(head(ldsts)), cname)
                    ? xaBeA64BrCondOnlyInTermP(cname, targs, useCntM, airFn, bmap, fromBjoinP)
                    : null
                )
                : null
            )
            : null
        );
      } else if ((al_equal(lop, "l.add.ovf") ||
        al_equal(lop, "l.sub.ovf") ||
        al_equal(lop, "l.mul.ovf") ||
        al_equal(lop, "l.add.c") ||
        al_equal(lop, "l.sub.c"))) {
        return (
          pairp(ldsts)
            ? (
              pairp(tail(ldsts))
                ? (
                  al_equal(xaAirVDstName(nth(1n, ldsts)), cname)
                    ? xaBeA64BrCondOnlyInTermP(cname, targs, useCntM, airFn, bmap, fromBjoinP)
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
}

/** Check whether a block's `br` is fusible with the preceding compare/ovf instruction without edge-arg substitution. */
export function xaBeA64FusibleBrP(insts: unknown, ni: unknown, term: unknown, useCntM: unknown): unknown {
  return xaBeA64FusibleBrPEx(insts, ni, term, useCntM, null, null, null);
}

/** Return the non-zero operand when a comparison tests against immediate 0 (eligible for `cbz`/`cbnz` fusion). */
export function xaBeA64CmpZeroArg(opA: unknown, opB: unknown): unknown {
  if ((al_eq(xaAirVOpTag(opB), sym("imm-i")) && al_equal(xaAirVOpArg1(opB), 0n))) {
    return opA;
  } else if ((al_eq(xaAirVOpTag(opA), sym("imm-i")) && al_equal(xaAirVOpArg1(opA), 0n))) {
    return opB;
  } else {
    return null;
  }
}

/** Match 3-op `s = l.shl/l.shr/l.sar x, k; c = l.<cmp> y, s (or s, y); br c` for 1-insn shifted `cmp-r-<sh>` + `bcond`. */
export function xaBeA64MatchShiftCmpBrEx(insts: unknown, ni: unknown, term: unknown, useCntM: unknown, ctx: unknown, airFn: unknown, fromBjoinP: unknown): unknown {
  if (((ni < 2n) || (term === null) || (!(al_equal(xaBeA64OpStr(xaAirTermOp(term)), "br"))))) {
    return null;
  } else {
    const targs = xaAirTermArgs(term);
    if (((targs === null) || (!(al_eq(xaAirVOpTag(head(targs)), sym("var")))))) {
      return null;
    } else {
      const cname = xaAirVOpArg1(head(targs));
      const lastIns = xaAirVInstAt(insts, al_wrap((ni - 1n)));
      const lop = xaBeA64OpStr(xaAirInstOp(lastIns));
      const ldsts = xaAirInstDsts(lastIns);
      if (((!al_truthy(xaBeA64CmpOpP(lop))) ||
        (!pairp(ldsts)) ||
        (!(tail(ldsts) === null)) ||
        (!(al_equal(xaAirVDstName(head(ldsts)), cname))) ||
        (!(al_truthy(xaBeA64BrCondOnlyInTermP(cname, targs, useCntM, airFn, al_at(ctx, 7n), fromBjoinP)))))) {
        return null;
      } else {
        const prevIns = xaAirVInstAt(insts, al_wrap((ni - 2n)));
        const pop = xaBeA64OpStr(xaAirInstOp(prevIns));
        const pdsts = xaAirInstDsts(prevIns);
        if (((!(al_equal(pop, "l.shl") || al_equal(pop, "l.shr") || al_equal(pop, "l.sar"))) ||
          (!pairp(pdsts)) ||
          (!(tail(pdsts) === null)) ||
          (!al_truthy(xaBeA64Ty64P(xaAirVDstType(head(pdsts))))))) {
          return null;
        } else {
          const sname = xaAirVDstName(head(pdsts));
          const suc = xaBeA64UseCntGet(useCntM, sname);
          const pargs = xaAirInstArgs(prevIns);
          const shOp = nth(1n, pargs);
          if (((suc === null) ||
            (!(suc === 1n)) ||
            (!(al_eq(xaAirVOpTag(shOp), sym("imm-i")))) ||
            (!numberp(xaAirVOpArg1(shOp))) ||
            f64p(xaAirVOpArg1(shOp)))) {
            return null;
          } else {
            const cnt = al_mod(xaAirVOpArg1(shOp), 64n);
            const largs = xaAirInstArgs(lastIns);
            const la0 = nth(0n, largs);
            const la1 = nth(1n, largs);
            const rhsM = (al_eq(xaAirVOpTag(la1), sym("var")) && al_equal(xaAirVOpArg1(la1), sname));
            const lhsM = (
              al_bool((!al_truthy(rhsM))) &&
              (al_eq(xaAirVOpTag(la0), sym("var")) && al_equal(xaAirVOpArg1(la0), sname))
            );
            if (((cnt === 0n) || (!(al_truthy(rhsM) || al_truthy(lhsM))))) {
              return null;
            } else {
              const otherOp = (al_truthy(rhsM) ? la0 : la1);
              const srcOp = nth(0n, pargs);
              const cc0 = xaBeA64CmpOpCc(lop);
              const cc = (al_truthy(lhsM) ? xaBeA64SwapCc(cc0) : cc0);
              if (((cc === null) || (!(al_eq(xaAirVOpTag(otherOp), sym("var")))))) {
                return null;
              } else {
                const locMap = al_at(ctx, 2n);
                const vmap = al_at(ctx, 3n);
                const fr = al_at(ctx, 4n);
                const og = xaBeA64OpGprReg(otherOp, locMap, vmap, fr);
                const sg = xaBeA64OpGprReg(srcOp, locMap, vmap, fr);
                if (((og < 0n) && (sg < 0n))) {
                  return null;
                } else {
                  const cop = (al_equal(pop, "l.shl") ? sym("cmp-r-lsl") : (al_equal(pop, "l.shr") ? sym("cmp-r-lsr") : sym("cmp-r-asr")));
                  return [cop, cc, otherOp, og, srcOp, sg, cnt];
                }
              }
            }
          }
        }
      }
    }
  }
}

/** Lower a matched shift + compare + branch into one shifted `cmp-r-lsl`/`lsr`/`asr` followed by `bcond`. */
export function xaBeA64LowerShiftCmpBr(m: unknown, bid: unknown, term: unknown, nextBid: unknown, airFn: unknown, ctx: unknown, st: unknown): unknown {
  const cop = nth(0n, m);
  const cc = nth(1n, m);
  const otherOp = nth(2n, m);
  const og = nth(3n, m);
  const srcOp = nth(4n, m);
  const sg = nth(5n, m);
  const cnt = nth(6n, m);
  const targs = xaAirTermArgs(term);
  const cname = xaAirVOpArg1(head(targs));
  const tbref = xaBeA64BrefSubst(cname, 1n, nth(1n, targs));
  const fbref = xaBeA64BrefSubst(cname, 0n, nth(2n, targs));
  const dataMap = al_at(ctx, 1n);
  const locMap = al_at(ctx, 2n);
  const vmap = al_at(ctx, 3n);
  const fr = al_at(ctx, 4n);
  const rn = ((og >= 0n) ? og : 16n);
  const rm = ((sg >= 0n) ? sg : 16n);
  const __th_1 = ((og < 0n) ? xaBeA64LoadOpGpr(otherOp, 16n, locMap, vmap, fr, null, dataMap, st) : ((sg < 0n) ? xaBeA64LoadOpGpr(srcOp, 16n, locMap, vmap, fr, null, dataMap, st) : st));
  const __th_2 = xaBeA64Emit([cop, rn, rm, cnt], __th_1);
  return xaBeA64EmitCcBr(cc, bid, tbref, fbref, nextBid, airFn, ctx, __th_2);
}

/** Lower a fused compare/fcmp/ovf + `br` pair using `cbz`/`cbnz`, sign-bit `tbz`/`tbnz #63`, or direct NZCV `bcond` without `cset`. */
export function xaBeA64LowerFusedBr(bid: unknown, lastIns: unknown, term: unknown, nextBid: unknown, airFn: unknown, ctx: unknown, st: unknown): unknown {
  const lop = xaBeA64OpStr(xaAirInstOp(lastIns));
  const largs = xaAirInstArgs(lastIns);
  const ldsts = xaAirInstDsts(lastIns);
  const targs = xaAirTermArgs(term);
  const cname = xaAirVOpArg1(head(targs));
  const tbref = xaBeA64BrefSubst(cname, 1n, nth(1n, targs));
  const fbref = xaBeA64BrefSubst(cname, 0n, nth(2n, targs));
  const dataMap = al_at(ctx, 1n);
  const locMap = al_at(ctx, 2n);
  const vmap = al_at(ctx, 3n);
  const fr = al_at(ctx, 4n);
  const valtbl = xaAirFnValtbl(airFn);
  if (al_truthy(xaBeA64CmpOpP(lop))) {
    const la0 = nth(0n, largs);
    const la1 = nth(1n, largs);
    const zarg = ((al_equal(lop, "l.eq") || al_equal(lop, "l.ne")) ? (() => {
      const za = xaBeA64CmpZeroArg(la0, la1);
      if ((za === null)) {
        return null;
      } else {
        return cons(xaBeA64CmpOpCc(lop), za);
      }
    })() : ((al_equal(lop, "l.ule") &&
      al_eq(xaAirVOpTag(la1), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(la1), 0n)) ? cons("eq", la0) : ((al_equal(lop, "l.ugt") &&
      al_eq(xaAirVOpTag(la1), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(la1), 0n)) ? cons("ne", la0) : ((al_equal(lop, "l.uge") &&
      al_eq(xaAirVOpTag(la0), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(la0), 0n)) ? cons("eq", la1) : ((al_equal(lop, "l.ult") &&
      al_eq(xaAirVOpTag(la0), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(la0), 0n)) ? cons("ne", la1) : null)))));
    const sinfo = ((!(zarg === null)) ? null : (((al_equal(lop, "l.lt") || al_equal(lop, "l.ge")) &&
      al_eq(xaAirVOpTag(la1), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(la1), 0n)) ? cons((al_equal(lop, "l.lt") ? "ne" : "eq"), la0) : (((al_equal(lop, "l.gt") || al_equal(lop, "l.le")) &&
      al_eq(xaAirVOpTag(la0), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(la0), 0n)) ? cons((al_equal(lop, "l.gt") ? "ne" : "eq"), la1) : null)));
    const uinfo = (((!(zarg === null)) || (!(sinfo === null))) ? null : (((al_equal(lop, "l.ugt") || al_equal(lop, "l.ule")) &&
      al_eq(xaAirVOpTag(la1), sym("imm-i")) &&
      al_equal(al_str(xaAirVOpType(la0, valtbl)), "i64")) ? (() => {
      const k = xaAirVOpArg1(la1);
      if (al_equal(k, 4294967295n)) {
        return [(al_equal(lop, "l.ugt") ? "ne" : "eq"), la0, 32n];
      } else if (al_equal(k, 65535n)) {
        return [(al_equal(lop, "l.ugt") ? "ne" : "eq"), la0, 16n];
      } else if (al_equal(k, 255n)) {
        return [(al_equal(lop, "l.ugt") ? "ne" : "eq"), la0, 8n];
      } else {
        return null;
      }
    })() : (((al_equal(lop, "l.ult") || al_equal(lop, "l.uge")) &&
      al_eq(xaAirVOpTag(la0), sym("imm-i")) &&
      al_equal(al_str(xaAirVOpType(la1, valtbl)), "i64")) ? (() => {
      const k = xaAirVOpArg1(la0);
      if (al_equal(k, 4294967295n)) {
        return [(al_equal(lop, "l.ult") ? "ne" : "eq"), la1, 32n];
      } else if (al_equal(k, 65535n)) {
        return [(al_equal(lop, "l.ult") ? "ne" : "eq"), la1, 16n];
      } else if (al_equal(k, 255n)) {
        return [(al_equal(lop, "l.ult") ? "ne" : "eq"), la1, 8n];
      } else {
        return null;
      }
    })() : null)));
    if ((!(zarg === null))) {
      const zcc = head(zarg);
      const zop = tail(zarg);
      const zg = (
        al_eq(xaAirVOpTag(zop), sym("var"))
          ? xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(zop), locMap, vmap, fr))
          : -1n
      );
      const zreg = ((zg >= 0n) ? zg : 16n);
      const st1 = ((zg >= 0n) ? st : xaBeA64LoadOpGpr(zop, 16n, locMap, vmap, fr, null, dataMap, st));
      return xaBeA64EmitZBr(zcc, zreg, bid, tbref, fbref, nextBid, airFn, ctx, st1);
    } else if ((!(sinfo === null))) {
      const sarg = tail(sinfo);
      const sg = (
        al_eq(xaAirVOpTag(sarg), sym("var"))
          ? xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(sarg), locMap, vmap, fr))
          : -1n
      );
      const sreg = ((sg >= 0n) ? sg : 16n);
      const st1 = ((sg >= 0n) ? st : xaBeA64LoadOpGpr(sarg, 16n, locMap, vmap, fr, null, dataMap, st));
      return xaBeA64EmitZBr(head(sinfo), cons(sreg, 63n), bid, tbref, fbref, nextBid, airFn, ctx, st1);
    } else if ((!(uinfo === null))) {
      const ucc = nth(0n, uinfo);
      const uop = nth(1n, uinfo);
      const ush = nth(2n, uinfo);
      const ug = (
        al_eq(xaAirVOpTag(uop), sym("var"))
          ? xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(uop), locMap, vmap, fr))
          : -1n
      );
      const ureg = ((ug >= 0n) ? ug : 16n);
      const st1 = (() => {
        const __th_1 = ((ug >= 0n) ? st : xaBeA64LoadOpGpr(uop, 16n, locMap, vmap, fr, null, dataMap, st));
        return xaBeA64Emit([sym("ubfm"), 16n, ureg, ush, 63n], __th_1);
      })();
      return xaBeA64EmitZBr(ucc, 16n, bid, tbref, fbref, nextBid, airFn, ctx, st1);
    } else {
      const cres = xaBeA64EmitCmpFlagsCc(xaBeA64CmpOpCc(lop), null, la0, la1, locMap, vmap, fr, dataMap, st);
      return xaBeA64EmitCcBr(head(cres), bid, tbref, fbref, nextBid, airFn, ctx, tail(cres));
    }
  } else if (al_equal(lop, "l.fcmp")) {
    const fres = xaBeA64EmitFcmpFlags(largs, valtbl, locMap, vmap, fr, dataMap, st);
    const pred = head(fres);
    const st1 = tail(fres);
    const cc1 = xaBeA64FcmpSingleCc(pred);
    if ((!(cc1 === null))) {
      return xaBeA64EmitCcBr(cc1, bid, tbref, fbref, nextBid, airFn, ctx, st1);
    } else {
      return xaBeA64EmitFcmp2Br(pred, bid, tbref, fbref, nextBid, airFn, ctx, st1);
    }
  } else {
    const d0Xloc = xaBeA64VregLoc(xaAirVDstName(head(ldsts)), locMap, vmap, fr);
    const kind = (al_equal(lop, "l.add.ovf") ? sym("add-ovf") : (al_equal(lop, "l.sub.ovf") ? sym("sub-ovf") : (al_equal(lop, "l.add.c") ? sym("add-c") : (al_equal(lop, "l.sub.c") ? sym("sub-c") : sym("mul-ovf")))));
    const res = xaBeA64EmitAluOvfCore(
      kind,
      d0Xloc,
      null,
      null,
      nth(0n, largs),
      nth(1n, largs),
      locMap,
      vmap,
      fr,
      dataMap,
      st
    );
    if (al_equal(head(res), "never")) {
      return xaBeA64EmitJumpToBref(bid, fbref, nextBid, airFn, ctx, tail(res));
    } else {
      return xaBeA64EmitCcBr(head(res), bid, tbref, fbref, nextBid, airFn, ctx, tail(res));
    }
  }
}

/** Emit an inline trap call on AArch64, setting up an x29/x30 frame first when the enclosing function is frameless. */
export function xaBeA64EmitTrapCall(lbl: unknown, fr: unknown, st: unknown): unknown {
  const st1 = (
    al_truthy(xaBeA64FrFramelessP(fr))
      ? (() => {
        const __th_1 = st;
        const __th_2 = xaBeA64Emit([sym("stp-pre"), 29n, 30n, 31n, -2n], __th_1);
        return xaBeA64Emit([sym("mov-rr"), 29n, 31n], __th_2);
      })()
      : st
  );
  const __th_1 = st1;
  const __th_2 = xaBeA64Emit([sym("bl"), lbl], __th_1);
  return xaBeA64Emit([sym("brk"), 0n], __th_2);
}

/** Emit a cold-path AArch64 trap call with a minimal frame when frameless so backtraces include the trapping leaf. */
export function xaBeA64EmitTrapCallCold(lbl: unknown, fr: unknown, st: unknown): unknown {
  const st1 = (
    al_truthy(xaBeA64FrFramelessP(fr))
      ? (() => {
        const __th_1 = st;
        const __th_2 = xaBeA64EmitCold([sym("stp-pre"), 29n, 30n, 31n, -2n], __th_1);
        return xaBeA64EmitCold([sym("mov-rr"), 29n, 31n], __th_2);
      })()
      : st
  );
  const __th_1 = st1;
  const __th_2 = xaBeA64EmitCold([sym("bl"), lbl], __th_1);
  return xaBeA64EmitCold([sym("brk"), 0n], __th_2);
}

/** Map an AIR trap kind (`type`, `bounds`, `div0`, `arity`, `overflow`, `cap`, `stack`, `fuel`, `oom`, etc.) to its runtime label. */
export function xaBeA64TrapLabel(kind: unknown): unknown {
  if (al_equal(kind, "type")) {
    return "rt_err_type";
  } else if (al_equal(kind, "pair")) {
    return "rt_err_pair";
  } else if (al_equal(kind, "int")) {
    return "rt_err_not_num";
  } else if (al_equal(kind, "i64")) {
    return "rt_err_i64_val";
  } else if (al_equal(kind, "bounds")) {
    return "rt_prim_oob";
  } else if (al_equal(kind, "div0")) {
    return "rt_div_zero";
  } else if (al_equal(kind, "arity")) {
    return "rt_err_arity";
  } else if (al_equal(kind, "overflow")) {
    return "rt_err_i64raw_ovf";
  } else if (al_equal(kind, "cap")) {
    return "rt_sb_cap_err";
  } else if (al_equal(kind, "stack")) {
    return "rt_sb_stack_err";
  } else if (al_equal(kind, "fuel")) {
    return "rt_sandbox_fuel_err";
  } else if (al_equal(kind, "oom")) {
    return "rt_gc_oom";
  } else {
    return "rt_err_type";
  }
}

/**
 * Lower all AIR block terminators (`jump`, `br` via `cbz`/`cbnz`, `switch`, `ret`, `tailcall/ *`,
 * `h.catch-ret` with arena unwind, `trap`, and `unreachable`).
 */
export function xaBeA64LowerTerm(bid: unknown, term: unknown, nextBid: unknown, airFn: unknown, ctx: unknown, st: unknown): unknown {
  if ((term === null)) {
    return st;
  } else {
    const opstr = xaBeA64OpStr(xaAirTermOp(term));
    const args = xaAirTermArgs(term);
    const fnLblMap = al_at(ctx, 0n);
    const dataMap = al_at(ctx, 1n);
    const locMap = al_at(ctx, 2n);
    const vmap = al_at(ctx, 3n);
    const fr = al_at(ctx, 4n);
    const valtbl = xaAirFnValtbl(airFn);
    if (al_equal(opstr, "jump")) {
      return xaBeA64EmitJumpToBref(bid, head(args), nextBid, airFn, ctx, st);
    } else if (al_equal(opstr, "br")) {
      const opC = nth(0n, args);
      const tbref = nth(1n, args);
      const fbref = nth(2n, args);
      const cg = (
        al_eq(xaAirVOpTag(opC), sym("var"))
          ? xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opC), locMap, vmap, fr))
          : -1n
      );
      const zreg = ((cg >= 0n) ? cg : 16n);
      const stTst = ((cg >= 0n) ? st : xaBeA64LoadOpGpr(opC, 16n, locMap, vmap, fr, null, dataMap, st));
      return xaBeA64EmitZBr("ne", zreg, bid, tbref, fbref, nextBid, airFn, ctx, stTst);
    } else if (al_equal(opstr, "ret")) {
      return xaBeA64EmitRet(bid, args, airFn, ctx, st);
    } else if ((al_equal(opstr, "tailcall") || al_equal(opstr, "tailcall.u"))) {
      const cname = xaAirVCalleeName(args);
      const flbl = xaBeA64FnLbl(cname, fnLblMap);
      const tg = xaBeA64RetguardCode(xaAirTermAttrs(term));
      const lay = xaAirIntCallLayout(term, xaAirRaTargetA64());
      const st0 = (
        (lay === null)
          ? xaBeA64EmitFixedArgsSetup(tail(args), null, valtbl, locMap, vmap, fr, dataMap, st)
          : xaBeA64EmitAbiArgsSetup(lay, tail(args), null, valtbl, locMap, vmap, fr, dataMap, true, st)
      );
      const st1 = (() => {
        const __th_1 = st0;
        const __th_2 = xaBeA64EmitProfExit(fr, __th_1);
        return xaBeA64EmitEpilogue(fr, __th_2);
      })();
      if ((tg === null)) {
        return xaBeA64Emit([sym("b"), flbl], st1);
      } else {
        const __th_1 = st1;
        const __th_2 = xaBeA64Emit([sym("adr-lbl"), 10n, flbl], __th_1);
        const __th_3 = xaBeA64Emit([sym("movz"), 11n, tg, 0n], __th_2);
        return xaBeA64Emit([sym("b"), "rt_tail_guard"], __th_3);
      }
    } else if (al_equal(opstr, "switch")) {
      const jinfo = xaBeA64SwitchJtblInfoFn(airFn, args, valtbl);
      if ((!(jinfo === null))) {
        return xaBeA64EmitSwitchJtbl(bid, jinfo, nextBid, airFn, ctx, st);
      } else {
        const opScrut = head(args);
        const sty = xaAirVOpType(opScrut, valtbl);
        const scrutValP = xaAirVTypeIsP(sty, "val");
        const revRest = reverse(tail(args));
        const defBref = head(revRest);
        const arms = reverse(tail(revRest));
        return xaBeA64EmitSwitchArms(bid, opScrut, scrutValP, arms, defBref, nextBid, airFn, ctx, st);
      }
    } else if (al_equal(opstr, "tailcall.clo")) {
      return xaBeA64EmitTailcallClo(args, xaAirTermAttrs(term), airFn, ctx, st);
    } else if (al_equal(opstr, "tailcall.rt")) {
      const rtName = xaAirVCalleeName(args);
      const cargs = tail(args);
      const varP = xaBeA64RtVariadicP(rtName);
      const tg = xaBeA64RetguardCode(xaAirTermAttrs(term));
      if (al_truthy(varP)) {
        const argc = xaListLen(cargs);
        const st1 = (() => {
          const __th_1 = st;
          const __th_2 = xaBeA64StageArgvLoop(cargs, 0n, argc, fr, locMap, vmap, dataMap, __th_1);
          const __th_3 = xaBeA64EmitImm64(0n, argc, __th_2);
          const __th_4 = xaBeA64EmitArgvPtr(1n, argc, fr, __th_3);
          const __th_5 = xaBeA64Emit([sym("str-x"), 31n, 28n, 224n], __th_4);
          const __th_6 = xaBeA64Emit([sym("bl"), rtName], __th_5);
          return xaBeA64ScrubStageSlots(argc, fr, __th_6);
        })();
        if ((tg === null)) {
          return xaBeA64EmitMvFwdEpilogue(fr, st1);
        } else {
          const __th_1 = st1;
          const __th_2 = xaBeA64Emit([sym("movz"), 11n, tg, 0n], __th_1);
          const __th_3 = xaBeA64Emit([sym("bl"), "rt_tail_guard_chk"], __th_2);
          const __th_4 = xaBeA64EmitProfExit(fr, __th_3);
          const __th_5 = xaBeA64EmitEpilogue(fr, __th_4);
          return xaBeA64Emit([sym("ret")], __th_5);
        }
      } else {
        const st1 = (() => {
          const __th_1 = st;
          const __th_2 = xaBeA64EmitFixedArgsSetup(cargs, null, valtbl, locMap, vmap, fr, dataMap, __th_1);
          const __th_3 = xaBeA64EmitProfExit(fr, __th_2);
          return xaBeA64EmitEpilogue(fr, __th_3);
        })();
        if ((tg === null)) {
          return xaBeA64Emit([sym("b"), rtName], st1);
        } else {
          const __th_1 = st1;
          const __th_2 = xaBeA64Emit([sym("adr-lbl"), 10n, rtName], __th_1);
          const __th_3 = xaBeA64Emit([sym("movz"), 11n, tg, 0n], __th_2);
          return xaBeA64Emit([sym("b"), "rt_tail_guard"], __th_3);
        }
      }
    } else {
      return xaBeA64LowerTermG2(st, opstr, args, dataMap, locMap, vmap, fr);
    }
  }
}

/**
 * Dispatch group 2 of `xa-be-a64-lower-term` covering the `(equal opstr "h.catch-ret")` through `(equal opstr "unreachable")` arms, split out to
 * respect the function size cap; it also holds the original fallback.
 */
// local
function xaBeA64LowerTermG2(st: unknown, opstr: unknown, args: unknown, dataMap: unknown, locMap: unknown, vmap: unknown, fr: unknown): unknown {
  if (al_equal(opstr, "h.catch-ret")) {
    const m = xaListLen(args);
    if ((m === 0n)) {
      const __th_1 = st;
      const __th_2 = xaBeA64Emit([sym("str-x"), 31n, 28n, 224n], __th_1);
      const __th_3 = xaBeA64Emit([sym("movz"), 0n, 7n, 0n], __th_2);
      return xaBeA64Emit([sym("b"), "rt_unwind_return"], __th_3);
    } else if ((m === 1n)) {
      const __th_1 = st;
      const __th_2 = xaBeA64Emit([sym("str-x"), 31n, 28n, 224n], __th_1);
      const __th_3 = xaBeA64LoadOpGpr(head(args), 0n, locMap, vmap, fr, true, dataMap, __th_2);
      return xaBeA64Emit([sym("b"), "rt_unwind_return"], __th_3);
    } else {
      const lnoaR = xaBeA64NewLbl(".Lcrna_", st);
      const lnoa = head(lnoaR);
      const st1 = xaBeA64StoreMvExtra(args, 0n, true, locMap, vmap, fr, dataMap, tail(lnoaR));
      const tret = ["x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"];
      const mvPairs = xaBeA64MvRegPairsTyped(args, tret, true, locMap, vmap, null, null);
      const movs = ((head(mvPairs) === null) ? null : xaAirRaResolveParcopy(head(mvPairs), "x16"));
      const __th_1 = (
        (pairp(movs) && al_eq(head(movs), sym("err")))
          ? (() => { throw new Error(("A64 catch-ret parcopy err: " + nth(1n, movs))); })()
          : xaBeA64EmitParcopyMovs(movs, fr, st1)
      );
      const __th_2 = xaBeA64LoadImmTypedArgs(tail(mvPairs), locMap, vmap, fr, dataMap, __th_1);
      const __th_3 = xaBeA64Emit([sym("ldr-x"), 9n, 28n, 208n], __th_2);
      const __th_4 = xaBeA64Emit([sym("cbz"), 9n, "rt_unwind_return"], __th_3);
      const __th_5 = xaBeA64EmitLoadOff(sym("x"), 16n, 28n, 65496n, 17n, __th_4);
      const __th_6 = xaBeA64Emit([sym("cbz"), 16n, lnoa], __th_5);
      const __th_7 = xaBeA64Emit([sym("stp-pre"), 0n, 1n, 31n, -2n], __th_6);
      const __th_8 = xaBeA64Emit([sym("stp-pre"), 2n, 3n, 31n, -2n], __th_7);
      const __th_9 = xaBeA64Emit([sym("stp-pre"), 4n, 5n, 31n, -2n], __th_8);
      const __th_10 = xaBeA64Emit([sym("stp-pre"), 6n, 7n, 31n, -2n], __th_9);
      const __th_11 = xaBeA64Emit([sym("stp-pre"), 9n, 30n, 31n, -2n], __th_10);
      const __th_12 = xaBeA64Emit([sym("ldr-x"), 0n, 9n, 8n], __th_11);
      const __th_13 = xaBeA64Emit([sym("mov-rr"), 1n, 9n], __th_12);
      const __th_14 = xaBeA64Emit([sym("bl"), "rt_arena_unwind_to"], __th_13);
      const __th_15 = xaBeA64Emit([sym("ldp-post"), 9n, 30n, 31n, 2n], __th_14);
      const __th_16 = xaBeA64Emit([sym("ldp-post"), 6n, 7n, 31n, 2n], __th_15);
      const __th_17 = xaBeA64Emit([sym("ldp-post"), 4n, 5n, 31n, 2n], __th_16);
      const __th_18 = xaBeA64Emit([sym("ldp-post"), 2n, 3n, 31n, 2n], __th_17);
      const __th_19 = xaBeA64Emit([sym("ldp-post"), 0n, 1n, 31n, 2n], __th_18);
      const __th_20 = xaBeA64Emit([sym("lbl"), lnoa], __th_19);
      const __th_21 = xaBeA64EmitImm64(16n, m, __th_20);
      const __th_22 = xaBeA64Emit([sym("str-x"), 16n, 28n, 216n], __th_21);
      const __th_23 = xaBeA64Emit([sym("ldr-x"), 16n, 9n, 8n], __th_22);
      const __th_24 = xaBeA64Emit([sym("str-x"), 16n, 28n, 224n], __th_23);
      const __th_25 = xaBeA64Emit([sym("ldr-x"), 16n, 9n, 0n], __th_24);
      const __th_26 = xaBeA64Emit([sym("str-x"), 16n, 28n, 208n], __th_25);
      const __th_27 = xaBeA64Emit([sym("ldr-x"), 29n, 9n, 8n], __th_26);
      const __th_28 = xaBeA64Emit([sym("ldr-x"), 16n, 9n, 16n], __th_27);
      const __th_29 = xaBeA64Emit([sym("mov-rr"), 31n, 16n], __th_28);
      const __th_30 = xaBeA64Emit([sym("ldr-x"), 16n, 9n, 24n], __th_29);
      return xaBeA64Emit([sym("br"), 16n], __th_30);
    }
  } else if (al_equal(opstr, "trap")) {
    const kind = xaBeA64OpStr(xaAirVOpArg1(head(args)));
    if (al_equal(kind, "leaf_bail")) {
      return xaBeA64LeafBailLower(dataMap, st);
    } else if (al_equal(kind, "user")) {
      const targs = tail(args);
      const argc = xaListLen(targs);
      const __th_1 = st;
      const __th_2 = xaBeA64StageArgvLoop(targs, 0n, argc, fr, locMap, vmap, dataMap, __th_1);
      const __th_3 = xaBeA64EmitImm64(0n, argc, __th_2);
      const __th_4 = xaBeA64EmitArgvPtr(1n, argc, fr, __th_3);
      return xaBeA64EmitTrapCall("rt_b_error", fr, __th_4);
    } else if ((al_equal(kind, "i64") && pairp(tail(args)))) {
      const __th_1 = st;
      const __th_2 = xaBeA64LoadOpGpr(nth(1n, args), 0n, locMap, vmap, fr, null, dataMap, __th_1);
      return xaBeA64EmitTrapCall(xaBeA64TrapLabel(kind), fr, __th_2);
    } else {
      return xaBeA64EmitTrapCall(xaBeA64TrapLabel(kind), fr, st);
    }
  } else if (al_equal(opstr, "unreachable")) {
    return xaBeA64EmitTrapCall("rt_err_type", fr, st);
  } else {
    throw new Error(("Unknown AIR terminator in xa_be_a64: " + opstr));
  }
}

/** Gather RA locations, resolved AArch64 operands, and liveness flags for a catch handler block's parameters. */
export function xaBeA64CollectHandlerParams(params: unknown, locMap: unknown, vmap: unknown, fr: unknown, raAcc: unknown, xlAcc: unknown, liveAcc: unknown): unknown {
  if ((params === null)) {
    return [reverse(raAcc), reverse(xlAcc), reverse(liveAcc)];
  } else {
    const pname = xaAirVParamName(head(params));
    const vid = xaAirRaVmapGet(vmap, pname);
    const liveP = al_bool(xaBeA64FrLiveM(fr).has(vid));
    const raloc = xaBeA64RaLoc(locMap, vid);
    const xloc = xaBeA64ResolveLoc(raloc, fr);
    return xaBeA64CollectHandlerParams(tail(params), locMap, vmap, fr, cons(raloc, raAcc), cons(xloc, xlAcc), cons(liveP, liveAcc));
  }
}

/**
 * Emit catch-handler landing-pad entry: restore all callee-saved GC/raw/FP registers and receive
 * single- or multi-value caught payloads while clearing `[x28 + 224]`.
 */
export function xaBeA64EmitHandlerEntry(blk: unknown, ctx: unknown, st: unknown): unknown {
  const fr = al_at(ctx, 4n);
  const locMap = al_at(ctx, 2n);
  const vmap = al_at(ctx, 3n);
  const params = xaAirBlkParams(blk);
  const np = xaListLen(params);
  const gprPairs = xaAppendFast(
    (
      al_truthy(xaBeA64FrCountedP(fr))
        ? xaBeA64RootRegOffs(xaBeA64FrSavedRoots(fr), 0n, null)
        : xaBeA64FrSavedRawOffs(fr)
    ),
    xaBeA64FrSavedRawsave(fr)
  );
  const st1 = (() => {
    const __th_1 = st;
    const __th_2 = xaBeA64RestoreRawPairs(sym("x"), gprPairs, __th_1);
    return xaBeA64RestoreRawPairs(sym("d"), xaBeA64FrSavedFpsave(fr), __th_2);
  })();
  if ((np === 0n)) {
    return xaBeA64Emit([sym("str-x"), 31n, 28n, 224n], st1);
  } else if ((np === 1n)) {
    const p0 = head(params);
    const pname = xaAirVParamName(p0);
    const live0 = xaBeA64VnameLiveP(pname, vmap, xaBeA64FrLiveM(fr));
    const st2 = (al_truthy(live0) ? xaBeA64StoreGpr(xaBeA64VregLoc(pname, locMap, vmap, fr), 0n, st1) : st1);
    return xaBeA64Emit([sym("str-x"), 31n, 28n, 224n], st2);
  } else {
    const hp = xaBeA64CollectHandlerParams(params, locMap, vmap, fr, null, null, null);
    return xaBeA64EmitMvGprRecvCore(nth(0n, hp), nth(1n, hp), nth(2n, hp), fr, null, st1);
  }
}

/** Detect a single-parameter boolean-join block that immediately branches on its parameter, returning `(tbref fbref)` or nil. */
export function xaBeA64BoolJoinInfo(blk: unknown, bid: unknown, useCntM: unknown): unknown {
  if ((bid === 0n)) {
    return null;
  } else {
    const battrs = xaAirBlkAttrs(blk);
    if ((pairp(battrs) &&
      (al_truthy(xaAirVHasAttrP(battrs, "handler")) ||
        al_truthy(xaAirVHasAttrP(battrs, "loop-header"))))) {
      return null;
    } else {
      const params = xaAirBlkParams(blk);
      const tm = xaAirBlkTerm(blk);
      if (((params === null) ||
        pairp(tail(params)) ||
        (tm === null) ||
        (!(al_equal(xaBeA64OpStr(xaAirTermOp(tm)), "br"))))) {
        return null;
      } else {
        const p0 = head(params);
        const pname = xaAirVParamName(p0);
        const pty = xaAirVParamType(p0);
        const bname = xaAirBlkName(blk);
        const targs = xaAirTermArgs(tm);
        const tc = head(targs);
        const tbref = nth(1n, targs);
        const fbref = nth(2n, targs);
        const insts = xaAirBlkInsts(blk);
        const ni = xaAirVNinsts(insts);
        if ((al_truthy(xaAirVTypeIsP(pty, "val")) ||
          (!(al_eq(xaAirVOpTag(tc), sym("var")))) ||
          (!(al_equal(xaBeA64UseCntGet(useCntM, pname), 1n))) ||
          al_equal(xaAirVOpArg1(tbref), bname) ||
          al_equal(xaAirVOpArg1(fbref), bname))) {
          return null;
        } else {
          const cname = xaAirVOpArg1(tc);
          if (((ni === 0n) && al_equal(cname, pname))) {
            return [tbref, fbref];
          } else if ((ni === 1n)) {
            const ins0 = xaAirVInstAt(insts, 0n);
            const op0 = xaBeA64OpStr(xaAirInstOp(ins0));
            const d0s = xaAirInstDsts(ins0);
            const a0s = xaAirInstArgs(ins0);
            if ((!(pairp(d0s) &&
              (tail(d0s) === null) &&
              al_equal(xaAirVDstName(head(d0s)), cname) &&
              al_equal(xaBeA64UseCntGet(useCntM, cname), 1n)))) {
              return null;
            } else if (((al_equal(op0, "l.ne") || al_equal(op0, "l.eq")) &&
              al_truthy((() => {
                const x0 = nth(0n, a0s);
                const x1 = nth(1n, a0s);
                return (
                  (
                    al_eq(xaAirVOpTag(x0), sym("var")) &&
                    (
                      al_equal(xaAirVOpArg1(x0), pname) &&
                      (al_eq(xaAirVOpTag(x1), sym("imm-i")) && al_equal(xaAirVOpArg1(x1), 0n))
                    )
                  ) ||
                  (
                    al_eq(xaAirVOpTag(x1), sym("var")) &&
                    (
                      al_equal(xaAirVOpArg1(x1), pname) &&
                      (al_eq(xaAirVOpTag(x0), sym("imm-i")) && al_equal(xaAirVOpArg1(x0), 0n))
                    )
                  )
                );
              })()))) {
              if (al_equal(op0, "l.eq")) {
                return [fbref, tbref];
              } else {
                return [tbref, fbref];
              }
            } else if ((al_truthy(xaAirVTypeIsP(pty, "b1")) &&
              al_equal(op0, "l.and") &&
              al_truthy((() => {
                const x0 = nth(0n, a0s);
                const x1 = nth(1n, a0s);
                return (
                  (
                    al_eq(xaAirVOpTag(x0), sym("var")) &&
                    (
                      al_equal(xaAirVOpArg1(x0), pname) &&
                      (al_eq(xaAirVOpTag(x1), sym("imm-i")) && al_equal(xaAirVOpArg1(x1), 1n))
                    )
                  ) ||
                  (
                    al_eq(xaAirVOpTag(x1), sym("var")) &&
                    (
                      al_equal(xaAirVOpArg1(x1), pname) &&
                      (al_eq(xaAirVOpTag(x0), sym("imm-i")) && al_equal(xaAirVOpArg1(x0), 1n))
                    )
                  )
                );
              })()))) {
              return [tbref, fbref];
            } else if ((al_truthy(xaAirVTypeIsP(pty, "b1")) && al_equal(op0, "l.zext"))) {
              const hasTy = (pairp(a0s) && al_eq(xaAirVOpTag(head(a0s)), sym("imm-type")));
              const s0 = (al_truthy(hasTy) ? nth(1n, a0s) : head(a0s));
              if ((al_eq(xaAirVOpTag(s0), sym("var")) && al_equal(xaAirVOpArg1(s0), pname))) {
                return [tbref, fbref];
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
  }
}

/** Build a map of single-parameter boolean-join blocks that branch directly on their parameter for jump threading. */
export function xaBeA64BuildBoolJoins(blks: unknown, i: unknown, n: unknown, useCntM: unknown, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const blk = xaAirVBlkAt(blks, i);
    const info = xaBeA64BoolJoinInfo(blk, i, useCntM);
    return xaBeA64BuildBoolJoins(blks, al_wrap((i + 1n)), n, useCntM, ((info === null) ? m : mapPut(m, xaAirBlkName(blk), info)));
  }
}

/** Thread a block reference with a constant integer argument through boolean-join blocks up to `hops` steps. */
export function xaBeA64ResolveBref(bref: unknown, bjoinM: unknown, hops: unknown): unknown {
  if (((hops <= 0n) || (bjoinM === null))) {
    return bref;
  } else {
    const bname = xaAirVOpArg1(bref);
    const bargs = xaAirVOpArg2(bref);
    const ent = ((pairp(bargs) && (tail(bargs) === null)) ? (bjoinM.get(bname) ?? null) : null);
    if (((!(ent === null)) && al_eq(xaAirVOpTag(head(bargs)), sym("imm-i")))) {
      const nxt = (al_equal(xaAirVOpArg1(head(bargs)), 0n) ? nth(1n, ent) : nth(0n, ent));
      return xaBeA64ResolveBref(nxt, bjoinM, al_wrap((hops - 1n)));
    } else {
      return bref;
    }
  }
}

/** Rewrite a `jump` into a boolean-join block into a direct `br` (for var arg) or threaded `jump` (for const arg). */
export function xaBeA64NormTermBjoin(term: unknown, bjoinM: unknown): unknown {
  if (((term === null) ||
    (bjoinM === null) ||
    (al_len(bjoinM) === 0n) ||
    (!(al_equal(xaBeA64OpStr(xaAirTermOp(term)), "jump"))))) {
    return term;
  } else {
    const bref = head(xaAirTermArgs(term));
    const bname = xaAirVOpArg1(bref);
    const bargs = xaAirVOpArg2(bref);
    const ent = ((pairp(bargs) && (tail(bargs) === null)) ? (bjoinM.get(bname) ?? null) : null);
    if ((ent === null)) {
      return term;
    } else {
      const a0 = head(bargs);
      if (al_eq(xaAirVOpTag(a0), sym("var"))) {
        return xaAirMkTerm(
          "br",
          [a0, xaBeA64ResolveBref(nth(0n, ent), bjoinM, 5n), xaBeA64ResolveBref(nth(1n, ent), bjoinM, 5n)],
          null,
          null
        );
      } else if (al_eq(xaAirVOpTag(a0), sym("imm-i"))) {
        return xaAirMkTerm("jump", [xaBeA64ResolveBref(bref, bjoinM, 6n)], null, null);
      } else {
        return term;
      }
    }
  }
}

/**
 * Classify a sub-word `l.load*`/`l.loadx` immediately followed by a single-use `l.zext`/`l.sext` as `'zext`
 * (zero-extending load) or `'sext` (sign-extending `ldrsb`/`ldrsh`/`ldrsw` load), else nil.
 */
export function xaBeA64FusibleLoadExtKind(ins0: unknown, ins1: unknown, useCntM: unknown): unknown {
  const op1 = al_str(xaAirInstOp(ins1));
  const ek = (al_equal(op1, "l.zext") ? sym("zext") : (al_equal(op1, "l.sext") ? sym("sext") : null));
  if ((ek === null)) {
    return null;
  } else {
    const op0 = al_str(xaAirInstOp(ins0));
    if ((!(al_equal(op0, "l.load") ||
      al_equal(op0, "l.load.imm") ||
      al_equal(op0, "l.load.vol") ||
      al_equal(op0, "l.load.acq") ||
      al_equal(op0, "l.load.sc") ||
      al_equal(op0, "l.loadx")))) {
      return null;
    } else {
      const d0s = xaAirInstDsts(ins0);
      const d1s = xaAirInstDsts(ins1);
      if ((!(pairp(d0s) && (tail(d0s) === null) && pairp(d1s) && (tail(d1s) === null)))) {
        return null;
      } else {
        const ld0 = head(d0s);
        const vname = xaAirVDstName(ld0);
        const dty0 = al_str(xaAirVDstType(ld0));
        const args0 = xaAirInstArgs(ins0);
        const hasTy0 = (pairp(args0) && al_eq(xaAirVOpTag(head(args0)), sym("imm-type")));
        const mty0 = (al_truthy(hasTy0) ? al_str(xaAirVOpArg1(head(args0))) : dty0);
        const args1 = xaAirInstArgs(ins1);
        const hasTy1 = (pairp(args1) && al_eq(xaAirVOpTag(head(args1)), sym("imm-type")));
        const src1 = (al_truthy(hasTy1) ? nth(1n, args1) : head(args1));
        const dty1 = al_str(xaAirVDstType(head(d1s)));
        if ((al_equal(xaBeA64UseCntGet(useCntM, vname), 1n) &&
          al_eq(xaAirVOpTag(src1), sym("var")) &&
          al_equal(xaAirVOpArg1(src1), vname) &&
          al_truthy((
            al_eq(ek, sym("zext"))
              ? (
                (
                  al_equal(mty0, "i8") &&
                  (
                    al_equal(dty0, "i8") &&
                    (al_equal(dty1, "i64") || (al_equal(dty1, "i32") || al_equal(dty1, "i16")))
                  )
                ) ||
                (
                  (
                    al_equal(mty0, "i16") &&
                    (al_equal(dty0, "i16") && (al_equal(dty1, "i64") || al_equal(dty1, "i32")))
                  ) ||
                  (al_equal(mty0, "i32") && (al_equal(dty0, "i32") && al_equal(dty1, "i64")))
                )
              )
              : (
                al_equal(mty0, dty0) &&
                (
                  al_equal(dty1, "i64") &&
                  (al_equal(mty0, "i8") || (al_equal(mty0, "i16") || al_equal(mty0, "i32")))
                )
              )
          )))) {
          return ek;
        } else {
          return null;
        }
      }
    }
  }
}

/** Check whether a sub-word `l.load*`/`l.loadx` immediately followed by a single-use `l.zext` can fuse into one zero-extending load. */
export function xaBeA64FusibleLoadZextP(ins0: unknown, ins1: unknown, useCntM: unknown): unknown {
  return al_eq(xaBeA64FusibleLoadExtKind(ins0, ins1, useCntM), sym("zext"));
}

/** Check whether an AIR type string represents a full 64-bit GPR value (`i64`, `val`, or `ptr`). */
export function xaBeA64Ty64P(ty: unknown): unknown {
  const s = al_str(ty);
  return (al_equal(s, "i64") || (al_equal(s, "val") || al_equal(s, "ptr")));
}

/** Map a 64-bit ALU op and shift op to the corresponding AArch64 shifted-register mnemonic, or nil. */
export function xaBeA64ShiftedAluOp(aluOp: unknown, shOp: unknown): unknown {
  if ((al_equal(aluOp, "l.add") || al_equal(aluOp, "l.ptr.add"))) {
    if (al_equal(shOp, "l.shl")) {
      return sym("add-r-lsl");
    } else if (al_equal(shOp, "l.shr")) {
      return sym("add-r-lsr");
    } else {
      return sym("add-r-asr");
    }
  } else if (al_equal(aluOp, "l.sub")) {
    if (al_equal(shOp, "l.shl")) {
      return sym("sub-r-lsl");
    } else if (al_equal(shOp, "l.shr")) {
      return sym("sub-r-lsr");
    } else {
      return sym("sub-r-asr");
    }
  } else if (al_equal(aluOp, "l.and")) {
    if (al_equal(shOp, "l.shl")) {
      return sym("and-r-lsl");
    } else if (al_equal(shOp, "l.shr")) {
      return sym("and-r-lsr");
    } else {
      return sym("and-r-asr");
    }
  } else if (al_equal(aluOp, "l.or")) {
    if (al_equal(shOp, "l.shl")) {
      return sym("orr-r-lsl");
    } else if (al_equal(shOp, "l.shr")) {
      return sym("orr-r-lsr");
    } else {
      return sym("orr-r-asr");
    }
  } else if (al_equal(aluOp, "l.xor")) {
    if (al_equal(shOp, "l.shl")) {
      return sym("eor-r-lsl");
    } else if (al_equal(shOp, "l.shr")) {
      return sym("eor-r-lsr");
    } else {
      return sym("eor-r-asr");
    }
  } else {
    return null;
  }
}

/** Match `c = l.<cmp>/l.fcmp ...; d = l.select c t f` (single-use c, GPR dest, branchless csel eligible). */
export function xaBeA64MatchCmpSelect(ins0: unknown, ins1: unknown, useCntM: unknown, locMap: unknown, vmap: unknown, fr: unknown): unknown {
  if ((!(al_equal(al_str(xaAirInstOp(ins1)), "l.select")))) {
    return null;
  } else {
    const op0 = al_str(xaAirInstOp(ins0));
    const isIcmp = xaBeA64CmpOpP(op0);
    const isFcmp = (al_bool((!al_truthy(isIcmp))) && al_equal(op0, "l.fcmp"));
    const d0s = xaAirInstDsts(ins0);
    const d1s = xaAirInstDsts(ins1);
    if ((!((al_truthy(isIcmp) || al_truthy(isFcmp)) &&
      pairp(d0s) &&
      (tail(d0s) === null) &&
      pairp(d1s) &&
      (tail(d1s) === null)))) {
      return null;
    } else {
      const cname = xaAirVDstName(head(d0s));
      const a1s = xaAirInstArgs(ins1);
      const opC = nth(0n, a1s);
      const opT = nth(1n, a1s);
      const opF = nth(2n, a1s);
      const d1 = head(d1s);
      const d1Ty = xaAirVDstType(d1);
      const d1Xloc = xaBeA64VregLoc(xaAirVDstName(d1), locMap, vmap, fr);
      const dg = xaBeA64OpGprId(d1Xloc);
      const dx = xaBeA64OpFprId(d1Xloc);
      const f64P = (al_bool((dx >= 0n)) && al_equal(al_str(d1Ty), "f64"));
      const gprP = (al_bool((dg >= 0n)) && al_bool((!al_truthy(xaAirVFloatTypeP(d1Ty)))));
      if ((!(al_equal(xaBeA64UseCntGet(useCntM, cname), 1n) &&
        al_eq(xaAirVOpTag(opC), sym("var")) &&
        al_equal(xaAirVOpArg1(opC), cname) &&
        (al_truthy(gprP) || al_truthy(f64P))))) {
        return null;
      } else {
        const kt = (al_truthy(gprP) ? xaBeA64SelArmKind(opT, locMap, vmap, fr) : sym("f64"));
        const kf = (al_truthy(gprP) ? xaBeA64SelArmKind(opF, locMap, vmap, fr) : sym("f64"));
        if ((al_truthy(gprP) && al_eq(head(kt), sym("mem")) && al_eq(head(kf), sym("mem")))) {
          return null;
        } else if (al_truthy(isIcmp)) {
          return [sym("icmp"), op0, (al_truthy(gprP) ? dg : dx), kt, kf, opT, opF];
        } else {
          const fargs = xaAirInstArgs(ins0);
          const hasPred = (pairp(fargs) && al_eq(xaAirVOpTag(head(fargs)), sym("imm-sym")));
          const pred0 = (al_truthy(hasPred) ? stringDowncase(xaAirVOpArg1(head(fargs))) : "eq");
          const pred = (al_equal(pred0, "==") ? "eq" : (al_equal(pred0, "!=") ? "une" : (al_equal(pred0, "<") ? "olt" : (al_equal(pred0, "<=") ? "ole" : (al_equal(pred0, ">") ? "ogt" : (al_equal(pred0, ">=") ? "oge" : pred0))))));
          const cc1 = xaBeA64FcmpSingleCc(pred);
          if ((cc1 === null)) {
            return null;
          } else {
            return [sym("fcmp"), cc1, (al_truthy(gprP) ? dg : dx), kt, kf, opT, opF];
          }
        }
      }
    }
  }
}

/** Lower a fused compare + `l.select` directly into flag-setting compare + branchless `cset`/`csinc`/`csinv`/`csel`/`fcsel-d`. */
export function xaBeA64EmitFusedCmpSelect(m: unknown, ins0: unknown, airFn: unknown, ctx: unknown, st: unknown): unknown {
  const kind = nth(0n, m);
  const dg = nth(2n, m);
  const kt = nth(3n, m);
  const kf = nth(4n, m);
  const opT = nth(5n, m);
  const opF = nth(6n, m);
  const dataMap = al_at(ctx, 1n);
  const locMap = al_at(ctx, 2n);
  const vmap = al_at(ctx, 3n);
  const fr = al_at(ctx, 4n);
  const valtbl = xaAirFnValtbl(airFn);
  const a0s = xaAirInstArgs(ins0);
  const cres = (
    al_eq(kind, sym("icmp"))
      ? xaBeA64EmitCmpFlagsCc(
        xaBeA64CmpOpCc(nth(1n, m)),
        null,
        nth(0n, a0s),
        nth(1n, a0s),
        locMap,
        vmap,
        fr,
        dataMap,
        st
      )
      : (() => {
        const fr0 = xaBeA64EmitFcmpFlags(a0s, valtbl, locMap, vmap, fr, dataMap, st);
        return cons(nth(1n, m), tail(fr0));
      })()
  );
  const effCc = head(cres);
  const st1 = tail(cres);
  if (al_eq(kt, sym("f64"))) {
    return xaBeA64EmitSelectFcsel(dg, effCc, opT, opF, locMap, vmap, fr, dataMap, st1);
  } else {
    return xaBeA64EmitSelectCsel(dg, effCc, kt, kf, opT, opF, locMap, vmap, fr, dataMap, st1);
  }
}

/** Match 64-bit `l.shr`/`l.sar` by immediate `sh` feeding `l.and` with a low contiguous mask `((1 << w) - 1)` for 1-insn `ubfx`. */
export function xaBeA64MatchUbfx(ins0: unknown, ins1: unknown, useCntM: unknown, locMap: unknown, vmap: unknown, fr: unknown): unknown {
  if ((!(al_truthy((() => {
      const o0 = al_str(xaAirInstOp(ins0));
      return (al_equal(o0, "l.shr") || al_equal(o0, "l.sar"));
    })()) &&
    al_equal(al_str(xaAirInstOp(ins1)), "l.and")))) {
    return null;
  } else {
    const d0s = xaAirInstDsts(ins0);
    const d1s = xaAirInstDsts(ins1);
    if ((!(pairp(d0s) && (tail(d0s) === null) && pairp(d1s) && (tail(d1s) === null)))) {
      return null;
    } else {
      const d0 = head(d0s);
      const d1 = head(d1s);
      const vname = xaAirVDstName(d0);
      const a0s = xaAirInstArgs(ins0);
      const shOp = nth(1n, a0s);
      if ((!(al_truthy(xaBeA64Ty64P(xaAirVDstType(d0))) &&
        al_truthy(xaBeA64Ty64P(xaAirVDstType(d1))) &&
        al_equal(xaBeA64UseCntGet(useCntM, vname), 1n) &&
        al_eq(xaAirVOpTag(shOp), sym("imm-i")) &&
        numberp(xaAirVOpArg1(shOp)) &&
        (!f64p(xaAirVOpArg1(shOp)))))) {
        return null;
      } else {
        const a1s = xaAirInstArgs(ins1);
        const x0 = nth(0n, a1s);
        const x1 = nth(1n, a1s);
        const mOp = ((al_eq(xaAirVOpTag(x0), sym("var")) &&
          al_equal(xaAirVOpArg1(x0), vname) &&
          al_eq(xaAirVOpTag(x1), sym("imm-i"))) ? x1 : ((al_eq(xaAirVOpTag(x1), sym("var")) &&
          al_equal(xaAirVOpArg1(x1), vname) &&
          al_eq(xaAirVOpTag(x0), sym("imm-i"))) ? x0 : null));
        if (((mOp === null) || (!numberp(xaAirVOpArg1(mOp))) || f64p(xaAirVOpArg1(mOp)))) {
          return null;
        } else {
          const bm = xaBeA64EncodeBitmask(xaAirVOpArg1(mOp));
          const sh = al_mod(xaAirVOpArg1(shOp), 64n);
          if (((!(bm === null)) &&
            (nth(0n, bm) === 1n) &&
            (nth(1n, bm) === 0n) &&
            (al_wrap((sh + nth(2n, bm))) <= 63n))) {
            return [xaBeA64VregLoc(xaAirVDstName(d1), locMap, vmap, fr), nth(0n, a0s), sh, al_wrap((sh + nth(2n, bm)))];
          } else {
            return null;
          }
        }
      }
    }
  }
}

/** Logical unsigned right shift of a non-negative 64-bit integer `u` by `k` bits (fast fixnum path when `u` fits). */
export function xaBeA64U64Shr(u: unknown, k: unknown): unknown {
  if ((k <= 0n)) {
    return u;
  } else if (((u >= 0n) && (u <= 1152921504606846975n))) {
    return (u >> (k & 63n));
  } else {
    return xaBeA64U64Shr(al_div((u - al_mod(u, 2n)), 2n), al_wrap((k - 1n)));
  }
}

/** Match 64-bit `l.and` with constant mask feeding `l.shr` by `sh` when `(mask >>> sh)` is a low contiguous bitmask (`ubfx`). */
export function xaBeA64MatchAndShrUbfx(ins0: unknown, ins1: unknown, useCntM: unknown, locMap: unknown, vmap: unknown, fr: unknown): unknown {
  const d0s = xaAirInstDsts(ins0);
  const d1s = xaAirInstDsts(ins1);
  if ((!(pairp(d0s) && (tail(d0s) === null) && pairp(d1s) && (tail(d1s) === null)))) {
    return null;
  } else {
    const d0 = head(d0s);
    const d1 = head(d1s);
    const vname = xaAirVDstName(d0);
    const a1s = xaAirInstArgs(ins1);
    const s0 = nth(0n, a1s);
    const shOp = nth(1n, a1s);
    if ((!(al_truthy(xaBeA64Ty64P(xaAirVDstType(d0))) &&
      al_truthy(xaBeA64Ty64P(xaAirVDstType(d1))) &&
      al_equal(xaBeA64UseCntGet(useCntM, vname), 1n) &&
      al_eq(xaAirVOpTag(s0), sym("var")) &&
      al_equal(xaAirVOpArg1(s0), vname) &&
      al_eq(xaAirVOpTag(shOp), sym("imm-i")) &&
      numberp(xaAirVOpArg1(shOp)) &&
      (!f64p(xaAirVOpArg1(shOp)))))) {
      return null;
    } else {
      const sh = al_mod(xaAirVOpArg1(shOp), 64n);
      const a0s = xaAirInstArgs(ins0);
      const x0 = nth(0n, a0s);
      const x1 = nth(1n, a0s);
      const m1P = (
        al_eq(xaAirVOpTag(x1), sym("imm-i")) &&
        (numberp(xaAirVOpArg1(x1)) && al_bool((!f64p(xaAirVOpArg1(x1)))))
      );
      const m0P = (
        al_bool((!al_truthy(m1P))) &&
        (
          al_eq(xaAirVOpTag(x0), sym("imm-i")) &&
          (numberp(xaAirVOpArg1(x0)) && al_bool((!f64p(xaAirVOpArg1(x0)))))
        )
      );
      if (((sh === 0n) || (!(al_truthy(m1P) || al_truthy(m0P))))) {
        return null;
      } else {
        const srcOp = (al_truthy(m1P) ? x0 : x1);
        const rawM = xaAirVOpArg1((al_truthy(m1P) ? x1 : x0));
        const u = al_mod(rawM, 18446744073709551616n);
        const ms = xaBeA64U64Shr(u, sh);
        const bm = (al_equal(ms, 0n) ? null : xaBeA64EncodeBitmask(ms));
        if (((!(bm === null)) &&
          (nth(0n, bm) === 1n) &&
          (nth(1n, bm) === 0n) &&
          (al_wrap((sh + nth(2n, bm))) <= 63n))) {
          return [
            sym("ubfm"),
            xaBeA64VregLoc(xaAirVDstName(d1), locMap, vmap, fr),
            srcOp,
            sh,
            al_wrap((sh + nth(2n, bm)))
          ];
        } else {
          return null;
        }
      }
    }
  }
}

/** Match 64-bit `l.shl` by `k1` feeding `l.sar`/`l.shr` by `k2` (`1 <= k1 <= k2 <= 63`) for 1-insn `sbfx`/`ubfx`. */
export function xaBeA64MatchShlRshBfx(ins0: unknown, ins1: unknown, op1s: unknown, useCntM: unknown, locMap: unknown, vmap: unknown, fr: unknown): unknown {
  const d0s = xaAirInstDsts(ins0);
  const d1s = xaAirInstDsts(ins1);
  if ((!(pairp(d0s) && (tail(d0s) === null) && pairp(d1s) && (tail(d1s) === null)))) {
    return null;
  } else {
    const d0 = head(d0s);
    const d1 = head(d1s);
    const vname = xaAirVDstName(d0);
    const a0s = xaAirInstArgs(ins0);
    const a1s = xaAirInstArgs(ins1);
    const k1Op = nth(1n, a0s);
    const s0 = nth(0n, a1s);
    const k2Op = nth(1n, a1s);
    if ((!(al_truthy(xaBeA64Ty64P(xaAirVDstType(d0))) &&
      al_truthy(xaBeA64Ty64P(xaAirVDstType(d1))) &&
      al_equal(xaBeA64UseCntGet(useCntM, vname), 1n) &&
      al_eq(xaAirVOpTag(s0), sym("var")) &&
      al_equal(xaAirVOpArg1(s0), vname) &&
      al_eq(xaAirVOpTag(k1Op), sym("imm-i")) &&
      numberp(xaAirVOpArg1(k1Op)) &&
      (!f64p(xaAirVOpArg1(k1Op))) &&
      al_eq(xaAirVOpTag(k2Op), sym("imm-i")) &&
      numberp(xaAirVOpArg1(k2Op)) &&
      (!f64p(xaAirVOpArg1(k2Op)))))) {
      return null;
    } else {
      const k1 = al_mod(xaAirVOpArg1(k1Op), 64n);
      const k2 = al_mod(xaAirVOpArg1(k2Op), 64n);
      if (((k1 >= 1n) && (k2 >= k1))) {
        return [
          ((al_eq(op1s, sym("l.sar")) || al_equal(op1s, "l.sar")) ? sym("sbfm") : sym("ubfm")),
          xaBeA64VregLoc(xaAirVDstName(d1), locMap, vmap, fr),
          nth(0n, a0s),
          al_wrap((k2 - k1)),
          al_wrap((63n - k1))
        ];
      } else {
        return null;
      }
    }
  }
}

/** Lower a fused bitfield extract (`sbfm`/`ubfm`) directly into one ARMv8 `sbfx`/`ubfx` instruction. */
export function xaBeA64EmitFusedBfx(m: unknown, ctx: unknown, st: unknown): unknown {
  const op = nth(0n, m);
  const dstXloc = nth(1n, m);
  const srcOp = nth(2n, m);
  const immr = nth(3n, m);
  const imms = nth(4n, m);
  const dataMap = al_at(ctx, 1n);
  const locMap = al_at(ctx, 2n);
  const vmap = al_at(ctx, 3n);
  const fr = al_at(ctx, 4n);
  const dg = xaBeA64OpGprId(dstXloc);
  const rd = ((dg >= 0n) ? dg : 16n);
  const sg = xaBeA64OpGprReg(srcOp, locMap, vmap, fr);
  const rs = ((sg >= 0n) ? sg : 16n);
  const st1 = ((sg >= 0n) ? st : xaBeA64LoadOpGpr(srcOp, 16n, locMap, vmap, fr, null, dataMap, st));
  const __th_1 = st1;
  const __th_2 = xaBeA64Emit([op, rd, rs, immr, imms], __th_1);
  return xaBeA64StoreGpr(dstXloc, rd, __th_2);
}

/** Lower a fused `l.shr` + low-bitmask `l.and` directly into a single ARMv8 `ubfx` (`ubfm`) instruction. */
export function xaBeA64EmitFusedUbfx(m: unknown, ctx: unknown, st: unknown): unknown {
  return xaBeA64EmitFusedBfx(cons(sym("ubfm"), m), ctx, st);
}

/** Return true when immediate `op` already encodes directly in one instruction for 64-bit ALU op `op1`. */
export function xaBeA64AluImm1insnP(op1: unknown, op: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(op), sym("imm-i")) && numberp(xaAirVOpArg1(op)) && (!f64p(xaAirVOpArg1(op)))))) {
    return null;
  } else {
    const v = xaAirVOpArg1(op);
    if ((al_equal(op1, "l.add") || al_equal(op1, "l.ptr.add") || al_equal(op1, "l.sub"))) {
      return (
        (al_bool((v >= -4095n)) && al_bool((v <= 4095n))) ||
        (
          al_bool((v >= -16773120n)) &&
          (al_bool((v <= 16773120n)) && al_bool((al_mod(((v < 0n) ? (0n - v) : v), 4096n) === 0n)))
        )
      );
    } else if ((al_equal(op1, "l.and") || al_equal(op1, "l.or") || al_equal(op1, "l.xor"))) {
      return al_bool((!(xaBeA64EncodeBitmask(v) === null)));
    } else {
      return null;
    }
  }
}

/**
 * Match 64-bit constant shift (`l.shl`/`l.shr`/`l.sar`) feeding 64-bit `l.add`/`l.sub`/`l.and`/`l.or`/`l.xor`/`l.ptr.add`
 * whenever at least one operand is in a GPR and `other-op` is not already a 1-instruction immediate.
 */
export function xaBeA64MatchShiftAlu(ins0: unknown, ins1: unknown, useCntM: unknown, locMap: unknown, vmap: unknown, fr: unknown): unknown {
  const op0 = al_str(xaAirInstOp(ins0));
  if ((!(al_equal(op0, "l.shl") || al_equal(op0, "l.shr") || al_equal(op0, "l.sar")))) {
    return null;
  } else {
    const op1 = al_str(xaAirInstOp(ins1));
    const mn = xaBeA64ShiftedAluOp(op1, op0);
    const d0s = xaAirInstDsts(ins0);
    const d1s = xaAirInstDsts(ins1);
    if (((mn === null) || (!(pairp(d0s) && (tail(d0s) === null) && pairp(d1s) && (tail(d1s) === null))))) {
      return null;
    } else {
      const d0 = head(d0s);
      const d1 = head(d1s);
      const vname = xaAirVDstName(d0);
      const a0s = xaAirInstArgs(ins0);
      const shOp = nth(1n, a0s);
      if ((!(al_truthy(xaBeA64Ty64P(xaAirVDstType(d0))) &&
        al_truthy(xaBeA64Ty64P(xaAirVDstType(d1))) &&
        al_equal(xaBeA64UseCntGet(useCntM, vname), 1n) &&
        al_eq(xaAirVOpTag(shOp), sym("imm-i")) &&
        numberp(xaAirVOpArg1(shOp)) &&
        (!f64p(xaAirVOpArg1(shOp)))))) {
        return null;
      } else {
        const a1s = xaAirInstArgs(ins1);
        const x0 = nth(0n, a1s);
        const x1 = nth(1n, a1s);
        const rhsMatch = (al_eq(xaAirVOpTag(x1), sym("var")) && al_equal(xaAirVOpArg1(x1), vname));
        const lhsMatch = (
          al_bool((!al_truthy(rhsMatch))) &&
          (
            al_bool((!(al_equal(op1, "l.sub")))) &&
            (al_eq(xaAirVOpTag(x0), sym("var")) && al_equal(xaAirVOpArg1(x0), vname))
          )
        );
        if ((!(al_truthy(rhsMatch) || al_truthy(lhsMatch)))) {
          return null;
        } else {
          const otherOp = (al_truthy(rhsMatch) ? x0 : x1);
          const srcOp = nth(0n, a0s);
          const og = xaBeA64OpGprReg(otherOp, locMap, vmap, fr);
          const sg = xaBeA64OpGprReg(srcOp, locMap, vmap, fr);
          if ((((og < 0n) && (sg < 0n)) || al_truthy(xaBeA64AluImm1insnP(op1, otherOp)))) {
            return null;
          } else {
            return [
              mn,
              xaBeA64VregLoc(xaAirVDstName(d1), locMap, vmap, fr),
              otherOp,
              og,
              srcOp,
              sg,
              al_mod(xaAirVOpArg1(shOp), 64n)
            ];
          }
        }
      }
    }
  }
}

/** Lower a fused shift + ALU/logical pair into one AArch64 shifted-register instruction. */
export function xaBeA64EmitFusedShiftAlu(m: unknown, ctx: unknown, st: unknown): unknown {
  const mn = nth(0n, m);
  const dstXloc = nth(1n, m);
  const otherOp = nth(2n, m);
  const og = nth(3n, m);
  const srcOp = nth(4n, m);
  const sg = nth(5n, m);
  const cnt = nth(6n, m);
  const dataMap = al_at(ctx, 1n);
  const locMap = al_at(ctx, 2n);
  const vmap = al_at(ctx, 3n);
  const fr = al_at(ctx, 4n);
  const dg = xaBeA64OpGprId(dstXloc);
  const rd = ((dg >= 0n) ? dg : 16n);
  const rn = ((og >= 0n) ? og : 16n);
  const rm = ((sg >= 0n) ? sg : 16n);
  const st1 = ((og < 0n) ? xaBeA64LoadOpGpr(otherOp, 16n, locMap, vmap, fr, null, dataMap, st) : ((sg < 0n) ? xaBeA64LoadOpGpr(srcOp, 16n, locMap, vmap, fr, null, dataMap, st) : st));
  const __th_1 = st1;
  const __th_2 = xaBeA64Emit([mn, rd, rn, rm, cnt], __th_1);
  return xaBeA64StoreGpr(dstXloc, rd, __th_2);
}

/** Match 64-bit `l.mul` feeding 64-bit `l.add` or `l.sub` (as subtrahend) for single-instruction `madd`/`msub`. */
export function xaBeA64MatchMulAddsub(ins0: unknown, ins1: unknown, useCntM: unknown, locMap: unknown, vmap: unknown, fr: unknown): unknown {
  if ((!(al_equal(xaBeA64OpStr(xaAirInstOp(ins0)), "l.mul")))) {
    return null;
  } else {
    const op1 = xaBeA64OpStr(xaAirInstOp(ins1));
    const isAdd = al_equal(op1, "l.add");
    const isSub = (al_bool((!al_truthy(isAdd))) && al_equal(op1, "l.sub"));
    const d0s = xaAirInstDsts(ins0);
    const d1s = xaAirInstDsts(ins1);
    if ((!((al_truthy(isAdd) || al_truthy(isSub)) &&
      pairp(d0s) &&
      (tail(d0s) === null) &&
      pairp(d1s) &&
      (tail(d1s) === null)))) {
      return null;
    } else {
      const d0 = head(d0s);
      const d1 = head(d1s);
      const pname = xaAirVDstName(d0);
      if ((!(al_equal(xaBeA64OpStr(xaAirVDstType(d0)), "i64") &&
        al_equal(xaBeA64OpStr(xaAirVDstType(d1)), "i64") &&
        al_equal(xaBeA64UseCntGet(useCntM, pname), 1n)))) {
        return null;
      } else {
        const a1s = xaAirInstArgs(ins1);
        const x0 = nth(0n, a1s);
        const x1 = nth(1n, a1s);
        const rhsMatch = (al_eq(xaAirVOpTag(x1), sym("var")) && al_equal(xaAirVOpArg1(x1), pname));
        const lhsMatch = (
          al_truthy(isAdd)
            ? (
              al_bool((!al_truthy(rhsMatch))) &&
              (al_eq(xaAirVOpTag(x0), sym("var")) && al_equal(xaAirVOpArg1(x0), pname))
            )
            : null
        );
        if ((!(al_truthy(rhsMatch) || al_truthy(lhsMatch)))) {
          return null;
        } else {
          const a0s = xaAirInstArgs(ins0);
          const opA = nth(0n, a0s);
          const opB = nth(1n, a0s);
          const opC = (al_truthy(rhsMatch) ? x0 : x1);
          const ag = xaBeA64OpGprReg(opA, locMap, vmap, fr);
          const bg = xaBeA64OpGprReg(opB, locMap, vmap, fr);
          const cg = xaBeA64OpGprReg(opC, locMap, vmap, fr);
          const ng = al_wrap((((ag >= 0n) ? 1n : 0n) + al_wrap((((bg >= 0n) ? 1n : 0n) + ((cg >= 0n) ? 1n : 0n)))));
          if ((ng < 2n)) {
            return null;
          } else {
            return [
              (al_truthy(isAdd) ? sym("madd") : sym("msub")),
              xaBeA64VregLoc(xaAirVDstName(d1), locMap, vmap, fr),
              opA,
              ag,
              opB,
              bg,
              opC,
              cg
            ];
          }
        }
      }
    }
  }
}

/** Lower a fused `l.mul` + `l.add`/`l.sub` pair into 1-insn `add-r-lsl`/`sub-r-lsl` (power-of-two factor) or `madd`/`msub`. */
export function xaBeA64EmitFusedMulAddsub(m: unknown, ctx: unknown, st: unknown): unknown {
  const mop = nth(0n, m);
  const dstXloc = nth(1n, m);
  const opA = nth(2n, m);
  const ag = nth(3n, m);
  const opB = nth(4n, m);
  const bg = nth(5n, m);
  const opC = nth(6n, m);
  const cg = nth(7n, m);
  const dataMap = al_at(ctx, 1n);
  const locMap = al_at(ctx, 2n);
  const vmap = al_at(ctx, 3n);
  const fr = al_at(ctx, 4n);
  const dg = xaBeA64OpGprId(dstXloc);
  const rd = ((dg >= 0n) ? dg : 16n);
  const kb = (
    ((ag >= 0n) && (cg >= 0n) && al_eq(xaAirVOpTag(opB), sym("imm-i")))
      ? xaBeA64ImmPow2K(xaAirVOpArg1(opB))
      : -1n
  );
  const ka = (
    ((kb < 0n) && (bg >= 0n) && (cg >= 0n) && al_eq(xaAirVOpTag(opA), sym("imm-i")))
      ? xaBeA64ImmPow2K(xaAirVOpArg1(opA))
      : -1n
  );
  if ((kb > 0n)) {
    const __th_1 = st;
    const __th_2 = xaBeA64Emit(
      [(al_eq(mop, sym("madd")) ? sym("add-r-lsl") : sym("sub-r-lsl")), rd, cg, ag, kb],
      __th_1
    );
    return xaBeA64StoreGpr(dstXloc, rd, __th_2);
  } else if ((ka > 0n)) {
    const __th_1 = st;
    const __th_2 = xaBeA64Emit(
      [(al_eq(mop, sym("madd")) ? sym("add-r-lsl") : sym("sub-r-lsl")), rd, cg, bg, ka],
      __th_1
    );
    return xaBeA64StoreGpr(dstXloc, rd, __th_2);
  } else {
    const ra = ((ag >= 0n) ? ag : 16n);
    const rb = ((bg >= 0n) ? bg : 16n);
    const rc = ((cg >= 0n) ? cg : 16n);
    const st1 = ((ag < 0n) ? xaBeA64LoadOpGpr(opA, 16n, locMap, vmap, fr, null, dataMap, st) : ((bg < 0n) ? xaBeA64LoadOpGpr(opB, 16n, locMap, vmap, fr, null, dataMap, st) : ((cg < 0n) ? xaBeA64LoadOpGpr(opC, 16n, locMap, vmap, fr, null, dataMap, st) : st)));
    const __th_1 = st1;
    const __th_2 = xaBeA64Emit([mop, rd, ra, rb, rc], __th_1);
    return xaBeA64StoreGpr(dstXloc, rd, __th_2);
  }
}

/**
 * Per-instruction entry of the block lowering loop: the 3-instruction 64-bit rotate idiom first
 * (`xa-be-a64-try-rotate`), then the 2-instruction isel fusions of `xa-be-a64-lower-blk-insts-fuse`.
 */
// local
function xaBeA64LowerBlkInstsOp(insts: unknown, i: unknown, n: unknown, bstart: unknown, airFn: unknown, ctx: unknown, st0: unknown, ins: unknown, op0: unknown, c0: unknown): unknown {
  const st = xaBeA64EvMark(ctx, i, xaDwsX64CkptAt(insts, i, st0));
  const rot = (
    ((c0 === 108n) && (al_len(op0) > 2n) && (al_at(op0, 2n) === 115n))
      ? xaBeA64TryRotate(insts, i, n, airFn, ctx, st)
      : null
  );
  if ((rot === null)) {
    return xaBeA64LowerBlkInstsFuse(insts, i, n, bstart, airFn, ctx, st, ins, op0, c0);
  } else {
    return xaBeA64LowerBlkInsts(insts, al_wrap((i + 3n)), n, bstart, airFn, ctx, rot);
  }
}

/** Sequentially lower a block's non-fused instructions, decoding each opcode string once and gating 2-op isel fusions on leading bytes. */
// local
function xaBeA64LowerBlkInstsFuse(insts: unknown, i: unknown, n: unknown, bstart: unknown, airFn: unknown, ctx: unknown, st: unknown, ins: unknown, op0: unknown, c0: unknown): unknown {
  if ((i >= n)) {
    return st;
  } else if ((al_wrap((i + 1n)) < n)) {
    const ins1 = xaAirVInstAt(insts, al_wrap((i + 1n)));
    const op1 = xaBeA64OpStr(xaAirInstOp(ins1));
    const c01 = ((al_len(op1) > 0n) ? al_at(op1, 0n) : 0n);
    if (((c0 === 108n) && (c01 === 108n))) {
      const c20 = ((al_len(op0) > 2n) ? al_at(op0, 2n) : 0n);
      const c21 = ((al_len(op1) > 2n) ? al_at(op1, 2n) : 0n);
      const useCntM = al_at(ctx, 8n);
      const locMap = al_at(ctx, 2n);
      const vmap = al_at(ctx, 3n);
      const fr = al_at(ctx, 4n);
      if (((((c21 === 122n) && al_equal(op1, "l.zext")) || ((c21 === 115n) && al_equal(op1, "l.sext"))) &&
        (c20 === 108n) &&
        (al_equal(op0, "l.load") ||
          al_equal(op0, "l.load.imm") ||
          al_equal(op0, "l.load.vol") ||
          al_equal(op0, "l.load.acq") ||
          al_equal(op0, "l.load.sc") ||
          al_equal(op0, "l.loadx")) &&
        (!(xaBeA64FusibleLoadExtKind(ins, ins1, useCntM) === null)))) {
        const zextP = al_equal(op1, "l.zext");
        const zd0 = head(xaAirInstDsts(ins1));
        const zd0Xloc = xaBeA64VregLoc(xaAirVDstName(zd0), locMap, vmap, fr);
        const dty0 = xaAirVDstType(head(xaAirInstDsts(ins)));
        const st1 = (
          al_equal(op0, "l.loadx")
            ? xaBeA64EmitLoadxEx(zd0Xloc, xaAirInstArgs(ins), dty0, zextP, locMap, vmap, fr, al_at(ctx, 1n), st)
            : xaBeA64EmitLoadEx(
              zd0Xloc,
              xaAirInstArgs(ins),
              dty0,
              (al_equal(op0, "l.load.acq") || al_equal(op0, "l.load.sc")),
              zextP,
              locMap,
              vmap,
              fr,
              al_at(ctx, 1n),
              st
            )
        );
        return xaBeA64LowerBlkInsts(insts, al_wrap((i + 2n)), n, bstart, airFn, ctx, st1);
      } else if (((c21 === 115n) && al_equal(op1, "l.select"))) {
        const csM = xaBeA64MatchCmpSelect(ins, ins1, useCntM, locMap, vmap, fr);
        if ((!(csM === null))) {
          return xaBeA64LowerBlkInsts(insts, al_wrap((i + 2n)), n, bstart, airFn, ctx, xaBeA64EmitFusedCmpSelect(csM, ins, airFn, ctx, st));
        } else {
          const ipos = al_wrap((bstart + al_wrap((2n * al_wrap((i + 1n))))));
          const st1 = xaBeA64LowerInstOp(ins, ipos, airFn, ctx, st, op0, c0);
          return xaBeA64LowerBlkInstsOp(insts, al_wrap((i + 1n)), n, bstart, airFn, ctx, st1, ins1, op1, c01);
        }
      } else if (((c20 === 97n) && (c21 === 115n) && al_equal(op0, "l.and") && al_equal(op1, "l.shr"))) {
        const bfM = xaBeA64MatchAndShrUbfx(ins, ins1, useCntM, locMap, vmap, fr);
        if ((!(bfM === null))) {
          return xaBeA64LowerBlkInsts(insts, al_wrap((i + 2n)), n, bstart, airFn, ctx, xaBeA64EmitFusedBfx(bfM, ctx, st));
        } else {
          const ipos = al_wrap((bstart + al_wrap((2n * al_wrap((i + 1n))))));
          const st1 = xaBeA64LowerInstOp(ins, ipos, airFn, ctx, st, op0, c0);
          return xaBeA64LowerBlkInstsOp(insts, al_wrap((i + 1n)), n, bstart, airFn, ctx, st1, ins1, op1, c01);
        }
      } else if (((c20 === 115n) &&
        (c21 === 115n) &&
        al_equal(op0, "l.shl") &&
        (al_equal(op1, "l.sar") || al_equal(op1, "l.shr")))) {
        const bfM = xaBeA64MatchShlRshBfx(ins, ins1, op1, useCntM, locMap, vmap, fr);
        if ((!(bfM === null))) {
          return xaBeA64LowerBlkInsts(insts, al_wrap((i + 2n)), n, bstart, airFn, ctx, xaBeA64EmitFusedBfx(bfM, ctx, st));
        } else {
          const ipos = al_wrap((bstart + al_wrap((2n * al_wrap((i + 1n))))));
          const st1 = xaBeA64LowerInstOp(ins, ipos, airFn, ctx, st, op0, c0);
          return xaBeA64LowerBlkInstsOp(insts, al_wrap((i + 1n)), n, bstart, airFn, ctx, st1, ins1, op1, c01);
        }
      } else if (((c20 === 115n) &&
        (c21 === 97n) &&
        (al_equal(op0, "l.shr") || al_equal(op0, "l.sar")) &&
        al_equal(op1, "l.and"))) {
        const ubM = xaBeA64MatchUbfx(ins, ins1, useCntM, locMap, vmap, fr);
        if ((!(ubM === null))) {
          return xaBeA64LowerBlkInsts(insts, al_wrap((i + 2n)), n, bstart, airFn, ctx, xaBeA64EmitFusedUbfx(ubM, ctx, st));
        } else {
          const saM = xaBeA64MatchShiftAlu(ins, ins1, useCntM, locMap, vmap, fr);
          if ((!(saM === null))) {
            return xaBeA64LowerBlkInsts(insts, al_wrap((i + 2n)), n, bstart, airFn, ctx, xaBeA64EmitFusedShiftAlu(saM, ctx, st));
          } else {
            const ipos = al_wrap((bstart + al_wrap((2n * al_wrap((i + 1n))))));
            const st1 = xaBeA64LowerInstOp(ins, ipos, airFn, ctx, st, op0, c0);
            return xaBeA64LowerBlkInstsOp(insts, al_wrap((i + 1n)), n, bstart, airFn, ctx, st1, ins1, op1, c01);
          }
        }
      } else if (((c20 === 115n) &&
        (al_equal(op0, "l.shl") || al_equal(op0, "l.shr") || al_equal(op0, "l.sar")) &&
        (al_equal(op1, "l.add") ||
          al_equal(op1, "l.ptr.add") ||
          al_equal(op1, "l.sub") ||
          al_equal(op1, "l.and") ||
          al_equal(op1, "l.or") ||
          al_equal(op1, "l.xor")))) {
        const saM = xaBeA64MatchShiftAlu(ins, ins1, useCntM, locMap, vmap, fr);
        if ((!(saM === null))) {
          return xaBeA64LowerBlkInsts(insts, al_wrap((i + 2n)), n, bstart, airFn, ctx, xaBeA64EmitFusedShiftAlu(saM, ctx, st));
        } else {
          const ipos = al_wrap((bstart + al_wrap((2n * al_wrap((i + 1n))))));
          const st1 = xaBeA64LowerInstOp(ins, ipos, airFn, ctx, st, op0, c0);
          return xaBeA64LowerBlkInstsOp(insts, al_wrap((i + 1n)), n, bstart, airFn, ctx, st1, ins1, op1, c01);
        }
      } else if (((c20 === 109n) && al_equal(op0, "l.mul") && (al_equal(op1, "l.add") || al_equal(op1, "l.sub")))) {
        const maM = xaBeA64MatchMulAddsub(ins, ins1, useCntM, locMap, vmap, fr);
        if ((!(maM === null))) {
          return xaBeA64LowerBlkInsts(insts, al_wrap((i + 2n)), n, bstart, airFn, ctx, xaBeA64EmitFusedMulAddsub(maM, ctx, st));
        } else {
          const ipos = al_wrap((bstart + al_wrap((2n * al_wrap((i + 1n))))));
          const st1 = xaBeA64LowerInstOp(ins, ipos, airFn, ctx, st, op0, c0);
          return xaBeA64LowerBlkInstsOp(insts, al_wrap((i + 1n)), n, bstart, airFn, ctx, st1, ins1, op1, c01);
        }
      } else {
        const ipos = al_wrap((bstart + al_wrap((2n * al_wrap((i + 1n))))));
        const st1 = xaBeA64LowerInstOp(ins, ipos, airFn, ctx, st, op0, c0);
        return xaBeA64LowerBlkInstsOp(insts, al_wrap((i + 1n)), n, bstart, airFn, ctx, st1, ins1, op1, c01);
      }
    } else {
      const ipos = al_wrap((bstart + al_wrap((2n * al_wrap((i + 1n))))));
      const st1 = xaBeA64LowerInstOp(ins, ipos, airFn, ctx, st, op0, c0);
      return xaBeA64LowerBlkInstsOp(insts, al_wrap((i + 1n)), n, bstart, airFn, ctx, st1, ins1, op1, c01);
    }
  } else {
    const ipos = al_wrap((bstart + al_wrap((2n * al_wrap((i + 1n))))));
    return xaBeA64LowerInstOp(ins, ipos, airFn, ctx, st, op0, c0);
  }
}

/** Sequentially lower a block's non-fused instructions, gating 2-op isel fusions in O(1) on opcode strings. */
export function xaBeA64LowerBlkInsts(insts: unknown, i: unknown, n: unknown, bstart: unknown, airFn: unknown, ctx: unknown, st: unknown): unknown {
  if ((i >= n)) {
    return st;
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op0 = xaBeA64OpStr(xaAirInstOp(ins));
    const c0 = ((al_len(op0) > 0n) ? al_at(op0, 0n) : 0n);
    return xaBeA64LowerBlkInstsOp(insts, i, n, bstart, airFn, ctx, st, ins, op0, c0);
  }
}

/**
 * Lower the 64-bit rotate idiom at index i (`xa-air-rotl-match`, both shift halves used only by the combine) as
 * one `ror xd, xn, #(64-k)` (EXTR) from x's register into the destination's (x16 when spilled). Returns the new
 * state, or nil. Writing d two instructions early is safe: only x and the dead halves end their lives in the window.
 */
export function xaBeA64TryRotate(insts: unknown, i: unknown, n: unknown, airFn: unknown, ctx: unknown, st: unknown): unknown {
  const m = xaAirRotlMatch(insts, i, n, xaAirFnValtbl(airFn));
  if (((m === null) ||
    (!(al_equal(xaBeA64UseCntGet(al_at(ctx, 8n), nth(3n, m)), 1n))) ||
    (!(al_equal(xaBeA64UseCntGet(al_at(ctx, 8n), nth(4n, m)), 1n))))) {
    return null;
  } else {
    const locMap = al_at(ctx, 2n);
    const vmap = al_at(ctx, 3n);
    const fr = al_at(ctx, 4n);
    const dXloc = xaBeA64VregLoc(nth(2n, m), locMap, vmap, fr);
    const dg = xaBeA64OpGprId(dXloc);
    const rd = ((dg >= 0n) ? dg : 16n);
    const xg = xaBeA64OpGprId(xaBeA64VregLoc(head(m), locMap, vmap, fr));
    const rn = ((xg >= 0n) ? xg : rd);
    const st1 = (
      (xg >= 0n)
        ? st
        : xaBeA64LoadOpGpr([sym("var"), head(m)], rd, locMap, vmap, fr, null, al_at(ctx, 1n), st)
    );
    const __th_1 = st1;
    const __th_2 = xaBeA64Emit([sym("ror-i64"), rd, rn, al_wrap((64n - nth(1n, m)))], __th_1);
    return xaBeA64StoreGpr(dXloc, rd, __th_2);
  }
}

/**
 * Single-dispatch branch-fusion classifier checking `last-ins` and `br-cond-only-in-term-p` at most once per `br` block.
 * Returns `(cons 'tbz m)`, `(cons 'tst m)`, `(cons 'shc m)`, `'fuse`, or `nil`.
 */
// local
function xaBeA64MatchBrFusion(insts: unknown, ni: unknown, term: unknown, useCntM: unknown, airFn: unknown, ctx: unknown, fromBjoinP: unknown): unknown {
  const targs = xaAirTermArgs(term);
  if (((targs === null) || (!(al_eq(xaAirVOpTag(head(targs)), sym("var")))))) {
    return null;
  } else {
    const cname = xaAirVOpArg1(head(targs));
    const lastIns = xaAirVInstAt(insts, al_wrap((ni - 1n)));
    const lop = xaBeA64OpStr(xaAirInstOp(lastIns));
    const ldsts = xaAirInstDsts(lastIns);
    if ((al_truthy(xaBeA64CmpOpP(lop)) || al_equal(lop, "l.fcmp"))) {
      if ((!(pairp(ldsts) &&
        (tail(ldsts) === null) &&
        al_equal(xaAirVDstName(head(ldsts)), cname) &&
        al_truthy(xaBeA64BrCondOnlyInTermP(cname, targs, useCntM, airFn, al_at(ctx, 7n), fromBjoinP))))) {
        return null;
      } else if (((ni < 2n) || al_equal(lop, "l.fcmp"))) {
        return sym("fuse");
      } else {
        const prevIns = xaAirVInstAt(insts, al_wrap((ni - 2n)));
        const pop = xaBeA64OpStr(xaAirInstOp(prevIns));
        if ((al_equal(pop, "l.and") && (al_equal(lop, "l.eq") || al_equal(lop, "l.ne")))) {
          const tbzM = xaBeA64MatchTbzBrEx(insts, ni, term, useCntM, airFn, al_at(ctx, 7n), fromBjoinP);
          if ((!(tbzM === null))) {
            return cons(sym("tbz"), tbzM);
          } else {
            const tstM = xaBeA64MatchTstBrEx(insts, ni, term, useCntM, ctx, airFn, fromBjoinP);
            if ((!(tstM === null))) {
              return cons(sym("tst"), tstM);
            } else {
              return sym("fuse");
            }
          }
        } else if ((al_equal(pop, "l.shl") || al_equal(pop, "l.shr") || al_equal(pop, "l.sar"))) {
          const shcM = xaBeA64MatchShiftCmpBrEx(insts, ni, term, useCntM, ctx, airFn, fromBjoinP);
          if ((!(shcM === null))) {
            return cons(sym("shc"), shcM);
          } else {
            return sym("fuse");
          }
        } else {
          return sym("fuse");
        }
      }
    } else if ((al_equal(lop, "l.add.ovf") ||
      al_equal(lop, "l.sub.ovf") ||
      al_equal(lop, "l.mul.ovf") ||
      al_equal(lop, "l.add.c") ||
      al_equal(lop, "l.sub.c"))) {
      if ((pairp(ldsts) &&
        pairp(tail(ldsts)) &&
        al_equal(xaAirVDstName(nth(1n, ldsts)), cname) &&
        al_truthy(xaBeA64BrCondOnlyInTermP(cname, targs, useCntM, airFn, al_at(ctx, 7n), fromBjoinP)))) {
        return sym("fuse");
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Emit all blocks in hot-before-cold order with sandbox loop-header fuel checks, handler entries, and branch fusion. */
export function xaBeA64LowerBlksLoop(ord: unknown, airFn: unknown, ctx: unknown, st: unknown): unknown {
  if ((ord === null)) {
    return st;
  } else {
    const bid = head(ord);
    const nextBid = (pairp(tail(ord)) ? head(tail(ord)) : null);
    const blk = xaAirVBlkAt(xaAirFnBlocks(airFn), bid);
    const blbl = xaBeA64BlockLabel(al_at(ctx, 6n), bid);
    const ivinfo = xaAirRaResIvinfo(al_at(ctx, 5n));
    const bsh = (xaAirRaIvinfoBlkSpans(ivinfo).get(bid) ?? null);
    const bstart = ((bsh === null) ? 0n : head(bsh));
    const st0 = xaBeA64Emit([sym("lbl"), blbl], xaBeA64EvMark(ctx, al_wrap((-1n - bid)), st));
    const jmap = ((al_len(ctx) > 11n) ? al_at(ctx, 11n) : null);
    const jlbl = ((jmap === null) ? null : (jmap.get(bid) ?? null));
    const st0a = ((jlbl === null) ? st0 : xaBeA64Emit([sym("lbl"), jlbl], st0));
    const battrs = xaAirBlkAttrs(blk);
    const lhTickP = (
      al_truthy(xaCmodSandboxP(nth(2n, st0a)))
        ? (
          pairp(battrs)
            ? (
              al_truthy(xaAirVHasAttrP(battrs, "loop-header"))
                ? al_bool((!(al_truthy(xaAirVHasAttrP(xaAirFnAttrs(airFn), "noguard")))))
                : null
            )
            : null
        )
        : null
    );
    const st0b = (al_truthy(lhTickP) ? xaBeA64EmitSbFuel(st0a) : st0a);
    const handlerP = (pairp(battrs) ? xaAirVHasAttrP(battrs, "handler") : null);
    const st1 = (al_truthy(handlerP) ? xaBeA64EmitHandlerEntry(blk, ctx, st0b) : st0b);
    const insts = xaAirBlkInsts(blk);
    const ni = xaAirVNinsts(insts);
    const origTerm = xaAirBlkTerm(blk);
    const bjoinM = al_at(ctx, 9n);
    const term = ((bjoinM === null) ? origTerm : xaBeA64NormTermBjoin(origTerm, bjoinM));
    const fromBjoinP = al_bool((!(al_eq(term, origTerm))));
    const bfus = (
      ((ni > 0n) && (!(term === null)) && al_equal(xaBeA64OpStr(xaAirTermOp(term)), "br"))
        ? xaBeA64MatchBrFusion(insts, ni, term, al_at(ctx, 8n), airFn, ctx, fromBjoinP)
        : null
    );
    const emitN = (pairp(bfus) ? al_wrap((ni - 2n)) : (al_eq(bfus, sym("fuse")) ? al_wrap((ni - 1n)) : ni));
    const st2 = xaBeA64EvMark(ctx, ni, xaDwsA64CkptEnd(insts, emitN, term, xaBeA64LowerBlkInsts(insts, 0n, emitN, bstart, airFn, ctx, st1)));
    const st3 = (pairp(bfus) ? (() => {
      const fk = head(bfus);
      const fm = tail(bfus);
      if (al_eq(fk, sym("tbz"))) {
        return xaBeA64LowerTbzBr(nth(0n, fm), nth(1n, fm), nth(2n, fm), bid, term, nextBid, airFn, ctx, st2);
      } else if (al_eq(fk, sym("tst"))) {
        return xaBeA64LowerTstBr(fm, bid, term, nextBid, airFn, ctx, st2);
      } else {
        return xaBeA64LowerShiftCmpBr(fm, bid, term, nextBid, airFn, ctx, st2);
      }
    })() : (al_eq(bfus, sym("fuse")) ? xaBeA64LowerFusedBr(bid, xaAirVInstAt(insts, al_wrap((ni - 1n))), term, nextBid, airFn, ctx, st2) : xaBeA64LowerTerm(bid, term, nextBid, airFn, ctx, st2)));
    return xaBeA64LowerBlksLoop(tail(ord), airFn, ctx, st3);
  }
}

/**
 * `st` with the evidence marker `(air-mark k)` on both code streams when `ctx` records AIR emission ranges for the
 * dump evidence (slot 15): `k >= 0` opens instruction `k` of the current block (the terminator is `k = ninsts`),
 * `k < 0` opens block `-1 - k`. xa-be-a64-ev-strip removes every marker before the post-emission passes.
 */
export function xaBeA64EvMark(ctx: unknown, k: unknown, st: unknown): unknown {
  if (((al_len(ctx) > 15n) && (!(al_at(ctx, 15n) === null)))) {
    const m = [sym("air-mark"), k];
    return cons(cons(m, head(st)), cons(cons(m, head(tail(st))), tail(tail(st))));
  } else {
    return st;
  }
}

/** Defer non-entry `cold` blocks after hot blocks to improve I-cache locality and keep branches short. */
export function xaBeA64PartitionColdOrderEx(ord: unknown, blks: unknown, bjoinM: unknown, hotAcc: unknown, coldAcc: unknown): unknown {
  if ((ord === null)) {
    return xaAppendFast(reverse(hotAcc), reverse(coldAcc));
  } else {
    const bid = head(ord);
    const blk = xaAirVBlkAt(blks, bid);
    const top = xaAirInstOp(xaAirBlkTerm(blk));
    const coldP = (
      (!(bid === 0n))
        ? al_or(
          (pairp(xaAirBlkAttrs(blk)) ? xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold") : null),
          () => (
            al_eq(top, sym("trap")) ||
            (
              al_equal(top, "trap") ||
              (
                al_eq(top, sym("unreachable")) ||
                (
                  al_equal(top, "unreachable") ||
                  (al_bool((!(bjoinM === null))) && al_bool(bjoinM.has(xaAirBlkName(blk))))
                )
              )
            )
          )
        )
        : null
    );
    if (al_truthy(coldP)) {
      return xaBeA64PartitionColdOrderEx(tail(ord), blks, bjoinM, hotAcc, cons(bid, coldAcc));
    } else {
      return xaBeA64PartitionColdOrderEx(tail(ord), blks, bjoinM, cons(bid, hotAcc), coldAcc);
    }
  }
}

/** Partition RA block order with cold blocks deferred and no boolean-join cold overrides. */
export function xaBeA64PartitionColdOrder(ord: unknown, blks: unknown, hotAcc: unknown, coldAcc: unknown): unknown {
  return xaBeA64PartitionColdOrderEx(ord, blks, null, hotAcc, coldAcc);
}

/** Reserve one contiguous integer label range for `n` blocks, avoiding `n` HAMT insertions. */
export function xaBeA64ReserveBlkLbls(n: unknown, cmod: unknown): unknown {
  const rest = tail(cmod);
  const ids = tail(rest);
  const base = head(ids);
  return cons(base, cons(head(cmod), cons(head(rest), cons(al_wrap((base + n)), tail(ids)))));
}

/** Resolve a block id by addition on the contiguous native path, falling back to map lookup for direct fixtures. */
export function xaBeA64BlockLabel(labels: unknown, bid: unknown): unknown {
  if (numberp(labels)) {
    if ((bid === null)) {
      return null;
    } else {
      return al_wrap((labels + bid));
    }
  } else {
    return (labels.get(bid) ?? null);
  }
}

/** Pre-allocate a unique local label for every block id in the function. */
export function xaBeA64AllocBlkLbls(i: unknown, n: unknown, lblMap: unknown, cmod: unknown): unknown {
  if ((i >= n)) {
    return cons(lblMap, cmod);
  } else {
    const lp = xaCmodLabel(".Lb_", cmod);
    return xaBeA64AllocBlkLbls(al_wrap((i + 1n)), n, mapPut(lblMap, i, head(lp)), tail(lp));
  }
}

/** Check that an IR immediate operand is an exact fixnum (rejecting floats and out-of-range BigInts). */
export function xaBeA64ChkFxP(x: unknown): unknown {
  return (numberp(x) ? ((!f64p(x)) ? xaBeA64FixnumFits(x) : null) : null);
}

/** Validate that an IR register operand is an integer in 0..31. */
export function xaBeA64ChkReg31P(r: unknown): unknown {
  return (al_truthy(xaBeA64ChkFxP(r)) ? (al_bool((r >= 0n)) && al_bool((r <= 31n))) : null);
}

/** Validate that an IR GPR operand is in 0..30 (rejecting SP/XZR=31 where disallowed, e.g. `cbz`/`tbz`). */
export function xaBeA64ChkGpr30P(r: unknown): unknown {
  return (al_truthy(xaBeA64ChkFxP(r)) ? (al_bool((r >= 0n)) && al_bool((r <= 30n))) : null);
}

/** Validate that a condition code string is a legal ARMv8 condition mnemonic. */
export function xaBeA64ChkCcP(cc: unknown): unknown {
  return (
    stringp(cc) &&
    (
      al_equal(cc, "eq") ||
      (
        al_equal(cc, "e") ||
        (
          al_equal(cc, "ne") ||
          (
            al_equal(cc, "cs") ||
            (
              al_equal(cc, "hs") ||
              (
                al_equal(cc, "ae") ||
                (
                  al_equal(cc, "cc") ||
                  (
                    al_equal(cc, "lo") ||
                    (
                      al_equal(cc, "b") ||
                      (
                        al_equal(cc, "mi") ||
                        (
                          al_equal(cc, "s") ||
                          (
                            al_equal(cc, "pl") ||
                            (
                              al_equal(cc, "ns") ||
                              (
                                al_equal(cc, "vs") ||
                                (
                                  al_equal(cc, "o") ||
                                  (
                                    al_equal(cc, "vc") ||
                                    (
                                      al_equal(cc, "no") ||
                                      (
                                        al_equal(cc, "hi") ||
                                        (
                                          al_equal(cc, "a") ||
                                          (
                                            al_equal(cc, "ls") ||
                                            (
                                              al_equal(cc, "be") ||
                                              (
                                                al_equal(cc, "ge") ||
                                                (
                                                  al_equal(cc, "lt") ||
                                                  (
                                                    al_equal(cc, "l") ||
                                                    (al_equal(cc, "gt") || (al_equal(cc, "g") || (al_equal(cc, "le") || al_equal(cc, "al"))))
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

/**
 * Validate one emitted AArch64 IR instruction's mnemonic, register ranges, immediate widths,
 * scaled alignment, and ARMv8 constraints (such as `stlxr` status reg != value/base reg).
 */
export function xaBeA64ChkOneInst(ins: unknown, idx: unknown, errs: unknown): unknown {
  if ((!pairp(ins))) {
    return cons(("non-pair A64 IR instruction at #" + al_str(idx)), errs);
  } else {
    const op = head(ins);
    switch (op) {
      case sym("lbl"):
      {
        if ((nth(1n, ins) === null)) {
          return cons(("missing label name at #" + al_str(idx)), errs);
        } else {
          return errs;
        }
      }
      case sym("movz"):
      case sym("movk"):
      case sym("movn"):
      {
        if ((al_truthy(xaBeA64ChkReg31P(nth(1n, ins))) &&
          al_truthy(xaBeA64ChkFxP(nth(2n, ins))) &&
          (nth(2n, ins) >= 0n) &&
          (nth(2n, ins) <= 65535n) &&
          al_truthy(xaBeA64ChkFxP(nth(3n, ins))) &&
          (nth(3n, ins) >= 0n) &&
          (nth(3n, ins) <= 3n))) {
          return errs;
        } else {
          return cons(("invalid movw operand at #" + al_str(idx)), errs);
        }
      }
      case sym("mov-rr"):
      case sym("mvn-r"):
      case sym("neg-r"):
      case sym("clz"):
      case sym("rbit"):
      case sym("rev"):
      case sym("rev32"):
      case sym("fsqrt-d"):
      case sym("frintm-d"):
      case sym("frintp-d"):
      case sym("frintz-d"):
      case sym("fmov-dd"):
      case sym("fmov-dx"):
      case sym("fmov-xd"):
      case sym("scvtf-dx"):
      case sym("fcvtzs-xd"):
      case sym("fsqrt-s"):
      case sym("fmov-ss"):
      case sym("fmov-sx"):
      case sym("fmov-xs"):
      case sym("fcvt-ds"):
      case sym("fcvt-sd"):
      case sym("fcvt-sh"):
      case sym("fcvt-hs"):
      case sym("cnt-8b"):
      case sym("addv-8b"):
      case sym("ldar-x"):
      case sym("stlr-x"):
      case sym("ldar-w"):
      case sym("stlr-w"):
      case sym("ldar-h"):
      case sym("stlr-h"):
      case sym("ldar-b"):
      case sym("stlr-b"):
      case sym("ldaxr-x"):
      case sym("ldaxr-w"):
      case sym("ldaxr-h"):
      case sym("ldaxr-b"):
      case sym("fcmp-d"):
      case sym("fcmp-s"):
      case sym("cmp-r"):
      case sym("cmp-sp"):
      case sym("cmp-r-asr63"):
      case sym("tst-r"):
      {
        if ((al_truthy(xaBeA64ChkReg31P(nth(1n, ins))) && al_truthy(xaBeA64ChkReg31P(nth(2n, ins))))) {
          return errs;
        } else {
          return cons(("invalid 2-reg operand at #" + al_str(idx)), errs);
        }
      }
      case sym("stlxr-x"):
      case sym("stlxr-w"):
      case sym("stlxr-h"):
      case sym("stlxr-b"):
      {
        if ((al_truthy(xaBeA64ChkReg31P(nth(1n, ins))) &&
          al_truthy(xaBeA64ChkReg31P(nth(2n, ins))) &&
          al_truthy(xaBeA64ChkReg31P(nth(3n, ins))) &&
          (!(nth(1n, ins) === nth(2n, ins))) &&
          (!(nth(1n, ins) === nth(3n, ins))))) {
          return errs;
        } else {
          return cons(("invalid stlxr operand at #" + al_str(idx)), errs);
        }
      }
      case sym("add-r"):
      case sym("adds-r"):
      case sym("sub-r"):
      case sym("subs-r"):
      case sym("add-ext"):
      case sym("sub-ext"):
      case sym("and-r"):
      case sym("bic-r"):
      case sym("orr-r"):
      case sym("eor-r"):
      case sym("orn-r"):
      case sym("mul"):
      case sym("smulh"):
      case sym("umulh"):
      case sym("sdiv"):
      case sym("udiv"):
      case sym("udiv32"):
      case sym("lslv"):
      case sym("lsrv"):
      case sym("asrv"):
      case sym("rorv"):
      case sym("rorv32"):
      case sym("fadd-d"):
      case sym("fsub-d"):
      case sym("fmul-d"):
      case sym("fdiv-d"):
      case sym("fadd-s"):
      case sym("fsub-s"):
      case sym("fmul-s"):
      case sym("fdiv-s"):
      case sym("crc32cb"):
      case sym("crc32ch"):
      case sym("crc32cw"):
      case sym("crc32cx"):
      case sym("v-sha1c"):
      case sym("v-sha1p"):
      case sym("v-sha1m"):
      case sym("v-sha1su0"):
      case sym("v-sha256h"):
      case sym("v-sha256h2"):
      case sym("v-sha256su1"):
      case sym("casal-x"):
      case sym("casal-w"):
      case sym("casal-h"):
      case sym("casal-b"):
      case sym("ldaddal-x"):
      case sym("ldaddal-w"):
      case sym("ldaddal-h"):
      case sym("ldaddal-b"):
      case sym("swpal-x"):
      case sym("swpal-w"):
      case sym("swpal-h"):
      case sym("swpal-b"):
      case sym("ldsetal-x"):
      case sym("ldsetal-w"):
      case sym("ldclral-x"):
      case sym("ldclral-w"):
      {
        if ((al_truthy(xaBeA64ChkReg31P(nth(1n, ins))) &&
          al_truthy(xaBeA64ChkReg31P(nth(2n, ins))) &&
          al_truthy(xaBeA64ChkReg31P(nth(3n, ins))))) {
          return errs;
        } else {
          return cons(("invalid 3-reg operand at #" + al_str(idx)), errs);
        }
      }
      case sym("add-r-lsl"):
      case sym("add-r-lsr"):
      case sym("add-r-asr"):
      case sym("sub-r-lsl"):
      case sym("sub-r-lsr"):
      case sym("sub-r-asr"):
      case sym("and-r-lsl"):
      case sym("and-r-lsr"):
      case sym("and-r-asr"):
      case sym("orr-r-lsl"):
      case sym("orr-r-lsr"):
      case sym("orr-r-asr"):
      case sym("eor-r-lsl"):
      case sym("eor-r-lsr"):
      case sym("eor-r-asr"):
      {
        if ((al_truthy(xaBeA64ChkReg31P(nth(1n, ins))) &&
          al_truthy(xaBeA64ChkReg31P(nth(2n, ins))) &&
          al_truthy(xaBeA64ChkReg31P(nth(3n, ins))) &&
          al_truthy(xaBeA64ChkFxP(nth(4n, ins))) &&
          (nth(4n, ins) >= 0n) &&
          (nth(4n, ins) <= 63n))) {
          return errs;
        } else {
          return cons(("invalid shifted 3-reg operand at #" + al_str(idx)), errs);
        }
      }
      case sym("cmp-r-lsl"):
      case sym("cmp-r-lsr"):
      case sym("cmp-r-asr"):
      case sym("tst-r-lsl"):
      case sym("tst-r-lsr"):
      case sym("tst-r-asr"):
      {
        if ((al_truthy(xaBeA64ChkReg31P(nth(1n, ins))) &&
          al_truthy(xaBeA64ChkReg31P(nth(2n, ins))) &&
          al_truthy(xaBeA64ChkFxP(nth(3n, ins))) &&
          (nth(3n, ins) >= 0n) &&
          (nth(3n, ins) <= 63n))) {
          return errs;
        } else {
          return cons(("invalid shifted cmp/tst operand at #" + al_str(idx)), errs);
        }
      }
      case sym("msub"):
      case sym("madd"):
      case sym("fmadd-d"):
      case sym("fmadd-s"):
      case sym("fmsub-d"):
      case sym("fmsub-s"):
      {
        if ((al_truthy(xaBeA64ChkReg31P(nth(1n, ins))) &&
          al_truthy(xaBeA64ChkReg31P(nth(2n, ins))) &&
          al_truthy(xaBeA64ChkReg31P(nth(3n, ins))) &&
          al_truthy(xaBeA64ChkReg31P(nth(4n, ins))))) {
          return errs;
        } else {
          return cons(("invalid 4-reg operand at #" + al_str(idx)), errs);
        }
      }
      case sym("add-i"):
      case sym("add-i12"):
      case sym("sub-i"):
      case sym("sub-i12"):
      case sym("adds-i"):
      case sym("adds-i12"):
      case sym("subs-i"):
      case sym("subs-i12"):
      {
        if ((al_truthy(xaBeA64ChkReg31P(nth(1n, ins))) &&
          al_truthy(xaBeA64ChkReg31P(nth(2n, ins))) &&
          al_truthy(xaBeA64ChkFxP(nth(3n, ins))) &&
          (nth(3n, ins) >= 0n) &&
          (nth(3n, ins) <= 4095n))) {
          return errs;
        } else {
          return cons(("invalid imm12 operand at #" + al_str(idx)), errs);
        }
      }
      case sym("cmp-i"):
      case sym("cmp-i12"):
      case sym("cmn-i"):
      case sym("cmn-i12"):
      {
        if ((al_truthy(xaBeA64ChkReg31P(nth(1n, ins))) &&
          al_truthy(xaBeA64ChkFxP(nth(2n, ins))) &&
          (nth(2n, ins) >= 0n) &&
          (nth(2n, ins) <= 4095n))) {
          return errs;
        } else {
          return cons(("invalid cmp-i operand at #" + al_str(idx)), errs);
        }
      }
      case sym("ccmp-i"):
      {
        if ((al_truthy(xaBeA64ChkReg31P(nth(1n, ins))) &&
          al_truthy(xaBeA64ChkFxP(nth(2n, ins))) &&
          (nth(2n, ins) >= 0n) &&
          (nth(2n, ins) <= 31n) &&
          al_truthy(xaBeA64ChkFxP(nth(3n, ins))) &&
          (nth(3n, ins) >= 0n) &&
          (nth(3n, ins) <= 15n) &&
          al_truthy(xaBeA64ChkCcP(nth(4n, ins))))) {
          return errs;
        } else {
          return cons(("invalid ccmp-i operand at #" + al_str(idx)), errs);
        }
      }
      case sym("ror-i32"):
      {
        if ((al_truthy(xaBeA64ChkReg31P(nth(1n, ins))) &&
          al_truthy(xaBeA64ChkReg31P(nth(2n, ins))) &&
          al_truthy(xaBeA64ChkFxP(nth(3n, ins))) &&
          (nth(3n, ins) >= 0n) &&
          (nth(3n, ins) <= 31n))) {
          return errs;
        } else {
          return cons(("invalid ror-i32 operand at #" + al_str(idx)), errs);
        }
      }
      case sym("ror-i64"):
      {
        if ((al_truthy(xaBeA64ChkReg31P(nth(1n, ins))) &&
          al_truthy(xaBeA64ChkReg31P(nth(2n, ins))) &&
          al_truthy(xaBeA64ChkFxP(nth(3n, ins))) &&
          (nth(3n, ins) >= 0n) &&
          (nth(3n, ins) <= 63n))) {
          return errs;
        } else {
          return cons(("invalid ror-i64 operand at #" + al_str(idx)), errs);
        }
      }
      case sym("and-bm"):
      case sym("orr-bm"):
      case sym("eor-bm"):
      case sym("and-bm0"):
      case sym("orr-bm0"):
      case sym("eor-bm0"):
      case sym("ubfm"):
      case sym("sbfm"):
      {
        if ((al_truthy(xaBeA64ChkReg31P(nth(1n, ins))) &&
          al_truthy(xaBeA64ChkReg31P(nth(2n, ins))) &&
          al_truthy(xaBeA64ChkFxP(nth(3n, ins))) &&
          (nth(3n, ins) >= 0n) &&
          (nth(3n, ins) <= 63n) &&
          al_truthy(xaBeA64ChkFxP(nth(4n, ins))) &&
          (nth(4n, ins) >= 0n) &&
          (nth(4n, ins) <= 63n))) {
          return errs;
        } else {
          return cons(("invalid bitfield operand at #" + al_str(idx)), errs);
        }
      }
      case sym("tst-bm"):
      case sym("tst-bm0"):
      {
        if ((al_truthy(xaBeA64ChkReg31P(nth(1n, ins))) &&
          al_truthy(xaBeA64ChkFxP(nth(2n, ins))) &&
          (nth(2n, ins) >= 0n) &&
          (nth(2n, ins) <= 63n) &&
          al_truthy(xaBeA64ChkFxP(nth(3n, ins))) &&
          (nth(3n, ins) >= 0n) &&
          (nth(3n, ins) <= 63n))) {
          return errs;
        } else {
          return cons(("invalid tst-bm operand at #" + al_str(idx)), errs);
        }
      }
      case sym("csel"):
      case sym("csinc"):
      case sym("csinv"):
      case sym("csneg"):
      case sym("fcsel-d"):
      {
        if ((al_truthy(xaBeA64ChkReg31P(nth(1n, ins))) &&
          al_truthy(xaBeA64ChkReg31P(nth(2n, ins))) &&
          al_truthy(xaBeA64ChkReg31P(nth(3n, ins))) &&
          al_truthy(xaBeA64ChkCcP(nth(4n, ins))))) {
          return errs;
        } else {
          return cons(("invalid csel operand at #" + al_str(idx)), errs);
        }
      }
      case sym("cset"):
      {
        if ((al_truthy(xaBeA64ChkReg31P(nth(1n, ins))) && al_truthy(xaBeA64ChkCcP(nth(2n, ins))))) {
          return errs;
        } else {
          return cons(("invalid cset operand at #" + al_str(idx)), errs);
        }
      }
      case sym("ldur-x"):
      case sym("stur-x"):
      case sym("ldur-w"):
      case sym("stur-w"):
      case sym("ldursw-x"):
      case sym("ldur-h"):
      case sym("stur-h"):
      case sym("ldursh-x"):
      case sym("ldur-b"):
      case sym("stur-b"):
      case sym("ldursb-x"):
      case sym("ldur-d"):
      case sym("stur-d"):
      case sym("ldur-s"):
      case sym("stur-s"):
      case sym("ldur-q"):
      case sym("stur-q"):
      {
        if ((al_truthy(xaBeA64ChkReg31P(nth(1n, ins))) &&
          al_truthy(xaBeA64ChkReg31P(nth(2n, ins))) &&
          al_truthy(xaBeA64ChkFxP(nth(3n, ins))) &&
          (nth(3n, ins) >= -256n) &&
          (nth(3n, ins) <= 255n))) {
          return errs;
        } else {
          return cons(("invalid unscaled mem simm9 operand at #" + al_str(idx)), errs);
        }
      }
      case sym("ldr-x"):
      case sym("str-x"):
      case sym("ldr-w"):
      case sym("str-w"):
      case sym("ldrsw-x"):
      case sym("ldr-h"):
      case sym("str-h"):
      case sym("ldrsh-x"):
      case sym("ldr-b"):
      case sym("str-b"):
      case sym("ldrsb-x"):
      case sym("ldr-d"):
      case sym("str-d"):
      case sym("ldr-s"):
      case sym("str-s"):
      case sym("ldr-q"):
      case sym("str-q"):
      {
        const sc = ((al_eq(op, sym("ldr-x")) ||
          al_eq(op, sym("str-x")) ||
          al_eq(op, sym("ldr-d")) ||
          al_eq(op, sym("str-d"))) ? 8n : ((al_eq(op, sym("ldr-w")) ||
          al_eq(op, sym("str-w")) ||
          al_eq(op, sym("ldrsw-x")) ||
          al_eq(op, sym("ldr-s")) ||
          al_eq(op, sym("str-s"))) ? 4n : ((al_eq(op, sym("ldr-h")) || al_eq(op, sym("str-h")) || al_eq(op, sym("ldrsh-x"))) ? 2n : ((al_eq(op, sym("ldr-q")) || al_eq(op, sym("str-q"))) ? 16n : 1n))));
        if ((al_truthy(xaBeA64ChkReg31P(nth(1n, ins))) &&
          al_truthy(xaBeA64ChkReg31P(nth(2n, ins))) &&
          al_truthy(xaBeA64ChkFxP(nth(3n, ins))) &&
          (nth(3n, ins) >= 0n) &&
          (nth(3n, ins) <= al_wrap((4095n * sc))) &&
          (al_mod(nth(3n, ins), sc) === 0n))) {
          return errs;
        } else {
          return cons(("invalid scaled mem operand at #" + al_str(idx)), errs);
        }
      }
      case sym("ldr-rx"):
      case sym("str-rx"):
      case sym("ldr-rw"):
      case sym("str-rw"):
      case sym("ldrsw-rx"):
      case sym("ldr-rh"):
      case sym("str-rh"):
      case sym("ldrsh-rx"):
      case sym("ldr-rb"):
      case sym("str-rb"):
      case sym("ldrsb-rx"):
      case sym("ldr-rd"):
      case sym("str-rd"):
      case sym("ldr-rs"):
      case sym("str-rs"):
      case sym("ldr-rq"):
      case sym("str-rq"):
      {
        if ((al_truthy(xaBeA64ChkReg31P(nth(1n, ins))) &&
          al_truthy(xaBeA64ChkReg31P(nth(2n, ins))) &&
          al_truthy(xaBeA64ChkReg31P(nth(3n, ins))) &&
          al_truthy(xaBeA64ChkFxP(nth(4n, ins))) &&
          ((nth(4n, ins) === 0n) || (nth(4n, ins) === 1n)))) {
          return errs;
        } else {
          return cons(("invalid reg-offset mem operand at #" + al_str(idx)), errs);
        }
      }
      default:
      {
        return xaBeA64ChkOneInstG2(ins, idx, errs, op);
      }
    }
  }
}

/**
 * Dispatch group 2 of `xa-be-a64-chk-one-inst` covering the `stp-pre stp-off stp-d-off stp-q-off` through `v-movi0` arms, split out to
 * respect the function size cap; it also holds the original fallback.
 */
// local
function xaBeA64ChkOneInstG2(ins: unknown, idx: unknown, errs: unknown, op: unknown): unknown {
  switch (op) {
    case sym("stp-pre"):
    case sym("stp-off"):
    case sym("stp-d-off"):
    case sym("stp-q-off"):
    {
      if ((al_truthy(xaBeA64ChkReg31P(nth(1n, ins))) &&
        al_truthy(xaBeA64ChkReg31P(nth(2n, ins))) &&
        al_truthy(xaBeA64ChkReg31P(nth(3n, ins))) &&
        al_truthy(xaBeA64ChkFxP(nth(4n, ins))) &&
        (nth(4n, ins) >= -64n) &&
        (nth(4n, ins) <= 63n))) {
        return errs;
      } else {
        return cons(("invalid stp pair operand at #" + al_str(idx)), errs);
      }
    }
    case sym("ldp-post"):
    case sym("ldp-off"):
    case sym("ldp-d-off"):
    case sym("ldp-q-off"):
    {
      if ((al_truthy(xaBeA64ChkReg31P(nth(1n, ins))) &&
        al_truthy(xaBeA64ChkReg31P(nth(2n, ins))) &&
        (!(al_equal(nth(1n, ins), nth(2n, ins)))) &&
        al_truthy(xaBeA64ChkReg31P(nth(3n, ins))) &&
        al_truthy(xaBeA64ChkFxP(nth(4n, ins))) &&
        (nth(4n, ins) >= -64n) &&
        (nth(4n, ins) <= 63n))) {
        return errs;
      } else {
        return cons(("invalid ldp pair operand at #" + al_str(idx)), errs);
      }
    }
    case sym("b"):
    case sym("bl"):
    {
      if ((nth(1n, ins) === null)) {
        return cons(("missing branch target at #" + al_str(idx)), errs);
      } else {
        return errs;
      }
    }
    case sym("bcond"):
    {
      if ((al_truthy(xaBeA64ChkCcP(nth(1n, ins))) && (!(nth(2n, ins) === null)))) {
        return errs;
      } else {
        return cons(("invalid bcond operand at #" + al_str(idx)), errs);
      }
    }
    case sym("cbz"):
    case sym("cbnz"):
    {
      if ((al_truthy(xaBeA64ChkGpr30P(nth(1n, ins))) && (!(nth(2n, ins) === null)))) {
        return errs;
      } else {
        return cons(("invalid cbz/cbnz operand at #" + al_str(idx)), errs);
      }
    }
    case sym("tbz"):
    case sym("tbnz"):
    {
      if ((al_truthy(xaBeA64ChkGpr30P(nth(1n, ins))) &&
        al_truthy(xaBeA64ChkFxP(nth(2n, ins))) &&
        (nth(2n, ins) >= 0n) &&
        (nth(2n, ins) <= 63n) &&
        (!(nth(3n, ins) === null)))) {
        return errs;
      } else {
        return cons(("invalid tbz/tbnz operand at #" + al_str(idx)), errs);
      }
    }
    case sym("adr-lbl"):
    {
      if ((al_truthy(xaBeA64ChkReg31P(nth(1n, ins))) && (!(nth(2n, ins) === null)))) {
        return errs;
      } else {
        return cons(("invalid adr-lbl operand at #" + al_str(idx)), errs);
      }
    }
    case sym("adr-lbl-add"):
    {
      if ((al_truthy(xaBeA64ChkGpr30P(nth(1n, ins))) &&
        (!(nth(2n, ins) === null)) &&
        al_truthy(xaBeA64ChkFxP(nth(3n, ins))) &&
        (nth(3n, ins) >= 0n) &&
        (nth(3n, ins) <= 7n))) {
        return errs;
      } else {
        return cons(("invalid adr-lbl-add operand at #" + al_str(idx)), errs);
      }
    }
    case sym("adr-ldr-x"):
    {
      if ((al_truthy(xaBeA64ChkGpr30P(nth(1n, ins))) && (!(nth(2n, ins) === null)))) {
        return errs;
      } else {
        return cons(("invalid adr-ldr-x operand at #" + al_str(idx)), errs);
      }
    }
    case sym("adr-str-x"):
    {
      if ((al_truthy(xaBeA64ChkReg31P(nth(1n, ins))) &&
        al_truthy(xaBeA64ChkGpr30P(nth(2n, ins))) &&
        (!(al_equal(nth(1n, ins), nth(2n, ins)))) &&
        (!(nth(3n, ins) === null)))) {
        return errs;
      } else {
        return cons(("invalid adr-str-x operand at #" + al_str(idx)), errs);
      }
    }
    case sym("br"):
    case sym("blr"):
    case sym("msr-tpidr"):
    case sym("mrs-tpidr"):
    case sym("mrs-cntvct"):
    case sym("dc-cvau"):
    case sym("dc-cvac"):
    case sym("dc-civac"):
    case sym("dc-ivac"):
    case sym("ic-ivau"):
    case sym("mrs-ctr-el0"):
    {
      if (al_truthy(xaBeA64ChkReg31P(nth(1n, ins)))) {
        return errs;
      } else {
        return cons(("invalid single-reg operand at #" + al_str(idx)), errs);
      }
    }
    case sym("mrs-sysreg"):
    case sym("msr-sysreg"):
    {
      if ((al_truthy(xaBeA64ChkReg31P(nth(1n, ins))) &&
        al_truthy(xaBeA64ChkFxP(nth(2n, ins))) &&
        (nth(2n, ins) >= 0n) &&
        (nth(2n, ins) <= 32767n))) {
        return errs;
      } else {
        return cons(("invalid sysreg operand at #" + al_str(idx)), errs);
      }
    }
    case sym("ret"):
    case sym("nop"):
    case sym("align8"):
    case sym("align16"):
    case sym("align32"):
    case sym("dmb-oshld"):
    case sym("dmb-osh"):
    case sym("dmb-ishld"):
    case sym("dmb-ish"):
    case sym("dsb-ish"):
    case sym("dsb-ishst"):
    case sym("dsb-sy"):
    case sym("isb"):
    case sym("wfi"):
    case sym("yield"):
    case sym("clrex"):
    {
      return errs;
    }
    case sym("svc"):
    case sym("hvc"):
    case sym("smc"):
    case sym("brk"):
    {
      if ((al_truthy(xaBeA64ChkFxP(nth(1n, ins))) && (nth(1n, ins) >= 0n) && (nth(1n, ins) <= 65535n))) {
        return errs;
      } else {
        return cons(("invalid svc/brk imm at #" + al_str(idx)), errs);
      }
    }
    case sym("v-add"):
    case sym("v-sub"):
    case sym("v-mul"):
    case sym("v-mla"):
    case sym("v-smin"):
    case sym("v-smax"):
    case sym("v-cmeq"):
    case sym("v-cmgt"):
    case sym("v-fadd"):
    case sym("v-fsub"):
    case sym("v-fmul"):
    case sym("v-fdiv"):
    case sym("v-fmla"):
    case sym("v-fmls"):
    case sym("v-fcmeq"):
    case sym("v-fcmgt"):
    case sym("v-orr"):
    case sym("v-and"):
    case sym("v-eor"):
    case sym("v-bsl"):
    {
      if ((al_truthy(xaBeA64ChkVArrP(op, nth(1n, ins))) &&
        al_truthy(xaBeA64ChkReg31P(nth(2n, ins))) &&
        al_truthy(xaBeA64ChkReg31P(nth(3n, ins))) &&
        al_truthy(xaBeA64ChkReg31P(nth(4n, ins))))) {
        return errs;
      } else {
        return cons(("invalid NEON 3-reg operand at #" + al_str(idx)), errs);
      }
    }
    case sym("v-smull-h8"):
    case sym("v-smull2-h8"):
    case sym("v-smull-s4"):
    case sym("v-smull2-s4"):
    case sym("v-addp-s4"):
    case sym("v-sdot-s4"):
    case sym("v-zip1-d"):
    {
      if ((al_truthy(xaBeA64ChkReg31P(nth(1n, ins))) &&
        al_truthy(xaBeA64ChkReg31P(nth(2n, ins))) &&
        al_truthy(xaBeA64ChkReg31P(nth(3n, ins))))) {
        return errs;
      } else {
        return cons(("invalid signed-dot 3-reg operand at #" + al_str(idx)), errs);
      }
    }
    case sym("v-mov"):
    case sym("v-fcvtl"):
    case sym("v-fcvtl2"):
    case sym("v-fcvtl-h"):
    case sym("v-fcvtl2-h"):
    case sym("v-fcvtn-h"):
    case sym("v-fcvtn2-h"):
    case sym("v-sxtl"):
    case sym("v-addp-d"):
    case sym("v-faddp-d"):
    case sym("v-rev32"):
    case sym("v-sha1h"):
    case sym("v-sha1su1"):
    case sym("v-sha256su0"):
    case sym("v-saddlp-s4"):
    {
      if ((al_truthy(xaBeA64ChkReg31P(nth(1n, ins))) && al_truthy(xaBeA64ChkReg31P(nth(2n, ins))))) {
        return errs;
      } else {
        return cons(("invalid NEON 2-reg operand at #" + al_str(idx)), errs);
      }
    }
    case sym("v-addv"):
    case sym("v-sminv"):
    case sym("v-smaxv"):
    case sym("v-dup-gpr"):
    case sym("v-fsqrt"):
    {
      if ((al_truthy(xaBeA64ChkVArrP(op, nth(1n, ins))) &&
        al_truthy(xaBeA64ChkReg31P(nth(2n, ins))) &&
        al_truthy(xaBeA64ChkReg31P(nth(3n, ins))))) {
        return errs;
      } else {
        return cons(("invalid NEON arrangement/register operand at #" + al_str(idx)), errs);
      }
    }
    case sym("v-ushr"):
    case sym("v-usra"):
    {
      if ((al_truthy(xaBeA64ChkVArrP(op, nth(1n, ins))) &&
        al_truthy(xaBeA64ChkReg31P(nth(2n, ins))) &&
        al_truthy(xaBeA64ChkReg31P(nth(3n, ins))) &&
        al_truthy(xaBeA64ChkFxP(nth(4n, ins))) &&
        (nth(4n, ins) >= 1n) &&
        (nth(4n, ins) <= xaBeA64VArrEbits(nth(1n, ins))))) {
        return errs;
      } else {
        return cons(("invalid NEON shift operand at #" + al_str(idx)), errs);
      }
    }
    case sym("v-dup-elt"):
    {
      if ((al_truthy(xaBeA64ChkVArrP(op, nth(1n, ins))) &&
        al_truthy(xaBeA64ChkReg31P(nth(2n, ins))) &&
        al_truthy(xaBeA64ChkReg31P(nth(3n, ins))) &&
        al_truthy(xaBeA64ChkVLaneP(xaBeA64VArrEbits(nth(1n, ins)), nth(4n, ins))))) {
        return errs;
      } else {
        return cons(("invalid NEON dup-element operand at #" + al_str(idx)), errs);
      }
    }
    case sym("v-dup-s"):
    case sym("v-dup-d"):
    case sym("v-umov-b"):
    case sym("v-umov-h"):
    case sym("v-umov-s"):
    case sym("v-umov-d"):
    case sym("v-smov-b"):
    case sym("v-smov-h"):
    case sym("v-smov-s"):
    {
      if ((al_truthy(xaBeA64ChkReg31P(nth(1n, ins))) &&
        al_truthy(xaBeA64ChkReg31P(nth(2n, ins))) &&
        al_truthy(xaBeA64ChkVLaneP((() => {
          switch (op) {
            case sym("v-umov-b"):
            case sym("v-smov-b"):
            {
              return 8n;
            }
            case sym("v-umov-h"):
            case sym("v-smov-h"):
            {
              return 16n;
            }
            case sym("v-dup-s"):
            case sym("v-umov-s"):
            case sym("v-smov-s"):
            {
              return 32n;
            }
            default:
            {
              return 64n;
            }
          }
        })(), nth(3n, ins))))) {
        return errs;
      } else {
        return cons(("invalid NEON lane-move operand at #" + al_str(idx)), errs);
      }
    }
    case sym("v-movi0"):
    {
      if (al_truthy(xaBeA64ChkReg31P(nth(1n, ins)))) {
        return errs;
      } else {
        return cons(("invalid NEON movi operand at #" + al_str(idx)), errs);
      }
    }
    case sym("fmov-di"):
    {
      if ((al_truthy(xaBeA64ChkReg31P(nth(1n, ins))) &&
        al_truthy(xaBeA64ChkFxP(nth(2n, ins))) &&
        (nth(2n, ins) >= 0n) &&
        (nth(2n, ins) <= 255n))) {
        return errs;
      } else {
        return cons(("invalid fmov immediate operand at #" + al_str(idx)), errs);
      }
    }
    default:
    {
      return cons(("unknown A64 mnemonic at #" + al_str(idx) + ": " + al_str(op)), errs);
    }
  }
}

/**
 * Whether `arr` is a NEON arrangement symbol the vector mnemonic `op` accepts (the encodable forms of
 * xa-be-a64-inst-word: FP ops s2/s4/d2, MUL/MLA no d2, across-lanes no s2/d2, ORR b8/b16).
 */
export function xaBeA64ChkVArrP(op: unknown, arr: unknown): unknown {
  switch (op) {
    case sym("v-fmls"):
    {
      return (al_eq(arr, sym("s4")) || al_eq(arr, sym("d2")));
    }
    case sym("v-fadd"):
    case sym("v-fsub"):
    case sym("v-fmul"):
    case sym("v-fdiv"):
    case sym("v-fsqrt"):
    case sym("v-fmla"):
    case sym("v-fcmeq"):
    case sym("v-fcmgt"):
    {
      return (al_eq(arr, sym("s2")) || (al_eq(arr, sym("s4")) || al_eq(arr, sym("d2"))));
    }
    case sym("v-mul"):
    case sym("v-mla"):
    case sym("v-smin"):
    case sym("v-smax"):
    {
      return (
        al_eq(arr, sym("b8")) ||
        (
          al_eq(arr, sym("b16")) ||
          (
            al_eq(arr, sym("h4")) ||
            (al_eq(arr, sym("h8")) || (al_eq(arr, sym("s2")) || al_eq(arr, sym("s4"))))
          )
        )
      );
    }
    case sym("v-addv"):
    case sym("v-sminv"):
    case sym("v-smaxv"):
    {
      return (
        al_eq(arr, sym("b8")) ||
        (
          al_eq(arr, sym("b16")) ||
          (al_eq(arr, sym("h4")) || (al_eq(arr, sym("h8")) || al_eq(arr, sym("s4"))))
        )
      );
    }
    case sym("v-orr"):
    case sym("v-and"):
    case sym("v-eor"):
    case sym("v-bsl"):
    {
      return (al_eq(arr, sym("b8")) || al_eq(arr, sym("b16")));
    }
    default:
    {
      return (
        al_eq(arr, sym("b8")) ||
        (
          al_eq(arr, sym("b16")) ||
          (
            al_eq(arr, sym("h4")) ||
            (
              al_eq(arr, sym("h8")) ||
              (al_eq(arr, sym("s2")) || (al_eq(arr, sym("s4")) || al_eq(arr, sym("d2"))))
            )
          )
        )
      );
    }
  }
}

/**
 * Whether `idx` is a valid lane index of a 128-bit register for `ebits`-wide elements (compared directly against
 * the last lane, so no product can wrap).
 */
export function xaBeA64ChkVLaneP(ebits: unknown, idx: unknown): unknown {
  return (
    al_truthy(xaBeA64ChkFxP(idx))
      ? (
        al_bool((idx >= 0n)) &&
        al_bool((idx <= (() => {
          switch (ebits) {
            case 8n:
            {
              return 15n;
            }
            case 16n:
            {
              return 7n;
            }
            case 32n:
            {
              return 3n;
            }
            case 64n:
            {
              return 1n;
            }
            default:
            {
              return -1n;
            }
          }
        })()))
      )
      : null
  );
}

/** Detect negative `[x29 - k]` frame accesses or `sub x29` instructions (illegal in frameless leaves). */
export function xaBeA64ChkNegFpP(ins: unknown): unknown {
  if ((!pairp(ins))) {
    return null;
  } else {
    const op = head(ins);
    return al_or(
      (
        (al_eq(op, sym("ldur-x")) ||
          al_eq(op, sym("stur-x")) ||
          al_eq(op, sym("ldur-w")) ||
          al_eq(op, sym("stur-w")) ||
          al_eq(op, sym("ldursw-x")) ||
          al_eq(op, sym("ldur-h")) ||
          al_eq(op, sym("stur-h")) ||
          al_eq(op, sym("ldursh-x")) ||
          al_eq(op, sym("ldur-b")) ||
          al_eq(op, sym("stur-b")) ||
          al_eq(op, sym("ldursb-x")) ||
          al_eq(op, sym("ldur-d")) ||
          al_eq(op, sym("stur-d")) ||
          al_eq(op, sym("ldur-s")) ||
          al_eq(op, sym("stur-s")) ||
          al_eq(op, sym("ldur-q")) ||
          al_eq(op, sym("stur-q")))
          ? (
            al_equal(nth(2n, ins), 29n)
              ? (al_truthy(xaBeA64ChkFxP(nth(3n, ins))) ? al_bool((nth(3n, ins) < 0n)) : null)
              : null
          )
          : null
      ),
      () => al_or(
        (
          (al_eq(op, sym("stp-off")) ||
            al_eq(op, sym("ldp-off")) ||
            al_eq(op, sym("stp-d-off")) ||
            al_eq(op, sym("ldp-d-off")) ||
            al_eq(op, sym("stp-q-off")) ||
            al_eq(op, sym("ldp-q-off")))
            ? (
              al_equal(nth(3n, ins), 29n)
                ? (al_truthy(xaBeA64ChkFxP(nth(4n, ins))) ? al_bool((nth(4n, ins) < 0n)) : null)
                : null
            )
            : null
        ),
        () => ((al_eq(op, sym("sub-i")) || al_eq(op, sym("sub-i12"))) && al_equal(nth(2n, ins), 29n))
      )
    );
  }
}

/** Scan an emitted AArch64 IR list for negative `x29` frame accesses to trigger 2-pass frameless retry. */
export function xaBeA64IrUsesNegFpP(ir: unknown): unknown {
  if ((ir === null)) {
    return null;
  } else if (al_truthy(xaBeA64ChkNegFpP(head(ir)))) {
    return true;
  } else {
    return xaBeA64IrUsesNegFpP(tail(ir));
  }
}

/** Track constant `movz`/`movk` values loaded into `x16` so the checker can verify the `[x29 - 8]` GC slot count. */
export function xaBeA64ChkUpdateX16(ins: unknown, curX16: unknown): unknown {
  const op = (pairp(ins) ? head(ins) : null);
  if ((al_eq(op, sym("movz")) &&
    al_equal(nth(1n, ins), 16n) &&
    numberp(nth(2n, ins)) &&
    (!(f64p(nth(2n, ins)))) &&
    numberp(nth(3n, ins)) &&
    (!(f64p(nth(3n, ins)))))) {
    return (nth(2n, ins) * (() => {
      switch (nth(3n, ins)) {
        case 0n:
        {
          return 1n;
        }
        case 1n:
        {
          return 65536n;
        }
        case 2n:
        {
          return 4294967296n;
        }
        default:
        {
          return 281474976710656n;
        }
      }
    })());
  } else if ((al_eq(op, sym("movk")) &&
    al_equal(nth(1n, ins), 16n) &&
    numberp(curX16) &&
    (!f64p(curX16)) &&
    numberp(nth(2n, ins)) &&
    (!(f64p(nth(2n, ins)))) &&
    numberp(nth(3n, ins)) &&
    (!(f64p(nth(3n, ins)))))) {
    return (curX16 + (nth(2n, ins) * (() => {
      switch (nth(3n, ins)) {
        case 0n:
        {
          return 1n;
        }
        case 1n:
        {
          return 65536n;
        }
        case 2n:
        {
          return 4294967296n;
        }
        default:
        {
          return 281474976710656n;
        }
      }
    })()));
  } else if ((al_eq(op, sym("movn")) && al_equal(nth(1n, ins), 16n))) {
    return -1n;
  } else if (((al_eq(op, sym("mov-rr")) ||
      al_eq(op, sym("ldr-x")) ||
      al_eq(op, sym("ldur-x")) ||
      al_eq(op, sym("add-i")) ||
      al_eq(op, sym("sub-i")) ||
      al_eq(op, sym("add-r")) ||
      al_eq(op, sym("sub-r")) ||
      al_eq(op, sym("adr-lbl")) ||
      al_eq(op, sym("adr-lbl-add")) ||
      al_eq(op, sym("adr-ldr-x"))) &&
    al_equal(nth(1n, ins), 16n))) {
    return null;
  } else if ((al_eq(op, sym("adr-str-x")) && al_equal(nth(2n, ins), 16n))) {
    return null;
  } else {
    return curX16;
  }
}

/** Compute `acc * 2^k` tail-recursively using exact integer arithmetic for AArch64 immediate decoding. */
export function xaBeA64ChkPow2(k: unknown, acc: unknown): unknown {
  if ((k <= 0n)) {
    return acc;
  } else {
    return xaBeA64ChkPow2(al_wrap((k - 1n)), (acc * 2n));
  }
}

/** Replicate an `esize`-bit bitmask pattern across a 64-bit unsigned integer starting at bit offset `shift`. */
export function xaBeA64ChkRepBm(pat: unknown, esize: unknown, shift: unknown, acc: unknown): unknown {
  if ((shift >= 64n)) {
    return acc;
  } else {
    return xaBeA64ChkRepBm(pat, esize, al_wrap((shift + esize)), (acc + (pat * xaBeA64ChkPow2(shift, 1n))));
  }
}

/** Decode an AArch64 logical bitmask immediate `(n-bit immr imms)` into its exact unsigned 64-bit value, or nil if invalid. */
export function xaBeA64ChkDecodeBm(nBit: unknown, immr: unknown, imms: unknown): unknown {
  if ((!(numberp(immr) &&
    (!f64p(immr)) &&
    (immr >= 0n) &&
    (immr <= 63n) &&
    numberp(imms) &&
    (!f64p(imms)) &&
    (imms >= 0n) &&
    (imms <= 63n)))) {
    return null;
  } else {
    const esize = ((nBit === 1n) ? 64n : ((imms < 32n) ? 32n : ((imms < 48n) ? 16n : ((imms < 56n) ? 8n : ((imms < 60n) ? 4n : ((imms < 62n) ? 2n : 0n))))));
    const mask = al_wrap((esize - 1n));
    const s = (imms & mask);
    const r = (immr & mask);
    if (((esize === 0n) || (s >= mask))) {
      return null;
    } else {
      const ones = (xaBeA64ChkPow2(al_wrap((s + 1n)), 1n) - 1n);
      const elem = (
        (r === 0n)
          ? ones
          : (() => {
            const pr = xaBeA64ChkPow2(r, 1n);
            const lo = al_mod(ones, pr);
            const hi = al_div((ones - lo), pr);
            return ((lo * xaBeA64ChkPow2(al_wrap((esize - r)), 1n)) + hi);
          })()
      );
      if ((esize === 64n)) {
        return elem;
      } else {
        return xaBeA64ChkRepBm(elem, esize, 0n, 0n);
      }
    }
  }
}

/** Track a constant materialized into `x17` by `movz`/`movk`/`movn`/`orr-bm`/`orr-bm0`, returning the updated unsigned value or nil. */
export function xaBeA64ChkUpdateX17(ins: unknown, cur: unknown): unknown {
  if ((!pairp(ins))) {
    return null;
  } else {
    const op = head(ins);
    if ((al_eq(op, sym("movz")) &&
      al_equal(nth(1n, ins), 17n) &&
      numberp(nth(2n, ins)) &&
      (!(f64p(nth(2n, ins)))) &&
      numberp(nth(3n, ins)) &&
      (!(f64p(nth(3n, ins)))))) {
      return (nth(2n, ins) * (() => {
        switch (nth(3n, ins)) {
          case 0n:
          {
            return 1n;
          }
          case 1n:
          {
            return 65536n;
          }
          case 2n:
          {
            return 4294967296n;
          }
          default:
          {
            return 281474976710656n;
          }
        }
      })());
    } else if ((al_eq(op, sym("movn")) &&
      al_equal(nth(1n, ins), 17n) &&
      numberp(nth(2n, ins)) &&
      (!(f64p(nth(2n, ins)))) &&
      numberp(nth(3n, ins)) &&
      (!(f64p(nth(3n, ins)))))) {
      return (18446744073709551615n - (nth(2n, ins) * (() => {
        switch (nth(3n, ins)) {
          case 0n:
          {
            return 1n;
          }
          case 1n:
          {
            return 65536n;
          }
          case 2n:
          {
            return 4294967296n;
          }
          default:
          {
            return 281474976710656n;
          }
        }
      })()));
    } else if ((al_eq(op, sym("movk")) &&
      al_equal(nth(1n, ins), 17n) &&
      (!(cur === null)) &&
      numberp(nth(2n, ins)) &&
      (!(f64p(nth(2n, ins)))) &&
      numberp(nth(3n, ins)) &&
      (!(f64p(nth(3n, ins)))))) {
      const s = (() => {
        switch (nth(3n, ins)) {
          case 0n:
          {
            return 1n;
          }
          case 1n:
          {
            return 65536n;
          }
          case 2n:
          {
            return 4294967296n;
          }
          default:
          {
            return 281474976710656n;
          }
        }
      })();
      const oldLane = al_mod(al_div((cur - al_mod(cur, s)), s), 65536n);
      return ((cur - (oldLane * s)) + (nth(2n, ins) * s));
    } else if ((al_eq(op, sym("orr-bm")) && al_equal(nth(1n, ins), 17n) && al_equal(nth(2n, ins), 31n))) {
      return xaBeA64ChkDecodeBm(1n, nth(3n, ins), nth(4n, ins));
    } else if ((al_eq(op, sym("orr-bm0")) && al_equal(nth(1n, ins), 17n) && al_equal(nth(2n, ins), 31n))) {
      return xaBeA64ChkDecodeBm(0n, nth(3n, ins), nth(4n, ins));
    } else {
      return null;
    }
  }
}

/**
 * Match the tail of a frame-sized AArch64 entry stack guard (`adds-r 16 16 17; bcond "cs" "rt_sb_stack_err";
 * cmp-sp 31 16; bcond "ls" "rt_sb_stack_err"; (lbl lok)`) with `x17 >= max(4097, min-frame)`.
 */
export function xaBeA64ChkGuardTailP(xs: unknown, fuel: unknown, lok: unknown, minFrame: unknown, curX17: unknown): unknown {
  if (((xs === null) || (fuel <= 0n))) {
    return null;
  } else if ((pairp(tail(xs)) &&
    pairp(tail(tail(xs))) &&
    pairp(tail(tail(tail(xs)))) &&
    pairp(tail(tail(tail(tail(xs))))) &&
    al_equal(head(xs), [sym("adds-r"), 16n, 16n, 17n]) &&
    al_equal(nth(1n, xs), [sym("bcond"), "cs", "rt_sb_stack_err"]) &&
    al_equal(nth(2n, xs), [sym("cmp-sp"), 31n, 16n]) &&
    al_equal(nth(3n, xs), [sym("bcond"), "ls", "rt_sb_stack_err"]) &&
    al_equal(nth(4n, xs), [sym("lbl"), lok]) &&
    (!(curX17 === null)) &&
    (curX17 > 4096n) &&
    (curX17 >= minFrame))) {
    return true;
  } else {
    const nx17 = xaBeA64ChkUpdateX17(head(xs), curX17);
    if ((nx17 === null)) {
      return null;
    } else {
      return xaBeA64ChkGuardTailP(tail(xs), al_wrap((fuel - 1n)), lok, minFrame, nx17);
    }
  }
}

/**
 * Check whether `xs` begins with a valid `[x28 + 504]` stack guard covering `min-frame` bytes (fast 3-inst guard
 * only for frames <= 4096 B; frame-sized guard with verified size and matching skip target otherwise).
 */
export function xaBeA64ChkGuardAtP(xs: unknown, minFrame: unknown): unknown {
  return (
    pairp(xs)
      ? (
        pairp(tail(xs))
          ? (
            pairp(tail(tail(xs)))
              ? (
                al_equal(head(xs), [sym("ldr-x"), 16n, 28n, 504n])
                  ? (
                    ((minFrame <= 4096n) &&
                      al_equal(nth(1n, xs), [sym("cmp-sp"), 31n, 16n]) &&
                      al_equal(nth(2n, xs), [sym("bcond"), "ls", "rt_sb_stack_err"]))
                      ? true
                      : (
                        pairp(nth(1n, xs))
                          ? (
                            al_eq(head(nth(1n, xs)), sym("cbz"))
                              ? (
                                al_equal(nth(1n, nth(1n, xs)), 16n)
                                  ? xaBeA64ChkGuardTailP(tail(tail(xs)), 5n, nth(2n, nth(1n, xs)), minFrame, null)
                                  : null
                              )
                              : null
                          )
                          : null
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
}

/**
 * Single-pass IR scanner verifying instruction legality, `[x28+504]` stack guard, `stp`/`mov x29, sp` order,
 * counted `[x29-8]` header value, negative-fp accesses, and local label definitions/references.
 */
export function xaBeA64ChkScanLoop(xs: unknown, idx: unknown, hasGuard: unknown, hasStp: unknown, hasMovfp: unknown, x16Val: unknown, nHdr: unknown, usesNegFp: unknown, definedLbls: unknown, refLbls: unknown, errs: unknown, minFrame: unknown): unknown {
  if ((xs === null)) {
    return [hasGuard, hasStp, hasMovfp, nHdr, definedLbls, refLbls, errs, usesNegFp];
  } else {
    const ins = head(xs);
    const op = (pairp(ins) ? head(ins) : null);
    const e1 = xaBeA64ChkOneInst(ins, idx, errs);
    const hg1 = (al_truthy(hasGuard) ? hasGuard : xaBeA64ChkGuardAtP(xs, minFrame));
    const hstp = (al_truthy(hasStp) ? hasStp : al_equal(ins, [sym("stp-pre"), 29n, 30n, 31n, -2n]));
    const hmfp = (
      al_truthy(hasMovfp)
        ? hasMovfp
        : (al_truthy(hasStp) ? al_equal(ins, [sym("mov-rr"), 29n, 31n]) : null)
    );
    const unfp = (al_truthy(usesNegFp) ? usesNegFp : xaBeA64ChkNegFpP(ins));
    const nx16 = xaBeA64ChkUpdateX16(ins, x16Val);
    const n1 = ((!(nHdr === null)) ? nHdr : (al_equal(ins, [sym("stur-x"), 31n, 29n, -8n]) ? 0n : ((al_equal(ins, [sym("stur-x"), 16n, 29n, -8n]) && numberp(x16Val)) ? x16Val : ((al_eq(op, sym("stp-off")) &&
      al_equal(nth(3n, ins), 29n) &&
      al_equal(nth(4n, ins), -2n) &&
      al_equal(nth(2n, ins), 31n)) ? 0n : ((al_eq(op, sym("stp-off")) &&
      al_equal(nth(3n, ins), 29n) &&
      al_equal(nth(4n, ins), -2n) &&
      al_equal(nth(2n, ins), 16n) &&
      numberp(x16Val)) ? x16Val : null)))));
    const dl1 = (al_eq(op, sym("lbl")) ? mapPut(definedLbls, nth(1n, ins), true) : definedLbls);
    const rl1 = ((al_eq(op, sym("b")) || al_eq(op, sym("bl"))) ? cons(nth(1n, ins), refLbls) : ((al_eq(op, sym("bcond")) || al_eq(op, sym("cbz")) || al_eq(op, sym("cbnz"))) ? cons(nth(2n, ins), refLbls) : ((al_eq(op, sym("tbz")) || al_eq(op, sym("tbnz"))) ? cons(nth(3n, ins), refLbls) : refLbls)));
    return xaBeA64ChkScanLoop(tail(xs), al_wrap((idx + 1n)), hg1, hstp, hmfp, nx16, n1, unfp, dl1, rl1, e1, minFrame);
  }
}

/** Verify that every numeric or `.La_*` local branch target referenced in the IR is defined. */
export function xaBeA64ChkLocalRefs(refs: unknown, definedLbls: unknown, errs: unknown): unknown {
  if ((refs === null)) {
    return errs;
  } else {
    const lbl = head(refs);
    if (((numberp(lbl) || (stringp(lbl) && (al_len(lbl) >= 4n) && al_equal(al_sub(lbl, 0n, 4n), ".La_"))) &&
      (!definedLbls.has(lbl)))) {
      return xaBeA64ChkLocalRefs(tail(refs), definedLbls, cons(("undefined local A64 label: " + al_str(lbl)), errs));
    } else {
      return xaBeA64ChkLocalRefs(tail(refs), definedLbls, errs);
    }
  }
}

/** Run post-emission structural verification on a compiled AArch64 IR function with an explicit minimum guard size. */
export function xaBeA64CheckIrFull(a64IrList: unknown, countedP: unknown, nGcSlots: unknown, noguardP: unknown, minFrame: unknown): unknown {
  if (((a64IrList === null) ||
    (!pairp(head(a64IrList))) ||
    (!(al_eq(head(head(a64IrList)), sym("lbl")))))) {
    return cons(null, ["a64-ir-list must start with (lbl fn-lbl)"]);
  } else {
    const sr = xaBeA64ChkScanLoop(a64IrList, 0n, null, null, null, null, null, null, new Map(), null, null, minFrame);
    const hasGuard = nth(0n, sr);
    const hasStp = nth(1n, sr);
    const hasMovfp = nth(2n, sr);
    const nHdr = nth(3n, sr);
    const defLbls = nth(4n, sr);
    const refLbls = nth(5n, sr);
    const e0 = nth(6n, sr);
    const usesNegFp = nth(7n, sr);
    const e1 = (
      (al_truthy(noguardP) || al_truthy(hasGuard))
        ? e0
        : cons("missing entry stack guard ([x28 + 504])", e0)
    );
    const e1b = (
      (al_truthy(usesNegFp) && (!(al_truthy(hasStp) && al_truthy(hasMovfp))))
        ? cons("frameless function accesses negative [x29 - k] frame offset", e1)
        : e1
    );
    const e2 = (
      al_truthy(countedP)
        ? ((!(al_truthy(hasStp) && al_truthy(hasMovfp))) ? cons("counted frame missing stp x29,x30,[sp,#-16]!; mov x29,sp", e1b) : (((nHdr === null) || (nHdr < nGcSlots)) ? cons("counted frame [x29-8] header missing or smaller than n-gc-slots", e1b) : e1b))
        : e1b
    );
    const e3 = xaBeA64ChkLocalRefs(refLbls, defLbls, e2);
    const finalErrs = reverse(e3);
    return cons(al_bool((finalErrs === null)), finalErrs);
  }
}

/** Run post-emission structural verification on a compiled AArch64 IR function. */
export function xaBeA64CheckIrOpts(a64IrList: unknown, countedP: unknown, nGcSlots: unknown, noguardP: unknown): unknown {
  return xaBeA64CheckIrFull(a64IrList, countedP, nGcSlots, noguardP, 0n);
}

/** Run post-emission AArch64 IR verification with stack-guard checking enabled. */
export function xaBeA64CheckIr(a64IrList: unknown, countedP: unknown, nGcSlots: unknown): unknown {
  return xaBeA64CheckIrOpts(a64IrList, countedP, nGcSlots, null);
}

