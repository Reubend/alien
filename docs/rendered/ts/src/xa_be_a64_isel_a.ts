// [Alien pure view (ts) | 134 fns, 0 structs | 0 effectful]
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

/** Save callee-saved root GPRs into counted GC slots, pairing adjacent slots into `stp-off` when in simm7 range. */
export function xaBeA64SaveRegsOntoGc(regs: unknown, idx: unknown, st: unknown): unknown {
  if ((regs === null)) {
    return st;
  } else {
    const rid0 = xaBeA64GprId(head(regs));
    const off0 = xaBeA64GcSlotOff(idx);
    if (pairp(tail(regs))) {
      const rid1 = xaBeA64GprId(head(tail(regs)));
      const off1 = xaBeA64GcSlotOff(al_wrap((idx + 1n)));
      if (((off1 >= -512n) && (off1 <= 504n) && ((off1 & 7n) === 0n))) {
        return xaBeA64SaveRegsOntoGc(tail(tail(regs)), al_wrap((idx + 2n)), xaBeA64Emit([sym("stp-off"), rid1, rid0, 29n, al_div(off1, 8n)], st));
      } else {
        return xaBeA64SaveRegsOntoGc(tail(regs), al_wrap((idx + 1n)), xaBeA64EmitStoreOff(sym("x"), rid0, 29n, off0, 17n, st));
      }
    } else {
      return xaBeA64SaveRegsOntoGc(tail(regs), al_wrap((idx + 1n)), xaBeA64EmitStoreOff(sym("x"), rid0, 29n, off0, 17n, st));
    }
  }
}

/** Zero-initialize remaining counted GC slots with tagged nil in `nreg` (`16` or `17`), pairing adjacent stores via `stp-off`. */
// local
function xaBeA64InitNilSlotsLoopReg(nreg: unknown, idx: unknown, lim: unknown, st: unknown): unknown {
  if ((idx >= lim)) {
    return st;
  } else if ((al_wrap((idx + 1n)) < lim)) {
    const off1 = xaBeA64GcSlotOff(al_wrap((idx + 1n)));
    if (((off1 >= -512n) && (off1 <= 504n) && ((off1 & 7n) === 0n))) {
      return xaBeA64InitNilSlotsLoopReg(nreg, al_wrap((idx + 2n)), lim, xaBeA64Emit([sym("stp-off"), nreg, nreg, 29n, (off1 >> 3n)], st));
    } else {
      return xaBeA64InitNilSlotsLoopReg(nreg, al_wrap((idx + 1n)), lim, xaBeA64EmitStoreOff(sym("x"), nreg, 29n, xaBeA64GcSlotOff(idx), ((nreg === 17n) ? 16n : 17n), st));
    }
  } else {
    return xaBeA64InitNilSlotsLoopReg(nreg, al_wrap((idx + 1n)), lim, xaBeA64EmitStoreOff(sym("x"), nreg, 29n, xaBeA64GcSlotOff(idx), ((nreg === 17n) ? 16n : 17n), st));
  }
}

/** Zero-initialize remaining counted GC slots with tagged nil (`x16 = 7`), pairing adjacent stores via `stp-off`. */
export function xaBeA64InitNilSlotsLoop(idx: unknown, lim: unknown, st: unknown): unknown {
  return xaBeA64InitNilSlotsLoopReg(16n, idx, lim, st);
}

/** Fill aligned runs of four counted root slots with one pair of 128-bit nil vectors. */
export function xaBeA64InitNilQuads(idx: unknown, end: unknown, st: unknown): unknown {
  if ((idx >= end)) {
    return st;
  } else {
    const off = xaBeA64GcSlotOff(al_wrap((idx + 3n)));
    return xaBeA64InitNilQuads(al_wrap((idx + 4n)), end, xaBeA64Emit([sym("stp-q-off"), 31n, 31n, 29n, (off >> 4n)], st));
  }
}

/** Fill counted GC slots `idx..lim-1` from tagged-nil GPR `nreg` (`16` or `17`), using 128-bit `stp-q` for >=8 aligned slots. */
export function xaBeA64InitNilSlotsReg(nreg: unknown, idx: unknown, lim: unknown, st: unknown): unknown {
  const start = (((idx & 1n) === 0n) ? al_wrap((idx + 1n)) : idx);
  const bound = ((lim < 127n) ? lim : 127n);
  const n = al_wrap((bound - start));
  if ((n < 8n)) {
    return xaBeA64InitNilSlotsLoopReg(nreg, idx, lim, st);
  } else {
    const end = al_wrap((start + (n & -4n)));
    const __th_1 = st;
    const __th_2 = xaBeA64InitNilSlotsLoopReg(nreg, idx, start, __th_1);
    const __th_3 = xaBeA64Emit([sym("v-dup-gpr"), sym("d2"), 31n, nreg], __th_2);
    const __th_4 = xaBeA64InitNilQuads(start, end, __th_3);
    return xaBeA64InitNilSlotsLoopReg(nreg, end, lim, __th_4);
  }
}

/**
 * Use the reserved v31 scratch only in entry initialization, where no SIMD operands are live in it.
 * Retain the scalar path unless at least two aligned quads fit the pair store's signed imm7.
 */
export function xaBeA64InitNilSlots(idx: unknown, lim: unknown, st: unknown): unknown {
  return xaBeA64InitNilSlotsReg(16n, idx, lim, st);
}

/** Pair each callee-saved root GPR with its counted GC slot offset (`-16, -24, ...`). */
export function xaBeA64RootRegOffs(regs: unknown, idx: unknown, acc: unknown): unknown {
  if ((regs === null)) {
    return reverse(acc);
  } else {
    return xaBeA64RootRegOffs(tail(regs), al_wrap((idx + 1n)), cons(cons(head(regs), xaBeA64GcSlotOff(idx)), acc));
  }
}

/** Save raw callee-saved GPRs or FPRs to their frame slots, pairing adjacent GPR/FP slots into `stp-off`/`stp-d-off`. */
export function xaBeA64SaveRawPairs(wk: unknown, pairs: unknown, st: unknown): unknown {
  if ((pairs === null)) {
    return st;
  } else {
    const p0 = head(pairs);
    const r0 = (al_eq(wk, sym("d")) ? xaBeA64FprId(head(p0)) : xaBeA64GprId(head(p0)));
    const off0 = tail(p0);
    if (((al_eq(wk, sym("x")) || al_eq(wk, sym("d"))) && pairp(tail(pairs)))) {
      const p1 = head(tail(pairs));
      const r1 = (al_eq(wk, sym("d")) ? xaBeA64FprId(head(p1)) : xaBeA64GprId(head(p1)));
      const off1 = tail(p1);
      const pop = (al_eq(wk, sym("d")) ? sym("stp-d-off") : sym("stp-off"));
      if (((off1 === al_wrap((off0 - 8n))) && (off1 >= -512n) && (off1 <= 504n) && ((off1 & 7n) === 0n))) {
        return xaBeA64SaveRawPairs(wk, tail(tail(pairs)), xaBeA64Emit([pop, r1, r0, 29n, al_div(off1, 8n)], st));
      } else {
        return xaBeA64SaveRawPairs(wk, tail(pairs), xaBeA64EmitStoreOff(wk, r0, 29n, off0, 17n, st));
      }
    } else {
      return xaBeA64SaveRawPairs(wk, tail(pairs), xaBeA64EmitStoreOff(wk, r0, 29n, off0, 17n, st));
    }
  }
}

/** Restore callee-saved root GPRs from counted GC slots, pairing adjacent loads into `ldp-off` when safe. */
export function xaBeA64RestoreRootsCounted(regs: unknown, idx: unknown, st: unknown): unknown {
  if ((regs === null)) {
    return st;
  } else {
    const rid0 = xaBeA64GprId(head(regs));
    const off0 = xaBeA64GcSlotOff(idx);
    if (pairp(tail(regs))) {
      const rid1 = xaBeA64GprId(head(tail(regs)));
      const off1 = xaBeA64GcSlotOff(al_wrap((idx + 1n)));
      if (((!(rid0 === rid1)) && (off1 >= -512n) && (off1 <= 504n) && ((off1 & 7n) === 0n))) {
        return xaBeA64RestoreRootsCounted(tail(tail(regs)), al_wrap((idx + 2n)), xaBeA64Emit([sym("ldp-off"), rid1, rid0, 29n, al_div(off1, 8n)], st));
      } else {
        return xaBeA64RestoreRootsCounted(tail(regs), al_wrap((idx + 1n)), xaBeA64EmitLoadOff(sym("x"), rid0, 29n, off0, 17n, st));
      }
    } else {
      return xaBeA64RestoreRootsCounted(tail(regs), al_wrap((idx + 1n)), xaBeA64EmitLoadOff(sym("x"), rid0, 29n, off0, 17n, st));
    }
  }
}

/** Restore raw callee-saved GPRs or FPRs from their frame slots, pairing adjacent GPR/FP loads via `ldp-off`/`ldp-d-off`. */
export function xaBeA64RestoreRawPairs(wk: unknown, pairs: unknown, st: unknown): unknown {
  if ((pairs === null)) {
    return st;
  } else {
    const p0 = head(pairs);
    const r0 = (al_eq(wk, sym("d")) ? xaBeA64FprId(head(p0)) : xaBeA64GprId(head(p0)));
    const off0 = tail(p0);
    if (((al_eq(wk, sym("x")) || al_eq(wk, sym("d"))) && pairp(tail(pairs)))) {
      const p1 = head(tail(pairs));
      const r1 = (al_eq(wk, sym("d")) ? xaBeA64FprId(head(p1)) : xaBeA64GprId(head(p1)));
      const off1 = tail(p1);
      const pop = (al_eq(wk, sym("d")) ? sym("ldp-d-off") : sym("ldp-off"));
      if (((!(r0 === r1)) &&
        (off1 === al_wrap((off0 - 8n))) &&
        (off1 >= -512n) &&
        (off1 <= 504n) &&
        ((off1 & 7n) === 0n))) {
        return xaBeA64RestoreRawPairs(wk, tail(tail(pairs)), xaBeA64Emit([pop, r1, r0, 29n, al_div(off1, 8n)], st));
      } else {
        return xaBeA64RestoreRawPairs(wk, tail(pairs), xaBeA64EmitLoadOff(wk, r0, 29n, off0, 17n, st));
      }
    } else {
      return xaBeA64RestoreRawPairs(wk, tail(pairs), xaBeA64EmitLoadOff(wk, r0, 29n, off0, 17n, st));
    }
  }
}

/** When `(prof-fid N)` is set, increment `xpc_N_c` and record entry `CNTVCT_EL0` counter in the frame. */
export function xaBeA64EmitProfEntry(fr: unknown, st: unknown): unknown {
  const fid = xaBeA64FrProfFid(fr);
  if ((fid === null)) {
    return st;
  } else {
    const clbl = ("xpc_" + al_str(fid) + "_c");
    const poff = xaBeA64FrProfOff(fr);
    const __th_1 = st;
    const __th_2 = xaBeA64Emit([sym("adr-lbl"), 16n, clbl], __th_1);
    const __th_3 = xaBeA64Emit([sym("ldr-x"), 17n, 16n, 0n], __th_2);
    const __th_4 = xaBeA64Emit([sym("add-i"), 17n, 17n, 1n], __th_3);
    const __th_5 = xaBeA64Emit([sym("str-x"), 17n, 16n, 0n], __th_4);
    const __th_6 = xaBeA64Emit([sym("mrs-cntvct"), 16n], __th_5);
    return xaBeA64EmitStoreOff(sym("x"), 16n, 29n, poff, 17n, __th_6);
  }
}

/** When `(prof-fid N)` is set, add elapsed `CNTVCT_EL0` ticks since entry into `xpc_N_t`. */
export function xaBeA64EmitProfExit(fr: unknown, st: unknown): unknown {
  const fid = xaBeA64FrProfFid(fr);
  if ((fid === null)) {
    return st;
  } else {
    const tlbl = ("xpc_" + al_str(fid) + "_t");
    const poff = xaBeA64FrProfOff(fr);
    const t0 = xaBeA64PickGprTemp(null);
    const __th_1 = st;
    const __th_2 = xaBeA64Emit([sym("sub-i"), 31n, 31n, 16n], __th_1);
    const __th_3 = xaBeA64Emit([sym("str-x"), t0, 31n, 0n], __th_2);
    const __th_4 = xaBeA64Emit([sym("mrs-cntvct"), 16n], __th_3);
    const __th_5 = xaBeA64EmitLoadOff(sym("x"), t0, 29n, poff, 17n, __th_4);
    const __th_6 = xaBeA64Emit([sym("sub-r"), 16n, 16n, t0], __th_5);
    const __th_7 = xaBeA64Emit([sym("adr-lbl"), t0, tlbl], __th_6);
    const __th_8 = xaBeA64Emit([sym("ldr-x"), 17n, t0, 0n], __th_7);
    const __th_9 = xaBeA64Emit([sym("add-r"), 16n, 16n, 17n], __th_8);
    const __th_10 = xaBeA64Emit([sym("str-x"), 16n, t0, 0n], __th_9);
    const __th_11 = xaBeA64Emit([sym("ldr-x"), t0, 31n, 0n], __th_10);
    return xaBeA64Emit([sym("add-i"), 31n, 31n, 16n], __th_11);
  }
}

/** Flatten string/symbol/list entry alias specs into assembly label names. */
export function xaBeA64CollectEntryNames(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    const x = head(xs);
    if (stringp(x)) {
      return xaBeA64CollectEntryNames(tail(xs), cons(x, acc));
    } else if (symbolp(x)) {
      return xaBeA64CollectEntryNames(tail(xs), cons(symbolToString(x), acc));
    } else if (pairp(x)) {
      if (al_truthy(xaAirProperListP(x))) {
        return xaBeA64CollectEntryNames(xaAppendFast(x, tail(xs)), acc);
      } else {
        return xaBeA64CollectEntryNames(tail(xs), acc);
      }
    } else {
      return xaBeA64CollectEntryNames(tail(xs), acc);
    }
  }
}

/** Extract additional public entry labels declared via `(entry ...)` function attributes. */
export function xaBeA64FnEntryAliases(attrs: unknown, acc: unknown): unknown {
  if ((attrs === null)) {
    return reverse(acc);
  } else {
    const it = head(attrs);
    if ((pairp(it) && al_equal(al_str(head(it)), "entry") && pairp(tail(it)))) {
      return xaBeA64FnEntryAliases(tail(attrs), xaBeA64CollectEntryNames(tail(it), acc));
    } else {
      return xaBeA64FnEntryAliases(tail(attrs), acc);
    }
  }
}

/** Emit label definitions for all extra function entry aliases. */
export function xaBeA64EmitEntryAliases(aliases: unknown, st: unknown): unknown {
  if ((aliases === null)) {
    return st;
  } else {
    return xaBeA64EmitEntryAliases(tail(aliases), xaBeA64Emit([sym("lbl"), head(aliases)], st));
  }
}

/** Emit `sp -= nbytes` using imm12, shifted imm12 (`sub-i12`), 2-step 24-bit imm, or `imm64 + sub-ext` for large frames. */
export function xaBeA64SubSp(nbytes: unknown, st: unknown): unknown {
  if ((nbytes <= 0n)) {
    return st;
  } else if ((nbytes <= 4095n)) {
    return xaBeA64Emit([sym("sub-i"), 31n, 31n, nbytes], st);
  } else if (((nbytes <= 16773120n) && (al_mod(nbytes, 4096n) === 0n))) {
    return xaBeA64Emit([sym("sub-i12"), 31n, 31n, al_div(nbytes, 4096n)], st);
  } else if ((nbytes <= 16777215n)) {
    const __th_1 = st;
    const __th_2 = xaBeA64Emit([sym("sub-i12"), 31n, 31n, al_div(nbytes, 4096n)], __th_1);
    return xaBeA64Emit([sym("sub-i"), 31n, 31n, (nbytes & 4095n)], __th_2);
  } else {
    const __th_1 = st;
    const __th_2 = xaBeA64EmitImm64(16n, nbytes, __th_1);
    return xaBeA64Emit([sym("sub-ext"), 31n, 31n, 16n], __th_2);
  }
}

/** Emit a sandbox fuel decrement on `[x28 + 328]`, trapping to `rt_sandbox_fuel_err` when negative. */
export function xaBeA64EmitSbFuel(st: unknown): unknown {
  const __th_1 = st;
  const __th_2 = xaBeA64Emit([sym("ldr-x"), 16n, 28n, 328n], __th_1);
  const __th_3 = xaBeA64Emit([sym("subs-i"), 16n, 16n, 1n], __th_2);
  const __th_4 = xaBeA64Emit([sym("str-x"), 16n, 28n, 328n], __th_3);
  return xaBeA64Emit([sym("bcond"), "lt", "rt_sandbox_fuel_err"], __th_4);
}

/**
 * Emit the `[x28 + 504]` entry stack guard; frames larger than 4 KiB add `frame-bytes` to the limit
 * with unsigned-wrap trapping so a large `sub sp` cannot jump into or past a guard page.
 */
export function xaBeA64EmitStackGuard(frameBytes: unknown, st: unknown): unknown {
  if ((frameBytes <= 4096n)) {
    const __th_1 = st;
    const __th_2 = xaBeA64Emit([sym("ldr-x"), 16n, 28n, 504n], __th_1);
    const __th_3 = xaBeA64Emit([sym("cmp-sp"), 31n, 16n], __th_2);
    return xaBeA64Emit([sym("bcond"), "ls", "rt_sb_stack_err"], __th_3);
  } else {
    const lr = xaBeA64NewLbl(".Lsg_", st);
    const lok = head(lr);
    const __th_1 = tail(lr);
    const __th_2 = xaBeA64Emit([sym("ldr-x"), 16n, 28n, 504n], __th_1);
    const __th_3 = xaBeA64Emit([sym("cbz"), 16n, lok], __th_2);
    const __th_4 = xaBeA64EmitImm64(17n, frameBytes, __th_3);
    const __th_5 = xaBeA64Emit([sym("adds-r"), 16n, 16n, 17n], __th_4);
    const __th_6 = xaBeA64Emit([sym("bcond"), "cs", "rt_sb_stack_err"], __th_5);
    const __th_7 = xaBeA64Emit([sym("cmp-sp"), 31n, 16n], __th_6);
    const __th_8 = xaBeA64Emit([sym("bcond"), "ls", "rt_sb_stack_err"], __th_7);
    return xaBeA64Emit([sym("lbl"), lok], __th_8);
  }
}

/**
 * Emit counted-frame `[x29 - 8]` GC header, saved callee-saved root registers, and nil-initialized GC slots
 * using 16-byte-aligned `stp` pairs so `[x29 - 8]` pairs with slot 0 and any odd trailing root pairs with nil.
 */
// local
function xaBeA64SaveCountedGc(savedRoots: unknown, kRoots: unknown, nTot: unknown, st: unknown): unknown {
  if ((kRoots === 0n)) {
    if ((nTot === 7n)) {
      const __th_1 = st;
      const __th_2 = xaBeA64Emit([sym("movz"), 16n, 7n, 0n], __th_1);
      const __th_3 = xaBeA64Emit([sym("stp-off"), 16n, 16n, 29n, -2n], __th_2);
      return xaBeA64InitNilSlots(1n, 7n, __th_3);
    } else {
      const __th_1 = st;
      const __th_2 = xaBeA64EmitImm64(16n, nTot, __th_1);
      const __th_3 = xaBeA64Emit([sym("movz"), 17n, 7n, 0n], __th_2);
      const __th_4 = xaBeA64Emit([sym("stp-off"), 17n, 16n, 29n, -2n], __th_3);
      return xaBeA64InitNilSlotsReg(17n, 1n, nTot, __th_4);
    }
  } else {
    const rid0 = xaBeA64GprId(head(savedRoots));
    const s0 = (() => {
      const __th_1 = st;
      const __th_2 = xaBeA64EmitImm64(16n, nTot, __th_1);
      return xaBeA64Emit([sym("stp-off"), rid0, 16n, 29n, -2n], __th_2);
    })();
    const rem = tail(savedRoots);
    if (((kRoots & 1n) === 1n)) {
      const s1 = xaBeA64SaveRegsOntoGc(rem, 1n, s0);
      if ((nTot === kRoots)) {
        return s1;
      } else {
        const s2 = ((nTot === 7n) ? s1 : xaBeA64Emit([sym("movz"), 16n, 7n, 0n], s1));
        return xaBeA64InitNilSlots(kRoots, nTot, s2);
      }
    } else {
      const s1 = (
        (kRoots === 4n)
          ? xaBeA64Emit([sym("stp-off"), xaBeA64GprId(head(tail(rem))), xaBeA64GprId(head(rem)), 29n, -4n], s0)
          : s0
      );
      const rlast = ((kRoots === 4n) ? nth(2n, rem) : head(rem));
      const __th_1 = ((nTot === 7n) ? s1 : xaBeA64Emit([sym("movz"), 16n, 7n, 0n], s1));
      const __th_2 = xaBeA64Emit([sym("stp-off"), 16n, xaBeA64GprId(rlast), 29n, al_wrap((-2n - kRoots))], __th_1);
      return xaBeA64InitNilSlots(al_wrap((kRoots + 1n)), nTot, __th_2);
    }
  }
}

/**
 * Emit AArch64 function prologue: entry label(s), `[x28 + 504]` stack guard, optional sandbox fuel check,
 * counted/uncounted/frameless `stp x29, x30` setup, `[x29 - 8]` GC header, callee saves, and profiler hook.
 * A counted frame whose GC slot count the GC walkers could not scan fails the compile (`xa-frame-slots-check`).
 */
export function xaBeA64EmitPrologueOpts(fnLbl: unknown, aliases: unknown, noguardP: unknown, fr: unknown, st: unknown): unknown {
  const countedP = xaBeA64FrCountedP(fr);
  const framelessP = xaBeA64FrFramelessP(fr);
  const nTot = xaBeA64FrNTot(fr);
  const savedRoots = xaBeA64FrSavedRoots(fr);
  const kRoots = xaListLen(savedRoots);
  const totBelow = xaBeA64FrTotBelow(fr);
  const sbP = ((!al_truthy(noguardP)) ? xaCmodSandboxP(nth(2n, st)) : null);
  const _sbFchk = (
    (al_truthy(sbP) && (totBelow > 32768n))
      ? (() => { throw new Error("Sandbox frame size limit exceeded"); })()
      : true
  );
  const _gcFchk = (al_truthy(countedP) ? xaFrameSlotsCheck(nTot) : 0n);
  const st0 = xaBeA64EmitEntryAliases(aliases, xaBeA64Emit([sym("lbl"), fnLbl], st));
  const st1a = (
    al_truthy(noguardP)
      ? st0
      : xaBeA64EmitStackGuard((al_truthy(framelessP) ? 0n : al_wrap((totBelow + 16n))), st0)
  );
  const st1 = (al_truthy(sbP) ? xaBeA64EmitSbFuel(st1a) : st1a);
  if (al_truthy(framelessP)) {
    return st1;
  } else {
    const st2a = (() => {
      const __th_1 = st1;
      const __th_2 = xaBeA64Emit([sym("stp-pre"), 29n, 30n, 31n, -2n], __th_1);
      const __th_3 = xaBeA64Emit([sym("mov-rr"), 29n, 31n], __th_2);
      return xaBeA64SubSp(totBelow, __th_3);
    })();
    const st3 = (
      al_truthy(countedP)
        ? (() => {
          const __th_1 = st2a;
          const __th_2 = xaBeA64SaveCountedGc(savedRoots, kRoots, nTot, __th_1);
          return xaBeA64SaveRawPairs(sym("x"), xaBeA64FrSavedRawsave(fr), __th_2);
        })()
        : (() => {
          const allX = xaAppendFast(xaBeA64FrSavedRawOffs(fr), xaBeA64FrSavedRawsave(fr));
          if ((pairp(allX) && (tail(head(allX)) === -16n) && ((xaListLen(allX) & 1n) === 1n))) {
            const s2 = xaBeA64Emit([sym("stp-off"), xaBeA64GprId(head(head(allX))), 31n, 29n, -2n], st2a);
            return xaBeA64SaveRawPairs(sym("x"), tail(allX), s2);
          } else {
            return xaBeA64SaveRawPairs(sym("x"), allX, xaBeA64Emit([sym("stur-x"), 31n, 29n, -8n], st2a));
          }
        })()
    );
    const __th_1 = st3;
    const __th_2 = xaBeA64SaveRawPairs(sym("d"), xaBeA64FrSavedFpsave(fr), __th_1);
    return xaBeA64EmitProfEntry(fr, __th_2);
  }
}

/** Restore callee-saved GC/raw/FP registers and tear down the AArch64 frame (`mov sp, x29; ldp x29, x30`). */
export function xaBeA64EmitEpilogue(fr: unknown, st: unknown): unknown {
  if (al_truthy(xaBeA64FrFramelessP(fr))) {
    return st;
  } else {
    const gprPairs = xaAppendFast(
      (
        al_truthy(xaBeA64FrCountedP(fr))
          ? xaBeA64RootRegOffs(xaBeA64FrSavedRoots(fr), 0n, null)
          : xaBeA64FrSavedRawOffs(fr)
      ),
      xaBeA64FrSavedRawsave(fr)
    );
    const __th_1 = st;
    const __th_2 = xaBeA64RestoreRawPairs(sym("x"), gprPairs, __th_1);
    const __th_3 = xaBeA64RestoreRawPairs(sym("d"), xaBeA64FrSavedFpsave(fr), __th_2);
    const __th_4 = xaBeA64Emit([sym("mov-rr"), 31n, 29n], __th_3);
    return xaBeA64Emit([sym("ldp-post"), 29n, 30n, 31n, 2n], __th_4);
  }
}

/** Bounds-check an overflow parameter/argument slot against the 1024-qword `[x28 + 512..]` buffer. */
export function xaBeA64ExtraArgSlotOkP(eidx: unknown, rk: unknown): unknown {
  const nq = (al_eq(rk, sym("simd")) ? 2n : 1n);
  return al_bool((al_wrap((eidx + nq)) <= 1024n));
}

/** Split incoming parameters into AAPCS64 register parcopy pairs (8 GPR, 8 FPR) and `[x28 + 512..]` overflow loads. */
export function xaBeA64EntryParamSplit(params: unknown, gidx: unknown, fidx: unknown, eidx: unknown, locMap: unknown, vmap: unknown, liveM: unknown, target: unknown, regPairs: unknown, extras: unknown): unknown {
  if ((params === null)) {
    if ((eidx > 1024n)) {
      throw new Error(("A64 entry extra-args overflow: max 1024 qwords, got " + al_str(eidx)));
    } else {
      return [reverse(regPairs), reverse(extras), al_bool((eidx > 0n))];
    }
  } else {
    const p = head(params);
    const pname = xaAirVParamName(p);
    const pty = xaAirVParamType(p);
    const rk = xaAirRaRepKind(xaAirRaNormRep(pty));
    const fpOrSimd = (al_eq(rk, sym("fp")) || al_eq(rk, sym("simd")));
    const simdP = al_eq(rk, sym("simd"));
    const vh = xaAirRaVmapGet(vmap, pname);
    const vid = ((vh === null) ? -1n : vh);
    const liveP = (al_bool((vid >= 0n)) && al_bool(liveM.has(vid)));
    const locRaw = ((!al_truthy(liveP)) ? null : xaBeA64RaLoc(locMap, vid));
    const loc = (
      ((!(locRaw === null)) && al_truthy(simdP) && al_truthy(xaAirRaRawSlotP(locRaw)))
        ? [sym("simd-slot"), nth(1n, locRaw)]
        : locRaw
    );
    const targs = xaAirRaTgtArgs(target);
    const tfp = xaAirRaTgtFp(target);
    if (al_truthy(fpOrSimd)) {
      if (al_truthy(xaAirIntFpArgRegP(null, fidx))) {
        return xaBeA64EntryParamSplit(tail(params), gidx, al_wrap((fidx + 1n)), eidx, locMap, vmap, liveM, target, ((loc === null) ? regPairs : cons(cons(loc, nth(fidx, tfp)), regPairs)), extras);
      } else {
        const nextEidx = al_wrap((eidx + (al_truthy(simdP) ? 2n : 1n)));
        if ((!(al_truthy(xaBeA64ExtraArgSlotOkP(eidx, rk))))) {
          throw new Error(("A64 entry extra-args overflow at slot " + al_str(eidx)));
        } else {
          return xaBeA64EntryParamSplit(tail(params), gidx, al_wrap((fidx + 1n)), nextEidx, locMap, vmap, liveM, target, regPairs, ((loc === null) ? extras : cons([eidx, rk, loc], extras)));
        }
      }
    } else if ((gidx < 8n)) {
      return xaBeA64EntryParamSplit(tail(params), al_wrap((gidx + 1n)), fidx, eidx, locMap, vmap, liveM, target, ((loc === null) ? regPairs : cons(cons(loc, nth(gidx, targs)), regPairs)), extras);
    } else {
      if ((!(al_truthy(xaBeA64ExtraArgSlotOkP(eidx, sym("gpr")))))) {
        throw new Error(("A64 entry extra-args overflow at slot " + al_str(eidx)));
      } else {
        return xaBeA64EntryParamSplit(tail(params), al_wrap((gidx + 1n)), fidx, al_wrap((eidx + 1n)), locMap, vmap, liveM, target, regPairs, ((loc === null) ? extras : cons([eidx, rk, loc], extras)));
      }
    }
  }
}

/** Load each overflow parameter from `[x28 + 512 + 8*eidx]` into its allocated GPR, FPR, or stack slot. */
export function xaBeA64LoadExtraParamsLoop(extras: unknown, fr: unknown, st: unknown): unknown {
  if ((extras === null)) {
    return st;
  } else {
    const it = head(extras);
    const eidx = nth(0n, it);
    const rk = nth(1n, it);
    const _chk = (
      al_truthy(xaBeA64ExtraArgSlotOkP(eidx, rk))
        ? null
        : (() => { throw new Error(("A64 callee extra-args overflow at slot " + al_str(eidx))); })()
    );
    const xloc = xaBeA64ResolveLocTyped(nth(2n, it), al_eq(rk, sym("simd")), fr);
    const off = al_wrap((512n + al_wrap((8n * eidx))));
    const st1 = (al_eq(rk, sym("simd")) ? (
      al_eq(head(xloc), sym("fpr"))
        ? xaBeA64EmitLoadOff(sym("q"), tail(xloc), 28n, off, 17n, st)
        : (() => {
          const __th_1 = st;
          const __th_2 = xaBeA64EmitLoadOff(sym("q"), 30n, 28n, off, 17n, __th_1);
          return xaBeA64StoreFpr(xloc, 30n, fr, __th_2);
        })()
    ) : (al_eq(rk, sym("fp")) ? (
      al_eq(head(xloc), sym("fpr"))
        ? xaBeA64EmitLoadOff(sym("d"), tail(xloc), 28n, off, 17n, st)
        : (() => {
          const __th_1 = st;
          const __th_2 = xaBeA64EmitLoadOff(sym("x"), 16n, 28n, off, 17n, __th_1);
          return xaBeA64StoreGpr(xloc, 16n, __th_2);
        })()
    ) : (al_eq(head(xloc), sym("gpr")) ? xaBeA64EmitLoadOff(sym("x"), tail(xloc), 28n, off, 17n, st) : (() => {
      const __th_1 = st;
      const __th_2 = xaBeA64EmitLoadOff(sym("x"), 16n, 28n, off, 17n, __th_1);
      return xaBeA64StoreGpr(xloc, 16n, __th_2);
    })())));
    return xaBeA64LoadExtraParamsLoop(tail(extras), fr, st1);
  }
}

/** Load overflow parameters (>8 GPR / >8 FPR) and clear `[x28 + 200]` (`extra-argc`) via XZR store. */
export function xaBeA64LoadExtraParams(hasExtraP: unknown, extras: unknown, fr: unknown, st: unknown): unknown {
  if ((!al_truthy(hasExtraP))) {
    return st;
  } else {
    const __th_1 = st;
    const __th_2 = xaBeA64LoadExtraParamsLoop(extras, fr, __th_1);
    return xaBeA64Emit([sym("str-x"), 31n, 28n, 200n], __th_2);
  }
}

/** Build entry parcopy pairs capturing closure-self from `x9` for live `l.clo.self` vregs. */
export function xaBeA64CloSelfPairs(vids: unknown, locMap: unknown, liveM: unknown, acc: unknown): unknown {
  if ((vids === null)) {
    return reverse(acc);
  } else {
    const vid = head(vids);
    const liveP = al_bool(liveM.has(vid));
    const lh = (al_truthy(liveP) ? xaBeA64RaLoc(locMap, vid) : null);
    return xaBeA64CloSelfPairs(tail(vids), locMap, liveM, ((lh === null) ? acc : cons(cons(lh, "x9"), acc)));
  }
}

/** Resolve and emit cycle-free entry parameter and `x9` closure-self copies plus overflow parameter loads. */
export function xaBeA64EmitEntryParams(airFn: unknown, raRes: unknown, locMap: unknown, vmap: unknown, fr: unknown, target: unknown, cloSelfVids: unknown, st: unknown): unknown {
  if (al_truthy(xaAirIntFnV2P(airFn))) {
    return xaBeA64EmitEntryParamsV2(airFn, raRes, locMap, vmap, fr, target, cloSelfVids, st);
  } else {
    const params = xaAirFnParams(airFn);
    const liveM = xaBeA64FrLiveM(fr);
    const sp = xaBeA64EntryParamSplit(params, 0n, 0n, 0n, locMap, vmap, liveM, target, null, null);
    const cloPairs = xaBeA64CloSelfPairs(cloSelfVids, locMap, liveM, null);
    const regPairs = xaAppendFast(nth(0n, sp), cloPairs);
    const extras = nth(1n, sp);
    const hasExtraP = nth(2n, sp);
    const movs = xaBeA64ResolveParcopyFast(regPairs);
    if ((pairp(movs) && al_eq(head(movs), sym("err")))) {
      throw new Error(("A64 entry parcopy error: " + nth(1n, movs)));
    } else {
      const st1 = xaBeA64EmitParcopyMovs(movs, fr, st);
      return xaBeA64LoadExtraParams(hasExtraP, extras, fr, st1);
    }
  }
}

/** Dispatch AArch64 entry parameter emission, honoring Wave 4A-3 `"leaf-c-abi"` classifier plans in `data-map`. */
export function xaBeA64EmitEntryParamsDm(airFn: unknown, raRes: unknown, locMap: unknown, vmap: unknown, fr: unknown, target: unknown, cloSelfVids: unknown, dataMap: unknown, st: unknown): unknown {
  const plan = xaBeLeafCAbiPlan(dataMap);
  if ((!(plan === null))) {
    return xaBeA64EmitEntryParamsLeafCAbi(airFn, raRes, locMap, vmap, fr, target, cloSelfVids, plan, st);
  } else {
    return xaBeA64EmitEntryParams(airFn, raRes, locMap, vmap, fr, target, cloSelfVids, st);
  }
}

/**
 * Width wrapping on GPR
 * Narrow and sign- or zero-extend a GPR via `sbfm`/`ubfm`/`and-bm` for i8, i16, i32, and b1 widths.
 */
export function xaBeA64WrapRegWidth(reg: unknown, wty: unknown, signedP: unknown, st: unknown): unknown {
  if (al_equal(wty, "i8")) {
    return xaBeA64Emit([(al_truthy(signedP) ? sym("sbfm") : sym("ubfm")), reg, reg, 0n, 7n], st);
  } else if (al_equal(wty, "i16")) {
    return xaBeA64Emit([(al_truthy(signedP) ? sym("sbfm") : sym("ubfm")), reg, reg, 0n, 15n], st);
  } else if (al_equal(wty, "i32")) {
    return xaBeA64Emit([(al_truthy(signedP) ? sym("sbfm") : sym("ubfm")), reg, reg, 0n, 31n], st);
  } else if (al_equal(wty, "b1")) {
    return xaBeA64Emit([sym("and-bm"), reg, reg, 0n, 0n], st);
  } else {
    return st;
  }
}

/** Return `k` in `1..59` when fixnum `v` equals `2^k`, else `-1`. */
// local
function xaBeA64Pow2ShiftLoop(v: bigint, k: bigint): bigint {
  if ((v === 1n)) {
    return k;
  } else if ((k >= 59n)) {
    return -1n;
  } else {
    return xaBeA64Pow2ShiftLoop((v >> 1n), al_wrap((k + 1n)));
  }
}

/** Return exact shift count `k` in `1..59` when integer `c` is an exact power of two `2^k`, else `-1`. */
export function xaBeA64ImmPow2K(c: unknown): bigint {
  if ((numberp(c) &&
    (!f64p(c)) &&
    (c >= 2n) &&
    (c <= 576460752303423488n) &&
    ((c & al_wrap((c - 1n))) === 0n))) {
    return xaBeA64Pow2ShiftLoop(c, 0n);
  } else {
    return -1n;
  }
}

/** Emit a single-instruction ARMv8 strength-reduced multiply by `imm` (`0`, `±1`, `2^k`, `2^k+1`, `1-2^k`), or return nil. */
// local
function xaBeA64TryMulImm(rD: unknown, ra: unknown, imm: unknown, st: unknown): unknown {
  if (al_equal(imm, 0n)) {
    return xaBeA64Emit([sym("movz"), rD, 0n, 0n], st);
  } else if (al_equal(imm, 1n)) {
    if ((rD === ra)) {
      return st;
    } else {
      return xaBeA64Emit([sym("mov-rr"), rD, ra], st);
    }
  } else if (al_equal(imm, -1n)) {
    return xaBeA64Emit([sym("neg-r"), rD, ra], st);
  } else {
    const k0 = xaBeA64ImmPow2K(imm);
    if ((k0 > 0n)) {
      return xaBeA64Emit([sym("ubfm"), rD, ra, al_wrap((64n - k0)), al_wrap((63n - k0))], st);
    } else {
      const k1 = ((imm > 2n) ? xaBeA64ImmPow2K((imm - 1n)) : -1n);
      if ((k1 > 0n)) {
        return xaBeA64Emit([sym("add-r-lsl"), rD, ra, ra, k1], st);
      } else {
        const k2 = ((imm < -1n) ? xaBeA64ImmPow2K((1n - imm)) : -1n);
        if ((k2 > 0n)) {
          return xaBeA64Emit([sym("sub-r-lsl"), rD, ra, ra, k2], st);
        } else {
          return null;
        }
      }
    }
  }
}

/** Emit 2-instruction 24-bit `add-i12 + add-i` / `sub-i12 + sub-i` when `|imm|` in `(65535, 16777215]` avoids 3-insn `movz+movk+add`. */
// local
function xaBeA64TryAddsub24(kind: unknown, rD: unknown, ra: unknown, imm: unknown, st: unknown): unknown {
  const negP = al_bool((imm < 0n));
  const mag = (al_truthy(negP) ? (0n - imm) : imm);
  if (((mag > 65535n) && (mag <= 16777215n) && (!(al_mod(mag, 4096n) === 0n)))) {
    const subP = (al_eq(kind, sym("add")) ? negP : al_bool((!al_truthy(negP))));
    const hi = al_div(mag, 4096n);
    const lo = al_mod(mag, 4096n);
    const __th_1 = st;
    const __th_2 = xaBeA64Emit([(al_truthy(subP) ? sym("sub-i12") : sym("add-i12")), rD, ra, hi], __th_1);
    return xaBeA64Emit([(al_truthy(subP) ? sym("sub-i") : sym("add-i")), rD, rD, lo], __th_2);
  } else {
    return null;
  }
}

/**
 * Helper for 3-address GPR ALU
 * Lower 3-address GPR ALU ops (`l.add/sub/mul/and/or/xor`), exploiting commuted immediates,
 * 12-bit/shifted/24-bit ADD/SUB immediates, 1-insn MUL strength reduction, and ARMv8 bitmask encodings.
 */
export function xaBeA64EmitAluGpr(rrOp: unknown, kind: unknown, dstXloc: unknown, opA: unknown, opB: unknown, dty: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const swapP = (
    al_eq(xaAirVOpTag(opA), sym("imm-i")) &&
    (
      al_bool((!(al_eq(xaAirVOpTag(opB), sym("imm-i"))))) &&
      (
        al_eq(kind, sym("add")) ||
        (
          al_eq(kind, sym("mul")) ||
          (al_eq(kind, sym("and")) || (al_eq(kind, sym("or")) || al_eq(kind, sym("xor"))))
        )
      )
    )
  );
  const lhs = (al_truthy(swapP) ? opB : opA);
  const rhs = (al_truthy(swapP) ? opA : opB);
  const lVarP = al_eq(xaAirVOpTag(lhs), sym("var"));
  const rVarP = al_eq(xaAirVOpTag(rhs), sym("var"));
  const lXloc = (al_truthy(lVarP) ? xaBeA64VregLoc(xaAirVOpArg1(lhs), locMap, vmap, fr) : null);
  const rXloc = (al_truthy(rVarP) ? xaBeA64VregLoc(xaAirVOpArg1(rhs), locMap, vmap, fr) : null);
  const dg = xaBeA64OpGprId(dstXloc);
  const lg = (al_truthy(lVarP) ? xaBeA64OpGprId(lXloc) : -1n);
  const rg = (al_truthy(rVarP) ? xaBeA64OpGprId(rXloc) : -1n);
  const rImmP = al_eq(xaAirVOpTag(rhs), sym("imm-i"));
  const rImm = (al_truthy(rImmP) ? xaAirVOpArg1(rhs) : 0n);
  const isAddsub = (al_eq(kind, sym("add")) || al_eq(kind, sym("sub")));
  const asImm = ((!(al_truthy(rImmP) && al_truthy(isAddsub))) ? null : (((rImm >= 0n) && (rImm <= 4095n)) ? cons((al_eq(kind, sym("add")) ? sym("add-i") : sym("sub-i")), rImm) : (((rImm < 0n) && (rImm >= -4095n)) ? cons((al_eq(kind, sym("add")) ? sym("sub-i") : sym("add-i")), (0n - rImm)) : (((rImm > 0n) && (rImm <= 16773120n) && (al_mod(rImm, 4096n) === 0n)) ? cons((al_eq(kind, sym("add")) ? sym("add-i12") : sym("sub-i12")), al_div(rImm, 4096n)) : (((rImm < 0n) && (rImm >= -16773120n) && (al_mod((0n - rImm), 4096n) === 0n)) ? cons((al_eq(kind, sym("add")) ? sym("sub-i12") : sym("add-i12")), al_div((0n - rImm), 4096n)) : null)))));
  const bm = (
    (al_truthy(rImmP) &&
      (al_eq(kind, sym("and")) || al_eq(kind, sym("or")) || al_eq(kind, sym("xor"))))
      ? xaBeA64EncodeBitmask(rImm)
      : null
  );
  const rD = ((dg >= 0n) ? dg : 16n);
  if ((al_eq(kind, sym("sub")) &&
    al_eq(xaAirVOpTag(lhs), sym("imm-i")) &&
    al_equal(xaAirVOpArg1(lhs), 0n))) {
    const rb = ((rg >= 0n) ? rg : rD);
    const __th_1 = ((rg >= 0n) ? st : xaBeA64LoadOpGpr(rhs, rD, locMap, vmap, fr, null, dataMap, st));
    const __th_2 = xaBeA64Emit([sym("neg-r"), rD, rb], __th_1);
    const __th_3 = xaBeA64WrapRegWidth(rD, dty, true, __th_2);
    return xaBeA64StoreGpr(dstXloc, rD, __th_3);
  } else if ((al_eq(kind, sym("xor")) && al_truthy(rImmP) && al_equal(rImm, -1n))) {
    const ra = ((lg >= 0n) ? lg : 16n);
    const __th_1 = ((lg >= 0n) ? st : xaBeA64LoadOpGpr(lhs, ra, locMap, vmap, fr, null, dataMap, st));
    const __th_2 = xaBeA64Emit([sym("mvn-r"), rD, ra], __th_1);
    const __th_3 = xaBeA64WrapRegWidth(rD, dty, true, __th_2);
    return xaBeA64StoreGpr(dstXloc, rD, __th_3);
  } else if ((al_truthy(isAddsub) &&
    al_truthy(rImmP) &&
    al_equal(rImm, 0n) &&
    (!(al_equal(dty, "i8") || al_equal(dty, "i16") || al_equal(dty, "i32") || al_equal(dty, "b1"))))) {
    return xaBeA64MoveOpToXloc(dstXloc, lhs, locMap, vmap, fr, null, dataMap, st);
  } else if ((!(asImm === null))) {
    const ra = ((lg >= 0n) ? lg : 16n);
    const __th_1 = ((lg >= 0n) ? st : xaBeA64LoadOpGpr(lhs, ra, locMap, vmap, fr, null, dataMap, st));
    const __th_2 = xaBeA64Emit([head(asImm), rD, ra, tail(asImm)], __th_1);
    const __th_3 = xaBeA64WrapRegWidth(rD, dty, true, __th_2);
    return xaBeA64StoreGpr(dstXloc, rD, __th_3);
  } else if ((al_truthy(isAddsub) &&
    al_truthy(rImmP) &&
    al_truthy((() => {
      const mag = ((rImm < 0n) ? (0n - rImm) : rImm);
      return (
        al_bool((mag >= 65536n)) &&
        (al_bool((mag <= 16777215n)) && al_bool((!(al_mod(mag, 4096n) === 0n))))
      );
    })()))) {
    const ra = ((lg >= 0n) ? lg : 16n);
    const s0 = ((lg >= 0n) ? st : xaBeA64LoadOpGpr(lhs, ra, locMap, vmap, fr, null, dataMap, st));
    const __th_1 = xaBeA64TryAddsub24(kind, rD, ra, rImm, s0);
    const __th_2 = xaBeA64WrapRegWidth(rD, dty, true, __th_1);
    return xaBeA64StoreGpr(dstXloc, rD, __th_2);
  } else if ((al_eq(kind, sym("mul")) && al_truthy(rImmP) && al_equal(rImm, 0n))) {
    const __th_1 = st;
    const __th_2 = xaBeA64Emit([sym("movz"), rD, 0n, 0n], __th_1);
    const __th_3 = xaBeA64WrapRegWidth(rD, dty, true, __th_2);
    return xaBeA64StoreGpr(dstXloc, rD, __th_3);
  } else if ((al_eq(kind, sym("mul")) &&
    al_truthy(rImmP) &&
    al_truthy((() => {
      const ra = ((lg >= 0n) ? lg : 16n);
      const __th_1 = ((lg >= 0n) ? st : xaBeA64LoadOpGpr(lhs, ra, locMap, vmap, fr, null, dataMap, st));
      const __th_2 = xaBeA64TryMulImm(rD, ra, rImm, __th_1);
      const __th_3 = al_bool((__th_2 === null));
      return al_bool((!al_truthy(__th_3)));
    })()))) {
    const ra = ((lg >= 0n) ? lg : 16n);
    const s0 = ((lg >= 0n) ? st : xaBeA64LoadOpGpr(lhs, ra, locMap, vmap, fr, null, dataMap, st));
    const __th_1 = xaBeA64TryMulImm(rD, ra, rImm, s0);
    const __th_2 = xaBeA64WrapRegWidth(rD, dty, true, __th_1);
    return xaBeA64StoreGpr(dstXloc, rD, __th_2);
  } else if ((!(bm === null))) {
    const ra = ((lg >= 0n) ? lg : 16n);
    const baseBm = (() => {
      switch (kind) {
        case sym("and"):
        {
          return sym("and-bm");
        }
        case sym("or"):
        {
          return sym("orr-bm");
        }
        default:
        {
          return sym("eor-bm");
        }
      }
    })();
    const bmOp = ((nth(0n, bm) === 1n) ? baseBm : xaBeA64Bm0Op(baseBm));
    const __th_1 = ((lg >= 0n) ? st : xaBeA64LoadOpGpr(lhs, ra, locMap, vmap, fr, null, dataMap, st));
    const __th_2 = xaBeA64Emit([bmOp, rD, ra, nth(1n, bm), nth(2n, bm)], __th_1);
    const __th_3 = xaBeA64WrapRegWidth(rD, dty, true, __th_2);
    return xaBeA64StoreGpr(dstXloc, rD, __th_3);
  } else if (((lg >= 0n) && (rg >= 0n))) {
    const __th_1 = st;
    const __th_2 = xaBeA64Emit([rrOp, rD, lg, rg], __th_1);
    const __th_3 = xaBeA64WrapRegWidth(rD, dty, true, __th_2);
    return xaBeA64StoreGpr(dstXloc, rD, __th_3);
  } else if ((lg >= 0n)) {
    const __th_1 = st;
    const __th_2 = xaBeA64LoadOpGpr(rhs, 16n, locMap, vmap, fr, null, dataMap, __th_1);
    const __th_3 = xaBeA64Emit([rrOp, rD, lg, 16n], __th_2);
    const __th_4 = xaBeA64WrapRegWidth(rD, dty, true, __th_3);
    return xaBeA64StoreGpr(dstXloc, rD, __th_4);
  } else if ((rg >= 0n)) {
    const __th_1 = st;
    const __th_2 = xaBeA64LoadOpGpr(lhs, 16n, locMap, vmap, fr, null, dataMap, __th_1);
    const __th_3 = xaBeA64Emit([rrOp, rD, 16n, rg], __th_2);
    const __th_4 = xaBeA64WrapRegWidth(rD, dty, true, __th_3);
    return xaBeA64StoreGpr(dstXloc, rD, __th_4);
  } else {
    const __th_1 = st;
    const __th_2 = xaBeA64LoadOpGpr(lhs, 17n, locMap, vmap, fr, null, dataMap, __th_1);
    const __th_3 = xaBeA64LoadOpGpr(rhs, 16n, locMap, vmap, fr, null, dataMap, __th_2);
    const __th_4 = xaBeA64Emit([rrOp, rD, 17n, 16n], __th_3);
    const __th_5 = xaBeA64WrapRegWidth(rD, dty, true, __th_4);
    return xaBeA64StoreGpr(dstXloc, rD, __th_5);
  }
}

/** Overflow & Carry arithmetic: sets res_dst and NZCV; optionally materializes flag_dst */
export function xaBeA64EmitAluOvfCore(opKind: unknown, dRes: unknown, dFlag: unknown, matFlagP: unknown, opA: unknown, opB: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const dg = xaBeA64OpGprId(dRes);
  const fg = (al_truthy(matFlagP) ? xaBeA64OpGprId(dFlag) : 0n);
  const isMul = al_eq(opKind, sym("mul-ovf"));
  const commP = (
    al_truthy((al_truthy(isMul) ? isMul : (al_eq(opKind, sym("add-ovf")) || al_eq(opKind, sym("add-c")))))
      ? (al_eq(xaAirVOpTag(opA), sym("imm-i")) && al_bool((!(al_eq(xaAirVOpTag(opB), sym("imm-i"))))))
      : null
  );
  const lhs = (al_truthy(commP) ? opB : opA);
  const rhs = (al_truthy(commP) ? opA : opB);
  const aVarP = al_eq(xaAirVOpTag(lhs), sym("var"));
  const bVarP = al_eq(xaAirVOpTag(rhs), sym("var"));
  const aXloc = (al_truthy(aVarP) ? xaBeA64VregLoc(xaAirVOpArg1(lhs), locMap, vmap, fr) : null);
  const bXloc = (al_truthy(bVarP) ? xaBeA64VregLoc(xaAirVOpArg1(rhs), locMap, vmap, fr) : null);
  const ag = (al_truthy(aVarP) ? xaBeA64OpGprId(aXloc) : -1n);
  const bg = (al_truthy(bVarP) ? xaBeA64OpGprId(bXloc) : -1n);
  const cc = (() => {
    switch (opKind) {
      case sym("add-ovf"):
      case sym("sub-ovf"):
      {
        return "vs";
      }
      case sym("add-c"):
      {
        return "cs";
      }
      case sym("sub-c"):
      {
        return "cc";
      }
      default:
      {
        return "ne";
      }
    }
  })();
  if ((!al_truthy(isMul))) {
    const isAdd = (al_eq(opKind, sym("add-ovf")) || al_eq(opKind, sym("add-c")));
    const isOvf = (al_eq(opKind, sym("add-ovf")) || al_eq(opKind, sym("sub-ovf")));
    const bImmP = al_eq(xaAirVOpTag(rhs), sym("imm-i"));
    const bImm = (al_truthy(bImmP) ? xaAirVOpArg1(rhs) : 0n);
    const immPair = ((!al_truthy(bImmP)) ? null : (((bImm >= 0n) && (bImm <= 4095n)) ? cons((al_truthy(isAdd) ? sym("adds-i") : sym("subs-i")), bImm) : ((al_truthy(isOvf) && (bImm < 0n) && (bImm >= -4095n)) ? cons((al_eq(opKind, sym("add-ovf")) ? sym("subs-i") : sym("adds-i")), (0n - bImm)) : (((bImm > 0n) && (bImm <= 16773120n) && (al_mod(bImm, 4096n) === 0n)) ? cons((al_truthy(isAdd) ? sym("adds-i12") : sym("subs-i12")), al_div(bImm, 4096n)) : ((al_truthy(isOvf) && (bImm < 0n) && (bImm >= -16773120n) && (al_mod((0n - bImm), 4096n) === 0n)) ? cons(
      (al_eq(opKind, sym("add-ovf")) ? sym("subs-i12") : sym("adds-i12")),
      al_div((0n - bImm), 4096n)
    ) : null)))));
    const rrOp = (al_truthy(isAdd) ? sym("adds-r") : sym("subs-r"));
    const rRes = ((dg >= 0n) ? dg : 16n);
    const st1 = ((!(immPair === null)) ? (() => {
      const ra = ((ag >= 0n) ? ag : 16n);
      const __th_1 = ((ag >= 0n) ? st : xaBeA64LoadOpGpr(lhs, ra, locMap, vmap, fr, null, dataMap, st));
      return xaBeA64Emit([head(immPair), rRes, ra, tail(immPair)], __th_1);
    })() : (((ag >= 0n) && (bg >= 0n)) ? xaBeA64Emit([rrOp, rRes, ag, bg], st) : ((ag >= 0n) ? (() => {
      const __th_1 = st;
      const __th_2 = xaBeA64LoadOpGpr(rhs, 16n, locMap, vmap, fr, null, dataMap, __th_1);
      return xaBeA64Emit([rrOp, rRes, ag, 16n], __th_2);
    })() : ((bg >= 0n) ? (() => {
      const __th_1 = st;
      const __th_2 = xaBeA64LoadOpGpr(lhs, 16n, locMap, vmap, fr, null, dataMap, __th_1);
      return xaBeA64Emit([rrOp, rRes, 16n, bg], __th_2);
    })() : (() => {
      const __th_1 = st;
      const __th_2 = xaBeA64LoadOpGpr(lhs, 17n, locMap, vmap, fr, null, dataMap, __th_1);
      const __th_3 = xaBeA64LoadOpGpr(rhs, 16n, locMap, vmap, fr, null, dataMap, __th_2);
      return xaBeA64Emit([rrOp, rRes, 17n, 16n], __th_3);
    })()))));
    const st2 = ((dg < 0n) ? xaBeA64StoreGpr(dRes, rRes, st1) : st1);
    const st3 = (
      (!al_truthy(matFlagP))
        ? st2
        : (() => {
          const rFlg = ((fg >= 0n) ? fg : 16n);
          const __th_1 = st2;
          const __th_2 = xaBeA64Emit([sym("cset"), rFlg, cc], __th_1);
          return xaBeA64StoreGpr(dFlag, rFlg, __th_2);
        })()
    );
    return cons(cc, st3);
  } else {
    return xaBeA64EmitMulOvfCore(
      dRes,
      dFlag,
      matFlagP,
      dg,
      fg,
      lhs,
      rhs,
      ag,
      bg,
      locMap,
      vmap,
      fr,
      dataMap,
      st
    );
  }
}

/** Reverse an AArch64 condition code for swapped comparison operands (`a < b` -> `b > a`), or nil if unknown. */
export function xaBeA64SwapCc(cc: unknown): unknown {
  if (al_equal(cc, "eq")) {
    return "eq";
  } else if (al_equal(cc, "ne")) {
    return "ne";
  } else if (al_equal(cc, "lt")) {
    return "gt";
  } else if (al_equal(cc, "gt")) {
    return "lt";
  } else if (al_equal(cc, "le")) {
    return "ge";
  } else if (al_equal(cc, "ge")) {
    return "le";
  } else if ((al_equal(cc, "lo") || al_equal(cc, "cc"))) {
    return "hi";
  } else if (al_equal(cc, "hi")) {
    return "lo";
  } else if (al_equal(cc, "ls")) {
    return "hs";
  } else if ((al_equal(cc, "hs") || al_equal(cc, "cs"))) {
    return "ls";
  } else {
    return null;
  }
}

/** Check whether an integer immediate encodes directly in a single `cmp-i`/`cmn-i`/`cmp-i12`/`cmn-i12` instruction. */
export function xaBeA64CmpImmFitsP(v: unknown): unknown {
  return (
    numberp(v) &&
    (
      al_bool((!f64p(v))) &&
      (
        (al_bool((v >= -4095n)) && al_bool((v <= 4095n))) ||
        (
          al_bool((v >= -16773120n)) &&
          (al_bool((v <= 16773120n)) && al_bool((al_mod(((v < 0n) ? (0n - v) : v), 4096n) === 0n)))
        )
      )
    )
  );
}

/** Emit a single-instruction `cmp-i`/`cmn-i`/`cmp-i12`/`cmn-i12` comparing GPR `rn` with immediate `v`, or nil. */
export function xaBeA64MkCmpImm(rn: unknown, v: unknown): unknown {
  if (((v >= 0n) && (v <= 4095n))) {
    return [sym("cmp-i"), rn, v];
  } else if (((v < 0n) && (v >= -4095n))) {
    return [sym("cmn-i"), rn, (0n - v)];
  } else if (((v > 0n) && (v <= 16773120n) && (al_mod(v, 4096n) === 0n))) {
    return [sym("cmp-i12"), rn, al_div(v, 4096n)];
  } else if (((v < 0n) && (v >= -16773120n) && (al_mod((0n - v), 4096n) === 0n))) {
    return [sym("cmn-i12"), rn, al_div((0n - v), 4096n)];
  } else {
    return null;
  }
}

/** Emit comparison flags for `op-a0` vs `op-b0`, commuting an immediate LHS with swapped condition `cc0`. */
export function xaBeA64EmitCmpFlagsCc(cc0: unknown, forbid: unknown, opA0: unknown, opB0: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const aImm0 = (al_eq(xaAirVOpTag(opA0), sym("imm-i")) ? xaAirVOpArg1(opA0) : null);
  const swapCc = (
    ((!(cc0 === null)) &&
      (!(aImm0 === null)) &&
      al_truthy(xaBeA64CmpImmFitsP(aImm0)) &&
      al_eq(xaAirVOpTag(opB0), sym("var")))
      ? xaBeA64SwapCc(cc0)
      : null
  );
  const cc = ((swapCc === null) ? cc0 : swapCc);
  const opA = ((swapCc === null) ? opA0 : opB0);
  const opB = ((swapCc === null) ? opB0 : opA0);
  const st1 = xaBeA64EmitCmpFlags(forbid, opA, opB, locMap, vmap, fr, dataMap, st);
  return cons(cc, st1);
}

/** Emit an integer comparison (`cmp-i`/`cmn-i`/`cmp-i12`/`cmn-i12`, or `cmp-r`) into NZCV flags without clobbering live vregs. */
export function xaBeA64EmitCmpFlags(forbid: unknown, opA: unknown, opB: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const aVarP = al_eq(xaAirVOpTag(opA), sym("var"));
  const bVarP = al_eq(xaAirVOpTag(opB), sym("var"));
  const aXloc = (al_truthy(aVarP) ? xaBeA64VregLoc(xaAirVOpArg1(opA), locMap, vmap, fr) : null);
  const bXloc = (al_truthy(bVarP) ? xaBeA64VregLoc(xaAirVOpArg1(opB), locMap, vmap, fr) : null);
  const ag = (al_truthy(aVarP) ? xaBeA64OpGprId(aXloc) : -1n);
  const bg = (al_truthy(bVarP) ? xaBeA64OpGprId(bXloc) : -1n);
  const bImmP = al_eq(xaAirVOpTag(opB), sym("imm-i"));
  const bImm = (al_truthy(bImmP) ? xaAirVOpArg1(opB) : 0n);
  const cImm = (
    (al_truthy(bImmP) && numberp(bImm) && (!f64p(bImm)))
      ? xaBeA64MkCmpImm(((ag >= 0n) ? ag : 16n), bImm)
      : null
  );
  if (((ag >= 0n) && (!(cImm === null)))) {
    return xaBeA64Emit(cImm, st);
  } else if (((ag >= 0n) && (bg >= 0n))) {
    return xaBeA64Emit([sym("cmp-r"), ag, bg], st);
  } else if ((ag >= 0n)) {
    const __th_1 = st;
    const __th_2 = xaBeA64LoadOpGpr(opB, 16n, locMap, vmap, fr, null, dataMap, __th_1);
    return xaBeA64Emit([sym("cmp-r"), ag, 16n], __th_2);
  } else if ((!(cImm === null))) {
    const __th_1 = st;
    const __th_2 = xaBeA64LoadOpGpr(opA, 16n, locMap, vmap, fr, null, dataMap, __th_1);
    return xaBeA64Emit(cImm, __th_2);
  } else if ((bg >= 0n)) {
    const __th_1 = st;
    const __th_2 = xaBeA64LoadOpGpr(opA, 16n, locMap, vmap, fr, null, dataMap, __th_1);
    return xaBeA64Emit([sym("cmp-r"), 16n, bg], __th_2);
  } else {
    const __th_1 = st;
    const __th_2 = xaBeA64LoadOpGpr(opA, 17n, locMap, vmap, fr, null, dataMap, __th_1);
    const __th_3 = xaBeA64LoadOpGpr(opB, 16n, locMap, vmap, fr, null, dataMap, __th_2);
    return xaBeA64Emit([sym("cmp-r"), 17n, 16n], __th_3);
  }
}

/** Emit an integer comparison and materialize a 0/1 boolean via `cset`. */
export function xaBeA64EmitCmpB1(cc: unknown, dXloc: unknown, opA: unknown, opB: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const dg = xaBeA64OpGprId(dXloc);
  const cres = xaBeA64EmitCmpFlagsCc(cc, ((dg >= 0n) ? [dg] : null), opA, opB, locMap, vmap, fr, dataMap, st);
  const effCc = head(cres);
  const st1 = tail(cres);
  const rD = ((dg >= 0n) ? dg : 16n);
  const __th_1 = st1;
  const __th_2 = xaBeA64Emit([sym("cset"), rD, effCc], __th_1);
  return xaBeA64StoreGpr(dXloc, rD, __th_2);
}

/** Lower shifts with direct GPR sources when no input width normalization is needed. */
export function xaBeA64EmitShift(skind: unknown, dty: unknown, dstXloc: unknown, opA: unknown, opB: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const dg = xaBeA64OpGprId(dstXloc);
  const rD = ((dg >= 0n) ? dg : 16n);
  const isShr = al_equal(skind, "shr");
  const isSar = al_equal(skind, "sar");
  const sub64Rshift = (
    al_truthy((al_truthy(isShr) ? isShr : isSar))
      ? (al_equal(dty, "i8") || (al_equal(dty, "i16") || al_equal(dty, "i32")))
      : null
  );
  const aVarP = al_eq(xaAirVOpTag(opA), sym("var"));
  const bVarP = al_eq(xaAirVOpTag(opB), sym("var"));
  const ag = (al_truthy(aVarP) ? xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opA), locMap, vmap, fr)) : -1n);
  const bg = (al_truthy(bVarP) ? xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opB), locMap, vmap, fr)) : -1n);
  if (al_eq(xaAirVOpTag(opB), sym("imm-i"))) {
    const cnt = al_mod(xaAirVOpArg1(opB), 64n);
    const direct = (al_bool((ag >= 0n)) && (al_bool((!al_truthy(sub64Rshift))) && al_bool((cnt > 0n))));
    const ra = (al_truthy(direct) ? ag : rD);
    const s0 = (al_truthy(direct) ? st : xaBeA64LoadOpGpr(opA, rD, locMap, vmap, fr, null, dataMap, st));
    const s1 = (al_truthy(sub64Rshift) ? xaBeA64WrapRegWidth(rD, dty, isSar, s0) : s0);
    const s2 = ((cnt === 0n) ? s1 : (al_equal(skind, "shl") ? xaBeA64Emit([sym("ubfm"), rD, ra, al_wrap((64n - cnt)), al_wrap((63n - cnt))], s1) : (al_truthy(isShr) ? xaBeA64Emit([sym("ubfm"), rD, ra, cnt, 63n], s1) : xaBeA64Emit([sym("sbfm"), rD, ra, cnt, 63n], s1))));
    const __th_1 = s2;
    const __th_2 = xaBeA64WrapRegWidth(rD, dty, true, __th_1);
    return xaBeA64StoreGpr(dstXloc, rD, __th_2);
  } else {
    const vop = (al_equal(skind, "shl") ? sym("lslv") : (al_truthy(isShr) ? sym("lsrv") : sym("asrv")));
    const rb = ((bg >= 0n) ? bg : 17n);
    const s0 = ((bg < 0n) ? xaBeA64LoadOpGpr(opB, 17n, locMap, vmap, fr, null, dataMap, st) : st);
    const ra = (al_truthy(sub64Rshift) ? 16n : ((ag >= 0n) ? ag : 16n));
    const s1 = (al_truthy(sub64Rshift) ? (() => {
      const __th_1 = s0;
      const __th_2 = xaBeA64LoadOpGpr(opA, 16n, locMap, vmap, fr, null, dataMap, __th_1);
      return xaBeA64WrapRegWidth(16n, dty, isSar, __th_2);
    })() : ((ag < 0n) ? xaBeA64LoadOpGpr(opA, 16n, locMap, vmap, fr, null, dataMap, s0) : s0));
    const s2 = (() => {
      const __th_1 = s1;
      const __th_2 = xaBeA64Emit([vop, rD, ra, rb], __th_1);
      return xaBeA64WrapRegWidth(rD, dty, true, __th_2);
    })();
    return xaBeA64StoreGpr(dstXloc, rD, s2);
  }
}

/**
 * Signed/unsigned div/rem (AArch64 sdiv handles INT64_MIN/-1 -> INT64_MIN directly; guards div0 unless `(attr nz t)`).
 * Uses 32-bit `udiv32` when `(attr u32 t)` proves both operands fit in [0, 2^32-1], and stages constant operands
 * in scratch `x16`/`x17` when `not rem-p` to avoid spilling live allocated GPRs.
 */
export function xaBeA64EmitDivrem(opstr: unknown, d0Ty: unknown, dstXloc: unknown, opA: unknown, opB: unknown, attrs: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const signedP = (al_equal(opstr, "l.sdiv") || al_equal(opstr, "l.srem"));
  const remP = (al_equal(opstr, "l.srem") || al_equal(opstr, "l.urem"));
  const nzP = xaBeA64AttrFlagP(attrs, "nz");
  const u32P = (
    (!al_truthy(signedP))
      ? (
        (!al_truthy(remP))
          ? (al_equal(al_str(d0Ty), "i64") ? xaBeA64AttrFlagP(attrs, "u32") : null)
          : null
      )
      : null
  );
  const wty = al_str(d0Ty);
  const sub64P = (al_equal(wty, "i8") || (al_equal(wty, "i16") || al_equal(wty, "i32")));
  const dg = xaBeA64OpGprId(dstXloc);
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
  const aConstP = al_eq(xaAirVOpTag(opA), sym("imm-i"));
  const bConstP = al_eq(xaAirVOpTag(opB), sym("imm-i"));
  const forb = (() => {
    const f0 = ((dg >= 0n) ? [dg] : null);
    const f1 = ((ag >= 0n) ? cons(ag, f0) : f0);
    if ((bg >= 0n)) {
      return cons(bg, f1);
    } else {
      return f1;
    }
  })();
  const t0 = xaBeA64PickGprTemp(forb);
  const t1 = xaBeA64PickGprTemp(cons(t0, forb));
  const tmp0 = xaBeA64FrTmp0(fr);
  const tmp1 = xaBeA64FrTmp1(fr);
  const useS16A = ((!al_truthy(remP)) ? ((!al_truthy(sub64P)) ? ((ag < 0n) ? aConstP : null) : null) : null);
  const useS17B = ((!al_truthy(remP)) ? ((!al_truthy(sub64P)) ? ((bg < 0n) ? bConstP : null) : null) : null);
  const ra = (((ag >= 0n) && (!al_truthy(sub64P))) ? ag : (al_truthy(useS16A) ? 16n : t0));
  const rb = (((bg >= 0n) && (!al_truthy(sub64P))) ? bg : (al_truthy(useS17B) ? 17n : t1));
  const saveT0 = (al_bool((!(ra === ag))) && al_bool((!al_truthy(useS16A))));
  const saveT1 = (al_bool((!(rb === bg))) && al_bool((!al_truthy(useS17B))));
  const loadA = al_bool((!(ra === ag)));
  const loadB = al_bool((!(rb === bg)));
  const rD = ((dg >= 0n) ? dg : 16n);
  const s0 = (al_truthy(saveT0) ? xaBeA64EmitStoreOff(sym("x"), ra, 29n, tmp0, 17n, st) : st);
  const s1 = (al_truthy(saveT1) ? xaBeA64EmitStoreOff(sym("x"), rb, 29n, tmp1, 17n, s0) : s0);
  const s2 = (
    al_truthy(loadA)
      ? (() => {
        const __th_1 = s1;
        const __th_2 = xaBeA64LoadOpGpr(opA, ra, locMap, vmap, fr, null, dataMap, __th_1);
        return xaBeA64WrapRegWidth(ra, wty, signedP, __th_2);
      })()
      : s1
  );
  const s3 = (
    al_truthy(loadB)
      ? (() => {
        const __th_1 = s2;
        const __th_2 = xaBeA64LoadOpGpr(opB, rb, locMap, vmap, fr, null, dataMap, __th_1);
        return xaBeA64WrapRegWidth(rb, wty, signedP, __th_2);
      })()
      : s2
  );
  const divOp = (al_truthy(signedP) ? sym("sdiv") : (al_truthy(u32P) ? sym("udiv32") : sym("udiv")));
  const s4 = (
    al_truthy(nzP)
      ? s3
      : (() => {
        const lzR = xaBeA64NewLbl(".La_divz_", s3);
        const ldivz = head(lzR);
        const __th_1 = tail(lzR);
        const __th_2 = xaBeA64Emit([sym("cbz"), rb, ldivz], __th_1);
        const __th_3 = xaBeA64EmitCold([sym("lbl"), ldivz], __th_2);
        return xaBeA64EmitTrapCallCold("rt_div_zero", fr, __th_3);
      })()
  );
  const s5 = (
    al_truthy(remP)
      ? (() => {
        const __th_1 = s4;
        const __th_2 = xaBeA64Emit([divOp, 16n, ra, rb], __th_1);
        return xaBeA64Emit([sym("msub"), rD, 16n, rb, ra], __th_2);
      })()
      : xaBeA64Emit([divOp, rD, ra, rb], s4)
  );
  const s6 = xaBeA64WrapRegWidth(rD, wty, true, s5);
  const s7 = (
    (al_truthy(saveT1) && (!(rb === rD)))
      ? xaBeA64EmitLoadOff(sym("x"), rb, 29n, tmp1, 17n, s6)
      : s6
  );
  const s8 = (
    (al_truthy(saveT0) && (!(ra === rD)))
      ? xaBeA64EmitLoadOff(sym("x"), ra, 29n, tmp0, 17n, s7)
      : s7
  );
  return xaBeA64StoreGpr(dstXloc, rD, s8);
}

/** Compute effective address (base + off) into `addr-reg` (never clobbers addr-reg before reading base/off) */
export function xaBeA64EmitAddrAdd(addrReg: unknown, opBase: unknown, opOff: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const bVarP = al_eq(xaAirVOpTag(opBase), sym("var"));
  const bXloc = (al_truthy(bVarP) ? xaBeA64VregLoc(xaAirVOpArg1(opBase), locMap, vmap, fr) : null);
  const bg = (al_truthy(bVarP) ? xaBeA64OpGprId(bXloc) : -1n);
  const offImmP = al_eq(xaAirVOpTag(opOff), sym("imm-i"));
  const immOff = (al_truthy(offImmP) ? xaAirVOpArg1(opOff) : 0n);
  if (((bg >= 0n) && al_truthy(offImmP))) {
    return xaBeA64EmitAddOff(addrReg, bg, immOff, ((addrReg === 17n) ? 16n : 17n), st);
  } else if (al_truthy(offImmP)) {
    const __th_1 = st;
    const __th_2 = xaBeA64LoadOpGpr(opBase, addrReg, locMap, vmap, fr, null, dataMap, __th_1);
    return xaBeA64EmitAddOff(addrReg, addrReg, immOff, ((addrReg === 17n) ? 16n : 17n), __th_2);
  } else {
    const oVarP = al_eq(xaAirVOpTag(opOff), sym("var"));
    const og = (al_truthy(oVarP) ? xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opOff), locMap, vmap, fr)) : -1n);
    if ((al_truthy(oVarP) && (og >= 0n) && (!(og === addrReg)))) {
      const __th_1 = st;
      const __th_2 = xaBeA64LoadOpGpr(opBase, addrReg, locMap, vmap, fr, null, dataMap, __th_1);
      return xaBeA64Emit([sym("add-r"), addrReg, addrReg, og], __th_2);
    } else if ((!(addrReg === 17n))) {
      const __th_1 = st;
      const __th_2 = xaBeA64LoadOpGpr(opOff, 17n, locMap, vmap, fr, null, dataMap, __th_1);
      const __th_3 = xaBeA64LoadOpGpr(opBase, addrReg, locMap, vmap, fr, null, dataMap, __th_2);
      return xaBeA64Emit([sym("add-r"), addrReg, addrReg, 17n], __th_3);
    } else {
      const t0 = xaBeA64PickGprTemp(((bg >= 0n) ? [addrReg, bg] : [addrReg]));
      const tmp2 = xaBeA64FrTmp2(fr);
      const __th_1 = st;
      const __th_2 = xaBeA64EmitStoreOff(sym("x"), t0, 29n, tmp2, 17n, __th_1);
      const __th_3 = xaBeA64LoadOpGpr(opOff, t0, locMap, vmap, fr, null, dataMap, __th_2);
      const __th_4 = xaBeA64LoadOpGpr(opBase, addrReg, locMap, vmap, fr, null, dataMap, __th_3);
      const __th_5 = xaBeA64Emit([sym("add-r"), addrReg, addrReg, t0], __th_4);
      return xaBeA64EmitLoadOff(sym("x"), t0, 29n, tmp2, 17n, __th_5);
    }
  }
}

/** Load a typed value (f64/f32/b1/i8/i16/i32/i64/val) from `[base + disp]` with sign extension or b1 normalization. */
export function xaBeA64LoadFromMem(dstXloc: unknown, ty: unknown, baseReg: unknown, disp: unknown, fr: unknown, st: unknown): unknown {
  if (al_equal(ty, "f64")) {
    const dx = xaBeA64OpFprId(dstXloc);
    if ((dx >= 0n)) {
      return xaBeA64EmitLoadOff(sym("d"), dx, baseReg, disp, 17n, st);
    } else {
      const __th_1 = st;
      const __th_2 = xaBeA64EmitLoadOff(sym("x"), 16n, baseReg, disp, 17n, __th_1);
      return xaBeA64StoreGpr(dstXloc, 16n, __th_2);
    }
  } else if (al_equal(ty, "f32")) {
    const dx = xaBeA64OpFprId(dstXloc);
    if ((dx >= 0n)) {
      return xaBeA64EmitLoadOff(sym("s"), dx, baseReg, disp, 17n, st);
    } else {
      const __th_1 = st;
      const __th_2 = xaBeA64EmitLoadOff(sym("w"), 16n, baseReg, disp, 17n, __th_1);
      return xaBeA64StoreGpr(dstXloc, 16n, __th_2);
    }
  } else if (al_equal(ty, "b1")) {
    const dg = xaBeA64OpGprId(dstXloc);
    const rd = ((dg >= 0n) ? dg : 16n);
    const __th_1 = st;
    const __th_2 = xaBeA64EmitLoadOff(sym("b"), rd, baseReg, disp, 17n, __th_1);
    const __th_3 = xaBeA64Emit([sym("cmp-i"), rd, 0n], __th_2);
    const __th_4 = xaBeA64Emit([sym("cset"), rd, "ne"], __th_3);
    return xaBeA64StoreGpr(dstXloc, rd, __th_4);
  } else if ((al_equal(ty, "i8") || al_equal(ty, "i16") || al_equal(ty, "i32"))) {
    const dg = xaBeA64OpGprId(dstXloc);
    const rd = ((dg >= 0n) ? dg : 16n);
    const wk = (al_equal(ty, "i8") ? sym("sb") : (al_equal(ty, "i16") ? sym("sh") : sym("sw")));
    const __th_1 = st;
    const __th_2 = xaBeA64EmitLoadOff(wk, rd, baseReg, disp, 17n, __th_1);
    return xaBeA64StoreGpr(dstXloc, rd, __th_2);
  } else {
    const dg = xaBeA64OpGprId(dstXloc);
    const rd = ((dg >= 0n) ? dg : 16n);
    const __th_1 = st;
    const __th_2 = xaBeA64EmitLoadOff(sym("x"), rd, baseReg, disp, 17n, __th_1);
    return xaBeA64StoreGpr(dstXloc, rd, __th_2);
  }
}

/** Verify one GPR id is a valid non-scratch register (`0..30` excluding `x16`/`x17`) for register-offset loads/stores. */
export function xaBeA64RegOkP(r: unknown): unknown {
  return (
    al_bool((r >= 0n)) &&
    (al_bool((r <= 30n)) && (al_bool((!(r === 16n))) && al_bool((!(r === 17n)))))
  );
}

/** Emit one register-offset load `[base, idx, LSL #scale]` into `dst-xloc` (supporting GPR, FP, b1, and signed/unsigned widths). */
export function xaBeA64EmitRegoffLoad(dstXloc: unknown, mty: unknown, zextP: unknown, base: unknown, idx: unknown, sbit: unknown, fr: unknown, st: unknown): unknown {
  if ((al_equal(mty, "f64") || al_equal(mty, "f32"))) {
    const dx = xaBeA64OpFprId(dstXloc);
    const fop = (al_equal(mty, "f64") ? sym("ldr-rd") : sym("ldr-rs"));
    const gop = (al_equal(mty, "f64") ? sym("ldr-rx") : sym("ldr-rw"));
    if ((dx >= 0n)) {
      return xaBeA64Emit([fop, dx, base, idx, sbit], st);
    } else {
      const __th_1 = st;
      const __th_2 = xaBeA64Emit([gop, 16n, base, idx, sbit], __th_1);
      return xaBeA64StoreGpr(dstXloc, 16n, __th_2);
    }
  } else if (al_equal(mty, "b1")) {
    const dg = xaBeA64OpGprId(dstXloc);
    const rd = ((dg >= 0n) ? dg : 16n);
    const __th_1 = st;
    const __th_2 = xaBeA64Emit([sym("ldr-rb"), rd, base, idx, 0n], __th_1);
    const __th_3 = xaBeA64Emit([sym("cmp-i"), rd, 0n], __th_2);
    const __th_4 = xaBeA64Emit([sym("cset"), rd, "ne"], __th_3);
    return xaBeA64StoreGpr(dstXloc, rd, __th_4);
  } else {
    const dg = xaBeA64OpGprId(dstXloc);
    const rd = ((dg >= 0n) ? dg : 16n);
    const lop = (al_equal(mty, "i8") ? (al_truthy(zextP) ? sym("ldr-rb") : sym("ldrsb-rx")) : (al_equal(mty, "i16") ? (al_truthy(zextP) ? sym("ldr-rh") : sym("ldrsh-rx")) : (al_equal(mty, "i32") ? (al_truthy(zextP) ? sym("ldr-rw") : sym("ldrsw-rx")) : sym("ldr-rx"))));
    const __th_1 = st;
    const __th_2 = xaBeA64Emit([lop, rd, base, idx, sbit], __th_1);
    return xaBeA64StoreGpr(dstXloc, rd, __th_2);
  }
}

/**
 * Lower `l.load*`: emits zero-offset `ldar-*` for acquire/SC atomics, direct `[base + disp]`, register-offset `[base, off]`
 * (even when one of `base`/`off` is spilled, loading into `x16`), or general computed address.
 */
export function xaBeA64EmitLoadEx(dstXloc: unknown, args: unknown, dty: unknown, atomP: unknown, zextP: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
  const mty = al_str((al_truthy(hasTy) ? xaAirVOpArg1(head(args)) : dty));
  const rem = (al_truthy(hasTy) ? tail(args) : args);
  const opBase = nth(0n, rem);
  const opOff = nth(1n, rem);
  const bVarP = al_eq(xaAirVOpTag(opBase), sym("var"));
  const bXloc = (al_truthy(bVarP) ? xaBeA64VregLoc(xaAirVOpArg1(opBase), locMap, vmap, fr) : null);
  const bg = (al_truthy(bVarP) ? xaBeA64OpGprId(bXloc) : -1n);
  const offImmP = al_eq(xaAirVOpTag(opOff), sym("imm-i"));
  const oVarP = al_eq(xaAirVOpTag(opOff), sym("var"));
  const og = (al_truthy(oVarP) ? xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opOff), locMap, vmap, fr)) : -1n);
  if (al_truthy(atomP)) {
    const dg = xaBeA64OpGprId(dstXloc);
    const rd = ((dg >= 0n) ? dg : 16n);
    const ldarOp = ((al_equal(mty, "b1") || al_equal(mty, "i8")) ? sym("ldar-b") : (al_equal(mty, "i16") ? sym("ldar-h") : ((al_equal(mty, "i32") || al_equal(mty, "f32")) ? sym("ldar-w") : sym("ldar-x"))));
    const s1 = (() => {
      const __th_1 = st;
      const __th_2 = xaBeA64EmitAddrAdd(16n, opBase, opOff, locMap, vmap, fr, dataMap, __th_1);
      return xaBeA64Emit([ldarOp, rd, 16n], __th_2);
    })();
    const s2 = (al_equal(mty, "b1") ? (() => {
      const __th_1 = s1;
      const __th_2 = xaBeA64Emit([sym("cmp-i"), rd, 0n], __th_1);
      return xaBeA64Emit([sym("cset"), rd, "ne"], __th_2);
    })() : (((!al_truthy(zextP)) && (al_equal(mty, "i8") || al_equal(mty, "i16") || al_equal(mty, "i32"))) ? xaBeA64WrapRegWidth(rd, mty, true, s1) : s1));
    return xaBeA64StoreGpr(dstXloc, rd, s2);
  } else if (((bg >= 0n) && al_truthy(offImmP))) {
    const disp = xaAirVOpArg1(opOff);
    if ((al_truthy(zextP) && (al_equal(mty, "i8") || al_equal(mty, "i16") || al_equal(mty, "i32")))) {
      const dg = xaBeA64OpGprId(dstXloc);
      const rd = ((dg >= 0n) ? dg : 16n);
      const wk = (al_equal(mty, "i8") ? sym("b") : (al_equal(mty, "i16") ? sym("h") : sym("w")));
      const __th_1 = st;
      const __th_2 = xaBeA64EmitLoadOff(wk, rd, bg, disp, 17n, __th_1);
      return xaBeA64StoreGpr(dstXloc, rd, __th_2);
    } else {
      return xaBeA64LoadFromMem(dstXloc, mty, bg, disp, fr, st);
    }
  } else if (al_truthy(offImmP)) {
    const disp = xaAirVOpArg1(opOff);
    const s1 = xaBeA64LoadOpGpr(opBase, 16n, locMap, vmap, fr, null, dataMap, st);
    if ((al_truthy(zextP) && (al_equal(mty, "i8") || al_equal(mty, "i16") || al_equal(mty, "i32")))) {
      const dg = xaBeA64OpGprId(dstXloc);
      const rd = ((dg >= 0n) ? dg : 16n);
      const wk = (al_equal(mty, "i8") ? sym("b") : (al_equal(mty, "i16") ? sym("h") : sym("w")));
      const __th_1 = s1;
      const __th_2 = xaBeA64EmitLoadOff(wk, rd, 16n, disp, 17n, __th_1);
      return xaBeA64StoreGpr(dstXloc, rd, __th_2);
    } else {
      return xaBeA64LoadFromMem(dstXloc, mty, 16n, disp, fr, s1);
    }
  } else if (al_truthy(xaBeA64RegOffRegsOkP(bg, og))) {
    return xaBeA64EmitRegoffLoad(dstXloc, mty, zextP, bg, og, 0n, fr, st);
  } else if (al_truthy(xaBeA64RegOkP(og))) {
    const __th_1 = st;
    const __th_2 = xaBeA64LoadOpGpr(opBase, 16n, locMap, vmap, fr, null, dataMap, __th_1);
    return xaBeA64EmitRegoffLoad(dstXloc, mty, zextP, 16n, og, 0n, fr, __th_2);
  } else if (al_truthy(xaBeA64RegOkP(bg))) {
    const __th_1 = st;
    const __th_2 = xaBeA64LoadOpGpr(opOff, 16n, locMap, vmap, fr, null, dataMap, __th_1);
    return xaBeA64EmitRegoffLoad(dstXloc, mty, zextP, bg, 16n, 0n, fr, __th_2);
  } else {
    const s1 = xaBeA64EmitAddrAdd(16n, opBase, opOff, locMap, vmap, fr, dataMap, st);
    if ((al_truthy(zextP) && (al_equal(mty, "i8") || al_equal(mty, "i16") || al_equal(mty, "i32")))) {
      const dg = xaBeA64OpGprId(dstXloc);
      const rd = ((dg >= 0n) ? dg : 16n);
      const wk = (al_equal(mty, "i8") ? sym("b") : (al_equal(mty, "i16") ? sym("h") : sym("w")));
      const __th_1 = s1;
      const __th_2 = xaBeA64EmitLoadOff(wk, rd, 16n, 0n, 17n, __th_1);
      return xaBeA64StoreGpr(dstXloc, rd, __th_2);
    } else {
      return xaBeA64LoadFromMem(dstXloc, mty, 16n, 0n, fr, s1);
    }
  }
}

/** Lower `l.load*` without forced zero-extension via `xa-be-a64-emit-load-ex`. */
export function xaBeA64EmitLoad(dstXloc: unknown, args: unknown, dty: unknown, atomP: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  return xaBeA64EmitLoadEx(dstXloc, args, dty, atomP, null, locMap, vmap, fr, dataMap, st);
}

/** Load an operand into an FPR using `tmp-gpr` for constants, narrowing f64 immediates via `fcvt-sd` for f32. */
export function xaBeA64LoadOpFprTypedWithTmp(op: unknown, ety: unknown, freg: unknown, tmpGpr: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const st1 = xaBeA64LoadOpFprWithTmp(op, freg, tmpGpr, locMap, vmap, fr, dataMap, st);
  if ((al_equal(ety, "f32") && (!(al_eq(xaAirVOpTag(op), sym("var")))))) {
    return xaBeA64Emit([sym("fcvt-sd"), freg, freg], st1);
  } else {
    return st1;
  }
}

/** Load an operand into an FPR with f32 immediate narrowing, using default scratch `x16`. */
export function xaBeA64LoadOpFprTyped(op: unknown, ety: unknown, freg: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  return xaBeA64LoadOpFprTypedWithTmp(op, ety, freg, 16n, locMap, vmap, fr, dataMap, st);
}

/** Store a typed value to `[base + disp]`, emitting `stlr-*` for release/SC atomics without clobbering `base`. */
export function xaBeA64StoreToMem(ty: unknown, baseReg: unknown, disp: unknown, opVal: unknown, atomP: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const vVarP = al_eq(xaAirVOpTag(opVal), sym("var"));
  const vXloc = (al_truthy(vVarP) ? xaBeA64VregLoc(xaAirVOpArg1(opVal), locMap, vmap, fr) : null);
  const vg = (al_truthy(vVarP) ? xaBeA64OpGprId(vXloc) : -1n);
  const vx = (al_truthy(vVarP) ? xaBeA64OpFprId(vXloc) : -1n);
  const ctmp = ((baseReg === 16n) ? 17n : 16n);
  if (al_truthy(atomP)) {
    const areg = ((baseReg === 17n) ? 16n : 17n);
    const stlrOp = ((al_equal(ty, "b1") || al_equal(ty, "i8")) ? sym("stlr-b") : (al_equal(ty, "i16") ? sym("stlr-h") : ((al_equal(ty, "i32") || al_equal(ty, "f32")) ? sym("stlr-w") : sym("stlr-x"))));
    const plainIntP = (
      al_bool((!(al_equal(ty, "b1")))) &&
      (al_bool((!(al_equal(ty, "f32")))) && al_bool((!(al_equal(ty, "f64")))))
    );
    const imm0P = (
      al_truthy(plainIntP)
        ? (al_eq(xaAirVOpTag(opVal), sym("imm-i")) && al_equal(xaAirVOpArg1(opVal), 0n))
        : null
    );
    if ((al_truthy(plainIntP) && ((vg >= 0n) || al_truthy(imm0P)))) {
      const vreg = ((vg >= 0n) ? vg : 31n);
      if (al_equal(disp, 0n)) {
        return xaBeA64Emit([stlrOp, vreg, baseReg], st);
      } else {
        const __th_1 = st;
        const __th_2 = xaBeA64EmitAddOff(areg, baseReg, disp, ((areg === 17n) ? 16n : 17n), __th_1);
        return xaBeA64Emit([stlrOp, vreg, areg], __th_2);
      }
    } else if ((al_truthy(plainIntP) && al_equal(disp, 0n))) {
      const vreg = ((baseReg === 16n) ? 17n : 16n);
      const __th_1 = st;
      const __th_2 = xaBeA64LoadOpGpr(opVal, vreg, locMap, vmap, fr, null, dataMap, __th_1);
      return xaBeA64Emit([stlrOp, vreg, baseReg], __th_2);
    } else if ((al_truthy(plainIntP) &&
      (!(baseReg === 16n)) &&
      (!(baseReg === 17n)) &&
      (disp >= -4095n) &&
      (disp <= 4095n))) {
      const __th_1 = st;
      const __th_2 = xaBeA64LoadOpGpr(opVal, 16n, locMap, vmap, fr, null, dataMap, __th_1);
      const __th_3 = xaBeA64EmitAddOff(17n, baseReg, disp, 17n, __th_2);
      return xaBeA64Emit([stlrOp, 16n, 17n], __th_3);
    } else {
      const t0 = xaBeA64PickGprTemp([baseReg]);
      const tmp1 = xaBeA64FrTmp1(fr);
      const s0 = xaBeA64EmitStoreOff(sym("x"), t0, 29n, tmp1, 17n, st);
      const s1 = (al_equal(ty, "f32") ? (() => {
        const __th_1 = s0;
        const __th_2 = xaBeA64LoadOpFprTypedWithTmp(opVal, "f32", 30n, ctmp, locMap, vmap, fr, dataMap, __th_1);
        return xaBeA64Emit([sym("fmov-xs"), t0, 30n], __th_2);
      })() : (al_equal(ty, "f64") ? (() => {
        const __th_1 = s0;
        const __th_2 = xaBeA64LoadOpFprWithTmp(opVal, 30n, ctmp, locMap, vmap, fr, dataMap, __th_1);
        return xaBeA64Emit([sym("fmov-xd"), t0, 30n], __th_2);
      })() : xaBeA64LoadOpGpr(opVal, t0, locMap, vmap, fr, null, dataMap, s0)));
      const s2 = (
        al_equal(ty, "b1")
          ? (() => {
            const __th_1 = s1;
            const __th_2 = xaBeA64Emit([sym("cmp-i"), t0, 0n], __th_1);
            return xaBeA64Emit([sym("cset"), t0, "ne"], __th_2);
          })()
          : s1
      );
      const __th_1 = s2;
      const __th_2 = xaBeA64EmitAddOff(areg, baseReg, disp, ((areg === 17n) ? 16n : 17n), __th_1);
      const __th_3 = xaBeA64Emit([stlrOp, t0, areg], __th_2);
      return xaBeA64EmitLoadOff(sym("x"), t0, 29n, tmp1, 17n, __th_3);
    }
  } else if (al_equal(ty, "f64")) {
    if ((vx >= 0n)) {
      return xaBeA64EmitStoreOff(sym("d"), vx, baseReg, disp, ((baseReg === 17n) ? 16n : 17n), st);
    } else {
      const __th_1 = st;
      const __th_2 = xaBeA64LoadOpFprWithTmp(opVal, 30n, ctmp, locMap, vmap, fr, dataMap, __th_1);
      return xaBeA64EmitStoreOff(sym("d"), 30n, baseReg, disp, ((baseReg === 17n) ? 16n : 17n), __th_2);
    }
  } else if (al_equal(ty, "f32")) {
    if ((vx >= 0n)) {
      return xaBeA64EmitStoreOff(sym("s"), vx, baseReg, disp, ((baseReg === 17n) ? 16n : 17n), st);
    } else {
      const __th_1 = st;
      const __th_2 = xaBeA64LoadOpFprTypedWithTmp(opVal, "f32", 30n, ctmp, locMap, vmap, fr, dataMap, __th_1);
      return xaBeA64EmitStoreOff(sym("s"), 30n, baseReg, disp, ((baseReg === 17n) ? 16n : 17n), __th_2);
    }
  } else if (al_equal(ty, "b1")) {
    const th = ((baseReg === 17n) ? 16n : 17n);
    if ((!(baseReg === 16n))) {
      const __th_1 = st;
      const __th_2 = xaBeA64LoadOpGpr(opVal, 16n, locMap, vmap, fr, null, dataMap, __th_1);
      const __th_3 = xaBeA64Emit([sym("cmp-i"), 16n, 0n], __th_2);
      const __th_4 = xaBeA64Emit([sym("cset"), 16n, "ne"], __th_3);
      return xaBeA64EmitStoreOff(sym("b"), 16n, baseReg, disp, 17n, __th_4);
    } else if (al_truthy(xaBeA64OffDirectP(disp, 1n))) {
      const __th_1 = st;
      const __th_2 = xaBeA64LoadOpGpr(opVal, 17n, locMap, vmap, fr, null, dataMap, __th_1);
      const __th_3 = xaBeA64Emit([sym("cmp-i"), 17n, 0n], __th_2);
      const __th_4 = xaBeA64Emit([sym("cset"), 17n, "ne"], __th_3);
      return xaBeA64EmitStoreOff(sym("b"), 17n, baseReg, disp, 17n, __th_4);
    } else {
      const t0 = xaBeA64PickGprTemp([baseReg]);
      const tmp1 = xaBeA64FrTmp1(fr);
      const __th_1 = st;
      const __th_2 = xaBeA64EmitStoreOff(sym("x"), t0, 29n, tmp1, 17n, __th_1);
      const __th_3 = xaBeA64LoadOpGpr(opVal, t0, locMap, vmap, fr, null, dataMap, __th_2);
      const __th_4 = xaBeA64Emit([sym("cmp-i"), t0, 0n], __th_3);
      const __th_5 = xaBeA64Emit([sym("cset"), t0, "ne"], __th_4);
      const __th_6 = xaBeA64EmitStoreOff(sym("b"), t0, baseReg, disp, th, __th_5);
      return xaBeA64EmitLoadOff(sym("x"), t0, 29n, tmp1, 17n, __th_6);
    }
  } else {
    const wk = (al_equal(ty, "i8") ? sym("b") : (al_equal(ty, "i16") ? sym("h") : (al_equal(ty, "i32") ? sym("w") : sym("x"))));
    const th = ((baseReg === 17n) ? 16n : 17n);
    if ((vg >= 0n)) {
      return xaBeA64EmitStoreOff(wk, vg, baseReg, disp, th, st);
    } else if ((al_eq(xaAirVOpTag(opVal), sym("imm-i")) && al_equal(xaAirVOpArg1(opVal), 0n))) {
      return xaBeA64EmitStoreOff(wk, 31n, baseReg, disp, th, st);
    } else if ((!(baseReg === 16n))) {
      const __th_1 = st;
      const __th_2 = xaBeA64LoadOpGpr(opVal, 16n, locMap, vmap, fr, null, dataMap, __th_1);
      return xaBeA64EmitStoreOff(wk, 16n, baseReg, disp, 17n, __th_2);
    } else if (al_truthy(xaBeA64OffDirectP(disp, xaBeA64WkScale(wk)))) {
      const __th_1 = st;
      const __th_2 = xaBeA64LoadOpGpr(opVal, 17n, locMap, vmap, fr, null, dataMap, __th_1);
      return xaBeA64EmitStoreOff(wk, 17n, baseReg, disp, 17n, __th_2);
    } else {
      const t0 = xaBeA64PickGprTemp([baseReg]);
      const tmp1 = xaBeA64FrTmp1(fr);
      const __th_1 = st;
      const __th_2 = xaBeA64EmitStoreOff(sym("x"), t0, 29n, tmp1, 17n, __th_1);
      const __th_3 = xaBeA64LoadOpGpr(opVal, t0, locMap, vmap, fr, null, dataMap, __th_2);
      const __th_4 = xaBeA64EmitStoreOff(wk, t0, baseReg, disp, th, __th_3);
      return xaBeA64EmitLoadOff(sym("x"), t0, 29n, tmp1, 17n, __th_4);
    }
  }
}

/** Lower `l.store` / `l.store.vol` / `l.store.rel` / `l.store.sc` via direct `[base + disp]` or computed address in `x16`. */
export function xaBeA64EmitStore(args: unknown, atomP: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
  const rem = (al_truthy(hasTy) ? tail(args) : args);
  const opBase = nth(0n, rem);
  const opOff = nth(1n, rem);
  const opVal = nth(2n, rem);
  const mty = al_str((al_truthy(hasTy) ? xaAirVOpArg1(head(args)) : (al_eq(xaAirVOpTag(opVal), sym("var")) ? (vmap.has(xaAirVOpArg1(opVal)) ? "val" : "i64") : "i64")));
  const bVarP = al_eq(xaAirVOpTag(opBase), sym("var"));
  const bXloc = (al_truthy(bVarP) ? xaBeA64VregLoc(xaAirVOpArg1(opBase), locMap, vmap, fr) : null);
  const bg = (al_truthy(bVarP) ? xaBeA64OpGprId(bXloc) : -1n);
  const offImmP = al_eq(xaAirVOpTag(opOff), sym("imm-i"));
  const oVarP = al_eq(xaAirVOpTag(opOff), sym("var"));
  const og = (al_truthy(oVarP) ? xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opOff), locMap, vmap, fr)) : -1n);
  if (((bg >= 0n) && al_truthy(offImmP) && (!al_truthy(atomP)))) {
    return xaBeA64StoreToMem(mty, bg, xaAirVOpArg1(opOff), opVal, null, locMap, vmap, fr, dataMap, st);
  } else if ((al_truthy(offImmP) && (!al_truthy(atomP)))) {
    const __th_1 = st;
    const __th_2 = xaBeA64LoadOpGpr(opBase, 16n, locMap, vmap, fr, null, dataMap, __th_1);
    return xaBeA64StoreToMem(mty, 16n, xaAirVOpArg1(opOff), opVal, null, locMap, vmap, fr, dataMap, __th_2);
  } else if (((!al_truthy(atomP)) &&
    (!(al_equal(mty, "b1"))) &&
    (!(al_equal(mty, "f64"))) &&
    (!(al_equal(mty, "f32"))) &&
    (al_truthy(xaBeA64RegOkP(bg)) || al_truthy(xaBeA64RegOkP(og))))) {
    const vVarP = al_eq(xaAirVOpTag(opVal), sym("var"));
    const vg = (al_truthy(vVarP) ? xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opVal), locMap, vmap, fr)) : -1n);
    const zP = (al_eq(xaAirVOpTag(opVal), sym("imm-i")) && al_equal(xaAirVOpArg1(opVal), 0n));
    const sop = (al_equal(mty, "i8") ? sym("str-rb") : (al_equal(mty, "i16") ? sym("str-rh") : (al_equal(mty, "i32") ? sym("str-rw") : sym("str-rx"))));
    if (al_truthy(xaBeA64RegOffRegsOkP(bg, og))) {
      if ((vg >= 0n)) {
        return xaBeA64Emit([sop, vg, bg, og, 0n], st);
      } else if (al_truthy(zP)) {
        return xaBeA64Emit([sop, 31n, bg, og, 0n], st);
      } else {
        const __th_1 = st;
        const __th_2 = xaBeA64LoadOpGpr(opVal, 16n, locMap, vmap, fr, null, dataMap, __th_1);
        return xaBeA64Emit([sop, 16n, bg, og, 0n], __th_2);
      }
    } else if ((al_truthy(xaBeA64RegOkP(og)) && (al_truthy(xaBeA64RegOkP(vg)) || al_truthy(zP)))) {
      const __th_1 = st;
      const __th_2 = xaBeA64LoadOpGpr(opBase, 16n, locMap, vmap, fr, null, dataMap, __th_1);
      return xaBeA64Emit([sop, (al_truthy(zP) ? 31n : vg), 16n, og, 0n], __th_2);
    } else if ((al_truthy(xaBeA64RegOkP(bg)) && (al_truthy(xaBeA64RegOkP(vg)) || al_truthy(zP)))) {
      const __th_1 = st;
      const __th_2 = xaBeA64LoadOpGpr(opOff, 16n, locMap, vmap, fr, null, dataMap, __th_1);
      return xaBeA64Emit([sop, (al_truthy(zP) ? 31n : vg), bg, 16n, 0n], __th_2);
    } else {
      const __th_1 = st;
      const __th_2 = xaBeA64EmitAddrAdd(16n, opBase, opOff, locMap, vmap, fr, dataMap, __th_1);
      return xaBeA64StoreToMem(mty, 16n, 0n, opVal, null, locMap, vmap, fr, dataMap, __th_2);
    }
  } else {
    const __th_1 = st;
    const __th_2 = xaBeA64EmitAddrAdd(16n, opBase, opOff, locMap, vmap, fr, dataMap, __th_1);
    return xaBeA64StoreToMem(mty, 16n, 0n, opVal, atomP, locMap, vmap, fr, dataMap, __th_2);
  }
}

/** Compute indexed byte address `base + idx * scale + disp` into `areg` without clobbering live vregs. */
export function xaBeA64EmitIdxAddr(areg: unknown, opBase: unknown, opIdx: unknown, opSc: unknown, opDisp: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const bVarP = al_eq(xaAirVOpTag(opBase), sym("var"));
  const bg = (
    al_truthy(bVarP)
      ? xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opBase), locMap, vmap, fr))
      : -1n
  );
  const ig = (
    al_eq(xaAirVOpTag(opIdx), sym("var"))
      ? xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opIdx), locMap, vmap, fr))
      : -1n
  );
  const scVarP = (al_bool((!(opSc === null))) && al_eq(xaAirVOpTag(opSc), sym("var")));
  const sg = (al_truthy(scVarP) ? xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opSc), locMap, vmap, fr)) : -1n);
  const dispVarP = (al_bool((!(opDisp === null))) && al_eq(xaAirVOpTag(opDisp), sym("var")));
  const dg = (
    al_truthy(dispVarP)
      ? xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opDisp), locMap, vmap, fr))
      : -1n
  );
  const scImmP = (al_bool((!(opSc === null))) && al_eq(xaAirVOpTag(opSc), sym("imm-i")));
  const scVal = ((opSc === null) ? 8n : (al_truthy(scImmP) ? xaAirVOpArg1(opSc) : -1n));
  const dispImmP = (al_bool((opDisp === null)) || al_eq(xaAirVOpTag(opDisp), sym("imm-i")));
  const dispVal = (((!(opDisp === null)) && al_truthy(dispImmP)) ? xaAirVOpArg1(opDisp) : 0n);
  const sh = ((scVal === 1n) ? 0n : ((scVal === 2n) ? 1n : ((scVal === 4n) ? 2n : ((scVal === 8n) ? 3n : -1n))));
  if (((!(areg === 17n)) && al_truthy(dispImmP) && (sh >= 0n))) {
    const ri = (((ig >= 0n) && (!(ig === areg))) ? ig : 17n);
    const s0 = ((ri === 17n) ? xaBeA64LoadOpGpr(opIdx, 17n, locMap, vmap, fr, null, dataMap, st) : st);
    const rb = (((bg >= 0n) && (!(bg === areg))) ? bg : areg);
    const s1 = ((rb === areg) ? xaBeA64LoadOpGpr(opBase, areg, locMap, vmap, fr, null, dataMap, s0) : s0);
    const s2 = (
      (sh === 0n)
        ? xaBeA64Emit([sym("add-r"), areg, rb, ri], s1)
        : xaBeA64Emit([sym("add-r-lsl"), areg, rb, ri, sh], s1)
    );
    if ((!(al_equal(dispVal, 0n)))) {
      return xaBeA64EmitAddOff(areg, areg, dispVal, 17n, s2);
    } else {
      return s2;
    }
  } else {
    const forb0 = ((bg >= 0n) ? [areg, bg] : [areg]);
    const forb1 = ((sg >= 0n) ? cons(sg, forb0) : forb0);
    const forb = ((dg >= 0n) ? cons(dg, forb1) : forb1);
    const t0 = xaBeA64PickGprTemp(forb);
    const tmp1 = xaBeA64FrTmp1(fr);
    const s0 = xaBeA64EmitStoreOff(sym("x"), t0, 29n, tmp1, 17n, st);
    const s1 = xaBeA64LoadOpGpr(opIdx, t0, locMap, vmap, fr, null, dataMap, s0);
    const s2 = ((scVal === 1n) ? s1 : ((scVal === 2n) ? xaBeA64Emit([sym("ubfm"), t0, t0, 63n, 62n], s1) : ((scVal === 4n) ? xaBeA64Emit([sym("ubfm"), t0, t0, 62n, 61n], s1) : ((scVal === 8n) ? xaBeA64Emit([sym("ubfm"), t0, t0, 61n, 60n], s1) : ((scVal >= 0n) ? (() => {
      const __th_1 = s1;
      const __th_2 = xaBeA64EmitImm64(17n, scVal, __th_1);
      return xaBeA64Emit([sym("mul"), t0, t0, 17n], __th_2);
    })() : (() => {
      const __th_1 = s1;
      const __th_2 = xaBeA64LoadOpGpr(opSc, 17n, locMap, vmap, fr, null, dataMap, __th_1);
      return xaBeA64Emit([sym("mul"), t0, t0, 17n], __th_2);
    })())))));
    const s3 = (
      ((!(opDisp === null)) && (!al_truthy(dispImmP)))
        ? (() => {
          const __th_1 = s2;
          const __th_2 = xaBeA64LoadOpGpr(opDisp, 17n, locMap, vmap, fr, null, dataMap, __th_1);
          return xaBeA64Emit([sym("add-r"), t0, t0, 17n], __th_2);
        })()
        : s2
    );
    const s4 = (() => {
      const __th_1 = s3;
      const __th_2 = xaBeA64LoadOpGpr(opBase, areg, locMap, vmap, fr, null, dataMap, __th_1);
      return xaBeA64Emit([sym("add-r"), areg, areg, t0], __th_2);
    })();
    const s5 = (
      (al_truthy(dispImmP) && (!(al_equal(dispVal, 0n))))
        ? xaBeA64EmitAddOff(areg, areg, dispVal, 17n, s4)
        : s4
    );
    return xaBeA64EmitLoadOff(sym("x"), t0, 29n, tmp1, 17n, s5);
  }
}

/** Test whether an optional indexed-memory displacement operand is absent or immediate zero. */
export function xaBeA64ZeroDispP(opDisp: unknown): unknown {
  return (
    al_bool((opDisp === null)) ||
    (al_eq(xaAirVOpTag(opDisp), sym("imm-i")) && al_bool((xaAirVOpArg1(opDisp) === 0n)))
  );
}

/** Extract an i32-bounded immediate displacement for indexed addressing, or nil if dynamic. */
export function xaBeA64DispImm(opDisp: unknown): unknown {
  if ((opDisp === null)) {
    return 0n;
  } else if ((al_eq(xaAirVOpTag(opDisp), sym("imm-i")) && al_truthy(xaBeA64I32Fits(xaAirVOpArg1(opDisp))))) {
    return xaAirVOpArg1(opDisp);
  } else {
    return null;
  }
}

/** Extract an immediate index scale factor (defaulting to 8 when omitted), or -1 if dynamic. */
export function xaBeA64ImmScale(opSc: unknown): unknown {
  if ((opSc === null)) {
    return 8n;
  } else if (al_eq(xaAirVOpTag(opSc), sym("imm-i"))) {
    return xaAirVOpArg1(opSc);
  } else {
    return -1n;
  }
}

/** Verify base and index GPRs are valid non-scratch registers (0..30 excluding x16/x17) for register-offset loads/stores. */
export function xaBeA64RegOffRegsOkP(bg: unknown, ig: unknown): unknown {
  return (
    al_bool((bg >= 0n)) &&
    (
      al_bool((bg <= 30n)) &&
      (
        al_bool((!(bg === 16n))) &&
        (
          al_bool((!(bg === 17n))) &&
          (
            al_bool((ig >= 0n)) &&
            (al_bool((ig <= 30n)) && (al_bool((!(ig === 16n))) && al_bool((!(ig === 17n)))))
          )
        )
      )
    )
  );
}

/** Return the natural byte width (1, 2, 4, or 8) of an AIR scalar memory type. */
export function xaBeA64MtyAccessSize(mty: unknown): unknown {
  if ((al_equal(mty, "f64") || al_equal(mty, "i64") || al_equal(mty, "val") || al_equal(mty, "ptr"))) {
    return 8n;
  } else if ((al_equal(mty, "f32") || al_equal(mty, "i32"))) {
    return 4n;
  } else if (al_equal(mty, "i16")) {
    return 2n;
  } else if ((al_equal(mty, "i8") || al_equal(mty, "b1"))) {
    return 1n;
  } else {
    return 8n;
  }
}

/**
 * Lower `l.loadx` using native AArch64 `[Xn, Xm, LSL #scale]` register-offset loads when scale is 1 or access-size,
 * including when either `base` or `idx` is spilled (loaded into `x16` without `tmp1` spill/reload).
 */
export function xaBeA64EmitLoadxEx(dstXloc: unknown, args: unknown, dty: unknown, zextP: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
  const mty = al_str((al_truthy(hasTy) ? xaAirVOpArg1(head(args)) : dty));
  const rem = (al_truthy(hasTy) ? tail(args) : args);
  const opBase = nth(0n, rem);
  const opIdx = nth(1n, rem);
  const nrem = xaListLen(rem);
  const opSc = ((nrem >= 3n) ? nth(2n, rem) : null);
  const opDisp = ((nrem >= 4n) ? nth(3n, rem) : null);
  const bg = (
    al_eq(xaAirVOpTag(opBase), sym("var"))
      ? xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opBase), locMap, vmap, fr))
      : -1n
  );
  const ig = (
    al_eq(xaAirVOpTag(opIdx), sym("var"))
      ? xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opIdx), locMap, vmap, fr))
      : -1n
  );
  const scVal = xaBeA64ImmScale(opSc);
  const asz = xaBeA64MtyAccessSize(mty);
  const dispVal = xaBeA64DispImm(opDisp);
  const scOk = (al_bool((!(dispVal === null))) && (al_bool((scVal === 1n)) || al_bool((scVal === asz))));
  const sbit = ((scVal === 1n) ? 0n : 1n);
  if ((al_truthy(scOk) && al_truthy(xaBeA64RegOffRegsOkP(bg, ig)))) {
    const hasDisp = al_bool((!(dispVal === 0n)));
    const base = (al_truthy(hasDisp) ? 16n : bg);
    const st0 = (al_truthy(hasDisp) ? xaBeA64EmitAddOff(16n, bg, dispVal, 17n, st) : st);
    return xaBeA64EmitRegoffLoad(dstXloc, mty, zextP, base, ig, sbit, fr, st0);
  } else if ((al_truthy(scOk) && al_truthy(xaBeA64RegOkP(ig)))) {
    const st0 = xaBeA64LoadOpGpr(opBase, 16n, locMap, vmap, fr, null, dataMap, st);
    const st1 = ((!(dispVal === 0n)) ? xaBeA64EmitAddOff(16n, 16n, dispVal, 17n, st0) : st0);
    return xaBeA64EmitRegoffLoad(dstXloc, mty, zextP, 16n, ig, sbit, fr, st1);
  } else if ((al_truthy(scOk) && (dispVal === 0n) && al_truthy(xaBeA64RegOkP(bg)))) {
    const __th_1 = st;
    const __th_2 = xaBeA64LoadOpGpr(opIdx, 16n, locMap, vmap, fr, null, dataMap, __th_1);
    return xaBeA64EmitRegoffLoad(dstXloc, mty, zextP, bg, 16n, sbit, fr, __th_2);
  } else {
    const s1 = xaBeA64EmitIdxAddr(16n, opBase, opIdx, opSc, opDisp, locMap, vmap, fr, dataMap, st);
    if ((al_truthy(zextP) && (al_equal(mty, "i8") || al_equal(mty, "i16") || al_equal(mty, "i32")))) {
      const dg = xaBeA64OpGprId(dstXloc);
      const rd = ((dg >= 0n) ? dg : 16n);
      const wk = (al_equal(mty, "i8") ? sym("b") : (al_equal(mty, "i16") ? sym("h") : sym("w")));
      const __th_1 = s1;
      const __th_2 = xaBeA64EmitLoadOff(wk, rd, 16n, 0n, 17n, __th_1);
      return xaBeA64StoreGpr(dstXloc, rd, __th_2);
    } else {
      return xaBeA64LoadFromMem(dstXloc, mty, 16n, 0n, fr, s1);
    }
  }
}

/** Lower indexed `l.loadx` without forced zero-extension via `xa-be-a64-emit-loadx-ex`. */
export function xaBeA64EmitLoadx(dstXloc: unknown, args: unknown, dty: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  return xaBeA64EmitLoadxEx(dstXloc, args, dty, null, locMap, vmap, fr, dataMap, st);
}

/**
 * Lower `l.storex` using native AArch64 `[Xn, Xm, LSL #scale]` register-offset stores when scale is 1 or access-size,
 * including when either `base` or `idx` is spilled and the stored value is already in a register or zero.
 */
export function xaBeA64EmitStorex(args: unknown, valtbl: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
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
  const bg = (
    al_eq(xaAirVOpTag(opBase), sym("var"))
      ? xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opBase), locMap, vmap, fr))
      : -1n
  );
  const ig = (
    al_eq(xaAirVOpTag(opIdx), sym("var"))
      ? xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opIdx), locMap, vmap, fr))
      : -1n
  );
  const scVal = xaBeA64ImmScale(opSc);
  const asz = xaBeA64MtyAccessSize(mty);
  const dispVal = xaBeA64DispImm(opDisp);
  const scOk = (al_bool((!(dispVal === null))) && (al_bool((scVal === 1n)) || al_bool((scVal === asz))));
  const sbit = ((scVal === 1n) ? 0n : 1n);
  const vVarP = al_eq(xaAirVOpTag(opVal), sym("var"));
  const vXloc = (al_truthy(vVarP) ? xaBeA64VregLoc(xaAirVOpArg1(opVal), locMap, vmap, fr) : null);
  const vg = (al_truthy(vVarP) ? xaBeA64OpGprId(vXloc) : -1n);
  const vx = (al_truthy(vVarP) ? xaBeA64OpFprId(vXloc) : -1n);
  const zP = (al_eq(xaAirVOpTag(opVal), sym("imm-i")) && al_equal(xaAirVOpArg1(opVal), 0n));
  if ((al_truthy(scOk) && al_truthy(xaBeA64RegOffRegsOkP(bg, ig)))) {
    const hasDisp = al_bool((!(dispVal === 0n)));
    const base = (al_truthy(hasDisp) ? 16n : bg);
    const vtmp = (al_truthy(hasDisp) ? 17n : 16n);
    if ((al_equal(mty, "f64") || al_equal(mty, "f32"))) {
      const fop = (al_equal(mty, "f64") ? sym("str-rd") : sym("str-rs"));
      if ((vx >= 0n)) {
        const st0 = (al_truthy(hasDisp) ? xaBeA64EmitAddOff(16n, bg, dispVal, 17n, st) : st);
        return xaBeA64Emit([fop, vx, base, ig, sbit], st0);
      } else {
        const st0 = xaBeA64LoadOpFprTypedWithTmp(opVal, mty, 30n, 16n, locMap, vmap, fr, dataMap, st);
        const __th_1 = (al_truthy(hasDisp) ? xaBeA64EmitAddOff(16n, bg, dispVal, 17n, st0) : st0);
        return xaBeA64Emit([fop, 30n, base, ig, sbit], __th_1);
      }
    } else if (al_equal(mty, "b1")) {
      const st0 = (() => {
        const __th_1 = st;
        const __th_2 = xaBeA64LoadOpGpr(opVal, vtmp, locMap, vmap, fr, null, dataMap, __th_1);
        const __th_3 = xaBeA64Emit([sym("cmp-i"), vtmp, 0n], __th_2);
        return xaBeA64Emit([sym("cset"), vtmp, "ne"], __th_3);
      })();
      const __th_1 = (al_truthy(hasDisp) ? xaBeA64EmitAddOff(16n, bg, dispVal, 17n, st0) : st0);
      return xaBeA64Emit([sym("str-rb"), vtmp, base, ig, 0n], __th_1);
    } else {
      const sop = (al_equal(mty, "i8") ? sym("str-rb") : (al_equal(mty, "i16") ? sym("str-rh") : (al_equal(mty, "i32") ? sym("str-rw") : sym("str-rx"))));
      if ((vg >= 0n)) {
        const st0 = (al_truthy(hasDisp) ? xaBeA64EmitAddOff(16n, bg, dispVal, 17n, st) : st);
        return xaBeA64Emit([sop, vg, base, ig, sbit], st0);
      } else if (al_truthy(zP)) {
        const st0 = (al_truthy(hasDisp) ? xaBeA64EmitAddOff(16n, bg, dispVal, 17n, st) : st);
        return xaBeA64Emit([sop, 31n, base, ig, sbit], st0);
      } else {
        const st0 = xaBeA64LoadOpGpr(opVal, vtmp, locMap, vmap, fr, null, dataMap, st);
        const __th_1 = (al_truthy(hasDisp) ? xaBeA64EmitAddOff(16n, bg, dispVal, 17n, st0) : st0);
        return xaBeA64Emit([sop, vtmp, base, ig, sbit], __th_1);
      }
    }
  } else if ((al_truthy(scOk) &&
    al_truthy(xaBeA64RegOkP(ig)) &&
    (((al_equal(mty, "f64") || al_equal(mty, "f32")) && (vx >= 0n)) ||
      ((!(al_equal(mty, "b1"))) &&
        (!(al_equal(mty, "f64"))) &&
        (!(al_equal(mty, "f32"))) &&
        (al_truthy(xaBeA64RegOkP(vg)) || al_truthy(zP)))))) {
    const st0 = xaBeA64LoadOpGpr(opBase, 16n, locMap, vmap, fr, null, dataMap, st);
    const st1 = ((!(dispVal === 0n)) ? xaBeA64EmitAddOff(16n, 16n, dispVal, 17n, st0) : st0);
    if ((al_equal(mty, "f64") || al_equal(mty, "f32"))) {
      return xaBeA64Emit([(al_equal(mty, "f64") ? sym("str-rd") : sym("str-rs")), vx, 16n, ig, sbit], st1);
    } else {
      const sop = (al_equal(mty, "i8") ? sym("str-rb") : (al_equal(mty, "i16") ? sym("str-rh") : (al_equal(mty, "i32") ? sym("str-rw") : sym("str-rx"))));
      return xaBeA64Emit([sop, (al_truthy(zP) ? 31n : vg), 16n, ig, sbit], st1);
    }
  } else if ((al_truthy(scOk) &&
    (dispVal === 0n) &&
    al_truthy(xaBeA64RegOkP(bg)) &&
    (((al_equal(mty, "f64") || al_equal(mty, "f32")) && (vx >= 0n)) ||
      ((!(al_equal(mty, "b1"))) &&
        (!(al_equal(mty, "f64"))) &&
        (!(al_equal(mty, "f32"))) &&
        (al_truthy(xaBeA64RegOkP(vg)) || al_truthy(zP)))))) {
    const st0 = xaBeA64LoadOpGpr(opIdx, 16n, locMap, vmap, fr, null, dataMap, st);
    if ((al_equal(mty, "f64") || al_equal(mty, "f32"))) {
      return xaBeA64Emit([(al_equal(mty, "f64") ? sym("str-rd") : sym("str-rs")), vx, bg, 16n, sbit], st0);
    } else {
      const sop = (al_equal(mty, "i8") ? sym("str-rb") : (al_equal(mty, "i16") ? sym("str-rh") : (al_equal(mty, "i32") ? sym("str-rw") : sym("str-rx"))));
      return xaBeA64Emit([sop, (al_truthy(zP) ? 31n : vg), bg, 16n, sbit], st0);
    }
  } else {
    const __th_1 = st;
    const __th_2 = xaBeA64EmitIdxAddr(16n, opBase, opIdx, opSc, opDisp, locMap, vmap, fr, dataMap, __th_1);
    return xaBeA64StoreToMem(mty, 16n, 0n, opVal, null, locMap, vmap, fr, dataMap, __th_2);
  }
}

/**
 * Lower `l.store.wb`: write slot, fast-skip fixnums/nil and nursery-only writes when no arena is active,
 * and call `rt_rem_slot` only for old-gen or arena-active pointer writes.
 */
export function xaBeA64EmitStoreWb(args: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
  const rem = (al_truthy(hasTy) ? tail(args) : args);
  const opBase = nth(0n, rem);
  const opOff = nth(1n, rem);
  const opVal = nth(2n, rem);
  const vVarP = al_eq(xaAirVOpTag(opVal), sym("var"));
  const vg = (al_truthy(vVarP) ? xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opVal), locMap, vmap, fr)) : -1n);
  const tmp0 = xaBeA64FrTmp0(fr);
  const lskipR = xaBeA64NewLbl(".Lwbs_", st);
  const lskip = head(lskipR);
  const lcallR = xaBeA64NewLbl(".Lwbc_", tail(lskipR));
  const lcall = head(lcallR);
  const st1 = (
    (vg === 0n)
      ? (() => {
        const __th_1 = tail(lcallR);
        const __th_2 = xaBeA64EmitStoreOff(sym("x"), 0n, 29n, tmp0, 17n, __th_1);
        const __th_3 = xaBeA64EmitAddrAdd(0n, opBase, opOff, locMap, vmap, fr, dataMap, __th_2);
        return xaBeA64EmitLoadOff(sym("x"), 1n, 29n, tmp0, 17n, __th_3);
      })()
      : (() => {
        const __th_1 = tail(lcallR);
        const __th_2 = xaBeA64EmitAddrAdd(0n, opBase, opOff, locMap, vmap, fr, dataMap, __th_1);
        return xaBeA64LoadOpGpr(opVal, 1n, locMap, vmap, fr, null, dataMap, __th_2);
      })()
  );
  const __th_1 = st1;
  const __th_2 = xaBeA64Emit([sym("str-x"), 1n, 0n, 0n], __th_1);
  const __th_3 = xaBeA64Emit([sym("tst-bm"), 1n, 0n, 2n], __th_2);
  const __th_4 = xaBeA64Emit([sym("bcond"), "eq", lskip], __th_3);
  const __th_5 = xaBeA64Emit([sym("cmp-i"), 1n, 7n], __th_4);
  const __th_6 = xaBeA64Emit([sym("bcond"), "eq", lskip], __th_5);
  const __th_7 = xaBeA64Emit([sym("ldr-x"), 16n, 28n, 16n], __th_6);
  const __th_8 = xaBeA64Emit([sym("sub-r"), 16n, 0n, 16n], __th_7);
  const __th_9 = xaBeA64Emit([sym("ldr-x"), 17n, 28n, 32n], __th_8);
  const __th_10 = xaBeA64Emit([sym("cmp-r"), 16n, 17n], __th_9);
  const __th_11 = xaBeA64Emit([sym("bcond"), "cs", lcall], __th_10);
  const __th_12 = xaBeA64EmitLoadOff(sym("x"), 16n, 28n, 65496n, 17n, __th_11);
  const __th_13 = xaBeA64Emit([sym("cbnz"), 16n, lcall], __th_12);
  const __th_14 = xaBeA64Emit([sym("lbl"), lskip], __th_13);
  const __th_15 = xaBeA64EmitCold([sym("lbl"), lcall], __th_14);
  const __th_16 = xaBeA64EmitCold([sym("bl"), "rt_rem_slot"], __th_15);
  return xaBeA64EmitCold([sym("b"), lskip], __th_16);
}

/** Index the RA cold-safepoint save plan by linear instruction position. */
export function xaBeA64SavePlanMap(plan: unknown, m: unknown): unknown {
  if ((plan === null)) {
    return m;
  } else {
    return xaBeA64SavePlanMap(tail(plan), mapPut(m, head(head(plan)), tail(head(plan))));
  }
}

/** Look up RA cold-safepoint save entries `((reg save-loc rk) ...)` for linear position `ipos`, or nil. */
export function xaBeA64CspSaves(ctx: unknown, ipos: unknown): unknown {
  if ((al_len(ctx) > 10n)) {
    return ((al_at(ctx, 10n)).get(ipos) ?? null);
  } else {
    return null;
  }
}

/** Find the highest raw save slot index across one cold-safepoint position's save entries, at least `mx`. */
export function xaBeA64PairsMaxRaw(pairs: unknown, mx: unknown): unknown {
  if ((pairs === null)) {
    return mx;
  } else if (al_truthy(xaAirRaRawSlotP(nth(1n, head(pairs))))) {
    return xaBeA64PairsMaxRaw(tail(pairs), xaBeA64Max2(mx, nth(1n, nth(1n, head(pairs)))));
  } else {
    return xaBeA64PairsMaxRaw(tail(pairs), mx);
  }
}

/** Find the highest raw save slot index in a cold-safepoint save plan, at least `mx`. */
export function xaBeA64PlanMaxRaw(plan: unknown, mx: unknown): unknown {
  if ((plan === null)) {
    return mx;
  } else {
    return xaBeA64PlanMaxRaw(tail(plan), xaBeA64PairsMaxRaw(tail(head(plan)), mx));
  }
}

/** Emit cold-path stores saving every caller-saved register live across a cold safepoint into its save slot. */
export function xaBeA64EmitCspSavesColdOnto(saves: unknown, fr: unknown, coldAcc: unknown): unknown {
  if ((saves === null)) {
    return coldAcc;
  } else {
    const sv = head(saves);
    const rx = xaBeA64ResolveLoc(nth(0n, sv), fr);
    const sx = xaBeA64ResolveLoc(nth(1n, sv), fr);
    const wk = (al_eq(head(rx), sym("fpr")) ? sym("d") : sym("x"));
    return xaBeA64EmitCspSavesColdOnto(tail(saves), fr, xaBeA64EmitStoreOffOnto(wk, tail(rx), 29n, tail(sx), 17n, coldAcc));
  }
}

/** Emit cold-path reloads restoring every caller-saved register after a cold-safepoint slow call. */
export function xaBeA64EmitCspReloadsColdOnto(saves: unknown, fr: unknown, coldAcc: unknown): unknown {
  if ((saves === null)) {
    return coldAcc;
  } else {
    const sv = head(saves);
    const rx = xaBeA64ResolveLoc(nth(0n, sv), fr);
    const sx = xaBeA64ResolveLoc(nth(1n, sv), fr);
    const wk = (al_eq(head(rx), sym("fpr")) ? sym("d") : sym("x"));
    return xaBeA64EmitCspReloadsColdOnto(tail(saves), fr, xaBeA64EmitLoadOffOnto(wk, tail(rx), 29n, tail(sx), 17n, coldAcc));
  }
}

/** Reset every counted GC save slot in `saves` to tagged nil (7) on the cold path so no stale root outlives the call. */
export function xaBeA64EmitCspScrubGcColdOnto(saves: unknown, fr: unknown, nilLoaded: unknown, coldAcc: unknown): unknown {
  if ((saves === null)) {
    return coldAcc;
  } else {
    const sv = head(saves);
    const sl = nth(1n, sv);
    if ((!al_truthy(xaAirRaGcSlotP(sl)))) {
      return xaBeA64EmitCspScrubGcColdOnto(tail(saves), fr, nilLoaded, coldAcc);
    } else {
      const off = tail(xaBeA64ResolveLoc(sl, fr));
      const c0 = (al_truthy(nilLoaded) ? coldAcc : cons([sym("movz"), 16n, 7n, 0n], coldAcc));
      const c1 = xaBeA64EmitStoreOffOnto(sym("x"), 16n, 29n, off, 17n, c0);
      const keepNil = (al_bool((off >= -16777215n)) && al_bool((off <= 16777215n)));
      return xaBeA64EmitCspScrubGcColdOnto(tail(saves), fr, keepNil, c1);
    }
  }
}

/** Emit cold-path saves for a cold safepoint onto codegen state. */
export function xaBeA64EmitCspSavesCold(saves: unknown, fr: unknown, st: unknown): unknown {
  if ((saves === null)) {
    return st;
  } else {
    return [nth(0n, st), xaBeA64EmitCspSavesColdOnto(saves, fr, nth(1n, st)), nth(2n, st)];
  }
}

/** Emit cold-path reloads followed by GC-save-slot nil scrubbing onto codegen state. */
export function xaBeA64EmitCspRestoresCold(saves: unknown, fr: unknown, st: unknown): unknown {
  if ((saves === null)) {
    return st;
  } else {
    const c1 = xaBeA64EmitCspReloadsColdOnto(saves, fr, nth(1n, st));
    const c2 = xaBeA64EmitCspScrubGcColdOnto(saves, fr, null, c1);
    return [nth(0n, st), c2, nth(2n, st)];
  }
}

/**
 * Emit fast bump-pointer allocation (`x27`/`x26`) for constant 8B-aligned sizes, supporting batched
 * nursery checks (`alloc-batch-total` / `alloc-batch-member`) and cold-safepoint `rt_alloc` fallback.
 */
export function xaBeA64EmitAllocConstFast(dstXloc: unknown, n: unknown, ntot: unknown, hdr: unknown, batchMemberP: unknown, saves: unknown, fr: unknown, st: unknown): unknown {
  const dg = xaBeA64OpGprId(dstXloc);
  const rDst = ((dg >= 0n) ? dg : 17n);
  if (al_truthy(batchMemberP)) {
    const __th_1 = st;
    const __th_2 = xaBeA64Emit([sym("mov-rr"), rDst, 27n], __th_1);
    const __th_3 = xaBeA64EmitAddOff(27n, 27n, n, 16n, __th_2);
    const __th_4 = xaBeA64EmitImm64(16n, hdr, __th_3);
    const __th_5 = xaBeA64Emit([sym("str-x"), 16n, rDst, 0n], __th_4);
    return xaBeA64StoreGpr(dstXloc, rDst, __th_5);
  } else {
    const lslowR = xaBeA64NewLbl(".Lalslow_", st);
    const lslow = head(lslowR);
    const ldoneR = xaBeA64NewLbl(".Laldon_", tail(lslowR));
    const ldone = head(ldoneR);
    const st1a = (() => {
      const __th_1 = tail(ldoneR);
      const __th_2 = xaBeA64EmitAddOff(16n, 27n, ntot, 17n, __th_1);
      const __th_3 = xaBeA64Emit([sym("cmp-r"), 16n, 26n], __th_2);
      const __th_4 = xaBeA64Emit([sym("bcond"), "hi", lslow], __th_3);
      return xaBeA64Emit([sym("mov-rr"), rDst, 27n], __th_4);
    })();
    const st1 = (
      (ntot === n)
        ? xaBeA64Emit([sym("mov-rr"), 27n, 16n], st1a)
        : xaBeA64EmitAddOff(27n, 27n, n, 16n, st1a)
    );
    const st2 = (() => {
      const __th_1 = st1;
      const __th_2 = xaBeA64EmitCold([sym("lbl"), lslow], __th_1);
      return xaBeA64EmitCspSavesCold(saves, fr, __th_2);
    })();
    const st2b = [nth(0n, st2), xaBeA64EmitImm64Onto(0n, ntot, nth(1n, st2)), nth(2n, st2)];
    const st2c = xaBeA64EmitCold([sym("bl"), "rt_alloc"], st2b);
    const st3 = (
      (ntot > n)
        ? (() => {
          const c3 = xaBeA64EmitAddOffOnto(27n, 0n, n, 17n, nth(1n, st2c));
          return [nth(0n, st2c), c3, nth(2n, st2c)];
        })()
        : st2c
    );
    if ((dg >= 0n)) {
      const st4 = ((dg === 0n) ? st3 : xaBeA64EmitCold([sym("mov-rr"), dg, 0n], st3));
      const st5 = (() => {
        const __th_1 = st4;
        const __th_2 = xaBeA64EmitCspRestoresCold(saves, fr, __th_1);
        const __th_3 = xaBeA64EmitCold([sym("b"), ldone], __th_2);
        const __th_4 = xaBeA64Emit([sym("lbl"), ldone], __th_3);
        const __th_5 = xaBeA64EmitImm64(16n, hdr, __th_4);
        return xaBeA64Emit([sym("str-x"), 16n, dg, 0n], __th_5);
      })();
      return st5;
    } else {
      const cHdr = (() => {
        const __th_1 = nth(1n, st3);
        const __th_2 = xaBeA64EmitImm64Onto(16n, hdr, __th_1);
        return cons([sym("str-x"), 16n, 0n, 0n], __th_2);
      })();
      const cSt = ((dstXloc === null) ? cHdr : (al_eq(head(dstXloc), sym("mem")) ? xaBeA64EmitStoreOffOnto(sym("x"), 0n, 29n, tail(dstXloc), 17n, cHdr) : (al_eq(head(dstXloc), sym("fpr")) ? cons([sym("fmov-dx"), tail(dstXloc), 0n], cHdr) : cHdr)));
      const st4 = (() => {
        const __th_1 = [nth(0n, st3), cSt, nth(2n, st3)];
        const __th_2 = xaBeA64EmitCspRestoresCold(saves, fr, __th_1);
        return xaBeA64EmitCold([sym("b"), ldone], __th_2);
      })();
      const __th_1 = st4;
      const __th_2 = xaBeA64EmitImm64(16n, hdr, __th_1);
      const __th_3 = xaBeA64Emit([sym("str-x"), 16n, 17n, 0n], __th_2);
      const __th_4 = xaBeA64StoreGpr(dstXloc, 17n, __th_3);
      return xaBeA64Emit([sym("lbl"), ldone], __th_4);
    }
  }
}

/**
 * Lower `l.alloc` and `l.alloc.fill`: const bump fast path or dynamic bounds/alignment check,
 * cold `rt_alloc` slow path (with cold-safepoint saves/restores for `l.alloc`), fill loop, and write barrier.
 */
export function xaBeA64EmitAlloc(dstXloc: unknown, args: unknown, attrs: unknown, fillP: unknown, valtbl: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, saves: unknown, st: unknown): unknown {
  const opSz = nth(0n, args);
  const opHdr = nth(1n, args);
  const szImmP = (al_eq(xaAirVOpTag(opSz), sym("imm-i")) ? xaBeA64I32Fits(xaAirVOpArg1(opSz)) : null);
  const immRawSz = (al_truthy(szImmP) ? xaAirVOpArg1(opSz) : 0n);
  const immOob = (al_truthy(szImmP) ? (al_bool((immRawSz < 0n)) || al_bool((immRawSz > 536870912n))) : null);
  const immEffSz = (
    (al_truthy(szImmP) && (!al_truthy(immOob)))
      ? (() => {
        const a = xaBeA64AlignUp(immRawSz, 8n);
        if ((a < 8n)) {
          return 8n;
        } else {
          return a;
        }
      })()
      : 0n
  );
  const constFastP = ((!al_truthy(fillP)) ? xaBeA64AllocConstFastP(args) : null);
  if (al_truthy(constFastP)) {
    return xaBeA64EmitAllocConst(dstXloc, attrs, fr, saves, st, opHdr, immEffSz);
  } else {
    return xaBeA64EmitAllocDyn(dstXloc, args, fillP, valtbl, locMap, vmap, fr, dataMap, saves, st, opSz, opHdr, szImmP, immOob, immEffSz);
  }
}

/** Lower an `l.alloc` whose constant size takes the bump fast path, honoring `alloc-batch-total` batching hints. */
// local
function xaBeA64EmitAllocConst(dstXloc: unknown, attrs: unknown, fr: unknown, saves: unknown, st: unknown, opHdr: unknown, immEffSz: unknown): unknown {
  const batchMemberP = xaBeA64AttrFlagP(attrs, "alloc-batch-member");
  const btH = xaAirVGetAttr(attrs, "alloc-batch-total");
  const ntot = (
    ((!(btH === null)) && numberp(tail(btH)) && (tail(btH) >= immEffSz) && (tail(btH) <= 32768n))
      ? tail(btH)
      : immEffSz
  );
  return xaBeA64EmitAllocConstFast(dstXloc, immEffSz, ntot, xaAirVOpArg1(opHdr), batchMemberP, saves, fr, st);
}

/**
 * Lower a dynamic or `l.alloc.fill` allocation: bounds/alignment check, cold `rt_alloc` slow path with cold-safepoint
 * saves/restores, then the fill loop (via `xa-be-a64-emit-alloc-fill-loop`) or the plain result store.
 */
// local
function xaBeA64EmitAllocDyn(dstXloc: unknown, args: unknown, fillP: unknown, valtbl: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, saves: unknown, st: unknown, opSz: unknown, opHdr: unknown, szImmP: unknown, immOob: unknown, immEffSz: unknown): unknown {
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
  const lslowR = xaBeA64NewLbl(".Lalslow_", st);
  const lslow = head(lslowR);
  const ldoneR = xaBeA64NewLbl(".Laldon_", tail(lslowR));
  const ldone = head(ldoneR);
  const tmp0 = xaBeA64FrTmp0(fr);
  const tmp1 = xaBeA64FrTmp1(fr);
  const tmp2 = xaBeA64FrTmp2(fr);
  const tmp3 = xaBeA64FrTmp3(fr);
  const fillStageOff = xaBeA64StageSlotOff(fr, 0n);
  const fillSlot = (al_truthy(valFillP) ? fillStageOff : tmp2);
  const st1 = (() => {
    const __th_1 = tail(ldoneR);
    const __th_2 = xaBeA64LoadOpGpr(opSz, 16n, locMap, vmap, fr, null, dataMap, __th_1);
    const __th_3 = xaBeA64EmitStoreOff(sym("x"), 16n, 29n, tmp0, 17n, __th_2);
    const __th_4 = xaBeA64LoadOpGpr(opHdr, 16n, locMap, vmap, fr, null, dataMap, __th_3);
    return xaBeA64EmitStoreOff(sym("x"), 16n, 29n, tmp1, 17n, __th_4);
  })();
  const st2a = (
    al_truthy(fillP)
      ? (() => {
        const __th_1 = st1;
        const __th_2 = xaBeA64LoadOpGpr(opFill, 16n, locMap, vmap, fr, valFillP, dataMap, __th_1);
        return xaBeA64EmitStoreOff(sym("x"), 16n, 29n, fillSlot, 17n, __th_2);
      })()
      : st1
  );
  const st2 = (() => {
    const __th_1 = st2a;
    const __th_2 = xaBeA64EmitLoadOff(sym("x"), 0n, 29n, tmp0, 17n, __th_1);
    return xaBeA64EmitLoadOff(sym("x"), 1n, 29n, tmp1, 17n, __th_2);
  })();
  const st3 = (al_truthy(immOob) ? xaBeA64Emit([sym("b"), lslow], st2) : (al_truthy(szImmP) ? (() => {
    const __th_1 = st2;
    const __th_2 = xaBeA64EmitImm64(16n, immEffSz, __th_1);
    const __th_3 = xaBeA64EmitStoreOff(sym("x"), 16n, 29n, tmp0, 17n, __th_2);
    return xaBeA64EmitAddOff(16n, 27n, immEffSz, 17n, __th_3);
  })() : (() => {
    const lnzR = xaBeA64NewLbl(".Laln0_", st2);
    const lnz = head(lnzR);
    const __th_1 = tail(lnzR);
    const __th_2 = xaBeA64EmitImm64(16n, 536870912n, __th_1);
    const __th_3 = xaBeA64Emit([sym("cmp-r"), 0n, 16n], __th_2);
    const __th_4 = xaBeA64Emit([sym("bcond"), "hi", lslow], __th_3);
    const __th_5 = xaBeA64Emit([sym("cmp-i"), 0n, 0n], __th_4);
    const __th_6 = xaBeA64Emit([sym("bcond"), "gt", lnz], __th_5);
    const __th_7 = xaBeA64Emit([sym("movz"), 0n, 8n, 0n], __th_6);
    const __th_8 = xaBeA64Emit([sym("lbl"), lnz], __th_7);
    const __th_9 = xaBeA64Emit([sym("add-i"), 0n, 0n, 7n], __th_8);
    const __th_10 = xaBeA64EmitBitm(sym("and-bm"), sym("and-r"), 0n, 0n, -8n, 16n, __th_9);
    const __th_11 = xaBeA64EmitStoreOff(sym("x"), 0n, 29n, tmp0, 17n, __th_10);
    return xaBeA64Emit([sym("add-r"), 16n, 27n, 0n], __th_11);
  })()));
  const st4 = (
    al_truthy(immOob)
      ? st3
      : (() => {
        const __th_1 = st3;
        const __th_2 = xaBeA64Emit([sym("cmp-r"), 16n, 26n], __th_1);
        const __th_3 = xaBeA64Emit([sym("bcond"), "hi", lslow], __th_2);
        const __th_4 = xaBeA64Emit([sym("mov-rr"), 0n, 27n], __th_3);
        const __th_5 = xaBeA64Emit([sym("mov-rr"), 27n, 16n], __th_4);
        return xaBeA64Emit([sym("str-x"), 1n, 0n, 0n], __th_5);
      })()
  );
  const st5a = (() => {
    const __th_1 = st4;
    const __th_2 = xaBeA64EmitCold([sym("lbl"), lslow], __th_1);
    return xaBeA64EmitCspSavesCold(saves, fr, __th_2);
  })();
  const st5b = (() => {
    const __th_1 = [nth(0n, st5a), xaBeA64EmitLoadOffOnto(sym("x"), 0n, 29n, tmp0, 17n, nth(1n, st5a)), nth(2n, st5a)];
    const __th_2 = xaBeA64EmitCold([sym("bl"), "rt_alloc"], __th_1);
    return xaBeA64EmitCspRestoresCold(saves, fr, __th_2);
  })();
  const cBody2 = (() => {
    const l1 = xaBeA64EmitLoadOffOnto(sym("x"), 1n, 29n, tmp1, 17n, nth(1n, st5b));
    const l2 = cons([sym("str-x"), 1n, 0n, 0n], l1);
    const l3 = cons([sym("b"), ldone], l2);
    return l3;
  })();
  const st5 = [nth(0n, st5b), cBody2, nth(2n, st5b)];
  const st6 = xaBeA64Emit([sym("lbl"), ldone], st5);
  if ((!al_truthy(fillP))) {
    return xaBeA64StoreGpr(dstXloc, 0n, st6);
  } else {
    return xaBeA64EmitAllocFillLoop(dstXloc, opHdr, valFillP, tmp0, tmp1, tmp2, tmp3, fillStageOff, fillSlot, st6);
  }
}

/**
 * Emit the `l.alloc.fill` loop that stores the fill value into every payload word, plus the write-barrier pass
 * for heap-valued fills, then store the result.
 */
// local
function xaBeA64EmitAllocFillLoop(dstXloc: unknown, opHdr: unknown, valFillP: unknown, tmp0: unknown, tmp1: unknown, tmp2: unknown, tmp3: unknown, fillStageOff: unknown, fillSlot: unknown, st6: unknown): unknown {
  const lloopR = xaBeA64NewLbl(".Lalfill_", st6);
  const lloop = head(lloopR);
  const lfendR = xaBeA64NewLbl(".Lalfdn_", tail(lloopR));
  const lfend = head(lfendR);
  const st7 = (() => {
    const __th_1 = tail(lfendR);
    const __th_2 = xaBeA64EmitLoadOff(sym("x"), 1n, 29n, tmp0, 17n, __th_1);
    const __th_3 = xaBeA64EmitLoadOff(sym("x"), 2n, 29n, fillSlot, 17n, __th_2);
    const __th_4 = xaBeA64Emit([sym("add-i"), 3n, 0n, 8n], __th_3);
    const __th_5 = xaBeA64Emit([sym("add-r"), 4n, 0n, 1n], __th_4);
    const __th_6 = xaBeA64Emit([sym("lbl"), lloop], __th_5);
    const __th_7 = xaBeA64Emit([sym("cmp-r"), 3n, 4n], __th_6);
    const __th_8 = xaBeA64Emit([sym("bcond"), "cs", lfend], __th_7);
    const __th_9 = xaBeA64Emit([sym("str-x"), 2n, 3n, 0n], __th_8);
    const __th_10 = xaBeA64Emit([sym("add-i"), 3n, 3n, 8n], __th_9);
    const __th_11 = xaBeA64Emit([sym("b"), lloop], __th_10);
    return xaBeA64Emit([sym("lbl"), lfend], __th_11);
  })();
  if (((!al_truthy(valFillP)) ||
    (al_eq(xaAirVOpTag(opHdr), sym("imm-i")) &&
      (!(al_truthy(xaAirVHdrKindHasValP(al_mod(xaAirVOpArg1(opHdr), 256n)))))))) {
    return xaBeA64StoreGpr(dstXloc, 0n, st7);
  } else {
    const lwbR = xaBeA64NewLbl(".Lalwb_", st7);
    const lwb = head(lwbR);
    const lwbnR = xaBeA64NewLbl(".Lalwbn_", tail(lwbR));
    const lwbn = head(lwbnR);
    const lwbdnR = xaBeA64NewLbl(".Lalwbdn_", tail(lwbnR));
    const lwbdn = head(lwbdnR);
    const lskipR = xaBeA64NewLbl(".Lalwbsk_", tail(lwbdnR));
    const lskip = head(lskipR);
    const wbStart = (
      (al_eq(xaAirVOpTag(opHdr), sym("imm-i")) && (al_mod(xaAirVOpArg1(opHdr), 256n) === 104n))
        ? 16n
        : 8n
    );
    const st8 = (() => {
      const __th_1 = tail(lskipR);
      const __th_2 = xaBeA64Emit([sym("tst-bm"), 2n, 0n, 2n], __th_1);
      const __th_3 = xaBeA64Emit([sym("bcond"), "eq", lskip], __th_2);
      const __th_4 = xaBeA64Emit([sym("cmp-i"), 2n, 7n], __th_3);
      const __th_5 = xaBeA64Emit([sym("bcond"), "eq", lskip], __th_4);
      const __th_6 = xaBeA64Emit([sym("ldr-x"), 5n, 28n, 16n], __th_5);
      const __th_7 = xaBeA64Emit([sym("sub-r"), 16n, 0n, 5n], __th_6);
      const __th_8 = xaBeA64Emit([sym("ldr-x"), 5n, 28n, 32n], __th_7);
      const __th_9 = xaBeA64Emit([sym("cmp-r"), 16n, 5n], __th_8);
      const __th_10 = xaBeA64Emit([sym("bcond"), "cs", lwb], __th_9);
      const __th_11 = xaBeA64EmitLoadOff(sym("x"), 16n, 28n, 65496n, 17n, __th_10);
      const __th_12 = xaBeA64Emit([sym("cbnz"), 16n, lwb], __th_11);
      const __th_13 = xaBeA64Emit([sym("b"), lskip], __th_12);
      const __th_14 = xaBeA64Emit([sym("lbl"), lwb], __th_13);
      const __th_15 = xaBeA64EmitStoreOff(sym("x"), 0n, 29n, tmp1, 17n, __th_14);
      const __th_16 = xaBeA64Emit([sym("add-i"), 3n, 0n, wbStart], __th_15);
      const __th_17 = xaBeA64EmitStoreOff(sym("x"), 3n, 29n, tmp2, 17n, __th_16);
      const __th_18 = xaBeA64EmitStoreOff(sym("x"), 4n, 29n, tmp3, 17n, __th_17);
      const __th_19 = xaBeA64Emit([sym("lbl"), lwbn], __th_18);
      const __th_20 = xaBeA64EmitLoadOff(sym("x"), 3n, 29n, tmp2, 17n, __th_19);
      const __th_21 = xaBeA64EmitLoadOff(sym("x"), 4n, 29n, tmp3, 17n, __th_20);
      const __th_22 = xaBeA64Emit([sym("cmp-r"), 3n, 4n], __th_21);
      const __th_23 = xaBeA64Emit([sym("bcond"), "cs", lwbdn], __th_22);
      const __th_24 = xaBeA64Emit([sym("mov-rr"), 0n, 3n], __th_23);
      const __th_25 = xaBeA64EmitLoadOff(sym("x"), 1n, 29n, fillStageOff, 17n, __th_24);
      const __th_26 = xaBeA64Emit([sym("bl"), "rt_rem_slot"], __th_25);
      const __th_27 = xaBeA64EmitLoadOff(sym("x"), 3n, 29n, tmp2, 17n, __th_26);
      const __th_28 = xaBeA64Emit([sym("add-i"), 3n, 3n, 8n], __th_27);
      const __th_29 = xaBeA64EmitStoreOff(sym("x"), 3n, 29n, tmp2, 17n, __th_28);
      const __th_30 = xaBeA64Emit([sym("b"), lwbn], __th_29);
      const __th_31 = xaBeA64Emit([sym("lbl"), lwbdn], __th_30);
      const __th_32 = xaBeA64EmitLoadOff(sym("x"), 0n, 29n, tmp1, 17n, __th_31);
      const __th_33 = xaBeA64Emit([sym("lbl"), lskip], __th_32);
      const __th_34 = xaBeA64Emit([sym("movz"), 16n, 7n, 0n], __th_33);
      return xaBeA64EmitStoreOff(sym("x"), 16n, 29n, fillStageOff, 17n, __th_34);
    })();
    return xaBeA64StoreGpr(dstXloc, 0n, st8);
  }
}

/** Initialize captured environment slots of a newly allocated closure via `rt_rem_slot` write barriers. */
export function xaBeA64EmitFillCloEnv(envs: unknown, idx: unknown, fr: unknown, st: unknown): unknown {
  if ((envs === null)) {
    return st;
  } else {
    const cloOff = xaBeA64StageSlotOff(fr, 0n);
    const envOff = xaBeA64StageSlotOff(fr, al_wrap((idx + 1n)));
    const slotOff = al_wrap((36n + al_wrap((8n * idx))));
    return xaBeA64EmitFillCloEnv(tail(envs), al_wrap((idx + 1n)), fr, (() => {
      const __th_1 = st;
      const __th_2 = xaBeA64EmitLoadOff(sym("x"), 0n, 29n, cloOff, 17n, __th_1);
      const __th_3 = xaBeA64EmitAddOff(0n, 0n, slotOff, 17n, __th_2);
      const __th_4 = xaBeA64EmitLoadOff(sym("x"), 1n, 29n, envOff, 17n, __th_3);
      return xaBeA64Emit([sym("bl"), "rt_rem_slot"], __th_4);
    })());
  }
}

/** Store operands sequentially into GC-rooted staging slots across a safepoint. */
export function xaBeA64StageArgsLoop(args: unknown, idx: unknown, baseSlot: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  if ((args === null)) {
    return st;
  } else {
    const off = xaBeA64GcSlotOff(al_wrap((baseSlot + idx)));
    return xaBeA64StageArgsLoop(tail(args), al_wrap((idx + 1n)), baseSlot, locMap, vmap, fr, dataMap, xaBeA64MoveOpToXloc(cons(sym("mem"), off), head(args), locMap, vmap, fr, null, dataMap, st));
  }
}

/** Stage variadic/closure arguments in reverse GC-slot order so `[argv_ptr + 8*j]` ascends with `j`. */
export function xaBeA64StageArgvLoop(args: unknown, j: unknown, argc: unknown, fr: unknown, locMap: unknown, vmap: unknown, dataMap: unknown, st: unknown): unknown {
  if ((args === null)) {
    return st;
  } else {
    const off = xaBeA64GcSlotOff(al_wrap((xaBeA64FrStageStart(fr) + al_wrap((al_wrap((argc - 1n)) - j)))));
    return xaBeA64StageArgvLoop(tail(args), al_wrap((j + 1n)), argc, fr, locMap, vmap, dataMap, xaBeA64MoveOpToXloc(cons(sym("mem"), off), head(args), locMap, vmap, fr, null, dataMap, st));
  }
}

/** Tail-recursively overwrite staged GC slots with tagged nil (`x16 = 7`), pairing adjacent slots into `stp-off` when in range. */
export function xaBeA64ScrubStageSlotsLoop(idx: unknown, cnt: unknown, fr: unknown, st: unknown): unknown {
  if ((idx >= cnt)) {
    return st;
  } else {
    const off = xaBeA64StageSlotOff(fr, idx);
    if (((al_wrap((idx + 1n)) < cnt) &&
      (al_wrap((off - 8n)) >= -512n) &&
      (al_wrap((off - 8n)) <= 504n) &&
      (al_mod(off, 8n) === 0n))) {
      return xaBeA64ScrubStageSlotsLoop(al_wrap((idx + 2n)), cnt, fr, xaBeA64Emit([sym("stp-off"), 16n, 16n, 29n, al_div(al_wrap((off - 8n)), 8n)], st));
    } else {
      return xaBeA64ScrubStageSlotsLoop(al_wrap((idx + 1n)), cnt, fr, xaBeA64EmitStoreOff(sym("x"), 16n, 29n, off, 17n, st));
    }
  }
}

/** Scrub used GC staging slots back to tagged nil after a call so dead pointers are not retained. */
export function xaBeA64ScrubStageSlots(cnt: unknown, fr: unknown, st: unknown): unknown {
  if ((cnt <= 0n)) {
    return st;
  } else {
    const st1 = xaBeA64Emit([sym("movz"), 16n, 7n, 0n], st);
    return xaBeA64ScrubStageSlotsLoop(0n, cnt, fr, st1);
  }
}

/**
 * Lower `h.clo.new`: load static tag-4 closure pointer when 0 captures, else stage captures,
 * call `rt_alloc_clo`, populate env slots with write barriers, and scrub staging slots.
 */
export function xaBeA64EmitCloNew(dstXloc: unknown, args: unknown, fnLblMap: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const fname = xaAirVCalleeName(args);
  const envs = tail(args);
  const nenv = xaListLen(envs);
  if ((nenv === 0n)) {
    const clbl = xaBeA64CloLbl(fname, fnLblMap);
    if ((clbl === null)) {
      throw new Error(("Unknown builtin closure: " + fname));
    } else {
      const rD = ((xaBeA64OpGprId(dstXloc) >= 0n) ? xaBeA64OpGprId(dstXloc) : 16n);
      const __th_1 = st;
      const __th_2 = xaBeA64Emit([sym("adr-lbl-add"), rD, clbl, 4n], __th_1);
      return xaBeA64StoreGpr(dstXloc, rD, __th_2);
    }
  } else {
    const flbl = xaBeA64FnLbl(fname, fnLblMap);
    const fh = ((fnLblMap === null) ? null : (fnLblMap.get(fname) ?? null));
    const arity = ((fh === null) ? 0n : nth(2n, fh));
    const cloOff = xaBeA64StageSlotOff(fr, 0n);
    const st1 = xaBeA64StageArgsLoop(envs, 1n, xaBeA64FrStageStart(fr), locMap, vmap, fr, dataMap, st);
    const __th_1 = (() => {
      const __th_1 = st1;
      const __th_2 = xaBeA64Emit([sym("adr-lbl"), 0n, flbl], __th_1);
      const __th_3 = xaBeA64EmitImm64(1n, arity, __th_2);
      const __th_4 = xaBeA64EmitImm64(2n, nenv, __th_3);
      const __th_5 = xaBeA64Emit([sym("movz"), 3n, 7n, 0n], __th_4);
      const __th_6 = xaBeA64Emit([sym("bl"), "rt_alloc_clo"], __th_5);
      return xaBeA64EmitStoreOff(sym("x"), 0n, 29n, cloOff, 17n, __th_6);
    })();
    const __th_2 = xaBeA64EmitFillCloEnv(envs, 0n, fr, __th_1);
    const __th_3 = xaBeA64LoadGpr(cons(sym("mem"), cloOff), 0n, __th_2);
    const __th_4 = xaBeA64ScrubStageSlots(al_wrap((1n + nenv)), fr, __th_3);
    return xaBeA64StoreGpr(dstXloc, 0n, __th_4);
  }
}

/** Direct fixed-arg call setup (a0..a7 -> x0..x7, d0..d7, overflow -> [x28 + 512..]) */
export function xaBeA64SplitCallArgs(args: unknown, gidx: unknown, fidx: unknown, eidx: unknown, vmap: unknown, valtbl: unknown, locMap: unknown, regPairs: unknown, immRegs: unknown, extras: unknown): unknown {
  if ((args === null)) {
    if ((eidx > 1024n)) {
      throw new Error(("A64 call extra-args overflow: max 1024 qwords, got " + al_str(eidx)));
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
    const targs = ["x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"];
    const tfp = ["d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7"];
    if (al_truthy(fpOrSimd)) {
      if (al_truthy(xaAirIntFpArgRegP(null, fidx))) {
        const dstReg = nth(fidx, tfp);
        if (al_eq(tag, sym("var"))) {
          const loc0 = xaBeA64RaLoc(locMap, xaAirRaVmapGet(vmap, xaAirVOpArg1(op)));
          const loc = (
            (al_truthy(simdP) && al_truthy(xaAirRaRawSlotP(loc0)))
              ? [sym("simd-slot"), nth(1n, loc0)]
              : loc0
          );
          return xaBeA64SplitCallArgs(tail(args), gidx, al_wrap((fidx + 1n)), eidx, vmap, valtbl, locMap, cons(cons(dstReg, loc), regPairs), immRegs, extras);
        } else {
          return xaBeA64SplitCallArgs(tail(args), gidx, al_wrap((fidx + 1n)), eidx, vmap, valtbl, locMap, regPairs, cons(cons(dstReg, op), immRegs), extras);
        }
      } else if ((!(al_truthy(xaBeA64ExtraArgSlotOkP(eidx, rk))))) {
        throw new Error(("A64 call extra-args overflow at slot " + al_str(eidx)));
      } else {
        return xaBeA64SplitCallArgs(tail(args), gidx, al_wrap((fidx + 1n)), al_wrap((eidx + (al_truthy(simdP) ? 2n : 1n))), vmap, valtbl, locMap, regPairs, immRegs, cons([eidx, rk, op], extras));
      }
    } else if ((gidx < 8n)) {
      const dstReg = nth(gidx, targs);
      if (al_eq(tag, sym("var"))) {
        const loc = xaBeA64RaLoc(locMap, xaAirRaVmapGet(vmap, xaAirVOpArg1(op)));
        return xaBeA64SplitCallArgs(tail(args), al_wrap((gidx + 1n)), fidx, eidx, vmap, valtbl, locMap, cons(cons(dstReg, loc), regPairs), immRegs, extras);
      } else {
        return xaBeA64SplitCallArgs(tail(args), al_wrap((gidx + 1n)), fidx, eidx, vmap, valtbl, locMap, regPairs, cons(cons(dstReg, op), immRegs), extras);
      }
    } else {
      if ((!(al_truthy(xaBeA64ExtraArgSlotOkP(eidx, sym("gpr")))))) {
        throw new Error(("A64 call extra-args overflow at slot " + al_str(eidx)));
      } else {
        return xaBeA64SplitCallArgs(tail(args), al_wrap((gidx + 1n)), fidx, al_wrap((eidx + 1n)), vmap, valtbl, locMap, regPairs, immRegs, cons([eidx, sym("gpr"), op], extras));
      }
    }
  }
}

/** Store each overflow call argument (>8 GPR / >8 FPR) directly into `[x28 + 512 + 8*eidx]` via `xzr`, live regs, or `x16`. */
export function xaBeA64StoreExtraCallArgsLoop(extras: unknown, lastC: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  if ((extras === null)) {
    return st;
  } else {
    const it = head(extras);
    const eidx = nth(0n, it);
    const rk = nth(1n, it);
    const _chk = (
      al_truthy(xaBeA64ExtraArgSlotOkP(eidx, rk))
        ? null
        : (() => { throw new Error(("A64 call extra-args overflow at slot " + al_str(eidx))); })()
    );
    const op = nth(2n, it);
    const off = al_wrap((512n + al_wrap((8n * eidx))));
    const tag = xaAirVOpTag(op);
    if ((al_eq(rk, sym("simd")) || al_eq(rk, sym("fp")))) {
      const wk = (al_eq(rk, sym("simd")) ? sym("q") : sym("d"));
      const xl = (al_eq(tag, sym("var")) ? xaBeA64VregLoc(xaAirVOpArg1(op), locMap, vmap, fr) : null);
      const fid = ((pairp(xl) && al_eq(head(xl), sym("fpr"))) ? tail(xl) : -1n);
      const st1 = (
        (fid >= 0n)
          ? xaBeA64EmitStoreOff(wk, fid, 28n, off, 17n, st)
          : (() => {
            const __th_1 = st;
            const __th_2 = xaBeA64LoadOpFpr(op, 30n, locMap, vmap, fr, dataMap, __th_1);
            return xaBeA64EmitStoreOff(wk, 30n, 28n, off, 17n, __th_2);
          })()
      );
      return xaBeA64StoreExtraCallArgsLoop(tail(extras), ((fid >= 0n) ? lastC : null), locMap, vmap, fr, dataMap, st1);
    } else if ((al_eq(tag, sym("imm-i")) && al_equal(xaAirVOpArg1(op), 0n))) {
      return xaBeA64StoreExtraCallArgsLoop(tail(extras), lastC, locMap, vmap, fr, dataMap, xaBeA64EmitStoreOff(sym("x"), 31n, 28n, off, 17n, st));
    } else if (al_eq(tag, sym("imm-i"))) {
      const iv = xaAirVOpArg1(op);
      const __th_1 = (al_equal(lastC, iv) ? st : xaBeA64LoadConstReg(op, 16n, null, dataMap, st));
      const __th_2 = xaBeA64EmitStoreOff(sym("x"), 16n, 28n, off, 17n, __th_1);
      return xaBeA64StoreExtraCallArgsLoop(tail(extras), iv, locMap, vmap, fr, dataMap, __th_2);
    } else if (al_eq(tag, sym("var"))) {
      const xl = xaBeA64VregLoc(xaAirVOpArg1(op), locMap, vmap, fr);
      const gid = (
        (pairp(xl) && al_eq(head(xl), sym("gpr")) && (!(tail(xl) === 16n)) && (!(tail(xl) === 17n)))
          ? tail(xl)
          : -1n
      );
      const st1 = (
        (gid >= 0n)
          ? xaBeA64EmitStoreOff(sym("x"), gid, 28n, off, 17n, st)
          : (() => {
            const __th_1 = st;
            const __th_2 = xaBeA64LoadGpr(xl, 16n, __th_1);
            return xaBeA64EmitStoreOff(sym("x"), 16n, 28n, off, 17n, __th_2);
          })()
      );
      return xaBeA64StoreExtraCallArgsLoop(tail(extras), ((gid >= 0n) ? lastC : null), locMap, vmap, fr, dataMap, st1);
    } else {
      const st1 = (() => {
        const __th_1 = st;
        const __th_2 = xaBeA64LoadOpGpr(op, 16n, locMap, vmap, fr, null, dataMap, __th_1);
        return xaBeA64EmitStoreOff(sym("x"), 16n, 28n, off, 17n, __th_2);
      })();
      return xaBeA64StoreExtraCallArgsLoop(tail(extras), null, locMap, vmap, fr, dataMap, st1);
    }
  }
}

/** Spill overflow call arguments into `[x28 + 512..]` and store the qword count in `[x28 + 200]`. */
export function xaBeA64StoreExtraCallArgs(extras: unknown, nQwords: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  if ((extras === null)) {
    return st;
  } else {
    const __th_1 = st;
    const __th_2 = xaBeA64StoreExtraCallArgsLoop(extras, null, locMap, vmap, fr, dataMap, __th_1);
    const __th_3 = xaBeA64EmitImm64(16n, nQwords, __th_2);
    return xaBeA64Emit([sym("str-x"), 16n, 28n, 200n], __th_3);
  }
}

/** Load immediate GPR and FPR call arguments after register-to-register parcopies finish. */
export function xaBeA64LoadImmCallArgs(immRegs: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  if ((immRegs === null)) {
    return st;
  } else {
    const it = head(immRegs);
    const rname = head(it);
    const op = tail(it);
    const gid = xaBeA64GprId(rname);
    if ((gid >= 0n)) {
      return xaBeA64LoadImmCallArgs(tail(immRegs), locMap, vmap, fr, dataMap, xaBeA64LoadConstReg(op, gid, null, dataMap, st));
    } else {
      const fid = xaBeA64FprId(rname);
      return xaBeA64LoadImmCallArgs(tail(immRegs), locMap, vmap, fr, dataMap, xaBeA64LoadOpFpr(op, fid, locMap, vmap, fr, dataMap, st));
    }
  }
}

/**
 * Prepare arguments for a fixed-arity direct call: overflow args to `[x28 + 512..]`,
 * cycle-free parcopy into `x0..x7` / `d0..d7`, then immediate loads.
 */
export function xaBeA64EmitFixedArgsSetup(args: unknown, extraPairs: unknown, valtbl: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const sp = xaBeA64SplitCallArgs(args, 0n, 0n, 0n, vmap, valtbl, locMap, null, null, null);
  const regPairs = xaAppendFast(nth(0n, sp), extraPairs);
  const immRegs = nth(1n, sp);
  const extras = nth(2n, sp);
  const nQwords = nth(3n, sp);
  const st1 = xaBeA64StoreExtraCallArgs(extras, nQwords, locMap, vmap, fr, dataMap, st);
  const movs = xaBeA64ResolveParcopyFast(regPairs);
  if ((pairp(movs) && al_eq(head(movs), sym("err")))) {
    throw new Error(("A64 call parcopy error: " + nth(1n, movs)));
  } else {
    const __th_1 = st1;
    const __th_2 = xaBeA64EmitParcopyMovs(movs, fr, __th_1);
    return xaBeA64LoadImmCallArgs(immRegs, locMap, vmap, fr, dataMap, __th_2);
  }
}

/**
 * MV Return / Receive (MV_REG_COUNT = 8 -> x0..x7; overflow 8+ in [x28 + 232..])
 * Map multi-value return index 0..7 to its AAPCS64 return GPR (`"x0"`..`"x7"`).
 */
export function xaBeA64MvRegForIdx(i: unknown): unknown {
  switch (i) {
    case 0n:
    {
      return "x0";
    }
    case 1n:
    {
      return "x1";
    }
    case 2n:
    {
      return "x2";
    }
    case 3n:
    {
      return "x3";
    }
    case 4n:
    {
      return "x4";
    }
    case 5n:
    {
      return "x5";
    }
    case 6n:
    {
      return "x6";
    }
    case 7n:
    {
      return "x7";
    }
    default:
    {
      return null;
    }
  }
}

/** Fill live secondary multi-value destinations with tagged nil when the callee returned a single value. */
export function xaBeA64EmitRecvFillNilXlocs(xlocs: unknown, lives: unknown, st: unknown): unknown {
  if (((xlocs === null) || (lives === null))) {
    return st;
  } else {
    return xaBeA64EmitRecvFillNilXlocs(tail(xlocs), tail(lives), (
      al_truthy(head(lives))
        ? xaBeA64StoreConstXloc(head(xlocs), [sym("imm-nil")], null, null, st)
        : st
    ));
  }
}

/** Build parcopy pairs moving secondary return values (`x1..x7`) into live destination locations. */
export function xaBeA64MvBuildParcopy1to7(rawLocs: unknown, lives: unknown, idx: unknown, acc: unknown): unknown {
  if (((rawLocs === null) || (lives === null) || (idx >= 8n))) {
    return reverse(acc);
  } else if (al_truthy(head(lives))) {
    return xaBeA64MvBuildParcopy1to7(tail(rawLocs), tail(lives), al_wrap((idx + 1n)), cons(cons(head(rawLocs), xaBeA64MvRegForIdx(idx)), acc));
  } else {
    return xaBeA64MvBuildParcopy1to7(tail(rawLocs), tail(lives), al_wrap((idx + 1n)), acc);
  }
}

/** Check whether any live flag in `lives` is truthy within the first `cnt` entries. */
export function xaBeA64AnyLiveInNP(lives: unknown, cnt: unknown): unknown {
  if (((lives === null) || (cnt <= 0n))) {
    return null;
  } else if (al_truthy(head(lives))) {
    return true;
  } else {
    return xaBeA64AnyLiveInNP(tail(lives), al_wrap((cnt - 1n)));
  }
}

/** Clamp live secondary return registers (`x1..x{max-reg}`) to tagged nil (`x16 = 7`) using `csel` against `mv-count`. */
export function xaBeA64ClampMvRegsLoop(idx: unknown, maxReg: unknown, lives: unknown, st: unknown): unknown {
  if (((idx > maxReg) || (lives === null))) {
    return st;
  } else {
    return xaBeA64ClampMvRegsLoop(al_wrap((idx + 1n)), maxReg, tail(lives), (
      al_truthy(head(lives))
        ? (() => {
          const __th_1 = st;
          const __th_2 = xaBeA64Emit([sym("cmp-i"), 17n, idx], __th_1);
          return xaBeA64Emit([sym("csel"), idx, idx, 16n, "gt"], __th_2);
        })()
        : st
    ));
  }
}

/** Bounds-check multi-value return index >=8 against the 4-qword thread-context mv-roots area (TC 232..263). */
export function xaBeA64MvOffOkP(idx: unknown): unknown {
  return al_bool((al_wrap((232n + al_wrap((8n * al_wrap((idx - 8n)))))) < 264n));
}

/** Verify FP/SIMD return count fits within `d0..d7` (max 8 registers). */
export function xaBeA64FpRetCountOkP(n: unknown): unknown {
  return al_bool((n <= 8n));
}

/** Receive multi-value return slots 8..11 from `[x28 + 232..256]`, clamping missing values to nil via `mv-count`. */
export function xaBeA64EmitRecvMvExtra8plus(xlocs: unknown, lives: unknown, idx: unknown, fr: unknown, st: unknown): unknown {
  if (((xlocs === null) || (lives === null))) {
    return st;
  } else if ((!al_truthy(xaBeA64MvOffOkP(idx)))) {
    throw new Error(("A64 MV recv overflow: mv-roots max 4 qwords (TC 232..263), got idx " + al_str(idx)));
  } else if ((!al_truthy(head(lives)))) {
    return xaBeA64EmitRecvMvExtra8plus(tail(xlocs), tail(lives), al_wrap((idx + 1n)), fr, st);
  } else {
    const xloc = head(xlocs);
    const tmp1 = xaBeA64FrTmp1(fr);
    const tcOff = al_wrap((232n + al_wrap((8n * al_wrap((idx - 8n))))));
    const lnilR = xaBeA64NewLbl(".Lmv8n_", st);
    const lnil = head(lnilR);
    const ldoneR = xaBeA64NewLbl(".Lmv8d_", tail(lnilR));
    const ldone = head(ldoneR);
    const st1 = (() => {
      const __th_1 = tail(ldoneR);
      const __th_2 = xaBeA64EmitLoadOff(sym("x"), 16n, 29n, tmp1, 17n, __th_1);
      const __th_3 = xaBeA64Emit([sym("cmp-i"), 16n, idx], __th_2);
      return xaBeA64Emit([sym("bcond"), "le", lnil], __th_3);
    })();
    const st2 = (
      al_eq(head(xloc), sym("gpr"))
        ? xaBeA64EmitLoadOff(sym("x"), tail(xloc), 28n, tcOff, 17n, st1)
        : (() => {
          const __th_1 = st1;
          const __th_2 = xaBeA64EmitLoadOff(sym("x"), 16n, 28n, tcOff, 17n, __th_1);
          return xaBeA64StoreGpr(xloc, 16n, __th_2);
        })()
    );
    const st3 = (() => {
      const __th_1 = st2;
      const __th_2 = xaBeA64Emit([sym("b"), ldone], __th_1);
      const __th_3 = xaBeA64Emit([sym("lbl"), lnil], __th_2);
      const __th_4 = xaBeA64StoreConstXloc(xloc, [sym("imm-nil")], null, null, __th_3);
      return xaBeA64Emit([sym("lbl"), ldone], __th_4);
    })();
    return xaBeA64EmitRecvMvExtra8plus(tail(xlocs), tail(lives), al_wrap((idx + 1n)), fr, st3);
  }
}

/** Skip the first `n` elements of a list (used to slice return destinations 8+). */
export function xaBeA64DropFirstN(xs: unknown, n: unknown): unknown {
  if (((xs === null) || (n <= 0n))) {
    return xs;
  } else {
    return xaBeA64DropFirstN(tail(xs), al_wrap((n - 1n)));
  }
}

/** Return true when `dsts` has any used GPR destination beyond the first GPR return lane (requiring full MV receive). */
export function xaBeA64DstsNeedMvP(dsts: unknown, useCntM: unknown, seenG0: unknown): unknown {
  if ((dsts === null)) {
    return null;
  } else {
    const d = head(dsts);
    const rk = xaAirRaRepKind(xaAirRaNormRep(xaAirVDstType(d)));
    if ((al_eq(rk, sym("fp")) || al_eq(rk, sym("simd")))) {
      return xaBeA64DstsNeedMvP(tail(dsts), useCntM, seenG0);
    } else if ((!al_truthy(seenG0))) {
      return xaBeA64DstsNeedMvP(tail(dsts), useCntM, true);
    } else if (((useCntM === null) || al_truthy(xaBeA64UseCntHas(useCntM, xaAirVDstName(d))))) {
      return true;
    } else {
      return xaBeA64DstsNeedMvP(tail(dsts), useCntM, true);
    }
  }
}

/**
 * Clamp live secondary return registers (`x1..x{max-reg}`) to tagged nil (`x16 = 7`) using a monotonic
 * `ccmp-i`/`csel` cascade: the first live lane tests `eq` (`mv_marker == x29`), and each later lane chains `gt`.
 */
// local
function xaBeA64ClampMvCcmpLoop(idx: unknown, maxReg: unknown, lives: unknown, cc: unknown, st: unknown): unknown {
  if (((idx > maxReg) || (lives === null))) {
    return st;
  } else if (al_truthy(head(lives))) {
    return xaBeA64ClampMvCcmpLoop(al_wrap((idx + 1n)), maxReg, tail(lives), "gt", (() => {
      const __th_1 = st;
      const __th_2 = xaBeA64Emit([sym("ccmp-i"), 17n, idx, 4n, cc], __th_1);
      return xaBeA64Emit([sym("csel"), idx, idx, 16n, "gt"], __th_2);
    })());
  } else {
    return xaBeA64ClampMvCcmpLoop(al_wrap((idx + 1n)), maxReg, tail(lives), cc, st);
  }
}

/**
 * Cycle-free multi-value GPR receiver shared by calls and catch handlers: checks `[x28+224] == x29`,
 * nil-clamps only live `x1..x{min(n-1,7)}` branchlessly via `ldp`+`ccmp-i`+`csel` (for `n <= 8`), runs unified
 * `x0..x7` parcopy (zero tmp0 spill), loads 8..11 if present, and clears marker.
 * When no lane beyond lane 0 is live and n <= 12 (so >12 lanes still hit the overflow error), emits only the lane-0 store + marker clear.
 */
export function xaBeA64EmitMvGprRecvCore(raLocs: unknown, xlocs: unknown, liveFlags: unknown, fr: unknown, skipClearMarkerP: unknown, st: unknown): unknown {
  const n = xaListLen(xlocs);
  const xloc0 = head(xlocs);
  const live0 = head(liveFlags);
  const maxReg = ((n > 8n) ? 7n : al_wrap((n - 1n)));
  const rest8 = xaBeA64DropFirstN(xlocs, 8n);
  const rest8L = xaBeA64DropFirstN(liveFlags, 8n);
  const need8plus = ((xaListLen(rest8) > 4n) ? true : xaBeA64AnyLiveInNP(rest8L, 4n));
  const needClamp = xaBeA64AnyLiveInNP(tail(liveFlags), maxReg);
  if (((!al_truthy(needClamp)) && (!al_truthy(need8plus)))) {
    const st1 = (al_truthy(live0) ? xaBeA64StoreGpr(xloc0, 0n, st) : st);
    if (al_truthy(skipClearMarkerP)) {
      return st1;
    } else {
      return xaBeA64Emit([sym("str-x"), 31n, 28n, 224n], st1);
    }
  } else if ((!al_truthy(need8plus))) {
    const pairs07 = xaBeA64MvBuildParcopy1to7(raLocs, liveFlags, 0n, null);
    const movs07 = xaBeA64ResolveParcopyFast(pairs07);
    const st1 = (() => {
      const __th_1 = st;
      const __th_2 = xaBeA64Emit([sym("ldp-off"), 17n, 16n, 28n, 27n], __th_1);
      const __th_3 = xaBeA64Emit([sym("cmp-r"), 16n, 29n], __th_2);
      const __th_4 = xaBeA64Emit([sym("movz"), 16n, 7n, 0n], __th_3);
      return xaBeA64ClampMvCcmpLoop(1n, maxReg, tail(liveFlags), "eq", __th_4);
    })();
    const st2 = (
      (pairp(movs07) && al_eq(head(movs07), sym("err")))
        ? (() => { throw new Error(("A64 MV recv parcopy error: " + nth(1n, movs07))); })()
        : xaBeA64EmitParcopyMovs(movs07, fr, st1)
    );
    if (al_truthy(skipClearMarkerP)) {
      return st2;
    } else {
      return xaBeA64Emit([sym("str-x"), 31n, 28n, 224n], st2);
    }
  } else {
    const lsngR = xaBeA64NewLbl(".Lmvsng_", st);
    const lsng = head(lsngR);
    const ldoneR = xaBeA64NewLbl(".Lmvdon_", tail(lsngR));
    const ldone = head(ldoneR);
    const tmp1 = xaBeA64FrTmp1(fr);
    const pairs07 = xaBeA64MvBuildParcopy1to7(raLocs, liveFlags, 0n, null);
    const movs07 = xaBeA64ResolveParcopyFast(pairs07);
    const st1a = (() => {
      const __th_1 = tail(ldoneR);
      const __th_2 = xaBeA64Emit([sym("ldr-x"), 16n, 28n, 224n], __th_1);
      const __th_3 = xaBeA64Emit([sym("cmp-r"), 16n, 29n], __th_2);
      return xaBeA64Emit([sym("bcond"), "ne", lsng], __th_3);
    })();
    const st1b = xaBeA64Emit([sym("ldr-x"), 17n, 28n, 216n], st1a);
    const st1c = xaBeA64EmitStoreOff(sym("x"), 17n, 29n, tmp1, 17n, st1b);
    const st1 = (
      al_truthy(needClamp)
        ? (() => {
          const __th_1 = st1c;
          const __th_2 = xaBeA64Emit([sym("movz"), 16n, 7n, 0n], __th_1);
          return xaBeA64ClampMvRegsLoop(1n, maxReg, tail(liveFlags), __th_2);
        })()
        : st1c
    );
    const st2 = (
      (pairp(movs07) && al_eq(head(movs07), sym("err")))
        ? (() => { throw new Error(("A64 MV recv parcopy error: " + nth(1n, movs07))); })()
        : xaBeA64EmitParcopyMovs(movs07, fr, st1)
    );
    const st3 = xaBeA64EmitRecvMvExtra8plus(rest8, rest8L, 8n, fr, st2);
    const st5 = (() => {
      const __th_1 = st3;
      const __th_2 = xaBeA64Emit([sym("b"), ldone], __th_1);
      return xaBeA64Emit([sym("lbl"), lsng], __th_2);
    })();
    const st6 = (al_truthy(live0) ? xaBeA64StoreGpr(xloc0, 0n, st5) : st5);
    const st7 = (() => {
      const __th_1 = st6;
      const __th_2 = xaBeA64EmitRecvFillNilXlocs(tail(xlocs), tail(liveFlags), __th_1);
      return xaBeA64Emit([sym("lbl"), ldone], __th_2);
    })();
    if (al_truthy(skipClearMarkerP)) {
      return st7;
    } else {
      return xaBeA64Emit([sym("str-x"), 31n, 28n, 224n], st7);
    }
  }
}

/** Check whether a named vreg is live according to RA intervals. */
export function xaBeA64VnameLiveP(vname: unknown, vmap: unknown, liveM: unknown): unknown {
  const vid = xaAirRaVmapGet(vmap, vname);
  return (al_bool((!(vid === null))) && al_bool(liveM.has(vid)));
}

/**
 * Partition call return destinations into GPR return lanes and `d0..d7` FP/SIMD parcopy pairs,
 * marking zero-use destinations dead when `use-cnt-m` is supplied.
 */
export function xaBeA64SplitRecvDstsEx(dsts: unknown, locMap: unknown, vmap: unknown, fr: unknown, useCntM: unknown, fidx: unknown, gprRa: unknown, gprXl: unknown, gprLive: unknown, fpPairs: unknown): unknown {
  if ((dsts === null)) {
    return [reverse(gprRa), reverse(gprXl), reverse(gprLive), reverse(fpPairs)];
  } else {
    const d = head(dsts);
    const dname = xaAirVDstName(d);
    const dty = xaAirVDstType(d);
    const rk = xaAirRaRepKind(xaAirRaNormRep(dty));
    const fpOrSimd = (al_eq(rk, sym("fp")) || al_eq(rk, sym("simd")));
    const vid = xaAirRaVmapGet(vmap, dname);
    const liveP = (
      xaBeA64FrLiveM(fr).has(vid)
        ? ((useCntM === null) ? true : xaBeA64UseCntHas(useCntM, dname))
        : null
    );
    const loc0 = xaBeA64RaLoc(locMap, vid);
    const loc = (
      (al_eq(rk, sym("simd")) && al_truthy(xaAirRaRawSlotP(loc0)))
        ? [sym("simd-slot"), nth(1n, loc0)]
        : loc0
    );
    const tfp = ["d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7"];
    if (al_truthy(fpOrSimd)) {
      if ((!(al_truthy(xaBeA64FpRetCountOkP(al_wrap((fidx + 1n))))))) {
        throw new Error(("A64 recv FP overflow: max 8 FP/SIMD return regs, got idx " + al_str(fidx)));
      } else {
        const np = (al_truthy(liveP) ? cons(cons(loc, nth(fidx, tfp)), fpPairs) : fpPairs);
        return xaBeA64SplitRecvDstsEx(tail(dsts), locMap, vmap, fr, useCntM, al_wrap((fidx + 1n)), gprRa, gprXl, gprLive, np);
      }
    } else {
      return xaBeA64SplitRecvDstsEx(tail(dsts), locMap, vmap, fr, useCntM, fidx, cons(loc, gprRa), cons(xaBeA64ResolveLoc(loc, fr), gprXl), cons(liveP, gprLive), fpPairs);
    }
  }
}

/** Partition call return destinations into GPR return lanes and `d0..d7` FP/SIMD parcopy pairs. */
export function xaBeA64SplitRecvDsts(dsts: unknown, locMap: unknown, vmap: unknown, fr: unknown, fidx: unknown, gprRa: unknown, gprXl: unknown, gprLive: unknown, fpPairs: unknown): unknown {
  return xaBeA64SplitRecvDstsEx(dsts, locMap, vmap, fr, null, fidx, gprRa, gprXl, gprLive, fpPairs);
}

/**
 * `l.fmin` / `l.fmax` (exact `(a < b) ? a : b` / `(a > b) ? a : b`, the select xa-air-opt-l-fminmax-fn fuses) as
 * `fcmp a, b` + `fcsel d, a, b, mi|gt`: an unordered compare sets NZCV to 0011, so `mi` (N) is the ordered less-than
 * and `gt` (Z=0 and N=V) the ordered greater-than, each picking `b` on NaN and on equal (signed-zero) operands
 * exactly as x86-64 minsd/maxsd. Operands outside an FPR use the d30/d31 scratch pair.
 */
export function xaBeA64EmitFminmax(opstr: unknown, dstXloc: unknown, opA: unknown, opB: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const dx = xaBeA64OpFprId(dstXloc);
  const ax = xaBeA64OpFprReg(opA, locMap, vmap, fr);
  const bx = xaBeA64OpFprReg(opB, locMap, vmap, fr);
  const rD = ((dx >= 0n) ? dx : 30n);
  const ra = ((ax >= 0n) ? ax : 30n);
  const rb = ((bx >= 0n) ? bx : 31n);
  const s0 = ((ax >= 0n) ? st : xaBeA64LoadOpFprTyped(opA, "f64", ra, locMap, vmap, fr, dataMap, st));
  const s1 = ((bx >= 0n) ? s0 : xaBeA64LoadOpFprTyped(opB, "f64", rb, locMap, vmap, fr, dataMap, s0));
  const __th_1 = s1;
  const __th_2 = xaBeA64Emit([sym("fcmp-d"), ra, rb], __th_1);
  const __th_3 = xaBeA64Emit([sym("fcsel-d"), rD, ra, rb, (al_equal(opstr, "l.fmin") ? "mi" : "gt")], __th_2);
  return xaBeA64StoreFpr(dstXloc, rD, fr, __th_3);
}

/** Lower single- or multi-value call return reception across FPR and GPR/TC lanes, skipping unused MV lanes. */
export function xaBeA64EmitRecvResultsEx(dsts: unknown, locMap: unknown, vmap: unknown, fr: unknown, useCntM: unknown, st: unknown): unknown {
  if ((dsts === null)) {
    return st;
  } else {
    const sp = xaBeA64SplitRecvDstsEx(dsts, locMap, vmap, fr, useCntM, 0n, null, null, null, null);
    const gprRa = nth(0n, sp);
    const gprXl = nth(1n, sp);
    const gprLive = nth(2n, sp);
    const fpPairs = nth(3n, sp);
    const fpMovs = xaBeA64ResolveParcopyFast(fpPairs);
    const st1 = (
      (pairp(fpMovs) && al_eq(head(fpMovs), sym("err")))
        ? (() => { throw new Error(("A64 recv FP parcopy error: " + nth(1n, fpMovs))); })()
        : xaBeA64EmitParcopyMovs(fpMovs, fr, st)
    );
    const ng = xaListLen(gprXl);
    if ((ng === 0n)) {
      return st1;
    } else if ((ng === 1n)) {
      if (al_truthy(head(gprLive))) {
        return xaBeA64StoreGpr(head(gprXl), 0n, st1);
      } else {
        return st1;
      }
    } else {
      return xaBeA64EmitMvGprRecvCore(gprRa, gprXl, gprLive, fr, null, st1);
    }
  }
}

/** Lower single- or multi-value call return reception across both FPR and GPR/TC return lanes. */
export function xaBeA64EmitRecvResults(dsts: unknown, locMap: unknown, vmap: unknown, fr: unknown, st: unknown): unknown {
  return xaBeA64EmitRecvResultsEx(dsts, locMap, vmap, fr, null, st);
}

/** Compute the base pointer to GC-staged argv slots (or 0 when `argc == 0`) into `reg`. */
export function xaBeA64EmitArgvPtr(reg: unknown, argc: unknown, fr: unknown, st: unknown): unknown {
  if ((argc === 0n)) {
    return xaBeA64Emit([sym("movz"), reg, 0n, 0n], st);
  } else {
    return xaBeA64EmitAddOff(reg, 29n, xaBeA64StageArgvOff(fr, argc), 17n, st);
  }
}

/** Check whether all closure-call arguments are GPR/val (eligible for the inline direct `blr` fast path). */
export function xaBeA64ArgsAllGprP(args: unknown, valtbl: unknown): unknown {
  if ((args === null)) {
    return true;
  } else {
    const oty = xaAirVOpType(head(args), valtbl);
    const rk = xaAirRaRepKind(xaAirRaNormRep(((oty === null) ? "val" : oty)));
    if ((al_eq(rk, sym("fp")) || al_eq(rk, sym("simd")))) {
      return null;
    } else {
      return xaBeA64ArgsAllGprP(tail(args), valtbl);
    }
  }
}

/** Stage already-materialized AAPCS64 argument registers `x0..x(argc-1)` into GC staging slots for the `call.clo` slow path. */
// local
function xaBeA64StageArgvRegsLoop(j: unknown, argc: unknown, fr: unknown, st: unknown): unknown {
  if ((j >= argc)) {
    return st;
  } else {
    const off = xaBeA64GcSlotOff(al_wrap((xaBeA64FrStageStart(fr) + al_wrap((al_wrap((argc - 1n)) - j)))));
    return xaBeA64StageArgvRegsLoop(al_wrap((j + 1n)), argc, fr, xaBeA64EmitStoreOff(sym("x"), j, 29n, off, 17n, st));
  }
}

/**
 * Lower `call.clo` / `h.mv.call`: inline tag-4 + arity check with direct `blr` for <=8 GPR args,
 * falling back to GC-staged argv + `rt_call_clo` for variadic, mismatched, or multi-value calls.
 */
export function xaBeA64EmitCallCloEx(dsts: unknown, args: unknown, locMap: unknown, vmap: unknown, fr: unknown, valtbl: unknown, dataMap: unknown, useCntM: unknown, st: unknown): unknown {
  const opClo = head(args);
  const cargs = tail(args);
  const argc = xaListLen(cargs);
  if (((argc <= 8n) && (xaListLen(dsts) <= 1n) && al_truthy(xaBeA64ArgsAllGprP(cargs, valtbl)))) {
    const lslowR = xaBeA64NewLbl(".Lccslw_", st);
    const lslow = head(lslowR);
    const ldoneR = xaBeA64NewLbl(".Lccdn_", tail(lslowR));
    const ldone = head(ldoneR);
    const st0 = tail(ldoneR);
    const cloPair = (
      al_eq(xaAirVOpTag(opClo), sym("var"))
        ? [cons("x9", xaBeA64RaLoc(locMap, xaAirRaVmapGet(vmap, xaAirVOpArg1(opClo))))]
        : null
    );
    const st1 = xaBeA64EmitFixedArgsSetup(cargs, cloPair, valtbl, locMap, vmap, fr, dataMap, st0);
    const st2 = (
      al_eq(xaAirVOpTag(opClo), sym("var"))
        ? st1
        : xaBeA64LoadOpGpr(opClo, 9n, locMap, vmap, fr, null, dataMap, st1)
    );
    const st3a = (() => {
      const __th_1 = st2;
      const __th_2 = xaBeA64Emit([sym("and-bm"), 17n, 9n, 0n, 2n], __th_1);
      const __th_3 = xaBeA64Emit([sym("cmp-i"), 17n, 4n], __th_2);
      const __th_4 = xaBeA64Emit([sym("bcond"), "ne", lslow], __th_3);
      return xaBeA64Emit([sym("ldur-x"), 17n, 9n, 12n], __th_4);
    })();
    const st3 = (
      (argc === 0n)
        ? xaBeA64Emit([sym("cbnz"), 17n, lslow], st3a)
        : (() => {
          const __th_1 = st3a;
          const __th_2 = xaBeA64Emit([sym("cmp-i"), 17n, argc], __th_1);
          return xaBeA64Emit([sym("bcond"), "ne", lslow], __th_2);
        })()
    );
    const st4 = (() => {
      const __th_1 = st3;
      const __th_2 = xaBeA64Emit([sym("ldur-x"), 16n, 9n, 4n], __th_1);
      const __th_3 = xaBeA64Emit([sym("blr"), 16n], __th_2);
      return xaBeA64Emit([sym("lbl"), ldone], __th_3);
    })();
    const st5a = xaBeA64StageArgvRegsLoop(0n, argc, fr, [cons([sym("lbl"), lslow], nth(1n, st4)), nth(0n, st4), nth(2n, st4)]);
    const st5b = (() => {
      const __th_1 = st5a;
      const __th_2 = xaBeA64Emit([sym("mov-rr"), 0n, 9n], __th_1);
      const __th_3 = xaBeA64EmitImm64(1n, argc, __th_2);
      const __th_4 = xaBeA64EmitArgvPtr(2n, argc, fr, __th_3);
      const __th_5 = xaBeA64Emit([sym("bl"), "rt_call_clo"], __th_4);
      const __th_6 = xaBeA64ScrubStageSlots(argc, fr, __th_5);
      return xaBeA64Emit([sym("b"), ldone], __th_6);
    })();
    const st5 = [nth(1n, st5b), nth(0n, st5b), nth(2n, st5b)];
    return xaBeA64EmitRecvResultsEx(dsts, locMap, vmap, fr, useCntM, st5);
  } else {
    const st0 = (
      al_truthy(xaBeA64DstsNeedMvP(dsts, useCntM, null))
        ? xaBeA64Emit([sym("str-x"), 31n, 28n, 224n], st)
        : st
    );
    const st1 = xaBeA64StageArgvLoop(cargs, 0n, argc, fr, locMap, vmap, dataMap, st0);
    const st2 = xaBeA64LoadOpGpr(opClo, 0n, locMap, vmap, fr, null, dataMap, st1);
    const __th_1 = (() => {
      const __th_1 = st2;
      const __th_2 = xaBeA64EmitImm64(1n, argc, __th_1);
      const __th_3 = xaBeA64EmitArgvPtr(2n, argc, fr, __th_2);
      return xaBeA64Emit([sym("bl"), "rt_call_clo"], __th_3);
    })();
    const __th_2 = xaBeA64ScrubStageSlots(argc, fr, __th_1);
    return xaBeA64EmitRecvResultsEx(dsts, locMap, vmap, fr, useCntM, __th_2);
  }
}

/** Lower `call.clo` / `h.mv.call` using conservative full-MV reception when use counts are absent. */
export function xaBeA64EmitCallClo(dsts: unknown, args: unknown, locMap: unknown, vmap: unknown, fr: unknown, valtbl: unknown, dataMap: unknown, st: unknown): unknown {
  return xaBeA64EmitCallCloEx(dsts, args, locMap, vmap, fr, valtbl, dataMap, null, st);
}

/** Lower `call.rt` via GC-staged `(argc, argv)` for variadic runtime entries or fixed AAPCS64 register setup. */
export function xaBeA64EmitCallRtEx(dsts: unknown, args: unknown, locMap: unknown, vmap: unknown, fr: unknown, valtbl: unknown, dataMap: unknown, useCntM: unknown, st: unknown): unknown {
  const rtName = xaAirVCalleeName(args);
  const cargs = tail(args);
  const varP = xaBeA64RtVariadicP(rtName);
  const st0 = (
    al_truthy(xaBeA64DstsNeedMvP(dsts, useCntM, null))
      ? xaBeA64Emit([sym("str-x"), 31n, 28n, 224n], st)
      : st
  );
  if (al_truthy(varP)) {
    const argc = xaListLen(cargs);
    const st1 = xaBeA64StageArgvLoop(cargs, 0n, argc, fr, locMap, vmap, dataMap, st0);
    const __th_1 = (() => {
      const __th_1 = st1;
      const __th_2 = xaBeA64EmitImm64(0n, argc, __th_1);
      const __th_3 = xaBeA64EmitArgvPtr(1n, argc, fr, __th_2);
      return xaBeA64Emit([sym("bl"), rtName], __th_3);
    })();
    const __th_2 = xaBeA64ScrubStageSlots(argc, fr, __th_1);
    return xaBeA64EmitRecvResultsEx(dsts, locMap, vmap, fr, useCntM, __th_2);
  } else {
    const st1 = (() => {
      const __th_1 = st0;
      const __th_2 = xaBeA64EmitFixedArgsSetup(cargs, null, valtbl, locMap, vmap, fr, dataMap, __th_1);
      return xaBeA64Emit([sym("bl"), rtName], __th_2);
    })();
    return xaBeA64EmitRecvResultsEx(dsts, locMap, vmap, fr, useCntM, st1);
  }
}

/** Lower `call.rt` using conservative full-MV reception when use counts are absent. */
export function xaBeA64EmitCallRt(dsts: unknown, args: unknown, locMap: unknown, vmap: unknown, fr: unknown, valtbl: unknown, dataMap: unknown, st: unknown): unknown {
  return xaBeA64EmitCallRtEx(dsts, args, locMap, vmap, fr, valtbl, dataMap, null, st);
}

/**
 * Stage the arguments of a direct `call` / `call.u` instruction `ins` (operands `args`, callee first) into
 * `x0..x7` / `d0..d7` (+ Tier-1 `d16..d23` / Tier-2 `[sp + 8*j]` when `ins` carries `(attr abi ...)`).
 */
export function xaBeA64CallStageArgs(ins: unknown, args: unknown, valtbl: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const lay = xaAirIntCallLayout(ins, xaAirRaTargetA64());
  if ((lay === null)) {
    return xaBeA64EmitFixedArgsSetup(tail(args), null, valtbl, locMap, vmap, fr, dataMap, st);
  } else {
    return xaBeA64EmitAbiArgsSetup(lay, tail(args), null, valtbl, locMap, vmap, fr, dataMap, null, st);
  }
}

/** Receive the results `dsts` of a direct call instruction `ins` from their ABI registers (direct parcopy for `raw-mv`). */
export function xaBeA64CallRecv(ins: unknown, dsts: unknown, locMap: unknown, vmap: unknown, fr: unknown, useCntM: unknown, st: unknown): unknown {
  if (al_truthy(xaAirIntCallRawMvP(ins))) {
    return xaBeA64EmitRecvRawMv(dsts, locMap, vmap, fr, useCntM, st);
  } else {
    return xaBeA64EmitRecvResultsEx(dsts, locMap, vmap, fr, useCntM, st);
  }
}

/** Maximum Tier-2 outgoing slot count across all instructions of block `insts` from `i` to `n`. */
export function xaBeA64Tier2MaxInsts(insts: unknown, i: unknown, n: unknown, tgt: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const m = (
      (al_equal(op, "call") || al_equal(op, "call.u"))
        ? xaAirIntTier2Count(xaAirIntCallLayout(ins, tgt))
        : 0n
    );
    return xaBeA64Tier2MaxInsts(insts, al_wrap((i + 1n)), n, tgt, ((m > acc) ? m : acc));
  }
}

/** Maximum Tier-2 outgoing slot count across all blocks of `blks` from `b` to `nb`. */
export function xaBeA64Tier2MaxBlks(blks: unknown, b: unknown, nb: unknown, tgt: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blks, b));
    const acc1 = xaBeA64Tier2MaxInsts(insts, 0n, al_len(insts), tgt, acc);
    return xaBeA64Tier2MaxBlks(blks, al_wrap((b + 1n)), nb, tgt, acc1);
  }
}

/**
 * Bytes of the outgoing Tier-2 argument area reserved at the bottom of the frame of AIR function `x`: the 16-byte
 * rounded maximum over its Tier-2 call sites, stored in the frame record (`fr-tier2-out-bytes`).
 */
export function xaBeA64Tier2OutBytes(x: unknown): unknown {
  if ((!(pairp(x) && al_eq(head(x), sym("air-fn"))))) {
    return 0n;
  } else {
    const blks = xaAirFnBlocks(x);
    return xaAirIntTier2Bytes(xaBeA64Tier2MaxBlks(blks, 0n, al_len(blks), xaAirRaTargetA64(), 0n));
  }
}

/** True when AArch64 MIR list `xs` loads any incoming Tier-2 parameter from `[x29 + disp]` (`disp >= 16`). */
export function xaBeA64IrHasTier2InP(xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const ins = head(xs);
    const op = (pairp(ins) ? head(ins) : null);
    if (((al_eq(op, sym("ldr-d")) || al_eq(op, sym("ldr-x"))) &&
      pairp(tail(tail(tail(ins)))) &&
      (nth(2n, ins) === 29n) &&
      (nth(3n, ins) >= 16n))) {
      return true;
    } else if (((al_eq(op, sym("ldp-d-off")) || al_eq(op, sym("ldp-off"))) &&
      pairp(tail(tail(tail(tail(ins))))) &&
      (nth(3n, ins) === 29n) &&
      (nth(4n, ins) >= 2n))) {
      return true;
    } else {
      return xaBeA64IrHasTier2InP(tail(xs));
    }
  }
}

/** True when `x` (an AIR function or its MIR list) has incoming Tier-2 parameters and so must stay framed. */
export function xaBeA64Tier2InP(x: unknown): unknown {
  if ((pairp(x) && al_eq(head(x), sym("air-fn")))) {
    return al_bool((xaAirIntTier2Count(xaAirIntFnLayout(x, xaAirRaTargetA64())) > 0n));
  } else if (pairp(x)) {
    return xaBeA64IrHasTier2InP(x);
  } else {
    return null;
  }
}

/** Split AArch64 entry parameters under a `raw-f64-v2` layout `lay` into `(reg-pairs extras has-extra-p t2-loads)`. */
export function xaBeA64EntrySplitV2(params: unknown, pos: unknown, lay: unknown, locMap: unknown, vmap: unknown, liveM: unknown, target: unknown, regPairs: unknown, extras: unknown, t2Loads: unknown, hasEx: unknown): unknown {
  if ((params === null)) {
    return [reverse(regPairs), reverse(extras), hasEx, reverse(t2Loads)];
  } else {
    const p = head(params);
    const pname = xaAirVParamName(p);
    const vid0 = xaAirRaVmapGet(vmap, pname);
    const vid = ((vid0 === null) ? -1n : vid0);
    const liveP = (al_bool((vid >= 0n)) && al_bool(liveM.has(vid)));
    const loc = (al_truthy(liveP) ? xaBeA64RaLoc(locMap, vid) : null);
    const slot = xaAirIntArgSlot(lay, pos);
    const kind = head(slot);
    const targs = xaAirRaTgtArgs(target);
    if (al_eq(kind, sym("gpr"))) {
      return xaBeA64EntrySplitV2(tail(params), al_wrap((pos + 1n)), lay, locMap, vmap, liveM, target, ((loc === null) ? regPairs : cons(cons(loc, nth(nth(1n, slot), targs)), regPairs)), extras, t2Loads, hasEx);
    } else if (al_eq(kind, sym("fp"))) {
      return xaBeA64EntrySplitV2(tail(params), al_wrap((pos + 1n)), lay, locMap, vmap, liveM, target, ((loc === null) ? regPairs : cons(cons(loc, nth(1n, slot)), regPairs)), extras, t2Loads, hasEx);
    } else if (al_eq(kind, sym("tier2"))) {
      return xaBeA64EntrySplitV2(tail(params), al_wrap((pos + 1n)), lay, locMap, vmap, liveM, target, regPairs, extras, ((loc === null) ? t2Loads : cons(cons(nth(1n, slot), loc), t2Loads)), hasEx);
    } else if (al_eq(kind, sym("extra"))) {
      return xaBeA64EntrySplitV2(tail(params), al_wrap((pos + 1n)), lay, locMap, vmap, liveM, target, regPairs, ((loc === null) ? extras : cons([nth(1n, slot), nth(2n, slot), loc], extras)), t2Loads, true);
    } else {
      return xaBeA64EntrySplitV2(tail(params), al_wrap((pos + 1n)), lay, locMap, vmap, liveM, target, regPairs, extras, t2Loads, hasEx);
    }
  }
}

/** Emit loads for incoming Tier-2 stack parameters from `[x29 + 16 + 8*j]` into their AArch64 RA locations. */
export function xaBeA64LoadTier2Params(t2Loads: unknown, fr: unknown, st: unknown): unknown {
  if ((t2Loads === null)) {
    return st;
  } else {
    const it = head(t2Loads);
    const j = head(it);
    const xloc = xaBeA64ResolveLoc(tail(it), fr);
    const disp = al_wrap((16n + al_wrap((8n * j))));
    const st1 = (al_eq(head(xloc), sym("fpr")) ? xaBeA64Emit([sym("ldr-d"), tail(xloc), 29n, disp], st) : (al_eq(head(xloc), sym("gpr")) ? xaBeA64Emit([sym("ldr-x"), tail(xloc), 29n, disp], st) : (() => {
      const __th_1 = st;
      const __th_2 = xaBeA64Emit([sym("ldr-x"), 16n, 29n, disp], __th_1);
      return xaBeA64StoreGpr(xloc, 16n, __th_2);
    })()));
    return xaBeA64LoadTier2Params(tail(t2Loads), fr, st1);
  }
}

/** Emit entry parameter copies for an AArch64 `raw-f64-v2` function (Tier-1 `d16..d23` + Tier-2 `[x29 + 16 + 8*j]`). */
export function xaBeA64EmitEntryParamsV2(airFn: unknown, raRes: unknown, locMap: unknown, vmap: unknown, fr: unknown, target: unknown, cloSelfVids: unknown, st: unknown): unknown {
  const params = xaAirFnParams(airFn);
  const liveM = xaBeA64FrLiveM(fr);
  const lay = xaAirIntFnLayout(airFn, target);
  const sp = xaBeA64EntrySplitV2(params, 0n, lay, locMap, vmap, liveM, target, null, null, null, null);
  const cloPairs = xaBeA64CloSelfPairs(cloSelfVids, locMap, liveM, null);
  const regPairs = xaAppendFast(nth(0n, sp), cloPairs);
  const extras = nth(1n, sp);
  const hasExtraP = nth(2n, sp);
  const t2Loads = nth(3n, sp);
  const movs = xaBeA64ResolveParcopyFast(regPairs);
  if ((pairp(movs) && al_eq(head(movs), sym("err")))) {
    throw new Error(("A64 entry v2 parcopy error: " + nth(1n, movs)));
  } else {
    const __th_1 = st;
    const __th_2 = xaBeA64EmitParcopyMovs(movs, fr, __th_1);
    const __th_3 = xaBeA64LoadExtraParams(hasExtraP, extras, fr, __th_2);
    return xaBeA64LoadTier2Params(t2Loads, fr, __th_3);
  }
}

/** Split AArch64 call arguments `args` under layout `lay` into `(reg-pairs imm-regs extras max-e t2-stores)`. */
export function xaBeA64SplitCallArgsLay(args: unknown, pos: unknown, lay: unknown, vmap: unknown, locMap: unknown, target: unknown, regPairs: unknown, immRegs: unknown, extras: unknown, maxE: unknown, t2Stores: unknown): unknown {
  if ((args === null)) {
    return [reverse(regPairs), reverse(immRegs), reverse(extras), maxE, reverse(t2Stores)];
  } else {
    const op = head(args);
    const tag = xaAirVOpTag(op);
    const slot = xaAirIntArgSlot(lay, pos);
    const kind = head(slot);
    const targs = xaAirRaTgtArgs(target);
    if ((al_eq(kind, sym("gpr")) || al_eq(kind, sym("fp")))) {
      const dstReg = (al_eq(kind, sym("gpr")) ? nth(nth(1n, slot), targs) : nth(1n, slot));
      if (al_eq(tag, sym("var"))) {
        const loc = xaBeA64RaLoc(locMap, xaAirRaVmapGet(vmap, xaAirVOpArg1(op)));
        return xaBeA64SplitCallArgsLay(tail(args), al_wrap((pos + 1n)), lay, vmap, locMap, target, cons(cons(dstReg, loc), regPairs), immRegs, extras, maxE, t2Stores);
      } else {
        return xaBeA64SplitCallArgsLay(tail(args), al_wrap((pos + 1n)), lay, vmap, locMap, target, regPairs, cons(cons(dstReg, op), immRegs), extras, maxE, t2Stores);
      }
    } else if (al_eq(kind, sym("tier2"))) {
      return xaBeA64SplitCallArgsLay(tail(args), al_wrap((pos + 1n)), lay, vmap, locMap, target, regPairs, immRegs, extras, maxE, cons(cons(nth(1n, slot), op), t2Stores));
    } else if (al_eq(kind, sym("extra"))) {
      const ei = nth(1n, slot);
      const rk = nth(2n, slot);
      const ne = al_wrap((ei + (al_eq(rk, sym("simd")) ? 2n : 1n)));
      return xaBeA64SplitCallArgsLay(tail(args), al_wrap((pos + 1n)), lay, vmap, locMap, target, regPairs, immRegs, cons([ei, rk, op], extras), ((ne > maxE) ? ne : maxE), t2Stores);
    } else {
      return xaBeA64SplitCallArgsLay(tail(args), al_wrap((pos + 1n)), lay, vmap, locMap, target, regPairs, immRegs, extras, maxE, t2Stores);
    }
  }
}

/** Store AArch64 Tier-2 call arguments into `[sp + 8*j]` using only `x16` (before Tier-1/ABI register parcopy). */
export function xaBeA64StoreTier2Args(t2Stores: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  if ((t2Stores === null)) {
    return st;
  } else {
    const it = head(t2Stores);
    const j = head(it);
    const op = tail(it);
    const disp = al_wrap((8n * j));
    const varP = al_eq(xaAirVOpTag(op), sym("var"));
    const xloc = (al_truthy(varP) ? xaBeA64VregLoc(xaAirVOpArg1(op), locMap, vmap, fr) : null);
    const st1 = ((al_truthy(varP) && al_eq(head(xloc), sym("fpr"))) ? xaBeA64Emit([sym("str-d"), tail(xloc), 31n, disp], st) : ((al_truthy(varP) && al_eq(head(xloc), sym("mem"))) ? (() => {
      const __th_1 = st;
      const __th_2 = xaBeA64EmitLoadOff(sym("x"), 16n, 29n, tail(xloc), 17n, __th_1);
      return xaBeA64Emit([sym("str-x"), 16n, 31n, disp], __th_2);
    })() : ((al_truthy(varP) && al_eq(head(xloc), sym("gpr"))) ? xaBeA64Emit([sym("str-x"), tail(xloc), 31n, disp], st) : (() => {
      const __th_1 = st;
      const __th_2 = xaBeA64LoadOpGpr(op, 16n, locMap, vmap, fr, null, dataMap, __th_1);
      return xaBeA64Emit([sym("str-x"), 16n, 31n, disp], __th_2);
    })())));
    return xaBeA64StoreTier2Args(tail(t2Stores), locMap, vmap, fr, dataMap, st1);
  }
}

/** Set up AArch64 arguments under layout `lay`: extras -> Tier-2 `[sp + 8*j]` -> register parcopy -> immediates. */
export function xaBeA64EmitAbiArgsSetup(lay: unknown, args: unknown, extraPairs: unknown, valtbl: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, isTailP: unknown, st: unknown): unknown {
  const _chk = (
    (al_truthy(isTailP) && (xaAirIntTier2Count(lay) > 0n))
      ? (() => { throw new Error("A64 Tier-2 tailcall is forbidden (must demote)"); })()
      : null
  );
  const target = xaAirRaTargetA64();
  const sp = xaBeA64SplitCallArgsLay(args, 0n, lay, vmap, locMap, target, null, null, null, 0n, null);
  const regPairs = xaAppendFast(nth(0n, sp), extraPairs);
  const immRegs = nth(1n, sp);
  const extras = nth(2n, sp);
  const nQwords = nth(3n, sp);
  const t2Stores = nth(4n, sp);
  const st1 = (() => {
    const __th_1 = st;
    const __th_2 = xaBeA64StoreExtraCallArgs(extras, nQwords, locMap, vmap, fr, dataMap, __th_1);
    return xaBeA64StoreTier2Args(t2Stores, locMap, vmap, fr, dataMap, __th_2);
  })();
  const movs = xaBeA64ResolveParcopyFast(regPairs);
  if ((pairp(movs) && al_eq(head(movs), sym("err")))) {
    throw new Error(("A64 ABI call parcopy error: " + nth(1n, movs)));
  } else {
    const __th_1 = st1;
    const __th_2 = xaBeA64EmitParcopyMovs(movs, fr, __th_1);
    return xaBeA64LoadImmCallArgs(immRegs, locMap, vmap, fr, dataMap, __th_2);
  }
}

/** Build parcopy pairs for direct `raw-mv` GPR results (`x0..x7`, no marker check, no nil clamp, no mv-roots). */
export function xaBeA64RawMvGprPairs(raLocs: unknown, lives: unknown, idx: unknown, acc: unknown): unknown {
  if (((raLocs === null) || (lives === null))) {
    return reverse(acc);
  } else if ((idx >= 8n)) {
    throw new Error(("A64 raw-mv GPR recv overflow: max 8 regs, got idx " + al_str(idx)));
  } else if (al_truthy(head(lives))) {
    return xaBeA64RawMvGprPairs(tail(raLocs), tail(lives), al_wrap((idx + 1n)), cons(cons(head(raLocs), ("x" + al_str(idx))), acc));
  } else {
    return xaBeA64RawMvGprPairs(tail(raLocs), tail(lives), al_wrap((idx + 1n)), acc);
  }
}

/** Receive `raw-mv` call results directly from `d0..d7` and `x0..x7` via parallel copies (zero TC access). */
export function xaBeA64EmitRecvRawMv(dsts: unknown, locMap: unknown, vmap: unknown, fr: unknown, useCntM: unknown, st: unknown): unknown {
  if ((dsts === null)) {
    return st;
  } else {
    const sp = xaBeA64SplitRecvDstsEx(dsts, locMap, vmap, fr, useCntM, 0n, null, null, null, null);
    const gprRa = nth(0n, sp);
    const gprLive = nth(2n, sp);
    const fpPairs = nth(3n, sp);
    const fpMovs = xaBeA64ResolveParcopyFast(fpPairs);
    const st1 = (
      (pairp(fpMovs) && al_eq(head(fpMovs), sym("err")))
        ? (() => { throw new Error(("A64 raw-mv recv FP parcopy error: " + nth(1n, fpMovs))); })()
        : xaBeA64EmitParcopyMovs(fpMovs, fr, st)
    );
    const gprPairs = xaBeA64RawMvGprPairs(gprRa, gprLive, 0n, null);
    const gprMovs = xaBeA64ResolveParcopyFast(gprPairs);
    if ((pairp(gprMovs) && al_eq(head(gprMovs), sym("err")))) {
      throw new Error(("A64 raw-mv recv GPR parcopy error: " + nth(1n, gprMovs)));
    } else {
      return xaBeA64EmitParcopyMovs(gprMovs, fr, st1);
    }
  }
}

/** Scan AArch64 MIR `ir-list` before the first call for `[x29 + 16 + 8*j]` Tier-2 entry loads (single or paired). */
export function xaBeA64T2ScanEntry(xs: unknown, idx: unknown, start: unknown, end: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return [start, end, reverse(acc)];
  } else {
    const ins = head(xs);
    const op = (pairp(ins) ? head(ins) : null);
    if ((al_eq(op, sym("bl")) || al_eq(op, sym("blr")))) {
      return [start, end, reverse(acc)];
    } else if (((al_eq(op, sym("ldr-d")) || al_eq(op, sym("ldr-x"))) &&
      pairp(tail(tail(tail(ins)))) &&
      (nth(2n, ins) === 29n) &&
      (nth(3n, ins) >= 16n) &&
      (al_mod(al_wrap((nth(3n, ins) - 16n)), 8n) === 0n))) {
      const j = al_wrap(al_div(al_wrap((nth(3n, ins) - 16n)), 8n));
      return xaBeA64T2ScanEntry(tail(xs), al_wrap((idx + 1n)), ((start < 0n) ? idx : start), al_wrap((idx + 1n)), cons([j, idx, nth(1n, ins)], acc));
    } else if (((al_eq(op, sym("ldp-d-off")) || al_eq(op, sym("ldp-off"))) &&
      pairp(tail(tail(tail(tail(ins))))) &&
      (nth(3n, ins) === 29n) &&
      (nth(4n, ins) >= 2n))) {
      const j = al_wrap((nth(4n, ins) - 2n));
      return xaBeA64T2ScanEntry(tail(xs), al_wrap((idx + 1n)), ((start < 0n) ? idx : start), al_wrap((idx + 1n)), cons([al_wrap((j + 1n)), idx, nth(2n, ins)], cons([j, idx, nth(1n, ins)], acc)));
    } else {
      return xaBeA64T2ScanEntry(tail(xs), al_wrap((idx + 1n)), start, end, acc);
    }
  }
}

/** Scan AArch64 MIR `ir-list` for Tier-2 call sites: `(bl-idx callee (j store-idx) ...)` (single or paired stores). */
export function xaBeA64T2ScanCalls(xs: unknown, idx: unknown, curStores: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = (pairp(ins) ? head(ins) : null);
    if (((al_eq(op, sym("str-d")) || al_eq(op, sym("str-x"))) &&
      pairp(tail(tail(tail(ins)))) &&
      (nth(2n, ins) === 31n) &&
      (nth(3n, ins) >= 0n) &&
      (al_mod(nth(3n, ins), 8n) === 0n))) {
      const j = al_wrap(al_div(nth(3n, ins), 8n));
      return xaBeA64T2ScanCalls(tail(xs), al_wrap((idx + 1n)), cons(cons(j, idx), curStores), acc);
    } else if (((al_eq(op, sym("stp-d-off")) || al_eq(op, sym("stp-off"))) &&
      pairp(tail(tail(tail(tail(ins))))) &&
      (nth(3n, ins) === 31n) &&
      (nth(4n, ins) >= 0n))) {
      const j = nth(4n, ins);
      return xaBeA64T2ScanCalls(tail(xs), al_wrap((idx + 1n)), cons(cons(al_wrap((j + 1n)), idx), cons(cons(j, idx), curStores)), acc);
    } else if ((al_eq(op, sym("bl")) && pairp(tail(ins)))) {
      return xaBeA64T2ScanCalls(tail(xs), al_wrap((idx + 1n)), null, ((curStores === null) ? acc : cons([idx, al_str(nth(1n, ins)), reverse(curStores)], acc)));
    } else if ((al_eq(op, sym("lbl")) ||
      al_eq(op, sym("b")) ||
      al_eq(op, sym("bcond")) ||
      al_eq(op, sym("cbz")) ||
      al_eq(op, sym("cbnz")) ||
      al_eq(op, sym("blr")) ||
      al_eq(op, sym("ret")) ||
      ((al_eq(op, sym("sub-i")) ||
          al_eq(op, sym("add-i")) ||
          al_eq(op, sym("sub-r")) ||
          al_eq(op, sym("add-r")) ||
          al_eq(op, sym("mov-rr"))) &&
        pairp(tail(ins)) &&
        (nth(1n, ins) === 31n)))) {
      return xaBeA64T2ScanCalls(tail(xs), al_wrap((idx + 1n)), null, acc);
    } else {
      return xaBeA64T2ScanCalls(tail(xs), al_wrap((idx + 1n)), curStores, acc);
    }
  }
}

/** Text of the `(air-fn ...) (tier2-v1 ...)` sections of one AArch64 dump entry for AIR function `afn` and `ir-list`. */
export function xaBeA64Tier2DumpEv(afn: unknown, irList: unknown): unknown {
  const tgt = xaAirRaTargetA64();
  const ob = xaBeA64Tier2OutBytes(afn);
  const mIn = xaAirIntTier2Count(xaAirIntFnLayout(afn, tgt));
  const ec = ((mIn > 0n) ? xaBeA64T2ScanEntry(irList, 0n, -1n, 0n, null) : [0n, 0n, null]);
  const cs = ((ob > 0n) ? xaBeA64T2ScanCalls(irList, 0n, null, null) : null);
  const afnSec = ("(air-fn " + (xaIrSexpEsc(xaAirFnName(afn)) + ") "));
  return (afnSec + xaBeT2FmtSection(afn, tgt, ob, ec, cs));
}

/** Resolves the `i`-th destination `xloc` of a multi-dst AArch64 `l.isa` instruction. */
// local
function xaBeA64IsaDstXloc(dsts: unknown, i: unknown, locMap: unknown, vmap: unknown, fr: unknown): unknown {
  return xaBeA64VregLoc(xaAirVDstName(nth(i, dsts)), locMap, vmap, fr);
}

/** Lowers AArch64 `hvc #0` / `smc #0` (SMCCC `x0..x3` -> `x0..x3`) using frame temp slots to avoid overlaps. */
// local
function xaBeA64LowerIsaSmccc(op: unknown, dsts: unknown, args: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const d0 = xaBeA64IsaDstXloc(dsts, 0n, locMap, vmap, fr);
  const d1 = xaBeA64IsaDstXloc(dsts, 1n, locMap, vmap, fr);
  const d2 = xaBeA64IsaDstXloc(dsts, 2n, locMap, vmap, fr);
  const d3 = xaBeA64IsaDstXloc(dsts, 3n, locMap, vmap, fr);
  const t0 = xaBeA64FrTmp0(fr);
  const t1 = xaBeA64FrTmp1(fr);
  const t2 = xaBeA64FrTmp2(fr);
  const t3 = xaBeA64FrTmp3(fr);
  const __th_1 = st;
  const __th_2 = xaBeA64LoadOpGpr(nth(0n, args), 16n, locMap, vmap, fr, null, dataMap, __th_1);
  const __th_3 = xaBeA64EmitStoreOff(sym("x"), 16n, 29n, t0, 17n, __th_2);
  const __th_4 = xaBeA64LoadOpGpr(nth(1n, args), 16n, locMap, vmap, fr, null, dataMap, __th_3);
  const __th_5 = xaBeA64EmitStoreOff(sym("x"), 16n, 29n, t1, 17n, __th_4);
  const __th_6 = xaBeA64LoadOpGpr(nth(2n, args), 16n, locMap, vmap, fr, null, dataMap, __th_5);
  const __th_7 = xaBeA64EmitStoreOff(sym("x"), 16n, 29n, t2, 17n, __th_6);
  const __th_8 = xaBeA64LoadOpGpr(nth(3n, args), 16n, locMap, vmap, fr, null, dataMap, __th_7);
  const __th_9 = xaBeA64EmitStoreOff(sym("x"), 16n, 29n, t3, 17n, __th_8);
  const __th_10 = xaBeA64EmitLoadOff(sym("x"), 0n, 29n, t0, 17n, __th_9);
  const __th_11 = xaBeA64EmitLoadOff(sym("x"), 1n, 29n, t1, 17n, __th_10);
  const __th_12 = xaBeA64EmitLoadOff(sym("x"), 2n, 29n, t2, 17n, __th_11);
  const __th_13 = xaBeA64EmitLoadOff(sym("x"), 3n, 29n, t3, 17n, __th_12);
  const __th_14 = xaBeA64Emit([op, 0n], __th_13);
  const __th_15 = xaBeA64EmitStoreOff(sym("x"), 0n, 29n, t0, 17n, __th_14);
  const __th_16 = xaBeA64EmitStoreOff(sym("x"), 1n, 29n, t1, 17n, __th_15);
  const __th_17 = xaBeA64EmitStoreOff(sym("x"), 2n, 29n, t2, 17n, __th_16);
  const __th_18 = xaBeA64EmitStoreOff(sym("x"), 3n, 29n, t3, 17n, __th_17);
  const __th_19 = xaBeA64EmitLoadOff(sym("x"), 16n, 29n, t0, 17n, __th_18);
  const __th_20 = xaBeA64StoreGpr(d0, 16n, __th_19);
  const __th_21 = xaBeA64EmitLoadOff(sym("x"), 16n, 29n, t1, 17n, __th_20);
  const __th_22 = xaBeA64StoreGpr(d1, 16n, __th_21);
  const __th_23 = xaBeA64EmitLoadOff(sym("x"), 16n, 29n, t2, 17n, __th_22);
  const __th_24 = xaBeA64StoreGpr(d2, 16n, __th_23);
  const __th_25 = xaBeA64EmitLoadOff(sym("x"), 16n, 29n, t3, 17n, __th_24);
  return xaBeA64StoreGpr(d3, 16n, __th_25);
}

/**
 * Lowers privileged & ISA AArch64 `l.isa` instructions (`mrs`/`msr`, `rndr`/`rndrrs`, `hvc0`/`smc0`, `wfi`,
 * cache maintenance by VA, and explicit barriers); fails closed on non-AArch64 or disallowed sysregs.
 */
export function xaBeA64LowerIsa(ins: unknown, dsts: unknown, args: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const attrs = xaAirInstAttrs(ins);
  const ka = xaAirVGetAttr(attrs, "isa");
  const kind = (((!(ka === null)) && stringp(tail(ka))) ? tail(ka) : "");
  if (al_equal(kind, "a64-mrs")) {
    const sa = xaAirVGetAttr(attrs, "sysreg");
    const sname = (((!(sa === null)) && stringp(tail(sa))) ? tail(sa) : "");
    const sinfo = xaAirA64SysregInfo(sname);
    const _ok = (
      ((!(sinfo === null)) && (!(al_equal(nth(1n, sinfo), "wo"))))
        ? true
        : (() => { throw new Error(("xa_be_a64: disallowed mrs sysreg " + sname)); })()
    );
    const d0 = xaBeA64IsaDstXloc(dsts, 0n, locMap, vmap, fr);
    const __th_1 = st;
    const __th_2 = xaBeA64Emit([sym("mrs-sysreg"), 16n, nth(0n, sinfo)], __th_1);
    return xaBeA64StoreGpr(d0, 16n, __th_2);
  } else if (al_equal(kind, "a64-msr")) {
    const sa = xaAirVGetAttr(attrs, "sysreg");
    const sname = (((!(sa === null)) && stringp(tail(sa))) ? tail(sa) : "");
    const sinfo = xaAirA64SysregInfo(sname);
    const _ok = (
      ((!(sinfo === null)) && (!(al_equal(nth(1n, sinfo), "ro"))))
        ? true
        : (() => { throw new Error(("xa_be_a64: disallowed msr sysreg " + sname)); })()
    );
    const __th_1 = st;
    const __th_2 = xaBeA64LoadOpGpr(nth(0n, args), 16n, locMap, vmap, fr, null, dataMap, __th_1);
    return xaBeA64Emit([sym("msr-sysreg"), 16n, nth(0n, sinfo)], __th_2);
  } else if ((al_equal(kind, "a64-rndr") || al_equal(kind, "a64-rndrrs"))) {
    const d0 = xaBeA64IsaDstXloc(dsts, 0n, locMap, vmap, fr);
    const d1 = xaBeA64IsaDstXloc(dsts, 1n, locMap, vmap, fr);
    const enc = (al_equal(kind, "a64-rndr") ? 22816n : 22817n);
    const __th_1 = st;
    const __th_2 = xaBeA64Emit([sym("mrs-sysreg"), 16n, enc], __th_1);
    const __th_3 = xaBeA64Emit([sym("cset"), 17n, "ne"], __th_2);
    const __th_4 = xaBeA64StoreGpr(d1, 17n, __th_3);
    return xaBeA64StoreGpr(d0, 16n, __th_4);
  } else if (al_equal(kind, "a64-hvc0")) {
    return xaBeA64LowerIsaSmccc(sym("hvc"), dsts, args, locMap, vmap, fr, dataMap, st);
  } else if (al_equal(kind, "a64-smc0")) {
    return xaBeA64LowerIsaSmccc(sym("smc"), dsts, args, locMap, vmap, fr, dataMap, st);
  } else if (al_equal(kind, "a64-wfi")) {
    return xaBeA64Emit([sym("wfi")], st);
  } else if (al_equal(kind, "a64-dsb-sy")) {
    return xaBeA64Emit([sym("dsb-sy")], st);
  } else if (al_equal(kind, "a64-dsb-ish")) {
    return xaBeA64Emit([sym("dsb-ish")], st);
  } else if (al_equal(kind, "a64-dsb-ishst")) {
    return xaBeA64Emit([sym("dsb-ishst")], st);
  } else if (al_equal(kind, "a64-isb")) {
    return xaBeA64Emit([sym("isb")], st);
  } else if ((al_equal(kind, "a64-dc-cvac") ||
    al_equal(kind, "a64-dc-civac") ||
    al_equal(kind, "a64-dc-ivac") ||
    al_equal(kind, "a64-ic-ivau"))) {
    const mop = (al_equal(kind, "a64-dc-cvac") ? sym("dc-cvac") : (al_equal(kind, "a64-dc-civac") ? sym("dc-civac") : (al_equal(kind, "a64-dc-ivac") ? sym("dc-ivac") : sym("ic-ivau"))));
    const __th_1 = st;
    const __th_2 = xaBeA64LoadOpGpr(nth(0n, args), 16n, locMap, vmap, fr, null, dataMap, __th_1);
    return xaBeA64Emit([mop, 16n], __th_2);
  } else {
    throw new Error(("xa_be_a64: unsupported or wrong-arch l.isa kind: " + kind));
  }
}

