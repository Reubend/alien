// [Alien pure view (ts) | 105 fns, 0 structs | 2 effectful]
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

/** Materialize `sp + off` into GPR rd (using `add rd, sp, #0` for off 0 since `mov` from sp needs the add form). */
export function xaBeA64EmitSpAddr(rd: unknown, off: unknown, st: unknown): unknown {
  if ((off === 0n)) {
    return xaBeA64Emit([sym("add-i"), rd, 31n, 0n], st);
  } else {
    return xaBeA64EmitAddOff(rd, 31n, off, 17n, st);
  }
}

/** Normalize an FFI type token (symbol/string/c-fn AST) to a lowercase string or the c-fn AST itself. */
export function xaBeA64FfiNormTy(ty: unknown): unknown {
  if (symbolp(ty)) {
    return stringDowncase(al_str(ty));
  } else if (stringp(ty)) {
    return stringDowncase(ty);
  } else {
    return ty;
  }
}

/** Extract the FFI type from a `(name . ty)` (extern/export) or `(name ty)` (callback descriptor) parameter entry. */
export function xaBeA64FfiParamTy(p: unknown): unknown {
  if ((!pairp(p))) {
    return xaBeA64FfiNormTy(p);
  } else if (al_truthy(xaFfiCFnTyP(p))) {
    return p;
  } else if (al_truthy(xaFfiCFnTyP(tail(p)))) {
    return tail(p);
  } else if (pairp(tail(p))) {
    return xaBeA64FfiNormTy(head(tail(p)));
  } else {
    return xaBeA64FfiNormTy(tail(p));
  }
}

/** Convert FFI parameter entries of either shape to canonical `(name . ty)` pairs for `xa-ffi-classify-args`. */
export function xaBeA64FfiCanonParamsLoop(ps: unknown, idx: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const p = head(ps);
    const nm = (pairp(p) ? al_str(head(p)) : ("a" + al_str(idx)));
    return xaBeA64FfiCanonParamsLoop(tail(ps), al_wrap((idx + 1n)), cons(cons(nm, xaBeA64FfiParamTy(p)), acc));
  }
}

/** Look up an `extern-c` declaration matching `c-name` inside `exts`, returning its param list or nil. */
export function xaBeA64FindExternParams(cName: unknown, exts: unknown): unknown {
  if ((exts === null)) {
    return null;
  } else if (al_equal(xaFfiExtCSym(head(exts)), cName)) {
    return xaFfiExtParams(head(exts));
  } else {
    return xaBeA64FindExternParams(cName, tail(exts));
  }
}

/** Build a list of FFI type descriptors for `cargs` from `extern-c` metadata or AIR operand types. */
export function xaBeA64ExtArgTysLoop(cargs: unknown, extPs: unknown, valtbl: unknown, acc: unknown): unknown {
  if ((cargs === null)) {
    return reverse(acc);
  } else {
    const op = head(cargs);
    const ty = (
      pairp(extPs)
        ? xaBeA64FfiParamTy(head(extPs))
        : (() => {
          const oty = xaAirVOpType(op, valtbl);
          if ((oty === null)) {
            return "i64";
          } else {
            return oty;
          }
        })()
    );
    const nextPs = (pairp(extPs) ? tail(extPs) : null);
    return xaBeA64ExtArgTysLoop(tail(cargs), nextPs, valtbl, cons(ty, acc));
  }
}

/** Classify AArch64 FFI arguments via `xa-ffi-classify-args`, failing closed on unexpected shapes. */
export function xaBeA64ClassifyArgs(params: unknown, tgtDesc: unknown, nfixed: unknown): unknown {
  if ((params === null)) {
    return null;
  } else {
    const td = ((tgtDesc === null) ? xaTgtLookup("aarch64-linux") : tgtDesc);
    const res = xaFfiClassifyArgs(xaBeA64FfiCanonParamsLoop(params, 0n, null), td, nfixed);
    if ((pairp(res) && (xaListLen(res) === xaListLen(params)))) {
      return res;
    } else {
      throw new Error("xa-be-a64-classify-args: xa-ffi-classify-args returned invalid classification");
    }
  }
}

/** Compute the maximum byte offset + slot size across all stack-classified AArch64 C-ABI arguments. */
export function xaBeA64StackArgBytesLoop(clsList: unknown, appleP: unknown, mx: unknown): unknown {
  if ((clsList === null)) {
    return mx;
  } else {
    const e = head(clsList);
    if (al_equal(nth(1n, e), "stack")) {
      const end = al_wrap((nth(2n, e) + (al_truthy(appleP) ? nth(3n, e) : 8n)));
      return xaBeA64StackArgBytesLoop(tail(clsList), appleP, ((end > mx) ? end : mx));
    } else {
      return xaBeA64StackArgBytesLoop(tail(clsList), appleP, mx);
    }
  }
}

/** Store all stack-spilled `call.ext`/`call.ext.raw` arguments at `[sp + slot]` using scratch x16/x17/d30. */
export function xaBeA64EmitExtStackArgsLoop(clsList: unknown, cargs: unknown, argTys: unknown, appleP: unknown, nfixed: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  if ((clsList === null)) {
    return st;
  } else {
    const e = head(clsList);
    const idx = nth(0n, e);
    const cls = nth(1n, e);
    const off = nth(2n, e);
    const sz = nth(3n, e);
    if ((!(al_equal(cls, "stack")))) {
      return xaBeA64EmitExtStackArgsLoop(tail(clsList), cargs, argTys, appleP, nfixed, locMap, vmap, fr, dataMap, st);
    } else {
      const op = nth(idx, cargs);
      const fty = nth(idx, argTys);
      const varP = (al_truthy(appleP) ? (al_bool((nfixed > 0n)) && al_bool((idx >= nfixed))) : null);
      const st1 = (al_equal(fty, "f64") ? (() => {
        const __th_1 = st;
        const __th_2 = xaBeA64LoadOpFpr(op, 30n, locMap, vmap, fr, dataMap, __th_1);
        return xaBeA64EmitStoreOff(sym("d"), 30n, 31n, off, 17n, __th_2);
      })() : (al_equal(fty, "f32") ? (
        al_truthy(varP)
          ? (() => {
            const __th_1 = st;
            const __th_2 = xaBeA64LoadOpFprTyped(op, "f32", 30n, locMap, vmap, fr, dataMap, __th_1);
            const __th_3 = xaBeA64Emit([sym("fcvt-ds"), 30n, 30n], __th_2);
            return xaBeA64EmitStoreOff(sym("d"), 30n, 31n, off, 17n, __th_3);
          })()
          : (() => {
            const __th_1 = st;
            const __th_2 = xaBeA64LoadOpFprTyped(op, "f32", 30n, locMap, vmap, fr, dataMap, __th_1);
            return xaBeA64EmitStoreOff(sym("s"), 30n, 31n, off, 17n, __th_2);
          })()
      ) : (() => {
        const wk = ((!al_truthy(appleP)) ? sym("x") : ((sz === 1n) ? sym("b") : ((sz === 4n) ? sym("w") : sym("x"))));
        const __th_1 = st;
        const __th_2 = xaBeA64LoadOpGpr(op, 16n, locMap, vmap, fr, null, dataMap, __th_1);
        return xaBeA64EmitStoreOff(wk, 16n, 31n, off, 17n, __th_2);
      })()));
      return xaBeA64EmitExtStackArgsLoop(tail(clsList), cargs, argTys, appleP, nfixed, locMap, vmap, fr, dataMap, st1);
    }
  }
}

/** Partition register-classified C-ABI arguments into parcopy register pairs and immediate loads. */
export function xaBeA64ExtRegPairsLoop(clsList: unknown, cargs: unknown, vmap: unknown, locMap: unknown, regPairs: unknown, immRegs: unknown): unknown {
  if ((clsList === null)) {
    return cons(reverse(regPairs), reverse(immRegs));
  } else {
    const e = head(clsList);
    const idx = nth(0n, e);
    const cls = nth(1n, e);
    const slot = nth(2n, e);
    if ((al_equal(cls, "gpr") || al_equal(cls, "fpr"))) {
      const op = nth(idx, cargs);
      const tag = xaAirVOpTag(op);
      const dstReg = (
        al_equal(cls, "fpr")
          ? nth(slot, ["d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7"])
          : nth(slot, ["x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"])
      );
      if (al_eq(tag, sym("var"))) {
        const loc0 = xaBeA64RaLoc(locMap, xaAirRaVmapGet(vmap, xaAirVOpArg1(op)));
        return xaBeA64ExtRegPairsLoop(tail(clsList), cargs, vmap, locMap, cons(cons(dstReg, loc0), regPairs), immRegs);
      } else {
        return xaBeA64ExtRegPairsLoop(tail(clsList), cargs, vmap, locMap, regPairs, cons(cons(dstReg, op), immRegs));
      }
    } else {
      return xaBeA64ExtRegPairsLoop(tail(clsList), cargs, vmap, locMap, regPairs, immRegs);
    }
  }
}

/** Load register-classified C-ABI arguments into `x0..x7` / `d0..d7` via parallel copy. */
export function xaBeA64EmitExtRegArgs(clsList: unknown, cargs: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const pr = xaBeA64ExtRegPairsLoop(clsList, cargs, vmap, locMap, null, null);
  const regPairs = head(pr);
  const immRegs = tail(pr);
  const movs = xaBeA64ResolveParcopyFast(regPairs);
  if ((pairp(movs) && al_eq(head(movs), sym("err")))) {
    throw new Error(("A64 call.ext parcopy error: " + nth(1n, movs)));
  } else {
    const __th_1 = st;
    const __th_2 = xaBeA64EmitParcopyMovs(movs, fr, __th_1);
    return xaBeA64LoadImmCallArgs(immRegs, locMap, vmap, fr, dataMap, __th_2);
  }
}

/**
 * Lower `call.ext` (raw-p=nil) or `call.ext.raw` (raw-p=t) with 0..16 Linux/Apple stack args and one combined 16B-aligned frame.
 * Never touches x18; `call.ext.raw` performs zero x28/x27/x26/TC[70056] access.
 */
export function xaBeA64EmitCallExt(rawP: unknown, dsts: unknown, args: unknown, locMap: unknown, vmap: unknown, fr: unknown, valtbl: unknown, dataMap: unknown, cmodC: unknown, tgtDesc: unknown, st: unknown): unknown {
  const cName = xaAirVCalleeName(args);
  const nfixed = xaAirVOpArg1(nth(1n, args));
  const cargs = tail(tail(args));
  const argc = xaListLen(cargs);
  const appleP = ((!(tgtDesc === null)) ? xaTgtAppleP(tgtDesc) : null);
  const ffi = ((cmodC === null) ? null : xaCmodFfi(cmodC));
  const exts = (pairp(ffi) ? head(ffi) : null);
  const extPs0 = (al_truthy(rawP) ? null : xaBeA64FindExternParams(cName, exts));
  const extPs = (((!(extPs0 === null)) && (xaListLen(extPs0) === argc)) ? extPs0 : null);
  const argTys = xaBeA64ExtArgTysLoop(cargs, extPs, valtbl, null);
  const clsList = xaBeA64ClassifyArgs(argTys, tgtDesc, nfixed);
  const rawSpill = xaBeA64StackArgBytesLoop(clsList, appleP, 0n);
  const spillBytes = ((rawSpill > 0n) ? xaBeA64AlignUp(rawSpill, 16n) : 0n);
  const fpSegBytes = (al_truthy(rawP) ? 0n : 16n);
  const totalFrame = al_wrap((spillBytes + fpSegBytes));
  const st1 = ((totalFrame > 0n) ? xaBeA64EmitAddOff(31n, 31n, al_wrap((0n - totalFrame)), 17n, st) : st);
  const st2 = (al_truthy(rawP) ? st1 : ((spillBytes <= 504n) ? (() => {
    const __th_1 = st1;
    const __th_2 = xaBeA64Emit([sym("add-i12"), 17n, 28n, 17n], __th_1);
    const __th_3 = xaBeA64Emit([sym("ldr-x"), 16n, 17n, 424n], __th_2);
    const __th_4 = xaBeA64Emit([sym("stp-off"), 16n, 29n, 31n, al_div(spillBytes, 8n)], __th_3);
    const __th_5 = xaBeA64EmitSpAddr(16n, spillBytes, __th_4);
    const __th_6 = xaBeA64Emit([sym("str-x"), 16n, 17n, 424n], __th_5);
    return xaBeA64Emit([sym("stp-off"), 27n, 26n, 17n, 48n], __th_6);
  })() : (() => {
    const __th_1 = st1;
    const __th_2 = xaBeA64EmitLoadOff(sym("x"), 16n, 28n, 70056n, 17n, __th_1);
    const __th_3 = xaBeA64EmitStoreOff(sym("x"), 16n, 31n, spillBytes, 17n, __th_2);
    const __th_4 = xaBeA64EmitStoreOff(sym("x"), 29n, 31n, al_wrap((spillBytes + 8n)), 17n, __th_3);
    const __th_5 = xaBeA64EmitSpAddr(16n, spillBytes, __th_4);
    const __th_6 = xaBeA64Emit([sym("add-i12"), 17n, 28n, 17n], __th_5);
    const __th_7 = xaBeA64Emit([sym("str-x"), 16n, 17n, 424n], __th_6);
    return xaBeA64Emit([sym("stp-off"), 27n, 26n, 17n, 48n], __th_7);
  })()));
  const st3 = (() => {
    const __th_1 = st2;
    const __th_2 = xaBeA64EmitExtStackArgsLoop(clsList, cargs, argTys, appleP, nfixed, locMap, vmap, fr, dataMap, __th_1);
    const __th_3 = xaBeA64EmitExtRegArgs(clsList, cargs, locMap, vmap, fr, dataMap, __th_2);
    return xaBeA64Emit([sym("bl"), cName], __th_3);
  })();
  const st4 = (al_truthy(rawP) ? st3 : ((spillBytes <= 32760n) ? (() => {
    const __th_1 = st3;
    const __th_2 = xaBeA64Emit([sym("add-i12"), 17n, 28n, 17n], __th_1);
    const __th_3 = xaBeA64Emit([sym("ldp-off"), 27n, 26n, 17n, 48n], __th_2);
    const __th_4 = xaBeA64Emit([sym("ldr-x"), 16n, 31n, spillBytes], __th_3);
    return xaBeA64Emit([sym("str-x"), 16n, 17n, 424n], __th_4);
  })() : (() => {
    const __th_1 = st3;
    const __th_2 = xaBeA64Emit([sym("add-i12"), 17n, 28n, 17n], __th_1);
    const __th_3 = xaBeA64Emit([sym("ldp-off"), 27n, 26n, 17n, 48n], __th_2);
    const __th_4 = xaBeA64EmitLoadOff(sym("x"), 16n, 31n, spillBytes, 17n, __th_3);
    return xaBeA64EmitStoreOff(sym("x"), 16n, 28n, 70056n, 17n, __th_4);
  })()));
  const st5 = ((totalFrame > 0n) ? xaBeA64EmitAddOff(31n, 31n, totalFrame, 17n, st4) : st4);
  if ((dsts === null)) {
    return st5;
  } else {
    const d0 = head(dsts);
    const dty = xaAirVDstType(d0);
    const xloc = xaBeA64VregLoc(xaAirVDstName(d0), locMap, vmap, fr);
    if ((al_equal(dty, "f64") || al_equal(dty, "f32"))) {
      return xaBeA64StoreFpr(xloc, 0n, fr, st5);
    } else {
      return xaBeA64StoreGpr(xloc, 0n, st5);
    }
  }
}

/** Write tagged nil into RA-scheduled dead GC slots before arena exit to avoid evacuating dead arena objects. */
export function xaBeA64EmitScrubList(locs: unknown, fr: unknown, st: unknown): unknown {
  if ((locs === null)) {
    return st;
  } else {
    const xloc = xaBeA64ResolveLoc(head(locs), fr);
    return xaBeA64EmitScrubList(tail(locs), fr, xaBeA64StoreConstXloc(xloc, [sym("imm-nil")], null, null, st));
  }
}

/** Look up the GC locations scheduled for scrubbing at an arena-exit instruction position. */
export function xaBeA64FindScrubLocs(aePos: unknown, plan: unknown): unknown {
  if ((plan === null)) {
    return null;
  } else if ((nth(0n, head(plan)) === aePos)) {
    return nth(1n, head(plan));
  } else {
    return xaBeA64FindScrubLocs(aePos, tail(plan));
  }
}

/** Copy evacuated multi-value results from GC staging slots into `h.arena.exit` destinations. */
export function xaBeA64MoveStageToDsts(dsts: unknown, idx: unknown, argc: unknown, fr: unknown, locMap: unknown, vmap: unknown, st: unknown): unknown {
  if ((dsts === null)) {
    return st;
  } else {
    const d = head(dsts);
    const xloc = xaBeA64VregLoc(xaAirVDstName(d), locMap, vmap, fr);
    const st1 = (
      (idx < argc)
        ? xaBeA64MovXloc(xloc, cons(sym("mem"), xaBeA64StageSlotOff(fr, idx)), fr, st)
        : xaBeA64StoreConstXloc(xloc, [sym("imm-nil")], null, null, st)
    );
    return xaBeA64MoveStageToDsts(tail(dsts), al_wrap((idx + 1n)), argc, fr, locMap, vmap, st1);
  }
}

/** Lower `h.arena.exit`: scrub dead arena slots and call `rt_arena_exit` (single) or stage + `rt_arena_exit_mv` (multi). */
export function xaBeA64EmitArenaExit(dsts: unknown, args: unknown, ipos: unknown, raRes: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const nd = xaListLen(dsts);
  const slocs = xaBeA64FindScrubLocs(ipos, xaAirRaResScrubPlan(raRes));
  if ((nd <= 1n)) {
    const st1 = (
      pairp(args)
        ? xaBeA64LoadOpGpr(head(args), 0n, locMap, vmap, fr, null, dataMap, st)
        : xaBeA64Emit([sym("movz"), 0n, 7n, 0n], st)
    );
    const st2 = xaBeA64EmitScrubList(slocs, fr, st1);
    const st3 = xaBeA64Emit([sym("bl"), "rt_arena_exit"], st2);
    if ((nd === 1n)) {
      return xaBeA64StoreGpr(xaBeA64VregLoc(xaAirVDstName(head(dsts)), locMap, vmap, fr), 0n, st3);
    } else {
      return st3;
    }
  } else {
    const argc = xaListLen(args);
    const __th_1 = st;
    const __th_2 = xaBeA64StageArgsLoop(args, 0n, xaBeA64FrStageStart(fr), locMap, vmap, fr, dataMap, __th_1);
    const __th_3 = xaBeA64EmitScrubList(slocs, fr, __th_2);
    const __th_4 = xaBeA64Emit([sym("bl"), "rt_arena_exit_mv"], __th_3);
    const __th_5 = xaBeA64MoveStageToDsts(dsts, 0n, argc, fr, locMap, vmap, __th_4);
    return xaBeA64ScrubStageSlots(argc, fr, __th_5);
  }
}

/**
 * Lower `h.catch.enter`: push a 32-byte catch frame (prev, x29, sp, handler-pc) onto the
 * thread-context catch stack (`[x28 + 208]`) with overflow trap to `rt_err_catch_depth`.
 */
export function xaBeA64EmitCatchEnter(args: unknown, blkLblMap: unknown, bmap: unknown, st: unknown): unknown {
  const bref = head(args);
  const hbid = (bmap.get(xaAirVOpArg1(bref)) ?? null);
  const hlbl = xaBeA64BlockLabel(blkLblMap, hbid);
  const lzR = xaBeA64NewLbl(".Lctz_", st);
  const lzer = head(lzR);
  const lpR = xaBeA64NewLbl(".Lctp_", tail(lzR));
  const lpush = head(lpR);
  const leR = xaBeA64NewLbl(".Lcte_", tail(lpR));
  const lerr = head(leR);
  const __th_1 = tail(leR);
  const __th_2 = xaBeA64Emit([sym("ldr-x"), 1n, 28n, 208n], __th_1);
  const __th_3 = xaBeA64Emit([sym("cbz"), 1n, lzer], __th_2);
  const __th_4 = xaBeA64Emit([sym("add-i"), 2n, 1n, 32n], __th_3);
  const __th_5 = xaBeA64EmitAddOff(0n, 28n, 63392n, 17n, __th_4);
  const __th_6 = xaBeA64Emit([sym("cmp-r"), 2n, 0n], __th_5);
  const __th_7 = xaBeA64Emit([sym("bcond"), "cs", lerr], __th_6);
  const __th_8 = xaBeA64EmitCold([sym("lbl"), lerr], __th_7);
  const __th_9 = xaBeA64EmitCold([sym("bl"), "rt_err_catch_depth"], __th_8);
  const __th_10 = xaBeA64EmitCold([sym("brk"), 0n], __th_9);
  const __th_11 = xaBeA64Emit([sym("b"), lpush], __th_10);
  const __th_12 = xaBeA64Emit([sym("lbl"), lzer], __th_11);
  const __th_13 = xaBeA64EmitAddOff(2n, 28n, 8704n, 17n, __th_12);
  const __th_14 = xaBeA64Emit([sym("lbl"), lpush], __th_13);
  const __th_15 = xaBeA64Emit([sym("stp-off"), 1n, 29n, 2n, 0n], __th_14);
  const __th_16 = xaBeA64Emit([sym("mov-rr"), 0n, 31n], __th_15);
  const __th_17 = xaBeA64Emit([sym("adr-lbl"), 16n, hlbl], __th_16);
  const __th_18 = xaBeA64Emit([sym("stp-off"), 0n, 16n, 2n, 2n], __th_17);
  return xaBeA64Emit([sym("str-x"), 2n, 28n, 208n], __th_18);
}

/**
 * Scalar FP & Conversions
 * Lower 3-address scalar FP binary ops (`l.fadd/fsub/fmul/fdiv`), promoting f32 through f64 to match x64 semantics.
 */
export function xaBeA64EmitFprBinop(ffOp: unknown, dstXloc: unknown, opA: unknown, opB: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown, ety: unknown, f32P: unknown): unknown {
  const dx = xaBeA64OpFprId(dstXloc);
  const aXloc = (
    al_eq(xaAirVOpTag(opA), sym("var"))
      ? xaBeA64VregLoc(xaAirVOpArg1(opA), locMap, vmap, fr)
      : null
  );
  const bXloc = (
    al_eq(xaAirVOpTag(opB), sym("var"))
      ? xaBeA64VregLoc(xaAirVOpArg1(opB), locMap, vmap, fr)
      : null
  );
  const ax = ((aXloc === null) ? -1n : xaBeA64OpFprId(aXloc));
  const bx = ((bXloc === null) ? -1n : xaBeA64OpFprId(bXloc));
  const rD = ((dx >= 0n) ? dx : 30n);
  const sameAb = (
    al_bool((ax >= 0n)) &&
    (al_bool((bx >= 0n)) && (al_bool((ax === bx)) && al_eq(xaAirVOpTag(opA), sym("var"))))
  );
  const ra = (((ax >= 0n) && (!al_truthy(f32P))) ? ax : ((rD === 30n) ? 31n : 30n));
  const s0 = (
    ((ax >= 0n) && (!al_truthy(f32P)))
      ? st
      : xaBeA64LoadOpFprTyped(opA, ety, ra, locMap, vmap, fr, dataMap, st)
  );
  const rb = (al_truthy(sameAb) ? ra : (((bx >= 0n) && (!al_truthy(f32P))) ? bx : ((ra === 31n) ? 30n : 31n)));
  const s1 = (
    (al_truthy(sameAb) || ((bx >= 0n) && (!al_truthy(f32P))))
      ? s0
      : xaBeA64LoadOpFprTyped(opB, ety, rb, locMap, vmap, fr, dataMap, s0)
  );
  const s2 = (
    al_truthy(f32P)
      ? (() => {
        const s1a = xaBeA64Emit([sym("fcvt-ds"), ra, ra], s1);
        const s1b = (al_truthy(sameAb) ? s1a : xaBeA64Emit([sym("fcvt-ds"), rb, rb], s1a));
        const __th_1 = s1b;
        const __th_2 = xaBeA64Emit([ffOp, rD, ra, rb], __th_1);
        return xaBeA64Emit([sym("fcvt-sd"), rD, rD], __th_2);
      })()
      : xaBeA64Emit([ffOp, rD, ra, rb], s1)
  );
  return xaBeA64StoreFpr(dstXloc, rD, fr, s2);
}

/** Find the allocated FPR of an AIR operand, or report that it needs materialization. */
export function xaBeA64OpFprReg(op: unknown, locMap: unknown, vmap: unknown, fr: unknown): unknown {
  if (al_eq(xaAirVOpTag(op), sym("var"))) {
    return xaBeA64OpFprId(xaBeA64VregLoc(xaAirVOpArg1(op), locMap, vmap, fr));
  } else {
    return -1n;
  }
}

/**
 * Feed allocated operands directly to FMADD or FMSUB (`sub-p` selects `fmsub-*`). Use d30/d31 for
 * missing inputs and borrow a third register only when all inputs and the result lack registers.
 */
export function xaBeA64EmitFmaOp(subP: unknown, dstXloc: unknown, d0Ty: unknown, opA: unknown, opB: unknown, opC: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const f32P = al_equal(al_str(d0Ty), "f32");
  const ety = (al_truthy(f32P) ? "f32" : "f64");
  const opc = ((al_truthy(subP) && al_truthy(f32P)) ? sym("fmsub-s") : (al_truthy(subP) ? sym("fmsub-d") : (al_truthy(f32P) ? sym("fmadd-s") : sym("fmadd-d"))));
  const dx = xaBeA64OpFprId(dstXloc);
  const ax = xaBeA64OpFprReg(opA, locMap, vmap, fr);
  const bx = xaBeA64OpFprReg(opB, locMap, vmap, fr);
  const cx = xaBeA64OpFprReg(opC, locMap, vmap, fr);
  const rD = ((dx >= 0n) ? dx : 30n);
  const ra = ((ax >= 0n) ? ax : 30n);
  const rb = ((bx >= 0n) ? bx : ((ax < 0n) ? 31n : 30n));
  const borrowP = (al_bool((cx < 0n)) && (al_bool((ax < 0n)) && (al_bool((bx < 0n)) && al_bool((dx < 0n)))));
  const rc = ((cx >= 0n) ? cx : (((ax >= 0n) && (bx >= 0n)) ? 30n : (((ax >= 0n) || (bx >= 0n)) ? 31n : (al_truthy(borrowP) ? xaBeA64PickFprTemp([30n, 31n]) : dx))));
  const tmp1 = xaBeA64FrTmp1(fr);
  const s0 = (al_truthy(borrowP) ? xaBeA64FprSaveSt(fr, 29n, tmp1, rc, st) : st);
  const s1 = ((ax < 0n) ? xaBeA64LoadOpFprTyped(opA, ety, ra, locMap, vmap, fr, dataMap, s0) : s0);
  const s2 = ((bx < 0n) ? xaBeA64LoadOpFprTyped(opB, ety, rb, locMap, vmap, fr, dataMap, s1) : s1);
  const s3 = ((cx < 0n) ? xaBeA64LoadOpFprTyped(opC, ety, rc, locMap, vmap, fr, dataMap, s2) : s2);
  const s4 = xaBeA64Emit([opc, rD, ra, rb, rc], s3);
  const s5 = (al_truthy(borrowP) ? xaBeA64FprRestSt(fr, rc, 29n, tmp1, s4) : s4);
  return xaBeA64StoreFpr(dstXloc, rD, fr, s5);
}

/** Feed allocated operands directly to FMADD (`a * b + c`). */
export function xaBeA64EmitFma(dstXloc: unknown, d0Ty: unknown, opA: unknown, opB: unknown, opC: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  return xaBeA64EmitFmaOp(null, dstXloc, d0Ty, opA, opB, opC, locMap, vmap, fr, dataMap, st);
}

/** Convert directly from an allocated FP source, materializing only spilled or immediate operands. */
export function xaBeA64EmitFcvt(opc: unknown, ety: unknown, dst: unknown, op: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const dx = xaBeA64OpFprId(dst);
  const rd = ((dx >= 0n) ? dx : 30n);
  const sx = xaBeA64OpFprReg(op, locMap, vmap, fr);
  const rs = ((sx >= 0n) ? sx : rd);
  const s0 = ((sx >= 0n) ? st : xaBeA64LoadOpFprTyped(op, ety, rs, locMap, vmap, fr, dataMap, st));
  return xaBeA64StoreFpr(dst, rd, fr, xaBeA64Emit([opc, rd, rs], s0));
}

/** Widen the low 16 input bits with baseline FCVT, which preserves a NaN's sign and quieted payload. */
// local
function xaBeA64EmitF16Widen(dst: unknown, op: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const dx = xaBeA64OpFprId(dst);
  const rd = ((dx >= 0n) ? dx : 30n);
  const sx = xaBeA64OpGprReg(op, locMap, vmap, fr);
  const rs = ((sx >= 0n) ? sx : 16n);
  const s0 = ((sx >= 0n) ? st : xaBeA64LoadOpGpr(op, rs, locMap, vmap, fr, null, dataMap, st));
  const __th_1 = s0;
  const __th_2 = xaBeA64Emit([sym("fmov-sx"), rd, rs], __th_1);
  const __th_3 = xaBeA64Emit([sym("fcvt-sh"), rd, rd], __th_2);
  return xaBeA64StoreFpr(dst, rd, fr, __th_3);
}

/** Narrow with one IEEE rounding, replacing every unordered input with the positive canonical half NaN. */
// local
function xaBeA64EmitF16Narrow(dst: unknown, op: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const dx = xaBeA64OpGprId(dst);
  const rd = ((dx >= 0n) ? dx : 16n);
  const rc = ((rd === 17n) ? 16n : 17n);
  const sx = xaBeA64OpFprReg(op, locMap, vmap, fr);
  const rs = ((sx >= 0n) ? sx : 30n);
  const s0 = ((sx >= 0n) ? st : xaBeA64LoadOpFprTyped(op, "f32", rs, locMap, vmap, fr, dataMap, st));
  const __th_1 = s0;
  const __th_2 = xaBeA64Emit([sym("fcmp-s"), rs, rs], __th_1);
  const __th_3 = xaBeA64Emit([sym("fcvt-hs"), 30n, rs], __th_2);
  const __th_4 = xaBeA64Emit([sym("v-umov-h"), rd, 30n, 0n], __th_3);
  const __th_5 = xaBeA64Emit([sym("movz"), rc, 32256n, 0n], __th_4);
  const __th_6 = xaBeA64Emit([sym("csel"), rd, rc, rd, "vs"], __th_5);
  return xaBeA64StoreGpr(dst, rd, __th_6);
}

/** Emit `fcmp-d` (promoting f32 operands via `fcvt-ds`) into NZCV flags and return the normalized predicate. */
export function xaBeA64EmitFcmpFlags(args: unknown, valtbl: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const hasPred = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-sym")));
  const pred0 = (al_truthy(hasPred) ? stringDowncase(xaAirVOpArg1(head(args))) : "eq");
  const pred = (al_equal(pred0, "==") ? "eq" : (al_equal(pred0, "!=") ? "une" : (al_equal(pred0, "<") ? "olt" : (al_equal(pred0, "<=") ? "ole" : (al_equal(pred0, ">") ? "ogt" : (al_equal(pred0, ">=") ? "oge" : pred0))))));
  const rem = (al_truthy(hasPred) ? tail(args) : args);
  const opA = nth(0n, rem);
  const opB = nth(1n, rem);
  const f32P = al_or(
    xaAirVTypeIsP(xaAirVOpType(opA, valtbl), "f32"),
    () => xaAirVTypeIsP(xaAirVOpType(opB, valtbl), "f32")
  );
  const ax = (
    al_eq(xaAirVOpTag(opA), sym("var"))
      ? xaBeA64OpFprId(xaBeA64VregLoc(xaAirVOpArg1(opA), locMap, vmap, fr))
      : -1n
  );
  const bx = (
    al_eq(xaAirVOpTag(opB), sym("var"))
      ? xaBeA64OpFprId(xaBeA64VregLoc(xaAirVOpArg1(opB), locMap, vmap, fr))
      : -1n
  );
  const la = (((ax >= 0n) && (!al_truthy(f32P))) ? ax : 30n);
  const rb = (((bx >= 0n) && (!al_truthy(f32P))) ? bx : 31n);
  const s0 = (
    (la === 30n)
      ? xaBeA64LoadOpFprTyped(opA, (al_truthy(f32P) ? "f32" : "f64"), 30n, locMap, vmap, fr, dataMap, st)
      : st
  );
  const s0b = (al_truthy(f32P) ? xaBeA64Emit([sym("fcvt-ds"), 30n, 30n], s0) : s0);
  const s1 = (
    (rb === 31n)
      ? xaBeA64LoadOpFprTyped(opB, (al_truthy(f32P) ? "f32" : "f64"), 31n, locMap, vmap, fr, dataMap, s0b)
      : s0b
  );
  const __th_1 = (al_truthy(f32P) ? xaBeA64Emit([sym("fcvt-ds"), 31n, 31n], s1) : s1);
  const __th_2 = xaBeA64Emit([sym("fcmp-d"), la, rb], __th_1);
  return cons(pred, __th_2);
}

/** Map IEEE-754 float predicates representable by a single ARMv8 condition code after `fcmp-d` (all except `ueq`/`one`). */
export function xaBeA64FcmpSingleCc(pred: unknown): unknown {
  if ((al_equal(pred, "oeq") || al_equal(pred, "eq"))) {
    return "eq";
  } else if ((al_equal(pred, "une") || al_equal(pred, "ne"))) {
    return "ne";
  } else if ((al_equal(pred, "olt") || al_equal(pred, "lt"))) {
    return "mi";
  } else if ((al_equal(pred, "ole") || al_equal(pred, "le"))) {
    return "ls";
  } else if ((al_equal(pred, "ogt") || al_equal(pred, "gt"))) {
    return "gt";
  } else if ((al_equal(pred, "oge") || al_equal(pred, "ge"))) {
    return "ge";
  } else if (al_equal(pred, "ult")) {
    return "lt";
  } else if (al_equal(pred, "ule")) {
    return "le";
  } else if (al_equal(pred, "ugt")) {
    return "hi";
  } else if (al_equal(pred, "uge")) {
    return "pl";
  } else if (al_equal(pred, "ord")) {
    return "vc";
  } else if (al_equal(pred, "uno")) {
    return "vs";
  } else {
    return null;
  }
}

/** Materialize an IEEE-754 floating-point comparison to 0/1 via `cset` (combining two `cset`s for `ueq`/`one`). */
export function xaBeA64EmitFcmp(dstXloc: unknown, args: unknown, valtbl: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const res = xaBeA64EmitFcmpFlags(args, valtbl, locMap, vmap, fr, dataMap, st);
  const pred = head(res);
  const s0 = tail(res);
  const dg = xaBeA64OpGprId(dstXloc);
  const rD = ((dg >= 0n) ? dg : 16n);
  const cc1 = xaBeA64FcmpSingleCc(pred);
  const s1 = ((!(cc1 === null)) ? xaBeA64Emit([sym("cset"), rD, cc1], s0) : (al_equal(pred, "ueq") ? (() => {
    const __th_1 = s0;
    const __th_2 = xaBeA64Emit([sym("cset"), 17n, "eq"], __th_1);
    const __th_3 = xaBeA64Emit([sym("cset"), rD, "vs"], __th_2);
    return xaBeA64Emit([sym("orr-r"), rD, rD, 17n], __th_3);
  })() : (() => {
    const __th_1 = s0;
    const __th_2 = xaBeA64Emit([sym("cset"), 17n, "mi"], __th_1);
    const __th_3 = xaBeA64Emit([sym("cset"), rD, "gt"], __th_2);
    return xaBeA64Emit([sym("orr-r"), rD, rD, 17n], __th_3);
  })()));
  return xaBeA64StoreGpr(dstXloc, rD, s1);
}

/** Parse leading decimal digits from `s` starting at `i` until `.` or end of string. */
// local
function xaBeA64ParseMajorLoop(s: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const c = al_at(s, i);
    if (((c >= 48n) && (c <= 57n))) {
      return xaBeA64ParseMajorLoop(s, al_wrap((i + 1n)), n, al_wrap((al_wrap((acc * 10n)) + al_wrap((c - 48n)))));
    } else {
      return acc;
    }
  }
}

/** Extract the major version integer from a packed `major<<16|...` minos int or `"major.minor..."` string (default 17). */
export function xaBeA64MinosMajor(v: unknown): unknown {
  if ((v === null)) {
    return 17n;
  } else if (numberp(v)) {
    if ((v > 0n)) {
      return (v >> 16n);
    } else {
      return 17n;
    }
  } else if ((stringp(v) && (al_len(v) > 0n))) {
    return xaBeA64ParseMajorLoop(v, 0n, al_len(v), 0n);
  } else {
    return 17n;
  }
}

/** Return `mt-opts` with slot 6 (`a64-lse-mode`: `'on` or `'off`) set when `lse-mode` is non-nil; else `mo` unchanged. */
export function xaBeA64MtOptsWithLse(mo: unknown, lseMode: unknown): unknown {
  if ((lseMode === null)) {
    return mo;
  } else {
    const strictC = (pairp(mo) ? xaNthSafe(7n, mo) : null);
    const dpMode = (pairp(mo) ? xaNthSafe(8n, mo) : null);
    const base = [
      (pairp(mo) ? xaNthSafe(0n, mo) : null),
      (pairp(mo) ? xaNthSafe(1n, mo) : null),
      (pairp(mo) ? xaNthSafe(2n, mo) : null),
      (pairp(mo) ? xaNthSafe(3n, mo) : ""),
      (pairp(mo) ? xaNthSafe(4n, mo) : 0n),
      (pairp(mo) ? xaNthSafe(5n, mo) : 0n),
      (al_eq(lseMode, sym("off")) ? sym("off") : sym("on"))
    ];
    if ((!(dpMode === null))) {
      return xaAppendFast(base, [strictC, dpMode]);
    } else if ((strictC === null)) {
      return base;
    } else {
      return xaAppendFast(base, [strictC]);
    }
  }
}

/** Return `mt-opts` with slot 8 (`a64-dotprod-mode`: `'on` or `'off`) set when `dp-mode` is non-nil; else `mo`. */
export function xaBeA64MtOptsWithDotprod(mo: unknown, dpMode: unknown): unknown {
  if ((dpMode === null)) {
    return mo;
  } else {
    return [
      (pairp(mo) ? xaNthSafe(0n, mo) : null),
      (pairp(mo) ? xaNthSafe(1n, mo) : null),
      (pairp(mo) ? xaNthSafe(2n, mo) : null),
      (pairp(mo) ? xaNthSafe(3n, mo) : ""),
      (pairp(mo) ? xaNthSafe(4n, mo) : 0n),
      (pairp(mo) ? xaNthSafe(5n, mo) : 0n),
      (pairp(mo) ? xaNthSafe(6n, mo) : null),
      (pairp(mo) ? xaNthSafe(7n, mo) : null),
      (al_eq(dpMode, sym("off")) ? sym("off") : sym("on"))
    ];
  }
}

/** Return `cmod` with ARMv8.2-A `+dotprod` override (`'on`/`'off`) stored in `mt-opts` slot 8 when `dp-mode` is non-nil. */
export function xaBeA64CmodWithDotprod(cmod: unknown, dpMode: unknown): unknown {
  if (((dpMode === null) || (cmod === null))) {
    return cmod;
  } else {
    const cf = xaCmodCflags(cmod);
    const mo1 = xaBeA64MtOptsWithDotprod(xaCmodMtOpts(cmod), dpMode);
    return xaCmodSetCflags(cmod, xaCflagsWithMt(cf, mo1));
  }
}

/** Return `cmod` with ARMv8.1-A LSE override (`'on`/`'off`) stored in `mt-opts` slot 6 when `lse-mode` is non-nil. */
export function xaBeA64CmodWithLse(cmod: unknown, lseMode: unknown): unknown {
  if (((lseMode === null) || (cmod === null))) {
    return cmod;
  } else {
    const cf = xaCmodCflags(cmod);
    const mo1 = xaBeA64MtOptsWithLse(xaCmodMtOpts(cmod), lseMode);
    return xaCmodSetCflags(cmod, xaCflagsWithMt(cf, mo1));
  }
}

/**
 * Return true when `cmod` should emit ARMv8.1-A LSE atomics (explicit `--a64-lse`/`--no-a64-lse`, else auto on
 * Darwin, iOS-sim, and iOS with `minos >= 16`; iOS `< 16` and Linux/Android default to ARMv8.0 LL/SC).
 */
export function xaBeA64UseLseP(cmod: unknown): unknown {
  if ((cmod === null)) {
    return null;
  } else {
    const mo = xaCmodMtOpts(cmod);
    const mode = (pairp(mo) ? xaNthSafe(6n, mo) : null);
    if (al_eq(mode, sym("off"))) {
      return null;
    } else if ((!(mode === null))) {
      return true;
    } else {
      const td = xaCmodTargetDesc(cmod);
      if ((td === null)) {
        return null;
      } else {
        const os = xaTgtOs(td);
        if ((al_equal(os, "darwin") || al_equal(os, "ios-sim"))) {
          return true;
        } else if (al_equal(os, "ios")) {
          return al_bool((xaBeA64MinosMajor((pairp(mo) ? xaNthSafe(4n, mo) : null)) >= 16n));
        } else {
          return null;
        }
      }
    }
  }
}

/**
 * Scan argv tail after `--` for `--a64-lse` (`'on`) / `--no-a64-lse` (`'off`), skipping value-taking object flags;
 * last flag wins, else `nil`.
 */
export function xaBeA64CliLseAfterDdP(argv: unknown, seenDd: unknown, mode: unknown): unknown {
  if ((!pairp(argv))) {
    return mode;
  } else {
    const a = head(argv);
    const rest = tail(argv);
    if ((!al_truthy(seenDd))) {
      return xaBeA64CliLseAfterDdP(rest, al_equal(a, "--"), mode);
    } else if (al_equal(a, "--a64-lse")) {
      return xaBeA64CliLseAfterDdP(rest, true, sym("on"));
    } else if (al_equal(a, "--no-a64-lse")) {
      return xaBeA64CliLseAfterDdP(rest, true, sym("off"));
    } else if (al_truthy(xaFfiCliObjValFlagP(a))) {
      if (pairp(rest)) {
        return xaBeA64CliLseAfterDdP(tail(rest), true, mode);
      } else {
        return mode;
      }
    } else {
      return xaBeA64CliLseAfterDdP(rest, true, mode);
    }
  }
}

/** Return `'on`, `'off`, or `nil` based on `--a64-lse` / `--no-a64-lse` after `--` in compiler process argv. */
/** @caps (!io !try) */
export function xaBeA64CliLseP(): unknown {
  const r = xaTry(
    (() => {
      return sysArgv();
    })
  );
  if ((al_eq(al_vec_ref(r, 0n), sym("ok")) && pairp(al_vec_ref(r, 1n)))) {
    return xaBeA64CliLseAfterDdP(tail(al_vec_ref(r, 1n)), null, null);
  } else {
    return null;
  }
}

/** Scan argv tail after `--` for `--a64-dotprod` (`'on`) / `--no-a64-dotprod` (`'off`), skipping value flags. */
// local
function xaBeA64CliDpAfterDdP(argv: unknown, seenDd: unknown, mode: unknown): unknown {
  if ((!pairp(argv))) {
    return mode;
  } else {
    const a = head(argv);
    const rest = tail(argv);
    if ((!al_truthy(seenDd))) {
      return xaBeA64CliDpAfterDdP(rest, al_equal(a, "--"), mode);
    } else if (al_equal(a, "--a64-dotprod")) {
      return xaBeA64CliDpAfterDdP(rest, true, sym("on"));
    } else if (al_equal(a, "--no-a64-dotprod")) {
      return xaBeA64CliDpAfterDdP(rest, true, sym("off"));
    } else if (al_truthy(xaFfiCliObjValFlagP(a))) {
      if (pairp(rest)) {
        return xaBeA64CliDpAfterDdP(tail(rest), true, mode);
      } else {
        return mode;
      }
    } else {
      return xaBeA64CliDpAfterDdP(rest, true, mode);
    }
  }
}

/** Return `'on`, `'off`, or `nil` based on `--a64-dotprod` / `--no-a64-dotprod` after `--` in compiler process argv. */
/** @caps (!io !try) */
export function xaBeA64CliDotprodP(): unknown {
  const r = xaTry(
    (() => {
      return sysArgv();
    })
  );
  if ((al_eq(al_vec_ref(r, 0n), sym("ok")) && pairp(al_vec_ref(r, 1n)))) {
    return xaBeA64CliDpAfterDdP(tail(al_vec_ref(r, 1n)), null, null);
  } else {
    return null;
  }
}

/**
 * Return true when AArch64 ARMv8.2-A `+dotprod` `sdot` should be emitted (pure: OFF by default on every AArch64
 * target, including Apple iOS/macOS, enabled only when explicit `--a64-dotprod` sets `mt-opts` slot 8).
 */
export function xaBeA64UseDotprodP(cmod: unknown): unknown {
  if ((cmod === null)) {
    return null;
  } else {
    const mo = xaCmodMtOpts(cmod);
    const mode = (pairp(mo) ? xaNthSafe(8n, mo) : null);
    return (al_bool((!(mode === null))) && al_bool((!(al_eq(mode, sym("off"))))));
  }
}

/** Select the width-specific ARMv8.1-A LSE opcode for `kind` (`"cas"`, `"xadd"`, or `"xchg"`) and `mty`. */
// local
function xaBeA64LseOp(kind: unknown, mty: unknown): unknown {
  if (al_equal(kind, "cas")) {
    if ((al_equal(mty, "b1") || al_equal(mty, "i8"))) {
      return sym("casal-b");
    } else if (al_equal(mty, "i16")) {
      return sym("casal-h");
    } else if ((al_equal(mty, "i32") || al_equal(mty, "f32"))) {
      return sym("casal-w");
    } else {
      return sym("casal-x");
    }
  } else if (al_equal(kind, "xadd")) {
    if ((al_equal(mty, "b1") || al_equal(mty, "i8"))) {
      return sym("ldaddal-b");
    } else if (al_equal(mty, "i16")) {
      return sym("ldaddal-h");
    } else if ((al_equal(mty, "i32") || al_equal(mty, "f32"))) {
      return sym("ldaddal-w");
    } else {
      return sym("ldaddal-x");
    }
  } else {
    if ((al_equal(mty, "b1") || al_equal(mty, "i8"))) {
      return sym("swpal-b");
    } else if (al_equal(mty, "i16")) {
      return sym("swpal-h");
    } else if ((al_equal(mty, "i32") || al_equal(mty, "f32"))) {
      return sym("swpal-w");
    } else {
      return sym("swpal-x");
    }
  }
}

/** Lower atomic `cas`, `xadd`, or `xchg` via single-instruction ARMv8.1-A LSE (`casal`/`ldaddal`/`swpal`). */
// local
function xaBeA64EmitAtomicLse(kind: unknown, mty: unknown, dsts: unknown, args: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const opBase = nth(0n, args);
  const opOff = nth(1n, args);
  const isCas = al_equal(kind, "cas");
  const opOld = (al_truthy(isCas) ? nth(2n, args) : null);
  const opVal = (al_truthy(isCas) ? nth(3n, args) : nth(2n, args));
  const d0Xloc = (pairp(dsts) ? xaBeA64VregLoc(xaAirVDstName(nth(0n, dsts)), locMap, vmap, fr) : null);
  const d1Xloc = (
    (al_truthy(isCas) && (xaListLen(dsts) >= 2n))
      ? xaBeA64VregLoc(xaAirVDstName(nth(1n, dsts)), locMap, vmap, fr)
      : null
  );
  const bg = (
    al_eq(xaAirVOpTag(opBase), sym("var"))
      ? xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opBase), locMap, vmap, fr))
      : -1n
  );
  const og = (
    al_eq(xaAirVOpTag(opOff), sym("var"))
      ? xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opOff), locMap, vmap, fr))
      : -1n
  );
  const oldg = (
    (al_truthy(isCas) && al_eq(xaAirVOpTag(opOld), sym("var")))
      ? xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opOld), locMap, vmap, fr))
      : -1n
  );
  const vg = (
    al_eq(xaAirVOpTag(opVal), sym("var"))
      ? xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opVal), locMap, vmap, fr))
      : -1n
  );
  const f0 = ((bg >= 0n) ? [bg] : null);
  const f1 = ((og >= 0n) ? cons(og, f0) : f0);
  const f2 = ((oldg >= 0n) ? cons(oldg, f1) : f1);
  const forbIn = ((vg >= 0n) ? cons(vg, f2) : f2);
  const t0 = xaBeA64PickGprTemp(forbIn);
  const t1 = xaBeA64PickGprTemp(cons(t0, forbIn));
  const t2 = xaBeA64PickGprTemp(cons(t1, cons(t0, forbIn)));
  const tmp0 = xaBeA64FrTmp0(fr);
  const tmp1 = xaBeA64FrTmp1(fr);
  const tmp2 = xaBeA64FrTmp2(fr);
  const tmp3 = xaBeA64FrTmp3(fr);
  const lseOp = xaBeA64LseOp(kind, mty);
  const s0 = (() => {
    const __th_1 = st;
    const __th_2 = xaBeA64EmitStoreOff(sym("x"), t0, 29n, tmp0, 17n, __th_1);
    const __th_3 = xaBeA64EmitStoreOff(sym("x"), t1, 29n, tmp1, 17n, __th_2);
    return xaBeA64EmitStoreOff(sym("x"), t2, 29n, tmp2, 17n, __th_3);
  })();
  const s1 = (al_equal(mty, "f32") ? (() => {
    const __th_1 = s0;
    const __th_2 = xaBeA64LoadOpFprTyped(opVal, "f32", 30n, locMap, vmap, fr, dataMap, __th_1);
    return xaBeA64Emit([sym("fmov-xs"), t0, 30n], __th_2);
  })() : (al_equal(mty, "f64") ? (() => {
    const __th_1 = s0;
    const __th_2 = xaBeA64LoadOpFpr(opVal, 30n, locMap, vmap, fr, dataMap, __th_1);
    return xaBeA64Emit([sym("fmov-xd"), t0, 30n], __th_2);
  })() : xaBeA64LoadOpGpr(opVal, t0, locMap, vmap, fr, null, dataMap, s0)));
  const s1b = (
    al_equal(mty, "b1")
      ? (() => {
        const __th_1 = s1;
        const __th_2 = xaBeA64Emit([sym("cmp-i"), t0, 0n], __th_1);
        return xaBeA64Emit([sym("cset"), t0, "ne"], __th_2);
      })()
      : s1
  );
  const s2 = (
    al_truthy(isCas)
      ? (() => {
        const stO = (al_equal(mty, "f32") ? (() => {
          const __th_1 = s1b;
          const __th_2 = xaBeA64LoadOpFprTyped(opOld, "f32", 30n, locMap, vmap, fr, dataMap, __th_1);
          return xaBeA64Emit([sym("fmov-xs"), t1, 30n], __th_2);
        })() : (al_equal(mty, "f64") ? (() => {
          const __th_1 = s1b;
          const __th_2 = xaBeA64LoadOpFpr(opOld, 30n, locMap, vmap, fr, dataMap, __th_1);
          return xaBeA64Emit([sym("fmov-xd"), t1, 30n], __th_2);
        })() : xaBeA64LoadOpGpr(opOld, t1, locMap, vmap, fr, null, dataMap, s1b)));
        if (al_equal(mty, "b1")) {
          const __th_1 = stO;
          const __th_2 = xaBeA64Emit([sym("cmp-i"), t1, 0n], __th_1);
          return xaBeA64Emit([sym("cset"), t1, "ne"], __th_2);
        } else if (al_equal(mty, "i8")) {
          return xaBeA64Emit([sym("and-bm"), t1, t1, 0n, 7n], stO);
        } else if (al_equal(mty, "i16")) {
          return xaBeA64Emit([sym("and-bm"), t1, t1, 0n, 15n], stO);
        } else if ((al_equal(mty, "i32") || al_equal(mty, "f32"))) {
          return xaBeA64Emit([sym("and-bm"), t1, t1, 0n, 31n], stO);
        } else {
          return stO;
        }
      })()
      : s1b
  );
  const s3 = xaBeA64EmitAddrAdd(t2, opBase, opOff, locMap, vmap, fr, dataMap, s2);
  const s4 = (
    al_truthy(isCas)
      ? (() => {
        const __th_1 = s3;
        const __th_2 = xaBeA64Emit([sym("mov-rr"), 16n, t1], __th_1);
        const __th_3 = xaBeA64Emit([lseOp, 16n, t0, t2], __th_2);
        const __th_4 = xaBeA64Emit([sym("cmp-r"), 16n, t1], __th_3);
        return xaBeA64Emit([sym("cset"), 17n, "eq"], __th_4);
      })()
      : xaBeA64Emit([lseOp, t0, 16n, t2], s3)
  );
  const s5a = (() => {
    const __th_1 = s4;
    const __th_2 = xaBeA64Emit([sym("mov-rr"), t2, 16n], __th_1);
    return xaBeA64EmitStoreOff(sym("x"), t2, 29n, tmp3, 16n, __th_2);
  })();
  const s5b = (
    al_truthy(isCas)
      ? (() => {
        const __th_1 = s5a;
        const __th_2 = xaBeA64Emit([sym("mov-rr"), t2, 17n], __th_1);
        const __th_3 = xaBeA64EmitLoadOff(sym("x"), t0, 29n, tmp0, 17n, __th_2);
        return xaBeA64EmitStoreOff(sym("x"), t2, 29n, tmp0, 17n, __th_3);
      })()
      : xaBeA64EmitLoadOff(sym("x"), t0, 29n, tmp0, 17n, s5a)
  );
  const s5 = (() => {
    const __th_1 = s5b;
    const __th_2 = xaBeA64EmitLoadOff(sym("x"), t1, 29n, tmp1, 17n, __th_1);
    return xaBeA64EmitLoadOff(sym("x"), t2, 29n, tmp2, 17n, __th_2);
  })();
  const s6 = (
    (d0Xloc === null)
      ? s5
      : (() => {
        const sr = xaBeA64EmitLoadOff(sym("x"), 16n, 29n, tmp3, 17n, s5);
        if (al_equal(mty, "f32")) {
          const __th_1 = sr;
          const __th_2 = xaBeA64Emit([sym("fmov-sx"), 30n, 16n], __th_1);
          return xaBeA64StoreFpr(d0Xloc, 30n, fr, __th_2);
        } else if (al_equal(mty, "f64")) {
          const __th_1 = sr;
          const __th_2 = xaBeA64Emit([sym("fmov-dx"), 30n, 16n], __th_1);
          return xaBeA64StoreFpr(d0Xloc, 30n, fr, __th_2);
        } else {
          const __th_1 = sr;
          const __th_2 = xaBeA64WrapRegWidth(16n, mty, al_bool((!(al_equal(mty, "b1")))), __th_1);
          return xaBeA64StoreGpr(d0Xloc, 16n, __th_2);
        }
      })()
  );
  if ((d1Xloc === null)) {
    return s6;
  } else {
    const __th_1 = s6;
    const __th_2 = xaBeA64EmitLoadOff(sym("x"), 16n, 29n, tmp0, 17n, __th_1);
    return xaBeA64StoreGpr(d1Xloc, 16n, __th_2);
  }
}

/** Atomic ops (<64b or 64b via ARMv8.1-A LSE when active, else baseline ARMv8.0 ldaxr/stlxr). */
export function xaBeA64EmitAtomic(kind: unknown, mty: unknown, dsts: unknown, args: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  if (al_truthy(xaBeA64UseLseP(nth(2n, st)))) {
    return xaBeA64EmitAtomicLse(kind, mty, dsts, args, locMap, vmap, fr, dataMap, st);
  } else {
    const opBase = nth(0n, args);
    const opOff = nth(1n, args);
    const isCas = al_equal(kind, "cas");
    const isXadd = al_equal(kind, "xadd");
    const opOld = (al_truthy(isCas) ? nth(2n, args) : null);
    const opVal = (al_truthy(isCas) ? nth(3n, args) : nth(2n, args));
    const d0Xloc = (pairp(dsts) ? xaBeA64VregLoc(xaAirVDstName(nth(0n, dsts)), locMap, vmap, fr) : null);
    const d1Xloc = (
      (al_truthy(isCas) && (xaListLen(dsts) >= 2n))
        ? xaBeA64VregLoc(xaAirVDstName(nth(1n, dsts)), locMap, vmap, fr)
        : null
    );
    const bg = (
      al_eq(xaAirVOpTag(opBase), sym("var"))
        ? xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opBase), locMap, vmap, fr))
        : -1n
    );
    const og = (
      al_eq(xaAirVOpTag(opOff), sym("var"))
        ? xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opOff), locMap, vmap, fr))
        : -1n
    );
    const oldg = (
      (al_truthy(isCas) && al_eq(xaAirVOpTag(opOld), sym("var")))
        ? xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opOld), locMap, vmap, fr))
        : -1n
    );
    const vg = (
      al_eq(xaAirVOpTag(opVal), sym("var"))
        ? xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opVal), locMap, vmap, fr))
        : -1n
    );
    const f0 = ((bg >= 0n) ? [bg] : null);
    const f1 = ((og >= 0n) ? cons(og, f0) : f0);
    const f2 = ((oldg >= 0n) ? cons(oldg, f1) : f1);
    const forbIn = ((vg >= 0n) ? cons(vg, f2) : f2);
    const t0 = xaBeA64PickGprTemp(forbIn);
    const t1 = xaBeA64PickGprTemp(cons(t0, forbIn));
    const t2 = xaBeA64PickGprTemp(cons(t1, cons(t0, forbIn)));
    const t3 = xaBeA64PickGprTemp(cons(t2, cons(t1, cons(t0, forbIn))));
    const tmp0 = xaBeA64FrTmp0(fr);
    const tmp1 = xaBeA64FrTmp1(fr);
    const tmp2 = xaBeA64FrTmp2(fr);
    const tmp3 = xaBeA64FrTmp3(fr);
    const ldaxrOp = ((al_equal(mty, "b1") || al_equal(mty, "i8")) ? sym("ldaxr-b") : (al_equal(mty, "i16") ? sym("ldaxr-h") : ((al_equal(mty, "i32") || al_equal(mty, "f32")) ? sym("ldaxr-w") : sym("ldaxr-x"))));
    const stlxrOp = ((al_equal(mty, "b1") || al_equal(mty, "i8")) ? sym("stlxr-b") : (al_equal(mty, "i16") ? sym("stlxr-h") : ((al_equal(mty, "i32") || al_equal(mty, "f32")) ? sym("stlxr-w") : sym("stlxr-x"))));
    const lloopR = xaBeA64NewLbl(".Latlp_", st);
    const lloop = head(lloopR);
    const lfailR = xaBeA64NewLbl(".Latfl_", tail(lloopR));
    const lfail = head(lfailR);
    const ldoneR = xaBeA64NewLbl(".Latdn_", tail(lfailR));
    const ldone = head(ldoneR);
    const s0 = (() => {
      const __th_1 = tail(ldoneR);
      const __th_2 = xaBeA64Emit([sym("stp-pre"), t2, t3, 31n, -2n], __th_1);
      const __th_3 = xaBeA64EmitStoreOff(sym("x"), t0, 29n, tmp0, 17n, __th_2);
      return xaBeA64EmitStoreOff(sym("x"), t1, 29n, tmp1, 17n, __th_3);
    })();
    const s1 = (al_equal(mty, "f32") ? (() => {
      const __th_1 = s0;
      const __th_2 = xaBeA64LoadOpFprTyped(opVal, "f32", 30n, locMap, vmap, fr, dataMap, __th_1);
      return xaBeA64Emit([sym("fmov-xs"), t0, 30n], __th_2);
    })() : (al_equal(mty, "f64") ? (() => {
      const __th_1 = s0;
      const __th_2 = xaBeA64LoadOpFpr(opVal, 30n, locMap, vmap, fr, dataMap, __th_1);
      return xaBeA64Emit([sym("fmov-xd"), t0, 30n], __th_2);
    })() : xaBeA64LoadOpGpr(opVal, t0, locMap, vmap, fr, null, dataMap, s0)));
    const s1b = (
      al_equal(mty, "b1")
        ? (() => {
          const __th_1 = s1;
          const __th_2 = xaBeA64Emit([sym("cmp-i"), t0, 0n], __th_1);
          return xaBeA64Emit([sym("cset"), t0, "ne"], __th_2);
        })()
        : s1
    );
    const s2 = (
      al_truthy(isCas)
        ? (() => {
          const stO = (al_equal(mty, "f32") ? (() => {
            const __th_1 = s1b;
            const __th_2 = xaBeA64LoadOpFprTyped(opOld, "f32", 30n, locMap, vmap, fr, dataMap, __th_1);
            return xaBeA64Emit([sym("fmov-xs"), t1, 30n], __th_2);
          })() : (al_equal(mty, "f64") ? (() => {
            const __th_1 = s1b;
            const __th_2 = xaBeA64LoadOpFpr(opOld, 30n, locMap, vmap, fr, dataMap, __th_1);
            return xaBeA64Emit([sym("fmov-xd"), t1, 30n], __th_2);
          })() : xaBeA64LoadOpGpr(opOld, t1, locMap, vmap, fr, null, dataMap, s1b)));
          if (al_equal(mty, "b1")) {
            const __th_1 = stO;
            const __th_2 = xaBeA64Emit([sym("cmp-i"), t1, 0n], __th_1);
            return xaBeA64Emit([sym("cset"), t1, "ne"], __th_2);
          } else if (al_equal(mty, "i8")) {
            return xaBeA64Emit([sym("and-bm"), t1, t1, 0n, 7n], stO);
          } else if (al_equal(mty, "i16")) {
            return xaBeA64Emit([sym("and-bm"), t1, t1, 0n, 15n], stO);
          } else if ((al_equal(mty, "i32") || al_equal(mty, "f32"))) {
            return xaBeA64Emit([sym("and-bm"), t1, t1, 0n, 31n], stO);
          } else {
            return stO;
          }
        })()
        : s1b
    );
    const s3 = (() => {
      const __th_1 = s2;
      const __th_2 = xaBeA64EmitAddrAdd(t2, opBase, opOff, locMap, vmap, fr, dataMap, __th_1);
      const __th_3 = xaBeA64Emit([sym("lbl"), lloop], __th_2);
      return xaBeA64Emit([ldaxrOp, 16n, t2], __th_3);
    })();
    const s4 = (al_truthy(isCas) ? (() => {
      const __th_1 = s3;
      const __th_2 = xaBeA64Emit([sym("cmp-r"), 16n, t1], __th_1);
      const __th_3 = xaBeA64Emit([sym("bcond"), "ne", lfail], __th_2);
      return xaBeA64Emit([sym("mov-rr"), 17n, t0], __th_3);
    })() : (al_truthy(isXadd) ? xaBeA64Emit([sym("add-r"), 17n, 16n, t0], s3) : xaBeA64Emit([sym("mov-rr"), 17n, t0], s3)));
    const s5 = (() => {
      const __th_1 = s4;
      const __th_2 = xaBeA64Emit([stlxrOp, t3, 17n, t2], __th_1);
      const __th_3 = xaBeA64Emit([sym("cbnz"), t3, lloop], __th_2);
      const __th_4 = xaBeA64Emit([sym("movz"), 17n, 1n, 0n], __th_3);
      const __th_5 = xaBeA64Emit([sym("b"), ldone], __th_4);
      const __th_6 = xaBeA64Emit([sym("lbl"), lfail], __th_5);
      const __th_7 = xaBeA64Emit([sym("clrex")], __th_6);
      const __th_8 = xaBeA64Emit([sym("movz"), 17n, 0n, 0n], __th_7);
      const __th_9 = xaBeA64Emit([sym("lbl"), ldone], __th_8);
      const __th_10 = xaBeA64Emit([sym("dmb-ish")], __th_9);
      const __th_11 = xaBeA64Emit([sym("ldp-post"), t2, t3, 31n, 2n], __th_10);
      const __th_12 = xaBeA64Emit([sym("mov-rr"), t0, 16n], __th_11);
      const __th_13 = xaBeA64Emit([sym("mov-rr"), t1, 17n], __th_12);
      const __th_14 = xaBeA64EmitStoreOff(sym("x"), t0, 29n, tmp3, 17n, __th_13);
      const __th_15 = xaBeA64EmitLoadOff(sym("x"), t0, 29n, tmp0, 17n, __th_14);
      const __th_16 = xaBeA64EmitStoreOff(sym("x"), t1, 29n, tmp0, 17n, __th_15);
      return xaBeA64EmitLoadOff(sym("x"), t1, 29n, tmp1, 17n, __th_16);
    })();
    const s6 = (
      (d0Xloc === null)
        ? s5
        : (() => {
          const sr = (() => {
            const __th_1 = s5;
            return xaBeA64EmitLoadOff(sym("x"), 16n, 29n, tmp3, 17n, __th_1);
          })();
          if (al_equal(mty, "f32")) {
            const __th_1 = sr;
            const __th_2 = xaBeA64Emit([sym("fmov-sx"), 30n, 16n], __th_1);
            return xaBeA64StoreFpr(d0Xloc, 30n, fr, __th_2);
          } else if (al_equal(mty, "f64")) {
            const __th_1 = sr;
            const __th_2 = xaBeA64Emit([sym("fmov-dx"), 30n, 16n], __th_1);
            return xaBeA64StoreFpr(d0Xloc, 30n, fr, __th_2);
          } else {
            const __th_1 = sr;
            const __th_2 = xaBeA64WrapRegWidth(16n, mty, al_bool((!(al_equal(mty, "b1")))), __th_1);
            return xaBeA64StoreGpr(d0Xloc, 16n, __th_2);
          }
        })()
    );
    if ((d1Xloc === null)) {
      return s6;
    } else {
      const __th_1 = s6;
      const __th_2 = xaBeA64EmitLoadOff(sym("x"), 16n, 29n, tmp0, 17n, __th_1);
      return xaBeA64StoreGpr(d1Xloc, 16n, __th_2);
    }
  }
}

/**
 * SIMD: AIR-L `v.*` ops lower to AArch64 AdvSIMD (NEON). Vector operands stay in their allocated V registers;
 * v30/v31 (never allocated) stage spilled operands and results, x16/x17 are the GPR scratch. Every vector is at
 * most 16 bytes (wider ones fail closed in xa-be-a64-v-chk-inst). 4- and 8-byte vectors use the 64-bit
 * arrangement (i64/f64 lanes always 2D) and lanes past a vector's own are don't-care. Forms without a NEON
 * instruction (i64 multiply, most horizontal reductions) keep the lane-by-lane emulation on [x29+tmp0..tmp2].
 * Decode an AIR `(vec elem lanes)` type into `(elem-type lanes elem-bytes total-bytes)`.
 */
export function xaBeA64VecInfo(vty: unknown): unknown {
  if ((pairp(vty) && al_eq(head(vty), sym("vec")))) {
    const ety = al_str(nth(1n, vty));
    const lanes = nth(2n, vty);
    const eb = xaAirScalarTypeBytes(ety);
    return [ety, lanes, eb, al_wrap((lanes * eb))];
  } else {
    return ["f64", 2n, 8n, 16n];
  }
}

/**
 * NEON arrangement of an AIR vector type: the Q form for vectors over 8 bytes, the 64-bit form otherwise (i64/f64
 * lanes are always 2D, whose second lane a narrower vector ignores).
 */
export function xaBeA64VArrOf(vty: unknown): unknown {
  const vi = xaBeA64VecInfo(vty);
  const eb = nth(2n, vi);
  const q = al_bool((nth(3n, vi) > 8n));
  if ((eb === 1n)) {
    if (al_truthy(q)) {
      return sym("b16");
    } else {
      return sym("b8");
    }
  } else if ((eb === 2n)) {
    if (al_truthy(q)) {
      return sym("h8");
    } else {
      return sym("h4");
    }
  } else if ((eb === 4n)) {
    if (al_truthy(q)) {
      return sym("s4");
    } else {
      return sym("s2");
    }
  } else {
    return sym("d2");
  }
}

/** Load/store width kind for a vector's bytes (4 -> S, 8 -> D, else Q: the 4/8/16-byte forms the backends share). */
export function xaBeA64VMemWk(vty: unknown): unknown {
  const tb = nth(3n, xaBeA64VecInfo(vty));
  if ((tb <= 4n)) {
    return sym("s");
  } else if ((tb <= 8n)) {
    return sym("d");
  } else {
    return sym("q");
  }
}

/** V register holding a vector operand: its allocated register, else `scratch` after loading it. Returns (reg . st). */
export function xaBeA64VSrc(op: unknown, scratch: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const r = xaBeA64OpFprReg(op, locMap, vmap, fr);
  if ((r >= 0n)) {
    return cons(r, st);
  } else {
    return cons(scratch, xaBeA64LoadOpFpr(op, scratch, locMap, vmap, fr, dataMap, st));
  }
}

/** Register a vector result is computed into: its allocated V register, else `scratch` (see xa-be-a64-v-put). */
export function xaBeA64VDstReg(d0Xloc: unknown, scratch: unknown): unknown {
  const dx = xaBeA64OpFprId(d0Xloc);
  if ((dx >= 0n)) {
    return dx;
  } else {
    return scratch;
  }
}

/** Move a result computed in V register `reg` to its destination unless it already is that register. */
export function xaBeA64VPut(d0Xloc: unknown, reg: unknown, fr: unknown, st: unknown): unknown {
  if ((xaBeA64OpFprId(d0Xloc) === reg)) {
    return st;
  } else {
    return xaBeA64StoreFpr(d0Xloc, reg, fr, st);
  }
}

/** GPR id of an AIR operand when it is a GPR-resident variable, else -1. */
export function xaBeA64OpGprReg(op: unknown, locMap: unknown, vmap: unknown, fr: unknown): unknown {
  if (al_eq(xaAirVOpTag(op), sym("var"))) {
    return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(op), locMap, vmap, fr));
  } else {
    return -1n;
  }
}

/**
 * Resolve a `v.load`/`v.store` address: `(base disp nil)` for a GPR base plus an immediate offset, `(base nil off)`
 * for a GPR base and GPR offset, else the sum computed into x16 as `(16 0 nil)`. Returns (form . st).
 */
export function xaBeA64VAddr(opBase: unknown, opOff: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const bg = xaBeA64OpGprReg(opBase, locMap, vmap, fr);
  const og = xaBeA64OpGprReg(opOff, locMap, vmap, fr);
  if (((bg >= 0n) && al_eq(xaAirVOpTag(opOff), sym("imm-i")))) {
    return cons([bg, xaAirVOpArg1(opOff), null], st);
  } else if (((bg >= 0n) && (og >= 0n))) {
    return cons([bg, null, og], st);
  } else {
    return cons([16n, 0n, null], xaBeA64EmitAddrAdd(16n, opBase, opOff, locMap, vmap, fr, dataMap, st));
  }
}

/**
 * Lower `v.load` of a 4/8/16-byte vector: one LDR S/D/Q from `[base, #disp]` or `[base, off]` into the result
 * register (or v30 for a spilled result).
 */
export function xaBeA64EmitVLoad(d0Xloc: unknown, d0Ty: unknown, rem: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const wk = xaBeA64VMemWk(d0Ty);
  const rd = xaBeA64VDstReg(d0Xloc, 30n);
  const pa = xaBeA64VAddr(nth(0n, rem), nth(1n, rem), locMap, vmap, fr, dataMap, st);
  const ad = head(pa);
  return xaBeA64VPut(d0Xloc, rd, fr, (
    (nth(2n, ad) === null)
      ? xaBeA64EmitLoadOff(wk, rd, nth(0n, ad), nth(1n, ad), 17n, tail(pa))
      : xaBeA64Emit(
        [
          (() => {
            switch (wk) {
              case sym("s"):
              {
                return sym("ldr-rs");
              }
              case sym("d"):
              {
                return sym("ldr-rd");
              }
              default:
              {
                return sym("ldr-rq");
              }
            }
          })(),
          rd,
          nth(0n, ad),
          nth(2n, ad),
          0n
        ],
        tail(pa)
      )
  ));
}

/** Lower `v.store` of a 4/8/16-byte vector: one STR S/D/Q of the value's V register (or v30 when spilled). */
export function xaBeA64EmitVStore(vty: unknown, rem: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const wk = xaBeA64VMemWk(vty);
  const pv = xaBeA64VSrc(nth(2n, rem), 30n, locMap, vmap, fr, dataMap, st);
  const pa = xaBeA64VAddr(nth(0n, rem), nth(1n, rem), locMap, vmap, fr, dataMap, tail(pv));
  const ad = head(pa);
  if ((nth(2n, ad) === null)) {
    return xaBeA64EmitStoreOff(wk, head(pv), nth(0n, ad), nth(1n, ad), 17n, tail(pa));
  } else {
    return xaBeA64Emit(
      [
        (() => {
          switch (wk) {
            case sym("s"):
            {
              return sym("str-rs");
            }
            case sym("d"):
            {
              return sym("str-rd");
            }
            default:
            {
              return sym("str-rq");
            }
          }
        })(),
        head(pv),
        nth(0n, ad),
        nth(2n, ad),
        0n
      ],
      tail(pa)
    );
  }
}

/**
 * Lower `v.broadcast`: MOVI for a zero literal, DUP from the scalar's V register (float lanes) or GPR (integer
 * lanes, truncated to the lane width), staging other sources in v31 (f32 literals narrowed) or x16.
 * Lower `v.pack` / `v.packh`: pack low (`hi-p=nil`) or high (`hi-p=t`) `f64` lanes into `(vec f64 2)` via NEON `zip1.2d`.
 * Stages spilled scalar `f64` operands with 8-byte `ldr d` (never 16-byte over-reading an 8-byte scalar slot!).
 */
export function xaBeA64EmitVPack(d0Xloc: unknown, aOp: unknown, bOp: unknown, hiP: unknown, valtbl: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const rd = xaBeA64VDstReg(d0Xloc, 30n);
  const ax = xaBeA64OpFprReg(aOp, locMap, vmap, fr);
  const bx = xaBeA64OpFprReg(bOp, locMap, vmap, fr);
  const vecP = (al_truthy(hiP) ? hiP : xaAirVVecTypeP(xaAirVOpType(aOp, valtbl)));
  const ra = ((ax >= 0n) ? ax : 30n);
  const rb = ((bx >= 0n) ? bx : 31n);
  const s0 = ((ax >= 0n) ? st : (al_truthy(vecP) ? tail(xaBeA64VSrc(aOp, 30n, locMap, vmap, fr, dataMap, st)) : xaBeA64LoadOpFprTyped(aOp, "f64", 30n, locMap, vmap, fr, dataMap, st)));
  const s1 = ((bx >= 0n) ? s0 : (al_truthy(vecP) ? tail(xaBeA64VSrc(bOp, 31n, locMap, vmap, fr, dataMap, s0)) : xaBeA64LoadOpFprTyped(bOp, "f64", 31n, locMap, vmap, fr, dataMap, s0)));
  const s2 = (
    al_truthy(hiP)
      ? (() => {
        const __th_1 = s1;
        const __th_2 = xaBeA64Emit([sym("v-dup-d"), 30n, ra, 1n], __th_1);
        const __th_3 = xaBeA64Emit([sym("v-dup-d"), 31n, rb, 1n], __th_2);
        return xaBeA64Emit([sym("v-zip1-d"), rd, 30n, 31n], __th_3);
      })()
      : xaBeA64Emit([sym("v-zip1-d"), rd, ra, rb], s1)
  );
  return xaBeA64VPut(d0Xloc, rd, fr, s2);
}

/** Lower `v.broadcast`: splat a scalar (zero, float, or integer) across every lane of `d0-ty`. */
export function xaBeA64EmitVBroadcast(d0Xloc: unknown, d0Ty: unknown, srcOp: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const ety = nth(0n, xaBeA64VecInfo(d0Ty));
  const arr = xaBeA64VArrOf(d0Ty);
  const tag = xaAirVOpTag(srcOp);
  const zeroP = (
    (al_eq(tag, sym("imm-i")) && al_equal(xaAirVOpArg1(srcOp), 0n)) ||
    (al_eq(tag, sym("imm-f")) && al_equal(xaAirVOpArg1(srcOp), "0.0"))
  );
  const rd = xaBeA64VDstReg(d0Xloc, 30n);
  return xaBeA64VPut(d0Xloc, rd, fr, (al_truthy(zeroP) ? xaBeA64Emit([sym("v-movi0"), rd], st) : ((al_equal(ety, "f64") || al_equal(ety, "f32")) ? (() => {
    const sx = xaBeA64OpFprReg(srcOp, locMap, vmap, fr);
    const rs = ((sx >= 0n) ? sx : 31n);
    const s0 = ((sx >= 0n) ? st : xaBeA64LoadOpFprTyped(srcOp, ety, 31n, locMap, vmap, fr, dataMap, st));
    return xaBeA64Emit([sym("v-dup-elt"), arr, rd, rs, 0n], s0);
  })() : (() => {
    const sg = xaBeA64OpGprReg(srcOp, locMap, vmap, fr);
    const rs = ((sg >= 0n) ? sg : 16n);
    const s0 = ((sg >= 0n) ? st : xaBeA64LoadOpGpr(srcOp, 16n, locMap, vmap, fr, null, dataMap, st));
    return xaBeA64Emit([sym("v-dup-gpr"), arr, rd, rs], s0);
  })())));
}

/** Emit the scalar emulation of one i64 lane of `v.mul` / `v.fma` (a*b, or a*b + c, wrapping) in `tmp0..tmp2`. */
export function xaBeA64SimdLaneStep(opstr: unknown, off: unknown, tmp0: unknown, tmp1: unknown, tmp2: unknown, t0: unknown, st: unknown): unknown {
  const dA = al_wrap((tmp0 + off));
  const s1 = (() => {
    const __th_1 = st;
    const __th_2 = xaBeA64EmitLoadOff(sym("x"), 16n, 29n, dA, 17n, __th_1);
    const __th_3 = xaBeA64EmitLoadOff(sym("x"), t0, 29n, al_wrap((tmp1 + off)), 17n, __th_2);
    return xaBeA64Emit([sym("mul"), 16n, 16n, t0], __th_3);
  })();
  const s2 = (
    al_equal(opstr, "v.fma")
      ? (() => {
        const __th_1 = s1;
        const __th_2 = xaBeA64EmitLoadOff(sym("x"), t0, 29n, al_wrap((tmp2 + off)), 17n, __th_1);
        return xaBeA64Emit([sym("add-r"), 16n, 16n, t0], __th_2);
      })()
      : s1
  );
  return xaBeA64EmitStoreOff(sym("x"), 16n, 29n, dA, 17n, s2);
}

/** Unroll the i64 lane emulation across lanes `0..lanes-1`. */
export function xaBeA64SimdLaneLoop(opstr: unknown, idx: unknown, lanes: unknown, tmp0: unknown, tmp1: unknown, tmp2: unknown, t0: unknown, st: unknown): unknown {
  if ((idx >= lanes)) {
    return st;
  } else {
    return xaBeA64SimdLaneLoop(opstr, al_wrap((idx + 1n)), lanes, tmp0, tmp1, tmp2, t0, xaBeA64SimdLaneStep(opstr, al_wrap((idx * 8n)), tmp0, tmp1, tmp2, t0, st));
  }
}

/**
 * Lower `v.mul`/`v.fma` on i64 lanes via staged scalar emulation in `tmp0..tmp2` (NEON lacks 64x64->64 `mul.2d`),
 * keeping every emitted instruction inside the post-emission A64 mnemonic whitelist.
 */
export function xaBeA64EmitVLaneOp(opstr: unknown, d0Xloc: unknown, vty: unknown, opA: unknown, opB: unknown, opC: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const vi = xaBeA64VecInfo(vty);
  const ety = nth(0n, vi);
  const chk = (
    al_equal(ety, "i64")
      ? true
      : (() => { throw new Error(("xa_be_a64: no lane emulation for " + opstr + " on " + ety)); })()
  );
  const tmp0 = xaBeA64FrTmp0(fr);
  const tmp1 = xaBeA64FrTmp1(fr);
  const tmp2 = xaBeA64FrTmp2(fr);
  const tmp3 = xaBeA64FrTmp3(fr);
  const t0 = xaBeA64PickGprTemp(null);
  const s0 = (() => {
    const __th_1 = st;
    const __th_2 = xaBeA64LoadOpFpr(opA, 30n, locMap, vmap, fr, dataMap, __th_1);
    const __th_3 = xaBeA64EmitStoreOff(sym("q"), 30n, 29n, tmp0, 17n, __th_2);
    const __th_4 = xaBeA64LoadOpFpr(opB, 30n, locMap, vmap, fr, dataMap, __th_3);
    return xaBeA64EmitStoreOff(sym("q"), 30n, 29n, tmp1, 17n, __th_4);
  })();
  const s1 = (
    (opC === null)
      ? s0
      : (() => {
        const __th_1 = s0;
        const __th_2 = xaBeA64LoadOpFpr(opC, 30n, locMap, vmap, fr, dataMap, __th_1);
        return xaBeA64EmitStoreOff(sym("q"), 30n, 29n, tmp2, 17n, __th_2);
      })()
  );
  const s2a = xaBeA64EmitStoreOff(sym("x"), t0, 29n, tmp3, 17n, s1);
  const s2b = xaBeA64SimdLaneLoop(opstr, 0n, nth(1n, vi), tmp0, tmp1, tmp2, t0, s2a);
  const s2 = xaBeA64EmitLoadOff(sym("x"), t0, 29n, tmp3, 17n, s2b);
  const dx = xaBeA64OpFprId(d0Xloc);
  if ((dx >= 0n)) {
    return xaBeA64EmitLoadOff(sym("q"), dx, 29n, tmp0, 17n, s2);
  } else {
    return xaBeA64MovXloc(d0Xloc, cons(sym("mem-simd"), tmp0), fr, s2);
  }
}

/**
 * Fails closed (raises) when a `v.*` instruction's result or any operand (variable or `imm-type`) is a vector wider
 * than 128 bits: the AArch64 lowering stages vectors through 16-byte temps. Returns t otherwise.
 */
export function xaBeA64VChkInst(opstr: unknown, args: unknown, d0Ty: unknown, valtbl: unknown): unknown {
  if ((al_truthy(xaBeA64VWideTyP(d0Ty)) || al_truthy(xaBeA64VWideOpsP(args, valtbl)))) {
    throw new Error(("xa_be_a64: " + (opstr + " of a vector wider than 128 bits is x86-64 AVX only")));
  } else {
    return true;
  }
}

/** Whether an AIR type is a vector wider than 16 bytes. */
export function xaBeA64VWideTyP(ty: unknown): unknown {
  return (pairp(ty) && (al_eq(head(ty), sym("vec")) && al_bool((nth(3n, xaBeA64VecInfo(ty)) > 16n))));
}

/** Whether any operand is a vector wider than 16 bytes (an `imm-type` payload or a variable's declared type). */
export function xaBeA64VWideOpsP(ops: unknown, valtbl: unknown): unknown {
  if ((!pairp(ops))) {
    return null;
  } else if (al_truthy((() => {
    const op = head(ops);
    return (
      pairp(op)
        ? al_or(
          (al_eq(xaAirVOpTag(op), sym("imm-type")) ? xaBeA64VWideTyP(xaAirVOpArg1(op)) : null),
          () => (al_eq(xaAirVOpTag(op), sym("var")) ? xaBeA64VWideTyP(xaAirVOpType(op, valtbl)) : null)
        )
        : null
    );
  })())) {
    return true;
  } else {
    return xaBeA64VWideOpsP(tail(ops), valtbl);
  }
}

/**
 * NEON mnemonic for a lane-wise `v.add`/`v.mul`/`v.div`/`v.cmpeq`/`v.fma`/`v.or` on element type `ety`, or nil
 * where NEON has no instruction (64-bit integer multiply), which keeps the lane emulation.
 */
export function xaBeA64VNeonMn(opstr: unknown, ety: unknown): unknown {
  const fl = (al_equal(ety, "f64") || al_equal(ety, "f32"));
  if (al_equal(opstr, "v.add")) {
    if (al_truthy(fl)) {
      return sym("v-fadd");
    } else {
      return sym("v-add");
    }
  } else if (al_equal(opstr, "v.sub")) {
    if (al_truthy(fl)) {
      return sym("v-fsub");
    } else {
      return sym("v-sub");
    }
  } else if (al_equal(opstr, "v.mul")) {
    if (al_truthy(fl)) {
      return sym("v-fmul");
    } else if (al_equal(ety, "i64")) {
      return null;
    } else {
      return sym("v-mul");
    }
  } else if (al_equal(opstr, "v.div")) {
    if (al_truthy(fl)) {
      return sym("v-fdiv");
    } else {
      return null;
    }
  } else if (al_equal(opstr, "v.min")) {
    if ((al_truthy(fl) || al_equal(ety, "i64"))) {
      return null;
    } else {
      return sym("v-smin");
    }
  } else if (al_equal(opstr, "v.max")) {
    if ((al_truthy(fl) || al_equal(ety, "i64"))) {
      return null;
    } else {
      return sym("v-smax");
    }
  } else if (al_equal(opstr, "v.cmpeq")) {
    if (al_truthy(fl)) {
      return sym("v-fcmeq");
    } else {
      return sym("v-cmeq");
    }
  } else if (al_equal(opstr, "v.cmpgt")) {
    if (al_truthy(fl)) {
      return sym("v-fcmgt");
    } else {
      return sym("v-cmgt");
    }
  } else if (al_equal(opstr, "v.fma")) {
    if (al_truthy(fl)) {
      return sym("v-fmla");
    } else if (al_equal(ety, "i64")) {
      return null;
    } else {
      return sym("v-mla");
    }
  } else if (al_equal(opstr, "v.or")) {
    return sym("v-orr");
  } else if (al_equal(opstr, "v.and")) {
    return sym("v-and");
  } else if (al_equal(opstr, "v.xor")) {
    return sym("v-eor");
  } else {
    return null;
  }
}

/** Arrangement operand of a lane-wise NEON op: bytes (b8/b16) for the bitwise ORR, else the vector's lanes. */
export function xaBeA64VOpArr(opstr: unknown, vty: unknown): unknown {
  if ((al_equal(opstr, "v.or") || al_equal(opstr, "v.and") || al_equal(opstr, "v.xor"))) {
    if ((nth(3n, xaBeA64VecInfo(vty)) > 8n)) {
      return sym("b16");
    } else {
      return sym("b8");
    }
  } else {
    return xaBeA64VArrOf(vty);
  }
}

/**
 * Lower `v.min`/`v.max` on f32/f64/i64 lanes via NEON `fcmgt`/`cmgt` + `bsl` so float NaN and -0.0/+0.0 match
 * scalar `(if (< a b) a b)` / `(if (> a b) a b)` and x86-64 SSE `minps`/`minpd`/`maxps`/`maxpd` bit-for-bit.
 */
export function xaBeA64EmitVNeonMinmax(minP: unknown, vty: unknown, d0Xloc: unknown, opA: unknown, opB: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const vi = xaBeA64VecInfo(vty);
  const ety = nth(0n, vi);
  const fl = (al_equal(ety, "f64") || al_equal(ety, "f32"));
  const cmpMn = (al_truthy(fl) ? sym("v-fcmgt") : sym("v-cmgt"));
  const arr = xaBeA64VArrOf(vty);
  const barr = ((nth(3n, vi) > 8n) ? sym("b16") : sym("b8"));
  const pa = xaBeA64VSrc(opA, 30n, locMap, vmap, fr, dataMap, st);
  const pb = xaBeA64VSrc(opB, 31n, locMap, vmap, fr, dataMap, tail(pa));
  const ra = head(pa);
  const rb = head(pb);
  const dx = xaBeA64OpFprId(d0Xloc);
  const borrow = (
    (al_bool((dx < 0n)) || (al_bool((dx === ra)) || al_bool((dx === rb)))) &&
    (
      (al_bool((ra === 30n)) || al_bool((rb === 30n))) &&
      (al_bool((ra === 31n)) || al_bool((rb === 31n)))
    )
  );
  const rm = (((dx >= 0n) && (!(dx === ra)) && (!(dx === rb))) ? dx : (((!(ra === 30n)) && (!(rb === 30n))) ? 30n : (((!(ra === 31n)) && (!(rb === 31n))) ? 31n : xaBeA64PickFprTemp([dx, 30n, 31n]))));
  const s0 = (
    al_truthy(borrow)
      ? (() => {
        const __th_1 = tail(pb);
        const __th_2 = xaBeA64Emit([sym("sub-i"), 31n, 31n, 16n], __th_1);
        return xaBeA64Emit([sym("str-q"), rm, 31n, 0n], __th_2);
      })()
      : tail(pb)
  );
  const s1 = (() => {
    const __th_1 = s0;
    const __th_2 = xaBeA64Emit((al_truthy(minP) ? [cmpMn, arr, rm, rb, ra] : [cmpMn, arr, rm, ra, rb]), __th_1);
    const __th_3 = xaBeA64Emit([sym("v-bsl"), barr, rm, ra, rb], __th_2);
    return xaBeA64VPut(d0Xloc, rm, fr, __th_3);
  })();
  if (al_truthy(borrow)) {
    const __th_1 = s1;
    const __th_2 = xaBeA64Emit([sym("ldr-q"), rm, 31n, 0n], __th_1);
    return xaBeA64Emit([sym("add-i"), 31n, 31n, 16n], __th_2);
  } else {
    return s1;
  }
}

/**
 * Lower `v.add`/`v.mul`/`v.cmpeq`/`v.or` as one NEON instruction vD = vA op vB (float lanes keep the a op b order,
 * so NaN-payload selection matches the scalar FADD/FMUL path); spilled operands stage in v30/v31.
 */
export function xaBeA64EmitVNeonBin(mn: unknown, arr: unknown, d0Xloc: unknown, opA: unknown, opB: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const pa = xaBeA64VSrc(opA, 30n, locMap, vmap, fr, dataMap, st);
  const pb = xaBeA64VSrc(opB, 31n, locMap, vmap, fr, dataMap, tail(pa));
  const rd = xaBeA64VDstReg(d0Xloc, 30n);
  return xaBeA64VPut(d0Xloc, rd, fr, xaBeA64Emit([mn, arr, rd, head(pa), head(pb)], tail(pb)));
}

/**
 * Lower `v.sqrt` as one NEON FSQRT vD = sqrt(vA) (the result register is write-only, so any aliasing is exact); a
 * spilled operand stages in v30.
 */
export function xaBeA64EmitVNeonUn(mn: unknown, arr: unknown, d0Xloc: unknown, opA: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const pa = xaBeA64VSrc(opA, 30n, locMap, vmap, fr, dataMap, st);
  const rd = xaBeA64VDstReg(d0Xloc, 30n);
  return xaBeA64VPut(d0Xloc, rd, fr, xaBeA64Emit([mn, arr, rd, head(pa)], tail(pa)));
}

/** Widen the products and reduce adjacent lanes without overflowing an i16 intermediate. */
// local
function xaBeA64VsdotPartials(byteP: unknown, r0: unknown, r1: unknown, ra: unknown, rb: unknown, st: unknown): unknown {
  const s0 = xaBeA64Emit([(al_truthy(byteP) ? sym("v-smull-h8") : sym("v-smull-s4")), r0, ra, rb], st);
  const s1 = xaBeA64Emit([(al_truthy(byteP) ? sym("v-smull2-h8") : sym("v-smull2-s4")), r1, ra, rb], s0);
  const s2 = (
    al_truthy(byteP)
      ? (() => {
        const __th_1 = s1;
        const __th_2 = xaBeA64Emit([sym("v-saddlp-s4"), r0, r0], __th_1);
        return xaBeA64Emit([sym("v-saddlp-s4"), r1, r1], __th_2);
      })()
      : s1
  );
  return xaBeA64Emit([sym("v-addp-s4"), r0, r0, r1], s2);
}

/** Lower signed byte dot using ARMv8.2-A `+dotprod` `sdot vD.4s, vA.16b, vB.16b` in place when possible. */
// local
function xaBeA64EmitVsdotDp(dst: unknown, acc: unknown, a: unknown, b: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const pa = xaBeA64VSrc(a, 30n, locMap, vmap, fr, dataMap, st);
  const pb = xaBeA64VSrc(b, 31n, locMap, vmap, fr, dataMap, tail(pa));
  const ra = head(pa);
  const rb = head(pb);
  const dx = xaBeA64OpFprId(dst);
  const cx = xaBeA64OpFprReg(acc, locMap, vmap, fr);
  const inDst = (
    al_bool((dx >= 0n)) &&
    (al_bool((dx === cx)) || (al_bool((!(dx === ra))) && al_bool((!(dx === rb)))))
  );
  const freeSc = (((!(ra === 30n)) && (!(rb === 30n))) ? 30n : (((!(ra === 31n)) && (!(rb === 31n))) ? 31n : -1n));
  const borrow = (al_bool((!al_truthy(inDst))) && al_bool((freeSc < 0n)));
  const rc = (al_truthy(inDst) ? dx : ((freeSc >= 0n) ? freeSc : xaBeA64PickFprTemp([dx, cx, ra, rb, 30n, 31n])));
  const s0 = (
    al_truthy(borrow)
      ? (() => {
        const __th_1 = tail(pb);
        const __th_2 = xaBeA64Emit([sym("sub-i"), 31n, 31n, 16n], __th_1);
        return xaBeA64Emit([sym("str-q"), rc, 31n, 0n], __th_2);
      })()
      : tail(pb)
  );
  const s1 = ((cx === rc) ? s0 : ((cx >= 0n) ? xaBeA64Emit([sym("v-mov"), rc, cx], s0) : xaBeA64LoadOpFpr(acc, rc, locMap, vmap, fr, dataMap, s0)));
  const s2 = xaBeA64Emit([sym("v-sdot-s4"), rc, ra, rb], s1);
  const s3 = (al_truthy(inDst) ? s2 : xaBeA64VPut(dst, rc, fr, s2));
  if (al_truthy(borrow)) {
    const __th_1 = s3;
    const __th_2 = xaBeA64Emit([sym("ldr-q"), rc, 31n, 0n], __th_1);
    return xaBeA64Emit([sym("add-i"), 31n, 31n, 16n], __th_2);
  } else {
    return s3;
  }
}

/** Lower signed byte or halfword dots: uses ARMv8.2-A `sdot` when `+dotprod` is enabled, else baseline NEON. */
// local
function xaBeA64EmitVsdot(dst: unknown, args: unknown, valtbl: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const acc = head(args);
  const a = nth(1n, args);
  const b = nth(2n, args);
  const byteP = al_equal(nth(0n, xaBeA64VecInfo(xaAirVOpType(a, valtbl))), "i8");
  if ((al_truthy(byteP) && al_truthy(xaBeA64UseDotprodP(nth(2n, st))))) {
    return xaBeA64EmitVsdotDp(dst, acc, a, b, locMap, vmap, fr, dataMap, st);
  } else {
    const pa = xaBeA64VSrc(a, 30n, locMap, vmap, fr, dataMap, st);
    const pb = xaBeA64VSrc(b, 31n, locMap, vmap, fr, dataMap, tail(pa));
    const rd = xaBeA64VDstReg(dst, 30n);
    const avoid = [rd, head(pa), head(pb), xaBeA64OpFprReg(acc, locMap, vmap, fr)];
    const r0 = xaBeA64PickFprTemp(avoid);
    const r1 = xaBeA64PickFprTemp(cons(r0, avoid));
    const s0 = (() => {
      const __th_1 = tail(pb);
      const __th_2 = xaBeA64Emit([sym("sub-i"), 31n, 31n, 32n], __th_1);
      return xaBeA64Emit([sym("stp-q-off"), r0, r1, 31n, 0n], __th_2);
    })();
    const s1 = xaBeA64VsdotPartials(byteP, r0, r1, head(pa), head(pb), s0);
    const pc = xaBeA64VSrc(acc, 31n, locMap, vmap, fr, dataMap, s1);
    const __th_1 = tail(pc);
    const __th_2 = xaBeA64Emit([sym("v-add"), sym("s4"), rd, r0, head(pc)], __th_1);
    const __th_3 = xaBeA64Emit([sym("ldp-q-off"), r0, r1, 31n, 0n], __th_2);
    const __th_4 = xaBeA64Emit([sym("add-i"), 31n, 31n, 32n], __th_3);
    return xaBeA64VPut(dst, rd, fr, __th_4);
  }
}

/**
 * Lower `v.fma` (a*b + c: FMLA single-rounding for float lanes, MLA wrapping for integer lanes) accumulating into
 * c's value: in place when the result shares c's register, else in the result register when it aliases neither
 * multiplicand, else in v31. A spilled multiplicand loads into v30; when both are spilled the second borrows a
 * caller-saved V register saved below sp.
 */
export function xaBeA64EmitVNeonFma(mn: unknown, arr: unknown, d0Xloc: unknown, opA: unknown, opB: unknown, opC: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const dx = xaBeA64OpFprId(d0Xloc);
  const ax = xaBeA64OpFprReg(opA, locMap, vmap, fr);
  const bx = xaBeA64OpFprReg(opB, locMap, vmap, fr);
  const cx = xaBeA64OpFprReg(opC, locMap, vmap, fr);
  const acc = (((dx >= 0n) && ((dx === cx) || ((!(dx === ax)) && (!(dx === bx))))) ? dx : 31n);
  const s0 = ((cx === acc) ? st : ((cx >= 0n) ? xaBeA64Emit([sym("v-mov"), acc, cx], st) : xaBeA64LoadOpFpr(opC, acc, locMap, vmap, fr, dataMap, st)));
  const ra = ((ax >= 0n) ? ax : 30n);
  const s1 = ((ax >= 0n) ? s0 : xaBeA64LoadOpFpr(opA, 30n, locMap, vmap, fr, dataMap, s0));
  const sameAb = (al_bool((ax < 0n)) && (al_bool((bx < 0n)) && al_equal(opA, opB)));
  const borrow = (al_bool((ax < 0n)) && (al_bool((bx < 0n)) && al_bool((!al_truthy(sameAb)))));
  const tf = (al_truthy(borrow) ? xaBeA64PickFprTemp([cx, dx, acc, 30n, 31n]) : -1n);
  const rb = ((bx >= 0n) ? bx : ((ax < 0n) ? (al_truthy(sameAb) ? 30n : tf) : 30n));
  const s2 = (((bx >= 0n) || al_truthy(sameAb)) ? s1 : (al_truthy(borrow) ? (() => {
    const __th_1 = s1;
    const __th_2 = xaBeA64Emit([sym("sub-i"), 31n, 31n, 16n], __th_1);
    const __th_3 = xaBeA64Emit([sym("str-q"), tf, 31n, 0n], __th_2);
    return xaBeA64LoadOpFpr(opB, tf, locMap, vmap, fr, dataMap, __th_3);
  })() : xaBeA64LoadOpFpr(opB, 30n, locMap, vmap, fr, dataMap, s1)));
  const s3 = xaBeA64Emit([mn, arr, acc, ra, rb], s2);
  const s4 = (
    al_truthy(borrow)
      ? (() => {
        const __th_1 = s3;
        const __th_2 = xaBeA64Emit([sym("ldr-q"), tf, 31n, 0n], __th_1);
        return xaBeA64Emit([sym("add-i"), 31n, 31n, 16n], __th_2);
      })()
      : s3
  );
  return xaBeA64VPut(d0Xloc, acc, fr, s4);
}

/** Widen the selected half with baseline NEON, including exact subnormals and quieted NaN payloads. */
// local
function xaBeA64EmitVf16Widen(dst: unknown, args: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const hiP = al_bool((xaAirVOpArg1(nth(1n, args)) === 1n));
  const ps = xaBeA64VSrc(head(args), 30n, locMap, vmap, fr, dataMap, st);
  const rd = xaBeA64VDstReg(dst, 30n);
  return xaBeA64VPut(dst, rd, fr, xaBeA64Emit([(al_truthy(hiP) ? sym("v-fcvtl2-h") : sym("v-fcvtl-h")), rd, head(ps)], tail(ps)));
}

/**
 * After IEEE half conversion, a lane is NaN iff its sign-cleared bits exceed +infinity.
 * Classifying the packed result handles both halves with one mask and preserves signed zero and infinity.
 */
// local
function xaBeA64Vf16NarrowNan(rc: unknown, st: unknown): unknown {
  const __th_1 = st;
  const __th_2 = xaBeA64Emit([sym("movz"), 16n, 32767n, 0n], __th_1);
  const __th_3 = xaBeA64Emit([sym("v-dup-gpr"), sym("h8"), 31n, 16n], __th_2);
  const __th_4 = xaBeA64Emit([sym("v-and"), sym("b16"), 31n, 30n, 31n], __th_3);
  const __th_5 = xaBeA64Emit([sym("movz"), 16n, 31744n, 0n], __th_4);
  const __th_6 = xaBeA64Emit([sym("v-dup-gpr"), sym("h8"), rc, 16n], __th_5);
  const __th_7 = xaBeA64Emit([sym("v-cmgt"), sym("h8"), 31n, 31n, rc], __th_6);
  const __th_8 = xaBeA64Emit([sym("movz"), 16n, 32256n, 0n], __th_7);
  const __th_9 = xaBeA64Emit([sym("v-dup-gpr"), sym("h8"), rc, 16n], __th_8);
  return xaBeA64Emit([sym("v-bsl"), sym("b16"), 31n, rc, 30n], __th_9);
}

/**
 * Pack into v30 before touching the allocated destination (which may alias either input).
 * For a spilled destination borrow and restore one full V register for the NaN mask constants.
 */
// local
function xaBeA64EmitVf16Narrow(dst: unknown, args: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const lo = xaBeA64VSrc(head(args), 30n, locMap, vmap, fr, dataMap, st);
  const hi = xaBeA64VSrc(nth(1n, args), 31n, locMap, vmap, fr, dataMap, tail(lo));
  const dx = xaBeA64OpFprId(dst);
  const spillP = al_bool((dx < 0n));
  const rc = (al_truthy(spillP) ? xaBeA64PickFprTemp([30n, 31n]) : dx);
  const s0 = (() => {
    const __th_1 = tail(hi);
    const __th_2 = xaBeA64Emit([sym("v-fcvtn-h"), 30n, head(lo)], __th_1);
    return xaBeA64Emit([sym("v-fcvtn2-h"), 30n, head(hi)], __th_2);
  })();
  const s1 = (
    al_truthy(spillP)
      ? (() => {
        const __th_1 = s0;
        const __th_2 = xaBeA64Emit([sym("sub-i"), 31n, 31n, 16n], __th_1);
        return xaBeA64Emit([sym("str-q"), rc, 31n, 0n], __th_2);
      })()
      : s0
  );
  const s2 = xaBeA64Vf16NarrowNan(rc, s1);
  const s3 = (
    al_truthy(spillP)
      ? (() => {
        const __th_1 = s2;
        const __th_2 = xaBeA64Emit([sym("ldr-q"), rc, 31n, 0n], __th_1);
        return xaBeA64Emit([sym("add-i"), 31n, 31n, 16n], __th_2);
      })()
      : s2
  );
  return xaBeA64VPut(dst, 31n, fr, s3);
}

/** Lower `v.widen` of the low lanes: f32 -> f64 exactly with FCVTL, i32 -> i64 sign-extended with SXTL. */
export function xaBeA64EmitVWiden(d0Xloc: unknown, d0Ty: unknown, srcOp: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const fl = al_equal(nth(0n, xaBeA64VecInfo(d0Ty)), "f64");
  const ps = xaBeA64VSrc(srcOp, 30n, locMap, vmap, fr, dataMap, st);
  const rd = xaBeA64VDstReg(d0Xloc, 30n);
  return xaBeA64VPut(d0Xloc, rd, fr, xaBeA64Emit([(al_truthy(fl) ? sym("v-fcvtl") : sym("v-sxtl")), rd, head(ps)], tail(ps)));
}

/**
 * Lower `v.extract` of lane k (scalar) or of the k-th 4/8/16-byte part (vector): from a V register by SMOV/UMOV
 * (integer lanes sign-extended like the scalar loads) or a scalar DUP / register copy; from a spill slot by one load.
 */
export function xaBeA64EmitVExtract(d0Xloc: unknown, d0Ty: unknown, srcOp: unknown, k: unknown, valtbl: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const sty = xaAirVOpType(srcOp, valtbl);
  const svi = xaBeA64VecInfo(sty);
  const ety = nth(0n, svi);
  const eb = nth(2n, svi);
  const vecP = (pairp(d0Ty) && al_eq(head(d0Ty), sym("vec")));
  const db = (al_truthy(vecP) ? nth(3n, xaBeA64VecInfo(d0Ty)) : eb);
  const fpP = (al_truthy(vecP) ? vecP : (al_equal(ety, "f64") || al_equal(ety, "f32")));
  const chk = (
    ((!al_truthy(fpP)) || (db === 4n) || (db === 8n) || (db === 16n))
      ? true
      : (() => { throw new Error(("xa_be_a64: v.extract of a " + (al_str(db) + "-byte part is unsupported"))); })()
  );
  const sx = xaBeA64OpFprReg(srcOp, locMap, vmap, fr);
  const sxl = (
    al_eq(xaAirVOpTag(srcOp), sym("var"))
      ? xaBeA64VregLoc(xaAirVOpArg1(srcOp), locMap, vmap, fr)
      : null
  );
  const moff = (
    ((sx < 0n) &&
      pairp(sxl) &&
      (al_eq(head(sxl), sym("mem-simd")) || al_eq(head(sxl), sym("mem-16tmp"))))
      ? tail(sxl)
      : null
  );
  if (((!(moff === null)) && al_truthy(fpP))) {
    const rd = xaBeA64VDstReg(d0Xloc, 30n);
    return xaBeA64VPut(d0Xloc, rd, fr, xaBeA64EmitLoadOff(
      ((db === 16n) ? sym("q") : ((db === 8n) ? sym("d") : sym("s"))),
      rd,
      29n,
      al_wrap((moff + al_wrap((k * db)))),
      17n,
      st
    ));
  } else if ((!(moff === null))) {
    const dg = xaBeA64OpGprId(d0Xloc);
    const rd = ((dg >= 0n) ? dg : 16n);
    const __th_1 = st;
    const __th_2 = xaBeA64EmitLoadOff(
      ((eb === 1n) ? sym("sb") : ((eb === 2n) ? sym("sh") : ((eb === 4n) ? sym("sw") : sym("x")))),
      rd,
      29n,
      al_wrap((moff + al_wrap((k * eb)))),
      17n,
      __th_1
    );
    return xaBeA64StoreGpr(d0Xloc, rd, __th_2);
  } else if (al_truthy(fpP)) {
    const ps = xaBeA64VSrc(srcOp, 30n, locMap, vmap, fr, dataMap, st);
    const rs = head(ps);
    const rd = xaBeA64VDstReg(d0Xloc, 31n);
    return xaBeA64VPut(d0Xloc, rd, fr, ((db === 16n) ? ((rd === rs) ? tail(ps) : xaBeA64Emit([sym("v-mov"), rd, rs], tail(ps))) : ((db === 8n) ? xaBeA64Emit([sym("v-dup-d"), rd, rs, k], tail(ps)) : xaBeA64Emit([sym("v-dup-s"), rd, rs, k], tail(ps)))));
  } else {
    const ps = xaBeA64VSrc(srcOp, 30n, locMap, vmap, fr, dataMap, st);
    const dg = xaBeA64OpGprId(d0Xloc);
    const rd = ((dg >= 0n) ? dg : 16n);
    const mn = ((eb === 1n) ? sym("v-smov-b") : ((eb === 2n) ? sym("v-smov-h") : ((eb === 4n) ? sym("v-smov-s") : sym("v-umov-d"))));
    const __th_1 = tail(ps);
    const __th_2 = xaBeA64Emit([mn, rd, head(ps), k], __th_1);
    return xaBeA64StoreGpr(d0Xloc, rd, __th_2);
  }
}

/**
 * Fold movemask bits in v31: each step merges adjacent s-byte lanes (each holding s/eb mask bits in its low bits)
 * into 2s-byte lanes with USRA by 8s - s/eb, until each 64-bit lane holds its lanes' bits in its low byte.
 */
export function xaBeA64VMaskFoldLoop(s: unknown, eb: unknown, q: unknown, st: unknown): unknown {
  if ((s >= 8n)) {
    return st;
  } else {
    const s2 = al_wrap((s * 2n));
    const arr = ((s2 === 8n) ? sym("d2") : ((s2 === 4n) ? (al_truthy(q) ? sym("s4") : sym("s2")) : (al_truthy(q) ? sym("h8") : sym("h4"))));
    return xaBeA64VMaskFoldLoop(s2, eb, q, xaBeA64Emit([sym("v-usra"), arr, 31n, 31n, al_wrap((al_wrap((8n * s)) - al_div(s, eb)))], st));
  }
}

/**
 * Lower `v.movemask` (lane sign bits packed into the low bits of a GPR): USHR isolates each sign bit, USRA folds
 * lane pairs, then the low bytes of the two 64-bit halves are joined (masked to the vector's lane count).
 */
export function xaBeA64EmitVMovemask(d0Xloc: unknown, srcOp: unknown, valtbl: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const vty = xaAirVOpType(srcOp, valtbl);
  const vi = xaBeA64VecInfo(vty);
  const lanes = nth(1n, vi);
  const eb = nth(2n, vi);
  const q = al_bool((nth(3n, vi) > 8n));
  const half = al_div(8n, eb);
  const all = (al_truthy(q) ? al_wrap((2n * half)) : half);
  const ps = xaBeA64VSrc(srcOp, 30n, locMap, vmap, fr, dataMap, st);
  const dg = xaBeA64OpGprId(d0Xloc);
  const rd = ((dg >= 0n) ? dg : 16n);
  const s0 = (() => {
    const __th_1 = tail(ps);
    const __th_2 = xaBeA64Emit(
      [sym("v-ushr"), xaBeA64VArrOf(vty), 31n, head(ps), al_wrap((al_wrap((8n * eb)) - 1n))],
      __th_1
    );
    const __th_3 = xaBeA64VMaskFoldLoop(eb, eb, q, __th_2);
    return xaBeA64Emit([sym("v-umov-b"), rd, 31n, 0n], __th_3);
  })();
  const s1 = (
    al_truthy(q)
      ? (() => {
        const __th_1 = s0;
        const __th_2 = xaBeA64Emit([sym("v-umov-b"), 17n, 31n, 8n], __th_1);
        return xaBeA64Emit([sym("add-r-lsl"), rd, rd, 17n, half], __th_2);
      })()
      : s0
  );
  const s2 = (
    (lanes < all)
      ? xaBeA64EmitBitm(
        sym("and-bm"),
        sym("and-r"),
        rd,
        rd,
        al_wrap((al_wrap((1n << (lanes & 63n))) - 1n)),
        17n,
        s1
      )
      : s1
  );
  return xaBeA64StoreGpr(d0Xloc, rd, s2);
}

/**
 * Lower `v.reduce` with an across-lanes NEON form where it computes the lane fold's exact value: integer add
 * (ADDV; ADDP for i64x2) and signed min/max (SMINV/SMAXV), sign-extended by SMOV; f64x2 add (FADDP); f32x4 add in
 * f64 (FCVTL halves, sequential lane order, one final rounding). Returns nil for every other form.
 */
export function xaBeA64EmitVNeonReduce(d0Xloc: unknown, args: unknown, valtbl: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const a0 = head(args);
  const hasRop = (pairp(args) && al_eq(xaAirVOpTag(a0), sym("imm-sym")));
  const rop = (al_truthy(hasRop) ? stringDowncase(xaAirVOpArg1(a0)) : "add");
  const rem = (al_truthy(hasRop) ? tail(args) : args);
  const hasTy = (pairp(rem) && al_eq(xaAirVOpTag(head(rem)), sym("imm-type")));
  const srcOp = (al_truthy(hasTy) ? nth(1n, rem) : head(rem));
  const vty = xaAirVOpType(srcOp, valtbl);
  const vi = xaBeA64VecInfo(vty);
  const ety = nth(0n, vi);
  const eb = nth(2n, vi);
  const tb = nth(3n, vi);
  const intP = al_bool((!(al_equal(ety, "f64") || al_equal(ety, "f32"))));
  const across = (
    al_truthy(intP)
      ? (al_bool((eb < 8n)) && (al_bool((tb === 16n)) || (al_bool((tb === 8n)) && al_bool((eb < 4n)))))
      : null
  );
  const kind = ((al_truthy(across) && al_equal(rop, "add")) ? sym("v-addv") : ((al_truthy(across) && al_equal(rop, "min")) ? sym("v-sminv") : ((al_truthy(across) && al_equal(rop, "max")) ? sym("v-smaxv") : ((al_equal(ety, "i64") && (tb === 16n) && al_equal(rop, "add")) ? sym("i64-add") : ((al_equal(ety, "i64") &&
    (tb === 16n) &&
    (al_equal(rop, "mul") ||
      al_equal(rop, "and") ||
      al_equal(rop, "or") ||
      al_equal(rop, "xor") ||
      al_equal(rop, "min") ||
      al_equal(rop, "max"))) ? sym("i64-lane2") : ((al_equal(ety, "f64") && (tb === 16n) && al_equal(rop, "add")) ? sym("f64-add") : ((al_equal(ety, "f64") && (tb === 16n) && al_equal(rop, "mul")) ? sym("f64-mul") : ((al_equal(ety, "f32") && (tb === 16n) && al_equal(rop, "add")) ? sym("f32-add") : null))))))));
  if ((kind === null)) {
    return null;
  } else {
    const ps = xaBeA64VSrc(srcOp, 30n, locMap, vmap, fr, dataMap, st);
    const rs = head(ps);
    const s0 = tail(ps);
    if ((al_eq(kind, sym("v-addv")) ||
      al_eq(kind, sym("v-sminv")) ||
      al_eq(kind, sym("v-smaxv")) ||
      al_eq(kind, sym("i64-add")))) {
      const dg = xaBeA64OpGprId(d0Xloc);
      const rd = ((dg >= 0n) ? dg : 16n);
      const s1 = (
        al_eq(kind, sym("i64-add"))
          ? (() => {
            const __th_1 = s0;
            const __th_2 = xaBeA64Emit([sym("v-addp-d"), 31n, rs], __th_1);
            return xaBeA64Emit([sym("v-umov-d"), rd, 31n, 0n], __th_2);
          })()
          : (() => {
            const __th_1 = s0;
            const __th_2 = xaBeA64Emit([kind, xaBeA64VArrOf(vty), 31n, rs], __th_1);
            return xaBeA64Emit(
              [((eb === 1n) ? sym("v-smov-b") : ((eb === 2n) ? sym("v-smov-h") : sym("v-smov-s"))), rd, 31n, 0n],
              __th_2
            );
          })()
      );
      return xaBeA64StoreGpr(d0Xloc, rd, s1);
    } else if (al_eq(kind, sym("i64-lane2"))) {
      const dg = xaBeA64OpGprId(d0Xloc);
      const rd = ((dg >= 0n) ? dg : 16n);
      const r1 = ((rd === 16n) ? 17n : 16n);
      const s1 = (() => {
        const __th_1 = s0;
        const __th_2 = xaBeA64Emit([sym("v-umov-d"), rd, rs, 0n], __th_1);
        return xaBeA64Emit([sym("v-umov-d"), r1, rs, 1n], __th_2);
      })();
      const s2 = (al_equal(rop, "mul") ? xaBeA64Emit([sym("mul"), rd, rd, r1], s1) : (al_equal(rop, "and") ? xaBeA64Emit([sym("and-r"), rd, rd, r1], s1) : (al_equal(rop, "or") ? xaBeA64Emit([sym("orr-r"), rd, rd, r1], s1) : (al_equal(rop, "xor") ? xaBeA64Emit([sym("eor-r"), rd, rd, r1], s1) : (al_equal(rop, "min") ? (() => {
        const __th_1 = s1;
        const __th_2 = xaBeA64Emit([sym("cmp-r"), r1, rd], __th_1);
        return xaBeA64Emit([sym("csel"), rd, r1, rd, "lt"], __th_2);
      })() : (() => {
        const __th_1 = s1;
        const __th_2 = xaBeA64Emit([sym("cmp-r"), r1, rd], __th_1);
        return xaBeA64Emit([sym("csel"), rd, r1, rd, "gt"], __th_2);
      })())))));
      return xaBeA64StoreGpr(d0Xloc, rd, s2);
    } else if (al_eq(kind, sym("f64-add"))) {
      const rd = xaBeA64VDstReg(d0Xloc, 31n);
      return xaBeA64VPut(d0Xloc, rd, fr, xaBeA64Emit([sym("v-faddp-d"), rd, rs], s0));
    } else if (al_eq(kind, sym("f64-mul"))) {
      const rd = xaBeA64VDstReg(d0Xloc, 31n);
      return xaBeA64VPut(d0Xloc, rd, fr, (() => {
        const __th_1 = s0;
        const __th_2 = xaBeA64Emit([sym("v-dup-d"), 31n, rs, 1n], __th_1);
        return xaBeA64Emit([sym("fmul-d"), rd, rs, 31n], __th_2);
      })());
    } else {
      const rd = xaBeA64VDstReg(d0Xloc, 31n);
      return xaBeA64VPut(d0Xloc, rd, fr, (() => {
        const __th_1 = s0;
        const __th_2 = xaBeA64Emit([sym("v-fcvtl"), 31n, rs], __th_1);
        const __th_3 = xaBeA64Emit([sym("v-faddp-d"), 31n, 31n], __th_2);
        const __th_4 = xaBeA64Emit([sym("v-fcvtl2"), 30n, rs], __th_3);
        const __th_5 = xaBeA64Emit([sym("fadd-d"), 31n, 31n, 30n], __th_4);
        const __th_6 = xaBeA64Emit([sym("v-dup-d"), 30n, 30n, 1n], __th_5);
        const __th_7 = xaBeA64Emit([sym("fadd-d"), 31n, 31n, 30n], __th_6);
        return xaBeA64Emit([sym("fcvt-sd"), rd, 31n], __th_7);
      })());
    }
  }
}

/** Emit one horizontal float reduction step (add, mul, or NaN-propagating min/max) on FPR accumulators. */
export function xaBeA64SimdRedFloatStep(rop: unknown, ety: unknown, dX: unknown, tf: unknown, st: unknown): unknown {
  const f32P = al_equal(ety, "f32");
  const s0 = (
    al_truthy(f32P)
      ? (() => {
        const __th_1 = st;
        const __th_2 = xaBeA64EmitLoadOff(sym("s"), 31n, 29n, dX, 17n, __th_1);
        return xaBeA64Emit([sym("fcvt-ds"), 31n, 31n], __th_2);
      })()
      : xaBeA64EmitLoadOff(sym("d"), 31n, 29n, dX, 17n, st)
  );
  if (al_equal(rop, "mul")) {
    return xaBeA64Emit([sym("fmul-d"), tf, tf, 31n], s0);
  } else if ((al_equal(rop, "min") || al_equal(rop, "max"))) {
    const lskR = xaBeA64NewLbl(".Lvrfs_", s0);
    const lsk = head(lskR);
    const lcpR = xaBeA64NewLbl(".Lvrfc_", tail(lskR));
    const lcp = head(lcpR);
    const cc = (al_equal(rop, "min") ? "le" : "ge");
    const __th_1 = tail(lcpR);
    const __th_2 = xaBeA64Emit([sym("fcmp-d"), tf, tf], __th_1);
    const __th_3 = xaBeA64Emit([sym("bcond"), "vs", lsk], __th_2);
    const __th_4 = xaBeA64Emit([sym("fcmp-d"), 31n, 31n], __th_3);
    const __th_5 = xaBeA64Emit([sym("bcond"), "vs", lcp], __th_4);
    const __th_6 = xaBeA64Emit([sym("fcmp-d"), tf, 31n], __th_5);
    const __th_7 = xaBeA64Emit([sym("bcond"), cc, lsk], __th_6);
    const __th_8 = xaBeA64Emit([sym("lbl"), lcp], __th_7);
    const __th_9 = xaBeA64Emit([sym("fmov-dd"), tf, 31n], __th_8);
    return xaBeA64Emit([sym("lbl"), lsk], __th_9);
  } else {
    return xaBeA64Emit([sym("fadd-d"), tf, tf, 31n], s0);
  }
}

/** Unroll horizontal floating-point vector reduction across lanes `1..lanes-1`. */
export function xaBeA64SimdRedFloatLoop(rop: unknown, ety: unknown, idx: unknown, lanes: unknown, eb: unknown, tmp0: unknown, tf: unknown, st: unknown): unknown {
  if ((idx >= lanes)) {
    return st;
  } else {
    return xaBeA64SimdRedFloatLoop(rop, ety, al_wrap((idx + 1n)), lanes, eb, tmp0, tf, xaBeA64SimdRedFloatStep(rop, ety, al_wrap((tmp0 + al_wrap((idx * eb)))), tf, st));
  }
}

/** Unroll horizontal integer vector reduction (add/mul/and/or/xor/signed min/max) across lanes `1..lanes-1`. */
export function xaBeA64SimdRedIntLoop(rop: unknown, ety: unknown, idx: unknown, lanes: unknown, eb: unknown, tmp0: unknown, rAcc: unknown, st: unknown): unknown {
  if ((idx >= lanes)) {
    return st;
  } else {
    const dX = al_wrap((tmp0 + al_wrap((idx * eb))));
    const signedP = (al_equal(rop, "min") || al_equal(rop, "max"));
    const wk = (al_equal(ety, "i8") ? (al_truthy(signedP) ? sym("sb") : sym("b")) : (al_equal(ety, "i16") ? (al_truthy(signedP) ? sym("sh") : sym("h")) : (al_equal(ety, "i32") ? (al_truthy(signedP) ? sym("sw") : sym("w")) : sym("x"))));
    const s1 = xaBeA64EmitLoadOff(wk, 16n, 29n, dX, 17n, st);
    const s2 = (al_equal(rop, "mul") ? xaBeA64Emit([sym("mul"), rAcc, rAcc, 16n], s1) : (al_equal(rop, "and") ? xaBeA64Emit([sym("and-r"), rAcc, rAcc, 16n], s1) : (al_equal(rop, "or") ? xaBeA64Emit([sym("orr-r"), rAcc, rAcc, 16n], s1) : (al_equal(rop, "xor") ? xaBeA64Emit([sym("eor-r"), rAcc, rAcc, 16n], s1) : (al_equal(rop, "min") ? (() => {
      const __th_1 = s1;
      const __th_2 = xaBeA64Emit([sym("cmp-r"), 16n, rAcc], __th_1);
      return xaBeA64Emit([sym("csel"), rAcc, 16n, rAcc, "lt"], __th_2);
    })() : (al_equal(rop, "max") ? (() => {
      const __th_1 = s1;
      const __th_2 = xaBeA64Emit([sym("cmp-r"), 16n, rAcc], __th_1);
      return xaBeA64Emit([sym("csel"), rAcc, 16n, rAcc, "gt"], __th_2);
    })() : xaBeA64Emit([sym("add-r"), rAcc, rAcc, 16n], s1)))))));
    return xaBeA64SimdRedIntLoop(rop, ety, al_wrap((idx + 1n)), lanes, eb, tmp0, rAcc, s2);
  }
}

/** Lower `v.reduce` by spilling the vector to `tmp0` and folding all lanes into a scalar GPR or FPR. */
export function xaBeA64EmitVReduce(d0Xloc: unknown, args: unknown, valtbl: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const a0 = head(args);
  const hasRop = (pairp(args) && al_eq(xaAirVOpTag(a0), sym("imm-sym")));
  const rop = (al_truthy(hasRop) ? stringDowncase(xaAirVOpArg1(a0)) : "add");
  const rem = (al_truthy(hasRop) ? tail(args) : args);
  const hasTy = (pairp(rem) && al_eq(xaAirVOpTag(head(rem)), sym("imm-type")));
  const srcOp = (al_truthy(hasTy) ? nth(1n, rem) : head(rem));
  const vty = xaAirVOpType(srcOp, valtbl);
  const vi = xaBeA64VecInfo(vty);
  const ety = nth(0n, vi);
  const lanes = nth(1n, vi);
  const eb = nth(2n, vi);
  const isFl = (al_equal(ety, "f64") || al_equal(ety, "f32"));
  const tmp0 = xaBeA64FrTmp0(fr);
  const tmp1 = xaBeA64FrTmp1(fr);
  if (al_truthy(isFl)) {
    const dx = xaBeA64OpFprId(d0Xloc);
    const tf = ((dx >= 0n) ? dx : 30n);
    const s0 = (() => {
      const __th_1 = st;
      const __th_2 = xaBeA64LoadOpFpr(srcOp, 30n, locMap, vmap, fr, dataMap, __th_1);
      const __th_3 = xaBeA64EmitStoreOff(sym("q"), 30n, 29n, tmp0, 17n, __th_2);
      return xaBeA64EmitLoadOff((al_equal(ety, "f32") ? sym("s") : sym("d")), tf, 29n, tmp0, 17n, __th_3);
    })();
    const s1 = (al_equal(ety, "f32") ? xaBeA64Emit([sym("fcvt-ds"), tf, tf], s0) : s0);
    const s2 = xaBeA64SimdRedFloatLoop(rop, ety, 1n, lanes, eb, tmp0, tf, s1);
    const s3 = (al_equal(ety, "f32") ? xaBeA64Emit([sym("fcvt-sd"), tf, tf], s2) : s2);
    return xaBeA64StoreFpr(d0Xloc, tf, fr, s3);
  } else {
    const dg = xaBeA64OpGprId(d0Xloc);
    const rD = ((dg >= 0n) ? dg : xaBeA64PickGprTemp(null));
    const signedP = (al_equal(rop, "min") || al_equal(rop, "max"));
    const wk = (al_equal(ety, "i8") ? (al_truthy(signedP) ? sym("sb") : sym("b")) : (al_equal(ety, "i16") ? (al_truthy(signedP) ? sym("sh") : sym("h")) : (al_equal(ety, "i32") ? (al_truthy(signedP) ? sym("sw") : sym("w")) : sym("x"))));
    const s0 = ((dg < 0n) ? xaBeA64EmitStoreOff(sym("x"), rD, 29n, tmp1, 17n, st) : st);
    const s1 = (() => {
      const __th_1 = s0;
      const __th_2 = xaBeA64LoadOpFpr(srcOp, 30n, locMap, vmap, fr, dataMap, __th_1);
      const __th_3 = xaBeA64EmitStoreOff(sym("q"), 30n, 29n, tmp0, 17n, __th_2);
      return xaBeA64EmitLoadOff(wk, rD, 29n, tmp0, 17n, __th_3);
    })();
    const s2 = xaBeA64SimdRedIntLoop(rop, ety, 1n, lanes, eb, tmp0, rD, s1);
    const s3 = xaBeA64WrapRegWidth(rD, ety, true, s2);
    const s4 = xaBeA64StoreGpr(d0Xloc, rD, s3);
    if ((dg < 0n)) {
      return xaBeA64EmitLoadOff(sym("x"), rD, 29n, tmp1, 17n, s4);
    } else {
      return s4;
    }
  }
}

/** Linux AArch64 (asm-generic/unistd.h) syscall table */
export function xaBeA64SysNum(sname: unknown): unknown {
  if (al_equal(sname, "getcwd")) {
    return 17n;
  } else if (al_equal(sname, "dup")) {
    return 23n;
  } else if (al_equal(sname, "dup3")) {
    return 24n;
  } else if (al_equal(sname, "fcntl")) {
    return 25n;
  } else if (al_equal(sname, "ioctl")) {
    return 29n;
  } else if (al_equal(sname, "flock")) {
    return 32n;
  } else if (al_equal(sname, "mkdirat")) {
    return 34n;
  } else if (al_equal(sname, "unlinkat")) {
    return 35n;
  } else if (al_equal(sname, "renameat")) {
    return 38n;
  } else if (al_equal(sname, "ftruncate")) {
    return 46n;
  } else if (al_equal(sname, "fallocate")) {
    return 47n;
  } else if (al_equal(sname, "chdir")) {
    return 49n;
  } else if (al_equal(sname, "fchmod")) {
    return 52n;
  } else if (al_equal(sname, "fchmodat")) {
    return 53n;
  } else if (al_equal(sname, "openat")) {
    return 56n;
  } else if (al_equal(sname, "close")) {
    return 57n;
  } else if (al_equal(sname, "pipe2")) {
    return 59n;
  } else if (al_equal(sname, "getdents64")) {
    return 61n;
  } else if (al_equal(sname, "lseek")) {
    return 62n;
  } else if (al_equal(sname, "read")) {
    return 63n;
  } else if (al_equal(sname, "write")) {
    return 64n;
  } else if (al_equal(sname, "readv")) {
    return 65n;
  } else if (al_equal(sname, "writev")) {
    return 66n;
  } else if (al_equal(sname, "pread64")) {
    return 67n;
  } else if (al_equal(sname, "pwrite64")) {
    return 68n;
  } else if (al_equal(sname, "ppoll")) {
    return 73n;
  } else if (al_equal(sname, "readlinkat")) {
    return 78n;
  } else if (al_equal(sname, "newfstatat")) {
    return 79n;
  } else if (al_equal(sname, "fstat")) {
    return 80n;
  } else if (al_equal(sname, "fsync")) {
    return 82n;
  } else if (al_equal(sname, "fdatasync")) {
    return 83n;
  } else if (al_equal(sname, "io_uring_setup")) {
    return 425n;
  } else if (al_equal(sname, "io_uring_enter")) {
    return 426n;
  } else if (al_equal(sname, "exit")) {
    return 93n;
  } else if (al_equal(sname, "exit_group")) {
    return 94n;
  } else if (al_equal(sname, "futex")) {
    return 98n;
  } else if (al_equal(sname, "nanosleep")) {
    return 101n;
  } else if (al_equal(sname, "clock_gettime")) {
    return 113n;
  } else if (al_equal(sname, "sched_yield")) {
    return 124n;
  } else if (al_equal(sname, "kill")) {
    return 129n;
  } else if (al_equal(sname, "rt_sigaction")) {
    return 134n;
  } else if (al_equal(sname, "setpgid")) {
    return 154n;
  } else if (al_equal(sname, "waitid")) {
    return 95n;
  } else if (al_equal(sname, "getrlimit")) {
    return 163n;
  } else if (al_equal(sname, "umask")) {
    return 166n;
  } else if (al_equal(sname, "prctl")) {
    return 167n;
  } else if (al_equal(sname, "getpid")) {
    return 172n;
  } else if (al_equal(sname, "getppid")) {
    return 173n;
  } else if (al_equal(sname, "getuid")) {
    return 174n;
  } else if (al_equal(sname, "geteuid")) {
    return 175n;
  } else if (al_equal(sname, "getgid")) {
    return 176n;
  } else if (al_equal(sname, "getegid")) {
    return 177n;
  } else if (al_equal(sname, "gettid")) {
    return 178n;
  } else if (al_equal(sname, "socket")) {
    return 198n;
  } else if (al_equal(sname, "bind")) {
    return 200n;
  } else if (al_equal(sname, "listen")) {
    return 201n;
  } else if (al_equal(sname, "accept")) {
    return 202n;
  } else if (al_equal(sname, "connect")) {
    return 203n;
  } else if (al_equal(sname, "sendto")) {
    return 206n;
  } else if (al_equal(sname, "recvfrom")) {
    return 207n;
  } else if (al_equal(sname, "setsockopt")) {
    return 208n;
  } else if (al_equal(sname, "getsockopt")) {
    return 209n;
  } else if (al_equal(sname, "shutdown")) {
    return 210n;
  } else if (al_equal(sname, "brk")) {
    return 214n;
  } else if (al_equal(sname, "munmap")) {
    return 215n;
  } else if (al_equal(sname, "madvise")) {
    return 233n;
  } else if (al_equal(sname, "mlock")) {
    return 228n;
  } else if (al_equal(sname, "clone")) {
    return 220n;
  } else if (al_equal(sname, "execve")) {
    return 221n;
  } else if (al_equal(sname, "mmap")) {
    return 222n;
  } else if (al_equal(sname, "mprotect")) {
    return 226n;
  } else if (al_equal(sname, "accept4")) {
    return 242n;
  } else if (al_equal(sname, "wait4")) {
    return 260n;
  } else if (al_equal(sname, "prlimit64")) {
    return 261n;
  } else if (al_equal(sname, "renameat2")) {
    return 276n;
  } else if (al_equal(sname, "seccomp")) {
    return 277n;
  } else if (al_equal(sname, "getrandom")) {
    return 278n;
  } else if (al_equal(sname, "statx")) {
    return 291n;
  } else if (al_equal(sname, "close_range")) {
    return 436n;
  } else {
    return null;
  }
}

/** Test whether an AIR opcode name is one of the 10 integer comparison ops (`l.eq`..`l.uge`). */
export function xaBeA64CmpOpP(opstr: unknown): unknown {
  const n = al_len(opstr);
  if (((n < 4n) || (n > 5n) || (!(al_at(opstr, 0n) === 108n)))) {
    return null;
  } else {
    switch (al_at(opstr, 2n)) {
      case 101n:
      {
        return al_equal(opstr, "l.eq");
      }
      case 110n:
      {
        return al_equal(opstr, "l.ne");
      }
      case 108n:
      {
        return (al_equal(opstr, "l.lt") || al_equal(opstr, "l.le"));
      }
      case 103n:
      {
        return (al_equal(opstr, "l.gt") || al_equal(opstr, "l.ge"));
      }
      case 117n:
      {
        return (
          al_equal(opstr, "l.ult") ||
          (al_equal(opstr, "l.ule") || (al_equal(opstr, "l.ugt") || al_equal(opstr, "l.uge")))
        );
      }
      default:
      {
        return null;
      }
    }
  }
}

/** Map an AIR integer comparison opcode to its ARMv8 condition code (`eq/ne/lt/le/gt/ge/cc/ls/hi/cs`). */
export function xaBeA64CmpOpCc(opstr: unknown): unknown {
  if (al_equal(opstr, "l.eq")) {
    return "eq";
  } else if (al_equal(opstr, "l.ne")) {
    return "ne";
  } else if (al_equal(opstr, "l.lt")) {
    return "lt";
  } else if (al_equal(opstr, "l.le")) {
    return "le";
  } else if (al_equal(opstr, "l.gt")) {
    return "gt";
  } else if (al_equal(opstr, "l.ge")) {
    return "ge";
  } else if (al_equal(opstr, "l.ult")) {
    return "cc";
  } else if (al_equal(opstr, "l.ule")) {
    return "ls";
  } else if (al_equal(opstr, "l.ugt")) {
    return "hi";
  } else {
    return "cs";
  }
}

/** Emit 2-insn `movz/movn` + `csinc`/`csneg`/`csinv` for related 1-insn constant select arms (`c` vs `c+1`, `-c`, `~c`), or nil. */
// local
function xaBeA64TrySelectImmPair(dg: unknown, cc: unknown, tImm: unknown, fImm: unknown, st: unknown): unknown {
  if (((tImm === null) || (fImm === null) || (dg >= 29n) || (xaBeA64CcCode(cc) >= 14n))) {
    return null;
  } else {
    const tOk = (al_bool((tImm >= -65536n)) && al_bool((tImm <= 65535n)));
    const fOk = (al_bool((fImm >= -65536n)) && al_bool((fImm <= 65535n)));
    if ((al_truthy(tOk) && al_equal(fImm, (tImm + 1n)))) {
      const __th_1 = st;
      const __th_2 = xaBeA64EmitImm64(dg, tImm, __th_1);
      return xaBeA64Emit([sym("csinc"), dg, dg, dg, cc], __th_2);
    } else if ((al_truthy(fOk) && al_equal(tImm, (fImm + 1n)))) {
      const __th_1 = st;
      const __th_2 = xaBeA64EmitImm64(dg, fImm, __th_1);
      return xaBeA64Emit([sym("csinc"), dg, dg, dg, xaBeA64InvertCc(cc)], __th_2);
    } else if ((al_truthy(tOk) && al_equal(fImm, (0n - tImm)))) {
      const __th_1 = st;
      const __th_2 = xaBeA64EmitImm64(dg, tImm, __th_1);
      return xaBeA64Emit([sym("csneg"), dg, dg, dg, cc], __th_2);
    } else if ((al_truthy(tOk) && al_equal(fImm, (-1n - tImm)))) {
      const __th_1 = st;
      const __th_2 = xaBeA64EmitImm64(dg, tImm, __th_1);
      return xaBeA64Emit([sym("csinv"), dg, dg, dg, cc], __th_2);
    } else {
      return null;
    }
  }
}

/** Emit branchless conditional select (`cset`, `csinc`, `csinv`, `csneg`, or `csel`) into GPR `dg` after NZCV flags are set. */
export function xaBeA64EmitSelectCsel(dg: unknown, cc: unknown, kt: unknown, kf: unknown, opT: unknown, opF: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const tImm = (
    (al_eq(xaAirVOpTag(opT), sym("imm-i")) &&
      numberp(xaAirVOpArg1(opT)) &&
      (!f64p(xaAirVOpArg1(opT))))
      ? xaAirVOpArg1(opT)
      : null
  );
  const fImm = (
    (al_eq(xaAirVOpTag(opF), sym("imm-i")) &&
      numberp(xaAirVOpArg1(opF)) &&
      (!f64p(xaAirVOpArg1(opF))))
      ? xaAirVOpArg1(opF)
      : null
  );
  if (al_equal(opT, opF)) {
    return xaBeA64LoadOpGpr(opT, dg, locMap, vmap, fr, null, dataMap, st);
  } else if ((al_equal(tImm, 1n) && al_equal(fImm, 0n))) {
    return xaBeA64Emit([sym("cset"), dg, cc], st);
  } else if ((al_equal(tImm, 0n) && al_equal(fImm, 1n))) {
    return xaBeA64Emit([sym("cset"), dg, xaBeA64InvertCc(cc)], st);
  } else if ((al_equal(tImm, -1n) && al_equal(fImm, 0n))) {
    return xaBeA64Emit([sym("csinv"), dg, 31n, 31n, xaBeA64InvertCc(cc)], st);
  } else if ((al_equal(tImm, 0n) && al_equal(fImm, -1n))) {
    return xaBeA64Emit([sym("csinv"), dg, 31n, 31n, cc], st);
  } else if ((al_equal(tImm, 1n) && al_eq(head(kf), sym("gpr")))) {
    return xaBeA64Emit([sym("csinc"), dg, tail(kf), 31n, xaBeA64InvertCc(cc)], st);
  } else if ((al_equal(fImm, 1n) && al_eq(head(kt), sym("gpr")))) {
    return xaBeA64Emit([sym("csinc"), dg, tail(kt), 31n, cc], st);
  } else if ((al_equal(tImm, -1n) && al_eq(head(kf), sym("gpr")))) {
    return xaBeA64Emit([sym("csinv"), dg, tail(kf), 31n, xaBeA64InvertCc(cc)], st);
  } else if ((al_equal(fImm, -1n) && al_eq(head(kt), sym("gpr")))) {
    return xaBeA64Emit([sym("csinv"), dg, tail(kt), 31n, cc], st);
  } else {
    const ip = xaBeA64TrySelectImmPair(dg, cc, tImm, fImm, st);
    if ((!(ip === null))) {
      return ip;
    } else {
      const rt = (al_eq(head(kt), sym("gpr")) ? tail(kt) : (al_eq(head(kt), sym("zero")) ? 31n : 16n));
      const rf = (al_eq(head(kf), sym("gpr")) ? tail(kf) : (al_eq(head(kf), sym("zero")) ? 31n : 17n));
      const st2 = (
        al_eq(head(kf), sym("mem"))
          ? (() => {
            const sF = xaBeA64LoadOpGpr(opF, 17n, locMap, vmap, fr, null, dataMap, st);
            if ((rt === 16n)) {
              return xaBeA64LoadOpGpr(opT, 16n, locMap, vmap, fr, null, dataMap, sF);
            } else {
              return sF;
            }
          })()
          : (() => {
            const sT = ((rt === 16n) ? xaBeA64LoadOpGpr(opT, 16n, locMap, vmap, fr, null, dataMap, st) : st);
            if ((rf === 17n)) {
              return xaBeA64LoadOpGpr(opF, 17n, locMap, vmap, fr, null, dataMap, sT);
            } else {
              return sT;
            }
          })()
      );
      if ((rt === rf)) {
        if ((rt === 31n)) {
          return xaBeA64Emit([sym("movz"), dg, 0n, 0n], st2);
        } else if ((dg === rt)) {
          return st2;
        } else {
          return xaBeA64Emit([sym("mov-rr"), dg, rt], st2);
        }
      } else {
        return xaBeA64Emit([sym("csel"), dg, rt, rf, cc], st2);
      }
    }
  }
}

/** Emit branchless `fcsel-d` selecting between two f64 operands into FPR `dx` after NZCV flags are set (flag-preserving loads). */
export function xaBeA64EmitSelectFcsel(dx: unknown, cc: unknown, opT: unknown, opF: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  if (al_equal(opT, opF)) {
    return xaBeA64LoadOpFpr(opT, dx, locMap, vmap, fr, dataMap, st);
  } else {
    const tx = (
      al_eq(xaAirVOpTag(opT), sym("var"))
        ? xaBeA64OpFprId(xaBeA64VregLoc(xaAirVOpArg1(opT), locMap, vmap, fr))
        : -1n
    );
    const fx_2 = (
      al_eq(xaAirVOpTag(opF), sym("var"))
        ? xaBeA64OpFprId(xaBeA64VregLoc(xaAirVOpArg1(opF), locMap, vmap, fr))
        : -1n
    );
    const rt = ((tx >= 0n) ? tx : 30n);
    const rf = ((fx_2 >= 0n) ? fx_2 : 31n);
    const st1 = ((tx >= 0n) ? st : xaBeA64LoadOpFpr(opT, 30n, locMap, vmap, fr, dataMap, st));
    const st2 = ((fx_2 >= 0n) ? st1 : xaBeA64LoadOpFpr(opF, 31n, locMap, vmap, fr, dataMap, st1));
    if ((rt === rf)) {
      if ((dx === rt)) {
        return st2;
      } else {
        return xaBeA64Emit([sym("fmov-dd"), dx, rt], st2);
      }
    } else {
      return xaBeA64Emit([sym("fcsel-d"), dx, rt, rf, cc], st2);
    }
  }
}

/**
 * Main per-instruction lowering dispatcher
 * Classify a `l.select` arm (`gpr`, `zero` for XZR, `dmem`, `mem`, or `imm`) to choose branchless `csel` vs branch.
 */
export function xaBeA64SelArmKind(op: unknown, locMap: unknown, vmap: unknown, fr: unknown): unknown {
  if (al_eq(xaAirVOpTag(op), sym("var"))) {
    const xloc = xaBeA64VregLoc(xaAirVOpArg1(op), locMap, vmap, fr);
    if (al_eq(head(xloc), sym("gpr"))) {
      return cons(sym("gpr"), tail(xloc));
    } else if ((al_eq(head(xloc), sym("mem")) && al_truthy(xaBeA64OffDirectP(tail(xloc), 8n)))) {
      return cons(sym("dmem"), null);
    } else {
      return cons(sym("mem"), null);
    }
  } else if ((al_eq(xaAirVOpTag(op), sym("imm-i")) && al_equal(xaAirVOpArg1(op), 0n))) {
    return cons(sym("zero"), 31n);
  } else {
    return cons(sym("imm"), null);
  }
}

/**
 * Emit a load-all-before-store copy for constant `l.memcpy` <= 32B (using only x0..x3/x16/x17 already clobbered by
 * `l.memcpy` for cross-target overlap consistency), and unrolled 16B/8B/4B/2B/1B chunks for 33..64B.
 */
export function xaBeA64EmitMemcpyUnroll(off: unknown, rem: unknown, st: unknown): unknown {
  if ((rem <= 0n)) {
    return st;
  } else if ((rem === 1n)) {
    const __th_1 = st;
    const __th_2 = xaBeA64Emit([sym("ldr-b"), 16n, 1n, off], __th_1);
    return xaBeA64Emit([sym("str-b"), 16n, 0n, off], __th_2);
  } else if ((rem === 2n)) {
    const __th_1 = st;
    const __th_2 = xaBeA64Emit([sym("ldur-h"), 16n, 1n, off], __th_1);
    return xaBeA64Emit([sym("stur-h"), 16n, 0n, off], __th_2);
  } else if ((rem === 3n)) {
    const __th_1 = st;
    const __th_2 = xaBeA64Emit([sym("ldur-h"), 16n, 1n, off], __th_1);
    const __th_3 = xaBeA64Emit([sym("ldur-b"), 17n, 1n, al_wrap((off + 2n))], __th_2);
    const __th_4 = xaBeA64Emit([sym("stur-h"), 16n, 0n, off], __th_3);
    return xaBeA64Emit([sym("stur-b"), 17n, 0n, al_wrap((off + 2n))], __th_4);
  } else if ((rem === 4n)) {
    const __th_1 = st;
    const __th_2 = xaBeA64Emit([sym("ldur-w"), 16n, 1n, off], __th_1);
    return xaBeA64Emit([sym("stur-w"), 16n, 0n, off], __th_2);
  } else if ((rem <= 7n)) {
    const t4 = al_wrap((off + al_wrap((rem - 4n))));
    const __th_1 = st;
    const __th_2 = xaBeA64Emit([sym("ldur-w"), 16n, 1n, off], __th_1);
    const __th_3 = xaBeA64Emit([sym("ldur-w"), 17n, 1n, t4], __th_2);
    const __th_4 = xaBeA64Emit([sym("stur-w"), 16n, 0n, off], __th_3);
    return xaBeA64Emit([sym("stur-w"), 17n, 0n, t4], __th_4);
  } else if ((rem === 8n)) {
    const __th_1 = st;
    const __th_2 = xaBeA64Emit([sym("ldr-x"), 16n, 1n, off], __th_1);
    return xaBeA64Emit([sym("str-x"), 16n, 0n, off], __th_2);
  } else if ((rem <= 15n)) {
    const t8 = al_wrap((off + al_wrap((rem - 8n))));
    const __th_1 = st;
    const __th_2 = xaBeA64Emit([sym("ldur-x"), 16n, 1n, off], __th_1);
    const __th_3 = xaBeA64Emit([sym("ldur-x"), 17n, 1n, t8], __th_2);
    const __th_4 = xaBeA64Emit([sym("stur-x"), 16n, 0n, off], __th_3);
    return xaBeA64Emit([sym("stur-x"), 17n, 0n, t8], __th_4);
  } else if ((rem === 16n)) {
    const q = al_div(off, 8n);
    const __th_1 = st;
    const __th_2 = xaBeA64Emit([sym("ldp-off"), 16n, 17n, 1n, q], __th_1);
    return xaBeA64Emit([sym("stp-off"), 16n, 17n, 0n, q], __th_2);
  } else if ((rem <= 24n)) {
    const q = al_div(off, 8n);
    const t8 = al_wrap((off + al_wrap((rem - 8n))));
    const __th_1 = st;
    const __th_2 = xaBeA64Emit([sym("ldp-off"), 16n, 17n, 1n, q], __th_1);
    const __th_3 = xaBeA64Emit(((rem === 24n) ? [sym("ldr-x"), 2n, 1n, t8] : [sym("ldur-x"), 2n, 1n, t8]), __th_2);
    const __th_4 = xaBeA64Emit([sym("stp-off"), 16n, 17n, 0n, q], __th_3);
    return xaBeA64Emit(((rem === 24n) ? [sym("str-x"), 2n, 0n, t8] : [sym("stur-x"), 2n, 0n, t8]), __th_4);
  } else if ((rem === 32n)) {
    const q = al_div(off, 8n);
    const __th_1 = st;
    const __th_2 = xaBeA64Emit([sym("ldp-off"), 16n, 17n, 1n, q], __th_1);
    const __th_3 = xaBeA64Emit([sym("ldp-off"), 2n, 3n, 1n, al_wrap((q + 2n))], __th_2);
    const __th_4 = xaBeA64Emit([sym("stp-off"), 16n, 17n, 0n, q], __th_3);
    return xaBeA64Emit([sym("stp-off"), 2n, 3n, 0n, al_wrap((q + 2n))], __th_4);
  } else if ((rem <= 31n)) {
    const q = al_div(off, 8n);
    const t8 = al_wrap((off + al_wrap((rem - 8n))));
    const __th_1 = st;
    const __th_2 = xaBeA64Emit([sym("ldp-off"), 16n, 17n, 1n, q], __th_1);
    const __th_3 = xaBeA64Emit([sym("ldr-x"), 2n, 1n, al_wrap((off + 16n))], __th_2);
    const __th_4 = xaBeA64Emit([sym("ldur-x"), 3n, 1n, t8], __th_3);
    const __th_5 = xaBeA64Emit([sym("stp-off"), 16n, 17n, 0n, q], __th_4);
    const __th_6 = xaBeA64Emit([sym("str-x"), 2n, 0n, al_wrap((off + 16n))], __th_5);
    return xaBeA64Emit([sym("stur-x"), 3n, 0n, t8], __th_6);
  } else {
    const q = al_div(off, 8n);
    const __th_1 = st;
    const __th_2 = xaBeA64Emit([sym("ldp-off"), 16n, 17n, 1n, q], __th_1);
    const __th_3 = xaBeA64Emit([sym("stp-off"), 16n, 17n, 0n, q], __th_2);
    return xaBeA64EmitMemcpyUnroll(al_wrap((off + 16n)), al_wrap((rem - 16n)), __th_3);
  }
}

/** Fold an immediate integer truncation to Alien's canonical signed sub-64-bit / b1 representation. */
export function xaBeA64FoldTruncImm(v: unknown, wty: unknown): unknown {
  if (al_equal(wty, "i8")) {
    const b = (v & 255n);
    if ((b >= 128n)) {
      return al_wrap((b - 256n));
    } else {
      return b;
    }
  } else if (al_equal(wty, "i16")) {
    const h = (v & 65535n);
    if ((h >= 32768n)) {
      return al_wrap((h - 65536n));
    } else {
      return h;
    }
  } else if (al_equal(wty, "i32")) {
    const w = (v & 4294967295n);
    if ((w >= 2147483648n)) {
      return al_wrap((w - 4294967296n));
    } else {
      return w;
    }
  } else if (al_equal(wty, "b1")) {
    return (v & 1n);
  } else {
    return v;
  }
}

/** Main per-instruction AArch64 lowering dispatcher for callers without a pre-decoded opcode. */
export function xaBeA64LowerInst(ins: unknown, ipos: unknown, airFn: unknown, ctx: unknown, st: unknown): unknown {
  const opstr = xaBeA64OpStr(xaAirInstOp(ins));
  const c0 = ((al_len(opstr) > 0n) ? al_at(opstr, 0n) : 0n);
  return xaBeA64LowerInstOp(ins, ipos, airFn, ctx, st, opstr, c0);
}

/** Select the private pre-RA packed negative product, preserving the scalar operand and NaN order. */
// local
function xaBeA64LowerFmls(ins: unknown, ctx: unknown, st: unknown): unknown {
  const d = head(xaAirInstDsts(ins));
  const args = xaAirInstArgs(ins);
  const lm = al_at(ctx, 2n);
  const vm = al_at(ctx, 3n);
  const fr = al_at(ctx, 4n);
  const dst = xaBeA64VregLoc(xaAirVDstName(d), lm, vm, fr);
  return xaBeA64EmitVNeonFma(sym("v-fmls"), xaBeA64VArrOf(xaAirVDstType(d)), dst, head(args), nth(1n, args), nth(2n, args), lm, vm, fr, al_at(ctx, 1n), st);
}

/** Dispatch private packed subtraction separately from portable AIR-L operations. */
export function xaBeA64LowerInstOp(ins: unknown, ipos: unknown, airFn: unknown, ctx: unknown, st: unknown, opstr: unknown, c0: unknown): unknown {
  if (al_equal(opstr, "v.a64.fmls")) {
    return xaBeA64LowerFmls(ins, ctx, st);
  } else {
    return xaBeA64LowerInstPortable(ins, ipos, airFn, ctx, st, opstr, c0);
  }
}

/** Dispatch one portable AIR-L instruction on its pre-decoded opcode and leading byte. */
// local
function xaBeA64LowerInstPortable(ins: unknown, ipos: unknown, airFn: unknown, ctx: unknown, st: unknown, opstr: unknown, c0: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const dsts = xaAirInstDsts(ins);
  const fnLblMap = al_at(ctx, 0n);
  const dataMap = al_at(ctx, 1n);
  const locMap = al_at(ctx, 2n);
  const vmap = al_at(ctx, 3n);
  const fr = al_at(ctx, 4n);
  const raRes = al_at(ctx, 5n);
  const blkLblMap = al_at(ctx, 6n);
  const bmap = al_at(ctx, 7n);
  const valtbl = xaAirFnValtbl(airFn);
  const hasD0 = pairp(dsts);
  const d0 = (al_truthy(hasD0) ? head(dsts) : null);
  const d0Ty = (al_truthy(hasD0) ? xaAirVDstType(d0) : "val");
  const d0Xloc = (al_truthy(hasD0) ? xaBeA64VregLoc(xaAirVDstName(d0), locMap, vmap, fr) : null);
  if ((c0 === 108n)) {
    return xaBeA64LowerInstOpLow(ins, ipos, ctx, st, opstr, args, dsts, dataMap, locMap, vmap, fr, valtbl, d0, d0Ty, d0Xloc);
  } else if ((c0 === 99n)) {
    return xaBeA64LowerInstOpC(ins, ctx, st, opstr, args, dsts, valtbl);
  } else if ((c0 === 104n)) {
    if (al_equal(opstr, "h.const")) {
      return xaBeA64StoreConstXloc(d0Xloc, head(args), true, dataMap, st);
    } else if (al_equal(opstr, "h.refine")) {
      return xaBeA64MoveOpToXloc(d0Xloc, head(args), locMap, vmap, fr, null, dataMap, st);
    } else if (al_equal(opstr, "h.mv.call")) {
      return xaBeA64EmitCallCloEx(dsts, args, locMap, vmap, fr, valtbl, dataMap, al_at(ctx, 8n), st);
    } else if (al_equal(opstr, "h.clo.new")) {
      return xaBeA64EmitCloNew(d0Xloc, args, fnLblMap, locMap, vmap, fr, dataMap, st);
    } else if (al_equal(opstr, "h.arena.enter")) {
      return xaBeA64Emit([sym("bl"), "rt_arena_enter"], st);
    } else if (al_equal(opstr, "h.arena.exit")) {
      return xaBeA64EmitArenaExit(dsts, args, ipos, raRes, locMap, vmap, fr, dataMap, st);
    } else if (al_equal(opstr, "h.catch.enter")) {
      return xaBeA64EmitCatchEnter(args, blkLblMap, bmap, st);
    } else if (al_equal(opstr, "h.catch.exit")) {
      const __th_1 = st;
      const __th_2 = xaBeA64Emit([sym("ldr-x"), 16n, 28n, 208n], __th_1);
      const __th_3 = xaBeA64Emit([sym("ldr-x"), 16n, 16n, 0n], __th_2);
      return xaBeA64Emit([sym("str-x"), 16n, 28n, 208n], __th_3);
    } else {
      throw new Error(("Unsupported AIR-L instruction in xa_be_a64: " + opstr));
    }
  } else if ((c0 === 118n)) {
    if ((!(al_truthy(xaBeA64VChkInst(opstr, args, d0Ty, valtbl))))) {
      return st;
    } else if (al_equal(opstr, "v.load")) {
      const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
      const rem = (al_truthy(hasTy) ? tail(args) : args);
      return xaBeA64EmitVLoad(d0Xloc, d0Ty, rem, locMap, vmap, fr, dataMap, st);
    } else if (al_equal(opstr, "v.store")) {
      const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
      const rem = (al_truthy(hasTy) ? tail(args) : args);
      const vty = (al_truthy(hasTy) ? xaAirVOpArg1(head(args)) : xaAirVOpType(nth(2n, rem), valtbl));
      return xaBeA64EmitVStore(vty, rem, locMap, vmap, fr, dataMap, st);
    } else if ((al_equal(opstr, "v.add") ||
      al_equal(opstr, "v.sub") ||
      al_equal(opstr, "v.mul") ||
      al_equal(opstr, "v.min") ||
      al_equal(opstr, "v.max") ||
      al_equal(opstr, "v.cmpeq") ||
      al_equal(opstr, "v.cmpgt") ||
      al_equal(opstr, "v.or") ||
      al_equal(opstr, "v.and") ||
      al_equal(opstr, "v.xor") ||
      al_equal(opstr, "v.div"))) {
      const opA = nth(0n, args);
      const opB = nth(1n, args);
      const vty = xaAirVOpType(opA, valtbl);
      const mn = xaBeA64VNeonMn(opstr, nth(0n, xaBeA64VecInfo(vty)));
      if ((!(mn === null))) {
        return xaBeA64EmitVNeonBin(mn, xaBeA64VOpArr(opstr, vty), d0Xloc, opA, opB, locMap, vmap, fr, dataMap, st);
      } else if ((al_equal(opstr, "v.min") || al_equal(opstr, "v.max"))) {
        return xaBeA64EmitVNeonMinmax(al_equal(opstr, "v.min"), vty, d0Xloc, opA, opB, locMap, vmap, fr, dataMap, st);
      } else {
        return xaBeA64EmitVLaneOp(opstr, d0Xloc, vty, opA, opB, null, locMap, vmap, fr, dataMap, st);
      }
    } else if (al_equal(opstr, "v.sqrt")) {
      return xaBeA64EmitVNeonUn(sym("v-fsqrt"), xaBeA64VArrOf(d0Ty), d0Xloc, head(args), locMap, vmap, fr, dataMap, st);
    } else if (al_equal(opstr, "v.sdot")) {
      return xaBeA64EmitVsdot(d0Xloc, args, valtbl, locMap, vmap, fr, dataMap, st);
    } else if (al_equal(opstr, "v.f16.widen")) {
      return xaBeA64EmitVf16Widen(d0Xloc, args, locMap, vmap, fr, dataMap, st);
    } else if (al_equal(opstr, "v.f16.narrow")) {
      return xaBeA64EmitVf16Narrow(d0Xloc, args, locMap, vmap, fr, dataMap, st);
    } else if (al_equal(opstr, "v.fma")) {
      const opA = nth(0n, args);
      const opB = nth(1n, args);
      const opC = nth(2n, args);
      const vty = xaAirVOpType(opA, valtbl);
      const mn = xaBeA64VNeonMn(opstr, nth(0n, xaBeA64VecInfo(vty)));
      if ((mn === null)) {
        return xaBeA64EmitVLaneOp(opstr, d0Xloc, vty, opA, opB, opC, locMap, vmap, fr, dataMap, st);
      } else {
        return xaBeA64EmitVNeonFma(mn, xaBeA64VArrOf(vty), d0Xloc, opA, opB, opC, locMap, vmap, fr, dataMap, st);
      }
    } else if (al_equal(opstr, "v.movemask")) {
      const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
      const srcOp = (al_truthy(hasTy) ? nth(1n, args) : head(args));
      return xaBeA64EmitVMovemask(d0Xloc, srcOp, valtbl, locMap, vmap, fr, dataMap, st);
    } else if ((al_equal(opstr, "v.pack") || al_equal(opstr, "v.packh"))) {
      const rem = ((pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type"))) ? tail(args) : args);
      return xaBeA64EmitVPack(d0Xloc, nth(0n, rem), nth(1n, rem), al_equal(opstr, "v.packh"), valtbl, locMap, vmap, fr, dataMap, st);
    } else if (al_equal(opstr, "v.broadcast")) {
      const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
      const srcOp = (al_truthy(hasTy) ? nth(1n, args) : head(args));
      return xaBeA64EmitVBroadcast(d0Xloc, d0Ty, srcOp, locMap, vmap, fr, dataMap, st);
    } else if (al_equal(opstr, "v.reduce")) {
      const r = xaBeA64EmitVNeonReduce(d0Xloc, args, valtbl, locMap, vmap, fr, dataMap, st);
      if ((r === null)) {
        return xaBeA64EmitVReduce(d0Xloc, args, valtbl, locMap, vmap, fr, dataMap, st);
      } else {
        return r;
      }
    } else if (al_equal(opstr, "v.widen")) {
      const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
      const srcOp = (al_truthy(hasTy) ? nth(1n, args) : head(args));
      return xaBeA64EmitVWiden(d0Xloc, d0Ty, srcOp, locMap, vmap, fr, dataMap, st);
    } else if (al_equal(opstr, "v.extract")) {
      const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
      const rem = (al_truthy(hasTy) ? tail(args) : args);
      return xaBeA64EmitVExtract(d0Xloc, d0Ty, nth(0n, rem), xaAirVOpArg1(nth(1n, rem)), valtbl, locMap, vmap, fr, dataMap, st);
    } else if (al_equal(opstr, "v.zeroupper")) {
      return st;
    } else {
      throw new Error(("Unsupported AIR-L instruction in xa_be_a64: " + opstr));
    }
  } else {
    throw new Error(("Unsupported AIR-L instruction in xa_be_a64: " + opstr));
  }
}

/** Lower the `l.*` low-level AIR-L opcodes, dispatching on the opcode's third byte (groups chain through `-g2`..`-g6`). */
// local
function xaBeA64LowerInstOpLow(ins: unknown, ipos: unknown, ctx: unknown, st: unknown, opstr: unknown, args: unknown, dsts: unknown, dataMap: unknown, locMap: unknown, vmap: unknown, fr: unknown, valtbl: unknown, d0: unknown, d0Ty: unknown, d0Xloc: unknown): unknown {
  switch (((al_len(opstr) > 2n) ? al_at(opstr, 2n) : 0n)) {
    case 108n:
    {
      if (al_equal(opstr, "l.load")) {
        return xaBeA64EmitLoad(d0Xloc, args, d0Ty, null, locMap, vmap, fr, dataMap, st);
      } else if ((al_equal(opstr, "l.load.imm") ||
        al_equal(opstr, "l.load.vol") ||
        al_equal(opstr, "l.load.acq") ||
        al_equal(opstr, "l.load.sc"))) {
        return xaBeA64EmitLoad(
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
      } else if (al_equal(opstr, "l.loadx")) {
        return xaBeA64EmitLoadx(d0Xloc, args, d0Ty, locMap, vmap, fr, dataMap, st);
      } else if (al_equal(opstr, "l.lt")) {
        return xaBeA64EmitCmpB1("lt", d0Xloc, nth(0n, args), nth(1n, args), locMap, vmap, fr, dataMap, st);
      } else if (al_equal(opstr, "l.le")) {
        return xaBeA64EmitCmpB1("le", d0Xloc, nth(0n, args), nth(1n, args), locMap, vmap, fr, dataMap, st);
      } else {
        throw new Error(("Unsupported AIR-L instruction in xa_be_a64: " + opstr));
      }
    }
    case 115n:
    {
      if ((al_equal(opstr, "l.store") || al_equal(opstr, "l.store.vol"))) {
        return xaBeA64EmitStore(args, null, locMap, vmap, fr, dataMap, st);
      } else if (al_equal(opstr, "l.sub")) {
        return xaBeA64EmitAluGpr(
          sym("sub-r"),
          sym("sub"),
          d0Xloc,
          nth(0n, args),
          nth(1n, args),
          d0Ty,
          locMap,
          vmap,
          fr,
          dataMap,
          st
        );
      } else if ((al_equal(opstr, "l.store.rel") || al_equal(opstr, "l.store.sc"))) {
        return xaBeA64EmitStore(args, true, locMap, vmap, fr, dataMap, st);
      } else if (al_equal(opstr, "l.storex")) {
        return xaBeA64EmitStorex(args, valtbl, locMap, vmap, fr, dataMap, st);
      } else if (al_equal(opstr, "l.store.wb")) {
        return xaBeA64EmitStoreWb(args, locMap, vmap, fr, dataMap, st);
      } else if (al_equal(opstr, "l.shl")) {
        return xaBeA64EmitShift(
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
        return xaBeA64EmitShift(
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
        return xaBeA64EmitShift(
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
      } else if ((al_equal(opstr, "l.sdiv") || al_equal(opstr, "l.srem"))) {
        return xaBeA64LeafTagDiv(
          dataMap,
          d0,
          nth(0n, args),
          nth(1n, args),
          locMap,
          vmap,
          fr,
          st,
          xaBeA64EmitDivrem(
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
      } else if (al_equal(opstr, "l.sext")) {
        const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
        const srcOp = (al_truthy(hasTy) ? nth(1n, args) : head(args));
        const sty = al_str(xaAirVOpType(srcOp, valtbl));
        const rD = ((xaBeA64OpGprId(d0Xloc) >= 0n) ? xaBeA64OpGprId(d0Xloc) : 16n);
        const __th_1 = st;
        const __th_2 = xaBeA64LoadOpGpr(srcOp, rD, locMap, vmap, fr, null, dataMap, __th_1);
        const __th_3 = xaBeA64WrapRegWidth(rD, sty, true, __th_2);
        return xaBeA64StoreGpr(d0Xloc, rD, __th_3);
      } else if ((al_equal(opstr, "l.sub.ovf") || al_equal(opstr, "l.sub.c"))) {
        const d1Xloc = xaBeA64VregLoc(xaAirVDstName(nth(1n, dsts)), locMap, vmap, fr);
        return tail(xaBeA64EmitAluOvfCore(
          (al_equal(opstr, "l.sub.ovf") ? sym("sub-ovf") : sym("sub-c")),
          d0Xloc,
          d1Xloc,
          true,
          nth(0n, args),
          nth(1n, args),
          locMap,
          vmap,
          fr,
          dataMap,
          st
        ));
      } else if (al_equal(opstr, "l.select")) {
        const opC = nth(0n, args);
        const opT = nth(1n, args);
        const opF = nth(2n, args);
        const dg = xaBeA64OpGprId(d0Xloc);
        const dx = xaBeA64OpFprId(d0Xloc);
        const gprOk = al_bool((!al_truthy(xaBeA64RepFpSimdP(xaAirRaNormRep(d0Ty)))));
        const kt = (al_truthy(gprOk) ? xaBeA64SelArmKind(opT, locMap, vmap, fr) : null);
        const kf = (al_truthy(gprOk) ? xaBeA64SelArmKind(opF, locMap, vmap, fr) : null);
        if (al_equal(opT, opF)) {
          return xaBeA64MoveOpToXloc(d0Xloc, opT, locMap, vmap, fr, null, dataMap, st);
        } else if ((al_truthy(gprOk) && (!(al_eq(head(kt), sym("mem")) && al_eq(head(kf), sym("mem")))))) {
          const cg = (
            al_eq(xaAirVOpTag(opC), sym("var"))
              ? xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opC), locMap, vmap, fr))
              : -1n
          );
          const st1 = (
            (cg >= 0n)
              ? xaBeA64Emit([sym("cmp-i"), cg, 0n], st)
              : (() => {
                const __th_1 = st;
                const __th_2 = xaBeA64LoadOpGpr(opC, 16n, locMap, vmap, fr, null, dataMap, __th_1);
                return xaBeA64Emit([sym("cmp-i"), 16n, 0n], __th_2);
              })()
          );
          const rD = ((dg >= 0n) ? dg : 16n);
          const st2 = xaBeA64EmitSelectCsel(rD, "ne", kt, kf, opT, opF, locMap, vmap, fr, dataMap, st1);
          if ((dg >= 0n)) {
            return st2;
          } else {
            return xaBeA64StoreGpr(d0Xloc, 16n, st2);
          }
        } else if (((dx >= 0n) && al_equal(al_str(d0Ty), "f64"))) {
          const cg = (
            al_eq(xaAirVOpTag(opC), sym("var"))
              ? xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opC), locMap, vmap, fr))
              : -1n
          );
          const st1 = (
            (cg >= 0n)
              ? xaBeA64Emit([sym("cmp-i"), cg, 0n], st)
              : (() => {
                const __th_1 = st;
                const __th_2 = xaBeA64LoadOpGpr(opC, 16n, locMap, vmap, fr, null, dataMap, __th_1);
                return xaBeA64Emit([sym("cmp-i"), 16n, 0n], __th_2);
              })()
          );
          return xaBeA64EmitSelectFcsel(dx, "ne", opT, opF, locMap, vmap, fr, dataMap, st1);
        } else {
          const lfR = xaBeA64NewLbl(".Lself_", st);
          const lf = head(lfR);
          const ldnR = xaBeA64NewLbl(".Lseldn_", tail(lfR));
          const ldn = head(ldnR);
          const __th_1 = tail(ldnR);
          const __th_2 = xaBeA64LoadOpGpr(opC, 16n, locMap, vmap, fr, null, dataMap, __th_1);
          const __th_3 = xaBeA64Emit([sym("cbz"), 16n, lf], __th_2);
          const __th_4 = xaBeA64MoveOpToXloc(d0Xloc, opT, locMap, vmap, fr, null, dataMap, __th_3);
          const __th_5 = xaBeA64Emit([sym("b"), ldn], __th_4);
          const __th_6 = xaBeA64Emit([sym("lbl"), lf], __th_5);
          const __th_7 = xaBeA64MoveOpToXloc(d0Xloc, opF, locMap, vmap, fr, null, dataMap, __th_6);
          return xaBeA64Emit([sym("lbl"), ldn], __th_7);
        }
      } else if (al_equal(opstr, "l.sym.addr")) {
        const lbl = al_str(xaAirVOpArg1(nth(0n, args)));
        const dg = xaBeA64OpGprId(d0Xloc);
        const rD = ((dg >= 0n) ? dg : 16n);
        const __th_1 = st;
        const __th_2 = xaBeA64Emit([sym("adr-lbl"), rD, lbl], __th_1);
        return xaBeA64StoreGpr(d0Xloc, rD, __th_2);
      } else if (al_equal(opstr, "l.sys")) {
        const cmodC = ((al_len(ctx) > 13n) ? al_at(ctx, 13n) : null);
        const td = ((cmodC === null) ? null : xaCmodTargetDesc(cmodC));
        if (((!(td === null)) && al_truthy(xaTgtAppleP(td)))) {
          throw new Error("Apple targets forbid raw Linux l.sys/svc instruction");
        } else {
          const sysRegs = ["x8", "x0", "x1", "x2", "x3", "x4", "x5"];
          const a0 = head(args);
          const sysArgs = (
            al_eq(xaAirVOpTag(a0), sym("imm-sym"))
              ? (() => {
                const sname = stringDowncase(xaAirVOpArg1(a0));
                const snum = xaBeA64SysNum(sname);
                if ((snum === null)) {
                  throw new Error(("Unknown Linux AArch64 syscall name in l.sys: " + sname));
                } else {
                  return cons([sym("imm-i"), snum], tail(args));
                }
              })()
              : args
          );
          const sp = xaBeA64MvRegPairsTyped(sysArgs, sysRegs, null, locMap, vmap, null, null);
          const movs = ((head(sp) === null) ? null : xaAirRaResolveParcopy(head(sp), "x16"));
          const __th_1 = (
            (pairp(movs) && al_eq(head(movs), sym("err")))
              ? (() => { throw new Error(("A64 syscall parcopy error: " + nth(1n, movs))); })()
              : xaBeA64EmitParcopyMovs(movs, fr, st)
          );
          const __th_2 = xaBeA64LoadImmTypedArgs(tail(sp), locMap, vmap, fr, dataMap, __th_1);
          const __th_3 = xaBeA64Emit([sym("svc"), 0n], __th_2);
          return xaBeA64StoreGpr(d0Xloc, 0n, __th_3);
        }
      } else if (al_equal(opstr, "l.spin-hint")) {
        return xaBeA64Emit([sym("yield")], st);
      } else {
        throw new Error(("Unsupported AIR-L instruction in xa_be_a64: " + opstr));
      }
    }
    default:
    {
      return xaBeA64LowerInstOpG2(ins, ipos, ctx, st, opstr, args, dsts, dataMap, locMap, vmap, fr, valtbl, d0, d0Ty, d0Xloc);
    }
  }
}

/**
 * Dispatch group 2 of `xa-be-a64-lower-inst-op-low` covering the `97` through `112` arms, split out to
 * respect the function size cap; unmatched keys fall through to `xa-be-a64-lower-inst-op-g3`.
 */
// local
function xaBeA64LowerInstOpG2(ins: unknown, ipos: unknown, ctx: unknown, st: unknown, opstr: unknown, args: unknown, dsts: unknown, dataMap: unknown, locMap: unknown, vmap: unknown, fr: unknown, valtbl: unknown, d0: unknown, d0Ty: unknown, d0Xloc: unknown): unknown {
  switch (((al_len(opstr) > 2n) ? al_at(opstr, 2n) : 0n)) {
    case 97n:
    {
      if (al_equal(opstr, "l.add")) {
        return xaBeA64EmitAluGpr(
          sym("add-r"),
          sym("add"),
          d0Xloc,
          nth(0n, args),
          nth(1n, args),
          d0Ty,
          locMap,
          vmap,
          fr,
          dataMap,
          st
        );
      } else if (al_equal(opstr, "l.and")) {
        return xaBeA64EmitAluGpr(
          sym("and-r"),
          sym("and"),
          d0Xloc,
          nth(0n, args),
          nth(1n, args),
          d0Ty,
          locMap,
          vmap,
          fr,
          dataMap,
          st
        );
      } else if (al_equal(opstr, "l.alloc")) {
        return xaBeA64EmitAlloc(
          d0Xloc,
          args,
          xaAirInstAttrs(ins),
          null,
          valtbl,
          locMap,
          vmap,
          fr,
          dataMap,
          xaBeA64CspSaves(ctx, ipos),
          st
        );
      } else if (al_equal(opstr, "l.alloc.fill")) {
        return xaBeA64EmitAlloc(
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
      } else if (al_equal(opstr, "l.addr")) {
        const rD = ((xaBeA64OpGprId(d0Xloc) >= 0n) ? xaBeA64OpGprId(d0Xloc) : 16n);
        const __th_1 = st;
        const __th_2 = xaBeA64LoadOpGpr(nth(0n, args), rD, locMap, vmap, fr, null, dataMap, __th_1);
        const __th_3 = xaBeA64EmitBitm(sym("and-bm"), sym("and-r"), rD, rD, -8n, 17n, __th_2);
        return xaBeA64StoreGpr(d0Xloc, rD, __th_3);
      } else if (al_equal(opstr, "l.alloca")) {
        const dname = al_str(xaAirVDstName(d0));
        const aoff = (xaBeA64FrAllocaMap(fr).get(dname) ?? null);
        if ((aoff === null)) {
          throw new Error(("Missing A64 alloca frame slot for: " + dname));
        } else {
          const effOff = (xaBeA64FrAllocaBase(fr) + aoff);
          const dg = xaBeA64OpGprId(d0Xloc);
          const rD = ((dg >= 0n) ? dg : 16n);
          const st1 = xaBeA64EmitAddOff(rD, 29n, effOff, 17n, st);
          return xaBeA64StoreGpr(d0Xloc, rD, st1);
        }
      } else if ((al_equal(opstr, "l.add.ovf") || al_equal(opstr, "l.add.c"))) {
        const d1Xloc = xaBeA64VregLoc(xaAirVDstName(nth(1n, dsts)), locMap, vmap, fr);
        return tail(xaBeA64EmitAluOvfCore(
          (al_equal(opstr, "l.add.ovf") ? sym("add-ovf") : sym("add-c")),
          d0Xloc,
          d1Xloc,
          true,
          nth(0n, args),
          nth(1n, args),
          locMap,
          vmap,
          fr,
          dataMap,
          st
        ));
      } else {
        throw new Error(("Unsupported AIR-L instruction in xa_be_a64: " + opstr));
      }
    }
    case 101n:
    {
      if (al_equal(opstr, "l.eq")) {
        return xaBeA64EmitCmpB1("eq", d0Xloc, nth(0n, args), nth(1n, args), locMap, vmap, fr, dataMap, st);
      } else {
        throw new Error(("Unsupported AIR-L instruction in xa_be_a64: " + opstr));
      }
    }
    case 110n:
    {
      if (al_equal(opstr, "l.ne")) {
        return xaBeA64EmitCmpB1("ne", d0Xloc, nth(0n, args), nth(1n, args), locMap, vmap, fr, dataMap, st);
      } else if (al_equal(opstr, "l.not")) {
        const rD = ((xaBeA64OpGprId(d0Xloc) >= 0n) ? xaBeA64OpGprId(d0Xloc) : 16n);
        const __th_1 = st;
        const __th_2 = xaBeA64LoadOpGpr(head(args), rD, locMap, vmap, fr, null, dataMap, __th_1);
        const __th_3 = xaBeA64Emit([sym("mvn-r"), rD, rD], __th_2);
        const __th_4 = xaBeA64WrapRegWidth(rD, al_str(d0Ty), true, __th_3);
        return xaBeA64StoreGpr(d0Xloc, rD, __th_4);
      } else if (al_equal(opstr, "l.neg")) {
        const rD = ((xaBeA64OpGprId(d0Xloc) >= 0n) ? xaBeA64OpGprId(d0Xloc) : 16n);
        const __th_1 = st;
        const __th_2 = xaBeA64LoadOpGpr(head(args), rD, locMap, vmap, fr, null, dataMap, __th_1);
        const __th_3 = xaBeA64Emit([sym("neg-r"), rD, rD], __th_2);
        const __th_4 = xaBeA64WrapRegWidth(rD, al_str(d0Ty), true, __th_3);
        return xaBeA64StoreGpr(d0Xloc, rD, __th_4);
      } else {
        throw new Error(("Unsupported AIR-L instruction in xa_be_a64: " + opstr));
      }
    }
    case 103n:
    {
      if (al_equal(opstr, "l.gt")) {
        return xaBeA64EmitCmpB1("gt", d0Xloc, nth(0n, args), nth(1n, args), locMap, vmap, fr, dataMap, st);
      } else if (al_equal(opstr, "l.ge")) {
        return xaBeA64EmitCmpB1("ge", d0Xloc, nth(0n, args), nth(1n, args), locMap, vmap, fr, dataMap, st);
      } else {
        throw new Error(("Unsupported AIR-L instruction in xa_be_a64: " + opstr));
      }
    }
    case 117n:
    {
      if (al_equal(opstr, "l.ult")) {
        return xaBeA64EmitCmpB1("cc", d0Xloc, nth(0n, args), nth(1n, args), locMap, vmap, fr, dataMap, st);
      } else if (al_equal(opstr, "l.ule")) {
        return xaBeA64EmitCmpB1("ls", d0Xloc, nth(0n, args), nth(1n, args), locMap, vmap, fr, dataMap, st);
      } else if (al_equal(opstr, "l.ugt")) {
        return xaBeA64EmitCmpB1("hi", d0Xloc, nth(0n, args), nth(1n, args), locMap, vmap, fr, dataMap, st);
      } else if (al_equal(opstr, "l.uge")) {
        return xaBeA64EmitCmpB1("cs", d0Xloc, nth(0n, args), nth(1n, args), locMap, vmap, fr, dataMap, st);
      } else if ((al_equal(opstr, "l.udiv") || al_equal(opstr, "l.urem"))) {
        return xaBeA64LeafTagDiv(
          dataMap,
          d0,
          nth(0n, args),
          nth(1n, args),
          locMap,
          vmap,
          fr,
          st,
          xaBeA64EmitDivrem(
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
        const opA = nth(0n, args);
        const opB = nth(1n, args);
        const dg = xaBeA64OpGprId(d0Xloc);
        const ag = (
          al_eq(xaAirVOpTag(opA), sym("var"))
            ? xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opA), locMap, vmap, fr))
            : -1n
        );
        const bg = (
          al_eq(xaAirVOpTag(opB), sym("var"))
            ? xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opB), locMap, vmap, fr))
            : -1n
        );
        const rD = ((dg >= 0n) ? dg : 16n);
        const ra = ((ag >= 0n) ? ag : 16n);
        const rb = ((bg >= 0n) ? bg : 17n);
        const st1 = ((ag >= 0n) ? st : xaBeA64LoadOpGpr(opA, 16n, locMap, vmap, fr, null, dataMap, st));
        const st2 = ((bg >= 0n) ? st1 : xaBeA64LoadOpGpr(opB, 17n, locMap, vmap, fr, null, dataMap, st1));
        const __th_1 = st2;
        const __th_2 = xaBeA64Emit([sym("umulh"), rD, ra, rb], __th_1);
        return xaBeA64StoreGpr(d0Xloc, rD, __th_2);
      } else {
        throw new Error(("Unsupported AIR-L instruction in xa_be_a64: " + opstr));
      }
    }
    case 118n:
    {
      if ((al_equal(opstr, "l.val.bits") || al_equal(opstr, "l.val.from.i64"))) {
        return xaBeA64MoveOpToXloc(d0Xloc, head(args), locMap, vmap, fr, null, dataMap, st);
      } else {
        throw new Error(("Unsupported AIR-L instruction in xa_be_a64: " + opstr));
      }
    }
    case 112n:
    {
      if (al_equal(opstr, "l.ptr.add")) {
        return xaBeA64EmitAluGpr(
          sym("add-r"),
          sym("add"),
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
        return xaBeA64MoveOpToXloc(d0Xloc, head(args), locMap, vmap, fr, null, dataMap, st);
      } else if (al_equal(opstr, "l.popcnt")) {
        const rD = ((xaBeA64OpGprId(d0Xloc) >= 0n) ? xaBeA64OpGprId(d0Xloc) : 16n);
        const dty = al_str(d0Ty);
        const s0 = xaBeA64LoadOpGpr(head(args), 16n, locMap, vmap, fr, null, dataMap, st);
        const s1 = (al_equal(dty, "i8") ? xaBeA64Emit([sym("and-bm"), 16n, 16n, 0n, 7n], s0) : (al_equal(dty, "i16") ? xaBeA64Emit([sym("and-bm"), 16n, 16n, 0n, 15n], s0) : (al_equal(dty, "i32") ? xaBeA64Emit([sym("and-bm"), 16n, 16n, 0n, 31n], s0) : s0)));
        const __th_1 = s1;
        const __th_2 = xaBeA64Emit([sym("fmov-dx"), 31n, 16n], __th_1);
        const __th_3 = xaBeA64Emit([sym("cnt-8b"), 31n, 31n], __th_2);
        const __th_4 = xaBeA64Emit([sym("addv-8b"), 31n, 31n], __th_3);
        const __th_5 = xaBeA64Emit([sym("fmov-xd"), rD, 31n], __th_4);
        return xaBeA64StoreGpr(d0Xloc, rD, __th_5);
      } else {
        throw new Error(("Unsupported AIR-L instruction in xa_be_a64: " + opstr));
      }
    }
    default:
    {
      return xaBeA64LowerInstOpG3(ins, st, opstr, args, dsts, dataMap, locMap, vmap, fr, valtbl, d0Ty, d0Xloc);
    }
  }
}

/**
 * Dispatch group 3 of `xa-be-a64-lower-inst-op-low` covering the `116` through `104` arms, split out to
 * respect the function size cap; unmatched keys fall through to `xa-be-a64-lower-inst-op-g4`.
 */
// local
function xaBeA64LowerInstOpG3(ins: unknown, st: unknown, opstr: unknown, args: unknown, dsts: unknown, dataMap: unknown, locMap: unknown, vmap: unknown, fr: unknown, valtbl: unknown, d0Ty: unknown, d0Xloc: unknown): unknown {
  switch (((al_len(opstr) > 2n) ? al_at(opstr, 2n) : 0n)) {
    case 116n:
    {
      if (al_equal(opstr, "l.tag")) {
        const tg = xaAirVOpArg1(nth(1n, args));
        const rD = ((xaBeA64OpGprId(d0Xloc) >= 0n) ? xaBeA64OpGprId(d0Xloc) : 16n);
        const __th_1 = st;
        const __th_2 = xaBeA64LoadOpGpr(nth(0n, args), rD, locMap, vmap, fr, null, dataMap, __th_1);
        const __th_3 = xaBeA64EmitAddOff(rD, rD, tg, 17n, __th_2);
        return xaBeA64StoreGpr(d0Xloc, rD, __th_3);
      } else if (al_equal(opstr, "l.trunc")) {
        const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
        const srcOp = (al_truthy(hasTy) ? nth(1n, args) : head(args));
        const wty = al_str(d0Ty);
        if ((al_eq(xaAirVOpTag(srcOp), sym("imm-i")) &&
          numberp(xaAirVOpArg1(srcOp)) &&
          (!f64p(xaAirVOpArg1(srcOp))) &&
          al_truthy(xaBeA64FixnumFits(xaAirVOpArg1(srcOp))))) {
          return xaBeA64StoreConstXloc(
            d0Xloc,
            [sym("imm-i"), xaBeA64FoldTruncImm(xaAirVOpArg1(srcOp), wty)],
            null,
            dataMap,
            st
          );
        } else {
          const rD = ((xaBeA64OpGprId(d0Xloc) >= 0n) ? xaBeA64OpGprId(d0Xloc) : 16n);
          const __th_1 = st;
          const __th_2 = xaBeA64LoadOpGpr(srcOp, rD, locMap, vmap, fr, null, dataMap, __th_1);
          const __th_3 = xaBeA64WrapRegWidth(rD, wty, true, __th_2);
          return xaBeA64StoreGpr(d0Xloc, rD, __th_3);
        }
      } else if (al_equal(opstr, "l.tc.load")) {
        const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
        const rem = (al_truthy(hasTy) ? tail(args) : args);
        const sname = xaAirVTcSlotName(head(rem));
        const sinfo = xaAirTcSlotInfo(sname);
        const off = nth(0n, sinfo);
        const hasIdx = al_bool((xaListLen(rem) >= 2n));
        const opIdx = (al_truthy(hasIdx) ? nth(1n, rem) : null);
        const idxImm = (al_truthy(hasIdx) ? al_eq(xaAirVOpTag(opIdx), sym("imm-i")) : null);
        const effOff = (al_truthy(idxImm) ? (off + (8n * xaAirVOpArg1(opIdx))) : off);
        const mty = (al_truthy(xaAirVFloatTypeP(d0Ty)) ? "f64" : "i64");
        if (((!al_truthy(hasIdx)) || al_truthy(idxImm))) {
          return xaBeA64LoadFromMem(d0Xloc, mty, 28n, effOff, fr, st);
        } else {
          const __th_1 = st;
          const __th_2 = xaBeA64LoadOpGpr(opIdx, 16n, locMap, vmap, fr, null, dataMap, __th_1);
          const __th_3 = xaBeA64Emit([sym("add-r-lsl"), 16n, 28n, 16n, 3n], __th_2);
          return xaBeA64LoadFromMem(d0Xloc, mty, 16n, off, fr, __th_3);
        }
      } else if (al_equal(opstr, "l.tc.store")) {
        const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
        const rem = (al_truthy(hasTy) ? tail(args) : args);
        const sname = xaAirVTcSlotName(head(rem));
        const sinfo = xaAirTcSlotInfo(sname);
        const off = nth(0n, sinfo);
        const nrem = xaListLen(rem);
        const mty = (al_truthy(hasTy) ? al_str(xaAirVOpArg1(head(args))) : "i64");
        if ((nrem === 2n)) {
          return xaBeA64StoreToMem(mty, 28n, off, nth(1n, rem), null, locMap, vmap, fr, dataMap, st);
        } else {
          const opIdx = nth(1n, rem);
          const opV = nth(2n, rem);
          if (al_eq(xaAirVOpTag(opIdx), sym("imm-i"))) {
            return xaBeA64StoreToMem(
              mty,
              28n,
              (off + (8n * xaAirVOpArg1(opIdx))),
              opV,
              null,
              locMap,
              vmap,
              fr,
              dataMap,
              st
            );
          } else {
            const __th_1 = st;
            const __th_2 = xaBeA64LoadOpGpr(opIdx, 16n, locMap, vmap, fr, null, dataMap, __th_1);
            const __th_3 = xaBeA64Emit([sym("add-r-lsl"), 16n, 28n, 16n, 3n], __th_2);
            return xaBeA64StoreToMem(mty, 16n, off, opV, null, locMap, vmap, fr, dataMap, __th_3);
          }
        }
      } else {
        throw new Error(("Unsupported AIR-L instruction in xa_be_a64: " + opstr));
      }
    }
    case 105n:
    {
      if (al_equal(opstr, "l.i64.to.ptr")) {
        return xaBeA64MoveOpToXloc(d0Xloc, head(args), locMap, vmap, fr, null, dataMap, st);
      } else if (al_equal(opstr, "l.isa")) {
        return xaBeA64LowerIsa(ins, dsts, args, locMap, vmap, fr, dataMap, st);
      } else if (al_equal(opstr, "l.icache.flush")) {
        const ldcR = xaBeA64NewLbl(".La_icdc_", st);
        const ldc = head(ldcR);
        const ldcdR = xaBeA64NewLbl(".La_icdcd_", tail(ldcR));
        const ldcd = head(ldcdR);
        const licR = xaBeA64NewLbl(".La_icic_", tail(ldcdR));
        const lic = head(licR);
        const licdR = xaBeA64NewLbl(".La_icicd_", tail(licR));
        const licd = head(licdR);
        const ldnR = xaBeA64NewLbl(".La_icdn_", tail(licdR));
        const ldn = head(ldnR);
        const __th_1 = tail(ldnR);
        const __th_2 = xaBeA64Emit([sym("stp-pre"), 9n, 10n, 31n, -4n], __th_1);
        const __th_3 = xaBeA64Emit([sym("stp-off"), 11n, 12n, 31n, 2n], __th_2);
        const __th_4 = xaBeA64LoadOpGpr(nth(0n, args), 16n, locMap, vmap, fr, null, dataMap, __th_3);
        const __th_5 = xaBeA64LoadOpGpr(nth(1n, args), 10n, locMap, vmap, fr, null, dataMap, __th_4);
        const __th_6 = xaBeA64Emit([sym("mov-rr"), 9n, 16n], __th_5);
        const __th_7 = xaBeA64Emit([sym("cmp-i"), 10n, 0n], __th_6);
        const __th_8 = xaBeA64Emit([sym("bcond"), "le", ldn], __th_7);
        const __th_9 = xaBeA64Emit([sym("add-r"), 10n, 9n, 10n], __th_8);
        const __th_10 = xaBeA64Emit([sym("mrs-ctr-el0"), 11n], __th_9);
        const __th_11 = xaBeA64Emit([sym("ubfm"), 12n, 11n, 16n, 19n], __th_10);
        const __th_12 = xaBeA64Emit([sym("movz"), 16n, 4n, 0n], __th_11);
        const __th_13 = xaBeA64Emit([sym("lslv"), 12n, 16n, 12n], __th_12);
        const __th_14 = xaBeA64Emit([sym("sub-i"), 16n, 12n, 1n], __th_13);
        const __th_15 = xaBeA64Emit([sym("mvn-r"), 16n, 16n], __th_14);
        const __th_16 = xaBeA64Emit([sym("and-r"), 16n, 9n, 16n], __th_15);
        const __th_17 = xaBeA64Emit([sym("lbl"), ldc], __th_16);
        const __th_18 = xaBeA64Emit([sym("cmp-r"), 16n, 10n], __th_17);
        const __th_19 = xaBeA64Emit([sym("bcond"), "cs", ldcd], __th_18);
        const __th_20 = xaBeA64Emit([sym("dc-cvau"), 16n], __th_19);
        const __th_21 = xaBeA64Emit([sym("add-r"), 16n, 16n, 12n], __th_20);
        const __th_22 = xaBeA64Emit([sym("b"), ldc], __th_21);
        const __th_23 = xaBeA64Emit([sym("lbl"), ldcd], __th_22);
        const __th_24 = xaBeA64Emit([sym("dsb-ish")], __th_23);
        const __th_25 = xaBeA64Emit([sym("and-bm"), 12n, 11n, 0n, 3n], __th_24);
        const __th_26 = xaBeA64Emit([sym("movz"), 16n, 4n, 0n], __th_25);
        const __th_27 = xaBeA64Emit([sym("lslv"), 12n, 16n, 12n], __th_26);
        const __th_28 = xaBeA64Emit([sym("sub-i"), 16n, 12n, 1n], __th_27);
        const __th_29 = xaBeA64Emit([sym("mvn-r"), 16n, 16n], __th_28);
        const __th_30 = xaBeA64Emit([sym("and-r"), 16n, 9n, 16n], __th_29);
        const __th_31 = xaBeA64Emit([sym("lbl"), lic], __th_30);
        const __th_32 = xaBeA64Emit([sym("cmp-r"), 16n, 10n], __th_31);
        const __th_33 = xaBeA64Emit([sym("bcond"), "cs", licd], __th_32);
        const __th_34 = xaBeA64Emit([sym("ic-ivau"), 16n], __th_33);
        const __th_35 = xaBeA64Emit([sym("add-r"), 16n, 16n, 12n], __th_34);
        const __th_36 = xaBeA64Emit([sym("b"), lic], __th_35);
        const __th_37 = xaBeA64Emit([sym("lbl"), licd], __th_36);
        const __th_38 = xaBeA64Emit([sym("dsb-ish")], __th_37);
        const __th_39 = xaBeA64Emit([sym("isb")], __th_38);
        const __th_40 = xaBeA64Emit([sym("lbl"), ldn], __th_39);
        const __th_41 = xaBeA64Emit([sym("ldp-off"), 11n, 12n, 31n, 2n], __th_40);
        return xaBeA64Emit([sym("ldp-post"), 9n, 10n, 31n, 4n], __th_41);
      } else {
        throw new Error(("Unsupported AIR-L instruction in xa_be_a64: " + opstr));
      }
    }
    case 104n:
    {
      if (al_equal(opstr, "l.hp.get")) {
        return xaBeA64StoreGpr(d0Xloc, 27n, st);
      } else if (al_equal(opstr, "l.hp.set")) {
        return xaBeA64LoadOpGpr(head(args), 27n, locMap, vmap, fr, null, dataMap, st);
      } else if (al_equal(opstr, "l.hl.get")) {
        return xaBeA64StoreGpr(d0Xloc, 26n, st);
      } else if (al_equal(opstr, "l.hl.set")) {
        return xaBeA64LoadOpGpr(head(args), 26n, locMap, vmap, fr, null, dataMap, st);
      } else {
        throw new Error(("Unsupported AIR-L instruction in xa_be_a64: " + opstr));
      }
    }
    default:
    {
      return xaBeA64LowerInstOpG4(ins, st, opstr, args, dsts, dataMap, locMap, vmap, fr, valtbl, d0Ty, d0Xloc);
    }
  }
}

/**
 * Dispatch group 4 of `xa-be-a64-lower-inst-op-low` covering the `102` through `122` arms, split out to
 * respect the function size cap; unmatched keys fall through to `xa-be-a64-lower-inst-op-g5`.
 */
// local
function xaBeA64LowerInstOpG4(ins: unknown, st: unknown, opstr: unknown, args: unknown, dsts: unknown, dataMap: unknown, locMap: unknown, vmap: unknown, fr: unknown, valtbl: unknown, d0Ty: unknown, d0Xloc: unknown): unknown {
  switch (((al_len(opstr) > 2n) ? al_at(opstr, 2n) : 0n)) {
    case 102n:
    {
      if (al_equal(opstr, "l.fix.word")) {
        if (al_truthy(xaBeA64AttrFlagP(xaAirInstAttrs(ins), "tag0"))) {
          return xaBeA64MoveOpToXloc(d0Xloc, head(args), locMap, vmap, fr, null, dataMap, st);
        } else {
          const rD = ((xaBeA64OpGprId(d0Xloc) >= 0n) ? xaBeA64OpGprId(d0Xloc) : 16n);
          const __th_1 = st;
          const __th_2 = xaBeA64LoadOpGpr(head(args), rD, locMap, vmap, fr, null, dataMap, __th_1);
          const __th_3 = xaBeA64EmitBitm(sym("and-bm"), sym("and-r"), rD, rD, -8n, 17n, __th_2);
          return xaBeA64StoreGpr(d0Xloc, rD, __th_3);
        }
      } else if (al_equal(opstr, "l.fp.get")) {
        return xaBeA64StoreGpr(d0Xloc, 29n, st);
      } else if ((al_equal(opstr, "l.fadd") ||
        al_equal(opstr, "l.fsub") ||
        al_equal(opstr, "l.fmul") ||
        al_equal(opstr, "l.fdiv"))) {
        const f32P = al_equal(al_str(d0Ty), "f32");
        const fop = (al_equal(opstr, "l.fadd") ? sym("fadd-d") : (al_equal(opstr, "l.fsub") ? sym("fsub-d") : (al_equal(opstr, "l.fmul") ? sym("fmul-d") : sym("fdiv-d"))));
        return xaBeA64EmitFprBinop(fop, d0Xloc, nth(0n, args), nth(1n, args), locMap, vmap, fr, dataMap, st, (al_truthy(f32P) ? "f32" : "f64"), f32P);
      } else if (al_equal(opstr, "l.fsqrt")) {
        const f32P = al_equal(al_str(d0Ty), "f32");
        const ety = (al_truthy(f32P) ? "f32" : "f64");
        const dx = xaBeA64OpFprId(d0Xloc);
        const tx = ((dx >= 0n) ? dx : 30n);
        const s0 = xaBeA64LoadOpFprTyped(head(args), ety, tx, locMap, vmap, fr, dataMap, st);
        const s1 = (
          al_truthy(f32P)
            ? (() => {
              const __th_1 = s0;
              const __th_2 = xaBeA64Emit([sym("fcvt-ds"), tx, tx], __th_1);
              const __th_3 = xaBeA64Emit([sym("fsqrt-d"), tx, tx], __th_2);
              return xaBeA64Emit([sym("fcvt-sd"), tx, tx], __th_3);
            })()
            : xaBeA64Emit([sym("fsqrt-d"), tx, tx], s0)
        );
        return xaBeA64StoreFpr(d0Xloc, tx, fr, s1);
      } else if ((al_equal(opstr, "l.ffloor") || al_equal(opstr, "l.fceil") || al_equal(opstr, "l.ftrunc"))) {
        const aop = (al_equal(opstr, "l.ffloor") ? sym("frintm-d") : (al_equal(opstr, "l.fceil") ? sym("frintp-d") : sym("frintz-d")));
        const dx = xaBeA64OpFprId(d0Xloc);
        const tx = ((dx >= 0n) ? dx : 30n);
        const s0 = xaBeA64LoadOpFprTyped(head(args), "f64", tx, locMap, vmap, fr, dataMap, st);
        const s1 = xaBeA64Emit([aop, tx, tx], s0);
        return xaBeA64StoreFpr(d0Xloc, tx, fr, s1);
      } else if (al_equal(opstr, "l.fma")) {
        return xaBeA64EmitFma(d0Xloc, d0Ty, nth(0n, args), nth(1n, args), nth(2n, args), locMap, vmap, fr, dataMap, st);
      } else if (al_equal(opstr, "l.fmsub")) {
        return xaBeA64EmitFmaOp(true, d0Xloc, d0Ty, nth(0n, args), nth(1n, args), nth(2n, args), locMap, vmap, fr, dataMap, st);
      } else if (al_equal(opstr, "l.f16.widen")) {
        return xaBeA64EmitF16Widen(d0Xloc, head(args), locMap, vmap, fr, dataMap, st);
      } else if (al_equal(opstr, "l.f16.narrow")) {
        return xaBeA64EmitF16Narrow(d0Xloc, head(args), locMap, vmap, fr, dataMap, st);
      } else if (al_equal(opstr, "l.fcmp")) {
        return xaBeA64EmitFcmp(d0Xloc, args, valtbl, locMap, vmap, fr, dataMap, st);
      } else if ((al_equal(opstr, "l.fmin") || al_equal(opstr, "l.fmax"))) {
        return xaBeA64EmitFminmax(opstr, d0Xloc, nth(0n, args), nth(1n, args), locMap, vmap, fr, dataMap, st);
      } else if (al_equal(opstr, "l.fence")) {
        const ioOrd = xaAirVIoFenceOrd(args, xaAirInstAttrs(ins));
        if (al_equal(ioOrd, "io-acq")) {
          return xaBeA64Emit([sym("dmb-oshld")], st);
        } else if (al_equal(ioOrd, "io-rel")) {
          return xaBeA64Emit([sym("dmb-osh")], st);
        } else if (al_equal(ioOrd, "io-seq")) {
          return xaBeA64Emit([sym("dsb-sy")], st);
        } else {
          const ord = (() => {
            const h = xaAirVGetAttr(xaAirInstAttrs(ins), "ord");
            if ((h === null)) {
              return "sc";
            } else {
              return al_str(tail(h));
            }
          })();
          if ((al_equal(ord, "sc") || al_equal(ord, "acqrel"))) {
            return xaBeA64Emit([sym("dmb-ish")], st);
          } else {
            return st;
          }
        }
      } else {
        throw new Error(("Unsupported AIR-L instruction in xa_be_a64: " + opstr));
      }
    }
    case 122n:
    {
      if (al_equal(opstr, "l.zext")) {
        const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
        const srcOp = (al_truthy(hasTy) ? nth(1n, args) : head(args));
        const sty = al_str(xaAirVOpType(srcOp, valtbl));
        const rD = ((xaBeA64OpGprId(d0Xloc) >= 0n) ? xaBeA64OpGprId(d0Xloc) : 16n);
        const st1 = xaBeA64LoadOpGpr(srcOp, rD, locMap, vmap, fr, null, dataMap, st);
        const __th_1 = ((!(al_equal(sty, "b1"))) ? xaBeA64WrapRegWidth(rD, sty, null, st1) : (al_truthy(xaAirOptLCmpResultP(srcOp, valtbl)) ? st1 : xaBeA64Emit([sym("and-bm"), rD, rD, 0n, 0n], st1)));
        const __th_2 = xaBeA64WrapRegWidth(rD, al_str(d0Ty), true, __th_1);
        return xaBeA64StoreGpr(d0Xloc, rD, __th_2);
      } else {
        throw new Error(("Unsupported AIR-L instruction in xa_be_a64: " + opstr));
      }
    }
    default:
    {
      return xaBeA64LowerInstOpG5(st, opstr, args, dsts, dataMap, locMap, vmap, fr, valtbl, d0Ty, d0Xloc);
    }
  }
}

/**
 * Dispatch group 5 of `xa-be-a64-lower-inst-op-low` covering the `109` through `120` arms, split out to
 * respect the function size cap; unmatched keys fall through to `xa-be-a64-lower-inst-op-g6`.
 */
// local
function xaBeA64LowerInstOpG5(st: unknown, opstr: unknown, args: unknown, dsts: unknown, dataMap: unknown, locMap: unknown, vmap: unknown, fr: unknown, valtbl: unknown, d0Ty: unknown, d0Xloc: unknown): unknown {
  switch (((al_len(opstr) > 2n) ? al_at(opstr, 2n) : 0n)) {
    case 109n:
    {
      if (al_equal(opstr, "l.mul")) {
        return xaBeA64EmitAluGpr(
          sym("mul"),
          sym("mul"),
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
        const d1Xloc = xaBeA64VregLoc(xaAirVDstName(nth(1n, dsts)), locMap, vmap, fr);
        return tail(xaBeA64EmitAluOvfCore(
          sym("mul-ovf"),
          d0Xloc,
          d1Xloc,
          true,
          nth(0n, args),
          nth(1n, args),
          locMap,
          vmap,
          fr,
          dataMap,
          st
        ));
      } else if (al_equal(opstr, "l.mulh")) {
        const opA = nth(0n, args);
        const opB = nth(1n, args);
        const dg = xaBeA64OpGprId(d0Xloc);
        const ag = (
          al_eq(xaAirVOpTag(opA), sym("var"))
            ? xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opA), locMap, vmap, fr))
            : -1n
        );
        const bg = (
          al_eq(xaAirVOpTag(opB), sym("var"))
            ? xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opB), locMap, vmap, fr))
            : -1n
        );
        const rD = ((dg >= 0n) ? dg : 16n);
        const ra = ((ag >= 0n) ? ag : 16n);
        const rb = ((bg >= 0n) ? bg : 17n);
        const st1 = ((ag >= 0n) ? st : xaBeA64LoadOpGpr(opA, 16n, locMap, vmap, fr, null, dataMap, st));
        const st2 = ((bg >= 0n) ? st1 : xaBeA64LoadOpGpr(opB, 17n, locMap, vmap, fr, null, dataMap, st1));
        const __th_1 = st2;
        const __th_2 = xaBeA64Emit([sym("smulh"), rD, ra, rb], __th_1);
        return xaBeA64StoreGpr(d0Xloc, rD, __th_2);
      } else if (al_equal(opstr, "l.memcpy")) {
        const opLen = nth(2n, args);
        const immP = (
          al_eq(xaAirVOpTag(opLen), sym("imm-i")) &&
          (numberp(xaAirVOpArg1(opLen)) && al_bool((!f64p(xaAirVOpArg1(opLen)))))
        );
        const immN = (al_truthy(immP) ? xaAirVOpArg1(opLen) : -1n);
        if ((al_truthy(immP) && (immN <= 0n))) {
          return st;
        } else if ((al_truthy(immP) && (immN <= 64n))) {
          const __th_1 = st;
          const __th_2 = xaBeA64EmitFixedArgsSetup(
            [nth(0n, args), nth(1n, args)],
            null,
            valtbl,
            locMap,
            vmap,
            fr,
            dataMap,
            __th_1
          );
          return xaBeA64EmitMemcpyUnroll(0n, immN, __th_2);
        } else {
          const l8R = xaBeA64NewLbl(".Lmcp8_", st);
          const l8 = head(l8R);
          const ltR = xaBeA64NewLbl(".Lmcpt_", tail(l8R));
          const lt = head(ltR);
          const ltlR = xaBeA64NewLbl(".Lmcptl_", tail(ltR));
          const ltl = head(ltlR);
          const ldnR = xaBeA64NewLbl(".Lmcdn_", tail(ltlR));
          const ldn = head(ldnR);
          const __th_1 = tail(ldnR);
          const __th_2 = xaBeA64EmitFixedArgsSetup(args, null, valtbl, locMap, vmap, fr, dataMap, __th_1);
          const __th_3 = xaBeA64Emit([sym("cmp-i"), 2n, 0n], __th_2);
          const __th_4 = xaBeA64Emit([sym("bcond"), "le", ldn], __th_3);
          const __th_5 = xaBeA64Emit([sym("cmp-i"), 2n, 8n], __th_4);
          const __th_6 = xaBeA64Emit([sym("bcond"), "lo", lt], __th_5);
          const __th_7 = xaBeA64Emit([sym("lbl"), l8], __th_6);
          const __th_8 = xaBeA64Emit([sym("ldr-x"), 16n, 1n, 0n], __th_7);
          const __th_9 = xaBeA64Emit([sym("str-x"), 16n, 0n, 0n], __th_8);
          const __th_10 = xaBeA64Emit([sym("add-i"), 1n, 1n, 8n], __th_9);
          const __th_11 = xaBeA64Emit([sym("add-i"), 0n, 0n, 8n], __th_10);
          const __th_12 = xaBeA64Emit([sym("sub-i"), 2n, 2n, 8n], __th_11);
          const __th_13 = xaBeA64Emit([sym("cmp-i"), 2n, 8n], __th_12);
          const __th_14 = xaBeA64Emit([sym("bcond"), "cs", l8], __th_13);
          const __th_15 = xaBeA64Emit([sym("lbl"), lt], __th_14);
          const __th_16 = xaBeA64Emit([sym("cbz"), 2n, ldn], __th_15);
          const __th_17 = xaBeA64Emit([sym("lbl"), ltl], __th_16);
          const __th_18 = xaBeA64Emit([sym("ldr-b"), 16n, 1n, 0n], __th_17);
          const __th_19 = xaBeA64Emit([sym("str-b"), 16n, 0n, 0n], __th_18);
          const __th_20 = xaBeA64Emit([sym("add-i"), 1n, 1n, 1n], __th_19);
          const __th_21 = xaBeA64Emit([sym("add-i"), 0n, 0n, 1n], __th_20);
          const __th_22 = xaBeA64Emit([sym("subs-i"), 2n, 2n, 1n], __th_21);
          const __th_23 = xaBeA64Emit([sym("bcond"), "ne", ltl], __th_22);
          return xaBeA64Emit([sym("lbl"), ldn], __th_23);
        }
      } else if (al_equal(opstr, "l.memset")) {
        const l8R = xaBeA64NewLbl(".Lmset8_", st);
        const l8 = head(l8R);
        const ltR = xaBeA64NewLbl(".Lmsett_", tail(l8R));
        const lt = head(ltR);
        const ltlR = xaBeA64NewLbl(".Lmsettl_", tail(ltR));
        const ltl = head(ltlR);
        const ldnR = xaBeA64NewLbl(".Lmsdn_", tail(ltlR));
        const ldn = head(ldnR);
        const __th_1 = tail(ldnR);
        const __th_2 = xaBeA64EmitFixedArgsSetup(args, null, valtbl, locMap, vmap, fr, dataMap, __th_1);
        const __th_3 = xaBeA64Emit([sym("cmp-i"), 2n, 0n], __th_2);
        const __th_4 = xaBeA64Emit([sym("bcond"), "le", ldn], __th_3);
        const __th_5 = xaBeA64Emit([sym("cmp-i"), 2n, 8n], __th_4);
        const __th_6 = xaBeA64Emit([sym("bcond"), "lo", lt], __th_5);
        const __th_7 = xaBeA64Emit([sym("and-bm"), 1n, 1n, 0n, 7n], __th_6);
        const __th_8 = xaBeA64EmitImm64(16n, 72340172838076673n, __th_7);
        const __th_9 = xaBeA64Emit([sym("mul"), 3n, 1n, 16n], __th_8);
        const __th_10 = xaBeA64Emit([sym("lbl"), l8], __th_9);
        const __th_11 = xaBeA64Emit([sym("str-x"), 3n, 0n, 0n], __th_10);
        const __th_12 = xaBeA64Emit([sym("add-i"), 0n, 0n, 8n], __th_11);
        const __th_13 = xaBeA64Emit([sym("sub-i"), 2n, 2n, 8n], __th_12);
        const __th_14 = xaBeA64Emit([sym("cmp-i"), 2n, 8n], __th_13);
        const __th_15 = xaBeA64Emit([sym("bcond"), "cs", l8], __th_14);
        const __th_16 = xaBeA64Emit([sym("lbl"), lt], __th_15);
        const __th_17 = xaBeA64Emit([sym("cbz"), 2n, ldn], __th_16);
        const __th_18 = xaBeA64Emit([sym("lbl"), ltl], __th_17);
        const __th_19 = xaBeA64Emit([sym("str-b"), 1n, 0n, 0n], __th_18);
        const __th_20 = xaBeA64Emit([sym("add-i"), 0n, 0n, 1n], __th_19);
        const __th_21 = xaBeA64Emit([sym("subs-i"), 2n, 2n, 1n], __th_20);
        const __th_22 = xaBeA64Emit([sym("bcond"), "ne", ltl], __th_21);
        return xaBeA64Emit([sym("lbl"), ldn], __th_22);
      } else {
        throw new Error(("Unsupported AIR-L instruction in xa_be_a64: " + opstr));
      }
    }
    case 111n:
    {
      if (al_equal(opstr, "l.or")) {
        return xaBeA64EmitAluGpr(
          sym("orr-r"),
          sym("or"),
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
        throw new Error(("Unsupported AIR-L instruction in xa_be_a64: " + opstr));
      }
    }
    case 120n:
    {
      if (al_equal(opstr, "l.xor")) {
        return xaBeA64EmitAluGpr(
          sym("eor-r"),
          sym("xor"),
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
        return xaBeA64EmitAtomic((al_equal(opstr, "l.xadd") ? "xadd" : "xchg"), mty, dsts, rem, locMap, vmap, fr, dataMap, st);
      } else {
        throw new Error(("Unsupported AIR-L instruction in xa_be_a64: " + opstr));
      }
    }
    default:
    {
      return xaBeA64LowerInstOpG6(st, opstr, args, dsts, dataMap, locMap, vmap, fr, d0Ty, d0Xloc);
    }
  }
}

/**
 * Dispatch group 6 of `xa-be-a64-lower-inst-op-low` covering the `99` through `114` arms, split out to
 * respect the function size cap; it also holds the original fallback.
 */
// local
function xaBeA64LowerInstOpG6(st: unknown, opstr: unknown, args: unknown, dsts: unknown, dataMap: unknown, locMap: unknown, vmap: unknown, fr: unknown, d0Ty: unknown, d0Xloc: unknown): unknown {
  switch (((al_len(opstr) > 2n) ? al_at(opstr, 2n) : 0n)) {
    case 99n:
    {
      if (al_equal(opstr, "l.clo.self")) {
        return st;
      } else if (al_equal(opstr, "l.cvt.i64.f64")) {
        const dg = xaBeA64OpGprId(d0Xloc);
        const rD = ((dg >= 0n) ? dg : 17n);
        const sx = xaBeA64OpFprReg(head(args), locMap, vmap, fr);
        const rs = ((sx >= 0n) ? sx : 30n);
        const __th_1 = ((sx >= 0n) ? st : xaBeA64LoadOpFpr(head(args), 30n, locMap, vmap, fr, dataMap, st));
        const __th_2 = xaBeA64Emit([sym("fcvtzs-xd"), rD, rs], __th_1);
        const __th_3 = xaBeA64Emit([sym("movz"), 16n, 32768n, 3n], __th_2);
        const __th_4 = xaBeA64Emit([sym("adds-i"), 31n, rD, 1n], __th_3);
        const __th_5 = xaBeA64Emit([sym("csel"), rD, 16n, rD, "vs"], __th_4);
        const __th_6 = xaBeA64Emit([sym("fcmp-d"), rs, rs], __th_5);
        const __th_7 = xaBeA64Emit([sym("csel"), rD, 16n, rD, "vs"], __th_6);
        return xaBeA64StoreGpr(d0Xloc, rD, __th_7);
      } else if (al_equal(opstr, "l.cvt.f64.i64")) {
        const dx = xaBeA64OpFprId(d0Xloc);
        const tx = ((dx >= 0n) ? dx : 30n);
        const ag = xaBeA64OpGprReg(head(args), locMap, vmap, fr);
        const ra = ((ag >= 0n) ? ag : 16n);
        const __th_1 = ((ag >= 0n) ? st : xaBeA64LoadOpGpr(head(args), 16n, locMap, vmap, fr, null, dataMap, st));
        const __th_2 = xaBeA64Emit([sym("scvtf-dx"), tx, ra], __th_1);
        return xaBeA64StoreFpr(d0Xloc, tx, fr, __th_2);
      } else if (al_equal(opstr, "l.cvt.f32.f64")) {
        return xaBeA64EmitFcvt(sym("fcvt-sd"), "f64", d0Xloc, head(args), locMap, vmap, fr, dataMap, st);
      } else if (al_equal(opstr, "l.cvt.f64.f32")) {
        return xaBeA64EmitFcvt(sym("fcvt-ds"), "f32", d0Xloc, head(args), locMap, vmap, fr, dataMap, st);
      } else if (al_equal(opstr, "l.ctz")) {
        const a0 = head(args);
        const rD = ((xaBeA64OpGprId(d0Xloc) >= 0n) ? xaBeA64OpGprId(d0Xloc) : 16n);
        const ag = (
          al_eq(xaAirVOpTag(a0), sym("var"))
            ? xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(a0), locMap, vmap, fr))
            : -1n
        );
        if ((ag >= 0n)) {
          const __th_1 = st;
          const __th_2 = xaBeA64Emit([sym("rbit"), rD, ag], __th_1);
          const __th_3 = xaBeA64Emit([sym("clz"), rD, rD], __th_2);
          return xaBeA64StoreGpr(d0Xloc, rD, __th_3);
        } else {
          const __th_1 = st;
          const __th_2 = xaBeA64LoadOpGpr(a0, rD, locMap, vmap, fr, null, dataMap, __th_1);
          const __th_3 = xaBeA64Emit([sym("rbit"), rD, rD], __th_2);
          const __th_4 = xaBeA64Emit([sym("clz"), rD, rD], __th_3);
          return xaBeA64StoreGpr(d0Xloc, rD, __th_4);
        }
      } else if (al_equal(opstr, "l.clz")) {
        const a0 = head(args);
        const rD = ((xaBeA64OpGprId(d0Xloc) >= 0n) ? xaBeA64OpGprId(d0Xloc) : 16n);
        const ag = (
          al_eq(xaAirVOpTag(a0), sym("var"))
            ? xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(a0), locMap, vmap, fr))
            : -1n
        );
        if ((ag >= 0n)) {
          const __th_1 = st;
          const __th_2 = xaBeA64Emit([sym("clz"), rD, ag], __th_1);
          return xaBeA64StoreGpr(d0Xloc, rD, __th_2);
        } else {
          const __th_1 = st;
          const __th_2 = xaBeA64LoadOpGpr(a0, rD, locMap, vmap, fr, null, dataMap, __th_1);
          const __th_3 = xaBeA64Emit([sym("clz"), rD, rD], __th_2);
          return xaBeA64StoreGpr(d0Xloc, rD, __th_3);
        }
      } else if (al_equal(opstr, "l.cycles")) {
        const rD = ((xaBeA64OpGprId(d0Xloc) >= 0n) ? xaBeA64OpGprId(d0Xloc) : 16n);
        const __th_1 = st;
        const __th_2 = xaBeA64Emit([sym("mrs-cntvct"), rD], __th_1);
        return xaBeA64StoreGpr(d0Xloc, rD, __th_2);
      } else if (al_equal(opstr, "l.cpu.has")) {
        const a0 = (pairp(args) ? head(args) : null);
        const raw = (((!(a0 === null)) && stringp(xaAirVOpArg1(a0))) ? stringDowncase(xaAirVOpArg1(a0)) : "");
        const v = ((al_equal(raw, "asimd") || al_equal(raw, "neon") || al_equal(raw, "fp")) ? 1n : 0n);
        return xaBeA64StoreConstXloc(d0Xloc, [sym("imm-i"), v], null, null, st);
      } else if (al_equal(opstr, "l.cas")) {
        const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
        const mty = (al_truthy(hasTy) ? al_str(xaAirVOpArg1(head(args))) : al_str(d0Ty));
        const rem = (al_truthy(hasTy) ? tail(args) : args);
        return xaBeA64EmitAtomic("cas", mty, dsts, rem, locMap, vmap, fr, dataMap, st);
      } else {
        throw new Error(("Unsupported AIR-L instruction in xa_be_a64: " + opstr));
      }
    }
    case 98n:
    {
      if (al_equal(opstr, "l.bitcast")) {
        const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
        const srcOp = (al_truthy(hasTy) ? nth(1n, args) : head(args));
        const dty = al_str(d0Ty);
        if ((al_equal(dty, "f32") && al_eq(xaAirVOpTag(srcOp), sym("imm-f")))) {
          const dx = xaBeA64OpFprId(d0Xloc);
          const tx = ((dx >= 0n) ? dx : 30n);
          const __th_1 = st;
          const __th_2 = xaBeA64LoadOpFprTyped(srcOp, "f32", tx, locMap, vmap, fr, dataMap, __th_1);
          return xaBeA64StoreFpr(d0Xloc, tx, fr, __th_2);
        } else if ((al_equal(dty, "f64") && al_truthy(xaBeA64F64ImmToFprP(d0Xloc, srcOp)))) {
          return xaBeA64EmitF64ImmToFpr(d0Xloc, srcOp, st);
        } else if (al_equal(dty, "i32")) {
          const s1 = xaBeA64MoveOpToXloc(d0Xloc, srcOp, locMap, vmap, fr, null, dataMap, st);
          const dg = xaBeA64OpGprId(d0Xloc);
          if ((dg >= 0n)) {
            return xaBeA64WrapRegWidth(dg, "i32", true, s1);
          } else {
            const __th_1 = s1;
            const __th_2 = xaBeA64LoadGpr(d0Xloc, 16n, __th_1);
            const __th_3 = xaBeA64WrapRegWidth(16n, "i32", true, __th_2);
            return xaBeA64StoreGpr(d0Xloc, 16n, __th_3);
          }
        } else {
          return xaBeA64MoveOpToXloc(d0Xloc, srcOp, locMap, vmap, fr, null, dataMap, st);
        }
      } else if (al_equal(opstr, "l.bswap")) {
        const rD = ((xaBeA64OpGprId(d0Xloc) >= 0n) ? xaBeA64OpGprId(d0Xloc) : 16n);
        const dty = al_str(d0Ty);
        const s0 = xaBeA64LoadOpGpr(head(args), rD, locMap, vmap, fr, null, dataMap, st);
        const s1 = (al_equal(dty, "i8") ? xaBeA64WrapRegWidth(rD, "i8", true, s0) : (al_equal(dty, "i16") ? (() => {
          const __th_1 = s0;
          const __th_2 = xaBeA64Emit([sym("rev"), rD, rD], __th_1);
          const __th_3 = xaBeA64Emit([sym("ubfm"), rD, rD, 48n, 63n], __th_2);
          return xaBeA64WrapRegWidth(rD, "i16", true, __th_3);
        })() : (al_equal(dty, "i32") ? (() => {
          const __th_1 = s0;
          const __th_2 = xaBeA64Emit([sym("rev32"), rD, rD], __th_1);
          return xaBeA64WrapRegWidth(rD, "i32", true, __th_2);
        })() : xaBeA64Emit([sym("rev"), rD, rD], s0))));
        return xaBeA64StoreGpr(d0Xloc, rD, s1);
      } else {
        throw new Error(("Unsupported AIR-L instruction in xa_be_a64: " + opstr));
      }
    }
    case 114n:
    {
      if (al_equal(opstr, "l.rotr32")) {
        const dg = xaBeA64OpGprId(d0Xloc);
        const rD = ((dg >= 0n) ? dg : 16n);
        const wrapTy = (al_equal(al_str(d0Ty), "i32") ? "i32" : "i64");
        if (al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i"))) {
          const __th_1 = st;
          const __th_2 = xaBeA64LoadOpGpr(nth(0n, args), rD, locMap, vmap, fr, null, dataMap, __th_1);
          const __th_3 = xaBeA64Emit([sym("ror-i32"), rD, rD, al_mod(xaAirVOpArg1(nth(1n, args)), 32n)], __th_2);
          const __th_4 = xaBeA64WrapRegWidth(rD, wrapTy, true, __th_3);
          return xaBeA64StoreGpr(d0Xloc, rD, __th_4);
        } else {
          const ag = (
            al_eq(xaAirVOpTag(nth(0n, args)), sym("var"))
              ? xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(nth(0n, args)), locMap, vmap, fr))
              : -1n
          );
          const bg = (
            al_eq(xaAirVOpTag(nth(1n, args)), sym("var"))
              ? xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(nth(1n, args)), locMap, vmap, fr))
              : -1n
          );
          const ra = ((ag >= 0n) ? ag : 16n);
          const rb = ((bg >= 0n) ? bg : 17n);
          const s0 = ((ag < 0n) ? xaBeA64LoadOpGpr(nth(0n, args), ra, locMap, vmap, fr, null, dataMap, st) : st);
          const s1 = ((bg < 0n) ? xaBeA64LoadOpGpr(nth(1n, args), rb, locMap, vmap, fr, null, dataMap, s0) : s0);
          const __th_1 = s1;
          const __th_2 = xaBeA64Emit([sym("rorv32"), rD, ra, rb], __th_1);
          const __th_3 = xaBeA64WrapRegWidth(rD, wrapTy, true, __th_2);
          return xaBeA64StoreGpr(d0Xloc, rD, __th_3);
        }
      } else {
        throw new Error(("Unsupported AIR-L instruction in xa_be_a64: " + opstr));
      }
    }
    default:
    {
      throw new Error(("Unsupported AIR-L instruction in xa_be_a64: " + opstr));
    }
  }
}

/** Return exact shift count `k` in `1..62` when integer `c` equals `2^k`, else `-1`. */
export function xaBeA64ImmPow2K62(c: unknown): bigint {
  if (((!numberp(c)) || f64p(c) || (c < 2n))) {
    return -1n;
  } else if ((c <= 576460752303423488n)) {
    return xaBeA64ImmPow2K(c);
  } else if (al_equal(c, 1152921504606846976n)) {
    return 60n;
  } else if (al_equal(c, 2305843009213693952n)) {
    return 61n;
  } else if (al_equal(c, 4611686018427387904n)) {
    return 62n;
  } else {
    return -1n;
  }
}

/** Materialize optional overflow flag `d-flag` from NZCV condition `cc` and return `(cc . st)`. */
// local
function xaBeA64MulOvfFinish(cc: unknown, dFlag: unknown, matFlagP: unknown, fg: unknown, st: unknown): unknown {
  if ((!al_truthy(matFlagP))) {
    return cons(cc, st);
  } else {
    const rFlg = ((fg >= 0n) ? fg : 16n);
    return cons(
      cc,
      (() => {
        const __th_1 = st;
        const __th_2 = xaBeA64Emit([sym("cset"), rFlg, cc], __th_1);
        return xaBeA64StoreGpr(dFlag, rFlg, __th_2);
      })()
    );
  }
}

/**
 * Emit zero-flag / constant-zero overflow result for `l.mul.ovf` by `0` or `1` without touching `smulh`/`x11`.
 * Returns `("never" . st)` when `mat-flag-p` is nil so fused `br` jumps/falls through directly to the non-overflow block.
 */
// local
function xaBeA64MulOvfNoovf(dFlag: unknown, matFlagP: unknown, fg: unknown, st: unknown): unknown {
  if ((!al_truthy(matFlagP))) {
    return cons("never", st);
  } else {
    const rFlg = ((fg >= 0n) ? fg : 16n);
    return cons(
      "ne",
      (() => {
        const __th_1 = st;
        const __th_2 = xaBeA64Emit([sym("movz"), rFlg, 0n, 0n], __th_1);
        return xaBeA64StoreGpr(dFlag, rFlg, __th_2);
      })()
    );
  }
}

/** Strength-reduce `l.mul.ovf` by `0`, `1`, `-1` (`negs` + `vs`), or `2^k` (`ubfm` + `cmp-r-asr`), or return nil. */
// local
function xaBeA64EmitMulOvfImm(dRes: unknown, dFlag: unknown, matFlagP: unknown, dg: unknown, fg: unknown, lhs: unknown, ag: unknown, c: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  if (al_equal(c, 0n)) {
    const rRes = ((dg >= 0n) ? dg : 16n);
    const s1 = xaBeA64Emit([sym("movz"), rRes, 0n, 0n], st);
    const s2 = ((dg < 0n) ? xaBeA64StoreGpr(dRes, rRes, s1) : s1);
    return xaBeA64MulOvfNoovf(dFlag, matFlagP, fg, s2);
  } else if (al_equal(c, 1n)) {
    const s1 = (
      (head(dRes) === null)
        ? st
        : xaBeA64MoveOpToXloc(dRes, lhs, locMap, vmap, fr, null, dataMap, st)
    );
    return xaBeA64MulOvfNoovf(dFlag, matFlagP, fg, s1);
  } else if (al_equal(c, -1n)) {
    const ra = ((ag >= 0n) ? ag : 16n);
    const rRes = ((dg >= 0n) ? dg : 16n);
    const s0 = ((ag >= 0n) ? st : xaBeA64LoadOpGpr(lhs, 16n, locMap, vmap, fr, null, dataMap, st));
    const s1 = xaBeA64Emit([sym("subs-r"), rRes, 31n, ra], s0);
    const s2 = ((dg < 0n) ? xaBeA64StoreGpr(dRes, rRes, s1) : s1);
    return xaBeA64MulOvfFinish("vs", dFlag, matFlagP, fg, s2);
  } else {
    const k = xaBeA64ImmPow2K62(c);
    if ((k <= 0n)) {
      return null;
    } else if (((ag >= 0n) && (dg >= 0n) && (!(dg === ag)))) {
      return xaBeA64MulOvfFinish("ne", dFlag, matFlagP, fg, (() => {
        const __th_1 = st;
        const __th_2 = xaBeA64Emit([sym("ubfm"), dg, ag, al_wrap((64n - k)), al_wrap((63n - k))], __th_1);
        return xaBeA64Emit([sym("cmp-r-asr"), ag, dg, k], __th_2);
      })());
    } else {
      const ra = ((ag >= 0n) ? ag : 17n);
      const s0 = ((ag >= 0n) ? st : xaBeA64LoadOpGpr(lhs, 17n, locMap, vmap, fr, null, dataMap, st));
      const s1 = (() => {
        const __th_1 = s0;
        const __th_2 = xaBeA64Emit([sym("ubfm"), 16n, ra, al_wrap((64n - k)), al_wrap((63n - k))], __th_1);
        const __th_3 = xaBeA64Emit([sym("cmp-r-asr"), ra, 16n, k], __th_2);
        return xaBeA64StoreGpr(dRes, 16n, __th_3);
      })();
      return xaBeA64MulOvfFinish("ne", dFlag, matFlagP, fg, s1);
    }
  }
}

/** Lower `l.mul.ovf` using power-of-2/`±1`/`0` strength reduction and zero-spill `x17`/`x16` scratch when any operand is in a GPR. */
export function xaBeA64EmitMulOvfCore(dRes: unknown, dFlag: unknown, matFlagP: unknown, dg: unknown, fg: unknown, lhs: unknown, rhs: unknown, ag: unknown, bg: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const rImmP = al_eq(xaAirVOpTag(rhs), sym("imm-i"));
  const immRes = (
    al_truthy(rImmP)
      ? xaBeA64EmitMulOvfImm(dRes, dFlag, matFlagP, dg, fg, lhs, ag, xaAirVOpArg1(rhs), locMap, vmap, fr, dataMap, st)
      : null
  );
  if ((!(immRes === null))) {
    return immRes;
  } else {
    const rRes = ((dg >= 0n) ? dg : 17n);
    const sCore = (((ag >= 0n) && (bg >= 0n)) ? (() => {
      const __th_1 = st;
      const __th_2 = xaBeA64Emit([sym("smulh"), 16n, ag, bg], __th_1);
      const __th_3 = xaBeA64Emit([sym("mul"), rRes, ag, bg], __th_2);
      return xaBeA64Emit([sym("cmp-r-asr63"), 16n, rRes], __th_3);
    })() : ((ag >= 0n) ? (() => {
      const __th_1 = st;
      const __th_2 = xaBeA64LoadOpGpr(rhs, 17n, locMap, vmap, fr, null, dataMap, __th_1);
      const __th_3 = xaBeA64Emit([sym("smulh"), 16n, ag, 17n], __th_2);
      const __th_4 = xaBeA64Emit([sym("mul"), rRes, ag, 17n], __th_3);
      return xaBeA64Emit([sym("cmp-r-asr63"), 16n, rRes], __th_4);
    })() : ((bg >= 0n) ? (() => {
      const __th_1 = st;
      const __th_2 = xaBeA64LoadOpGpr(lhs, 17n, locMap, vmap, fr, null, dataMap, __th_1);
      const __th_3 = xaBeA64Emit([sym("smulh"), 16n, 17n, bg], __th_2);
      const __th_4 = xaBeA64Emit([sym("mul"), rRes, 17n, bg], __th_3);
      return xaBeA64Emit([sym("cmp-r-asr63"), 16n, rRes], __th_4);
    })() : ((dg >= 0n) ? (() => {
      const __th_1 = st;
      const __th_2 = xaBeA64LoadOpGpr(lhs, 17n, locMap, vmap, fr, null, dataMap, __th_1);
      const __th_3 = xaBeA64LoadOpGpr(rhs, 16n, locMap, vmap, fr, null, dataMap, __th_2);
      const __th_4 = xaBeA64Emit([sym("mul"), dg, 17n, 16n], __th_3);
      const __th_5 = xaBeA64Emit([sym("smulh"), 16n, 17n, 16n], __th_4);
      return xaBeA64Emit([sym("cmp-r-asr63"), 16n, dg], __th_5);
    })() : (() => {
      const t0 = xaBeA64PickGprTemp(null);
      const tmp0 = xaBeA64FrTmp0(fr);
      const __th_1 = st;
      const __th_2 = xaBeA64EmitStoreOff(sym("x"), t0, 29n, tmp0, 17n, __th_1);
      const __th_3 = xaBeA64LoadOpGpr(lhs, t0, locMap, vmap, fr, null, dataMap, __th_2);
      const __th_4 = xaBeA64LoadOpGpr(rhs, 17n, locMap, vmap, fr, null, dataMap, __th_3);
      const __th_5 = xaBeA64Emit([sym("smulh"), 16n, t0, 17n], __th_4);
      const __th_6 = xaBeA64Emit([sym("mul"), 17n, t0, 17n], __th_5);
      const __th_7 = xaBeA64Emit([sym("cmp-r-asr63"), 16n, 17n], __th_6);
      return xaBeA64EmitLoadOff(sym("x"), t0, 29n, tmp0, 17n, __th_7);
    })()))));
    const sSt = (
      (dg < 0n)
        ? (() => {
          const __th_1 = sCore;
          const __th_2 = xaBeA64Emit([sym("mov-rr"), 16n, 17n], __th_1);
          return xaBeA64StoreGpr(dRes, 16n, __th_2);
        })()
        : sCore
    );
    return xaBeA64MulOvfFinish("ne", dFlag, matFlagP, fg, sSt);
  }
}

