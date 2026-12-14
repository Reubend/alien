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

/** Whether an AIR type is a vector wider than 16 bytes (a 256-bit AVX value). */
export function xaBeX64WideTyP(ty: unknown): unknown {
  return al_bool((xaBeX64VBytes(ty) > 16n));
}

/** Whether any operand is a 256-bit vector: an `imm-type` payload, or a variable whose declared type is one. */
export function xaBeX64WideOpsP(ops: unknown, valtbl: unknown): unknown {
  if ((!pairp(ops))) {
    return null;
  } else if (al_truthy((() => {
    const op = head(ops);
    return (
      pairp(op)
        ? al_or(
          (al_eq(xaAirVOpTag(op), sym("imm-type")) ? xaBeX64WideTyP(xaAirVOpArg1(op)) : null),
          () => (al_eq(xaAirVOpTag(op), sym("var")) ? xaBeX64WideTyP(xaAirVOpType(op, valtbl)) : null)
        )
        : null
    );
  })())) {
    return true;
  } else {
    return xaBeX64WideOpsP(tail(ops), valtbl);
  }
}

/** Whether any parameter entry has a 256-bit vector type. */
export function xaBeX64WideParamsP(ps: unknown): unknown {
  if ((!pairp(ps))) {
    return null;
  } else if (al_truthy(xaBeX64WideTyP(xaAirVParamType(head(ps))))) {
    return true;
  } else {
    return xaBeX64WideParamsP(tail(ps));
  }
}

/** Whether any type of a list is a 256-bit vector. */
export function xaBeX64WideTysP(ts: unknown): unknown {
  if ((!pairp(ts))) {
    return null;
  } else if (al_truthy(xaBeX64WideTyP(head(ts)))) {
    return true;
  } else {
    return xaBeX64WideTysP(tail(ts));
  }
}

/** Whether any (name type) destination has a 256-bit vector type. */
export function xaBeX64WideDstsP(ds: unknown): unknown {
  if ((!pairp(ds))) {
    return null;
  } else if (al_truthy(xaBeX64WideTyP(xaAirVDstType(head(ds))))) {
    return true;
  } else {
    return xaBeX64WideDstsP(tail(ds));
  }
}

/** Whether an AIR-L instruction op transfers values through the call ABI (arguments in registers or gs:[512..]). */
export function xaBeX64CallOpP(opstr: unknown): unknown {
  return (
    al_equal(opstr, "call") ||
    (
      al_equal(opstr, "call.u") ||
      (
        al_equal(opstr, "call.rt") ||
        (
          al_equal(opstr, "call.clo") ||
          (
            al_equal(opstr, "call.ext") ||
            (al_equal(opstr, "call.ext.raw") || al_equal(opstr, "h.mv.call"))
          )
        )
      )
    )
  );
}

/**
 * Names the first place where air-fn would pass a 256-bit vector across a function boundary (a parameter, a return
 * type, a call argument or result, a tail-call or return operand), or returns nil. The SysV parameter, return and
 * overflow-slot lowering moves at most 128 bits per SIMD value, so such code fails closed (256-bit values are
 * leaf-local: register-resident inside one function, crossing only block edges).
 */
export function xaBeX64WideAbiSite(airFn: unknown): unknown {
  const valtbl = xaAirFnValtbl(airFn);
  const blks = xaAirFnBlocks(airFn);
  if (al_truthy(xaBeX64WideParamsP(xaAirFnParams(airFn)))) {
    return "a parameter";
  } else if (al_truthy(xaBeX64WideTysP(xaAirFnRets(airFn)))) {
    return "a return value";
  } else {
    return xaBeX64WideAbiBlks(blks, 0n, xaAirVNblks(blks), valtbl);
  }
}

/** Scans blocks b..nb-1 for a call, tail-call or return that would carry a 256-bit vector; returns its description. */
export function xaBeX64WideAbiBlks(blks: unknown, b: unknown, nb: unknown, valtbl: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const blk = xaAirVBlkAt(blks, b);
    const insts = xaAirBlkInsts(blk);
    const hit = xaBeX64WideAbiInsts(insts, 0n, xaAirVNinsts(insts), valtbl);
    const tm = xaAirBlkTerm(blk);
    const top = ((!(tm === null)) ? al_str(xaAirTermOp(tm)) : "");
    if ((!(hit === null))) {
      return hit;
    } else if (((al_equal(top, "ret") || al_truthy(xaAirVTailcallOpP(top))) &&
      al_truthy(xaBeX64WideOpsP(xaAirTermArgs(tm), valtbl)))) {
      return ("a " + (top + " operand"));
    } else {
      return xaBeX64WideAbiBlks(blks, al_wrap((b + 1n)), nb, valtbl);
    }
  }
}

/** Scans instructions i..n-1 for a call whose argument or result is a 256-bit vector; returns its description. */
export function xaBeX64WideAbiInsts(insts: unknown, i: unknown, n: unknown, valtbl: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = xaAirVInstAt(insts, i);
    const opstr = al_str(xaAirInstOp(ins));
    if ((al_truthy(xaBeX64CallOpP(opstr)) &&
      (al_truthy(xaBeX64WideDstsP(xaAirInstDsts(ins))) ||
        al_truthy(xaBeX64WideOpsP(xaAirInstArgs(ins), valtbl))))) {
      return ("a " + (opstr + " argument or result"));
    } else {
      return xaBeX64WideAbiInsts(insts, al_wrap((i + 1n)), n, valtbl);
    }
  }
}

/** Check whether an `l.cas` AIR-L instruction operates on a full 64-bit word (not sub-64-bit). */
export function xaBeX64Cas64P(ins: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const dsts = xaAirInstDsts(ins);
  const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
  const mty = (al_truthy(hasTy) ? al_str(xaAirVOpArg1(head(args))) : (pairp(dsts) ? al_str(xaAirVDstType(head(dsts))) : "i64"));
  return al_bool((!(al_equal(mty, "b1") ||
    al_equal(mty, "i8") ||
    al_equal(mty, "i16") ||
    al_equal(mty, "i32") ||
    al_equal(mty, "f32"))));
}

/**
 * Emit a 64-bit `lock cmpxchg` and store the previous value to `d0-xloc`, leaving ZF=1 on success.
 * Uses direct `[base+off]` addressing and avoids `tmp0` temp-save spills when `base`/`new` are in non-RAX GPRs.
 */
export function xaBeX64EmitCas64Core(d0Xloc: unknown, opBase: unknown, opOff: unknown, opOld: unknown, opNew: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const bg = (
    al_eq(xaAirVOpTag(opBase), sym("var"))
      ? xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(opBase), locMap, vmap, fr))
      : -1n
  );
  const offImm = (
    (al_eq(xaAirVOpTag(opOff), sym("imm-i")) && al_truthy(xaBeX64I32Fits(xaAirVOpArg1(opOff))))
      ? xaAirVOpArg1(opOff)
      : null
  );
  const ng = (
    al_eq(xaAirVOpTag(opNew), sym("var"))
      ? xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(opNew), locMap, vmap, fr))
      : -1n
  );
  const directBaseP = (
    al_bool((bg >= 0n)) &&
    (
      al_bool((!(bg === 0n))) &&
      (
        al_bool((!(bg === 4n))) &&
        (
          al_bool((!(bg === 5n))) &&
          (
            al_bool((!(bg === 11n))) &&
            (al_bool((!(bg === 12n))) && (al_bool((!(bg === 13n))) && al_bool((!(offImm === null)))))
          )
        )
      )
    )
  );
  const directNewP = (al_bool((ng >= 0n)) && (al_bool((!(ng === 0n))) && al_bool((!(ng === 11n)))));
  if ((al_truthy(directBaseP) && al_truthy(directNewP))) {
    const __th_1 = st;
    const __th_2 = xaBeX64LoadOpGpr(opOld, 0n, locMap, vmap, fr, null, dataMap, __th_1);
    const __th_3 = xaBeX64Emit([74n, bg, offImm, ng], __th_2);
    return xaBeX64StoreGpr(d0Xloc, 0n, __th_3);
  } else if (al_truthy(directBaseP)) {
    const __th_1 = st;
    const __th_2 = xaBeX64LoadOpGpr(opNew, 11n, locMap, vmap, fr, null, dataMap, __th_1);
    const __th_3 = xaBeX64LoadOpGpr(opOld, 0n, locMap, vmap, fr, null, dataMap, __th_2);
    const __th_4 = xaBeX64Emit([74n, bg, offImm, 11n], __th_3);
    return xaBeX64StoreGpr(d0Xloc, 0n, __th_4);
  } else if (al_truthy(directNewP)) {
    const __th_1 = st;
    const __th_2 = xaBeX64EmitAddrAdd(11n, opBase, opOff, locMap, vmap, fr, dataMap, __th_1);
    const __th_3 = xaBeX64LoadOpGpr(opOld, 0n, locMap, vmap, fr, null, dataMap, __th_2);
    const __th_4 = xaBeX64Emit([74n, 11n, 0n, ng], __th_3);
    return xaBeX64StoreGpr(d0Xloc, 0n, __th_4);
  } else {
    const og = (
      al_eq(xaAirVOpTag(opOld), sym("var"))
        ? xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(opOld), locMap, vmap, fr))
        : -1n
    );
    const t0 = xaBeX64PickGprTemp(((og >= 0n) ? [0n, og] : [0n]));
    const tmp0 = xaBeX64FrTmp0(fr);
    const __th_1 = st;
    const __th_2 = xaBeX64Emit([3n, 5n, tmp0, t0], __th_1);
    const __th_3 = xaBeX64EmitAddrAdd(11n, opBase, opOff, locMap, vmap, fr, dataMap, __th_2);
    const __th_4 = xaBeX64LoadOpGpr(opNew, t0, locMap, vmap, fr, null, dataMap, __th_3);
    const __th_5 = xaBeX64LoadOpGpr(opOld, 0n, locMap, vmap, fr, null, dataMap, __th_4);
    const __th_6 = xaBeX64Emit([74n, 11n, 0n, t0], __th_5);
    const __th_7 = xaBeX64Emit([2n, t0, 5n, tmp0], __th_6);
    return xaBeX64StoreGpr(d0Xloc, 0n, __th_7);
  }
}

/** Lower a single instruction for callers that do not already have its decoded opcode. */
export function xaBeX64LowerInst(ins: unknown, ipos: unknown, airFn: unknown, ctx: unknown, st: unknown): unknown {
  const op0 = xaAirInstOp(ins);
  const opstr = (stringp(op0) ? op0 : al_str(op0));
  const n = al_len(opstr);
  const c0 = ((n > 0n) ? al_at(opstr, 0n) : 0n);
  const c2 = ((n > 2n) ? al_at(opstr, 2n) : 0n);
  return xaBeX64LowerInstOp(ins, ipos, airFn, ctx, st, opstr, c0, c2);
}

/** Dispatch on the first opcode byte without re-reading the AIR instruction in the block hot loop. */
export function xaBeX64LowerInstOp(ins: unknown, ipos: unknown, airFn: unknown, ctx: readonly unknown[], st: unknown, opstr: unknown, c0: unknown, c2: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const dsts = xaAirInstDsts(ins);
  const dataMap = al_vec_ref(ctx, 1n);
  const locMap = al_vec_ref(ctx, 2n);
  const vmap = al_vec_ref(ctx, 3n);
  const fr = al_vec_ref(ctx, 4n);
  const valtbl = xaAirFnValtbl(airFn);
  const hasD0 = pairp(dsts);
  const d0 = (al_truthy(hasD0) ? head(dsts) : null);
  const d0Ty = (al_truthy(hasD0) ? xaAirVDstType(d0) : "val");
  const d0Xloc = (al_truthy(hasD0) ? xaBeX64VregLoc(xaAirVDstName(d0), locMap, vmap, fr) : null);
  if ((c0 === 99n)) {
    return xaBeX64LowerInstOpC(
      ins,
      ipos,
      airFn,
      ctx,
      st,
      opstr,
      c0,
      c2,
      args,
      dsts,
      dataMap,
      locMap,
      vmap,
      fr,
      valtbl,
      hasD0,
      d0,
      d0Ty,
      d0Xloc
    );
  } else if ((c0 === 104n)) {
    return xaBeX64LowerInstOpH(ins, ipos, airFn, ctx, st, opstr, c0, c2, args, dsts, dataMap, locMap, vmap, fr, valtbl, hasD0, d0, d0Ty, d0Xloc);
  } else if ((c0 === 118n)) {
    return xaBeX64LowerInstOpV(ins, ipos, airFn, ctx, st, opstr, c0, c2, args, dsts, dataMap, locMap, vmap, fr, valtbl, hasD0, d0, d0Ty, d0Xloc);
  } else if ((c0 === 108n)) {
    switch (c2) {
      case 108n:
      {
        return xaBeX64LowerInstOpLl(ins, ipos, airFn, ctx, st, opstr, c0, c2, args, dsts, dataMap, locMap, vmap, fr, valtbl, hasD0, d0, d0Ty, d0Xloc);
      }
      case 97n:
      {
        return xaBeX64LowerInstOpLa(ins, ipos, airFn, ctx, st, opstr, c0, c2, args, dsts, dataMap, locMap, vmap, fr, valtbl, hasD0, d0, d0Ty, d0Xloc);
      }
      case 115n:
      {
        return xaBeX64LowerInstOpLs(ins, ipos, airFn, ctx, st, opstr, c0, c2, args, dsts, dataMap, locMap, vmap, fr, valtbl, hasD0, d0, d0Ty, d0Xloc);
      }
      case 118n:
      {
        if ((al_equal(opstr, "l.val.bits") || al_equal(opstr, "l.val.from.i64"))) {
          return xaBeX64MoveOpToXloc(d0Xloc, head(args), locMap, vmap, fr, null, dataMap, st);
        } else {
          throw new Error(("Unsupported AIR-L instruction in xa_be_x64: " + opstr));
        }
      }
      case 116n:
      {
        return xaBeX64LowerInstOpLt(ins, ipos, airFn, ctx, st, opstr, c0, c2, args, dsts, dataMap, locMap, vmap, fr, valtbl, hasD0, d0, d0Ty, d0Xloc);
      }
      case 101n:
      {
        if (al_equal(opstr, "l.eq")) {
          return xaBeX64EmitCmpB1("e", d0Xloc, nth(0n, args), nth(1n, args), locMap, vmap, fr, dataMap, st);
        } else {
          throw new Error(("Unsupported AIR-L instruction in xa_be_x64: " + opstr));
        }
      }
      case 110n:
      {
        return xaBeX64LowerInstOpLn(ins, ipos, airFn, ctx, st, opstr, c0, c2, args, dsts, dataMap, locMap, vmap, fr, valtbl, hasD0, d0, d0Ty, d0Xloc);
      }
      case 112n:
      {
        return xaBeX64LowerInstOpLp(ins, ipos, airFn, ctx, st, opstr, c0, c2, args, dsts, dataMap, locMap, vmap, fr, valtbl, hasD0, d0, d0Ty, d0Xloc);
      }
      case 103n:
      {
        if (al_equal(opstr, "l.gt")) {
          return xaBeX64EmitCmpB1("g", d0Xloc, nth(0n, args), nth(1n, args), locMap, vmap, fr, dataMap, st);
        } else if (al_equal(opstr, "l.ge")) {
          return xaBeX64EmitCmpB1("ge", d0Xloc, nth(0n, args), nth(1n, args), locMap, vmap, fr, dataMap, st);
        } else {
          throw new Error(("Unsupported AIR-L instruction in xa_be_x64: " + opstr));
        }
      }
      case 117n:
      {
        return xaBeX64LowerInstOpLu(ins, ipos, airFn, ctx, st, opstr, c0, c2, args, dsts, dataMap, locMap, vmap, fr, valtbl, hasD0, d0, d0Ty, d0Xloc);
      }
      case 122n:
      {
        return xaBeX64LowerInstOpLz(ins, ipos, airFn, ctx, st, opstr, c0, c2, args, dsts, dataMap, locMap, vmap, fr, valtbl, hasD0, d0, d0Ty, d0Xloc);
      }
      case 111n:
      {
        if (al_equal(opstr, "l.or")) {
          return xaBeX64EmitAluGpr(
            25n,
            32n,
            d0Xloc,
            nth(0n, args),
            nth(1n, args),
            al_str(d0Ty),
            locMap,
            vmap,
            fr,
            dataMap,
            st
          );
        } else {
          throw new Error(("Unsupported AIR-L instruction in xa_be_x64: " + opstr));
        }
      }
      case 120n:
      {
        return xaBeX64LowerInstOpLx(ins, ipos, airFn, ctx, st, opstr, c0, c2, args, dsts, dataMap, locMap, vmap, fr, valtbl, hasD0, d0, d0Ty, d0Xloc);
      }
      case 109n:
      {
        return xaBeX64LowerInstOpLm(ins, ipos, airFn, ctx, st, opstr, c0, c2, args, dsts, dataMap, locMap, vmap, fr, valtbl, hasD0, d0, d0Ty, d0Xloc);
      }
      case 102n:
      {
        return xaBeX64LowerInstOpLf(ins, ipos, airFn, ctx, st, opstr, c0, c2, args, dsts, dataMap, locMap, vmap, fr, valtbl, hasD0, d0, d0Ty, d0Xloc);
      }
      case 99n:
      {
        return xaBeX64LowerInstOpLc(ins, ipos, airFn, ctx, st, opstr, c0, c2, args, dsts, dataMap, locMap, vmap, fr, valtbl, hasD0, d0, d0Ty, d0Xloc);
      }
      case 104n:
      {
        if (al_equal(opstr, "l.hp.get")) {
          return xaBeX64StoreGpr(d0Xloc, 12n, st);
        } else if (al_equal(opstr, "l.hp.set")) {
          return xaBeX64LoadOpGpr(head(args), 12n, locMap, vmap, fr, null, dataMap, st);
        } else if (al_equal(opstr, "l.hl.get")) {
          return xaBeX64StoreGpr(d0Xloc, 13n, st);
        } else if (al_equal(opstr, "l.hl.set")) {
          return xaBeX64LoadOpGpr(head(args), 13n, locMap, vmap, fr, null, dataMap, st);
        } else {
          throw new Error(("Unsupported AIR-L instruction in xa_be_x64: " + opstr));
        }
      }
      case 105n:
      {
        if (al_equal(opstr, "l.i64.to.ptr")) {
          return xaBeX64MoveOpToXloc(d0Xloc, head(args), locMap, vmap, fr, null, dataMap, st);
        } else if (al_equal(opstr, "l.icache.flush")) {
          return st;
        } else if (al_equal(opstr, "l.isa")) {
          return xaBeX64LowerIsa(ins, dsts, args, locMap, vmap, fr, dataMap, st);
        } else {
          throw new Error(("Unsupported AIR-L instruction in xa_be_x64: " + opstr));
        }
      }
      case 98n:
      {
        return xaBeX64LowerInstOpLb(ins, ipos, airFn, ctx, st, opstr, c0, c2, args, dsts, dataMap, locMap, vmap, fr, valtbl, hasD0, d0, d0Ty, d0Xloc);
      }
      case 114n:
      {
        return xaBeX64LowerInstOpLr(ins, ipos, airFn, ctx, st, opstr, c0, c2, args, dsts, dataMap, locMap, vmap, fr, valtbl, hasD0, d0, d0Ty, d0Xloc);
      }
      default:
      {
        throw new Error(("Unsupported AIR-L instruction in xa_be_x64: " + opstr));
      }
    }
  } else {
    throw new Error(("Unsupported AIR-L instruction in xa_be_x64: " + opstr));
  }
}

/** Map a symbolic Linux x86-64 syscall name (read, mmap, statx, close_range, etc.) to its ABI syscall number. */
export function xaBeX64SysNum(sname: unknown): unknown {
  if (al_equal(sname, "read")) {
    return 0n;
  } else if (al_equal(sname, "write")) {
    return 1n;
  } else if (al_equal(sname, "open")) {
    return 2n;
  } else if (al_equal(sname, "close")) {
    return 3n;
  } else if (al_equal(sname, "stat")) {
    return 4n;
  } else if (al_equal(sname, "fstat")) {
    return 5n;
  } else if (al_equal(sname, "lstat")) {
    return 6n;
  } else if (al_equal(sname, "poll")) {
    return 7n;
  } else if (al_equal(sname, "lseek")) {
    return 8n;
  } else if (al_equal(sname, "mmap")) {
    return 9n;
  } else if (al_equal(sname, "mprotect")) {
    return 10n;
  } else if (al_equal(sname, "munmap")) {
    return 11n;
  } else if (al_equal(sname, "madvise")) {
    return 28n;
  } else if (al_equal(sname, "mlock")) {
    return 149n;
  } else if (al_equal(sname, "brk")) {
    return 12n;
  } else if (al_equal(sname, "rt_sigaction")) {
    return 13n;
  } else if (al_equal(sname, "ioctl")) {
    return 16n;
  } else if (al_equal(sname, "pread64")) {
    return 17n;
  } else if (al_equal(sname, "pwrite64")) {
    return 18n;
  } else if (al_equal(sname, "pipe")) {
    return 22n;
  } else if (al_equal(sname, "sched_yield")) {
    return 24n;
  } else if (al_equal(sname, "dup")) {
    return 32n;
  } else if (al_equal(sname, "dup2")) {
    return 33n;
  } else if (al_equal(sname, "nanosleep")) {
    return 35n;
  } else if (al_equal(sname, "getpid")) {
    return 39n;
  } else if (al_equal(sname, "socket")) {
    return 41n;
  } else if (al_equal(sname, "connect")) {
    return 42n;
  } else if (al_equal(sname, "accept")) {
    return 43n;
  } else if (al_equal(sname, "sendto")) {
    return 44n;
  } else if (al_equal(sname, "recvfrom")) {
    return 45n;
  } else if (al_equal(sname, "shutdown")) {
    return 48n;
  } else if (al_equal(sname, "bind")) {
    return 49n;
  } else if (al_equal(sname, "listen")) {
    return 50n;
  } else if (al_equal(sname, "setsockopt")) {
    return 54n;
  } else if (al_equal(sname, "getsockopt")) {
    return 55n;
  } else if (al_equal(sname, "clone")) {
    return 56n;
  } else if (al_equal(sname, "fork")) {
    return 57n;
  } else if (al_equal(sname, "execve")) {
    return 59n;
  } else if (al_equal(sname, "exit")) {
    return 60n;
  } else if (al_equal(sname, "wait4")) {
    return 61n;
  } else if (al_equal(sname, "kill")) {
    return 62n;
  } else if (al_equal(sname, "fcntl")) {
    return 72n;
  } else if (al_equal(sname, "flock")) {
    return 73n;
  } else if (al_equal(sname, "fsync")) {
    return 74n;
  } else if (al_equal(sname, "fdatasync")) {
    return 75n;
  } else if (al_equal(sname, "io_uring_setup")) {
    return 425n;
  } else if (al_equal(sname, "io_uring_enter")) {
    return 426n;
  } else if (al_equal(sname, "ftruncate")) {
    return 77n;
  } else if (al_equal(sname, "fallocate")) {
    return 285n;
  } else if (al_equal(sname, "getcwd")) {
    return 79n;
  } else if (al_equal(sname, "chdir")) {
    return 80n;
  } else if (al_equal(sname, "rename")) {
    return 82n;
  } else if (al_equal(sname, "mkdir")) {
    return 83n;
  } else if (al_equal(sname, "rmdir")) {
    return 84n;
  } else if (al_equal(sname, "unlink")) {
    return 87n;
  } else if (al_equal(sname, "readlink")) {
    return 89n;
  } else if (al_equal(sname, "chmod")) {
    return 90n;
  } else if (al_equal(sname, "fchmod")) {
    return 91n;
  } else if (al_equal(sname, "umask")) {
    return 95n;
  } else if (al_equal(sname, "getrlimit")) {
    return 97n;
  } else if (al_equal(sname, "getuid")) {
    return 102n;
  } else if (al_equal(sname, "getgid")) {
    return 104n;
  } else if (al_equal(sname, "geteuid")) {
    return 107n;
  } else if (al_equal(sname, "getegid")) {
    return 108n;
  } else if (al_equal(sname, "setpgid")) {
    return 109n;
  } else if (al_equal(sname, "waitid")) {
    return 247n;
  } else if (al_equal(sname, "getppid")) {
    return 110n;
  } else if (al_equal(sname, "prctl")) {
    return 157n;
  } else if (al_equal(sname, "arch_prctl")) {
    return 158n;
  } else if (al_equal(sname, "gettid")) {
    return 186n;
  } else if (al_equal(sname, "futex")) {
    return 202n;
  } else if (al_equal(sname, "getdents64")) {
    return 217n;
  } else if (al_equal(sname, "clock_gettime")) {
    return 228n;
  } else if (al_equal(sname, "exit_group")) {
    return 231n;
  } else if (al_equal(sname, "openat")) {
    return 257n;
  } else if (al_equal(sname, "mkdirat")) {
    return 258n;
  } else if (al_equal(sname, "newfstatat")) {
    return 262n;
  } else if (al_equal(sname, "unlinkat")) {
    return 263n;
  } else if (al_equal(sname, "renameat")) {
    return 264n;
  } else if (al_equal(sname, "readlinkat")) {
    return 267n;
  } else if (al_equal(sname, "fchmodat")) {
    return 268n;
  } else if (al_equal(sname, "ppoll")) {
    return 271n;
  } else if (al_equal(sname, "accept4")) {
    return 288n;
  } else if (al_equal(sname, "dup3")) {
    return 292n;
  } else if (al_equal(sname, "pipe2")) {
    return 293n;
  } else if (al_equal(sname, "prlimit64")) {
    return 302n;
  } else if (al_equal(sname, "renameat2")) {
    return 316n;
  } else if (al_equal(sname, "seccomp")) {
    return 317n;
  } else if (al_equal(sname, "getrandom")) {
    return 318n;
  } else if (al_equal(sname, "statx")) {
    return 332n;
  } else if (al_equal(sname, "close_range")) {
    return 436n;
  } else {
    return null;
  }
}

/** `l.r*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap. */
export function xaBeX64LowerInstOpLr(ins: unknown, ipos: unknown, airFn: unknown, ctx: unknown, st: unknown, opstr: unknown, c0: unknown, c2: unknown, args: unknown, dsts: unknown, dataMap: unknown, locMap: unknown, vmap: unknown, fr: unknown, valtbl: unknown, hasD0: unknown, d0: unknown, d0Ty: unknown, d0Xloc: unknown): unknown {
  if (al_equal(opstr, "l.rotr32")) {
    const dg = xaBeX64OpGprId(d0Xloc);
    const rD = (((dg >= 0n) && (!(dg === 1n))) ? dg : 11n);
    const dty = al_str(d0Ty);
    const wrapTy = (al_equal(dty, "i32") ? "i32" : "i64");
    if (al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i"))) {
      const ri = ((dg >= 0n) ? dg : 11n);
      const __th_1 = st;
      const __th_2 = xaBeX64LoadOpGpr(nth(0n, args), ri, locMap, vmap, fr, null, dataMap, __th_1);
      const __th_3 = xaBeX64Emit([137n, ri, al_mod(xaAirVOpArg1(nth(1n, args)), 32n)], __th_2);
      const __th_4 = xaBeX64WrapRegWidth(ri, wrapTy, true, __th_3);
      return xaBeX64StoreGpr(d0Xloc, ri, __th_4);
    } else {
      const aXloc = (
        al_eq(xaAirVOpTag(nth(0n, args)), sym("var"))
          ? xaBeX64VregLoc(xaAirVOpArg1(nth(0n, args)), locMap, vmap, fr)
          : null
      );
      const bXloc = (
        al_eq(xaAirVOpTag(nth(1n, args)), sym("var"))
          ? xaBeX64VregLoc(xaAirVOpArg1(nth(1n, args)), locMap, vmap, fr)
          : null
      );
      const ag = ((aXloc === null) ? -1n : xaBeX64OpGprId(aXloc));
      const bg = ((bXloc === null) ? -1n : xaBeX64OpGprId(bXloc));
      const f0 = ((bg >= 0n) ? [rD, 1n, bg] : [rD, 1n]);
      const forb = ((ag >= 0n) ? cons(ag, f0) : f0);
      const t0 = xaBeX64PickGprTemp(forb);
      const tmp0 = xaBeX64FrTmp0(fr);
      const tmp1 = xaBeX64FrTmp1(fr);
      const needSaveRcx = al_bool((!(dg === 1n)));
      const s0 = xaBeX64Emit([3n, 5n, tmp0, t0], st);
      const s1 = (al_truthy(needSaveRcx) ? xaBeX64Emit([3n, 5n, tmp1, 1n], s0) : s0);
      const s2 = (() => {
        const __th_1 = s1;
        const __th_2 = xaBeX64LoadOpGpr(nth(0n, args), t0, locMap, vmap, fr, null, dataMap, __th_1);
        const __th_3 = xaBeX64Emit([56n, t0, t0], __th_2);
        const __th_4 = xaBeX64LoadOpGpr(nth(1n, args), 1n, locMap, vmap, fr, null, dataMap, __th_3);
        const __th_5 = xaBeX64Emit([31n, 1n, 31n], __th_4);
        const __th_6 = xaBeX64Emit([1n, rD, t0], __th_5);
        const __th_7 = xaBeX64Emit([58n, rD], __th_6);
        const __th_8 = xaBeX64Emit([61n, 1n], __th_7);
        const __th_9 = xaBeX64Emit([11n, 1n, 32n], __th_8);
        const __th_10 = xaBeX64Emit([31n, 1n, 31n], __th_9);
        const __th_11 = xaBeX64Emit([57n, t0], __th_10);
        const __th_12 = xaBeX64Emit([56n, t0, t0], __th_11);
        const __th_13 = xaBeX64Emit([25n, rD, t0], __th_12);
        return xaBeX64WrapRegWidth(rD, wrapTy, true, __th_13);
      })();
      const s3 = (al_truthy(needSaveRcx) ? xaBeX64Emit([2n, 1n, 5n, tmp1], s2) : s2);
      const __th_1 = s3;
      const __th_2 = xaBeX64Emit([2n, t0, 5n, tmp0], __th_1);
      return xaBeX64StoreGpr(d0Xloc, rD, __th_2);
    }
  } else {
    throw new Error(("Unsupported AIR-L instruction in xa_be_x64: " + opstr));
  }
}

/** `l.b*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap. */
export function xaBeX64LowerInstOpLb(ins: unknown, ipos: unknown, airFn: unknown, ctx: unknown, st: unknown, opstr: unknown, c0: unknown, c2: unknown, args: unknown, dsts: unknown, dataMap: unknown, locMap: unknown, vmap: unknown, fr: unknown, valtbl: unknown, hasD0: unknown, d0: unknown, d0Ty: unknown, d0Xloc: unknown): unknown {
  if (al_equal(opstr, "l.bitcast")) {
    const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
    const srcOp = (al_truthy(hasTy) ? nth(1n, args) : head(args));
    const dty = al_str(d0Ty);
    if ((al_equal(dty, "f64") &&
      (xaBeX64OpXmmId(d0Xloc) >= 0n) &&
      (al_eq(xaAirVOpTag(srcOp), sym("imm-i")) || al_eq(xaAirVOpTag(srcOp), sym("imm-f"))))) {
      const a1 = xaAirVOpArg1(srcOp);
      const bits = (al_eq(xaAirVOpTag(srcOp), sym("imm-f")) ? xaBeA64ImmFBits(a1) : a1);
      return xaBeX64EmitF64BitsXmm(bits, xaBeX64OpXmmId(d0Xloc), st);
    } else if ((al_equal(dty, "f32") && al_eq(xaAirVOpTag(srcOp), sym("imm-f")))) {
      const dx = xaBeX64OpXmmId(d0Xloc);
      const tx = ((dx >= 0n) ? dx : xaBeX64PickXmmTemp(fr, null));
      const tmp0 = xaBeX64FrTmp0(fr);
      const s0 = ((dx < 0n) ? xaBeX64EmitXmmTmpSave(fr, 5n, tmp0, tx, st) : st);
      const s1 = (() => {
        const __th_1 = s0;
        const __th_2 = xaBeX64LoadOpXmmTyped(srcOp, "f32", tx, locMap, vmap, fr, dataMap, __th_1);
        return xaBeX64StoreXmm(d0Xloc, tx, fr, __th_2);
      })();
      if ((dx < 0n)) {
        return xaBeX64EmitXmmTmpRest(fr, tx, 5n, tmp0, s1);
      } else {
        return s1;
      }
    } else if (al_equal(dty, "i32")) {
      const s1 = xaBeX64MoveOpToXloc(d0Xloc, srcOp, locMap, vmap, fr, null, dataMap, st);
      const dg = xaBeX64OpGprId(d0Xloc);
      if ((dg >= 0n)) {
        return xaBeX64WrapRegWidth(dg, "i32", true, s1);
      } else {
        const __th_1 = s1;
        const __th_2 = xaBeX64LoadGpr(d0Xloc, 11n, __th_1);
        const __th_3 = xaBeX64WrapRegWidth(11n, "i32", true, __th_2);
        return xaBeX64StoreGpr(d0Xloc, 11n, __th_3);
      }
    } else {
      return xaBeX64MoveOpToXloc(d0Xloc, srcOp, locMap, vmap, fr, null, dataMap, st);
    }
  } else if (al_equal(opstr, "l.bswap")) {
    const rD = ((xaBeX64OpGprId(d0Xloc) >= 0n) ? xaBeX64OpGprId(d0Xloc) : 11n);
    const dty = al_str(d0Ty);
    if (al_equal(dty, "i8")) {
      const __th_1 = st;
      const __th_2 = xaBeX64LoadOpGpr(head(args), rD, locMap, vmap, fr, null, dataMap, __th_1);
      const __th_3 = xaBeX64WrapRegWidth(rD, "i8", true, __th_2);
      return xaBeX64StoreGpr(d0Xloc, rD, __th_3);
    } else if (al_equal(dty, "i16")) {
      const __th_1 = st;
      const __th_2 = xaBeX64LoadOpGpr(head(args), rD, locMap, vmap, fr, null, dataMap, __th_1);
      const __th_3 = xaBeX64Emit([138n, rD], __th_2);
      const __th_4 = xaBeX64Emit([35n, rD, 16n], __th_3);
      const __th_5 = xaBeX64WrapRegWidth(rD, "i16", true, __th_4);
      return xaBeX64StoreGpr(d0Xloc, rD, __th_5);
    } else if (al_equal(dty, "i32")) {
      const __th_1 = st;
      const __th_2 = xaBeX64LoadOpGpr(head(args), rD, locMap, vmap, fr, null, dataMap, __th_1);
      const __th_3 = xaBeX64Emit([138n, rD], __th_2);
      const __th_4 = xaBeX64WrapRegWidth(rD, "i32", true, __th_3);
      return xaBeX64StoreGpr(d0Xloc, rD, __th_4);
    } else {
      const __th_1 = st;
      const __th_2 = xaBeX64LoadOpGpr(head(args), rD, locMap, vmap, fr, null, dataMap, __th_1);
      const __th_3 = xaBeX64Emit([207n, rD], __th_2);
      return xaBeX64StoreGpr(d0Xloc, rD, __th_3);
    }
  } else {
    throw new Error(("Unsupported AIR-L instruction in xa_be_x64: " + opstr));
  }
}

/** `l.c*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap. */
export function xaBeX64LowerInstOpLc(ins: unknown, ipos: unknown, airFn: unknown, ctx: unknown, st: unknown, opstr: unknown, c0: unknown, c2: unknown, args: unknown, dsts: unknown, dataMap: unknown, locMap: unknown, vmap: unknown, fr: unknown, valtbl: unknown, hasD0: unknown, d0: unknown, d0Ty: unknown, d0Xloc: unknown): unknown {
  if (al_equal(opstr, "l.clo.self")) {
    return st;
  } else if (al_equal(opstr, "l.ctz")) {
    const rD = ((xaBeX64OpGprId(d0Xloc) >= 0n) ? xaBeX64OpGprId(d0Xloc) : 11n);
    const opA = head(args);
    const ag = (
      al_eq(xaAirVOpTag(opA), sym("var"))
        ? xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(opA), locMap, vmap, fr))
        : -1n
    );
    const srcR = ((ag >= 0n) ? ag : 11n);
    const lzeroR = xaBeX64NewLbl(".Lctz0_", st);
    const lzero = head(lzeroR);
    const ldnR = xaBeX64NewLbl(".Lctzd_", tail(lzeroR));
    const ldn = head(ldnR);
    const st0 = (
      (srcR === ag)
        ? tail(ldnR)
        : xaBeX64LoadOpGpr(opA, 11n, locMap, vmap, fr, null, dataMap, tail(ldnR))
    );
    if (al_truthy(xaBeX64NzCtzP(ctx, d0))) {
      const __th_1 = ((rD === srcR) ? st0 : xaBeX64Emit([163n, rD, rD], st0));
      const __th_2 = xaBeX64Emit([189n, rD, srcR], __th_1);
      return xaBeX64StoreGpr(d0Xloc, rD, __th_2);
    } else if (((!(rD === 11n)) && (!(srcR === 11n)))) {
      const __th_1 = st0;
      const __th_2 = xaBeX64Emit([4n, 11n, 64n], __th_1);
      const __th_3 = xaBeX64Emit([78n, rD, srcR], __th_2);
      const __th_4 = xaBeX64Emit([76n, "e", rD, 11n], __th_3);
      return xaBeX64StoreGpr(d0Xloc, rD, __th_4);
    } else if ((!(rD === 11n))) {
      const __th_1 = st0;
      const __th_2 = xaBeX64Emit([4n, rD, 64n], __th_1);
      const __th_3 = xaBeX64Emit([78n, 11n, 11n], __th_2);
      const __th_4 = xaBeX64Emit([76n, "ne", rD, 11n], __th_3);
      return xaBeX64StoreGpr(d0Xloc, rD, __th_4);
    } else {
      const __th_1 = st0;
      const __th_2 = xaBeX64Emit([28n, srcR, srcR], __th_1);
      const __th_3 = xaBeX64Emit([5n, "e", lzero], __th_2);
      const __th_4 = xaBeX64Emit([78n, rD, srcR], __th_3);
      const __th_5 = xaBeX64Emit([7n, ldn], __th_4);
      const __th_6 = xaBeX64Emit([0n, lzero], __th_5);
      const __th_7 = xaBeX64Emit([4n, rD, 64n], __th_6);
      const __th_8 = xaBeX64Emit([0n, ldn], __th_7);
      return xaBeX64StoreGpr(d0Xloc, rD, __th_8);
    }
  } else if (al_equal(opstr, "l.clz")) {
    return xaBeX64EmitClzClean(d0Xloc, head(args), locMap, vmap, fr, dataMap, st);
  } else if (al_equal(opstr, "l.cvt.i64.f64")) {
    const dx = xaBeX64OpGprId(d0Xloc);
    const rD = ((dx >= 0n) ? dx : 11n);
    const sx = xaBeX64VOpXid(head(args), locMap, vmap, fr);
    const tx = xaBeX64PickXmmTemp(fr, null);
    const tmp0 = xaBeX64FrTmp0(fr);
    const s0 = (
      (sx >= 0n)
        ? xaBeX64Emit([93n, rD, sx], st)
        : (() => {
          const __th_1 = st;
          const __th_2 = xaBeX64EmitXmmTmpSave(fr, 5n, tmp0, tx, __th_1);
          const __th_3 = xaBeX64LoadOpXmm(head(args), tx, locMap, vmap, fr, dataMap, __th_2);
          const __th_4 = xaBeX64Emit([93n, rD, tx], __th_3);
          return xaBeX64EmitXmmTmpRest(fr, tx, 5n, tmp0, __th_4);
        })()
    );
    return xaBeX64StoreGpr(d0Xloc, rD, s0);
  } else if (al_equal(opstr, "l.cvt.f64.i64")) {
    const dx = xaBeX64OpXmmId(d0Xloc);
    const tx = ((dx >= 0n) ? dx : xaBeX64PickXmmTemp(fr, null));
    const tmp0 = xaBeX64FrTmp0(fr);
    const s0 = ((dx < 0n) ? xaBeX64EmitXmmTmpSave(fr, 5n, tmp0, tx, st) : st);
    const s1 = (() => {
      const __th_1 = s0;
      const __th_2 = xaBeX64LoadOpGpr(head(args), 11n, locMap, vmap, fr, null, dataMap, __th_1);
      const __th_3 = xaBeX64Emit([92n, tx, 11n], __th_2);
      return xaBeX64StoreXmm(d0Xloc, tx, fr, __th_3);
    })();
    if ((dx < 0n)) {
      return xaBeX64EmitXmmTmpRest(fr, tx, 5n, tmp0, s1);
    } else {
      return s1;
    }
  } else if (al_equal(opstr, "l.cvt.f32.f64")) {
    const dx = xaBeX64OpXmmId(d0Xloc);
    const tx = ((dx >= 0n) ? dx : xaBeX64PickXmmTemp(fr, null));
    const tmp0 = xaBeX64FrTmp0(fr);
    const s0 = ((dx < 0n) ? xaBeX64EmitXmmTmpSave(fr, 5n, tmp0, tx, st) : st);
    const s1 = (() => {
      const __th_1 = s0;
      const __th_2 = xaBeX64LoadOpXmm(head(args), tx, locMap, vmap, fr, dataMap, __th_1);
      const __th_3 = xaBeX64Emit([117n, tx, tx], __th_2);
      return xaBeX64StoreXmm(d0Xloc, tx, fr, __th_3);
    })();
    if ((dx < 0n)) {
      return xaBeX64EmitXmmTmpRest(fr, tx, 5n, tmp0, s1);
    } else {
      return s1;
    }
  } else if (al_equal(opstr, "l.cvt.f64.f32")) {
    const dx = xaBeX64OpXmmId(d0Xloc);
    const tx = ((dx >= 0n) ? dx : xaBeX64PickXmmTemp(fr, null));
    const tmp0 = xaBeX64FrTmp0(fr);
    const s0 = ((dx < 0n) ? xaBeX64EmitXmmTmpSave(fr, 5n, tmp0, tx, st) : st);
    const s1 = (() => {
      const __th_1 = s0;
      const __th_2 = xaBeX64LoadOpXmm(head(args), tx, locMap, vmap, fr, dataMap, __th_1);
      const __th_3 = xaBeX64Emit([116n, tx, tx], __th_2);
      return xaBeX64StoreXmm(d0Xloc, tx, fr, __th_3);
    })();
    if ((dx < 0n)) {
      return xaBeX64EmitXmmTmpRest(fr, tx, 5n, tmp0, s1);
    } else {
      return s1;
    }
  } else if (al_equal(opstr, "l.cas")) {
    const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
    const mty = (al_truthy(hasTy) ? al_str(xaAirVOpArg1(head(args))) : al_str(d0Ty));
    const rem = (al_truthy(hasTy) ? tail(args) : args);
    if ((al_equal(mty, "b1") ||
      al_equal(mty, "i8") ||
      al_equal(mty, "i16") ||
      al_equal(mty, "i32") ||
      al_equal(mty, "f32"))) {
      return xaBeX64EmitSub64Atomic("cas", mty, dsts, rem, locMap, vmap, fr, dataMap, st);
    } else {
      const s1 = xaBeX64EmitCas64Core(d0Xloc, nth(0n, rem), nth(1n, rem), nth(2n, rem), nth(3n, rem), locMap, vmap, fr, dataMap, st);
      if ((xaListLen(dsts) >= 2n)) {
        const d1Xloc = xaBeX64VregLoc(xaAirVDstName(nth(1n, dsts)), locMap, vmap, fr);
        const d1g = xaBeX64OpGprId(d1Xloc);
        if ((d1g >= 0n)) {
          const __th_1 = s1;
          const __th_2 = xaBeX64Emit([140n, "e", d1g], __th_1);
          return xaBeX64Emit([141n, d1g], __th_2);
        } else {
          const t0 = xaBeX64PickGprTemp([0n]);
          const tmp0 = xaBeX64FrTmp0(fr);
          const __th_1 = s1;
          const __th_2 = xaBeX64Emit([3n, 5n, tmp0, t0], __th_1);
          const __th_3 = xaBeX64Emit([140n, "e", t0], __th_2);
          const __th_4 = xaBeX64Emit([141n, t0], __th_3);
          const __th_5 = xaBeX64StoreGpr(d1Xloc, t0, __th_4);
          return xaBeX64Emit([2n, t0, 5n, tmp0], __th_5);
        }
      } else {
        return s1;
      }
    }
  } else if (al_equal(opstr, "l.cycles")) {
    const __th_1 = st;
    const __th_2 = xaBeX64Emit([68n], __th_1);
    const __th_3 = xaBeX64Emit([34n, 2n, 32n], __th_2);
    const __th_4 = xaBeX64Emit([25n, 0n, 2n], __th_3);
    return xaBeX64StoreGpr(d0Xloc, 0n, __th_4);
  } else if (al_equal(opstr, "l.cpu.has")) {
    return xaBeX64EmitCpuHas(d0Xloc, args, fr, st);
  } else {
    throw new Error(("Unsupported AIR-L instruction in xa_be_x64: " + opstr));
  }
}

/** `l.f*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap. */
export function xaBeX64LowerInstOpLf(ins: unknown, ipos: unknown, airFn: unknown, ctx: unknown, st: unknown, opstr: unknown, c0: unknown, c2: unknown, args: unknown, dsts: unknown, dataMap: unknown, locMap: unknown, vmap: unknown, fr: unknown, valtbl: unknown, hasD0: unknown, d0: unknown, d0Ty: unknown, d0Xloc: unknown): unknown {
  if (al_equal(opstr, "l.fix.word")) {
    if ((al_truthy(xaBeX64AttrFlagP(xaAirInstAttrs(ins), "tag0")) ||
      al_truthy(xaBeX64OpShl3P(head(args), airFn)))) {
      return xaBeX64MoveOpToXloc(d0Xloc, head(args), locMap, vmap, fr, null, dataMap, st);
    } else {
      const rD = ((xaBeX64OpGprId(d0Xloc) >= 0n) ? xaBeX64OpGprId(d0Xloc) : 11n);
      const __th_1 = st;
      const __th_2 = xaBeX64LoadOpGpr(head(args), rD, locMap, vmap, fr, null, dataMap, __th_1);
      const __th_3 = xaBeX64Emit([31n, rD, -8n], __th_2);
      return xaBeX64StoreGpr(d0Xloc, rD, __th_3);
    }
  } else if (al_equal(opstr, "l.fp.get")) {
    return xaBeX64StoreGpr(d0Xloc, 5n, st);
  } else if (al_equal(opstr, "l.fadd")) {
    const f32P = al_equal(al_str(d0Ty), "f32");
    return xaBeX64EmitXmmBinopEx(
      (al_truthy(f32P) ? 118n : 86n),
      d0Xloc,
      nth(0n, args),
      nth(1n, args),
      locMap,
      vmap,
      fr,
      dataMap,
      st,
      (al_truthy(f32P) ? "f32" : "f64"),
      null,
      null
    );
  } else if (al_equal(opstr, "l.fsub")) {
    const f32P = al_equal(al_str(d0Ty), "f32");
    return xaBeX64EmitXmmBinopEx(
      87n,
      d0Xloc,
      nth(0n, args),
      nth(1n, args),
      locMap,
      vmap,
      fr,
      dataMap,
      st,
      (al_truthy(f32P) ? "f32" : "f64"),
      f32P,
      null
    );
  } else if (al_equal(opstr, "l.fmul")) {
    const f32P = al_equal(al_str(d0Ty), "f32");
    return xaBeX64EmitXmmBinopEx(
      (al_truthy(f32P) ? 119n : 88n),
      d0Xloc,
      nth(0n, args),
      nth(1n, args),
      locMap,
      vmap,
      fr,
      dataMap,
      st,
      (al_truthy(f32P) ? "f32" : "f64"),
      null,
      null
    );
  } else if (al_equal(opstr, "l.fdiv")) {
    const f32P = al_equal(al_str(d0Ty), "f32");
    return xaBeX64EmitXmmBinopEx(
      89n,
      d0Xloc,
      nth(0n, args),
      nth(1n, args),
      locMap,
      vmap,
      fr,
      dataMap,
      st,
      (al_truthy(f32P) ? "f32" : "f64"),
      f32P,
      null
    );
  } else if (al_equal(opstr, "l.fsqrt")) {
    const f32P = al_equal(al_str(d0Ty), "f32");
    const ety = (al_truthy(f32P) ? "f32" : "f64");
    const dx = xaBeX64OpXmmId(d0Xloc);
    const tx = ((dx >= 0n) ? dx : xaBeX64PickXmmTemp(fr, null));
    const tmp0 = xaBeX64FrTmp0(fr);
    const s0 = ((dx < 0n) ? xaBeX64EmitXmmTmpSave(fr, 5n, tmp0, tx, st) : st);
    const s1 = xaBeX64LoadOpXmmTyped(head(args), ety, tx, locMap, vmap, fr, dataMap, s0);
    const s2 = (al_truthy(f32P) ? xaBeX64Emit([116n, tx, tx], s1) : s1);
    const s3 = xaBeX64Emit([90n, tx, tx], s2);
    const s4 = (al_truthy(f32P) ? xaBeX64Emit([117n, tx, tx], s3) : s3);
    const s5 = xaBeX64StoreXmm(d0Xloc, tx, fr, s4);
    if ((dx < 0n)) {
      return xaBeX64EmitXmmTmpRest(fr, tx, 5n, tmp0, s5);
    } else {
      return s5;
    }
  } else if ((al_equal(opstr, "l.ffloor") || al_equal(opstr, "l.fceil") || al_equal(opstr, "l.ftrunc"))) {
    const _req = xaBeX64FpxRequire(ins, "sse41");
    const imm = (al_equal(opstr, "l.ffloor") ? 9n : (al_equal(opstr, "l.fceil") ? 10n : 11n));
    const dx = xaBeX64OpXmmId(d0Xloc);
    const tx = ((dx >= 0n) ? dx : xaBeX64PickXmmTemp(fr, null));
    const tmp0 = xaBeX64FrTmp0(fr);
    const s0 = ((dx < 0n) ? xaBeX64EmitXmmTmpSave(fr, 5n, tmp0, tx, st) : st);
    const s1 = xaBeX64LoadOpXmmTyped(head(args), "f64", tx, locMap, vmap, fr, dataMap, s0);
    const s2 = xaBeX64Emit([262n, tx, tx, imm], s1);
    const s3 = xaBeX64StoreXmm(d0Xloc, tx, fr, s2);
    if ((dx < 0n)) {
      return xaBeX64EmitXmmTmpRest(fr, tx, 5n, tmp0, s3);
    } else {
      return s3;
    }
  } else if ((al_equal(opstr, "l.fma") || al_equal(opstr, "l.fmsub"))) {
    return xaBeX64LowerFmaOp(ins, opstr, ctx, st);
  } else if ((al_equal(opstr, "l.f16.widen") || al_equal(opstr, "l.f16.narrow"))) {
    return xaBeX64EmitF16(ins, d0Xloc, locMap, vmap, fr, dataMap, st);
  } else if (al_equal(opstr, "l.fcmp")) {
    return xaBeX64EmitFcmp(d0Xloc, args, valtbl, locMap, vmap, fr, dataMap, st);
  } else if ((al_equal(opstr, "l.fmin") || al_equal(opstr, "l.fmax"))) {
    return xaBeX64EmitFminmax(opstr, d0Xloc, args, locMap, vmap, fr, dataMap, st);
  } else if (al_equal(opstr, "l.fence")) {
    return xaBeX64EmitFence(ins, args, fr, st);
  } else {
    throw new Error(("Unsupported AIR-L instruction in xa_be_x64: " + opstr));
  }
}

/** `l.m*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap. */
export function xaBeX64LowerInstOpLm(ins: unknown, ipos: unknown, airFn: unknown, ctx: unknown, st: unknown, opstr: unknown, c0: unknown, c2: unknown, args: unknown, dsts: unknown, dataMap: unknown, locMap: unknown, vmap: unknown, fr: unknown, valtbl: unknown, hasD0: unknown, d0: unknown, d0Ty: unknown, d0Xloc: unknown): unknown {
  if (al_equal(opstr, "l.mul")) {
    return xaBeX64EmitAluGpr(
      37n,
      77n,
      d0Xloc,
      nth(0n, args),
      nth(1n, args),
      al_str(d0Ty),
      locMap,
      vmap,
      fr,
      dataMap,
      st
    );
  } else if (al_equal(opstr, "l.mul.ovf")) {
    const d1Xloc = xaBeX64VregLoc(xaAirVDstName(nth(1n, dsts)), locMap, vmap, fr);
    return xaBeX64EmitAluOvf(
      37n,
      "o",
      d0Xloc,
      d1Xloc,
      nth(0n, args),
      nth(1n, args),
      locMap,
      vmap,
      fr,
      dataMap,
      st
    );
  } else if (al_equal(opstr, "l.mulh")) {
    return xaBeX64EmitMulWide(64n, nth(0n, args), nth(1n, args), null, d0Xloc, locMap, vmap, fr, dataMap, st);
  } else if (al_equal(opstr, "l.memcpy")) {
    const lenOp = nth(2n, args);
    const immLenP = al_eq(xaAirVOpTag(lenOp), sym("imm-i"));
    const immN = (al_truthy(immLenP) ? xaAirVOpArg1(lenOp) : 0n);
    if ((al_truthy(immLenP) && (immN <= 0n))) {
      return st;
    } else if ((al_truthy(immLenP) && (immN <= 64n))) {
      const __th_1 = st;
      const __th_2 = xaBeX64EmitFixedArgsSetup(
        [nth(0n, args), nth(1n, args)],
        null,
        valtbl,
        locMap,
        vmap,
        fr,
        dataMap,
        __th_1
      );
      return xaBeX64EmitMemcpyImm(0n, immN, __th_2);
    } else {
      const lqR = xaBeX64NewLbl(".Lmcpq_", st);
      const lq = head(lqR);
      const lbR = xaBeX64NewLbl(".Lmcpb_", tail(lqR));
      const lb = head(lbR);
      const lbtR = xaBeX64NewLbl(".Lmcpt_", tail(lbR));
      const lbt = head(lbtR);
      const lrepR = xaBeX64NewLbl(".Lmcpr_", tail(lbtR));
      const lrep = head(lrepR);
      const ldnR = xaBeX64NewLbl(".Lmcdn_", tail(lrepR));
      const ldn = head(ldnR);
      const __th_1 = tail(ldnR);
      const __th_2 = xaBeX64EmitFixedArgsSetup(args, null, valtbl, locMap, vmap, fr, dataMap, __th_1);
      const __th_3 = xaBeX64Emit([28n, 2n, 2n], __th_2);
      const __th_4 = xaBeX64Emit([5n, "le", ldn], __th_3);
      const __th_5 = xaBeX64Emit([1n, 1n, 2n], __th_4);
      const __th_6 = xaBeX64Emit([10n, 1n, 64n], __th_5);
      const __th_7 = xaBeX64Emit([5n, "ae", lrep], __th_6);
      const __th_8 = xaBeX64Emit([35n, 1n, 3n], __th_7);
      const __th_9 = xaBeX64Emit([5n, "e", lbt], __th_8);
      const __th_10 = xaBeX64Emit([0n, lq], __th_9);
      const __th_11 = xaBeX64Emit([2n, 11n, 6n, 0n], __th_10);
      const __th_12 = xaBeX64Emit([3n, 7n, 0n, 11n], __th_11);
      const __th_13 = xaBeX64Emit([11n, 6n, 8n], __th_12);
      const __th_14 = xaBeX64Emit([11n, 7n, 8n], __th_13);
      const __th_15 = xaBeX64Emit([12n, 1n, 1n], __th_14);
      const __th_16 = xaBeX64Emit([5n, "ne", lq], __th_15);
      const __th_17 = xaBeX64Emit([0n, lbt], __th_16);
      const __th_18 = xaBeX64Emit([31n, 2n, 7n], __th_17);
      const __th_19 = xaBeX64Emit([5n, "e", ldn], __th_18);
      const __th_20 = xaBeX64Emit([0n, lb], __th_19);
      const __th_21 = xaBeX64Emit([38n, 11n, 6n, 0n], __th_20);
      const __th_22 = xaBeX64Emit([39n, 7n, 0n, 11n], __th_21);
      const __th_23 = xaBeX64Emit([11n, 6n, 1n], __th_22);
      const __th_24 = xaBeX64Emit([11n, 7n, 1n], __th_23);
      const __th_25 = xaBeX64Emit([12n, 2n, 1n], __th_24);
      const __th_26 = xaBeX64Emit([5n, "ne", lb], __th_25);
      const __th_27 = xaBeX64Emit([7n, ldn], __th_26);
      const __th_28 = xaBeX64Emit([0n, lrep], __th_27);
      const __th_29 = xaBeX64Emit([35n, 1n, 3n], __th_28);
      const __th_30 = xaBeX64Emit([55n], __th_29);
      const __th_31 = xaBeX64Emit([31n, 2n, 7n], __th_30);
      const __th_32 = xaBeX64Emit([5n, "e", ldn], __th_31);
      const __th_33 = xaBeX64Emit([1n, 1n, 2n], __th_32);
      const __th_34 = xaBeX64Emit([54n], __th_33);
      return xaBeX64Emit([0n, ldn], __th_34);
    }
  } else if (al_equal(opstr, "l.memset")) {
    const lqwR = xaBeX64NewLbl(".Lmsqw_", st);
    const lqw = head(lqwR);
    const ltlR = xaBeX64NewLbl(".Lmstl_", tail(lqwR));
    const ltl = head(ltlR);
    const lbR = xaBeX64NewLbl(".Lmset_", tail(ltlR));
    const lb = head(lbR);
    const lrepR = xaBeX64NewLbl(".Lmsr_", tail(lbR));
    const lrep = head(lrepR);
    const ldnR = xaBeX64NewLbl(".Lmsdn_", tail(lrepR));
    const ldn = head(ldnR);
    const __th_1 = tail(ldnR);
    const __th_2 = xaBeX64EmitFixedArgsSetup(args, null, valtbl, locMap, vmap, fr, dataMap, __th_1);
    const __th_3 = xaBeX64Emit([28n, 2n, 2n], __th_2);
    const __th_4 = xaBeX64Emit([5n, "le", ldn], __th_3);
    const __th_5 = xaBeX64Emit([10n, 2n, 8n], __th_4);
    const __th_6 = xaBeX64Emit([5n, "l", ltl], __th_5);
    const __th_7 = xaBeX64Emit([31n, 6n, 255n], __th_6);
    const __th_8 = xaBeX64Emit([4n, 0n, 72340172838076673n], __th_7);
    const __th_9 = xaBeX64Emit([37n, 0n, 6n], __th_8);
    const __th_10 = xaBeX64Emit([10n, 2n, 64n], __th_9);
    const __th_11 = xaBeX64Emit([5n, "ae", lrep], __th_10);
    const __th_12 = xaBeX64Emit([0n, lqw], __th_11);
    const __th_13 = xaBeX64Emit([3n, 7n, 0n, 0n], __th_12);
    const __th_14 = xaBeX64Emit([11n, 7n, 8n], __th_13);
    const __th_15 = xaBeX64Emit([12n, 2n, 8n], __th_14);
    const __th_16 = xaBeX64Emit([10n, 2n, 8n], __th_15);
    const __th_17 = xaBeX64Emit([5n, "ge", lqw], __th_16);
    const __th_18 = xaBeX64Emit([0n, ltl], __th_17);
    const __th_19 = xaBeX64Emit([28n, 2n, 2n], __th_18);
    const __th_20 = xaBeX64Emit([5n, "e", ldn], __th_19);
    const __th_21 = xaBeX64Emit([0n, lb], __th_20);
    const __th_22 = xaBeX64Emit([39n, 7n, 0n, 6n], __th_21);
    const __th_23 = xaBeX64Emit([11n, 7n, 1n], __th_22);
    const __th_24 = xaBeX64Emit([12n, 2n, 1n], __th_23);
    const __th_25 = xaBeX64Emit([5n, "ne", lb], __th_24);
    const __th_26 = xaBeX64Emit([7n, ldn], __th_25);
    const __th_27 = xaBeX64Emit([0n, lrep], __th_26);
    const __th_28 = xaBeX64Emit([1n, 1n, 2n], __th_27);
    const __th_29 = xaBeX64Emit([35n, 1n, 3n], __th_28);
    const __th_30 = xaBeX64Emit([244n], __th_29);
    const __th_31 = xaBeX64Emit([31n, 2n, 7n], __th_30);
    const __th_32 = xaBeX64Emit([5n, "e", ldn], __th_31);
    const __th_33 = xaBeX64Emit([1n, 1n, 2n], __th_32);
    const __th_34 = xaBeX64Emit([243n], __th_33);
    return xaBeX64Emit([0n, ldn], __th_34);
  } else {
    throw new Error(("Unsupported AIR-L instruction in xa_be_x64: " + opstr));
  }
}

/** `l.x*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap. */
export function xaBeX64LowerInstOpLx(ins: unknown, ipos: unknown, airFn: unknown, ctx: unknown, st: unknown, opstr: unknown, c0: unknown, c2: unknown, args: unknown, dsts: unknown, dataMap: unknown, locMap: unknown, vmap: unknown, fr: unknown, valtbl: unknown, hasD0: unknown, d0: unknown, d0Ty: unknown, d0Xloc: unknown): unknown {
  if (al_equal(opstr, "l.xor")) {
    return xaBeX64EmitAluGpr(
      27n,
      33n,
      d0Xloc,
      nth(0n, args),
      nth(1n, args),
      al_str(d0Ty),
      locMap,
      vmap,
      fr,
      dataMap,
      st
    );
  } else if ((al_equal(opstr, "l.xchg") || al_equal(opstr, "l.xadd"))) {
    const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
    const mty = (al_truthy(hasTy) ? al_str(xaAirVOpArg1(head(args))) : al_str(d0Ty));
    const rem = (al_truthy(hasTy) ? tail(args) : args);
    if ((al_equal(mty, "b1") ||
      al_equal(mty, "i8") ||
      al_equal(mty, "i16") ||
      al_equal(mty, "i32") ||
      al_equal(mty, "f32"))) {
      return xaBeX64EmitSub64Atomic(
        (al_equal(opstr, "l.xchg") ? "xchg" : "xadd"),
        mty,
        dsts,
        rem,
        locMap,
        vmap,
        fr,
        dataMap,
        st
      );
    } else {
      const opBase = nth(0n, rem);
      const opOff = nth(1n, rem);
      const opVal = nth(2n, rem);
      const dg = xaBeX64OpGprId(d0Xloc);
      const t0 = ((dg >= 0n) ? dg : xaBeX64PickGprTemp(null));
      const tmp0 = xaBeX64FrTmp0(fr);
      const lckOp = (al_equal(opstr, "l.xchg") ? 73n : 72n);
      const s0 = ((dg < 0n) ? xaBeX64Emit([3n, 5n, tmp0, t0], st) : st);
      const s1 = (() => {
        const __th_1 = s0;
        const __th_2 = xaBeX64EmitAddrAdd(11n, opBase, opOff, locMap, vmap, fr, dataMap, __th_1);
        const __th_3 = xaBeX64LoadOpGpr(opVal, t0, locMap, vmap, fr, null, dataMap, __th_2);
        const __th_4 = xaBeX64Emit([lckOp, 11n, 0n, t0], __th_3);
        return xaBeX64StoreGpr(d0Xloc, t0, __th_4);
      })();
      if ((dg < 0n)) {
        return xaBeX64Emit([2n, t0, 5n, tmp0], s1);
      } else {
        return s1;
      }
    }
  } else {
    throw new Error(("Unsupported AIR-L instruction in xa_be_x64: " + opstr));
  }
}

/** `l.z*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap. */
export function xaBeX64LowerInstOpLz(ins: unknown, ipos: unknown, airFn: unknown, ctx: unknown, st: unknown, opstr: unknown, c0: unknown, c2: unknown, args: unknown, dsts: unknown, dataMap: unknown, locMap: unknown, vmap: unknown, fr: unknown, valtbl: unknown, hasD0: unknown, d0: unknown, d0Ty: unknown, d0Xloc: unknown): unknown {
  if (al_equal(opstr, "l.zext")) {
    const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
    const srcOp = (al_truthy(hasTy) ? nth(1n, args) : head(args));
    const sty = al_str(xaAirVOpType(srcOp, valtbl));
    const rD = ((xaBeX64OpGprId(d0Xloc) >= 0n) ? xaBeX64OpGprId(d0Xloc) : 11n);
    const st1 = xaBeX64LoadOpGpr(srcOp, rD, locMap, vmap, fr, null, dataMap, st);
    const __th_1 = ((!(al_equal(sty, "b1"))) ? xaBeX64WrapRegWidth(rD, sty, null, st1) : (al_truthy(xaAirOptLCmpResultP(srcOp, valtbl)) ? st1 : xaBeX64Emit([31n, rD, 1n], st1)));
    const __th_2 = xaBeX64WrapRegWidth(rD, al_str(d0Ty), true, __th_1);
    return xaBeX64StoreGpr(d0Xloc, rD, __th_2);
  } else {
    throw new Error(("Unsupported AIR-L instruction in xa_be_x64: " + opstr));
  }
}

/** `l.u*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap. */
export function xaBeX64LowerInstOpLu(ins: unknown, ipos: unknown, airFn: unknown, ctx: unknown, st: unknown, opstr: unknown, c0: unknown, c2: unknown, args: unknown, dsts: unknown, dataMap: unknown, locMap: unknown, vmap: unknown, fr: unknown, valtbl: unknown, hasD0: unknown, d0: unknown, d0Ty: unknown, d0Xloc: unknown): unknown {
  if (al_equal(opstr, "l.ult")) {
    return xaBeX64EmitCmpB1("b", d0Xloc, nth(0n, args), nth(1n, args), locMap, vmap, fr, dataMap, st);
  } else if (al_equal(opstr, "l.ule")) {
    return xaBeX64EmitCmpB1("be", d0Xloc, nth(0n, args), nth(1n, args), locMap, vmap, fr, dataMap, st);
  } else if (al_equal(opstr, "l.ugt")) {
    return xaBeX64EmitCmpB1("a", d0Xloc, nth(0n, args), nth(1n, args), locMap, vmap, fr, dataMap, st);
  } else if (al_equal(opstr, "l.uge")) {
    return xaBeX64EmitCmpB1("ae", d0Xloc, nth(0n, args), nth(1n, args), locMap, vmap, fr, dataMap, st);
  } else if ((al_equal(opstr, "l.udiv") || al_equal(opstr, "l.urem"))) {
    return xaBeX64LeafTagDiv(
      dataMap,
      d0,
      nth(0n, args),
      nth(1n, args),
      locMap,
      vmap,
      fr,
      st,
      xaBeX64EmitDivrem(
        opstr,
        d0Ty,
        d0Xloc,
        nth(0n, args),
        nth(1n, args),
        xaAirInstAttrs(ins),
        locMap,
        vmap,
        fr,
        dataMap,
        st
      )
    );
  } else if (al_equal(opstr, "l.umulh")) {
    return xaBeX64EmitMulWide(63n, nth(0n, args), nth(1n, args), null, d0Xloc, locMap, vmap, fr, dataMap, st);
  } else {
    throw new Error(("Unsupported AIR-L instruction in xa_be_x64: " + opstr));
  }
}

/** Signed x86-64 idiv body with INT64_MIN/-1 guard (skipped only for i64 with a non-INT64_MIN normalized immediate). */
export function xaBeX64EmitDivremSigned(remP: unknown, wty: unknown, dstXloc: unknown, opA: unknown, st1: unknown): unknown {
  const resR = (al_truthy(remP) ? 2n : 0n);
  const noMinOvf = (
    al_equal(wty, "i64") &&
    (
      al_eq(xaAirVOpTag(opA), sym("imm-i")) &&
      (
        numberp(xaAirVOpArg1(opA)) &&
        (
          al_bool((!f64p(xaAirVOpArg1(opA)))) &&
          al_bool((!(xaAirOptKbWrap(xaAirVOpArg1(opA)) === -9223372036854775808n)))
        )
      )
    )
  );
  const st2 = (
    al_truthy(noMinOvf)
      ? (() => {
        const __th_1 = st1;
        const __th_2 = xaBeX64Emit([52n], __th_1);
        const __th_3 = xaBeX64Emit([66n, 11n], __th_2);
        return xaBeX64WrapRegWidth(resR, wty, true, __th_3);
      })()
      : (() => {
        const l1 = xaBeX64NewLbl(".Ldivok_", st1);
        const lok = head(l1);
        const l2 = xaBeX64NewLbl(".Ldivdn_", tail(l1));
        const ldn = head(l2);
        const __th_1 = tail(l2);
        const __th_2 = xaBeX64Emit([10n, 11n, -1n], __th_1);
        const __th_3 = xaBeX64Emit([5n, "ne", lok], __th_2);
        const __th_4 = xaBeX64Emit([4n, 2n, -9223372036854775808n], __th_3);
        const __th_5 = xaBeX64Emit([22n, 0n, 2n], __th_4);
        const __th_6 = xaBeX64Emit([5n, "ne", lok], __th_5);
        const __th_7 = xaBeX64Emit([4n, resR, (al_truthy(remP) ? 0n : -9223372036854775808n)], __th_6);
        const __th_8 = xaBeX64Emit([7n, ldn], __th_7);
        const __th_9 = xaBeX64Emit([0n, lok], __th_8);
        const __th_10 = xaBeX64Emit([52n], __th_9);
        const __th_11 = xaBeX64Emit([66n, 11n], __th_10);
        const __th_12 = xaBeX64Emit([0n, ldn], __th_11);
        return xaBeX64WrapRegWidth(resR, wty, true, __th_12);
      })()
  );
  return xaBeX64StoreGpr(dstXloc, resR, st2);
}

/** `l.p*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap. */
export function xaBeX64LowerInstOpLp(ins: unknown, ipos: unknown, airFn: unknown, ctx: unknown, st: unknown, opstr: unknown, c0: unknown, c2: unknown, args: unknown, dsts: unknown, dataMap: unknown, locMap: unknown, vmap: unknown, fr: unknown, valtbl: unknown, hasD0: unknown, d0: unknown, d0Ty: unknown, d0Xloc: unknown): unknown {
  if (al_equal(opstr, "l.ptr.add")) {
    return xaBeX64EmitAluGpr(
      23n,
      11n,
      d0Xloc,
      nth(0n, args),
      nth(1n, args),
      "i64",
      locMap,
      vmap,
      fr,
      dataMap,
      st
    );
  } else if (al_equal(opstr, "l.ptr.to.i64")) {
    return xaBeX64MoveOpToXloc(d0Xloc, head(args), locMap, vmap, fr, null, dataMap, st);
  } else if (al_equal(opstr, "l.popcnt")) {
    const rD = ((xaBeX64OpGprId(d0Xloc) >= 0n) ? xaBeX64OpGprId(d0Xloc) : 11n);
    const dty = al_str(d0Ty);
    const opA = head(args);
    const ag = (
      (al_truthy(xaBeX64W64P(dty)) && al_eq(xaAirVOpTag(opA), sym("var")))
        ? xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(opA), locMap, vmap, fr))
        : -1n
    );
    if ((ag >= 0n)) {
      const __th_1 = st;
      const __th_2 = xaBeX64Emit([69n, rD, ag], __th_1);
      return xaBeX64StoreGpr(d0Xloc, rD, __th_2);
    } else {
      const s0 = xaBeX64LoadOpGpr(opA, 11n, locMap, vmap, fr, null, dataMap, st);
      const s1 = (al_equal(dty, "i8") ? xaBeX64Emit([31n, 11n, 255n], s0) : (al_equal(dty, "i16") ? xaBeX64Emit([31n, 11n, 65535n], s0) : (al_equal(dty, "i32") ? xaBeX64Emit([56n, 11n, 11n], s0) : s0)));
      const __th_1 = s1;
      const __th_2 = xaBeX64Emit([69n, rD, 11n], __th_1);
      return xaBeX64StoreGpr(d0Xloc, rD, __th_2);
    }
  } else {
    throw new Error(("Unsupported AIR-L instruction in xa_be_x64: " + opstr));
  }
}

/** `l.n*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap. */
export function xaBeX64LowerInstOpLn(ins: unknown, ipos: unknown, airFn: unknown, ctx: unknown, st: unknown, opstr: unknown, c0: unknown, c2: unknown, args: unknown, dsts: unknown, dataMap: unknown, locMap: unknown, vmap: unknown, fr: unknown, valtbl: unknown, hasD0: unknown, d0: unknown, d0Ty: unknown, d0Xloc: unknown): unknown {
  if (al_equal(opstr, "l.ne")) {
    return xaBeX64EmitCmpB1("ne", d0Xloc, nth(0n, args), nth(1n, args), locMap, vmap, fr, dataMap, st);
  } else if (al_equal(opstr, "l.not")) {
    const rD = ((xaBeX64OpGprId(d0Xloc) >= 0n) ? xaBeX64OpGprId(d0Xloc) : 11n);
    const __th_1 = st;
    const __th_2 = xaBeX64LoadOpGpr(head(args), rD, locMap, vmap, fr, null, dataMap, __th_1);
    const __th_3 = xaBeX64Emit([62n, rD], __th_2);
    const __th_4 = xaBeX64WrapRegWidth(rD, al_str(d0Ty), true, __th_3);
    return xaBeX64StoreGpr(d0Xloc, rD, __th_4);
  } else if (al_equal(opstr, "l.neg")) {
    const rD = ((xaBeX64OpGprId(d0Xloc) >= 0n) ? xaBeX64OpGprId(d0Xloc) : 11n);
    const __th_1 = st;
    const __th_2 = xaBeX64LoadOpGpr(head(args), rD, locMap, vmap, fr, null, dataMap, __th_1);
    const __th_3 = xaBeX64Emit([61n, rD], __th_2);
    const __th_4 = xaBeX64WrapRegWidth(rD, al_str(d0Ty), true, __th_3);
    return xaBeX64StoreGpr(d0Xloc, rD, __th_4);
  } else {
    throw new Error(("Unsupported AIR-L instruction in xa_be_x64: " + opstr));
  }
}

/** `l.t*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap. */
export function xaBeX64LowerInstOpLt(ins: unknown, ipos: unknown, airFn: unknown, ctx: unknown, st: unknown, opstr: unknown, c0: unknown, c2: unknown, args: unknown, dsts: unknown, dataMap: unknown, locMap: unknown, vmap: unknown, fr: unknown, valtbl: unknown, hasD0: unknown, d0: unknown, d0Ty: unknown, d0Xloc: unknown): unknown {
  if (al_equal(opstr, "l.tag")) {
    const opA = nth(0n, args);
    const tg = xaAirVOpArg1(nth(1n, args));
    const dg = xaBeX64OpGprId(d0Xloc);
    const rD = ((dg >= 0n) ? dg : 11n);
    const ag = (
      al_eq(xaAirVOpTag(opA), sym("var"))
        ? xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(opA), locMap, vmap, fr))
        : -1n
    );
    if ((tg === 0n)) {
      return xaBeX64MoveOpToXloc(d0Xloc, opA, locMap, vmap, fr, null, dataMap, st);
    } else if (((ag >= 0n) && (!(rD === ag)) && al_truthy(xaBeX64I32Fits(tg)))) {
      const __th_1 = st;
      const __th_2 = xaBeX64Emit([14n, rD, ag, tg], __th_1);
      return xaBeX64StoreGpr(d0Xloc, rD, __th_2);
    } else {
      const __th_1 = st;
      const __th_2 = xaBeX64LoadOpGpr(opA, rD, locMap, vmap, fr, null, dataMap, __th_1);
      const __th_3 = xaBeX64Emit([11n, rD, tg], __th_2);
      return xaBeX64StoreGpr(d0Xloc, rD, __th_3);
    }
  } else if (al_equal(opstr, "l.tc.load")) {
    return xaBeX64EmitTcLoad(d0Xloc, args, d0Ty, locMap, vmap, fr, dataMap, st);
  } else if (al_equal(opstr, "l.tc.store")) {
    return xaBeX64EmitTcStore(args, locMap, vmap, fr, dataMap, st);
  } else if (al_equal(opstr, "l.trunc")) {
    const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
    const srcOp = (al_truthy(hasTy) ? nth(1n, args) : head(args));
    const rD = ((xaBeX64OpGprId(d0Xloc) >= 0n) ? xaBeX64OpGprId(d0Xloc) : 11n);
    if (al_eq(xaAirVOpTag(srcOp), sym("imm-i"))) {
      const __th_1 = st;
      const __th_2 = xaBeX64Emit([4n, rD, xaBeX64FoldTruncImm(xaAirVOpArg1(srcOp), al_str(d0Ty))], __th_1);
      return xaBeX64StoreGpr(d0Xloc, rD, __th_2);
    } else {
      const __th_1 = st;
      const __th_2 = xaBeX64LoadOpGpr(srcOp, rD, locMap, vmap, fr, null, dataMap, __th_1);
      const __th_3 = xaBeX64WrapRegWidth(rD, al_str(d0Ty), true, __th_2);
      return xaBeX64StoreGpr(d0Xloc, rD, __th_3);
    }
  } else {
    throw new Error(("Unsupported AIR-L instruction in xa_be_x64: " + opstr));
  }
}

/** `l.s*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap. */
export function xaBeX64LowerInstOpLs(ins: unknown, ipos: unknown, airFn: unknown, ctx: unknown, st: unknown, opstr: unknown, c0: unknown, c2: unknown, args: unknown, dsts: unknown, dataMap: unknown, locMap: unknown, vmap: unknown, fr: unknown, valtbl: unknown, hasD0: unknown, d0: unknown, d0Ty: unknown, d0Xloc: unknown): unknown {
  if ((al_equal(opstr, "l.store") || al_equal(opstr, "l.store.vol"))) {
    return xaBeX64EmitStore(args, null, locMap, vmap, fr, dataMap, st);
  } else if (al_equal(opstr, "l.sub")) {
    return xaBeX64EmitAluGpr(
      24n,
      12n,
      d0Xloc,
      nth(0n, args),
      nth(1n, args),
      al_str(d0Ty),
      locMap,
      vmap,
      fr,
      dataMap,
      st
    );
  } else if (al_equal(opstr, "l.shl")) {
    return xaBeX64EmitShift(
      34n,
      57n,
      "shl",
      al_str(d0Ty),
      d0Xloc,
      nth(0n, args),
      nth(1n, args),
      locMap,
      vmap,
      fr,
      dataMap,
      st
    );
  } else if (al_equal(opstr, "l.shr")) {
    return xaBeX64EmitShift(
      35n,
      58n,
      "shr",
      al_str(d0Ty),
      d0Xloc,
      nth(0n, args),
      nth(1n, args),
      locMap,
      vmap,
      fr,
      dataMap,
      st
    );
  } else if (al_equal(opstr, "l.sar")) {
    return xaBeX64EmitShift(
      36n,
      67n,
      "sar",
      al_str(d0Ty),
      d0Xloc,
      nth(0n, args),
      nth(1n, args),
      locMap,
      vmap,
      fr,
      dataMap,
      st
    );
  } else if (al_equal(opstr, "l.storex")) {
    return xaBeX64EmitStorex(args, valtbl, locMap, vmap, fr, dataMap, st);
  } else if (al_equal(opstr, "l.store.wb")) {
    return xaBeX64EmitStoreWb(args, locMap, vmap, fr, dataMap, st);
  } else if (al_equal(opstr, "l.select")) {
    return xaBeX64EmitSelect(
      d0Xloc,
      nth(0n, args),
      nth(1n, args),
      nth(2n, args),
      locMap,
      vmap,
      fr,
      dataMap,
      st
    );
  } else if (al_equal(opstr, "l.sym.addr")) {
    const lbl = al_str(xaAirVOpArg1(nth(0n, args)));
    const dg = xaBeX64OpGprId(d0Xloc);
    const rD = ((dg >= 0n) ? dg : 11n);
    const __th_1 = st;
    const __th_2 = xaBeX64Emit([15n, rD, lbl], __th_1);
    return xaBeX64StoreGpr(d0Xloc, rD, __th_2);
  } else if (al_equal(opstr, "l.sext")) {
    const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
    const srcOp = (al_truthy(hasTy) ? nth(1n, args) : head(args));
    const sty = al_str(xaAirVOpType(srcOp, valtbl));
    const w = (al_equal(sty, "i8") ? 8n : (al_equal(sty, "i16") ? 16n : (al_equal(sty, "i32") ? 32n : 0n)));
    const dg = xaBeX64OpGprId(d0Xloc);
    const rD = ((dg >= 0n) ? dg : 11n);
    const sg = (
      al_eq(xaAirVOpTag(srcOp), sym("var"))
        ? xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(srcOp), locMap, vmap, fr))
        : -1n
    );
    if ((w > 0n)) {
      if ((sg >= 0n)) {
        const __th_1 = st;
        const __th_2 = xaBeX64Emit([145n, w, rD, sg], __th_1);
        return xaBeX64StoreGpr(d0Xloc, rD, __th_2);
      } else {
        const __th_1 = st;
        const __th_2 = xaBeX64LoadOpGpr(srcOp, rD, locMap, vmap, fr, null, dataMap, __th_1);
        const __th_3 = xaBeX64Emit([145n, w, rD, rD], __th_2);
        return xaBeX64StoreGpr(d0Xloc, rD, __th_3);
      }
    } else {
      return xaBeX64MoveOpToXloc(d0Xloc, srcOp, locMap, vmap, fr, null, dataMap, st);
    }
  } else if ((al_equal(opstr, "l.sub.ovf") || al_equal(opstr, "l.sub.c"))) {
    const d1Xloc = xaBeX64VregLoc(xaAirVDstName(nth(1n, dsts)), locMap, vmap, fr);
    return xaBeX64EmitAluOvf(
      24n,
      (al_equal(opstr, "l.sub.c") ? "b" : "o"),
      d0Xloc,
      d1Xloc,
      nth(0n, args),
      nth(1n, args),
      locMap,
      vmap,
      fr,
      dataMap,
      st
    );
  } else if ((al_equal(opstr, "l.sdiv") || al_equal(opstr, "l.srem"))) {
    return xaBeX64LeafTagDiv(
      dataMap,
      d0,
      nth(0n, args),
      nth(1n, args),
      locMap,
      vmap,
      fr,
      st,
      xaBeX64EmitDivrem(
        opstr,
        d0Ty,
        d0Xloc,
        nth(0n, args),
        nth(1n, args),
        xaAirInstAttrs(ins),
        locMap,
        vmap,
        fr,
        dataMap,
        st
      )
    );
  } else if ((al_equal(opstr, "l.store.rel") || al_equal(opstr, "l.store.sc"))) {
    const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
    const mty = (al_truthy(hasTy) ? al_str(xaAirVOpArg1(head(args))) : "i64");
    const rem = (al_truthy(hasTy) ? tail(args) : args);
    if (al_equal(mty, "i16")) {
      return xaBeX64EmitSub64Atomic("store", "i16", null, rem, locMap, vmap, fr, dataMap, st);
    } else {
      return xaBeX64EmitStore(args, al_equal(opstr, "l.store.sc"), locMap, vmap, fr, dataMap, st);
    }
  } else if (al_equal(opstr, "l.sys")) {
    const sysRegs = ["rax", "rdi", "rsi", "rdx", "r10", "r8", "r9"];
    const a0 = head(args);
    const sysArgs = (
      al_eq(xaAirVOpTag(a0), sym("imm-sym"))
        ? (() => {
          const sname = stringDowncase(xaAirVOpArg1(a0));
          const snum = xaBeX64SysNum(sname);
          if ((snum === null)) {
            throw new Error(("Unknown Linux x86-64 syscall name in l.sys: " + sname));
          } else {
            return cons([sym("imm-i"), snum], tail(args));
          }
        })()
        : args
    );
    const sp = xaBeX64MvRegPairsTyped(sysArgs, sysRegs, null, locMap, vmap, null, null);
    const movs = ((head(sp) === null) ? null : xaAirRaResolveParcopy(head(sp), "r11"));
    const __th_1 = (
      (pairp(movs) && al_eq(head(movs), sym("err")))
        ? (() => { throw new Error(("Syscall parcopy error: " + nth(1n, movs))); })()
        : xaBeX64EmitParcopyMovs(movs, fr, st)
    );
    const __th_2 = xaBeX64LoadImmTypedArgs(tail(sp), locMap, vmap, fr, dataMap, __th_1);
    const __th_3 = xaBeX64Emit([53n], __th_2);
    return xaBeX64StoreGpr(d0Xloc, 0n, __th_3);
  } else if (al_equal(opstr, "l.spin-hint")) {
    return xaBeX64Emit([75n], st);
  } else {
    throw new Error(("Unsupported AIR-L instruction in xa_be_x64: " + opstr));
  }
}

/** `l.a*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap. */
export function xaBeX64LowerInstOpLa(ins: unknown, ipos: unknown, airFn: unknown, ctx: unknown, st: unknown, opstr: unknown, c0: unknown, c2: unknown, args: unknown, dsts: unknown, dataMap: unknown, locMap: unknown, vmap: unknown, fr: unknown, valtbl: unknown, hasD0: unknown, d0: unknown, d0Ty: unknown, d0Xloc: unknown): unknown {
  if (al_equal(opstr, "l.add")) {
    return xaBeX64EmitAluGpr(
      23n,
      11n,
      d0Xloc,
      nth(0n, args),
      nth(1n, args),
      al_str(d0Ty),
      locMap,
      vmap,
      fr,
      dataMap,
      st
    );
  } else if (al_equal(opstr, "l.and")) {
    return xaBeX64EmitAluGpr(
      26n,
      31n,
      d0Xloc,
      nth(0n, args),
      nth(1n, args),
      al_str(d0Ty),
      locMap,
      vmap,
      fr,
      dataMap,
      st
    );
  } else if (al_equal(opstr, "l.alloc")) {
    return xaBeX64EmitAlloc(
      d0Xloc,
      args,
      xaAirInstAttrs(ins),
      null,
      valtbl,
      locMap,
      vmap,
      fr,
      dataMap,
      xaBeX64CspSaves(ctx, ipos),
      st
    );
  } else if (al_equal(opstr, "l.addr")) {
    const rD = ((xaBeX64OpGprId(d0Xloc) >= 0n) ? xaBeX64OpGprId(d0Xloc) : 11n);
    const __th_1 = st;
    const __th_2 = xaBeX64LoadOpGpr(nth(0n, args), rD, locMap, vmap, fr, null, dataMap, __th_1);
    const __th_3 = xaBeX64Emit([31n, rD, -8n], __th_2);
    return xaBeX64StoreGpr(d0Xloc, rD, __th_3);
  } else if ((al_equal(opstr, "l.add.ovf") || al_equal(opstr, "l.add.c"))) {
    const d1Xloc = xaBeX64VregLoc(xaAirVDstName(nth(1n, dsts)), locMap, vmap, fr);
    return xaBeX64EmitAluOvf(
      23n,
      (al_equal(opstr, "l.add.c") ? "b" : "o"),
      d0Xloc,
      d1Xloc,
      nth(0n, args),
      nth(1n, args),
      locMap,
      vmap,
      fr,
      dataMap,
      st
    );
  } else if (al_equal(opstr, "l.alloc.fill")) {
    return xaBeX64EmitAlloc(
      d0Xloc,
      args,
      xaAirInstAttrs(ins),
      true,
      valtbl,
      locMap,
      vmap,
      fr,
      dataMap,
      null,
      st
    );
  } else if (al_equal(opstr, "l.alloca")) {
    const dname = al_str(xaAirVDstName(d0));
    const aoff = (xaBeX64FrAllocaMap(fr).get(dname) ?? null);
    if ((aoff === null)) {
      throw new Error(("Missing alloca frame slot for: " + dname));
    } else {
      const effOff = (xaBeX64FrAllocaBase(fr) + aoff);
      const dg = xaBeX64OpGprId(d0Xloc);
      const rD = ((dg >= 0n) ? dg : 11n);
      const st1 = (
        al_truthy(xaBeX64I32Fits(effOff))
          ? xaBeX64Emit([14n, rD, 5n, effOff], st)
          : (() => {
            const __th_1 = st;
            const __th_2 = xaBeX64Emit([4n, rD, effOff], __th_1);
            return xaBeX64Emit([23n, rD, 5n], __th_2);
          })()
      );
      return xaBeX64StoreGpr(d0Xloc, rD, st1);
    }
  } else {
    throw new Error(("Unsupported AIR-L instruction in xa_be_x64: " + opstr));
  }
}

/** `l.l*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap. */
export function xaBeX64LowerInstOpLl(ins: unknown, ipos: unknown, airFn: unknown, ctx: unknown, st: unknown, opstr: unknown, c0: unknown, c2: unknown, args: unknown, dsts: unknown, dataMap: unknown, locMap: unknown, vmap: unknown, fr: unknown, valtbl: unknown, hasD0: unknown, d0: unknown, d0Ty: unknown, d0Xloc: unknown): unknown {
  if ((al_equal(opstr, "l.load") || al_equal(opstr, "l.load.imm"))) {
    return xaBeX64EmitLoad(d0Xloc, args, d0Ty, null, locMap, vmap, fr, dataMap, st);
  } else if (al_equal(opstr, "l.loadx")) {
    return xaBeX64EmitLoadx(d0Xloc, args, d0Ty, locMap, vmap, fr, dataMap, st);
  } else if (al_equal(opstr, "l.lt")) {
    return xaBeX64EmitCmpB1("l", d0Xloc, nth(0n, args), nth(1n, args), locMap, vmap, fr, dataMap, st);
  } else if (al_equal(opstr, "l.le")) {
    return xaBeX64EmitCmpB1("le", d0Xloc, nth(0n, args), nth(1n, args), locMap, vmap, fr, dataMap, st);
  } else if ((al_equal(opstr, "l.load.vol") || al_equal(opstr, "l.load.acq") || al_equal(opstr, "l.load.sc"))) {
    return xaBeX64EmitLoad(
      d0Xloc,
      args,
      d0Ty,
      (al_equal(opstr, "l.load.acq") || al_equal(opstr, "l.load.sc")),
      locMap,
      vmap,
      fr,
      dataMap,
      st
    );
  } else {
    throw new Error(("Unsupported AIR-L instruction in xa_be_x64: " + opstr));
  }
}

/** `v` dispatch arm extracted from `xa-be-x64-lower-inst-op` to keep the main dispatcher under the 150-LOC fn cap. */
export function xaBeX64LowerInstOpV(ins: unknown, ipos: unknown, airFn: unknown, ctx: unknown, st: unknown, opstr: unknown, c0: unknown, c2: unknown, args: unknown, dsts: unknown, dataMap: unknown, locMap: unknown, vmap: unknown, fr: unknown, valtbl: unknown, hasD0: unknown, d0: unknown, d0Ty: unknown, d0Xloc: unknown): unknown {
  const fast = xaBeX64EmitVFast(opstr, args, d0Xloc, d0Ty, valtbl, locMap, vmap, fr, st);
  if ((!(fast === null))) {
    return fast;
  } else if ((al_equal(opstr, "v.pack") && al_truthy(xaBeX64WideTyP(d0Ty)))) {
    const rem = ((pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type"))) ? tail(args) : args);
    const dx = xaBeX64OpXmmId(d0Xloc);
    const ax = (pairp(rem) ? xaBeX64VOpXid(nth(0n, rem), locMap, vmap, fr) : -1n);
    const bx = ((pairp(rem) && pairp(tail(rem))) ? xaBeX64VOpXid(nth(1n, rem), locMap, vmap, fr) : -1n);
    if (((dx >= 0n) && (ax >= 0n) && (bx >= 0n))) {
      return xaBeX64Emit([257n, dx, ax, bx, 1n], st);
    } else {
      throw new Error(("x64 SIMD: 256-bit v.pack requires register-resident vectors: dst " + formatSexp(d0Xloc)));
    }
  } else if ((al_equal(opstr, "v.extract") &&
    al_truthy(xaBeX64VWideInstP(opstr, args, d0Ty, valtbl)) &&
    pairp(d0Ty) &&
    al_eq(head(d0Ty), sym("vec")) &&
    (xaBeX64VBytes(d0Ty) === 16n) &&
    al_truthy((() => {
      const rem = ((pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type"))) ? tail(args) : args);
      const sx = (pairp(rem) ? xaBeX64VOpXid(nth(0n, rem), locMap, vmap, fr) : -1n);
      const k = ((pairp(rem) && pairp(tail(rem))) ? xaAirVOpArg1(nth(1n, rem)) : -1n);
      return (al_bool((sx >= 0n)) && (al_bool((k === 0n)) || al_bool((k === 1n))));
    })()))) {
    const rem = ((pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type"))) ? tail(args) : args);
    const sx = xaBeX64VOpXid(nth(0n, rem), locMap, vmap, fr);
    const k = xaAirVOpArg1(nth(1n, rem));
    if ((k === 0n)) {
      return xaBeX64StoreXmm(d0Xloc, sx, fr, st);
    } else {
      const tx = xaBeX64PickXmmTemp(fr, [sx]);
      const tmp0 = xaBeX64FrTmp0(fr);
      const __th_1 = st;
      const __th_2 = xaBeX64EmitXmmTmpSave(fr, 5n, tmp0, tx, __th_1);
      const __th_3 = xaBeX64Emit([112n, tx, sx, 1n], __th_2);
      const __th_4 = xaBeX64StoreXmm(d0Xloc, tx, fr, __th_3);
      return xaBeX64EmitXmmTmpRest(fr, tx, 5n, tmp0, __th_4);
    }
  } else if (al_truthy(xaBeX64VWideInstP(opstr, args, d0Ty, valtbl))) {
    throw new Error(("x64 SIMD: 256-bit " + (opstr + (" has no lowering for these operands (it needs register-resident vectors and a supported op and lane type): dst " + (formatSexp(d0Xloc) + (" args " + formatSexp(args)))))));
  } else if (al_equal(opstr, "v.load")) {
    const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
    const rem = (al_truthy(hasTy) ? tail(args) : args);
    return xaBeX64EmitVLoad(d0Xloc, d0Ty, rem, locMap, vmap, fr, dataMap, st);
  } else if (al_equal(opstr, "v.store")) {
    const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
    const rem = (al_truthy(hasTy) ? tail(args) : args);
    const vty = (al_truthy(hasTy) ? xaAirVOpArg1(head(args)) : xaAirVOpType(nth(2n, rem), valtbl));
    return xaBeX64EmitVStore(vty, rem, locMap, vmap, fr, dataMap, st);
  } else if ((al_equal(opstr, "v.add") ||
    al_equal(opstr, "v.sub") ||
    al_equal(opstr, "v.mul") ||
    al_equal(opstr, "v.min") ||
    al_equal(opstr, "v.max") ||
    al_equal(opstr, "v.cmpeq") ||
    al_equal(opstr, "v.cmpgt") ||
    al_equal(opstr, "v.div"))) {
    return xaBeX64EmitVBinop(opstr, d0Xloc, args, valtbl, locMap, vmap, fr, dataMap, st);
  } else if (al_equal(opstr, "v.sqrt")) {
    return xaBeX64EmitVSqrtMem(d0Xloc, head(args), locMap, vmap, fr, dataMap, st);
  } else if (al_equal(opstr, "v.sdot")) {
    return xaBeX64EmitVsdot(d0Xloc, args, valtbl, locMap, vmap, fr, dataMap, st);
  } else if ((al_equal(opstr, "v.f16.widen") || al_equal(opstr, "v.f16.narrow"))) {
    return xaBeX64EmitF16(ins, d0Xloc, locMap, vmap, fr, dataMap, st);
  } else if (al_equal(opstr, "v.fma")) {
    return xaBeX64EmitVFma(ins, d0Xloc, args, valtbl, locMap, vmap, fr, dataMap, st);
  } else if (al_equal(opstr, "v.movemask")) {
    const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
    const srcOp = (al_truthy(hasTy) ? nth(1n, args) : head(args));
    return xaBeX64EmitVMovemask(d0Xloc, srcOp, valtbl, locMap, vmap, fr, dataMap, st);
  } else if ((al_equal(opstr, "v.pack") || al_equal(opstr, "v.packh"))) {
    const rem = ((pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type"))) ? tail(args) : args);
    return xaBeX64EmitXmmBinopEx(
      (al_equal(opstr, "v.packh") ? 102n : 101n),
      d0Xloc,
      nth(0n, rem),
      nth(1n, rem),
      locMap,
      vmap,
      fr,
      dataMap,
      st,
      "f64",
      null,
      true
    );
  } else if (al_equal(opstr, "v.broadcast")) {
    const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
    const srcOp = (al_truthy(hasTy) ? nth(1n, args) : head(args));
    return xaBeX64EmitVBroadcast(d0Xloc, d0Ty, srcOp, locMap, vmap, fr, dataMap, st);
  } else if (al_equal(opstr, "v.reduce")) {
    return xaBeX64EmitVReduce(d0Xloc, args, valtbl, locMap, vmap, fr, dataMap, st);
  } else if ((al_equal(opstr, "v.or") || al_equal(opstr, "v.and") || al_equal(opstr, "v.xor"))) {
    return xaBeX64EmitXmmBinopEx(
      (al_equal(opstr, "v.or") ? 83n : (al_equal(opstr, "v.and") ? 195n : 168n)),
      d0Xloc,
      nth(0n, args),
      nth(1n, args),
      locMap,
      vmap,
      fr,
      dataMap,
      st,
      "i64",
      null,
      true
    );
  } else if (al_equal(opstr, "v.widen")) {
    const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
    const srcOp = (al_truthy(hasTy) ? nth(1n, args) : head(args));
    return xaBeX64EmitVWidenMem(srcOp, d0Xloc, d0Ty, locMap, vmap, fr, dataMap, st);
  } else if (al_equal(opstr, "v.extract")) {
    const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
    const rem = (al_truthy(hasTy) ? tail(args) : args);
    const srcOp = nth(0n, rem);
    const k = xaAirVOpArg1(nth(1n, rem));
    const sXloc = (
      al_eq(xaAirVOpTag(srcOp), sym("var"))
        ? xaBeX64VregLoc(xaAirVOpArg1(srcOp), locMap, vmap, fr)
        : null
    );
    const sx = ((sXloc === null) ? -1n : xaBeX64OpXmmId(sXloc));
    const dx = xaBeX64OpXmmId(d0Xloc);
    const f64P = (al_equal(al_str(d0Ty), "f64") && (al_bool((k === 0n)) || al_bool((k === 1n))));
    if ((al_truthy(f64P) && (k === 0n) && (sx >= 0n))) {
      return xaBeX64StoreXmm(d0Xloc, sx, fr, st);
    } else if ((al_truthy(f64P) &&
      pairp(sXloc) &&
      (al_eq(head(sXloc), sym("mem")) || al_eq(head(sXloc), sym("mem-simd"))) &&
      numberp(tail(sXloc)) &&
      (dx >= 0n))) {
      return xaBeX64Emit([95n, dx, 5n, al_wrap((tail(sXloc) + al_wrap((k * 8n))))], st);
    } else if ((al_truthy(f64P) &&
      pairp(sXloc) &&
      (al_eq(head(sXloc), sym("mem")) || al_eq(head(sXloc), sym("mem-simd"))) &&
      numberp(tail(sXloc)) &&
      al_truthy(xaBeX64XmmFreeP(fr, 15n)))) {
      const __th_1 = st;
      const __th_2 = xaBeX64Emit([95n, 15n, 5n, al_wrap((tail(sXloc) + al_wrap((k * 8n))))], __th_1);
      return xaBeX64StoreXmm(d0Xloc, 15n, fr, __th_2);
    } else if ((al_truthy(f64P) &&
      (k === 1n) &&
      (sx >= 0n) &&
      (dx < 0n) &&
      al_truthy(xaBeX64XmmFreeP(fr, 15n)))) {
      const __th_1 = st;
      const __th_2 = xaBeX64Emit([152n, 15n, sx], __th_1);
      const __th_3 = xaBeX64Emit([102n, 15n, 15n], __th_2);
      return xaBeX64StoreXmm(d0Xloc, 15n, fr, __th_3);
    } else {
      return xaBeX64EmitVExtractMem(srcOp, k, d0Xloc, d0Ty, valtbl, locMap, vmap, fr, dataMap, st);
    }
  } else {
    throw new Error(("Unsupported AIR-L instruction in xa_be_x64: " + opstr));
  }
}

/** `h` dispatch arm extracted from `xa-be-x64-lower-inst-op` to keep the main dispatcher under the 150-LOC fn cap. */
export function xaBeX64LowerInstOpH(ins: unknown, ipos: unknown, airFn: unknown, ctx: unknown, st: unknown, opstr: unknown, c0: unknown, c2: unknown, args: unknown, dsts: unknown, dataMap: unknown, locMap: unknown, vmap: unknown, fr: unknown, valtbl: unknown, hasD0: unknown, d0: unknown, d0Ty: unknown, d0Xloc: unknown): unknown {
  if (al_equal(opstr, "h.const")) {
    return xaBeX64StoreConstXloc(d0Xloc, head(args), true, dataMap, st);
  } else if (al_equal(opstr, "h.refine")) {
    return xaBeX64MoveOpToXloc(d0Xloc, head(args), locMap, vmap, fr, null, dataMap, st);
  } else if (al_equal(opstr, "h.clo.new")) {
    return xaBeX64EmitCloNew(d0Xloc, args, al_vec_ref(ctx, 0n), locMap, vmap, fr, dataMap, st);
  } else if (al_equal(opstr, "h.mv.call")) {
    return xaBeX64EmitCallClo(dsts, args, locMap, vmap, fr, valtbl, dataMap, st);
  } else if (al_equal(opstr, "h.arena.enter")) {
    return xaBeX64Emit([9n, "rt_arena_enter"], st);
  } else if (al_equal(opstr, "h.arena.exit")) {
    return xaBeX64EmitArenaExit(dsts, args, ipos, al_vec_ref(ctx, 5n), locMap, vmap, fr, dataMap, st);
  } else if (al_equal(opstr, "h.catch.enter")) {
    return xaBeX64EmitCatchEnter(args, al_vec_ref(ctx, 6n), al_vec_ref(ctx, 7n), st);
  } else if (al_equal(opstr, "h.catch.exit")) {
    const __th_1 = st;
    const __th_2 = xaBeX64Emit([70n, 11n, 208n], __th_1);
    const __th_3 = xaBeX64Emit([2n, 11n, 11n, 0n], __th_2);
    const __th_4 = xaBeX64Emit([71n, 208n, 11n], __th_3);
    return xaBeX64Emit([163n, 11n, 11n], __th_4);
  } else {
    throw new Error(("Unsupported AIR-L instruction in xa_be_x64: " + opstr));
  }
}

/** Emit zero-scrubs for caller-saved MV regs rcx(1)/rdx(2)/r8(8) not holding any live handler param in `xlocs`. */
export function xaBeX64ScrubUnusedMvRegs(xlocs: unknown, lives: unknown, mask: unknown, st: unknown): unknown {
  if ((xlocs === null)) {
    const st1 = (((mask & 2n) === 0n) ? xaBeX64Emit([163n, 1n, 1n], st) : st);
    const st2 = (((mask & 4n) === 0n) ? xaBeX64Emit([163n, 2n, 2n], st1) : st1);
    if (((mask & 256n) === 0n)) {
      return xaBeX64Emit([163n, 8n, 8n], st2);
    } else {
      return st2;
    }
  } else {
    const g = (al_truthy(head(lives)) ? xaBeX64OpGprId(head(xlocs)) : -1n);
    return xaBeX64ScrubUnusedMvRegs(tail(xlocs), tail(lives), ((g >= 0n) ? (mask | al_wrap((1n << (g & 63n)))) : mask), st);
  }
}

/**
 * `c` dispatch arm extracted from `xa-be-x64-lower-inst-op` (argument setup, call, results; see
 * `xa-be-x64-lower-inst-op-c` for the cold-block save plan around it).
 */
export function xaBeX64LowerCallOp(ins: unknown, ctx: unknown, st: unknown, opstr: unknown, args: unknown, dsts: unknown, dataMap: unknown, locMap: unknown, vmap: unknown, fr: unknown, valtbl: unknown): unknown {
  const rdsts = xaBeX64MvLiveDsts(dsts, al_vec_ref(ctx, 8n));
  if ((al_equal(opstr, "call") || al_equal(opstr, "call.u"))) {
    const cname = xaAirVCalleeName(args);
    const flbl = xaBeX64FnLbl(cname, al_vec_ref(ctx, 0n));
    const exactP = (
      al_bool((xaListLen(rdsts) > 1n)) &&
      al_bool((!(xaAirVGetAttr(xaAirInstAttrs(ins), "mv-exact") === null)))
    );
    const st0 = (((xaListLen(rdsts) > 1n) && (!al_truthy(exactP))) ? xaBeX64Emit([150n, 224n, 0n], st) : st);
    const st1 = (() => {
      const __th_1 = st0;
      const __th_2 = xaBeX64EmitFixedArgsSetup(tail(args), null, valtbl, locMap, vmap, fr, dataMap, __th_1);
      return xaBeX64Emit([9n, flbl], __th_2);
    })();
    if (al_truthy(exactP)) {
      return xaBeX64EmitRecvExact(rdsts, locMap, vmap, fr, st1);
    } else {
      return xaBeX64MvPostClear(dsts, rdsts, xaBeX64EmitRecvResults(rdsts, locMap, vmap, fr, st1));
    }
  } else if (al_equal(opstr, "call.rt")) {
    return xaBeX64MvPostClear(
      dsts,
      rdsts,
      xaBeX64EmitCallRt(rdsts, args, locMap, vmap, fr, valtbl, dataMap, st)
    );
  } else if (al_equal(opstr, "call.ext")) {
    const td = ((al_len(ctx) > 13n) ? al_vec_ref(ctx, 13n) : null);
    return xaBeX64EmitCallExtTd(dsts, args, locMap, vmap, fr, valtbl, dataMap, td, st);
  } else if (al_equal(opstr, "call.ext.raw")) {
    const td = ((al_len(ctx) > 13n) ? al_vec_ref(ctx, 13n) : null);
    return xaBeX64EmitCallExtRawTd(dsts, args, locMap, vmap, fr, valtbl, dataMap, td, st);
  } else if (al_equal(opstr, "call.clo")) {
    return xaBeX64MvPostClear(
      dsts,
      rdsts,
      xaBeX64EmitCallClo(rdsts, args, locMap, vmap, fr, valtbl, dataMap, st)
    );
  } else {
    throw new Error(("Unsupported AIR-L instruction in xa_be_x64: " + opstr));
  }
}

/** Count 64-bit integer multiply nodes in Mode-4 prep DAG `tdag` (`0..n-1`). */
export function xaBeX64LfPrepMulCnt(tdag: unknown, i: bigint, n: bigint, acc: bigint): bigint {
  if ((i >= n)) {
    return acc;
  } else {
    const nd = al_vec_ref(tdag, i);
    return xaBeX64LfPrepMulCnt(tdag, al_wrap((i + 1n)), n, ((al_eq(head(nd), sym("bin")) && al_eq(nth(1n, nd), sym("mul"))) ? al_wrap((acc + 1n)) : acc));
  }
}

/** Prepend 4 forward scalar lanes loading `[base + u-idx + disp + 8*j]` followed by `lane0` onto reversed `acc`. */
// local
function xaBeX64LfSc32Lanes(dst: unknown, base: unknown, uIdx: unknown, disp: unknown, lane0: unknown, j: bigint, acc: unknown): unknown {
  if ((j >= 4n)) {
    return acc;
  } else {
    return xaBeX64LfSc32Lanes(dst, base, uIdx, disp, lane0, al_wrap((j + 1n)), xaRevPrepend(lane0, cons([187n, dst, base, uIdx, (disp + al_wrap((8n * j)))], acc)));
  }
}

/**
 * Build a 4x-unrolled scalar untagged byte-index IV loop for Mode-4 serial-mul folds whose prep DAG has <= 2 muls.
 * Runs at the exact serial fold latency floor without 256-bit cross-domain extract or per-lane `sar` overhead.
 */
export function xaBeX64LfBuildSc32(lh: unknown, lf: unknown, uIdx: unknown, exitLive: unknown, origRev: unknown, cmod: unknown): unknown {
  const kind = nth(0n, lf);
  const cnt = nth(1n, lf);
  const lim = nth(2n, lf);
  const idxR = nth(3n, lf);
  const step = nth(4n, lf);
  const base = nth(5n, lf);
  const disp = nth(6n, lf);
  const dst = nth(15n, lf);
  const lane0 = nth(16n, lf);
  const jlrP = al_eq(kind, sym("jl-r"));
  const al = xaBeX64AvxAllocLbls((al_truthy(jlrP) ? 3n : 1n), cmod, null);
  const ls = head(al);
  const cm1 = tail(al);
  const lLp = nth(0n, ls);
  const lOrig = (al_truthy(jlrP) ? nth(1n, ls) : null);
  const lDone = (al_truthy(jlrP) ? nth(2n, ls) : null);
  const p0 = [[0n, lh]];
  const p1 = (
    al_truthy(jlrP)
      ? cons([5n, "o", lOrig], cons([11n, uIdx, step], cons([1n, uIdx, lim], p0)))
      : p0
  );
  const p2 = ((step === 256n) ? cons([36n, uIdx, 3n], cons([1n, uIdx, cnt], p1)) : cons([1n, uIdx, cnt], p1));
  const b0 = cons([0n, lLp], cons([191n], p2));
  const b1 = xaBeX64LfSc32Lanes(dst, base, uIdx, disp, lane0, 0n, b0);
  const b2 = cons(
    [5n, "l", lLp],
    cons(
      (al_truthy(jlrP) ? [22n, cnt, lim] : [10n, cnt, lim]),
      cons([11n, cnt, step], cons([11n, uIdx, 32n], b1))
    )
  );
  const e1 = (
    ((idxR >= 0n) && (step === 256n) && (!((exitLive & al_wrap((1n << (idxR & 63n)))) === 0n)))
      ? cons([36n, idxR, 3n], cons([1n, idxR, cnt], b2))
      : b2
  );
  if ((!al_truthy(jlrP))) {
    return cons(reverse(e1), cm1);
  } else {
    const sc = cons([0n, lOrig], xaAppendFast(xaBeX64AvxRetargetSc(origRev, lOrig), [[0n, lDone]]));
    return cons(xaRevPrepend(cons([7n, lDone], e1), sc), cm1);
  }
}

/**
 * Collect extra invariant operands and mask flags (`oy` for `not`, `zy` for `neg`) needed by Mode-5 `fops`.
 * Returns `(list extra-invs need-oy need-zy)` or nil if any op in `fops` is unsupported by 256-bit AVX-512VL+DQ.
 */
// local
function xaBeX64St512ScanFops(fops: unknown, ex: unknown, oy: unknown, zy: unknown): unknown {
  if ((fops === null)) {
    return [reverse(ex), oy, zy];
  } else {
    const f = head(fops);
    const op = nth(0n, f);
    const arg = nth(1n, f);
    if (al_eq(op, sym("not"))) {
      return xaBeX64St512ScanFops(tail(fops), ex, true, zy);
    } else if (al_eq(op, sym("neg"))) {
      return xaBeX64St512ScanFops(tail(fops), ex, oy, true);
    } else if ((al_eq(op, sym("shl")) || al_eq(op, sym("shr")) || al_eq(op, sym("ror")))) {
      if ((numberp(arg) && (!f64p(arg)) && (arg >= 0n) && (arg <= 63n))) {
        return xaBeX64St512ScanFops(tail(fops), ex, oy, zy);
      } else {
        return null;
      }
    } else if ((al_eq(op, sym("add")) ||
      al_eq(op, sym("sub")) ||
      al_eq(op, sym("xor")) ||
      al_eq(op, sym("and")) ||
      al_eq(op, sym("or")) ||
      al_eq(op, sym("mul")))) {
      if (al_eq(arg, sym("k"))) {
        return xaBeX64St512ScanFops(tail(fops), ex, oy, zy);
      } else if ((pairp(arg) && (al_eq(head(arg), sym("reg")) || al_eq(head(arg), sym("imm"))))) {
        return xaBeX64St512ScanFops(tail(fops), (al_truthy(member(arg, ex)) ? ex : cons(arg, ex)), oy, zy);
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Emit a single 256-bit AVX-512VL+DQ binary op (`add/sub/xor/and/or` or `mul` via `op 264 vpmullq`). */
// local
function xaBeX64St512Bin(op: unknown, d: unknown, s1: unknown, s2: unknown): unknown {
  if (al_eq(op, sym("mul"))) {
    return [264n, d, s1, s2];
  } else {
    return xaBeX64AvxV256Bin(op, d, s1, s2);
  }
}

/** Decrement remaining use count of `cid` in Mode-5 AVX-512VL+DQ DAG emission, returning `(cons rem1 free1)`. */
// local
function xaBeX64St512Dec(cid: unknown, keepY: unknown, tdag: unknown, rem: unknown, loc: unknown, free: unknown): unknown {
  const r1 = al_wrap((al_vec_ref(rem, cid) - 1n));
  const rem1 = i64VecSet(rem, cid, r1);
  const tag = head(al_vec_ref(tdag, cid));
  if (((!(al_eq(tag, sym("inv")))) &&
    (!(al_eq(tag, sym("iv")))) &&
    (!(al_eq(tag, sym("acc")))) &&
    (r1 === 0n) &&
    (!(al_vec_ref(loc, cid) === keepY)))) {
    return cons(rem1, cons(al_vec_ref(loc, cid), free));
  } else {
    return cons(rem1, free);
  }
}

/** True when DAG node `cid` is a non-pinned temp whose last remaining use is the current op. */
// local
function xaBeX64St512DiesP(cid: unknown, tdag: unknown, rem: unknown): unknown {
  const tag = head(al_vec_ref(tdag, cid));
  return (
    al_bool((!(al_eq(tag, sym("inv"))))) &&
    (
      al_bool((!(al_eq(tag, sym("iv"))))) &&
      (al_bool((!(al_eq(tag, sym("acc"))))) && al_bool((al_vec_ref(rem, cid) === 1n)))
    )
  );
}

/** Emit 256-bit AVX-512VL+DQ prep DAG nodes `i..n-1` (`vpmullq` for `mul`, `vprolq` for `ror`), or nil on exhaustion. */
// local
function xaBeX64St512Dag(i: bigint, n: bigint, tdag: unknown, rem: unknown, loc: unknown, invYs: unknown, oy: bigint, zy: bigint, free: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return [loc, free, acc];
  } else {
    const nd = al_vec_ref(tdag, i);
    const tag = head(nd);
    if (al_eq(tag, sym("inv"))) {
      return xaBeX64St512Dag(al_wrap((i + 1n)), n, tdag, rem, i64VecSet(loc, i, al_vec_ref(invYs, nth(1n, nd))), invYs, oy, zy, free, acc);
    } else if (al_eq(tag, sym("un"))) {
      const op = nth(1n, nd);
      const a = nth(2n, nd);
      const ra = al_vec_ref(loc, a);
      const ru = xaBeX64St512DiesP(a, tdag, rem);
      if (((!al_truthy(ru)) && (free === null))) {
        return null;
      } else {
        const d = (al_truthy(ru) ? ra : head(free));
        const f1 = (al_truthy(ru) ? free : tail(free));
        const ins = (al_eq(op, sym("not")) ? [113n, d, ra, oy] : [249n, d, zy, ra]);
        const dr = xaBeX64St512Dec(a, d, tdag, rem, loc, f1);
        return xaBeX64St512Dag(al_wrap((i + 1n)), n, tdag, head(dr), i64VecSet(loc, i, d), invYs, oy, zy, tail(dr), cons(ins, acc));
      }
    } else if (al_eq(tag, sym("sh"))) {
      const op = nth(1n, nd);
      const a = nth(2n, nd);
      const k = nth(3n, nd);
      const ra = al_vec_ref(loc, a);
      const ru = xaBeX64St512DiesP(a, tdag, rem);
      if (((k < 0n) || (k > 63n) || ((!al_truthy(ru)) && (free === null)))) {
        return null;
      } else {
        const d = (al_truthy(ru) ? ra : head(free));
        const f1 = (al_truthy(ru) ? free : tail(free));
        const a1 = ((al_eq(op, sym("ror")) && (k === 0n)) ? ((d === ra) ? acc : cons([174n, d, ra, ra], acc)) : (al_eq(op, sym("ror")) ? cons([265n, d, ra, al_wrap((64n - k))], acc) : (al_eq(op, sym("shr")) ? cons([253n, d, ra, k], acc) : cons([254n, d, ra, k], acc))));
        const dr = xaBeX64St512Dec(a, d, tdag, rem, loc, f1);
        return xaBeX64St512Dag(al_wrap((i + 1n)), n, tdag, head(dr), i64VecSet(loc, i, d), invYs, oy, zy, tail(dr), a1);
      }
    } else if (al_eq(tag, sym("bin"))) {
      const op = nth(1n, nd);
      const a = nth(2n, nd);
      const b = nth(3n, nd);
      const ra = al_vec_ref(loc, a);
      const rb = al_vec_ref(loc, b);
      const raOk = xaBeX64St512DiesP(a, tdag, rem);
      const rbOk = ((!al_truthy(raOk)) ? xaBeX64St512DiesP(b, tdag, rem) : null);
      const ru = (al_truthy(raOk) ? raOk : rbOk);
      if (((!al_truthy(ru)) && (free === null))) {
        return null;
      } else {
        const d = (al_truthy(raOk) ? ra : (al_truthy(rbOk) ? rb : head(free)));
        const f1 = (al_truthy(ru) ? free : tail(free));
        const a1 = cons(xaBeX64St512Bin(op, d, ra, rb), acc);
        const d1 = xaBeX64St512Dec(a, d, tdag, rem, loc, f1);
        const d2 = xaBeX64St512Dec(b, d, tdag, head(d1), loc, tail(d1));
        return xaBeX64St512Dag(al_wrap((i + 1n)), n, tdag, head(d2), i64VecSet(loc, i, d), invYs, oy, zy, tail(d2), a1);
      }
    } else {
      return null;
    }
  }
}

/** Emit 256-bit AVX-512VL+DQ fold ops `fops` updating 4-lane accumulator `ymm-v` from `res-y`, onto reversed `acc`. */
// local
function xaBeX64St512Fops(fops: unknown, ymmV: bigint, resY: bigint, oy: bigint, zy: bigint, fm: unknown, acc: unknown): unknown {
  if ((fops === null)) {
    return acc;
  } else {
    const f = head(fops);
    const op = nth(0n, f);
    const arg = nth(1n, f);
    const a1 = (al_eq(op, sym("not")) ? cons([113n, ymmV, ymmV, oy], acc) : (al_eq(op, sym("neg")) ? cons([249n, ymmV, zy, ymmV], acc) : (al_eq(op, sym("shl")) ? cons([254n, ymmV, ymmV, arg], acc) : (al_eq(op, sym("shr")) ? cons([253n, ymmV, ymmV, arg], acc) : (al_eq(op, sym("ror")) ? ((arg === 0n) ? acc : cons([265n, ymmV, ymmV, al_wrap((64n - arg))], acc)) : (al_eq(arg, sym("k")) ? cons(xaBeX64St512Bin(op, ymmV, ymmV, resY), acc) : cons(xaBeX64St512Bin(op, ymmV, ymmV, (fm.get(arg) ?? null)), acc)))))));
    return xaBeX64St512Fops(tail(fops), ymmV, resY, oy, zy, fm, a1);
  }
}

/** Assign sequential YMM registers starting at `y` to `ex` invariants, returning `(list fm-map emit-acc next-y)`. */
// local
function xaBeX64St512BcastEx(ex: unknown, y: bigint, tmp: unknown, fm: unknown, acc: unknown): unknown {
  if ((ex === null)) {
    return [fm, acc, y];
  } else {
    const ic = head(ex);
    const a1 = (
      al_eq(head(ic), sym("reg"))
        ? cons([256n, y, y], cons([259n, y, tail(ic)], acc))
        : cons([256n, y, y], cons([259n, y, tmp], cons([4n, tmp, tail(ic)], acc)))
    );
    return xaBeX64St512BcastEx(tail(ex), al_wrap((y + 1n)), tmp, mapPut(fm, ic, y), a1);
  }
}

/** Emit `ns` 32-byte stripes of pure 256-bit AVX-512VL+DQ prep + fold onto reversed `acc`. */
// local
function xaBeX64St512Stripes(base: unknown, uIdx: unknown, disp: unknown, ns: bigint, dagRev: unknown, ymmV: bigint, resY: bigint, oy: bigint, zy: bigint, fm: unknown, fops: unknown, acc: unknown): unknown {
  const a0 = xaAppendFast(dagRev, cons([210n, 0n, base, uIdx, disp, 0n, 3n], acc));
  const a1 = xaBeX64St512Fops(fops, ymmV, resY, oy, zy, fm, a0);
  if ((ns <= 1n)) {
    return a1;
  } else {
    return xaBeX64St512Stripes(base, uIdx, (disp + 32n), al_wrap((ns - 1n)), dagRev, ymmV, resY, oy, zy, fm, fops, a1);
  }
}

/**
 * Wrap an AVX2 Mode-5H result `pp` with an outer `rt_has_avx512vl_dq`-guarded pure 256-bit EVEX 4-lane stripe arm
 * using `op 264` (`vpmullq`) and `op 265` (`vprolq`), keeping `pp` intact as the AVX2/scalar fallback.
 */
export function xaBeX64StTryAvx512(lh: unknown, st: unknown, exitLive: unknown, pp: unknown, gTmp: unknown, uIdx: unknown, tdag: unknown, invs: unknown, rtid: unknown, u1: unknown, needOy0: unknown, needZy0: unknown, fops: unknown): unknown {
  const sf = xaBeX64St512ScanFops(fops, null, needOy0, needZy0);
  if (((sf === null) || (pp === null))) {
    return pp;
  } else {
    const ex = nth(0n, sf);
    const needOy = nth(1n, sf);
    const needZy = nth(2n, sf);
    const kind = nth(0n, st);
    const cnt = nth(1n, st);
    const lim = nth(2n, st);
    const idxR = nth(3n, st);
    const copyR = nth(4n, st);
    const step = nth(5n, st);
    const tgd = nth(6n, st);
    const ns = nth(7n, st);
    const base = nth(8n, st);
    const disp = nth(9n, st);
    const vs = nth(10n, st);
    const limR = (al_eq(kind, sym("jl-r")) ? lim : (al_eq(kind, sym("jl-m")) ? tail(lim) : -1n));
    const ninv = xaListLen(invs);
    const nex = xaListLen(ex);
    const yEx = al_wrap((2n + ninv));
    const yOy = al_wrap((yEx + nex));
    const oy = (al_truthy(needOy) ? yOy : -1n);
    const yZy = (al_truthy(needOy) ? al_wrap((yOy + 1n)) : yOy);
    const zy = (al_truthy(needZy) ? yZy : -1n);
    const ymmV = (al_truthy(needZy) ? al_wrap((yZy + 1n)) : yZy);
    if (((ymmV > 13n) || (!(al_truthy(xaBeX64I32Fits((disp + al_wrap((32n * al_wrap((ns - 1n))))))))))) {
      return pp;
    } else {
      const invYs = xaAirListToVec(xaBeX64St512Seq(2n, ninv, null));
      const fys = tail(xaBeX64AvxFreeList(al_wrap((ymmV + 1n)), null));
      const loc0 = i64VecSet(new Array(al_idx(al_len(tdag))).fill(-1n), 0n, 0n);
      const dr = xaBeX64St512Dag(1n, al_len(tdag), tdag, u1, loc0, invYs, oy, zy, fys, null);
      if ((dr === null)) {
        return pp;
      } else {
        const resY = al_vec_ref(nth(0n, dr), rtid);
        const dagRev = nth(2n, dr);
        const al = xaBeX64AvxAllocLbls(3n, tail(pp), null);
        const ls = head(al);
        const cm1 = tail(al);
        const l512 = nth(0n, ls);
        const lAvx2 = nth(1n, ls);
        const lDone = nth(2n, ls);
        const a0 = [[0n, lh]];
        const a1 = (al_eq(kind, sym("jl-m")) ? cons(
          [5n, "o", lAvx2],
          cons(
            [11n, gTmp, step],
            cons([5n, "ge", lAvx2], cons([22n, cnt, gTmp], cons([2n, gTmp, 5n, head(lim)], a0)))
          )
        ) : (al_eq(kind, sym("jl-r")) ? cons(
          [5n, "o", lAvx2],
          cons([11n, gTmp, step], cons([1n, gTmp, lim], cons([5n, "ge", lAvx2], cons([22n, cnt, lim], a0))))
        ) : cons([5n, "ge", lAvx2], cons([10n, cnt, lim], a0))));
        const a2 = cons(
          [5n, "l", lAvx2],
          cons(
            [10n, gTmp, al_wrap((4n * step))],
            cons(
              [5n, "o", lAvx2],
              cons(
                [24n, gTmp, cnt],
                cons(
                  (al_eq(kind, sym("jl-m")) ? [2n, gTmp, 5n, head(lim)] : (al_eq(kind, sym("jl-r")) ? [1n, gTmp, lim] : [4n, gTmp, lim])),
                  a1
                )
              )
            )
          )
        );
        const p0 = cons([5n, "e", lAvx2], cons([28n, gTmp, gTmp], cons([16n, gTmp, "rt_has_avx512vl_dq"], a2)));
        const p1 = xaBeX64AvxEmitConsts(invs, 0n, invYs, new Map(), uIdx, p0);
        const exr = xaBeX64St512BcastEx(ex, yEx, uIdx, new Map(), p1);
        const fm = nth(0n, exr);
        const p2 = xaBeX64AvxEmitV256Masks([null, null, oy, zy, null, null, null, null, null, null], nth(1n, exr));
        const p3 = cons(
          [257n, ymmV, ymmV, 0n, 1n],
          cons(
            [252n, 0n, 0n, 1n],
            cons(
              [259n, 1n, nth(3n, vs)],
              cons(
                [259n, 0n, nth(2n, vs)],
                cons([252n, ymmV, ymmV, 0n], cons([259n, 0n, nth(1n, vs)], cons([259n, ymmV, nth(0n, vs)], p2)))
              )
            )
          )
        );
        const p4 = (al_eq(kind, sym("jl-m")) ? cons([2n, limR, 5n, head(lim)], p3) : p3);
        const p5 = (al_truthy(tgd) ? cons([36n, uIdx, 3n], cons([1n, uIdx, cnt], p4)) : cons([1n, uIdx, cnt], p4));
        const b0 = cons([0n, l512], cons([191n], p5));
        const b1 = xaBeX64St512Stripes(base, uIdx, disp, ns, dagRev, ymmV, resY, oy, zy, fm, fops, b0);
        const b2 = cons(
          [5n, "l", l512],
          cons(
            (al_eq(kind, sym("jl-i")) ? [10n, cnt, lim] : [22n, cnt, limR]),
            cons([11n, cnt, step], cons([11n, uIdx, al_wrap((32n * ns))], b1))
          )
        );
        const e0 = cons(
          [260n, nth(3n, vs), 1n],
          cons(
            [255n, 1n, 0n, 238n],
            cons(
              [260n, nth(2n, vs), 0n],
              cons(
                [260n, nth(1n, vs), 1n],
                cons([255n, 1n, ymmV, 238n], cons([260n, nth(0n, vs), ymmV], cons([258n, 0n, ymmV, 1n], b2)))
              )
            )
          )
        );
        const e1 = cons([105n], e0);
        const e2 = (
          ((copyR >= 0n) && (!((exitLive & al_wrap((1n << (copyR & 63n)))) === 0n)))
            ? cons([1n, copyR, cnt], e1)
            : e1
        );
        const e3 = (
          ((idxR >= 0n) && (!((exitLive & al_wrap((1n << (idxR & 63n)))) === 0n)))
            ? cons([36n, idxR, 3n], cons([1n, idxR, cnt], e2))
            : e2
        );
        const fb = cons([0n, lAvx2], xaAppendFast(tail(head(pp)), [[0n, lDone]]));
        return cons(xaRevPrepend(cons([7n, lDone], e3), fb), cm1);
      }
    }
  }
}

/** Build sequential integer list `[start, start + cnt)` in forward order. */
// local
function xaBeX64St512Seq(start: bigint, cnt: bigint, acc: unknown): unknown {
  if ((cnt <= 0n)) {
    return reverse(acc);
  } else {
    return xaBeX64St512Seq(al_wrap((start + 1n)), al_wrap((cnt - 1n)), cons(start, acc));
  }
}

