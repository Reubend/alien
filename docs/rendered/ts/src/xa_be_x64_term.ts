// [Alien pure view (ts) | 132 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
function mapPut(m: any, k: any, v: any): any { const out = new Map(m); out.set(k, v); return out; }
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

/**
 * Collect (dst-param-loc . src-arg-loc) parallel-copy pairs for variable arguments on a block edge; 32-byte vector
 * params move as "ymmN" register pairs (all 256 bits), never through 16-byte slots.
 */
export function xaBeX64BrefVarPairs(bparams: unknown, argOps: unknown, vmap: unknown, locMap: unknown, vrepM: unknown, acc: unknown): unknown {
  if (((bparams === null) || (argOps === null))) {
    return reverse(acc);
  } else {
    const p = head(bparams);
    const aop = head(argOps);
    const dvid = (al_eq(xaAirVOpTag(aop), sym("var")) ? xaAirRaVmapGet(vmap, xaAirVParamName(p)) : null);
    const svid = ((dvid === null) ? null : xaAirRaVmapGet(vmap, xaAirVOpArg1(aop)));
    const dloc = ((svid === null) ? null : (locMap.get(dvid) ?? null));
    const sloc = ((dloc === null) ? null : (locMap.get(svid) ?? null));
    const acc1 = ((sloc === null) ? acc : ((xaBeX64VBytes(xaAirVParamType(p)) > 16n) ? cons(cons(xaBeX64YmmLoc(dloc), xaBeX64YmmLoc(sloc)), acc) : cons(cons(xaAirRaParcopyTagLoc(dvid, dloc, vrepM), xaAirRaParcopyTagLoc(svid, sloc, vrepM)), acc)));
    return xaBeX64BrefVarPairs(tail(bparams), tail(argOps), vmap, locMap, vrepM, acc1);
  }
}

/** Whether any edge-copy pair moves a 256-bit "ymmN" register location. */
export function xaBeX64PairsHaveYmmP(pairs: unknown): unknown {
  if ((pairs === null)) {
    return null;
  } else if (((xaBeX64YmmId(head(head(pairs))) >= 0n) || (xaBeX64YmmId(tail(head(pairs))) >= 0n))) {
    return true;
  } else {
    return xaBeX64PairsHaveYmmP(tail(pairs));
  }
}

/** Rename every "xmmN" register location of an edge holding a 256-bit copy to "ymmN" so parallel-copy moves all 256 bits. */
export function xaBeX64PairsWiden(pairs: unknown, acc: unknown): unknown {
  if ((pairs === null)) {
    return reverse(acc);
  } else {
    const p = head(pairs);
    const d = head(p);
    const s = tail(p);
    const d1 = ((xaBeX64XmmId(d) >= 0n) ? ("ymm" + al_str(xaBeX64XmmId(d))) : d);
    const s1 = ((xaBeX64XmmId(s) >= 0n) ? ("ymm" + al_str(xaBeX64XmmId(s))) : s);
    return xaBeX64PairsWiden(tail(pairs), cons(cons(d1, s1), acc));
  }
}

/**
 * Resolve SSA block-argument variable transfers on an outgoing edge into a cycle-free move list
 * (fast-pathing 0/1-move non-SIMD edges to skip YMM widening and full parallel-copy cycle resolution).
 */
export function xaBeX64BrefEdgeMovs(bref: unknown, airFn: unknown, ctx: unknown): unknown {
  const bargs = xaAirVOpArg2(bref);
  if ((bargs === null)) {
    return null;
  } else {
    const fr = al_at(ctx, 4n);
    const dblk = xaAirVBlkAt(xaAirFnBlocks(airFn), ((al_at(ctx, 7n)).get(xaAirVOpArg1(bref)) ?? null));
    const pairs0 = xaBeX64BrefVarPairs(xaAirBlkParams(dblk), bargs, al_at(ctx, 3n), al_at(ctx, 2n), xaBeX64FrVrepM(fr), null);
    if ((pairs0 === null)) {
      return null;
    } else {
      const pairs = (
        (al_truthy(xaBeX64FrHasSimd(fr)) && al_truthy(xaBeX64PairsHaveYmmP(pairs0)))
          ? xaBeX64PairsWiden(pairs0, null)
          : pairs0
      );
      if ((tail(pairs) === null)) {
        const d = head(head(pairs));
        const s = tail(head(pairs));
        if (al_equal(d, s)) {
          return null;
        } else {
          return [[sym("mov"), d, s]];
        }
      } else {
        const movs = xaBeX64ResolveParcopyFr(pairs, fr);
        if ((pairp(movs) && al_eq(head(movs), sym("err")))) {
          throw new Error(("Edge parcopy error: " + nth(1n, movs)));
        } else {
          return movs;
        }
      }
    }
  }
}

/** Materialize constant block arguments into their target block-parameter locations on an outgoing edge. */
export function xaBeX64ConstEdgeArgs(bparams: unknown, argOps: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  if (((bparams === null) || (argOps === null))) {
    return st;
  } else {
    const p = head(bparams);
    const aop = head(argOps);
    return xaBeX64ConstEdgeArgs(tail(bparams), tail(argOps), locMap, vmap, fr, dataMap, (
      al_eq(xaAirVOpTag(aop), sym("var"))
        ? st
        : xaBeX64MoveOpToXloc(
          xaBeX64VregLoc(xaAirVParamName(p), locMap, vmap, fr),
          aop,
          locMap,
          vmap,
          fr,
          xaAirVTypeIsP(xaAirVParamType(p), "val"),
          dataMap,
          st
        )
    ));
  }
}

/** Return true if a block reference passes any non-variable (constant) edge argument. */
export function xaBeX64EdgeHasConstP(argOps: unknown): unknown {
  if ((argOps === null)) {
    return null;
  } else if ((!(al_eq(xaAirVOpTag(head(argOps)), sym("var"))))) {
    return true;
  } else {
    return xaBeX64EdgeHasConstP(tail(argOps));
  }
}

/** Check whether branching to a block reference requires emitting any variable/constant edge copies or loop-header GC scrubs. */
export function xaBeX64BrefHasCopiesP(bref: unknown, airFn: unknown, ctx: unknown): unknown {
  const bargs = xaAirVOpArg2(bref);
  return al_or(
    (
      (!(bargs === null))
        ? al_or(xaBeX64EdgeHasConstP(bargs), () => pairp(xaBeX64BrefEdgeMovs(bref, airFn, ctx)))
        : null
    ),
    () => pairp(xaBeX64BackedgeScrubLocs(bref, airFn, ctx))
  );
}

/** Emit pre-resolved variable parcopy moves, constant argument materializations, and loop-header dead GC-slot scrubs. */
export function xaBeX64EmitEdgeCopiesMovs(movs: unknown, bref: unknown, airFn: unknown, ctx: unknown, st: unknown): unknown {
  const bargs = xaAirVOpArg2(bref);
  const slocs = xaBeX64BackedgeScrubLocs(bref, airFn, ctx);
  const fr = al_at(ctx, 4n);
  const st1 = ((movs === null) ? st : xaBeX64EmitParcopyMovs(movs, fr, st));
  const st2 = (
    (bargs === null)
      ? st1
      : (() => {
        const dblk = xaAirVBlkAt(xaAirFnBlocks(airFn), ((al_at(ctx, 7n)).get(xaAirVOpArg1(bref)) ?? null));
        return xaBeX64ConstEdgeArgs(xaAirBlkParams(dblk), bargs, al_at(ctx, 2n), al_at(ctx, 3n), fr, al_at(ctx, 1n), st1);
      })()
  );
  if ((slocs === null)) {
    return st2;
  } else {
    return xaBeX64EmitScrubList(slocs, fr, st2);
  }
}

/** Resolve and emit all variable/constant SSA block-argument transfers and loop-header GC scrubs for one CFG edge. */
export function xaBeX64EmitEdgeCopies(srcBid: unknown, bref: unknown, airFn: unknown, ctx: unknown, st: unknown): unknown {
  return xaBeX64EmitEdgeCopiesMovs(xaBeX64BrefEdgeMovs(bref, airFn, ctx), bref, airFn, ctx, st);
}

/** Emit edge copies for a block reference and jump to its label unless it falls through to next-bid. */
export function xaBeX64EmitJumpToBref(srcBid: unknown, bref0: unknown, nextBid: unknown, airFn: unknown, ctx: unknown, st: unknown): unknown {
  const bjoinM = al_at(ctx, 9n);
  const bref = ((bjoinM === null) ? bref0 : xaBeX64ResolveBref(bref0, bjoinM, 6n));
  const dstBid = ((al_at(ctx, 7n)).get(xaAirVOpArg1(bref)) ?? null);
  const st1 = xaBeX64EmitEdgeCopies(srcBid, bref, airFn, ctx, st);
  if (((!(nextBid === null)) && (dstBid === nextBid))) {
    return st1;
  } else {
    return xaBeX64Emit([7n, xaBeX64BlockLabel(al_at(ctx, 6n), dstBid)], st1);
  }
}

/** Materialize immediate arguments (with per-item boxing and f32/f64 typing) into target GPR/XMM regs. */
export function xaBeX64LoadImmTypedArgs(items: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  if ((items === null)) {
    return st;
  } else {
    const it = head(items);
    const rname = nth(0n, it);
    const op = nth(1n, it);
    const boxP = nth(2n, it);
    const ety = nth(3n, it);
    const gid = xaBeX64GprId(rname);
    if ((gid >= 0n)) {
      return xaBeX64LoadImmTypedArgs(tail(items), locMap, vmap, fr, dataMap, xaBeX64LoadConstReg(op, gid, boxP, dataMap, st));
    } else {
      const xid = xaBeX64XmmId(rname);
      return xaBeX64LoadImmTypedArgs(tail(items), locMap, vmap, fr, dataMap, xaBeX64LoadOpXmmTyped(op, ety, xid, locMap, vmap, fr, dataMap, st));
    }
  }
}

/**
 * Split `ret` operands into GPR return items and FP/SIMD return items while preserving vector types.
 * Count GPR return lanes of `rets` (FP/SIMD reps return in XMM regs), matching `xa-be-x64-partition-ret-args`.
 */
export function xaBeX64RetGprCount(rets: unknown, n: unknown): unknown {
  if ((rets === null)) {
    return n;
  } else {
    const r0 = head(rets);
    const rty = ((r0 === null) ? "val" : (pairp(r0) ? r0 : al_str(r0)));
    const rk = xaAirRaRepKind(xaAirRaNormRep(rty));
    return xaBeX64RetGprCount(tail(rets), ((al_eq(rk, sym("fp")) || al_eq(rk, sym("simd"))) ? n : al_wrap((n + 1n))));
  }
}

export function xaBeX64PartitionRetArgs(args: unknown, rets: unknown, valtbl: unknown, gacc: unknown, facc: unknown): unknown {
  if ((args === null)) {
    return cons(reverse(gacc), reverse(facc));
  } else {
    const op = head(args);
    const rty0 = (pairp(rets) ? head(rets) : xaAirVOpType(op, valtbl));
    const rty = ((rty0 === null) ? null : (pairp(rty0) ? rty0 : al_str(rty0)));
    const rk = xaAirRaRepKind(xaAirRaNormRep(((rty === null) ? "val" : rty)));
    const fpOrSimd = (al_eq(rk, sym("fp")) || al_eq(rk, sym("simd")));
    const item = cons(op, rty);
    const nrets = (pairp(rets) ? tail(rets) : null);
    if (al_truthy(fpOrSimd)) {
      return xaBeX64PartitionRetArgs(tail(args), nrets, valtbl, gacc, cons(item, facc));
    } else {
      return xaBeX64PartitionRetArgs(tail(args), nrets, valtbl, cons(item, gacc), facc);
    }
  }
}

/** Separate typed operands into register parcopy pairs (for vregs) and immediate load descriptors. */
export function xaBeX64TypedRegPairs(items: unknown, regs: unknown, rkSimdP: unknown, vmap: unknown, locMap: unknown, regAcc: unknown, immAcc: unknown): unknown {
  if (((items === null) || (regs === null))) {
    return cons(reverse(regAcc), reverse(immAcc));
  } else {
    const it = head(items);
    const op = head(it);
    const rty = tail(it);
    const rname = head(regs);
    const rk = xaAirRaRepKind(xaAirRaNormRep(((rty === null) ? "val" : rty)));
    const simdP = (al_truthy(rkSimdP) ? al_eq(rk, sym("simd")) : null);
    const boxP = al_equal(al_str(rty), "val");
    if (al_eq(xaAirVOpTag(op), sym("var"))) {
      const loc0 = (locMap.get(xaAirRaVmapGet(vmap, xaAirVOpArg1(op))) ?? null);
      const loc = (
        (al_truthy(simdP) && al_truthy(xaAirRaRawSlotP(loc0)))
          ? [sym("simd-slot"), nth(1n, loc0)]
          : loc0
      );
      return xaBeX64TypedRegPairs(tail(items), tail(regs), rkSimdP, vmap, locMap, cons(cons(rname, loc), regAcc), immAcc);
    } else {
      return xaBeX64TypedRegPairs(tail(items), tail(regs), rkSimdP, vmap, locMap, regAcc, cons([rname, op, boxP, rty], immAcc));
    }
  }
}

/** Store multi-value GPR return values at indices 4..7 into thread-context mv-roots (gs:[232..256]). */
export function xaBeX64StoreMvExtraTyped(items: unknown, idx: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  if ((items === null)) {
    return st;
  } else if ((idx < 4n)) {
    return xaBeX64StoreMvExtraTyped(tail(items), al_wrap((idx + 1n)), locMap, vmap, fr, dataMap, st);
  } else if ((!al_truthy(xaBeX64MvOffOkP(idx)))) {
    throw new Error(("x64 MV return overflow: mv-roots max 4 qwords (TC 232..263), got idx " + al_str(idx)));
  } else {
    const it = head(items);
    const op = head(it);
    const boxP = al_equal(al_str(tail(it)), "val");
    const gsOff = al_wrap((232n + al_wrap((8n * al_wrap((idx - 4n))))));
    return xaBeX64StoreMvExtraTyped(tail(items), al_wrap((idx + 1n)), locMap, vmap, fr, dataMap, (() => {
      const __th_1 = st;
      const __th_2 = xaBeX64LoadOpGpr(op, 11n, locMap, vmap, fr, boxP, dataMap, __th_1);
      return xaBeX64Emit([71n, gsOff, 11n], __th_2);
    })());
  }
}

/**
 * Check whether an AIR-L function is a host-ABI no-TC routine (explicit `no-tc` attr or `noguard` containing `call.ext.raw`),
 * so `ret` omits the `gs:[224] = 0` multi-value marker clear that would fault on host `gs:`.
 */
export function xaBeX64InstsHasExtRawP(insts: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_equal(al_str(xaAirInstOp(xaAirVInstAt(insts, i))), "call.ext.raw")) {
    return true;
  } else {
    return xaBeX64InstsHasExtRawP(insts, al_wrap((i + 1n)), n);
  }
}

/** Scan blocks of air-fn for any call.ext.raw instruction. */
export function xaBeX64BlksHasExtRawP(blks: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const insts = xaAirBlkInsts(xaAirVBlkAt(blks, i));
    if (al_truthy(xaBeX64InstsHasExtRawP(insts, 0n, xaAirVNinsts(insts)))) {
      return true;
    } else {
      return xaBeX64BlksHasExtRawP(blks, al_wrap((i + 1n)), n);
    }
  }
}

/** Return true when air-fn executes on host gs: without an Alien TC (suppresses gs:[224] MV clear on ret). */
export function xaBeX64FnNoTcP(airFn: unknown): unknown {
  const attrs = xaAirFnAttrs(airFn);
  return al_or(
    xaAirVHasAttrP(attrs, "no-tc"),
    () => (
      al_truthy(xaAirVHasAttrP(attrs, "noguard"))
        ? (() => {
          const blks = xaAirFnBlocks(airFn);
          return xaBeX64BlksHasExtRawP(blks, 0n, xaAirVNblks(blks));
        })()
        : null
    )
  );
}

/**
 * Emit a function `ret` terminator, placing scalar/FP return values in ABI registers and spilling multi-value
 * returns >4 into thread-context `mv-roots` (gs:[232..256]).
 */
export function xaBeX64EmitRet(args: unknown, airFn: unknown, ctx: unknown, st: unknown): unknown {
  const fr = al_at(ctx, 4n);
  const locMap = al_at(ctx, 2n);
  const vmap = al_at(ctx, 3n);
  const dataMap = al_at(ctx, 1n);
  const valtbl = xaAirFnValtbl(airFn);
  const noTcP = xaBeX64FnNoTcP(airFn);
  const rawMvP = xaAirIntFnRawMvP(airFn);
  const win64P = (
    (al_len(ctx) > 13n)
      ? ((!(al_at(ctx, 13n) === null)) ? xaTgtWin64AbiP(al_at(ctx, 13n)) : null)
      : null
  );
  const part = xaBeX64PartitionRetArgs(args, xaAirFnRets(airFn), valtbl, null, null);
  const gprItems = head(part);
  const fpItems = tail(part);
  const nf = xaListLen(fpItems);
  const ng = xaListLen(gprItems);
  const _fpChk = ((al_truthy(rawMvP) &&
    ((nf > xaBeX64RawMvFpLimit(win64P)) || (ng > 4n) || (al_wrap((ng + nf)) > 8n))) ? (() => { throw new Error(("x64 raw-mv ret overflow: ng=" + (al_str(ng) + (" nf=" + al_str(nf))))); })() : ((!al_truthy(xaBeX64FpRetCountOkP(nf))) ? (() => { throw new Error(("x64 ret FP overflow: max 8 FP/SIMD return regs, got " + al_str(nf))); })() : null));
  const tfp = ["xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5", "xmm6", "xmm7"];
  const fpSp = (
    (fpItems === null)
      ? cons(null, null)
      : xaBeX64TypedRegPairs(fpItems, tfp, true, vmap, locMap, null, null)
  );
  const fpMovs = ((head(fpSp) === null) ? null : xaAirRaResolveParcopy(head(fpSp), "r11"));
  const stFp = (
    (pairp(fpMovs) && al_eq(head(fpMovs), sym("err")))
      ? (() => { throw new Error(("Ret FP parcopy error: " + nth(1n, fpMovs))); })()
      : (() => {
        const __th_1 = st;
        const __th_2 = xaBeX64EmitParcopyMovs(fpMovs, fr, __th_1);
        return xaBeX64LoadImmTypedArgs(tail(fpSp), locMap, vmap, fr, dataMap, __th_2);
      })()
  );
  if ((ng === 0n)) {
    const st1 = xaBeX64Emit([4n, 0n, 7n], stFp);
    const __th_1 = ((al_truthy(noTcP) || al_truthy(rawMvP)) ? st1 : xaBeX64Emit([150n, 224n, 0n], st1));
    const __th_2 = xaBeX64EmitProfExit(fr, __th_1);
    const __th_3 = xaBeX64EmitEpilogue(fr, __th_2);
    return xaBeX64Emit([21n], __th_3);
  } else if ((ng === 1n)) {
    const it0 = head(gprItems);
    const a0 = head(it0);
    const box0 = al_equal(al_str(tail(it0)), "val");
    const st1 = xaBeX64LoadOpGpr(a0, 0n, locMap, vmap, fr, box0, dataMap, stFp);
    const __th_1 = ((al_truthy(noTcP) || al_truthy(rawMvP)) ? st1 : xaBeX64Emit([150n, 224n, 0n], st1));
    const __th_2 = xaBeX64EmitProfExit(fr, __th_1);
    const __th_3 = xaBeX64EmitEpilogue(fr, __th_2);
    return xaBeX64Emit([21n], __th_3);
  } else {
    const st1 = (
      al_truthy(rawMvP)
        ? stFp
        : xaBeX64StoreMvExtraTyped(gprItems, 0n, locMap, vmap, fr, dataMap, stFp)
    );
    const mvPairs = xaBeX64TypedRegPairs(gprItems, ["rax", "rdx", "rcx", "r8"], null, vmap, locMap, null, null);
    const regPairs = head(mvPairs);
    const immItems = tail(mvPairs);
    const movs = ((regPairs === null) ? null : xaAirRaResolveParcopy(regPairs, "r11"));
    const st2 = (
      (pairp(movs) && al_eq(head(movs), sym("err")))
        ? (() => { throw new Error(("Ret MV parcopy error: " + nth(1n, movs))); })()
        : xaBeX64EmitParcopyMovs(movs, fr, st1)
    );
    const st3 = xaBeX64LoadImmTypedArgs(immItems, locMap, vmap, fr, dataMap, st2);
    const framelessP = xaBeX64FrFramelessP(fr);
    const st4 = (
      (al_truthy(noTcP) || al_truthy(rawMvP))
        ? st3
        : (() => {
          const __th_1 = st3;
          const __th_2 = xaBeX64Emit([4n, 11n, ng], __th_1);
          const __th_3 = xaBeX64Emit([71n, 216n, 11n], __th_2);
          const __th_4 = xaBeX64Emit((al_truthy(framelessP) ? [14n, 11n, 4n, 8n] : [14n, 11n, 5n, 16n]), __th_3);
          return xaBeX64Emit([71n, 224n, 11n], __th_4);
        })()
    );
    const __th_1 = st4;
    const __th_2 = xaBeX64EmitProfExit(fr, __th_1);
    const __th_3 = xaBeX64EmitEpilogue(fr, __th_2);
    return xaBeX64Emit([21n], __th_3);
  }
}

/** Store extra multi-value catch-ret operands (index >= 4) into thread-context mv-roots (gs:[232..256]). */
export function xaBeX64StoreMvExtra(args: unknown, idx: unknown, boxP: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  if ((args === null)) {
    return st;
  } else if ((idx < 4n)) {
    return xaBeX64StoreMvExtra(tail(args), al_wrap((idx + 1n)), boxP, locMap, vmap, fr, dataMap, st);
  } else if ((!al_truthy(xaBeX64MvOffOkP(idx)))) {
    throw new Error(("x64 MV catch-ret overflow: mv-roots max 4 qwords (TC 232..263), got idx " + al_str(idx)));
  } else {
    const gsOff = al_wrap((232n + al_wrap((8n * al_wrap((idx - 4n))))));
    return xaBeX64StoreMvExtra(tail(args), al_wrap((idx + 1n)), boxP, locMap, vmap, fr, dataMap, (() => {
      const __th_1 = st;
      const __th_2 = xaBeX64LoadOpGpr(head(args), 11n, locMap, vmap, fr, boxP, dataMap, __th_1);
      return xaBeX64Emit([71n, gsOff, 11n], __th_2);
    })());
  }
}

/** Partition operands for MV catch-ret or l.sys into fixed-register parcopy pairs and immediate items. */
export function xaBeX64MvRegPairsTyped(args: unknown, regs: unknown, boxP: unknown, locMap: unknown, vmap: unknown, regAcc: unknown, immAcc: unknown): unknown {
  if (((args === null) || (regs === null))) {
    return cons(reverse(regAcc), reverse(immAcc));
  } else {
    const op = head(args);
    const rname = head(regs);
    if (al_eq(xaAirVOpTag(op), sym("var"))) {
      const loc = (locMap.get(xaAirRaVmapGet(vmap, xaAirVOpArg1(op))) ?? null);
      return xaBeX64MvRegPairsTyped(tail(args), tail(regs), boxP, locMap, vmap, cons(cons(rname, loc), regAcc), immAcc);
    } else {
      return xaBeX64MvRegPairsTyped(tail(args), tail(regs), boxP, locMap, vmap, regAcc, cons([rname, op, boxP, "val"], immAcc));
    }
  }
}

/**
 * Forward an active multi-value return across a frame-retaining tailcall by re-stamping
 * gs:[224] with the caller's expected rsp before running epilogue and `ret`.
 */
export function xaBeX64EmitMvFwdEpilogue(fr: unknown, st: unknown): unknown {
  const lskipR = xaBeX64NewLbl(".Lmvfw_", st);
  const lskip = head(lskipR);
  const __th_1 = tail(lskipR);
  const __th_2 = xaBeX64Emit([70n, 9n, 224n], __th_1);
  const __th_3 = xaBeX64Emit([22n, 9n, 4n], __th_2);
  const __th_4 = xaBeX64Emit([5n, "ne", lskip], __th_3);
  const __th_5 = xaBeX64Emit([14n, 9n, 5n, 16n], __th_4);
  const __th_6 = xaBeX64Emit([71n, 224n, 9n], __th_5);
  const __th_7 = xaBeX64Emit([0n, lskip], __th_6);
  const __th_8 = xaBeX64EmitProfExit(fr, __th_7);
  const __th_9 = xaBeX64EmitEpilogue(fr, __th_8);
  return xaBeX64Emit([21n], __th_9);
}

/** Map an AIR tailcall `(attr ret-guard <kind>)` attribute to its x86-64 `rt_tail_guard` descriptor code (0..23), or nil. */
export function xaBeX64RetguardCode(attrs: unknown): unknown {
  const a = xaAirVGetAttr(attrs, "ret-guard");
  if ((a === null)) {
    return null;
  } else {
    switch (tail(a)) {
      case "any":
      {
        return 0n;
      }
      case "fix":
      {
        return 1n;
      }
      case "f64":
      {
        return 2n;
      }
      case "string":
      case "str":
      {
        return 3n;
      }
      case "symbol":
      case "sym":
      {
        return 4n;
      }
      case "pair":
      {
        return 5n;
      }
      case "list":
      {
        return 6n;
      }
      case "vec":
      {
        return 7n;
      }
      case "map":
      {
        return 8n;
      }
      case "closure":
      case "clo":
      case "fn":
      {
        return 9n;
      }
      case "slice":
      {
        return 10n;
      }
      case "pid":
      {
        return 11n;
      }
      case "i64-vec":
      {
        return 12n;
      }
      case "f64-vec":
      {
        return 13n;
      }
      case "f32-vec":
      {
        return 14n;
      }
      case "i32-vec":
      {
        return 15n;
      }
      case "u8-vec":
      {
        return 16n;
      }
      case "number":
      {
        return 17n;
      }
      case "bigint":
      {
        return 18n;
      }
      case "future":
      {
        return 19n;
      }
      case "raw-f64-struct":
      {
        return 20n;
      }
      case "raw-i64-struct":
      {
        return 21n;
      }
      case "ext-bytes":
      {
        return 22n;
      }
      case "mut-bytes":
      {
        return 23n;
      }
      default:
      {
        return null;
      }
    }
  }
}

/**
 * Lower tailcall.clo: inline tag-4/arity check + true tail jump (or rt_tail_guard) for matching closures,
 * falling back to GC-staged rt_call_clo + MV-forwarding or ret-guard epilogue for variadic or mismatched calls.
 */
export function xaBeX64EmitTailcallClo(args: unknown, attrs: unknown, airFn: unknown, ctx: unknown, st: unknown): unknown {
  const opClo = head(args);
  const cargs = tail(args);
  const argc = xaListLen(cargs);
  const fr = al_at(ctx, 4n);
  const locMap = al_at(ctx, 2n);
  const vmap = al_at(ctx, 3n);
  const dataMap = al_at(ctx, 1n);
  const valtbl = xaAirFnValtbl(airFn);
  const tg = xaBeX64RetguardCode(attrs);
  const lslowR = xaBeX64NewLbl(".Ltcslw_", st);
  const lslow = head(lslowR);
  const st0 = tail(lslowR);
  const st1 = (() => {
    const __th_1 = st0;
    const __th_2 = xaBeX64LoadOpGpr(opClo, 11n, locMap, vmap, fr, null, dataMap, __th_1);
    const __th_3 = xaBeX64Emit([31n, 11n, 7n], __th_2);
    const __th_4 = xaBeX64Emit([10n, 11n, 4n], __th_3);
    const __th_5 = xaBeX64Emit([5n, "ne", lslow], __th_4);
    const __th_6 = xaBeX64LoadOpGpr(opClo, 11n, locMap, vmap, fr, null, dataMap, __th_5);
    const __th_7 = xaBeX64Emit([2n, 11n, 11n, 12n], __th_6);
    const __th_8 = xaBeX64Emit([10n, 11n, argc], __th_7);
    return xaBeX64Emit([5n, "ne", lslow], __th_8);
  })();
  const cloPair = (
    al_eq(xaAirVOpTag(opClo), sym("var"))
      ? [cons("r10", (locMap.get(xaAirRaVmapGet(vmap, xaAirVOpArg1(opClo))) ?? null))]
      : null
  );
  const st2 = xaBeX64EmitFixedArgsSetup(cargs, cloPair, valtbl, locMap, vmap, fr, dataMap, st1);
  const st3 = (
    al_eq(xaAirVOpTag(opClo), sym("var"))
      ? st2
      : xaBeX64LoadOpGpr(opClo, 10n, locMap, vmap, fr, null, dataMap, st2)
  );
  const st4a = (() => {
    const __th_1 = st3;
    const __th_2 = xaBeX64EmitProfExit(fr, __th_1);
    const __th_3 = xaBeX64EmitEpilogue(fr, __th_2);
    return xaBeX64Emit([2n, 11n, 10n, 4n], __th_3);
  })();
  const st4 = (
    (tg === null)
      ? xaBeX64Emit([60n, 11n], st4a)
      : (() => {
        const __th_1 = st4a;
        const __th_2 = xaBeX64Emit([4n, 0n, tg], __th_1);
        return xaBeX64Emit([7n, "rt_tail_guard"], __th_2);
      })()
  );
  const st5 = (() => {
    const __th_1 = st4;
    const __th_2 = xaBeX64Emit([0n, lslow], __th_1);
    const __th_3 = xaBeX64StageArgvLoop(cargs, 0n, argc, fr, locMap, vmap, dataMap, __th_2);
    const __th_4 = xaBeX64LoadOpGpr(opClo, 7n, locMap, vmap, fr, null, dataMap, __th_3);
    const __th_5 = xaBeX64Emit([4n, 6n, argc], __th_4);
    const __th_6 = xaBeX64Emit(((argc === 0n) ? [4n, 2n, 0n] : [14n, 2n, 5n, xaBeX64StageArgvOff(fr, argc)]), __th_5);
    const __th_7 = xaBeX64Emit([4n, 11n, 0n], __th_6);
    const __th_8 = xaBeX64Emit([71n, 224n, 11n], __th_7);
    const __th_9 = xaBeX64Emit([9n, "rt_call_clo"], __th_8);
    return xaBeX64ScrubStageSlots(argc, fr, __th_9);
  })();
  if ((tg === null)) {
    return xaBeX64EmitMvFwdEpilogue(fr, st5);
  } else {
    const __th_1 = st5;
    const __th_2 = xaBeX64Emit([4n, 11n, tg], __th_1);
    const __th_3 = xaBeX64Emit([9n, "rt_tail_guard_chk"], __th_2);
    const __th_4 = xaBeX64EmitProfExit(fr, __th_3);
    const __th_5 = xaBeX64EmitEpilogue(fr, __th_4);
    return xaBeX64Emit([21n], __th_5);
  }
}

/** Lower a sparse `switch` terminator as a linear chain of compare-and-branch arm checks. */
export function xaBeX64EmitSwitchArms(srcBid: unknown, opScrut: unknown, scrutValP: unknown, arms: unknown, defBref: unknown, nextBid: unknown, airFn: unknown, ctx: unknown, st: unknown): unknown {
  if ((arms === null)) {
    return xaBeX64EmitJumpToBref(srcBid, defBref, nextBid, airFn, ctx, st);
  } else {
    const arm = head(arms);
    const key = xaAirVOpArg1(arm);
    const bref = xaAirVOpArg2(arm);
    const bname = xaAirVOpArg1(bref);
    const dstBid = ((al_at(ctx, 7n)).get(bname) ?? null);
    const dstLbl = xaBeX64BlockLabel(al_at(ctx, 6n), dstBid);
    const fr = al_at(ctx, 4n);
    const locMap = al_at(ctx, 2n);
    const vmap = al_at(ctx, 3n);
    const dataMap = al_at(ctx, 1n);
    const keyOp = (stringp(key) ? [sym("imm-sym"), key] : (al_truthy(scrutValP) ? [sym("imm-i"), key] : [sym("imm-i"), key]));
    const sg = (
      al_eq(xaAirVOpTag(opScrut), sym("var"))
        ? xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(opScrut), locMap, vmap, fr))
        : -1n
    );
    const movs = xaBeX64BrefEdgeMovs(bref, airFn, ctx);
    const hasEc = al_or(
      xaBeX64EdgeHasConstP(xaAirVOpArg2(bref)),
      () => (pairp(movs) || pairp(xaBeX64BackedgeScrubLocs(bref, airFn, ctx)))
    );
    const stCmp = (((sg >= 0n) &&
      numberp(key) &&
      al_truthy((() => {
        const kval = (al_truthy(scrutValP) ? (al_truthy(xaBeX64FixnumFits(key)) ? (key * 8n) : null) : key);
        return ((!(kval === null)) ? xaBeX64I32Fits(kval) : null);
      })())) ? (() => {
      const kval = (al_truthy(scrutValP) ? (key * 8n) : key);
      return xaBeX64Emit([10n, sg, kval], st);
    })() : ((sg >= 0n) ? (() => {
      const __th_1 = st;
      const __th_2 = xaBeX64LoadConstReg(keyOp, 11n, scrutValP, dataMap, __th_1);
      return xaBeX64Emit([22n, sg, 11n], __th_2);
    })() : (() => {
      const t0 = xaBeX64PickGprTemp(null);
      const tmp0 = xaBeX64FrTmp0(fr);
      const __th_1 = st;
      const __th_2 = xaBeX64Emit([3n, 5n, tmp0, t0], __th_1);
      const __th_3 = xaBeX64LoadOpGpr(opScrut, t0, locMap, vmap, fr, null, dataMap, __th_2);
      const __th_4 = xaBeX64LoadConstReg(keyOp, 11n, scrutValP, dataMap, __th_3);
      const __th_5 = xaBeX64Emit([22n, t0, 11n], __th_4);
      return xaBeX64Emit([2n, t0, 5n, tmp0], __th_5);
    })()));
    if ((!al_truthy(hasEc))) {
      return xaBeX64EmitSwitchArms(srcBid, opScrut, scrutValP, tail(arms), defBref, nextBid, airFn, ctx, xaBeX64Emit([5n, "e", dstLbl], stCmp));
    } else {
      const lnxtR = xaBeX64NewLbl(".Lswn_", stCmp);
      const lnxt = head(lnxtR);
      const st2 = (() => {
        const __th_1 = tail(lnxtR);
        const __th_2 = xaBeX64Emit([5n, "ne", lnxt], __th_1);
        const __th_3 = xaBeX64EmitEdgeCopiesMovs(movs, bref, airFn, ctx, __th_2);
        const __th_4 = xaBeX64Emit([7n, dstLbl], __th_3);
        return xaBeX64Emit([0n, lnxt], __th_4);
      })();
      return xaBeX64EmitSwitchArms(srcBid, opScrut, scrutValP, tail(arms), defBref, nextBid, airFn, ctx, st2);
    }
  }
}

/**
 * Collect the block ids a switch's arms reach directly (resolved through bjoin-m): the first arm per key whose edge
 * needs no constant or move copies, matching xa-be-x64-jtbl-prep-arms; returns (cons seen-keys target-set).
 */
export function xaBeX64JtblCollectArms(arms: unknown, bmap: unknown, bjoinM: unknown, airFn: unknown, ctx0: unknown, seen: unknown, acc: unknown): unknown {
  if ((arms === null)) {
    return cons(seen, acc);
  } else {
    const key = xaAirVOpArg1(head(arms));
    const bref0 = xaAirVOpArg2(head(arms));
    const bref = ((bjoinM === null) ? bref0 : xaBeX64ResolveBref(bref0, bjoinM, 6n));
    const bid = (bmap.get(xaAirVOpArg1(bref)) ?? null);
    const directP = (al_bool((!seen.has(key))) && al_bool((!(al_truthy(xaBeX64BrefHasCopiesP(bref, airFn, ctx0))))));
    return xaBeX64JtblCollectArms(tail(arms), bmap, bjoinM, airFn, ctx0, mapPut(seen, key, true), (((!al_truthy(directP)) || (bid === null) || acc.has(bid)) ? acc : mapPut(acc, bid, true)));
  }
}

/**
 * Scan blocks for jump-table switch terminators and allocate one global `xjta_b_*` label per unique target block
 * (starting with `xjta_` so `alien-ir-verify` resolves it as a jump-table target) with zero trampoline jumps.
 */
export function xaBeX64AllocJtblBlkLblsLoop(bids: unknown, lblM: unknown, cmod: unknown): unknown {
  if ((bids === null)) {
    return cons(lblM, cmod);
  } else {
    const bid = head(bids);
    const lp = xaCmodNextId(cmod);
    const cm1 = tail(lp);
    const jbl = xaObjSym("xjta_b_", head(lp), cm1);
    return xaBeX64AllocJtblBlkLblsLoop(tail(bids), mapPut(lblM, bid, jbl), cm1);
  }
}

/**
 * Scan emitted blocks of `air-fn` for the blocks dense switch jump tables reference directly in .data (copy-free arms
 * and copy-free defaults of gapped tables only, so no alias is emitted unreferenced).
 */
export function xaBeX64ScanJtblTargets(ord: unknown, blks: unknown, valtbl: unknown, bmap: unknown, bjoinM: unknown, airFn: unknown, ctx0: unknown, acc: unknown): unknown {
  if ((ord === null)) {
    return acc;
  } else {
    const blk = xaAirVBlkAt(blks, head(ord));
    const tm = xaAirBlkTerm(blk);
    if (((!(tm === null)) &&
      al_truthy((() => {
        const top = xaAirTermOp(tm);
        return (al_eq(top, sym("switch")) || al_equal(al_str(top), "switch"));
      })()))) {
      const jinfo = xaBeX64SwitchJtblInfoFn(airFn, xaAirTermArgs(tm), valtbl);
      if ((jinfo === null)) {
        return xaBeX64ScanJtblTargets(tail(ord), blks, valtbl, bmap, bjoinM, airFn, ctx0, acc);
      } else {
        const ar = xaBeX64JtblCollectArms(nth(4n, jinfo), bmap, bjoinM, airFn, ctx0, new Map(), acc);
        const seen = head(ar);
        const acc1 = tail(ar);
        const hasGap = al_bool((al_len(seen) < nth(3n, jinfo)));
        const dbref0 = nth(5n, jinfo);
        const dbref = ((bjoinM === null) ? dbref0 : xaBeX64ResolveBref(dbref0, bjoinM, 6n));
        const dbid = (bmap.get(xaAirVOpArg1(dbref)) ?? null);
        const acc2 = (
          ((!al_truthy(hasGap)) ||
            (dbid === null) ||
            acc1.has(dbid) ||
            al_truthy(xaBeX64BrefHasCopiesP(dbref, airFn, ctx0)))
            ? acc1
            : mapPut(acc1, dbid, true)
        );
        return xaBeX64ScanJtblTargets(tail(ord), blks, valtbl, bmap, bjoinM, airFn, ctx0, acc2);
      }
    } else {
      return xaBeX64ScanJtblTargets(tail(ord), blks, valtbl, bmap, bjoinM, airFn, ctx0, acc);
    }
  }
}

/**
 * Allocate global `xjta_b_*` entry alias labels for exactly the blocks a dense jump table references directly in .data.
 * `ctx0` is the emission context without its alias map, enough to compute edge copies.
 */
export function xaBeX64AllocJtblBlkLbls(airFn: unknown, emitOrd: unknown, bmap: unknown, bjoinM: unknown, ctx0: unknown, cmod: unknown): unknown {
  const blks = xaAirFnBlocks(airFn);
  const tset = xaBeX64ScanJtblTargets(emitOrd, blks, xaAirFnValtbl(airFn), bmap, bjoinM, airFn, ctx0, new Map());
  if ((al_len(tset) === 0n)) {
    return cons(null, cmod);
  } else {
    return xaBeX64AllocJtblBlkLblsLoop(mapKeys(tset), new Map(), cmod);
  }
}

/**
 * Assign jump-table targets for each distinct switch key (keeping first arm on duplicates):
 * copy-free arms point straight to the target block's global `xjta_b_*` alias with zero trampoline.
 */
export function xaBeX64JtblPrepArms(srcBid: unknown, arms: unknown, kmap: unknown, tramps: unknown, airFn: unknown, ctx: unknown, st: unknown): unknown {
  if ((arms === null)) {
    return [kmap, reverse(tramps), st];
  } else {
    const arm = head(arms);
    const key = xaAirVOpArg1(arm);
    const bref0 = xaAirVOpArg2(arm);
    if (kmap.has(key)) {
      return xaBeX64JtblPrepArms(srcBid, tail(arms), kmap, tramps, airFn, ctx, st);
    } else {
      const bjoinM = al_at(ctx, 9n);
      const bref = ((bjoinM === null) ? bref0 : xaBeX64ResolveBref(bref0, bjoinM, 6n));
      const bname = xaAirVOpArg1(bref);
      const dstBid = ((al_at(ctx, 7n)).get(bname) ?? null);
      const dstLbl = xaBeX64BlockLabel(al_at(ctx, 6n), dstBid);
      const jbl = (
        ((al_len(ctx) > 12n) && (!(al_at(ctx, 12n) === null)))
          ? ((al_at(ctx, 12n)).get(dstBid) ?? null)
          : null
      );
      const movs = xaBeX64BrefEdgeMovs(bref, airFn, ctx);
      const hasEc = al_or(
        xaBeX64EdgeHasConstP(xaAirVOpArg2(bref)),
        () => (pairp(movs) || pairp(xaBeX64BackedgeScrubLocs(bref, airFn, ctx)))
      );
      if (((!al_truthy(hasEc)) && (!(jbl === null)))) {
        return xaBeX64JtblPrepArms(srcBid, tail(arms), mapPut(kmap, key, jbl), tramps, airFn, ctx, st);
      } else {
        const lp = xaBeX64NewDataLbl("xjta_", st);
        const tlbl = head(lp);
        return xaBeX64JtblPrepArms(srcBid, tail(arms), mapPut(kmap, key, tlbl), cons([tlbl, bref, dstLbl], tramps), airFn, ctx, tail(lp));
      }
    }
  }
}

/** Emit contiguous 8-byte label relocation entries in .data for a dense switch jump table. */
export function xaBeX64EmitJtblData(cur: unknown, lim: unknown, kmap: unknown, defTarget: unknown, cm: unknown): unknown {
  if ((cur >= lim)) {
    return cm;
  } else {
    const hit = (kmap.get(cur) ?? null);
    return xaBeX64EmitJtblData((cur + 1n), lim, kmap, defTarget, xaCmodEmitData([47n, ((hit === null) ? defTarget : hit)], cm));
  }
}

/** Emit per-arm jump-table landing pads that execute SSA edge copies before jumping to the target block. */
export function xaBeX64EmitJtblTramps(srcBid: unknown, tramps: unknown, airFn: unknown, ctx: unknown, st: unknown): unknown {
  if ((tramps === null)) {
    return st;
  } else {
    const tr = head(tramps);
    const tlbl = nth(0n, tr);
    const bref = nth(1n, tr);
    const dstLbl = nth(2n, tr);
    const st1 = (() => {
      const __th_1 = st;
      const __th_2 = xaBeX64Emit([0n, tlbl], __th_1);
      const __th_3 = xaBeX64EmitEdgeCopies(srcBid, bref, airFn, ctx, __th_2);
      return xaBeX64Emit([7n, dstLbl], __th_3);
    })();
    return xaBeX64EmitJtblTramps(srcBid, tail(tramps), airFn, ctx, st1);
  }
}

/**
 * Lower a dense integer `switch` into an O(1) bounds-checked jump table (handling fixnum tag check/untag
 * for val scrutinees, indirect `jmp r11`, direct copy-free targets, and safe temp restoration).
 */
export function xaBeX64EmitSwitchJtbl(srcBid: unknown, info: unknown, nextBid: unknown, airFn: unknown, ctx: unknown, st: unknown): unknown {
  const opScrut = nth(0n, info);
  const scrutValP = nth(1n, info);
  const mn = nth(2n, info);
  const span = nth(3n, info);
  const arms = nth(4n, info);
  const defBref0 = nth(5n, info);
  const bjoinM = al_at(ctx, 9n);
  const defBref = ((bjoinM === null) ? defBref0 : xaBeX64ResolveBref(defBref0, bjoinM, 6n));
  const fr = al_at(ctx, 4n);
  const locMap = al_at(ctx, 2n);
  const vmap = al_at(ctx, 3n);
  const dataMap = al_at(ctx, 1n);
  const bmap = al_at(ctx, 7n);
  const blkLblMap = al_at(ctx, 6n);
  const defBid = (bmap.get(xaAirVOpArg1(defBref)) ?? null);
  const defLbl = xaBeX64BlockLabel(blkLblMap, defBid);
  const defJbl = (
    ((al_len(ctx) > 12n) && (!(al_at(ctx, 12n) === null)))
      ? ((al_at(ctx, 12n)).get(defBid) ?? null)
      : null
  );
  const defHasEc = xaBeX64BrefHasCopiesP(defBref, airFn, ctx);
  const sg = (
    al_eq(xaAirVOpTag(opScrut), sym("var"))
      ? xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(opScrut), locMap, vmap, fr))
      : -1n
  );
  const directRegP = (
    al_bool((mn === 0n)) &&
    (
      al_bool((!al_truthy(scrutValP))) &&
      (al_bool((sg >= 0n)) && (al_bool((!(sg === 11n))) && al_bool((!((sg & 7n) === 4n)))))
    )
  );
  const dlR = (al_truthy(directRegP) ? cons(null, st) : xaBeX64NewLbl(".Lswdr_", st));
  const defEntry = head(dlR);
  const pr = xaBeX64JtblPrepArms(srcBid, arms, new Map(), null, airFn, ctx, tail(dlR));
  const kmap = nth(0n, pr);
  const tramps = nth(1n, pr);
  const st1 = nth(2n, pr);
  const hasGap = al_bool((al_len(kmap) < span));
  const directDefP = (
    al_truthy(hasGap)
      ? (al_bool((!al_truthy(defHasEc))) && al_bool((!(defJbl === null))))
      : al_bool((!al_truthy(defHasEc)))
  );
  const dtR = (al_truthy(directDefP) ? cons((al_truthy(hasGap) ? defJbl : defLbl), st1) : (al_truthy(hasGap) ? xaBeX64NewDataLbl("xjtd_", st1) : xaBeX64NewLbl(".Lswd_", st1)));
  const defTarget = head(dtR);
  const jlp = xaBeX64NewDataLbl("xjtbl_", tail(dtR));
  const jtblLbl = head(jlp);
  const st2 = tail(jlp);
  const cm1 = (() => {
    const __th_1 = nth(2n, st2);
    const __th_2 = xaCmodEmitData([50n], __th_1);
    const __th_3 = xaCmodEmitData([0n, jtblLbl], __th_2);
    return xaBeX64EmitJtblData(mn, (mn + span), kmap, defTarget, __th_3);
  })();
  const st3 = [nth(0n, st2), nth(1n, st2), cm1];
  if (al_truthy(directRegP)) {
    const st4 = (
      al_truthy(xaBeX64SwitchMaskedP(airFn, srcBid, xaAirVOpArg1(opScrut), span))
        ? st3
        : xaBeX64EmitSeq([[10n, sg, span], [5n, "ae", (al_truthy(directDefP) ? defLbl : defTarget)]], st3)
    );
    const st5 = xaBeX64EmitJtblTramps(srcBid, tramps, airFn, ctx, xaBeX64EmitSeq([[15n, 11n, jtblLbl], [44n, 11n, 11n, sg], [60n, 11n]], st4));
    if (al_truthy(directDefP)) {
      return st5;
    } else {
      return xaBeX64EmitJumpToBref(srcBid, defBref, nextBid, airFn, ctx, xaBeX64Emit([0n, defTarget], st5));
    }
  } else {
    return xaBeX64EmitSwitchJtblTmp(srcBid, opScrut, scrutValP, mn, span, defBref, defEntry, defTarget, directDefP, jtblLbl, tramps, nextBid, airFn, ctx, st3);
  }
}

/**
 * General jump-table dispatch: loads the scrutinee into a saved temp, untags/rebases it, bounds-checks against the
 * span and restores the temp on both the table and default paths.
 */
export function xaBeX64EmitSwitchJtblTmp(srcBid: unknown, opScrut: unknown, scrutValP: unknown, mn: unknown, span: unknown, defBref: unknown, defEntry: unknown, defTarget: unknown, directDefP: unknown, jtblLbl: unknown, tramps: unknown, nextBid: unknown, airFn: unknown, ctx: unknown, st3: unknown): unknown {
  const fr = al_at(ctx, 4n);
  const locMap = al_at(ctx, 2n);
  const vmap = al_at(ctx, 3n);
  const dataMap = al_at(ctx, 1n);
  const t0 = xaBeX64PickGprTemp(null);
  const tmp0 = xaBeX64FrTmp0(fr);
  const st4 = (() => {
    const __th_1 = st3;
    const __th_2 = xaBeX64Emit([3n, 5n, tmp0, t0], __th_1);
    return xaBeX64LoadOpGpr(opScrut, t0, locMap, vmap, fr, null, dataMap, __th_2);
  })();
  const st5 = (
    al_truthy(scrutValP)
      ? (() => {
        const __th_1 = st4;
        const __th_2 = xaBeX64Emit([13n, t0, 7n], __th_1);
        const __th_3 = xaBeX64Emit([5n, "ne", defEntry], __th_2);
        return xaBeX64Emit([36n, t0, 3n], __th_3);
      })()
      : st4
  );
  const st6 = ((mn === 0n) ? st5 : (al_truthy(xaBeX64I32Fits(mn)) ? xaBeX64Emit([12n, t0, mn], st5) : (() => {
    const __th_1 = st5;
    const __th_2 = xaBeX64Emit([4n, 11n, mn], __th_1);
    return xaBeX64Emit([24n, t0, 11n], __th_2);
  })()));
  const st7 = (() => {
    const __th_1 = st6;
    const __th_2 = xaBeX64EmitSeq([
      [10n, t0, span],
      [5n, "ae", defEntry],
      [15n, 11n, jtblLbl],
      [44n, 11n, 11n, t0],
      [2n, t0, 5n, tmp0],
      [60n, 11n]
    ], __th_1);
    const __th_3 = xaBeX64EmitJtblTramps(srcBid, tramps, airFn, ctx, __th_2);
    return xaBeX64EmitSeq([[0n, defEntry], [2n, t0, 5n, tmp0]], __th_3);
  })();
  const st8 = (al_truthy(directDefP) ? st7 : xaBeX64Emit([0n, defTarget], st7));
  return xaBeX64EmitJumpToBref(srcBid, defBref, nextBid, airFn, ctx, st8);
}

/**
 * True when switch scrutinee `nm` is defined in block `bid` by `l.and` with a constant mask in [0, span), so the
 * table index is always in range and its bounds check is redundant.
 */
export function xaBeX64SwitchMaskedP(airFn: unknown, bid: unknown, nm: unknown, span: unknown): unknown {
  const insts = xaAirBlkInsts(xaAirVBlkAt(xaAirFnBlocks(airFn), bid));
  return xaBeX64SwitchMaskedLoop(insts, al_wrap((xaAirVNinsts(insts) - 1n)), nm, span);
}

/**
 * Scans a block backwards for the definition of `nm` (see xa-be-x64-switch-masked-p). Narrow results are kept
 * sign-extended in their 64-bit register, so the mask must also clear the type's sign bit (i8 needs a mask below
 * 128; i16/i32/i64 are covered by span <= 256); other result types never qualify.
 */
export function xaBeX64SwitchMaskedLoop(insts: unknown, i: unknown, nm: unknown, span: unknown): unknown {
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
      return xaBeX64SwitchMaskedLoop(insts, al_wrap((i - 1n)), nm, span);
    }
  }
}

/** Return the logical inverse of an x86-64 condition code (e.g. "e" <-> "ne", "l" <-> "ge"). */
export function xaBeX64InvertCc(cc: unknown): unknown {
  switch (cc) {
    case "e":
    {
      return "ne";
    }
    case "ne":
    {
      return "e";
    }
    case "l":
    {
      return "ge";
    }
    case "ge":
    {
      return "l";
    }
    case "le":
    {
      return "g";
    }
    case "g":
    {
      return "le";
    }
    case "b":
    {
      return "ae";
    }
    case "ae":
    {
      return "b";
    }
    case "be":
    {
      return "a";
    }
    case "a":
    {
      return "be";
    }
    case "o":
    {
      return "no";
    }
    case "no":
    {
      return "o";
    }
    case "s":
    {
      return "ns";
    }
    case "ns":
    {
      return "s";
    }
    default:
    {
      throw new Error(("x64: cannot invert condition code " + al_str(cc)));
    }
  }
}

/** Emit a cold out-of-line edge-copy stub into `cold-acc` and return the updated codegen state. */
export function xaBeX64EmitColdEdgeStub(lbl: unknown, movs: unknown, bref: unknown, tgtLbl: unknown, airFn: unknown, ctx: unknown, st: unknown): unknown {
  const sc0 = [cons([0n, lbl], nth(1n, st)), nth(0n, st), nth(2n, st)];
  const sc1 = xaBeX64EmitEdgeCopiesMovs(movs, bref, airFn, ctx, sc0);
  const sc2 = xaBeX64Emit([7n, tgtLbl], sc1);
  return [nth(1n, sc2), nth(0n, sc2), nth(2n, sc2)];
}

/** True when block `bid` is a loop header (`"loop-header"` attr), so edge copies targeting it stay inline. */
// local
function xaBeX64BlkLhP(airFn: unknown, bid: unknown): unknown {
  if ((bid < 0n)) {
    return null;
  } else {
    const battrs = xaAirBlkAttrs(xaAirVBlkAt(xaAirFnBlocks(airFn), bid));
    return (pairp(battrs) ? xaAirVHasAttrP(battrs, "loop-header") : null);
  }
}

/**
 * Emit a conditional branch from live RFLAGS with fallthrough optimization and out-of-line cold edge-copy stubs
 * whenever the copy-free arm falls straight through to `next-bid` (keeping hot loop back-edge copies inline).
 */
export function xaBeX64EmitCcBr(cc: unknown, bid: unknown, tbref0: unknown, fbref0: unknown, nextBid: unknown, airFn: unknown, ctx: unknown, st: unknown): unknown {
  const blkLblMap = al_at(ctx, 6n);
  const bmap = al_at(ctx, 7n);
  const bjoinM = al_at(ctx, 9n);
  const tbref = ((bjoinM === null) ? tbref0 : xaBeX64ResolveBref(tbref0, bjoinM, 6n));
  const fbref = ((bjoinM === null) ? fbref0 : xaBeX64ResolveBref(fbref0, bjoinM, 6n));
  const tbid = (bmap.get(xaAirVOpArg1(tbref)) ?? null);
  const fbid = (bmap.get(xaAirVOpArg1(fbref)) ?? null);
  const tlbl = xaBeX64BlockLabel(blkLblMap, tbid);
  const flbl = xaBeX64BlockLabel(blkLblMap, fbid);
  const tmovs = xaBeX64BrefEdgeMovs(tbref, airFn, ctx);
  const fmovs = xaBeX64BrefEdgeMovs(fbref, airFn, ctx);
  const tecP = al_or(
    xaBeX64EdgeHasConstP(xaAirVOpArg2(tbref)),
    () => (pairp(tmovs) || pairp(xaBeX64BackedgeScrubLocs(tbref, airFn, ctx)))
  );
  const fecP = al_or(
    xaBeX64EdgeHasConstP(xaAirVOpArg2(fbref)),
    () => (pairp(fmovs) || pairp(xaBeX64BackedgeScrubLocs(fbref, airFn, ctx)))
  );
  const tLh = ((tbid === bid) ? true : xaBeX64BlkLhP(airFn, tbid));
  const fLh = ((fbid === bid) ? true : xaBeX64BlkLhP(airFn, fbid));
  const invCc = xaBeX64InvertCc(cc);
  if (((!al_truthy(tecP)) && (!al_truthy(fecP)))) {
    if (((!(nextBid === null)) && (fbid === nextBid))) {
      return xaBeX64Emit([5n, cc, tlbl], st);
    } else if (((!(nextBid === null)) && (tbid === nextBid))) {
      return xaBeX64Emit([5n, invCc, flbl], st);
    } else {
      const __th_1 = st;
      const __th_2 = xaBeX64Emit([5n, cc, tlbl], __th_1);
      return xaBeX64Emit([7n, flbl], __th_2);
    }
  } else if ((al_truthy(tecP) && (!al_truthy(fecP)))) {
    if (((!(nextBid === null)) &&
      (fbid === nextBid) &&
      (!(tbid === fbid)) &&
      ((!al_truthy(tLh)) || al_truthy(fLh)))) {
      const ltR = xaBeX64NewLbl(".Lbte_", st);
      const lt = head(ltR);
      const st1 = xaBeX64Emit([5n, cc, lt], tail(ltR));
      return xaBeX64EmitColdEdgeStub(lt, tmovs, tbref, tlbl, airFn, ctx, st1);
    } else {
      const st1 = (() => {
        const __th_1 = st;
        const __th_2 = xaBeX64Emit([5n, invCc, flbl], __th_1);
        return xaBeX64EmitEdgeCopiesMovs(tmovs, tbref, airFn, ctx, __th_2);
      })();
      if (((!(nextBid === null)) && (tbid === nextBid))) {
        return st1;
      } else {
        return xaBeX64Emit([7n, tlbl], st1);
      }
    }
  } else if (((!al_truthy(tecP)) && al_truthy(fecP))) {
    if (((!(nextBid === null)) &&
      (tbid === nextBid) &&
      (!(tbid === fbid)) &&
      ((!al_truthy(fLh)) || al_truthy(tLh)))) {
      const lfR = xaBeX64NewLbl(".Lbfe_", st);
      const lf = head(lfR);
      const st1 = xaBeX64Emit([5n, invCc, lf], tail(lfR));
      return xaBeX64EmitColdEdgeStub(lf, fmovs, fbref, flbl, airFn, ctx, st1);
    } else {
      const st1 = (() => {
        const __th_1 = st;
        const __th_2 = xaBeX64Emit([5n, cc, tlbl], __th_1);
        return xaBeX64EmitEdgeCopiesMovs(fmovs, fbref, airFn, ctx, __th_2);
      })();
      if (((!(nextBid === null)) && (fbid === nextBid))) {
        return st1;
      } else {
        return xaBeX64Emit([7n, flbl], st1);
      }
    }
  } else {
    const lfR = xaBeX64NewLbl(".Lbrf_", st);
    const lf = head(lfR);
    const st1 = (() => {
      const __th_1 = tail(lfR);
      const __th_2 = xaBeX64Emit([5n, invCc, lf], __th_1);
      const __th_3 = xaBeX64EmitEdgeCopiesMovs(tmovs, tbref, airFn, ctx, __th_2);
      const __th_4 = xaBeX64Emit([7n, tlbl], __th_3);
      const __th_5 = xaBeX64Emit([0n, lf], __th_4);
      return xaBeX64EmitEdgeCopiesMovs(fmovs, fbref, airFn, ctx, __th_5);
    })();
    if (((!(nextBid === null)) && (fbid === nextBid))) {
      return st1;
    } else {
      return xaBeX64Emit([7n, flbl], st1);
    }
  }
}

/** Emit the 2-branch RFLAGS sequence required for compound IEEE-754 predicates (oeq, une, ord, uno) after ucomisd. */
export function xaBeX64EmitFcmp2Br(pred: unknown, bid: unknown, tbref0: unknown, fbref0: unknown, nextBid: unknown, airFn: unknown, ctx: unknown, st: unknown): unknown {
  const blkLblMap = al_at(ctx, 6n);
  const bmap = al_at(ctx, 7n);
  const bjoinM = al_at(ctx, 9n);
  const tbref = ((bjoinM === null) ? tbref0 : xaBeX64ResolveBref(tbref0, bjoinM, 6n));
  const fbref = ((bjoinM === null) ? fbref0 : xaBeX64ResolveBref(fbref0, bjoinM, 6n));
  const tbid = (bmap.get(xaAirVOpArg1(tbref)) ?? null);
  const fbid = (bmap.get(xaAirVOpArg1(fbref)) ?? null);
  const tlbl = xaBeX64BlockLabel(blkLblMap, tbid);
  const flbl = xaBeX64BlockLabel(blkLblMap, fbid);
  const tmovs = xaBeX64BrefEdgeMovs(tbref, airFn, ctx);
  const fmovs = xaBeX64BrefEdgeMovs(fbref, airFn, ctx);
  const tecP = al_or(
    xaBeX64EdgeHasConstP(xaAirVOpArg2(tbref)),
    () => (pairp(tmovs) || pairp(xaBeX64BackedgeScrubLocs(tbref, airFn, ctx)))
  );
  const fecP = al_or(
    xaBeX64EdgeHasConstP(xaAirVOpArg2(fbref)),
    () => (pairp(fmovs) || pairp(xaBeX64BackedgeScrubLocs(fbref, airFn, ctx)))
  );
  const trR = (al_truthy(tecP) ? xaBeX64NewLbl(".Lft_", st) : cons(tlbl, st));
  const tEdge = head(trR);
  const frR = (al_truthy(fecP) ? xaBeX64NewLbl(".Lff_", tail(trR)) : cons(flbl, tail(trR)));
  const fEdge = head(frR);
  const s0 = tail(frR);
  const s1 = ((al_equal(pred, "oeq") || al_equal(pred, "eq")) ? (() => {
    const __th_1 = s0;
    const __th_2 = xaBeX64Emit([5n, "b", fEdge], __th_1);
    const __th_3 = xaBeX64Emit([5n, "e", tEdge], __th_2);
    return xaBeX64Emit([7n, fEdge], __th_3);
  })() : ((al_equal(pred, "une") || al_equal(pred, "ne")) ? (() => {
    const __th_1 = s0;
    const __th_2 = xaBeX64Emit([5n, "ne", tEdge], __th_1);
    const __th_3 = xaBeX64Emit([5n, "b", tEdge], __th_2);
    return xaBeX64Emit([7n, fEdge], __th_3);
  })() : (al_equal(pred, "ord") ? (() => {
    const __th_1 = s0;
    const __th_2 = xaBeX64Emit([5n, "ne", tEdge], __th_1);
    const __th_3 = xaBeX64Emit([5n, "ae", tEdge], __th_2);
    return xaBeX64Emit([7n, fEdge], __th_3);
  })() : (() => {
    const __th_1 = s0;
    const __th_2 = xaBeX64Emit([5n, "ne", fEdge], __th_1);
    const __th_3 = xaBeX64Emit([5n, "b", tEdge], __th_2);
    return xaBeX64Emit([7n, fEdge], __th_3);
  })())));
  const s2 = (
    al_truthy(tecP)
      ? (() => {
        const st1 = (() => {
          const __th_1 = s1;
          const __th_2 = xaBeX64Emit([0n, tEdge], __th_1);
          return xaBeX64EmitEdgeCopiesMovs(tmovs, tbref, airFn, ctx, __th_2);
        })();
        if (((!(nextBid === null)) && (tbid === nextBid) && (!al_truthy(fecP)))) {
          return st1;
        } else {
          return xaBeX64Emit([7n, tlbl], st1);
        }
      })()
      : s1
  );
  if (al_truthy(fecP)) {
    const st2 = (() => {
      const __th_1 = s2;
      const __th_2 = xaBeX64Emit([0n, fEdge], __th_1);
      return xaBeX64EmitEdgeCopiesMovs(fmovs, fbref, airFn, ctx, __th_2);
    })();
    if (((!(nextBid === null)) && (fbid === nextBid))) {
      return st2;
    } else {
      return xaBeX64Emit([7n, flbl], st2);
    }
  } else {
    return s2;
  }
}

/** Count vreg uses inside a `blk-ref` or `sw-arm` without allocating a worklist. */
// local
/** @unique m: !map, -> !map */
function xaBeX64CountBargs(ops: unknown, m: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((ops === null)) {
    return m;
  } else {
    const op = head(ops);
    if (al_eq(xaAirVOpTag(op), sym("var"))) {
      const vn = xaAirVOpArg1(op);
      const c = (m.get(vn) ?? null);
      return xaBeX64CountBargs(tail(ops), mapPut(m, vn, ((c === null) ? 1n : al_wrap((c + 1n)))));
    } else {
      return xaBeX64CountBargs(tail(ops), m);
    }
  }
}

/** Direct traversal counting vreg occurrences across operands, block refs, and switch arms. */
// local
/** @unique m: !map, -> !map */
function xaBeX64CountOpsWl(wl: unknown, m: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((wl === null)) {
    return m;
  } else {
    const op = head(wl);
    const rest = tail(wl);
    const tag = xaAirVOpTag(op);
    if (al_eq(tag, sym("var"))) {
      const vn = xaAirVOpArg1(op);
      const c = (m.get(vn) ?? null);
      return xaBeX64CountOpsWl(rest, mapPut(m, vn, ((c === null) ? 1n : al_wrap((c + 1n)))));
    } else if (al_eq(tag, sym("blk-ref"))) {
      const bargs = xaAirVOpArg2(op);
      return xaBeX64CountOpsWl(rest, ((bargs === null) ? m : xaBeX64CountBargs(bargs, m)));
    } else if (al_eq(tag, sym("sw-arm"))) {
      const bargs = xaAirVOpArg2(xaAirVOpArg2(op));
      return xaBeX64CountOpsWl(rest, ((bargs === null) ? m : xaBeX64CountBargs(bargs, m)));
    } else {
      return xaBeX64CountOpsWl(rest, m);
    }
  }
}

/** Accumulate vreg use counts across all instructions in a block. */
// local
/** @unique m: !map, -> !map */
function xaBeX64CountInstsUses(insts: unknown, i: unknown, n: unknown, m: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((i >= n)) {
    return m;
  } else {
    const ins = xaAirVInstAt(insts, i);
    return xaBeX64CountInstsUses(insts, al_wrap((i + 1n)), n, xaBeX64CountOpsWl(xaAirInstArgs(ins), m));
  }
}

/** Compute per-vreg use counts across a whole function to identify single-use compare/ovf flags for branch fusion. */
// local
/** @unique m: !map */
function xaBeX64CountFnUsesBlks(blks: unknown, i: unknown, n: unknown, m: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((i >= n)) {
    return m;
  } else {
    const blk = xaAirVBlkAt(blks, i);
    const insts = xaAirBlkInsts(blk);
    const m1: ReadonlyMap<unknown, unknown> = xaBeX64CountInstsUses(insts, 0n, xaAirVNinsts(insts), m); // !unique
    const tm = xaAirBlkTerm(blk);
    if ((tm === null)) {
      return xaBeX64CountFnUsesBlks(blks, al_wrap((i + 1n)), n, m1);
    } else {
      return xaBeX64CountFnUsesBlks(blks, al_wrap((i + 1n)), n, xaBeX64CountOpsWl(xaAirTermArgs(tm), m1));
    }
  }
}

/**
 * Use count of AIR variable `name` (nil when unused) in a use-count table: `(vec vmap counts)` from
 * `xa-be-x64-count-fn-uses` (counts: an i64-vec indexed by vreg id), or a name -> count map.
 */
export function xaBeX64UseCnt(ucm: unknown, name: unknown): unknown {
  if (vecp(ucm)) {
    const vid = xaAirRaVmapGet(al_vec_ref(ucm, 0n), name);
    if ((vid === null)) {
      return null;
    } else {
      const c = al_vec_ref(al_vec_ref(ucm, 1n), vid);
      if ((c === 0n)) {
        return null;
      } else {
        return c;
      }
    }
  } else {
    return (ucm.get(name) ?? null);
  }
}

/** Counts one use of variable `vn` in slot `vid` of `cv`, or flags slot `nv` for a name without a vreg id. */
// local
/** @unique cv: !i64-vec, -> !i64-vec */
function xaBeX64UcntOne(vn: unknown, vmap: unknown, nv: bigint, cv: bigint[]): bigint[] {
  const vid = xaAirRaVmapGet(vmap, vn);
  if ((numberp(vid) && (vid >= 0n) && (vid < nv))) {
    return i64VecSet(cv, vid, al_wrap((al_vec_ref(cv, vid) + 1n)));
  } else {
    return i64VecSet(cv, nv, 1n);
  }
}

/** xa-be-x64-count-bargs over vreg-id slots. */
// local
/** @unique cv: !i64-vec, -> !i64-vec */
function xaBeX64UcntBargs(ops: unknown, vmap: unknown, nv: bigint, cv: bigint[]): bigint[] {
  if ((ops === null)) {
    return cv;
  } else {
    const op = head(ops);
    if (al_eq(xaAirVOpTag(op), sym("var"))) {
      return xaBeX64UcntBargs(tail(ops), vmap, nv, xaBeX64UcntOne(xaAirVOpArg1(op), vmap, nv, cv));
    } else {
      return xaBeX64UcntBargs(tail(ops), vmap, nv, cv);
    }
  }
}

/** xa-be-x64-count-ops-wl over vreg-id slots. */
// local
/** @unique cv: !i64-vec, -> !i64-vec */
function xaBeX64UcntOps(wl: unknown, vmap: unknown, nv: bigint, cv: bigint[]): bigint[] {
  if ((wl === null)) {
    return cv;
  } else {
    const op = head(wl);
    const rest = tail(wl);
    const tag = xaAirVOpTag(op);
    if (al_eq(tag, sym("var"))) {
      return xaBeX64UcntOps(rest, vmap, nv, xaBeX64UcntOne(xaAirVOpArg1(op), vmap, nv, cv));
    } else if (al_eq(tag, sym("blk-ref"))) {
      const bargs = xaAirVOpArg2(op);
      return xaBeX64UcntOps(rest, vmap, nv, ((bargs === null) ? cv : xaBeX64UcntBargs(bargs, vmap, nv, cv)));
    } else if (al_eq(tag, sym("sw-arm"))) {
      const bargs = xaAirVOpArg2(xaAirVOpArg2(op));
      return xaBeX64UcntOps(rest, vmap, nv, ((bargs === null) ? cv : xaBeX64UcntBargs(bargs, vmap, nv, cv)));
    } else {
      return xaBeX64UcntOps(rest, vmap, nv, cv);
    }
  }
}

/** xa-be-x64-count-insts-uses over vreg-id slots. */
// local
/** @unique cv: !i64-vec, -> !i64-vec */
function xaBeX64UcntInsts(insts: unknown, i: unknown, n: unknown, vmap: unknown, nv: bigint, cv: bigint[]): bigint[] {
  if ((i >= n)) {
    return cv;
  } else {
    const ins = xaAirVInstAt(insts, i);
    return xaBeX64UcntInsts(insts, al_wrap((i + 1n)), n, vmap, nv, xaBeX64UcntOps(xaAirInstArgs(ins), vmap, nv, cv));
  }
}

/** xa-be-x64-count-fn-uses-blks over vreg-id slots. */
// local
/** @unique cv: !i64-vec, -> !i64-vec */
function xaBeX64UcntBlks(blks: unknown, i: unknown, n: unknown, vmap: unknown, nv: bigint, cv: bigint[]): bigint[] {
  if ((i >= n)) {
    return cv;
  } else {
    const blk = xaAirVBlkAt(blks, i);
    const insts = xaAirBlkInsts(blk);
    const cv1: bigint[] = xaBeX64UcntInsts(insts, 0n, xaAirVNinsts(insts), vmap, nv, cv); // !unique
    const tm = xaAirBlkTerm(blk);
    if ((tm === null)) {
      return xaBeX64UcntBlks(blks, al_wrap((i + 1n)), n, vmap, nv, cv1);
    } else {
      return xaBeX64UcntBlks(blks, al_wrap((i + 1n)), n, vmap, nv, xaBeX64UcntOps(xaAirTermArgs(tm), vmap, nv, cv1));
    }
  }
}

/**
 * Use counts of a function's AIR variables for xa-be-x64-use-cnt: one slot per vreg id of an `nv + 1` slot i64-vec
 * filled in place (no allocation, so it stays young) when it fits the dense-table cap and every used name has a vreg
 * id (slot `nv` flags one that does not), else the name -> count map of xa-be-x64-count-fn-uses-blks.
 */
export function xaBeX64CountFnUses(blks: unknown, nblks: unknown, vmap: unknown, nv: unknown): unknown {
  if (((nv <= 0n) || (nv >= xaBeX64LiveVidsCap()))) {
    return xaBeX64CountFnUsesBlks(blks, 0n, nblks, new Map());
  } else {
    const cv = xaBeX64UcntBlks(blks, 0n, nblks, vmap, nv, new Array(al_idx(al_wrap((nv + 1n)))).fill(0n));
    if ((al_vec_ref(cv, nv) === 0n)) {
      return [vmap, cv];
    } else {
      return xaBeX64CountFnUsesBlks(blks, 0n, nblks, new Map());
    }
  }
}

/** Count occurrences of variable `cname` in a block-reference argument list. */
export function xaBeX64BrefVarCountLoop(cname: unknown, ops: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return acc;
  } else {
    const op = head(ops);
    return xaBeX64BrefVarCountLoop(cname, tail(ops), (
      (al_eq(xaAirVOpTag(op), sym("var")) && al_equal(xaAirVOpArg1(op), cname))
        ? al_wrap((acc + 1n))
        : acc
    ));
  }
}

/** Check that substituting an integer constant for `cname` in edge arguments never feeds a `val`-typed block parameter. */
export function xaBeX64BrefSubstSafeLoop(cname: unknown, bparams: unknown, ops: unknown): unknown {
  if (((bparams === null) || (ops === null))) {
    return true;
  } else if ((al_eq(xaAirVOpTag(head(ops)), sym("var")) &&
    al_equal(xaAirVOpArg1(head(ops)), cname) &&
    al_truthy(xaAirVTypeIsP(xaAirVParamType(head(bparams)), "val")))) {
    return null;
  } else {
    return xaBeX64BrefSubstSafeLoop(cname, tail(bparams), tail(ops));
  }
}

/** Check whether replacing condition variable `cname` with a boolean immediate in `bref` is type-safe for its target block. */
export function xaBeX64BrefSubstSafeP(cname: unknown, bref: unknown, airFn: unknown, bmap: unknown): unknown {
  const bname = xaAirVOpArg1(bref);
  const bargs = xaAirVOpArg2(bref);
  if ((bargs === null)) {
    return true;
  } else {
    const dstBid = (bmap.get(bname) ?? null);
    const dblk = xaAirVBlkAt(xaAirFnBlocks(airFn), dstBid);
    return xaBeX64BrefSubstSafeLoop(cname, xaAirBlkParams(dblk), bargs);
  }
}

/** Replace every variable reference to `cname` in an edge argument list with `(imm-i imm-val)`. */
export function xaBeX64BrefSubstArgs(cname: unknown, immVal: unknown, ops: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return reverse(acc);
  } else {
    const op = head(ops);
    return xaBeX64BrefSubstArgs(cname, immVal, tail(ops), cons(
      (
        (al_eq(xaAirVOpTag(op), sym("var")) && al_equal(xaAirVOpArg1(op), cname))
          ? [sym("imm-i"), immVal]
          : op
      ),
      acc
    ));
  }
}

/** Substitute known branch condition value `imm-val` for `cname` inside a block reference's arguments. */
export function xaBeX64BrefSubst(cname: unknown, immVal: unknown, bref: unknown): unknown {
  const bargs = xaAirVOpArg2(bref);
  if ((bargs === null)) {
    return bref;
  } else {
    return [sym("blk-ref"), xaAirVOpArg1(bref), xaBeX64BrefSubstArgs(cname, immVal, bargs, null)];
  }
}

/** Low-bit mask m = 2^n - 1 (1 <= m <= 127) whose `test` stays the compact imm8 form, as a predicate. */
export function xaBeX64LowMaskP(m: unknown): unknown {
  switch (m) {
    case 1n:
    case 3n:
    case 7n:
    case 15n:
    case 31n:
    case 63n:
    case 127n:
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/**
 * Recognize a single-use `t = l.and x m` (64-bit, low-bit mask m, x a vreg) compared by `l.eq`/`l.ne` against a
 * nonzero k with k <= m. `(x & m) == k` holds exactly when `((x - k) & m) == 0`, so the tag check lowers to
 * `lea s, [x - k]; test s, m` (one instruction less than `mov`/`and`/`cmp`, and `x` stays intact for copy
 * propagation). Returns `(list 'lea cc x-op k m t-name)` or nil.
 */
export function xaBeX64AndTagInfo(prevIns: unknown, lastIns: unknown, useCntM: unknown): unknown {
  const pop0 = xaAirInstOp(prevIns);
  const pop = (stringp(pop0) ? pop0 : al_str(pop0));
  const largs = (al_equal(pop, "l.and") ? xaAirInstArgs(lastIns) : null);
  const la0 = nth(0n, largs);
  const la1 = nth(1n, largs);
  const tk = ((largs === null) ? null : ((al_eq(xaAirVOpTag(la0), sym("var")) && al_eq(xaAirVOpTag(la1), sym("imm-i"))) ? cons(xaAirVOpArg1(la0), xaAirVOpArg1(la1)) : ((al_eq(xaAirVOpTag(la1), sym("var")) && al_eq(xaAirVOpTag(la0), sym("imm-i"))) ? cons(xaAirVOpArg1(la1), xaAirVOpArg1(la0)) : null)));
  const pdsts = ((tk === null) ? null : xaAirInstDsts(prevIns));
  if (((tk === null) ||
    (!numberp(tail(tk))) ||
    (!(al_equal(xaBeX64UseCnt(useCntM, head(tk)), 1n))) ||
    (!(pairp(pdsts) &&
      (tail(pdsts) === null) &&
      al_equal(xaAirVDstName(head(pdsts)), head(tk)) &&
      al_truthy(xaBeX64W64P(al_str(xaAirVDstType(head(pdsts))))))))) {
    return null;
  } else {
    const k = tail(tk);
    const pargs = xaAirInstArgs(prevIns);
    const p0 = nth(0n, pargs);
    const p1 = nth(1n, pargs);
    const xm = ((al_eq(xaAirVOpTag(p0), sym("var")) && al_eq(xaAirVOpTag(p1), sym("imm-i"))) ? cons(p0, xaAirVOpArg1(p1)) : ((al_eq(xaAirVOpTag(p1), sym("var")) && al_eq(xaAirVOpTag(p0), sym("imm-i"))) ? cons(p1, xaAirVOpArg1(p0)) : null));
    if (((!(xm === null)) &&
      numberp(tail(xm)) &&
      al_truthy(xaBeX64LowMaskP(tail(xm))) &&
      (k >= 1n) &&
      (k <= tail(xm)))) {
      return [
        sym("lea"),
        (al_equal(al_str(xaAirInstOp(lastIns)), "l.eq") ? "e" : "ne"),
        head(xm),
        k,
        tail(xm),
        head(tk)
      ];
    } else {
      return null;
    }
  }
}

/**
 * Check if (l.and ...) + (l.eq/l.ne t 0) can fuse into a single x86 test + jcc; a compare against a nonzero
 * constant falls back to the `lea`+`test` form of `xa-be-x64-and-tag-info`.
 */
export function xaBeX64AndTestInfo(prevIns: unknown, lastIns: unknown, useCntM: unknown, locMap: unknown, vmap: unknown, fr: unknown): unknown {
  const lop0 = xaAirInstOp(lastIns);
  const lop = (stringp(lop0) ? lop0 : al_str(lop0));
  if ((!(al_equal(lop, "l.eq") || al_equal(lop, "l.ne")))) {
    return null;
  } else {
    const largs = xaAirInstArgs(lastIns);
    const la0 = nth(0n, largs);
    const la1 = nth(1n, largs);
    const tname = ((al_eq(xaAirVOpTag(la0), sym("var")) &&
      al_eq(xaAirVOpTag(la1), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(la1), 0n)) ? xaAirVOpArg1(la0) : ((al_eq(xaAirVOpTag(la1), sym("var")) &&
      al_eq(xaAirVOpTag(la0), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(la0), 0n)) ? xaAirVOpArg1(la1) : null));
    const pop0 = xaAirInstOp(prevIns);
    const pop = (stringp(pop0) ? pop0 : al_str(pop0));
    if (((tname === null) ||
      (!(al_equal(xaBeX64UseCnt(useCntM, tname), 1n))) ||
      (!(al_equal(pop, "l.and"))))) {
      if ((tname === null)) {
        return xaBeX64AndTagInfo(prevIns, lastIns, useCntM);
      } else {
        return null;
      }
    } else {
      const pdsts = xaAirInstDsts(prevIns);
      if ((!(pairp(pdsts) &&
        (tail(pdsts) === null) &&
        al_equal(xaAirVDstName(head(pdsts)), tname) &&
        al_truthy(xaBeX64W64P(al_str(xaAirVDstType(head(pdsts)))))))) {
        return null;
      } else {
        const pargs = xaAirInstArgs(prevIns);
        const p0 = nth(0n, pargs);
        const p1 = nth(1n, pargs);
        const cc = (al_equal(lop, "l.eq") ? "e" : "ne");
        if ((al_eq(xaAirVOpTag(p1), sym("imm-i")) && al_truthy(xaBeX64I32Fits(xaAirVOpArg1(p1))))) {
          return [sym("imm"), cc, p0, xaAirVOpArg1(p1)];
        } else if ((al_eq(xaAirVOpTag(p0), sym("imm-i")) && al_truthy(xaBeX64I32Fits(xaAirVOpArg1(p0))))) {
          return [sym("imm"), cc, p1, xaAirVOpArg1(p0)];
        } else if ((al_eq(xaAirVOpTag(p1), sym("imm-i")) && al_eq(xaAirVOpTag(p0), sym("var")) && (!(fr === null)))) {
          const g0 = xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(p0), locMap, vmap, fr));
          if ((g0 >= 0n)) {
            return [sym("imm64"), cc, g0, xaAirVOpArg1(p1)];
          } else {
            return null;
          }
        } else if ((al_eq(xaAirVOpTag(p0), sym("imm-i")) && al_eq(xaAirVOpTag(p1), sym("var")) && (!(fr === null)))) {
          const g1 = xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(p1), locMap, vmap, fr));
          if ((g1 >= 0n)) {
            return [sym("imm64"), cc, g1, xaAirVOpArg1(p0)];
          } else {
            return null;
          }
        } else if ((al_eq(xaAirVOpTag(p0), sym("var")) && al_eq(xaAirVOpTag(p1), sym("var")))) {
          const g0 = xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(p0), locMap, vmap, fr));
          const g1 = xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(p1), locMap, vmap, fr));
          if (((g0 >= 0n) && (g1 >= 0n))) {
            return [sym("rr"), cc, g0, g1];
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

/**
 * Returns 0 (not fusible), 1 (1-insn cmp/fcmp/ovf+br), 2 (2-insn l.and + l.eq/ne 0 + br) or 3 (2-insn inline TC-window
 * probe `call.rt rt_w1d_vec_writable|rt_w1d_in_nursery` + l.eq/ne 0 + br, `xa-be-x64-wr-test-info`).
 * When from-bjoin-p is true, tbref/fbref came from a bool-join block J (not exclusively this block),
 * so edge-arg substitution is disallowed and uc == 1 is required strictly.
 */
export function xaBeX64FusibleBrKind(insts: unknown, ni: unknown, term: unknown, useCntM: unknown, airFn: unknown, ctx: unknown, fromBjoinP: unknown): unknown {
  if (((ni <= 0n) ||
    (term === null) ||
    al_truthy((() => {
      const top = xaAirTermOp(term);
      return al_bool((!(al_equal((stringp(top) ? top : al_str(top)), "br"))));
    })()))) {
    return 0n;
  } else {
    const targs = xaAirTermArgs(term);
    if (((targs === null) || (!(al_eq(xaAirVOpTag(head(targs)), sym("var")))))) {
      return 0n;
    } else {
      const cname = xaAirVOpArg1(head(targs));
      const uc = xaBeX64UseCnt(useCntM, cname);
      const tbref = nth(1n, targs);
      const fbref = nth(2n, targs);
      const ntUses = (al_truthy(fromBjoinP) ? 0n : xaBeX64BrefVarCountLoop(cname, xaAirVOpArg2(tbref), 0n));
      const nfUses = (al_truthy(fromBjoinP) ? 0n : xaBeX64BrefVarCountLoop(cname, xaAirVOpArg2(fbref), 0n));
      const nEdge = al_wrap((ntUses + nfUses));
      if (((uc === null) || (!(uc === al_wrap((1n + nEdge)))))) {
        return 0n;
      } else if (((nEdge > 0n) &&
        ((!(al_truthy(xaBeX64BrefSubstSafeP(cname, tbref, airFn, al_at(ctx, 7n))))) ||
          (!(al_truthy(xaBeX64BrefSubstSafeP(cname, fbref, airFn, al_at(ctx, 7n)))))))) {
        return 0n;
      } else {
        const lastIns = xaAirVInstAt(insts, al_wrap((ni - 1n)));
        const lop0 = xaAirInstOp(lastIns);
        const lop = (stringp(lop0) ? lop0 : al_str(lop0));
        const ldsts = xaAirInstDsts(lastIns);
        if (((ni >= 2n) &&
          (al_equal(lop, "l.ne") || al_equal(lop, "l.eq")) &&
          (!(al_equal(xaAirVOpArg1(tbref), xaAirVOpArg1(fbref)))) &&
          pairp(ldsts) &&
          (tail(ldsts) === null) &&
          al_equal(xaAirVDstName(head(ldsts)), cname) &&
          (!(xaBeX64WrTestInfo(xaAirVInstAt(insts, al_wrap((ni - 2n))), lastIns, useCntM) === null)))) {
          return 3n;
        } else if ((al_truthy(xaBeX64CmpOpP(lop)) || al_equal(lop, "l.fcmp"))) {
          if ((pairp(ldsts) && (tail(ldsts) === null) && al_equal(xaAirVDstName(head(ldsts)), cname))) {
            if (((ni >= 2n) &&
              (!(xaBeX64AndTestInfo(xaAirVInstAt(insts, al_wrap((ni - 2n))), lastIns, useCntM, al_at(ctx, 2n), al_at(ctx, 3n), al_at(ctx, 4n)) === null)))) {
              return 2n;
            } else {
              return 1n;
            }
          } else {
            return 0n;
          }
        } else if ((al_equal(lop, "l.add.ovf") ||
          al_equal(lop, "l.sub.ovf") ||
          al_equal(lop, "l.mul.ovf") ||
          al_equal(lop, "l.add.c") ||
          al_equal(lop, "l.sub.c"))) {
          if ((pairp(ldsts) && pairp(tail(ldsts)) && al_equal(xaAirVDstName(nth(1n, ldsts)), cname))) {
            return 1n;
          } else {
            return 0n;
          }
        } else if (al_equal(lop, "l.cas")) {
          if ((pairp(ldsts) &&
            pairp(tail(ldsts)) &&
            al_equal(xaAirVDstName(nth(1n, ldsts)), cname) &&
            al_truthy(xaBeX64Cas64P(lastIns)))) {
            return 1n;
          } else {
            return 0n;
          }
        } else {
          return 0n;
        }
      }
    }
  }
}

/** Check if a block's `br` consumes a single-use flag produced by the immediately preceding cmp/fcmp/ovf/cas op. */
export function xaBeX64FusibleBrP(insts: unknown, ni: unknown, term: unknown, useCntM: unknown): unknown {
  if (((ni <= 0n) ||
    (term === null) ||
    al_truthy((() => {
      const top = xaAirTermOp(term);
      return al_bool((!(al_equal((stringp(top) ? top : al_str(top)), "br"))));
    })()))) {
    return null;
  } else {
    const targs = xaAirTermArgs(term);
    if (((targs === null) || (!(al_eq(xaAirVOpTag(head(targs)), sym("var")))))) {
      return null;
    } else {
      const cname = xaAirVOpArg1(head(targs));
      const uc = xaBeX64UseCnt(useCntM, cname);
      if (((uc === null) || (!(uc === 1n)))) {
        return null;
      } else {
        const lastIns = xaAirVInstAt(insts, al_wrap((ni - 1n)));
        const lop0 = xaAirInstOp(lastIns);
        const lop = (stringp(lop0) ? lop0 : al_str(lop0));
        const ldsts = xaAirInstDsts(lastIns);
        if ((al_truthy(xaBeX64CmpOpP(lop)) || al_equal(lop, "l.fcmp"))) {
          return (
            pairp(ldsts) &&
            (al_bool((tail(ldsts) === null)) && al_equal(xaAirVDstName(head(ldsts)), cname))
          );
        } else if ((al_equal(lop, "l.add.ovf") ||
          al_equal(lop, "l.sub.ovf") ||
          al_equal(lop, "l.mul.ovf") ||
          al_equal(lop, "l.add.c") ||
          al_equal(lop, "l.sub.c"))) {
          return (pairp(ldsts) && (pairp(tail(ldsts)) && al_equal(xaAirVDstName(nth(1n, ldsts)), cname)));
        } else if (al_equal(lop, "l.cas")) {
          return (
            pairp(ldsts)
              ? (
                pairp(tail(ldsts))
                  ? (al_equal(xaAirVDstName(nth(1n, ldsts)), cname) ? xaBeX64Cas64P(lastIns) : null)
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
}

/** Lower a fused `l.and` + `l.eq`/`l.ne 0` + `br` sequence directly into x86-64 `test` and conditional jump. */
export function xaBeX64LowerFusedAndBr(bid: unknown, prevIns: unknown, lastIns: unknown, term: unknown, nextBid: unknown, airFn: unknown, ctx: unknown, st: unknown): unknown {
  const targs = xaAirTermArgs(term);
  const cname = xaAirVOpArg1(head(targs));
  const tbref = xaBeX64BrefSubst(cname, 1n, nth(1n, targs));
  const fbref = xaBeX64BrefSubst(cname, 0n, nth(2n, targs));
  const dataMap = al_at(ctx, 1n);
  const locMap = al_at(ctx, 2n);
  const vmap = al_at(ctx, 3n);
  const fr = al_at(ctx, 4n);
  const tinfo = xaBeX64AndTestInfo(prevIns, lastIns, al_at(ctx, 8n), locMap, vmap, fr);
  const kind = nth(0n, tinfo);
  const cc = nth(1n, tinfo);
  const st1 = (al_eq(kind, sym("lea")) ? (() => {
    const opX = nth(2n, tinfo);
    const k = nth(3n, tinfo);
    const mask = nth(4n, tinfo);
    const sg0 = xaBeX64OpGprId(xaBeX64VregLoc(nth(5n, tinfo), locMap, vmap, fr));
    const xg = xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(opX), locMap, vmap, fr));
    const sg = (((sg0 >= 0n) && (!(sg0 === 4n)) && (!(sg0 === 5n)) && (!(sg0 === xg))) ? sg0 : 11n);
    if (((xg >= 0n) && (!(xg === 4n)))) {
      const __th_1 = st;
      const __th_2 = xaBeX64Emit([14n, sg, xg, al_wrap((0n - k))], __th_1);
      return xaBeX64Emit([13n, sg, mask], __th_2);
    } else {
      const __th_1 = st;
      const __th_2 = xaBeX64LoadOpGpr(opX, sg, locMap, vmap, fr, null, dataMap, __th_1);
      const __th_3 = xaBeX64Emit([14n, sg, sg, al_wrap((0n - k))], __th_2);
      return xaBeX64Emit([13n, sg, mask], __th_3);
    }
  })() : (al_eq(kind, sym("imm")) ? (() => {
    const opX = nth(2n, tinfo);
    const mask = nth(3n, tinfo);
    const xg = (
      al_eq(xaAirVOpTag(opX), sym("var"))
        ? xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(opX), locMap, vmap, fr))
        : -1n
    );
    if ((xg >= 0n)) {
      return xaBeX64Emit([13n, xg, mask], st);
    } else {
      const __th_1 = st;
      const __th_2 = xaBeX64LoadOpGpr(opX, 11n, locMap, vmap, fr, null, dataMap, __th_1);
      return xaBeX64Emit([13n, 11n, mask], __th_2);
    }
  })() : (al_eq(kind, sym("imm64")) ? (() => {
    const __th_1 = st;
    const __th_2 = xaBeX64Emit([4n, 11n, nth(3n, tinfo)], __th_1);
    return xaBeX64Emit([28n, nth(2n, tinfo), 11n], __th_2);
  })() : xaBeX64Emit([28n, nth(2n, tinfo), nth(3n, tinfo)], st))));
  return xaBeX64EmitCcBr(cc, bid, tbref, fbref, nextBid, airFn, ctx, st1);
}

/**
 * Recognize the inline TC-window probe `w = call.rt rt_w1d_vec_writable|rt_w1d_in_nursery(obj)` (single use) tested
 * by `l.ne w 0` / `l.eq w 0` (either operand order) as the last two instructions of a block, so its `br` lowers to
 * direct jumps (`xa-be-x64-lower-fused-wr-br`). Returns `(list vw-p eq-p obj-op)` or nil.
 */
export function xaBeX64WrTestInfo(prevIns: unknown, lastIns: unknown, useCntM: unknown): unknown {
  const lop0 = xaAirInstOp(lastIns);
  const lop = (stringp(lop0) ? lop0 : al_str(lop0));
  const pop0 = xaAirInstOp(prevIns);
  const pop = (stringp(pop0) ? pop0 : al_str(pop0));
  if ((!((al_equal(lop, "l.eq") || al_equal(lop, "l.ne")) && al_equal(pop, "call.rt")))) {
    return null;
  } else {
    const largs = xaAirInstArgs(lastIns);
    const la0 = nth(0n, largs);
    const la1 = nth(1n, largs);
    const wname = ((al_eq(xaAirVOpTag(la0), sym("var")) &&
      al_eq(xaAirVOpTag(la1), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(la1), 0n)) ? xaAirVOpArg1(la0) : ((al_eq(xaAirVOpTag(la1), sym("var")) &&
      al_eq(xaAirVOpTag(la0), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(la0), 0n)) ? xaAirVOpArg1(la1) : null));
    const pargs = xaAirInstArgs(prevIns);
    const pdsts = xaAirInstDsts(prevIns);
    const rtn = xaAirVCalleeName(pargs);
    if (((!(wname === null)) &&
      (xaListLen(largs) === 2n) &&
      (al_equal(rtn, "rt_w1d_vec_writable") || al_equal(rtn, "rt_w1d_in_nursery")) &&
      (xaListLen(pargs) === 2n) &&
      pairp(pdsts) &&
      (tail(pdsts) === null) &&
      al_equal(xaAirVDstName(head(pdsts)), wname) &&
      al_equal(xaBeX64UseCnt(useCntM, wname), 1n))) {
      return [al_equal(rtn, "rt_w1d_vec_writable"), al_equal(lop, "l.eq"), nth(1n, pargs)];
    } else {
      return null;
    }
  }
}

/**
 * Lower a fused TC-window probe + `l.eq`/`l.ne 0` + `br` (fusible kind 3) as direct jumps: the probe's miss edge
 * (an out-of-line copy stub when the edge carries block arguments) and its writable edge (copies inline after the hot
 * nursery window), so neither the probe's 0/1 result nor the b1 compare is materialized.
 */
export function xaBeX64LowerFusedWrBr(bid: unknown, prevIns: unknown, lastIns: unknown, term: unknown, nextBid: unknown, airFn: unknown, ctx: unknown, st: unknown): unknown {
  const targs = xaAirTermArgs(term);
  const cname = xaAirVOpArg1(head(targs));
  const tbref0 = xaBeX64BrefSubst(cname, 1n, nth(1n, targs));
  const fbref0 = xaBeX64BrefSubst(cname, 0n, nth(2n, targs));
  const info = xaBeX64WrTestInfo(prevIns, lastIns, al_at(ctx, 8n));
  const eqP = nth(1n, info);
  const bjoinM = al_at(ctx, 9n);
  const wbref1 = (al_truthy(eqP) ? fbref0 : tbref0);
  const nbref1 = (al_truthy(eqP) ? tbref0 : fbref0);
  const wbref = ((bjoinM === null) ? wbref1 : xaBeX64ResolveBref(wbref1, bjoinM, 6n));
  const nbref = ((bjoinM === null) ? nbref1 : xaBeX64ResolveBref(nbref1, bjoinM, 6n));
  const wbid = ((al_at(ctx, 7n)).get(xaAirVOpArg1(wbref)) ?? null);
  const nbid = ((al_at(ctx, 7n)).get(xaAirVOpArg1(nbref)) ?? null);
  const wlbl = xaBeX64BlockLabel(al_at(ctx, 6n), wbid);
  const nlbl = xaBeX64BlockLabel(al_at(ctx, 6n), nbid);
  const wmovs = xaBeX64BrefEdgeMovs(wbref, airFn, ctx);
  const nmovs = xaBeX64BrefEdgeMovs(nbref, airFn, ctx);
  const wecP = al_or(
    xaBeX64EdgeHasConstP(xaAirVOpArg2(wbref)),
    () => (pairp(wmovs) || pairp(xaBeX64BackedgeScrubLocs(wbref, airFn, ctx)))
  );
  const necP = al_or(
    xaBeX64EdgeHasConstP(xaAirVOpArg2(nbref)),
    () => (pairp(nmovs) || pairp(xaBeX64BackedgeScrubLocs(nbref, airFn, ctx)))
  );
  const nr = (al_truthy(necP) ? xaBeX64NewLbl(".Lvwn_", st) : cons(nlbl, st));
  const st1 = (
    al_truthy(necP)
      ? xaBeX64EmitColdEdgeStub(head(nr), nmovs, nbref, nlbl, airFn, ctx, tail(nr))
      : tail(nr)
  );
  const wr = (al_truthy(wecP) ? xaBeX64NewLbl(".Lvww_", st1) : cons(wlbl, st1));
  const wNextP = (al_bool((!(nextBid === null))) && al_bool((wbid === nextBid)));
  const st2 = xaBeX64EmitWrProbeBr(
    nth(0n, info),
    nth(2n, info),
    head(wr),
    head(nr),
    (al_truthy(wecP) ? wecP : wNextP),
    al_at(ctx, 2n),
    al_at(ctx, 3n),
    al_at(ctx, 4n),
    al_at(ctx, 1n),
    tail(wr)
  );
  if (al_truthy(wecP)) {
    const st3 = (() => {
      const __th_1 = st2;
      const __th_2 = xaBeX64Emit([0n, head(wr)], __th_1);
      return xaBeX64EmitEdgeCopiesMovs(wmovs, wbref, airFn, ctx, __th_2);
    })();
    if (al_truthy(wNextP)) {
      return st3;
    } else {
      return xaBeX64Emit([7n, wlbl], st3);
    }
  } else {
    return st2;
  }
}

/** Lower a fused compare/fcmp/ovf + `br` pair directly from RFLAGS without materializing a b1 boolean. */
export function xaBeX64LowerFusedBr(bid: unknown, lastIns: unknown, term: unknown, nextBid: unknown, airFn: unknown, ctx: unknown, st: unknown): unknown {
  const lop0 = xaAirInstOp(lastIns);
  const lop = (stringp(lop0) ? lop0 : al_str(lop0));
  const largs = xaAirInstArgs(lastIns);
  const ldsts = xaAirInstDsts(lastIns);
  const targs = xaAirTermArgs(term);
  const cname = xaAirVOpArg1(head(targs));
  const tbref = xaBeX64BrefSubst(cname, 1n, nth(1n, targs));
  const fbref = xaBeX64BrefSubst(cname, 0n, nth(2n, targs));
  const dataMap = al_at(ctx, 1n);
  const locMap = al_at(ctx, 2n);
  const vmap = al_at(ctx, 3n);
  const fr = al_at(ctx, 4n);
  const valtbl = xaAirFnValtbl(airFn);
  if (al_truthy(xaBeX64CmpOpP(lop))) {
    const cc0 = xaBeX64CmpOpCc(lop);
    const cres = xaBeX64EmitCmpFlagsCc(cc0, null, nth(0n, largs), nth(1n, largs), locMap, vmap, fr, dataMap, st);
    return xaBeX64EmitCcBr(head(cres), bid, tbref, fbref, nextBid, airFn, ctx, tail(cres));
  } else if (al_equal(lop, "l.fcmp")) {
    const fres = xaBeX64EmitFcmpFlags(largs, valtbl, locMap, vmap, fr, dataMap, st);
    const pred = head(fres);
    const st1 = tail(fres);
    if ((al_equal(pred, "oeq") ||
      al_equal(pred, "eq") ||
      al_equal(pred, "une") ||
      al_equal(pred, "ne") ||
      al_equal(pred, "ord") ||
      al_equal(pred, "uno"))) {
      return xaBeX64EmitFcmp2Br(pred, bid, tbref, fbref, nextBid, airFn, ctx, st1);
    } else if (al_equal(pred, "ueq")) {
      return xaBeX64EmitCcBr("e", bid, tbref, fbref, nextBid, airFn, ctx, st1);
    } else if (al_equal(pred, "one")) {
      return xaBeX64EmitCcBr("ne", bid, tbref, fbref, nextBid, airFn, ctx, st1);
    } else if ((al_equal(pred, "ult") || al_equal(pred, "ugt"))) {
      return xaBeX64EmitCcBr("b", bid, tbref, fbref, nextBid, airFn, ctx, st1);
    } else if ((al_equal(pred, "ule") || al_equal(pred, "uge"))) {
      return xaBeX64EmitCcBr("be", bid, tbref, fbref, nextBid, airFn, ctx, st1);
    } else if ((al_equal(pred, "ole") || al_equal(pred, "le") || al_equal(pred, "oge") || al_equal(pred, "ge"))) {
      return xaBeX64EmitCcBr("ae", bid, tbref, fbref, nextBid, airFn, ctx, st1);
    } else {
      return xaBeX64EmitCcBr("a", bid, tbref, fbref, nextBid, airFn, ctx, st1);
    }
  } else if (al_equal(lop, "l.cas")) {
    const hasTy = (pairp(largs) && al_eq(xaAirVOpTag(head(largs)), sym("imm-type")));
    const rem = (al_truthy(hasTy) ? tail(largs) : largs);
    const d0Xloc = xaBeX64VregLoc(xaAirVDstName(head(ldsts)), locMap, vmap, fr);
    const st1 = xaBeX64EmitCas64Core(
      d0Xloc,
      nth(0n, rem),
      nth(1n, rem),
      nth(2n, rem),
      nth(3n, rem),
      locMap,
      vmap,
      fr,
      dataMap,
      st
    );
    return xaBeX64EmitCcBr("e", bid, tbref, fbref, nextBid, airFn, ctx, st1);
  } else {
    const d0Xloc = xaBeX64VregLoc(xaAirVDstName(head(ldsts)), locMap, vmap, fr);
    const rrOp = ((al_equal(lop, "l.add.ovf") || al_equal(lop, "l.add.c")) ? 23n : ((al_equal(lop, "l.sub.ovf") || al_equal(lop, "l.sub.c")) ? 24n : 37n));
    const cc = ((al_equal(lop, "l.add.c") || al_equal(lop, "l.sub.c")) ? "b" : "o");
    const st1 = xaBeX64EmitAluOvfCore(
      rrOp,
      cc,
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
    return xaBeX64EmitCcBr(cc, bid, tbref, fbref, nextBid, airFn, ctx, st1);
  }
}

/** Return true if any block in `blks` carries the `"handler"` attribute (local `xa-try` catch landing pad). */
export function xaBeX64FnHasHandlerP(blks: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(xaAirVBlkAt(blks, i)), "handler"))) {
    return true;
  } else {
    return xaBeX64FnHasHandlerP(blks, al_wrap((i + 1n)), n);
  }
}

/**
 * Nil-fill counted GC spill slots `s .. lim - 1` inside a cold noreturn `(trap user ...)` block after staging
 * its `argv` so `xa-gcd-run` kills those slots locally instead of nil-filling them in the hot function prologue.
 */
export function xaBeX64EmitNilGcRange(s: unknown, lim: unknown, st: unknown): unknown {
  if ((s >= lim)) {
    return st;
  } else {
    return xaBeX64EmitNilGcRange(al_wrap((s + 1n)), lim, xaBeX64Emit([142n, 5n, xaBeX64GcSlotOff(s), 7n], st));
  }
}

/** Emit an x86-64 inline trap call, establishing an rbp frame first when frameless so backtraces include the leaf. */
export function xaBeX64EmitTrapCall(lbl: unknown, fr: unknown, st: unknown): unknown {
  const st1 = (al_truthy(xaBeX64FrFramelessP(fr)) ? xaBeX64EmitSeq([[18n, 5n], [1n, 5n, 4n]], st) : st);
  return xaBeX64EmitSeq([[9n, lbl], [75n]], st1);
}

/** Emit a cold-path x86-64 trap call with a minimal rbp frame when frameless so backtraces preserve the trapping leaf. */
export function xaBeX64EmitTrapCallCold(lbl: unknown, fr: unknown, st: unknown): unknown {
  const st1 = (
    al_truthy(xaBeX64FrFramelessP(fr))
      ? xaBeX64EmitCold([1n, 5n, 4n], xaBeX64EmitCold([18n, 5n], st))
      : st
  );
  return xaBeX64EmitCold([75n], xaBeX64EmitCold([9n, lbl], st1));
}

/** Map an AIR trap kind (type, bounds, div0, arity, overflow, cap, stack, fuel, oom, etc.) to its runtime trap symbol. */
export function xaBeX64TrapLabel(kind: unknown): unknown {
  switch (kind) {
    case "type":
    {
      return "rt_err_type";
    }
    case "pair":
    {
      return "rt_err_pair";
    }
    case "int":
    {
      return "rt_err_not_num";
    }
    case "i64":
    {
      return "rt_err_i64_val";
    }
    case "bounds":
    {
      return "rt_prim_oob";
    }
    case "div0":
    {
      return "rt_div_zero";
    }
    case "arity":
    {
      return "rt_err_arity";
    }
    case "overflow":
    {
      return "rt_err_i64raw_ovf";
    }
    case "cap":
    {
      return "rt_sb_cap_err";
    }
    case "stack":
    {
      return "rt_sb_stack_err";
    }
    case "fuel":
    {
      return "rt_sandbox_fuel_err";
    }
    case "oom":
    {
      return "rt_gc_oom";
    }
    default:
    {
      return "rt_err_type";
    }
  }
}

/** Lower all AIR block terminators (jump, br, switch, ret, tailcall/ *, h.catch-ret with arena unwind, trap, unreachable). */
export function xaBeX64LowerTerm(bid: unknown, term: unknown, nextBid: unknown, airFn: unknown, ctx: unknown, st: unknown): unknown {
  if ((term === null)) {
    return st;
  } else {
    const op0 = xaAirTermOp(term);
    const opstr = (stringp(op0) ? op0 : al_str(op0));
    const args = xaAirTermArgs(term);
    const fnLblMap = al_at(ctx, 0n);
    const dataMap = al_at(ctx, 1n);
    const locMap = al_at(ctx, 2n);
    const vmap = al_at(ctx, 3n);
    const fr = al_at(ctx, 4n);
    const raRes = al_at(ctx, 5n);
    const blkLblMap = al_at(ctx, 6n);
    const bmap = al_at(ctx, 7n);
    const valtbl = xaAirFnValtbl(airFn);
    const pcs = xaAirRaResParcopies(raRes);
    if (al_equal(opstr, "jump")) {
      return xaBeX64EmitJumpToBref(bid, head(args), nextBid, airFn, ctx, st);
    } else if (al_equal(opstr, "br")) {
      const opC = nth(0n, args);
      const tbref = nth(1n, args);
      const fbref = nth(2n, args);
      const cg = (
        al_eq(xaAirVOpTag(opC), sym("var"))
          ? xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(opC), locMap, vmap, fr))
          : -1n
      );
      const stTst = (
        (cg >= 0n)
          ? xaBeX64Emit([28n, cg, cg], st)
          : (() => {
            const __th_1 = st;
            const __th_2 = xaBeX64LoadOpGpr(opC, 11n, locMap, vmap, fr, null, dataMap, __th_1);
            return xaBeX64Emit([28n, 11n, 11n], __th_2);
          })()
      );
      return xaBeX64EmitCcBr("ne", bid, tbref, fbref, nextBid, airFn, ctx, stTst);
    } else if (al_equal(opstr, "switch")) {
      const jinfo = xaBeX64SwitchJtblInfoFn(airFn, args, valtbl);
      if ((!(jinfo === null))) {
        return xaBeX64EmitSwitchJtbl(bid, jinfo, nextBid, airFn, ctx, st);
      } else {
        const opScrut = head(args);
        const sty = xaAirVOpType(opScrut, valtbl);
        const scrutValP = xaAirVTypeIsP(sty, "val");
        const revRest = reverse(tail(args));
        const defBref = head(revRest);
        const arms = reverse(tail(revRest));
        return xaBeX64EmitSwitchArms(bid, opScrut, scrutValP, arms, defBref, nextBid, airFn, ctx, st);
      }
    } else if (al_equal(opstr, "ret")) {
      return xaBeX64EmitRet(args, airFn, ctx, st);
    } else if ((al_equal(opstr, "tailcall") || al_equal(opstr, "tailcall.u"))) {
      const cname = xaAirVCalleeName(args);
      const flbl = xaBeX64FnLbl(cname, fnLblMap);
      const tg = xaBeX64RetguardCode(xaAirTermAttrs(term));
      const td = ((al_len(ctx) > 13n) ? al_vec_ref(ctx, 13n) : null);
      const st0 = (
        (!(xaAirIntAbiAttr(term) === null))
          ? xaBeX64EmitAbiArgsSetup(term, tail(args), null, valtbl, locMap, vmap, fr, dataMap, td, true, st)
          : xaBeX64EmitFixedArgsSetup(tail(args), null, valtbl, locMap, vmap, fr, dataMap, st)
      );
      const st1 = (() => {
        const __th_1 = st0;
        const __th_2 = xaBeX64EmitProfExit(fr, __th_1);
        return xaBeX64EmitEpilogue(fr, __th_2);
      })();
      if ((tg === null)) {
        return xaBeX64Emit([7n, flbl], st1);
      } else {
        const __th_1 = st1;
        const __th_2 = xaBeX64Emit([15n, 11n, flbl], __th_1);
        const __th_3 = xaBeX64Emit([4n, 0n, tg], __th_2);
        return xaBeX64Emit([7n, "rt_tail_guard"], __th_3);
      }
    } else if (al_equal(opstr, "tailcall.clo")) {
      return xaBeX64EmitTailcallClo(args, xaAirTermAttrs(term), airFn, ctx, st);
    } else if (al_equal(opstr, "tailcall.rt")) {
      return xaBeX64LowerTermTailcallRt(args, term, valtbl, locMap, vmap, fr, dataMap, st);
    } else if (al_equal(opstr, "h.catch-ret")) {
      return xaBeX64LowerTermCatchRet(args, locMap, vmap, fr, dataMap, st);
    } else if (al_equal(opstr, "trap")) {
      return xaBeX64LowerTermTrap(args, airFn, locMap, vmap, fr, dataMap, st);
    } else if (al_equal(opstr, "unreachable")) {
      return xaBeX64EmitTrapCall("rt_err_type", fr, st);
    } else {
      throw new Error(("Unknown AIR terminator: " + opstr));
    }
  }
}

/** Lower a `tailcall.rt` terminator (variadic RT ABI via (argc, argv_ptr) or SysV fixed-arg ABI). */
export function xaBeX64LowerTermTailcallRt(args: unknown, term: unknown, valtbl: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const rtName = xaAirVCalleeName(args);
  const cargs = tail(args);
  const varP = xaBeX64RtVariadicP(rtName);
  const tg = xaBeX64RetguardCode(xaAirTermAttrs(term));
  if (al_truthy(varP)) {
    const argc = xaListLen(cargs);
    const st1 = (() => {
      const __th_1 = st;
      const __th_2 = xaBeX64StageArgvLoop(cargs, 0n, argc, fr, locMap, vmap, dataMap, __th_1);
      const __th_3 = xaBeX64Emit([4n, 7n, argc], __th_2);
      const __th_4 = xaBeX64Emit(((argc === 0n) ? [4n, 6n, 0n] : [14n, 6n, 5n, xaBeX64StageArgvOff(fr, argc)]), __th_3);
      const __th_5 = xaBeX64Emit([150n, 224n, 0n], __th_4);
      const __th_6 = xaBeX64Emit([9n, rtName], __th_5);
      return xaBeX64ScrubStageSlots(argc, fr, __th_6);
    })();
    if ((tg === null)) {
      return xaBeX64EmitMvFwdEpilogue(fr, st1);
    } else {
      const __th_1 = st1;
      const __th_2 = xaBeX64Emit([4n, 11n, tg], __th_1);
      const __th_3 = xaBeX64Emit([9n, "rt_tail_guard_chk"], __th_2);
      const __th_4 = xaBeX64EmitProfExit(fr, __th_3);
      const __th_5 = xaBeX64EmitEpilogue(fr, __th_4);
      return xaBeX64Emit([21n], __th_5);
    }
  } else {
    const st1 = (() => {
      const __th_1 = st;
      const __th_2 = xaBeX64EmitFixedArgsSetup(cargs, null, valtbl, locMap, vmap, fr, dataMap, __th_1);
      const __th_3 = xaBeX64EmitProfExit(fr, __th_2);
      return xaBeX64EmitEpilogue(fr, __th_3);
    })();
    if ((tg === null)) {
      return xaBeX64Emit([7n, rtName], st1);
    } else {
      const __th_1 = st1;
      const __th_2 = xaBeX64Emit([15n, 11n, rtName], __th_1);
      const __th_3 = xaBeX64Emit([4n, 0n, tg], __th_2);
      return xaBeX64Emit([7n, "rt_tail_guard"], __th_3);
    }
  }
}

/** Emit a list of x86-64 IR instructions sequentially into codegen state `st`. */
// local
function xaBeX64EmitSeq(xs: unknown, st: unknown): unknown {
  if ((xs === null)) {
    return st;
  } else {
    return xaBeX64EmitSeq(tail(xs), xaBeX64Emit(head(xs), st));
  }
}

/** Lower an `h.catch-ret` terminator unwinding active arenas and returning 0/1/N values to the handler. */
export function xaBeX64LowerTermCatchRet(args: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const m = xaListLen(args);
  if ((m === 0n)) {
    return xaBeX64EmitSeq([[150n, 224n, 0n], [4n, 7n, 7n], [7n, "rt_unwind_return"]], st);
  } else if ((m === 1n)) {
    const __th_1 = st;
    const __th_2 = xaBeX64Emit([150n, 224n, 0n], __th_1);
    const __th_3 = xaBeX64LoadOpGpr(head(args), 7n, locMap, vmap, fr, true, dataMap, __th_2);
    return xaBeX64Emit([7n, "rt_unwind_return"], __th_3);
  } else {
    const lnoaR = xaBeX64NewLbl(".Lcrna_", st);
    const lnoa = head(lnoaR);
    const st1 = xaBeX64StoreMvExtra(args, 0n, true, locMap, vmap, fr, dataMap, tail(lnoaR));
    const mvPairs = xaBeX64MvRegPairsTyped(args, ["rdi", "rdx", "rcx", "r8"], true, locMap, vmap, null, null);
    const movs = ((head(mvPairs) === null) ? null : xaAirRaResolveParcopy(head(mvPairs), "r11"));
    const __th_1 = (
      (pairp(movs) && al_eq(head(movs), sym("err")))
        ? (() => { throw new Error(("catch-ret parcopy err: " + nth(1n, movs))); })()
        : xaBeX64EmitParcopyMovs(movs, fr, st1)
    );
    const __th_2 = xaBeX64LoadImmTypedArgs(tail(mvPairs), locMap, vmap, fr, dataMap, __th_1);
    return xaBeX64EmitSeq([
      [70n, 9n, 208n],
      [10n, 9n, 0n],
      [5n, "e", "rt_unwind_return"],
      [70n, 0n, 65496n],
      [10n, 0n, 0n],
      [5n, "e", lnoa],
      [18n, 7n],
      [18n, 2n],
      [18n, 1n],
      [18n, 8n],
      [18n, 9n],
      [1n, 10n, 4n],
      [31n, 4n, -16n],
      [18n, 10n],
      [12n, 4n, 8n],
      [2n, 7n, 9n, 8n],
      [1n, 6n, 9n],
      [9n, "rt_arena_unwind_to"],
      [11n, 4n, 8n],
      [19n, 10n],
      [1n, 4n, 10n],
      [19n, 9n],
      [19n, 8n],
      [19n, 1n],
      [19n, 2n],
      [19n, 7n],
      [0n, lnoa],
      [4n, 11n, m],
      [71n, 216n, 11n],
      [2n, 10n, 9n, 16n],
      [71n, 224n, 10n],
      [2n, 10n, 9n, 0n],
      [71n, 208n, 10n],
      [2n, 5n, 9n, 8n],
      [2n, 4n, 9n, 16n],
      [2n, 11n, 9n, 24n],
      [1n, 0n, 7n],
      [60n, 11n]
    ], __th_2);
  }
}

/** Lower a `trap` terminator (user `error` w/ argv, typed `i64`-guard trap w/ bad value, or unary rt_err_* trap). */
export function xaBeX64LowerTermTrap(args: unknown, airFn: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const kind = al_str(xaAirVOpArg1(head(args)));
  if (al_equal(kind, "leaf_bail")) {
    return xaBeX64LeafBailLower(dataMap, st);
  } else if (al_equal(kind, "user")) {
    const targs = tail(args);
    const argc = xaListLen(targs);
    const st1 = xaBeX64StageArgvLoop(targs, 0n, argc, fr, locMap, vmap, dataMap, st);
    const st2 = (
      ((argc > 0n) &&
        al_truthy(xaBeX64FrCountedP(fr)) &&
        al_truthy(xaCmodO2P(nth(2n, st1))) &&
        (xaBeX64FrNTot(fr) <= 50n) &&
        al_truthy((() => {
          const fblks = xaAirFnBlocks(airFn);
          return al_bool((!(al_truthy(xaBeX64FnHasHandlerP(fblks, 0n, xaAirVNblks(fblks))))));
        })()))
        ? xaBeX64EmitNilGcRange(xaListLen(xaBeX64FrSavedRoots(fr)), xaBeX64FrStageStart(fr), st1)
        : st1
    );
    const __th_1 = st2;
    const __th_2 = xaBeX64Emit([4n, 7n, argc], __th_1);
    const __th_3 = xaBeX64Emit(((argc === 0n) ? [4n, 6n, 0n] : [14n, 6n, 5n, xaBeX64StageArgvOff(fr, argc)]), __th_2);
    return xaBeX64EmitTrapCall("rt_b_error", fr, __th_3);
  } else if ((al_equal(kind, "i64") && pairp(tail(args)))) {
    const __th_1 = st;
    const __th_2 = xaBeX64LoadOpGpr(nth(1n, args), 7n, locMap, vmap, fr, null, dataMap, __th_1);
    const __th_3 = xaBeX64Emit([1n, 6n, 7n], __th_2);
    return xaBeX64EmitTrapCall(xaBeX64TrapLabel(kind), fr, __th_3);
  } else {
    return xaBeX64EmitTrapCall(xaBeX64TrapLabel(kind), fr, st);
  }
}

/** Gather RA locations, resolved x64 operands, and liveness flags for a catch handler block's parameters. */
export function xaBeX64CollectHandlerParams(params: unknown, locMap: unknown, vmap: unknown, fr: unknown, raAcc: unknown, xlAcc: unknown, liveAcc: unknown): unknown {
  if ((params === null)) {
    return [reverse(raAcc), reverse(xlAcc), reverse(liveAcc)];
  } else {
    const pname = xaAirVParamName(head(params));
    const vid = xaAirRaVmapGet(vmap, pname);
    const liveP = xaBeX64LiveVidP(xaBeX64FrLiveM(fr), vid);
    const raloc = (locMap.get(vid) ?? null);
    const xloc = xaBeX64ResolveLoc(raloc, fr);
    return xaBeX64CollectHandlerParams(tail(params), locMap, vmap, fr, cons(raloc, raAcc), cons(xloc, xlAcc), cons(liveP, liveAcc));
  }
}

/**
 * Emit catch-handler landing-pad prologue: restore callee-saved roots, scrub non-payload caller-saved regs
 * (TC catch pointers and dead thrower regs), and receive caught payloads while clearing the MV marker.
 */
export function xaBeX64EmitHandlerEntry(blk: unknown, ctx: unknown, st: unknown): unknown {
  const fr = al_at(ctx, 4n);
  const locMap = al_at(ctx, 2n);
  const vmap = al_at(ctx, 3n);
  const params = xaAirBlkParams(blk);
  const np = xaListLen(params);
  const st0 = xaBeX64RestoreRootsCounted(xaBeX64FrSavedRoots(fr), 0n, st);
  const st1 = xaBeX64EmitSeq([[163n, 6n, 6n], [163n, 7n, 7n], [163n, 9n, 9n], [163n, 10n, 10n]], st0);
  if ((np === 0n)) {
    return xaBeX64EmitSeq([[163n, 1n, 1n], [163n, 2n, 2n], [163n, 8n, 8n], [150n, 224n, 0n]], st1);
  } else if ((np === 1n)) {
    const p0 = head(params);
    const pname = xaAirVParamName(p0);
    const live0 = xaBeX64VnameLiveP(pname, vmap, xaBeX64FrLiveM(fr));
    const st1b = xaBeX64EmitSeq([[163n, 1n, 1n], [163n, 2n, 2n], [163n, 8n, 8n]], st1);
    const st2 = (al_truthy(live0) ? xaBeX64StoreGpr(xaBeX64VregLoc(pname, locMap, vmap, fr), 0n, st1b) : st1b);
    return xaBeX64Emit([150n, 224n, 0n], st2);
  } else {
    const hp = xaBeX64CollectHandlerParams(params, locMap, vmap, fr, null, null, null);
    const st2 = xaBeX64EmitMvGprRecvCore(nth(0n, hp), nth(1n, hp), nth(2n, hp), fr, null, st1);
    return xaBeX64ScrubUnusedMvRegs(nth(1n, hp), nth(2n, hp), 0n, st2);
  }
}

/**
 * Classify a narrow l.load* /l.loadx plus the single-use l.zext/l.sext of its result as one fused load: 'zext (emit
 * the zero-extending load) or 'sext (the plain movsx/movsxd load already sign-extends to 64 bits), else nil.
 */
export function xaBeX64FusibleLoadExtKind(ins0: unknown, ins1: unknown, useCntM: unknown): unknown {
  const op1Raw = xaAirInstOp(ins1);
  const op1 = (stringp(op1Raw) ? op1Raw : al_str(op1Raw));
  const ek = (al_equal(op1, "l.zext") ? sym("zext") : (al_equal(op1, "l.sext") ? sym("sext") : null));
  if ((ek === null)) {
    return null;
  } else {
    const op0Raw = xaAirInstOp(ins0);
    const op0 = (stringp(op0Raw) ? op0Raw : al_str(op0Raw));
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
        if ((al_equal(xaBeX64UseCnt(useCntM, vname), 1n) &&
          al_eq(xaAirVOpTag(src1), sym("var")) &&
          al_equal(xaAirVOpArg1(src1), vname) &&
          al_truthy((
            al_eq(ek, sym("zext"))
              ? (
                (
                  al_equal(mty0, "i8") &&
                  (al_equal(dty0, "i8") && (al_equal(dty1, "i64") || al_equal(dty1, "i32")))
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

/**
 * Fuse a single-use integer comparison immediately feeding `l.select` into direct `cmp` + `cmovcc`,
 * avoiding `setcc` + `movzx` + `test` materialization while respecting operand aliasing and flag safety.
 */
export function xaBeX64TryCmpSelect(ins0: unknown, ins1: unknown, ctx: unknown, st: unknown): unknown {
  const op1Raw = xaAirInstOp(ins1);
  const op1 = (stringp(op1Raw) ? op1Raw : al_str(op1Raw));
  if ((!(al_equal(op1, "l.select")))) {
    return null;
  } else {
    const op0Raw = xaAirInstOp(ins0);
    const op0 = (stringp(op0Raw) ? op0Raw : al_str(op0Raw));
    if ((!al_truthy(xaBeX64CmpOpP(op0)))) {
      return null;
    } else {
      const d0s = xaAirInstDsts(ins0);
      const d1s = xaAirInstDsts(ins1);
      const a1s = xaAirInstArgs(ins1);
      if ((!(pairp(d0s) &&
        (tail(d0s) === null) &&
        pairp(d1s) &&
        (tail(d1s) === null) &&
        pairp(a1s) &&
        al_eq(xaAirVOpTag(head(a1s)), sym("var"))))) {
        return null;
      } else {
        const cname = xaAirVDstName(head(d0s));
        if ((!(al_equal(xaAirVOpArg1(head(a1s)), cname) && al_equal(xaBeX64UseCnt(al_at(ctx, 8n), cname), 1n)))) {
          return null;
        } else {
          const dataMap = al_at(ctx, 1n);
          const locMap = al_at(ctx, 2n);
          const vmap = al_at(ctx, 3n);
          const fr = al_at(ctx, 4n);
          const dstXloc = xaBeX64VregLoc(xaAirVDstName(head(d1s)), locMap, vmap, fr);
          const dg = xaBeX64OpGprId(dstXloc);
          const opT = nth(1n, a1s);
          const opF = nth(2n, a1s);
          if ((!((dg >= 0n) &&
            al_truthy(xaBeX64SelArmOkP(opT, locMap, vmap, fr)) &&
            al_truthy(xaBeX64SelArmOkP(opF, locMap, vmap, fr))))) {
            return null;
          } else {
            const a0s = xaAirInstArgs(ins0);
            const opA = nth(0n, a0s);
            const opB = nth(1n, a0s);
            const ag = xaBeX64SelOpGpr(opA, locMap, vmap, fr);
            const bg = xaBeX64SelOpGpr(opB, locMap, vmap, fr);
            const tg = xaBeX64SelOpGpr(opT, locMap, vmap, fr);
            const fg = xaBeX64SelOpGpr(opF, locMap, vmap, fr);
            const safeT = ((tg >= 0n) ? true : xaBeX64ConstFlagsSafeP(opT));
            const safeF = ((fg >= 0n) ? true : xaBeX64ConstFlagsSafeP(opF));
            const cc0 = xaBeX64CmpOpCc(op0);
            const dgFree = (al_bool((!(dg === ag))) && al_bool((!(dg === bg))));
            if (((dg === tg) && (dg === fg))) {
              return st;
            } else if (((dg === tg) && al_truthy(safeF))) {
              const cres = xaBeX64EmitCmpFlagsCc(cc0, [dg], opA, opB, locMap, vmap, fr, dataMap, st);
              const inv = xaBeX64InvertCc(head(cres));
              const s1 = ((fg >= 0n) ? tail(cres) : xaBeX64LoadConstReg(opF, 11n, null, dataMap, tail(cres)));
              return xaBeX64Emit([76n, inv, dg, ((fg >= 0n) ? fg : 11n)], s1);
            } else if (((dg === fg) && al_truthy(safeT))) {
              const cres = xaBeX64EmitCmpFlagsCc(cc0, [dg], opA, opB, locMap, vmap, fr, dataMap, st);
              const eff = head(cres);
              const s1 = ((tg >= 0n) ? tail(cres) : xaBeX64LoadConstReg(opT, 11n, null, dataMap, tail(cres)));
              return xaBeX64Emit([76n, eff, dg, ((tg >= 0n) ? tg : 11n)], s1);
            } else if ((al_truthy(dgFree) && al_truthy(safeT))) {
              const s0 = xaBeX64EmitSelLoadGpr(opF, dg, fg, dataMap, st);
              const forb = ((tg >= 0n) ? [dg, tg] : [dg]);
              const cres = xaBeX64EmitCmpFlagsCc(cc0, forb, opA, opB, locMap, vmap, fr, dataMap, s0);
              const eff = head(cres);
              const s1 = ((tg >= 0n) ? tail(cres) : xaBeX64LoadConstReg(opT, 11n, null, dataMap, tail(cres)));
              return xaBeX64Emit([76n, eff, dg, ((tg >= 0n) ? tg : 11n)], s1);
            } else if ((al_truthy(dgFree) && al_truthy(safeF))) {
              const s0 = xaBeX64EmitSelLoadGpr(opT, dg, tg, dataMap, st);
              const forb = ((fg >= 0n) ? [dg, fg] : [dg]);
              const cres = xaBeX64EmitCmpFlagsCc(cc0, forb, opA, opB, locMap, vmap, fr, dataMap, s0);
              const inv = xaBeX64InvertCc(head(cres));
              const s1 = ((fg >= 0n) ? tail(cres) : xaBeX64LoadConstReg(opF, 11n, null, dataMap, tail(cres)));
              return xaBeX64Emit([76n, inv, dg, ((fg >= 0n) ? fg : 11n)], s1);
            } else if ((al_truthy(safeT) && al_truthy(safeF))) {
              const cres = xaBeX64EmitCmpFlagsCc(cc0, null, opA, opB, locMap, vmap, fr, dataMap, st);
              const eff = head(cres);
              const s1 = xaBeX64EmitSelLoadGpr(opF, dg, fg, dataMap, tail(cres));
              const s2 = ((tg >= 0n) ? s1 : xaBeX64LoadConstReg(opT, 11n, null, dataMap, s1));
              return xaBeX64Emit([76n, eff, dg, ((tg >= 0n) ? tg : 11n)], s2);
            } else {
              return null;
            }
          }
        }
      }
    }
  }
}

/**
 * Fuse `(l.shl idx k)` (k in 1..3) + `(l.add|l.ptr.add base s)` [+ `(l.load|l.store p disp)` [+ `l.zext`]]
 * into a single SIB `lea-sib` or indexed SIB load/store, and `(l.add|l.ptr.add base idx)` + i8 load/store into SIB.
 * Returns `(cons consumed-count new-st)` on match, else nil.
 */
// local
function xaBeX64TryShlAddMem(insts: unknown, i: unknown, n: unknown, airFn: unknown, ctx: unknown, st: unknown, ins0: unknown, shlP: unknown): unknown {
  const d0s = xaAirInstDsts(ins0);
  const useCntM = al_at(ctx, 8n);
  const dataMap = al_at(ctx, 1n);
  const locMap = al_at(ctx, 2n);
  const vmap = al_at(ctx, 3n);
  const fr = al_at(ctx, 4n);
  if ((al_truthy(shlP) &&
    pairp(d0s) &&
    (tail(d0s) === null) &&
    al_truthy(xaBeX64W64P(al_str(xaAirVDstType(head(d0s))))))) {
    const sname = xaAirVDstName(head(d0s));
    const a0s = xaAirInstArgs(ins0);
    const opIdx = nth(0n, a0s);
    const opK = nth(1n, a0s);
    const k = (al_eq(xaAirVOpTag(opK), sym("imm-i")) ? xaAirVOpArg1(opK) : -1n);
    const ig = xaBeX64SelOpGpr(opIdx, locMap, vmap, fr);
    if ((!(numberp(k) &&
      (k >= 1n) &&
      (k <= 3n) &&
      (ig >= 0n) &&
      (!((ig & 7n) === 4n)) &&
      al_equal(xaBeX64UseCnt(useCntM, sname), 1n)))) {
      return null;
    } else {
      const ins1 = xaAirVInstAt(insts, al_wrap((i + 1n)));
      const op1Raw = xaAirInstOp(ins1);
      const op1 = (stringp(op1Raw) ? op1Raw : al_str(op1Raw));
      const d1s = xaAirInstDsts(ins1);
      if ((!((al_equal(op1, "l.add") || al_equal(op1, "l.ptr.add")) &&
        pairp(d1s) &&
        (tail(d1s) === null) &&
        al_truthy(xaBeX64W64P(al_str(xaAirVDstType(head(d1s)))))))) {
        return null;
      } else {
        const a1s = xaAirInstArgs(ins1);
        const x0 = nth(0n, a1s);
        const x1 = nth(1n, a1s);
        const opBase = ((al_eq(xaAirVOpTag(x1), sym("var")) && al_equal(xaAirVOpArg1(x1), sname)) ? x0 : ((al_eq(xaAirVOpTag(x0), sym("var")) && al_equal(xaAirVOpArg1(x0), sname)) ? x1 : null));
        const bg = ((opBase === null) ? -1n : xaBeX64SelOpGpr(opBase, locMap, vmap, fr));
        const pname = xaAirVDstName(head(d1s));
        if ((bg < 0n)) {
          return null;
        } else {
          const mem3 = (
            ((al_wrap((i + 2n)) < n) &&
              al_equal(xaBeX64UseCnt(useCntM, pname), 1n) &&
              al_truthy(xaBeX64SibRegsOkP(bg, ig)) &&
              ((k === 3n) || (k === 2n)))
              ? xaBeX64TrySibMemTail(insts, al_wrap((i + 2n)), n, pname, bg, ig, k, airFn, ctx, st)
              : null
          );
          if ((!(mem3 === null))) {
            return cons(al_wrap((2n + head(mem3))), tail(mem3));
          } else {
            const pXloc = xaBeX64VregLoc(pname, locMap, vmap, fr);
            const dg = xaBeX64OpGprId(pXloc);
            const rd = ((dg >= 0n) ? dg : 11n);
            return cons(
              2n,
              (() => {
                const __th_1 = st;
                const __th_2 = xaBeX64Emit([148n, rd, bg, ig, k, 0n], __th_1);
                return xaBeX64StoreGpr(pXloc, rd, __th_2);
              })()
            );
          }
        }
      }
    }
  } else if (((!al_truthy(shlP)) &&
    pairp(d0s) &&
    (tail(d0s) === null) &&
    al_truthy(xaBeX64W64P(al_str(xaAirVDstType(head(d0s))))))) {
    const pname = xaAirVDstName(head(d0s));
    const a0s = xaAirInstArgs(ins0);
    const g0 = xaBeX64SelOpGpr(nth(0n, a0s), locMap, vmap, fr);
    const g1 = xaBeX64SelOpGpr(nth(1n, a0s), locMap, vmap, fr);
    if ((!(al_equal(xaBeX64UseCnt(useCntM, pname), 1n) &&
      (al_truthy(xaBeX64SibRegsOkP(g0, g1)) || al_truthy(xaBeX64SibRegsOkP(g1, g0)))))) {
      return null;
    } else {
      const swapP = al_bool((!(al_truthy(xaBeX64SibRegsOkP(g0, g1)))));
      const sb = (al_truthy(swapP) ? g1 : g0);
      const si = (al_truthy(swapP) ? g0 : g1);
      const mem2 = xaBeX64TrySibMemTail(insts, al_wrap((i + 1n)), n, pname, sb, si, 0n, airFn, ctx, st);
      if ((mem2 === null)) {
        return null;
      } else {
        return cons(al_wrap((1n + head(mem2))), tail(mem2));
      }
    }
  } else {
    return null;
  }
}

/**
 * Match a trailing non-atomic `l.load`/`l.load.imm` (plus optional `l.zext`) or `l.store` consuming pointer `pname`
 * computed as `bg + ig*(1<<k)` (k in {0,2,3}) and emit one direct x86-64 SIB memory op.
 */
export function xaBeX64TrySibMemTail(insts: unknown, mIdx: unknown, n: unknown, pname: unknown, bg: unknown, ig: unknown, k: unknown, airFn: unknown, ctx: unknown, st: unknown): unknown {
  const ins = xaAirVInstAt(insts, mIdx);
  const opRaw = xaAirInstOp(ins);
  const op = (stringp(opRaw) ? opRaw : al_str(opRaw));
  const args = xaAirInstArgs(ins);
  const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
  const rem = (al_truthy(hasTy) ? tail(args) : args);
  const opB = (pairp(rem) ? nth(0n, rem) : null);
  const opOff = ((pairp(rem) && pairp(tail(rem))) ? nth(1n, rem) : null);
  const disp = (
    ((!(opOff === null)) &&
      al_eq(xaAirVOpTag(opOff), sym("imm-i")) &&
      al_truthy(xaBeX64I32Fits(xaAirVOpArg1(opOff))))
      ? xaAirVOpArg1(opOff)
      : null
  );
  const dataMap = al_at(ctx, 1n);
  const locMap = al_at(ctx, 2n);
  const vmap = al_at(ctx, 3n);
  const fr = al_at(ctx, 4n);
  if ((!((!(opB === null)) &&
    al_eq(xaAirVOpTag(opB), sym("var")) &&
    al_equal(xaAirVOpArg1(opB), pname) &&
    (!(disp === null)) &&
    (!((bg === 5n) && (disp < 0n)))))) {
    return null;
  } else if ((al_equal(op, "l.load") || al_equal(op, "l.load.imm"))) {
    const dsts = xaAirInstDsts(ins);
    const d0 = head(dsts);
    const dty = al_str(xaAirVDstType(d0));
    const mty = (al_truthy(hasTy) ? al_str(xaAirVOpArg1(head(args))) : dty);
    if ((((k === 3n) || (k === 0n)) && al_truthy(xaBeX64W64P(mty)) && al_truthy(xaBeX64W64P(dty)))) {
      const dx = xaBeX64VregLoc(xaAirVDstName(d0), locMap, vmap, fr);
      const dg = xaBeX64OpGprId(dx);
      const rd = ((dg >= 0n) ? dg : 11n);
      const lop = ((k === 3n) ? 44n : 187n);
      return cons(
        1n,
        (() => {
          const __th_1 = st;
          const __th_2 = xaBeX64Emit(((disp === 0n) ? [lop, rd, bg, ig] : [lop, rd, bg, ig, disp]), __th_1);
          return xaBeX64StoreGpr(dx, rd, __th_2);
        })()
      );
    } else if (((al_equal(mty, "f64") || al_equal(mty, "f32")) &&
      al_equal(mty, dty) &&
      (xaBeX64OpXmmId(xaBeX64VregLoc(xaAirVDstName(d0), locMap, vmap, fr)) >= 0n))) {
      return cons(
        1n,
        xaBeX64Emit(
          [
            (al_equal(mty, "f64") ? 196n : 197n),
            xaBeX64OpXmmId(xaBeX64VregLoc(xaAirVDstName(d0), locMap, vmap, fr)),
            bg,
            ig,
            disp,
            k
          ],
          st
        )
      );
    } else if (((k === 2n) && al_equal(mty, "i32") && al_equal(dty, "i32"))) {
      const ek = (
        (al_wrap((mIdx + 1n)) < n)
          ? xaBeX64FusibleLoadExtKind(ins, xaAirVInstAt(insts, al_wrap((mIdx + 1n))), al_at(ctx, 8n))
          : null
      );
      const dIns = ((ek === null) ? ins : xaAirVInstAt(insts, al_wrap((mIdx + 1n))));
      const dx = xaBeX64VregLoc(xaAirVDstName(head(xaAirInstDsts(dIns))), locMap, vmap, fr);
      const dg = xaBeX64OpGprId(dx);
      const rd = ((dg >= 0n) ? dg : 11n);
      const opc = (al_eq(ek, sym("zext")) ? 42n : 120n);
      return cons(
        ((ek === null) ? 1n : 2n),
        (() => {
          const __th_1 = st;
          const __th_2 = xaBeX64Emit(((disp === 0n) ? [opc, rd, bg, ig] : [opc, rd, bg, ig, disp]), __th_1);
          return xaBeX64StoreGpr(dx, rd, __th_2);
        })()
      );
    } else if (((k === 0n) && al_equal(mty, "i8") && al_equal(dty, "i8"))) {
      const ek = (
        (al_wrap((mIdx + 1n)) < n)
          ? xaBeX64FusibleLoadExtKind(ins, xaAirVInstAt(insts, al_wrap((mIdx + 1n))), al_at(ctx, 8n))
          : null
      );
      const dIns = ((ek === null) ? ins : xaAirVInstAt(insts, al_wrap((mIdx + 1n))));
      const dx = xaBeX64VregLoc(xaAirVDstName(head(xaAirInstDsts(dIns))), locMap, vmap, fr);
      const dg = xaBeX64OpGprId(dx);
      const rd = ((dg >= 0n) ? dg : 11n);
      const st1 = xaBeX64Emit(((disp === 0n) ? [40n, rd, bg, ig] : [40n, rd, bg, ig, disp]), st);
      return cons(
        ((ek === null) ? 1n : 2n),
        xaBeX64StoreGpr(dx, rd, (al_eq(ek, sym("zext")) ? st1 : xaBeX64WrapRegWidth(rd, "i8", true, st1)))
      );
    } else {
      return null;
    }
  } else if (al_equal(op, "l.store")) {
    const opVal = nth(2n, rem);
    const vty = xaAirVOpType(opVal, xaAirFnValtbl(airFn));
    const mty = al_str((al_truthy(hasTy) ? xaAirVOpArg1(head(args)) : ((!(vty === null)) ? vty : "i64")));
    const sop = (((k === 3n) && al_truthy(xaBeX64W64P(mty))) ? 45n : (((k === 0n) && al_truthy(xaBeX64W64P(mty))) ? 188n : (((k === 2n) && al_equal(mty, "i32")) ? 43n : (((k === 0n) && al_equal(mty, "i8")) ? 41n : 0n))));
    if ((sop === 0n)) {
      return null;
    } else {
      const vg = xaBeX64SelOpGpr(opVal, locMap, vmap, fr);
      if ((vg >= 0n)) {
        return cons(1n, xaBeX64Emit(((disp === 0n) ? [sop, bg, ig, vg] : [sop, bg, ig, vg, disp]), st));
      } else {
        return cons(
          1n,
          (() => {
            const __th_1 = st;
            const __th_2 = xaBeX64LoadOpGpr(opVal, 11n, locMap, vmap, fr, null, dataMap, __th_1);
            return xaBeX64Emit(((disp === 0n) ? [sop, bg, ig, 11n] : [sop, bg, ig, 11n, disp]), __th_2);
          })()
        );
      }
    }
  } else {
    return null;
  }
}

/**
 * Emit one widening 64x64->128-bit `mul` (63) or `imul` (64) using commutativity to avoid copies into rax/r11,
 * storing the low 64 bits (rax) to `d-lo-xloc` when non-nil and the high 64 bits (rdx) to `d-hi-xloc`.
 */
export function xaBeX64EmitMulWide(mulOp: unknown, opA: unknown, opB: unknown, dLoXloc: unknown, dHiXloc: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const ag = xaBeX64SelOpGpr(opA, locMap, vmap, fr);
  const bg = xaBeX64SelOpGpr(opB, locMap, vmap, fr);
  const st1 = (((ag === 0n) && (bg >= 0n)) ? xaBeX64Emit([mulOp, bg], st) : (((bg === 0n) && (ag >= 0n)) ? xaBeX64Emit([mulOp, ag], st) : (((bg >= 0n) && (!(bg === 0n))) ? (() => {
    const __th_1 = st;
    const __th_2 = xaBeX64LoadOpGpr(opA, 0n, locMap, vmap, fr, null, dataMap, __th_1);
    return xaBeX64Emit([mulOp, bg], __th_2);
  })() : (((ag >= 0n) && (!(ag === 0n))) ? (() => {
    const __th_1 = st;
    const __th_2 = xaBeX64LoadOpGpr(opB, 0n, locMap, vmap, fr, null, dataMap, __th_1);
    return xaBeX64Emit([mulOp, ag], __th_2);
  })() : (() => {
    const __th_1 = st;
    const __th_2 = xaBeX64LoadOpGpr(opB, 11n, locMap, vmap, fr, null, dataMap, __th_1);
    const __th_3 = xaBeX64LoadOpGpr(opA, 0n, locMap, vmap, fr, null, dataMap, __th_2);
    return xaBeX64Emit([mulOp, 11n], __th_3);
  })()))));
  if ((dLoXloc === null)) {
    return xaBeX64StoreGpr(dHiXloc, 2n, st1);
  } else {
    const lg = xaBeX64OpGprId(dLoXloc);
    const hg = xaBeX64OpGprId(dHiXloc);
    if (((lg === 2n) && (hg === 0n))) {
      const __th_1 = st1;
      const __th_2 = xaBeX64Emit([1n, 11n, 0n], __th_1);
      const __th_3 = xaBeX64Emit([1n, 0n, 2n], __th_2);
      return xaBeX64Emit([1n, 2n, 11n], __th_3);
    } else if ((lg === 2n)) {
      const __th_1 = st1;
      const __th_2 = xaBeX64StoreGpr(dHiXloc, 2n, __th_1);
      return xaBeX64StoreGpr(dLoXloc, 0n, __th_2);
    } else {
      const __th_1 = st1;
      const __th_2 = xaBeX64StoreGpr(dLoXloc, 0n, __th_1);
      return xaBeX64StoreGpr(dHiXloc, 2n, __th_2);
    }
  }
}

/**
 * Fuse adjacent `(l.mul a b)` and `(l.umulh|l.mulh a b)` (in either instruction or operand order) into one widening
 * `mul`/`imul` instruction producing both low (rax) and high (rdx) 64-bit products; returns updated state or nil.
 */
export function xaBeX64TryMulMulh(ins0: unknown, ins1: unknown, ctx: unknown, st: unknown): unknown {
  const op0Raw = xaAirInstOp(ins0);
  const op0 = (stringp(op0Raw) ? op0Raw : al_str(op0Raw));
  const op1Raw = xaAirInstOp(ins1);
  const op1 = (stringp(op1Raw) ? op1Raw : al_str(op1Raw));
  const fwdP = (al_equal(op0, "l.mul") && (al_equal(op1, "l.umulh") || al_equal(op1, "l.mulh")));
  const revP = (
    al_bool((!al_truthy(fwdP))) &&
    (al_equal(op1, "l.mul") && (al_equal(op0, "l.umulh") || al_equal(op0, "l.mulh")))
  );
  if ((!(al_truthy(fwdP) || al_truthy(revP)))) {
    return null;
  } else {
    const d0s = xaAirInstDsts(ins0);
    const d1s = xaAirInstDsts(ins1);
    if ((!(pairp(d0s) &&
      (tail(d0s) === null) &&
      pairp(d1s) &&
      (tail(d1s) === null) &&
      al_truthy(xaBeX64W64P(al_str(xaAirVDstType(head(d0s))))) &&
      al_truthy(xaBeX64W64P(al_str(xaAirVDstType(head(d1s)))))))) {
      return null;
    } else {
      const a0s = xaAirInstArgs(ins0);
      const a1s = xaAirInstArgs(ins1);
      const x0 = nth(0n, a0s);
      const y0 = nth(1n, a0s);
      const x1 = nth(0n, a1s);
      const y1 = nth(1n, a1s);
      const sameArgs = ((al_equal(x0, x1) && al_equal(y0, y1)) || (al_equal(x0, y1) && al_equal(y0, x1)));
      if ((!al_truthy(sameArgs))) {
        return null;
      } else {
        const dataMap = al_at(ctx, 1n);
        const locMap = al_at(ctx, 2n);
        const vmap = al_at(ctx, 3n);
        const fr = al_at(ctx, 4n);
        const loD = (al_truthy(fwdP) ? head(d0s) : head(d1s));
        const hiD = (al_truthy(fwdP) ? head(d1s) : head(d0s));
        const loXloc = xaBeX64VregLoc(xaAirVDstName(loD), locMap, vmap, fr);
        const hiXloc = xaBeX64VregLoc(xaAirVDstName(hiD), locMap, vmap, fr);
        if (al_equal(loXloc, hiXloc)) {
          throw new Error("xa-be-x64-try-mul-mulh: fused lo/hi share location");
        } else {
          const mulOp = (al_equal((al_truthy(fwdP) ? op1 : op0), "l.umulh") ? 63n : 64n);
          return xaBeX64EmitMulWide(mulOp, x0, y0, loXloc, hiXloc, locMap, vmap, fr, dataMap, st);
        }
      }
    }
  }
}

/**
 * Fuse `(= (t T) (l.trunc (type T) src))` + `(l.store (type T) base off (var t))` (non-volatile only) when `t` has
 * 1 use, `T` is `i8`/`i16`/`i32`, and `src` lives in a GPR (never clobbered by `emit-store` address materialization).
 */
// local
function xaBeX64TryTruncStore(ins: unknown, ins1: unknown, ctx: unknown, st: unknown): unknown {
  const op0 = al_str(xaAirInstOp(ins));
  const op1 = al_str(xaAirInstOp(ins1));
  if ((!(al_equal(op0, "l.trunc") && al_equal(op1, "l.store")))) {
    return null;
  } else {
    const d0s = xaAirInstDsts(ins);
    const a0 = xaAirInstArgs(ins);
    const a1 = xaAirInstArgs(ins1);
    if ((!(pairp(d0s) &&
      (tail(d0s) === null) &&
      pairp(a0) &&
      pairp(tail(a0)) &&
      al_eq(xaAirVOpTag(head(a0)), sym("imm-type")) &&
      pairp(a1) &&
      pairp(tail(a1)) &&
      pairp(tail(tail(a1))) &&
      pairp(tail(tail(tail(a1)))) &&
      al_eq(xaAirVOpTag(head(a1)), sym("imm-type"))))) {
      return null;
    } else {
      const tn = xaAirVDstName(head(d0s));
      const tty = al_str(xaAirVOpArg1(head(a0)));
      const src = nth(1n, a0);
      const sty = al_str(xaAirVOpArg1(head(a1)));
      const base = nth(1n, a1);
      const off = nth(2n, a1);
      const val = nth(3n, a1);
      const uc = xaBeX64UseCnt(al_at(ctx, 8n), tn);
      const sg = (
        al_eq(xaAirVOpTag(src), sym("var"))
          ? xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(src), al_at(ctx, 2n), al_at(ctx, 3n), al_at(ctx, 4n)))
          : -1n
      );
      if ((al_equal(tty, sty) &&
        (al_equal(tty, "i8") || al_equal(tty, "i16") || al_equal(tty, "i32")) &&
        (sg >= 0n) &&
        (!(sg === 11n)) &&
        (uc === 1n) &&
        al_eq(xaAirVOpTag(val), sym("var")) &&
        al_equal(xaAirVOpArg1(val), tn) &&
        (!(al_eq(xaAirVOpTag(base), sym("var")) && al_equal(xaAirVOpArg1(base), tn))) &&
        (!(al_eq(xaAirVOpTag(off), sym("var")) && al_equal(xaAirVOpArg1(off), tn))))) {
        return xaBeX64EmitStore(
          [head(a1), base, off, src],
          null,
          al_at(ctx, 2n),
          al_at(ctx, 3n),
          al_at(ctx, 4n),
          al_at(ctx, 1n),
          st
        );
      } else {
        return null;
      }
    }
  }
}

/**
 * Sequentially lower a block's non-fused instructions, threading RA instruction positions for arena scrubbing.
 * Fast-paths multi-instruction fusion checks by opcode prefix byte so ordinary instructions pay O(1) dispatch.
 */
export function xaBeX64LowerBlkInsts(insts: unknown, i: unknown, n: unknown, bstart: unknown, airFn: unknown, ctx: unknown, st0: unknown): unknown {
  if ((i >= n)) {
    return xaDwsX64CkptEnd(insts, n, st0);
  } else {
    const st = xaDwsX64CkptAt(insts, i, st0);
    const ins = xaAirVInstAt(insts, i);
    const op0Raw = xaAirInstOp(ins);
    const opstr = (stringp(op0Raw) ? op0Raw : al_str(op0Raw));
    const oplen = al_len(opstr);
    const c0 = ((oplen > 0n) ? al_at(opstr, 0n) : 0n);
    const c2 = ((oplen > 2n) ? al_at(opstr, 2n) : 0n);
    const rmw = xaBeX64RmwEntry(ctx, ins);
    const hasNext = (
      al_bool((al_wrap((i + 1n)) < n)) &&
      al_bool((!(al_truthy(xaBeX64RmwNearP(ctx, insts, al_wrap((i + 1n)), al_wrap((i + 4n)), n)))))
    );
    const ins1 = (al_truthy(hasNext) ? xaAirVInstAt(insts, al_wrap((i + 1n))) : null);
    const vfused = ((al_truthy(hasNext) && (c0 === 118n)) ? xaBeX64TryVloadWiden(ins, ins1, ctx, st) : null);
    const rot = (
      (al_truthy(hasNext) && (c0 === 108n) && (c2 === 115n))
        ? xaBeX64TryRotate(insts, i, n, airFn, ctx, st)
        : null
    );
    const adc = (
      (al_truthy(hasNext) && (c0 === 108n) && (c2 === 97n) && al_equal(opstr, "l.add.c"))
        ? xaBeX64TryAddcAdc(insts, i, n, ctx, st)
        : null
    );
    const lek = (
      (al_truthy(hasNext) && (c0 === 108n) && (c2 === 108n))
        ? xaBeX64FusibleLoadExtKind(ins, ins1, al_at(ctx, 8n))
        : null
    );
    const tsSt = (
      (al_truthy(hasNext) && (c0 === 108n) && (c2 === 116n))
        ? xaBeX64TryTruncStore(ins, ins1, ctx, st)
        : null
    );
    if (al_eq(rmw, sym("skip"))) {
      return xaBeX64LowerBlkInsts(insts, al_wrap((i + 1n)), n, bstart, airFn, ctx, st);
    } else if ((!(rmw === null))) {
      return xaBeX64LowerBlkInsts(insts, al_wrap((i + 1n)), n, bstart, airFn, ctx, xaBeX64EmitRmw(rmw, ctx, st));
    } else if ((!(rot === null))) {
      return xaBeX64LowerBlkInsts(insts, al_wrap((i + 3n)), n, bstart, airFn, ctx, rot);
    } else if ((!(adc === null))) {
      return xaBeX64LowerBlkInsts(insts, al_wrap((i + 4n)), n, bstart, airFn, ctx, adc);
    } else if ((!(vfused === null))) {
      return xaBeX64LowerBlkInsts(insts, al_wrap((i + 2n)), n, bstart, airFn, ctx, vfused);
    } else if ((!(tsSt === null))) {
      return xaBeX64LowerBlkInsts(insts, al_wrap((i + 2n)), n, bstart, airFn, ctx, tsSt);
    } else if ((!(lek === null))) {
      const zd0 = head(xaAirInstDsts(ins1));
      const zextP = al_eq(lek, sym("zext"));
      const zd0Xloc = xaBeX64VregLoc(xaAirVDstName(zd0), al_at(ctx, 2n), al_at(ctx, 3n), al_at(ctx, 4n));
      const dty0 = xaAirVDstType(head(xaAirInstDsts(ins)));
      const st1 = (
        al_equal(opstr, "l.loadx")
          ? xaBeX64EmitLoadxEx(
            zd0Xloc,
            xaAirInstArgs(ins),
            dty0,
            zextP,
            al_at(ctx, 2n),
            al_at(ctx, 3n),
            al_at(ctx, 4n),
            al_at(ctx, 1n),
            st
          )
          : xaBeX64EmitLoadEx(
            zd0Xloc,
            xaAirInstArgs(ins),
            dty0,
            (al_equal(opstr, "l.load.acq") || al_equal(opstr, "l.load.sc")),
            zextP,
            al_at(ctx, 2n),
            al_at(ctx, 3n),
            al_at(ctx, 4n),
            al_at(ctx, 1n),
            st
          )
      );
      return xaBeX64LowerBlkInsts(insts, al_wrap((i + 2n)), n, bstart, airFn, ctx, st1);
    } else {
      const mmSt = (
        ((al_wrap((i + 1n)) < n) && (c0 === 108n) && ((c2 === 109n) || (c2 === 117n)))
          ? xaBeX64TryMulMulh(ins, xaAirVInstAt(insts, al_wrap((i + 1n))), ctx, st)
          : null
      );
      if ((!(mmSt === null))) {
        return xaBeX64LowerBlkInsts(insts, al_wrap((i + 2n)), n, bstart, airFn, ctx, mmSt);
      } else {
        const csSt = (
          (al_truthy(hasNext) &&
            (c0 === 108n) &&
            ((c2 === 101n) || (c2 === 110n) || (c2 === 108n) || (c2 === 103n) || (c2 === 117n)))
            ? xaBeX64TryCmpSelect(ins, ins1, ctx, st)
            : null
        );
        if ((!(csSt === null))) {
          return xaBeX64LowerBlkInsts(insts, al_wrap((i + 2n)), n, bstart, airFn, ctx, csSt);
        } else {
          const shlP = (al_bool((c2 === 115n)) && al_equal(opstr, "l.shl"));
          const sam = (
            (al_truthy(hasNext) &&
              (c0 === 108n) &&
              (al_truthy(shlP) ||
                ((c2 === 97n) && al_equal(opstr, "l.add")) ||
                ((c2 === 112n) && al_equal(opstr, "l.ptr.add"))))
              ? xaBeX64TryShlAddMem(insts, i, n, airFn, ctx, st, ins, shlP)
              : null
          );
          if ((!(sam === null))) {
            return xaBeX64LowerBlkInsts(insts, al_wrap((i + head(sam))), n, bstart, airFn, ctx, tail(sam));
          } else {
            const ipos = al_wrap((bstart + al_wrap((2n * al_wrap((i + 1n))))));
            const st1 = (
              ((c0 === 108n) && (c2 === 102n) && (al_equal(opstr, "l.fma") || al_equal(opstr, "l.fmsub")))
                ? xaBeX64LowerFmaOp(ins, opstr, ctx, st)
                : xaBeX64LowerInstOp(ins, ipos, airFn, ctx, st, opstr, c0, c2)
            );
            return xaBeX64LowerBlkInsts(insts, al_wrap((i + 1n)), n, bstart, airFn, ctx, st1);
          }
        }
      }
    }
  }
}

/**
 * Lower the 64-bit rotate idiom at index i (`xa-air-rotl-match`, both shift halves used only by the combine) as
 * one `ror r64, 64-k` in the destination's register (r11 when it is spilled). Returns the new state, or nil. The
 * rotate writes d two instructions early, which is safe: only x and the dead halves end their lives in the window.
 */
export function xaBeX64TryRotate(insts: unknown, i: unknown, n: unknown, airFn: unknown, ctx: unknown, st: unknown): unknown {
  const m = xaAirRotlMatch(insts, i, n, xaAirFnValtbl(airFn));
  if (((m === null) ||
    (!(al_equal(xaBeX64UseCnt(al_at(ctx, 8n), nth(3n, m)), 1n))) ||
    (!(al_equal(xaBeX64UseCnt(al_at(ctx, 8n), nth(4n, m)), 1n))))) {
    return null;
  } else {
    const dXloc = xaBeX64VregLoc(nth(2n, m), al_at(ctx, 2n), al_at(ctx, 3n), al_at(ctx, 4n));
    const dg = xaBeX64OpGprId(dXloc);
    const rd = ((dg >= 0n) ? dg : 11n);
    const __th_1 = st;
    const __th_2 = xaBeX64LoadOpGpr(
      [sym("var"), head(m)],
      rd,
      al_at(ctx, 2n),
      al_at(ctx, 3n),
      al_at(ctx, 4n),
      null,
      al_at(ctx, 1n),
      __th_1
    );
    const __th_3 = xaBeX64Emit([183n, rd, al_wrap((64n - nth(1n, m)))], __th_2);
    return xaBeX64StoreGpr(dXloc, rd, __th_3);
  }
}

/**
 * Fuse `t = v.load (vec f32 4)|(vec i32 4) base off` with a following `v.widen` to 32 bytes of t (t's only use)
 * into one widening load (vcvtps2pd / vpmovsxdq ymm, m128). Returns the new codegen state,
 * or nil when the pair does not match or an operand is not register-resident (both are then lowered separately).
 */
export function xaBeX64TryVloadWiden(ins0: unknown, ins1: unknown, ctx: unknown, st: unknown): unknown {
  if ((!(al_equal(al_str(xaAirInstOp(ins0)), "v.load") &&
    al_equal(al_str(xaAirInstOp(ins1)), "v.widen")))) {
    return null;
  } else {
    const d0s = xaAirInstDsts(ins0);
    const d1s = xaAirInstDsts(ins1);
    const a0 = xaAirInstArgs(ins0);
    const a1 = xaAirInstArgs(ins1);
    const rem0 = ((pairp(a0) && al_eq(xaAirVOpTag(head(a0)), sym("imm-type"))) ? tail(a0) : a0);
    const src1 = ((pairp(a1) && al_eq(xaAirVOpTag(head(a1)), sym("imm-type"))) ? nth(1n, a1) : head(a1));
    if ((!(pairp(d0s) &&
      (tail(d0s) === null) &&
      pairp(d1s) &&
      (tail(d1s) === null) &&
      pairp(src1) &&
      al_eq(xaAirVOpTag(src1), sym("var")) &&
      al_equal(xaAirVOpArg1(src1), xaAirVDstName(head(d0s))) &&
      al_equal(xaBeX64UseCnt(al_at(ctx, 8n), xaAirVDstName(head(d0s))), 1n) &&
      (xaBeX64VBytes(xaAirVDstType(head(d0s))) === 16n) &&
      (xaBeX64VBytes(xaAirVDstType(head(d1s))) === 32n)))) {
      return null;
    } else {
      const locMap = al_at(ctx, 2n);
      const vmap = al_at(ctx, 3n);
      const fr = al_at(ctx, 4n);
      const opc = (al_equal(nth(0n, xaBeX64VecInfo(xaAirVDstType(head(d1s)))), "f64") ? 134n : 171n);
      const dx = xaBeX64OpXmmId(xaBeX64VregLoc(xaAirVDstName(head(d1s)), locMap, vmap, fr));
      const ad = (
        (dx < 0n)
          ? null
          : xaBeX64VAddr(nth(0n, rem0), nth(1n, rem0), tail(tail(rem0)), locMap, vmap, fr, st)
      );
      if ((ad === null)) {
        return null;
      } else {
        return xaBeX64Emit([opc, dx, nth(0n, ad), nth(1n, ad)], nth(2n, ad));
      }
    }
  }
}

/**
 * Detect pure boolean-join trampoline blocks J(p) -> (br p T F) [with optional 1-insn b1-normalize/eq0/ne0]
 * Soundness: p (and optional q) have total function use-cnt == 1, so neither T nor F nor any block reads p/q.
 */
export function xaBeX64BoolJoinInfo(blk: unknown, bid: unknown, useCntM: unknown): unknown {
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
        (!(al_equal(al_str(xaAirTermOp(tm)), "br"))))) {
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
          (!(al_equal(xaBeX64UseCnt(useCntM, pname), 1n))) ||
          al_equal(xaAirVOpArg1(tbref), bname) ||
          al_equal(xaAirVOpArg1(fbref), bname))) {
          return null;
        } else {
          const cname = xaAirVOpArg1(tc);
          if (((ni === 0n) && al_equal(cname, pname))) {
            return [tbref, fbref];
          } else if ((ni === 1n)) {
            const ins0 = xaAirVInstAt(insts, 0n);
            const op0Raw = xaAirInstOp(ins0);
            const op0 = (stringp(op0Raw) ? op0Raw : al_str(op0Raw));
            const d0s = xaAirInstDsts(ins0);
            const a0s = xaAirInstArgs(ins0);
            if ((!(pairp(d0s) &&
              (tail(d0s) === null) &&
              al_equal(xaAirVDstName(head(d0s)), cname) &&
              al_equal(xaBeX64UseCnt(useCntM, cname), 1n)))) {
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
export function xaBeX64BuildBoolJoins(blks: unknown, i: unknown, n: unknown, useCntM: unknown, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const blk = xaAirVBlkAt(blks, i);
    const info = xaBeX64BoolJoinInfo(blk, i, useCntM);
    return xaBeX64BuildBoolJoins(blks, al_wrap((i + 1n)), n, useCntM, ((info === null) ? m : mapPut(m, xaAirBlkName(blk), info)));
  }
}

/** Thread a block reference with a constant integer argument through boolean-join blocks up to `hops` steps. */
export function xaBeX64ResolveBref(bref: unknown, bjoinM: unknown, hops: unknown): unknown {
  if (((hops <= 0n) || (bjoinM === null))) {
    return bref;
  } else {
    const bname = xaAirVOpArg1(bref);
    const bargs = xaAirVOpArg2(bref);
    const ent = ((pairp(bargs) && (tail(bargs) === null)) ? (bjoinM.get(bname) ?? null) : null);
    if (((!(ent === null)) && al_eq(xaAirVOpTag(head(bargs)), sym("imm-i")))) {
      const nxt = (al_equal(xaAirVOpArg1(head(bargs)), 0n) ? nth(1n, ent) : nth(0n, ent));
      return xaBeX64ResolveBref(nxt, bjoinM, al_wrap((hops - 1n)));
    } else {
      return bref;
    }
  }
}

/** Rewrite a `jump` into a boolean-join block into a direct `br` (for var arg) or threaded `jump` (for const arg). */
export function xaBeX64NormTermBjoin(term: unknown, bjoinM: unknown): unknown {
  if (((term === null) ||
    (bjoinM === null) ||
    al_truthy((() => {
      const top = xaAirTermOp(term);
      return al_bool((!(al_equal((stringp(top) ? top : al_str(top)), "jump"))));
    })()))) {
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
          sym("br"),
          [a0, xaBeX64ResolveBref(nth(0n, ent), bjoinM, 5n), xaBeX64ResolveBref(nth(1n, ent), bjoinM, 5n)],
          null,
          null
        );
      } else if (al_eq(xaAirVOpTag(a0), sym("imm-i"))) {
        return xaAirMkTerm(sym("jump"), [xaBeX64ResolveBref(bref, bjoinM, 6n)], null, null);
      } else {
        return term;
      }
    }
  }
}

/**
 * Emit all blocks in hot-before-cold order with 16B loop-header alignment, sandbox loop-header fuel ticks, handler
 * entries, and cmp+br fusion.
 */
export function xaBeX64LowerBlksLoop(ord: unknown, airFn: unknown, ctx: unknown, st: unknown): unknown {
  if ((ord === null)) {
    return st;
  } else {
    const bid = head(ord);
    const nextBid = (pairp(tail(ord)) ? head(tail(ord)) : null);
    const blk = xaAirVBlkAt(xaAirFnBlocks(airFn), bid);
    const blbl = xaBeX64BlockLabel(al_at(ctx, 6n), bid);
    const ivinfo = xaAirRaResIvinfo(al_at(ctx, 5n));
    const bsh = (xaAirRaIvinfoBlkSpans(ivinfo).get(bid) ?? null);
    const bstart = ((bsh === null) ? 0n : head(bsh));
    const battrs = xaAirBlkAttrs(blk);
    const alignM = al_at(ctx, 10n);
    const alignRecord = ((alignM === null) ? null : (alignM.get(bid) ?? null));
    const lhAlignP = (
      al_eq(alignRecord, sym("body"))
        ? true
        : (
          (alignRecord === null)
            ? ((!(bid === 0n)) ? (pairp(battrs) ? xaAirVHasAttrP(battrs, "loop-header") : null) : null)
            : null
        )
    );
    const stAl = (
      (al_truthy(lhAlignP) &&
        (al_truthy(xaCmodO2P(nth(2n, st))) ||
          (!(xaBeLeafCtxOf(al_at(ctx, 1n)) === null)) ||
          al_truthy((() => {
            const nm = al_str(xaAirFnName(airFn));
            return ((al_len(nm) >= 3n) ? stringEqAt(nm, 0n, "rt_") : null);
          })())))
        ? xaBeX64Emit([(al_truthy(xaAirVHasAttrP(battrs, "lv-bce-fh")) ? 191n : 51n)], st)
        : st
    );
    const st0a = xaBeX64Emit([0n, blbl], stAl);
    const jbl = (
      ((al_len(ctx) > 12n) && (!(al_at(ctx, 12n) === null)))
        ? ((al_at(ctx, 12n)).get(bid) ?? null)
        : null
    );
    const st0 = ((jbl === null) ? st0a : xaBeX64Emit([0n, jbl], st0a));
    const lhTickP = (
      al_truthy(xaCmodSandboxP(nth(2n, st0)))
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
    const st0b = (al_truthy(lhTickP) ? xaBeX64EmitSbFuelLoop(xaBeX64FrFramelessP(al_at(ctx, 4n)), st0) : st0);
    const handlerP = (pairp(battrs) ? xaAirVHasAttrP(battrs, "handler") : null);
    const st1 = (al_truthy(handlerP) ? xaBeX64EmitHandlerEntry(blk, ctx, st0b) : st0b);
    const insts = xaAirBlkInsts(blk);
    const ni = xaAirVNinsts(insts);
    const origTerm = xaAirBlkTerm(blk);
    const term = xaBeX64NormTermBjoin(origTerm, al_at(ctx, 9n));
    const fromBjoinP = al_bool((!(al_eq(term, origTerm))));
    const fkind = xaBeX64FusibleBrKind(insts, ni, term, al_at(ctx, 8n), airFn, ctx, fromBjoinP);
    const emitN = (((fkind === 2n) || (fkind === 3n)) ? al_wrap((ni - 2n)) : ((fkind === 1n) ? al_wrap((ni - 1n)) : ni));
    const st2 = xaBeX64LowerBlkInsts(insts, 0n, emitN, bstart, airFn, ctx, st1);
    const st3 = ((fkind === 3n) ? xaBeX64LowerFusedWrBr(bid, xaAirVInstAt(insts, al_wrap((ni - 2n))), xaAirVInstAt(insts, al_wrap((ni - 1n))), term, nextBid, airFn, ctx, st2) : ((fkind === 2n) ? xaBeX64LowerFusedAndBr(bid, xaAirVInstAt(insts, al_wrap((ni - 2n))), xaAirVInstAt(insts, al_wrap((ni - 1n))), term, nextBid, airFn, ctx, st2) : ((fkind === 1n) ? xaBeX64LowerFusedBr(bid, xaAirVInstAt(insts, al_wrap((ni - 1n))), term, nextBid, airFn, ctx, st2) : xaBeX64LowerTerm(bid, term, nextBid, airFn, ctx, st2))));
    return xaBeX64LowerBlksLoop(tail(ord), airFn, ctx, st3);
  }
}

/**
 * True when `blk` is a pure negative-error-code stub (`ret -k` or `jump target(-k)` with `k < 0`, either direct
 * or via a single constant-form `l.add -k 0`), which should be deferred after hot blocks so happy paths fall through.
 */
// local
function xaBeX64NegErrStubP(blk: unknown): unknown {
  const attrs = xaAirBlkAttrs(blk);
  const tm = xaAirBlkTerm(blk);
  const insts = xaAirBlkInsts(blk);
  const ni = xaAirVNinsts(insts);
  if (((tm === null) ||
    pairp(xaAirBlkParams(blk)) ||
    (ni > 1n) ||
    (pairp(attrs) &&
      (al_truthy(xaAirVHasAttrP(attrs, "handler")) || al_truthy(xaAirVHasAttrP(attrs, "loop-header")))))) {
    return null;
  } else {
    const cvar = (
      (ni === 0n)
        ? null
        : (() => {
          const ins = xaAirVInstAt(insts, 0n);
          const ds = xaAirInstDsts(ins);
          const ia = xaAirInstArgs(ins);
          if ((al_equal(al_str(xaAirInstOp(ins)), "l.add") &&
            pairp(ds) &&
            (tail(ds) === null) &&
            pairp(ia) &&
            pairp(tail(ia)) &&
            (tail(tail(ia)) === null) &&
            al_eq(xaAirVOpTag(head(ia)), sym("imm-i")) &&
            al_equal(nth(1n, ia), [sym("imm-i"), 0n]) &&
            numberp(xaAirVOpArg1(head(ia))) &&
            (!f64p(xaAirVOpArg1(head(ia)))) &&
            (xaAirVOpArg1(head(ia)) < 0n))) {
            return xaAirVDstName(head(ds));
          } else {
            return sym("bad");
          }
        })()
    );
    const top = al_str(xaAirTermOp(tm));
    const args = xaAirTermArgs(tm);
    if (al_eq(cvar, sym("bad"))) {
      return null;
    } else {
      const opnd = ((al_equal(top, "ret") && pairp(args) && (tail(args) === null)) ? head(args) : ((al_equal(top, "jump") &&
        pairp(args) &&
        (tail(args) === null) &&
        al_eq(xaAirVOpTag(head(args)), sym("blk-ref")) &&
        pairp(xaAirVOpArg2(head(args))) &&
        (tail(xaAirVOpArg2(head(args))) === null)) ? head(xaAirVOpArg2(head(args))) : null));
      if ((opnd === null)) {
        return null;
      } else if ((ni === 0n)) {
        return (
          al_eq(xaAirVOpTag(opnd), sym("imm-i"))
            ? (() => {
              const k = xaAirVOpArg1(opnd);
              return (numberp(k) && (al_bool((!f64p(k))) && al_bool((k < 0n))));
            })()
            : null
        );
      } else {
        return (al_eq(xaAirVOpTag(opnd), sym("var")) && al_equal(xaAirVOpArg1(opnd), cvar));
      }
    }
  }
}

/** True when `blk` is explicitly `cold`, a `bjoin-m` block, or a pure negative-error stub. */
// local
function xaBeX64BaseColdP(bid: unknown, blk: unknown, bjoinM: unknown): unknown {
  return (
    (!(bid === 0n))
      ? al_or(
        (
          pairp(xaAirBlkAttrs(blk))
            ? al_or(
              xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold"),
              () => xaAirVHasAttrP(xaAirBlkAttrs(blk), "pwf-cold")
            )
            : null
        ),
        () => (((!(bjoinM === null)) && bjoinM.has(xaAirBlkName(blk))) ? true : xaBeX64NegErrStubP(blk))
      )
      : null
  );
}

/**
 * Builds a `blk-name -> t` set of cold blocks: base cold blocks plus small non-loop blocks whose every outgoing
 * edge targets an already-cold block (2-step fixpoint catches collapsed `len < 0` trap/error-only slow paths).
 */
// local
function xaBeX64ColdOrdSet(blks: unknown, n: bigint, bjoinM: unknown): unknown {
  const m0 = xaBeX64ColdOrdSeed(blks, 0n, n, bjoinM, new Map());
  const m1 = xaBeX64ColdOrdGrow(blks, 0n, n, m0, m0);
  return xaBeX64ColdOrdGrow(blks, 0n, n, m1, m1);
}

/** Seeds base cold block names into map `m`. */
// local
function xaBeX64ColdOrdSeed(blks: unknown, i: bigint, n: bigint, bjoinM: unknown, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const blk = xaAirVBlkAt(blks, i);
    return xaBeX64ColdOrdSeed(blks, al_wrap((i + 1n)), n, bjoinM, (al_truthy(xaBeX64BaseColdP(i, blk, bjoinM)) ? mapPut(m, xaAirBlkName(blk), true) : m));
  }
}

/** True when every `blk-ref` target of terminator `tm` (`jump` or `br`) is already in cold map `cm`. */
// local
function xaBeX64TermAllColdP(tm: unknown, cm: unknown): unknown {
  if ((tm === null)) {
    return null;
  } else {
    const top = al_str(xaAirTermOp(tm));
    const args = xaAirTermArgs(tm);
    if ((al_equal(top, "jump") && pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("blk-ref")))) {
      return al_bool(cm.has(xaAirVOpArg1(head(args))));
    } else if ((al_equal(top, "br") &&
      pairp(args) &&
      pairp(tail(args)) &&
      pairp(tail(tail(args))) &&
      al_eq(xaAirVOpTag(nth(1n, args)), sym("blk-ref")) &&
      al_eq(xaAirVOpTag(nth(2n, args)), sym("blk-ref")))) {
      return (al_bool(cm.has(xaAirVOpArg1(nth(1n, args)))) && al_bool(cm.has(xaAirVOpArg1(nth(2n, args)))));
    } else {
      return null;
    }
  }
}

/** Propagates coldness backward by one step to small non-loop blocks (`<= 4` insts) whose successors are all cold. */
// local
function xaBeX64ColdOrdGrow(blks: unknown, i: bigint, n: bigint, cm: unknown, out: unknown): unknown {
  if ((i >= n)) {
    return out;
  } else {
    const blk = xaAirVBlkAt(blks, i);
    const bn = xaAirBlkName(blk);
    const attrs = xaAirBlkAttrs(blk);
    const add = (
      (i > 0n)
        ? (
          (!out.has(bn))
            ? (
              (xaAirBlkParams(blk) === null)
                ? (
                  (xaAirVNinsts(xaAirBlkInsts(blk)) <= 4n)
                    ? (
                      (!(pairp(attrs) &&
                        (al_truthy(xaAirVHasAttrP(attrs, "handler")) || al_truthy(xaAirVHasAttrP(attrs, "loop-header")))))
                        ? xaBeX64TermAllColdP(xaAirBlkTerm(blk), cm)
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
    return xaBeX64ColdOrdGrow(blks, al_wrap((i + 1n)), n, cm, (al_truthy(add) ? mapPut(out, bn, true) : out));
  }
}

/** Partition the RA block order so non-entry `cold` blocks (and pure error/trap-only stubs) are deferred after hot blocks. */
export function xaBeX64PartitionColdOrderEx(ord: unknown, blks: unknown, bjoinM: unknown, hotAcc: unknown, coldAcc: unknown): unknown {
  return xaBeX64PartitionColdLoop(ord, blks, xaBeX64ColdOrdSet(blks, xaAirVNblks(blks), bjoinM), hotAcc, coldAcc);
}

/** Linear split of `ord` against precomputed cold block-name set `cm`. */
// local
function xaBeX64PartitionColdLoop(ord: unknown, blks: unknown, cm: unknown, hotAcc: unknown, coldAcc: unknown): unknown {
  if ((ord === null)) {
    return xaAppendFast(reverse(hotAcc), reverse(coldAcc));
  } else {
    const bid = head(ord);
    const blk = xaAirVBlkAt(blks, bid);
    if (cm.has(xaAirBlkName(blk))) {
      return xaBeX64PartitionColdLoop(tail(ord), blks, cm, hotAcc, cons(bid, coldAcc));
    } else {
      return xaBeX64PartitionColdLoop(tail(ord), blks, cm, cons(bid, hotAcc), coldAcc);
    }
  }
}

/** Partition RA block order with cold blocks deferred and no boolean-join cold overrides. */
export function xaBeX64PartitionColdOrder(ord: unknown, blks: unknown, hotAcc: unknown, coldAcc: unknown): unknown {
  return xaBeX64PartitionColdOrderEx(ord, blks, null, hotAcc, coldAcc);
}

/** Reserve one contiguous label range in block order, exactly as advancing xa-cmod-label once per block. */
export function xaBeX64ReserveBlkLbls(n: unknown, cmod: unknown): unknown {
  const rest = tail(cmod);
  const ids = tail(rest);
  const base = head(ids);
  return cons(base, cons(head(cmod), cons(head(rest), cons(al_wrap((base + n)), tail(ids)))));
}

/** Resolve a block id by addition on the native path; direct emitter fixtures may pass a label map. */
export function xaBeX64BlockLabel(labels: unknown, bid: unknown): unknown {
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

/** Validate that an IR register operand is an integer hardware register index in 0..15. */
export function xaBeX64ChkRegP(r: unknown): unknown {
  return (numberp(r) && (al_bool((r >= 0n)) && al_bool((r <= 15n))));
}

/** Validate that a condition code string is a legal x86-64 jcc/setcc/cmovcc mnemonic. */
export function xaBeX64ChkCcP(cc: unknown): unknown {
  return (
    stringp(cc) &&
    (
      al_equal(cc, "o") ||
      (
        al_equal(cc, "no") ||
        (
          al_equal(cc, "b") ||
          (
            al_equal(cc, "ae") ||
            (
              al_equal(cc, "e") ||
              (
                al_equal(cc, "ne") ||
                (
                  al_equal(cc, "be") ||
                  (
                    al_equal(cc, "a") ||
                    (
                      al_equal(cc, "s") ||
                      (
                        al_equal(cc, "ns") ||
                        (al_equal(cc, "l") || (al_equal(cc, "ge") || (al_equal(cc, "le") || al_equal(cc, "g"))))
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
 * Validate one emitted x86-64 IR instruction's opcode range, register indices, imm32 bounds,
 * shift counts, and SIB index legality (rejecting rsp as SIB index).
 */
export function xaBeX64ChkOneInst(ins: unknown, idx: unknown, errs: unknown): unknown {
  if ((!pairp(ins))) {
    return cons(("non-pair IR instruction at #" + al_str(idx)), errs);
  } else {
    const op = head(ins);
    if ((!numberp(op))) {
      return cons(("non-integer opcode at #" + al_str(idx)), errs);
    } else if (((op < 0n) || (op > 265n) || (op === 146n) || (op === 147n) || (op === 149n) || (op === 182n))) {
      return cons(("opcode out of range 0..265 at #" + al_str(idx)), errs);
    } else if ((op === 191n)) {
      if (((tail(ins) === null) ||
        ((tail(tail(ins)) === null) &&
          numberp(nth(1n, ins)) &&
          (!(f64p(nth(1n, ins)))) &&
          (nth(1n, ins) >= 0n) &&
          (nth(1n, ins) <= 31n)))) {
        return errs;
      } else {
        return cons(("invalid align32 padding at #" + al_str(idx)), errs);
      }
    } else if ((op === 186n)) {
      const kind = nth(1n, ins);
      if ((pairp(tail(ins)) &&
        (tail(tail(ins)) === null) &&
        numberp(kind) &&
        (!f64p(kind)) &&
        (kind >= 0n) &&
        (kind <= 2n))) {
        return errs;
      } else {
        return cons(("invalid fence kind (0..2) at #" + al_str(idx)), errs);
      }
    } else if (((op === 177n) || (op === 178n))) {
      if (al_truthy(xaBeX64ChkRegP(nth(1n, ins)))) {
        return errs;
      } else {
        return cons(("invalid rdgsbase/wrgsbase reg at #" + al_str(idx)), errs);
      }
    } else if ((op === 0n)) {
      if ((nth(1n, ins) === null)) {
        return cons(("missing label name at #" + al_str(idx)), errs);
      } else {
        return errs;
      }
    } else if (((op === 7n) || (op === 8n) || (op === 9n))) {
      if ((nth(1n, ins) === null)) {
        return cons(("missing jump/call target at #" + al_str(idx)), errs);
      } else {
        return errs;
      }
    } else if (((op === 5n) || (op === 6n))) {
      if ((al_truthy(xaBeX64ChkCcP(nth(1n, ins))) && (!(nth(2n, ins) === null)))) {
        return errs;
      } else {
        return cons(("invalid jcc operand at #" + al_str(idx)), errs);
      }
    } else if ((op === 4n)) {
      if ((al_truthy(xaBeX64ChkRegP(nth(1n, ins))) && numberp(nth(2n, ins)))) {
        return errs;
      } else {
        return cons(("invalid mov-ri operand at #" + al_str(idx)), errs);
      }
    } else if (((op === 10n) ||
      (op === 11n) ||
      (op === 12n) ||
      (op === 13n) ||
      (op === 31n) ||
      (op === 32n) ||
      (op === 33n))) {
      if ((al_truthy(xaBeX64ChkRegP(nth(1n, ins))) &&
        numberp(nth(2n, ins)) &&
        al_truthy(xaBeX64I32Fits(nth(2n, ins))))) {
        return errs;
      } else {
        return cons(("invalid reg-imm32 operand at #" + al_str(idx)), errs);
      }
    } else if (((op === 34n) || (op === 35n) || (op === 36n) || (op === 137n) || (op === 183n))) {
      if ((al_truthy(xaBeX64ChkRegP(nth(1n, ins))) &&
        numberp(nth(2n, ins)) &&
        (nth(2n, ins) >= 0n) &&
        (nth(2n, ins) <= 63n))) {
        return errs;
      } else {
        return cons(("invalid shift/rot imm operand at #" + al_str(idx)), errs);
      }
    } else if (((op === 15n) || (op === 16n) || (op === 180n))) {
      if ((al_truthy(xaBeX64ChkRegP(nth(1n, ins))) && (!(nth(2n, ins) === null)))) {
        return errs;
      } else {
        return cons(("invalid rip load operand at #" + al_str(idx)), errs);
      }
    } else if ((op === 17n)) {
      if (((!(nth(1n, ins) === null)) && al_truthy(xaBeX64ChkRegP(nth(2n, ins))))) {
        return errs;
      } else {
        return cons(("invalid rip store operand at #" + al_str(idx)), errs);
      }
    } else if (((op === 18n) ||
      (op === 19n) ||
      (op === 57n) ||
      (op === 58n) ||
      (op === 59n) ||
      (op === 60n) ||
      (op === 61n) ||
      (op === 62n) ||
      (op === 63n) ||
      (op === 64n) ||
      (op === 65n) ||
      (op === 66n) ||
      (op === 67n) ||
      (op === 138n) ||
      (op === 207n) ||
      (op === 238n))) {
      if (al_truthy(xaBeX64ChkRegP(nth(1n, ins)))) {
        return errs;
      } else {
        return cons(("invalid unary/shift reg operand at #" + al_str(idx)), errs);
      }
    } else if ((op === 20n)) {
      if ((numberp(nth(1n, ins)) && al_truthy(xaBeX64I32Fits(nth(1n, ins))))) {
        return errs;
      } else {
        return cons(("invalid push-i operand at #" + al_str(idx)), errs);
      }
    } else if ((op === 70n)) {
      if ((al_truthy(xaBeX64ChkRegP(nth(1n, ins))) &&
        numberp(nth(2n, ins)) &&
        al_truthy(xaBeX64I32Fits(nth(2n, ins))))) {
        return errs;
      } else {
        return cons(("invalid mov-rgs operand at #" + al_str(idx)), errs);
      }
    } else if ((op === 71n)) {
      if ((numberp(nth(1n, ins)) &&
        al_truthy(xaBeX64I32Fits(nth(1n, ins))) &&
        al_truthy(xaBeX64ChkRegP(nth(2n, ins))))) {
        return errs;
      } else {
        return cons(("invalid mov-gsr operand at #" + al_str(idx)), errs);
      }
    } else if ((op === 77n)) {
      if ((al_truthy(xaBeX64ChkRegP(nth(1n, ins))) &&
        al_truthy(xaBeX64ChkRegP(nth(2n, ins))) &&
        numberp(nth(3n, ins)) &&
        al_truthy(xaBeX64I32Fits(nth(3n, ins))))) {
        return errs;
      } else {
        return cons(("invalid imul-rri operand at #" + al_str(idx)), errs);
      }
    } else {
      return xaBeX64ChkOneInstExt(ins, op, idx, errs);
    }
  }
}

/** Second-tier opcode validation for `xa-be-x64-chk-one-inst` (reg-reg, mem-load/store, setcc, SIB, AVX, cmovcc). */
export function xaBeX64ChkOneInstExt(ins: unknown, op: unknown, idx: unknown, errs: unknown): unknown {
  switch (op) {
    case 1n:
    case 22n:
    case 23n:
    case 24n:
    case 25n:
    case 26n:
    case 27n:
    case 28n:
    case 263n:
    case 29n:
    case 30n:
    case 37n:
    case 56n:
    case 69n:
    case 78n:
    case 189n:
    case 79n:
    case 80n:
    case 82n:
    case 83n:
    case 84n:
    case 85n:
    case 86n:
    case 87n:
    case 88n:
    case 89n:
    case 90n:
    case 91n:
    case 92n:
    case 93n:
    case 94n:
    case 99n:
    case 100n:
    case 101n:
    case 102n:
    case 116n:
    case 117n:
    case 118n:
    case 119n:
    case 132n:
    case 133n:
    case 139n:
    case 163n:
    case 152n:
    case 153n:
    case 154n:
    case 156n:
    case 158n:
    case 159n:
    case 160n:
    case 240n:
    case 241n:
    case 242n:
    case 164n:
    case 165n:
    case 166n:
    case 167n:
    case 168n:
    case 169n:
    case 170n:
    case 173n:
    case 179n:
    case 181n:
    case 184n:
    case 185n:
    case 192n:
    case 193n:
    case 194n:
    case 195n:
    case 198n:
    case 199n:
    case 200n:
    case 201n:
    case 202n:
    case 203n:
    case 204n:
    case 205n:
    case 206n:
    case 208n:
    case 209n:
    case 214n:
    {
      if ((al_truthy(xaBeX64ChkRegP(nth(1n, ins))) && al_truthy(xaBeX64ChkRegP(nth(2n, ins))))) {
        return errs;
      } else {
        return cons(("invalid reg operand at #" + al_str(idx)), errs);
      }
    }
    case 235n:
    case 236n:
    {
      if ((al_truthy(xaProperListP(ins)) &&
        (xaListLen(ins) === 2n) &&
        al_truthy(xaBeX64ChkRegP(nth(1n, ins))))) {
        return errs;
      } else {
        return cons(("invalid rdrand/rdseed operand at #" + al_str(idx)), errs);
      }
    }
    case 227n:
    case 228n:
    case 229n:
    case 230n:
    case 231n:
    case 232n:
    case 233n:
    case 234n:
    case 237n:
    case 243n:
    case 244n:
    {
      if ((al_truthy(xaProperListP(ins)) && (xaListLen(ins) === 1n))) {
        return errs;
      } else {
        return cons(("unexpected operand on 0-arg ISA op at #" + al_str(idx)), errs);
      }
    }
    case 215n:
    case 216n:
    case 217n:
    case 218n:
    case 219n:
    case 220n:
    case 221n:
    case 222n:
    case 223n:
    case 224n:
    case 225n:
    case 226n:
    {
      if ((al_truthy(xaProperListP(ins)) &&
        (xaListLen(ins) === (() => {
          switch (op) {
            case 215n:
            case 216n:
            case 221n:
            case 223n:
            case 226n:
            {
              return 4n;
            }
            default:
            {
              return 3n;
            }
          }
        })()) &&
        (!(f64p(nth(1n, ins)))) &&
        al_truthy(xaBeX64ChkRegP(nth(1n, ins))) &&
        ((op === 220n) || ((!(f64p(nth(2n, ins)))) && al_truthy(xaBeX64ChkRegP(nth(2n, ins))))) &&
        al_truthy((() => {
          switch (op) {
            case 215n:
            case 216n:
            {
              return ((!(f64p(nth(3n, ins)))) ? xaBeX64ChkRegP(nth(3n, ins)) : null);
            }
            case 220n:
            case 221n:
            case 223n:
            {
              const imm = nth(((op === 220n) ? 2n : 3n), ins);
              return (numberp(imm) && (al_bool((!f64p(imm))) && (al_bool((imm >= 0n)) && al_bool((imm <= 255n)))));
            }
            case 226n:
            {
              return al_equal(nth(3n, ins), 0n);
            }
            default:
            {
              return true;
            }
          }
        })()))) {
        return errs;
      } else {
        return cons(("invalid FMA/dot/FP16 operand at #" + al_str(idx)), errs);
      }
    }
    case 155n:
    case 157n:
    case 239n:
    case 262n:
    {
      if ((al_truthy(xaBeX64ChkRegP(nth(1n, ins))) &&
        al_truthy(xaBeX64ChkRegP(nth(2n, ins))) &&
        numberp(nth(3n, ins)) &&
        (!(f64p(nth(3n, ins)))) &&
        (nth(3n, ins) >= 0n) &&
        (nth(3n, ins) <= 255n))) {
        return errs;
      } else {
        return cons(("invalid xxi imm8 operand at #" + al_str(idx)), errs);
      }
    }
    case 261n:
    {
      if ((al_truthy(xaProperListP(ins)) &&
        (xaListLen(ins) === 4n) &&
        (!(f64p(nth(1n, ins)))) &&
        al_truthy(xaBeX64ChkRegP(nth(1n, ins))) &&
        (!(f64p(nth(2n, ins)))) &&
        al_truthy(xaBeX64ChkRegP(nth(2n, ins))) &&
        numberp(nth(3n, ins)) &&
        (!(f64p(nth(3n, ins)))) &&
        al_truthy(xaBeX64I32Fits(nth(3n, ins))))) {
        return errs;
      } else {
        return cons(("invalid movsxd-rm32 operand at #" + al_str(idx)), errs);
      }
    }
    case 2n:
    case 14n:
    case 38n:
    case 81n:
    case 95n:
    case 97n:
    case 114n:
    case 135n:
    case 143n:
    case 245n:
    case 106n:
    case 111n:
    case 121n:
    case 126n:
    case 127n:
    case 134n:
    case 171n:
    {
      if ((al_truthy(xaBeX64ChkRegP(nth(1n, ins))) &&
        al_truthy(xaBeX64ChkRegP(nth(2n, ins))) &&
        numberp(nth(3n, ins)))) {
        return errs;
      } else {
        return cons(("invalid mem load operand at #" + al_str(idx)), errs);
      }
    }
    case 3n:
    case 39n:
    case 72n:
    case 73n:
    case 74n:
    case 96n:
    case 98n:
    case 115n:
    case 136n:
    case 144n:
    case 107n:
    case 122n:
    case 128n:
    case 151n:
    {
      if ((al_truthy(xaBeX64ChkRegP(nth(1n, ins))) &&
        numberp(nth(2n, ins)) &&
        al_truthy(xaBeX64ChkRegP(nth(3n, ins))))) {
        return errs;
      } else {
        return cons(("invalid mem store operand at #" + al_str(idx)), errs);
      }
    }
    case 140n:
    {
      if ((al_truthy(xaBeX64ChkCcP(nth(1n, ins))) && al_truthy(xaBeX64ChkRegP(nth(2n, ins))))) {
        return errs;
      } else {
        return cons(("invalid setcc operand at #" + al_str(idx)), errs);
      }
    }
    case 141n:
    {
      if (al_truthy(xaBeX64ChkRegP(nth(1n, ins)))) {
        return errs;
      } else {
        return cons(("invalid movzx-rb operand at #" + al_str(idx)), errs);
      }
    }
    case 142n:
    {
      if ((al_truthy(xaBeX64ChkRegP(nth(1n, ins))) &&
        numberp(nth(2n, ins)) &&
        al_truthy(xaBeX64I32Fits(nth(2n, ins))) &&
        numberp(nth(3n, ins)) &&
        al_truthy(xaBeX64I32Fits(nth(3n, ins))))) {
        return errs;
      } else {
        return cons(("invalid mov-mi64 operand at #" + al_str(idx)), errs);
      }
    }
    case 145n:
    {
      const wty = nth(1n, ins);
      if ((numberp(wty) &&
        ((wty === 8n) || (wty === 16n) || (wty === 32n)) &&
        al_truthy(xaBeX64ChkRegP(nth(2n, ins))) &&
        al_truthy(xaBeX64ChkRegP(nth(3n, ins))))) {
        return errs;
      } else {
        return cons(("invalid movsx-rr operand at #" + al_str(idx)), errs);
      }
    }
    case 148n:
    {
      const sc = nth(4n, ins);
      const dp = nth(5n, ins);
      if ((!(al_truthy(xaBeX64ChkRegP(nth(1n, ins))) &&
        al_truthy(xaBeX64ChkRegP(nth(2n, ins))) &&
        al_truthy(xaBeX64ChkRegP(nth(3n, ins)))))) {
        return cons(("invalid lea-sib reg at #" + al_str(idx)), errs);
      } else if ((nth(3n, ins) === 4n)) {
        return cons(("illegal rsp lea-sib index at #" + al_str(idx)), errs);
      } else if ((!(numberp(sc) && (sc >= 0n) && (sc <= 3n) && numberp(dp) && al_truthy(xaBeX64I32Fits(dp))))) {
        return cons(("invalid lea-sib scale/disp at #" + al_str(idx)), errs);
      } else {
        return errs;
      }
    }
    case 150n:
    {
      if ((numberp(nth(1n, ins)) &&
        al_truthy(xaBeX64I32Fits(nth(1n, ins))) &&
        numberp(nth(2n, ins)) &&
        al_truthy(xaBeX64I32Fits(nth(2n, ins))))) {
        return errs;
      } else {
        return cons(("invalid mov-gsi64 operand at #" + al_str(idx)), errs);
      }
    }
    case 40n:
    case 41n:
    case 42n:
    case 43n:
    case 44n:
    case 187n:
    case 45n:
    case 188n:
    case 120n:
    case 246n:
    case 247n:
    case 248n:
    {
      const idxR = (
        ((op === 41n) || (op === 43n) || (op === 45n) || (op === 188n) || (op === 248n))
          ? nth(2n, ins)
          : nth(3n, ins)
      );
      const t4 = tail(tail(tail(tail(ins))));
      if ((!(al_truthy(xaBeX64ChkRegP(nth(1n, ins))) &&
        al_truthy(xaBeX64ChkRegP(nth(2n, ins))) &&
        al_truthy(xaBeX64ChkRegP(nth(3n, ins)))))) {
        return cons(("invalid SIB reg at #" + al_str(idx)), errs);
      } else if ((idxR === 4n)) {
        return cons(("illegal rsp SIB index at #" + al_str(idx)), errs);
      } else if ((pairp(t4) && (!(numberp(head(t4)) && al_truthy(xaBeX64I32Fits(head(t4))))))) {
        return cons(("invalid SIB disp at #" + al_str(idx)), errs);
      } else {
        return errs;
      }
    }
    case 196n:
    case 197n:
    {
      if ((!((xaListLen(ins) === 6n) &&
        al_truthy(xaBeX64ChkRegP(nth(1n, ins))) &&
        al_truthy(xaBeX64ChkRegP(nth(2n, ins))) &&
        al_truthy(xaBeX64ChkRegP(nth(3n, ins))) &&
        numberp(nth(4n, ins)) &&
        al_truthy(xaBeX64I32Fits(nth(4n, ins))) &&
        numberp(nth(5n, ins)) &&
        (!(f64p(nth(5n, ins)))) &&
        (nth(5n, ins) >= 0n) &&
        (nth(5n, ins) <= 3n)))) {
        return cons(("invalid SSE SIB load operand at #" + al_str(idx)), errs);
      } else if ((nth(3n, ins) === 4n)) {
        return cons(("illegal rsp SIB index at #" + al_str(idx)), errs);
      } else {
        return errs;
      }
    }
    case 210n:
    case 211n:
    {
      if ((!((xaListLen(ins) === 7n) &&
        al_truthy(xaBeX64ChkRegP(nth(1n, ins))) &&
        al_truthy(xaBeX64ChkRegP(nth(2n, ins))) &&
        al_truthy(xaBeX64ChkRegP(nth(3n, ins))) &&
        numberp(nth(4n, ins)) &&
        al_truthy(xaBeX64I32Fits(nth(4n, ins))) &&
        numberp(nth(5n, ins)) &&
        (!(f64p(nth(5n, ins)))) &&
        (nth(5n, ins) >= 0n) &&
        (nth(5n, ins) <= 3n) &&
        numberp(nth(6n, ins)) &&
        (!(f64p(nth(6n, ins)))) &&
        (nth(6n, ins) >= 0n) &&
        (nth(6n, ins) <= 3n)))) {
        return cons(("invalid SIB vector move operand at #" + al_str(idx)), errs);
      } else if ((nth(((op === 211n) ? 2n : 3n), ins) === 4n)) {
        return cons(("illegal rsp SIB index at #" + al_str(idx)), errs);
      } else {
        return errs;
      }
    }
    case 190n:
    {
      if ((!((xaListLen(ins) === 6n) &&
        al_truthy(xaBeX64ChkRegP(nth(1n, ins))) &&
        al_truthy(xaBeX64ChkRegP(nth(2n, ins))) &&
        al_truthy(xaBeX64ChkRegP(nth(3n, ins))) &&
        numberp(nth(4n, ins)) &&
        al_truthy(xaBeX64I32Fits(nth(4n, ins))) &&
        al_truthy(xaBeX64RmwAluP(nth(5n, ins)))))) {
        return cons(("invalid SIB read-modify-write operand at #" + al_str(idx)), errs);
      } else if ((nth(2n, ins) === 4n)) {
        return cons(("illegal rsp SIB index at #" + al_str(idx)), errs);
      } else {
        return errs;
      }
    }
    case 108n:
    case 109n:
    case 110n:
    case 113n:
    case 123n:
    case 124n:
    case 125n:
    case 129n:
    case 130n:
    case 131n:
    case 161n:
    case 162n:
    case 172n:
    case 174n:
    case 175n:
    case 176n:
    case 212n:
    case 213n:
    {
      if ((al_truthy(xaBeX64ChkRegP(nth(1n, ins))) &&
        al_truthy(xaBeX64ChkRegP(nth(2n, ins))) &&
        al_truthy(xaBeX64ChkRegP(nth(3n, ins))))) {
        return errs;
      } else {
        return cons(("invalid 3-reg AVX operand at #" + al_str(idx)), errs);
      }
    }
    case 249n:
    case 250n:
    case 251n:
    case 252n:
    case 253n:
    case 254n:
    case 255n:
    case 256n:
    case 257n:
    case 258n:
    case 259n:
    case 260n:
    case 264n:
    case 265n:
    {
      if (al_truthy(xaBeX64ChkAvx2IntOk(op, ins))) {
        return errs;
      } else {
        return cons(("invalid AVX2 int operand at #" + al_str(idx)), errs);
      }
    }
    case 112n:
    {
      if ((al_truthy(xaBeX64ChkRegP(nth(1n, ins))) &&
        al_truthy(xaBeX64ChkRegP(nth(2n, ins))) &&
        numberp(nth(3n, ins)))) {
        return errs;
      } else {
        return cons(("invalid vextractf128 operand at #" + al_str(idx)), errs);
      }
    }
    case 76n:
    {
      if ((al_truthy(xaBeX64ChkCcP(nth(1n, ins))) &&
        al_truthy(xaBeX64ChkRegP(nth(2n, ins))) &&
        al_truthy(xaBeX64ChkRegP(nth(3n, ins))))) {
        return errs;
      } else {
        return cons(("invalid cmovcc at #" + al_str(idx)), errs);
      }
    }
    default:
    {
      return errs;
    }
  }
}

/**
 * Detect an instruction addressing `[rbp - k]` (k > 0); used for frameless retry and post-emission frame checks, so
 * its store list must stay in sync with `xa-be-x64-ins-rbp-below-p` (incl. SHA-NI `movdqu-mx`, opcode 151).
 */
export function xaBeX64ChkNegRbpP(ins: unknown): unknown {
  if ((!pairp(ins))) {
    return null;
  } else {
    switch (head(ins)) {
      case 2n:
      case 14n:
      case 38n:
      case 81n:
      case 95n:
      case 97n:
      case 106n:
      case 111n:
      case 114n:
      case 121n:
      case 126n:
      case 127n:
      case 134n:
      case 135n:
      case 143n:
      case 245n:
      case 261n:
      case 171n:
      {
        return (al_equal(nth(2n, ins), 5n) && (numberp(nth(3n, ins)) && al_bool((nth(3n, ins) < 0n))));
      }
      case 3n:
      case 39n:
      case 72n:
      case 73n:
      case 74n:
      case 96n:
      case 98n:
      case 107n:
      case 115n:
      case 122n:
      case 128n:
      case 136n:
      case 142n:
      case 144n:
      case 151n:
      {
        return (al_equal(nth(1n, ins), 5n) && (numberp(nth(2n, ins)) && al_bool((nth(2n, ins) < 0n))));
      }
      case 148n:
      {
        return (al_equal(nth(2n, ins), 5n) && (numberp(nth(5n, ins)) && al_bool((nth(5n, ins) < 0n))));
      }
      case 40n:
      case 42n:
      case 44n:
      case 187n:
      case 196n:
      case 197n:
      case 210n:
      case 120n:
      case 246n:
      case 247n:
      {
        const t4 = tail(tail(tail(tail(ins))));
        return (al_equal(nth(2n, ins), 5n) && (pairp(t4) && (numberp(head(t4)) && al_bool((head(t4) < 0n)))));
      }
      case 41n:
      case 43n:
      case 45n:
      case 188n:
      case 190n:
      case 211n:
      case 248n:
      {
        const t4 = tail(tail(tail(tail(ins))));
        return (al_equal(nth(1n, ins), 5n) && (pairp(t4) && (numberp(head(t4)) && al_bool((head(t4) < 0n)))));
      }
      default:
      {
        return null;
      }
    }
  }
}

/** Scan an emitted IR list for any negative `[rbp - k]` access to trigger 2-pass frameless fallback. */
export function xaBeX64IrUsesNegRbpP(ir: unknown): unknown {
  if ((ir === null)) {
    return null;
  } else if (al_truthy(xaBeX64ChkNegRbpP(head(ir)))) {
    return true;
  } else {
    return xaBeX64IrUsesNegRbpP(tail(ir));
  }
}

/**
 * Check whether `xs` begins with a valid `gs:[504]` stack guard covering `min-frame` bytes (fast 3-inst guard
 * only for frames <= 4096 B; frame-sized guard with verified size and matching skip target otherwise).
 */
export function xaBeX64ChkGuardAtP(xs: unknown, minFrame: unknown): unknown {
  return (
    pairp(xs)
      ? (
        pairp(tail(xs))
          ? (
            pairp(tail(tail(xs)))
              ? (
                al_equal(head(xs), [70n, 11n, 504n])
                  ? (
                    ((minFrame <= 4096n) &&
                      al_equal(nth(1n, xs), [22n, 4n, 11n]) &&
                      al_equal(nth(2n, xs), [5n, "be", "rt_sb_stack_err"]))
                      ? true
                      : (
                        al_equal(nth(1n, xs), [28n, 11n, 11n])
                          ? (
                            pairp(nth(2n, xs))
                              ? (
                                (head(nth(2n, xs)) === 5n)
                                  ? (
                                    al_equal(nth(1n, nth(2n, xs)), "e")
                                      ? (
                                        pairp(tail(tail(tail(xs))))
                                          ? (() => {
                                            const lok = nth(2n, nth(2n, xs));
                                            const r3 = tail(tail(tail(xs)));
                                            return (
                                              (al_equal(head(r3), [7n, "rt_sb_stack_err"]) &&
                                                pairp(tail(r3)) &&
                                                al_equal(nth(1n, r3), [0n, lok]))
                                                ? true
                                                : (
                                                  pairp(tail(r3))
                                                    ? (
                                                      pairp(tail(tail(r3)))
                                                        ? (
                                                          pairp(tail(tail(tail(r3))))
                                                            ? (
                                                              pairp(tail(tail(tail(tail(r3)))))
                                                                ? (
                                                                  pairp(head(r3))
                                                                    ? (
                                                                      (head(head(r3)) === 11n)
                                                                        ? (
                                                                          al_equal(nth(1n, head(r3)), 11n)
                                                                            ? (
                                                                              al_truthy((() => {
                                                                                const imm = nth(2n, head(r3));
                                                                                return (
                                                                                  numberp(imm) &&
                                                                                  (al_bool((!f64p(imm))) && (al_bool((imm > 4096n)) && al_bool((imm >= minFrame))))
                                                                                );
                                                                              })())
                                                                                ? (
                                                                                  al_equal(nth(1n, r3), [5n, "b", "rt_sb_stack_err"]) &&
                                                                                  (
                                                                                    al_equal(nth(2n, r3), [22n, 4n, 11n]) &&
                                                                                    (al_equal(nth(3n, r3), [5n, "be", "rt_sb_stack_err"]) && al_equal(nth(4n, r3), [0n, lok]))
                                                                                  )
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
 * Single-pass IR scanner verifying per-instruction syntax, stack guard presence, frame prologue,
 * push-i GC header, negative rbp usage, and local label definitions/references.
 */
export function xaBeX64ChkScanLoop(xs: unknown, idx: unknown, hasGuard: unknown, hasPushRbp: unknown, hasMovRbp: unknown, pushIVal: unknown, usesNegRbp: unknown, definedLbls: unknown, refLbls: unknown, errs: unknown, minFrame: unknown): unknown {
  if ((xs === null)) {
    return [hasGuard, hasPushRbp, hasMovRbp, pushIVal, definedLbls, refLbls, errs, usesNegRbp];
  } else {
    const ins = head(xs);
    const op = (pairp(ins) ? head(ins) : -1n);
    const e1 = xaBeX64ChkOneInst(ins, idx, errs);
    const hg1 = (al_truthy(hasGuard) ? hasGuard : xaBeX64ChkGuardAtP(xs, minFrame));
    const hpr = (al_truthy(hasPushRbp) ? hasPushRbp : al_equal(ins, [18n, 5n]));
    const hmr = (al_truthy(hasMovRbp) ? hasMovRbp : al_equal(ins, [1n, 5n, 4n]));
    const unr = (al_truthy(usesNegRbp) ? usesNegRbp : xaBeX64ChkNegRbpP(ins));
    const piv = (((pushIVal === null) && (op === 20n) && pairp(tail(ins))) ? nth(1n, ins) : pushIVal);
    const dl1 = ((op === 0n) ? mapPut(definedLbls, nth(1n, ins), true) : definedLbls);
    const rl1 = (((op === 7n) || (op === 8n)) ? cons(nth(1n, ins), refLbls) : (((op === 5n) || (op === 6n)) ? cons(nth(2n, ins), refLbls) : refLbls));
    return xaBeX64ChkScanLoop(tail(xs), al_wrap((idx + 1n)), hg1, hpr, hmr, piv, unr, dl1, rl1, e1, minFrame);
  }
}

/** Verify that every numeric local branch target referenced in the IR has a matching label definition. */
export function xaBeX64ChkLocalRefs(refs: unknown, definedLbls: unknown, errs: unknown): unknown {
  if ((refs === null)) {
    return errs;
  } else {
    const lbl = head(refs);
    if ((numberp(lbl) && (!definedLbls.has(lbl)))) {
      return xaBeX64ChkLocalRefs(tail(refs), definedLbls, cons(("undefined local numeric label: " + al_str(lbl)), errs));
    } else {
      return xaBeX64ChkLocalRefs(tail(refs), definedLbls, errs);
    }
  }
}

/** Run post-emission structural verification on a compiled x86-64 IR function with an explicit minimum guard size. */
export function xaBeX64CheckIrFull(x86IrList: unknown, countedP: unknown, nGcSlots: unknown, noguardP: unknown, minFrame: unknown): unknown {
  const body = (
    (pairp(x86IrList) &&
      pairp(head(x86IrList)) &&
      (al_equal(head(head(x86IrList)), 51n) || al_equal(head(head(x86IrList)), 191n)))
      ? tail(x86IrList)
      : x86IrList
  );
  if (((body === null) || (!pairp(head(body))) || (!(al_equal(head(head(body)), 0n))))) {
    return cons(null, ["x86-ir-list must start with (0 fn-lbl)"]);
  } else {
    const sr = xaBeX64ChkScanLoop(body, 0n, null, null, null, null, null, new Map(), null, null, minFrame);
    const hasGuard = nth(0n, sr);
    const hasPush = nth(1n, sr);
    const hasMov = nth(2n, sr);
    const pushIVal = nth(3n, sr);
    const defLbls = nth(4n, sr);
    const refLbls = nth(5n, sr);
    const e0 = nth(6n, sr);
    const usesNegRbp = nth(7n, sr);
    const e1 = (
      (al_truthy(noguardP) || al_truthy(hasGuard))
        ? e0
        : cons("missing entry stack guard (gs:[504])", e0)
    );
    const e1b = (
      (al_truthy(usesNegRbp) && (!(al_truthy(hasPush) && al_truthy(hasMov))))
        ? cons("frameless function accesses negative [rbp-k] frame offset", e1)
        : e1
    );
    const e2 = (
      al_truthy(countedP)
        ? ((!(al_truthy(hasPush) && al_truthy(hasMov))) ? cons("counted frame missing push rbp; mov rbp, rsp", e1b) : (((pushIVal === null) || (pushIVal < nGcSlots)) ? cons("counted frame push-i header smaller than n-gc-slots", e1b) : e1b))
        : e1b
    );
    const e3 = xaBeX64ChkLocalRefs(refLbls, defLbls, e2);
    const finalErrs = reverse(e3);
    return cons(al_bool((finalErrs === null)), finalErrs);
  }
}

/**
 * Run post-emission structural verification on a compiled x86-64 IR function (entry label,
 * stack guard, frameless safety, counted frame header >= n-gc-slots, and resolved local labels).
 */
export function xaBeX64CheckIrOpts(x86IrList: unknown, countedP: unknown, nGcSlots: unknown, noguardP: unknown): unknown {
  return xaBeX64CheckIrFull(x86IrList, countedP, nGcSlots, noguardP, 0n);
}

/**
 * Value of the first push-i of a function's IR (its counted-frame header), or nil. At -O2 a header below n-gc-slots
 * is the xa-gcd-run prologue (running or floor count); the checker then only requires it to cover the saved roots.
 */
export function xaBeX64IrFirstPushi(xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if ((head(head(xs)) === 20n)) {
    return nth(1n, head(xs));
  } else {
    return xaBeX64IrFirstPushi(tail(xs));
  }
}

/** Run post-emission x86-64 IR verification with stack guard enforcement enabled. */
export function xaBeX64CheckIr(x86IrList: unknown, countedP: unknown, nGcSlots: unknown): unknown {
  return xaBeX64CheckIrOpts(x86IrList, countedP, nGcSlots, null);
}

/** True when a 64-bit `[rbp+off]` store is overwritten in straight-line safe code before any read, call, or branch. */
// local
function xaBeX64UpDeadRbpStP(off: unknown, xs: unknown, fuel: bigint): unknown {
  if (((xs === null) || (fuel <= 0n))) {
    return null;
  } else {
    const x = head(xs);
    const op = head(x);
    if (((op === 0n) || (op === 51n) || (op === 191n))) {
      return xaBeX64UpDeadRbpStP(off, tail(xs), al_wrap((fuel - 1n)));
    } else if ((((op === 3n) || (op === 142n)) && (nth(1n, x) === 5n))) {
      const d = nth(2n, x);
      if ((d === off)) {
        return true;
      } else if (((d >= al_wrap((off - 7n))) && (d <= al_wrap((off + 7n))))) {
        return null;
      } else {
        return xaBeX64UpDeadRbpStP(off, tail(xs), al_wrap((fuel - 1n)));
      }
    } else if (((op === 2n) ||
      (op === 38n) ||
      (op === 135n) ||
      (op === 143n) ||
      (op === 245n) ||
      (op === 261n))) {
      const rd = nth(1n, x);
      const b = nth(2n, x);
      const d = nth(3n, x);
      if (((rd === 4n) ||
        (rd === 5n) ||
        (b === 4n) ||
        ((b === 5n) && (d >= al_wrap((off - 7n))) && (d <= al_wrap((off + 7n)))))) {
        return null;
      } else {
        return xaBeX64UpDeadRbpStP(off, tail(xs), al_wrap((fuel - 1n)));
      }
    } else if (((op === 14n) &&
      (!(nth(1n, x) === 4n)) &&
      (!(nth(1n, x) === 5n)) &&
      (!(nth(2n, x) === 5n)) &&
      (!(nth(2n, x) === 4n)))) {
      return xaBeX64UpDeadRbpStP(off, tail(xs), al_wrap((fuel - 1n)));
    } else if (al_truthy((() => {
      switch (op) {
        case 1n:
        case 4n:
        case 15n:
        case 16n:
        case 56n:
        case 70n:
        case 163n:
        case 11n:
        case 12n:
        case 23n:
        case 24n:
        case 25n:
        case 26n:
        case 27n:
        case 31n:
        case 32n:
        case 33n:
        case 34n:
        case 35n:
        case 36n:
        case 37n:
        case 61n:
        case 62n:
        case 69n:
        case 77n:
        case 78n:
        case 137n:
        case 138n:
        case 139n:
        case 141n:
        case 183n:
        case 189n:
        case 207n:
        {
          return (al_bool((!(nth(1n, x) === 4n))) && al_bool((!(nth(1n, x) === 5n))));
        }
        case 40n:
        case 42n:
        case 44n:
        case 120n:
        case 148n:
        case 187n:
        {
          return (
            al_bool((!(nth(1n, x) === 4n))) &&
            (
              al_bool((!(nth(1n, x) === 5n))) &&
              (
                al_bool((!(nth(2n, x) === 4n))) &&
                (
                  al_bool((!(nth(2n, x) === 5n))) &&
                  (al_bool((!(nth(3n, x) === 4n))) && al_bool((!(nth(3n, x) === 5n))))
                )
              )
            )
          );
        }
        case 76n:
        case 140n:
        case 145n:
        {
          return (al_bool((!(nth(2n, x) === 4n))) && al_bool((!(nth(2n, x) === 5n))));
        }
        case 10n:
        case 13n:
        case 22n:
        case 28n:
        case 263n:
        {
          return true;
        }
        default:
        {
          return null;
        }
      }
    })())) {
      return xaBeX64UpDeadRbpStP(off, tail(xs), al_wrap((fuel - 1n)));
    } else {
      return null;
    }
  }
}

/** Filter `kslot-m` across a direct call, keeping only `[rbp-8]` frame counts and nil (`7`) GC-slot constants. */
// local
function xaBeX64UpKeepCallKs(ks: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else if (((head(head(ks)) === -8n) || al_equal(tail(head(ks)), 7n))) {
    return xaBeX64UpKeepCallKs(tail(ks), cons(head(ks), acc));
  } else {
    return xaBeX64UpKeepCallKs(tail(ks), acc);
  }
}

/** True when flag-preserving `ins1` (`mov-rr`/`mov-ri`/`lea-rm`) is independent of `cmp`/`test` `ins` inputs. */
// local
function xaBeX64UpCmpIndepP(ins: unknown, ins1: unknown): unknown {
  const op = head(ins);
  const op1 = head(ins1);
  return (
    ((op === 10n) || (op === 13n) || (op === 22n) || (op === 28n) || (op === 263n))
      ? (
        ((op1 === 1n) || (op1 === 4n) || (op1 === 14n))
          ? (() => {
            const d = nth(1n, ins1);
            return (
              al_bool((!(d === 4n))) &&
              (
                al_bool((!(d === 5n))) &&
                (
                  al_bool((!(d === nth(1n, ins)))) &&
                  (al_bool((op === 10n)) || (al_bool((op === 13n)) || al_bool((!(d === nth(2n, ins))))))
                )
              )
            );
          })()
          : null
      )
      : null
  );
}

/** Single GPR destination of a frame-preserving op (not writing `rbp` or frame memory), -1 if pure/no-GPR-write, -2 else. */
// local
function xaBeX64UpSafeDef(ins: unknown, op: unknown): unknown {
  switch (op) {
    case 5n:
    case 6n:
    case 10n:
    case 13n:
    case 22n:
    case 28n:
    case 263n:
    case 50n:
    case 51n:
    case 191n:
    case 150n:
    {
      return -1n;
    }
    case 1n:
    case 2n:
    case 4n:
    case 11n:
    case 12n:
    case 15n:
    case 16n:
    case 23n:
    case 24n:
    case 25n:
    case 26n:
    case 27n:
    case 31n:
    case 32n:
    case 33n:
    case 34n:
    case 35n:
    case 36n:
    case 37n:
    case 38n:
    case 56n:
    case 61n:
    case 62n:
    case 69n:
    case 70n:
    case 77n:
    case 78n:
    case 135n:
    case 137n:
    case 138n:
    case 139n:
    case 141n:
    case 143n:
    case 163n:
    case 183n:
    case 189n:
    case 207n:
    case 245n:
    case 261n:
    {
      const d = nth(1n, ins);
      if ((d === 5n)) {
        return -2n;
      } else {
        return d;
      }
    }
    case 14n:
    {
      const d = nth(1n, ins);
      if (((d === 5n) || (nth(2n, ins) === 5n))) {
        return -2n;
      } else {
        return d;
      }
    }
    case 40n:
    case 42n:
    case 44n:
    case 120n:
    case 148n:
    case 187n:
    {
      const d = nth(1n, ins);
      if (((d === 5n) || (nth(2n, ins) === 5n) || (nth(3n, ins) === 5n))) {
        return -2n;
      } else {
        return d;
      }
    }
    case 76n:
    case 140n:
    case 145n:
    {
      const d = nth(2n, ins);
      if ((d === 5n)) {
        return -2n;
      } else {
        return d;
      }
    }
    default:
    {
      return -2n;
    }
  }
}

/** Update straight-line constant-slot map `ks` after emitting `ins`, invalidating conservatively on writes to rbp/frame. */
// local
function xaBeX64UpNextKs(ins: unknown, op: unknown, smin: unknown, ks: unknown, acc: unknown): unknown {
  if ((smin === 0n)) {
    return null;
  } else if (((op === 0n) || (op === 7n) || (op === 8n) || (op === 21n) || (op === 59n) || (op === 60n))) {
    return null;
  } else if ((op === 9n)) {
    if ((ks === null)) {
      return null;
    } else {
      return xaBeX64UpKeepCallKs(ks, null);
    }
  } else if (((op === 20n) && pairp(acc) && al_equal(head(acc), [1n, 5n, 4n]))) {
    return [cons(-8n, nth(1n, ins))];
  } else if (((op === 3n) && (nth(1n, ins) === 5n))) {
    if ((ks === null)) {
      return null;
    } else {
      return xaBeX64PeepAlDelSlotOverlap(nth(2n, ins), 8n, ks, null);
    }
  } else if (((op === 142n) && (nth(1n, ins) === 5n))) {
    const off = nth(2n, ins);
    if (((off === -8n) || ((off < -8n) && (off >= smin)))) {
      return cons(
        cons(off, nth(3n, ins)),
        ((ks === null) ? null : xaBeX64PeepAlDelSlotOverlap(off, 8n, ks, null))
      );
    } else {
      return null;
    }
  } else if ((xaBeX64UpSafeDef(ins, op) >= -1n)) {
    return ks;
  } else {
    return null;
  }
}

/** Update straight-line `[rbp+off] -> reg` cache `sm` after emitting `ins`. */
// local
function xaBeX64UpNextSm(ins: unknown, op: unknown, smin: unknown, sm: unknown): unknown {
  if ((smin === 0n)) {
    return null;
  } else if (((op === 3n) && (nth(1n, ins) === 5n))) {
    const off = nth(2n, ins);
    const r = nth(3n, ins);
    const sm0 = ((sm === null) ? null : xaBeX64PeepAlDelSlotOverlap(off, 8n, sm, null));
    if (((off < -8n) && (off >= smin) && (!(r === 4n)) && (!(r === 5n)))) {
      return cons(cons(off, r), sm0);
    } else {
      return sm0;
    }
  } else if (((op === 142n) && (nth(1n, ins) === 5n))) {
    if ((sm === null)) {
      return null;
    } else {
      return xaBeX64PeepAlDelSlotOverlap(nth(2n, ins), 8n, sm, null);
    }
  } else if (((op === 2n) &&
    (nth(2n, ins) === 5n) &&
    (nth(3n, ins) < -8n) &&
    (nth(3n, ins) >= smin) &&
    (!(nth(1n, ins) === 4n)) &&
    (!(nth(1n, ins) === 5n)))) {
    const d = nth(1n, ins);
    const off = nth(3n, ins);
    const sm0 = (
      (sm === null)
        ? null
        : xaBeX64PeepAlDelSlotReg(d, xaBeX64PeepAlDelSlotOverlap(off, 8n, sm, null), null)
    );
    return cons(cons(off, d), sm0);
  } else {
    const sd = xaBeX64UpSafeDef(ins, op);
    if ((sd === -1n)) {
      return sm;
    } else if ((sd >= 0n)) {
      if ((sm === null)) {
        return null;
      } else {
        return xaBeX64PeepAlDelSlotReg(sd, sm, null);
      }
    } else {
      return null;
    }
  }
}

/** True when any instruction in `xs` escapes a frame address at or above `esc-lim` (0 rejects any `rbp`/`rsp` escape). */
// local
function xaBeX64UpEscRbpP(xs: unknown, escLim: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const x = head(xs);
    const op = head(x);
    if ((((op === 14n) &&
        ((nth(2n, x) === 4n) ||
          ((nth(2n, x) === 5n) && ((escLim >= 0n) || (!(numberp(nth(3n, x)))) || (nth(3n, x) >= escLim))))) ||
      ((op === 148n) && ((nth(2n, x) === 5n) || (nth(3n, x) === 5n) || (nth(2n, x) === 4n))) ||
      ((op === 1n) &&
        (((nth(2n, x) === 5n) && (!(nth(1n, x) === 4n))) ||
          ((nth(2n, x) === 4n) && (!(nth(1n, x) === 5n))))))) {
      return true;
    } else {
      return xaBeX64UpEscRbpP(tail(xs), escLim);
    }
  }
}

/**
 * Final single-pass microarch cleanup: dead `[rbp+off]` stores, dup const slots, slot->reg reload forward, copy-chain
 * break, branch-over-jmp inversion, fallthrough jmp deletion, and `cmp`/`test`+`jcc` macro-fusion adjacency.
 */
// local
function xaBeX64UpWalk(xs: unknown, smin: unknown, ks: unknown, sm: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if (((smin < 0n) &&
      ((op === 142n) || (op === 3n)) &&
      (nth(1n, ins) === 5n) &&
      al_truthy((() => {
        const off = nth(2n, ins);
        return (
          (off < -8n)
            ? ((off >= smin) ? (((off & 7n) === 0n) ? xaBeX64UpDeadRbpStP(off, r1, 16n) : null) : null)
            : null
        );
      })()))) {
      return xaBeX64UpWalk(r1, smin, ((ks === null) ? null : xaBeX64PeepAlDelSlotOverlap(nth(2n, ins), 8n, ks, null)), ((sm === null) ? null : xaBeX64PeepAlDelSlotOverlap(nth(2n, ins), 8n, sm, null)), acc);
    } else if (((smin < 0n) &&
      (op === 142n) &&
      (nth(1n, ins) === 5n) &&
      (!(ks === null)) &&
      al_truthy((() => {
        const off = nth(2n, ins);
        return (
          (al_bool((off === -8n)) || (al_bool((off < -8n)) && al_bool((off >= smin)))) &&
          al_equal(xaBeX64PeepAlGet(off, ks), nth(3n, ins))
        );
      })()))) {
      return xaBeX64UpWalk(r1, smin, ks, sm, acc);
    } else if (((smin < 0n) &&
      (op === 2n) &&
      (nth(2n, ins) === 5n) &&
      (nth(3n, ins) < -8n) &&
      (nth(3n, ins) >= smin) &&
      (!(nth(1n, ins) === 4n)) &&
      (!(nth(1n, ins) === 5n)) &&
      (((!(ks === null)) && numberp(xaBeX64PeepAlGet(nth(3n, ins), ks))) ||
        ((!(sm === null)) && (!(xaBeX64PeepAlGet(nth(3n, ins), sm) === null)))))) {
      const d = nth(1n, ins);
      const off = nth(3n, ins);
      const kv = ((ks === null) ? null : xaBeX64PeepAlGet(off, ks));
      const sr = (numberp(kv) ? null : xaBeX64PeepAlGet(off, sm));
      if (numberp(kv)) {
        return xaBeX64UpWalk(r1, smin, ks, ((sm === null) ? null : xaBeX64PeepAlDelSlotReg(d, sm, null)), cons([4n, d, kv], acc));
      } else if ((sr === d)) {
        return xaBeX64UpWalk(r1, smin, ks, sm, acc);
      } else {
        return xaBeX64UpWalk(r1, smin, ks, ((sm === null) ? null : xaBeX64PeepAlDelSlotReg(d, sm, null)), cons([1n, d, sr], acc));
      }
    } else if (((op === 1n) &&
      (!(nth(1n, ins) === 4n)) &&
      (!(nth(1n, ins) === 5n)) &&
      (!(nth(2n, ins) === 4n)) &&
      (!(nth(2n, ins) === 5n)) &&
      (!(nth(1n, ins) === nth(2n, ins))) &&
      pairp(r1) &&
      (head(head(r1)) === 1n) &&
      (nth(2n, head(r1)) === nth(1n, ins)) &&
      (!(nth(1n, head(r1)) === 4n)) &&
      (!(nth(1n, head(r1)) === 5n)) &&
      (!(nth(1n, head(r1)) === nth(2n, ins))))) {
      const m2 = [1n, nth(1n, head(r1)), nth(2n, ins)];
      const sm1 = xaBeX64UpNextSm(m2, 1n, smin, xaBeX64UpNextSm(ins, 1n, smin, sm));
      return xaBeX64UpWalk(tail(r1), smin, ks, sm1, cons(m2, cons(ins, acc)));
    } else if ((((op === 5n) || (op === 6n)) &&
      al_truthy(xaBeX64InvertibleCcP(nth(1n, ins))) &&
      pairp(r1) &&
      (head(head(r1)) === 7n) &&
      al_truthy(xaBeX64PeepLocalLblP(nth(1n, head(r1)))) &&
      pairp(tail(r1)) &&
      (head(head(tail(r1))) === 0n) &&
      al_equal(nth(1n, head(tail(r1))), nth(2n, ins)))) {
      return xaBeX64UpWalk(tail(r1), smin, ks, sm, cons([5n, xaBeX64InvertCc(nth(1n, ins)), nth(1n, head(r1))], acc));
    } else if (((op === 7n) &&
      pairp(r1) &&
      (head(head(r1)) === 0n) &&
      al_equal(nth(1n, head(r1)), nth(1n, ins)))) {
      return xaBeX64UpWalk(r1, smin, ks, sm, acc);
    } else if ((pairp(r1) &&
      pairp(tail(r1)) &&
      ((head(head(tail(r1))) === 5n) || (head(head(tail(r1))) === 6n)) &&
      al_truthy(xaBeX64UpCmpIndepP(ins, head(r1))))) {
      const ks1 = xaBeX64UpNextKs(head(r1), head(head(r1)), smin, ks, acc);
      const sm1 = xaBeX64UpNextSm(head(r1), head(head(r1)), smin, sm);
      return xaBeX64UpWalk(tail(tail(r1)), smin, ks1, sm1, cons(head(tail(r1)), cons(ins, cons(head(r1), acc))));
    } else {
      return xaBeX64UpWalk(r1, smin, xaBeX64UpNextKs(ins, op, smin, ks, acc), xaBeX64UpNextSm(ins, op, smin, sm), cons(ins, acc));
    }
  }
}

/** True when `xs` contains a `(23/24 r _); (5/6 "o" _); (1 _ r)` overflow-copy candidate (0-alloc prescan). */
// local
function xaBeX64OvfHasJoP(xs: unknown): unknown {
  if (((xs === null) || (tail(xs) === null) || (tail(tail(xs)) === null))) {
    return null;
  } else if (al_truthy((() => {
    const x = head(xs);
    const y = head(tail(xs));
    const z = nth(2n, xs);
    return (
      (al_bool((head(x) === 23n)) || al_bool((head(x) === 24n))) &&
      (
        (al_bool((head(y) === 5n)) || al_bool((head(y) === 6n))) &&
        (
          al_equal(nth(1n, y), "o") &&
          (al_bool((head(z) === 1n)) && al_bool((nth(2n, z) === nth(1n, x))))
        )
      )
    );
  })())) {
    return true;
  } else {
    return xaBeX64OvfHasJoP(tail(xs));
  }
}

/** True when caller-saved GPR `r` is proven dead along straight-line `xs` (clobbered, overwritten, or dead in `ret-mask` at `ret`). */
// local
function xaBeX64OvfDeadP(r: unknown, xs: unknown, ltM: unknown, callArityM: unknown, retMask: unknown, fuel: bigint): unknown {
  if (((xs === null) || (fuel <= 0n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    const rb = al_wrap((1n << (r & 63n)));
    if (((op === 0n) || (op === 51n) || (op === 191n))) {
      return xaBeX64OvfDeadP(r, tail(xs), ltM, callArityM, retMask, al_wrap((fuel - 1n)));
    } else if ((op === 21n)) {
      return al_bool(((retMask & rb) === 0n));
    } else if ((op === 9n)) {
      return al_bool(((xaBeX64LvCallUseMask(nth(1n, ins), callArityM) & rb) === 0n));
    } else if ((((op === 7n) || (op === 8n)) && ltM.has(nth(1n, ins)))) {
      return xaBeX64OvfDeadP(r, (ltM.get(nth(1n, ins)) ?? null), ltM, callArityM, retMask, al_wrap((fuel - 1n)));
    } else if (((((op === 4n) || (op === 15n) || (op === 16n) || (op === 70n)) && (nth(1n, ins) === r)) ||
      (((op === 27n) || (op === 163n)) && (nth(1n, ins) === r) && (nth(2n, ins) === r)) ||
      (((op === 1n) ||
          (op === 2n) ||
          (op === 14n) ||
          (op === 38n) ||
          (op === 135n) ||
          (op === 143n) ||
          (op === 245n) ||
          (op === 261n)) &&
        (nth(1n, ins) === r) &&
        (!(nth(2n, ins) === r))))) {
      return true;
    } else if ((al_equal(ins, [1n, 4n, 5n]) ||
      al_equal(ins, [19n, 5n]) ||
      al_equal(ins, [150n, 224n, 0n]) ||
      al_truthy((() => {
        const mw = xaBeX64LvStraightRwMask(ins);
        return (al_bool((mw >= 0n)) && al_bool(((mw & rb) === 0n)));
      })()))) {
      return xaBeX64OvfDeadP(r, tail(xs), ltM, callArityM, retMask, al_wrap((fuel - 1n)));
    } else {
      return null;
    }
  }
}

/**
 * Match `(1 r a); mid[0..6]; (23/24 r b); (5/6 "o" L_slow); (1 dst r)` where `dst` is `a` (or `b` for `add`) and `r` is
 * dead on all exits, returning `(list rev-mid new-alu undo-alu L_slow rest)` or nil.
 */
// local
function xaBeX64OvfMatch(r: unknown, a: unknown, xs: unknown, ltM: unknown, callArityM: unknown, retMask: unknown, fuel: bigint, mid: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if ((((op === 23n) || (op === 24n)) &&
      (nth(1n, ins) === r) &&
      pairp(r1) &&
      pairp(tail(r1)) &&
      al_truthy((() => {
        const b = nth(2n, ins);
        const jo = head(r1);
        const mv = head(tail(r1));
        return (
          (!(b === r))
            ? (
              (!(b === a))
                ? (
                  (!(b === 4n))
                    ? (
                      (!(b === 5n))
                        ? (
                          ((head(jo) === 5n) || (head(jo) === 6n))
                            ? (
                              al_equal(nth(1n, jo), "o")
                                ? (
                                  ltM.has(nth(2n, jo))
                                    ? (
                                      (head(mv) === 1n)
                                        ? (
                                          (nth(2n, mv) === r)
                                            ? (() => {
                                              const dst = nth(1n, mv);
                                              const lslow = nth(2n, jo);
                                              return (
                                                ((dst === a) || ((op === 23n) && (dst === b)))
                                                  ? (
                                                    al_truthy(xaBeX64OvfDeadP(r, (ltM.get(lslow) ?? null), ltM, callArityM, retMask, 16n))
                                                      ? (
                                                        al_truthy(xaBeX64PpFlagsDeadP((ltM.get(lslow) ?? null), 16n))
                                                          ? xaBeX64OvfDeadP(r, tail(tail(r1)), ltM, callArityM, retMask, 16n)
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
                    : null
                )
                : null
            )
            : null
        );
      })()))) {
      const b = nth(2n, ins);
      const jo = head(r1);
      const dst = nth(1n, head(tail(r1)));
      const oth = ((dst === a) ? b : a);
      return [mid, [op, dst, oth], [((op === 23n) ? 24n : 23n), dst, oth], nth(2n, jo), tail(tail(r1))];
    } else if ((fuel <= 0n)) {
      return null;
    } else if ((((op === 5n) || (op === 6n)) &&
      ltM.has(nth(2n, ins)) &&
      al_truthy(xaBeX64OvfDeadP(r, (ltM.get(nth(2n, ins)) ?? null), ltM, callArityM, retMask, 16n)))) {
      return xaBeX64OvfMatch(r, a, r1, ltM, callArityM, retMask, al_wrap((fuel - 1n)), cons(ins, mid));
    } else if (((((op === 1n) ||
          (op === 4n) ||
          (op === 14n) ||
          (op === 25n) ||
          (op === 26n) ||
          (op === 27n) ||
          (op === 31n) ||
          (op === 32n) ||
          (op === 33n)) &&
        (!(nth(1n, ins) === r)) &&
        (!(nth(1n, ins) === a)) &&
        ((op === 4n) || (op === 31n) || (op === 32n) || (op === 33n) || (!(nth(2n, ins) === r)))) ||
      (((op === 10n) || (op === 13n)) && (!(nth(1n, ins) === r))) ||
      (((op === 22n) || (op === 28n) || (op === 263n)) &&
        (!(nth(1n, ins) === r)) &&
        (!(nth(2n, ins) === r))))) {
      return xaBeX64OvfMatch(r, a, r1, ltM, callArityM, retMask, al_wrap((fuel - 1n)), cons(ins, mid));
    } else {
      return null;
    }
  }
}

/** Walk `xs` rewriting checked `add`/`sub`+`jo`+`mov` sequences in place with cold 2-insn undo stubs appended at the tail. */
// local
function xaBeX64OvfWalk(xs: unknown, ltM: unknown, callArityM: unknown, retMask: unknown, pfx: unknown, nx: unknown, acc: unknown, stubs: unknown): unknown {
  if ((xs === null)) {
    if ((stubs === null)) {
      return reverse(acc);
    } else {
      return xaRevPrepend(acc, reverse(stubs));
    }
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((op === 1n) &&
      al_truthy((() => {
        const r = nth(1n, ins);
        const a = nth(2n, ins);
        return (
          al_bool((!(r === a))) &&
          (
            al_bool(((61496n & al_wrap((1n << (r & 63n)))) === 0n)) &&
            (al_bool((!(a === 4n))) && al_bool((!(a === 5n))))
          )
        );
      })()))) {
      const m = xaBeX64OvfMatch(nth(1n, ins), nth(2n, ins), tail(xs), ltM, callArityM, retMask, 6n, null);
      if ((m === null)) {
        return xaBeX64OvfWalk(tail(xs), ltM, callArityM, retMask, pfx, nx, cons(ins, acc), stubs);
      } else {
        const ulbl = (pfx + al_str(nx));
        return xaBeX64OvfWalk(nth(4n, m), ltM, callArityM, retMask, pfx, al_wrap((nx + 1n)), cons([5n, "o", ulbl], cons(nth(1n, m), xaAppendFast(nth(0n, m), acc))), cons([7n, nth(3n, m)], cons(nth(2n, m), cons([0n, ulbl], stubs))));
      }
    } else {
      return xaBeX64OvfWalk(tail(xs), ltM, callArityM, retMask, pfx, nx, cons(ins, acc), stubs);
    }
  }
}

/** True when IR `xs` writes or reads TC MV lanes (`gs:[216]`/`gs:[224]`), matching `xa-be-x64-lv-split`. */
// local
function xaBeX64OvfHasMvP(xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((((op === 71n) && ((nth(1n, ins) === 216n) || (nth(1n, ins) === 224n))) ||
      ((op === 70n) && (nth(2n, ins) === 224n)))) {
      return true;
    } else {
      return xaBeX64OvfHasMvP(tail(xs));
    }
  }
}

/**
 * Collapse checked fixnum `add`/`sub` copy-around-overflow (`mov t,a; ...; add/sub t,b; jo L; mov dst,t`) into
 * in-place `add/sub dst,other; jo L_undo` with a cold 2-insn exact modular undo stub `(sub/add dst,other; jmp L)`.
 */
export function xaBeX64OvfUndo(ir: unknown, callArityM: unknown, mvRetP: unknown): unknown {
  if (((ir === null) ||
    (!(head(head(ir)) === 0n)) ||
    (!(stringp(nth(1n, head(ir))))) ||
    (!al_truthy(xaBeX64OvfHasJoP(ir))))) {
    return ir;
  } else {
    const rm = ((al_truthy(mvRetP) || al_truthy(xaBeX64OvfHasMvP(ir))) ? 61759n : 61497n);
    return xaBeX64OvfWalk(ir, xaBeX64PpLblTails(ir, new Map()), callArityM, rm, (".Lovf_" + nth(1n, head(ir)) + "_"), 0n, null, null);
  }
}

/** Run final microarchitectural polish over a compiled x86-64 function IR (guarded or raw). */
export function xaBeX64UarchPost(ir: unknown, fr: unknown, hasFpGetP: unknown): unknown {
  if ((ir === null)) {
    return ir;
  } else {
    const ct = (
      al_bool((!(xaBeX64FrCountedP(fr) === null))) &&
      al_bool((!(al_equal(xaBeX64FrCountedP(fr), 0n))))
    );
    const alP = al_bool((xaBeX64FrAllocaBase(fr) < 0n));
    const stTop = (al_truthy(ct) ? al_wrap((-8n - al_wrap((8n * xaBeX64FrStageStart(fr))))) : 0n);
    const escLim = (al_truthy(hasFpGetP) ? 0n : (al_truthy(ct) ? (al_truthy(alP) ? xaAirRaMax2(stTop, xaBeX64FrTmp3(fr)) : stTop) : (al_truthy(alP) ? xaBeX64FrTmp3(fr) : 0n)));
    const smin = (al_truthy(hasFpGetP) ? 0n : ((!(al_truthy(xaBeX64UpEscRbpP(ir, 0n)))) ? (al_truthy(alP) ? xaBeX64FrTmp3(fr) : -1000000000n) : (((escLim < 0n) && (!(al_truthy(xaBeX64UpEscRbpP(ir, escLim))))) ? escLim : 0n)));
    return xaBeX64UpWalk(ir, smin, null, null, null);
  }
}

