// [Alien pure view (ts) | 165 fns, 0 structs | 9 effectful]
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

/** Concatenate all hand-written AArch64 startup, GC, closure, thread, try/catch, and sandbox trampolines. */
export function xaBeA64TrampolineIr(): unknown {
  return xaBeA64TrampolineIrOpts(null);
}

/** Slice `xa-be-a64-tramp-core-ir` down to only the live trampoline sections (`rt_call_clo` always kept for `.La_cclo_regs`). */
// local
function xaBeA64SliceCoreLoop(ir: unknown, gcP: unknown, tguardP: unknown, cvecP: unknown, cloneP: unknown, stripCloneP: unknown, keep: unknown, acc: unknown): unknown {
  if ((ir === null)) {
    return reverse(acc);
  } else {
    const ins = head(ir);
    if ((pairp(ins) && al_eq(head(ins), sym("lbl")))) {
      const nm = nth(1n, ins);
      if (al_equal(nm, "rt_gc_entry")) {
        return xaBeA64SliceCoreLoop(tail(ir), gcP, tguardP, cvecP, cloneP, stripCloneP, gcP, (al_truthy(gcP) ? cons(ins, acc) : acc));
      } else if (al_equal(nm, "rt_call_clo")) {
        return xaBeA64SliceCoreLoop(tail(ir), gcP, tguardP, cvecP, cloneP, stripCloneP, true, cons(ins, acc));
      } else if (al_equal(nm, "rt_tail_guard")) {
        return xaBeA64SliceCoreLoop(tail(ir), gcP, tguardP, cvecP, cloneP, stripCloneP, tguardP, (al_truthy(tguardP) ? cons(ins, acc) : acc));
      } else if (al_equal(nm, "rt_call_clo_vec")) {
        return xaBeA64SliceCoreLoop(tail(ir), gcP, tguardP, cvecP, cloneP, stripCloneP, cvecP, (al_truthy(cvecP) ? cons(ins, acc) : acc));
      } else if (al_equal(nm, "rt_clone_thread")) {
        if ((!al_truthy(cloneP))) {
          return reverse(acc);
        } else if (al_truthy(stripCloneP)) {
          return reverse(cons([sym("ret")], cons([sym("movn"), 0n, 0n, 0n], cons(ins, acc))));
        } else {
          return xaBeA64SliceCoreLoop(tail(ir), gcP, tguardP, cvecP, cloneP, stripCloneP, true, cons(ins, acc));
        }
      } else {
        return xaBeA64SliceCoreLoop(tail(ir), gcP, tguardP, cvecP, cloneP, stripCloneP, keep, (al_truthy(keep) ? cons(ins, acc) : acc));
      }
    } else {
      return xaBeA64SliceCoreLoop(tail(ir), gcP, tguardP, cvecP, cloneP, stripCloneP, keep, (al_truthy(keep) ? cons(ins, acc) : acc));
    }
  }
}

/** Drop leading AArch64 IR forms until `(lbl start-lbl)` is reached. */
// local
function xaBeA64DropUntilLbl(ir: unknown, startLbl: unknown): unknown {
  if ((ir === null)) {
    return null;
  } else if ((pairp(head(ir)) && al_eq(head(head(ir)), sym("lbl")) && al_equal(nth(1n, head(ir)), startLbl))) {
    return ir;
  } else {
    return xaBeA64DropUntilLbl(tail(ir), startLbl);
  }
}

/** Emit only AArch64 `rt_bad_ret` and `rt_unwind_return` (without `rt_b_xa_try`), saving ~1.2 KB on `--lib` objects. */
export function xaBeA64TrampCatchOnlyIr(): unknown {
  return xaBeA64DropUntilLbl(xaBeA64TrampTryIrC(), "rt_bad_ret");
}

/** Emit shaken AArch64 core trampolines (`rt_gc_entry`, `rt_call_clo`, `rt_tail_guard`, `rt_call_clo_vec`, `rt_clone_thread`). */
export function xaBeA64TrampCoreIrShaken(gcP: unknown, tguardP: unknown, cvecP: unknown, cloneP: unknown, stripCloneP: unknown): unknown {
  return xaBeA64SliceCoreLoop(xaBeA64TrampCoreIr(), gcP, tguardP, cvecP, cloneP, stripCloneP, true, null);
}

/** Assemble shaken AArch64 static-ELF trampolines omitting dead GC, try/unwind, clone, tail-guard, dashdash, and sandbox paths. */
export function xaBeA64TrampolineIrShakenExt(cliMainP: unknown, ddP: unknown, gcP: unknown, tryP: unknown, catchP: unknown, cloneP: unknown, sbljP: unknown, fullSbP: unknown, tguardP: unknown, cvecP: unknown, shaniP: unknown, crc32cP: unknown): unknown {
  return xaAppendFast(
    xaBeA64TrampStartIrOptsDd(cliMainP, ddP),
    xaAppendFast(
      xaBeA64TrampCoreIrShaken(gcP, tguardP, cvecP, cloneP, null),
      xaAppendFast(
        (al_truthy(tryP) ? xaBeA64TrampTryIr() : (al_truthy(catchP) ? xaBeA64TrampCatchOnlyIr() : null)),
        (
          al_truthy(fullSbP)
            ? xaBeA64TrampSbIrOpts(shaniP, crc32cP)
            : xaBeA64TrampSbRawIr(sbljP, shaniP, crc32cP, true)
        )
      )
    )
  );
}

/** Share the low-level runtime trampolines while selecting the appropriate ELF startup dispatcher and optional HW leaves. */
export function xaBeA64TrampolineIrShaken(cliMainP: unknown, shaniP: unknown, crc32cP: unknown): unknown {
  return xaBeA64TrampolineIrShakenExt(cliMainP, true, true, true, null, true, true, true, true, true, shaniP, crc32cP);
}

/** Share the low-level runtime trampolines while selecting the appropriate ELF startup dispatcher. */
export function xaBeA64TrampolineIrOpts(cliMainP: unknown): unknown {
  return xaBeA64TrampolineIrShaken(cliMainP, true, true);
}

/**
 * Pure AArch64 initializer helpers (syms, bigs, quotes) without x86 codegen
 * Emit startup code interning every static symbol literal via `rt_intern_buf` into its `xsym_*` global.
 */
export function xaBeA64InitSymsLoop(symord: unknown, cmod: unknown, acc: unknown): unknown {
  if ((symord === null)) {
    return acc;
  } else {
    const ent = head(symord);
    const sid = head(ent);
    const nm = tail(ent);
    const slbl = xaObjSym("xsym_", sid, cmod);
    const nlbl = xaObjSym("xsymn_", sid, cmod);
    const __th_1 = acc;
    const __th_2 = cons([sym("adr-lbl"), 0n, nlbl], __th_1);
    const __th_3 = xaBeA64EmitImm64Onto(1n, al_len(nm), __th_2);
    const __th_4 = cons([sym("bl"), "rt_intern_buf"], __th_3);
    const __th_5 = cons([sym("adr-str-x"), 0n, 16n, slbl], __th_4);
    return xaBeA64InitSymsLoop(tail(symord), cmod, __th_5);
  }
}

/** Emit startup code parsing every static bigint decimal literal via `rt_cstr_to_num` into its `xbig_*` global. */
export function xaBeA64InitBigsLoop(bigord: unknown, cmod: unknown, acc: unknown): unknown {
  if ((bigord === null)) {
    return acc;
  } else {
    const ent = head(bigord);
    const bid = head(ent);
    const dec = tail(ent);
    const blbl = xaObjSym("xbig_", bid, cmod);
    const nlbl = xaObjSym("xbign_", bid, cmod);
    const __th_1 = acc;
    const __th_2 = cons([sym("adr-lbl"), 0n, nlbl], __th_1);
    const __th_3 = xaBeA64EmitImm64Onto(1n, al_len(dec), __th_2);
    const __th_4 = cons([sym("bl"), "rt_cstr_to_num"], __th_3);
    const __th_5 = cons([sym("adr-str-x"), 0n, 16n, blbl], __th_4);
    return xaBeA64InitBigsLoop(tail(bigord), cmod, __th_5);
  }
}

/** Split a quoted list into reversed head elements and tail (stopping before `__xa_vec_lit`/`__xa_map_lit` markers). */
export function xaBeA64QListSplit(xs: unknown, acc: unknown): unknown {
  if ((pairp(xs) === null)) {
    return cons(acc, xs);
  } else if ((symbolp(head(xs)) &&
    (al_equal(al_str(head(xs)), "__xa_vec_lit") || al_equal(al_str(head(xs)), "__xa_map_lit")))) {
    return cons(acc, xs);
  } else {
    return xaBeA64QListSplit(tail(xs), cons(head(xs), acc));
  }
}

/** Return `2^64` as an f64 constant for pure-Lisp IEEE-754 exponent scaling. */
export function xaBeA64F64Two64(): unknown {
  return (f64(4294967296n) * f64(4294967296n));
}

/** Multiply an f64 by `2^k` in 64-bit and 1-bit steps without relying on C `libm` `ldexp`. */
export function xaBeA64F64Ldexp(x: unknown, k: unknown): unknown {
  if ((k === 0n)) {
    return x;
  } else if ((k >= 64n)) {
    return xaBeA64F64Ldexp((x * xaBeA64F64Two64()), al_wrap((k - 64n)));
  } else if ((k >= 1n)) {
    return xaBeA64F64Ldexp((x * f64(2n)), al_wrap((k - 1n)));
  } else if ((k <= -64n)) {
    return xaBeA64F64Ldexp((x / xaBeA64F64Two64()), al_wrap((k + 64n)));
  } else {
    return xaBeA64F64Ldexp((x / f64(2n)), al_wrap((k + 1n)));
  }
}

/** Normalize a positive normal f64 into `[2^52, 2^53)` while tracking its biased IEEE-754 exponent. */
export function xaBeA64F64ScaleStep(ax: unknown, e: unknown, lo: unknown, hi: unknown): unknown {
  if ((ax < lo)) {
    return xaBeA64F64ScaleStep((ax * f64(2n)), al_wrap((e - 1n)), lo, hi);
  } else if ((!(ax < hi))) {
    return xaBeA64F64ScaleStep((ax / f64(2n)), al_wrap((e + 1n)), lo, hi);
  } else {
    return cons(ax, e);
  }
}

/** Pure-Lisp IEEE-754 binary64 serializer converting an f64 (including NaN, ±inf, -0.0, subnormals) to signed i64 bits. */
export function xaBeA64F64ToBits(x: unknown): unknown {
  if ((!(x === x))) {
    return 9221120237041090560n;
  } else if ((x === f64("inf"))) {
    return 9218868437227405312n;
  } else if ((x === f64("-inf"))) {
    return -4503599627370496n;
  } else if ((x === f64(0n))) {
    if (((f64(1n) / x) < f64(0n))) {
      return xaBeA64U64ToI64(9223372036854775808n);
    } else {
      return 0n;
    }
  } else {
    const sign = ((x < f64(0n)) ? 1n : 0n);
    const ax = ((sign === 1n) ? (x * f64(-1n)) : x);
    const p52 = 4503599627370496n;
    const minNorm = xaBeA64F64Ldexp(f64(1n), -1022n);
    const signBit = ((sign === 1n) ? 9223372036854775808n : 0n);
    if ((ax < minNorm)) {
      return xaBeA64U64ToI64((signBit + f64ToInt(xaBeA64F64Ldexp(ax, 1074n))));
    } else {
      const lo = f64(p52);
      const hi = f64((p52 * 2n));
      const sc = xaBeA64F64ScaleStep(ax, 1075n, lo, hi);
      const mant = f64ToInt(head(sc));
      const exp = tail(sc);
      const frac = (mant - p52);
      return xaBeA64U64ToI64((signBit + ((exp * p52) + frac)));
    }
  }
}

/** Emit startup code evaluating each element of a quoted vector into reverse-ordered GC slots. */
export function xaBeA64QInitVecLoop(elems: unknown, slot: unknown, subSlot: unknown, maxSlot: unknown, cmod: unknown, acc: unknown): unknown {
  if ((elems === null)) {
    return [maxSlot, cmod, acc];
  } else {
    const r0 = xaBeA64InitQval(head(elems), subSlot, maxSlot, cmod, acc);
    const m1 = nth(0n, r0);
    const cm1 = nth(1n, r0);
    const a1 = nth(2n, r0);
    const off = xaBeA64GcSlotOff(slot);
    const a2 = xaBeA64EmitStoreOffOnto(sym("x"), 0n, 29n, off, 17n, a1);
    return xaBeA64QInitVecLoop(tail(elems), al_wrap((slot - 1n)), subSlot, m1, cm1, a2);
  }
}

/**
 * Emit startup code building a quoted vector literal too wide for init-frame staging (`xa-init-qvec-staged-p`) in
 * place: `rt_w2p_alloc_vec_nil` allocates it nil-filled into GC slot `next-slot`, then each element, built above
 * that slot, is stored through the `rt_rem_slot` barrier at the vector's current (reloaded) address. Leaves it in x0.
 */
export function xaBeA64InitQvecHeap(elems: unknown, n: unknown, nextSlot: unknown, maxSlot: unknown, cmod: unknown, acc: unknown): unknown {
  const voff = xaBeA64GcSlotOff(nextSlot);
  const a1 = (() => {
    const __th_1 = acc;
    const __th_2 = xaBeA64EmitImm64Onto(0n, n, __th_1);
    const __th_3 = cons([sym("bl"), "rt_w2p_alloc_vec_nil"], __th_2);
    return xaBeA64EmitStoreOffOnto(sym("x"), 0n, 29n, voff, 17n, __th_3);
  })();
  const rv = xaBeA64QInitVecHeapLoop(elems, 0n, voff, al_wrap((nextSlot + 1n)), xaBeA64Max2(maxSlot, al_wrap((nextSlot + 1n))), cmod, a1);
  return [nth(0n, rv), nth(1n, rv), xaBeA64EmitLoadOffOnto(sym("x"), 0n, 29n, voff, 17n, nth(2n, rv))];
}

/**
 * Emit startup code storing quoted vector elements `i..` into the heap vector rooted at `[x29+voff]`: build the element
 * into x0 (nested data uses slots from `sub-slot`), move it to x1, point x0 at element `i` of the reloaded vector
 * (tagged address + 16 - 5 + 8i) and call `rt_rem_slot`, which stores it and records an old-to-young slot.
 */
export function xaBeA64QInitVecHeapLoop(elems: unknown, i: unknown, voff: unknown, subSlot: unknown, maxSlot: unknown, cmod: unknown, acc: unknown): unknown {
  if ((elems === null)) {
    return [maxSlot, cmod, acc];
  } else {
    const r0 = xaBeA64InitQval(head(elems), subSlot, maxSlot, cmod, acc);
    const a1 = (() => {
      const __th_1 = nth(2n, r0);
      const __th_2 = cons([sym("mov-rr"), 1n, 0n], __th_1);
      const __th_3 = xaBeA64EmitLoadOffOnto(sym("x"), 0n, 29n, voff, 17n, __th_2);
      const __th_4 = xaBeA64EmitAddOffOnto(0n, 0n, al_wrap((11n + al_wrap((8n * i)))), 17n, __th_3);
      return cons([sym("bl"), "rt_rem_slot"], __th_4);
    })();
    return xaBeA64QInitVecHeapLoop(tail(elems), al_wrap((i + 1n)), voff, subSlot, nth(0n, r0), nth(1n, r0), a1);
  }
}

/** Emit startup code building a quoted cons list right-to-left via `rt_b_cons` with GC-rooted tail. */
export function xaBeA64QInitListLoop(revs: unknown, stail: unknown, slot: unknown, maxSlot: unknown, cmod: unknown, acc: unknown): unknown {
  if ((revs === null)) {
    return [maxSlot, cmod, acc];
  } else {
    const r0 = xaBeA64InitQval(head(revs), slot, maxSlot, cmod, acc);
    const m1 = nth(0n, r0);
    const cm1 = nth(1n, r0);
    const a1 = nth(2n, r0);
    const toff = xaBeA64GcSlotOff(stail);
    const a2 = xaBeA64EmitLoadOffOnto(sym("x"), 1n, 29n, toff, 17n, a1);
    const a3 = cons([sym("bl"), "rt_b_cons"], a2);
    if ((tail(revs) === null)) {
      return [m1, cm1, a3];
    } else {
      const a4 = xaBeA64EmitStoreOffOnto(sym("x"), 0n, 29n, toff, 17n, a3);
      return xaBeA64QInitListLoop(tail(revs), stail, slot, m1, cm1, a4);
    }
  }
}

/** Emit startup code constructing a quoted map literal from its pair alist via `rt_b_map_from_pairs`. */
export function xaBeA64InitQmap(qv: unknown, nextSlot: unknown, maxSlot: unknown, cmod: unknown, acc: unknown): unknown {
  const r0 = xaBeA64InitQval(tail(qv), nextSlot, maxSlot, cmod, acc);
  return [nth(0n, r0), nth(1n, r0), cons([sym("bl"), "rt_b_map_from_pairs"], nth(2n, r0))];
}

/** Emit startup code constructing a quoted proper or dotted list in GC-rooted initializer slots. */
export function xaBeA64InitQlist(qv: unknown, nextSlot: unknown, maxSlot: unknown, cmod: unknown, acc: unknown): unknown {
  const sp = xaBeA64QListSplit(qv, null);
  const revs = head(sp);
  const tail_2 = tail(sp);
  if (((tail_2 === null) && pairp(revs) && (!pairp(head(revs))))) {
    const r0 = xaBeA64InitQval(head(revs), nextSlot, maxSlot, cmod, acc);
    const m1 = nth(0n, r0);
    const cm1 = nth(1n, r0);
    const a1 = cons([sym("bl"), "rt_b_cons"], cons([sym("movz"), 1n, 7n, 0n], nth(2n, r0)));
    if ((tail(revs) === null)) {
      return [m1, cm1, a1];
    } else {
      const m2 = xaBeA64Max2(m1, al_wrap((nextSlot + 1n)));
      const toff = xaBeA64GcSlotOff(nextSlot);
      const a2 = xaBeA64EmitStoreOffOnto(sym("x"), 0n, 29n, toff, 17n, a1);
      return xaBeA64QInitListLoop(tail(revs), nextSlot, al_wrap((nextSlot + 1n)), m2, cm1, a2);
    }
  } else {
    const m0 = xaBeA64Max2(maxSlot, al_wrap((nextSlot + 1n)));
    const rt = xaBeA64InitQval(tail_2, al_wrap((nextSlot + 1n)), m0, cmod, acc);
    const toff = xaBeA64GcSlotOff(nextSlot);
    const a1 = xaBeA64EmitStoreOffOnto(sym("x"), 0n, 29n, toff, 17n, nth(2n, rt));
    return xaBeA64QInitListLoop(revs, nextSlot, al_wrap((nextSlot + 1n)), nth(0n, rt), nth(1n, rt), a1);
  }
}

/** Emit pure AArch64 startup IR materializing any quoted datum (nil, f64, fixnum/bigint, string, sym, vec, map, pair). */
export function xaBeA64InitQval(qv: unknown, nextSlot: unknown, maxSlot: unknown, cmod: unknown, acc: unknown): unknown {
  if ((qv === null)) {
    return [maxSlot, cmod, cons([sym("movz"), 0n, 7n, 0n], acc)];
  } else if (f64p(qv)) {
    const bits = xaBeA64F64ToBits(qv);
    const lp = xaCmodNextId(cmod);
    const cm0 = tail(lp);
    const lbl = xaObjSym("xba_df64_", head(lp), cm0);
    const cm1 = (() => {
      const __th_1 = cm0;
      const __th_2 = xaCmodEmitData([50n], __th_1);
      const __th_3 = xaCmodEmitData([0n, lbl], __th_2);
      const __th_4 = xaCmodEmitData([46n, 4312n], __th_3);
      return xaCmodEmitData([46n, bits], __th_4);
    })();
    return [maxSlot, cm1, cons([sym("adr-lbl-add"), 0n, lbl, 5n], acc)];
  } else if (numberp(qv)) {
    if (al_truthy(xaBeA64FixnumFits(qv))) {
      return [maxSlot, cmod, xaBeA64EmitImm64Onto(0n, (qv * 8n), acc)];
    } else {
      const pr = xaCmodInternBig(numberToString(qv), cmod);
      const cm1 = tail(pr);
      const lbl = xaObjSym("xbig_", head(pr), cm1);
      return [maxSlot, cm1, cons([sym("adr-ldr-x"), 0n, lbl], acc)];
    }
  } else if (stringp(qv)) {
    if ((al_len(qv) === 0n)) {
      return [maxSlot, cmod, cons([sym("adr-ldr-x"), 0n, "rt_val_empty_str"], acc)];
    } else {
      const pr = xaCmodInternStr(qv, cmod);
      const cm1 = tail(pr);
      const lbl = xaObjSym("xstr_", head(pr), cm1);
      return [maxSlot, cm1, cons([sym("adr-lbl-add"), 0n, lbl, 2n], acc)];
    }
  } else if (symbolp(qv)) {
    const low = stringDowncase(al_str(qv));
    if (al_equal(low, "t")) {
      return [maxSlot, cmod, cons([sym("adr-ldr-x"), 0n, "rt_val_t"], acc)];
    } else {
      const pr = xaCmodInternSym(low, cmod);
      const cm1 = tail(pr);
      const lbl = xaObjSym("xsym_", head(pr), cm1);
      return [maxSlot, cm1, cons([sym("adr-ldr-x"), 0n, lbl], acc)];
    }
  } else if ((!pairp(qv))) {
    throw new Error(("Unsupported A64 quoted literal: " + formatSexp(qv)));
  } else if ((symbolp(head(qv)) && al_equal(al_str(head(qv)), "__xa_vec_lit"))) {
    const elems = tail(qv);
    const n = xaListLen(elems);
    if ((n === 0n)) {
      return [
        maxSlot,
        cmod,
        (() => {
          const __th_1 = acc;
          const __th_2 = cons([sym("movz"), 0n, 0n, 0n], __th_1);
          const __th_3 = cons([sym("movz"), 1n, 0n, 0n], __th_2);
          return cons([sym("bl"), "rt_b_vec"], __th_3);
        })()
      ];
    } else if ((!(al_truthy(xaInitQvecStagedP(nextSlot, n))))) {
      return xaBeA64InitQvecHeap(elems, n, nextSlot, maxSlot, cmod, acc);
    } else {
      const subSlot = al_wrap((nextSlot + n));
      const topsl = al_wrap((subSlot - 1n));
      const m1 = xaBeA64Max2(maxSlot, subSlot);
      const rv = xaBeA64QInitVecLoop(elems, topsl, subSlot, m1, cmod, acc);
      const toff = xaBeA64GcSlotOff(topsl);
      const __th_1 = rv;
      const __th_2 = nth(2n, __th_1);
      const __th_3 = xaBeA64EmitImm64Onto(0n, n, __th_2);
      const __th_4 = xaBeA64EmitAddOffOnto(1n, 29n, toff, 17n, __th_3);
      const __th_5 = cons([sym("bl"), "rt_b_vec"], __th_4);
      return [nth(0n, rv), nth(1n, rv), __th_5];
    }
  } else if ((symbolp(head(qv)) && al_equal(al_str(head(qv)), "__xa_map_lit"))) {
    return xaBeA64InitQmap(qv, nextSlot, maxSlot, cmod, acc);
  } else {
    return xaBeA64InitQlist(qv, nextSlot, maxSlot, cmod, acc);
  }
}

/** Emit startup code initializing every `xq_*` quoted constant global while tracking peak GC slot depth. */
export function xaBeA64InitQuotesLoop(quos: unknown, maxSlot: unknown, cmod: unknown, acc: unknown): unknown {
  if ((quos === null)) {
    return [maxSlot, cmod, acc];
  } else {
    const ent = head(quos);
    const qid = head(ent);
    const qv = tail(ent);
    const r0 = xaBeA64InitQval(qv, 0n, maxSlot, cmod, acc);
    const m1 = nth(0n, r0);
    const cm1 = nth(1n, r0);
    const qlbl = xaObjSym("xq_", qid, cm1);
    const __th_1 = cons([sym("adr-str-x"), 0n, 16n, qlbl], nth(2n, r0));
    return xaBeA64InitQuotesLoop(tail(quos), m1, cm1, __th_1);
  }
}

/**
 * Synthesize module init IR under `initlbl` over emission-ordered eager quotes `rquos` (counted GC frame,
 * symbol/bigint/quote init, optional sandbox guard, XAO top-split, or JIT/AOT constant freeze); callers pass
 * all quotes via `xa-be-a64-init-program-ir-as` or eager-only quotes via `xa-be-a64-init-program-qs`.
 */
export function xaBeA64InitProgramCore(initlbl: unknown, allowskip: unknown, cmod: unknown, rquos: unknown, topFn: unknown, fnLblMap: unknown): unknown {
  const qr = xaBeA64InitQuotesLoop(rquos, 0n, cmod, null);
  const nq0 = nth(0n, qr);
  const cmod1 = nth(1n, qr);
  const quocodeRev = nth(2n, qr);
  const nslots = xaFrameSlotsCheck(((al_mod(al_wrap((1n + nq0)), 2n) === 1n) ? al_wrap((nq0 + 1n)) : nq0));
  const totBelow = al_wrap((8n * al_wrap((1n + nslots))));
  const sbP = xaCmodSandboxP(cmod1);
  const _sbFchk = (
    (al_truthy(sbP) && (totBelow > 32768n))
      ? (() => { throw new Error("Sandbox frame size limit exceeded"); })()
      : true
  );
  const symbigRev = (() => {
    const __th_1 = null;
    const __th_2 = xaBeA64InitSymsLoop(reverse(xaCmodXcmsymord(cmod1)), cmod1, __th_1);
    return xaBeA64InitBigsLoop(reverse(xaCmodXcmbigord(cmod1)), cmod1, __th_2);
  })();
  const st0 = [null, null, cmod1];
  const st0a = xaBeA64Emit([sym("lbl"), initlbl], st0);
  const st0b = (
    (al_truthy(sbP) || (allowskip === null))
      ? (() => {
        const stG = xaBeA64EmitStackGuard(al_wrap((totBelow + 16n)), st0a);
        if (al_truthy(sbP)) {
          return xaBeA64EmitSbFuel(stG);
        } else {
          return stG;
        }
      })()
      : st0a
  );
  const st1 = (() => {
    const __th_1 = st0b;
    const __th_2 = xaBeA64Emit([sym("stp-pre"), 29n, 30n, 31n, -2n], __th_1);
    const __th_3 = xaBeA64Emit([sym("mov-rr"), 29n, 31n], __th_2);
    const __th_4 = xaBeA64SubSp(totBelow, __th_3);
    const __th_5 = xaBeA64EmitImm64(16n, nslots, __th_4);
    const __th_6 = xaBeA64Emit([sym("stur-x"), 16n, 29n, -8n], __th_5);
    const __th_7 = xaBeA64Emit([sym("movz"), 16n, 7n, 0n], __th_6);
    return xaBeA64InitNilSlotsLoop(0n, nslots, __th_7);
  })();
  const st2 = [
    xaRevPrepend(reverse(quocodeRev), xaRevPrepend(reverse(symbigRev), nth(0n, st1))),
    null,
    nth(2n, st1)
  ];
  const splitXao = (
    al_truthy(allowskip)
      ? (al_bool((sbP === null)) && al_bool((!(al_equal(initlbl, "xa_init_program")))))
      : null
  );
  const hasTop = (
    al_bool((!(xaCmodXcmtops(cmod1) === null))) ||
    (al_bool((!(fnLblMap === null))) && al_bool(fnLblMap.has(topFn)))
  );
  const skipLbl = (
    al_equal(al_len(xaCmodXcmobjpfx(cmod1)), 0n)
      ? ".La_skip_top"
      : (".La_skip_top_" + xaCmodXcmobjpfx(cmod1))
  );
  const st4 = (
    al_truthy(splitXao)
      ? (() => {
        const stEnd = (() => {
          const __th_1 = st2;
          const __th_2 = xaBeA64Emit([sym("mov-rr"), 31n, 29n], __th_1);
          const __th_3 = xaBeA64Emit([sym("ldp-post"), 29n, 30n, 31n, 2n], __th_2);
          return xaBeA64Emit([sym("ret")], __th_3);
        })();
        if (al_truthy(hasTop)) {
          const __th_1 = stEnd;
          const __th_2 = xaBeA64Emit([sym("lbl"), ("xa_top_" + xaCmodXcmobjpfx(cmod1))], __th_1);
          const __th_3 = xaBeA64Emit([sym("stp-pre"), 29n, 30n, 31n, -2n], __th_2);
          const __th_4 = xaBeA64Emit([sym("mov-rr"), 29n, 31n], __th_3);
          const __th_5 = xaBeA64Emit([sym("sub-i"), 31n, 31n, 16n], __th_4);
          const __th_6 = xaBeA64Emit([sym("movz"), 16n, 0n, 0n], __th_5);
          const __th_7 = xaBeA64Emit([sym("stur-x"), 16n, 29n, -8n], __th_6);
          const __th_8 = xaBeA64Emit([sym("adr-lbl"), 16n, "rt_opt_sbworker"], __th_7);
          const __th_9 = xaBeA64Emit([sym("ldr-x"), 16n, 16n, 0n], __th_8);
          const __th_10 = xaBeA64Emit([sym("cmp-i"), 16n, 0n], __th_9);
          const __th_11 = xaBeA64Emit([sym("bcond"), "ne", skipLbl], __th_10);
          const __th_12 = xaBeA64Emit([sym("bl"), xaBeA64FnLbl(topFn, fnLblMap)], __th_11);
          const __th_13 = xaBeA64Emit([sym("lbl"), skipLbl], __th_12);
          const __th_14 = xaBeA64Emit([sym("mov-rr"), 31n, 29n], __th_13);
          const __th_15 = xaBeA64Emit([sym("ldp-post"), 29n, 30n, 31n, 2n], __th_14);
          return xaBeA64Emit([sym("ret")], __th_15);
        } else {
          return stEnd;
        }
      })()
      : (() => {
        const st2b = ((al_truthy(allowskip) && (sbP === null) && al_equal(initlbl, "xa_init_program")) ? xaBeA64Emit([sym("bl"), "rt_freeze_const_globals"], st2) : (((allowskip === null) && (sbP === null)) ? xaBeA64Emit([sym("bl"), "rt_w2s_jit_init_freeze"], st2) : st2));
        const st3 = (
          al_truthy(hasTop)
            ? (
              (al_truthy(allowskip) && (sbP === null))
                ? (() => {
                  const __th_1 = st2b;
                  const __th_2 = xaBeA64Emit([sym("adr-lbl"), 16n, "rt_opt_sbworker"], __th_1);
                  const __th_3 = xaBeA64Emit([sym("ldr-x"), 16n, 16n, 0n], __th_2);
                  const __th_4 = xaBeA64Emit([sym("cmp-i"), 16n, 0n], __th_3);
                  const __th_5 = xaBeA64Emit([sym("bcond"), "ne", skipLbl], __th_4);
                  const __th_6 = xaBeA64Emit([sym("bl"), xaBeA64FnLbl(topFn, fnLblMap)], __th_5);
                  return xaBeA64Emit([sym("lbl"), skipLbl], __th_6);
                })()
                : xaBeA64Emit([sym("bl"), xaBeA64FnLbl(topFn, fnLblMap)], st2b)
            )
            : st2b
        );
        const __th_1 = st3;
        const __th_2 = xaBeA64Emit([sym("mov-rr"), 31n, 29n], __th_1);
        const __th_3 = xaBeA64Emit([sym("ldp-post"), 29n, 30n, 31n, 2n], __th_2);
        return xaBeA64Emit([sym("ret")], __th_3);
      })()
  );
  return cons(nth(2n, st4), reverse(nth(0n, st4)));
}

/** Synthesize the standard `xa_init_program` initializer (offloading static pair quotes into the lazy global DAG). */
export function xaBeA64InitProgramIr(cmod: unknown, topFn: unknown, fnLblMap: unknown): unknown {
  return xaBeA64InitProgramQsDispatch(cmod, topFn, fnLblMap);
}

/**
 * Demand-driven runtime call-graph shaker: keeps only rt-mod functions reachable from
 * user-lmod + extra-roots + core GC/error/string/symbol runtime routines.
 * Resolve a `h.clo.new` target (including `__xa_b_*` builtins) into its runtime function and closure labels for shaking.
 */
export function xaBeA64ShakeAddCloRef(cname: unknown, acc: unknown): unknown {
  const subnm = (
    ((al_len(cname) >= 7n) && al_equal(al_sub(cname, 0n, 7n), "__xa_b_"))
      ? al_sub(cname, 7n, al_len(cname))
      : cname
  );
  const bi = xaBuiltinInfo(subnm);
  if ((bi === null)) {
    return cons(cname, acc);
  } else {
    return cons(nth(1n, bi), cons(nth(2n, bi), acc));
  }
}

/** Extract all runtime symbol references implied by one AIR instruction (calls, closures, allocs, traps, ryu). */
export function xaBeA64ShakeFnRefsInst(ins: unknown, acc: unknown): unknown {
  const op = al_str(xaAirInstOp(ins));
  const args = xaAirInstArgs(ins);
  if ((al_equal(op, "call") || al_equal(op, "call.u") || al_equal(op, "call.rt"))) {
    const cn = xaAirVCalleeName(args);
    if (al_equal(cn, "rt_f64_to_str_raw")) {
      return cons("rt_ryu_format", cons(cn, acc));
    } else {
      return cons(cn, acc);
    }
  } else if (al_equal(op, "l.sym.addr")) {
    return cons(al_str(xaAirVOpArg1(nth(0n, args))), acc);
  } else if (al_equal(op, "h.clo.new")) {
    const acc1 = ((xaListLen(args) > 1n) ? cons("rt_alloc_clo", cons("rt_rem_slot", acc)) : acc);
    return xaBeA64ShakeAddCloRef(xaAirVCalleeName(args), acc1);
  } else if (al_equal(op, "h.const")) {
    if ((pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-sym")))) {
      return cons(al_str(xaAirVOpArg1(head(args))), acc);
    } else {
      return acc;
    }
  } else if (al_equal(op, "h.arena.enter")) {
    return cons("rt_arena_enter", acc);
  } else if (al_equal(op, "h.arena.exit")) {
    return cons("rt_arena_exit", cons("rt_arena_exit_mv", acc));
  } else if (al_equal(op, "h.catch.enter")) {
    return cons("rt_err_catch_depth", acc);
  } else if ((al_equal(op, "call.clo") || al_equal(op, "h.mv.call"))) {
    return cons("rt_call_clo", acc);
  } else if ((al_equal(op, "l.alloc") || al_equal(op, "l.alloc.fill"))) {
    return cons("rt_alloc", cons("rt_alloc_slow", cons("rt_rem_slot", acc)));
  } else if (al_equal(op, "l.store.wb")) {
    return cons("rt_rem_slot", acc);
  } else if ((al_equal(op, "l.sdiv") ||
    al_equal(op, "l.udiv") ||
    al_equal(op, "l.srem") ||
    al_equal(op, "l.urem"))) {
    return cons("rt_div_zero", acc);
  } else {
    return acc;
  }
}

/** Extract all runtime symbol references implied by one AIR terminator (tailcalls, catch-ret, traps, unreachable). */
export function xaBeA64ShakeFnRefsTerm(tm: unknown, acc: unknown): unknown {
  if ((tm === null)) {
    return acc;
  } else {
    const op = al_str(xaAirTermOp(tm));
    const args = xaAirTermArgs(tm);
    if ((al_equal(op, "tailcall") || al_equal(op, "tailcall.u") || al_equal(op, "tailcall.rt"))) {
      const cn = xaAirVCalleeName(args);
      if (al_equal(cn, "rt_f64_to_str_raw")) {
        return cons("rt_ryu_format", cons(cn, acc));
      } else {
        return cons(cn, acc);
      }
    } else if (al_equal(op, "tailcall.clo")) {
      return cons("rt_call_clo", acc);
    } else if (al_equal(op, "h.catch-ret")) {
      return cons("rt_arena_unwind_to", cons("rt_unwind_return", acc));
    } else if (al_equal(op, "trap")) {
      if (pairp(args)) {
        const kind = al_str(xaAirVOpArg1(head(args)));
        return cons((al_equal(kind, "user") ? "rt_b_error" : xaBeA64TrapLabel(kind)), acc);
      } else {
        return acc;
      }
    } else if (al_equal(op, "unreachable")) {
      return cons("rt_err_type", acc);
    } else {
      return acc;
    }
  }
}

/** Scan all instructions in a block and accumulate referenced runtime symbols. */
export function xaBeA64ShakeScanInsts(insts: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    return xaBeA64ShakeScanInsts(insts, al_wrap((i + 1n)), n, xaBeA64ShakeFnRefsInst(xaAirVInstAt(insts, i), acc));
  }
}

/** Scan all blocks and terminators of a function to gather outgoing runtime symbol references. */
export function xaBeA64ShakeScanBlks(blks: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const blk = xaAirVBlkAt(blks, i);
    const insts = xaAirBlkInsts(blk);
    const __th_1 = acc;
    const __th_2 = xaBeA64ShakeScanInsts(insts, 0n, xaAirVNinsts(insts), __th_1);
    const __th_3 = xaBeA64ShakeFnRefsTerm(xaAirBlkTerm(blk), __th_2);
    return xaBeA64ShakeScanBlks(blks, al_wrap((i + 1n)), n, __th_3);
  }
}

/** Collect all runtime symbol references across every function in a module. */
export function xaBeA64ShakeScanModFns(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return acc;
  } else {
    return xaBeA64ShakeScanModFns(tail(fns), xaBeA64ShakeScanBlks(xaAirFnBlocks(head(fns)), 0n, xaAirVNblks(xaAirFnBlocks(head(fns))), acc));
  }
}

/** Map each `(entry ...)` alias of a runtime function back to its canonical function name. */
export function xaBeA64ShakeRegAliases(aliases: unknown, canon: unknown, aliasM: unknown): unknown {
  if ((aliases === null)) {
    return aliasM;
  } else {
    return xaBeA64ShakeRegAliases(tail(aliases), canon, mapPut(aliasM, head(aliases), canon));
  }
}

/** Index runtime functions by name and entry alias, and collect all `rt_err_*` handlers as permanent roots. */
export function xaBeA64ShakeBuildRtMaps(fns: unknown, fnM: unknown, aliasM: unknown, alwaysAcc: unknown): unknown {
  if ((fns === null)) {
    return [fnM, aliasM, alwaysAcc];
  } else {
    const fn = head(fns);
    const nm = xaAirFnName(fn);
    const aliases = xaBeA64FnEntryAliases(xaAirFnAttrs(fn), null);
    const fnM1 = mapPut(fnM, nm, fn);
    const aliasM1 = xaBeA64ShakeRegAliases(aliases, nm, mapPut(aliasM, nm, nm));
    const alw1 = (
      ((al_len(nm) >= 7n) && al_equal(al_sub(nm, 0n, 7n), "rt_err_"))
        ? cons(nm, alwaysAcc)
        : alwaysAcc
    );
    return xaBeA64ShakeBuildRtMaps(tail(fns), fnM1, aliasM1, alw1);
  }
}

/** BFS/worklist reachability closure over runtime functions starting from user/core/extra roots. */
export function xaBeA64ShakeWorklist(wl: unknown, visited: unknown, aliasM: unknown, fnM: unknown): unknown {
  if ((wl === null)) {
    return visited;
  } else {
    const sym_2 = head(wl);
    const rest = tail(wl);
    const cname = (stringp(sym_2) ? (aliasM.get(sym_2) ?? null) : null);
    if ((cname === null)) {
      return xaBeA64ShakeWorklist(rest, visited, aliasM, fnM);
    } else if (visited.has(cname)) {
      return xaBeA64ShakeWorklist(rest, visited, aliasM, fnM);
    } else {
      const visited1 = mapPut(visited, cname, true);
      const fn = (fnM.get(cname) ?? null);
      const blks = ((fn === null) ? null : xaAirFnBlocks(fn));
      const refs = ((blks === null) ? null : xaBeA64ShakeScanBlks(blks, 0n, xaAirVNblks(blks), null));
      return xaBeA64ShakeWorklist(xaRevPrepend(refs, rest), visited1, aliasM, fnM);
    }
  }
}

/** Filter a runtime module's function list down to those marked reachable in `visited`. */
export function xaBeA64ShakeFilterFns(fns: unknown, visited: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    const fn = head(fns);
    return xaBeA64ShakeFilterFns(tail(fns), visited, (visited.has(xaAirFnName(fn)) ? cons(fn, acc) : acc));
  }
}

/** Tree-shake the AArch64 AIR runtime module, retaining only functions reachable from user code and core roots. */
export function xaBeA64ShakeRtFns(userLmod: unknown, rtMod: unknown, extraRoots: unknown): unknown {
  const rtFns = xaAirModFuncs(rtMod);
  const maps = xaBeA64ShakeBuildRtMaps(rtFns, new Map(), new Map(), null);
  const fnM = nth(0n, maps);
  const aliasM = nth(1n, maps);
  const errRoots = nth(2n, maps);
  const coreRoots = [
    "rt_alloc_slow",
    "rt_gc_run",
    "rt_gc_copy",
    "rt_gc_scan_obj",
    "rt_gc_scan_range",
    "rt_gc_sweep_syms",
    "rt_gc_grow_for",
    "rt_intern_buf",
    "rt_b_string_to_symbol",
    "rt_str_alloc",
    "rt_sb_stack_err",
    "rt_div_zero",
    "rt_prim_oob",
    "rt_b_error",
    "rt_fatal_str",
    "rt_err_notfn",
    "rt_err_arity",
    "rt_err_arity_clo",
    "rt_err_type",
    "rt_err_i64_val",
    "rt_err_catch_depth"
  ];
  const uRefs = xaBeA64ShakeScanModFns(xaAirModFuncs(userLmod), null);
  const wl0 = xaRevPrepend(errRoots, xaRevPrepend(coreRoots, xaRevPrepend(extraRoots, uRefs)));
  const visited = xaBeA64ShakeWorklist(wl0, new Map(), aliasM, fnM);
  const keptFns = xaBeA64ShakeFilterFns(rtFns, visited, null);
  return xaAirMkMod(xaAirModName(rtMod), xaAirModData(rtMod), keptFns, xaAirModAttrs(rtMod));
}

/** Map referenced builtin closure labels to their underlying runtime implementation function labels. */
export function xaBeA64CollectBcloFlbls(refs: unknown, bcloTbl: unknown, acc: unknown): unknown {
  if ((refs === null)) {
    return acc;
  } else {
    const ent = (bcloTbl.get(head(refs)) ?? null);
    if ((ent === null)) {
      return xaBeA64CollectBcloFlbls(tail(refs), bcloTbl, acc);
    } else {
      return xaBeA64CollectBcloFlbls(tail(refs), bcloTbl, cons(nth(0n, ent), acc));
    }
  }
}

/** Deduplicate a list of builtin closure labels while preserving first-seen order. */
export function xaBeA64MergeBclosLoop(xs: unknown, seen: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const x = head(xs);
    if ((!seen.has(x))) {
      return xaBeA64MergeBclosLoop(tail(xs), mapPut(seen, x, true), cons(x, acc));
    } else {
      return xaBeA64MergeBclosLoop(tail(xs), seen, acc);
    }
  }
}

/** Union and deduplicate two lists of referenced builtin closure labels. */
export function xaBeA64MergeBclos(a: unknown, b: unknown): unknown {
  return xaBeA64MergeBclosLoop(xaAppendFast(a, b), new Map(), null);
}

/** Insert every `'lbl` definition from an AArch64 code/data form list into a symbol set. */
export function xaBeA64CollectLblsInto(forms: unknown, tbl: unknown): unknown {
  if ((forms === null)) {
    return tbl;
  } else {
    const f = head(forms);
    if ((pairp(f) && al_eq(head(f), sym("lbl")) && (!(nth(1n, f) === null)))) {
      return xaBeA64CollectLblsInto(tail(forms), mapPut(tbl, nth(1n, f), true));
    } else {
      return xaBeA64CollectLblsInto(tail(forms), tbl);
    }
  }
}

/**
 * Assemble the required runtime shaker roots for `_start`/trampolines, builtin closures, quotes/bigints, and optional JIT
 * (`rt_w2p_alloc_vec_nil` and `rt_rem_slot` build a quoted vector too wide for init-frame staging in place).
 */
export function xaBeA64ExtraRoots(cmod0c: unknown, bcloFlbls: unknown, usesJitP: unknown): unknown {
  return xaBeA64ExtraRootsOpts(cmod0c, bcloFlbls, usesJitP, null);
}

/** Remove only generic CLI roots, keeping the original order and preserving independent closure roots. */
// local
function xaBeA64CustomCliRoots(roots: unknown, generic: unknown, acc: unknown): unknown {
  if ((roots === null)) {
    return reverse(acc);
  } else {
    const root = head(roots);
    return xaBeA64CustomCliRoots(tail(roots), generic, (al_truthy(xaBeA64InListP(root, generic)) ? acc : cons(root, acc)));
  }
}

/** Keep generic CLI roots for general-purpose and ACR dispatchers, not for proven custom CLI ELFs. */
// local
function xaBeA64ExtraRootsOpts(cmod0c: unknown, bcloFlbls: unknown, usesJitP: unknown, cliMainP: unknown): unknown {
  const startup = [
    "rt_gc_run",
    "rt_intern_buf",
    "rt_err_notfn",
    "rt_err_arity",
    "rt_err_arity_clo",
    "rt_err_type",
    "rt_err_i64_val",
    "rt_err_catch_depth",
    "rt_err_not_vec",
    "rt_fatal_str",
    "rt_b_vec",
    "rt_rem_slot",
    "rt_arena_unwind_to",
    "rt_arena_unwind_to_depth",
    "rt_sigaction_ign_pipe",
    "rt_init_main_stk",
    "rt_w1s_init_heap",
    "rt_freeze_const_globals",
    "rt_find_export",
    "rt_b_format_sexp",
    "rt_write_cstr",
    "rt_b_string_to_number",
    "rt_w1s_str_from_cstr",
    "rt_b_cons",
    "rt_b_reverse",
    "rt_b_parse_lisp",
    "rt_cli_args_list",
    "rt_b_car",
    "rt_b_cdr",
    "rt_apply_list",
    "rt_sb_stack_err",
    "rt_cli_file_arg",
    "rt_cli_aln_file_arg",
    "rt_cli_aln_manifest",
    "rt_cli_env_telemetry",
    "rt_cli_validate_flags",
    "rt_cli_run_repl",
    "rt_cli_run_comp_daemon",
    "rt_cli_emit_result",
    "rt_print_profile"
  ];
  const baseRoots = (
    al_truthy(cliMainP)
      ? xaBeA64CustomCliRoots(startup, cons("rt_b_cdr", xaAirM4bGenericCliRoots()), null)
      : startup
  );
  const jitRoots = (
    al_truthy(usesJitP)
      ? cons(
        "rt_sandbox_worker_main",
        cons("rt_w2s_jit_cli_exec", cons("rt_w2s_jit_cli_cleanup", baseRoots))
      )
      : baseRoots
  );
  const r0 = xaRevPrepend(bcloFlbls, jitRoots);
  const r1 = ((xaCmodXcmbigord(cmod0c) === null) ? r0 : cons("rt_cstr_to_num", r0));
  const r2 = xaAirRtScanQuosRoots(xaCmodXcmquos(cmod0c), null, r1);
  return r2;
}

/** Build compact AArch64 ELF shaker roots plus exact user+init+bclo list `u-all`, returning `(roots . u-all)`. */
// local
function xaBeA64ExtraRootsCompact(cmod0c: unknown, uRefs: unknown, bcloRefs0: unknown, bcloFlbls: unknown, usesJitP: unknown, cliMainP: unknown): unknown {
  const ddP = al_or(
    xaAirRtInListP("rt_b_cli_args", uRefs),
    () => xaAirRtInListP("rt_clo_cli_args", bcloRefs0)
  );
  const initQ = xaAirRtScanQuosRoots(
    xaCmodXcmquos(cmod0c),
    null,
    ((xaCmodXcmbigord(cmod0c) === null) ? null : ["rt_cstr_to_num"])
  );
  const uAll = xaAppendFast(bcloFlbls, initQ);
  const sb = xaAirM4bStaticRtRootsCompact(ddP);
  const gen = cons("rt_b_string_to_number", cons("rt_b_car", cons("rt_b_cdr", xaAirM4bGenericCliRoots())));
  const r0 = (al_truthy(cliMainP) ? sb : xaRevPrepend(gen, sb));
  const r1 = (
    al_truthy(usesJitP)
      ? cons("rt_sandbox_worker_main", cons("rt_w2s_jit_cli_exec", cons("rt_w2s_jit_cli_cleanup", r0)))
      : r0
  );
  return cons(xaRevPrepend(uAll, r1), uAll);
}

/** Emit minimal exit/ret/branch stubs for shaken-out JIT/CLI/alias entries referenced in `ref-m` (nil = emit all). */
// local
function xaBeA64UnusedJitCliStubsLive(rtMod: unknown, refM: unknown): unknown {
  const fns = xaAirModFuncs(rtMod);
  const s0 = (
    ((xaAirRtFindFn(fns, "rt_sandbox_worker_main") === null) &&
      ((refM === null) || al_truthy(xaSbHasP("rt_sandbox_worker_main", refM))))
      ? [
        [sym("lbl"), "rt_sandbox_worker_main"],
        [sym("movz"), 0n, 1n, 0n],
        [sym("movz"), 8n, 94n, 0n],
        [sym("svc"), 0n]
      ]
      : null
  );
  const s1 = (
    ((xaAirRtFindFn(fns, "rt_w2s_jit_cli_exec") === null) &&
      (xaAirRtFindFn(fns, "rt_aot_jit_cli_exec") === null) &&
      ((refM === null) || al_truthy(xaSbHasP("rt_w2s_jit_cli_exec", refM))))
      ? cons(
        [sym("lbl"), "rt_w2s_jit_cli_exec"],
        cons([sym("movz"), 0n, 1n, 0n], cons([sym("movz"), 8n, 94n, 0n], cons([sym("svc"), 0n], s0)))
      )
      : s0
  );
  const s2 = (
    ((xaAirRtFindFn(fns, "rt_w2s_jit_cli_cleanup") === null) &&
      ((refM === null) || al_truthy(xaSbHasP("rt_w2s_jit_cli_cleanup", refM))))
      ? cons([sym("lbl"), "rt_w2s_jit_cli_cleanup"], cons([sym("ret")], s1))
      : s1
  );
  const alts = xaAppendFast(xaAirRtStandaloneJitAlts(), xaAirRtZeroStubAlts());
  return xaBeA64StandaloneJitStubsLive(alts, fns, refM, new Map(), s2);
}

/** Emit minimal exit/ret stubs for `rt_sandbox_worker_main` / `rt_w2s_jit_cli_*` when JIT was shaken out. */
export function xaBeA64UnusedJitCliStubs(rtMod: unknown): unknown {
  return xaBeA64UnusedJitCliStubsLive(rtMod, null);
}

/** Collect all string relocation target labels from one AArch64 chunk relocation list `rels` into `m`. */
// local
function xaBeA64CollectRelsLbls(rels: unknown, m: unknown): unknown {
  if ((rels === null)) {
    return m;
  } else {
    const lbl = nth(2n, head(rels));
    return xaBeA64CollectRelsLbls(tail(rels), (stringp(lbl) ? xaSbPut(lbl, true, m) : m));
  }
}

/** Collect all string relocation target labels across packed AArch64 code chunks `chunks` into `m`. */
// local
function xaBeA64CollectChunksRelLbls(chunks: unknown, m: unknown): unknown {
  if ((chunks === null)) {
    return m;
  } else {
    return xaBeA64CollectChunksRelLbls(tail(chunks), xaBeA64CollectRelsLbls(nth(2n, head(chunks)), m));
  }
}

/** Collect all string target labels referenced by `(addr lbl)` entries in AArch64 user data `udata` into `m`. */
// local
function xaBeA64CollectUdataLbls(udata: unknown, m: unknown): unknown {
  if ((udata === null)) {
    return m;
  } else {
    const it = head(udata);
    if ((pairp(it) && al_eq(head(it), sym("addr")) && stringp(nth(1n, it)))) {
      return xaBeA64CollectUdataLbls(tail(udata), xaSbPut(nth(1n, it), true, m));
    } else {
      return xaBeA64CollectUdataLbls(tail(udata), m);
    }
  }
}

/** True when AArch64 runtime `.data` label `nm` must be retained for `live-lbls`. */
// local
function xaBeA64RtDataKeepLblP(nm: unknown, liveLbls: unknown): unknown {
  return al_or(
    xaSbHasP(nm, liveLbls),
    () => al_or(
      xaRtBssBufferP(nm),
      () => (
        al_equal(nm, "rt_jit_symtab") ||
        (al_bool((al_len(nm) >= 7n)) && al_equal(al_sub(nm, 0n, 7n), "rt_clo_"))
      )
    )
  );
}

/** Merge an incoming AArch64 alignment directive `it` onto `pend-align`, keeping `'align16` over `'align8`. */
// local
function xaBeA64MergeAlign(pendAlign: unknown, it: unknown): unknown {
  if (((!(pendAlign === null)) && al_eq(head(pendAlign), sym("align16")))) {
    return pendAlign;
  } else {
    return it;
  }
}

/**
 * Shake canonical AArch64 runtime `.data` directives `xs` against referenced label map `live-lbls`, always preserving
 * the GC root range (`a64_static_roots_start`/`rt_static_roots_start..rt_static_roots_end`), the 416-byte `--gc-size`
 * anchor block (`rt_cli_argc..rt_peer_lock`), `rt_clo_*` closures, and `rt_jit_symtab`.
 */
// local
function xaBeA64ShakeRtDataLoop(xs: unknown, liveLbls: unknown, pin: unknown, keep: unknown, pendAlign: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const it = head(xs);
    const op = (pairp(it) ? head(it) : null);
    if ((al_eq(op, sym("align8")) || al_eq(op, sym("align16")))) {
      if ((!(pin === null))) {
        return xaBeA64ShakeRtDataLoop(tail(xs), liveLbls, pin, keep, null, cons(it, acc));
      } else {
        return xaBeA64ShakeRtDataLoop(tail(xs), liveLbls, null, keep, xaBeA64MergeAlign(pendAlign, it), acc);
      }
    } else if (al_eq(op, sym("lbl"))) {
      const nm = nth(1n, it);
      const accA = ((pendAlign === null) ? acc : cons(pendAlign, acc));
      if (al_eq(pin, sym("roots"))) {
        if (al_equal(nm, "rt_static_roots_end")) {
          return xaBeA64ShakeRtDataLoop(tail(xs), liveLbls, null, null, null, cons(it, accA));
        } else {
          return xaBeA64ShakeRtDataLoop(tail(xs), liveLbls, sym("roots"), true, null, cons(it, accA));
        }
      } else if (al_eq(pin, sym("semi"))) {
        if (al_equal(nm, "rt_peer_lock")) {
          return xaBeA64ShakeRtDataLoop(tail(xs), liveLbls, null, true, null, cons(it, accA));
        } else {
          return xaBeA64ShakeRtDataLoop(tail(xs), liveLbls, sym("semi"), true, null, cons(it, accA));
        }
      } else if ((al_equal(nm, "a64_static_roots_start") || al_equal(nm, "rt_static_roots_start"))) {
        return xaBeA64ShakeRtDataLoop(tail(xs), liveLbls, sym("roots"), true, null, cons(it, accA));
      } else if (al_equal(nm, "rt_cli_argc")) {
        return xaBeA64ShakeRtDataLoop(tail(xs), liveLbls, sym("semi"), true, null, cons(it, accA));
      } else if (al_truthy(xaBeA64RtDataKeepLblP(nm, liveLbls))) {
        return xaBeA64ShakeRtDataLoop(tail(xs), liveLbls, null, true, null, cons(it, accA));
      } else {
        return xaBeA64ShakeRtDataLoop(tail(xs), liveLbls, null, null, null, acc);
      }
    } else if (al_truthy(keep)) {
      return xaBeA64ShakeRtDataLoop(tail(xs), liveLbls, pin, true, pendAlign, cons(it, acc));
    } else {
      return xaBeA64ShakeRtDataLoop(tail(xs), liveLbls, pin, null, pendAlign, acc);
    }
  }
}

/** Assemble AArch64 static runtime `.data` shaken directly by referenced label map `live-lbls` (full layout for JIT hosts). */
// local
function xaBeA64RtDataShaken(bcloRefs: unknown, jitSyms: unknown, liveLbls: unknown): unknown {
  const base = xaBeA64RtDataForOpts(bcloRefs, jitSyms);
  if (((!(jitSyms === null)) || (liveLbls === null))) {
    return base;
  } else {
    return xaBeA64ShakeRtDataLoop(base, liveLbls, null, null, null, null);
  }
}

/** Route original ABI entries to retained standalone alternatives when absent from `fns` and referenced in `ref-m`. */
// local
function xaBeA64StandaloneJitStubsLive(alts: unknown, fns: unknown, refM: unknown, seen: unknown, acc: unknown): unknown {
  if ((alts === null)) {
    return acc;
  } else {
    const edge = head(alts);
    const orig = head(edge);
    const alt = tail(edge);
    const emitP = (
      (!(al_truthy(xaSbHasP(orig, seen))))
        ? (
          al_truthy(((refM === null) ? true : xaSbHasP(orig, refM)))
            ? (al_truthy(xaAirRtFindFn(fns, alt)) ? al_bool((!(al_truthy(xaAirRtFindFn(fns, orig))))) : null)
            : null
        )
        : null
    );
    const next = (al_truthy(emitP) ? cons([sym("lbl"), orig], cons([sym("b"), alt], acc)) : acc);
    const seen1 = (al_truthy(emitP) ? xaSbPut(orig, true, seen) : seen);
    return xaBeA64StandaloneJitStubsLive(tail(alts), fns, refM, seen1, next);
  }
}

/** Route the original ABI entries to retained standalone alternatives when the original entry is absent from `fns`. */
// local
function xaBeA64StandaloneJitStubs(alts: unknown, fns: unknown, acc: unknown): unknown {
  return xaBeA64StandaloneJitStubsLive(alts, fns, null, new Map(), acc);
}

/** Insert a chunk's string symbol definitions into a defined-label lookup set. */
export function xaBeA64CollectSdefsInto(sdefs: unknown, tbl: unknown): unknown {
  if ((sdefs === null)) {
    return tbl;
  } else {
    return xaBeA64CollectSdefsInto(tail(sdefs), mapPut(tbl, head(head(sdefs)), true));
  }
}

/** Gather all string symbol definitions across a list of packed code chunks. */
export function xaBeA64CollectChunksLbls(chunks: unknown, tbl: unknown): unknown {
  if ((chunks === null)) {
    return tbl;
  } else {
    return xaBeA64CollectChunksLbls(tail(chunks), xaBeA64CollectSdefsInto(nth(3n, head(chunks)), tbl));
  }
}

/** Route original ABI entries to retained standalone alternatives using O(1) membership map `names-m` and `ref-m`. */
// local
function xaBeA64StandaloneJitStubsLiveM(alts: unknown, namesM: unknown, refM: unknown, seen: unknown, acc: unknown): unknown {
  if ((alts === null)) {
    return acc;
  } else {
    const edge = head(alts);
    const orig = head(edge);
    const alt = tail(edge);
    const emitP = (
      (!(al_truthy(xaSbHasP(orig, seen))))
        ? (
          al_truthy(((refM === null) ? true : xaSbHasP(orig, refM)))
            ? (al_truthy(xaSbHasP(alt, namesM)) ? al_bool((!(al_truthy(xaSbHasP(orig, namesM))))) : null)
            : null
        )
        : null
    );
    const next = (al_truthy(emitP) ? cons([sym("lbl"), orig], cons([sym("b"), alt], acc)) : acc);
    const seen1 = (al_truthy(emitP) ? xaSbPut(orig, true, seen) : seen);
    return xaBeA64StandaloneJitStubsLiveM(tail(alts), namesM, refM, seen1, next);
  }
}

/** Unused JIT CLI stubs and standalone forwarding stubs from O(1) kept-routine map `names-m`, filtered by `ref-m`. */
// local
function xaBeA64UnusedJitCliStubsLiveM(namesM: unknown, refM: unknown): unknown {
  const s0 = (
    ((!(al_truthy(xaSbHasP("rt_sandbox_worker_main", namesM)))) &&
      ((refM === null) || al_truthy(xaSbHasP("rt_sandbox_worker_main", refM))))
      ? [
        [sym("lbl"), "rt_sandbox_worker_main"],
        [sym("movz"), 0n, 1n, 0n],
        [sym("movz"), 8n, 94n, 0n],
        [sym("svc"), 0n]
      ]
      : null
  );
  const s1 = (
    ((!(al_truthy(xaSbHasP("rt_w2s_jit_cli_exec", namesM)))) &&
      (!(al_truthy(xaSbHasP("rt_aot_jit_cli_exec", namesM)))) &&
      ((refM === null) || al_truthy(xaSbHasP("rt_w2s_jit_cli_exec", refM))))
      ? cons(
        [sym("lbl"), "rt_w2s_jit_cli_exec"],
        cons([sym("movz"), 0n, 1n, 0n], cons([sym("movz"), 8n, 94n, 0n], cons([sym("svc"), 0n], s0)))
      )
      : s0
  );
  const s2 = (
    ((!(al_truthy(xaSbHasP("rt_w2s_jit_cli_cleanup", namesM)))) &&
      ((refM === null) || al_truthy(xaSbHasP("rt_w2s_jit_cli_cleanup", refM))))
      ? cons([sym("lbl"), "rt_w2s_jit_cli_cleanup"], cons([sym("ret")], s1))
      : s1
  );
  const alts = xaAppendFast(xaAirRtStandaloneJitAlts(), xaAirRtZeroStubAlts());
  return xaBeA64StandaloneJitStubsLiveM(alts, namesM, refM, new Map(), s2);
}

/** Filter label list `ks` to those registered in builtin closure table `bclo-tbl`. */
// local
function xaBeA64BcloFilter(ks: unknown, bcloTbl: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    return xaBeA64BcloFilter(tail(ks), bcloTbl, (al_truthy(xaSbHasP(head(ks), bcloTbl)) ? cons(head(ks), acc) : acc));
  }
}

/** Insert each builtin closure's target function label from `bclo-refs` via `bclo-tbl` into label map `m`. */
// local
function xaBeA64AddBcloFlbls(bcloRefs: unknown, bcloTbl: unknown, m: unknown): unknown {
  if ((bcloRefs === null)) {
    return m;
  } else {
    const ent = xaSbGetVal(head(bcloRefs), bcloTbl);
    return xaBeA64AddBcloFlbls(tail(bcloRefs), bcloTbl, (pairp(ent) ? xaSbPut(head(ent), true, m) : m));
  }
}

/** Compile the shaken runtime, synthesize `xa_init_program` and JIT symtab, and link user+runtime+top chunks into ELF64. */
export function xaBeA64FinishElfFromUserOpts(uChunks: unknown, topChunks: unknown, cmod0c: unknown, usesJitP: unknown, bcloRefs0: unknown, rtPr: unknown, topFn: unknown, fnLblMap0: unknown): unknown {
  const bcloTbl = xaAirRtBcloTable();
  const rawP = (pairp(rtPr) && (pairp(tail(rtPr)) && pairp(tail(tail(rtPr)))));
  const rtMod = (al_truthy(rawP) ? null : head(rtPr));
  const rtFnLblMap = (al_truthy(rawP) ? nth(3n, rtPr) : tail(rtPr));
  const rtModData = (al_truthy(rawP) ? head(rtPr) : xaAirModData(rtMod));
  const rtDm = xaBeA64BuildDataMapLoop(rtModData, new Map());
  const cmod0p = xaAirPreinternDataLoop(rtModData, cmod0c);
  const rtRes = (
    al_truthy(rawP)
      ? xaBeA64CompileFullRtPacked(nth(1n, rtPr), nth(2n, rtPr), rtFnLblMap, rtDm, cmod0p)
      : xaBeA64CompileModPackedPar(xaAirModFuncs(rtMod), rtFnLblMap, rtDm, cmod0p, null, null)
  );
  const rtPl = (al_truthy(xaAirErrP(rtRes)) ? (() => { throw new Error(tail(rtRes)); })() : tail(rtRes));
  const rtChunks = nth(0n, rtPl);
  const cmod1 = xaBeA64CmodResetCode(nth(1n, rtPl));
  const ipr = xaBeA64InitProgramIr(cmod1, topFn, fnLblMap0);
  const modf = head(ipr);
  const initIr = tail(ipr);
  const udata = xaBeA64X86dataToA64Loop(xaBuildUserDataPooled(modf), null);
  const rtNamesM = (
    ((!al_truthy(usesJitP)) && al_truthy(rawP))
      ? xaAirRtRformNamesMap(nth(1n, rtPr), new Map())
      : null
  );
  const cliMainP = ((!al_truthy(usesJitP)) ? xaAirM4bMainExportP(cmod0c) : null);
  const rtRefs0 = (
    al_truthy(usesJitP)
      ? null
      : (() => {
        const __th_1 = xaBeA64CollectChunksRelLbls(uChunks, new Map());
        const __th_2 = xaBeA64CollectChunksRelLbls(topChunks, __th_1);
        const __th_3 = xaBeA64CollectChunksRelLbls(rtChunks, __th_2);
        const __th_4 = xaObjA64CollectRefLbls(initIr, __th_3);
        return xaBeA64CollectUdataLbls(udata, __th_4);
      })()
  );
  const bcloRefsF = (al_truthy(usesJitP) ? mapKeys(bcloTbl) : (al_truthy(rawP) ? xaBeA64MergeBclos(bcloRefs0, xaBeA64MergeBclos(xaBeA64BcloFilter(mapKeys(rtRefs0), bcloTbl, null), xaAirRtBcloRefsFromFnLists(null, rtModData, modf, bcloTbl))) : xaBeA64MergeBclos(xaBeA64MergeBclos(bcloRefs0, xaAirRtCollectBcloRefs(rtMod, cmod0c)), xaAirRtCollectBcloRefs(null, modf))));
  const rtRefs = (al_truthy(usesJitP) ? null : xaBeA64AddBcloFlbls(bcloRefsF, bcloTbl, rtRefs0));
  const shaniP = (al_truthy(usesJitP) ? usesJitP : xaSbHasP("rt_sha256_blocks_shani", rtRefs));
  const crc32cP = (al_truthy(usesJitP) ? usesJitP : xaSbHasP("rt_crc32c_hw", rtRefs));
  const gcP = (
    al_truthy(usesJitP)
      ? usesJitP
      : al_or(
        xaSbHasP("rt_gc_entry", rtRefs),
        () => (
          al_truthy(rawP)
            ? xaSbHasP("rt_gc_run", rtNamesM)
            : al_bool((!(xaAirRtFindFn(xaAirModFuncs(rtMod), "rt_gc_run") === null)))
        )
      )
  );
  const tryP = (
    al_truthy(usesJitP)
      ? usesJitP
      : al_or(xaSbHasP("rt_b_xa_try", rtRefs), () => xaSbHasP("rt_try_catch", rtRefs))
  );
  const catchP = (
    (!al_truthy(tryP))
      ? al_or(
        xaSbHasP("rt_catch_barrier", rtRefs),
        () => al_or(xaSbHasP("rt_unwind_return", rtRefs), () => xaSbHasP("rt_bad_ret", rtRefs))
      )
      : null
  );
  const cloneP = (al_truthy(usesJitP) ? usesJitP : xaSbHasP("rt_clone_thread", rtRefs));
  const sbljP = (
    al_truthy(usesJitP)
      ? usesJitP
      : (
        al_truthy(tryP)
          ? tryP
          : al_or(xaSbHasP("rt_sb_longjmp", rtRefs), () => xaSbHasP("rt_jit_invoke_tramp", rtRefs))
      )
  );
  const tguardP = (
    al_truthy(usesJitP)
      ? usesJitP
      : al_or(xaSbHasP("rt_tail_guard", rtRefs), () => xaSbHasP("rt_tail_guard_chk", rtRefs))
  );
  const cvecP = (al_truthy(usesJitP) ? usesJitP : xaSbHasP("rt_call_clo_vec", rtRefs));
  const ddP = (
    al_truthy(usesJitP)
      ? usesJitP
      : al_or(
        (
          al_truthy(rawP)
            ? xaSbHasP("rt_b_cli_args", rtNamesM)
            : al_bool((!(xaAirRtFindFn(xaAirModFuncs(rtMod), "rt_b_cli_args") === null)))
        ),
        () => xaAirRtInListP("rt_clo_cli_args", bcloRefsF)
      )
  );
  const trampOnly = xaBeA64TrampolineIrShakenExt(cliMainP, ddP, gcP, tryP, catchP, cloneP, sbljP, usesJitP, tguardP, cvecP, shaniP, crc32cP);
  const stubRefs = (al_truthy(usesJitP) ? null : xaObjA64CollectRefLbls(trampOnly, rtRefs));
  const jitStubs = (al_truthy(usesJitP) ? null : (al_truthy(rawP) ? xaBeA64UnusedJitCliStubsLiveM(rtNamesM, stubRefs) : xaBeA64UnusedJitCliStubsLive(rtMod, stubRefs)));
  const pfxIr = xaAppendFast(trampOnly, jitStubs);
  const pfxChunk = xaBeA64StreamFinishChunk(xaBeA64StreamAddFnIr(pfxIr, 0n, xaBeA64StreamNew(0n, null)));
  const initChunk = xaBeA64StreamFinishChunk(xaBeA64StreamAddFnIr(initIr, 0n, xaBeA64StreamNew(0n, null)));
  const jitSyms = (
    al_truthy(usesJitP)
      ? (() => {
        const rtData0 = xaBeA64RtDataForOpts(bcloRefsF, null);
        const defLbls = (() => {
          const __th_1 = mapPut(new Map(), "xa_bss_base", true);
          const __th_2 = xaBeA64CollectSdefsInto(nth(3n, pfxChunk), __th_1);
          const __th_3 = xaBeA64CollectChunksLbls(rtChunks, __th_2);
          return xaBeA64CollectLblsInto(rtData0, __th_3);
        })();
        return xaAirRtFilterDefinedSyms(xaAirRtJitSymsFrom(rtFnLblMap), defLbls, null);
      })()
      : null
  );
  const codeChunks = cons(pfxChunk, xaAppendFast(rtChunks, xaAppendFast(uChunks, cons(initChunk, topChunks))));
  const liveLbls = (al_truthy(usesJitP) ? null : xaBeA64CollectChunksRelLbls([pfxChunk, initChunk], rtRefs));
  const rtData = xaBeA64RtDataShaken(bcloRefsF, jitSyms, liveLbls);
  const jitNoteP = (al_truthy(usesJitP) ? xaStrInListP("xa-jit-compile", xaExportNamesFor(modf)) : null);
  return xaDwarfA64Link(modf, codeChunks, rtData, udata, jitNoteP);
}

/** Link compiled user chunks into an AArch64 ELF64 binary with no separate post-init top chunks. */
export function xaBeA64FinishElfFromUser(uChunks: unknown, cmod0c: unknown, usesJitP: unknown, bcloRefs0: unknown, rtPr: unknown, topFn: unknown, fnLblMap0: unknown): unknown {
  return xaBeA64FinishElfFromUserOpts(uChunks, null, cmod0c, usesJitP, bcloRefs0, rtPr, topFn, fnLblMap0);
}

/** Merge the top-init fused worker result into the main AArch64 fused payload while keeping its code chunks separate. */
export function xaBeA64MergeTopFused(topRes: unknown, mpl: unknown, newId: unknown): unknown {
  if ((topRes === null)) {
    return [null, nth(1n, mpl), nth(2n, mpl), nth(3n, mpl), nth(4n, mpl)];
  } else if (al_truthy(xaAirErrP(topRes))) {
    throw new Error(tail(topRes));
  } else {
    const cmod = nth(1n, mpl);
    const m2 = xaBeA64ParMergeFusedRes(
      [topRes],
      0n,
      1n,
      cmod,
      newId,
      null,
      reverse(nth(2n, mpl)),
      nth(3n, mpl),
      nth(4n, mpl),
      xaCmodXcmsyms(cmod),
      xaCmodXcmsymord(cmod),
      xaCmodXcmstrs(cmod),
      xaCmodXcmstrord(cmod),
      xaCmodXcmbigs(cmod),
      xaCmodXcmbigord(cmod),
      xaCmodXcmquos(cmod),
      xaCmodXcmdata(cmod)
    );
    if (al_truthy(xaAirErrP(m2))) {
      throw new Error(tail(m2));
    } else {
      return tail(m2);
    }
  }
}

/**
 * Select the full raw runtime for JIT, or compactly shake with full module/export/profile context,
 * returning raw `(rt-data rforms sigs lbl-map)` so workers lower and compile in one fused parallel wave.
 */
// local
function xaBeA64ElfRtPlanExt(usesJitP: unknown, refs: unknown, uAll: unknown, roots: unknown, bcloRefs: unknown, cmod: unknown, cliMainP: unknown, daemonP: unknown): unknown {
  if (al_truthy(usesJitP)) {
    return xaAirRtFullRawAndLblMapFor("aarch64");
  } else {
    const extraRoots = (al_truthy(cliMainP) ? roots : xaAirM4bUnbackedJitRoots(refs, bcloRefs, roots, true));
    const allZeroP = ((!al_truthy(cliMainP)) ? xaAirM4bExportsAllZeroP(cmod) : null);
    const hasReplP = ((!al_truthy(cliMainP)) ? xaAirM4bExportsHasReplStepP(cmod) : null);
    const alts = xaAirRtCompactElfAltsExt(refs, uAll, extraRoots, daemonP, cmod, cliMainP, allZeroP, hasReplP);
    const linkMode = cons(sym("compact"), alts);
    const raw = xaAirRtShakenRawFromRefsOpts("aarch64", refs, extraRoots, linkMode, null);
    const names = xaAirRtRformNamesMap(nth(1n, raw), new Map());
    if ((al_truthy(xaSbHasP("rt_b_xa_jit_sandbox_isolated", names)) &&
      (!(al_truthy(xaSbHasP("rt_sandbox_worker_main", names)))))) {
      return xaAirRtShakenRawFromRefsOpts(
        "aarch64",
        refs,
        cons("rt_sandbox_worker_main", extraRoots),
        linkMode,
        null
      );
    } else {
      return raw;
    }
  }
}

/**
 * Select the full raw runtime for JIT. Otherwise trim routines and data, preserving the diagnostics
 * of unbacked JIT calls and adding a worker entry only if its launching routine is reachable.
 */
// local
function xaBeA64ElfRtPlan(usesJitP: unknown, refs: unknown, roots: unknown, bcloRefs: unknown, daemonP: unknown): unknown {
  return xaBeA64ElfRtPlanExt(usesJitP, refs, null, roots, bcloRefs, null, null, daemonP);
}

/**
 * End-to-end Linux AArch64 static ELF64 compiler from Alien AST forms (fused parallel pipeline for >=64 defs)
 * honoring `--profile` (per-function fids, no inlining), `--check-contracts`, and `--trace`.
 */
/** @caps (!jit !io !try) */
export function xaBeA64BuildElfFromAirOpts(forms: unknown, capsStr: unknown, shk: unknown, prof: unknown, pure: unknown, o2: unknown, contracts: unknown, traceFn: unknown): unknown {
  return xaBeA64BuildElfFromCmod(xaBeA64CmodWithDotprod(
    xaBeA64CmodWithLse(
      xaAirPrepCmodOpts(forms, capsStr, shk, prof, pure, o2, contracts, traceFn, true),
      xaBeA64CliLseP()
    ),
    xaBeA64CliDotprodP()
  ), prof);
}

/**
 * Compile the prepared module `cmod` (profiling with `prof`) into a Linux AArch64 static ELF64 image, through the
 * fused parallel pipeline for >=64 definitions.
 */
/** @caps (!jit !io !try) */
export function xaBeA64BuildElfFromCmod(cmod: unknown, prof: unknown): unknown {
  return xaBeA64BuildElfFromCmodTgt(xaBeA64CmodWithTgt(cmod), prof);
}

/**
 * `cmod` naming the AArch64 Linux target when its options name none, so target checks made while lowering (such as
 * the raw `f64` argument register budget of xa-air-l-rcc-fp-cap) see the ISA being compiled.
 */
export function xaBeA64CmodWithTgt(cmod: unknown): unknown {
  const mo = xaCmodMtOpts(cmod);
  if ((pairp(mo) && (!(nth(0n, mo) === null)))) {
    return cmod;
  } else {
    return xaCmodSetCflags(
      cmod,
      xaCflagsWithMt(
        xaCmodCflags(cmod),
        cons(xaTgtLookup("aarch64-linux"), (pairp(mo) ? tail(mo) : [null, null, "", 0n, 0n]))
      )
    );
  }
}

/** Worker of `xa-be-a64-build-elf-from-cmod` on a module that names its target. */
/** @caps (!jit !io !try) */
export function xaBeA64BuildElfFromCmodTgt(cmod0: unknown, prof: unknown): unknown {
  const verifyIr = xaCliVerifyIrP();
  const topFn = xaAirPickTopFn(xaCmodXcmfuns(cmod0), 0n);
  const nF0 = al_wrap((xaListLen(xaCmodXcmfunord(cmod0)) + xaListLen(xaCmodXcmtops(cmod0))));
  const fnLblMap0 = xaAirBuildFnLblMap(cmod0, topFn);
  const sb = xaCmodSandboxP(cmod0);
  const bcloTbl = xaAirRtBcloTable();
  if (((!(al_eq(prof, sym("o0")))) &&
    (verifyIr === null) &&
    (sb === null) &&
    (nF0 >= 64n) &&
    (xaAirWproofModuleProposalsP(cmod0) === null))) {
    const sr = xaAirLScanCmod(cmod0, topFn, null);
    if (al_truthy(xaAirErrP(sr))) {
      throw new Error(tail(sr));
    } else {
      const fnLblMapp = xaAirAddScanDefLbls(sr, fnLblMap0);
      const fnSigs = nth(0n, tail(sr));
      const dSp = xaAirSplitTopDefs(nth(1n, tail(sr)), topFn, null, null);
      const defs = head(dSp);
      const topDefs = tail(dSp);
      const nDefs = xaListLen(defs);
      const nworkers = ((nF0 >= 160n) ? 8n : 4n);
      const qd = al_div(nDefs, nworkers);
      const rd = al_mod(nDefs, nworkers);
      const cmodp = xaParPreinternLoop(xaCmodXcmtops(cmod0), xaParPreinternDefuns(xaCmodXcmfunord(cmod0), cmod0));
      const cmodw = xaBeA64CmodChunkInit(cmodp, 0n);
      const id0 = xaCmodXcmid(cmodp);
      const svM = xaBeA64ComputeAstSvLbls(defs, fnSigs, fnLblMapp);
      const tasks = xaBeA64SplitFusedChunksLoop(
        defs,
        0n,
        nworkers,
        qd,
        rd,
        id0,
        cmodw,
        fnSigs,
        fnLblMapp,
        topFn,
        prof,
        svM,
        null
      );
      const resVec = pmapVec(xaBeA64ParFusedChunk, tasks);
      const topRes = (
        (topDefs === null)
          ? null
          : xaBeA64ParFusedChunk(
            [
              nworkers,
              (id0 + ((nworkers + 1n) * 10000000n)),
              ((nworkers + 1n) * 1000000n),
              topDefs,
              cmodw,
              fnSigs,
              fnLblMapp,
              topFn,
              prof,
              svM
            ]
          )
      );
      const newId = (id0 + ((nworkers + 2n) * 10000000n));
      const mres = xaBeA64ParMergeFusedRes(
        resVec,
        0n,
        nworkers,
        cmodp,
        newId,
        null,
        null,
        null,
        null,
        xaCmodXcmsyms(cmodp),
        xaCmodXcmsymord(cmodp),
        xaCmodXcmstrs(cmodp),
        xaCmodXcmstrord(cmodp),
        xaCmodXcmbigs(cmodp),
        xaCmodXcmbigord(cmodp),
        xaCmodXcmquos(cmodp),
        xaCmodXcmdata(cmodp)
      );
      const mpl0 = (al_truthy(xaAirErrP(mres)) ? (() => { throw new Error(tail(mres)); })() : tail(mres));
      const mpl = xaBeA64MergeTopFused(topRes, mpl0, newId);
      const uChunks = nth(0n, mpl0);
      const topChunks = nth(0n, mpl);
      const cmod0c = nth(1n, mpl);
      const uRefs = nth(2n, mpl);
      const bcloRefs0 = nth(3n, mpl);
      const usesJitP = nth(4n, mpl);
      const bcloFlbls = xaBeA64CollectBcloFlbls(bcloRefs0, bcloTbl, null);
      const cliMainP = xaAirM4bMainExportP(cmod0c);
      const erPr = xaBeA64ExtraRootsCompact(cmod0c, uRefs, bcloRefs0, bcloFlbls, usesJitP, cliMainP);
      const rtPr = xaBeA64ElfRtPlanExt(usesJitP, uRefs, tail(erPr), head(erPr), bcloRefs0, cmod0c, cliMainP, xaAirM4bDaemonExportP(cmod0c));
      return xaBeA64FinishElfFromUserOpts(uChunks, topChunks, cmod0c, usesJitP, bcloRefs0, rtPr, topFn, fnLblMapp);
    }
  } else {
    const lr = xaAirLLowerModCmodOpts(cmod0, topFn, ["module", true, null]);
    const hmod0 = (al_truthy(xaAirErrP(lr)) ? (() => { throw new Error(tail(lr)); })() : tail(lr));
    const hmod = xaObjAddFnAttrMod(hmod0, "tgt-a64");
    const modData = xaAirModData(hmod);
    const dataMap = xaBeA64BuildDataMapLoop(modData, new Map());
    const o0P = al_eq(prof, sym("o0"));
    const profReal = (al_truthy(o0P) ? null : prof);
    const noInl = (
      al_truthy(o0P)
        ? o0P
        : (al_bool((!(profReal === null))) || al_bool((!(xaCmodTraceFn(cmod0) === null))))
    );
    const lmod = xaAirOptCompileHmodOpts(o0P, hmod, noInl);
    const _verify = (al_truthy(verifyIr) ? xaAirM4bVerifyUser(lmod) : true);
    const lfuncs0 = xaAirModFuncs(lmod);
    const fnLblMap = xaAirRegLiftedLamsLoop(lfuncs0, fnLblMap0, 0n);
    const lamDacc = xaAirEmitLamClosLoop(lfuncs0, fnLblMap, topFn, xaCmodXcmfuns(cmod0), xaCmodXcmdata(cmod0));
    const cmod0b = xaBeA64CmodSetData(cmod0, lamDacc);
    const cmod0p = xaAirPreinternDataLoop(modData, cmod0b);
    const lfuncs = (
      (profReal === null)
        ? lfuncs0
        : xaAirAttachProfFidsLoop(lfuncs0, xaCmodXcmfuns(cmod0p), topFn, null)
    );
    const fSp = xaAirSplitTopFn(lfuncs, topFn, xaCmodXcmfuns(cmod0p), null, null);
    const uNhr = xaBeA64UserNhrFns(head(fSp), cmod0p);
    const uRes = xaBeA64CompileModPackedParNhr(head(fSp), fnLblMap, dataMap, cmod0p, null, verifyIr, uNhr);
    const uPl = (al_truthy(xaAirErrP(uRes)) ? (() => { throw new Error(tail(uRes)); })() : tail(uRes));
    const uChunks = nth(0n, uPl);
    const cmod0c1 = nth(1n, uPl);
    const tRes = (
      (tail(fSp) === null)
        ? xaAirOk([null, cmod0c1])
        : xaBeA64CompileModPackedParNhr(tail(fSp), fnLblMap, dataMap, cmod0c1, null, verifyIr, uNhr)
    );
    const tPl = (al_truthy(xaAirErrP(tRes)) ? (() => { throw new Error(tail(tRes)); })() : tail(tRes));
    const topChunks = nth(0n, tPl);
    const cmod0c = nth(1n, tPl);
    const bcloRefs0 = xaAirRtCollectBcloRefs(lmod, cmod0c);
    const refs = xaAirRtShakeScanModFns(xaAirModFuncs(lmod), null);
    const usesJitP = al_or(
      xaAirRtAnyJitFnP(xaAirModFuncs(lmod)),
      () => al_or(xaAirM4bAnyFullRuntimeRefP(refs), () => xaAirM4bAnyFullRuntimeRefP(bcloRefs0))
    );
    const bcloFlbls = xaBeA64CollectBcloFlbls(bcloRefs0, bcloTbl, null);
    const cliMainP = xaAirM4bMainExportP(cmod0c);
    const erPr = xaBeA64ExtraRootsCompact(cmod0c, refs, bcloRefs0, bcloFlbls, usesJitP, cliMainP);
    const rtPr = xaBeA64ElfRtPlanExt(usesJitP, refs, tail(erPr), head(erPr), bcloRefs0, cmod0c, cliMainP, xaAirM4bDaemonExportP(cmod0c));
    return xaBeA64FinishElfFromUserOpts(uChunks, topChunks, cmod0c, usesJitP, bcloRefs0, rtPr, topFn, fnLblMap);
  }
}

/** Default-option AArch64 AIR ELF64 build (no profiling, contracts, or tracing). */
/** @caps (!jit !io !try) */
export function xaBeA64BuildElfFromAir(forms: unknown, capsStr: unknown, shk: unknown, pure: unknown, o2: unknown): unknown {
  return xaBeA64BuildElfFromAirOpts(forms, capsStr, shk, null, pure, o2, null, null);
}

/** Compile Alien AST forms to a packed Linux AArch64 ELF64 image with default full-caps, shaken, pure settings. */
/** @caps (!jit !io !try) */
export function xaBeA64CompileElfPacked(forms: unknown): unknown {
  return xaBeA64BuildElfFromAir(forms, "all", true, true, null);
}

/**
 * Compile the trusted `tools/xa_eval_ext.aln` evaluator into a packed Linux AArch64 ELF64 binary with the host actor
 * stash ops (`__xa_recv_stash_take` / `__xa_recv_stash_put`) admitted; every other source keeps rejecting them.
 */
/** @caps (!jit !io !try) */
export function xaBeA64CompileElfEval(forms: unknown): unknown {
  const tcMode = (al_truthy(xaCliNoTypecheckP()) ? true : (al_truthy(xaCliStrictTypesP()) ? sym("strict") : null));
  return xaBeA64BuildElfFromCmod(xaBeA64CmodWithDotprod(
    xaBeA64CmodWithLse(
      xaAirPrepCmodCore(forms, "all", true, null, true, null, null, null, true, tcMode, null, true, null),
      xaBeA64CliLseP()
    ),
    xaBeA64CliDotprodP()
  ), null);
}

/** Read an `.aln` source file, compile it to a standalone Linux AArch64 ELF64 binary, and write it to disk. */
/** @caps (!jit !fs !io !try) */
export function xaBeA64CompileToElfFile(alnPath: unknown, outElfPath: unknown): unknown {
  const src = readFile(alnPath);
  const forms = xaStdParseLisp(src);
  const packed = xaBeA64BuildElfFromAir(forms, "all", true, true, null);
  return xaWriteElfRaw(outElfPath, packed);
}

/** Build a fast lookup map from host runtime symbol names to absolute 64-bit addresses for JIT linking. */
export function xaBeA64JitExtTbl(symalist: unknown, tbl: unknown): unknown {
  if ((symalist === null)) {
    return tbl;
  } else {
    const ent = head(symalist);
    return xaBeA64JitExtTbl(tail(symalist), mapPut(tbl, head(ent), tail(ent)));
  }
}

/** Look up an external host runtime symbol address in `ext-tbl`, erroring if unresolved. */
export function xaBeA64JitLookupExt(sym_2: unknown, extTbl: unknown): unknown {
  const hit = (extTbl.get(sym_2) ?? null);
  if ((hit === null)) {
    throw new Error(("Unknown AArch64 JIT symbol: " + al_str(sym_2)));
  } else {
    return hit;
  }
}

/** Emit a fixed `movz`/`movk` sequence materializing a 48/64-bit absolute host address into `rd`. */
export function xaBeA64JitEmitMov64Onto(rd: unknown, addr: unknown, acc: unknown): unknown {
  const w0 = (addr & 65535n);
  const w1 = ((addr >> 16n) & 65535n);
  const w2 = ((addr >> 32n) & 65535n);
  const w3 = ((addr >> 48n) & 65535n);
  const a1 = (() => {
    const __th_1 = acc;
    const __th_2 = cons([sym("movz"), rd, w0, 0n], __th_1);
    const __th_3 = cons([sym("movk"), rd, w1, 1n], __th_2);
    return cons([sym("movk"), rd, w2, 2n], __th_3);
  })();
  if ((w3 === 0n)) {
    return a1;
  } else {
    return cons([sym("movk"), rd, w3, 3n], a1);
  }
}

/** Deduplicate and append a `movz/movk x16, #addr; br x16` trampoline veneer for out-of-range JIT calls/branches. */
export function xaBeA64JitAddVeneer(sym_2: unknown, extTbl: unknown, nextId: unknown, venMap: unknown, venRev: unknown): unknown {
  const hit = (venMap.get(sym_2) ?? null);
  if ((!(hit === null))) {
    return [hit, nextId, venMap, venRev];
  } else {
    const addr = xaBeA64JitLookupExt(sym_2, extTbl);
    const vlbl = (".Ljit_ven_" + al_str(nextId));
    const vforms = xaBeA64JitEmitMov64Onto(16n, addr, [[sym("lbl"), vlbl]]);
    const vforms2 = cons([sym("br"), 16n], vforms);
    return [vlbl, al_wrap((nextId + 1n)), mapPut(venMap, sym_2, vlbl), xaAppendFast(vforms2, venRev)];
  }
}

/** Rewrite external branches in JIT code to target local veneers and external `adr-lbl` to absolute 64-bit loads. */
export function xaBeA64JitRewriteCode(forms: unknown, localLbls: unknown, extTbl: unknown, nextId: unknown, venMap: unknown, venRev: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return xaAppendFast(reverse(acc), reverse(venRev));
  } else {
    const ins = head(forms);
    const op = head(ins);
    if (((al_eq(op, sym("bl")) || al_eq(op, sym("b"))) && (!(localLbls.has(nth(1n, ins)))))) {
      const vr = xaBeA64JitAddVeneer(nth(1n, ins), extTbl, nextId, venMap, venRev);
      return xaBeA64JitRewriteCode(tail(forms), localLbls, extTbl, nth(1n, vr), nth(2n, vr), nth(3n, vr), cons([op, nth(0n, vr)], acc));
    } else if (((al_eq(op, sym("bcond")) ||
        al_eq(op, sym("bcond-far")) ||
        al_eq(op, sym("cbz")) ||
        al_eq(op, sym("cbnz")) ||
        al_eq(op, sym("cbz-far")) ||
        al_eq(op, sym("cbnz-far"))) &&
      (!(localLbls.has(nth(2n, ins)))))) {
      const vr = xaBeA64JitAddVeneer(nth(2n, ins), extTbl, nextId, venMap, venRev);
      return xaBeA64JitRewriteCode(tail(forms), localLbls, extTbl, nth(1n, vr), nth(2n, vr), nth(3n, vr), cons([op, nth(1n, ins), nth(0n, vr)], acc));
    } else if (((al_eq(op, sym("tbz")) ||
        al_eq(op, sym("tbnz")) ||
        al_eq(op, sym("tbz-far")) ||
        al_eq(op, sym("tbnz-far"))) &&
      (!(localLbls.has(nth(3n, ins)))))) {
      const vr = xaBeA64JitAddVeneer(nth(3n, ins), extTbl, nextId, venMap, venRev);
      return xaBeA64JitRewriteCode(tail(forms), localLbls, extTbl, nth(1n, vr), nth(2n, vr), nth(3n, vr), cons([op, nth(1n, ins), nth(2n, ins), nth(0n, vr)], acc));
    } else if ((al_eq(op, sym("adr-lbl")) && (!(localLbls.has(nth(2n, ins)))))) {
      const addr = xaBeA64JitLookupExt(nth(2n, ins), extTbl);
      const acc1 = xaBeA64JitEmitMov64Onto(nth(1n, ins), addr, acc);
      return xaBeA64JitRewriteCode(tail(forms), localLbls, extTbl, nextId, venMap, venRev, acc1);
    } else if ((al_eq(op, sym("adr-lbl-add")) && (!(localLbls.has(nth(2n, ins)))))) {
      const addr = (xaBeA64JitLookupExt(nth(2n, ins), extTbl) + nth(3n, ins));
      const acc1 = xaBeA64JitEmitMov64Onto(nth(1n, ins), addr, acc);
      return xaBeA64JitRewriteCode(tail(forms), localLbls, extTbl, nextId, venMap, venRev, acc1);
    } else if ((al_eq(op, sym("adr-ldr-x")) && (!(localLbls.has(nth(2n, ins)))))) {
      const rt = nth(1n, ins);
      const addr = xaBeA64JitLookupExt(nth(2n, ins), extTbl);
      const acc1 = cons([sym("ldr-x"), rt, rt, 0n], xaBeA64JitEmitMov64Onto(rt, addr, acc));
      return xaBeA64JitRewriteCode(tail(forms), localLbls, extTbl, nextId, venMap, venRev, acc1);
    } else if ((al_eq(op, sym("adr-str-x")) && (!(localLbls.has(nth(3n, ins)))))) {
      const rt = nth(1n, ins);
      const rd = nth(2n, ins);
      const addr = xaBeA64JitLookupExt(nth(3n, ins), extTbl);
      const acc1 = cons([sym("str-x"), rt, rd, 0n], xaBeA64JitEmitMov64Onto(rd, addr, acc));
      return xaBeA64JitRewriteCode(tail(forms), localLbls, extTbl, nextId, venMap, venRev, acc1);
    } else {
      return xaBeA64JitRewriteCode(tail(forms), localLbls, extTbl, nextId, venMap, venRev, cons(ins, acc));
    }
  }
}

/** Resolve external `addr`/`u64-lbl` relocations in JIT data forms to absolute `u64` host addresses. */
export function xaBeA64JitRewriteData(forms: unknown, localLbls: unknown, extTbl: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return reverse(acc);
  } else {
    const form = head(forms);
    const op = head(form);
    if (((al_eq(op, sym("addr")) || al_eq(op, sym("u64-lbl"))) && (!(localLbls.has(nth(1n, form)))))) {
      const addr = xaBeA64JitLookupExt(nth(1n, form), extTbl);
      const addend = ((xaListLen(form) >= 3n) ? nth(2n, form) : 0n);
      return xaBeA64JitRewriteData(tail(forms), localLbls, extTbl, cons([sym("u64"), (addr + addend)], acc));
    } else {
      return xaBeA64JitRewriteData(tail(forms), localLbls, extTbl, cons(form, acc));
    }
  }
}

/**
 * Assemble and relocate AArch64 code and data into an in-process W^X JIT image at `jitvbase`
 * (64KiB-aligned RX code + RW data, returning entry/export/global addresses and packed bytes).
 */
export function xaBeA64EmitJit(codeForms: unknown, dataForms: unknown, extTbl: unknown, jitvbase: unknown): unknown {
  const localLbls = xaBeA64CollectLblsInto(dataForms, xaBeA64CollectLblsInto(codeForms, new Map()));
  const codeForms2 = xaBeA64JitRewriteCode(codeForms, localLbls, extTbl, 0n, new Map(), null, null);
  const dataForms2 = xaBeA64JitRewriteData(dataForms, localLbls, extTbl, null);
  const cinfo = xaBeA64LayoutCodeFixpoint(codeForms2, 0n, jitvbase);
  const codeend = nth(0n, cinfo);
  const tbl1 = nth(1n, cinfo);
  const wcode = nth(2n, cinfo);
  const dataoff = xaBeA64AlignUp(codeend, 65536n);
  const datavaddr = (jitvbase + dataoff);
  const dlay = xaBeA64LayoutLoop(dataForms2, 0n, datavaddr, null, tbl1);
  const datasz = head(dlay);
  const tbl2 = tail(dlay);
  const initaddr = xaBeA64LookupLbl("xa_init_program", tbl2, true);
  const expaddr = xaBeA64LookupLbl("xa_exports_table", tbl2, null);
  const gsaddr = xaBeA64LookupLbl("xa_user_globals_start", tbl2, null);
  const geaddr = xaBeA64LookupLbl("xa_user_globals_end", tbl2, null);
  const r1 = xaBeA64EncodeLoop(wcode, 0n, jitvbase, tbl2, null);
  const padlen = (dataoff - codeend);
  const r2 = xaPushZerosRaw(padlen, r1);
  const r3 = xaBeA64EncodeLoopEx(dataForms2, 0n, datavaddr, tbl2, null, r2);
  const chunks = reverse(r3);
  const totbytes = (dataoff + datasz);
  return [totbytes, dataoff, initaddr, expaddr, gsaddr, geaddr, chunks];
}

/**
 * `(qid . cm)` for the quote of data label `lbl`: one shared quote per `vec` or finite `f64` label so out-of-line
 * and every inlined `h.const` load the same `eq`-identical object; `pair`/`map` data get one per reference.
 */
export function xaBeA64DataQuote(kind: unknown, lbl: unknown, payload: unknown, cm: unknown): unknown {
  if ((al_equal(kind, "vec") ||
    (al_equal(kind, "f64") &&
      f64p(payload) &&
      (xaBeA64FloatSpecialBits(f64ToStr(payload)) === null)))) {
    const hit = xaCmodQuoteLblGet(lbl, payload, cm);
    if ((hit === null)) {
      return xaCmodAddQuoteLbl(lbl, payload, xaBeA64NormQval(payload), cm);
    } else {
      return cons(hit, cm);
    }
  } else {
    return xaCmodAddQuote(xaBeA64NormQval(payload), cm);
  }
}

/** Lower a prepared `cmod` through AIR to AArch64 IR and emit a relocated in-process W^X JIT image. */
export function xaBeA64CompileJitFromCmod(cmod0: unknown, symalist: unknown, jitvbase: unknown): unknown {
  const topFn = xaAirPickTopFn(xaCmodXcmfuns(cmod0), 0n);
  const fnLblMap0 = xaAirBuildFnLblMap(cmod0, topFn);
  const lr = xaAirLLowerModCmodOpts(cmod0, topFn, ["jit", true, null]);
  const hmod = (al_truthy(xaAirErrP(lr)) ? (() => { throw new Error(tail(lr)); })() : tail(lr));
  const modData = xaAirModData(hmod);
  const dataMap = xaBeA64BuildDataMapLoop(modData, new Map());
  const sb = xaCmodSandboxP(cmod0);
  const lmod = (al_truthy(sb) ? xaAirOptVerifyHmod(true, hmod) : xaAirOptCompileHmod(null, hmod));
  const lfuncs = xaAirModFuncs(lmod);
  const fnLblMap = xaAirRegLiftedLamsLoop(lfuncs, fnLblMap0, 0n);
  const lamDacc = xaAirEmitLamClosLoop(lfuncs, fnLblMap, topFn, xaCmodXcmfuns(cmod0), xaCmodXcmdata(cmod0));
  const cmod0b = xaBeA64CmodSetData(cmod0, lamDacc);
  const fSp = xaAirSplitTopFn(lfuncs, topFn, xaCmodXcmfuns(cmod0b), null, null);
  const uRes = (
    al_truthy(sb)
      ? xaBeA64CompileModLoopOpts(head(fSp), fnLblMap, dataMap, cmod0b, null, true, null)
      : xaBeA64CompileModPar(head(fSp), fnLblMap, dataMap, cmod0b, null, null)
  );
  const uPl = (al_truthy(xaAirErrP(uRes)) ? (() => { throw new Error(tail(uRes)); })() : tail(uRes));
  const uIrs = nth(0n, uPl);
  const cmod0c1 = xaBeA64CmodResetCode(nth(1n, uPl));
  const tRes = ((tail(fSp) === null) ? xaAirOk([null, cmod0c1]) : (al_truthy(sb) ? xaBeA64CompileModLoopOpts(tail(fSp), fnLblMap, dataMap, cmod0c1, null, true, null) : xaBeA64CompileModPar(tail(fSp), fnLblMap, dataMap, cmod0c1, null, null)));
  const tPl = (al_truthy(xaAirErrP(tRes)) ? (() => { throw new Error(tail(tRes)); })() : tail(tRes));
  const topIrs = nth(0n, tPl);
  const cmod0c = xaBeA64CmodResetCode(nth(1n, tPl));
  const ipr = xaBeA64InitProgramIrAs("xa_init_program", null, cmod0c, topFn, fnLblMap);
  const modf = head(ipr);
  const initIr = tail(ipr);
  const codeForms = reverse(xaBeA64FlattenIrs(topIrs, xaRevPrepend(initIr, xaBeA64FlattenIrs(uIrs, null))));
  const udata = xaBeA64X86dataToA64Loop(xaBuildUserData(modf), null);
  const extTbl = xaBeA64JitExtTbl(symalist, new Map());
  return xaBeA64EmitJit(codeForms, udata, extTbl, jitvbase);
}

/**
 * Compile raw Alien AST forms (with macro/std expansion and type inference) into an in-process AArch64 JIT image.
 * The scan takes the already expanded forms as is, like the x86-64 JIT (no second macro expansion).
 */
/** @caps (!jit !io !try) */
export function xaBeA64CompileJit(forms: unknown, symalist: unknown, jitvbase: unknown): unknown {
  const upm = xaExpandUserMacrosPm(forms, null, null);
  const uforms = head(upm);
  const mforms = xaModLocalizeGenPrivs(
    xaPrepFormsWith(uforms, al_or(xaFormsUseStdP([uforms]), () => xaAirRestApplyPlpP(uforms))),
    tail(upm)
  );
  const noTc = xaCliNoTypecheckP();
  const strictTc = xaCliStrictTypesP();
  const mod0a = xaCmodNew();
  const mod0 = (
    (al_truthy(noTc) || al_truthy(strictTc))
      ? xaCmodSetO2(mod0a, [null, null, null, xaCflagsWithTc(null, noTc, strictTc)])
      : mod0a
  );
  const mod1r = xaScanTopLoopPre(mforms, mod0);
  const _ffi = xaFfiValidateMod(mod1r);
  const mod1 = xaRstlLowerCmod(mod1r);
  const mod1s = xaShakeMod(xaCheckUniqueMod(xaCheckFnCapsMod(xaCheckJitExportUniq(mod1), null)), null);
  const mod1f = xaInferFixparams(mod1s);
  const mod1ty = xaInferTypesMod(mod1f);
  return xaBeA64CompileJitFromCmod(mod1ty, symalist, jitvbase);
}

/**
 * Validate AST depth/purity/capabilities and compile untrusted forms into a fuel-checked AArch64 sandbox JIT image.
 * Macros expand once, under the node budget, and the scan takes that output as is (as on x86-64); the defmacro
 * expander's scratch unit compiles only the functions its walker and user macros reach (`xa-umac-scratch-shake`) and
 * calls shadowed builtins from its generated code by their `__xa_b_` aliases (`xa-umac-shield-forms`).
 */
/** @caps !io */
export function xaBeA64CompileJitSandbox(forms0: unknown, symalist: unknown, jitvbase: unknown, caps: unknown): unknown {
  const forms = xaNormVecLits(forms0);
  const mscratch = xaMacroScratchCapsP(caps);
  const _dchk = (al_truthy(mscratch) ? true : xaSbxCheckDepth(forms));
  const _chk = xaCheckNoInternalOps(forms);
  const _pchk = xaCheckPureSyntax(forms);
  const _sbok = (al_truthy(mscratch) ? true : xaSbValidateAst(forms));
  const _nchk = xaModChkNestedModimp(forms);
  const mforms = (al_truthy(xaModHasFormsP(forms)) ? xaExpandModules(forms) : forms);
  const _nomac = (
    al_truthy(xaUmacHasDefmacroP(mforms))
      ? (() => { throw new Error("defmacro is not supported inside xa-jit-sandbox; pre-expand macros first"); })()
      : true
  );
  const expanded = xaExpandMacrosLim(mforms, (al_truthy(mscratch) ? 0n : 20000n));
  const _dchk2 = (al_truthy(mscratch) ? true : xaSbxCheckDepth(expanded));
  const _nstd = xaSbCheckNoStdRedef(expanded);
  const snames = xaPrepShadowNames(expanded, null);
  const uforms = ((al_truthy(mscratch) && (!(snames === null))) ? xaUmacShieldForms(expanded, snames) : expanded);
  const stdforms = xaPrepStdFormsSn(snames);
  const pforms = xaAppendFast(stdforms, uforms);
  const cspec = xaSandboxCapsSpec(caps);
  const cf = xaCflagsWithTc([null, cspec, true], xaCliNoTypecheckDirectP(), xaCliStrictTypesDirectP());
  const mod0a = xaCmodNew();
  const mod0 = xaCmodWithV(mod0a, mapPut(mapPut(tail(tail(tail(mod0a))), 20n, true), 21n, [null, null, null, cf]));
  const mod1 = xaRstlLowerCmod(xaScanTopLoopPre(pforms, mod0));
  const mod1u = xaCheckUniqueMod(xaCheckFnCapsMod(xaCheckJitExportUniq(mod1), true));
  const mod1s = (al_truthy(mscratch) ? xaUmacScratchShake(mod1u, uforms, stdforms) : xaShakeMod(mod1u, null));
  const mod1c = xaCheckCapsMod(xaCheckFnCapsMod(mod1s, true));
  const mod1f = xaInferFixparams(mod1c);
  const mod1ty = xaInferTypesMod(mod1f);
  return xaBeA64CompileJitFromCmod(mod1ty, symalist, jitvbase);
}

/**
 * Pre-widen conditional branches targeting external symbols to `*-far` and expand fused `adr-*` ops
 * so XAO1 only emits standard 26-bit branch and `TEXT_REL_A64_ADR21` relocations.
 */
export function xaBeA64XaoWidenExtBcond(forms: unknown, localLbls: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return reverse(acc);
  } else {
    const ins = head(forms);
    const op = head(ins);
    if (al_eq(op, sym("adr-lbl-add"))) {
      return xaBeA64XaoWidenExtBcond(tail(forms), localLbls, cons(
        [sym("add-i"), nth(1n, ins), nth(1n, ins), nth(3n, ins)],
        cons([sym("adr-lbl"), nth(1n, ins), nth(2n, ins)], acc)
      ));
    } else if (al_eq(op, sym("adr-ldr-x"))) {
      return xaBeA64XaoWidenExtBcond(tail(forms), localLbls, cons(
        [sym("ldr-x"), nth(1n, ins), nth(1n, ins), 0n],
        cons([sym("adr-lbl"), nth(1n, ins), nth(2n, ins)], acc)
      ));
    } else if (al_eq(op, sym("adr-str-x"))) {
      return xaBeA64XaoWidenExtBcond(tail(forms), localLbls, cons(
        [sym("str-x"), nth(1n, ins), nth(2n, ins), 0n],
        cons([sym("adr-lbl"), nth(2n, ins), nth(3n, ins)], acc)
      ));
    } else {
      const nins = (((al_eq(op, sym("bcond")) || al_eq(op, sym("cbz")) || al_eq(op, sym("cbnz"))) &&
        (!(localLbls.has(nth(2n, ins))))) ? [
        (() => {
          switch (op) {
            case sym("bcond"):
            {
              return sym("bcond-far");
            }
            case sym("cbz"):
            {
              return sym("cbz-far");
            }
            default:
            {
              return sym("cbnz-far");
            }
          }
        })(),
        nth(1n, ins),
        nth(2n, ins)
      ] : (((al_eq(op, sym("tbz")) || al_eq(op, sym("tbnz"))) && (!(localLbls.has(nth(3n, ins))))) ? [
        (al_eq(op, sym("tbz")) ? sym("tbz-far") : sym("tbnz-far")),
        nth(1n, ins),
        nth(2n, ins),
        nth(3n, ins)
      ] : ins));
      return xaBeA64XaoWidenExtBcond(tail(forms), localLbls, cons(nins, acc));
    }
  }
}

/** Encode `bcond-far` for XAO1 `.text`, emitting a `TEXT_REL_A64_JUMP26` relocation when the target is external. */
export function xaBeA64EncTextXaoBcondFar(cc: unknown, sym_2: unknown, pos: unknown, tbl: unknown, chs: unknown, rels: unknown): unknown {
  if (tbl.has(sym_2)) {
    const ws = xaBeA64BcondFarWords(cc, sym_2, pos, tbl);
    return [cons(xaPkU32(tail(ws)), cons(xaPkU32(head(ws)), chs)), rels];
  } else {
    const c = xaBeA64CcCode(cc);
    if ((c >= 14n)) {
      return [
        cons(xaPkU32(3573751839n), cons(xaPkU32(335544320n), chs)),
        cons(["TEXT_REL_A64_JUMP26", pos, sym_2], rels)
      ];
    } else {
      const inv = xaBeA64CcCode(xaBeA64InvertCc(cc));
      const w0 = xaBeA64U32((1409286144n | (al_wrap((2n << 5n)) | inv)));
      return [
        cons(xaPkU32(335544320n), cons(xaPkU32(w0), chs)),
        cons(["TEXT_REL_A64_JUMP26", (pos + 4n), sym_2], rels)
      ];
    }
  }
}

/** Encode `cbz-far`/`cbnz-far` for XAO1 `.text`, emitting a `TEXT_REL_A64_JUMP26` relocation when external. */
export function xaBeA64EncTextXaoCbzFar(isNz: unknown, rt: unknown, sym_2: unknown, pos: unknown, tbl: unknown, chs: unknown, rels: unknown): unknown {
  if (tbl.has(sym_2)) {
    const ws = xaBeA64CbzFarWords(isNz, rt, sym_2, pos, tbl);
    return [cons(xaPkU32(tail(ws)), cons(xaPkU32(head(ws)), chs)), rels];
  } else {
    const invBase = (al_truthy(isNz) ? 3019898880n : 3036676096n);
    const r = xaBeA64ChkReg31(rt, "cbz rt");
    const w0 = xaBeA64U32((invBase | (al_wrap((2n << 5n)) | r)));
    return [
      cons(xaPkU32(335544320n), cons(xaPkU32(w0), chs)),
      cons(["TEXT_REL_A64_JUMP26", (pos + 4n), sym_2], rels)
    ];
  }
}

/** Encode `tbz-far`/`tbnz-far` for XAO1 `.text`, emitting a `TEXT_REL_A64_JUMP26` relocation when external. */
export function xaBeA64EncTextXaoTbzFar(isNz: unknown, rt: unknown, bit: unknown, sym_2: unknown, pos: unknown, tbl: unknown, chs: unknown, rels: unknown): unknown {
  if (tbl.has(sym_2)) {
    const ws = xaBeA64TbzFarWords(isNz, rt, bit, sym_2, pos, tbl);
    return [cons(xaPkU32(tail(ws)), cons(xaPkU32(head(ws)), chs)), rels];
  } else {
    const invBase = (al_truthy(isNz) ? 905969664n : 922746880n);
    const b = xaBeA64ChkU(bit, 63n, "tbz bit");
    const b5 = (b >> 5n);
    const b40 = (b & 31n);
    const r = xaBeA64ChkReg31(rt, "tbz rt");
    const w0 = xaBeA64U32((invBase | (al_wrap((b5 << 31n)) | (al_wrap((b40 << 19n)) | (al_wrap((2n << 5n)) | r)))));
    return [
      cons(xaPkU32(335544320n), cons(xaPkU32(w0), chs)),
      cons(["TEXT_REL_A64_JUMP26", (pos + 4n), sym_2], rels)
    ];
  }
}

/** Encode AArch64 code forms into XAO1 `.text` chunks, collecting string symbol defs and CALL26/JUMP26/ADR21 relocs. */
export function xaBeA64EncTextXaoLoop(forms: unknown, pos: unknown, tbl: unknown, chs: unknown, defs: unknown, rels: unknown): unknown {
  if ((forms === null)) {
    return [pos, reverse(chs), reverse(defs), reverse(rels)];
  } else {
    const ins = head(forms);
    const op = head(ins);
    const rem = tail(forms);
    if (al_eq(op, sym("lbl"))) {
      const nm = nth(1n, ins);
      return xaBeA64EncTextXaoLoop(rem, pos, tbl, chs, (stringp(nm) ? cons(cons(nm, pos), defs) : defs), rels);
    } else if ((al_eq(op, sym("bl")) && (!(tbl.has(nth(1n, ins)))))) {
      return xaBeA64EncTextXaoLoop(rem, (pos + 4n), tbl, cons(xaPkU32(2483027968n), chs), defs, cons(["TEXT_REL_A64_CALL26", pos, nth(1n, ins)], rels));
    } else if ((al_eq(op, sym("b")) && (!(tbl.has(nth(1n, ins)))))) {
      return xaBeA64EncTextXaoLoop(rem, (pos + 4n), tbl, cons(xaPkU32(335544320n), chs), defs, cons(["TEXT_REL_A64_JUMP26", pos, nth(1n, ins)], rels));
    } else if (al_eq(op, sym("adr-lbl"))) {
      const rd = nth(1n, ins);
      const w0 = xaBeA64U32((2415919104n | xaBeA64ChkReg31(rd, "adrp rd")));
      const w1 = xaBeA64Imm12Word(2432696320n, rd, rd, 0n);
      return xaBeA64EncTextXaoLoop(rem, (pos + 8n), tbl, cons(xaPkU32(w1), cons(xaPkU32(w0), chs)), defs, cons(["TEXT_REL_A64_ADR21", pos, nth(2n, ins)], rels));
    } else if (al_eq(op, sym("bcond-far"))) {
      const r = xaBeA64EncTextXaoBcondFar(nth(1n, ins), nth(2n, ins), pos, tbl, chs, rels);
      return xaBeA64EncTextXaoLoop(rem, (pos + 8n), tbl, nth(0n, r), defs, nth(1n, r));
    } else if ((al_eq(op, sym("cbz-far")) || al_eq(op, sym("cbnz-far")))) {
      const r = xaBeA64EncTextXaoCbzFar(al_eq(op, sym("cbnz-far")), nth(1n, ins), nth(2n, ins), pos, tbl, chs, rels);
      return xaBeA64EncTextXaoLoop(rem, (pos + 8n), tbl, nth(0n, r), defs, nth(1n, r));
    } else if ((al_eq(op, sym("tbz-far")) || al_eq(op, sym("tbnz-far")))) {
      const r = xaBeA64EncTextXaoTbzFar(al_eq(op, sym("tbnz-far")), nth(1n, ins), nth(2n, ins), nth(3n, ins), pos, tbl, chs, rels);
      return xaBeA64EncTextXaoLoop(rem, (pos + 8n), tbl, nth(0n, r), defs, nth(1n, r));
    } else if (((al_eq(op, sym("bcond")) || al_eq(op, sym("cbz")) || al_eq(op, sym("cbnz"))) &&
      (!(tbl.has(nth(2n, ins)))))) {
      throw new Error(("AArch64 XAO1 conditional branch to external symbol: " + al_str(nth(2n, ins))));
    } else if (((al_eq(op, sym("tbz")) || al_eq(op, sym("tbnz"))) && (!(tbl.has(nth(3n, ins)))))) {
      throw new Error(("AArch64 XAO1 tbz/tbnz branch to external symbol: " + al_str(nth(3n, ins))));
    } else {
      const w = xaBeA64InstWord(ins, pos, tbl);
      return xaBeA64EncTextXaoLoop(rem, (pos + 4n), tbl, cons(xaPkU32(w), chs), defs, rels);
    }
  }
}

/** Lay out and encode an AArch64 code stream into raw XAO1 `.text` chunks, symbol defs, and relocations. */
export function xaBeA64EncTextXaoChs(codeForms: unknown): unknown {
  const localLbls = xaBeA64CollectLblsInto(codeForms, new Map());
  const forms0 = xaBeA64XaoWidenExtBcond(codeForms, localLbls, null);
  const cinfo = xaBeA64LayoutCodeFixpoint(forms0, 0n, 0n);
  const tbl = nth(1n, cinfo);
  const wcode = nth(2n, cinfo);
  return xaBeA64EncTextXaoLoop(wcode, 0n, tbl, null, null, null);
}

/** Encode AArch64 code forms into a hex-string XAO1 `.text` payload for text-based object files. */
export function xaBeA64EncTextXao(codeForms: unknown): unknown {
  const r = xaBeA64EncTextXaoChs(codeForms);
  return [nth(0n, r), xaChunksToHexLoop(nth(1n, r), null), nth(2n, r), nth(3n, r)];
}

/** Encode AArch64 code forms into a binary-bytes XAO1 `.text` payload. */
export function xaBeA64EncTextXaoBin(codeForms: unknown): unknown {
  const r = xaBeA64EncTextXaoChs(codeForms);
  return [nth(0n, r), xaChunksToBytes(nth(1n, r)), nth(2n, r), nth(3n, r)];
}

/** Encode AArch64 data forms into XAO1 `.data` chunks, emitting 64-bit `CDATA_REL64` relocations for symbol addresses. */
export function xaBeA64EncDataXaoLoop(forms: unknown, pos: unknown, chs: unknown, defs: unknown, rel64s: unknown): unknown {
  if ((forms === null)) {
    return [pos, reverse(chs), reverse(defs), reverse(rel64s)];
  } else {
    const form = head(forms);
    const op = head(form);
    const rem = tail(forms);
    switch (op) {
      case sym("lbl"):
      {
        const nm = nth(1n, form);
        return xaBeA64EncDataXaoLoop(rem, pos, chs, (stringp(nm) ? cons(cons(nm, pos), defs) : defs), rel64s);
      }
      case sym("align8"):
      case sym("align16"):
      case sym("align32"):
      {
        const pad = xaBeA64AlignPad(pos, (al_eq(op, sym("align32")) ? 32n : (al_eq(op, sym("align16")) ? 16n : 8n)));
        return xaBeA64EncDataXaoLoop(rem, (pos + pad), xaPushZerosRaw(pad, chs), defs, rel64s);
      }
      case sym("zeros"):
      {
        const cnt = nth(1n, form);
        if ((cnt > 0n)) {
          return xaBeA64EncDataXaoLoop(rem, (pos + cnt), xaPushZerosRaw(cnt, chs), defs, rel64s);
        } else {
          return xaBeA64EncDataXaoLoop(rem, pos, chs, defs, rel64s);
        }
      }
      case sym("bytes"):
      {
        const s = nth(1n, form);
        return xaBeA64EncDataXaoLoop(rem, (pos + al_len(s)), xaPushAsciiRaw(s, chs), defs, rel64s);
      }
      case sym("u64"):
      {
        return xaBeA64EncDataXaoLoop(rem, (pos + 8n), xaPushU64Raw(nth(1n, form), chs), defs, rel64s);
      }
      case sym("addr"):
      case sym("u64-lbl"):
      {
        if (((xaListLen(form) >= 3n) && (!(al_equal(nth(2n, form), 0n))))) {
          throw new Error(("AArch64 XAO1 CDATA_REL64 does not support non-zero addend for: " + nth(1n, form)));
        } else {
          return xaBeA64EncDataXaoLoop(rem, (pos + 8n), xaPushZerosRaw(8n, chs), defs, cons(cons(pos, nth(1n, form)), rel64s));
        }
      }
      default:
      {
        throw new Error(("Unsupported AArch64 XAO1 data form: " + al_str(op)));
      }
    }
  }
}

/** Encode AArch64 data forms into a hex-string XAO1 `.data` payload. */
export function xaBeA64EncDataXao(dataForms: unknown): unknown {
  const r = xaBeA64EncDataXaoLoop(dataForms, 0n, null, null, null);
  return [nth(0n, r), xaChunksToHexLoop(nth(1n, r), null), nth(2n, r), nth(3n, r)];
}

/** Encode AArch64 data forms into a binary-bytes XAO1 `.data` payload. */
export function xaBeA64EncDataXaoBin(dataForms: unknown): unknown {
  const r = xaBeA64EncDataXaoLoop(dataForms, 0n, null, null, null);
  return [nth(0n, r), xaChunksToBytes(nth(1n, r)), nth(2n, r), nth(3n, r)];
}

/** Save a list of (reg . sp-off) pairs to the stack using `wk` ('x or 'd), pairing adjacent 8B-aligned slots into `stp`. */
export function xaBeA64TrampSaveRegs(wk: unknown, pairs: unknown, acc: unknown): unknown {
  if ((pairs === null)) {
    return acc;
  } else if ((pairp(tail(pairs)) &&
    (al_eq(wk, sym("x")) || al_eq(wk, sym("d"))) &&
    al_truthy((() => {
      const p0 = head(pairs);
      const p1 = head(tail(pairs));
      const o0 = tail(p0);
      const o1 = tail(p1);
      return (
        al_bool((o1 === al_wrap((o0 + 8n)))) &&
        (al_bool(((o0 & 7n) === 0n)) && (al_bool((o0 >= -512n)) && al_bool((o0 <= 504n))))
      );
    })()))) {
    const p0 = head(pairs);
    const p1 = head(tail(pairs));
    const op = (al_eq(wk, sym("x")) ? sym("stp-off") : sym("stp-d-off"));
    return xaBeA64TrampSaveRegs(wk, tail(tail(pairs)), cons([op, head(p0), head(p1), 31n, (tail(p0) >> 3n)], acc));
  } else {
    const p = head(pairs);
    return xaBeA64TrampSaveRegs(wk, tail(pairs), xaBeA64EmitStoreOffOnto(wk, head(p), 31n, tail(p), 17n, acc));
  }
}

/** Restore a list of (reg . sp-off) pairs from the stack using `wk` ('x or 'd), pairing adjacent 8B-aligned slots into `ldp`. */
export function xaBeA64TrampLoadRegs(wk: unknown, pairs: unknown, acc: unknown): unknown {
  if ((pairs === null)) {
    return acc;
  } else if ((pairp(tail(pairs)) &&
    (al_eq(wk, sym("x")) || al_eq(wk, sym("d"))) &&
    al_truthy((() => {
      const p0 = head(pairs);
      const p1 = head(tail(pairs));
      const o0 = tail(p0);
      const o1 = tail(p1);
      return (
        al_bool((o1 === al_wrap((o0 + 8n)))) &&
        (
          al_bool(((o0 & 7n) === 0n)) &&
          (al_bool((o0 >= -512n)) && (al_bool((o0 <= 504n)) && al_bool((!(head(p0) === head(p1))))))
        )
      );
    })()))) {
    const p0 = head(pairs);
    const p1 = head(tail(pairs));
    const op = (al_eq(wk, sym("x")) ? sym("ldp-off") : sym("ldp-d-off"));
    return xaBeA64TrampLoadRegs(wk, tail(tail(pairs)), cons([op, head(p0), head(p1), 31n, (tail(p0) >> 3n)], acc));
  } else {
    const p = head(pairs);
    return xaBeA64TrampLoadRegs(wk, tail(pairs), xaBeA64EmitLoadOffOnto(wk, head(p), 31n, tail(p), 17n, acc));
  }
}

/** Build (reg . off) pairs for a contiguous range of registers starting at `base-off`. */
export function xaBeA64TrampRegPairs(rStart: unknown, rEnd: unknown, baseOff: unknown, acc: unknown): unknown {
  if ((rStart > rEnd)) {
    return reverse(acc);
  } else {
    return xaBeA64TrampRegPairs(al_wrap((rStart + 1n)), rEnd, al_wrap((baseOff + 8n)), cons(cons(rStart, baseOff), acc));
  }
}

/** Emit save of the 15 reentrant TC slots onto `[sp + base + 288..]`, leaving TC+368 (orig_hl) untouched. */
export function xaBeA64TrampSaveTcLoop(specs: unknown, base: unknown, acc: unknown): unknown {
  if ((specs === null)) {
    return acc;
  } else {
    const sp = head(specs);
    const tcOff = nth(0n, sp);
    const stOff = al_wrap((base + nth(1n, sp)));
    const resetVal = nth(2n, sp);
    const a1 = xaBeA64EmitLoadOffOnto(sym("x"), 16n, 28n, tcOff, 17n, acc);
    const a2 = xaBeA64EmitStoreOffOnto(sym("x"), 16n, 31n, stOff, 17n, a1);
    const a3 = (
      (resetVal === null)
        ? a2
        : (() => {
          const a2b = xaBeA64EmitImm64Onto(16n, resetVal, a2);
          return xaBeA64EmitStoreOffOnto(sym("x"), 16n, 28n, tcOff, 17n, a2b);
        })()
    );
    return xaBeA64TrampSaveTcLoop(tail(specs), base, a3);
  }
}

/** Restore the 15 saved reentrant TC slots from `[sp + base + 288..]`. */
export function xaBeA64TrampRestoreTcLoop(specs: unknown, base: unknown, acc: unknown): unknown {
  if ((specs === null)) {
    return acc;
  } else {
    const sp = head(specs);
    const tcOff = nth(0n, sp);
    const stOff = al_wrap((base + nth(1n, sp)));
    const __th_1 = acc;
    const __th_2 = xaBeA64EmitLoadOffOnto(sym("x"), 16n, 31n, stOff, 17n, __th_1);
    const __th_3 = xaBeA64EmitStoreOffOnto(sym("x"), 16n, 28n, tcOff, 17n, __th_2);
    return xaBeA64TrampRestoreTcLoop(tail(specs), base, __th_3);
  }
}

/**
 * Return the canonical 15-entry reentrant TC save/restore specification (tc-off frame-rel-off reset-or-nil).
 * catch-top (208) is saved but never zeroed: the trampoline pushes a barrier record above the outer records instead.
 */
export function xaBeA64TrampTcSpecs(): unknown {
  return [
    [208n, 288n, null],
    [63392n, 296n, 0n],
    [320n, 304n, 3n],
    [504n, 312n, null],
    [344n, 320n, null],
    [352n, 328n, null],
    [360n, 336n, null],
    [376n, 344n, null],
    [384n, 352n, null],
    [392n, 360n, null],
    [65496n, 368n, null],
    [200n, 376n, 0n],
    [216n, 384n, null],
    [224n, 392n, null],
    [70064n, 400n, null]
  ];
}

/** Initialize `m` counted GC slots `[x29 - 16 - 8*i]` to tagged nil (7) before any safepoint. */
export function xaBeA64TrampInitGcSlots(i: unknown, m: unknown, acc: unknown): unknown {
  if ((i >= m)) {
    return acc;
  } else {
    const off = al_wrap((-16n - al_wrap((i * 8n))));
    return xaBeA64TrampInitGcSlots(al_wrap((i + 1n)), m, xaBeA64EmitStoreOffOnto(sym("x"), 16n, 29n, off, 17n, acc));
  }
}

/** Compute stack-relative source offset for one AArch64 classified sub-slot `(cls . slot)`. */
// local
function xaBeA64TrampSubSrcOff(pair: unknown, base: unknown, frameSz: unknown): unknown {
  if (al_equal(head(pair), "gpr")) {
    return al_wrap((base + al_wrap((160n + al_wrap((tail(pair) * 8n))))));
  } else {
    return al_wrap((frameSz + tail(pair)));
  }
}

/** Marshal incoming C arguments (0..16 params, registers + stack slots) into Alien `val`s in counted GC slots. */
export function xaBeA64TrampMarshalArgsCls(params: unknown, clsList: unknown, base: unknown, frameSz: unknown, acc: unknown): unknown {
  if (((params === null) || (clsList === null))) {
    return acc;
  } else {
    const p = head(params);
    const fty = xaBeA64FfiParamTy(p);
    const e = head(clsList);
    const idx = nth(0n, e);
    const cls = nth(1n, e);
    const slot = nth(2n, e);
    const slotOff = al_wrap((-16n - al_wrap((idx * 8n))));
    const srcOff = (al_equal(cls, "cbytes") ? 0n : (al_equal(cls, "gpr") ? al_wrap((base + al_wrap((160n + al_wrap((slot * 8n)))))) : (al_equal(cls, "fpr") ? al_wrap((base + al_wrap((224n + al_wrap((slot * 8n)))))) : al_wrap((frameSz + slot)))));
    if (al_equal(fty, "i64")) {
      const __th_1 = acc;
      const __th_2 = xaBeA64EmitLoadOffOnto(sym("x"), 0n, 31n, srcOff, 17n, __th_1);
      const __th_3 = cons([sym("bl"), "rt_ffi_i64_to_val"], __th_2);
      const __th_4 = xaBeA64EmitStoreOffOnto(sym("x"), 0n, 29n, slotOff, 17n, __th_3);
      return xaBeA64TrampMarshalArgsCls(tail(params), tail(clsList), base, frameSz, __th_4);
    } else if ((al_equal(fty, "u64") || al_equal(fty, "c-ptr") || al_truthy(xaFfiCFnTyP(fty)))) {
      const __th_1 = acc;
      const __th_2 = xaBeA64EmitLoadOffOnto(sym("x"), 0n, 31n, srcOff, 17n, __th_1);
      const __th_3 = cons([sym("bl"), "rt_ffi_u64_to_val"], __th_2);
      const __th_4 = xaBeA64EmitStoreOffOnto(sym("x"), 0n, 29n, slotOff, 17n, __th_3);
      return xaBeA64TrampMarshalArgsCls(tail(params), tail(clsList), base, frameSz, __th_4);
    } else if (al_equal(fty, "i32")) {
      const __th_1 = acc;
      const __th_2 = xaBeA64EmitLoadOffOnto(sym("sw"), 0n, 31n, srcOff, 17n, __th_1);
      const __th_3 = cons([sym("ubfm"), 0n, 0n, 61n, 60n], __th_2);
      const __th_4 = xaBeA64EmitStoreOffOnto(sym("x"), 0n, 29n, slotOff, 17n, __th_3);
      return xaBeA64TrampMarshalArgsCls(tail(params), tail(clsList), base, frameSz, __th_4);
    } else if (al_equal(fty, "u32")) {
      const __th_1 = acc;
      const __th_2 = xaBeA64EmitLoadOffOnto(sym("w"), 0n, 31n, srcOff, 17n, __th_1);
      const __th_3 = cons([sym("ubfm"), 0n, 0n, 61n, 60n], __th_2);
      const __th_4 = xaBeA64EmitStoreOffOnto(sym("x"), 0n, 29n, slotOff, 17n, __th_3);
      return xaBeA64TrampMarshalArgsCls(tail(params), tail(clsList), base, frameSz, __th_4);
    } else if (al_equal(fty, "bool")) {
      const __th_1 = acc;
      const __th_2 = xaBeA64EmitLoadOffOnto(sym("b"), 0n, 31n, srcOff, 17n, __th_1);
      const __th_3 = cons([sym("adr-ldr-x"), 16n, "rt_val_t"], __th_2);
      const __th_4 = cons([sym("movz"), 17n, 7n, 0n], __th_3);
      const __th_5 = cons([sym("cmp-i"), 0n, 0n], __th_4);
      const __th_6 = cons([sym("csel"), 0n, 16n, 17n, "ne"], __th_5);
      const __th_7 = xaBeA64EmitStoreOffOnto(sym("x"), 0n, 29n, slotOff, 17n, __th_6);
      return xaBeA64TrampMarshalArgsCls(tail(params), tail(clsList), base, frameSz, __th_7);
    } else if (al_equal(fty, "f64")) {
      const __th_1 = acc;
      const __th_2 = xaBeA64EmitLoadOffOnto(sym("d"), 0n, 31n, srcOff, 17n, __th_1);
      const __th_3 = cons([sym("bl"), "rt_ffi_box_f64"], __th_2);
      const __th_4 = xaBeA64EmitStoreOffOnto(sym("x"), 0n, 29n, slotOff, 17n, __th_3);
      return xaBeA64TrampMarshalArgsCls(tail(params), tail(clsList), base, frameSz, __th_4);
    } else if (al_equal(fty, "f32")) {
      const __th_1 = acc;
      const __th_2 = xaBeA64EmitLoadOffOnto(sym("s"), 0n, 31n, srcOff, 17n, __th_1);
      const __th_3 = cons([sym("fcvt-ds"), 0n, 0n], __th_2);
      const __th_4 = cons([sym("bl"), "rt_ffi_box_f64"], __th_3);
      const __th_5 = xaBeA64EmitStoreOffOnto(sym("x"), 0n, 29n, slotOff, 17n, __th_4);
      return xaBeA64TrampMarshalArgsCls(tail(params), tail(clsList), base, frameSz, __th_5);
    } else if (al_equal(fty, "c-str")) {
      const __th_1 = acc;
      const __th_2 = xaBeA64EmitLoadOffOnto(sym("x"), 0n, 31n, srcOff, 17n, __th_1);
      const __th_3 = cons([sym("bl"), "rt_ffi_cstr_to_val"], __th_2);
      const __th_4 = xaBeA64EmitStoreOffOnto(sym("x"), 0n, 29n, slotOff, 17n, __th_3);
      return xaBeA64TrampMarshalArgsCls(tail(params), tail(clsList), base, frameSz, __th_4);
    } else if ((al_equal(fty, "c-bytes") || al_equal(fty, "c-mut-bytes"))) {
      const pOff = xaBeA64TrampSubSrcOff(nth(2n, e), base, frameSz);
      const lOff = xaBeA64TrampSubSrcOff(nth(3n, e), base, frameSz);
      const rtFn = (al_equal(fty, "c-mut-bytes") ? "rt_ffi_cmutbytes_to_val" : "rt_ffi_cbytes_to_val");
      const __th_1 = acc;
      const __th_2 = xaBeA64EmitLoadOffOnto(sym("x"), 0n, 31n, pOff, 17n, __th_1);
      const __th_3 = xaBeA64EmitLoadOffOnto(sym("x"), 1n, 31n, lOff, 17n, __th_2);
      const __th_4 = cons([sym("bl"), rtFn], __th_3);
      const __th_5 = xaBeA64EmitStoreOffOnto(sym("x"), 0n, 29n, slotOff, 17n, __th_4);
      return xaBeA64TrampMarshalArgsCls(tail(params), tail(clsList), base, frameSz, __th_5);
    } else {
      throw new Error(("xa-be-a64-emit-export-c-tramp: unsupported FFI param type: " + al_str(fty)));
    }
  }
}

/** Reload marshaled Alien `val`s from counted GC slots into `x0..x7` (and `[x28 + 512..]` if >8 args). */
export function xaBeA64TrampLoadAlienArgs(i: unknown, m: unknown, acc: unknown): unknown {
  if ((i >= m)) {
    if ((m > 8n)) {
      const a1 = xaBeA64EmitImm64Onto(16n, al_wrap((m - 8n)), acc);
      return xaBeA64EmitStoreOffOnto(sym("x"), 16n, 28n, 200n, 17n, a1);
    } else {
      return acc;
    }
  } else {
    const slotOff = al_wrap((-16n - al_wrap((i * 8n))));
    if ((i < 8n)) {
      return xaBeA64TrampLoadAlienArgs(al_wrap((i + 1n)), m, xaBeA64EmitLoadOffOnto(sym("x"), i, 29n, slotOff, 17n, acc));
    } else {
      const exOff = al_wrap((512n + al_wrap((al_wrap((i - 8n)) * 8n))));
      const __th_1 = acc;
      const __th_2 = xaBeA64EmitLoadOffOnto(sym("x"), 16n, 29n, slotOff, 17n, __th_1);
      const __th_3 = xaBeA64EmitStoreOffOnto(sym("x"), 16n, 28n, exOff, 17n, __th_2);
      return xaBeA64TrampLoadAlienArgs(al_wrap((i + 1n)), m, __th_3);
    }
  }
}

/** Marshal an Alien return `val` in `x0` to C ABI (`x0`, `d0`, `s0`, or void) and save across cleanup. */
export function xaBeA64TrampMarshalRet(retTy: unknown, retOff: unknown, acc: unknown): unknown {
  if (al_equal(retTy, "void")) {
    return acc;
  } else if (al_equal(retTy, "i64")) {
    return xaBeA64EmitStoreOffOnto(sym("x"), 0n, 31n, retOff, 17n, cons([sym("bl"), "rt_ffi_val_to_i64"], acc));
  } else if ((al_equal(retTy, "u64") || al_equal(retTy, "c-ptr"))) {
    return xaBeA64EmitStoreOffOnto(sym("x"), 0n, 31n, retOff, 17n, cons([sym("bl"), "rt_ffi_val_to_u64"], acc));
  } else if (al_equal(retTy, "i32")) {
    return xaBeA64EmitStoreOffOnto(sym("x"), 0n, 31n, retOff, 17n, cons([sym("bl"), "rt_ffi_val_to_i32"], acc));
  } else if (al_equal(retTy, "u32")) {
    return xaBeA64EmitStoreOffOnto(sym("x"), 0n, 31n, retOff, 17n, cons([sym("bl"), "rt_ffi_val_to_u32"], acc));
  } else if (al_equal(retTy, "bool")) {
    const __th_1 = acc;
    const __th_2 = cons([sym("cmp-i"), 0n, 7n], __th_1);
    const __th_3 = cons([sym("cset"), 0n, "ne"], __th_2);
    return xaBeA64EmitStoreOffOnto(sym("x"), 0n, 31n, retOff, 17n, __th_3);
  } else if (al_equal(retTy, "f64")) {
    return xaBeA64EmitStoreOffOnto(sym("d"), 0n, 31n, retOff, 17n, cons([sym("bl"), "rt_ffi_val_to_f64"], acc));
  } else if (al_equal(retTy, "f32")) {
    const __th_1 = acc;
    const __th_2 = cons([sym("bl"), "rt_ffi_val_to_f64"], __th_1);
    const __th_3 = cons([sym("fcvt-sd"), 0n, 0n], __th_2);
    return xaBeA64EmitStoreOffOnto(sym("s"), 0n, 31n, retOff, 17n, __th_3);
  } else {
    throw new Error(("xa-be-a64-emit-export-c-tramp: unsupported FFI return type: " + al_str(retTy)));
  }
}

/** Emit the C-ABI error return sentinel in `x0` (or `d0` for `f32`/`f64`); `on-err=0` keeps `movz x0, #0` byte-identical. */
export function xaBeA64TrampErrRet(retTy: unknown, onErr: unknown, acc: unknown): unknown {
  if (al_equal(retTy, "void")) {
    return acc;
  } else if ((al_equal(retTy, "f64") || al_equal(retTy, "f32"))) {
    return cons([sym("fmov-dx"), 0n, 31n], acc);
  } else if (((onErr === null) || al_equal(onErr, 0n))) {
    return cons([sym("movz"), 0n, 0n, 0n], acc);
  } else {
    return xaBeA64EmitImm64Onto(0n, onErr, acc);
  }
}

/** Emit zero/0.0 error sentinel in C ABI return register (`x0` or `d0`). */
export function xaBeA64TrampZeroRet(retTy: unknown, acc: unknown): unknown {
  return xaBeA64TrampErrRet(retTy, 0n, acc);
}

/**
 * Standalone TC acquisition onto acc: x0 = rt_sa_main_tc only when sp lies inside the registered main-thread stack
 * [TC[504] - 64 KiB, rt_sa_main_sp_hi), else branch to fail-lbl (never trusts the caller's callee-saved x28).
 */
export function xaBeA64TrampSaTcOnto(cSym: unknown, failLbl: unknown, acc: unknown): unknown {
  const okLbl = (".Ltramp_saok_" + cSym);
  const __th_1 = acc;
  const __th_2 = cons([sym("adr-ldr-x"), 0n, "rt_sa_main_tc"], __th_1);
  const __th_3 = cons([sym("cbz"), 0n, failLbl], __th_2);
  const __th_4 = cons([sym("adr-ldr-x"), 17n, "rt_sa_main_sp_hi"], __th_3);
  const __th_5 = cons([sym("add-i"), 16n, 31n, 0n], __th_4);
  const __th_6 = cons([sym("cmp-r"), 16n, 17n], __th_5);
  const __th_7 = cons([sym("bcond"), "hs", failLbl], __th_6);
  const __th_8 = cons([sym("ldr-x"), 17n, 0n, 504n], __th_7);
  const __th_9 = cons([sym("movz"), 9n, 1n, 1n], __th_8);
  const __th_10 = cons([sym("cmp-r"), 17n, 9n], __th_9);
  const __th_11 = cons([sym("bcond"), "lo", okLbl], __th_10);
  const __th_12 = cons([sym("sub-r"), 17n, 17n, 9n], __th_11);
  const __th_13 = cons([sym("cmp-r"), 16n, 17n], __th_12);
  const __th_14 = cons([sym("bcond"), "lo", failLbl], __th_13);
  return cons([sym("lbl"), okLbl], __th_14);
}

/**
 * Clear the TC's pending error and release-decrement the aggregate only on its 1 -> 0 transition.
 * Uses ARMv8.1-A `ldaddal-x` when `lse-p` is set, else baseline ARMv8.0 exclusives.
 */
export function xaBeA64TrampClearErrOnto(libP: unknown, lseP: unknown, done: unknown, retry: unknown, acc: unknown): unknown {
  if ((!al_truthy(libP))) {
    return xaBeA64EmitStoreOffOnto(sym("x"), 31n, 28n, 70048n, 17n, acc);
  } else {
    const a0 = (() => {
      const __th_1 = acc;
      const __th_2 = xaBeA64EmitLoadOffOnto(sym("x"), 16n, 28n, 70048n, 17n, __th_1);
      const __th_3 = cons([sym("cbz"), 16n, done], __th_2);
      const __th_4 = xaBeA64EmitStoreOffOnto(sym("x"), 31n, 28n, 70048n, 17n, __th_3);
      return cons([sym("adr-lbl"), 17n, "rt_lib_err_active"], __th_4);
    })();
    if (al_truthy(lseP)) {
      const __th_1 = a0;
      const __th_2 = cons([sym("movn"), 16n, 0n, 0n], __th_1);
      const __th_3 = cons([sym("ldaddal-x"), 16n, 31n, 17n], __th_2);
      return cons([sym("lbl"), done], __th_3);
    } else {
      const __th_1 = a0;
      const __th_2 = cons([sym("lbl"), retry], __th_1);
      const __th_3 = cons([sym("ldaxr-x"), 16n, 17n], __th_2);
      const __th_4 = cons([sym("sub-i"), 16n, 16n, 1n], __th_3);
      const __th_5 = cons([sym("stlxr-x"), 9n, 16n, 17n], __th_4);
      const __th_6 = cons([sym("cbnz"), 9n, retry], __th_5);
      return cons([sym("lbl"), done], __th_6);
    }
  }
}

/** Collect bitmasks `(gmask . fmask)` of incoming GPR (`x0..x7`) and FPR (`d0..d7`) register lanes used by `cls-list`. */
// local
function xaBeA64TrampLaneMasks(clsList: unknown, gm: unknown, fm: unknown): unknown {
  if ((clsList === null)) {
    return cons(gm, fm);
  } else {
    const e = head(clsList);
    const cls = nth(1n, e);
    if (al_equal(cls, "gpr")) {
      return xaBeA64TrampLaneMasks(tail(clsList), (gm | al_wrap((1n << (nth(2n, e) & 63n)))), fm);
    } else if (al_equal(cls, "fpr")) {
      return xaBeA64TrampLaneMasks(tail(clsList), gm, (fm | al_wrap((1n << (nth(2n, e) & 63n)))));
    } else if (al_equal(cls, "cbytes")) {
      const p0 = nth(2n, e);
      const p1 = nth(3n, e);
      const gm1 = (al_equal(head(p0), "gpr") ? (gm | al_wrap((1n << (tail(p0) & 63n)))) : gm);
      const gm2 = (al_equal(head(p1), "gpr") ? (gm1 | al_wrap((1n << (tail(p1) & 63n)))) : gm1);
      return xaBeA64TrampLaneMasks(tail(clsList), gm2, fm);
    } else {
      return xaBeA64TrampLaneMasks(tail(clsList), gm, fm);
    }
  }
}

/** Expand register bitmask `mask` (bits 0..7) into ascending `(reg . base-off + reg*8)` staging pairs. */
// local
function xaBeA64TrampMaskPairs(mask: unknown, r: unknown, baseOff: unknown, acc: unknown): unknown {
  if ((r > 7n)) {
    return reverse(acc);
  } else {
    return xaBeA64TrampMaskPairs(mask, al_wrap((r + 1n)), baseOff, (
      (!((mask & al_wrap((1n << (r & 63n)))) === 0n))
        ? cons(cons(r, al_wrap((baseOff + al_wrap((r * 8n))))), acc)
        : acc
    ));
  }
}

/** Emit AArch64 fast (4-slot, TC[70040]==TC[70072]==TC[70064]==0) vs reentrant (15-slot) TC entry and catch barrier. */
// local
function xaBeA64TrampEntryOnto(cSym: unknown, tcSpecs: unknown, base: unknown, reentOff: unknown, libP: unknown, tgtDesc: unknown, lseP: unknown, outP: unknown, acc: unknown): unknown {
  const reentIn = (".Ltramp_rin_" + cSym);
  const bodyLbl = (".Ltramp_body_" + cSym);
  const catchF = (".Ltramp_catf_" + cSym);
  const catchR = (".Ltramp_catr_" + cSym);
  const cbZero = (".Ltramp_cbz_" + cSym);
  const cbNj = (".Ltramp_cbn_" + cSym);
  const cbPush = (".Ltramp_cbp_" + cSym);
  const aF = (() => {
    const __th_1 = acc;
    const __th_2 = xaBeA64EmitLoadOffOnto(sym("x"), 9n, 28n, 70040n, 17n, __th_1);
    const __th_3 = xaBeA64EmitLoadOffOnto(sym("x"), 10n, 28n, 70072n, 17n, __th_2);
    const __th_4 = cons([sym("orr-r"), 9n, 9n, 10n], __th_3);
    const __th_5 = xaBeA64EmitLoadOffOnto(sym("x"), 10n, 28n, 70064n, 17n, __th_4);
    const __th_6 = cons([sym("orr-r"), 9n, 9n, 10n], __th_5);
    const __th_7 = cons([sym("cbnz"), 9n, reentIn], __th_6);
    const __th_8 = xaBeA64EmitStoreOffOnto(sym("x"), 31n, 31n, reentOff, 17n, __th_7);
    const __th_9 = cons([sym("movz"), 16n, 1n, 0n], __th_8);
    const __th_10 = xaBeA64EmitStoreOffOnto(sym("x"), 16n, 28n, 70040n, 17n, __th_9);
    const __th_11 = xaBeA64EmitLoadOffOnto(sym("x"), 16n, 28n, 320n, 17n, __th_10);
    const __th_12 = xaBeA64EmitStoreOffOnto(sym("x"), 16n, 31n, al_wrap((base + 304n)), 17n, __th_11);
    const __th_13 = xaBeA64EmitLoadOffOnto(sym("x"), 16n, 28n, 504n, 17n, __th_12);
    const __th_14 = xaBeA64EmitStoreOffOnto(sym("x"), 16n, 31n, al_wrap((base + 312n)), 17n, __th_13);
    const __th_15 = xaBeA64EmitLoadOffOnto(sym("x"), 16n, 28n, 65496n, 17n, __th_14);
    const __th_16 = xaBeA64EmitStoreOffOnto(sym("x"), 16n, 31n, al_wrap((base + 368n)), 17n, __th_15);
    const __th_17 = xaBeA64EmitLoadOffOnto(sym("x"), 16n, 28n, 216n, 17n, __th_16);
    const __th_18 = xaBeA64EmitStoreOffOnto(sym("x"), 16n, 31n, al_wrap((base + 384n)), 17n, __th_17);
    const __th_19 = xaBeA64EmitStoreOffOnto(sym("x"), 29n, 28n, 344n, 17n, __th_18);
    const __th_20 = cons([sym("add-i"), 16n, 31n, 0n], __th_19);
    const __th_21 = xaBeA64EmitStoreOffOnto(sym("x"), 16n, 28n, 352n, 17n, __th_20);
    const __th_22 = cons([sym("adr-lbl"), 16n, catchF], __th_21);
    const __th_23 = xaBeA64EmitStoreOffOnto(sym("x"), 16n, 28n, 360n, 17n, __th_22);
    const __th_24 = cons([sym("add-i12"), 10n, 28n, 2n], __th_23);
    const __th_25 = cons([sym("add-i"), 10n, 10n, 512n], __th_24);
    const __th_26 = cons([sym("str-x"), 31n, 10n, 0n], __th_25);
    const __th_27 = cons([sym("str-x"), 29n, 10n, 8n], __th_26);
    const __th_28 = cons([sym("add-i"), 16n, 31n, 0n], __th_27);
    const __th_29 = cons([sym("str-x"), 16n, 10n, 16n], __th_28);
    const __th_30 = cons([sym("adr-lbl"), 16n, "rt_bad_ret"], __th_29);
    const __th_31 = cons([sym("str-x"), 16n, 10n, 24n], __th_30);
    const __th_32 = cons([sym("str-x"), 10n, 28n, 208n], __th_31);
    const __th_33 = cons([sym("b"), bodyLbl], __th_32);
    const __th_34 = cons([sym("lbl"), reentIn], __th_33);
    const __th_35 = cons([sym("movz"), 16n, 1n, 0n], __th_34);
    const __th_36 = xaBeA64EmitStoreOffOnto(sym("x"), 16n, 31n, reentOff, 17n, __th_35);
    const __th_37 = xaBeA64TrampSaveTcOpt(tcSpecs, base, outP, __th_36);
    const __th_38 = xaBeA64EmitLoadOffOnto(sym("x"), 16n, 28n, 70040n, 17n, __th_37);
    const __th_39 = cons([sym("add-i"), 16n, 16n, 1n], __th_38);
    return xaBeA64EmitStoreOffOnto(sym("x"), 16n, 28n, 70040n, 17n, __th_39);
  })();
  const __th_1 = aF;
  const __th_2 = xaBeA64EmitStoreOffOnto(sym("x"), 29n, 28n, 344n, 17n, __th_1);
  const __th_3 = cons([sym("add-i"), 16n, 31n, 0n], __th_2);
  const __th_4 = xaBeA64EmitStoreOffOnto(sym("x"), 16n, 28n, 352n, 17n, __th_3);
  const __th_5 = cons([sym("adr-lbl"), 16n, catchR], __th_4);
  const __th_6 = xaBeA64EmitStoreOffOnto(sym("x"), 16n, 28n, 360n, 17n, __th_5);
  const __th_7 = cons([sym("ldr-x"), 9n, 28n, 208n], __th_6);
  const __th_8 = cons([sym("cmp-i"), 9n, 0n], __th_7);
  const __th_9 = cons([sym("bcond"), "eq", cbZero], __th_8);
  const __th_10 = cons([sym("add-i"), 10n, 9n, 32n], __th_9);
  const __th_11 = cons([sym("add-i12"), 11n, 28n, 15n], __th_10);
  const __th_12 = cons([sym("add-i"), 11n, 11n, 1952n], __th_11);
  const __th_13 = cons([sym("cmp-r"), 10n, 11n], __th_12);
  const __th_14 = cons([sym("bcond"), "ne", cbNj], __th_13);
  const __th_15 = cons([sym("add-i12"), 10n, 28n, 16n], __th_14);
  const __th_16 = cons([sym("add-i"), 10n, 10n, 1088n], __th_15);
  const __th_17 = cons([sym("b"), cbPush], __th_16);
  const __th_18 = cons([sym("lbl"), cbNj], __th_17);
  const __th_19 = cons([sym("add-i12"), 11n, 28n, 17n], __th_18);
  const __th_20 = cons([sym("cmp-r"), 10n, 11n], __th_19);
  const __th_21 = cons(
    [
      (
        (al_truthy(libP) && (!al_truthy(xaObjLeafShortCatchP(tgtDesc))))
          ? sym("bcond-far")
          : sym("bcond")
      ),
      "cs",
      "rt_err_catch_depth"
    ],
    __th_20
  );
  const __th_22 = cons([sym("b"), cbPush], __th_21);
  const __th_23 = cons([sym("lbl"), cbZero], __th_22);
  const __th_24 = cons([sym("add-i12"), 10n, 28n, 2n], __th_23);
  const __th_25 = cons([sym("add-i"), 10n, 10n, 512n], __th_24);
  const __th_26 = cons([sym("lbl"), cbPush], __th_25);
  const __th_27 = cons([sym("str-x"), 9n, 10n, 0n], __th_26);
  const __th_28 = cons([sym("str-x"), 29n, 10n, 8n], __th_27);
  const __th_29 = cons([sym("add-i"), 16n, 31n, 0n], __th_28);
  const __th_30 = cons([sym("str-x"), 16n, 10n, 16n], __th_29);
  const __th_31 = cons([sym("adr-lbl"), 16n, "rt_bad_ret"], __th_30);
  const __th_32 = cons([sym("str-x"), 16n, 10n, 24n], __th_31);
  const __th_33 = cons([sym("str-x"), 10n, 28n, 208n], __th_32);
  const __th_34 = cons([sym("lbl"), bodyLbl], __th_33);
  return xaBeA64TrampClearErrOnto(libP, lseP, (".Ltramp_clre_" + cSym), (".Ltramp_retre_" + cSym), __th_34);
}

/** Emit AArch64 normal-return TC restoration with inline TC[70064] cleanup guards (4-slot fast vs 15-slot reentrant). */
// local
function xaBeA64TrampExitOnto(cSym: unknown, tcSpecs: unknown, base: unknown, reentOff: unknown, libP: unknown, lseP: unknown, outP: unknown, acc: unknown): unknown {
  const reentEx = (".Ltramp_rex_" + cSym);
  const clnF = (".Ltramp_clnf_" + cSym);
  const clnR = (".Ltramp_clnr_" + cSym);
  const epiOk = (".Ltramp_epok_" + cSym);
  const __th_1 = acc;
  const __th_2 = xaBeA64EmitLoadOffOnto(sym("x"), 16n, 31n, reentOff, 17n, __th_1);
  const __th_3 = cons([sym("cbnz"), 16n, reentEx], __th_2);
  const __th_4 = xaBeA64EmitLoadOffOnto(sym("x"), 16n, 28n, 70064n, 17n, __th_3);
  const __th_5 = cons([sym("cbz"), 16n, clnF], __th_4);
  const __th_6 = cons([sym("movz"), 0n, 0n, 0n], __th_5);
  const __th_7 = cons([sym("bl"), "rt_ffi_cleanup_unwind"], __th_6);
  const __th_8 = cons([sym("lbl"), clnF], __th_7);
  const __th_9 = xaBeA64EmitStoreOffOnto(sym("x"), 31n, 28n, 208n, 17n, __th_8);
  const __th_10 = xaBeA64EmitStoreOffOnto(sym("x"), 31n, 28n, 200n, 17n, __th_9);
  const __th_11 = xaBeA64EmitStoreOffOnto(sym("x"), 31n, 28n, 224n, 17n, __th_10);
  const __th_12 = xaBeA64EmitLoadOffOnto(sym("x"), 16n, 31n, al_wrap((base + 304n)), 17n, __th_11);
  const __th_13 = xaBeA64EmitStoreOffOnto(sym("x"), 16n, 28n, 320n, 17n, __th_12);
  const __th_14 = xaBeA64EmitLoadOffOnto(sym("x"), 16n, 31n, al_wrap((base + 312n)), 17n, __th_13);
  const __th_15 = xaBeA64EmitStoreOffOnto(sym("x"), 16n, 28n, 504n, 17n, __th_14);
  const __th_16 = xaBeA64EmitLoadOffOnto(sym("x"), 16n, 31n, al_wrap((base + 368n)), 17n, __th_15);
  const __th_17 = xaBeA64EmitStoreOffOnto(sym("x"), 16n, 28n, 65496n, 17n, __th_16);
  const __th_18 = xaBeA64EmitLoadOffOnto(sym("x"), 16n, 31n, al_wrap((base + 384n)), 17n, __th_17);
  const __th_19 = xaBeA64EmitStoreOffOnto(sym("x"), 16n, 28n, 216n, 17n, __th_18);
  const __th_20 = xaBeA64EmitStoreOffOnto(sym("x"), 31n, 28n, 70040n, 17n, __th_19);
  const __th_21 = cons([sym("b"), epiOk], __th_20);
  const __th_22 = cons([sym("lbl"), reentEx], __th_21);
  const __th_23 = xaBeA64EmitLoadOffOnto(sym("x"), 0n, 31n, al_wrap((base + 400n)), 17n, __th_22);
  const __th_24 = xaBeA64EmitLoadOffOnto(sym("x"), 16n, 28n, 70064n, 17n, __th_23);
  const __th_25 = cons([sym("cmp-r"), 16n, 0n], __th_24);
  const __th_26 = cons([sym("bcond"), "eq", clnR], __th_25);
  const __th_27 = cons([sym("bl"), "rt_ffi_cleanup_unwind"], __th_26);
  const __th_28 = cons([sym("lbl"), clnR], __th_27);
  const __th_29 = xaBeA64TrampRestTcOpt(tcSpecs, base, outP, __th_28);
  const __th_30 = xaBeA64EmitLoadOffOnto(sym("x"), 16n, 28n, 70040n, 17n, __th_29);
  const __th_31 = cons([sym("sub-i"), 16n, 16n, 1n], __th_30);
  const __th_32 = xaBeA64EmitStoreOffOnto(sym("x"), 16n, 28n, 70040n, 17n, __th_31);
  const __th_33 = cons([sym("lbl"), epiOk], __th_32);
  const __th_34 = xaBeA64TrampClearErrOnto(libP, lseP, (".Ltramp_clrx_" + cSym), (".Ltramp_retrx_" + cSym), __th_33);
  const __th_35 = xaBeA64EmitStoreOffOnto(sym("x"), 27n, 28n, 70016n, 17n, __th_34);
  return xaBeA64EmitStoreOffOnto(sym("x"), 26n, 28n, 70024n, 17n, __th_35);
}

/** Emit AArch64 nogc fast and reentrant catch handlers (never restores staged incoming volatile lanes). */
// local
function xaBeA64TrampCatchOnto(cSym: unknown, tcSpecs: unknown, base: unknown, retTy: unknown, onErr: unknown, outP: unknown, epiLbl: unknown, acc: unknown): unknown {
  const catchF = (".Ltramp_catf_" + cSym);
  const catchR = (".Ltramp_catr_" + cSym);
  const __th_1 = acc;
  const __th_2 = cons([sym("lbl"), catchF], __th_1);
  const __th_3 = cons([sym("movz"), 19n, 7n, 0n], __th_2);
  const __th_4 = cons([sym("movz"), 20n, 7n, 0n], __th_3);
  const __th_5 = cons([sym("movz"), 21n, 7n, 0n], __th_4);
  const __th_6 = cons([sym("movz"), 22n, 7n, 0n], __th_5);
  const __th_7 = xaBeA64EmitLoadOffOnto(sym("x"), 29n, 28n, 344n, 17n, __th_6);
  const __th_8 = xaBeA64EmitLoadOffOnto(sym("x"), 16n, 28n, 352n, 17n, __th_7);
  const __th_9 = cons([sym("add-i"), 31n, 16n, 0n], __th_8);
  const __th_10 = cons([sym("bl"), "rt_ffi_set_last_err_val"], __th_9);
  const __th_11 = xaBeA64EmitLoadOffOnto(sym("x"), 0n, 31n, al_wrap((base + 368n)), 17n, __th_10);
  const __th_12 = cons([sym("movz"), 1n, 1n, 0n], __th_11);
  const __th_13 = cons([sym("bl"), "rt_arena_unwind_to_depth"], __th_12);
  const __th_14 = cons([sym("movz"), 0n, 0n, 0n], __th_13);
  const __th_15 = cons([sym("bl"), "rt_ffi_cleanup_unwind"], __th_14);
  const __th_16 = xaBeA64EmitStoreOffOnto(sym("x"), 31n, 28n, 208n, 17n, __th_15);
  const __th_17 = xaBeA64EmitStoreOffOnto(sym("x"), 31n, 28n, 63392n, 17n, __th_16);
  const __th_18 = xaBeA64EmitStoreOffOnto(sym("x"), 31n, 28n, 200n, 17n, __th_17);
  const __th_19 = xaBeA64EmitStoreOffOnto(sym("x"), 31n, 28n, 224n, 17n, __th_18);
  const __th_20 = xaBeA64EmitLoadOffOnto(sym("x"), 16n, 31n, al_wrap((base + 304n)), 17n, __th_19);
  const __th_21 = xaBeA64EmitStoreOffOnto(sym("x"), 16n, 28n, 320n, 17n, __th_20);
  const __th_22 = xaBeA64EmitLoadOffOnto(sym("x"), 16n, 31n, al_wrap((base + 312n)), 17n, __th_21);
  const __th_23 = xaBeA64EmitStoreOffOnto(sym("x"), 16n, 28n, 504n, 17n, __th_22);
  const __th_24 = xaBeA64EmitLoadOffOnto(sym("x"), 16n, 31n, al_wrap((base + 368n)), 17n, __th_23);
  const __th_25 = xaBeA64EmitStoreOffOnto(sym("x"), 16n, 28n, 65496n, 17n, __th_24);
  const __th_26 = xaBeA64EmitLoadOffOnto(sym("x"), 16n, 31n, al_wrap((base + 384n)), 17n, __th_25);
  const __th_27 = xaBeA64EmitStoreOffOnto(sym("x"), 16n, 28n, 216n, 17n, __th_26);
  const __th_28 = xaBeA64EmitStoreOffOnto(sym("x"), 27n, 28n, 70016n, 17n, __th_27);
  const __th_29 = xaBeA64EmitStoreOffOnto(sym("x"), 26n, 28n, 70024n, 17n, __th_28);
  const __th_30 = xaBeA64EmitStoreOffOnto(sym("x"), 31n, 28n, 70040n, 17n, __th_29);
  const __th_31 = xaBeA64TrampErrRet(retTy, onErr, __th_30);
  const __th_32 = cons([sym("b"), epiLbl], __th_31);
  const __th_33 = cons([sym("lbl"), catchR], __th_32);
  const __th_34 = cons([sym("movz"), 19n, 7n, 0n], __th_33);
  const __th_35 = cons([sym("movz"), 20n, 7n, 0n], __th_34);
  const __th_36 = cons([sym("movz"), 21n, 7n, 0n], __th_35);
  const __th_37 = cons([sym("movz"), 22n, 7n, 0n], __th_36);
  const __th_38 = xaBeA64EmitLoadOffOnto(sym("x"), 29n, 28n, 344n, 17n, __th_37);
  const __th_39 = xaBeA64EmitLoadOffOnto(sym("x"), 16n, 28n, 352n, 17n, __th_38);
  const __th_40 = cons([sym("add-i"), 31n, 16n, 0n], __th_39);
  const __th_41 = cons([sym("bl"), "rt_ffi_set_last_err_val"], __th_40);
  const __th_42 = xaBeA64EmitLoadOffOnto(sym("x"), 0n, 31n, al_wrap((base + 368n)), 17n, __th_41);
  const __th_43 = cons([sym("movz"), 1n, 1n, 0n], __th_42);
  const __th_44 = cons([sym("bl"), "rt_arena_unwind_to_depth"], __th_43);
  const __th_45 = xaBeA64EmitLoadOffOnto(sym("x"), 0n, 31n, al_wrap((base + 400n)), 17n, __th_44);
  const __th_46 = cons([sym("bl"), "rt_ffi_cleanup_unwind"], __th_45);
  const __th_47 = xaBeA64TrampRestTcOpt(tcSpecs, base, outP, __th_46);
  const __th_48 = cons([sym("movz"), 16n, 1n, 0n], __th_47);
  const __th_49 = xaBeA64EmitStoreOffOnto(sym("x"), 16n, 28n, 70048n, 17n, __th_48);
  const __th_50 = xaBeA64EmitStoreOffOnto(sym("x"), 27n, 28n, 70016n, 17n, __th_49);
  const __th_51 = xaBeA64EmitStoreOffOnto(sym("x"), 26n, 28n, 70024n, 17n, __th_50);
  const __th_52 = xaBeA64EmitLoadOffOnto(sym("x"), 16n, 28n, 70040n, 17n, __th_51);
  const __th_53 = cons([sym("sub-i"), 16n, 16n, 1n], __th_52);
  const __th_54 = xaBeA64EmitStoreOffOnto(sym("x"), 16n, 28n, 70040n, 17n, __th_53);
  const __th_55 = xaBeA64TrampErrRet(retTy, onErr, __th_54);
  return cons([sym("b"), epiLbl], __th_55);
}

/**
 * Emit an AArch64 C-ABI entry trampoline (shared by export-c and static ffi-callback thunks) for 0..16 params,
 * with explicit `lse-p`, `:on-error` sentinel `on-err`, optional outlined TC helpers (`out-p`), classified-lane
 * incoming argument staging, 4-slot fast path (TC[70040]==TC[70072]==TC[70064]==0), and inline TC[70064] guards.
 */
export function xaBeA64EmitCTrampCoreLseErrOpt(cSym: unknown, alienFn: unknown, params: unknown, retTy: unknown, libP: unknown, tgtDesc: unknown, lseP: unknown, onErr: unknown, outP: unknown): unknown {
  const m = xaListLen(params);
  const clsList = xaBeA64ClassifyArgs(params, tgtDesc, 0n);
  const gcBytes = xaBeA64AlignUp(al_wrap((al_wrap((m + 3n)) * 8n)), 16n);
  const trampFpOff = al_wrap((gcBytes - 16n));
  const base = gcBytes;
  const frameSz = al_wrap((base + 432n));
  const retOff = al_wrap((base + 408n));
  const reentOff = al_wrap((base + 416n));
  const failLbl = (".Ltramp_fail_" + cSym);
  const epiLbl = (".Ltramp_epi_" + cSym);
  const cGprs = xaAppendFast(
    [cons(29n, base), cons(30n, al_wrap((base + 8n)))],
    xaBeA64TrampRegPairs(19n, 28n, al_wrap((base + 16n)), null)
  );
  const cFprs = xaBeA64TrampRegPairs(8n, 15n, al_wrap((base + 96n)), null);
  const lmasks = xaBeA64TrampLaneMasks(clsList, 0n, 0n);
  const inGprs = xaBeA64TrampMaskPairs(head(lmasks), 0n, al_wrap((base + 160n)), null);
  const inFprs = xaBeA64TrampMaskPairs(tail(lmasks), 0n, al_wrap((base + 224n)), null);
  const tcSpecs = xaBeA64TrampTcSpecs();
  const a0 = [[sym("lbl"), cSym]];
  const a1 = xaBeA64EmitAddOffOnto(31n, 31n, al_wrap((0n - frameSz)), 17n, a0);
  const a2 = xaBeA64TrampSaveRegs(sym("x"), cGprs, a1);
  const a3 = xaBeA64TrampSaveRegs(sym("d"), cFprs, a2);
  const a4 = xaBeA64TrampSaveRegs(sym("x"), inGprs, a3);
  const a5 = xaBeA64TrampSaveRegs(sym("d"), inFprs, a4);
  const a5b = (
    al_truthy(libP)
      ? cons([sym("bl"), "rt_lib_attach_tc"], a5)
      : xaBeA64TrampSaTcOnto(cSym, failLbl, a5)
  );
  const a6 = (() => {
    const __th_1 = a5b;
    const __th_2 = cons([sym("cbz"), 0n, failLbl], __th_1);
    const __th_3 = cons([sym("mov-rr"), 28n, 0n], __th_2);
    const __th_4 = xaBeA64EmitLoadOffOnto(sym("x"), 27n, 28n, 70016n, 17n, __th_3);
    return xaBeA64EmitLoadOffOnto(sym("x"), 26n, 28n, 70024n, 17n, __th_4);
  })();
  const a8 = (() => {
    const __th_1 = a6;
    const __th_2 = xaBeA64EmitAddOffOnto(29n, 31n, trampFpOff, 17n, __th_1);
    const __th_3 = cons([sym("str-x"), 31n, 29n, 0n], __th_2);
    const __th_4 = xaBeA64EmitImm64Onto(16n, m, __th_3);
    const __th_5 = cons([sym("stur-x"), 16n, 29n, -8n], __th_4);
    const __th_6 = cons([sym("movz"), 16n, 7n, 0n], __th_5);
    const __th_7 = xaBeA64TrampInitGcSlots(0n, m, __th_6);
    const __th_8 = cons([sym("movz"), 19n, 7n, 0n], __th_7);
    const __th_9 = cons([sym("movz"), 20n, 7n, 0n], __th_8);
    const __th_10 = cons([sym("movz"), 21n, 7n, 0n], __th_9);
    return cons([sym("movz"), 22n, 7n, 0n], __th_10);
  })();
  const a9 = xaBeA64TrampEntryOnto(cSym, tcSpecs, base, reentOff, libP, tgtDesc, lseP, outP, a8);
  const a10 = (() => {
    const __th_1 = a9;
    const __th_2 = xaBeA64TrampMarshalArgsCls(params, clsList, base, frameSz, __th_1);
    const __th_3 = xaBeA64TrampLoadAlienArgs(0n, m, __th_2);
    const __th_4 = cons([sym("bl"), alienFn], __th_3);
    return xaBeA64TrampMarshalRet(retTy, retOff, __th_4);
  })();
  const a11 = xaBeA64TrampExitOnto(cSym, tcSpecs, base, reentOff, libP, lseP, outP, a10);
  const a12 = (al_equal(retTy, "void") ? a11 : (al_equal(retTy, "f64") ? xaBeA64EmitLoadOffOnto(sym("d"), 0n, 31n, retOff, 17n, a11) : (al_equal(retTy, "f32") ? xaBeA64EmitLoadOffOnto(sym("s"), 0n, 31n, retOff, 17n, a11) : xaBeA64EmitLoadOffOnto(sym("x"), 0n, 31n, retOff, 17n, a11))));
  const a13 = cons([sym("b"), epiLbl], a12);
  const a14 = xaBeA64TrampCatchOnto(cSym, tcSpecs, base, retTy, onErr, outP, epiLbl, a13);
  const a15 = (() => {
    const __th_1 = a14;
    const __th_2 = cons([sym("lbl"), failLbl], __th_1);
    const __th_3 = xaBeA64TrampErrRet(retTy, onErr, __th_2);
    const __th_4 = cons([sym("lbl"), epiLbl], __th_3);
    const __th_5 = xaBeA64TrampLoadRegs(sym("d"), cFprs, __th_4);
    const __th_6 = xaBeA64TrampLoadRegs(sym("x"), cGprs, __th_5);
    const __th_7 = xaBeA64EmitAddOffOnto(31n, 31n, frameSz, 17n, __th_6);
    return cons([sym("ret")], __th_7);
  })();
  return reverse(a15);
}

/** Emit a self-contained AArch64 C-ABI entry trampoline with explicit `lse-p` and `:on-error` sentinel `on-err`. */
export function xaBeA64EmitCTrampCoreLseErr(cSym: unknown, alienFn: unknown, params: unknown, retTy: unknown, libP: unknown, tgtDesc: unknown, lseP: unknown, onErr: unknown): unknown {
  return xaBeA64EmitCTrampCoreLseErrOpt(cSym, alienFn, params, retTy, libP, tgtDesc, lseP, onErr, null);
}

/** Emit an AArch64 C-ABI entry trampoline with explicit `lse-p` and default zero error sentinel. */
export function xaBeA64EmitCTrampCoreLse(cSym: unknown, alienFn: unknown, params: unknown, retTy: unknown, libP: unknown, tgtDesc: unknown, lseP: unknown): unknown {
  return xaBeA64EmitCTrampCoreLseErr(cSym, alienFn, params, retTy, libP, tgtDesc, lseP, 0n);
}

/**
 * Qualify AAPCS64 register-only FFI signatures: <= 8 GPR (int/ptr/bool) and <= 8 FPR (`f64`) params,
 * returning `i64`/`int`/`bool`/`void`/`f64`.
 */
export function xaBeA64LeafSigOk2(params: unknown, retTy: unknown, ng: unknown, nf: unknown): unknown {
  if ((params === null)) {
    return xaBeA64InListP(retTy, ["i64", "int", "bool", "void", "f64"]);
  } else {
    const fty = xaBeX64ParamFty(head(params));
    if (al_equal(fty, "f64")) {
      return ((nf < 8n) ? xaBeA64LeafSigOk2(tail(params), retTy, ng, al_wrap((nf + 1n))) : null);
    } else if ((al_truthy(xaBeX64LeafIntFtyP(fty)) || al_equal(fty, "bool"))) {
      return ((ng < 8n) ? xaBeA64LeafSigOk2(tail(params), retTy, al_wrap((ng + 1n)), nf) : null);
    } else {
      return null;
    }
  }
}

/** Qualify AAPCS64 register-only FFI signatures starting from GPR count `n` and 0 FPRs. */
export function xaBeA64LeafSigOkP(params: unknown, retTy: unknown, n: unknown): unknown {
  return xaBeA64LeafSigOk2(params, retTy, n, 0n);
}

/**
 * Share the architecture-independent AIR-L proof with x64: strict val/SSA
 * shape, scalar allowlist, unique blocks and a greatest fixpoint for fixnum returns.
 */
export function xaBeA64LeafAirOkP(fn: unknown, params: unknown, retTy: unknown): unknown {
  return (al_truthy(xaBeA64LeafSigOkP(params, retTy, 0n)) ? xaBeX64LeafAirOkP(fn, params, retTy) : null);
}

/** Record which GPR argument registers the C entry will initialize to tagged fixnums (skipping `f64` params). */
export function xaBeA64LeafFixRegs(params: unknown, i: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return acc;
  } else {
    const fty = xaBeX64ParamFty(head(params));
    if (al_equal(fty, "f64")) {
      return xaBeA64LeafFixRegs(tail(params), i, acc);
    } else if (al_truthy(xaBeLeafTaggedFtyP(fty))) {
      return xaBeA64LeafFixRegs(tail(params), al_wrap((i + 1n)), cons(i, acc));
    } else {
      return xaBeA64LeafFixRegs(tail(params), al_wrap((i + 1n)), acc);
    }
  }
}

/**
 * Identify the only removable stack check: the canonical frameless check, at
 * entry. A sized guard, or this sequence anywhere else, remains a proof failure.
 */
export function xaBeA64LeafStackTail(xs: unknown): unknown {
  if ((al_equal(head(xs), [sym("ldr-x"), 16n, 28n, 504n]) &&
    al_equal(nth(1n, xs), [sym("cmp-sp"), 31n, 16n]) &&
    al_equal(nth(2n, xs), [sym("bcond"), "ls", "rt_sb_stack_err"]))) {
    return tail(tail(tail(xs)));
  } else {
    return xs;
  }
}

/**
 * Remove only entry tag-check branches on proven fixnum arguments/copies.
 * Do not carry facts beyond the straight-line prefix. The MIR walk below
 * starts with *no* valid NZCV or scratch values, including any from a removed guard.
 */
export function xaBeA64LeafStripHead(xs: unknown, fixr: unknown, acc: unknown): unknown {
  const ins = head(xs);
  const op = head(ins);
  const r = nth(1n, ins);
  const next = nth(1n, xs);
  if ((al_eq(op, sym("tst-bm")) &&
    al_equal(ins, [sym("tst-bm"), r, 0n, 2n]) &&
    al_truthy(xaBeA64InListP(r, fixr)) &&
    al_eq(head(next), sym("bcond")) &&
    al_equal(nth(1n, next), "ne"))) {
    return xaBeA64LeafStripHead(tail(tail(xs)), fixr, acc);
  } else if (al_eq(op, sym("mov-rr"))) {
    const new_ = xaBeX64LeafDropReg(r, fixr, null);
    return xaBeA64LeafStripHead(tail(xs), (al_truthy(xaBeA64InListP(nth(2n, ins), fixr)) ? cons(r, new_) : new_), cons(ins, acc));
  } else {
    return xaRevPrepend(acc, xs);
  }
}

/**
 * Index actual branch targets and reject duplicate label spellings even when
 * their underlying IR atoms differ. The removed function entry is never a target.
 */
export function xaBeA64LeafLabels(xs: unknown, i: unknown, lm: unknown, spellings: unknown): unknown {
  if ((xs === null)) {
    return lm;
  } else if (al_eq(head(head(xs)), sym("lbl"))) {
    const l = nth(1n, head(xs));
    const s = al_str(l);
    if (((l === null) || spellings.has(s) || (!(al_equal(head(xs), [sym("lbl"), l]))))) {
      return sym("fail");
    } else {
      return xaBeA64LeafLabels(tail(xs), al_wrap((i + 1n)), mapPut(lm, l, i), mapPut(spellings, s, true));
    }
  } else {
    return xaBeA64LeafLabels(tail(xs), al_wrap((i + 1n)), lm, spellings);
  }
}

/**
 * Map A64 condition codes to the NZCV bits they can observe (bits 23..20).
 * Treat unsupported conditions as proof failures, not as flag-preserving ops.
 */
export function xaBeA64LeafCcMask(cc: unknown): unknown {
  if ((al_equal(cc, "eq") || al_equal(cc, "ne"))) {
    return 4194304n;
  } else if (al_truthy(xaBeA64InListP(cc, ["cs", "hs", "cc", "lo"]))) {
    return 2097152n;
  } else if ((al_equal(cc, "mi") || al_equal(cc, "pl"))) {
    return 8388608n;
  } else if ((al_equal(cc, "vs") || al_equal(cc, "vc"))) {
    return 1048576n;
  } else if ((al_equal(cc, "hi") || al_equal(cc, "ls"))) {
    return 6291456n;
  } else if ((al_equal(cc, "ge") || al_equal(cc, "lt"))) {
    return 9437184n;
  } else if ((al_equal(cc, "gt") || al_equal(cc, "le"))) {
    return 13631488n;
  } else {
    return -1n;
  }
}

/**
 * Prove a read uses an initialized x0..x17, or the zero register only in an
 * encoding field that cannot denote SP. A64 position 31 is not uniformly XZR.
 */
export function xaBeA64LeafReadP(r: unknown, defs: unknown, zrP: unknown): unknown {
  return al_or(
    (al_truthy(zrP) ? al_equal(r, 31n) : null),
    () => (
      numberp(r) &&
      (
        al_bool((r >= 0n)) &&
        (al_bool((r <= 17n)) && al_bool((!((defs & al_wrap((1n << (r & 63n)))) === 0n))))
      )
    )
  );
}

/** Check the read operands of a whitelist entry, each identified by MIR position. */
export function xaBeA64LeafReadsP(ins: unknown, positions: unknown, defs: unknown, zrP: unknown): unknown {
  return (
    (positions === null)
      ? true
      : (
        al_truthy(xaBeA64LeafReadP(nth(head(positions), ins), defs, zrP))
          ? xaBeA64LeafReadsP(ins, tail(positions), defs, zrP)
          : null
      )
  );
}

/**
 * Check one opcode's exact shape and operand positions, and generate its
 * definite writes. Reading flags is checked before, never after, defining them.
 */
export function xaBeA64LeafTransfer(ins: unknown, defs: unknown, arity: unknown, reads: unknown, zrP: unknown, writeP: unknown, ccPos: unknown, flagsDef: unknown): unknown {
  const dst = nth(1n, ins);
  const cc = (al_truthy(ccPos) ? xaBeA64LeafCcMask(nth(ccPos, ins)) : 0n);
  if (((xaListLen(ins) === arity) &&
    ((!al_truthy(writeP)) || (numberp(dst) && (dst >= 0n) && (dst <= 17n))) &&
    (cc >= 0n) &&
    ((cc & defs) === cc) &&
    al_truthy(xaBeA64LeafReadsP(ins, reads, defs, zrP)))) {
    return (defs | al_wrap((flagsDef + (al_truthy(writeP) ? al_wrap((1n << (dst & 63n))) : 0n))));
  } else {
    return sym("fail");
  }
}

/** True when `r` is an AAPCS64 caller-saved volatile FPR (`d0..d7` or `d16..d31`; `d8..d15` are callee-saved). */
export function xaBeA64LeafFprOkP(r: unknown): unknown {
  return (
    numberp(r) &&
    ((al_bool((r >= 0n)) && al_bool((r <= 7n))) || (al_bool((r >= 16n)) && al_bool((r <= 31n))))
  );
}

/** Prove an FPR read uses an initialized volatile `d0..d7` or `d16..d31` (tracked in bits 24..55 of `defs`). */
export function xaBeA64LeafFreadP(r: unknown, defs: unknown): unknown {
  return (
    al_truthy(xaBeA64LeafFprOkP(r))
      ? al_bool((!((defs & al_wrap((1n << (al_wrap((24n + r)) & 63n)))) === 0n)))
      : null
  );
}

/** Tail-recursively check FPR read operands at MIR positions `positions`. */
export function xaBeA64LeafFreadsP(ins: unknown, positions: unknown, defs: unknown): unknown {
  if ((positions === null)) {
    return true;
  } else if (al_truthy(xaBeA64LeafFreadP(nth(head(positions), ins), defs))) {
    return xaBeA64LeafFreadsP(ins, tail(positions), defs);
  } else {
    return null;
  }
}

/** Check one scalar FP MIR instruction's shape, GPR/FPR reads, condition code, and definite GPR/FPR/NZCV writes. */
export function xaBeA64LeafFtransfer(ins: unknown, defs: unknown, arity: unknown, greads: unknown, freads: unknown, zrP: unknown, wkind: unknown, ccPos: unknown, flagsDef: unknown): unknown {
  const dst = nth(1n, ins);
  const cc = (al_truthy(ccPos) ? xaBeA64LeafCcMask(nth(ccPos, ins)) : 0n);
  const wOk = ((wkind === null) ? true : (al_eq(wkind, sym("fpr")) ? xaBeA64LeafFprOkP(dst) : (numberp(dst) && (al_bool((dst >= 0n)) && al_bool((dst <= 17n))))));
  const wBit = ((wkind === null) ? 0n : (al_eq(wkind, sym("fpr")) ? al_wrap((1n << (al_wrap((24n + dst)) & 63n))) : al_wrap((1n << (dst & 63n)))));
  if (((xaListLen(ins) === arity) &&
    al_truthy(wOk) &&
    (cc >= 0n) &&
    ((cc & defs) === cc) &&
    al_truthy(xaBeA64LeafReadsP(ins, greads, defs, zrP)) &&
    al_truthy(xaBeA64LeafFreadsP(ins, freads, defs)))) {
    return (defs | al_wrap((flagsDef + wBit)));
  } else {
    return sym("fail");
  }
}

/**
 * MIR allowlist, with explicit architectural read/write fields. No framing,
 * SP, platform register x18, TC, callee-saved GPR/FPR (`x19..x30`, `d8..d15`),
 * memory (except `rt_val_t`), call, indirect control flow, division, or syscall.
 */
export function xaBeA64LeafMins(ins: unknown, defs: unknown): unknown {
  switch (head(ins)) {
    case sym("lbl"):
    {
      return defs;
    }
    case sym("nop"):
    case sym("ret"):
    {
      return xaBeA64LeafTransfer(ins, defs, 1n, null, null, null, null, 0n);
    }
    case sym("b"):
    {
      return xaBeA64LeafTransfer(ins, defs, 2n, null, null, null, null, 0n);
    }
    case sym("bcond"):
    case sym("bcond-far"):
    {
      return xaBeA64LeafTransfer(ins, defs, 3n, null, null, null, 1n, 0n);
    }
    case sym("cbz"):
    case sym("cbnz"):
    case sym("cbz-far"):
    case sym("cbnz-far"):
    {
      return xaBeA64LeafTransfer(ins, defs, 3n, [1n], null, null, null, 0n);
    }
    case sym("tbz"):
    case sym("tbnz"):
    case sym("tbz-far"):
    case sym("tbnz-far"):
    {
      return xaBeA64LeafTransfer(ins, defs, 4n, [1n], null, null, null, 0n);
    }
    case sym("movz"):
    case sym("movn"):
    {
      return xaBeA64LeafTransfer(ins, defs, 4n, null, null, true, null, 0n);
    }
    case sym("movk"):
    {
      return xaBeA64LeafTransfer(ins, defs, 4n, [1n], null, true, null, 0n);
    }
    case sym("mov-rr"):
    case sym("neg-r"):
    case sym("mvn-r"):
    case sym("clz"):
    case sym("rbit"):
    case sym("rev"):
    case sym("rev32"):
    {
      return xaBeA64LeafTransfer(ins, defs, 3n, [2n], null, true, null, 0n);
    }
    case sym("add-i"):
    case sym("sub-i"):
    case sym("add-i12"):
    case sym("sub-i12"):
    case sym("ror-i32"):
    {
      return xaBeA64LeafTransfer(ins, defs, 4n, [2n], null, true, null, 0n);
    }
    case sym("ubfm"):
    case sym("sbfm"):
    case sym("and-bm"):
    case sym("orr-bm"):
    case sym("eor-bm"):
    case sym("and-bm0"):
    case sym("orr-bm0"):
    case sym("eor-bm0"):
    {
      return xaBeA64LeafTransfer(ins, defs, 5n, [2n], null, true, null, 0n);
    }
    case sym("add-r"):
    case sym("sub-r"):
    case sym("and-r"):
    case sym("bic-r"):
    case sym("orr-r"):
    case sym("orn-r"):
    case sym("eor-r"):
    case sym("mul"):
    case sym("smulh"):
    case sym("umulh"):
    case sym("lslv"):
    case sym("lsrv"):
    case sym("asrv"):
    case sym("rorv"):
    case sym("rorv32"):
    {
      return xaBeA64LeafTransfer(ins, defs, 4n, [2n, 3n], true, true, null, 0n);
    }
    case sym("madd"):
    case sym("msub"):
    {
      return xaBeA64LeafTransfer(ins, defs, 5n, [2n, 3n, 4n], true, true, null, 0n);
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
      return xaBeA64LeafTransfer(ins, defs, 5n, [2n, 3n], true, true, null, 0n);
    }
    case sym("adds-r"):
    case sym("subs-r"):
    {
      return xaBeA64LeafTransfer(ins, defs, 4n, [2n, 3n], true, true, null, 15728640n);
    }
    case sym("adds-i"):
    case sym("subs-i"):
    case sym("adds-i12"):
    case sym("subs-i12"):
    {
      return xaBeA64LeafTransfer(ins, defs, 4n, [2n], null, true, null, 15728640n);
    }
    case sym("cmp-i"):
    case sym("cmn-i"):
    case sym("cmp-i12"):
    case sym("cmn-i12"):
    case sym("tst-bm"):
    case sym("tst-bm0"):
    {
      return xaBeA64LeafTransfer(ins, defs, (al_truthy(xaBeA64InListP(head(ins), [sym("tst-bm"), sym("tst-bm0")])) ? 4n : 3n), [1n], null, null, null, 15728640n);
    }
    case sym("cmp-r"):
    case sym("cmp-r-asr63"):
    case sym("tst-r"):
    {
      return xaBeA64LeafTransfer(ins, defs, 3n, [1n, 2n], true, null, null, 15728640n);
    }
    case sym("cmp-r-lsl"):
    case sym("cmp-r-lsr"):
    case sym("cmp-r-asr"):
    case sym("tst-r-lsl"):
    case sym("tst-r-lsr"):
    case sym("tst-r-asr"):
    {
      return xaBeA64LeafTransfer(ins, defs, 4n, [1n, 2n], true, null, null, 15728640n);
    }
    case sym("ccmp-i"):
    {
      return xaBeA64LeafTransfer(ins, defs, 5n, [1n], true, null, 4n, 15728640n);
    }
    case sym("csel"):
    case sym("csinc"):
    case sym("csinv"):
    case sym("csneg"):
    {
      return xaBeA64LeafTransfer(ins, defs, 5n, [2n, 3n], true, true, 4n, 0n);
    }
    case sym("cset"):
    {
      return xaBeA64LeafTransfer(ins, defs, 3n, null, null, true, 2n, 0n);
    }
    case sym("adr-ldr-x"):
    {
      if (al_equal(nth(2n, ins), "rt_val_t")) {
        return xaBeA64LeafTransfer(ins, defs, 3n, null, null, true, null, 0n);
      } else {
        return sym("fail");
      }
    }
    case sym("fadd-d"):
    case sym("fsub-d"):
    case sym("fmul-d"):
    case sym("fdiv-d"):
    {
      return xaBeA64LeafFtransfer(ins, defs, 4n, null, [2n, 3n], null, sym("fpr"), null, 0n);
    }
    case sym("fsqrt-d"):
    case sym("frintm-d"):
    case sym("frintp-d"):
    case sym("frintz-d"):
    case sym("fmov-dd"):
    {
      return xaBeA64LeafFtransfer(ins, defs, 3n, null, [2n], null, sym("fpr"), null, 0n);
    }
    case sym("fmadd-d"):
    case sym("fmsub-d"):
    {
      return xaBeA64LeafFtransfer(ins, defs, 5n, null, [2n, 3n, 4n], null, sym("fpr"), null, 0n);
    }
    case sym("fmov-dx"):
    case sym("scvtf-dx"):
    {
      return xaBeA64LeafFtransfer(ins, defs, 3n, [2n], null, true, sym("fpr"), null, 0n);
    }
    case sym("fmov-xd"):
    {
      return xaBeA64LeafFtransfer(ins, defs, 3n, null, [2n], null, sym("gpr"), null, 0n);
    }
    case sym("fcmp-d"):
    {
      return xaBeA64LeafFtransfer(ins, defs, 3n, null, [1n, 2n], null, null, null, 15728640n);
    }
    case sym("fcsel-d"):
    {
      return xaBeA64LeafFtransfer(ins, defs, 5n, null, [2n, 3n], null, sym("fpr"), 4n, 0n);
    }
    default:
    {
      return sym("fail");
    }
  }
}

/** Locate the direct branch label; all other instructions fall through or return. */
export function xaBeA64LeafBranchPos(op: unknown): unknown {
  switch (op) {
    case sym("b"):
    {
      return 1n;
    }
    case sym("bcond"):
    case sym("bcond-far"):
    case sym("cbz"):
    case sym("cbnz"):
    case sym("cbz-far"):
    case sym("cbnz-far"):
    {
      return 2n;
    }
    case sym("tbz"):
    case sym("tbnz"):
    case sym("tbz-far"):
    case sym("tbnz-far"):
    {
      return 3n;
    }
    default:
    {
      return null;
    }
  }
}

/**
 * Prove reachable instructions and join their definitely initialized GPRs and
 * individual NZCV bits by intersection. Flags and scratch cannot come from C,
 * a removed check, or only one predecessor. Back edges must satisfy the same
 * proof; a branch outside the clone or a reachable falloff fails closed.
 */
export function xaBeA64LeafMirOkP(code: unknown, labels: unknown, wl: unknown, seen: unknown, retTy: unknown): unknown {
  if ((wl === null)) {
    return seen;
  } else {
    const pc = head(head(wl));
    const incoming = tail(head(wl));
    const old = (seen.get(pc) ?? null);
    const defs = ((old === null) ? incoming : (old & incoming));
    if (((pc === null) || (pc >= al_len(code)))) {
      return sym("fail");
    } else if (al_equal(defs, old)) {
      return xaBeA64LeafMirOkP(code, labels, tail(wl), seen, retTy);
    } else {
      const ins = al_at(code, pc);
      const op = head(ins);
      const dst = xaBeA64LeafBranchPos(op);
      const next = xaBeA64LeafMins(ins, defs);
      const target = (al_truthy(dst) ? (labels.get(nth(dst, ins)) ?? null) : null);
      const seen1 = mapPut(seen, pc, defs);
      if ((al_eq(next, sym("fail")) || (al_truthy(dst) && (target === null)))) {
        return sym("fail");
      } else if (al_eq(op, sym("ret"))) {
        if (al_truthy((al_equal(retTy, "void") ? true : (al_equal(retTy, "f64") ? xaBeA64LeafFreadP(0n, defs) : xaBeA64LeafReadP(0n, defs, null))))) {
          return xaBeA64LeafMirOkP(code, labels, tail(wl), seen1, retTy);
        } else {
          return sym("fail");
        }
      } else {
        return xaBeA64LeafMirOkP(code, labels, (() => {
          const fall = (al_eq(op, sym("b")) ? tail(wl) : cons(cons(al_wrap((pc + 1n)), next), tail(wl)));
          if (al_truthy(dst)) {
            return cons(cons(target, next), fall);
          } else {
            return fall;
          }
        })(), seen1, retTy);
      }
    }
  }
}

/** Allocate private labels by instruction index, independent of source spelling. */
export function xaBeA64LeafLabel(pfx: unknown, pc: unknown): unknown {
  return (pfx + al_str(pc));
}

/**
 * Copy only verified instructions. Short local branches are in range by the
 * clone size cap; no linker veneers or encoder scratch operands are needed.
 */
export function xaBeA64LeafEmit(code: unknown, i: unknown, labels: unknown, seen: unknown, pfx: unknown, retTy: unknown, acc: unknown): unknown {
  if ((i >= al_len(code))) {
    return reverse(acc);
  } else {
    const ins = al_at(code, i);
    const op = head(ins);
    const pos = xaBeA64LeafBranchPos(op);
    const l = (al_truthy(pos) ? xaBeA64LeafLabel(pfx, (labels.get(nth(pos, ins)) ?? null)) : null);
    const a = ((!seen.has(i)) ? acc : (al_eq(op, sym("lbl")) ? cons([sym("lbl"), xaBeA64LeafLabel(pfx, i)], acc) : (al_eq(op, sym("b")) ? cons([sym("b"), l], acc) : (al_truthy(xaBeA64InListP(
      op,
      [sym("bcond"), sym("bcond-far"), sym("cbz"), sym("cbnz"), sym("cbz-far"), sym("cbnz-far")]
    )) ? cons(
      [
        (() => {
          switch (op) {
            case sym("bcond-far"):
            {
              return sym("bcond");
            }
            case sym("cbz-far"):
            {
              return sym("cbz");
            }
            case sym("cbnz-far"):
            {
              return sym("cbnz");
            }
            default:
            {
              return op;
            }
          }
        })(),
        nth(1n, ins),
        l
      ],
      acc
    ) : ((!(pos === null)) ? cons(
      [
        (al_truthy(xaBeA64InListP(op, [sym("tbz"), sym("tbz-far")])) ? sym("tbz") : sym("tbnz")),
        nth(1n, ins),
        nth(2n, ins),
        l
      ],
      acc
    ) : (al_eq(op, sym("ret")) ? cons(
      ins,
      ((al_equal(retTy, "i64") || al_equal(retTy, "int")) ? cons([sym("sbfm"), 0n, 0n, 3n, 63n], acc) : (al_equal(retTy, "bool") ? cons([sym("cset"), 0n, "ne"], cons([sym("cmp-i"), 0n, 7n], acc)) : acc))
    ) : cons(ins, acc)))))));
    return xaBeA64LeafEmit(code, al_wrap((i + 1n)), labels, seen, pfx, retTy, a);
  }
}

/**
 * Omit only the exact single-value return bookkeeping, which the C ABI cannot
 * observe. Its reads and all other TC stores remain forbidden.
 */
export function xaBeA64LeafStripMv(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if (al_equal(head(xs), [sym("str-x"), 31n, 28n, 224n])) {
    return xaBeA64LeafStripMv(tail(xs), acc);
  } else {
    return xaBeA64LeafStripMv(tail(xs), cons(head(xs), acc));
  }
}

/**
 * Drop zero-byte `-g` DWARF statement/marker labels (`xdbg_*`) before cloning so
 * `-g` and non-`-g` builds produce byte-identical leaf clones (any branch to a
 * stripped label fails closed in `xa-be-a64-leaf-mir-ok-p`).
 */
export function xaBeA64LeafStripDbg(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((pairp(head(xs)) &&
    al_eq(head(head(xs)), sym("lbl")) &&
    stringp(nth(1n, head(xs))) &&
    al_truthy(xaDwPrefixP(nth(1n, head(xs)), "xdbg_")))) {
    return xaBeA64LeafStripDbg(tail(xs), acc);
  } else {
    return xaBeA64LeafStripDbg(tail(xs), cons(head(xs), acc));
  }
}

/** Verify and clone the compiled body with `ngpr` GPR and `nfpr` FPR inputs, or decline cleanly. */
export function xaBeA64LeafCloneFp(ir: unknown, flbl: unknown, cSym: unknown, fixr: unknown, ngpr: unknown, nfpr: unknown, retTy: unknown): unknown {
  const rest = (
    (pairp(ir) && al_equal(head(ir), [sym("lbl"), flbl]))
      ? xaBeA64LeafStripDbg(tail(ir), null)
      : sym("fail")
  );
  if (((!(al_eq(rest, sym("fail")))) && (xaListLen(rest) <= 2048n))) {
    const body = xaBeA64LeafStripHead(xaBeA64LeafStripMv(xaBeA64LeafStackTail(rest), null), fixr, null);
    const labels = xaBeA64LeafLabels(body, 0n, new Map(), mapPut(new Map(), al_str(flbl), true));
    const code = xaAirListToVec(body);
    const initDefs = (al_wrap((al_wrap((1n << (ngpr & 63n))) - 1n)) | al_wrap((al_wrap((al_wrap((1n << (nfpr & 63n))) - 1n)) << 24n)));
    const seen = (
      al_eq(labels, sym("fail"))
        ? sym("fail")
        : xaBeA64LeafMirOkP(code, labels, [cons(0n, initDefs)], new Map(), retTy)
    );
    if (al_eq(seen, sym("fail"))) {
      return null;
    } else {
      return xaBeA64LeafEmit(code, 0n, labels, seen, (".Llf_a64_" + al_str(al_len(cSym)) + "_" + cSym + "_"), retTy, [[sym("lbl"), (".Lleaf_a64_" + cSym)]]);
    }
  } else {
    return null;
  }
}

/** Verify and clone an integer/bool compiled body (zero FPR inputs) or decline without changing the export. */
export function xaBeA64LeafClone(ir: unknown, flbl: unknown, cSym: unknown, fixr: unknown, nargs: unknown, retTy: unknown): unknown {
  return xaBeA64LeafCloneFp(ir, flbl, cSym, fixr, nargs, 0n, retTy);
}

/**
 * Reject out-of-range integer/pointer args before touching any incoming C
 * register (`f64` params stay in `d0..d7` without advancing GPR index `i`).
 */
export function xaBeA64LeafCheckArgs(ps: unknown, i: unknown, slow: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else {
    const fty = xaBeX64ParamFty(head(ps));
    if (al_equal(fty, "f64")) {
      return xaBeA64LeafCheckArgs(tail(ps), i, slow, acc);
    } else {
      const a = ((al_equal(fty, "i64") || al_equal(fty, "int")) ? cons(
        [sym("bcond"), "ne", slow],
        cons([sym("cmp-r"), i, 9n], cons([sym("sbfm"), 9n, i, 0n, 60n], acc))
      ) : ((al_equal(fty, "u64") || al_equal(fty, "c-ptr") || al_equal(fty, "leaf-ptr56")) ? cons(
        [sym("cbnz"), 9n, slow],
        cons([sym("ubfm"), 9n, i, (al_equal(fty, "leaf-ptr56") ? 56n : 60n), 63n], acc)
      ) : acc));
      return xaBeA64LeafCheckArgs(tail(ps), al_wrap((i + 1n)), slow, a);
    }
  }
}

/** Tag the integer/bool scalars after the last possible fallback (`f64` params stay raw in `d0..d7`). */
export function xaBeA64LeafTagArgs(ps: unknown, i: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else {
    const fty = xaBeX64ParamFty(head(ps));
    if (al_equal(fty, "f64")) {
      return xaBeA64LeafTagArgs(tail(ps), i, acc);
    } else {
      const a = (al_equal(fty, "bool") ? (() => {
        const __th_1 = acc;
        const __th_2 = cons([sym("adr-ldr-x"), 9n, "rt_val_t"], __th_1);
        const __th_3 = cons([sym("movz"), 10n, 7n, 0n], __th_2);
        const __th_4 = cons([sym("tst-bm"), i, 0n, 7n], __th_3);
        return cons([sym("csel"), i, 9n, 10n, "ne"], __th_4);
      })() : (al_equal(fty, "i32") ? cons([sym("ubfm"), i, i, 61n, 60n], cons([sym("sbfm"), i, i, 0n, 31n], acc)) : (al_equal(fty, "u32") ? cons([sym("ubfm"), i, i, 61n, 31n], acc) : (al_equal(fty, "leaf-raw64") ? acc : (al_equal(fty, "leaf-rawbool") ? cons([sym("cset"), i, "ne"], cons([sym("tst-bm"), i, 0n, 7n], acc)) : cons([sym("ubfm"), i, i, 61n, 60n], acc))))));
      return xaBeA64LeafTagArgs(tail(ps), al_wrap((i + 1n)), a);
    }
  }
}

/**
 * Acquire publication of the lifecycle state before observing library globals.
 * All fallback branches precede argument changes; the original C ABI frame and
 * argument registers are untouched. Use direct page relocations to local data.
 */
export function xaBeA64LeafEntry(cSym: unknown, params: unknown, clone: unknown, general: unknown): unknown {
  return xaBeA64LeafEntryTags(cSym, params, clone, general, null);
}

/** Tag-aware AArch64 leaf entry: representation tags (nil for the int-only paths) pick each argument's check/packing. */
export function xaBeA64LeafEntryTags(cSym: unknown, params0: unknown, clone: unknown, general: unknown, tags: unknown): unknown {
  const params = xaBeLeafEntryParams(params0, tags);
  const slow = xaBeLeafSlowLbl(cSym);
  const guards = (() => {
    const __th_1 = [[sym("lbl"), cSym]];
    const __th_2 = cons([sym("adr-lbl"), 9n, "rt_lib_init_state"], __th_1);
    const __th_3 = cons([sym("ldar-x"), 9n, 9n], __th_2);
    const __th_4 = cons([sym("cmp-i"), 9n, 1n], __th_3);
    const __th_5 = cons([sym("bcond"), "ne", slow], __th_4);
    const __th_6 = cons([sym("adr-lbl"), 9n, "rt_lib_err_active"], __th_5);
    const __th_7 = cons([sym("ldar-x"), 9n, 9n], __th_6);
    const __th_8 = cons([sym("cbnz"), 9n, slow], __th_7);
    const __th_9 = cons([sym("adr-lbl"), 9n, "rt_lib_init_errbuf"], __th_8);
    const __th_10 = cons([sym("ldar-b"), 9n, 9n], __th_9);
    return cons([sym("cbnz"), 9n, slow], __th_10);
  })();
  const entry = xaBeA64LeafTagArgs(params, 0n, xaBeA64LeafCheckArgs(params, 0n, slow, guards));
  return xaRevPrepend(
    entry,
    cons(
      [sym("lbl"), xaBeLeafFastLbl(cSym)],
      xaAppendFast(clone, cons([sym("lbl"), slow], tail(general)))
    )
  );
}

/** Leading entry label of compiled AArch64 IR list `ir` (skipping any leading alignment directives before `('lbl l)`). */
export function xaBeA64LeafFirstLbl(ir: unknown): unknown {
  if ((ir === null)) {
    return null;
  } else if ((pairp(head(ir)) && al_eq(head(head(ir)), sym("lbl")) && stringp(nth(1n, head(ir))))) {
    return nth(1n, head(ir));
  } else if ((pairp(head(ir)) &&
    al_truthy(xaBeX64LeafInP(
      head(head(ir)),
      [sym("align"), sym("align8"), sym("align16"), sym("align32"), sym("p2align")]
    )))) {
    return xaBeA64LeafFirstLbl(tail(ir));
  } else {
    return null;
  }
}

/**
 * Pair each AIR function with its emitted AArch64 body, keyed by the backend
 * entry label so the C declaration cannot pick a different implementation.
 */
export function xaBeA64LeafIndex(funcs: unknown, irs: unknown, idx: unknown): unknown {
  if (((funcs === null) || (irs === null))) {
    return idx;
  } else {
    const ir = head(irs);
    const l = xaBeA64LeafFirstLbl(ir);
    return xaBeA64LeafIndex(tail(funcs), tail(irs), (stringp(l) ? mapPut(idx, l, (idx.has(l) ? null : cons(head(funcs), ir))) : idx));
  }
}

/**
 * Build the verified AArch64 register-only leaf body clone of export d (target label flbl) from idx as
 * `(clone . tags)` (tags nil for the int-only path), or nil. Unified clones holding a `(trap "leaf_bail")` decline:
 * lowering it needs the explicit internal clone context of the framed Tier-2 codegen (Section 3.5).
 */
export function xaBeA64LeafCloneTryTags(d: unknown, flbl: unknown, idx: unknown): unknown {
  const hit = ((idx === null) ? null : (idx.get(flbl) ?? null));
  const cSym = xaFfiExpCSym(d);
  const ps = xaFfiExpParams(d);
  const rt = al_str(xaFfiExpRet(d));
  const hasF64 = (al_equal(rt, "f64") ? true : xaBeLeafHasF64P(ps));
  const okHdr = (
    pairp(hit)
      ? (
        al_truthy(xaBeA64LeafSigOkP(ps, rt, 0n))
          ? al_equal(stringDowncase(al_str(xaAirFnName(head(hit)))), stringDowncase(al_str(xaFfiExpAlienFn(d))))
          : null
      )
      : null
  );
  if ((!al_truthy(okHdr))) {
    return null;
  } else if (al_truthy(hasF64)) {
    const u = xaBeLeafUnboxAirTags(head(hit), ps, rt);
    const cl = (
      ((u === null) || al_truthy(xaBeLeafFnHasBailP(head(u))))
        ? null
        : xaBeA64LeafCompileCloneTags(head(u), flbl, cSym, ps, tail(u))
    );
    if ((cl === null)) {
      return null;
    } else {
      return cons(cl, tail(u));
    }
  } else if (al_truthy(xaBeX64LeafAirOkP(head(hit), ps, rt))) {
    const cl = xaBeA64LeafClone(tail(hit), flbl, cSym, xaBeA64LeafFixRegs(ps, 0n, null), xaListLen(ps), rt);
    if ((cl === null)) {
      return null;
    } else {
      return cons(cl, null);
    }
  } else {
    return null;
  }
}

/** Legacy clone entry for the shared freestanding trampoline (packs arguments without representation tags). */
export function xaBeA64LeafCloneTry(d: unknown, flbl: unknown, idx: unknown): unknown {
  const r = xaBeA64LeafCloneTryTags(d, flbl, idx);
  if ((pairp(r) && al_truthy(xaBeLeafLegacyTagsP(tail(r))))) {
    return head(r);
  } else {
    return null;
  }
}

/** Keep the ordinary trampoline unless both independent proofs pass (target-aware entry for Wave 4A-3). */
export function xaBeA64LeafTrampTd(d: unknown, flbl: unknown, idx: unknown, general: unknown, td: unknown): unknown {
  return xaBeA64LeafTramp3TryTd(d, flbl, idx, general, td);
}

/** Legacy 4-arg entry defaulting target descriptor to aarch64-linux. */
export function xaBeA64LeafTramp(d: unknown, flbl: unknown, idx: unknown, general: unknown): unknown {
  return xaBeA64LeafTrampTd(d, flbl, idx, general, null);
}

/** Common entry shape for MIR mutation cases, with a genuinely dead failure block. */
export function xaBeA64LeafStIr(mid: unknown): unknown {
  return xaAppendFast(
    [
      [sym("lbl"), "f"],
      [sym("ldr-x"), 16n, 28n, 504n],
      [sym("cmp-sp"), 31n, 16n],
      [sym("bcond"), "ls", "rt_sb_stack_err"],
      [sym("tst-bm"), 0n, 0n, 2n],
      [sym("bcond"), "ne", 91n]
    ],
    xaAppendFast(
      mid,
      [
        [sym("lbl"), 91n],
        [sym("stp-pre"), 29n, 30n, 31n, -2n],
        [sym("bl"), "rt_err_i64_val"],
        [sym("brk"), 0n]
      ]
    )
  );
}

/** Assert a table of expected clone decisions without ever assembling illicit IR. */
export function xaBeA64LeafStMir(cases: unknown, n: unknown): unknown {
  if ((cases === null)) {
    return n;
  } else {
    const row = head(cases);
    const body = nth(2n, row);
    const ir = (al_eq(head(head(body)), sym("lbl")) ? body : xaBeA64LeafStIr(body));
    const out = xaBeA64LeafClone(ir, "f", "test", [0n], 2n, "i64");
    const ok = al_bool((!(out === null)));
    if (al_equal(ok, nth(1n, row))) {
      return xaBeA64LeafStMir(tail(cases), al_wrap((n + 1n)));
    } else {
      throw new Error(("A64 leaf MIR selftest: " + al_str(head(row)) + " got " + al_str(out)));
    }
  }
}

/** Parse an AIR-L mutation with the native reader and apply the A64 proof. */
export function xaBeA64LeafStAir(source: unknown, params: unknown, rt: unknown): unknown {
  const pr = xaAirParseStr(source);
  if (al_truthy(xaAirErrP(pr))) {
    throw new Error(("A64 leaf AIR selftest parse failed: " + al_str(tail(pr))));
  } else {
    return xaBeA64LeafAirOkP(head(xaAirModFuncs(tail(pr))), params, rt);
  }
}

/**
 * Exercise invalid ABI reads, frame and memory effects, label collisions, and
 * stale NZCV/scratch across branches, as well as the shared AIR fixnum proof.
 */
export function xaBeA64LeafSelftest(): unknown {
  const nm = xaBeA64LeafStMir([
    [sym("add"), true, [[sym("add-i"), 0n, 0n, 8n], [sym("str-x"), 31n, 28n, 224n], [sym("ret")]]],
    [sym("ret"), true, [[sym("ret")]]],
    [sym("safe-t-load"), true, [[sym("adr-ldr-x"), 0n, "rt_val_t"], [sym("ret")]]],
    [sym("wrong-pc-load"), null, [[sym("adr-ldr-x"), 0n, "some_data"], [sym("ret")]]],
    [sym("other-t-load"), null, [[sym("adrp-ldr-lbl"), 0n, "rt_val_t", 64n, 1n], [sym("ret")]]],
    [sym("call"), null, [[sym("bl"), "rt_f"], [sym("ret")]]],
    [sym("blr"), null, [[sym("blr"), 0n], [sym("ret")]]],
    [sym("indirect"), null, [[sym("br"), 0n]]],
    [sym("syscall"), null, [[sym("svc"), 0n], [sym("ret")]]],
    [sym("break"), null, [[sym("brk"), 0n]]],
    [sym("divide"), null, [[sym("udiv"), 0n, 0n, 1n], [sym("ret")]]],
    [
      sym("fp-ok"),
      true,
      [[sym("fmov-dx"), 0n, 1n], [sym("fadd-d"), 0n, 0n, 0n], [sym("fmov-xd"), 0n, 0n], [sym("ret")]]
    ],
    [sym("fp-callee-save"), null, [[sym("fmov-dx"), 8n, 1n], [sym("ret")]]],
    [sym("fp-uninit"), null, [[sym("fadd-d"), 0n, 0n, 1n], [sym("ret")]]],
    [sym("fp-mem"), null, [[sym("ldr-d"), 0n, 1n, 0n], [sym("ret")]]],
    [sym("tls"), null, [[sym("mrs-tpidr"), 0n], [sym("ret")]]],
    [sym("store"), null, [[sym("str-x"), 0n, 1n, 0n], [sym("ret")]]],
    [sym("load"), null, [[sym("ldr-x"), 0n, 1n, 0n], [sym("ret")]]],
    [sym("atomic"), null, [[sym("ldar-x"), 0n, 1n], [sym("ret")]]],
    [sym("mv-load"), null, [[sym("ldr-x"), 0n, 28n, 224n], [sym("ret")]]],
    [sym("mv-write"), null, [[sym("str-x"), 0n, 28n, 224n], [sym("ret")]]],
    [sym("callee-save"), null, [[sym("mov-rr"), 19n, 0n], [sym("ret")]]],
    [sym("callee-read"), null, [[sym("mov-rr"), 0n, 27n], [sym("ret")]]],
    [sym("tc"), null, [[sym("mov-rr"), 0n, 28n], [sym("ret")]]],
    [sym("x18"), null, [[sym("mov-rr"), 0n, 18n], [sym("ret")]]],
    [sym("x18-write"), null, [[sym("movz"), 18n, 0n, 0n], [sym("ret")]]],
    [sym("x29"), null, [[sym("mov-rr"), 0n, 29n], [sym("ret")]]],
    [sym("x30"), null, [[sym("mov-rr"), 0n, 30n], [sym("ret")]]],
    [sym("sp-src"), null, [[sym("add-i"), 0n, 31n, 0n], [sym("ret")]]],
    [sym("sp-dst"), null, [[sym("sub-i"), 31n, 0n, 0n], [sym("ret")]]],
    [sym("sp-cmp"), null, [[sym("cmp-i"), 31n, 0n], [sym("ret")]]],
    [sym("zr-select"), true, [[sym("cmp-i"), 0n, 0n], [sym("csel"), 0n, 1n, 31n, "ne"], [sym("ret")]]],
    [sym("stack-scratch-read"), null, [[sym("mov-rr"), 0n, 16n], [sym("ret")]]],
    [sym("ip1-read"), null, [[sym("mov-rr"), 0n, 17n], [sym("ret")]]],
    [
      sym("ip0-defined"),
      true,
      [[sym("adr-ldr-x"), 16n, "rt_val_t"], [sym("mov-rr"), 0n, 16n], [sym("ret")]]
    ],
    [sym("ip1-defined"), true, [[sym("movz"), 17n, 8n, 0n], [sym("add-r"), 0n, 0n, 17n], [sym("ret")]]],
    [sym("caller-scratch-read"), null, [[sym("mov-rr"), 0n, 9n], [sym("ret")]]],
    [sym("partial-write"), null, [[sym("movk"), 2n, 12n, 0n], [sym("mov-rr"), 0n, 2n], [sym("ret")]]],
    [
      sym("scratch-defined"),
      true,
      [[sym("movz"), 9n, 12n, 0n], [sym("movk"), 9n, 4n, 16n], [sym("mov-rr"), 0n, 9n], [sym("ret")]]
    ],
    [
      sym("scratch-join"),
      null,
      [
        [sym("cbz"), 0n, 10n],
        [sym("movz"), 9n, 12n, 0n],
        [sym("lbl"), 10n],
        [sym("mov-rr"), 0n, 9n],
        [sym("ret")]
      ]
    ],
    [
      sym("flags-label"),
      null,
      [[sym("mov-rr"), 1n, 0n], [sym("lbl"), 2n], [sym("cset"), 0n, "eq"], [sym("ret")]]
    ],
    [sym("flags-shift"), null, [[sym("ubfm"), 0n, 0n, 61n, 60n], [sym("cset"), 0n, "cs"], [sym("ret")]]],
    [
      sym("flags-carry"),
      null,
      [[sym("add-i"), 1n, 0n, 8n], [sym("csel"), 0n, 0n, 1n, "cs"], [sym("ret")]]
    ],
    [sym("flags-nv"), null, [[sym("cset"), 0n, "ge"], [sym("ret")]]],
    [sym("flags-v"), null, [[sym("cset"), 0n, "vs"], [sym("ret")]]],
    [
      sym("flags-jump"),
      null,
      [[sym("b"), 2n], [sym("lbl"), 2n], [sym("csinc"), 0n, 0n, 1n, "le"], [sym("ret")]]
    ],
    [
      sym("flags-cbz-taken"),
      null,
      [[sym("cbz"), 0n, 2n], [sym("ret")], [sym("lbl"), 2n], [sym("cset"), 0n, "hi"], [sym("ret")]]
    ],
    [
      sym("flags-tbz-fallthrough"),
      null,
      [[sym("tbz"), 0n, 0n, 2n], [sym("cset"), 0n, "ls"], [sym("ret")], [sym("lbl"), 2n], [sym("ret")]]
    ],
    [
      sym("flags-join"),
      null,
      [
        [sym("cbnz"), 0n, 2n],
        [sym("cmp-i"), 0n, 0n],
        [sym("lbl"), 2n],
        [sym("cset"), 0n, "ne"],
        [sym("ret")]
      ]
    ],
    [
      sym("flags-loop"),
      null,
      [[sym("nop")], [sym("lbl"), 2n], [sym("cset"), 0n, "mi"], [sym("cmp-i"), 0n, 0n], [sym("b"), 2n]]
    ],
    [
      sym("flags-branch"),
      null,
      [[sym("bcond"), "ne", 2n], [sym("ret")], [sym("lbl"), 2n], [sym("ret")]]
    ],
    [sym("flags-ccmp"), null, [[sym("ccmp-i"), 0n, 0n, 4n, "eq"], [sym("ret")]]],
    [
      sym("flags-new"),
      true,
      [
        [sym("cmp-i"), 0n, 0n],
        [sym("b"), 2n],
        [sym("lbl"), 2n],
        [sym("ccmp-i"), 1n, 0n, 4n, "eq"],
        [sym("cset"), 0n, "vs"],
        [sym("ret")]
      ]
    ],
    [sym("tst-defines-cv"), true, [[sym("tst-bm"), 0n, 0n, 1n], [sym("cset"), 0n, "hs"], [sym("ret")]]],
    [sym("reach-trap"), null, [[sym("cbz"), 0n, 91n], [sym("ret")]]],
    [sym("branch-ext"), null, [[sym("b"), "elsewhere"]]],
    [sym("branch-entry"), null, [[sym("b"), "f"]]],
    [sym("branch-entry-alias"), null, [[sym("b"), sym("f")]]],
    [sym("branch-missing"), null, [[sym("tbz"), 0n, 0n, 77n], [sym("ret")]]],
    [
      sym("branch-local"),
      true,
      [
        [sym("tbnz-far"), 0n, 63n, 2n],
        [sym("ret")],
        [sym("lbl"), 2n],
        [sym("neg-r"), 0n, 0n],
        [sym("ret")]
      ]
    ],
    [
      sym("loop"),
      true,
      [
        [sym("nop")],
        [sym("lbl"), "loop"],
        [sym("sub-i"), 0n, 0n, 1n],
        [sym("cbnz"), 0n, "loop"],
        [sym("ret")]
      ]
    ],
    [sym("dup-label"), null, [[sym("ret")], [sym("lbl"), 91n], [sym("ret")]]],
    [sym("dup-spelling"), null, [[sym("ret")], [sym("lbl"), "91"], [sym("ret")]]],
    [sym("dup-entry"), null, [[sym("ret")], [sym("lbl"), sym("f")], [sym("ret")]]],
    [sym("wrong-entry"), null, [[sym("lbl"), "g"], [sym("ret")]]],
    [sym("no-return"), null, [[sym("lbl"), "f"], [sym("movz"), 0n, 0n, 0n]]],
    [
      sym("flag-after-stack"),
      null,
      [
        [sym("lbl"), "f"],
        [sym("ldr-x"), 16n, 28n, 504n],
        [sym("cmp-sp"), 31n, 16n],
        [sym("bcond"), "ls", "rt_sb_stack_err"],
        [sym("cset"), 0n, "eq"],
        [sym("ret")]
      ]
    ],
    [
      sym("stack-late"),
      null,
      [
        [sym("lbl"), "f"],
        [sym("mov-rr"), 0n, 1n],
        [sym("ldr-x"), 16n, 28n, 504n],
        [sym("cmp-sp"), 31n, 16n],
        [sym("bcond"), "ls", "rt_sb_stack_err"],
        [sym("ret")]
      ]
    ],
    [
      sym("tag-copy"),
      true,
      [
        [sym("lbl"), "f"],
        [sym("mov-rr"), 1n, 0n],
        [sym("tst-bm"), 1n, 0n, 2n],
        [sym("bcond"), "ne", 91n],
        [sym("ret")],
        [sym("lbl"), 91n],
        [sym("brk"), 0n]
      ]
    ],
    [
      sym("tag-killed"),
      null,
      [
        [sym("lbl"), "f"],
        [sym("mov-rr"), 0n, 1n],
        [sym("tst-bm"), 0n, 0n, 2n],
        [sym("bcond"), "ne", 91n],
        [sym("ret")],
        [sym("lbl"), 91n],
        [sym("brk"), 0n]
      ]
    ],
    [
      sym("tag-late"),
      null,
      [
        [sym("lbl"), "f"],
        [sym("lbl"), 2n],
        [sym("tst-bm"), 0n, 0n, 2n],
        [sym("bcond"), "ne", 91n],
        [sym("ret")],
        [sym("lbl"), 91n],
        [sym("brk"), 0n]
      ]
    ],
    [
      sym("tag-other-mask"),
      null,
      [
        [sym("lbl"), "f"],
        [sym("tst-bm"), 0n, 0n, 3n],
        [sym("bcond"), "ne", 91n],
        [sym("ret")],
        [sym("lbl"), 91n],
        [sym("brk"), 0n]
      ]
    ],
    [
      sym("dbg-labels-transparent"),
      true,
      [
        [sym("lbl"), "f"],
        [sym("lbl"), "xdbg_f_0"],
        [sym("ldr-x"), 16n, 28n, 504n],
        [sym("cmp-sp"), 31n, 16n],
        [sym("bcond"), "ls", "rt_sb_stack_err"],
        [sym("lbl"), "xdbg_f_1"],
        [sym("tst-bm"), 0n, 0n, 2n],
        [sym("bcond"), "ne", 91n],
        [sym("add-i"), 0n, 0n, 8n],
        [sym("ret")],
        [sym("lbl"), 91n],
        [sym("brk"), 0n]
      ]
    ],
    [
      sym("dbg-branch-fails"),
      null,
      [[sym("lbl"), "f"], [sym("lbl"), "xdbg_f_0"], [sym("b"), "xdbg_f_0"]]
    ]
  ], 0n);
  const ip = [cons("x", "i64")];
  const bp = [cons("x", "bool")];
  const ii = [cons("n", "i64"), cons("a", "i64")];
  const ib = [cons("n", "i64"), cons("a", "bool")];
  const id = "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (ret x))))";
  const retnil = "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (v val) (h.const nil)) (ret v))))";
  const loop = xaBeX64LeafStLoopSrc("(jump hd n2 ba)", "n a");
  const na = xaBeX64LeafStLoop(
    [
      ["A-id", xaBeA64LeafStAir(id, ip, "i64"), true],
      ["A-bool", xaBeA64LeafStAir(id, bp, "bool"), true],
      ["A-bool-not-fix", xaBeA64LeafStAir(id, bp, "i64"), null],
      ["A-nil-not-fix", xaBeA64LeafStAir(retnil, ip, "i64"), null],
      ["A-nil-void", xaBeA64LeafStAir(retnil, ip, "void"), true],
      ["A-loop-fix", xaBeA64LeafStAir(loop, ii, "i64"), true],
      ["A-loop-unproven", xaBeA64LeafStAir(loop, ib, "i64"), null],
      [
        "A-unboxed",
        xaBeA64LeafStAir("(air-module m (func f ((x i64)) -> (i64) (block entry ((x i64)) (ret x))))", ip, "i64"),
        null
      ],
      ["A-duplicate-block", xaBeA64LeafAirOkP(xaBeX64LeafStDupBlkFn(), ip, "i64"), null],
      ["A-duplicate-ssa", xaBeA64LeafAirOkP(xaBeX64LeafStRedefFn(), ip, "i64"), null],
      [
        "A-eight-parameters",
        xaBeA64LeafSigOkP([head(ip), head(ip), head(ip), head(ip), head(ip), head(ip), head(ip), head(ip)], "i64", 0n),
        true
      ],
      ["A-stack-parameter", xaBeA64LeafSigOkP(ip, "i64", 8n), null],
      ["A-range-checked-return", xaBeA64LeafSigOkP(ip, "u32", 0n), null],
      ["A-f64-parameter", xaBeA64LeafSigOkP([cons("x", "f64")], "f64", 0n), true],
      ["A-f32-parameter", xaBeA64LeafSigOkP([cons("x", "f32")], "void", 0n), null]
    ],
    0n
  );
  return ("OK " + al_str(al_wrap((nm + na))));
}

/** Load a 128-bit constant `{lo, hi}` into vector register `vd` using scratch `x9`, `x10`, `v23`. */
// local
function xaA64mdLoadQ(acc: unknown, vd: unknown, lo: unknown, hi: unknown): unknown {
  const __th_1 = xaBeA64EmitImm64Onto(9n, lo, acc);
  const __th_2 = xaBeA64EmitImm64Onto(10n, hi, __th_1);
  const __th_3 = cons([sym("fmov-dx"), vd, 9n], __th_2);
  const __th_4 = cons([sym("fmov-dx"), 23n, 10n], __th_3);
  return cons([sym("v-zip1-d"), vd, vd, 23n], __th_4);
}

/** Store little-endian 32-bit words `ws` onto `[sp + off]` using scratch `x12`. */
// local
function xaA64mdStackU32s(acc: unknown, ws: unknown, off: unknown): unknown {
  if ((ws === null)) {
    return acc;
  } else {
    return xaA64mdStackU32s(cons([sym("str-w"), 12n, 31n, off], xaBeA64EmitImm64Onto(12n, head(ws), acc)), tail(ws), (off + 4n));
  }
}

/**
 * Emit `rt_media_hw_probe(x0=envp) -> x0`: checks `ALIEN_NO_HW_MEDIA=1` and Linux `AT_HWCAP` bits 1 (ASIMD -> 5)
 * and 4 (PMULL -> 7); returns 1 when envp is null or disabled.
 */
// local
function xaA64mdProbeIr(lbl: unknown): unknown {
  const a0 = xaA64mdStackU32s(cons([sym("sub-i"), 31n, 31n, 32n], [[sym("lbl"), lbl]]), [1162431553n, 1330536270n, 1599555679n, 1229210957n, 3226945n], 0n);
  return reverse(
    (() => {
      const __th_1 = a0;
      const __th_2 = cons([sym("mov-rr"), 9n, 0n], __th_1);
      const __th_3 = cons([sym("movz"), 0n, 1n, 0n], __th_2);
      const __th_4 = cons([sym("cbz"), 9n, ".La_md_ret"], __th_3);
      const __th_5 = cons([sym("lbl"), ".La_md_env"], __th_4);
      const __th_6 = cons([sym("ldr-x"), 10n, 9n, 0n], __th_5);
      const __th_7 = cons([sym("add-i"), 9n, 9n, 8n], __th_6);
      const __th_8 = cons([sym("cbz"), 10n, ".La_md_aux"], __th_7);
      const __th_9 = cons([sym("movz"), 11n, 0n, 0n], __th_8);
      const __th_10 = cons([sym("lbl"), ".La_md_cmp"], __th_9);
      const __th_11 = cons([sym("ldr-b"), 12n, 10n, 0n], __th_10);
      const __th_12 = cons([sym("ldr-rb"), 13n, 31n, 11n, 0n], __th_11);
      const __th_13 = cons([sym("cmp-r"), 12n, 13n], __th_12);
      const __th_14 = cons([sym("bcond"), "ne", ".La_md_env"], __th_13);
      const __th_15 = cons([sym("cbz"), 13n, ".La_md_ret"], __th_14);
      const __th_16 = cons([sym("add-i"), 10n, 10n, 1n], __th_15);
      const __th_17 = cons([sym("add-i"), 11n, 11n, 1n], __th_16);
      const __th_18 = cons([sym("cmp-i"), 11n, 20n], __th_17);
      const __th_19 = cons([sym("bcond"), "lo", ".La_md_cmp"], __th_18);
      const __th_20 = cons([sym("b"), ".La_md_ret"], __th_19);
      const __th_21 = cons([sym("lbl"), ".La_md_aux"], __th_20);
      const __th_22 = cons([sym("ldr-x"), 10n, 9n, 0n], __th_21);
      const __th_23 = cons([sym("ldr-x"), 11n, 9n, 8n], __th_22);
      const __th_24 = cons([sym("add-i"), 9n, 9n, 16n], __th_23);
      const __th_25 = cons([sym("cbz"), 10n, ".La_md_ret"], __th_24);
      const __th_26 = cons([sym("cmp-i"), 10n, 16n], __th_25);
      const __th_27 = cons([sym("bcond"), "ne", ".La_md_aux"], __th_26);
      const __th_28 = cons([sym("tbz"), 11n, 1n, ".La_md_ret"], __th_27);
      const __th_29 = cons([sym("movz"), 0n, 5n, 0n], __th_28);
      const __th_30 = cons([sym("tbz"), 11n, 4n, ".La_md_ret"], __th_29);
      const __th_31 = cons([sym("movz"), 0n, 7n, 0n], __th_30);
      const __th_32 = cons([sym("lbl"), ".La_md_ret"], __th_31);
      const __th_33 = cons([sym("add-i"), 31n, 31n, 32n], __th_32);
      const __th_34 = cons([sym("str-x"), 31n, 28n, 224n], __th_33);
      return cons([sym("ret")], __th_34);
    })()
  );
}

/** Fold one 128-bit PMULL accumulator `v` by key `kv` (`{k_lo, k_hi}`) and XOR with `[x1 + off]`. */
// local
function xaA64mdCrcFoldMem(acc: unknown, v: unknown, kv: unknown, off: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("v-pmull"), 4n, v, kv], __th_1);
  const __th_3 = cons([sym("v-pmull2"), 6n, v, kv], __th_2);
  const __th_4 = cons([sym("ldr-q"), 7n, 1n, off], __th_3);
  const __th_5 = cons([sym("v-eor"), v, 4n, 6n], __th_4);
  return cons([sym("v-eor"), v, v, 7n], __th_5);
}

/** Fold 128-bit accumulator `src` into `dst` using key `kv` (`{rk3, rk4}`). */
// local
function xaA64mdCrcFoldReg(acc: unknown, src: unknown, dst: unknown, kv: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("v-pmull"), 4n, src, kv], __th_1);
  const __th_3 = cons([sym("v-pmull2"), 7n, src, kv], __th_2);
  const __th_4 = cons([sym("v-eor"), dst, dst, 4n], __th_3);
  return cons([sym("v-eor"), dst, dst, 7n], __th_4);
}

/**
 * Emit `rt_crc32_ieee_hw(x0=seed_u32, x1=ptr, x2=len16, x3=mode) -> x0=crc_u32` (len16 >= 16, multiple of 16).
 * 4-way 64-byte PMULL/PMULL2 folding (>= 64B) or short 16-byte fold (16..48B) + Barrett reduction for IEEE 0xEDB88320.
 */
// local
function xaA64mdCrc32IeeeIr(lbl: unknown): unknown {
  const a0 = (() => {
    const __th_1 = [[sym("lbl"), lbl]];
    const __th_2 = cons([sym("cmp-i"), 2n, 64n], __th_1);
    const __th_3 = cons([sym("bcond"), "lo", ".La_crc_short"], __th_2);
    const __th_4 = cons([sym("ldr-q"), 0n, 1n, 0n], __th_3);
    const __th_5 = cons([sym("ldr-q"), 1n, 1n, 16n], __th_4);
    const __th_6 = cons([sym("ldr-q"), 2n, 1n, 32n], __th_5);
    const __th_7 = cons([sym("ldr-q"), 3n, 1n, 48n], __th_6);
    const __th_8 = cons([sym("mvn-r"), 0n, 0n], __th_7);
    const __th_9 = cons([sym("ubfm"), 0n, 0n, 0n, 31n], __th_8);
    const __th_10 = cons([sym("fmov-dx"), 4n, 0n], __th_9);
    const __th_11 = cons([sym("v-eor"), 0n, 0n, 4n], __th_10);
    const __th_12 = cons([sym("add-i"), 1n, 1n, 64n], __th_11);
    const __th_13 = cons([sym("sub-i"), 2n, 2n, 64n], __th_12);
    const __th_14 = cons([sym("cmp-i"), 2n, 64n], __th_13);
    return cons([sym("bcond"), "lo", ".La_crc_f4"], __th_14);
  })();
  const a1 = cons([sym("lbl"), ".La_crc_lp64"], xaA64mdLoadQ(a0, 5n, 5708721108n, 7631803798n));
  const a2 = xaA64mdCrcFoldMem(xaA64mdCrcFoldMem(xaA64mdCrcFoldMem(xaA64mdCrcFoldMem(a1, 0n, 5n, 0n), 1n, 5n, 16n), 2n, 5n, 32n), 3n, 5n, 48n);
  const a3 = xaA64mdLoadQ((() => {
    const __th_1 = a2;
    const __th_2 = cons([sym("add-i"), 1n, 1n, 64n], __th_1);
    const __th_3 = cons([sym("sub-i"), 2n, 2n, 64n], __th_2);
    const __th_4 = cons([sym("cmp-i"), 2n, 64n], __th_3);
    const __th_5 = cons([sym("bcond"), "hs", ".La_crc_lp64"], __th_4);
    return cons([sym("lbl"), ".La_crc_f4"], __th_5);
  })(), 6n, 6259578832n, 3433693342n);
  const a4 = xaA64mdCrcFoldReg(xaA64mdCrcFoldReg(xaA64mdCrcFoldReg(a3, 0n, 1n, 6n), 1n, 2n, 6n), 2n, 3n, 6n);
  const a4s = xaA64mdLoadQ((() => {
    const __th_1 = a4;
    const __th_2 = cons([sym("b"), ".La_crc_lp16"], __th_1);
    const __th_3 = cons([sym("lbl"), ".La_crc_short"], __th_2);
    const __th_4 = cons([sym("ldr-q"), 3n, 1n, 0n], __th_3);
    const __th_5 = cons([sym("mvn-r"), 0n, 0n], __th_4);
    const __th_6 = cons([sym("ubfm"), 0n, 0n, 0n, 31n], __th_5);
    const __th_7 = cons([sym("fmov-dx"), 4n, 0n], __th_6);
    const __th_8 = cons([sym("v-eor"), 3n, 3n, 4n], __th_7);
    const __th_9 = cons([sym("add-i"), 1n, 1n, 16n], __th_8);
    return cons([sym("sub-i"), 2n, 2n, 16n], __th_9);
  })(), 6n, 6259578832n, 3433693342n);
  const a5 = (() => {
    const __th_1 = cons([sym("lbl"), ".La_crc_lp16"], a4s);
    const __th_2 = cons([sym("cmp-i"), 2n, 16n], __th_1);
    const __th_3 = cons([sym("bcond"), "lo", ".La_crc_red"], __th_2);
    const __th_4 = cons([sym("v-pmull"), 4n, 3n, 6n], __th_3);
    const __th_5 = cons([sym("v-pmull2"), 7n, 3n, 6n], __th_4);
    const __th_6 = cons([sym("ldr-q"), 16n, 1n, 0n], __th_5);
    const __th_7 = cons([sym("v-eor"), 3n, 4n, 7n], __th_6);
    const __th_8 = cons([sym("v-eor"), 3n, 3n, 16n], __th_7);
    const __th_9 = cons([sym("add-i"), 1n, 1n, 16n], __th_8);
    const __th_10 = cons([sym("sub-i"), 2n, 2n, 16n], __th_9);
    const __th_11 = cons([sym("b"), ".La_crc_lp16"], __th_10);
    const __th_12 = cons([sym("lbl"), ".La_crc_red"], __th_11);
    const __th_13 = cons([sym("v-movi0"), 17n], __th_12);
    const __th_14 = cons([sym("v-ext"), 4n, 3n, 17n, 8n], __th_13);
    const __th_15 = cons([sym("v-ext"), 18n, 6n, 17n, 8n], __th_14);
    const __th_16 = cons([sym("v-pmull"), 3n, 3n, 18n], __th_15);
    return cons([sym("v-eor"), 3n, 3n, 4n], __th_16);
  })();
  const a6 = xaA64mdLoadQ(xaA64mdLoadQ(a5, 5n, 5969371428n, 0n), 19n, 4294967295n, 0n);
  const a7 = (() => {
    const __th_1 = a6;
    const __th_2 = cons([sym("v-ext"), 4n, 3n, 17n, 4n], __th_1);
    const __th_3 = cons([sym("v-and"), sym("b16"), 3n, 3n, 19n], __th_2);
    const __th_4 = cons([sym("v-pmull"), 3n, 3n, 5n], __th_3);
    return cons([sym("v-eor"), 3n, 3n, 4n], __th_4);
  })();
  const a8 = xaA64mdLoadQ(xaA64mdLoadQ(a7, 5n, 8439010881n, 0n), 6n, 7976584769n, 0n);
  return reverse(
    (() => {
      const __th_1 = a8;
      const __th_2 = cons([sym("v-mov"), 4n, 3n], __th_1);
      const __th_3 = cons([sym("v-and"), sym("b16"), 3n, 3n, 19n], __th_2);
      const __th_4 = cons([sym("v-pmull"), 3n, 3n, 5n], __th_3);
      const __th_5 = cons([sym("v-and"), sym("b16"), 3n, 3n, 19n], __th_4);
      const __th_6 = cons([sym("v-pmull"), 3n, 3n, 6n], __th_5);
      const __th_7 = cons([sym("v-eor"), 3n, 3n, 4n], __th_6);
      const __th_8 = cons([sym("v-umov-d"), 0n, 3n, 0n], __th_7);
      const __th_9 = cons([sym("ubfm"), 0n, 0n, 32n, 63n], __th_8);
      const __th_10 = cons([sym("mvn-r"), 0n, 0n], __th_9);
      const __th_11 = cons([sym("ubfm"), 0n, 0n, 0n, 31n], __th_10);
      const __th_12 = cons([sym("str-x"), 31n, 28n, 224n], __th_11);
      return cons([sym("ret")], __th_12);
    })()
  );
}

/**
 * Emit `rt_adler32_hw(x0=state_u32, x1=ptr, x2=len16, x3=mode) -> x0=state_u32` (len16 >= 16, multiple of 16).
 * Baseline ARMv8.0 NEON 16B/iter loop (caller-saved v0..v7, v16..v23 only; max chunk 128*16 = 2048 B).
 */
// local
function xaA64mdAdler32Ir(lbl: unknown): unknown {
  const a0 = xaA64mdLoadQ([[sym("lbl"), lbl]], 4n, 71777214294589695n, 71777214294589695n);
  const a1 = xaA64mdLoadQ(a0, 5n, 2814801307631632n, 562967133683720n);
  const a2 = xaA64mdLoadQ(a1, 6n, 2533322035888143n, 281487861940231n);
  return reverse(
    (() => {
      const __th_1 = a2;
      const __th_2 = cons([sym("ubfm"), 4n, 0n, 0n, 15n], __th_1);
      const __th_3 = cons([sym("ubfm"), 5n, 0n, 16n, 31n], __th_2);
      const __th_4 = cons([sym("movz"), 8n, 65521n, 0n], __th_3);
      const __th_5 = cons([sym("lbl"), ".La_adl_out"], __th_4);
      const __th_6 = cons([sym("ubfm"), 6n, 2n, 4n, 63n], __th_5);
      const __th_7 = cons([sym("cmp-i"), 6n, 128n], __th_6);
      const __th_8 = cons([sym("bcond"), "ls", ".La_adl_k"], __th_7);
      const __th_9 = cons([sym("movz"), 6n, 128n, 0n], __th_8);
      const __th_10 = cons([sym("lbl"), ".La_adl_k"], __th_9);
      const __th_11 = cons([sym("movz"), 7n, 16n, 0n], __th_10);
      const __th_12 = cons([sym("mul"), 7n, 6n, 7n], __th_11);
      const __th_13 = cons([sym("sub-r"), 2n, 2n, 7n], __th_12);
      const __th_14 = cons([sym("fmov-dx"), 0n, 4n], __th_13);
      const __th_15 = cons([sym("fmov-dx"), 1n, 5n], __th_14);
      const __th_16 = cons([sym("v-movi0"), 2n], __th_15);
      const __th_17 = cons([sym("lbl"), ".La_adl_in"], __th_16);
      const __th_18 = cons([sym("ldr-q"), 3n, 1n, 0n], __th_17);
      const __th_19 = cons([sym("v-add"), sym("s4"), 2n, 2n, 0n], __th_18);
      const __th_20 = cons([sym("v-and"), sym("b16"), 7n, 3n, 4n], __th_19);
      const __th_21 = cons([sym("v-ushr"), sym("h8"), 16n, 3n, 8n], __th_20);
      const __th_22 = cons([sym("v-add"), sym("h8"), 17n, 7n, 16n], __th_21);
      const __th_23 = cons([sym("v-saddlp-s4"), 17n, 17n], __th_22);
      const __th_24 = cons([sym("v-add"), sym("s4"), 0n, 0n, 17n], __th_23);
      const __th_25 = cons([sym("v-mul"), sym("h8"), 18n, 7n, 5n], __th_24);
      const __th_26 = cons([sym("v-mla"), sym("h8"), 18n, 16n, 6n], __th_25);
      const __th_27 = cons([sym("v-saddlp-s4"), 18n, 18n], __th_26);
      const __th_28 = cons([sym("v-add"), sym("s4"), 1n, 1n, 18n], __th_27);
      const __th_29 = cons([sym("add-i"), 1n, 1n, 16n], __th_28);
      const __th_30 = cons([sym("sub-i"), 6n, 6n, 1n], __th_29);
      const __th_31 = cons([sym("cbnz"), 6n, ".La_adl_in"], __th_30);
      const __th_32 = cons([sym("v-shl-s4"), 2n, 2n, 4n], __th_31);
      const __th_33 = cons([sym("v-add"), sym("s4"), 1n, 1n, 2n], __th_32);
      const __th_34 = cons([sym("v-addv"), sym("s4"), 0n, 0n], __th_33);
      const __th_35 = cons([sym("v-umov-s"), 4n, 0n, 0n], __th_34);
      const __th_36 = cons([sym("v-addv"), sym("s4"), 1n, 1n], __th_35);
      const __th_37 = cons([sym("v-umov-s"), 5n, 1n, 0n], __th_36);
      const __th_38 = cons([sym("udiv"), 9n, 4n, 8n], __th_37);
      const __th_39 = cons([sym("msub"), 4n, 9n, 8n, 4n], __th_38);
      const __th_40 = cons([sym("udiv"), 9n, 5n, 8n], __th_39);
      const __th_41 = cons([sym("msub"), 5n, 9n, 8n, 5n], __th_40);
      const __th_42 = cons([sym("cbnz"), 2n, ".La_adl_out"], __th_41);
      const __th_43 = cons([sym("movz"), 9n, 1n, 1n], __th_42);
      const __th_44 = cons([sym("madd"), 0n, 5n, 9n, 4n], __th_43);
      const __th_45 = cons([sym("str-x"), 31n, 28n, 224n], __th_44);
      return cons([sym("ret")], __th_45);
    })()
  );
}

/** Dispatch hand-assembled AArch64 `a64-media-hw` checksum leaves by routine name. */
export function xaA64MediaLeafIr(fname: unknown, lbl: unknown): unknown {
  const r4 = xaA64R4MediaLeafIr(fname, lbl);
  if ((!(r4 === null))) {
    return r4;
  } else if (al_equal(fname, "rt_media_hw_probe")) {
    return xaA64mdProbeIr(lbl);
  } else if (al_equal(fname, "rt_crc32_ieee_hw")) {
    return xaA64mdCrc32IeeeIr(lbl);
  } else if (al_equal(fname, "rt_adler32_hw")) {
    return xaA64mdAdler32Ir(lbl);
  } else {
    throw new Error(("xa-a64-media-leaf-ir: unknown a64-media-hw leaf " + fname));
  }
}

