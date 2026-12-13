// [Alien pure view (ts) | 107 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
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

/**
 * Emit `dst = SubWord(src)` for a 32-bit word: broadcast it to all four columns so ShiftRows is the identity, then
 * AESE against the zero key in v6 (clobbers v7).
 */
// local
function xaA64aeSubword(acc: unknown, dst: unknown, src: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("v-dup-gpr"), sym("s4"), 7n, src], __th_1);
  const __th_3 = cons([sym("v-aese"), 7n, 6n], __th_2);
  return cons([sym("v-umov-s"), dst, 7n, 0n], __th_3);
}

/** Store 32-bit words from registers `regs` to consecutive `[sp + off]` slots. */
// local
function xaA64aeStoreWords(acc: unknown, regs: unknown, off: unknown): unknown {
  if ((regs === null)) {
    return acc;
  } else {
    return xaA64aeStoreWords(cons([sym("str-w"), head(regs), 31n, off], acc), tail(regs), (off + 4n));
  }
}

/** Load 32-bit words from `[base + off]` into registers `regs`. */
// local
function xaA64aeLoadWords(acc: unknown, regs: unknown, base: unknown, off: unknown): unknown {
  if ((regs === null)) {
    return acc;
  } else {
    return xaA64aeLoadWords(cons([sym("ldr-w"), head(regs), base, off], acc), tail(regs), base, (off + 4n));
  }
}

/** Apply the FIPS 197 prefix chain `w[0] ^= t; w[i] ^= w[i-1]` over registers `regs`. */
// local
function xaA64aeChain(acc: unknown, prev: unknown, regs: unknown): unknown {
  if ((regs === null)) {
    return acc;
  } else {
    return xaA64aeChain(cons([sym("eor-r"), head(regs), head(regs), prev], acc), head(regs), tail(regs));
  }
}

/**
 * Emit one expansion step: `t` = SubWord(`src`) (rotated with rcon when `rcon` > 0), chain over `regs`, store at
 * `[sp + off]` (uses x9, x10).
 */
// local
function xaA64aeExpStep(acc: unknown, src: unknown, rcon: unknown, regs: unknown, off: unknown): unknown {
  const a0 = xaA64aeSubword(acc, 9n, src);
  const a1 = (
    (rcon > 0n)
      ? (() => {
        const __th_1 = a0;
        const __th_2 = cons([sym("ror-i32"), 9n, 9n, 8n], __th_1);
        const __th_3 = cons([sym("movz"), 10n, rcon, 0n], __th_2);
        return cons([sym("eor-r"), 9n, 9n, 10n], __th_3);
      })()
      : a0
  );
  return xaA64aeStoreWords(xaA64aeChain(a1, 9n, regs), regs, off);
}

/** AES-128 schedule rounds from words x1..x4 into `[sp + off]`. */
// local
function xaA64aeExp128Loop(acc: unknown, rcons: unknown, off: unknown): unknown {
  if ((rcons === null)) {
    return acc;
  } else {
    return xaA64aeExp128Loop(xaA64aeExpStep(acc, 4n, head(rcons), [1n, 2n, 3n, 4n], off), tail(rcons), (off + 16n));
  }
}

/** AES-256 schedule rounds from words x1..x8: even keys from SubWord(RotWord(w7)) + rcon, odd keys from SubWord(w3). */
// local
function xaA64aeExp256Loop(acc: unknown, rcons: unknown, off: unknown): unknown {
  const a1 = xaA64aeExpStep(acc, 8n, head(rcons), [1n, 2n, 3n, 4n], off);
  if ((tail(rcons) === null)) {
    return a1;
  } else {
    return xaA64aeExp256Loop(xaA64aeExpStep(a1, 4n, 0n, [5n, 6n, 7n, 8n], (off + 16n)), tail(rcons), (off + 32n));
  }
}

/** Load round keys rk[i..nr] from `[sp + 16 * i]` into v(16 + i). */
// local
function xaA64aeLoadKeys(acc: unknown, i: unknown, nr: unknown): unknown {
  if ((i > nr)) {
    return acc;
  } else {
    return xaA64aeLoadKeys(cons([sym("ldr-q"), (16n + i), 31n, (16n * i)], acc), (i + 1n), nr);
  }
}

/**
 * Expand the AES key at `[x11]` (`nr` = 10: 16 bytes, 14: 32 bytes) into `[sp + 0..]` and v16..v(16 + nr).
 * Clobbers x1..x10, v6 and v7.
 */
// local
function xaA64aeExpand(acc: unknown, nr: unknown): unknown {
  const a0 = cons([sym("v-movi0"), 6n], acc);
  return xaA64aeLoadKeys((
    (nr === 14n)
      ? xaA64aeExp256Loop(xaA64aeStoreWords(xaA64aeLoadWords(a0, [1n, 2n, 3n, 4n, 5n, 6n, 7n, 8n], 11n, 0n), [1n, 2n, 3n, 4n, 5n, 6n, 7n, 8n], 0n), [1n, 2n, 4n, 8n, 16n, 32n, 64n], 32n)
      : xaA64aeExp128Loop(xaA64aeStoreWords(xaA64aeLoadWords(a0, [1n, 2n, 3n, 4n], 11n, 0n), [1n, 2n, 3n, 4n], 0n), [1n, 2n, 4n, 8n, 16n, 32n, 64n, 128n, 27n, 54n], 16n)
  ), 0n, nr);
}

/** Apply AES rounds r..nr to block register `b` (AESE + AESMC pairs, final AESE + EOR with rk[nr]). */
// local
function xaA64aeEnc1Loop(acc: unknown, b: unknown, r: unknown, nr: unknown): unknown {
  if ((r === (nr - 1n))) {
    return cons([sym("v-eor"), b, b, (16n + nr)], cons([sym("v-aese"), b, (16n + r)], acc));
  } else {
    return xaA64aeEnc1Loop(cons([sym("v-aesmc"), b, b], cons([sym("v-aese"), b, (16n + r)], acc)), b, (r + 1n), nr);
  }
}

/** Encrypt block register `b` in place with `nr` rounds. */
// local
function xaA64aeEnc1(acc: unknown, b: unknown, nr: unknown): unknown {
  return xaA64aeEnc1Loop(acc, b, 0n, nr);
}

/** Emit one round across v0..v3, keeping each AESE/AESMC pair adjacent except in the final round. */
// local
function xaA64aeRound4(acc: unknown, r: unknown, nr: unknown, b: unknown): unknown {
  if ((b === 4n)) {
    return acc;
  } else {
    return xaA64aeRound4(cons(
      ((r === (nr - 1n)) ? [sym("v-eor"), b, b, (16n + nr)] : [sym("v-aesmc"), b, b]),
      cons([sym("v-aese"), b, (16n + r)], acc)
    ), r, nr, (b + 1n));
  }
}

/** Emit rounds in [r, end) of the four independent counter blocks. */
// local
function xaA64aeEnc4(acc: unknown, r: unknown, end: unknown, nr: unknown): unknown {
  if ((r === end)) {
    return acc;
  } else {
    return xaA64aeEnc4(xaA64aeRound4(acc, r, nr, 0n), (r + 1n), end, nr);
  }
}

/** Emit one carry-less product, initializing or XORing into its accumulator. v31 is the temporary for accumulation. */
// local
function xaA64aeProduct(acc: unknown, op: unknown, dst: unknown, a: unknown, h: unknown, first: unknown): unknown {
  if (al_truthy(first)) {
    return cons([op, dst, a, h], acc);
  } else {
    const __th_1 = acc;
    const __th_2 = cons([op, 31n, a, h], __th_1);
    return cons([sym("v-eor"), dst, dst, 31n], __th_2);
  }
}

/**
 * Accumulate a Karatsuba product in v4/v5/v6. The cross term is reconstructed once after all products are summed.
 * Clobbers `a` and v31; PMULL reduces four half-products to three using (a.lo ^ a.hi) * (h.lo ^ h.hi).
 */
// local
function xaA64aeMul(acc: unknown, a: unknown, h: unknown, first: unknown): unknown {
  const a0 = xaA64aeProduct(acc, sym("v-pmull"), 4n, a, h, first);
  const a1 = xaA64aeProduct(a0, sym("v-pmull2"), 5n, a, h, first);
  return xaA64aeProduct((() => {
    const __th_1 = a1;
    const __th_2 = cons([sym("v-ext"), 31n, a, a, 8n], __th_1);
    const __th_3 = cons([sym("v-eor"), a, a, 31n], __th_2);
    const __th_4 = cons([sym("v-ext"), 31n, h, h, 8n], __th_3);
    return cons([sym("v-eor"), 31n, 31n, h], __th_4);
  })(), sym("v-pmull"), 6n, a, 31n, first);
}

/** Recover the middle term and fold word 3 then word 2 by 0x87 (v15) to reduce to 128 bits. */
// local
function xaA64aeReduce(acc: unknown, out: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("v-eor"), 6n, 6n, 4n], __th_1);
  const __th_3 = cons([sym("v-eor"), 6n, 6n, 5n], __th_2);
  const __th_4 = cons([sym("v-ext"), 7n, 4n, 5n, 8n], __th_3);
  const __th_5 = cons([sym("v-eor"), 6n, 6n, 7n], __th_4);
  const __th_6 = cons([sym("v-pmull2"), 7n, 5n, 15n], __th_5);
  const __th_7 = cons([sym("v-eor"), 6n, 6n, 7n], __th_6);
  const __th_8 = cons([sym("v-pmull2"), 7n, 6n, 15n], __th_7);
  const __th_9 = cons([sym("v-zip1-d"), out, 4n, 6n], __th_8);
  return cons([sym("v-eor"), out, out, 7n], __th_9);
}

/** GHASH one raw block in v0 into X (v8): X = (X ^ rbit(v0)) * H. */
// local
function xaA64aeHash1(acc: unknown): unknown {
  return xaA64aeReduce(xaA64aeMul((() => {
    const __th_1 = acc;
    const __th_2 = cons([sym("v-rbit"), 0n, 0n], __th_1);
    return cons([sym("v-eor"), 0n, 0n, 8n], __th_2);
  })(), 0n, 11n, true), 8n);
}

/**
 * GHASH four blocks at [ptr]: (X ^ C0) * H^4 ^ C1 * H^3 ^ C2 * H^2 ^ C3 * H, followed by one reduction.
 * In the stitched seal loop, emit an AES round before each product and before the reduction of the previous batch.
 */
// local
function xaA64aeHash4(acc: unknown, ptr: unknown, i: unknown, nr: unknown): unknown {
  const a0 = ((nr > 0n) ? xaA64aeRound4(acc, i, nr, 0n) : acc);
  if ((i === 4n)) {
    return xaA64aeReduce(a0, 8n);
  } else {
    const a1 = (() => {
      const __th_1 = a0;
      const __th_2 = cons([sym("ldr-q"), 7n, ptr, (16n * i)], __th_1);
      return cons([sym("v-rbit"), 7n, 7n], __th_2);
    })();
    const a2 = ((i === 0n) ? cons([sym("v-eor"), 7n, 7n, 8n], a1) : a1);
    return xaA64aeHash4(xaA64aeMul(a2, 7n, (14n - i), al_bool((i === 0n))), ptr, (i + 1n), nr);
  }
}

/**
 * Copy `cnt` (1..15) bytes from `[src]` into the zeroed `[sp + 240]` block and load it into v0. The up-counting
 * frame index x16 = 240 + i < 240 + cnt bounds every stack store to the block (clobbers `src`, `cnt`, x16, x17).
 */
// local
function xaA64aePartial(acc: unknown, lbl: unknown, src: unknown, cnt: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("str-x"), 31n, 31n, 240n], __th_1);
  const __th_3 = cons([sym("str-x"), 31n, 31n, 248n], __th_2);
  const __th_4 = cons([sym("movz"), 16n, 240n, 0n], __th_3);
  const __th_5 = cons([sym("sub-i"), src, src, 240n], __th_4);
  const __th_6 = cons([sym("add-i"), cnt, cnt, 240n], __th_5);
  const __th_7 = cons([sym("lbl"), lbl], __th_6);
  const __th_8 = cons([sym("ldr-rb"), 17n, src, 16n, 0n], __th_7);
  const __th_9 = cons([sym("str-rb"), 17n, 31n, 16n, 0n], __th_8);
  const __th_10 = cons([sym("add-i"), 16n, 16n, 1n], __th_9);
  const __th_11 = cons([sym("cmp-r"), 16n, cnt], __th_10);
  const __th_12 = cons([sym("bcond"), "lo", lbl], __th_11);
  return cons([sym("ldr-q"), 0n, 31n, 240n], __th_12);
}

/**
 * GHASH `len` bytes at `[ptr]` (4-block aggregated, then 1-block, then zero-padded partial) into X; label prefix
 * `p` must be unique per call site. Clobbers `ptr` and `len` (the partial-block copy leaves them biased, not at
 * the buffer end), so callers reload them before reuse.
 */
// local
function xaA64aeHashBuf(acc: unknown, p: unknown, ptr: unknown, len_2: unknown): unknown {
  const a0 = (() => {
    const __th_1 = acc;
    const __th_2 = cons([sym("lbl"), (p + "4")], __th_1);
    const __th_3 = cons([sym("cmp-i"), len_2, 64n], __th_2);
    return cons([sym("bcond"), "lo", (p + "1")], __th_3);
  })();
  const a1 = (() => {
    const __th_1 = xaA64aeHash4(a0, ptr, 0n, 0n);
    const __th_2 = cons([sym("add-i"), ptr, ptr, 64n], __th_1);
    const __th_3 = cons([sym("sub-i"), len_2, len_2, 64n], __th_2);
    const __th_4 = cons([sym("b"), (p + "4")], __th_3);
    const __th_5 = cons([sym("lbl"), (p + "1")], __th_4);
    const __th_6 = cons([sym("cmp-i"), len_2, 16n], __th_5);
    const __th_7 = cons([sym("bcond"), "lo", (p + "r")], __th_6);
    const __th_8 = cons([sym("ldr-q"), 0n, ptr, 0n], __th_7);
    const __th_9 = cons([sym("add-i"), ptr, ptr, 16n], __th_8);
    return cons([sym("sub-i"), len_2, len_2, 16n], __th_9);
  })();
  const a2 = (() => {
    const __th_1 = xaA64aeHash1(a1);
    const __th_2 = cons([sym("b"), (p + "1")], __th_1);
    const __th_3 = cons([sym("lbl"), (p + "r")], __th_2);
    return cons([sym("cbz"), len_2, (p + "d")], __th_3);
  })();
  return cons([sym("lbl"), (p + "d")], xaA64aeHash1(xaA64aePartial(a2, (p + "c"), ptr, len_2)));
}

/** Advance the CTR state and write the next big-endian counter block into `b`. */
// local
function xaA64aeCtrNext(acc: unknown, b: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("v-add"), sym("s4"), 9n, 9n, 10n], __th_1);
  return cons([sym("v-rev32"), b, 9n], __th_2);
}

/** Load round keys rk[i..nr] from `[base + off + 16*i]` into v(16 + i). */
// local
function xaA64aeLoadKeysBase(acc: unknown, base: unknown, off: unknown, i: unknown, nr: unknown): unknown {
  if ((i > nr)) {
    return acc;
  } else {
    return xaA64aeLoadKeysBase(cons([sym("ldr-q"), (16n + i), base, (off + (16n * i))], acc), base, off, (i + 1n), nr);
  }
}

/** Store round keys v(16 + i)..v(16 + nr) into `[base + off + 16*i]`. */
// local
function xaA64aeStoreKeysBase(acc: unknown, base: unknown, off: unknown, i: unknown, nr: unknown): unknown {
  if ((i > nr)) {
    return acc;
  } else {
    return xaA64aeStoreKeysBase(cons([sym("str-q"), (16n + i), base, (off + (16n * i))], acc), base, off, (i + 1n), nr);
  }
}

/**
 * Emit the leaf prologue: frame, d8..d15 saves, ctx in x15.
 * Supports expanded schedule cache via ctx[88]=cep, ctx[96]=cmode (2=HIT: load rk[0..nr] & H^1..H^4 from cep;
 * 1=FILL: expand rk[0..nr] & H^1..H^4 and save into [cep+64] / [cep+304]; 0=uncached).
 */
// local
function xaA64aeGcmPrologue(acc: unknown, nr: unknown, p: unknown): unknown {
  const a0 = (() => {
    const __th_1 = acc;
    const __th_2 = cons([sym("sub-i"), 31n, 31n, 352n], __th_1);
    const __th_3 = cons([sym("stp-d-off"), 8n, 9n, 31n, 36n], __th_2);
    const __th_4 = cons([sym("stp-d-off"), 10n, 11n, 31n, 38n], __th_3);
    const __th_5 = cons([sym("stp-d-off"), 12n, 13n, 31n, 40n], __th_4);
    const __th_6 = cons([sym("stp-d-off"), 14n, 15n, 31n, 42n], __th_5);
    const __th_7 = cons([sym("mov-rr"), 15n, 0n], __th_6);
    const __th_8 = cons([sym("movz"), 9n, 135n, 0n], __th_7);
    const __th_9 = cons([sym("v-dup-gpr"), sym("d2"), 15n, 9n], __th_8);
    const __th_10 = cons([sym("ldr-x"), 11n, 15n, 88n], __th_9);
    const __th_11 = cons([sym("ldr-x"), 12n, 15n, 96n], __th_10);
    const __th_12 = cons([sym("cmp-i"), 12n, 2n], __th_11);
    return cons([sym("bcond"), "ne", (p + "_kexp")], __th_12);
  })();
  const a1 = (() => {
    const __th_1 = xaA64aeLoadKeysBase(a0, 11n, 64n, 0n, nr);
    const __th_2 = cons([sym("ldr-q"), 11n, 11n, 304n], __th_1);
    const __th_3 = cons([sym("ldr-q"), 12n, 11n, 320n], __th_2);
    const __th_4 = cons([sym("ldr-q"), 13n, 11n, 336n], __th_3);
    const __th_5 = cons([sym("ldr-q"), 14n, 11n, 352n], __th_4);
    const __th_6 = cons([sym("b"), (p + "_kdone")], __th_5);
    const __th_7 = cons([sym("lbl"), (p + "_kexp")], __th_6);
    return cons([sym("ldr-x"), 11n, 15n, 0n], __th_7);
  })();
  const a2 = (() => {
    const __th_1 = xaA64aeEnc1(cons([sym("v-movi0"), 0n], xaA64aeExpand(a1, nr)), 0n, nr);
    const __th_2 = cons([sym("v-rbit"), 11n, 0n], __th_1);
    return cons([sym("v-mov"), 0n, 11n], __th_2);
  })();
  const a3 = xaA64aeReduce(xaA64aeMul(a2, 0n, 11n, true), 12n);
  const a4 = xaA64aeReduce(xaA64aeMul(cons([sym("v-mov"), 0n, 12n], a3), 0n, 11n, true), 13n);
  const a5 = (() => {
    const __th_1 = xaA64aeReduce(xaA64aeMul(cons([sym("v-mov"), 0n, 13n], a4), 0n, 11n, true), 14n);
    const __th_2 = cons([sym("ldr-x"), 11n, 15n, 88n], __th_1);
    const __th_3 = cons([sym("ldr-x"), 12n, 15n, 96n], __th_2);
    const __th_4 = cons([sym("cmp-i"), 12n, 1n], __th_3);
    return cons([sym("bcond"), "ne", (p + "_kdone")], __th_4);
  })();
  const a6 = (() => {
    const __th_1 = xaA64aeStoreKeysBase(a5, 11n, 64n, 0n, nr);
    const __th_2 = cons([sym("str-q"), 11n, 11n, 304n], __th_1);
    const __th_3 = cons([sym("str-q"), 12n, 11n, 320n], __th_2);
    const __th_4 = cons([sym("str-q"), 13n, 11n, 336n], __th_3);
    const __th_5 = cons([sym("str-q"), 14n, 11n, 352n], __th_4);
    return cons([sym("lbl"), (p + "_kdone")], __th_5);
  })();
  return a6;
}

/**
 * Compute J0 in big-endian byte order into v9 (12-byte fast path or SP 800-38D §7.1 GHASH over arbitrary IV).
 * Keeps x15 = ctx and v11..v15 intact; uses [sp + 240..255] scratch.
 */
// local
function xaA64aeGcmJ0(acc: unknown, p: unknown): unknown {
  const a0 = (() => {
    const __th_1 = acc;
    const __th_2 = cons([sym("ldr-x"), 2n, 15n, 8n], __th_1);
    const __th_3 = cons([sym("ldr-x"), 3n, 15n, 80n], __th_2);
    const __th_4 = cons([sym("cmp-i"), 3n, 12n], __th_3);
    const __th_5 = cons([sym("bcond"), "ne", (p + "_j0_iv")], __th_4);
    const __th_6 = cons([sym("ldr-x"), 10n, 2n, 0n], __th_5);
    const __th_7 = cons([sym("ldr-w"), 11n, 2n, 8n], __th_6);
    const __th_8 = cons([sym("str-x"), 10n, 31n, 240n], __th_7);
    const __th_9 = cons([sym("str-w"), 11n, 31n, 248n], __th_8);
    const __th_10 = cons([sym("movz"), 12n, 256n, 1n], __th_9);
    const __th_11 = cons([sym("str-w"), 12n, 31n, 252n], __th_10);
    const __th_12 = cons([sym("ldr-q"), 9n, 31n, 240n], __th_11);
    const __th_13 = cons([sym("b"), (p + "_j0_done")], __th_12);
    const __th_14 = cons([sym("lbl"), (p + "_j0_iv")], __th_13);
    return cons([sym("v-movi0"), 8n], __th_14);
  })();
  const a1 = (() => {
    const __th_1 = xaA64aeHashBuf(a0, (p + "_iv"), 2n, 3n);
    const __th_2 = cons([sym("str-x"), 31n, 31n, 240n], __th_1);
    const __th_3 = cons([sym("ldr-x"), 14n, 15n, 80n], __th_2);
    const __th_4 = cons([sym("ubfm"), 14n, 14n, 61n, 60n], __th_3);
    const __th_5 = cons([sym("rev"), 14n, 14n], __th_4);
    const __th_6 = cons([sym("str-x"), 14n, 31n, 248n], __th_5);
    return cons([sym("ldr-q"), 0n, 31n, 240n], __th_6);
  })();
  const __th_1 = xaA64aeHash1(a1);
  const __th_2 = cons([sym("v-rbit"), 9n, 8n], __th_1);
  return cons([sym("lbl"), (p + "_j0_done")], __th_2);
}

/**
 * Emit GCM setup: J0, E(K, J0) at `[sp + 256]`, CTR state, increment, zero X, ctx fields in x3..x9.
 * Round keys v16..v(16+nr), H^1..H^4 (v11..v14), and G (v15) are already populated by xa-a64ae-gcm-prologue.
 */
// local
function xaA64aeGcmSetup(acc: unknown, nr: unknown, p: unknown): unknown {
  const a4 = cons([sym("v-mov"), 0n, 9n], xaA64aeGcmJ0(acc, p));
  const __th_1 = xaA64aeEnc1(a4, 0n, nr);
  const __th_2 = cons([sym("str-q"), 0n, 31n, 256n], __th_1);
  const __th_3 = cons([sym("v-rev32"), 9n, 9n], __th_2);
  const __th_4 = cons([sym("v-movi0"), 10n], __th_3);
  const __th_5 = cons([sym("movz"), 12n, 1n, 0n], __th_4);
  const __th_6 = cons([sym("v-ins-s"), 10n, 12n, 3n], __th_5);
  const __th_7 = cons([sym("v-movi0"), 8n], __th_6);
  const __th_8 = cons([sym("ldr-x"), 3n, 15n, 16n], __th_7);
  const __th_9 = cons([sym("ldr-x"), 4n, 15n, 24n], __th_8);
  const __th_10 = cons([sym("ldr-x"), 5n, 15n, 32n], __th_9);
  const __th_11 = cons([sym("ldr-x"), 6n, 15n, 40n], __th_10);
  const __th_12 = cons([sym("ldr-x"), 7n, 15n, 48n], __th_11);
  const __th_13 = cons([sym("ldr-x"), 8n, 15n, 56n], __th_12);
  return cons([sym("ldr-x"), 9n, 15n, 64n], __th_13);
}

/** Emit the next batch of CTR blocks in v0..v3, then load all input before storing any output. */
// local
function xaA64aeCtr4Blocks(acc: unknown, b: unknown): unknown {
  if ((b === 4n)) {
    return acc;
  } else {
    return xaA64aeCtr4Blocks(xaA64aeCtrNext(acc, b), (b + 1n));
  }
}

/** XOR the four input blocks against the just-encrypted counters and store the resulting batch. */
// local
function xaA64aeCtr4Store(acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("ldr-q"), 4n, 10n, 0n], __th_1);
  const __th_3 = cons([sym("ldr-q"), 5n, 10n, 16n], __th_2);
  const __th_4 = cons([sym("ldr-q"), 6n, 10n, 32n], __th_3);
  const __th_5 = cons([sym("ldr-q"), 7n, 10n, 48n], __th_4);
  const __th_6 = cons([sym("v-eor"), 0n, 0n, 4n], __th_5);
  const __th_7 = cons([sym("v-eor"), 1n, 1n, 5n], __th_6);
  const __th_8 = cons([sym("v-eor"), 2n, 2n, 6n], __th_7);
  const __th_9 = cons([sym("v-eor"), 3n, 3n, 7n], __th_8);
  const __th_10 = cons([sym("str-q"), 0n, 12n, 0n], __th_9);
  const __th_11 = cons([sym("str-q"), 1n, 12n, 16n], __th_10);
  const __th_12 = cons([sym("str-q"), 2n, 12n, 32n], __th_11);
  return cons([sym("str-q"), 3n, 12n, 48n], __th_12);
}

/**
 * Pipeline AES for the next batch with GHASH of the preceding batch (seal only). x13 is the pending output
 * pointer, or zero for the first batch and for every open batch, since open authenticates before this loop.
 */
// local
function xaA64aeGcmCtr4(acc: unknown, nr: unknown, p: unknown): unknown {
  const a0 = (() => {
    const __th_1 = acc;
    const __th_2 = cons([sym("lbl"), (p + "_ctr")], __th_1);
    const __th_3 = cons([sym("mov-rr"), 10n, 5n], __th_2);
    const __th_4 = cons([sym("mov-rr"), 11n, 6n], __th_3);
    const __th_5 = cons([sym("mov-rr"), 12n, 7n], __th_4);
    const __th_6 = cons([sym("movz"), 13n, 0n, 0n], __th_5);
    const __th_7 = cons([sym("lbl"), (p + "_b4")], __th_6);
    const __th_8 = cons([sym("cmp-i"), 11n, 64n], __th_7);
    return cons([sym("bcond"), "lo", (p + "_drain")], __th_8);
  })();
  const a1 = cons([sym("cbnz"), 13n, (p + "_stitched")], xaA64aeCtr4Blocks(a0, 0n));
  const a2 = (() => {
    const __th_1 = xaA64aeEnc4(a1, 0n, 5n, nr);
    const __th_2 = cons([sym("b"), (p + "_aes_rest")], __th_1);
    return cons([sym("lbl"), (p + "_stitched")], __th_2);
  })();
  const a3 = cons([sym("lbl"), (p + "_aes_rest")], xaA64aeHash4(a2, 13n, 0n, nr));
  const a4 = (() => {
    const __th_1 = xaA64aeCtr4Store(xaA64aeEnc4(a3, 5n, nr, nr));
    const __th_2 = cons([sym("cbnz"), 9n, (p + "_next4")], __th_1);
    const __th_3 = cons([sym("mov-rr"), 13n, 12n], __th_2);
    const __th_4 = cons([sym("lbl"), (p + "_next4")], __th_3);
    const __th_5 = cons([sym("add-i"), 10n, 10n, 64n], __th_4);
    const __th_6 = cons([sym("add-i"), 12n, 12n, 64n], __th_5);
    const __th_7 = cons([sym("sub-i"), 11n, 11n, 64n], __th_6);
    const __th_8 = cons([sym("b"), (p + "_b4")], __th_7);
    const __th_9 = cons([sym("lbl"), (p + "_drain")], __th_8);
    return cons([sym("cbz"), 13n, (p + "_b1")], __th_9);
  })();
  return xaA64aeHash4(a4, 13n, 0n, 0n);
}

/** Hash any remaining complete ciphertext blocks on seal; on open only XOR the keystream. */
// local
function xaA64aeGcmCtrBulk(acc: unknown, nr: unknown, p: unknown): unknown {
  const a3 = (() => {
    const __th_1 = xaA64aeGcmCtr4(acc, nr, p);
    const __th_2 = cons([sym("lbl"), (p + "_b1")], __th_1);
    const __th_3 = cons([sym("cmp-i"), 11n, 16n], __th_2);
    return cons([sym("bcond"), "lo", (p + "_rem")], __th_3);
  })();
  const a4 = (() => {
    const __th_1 = xaA64aeEnc1(xaA64aeCtrNext(a3, 0n), 0n, nr);
    const __th_2 = cons([sym("ldr-q"), 4n, 10n, 0n], __th_1);
    const __th_3 = cons([sym("v-eor"), 0n, 0n, 4n], __th_2);
    const __th_4 = cons([sym("str-q"), 0n, 12n, 0n], __th_3);
    const __th_5 = cons([sym("add-i"), 10n, 10n, 16n], __th_4);
    const __th_6 = cons([sym("add-i"), 12n, 12n, 16n], __th_5);
    const __th_7 = cons([sym("sub-i"), 11n, 11n, 16n], __th_6);
    return cons([sym("cbnz"), 9n, (p + "_b1")], __th_7);
  })();
  return cons([sym("b"), (p + "_b1")], xaA64aeHash1(a4));
}

/**
 * Emit the 0..15 byte CTR tail plus optional zero-copy 1-byte TLS 1.3 trailer (`ctx[104] = 256 | ict`, seal only).
 * Keystream lives at `[sp + 240]` and zero-padded ciphertext copy at `[sp + 272]`. Up-counting index
 * x16 = 240 + i (x17 = x16 + 32) keeps every stack access strictly inside `[sp + 240..287]`.
 */
// local
function xaA64aeGcmCtrTail(acc: unknown, nr: unknown, p: unknown): unknown {
  const a0 = (() => {
    const __th_1 = acc;
    const __th_2 = cons([sym("lbl"), (p + "_rem")], __th_1);
    const __th_3 = cons([sym("cbnz"), 11n, (p + "_hasrem")], __th_2);
    const __th_4 = cons([sym("cbnz"), 9n, (p + "_pdone")], __th_3);
    const __th_5 = cons([sym("ldr-x"), 13n, 15n, 104n], __th_4);
    const __th_6 = cons([sym("cbz"), 13n, (p + "_pdone")], __th_5);
    return cons([sym("lbl"), (p + "_hasrem")], __th_6);
  })();
  const a1 = (() => {
    const __th_1 = xaA64aeEnc1(xaA64aeCtrNext(a0, 0n), 0n, nr);
    const __th_2 = cons([sym("str-q"), 0n, 31n, 240n], __th_1);
    const __th_3 = cons([sym("str-x"), 31n, 31n, 272n], __th_2);
    const __th_4 = cons([sym("str-x"), 31n, 31n, 280n], __th_3);
    const __th_5 = cons([sym("movz"), 16n, 240n, 0n], __th_4);
    const __th_6 = cons([sym("sub-i"), 10n, 10n, 240n], __th_5);
    const __th_7 = cons([sym("sub-i"), 12n, 12n, 240n], __th_6);
    const __th_8 = cons([sym("add-i"), 11n, 11n, 240n], __th_7);
    const __th_9 = cons([sym("cmp-r"), 16n, 11n], __th_8);
    const __th_10 = cons([sym("bcond"), "hs", (p + "_rtrl")], __th_9);
    const __th_11 = cons([sym("lbl"), (p + "_rlp")], __th_10);
    const __th_12 = cons([sym("ldr-rb"), 13n, 10n, 16n, 0n], __th_11);
    const __th_13 = cons([sym("ldr-rb"), 14n, 31n, 16n, 0n], __th_12);
    const __th_14 = cons([sym("eor-r"), 13n, 13n, 14n], __th_13);
    const __th_15 = cons([sym("str-rb"), 13n, 12n, 16n, 0n], __th_14);
    const __th_16 = cons([sym("add-i"), 17n, 16n, 32n], __th_15);
    const __th_17 = cons([sym("str-rb"), 13n, 31n, 17n, 0n], __th_16);
    const __th_18 = cons([sym("add-i"), 16n, 16n, 1n], __th_17);
    const __th_19 = cons([sym("cmp-r"), 16n, 11n], __th_18);
    const __th_20 = cons([sym("bcond"), "lo", (p + "_rlp")], __th_19);
    const __th_21 = cons([sym("lbl"), (p + "_rtrl")], __th_20);
    const __th_22 = cons([sym("cbnz"), 9n, (p + "_ok")], __th_21);
    const __th_23 = cons([sym("ldr-x"), 13n, 15n, 104n], __th_22);
    const __th_24 = cons([sym("cbz"), 13n, (p + "_rhash")], __th_23);
    const __th_25 = cons([sym("ubfm"), 13n, 13n, 0n, 7n], __th_24);
    const __th_26 = cons([sym("ldr-rb"), 14n, 31n, 16n, 0n], __th_25);
    const __th_27 = cons([sym("eor-r"), 13n, 13n, 14n], __th_26);
    const __th_28 = cons([sym("str-rb"), 13n, 12n, 16n, 0n], __th_27);
    const __th_29 = cons([sym("add-i"), 17n, 16n, 32n], __th_28);
    const __th_30 = cons([sym("str-rb"), 13n, 31n, 17n, 0n], __th_29);
    const __th_31 = cons([sym("lbl"), (p + "_rhash")], __th_30);
    return cons([sym("ldr-q"), 0n, 31n, 272n], __th_31);
  })();
  const __th_1 = xaA64aeHash1(a1);
  const __th_2 = cons([sym("lbl"), (p + "_pdone")], __th_1);
  return cons([sym("cbnz"), 9n, (p + "_ok")], __th_2);
}

/**
 * Emit tag computation, seal store / open constant-time compare, and the common epilogue. Erase all 32 vector
 * registers before restoring only the AAPCS64-preserved D halves, then erase the entire frame.
 */
// local
function xaA64aeGcmFinal(acc: unknown, p: unknown): unknown {
  const a0 = (() => {
    const __th_1 = acc;
    const __th_2 = cons([sym("lbl"), (p + "_len")], __th_1);
    const __th_3 = cons([sym("ldr-x"), 13n, 15n, 24n], __th_2);
    const __th_4 = cons([sym("ldr-x"), 14n, 15n, 40n], __th_3);
    const __th_5 = cons([sym("cbnz"), 9n, (p + "_len_nt")], __th_4);
    const __th_6 = cons([sym("ldr-x"), 16n, 15n, 104n], __th_5);
    const __th_7 = cons([sym("cbz"), 16n, (p + "_len_nt")], __th_6);
    const __th_8 = cons([sym("add-i"), 14n, 14n, 1n], __th_7);
    const __th_9 = cons([sym("lbl"), (p + "_len_nt")], __th_8);
    const __th_10 = cons([sym("ubfm"), 13n, 13n, 61n, 60n], __th_9);
    const __th_11 = cons([sym("ubfm"), 14n, 14n, 61n, 60n], __th_10);
    const __th_12 = cons([sym("rev"), 13n, 13n], __th_11);
    const __th_13 = cons([sym("rev"), 14n, 14n], __th_12);
    const __th_14 = cons([sym("str-x"), 13n, 31n, 240n], __th_13);
    const __th_15 = cons([sym("str-x"), 14n, 31n, 248n], __th_14);
    return cons([sym("ldr-q"), 0n, 31n, 240n], __th_15);
  })();
  const __th_1 = xaA64aeHash1(a0);
  const __th_2 = cons([sym("v-rbit"), 0n, 8n], __th_1);
  const __th_3 = cons([sym("ldr-q"), 1n, 31n, 256n], __th_2);
  const __th_4 = cons([sym("v-eor"), 0n, 0n, 1n], __th_3);
  const __th_5 = cons([sym("cbz"), 9n, (p + "_st")], __th_4);
  const __th_6 = cons([sym("ldr-q"), 1n, 8n, 0n], __th_5);
  const __th_7 = cons([sym("v-eor"), 0n, 0n, 1n], __th_6);
  const __th_8 = cons([sym("v-umov-d"), 13n, 0n, 0n], __th_7);
  const __th_9 = cons([sym("v-umov-d"), 14n, 0n, 1n], __th_8);
  const __th_10 = cons([sym("orr-r"), 13n, 13n, 14n], __th_9);
  const __th_11 = cons([sym("cbz"), 13n, (p + "_ctr")], __th_10);
  const __th_12 = cons([sym("movz"), 0n, 0n, 0n], __th_11);
  const __th_13 = cons([sym("b"), (p + "_ret")], __th_12);
  const __th_14 = cons([sym("lbl"), (p + "_st")], __th_13);
  const __th_15 = cons([sym("str-q"), 0n, 8n, 0n], __th_14);
  const __th_16 = cons([sym("lbl"), (p + "_ok")], __th_15);
  const __th_17 = cons([sym("movz"), 0n, 1n, 0n], __th_16);
  const __th_18 = cons([sym("lbl"), (p + "_ret")], __th_17);
  const __th_19 = xaA64aeWipeAllVregs(__th_18);
  const __th_20 = cons([sym("ldp-d-off"), 8n, 9n, 31n, 36n], __th_19);
  const __th_21 = cons([sym("ldp-d-off"), 10n, 11n, 31n, 38n], __th_20);
  const __th_22 = cons([sym("ldp-d-off"), 12n, 13n, 31n, 40n], __th_21);
  const __th_23 = cons([sym("ldp-d-off"), 14n, 15n, 31n, 42n], __th_22);
  const __th_24 = xaA64aeWipeGcmFrame(__th_23);
  const __th_25 = cons([sym("movz"), 1n, 0n, 0n], __th_24);
  const __th_26 = cons([sym("movz"), 13n, 0n, 0n], __th_25);
  const __th_27 = cons([sym("movz"), 14n, 0n, 0n], __th_26);
  const __th_28 = cons([sym("movz"), 17n, 0n, 0n], __th_27);
  const __th_29 = cons([sym("add-i"), 31n, 31n, 352n], __th_28);
  const __th_30 = cons([sym("str-x"), 31n, 28n, 224n], __th_29);
  return cons([sym("ret")], __th_30);
}

/**
 * Emit a complete AES-GCM leaf at label `lbl` for `nr` rounds with local label prefix `p`.
 * Flow: AAD hash; open hashes the ciphertext, verifies, then runs CTR; seal runs CTR + hash, then the tag.
 */
// local
function xaA64aeGcmIr(lbl: unknown, nr: unknown, p: unknown): unknown {
  const a0 = xaA64aeGcmSetup(xaA64aeGcmPrologue([[sym("lbl"), lbl]], nr, p), nr, p);
  const a1 = cons([sym("cbz"), 9n, (p + "_ctr")], xaA64aeHashBuf(a0, (p + "_aad"), 3n, 4n));
  const a2 = (() => {
    const __th_1 = a1;
    const __th_2 = cons([sym("mov-rr"), 10n, 5n], __th_1);
    return cons([sym("mov-rr"), 11n, 6n], __th_2);
  })();
  const a3 = cons([sym("b"), (p + "_len")], xaA64aeHashBuf(a2, (p + "_auth"), 10n, 11n));
  const a4 = xaA64aeGcmCtrTail(xaA64aeGcmCtrBulk(a3, nr, p), nr, p);
  return reverse(xaA64aeGcmFinal(a4, p));
}

/**
 * Zero v0..v7 and v16..v31, then store v0 over the frame `[sp + 0, n)` (round keys and scratch blocks), so no key
 * schedule, keystream or GHASH state survives a leaf's return.
 */
// local
function xaA64aeWipeTail(n: unknown, acc: unknown): unknown {
  return xaA64aeWipeFrame(xaA64aeZeroVregs(acc, [
    0n,
    1n,
    2n,
    3n,
    4n,
    5n,
    6n,
    7n,
    16n,
    17n,
    18n,
    19n,
    20n,
    21n,
    22n,
    23n,
    24n,
    25n,
    26n,
    27n,
    28n,
    29n,
    30n,
    31n
  ]), 0n, n);
}

/** Wipe all vector registers, before restoring the eight callee-saved D halves. */
// local
function xaA64aeWipeAllVregs(acc: unknown): unknown {
  return xaA64aeZeroVregs(acc, [
    0n,
    1n,
    2n,
    3n,
    4n,
    5n,
    6n,
    7n,
    8n,
    9n,
    10n,
    11n,
    12n,
    13n,
    14n,
    15n,
    16n,
    17n,
    18n,
    19n,
    20n,
    21n,
    22n,
    23n,
    24n,
    25n,
    26n,
    27n,
    28n,
    29n,
    30n,
    31n
  ]);
}

/** Erase the entire GCM frame, including the now-restored saved D register pairs. */
// local
function xaA64aeWipeGcmFrame(acc: unknown): unknown {
  return xaA64aeWipeFrame(acc, 0n, 352n);
}

/** Emit zero stores of v0 over `[sp + off, n)` in 16-byte steps. */
// local
function xaA64aeWipeFrame(acc: unknown, off: unknown, n: unknown): unknown {
  if ((off >= n)) {
    return acc;
  } else {
    return xaA64aeWipeFrame(cons([sym("str-q"), 0n, 31n, off], acc), (off + 16n), n);
  }
}

/** Clear scalar registers that held key schedule words, limbs, or tag differences. */
// local
function xaA64aeZeroGprs(regs: unknown, acc: unknown): unknown {
  if ((regs === null)) {
    return acc;
  } else {
    return xaA64aeZeroGprs(tail(regs), cons([sym("movz"), head(regs), 0n, 0n], acc));
  }
}

/** Apply ARMv8 AES decryption rounds r down to 1 on block register `b` (forward round keys in v16..v(16+nr), scratch v7). */
// local
function xaA64aeDec1Loop(acc: unknown, b: unknown, r: unknown): unknown {
  if ((r === 1n)) {
    const __th_1 = acc;
    const __th_2 = cons([sym("v-aesimc"), 7n, 17n], __th_1);
    const __th_3 = cons([sym("v-aesd"), b, 7n], __th_2);
    return cons([sym("v-eor"), b, b, 16n], __th_3);
  } else {
    return xaA64aeDec1Loop((() => {
      const __th_1 = acc;
      const __th_2 = cons([sym("v-aesimc"), 7n, (16n + r)], __th_1);
      const __th_3 = cons([sym("v-aesd"), b, 7n], __th_2);
      return cons([sym("v-aesimc"), b, b], __th_3);
    })(), b, (r - 1n));
  }
}

/** Decrypt block register `b` in place with `nr` rounds (10 or 14) from forward round keys in v16..v(16+nr). */
// local
function xaA64aeDec1(acc: unknown, b: unknown, nr: unknown): unknown {
  return xaA64aeDec1Loop((() => {
    const __th_1 = acc;
    const __th_2 = cons([sym("v-aesd"), b, (16n + nr)], __th_1);
    return cons([sym("v-aesimc"), b, b], __th_2);
  })(), b, (nr - 1n));
}

/** Emit `rt_aead_aes_ecb_hw(x0 = ctx {key, in, out, nr, is_dec}) -> 0` (AES-128/256 ECB enc/dec, full wipe). */
// local
function xaA64aeEcbGenIr(lbl: unknown): unknown {
  const a0 = (() => {
    const __th_1 = [[sym("lbl"), lbl]];
    const __th_2 = cons([sym("sub-i"), 31n, 31n, 240n], __th_1);
    const __th_3 = cons([sym("mov-rr"), 15n, 0n], __th_2);
    const __th_4 = cons([sym("ldr-x"), 11n, 15n, 0n], __th_3);
    const __th_5 = cons([sym("ldr-x"), 14n, 15n, 24n], __th_4);
    const __th_6 = cons([sym("cmp-i"), 14n, 14n], __th_5);
    return cons([sym("bcond"), "eq", ".La_aecb_256"], __th_6);
  })();
  const a1 = (() => {
    const __th_1 = xaA64aeExpand(a0, 10n);
    const __th_2 = cons([sym("ldr-x"), 12n, 15n, 8n], __th_1);
    const __th_3 = cons([sym("ldr-q"), 0n, 12n, 0n], __th_2);
    const __th_4 = cons([sym("ldr-x"), 14n, 15n, 32n], __th_3);
    return cons([sym("cbnz"), 14n, ".La_aecb_128d"], __th_4);
  })();
  const a2 = (() => {
    const __th_1 = xaA64aeEnc1(a1, 0n, 10n);
    const __th_2 = cons([sym("b"), ".La_aecb_st"], __th_1);
    return cons([sym("lbl"), ".La_aecb_128d"], __th_2);
  })();
  const a3 = (() => {
    const __th_1 = xaA64aeDec1(a2, 0n, 10n);
    const __th_2 = cons([sym("b"), ".La_aecb_st"], __th_1);
    return cons([sym("lbl"), ".La_aecb_256"], __th_2);
  })();
  const a4 = (() => {
    const __th_1 = xaA64aeExpand(a3, 14n);
    const __th_2 = cons([sym("ldr-x"), 12n, 15n, 8n], __th_1);
    const __th_3 = cons([sym("ldr-q"), 0n, 12n, 0n], __th_2);
    const __th_4 = cons([sym("ldr-x"), 14n, 15n, 32n], __th_3);
    return cons([sym("cbnz"), 14n, ".La_aecb_256d"], __th_4);
  })();
  const a5 = (() => {
    const __th_1 = xaA64aeEnc1(a4, 0n, 14n);
    const __th_2 = cons([sym("b"), ".La_aecb_st"], __th_1);
    return cons([sym("lbl"), ".La_aecb_256d"], __th_2);
  })();
  return reverse(
    (() => {
      const __th_1 = xaA64aeDec1(a5, 0n, 14n);
      const __th_2 = cons([sym("lbl"), ".La_aecb_st"], __th_1);
      const __th_3 = cons([sym("ldr-x"), 13n, 15n, 16n], __th_2);
      const __th_4 = cons([sym("str-q"), 0n, 13n, 0n], __th_3);
      const __th_5 = xaA64aeWipeTail(240n, __th_4);
      const __th_6 = xaA64aeZeroGprs([1n, 2n, 3n, 4n, 5n, 6n, 7n, 8n, 9n], __th_5);
      const __th_7 = cons([sym("add-i"), 31n, 31n, 240n], __th_6);
      const __th_8 = cons([sym("movz"), 0n, 0n, 0n], __th_7);
      const __th_9 = cons([sym("str-x"), 31n, 28n, 224n], __th_8);
      return cons([sym("ret")], __th_9);
    })()
  );
}

/** Emit `rt_aead_aes128_cbcmac_hw(x0 = ctx {key, iv, in, nblocks, out}) -> 0` (1 key expansion, full wipe). */
// local
function xaA64aeCbcmacIr(lbl: unknown): unknown {
  const a0 = xaA64aeExpand((() => {
    const __th_1 = [[sym("lbl"), lbl]];
    const __th_2 = cons([sym("sub-i"), 31n, 31n, 176n], __th_1);
    const __th_3 = cons([sym("mov-rr"), 15n, 0n], __th_2);
    return cons([sym("ldr-x"), 11n, 15n, 0n], __th_3);
  })(), 10n);
  const a1 = (() => {
    const __th_1 = a0;
    const __th_2 = cons([sym("ldr-x"), 12n, 15n, 8n], __th_1);
    const __th_3 = cons([sym("ldr-q"), 0n, 12n, 0n], __th_2);
    const __th_4 = cons([sym("ldr-x"), 12n, 15n, 16n], __th_3);
    const __th_5 = cons([sym("ldr-x"), 13n, 15n, 24n], __th_4);
    const __th_6 = cons([sym("lbl"), ".La_cm_lp"], __th_5);
    const __th_7 = cons([sym("cbz"), 13n, ".La_cm_dn"], __th_6);
    const __th_8 = cons([sym("ldr-q"), 1n, 12n, 0n], __th_7);
    return cons([sym("v-eor"), 0n, 0n, 1n], __th_8);
  })();
  return reverse(
    (() => {
      const __th_1 = xaA64aeEnc1(a1, 0n, 10n);
      const __th_2 = cons([sym("add-i"), 12n, 12n, 16n], __th_1);
      const __th_3 = cons([sym("sub-i"), 13n, 13n, 1n], __th_2);
      const __th_4 = cons([sym("b"), ".La_cm_lp"], __th_3);
      const __th_5 = cons([sym("lbl"), ".La_cm_dn"], __th_4);
      const __th_6 = cons([sym("ldr-x"), 13n, 15n, 32n], __th_5);
      const __th_7 = cons([sym("str-q"), 0n, 13n, 0n], __th_6);
      const __th_8 = xaA64aeWipeTail(176n, __th_7);
      const __th_9 = xaA64aeZeroGprs([1n, 2n, 3n, 4n, 9n], __th_8);
      const __th_10 = cons([sym("add-i"), 31n, 31n, 176n], __th_9);
      const __th_11 = cons([sym("movz"), 0n, 0n, 0n], __th_10);
      const __th_12 = cons([sym("str-x"), 31n, 28n, 224n], __th_11);
      return cons([sym("ret")], __th_12);
    })()
  );
}

/** Emit `rt_aead_aes128_ctr_hw(x0 = ctx {key, iv, in, in_len, out}) -> 0` (4-block CTR32BE, full wipe). */
// local
function xaA64aeCtrIr(lbl: unknown): unknown {
  const a0 = xaA64aeExpand((() => {
    const __th_1 = [[sym("lbl"), lbl]];
    const __th_2 = cons([sym("sub-i"), 31n, 31n, 192n], __th_1);
    const __th_3 = cons([sym("mov-rr"), 15n, 0n], __th_2);
    return cons([sym("ldr-x"), 11n, 15n, 0n], __th_3);
  })(), 10n);
  const a1 = (() => {
    const __th_1 = a0;
    const __th_2 = cons([sym("ldr-x"), 12n, 15n, 8n], __th_1);
    const __th_3 = cons([sym("ldr-q"), 27n, 12n, 0n], __th_2);
    const __th_4 = cons([sym("v-rev32"), 27n, 27n], __th_3);
    const __th_5 = cons([sym("v-movi0"), 28n], __th_4);
    const __th_6 = cons([sym("movz"), 12n, 1n, 0n], __th_5);
    const __th_7 = cons([sym("v-ins-s"), 28n, 12n, 3n], __th_6);
    const __th_8 = cons([sym("ldr-x"), 10n, 15n, 16n], __th_7);
    const __th_9 = cons([sym("ldr-x"), 11n, 15n, 24n], __th_8);
    const __th_10 = cons([sym("ldr-x"), 12n, 15n, 32n], __th_9);
    const __th_11 = cons([sym("lbl"), ".La_ctr_b4"], __th_10);
    const __th_12 = cons([sym("cmp-i"), 11n, 64n], __th_11);
    const __th_13 = cons([sym("bcond"), "lo", ".La_ctr_b1"], __th_12);
    const __th_14 = cons([sym("v-rev32"), 0n, 27n], __th_13);
    const __th_15 = cons([sym("v-add"), sym("s4"), 27n, 27n, 28n], __th_14);
    const __th_16 = cons([sym("v-rev32"), 1n, 27n], __th_15);
    const __th_17 = cons([sym("v-add"), sym("s4"), 27n, 27n, 28n], __th_16);
    const __th_18 = cons([sym("v-rev32"), 2n, 27n], __th_17);
    const __th_19 = cons([sym("v-add"), sym("s4"), 27n, 27n, 28n], __th_18);
    const __th_20 = cons([sym("v-rev32"), 3n, 27n], __th_19);
    return cons([sym("v-add"), sym("s4"), 27n, 27n, 28n], __th_20);
  })();
  const a2 = (() => {
    const __th_1 = xaA64aeCtr4Store(xaA64aeEnc4(a1, 0n, 10n, 10n));
    const __th_2 = cons([sym("add-i"), 10n, 10n, 64n], __th_1);
    const __th_3 = cons([sym("add-i"), 12n, 12n, 64n], __th_2);
    const __th_4 = cons([sym("sub-i"), 11n, 11n, 64n], __th_3);
    const __th_5 = cons([sym("b"), ".La_ctr_b4"], __th_4);
    const __th_6 = cons([sym("lbl"), ".La_ctr_b1"], __th_5);
    const __th_7 = cons([sym("cmp-i"), 11n, 16n], __th_6);
    const __th_8 = cons([sym("bcond"), "lo", ".La_ctr_rem"], __th_7);
    const __th_9 = cons([sym("v-rev32"), 0n, 27n], __th_8);
    return cons([sym("v-add"), sym("s4"), 27n, 27n, 28n], __th_9);
  })();
  const a3 = (() => {
    const __th_1 = xaA64aeEnc1(a2, 0n, 10n);
    const __th_2 = cons([sym("ldr-q"), 4n, 10n, 0n], __th_1);
    const __th_3 = cons([sym("v-eor"), 0n, 0n, 4n], __th_2);
    const __th_4 = cons([sym("str-q"), 0n, 12n, 0n], __th_3);
    const __th_5 = cons([sym("add-i"), 10n, 10n, 16n], __th_4);
    const __th_6 = cons([sym("add-i"), 12n, 12n, 16n], __th_5);
    const __th_7 = cons([sym("sub-i"), 11n, 11n, 16n], __th_6);
    const __th_8 = cons([sym("b"), ".La_ctr_b1"], __th_7);
    const __th_9 = cons([sym("lbl"), ".La_ctr_rem"], __th_8);
    const __th_10 = cons([sym("cbz"), 11n, ".La_ctr_dn"], __th_9);
    return cons([sym("v-rev32"), 0n, 27n], __th_10);
  })();
  return reverse(
    (() => {
      const __th_1 = xaA64aeEnc1(a3, 0n, 10n);
      const __th_2 = cons([sym("str-q"), 0n, 31n, 176n], __th_1);
      const __th_3 = cons([sym("movz"), 16n, 176n, 0n], __th_2);
      const __th_4 = cons([sym("sub-i"), 10n, 10n, 176n], __th_3);
      const __th_5 = cons([sym("sub-i"), 12n, 12n, 176n], __th_4);
      const __th_6 = cons([sym("add-i"), 11n, 11n, 176n], __th_5);
      const __th_7 = cons([sym("lbl"), ".La_ctr_rlp"], __th_6);
      const __th_8 = cons([sym("ldr-rb"), 13n, 10n, 16n, 0n], __th_7);
      const __th_9 = cons([sym("ldr-rb"), 14n, 31n, 16n, 0n], __th_8);
      const __th_10 = cons([sym("eor-r"), 13n, 13n, 14n], __th_9);
      const __th_11 = cons([sym("str-rb"), 13n, 12n, 16n, 0n], __th_10);
      const __th_12 = cons([sym("add-i"), 16n, 16n, 1n], __th_11);
      const __th_13 = cons([sym("cmp-r"), 16n, 11n], __th_12);
      const __th_14 = cons([sym("bcond"), "lo", ".La_ctr_rlp"], __th_13);
      const __th_15 = cons([sym("lbl"), ".La_ctr_dn"], __th_14);
      const __th_16 = xaA64aeWipeTail(192n, __th_15);
      const __th_17 = xaA64aeZeroGprs([1n, 2n, 3n, 4n, 9n, 13n, 14n], __th_16);
      const __th_18 = cons([sym("add-i"), 31n, 31n, 192n], __th_17);
      const __th_19 = cons([sym("movz"), 0n, 0n, 0n], __th_18);
      const __th_20 = cons([sym("str-x"), 31n, 28n, 224n], __th_19);
      return cons([sym("ret")], __th_20);
    })()
  );
}

/** Emit `rt_aead_aes128_ecb_hw(x0 = ctx {key, in, out}) -> 0`, wiping the scalar and vector schedule and its frame. */
// local
function xaA64aeEcbIr(lbl: unknown): unknown {
  const a0 = xaA64aeExpand((() => {
    const __th_1 = [[sym("lbl"), lbl]];
    const __th_2 = cons([sym("sub-i"), 31n, 31n, 176n], __th_1);
    return cons([sym("ldr-x"), 11n, 0n, 0n], __th_2);
  })(), 10n);
  return reverse(
    (() => {
      const __th_1 = xaA64aeEnc1((() => {
        const __th_1 = a0;
        const __th_2 = cons([sym("ldr-x"), 12n, 0n, 8n], __th_1);
        return cons([sym("ldr-q"), 0n, 12n, 0n], __th_2);
      })(), 0n, 10n);
      const __th_2 = cons([sym("ldr-x"), 13n, 0n, 16n], __th_1);
      const __th_3 = cons([sym("str-q"), 0n, 13n, 0n], __th_2);
      const __th_4 = xaA64aeWipeTail(176n, __th_3);
      const __th_5 = xaA64aeZeroGprs([1n, 2n, 3n, 4n, 9n], __th_4);
      const __th_6 = cons([sym("add-i"), 31n, 31n, 176n], __th_5);
      const __th_7 = cons([sym("movz"), 0n, 0n, 0n], __th_6);
      const __th_8 = cons([sym("str-x"), 31n, 28n, 224n], __th_7);
      return cons([sym("ret")], __th_8);
    })()
  );
}

/** Little-endian 32-bit word of the bytes of `s` at `off..off+3`, zero past the end. */
// local
function xaA64aeStrU32(s: unknown, off: unknown): unknown {
  const b0 = ((off < al_len(s)) ? al_at(s, off) : 0n);
  const b1 = (((off + 1n) < al_len(s)) ? al_at(s, (off + 1n)) : 0n);
  const b2 = (((off + 2n) < al_len(s)) ? al_at(s, (off + 2n)) : 0n);
  const b3 = (((off + 3n) < al_len(s)) ? al_at(s, (off + 3n)) : 0n);
  return (b0 + (256n * (b1 + (256n * (b2 + (256n * b3))))));
}

/** Materialize the NUL-terminated string `s` at `[sp + off..]` with movz/movk + str-w (uses x12). */
// local
function xaA64aeStackStr(acc: unknown, s: unknown, off: unknown): unknown {
  if ((off > al_len(s))) {
    return acc;
  } else {
    return xaA64aeStackStr(cons([sym("str-w"), 12n, 31n, off], xaBeA64EmitImm64Onto(12n, xaA64aeStrU32(s, off), acc)), s, (off + 4n));
  }
}

/** Emit `x = rotl(x, n)` on 4 lanes through the temporary `t` (rotate by 16 is one REV32 on halfwords). */
// local
function xaA64ccRot(acc: unknown, x: unknown, t: unknown, n: unknown): unknown {
  if ((n === 16n)) {
    return cons([sym("v-rev32-h"), x, x], acc);
  } else {
    const __th_1 = acc;
    const __th_2 = cons([sym("v-shl-s4"), t, x, n], __th_1);
    const __th_3 = cons([sym("v-sri-s4"), t, x, (32n - n)], __th_2);
    return cons([sym("v-mov"), x, t], __th_3);
  }
}

/** Emit `w[x] += w[y]` (4 lanes) for every quarter round in `qs`. */
// local
function xaA64ccAdds(acc: unknown, qs: unknown, x: unknown, y: unknown): unknown {
  if ((qs === null)) {
    return acc;
  } else {
    return xaA64ccAdds(cons([sym("v-add"), sym("s4"), nth(x, head(qs)), nth(x, head(qs)), nth(y, head(qs))], acc), tail(qs), x, y);
  }
}

/** Emit `w[z] ^= w[x]` for every quarter round in `qs`. */
// local
function xaA64ccEors(acc: unknown, qs: unknown, z: unknown, x: unknown): unknown {
  if ((qs === null)) {
    return acc;
  } else {
    return xaA64ccEors(cons([sym("v-eor"), nth(z, head(qs)), nth(z, head(qs)), nth(x, head(qs))], acc), tail(qs), z, x);
  }
}

/** Rotate word `z` of every quarter round in `qs` by `n`, each through its own temporary from v`t`. */
// local
function xaA64ccRots(acc: unknown, qs: unknown, z: unknown, n: unknown, t: unknown): unknown {
  if ((qs === null)) {
    return acc;
  } else {
    return xaA64ccRots(xaA64ccRot(acc, nth(z, head(qs)), t, n), tail(qs), z, n, (t + 1n));
  }
}

/**
 * Emit one ChaCha20 step `w[x] += w[y]; w[z] ^= w[x]; w[z] <<<= n` for every quarter round in `qs` (temporaries
 * v16..v19).
 */
// local
function xaA64ccStep(acc: unknown, qs: unknown, x: unknown, y: unknown, z: unknown, n: unknown): unknown {
  return xaA64ccRots(xaA64ccEors(xaA64ccAdds(acc, qs, x, y), qs, z, x), qs, z, n, 16n);
}

/** Emit the 4 quarter rounds `qs` (each (a b c d) word registers) interleaved step by step. */
// local
function xaA64ccQr4(acc: unknown, qs: unknown): unknown {
  const a0 = xaA64ccStep(acc, qs, 0n, 1n, 3n, 16n);
  const a1 = xaA64ccStep(a0, qs, 2n, 3n, 1n, 12n);
  const a2 = xaA64ccStep(a1, qs, 0n, 1n, 3n, 8n);
  return xaA64ccStep(a2, qs, 2n, 3n, 1n, 7n);
}

/** Emit one double round: 4 column quarter rounds, then 4 diagonal ones. */
// local
function xaA64ccDround(acc: unknown): unknown {
  return xaA64ccQr4(xaA64ccQr4(acc, [[0n, 4n, 8n, 12n], [1n, 5n, 9n, 13n], [2n, 6n, 10n, 14n], [3n, 7n, 11n, 15n]]), [[0n, 5n, 10n, 15n], [1n, 6n, 11n, 12n], [2n, 7n, 8n, 13n], [3n, 4n, 9n, 14n]]);
}

/** Emit `[sp + off] = splat(w9)` through v16. */
// local
function xaA64ccSplat(acc: unknown, off: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("v-dup-gpr"), sym("s4"), 16n, 9n], __th_1);
  return cons([sym("str-q"), 16n, 31n, off], __th_2);
}

/** Emit the splats of the 32-bit words at `[base + 4 i]`, i = 0.., into frame slots from `off`. */
// local
function xaA64ccSplatWords(acc: unknown, base: unknown, i: unknown, n: unknown, off: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    return xaA64ccSplatWords(xaA64ccSplat(cons([sym("ldr-w"), 9n, base, (4n * i)], acc), (off + (16n * i))), base, (i + 1n), n, off);
  }
}

/** Emit the sigma constant splats into frame slots 0..3. */
// local
function xaA64ccSigma(acc: unknown, ws: unknown, i: unknown): unknown {
  if ((ws === null)) {
    return acc;
  } else {
    return xaA64ccSigma(xaA64ccSplat(xaBeA64EmitImm64Onto(9n, head(ws), acc), (16n * i)), tail(ws), (i + 1n));
  }
}

/** Emit the initial state splats, with block counters 0..3 (x15 = ctx). */
// local
function xaA64ccSetup(acc: unknown): unknown {
  const a0 = xaA64ccSigma(acc, [1634760805n, 857760878n, 2036477234n, 1797285236n], 0n);
  const a1 = xaA64ccSplatWords(cons([sym("ldr-x"), 10n, 15n, 0n], a0), 10n, 0n, 8n, 64n);
  const a2 = (() => {
    const __th_1 = a1;
    const __th_2 = cons([sym("movz"), 9n, 0n, 0n], __th_1);
    const __th_3 = cons([sym("v-dup-gpr"), sym("s4"), 16n, 9n], __th_2);
    const __th_4 = cons([sym("movz"), 10n, 1n, 0n], __th_3);
    const __th_5 = cons([sym("v-ins-s"), 16n, 10n, 1n], __th_4);
    const __th_6 = cons([sym("movz"), 10n, 2n, 0n], __th_5);
    const __th_7 = cons([sym("v-ins-s"), 16n, 10n, 2n], __th_6);
    const __th_8 = cons([sym("movz"), 10n, 3n, 0n], __th_7);
    const __th_9 = cons([sym("v-ins-s"), 16n, 10n, 3n], __th_8);
    return cons([sym("str-q"), 16n, 31n, 192n], __th_9);
  })();
  return xaA64ccSplatWords(cons([sym("ldr-x"), 10n, 15n, 8n], a2), 10n, 0n, 3n, 208n);
}

/** Load two starting words at a time, or add them back to the corresponding round results. */
// local
function xaA64ccWords(acc: unknown, i: unknown, add: unknown): unknown {
  if ((i >= 16n)) {
    return acc;
  } else {
    return xaA64ccWords((
      al_truthy(add)
        ? (() => {
          const __th_1 = acc;
          const __th_2 = cons([sym("ldp-q-off"), 16n, 17n, 31n, i], __th_1);
          const __th_3 = cons([sym("v-add"), sym("s4"), i, i, 16n], __th_2);
          return cons([sym("v-add"), sym("s4"), (i + 1n), (i + 1n), 17n], __th_3);
        })()
        : cons([sym("ldp-q-off"), i, (i + 1n), 31n, i], acc)
    ), (i + 2n), add);
  }
}

/** Transpose words 4g..4g+3 into group g of each of the four consecutive keystream blocks. */
// local
function xaA64ccOutGroup(acc: unknown, g: unknown): unknown {
  const w = (4n * g);
  const off = (256n + (16n * g));
  const __th_1 = acc;
  const __th_2 = cons([sym("v-zip1-s4"), 16n, w, (w + 1n)], __th_1);
  const __th_3 = cons([sym("v-zip2-s4"), 17n, w, (w + 1n)], __th_2);
  const __th_4 = cons([sym("v-zip1-s4"), 18n, (w + 2n), (w + 3n)], __th_3);
  const __th_5 = cons([sym("v-zip2-s4"), 19n, (w + 2n), (w + 3n)], __th_4);
  const __th_6 = cons([sym("v-zip1-d"), 20n, 16n, 18n], __th_5);
  const __th_7 = cons([sym("v-zip2-d"), 21n, 16n, 18n], __th_6);
  const __th_8 = cons([sym("v-zip1-d"), 22n, 17n, 19n], __th_7);
  const __th_9 = cons([sym("v-zip2-d"), 23n, 17n, 19n], __th_8);
  const __th_10 = cons([sym("str-q"), 20n, 31n, off], __th_9);
  const __th_11 = cons([sym("str-q"), 21n, 31n, (off + 64n)], __th_10);
  const __th_12 = cons([sym("str-q"), 22n, 31n, (off + 128n)], __th_11);
  return cons([sym("str-q"), 23n, 31n, (off + 192n)], __th_12);
}

/**
 * Generate one four-block keystream batch (label prefix `p`) and continue with the pending payload chunk: `.La_cc`
 * returns to `.La_cc_chunk` (x4 = 3: the first batch, back to `.La_cc_otk`), `.La_cd` to the open decrypt loop.
 */
// local
function xaA64ccBatch(acc: unknown, p: unknown): unknown {
  const a0 = xaA64ccWords(cons([sym("lbl"), (p + "_batch")], acc), 0n, null);
  const a1 = xaA64ccDround((() => {
    const __th_1 = a0;
    const __th_2 = cons([sym("movz"), 14n, 10n, 0n], __th_1);
    return cons([sym("lbl"), (p + "_round")], __th_2);
  })());
  const a2 = xaA64ccWords((() => {
    const __th_1 = a1;
    const __th_2 = cons([sym("sub-i"), 14n, 14n, 1n], __th_1);
    return cons([sym("cbnz"), 14n, (p + "_round")], __th_2);
  })(), 0n, true);
  const a3 = (() => {
    const __th_1 = xaA64ccOutGroup(xaA64ccOutGroup(xaA64ccOutGroup(xaA64ccOutGroup(a2, 0n), 1n), 2n), 3n);
    const __th_2 = cons([sym("movz"), 14n, 4n, 0n], __th_1);
    const __th_3 = cons([sym("v-dup-gpr"), sym("s4"), 16n, 14n], __th_2);
    const __th_4 = cons([sym("ldr-q"), 17n, 31n, 192n], __th_3);
    const __th_5 = cons([sym("v-add"), sym("s4"), 17n, 17n, 16n], __th_4);
    const __th_6 = cons([sym("str-q"), 17n, 31n, 192n], __th_5);
    return cons([sym("movz"), 3n, 256n, 0n], __th_6);
  })();
  if (al_equal(p, ".La_cd")) {
    return cons([sym("b"), ".La_cd_chunk"], a3);
  } else {
    const __th_1 = a3;
    const __th_2 = cons([sym("cmp-i"), 4n, 3n], __th_1);
    const __th_3 = cons([sym("bcond"), "eq", ".La_cc_otk"], __th_2);
    return cons([sym("b"), ".La_cc_chunk"], __th_3);
  }
}

/** Clamp the one-time r from keystream block 0, save the pad s at [sp + 528], and zero the Poly1305 accumulator. */
// local
function xaA64ccPolyKey(acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("lbl"), ".La_cc_otk"], __th_1);
  const __th_3 = cons([sym("ldr-x"), 6n, 31n, 272n], __th_2);
  const __th_4 = cons([sym("ldr-x"), 7n, 31n, 280n], __th_3);
  const __th_5 = cons([sym("str-x"), 6n, 31n, 528n], __th_4);
  const __th_6 = cons([sym("str-x"), 7n, 31n, 536n], __th_5);
  const __th_7 = xaBeA64EmitImm64Onto(16n, 1152921487695413247n, __th_6);
  const __th_8 = cons([sym("ldr-x"), 11n, 31n, 256n], __th_7);
  const __th_9 = cons([sym("ldr-x"), 12n, 31n, 264n], __th_8);
  const __th_10 = cons([sym("and-r"), 11n, 11n, 16n], __th_9);
  const __th_11 = cons([sym("and-r"), 12n, 12n, 16n], __th_10);
  const __th_12 = cons([sym("and-bm"), 12n, 12n, 62n, 61n], __th_11);
  const __th_13 = cons([sym("add-r-lsr"), 13n, 12n, 12n, 2n], __th_12);
  const __th_14 = cons([sym("movz"), 8n, 0n, 0n], __th_13);
  const __th_15 = cons([sym("movz"), 9n, 0n, 0n], __th_14);
  return cons([sym("movz"), 10n, 0n, 0n], __th_15);
}

/**
 * Add block x7:x6 and its implicit 2^128 bit, then multiply by r and fold bits above 130 back with factor 5.
 * r1 is a multiple of four, hence terms crossing bit 128 use s1 = 5*r1/4. As on x86-64, the reduced high limb
 * is at most 4, so before multiplication h2 <= 6 and h2*r0, h2*s1 and the top product word fit in 64 bits.
 */
// local
function xaA64ccPolyBlock(acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("lbl"), ".La_cc_poly"], __th_1);
  const __th_3 = cons([sym("adds-r"), 8n, 8n, 6n], __th_2);
  const __th_4 = cons([sym("adcs"), 9n, 9n, 7n], __th_3);
  const __th_5 = cons([sym("adc"), 10n, 10n, 31n], __th_4);
  const __th_6 = cons([sym("add-i"), 10n, 10n, 1n], __th_5);
  const __th_7 = cons([sym("mul"), 14n, 8n, 11n], __th_6);
  const __th_8 = cons([sym("umulh"), 16n, 8n, 11n], __th_7);
  const __th_9 = cons([sym("mul"), 7n, 9n, 13n], __th_8);
  const __th_10 = cons([sym("umulh"), 6n, 9n, 13n], __th_9);
  const __th_11 = cons([sym("adds-r"), 14n, 14n, 7n], __th_10);
  const __th_12 = cons([sym("adc"), 16n, 16n, 6n], __th_11);
  const __th_13 = cons([sym("mul"), 7n, 8n, 12n], __th_12);
  const __th_14 = cons([sym("umulh"), 17n, 8n, 12n], __th_13);
  const __th_15 = cons([sym("mul"), 6n, 9n, 11n], __th_14);
  const __th_16 = cons([sym("umulh"), 9n, 9n, 11n], __th_15);
  const __th_17 = cons([sym("adds-r"), 7n, 7n, 6n], __th_16);
  const __th_18 = cons([sym("adc"), 17n, 17n, 9n], __th_17);
  const __th_19 = cons([sym("mul"), 6n, 10n, 13n], __th_18);
  const __th_20 = cons([sym("adds-r"), 7n, 7n, 6n], __th_19);
  const __th_21 = cons([sym("adc"), 17n, 17n, 31n], __th_20);
  const __th_22 = cons([sym("mul"), 6n, 10n, 11n], __th_21);
  const __th_23 = cons([sym("adds-r"), 9n, 16n, 7n], __th_22);
  const __th_24 = cons([sym("adc"), 17n, 17n, 6n], __th_23);
  const __th_25 = cons([sym("ubfm"), 6n, 17n, 2n, 63n], __th_24);
  const __th_26 = cons([sym("and-bm"), 10n, 17n, 0n, 1n], __th_25);
  const __th_27 = cons([sym("add-r-lsl"), 6n, 6n, 6n, 2n], __th_26);
  const __th_28 = cons([sym("adds-r"), 8n, 14n, 6n], __th_27);
  const __th_29 = cons([sym("adcs"), 9n, 9n, 31n], __th_28);
  const __th_30 = cons([sym("adc"), 10n, 10n, 31n], __th_29);
  const __th_31 = cons([sym("cmp-i"), 4n, 2n], __th_30);
  return cons([sym("bcond"), "ne", ".La_cc_next"], __th_31);
}

/**
 * Read a whole AAD or payload chunk: phase 0 (AAD, or the open ciphertext pass) only authenticates it, the seal
 * payload (phase 1) is transformed and the output authenticated.
 */
// local
function xaA64ccChunks(acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("lbl"), ".La_cc_next"], __th_1);
  const __th_3 = cons([sym("cbz"), 2n, ".La_cc_phase"], __th_2);
  const __th_4 = cons([sym("cbz"), 4n, ".La_cc_chunk"], __th_3);
  const __th_5 = cons([sym("cmp-i"), 3n, 512n], __th_4);
  const __th_6 = cons([sym("bcond"), "hs", ".La_cc_batch"], __th_5);
  const __th_7 = cons([sym("lbl"), ".La_cc_chunk"], __th_6);
  const __th_8 = cons([sym("cmp-i"), 2n, 16n], __th_7);
  const __th_9 = cons([sym("bcond"), "lo", ".La_cc_tail"], __th_8);
  const __th_10 = cons([sym("ldr-q"), 24n, 0n, 0n], __th_9);
  const __th_11 = cons([sym("add-i"), 0n, 0n, 16n], __th_10);
  const __th_12 = cons([sym("sub-i"), 2n, 2n, 16n], __th_11);
  const __th_13 = cons([sym("cbz"), 4n, ".La_cc_auth"], __th_12);
  const __th_14 = cons([sym("ubfm"), 17n, 3n, 0n, 8n], __th_13);
  const __th_15 = cons([sym("ldr-rq"), 25n, 31n, 17n, 0n], __th_14);
  const __th_16 = cons([sym("v-eor"), 25n, 25n, 24n], __th_15);
  const __th_17 = cons([sym("str-q"), 25n, 1n, 0n], __th_16);
  const __th_18 = cons([sym("add-i"), 1n, 1n, 16n], __th_17);
  const __th_19 = cons([sym("add-i"), 3n, 3n, 16n], __th_18);
  const __th_20 = cons([sym("v-mov"), 24n, 25n], __th_19);
  const __th_21 = cons([sym("lbl"), ".La_cc_auth"], __th_20);
  const __th_22 = cons([sym("v-umov-d"), 6n, 24n, 0n], __th_21);
  const __th_23 = cons([sym("v-umov-d"), 7n, 24n, 1n], __th_22);
  return cons([sym("b"), ".La_cc_poly"], __th_23);
}

/** Transform the last 1..15 bytes without accessing past either buffer, and zero-pad the authentication block. */
// local
function xaA64ccTail(acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("lbl"), ".La_cc_tail"], __th_1);
  const __th_3 = cons([sym("str-x"), 31n, 31n, 512n], __th_2);
  const __th_4 = cons([sym("str-x"), 31n, 31n, 520n], __th_3);
  const __th_5 = cons([sym("movz"), 16n, 0n, 0n], __th_4);
  const __th_6 = cons([sym("lbl"), ".La_cc_tail_byte"], __th_5);
  const __th_7 = cons([sym("ldr-rb"), 6n, 0n, 16n, 0n], __th_6);
  const __th_8 = cons([sym("cbz"), 4n, ".La_cc_tail_auth"], __th_7);
  const __th_9 = cons([sym("add-r"), 17n, 3n, 16n], __th_8);
  const __th_10 = cons([sym("ubfm"), 17n, 17n, 0n, 8n], __th_9);
  const __th_11 = cons([sym("ldr-rb"), 7n, 31n, 17n, 0n], __th_10);
  const __th_12 = cons([sym("eor-r"), 7n, 7n, 6n], __th_11);
  const __th_13 = cons([sym("str-rb"), 7n, 1n, 16n, 0n], __th_12);
  const __th_14 = cons([sym("cmp-i"), 5n, 0n], __th_13);
  const __th_15 = cons([sym("csel"), 6n, 7n, 6n, "eq"], __th_14);
  const __th_16 = cons([sym("lbl"), ".La_cc_tail_auth"], __th_15);
  const __th_17 = cons([sym("add-i"), 14n, 16n, 512n], __th_16);
  const __th_18 = cons([sym("str-rb"), 6n, 31n, 14n, 0n], __th_17);
  const __th_19 = cons([sym("add-i"), 16n, 16n, 1n], __th_18);
  const __th_20 = cons([sym("cmp-i"), 16n, 15n], __th_19);
  const __th_21 = cons([sym("bcond"), "hs", ".La_cc_tail_done"], __th_20);
  const __th_22 = cons([sym("cmp-r"), 16n, 2n], __th_21);
  const __th_23 = cons([sym("bcond"), "lo", ".La_cc_tail_byte"], __th_22);
  const __th_24 = cons([sym("lbl"), ".La_cc_tail_done"], __th_23);
  const __th_25 = cons([sym("movz"), 2n, 0n, 0n], __th_24);
  const __th_26 = cons([sym("ldr-x"), 6n, 31n, 512n], __th_25);
  const __th_27 = cons([sym("ldr-x"), 7n, 31n, 520n], __th_26);
  return cons([sym("b"), ".La_cc_poly"], __th_27);
}

/**
 * End a phase: after the AAD, seal starts its payload and open hashes the input ciphertext first (x4 = 0, x3 = 1);
 * then authenticate the original lengths as a final full block.
 */
// local
function xaA64ccPhase(acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("lbl"), ".La_cc_phase"], __th_1);
  const __th_3 = cons([sym("cbnz"), 4n, ".La_cc_lengths"], __th_2);
  const __th_4 = cons([sym("cmp-i"), 3n, 1n], __th_3);
  const __th_5 = cons([sym("bcond"), "eq", ".La_cc_lengths"], __th_4);
  const __th_6 = cons([sym("ldr-x"), 0n, 15n, 32n], __th_5);
  const __th_7 = cons([sym("ldr-x"), 2n, 15n, 40n], __th_6);
  const __th_8 = cons([sym("movz"), 3n, 1n, 0n], __th_7);
  const __th_9 = cons([sym("cbnz"), 5n, ".La_cc_next"], __th_8);
  const __th_10 = cons([sym("movz"), 4n, 1n, 0n], __th_9);
  const __th_11 = cons([sym("ldr-x"), 1n, 15n, 48n], __th_10);
  const __th_12 = cons([sym("movz"), 3n, 320n, 0n], __th_11);
  const __th_13 = cons([sym("b"), ".La_cc_next"], __th_12);
  const __th_14 = cons([sym("lbl"), ".La_cc_lengths"], __th_13);
  const __th_15 = cons([sym("movz"), 4n, 2n, 0n], __th_14);
  const __th_16 = cons([sym("ldr-x"), 6n, 15n, 24n], __th_15);
  return cons([sym("ldr-x"), 7n, 15n, 40n], __th_16);
}

/** Freeze h modulo 2^130-5 and add the pad modulo 2^128. The open verdict follows both tag-word comparisons. */
// local
function xaA64ccTag(acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("movz"), 14n, 5n, 0n], __th_1);
  const __th_3 = cons([sym("adds-r"), 6n, 8n, 14n], __th_2);
  const __th_4 = cons([sym("adcs"), 7n, 9n, 31n], __th_3);
  const __th_5 = cons([sym("adc"), 10n, 10n, 31n], __th_4);
  const __th_6 = cons([sym("cmp-i"), 10n, 4n], __th_5);
  const __th_7 = cons([sym("csel"), 8n, 6n, 8n, "hs"], __th_6);
  const __th_8 = cons([sym("csel"), 9n, 7n, 9n, "hs"], __th_7);
  const __th_9 = cons([sym("ldr-x"), 6n, 31n, 528n], __th_8);
  const __th_10 = cons([sym("ldr-x"), 7n, 31n, 536n], __th_9);
  const __th_11 = cons([sym("adds-r"), 8n, 8n, 6n], __th_10);
  const __th_12 = cons([sym("adc"), 9n, 9n, 7n], __th_11);
  const __th_13 = cons([sym("movz"), 0n, 1n, 0n], __th_12);
  const __th_14 = cons([sym("cbnz"), 5n, ".La_cc_verify"], __th_13);
  const __th_15 = cons([sym("ldr-x"), 14n, 15n, 56n], __th_14);
  const __th_16 = cons([sym("str-x"), 8n, 14n, 0n], __th_15);
  const __th_17 = cons([sym("str-x"), 9n, 14n, 8n], __th_16);
  const __th_18 = cons([sym("b"), ".La_cc_exit"], __th_17);
  const __th_19 = cons([sym("lbl"), ".La_cc_verify"], __th_18);
  const __th_20 = cons([sym("ldr-x"), 14n, 15n, 56n], __th_19);
  const __th_21 = cons([sym("ldr-x"), 6n, 14n, 0n], __th_20);
  const __th_22 = cons([sym("ldr-x"), 7n, 14n, 8n], __th_21);
  const __th_23 = cons([sym("eor-r"), 8n, 8n, 6n], __th_22);
  const __th_24 = cons([sym("eor-r"), 9n, 9n, 7n], __th_23);
  const __th_25 = cons([sym("orr-r"), 8n, 8n, 9n], __th_24);
  return cons([sym("cbz"), 8n, ".La_cc_decrypt"], __th_25);
}

/**
 * A mismatch returns 0 with the output untouched (open has written nothing). A match decrypts the input into the
 * output in a keystream-only loop of its own (from the kept first batch at offset 320, then `.La_cd_batch`), which
 * never reaches the hashing or verdict code again, and returns 1.
 */
// local
function xaA64ccOpenEnd(acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("movz"), 0n, 0n, 0n], __th_1);
  const __th_3 = cons([sym("b"), ".La_cc_exit"], __th_2);
  const __th_4 = cons([sym("lbl"), ".La_cc_decrypt"], __th_3);
  const __th_5 = cons([sym("ldr-x"), 0n, 15n, 32n], __th_4);
  const __th_6 = cons([sym("ldr-x"), 2n, 15n, 40n], __th_5);
  const __th_7 = cons([sym("ldr-x"), 1n, 15n, 48n], __th_6);
  const __th_8 = cons([sym("movz"), 3n, 320n, 0n], __th_7);
  const __th_9 = cons([sym("lbl"), ".La_cd_next"], __th_8);
  const __th_10 = cons([sym("cbz"), 2n, ".La_cd_done"], __th_9);
  const __th_11 = cons([sym("cmp-i"), 3n, 512n], __th_10);
  const __th_12 = cons([sym("bcond"), "hs", ".La_cd_batch"], __th_11);
  const __th_13 = cons([sym("lbl"), ".La_cd_chunk"], __th_12);
  const __th_14 = cons([sym("cmp-i"), 2n, 16n], __th_13);
  const __th_15 = cons([sym("bcond"), "lo", ".La_cd_tail"], __th_14);
  const __th_16 = cons([sym("ldr-q"), 24n, 0n, 0n], __th_15);
  const __th_17 = cons([sym("add-i"), 0n, 0n, 16n], __th_16);
  const __th_18 = cons([sym("sub-i"), 2n, 2n, 16n], __th_17);
  const __th_19 = cons([sym("ubfm"), 17n, 3n, 0n, 8n], __th_18);
  const __th_20 = cons([sym("ldr-rq"), 25n, 31n, 17n, 0n], __th_19);
  const __th_21 = cons([sym("v-eor"), 25n, 25n, 24n], __th_20);
  const __th_22 = cons([sym("str-q"), 25n, 1n, 0n], __th_21);
  const __th_23 = cons([sym("add-i"), 1n, 1n, 16n], __th_22);
  const __th_24 = cons([sym("add-i"), 3n, 3n, 16n], __th_23);
  const __th_25 = cons([sym("b"), ".La_cd_next"], __th_24);
  const __th_26 = cons([sym("lbl"), ".La_cd_tail"], __th_25);
  const __th_27 = cons([sym("movz"), 16n, 0n, 0n], __th_26);
  const __th_28 = cons([sym("lbl"), ".La_cd_byte"], __th_27);
  const __th_29 = cons([sym("ldr-rb"), 6n, 0n, 16n, 0n], __th_28);
  const __th_30 = cons([sym("add-r"), 17n, 3n, 16n], __th_29);
  const __th_31 = cons([sym("ubfm"), 17n, 17n, 0n, 8n], __th_30);
  const __th_32 = cons([sym("ldr-rb"), 7n, 31n, 17n, 0n], __th_31);
  const __th_33 = cons([sym("eor-r"), 7n, 7n, 6n], __th_32);
  const __th_34 = cons([sym("str-rb"), 7n, 1n, 16n, 0n], __th_33);
  const __th_35 = cons([sym("add-i"), 16n, 16n, 1n], __th_34);
  const __th_36 = cons([sym("cmp-r"), 16n, 2n], __th_35);
  const __th_37 = cons([sym("bcond"), "lo", ".La_cd_byte"], __th_36);
  const __th_38 = cons([sym("lbl"), ".La_cd_done"], __th_37);
  return cons([sym("movz"), 0n, 1n, 0n], __th_38);
}

/** Wipe starting words and keystream two vectors at a time with zero in v0. */
// local
function xaA64ccWipePairs(acc: unknown, i: unknown): unknown {
  if ((i >= 32n)) {
    return cons([sym("str-q"), 0n, 31n, 528n], cons([sym("str-q"), 0n, 31n, 512n], acc));
  } else {
    return xaA64ccWipePairs(cons([sym("stp-q-off"), 0n, 0n, 31n, i], acc), (i + 2n));
  }
}

/** Emit the fused leaf with one NEON round loop, one Poly1305 block body and a shared wipe epilogue. */
// local
function xaA64ccIr(lbl: unknown): unknown {
  const a0 = (() => {
    const __th_1 = [[sym("lbl"), lbl]];
    const __th_2 = cons([sym("sub-i"), 31n, 31n, 64n], __th_1);
    const __th_3 = cons([sym("stp-d-off"), 8n, 9n, 31n, 0n], __th_2);
    const __th_4 = cons([sym("stp-d-off"), 10n, 11n, 31n, 2n], __th_3);
    const __th_5 = cons([sym("stp-d-off"), 12n, 13n, 31n, 4n], __th_4);
    const __th_6 = cons([sym("stp-d-off"), 14n, 15n, 31n, 6n], __th_5);
    const __th_7 = cons([sym("sub-i"), 31n, 31n, 544n], __th_6);
    return cons([sym("mov-rr"), 15n, 0n], __th_7);
  })();
  const a1 = (() => {
    const __th_1 = xaA64ccPolyKey((() => {
      const __th_1 = xaA64ccSetup(a0);
      const __th_2 = cons([sym("movz"), 4n, 3n, 0n], __th_1);
      return cons([sym("b"), ".La_cc_batch"], __th_2);
    })());
    const __th_2 = cons([sym("ldr-x"), 0n, 15n, 16n], __th_1);
    const __th_3 = cons([sym("ldr-x"), 2n, 15n, 24n], __th_2);
    const __th_4 = cons([sym("ldr-x"), 5n, 15n, 64n], __th_3);
    return cons([sym("movz"), 4n, 0n, 0n], __th_4);
  })();
  const a2 = xaA64ccPhase(xaA64ccTail(xaA64ccChunks(a1)));
  const a3 = xaA64ccOpenEnd(xaA64ccTag(xaA64ccPolyBlock(a2)));
  const wiped = xaA64ccWipePairs(xaA64aeWipeAllVregs(cons([sym("lbl"), ".La_cc_exit"], a3)), 0n);
  const a4 = (() => {
    const __th_1 = wiped;
    const __th_2 = cons([sym("add-i"), 31n, 31n, 544n], __th_1);
    const __th_3 = cons([sym("ldp-d-off"), 8n, 9n, 31n, 0n], __th_2);
    const __th_4 = cons([sym("ldp-d-off"), 10n, 11n, 31n, 2n], __th_3);
    const __th_5 = cons([sym("ldp-d-off"), 12n, 13n, 31n, 4n], __th_4);
    const __th_6 = cons([sym("ldp-d-off"), 14n, 15n, 31n, 6n], __th_5);
    const __th_7 = cons([sym("stp-q-off"), 0n, 0n, 31n, 0n], __th_6);
    return cons([sym("stp-q-off"), 0n, 0n, 31n, 2n], __th_7);
  })();
  const a5 = xaA64aeZeroGprs([6n, 7n, 8n, 9n, 10n, 11n, 12n, 13n, 14n, 16n, 17n], a4);
  return reverse(
    xaA64ccBatch(xaA64ccBatch((() => {
      const __th_1 = a5;
      const __th_2 = cons([sym("cmp-i"), 0n, 0n], __th_1);
      const __th_3 = cons([sym("add-i"), 31n, 31n, 64n], __th_2);
      const __th_4 = cons([sym("str-x"), 31n, 28n, 224n], __th_3);
      return cons([sym("ret")], __th_4);
    })(), ".La_cc"), ".La_cd")
  );
}

/** Rotating working-state register roles (i0 i1 i2 i3 i4) of double round `d` (period 5). */
// local
function xaA64aeSha512Roles(d: unknown): unknown {
  return nth(
    al_mod(d, 5n),
    [
      [0n, 1n, 2n, 3n, 4n],
      [3n, 0n, 4n, 2n, 1n],
      [2n, 3n, 1n, 4n, 0n],
      [4n, 2n, 0n, 1n, 3n],
      [1n, 4n, 3n, 0n, 2n]
    ]
  );
}

/** Message register holding words 2(d + k) and 2(d + k) + 1. */
// local
function xaA64aeSha512Wreg(d: unknown, k: unknown): unknown {
  return (24n + al_mod((d + k), 8n));
}

/**
 * Emit double round `d` (rounds 2d, 2d + 1): add K + W, SHA512H / SHA512H2, and for d < 32 the SHA512SU0 / SHA512SU1
 * expansion of the message pair used 8 double rounds later (K table base in x4).
 */
// local
function xaA64aeSha512Dround(acc: unknown, d: unknown): unknown {
  const r = xaA64aeSha512Roles(d);
  const i0 = nth(0n, r);
  const i1 = nth(1n, r);
  const i2 = nth(2n, r);
  const i3 = nth(3n, r);
  const i4 = nth(4n, r);
  const w0 = xaA64aeSha512Wreg(d, 0n);
  const w1 = xaA64aeSha512Wreg(d, 1n);
  const w2 = xaA64aeSha512Wreg(d, 7n);
  const w3 = xaA64aeSha512Wreg(d, 4n);
  const w4 = xaA64aeSha512Wreg(d, 5n);
  const su = al_bool((d < 32n));
  const a0 = (() => {
    const __th_1 = acc;
    const __th_2 = cons([sym("ldr-q"), 16n, 4n, (16n * d)], __th_1);
    const __th_3 = cons([sym("v-add"), sym("d2"), 5n, 16n, w0], __th_2);
    const __th_4 = cons([sym("v-ext"), 6n, i2, i3, 8n], __th_3);
    const __th_5 = cons([sym("v-ext"), 5n, 5n, 5n, 8n], __th_4);
    const __th_6 = cons([sym("v-ext"), 7n, i1, i2, 8n], __th_5);
    return cons([sym("v-add"), sym("d2"), i3, i3, 5n], __th_6);
  })();
  const a1 = (
    al_truthy(su)
      ? (() => {
        const __th_1 = a0;
        const __th_2 = cons([sym("v-ext"), 5n, w3, w4, 8n], __th_1);
        return cons([sym("v-sha512su0"), w0, w1], __th_2);
      })()
      : a0
  );
  const a2 = cons([sym("v-sha512h"), i3, 6n, 7n], a1);
  const a3 = (al_truthy(su) ? cons([sym("v-sha512su1"), w0, w2, 5n], a2) : a2);
  const __th_1 = a3;
  const __th_2 = cons([sym("v-add"), sym("d2"), i4, i1, i3], __th_1);
  return cons([sym("v-sha512h2"), i3, i1, i0], __th_2);
}

/** Emit double rounds d..39. */
// local
function xaA64aeSha512Drounds(acc: unknown, d: unknown): unknown {
  if ((d > 39n)) {
    return acc;
  } else {
    return xaA64aeSha512Drounds(xaA64aeSha512Dround(acc, d), (d + 1n));
  }
}

/** Load message pair i..7 from `[x1 + 16 i]` into v(24 + i) and byte-reverse each 64-bit word. */
// local
function xaA64aeLoadWq(acc: unknown, i: unknown): unknown {
  if ((i > 7n)) {
    return acc;
  } else {
    return xaA64aeLoadWq((() => {
      const __th_1 = acc;
      const __th_2 = cons([sym("ldr-q"), (24n + i), 1n, (16n * i)], __th_1);
      return cons([sym("v-rev64"), (24n + i), (24n + i)], __th_2);
    })(), (i + 1n));
  }
}

/** Emit `movi vN.2d, #0` for each register in `regs`. */
// local
function xaA64aeZeroVregs(acc: unknown, regs: unknown): unknown {
  if ((regs === null)) {
    return acc;
  } else {
    return xaA64aeZeroVregs(cons([sym("v-movi0"), head(regs)], acc), tail(regs));
  }
}

/** Emit `rt_sha512_blocks_hw` at label `lbl`; the scratch vector registers are zeroed before return. */
// local
function xaA64aeSha512Ir(lbl: unknown): unknown {
  const a0 = (() => {
    const __th_1 = [[sym("lbl"), lbl]];
    const __th_2 = cons([sym("ldr-q"), 20n, 0n, 0n], __th_1);
    const __th_3 = cons([sym("ldr-q"), 21n, 0n, 16n], __th_2);
    const __th_4 = cons([sym("ldr-q"), 22n, 0n, 32n], __th_3);
    const __th_5 = cons([sym("ldr-q"), 23n, 0n, 48n], __th_4);
    const __th_6 = cons([sym("mov-rr"), 4n, 3n], __th_5);
    return cons([sym("lbl"), ".La_sha512_blk"], __th_6);
  })();
  const a1 = xaA64aeLoadWq(a0, 0n);
  const a2 = (() => {
    const __th_1 = a1;
    const __th_2 = cons([sym("add-i"), 1n, 1n, 128n], __th_1);
    const __th_3 = cons([sym("v-mov"), 0n, 20n], __th_2);
    const __th_4 = cons([sym("v-mov"), 1n, 21n], __th_3);
    const __th_5 = cons([sym("v-mov"), 2n, 22n], __th_4);
    return cons([sym("v-mov"), 3n, 23n], __th_5);
  })();
  const a3 = (() => {
    const __th_1 = xaA64aeSha512Drounds(a2, 0n);
    const __th_2 = cons([sym("v-add"), sym("d2"), 20n, 20n, 0n], __th_1);
    const __th_3 = cons([sym("v-add"), sym("d2"), 21n, 21n, 1n], __th_2);
    const __th_4 = cons([sym("v-add"), sym("d2"), 22n, 22n, 2n], __th_3);
    const __th_5 = cons([sym("v-add"), sym("d2"), 23n, 23n, 3n], __th_4);
    const __th_6 = cons([sym("sub-i"), 2n, 2n, 1n], __th_5);
    const __th_7 = cons([sym("cbnz"), 2n, ".La_sha512_blk"], __th_6);
    const __th_8 = cons([sym("str-q"), 20n, 0n, 0n], __th_7);
    const __th_9 = cons([sym("str-q"), 21n, 0n, 16n], __th_8);
    const __th_10 = cons([sym("str-q"), 22n, 0n, 32n], __th_9);
    return cons([sym("str-q"), 23n, 0n, 48n], __th_10);
  })();
  return reverse(
    (() => {
      const __th_1 = xaA64aeZeroVregs(a3, [0n, 1n, 2n, 3n, 4n, 5n, 6n, 7n, 16n, 20n, 21n, 22n, 23n, 24n, 25n, 26n, 27n, 28n, 29n, 30n, 31n]);
      const __th_2 = cons([sym("movz"), 0n, 1n, 0n], __th_1);
      const __th_3 = cons([sym("str-x"), 31n, 28n, 224n], __th_2);
      return cons([sym("ret")], __th_3);
    })()
  );
}

/** Add flags for each required AT_HWCAP bit, stopping at the first missing bit. */
// local
function xaA64aeCapFlags(caps: unknown, retLbl: unknown, acc: unknown): unknown {
  if ((caps === null)) {
    return acc;
  } else {
    return xaA64aeCapFlags(tail(caps), retLbl, cons([sym("movz"), 0n, nth(1n, head(caps)), 0n], cons([sym("tbz"), 11n, caar(caps), retLbl], acc)));
  }
}

/** Emit a Linux feature probe with an exact environment override. An embedding without saved envp stays portable. */
// local
function xaA64aeCapProbe(lbl: unknown, env: unknown, caps: unknown): unknown {
  const a0 = xaA64aeStackStr(cons([sym("sub-i"), 31n, 31n, 32n], [[sym("lbl"), lbl]]), env, 0n);
  const p = (".La_" + lbl);
  const envLbl = (p + "_env");
  const cmpLbl = (p + "_cmp");
  const auxLbl = (p + "_aux");
  const retLbl = (p + "_ret");
  return reverse(
    (() => {
      const __th_1 = a0;
      const __th_2 = cons([sym("adr-lbl"), 9n, "rt_cli_envp"], __th_1);
      const __th_3 = cons([sym("ldr-x"), 9n, 9n, 0n], __th_2);
      const __th_4 = cons([sym("movz"), 0n, 1n, 0n], __th_3);
      const __th_5 = cons([sym("cbz"), 9n, retLbl], __th_4);
      const __th_6 = cons([sym("lbl"), envLbl], __th_5);
      const __th_7 = cons([sym("ldr-x"), 10n, 9n, 0n], __th_6);
      const __th_8 = cons([sym("add-i"), 9n, 9n, 8n], __th_7);
      const __th_9 = cons([sym("cbz"), 10n, auxLbl], __th_8);
      const __th_10 = cons([sym("movz"), 11n, 0n, 0n], __th_9);
      const __th_11 = cons([sym("lbl"), cmpLbl], __th_10);
      const __th_12 = cons([sym("ldr-b"), 12n, 10n, 0n], __th_11);
      const __th_13 = cons([sym("ldr-rb"), 13n, 31n, 11n, 0n], __th_12);
      const __th_14 = cons([sym("cmp-r"), 12n, 13n], __th_13);
      const __th_15 = cons([sym("bcond"), "ne", envLbl], __th_14);
      const __th_16 = cons([sym("cbz"), 13n, retLbl], __th_15);
      const __th_17 = cons([sym("add-i"), 10n, 10n, 1n], __th_16);
      const __th_18 = cons([sym("add-i"), 11n, 11n, 1n], __th_17);
      const __th_19 = cons([sym("cmp-i"), 11n, (1n + al_len(env))], __th_18);
      const __th_20 = cons([sym("bcond"), "lo", cmpLbl], __th_19);
      const __th_21 = cons([sym("b"), retLbl], __th_20);
      const __th_22 = cons([sym("lbl"), auxLbl], __th_21);
      const __th_23 = cons([sym("ldr-x"), 10n, 9n, 0n], __th_22);
      const __th_24 = cons([sym("ldr-x"), 11n, 9n, 8n], __th_23);
      const __th_25 = cons([sym("add-i"), 9n, 9n, 16n], __th_24);
      const __th_26 = cons([sym("cbz"), 10n, retLbl], __th_25);
      const __th_27 = cons([sym("cmp-i"), 10n, 16n], __th_26);
      const __th_28 = cons([sym("bcond"), "ne", auxLbl], __th_27);
      const __th_29 = xaA64aeCapFlags(caps, retLbl, __th_28);
      const __th_30 = cons([sym("lbl"), retLbl], __th_29);
      const __th_31 = cons([sym("add-i"), 31n, 31n, 32n], __th_30);
      const __th_32 = cons([sym("str-x"), 31n, 28n, 224n], __th_31);
      return cons([sym("ret")], __th_32);
    })()
  );
}

/** Load or store the 25 lanes as individual 64-bit words, without reaching past the 200-byte state. */
// local
function xaA64kkLanes(acc: unknown, op: unknown, i: unknown): unknown {
  if ((i === 25n)) {
    return acc;
  } else {
    return xaA64kkLanes(cons([op, i, 0n, (8n * i)], acc), op, (i + 1n));
  }
}

/** Compute all five original column parities before changing any state lane. */
// local
function xaA64kkParity(acc: unknown, x: unknown): unknown {
  if ((x === 5n)) {
    return acc;
  } else {
    const c = (25n + x);
    return xaA64kkParity((() => {
      const __th_1 = acc;
      const __th_2 = cons([sym("v-eor3"), c, x, (x + 5n), (x + 10n)], __th_1);
      return cons([sym("v-eor3"), c, c, (x + 15n), (x + 20n)], __th_2);
    })(), (x + 1n));
  }
}

/** XOR theta's column adjustment into each of the five lanes of the column. */
// local
function xaA64kkXorColumn(acc: unknown, i: unknown): unknown {
  if ((i >= 25n)) {
    return acc;
  } else {
    return xaA64kkXorColumn(cons([sym("v-eor"), i, i, 30n], acc), (i + 5n));
  }
}

/** Apply theta to each column with D[x] = C[x-1] ^ rotl(C[x+1], 1). */
// local
function xaA64kkTheta(acc: unknown, x: unknown): unknown {
  if ((x === 5n)) {
    return acc;
  } else {
    const a0 = cons([sym("v-rax1"), 30n, (25n + al_mod((x + 4n), 5n)), (25n + al_mod((x + 1n), 5n))], acc);
    return xaA64kkTheta(xaA64kkXorColumn(a0, x), (x + 1n));
  }
}

/**
 * Walk the single 24-lane pi cycle backwards, so the source still holds its original value. Lane 0 is fixed;
 * lane 1 was saved in v30 before it was overwritten on the first iteration.
 */
// local
function xaA64kkRhopi(acc: unknown, dst: unknown, rho: unknown): unknown {
  const y = al_mod(dst, 5n);
  const x = al_mod((75n + (3n * (al_wrap(al_div((dst - y), 5n)) - (3n * y)))), 5n);
  const src = (x + (5n * y));
  const a0 = cons([sym("v-xar"), dst, ((src === 1n) ? 30n : src), 31n, (64n - nth(src, rho))], acc);
  if ((src === 1n)) {
    return a0;
  } else {
    return xaA64kkRhopi(a0, src, rho);
  }
}

/** Update chi one row at a time, saving its first two lanes for the wraparound operands. */
// local
function xaA64kkChi(acc: unknown, i: unknown): unknown {
  if ((i === 25n)) {
    return acc;
  } else {
    const x = al_mod(i, 5n);
    const a0 = (
      (x === 0n)
        ? (() => {
          const __th_1 = acc;
          const __th_2 = cons([sym("v-mov"), 25n, i], __th_1);
          return cons([sym("v-mov"), 26n, (i + 1n)], __th_2);
        })()
        : acc
    );
    const b1 = ((x === 4n) ? 25n : (i + 1n));
    const b2 = ((x === 3n) ? 25n : ((x === 4n) ? 26n : (i + 2n)));
    return xaA64kkChi(cons([sym("v-bcax"), i, i, b2, b1], a0), (i + 1n));
  }
}

/** Emit a constant-time 24-round Keccak permutation for rt_keccak1x_hw(stp, round-constants). */
// local
function xaA64kkIr(lbl: unknown): unknown {
  const a0 = (() => {
    const __th_1 = [[sym("lbl"), lbl]];
    const __th_2 = cons([sym("sub-i"), 31n, 31n, 64n], __th_1);
    const __th_3 = cons([sym("stp-d-off"), 8n, 9n, 31n, 0n], __th_2);
    const __th_4 = cons([sym("stp-d-off"), 10n, 11n, 31n, 2n], __th_3);
    const __th_5 = cons([sym("stp-d-off"), 12n, 13n, 31n, 4n], __th_4);
    return cons([sym("stp-d-off"), 14n, 15n, 31n, 6n], __th_5);
  })();
  const a1 = (() => {
    const __th_1 = xaA64kkLanes(a0, sym("ldr-d"), 0n);
    const __th_2 = cons([sym("movz"), 2n, 24n, 0n], __th_1);
    const __th_3 = cons([sym("v-movi0"), 31n], __th_2);
    return cons([sym("lbl"), ".La_keccak_round"], __th_3);
  })();
  const a2 = cons([sym("v-mov"), 30n, 1n], xaA64kkTheta(xaA64kkParity(a1, 0n), 0n));
  const a3 = (() => {
    const __th_1 = xaA64kkChi(xaA64kkRhopi(a2, 1n, xaAirRtW1dKkRho()), 0n);
    const __th_2 = cons([sym("ldr-d"), 30n, 1n, 0n], __th_1);
    const __th_3 = cons([sym("v-eor"), 0n, 0n, 30n], __th_2);
    const __th_4 = cons([sym("add-i"), 1n, 1n, 8n], __th_3);
    const __th_5 = cons([sym("sub-i"), 2n, 2n, 1n], __th_4);
    return cons([sym("cbnz"), 2n, ".La_keccak_round"], __th_5);
  })();
  return reverse(
    (() => {
      const __th_1 = xaA64aeWipeAllVregs(xaA64kkLanes(a3, sym("str-d"), 0n));
      const __th_2 = cons([sym("ldp-d-off"), 8n, 9n, 31n, 0n], __th_1);
      const __th_3 = cons([sym("ldp-d-off"), 10n, 11n, 31n, 2n], __th_2);
      const __th_4 = cons([sym("ldp-d-off"), 12n, 13n, 31n, 4n], __th_3);
      const __th_5 = cons([sym("ldp-d-off"), 14n, 15n, 31n, 6n], __th_4);
      const __th_6 = cons([sym("str-q"), 0n, 31n, 0n], __th_5);
      const __th_7 = cons([sym("str-q"), 0n, 31n, 16n], __th_6);
      const __th_8 = cons([sym("str-q"), 0n, 31n, 32n], __th_7);
      const __th_9 = cons([sym("str-q"), 0n, 31n, 48n], __th_8);
      const __th_10 = cons([sym("add-i"), 31n, 31n, 64n], __th_9);
      const __th_11 = cons([sym("movz"), 0n, 1n, 0n], __th_10);
      const __th_12 = cons([sym("str-x"), 31n, 28n, 224n], __th_11);
      return cons([sym("ret")], __th_12);
    })()
  );
}

/** Form the low 64 bits of each product from the low product and the two cross products. */
// local
function xaA64pqMul(d: unknown, a: unknown, b: unknown, acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("v-rev64-s4"), 16n, b], __th_1);
  const __th_3 = cons([sym("v-mul"), sym("s4"), 16n, a, 16n], __th_2);
  const __th_4 = cons([sym("v-addp-s4"), 16n, 16n, 16n], __th_3);
  const __th_5 = cons([sym("v-uzp1-s4"), 17n, a, a], __th_4);
  const __th_6 = cons([sym("v-uzp1-s4"), 18n, b, b], __th_5);
  const __th_7 = cons([sym("v-umull-s2"), d, 17n, 18n], __th_6);
  const __th_8 = cons([sym("v-shll-s2"), 16n, 16n], __th_7);
  return cons([sym("v-add"), sym("d2"), d, d, 16n], __th_8);
}

/** Emit a signed right shift, optionally wrapping its input to a signed 61-bit fixnum first. */
// local
function xaA64pqShift(d: unknown, src: unknown, sh: unknown, wrap: unknown, acc: unknown): unknown {
  if (al_truthy(wrap)) {
    const __th_1 = acc;
    const __th_2 = cons([sym("v-shl-d2"), d, src, 3n], __th_1);
    return cons([sym("v-sshr"), sym("d2"), d, d, (sh + 3n)], __th_2);
  } else {
    return cons([sym("v-sshr"), sym("d2"), d, src, sh], acc);
  }
}

/** Emit Montgomery reduction using q in v21.2s and the low-word inverse in v22.2s. */
// local
function xaA64pqMont(d: unknown, src: unknown, kem: unknown, wrap: unknown, acc: unknown): unknown {
  const a0 = (() => {
    const __th_1 = acc;
    const __th_2 = cons([sym("v-uzp1-s4"), 16n, src, src], __th_1);
    return cons([sym("v-mul"), sym("s2"), 16n, 16n, 22n], __th_2);
  })();
  const a1 = (
    al_truthy(kem)
      ? (() => {
        const __th_1 = a0;
        const __th_2 = cons([sym("v-shl-s2"), 16n, 16n, 16n], __th_1);
        return cons([sym("v-sshr"), sym("s2"), 16n, 16n, 16n], __th_2);
      })()
      : a0
  );
  return xaA64pqShift(d, d, (al_truthy(kem) ? 16n : 32n), wrap, (() => {
    const __th_1 = a1;
    const __th_2 = cons([sym("v-smull-s2"), 16n, 16n, 21n], __th_1);
    return cons([sym("v-sub"), sym("d2"), d, src, 16n], __th_2);
  })());
}

/** Broadcast a nonnegative 32-bit constant through x12. */
// local
function xaA64pqConst(arr: unknown, vd: unknown, n: unknown, acc: unknown): unknown {
  const a0 = cons([sym("movz"), 12n, (n & 65535n), 0n], acc);
  return cons(
    [sym("v-dup-gpr"), arr, vd, 12n],
    ((n > 65535n) ? cons([sym("movk"), 12n, (n >> 16n), 1n], a0) : a0)
  );
}

/** Set up the modulus, Montgomery inverse and rounded reduction constants. */
// local
function xaA64pqConstants(kem: unknown, acc: unknown): unknown {
  const q = (al_truthy(kem) ? 3329n : 8380417n);
  const __th_1 = acc;
  const __th_2 = xaA64pqConst(sym("d2"), 20n, q, __th_1);
  const __th_3 = cons([sym("v-dup-gpr"), sym("s2"), 21n, 12n], __th_2);
  const __th_4 = xaA64pqConst(sym("s2"), 22n, (al_truthy(kem) ? 62209n : 58728449n), __th_3);
  return xaA64pqConst(sym("d2"), 23n, (al_truthy(kem) ? 33554432n : 4194304n), __th_4);
}

/** Emit ML-DSA reduce32 or ML-KEM Barrett on d. Wrapped reduce32 is used by pqmul. */
// local
function xaA64pqReduce(d: unknown, kem: unknown, wrap: unknown, acc: unknown): unknown {
  const a0 = (al_truthy(kem) ? xaA64pqMul(19n, d, 24n, acc) : cons([sym("v-mov"), 19n, d], acc));
  const a1 = (() => {
    const __th_1 = a0;
    const __th_2 = cons([sym("v-add"), sym("d2"), 19n, 19n, 23n], __th_1);
    const __th_3 = xaA64pqShift(19n, 19n, (al_truthy(kem) ? 26n : 23n), wrap, __th_2);
    const __th_4 = xaA64pqMul(19n, 19n, 20n, __th_3);
    return cons([sym("v-sub"), sym("d2"), d, d, 19n], __th_4);
  })();
  if (al_truthy(wrap)) {
    return xaA64pqShift(d, d, 0n, true, a1);
  } else {
    return a1;
  }
}

/**
 * Emit one butterfly on v0, v1 using the broadcast twiddle in v25.
 * The two ML-KEM inverse layers that reduce their sum are selected by public step.
 */
// local
function xaA64pqButterfly(p: unknown, kem: unknown, inv: unknown, acc: unknown): unknown {
  if (al_truthy(inv)) {
    const a0 = (() => {
      const __th_1 = acc;
      const __th_2 = cons([sym("v-add"), sym("d2"), 2n, 0n, 1n], __th_1);
      const __th_3 = cons(
        (al_truthy(kem) ? [sym("v-sub"), sym("d2"), 1n, 1n, 0n] : [sym("v-sub"), sym("d2"), 1n, 0n, 1n]),
        __th_2
      );
      const __th_4 = xaA64pqMul(1n, 1n, 25n, __th_3);
      return xaA64pqMont(1n, 1n, kem, null, __th_4);
    })();
    const a1 = (
      al_truthy(kem)
        ? (() => {
          const __th_1 = a0;
          const __th_2 = cons([sym("cmp-i"), 3n, 64n], __th_1);
          const __th_3 = cons([sym("bcond"), "eq", (p + "red")], __th_2);
          const __th_4 = cons([sym("cmp-i"), 3n, 256n], __th_3);
          const __th_5 = cons([sym("bcond"), "ne", (p + "sum")], __th_4);
          return cons([sym("lbl"), (p + "red")], __th_5);
        })()
        : a0
    );
    const __th_1 = a1;
    const __th_2 = xaA64pqReduce(2n, kem, null, __th_1);
    const __th_3 = cons([sym("lbl"), (p + "sum")], __th_2);
    return cons([sym("v-mov"), 0n, 2n], __th_3);
  } else {
    const a0 = (() => {
      const __th_1 = acc;
      const __th_2 = xaA64pqMul(1n, 1n, 25n, __th_1);
      const __th_3 = xaA64pqMont(1n, 1n, kem, null, __th_2);
      const __th_4 = cons([sym("v-sub"), sym("d2"), 2n, 0n, 1n], __th_3);
      const __th_5 = cons([sym("v-add"), sym("d2"), 0n, 0n, 1n], __th_4);
      return cons([sym("v-mov"), 1n, 2n], __th_5);
    })();
    if (al_truthy(kem)) {
      return a0;
    } else {
      const __th_1 = a0;
      const __th_2 = xaA64pqReduce(0n, null, null, __th_1);
      return xaA64pqReduce(1n, null, null, __th_2);
    }
  }
}

/** Load or store the two butterfly sides. ML-DSA's step 1 uses one lane from each side. */
// local
function xaA64pqNttIo(p: unknown, kem: unknown, store: unknown, acc: unknown): unknown {
  const qop = (al_truthy(store) ? sym("str-q") : sym("ldr-q"));
  const dop = (al_truthy(store) ? sym("str-d") : sym("ldr-d"));
  const wide = (p + (al_truthy(store) ? "storeq" : "loadq"));
  const end = (p + (al_truthy(store) ? "stored" : "loadd"));
  const a0 = (
    al_truthy(kem)
      ? acc
      : (() => {
        const __th_1 = acc;
        const __th_2 = cons([sym("cmp-i"), 3n, 8n], __th_1);
        const __th_3 = cons([sym("bcond"), "ne", wide], __th_2);
        const __th_4 = cons([dop, 0n, 4n, 0n], __th_3);
        const __th_5 = cons([dop, 1n, 5n, 0n], __th_4);
        const __th_6 = cons([sym("b"), end], __th_5);
        return cons([sym("lbl"), wide], __th_6);
      })()
  );
  const __th_1 = a0;
  const __th_2 = cons([qop, 0n, 4n, 0n], __th_1);
  const __th_3 = cons([qop, 1n, 5n, 0n], __th_2);
  return cons([sym("lbl"), end], __th_3);
}

/**
 * Emit the public layer, block and butterfly loops for one transform.
 * x3 is step in bytes, x4/x5 walk each block, x6 is the lower half's end and x9 walks zetas.
 */
// local
function xaA64pqNttLayers(p: unknown, kem: unknown, inv: unknown, acc: unknown): unknown {
  const a0 = (() => {
    const __th_1 = acc;
    const __th_2 = cons([sym("add-i"), 7n, 0n, 2048n], __th_1);
    const __th_3 = cons([sym("movz"), 3n, (al_truthy(inv) ? (al_truthy(kem) ? 16n : 8n) : 1024n), 0n], __th_2);
    const __th_4 = cons(
      (
        al_truthy(inv)
          ? [sym("movz"), 10n, (al_truthy(kem) ? 127n : 255n), 0n]
          : [sym("add-i"), 9n, 2n, 4n]
      ),
      __th_3
    );
    const __th_5 = cons([sym("lbl"), (p + "layer")], __th_4);
    const __th_6 = cons([sym("mov-rr"), 4n, 0n], __th_5);
    return cons([sym("movz"), 11n, 16n, 0n], __th_6);
  })();
  const a1 = (
    al_truthy(kem)
      ? a0
      : (() => {
        const __th_1 = a0;
        const __th_2 = cons([sym("cmp-i"), 3n, 8n], __th_1);
        const __th_3 = cons([sym("bcond"), "ne", (p + "stride")], __th_2);
        const __th_4 = cons([sym("movz"), 11n, 8n, 0n], __th_3);
        return cons([sym("lbl"), (p + "stride")], __th_4);
      })()
  );
  const a2 = (al_truthy(inv) ? cons([sym("add-r-lsl"), 9n, 2n, 10n, 2n], a1) : a1);
  const a3 = (() => {
    const __th_1 = a2;
    const __th_2 = cons([sym("lbl"), (p + "block")], __th_1);
    const __th_3 = cons([sym("add-r"), 5n, 4n, 3n], __th_2);
    const __th_4 = cons([sym("mov-rr"), 6n, 5n], __th_3);
    const __th_5 = cons([sym("ldrsw-x"), 12n, 9n, 0n], __th_4);
    return cons((al_truthy(inv) ? [sym("sub-i"), 9n, 9n, 4n] : [sym("add-i"), 9n, 9n, 4n]), __th_5);
  })();
  const a4 = ((al_truthy(inv) && (!al_truthy(kem))) ? cons([sym("neg-r"), 12n, 12n], a3) : a3);
  const a5 = (() => {
    const __th_1 = a4;
    const __th_2 = cons([sym("v-dup-gpr"), sym("d2"), 25n, 12n], __th_1);
    const __th_3 = cons([sym("lbl"), (p + "pair")], __th_2);
    const __th_4 = xaA64pqNttIo(p, kem, null, __th_3);
    const __th_5 = xaA64pqButterfly(p, kem, inv, __th_4);
    const __th_6 = xaA64pqNttIo(p, kem, true, __th_5);
    const __th_7 = cons([sym("add-r"), 4n, 4n, 11n], __th_6);
    const __th_8 = cons([sym("add-r"), 5n, 5n, 11n], __th_7);
    const __th_9 = cons([sym("cmp-r"), 4n, 6n], __th_8);
    const __th_10 = cons([sym("bcond"), "ne", (p + "pair")], __th_9);
    const __th_11 = cons([sym("mov-rr"), 4n, 5n], __th_10);
    const __th_12 = cons([sym("cmp-r"), 4n, 7n], __th_11);
    return cons([sym("bcond"), "ne", (p + "block")], __th_12);
  })();
  if (al_truthy(inv)) {
    const __th_1 = a5;
    const __th_2 = cons([sym("ubfm"), 10n, 10n, 1n, 63n], __th_1);
    const __th_3 = cons([sym("add-r"), 3n, 3n, 3n], __th_2);
    const __th_4 = cons([sym("cmp-i"), 3n, (al_truthy(kem) ? 1024n : 2048n)], __th_3);
    return cons([sym("bcond"), "ne", (p + "layer")], __th_4);
  } else {
    const __th_1 = a5;
    const __th_2 = cons([sym("ubfm"), 3n, 3n, 1n, 63n], __th_1);
    const __th_3 = cons([sym("cmp-i"), 3n, (al_truthy(kem) ? 16n : 8n)], __th_2);
    return cons([sym("bcond"), "hs", (p + "layer")], __th_3);
  }
}

/** Finish the ML-KEM inverse with layer 128 fused with its two Montgomery scales. */
// local
function xaA64pqKemInvFinal(acc: unknown, p: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = xaA64pqConst(sym("d2"), 25n, 1441n, __th_1);
  const __th_3 = xaA64pqConst(sym("d2"), 26n, 1397n, __th_2);
  const __th_4 = cons([sym("mov-rr"), 4n, 0n], __th_3);
  const __th_5 = cons([sym("add-i"), 5n, 0n, 1024n], __th_4);
  const __th_6 = cons([sym("mov-rr"), 6n, 5n], __th_5);
  const __th_7 = cons([sym("lbl"), (p + "scale")], __th_6);
  const __th_8 = cons([sym("ldr-q"), 0n, 4n, 0n], __th_7);
  const __th_9 = cons([sym("ldr-q"), 1n, 5n, 0n], __th_8);
  const __th_10 = cons([sym("v-add"), sym("d2"), 2n, 0n, 1n], __th_9);
  const __th_11 = cons([sym("v-sub"), sym("d2"), 1n, 1n, 0n], __th_10);
  const __th_12 = xaA64pqMul(0n, 2n, 25n, __th_11);
  const __th_13 = xaA64pqMul(1n, 1n, 26n, __th_12);
  const __th_14 = xaA64pqMont(0n, 0n, true, null, __th_13);
  const __th_15 = xaA64pqMont(1n, 1n, true, null, __th_14);
  const __th_16 = cons([sym("str-q"), 0n, 4n, 0n], __th_15);
  const __th_17 = cons([sym("str-q"), 1n, 5n, 0n], __th_16);
  const __th_18 = cons([sym("add-i"), 4n, 4n, 16n], __th_17);
  const __th_19 = cons([sym("add-i"), 5n, 5n, 16n], __th_18);
  const __th_20 = cons([sym("cmp-r"), 4n, 6n], __th_19);
  return cons([sym("bcond"), "ne", (p + "scale")], __th_20);
}

/** Finish the remaining modes with the scalar routine's last reduction/scale and fixnum normalization. */
// local
function xaA64pqNttFinal(p: unknown, kem: unknown, inv: unknown, acc: unknown): unknown {
  if ((al_truthy(kem) && al_truthy(inv))) {
    return xaA64pqKemInvFinal(acc, p);
  } else {
    const a0 = (al_truthy(inv) ? xaA64pqConst(sym("d2"), 25n, 41978n, acc) : acc);
    const a1 = (() => {
      const __th_1 = a0;
      const __th_2 = cons([sym("mov-rr"), 4n, 0n], __th_1);
      const __th_3 = cons([sym("lbl"), (p + "scale")], __th_2);
      return cons([sym("ldr-q"), 0n, 4n, 0n], __th_3);
    })();
    const a2 = (al_truthy(inv) ? (() => {
      const __th_1 = a1;
      const __th_2 = xaA64pqMul(0n, 0n, 25n, __th_1);
      return xaA64pqMont(0n, 0n, null, null, __th_2);
    })() : (al_truthy(kem) ? xaA64pqReduce(0n, true, null, a1) : a1));
    const __th_1 = a2;
    const __th_2 = xaA64pqShift(0n, 0n, 0n, true, __th_1);
    const __th_3 = cons([sym("str-q"), 0n, 4n, 0n], __th_2);
    const __th_4 = cons([sym("add-i"), 4n, 4n, 16n], __th_3);
    const __th_5 = cons([sym("cmp-r"), 4n, 7n], __th_4);
    return cons([sym("bcond"), "ne", (p + "scale")], __th_5);
  }
}

/** Emit one NTT mode and share register clearing and return across all four modes. */
// local
function xaA64pqNttMode(p: unknown, kem: unknown, inv: unknown, acc: unknown): unknown {
  const a0 = xaA64pqConstants(kem, cons([sym("lbl"), p], acc));
  const a1 = (al_truthy(kem) ? xaA64pqConst(sym("d2"), 24n, 20159n, a0) : a0);
  const __th_1 = a1;
  const __th_2 = xaA64pqNttLayers(p, kem, inv, __th_1);
  const __th_3 = xaA64pqNttFinal(p, kem, inv, __th_2);
  return cons([sym("b"), ".La_pqn_done"], __th_3);
}

/** Clear the vector registers that held polynomial data before returning. */
// local
function xaA64pqClear(regs: unknown, acc: unknown): unknown {
  return xaA64aeZeroVregs(acc, regs);
}

/** Emit rt_ntt_avx2 (vp, mode, zetas, x86_aux) -> 1 for a validated mode 0..3. */
// local
function xaA64pqNttIr(lbl: unknown): unknown {
  return reverse(
    (() => {
      const __th_1 = [[sym("lbl"), lbl]];
      const __th_2 = cons([sym("cbz"), 1n, ".La_pqn_df"], __th_1);
      const __th_3 = cons([sym("cmp-i"), 1n, 1n], __th_2);
      const __th_4 = cons([sym("bcond"), "eq", ".La_pqn_di"], __th_3);
      const __th_5 = cons([sym("cmp-i"), 1n, 2n], __th_4);
      const __th_6 = cons([sym("bcond"), "eq", ".La_pqn_kf"], __th_5);
      const __th_7 = cons([sym("b"), ".La_pqn_ki"], __th_6);
      const __th_8 = xaA64pqNttMode(".La_pqn_df", null, null, __th_7);
      const __th_9 = xaA64pqNttMode(".La_pqn_di", null, true, __th_8);
      const __th_10 = xaA64pqNttMode(".La_pqn_kf", true, null, __th_9);
      const __th_11 = xaA64pqNttMode(".La_pqn_ki", true, true, __th_10);
      const __th_12 = cons([sym("lbl"), ".La_pqn_done"], __th_11);
      const __th_13 = xaA64pqClear([0n, 1n, 2n, 16n, 17n, 18n, 19n, 25n], __th_12);
      const __th_14 = cons([sym("movz"), 0n, 1n, 0n], __th_13);
      const __th_15 = cons([sym("str-x"), 31n, 28n, 224n], __th_14);
      return cons([sym("ret")], __th_15);
    })()
  );
}

/**
 * Emit ML-DSA pointwise multiplication, optionally accumulating with reduce32.
 * Offsets are traversed in increasing order as in the portable runtime.
 */
// local
function xaA64pqMulDsa(acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = xaA64pqConstants(null, __th_1);
  const __th_3 = cons([sym("add-i"), 6n, 0n, 2048n], __th_2);
  const __th_4 = cons([sym("lbl"), ".La_pqm_dsa"], __th_3);
  const __th_5 = cons([sym("ldr-q"), 0n, 1n, 0n], __th_4);
  const __th_6 = cons([sym("ldr-q"), 1n, 2n, 0n], __th_5);
  const __th_7 = xaA64pqMul(0n, 0n, 1n, __th_6);
  const __th_8 = xaA64pqMont(0n, 0n, null, true, __th_7);
  const __th_9 = cons([sym("cbz"), 3n, ".La_pqm_store"], __th_8);
  const __th_10 = cons([sym("ldr-q"), 1n, 0n, 0n], __th_9);
  const __th_11 = cons([sym("v-add"), sym("d2"), 0n, 0n, 1n], __th_10);
  const __th_12 = xaA64pqReduce(0n, null, true, __th_11);
  const __th_13 = cons([sym("lbl"), ".La_pqm_store"], __th_12);
  const __th_14 = cons([sym("str-q"), 0n, 0n, 0n], __th_13);
  const __th_15 = cons([sym("add-i"), 0n, 0n, 16n], __th_14);
  const __th_16 = cons([sym("add-i"), 1n, 1n, 16n], __th_15);
  const __th_17 = cons([sym("add-i"), 2n, 2n, 16n], __th_16);
  const __th_18 = cons([sym("cmp-r"), 0n, 6n], __th_17);
  const __th_19 = cons([sym("bcond"), "ne", ".La_pqm_dsa"], __th_18);
  return cons([sym("b"), ".La_pqm_done"], __th_19);
}

/**
 * Emit one ML-KEM coefficient pair at a time, summing products over the public term count first.
 * v4 holds S00/S11; v5 holds the two halves of S01 until their horizontal sum.
 */
// local
function xaA64pqMulKem(acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("lbl"), ".La_pqm_kem"], __th_1);
  const __th_3 = xaA64pqConstants(true, __th_2);
  const __th_4 = cons([sym("ubfm"), 3n, 3n, 2n, 63n], __th_3);
  const __th_5 = cons([sym("add-i"), 6n, 0n, 2048n], __th_4);
  const __th_6 = cons([sym("lbl"), ".La_pqm_pair"], __th_5);
  const __th_7 = cons([sym("mov-rr"), 7n, 1n], __th_6);
  const __th_8 = cons([sym("mov-rr"), 9n, 2n], __th_7);
  const __th_9 = cons([sym("mov-rr"), 10n, 3n], __th_8);
  const __th_10 = cons([sym("v-movi0"), 4n], __th_9);
  const __th_11 = cons([sym("v-movi0"), 5n], __th_10);
  const __th_12 = cons([sym("lbl"), ".La_pqm_term"], __th_11);
  const __th_13 = cons([sym("ldr-q"), 0n, 7n, 0n], __th_12);
  const __th_14 = cons([sym("ldr-q"), 1n, 9n, 0n], __th_13);
  const __th_15 = xaA64pqMul(2n, 0n, 1n, __th_14);
  const __th_16 = cons([sym("v-add"), sym("d2"), 4n, 4n, 2n], __th_15);
  const __th_17 = cons([sym("v-ext"), 1n, 1n, 1n, 8n], __th_16);
  const __th_18 = xaA64pqMul(2n, 0n, 1n, __th_17);
  const __th_19 = cons([sym("v-add"), sym("d2"), 5n, 5n, 2n], __th_18);
  const __th_20 = cons([sym("add-r"), 7n, 7n, 4n], __th_19);
  const __th_21 = cons([sym("add-i"), 9n, 9n, 2048n], __th_20);
  const __th_22 = cons([sym("sub-i"), 10n, 10n, 1n], __th_21);
  const __th_23 = cons([sym("cbnz"), 10n, ".La_pqm_term"], __th_22);
  const __th_24 = cons([sym("ldrsw-x"), 12n, 5n, 0n], __th_23);
  const __th_25 = cons([sym("v-dup-gpr"), sym("d2"), 25n, 12n], __th_24);
  const __th_26 = cons([sym("v-dup-elt"), sym("d2"), 0n, 4n, 1n], __th_25);
  const __th_27 = xaA64pqMont(0n, 0n, true, true, __th_26);
  const __th_28 = xaA64pqMul(0n, 0n, 25n, __th_27);
  const __th_29 = cons([sym("v-add"), sym("d2"), 0n, 0n, 4n], __th_28);
  const __th_30 = cons([sym("v-ext"), 1n, 5n, 5n, 8n], __th_29);
  const __th_31 = cons([sym("v-add"), sym("d2"), 1n, 1n, 5n], __th_30);
  const __th_32 = xaA64pqMont(0n, 0n, true, true, __th_31);
  const __th_33 = xaA64pqMont(1n, 1n, true, true, __th_32);
  const __th_34 = cons([sym("v-zip1-d"), 0n, 0n, 1n], __th_33);
  const __th_35 = cons([sym("str-q"), 0n, 0n, 0n], __th_34);
  const __th_36 = cons([sym("add-i"), 0n, 0n, 16n], __th_35);
  const __th_37 = cons([sym("add-i"), 1n, 1n, 16n], __th_36);
  const __th_38 = cons([sym("add-i"), 2n, 2n, 16n], __th_37);
  const __th_39 = cons([sym("add-i"), 5n, 5n, 8n], __th_38);
  const __th_40 = cons([sym("cmp-r"), 0n, 6n], __th_39);
  return cons([sym("bcond"), "ne", ".La_pqm_pair"], __th_40);
}

/** Emit rt_pqmul_avx2 (d, a, b, ctl, a_stride, signed_zetas) -> 1 for the validated spec. */
// local
function xaA64pqMulIr(lbl: unknown): unknown {
  return reverse(
    (() => {
      const __th_1 = [[sym("lbl"), lbl]];
      const __th_2 = cons([sym("cmp-i"), 3n, 2n], __th_1);
      const __th_3 = cons([sym("bcond"), "hs", ".La_pqm_kem"], __th_2);
      const __th_4 = xaA64pqMulDsa(__th_3);
      const __th_5 = xaA64pqMulKem(__th_4);
      const __th_6 = cons([sym("lbl"), ".La_pqm_done"], __th_5);
      const __th_7 = xaA64pqClear([0n, 1n, 2n, 4n, 5n, 16n, 17n, 18n, 19n, 25n], __th_6);
      const __th_8 = cons([sym("movz"), 0n, 1n, 0n], __th_7);
      const __th_9 = cons([sym("str-x"), 31n, 28n, 224n], __th_8);
      return cons([sym("ret")], __th_9);
    })()
  );
}

/** Hand-written AArch64 IR for the `a64-aead-hw` runtime stub `fname`, labelled `lbl`; raises for unknown names. */
export function xaA64AeadLeafIr(fname: unknown, lbl: unknown): unknown {
  if (al_equal(fname, "rt_aead_hw_probe")) {
    return xaA64aeCapProbe(lbl, "ALIEN_NO_HW_AEAD=1", [[1n, 65n], [3n, 65n], [4n, 67n]]);
  } else if (al_equal(fname, "rt_aead_aes128_ecb_hw")) {
    return xaA64aeEcbIr(lbl);
  } else if (al_equal(fname, "rt_aead_aes_ecb_hw")) {
    return xaA64aeEcbGenIr(lbl);
  } else if (al_equal(fname, "rt_aead_aes128_cbcmac_hw")) {
    return xaA64aeCbcmacIr(lbl);
  } else if (al_equal(fname, "rt_aead_aes128_ctr_hw")) {
    return xaA64aeCtrIr(lbl);
  } else if (al_equal(fname, "rt_aead_aes128_gcm_hw")) {
    return xaA64aeGcmIr(lbl, 10n, ".La_g128");
  } else if (al_equal(fname, "rt_aead_aes256_gcm_hw")) {
    return xaA64aeGcmIr(lbl, 14n, ".La_g256");
  } else if (al_equal(fname, "rt_aead_chacha20_avx2")) {
    return xaA64ccIr(lbl);
  } else if (al_equal(fname, "rt_sha512_hw_probe")) {
    return xaA64aeCapProbe(lbl, "ALIEN_NO_HW_SHA=1", [[21n, 3n]]);
  } else if (al_equal(fname, "rt_pqc_hw_probe")) {
    return xaA64aeCapProbe(lbl, "ALIEN_NO_HW_PQC=1", [[1n, 3n], [17n, 7n]]);
  } else if (al_equal(fname, "rt_keccak1x_hw")) {
    return xaA64kkIr(lbl);
  } else if (al_equal(fname, "rt_ntt_avx2")) {
    return cons([sym("lbl"), "rt_ntt_a64"], xaA64pqNttIr(lbl));
  } else if (al_equal(fname, "rt_pqmul_avx2")) {
    return cons([sym("lbl"), "rt_pqmul_a64"], xaA64pqMulIr(lbl));
  } else if (al_equal(fname, "rt_sha512_blocks_hw")) {
    return xaA64aeSha512Ir(lbl);
  } else {
    throw new Error(("xa-a64-aead-leaf-ir: unknown AEAD leaf " + fname));
  }
}

/** Materialize a 32-bit SHA-1 round constant (`lo` | `hi << 16`) broadcast across all 4S lanes of `vreg`. */
// local
function xaA64Sha1K(acc: unknown, vreg: unknown, lo: unknown, hi: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons([sym("movz"), 3n, lo, 0n], __th_1);
  const __th_3 = cons([sym("movk"), 3n, hi, 1n], __th_2);
  return cons([sym("v-dup-gpr"), sym("s4"), vreg, 3n], __th_3);
}

/** Emit one 4-round ARMv8 SHA-1 group g (0..19) with inline SHA1SU0/SHA1SU1 schedule update onto reversed acc. */
// local
function xaA64Sha1Group(acc: unknown, g: unknown): unknown {
  const m0 = (4n + (g & 3n));
  const m1 = (4n + ((g + 1n) & 3n));
  const m2 = (4n + ((g + 2n) & 3n));
  const m3 = (4n + ((g + 3n) & 3n));
  const kreg = (16n + al_div(g, 5n));
  const eCur = (((g & 1n) === 0n) ? 1n : 2n);
  const eNxt = (((g & 1n) === 0n) ? 2n : 1n);
  const op = ((g < 5n) ? sym("v-sha1c") : ((g < 10n) ? sym("v-sha1p") : ((g < 15n) ? sym("v-sha1m") : sym("v-sha1p"))));
  const a1 = (() => {
    const __th_1 = acc;
    const __th_2 = cons([sym("v-add"), sym("s4"), 3n, m0, kreg], __th_1);
    const __th_3 = cons([sym("v-sha1h"), eNxt, 0n], __th_2);
    return cons([op, 0n, eCur, 3n], __th_3);
  })();
  if ((g < 16n)) {
    const __th_1 = a1;
    const __th_2 = cons([sym("v-sha1su0"), m0, m1, m2], __th_1);
    return cons([sym("v-sha1su1"), m0, m3], __th_2);
  } else {
    return a1;
  }
}

/** Tail-recursively emit all 20 4-round ARMv8 SHA-1 groups (rounds 0..79). */
// local
function xaA64Sha1Groups(acc: unknown, g: unknown): unknown {
  if ((g >= 20n)) {
    return acc;
  } else {
    return xaA64Sha1Groups(xaA64Sha1Group(acc, g), (g + 1n));
  }
}

/** Emit the frameless ARMv8.0-Crypto multi-block SHA-1 leaf at label `lbl`; zeroes scratch vector regs before ret. */
export function xaA64Sha1HwIr(lbl: unknown): unknown {
  const a0 = (() => {
    const __th_1 = [[sym("lbl"), lbl]];
    const __th_2 = cons([sym("cmp-i"), 2n, 0n], __th_1);
    return cons([sym("bcond"), "le", ".La_sha1_done"], __th_2);
  })();
  const a1 = xaA64Sha1K(xaA64Sha1K(xaA64Sha1K(xaA64Sha1K(a0, 16n, 31129n, 23170n), 17n, 60321n, 28377n), 18n, 48348n, 36635n), 19n, 49622n, 51810n);
  const a2 = (() => {
    const __th_1 = a1;
    const __th_2 = cons([sym("movz"), 3n, 0n, 0n], __th_1);
    const __th_3 = cons([sym("ldr-q"), 0n, 0n, 0n], __th_2);
    const __th_4 = cons([sym("ldr-s"), 1n, 0n, 16n], __th_3);
    const __th_5 = cons([sym("lbl"), ".La_sha1_blk"], __th_4);
    const __th_6 = cons([sym("v-mov"), 20n, 0n], __th_5);
    const __th_7 = cons([sym("v-mov"), 21n, 1n], __th_6);
    const __th_8 = cons([sym("ldr-q"), 4n, 1n, 0n], __th_7);
    const __th_9 = cons([sym("v-rev32"), 4n, 4n], __th_8);
    const __th_10 = cons([sym("ldr-q"), 5n, 1n, 16n], __th_9);
    const __th_11 = cons([sym("v-rev32"), 5n, 5n], __th_10);
    const __th_12 = cons([sym("ldr-q"), 6n, 1n, 32n], __th_11);
    const __th_13 = cons([sym("v-rev32"), 6n, 6n], __th_12);
    const __th_14 = cons([sym("ldr-q"), 7n, 1n, 48n], __th_13);
    const __th_15 = cons([sym("v-rev32"), 7n, 7n], __th_14);
    return cons([sym("add-i"), 1n, 1n, 64n], __th_15);
  })();
  const a3 = (() => {
    const __th_1 = xaA64Sha1Groups(a2, 0n);
    const __th_2 = cons([sym("v-add"), sym("s4"), 0n, 0n, 20n], __th_1);
    const __th_3 = cons([sym("v-add"), sym("s4"), 1n, 1n, 21n], __th_2);
    const __th_4 = cons([sym("subs-i"), 2n, 2n, 1n], __th_3);
    const __th_5 = cons([sym("bcond"), "ne", ".La_sha1_blk"], __th_4);
    const __th_6 = cons([sym("str-q"), 0n, 0n, 0n], __th_5);
    return cons([sym("str-s"), 1n, 0n, 16n], __th_6);
  })();
  return reverse(
    (() => {
      const __th_1 = xaA64aeZeroVregs(a3, [0n, 1n, 2n, 3n, 4n, 5n, 6n, 7n, 16n, 17n, 18n, 19n, 20n, 21n]);
      const __th_2 = cons([sym("lbl"), ".La_sha1_done"], __th_1);
      return cons([sym("ret")], __th_2);
    })()
  );
}

