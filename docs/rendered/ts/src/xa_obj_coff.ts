// [Alien pure view (ts) | 149 fns, 0 structs | 2 effectful]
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

/** Return byte length of a raw section payload (list of byte ints or binary string). */
export function xaObjCoffPayloadLen(payload: unknown): unknown {
  if (stringp(payload)) {
    return al_len(payload);
  } else {
    return xaListLen(payload);
  }
}

/** Record a little-endian 32-bit inline relocation patch into byte patch-map m at offset off. */
export function xaObjCoffPatchU32(m: unknown, off: unknown, val: unknown): unknown {
  const u = ((val < 0n) ? (val + 4294967296n) : val);
  const m0 = mapPut(m, off, (u & 255n));
  const m1 = mapPut(m0, al_wrap((off + 1n)), ((u >> 8n) & 255n));
  const m2 = mapPut(m1, al_wrap((off + 2n)), ((u >> 16n) & 255n));
  return mapPut(m2, al_wrap((off + 3n)), ((u >> 24n) & 255n));
}

/** Record a little-endian 64-bit inline relocation patch into byte patch-map m at offset off. */
export function xaObjCoffPatchU64(m: unknown, off: unknown, val: unknown): unknown {
  const u = ((val < 0n) ? (val + 18446744073709551616n) : val);
  const lo = al_mod(u, 4294967296n);
  const hi = al_mod(al_div((u - lo), 4294967296n), 4294967296n);
  const m1 = xaObjCoffPatchU32(m, off, lo);
  return xaObjCoffPatchU32(m1, al_wrap((off + 4n)), hi);
}

/** Stream list-of-ints payload onto reversed byte accumulator, applying inline patches from patch-m. */
export function xaObjCoffPushListPatched(xs: unknown, i: unknown, patchM: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    const b = (patchM.has(i) ? (patchM.get(i) ?? null) : (head(xs) & 255n));
    return xaObjCoffPushListPatched(tail(xs), al_wrap((i + 1n)), patchM, cons(b, acc));
  }
}

/** Stream binary string payload onto reversed byte accumulator, applying inline patches from patch-m. */
export function xaObjCoffPushStrPatched(s: unknown, i: unknown, n: unknown, patchM: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const b = (patchM.has(i) ? (patchM.get(i) ?? null) : al_at(s, i));
    return xaObjCoffPushStrPatched(s, al_wrap((i + 1n)), n, patchM, cons(b, acc));
  }
}

/** Stream section payload (list or string) onto reversed byte accumulator with inline reloc patches applied. */
export function xaObjCoffPushPayloadPatched(payload: unknown, patchM: unknown, acc: unknown): unknown {
  if (stringp(payload)) {
    return xaObjCoffPushStrPatched(payload, 0n, al_len(payload), patchM, acc);
  } else {
    return xaObjCoffPushListPatched(payload, 0n, patchM, acc);
  }
}

/** Push an 8-byte NUL-padded ASCII section or short symbol name onto reversed byte accumulator. */
export function xaObjCoffPushName8(s: unknown, acc: unknown): unknown {
  const n = al_len(s);
  const k = ((n > 8n) ? 8n : n);
  const a1 = xaObjElfPushStrLoop(s, 0n, k, acc);
  return xaObjElfPushZeros(al_wrap((8n - k)), a1);
}

/** Intern symbol name into COFF string table if len > 8, returning (inline-p off str-rev str-off). */
export function xaObjCoffInternStr(name: unknown, strRev: unknown, strOff: unknown): unknown {
  if ((al_len(name) <= 8n)) {
    return [true, 0n, strRev, strOff];
  } else {
    const n = al_len(name);
    const s1 = cons(0n, xaObjElfPushStrLoop(name, 0n, n, strRev));
    return [null, strOff, s1, al_wrap((strOff + al_wrap((n + 1n))))];
  }
}

/** Push one 18-byte COFF symbol table entry onto reversed byte accumulator. */
export function xaObjCoffPushSym(name: unknown, val: unknown, secNum: unknown, symType: unknown, sclass: unknown, naux: unknown, strRev: unknown, strOff: unknown, acc: unknown): unknown {
  const _nchk = (
    al_truthy(xaObjSymNameValidP(name))
      ? true
      : (() => { throw new Error("xa-obj-coff-emit: symbol name must be non-empty and contain no NUL bytes"); })()
  );
  const ir = xaObjCoffInternStr(name, strRev, strOff);
  const inlineP = nth(0n, ir);
  const soff = nth(1n, ir);
  const nstrRev = nth(2n, ir);
  const nstrOff = nth(3n, ir);
  const a1 = (
    al_truthy(inlineP)
      ? xaObjCoffPushName8(name, acc)
      : xaObjElfPushU32(soff, xaObjElfPushU32(0n, acc))
  );
  const a2 = xaObjElfPushU32(val, a1);
  const a3 = xaObjElfPushU16((secNum & 65535n), a2);
  const a4 = xaObjElfPushU16(symType, a3);
  const a5 = cons((naux & 255n), cons((sclass & 255n), a4));
  return [a5, nstrRev, nstrOff];
}

/** Push one 18-byte COFF Auxiliary Section Definition record (IMAGE_AUX_SYMBOL_SECTION). */
export function xaObjCoffPushAuxSec(secLen: unknown, nrelocs: unknown, secNum: unknown, acc: unknown): unknown {
  const nr16 = ((nrelocs >= 65535n) ? 65535n : nrelocs);
  const __th_1 = acc;
  const __th_2 = xaObjElfPushU32(secLen, __th_1);
  const __th_3 = xaObjElfPushU16(nr16, __th_2);
  const __th_4 = xaObjElfPushU16(0n, __th_3);
  const __th_5 = xaObjElfPushU32(0n, __th_4);
  const __th_6 = xaObjElfPushU16(secNum, __th_5);
  return xaObjElfPushZeros(4n, __th_6);
}

/** Push one 10-byte COFF relocation entry (VirtualAddress:u32, SymbolTableIndex:u32, Type:u16). */
export function xaObjCoffPushReloc(vaddr: unknown, symIdx: unknown, rtype: unknown, acc: unknown): unknown {
  return xaObjElfPushU16(rtype, xaObjElfPushU32(symIdx, xaObjElfPushU32(vaddr, acc)));
}

/** Push a 20-byte COFF File Header (IMAGE_FILE_MACHINE_AMD64 = 0x8664, TimeDateStamp = 0). */
export function xaObjCoffPushFhdr(nsec: unknown, symOff: unknown, nsyms: unknown, acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = xaObjElfPushU16(34404n, __th_1);
  const __th_3 = xaObjElfPushU16(nsec, __th_2);
  const __th_4 = xaObjElfPushU32(0n, __th_3);
  const __th_5 = xaObjElfPushU32(symOff, __th_4);
  const __th_6 = xaObjElfPushU32(nsyms, __th_5);
  const __th_7 = xaObjElfPushU16(0n, __th_6);
  return xaObjElfPushU16(0n, __th_7);
}

/** Push a 40-byte COFF Section Header, setting IMAGE_SCN_LNK_NRELOC_OVFL when nrelocs >= 65535. */
export function xaObjCoffPushShdr(name: unknown, rawSz: unknown, rawPtr: unknown, relPtr: unknown, nrelocs: unknown, chars: unknown, acc: unknown): unknown {
  const ovflP = al_bool((nrelocs >= 65535n));
  const nr16 = (al_truthy(ovflP) ? 65535n : nrelocs);
  const ch = (al_truthy(ovflP) ? (chars + 16777216n) : chars);
  const __th_1 = acc;
  const __th_2 = xaObjCoffPushName8(name, __th_1);
  const __th_3 = xaObjElfPushU32(0n, __th_2);
  const __th_4 = xaObjElfPushU32(0n, __th_3);
  const __th_5 = xaObjElfPushU32(rawSz, __th_4);
  const __th_6 = xaObjElfPushU32(rawPtr, __th_5);
  const __th_7 = xaObjElfPushU32(relPtr, __th_6);
  const __th_8 = xaObjElfPushU32(0n, __th_7);
  const __th_9 = xaObjElfPushU16(nr16, __th_8);
  const __th_10 = xaObjElfPushU16(0n, __th_9);
  return xaObjElfPushU32(ch, __th_10);
}

/** Return true if ops-asc has any push-nonvol or alloc after a set-fpreg (making FrameRegister unsafe). */
export function xaObjCoffHasPostFpRspP(ops: unknown, seenFp: unknown): unknown {
  if ((ops === null)) {
    return null;
  } else {
    const kind = nth(0n, head(ops));
    if (al_eq(kind, sym("set-fpreg"))) {
      return xaObjCoffHasPostFpRspP(tail(ops), true);
    } else if ((al_truthy(seenFp) && (al_eq(kind, sym("push-nonvol")) || al_eq(kind, sym("alloc"))))) {
      return true;
    } else {
      return xaObjCoffHasPostFpRspP(tail(ops), seenFp);
    }
  }
}

/** Extract (frame-reg . frame-off) from ops-asc if set-fpreg is unambiguous, else (0 . 0). */
export function xaObjCoffPickFpregLoop(ops: unknown): unknown {
  if ((ops === null)) {
    return cons(0n, 0n);
  } else {
    const op = head(ops);
    if (al_eq(nth(0n, op), sym("set-fpreg"))) {
      return cons(nth(2n, op), nth(3n, op));
    } else {
      return xaObjCoffPickFpregLoop(tail(ops));
    }
  }
}

/** Determine (frame-reg . frame-off) for a function's UNWIND_INFO header. */
export function xaObjCoffPickFpreg(opsAsc: unknown): unknown {
  if (al_truthy(xaObjCoffHasPostFpRspP(opsAsc, null))) {
    return cons(0n, 0n);
  } else {
    return xaObjCoffPickFpregLoop(opsAsc);
  }
}

/** Encode one prologue op into reversed 16-bit UNWIND_CODE slot list (in execution-order slots, to be reversed). */
export function xaObjCoffEncodeUop(op: unknown, useFpP: unknown, slotsRev: unknown): unknown {
  const kind = nth(0n, op);
  const off = (nth(1n, op) & 255n);
  if (al_eq(kind, sym("push-nonvol"))) {
    const reg = (nth(2n, op) & 15n);
    return cons((off | al_wrap(((0n | al_wrap((reg << 4n))) << 8n))), slotsRev);
  } else if (al_eq(kind, sym("set-fpreg"))) {
    if (al_truthy(useFpP)) {
      return cons((off | al_wrap((3n << 8n))), slotsRev);
    } else {
      return slotsRev;
    }
  } else if (al_eq(kind, sym("alloc"))) {
    const sz = nth(2n, op);
    if ((!(numberp(sz) && (!f64p(sz)) && (sz > 0n) && (sz <= 4294967288n) && ((sz & 7n) === 0n)))) {
      throw new Error(("xa-obj-coff-emit: invalid Win64 unwind alloc size: " + al_str(sz)));
    } else if (((sz >= 8n) && (sz <= 128n))) {
      const info = al_wrap(((sz >> 3n) - 1n));
      return cons((off | al_wrap(((2n | al_wrap((info << 4n))) << 8n))), slotsRev);
    } else if ((sz <= 524280n)) {
      const s0 = (off | al_wrap((1n << 8n)));
      const s1 = (sz >> 3n);
      return cons(s1, cons(s0, slotsRev));
    } else {
      const s0 = (off | al_wrap(((1n | al_wrap((1n << 4n))) << 8n)));
      const s1 = (sz & 65535n);
      const s2 = ((sz >> 16n) & 65535n);
      return cons(s2, cons(s1, cons(s0, slotsRev)));
    }
  } else if (al_eq(kind, sym("save-xmm128"))) {
    const xmm = (nth(2n, op) & 15n);
    const disp = nth(3n, op);
    if ((!(numberp(disp) &&
      (!f64p(disp)) &&
      (disp >= 0n) &&
      (disp <= 4294967280n) &&
      ((disp & 15n) === 0n)))) {
      throw new Error(("xa-obj-coff-emit: invalid Win64 unwind save-xmm128 offset: " + al_str(disp)));
    } else {
      const scaled = (disp >> 4n);
      if ((scaled <= 65535n)) {
        const s0 = (off | al_wrap(((8n | al_wrap((xmm << 4n))) << 8n)));
        return cons(scaled, cons(s0, slotsRev));
      } else {
        const s0 = (off | al_wrap(((9n | al_wrap((xmm << 4n))) << 8n)));
        const s1 = (disp & 65535n);
        const s2 = ((disp >> 16n) & 65535n);
        return cons(s2, cons(s1, cons(s0, slotsRev)));
      }
    }
  } else {
    return slotsRev;
  }
}

/** Encode descending-offset prologue ops into forward list of 16-bit UNWIND_CODE slots. */
export function xaObjCoffEncodeUopsLoop(opsDesc: unknown, useFpP: unknown, slotsRev: unknown): unknown {
  if ((opsDesc === null)) {
    return reverse(slotsRev);
  } else {
    return xaObjCoffEncodeUopsLoop(tail(opsDesc), useFpP, xaObjCoffEncodeUop(head(opsDesc), useFpP, slotsRev));
  }
}

/** Push a list of 16-bit UNWIND_CODE slots onto reversed byte accumulator. */
export function xaObjCoffPushU16List(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaObjCoffPushU16List(tail(xs), xaObjElfPushU16(head(xs), acc));
  }
}

/** True when every prologue op of `ops` sits at an offset inside the prolog `[0, pro-sz]` (an UNWIND_CODE offset byte). */
export function xaObjCoffUopOffsOkP(ops: unknown, proSz: unknown): unknown {
  if ((ops === null)) {
    return true;
  } else if (al_truthy((() => {
    const o = nth(1n, head(ops));
    return (numberp(o) && (al_bool((o >= 0n)) && al_bool((o <= proSz))));
  })())) {
    return xaObjCoffUopOffsOkP(tail(ops), proSz);
  } else {
    return null;
  }
}

/**
 * Fail closed unless the Win64 unwind entries describe ascending, disjoint, non-empty `.text` ranges whose prolog
 * (size, op offsets and UNWIND_CODE count) fits the one-byte UNWIND_INFO fields; returns t. A corrupt entry would
 * otherwise make the OS unwinder misread every frame of that function.
 */
export function xaObjCoffCheckUnwind(entries: unknown, prevEnd: unknown, textSz: unknown): unknown {
  if ((entries === null)) {
    return true;
  } else {
    const e = head(entries);
    const st = nth(1n, e);
    const en = nth(2n, e);
    const pro = nth(3n, e);
    const ops = nth(4n, e);
    const nm = al_str(nth(0n, e));
    if ((!(numberp(st) && numberp(en) && (st >= prevEnd) && (st < en) && (en <= textSz)))) {
      throw new Error(("xa-obj-coff-emit: Win64 unwind range out of order or out of .text bounds: " + nm));
    } else if ((!(numberp(pro) &&
      (pro >= 0n) &&
      (pro <= 255n) &&
      (pro <= al_wrap((en - st))) &&
      al_truthy(xaObjCoffUopOffsOkP(ops, pro))))) {
      throw new Error(("xa-obj-coff-emit: Win64 unwind prolog exceeds UNWIND_INFO limits: " + nm));
    } else if ((xaListLen(xaObjCoffEncodeUopsLoop(reverse(ops), true, null)) > 255n)) {
      throw new Error(("xa-obj-coff-emit: Win64 unwind code count exceeds 255: " + nm));
    } else {
      return xaObjCoffCheckUnwind(tail(entries), en, textSz);
    }
  }
}

/**
 * Build .xdata bytes, .pdata bytes, and .pdata relocations from Win64 unwind entries.
 * Section symbol indices: .text = 0, .xdata = 8.
 */
export function xaObjCoffBuildUnwindLoop(entries: unknown, xrev: unknown, xoff: unknown, prev: unknown, poff: unknown, prelRev: unknown): unknown {
  if ((entries === null)) {
    return [reverse(xrev), xoff, reverse(prev), poff, reverse(prelRev)];
  } else {
    const ent = head(entries);
    const fnStart = nth(1n, ent);
    const fnEnd = nth(2n, ent);
    const proSz = nth(3n, ent);
    const opsAsc = nth(4n, ent);
    const fpPr = xaObjCoffPickFpreg(opsAsc);
    const freg = head(fpPr);
    const foff = tail(fpPr);
    const useFpP = al_bool((!(freg === 0n)));
    const slots = xaObjCoffEncodeUopsLoop(reverse(opsAsc), useFpP, null);
    const ncodes = xaListLen(slots);
    const oddP = al_bool(((ncodes & 1n) === 1n));
    const uinfoSz = al_wrap((4n + al_wrap(((al_truthy(oddP) ? al_wrap((ncodes + 1n)) : ncodes) * 2n))));
    const x1 = (() => {
      const __th_1 = xrev;
      const __th_2 = cons(1n, __th_1);
      const __th_3 = cons((proSz & 255n), __th_2);
      const __th_4 = cons((ncodes & 255n), __th_3);
      const __th_5 = cons(((freg & 15n) | al_wrap(((foff & 15n) << 4n))), __th_4);
      return xaObjCoffPushU16List(slots, __th_5);
    })();
    const x2 = (al_truthy(oddP) ? xaObjElfPushU16(0n, x1) : x1);
    const p1 = (() => {
      const __th_1 = prev;
      const __th_2 = xaObjElfPushU32(fnStart, __th_1);
      const __th_3 = xaObjElfPushU32(fnEnd, __th_2);
      return xaObjElfPushU32(xoff, __th_3);
    })();
    const __th_1 = prelRev;
    const __th_2 = cons([poff, 0n, 3n], __th_1);
    const __th_3 = cons([al_wrap((poff + 4n)), 0n, 3n], __th_2);
    const __th_4 = cons([al_wrap((poff + 8n)), 8n, 3n], __th_3);
    return xaObjCoffBuildUnwindLoop(tail(entries), x2, al_wrap((xoff + uinfoSz)), p1, al_wrap((poff + 12n)), __th_4);
  }
}

/** Map logical section symbol (text/data/bss) to COFF section number (1=.text, 3=.data, 4=.bss). */
export function xaObjCoffSecNum(sec: unknown): unknown {
  if ((al_eq(sec, sym("text")) || al_equal(sec, "text"))) {
    return 1n;
  } else if ((al_eq(sec, sym("data")) || al_equal(sec, "data"))) {
    return 3n;
  } else if ((al_eq(sec, sym("bss")) || al_equal(sec, "bss"))) {
    return 4n;
  } else {
    throw new Error(("xa-obj-coff-emit: unknown section kind: " + al_str(sec)));
  }
}

/** Map logical section symbol (text/data/bss) to its COFF section symbol table index (0, 4, 6). */
export function xaObjCoffSecSymIdx(sec: unknown): unknown {
  if ((al_eq(sec, sym("text")) || al_equal(sec, "text"))) {
    return 0n;
  } else if ((al_eq(sec, sym("data")) || al_equal(sec, "data"))) {
    return 4n;
  } else if ((al_eq(sec, sym("bss")) || al_equal(sec, "bss"))) {
    return 6n;
  } else {
    throw new Error(("xa-obj-coff-emit: unknown section kind: " + al_str(sec)));
  }
}

/** Return the byte length of logical section `sec` (text/data/bss), failing closed on unknown section kinds. */
// local
function xaObjCoffSecSz(sec: unknown, textSz: unknown, dataSz: unknown, bssSz: unknown): unknown {
  if ((al_eq(sec, sym("text")) || al_equal(sec, "text"))) {
    return textSz;
  } else if ((al_eq(sec, sym("data")) || al_equal(sec, "data"))) {
    return dataSz;
  } else if ((al_eq(sec, sym("bss")) || al_equal(sec, "bss"))) {
    return bssSz;
  } else {
    throw new Error(("xa-obj-coff-emit: unknown section kind: " + al_str(sec)));
  }
}

/** Validate defined symbol names, section kinds, offset/size bounds, and (when `dup-p`) duplicate global names. */
// local
function xaObjCoffCheckSyms(syms: unknown, textSz: unknown, dataSz: unknown, bssSz: unknown, dupP: unknown, seen: unknown): unknown {
  if ((syms === null)) {
    return seen;
  } else {
    const s = head(syms);
    const nm = xaObjSymName(s);
    const lim = xaObjCoffSecSz(xaObjSymSec(s), textSz, dataSz, bssSz);
    const off = xaObjSymOff(s);
    const sz = xaObjSymSize(s);
    if ((xaObjSymNameValidP(nm) === null)) {
      throw new Error("xa-obj-coff-emit: symbol name must be non-empty and contain no NUL bytes");
    } else if ((al_truthy(dupP) && seen.has(nm))) {
      throw new Error(("xa-obj-coff-emit: duplicate global symbol: " + nm));
    } else if (((!numberp(off)) ||
      f64p(off) ||
      (off < 0n) ||
      (off > lim) ||
      (!numberp(sz)) ||
      f64p(sz) ||
      (sz < 0n) ||
      ((off + sz) > lim))) {
      throw new Error(("xa-obj-coff-emit: symbol out of section bounds: " + nm));
    } else {
      return xaObjCoffCheckSyms(tail(syms), textSz, dataSz, bssSz, dupP, (al_truthy(dupP) ? mapPut(seen, nm, true) : seen));
    }
  }
}

/** Build a map of symbol-name -> t from global symbol definition records. */
export function xaObjCoffGlobalSet(gdefs: unknown, m: unknown): unknown {
  if ((gdefs === null)) {
    return m;
  } else {
    return xaObjCoffGlobalSet(tail(gdefs), mapPut(m, xaObjSymName(head(gdefs)), true));
  }
}

/** Index local symbol definitions (name -> (sec-sym-idx . offset)) for resolving internal relocations. */
export function xaObjCoffIndexLocals(locals: unknown, m: unknown): unknown {
  if ((locals === null)) {
    return m;
  } else {
    const s = head(locals);
    const nm = xaObjSymName(s);
    const sidx = xaObjCoffSecSymIdx(xaObjSymSec(s));
    const off = xaObjSymOff(s);
    return xaObjCoffIndexLocals(tail(locals), mapPut(m, nm, cons(sidx, off)));
  }
}

/** Filter local non-dot symbols that are not already in gset. */
export function xaObjCoffFilterLocals(locals: unknown, gset: unknown, acc: unknown): unknown {
  if ((locals === null)) {
    return reverse(acc);
  } else {
    const s = head(locals);
    const nm = xaObjSymName(s);
    if ((al_truthy(xaObjDotLblP(nm)) || gset.has(nm))) {
      return xaObjCoffFilterLocals(tail(locals), gset, acc);
    } else {
      return xaObjCoffFilterLocals(tail(locals), gset, cons(s, acc));
    }
  }
}

/** Emit symbol table entries for a list of defined symbols (locals or globals). */
export function xaObjCoffEmitDefSyms(syms: unknown, sclass: unknown, idx: unknown, strRev: unknown, strOff: unknown, acc: unknown): unknown {
  if ((syms === null)) {
    return [idx, strRev, strOff, acc];
  } else {
    const s = head(syms);
    const nm = xaObjSymName(s);
    const secn = xaObjCoffSecNum(xaObjSymSec(s));
    const off = xaObjSymOff(s);
    const kind = xaObjSymKind(s);
    const sty = ((al_eq(kind, sym("func")) || al_equal(kind, "func")) ? 32n : 0n);
    const r = xaObjCoffPushSym(nm, off, secn, sty, sclass, 0n, strRev, strOff, acc);
    return xaObjCoffEmitDefSyms(tail(syms), sclass, al_wrap((idx + 1n)), nth(1n, r), nth(2n, r), nth(0n, r));
  }
}

/** Emit symbol table entries for external undefined symbols and populate ext-idx-m (name -> sym-idx). */
export function xaObjCoffEmitExtSyms(exts: unknown, idx: unknown, extM: unknown, strRev: unknown, strOff: unknown, acc: unknown): unknown {
  if ((exts === null)) {
    return [idx, extM, strRev, strOff, acc];
  } else {
    const nm = head(exts);
    if (extM.has(nm)) {
      return xaObjCoffEmitExtSyms(tail(exts), idx, extM, strRev, strOff, acc);
    } else {
      const r = xaObjCoffPushSym(nm, 0n, 0n, 0n, 2n, 0n, strRev, strOff, acc);
      return xaObjCoffEmitExtSyms(tail(exts), al_wrap((idx + 1n)), mapPut(extM, nm, idx), nth(1n, r), nth(2n, r), nth(0n, r));
    }
  }
}

/** Validate that an inline COFF REL32 addend fits in signed 32-bit range [-2^31, 2^31-1], failing closed on overflow. */
// local
function xaObjCoffChkRel32(val: unknown, sname: unknown): unknown {
  if ((numberp(val) && (!f64p(val)) && (val >= -2147483648n) && (val <= 2147483647n))) {
    return val;
  } else {
    throw new Error(("xa-obj-coff-emit: 32-bit relocation addend out of range for " + (al_str(sname) + (": " + al_str(val)))));
  }
}

/** Resolve .text relocations into (relocs . patch-map) for inline COFF REL32* patching. */
export function xaObjCoffProcTrelocs(trelocs: unknown, textSz: unknown, localM: unknown, extM: unknown, patchM: unknown, acc: unknown): unknown {
  if ((trelocs === null)) {
    return cons(reverse(acc), patchM);
  } else {
    const r = head(trelocs);
    const off = xaObjTrOff(r);
    const skind = xaObjTrSkind(r);
    const sname = xaObjTrSname(r);
    const addend = xaObjTrAddend(r);
    const nextoff = xaObjTrNextoff(r);
    const delta = ((nextoff > off) ? al_wrap((nextoff - off)) : 4n);
    const trailing = al_wrap((delta - 4n));
    if (((off < 0n) || ((off + 4n) > textSz))) {
      throw new Error(("xa-obj-coff-emit: .text reloc offset out of bounds: " + al_str(off)));
    } else if (((trailing < 0n) || (trailing > 5n))) {
      throw new Error(("xa-obj-coff-emit: unsupported COFF REL32 trailing byte count: " + al_str(trailing)));
    } else {
      const rtype = al_wrap((4n + trailing));
      if ((al_eq(skind, sym("ext")) || al_equal(skind, "ext"))) {
        const sidx = (extM.get(sname) ?? null);
        if ((sidx === null)) {
          throw new Error(("xa-obj-coff-emit: undefined external symbol: " + sname));
        } else {
          const a32 = xaObjCoffChkRel32(addend, sname);
          const pm1 = ((!(a32 === 0n)) ? xaObjCoffPatchU32(patchM, off, a32) : patchM);
          return xaObjCoffProcTrelocs(tail(trelocs), textSz, localM, extM, pm1, cons([off, sidx, rtype], acc));
        }
      } else {
        const hit = (localM.get(sname) ?? null);
        if ((hit === null)) {
          throw new Error(("xa-obj-coff-emit: undefined local symbol: " + sname));
        } else {
          const sidx = head(hit);
          const want = xaObjCoffSecSymIdx(skind);
          if ((!(sidx === want))) {
            throw new Error(("xa-obj-coff-emit: section mismatch for local symbol: " + sname));
          } else {
            const inl = xaObjCoffChkRel32((tail(hit) + addend), sname);
            const pm1 = xaObjCoffPatchU32(patchM, off, inl);
            return xaObjCoffProcTrelocs(tail(trelocs), textSz, localM, extM, pm1, cons([off, sidx, rtype], acc));
          }
        }
      }
    }
  }
}

/** Resolve .data 64-bit relocations into (relocs . patch-map) for inline COFF ADDR64 patching. */
export function xaObjCoffProcDrelocs(drelocs: unknown, dataSz: unknown, localM: unknown, extM: unknown, patchM: unknown, acc: unknown): unknown {
  if ((drelocs === null)) {
    return cons(reverse(acc), patchM);
  } else {
    const r = head(drelocs);
    const off = xaObjDrOff(r);
    const skind = xaObjDrSkind(r);
    const sname = xaObjDrSname(r);
    const addend = xaObjDrAddend(r);
    if (((off < 0n) || ((off + 8n) > dataSz))) {
      throw new Error(("xa-obj-coff-emit: .data reloc offset out of bounds: " + al_str(off)));
    } else if ((al_eq(skind, sym("ext")) || al_equal(skind, "ext"))) {
      const sidx = (extM.get(sname) ?? null);
      if ((sidx === null)) {
        throw new Error(("xa-obj-coff-emit: undefined external .data symbol: " + sname));
      } else {
        const pm1 = xaObjCoffPatchU64(patchM, off, addend);
        return xaObjCoffProcDrelocs(tail(drelocs), dataSz, localM, extM, pm1, cons([off, sidx, 1n], acc));
      }
    } else {
      const hit = (localM.get(sname) ?? null);
      if ((hit === null)) {
        throw new Error(("xa-obj-coff-emit: undefined local .data symbol: " + sname));
      } else {
        const sidx = head(hit);
        const want = xaObjCoffSecSymIdx(skind);
        if ((!(sidx === want))) {
          throw new Error(("xa-obj-coff-emit: section mismatch for local .data symbol: " + sname));
        } else {
          const inl = (tail(hit) + addend);
          const pm1 = xaObjCoffPatchU64(patchM, off, inl);
          return xaObjCoffProcDrelocs(tail(drelocs), dataSz, localM, extM, pm1, cons([off, sidx, 1n], acc));
        }
      }
    }
  }
}

/** Emit a COFF relocation table (prepending NRELOC_OVFL sentinel when count >= 65535). */
export function xaObjCoffPushRelocsLoop(rels: unknown, acc: unknown): unknown {
  if ((rels === null)) {
    return acc;
  } else {
    const r = head(rels);
    return xaObjCoffPushRelocsLoop(tail(rels), xaObjCoffPushReloc(nth(0n, r), nth(1n, r), nth(2n, r), acc));
  }
}

/** Emit a full COFF section relocation table with NRELOC_OVFL support. */
export function xaObjCoffPushRelocTbl(rels: unknown, nrels: unknown, acc: unknown): unknown {
  const a1 = ((nrels >= 65535n) ? xaObjCoffPushReloc(al_wrap((nrels + 1n)), 0n, 0n, acc) : acc);
  return xaObjCoffPushRelocsLoop(rels, a1);
}

/** Return total byte size of a COFF relocation table (including optional NRELOC_OVFL sentinel). */
export function xaObjCoffRelocTblSz(nrels: unknown): unknown {
  if ((nrels === 0n)) {
    return 0n;
  } else {
    return al_wrap((((nrels >= 65535n) ? al_wrap((nrels + 1n)) : nrels) * 10n));
  }
}

/**
 * Emit a complete PE/COFF AMD64 .obj byte list from an already-pruned x86-64 ObjBundle and optional DWARF 4 section
 * list `dsecs`. Keeps `.text`, `.rdata`, `.data`, `.bss`, `.xdata`, and `.pdata` section bytes identical whether
 * `dsecs` is nil or not.
 */
// local
function xaObjCoffEmitWithDsecs(bundle: unknown, dsecs: unknown): unknown {
  const textPayload = xaObjBText(bundle);
  const textSz = xaObjCoffPayloadLen(textPayload);
  const dataPayload = xaObjBData(bundle);
  const dataSz = xaObjCoffPayloadLen(dataPayload);
  const bssSz = xaObjBBss(bundle);
  const _schk = (
    ((!numberp(bssSz)) ||
      (bssSz < 0n) ||
      (textSz > 2147483647n) ||
      (dataSz > 2147483647n) ||
      (bssSz > 2147483647n))
      ? (() => { throw new Error("xa-obj-coff-emit: section size out of 32-bit COFF range"); })()
      : true
  );
  const trelocsIn = xaObjBTrelocs(bundle);
  const drelocsIn = xaObjBDrelocs(bundle);
  const localsIn = xaObjBLocals(bundle);
  const globalsIn = xaObjBGlobals(bundle);
  const extsIn = xaObjBExts(bundle);
  const unwIn = ((xaListLen(bundle) > 15n) ? nth(15n, bundle) : null);
  const _ = xaObjCoffCheckUnwind(unwIn, 0n, textSz);
  const unwRes = xaObjCoffBuildUnwindLoop(unwIn, null, 0n, null, 0n, null);
  const xdataBytes = nth(0n, unwRes);
  const xdataSz = nth(1n, unwRes);
  const pdataBytes = nth(2n, unwRes);
  const pdataSz = nth(3n, unwRes);
  const prelocs = nth(4n, unwRes);
  const npRels = xaListLen(prelocs);
  const ndw = xaListLen(dsecs);
  const nsec = al_wrap((6n + ndw));
  const _lchk = xaObjCoffCheckSyms(localsIn, textSz, dataSz, bssSz, null, new Map());
  const gset = xaObjCoffCheckSyms(globalsIn, textSz, dataSz, bssSz, true, new Map());
  const localM = xaObjCoffIndexLocals(localsIn, new Map());
  const flocals = xaObjCoffFilterLocals(localsIn, gset, null);
  const ntRels = xaListLen(trelocsIn);
  const ndRels = xaListLen(drelocsIn);
  const sr0 = xaObjCoffPushSym(".text", 0n, 1n, 0n, 3n, 1n, null, 4n, null);
  const sa0 = xaObjCoffPushAuxSec(textSz, ntRels, 1n, nth(0n, sr0));
  const sr1 = xaObjCoffPushSym(".rdata", 0n, 2n, 0n, 3n, 1n, nth(1n, sr0), nth(2n, sr0), sa0);
  const sa1 = xaObjCoffPushAuxSec(0n, 0n, 2n, nth(0n, sr1));
  const sr2 = xaObjCoffPushSym(".data", 0n, 3n, 0n, 3n, 1n, nth(1n, sr1), nth(2n, sr1), sa1);
  const sa2 = xaObjCoffPushAuxSec(dataSz, ndRels, 3n, nth(0n, sr2));
  const sr3 = xaObjCoffPushSym(".bss", 0n, 4n, 0n, 3n, 1n, nth(1n, sr2), nth(2n, sr2), sa2);
  const sa3 = xaObjCoffPushAuxSec(bssSz, 0n, 4n, nth(0n, sr3));
  const sr4 = xaObjCoffPushSym(".xdata", 0n, 5n, 0n, 3n, 1n, nth(1n, sr3), nth(2n, sr3), sa3);
  const sa4 = xaObjCoffPushAuxSec(xdataSz, 0n, 5n, nth(0n, sr4));
  const sr5 = xaObjCoffPushSym(".pdata", 0n, 6n, 0n, 3n, 1n, nth(1n, sr4), nth(2n, sr4), sa4);
  const sa5 = xaObjCoffPushAuxSec(pdataSz, npRels, 6n, nth(0n, sr5));
  const sdw = xaObjCoffPushDwSyms(dsecs, 7n, nth(1n, sr5), nth(2n, sr5), sa5, null);
  const dwShnames = nth(3n, sdw);
  const srf = xaObjCoffPushSym("@feat.00", 0n, -1n, 0n, 3n, 0n, nth(0n, sdw), nth(1n, sdw), nth(2n, sdw));
  const sl = xaObjCoffEmitDefSyms(flocals, 3n, al_wrap((13n + al_wrap((2n * ndw)))), nth(1n, srf), nth(2n, srf), nth(0n, srf));
  const sg = xaObjCoffEmitDefSyms(globalsIn, 2n, nth(0n, sl), nth(1n, sl), nth(2n, sl), nth(3n, sl));
  const se = xaObjCoffEmitExtSyms(extsIn, nth(0n, sg), new Map(), nth(1n, sg), nth(2n, sg), nth(3n, sg));
  const nsyms = nth(0n, se);
  const extM = nth(1n, se);
  const strRev = nth(2n, se);
  const strSz = nth(3n, se);
  const symBytes = reverse(nth(4n, se));
  const trPair = xaObjCoffProcTrelocs(trelocsIn, textSz, localM, extM, new Map(), null);
  const trelocs = head(trPair);
  const tpatchM = tail(trPair);
  const drPair = xaObjCoffProcDrelocs(drelocsIn, dataSz, localM, extM, new Map(), null);
  const drelocs = head(drPair);
  const dpatchM = tail(drPair);
  const hdrEnd = al_wrap((20n + al_wrap((nsec * 40n))));
  const textPtr = ((textSz > 0n) ? hdrEnd : 0n);
  const afterText = al_wrap((hdrEnd + textSz));
  const trelPtr = ((ntRels > 0n) ? afterText : 0n);
  const afterTrel = al_wrap((afterText + xaObjCoffRelocTblSz(ntRels)));
  const dataOff = xaObjElfAlign(afterTrel, 4n);
  const padData = al_wrap((dataOff - afterTrel));
  const dataPtr = ((dataSz > 0n) ? dataOff : 0n);
  const afterData = al_wrap((dataOff + dataSz));
  const drelPtr = ((ndRels > 0n) ? afterData : 0n);
  const afterDrel = al_wrap((afterData + xaObjCoffRelocTblSz(ndRels)));
  const xdataOff = xaObjElfAlign(afterDrel, 4n);
  const padXdata = al_wrap((xdataOff - afterDrel));
  const xdataPtr = ((xdataSz > 0n) ? xdataOff : 0n);
  const afterXdata = al_wrap((xdataOff + xdataSz));
  const pdataOff = xaObjElfAlign(afterXdata, 4n);
  const padPdata = al_wrap((pdataOff - afterXdata));
  const pdataPtr = ((pdataSz > 0n) ? pdataOff : 0n);
  const afterPdata = al_wrap((pdataOff + pdataSz));
  const prelPtr = ((npRels > 0n) ? afterPdata : 0n);
  const afterPrel = al_wrap((afterPdata + xaObjCoffRelocTblSz(npRels)));
  const dwLayRes = xaObjCoffLayoutDw(dsecs, afterPrel, null);
  const symPtr = head(dwLayRes);
  const _ochk = (
    ((symPtr > 4294967295n) || (strSz > 4294967295n) || (nsyms > 4294967295n))
      ? (() => { throw new Error("xa-obj-coff-emit: COFF symbol/string table offset exceeds 32-bit limit"); })()
      : true
  );
  const dwLays = tail(dwLayRes);
  const outRev = (() => {
    const __th_1 = null;
    const __th_2 = xaObjCoffPushFhdr(nsec, symPtr, nsyms, __th_1);
    const __th_3 = xaObjCoffPushShdr(".text", textSz, textPtr, trelPtr, ntRels, 1615855648n, __th_2);
    const __th_4 = xaObjCoffPushShdr(".rdata", 0n, 0n, 0n, 0n, 1077936192n, __th_3);
    const __th_5 = xaObjCoffPushShdr(".data", dataSz, dataPtr, drelPtr, ndRels, 3226468416n, __th_4);
    const __th_6 = xaObjCoffPushShdr(".bss", bssSz, 0n, 0n, 0n, 3226468480n, __th_5);
    const __th_7 = xaObjCoffPushShdr(".xdata", xdataSz, xdataPtr, 0n, 0n, 1076887616n, __th_6);
    const __th_8 = xaObjCoffPushShdr(".pdata", pdataSz, pdataPtr, prelPtr, npRels, 1076887616n, __th_7);
    const __th_9 = xaObjCoffPushDwShdrs(dwShnames, dwLays, __th_8);
    const __th_10 = xaObjCoffPushPayloadPatched(textPayload, tpatchM, __th_9);
    const __th_11 = xaObjCoffPushRelocTbl(trelocs, ntRels, __th_10);
    const __th_12 = xaObjElfPushZeros(padData, __th_11);
    const __th_13 = xaObjCoffPushPayloadPatched(dataPayload, dpatchM, __th_12);
    const __th_14 = xaObjCoffPushRelocTbl(drelocs, ndRels, __th_13);
    const __th_15 = xaObjElfPushZeros(padXdata, __th_14);
    const __th_16 = xaObjElfPushBytesList(xdataBytes, __th_15);
    const __th_17 = xaObjElfPushZeros(padPdata, __th_16);
    const __th_18 = xaObjElfPushBytesList(pdataBytes, __th_17);
    const __th_19 = xaObjCoffPushRelocTbl(prelocs, npRels, __th_18);
    const __th_20 = xaObjCoffPushDwBodies(dsecs, dwLays, __th_19);
    const __th_21 = xaObjElfPushBytesList(symBytes, __th_20);
    const __th_22 = xaObjElfPushU32(strSz, __th_21);
    return xaObjElfPushBytesList(reverse(strRev), __th_22);
  })();
  return reverse(outRev);
}

/** Emit a complete PE/COFF AMD64 .obj byte list from an x86-64 ObjBundle (with optional 16th unwind field). */
export function xaObjCoffEmit(bundle0: unknown): unknown {
  const b = xaObjPruneBssBundle(bundle0);
  return xaObjCoffEmitWithDsecs(b, xaObjLeafCoffDsecs(b, null));
}

/**
 * Win64-safe `xa_qs_chk` / `xa_qs_slow` / `xa_qs_fix` routines (forward IR): pure user-space x86-64 with
 * `lock cmpxchg` + `pause` spinwait, zero `gs:` TLS accesses, zero Linux syscalls, preserving RFLAGS and every
 * register. Both `xa_qs_chk` and `xa_qs_slow` open with `push rbp; mov rbp, rsp` (which leaves RFLAGS untouched)
 * so the SEH unwind collector emits exact `SET_FPREG` + `PUSH_NONVOL` records; `xa_qs_fix` is a frameless leaf.
 */
export function xaObjCoffQsRoutinesIr(): unknown {
  const pushfq = bytesByte(156n);
  const popfq = bytesByte(157n);
  const a0 = xaAsm(
    null,
    label("xa_qs_chk"),
    push(5n),
    movRr(5n, 4n),
    ascii(pushfq),
    push(0n),
    movRrip(0n, "xa_qs_state"),
    testRr(0n, 0n),
    jcc("e", ".Lxa_qs_call_slow"),
    label(".Lxa_qs_ret"),
    pop(0n),
    ascii(popfq),
    pop(5n),
    ret(),
    label(".Lxa_qs_call_slow"),
    call("xa_qs_slow"),
    jmp(".Lxa_qs_ret"),
    label("xa_qs_slow"),
    push(5n),
    movRr(5n, 4n),
    push(3n),
    push(6n),
    push(7n),
    push(1n),
    push(2n),
    push(8n),
    push(9n),
    push(10n),
    push(11n),
    leaRip(3n, "xa_qs_state"),
    label(".Lxa_qs_retry"),
    movRm(0n, 3n, 0n),
    testRr(0n, 0n),
    jcc("ne", ".Lxa_qs_out"),
    movRi(0n, 0n),
    movRi(1n, 1n),
    lockCmpxchgMr(3n, 8n, 1n),
    jcc("ne", ".Lxa_qs_spin"),
    movRm(0n, 3n, 0n),
    testRr(0n, 0n),
    jcc("ne", ".Lxa_qs_unlock"),
    call("xa_qs_fix"),
    movRi(0n, 1n),
    movMr(3n, 0n, 0n),
    label(".Lxa_qs_unlock"),
    movRi(0n, 0n),
    movMr(3n, 8n, 0n),
    jmp(".Lxa_qs_out"),
    label(".Lxa_qs_spin"),
    pause(),
    jmp(".Lxa_qs_retry"),
    label(".Lxa_qs_out"),
    pop(11n),
    pop(10n),
    pop(9n),
    pop(8n),
    pop(2n),
    pop(1n),
    pop(7n),
    pop(6n),
    pop(3n),
    pop(5n),
    ret()
  );
  return xaQsFixIr(a0);
}

/**
 * Emit Win64 `xa_init_program` plus lazy 8B/cell global-DAG static quote data (`xqp_all`, `.bss` `xa_qs_cells`)
 * and `xa_qs_chk`/`xa_qs_slow`/`xa_qs_fix`, returning `(modf init-ir qs-data)` (zero overhead when no static quotes).
 */
export function xaObjCoffInitProgramIrQs(cmod: unknown, topFn: unknown, tcR15P: unknown): unknown {
  const qmod0 = cons(null, cons(null, tail(tail(cmod))));
  const sq = (al_truthy(xaCmodSandboxP(qmod0)) ? null : xaQsStaticQuos(reverse(xaCmodXcmquos(qmod0)), null));
  if ((sq === null)) {
    const ipr = xaObjX64InitProgramIrOpts(cmod, topFn, tcR15P);
    return [head(ipr), tail(ipr), null];
  } else {
    const st0 = [qmod0, new Map(), null, 0n, new Map(), null, 0n, new Map(), new Map(), null, 0n];
    const ir = xaQsImagesLoop(sq, null, st0);
    const st1 = al_at(ir, 1n);
    const qmod1 = al_at(st1, 0n);
    const ncells = al_at(st1, 10n);
    const eager = xaQsEagerQuos(reverse(xaCmodXcmquos(qmod1)), xaQsQidSet(sq, new Map()), null);
    const ipr = xaObjX64InitProgramIrFor(qmod1, eager, topFn, tcR15P);
    const packed = bytesConcat(reverse(al_at(st1, 9n)));
    const qsd = xaQsData(al_at(ir, 0n), al_at(st1, 5n), reverse(al_at(st1, 2n)), packed, ncells, qmod1);
    return [head(ipr), xaAppendFast(tail(ipr), xaObjCoffQsRoutinesIr()), qsd];
  }
}

/** Convert a section payload (binary string or list of byte ints) to a binary string. */
// local
function xaObjCoffAsStr(payload: unknown): unknown {
  if (stringp(payload)) {
    return payload;
  } else {
    return xaDwcBytes(reverse(payload));
  }
}

/** Map logical DWARF relocation target symbol to its COFF section symbol table index (sections 7..14 = syms 12..26). */
// local
function xaObjCoffDwTargetSym(k: unknown): unknown {
  if (al_eq(k, sym("text"))) {
    return 0n;
  } else if (al_eq(k, sym("abbrev"))) {
    return 12n;
  } else if (al_eq(k, sym("info"))) {
    return 14n;
  } else if (al_eq(k, sym("line"))) {
    return 16n;
  } else if (al_eq(k, sym("ranges"))) {
    return 18n;
  } else if (al_eq(k, sym("frame"))) {
    return 22n;
  } else if (al_eq(k, sym("loc"))) {
    return 24n;
  } else if (al_eq(k, sym("str"))) {
    return 26n;
  } else {
    throw new Error(("xa-obj-coff-emit-dbg: unknown DWARF reloc target: " + al_str(k)));
  }
}

/**
 * Convert DWARF relocs `(off ty tgt addend)` into `(coff-rels . patch-map)` using ADDR64 (1) and SECREL (11),
 * failing closed if a relocation type is unknown or its patched bytes fall outside `[0, sec-sz]`.
 */
// local
function xaObjCoffProcDwRels(rels: unknown, secSz: unknown, patchM: unknown, acc: unknown): unknown {
  if ((rels === null)) {
    return cons(reverse(acc), patchM);
  } else {
    const r = head(rels);
    const off = nth(0n, r);
    const ty = nth(1n, r);
    const sidx = xaObjCoffDwTargetSym(nth(2n, r));
    const add = nth(3n, r);
    const w = ((ty === 1n) ? 8n : ((ty === 10n) ? 4n : (() => { throw new Error(("xa-obj-coff-emit-dbg: unsupported DWARF reloc type: " + al_str(ty))); })()));
    const _bchk = (
      (numberp(off) && (off >= 0n) && (off <= al_wrap((secSz - w))))
        ? true
        : (() => { throw new Error(("xa-obj-coff-emit-dbg: DWARF reloc offset out of bounds: " + al_str(off))); })()
    );
    const rtype = ((ty === 1n) ? 1n : 11n);
    const pm1 = ((ty === 1n) ? xaObjCoffPatchU64(patchM, off, add) : xaObjCoffPatchU32(patchM, off, add));
    return xaObjCoffProcDwRels(tail(rels), secSz, pm1, cons([off, sidx, rtype], acc));
  }
}

/** Public entry point for validating and lowering DWARF relocations `(off ty tgt addend)` against section size `sec-sz`. */
export function xaObjCoffDwRelsCheck(rels: unknown, secSz: unknown): unknown {
  return xaObjCoffProcDwRels(rels, secSz, new Map(), null);
}

/**
 * Build all 8 DWARF 4 section records for Win64 COFF from assembled `.text`/`.data`, ObjBundle symbols, `-g` spec
 * and optional `extra` (`#(xdbg-tbl dctx funs ftypes)` for locals, statement lines, inlined frames and structs).
 * Returns a list of 8 records `(name payload patch-map relocs align-chars)` for `.debug_abbrev`..`.debug_str`.
 */
// local
/** @caps (!fs-ro !try) */
function xaObjCoffBuildDwarf(textS: unknown, dataS: unknown, locals: unknown, globals: unknown, dbg: unknown, extra: unknown): unknown {
  const bs = xaDwoMBundleSyms(append(locals, globals), dataS, new Map(), new Map(), null);
  const lmap = al_at(bs, 0n);
  const usrcs = nth(1n, dbg);
  const rsrcs = nth(2n, dbg);
  const sc = xaDwScanSources(usrcs);
  const ctx = [
    lmap,
    al_at(bs, 1n),
    xaDwLamOwners(al_at(bs, 2n), new Map()),
    al_at(sc, 0n),
    al_at(sc, 1n),
    xaDwScanRtSources(rsrcs, 1n, new Map(), null),
    al_wrap((al_len(rsrcs) + 1n))
  ];
  const fs = xaDwFillLines(xaDwFnRecords(xaDwcIsort(mapKeys(lmap)), al_len(textS), ctx, null), al_at(sc, 2n));
  const ufs = xaDwFilterUser(fs, true, null);
  const rfs = xaDwFilterUser(fs, null, null);
  const disp = xaDwDisplay(dbg);
  const ex = xaDwoBuildExtra(ufs, textS, sc, extra, null, null, xaDwScanStructs(usrcs));
  const uss = head(ex);
  const uext = tail(ex);
  const locS = (vecp(uext) ? al_at(uext, 4n) : "");
  const l1 = xaDwoLine(ufs, al_at(disp, 1n), uss, 0n);
  const l1b = xaDwoBytes(l1);
  const l2 = xaDwoLine(rfs, append(al_at(disp, 3n), ["<alien-runtime>"]), null, al_len(l1b));
  const lineS = (l1b + xaDwoBytes(l2));
  const rg1 = xaDwRanges(xaDwoRelRuns(ufs), null);
  const rgS = (rg1 + xaDwRanges(xaDwoRelRuns(rfs), null));
  const i1 = xaDwoCuInfo(
    ufs,
    ((al_at(disp, 1n) === null) ? "<unknown>" : head(al_at(disp, 1n))),
    al_at(disp, 0n),
    0n,
    0n,
    0n,
    uext,
    xaDwStrtabNew()
  );
  const i1b = al_at(i1, 0n);
  const i2 = xaDwoCuInfo(
    rfs,
    "<alien-runtime>",
    al_at(disp, 2n),
    al_len(rg1),
    al_len(l1b),
    al_len(i1b),
    null,
    al_at(i1, 1n)
  );
  const infoS = (i1b + al_at(i2, 0n));
  const strS = xaDwStrtabBytes(al_at(i2, 1n));
  const a1 = xaDwoAranges(xaDwRuns(ufs, 0n, null, null), 0n, 0n);
  const a1b = xaDwoBytes(a1);
  const a2 = xaDwoAranges(xaDwRuns(rfs, 0n, null, null), al_len(i1b), al_len(a1b));
  const arS = (a1b + xaDwoBytes(a2));
  const fr = xaDwcDebugFrame(textS, 0n, xaDwCfiFuncs(fs, 0n, null), null);
  const frS = al_at(fr, 0n);
  const ir = xaObjCoffProcDwRels(append(al_at(i1, 2n), al_at(i2, 2n)), al_len(infoS), new Map(), null);
  const lr = xaObjCoffProcDwRels(append(tail(l1), tail(l2)), al_len(lineS), new Map(), null);
  const ar = xaObjCoffProcDwRels(append(tail(a1), tail(a2)), al_len(arS), new Map(), null);
  const frr = xaObjCoffProcDwRels(xaDwoFrameRel(al_at(fr, 3n), null), al_len(frS), new Map(), null);
  const c1 = 1108344896n;
  const c8 = 1111490624n;
  return [
    [".debug_abbrev", xaDwAbbrev(), new Map(), null, c1],
    [".debug_info", infoS, tail(ir), head(ir), c1],
    [".debug_line", lineS, tail(lr), head(lr), c1],
    [".debug_ranges", rgS, new Map(), null, c1],
    [".debug_aranges", arS, tail(ar), head(ar), c1],
    [".debug_frame", frS, tail(frr), head(frr), c8],
    [".debug_loc", locS, new Map(), null, c1],
    [".debug_str", strS, new Map(), null, c1]
  ];
}

/**
 * Emit COFF section + aux symbol entries for DWARF sections `dsecs` from section number `secn`, returning
 * `(str-rev str-off acc shdr-names)` with inline names for <= 8 bytes or `"/<str-table-offset>"` for > 8 bytes.
 */
// local
function xaObjCoffPushDwSyms(dsecs: unknown, secn: unknown, strRev: unknown, strOff: unknown, acc: unknown, namesRev: unknown): unknown {
  if ((dsecs === null)) {
    return [strRev, strOff, acc, reverse(namesRev)];
  } else {
    const ds = head(dsecs);
    const nm = nth(0n, ds);
    const sz = al_len(nth(1n, ds));
    const nr = xaListLen(nth(3n, ds));
    const shname = ((al_len(nm) <= 8n) ? nm : ("/" + al_str(strOff)));
    const _nchk = (
      (al_len(shname) <= 8n)
        ? true
        : (() => { throw new Error(("xa-obj-coff-emit-dbg: COFF /offset section name exceeds 8 bytes: " + shname)); })()
    );
    const sr = xaObjCoffPushSym(nm, 0n, secn, 0n, 3n, 1n, strRev, strOff, acc);
    const sa = xaObjCoffPushAuxSec(sz, nr, secn, nth(0n, sr));
    return xaObjCoffPushDwSyms(tail(dsecs), al_wrap((secn + 1n)), nth(1n, sr), nth(2n, sr), sa, cons(shname, namesRev));
  }
}

/** Compute `(file-off raw-ptr rel-ptr nrels pad)` layout tuples for DWARF sections `dsecs` starting at `pos`. */
// local
function xaObjCoffLayoutDw(dsecs: unknown, pos: unknown, acc: unknown): unknown {
  if ((dsecs === null)) {
    return cons(pos, reverse(acc));
  } else {
    const ds = head(dsecs);
    const sz = al_len(nth(1n, ds));
    const nr = xaListLen(nth(3n, ds));
    const al = ((nth(4n, ds) === 1111490624n) ? 8n : 4n);
    const off = xaObjElfAlign(pos, al);
    const pad = al_wrap((off - pos));
    const rptr = ((sz > 0n) ? off : 0n);
    const afterD = al_wrap((off + sz));
    const relPtr = ((nr > 0n) ? afterD : 0n);
    const relSz = xaObjCoffRelocTblSz(nr);
    return xaObjCoffLayoutDw(tail(dsecs), al_wrap((afterD + relSz)), cons([sz, rptr, relPtr, nr, pad, nth(4n, ds)], acc));
  }
}

/** Push 40-byte COFF section headers for DWARF sections using their `/offset` string-table names. */
// local
function xaObjCoffPushDwShdrs(names: unknown, lays: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    const l = head(lays);
    return xaObjCoffPushDwShdrs(tail(names), tail(lays), xaObjCoffPushShdr(head(names), nth(0n, l), nth(1n, l), nth(2n, l), nth(3n, l), nth(5n, l), acc));
  }
}

/** Push raw payloads (with inline reloc patches) and relocation tables for DWARF sections `dsecs`. */
// local
function xaObjCoffPushDwBodies(dsecs: unknown, lays: unknown, acc: unknown): unknown {
  if ((dsecs === null)) {
    return acc;
  } else {
    const ds = head(dsecs);
    const l = head(lays);
    const __th_1 = acc;
    const __th_2 = xaObjElfPushZeros(nth(4n, l), __th_1);
    const __th_3 = xaObjCoffPushPayloadPatched(nth(1n, ds), nth(2n, ds), __th_2);
    const __th_4 = xaObjCoffPushRelocTbl(nth(3n, ds), nth(3n, l), __th_3);
    return xaObjCoffPushDwBodies(tail(dsecs), tail(lays), __th_4);
  }
}

/**
 * Emit a PE/COFF AMD64 .obj byte list with DWARF 4 debug sections (`.debug_abbrev`..`.debug_str`) and 0-byte
 * `.text`/`.data`/`.bss`/`.xdata`/`.pdata` section drift vs `xa-obj-coff-emit`.
 */
/** @caps (!fs-ro !try) */
export function xaObjCoffEmitDbg(bundle0: unknown, dbg: unknown, extra: unknown): unknown {
  const bundle = xaObjPruneBssBundle(bundle0);
  const dsecs = xaObjCoffBuildDwarf(xaObjCoffAsStr(xaObjBText(bundle)), xaObjCoffAsStr(xaObjBData(bundle)), xaObjBLocals(bundle), xaObjBGlobals(bundle), dbg, extra);
  return xaObjCoffEmitWithDsecs(bundle, xaObjLeafCoffDsecs(bundle, dsecs));
}

/** True when any FFI parameter descriptor in `params` has C type `"f64"`. */
export function xaBeLeafHasF64P(params: unknown): unknown {
  if ((params === null)) {
    return null;
  } else if (al_equal(xaBeX64ParamFty(head(params)), "f64")) {
    return true;
  } else {
    return xaBeLeafHasF64P(tail(params));
  }
}

/** Count GPR (integer/pointer/bool) and FPR (`f64`) parameters in `params`, returning `(ngpr . nfpr)`. */
export function xaBeLeafCountRegs(params: unknown, ng: unknown, nf: unknown): unknown {
  if ((params === null)) {
    return cons(ng, nf);
  } else if (al_equal(xaBeX64ParamFty(head(params)), "f64")) {
    return xaBeLeafCountRegs(tail(params), ng, al_wrap((nf + 1n)));
  } else {
    return xaBeLeafCountRegs(tail(params), al_wrap((ng + 1n)), nf);
  }
}

/** True when AIR operand `o` is `(var name)`. */
export function xaBeLeafOpVarP(o: unknown): unknown {
  return (pairp(o) && (al_eq(head(o), sym("var")) && (pairp(tail(o)) && stringp(nth(1n, o)))));
}

/** True when AIR operand `o` is `(imm-i v)`. */
export function xaBeLeafOpImmiP(o: unknown, v: unknown): unknown {
  return (pairp(o) && (al_eq(head(o), sym("imm-i")) && al_equal(nth(1n, o), v)));
}

/** True when AIR operand `o` is `(imm-type ty)`. */
export function xaBeLeafOpTyP(o: unknown, ty: unknown): unknown {
  return (pairp(o) && (al_eq(head(o), sym("imm-type")) && al_equal(al_str(nth(1n, o)), ty)));
}

/** SysV x86-64 volatile-only RA target for compiling register-only leaf clones (zero callee-saved registers). */
export function xaBeX64LeafRaTgtSysv(): unknown {
  return xaAirRaMkTarget(
    "x86-64",
    null,
    null,
    ["rax", "rcx", "rdx", "rsi", "rdi", "r8", "r9", "r10"],
    [
      "xmm0",
      "xmm1",
      "xmm2",
      "xmm3",
      "xmm4",
      "xmm5",
      "xmm6",
      "xmm7",
      "xmm8",
      "xmm9",
      "xmm10",
      "xmm11",
      "xmm12",
      "xmm13",
      "xmm14"
    ],
    null,
    ["rbx", "rbp", "rsp", "r12", "r13", "r14", "r15"],
    ["r11", "xmm15"],
    8n,
    ["rdi", "rsi", "rdx", "rcx", "r8", "r9"],
    ["rax", "rdx", "rcx", "r8"]
  );
}

/** Win64 x86-64 volatile-only RA target for compiling register-only leaf clones (zero rdi/rsi/rbx/rbp/r12..r15/xmm6..15). */
export function xaBeX64LeafRaTgtWin64(): unknown {
  return xaAirRaMkTarget(
    "x86-64",
    null,
    null,
    ["rax", "rcx", "rdx", "r8", "r9", "r10"],
    ["xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5"],
    null,
    ["rbx", "rbp", "rsp", "rsi", "rdi", "r12", "r13", "r14", "r15"],
    ["r11"],
    8n,
    ["rcx", "rdx", "r8", "r9"],
    ["rax", "rdx", "rcx", "r8"]
  );
}

/** Check an x86-64 export-c signature against target ABI limits: Win64 <= 4 positional args, SysV <= 6 GPR + <= 8 XMM. */
export function xaBeX64LeafSigOkTdP(params: unknown, retTy: unknown, win64P: unknown, gi: unknown, fi: unknown): unknown {
  if ((params === null)) {
    return xaBeX64LeafInP(retTy, ["i64", "int", "bool", "void", "f64"]);
  } else {
    const fty = xaBeX64ParamFty(head(params));
    if (al_equal(fty, "f64")) {
      if (al_truthy((al_truthy(win64P) ? al_bool((al_wrap((gi + fi)) < 4n)) : al_bool((fi < 8n))))) {
        return xaBeX64LeafSigOkTdP(tail(params), retTy, win64P, gi, al_wrap((fi + 1n)));
      } else {
        return null;
      }
    } else if ((al_truthy(xaBeX64LeafIntFtyP(fty)) || al_equal(fty, "bool"))) {
      if (al_truthy((al_truthy(win64P) ? al_bool((al_wrap((gi + fi)) < 4n)) : al_bool((gi < 6n))))) {
        return xaBeX64LeafSigOkTdP(tail(params), retTy, win64P, al_wrap((gi + 1n)), fi);
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Return the argument GPRs holding tagged fixnums after leaf-entry packing and tagging (skipping `f64` params). */
export function xaBeX64LeafFixRegsTd(params: unknown, regs: unknown, gi: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return acc;
  } else {
    const fty = xaBeX64ParamFty(head(params));
    if (al_equal(fty, "f64")) {
      return xaBeX64LeafFixRegsTd(tail(params), regs, gi, acc);
    } else if (al_truthy(xaBeX64LeafIntFtyP(fty))) {
      return xaBeX64LeafFixRegsTd(tail(params), regs, al_wrap((gi + 1n)), cons(nth(gi, regs), acc));
    } else {
      return xaBeX64LeafFixRegsTd(tail(params), regs, al_wrap((gi + 1n)), acc);
    }
  }
}

/** Count `i64`/`int` parameters in `params` for 61-bit range-check bias amortization. */
export function xaBeX64LeafCntI64(params: unknown, n: unknown): unknown {
  if ((params === null)) {
    return n;
  } else {
    const fty = xaBeX64ParamFty(head(params));
    return xaBeX64LeafCntI64(tail(params), ((al_equal(fty, "i64") || al_equal(fty, "int")) ? al_wrap((n + 1n)) : n));
  }
}

/**
 * Range-check integer/pointer arguments into `r11` without modifying any C argument GPR or XMM register.
 * On Win64, slot `pos` is in `(rcx rdx r8 r9)`; on SysV, integer slot `gi` is in `(rdi rsi rdx rcx r8 r9)`.
 */
export function xaBeX64LeafChkLoopTd(params: unknown, pos: unknown, gi: unknown, win64P: unknown, useBias: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return acc;
  } else {
    const fty = xaBeX64ParamFty(head(params));
    if (al_equal(fty, "f64")) {
      return xaBeX64LeafChkLoopTd(tail(params), al_wrap((pos + 1n)), gi, win64P, useBias, acc);
    } else {
      const reg = (al_truthy(win64P) ? nth(pos, [1n, 2n, 8n, 9n]) : nth(gi, [7n, 6n, 2n, 1n, 8n, 9n]));
      if ((al_truthy(useBias) && (al_equal(fty, "i64") || al_equal(fty, "int")))) {
        const __th_1 = acc;
        const __th_2 = cons([148n, 0n, reg, 10n, 0n, 0n], __th_1);
        const __th_3 = cons([35n, 0n, 61n], __th_2);
        const __th_4 = cons([25n, 11n, 0n], __th_3);
        return xaBeX64LeafChkLoopTd(tail(params), al_wrap((pos + 1n)), al_wrap((gi + 1n)), win64P, useBias, __th_4);
      } else if ((al_equal(fty, "i64") || al_equal(fty, "int"))) {
        const __th_1 = acc;
        const __th_2 = cons([1n, 0n, reg], __th_1);
        const __th_3 = cons([34n, 0n, 3n], __th_2);
        const __th_4 = cons([36n, 0n, 3n], __th_3);
        const __th_5 = cons([27n, 0n, reg], __th_4);
        const __th_6 = cons([25n, 11n, 0n], __th_5);
        return xaBeX64LeafChkLoopTd(tail(params), al_wrap((pos + 1n)), al_wrap((gi + 1n)), win64P, useBias, __th_6);
      } else if ((al_equal(fty, "u64") || al_equal(fty, "c-ptr") || al_equal(fty, "leaf-ptr56"))) {
        const __th_1 = acc;
        const __th_2 = cons([1n, 0n, reg], __th_1);
        const __th_3 = cons([35n, 0n, (al_equal(fty, "leaf-ptr56") ? 56n : 60n)], __th_2);
        const __th_4 = cons([25n, 11n, 0n], __th_3);
        return xaBeX64LeafChkLoopTd(tail(params), al_wrap((pos + 1n)), al_wrap((gi + 1n)), win64P, useBias, __th_4);
      } else {
        return xaBeX64LeafChkLoopTd(tail(params), al_wrap((pos + 1n)), al_wrap((gi + 1n)), win64P, useBias, acc);
      }
    }
  }
}

/** Count total non-f64 (GPR) parameters in `params`. */
// local
function xaBeX64LeafCntGpr(params: unknown, n: unknown): unknown {
  if ((params === null)) {
    return n;
  } else {
    return xaBeX64LeafCntGpr(tail(params), (al_equal(xaBeX64ParamFty(head(params)), "f64") ? n : al_wrap((n + 1n))));
  }
}

/**
 * Fast SysV path for 2..5 GPR params with >=2 `i64`/`int` args: accumulate `(arg + 2^60)` via OR into `rax`
 * (using unused volatile `r9`) and perform ONE `shr rax, 61; or r11, rax` instead of N serial shifts.
 */
// local
function xaBeX64LeafChkI64OrLoop(params: unknown, gi: unknown, seenI64: unknown, acc: unknown): unknown {
  if ((params === null)) {
    if (al_truthy(seenI64)) {
      return cons([25n, 11n, 0n], cons([35n, 0n, 61n], acc));
    } else {
      return acc;
    }
  } else {
    const fty = xaBeX64ParamFty(head(params));
    if (al_equal(fty, "f64")) {
      return xaBeX64LeafChkI64OrLoop(tail(params), gi, seenI64, acc);
    } else {
      const reg = nth(gi, [7n, 6n, 2n, 1n, 8n, 9n]);
      if ((al_equal(fty, "i64") || al_equal(fty, "int"))) {
        const a1 = (
          al_truthy(seenI64)
            ? cons([25n, 0n, 9n], cons([148n, 9n, reg, 10n, 0n, 0n], acc))
            : cons([148n, 0n, reg, 10n, 0n, 0n], acc)
        );
        return xaBeX64LeafChkI64OrLoop(tail(params), al_wrap((gi + 1n)), true, a1);
      } else if ((al_equal(fty, "u64") || al_equal(fty, "c-ptr") || al_equal(fty, "leaf-ptr56"))) {
        const a1 = cons(
          [25n, 11n, 9n],
          cons([35n, 9n, (al_equal(fty, "leaf-ptr56") ? 56n : 60n)], cons([1n, 9n, reg], acc))
        );
        return xaBeX64LeafChkI64OrLoop(tail(params), al_wrap((gi + 1n)), seenI64, a1);
      } else {
        return xaBeX64LeafChkI64OrLoop(tail(params), al_wrap((gi + 1n)), seenI64, acc);
      }
    }
  }
}

/** Emit non-negative fast-filter `((a0 | a1 | ...) >>> 60)` OR'd into `r11` (leaves `rax` = top nibble, `r11` = guard | top nibble). */
// local
function xaBeX64LeafChkNnLoop(params: unknown, gi: unknown, seen: unknown, acc: unknown): unknown {
  if ((params === null)) {
    if (al_truthy(seen)) {
      return cons([25n, 11n, 0n], cons([35n, 0n, 60n], acc));
    } else {
      return acc;
    }
  } else {
    const fty = xaBeX64ParamFty(head(params));
    if (al_equal(fty, "f64")) {
      return xaBeX64LeafChkNnLoop(tail(params), gi, seen, acc);
    } else {
      const reg = nth(gi, [7n, 6n, 2n, 1n, 8n, 9n]);
      const a1 = (al_truthy(seen) ? cons([25n, 0n, reg], acc) : cons([1n, 0n, reg], acc));
      return xaBeX64LeafChkNnLoop(tail(params), al_wrap((gi + 1n)), true, a1);
    }
  }
}

/** Emit fast non-negative 60-bit filter `(a0 | a1 | ...) >>> 60` into `rax` and OR into `r11` onto `acc`. */
export function xaBeX64LeafChkNnArgs(params: unknown, acc: unknown): unknown {
  return xaBeX64LeafChkNnLoop(params, 0n, null, acc);
}

/** Emit `(a0 | a1 | ...) >>> 60` into `rax` (sets ZF iff all integer params are in `[0, 2^60-1]`). */
export function xaBeX64LeafNnTestRax(params: unknown, gi: unknown, seen: unknown, acc: unknown): unknown {
  if ((params === null)) {
    if (al_truthy(seen)) {
      return cons([35n, 0n, 60n], acc);
    } else {
      return acc;
    }
  } else {
    const fty = xaBeX64ParamFty(head(params));
    if (al_equal(fty, "f64")) {
      return xaBeX64LeafNnTestRax(tail(params), gi, seen, acc);
    } else {
      const reg = nth(gi, [7n, 6n, 2n, 1n, 8n, 9n]);
      const a1 = (al_truthy(seen) ? cons([25n, 0n, reg], acc) : cons([1n, 0n, reg], acc));
      return xaBeX64LeafNnTestRax(tail(params), al_wrap((gi + 1n)), true, a1);
    }
  }
}

/** Emit target-aware 61-bit range checks for all integer/pointer params onto reversed accumulator `acc`. */
export function xaBeX64LeafChkArgsTd(params: unknown, win64P: unknown, acc: unknown): unknown {
  const ni64 = xaBeX64LeafCntI64(params, 0n);
  const useBias = al_bool((ni64 >= 2n));
  const a0 = (al_truthy(useBias) ? cons([4n, 10n, 1152921504606846976n], acc) : acc);
  if ((al_truthy(useBias) && (!al_truthy(win64P)) && (xaBeX64LeafCntGpr(params, 0n) <= 5n))) {
    return xaBeX64LeafChkI64OrLoop(params, 0n, null, a0);
  } else {
    return xaBeX64LeafChkLoopTd(params, 0n, 0n, win64P, useBias, a0);
  }
}

/**
 * Pack Win64 positional arguments (`pos -> gi` for GPRs, `pos -> fi` for XMMs; always `gi <= pos` and `fi <= pos` so
 * ascending order is cycle-free) and tag integer/bool scalars in place for both SysV and Win64 leaf entries.
 */
export function xaBeX64LeafTagArgsTd(params: unknown, pos: unknown, gi: unknown, fi: unknown, win64P: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return acc;
  } else {
    const fty = xaBeX64ParamFty(head(params));
    if (al_equal(fty, "f64")) {
      const a1 = ((al_truthy(win64P) && (!(fi === pos))) ? cons([94n, fi, pos], acc) : acc);
      return xaBeX64LeafTagArgsTd(tail(params), al_wrap((pos + 1n)), gi, al_wrap((fi + 1n)), win64P, a1);
    } else {
      const src = (al_truthy(win64P) ? nth(pos, [1n, 2n, 8n, 9n]) : nth(gi, [7n, 6n, 2n, 1n, 8n, 9n]));
      const reg = (al_truthy(win64P) ? nth(gi, [1n, 2n, 8n, 9n]) : src);
      const a0 = ((!(reg === src)) ? cons([1n, reg, src], acc) : acc);
      const a1 = ((al_equal(fty, "i64") ||
        al_equal(fty, "int") ||
        al_equal(fty, "u64") ||
        al_equal(fty, "c-ptr") ||
        al_equal(fty, "leaf-ptr56")) ? cons([34n, reg, 3n], a0) : (al_equal(fty, "leaf-raw64") ? a0 : (al_equal(fty, "leaf-rawbool") ? (() => {
        const __th_1 = a0;
        const __th_2 = cons([141n, reg], __th_1);
        const __th_3 = cons([28n, reg, reg], __th_2);
        const __th_4 = cons([140n, "ne", reg], __th_3);
        return cons([141n, reg], __th_4);
      })() : (al_equal(fty, "i32") ? cons([34n, reg, 3n], cons([145n, 32n, reg, reg], a0)) : (al_equal(fty, "u32") ? cons([34n, reg, 3n], cons([56n, reg, reg], a0)) : (al_equal(fty, "bool") ? (() => {
        const __th_1 = a0;
        const __th_2 = cons([141n, reg], __th_1);
        const __th_3 = cons([28n, reg, reg], __th_2);
        const __th_4 = cons([4n, 11n, 7n], __th_3);
        const __th_5 = cons([16n, 10n, "rt_val_t"], __th_4);
        const __th_6 = cons([76n, "ne", 11n, 10n], __th_5);
        return cons([1n, reg, 11n], __th_6);
      })() : (() => { throw new Error(("xa-be-x64-leaf-tag-args-td: unsupported type: " + fty)); })()))))));
      return xaBeX64LeafTagArgsTd(tail(params), al_wrap((pos + 1n)), al_wrap((gi + 1n)), fi, win64P, a1);
    }
  }
}

/**
 * Emit a target-aware x86-64 `--lib` leaf-entry trampoline (Linux SysV, Android `tc-r15`, or Win64 COFF) in the
 * three-symbol layout: frameless `c-sym`, then `xa_lf_fast_<c-sym>` and `xa_lf_slow_<c-sym>` (local non-dot labels;
 * on Win64 `xa-obj-x64-collect-unwind` gives the framed slow path exact `.pdata`/`.xdata`).
 * The SysV v2 slow arm (`gs:` or `tc-r15`) already clears ffi-last-err with balanced rt_lib_err_active accounting.
 * Representation tags (nil for the int-only paths) pick each argument's entry check and packing.
 */
export function xaBeX64LeafEmitTrampTd(cSym: unknown, alienFn: unknown, params: unknown, retTy: unknown, onErr: unknown, clone: unknown, td: unknown): unknown {
  return xaBeX64LeafEmitTrampTags(cSym, alienFn, params, retTy, onErr, clone, td, null);
}

/** Tag-aware x86-64 `--lib` leaf-entry trampoline (see `xa-be-x64-leaf-emit-tramp-td`). */
export function xaBeX64LeafEmitTrampTags(cSym: unknown, alienFn: unknown, params: unknown, retTy: unknown, onErr: unknown, clone: unknown, td: unknown, tags: unknown): unknown {
  const eps = xaBeLeafEntryParams(params, tags);
  const win64P = ((!(td === null)) ? xaTgtWin64AbiP(td) : null);
  const tcR15P = ((!(td === null)) ? xaTgtTcR15P(td) : null);
  const lSlow = xaBeLeafSlowLbl(cSym);
  const slow0 = (
    al_truthy(win64P)
      ? xaBeX64EmitExportCTrampWin64Err(cSym, alienFn, params, retTy, onErr)
      : xaBeX64EmitExportCTrampSysvV2Err(cSym, alienFn, params, retTy, tcR15P, onErr)
  );
  const g0 = (() => {
    const __th_1 = [[0n, cSym]];
    const __th_2 = cons([16n, 11n, "rt_lib_init_state"], __th_1);
    const __th_3 = cons([33n, 11n, 1n], __th_2);
    const __th_4 = cons([16n, 10n, "rt_lib_err_active"], __th_3);
    const __th_5 = cons([25n, 11n, 10n], __th_4);
    const __th_6 = cons([16n, 10n, "rt_lib_init_errbuf"], __th_5);
    const __th_7 = cons([31n, 10n, 255n], __th_6);
    return cons([25n, 11n, 10n], __th_7);
  })();
  const g1 = cons([5n, "ne", lSlow], xaBeX64LeafChkArgsTd(eps, win64P, g0));
  const g2 = xaBeX64LeafTagArgsTd(eps, 0n, 0n, 0n, win64P, g1);
  if (al_equal(head(slow0), [0n, cSym])) {
    return xaRevPrepend(
      g2,
      cons([0n, xaBeLeafFastLbl(cSym)], xaAppendFast(clone, cons([0n, lSlow], tail(slow0))))
    );
  } else {
    throw new Error(("xa-be-x64-leaf-emit-tramp-td: general trampoline must start at its C symbol: " + cSym));
  }
}

/**
 * Build the verified register-only leaf body clone of export d (target label flbl) from idx for td as
 * `(clone . tags)` (tags nil for the int-only paths, the representation tags of a unified AIR-L clone otherwise), or
 * nil. Unified clones holding a `(trap "leaf_bail")` decline here: lowering it needs the explicit internal clone
 * context of the framed Tier-2 codegen (Section 3.5), never the `no-tc` attribute alone.
 */
export function xaBeX64LeafCloneTryTags(d: unknown, flbl: unknown, idx: unknown, td: unknown): unknown {
  const params = xaFfiExpParams(d);
  const retTy = al_str(xaFfiExpRet(d));
  const cSym = xaFfiExpCSym(d);
  const win64P = ((!(td === null)) ? xaTgtWin64AbiP(td) : null);
  const hit = (idx.get(flbl) ?? null);
  const hasF64 = (al_equal(retTy, "f64") ? true : xaBeLeafHasF64P(params));
  const nameOk = (
    pairp(hit)
      ? (
        al_truthy(xaBeX64LeafSigOkTdP(params, retTy, win64P, 0n, 0n))
          ? al_equal(stringDowncase(al_str(xaAirFnName(head(hit)))), stringDowncase(al_str(xaFfiExpAlienFn(d))))
          : null
      )
      : null
  );
  if ((!al_truthy(nameOk))) {
    return null;
  } else if (al_truthy(hasF64)) {
    const u = xaBeLeafUnboxAirTags(head(hit), params, retTy);
    const cl = (
      ((u === null) || al_truthy(xaBeLeafFnHasBailP(head(u))))
        ? null
        : xaBeX64LeafCompileCloneTags(head(u), flbl, cSym, params, tail(u), win64P, td)
    );
    if ((cl === null)) {
      return null;
    } else {
      return cons(cl, tail(u));
    }
  } else if ((al_truthy(win64P) && al_truthy(xaBeX64LeafAirOkP(head(hit), params, retTy)))) {
    const cl = xaBeX64LeafCompileClone(head(hit), flbl, cSym, params, retTy, win64P, td);
    if ((cl === null)) {
      return null;
    } else {
      return cons(cl, null);
    }
  } else if (((!al_truthy(win64P)) && al_truthy(xaBeX64LeafAirOkP(head(hit), params, retTy)))) {
    const cl = xaBeX64LeafCloneIrOpts(
      tail(hit),
      flbl,
      (".Lleaf_" + cSym),
      (".Llf_" + (cSym + "_")),
      xaBeX64LeafFixRegs(params, 0n, null),
      retTy,
      null
    );
    if ((cl === null)) {
      return null;
    } else {
      return cons(cl, null);
    }
  } else {
    return null;
  }
}

/**
 * Legacy clone entry (shared freestanding trampolines pack arguments without representation tags): a unified clone
 * is returned only when every tag packs identically there.
 */
export function xaBeX64LeafCloneTry(d: unknown, flbl: unknown, idx: unknown, td: unknown): unknown {
  const r = xaBeX64LeafCloneTryTags(d, flbl, idx, td);
  if ((pairp(r) && al_truthy(xaBeLeafLegacyTagsP(tail(r))))) {
    return head(r);
  } else {
    return null;
  }
}

/**
 * Build the leaf-entry trampoline of export d (target label flbl) from idx for target td, or nil when proofs decline.
 * Every eligible `--lib` export (int-only, f64, mixed, c-ptr, u64, bool) goes through the unified AIR-L pipeline and
 * the three-symbol layout; there is no separate int-only path.
 */
export function xaBeX64LeafTrampTry(d: unknown, flbl: unknown, idx: unknown, td: unknown): unknown {
  const u = xaBeX64LeafUTry(d, flbl, idx, td);
  if ((u === null)) {
    return null;
  } else {
    return xaBeX64LeafEmitTramp3(
      xaFfiExpCSym(d),
      flbl,
      xaFfiExpParams(d),
      al_str(xaFfiExpRet(d)),
      xaFfiExpOnError(d),
      u,
      td,
      al_vec_ref(u, 4n)
    );
  }
}

/**
 * Compile a unified AIR-L clone with MIR `ret-conv = nil` (the converted value is already in rax/xmm0) and the
 * tagged-argument registers taken from the representation tags.
 */
export function xaBeX64LeafCompileCloneTags(lfn: unknown, flbl: unknown, cSym: unknown, params: unknown, tags: unknown, win64P: unknown, td: unknown): unknown {
  const raTgt = (al_truthy(win64P) ? xaBeX64LeafRaTgtWin64() : xaBeX64LeafRaTgtSysv());
  const fm = mapPut(new Map(), xaAirFnName(lfn), [flbl, ""]);
  const cr = xaBeX64CompileFnRaSvTdNhr(
    lfn,
    fm,
    new Map(),
    xaCmodNew(),
    null,
    true,
    raTgt,
    new Map(),
    td,
    null,
    null
  );
  if ((al_truthy(xaAirErrP(cr)) || (!(xaCmodXcmdata(nth(1n, tail(cr))) === null)))) {
    return null;
  } else {
    return xaBeX64LeafCloneIrOpts(
      nth(0n, tail(cr)),
      flbl,
      (".Lleaf_" + cSym),
      (".Llf_" + (cSym + "_")),
      xaBeX64LeafFixRegsTags(xaBeLeafEntryParams(params, tags), (al_truthy(win64P) ? [1n, 2n, 8n, 9n] : [7n, 6n, 2n, 1n, 8n, 9n]), 0n, null),
      xaBeLeafCloneRetTy(lfn),
      win64P
    );
  }
}

/** Argument GPRs holding tagged fixnums after tag-aware entry packing (skipping `f64` params). */
export function xaBeX64LeafFixRegsTags(eps: unknown, regs: unknown, gi: unknown, acc: unknown): unknown {
  if ((eps === null)) {
    return acc;
  } else {
    const fty = xaBeX64ParamFty(head(eps));
    if (al_equal(fty, "f64")) {
      return xaBeX64LeafFixRegsTags(tail(eps), regs, gi, acc);
    } else if (al_truthy(xaBeLeafTaggedFtyP(fty))) {
      return xaBeX64LeafFixRegsTags(tail(eps), regs, al_wrap((gi + 1n)), cons(nth(gi, regs), acc));
    } else {
      return xaBeX64LeafFixRegsTags(tail(eps), regs, al_wrap((gi + 1n)), acc);
    }
  }
}

/** True when x86-64 MIR instruction `ins` unconditionally defines GPR `r` without reading `r` first. */
export function xaBeX64LeafPureDefP(ins: unknown, r: unknown): unknown {
  const op = head(ins);
  if (al_equal(op, 145n)) {
    return (al_equal(nth(2n, ins), r) && al_bool((!(al_equal(nth(3n, ins), r)))));
  } else if ((!(al_equal(nth(1n, ins), r)))) {
    return null;
  } else if (al_truthy(xaBeX64LeafInP(op, [4n, 16n, 80n]))) {
    return true;
  } else if (al_truthy(xaBeX64LeafInP(op, [1n, 2n, 14n, 38n, 56n, 77n, 135n, 143n, 245n]))) {
    return al_bool((!(al_equal(nth(2n, ins), r))));
  } else if (al_truthy(xaBeX64LeafInP(op, [40n, 42n, 44n, 120n, 148n, 187n, 246n, 247n]))) {
    return (al_bool((!(al_equal(nth(2n, ins), r)))) && al_bool((!(al_equal(nth(3n, ins), r)))));
  } else if (al_truthy(xaBeX64LeafInP(op, [27n, 163n]))) {
    return al_equal(nth(2n, ins), r);
  } else {
    return null;
  }
}

/** Tail-recursive worklist walk proving GPR `r` is never read before being defined on any path in `wl`. */
export function xaBeX64LeafR11DeadWl(wl: unknown, r: unknown, tails: unknown, seen: unknown): unknown {
  if ((wl === null)) {
    return true;
  } else {
    const xs = head(wl);
    const rest = tail(wl);
    if ((xs === null)) {
      return xaBeX64LeafR11DeadWl(rest, r, tails, seen);
    } else if ((!pairp(head(xs)))) {
      return null;
    } else if (al_equal(head(head(xs)), 21n)) {
      if (al_truthy(xaBeX64LeafInP(r, [0n, 1n, 2n, 8n]))) {
        return null;
      } else {
        return xaBeX64LeafR11DeadWl(rest, r, tails, seen);
      }
    } else if (al_equal(head(head(xs)), 0n)) {
      const l = nth(1n, head(xs));
      if (seen.has(l)) {
        return xaBeX64LeafR11DeadWl(rest, r, tails, seen);
      } else {
        return xaBeX64LeafR11DeadWl(cons(tail(xs), rest), r, tails, mapPut(seen, l, true));
      }
    } else if (al_truthy(xaBeX64LeafInP(head(head(xs)), [7n, 8n]))) {
      const tgt = nth(1n, head(xs));
      if (seen.has(tgt)) {
        return xaBeX64LeafR11DeadWl(rest, r, tails, seen);
      } else if (tails.has(tgt)) {
        return xaBeX64LeafR11DeadWl(cons((tails.get(tgt) ?? null), rest), r, tails, mapPut(seen, tgt, true));
      } else {
        return null;
      }
    } else if (al_truthy(xaBeX64LeafInP(head(head(xs)), [5n, 6n]))) {
      const tgt = nth(2n, head(xs));
      if (seen.has(tgt)) {
        return xaBeX64LeafR11DeadWl(cons(tail(xs), rest), r, tails, seen);
      } else if (tails.has(tgt)) {
        return xaBeX64LeafR11DeadWl(cons(tail(xs), cons((tails.get(tgt) ?? null), rest)), r, tails, mapPut(seen, tgt, true));
      } else {
        return null;
      }
    } else if (al_truthy(xaBeX64LeafPureDefP(head(xs), r))) {
      return xaBeX64LeafR11DeadWl(rest, r, tails, seen);
    } else if (al_truthy(xaBeX64LeafReadsRegP(head(xs), r))) {
      return null;
    } else {
      return xaBeX64LeafR11DeadWl(cons(tail(xs), rest), r, tails, seen);
    }
  }
}

/** Prove GPR `r` (specifically `r11` after a dropped entry stack guard) is never read before being defined on any path. */
export function xaBeX64LeafR11DeadP(xs: unknown, r: unknown, tails: unknown, seen: unknown): unknown {
  return xaBeX64LeafR11DeadWl([xs], r, tails, seen);
}

/**
 * Compile an unboxed, untagged, or Win64-volatile AIR-L leaf candidate `lfn` into x86-64 MIR and verify/clone it; nil on reject.
 * When `untag-p` is true, parameter registers hold raw untagged `i64` values, so `fixr` MUST be `nil` (never strip user `test r, 7`).
 */
export function xaBeX64LeafCompileCloneOpts(lfn: unknown, flbl: unknown, cSym: unknown, params: unknown, retTy: unknown, win64P: unknown, td: unknown, untagP: unknown): unknown {
  const raTgt = (al_truthy(win64P) ? xaBeX64LeafRaTgtWin64() : xaBeX64LeafRaTgtSysv());
  const fm = mapPut(new Map(), xaAirFnName(lfn), [flbl, ""]);
  const cr = xaBeX64CompileFnRaSvTdNhr(
    lfn,
    fm,
    new Map(),
    xaCmodNew(),
    null,
    true,
    raTgt,
    new Map(),
    td,
    null,
    null
  );
  if (al_truthy(xaAirErrP(cr))) {
    return null;
  } else {
    const pl = tail(cr);
    const ir = nth(0n, pl);
    const cmOut = nth(1n, pl);
    if ((!(xaCmodXcmdata(cmOut) === null))) {
      return null;
    } else {
      return xaBeX64LeafCloneIrOpts(
        ir,
        flbl,
        (".Lleaf_" + cSym),
        (".Llf_" + (cSym + "_")),
        (
          al_truthy(untagP)
            ? null
            : xaBeX64LeafFixRegsTd(params, (al_truthy(win64P) ? [1n, 2n, 8n, 9n] : [7n, 6n, 2n, 1n, 8n, 9n]), 0n, null)
        ),
        retTy,
        win64P
      );
    }
  }
}

/** Compile an unboxed or Win64-volatile AIR-L leaf candidate `lfn` into x86-64 MIR and verify/clone it; nil on reject. */
export function xaBeX64LeafCompileClone(lfn: unknown, flbl: unknown, cSym: unknown, params: unknown, retTy: unknown, win64P: unknown, td: unknown): unknown {
  return xaBeX64LeafCompileCloneOpts(lfn, flbl, cSym, params, retTy, win64P, td, null);
}

/** AAPCS64 volatile-only RA target for compiling register-only `f64` leaf clones (zero x18..x30 or d8..d15). */
export function xaBeA64LeafRaTgt(): unknown {
  return xaAirRaMkTarget(
    "aarch64",
    null,
    null,
    [
      "x0",
      "x1",
      "x2",
      "x3",
      "x4",
      "x5",
      "x6",
      "x7",
      "x8",
      "x9",
      "x10",
      "x11",
      "x12",
      "x13",
      "x14",
      "x15"
    ],
    [
      "d0",
      "d1",
      "d2",
      "d3",
      "d4",
      "d5",
      "d6",
      "d7",
      "d16",
      "d17",
      "d18",
      "d19",
      "d20",
      "d21",
      "d22",
      "d23",
      "d24",
      "d25",
      "d26",
      "d27",
      "d28",
      "d29"
    ],
    null,
    [
      "x18",
      "x19",
      "x20",
      "x21",
      "x22",
      "x23",
      "x24",
      "x25",
      "x26",
      "x27",
      "x28",
      "x29",
      "x30",
      "sp",
      "d8",
      "d9",
      "d10",
      "d11",
      "d12",
      "d13",
      "d14",
      "d15"
    ],
    ["x16", "x17"],
    16n,
    ["x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"],
    ["x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"]
  );
}

/**
 * Compile an unboxed or untagged AArch64 AIR-L leaf candidate `lfn` and verify/clone it; returns nil on any rejection.
 * When `untag-p` is true, parameter registers hold raw untagged `i64` values, so `fixr` MUST be `nil` (never strip user `tst xN, #7`).
 */
export function xaBeA64LeafCompileCloneOpts(lfn: unknown, flbl: unknown, cSym: unknown, ps: unknown, rt: unknown, untagP: unknown): unknown {
  const fm = mapPut(new Map(), xaAirFnName(lfn), [flbl, ""]);
  const cr = xaBeA64CompileFnWithTgtSvNhr(
    lfn,
    fm,
    new Map(),
    xaCmodNew(),
    null,
    true,
    xaBeA64LeafRaTgt(),
    new Map(),
    null
  );
  if (al_truthy(xaAirErrP(cr))) {
    return null;
  } else {
    const pl = tail(cr);
    const ir = nth(0n, pl);
    const cmOut = nth(1n, pl);
    const rc = xaBeLeafCountRegs(ps, 0n, 0n);
    if ((!(xaCmodXcmdata(cmOut) === null))) {
      return null;
    } else {
      return xaBeA64LeafCloneFp(
        ir,
        flbl,
        cSym,
        (al_truthy(untagP) ? null : xaBeA64LeafFixRegs(ps, 0n, null)),
        head(rc),
        tail(rc),
        rt
      );
    }
  }
}

/** Compile an unboxed AArch64 AIR-L leaf candidate `lfn` and verify/clone it; returns nil on any rejection. */
export function xaBeA64LeafCompileClone(lfn: unknown, flbl: unknown, cSym: unknown, ps: unknown, rt: unknown): unknown {
  return xaBeA64LeafCompileCloneOpts(lfn, flbl, cSym, ps, rt, null);
}

/** Compile a unified AArch64 AIR-L clone with `ret-conv = nil` and tag-derived tagged-argument registers. */
export function xaBeA64LeafCompileCloneTags(lfn: unknown, flbl: unknown, cSym: unknown, ps: unknown, tags: unknown): unknown {
  const fm = mapPut(new Map(), xaAirFnName(lfn), [flbl, ""]);
  const cr = xaBeA64CompileFnWithTgtSvNhr(
    lfn,
    fm,
    new Map(),
    xaCmodNew(),
    null,
    true,
    xaBeA64LeafRaTgt(),
    new Map(),
    null
  );
  const rc = xaBeLeafCountRegs(ps, 0n, 0n);
  if ((al_truthy(xaAirErrP(cr)) || (!(xaCmodXcmdata(nth(1n, tail(cr))) === null)))) {
    return null;
  } else {
    return xaBeA64LeafCloneFp(
      nth(0n, tail(cr)),
      flbl,
      cSym,
      xaBeA64LeafFixRegs(xaBeLeafEntryParams(ps, tags), 0n, null),
      head(rc),
      tail(rc),
      xaBeLeafCloneRetTy(lfn)
    );
  }
}

/** True when every FFI parameter in `params` is a 61-bit range-checked `i64`/`int`. */
// local
function xaBeLeafUtParamsI64P(params: unknown): unknown {
  if ((params === null)) {
    return true;
  } else if (al_truthy((() => {
    const fty = xaBeX64ParamFty(head(params));
    return (al_equal(fty, "i64") || al_equal(fty, "int"));
  })())) {
    return xaBeLeafUtParamsI64P(tail(params));
  } else {
    return null;
  }
}

/** Divide tagged multiple-of-8 integer constant `k` by 8 if `k` is a multiple of 8 and `k/8` fits in signed 60 bits. */
// local
function xaBeLeafUtDiv8(k: unknown): unknown {
  if ((numberp(k) && (!f64p(k)) && (al_mod(k, 8n) === 0n))) {
    const q = al_div(k, 8n);
    if (((q >= -1152921504606846976n) && (q <= 1152921504606846975n))) {
      return q;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Peel linear single-pred entry fixnum guards from `bid`; returns `(list body-bid rev-alias-pairs)`. */
export function xaBeLeafUtPeel(bid: unknown, blks: unknown, blkidx: unknown, ic: unknown, seen: unknown, left: unknown, aliases: unknown): unknown {
  if (((left <= 0n) || seen.has(bid))) {
    return [bid, aliases];
  } else {
    const g = xaAirOptLSlFixGuard(al_vec_ref(blks, bid), blks, blkidx);
    if ((g === null)) {
      return [bid, aliases];
    } else {
      const nid = nth(1n, g);
      const bi = nth(2n, g);
      if (((nid === 0n) || (!((ic.get(nid) ?? null) === 1n)))) {
        return [bid, aliases];
      } else {
        const dn = xaAirVDstName(head(xaAirInstDsts(bi)));
        return xaBeLeafUtPeel(nid, blks, blkidx, ic, mapPut(seen, bid, true), al_wrap((left - 1n)), cons(cons(dn, nth(0n, g)), aliases));
      }
    }
  }
}

/** Collect target block IDs from terminator `tm` onto `wl`. */
// local
function xaBeLeafUtTermSuccs(tm: unknown, blkidx: unknown, wl: unknown): unknown {
  if ((tm === null)) {
    return wl;
  } else {
    return xaBeLeafUtOpsSuccs(xaAirTermArgs(tm), blkidx, wl);
  }
}

// local
function xaBeLeafUtOpsSuccs(ops: unknown, blkidx: unknown, wl: unknown): unknown {
  if ((ops === null)) {
    return wl;
  } else {
    const o = head(ops);
    const tg = xaAirVOpTag(o);
    if (al_eq(tg, sym("blk-ref"))) {
      const id = (blkidx.get(nth(1n, o)) ?? null);
      return xaBeLeafUtOpsSuccs(tail(ops), blkidx, ((id === null) ? wl : cons(id, wl)));
    } else if ((al_eq(tg, sym("sw-arm")) && pairp(nth(2n, o)) && al_eq(head(nth(2n, o)), sym("blk-ref")))) {
      const id = (blkidx.get(nth(1n, nth(2n, o))) ?? null);
      return xaBeLeafUtOpsSuccs(tail(ops), blkidx, ((id === null) ? wl : cons(id, wl)));
    } else {
      return xaBeLeafUtOpsSuccs(tail(ops), blkidx, wl);
    }
  }
}

/** BFS/DFS reachability from `body-bid`, returning `(cons reach-map order-fwd)`. */
export function xaBeLeafUtReach(wl: unknown, blks: unknown, blkidx: unknown, seen: unknown, ord: unknown): unknown {
  if ((wl === null)) {
    return cons(seen, reverse(ord));
  } else {
    const b = head(wl);
    const rest = tail(wl);
    if (seen.has(b)) {
      return xaBeLeafUtReach(rest, blks, blkidx, seen, ord);
    } else {
      const tm = xaAirBlkTerm(al_vec_ref(blks, b));
      return xaBeLeafUtReach(xaBeLeafUtTermSuccs(tm, blkidx, rest), blks, blkidx, mapPut(seen, b, true), cons(b, ord));
    }
  }
}

/** True when no terminator operand in `ops` targets block name `bnm`. */
// local
function xaBeLeafUtOpsNoTgtP(ops: unknown, bnm: unknown): unknown {
  if ((ops === null)) {
    return true;
  } else {
    const o = head(ops);
    const tg = xaAirVOpTag(o);
    if ((al_eq(tg, sym("blk-ref")) && al_equal(nth(1n, o), bnm))) {
      return null;
    } else if ((al_eq(tg, sym("sw-arm")) &&
      pairp(nth(2n, o)) &&
      al_eq(head(nth(2n, o)), sym("blk-ref")) &&
      al_equal(nth(1n, nth(2n, o)), bnm))) {
      return null;
    } else {
      return xaBeLeafUtOpsNoTgtP(tail(ops), bnm);
    }
  }
}

/** Verify reachable blocks have no non-entry block params, no `trap`/`switch` terminators, and no back-edges to `body-bid`. */
export function xaBeLeafUtCfgOkP(ord: unknown, bodyBid: unknown, blks: unknown): unknown {
  if ((ord === null)) {
    return true;
  } else {
    const b = head(ord);
    const blk = al_vec_ref(blks, b);
    const tm = xaAirBlkTerm(blk);
    const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
    const bodyNm = xaAirBlkName(al_vec_ref(blks, bodyBid));
    if ((((!(b === 0n)) && (!(xaAirBlkParams(blk) === null))) ||
      al_equal(top, "trap") ||
      al_equal(top, "switch") ||
      ((!(tm === null)) && (!(al_truthy(xaBeLeafUtOpsNoTgtP(xaAirTermArgs(tm), bodyNm))))))) {
      return null;
    } else {
      return xaBeLeafUtCfgOkP(tail(ord), bodyBid, blks);
    }
  }
}

/** Build per-var total use count map `uc` and single-dst def map `fdef` across reachable blocks `ord`. */
// local
function xaBeLeafUtAddUc(ops: unknown, uc: unknown): unknown {
  if ((ops === null)) {
    return uc;
  } else {
    const o = head(ops);
    const tg = xaAirVOpTag(o);
    if (al_eq(tg, sym("var"))) {
      const vn = xaAirVOpArg1(o);
      const c = (uc.get(vn) ?? null);
      return xaBeLeafUtAddUc(tail(ops), mapPut(uc, vn, ((c === null) ? 1n : al_wrap((c + 1n)))));
    } else if (al_eq(tg, sym("blk-ref"))) {
      return xaBeLeafUtAddUc(xaAppendFast(nth(2n, o), tail(ops)), uc);
    } else {
      return xaBeLeafUtAddUc(tail(ops), uc);
    }
  }
}

// local
function xaBeLeafUtScanInsts(insts: unknown, i: unknown, n: unknown, fdef: unknown, uc: unknown): unknown {
  if ((i >= n)) {
    return cons(fdef, uc);
  } else {
    const ins = al_vec_ref(insts, i);
    const ds = xaAirInstDsts(ins);
    const f1 = ((pairp(ds) && (tail(ds) === null)) ? mapPut(fdef, xaAirVDstName(head(ds)), ins) : fdef);
    return xaBeLeafUtScanInsts(insts, al_wrap((i + 1n)), n, f1, xaBeLeafUtAddUc(xaAirInstArgs(ins), uc));
  }
}

// local
function xaBeLeafUtScanOrd(ord: unknown, blks: unknown, fdef: unknown, uc: unknown): unknown {
  if ((ord === null)) {
    return cons(fdef, uc);
  } else {
    const blk = al_vec_ref(blks, head(ord));
    const insts = xaAirBlkInsts(blk);
    const r = xaBeLeafUtScanInsts(insts, 0n, al_len(insts), fdef, uc);
    const tm = xaAirBlkTerm(blk);
    const uc1 = ((tm === null) ? tail(r) : xaBeLeafUtAddUc(xaAirTermArgs(tm), tail(r)));
    return xaBeLeafUtScanOrd(tail(ord), blks, head(r), uc1);
  }
}

/** Resolve SSA alias through `l.val.bits`, `l.fix.word`, `h.refine`, `l.copy`, and peeled entry aliases. */
// local
function xaBeLeafUtRoot(vn: unknown, fdef: unknown, pAl: unknown, left: unknown): unknown {
  if ((left <= 0n)) {
    return vn;
  } else {
    const pa = (pAl.get(vn) ?? null);
    if ((!(pa === null))) {
      return pa;
    } else {
      const di = (fdef.get(vn) ?? null);
      if ((di === null)) {
        return vn;
      } else {
        const op = al_str(xaAirInstOp(di));
        const as = xaAirInstArgs(di);
        if (((al_equal(op, "l.val.bits") ||
            al_equal(op, "l.fix.word") ||
            al_equal(op, "h.refine") ||
            al_equal(op, "l.copy")) &&
          pairp(as) &&
          al_eq(xaAirVOpTag(head(as)), sym("var")))) {
          return xaBeLeafUtRoot(xaAirVOpArg1(head(as)), fdef, pAl, al_wrap((left - 1n)));
        } else {
          return vn;
        }
      }
    }
  }
}

/**
 * Extract upper/lower bound on unscaled `x` when condition `cn` has truth value `want-t`:
 * returns `(list root-x kind bound-val)` where `kind` is `'lo` (`x >= bound`) or `'hi` (`x <= bound`), or nil.
 */
// local
function xaBeLeafUtCmpBound(cn: unknown, wantT: unknown, fdef: unknown, pAl: unknown): unknown {
  const ci = (fdef.get(cn) ?? null);
  if ((ci === null)) {
    return null;
  } else {
    const op = al_str(xaAirInstOp(ci));
    const as = xaAirInstArgs(ci);
    if ((!((xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i"))))) {
      return null;
    } else {
      const q = xaBeLeafUtDiv8(xaAirVOpArg1(nth(1n, as)));
      const rx = xaBeLeafUtRoot(xaAirVOpArg1(nth(0n, as)), fdef, pAl, 12n);
      if (((q === null) || (q < -1000000000n) || (q > 1000000000n))) {
        return null;
      } else if (((al_truthy(wantT) && al_equal(op, "l.lt")) || ((!al_truthy(wantT)) && al_equal(op, "l.ge")))) {
        return [rx, sym("hi"), (q - 1n)];
      } else if (((al_truthy(wantT) && al_equal(op, "l.le")) || ((!al_truthy(wantT)) && al_equal(op, "l.gt")))) {
        return [rx, sym("hi"), q];
      } else if (((al_truthy(wantT) && al_equal(op, "l.gt")) || ((!al_truthy(wantT)) && al_equal(op, "l.le")))) {
        return [rx, sym("lo"), (q + 1n)];
      } else if (((al_truthy(wantT) && al_equal(op, "l.ge")) || ((!al_truthy(wantT)) && al_equal(op, "l.lt")))) {
        return [rx, sym("lo"), q];
      } else {
        return null;
      }
    }
  }
}

/**
 * Evaluate interval `[lo, hi]` for single-block pure linear DAG rooted at `root-v` with `rx in [xlo, xhi]`.
 * Verifies every node has zero uses outside the DAG + `root-v` and stays in `[-10^15, 10^15]`. Returns node-map or nil.
 */
// local
function xaBeLeafUtDagCollect(wl: unknown, rx: unknown, bdef: unknown, fdef: unknown, pAl: unknown, seen: unknown, ord: unknown): unknown {
  if ((wl === null)) {
    return cons(seen, ord);
  } else {
    const v = head(wl);
    const rest = tail(wl);
    if ((al_equal(xaBeLeafUtRoot(v, fdef, pAl, 12n), rx) || seen.has(v))) {
      return xaBeLeafUtDagCollect(rest, rx, bdef, fdef, pAl, seen, ord);
    } else {
      const di = (bdef.get(v) ?? null);
      if ((di === null)) {
        return null;
      } else {
        const op = al_str(xaAirInstOp(di));
        const as = xaAirInstArgs(di);
        if (((al_equal(op, "l.val.bits") ||
            al_equal(op, "l.fix.word") ||
            al_equal(op, "h.refine") ||
            al_equal(op, "l.copy")) &&
          pairp(as) &&
          al_eq(xaAirVOpTag(head(as)), sym("var")))) {
          return xaBeLeafUtDagCollect(cons(xaAirVOpArg1(head(as)), rest), rx, bdef, fdef, pAl, mapPut(seen, v, true), cons(v, ord));
        } else if (((al_equal(op, "l.add") || al_equal(op, "l.sub") || al_equal(op, "l.mul")) &&
          (xaListLen(as) === 2n))) {
          const w1 = (al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) ? cons(xaAirVOpArg1(nth(0n, as)), rest) : rest);
          const w2 = (al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) ? cons(xaAirVOpArg1(nth(1n, as)), w1) : w1);
          return xaBeLeafUtDagCollect(w2, rx, bdef, fdef, pAl, mapPut(seen, v, true), cons(v, ord));
        } else if (((al_equal(op, "l.shl") || al_equal(op, "l.sar") || al_equal(op, "l.and")) &&
          (xaListLen(as) === 2n) &&
          al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
          al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")))) {
          return xaBeLeafUtDagCollect(cons(xaAirVOpArg1(nth(0n, as)), rest), rx, bdef, fdef, pAl, mapPut(seen, v, true), cons(v, ord));
        } else {
          return null;
        }
      }
    }
  }
}

/** Count internal uses of nodes in `seen` across `ord` (plus 1 for `root-v`) and verify exact match with global `uc`. */
// local
function xaBeLeafUtDagIuc(ord: unknown, bdef: unknown, seen: unknown, iuc: unknown): unknown {
  if ((ord === null)) {
    return iuc;
  } else {
    const di = (bdef.get(head(ord)) ?? null);
    return xaBeLeafUtDagIuc(tail(ord), bdef, seen, xaBeLeafUtAddUc(xaAirInstArgs(di), iuc));
  }
}

// local
function xaBeLeafUtDagClosedP(ord: unknown, uc: unknown, iuc: unknown): unknown {
  if ((ord === null)) {
    return true;
  } else {
    const v = head(ord);
    if (al_equal((uc.get(v) ?? null), (iuc.get(v) ?? null))) {
      return xaBeLeafUtDagClosedP(tail(ord), uc, iuc);
    } else {
      return null;
    }
  }
}

/** Evaluate exact intervals `[lo, hi]` across `insts[i..n-1]` for DAG nodes in `seen` (order matches SSA def order!). */
// local
function xaBeLeafUtIvOp(o: unknown, rx: unknown, xlo: unknown, xhi: unknown, ivm: unknown, fdef: unknown, pAl: unknown): unknown {
  const tg = xaAirVOpTag(o);
  if (al_eq(tg, sym("imm-i"))) {
    const q = xaBeLeafUtDiv8(xaAirVOpArg1(o));
    if ((q === null)) {
      return null;
    } else {
      return cons(q, q);
    }
  } else if (al_eq(tg, sym("var"))) {
    const vn = xaAirVOpArg1(o);
    if (al_equal(xaBeLeafUtRoot(vn, fdef, pAl, 12n), rx)) {
      return cons(xlo, xhi);
    } else {
      return (ivm.get(vn) ?? null);
    }
  } else {
    return null;
  }
}

/** Absolute value of integer `x` for Stage-0 interval product bounds. */
// local
function xaBeLeafUtAbs(x: unknown): unknown {
  if ((x < 0n)) {
    return (0n - x);
  } else {
    return x;
  }
}

/** True when operand `o` is a raw `l.sar` result (not a scaled multiple-of-8 tagged word). */
// local
function xaBeLeafUtIsSarOpP(o: unknown, fdef: unknown): unknown {
  return (
    al_eq(xaAirVOpTag(o), sym("var"))
      ? (() => {
        const di = (fdef.get(xaAirVOpArg1(o)) ?? null);
        return (al_bool((!(di === null))) && al_equal(al_str(xaAirInstOp(di)), "l.sar"));
      })()
      : null
  );
}

/** Return the unscaled source operand of `(l.sar src (i 3))` when `o` is that `var`, else nil. */
// local
function xaBeLeafUtSar3Src(o: unknown, fdef: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(o), sym("var"))))) {
    return null;
  } else {
    const di = (fdef.get(xaAirVOpArg1(o)) ?? null);
    if (((!(di === null)) &&
      al_equal(al_str(xaAirInstOp(di)), "l.sar") &&
      (xaListLen(xaAirInstArgs(di)) === 2n) &&
      al_equal(nth(1n, xaAirInstArgs(di)), [sym("imm-i"), 3n]))) {
      return nth(0n, xaAirInstArgs(di));
    } else {
      return null;
    }
  }
}

/** Evaluate exact unscaled product interval `[lo, hi]` for tagged `(l.mul (l.sar s0 3) s1)` or commuted form, or nil. */
// local
function xaBeLeafUtMulIv(a0: unknown, a1: unknown, rx: unknown, xlo: unknown, xhi: unknown, ivm: unknown, fdef: unknown, pAl: unknown): unknown {
  const u0 = xaBeLeafUtSar3Src(a0, fdef);
  const u1 = ((u0 === null) ? xaBeLeafUtSar3Src(a1, fdef) : null);
  const p0 = (((!(u0 === null)) && (!(al_truthy(xaBeLeafUtIsSarOpP(a1, fdef))))) ? cons(u0, a1) : (((!(u1 === null)) && (!(al_truthy(xaBeLeafUtIsSarOpP(a0, fdef))))) ? cons(u1, a0) : null));
  if ((p0 === null)) {
    return null;
  } else {
    const iv1 = xaBeLeafUtIvOp(head(p0), rx, xlo, xhi, ivm, fdef, pAl);
    const iv2 = xaBeLeafUtIvOp(tail(p0), rx, xlo, xhi, ivm, fdef, pAl);
    if (((iv1 === null) || (iv2 === null))) {
      return null;
    } else {
      const a = head(iv1);
      const b = tail(iv1);
      const c = head(iv2);
      const d = tail(iv2);
      const m1 = (() => {
        const aa = xaBeLeafUtAbs(a);
        const ab = xaBeLeafUtAbs(b);
        if ((aa > ab)) {
          return aa;
        } else {
          return ab;
        }
      })();
      const m2 = (() => {
        const ac = xaBeLeafUtAbs(c);
        const ad = xaBeLeafUtAbs(d);
        if ((ac > ad)) {
          return ac;
        } else {
          return ad;
        }
      })();
      if ((!((m1 <= 1000000000n) &&
        (m2 <= 1000000000n) &&
        ((m1 === 0n) || (m2 <= al_div(1000000000000000n, m1)))))) {
        return null;
      } else {
        const p1 = (a * c);
        const p2 = (a * d);
        const p3 = (b * c);
        const p4 = (b * d);
        const mn1 = ((p1 < p2) ? p1 : p2);
        const mn2 = ((p3 < p4) ? p3 : p4);
        const mx1 = ((p1 > p2) ? p1 : p2);
        const mx2 = ((p3 > p4) ? p3 : p4);
        return cons(((mn1 < mn2) ? mn1 : mn2), ((mx1 > mx2) ? mx1 : mx2));
      }
    }
  }
}

// local
function xaBeLeafUtIvOk(lo: unknown, hi: unknown): unknown {
  return (al_bool((lo >= -1000000000000000n)) && al_bool((hi <= 1000000000000000n)));
}

// local
function xaBeLeafUtDagEval(insts: unknown, i: unknown, n: unknown, seen: unknown, rx: unknown, xlo: unknown, xhi: unknown, fdef: unknown, pAl: unknown, ivm: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const ins = al_vec_ref(insts, i);
    const ds = xaAirInstDsts(ins);
    const dn = ((pairp(ds) && (tail(ds) === null)) ? xaAirVDstName(head(ds)) : null);
    if (((dn === null) || (!seen.has(dn)))) {
      return xaBeLeafUtDagEval(insts, al_wrap((i + 1n)), n, seen, rx, xlo, xhi, fdef, pAl, ivm);
    } else {
      const op = al_str(xaAirInstOp(ins));
      const as = xaAirInstArgs(ins);
      const iv = ((al_equal(op, "l.val.bits") ||
        al_equal(op, "l.fix.word") ||
        al_equal(op, "h.refine") ||
        al_equal(op, "l.copy")) ? xaBeLeafUtIvOp(nth(0n, as), rx, xlo, xhi, ivm, fdef, pAl) : (al_equal(op, "l.add") ? (() => {
        const a = xaBeLeafUtIvOp(nth(0n, as), rx, xlo, xhi, ivm, fdef, pAl);
        const b = xaBeLeafUtIvOp(nth(1n, as), rx, xlo, xhi, ivm, fdef, pAl);
        if (((a === null) || (b === null))) {
          return null;
        } else {
          return cons((head(a) + head(b)), (tail(a) + tail(b)));
        }
      })() : (al_equal(op, "l.sub") ? (() => {
        const a = xaBeLeafUtIvOp(nth(0n, as), rx, xlo, xhi, ivm, fdef, pAl);
        const b = xaBeLeafUtIvOp(nth(1n, as), rx, xlo, xhi, ivm, fdef, pAl);
        if (((a === null) || (b === null))) {
          return null;
        } else {
          return cons((head(a) - tail(b)), (tail(a) - head(b)));
        }
      })() : (al_equal(op, "l.mul") ? xaBeLeafUtMulIv(nth(0n, as), nth(1n, as), rx, xlo, xhi, ivm, fdef, pAl) : (al_equal(op, "l.shl") ? (() => {
        const a = xaBeLeafUtIvOp(nth(0n, as), rx, xlo, xhi, ivm, fdef, pAl);
        const sh = xaAirVOpArg1(nth(1n, as));
        if (((a === null) || (sh < 1n) || (sh > 16n))) {
          return null;
        } else {
          const lim = (1000000000000000n >> (sh & 63n));
          if (((head(a) >= (0n - lim)) && (tail(a) <= lim))) {
            return cons(al_wrap((head(a) << (sh & 63n))), al_wrap((tail(a) << (sh & 63n))));
          } else {
            return null;
          }
        }
      })() : (al_equal(op, "l.sar") ? (() => {
        const a = xaBeLeafUtIvOp(nth(0n, as), rx, xlo, xhi, ivm, fdef, pAl);
        const sh = xaAirVOpArg1(nth(1n, as));
        if (((a === null) || (sh < 1n) || (sh > 16n))) {
          return null;
        } else {
          const d = al_wrap((1n << (sh & 63n)));
          return cons((al_div(head(a), d) - 1n), (al_div(tail(a), d) + 1n));
        }
      })() : ((al_equal(op, "l.and") && al_equal(nth(1n, as), [sym("imm-i"), -8n])) ? (() => {
        const sv = xaAirVOpArg1(nth(0n, as));
        const si = (fdef.get(sv) ?? null);
        if (((!(si === null)) && al_equal(al_str(xaAirInstOp(si)), "l.sar"))) {
          return (ivm.get(sv) ?? null);
        } else {
          return null;
        }
      })() : null)))))));
      if (((!(iv === null)) && al_truthy(xaBeLeafUtIvOk(head(iv), tail(iv))))) {
        return xaBeLeafUtDagEval(insts, al_wrap((i + 1n)), n, seen, rx, xlo, xhi, fdef, pAl, mapPut(ivm, dn, iv));
      } else {
        return null;
      }
    }
  }
}

// local
function xaBeLeafUtMarkSet(ks: unknown, m: unknown): unknown {
  if ((ks === null)) {
    return m;
  } else {
    return xaBeLeafUtMarkSet(tail(ks), mapPut(m, head(ks), true));
  }
}

/** Rule 6a: scan `l.select` pairs in block `insts[i..n-1]` for window-clamped linear DAGs. */
// local
function xaBeLeafUtTryClampArm(c2: unknown, wt2: unknown, s1Var: unknown, insts: unknown, n: unknown, bdef: unknown, fdef: unknown, pAl: unknown, uc: unknown, aok: unknown): unknown {
  const s1 = (bdef.get(s1Var) ?? null);
  const s1Op = ((s1 === null) ? "" : al_str(xaAirInstOp(s1)));
  const s1As = ((s1 === null) ? null : xaAirInstArgs(s1));
  if ((!(al_equal(s1Op, "l.select") &&
    (xaListLen(s1As) === 3n) &&
    al_equal((uc.get(s1Var) ?? null), 1n) &&
    al_eq(xaAirVOpTag(nth(0n, s1As)), sym("var"))))) {
    return aok;
  } else {
    const b2 = xaBeLeafUtCmpBound(c2, wt2, fdef, pAl);
    if ((b2 === null)) {
      return aok;
    } else {
      const c1 = xaAirVOpArg1(nth(0n, s1As));
      const aok1 = xaBeLeafUtTryClampEv(b2, c1, null, nth(2n, s1As), insts, n, bdef, fdef, pAl, uc, aok);
      return xaBeLeafUtTryClampEv(b2, c1, true, nth(1n, s1As), insts, n, bdef, fdef, pAl, uc, aok1);
    }
  }
}

// local
function xaBeLeafUtTryClampEv(b2: unknown, c1: unknown, wt1: unknown, evOp: unknown, insts: unknown, n: unknown, bdef: unknown, fdef: unknown, pAl: unknown, uc: unknown, aok: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(evOp), sym("var"))))) {
    return aok;
  } else {
    const b1 = xaBeLeafUtCmpBound(c1, wt1, fdef, pAl);
    if (((b1 === null) || (!(al_equal(nth(0n, b1), nth(0n, b2)))) || al_eq(nth(1n, b1), nth(1n, b2)))) {
      return aok;
    } else {
      const rx = nth(0n, b1);
      const lo = (al_eq(nth(1n, b1), sym("lo")) ? nth(2n, b1) : nth(2n, b2));
      const hi = (al_eq(nth(1n, b1), sym("hi")) ? nth(2n, b1) : nth(2n, b2));
      const ev = xaAirVOpArg1(evOp);
      if ((lo > hi)) {
        return aok;
      } else {
        const dc = xaBeLeafUtDagCollect([ev], rx, bdef, fdef, pAl, new Map(), null);
        if (((dc === null) || (al_len(head(dc)) === 0n))) {
          return aok;
        } else {
          const seen = head(dc);
          const ord = tail(dc);
          const iuc = xaBeLeafUtDagIuc(ord, bdef, seen, mapPut(new Map(), ev, 1n));
          if ((al_truthy(xaBeLeafUtDagClosedP(ord, uc, iuc)) &&
            al_truthy(xaBeLeafUtDagEval(insts, 0n, n, seen, rx, lo, hi, fdef, pAl, new Map())))) {
            return xaBeLeafUtMarkSet(ord, aok);
          } else {
            return aok;
          }
        }
      }
    }
  }
}

/** Try pairing a single `l.select` arm (`c1`, `wt1`, `ev-op`) with every dominating `br` bound in `dbs`. */
// local
function xaBeLeafUtTryDomClamps(dbs: unknown, c1: unknown, wt1: unknown, evOp: unknown, insts: unknown, n: unknown, bdef: unknown, fdef: unknown, pAl: unknown, uc: unknown, aok: unknown): unknown {
  if ((dbs === null)) {
    return aok;
  } else {
    return xaBeLeafUtTryDomClamps(tail(dbs), c1, wt1, evOp, insts, n, bdef, fdef, pAl, uc, xaBeLeafUtTryClampEv(head(dbs), c1, wt1, evOp, insts, n, bdef, fdef, pAl, uc, aok));
  }
}

// local
function xaBeLeafUtScanClamps(insts: unknown, i: unknown, n: unknown, bdef: unknown, fdef: unknown, pAl: unknown, uc: unknown, dbs: unknown, aok: unknown): unknown {
  if ((i >= n)) {
    return aok;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    if ((al_equal(op, "l.select") &&
      (xaListLen(as) === 3n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")))) {
      const c2 = xaAirVOpArg1(nth(0n, as));
      const a1 = (
        al_eq(xaAirVOpTag(nth(2n, as)), sym("var"))
          ? xaBeLeafUtTryClampArm(c2, null, xaAirVOpArg1(nth(2n, as)), insts, n, bdef, fdef, pAl, uc, aok)
          : aok
      );
      const a2 = (
        al_eq(xaAirVOpTag(nth(1n, as)), sym("var"))
          ? xaBeLeafUtTryClampArm(c2, true, xaAirVOpArg1(nth(1n, as)), insts, n, bdef, fdef, pAl, uc, a1)
          : a1
      );
      const a3 = (
        (dbs === null)
          ? a2
          : xaBeLeafUtTryDomClamps(dbs, c2, null, nth(2n, as), insts, n, bdef, fdef, pAl, uc, a2)
      );
      const a4 = (
        (dbs === null)
          ? a3
          : xaBeLeafUtTryDomClamps(dbs, c2, true, nth(1n, as), insts, n, bdef, fdef, pAl, uc, a3)
      );
      return xaBeLeafUtScanClamps(insts, al_wrap((i + 1n)), n, bdef, fdef, pAl, uc, dbs, a4);
    } else {
      return xaBeLeafUtScanClamps(insts, al_wrap((i + 1n)), n, bdef, fdef, pAl, uc, dbs, aok);
    }
  }
}

/**
 * Rule 6b: collect `b1` conditions AND-ed exclusively into conjunction root `root-v` (requiring `uc == 1` on every
 * interior `l.and`, `l.zext`, and `b1` comparison below `root-v` so no branch/select can observe them outside the guards).
 */
// local
function xaBeLeafUtAndCs(wl: unknown, rootV: unknown, bdef: unknown, uc: unknown, cs: unknown): unknown {
  if ((wl === null)) {
    return cs;
  } else {
    const v = head(wl);
    const rest = tail(wl);
    const di = (bdef.get(v) ?? null);
    const okU = (al_equal(v, rootV) || al_equal((uc.get(v) ?? null), 1n));
    if (((di === null) || (!al_truthy(okU)))) {
      return xaBeLeafUtAndCs(rest, rootV, bdef, uc, cs);
    } else {
      const op = al_str(xaAirInstOp(di));
      const as = xaAirInstArgs(di);
      if ((al_equal(op, "l.and") &&
        (xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("var")))) {
        return xaBeLeafUtAndCs(cons(xaAirVOpArg1(nth(0n, as)), cons(xaAirVOpArg1(nth(1n, as)), rest)), rootV, bdef, uc, cs);
      } else if ((al_equal(op, "l.zext") &&
        (xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("var")))) {
        const cn = xaAirVOpArg1(nth(1n, as));
        return xaBeLeafUtAndCs(rest, rootV, bdef, uc, (al_equal((uc.get(cn) ?? null), 1n) ? mapPut(cs, cn, true) : cs));
      } else {
        return xaBeLeafUtAndCs(rest, rootV, bdef, uc, cs);
      }
    }
  }
}

/** Collect root vars in an `l.or` tree `wl` known `>= 0` (when `(l.ge root 0)` holds). */
// local
function xaBeLeafUtOrRoots(wl: unknown, bdef: unknown, fdef: unknown, pAl: unknown, acc: unknown): unknown {
  if ((wl === null)) {
    return acc;
  } else {
    const v = head(wl);
    const rest = tail(wl);
    const di = (bdef.get(v) ?? null);
    if (((!(di === null)) &&
      al_equal(al_str(xaAirInstOp(di)), "l.or") &&
      (xaListLen(xaAirInstArgs(di)) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, xaAirInstArgs(di))), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, xaAirInstArgs(di))), sym("var")))) {
      return xaBeLeafUtOrRoots(cons(xaAirVOpArg1(nth(0n, xaAirInstArgs(di))), cons(xaAirVOpArg1(nth(1n, xaAirInstArgs(di))), rest)), bdef, fdef, pAl, acc);
    } else {
      return xaBeLeafUtOrRoots(rest, bdef, fdef, pAl, mapPut(acc, xaBeLeafUtRoot(v, fdef, pAl, 12n), true));
    }
  }
}

/** Build non-negative root-var set and `b <= a` pair-key set `"b|a"` from AND-ed conditions `cs`. */
// local
function xaBeLeafUtCsFacts(ks: unknown, bdef: unknown, fdef: unknown, pAl: unknown, nn: unknown, leM: unknown): unknown {
  if ((ks === null)) {
    return cons(nn, leM);
  } else {
    const ci = (bdef.get(head(ks)) ?? null);
    if ((ci === null)) {
      return xaBeLeafUtCsFacts(tail(ks), bdef, fdef, pAl, nn, leM);
    } else {
      const op = al_str(xaAirInstOp(ci));
      const as = xaAirInstArgs(ci);
      if ((al_equal(op, "l.ge") &&
        (xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
        al_equal(nth(1n, as), [sym("imm-i"), 0n]))) {
        return xaBeLeafUtCsFacts(tail(ks), bdef, fdef, pAl, xaBeLeafUtOrRoots([xaAirVOpArg1(nth(0n, as))], bdef, fdef, pAl, nn), leM);
      } else if ((al_equal(op, "l.le") &&
        (xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("var")))) {
        const rb = xaBeLeafUtRoot(xaAirVOpArg1(nth(0n, as)), fdef, pAl, 12n);
        const ra = xaBeLeafUtRoot(xaAirVOpArg1(nth(1n, as)), fdef, pAl, 12n);
        return xaBeLeafUtCsFacts(tail(ks), bdef, fdef, pAl, nn, mapPut(leM, (rb + ("|" + ra)), true));
      } else if ((al_equal(op, "l.ge") &&
        (xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("var")))) {
        const ra = xaBeLeafUtRoot(xaAirVOpArg1(nth(0n, as)), fdef, pAl, 12n);
        const rb = xaBeLeafUtRoot(xaAirVOpArg1(nth(1n, as)), fdef, pAl, 12n);
        return xaBeLeafUtCsFacts(tail(ks), bdef, fdef, pAl, nn, mapPut(leM, (rb + ("|" + ra)), true));
      } else {
        return xaBeLeafUtCsFacts(tail(ks), bdef, fdef, pAl, nn, leM);
      }
    }
  }
}

/** Walk single-use alias chain `l.fix.word`/`l.val.bits` to check if `sub-var` is ONLY used by one cmp in `cs`. */
// local
function xaBeLeafUtSubOnlyInCsP(subV: unknown, insts: unknown, i: unknown, n: unknown, uc: unknown, cs: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    const dn = ((pairp(ds) && (tail(ds) === null)) ? xaAirVDstName(head(ds)) : null);
    if (((!(dn === null)) &&
      al_equal((uc.get(subV) ?? null), 1n) &&
      (al_equal(op, "l.fix.word") ||
        al_equal(op, "l.val.bits") ||
        al_equal(op, "h.refine") ||
        al_equal(op, "l.copy")) &&
      pairp(as) &&
      al_equal(head(as), [sym("var"), subV]))) {
      return xaBeLeafUtSubOnlyInCsP(dn, insts, al_wrap((i + 1n)), n, uc, cs);
    } else if (((!(dn === null)) &&
      al_equal((uc.get(subV) ?? null), 1n) &&
      cs.has(dn) &&
      (al_equal(op, "l.le") ||
        al_equal(op, "l.lt") ||
        al_equal(op, "l.ge") ||
        al_equal(op, "l.gt") ||
        al_equal(op, "l.eq") ||
        al_equal(op, "l.ne")) &&
      (xaListLen(as) === 2n) &&
      (al_equal(nth(0n, as), [sym("var"), subV]) || al_equal(nth(1n, as), [sym("var"), subV])))) {
      return true;
    } else {
      return xaBeLeafUtSubOnlyInCsP(subV, insts, al_wrap((i + 1n)), n, uc, cs);
    }
  }
}

// local
function xaBeLeafUtScanConjSubs(insts: unknown, i: unknown, n: unknown, bdef: unknown, fdef: unknown, pAl: unknown, uc: unknown, cs: unknown, nn: unknown, leM: unknown, aok: unknown): unknown {
  if ((i >= n)) {
    return aok;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    const dn = ((pairp(ds) && (tail(ds) === null)) ? xaAirVDstName(head(ds)) : null);
    if (((!(dn === null)) &&
      al_equal(op, "l.sub") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")))) {
      const ra = xaBeLeafUtRoot(xaAirVOpArg1(nth(0n, as)), fdef, pAl, 12n);
      const rb = xaBeLeafUtRoot(xaAirVOpArg1(nth(1n, as)), fdef, pAl, 12n);
      if ((nn.has(ra) &&
        nn.has(rb) &&
        leM.has((rb + ("|" + ra))) &&
        al_truthy(xaBeLeafUtSubOnlyInCsP(dn, insts, al_wrap((i + 1n)), n, uc, cs)))) {
        return xaBeLeafUtScanConjSubs(insts, al_wrap((i + 1n)), n, bdef, fdef, pAl, uc, cs, nn, leM, mapPut(aok, dn, true));
      } else {
        return xaBeLeafUtScanConjSubs(insts, al_wrap((i + 1n)), n, bdef, fdef, pAl, uc, cs, nn, leM, aok);
      }
    } else {
      return xaBeLeafUtScanConjSubs(insts, al_wrap((i + 1n)), n, bdef, fdef, pAl, uc, cs, nn, leM, aok);
    }
  }
}

/** Propagate dominating single-pred `br` comparison bounds along `ord` into `db` (`bid -> list of (rx kind bound)`). */
// local
function xaBeLeafUtPropEdge(tid: unknown, bnd: unknown, cur: unknown, ic: unknown, db: unknown): unknown {
  if (((tid === null) || (!((ic.get(tid) ?? null) === 1n)) || db.has(tid))) {
    return db;
  } else {
    return mapPut(db, tid, ((bnd === null) ? cur : cons(bnd, cur)));
  }
}

// local
function xaBeLeafUtDomBnds(ord: unknown, blks: unknown, bi: unknown, ic: unknown, fdef: unknown, pAl: unknown, db: unknown): unknown {
  if ((ord === null)) {
    return db;
  } else {
    const b = head(ord);
    const blk = al_vec_ref(blks, b);
    const cur = (db.get(b) ?? null);
    const tm = xaAirBlkTerm(blk);
    const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
    const ta = ((tm === null) ? null : xaAirTermArgs(tm));
    if ((al_equal(top, "br") &&
      (xaListLen(ta) === 3n) &&
      al_eq(xaAirVOpTag(nth(0n, ta)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, ta)), sym("blk-ref")) &&
      al_eq(xaAirVOpTag(nth(2n, ta)), sym("blk-ref")))) {
      const cn = xaAirVOpArg1(nth(0n, ta));
      const bt = xaBeLeafUtCmpBound(cn, true, fdef, pAl);
      const bf = xaBeLeafUtCmpBound(cn, null, fdef, pAl);
      const __th_1 = db;
      const __th_2 = xaBeLeafUtPropEdge((bi.get(nth(1n, nth(1n, ta))) ?? null), bt, cur, ic, __th_1);
      const __th_3 = xaBeLeafUtPropEdge((bi.get(nth(1n, nth(2n, ta))) ?? null), bf, cur, ic, __th_2);
      return xaBeLeafUtDomBnds(tail(ord), blks, bi, ic, fdef, pAl, __th_3);
    } else if ((al_equal(top, "jump") &&
      (xaListLen(ta) === 1n) &&
      al_eq(xaAirVOpTag(nth(0n, ta)), sym("blk-ref")))) {
      return xaBeLeafUtDomBnds(tail(ord), blks, bi, ic, fdef, pAl, xaBeLeafUtPropEdge((bi.get(nth(1n, nth(0n, ta))) ?? null), null, cur, ic, db));
    } else {
      return xaBeLeafUtDomBnds(tail(ord), blks, bi, ic, fdef, pAl, db);
    }
  }
}

/** Collect Rule 6a + Rule 6b arith-ok vars across block `insts`. */
// local
function xaBeLeafUtBlkAok(insts: unknown, n: unknown, fdef: unknown, pAl: unknown, uc: unknown, dbs: unknown, aok: unknown): unknown {
  const bdef = head(xaBeLeafUtScanInsts(insts, 0n, n, new Map(), new Map()));
  const aok1 = xaBeLeafUtScanClamps(insts, 0n, n, bdef, fdef, pAl, uc, dbs, aok);
  return xaBeLeafUtScanConjRoots(insts, 0n, n, bdef, fdef, pAl, uc, aok1);
}

// local
function xaBeLeafUtScanConjRoots(insts: unknown, i: unknown, n: unknown, bdef: unknown, fdef: unknown, pAl: unknown, uc: unknown, aok: unknown): unknown {
  if ((i >= n)) {
    return aok;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    const dn = ((pairp(ds) && (tail(ds) === null)) ? xaAirVDstName(head(ds)) : null);
    if (((!(dn === null)) && al_equal(op, "l.and") && (xaListLen(as) === 2n))) {
      const cs = xaBeLeafUtAndCs([dn], dn, bdef, uc, new Map());
      const facts = (
        (al_len(cs) >= 3n)
          ? xaBeLeafUtCsFacts(mapKeys(cs), bdef, fdef, pAl, new Map(), new Map())
          : null
      );
      const aok1 = (
        (facts === null)
          ? aok
          : xaBeLeafUtScanConjSubs(insts, 0n, n, bdef, fdef, pAl, uc, cs, head(facts), tail(facts), aok)
      );
      return xaBeLeafUtScanConjRoots(insts, al_wrap((i + 1n)), n, bdef, fdef, pAl, uc, aok1);
    } else {
      return xaBeLeafUtScanConjRoots(insts, al_wrap((i + 1n)), n, bdef, fdef, pAl, uc, aok);
    }
  }
}

// local
function xaBeLeafUtOrdAok(ord: unknown, blks: unknown, fdef: unknown, pAl: unknown, uc: unknown, db: unknown, aok: unknown): unknown {
  if ((ord === null)) {
    return aok;
  } else {
    const b = head(ord);
    const insts = xaAirBlkInsts(al_vec_ref(blks, b));
    return xaBeLeafUtOrdAok(tail(ord), blks, fdef, pAl, uc, db, xaBeLeafUtBlkAok(insts, al_len(insts), fdef, pAl, uc, (db.get(b) ?? null), aok));
  }
}

/** Rewrite a scaled operand (`var` in `sc-m` as `'scaled`, or multiple-of-8 `imm-i`); returns new operand or nil. */
// local
function xaBeLeafUtScOp(o: unknown, scM: unknown): unknown {
  const tg = xaAirVOpTag(o);
  if ((al_eq(tg, sym("var")) && al_eq((scM.get(xaAirVOpArg1(o)) ?? null), sym("scaled")))) {
    return o;
  } else if (al_eq(tg, sym("imm-i"))) {
    const q = xaBeLeafUtDiv8(xaAirVOpArg1(o));
    if ((q === null)) {
      return null;
    } else {
      return [sym("imm-i"), q];
    }
  } else {
    return null;
  }
}

// local
function xaBeLeafUtRawOpP(o: unknown, scM: unknown): unknown {
  const tg = xaAirVOpTag(o);
  return (
    al_eq(tg, sym("imm-i")) ||
    (al_eq(tg, sym("var")) && al_eq((scM.get(xaAirVOpArg1(o)) ?? null), sym("raw")))
  );
}

/** Safe non-negative upper bound of a scaled operand from `ub-m`, or nil. */
// local
function xaBeLeafUtOpUb(o: unknown, ubM: unknown): unknown {
  const tg = xaAirVOpTag(o);
  if (al_eq(tg, sym("imm-i"))) {
    const q = xaBeLeafUtDiv8(xaAirVOpArg1(o));
    if (((!(q === null)) && (q >= 0n) && (q <= 1000000000000000n))) {
      return q;
    } else {
      return null;
    }
  } else if (al_eq(tg, sym("var"))) {
    return (ubM.get(xaAirVOpArg1(o)) ?? null);
  } else {
    return null;
  }
}

// local
function xaBeLeafUtUbCap(v: unknown): unknown {
  if (((!(v === null)) && (v >= 0n) && (v <= 1000000000000000n))) {
    return v;
  } else {
    return null;
  }
}

/** Rewrite one instruction for untagged `i64` execution; returns `(list new-inst sc-m b01-m sar-m ub-m)` or nil. */
// local
function xaBeLeafUtRwInst(ins: unknown, scM: unknown, b01M: unknown, sarM: unknown, ubM: unknown, aok: unknown): unknown {
  const ds = xaAirInstDsts(ins);
  if ((!(pairp(ds) && (tail(ds) === null)))) {
    return null;
  } else {
    const d0 = head(ds);
    const dn = xaAirVDstName(d0);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const src = xaAirInstSrc(ins);
    const dI64 = [[dn, "i64"]];
    if ((al_equal(op, "l.val.bits") ||
      al_equal(op, "l.fix.word") ||
      al_equal(op, "h.refine") ||
      al_equal(op, "l.copy"))) {
      if ((pairp(as) && al_eq(xaAirVOpTag(head(as)), sym("var")))) {
        const sv = xaAirVOpArg1(head(as));
        const sk = (scM.get(sv) ?? null);
        const su = (ubM.get(sv) ?? null);
        if ((al_eq(sk, sym("scaled")) || al_eq(sk, sym("raw")))) {
          return [
            xaAirMkInst(dI64, "l.or", [head(as), [sym("imm-i"), 0n]], null, src, null),
            mapPut(scM, dn, sk),
            b01M,
            sarM,
            ((su === null) ? ubM : mapPut(ubM, dn, su))
          ];
        } else {
          return null;
        }
      } else {
        return null;
      }
    } else if (al_equal(op, "h.const")) {
      if ((pairp(as) &&
        al_eq(xaAirVOpTag(head(as)), sym("imm-i")) &&
        al_truthy(xaAirOptLAfS60P(xaAirVOpArg1(head(as)))))) {
        const cv = xaAirVOpArg1(head(as));
        const ub1 = (((cv >= 0n) && (cv <= 1000000000000000n)) ? mapPut(ubM, dn, cv) : ubM);
        return [
          xaAirMkInst(dI64, "l.or", [head(as), [sym("imm-i"), 0n]], null, src, null),
          mapPut(scM, dn, sym("scaled")),
          b01M,
          sarM,
          ub1
        ];
      } else {
        return null;
      }
    } else if ((al_equal(op, "l.zext") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_eq((scM.get(xaAirVOpArg1(nth(1n, as))) ?? null), sym("b1")))) {
      return [ins, mapPut(scM, dn, sym("raw")), mapPut(b01M, dn, true), sarM, ubM];
    } else if ((al_equal(op, "l.shl") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_equal(nth(1n, as), [sym("imm-i"), 3n]) &&
      b01M.has(xaAirVOpArg1(nth(0n, as))))) {
      return [
        xaAirMkInst(dI64, "l.or", [nth(0n, as), [sym("imm-i"), 0n]], null, src, null),
        mapPut(scM, dn, sym("scaled")),
        b01M,
        sarM,
        mapPut(ubM, dn, 1n)
      ];
    } else if ((al_equal(op, "l.and") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      (!((sarM.get(xaAirVOpArg1(nth(0n, as))) ?? null) === null)) &&
      (!(xaBeLeafUtDiv8(xaAirVOpArg1(nth(1n, as))) === null)))) {
      const sv = xaAirVOpArg1(nth(0n, as));
      const sr = (sarM.get(sv) ?? null);
      const q = xaBeLeafUtDiv8(xaAirVOpArg1(nth(1n, as)));
      const u0 = xaBeLeafUtOpUb(head(sr), ubM);
      const nu = (((q >= 0n) && (q <= 1000000000000000n)) ? (((!(u0 === null)) && (u0 < q)) ? u0 : q) : u0);
      const ub1 = ((nu === null) ? ubM : mapPut(ubM, dn, nu));
      const ni = (
        (q === -1n)
          ? xaAirMkInst(dI64, "l.or", [[sym("var"), sv], [sym("imm-i"), 0n]], null, src, null)
          : xaAirMkInst(dI64, "l.and", [[sym("var"), sv], [sym("imm-i"), q]], null, src, null)
      );
      return [ni, mapPut(scM, dn, sym("scaled")), b01M, sarM, ub1];
    } else if (((al_equal(op, "l.and") || al_equal(op, "l.or") || al_equal(op, "l.xor")) &&
      (xaListLen(as) === 2n))) {
      const s0 = xaBeLeafUtScOp(nth(0n, as), scM);
      const s1 = xaBeLeafUtScOp(nth(1n, as), scM);
      if (((!(s0 === null)) && (!(s1 === null)))) {
        const u0 = xaBeLeafUtOpUb(nth(0n, as), ubM);
        const u1 = xaBeLeafUtOpUb(nth(1n, as), ubM);
        const nu = (al_equal(op, "l.and") ? (((!(u0 === null)) && (!(u1 === null))) ? ((u0 < u1) ? u0 : u1) : ((!(u0 === null)) ? u0 : ((!(u1 === null)) ? u1 : null))) : (((!(u0 === null)) && (!(u1 === null))) ? xaBeLeafUtUbCap((u0 + u1)) : null));
        const ub1 = ((nu === null) ? ubM : mapPut(ubM, dn, nu));
        return [xaAirMkInst(dI64, op, [s0, s1], null, src, null), mapPut(scM, dn, sym("scaled")), b01M, sarM, ub1];
      } else if ((al_truthy(xaBeLeafUtRawOpP(nth(0n, as), scM)) && al_truthy(xaBeLeafUtRawOpP(nth(1n, as), scM)))) {
        const b01 = (
          al_equal(op, "l.and") &&
          (
            al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
            (
              al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
              (al_bool(b01M.has(xaAirVOpArg1(nth(0n, as)))) && al_bool(b01M.has(xaAirVOpArg1(nth(1n, as)))))
            )
          )
        );
        return [ins, mapPut(scM, dn, sym("raw")), (al_truthy(b01) ? mapPut(b01M, dn, true) : b01M), sarM, ubM];
      } else {
        return null;
      }
    } else if (((al_equal(op, "l.eq") ||
        al_equal(op, "l.ne") ||
        al_equal(op, "l.lt") ||
        al_equal(op, "l.le") ||
        al_equal(op, "l.gt") ||
        al_equal(op, "l.ge")) &&
      (xaListLen(as) === 2n))) {
      const s0 = xaBeLeafUtScOp(nth(0n, as), scM);
      const s1 = xaBeLeafUtScOp(nth(1n, as), scM);
      if (((!(s0 === null)) && (!(s1 === null)))) {
        return [xaAirMkInst(ds, op, [s0, s1], null, src, null), mapPut(scM, dn, sym("b1")), b01M, sarM, ubM];
      } else if ((al_truthy(xaBeLeafUtRawOpP(nth(0n, as), scM)) && al_truthy(xaBeLeafUtRawOpP(nth(1n, as), scM)))) {
        return [ins, mapPut(scM, dn, sym("b1")), b01M, sarM, ubM];
      } else {
        return null;
      }
    } else if ((al_equal(op, "l.select") &&
      (xaListLen(as) === 3n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_eq((scM.get(xaAirVOpArg1(nth(0n, as))) ?? null), sym("b1")))) {
      const s1 = xaBeLeafUtScOp(nth(1n, as), scM);
      const s2 = xaBeLeafUtScOp(nth(2n, as), scM);
      if (((!(s1 === null)) && (!(s2 === null)))) {
        const u1 = xaBeLeafUtOpUb(nth(1n, as), ubM);
        const u2 = xaBeLeafUtOpUb(nth(2n, as), ubM);
        const ub1 = (((!(u1 === null)) && (!(u2 === null))) ? mapPut(ubM, dn, ((u1 > u2) ? u1 : u2)) : ubM);
        return [
          xaAirMkInst(dI64, "l.select", [nth(0n, as), s1, s2], null, src, null),
          mapPut(scM, dn, sym("scaled")),
          b01M,
          sarM,
          ub1
        ];
      } else if ((al_truthy(xaBeLeafUtRawOpP(nth(1n, as), scM)) && al_truthy(xaBeLeafUtRawOpP(nth(2n, as), scM)))) {
        return [ins, mapPut(scM, dn, sym("raw")), b01M, sarM, ubM];
      } else {
        return null;
      }
    } else if ((aok.has(dn) && (al_equal(op, "l.add") || al_equal(op, "l.sub")) && (xaListLen(as) === 2n))) {
      const s0 = xaBeLeafUtScOp(nth(0n, as), scM);
      const s1 = xaBeLeafUtScOp(nth(1n, as), scM);
      if (((!(s0 === null)) && (!(s1 === null)))) {
        return [xaAirMkInst(dI64, op, [s0, s1], null, src, null), mapPut(scM, dn, sym("scaled")), b01M, sarM, ubM];
      } else {
        return null;
      }
    } else if ((aok.has(dn) && al_equal(op, "l.mul") && (xaListLen(as) === 2n))) {
      const a0 = nth(0n, as);
      const a1 = nth(1n, as);
      const sr0 = (al_eq(xaAirVOpTag(a0), sym("var")) ? (sarM.get(xaAirVOpArg1(a0)) ?? null) : null);
      const sr1 = (al_eq(xaAirVOpTag(a1), sym("var")) ? (sarM.get(xaAirVOpArg1(a1)) ?? null) : null);
      if (((!(sr0 === null)) && (tail(sr0) === 3n))) {
        const s1 = xaBeLeafUtScOp(a1, scM);
        if ((s1 === null)) {
          return null;
        } else {
          return [
            xaAirMkInst(dI64, "l.mul", [head(sr0), s1], null, src, null),
            mapPut(scM, dn, sym("scaled")),
            b01M,
            sarM,
            ubM
          ];
        }
      } else if (((!(sr1 === null)) && (tail(sr1) === 3n))) {
        const s0 = xaBeLeafUtScOp(a0, scM);
        if ((s0 === null)) {
          return null;
        } else {
          return [
            xaAirMkInst(dI64, "l.mul", [s0, head(sr1)], null, src, null),
            mapPut(scM, dn, sym("scaled")),
            b01M,
            sarM,
            ubM
          ];
        }
      } else {
        return null;
      }
    } else if ((al_equal(op, "l.shl") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")))) {
      const s0 = xaBeLeafUtScOp(nth(0n, as), scM);
      const sh = xaAirVOpArg1(nth(1n, as));
      const u0 = xaBeLeafUtOpUb(nth(0n, as), ubM);
      const ubOk = (
        al_bool((!(u0 === null))) &&
        (
          al_bool((sh >= 1n)) &&
          (al_bool((sh <= 30n)) && al_bool((u0 <= (1000000000000000n >> (sh & 63n)))))
        )
      );
      if (((!(s0 === null)) && (aok.has(dn) || al_truthy(ubOk)))) {
        return [
          xaAirMkInst(dI64, "l.shl", [s0, nth(1n, as)], null, src, null),
          mapPut(scM, dn, sym("scaled")),
          b01M,
          sarM,
          (al_truthy(ubOk) ? mapPut(ubM, dn, al_wrap((u0 << (sh & 63n)))) : ubM)
        ];
      } else {
        return null;
      }
    } else if ((al_equal(op, "l.sar") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")))) {
      const s0 = xaBeLeafUtScOp(nth(0n, as), scM);
      const sh = xaAirVOpArg1(nth(1n, as));
      if (((!(s0 === null)) && (sh >= 1n) && (sh <= 60n))) {
        return [
          xaAirMkInst(dI64, "l.sar", [s0, nth(1n, as)], null, src, null),
          mapPut(scM, dn, sym("sar-tmp")),
          b01M,
          mapPut(sarM, dn, cons(s0, sh)),
          ubM
        ];
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

// local
function xaBeLeafUtRwInsts(insts: unknown, i: unknown, n: unknown, scM: unknown, b01M: unknown, sarM: unknown, ubM: unknown, aok: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return [reverse(acc), scM, b01M, sarM, ubM];
  } else {
    const r = xaBeLeafUtRwInst(al_vec_ref(insts, i), scM, b01M, sarM, ubM, aok);
    if ((r === null)) {
      return null;
    } else {
      return xaBeLeafUtRwInsts(insts, al_wrap((i + 1n)), n, nth(1n, r), nth(2n, r), nth(3n, r), nth(4n, r), aok, cons(nth(0n, r), acc));
    }
  }
}

/** Emit initial `l.or x 0` alias instructions for peeled guard `l.val.bits` vars onto `acc`. */
// local
function xaBeLeafUtAliasInsts(aliases: unknown, scM: unknown, acc: unknown): unknown {
  if ((aliases === null)) {
    return cons(reverse(acc), scM);
  } else {
    const a = head(aliases);
    const dn = head(a);
    const pn = tail(a);
    const ins = xaAirMkInst([[dn, "i64"]], "l.or", [[sym("var"), pn], [sym("imm-i"), 0n]], null, null, null);
    return xaBeLeafUtAliasInsts(tail(aliases), mapPut(scM, dn, sym("scaled")), cons(ins, acc));
  }
}

/** Retype entry parameters `val -> i64` and seed `sc-m` with `'scaled`. */
// local
function xaBeLeafUtRetypeParams(fps: unknown, scM: unknown, acc: unknown): unknown {
  if ((fps === null)) {
    return cons(reverse(acc), scM);
  } else {
    const pn = xaAirVParamName(head(fps));
    return xaBeLeafUtRetypeParams(tail(fps), mapPut(scM, pn, sym("scaled")), cons([pn, "i64", null], acc));
  }
}

// local
function xaBeLeafUtRwBlks(ord: unknown, idx: unknown, blks: unknown, bodyBid: unknown, nfps: unknown, alInsts: unknown, scM: unknown, b01M: unknown, sarM: unknown, ubM: unknown, aok: unknown, acc: unknown): unknown {
  if ((ord === null)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const b = head(ord);
    const blk = al_vec_ref(blks, b);
    const insts = xaAirBlkInsts(blk);
    const r = xaBeLeafUtRwInsts(insts, 0n, al_len(insts), scM, b01M, sarM, ubM, aok, null);
    if ((r === null)) {
      return null;
    } else {
      const tm = xaAirBlkTerm(blk);
      const top = al_str(xaAirTermOp(tm));
      const ta = xaAirTermArgs(tm);
      const retOk = (
        al_equal(top, "ret")
          ? (
            al_bool((xaListLen(ta) === 1n)) &&
            (
              al_eq(xaAirVOpTag(head(ta)), sym("var")) &&
              al_eq(((nth(1n, r)).get(xaAirVOpArg1(head(ta))) ?? null), sym("scaled"))
            )
          )
          : true
      );
      if ((!al_truthy(retOk))) {
        return null;
      } else {
        const isE = al_bool((b === bodyBid));
        const ni = (
          al_truthy(isE)
            ? xaAirListToVec(xaAppendFast(alInsts, nth(0n, r)))
            : xaAirListToVec(nth(0n, r))
        );
        const nb = xaAirMkBlk(idx, xaAirBlkName(blk), (al_truthy(isE) ? nfps : null), ni, tm, xaAirBlkAttrs(blk));
        return xaBeLeafUtRwBlks(tail(ord), al_wrap((idx + 1n)), blks, bodyBid, nfps, null, nth(1n, r), nth(2n, r), nth(3n, r), nth(4n, r), aok, cons(nb, acc));
      }
    }
  }
}

// local
function xaBeLeafUtAlMap(aliases: unknown, m: unknown): unknown {
  if ((aliases === null)) {
    return m;
  } else {
    return xaBeLeafUtAlMap(tail(aliases), mapPut(m, head(head(aliases)), tail(head(aliases))));
  }
}

/**
 * Sound untagged `i64 -> i64` AIR-L specialization for pure-scalar `i64`/`int` leaf exports.
 * Eliminates entry fixnum guards, `shl 3`, `sar 3`, and `and -8` when bit-exactness is proven for all 61-bit inputs.
 */
export function xaBeLeafUntagAir(fn: unknown, params: unknown, retTy: unknown): unknown {
  if ((!((al_equal(retTy, "i64") || al_equal(retTy, "int")) &&
    al_truthy(xaBeLeafUtParamsI64P(params)) &&
    al_truthy(xaBeX64LeafAirOkP(fn, params, retTy))))) {
    return null;
  } else {
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    const bi = xaAirFnBlkidx(fn);
    const ic = xaAirOptLIcIncnts(blks, 0n, nb, bi, new Map());
    const pl = xaBeLeafUtPeel(0n, blks, bi, ic, new Map(), 8n, null);
    const bodyBid = nth(0n, pl);
    const aliases = reverse(nth(1n, pl));
    const rc = xaBeLeafUtReach([bodyBid], blks, bi, new Map(), null);
    const ord = tail(rc);
    if ((!(al_truthy(xaBeLeafUtCfgOkP(ord, bodyBid, blks))))) {
      return null;
    } else {
      const pAl = xaBeLeafUtAlMap(aliases, new Map());
      const sc = xaBeLeafUtScanOrd(ord, blks, new Map(), new Map());
      const db = xaBeLeafUtDomBnds(ord, blks, bi, ic, head(sc), pAl, new Map());
      const aok = xaBeLeafUtOrdAok(ord, blks, head(sc), pAl, tail(sc), db, new Map());
      const pr = xaBeLeafUtRetypeParams(xaAirFnParams(fn), new Map(), null);
      const ar = xaBeLeafUtAliasInsts(aliases, tail(pr), null);
      const nblks = xaBeLeafUtRwBlks(ord, 0n, blks, bodyBid, head(pr), head(ar), tail(ar), new Map(), new Map(), new Map(), aok, null);
      if ((nblks === null)) {
        return null;
      } else {
        const fn0 = xaAirMkFn(
          xaAirFnName(fn),
          head(pr),
          ["i64"],
          0n,
          0n,
          nblks,
          null,
          null,
          null,
          ["noguard", "loop-opt"]
        );
        const fn1 = xaAirOptDceFn(xaAirOptLFnCore(xaAirOptRebuildFn(fn0, nblks)));
        const fn2 = xaBeLeafUntagMinClampAir(fn1);
        const chk = xaAirVerifyModOpts(xaAirMkMod("untag_chk", null, [fn2], ["privileged"]), true);
        if (al_truthy(head(chk))) {
          return fn2;
        } else {
          return null;
        }
      }
    }
  }
}

/** Build parameter-name set `pm` (`name -> t`) for an untagged `i64` leaf. */
// local
function xaBeLeafNnzPmap(fps: unknown, m: unknown): unknown {
  if ((fps === null)) {
    return m;
  } else {
    return xaBeLeafNnzPmap(tail(fps), mapPut(m, xaAirVParamName(head(fps)), true));
  }
}

/** True when every parameter name in `fps` appears in non-negative root set `nn`. */
// local
function xaBeLeafNnzAllPsP(fps: unknown, nn: unknown): unknown {
  if ((fps === null)) {
    return true;
  } else if (nn.has(xaAirVParamName(head(fps)))) {
    return xaBeLeafNnzAllPsP(tail(fps), nn);
  } else {
    return null;
  }
}

/** True when every root name in `rks` belongs to entry parameter map `pm` (rejects non-param `select`/`fxxor`/imm leaves). */
// local
function xaBeLeafNnzRootsInPmP(rks: unknown, pm: unknown): unknown {
  if ((rks === null)) {
    return true;
  } else if (pm.has(head(rks))) {
    return xaBeLeafNnzRootsInPmP(tail(rks), pm);
  } else {
    return null;
  }
}

/** Find a conjunction `b1` var `cn` in `ks` of shape `(l.ge or_tree (i 0))` whose `l.or` leaves are EXACTLY the entry params `fps`. */
// local
function xaBeLeafNnzFindGe0(ks: unknown, fps: unknown, pm: unknown, bdef: unknown): unknown {
  if ((ks === null)) {
    return null;
  } else {
    const cn = head(ks);
    const ci = (bdef.get(cn) ?? null);
    if (((!(ci === null)) &&
      al_equal(al_str(xaAirInstOp(ci)), "l.ge") &&
      (xaListLen(xaAirInstArgs(ci)) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, xaAirInstArgs(ci))), sym("var")) &&
      al_equal(nth(1n, xaAirInstArgs(ci)), [sym("imm-i"), 0n]) &&
      al_truthy((() => {
        const nn = xaBeLeafUtOrRoots([xaAirVOpArg1(nth(0n, xaAirInstArgs(ci)))], bdef, bdef, new Map(), new Map());
        return (al_truthy(xaBeLeafNnzAllPsP(fps, nn)) ? xaBeLeafNnzRootsInPmP(mapKeys(nn), pm) : null);
      })()))) {
      return cn;
    } else {
      return xaBeLeafNnzFindGe0(tail(ks), fps, pm, bdef);
    }
  }
}

/** Index param-vs-param `b <= a` comparisons in `ks` as `"b|a" -> cn`. */
// local
function xaBeLeafNnzLeMap(ks: unknown, pm: unknown, bdef: unknown, m: unknown): unknown {
  if ((ks === null)) {
    return m;
  } else {
    const cn = head(ks);
    const ci = (bdef.get(cn) ?? null);
    if ((ci === null)) {
      return xaBeLeafNnzLeMap(tail(ks), pm, bdef, m);
    } else {
      const op = al_str(xaAirInstOp(ci));
      const as = xaAirInstArgs(ci);
      if ((al_equal(op, "l.le") &&
        (xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
        pm.has(xaAirVOpArg1(nth(0n, as))) &&
        pm.has(xaAirVOpArg1(nth(1n, as))))) {
        return xaBeLeafNnzLeMap(tail(ks), pm, bdef, mapPut(m, (xaAirVOpArg1(nth(0n, as)) + ("|" + xaAirVOpArg1(nth(1n, as)))), cn));
      } else if ((al_equal(op, "l.ge") &&
        (xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
        pm.has(xaAirVOpArg1(nth(0n, as))) &&
        pm.has(xaAirVOpArg1(nth(1n, as))))) {
        return xaBeLeafNnzLeMap(tail(ks), pm, bdef, mapPut(m, (xaAirVOpArg1(nth(1n, as)) + ("|" + xaAirVOpArg1(nth(0n, as)))), cn));
      } else {
        return xaBeLeafNnzLeMap(tail(ks), pm, bdef, m);
      }
    }
  }
}

/**
 * Match `(b <= a) && (c <= a - b)` where `a, b, c` are entry params in `[0, 2^60-1]` and `a - b` is single-use.
 * Returns `(list le-cn sub-vn sub-cn a b c)` or nil.
 */
// local
function xaBeLeafNnzFindSubLe(ks: unknown, pm: unknown, lem: unknown, bdef: unknown, uc: unknown): unknown {
  if ((ks === null)) {
    return null;
  } else {
    const cn = head(ks);
    const ci = (bdef.get(cn) ?? null);
    if ((ci === null)) {
      return xaBeLeafNnzFindSubLe(tail(ks), pm, lem, bdef, uc);
    } else {
      const op = al_str(xaAirInstOp(ci));
      const as = xaAirInstArgs(ci);
      const pr = ((al_equal(op, "l.le") &&
        (xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
        pm.has(xaAirVOpArg1(nth(0n, as)))) ? cons(xaAirVOpArg1(nth(0n, as)), xaAirVOpArg1(nth(1n, as))) : ((al_equal(op, "l.ge") &&
        (xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
        pm.has(xaAirVOpArg1(nth(1n, as)))) ? cons(xaAirVOpArg1(nth(1n, as)), xaAirVOpArg1(nth(0n, as))) : null));
      const si = (
        ((!(pr === null)) && al_equal((uc.get(tail(pr)) ?? null), 1n))
          ? (bdef.get(tail(pr)) ?? null)
          : null
      );
      if (((!(si === null)) &&
        al_equal(al_str(xaAirInstOp(si)), "l.sub") &&
        (xaListLen(xaAirInstArgs(si)) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, xaAirInstArgs(si))), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, xaAirInstArgs(si))), sym("var")))) {
        const a = xaAirVOpArg1(nth(0n, xaAirInstArgs(si)));
        const b = xaAirVOpArg1(nth(1n, xaAirInstArgs(si)));
        const leCn = ((pm.has(a) && pm.has(b)) ? (lem.get((b + ("|" + a))) ?? null) : null);
        if ((!(leCn === null))) {
          return [leCn, tail(pr), cn, a, b, head(pr)];
        } else {
          return xaBeLeafNnzFindSubLe(tail(ks), pm, lem, bdef, uc);
        }
      } else {
        return xaBeLeafNnzFindSubLe(tail(ks), pm, lem, bdef, uc);
      }
    }
  }
}

/** Rewrite single-block untagged conjunction under proven `0 <= param < 2^60`, dropping constant-true terms. */
// local
function xaBeLeafNnzRwInsts(insts: unknown, i: unknown, n: unknown, trues: unknown, subM: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    const ins = al_vec_ref(insts, i);
    const ds = xaAirInstDsts(ins);
    const dn = ((pairp(ds) && (tail(ds) === null)) ? xaAirVDstName(head(ds)) : null);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const src = xaAirInstSrc(ins);
    if (((!(dn === null)) && trues.has(dn))) {
      return xaBeLeafNnzRwInsts(insts, al_wrap((i + 1n)), n, trues, subM, acc);
    } else if (((!(dn === null)) && (!(subM === null)) && al_equal(dn, nth(1n, subM)))) {
      return xaBeLeafNnzRwInsts(insts, al_wrap((i + 1n)), n, trues, subM, cons(
        xaAirMkInst(
          ds,
          "l.add",
          [[sym("var"), nth(4n, subM)], [sym("var"), nth(5n, subM)]],
          null,
          src,
          null
        ),
        acc
      ));
    } else if (((!(dn === null)) && (!(subM === null)) && al_equal(dn, nth(2n, subM)))) {
      return xaBeLeafNnzRwInsts(insts, al_wrap((i + 1n)), n, trues, subM, cons(
        xaAirMkInst(ds, "l.le", [[sym("var"), nth(1n, subM)], [sym("var"), nth(3n, subM)]], null, src, null),
        acc
      ));
    } else if (((!(dn === null)) &&
      al_equal(op, "l.zext") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      trues.has(xaAirVOpArg1(nth(1n, as))))) {
      return xaBeLeafNnzRwInsts(insts, al_wrap((i + 1n)), n, mapPut(trues, dn, true), subM, acc);
    } else if (((!(dn === null)) &&
      al_equal(op, "l.and") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")))) {
      const t0 = al_bool(trues.has(xaAirVOpArg1(nth(0n, as))));
      const t1 = al_bool(trues.has(xaAirVOpArg1(nth(1n, as))));
      if ((al_truthy(t0) && al_truthy(t1))) {
        return xaBeLeafNnzRwInsts(insts, al_wrap((i + 1n)), n, mapPut(trues, dn, true), subM, cons(xaAirMkInst(ds, "l.or", [[sym("imm-i"), 1n], [sym("imm-i"), 0n]], null, src, null), acc));
      } else if (al_truthy(t0)) {
        return xaBeLeafNnzRwInsts(insts, al_wrap((i + 1n)), n, trues, subM, cons(xaAirMkInst(ds, "l.or", [nth(1n, as), [sym("imm-i"), 0n]], null, src, null), acc));
      } else if (al_truthy(t1)) {
        return xaBeLeafNnzRwInsts(insts, al_wrap((i + 1n)), n, trues, subM, cons(xaAirMkInst(ds, "l.or", [nth(0n, as), [sym("imm-i"), 0n]], null, src, null), acc));
      } else {
        return xaBeLeafNnzRwInsts(insts, al_wrap((i + 1n)), n, trues, subM, cons(ins, acc));
      }
    } else {
      return xaBeLeafNnzRwInsts(insts, al_wrap((i + 1n)), n, trues, subM, cons(ins, acc));
    }
  }
}

/**
 * Match clamp `(l.select c_hi (i 0) (l.select c_lo (i C) expr))` (or 1-sided) and return `(list sel-lo-vn C expr-vn y-vn M)` or nil
 * when `y <= M => expr >= C` holds without 64-bit signed overflow for all 61-bit fixnums `y in [-2^60, 2^60-1]`.
 */
// local
function xaBeLeafMcMatchClamp(vn: unknown, bdef: unknown): unknown {
  const si = (bdef.get(vn) ?? null);
  if ((!((!(si === null)) &&
    al_equal(al_str(xaAirInstOp(si)), "l.select") &&
    (xaListLen(xaAirInstArgs(si)) === 3n)))) {
    return null;
  } else {
    const as = xaAirInstArgs(si);
    const a1 = nth(1n, as);
    const a2 = nth(2n, as);
    const loVn = ((al_equal(a1, [sym("imm-i"), 0n]) && al_eq(xaAirVOpTag(a2), sym("var"))) ? xaAirVOpArg1(a2) : ((al_equal(a2, [sym("imm-i"), 0n]) && al_eq(xaAirVOpTag(a1), sym("var"))) ? xaAirVOpArg1(a1) : null));
    const li = ((loVn === null) ? null : (bdef.get(loVn) ?? null));
    if ((!((!(li === null)) &&
      al_equal(al_str(xaAirInstOp(li)), "l.select") &&
      (xaListLen(xaAirInstArgs(li)) === 3n)))) {
      return null;
    } else {
      const la = xaAirInstArgs(li);
      const cv = (
        al_eq(xaAirVOpTag(nth(0n, la)), sym("var"))
          ? (bdef.get(xaAirVOpArg1(nth(0n, la))) ?? null)
          : null
      );
      const cop = ((cv === null) ? "" : al_str(xaAirInstOp(cv)));
      const cas = ((cv === null) ? null : xaAirInstArgs(cv));
      const ym = ((al_equal(cop, "l.le") &&
        (xaListLen(cas) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, cas)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, cas)), sym("imm-i"))) ? cons(xaAirVOpArg1(nth(0n, cas)), xaAirVOpArg1(nth(1n, cas))) : ((al_equal(cop, "l.lt") &&
        (xaListLen(cas) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, cas)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, cas)), sym("imm-i"))) ? cons(xaAirVOpArg1(nth(0n, cas)), (xaAirVOpArg1(nth(1n, cas)) - 1n)) : null));
      if (((!(ym === null)) &&
        al_eq(xaAirVOpTag(nth(1n, la)), sym("imm-i")) &&
        al_eq(xaAirVOpTag(nth(2n, la)), sym("var")))) {
        return [loVn, xaAirVOpArg1(nth(1n, la)), xaAirVOpArg1(nth(2n, la)), head(ym), tail(ym)];
      } else {
        return null;
      }
    }
  }
}

/** True when `ev` is `(l.sar (l.sub (i K) y) (i S))` with `S in 0..60`, `|K| <= 1e12`, and `(K - M) >> S >= C` (monotone decreasing in `y`). */
// local
function xaBeLeafMcSarGeP(ev: unknown, y: unknown, m: unknown, c: unknown, bdef: unknown): unknown {
  const ei = (bdef.get(ev) ?? null);
  if ((!((!(ei === null)) &&
    al_equal(al_str(xaAirInstOp(ei)), "l.sar") &&
    (xaListLen(xaAirInstArgs(ei)) === 2n) &&
    al_eq(xaAirVOpTag(nth(0n, xaAirInstArgs(ei))), sym("var")) &&
    al_eq(xaAirVOpTag(nth(1n, xaAirInstArgs(ei))), sym("imm-i"))))) {
    return null;
  } else {
    const s = xaAirVOpArg1(nth(1n, xaAirInstArgs(ei)));
    const di = (bdef.get(xaAirVOpArg1(nth(0n, xaAirInstArgs(ei)))) ?? null);
    if (((s >= 0n) &&
      (s <= 30n) &&
      (!(di === null)) &&
      al_equal(al_str(xaAirInstOp(di)), "l.sub") &&
      (xaListLen(xaAirInstArgs(di)) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, xaAirInstArgs(di))), sym("imm-i")) &&
      al_equal(nth(1n, xaAirInstArgs(di)), [sym("var"), y]))) {
      const k = xaAirVOpArg1(nth(0n, xaAirInstArgs(di)));
      return (
        al_bool((k >= -1000000000000n)) &&
        (
          al_bool((k <= 1000000000000n)) &&
          (
            al_bool((m >= -1000000000000n)) &&
            (
              al_bool((m <= 1000000000000n)) &&
              (al_bool(((k - m) >= 0n)) && al_bool((((k - m) >> (s & 63n)) >= c)))
            )
          )
        )
      );
    } else {
      return null;
    }
  }
}

/** Proven upper bound `hi` for a clamped variable `vn` of shape `(select (x >= H) 0 (select (x <= L) C expr))`, or nil. */
// local
function xaBeLeafMcClampHi(vn: unknown, bdef: unknown): unknown {
  const si = (bdef.get(vn) ?? null);
  const mc = xaBeLeafMcMatchClamp(vn, bdef);
  if (((si === null) ||
    (mc === null) ||
    (!(al_equal(nth(1n, xaAirInstArgs(si)), [sym("imm-i"), 0n]))))) {
    return null;
  } else {
    const sa = xaAirInstArgs(si);
    const cv = (
      al_eq(xaAirVOpTag(nth(0n, sa)), sym("var"))
        ? (bdef.get(xaAirVOpArg1(nth(0n, sa))) ?? null)
        : null
    );
    const cop = ((cv === null) ? "" : al_str(xaAirInstOp(cv)));
    const cas = ((cv === null) ? null : xaAirInstArgs(cv));
    const c = nth(1n, mc);
    const ev = nth(2n, mc);
    const x = nth(3n, mc);
    const l = nth(4n, mc);
    const h = ((al_equal(cop, "l.ge") &&
      (xaListLen(cas) === 2n) &&
      al_equal(nth(0n, cas), [sym("var"), x]) &&
      al_eq(xaAirVOpTag(nth(1n, cas)), sym("imm-i"))) ? xaAirVOpArg1(nth(1n, cas)) : ((al_equal(cop, "l.gt") &&
      (xaListLen(cas) === 2n) &&
      al_equal(nth(0n, cas), [sym("var"), x]) &&
      al_eq(xaAirVOpTag(nth(1n, cas)), sym("imm-i"))) ? (xaAirVOpArg1(nth(1n, cas)) + 1n) : null));
    if (((h === null) || (c < 0n) || (l >= h) || ((h - l) < 1n) || ((h - l) > 1000000n))) {
      return null;
    } else {
      const ei = (bdef.get(ev) ?? null);
      const eop = ((ei === null) ? "" : al_str(xaAirInstOp(ei)));
      const eas = ((ei === null) ? null : xaAirInstArgs(ei));
      const eHi = ((al_equal(eop, "l.add") &&
        (xaListLen(eas) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, eas)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, eas)), sym("var"))) ? (() => {
        const v0 = xaAirVOpArg1(nth(0n, eas));
        const v1 = xaAirVOpArg1(nth(1n, eas));
        const s0 = (bdef.get(v0) ?? null);
        const s1 = (bdef.get(v1) ?? null);
        const pr = (((!(s0 === null)) &&
          al_equal(al_str(xaAirInstOp(s0)), "l.shl") &&
          al_equal(nth(0n, xaAirInstArgs(s0)), [sym("var"), v1]) &&
          al_eq(xaAirVOpTag(nth(1n, xaAirInstArgs(s0))), sym("imm-i"))) ? cons(v1, xaAirVOpArg1(nth(1n, xaAirInstArgs(s0)))) : (((!(s1 === null)) &&
          al_equal(al_str(xaAirInstOp(s1)), "l.shl") &&
          al_equal(nth(0n, xaAirInstArgs(s1)), [sym("var"), v0]) &&
          al_eq(xaAirVOpTag(nth(1n, xaAirInstArgs(s1))), sym("imm-i"))) ? cons(v0, xaAirVOpArg1(nth(1n, xaAirInstArgs(s1)))) : null));
        const di = ((pr === null) ? null : (bdef.get(head(pr)) ?? null));
        if (((!(pr === null)) &&
          (tail(pr) >= 1n) &&
          (tail(pr) <= 20n) &&
          (!(di === null)) &&
          al_equal(al_str(xaAirInstOp(di)), "l.sub") &&
          al_equal(nth(0n, xaAirInstArgs(di)), [sym("imm-i"), h]) &&
          al_equal(nth(1n, xaAirInstArgs(di)), [sym("var"), x]))) {
          return ((h - (l + 1n)) * (al_wrap((1n << (tail(pr) & 63n))) + 1n));
        } else {
          return null;
        }
      })() : ((al_equal(eop, "l.mul") &&
        (xaListLen(eas) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, eas)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, eas)), sym("imm-i"))) ? (() => {
        const di = (bdef.get(xaAirVOpArg1(nth(0n, eas))) ?? null);
        const k = xaAirVOpArg1(nth(1n, eas));
        if (((k >= 0n) &&
          (k <= 1000000n) &&
          (!(di === null)) &&
          al_equal(al_str(xaAirInstOp(di)), "l.sub") &&
          al_equal(nth(0n, xaAirInstArgs(di)), [sym("imm-i"), h]) &&
          al_equal(nth(1n, xaAirInstArgs(di)), [sym("var"), x]))) {
          return ((h - (l + 1n)) * k);
        } else {
          return null;
        }
      })() : (al_truthy(xaBeLeafMcSarGeP(ev, x, l, 0n, bdef)) ? (() => {
        const di = (bdef.get(xaAirVOpArg1(nth(0n, eas))) ?? null);
        const s = xaAirVOpArg1(nth(1n, eas));
        const k = xaAirVOpArg1(nth(0n, xaAirInstArgs(di)));
        if ((k === h)) {
          return ((h - (l + 1n)) >> (s & 63n));
        } else {
          return null;
        }
      })() : null)));
      if (((!(eHi === null)) && (eHi <= c))) {
        return c;
      } else {
        return null;
      }
    }
  }
}

/**
 * Rewrite a single-block untagged leaf returning `min(A, B)` to drop a redundant upper clamp `B_lo = (select (y <= M) C expr)`
 * when `A <= C` is proven and `y <= M => expr >= C` without overflow across all 61-bit fixnums.
 */
// local
function xaBeLeafMcRwInsts(insts: unknown, i: unknown, n: unknown, dropVn: unknown, replVn: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    const ins = al_vec_ref(insts, i);
    const ds = xaAirInstDsts(ins);
    const dn = ((pairp(ds) && (tail(ds) === null)) ? xaAirVDstName(head(ds)) : null);
    if (al_equal(dn, dropVn)) {
      return xaBeLeafMcRwInsts(insts, al_wrap((i + 1n)), n, dropVn, replVn, cons(
        xaAirMkInst(ds, "l.or", [[sym("var"), replVn], [sym("imm-i"), 0n]], null, xaAirInstSrc(ins), null),
        acc
      ));
    } else {
      return xaBeLeafMcRwInsts(insts, al_wrap((i + 1n)), n, dropVn, replVn, cons(ins, acc));
    }
  }
}

// local
function xaBeLeafUntagMinClampAir(fn: unknown): unknown {
  const blks = xaAirFnBlocks(fn);
  if ((!(al_len(blks) === 1n))) {
    return fn;
  } else {
    const blk = al_vec_ref(blks, 0n);
    const tm = xaAirBlkTerm(blk);
    const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
    const ta = ((tm === null) ? null : xaAirTermArgs(tm));
    if ((!(al_equal(top, "ret") && (xaListLen(ta) === 1n) && al_eq(xaAirVOpTag(head(ta)), sym("var"))))) {
      return fn;
    } else {
      const rv = xaAirVOpArg1(head(ta));
      const insts = xaAirBlkInsts(blk);
      const n = al_len(insts);
      const sc = xaBeLeafUtScanInsts(insts, 0n, n, new Map(), new Map());
      const bdef = head(sc);
      const uc = xaBeLeafUtAddUc(ta, tail(sc));
      const ri = (bdef.get(rv) ?? null);
      if ((!((!(ri === null)) &&
        al_equal(al_str(xaAirInstOp(ri)), "l.select") &&
        (xaListLen(xaAirInstArgs(ri)) === 3n) &&
        al_eq(xaAirVOpTag(nth(0n, xaAirInstArgs(ri))), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, xaAirInstArgs(ri))), sym("var")) &&
        al_eq(xaAirVOpTag(nth(2n, xaAirInstArgs(ri))), sym("var"))))) {
        return fn;
      } else {
        const ra = xaAirInstArgs(ri);
        const cvn = xaAirVOpArg1(nth(0n, ra));
        const a = xaAirVOpArg1(nth(1n, ra));
        const b = xaAirVOpArg1(nth(2n, ra));
        const ci = (bdef.get(cvn) ?? null);
        const cop = ((ci === null) ? "" : al_str(xaAirInstOp(ci)));
        const cas = ((ci === null) ? null : xaAirInstArgs(ci));
        const minP = (
          al_bool((!(al_equal(a, b)))) &&
          (
            al_equal((uc.get(cvn) ?? null), 1n) &&
            (
              (
                (al_equal(cop, "l.lt") || al_equal(cop, "l.le")) &&
                (al_equal(nth(0n, cas), [sym("var"), a]) && al_equal(nth(1n, cas), [sym("var"), b]))
              ) ||
              (
                (al_equal(cop, "l.gt") || al_equal(cop, "l.ge")) &&
                (al_equal(nth(0n, cas), [sym("var"), b]) && al_equal(nth(1n, cas), [sym("var"), a]))
              )
            )
          )
        );
        const ha = ((al_truthy(minP) && al_equal((uc.get(b) ?? null), 2n)) ? xaBeLeafMcClampHi(a, bdef) : null);
        const mb = ((!(ha === null)) ? xaBeLeafMcMatchClamp(b, bdef) : null);
        const hitB = (
          ((!(mb === null)) &&
            al_equal((uc.get(nth(0n, mb)) ?? null), 1n) &&
            (ha <= nth(1n, mb)) &&
            al_truthy(xaBeLeafMcSarGeP(nth(2n, mb), nth(3n, mb), nth(4n, mb), nth(1n, mb), bdef)))
            ? cons(nth(0n, mb), nth(2n, mb))
            : null
        );
        const hb = (
          (al_truthy(minP) && (hitB === null) && al_equal((uc.get(a) ?? null), 2n))
            ? xaBeLeafMcClampHi(b, bdef)
            : null
        );
        const ma = ((!(hb === null)) ? xaBeLeafMcMatchClamp(a, bdef) : null);
        const hit = ((!(hitB === null)) ? hitB : (((!(ma === null)) &&
          al_equal((uc.get(nth(0n, ma)) ?? null), 1n) &&
          (hb <= nth(1n, ma)) &&
          al_truthy(xaBeLeafMcSarGeP(nth(2n, ma), nth(3n, ma), nth(4n, ma), nth(1n, ma), bdef))) ? cons(nth(0n, ma), nth(2n, ma)) : null));
        if ((hit === null)) {
          return fn;
        } else {
          const ni = xaAirListToVec(xaBeLeafMcRwInsts(insts, 0n, n, head(hit), tail(hit), null));
          const nblk = xaAirMkBlk(0n, xaAirBlkName(blk), xaAirBlkParams(blk), ni, tm, xaAirBlkAttrs(blk));
          const nblks = xaAirListToVec([nblk]);
          const fn0 = xaAirMkFn(
            xaAirFnName(fn),
            xaAirFnParams(fn),
            xaAirFnRets(fn),
            0n,
            0n,
            nblks,
            null,
            null,
            null,
            xaAirFnAttrs(fn)
          );
          const fn1 = xaAirOptDceFn(xaAirOptLFnCore(xaAirOptRebuildFn(fn0, nblks)));
          const chk = xaAirVerifyModOpts(xaAirMkMod("untag_mc_chk", null, [fn1], ["privileged"]), true);
          if (al_truthy(head(chk))) {
            return fn1;
          } else {
            return fn;
          }
        }
      }
    }
  }
}

/**
 * Specialize a single-block untagged `i64 -> i64` leaf whose return is an AND-conjunction requiring every param `>= 0`
 * (so any negative arg returns `0` in the caller's entry guard, and inside the hot body every param lies in `[0, 2^60-1]`).
 * Also rewrites `(b <= a) && (c <= a - b)` -> `(b + c <= a)` (zero overflow since `b + c <= 2^61 - 2 < 2^63`). Returns new fn or nil.
 */
export function xaBeLeafUntagNnzAir(fn: unknown): unknown {
  const blks = xaAirFnBlocks(fn);
  const fps = xaAirFnParams(fn);
  if (((!(al_len(blks) === 1n)) || (fps === null))) {
    return null;
  } else {
    const blk = al_vec_ref(blks, 0n);
    const tm = xaAirBlkTerm(blk);
    const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
    const ta = ((tm === null) ? null : xaAirTermArgs(tm));
    if ((!(al_equal(top, "ret") && (xaListLen(ta) === 1n) && al_eq(xaAirVOpTag(head(ta)), sym("var"))))) {
      return null;
    } else {
      const rv = xaAirVOpArg1(head(ta));
      const insts = xaAirBlkInsts(blk);
      const n = al_len(insts);
      const sc = xaBeLeafUtScanInsts(insts, 0n, n, new Map(), new Map());
      const bdef = head(sc);
      const uc = xaBeLeafUtAddUc(ta, tail(sc));
      const cs = xaBeLeafUtAndCs([rv], rv, bdef, uc, new Map());
      const ks = mapKeys(cs);
      const pm = xaBeLeafNnzPmap(fps, new Map());
      const nnC = ((al_len(cs) >= 2n) ? xaBeLeafNnzFindGe0(ks, fps, pm, bdef) : null);
      if ((nnC === null)) {
        return null;
      } else {
        const lem = xaBeLeafNnzLeMap(ks, pm, bdef, new Map());
        const subM = xaBeLeafNnzFindSubLe(ks, pm, lem, bdef, uc);
        const trues0 = mapPut(new Map(), nnC, true);
        const trues = ((subM === null) ? trues0 : mapPut(trues0, nth(0n, subM), true));
        const ni = xaAirListToVec(xaBeLeafNnzRwInsts(insts, 0n, n, trues, subM, null));
        const nblk = xaAirMkBlk(0n, xaAirBlkName(blk), xaAirBlkParams(blk), ni, tm, xaAirBlkAttrs(blk));
        const nblks = xaAirListToVec([nblk]);
        const fn0 = xaAirMkFn(xaAirFnName(fn), fps, xaAirFnRets(fn), 0n, 0n, nblks, null, null, null, xaAirFnAttrs(fn));
        const fn1 = xaAirOptDceFn(xaAirOptLFnCore(xaAirOptRebuildFn(fn0, nblks)));
        const chk = xaAirVerifyModOpts(xaAirMkMod("untag_nnz_chk", null, [fn1], ["privileged"]), true);
        if (al_truthy(head(chk))) {
          return fn1;
        } else {
          return null;
        }
      }
    }
  }
}

/**
 * Try compiling an untagged x86-64 leaf clone; returns `(cons mir nn-zero-p)` (preferring `nn-zero` when proven
 * and `params <= 5`, matching the freestanding `nn-fast-p` entry filter) or nil.
 */
export function xaBeX64LeafUntagCloneTryEx(d: unknown, flbl: unknown, idx: unknown, td: unknown): unknown {
  const params = xaFfiExpParams(d);
  const retTy = al_str(xaFfiExpRet(d));
  const cSym = xaFfiExpCSym(d);
  const win64P = ((!(td === null)) ? xaTgtWin64AbiP(td) : null);
  const hit = (idx.get(flbl) ?? null);
  if ((pairp(hit) &&
    (!al_truthy(win64P)) &&
    al_truthy(xaBeX64LeafSigOkTdP(params, retTy, null, 0n, 0n)) &&
    al_equal(stringDowncase(al_str(xaAirFnName(head(hit)))), stringDowncase(al_str(xaFfiExpAlienFn(d)))))) {
    const lfn = xaBeLeafUntagAir(head(hit), params, retTy);
    if ((lfn === null)) {
      return null;
    } else {
      const nnz = ((xaListLen(params) <= 5n) ? xaBeLeafUntagNnzAir(lfn) : null);
      const clNnz = (
        (nnz === null)
          ? null
          : xaBeX64LeafCompileCloneOpts(nnz, flbl, cSym, params, "void", null, td, true)
      );
      if ((!(clNnz === null))) {
        return cons(clNnz, true);
      } else {
        const cl = xaBeX64LeafCompileCloneOpts(lfn, flbl, cSym, params, "void", null, td, true);
        if ((cl === null)) {
          return null;
        } else {
          return cons(cl, null);
        }
      }
    }
  } else {
    return null;
  }
}

/** Try compiling an untagged AArch64 leaf clone (no `lsl #3` on args, no `asr #3` on return); returns MIR or nil. */
export function xaBeA64LeafUntagCloneTry(d: unknown, flbl: unknown, idx: unknown): unknown {
  const params = xaFfiExpParams(d);
  const retTy = al_str(xaFfiExpRet(d));
  const cSym = xaFfiExpCSym(d);
  const hit = ((idx === null) ? null : (idx.get(flbl) ?? null));
  if ((pairp(hit) &&
    al_truthy(xaBeA64LeafSigOkP(params, retTy, 0n)) &&
    al_equal(stringDowncase(al_str(xaAirFnName(head(hit)))), stringDowncase(al_str(xaFfiExpAlienFn(d)))))) {
    const lfn = xaBeLeafUntagAir(head(hit), params, retTy);
    if ((lfn === null)) {
      return null;
    } else {
      return xaBeA64LeafCompileCloneOpts(lfn, flbl, cSym, params, "void", true);
    }
  } else {
    return null;
  }
}

