// [Alien pure view (ts) | 76 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x: any): string => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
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
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Lower indexed `l.loadx` without forced zero-extension via `xa-be-x64-emit-loadx-ex`. */
export function xaBeX64EmitLoadx(dstXloc: unknown, args: unknown, dty: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  return xaBeX64EmitLoadxEx(dstXloc, args, dty, null, locMap, vmap, fr, dataMap, st);
}

/** Lower indexed l.storex using direct x86-64 SIB stores (scales 1/4/8) when legal, else clean address calc. */
export function xaBeX64EmitStorex(args: unknown, valtbl: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
  const rem = (al_truthy(hasTy) ? tail(args) : args);
  const opBase = nth(0n, rem);
  const opIdx = nth(1n, rem);
  const nrem = xaListLen(rem);
  const opVal = head(reverse(rem));
  const vty = xaAirVOpType(opVal, valtbl);
  const mty = al_str((al_truthy(hasTy) ? xaAirVOpArg1(head(args)) : ((!(vty === null)) ? vty : "i64")));
  const opSc = ((nrem >= 4n) ? nth(2n, rem) : null);
  const opDisp = ((nrem >= 5n) ? nth(3n, rem) : null);
  const vVarP = al_eq(xaAirVOpTag(opVal), sym("var"));
  const vXloc = (al_truthy(vVarP) ? xaBeX64VregLoc(xaAirVOpArg1(opVal), locMap, vmap, fr) : null);
  const vg = (al_truthy(vVarP) ? xaBeX64OpGprId(vXloc) : -1n);
  const bg = (
    al_eq(xaAirVOpTag(opBase), sym("var"))
      ? xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(opBase), locMap, vmap, fr))
      : -1n
  );
  const ig = (
    al_eq(xaAirVOpTag(opIdx), sym("var"))
      ? xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(opIdx), locMap, vmap, fr))
      : -1n
  );
  const scVal = xaBeX64ImmScale(opSc);
  const dispVal = xaBeX64SibDispVal(opDisp);
  const sibBoth = xaBeX64SibRegsOkP(bg, ig);
  const sibLoadIdx = (
    al_bool((!al_truthy(sibBoth))) &&
    (
      al_bool((bg >= 0n)) &&
      (
        al_bool((!(bg === 11n))) &&
        (al_bool((ig < 0n)) && (al_bool((vg >= 0n)) && al_bool((!(vg === 11n)))))
      )
    )
  );
  const sibLoadBase = (
    al_bool((!al_truthy(sibBoth))) &&
    (
      al_bool((bg < 0n)) &&
      (
        al_bool((ig >= 0n)) &&
        (
          al_bool((!(ig === 11n))) &&
          (al_bool((!((ig & 7n) === 4n))) && (al_bool((vg >= 0n)) && al_bool((!(vg === 11n)))))
        )
      )
    )
  );
  const sibOk = (
    (!(dispVal === null))
      ? (al_truthy(sibBoth) ? sibBoth : (al_truthy(sibLoadIdx) ? sibLoadIdx : sibLoadBase))
      : null
  );
  const sibOp = ((al_truthy(sibOk) &&
    (scVal === 8n) &&
    (al_equal(mty, "i64") || al_equal(mty, "val") || al_equal(mty, "ptr"))) ? 45n : ((al_truthy(sibOk) && (scVal === 1n) && al_truthy(xaBeX64W64P(mty))) ? 188n : ((al_truthy(sibOk) && (scVal === 4n) && al_equal(mty, "i32")) ? 43n : ((al_truthy(sibOk) && (scVal === 1n) && al_equal(mty, "i32")) ? 248n : ((al_truthy(sibOk) && (scVal === 1n) && al_equal(mty, "i8")) ? 41n : 0n)))));
  if ((sibOp > 0n)) {
    if (al_truthy(sibLoadIdx)) {
      const __th_1 = st;
      const __th_2 = xaBeX64LoadOpGpr(opIdx, 11n, locMap, vmap, fr, null, dataMap, __th_1);
      return xaBeX64Emit(((dispVal === 0n) ? [sibOp, bg, 11n, vg] : [sibOp, bg, 11n, vg, dispVal]), __th_2);
    } else if (al_truthy(sibLoadBase)) {
      const __th_1 = st;
      const __th_2 = xaBeX64LoadOpGpr(opBase, 11n, locMap, vmap, fr, null, dataMap, __th_1);
      return xaBeX64Emit(((dispVal === 0n) ? [sibOp, 11n, ig, vg] : [sibOp, 11n, ig, vg, dispVal]), __th_2);
    } else if ((vg >= 0n)) {
      return xaBeX64Emit(((dispVal === 0n) ? [sibOp, bg, ig, vg] : [sibOp, bg, ig, vg, dispVal]), st);
    } else {
      const __th_1 = st;
      const __th_2 = xaBeX64LoadOpGpr(opVal, 11n, locMap, vmap, fr, null, dataMap, __th_1);
      return xaBeX64Emit(((dispVal === 0n) ? [sibOp, bg, ig, 11n] : [sibOp, bg, ig, 11n, dispVal]), __th_2);
    }
  } else if (((al_equal(mty, "f64") || al_equal(mty, "f32")) &&
    al_truthy(vVarP) &&
    (vg < 0n) &&
    al_truthy(sibBoth) &&
    (!(dispVal === null)) &&
    al_truthy(xaBeX64LeaScaleP(scVal)))) {
    return xaBeX64StoreToMem(
      mty,
      11n,
      dispVal,
      opVal,
      null,
      locMap,
      vmap,
      fr,
      dataMap,
      xaBeX64EmitLeaScaled(bg, ig, scVal, st)
    );
  } else if (((al_equal(mty, "f64") || al_equal(mty, "f32")) && al_truthy(vVarP) && (vg < 0n))) {
    const __th_1 = st;
    const __th_2 = xaBeX64EmitIdxAddrClean(11n, opBase, opIdx, opSc, opDisp, locMap, vmap, fr, dataMap, __th_1);
    return xaBeX64StoreToMem(mty, 11n, 0n, opVal, null, locMap, vmap, fr, dataMap, __th_2);
  } else if (((vg >= 0n) &&
    (!(vg === 11n)) &&
    al_truthy(sibBoth) &&
    (!(dispVal === null)) &&
    al_truthy(xaBeX64LeaScaleP(scVal)) &&
    (al_equal(mty, "i64") ||
      al_equal(mty, "val") ||
      al_equal(mty, "ptr") ||
      al_equal(mty, "i32") ||
      al_equal(mty, "i16")))) {
    return xaBeX64StoreToMem(
      mty,
      11n,
      dispVal,
      opVal,
      null,
      locMap,
      vmap,
      fr,
      dataMap,
      xaBeX64EmitLeaScaled(bg, ig, scVal, st)
    );
  } else {
    const areg = xaBeX64PickGprTemp(((vg >= 0n) ? [vg] : null));
    const tmp0 = xaBeX64FrTmp0(fr);
    const __th_1 = st;
    const __th_2 = xaBeX64Emit([3n, 5n, tmp0, areg], __th_1);
    const __th_3 = xaBeX64EmitIdxAddrClean(areg, opBase, opIdx, opSc, opDisp, locMap, vmap, fr, dataMap, __th_2);
    const __th_4 = xaBeX64StoreToMem(mty, areg, 0n, opVal, null, locMap, vmap, fr, dataMap, __th_3);
    return xaBeX64Emit([2n, areg, 5n, tmp0], __th_4);
  }
}

/**
 * Lower l.store.wb: store the value, fast-skip fixnums/nil and nursery-only writes with no
 * active arena, and call rt_rem_slot only for old-gen or arena-active heap pointer writes.
 */
export function xaBeX64EmitStoreWb(args: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
  const rem = (al_truthy(hasTy) ? tail(args) : args);
  const opBase = nth(0n, rem);
  const opOff = nth(1n, rem);
  const opVal = nth(2n, rem);
  const vVarP = al_eq(xaAirVOpTag(opVal), sym("var"));
  const vg = (al_truthy(vVarP) ? xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(opVal), locMap, vmap, fr)) : -1n);
  const tmp0 = xaBeX64FrTmp0(fr);
  const lskipR = xaBeX64NewLbl(".Lwbs_", st);
  const lskip = head(lskipR);
  const lcallR = xaBeX64NewLbl(".Lwbc_", tail(lskipR));
  const lcall = head(lcallR);
  const st0 = tail(lcallR);
  const st1 = (
    (vg === 7n)
      ? (() => {
        const __th_1 = st0;
        const __th_2 = xaBeX64Emit([3n, 5n, tmp0, 7n], __th_1);
        const __th_3 = xaBeX64EmitAddrAdd(7n, opBase, opOff, locMap, vmap, fr, dataMap, __th_2);
        return xaBeX64Emit([2n, 6n, 5n, tmp0], __th_3);
      })()
      : (() => {
        const __th_1 = st0;
        const __th_2 = xaBeX64EmitAddrAdd(7n, opBase, opOff, locMap, vmap, fr, dataMap, __th_1);
        return xaBeX64LoadOpGpr(opVal, 6n, locMap, vmap, fr, null, dataMap, __th_2);
      })()
  );
  const __th_1 = st1;
  const __th_2 = xaBeX64Emit([3n, 7n, 0n, 6n], __th_1);
  const __th_3 = xaBeX64Emit([1n, 0n, 6n], __th_2);
  const __th_4 = xaBeX64Emit([31n, 0n, 7n], __th_3);
  const __th_5 = xaBeX64Emit([5n, "e", lskip], __th_4);
  const __th_6 = xaBeX64Emit([10n, 0n, 7n], __th_5);
  const __th_7 = xaBeX64Emit([5n, "e", lskip], __th_6);
  const __th_8 = xaBeX64Emit([70n, 10n, 16n], __th_7);
  const __th_9 = xaBeX64Emit([1n, 11n, 7n], __th_8);
  const __th_10 = xaBeX64Emit([24n, 11n, 10n], __th_9);
  const __th_11 = xaBeX64Emit([70n, 10n, 32n], __th_10);
  const __th_12 = xaBeX64Emit([22n, 11n, 10n], __th_11);
  const __th_13 = xaBeX64Emit([5n, "ae", lcall], __th_12);
  const __th_14 = xaBeX64Emit([70n, 10n, 65496n], __th_13);
  const __th_15 = xaBeX64Emit([28n, 10n, 10n], __th_14);
  const __th_16 = xaBeX64Emit([5n, "ne", lcall], __th_15);
  const __th_17 = xaBeX64Emit([0n, lskip], __th_16);
  const __th_18 = xaBeX64EmitCold([0n, lcall], __th_17);
  const __th_19 = xaBeX64EmitCold([9n, "rt_rem_slot"], __th_18);
  return xaBeX64EmitCold([7n, lskip], __th_19);
}

/** Indexes the RA cold-safepoint save plan by linear instruction position. */
export function xaBeX64SavePlanMap(plan: unknown, m: unknown): unknown {
  if ((plan === null)) {
    return m;
  } else {
    return xaBeX64SavePlanMap(tail(plan), mapPut(m, head(head(plan)), tail(head(plan))));
  }
}

/** Save pairs `((reg save-loc rk) ...)` the RA planned for the cold safepoint at linear position `ipos`, or nil. */
export function xaBeX64CspSaves(ctx: unknown, ipos: unknown): unknown {
  if ((al_len(ctx) > 11n)) {
    return ((al_at(ctx, 11n)).get(ipos) ?? null);
  } else {
    return null;
  }
}

/** Highest raw save slot index in the pairs of one save-plan position, at least `mx`. */
export function xaBeX64PairsMaxRaw(pairs: unknown, mx: unknown): unknown {
  if ((pairs === null)) {
    return mx;
  } else if (al_truthy(xaAirRaRawSlotP(nth(1n, head(pairs))))) {
    return xaBeX64PairsMaxRaw(tail(pairs), xaBeX64Max2(mx, nth(1n, nth(1n, head(pairs)))));
  } else {
    return xaBeX64PairsMaxRaw(tail(pairs), mx);
  }
}

/** Highest raw save slot index of a cold-safepoint save plan, at least `mx` (the frame must lay those slots out). */
export function xaBeX64PlanMaxRaw(plan: unknown, mx: unknown): unknown {
  if ((plan === null)) {
    return mx;
  } else {
    return xaBeX64PlanMaxRaw(tail(plan), xaBeX64PairsMaxRaw(tail(head(plan)), mx));
  }
}

/**
 * Emit, on the cold path before the slow call's argument setup, the stores of every register a cold safepoint must
 * preserve into its save slot (GPRs by mov, FP values by movsd).
 */
export function xaBeX64EmitCspSavesCold(saves: unknown, fr: unknown, st: unknown): unknown {
  return xaBeX64EmitCspSavesIn(true, saves, fr, st);
}

/**
 * Emit, on the cold path right after the slow call, the reloads of the saved registers; each GC save slot is then
 * reset to nil so no stale root outlives the call.
 */
export function xaBeX64EmitCspRestoresCold(saves: unknown, fr: unknown, st: unknown): unknown {
  return xaBeX64EmitCspRestoresIn(true, saves, fr, st);
}

/** Emit `ins` onto the out-of-line cold stream when `cold-p`, else inline. */
export function xaBeX64EmitIn(coldP: unknown, ins: unknown, st: unknown): unknown {
  if (al_truthy(coldP)) {
    return xaBeX64EmitCold(ins, st);
  } else {
    return xaBeX64Emit(ins, st);
  }
}

/**
 * Emit the save-slot stores of a cold safepoint's live caller-saved registers (GPRs by mov, FP values by movsd), on
 * the cold stream when `cold-p` (an `l.alloc` slow path) or inline (a call that is itself in a cold block).
 */
export function xaBeX64EmitCspSavesIn(coldP: unknown, saves: unknown, fr: unknown, st: unknown): unknown {
  if ((saves === null)) {
    return st;
  } else {
    const sv = head(saves);
    const rx = xaBeX64ResolveLoc(nth(0n, sv), fr);
    const sx = xaBeX64ResolveLoc(nth(1n, sv), fr);
    return xaBeX64EmitCspSavesIn(coldP, tail(saves), fr, xaBeX64EmitIn(coldP, (al_eq(head(rx), sym("xmm")) ? [96n, 5n, tail(sx), tail(rx)] : [3n, 5n, tail(sx), tail(rx)]), st));
  }
}

/**
 * Emit the reloads of a cold safepoint's saved registers after its call, resetting each GC save slot to nil so no
 * stale root outlives the call; cold stream or inline as in `xa-be-x64-emit-csp-saves-in`.
 */
export function xaBeX64EmitCspRestoresIn(coldP: unknown, saves: unknown, fr: unknown, st: unknown): unknown {
  if ((saves === null)) {
    return st;
  } else {
    const sv = head(saves);
    const rx = xaBeX64ResolveLoc(nth(0n, sv), fr);
    const sx = xaBeX64ResolveLoc(nth(1n, sv), fr);
    const st1 = xaBeX64EmitIn(coldP, (al_eq(head(rx), sym("xmm")) ? [95n, tail(rx), 5n, tail(sx)] : [2n, tail(rx), 5n, tail(sx)]), st);
    return xaBeX64EmitCspRestoresIn(coldP, tail(saves), fr, (
      al_truthy(xaAirRaGcSlotP(nth(1n, sv)))
        ? xaBeX64EmitIn(coldP, [142n, 5n, tail(sx), 7n], st1)
        : st1
    ));
  }
}

/**
 * Lower a `c` op (`call*`). A call in a cold block is a cold safepoint: the caller-saved registers live across it
 * (the RA save plan at `ipos`) are stored before its argument setup and reloaded after its results are received.
 */
export function xaBeX64LowerInstOpC(ins: unknown, ipos: unknown, airFn: unknown, ctx: unknown, st: unknown, opstr: unknown, c0: unknown, c2: unknown, args: unknown, dsts: unknown, dataMap: unknown, locMap: unknown, vmap: unknown, fr: unknown, valtbl: unknown, hasD0: unknown, d0: unknown, d0Ty: unknown, d0Xloc: unknown): unknown {
  const saves = xaBeX64CspSaves(ctx, ipos);
  const st0 = xaBeX64EmitCspSavesIn(null, saves, fr, st);
  return xaBeX64EmitCspRestoresIn(null, saves, fr, (
    ((al_equal(opstr, "call") || al_equal(opstr, "call.u")) && (!(xaAirIntAbiAttr(ins) === null)))
      ? xaBeX64LowerAbiCall(ins, ctx, st0, args, dsts, dataMap, locMap, vmap, fr, valtbl)
      : xaBeX64LowerCallOp(ins, ctx, st0, opstr, args, dsts, dataMap, locMap, vmap, fr, valtbl)
  ));
}

/** True when `nm` is one of the x86-64 software vector-scratch helpers returning its caller-supplied frame pointer in rax. */
// local
function xaBeX64FpxVecScratchRtP(nm: unknown): unknown {
  return (
    al_equal(nm, "rt_fma_soft_v2f64") ||
    (
      al_equal(nm, "rt_fma_soft_v4f32") ||
      (al_equal(nm, "rt_f16_narrow_v") || al_equal(nm, "rt_f16_widen_v"))
    )
  );
}

/** Emit a direct vector load of width `tb <= 16` from `[r11 + 0]` into `d-xloc` (XMM reg or SIMD spill slot). */
// local
function xaBeX64FpxEmitVloadR11(dXloc: unknown, tb: unknown, fr: unknown, st: unknown): unknown {
  const dx = xaBeX64OpXmmId(dXloc);
  const tx = ((dx >= 0n) ? dx : xaBeX64PickXmmTemp(fr, null));
  const tmp0 = xaBeX64FrTmp0(fr);
  const s0 = ((dx < 0n) ? xaBeX64EmitXmmTmpSaveOp(fr, 98n, tmp0, tx, st) : st);
  const s1 = (() => {
    const __th_1 = s0;
    const __th_2 = xaBeX64Emit(
      ((tb <= 4n) ? [114n, tx, 11n, 0n] : ((tb <= 8n) ? [95n, tx, 11n, 0n] : [97n, tx, 11n, 0n])),
      __th_1
    );
    return xaBeX64StoreXmm(dXloc, tx, fr, __th_2);
  })();
  if ((dx < 0n)) {
    return xaBeX64EmitXmmTmpRestOp(fr, 97n, tx, tmp0, s1);
  } else {
    return s1;
  }
}

/**
 * Scan 1..3 consecutive `(v.store (imm-type sty) (var p-nm) (imm-i off) arg)` instructions starting at `k`,
 * returning `(cons next-idx (reverse entries))` where each entry is `(list sty off arg)`, or nil.
 */
// local
function xaBeX64FpxScanVstores(insts: unknown, k: unknown, n: unknown, pNm: unknown, effOff: unknown, acc: unknown): unknown {
  if (((k >= n) || (xaListLen(acc) >= 3n))) {
    if (pairp(acc)) {
      return cons(k, reverse(acc));
    } else {
      return null;
    }
  } else {
    const ins = xaAirVInstAt(insts, k);
    const as = xaAirInstArgs(ins);
    if ((al_equal(al_str(xaAirInstOp(ins)), "v.store") &&
      (xaListLen(as) === 4n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), pNm) &&
      al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i")) &&
      al_truthy(xaBeX64I32Fits(al_wrap((effOff + xaAirVOpArg1(nth(2n, as)))))))) {
      return xaBeX64FpxScanVstores(insts, al_wrap((k + 1n)), n, pNm, effOff, cons([xaAirVOpArg1(nth(0n, as)), xaAirVOpArg1(nth(2n, as)), nth(3n, as)], acc));
    } else if (pairp(acc)) {
      return cons(k, reverse(acc));
    } else {
      return null;
    }
  }
}

/** Emit direct `[rbp + eff-off + off]` vector stores for `entries` from `xa-be-x64-fpx-scan-vstores` without materializing `p`. */
// local
function xaBeX64FpxEmitVstores(entries: unknown, effOff: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  if ((entries === null)) {
    return st;
  } else {
    const e = head(entries);
    const tb = nth(3n, xaBeX64VecInfo(nth(0n, e)));
    const disp = al_wrap((effOff + nth(1n, e)));
    const arg = nth(2n, e);
    const sop = ((tb <= 4n) ? 115n : ((tb <= 8n) ? 96n : 98n));
    const sx = (
      al_eq(xaAirVOpTag(arg), sym("var"))
        ? xaBeX64OpXmmId(xaBeX64VregLoc(xaAirVOpArg1(arg), locMap, vmap, fr))
        : -1n
    );
    const st1 = (
      (sx >= 0n)
        ? xaBeX64Emit([sop, 5n, disp, sx], st)
        : (() => {
          const tx = xaBeX64PickXmmTemp(fr, null);
          const tmp0 = xaBeX64FrTmp0(fr);
          const __th_1 = st;
          const __th_2 = xaBeX64EmitXmmTmpSaveOp(fr, 98n, tmp0, tx, __th_1);
          const __th_3 = xaBeX64LoadOpXmm(arg, tx, locMap, vmap, fr, dataMap, __th_2);
          const __th_4 = xaBeX64Emit([sop, 5n, disp, tx], __th_3);
          return xaBeX64EmitXmmTmpRestOp(fr, 97n, tx, tmp0, __th_4);
        })()
    );
    return xaBeX64FpxEmitVstores(tail(entries), effOff, locMap, vmap, fr, dataMap, st1);
  }
}

/**
 * Fuse the whole `xa-be-x64-fpx-scratch` sequence (`l.alloca -> 1..3 v.store -> l.ptr.to.i64 -> call.rt -> l.i64.to.ptr -> v.load`)
 * directly against `[rbp + eff-off]` and scratch `r11`, so no frame-derived address is ever spilled under GPR pressure.
 */
export function xaBeX64TryFpxAllocaCall(insts: unknown, i: unknown, n: unknown, bstart: unknown, airFn: unknown, ctx: unknown, st: unknown): unknown {
  if ((al_wrap((i + 5n)) >= n)) {
    return null;
  } else {
    const fr = al_at(ctx, 4n);
    const uses = al_at(ctx, 8n);
    const ins0 = xaAirVInstAt(insts, i);
    const d0 = xaAirInstDsts(ins0);
    const pNm = ((pairp(d0) && (tail(d0) === null)) ? xaAirVDstName(head(d0)) : null);
    const aoff = ((pNm === null) ? null : (xaBeX64FrAllocaMap(fr).get(al_str(pNm)) ?? null));
    const effOff = ((aoff === null) ? null : (xaBeX64FrAllocaBase(fr) + aoff));
    if ((!((!(effOff === null)) && al_truthy(xaBeX64I32Fits(effOff))))) {
      return null;
    } else {
      const vs = xaBeX64FpxScanVstores(insts, al_wrap((i + 1n)), n, pNm, effOff, null);
      if (((vs === null) ||
        (al_wrap((head(vs) + 3n)) >= n) ||
        (!(al_equal(xaBeX64UseCnt(uses, pNm), al_wrap((1n + xaListLen(tail(vs))))))))) {
        return null;
      } else {
        const pi = head(vs);
        const ci = al_wrap((pi + 1n));
        const i2i = xaAirVInstAt(insts, pi);
        const d1 = xaAirInstDsts(i2i);
        const a1 = xaAirInstArgs(i2i);
        const ic = xaAirVInstAt(insts, ci);
        const ip = xaAirVInstAt(insts, al_wrap((ci + 1n)));
        const il = xaAirVInstAt(insts, al_wrap((ci + 2n)));
        const ac = xaAirInstArgs(ic);
        const dc = xaAirInstDsts(ic);
        const ap = xaAirInstArgs(ip);
        const dp = xaAirInstDsts(ip);
        const al = xaAirInstArgs(il);
        const dl = xaAirInstDsts(il);
        const rtName = ((al_equal(al_str(xaAirInstOp(ic)), "call.rt") && pairp(ac)) ? xaAirVCalleeName(ac) : null);
        const cargs = (pairp(ac) ? tail(ac) : null);
        if ((!(al_equal(al_str(xaAirInstOp(i2i)), "l.ptr.to.i64") &&
          pairp(d1) &&
          (tail(d1) === null) &&
          pairp(a1) &&
          (tail(a1) === null) &&
          al_eq(xaAirVOpTag(head(a1)), sym("var")) &&
          al_equal(xaAirVOpArg1(head(a1)), pNm) &&
          al_equal(xaBeX64UseCnt(uses, xaAirVDstName(head(d1))), 1n) &&
          al_truthy(xaBeX64FpxVecScratchRtP(rtName)) &&
          pairp(cargs) &&
          (xaListLen(cargs) <= 2n) &&
          al_eq(xaAirVOpTag(head(cargs)), sym("var")) &&
          al_equal(xaAirVOpArg1(head(cargs)), xaAirVDstName(head(d1))) &&
          pairp(dc) &&
          (tail(dc) === null) &&
          al_equal(al_str(xaAirInstOp(ip)), "l.i64.to.ptr") &&
          pairp(dp) &&
          (tail(dp) === null) &&
          pairp(ap) &&
          (tail(ap) === null) &&
          al_eq(xaAirVOpTag(head(ap)), sym("var")) &&
          al_equal(xaAirVOpArg1(head(ap)), xaAirVDstName(head(dc))) &&
          al_equal(al_str(xaAirInstOp(il)), "v.load") &&
          pairp(dl) &&
          (tail(dl) === null) &&
          (xaListLen(al) === 3n) &&
          al_eq(xaAirVOpTag(nth(1n, al)), sym("var")) &&
          al_equal(xaAirVOpArg1(nth(1n, al)), xaAirVDstName(head(dp))) &&
          al_eq(xaAirVOpTag(nth(2n, al)), sym("imm-i")) &&
          al_equal(xaAirVOpArg1(nth(2n, al)), 0n) &&
          al_equal(xaBeX64UseCnt(uses, xaAirVDstName(head(dc))), 1n) &&
          al_equal(xaBeX64UseCnt(uses, xaAirVDstName(head(dp))), 1n)))) {
          return null;
        } else {
          const dlTy = xaAirVDstType(head(dl));
          const tb = nth(3n, xaBeX64VecInfo(dlTy));
          if ((tb > 16n)) {
            return null;
          } else {
            const dataMap = al_at(ctx, 1n);
            const locMap = al_at(ctx, 2n);
            const vmap = al_at(ctx, 3n);
            const ipos = al_wrap((bstart + al_wrap((2n * al_wrap((ci + 1n))))));
            const saves = xaBeX64CspSaves(ctx, ipos);
            const dlXloc = xaBeX64VregLoc(xaAirVDstName(head(dl)), locMap, vmap, fr);
            const st1 = (() => {
              const __th_1 = st;
              const __th_2 = xaBeX64FpxEmitVstores(tail(vs), effOff, locMap, vmap, fr, dataMap, __th_1);
              return xaBeX64EmitCspSavesIn(null, saves, fr, __th_2);
            })();
            const st2 = (
              pairp(tail(cargs))
                ? xaBeX64LoadOpGpr(nth(1n, cargs), 6n, locMap, vmap, fr, null, dataMap, st1)
                : st1
            );
            const st3 = (() => {
              const __th_1 = st2;
              const __th_2 = xaBeX64Emit([14n, 7n, 5n, effOff], __th_1);
              const __th_3 = xaBeX64Emit([9n, rtName], __th_2);
              const __th_4 = xaBeX64Emit([1n, 11n, 0n], __th_3);
              const __th_5 = xaBeX64EmitCspRestoresIn(null, saves, fr, __th_4);
              return xaBeX64FpxEmitVloadR11(dlXloc, tb, fr, __th_5);
            })();
            return cons(al_wrap((al_wrap((ci + 3n)) - i)), st3);
          }
        }
      }
    }
  }
}

/**
 * Fuse `call.rt <vec-scratch> -> q; l.i64.to.ptr q -> qp; v.load vty qp 0 -> dst` so the returned frame buffer address
 * stays in scratch `r11` across cold-safepoint restores instead of spilling a frame-derived address into a stack slot.
 */
export function xaBeX64TryFpxScratchCall(insts: unknown, i: unknown, n: unknown, bstart: unknown, airFn: unknown, ctx: unknown, st: unknown): unknown {
  if ((al_wrap((i + 2n)) >= n)) {
    return null;
  } else {
    const ins0 = xaAirVInstAt(insts, i);
    const ins1 = xaAirVInstAt(insts, al_wrap((i + 1n)));
    const ins2 = xaAirVInstAt(insts, al_wrap((i + 2n)));
    const a0 = xaAirInstArgs(ins0);
    const d0 = xaAirInstDsts(ins0);
    const a1 = xaAirInstArgs(ins1);
    const d1 = xaAirInstDsts(ins1);
    const a2 = xaAirInstArgs(ins2);
    const d2 = xaAirInstDsts(ins2);
    const rtName = (pairp(a0) ? xaAirVCalleeName(a0) : null);
    if ((!(al_truthy(xaBeX64FpxVecScratchRtP(rtName)) &&
      pairp(d0) &&
      (tail(d0) === null) &&
      al_equal(al_str(xaAirInstOp(ins1)), "l.i64.to.ptr") &&
      pairp(d1) &&
      (tail(d1) === null) &&
      pairp(a1) &&
      (tail(a1) === null) &&
      al_eq(xaAirVOpTag(head(a1)), sym("var")) &&
      al_equal(xaAirVOpArg1(head(a1)), xaAirVDstName(head(d0))) &&
      al_equal(al_str(xaAirInstOp(ins2)), "v.load") &&
      pairp(d2) &&
      (tail(d2) === null) &&
      (xaListLen(a2) === 3n) &&
      al_eq(xaAirVOpTag(nth(1n, a2)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(1n, a2)), xaAirVDstName(head(d1))) &&
      al_eq(xaAirVOpTag(nth(2n, a2)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(2n, a2)), 0n) &&
      al_equal(xaBeX64UseCnt(al_at(ctx, 8n), xaAirVDstName(head(d0))), 1n) &&
      al_equal(xaBeX64UseCnt(al_at(ctx, 8n), xaAirVDstName(head(d1))), 1n)))) {
      return null;
    } else {
      const d2Ty = xaAirVDstType(head(d2));
      const tb = nth(3n, xaBeX64VecInfo(d2Ty));
      if ((tb > 16n)) {
        return null;
      } else {
        const dataMap = al_at(ctx, 1n);
        const locMap = al_at(ctx, 2n);
        const vmap = al_at(ctx, 3n);
        const fr = al_at(ctx, 4n);
        const valtbl = xaAirFnValtbl(airFn);
        const ipos = al_wrap((bstart + al_wrap((2n * al_wrap((i + 1n))))));
        const saves = xaBeX64CspSaves(ctx, ipos);
        const d2Xloc = xaBeX64VregLoc(xaAirVDstName(head(d2)), locMap, vmap, fr);
        const st1 = (() => {
          const __th_1 = st;
          const __th_2 = xaBeX64EmitCspSavesIn(null, saves, fr, __th_1);
          const __th_3 = xaBeX64EmitFixedArgsSetup(tail(a0), null, valtbl, locMap, vmap, fr, dataMap, __th_2);
          const __th_4 = xaBeX64Emit([9n, rtName], __th_3);
          const __th_5 = xaBeX64Emit([1n, 11n, 0n], __th_4);
          const __th_6 = xaBeX64EmitCspRestoresIn(null, saves, fr, __th_5);
          return xaBeX64FpxEmitVloadR11(d2Xloc, tb, fr, __th_6);
        })();
        return cons(3n, st1);
      }
    }
  }
}

/** Store a newly allocated object's 64-bit header word at `[r-dst + 0]`, using an immediate store when it fits in i32. */
export function xaBeX64EmitAllocHdr(rDst: unknown, hdr: unknown, st: unknown): unknown {
  if (al_truthy(xaBeX64I32Fits(hdr))) {
    return xaBeX64Emit([142n, rDst, 0n, hdr], st);
  } else {
    const __th_1 = st;
    const __th_2 = xaBeX64Emit([4n, 11n, hdr], __th_1);
    return xaBeX64Emit([3n, rDst, 0n, 11n], __th_2);
  }
}

/**
 * Emit fast bump-pointer allocation (r12/r13) for constant 8B-aligned sizes, supporting
 * batched nursery checks (alloc-batch-total / alloc-batch-member) and cold rt_alloc fallback.
 */
export function xaBeX64EmitAllocConstFast(dstXloc: unknown, n: unknown, ntot: unknown, hdr: unknown, batchMemberP: unknown, saves: unknown, fr: unknown, st: unknown): unknown {
  const dg = xaBeX64OpGprId(dstXloc);
  const rDst = ((dg >= 0n) ? dg : 0n);
  if (al_truthy(batchMemberP)) {
    const __th_1 = st;
    const __th_2 = xaBeX64Emit([1n, rDst, 12n], __th_1);
    const __th_3 = xaBeX64Emit([11n, 12n, n], __th_2);
    const __th_4 = xaBeX64EmitAllocHdr(rDst, hdr, __th_3);
    return xaBeX64StoreGpr(dstXloc, rDst, __th_4);
  } else {
    const lslowR = xaBeX64NewLbl(".Lalslow_", st);
    const lslow = head(lslowR);
    const ldoneR = xaBeX64NewLbl(".Laldon_", tail(lslowR));
    const ldone = head(ldoneR);
    const st0 = tail(ldoneR);
    const st1 = (() => {
      const __th_1 = st0;
      const __th_2 = xaBeX64Emit([14n, 11n, 12n, ntot], __th_1);
      const __th_3 = xaBeX64Emit([22n, 11n, 13n], __th_2);
      const __th_4 = xaBeX64Emit([5n, "a", lslow], __th_3);
      const __th_5 = xaBeX64Emit([1n, rDst, 12n], __th_4);
      return xaBeX64Emit(((ntot === n) ? [1n, 12n, 11n] : [11n, 12n, n]), __th_5);
    })();
    const st2 = (() => {
      const __th_1 = st1;
      const __th_2 = xaBeX64EmitCold([0n, lslow], __th_1);
      const __th_3 = xaBeX64EmitCspSavesCold(saves, fr, __th_2);
      const __th_4 = xaBeX64EmitCold([4n, 7n, ntot], __th_3);
      const __th_5 = xaBeX64EmitCold([9n, "rt_alloc"], __th_4);
      return xaBeX64EmitCspRestoresCold(saves, fr, __th_5);
    })();
    const st3 = ((ntot > n) ? xaBeX64EmitCold([14n, 12n, 0n, n], st2) : st2);
    const st4 = ((rDst === 0n) ? st3 : xaBeX64EmitCold([1n, rDst, 0n], st3));
    const st5 = (() => {
      const __th_1 = st4;
      const __th_2 = xaBeX64EmitCold([7n, ldone], __th_1);
      const __th_3 = xaBeX64Emit([0n, ldone], __th_2);
      return xaBeX64EmitAllocHdr(rDst, hdr, __th_3);
    })();
    return xaBeX64StoreGpr(dstXloc, rDst, st5);
  }
}

/**
 * Lower l.alloc and l.alloc.fill: fast const bump path or dynamic size validation/alignment,
 * cold rt_alloc slow path, fill loop, and conditional old-gen/arena write-barrier recording.
 */
export function xaBeX64EmitAlloc(dstXloc: unknown, args: unknown, attrs: unknown, fillP: unknown, valtbl: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, saves: unknown, st: unknown): unknown {
  const opSz = nth(0n, args);
  const opHdr = nth(1n, args);
  const szImmP = (al_eq(xaAirVOpTag(opSz), sym("imm-i")) ? xaBeX64I32Fits(xaAirVOpArg1(opSz)) : null);
  const immRawSz = (al_truthy(szImmP) ? xaAirVOpArg1(opSz) : 0n);
  const immOob = (al_truthy(szImmP) ? (al_bool((immRawSz < 0n)) || al_bool((immRawSz > 536870912n))) : null);
  const immEffSz = (
    (al_truthy(szImmP) && (!al_truthy(immOob)))
      ? (() => {
        const a = xaBeX64AlignUp(immRawSz, 8n);
        if ((a < 8n)) {
          return 8n;
        } else {
          return a;
        }
      })()
      : 0n
  );
  const constFastP = (
    (!al_truthy(fillP))
      ? (
        al_truthy(szImmP)
          ? (
            al_bool((!al_truthy(immOob))) &&
            (
              al_bool((immRawSz > 0n)) &&
              (al_bool((al_mod(immRawSz, 8n) === 0n)) && al_eq(xaAirVOpTag(opHdr), sym("imm-i")))
            )
          )
          : null
      )
      : null
  );
  if (al_truthy(constFastP)) {
    const batchMemberP = xaBeX64AttrFlagP(attrs, "alloc-batch-member");
    const btH = xaAirVGetAttr(attrs, "alloc-batch-total");
    const ntot = (
      ((!(btH === null)) && numberp(tail(btH)) && (tail(btH) >= immEffSz) && (tail(btH) <= 32768n))
        ? tail(btH)
        : immEffSz
    );
    return xaBeX64EmitAllocConstFast(dstXloc, immEffSz, ntot, xaAirVOpArg1(opHdr), batchMemberP, saves, fr, st);
  } else {
    const opFill = (al_truthy(fillP) ? nth(2n, args) : null);
    const valFillP = (
      al_truthy(fillP)
        ? (() => {
          const ft = xaAirVOpTag(opFill);
          if (al_eq(ft, sym("var"))) {
            const fty = xaAirVOpType(opFill, valtbl);
            return (al_bool((fty === null)) || al_equal(al_str(fty), "val"));
          } else {
            return (
              al_eq(ft, sym("imm-nil")) ||
              (
                al_eq(ft, sym("imm-t")) ||
                (
                  al_eq(ft, sym("imm-sym")) ||
                  (al_eq(ft, sym("imm-str")) || (al_eq(ft, sym("imm-data")) || al_eq(ft, sym("imm-quote"))))
                )
              )
            );
          }
        })()
        : null
    );
    const lslowR = xaBeX64NewLbl(".Lalslow_", st);
    const lslow = head(lslowR);
    const ldoneR = xaBeX64NewLbl(".Laldon_", tail(lslowR));
    const ldone = head(ldoneR);
    const st0 = tail(ldoneR);
    const tmp0 = xaBeX64FrTmp0(fr);
    const tmp1 = xaBeX64FrTmp1(fr);
    const tmp2 = xaBeX64FrTmp2(fr);
    const tmp3 = xaBeX64FrTmp3(fr);
    const fillStageOff = xaBeX64StageSlotOff(fr, 0n);
    const fillSlot = (al_truthy(valFillP) ? fillStageOff : tmp2);
    const st1 = (() => {
      const __th_1 = st0;
      const __th_2 = xaBeX64LoadOpGpr(opSz, 11n, locMap, vmap, fr, null, dataMap, __th_1);
      const __th_3 = xaBeX64Emit([3n, 5n, tmp0, 11n], __th_2);
      const __th_4 = xaBeX64LoadOpGpr(opHdr, 11n, locMap, vmap, fr, null, dataMap, __th_3);
      return xaBeX64Emit([3n, 5n, tmp1, 11n], __th_4);
    })();
    const st2a = (
      al_truthy(fillP)
        ? (() => {
          const __th_1 = st1;
          const __th_2 = xaBeX64LoadOpGpr(opFill, 11n, locMap, vmap, fr, valFillP, dataMap, __th_1);
          return xaBeX64Emit([3n, 5n, fillSlot, 11n], __th_2);
        })()
        : st1
    );
    const st2 = (() => {
      const __th_1 = st2a;
      const __th_2 = xaBeX64Emit([2n, 0n, 5n, tmp0], __th_1);
      return xaBeX64Emit([2n, 1n, 5n, tmp1], __th_2);
    })();
    const st3 = (al_truthy(immOob) ? xaBeX64Emit([7n, lslow], st2) : (al_truthy(szImmP) ? (() => {
      const __th_1 = st2;
      const __th_2 = xaBeX64Emit([4n, 11n, immEffSz], __th_1);
      const __th_3 = xaBeX64Emit([3n, 5n, tmp0, 11n], __th_2);
      return xaBeX64Emit([14n, 11n, 12n, immEffSz], __th_3);
    })() : (() => {
      const lnzR = xaBeX64NewLbl(".Laln0_", st2);
      const lnz = head(lnzR);
      const __th_1 = tail(lnzR);
      const __th_2 = xaBeX64Emit([10n, 0n, 536870912n], __th_1);
      const __th_3 = xaBeX64Emit([5n, "a", lslow], __th_2);
      const __th_4 = xaBeX64Emit([10n, 0n, 0n], __th_3);
      const __th_5 = xaBeX64Emit([5n, "g", lnz], __th_4);
      const __th_6 = xaBeX64Emit([4n, 0n, 8n], __th_5);
      const __th_7 = xaBeX64Emit([0n, lnz], __th_6);
      const __th_8 = xaBeX64Emit([11n, 0n, 7n], __th_7);
      const __th_9 = xaBeX64Emit([31n, 0n, -8n], __th_8);
      const __th_10 = xaBeX64Emit([3n, 5n, tmp0, 0n], __th_9);
      const __th_11 = xaBeX64Emit([1n, 11n, 12n], __th_10);
      return xaBeX64Emit([23n, 11n, 0n], __th_11);
    })()));
    const st4 = (
      al_truthy(immOob)
        ? st3
        : (() => {
          const __th_1 = st3;
          const __th_2 = xaBeX64Emit([22n, 11n, 13n], __th_1);
          const __th_3 = xaBeX64Emit([5n, "a", lslow], __th_2);
          const __th_4 = xaBeX64Emit([1n, 0n, 12n], __th_3);
          const __th_5 = xaBeX64Emit([1n, 12n, 11n], __th_4);
          return xaBeX64Emit([3n, 0n, 0n, 1n], __th_5);
        })()
    );
    const st5 = (() => {
      const __th_1 = st4;
      const __th_2 = xaBeX64EmitCold([0n, lslow], __th_1);
      const __th_3 = xaBeX64EmitCspSavesCold(saves, fr, __th_2);
      const __th_4 = xaBeX64EmitCold([2n, 7n, 5n, tmp0], __th_3);
      const __th_5 = xaBeX64EmitCold([9n, "rt_alloc"], __th_4);
      const __th_6 = xaBeX64EmitCspRestoresCold(saves, fr, __th_5);
      const __th_7 = xaBeX64EmitCold([2n, 1n, 5n, tmp1], __th_6);
      const __th_8 = xaBeX64EmitCold([3n, 0n, 0n, 1n], __th_7);
      return xaBeX64EmitCold([7n, ldone], __th_8);
    })();
    const st6 = xaBeX64Emit([0n, ldone], st5);
    if ((!al_truthy(fillP))) {
      return xaBeX64StoreGpr(dstXloc, 0n, st6);
    } else {
      return xaBeX64EmitAllocFillPost(dstXloc, opHdr, valFillP, tmp0, tmp1, tmp2, tmp3, fillSlot, fillStageOff, st6);
    }
  }
}

/**
 * Fill the freshly-bumped object's body [rax+8 .. rax+size-8] from `fill-slot`, then (when fill is a heap val)
 * emit an rt_rem_slot write-barrier loop so an old-gen or arena-rooted allocation remains sound.
 */
export function xaBeX64EmitAllocFillPost(dstXloc: unknown, opHdr: unknown, valFillP: unknown, tmp0: unknown, tmp1: unknown, tmp2: unknown, tmp3: unknown, fillSlot: unknown, fillStageOff: unknown, st6: unknown): unknown {
  const lloopR = xaBeX64NewLbl(".Lalfill_", st6);
  const lloop = head(lloopR);
  const lfendR = xaBeX64NewLbl(".Lalfdn_", tail(lloopR));
  const lfend = head(lfendR);
  const st7 = (() => {
    const __th_1 = tail(lfendR);
    const __th_2 = xaBeX64Emit([2n, 1n, 5n, tmp0], __th_1);
    const __th_3 = xaBeX64Emit([2n, 2n, 5n, fillSlot], __th_2);
    const __th_4 = xaBeX64Emit([14n, 8n, 0n, 8n], __th_3);
    const __th_5 = xaBeX64Emit([1n, 9n, 0n], __th_4);
    const __th_6 = xaBeX64Emit([23n, 9n, 1n], __th_5);
    const __th_7 = xaBeX64Emit([0n, lloop], __th_6);
    const __th_8 = xaBeX64Emit([22n, 8n, 9n], __th_7);
    const __th_9 = xaBeX64Emit([5n, "ae", lfend], __th_8);
    const __th_10 = xaBeX64Emit([3n, 8n, 0n, 2n], __th_9);
    const __th_11 = xaBeX64Emit([11n, 8n, 8n], __th_10);
    const __th_12 = xaBeX64Emit([7n, lloop], __th_11);
    return xaBeX64Emit([0n, lfend], __th_12);
  })();
  if (((!al_truthy(valFillP)) ||
    (al_eq(xaAirVOpTag(opHdr), sym("imm-i")) &&
      (!(al_truthy(xaAirVHdrKindHasValP(al_mod(xaAirVOpArg1(opHdr), 256n)))))))) {
    return xaBeX64StoreGpr(dstXloc, 0n, st7);
  } else {
    return xaBeX64EmitAllocFillWb(dstXloc, opHdr, tmp1, tmp2, tmp3, fillStageOff, st7);
  }
}

/**
 * When the fill value is a heap val and the allocation is old-gen (rt_alloc_large) or arena-rooted,
 * walk the filled slots emitting rt_rem_slot write barriers to keep remembered sets sound.
 */
export function xaBeX64EmitAllocFillWb(dstXloc: unknown, opHdr: unknown, tmp1: unknown, tmp2: unknown, tmp3: unknown, fillStageOff: unknown, st7: unknown): unknown {
  const lwbR = xaBeX64NewLbl(".Lalwb_", st7);
  const lwb = head(lwbR);
  const lwbnR = xaBeX64NewLbl(".Lalwbn_", tail(lwbR));
  const lwbn = head(lwbnR);
  const lwbdnR = xaBeX64NewLbl(".Lalwbdn_", tail(lwbnR));
  const lwbdn = head(lwbdnR);
  const lskipR = xaBeX64NewLbl(".Lalwbsk_", tail(lwbdnR));
  const lskip = head(lskipR);
  const wbStart = (
    (al_eq(xaAirVOpTag(opHdr), sym("imm-i")) && (al_mod(xaAirVOpArg1(opHdr), 256n) === 104n))
      ? 16n
      : 8n
  );
  const st8 = (() => {
    const __th_1 = tail(lskipR);
    const __th_2 = xaBeX64Emit([1n, 11n, 2n], __th_1);
    const __th_3 = xaBeX64Emit([31n, 11n, 7n], __th_2);
    const __th_4 = xaBeX64Emit([5n, "e", lskip], __th_3);
    const __th_5 = xaBeX64Emit([10n, 11n, 7n], __th_4);
    const __th_6 = xaBeX64Emit([5n, "e", lskip], __th_5);
    const __th_7 = xaBeX64Emit([70n, 8n, 16n], __th_6);
    const __th_8 = xaBeX64Emit([1n, 11n, 0n], __th_7);
    const __th_9 = xaBeX64Emit([24n, 11n, 8n], __th_8);
    const __th_10 = xaBeX64Emit([70n, 8n, 32n], __th_9);
    const __th_11 = xaBeX64Emit([22n, 11n, 8n], __th_10);
    const __th_12 = xaBeX64Emit([5n, "ae", lwb], __th_11);
    const __th_13 = xaBeX64Emit([70n, 11n, 65496n], __th_12);
    const __th_14 = xaBeX64Emit([28n, 11n, 11n], __th_13);
    const __th_15 = xaBeX64Emit([5n, "ne", lwb], __th_14);
    const __th_16 = xaBeX64Emit([7n, lskip], __th_15);
    const __th_17 = xaBeX64Emit([0n, lwb], __th_16);
    const __th_18 = xaBeX64Emit([3n, 5n, tmp1, 0n], __th_17);
    const __th_19 = xaBeX64Emit([14n, 8n, 0n, wbStart], __th_18);
    const __th_20 = xaBeX64Emit([3n, 5n, tmp2, 8n], __th_19);
    const __th_21 = xaBeX64Emit([3n, 5n, tmp3, 9n], __th_20);
    const __th_22 = xaBeX64Emit([0n, lwbn], __th_21);
    const __th_23 = xaBeX64Emit([2n, 8n, 5n, tmp2], __th_22);
    const __th_24 = xaBeX64Emit([2n, 9n, 5n, tmp3], __th_23);
    const __th_25 = xaBeX64Emit([22n, 8n, 9n], __th_24);
    const __th_26 = xaBeX64Emit([5n, "ae", lwbdn], __th_25);
    const __th_27 = xaBeX64Emit([1n, 7n, 8n], __th_26);
    const __th_28 = xaBeX64Emit([2n, 6n, 5n, fillStageOff], __th_27);
    const __th_29 = xaBeX64Emit([9n, "rt_rem_slot"], __th_28);
    const __th_30 = xaBeX64Emit([2n, 8n, 5n, tmp2], __th_29);
    const __th_31 = xaBeX64Emit([11n, 8n, 8n], __th_30);
    const __th_32 = xaBeX64Emit([3n, 5n, tmp2, 8n], __th_31);
    const __th_33 = xaBeX64Emit([7n, lwbn], __th_32);
    const __th_34 = xaBeX64Emit([0n, lwbdn], __th_33);
    const __th_35 = xaBeX64Emit([2n, 0n, 5n, tmp1], __th_34);
    const __th_36 = xaBeX64Emit([0n, lskip], __th_35);
    const __th_37 = xaBeX64Emit([4n, 11n, 7n], __th_36);
    return xaBeX64Emit([3n, 5n, fillStageOff, 11n], __th_37);
  })();
  return xaBeX64StoreGpr(dstXloc, 0n, st8);
}

/** Populate a newly allocated closure's captured environment slots via rt_rem_slot write barriers. */
export function xaBeX64EmitFillCloEnv(envs: unknown, idx: unknown, fr: unknown, st: unknown): unknown {
  if ((envs === null)) {
    return st;
  } else {
    const cloOff = xaBeX64StageSlotOff(fr, 0n);
    const envOff = xaBeX64StageSlotOff(fr, al_wrap((idx + 1n)));
    const slotOff = al_wrap((36n + al_wrap((8n * idx))));
    return xaBeX64EmitFillCloEnv(tail(envs), al_wrap((idx + 1n)), fr, (() => {
      const __th_1 = st;
      const __th_2 = xaBeX64Emit([2n, 7n, 5n, cloOff], __th_1);
      const __th_3 = xaBeX64Emit([14n, 7n, 7n, slotOff], __th_2);
      const __th_4 = xaBeX64Emit([2n, 6n, 5n, envOff], __th_3);
      return xaBeX64Emit([9n, "rt_rem_slot"], __th_4);
    })());
  }
}

/** Store argument operands sequentially into GC-rooted staging slots before a safepoint call. */
export function xaBeX64StageArgsLoop(args: unknown, idx: unknown, baseSlot: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  if ((args === null)) {
    return st;
  } else {
    const off = xaBeX64GcSlotOff(al_wrap((baseSlot + idx)));
    return xaBeX64StageArgsLoop(tail(args), al_wrap((idx + 1n)), baseSlot, locMap, vmap, fr, dataMap, xaBeX64MoveOpToXloc(cons(sym("mem"), off), head(args), locMap, vmap, fr, null, dataMap, st));
  }
}

/** Stage arguments `a0..a{k-1}` in reverse GC-slot order so [argv_ptr + 8*j] is ascending! */
export function xaBeX64StageArgvLoop(args: unknown, j: unknown, argc: unknown, fr: unknown, locMap: unknown, vmap: unknown, dataMap: unknown, st: unknown): unknown {
  if ((args === null)) {
    return st;
  } else {
    const off = xaBeX64GcSlotOff(al_wrap((xaBeX64FrStageStart(fr) + al_wrap((al_wrap((argc - 1n)) - j)))));
    return xaBeX64StageArgvLoop(tail(args), al_wrap((j + 1n)), argc, fr, locMap, vmap, dataMap, xaBeX64MoveOpToXloc(cons(sym("mem"), off), head(args), locMap, vmap, fr, null, dataMap, st));
  }
}

/** Overwrite used GC staging slots with tagged nil (7) after a call so dead pointers are not retained. */
export function xaBeX64ScrubStageSlots(cnt: unknown, fr: unknown, st: unknown): unknown {
  if ((cnt <= 0n)) {
    return st;
  } else if ((cnt === 1n)) {
    return xaBeX64Emit([142n, 5n, xaBeX64StageSlotOff(fr, 0n), 7n], st);
  } else {
    const st1 = xaBeX64Emit([4n, 11n, 7n], st);
    return xaBeX64ScrubStageSlotsLoop(0n, cnt, fr, st1);
  }
}

/** Tail-recursive loop storing tagged nil (r11=7) into each staged GC slot. */
export function xaBeX64ScrubStageSlotsLoop(idx: unknown, cnt: unknown, fr: unknown, st: unknown): unknown {
  if ((idx >= cnt)) {
    return st;
  } else {
    const off = xaBeX64StageSlotOff(fr, idx);
    return xaBeX64ScrubStageSlotsLoop(al_wrap((idx + 1n)), cnt, fr, xaBeX64Emit([3n, 5n, off, 11n], st));
  }
}

/**
 * Lower h.clo.new: load static closure pointer (tag 4) when 0 captures, else stage captures,
 * allocate via rt_alloc_clo, fill env slots with write barriers, and scrub staging slots.
 */
export function xaBeX64EmitCloNew(dstXloc: unknown, args: unknown, fnLblMap: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const fname = xaAirVCalleeName(args);
  const envs = tail(args);
  const nenv = xaListLen(envs);
  if ((nenv === 0n)) {
    const clbl = xaBeX64CloLbl(fname, fnLblMap);
    if ((clbl === null)) {
      throw new Error(("Unknown builtin closure: " + fname));
    } else {
      const rD = ((xaBeX64OpGprId(dstXloc) >= 0n) ? xaBeX64OpGprId(dstXloc) : 11n);
      const __th_1 = st;
      const __th_2 = xaBeX64Emit([15n, rD, clbl], __th_1);
      const __th_3 = xaBeX64Emit([11n, rD, 4n], __th_2);
      return xaBeX64StoreGpr(dstXloc, rD, __th_3);
    }
  } else {
    const flbl = xaBeX64FnLbl(fname, fnLblMap);
    const fh = ((fnLblMap === null) ? null : (fnLblMap.get(fname) ?? null));
    const arity = ((fh === null) ? 0n : nth(2n, fh));
    const cloOff = xaBeX64StageSlotOff(fr, 0n);
    const st1 = xaBeX64StageArgsLoop(envs, 1n, xaBeX64FrStageStart(fr), locMap, vmap, fr, dataMap, st);
    const __th_1 = (() => {
      const __th_1 = st1;
      const __th_2 = xaBeX64Emit([15n, 7n, flbl], __th_1);
      const __th_3 = xaBeX64Emit([4n, 6n, arity], __th_2);
      const __th_4 = xaBeX64Emit([4n, 2n, nenv], __th_3);
      const __th_5 = xaBeX64Emit([4n, 1n, 7n], __th_4);
      const __th_6 = xaBeX64Emit([9n, "rt_alloc_clo"], __th_5);
      return xaBeX64Emit([3n, 5n, cloOff, 0n], __th_6);
    })();
    const __th_2 = xaBeX64EmitFillCloEnv(envs, 0n, fr, __th_1);
    const __th_3 = xaBeX64LoadGpr(cons(sym("mem"), cloOff), 0n, __th_2);
    const __th_4 = xaBeX64ScrubStageSlots(al_wrap((1n + nenv)), fr, __th_3);
    return xaBeX64StoreGpr(dstXloc, 0n, __th_4);
  }
}

/** Direct fixed-arg call setup (a0..a5 -> rdi..r9, xmm0..xmm7, overflow -> gs:[512..]) */
export function xaBeX64SplitCallArgs(args: unknown, gidx: unknown, fidx: unknown, eidx: unknown, vmap: unknown, valtbl: unknown, locMap: unknown, regPairs: unknown, immRegs: unknown, extras: unknown): unknown {
  if ((args === null)) {
    if ((eidx > 1024n)) {
      throw new Error(("x64 call extra-args overflow: max 1024 qwords, got " + al_str(eidx)));
    } else {
      return [reverse(regPairs), reverse(immRegs), reverse(extras), eidx];
    }
  } else {
    const op = head(args);
    const tag = xaAirVOpTag(op);
    const oty = xaAirVOpType(op, valtbl);
    const rk = xaAirRaRepKind(xaAirRaNormRep(((oty === null) ? "val" : oty)));
    const fpOrSimd = (al_eq(rk, sym("fp")) || al_eq(rk, sym("simd")));
    const simdP = al_eq(rk, sym("simd"));
    const targs = ["rdi", "rsi", "rdx", "rcx", "r8", "r9"];
    const tfp = ["xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5", "xmm6", "xmm7"];
    if (al_truthy(fpOrSimd)) {
      if (al_truthy(xaAirIntFpArgRegP(null, fidx))) {
        const dstReg = nth(fidx, tfp);
        if (al_eq(tag, sym("var"))) {
          const loc0 = (locMap.get(xaAirRaVmapGet(vmap, xaAirVOpArg1(op))) ?? null);
          const loc = (
            (al_truthy(simdP) && al_truthy(xaAirRaRawSlotP(loc0)))
              ? [sym("simd-slot"), nth(1n, loc0)]
              : loc0
          );
          return xaBeX64SplitCallArgs(tail(args), gidx, al_wrap((fidx + 1n)), eidx, vmap, valtbl, locMap, cons(cons(dstReg, loc), regPairs), immRegs, extras);
        } else {
          return xaBeX64SplitCallArgs(tail(args), gidx, al_wrap((fidx + 1n)), eidx, vmap, valtbl, locMap, regPairs, cons(cons(dstReg, op), immRegs), extras);
        }
      } else if ((!(al_truthy(xaBeX64ExtraArgSlotOkP(eidx, rk))))) {
        throw new Error(("x64 call extra-args overflow at slot " + al_str(eidx)));
      } else {
        return xaBeX64SplitCallArgs(tail(args), gidx, al_wrap((fidx + 1n)), al_wrap((eidx + (al_truthy(simdP) ? 2n : 1n))), vmap, valtbl, locMap, regPairs, immRegs, cons([eidx, rk, op], extras));
      }
    } else if ((gidx < 6n)) {
      const dstReg = nth(gidx, targs);
      if (al_eq(tag, sym("var"))) {
        const loc = (locMap.get(xaAirRaVmapGet(vmap, xaAirVOpArg1(op))) ?? null);
        return xaBeX64SplitCallArgs(tail(args), al_wrap((gidx + 1n)), fidx, eidx, vmap, valtbl, locMap, cons(cons(dstReg, loc), regPairs), immRegs, extras);
      } else {
        return xaBeX64SplitCallArgs(tail(args), al_wrap((gidx + 1n)), fidx, eidx, vmap, valtbl, locMap, regPairs, cons(cons(dstReg, op), immRegs), extras);
      }
    } else {
      if ((!(al_truthy(xaBeX64ExtraArgSlotOkP(eidx, sym("gpr")))))) {
        throw new Error(("x64 call extra-args overflow at slot " + al_str(eidx)));
      } else {
        return xaBeX64SplitCallArgs(tail(args), al_wrap((gidx + 1n)), fidx, al_wrap((eidx + 1n)), vmap, valtbl, locMap, regPairs, immRegs, cons([eidx, sym("gpr"), op], extras));
      }
    }
  }
}

/** Spill >6 GPR / >8 XMM call arguments into gs:[512..] and publish the qword count in gs:[200]. */
export function xaBeX64StoreExtraCallArgs(extras: unknown, nQwords: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  if ((extras === null)) {
    return st;
  } else {
    const __th_1 = st;
    const __th_2 = xaBeX64StoreExtraCallArgsLoop(extras, 0n, 0n, locMap, vmap, fr, dataMap, __th_1);
    return xaBeX64Emit([150n, 200n, nQwords], __th_2);
  }
}

/** Store each overflow call argument into its gs:[512 + 8*idx] slot without clobbering saved t0. */
export function xaBeX64StoreExtraCallArgsLoop(extras: unknown, t0: unknown, tmp0: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  if ((extras === null)) {
    return st;
  } else {
    const it = head(extras);
    const eidx = nth(0n, it);
    const rk = nth(1n, it);
    const _chk = (
      al_truthy(xaBeX64ExtraArgSlotOkP(eidx, rk))
        ? null
        : (() => { throw new Error(("x64 call extra-args overflow at slot " + al_str(eidx))); })()
    );
    const op = nth(2n, it);
    const off = al_wrap((512n + al_wrap((8n * eidx))));
    const st1 = (al_eq(rk, sym("simd")) ? (() => {
      const tx = xaBeX64PickXmmTemp(fr, null);
      const tmp1 = xaBeX64FrTmp1(fr);
      const __th_1 = st;
      const __th_2 = xaBeX64Emit([98n, 5n, tmp1, tx], __th_1);
      const __th_3 = xaBeX64LoadOpXmm(op, tx, locMap, vmap, fr, dataMap, __th_2);
      const __th_4 = xaBeX64Emit([70n, 11n, 0n], __th_3);
      const __th_5 = xaBeX64Emit([98n, 11n, off, tx], __th_4);
      return xaBeX64Emit([97n, tx, 5n, tmp1], __th_5);
    })() : (al_eq(rk, sym("fp")) ? (() => {
      const vVarP = al_eq(xaAirVOpTag(op), sym("var"));
      const vxloc = (al_truthy(vVarP) ? xaBeX64VregLoc(xaAirVOpArg1(op), locMap, vmap, fr) : null);
      const vx = (al_truthy(vVarP) ? xaBeX64OpXmmId(vxloc) : -1n);
      if ((vx >= 0n)) {
        const __th_1 = st;
        const __th_2 = xaBeX64Emit([80n, 11n, vx], __th_1);
        return xaBeX64Emit([71n, off, 11n], __th_2);
      } else {
        const __th_1 = st;
        const __th_2 = xaBeX64LoadOpGpr(op, 11n, locMap, vmap, fr, null, dataMap, __th_1);
        return xaBeX64Emit([71n, off, 11n], __th_2);
      }
    })() : (() => {
      const vVarP = al_eq(xaAirVOpTag(op), sym("var"));
      const vg = (al_truthy(vVarP) ? xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(op), locMap, vmap, fr)) : -1n);
      if ((vg >= 0n)) {
        return xaBeX64Emit([71n, off, vg], st);
      } else {
        const imm32 = xaBeX64ConstI32IfOk(op, null, dataMap);
        if ((!(imm32 === null))) {
          return xaBeX64Emit([150n, off, imm32], st);
        } else {
          const __th_1 = st;
          const __th_2 = xaBeX64LoadOpGpr(op, 11n, locMap, vmap, fr, null, dataMap, __th_1);
          return xaBeX64Emit([71n, off, 11n], __th_2);
        }
      }
    })()));
    return xaBeX64StoreExtraCallArgsLoop(tail(extras), t0, tmp0, locMap, vmap, fr, dataMap, st1);
  }
}

/** Materialize immediate GPR and XMM call arguments after register-to-register parcopies complete. */
export function xaBeX64LoadImmCallArgs(immRegs: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  if ((immRegs === null)) {
    return st;
  } else {
    const it = head(immRegs);
    const rname = head(it);
    const op = tail(it);
    const gid = xaBeX64GprId(rname);
    if ((gid >= 0n)) {
      return xaBeX64LoadImmCallArgs(tail(immRegs), locMap, vmap, fr, dataMap, xaBeX64LoadConstReg(op, gid, null, dataMap, st));
    } else {
      const xid = xaBeX64XmmId(rname);
      return xaBeX64LoadImmCallArgs(tail(immRegs), locMap, vmap, fr, dataMap, xaBeX64LoadOpXmm(op, xid, locMap, vmap, fr, dataMap, st));
    }
  }
}

/**
 * Set up all arguments for a fixed-arity direct call: overflow args to gs:[512..],
 * cycle-free register parcopy into rdi..r9 / xmm0..xmm7, then immediate loads.
 */
export function xaBeX64EmitFixedArgsSetup(args: unknown, extraPairs: unknown, valtbl: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const sp = xaBeX64SplitCallArgs(args, 0n, 0n, 0n, vmap, valtbl, locMap, null, null, null);
  const regPairs = xaAppendFast(nth(0n, sp), extraPairs);
  const immRegs = nth(1n, sp);
  const extras = nth(2n, sp);
  const nQwords = nth(3n, sp);
  const st1 = xaBeX64StoreExtraCallArgs(extras, nQwords, locMap, vmap, fr, dataMap, st);
  const movs = ((regPairs === null) ? null : xaBeX64ResolveParcopyFr(regPairs, fr));
  if ((pairp(movs) && al_eq(head(movs), sym("err")))) {
    throw new Error(("Call parcopy error: " + nth(1n, movs)));
  } else {
    const __th_1 = st1;
    const __th_2 = xaBeX64EmitParcopyMovs(movs, fr, __th_1);
    return xaBeX64LoadImmCallArgs(immRegs, locMap, vmap, fr, dataMap, __th_2);
  }
}

/**
 * Receive 1 or multiple return values into dsts
 * Map multi-value return index 0..3 to its x86-64 return GPR (rax, rdx, rcx, r8).
 */
export function xaBeX64MvRegForIdx(i: unknown): unknown {
  switch (i) {
    case 0n:
    {
      return "rax";
    }
    case 1n:
    {
      return "rdx";
    }
    case 2n:
    {
      return "rcx";
    }
    case 3n:
    {
      return "r8";
    }
    default:
    {
      return null;
    }
  }
}

/** Fill live excess multi-value destination slots with tagged nil when a callee returned a single value. */
export function xaBeX64EmitRecvFillNilXlocs(xlocs: unknown, lives: unknown, st: unknown): unknown {
  if (((xlocs === null) || (lives === null))) {
    return st;
  } else {
    return xaBeX64EmitRecvFillNilXlocs(tail(xlocs), tail(lives), (
      al_truthy(head(lives))
        ? xaBeX64StoreConstXloc(head(xlocs), [sym("imm-nil")], null, null, st)
        : st
    ));
  }
}

/** Build parallel-copy pairs moving secondary return values (rdx, rcx, r8) into live destinations. */
export function xaBeX64MvBuildParcopy123(rawLocs: unknown, lives: unknown, idx: unknown, acc: unknown): unknown {
  if (((rawLocs === null) || (lives === null) || (idx >= 4n))) {
    return reverse(acc);
  } else if (al_truthy(head(lives))) {
    return xaBeX64MvBuildParcopy123(tail(rawLocs), tail(lives), al_wrap((idx + 1n)), cons(cons(head(rawLocs), xaBeX64MvRegForIdx(idx)), acc));
  } else {
    return xaBeX64MvBuildParcopy123(tail(rawLocs), tail(lives), al_wrap((idx + 1n)), acc);
  }
}

/** Bounds-check multi-value return index >=4 against the 4-qword thread-context mv-roots area (TC 232..263). */
export function xaBeX64MvOffOkP(idx: unknown): unknown {
  return al_bool((al_wrap((232n + al_wrap((8n * al_wrap((idx - 4n)))))) < 264n));
}

/** Verify FP/SIMD return count fits within the 8 XMM return registers (xmm0..xmm7). */
export function xaBeX64FpRetCountOkP(n: unknown): unknown {
  return al_bool((n <= 8n));
}

/** Receive multi-value return slots 4..7 from gs:[232..256], clamping missing values to nil via mv-count. */
export function xaBeX64EmitRecvMvExtra4plus(xlocs: unknown, lives: unknown, idx: unknown, fr: unknown, st: unknown): unknown {
  if (((xlocs === null) || (lives === null))) {
    return st;
  } else if ((!al_truthy(xaBeX64MvOffOkP(idx)))) {
    throw new Error(("x64 MV recv overflow: mv-roots max 4 qwords (TC 232..263), got idx " + al_str(idx)));
  } else if ((!al_truthy(head(lives)))) {
    return xaBeX64EmitRecvMvExtra4plus(tail(xlocs), tail(lives), al_wrap((idx + 1n)), fr, st);
  } else {
    const xloc = head(xlocs);
    const tmp1 = xaBeX64FrTmp1(fr);
    const gsOff = al_wrap((232n + al_wrap((8n * al_wrap((idx - 4n))))));
    const lnilR = xaBeX64NewLbl(".Lmv4n_", st);
    const lnil = head(lnilR);
    const ldoneR = xaBeX64NewLbl(".Lmv4d_", tail(lnilR));
    const ldone = head(ldoneR);
    const st1 = (() => {
      const __th_1 = tail(ldoneR);
      const __th_2 = xaBeX64Emit([2n, 11n, 5n, tmp1], __th_1);
      const __th_3 = xaBeX64Emit([10n, 11n, idx], __th_2);
      return xaBeX64Emit([5n, "le", lnil], __th_3);
    })();
    const st2 = (
      al_eq(head(xloc), sym("gpr"))
        ? xaBeX64Emit([70n, tail(xloc), gsOff], st1)
        : (() => {
          const __th_1 = st1;
          const __th_2 = xaBeX64Emit([70n, 11n, gsOff], __th_1);
          return xaBeX64StoreGpr(xloc, 11n, __th_2);
        })()
    );
    const st3 = (() => {
      const __th_1 = st2;
      const __th_2 = xaBeX64Emit([7n, ldone], __th_1);
      const __th_3 = xaBeX64Emit([0n, lnil], __th_2);
      const __th_4 = xaBeX64StoreConstXloc(xloc, [sym("imm-nil")], null, null, __th_3);
      return xaBeX64Emit([0n, ldone], __th_4);
    })();
    return xaBeX64EmitRecvMvExtra4plus(tail(xlocs), tail(lives), al_wrap((idx + 1n)), fr, st3);
  }
}

/** Advance past the first n elements of a list (used to slice return destinations 4+). */
export function xaBeX64DropFirstN(xs: unknown, n: unknown): unknown {
  if (((xs === null) || (n <= 0n))) {
    return xs;
  } else {
    return xaBeX64DropFirstN(tail(xs), al_wrap((n - 1n)));
  }
}

/**
 * Cycle-free multi-value GPR receiver (shared by call return & catch handler entry!):
 * Expects raw RA locations (`ra-locs`), resolved x64 locations (`xlocs`), and `live-flags` (len >= 2).
 */
export function xaBeX64EmitMvGprRecvCore(raLocs: unknown, xlocs: unknown, liveFlags: unknown, fr: unknown, skipClearMarkerP: unknown, st: unknown): unknown {
  const n = xaListLen(xlocs);
  const lsngR = xaBeX64NewLbl(".Lmvsng_", st);
  const lsng = head(lsngR);
  const ldoneR = xaBeX64NewLbl(".Lmvdon_", tail(lsngR));
  const ldone = head(ldoneR);
  const xloc0 = head(xlocs);
  const live0 = head(liveFlags);
  const tmp0 = xaBeX64FrTmp0(fr);
  const tmp1 = xaBeX64FrTmp1(fr);
  const pairs123 = xaBeX64MvBuildParcopy123(tail(raLocs), tail(liveFlags), 1n, null);
  const movs123 = ((pairs123 === null) ? null : xaAirRaResolveParcopy(pairs123, "r11"));
  const st0 = tail(ldoneR);
  const st1 = (() => {
    const __th_1 = st0;
    const __th_2 = xaBeX64Emit([70n, 11n, 224n], __th_1);
    const __th_3 = xaBeX64Emit([22n, 11n, 4n], __th_2);
    const __th_4 = xaBeX64Emit([5n, "ne", lsng], __th_3);
    const __th_5 = xaBeX64Emit([3n, 5n, tmp0, 0n], __th_4);
    const __th_6 = xaBeX64Emit([70n, 11n, 216n], __th_5);
    const __th_7 = xaBeX64Emit([3n, 5n, tmp1, 11n], __th_6);
    const __th_8 = xaBeX64Emit([4n, 0n, 7n], __th_7);
    const __th_9 = xaBeX64Emit([10n, 11n, 1n], __th_8);
    return xaBeX64Emit([76n, "le", 2n, 0n], __th_9);
  })();
  const st2 = (
    (n >= 3n)
      ? (() => {
        const __th_1 = st1;
        const __th_2 = xaBeX64Emit([10n, 11n, 2n], __th_1);
        return xaBeX64Emit([76n, "le", 1n, 0n], __th_2);
      })()
      : st1
  );
  const st3 = (
    (n >= 4n)
      ? (() => {
        const __th_1 = st2;
        const __th_2 = xaBeX64Emit([10n, 11n, 3n], __th_1);
        return xaBeX64Emit([76n, "le", 8n, 0n], __th_2);
      })()
      : st2
  );
  const st4 = (
    (pairp(movs123) && al_eq(head(movs123), sym("err")))
      ? (() => { throw new Error(("MV recv parcopy error: " + nth(1n, movs123))); })()
      : xaBeX64EmitParcopyMovs(movs123, fr, st3)
  );
  const rest4 = xaBeX64DropFirstN(xlocs, 4n);
  const rest4L = xaBeX64DropFirstN(liveFlags, 4n);
  const st4b = xaBeX64EmitRecvMvExtra4plus(rest4, rest4L, 4n, fr, st4);
  const st4c = (
    al_truthy(live0)
      ? (() => {
        const __th_1 = st4b;
        const __th_2 = xaBeX64Emit([2n, 11n, 5n, tmp0], __th_1);
        return xaBeX64StoreGpr(xloc0, 11n, __th_2);
      })()
      : st4b
  );
  const st4d = (() => {
    const __th_1 = st4c;
    const __th_2 = xaBeX64Emit([7n, ldone], __th_1);
    return xaBeX64Emit([0n, lsng], __th_2);
  })();
  const st4e = (al_truthy(live0) ? xaBeX64StoreGpr(xloc0, 0n, st4d) : st4d);
  const st5 = (() => {
    const __th_1 = st4e;
    const __th_2 = xaBeX64EmitRecvFillNilXlocs(tail(xlocs), tail(liveFlags), __th_1);
    return xaBeX64Emit([0n, ldone], __th_2);
  })();
  if (al_truthy(skipClearMarkerP)) {
    return st5;
  } else {
    const __th_1 = st5;
    const __th_2 = xaBeX64Emit([4n, 11n, 0n], __th_1);
    return xaBeX64Emit([71n, 224n, 11n], __th_2);
  }
}

/** Check whether a named AIR vreg has a live RA interval (used to skip storing dead results). */
export function xaBeX64VnameLiveP(vname: unknown, vmap: unknown, liveM: unknown): unknown {
  const vid = xaAirRaVmapGet(vmap, vname);
  return ((!(vid === null)) ? xaBeX64LiveVidP(liveM, vid) : null);
}

/** Partition call return destinations into GPR return lanes and xmm0..xmm7 FP/SIMD parcopy pairs. */
export function xaBeX64SplitRecvDsts(dsts: unknown, locMap: unknown, vmap: unknown, fr: unknown, fidx: unknown, gprRa: unknown, gprXl: unknown, gprLive: unknown, fpPairs: unknown): unknown {
  if ((dsts === null)) {
    return [reverse(gprRa), reverse(gprXl), reverse(gprLive), reverse(fpPairs)];
  } else {
    const d = head(dsts);
    const dname = xaAirVDstName(d);
    const dty = xaAirVDstType(d);
    const rk = xaAirRaRepKind(xaAirRaNormRep(dty));
    const fpOrSimd = (al_eq(rk, sym("fp")) || al_eq(rk, sym("simd")));
    const vid = xaAirRaVmapGet(vmap, dname);
    const liveP = xaBeX64LiveVidP(xaBeX64FrLiveM(fr), vid);
    const loc0 = (locMap.get(vid) ?? null);
    const loc = (
      (al_eq(rk, sym("simd")) && al_truthy(xaAirRaRawSlotP(loc0)))
        ? [sym("simd-slot"), nth(1n, loc0)]
        : loc0
    );
    const tfp = ["xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5", "xmm6", "xmm7"];
    if (al_truthy(fpOrSimd)) {
      if ((!(al_truthy(xaBeX64FpRetCountOkP(al_wrap((fidx + 1n))))))) {
        throw new Error(("x64 recv FP overflow: max 8 FP/SIMD return regs, got idx " + al_str(fidx)));
      } else {
        const np = (al_truthy(liveP) ? cons(cons(loc, nth(fidx, tfp)), fpPairs) : fpPairs);
        return xaBeX64SplitRecvDsts(tail(dsts), locMap, vmap, fr, al_wrap((fidx + 1n)), gprRa, gprXl, gprLive, np);
      }
    } else {
      return xaBeX64SplitRecvDsts(tail(dsts), locMap, vmap, fr, fidx, cons(loc, gprRa), cons(xaBeX64ResolveLoc(loc, fr), gprXl), cons(liveP, gprLive), fpPairs);
    }
  }
}

/** Lower single- or multi-value call return reception across both XMM and GPR/TC return lanes. */
export function xaBeX64EmitRecvResults(dsts: unknown, locMap: unknown, vmap: unknown, fr: unknown, st: unknown): unknown {
  if ((dsts === null)) {
    return st;
  } else {
    const sp = xaBeX64SplitRecvDsts(dsts, locMap, vmap, fr, 0n, null, null, null, null);
    const gprRa = nth(0n, sp);
    const gprXl = nth(1n, sp);
    const gprLive = nth(2n, sp);
    const fpPairs = nth(3n, sp);
    const fpMovs = ((fpPairs === null) ? null : xaBeX64ResolveParcopyFr(fpPairs, fr));
    const st1 = (
      (pairp(fpMovs) && al_eq(head(fpMovs), sym("err")))
        ? (() => { throw new Error(("Recv FP parcopy error: " + nth(1n, fpMovs))); })()
        : xaBeX64EmitParcopyMovs(fpMovs, fr, st)
    );
    const ng = xaListLen(gprXl);
    if ((ng === 0n)) {
      return st1;
    } else if ((ng === 1n)) {
      if (al_truthy(head(gprLive))) {
        return xaBeX64StoreGpr(head(gprXl), 0n, st1);
      } else {
        return st1;
      }
    } else {
      return xaBeX64EmitMvGprRecvCore(gprRa, gprXl, gprLive, fr, null, st1);
    }
  }
}

/** True when no destination in `dsts` has a use (operand of any instruction, terminator or edge copy). */
export function xaBeX64DstsUnusedP(dsts: unknown, useCntM: unknown): unknown {
  if ((dsts === null)) {
    return true;
  } else if ((!(xaBeX64UseCnt(useCntM, xaAirVDstName(head(dsts))) === null))) {
    return null;
  } else {
    return xaBeX64DstsUnusedP(tail(dsts), useCntM);
  }
}

/**
 * Destinations a call must receive: a multi-result call whose results after the first are never used receives only
 * its first result (no MV-marker pre-clear, check or nil fill); `xa-be-x64-mv-post-clear` then clears the marker.
 */
export function xaBeX64MvLiveDsts(dsts: unknown, useCntM: unknown): unknown {
  if ((pairp(dsts) && pairp(tail(dsts)) && al_truthy(xaBeX64DstsUnusedP(tail(dsts), useCntM)))) {
    return [head(dsts)];
  } else {
    return dsts;
  }
}

/**
 * After a call whose unused extra results were dropped, clear gs:[224] so no MV marker the callee published
 * outlives the call site (the same final marker state as the full MV receive sequence).
 */
export function xaBeX64MvPostClear(dsts: unknown, rdsts: unknown, st: unknown): unknown {
  if ((xaListLen(dsts) > xaListLen(rdsts))) {
    return xaBeX64Emit([150n, 224n, 0n], st);
  } else {
    return st;
  }
}

/**
 * Receive an `mv-exact` call's results (xa-air-l-exact-mv-loop): rax/rdx/rcx/r8 by one parallel copy, 4..7 from
 * gs:[232..256], no marker/count check or nil fill; then clear the marker as after any MV receive.
 */
export function xaBeX64EmitRecvExact(dsts: unknown, locMap: unknown, vmap: unknown, fr: unknown, st: unknown): unknown {
  const sp = xaBeX64SplitRecvDsts(dsts, locMap, vmap, fr, 0n, null, null, null, null);
  const gprRa = nth(0n, sp);
  const gprXl = nth(1n, sp);
  const gprLive = nth(2n, sp);
  const fpPairs = nth(3n, sp);
  const fpMovs = ((fpPairs === null) ? null : xaBeX64ResolveParcopyFr(fpPairs, fr));
  const st1 = (
    (pairp(fpMovs) && al_eq(head(fpMovs), sym("err")))
      ? (() => { throw new Error(("Recv FP parcopy error: " + nth(1n, fpMovs))); })()
      : xaBeX64EmitParcopyMovs(fpMovs, fr, st)
  );
  const pairs = xaBeX64MvBuildParcopy123(gprRa, gprLive, 0n, null);
  const movs = ((pairs === null) ? null : xaAirRaResolveParcopy(pairs, "r11"));
  const __th_1 = (
    (pairp(movs) && al_eq(head(movs), sym("err")))
      ? (() => { throw new Error(("MV exact recv parcopy error: " + nth(1n, movs))); })()
      : xaBeX64EmitParcopyMovs(movs, fr, st1)
  );
  const __th_2 = xaBeX64EmitRecvExact4plus(xaBeX64DropFirstN(gprXl, 4n), xaBeX64DropFirstN(gprLive, 4n), 4n, __th_1);
  return xaBeX64Emit([150n, 224n, 0n], __th_2);
}

/** Load exact-MV results 4..7 from the thread-context mv-roots area gs:[232..256] into their live destinations. */
export function xaBeX64EmitRecvExact4plus(xlocs: unknown, lives: unknown, idx: unknown, st: unknown): unknown {
  if (((xlocs === null) || (lives === null))) {
    return st;
  } else if ((!al_truthy(xaBeX64MvOffOkP(idx)))) {
    throw new Error(("x64 MV recv overflow: mv-roots max 4 qwords (TC 232..263), got idx " + al_str(idx)));
  } else if ((!al_truthy(head(lives)))) {
    return xaBeX64EmitRecvExact4plus(tail(xlocs), tail(lives), al_wrap((idx + 1n)), st);
  } else {
    const xloc = head(xlocs);
    const gsOff = al_wrap((232n + al_wrap((8n * al_wrap((idx - 4n))))));
    const st1 = (
      al_eq(head(xloc), sym("gpr"))
        ? xaBeX64Emit([70n, tail(xloc), gsOff], st)
        : (() => {
          const __th_1 = st;
          const __th_2 = xaBeX64Emit([70n, 11n, gsOff], __th_1);
          return xaBeX64StoreGpr(xloc, 11n, __th_2);
        })()
    );
    return xaBeX64EmitRecvExact4plus(tail(xlocs), tail(lives), al_wrap((idx + 1n)), st1);
  }
}

/** Return true when all closure-call arguments are GPR/val (eligible for the inline direct-call fast path). */
export function xaBeX64ArgsAllGprP(args: unknown, valtbl: unknown): unknown {
  if ((args === null)) {
    return true;
  } else {
    const oty = xaAirVOpType(head(args), valtbl);
    const rk = xaAirRaRepKind(xaAirRaNormRep(((oty === null) ? "val" : oty)));
    if ((al_eq(rk, sym("fp")) || al_eq(rk, sym("simd")))) {
      return null;
    } else {
      return xaBeX64ArgsAllGprP(tail(args), valtbl);
    }
  }
}

/**
 * Lower call.clo / h.mv.call: inline tag-4 + arity check with direct indirect call for <=6 GPR args,
 * falling back to GC-staged argv + rt_call_clo for variadic, mismatched, or multi-value calls.
 */
export function xaBeX64EmitCallClo(dsts: unknown, args: unknown, locMap: unknown, vmap: unknown, fr: unknown, valtbl: unknown, dataMap: unknown, st: unknown): unknown {
  const opClo = head(args);
  const cargs = tail(args);
  const argc = xaListLen(cargs);
  if (((argc <= 6n) && (xaListLen(dsts) <= 1n) && al_truthy(xaBeX64ArgsAllGprP(cargs, valtbl)))) {
    const lslowR = xaBeX64NewLbl(".Lccslw_", st);
    const lslow = head(lslowR);
    const ldoneR = xaBeX64NewLbl(".Lccdn_", tail(lslowR));
    const ldone = head(ldoneR);
    const st0 = tail(ldoneR);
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
    const st4 = (() => {
      const __th_1 = st3;
      const __th_2 = xaBeX64Emit([2n, 11n, 10n, 4n], __th_1);
      const __th_3 = xaBeX64Emit([59n, 11n], __th_2);
      return xaBeX64Emit([0n, ldone], __th_3);
    })();
    const st5a = xaBeX64StageArgvLoop(cargs, 0n, argc, fr, locMap, vmap, dataMap, [cons([0n, lslow], nth(1n, st4)), nth(0n, st4), nth(2n, st4)]);
    const st5b = (() => {
      const __th_1 = st5a;
      const __th_2 = xaBeX64LoadOpGpr(opClo, 7n, locMap, vmap, fr, null, dataMap, __th_1);
      const __th_3 = xaBeX64Emit([4n, 6n, argc], __th_2);
      const __th_4 = xaBeX64Emit(((argc === 0n) ? [4n, 2n, 0n] : [14n, 2n, 5n, xaBeX64StageArgvOff(fr, argc)]), __th_3);
      const __th_5 = xaBeX64Emit([9n, "rt_call_clo"], __th_4);
      const __th_6 = xaBeX64ScrubStageSlots(argc, fr, __th_5);
      return xaBeX64Emit([7n, ldone], __th_6);
    })();
    const st5 = [nth(1n, st5b), nth(0n, st5b), nth(2n, st5b)];
    return xaBeX64EmitRecvResults(dsts, locMap, vmap, fr, st5);
  } else {
    const st0 = ((xaListLen(dsts) > 1n) ? xaBeX64Emit([150n, 224n, 0n], st) : st);
    const st1 = xaBeX64StageArgvLoop(cargs, 0n, argc, fr, locMap, vmap, dataMap, st0);
    const st2 = xaBeX64LoadOpGpr(opClo, 7n, locMap, vmap, fr, null, dataMap, st1);
    const __th_1 = (() => {
      const __th_1 = st2;
      const __th_2 = xaBeX64Emit([4n, 6n, argc], __th_1);
      const __th_3 = xaBeX64Emit(((argc === 0n) ? [4n, 2n, 0n] : [14n, 2n, 5n, xaBeX64StageArgvOff(fr, argc)]), __th_2);
      return xaBeX64Emit([9n, "rt_call_clo"], __th_3);
    })();
    const __th_2 = xaBeX64ScrubStageSlots(argc, fr, __th_1);
    return xaBeX64EmitRecvResults(dsts, locMap, vmap, fr, __th_2);
  }
}

/**
 * Nursery-window half of the inline TC-window probes: `ro >=u gs:[16]` (nursery-start) and `ro >=u gs:[65488]`
 * (arena-base) else jump to `lmiss`, then `cmp ro, r13` (the pinned nursery end) taking `j<last-cc> last-lbl`. Reads
 * only clean TC slots and clobbers r10 and RFLAGS.
 */
// local
function xaBeX64EmitNurseryWin(ro: unknown, lmiss: unknown, lastCc: unknown, lastLbl: unknown, st: unknown): unknown {
  const __th_1 = st;
  const __th_2 = xaBeX64Emit([70n, 10n, 16n], __th_1);
  const __th_3 = xaBeX64Emit([22n, ro, 10n], __th_2);
  const __th_4 = xaBeX64Emit([5n, "b", lmiss], __th_3);
  const __th_5 = xaBeX64Emit([70n, 10n, 65488n], __th_4);
  const __th_6 = xaBeX64Emit([22n, ro, 10n], __th_5);
  const __th_7 = xaBeX64Emit([5n, "b", lmiss], __th_6);
  const __th_8 = xaBeX64Emit([22n, ro, 13n], __th_7);
  return xaBeX64Emit([5n, lastCc, lastLbl], __th_8);
}

/**
 * Out-of-line slow half of x86-64 `rt_w1d_vec_writable`: calls shared leaf `rt_x64_wr_slow(r10=obj) -> r10=0|1`
 * (checks no-arena, sandbox 0|3, writable old space, or exclusive non-frozen leaf slab; clobbers r10/r11/RFLAGS).
 */
// local
function xaBeX64EmitOldWin(ro: unknown, lno: unknown, st: unknown): unknown {
  const __th_1 = st;
  const __th_2 = xaBeX64Emit([1n, 10n, ro], __th_1);
  const __th_3 = xaBeX64Emit([9n, "rt_x64_wr_slow"], __th_2);
  const __th_4 = xaBeX64Emit([28n, 10n, 10n], __th_3);
  return xaBeX64Emit([5n, "e", lno], __th_4);
}

/**
 * Lower call.rt using either GC-staged (argc, argv) for variadic runtime entries or fixed SysV setup.
 * Inline x86-64 fast path for `call.rt rt_w1d_in_nursery(obj) -> i64`: tests
 * `obj >=u gs:[16]` (nursery-start), `obj >=u gs:[65488]` (arena-base), and
 * `obj <u r13` (pinned heap limit == nursery-end) using only clean TC slots
 * (`xav-tc-clean-p`) and scratch regs r10/r11 (zero call, zero XMM/GPR spills).
 */
// local
function xaBeX64EmitInNursery(d0: unknown, opObj: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const dloc = xaBeX64VregLoc(xaAirVDstName(d0), locMap, vmap, fr);
  const dg = xaBeX64OpGprId(dloc);
  const rd = ((dg >= 0n) ? dg : 11n);
  const lnoR = xaBeX64NewLbl(".Linn_", st);
  const lno = head(lnoR);
  const ldnR = xaBeX64NewLbl(".Lind_", tail(lnoR));
  const ldn = head(ldnR);
  const __th_1 = tail(ldnR);
  const __th_2 = xaBeX64LoadOpGpr(opObj, 11n, locMap, vmap, fr, null, dataMap, __th_1);
  const __th_3 = xaBeX64EmitNurseryWin(11n, lno, "ae", lno, __th_2);
  const __th_4 = xaBeX64Emit([4n, rd, 1n], __th_3);
  const __th_5 = xaBeX64Emit([7n, ldn], __th_4);
  const __th_6 = xaBeX64Emit([0n, lno], __th_5);
  const __th_7 = xaBeX64Emit([4n, rd, 0n], __th_6);
  const __th_8 = xaBeX64Emit([0n, ldn], __th_7);
  return xaBeX64StoreGpr(dloc, rd, __th_8);
}

/**
 * Inline x86-64 fast path for `call.rt rt_w1d_vec_writable(obj) -> i64`: accepts nursery
 * (`obj >=u gs:[16] && obj >=u gs:[65488] && obj <u r13`) OR thread-local old space
 * (`gs:[65488] == 0 && gs:[65496] == 0 && gs:[320] == 0 && gs:[40] <=u obj <u gs:[56]`).
 */
// local
function xaBeX64EmitVecWritable(d0: unknown, opObj: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const dloc = xaBeX64VregLoc(xaAirVDstName(d0), locMap, vmap, fr);
  const dg = xaBeX64OpGprId(dloc);
  const rd = ((dg >= 0n) ? dg : 11n);
  const loldR = xaBeX64NewLbl(".Lvw_o_", st);
  const lold = head(loldR);
  const lnoR = xaBeX64NewLbl(".Lvw_n_", tail(loldR));
  const lno = head(lnoR);
  const ldnR = xaBeX64NewLbl(".Lvw_d_", tail(lnoR));
  const ldn = head(ldnR);
  const __th_1 = tail(ldnR);
  const __th_2 = xaBeX64LoadOpGpr(opObj, 11n, locMap, vmap, fr, null, dataMap, __th_1);
  const __th_3 = xaBeX64EmitNurseryWin(11n, lold, "ae", lold, __th_2);
  const __th_4 = xaBeX64Emit([4n, rd, 1n], __th_3);
  const __th_5 = xaBeX64Emit([7n, ldn], __th_4);
  const __th_6 = xaBeX64Emit([0n, lold], __th_5);
  const __th_7 = xaBeX64EmitOldWin(11n, lno, __th_6);
  const __th_8 = xaBeX64Emit([4n, rd, 1n], __th_7);
  const __th_9 = xaBeX64Emit([7n, ldn], __th_8);
  const __th_10 = xaBeX64Emit([0n, lno], __th_9);
  const __th_11 = xaBeX64Emit([4n, rd, 0n], __th_10);
  const __th_12 = xaBeX64Emit([0n, ldn], __th_11);
  return xaBeX64StoreGpr(dloc, rd, __th_12);
}

/**
 * Branch-fused form of the two probes above (`vw-p`: `rt_w1d_vec_writable`, else `rt_w1d_in_nursery`) for a
 * `br` on `w != 0`: jumps straight to the writable edge `wlbl` and the miss edge `nlbl` with no 0/1 result, `test` or
 * `jz`. A nursery hit takes one forward `jb wlbl` over the inline old-space half (which falls through to the writable
 * edge when `w-fall-p`); the in-nursery probe falls through on a hit instead. Kept inline so a frameless leaf never
 * needs a cold-section frame bridge. The object address is read from its own GPR when it has one (else loaded into
 * r11); only r10, r11 and RFLAGS are clobbered.
 */
export function xaBeX64EmitWrProbeBr(vwP: unknown, opObj: unknown, wlbl: unknown, nlbl: unknown, wFallP: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const g = (
    al_eq(xaAirVOpTag(opObj), sym("var"))
      ? xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(opObj), locMap, vmap, fr))
      : -1n
  );
  const ro = (((g >= 0n) && (!(g === 4n)) && (!(g === 10n))) ? g : 11n);
  const st0 = ((ro === 11n) ? xaBeX64LoadOpGpr(opObj, 11n, locMap, vmap, fr, null, dataMap, st) : st);
  const loldR = (al_truthy(vwP) ? xaBeX64NewLbl(".Lvwo_", st0) : cons(nlbl, st0));
  const lold = head(loldR);
  const st1 = (
    al_truthy(vwP)
      ? (() => {
        const __th_1 = tail(loldR);
        const __th_2 = xaBeX64EmitNurseryWin(ro, lold, "b", wlbl, __th_1);
        const __th_3 = xaBeX64Emit([0n, lold], __th_2);
        return xaBeX64EmitOldWin(ro, nlbl, __th_3);
      })()
      : xaBeX64EmitNurseryWin(ro, nlbl, "ae", nlbl, tail(loldR))
  );
  if (al_truthy(wFallP)) {
    return st1;
  } else {
    return xaBeX64Emit([7n, wlbl], st1);
  }
}

export function xaBeX64EmitCallRt(dsts: unknown, args: unknown, locMap: unknown, vmap: unknown, fr: unknown, valtbl: unknown, dataMap: unknown, st: unknown): unknown {
  const rtName = xaAirVCalleeName(args);
  const cargs = tail(args);
  const varP = xaBeX64RtVariadicP(rtName);
  const st0 = ((xaListLen(dsts) > 1n) ? xaBeX64Emit([150n, 224n, 0n], st) : st);
  if ((al_equal(rtName, "rt_w1d_in_nursery") && (xaListLen(cargs) === 1n) && (xaListLen(dsts) === 1n))) {
    return xaBeX64EmitInNursery(head(dsts), head(cargs), locMap, vmap, fr, dataMap, st0);
  } else if ((al_equal(rtName, "rt_w1d_vec_writable") &&
    (xaListLen(cargs) === 1n) &&
    (xaListLen(dsts) === 1n))) {
    return xaBeX64EmitVecWritable(head(dsts), head(cargs), locMap, vmap, fr, dataMap, st0);
  } else if ((al_equal(rtName, "rt_w1d_hash_seed") && (cargs === null) && (xaListLen(dsts) === 1n))) {
    const dloc = xaBeX64VregLoc(xaAirVDstName(head(dsts)), locMap, vmap, fr);
    const dg = xaBeX64OpGprId(dloc);
    if ((dg >= 0n)) {
      return xaBeX64Emit([16n, dg, "rt_hash_seed"], st0);
    } else {
      const __th_1 = st0;
      const __th_2 = xaBeX64Emit([16n, 11n, "rt_hash_seed"], __th_1);
      return xaBeX64StoreGpr(dloc, 11n, __th_2);
    }
  } else if (al_truthy(varP)) {
    const argc = xaListLen(cargs);
    const st1 = xaBeX64StageArgvLoop(cargs, 0n, argc, fr, locMap, vmap, dataMap, st0);
    const __th_1 = (() => {
      const __th_1 = st1;
      const __th_2 = xaBeX64Emit([4n, 7n, argc], __th_1);
      const __th_3 = xaBeX64Emit(((argc === 0n) ? [4n, 6n, 0n] : [14n, 6n, 5n, xaBeX64StageArgvOff(fr, argc)]), __th_2);
      return xaBeX64Emit([9n, rtName], __th_3);
    })();
    const __th_2 = xaBeX64ScrubStageSlots(argc, fr, __th_1);
    return xaBeX64EmitRecvResults(dsts, locMap, vmap, fr, __th_2);
  } else {
    const st1 = (() => {
      const __th_1 = st0;
      const __th_2 = xaBeX64EmitFixedArgsSetup(cargs, null, valtbl, locMap, vmap, fr, dataMap, __th_1);
      return xaBeX64Emit([9n, rtName], __th_2);
    })();
    return xaBeX64EmitRecvResults(dsts, locMap, vmap, fr, st1);
  }
}

/** Count GPR and FP arguments for C-ABI call.ext / call.ext.raw, returning (cons ngpr nfp). */
export function xaBeX64CountCArgs(cargs: unknown, valtbl: unknown, ng: unknown, nf: unknown): unknown {
  if ((cargs === null)) {
    return cons(ng, nf);
  } else {
    const oty = xaAirVOpType(head(cargs), valtbl);
    const rk = xaAirRaRepKind(xaAirRaNormRep(((oty === null) ? "i64" : oty)));
    if (al_eq(rk, sym("fp"))) {
      return xaBeX64CountCArgs(tail(cargs), valtbl, ng, al_wrap((nf + 1n)));
    } else {
      return xaBeX64CountCArgs(tail(cargs), valtbl, al_wrap((ng + 1n)), nf);
    }
  }
}

/** Store the single raw C-ABI return value (rax or xmm0) into optional destination without touching gs:. */
export function xaBeX64EmitRecvCRet(dsts: unknown, locMap: unknown, vmap: unknown, fr: unknown, st: unknown): unknown {
  if ((dsts === null)) {
    return st;
  } else {
    const d0 = head(dsts);
    const dty = xaAirVDstType(d0);
    const xloc = xaBeX64VregLoc(xaAirVDstName(d0), locMap, vmap, fr);
    if ((al_equal(dty, "f64") || al_equal(dty, "f32"))) {
      return xaBeX64StoreXmm(xloc, 0n, fr, st);
    } else {
      return xaBeX64StoreGpr(xloc, 0n, st);
    }
  }
}

/** Classify outbound C-ABI arguments for x86-64 (SysV or Win64) into (idx class slot size) records. */
export function xaBeX64ClassifyCArgsLoop(cargs: unknown, valtbl: unknown, win64P: unknown, idx: unknown, gi: unknown, fi: unknown, so: unknown, acc: unknown): unknown {
  if ((cargs === null)) {
    return cons(reverse(acc), [gi, fi, so]);
  } else {
    const op = head(cargs);
    const oty = xaAirVOpType(op, valtbl);
    const rk = xaAirRaRepKind(xaAirRaNormRep(((oty === null) ? "i64" : oty)));
    const isFp = al_eq(rk, sym("fp"));
    if (al_truthy(win64P)) {
      if ((idx < 4n)) {
        return xaBeX64ClassifyCArgsLoop(tail(cargs), valtbl, true, al_wrap((idx + 1n)), (al_truthy(isFp) ? gi : al_wrap((gi + 1n))), (al_truthy(isFp) ? al_wrap((fi + 1n)) : fi), so, cons([idx, (al_truthy(isFp) ? "fpr" : "gpr"), idx, 8n, op, isFp], acc));
      } else {
        return xaBeX64ClassifyCArgsLoop(tail(cargs), valtbl, true, al_wrap((idx + 1n)), gi, fi, al_wrap((so + 8n)), cons([idx, "stack", so, 8n, op, isFp], acc));
      }
    } else if (al_truthy(isFp)) {
      if ((fi < 8n)) {
        return xaBeX64ClassifyCArgsLoop(tail(cargs), valtbl, null, al_wrap((idx + 1n)), gi, al_wrap((fi + 1n)), so, cons([idx, "fpr", fi, 8n, op, true], acc));
      } else {
        return xaBeX64ClassifyCArgsLoop(tail(cargs), valtbl, null, al_wrap((idx + 1n)), gi, fi, al_wrap((so + 8n)), cons([idx, "stack", so, 8n, op, true], acc));
      }
    } else if ((gi < 6n)) {
      return xaBeX64ClassifyCArgsLoop(tail(cargs), valtbl, null, al_wrap((idx + 1n)), al_wrap((gi + 1n)), fi, so, cons([idx, "gpr", gi, 8n, op, null], acc));
    } else {
      return xaBeX64ClassifyCArgsLoop(tail(cargs), valtbl, null, al_wrap((idx + 1n)), gi, fi, al_wrap((so + 8n)), cons([idx, "stack", so, 8n, op, null], acc));
    }
  }
}

/** Map x86-64 C-ABI GPR slot index to register name for SysV (rdi..r9) or Win64 (rcx,rdx,r8,r9). */
export function xaBeX64CGprName(slot: unknown, win64P: unknown): unknown {
  if (al_truthy(win64P)) {
    switch (slot) {
      case 0n:
      {
        return "rcx";
      }
      case 1n:
      {
        return "rdx";
      }
      case 2n:
      {
        return "r8";
      }
      default:
      {
        return "r9";
      }
    }
  } else {
    switch (slot) {
      case 0n:
      {
        return "rdi";
      }
      case 1n:
      {
        return "rsi";
      }
      case 2n:
      {
        return "rdx";
      }
      case 3n:
      {
        return "rcx";
      }
      case 4n:
      {
        return "r8";
      }
      default:
      {
        return "r9";
      }
    }
  }
}

/** Map Win64 GPR slot index 0..3 to hardware register number (rcx=1, rdx=2, r8=8, r9=9). */
export function xaBeX64Win64GprId(slot: unknown): unknown {
  switch (slot) {
    case 0n:
    {
      return 1n;
    }
    case 1n:
    {
      return 2n;
    }
    case 2n:
    {
      return 8n;
    }
    default:
    {
      return 9n;
    }
  }
}

/** Map FPR slot index 0..7 to XMM register name ("xmm0".."xmm7"). */
export function xaBeX64CFprName(slot: unknown): unknown {
  switch (slot) {
    case 0n:
    {
      return "xmm0";
    }
    case 1n:
    {
      return "xmm1";
    }
    case 2n:
    {
      return "xmm2";
    }
    case 3n:
    {
      return "xmm3";
    }
    case 4n:
    {
      return "xmm4";
    }
    case 5n:
    {
      return "xmm5";
    }
    case 6n:
    {
      return "xmm6";
    }
    default:
    {
      return "xmm7";
    }
  }
}

/** Store all stack-classified C-ABI arguments into [rsp + shadow-bytes + stack-off] before reg parcopy. */
export function xaBeX64StoreCStackArgs(items: unknown, shadowBytes: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  if ((items === null)) {
    return st;
  } else {
    const it = head(items);
    const cls = nth(1n, it);
    const slot = nth(2n, it);
    const op = nth(4n, it);
    const isFp = nth(5n, it);
    if ((!(al_equal(cls, "stack")))) {
      return xaBeX64StoreCStackArgs(tail(items), shadowBytes, locMap, vmap, fr, dataMap, st);
    } else {
      const dstOff = al_wrap((shadowBytes + slot));
      const st2 = (
        al_truthy(isFp)
          ? (
            al_eq(xaAirVOpTag(op), sym("var"))
              ? (() => {
                const xloc = xaBeX64VregLoc(xaAirVOpArg1(op), locMap, vmap, fr);
                if ((pairp(xloc) && al_eq(head(xloc), sym("xmm")))) {
                  return xaBeX64Emit([96n, 4n, dstOff, tail(xloc)], st);
                } else {
                  const s1 = xaBeX64Emit([2n, 11n, 5n, tail(xloc)], st);
                  return xaBeX64Emit([3n, 4n, dstOff, 11n], s1);
                }
              })()
              : (() => {
                const s1 = xaBeX64LoadOpGpr(op, 11n, locMap, vmap, fr, null, dataMap, st);
                return xaBeX64Emit([3n, 4n, dstOff, 11n], s1);
              })()
          )
          : (() => {
            const s1 = xaBeX64LoadOpGpr(op, 11n, locMap, vmap, fr, null, dataMap, st);
            return xaBeX64Emit([3n, 4n, dstOff, 11n], s1);
          })()
      );
      return xaBeX64StoreCStackArgs(tail(items), shadowBytes, locMap, vmap, fr, dataMap, st2);
    }
  }
}

/** Split register-classified C-ABI args into parallel-copy pairs and immediate loads. */
export function xaBeX64SplitCRegArgs(items: unknown, win64P: unknown, vmap: unknown, locMap: unknown, regPairs: unknown, immRegs: unknown): unknown {
  if ((items === null)) {
    return cons(reverse(regPairs), reverse(immRegs));
  } else {
    const it = head(items);
    const cls = nth(1n, it);
    const slot = nth(2n, it);
    const op = nth(4n, it);
    if (al_equal(cls, "stack")) {
      return xaBeX64SplitCRegArgs(tail(items), win64P, vmap, locMap, regPairs, immRegs);
    } else {
      const dname = (al_equal(cls, "fpr") ? xaBeX64CFprName(slot) : xaBeX64CGprName(slot, win64P));
      if (al_eq(xaAirVOpTag(op), sym("var"))) {
        const srcLoc = (locMap.get(xaAirRaVmapGet(vmap, xaAirVOpArg1(op))) ?? null);
        return xaBeX64SplitCRegArgs(tail(items), win64P, vmap, locMap, cons(cons(dname, srcLoc), regPairs), immRegs);
      } else {
        return xaBeX64SplitCRegArgs(tail(items), win64P, vmap, locMap, regPairs, cons(cons(dname, op), immRegs));
      }
    }
  }
}

/** Duplicate Win64 variadic float arguments in slots 0..3 into their matching GPR (rcx/rdx/r8/r9). */
export function xaBeX64Win64DupVarFloats(items: unknown, nfixed: unknown, st: unknown): unknown {
  if ((items === null)) {
    return st;
  } else {
    const it = head(items);
    const idx = nth(0n, it);
    const cls = nth(1n, it);
    const slot = nth(2n, it);
    if (((nfixed > 0n) && (idx >= nfixed) && al_equal(cls, "fpr") && (slot < 4n))) {
      return xaBeX64Win64DupVarFloats(tail(items), nfixed, xaBeX64Emit([80n, xaBeX64Win64GprId(slot), slot], st));
    } else {
      return xaBeX64Win64DupVarFloats(tail(items), nfixed, st);
    }
  }
}

/** Emit register C-ABI argument setup (parcopy + immediates + Win64 variadic float duplication). */
export function xaBeX64EmitCRegArgs(items: unknown, win64P: unknown, nfixed: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const sp = xaBeX64SplitCRegArgs(items, win64P, vmap, locMap, null, null);
  const regPairs = head(sp);
  const immRegs = tail(sp);
  const movs = ((regPairs === null) ? null : xaBeX64ResolveParcopyFr(regPairs, fr));
  if ((pairp(movs) && al_eq(head(movs), sym("err")))) {
    throw new Error(("C-ABI call parcopy error: " + nth(1n, movs)));
  } else {
    const __th_1 = st;
    const __th_2 = xaBeX64EmitParcopyMovs(movs, fr, __th_1);
    const __th_3 = xaBeX64LoadImmCallArgs(immRegs, locMap, vmap, fr, dataMap, __th_2);
    return xaBeX64Win64DupVarFloats(items, nfixed, __th_3);
  }
}

/** Lower call.ext.raw for target descriptor td (SysV 0..16 args or Win64 0..16 args with 32B shadow space). */
export function xaBeX64EmitCallExtRawTd(dsts: unknown, args: unknown, locMap: unknown, vmap: unknown, fr: unknown, valtbl: unknown, dataMap: unknown, td: unknown, st: unknown): unknown {
  const cName = xaAirVCalleeName(args);
  const nfixed = xaAirVOpArg1(nth(1n, args));
  const cargs = tail(tail(args));
  const win64P = ((!(td === null)) ? xaTgtWin64AbiP(td) : null);
  const clsR = xaBeX64ClassifyCArgsLoop(cargs, valtbl, win64P, 0n, 0n, 0n, 0n, null);
  const items = head(clsR);
  const meta = tail(clsR);
  const ng = nth(0n, meta);
  const nf = nth(1n, meta);
  const spillBytes = nth(2n, meta);
  if ((xaListLen(cargs) > 16n)) {
    throw new Error(("x64 call.ext.raw exceeds 16-parameter FFI v2 limit: " + cName));
  } else if (((!al_truthy(win64P)) && (spillBytes === 0n))) {
    const st1 = xaBeX64EmitFixedArgsSetup(cargs, null, valtbl, locMap, vmap, fr, dataMap, st);
    const __th_1 = ((nfixed > 0n) ? xaBeX64Emit([4n, 0n, nf], st1) : st1);
    const __th_2 = xaBeX64Emit([9n, cName], __th_1);
    return xaBeX64EmitRecvCRet(dsts, locMap, vmap, fr, __th_2);
  } else {
    const shadowBytes = (al_truthy(win64P) ? 32n : 0n);
    const rawTot = al_wrap((shadowBytes + spillBytes));
    const tot = (((rawTot & 15n) === 0n) ? rawTot : al_wrap((rawTot + 8n)));
    const st1 = ((tot > 0n) ? xaBeX64Emit([12n, 4n, tot], st) : st);
    const st2 = xaBeX64StoreCStackArgs(items, shadowBytes, locMap, vmap, fr, dataMap, st1);
    const st3 = xaBeX64EmitCRegArgs(items, win64P, nfixed, locMap, vmap, fr, dataMap, st2);
    const st4 = (((!al_truthy(win64P)) && (nfixed > 0n)) ? xaBeX64Emit([4n, 0n, nf], st3) : st3);
    const st5 = xaBeX64Emit([9n, cName], st4);
    const st6 = ((tot > 0n) ? xaBeX64Emit([11n, 4n, tot], st5) : st5);
    return xaBeX64EmitRecvCRet(dsts, locMap, vmap, fr, st6);
  }
}

/** Lower call.ext.raw: pure SysV C-ABI call with zero gs:, hp/hl, or TC[70056] access. */
export function xaBeX64EmitCallExtRaw(dsts: unknown, args: unknown, locMap: unknown, vmap: unknown, fr: unknown, valtbl: unknown, dataMap: unknown, st: unknown): unknown {
  return xaBeX64EmitCallExtRawTd(dsts, args, locMap, vmap, fr, valtbl, dataMap, null, st);
}

/**
 * Emit pre-call host gs: swap for SysV call.ext (saving Alien TC at [rsp+fp-off+16] and skipping when host gs is 0
 * under standalone --out-obj via [rsp+fp-off+24]); uses wrgsbase when available or clobber-safe arch_prctl otherwise.
 */
// local
function xaBeX64EmitExtGsPre(fpOff: unknown, zeroSkipP: unknown, lpre: unknown, lcall: unknown, st: unknown): unknown {
  const __th_1 = st;
  const __th_2 = xaBeX64Emit([70n, 11n, 0n], __th_1);
  const __th_3 = xaBeX64Emit([3n, 4n, al_wrap((fpOff + 16n)), 11n], __th_2);
  const __th_4 = xaBeX64Emit([70n, 10n, 70032n], __th_3);
  const __th_5 = xaBeX64EmitIf(zeroSkipP, [3n, 4n, al_wrap((fpOff + 24n)), 10n], __th_4);
  const __th_6 = xaBeX64EmitIf(zeroSkipP, [28n, 10n, 10n], __th_5);
  const __th_7 = xaBeX64EmitIf(zeroSkipP, [5n, "e", lcall], __th_6);
  const __th_8 = xaBeX64Emit([16n, 11n, "rt_has_fsgsbase"], __th_7);
  const __th_9 = xaBeX64Emit([10n, 11n, 0n], __th_8);
  const __th_10 = xaBeX64Emit([5n, "e", lpre], __th_9);
  const __th_11 = xaBeX64Emit([178n, 10n], __th_10);
  const __th_12 = xaBeX64Emit([7n, lcall], __th_11);
  const __th_13 = xaBeX64Emit([0n, lpre], __th_12);
  const __th_14 = xaBeX64Emit([18n, 7n], __th_13);
  const __th_15 = xaBeX64Emit([18n, 6n], __th_14);
  const __th_16 = xaBeX64Emit([18n, 1n], __th_15);
  const __th_17 = xaBeX64Emit([18n, 2n], __th_16);
  const __th_18 = xaBeX64Emit([4n, 0n, 158n], __th_17);
  const __th_19 = xaBeX64Emit([4n, 7n, 4097n], __th_18);
  const __th_20 = xaBeX64Emit([1n, 6n, 10n], __th_19);
  const __th_21 = xaBeX64Emit([53n], __th_20);
  const __th_22 = xaBeX64Emit([19n, 2n], __th_21);
  const __th_23 = xaBeX64Emit([19n, 1n], __th_22);
  const __th_24 = xaBeX64Emit([19n, 6n], __th_23);
  const __th_25 = xaBeX64Emit([19n, 7n], __th_24);
  return xaBeX64Emit([0n, lcall], __th_25);
}

/**
 * Emit post-call Alien gs: restore from [rsp+fp-off+16] (skipping when [rsp+fp-off+24] is 0 under standalone --out-obj),
 * preserving return rax and xmm0 across wrgsbase or arch_prctl.
 */
// local
function xaBeX64EmitExtGsPost(fpOff: unknown, zeroSkipP: unknown, lpost: unknown, ldone: unknown, st: unknown): unknown {
  const __th_1 = st;
  const __th_2 = xaBeX64EmitIf(zeroSkipP, [2n, 10n, 4n, al_wrap((fpOff + 24n))], __th_1);
  const __th_3 = xaBeX64EmitIf(zeroSkipP, [28n, 10n, 10n], __th_2);
  const __th_4 = xaBeX64EmitIf(zeroSkipP, [5n, "e", ldone], __th_3);
  const __th_5 = xaBeX64Emit([2n, 10n, 4n, al_wrap((fpOff + 16n))], __th_4);
  const __th_6 = xaBeX64Emit([16n, 11n, "rt_has_fsgsbase"], __th_5);
  const __th_7 = xaBeX64Emit([10n, 11n, 0n], __th_6);
  const __th_8 = xaBeX64Emit([5n, "e", lpost], __th_7);
  const __th_9 = xaBeX64Emit([178n, 10n], __th_8);
  const __th_10 = xaBeX64Emit([7n, ldone], __th_9);
  const __th_11 = xaBeX64Emit([0n, lpost], __th_10);
  const __th_12 = xaBeX64Emit([3n, 4n, al_wrap((fpOff + 24n)), 0n], __th_11);
  const __th_13 = xaBeX64Emit([4n, 0n, 158n], __th_12);
  const __th_14 = xaBeX64Emit([4n, 7n, 4097n], __th_13);
  const __th_15 = xaBeX64Emit([1n, 6n, 10n], __th_14);
  const __th_16 = xaBeX64Emit([53n], __th_15);
  const __th_17 = xaBeX64Emit([2n, 0n, 4n, al_wrap((fpOff + 24n))], __th_16);
  return xaBeX64Emit([0n, ldone], __th_17);
}

/**
 * Lower call.ext for target descriptor td: combined 16B frame (shadow + stack args + FP-segment node),
 * bypassing gs: save/restore under tc-r15 (Win64 and Android x86-64). Standalone --out-obj SysV skips both swaps
 * while the startup host gs: (TC[70032]) is 0 and swaps whenever it is non-zero, matching xa-be-x64-emit-call-ext.
 */
export function xaBeX64EmitCallExtTd(dsts: unknown, args: unknown, locMap: unknown, vmap: unknown, fr: unknown, valtbl: unknown, dataMap: unknown, td: unknown, st: unknown): unknown {
  const cName = xaAirVCalleeName(args);
  const nfixed = xaAirVOpArg1(nth(1n, args));
  const cargs = tail(tail(args));
  const win64P = ((!(td === null)) ? xaTgtWin64AbiP(td) : null);
  const tcR15P = ((!(td === null)) ? xaTgtTcR15P(td) : null);
  const clsR = xaBeX64ClassifyCArgsLoop(cargs, valtbl, win64P, 0n, 0n, 0n, 0n, null);
  const items = head(clsR);
  const meta = tail(clsR);
  const nf = nth(1n, meta);
  const spillBytes = nth(2n, meta);
  const cmod = nth(2n, st);
  const libP = ((!(cmod === null)) ? xaCmodLibModeP(cmod) : null);
  const outObjP = ((!(cmod === null)) ? xaCmodOutObjP(cmod) : null);
  const swapGsP = (al_truthy((al_truthy(libP) ? libP : outObjP)) ? al_bool((!al_truthy(tcR15P))) : null);
  const zeroSkipP = (al_truthy(swapGsP) ? al_bool((!al_truthy(libP))) : null);
  if ((xaListLen(cargs) > 16n)) {
    throw new Error(("x64 call.ext exceeds 16-parameter FFI v2 limit: " + cName));
  } else if (((!al_truthy(win64P)) && (!al_truthy(tcR15P)) && (spillBytes === 0n))) {
    return xaBeX64EmitCallExt(dsts, args, locMap, vmap, fr, valtbl, dataMap, st);
  } else {
    const shadowBytes = (al_truthy(win64P) ? 32n : 0n);
    const fpOff = al_wrap((shadowBytes + spillBytes));
    const fpSegBytes = (al_truthy(swapGsP) ? 32n : 16n);
    const rawTot = al_wrap((fpOff + fpSegBytes));
    const tot = (((rawTot & 15n) === 0n) ? rawTot : al_wrap((rawTot + 8n)));
    const st1 = xaBeX64Emit([12n, 4n, tot], st);
    const st2 = xaBeX64StoreCStackArgs(items, shadowBytes, locMap, vmap, fr, dataMap, st1);
    const st3 = xaBeX64EmitCRegArgs(items, win64P, nfixed, locMap, vmap, fr, dataMap, st2);
    if (al_truthy(swapGsP)) {
      const lpreR = xaBeX64NewLbl(".Lext_prctl_pre_", st3);
      const lpre = head(lpreR);
      const lcallR = xaBeX64NewLbl(".Lext_call_", tail(lpreR));
      const lcall = head(lcallR);
      const lpostR = xaBeX64NewLbl(".Lext_prctl_post_", tail(lcallR));
      const lpost = head(lpostR);
      const ldoneR = xaBeX64NewLbl(".Lext_done_", tail(lpostR));
      const ldone = head(ldoneR);
      const st4 = (() => {
        const __th_1 = tail(ldoneR);
        const __th_2 = xaBeX64Emit([70n, 11n, 70056n], __th_1);
        const __th_3 = xaBeX64Emit([3n, 4n, fpOff, 11n], __th_2);
        const __th_4 = xaBeX64Emit([3n, 4n, al_wrap((fpOff + 8n)), 5n], __th_3);
        const __th_5 = xaBeX64Emit([14n, 11n, 4n, fpOff], __th_4);
        const __th_6 = xaBeX64Emit([71n, 70056n, 11n], __th_5);
        const __th_7 = xaBeX64Emit([71n, 70016n, 12n], __th_6);
        const __th_8 = xaBeX64Emit([71n, 70024n, 13n], __th_7);
        return xaBeX64EmitExtGsPre(fpOff, zeroSkipP, lpre, lcall, __th_8);
      })();
      const st5 = ((nfixed > 0n) ? xaBeX64Emit([4n, 0n, nf], st4) : st4);
      const st6 = (() => {
        const __th_1 = st5;
        const __th_2 = xaBeX64Emit([9n, cName], __th_1);
        const __th_3 = xaBeX64EmitExtGsPost(fpOff, zeroSkipP, lpost, ldone, __th_2);
        const __th_4 = xaBeX64Emit([70n, 12n, 70016n], __th_3);
        const __th_5 = xaBeX64Emit([70n, 13n, 70024n], __th_4);
        const __th_6 = xaBeX64Emit([2n, 11n, 4n, fpOff], __th_5);
        const __th_7 = xaBeX64Emit([71n, 70056n, 11n], __th_6);
        return xaBeX64Emit([11n, 4n, tot], __th_7);
      })();
      return xaBeX64EmitRecvCRet(dsts, locMap, vmap, fr, st6);
    } else {
      const st4 = (() => {
        const __th_1 = st3;
        const __th_2 = xaBeX64Emit([70n, 11n, 70056n], __th_1);
        const __th_3 = xaBeX64Emit([3n, 4n, fpOff, 11n], __th_2);
        const __th_4 = xaBeX64Emit([3n, 4n, al_wrap((fpOff + 8n)), 5n], __th_3);
        const __th_5 = xaBeX64Emit([14n, 11n, 4n, fpOff], __th_4);
        const __th_6 = xaBeX64Emit([71n, 70056n, 11n], __th_5);
        const __th_7 = xaBeX64Emit([71n, 70016n, 12n], __th_6);
        return xaBeX64Emit([71n, 70024n, 13n], __th_7);
      })();
      const st5 = (((!al_truthy(win64P)) && (nfixed > 0n)) ? xaBeX64Emit([4n, 0n, nf], st4) : st4);
      const st6 = (() => {
        const __th_1 = st5;
        const __th_2 = xaBeX64Emit([9n, cName], __th_1);
        const __th_3 = xaBeX64Emit([70n, 12n, 70016n], __th_2);
        const __th_4 = xaBeX64Emit([70n, 13n, 70024n], __th_3);
        const __th_5 = xaBeX64Emit([2n, 11n, 4n, fpOff], __th_4);
        const __th_6 = xaBeX64Emit([71n, 70056n, 11n], __th_5);
        return xaBeX64Emit([11n, 4n, tot], __th_6);
      })();
      return xaBeX64EmitRecvCRet(dsts, locMap, vmap, fr, st6);
    }
  }
}

/**
 * Lower call.ext: flush hp/hl, chain FP-segment node on stack into TC[70056], swap host gs: in --out-obj/--lib mode,
 * call external C symbol with SysV 16B alignment, then restore gs:, hp/hl, and TC[70056]. A standalone --out-obj
 * skips both swaps while the host gs saved at startup (TC[70032]) is 0, the glibc default: C code that never set gs
 * does not read it, and the two wrgsbase (or arch_prctl syscalls) would otherwise cost every call 35 to 500 ns.
 */
export function xaBeX64EmitCallExt(dsts: unknown, args: unknown, locMap: unknown, vmap: unknown, fr: unknown, valtbl: unknown, dataMap: unknown, st: unknown): unknown {
  const cName = xaAirVCalleeName(args);
  const nfixed = xaAirVOpArg1(nth(1n, args));
  const cargs = tail(tail(args));
  const cnts = xaBeX64CountCArgs(cargs, valtbl, 0n, 0n);
  const ng = head(cnts);
  const nf = tail(cnts);
  const cmod = nth(2n, st);
  const libP = ((!(cmod === null)) ? xaCmodLibModeP(cmod) : null);
  const swapGsP = (al_truthy(libP) ? libP : ((!(cmod === null)) ? xaCmodOutObjP(cmod) : null));
  const zeroSkipP = (al_truthy(swapGsP) ? al_bool((!al_truthy(libP))) : null);
  if (((ng > 6n) || (nf > 8n))) {
    throw new Error(("x64 call.ext exceeds v1 register-only C-ABI limit (max 6 GPR, 8 FPR): " + cName));
  } else {
    const st1 = xaBeX64EmitFixedArgsSetup(cargs, null, valtbl, locMap, vmap, fr, dataMap, st);
    if (al_truthy(swapGsP)) {
      const lpreR = xaBeX64NewLbl(".Lext_prctl_pre_", st1);
      const lpre = head(lpreR);
      const lcallR = xaBeX64NewLbl(".Lext_call_", tail(lpreR));
      const lcall = head(lcallR);
      const lpostR = xaBeX64NewLbl(".Lext_prctl_post_", tail(lcallR));
      const lpost = head(lpostR);
      const ldoneR = xaBeX64NewLbl(".Lext_done_", tail(lpostR));
      const ldone = head(ldoneR);
      const st2 = (() => {
        const __th_1 = tail(ldoneR);
        const __th_2 = xaBeX64Emit([12n, 4n, 32n], __th_1);
        const __th_3 = xaBeX64Emit([70n, 11n, 70056n], __th_2);
        const __th_4 = xaBeX64Emit([3n, 4n, 0n, 11n], __th_3);
        const __th_5 = xaBeX64Emit([3n, 4n, 8n, 5n], __th_4);
        const __th_6 = xaBeX64Emit([71n, 70056n, 4n], __th_5);
        const __th_7 = xaBeX64Emit([71n, 70016n, 12n], __th_6);
        const __th_8 = xaBeX64Emit([71n, 70024n, 13n], __th_7);
        return xaBeX64EmitExtGsPre(0n, zeroSkipP, lpre, lcall, __th_8);
      })();
      const st3 = ((nfixed > 0n) ? xaBeX64Emit([4n, 0n, nf], st2) : st2);
      const st4 = (() => {
        const __th_1 = st3;
        const __th_2 = xaBeX64Emit([9n, cName], __th_1);
        const __th_3 = xaBeX64EmitExtGsPost(0n, zeroSkipP, lpost, ldone, __th_2);
        const __th_4 = xaBeX64Emit([70n, 12n, 70016n], __th_3);
        const __th_5 = xaBeX64Emit([70n, 13n, 70024n], __th_4);
        const __th_6 = xaBeX64Emit([2n, 11n, 4n, 0n], __th_5);
        const __th_7 = xaBeX64Emit([71n, 70056n, 11n], __th_6);
        return xaBeX64Emit([11n, 4n, 32n], __th_7);
      })();
      return xaBeX64EmitRecvCRet(dsts, locMap, vmap, fr, st4);
    } else {
      const st2 = (() => {
        const __th_1 = st1;
        const __th_2 = xaBeX64Emit([12n, 4n, 16n], __th_1);
        const __th_3 = xaBeX64Emit([70n, 11n, 70056n], __th_2);
        const __th_4 = xaBeX64Emit([3n, 4n, 0n, 11n], __th_3);
        const __th_5 = xaBeX64Emit([3n, 4n, 8n, 5n], __th_4);
        const __th_6 = xaBeX64Emit([71n, 70056n, 4n], __th_5);
        const __th_7 = xaBeX64Emit([71n, 70016n, 12n], __th_6);
        return xaBeX64Emit([71n, 70024n, 13n], __th_7);
      })();
      const st3 = ((nfixed > 0n) ? xaBeX64Emit([4n, 0n, nf], st2) : st2);
      const st4 = (() => {
        const __th_1 = st3;
        const __th_2 = xaBeX64Emit([9n, cName], __th_1);
        const __th_3 = xaBeX64Emit([70n, 12n, 70016n], __th_2);
        const __th_4 = xaBeX64Emit([70n, 13n, 70024n], __th_3);
        const __th_5 = xaBeX64Emit([2n, 11n, 4n, 0n], __th_4);
        const __th_6 = xaBeX64Emit([71n, 70056n, 11n], __th_5);
        return xaBeX64Emit([11n, 4n, 16n], __th_6);
      })();
      return xaBeX64EmitRecvCRet(dsts, locMap, vmap, fr, st4);
    }
  }
}

/**
 * `l.fmin` / `l.fmax` (exact `(a < b) ? a : b` / `(a > b) ? a : b`, the branchless f64 select the AIR-L pass
 * xa-air-opt-l-fminmax-fn fuses) as scalar `minsd` / `maxsd` (MIR 184 / 185) with `a` in the destination: SSE2
 * returns the second operand on NaN and on equal (signed-zero) operands, which is that select bit-for-bit. Not
 * commutative, so a `b` living in the destination register goes through a temp (xa-be-x64-emit-xmm-binop-ex).
 */
export function xaBeX64EmitFminmax(opstr: unknown, d0Xloc: unknown, args: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  return xaBeX64EmitXmmBinopEx(
    (al_equal(opstr, "l.fmin") ? 184n : 185n),
    d0Xloc,
    nth(0n, args),
    nth(1n, args),
    locMap,
    vmap,
    fr,
    dataMap,
    st,
    "f64",
    null,
    null
  );
}

